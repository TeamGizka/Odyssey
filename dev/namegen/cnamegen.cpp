#include "cnamegen.h"
#include "exo2da.h"

#include <ctype.h>
#include <stdlib.h>

#define NAMEGEN_LETTER_TO_CHAR(n) ((n) == NAMEGEN_LETTER_APOSTROPHE ? '\'' : (n) == NAMEGEN_LETTER_HYPHEN ? '-' : (n) + 'a')
#define NAMEGEN_CHAR_TO_LETTER(c) ((c) == '\'' ? NAMEGEN_LETTER_APOSTROPHE : (c) == '-' ? NAMEGEN_LETTER_HYPHEN : (c) - 'a')

// PC 0x00680950
CNameGen::CNameGen()
{
    m_bNameTableLoaded = FALSE;
    m_nRace = 0;
    m_nGender = 0;
}

void CNameGen::UnloadNameTable()
{
    if (m_bNameTableLoaded)
    {
        m_bNameTableLoaded = FALSE;
        m_pRes->Release();
    }
}

// PC 0x006809A0
CNameGen::~CNameGen()
{
    UnloadNameTable();
}

// PC 0x00680A40
BOOL CNameGen::LoadNameTable(CExoString sNameTable)
{
    SetResRef(sNameTable, FALSE);


    if (!m_pRes->Demand())
    {
        return FALSE;
    }

    m_bNameTableLoaded = TRUE;
    return TRUE;
}

// PC 0x006801F0
CExoString CNameGen::GetRandomName()
{
    CExoString sFilterName;
    char szName[64];
    int nFirst;
    int nSecond;
    int nThird;
    int nCount;
    BOOL bNewName;
    int nLetterCount;
    BOOL bDone;
    float fRandom;

    bNewName = TRUE;
    nLetterCount = m_pRes->GetLTRHeaderPtr()->m_nLetterCount;
    nFirst = 0;
    nThird = 0;
    nCount = 0;
    bDone = FALSE;
    nSecond = 0;

    do
    {
        if (bNewName)
        {
            do
            {
                fRandom = g_pExoBase->GetExoRand()->Rand() / 32767.0f;
                nFirst = 0;
                if (nLetterCount > 0)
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
                fRandom = g_pExoBase->GetExoRand()->Rand() / 32767.0f;
                nSecond = 0;
                if (nLetterCount > 0)
                {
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
                        fRandom = g_pExoBase->GetExoRand()->Rand() / 32767.0f;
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
            szName[nCount++] = NAMEGEN_LETTER_TO_CHAR(nFirst);
            szName[nCount++] = NAMEGEN_LETTER_TO_CHAR(nSecond);
            szName[nCount++] = NAMEGEN_LETTER_TO_CHAR(nThird);
            bNewName = FALSE;
        }

        if (nThird < nLetterCount)
        {
            nFirst = nSecond;
            nSecond = nThird;
        }

        fRandom = g_pExoBase->GetExoRand()->Rand() / 32767.0f;
        if (g_pExoBase->GetExoRand()->Rand() % 12 <= nCount)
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
        }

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
            szName[nCount++] = NAMEGEN_LETTER_TO_CHAR(nThird);
        }
        else if (nCount > 3)
        {
            nSecond = NAMEGEN_CHAR_TO_LETTER(szName[nCount - 2]);
            nFirst = NAMEGEN_CHAR_TO_LETTER(szName[nCount - 3]);
            --nCount;
        }
        else
        {
            bNewName = TRUE;
        }
    } while (!bDone);

    szName[nCount] = 0;
    szName[0] = toupper(szName[0]);
    sFilterName = szName;

    CExoString sName;
    C2DA* pFilter = new C2DA("NameFilter", FALSE);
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
        return GetRandomName();
    }
    return sFilterName;
}

// PC 0x00680AE0
CExoString CNameGen::GetRandomName(unsigned short nRace, unsigned char nGender)
{
    CExoString sTable;

    if (!m_bNameTableLoaded || m_nRace != nRace || m_nGender != nGender)
    {
        UnloadNameTable();

        switch (nRace)
        {
        case NAMEGEN_RACE_ANIMAL:
            sTable = "animal";
            break;
        case NAMEGEN_RACE_FAMILIAR:
            sTable = "familiar";
            break;
        case NAMEGEN_RACE_CHINA:
            sTable = "china";
            break;
        case NAMEGEN_RACE_JAPAN:
            sTable = "japan";
            break;
        default:
            return CExoString("");
        }

        if (nRace != NAMEGEN_RACE_FAMILIAR && nRace != NAMEGEN_RACE_ANIMAL)
        {
            switch (nGender)
            {
            case NAMEGEN_GENDER_MALE:
                sTable = sTable + "m";
                break;
            case NAMEGEN_GENDER_FEMALE:
                sTable = sTable + "f";
                break;
            case NAMEGEN_GENDER_LAST:
                sTable = sTable + "l";
                break;
            default:
                return CExoString("");
            }
        }

        if (!LoadNameTable(sTable))
        {
            return CExoString("");
        }
        m_nRace = nRace;
        m_nGender = nGender;
    }
    return GetRandomName();
}
