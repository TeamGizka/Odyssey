#include "nwrules.h"

#include "twodimarray.h"

#include <ctype.h>
#include <stdlib.h>

#define NAMEGEN_LETTER_APOSTROPHE 26
#define NAMEGEN_LETTER_HYPHEN 27
#define NAMEGEN_MAX_NAME_LENGTH 64

// PC 0x007848C0 GOG 0x00784690 Xbox 0x002936D0
void CSWNameGen::UnloadNameTable()
{
    if (m_bNameTableLoaded != FALSE)
    {
        m_bNameTableLoaded = FALSE;
        m_pRes->Release();
    }
}
// PC 0x00784AC0 GOG 0x00784890 Xbox 0x00293890
CSWNameGen::CSWNameGen()
    : CResHelper<CResLTR, RESTYPE_LTR>()
{
    m_bNameTableLoaded = FALSE;
    m_nRace = 0;
    m_nGender = 1;
}
// PC 0x00784B10 GOG 0x007848E0 Xbox 0x002938E0
CSWNameGen::~CSWNameGen()
{
    UnloadNameTable();
}
// PC 0x00784B70 GOG 0x00784940 Xbox 0x00293910
BOOL CSWNameGen::LoadNameTable(const CExoString& sNameTable)
{
    CResRef cResRef(sNameTable);

    SetResRef(cResRef, 0);
    if (m_pRes->Demand() == 0)
    {
        return FALSE;
    }

    m_bNameTableLoaded = TRUE;
    return TRUE;
}
// PC 0x00784BC0 GOG 0x00784990 Xbox 0x00293960
CExoString CSWNameGen::GetRandomName(unsigned char nLength)
{
    CExoString sFilterName;
    char szName[NAMEGEN_MAX_NAME_LENGTH];
    int nFirst;
    int nSecond;
    int nThird;
    int nCount;
    BOOL bNewName;
    int nLetterCount;
    BOOL bDone;
    unsigned char nRetries;
    float fRandom;

    bNewName = TRUE;
    bDone = FALSE;
    nRetries = 0;
    nLetterCount = m_pRes->GetLTRHeaderPtr()->m_nLetterCount;

    do
    {
        if (bNewName)
        {
            do
            {
                fRandom = rand() / 32767.0f;
                nFirst = 0;
                if (0 < nLetterCount)
                {
                    do
                    {
                        if (fRandom < m_pRes->GetStartSingleLetterProb()[nFirst])
                        {
                            break;
                        }
                        ++nFirst;
                    } while (nFirst < nLetterCount);
                }
                if (nFirst < nLetterCount)
                {
                    fRandom = rand() / 32767.0f;
                    nSecond = 0;
                    do
                    {
                        if (fRandom < m_pRes->GetStartDoubleLetterProb()[nFirst][nSecond])
                        {
                            break;
                        }
                        ++nSecond;
                    } while (nSecond < nLetterCount);
                    if (nSecond < nLetterCount)
                    {
                        fRandom = rand() / 32767.0f;
                        nThird = 0;
                        do
                        {
                            if (fRandom < m_pRes->GetStartTripleLetterProb()[nFirst][nSecond][nThird])
                            {
                                break;
                            }
                            ++nThird;
                        } while (nThird < nLetterCount);
                    }
                }
            } while (nFirst >= nLetterCount || nSecond >= nLetterCount ||
                     nThird >= nLetterCount);

            nCount = 0;
            szName[nCount++] = nFirst == NAMEGEN_LETTER_APOSTROPHE   ? '\''
                               : nFirst == NAMEGEN_LETTER_HYPHEN ? '-'
                                              : nFirst + 'a';
            szName[nCount++] = nSecond == NAMEGEN_LETTER_APOSTROPHE   ? '\''
                               : nSecond == NAMEGEN_LETTER_HYPHEN ? '-'
                                               : nSecond + 'a';
            szName[nCount++] = nThird == NAMEGEN_LETTER_APOSTROPHE   ? '\''
                               : nThird == NAMEGEN_LETTER_HYPHEN ? '-'
                                              : nThird + 'a';
            bNewName = FALSE;
        }

        if (nThird < nLetterCount)
        {
            nFirst = nSecond;
            nSecond = nThird;
        }

        fRandom = rand() / 32767.0f;
        if (rand() % 12 <= nCount || (nLength > 0 && nCount == nLength - 1))
        {
            nThird = 0;
            if (nLetterCount > 0)
            {
                do
                {
                    if (fRandom < m_pRes->GetEndTripleLetterProb()[nFirst][nSecond][nThird])
                    {
                        bDone = TRUE;
                        break;
                    }
                    ++nThird;
                } while (nThird < nLetterCount);
            }
            if (!bDone)
            {
                bNewName = TRUE;
                ++nRetries;
            }
        }

        if (!bNewName)
        {
            if (!bDone)
            {
                nThird = 0;
                if (nLetterCount > 0)
                {
                    do
                    {
                        if (fRandom < m_pRes->GetMiddleTripleLetterProb()[nFirst][nSecond][nThird])
                        {
                            break;
                        }
                        ++nThird;
                    } while (nThird < nLetterCount);
                }
            }

            if (nThird < nLetterCount)
            {
                szName[nCount++] = nThird == 26   ? '\''
                                   : nThird == 27 ? '-'
                                                  : nThird + 'a';
            }
            else if (nCount > 3)
            {
                nSecond = szName[nCount - 2] == '\''  ? NAMEGEN_LETTER_APOSTROPHE
                          : szName[nCount - 2] == '-' ? NAMEGEN_LETTER_HYPHEN
                                                      : szName[nCount - 2] - 'a';
                nFirst = szName[nCount - 3] == '\''  ? NAMEGEN_LETTER_APOSTROPHE
                         : szName[nCount - 3] == '-' ? NAMEGEN_LETTER_HYPHEN
                                                     : szName[nCount - 3] - 'a';
                --nCount;
            }
            else
            {
                bNewName = TRUE;
                ++nRetries;
            }
        }

    } while (nRetries < 5 && !bDone);

    if (nRetries >= 5)
    {
        return CExoString("");
    }

    szName[nCount] = 0;
    szName[0] = toupper(szName[0]);
    sFilterName = szName;

    CExoString sName;
    C2DA* pFilter = new C2DA("NameFilter", 0);
    if (pFilter == NULL)
    {
        return sFilterName;
    }

    if (!pFilter->Load2DArray())
    {
        delete pFilter;
        return sFilterName;
    }

    int i;
    BOOL bAllowed = TRUE;
    for (i = 0; i < pFilter->GetNumRows(); ++i)
    {
        if (pFilter->GetCExoStringEntry(i, "Name", &sName))
        {
            if (sName.CompareNoCase(sFilterName))
            {
                bAllowed = FALSE;
                break;
            }
        }
    }
    pFilter->Unload2DArray();
    delete pFilter;

    if (!bAllowed)
    {
        return GetRandomName(0);
    }
    return sFilterName;
}
// PC 0x007850F0 GOG 0x00784EC0 Xbox 0x00293F80
CExoString CSWNameGen::GetRandomName(unsigned short nRace,
                                     unsigned char nNameType,
                                     unsigned char nLength)
{
    CExoString sRace;
    CExoString sMaleTable;
    CExoString sFemaleTable;

    switch (nRace)
    {
    case 6:
        sRace = "human";
        break;
    case 0:
        sRace = "dwarf";
        break;
    case 1:
        sRace = "elf";
        break;
    case 2:
        sRace = "gnome";
        break;
    case 3:
        sRace = "halfling";
        break;
    case 4:
        if (rand() % 2)
        {
            sRace = "elf";
        }
        else
        {
            sRace = "human";
        }
        break;
    case 5:
        sRace = "halforc";
        break;
    case 0xFFFF:
        sRace = "animal";
        break;
    default:
        return CExoString("");
    }

    BOOL bFullName = FALSE;
    if (nRace != 0xFFFF)
    {
        switch (nNameType)
        {
        case 1:
            sMaleTable = sRace + "m";
            break;
        case 2:
            sMaleTable = sRace + "f";
            break;
        case 4:
            sFemaleTable = sRace + "l";
            break;
        default:
            if ((nNameType & 1) && (nNameType & 2))
            {
                return CExoString("");
            }
            if (nNameType & 1)
            {
                sMaleTable = sRace + "m";
            }
            else if (nNameType & 2)
            {
                sMaleTable = sRace + "f";
            }
            if (nNameType & 4)
            {
                sFemaleTable = sRace + "l";
            }
            if (sMaleTable.GetLength() == 0 || sFemaleTable.GetLength() == 0)
            {
                return CExoString("");
            }
            bFullName = TRUE;
            break;
        }
        if (bFullName)
        {
            CExoString sFirstName;
            CExoString sLastName;
            UnloadNameTable();

            if (nLength > 0)
            {
                int nFirstLength = nLength / 3 + rand() % (nLength / 3);
                while (nFirstLength > 0)
                {
                    int nSplit = nFirstLength;
                    while (nSplit < 2 * nLength / 3)
                    {
                        if (!LoadNameTable(sMaleTable))
                        {
                            return CExoString("");
                        }
                        sFirstName = GetRandomName(nSplit);
                        UnloadNameTable();

                        if (!LoadNameTable(sFemaleTable))
                        {
                            return CExoString("");
                        }
                        sLastName = GetRandomName(nLength - nSplit);
                        UnloadNameTable();

                        if (sFirstName.GetLength() > 0 && sLastName.GetLength() > 0)
                        {
                            break;
                        }
                        ++nSplit;
                    }
                    if (sFirstName.GetLength() > 0 && sLastName.GetLength() > 0)
                    {
                        return sFirstName + " " + sLastName;
                    }
                    --nFirstLength;
                }
                return CExoString("");
            }
            else
            {
                if (!LoadNameTable(sMaleTable))
                {
                    return CExoString("");
                }
                sFirstName = GetRandomName(0);
                UnloadNameTable();
                if (!LoadNameTable(sFemaleTable))
                {
                    return CExoString("");
                }
                sLastName = GetRandomName(0);
                UnloadNameTable();
                if (sFirstName.GetLength() > 0 && sLastName.GetLength() > 0)
                {
                    return sFirstName + " " + sLastName;
                }
            }

            return CExoString("");
        }
    }

    if (m_bNameTableLoaded && m_nRace == nRace &&
        m_nGender == (nNameType & ~4))
    {
        return CExoString("");
    }
    UnloadNameTable();

    if (sMaleTable.GetLength() > 0)
    {
        if (!LoadNameTable(sMaleTable))
        {
            return CExoString("");
        }
    }
    else if (sFemaleTable.GetLength() <= 0 || !LoadNameTable(sFemaleTable))
    {
        return CExoString("");
    }

    m_nRace = nRace;
    m_nGender = nNameType & ~4;
    return GetRandomName(nLength);
}
