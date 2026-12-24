#include <ctype.h>
#include <string.h>

#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"
#include "twodimarray.h"
#include "nwsobject.h"
#include "nwsvartable.h"
#include "swmain.h"
// PC 0x005AA6D0 GOG 0x005AA740 Xbox 0x00174C20
CSWGlobalVariableTable::~CSWGlobalVariableTable()
{
}
// PC 0x005AA740 GOG 0x005AA7B0 Xbox 0x00174C70
int CSWGlobalVariableTable::Hash(const CExoString& sIdentifier)
{
    const CExoString* pIdentifier;
    unsigned int nHash;
    int i;
    char cCharacter;

    pIdentifier = &sIdentifier;
    nHash = 0;
    for (i = 0; i < pIdentifier->GetLength(); i++)
    {
        cCharacter = (*pIdentifier)[i];
        nHash =
            m_anCRCTable[(nHash ^ toupper(cCharacter)) & 0xFF] ^ (nHash >> 8);
    }

    return nHash % 2365;
}
// PC 0x005AA7B0 GOG 0x005AA820 Xbox 0x00174CE0
int CSWGlobalVariableTable::AddIdentifier(const CExoString& sIdentifier,
                                          unsigned long nType,
                                          unsigned long nIndex)
{
    int nIdentifier;
    int nNextIdentifier;
    int nSteps;
    int nMaximumCollisionSteps;
    CSWGlobalVariable* pIdentifier;

    nIdentifier = Hash(sIdentifier);

    if (m_aIdentifiers[nIdentifier].m_szName[0] != 0)
    {
        nNextIdentifier = (nIdentifier + 1) % 2365;
        m_nCollisions++;
        nSteps = 1;

        if (nIdentifier != nNextIdentifier)
        {
            do
            {
                if (m_aIdentifiers[nNextIdentifier].m_szName[0] == 0)
                {
                    break;
                }

                nNextIdentifier = (nNextIdentifier + 1) % 2365;
                nSteps++;
            } while (nIdentifier != nNextIdentifier);

#ifndef _XBOX
            if (nIdentifier != nNextIdentifier)
            {
                nIdentifier = nNextIdentifier;
            }
#endif
        }
#ifdef _XBOX
        if (nIdentifier != nNextIdentifier)
        {
            nIdentifier = nNextIdentifier;
        }
        else
        {
            EXOXBOXASSERT(0);
        }
#endif

        nMaximumCollisionSteps = m_nMaximumCollisionSteps;
        m_nCollisionSteps += nSteps;
        if (nSteps > nMaximumCollisionSteps)
        {
            m_nMaximumCollisionSteps = nSteps;
        }
    }

    strcpy(m_aIdentifiers[nIdentifier].m_szName, sIdentifier.CStr());
    pIdentifier = &m_aIdentifiers[nIdentifier];
    pIdentifier->m_nType = nType;
    pIdentifier->m_nIndex = nIndex;

    return nIdentifier;
}
// PC 0x005AA860 GOG 0x005AA8D0 Xbox 0x00174DA0
int CSWGlobalVariableTable::AddIdentifierBoolean(const CExoString& sIdentifier)
{
    int nIndex = m_nBooleanCount;
    int nIdentifier = -1;
    if (nIndex < 900)
    {
        nIdentifier = AddIdentifier(sIdentifier, CSWGlobalVariable::TYPE_BOOLEAN, nIndex);
        m_nBooleanCount++;
    }
    return nIdentifier;
}
// PC 0x005AA890 GOG 0x005AA900 Xbox 0x00174DD0
int CSWGlobalVariableTable::AddIdentifierNumber(const CExoString& sIdentifier)
{
    int nIndex = m_nNumberCount;
    int nIdentifier = -1;
    if (nIndex < 1000)
    {
        nIdentifier = AddIdentifier(sIdentifier, CSWGlobalVariable::TYPE_NUMBER, nIndex);
        m_nNumberCount++;
    }
    return nIdentifier;
}
// PC 0x005AA8C0 GOG 0x005AA930 Xbox 0x00174E00
int CSWGlobalVariableTable::AddIdentifierLocation(const CExoString& sIdentifier)
{
    int nCount = m_nLocationCount;
    int nResult = -1;

    if (nCount < 100)
    {
        nResult = AddIdentifier(sIdentifier, CSWGlobalVariable::TYPE_LOCATION, nCount);
        m_nLocationCount++;
    }

    return nResult;
}
// PC 0x005AA8F0 GOG 0x005AA960 Xbox 0x00174E30
int CSWGlobalVariableTable::AddIdentifierString(const CExoString& sIdentifier)
{
    int nCount = m_nStringCount;
    int nResult = -1;

    if (nCount < 5)
    {
        nResult = AddIdentifier(sIdentifier, CSWGlobalVariable::TYPE_STRING, nCount);
        m_nStringCount++;
    }

    return nResult;
}
// PC 0x005AA920 GOG 0x005AA990 Xbox 0x00174E60
int CSWGlobalVariableTable::FindIdentifierIndex(const CExoString& sIdentifier)
{
    int nIdentifier = Hash(sIdentifier);

    if (m_aIdentifiers[nIdentifier].m_szName[0] != 0 &&
        !sIdentifier.CompareNoCase(m_aIdentifiers[nIdentifier].m_szName))
    {
        for (int i = (nIdentifier + 1) % 2365; nIdentifier != i;
             i = (i + 1) % 2365)
        {
            if (m_aIdentifiers[i].m_szName[0] == 0)
            {
                break;
            }

            if (sIdentifier.CompareNoCase(m_aIdentifiers[i].m_szName))
            {
                break;
            }
        }
        nIdentifier = i;
    }

    if (!sIdentifier.CompareNoCase(m_aIdentifiers[nIdentifier].m_szName))
    {
        return -1;
    }

    return nIdentifier;
}

// Dead code: not in the PC executable
int CSWGlobalVariableTable::GetBit(unsigned char* pValues, int nIndex)
{
    int nByte = nIndex / 8;
    int nBit = nIndex - 8 * nByte;
    return (pValues[nByte] >> (7 - nBit)) & 1;
}
// PC 0x005AA9B0 GOG 0x005AAA20 Xbox 0x00174EF0
void CSWGlobalVariableTable::SetBit(unsigned char* pValues, int nIndex,
                                    BOOL bValue)
{
    int nByte = nIndex / 8;
    int nBit = nIndex - 8 * nByte;
    char cMask = 1 << (7 - nBit);

    if (bValue)
    {
        pValues[nByte] |= cMask;
    }
    else
    {
        pValues[nByte] &= ~cMask;
    }
}
// PC 0x005AAA00 GOG 0x005AAA70 Xbox 0x00174F40
void CSWGlobalVariableTable::GetValueBoolean(const CExoString& sIdentifier,
                                             BOOL& bValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);
    int nValueIndex;

    bValue = FALSE;
    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var BOOLEAN '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_BOOLEAN)
        {
            CExoString sError;
            sError.Format("Script var '%s' is not BOOLEAN!",
                          sIdentifier.CStr());
        }
        else
        {
            nValueIndex = m_aIdentifiers[nIdentifier].m_nIndex;
            bValue = (m_aBooleanValues[nValueIndex / 8] >>
                      (8 * (nValueIndex / 8) - nValueIndex + 7)) &
                     1;
        }
    }
}
// PC 0x005AAB30 GOG 0x005AABA0 Xbox 0x00175000
void CSWGlobalVariableTable::GetValueNumber(const CExoString& sIdentifier,
                                            char& cValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);

    cValue = 0;
    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var NUMBER '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_NUMBER)
        {
            CExoString sError;
            sError.Format("Script var '%s' not a NUMBER!", sIdentifier.CStr());
        }
        else
        {
            cValue = m_acNumberValues[m_aIdentifiers[nIdentifier].m_nIndex];
        }
    }
}
// PC 0x005AAC40 GOG 0x005AACB0 Xbox 0x001750C0
void CSWGlobalVariableTable::GetValueLocation(const CExoString& sIdentifier,
                                              CScriptLocation& lValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);

    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var LOCATION '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_LOCATION)
        {
            CExoString sError;
            sError.Format("Script var '%s' not a LOCATION!",
                          sIdentifier.CStr());
        }
        else
        {
            lValue = m_aLocations[m_aIdentifiers[nIdentifier].m_nIndex];
        }
    }
}
// PC 0x005AAD50 GOG 0x005AADC0 Xbox 0x001751A0
void CSWGlobalVariableTable::GetValueString(const CExoString& sIdentifier,
                                            CExoString& sValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);

    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var STRING '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_STRING)
        {
            CExoString sError;
            sError.Format("Script var '%s' not a STRING!", sIdentifier.CStr());
        }
        else
        {
            sValue = m_asStrings[m_aIdentifiers[nIdentifier].m_nIndex];
        }
    }
}
// PC 0x005AAE60 GOG 0x005AAED0 Xbox 0x00175260
void CSWGlobalVariableTable::SetValueBoolean(const CExoString& sIdentifier,
                                             BOOL bValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);

    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var BOOLEAN '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_BOOLEAN)
        {
            CExoString sError;
            sError.Format("Script var '%s' not a BOOLEAN!", sIdentifier.CStr());
        }
        else
        {
            SetBit(m_aBooleanValues, m_aIdentifiers[nIdentifier].m_nIndex,
                   bValue);
        }
    }
}
// PC 0x005AAF70 GOG 0x005AAFE0 Xbox 0x00175300
void CSWGlobalVariableTable::SetValueNumber(const CExoString& sIdentifier,
                                            char cValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);

    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var NUMBER '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_NUMBER)
        {
            CExoString sError;
            sError.Format("Script var '%s' not a NUMBER!", sIdentifier.CStr());
        }
        else
        {
            m_acNumberValues[m_aIdentifiers[nIdentifier].m_nIndex] = cValue;
        }
    }
}
// PC 0x005AB080 GOG 0x005AB0F0 Xbox 0x001753B0
void CSWGlobalVariableTable::SetValueLocation(const CExoString& sIdentifier,
                                              const CScriptLocation& lValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);

    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var LOCATION '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_LOCATION)
        {
            CExoString sError;
            sError.Format("Script var '%s' not a LOCATION!",
                          sIdentifier.CStr());
        }
        else
        {
            m_aLocations[m_aIdentifiers[nIdentifier].m_nIndex] = lValue;
        }
    }
}
// PC 0x005AB190 GOG 0x005AB200 Xbox 0x00175490
void CSWGlobalVariableTable::SetValueString(const CExoString& sIdentifier,
                                            const CExoString& sValue)
{
    int nIdentifier = FindIdentifierIndex(sIdentifier);

    if (nIdentifier < 0)
    {
        CExoString sError;
        sError.Format("Script var STRING '%s' not in catalogue!",
                      sIdentifier.CStr());
    }
    else
    {
        if (m_aIdentifiers[nIdentifier].m_nType != CSWGlobalVariable::TYPE_STRING)
        {
            CExoString sError;
            sError.Format("Script var '%s' not a STRING!", sIdentifier.CStr());
        }
        else
        {
            m_asStrings[m_aIdentifiers[nIdentifier].m_nIndex] = sValue;
        }
    }
}
// PC 0x005AB2A0 GOG 0x005AB310 Xbox 0x00175550
void CSWGlobalVariableTable::WriteTable(const CExoString& sFileName,
                                       BOOL bWriteCatalogue)
{
    unsigned char aBooleanValues[113];
    char acNumberValues[1000];
    CScriptLocation aLocations[100];
    CExoString asStrings[5];
    CExoString sAlias;
    CResStruct sTop;
    CResStruct sEntry;
    CResStruct sString;
    CResList lBooleans;
    CResList lNumbers;
    CResList lLocations;
    CResList lStrings;
    CResList lValues;
    CResList* pCatalogue;

    int nAliasEnd = sFileName.Find(":");
    if (nAliasEnd != -1)
    {
        sAlias = sFileName.Left(nAliasEnd + 1);
    }

    CResGFF* pRes = new CResGFF;
    pRes->CreateGFFFile(&sTop, "GVT ", "V2.0");

    if (bWriteCatalogue)
    {
        pRes->AddList(&lBooleans, &sTop, "CatBoolean");
        pRes->AddList(&lNumbers, &sTop, "CatNumber");
        pRes->AddList(&lLocations, &sTop, "CatLocation");
        pRes->AddList(&lStrings, &sTop, "CatString");
    }

    memset(aBooleanValues, 0, sizeof(aBooleanValues));
    memset(acNumberValues, 0, sizeof(acNumberValues));
    int nBoolean = 0;
    int nNumber = 0;
    int nLocation = 0;
    int nString = 0;

    for (int i = 0; i < 2365; i++)
    {
        if (m_aIdentifiers[i].m_szName[0] != 0)
        {
            switch (m_aIdentifiers[i].m_nType)
            {
            case CSWGlobalVariable::TYPE_BOOLEAN:
                {
                    int nIndex = m_aIdentifiers[i].m_nIndex;
                    int nByte = nIndex / 8;
                    int nBit = nIndex - 8 * nByte;
                    BOOL bValue = (m_aBooleanValues[nByte] >> (7 - nBit)) & 1;
                    SetBit(aBooleanValues, nBoolean, bValue);
                    pCatalogue = &lBooleans;
                    nBoolean++;
                }
                break;
            case CSWGlobalVariable::TYPE_NUMBER:
                acNumberValues[nNumber] =
                    m_acNumberValues[m_aIdentifiers[i].m_nIndex];
                pCatalogue = &lNumbers;
                nNumber++;
                break;
            case CSWGlobalVariable::TYPE_LOCATION:
                aLocations[nLocation] =
                    m_aLocations[m_aIdentifiers[i].m_nIndex];
                pCatalogue = &lLocations;
                nLocation++;
                break;
            case CSWGlobalVariable::TYPE_STRING:
                asStrings[nString] =
                    m_asStrings[m_aIdentifiers[i].m_nIndex];
                pCatalogue = &lStrings;
                nString++;
                break;
#ifdef _XBOX
            default:
                EXOXBOXASSERT(0);
                break;
#endif
            }

            if (bWriteCatalogue)
            {
                pRes->AddListElement(&sEntry, pCatalogue, 0);
                pRes->WriteFieldCExoString(&sEntry,
                                          m_aIdentifiers[i].m_szName,
                                          "Name");
            }
        }
    }

    pRes->WriteFieldVOID(&sTop, aBooleanValues, m_nBooleanCount / 8 + 1,
                         "ValBoolean");
    pRes->WriteFieldVOID(&sTop, acNumberValues, m_nNumberCount, "ValNumber");
    pRes->WriteFieldVOID(&sTop, aLocations, sizeof(aLocations), "ValLocation");
    pRes->AddList(&lValues, &sTop, "ValString");
    for (int i = 0; i < nString; i++)
    {
        pRes->AddListElement(&sString, &lValues, 0);
        pRes->WriteFieldCExoString(&sString, asStrings[i], "String");
    }

    pRes->WriteGFFFile(sFileName, 0);
    delete pRes;
    if (sAlias == "REBOOTDATA:")
    {
        g_pExoResMan->CreateSignatureFile(sFileName, 0, 0, 0);
    }
}
// PC 0x005AB7E0 GOG 0x005AB850 Xbox 0x001759F0
void CSWGlobalVariableTable::ReadTableWithoutCatalogue(CResGFF* pRes,
                                                      CResStruct& sStruct)
{
    unsigned char aBooleanValues[113];
    char acNumberValues[1000];
    CScriptLocation aLocations[100];
    CExoString asStrings[5];
    CResList lStrings;
    CResStruct sString;
    BOOL bSuccess;
    char cDefault = 0;

    memset(aBooleanValues, 0, sizeof(aBooleanValues));
    memset(acNumberValues, 0, sizeof(acNumberValues));
    pRes->ReadFieldVOID(&sStruct, aBooleanValues, sizeof(aBooleanValues),
                        "ValBoolean", bSuccess, &cDefault);
    pRes->ReadFieldVOID(&sStruct, acNumberValues, sizeof(acNumberValues),
                        "ValNumber", bSuccess, &cDefault);
    pRes->ReadFieldVOID(&sStruct, aLocations, sizeof(aLocations),
                        "ValLocation", bSuccess, &cDefault);

    int nString = 0;
    if (pRes->GetList(&lStrings, &sStruct, "ValString"))
    {
        nString = pRes->GetListCount(&lStrings) > 5 ?
                      5 : pRes->GetListCount(&lStrings);
        for (int i = 0; i < nString; i++)
        {
            pRes->GetListElement(&sString, &lStrings, i);
            asStrings[i] = pRes->ReadFieldCExoString(&sString, "String",
                                                     bSuccess);
        }
    }

    int nBoolean = 0;
    int nNumber = 0;
    int nLocation = 0;

    for (int i = 0; i < 2365; i++)
    {
        if (m_aIdentifiers[i].m_szName[0] != 0)
        {
            switch (m_aIdentifiers[i].m_nType)
            {
            case CSWGlobalVariable::TYPE_BOOLEAN:
                {
                    int nByte = nBoolean / 8;
                    int nBit = nBoolean - 8 * nByte;
                    BOOL bValue = (aBooleanValues[nByte] >> (7 - nBit)) & 1;
                    SetBit(m_aBooleanValues, m_aIdentifiers[i].m_nIndex,
                           bValue);
                }
                nBoolean++;
                break;
            case CSWGlobalVariable::TYPE_NUMBER:
                m_acNumberValues[m_aIdentifiers[i].m_nIndex] =
                    acNumberValues[nNumber++];
                break;
            case CSWGlobalVariable::TYPE_LOCATION:
                m_aLocations[m_aIdentifiers[i].m_nIndex] =
                    aLocations[nLocation++];
                break;
            case CSWGlobalVariable::TYPE_STRING:
                m_asStrings[m_aIdentifiers[i].m_nIndex] =
                    asStrings[nString++];
                break;
#ifdef _XBOX
            default:
                EXOXBOXASSERT(0);
                break;
#endif
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWGlobalVariableTable::ClearValues()
{
    memset(m_aBooleanValues, 0, sizeof(m_aBooleanValues));
    memset(m_acNumberValues, 0, sizeof(m_acNumberValues));
    memset(m_aLocations, 0, sizeof(m_aLocations));
    memset(m_asStrings, 0, sizeof(m_asStrings));
}
// PC 0x005ABB70 GOG 0x005ABBE0 Xbox 0x00175D60
void CSWGlobalVariableTable::ReadTableWithCatalogue(CResGFF* pRes,
                                                   CResStruct& sStruct)
{
    unsigned char aBooleanValues[113];
    char acNumberValues[1000];
    CScriptLocation aLocations[100];
    CExoString asStrings[5];
    CExoString sName;
    CResList lCatalogue;
    CResStruct sEntry;
    CResList lStrings;
    CResStruct sString;
    BOOL bSuccess;
    int nIdentifier;
    int i;
    char cDefault = 0;

    ClearValues();
    memset(aBooleanValues, 0, sizeof(aBooleanValues));
    memset(acNumberValues, 0, sizeof(acNumberValues));
    pRes->ReadFieldVOID(&sStruct, aBooleanValues, sizeof(aBooleanValues),
                        "ValBoolean", bSuccess, &cDefault);
    if (bSuccess)
    {
        pRes->GetList(&lCatalogue, &sStruct, "CatBoolean");
        for (i = 0; i < (int)pRes->GetListCount(&lCatalogue); i++)
        {
            pRes->GetListElement(&sEntry, &lCatalogue, i);
            sName = pRes->ReadFieldCExoString(&sEntry, "Name", bSuccess);
            if (bSuccess && sName != "")
            {
                nIdentifier = FindIdentifierIndex(sName);
                if (nIdentifier < 0)
                {
                    nIdentifier = AddIdentifierBoolean(sName);
                    if (nIdentifier < 0)
                    {
                        CExoString sError;
                        sError.Format("ReadTableWithCat(): BOOLEAN '%s' won't fit!",
                                      sName.CStr());
                    }
                }
                int nByte = i / 8;
                int nBit = i - 8 * nByte;
                BOOL bValue = (aBooleanValues[nByte] >> (7 - nBit)) & 1;
                SetBit(m_aBooleanValues, m_aIdentifiers[nIdentifier].m_nIndex,
                       bValue);
            }
        }
    }

    pRes->ReadFieldVOID(&sStruct, acNumberValues, sizeof(acNumberValues),
                        "ValNumber", bSuccess, &cDefault);
    if (bSuccess)
    {
        pRes->GetList(&lCatalogue, &sStruct, "CatNumber");
        for (i = 0; i < (int)pRes->GetListCount(&lCatalogue); i++)
        {
            pRes->GetListElement(&sEntry, &lCatalogue, i);
            sName = pRes->ReadFieldCExoString(&sEntry, "Name", bSuccess);
            if (bSuccess && sName != "")
            {
                nIdentifier = FindIdentifierIndex(sName);
                if (nIdentifier < 0)
                {
                    nIdentifier = AddIdentifierNumber(sName);
                    if (nIdentifier < 0)
                    {
                        CExoString sError;
                        sError.Format("ReadTableWithCat(): NUMBER '%s' won't fit!",
                                      sName.CStr());
                    }
                }
                m_acNumberValues[m_aIdentifiers[nIdentifier].m_nIndex] =
                    acNumberValues[i];
            }
        }
    }

    pRes->ReadFieldVOID(&sStruct, aLocations, sizeof(aLocations),
                        "ValLocation", bSuccess, &cDefault);
    if (bSuccess)
    {
        pRes->GetList(&lCatalogue, &sStruct, "CatLocation");
        for (i = 0; i < (int)pRes->GetListCount(&lCatalogue); i++)
        {
            pRes->GetListElement(&sEntry, &lCatalogue, i);
            sName = pRes->ReadFieldCExoString(&sEntry, "Name", bSuccess);
            if (bSuccess && sName != "")
            {
                nIdentifier = FindIdentifierIndex(sName);
                if (nIdentifier < 0)
                {
                    nIdentifier = AddIdentifierLocation(sName);
                    if (nIdentifier < 0)
                    {
                        CExoString sError;
                        sError.Format("ReadTableWithCat(): LOCATION '%s' won't fit!",
                                      sName.CStr());
                    }
                }
                m_aLocations[m_aIdentifiers[nIdentifier].m_nIndex] =
                    aLocations[i];
            }
        }
    }

    if (pRes->GetList(&lStrings, &sStruct, "ValString"))
    {
        int nString = pRes->GetListCount(&lStrings) > 5 ?
                          5 : pRes->GetListCount(&lStrings);
        for (i = 0; i < nString; i++)
        {
            pRes->GetListElement(&sString, &lStrings, i);
            asStrings[i] = pRes->ReadFieldCExoString(&sString, "String",
                                                     bSuccess);
        }

        pRes->GetList(&lCatalogue, &sStruct, "CatString");
        for (i = 0; i < (int)pRes->GetListCount(&lCatalogue); i++)
        {
            pRes->GetListElement(&sEntry, &lCatalogue, i);
            sName = pRes->ReadFieldCExoString(&sEntry, "Name", bSuccess);
            if (bSuccess && sName != "")
            {
                nIdentifier = FindIdentifierIndex(sName);
                if (nIdentifier < 0)
                {
                    nIdentifier = AddIdentifierString(sName);
                    if (nIdentifier < 0)
                    {
                        CExoString sError;
                        sError.Format("ReadTableWithCat(): STRING '%s' won't fit!",
                                      sName.CStr());
                    }
                }
                m_asStrings[m_aIdentifiers[nIdentifier].m_nIndex] =
                    asStrings[i];
            }
        }
    }
}
// PC 0x005AC4D0 GOG 0x005AC540 Xbox 0x001765C0
BOOL CSWGlobalVariableTable::ReadTable(const CExoString& sFileName)
{
    CResStruct sTop;
    CResList lCatalogue;

    CResGFF* pRes = new CResGFF(0, "GVT ", sFileName);
    if (pRes == NULL || !pRes->m_bLoaded)
    {
#ifdef _XBOX
        HandleLoadError(0xA3A8);
#else
        HandleLoadError(0xBE76);
#endif
        delete pRes;
        return FALSE;
    }

    pRes->GetTopLevelStruct(&sTop);
    if (pRes->GetList(&lCatalogue, &sTop, "CatBoolean"))
    {
        ReadTableWithCatalogue(pRes, sTop);
    }
    else
    {
        ReadTableWithoutCatalogue(pRes, sTop);
    }
    delete pRes;
    return TRUE;
}

// Dead code: not in the PC executable
void CSWGlobalVariableTable::GetPerformanceInfo(int& nIdentifiers, int& nCollisions,
                                                int& nAverageCollisionSteps,
                                                int& nMaximumCollisionSteps)
{
    nIdentifiers = m_nBooleanCount + m_nNumberCount + m_nLocationCount;
    nCollisions = m_nCollisions;
    nMaximumCollisionSteps = m_nMaximumCollisionSteps;
    nAverageCollisionSteps = m_nCollisionSteps / nIdentifiers;
}
// PC 0x005AC600 GOG 0x005AC670 Xbox 0x001766A0
void CSWGlobalVariableTable::Save(const CExoString& sDirectory)
{
    CExoString sFileName = sDirectory + "\\" + "GLOBALVARS";

    WriteTable(sFileName, TRUE);
}
// PC 0x005AC6D0 GOG 0x005AC740 Xbox 0x00176720
BOOL CSWGlobalVariableTable::Load()
{
    CExoString sFileName("GLOBALVARS");

    return ReadTable(sFileName);
}
// PC 0x005AC740 GOG 0x005AC7B0 Xbox 0x001767F0
void CSWGlobalVariableTable::ReadCatalogue(const CResRef& cResRef)
{
    C2DA cCatalogue(cResRef, TRUE);
    CExoString sName;
    CExoString sType;

    if (cCatalogue.Load2DArray())
    {
        for (int i = 0; i < cCatalogue.m_nNumRows; i++)
        {
            if (cCatalogue.GetCExoStringEntry(i, "Name", &sName))
            {
                if (sName.GetLength() < 22)
                {
                    if (cCatalogue.GetCExoStringEntry(i, "Type", &sType))
                    {
                        if (FindIdentifierIndex(sName) < 0)
                        {
                            int nIdentifier = 0;

                            if (sType.CompareNoCase("BOOLEAN"))
                            {
                                nIdentifier = AddIdentifierBoolean(sName);
                            }
                            else if (sType.CompareNoCase("NUMBER"))
                            {
                                nIdentifier = AddIdentifierNumber(sName);
                            }
                            else if (sType.CompareNoCase("LOCATION"))
                            {
                                nIdentifier = AddIdentifierLocation(sName);
                            }
                            else if (sType.CompareNoCase("STRING"))
                            {
                                nIdentifier = AddIdentifierString(sName);
                            }
                            else
                            {
                                CExoString sError;
                                sError.Format("Script var '%s' has bad type in catalogue!",
                                              sName.CStr());
                            }

                            if (nIdentifier < 0)
                            {
                                CExoString sError;
                                sError.Format("Script var '%s' '%s' won't fit in table!",
                                              sType.CStr(), sName.CStr());
                            }
                        }
                        else
                        {
                            CExoString sError;
                            sError.Format("Script var '%s' duplicated in catalogue!",
                                          sName.CStr());
                        }
                    }
                }
                else
                {
                    CExoString sError;
                    sError.Format("Script var '%s' longer than %d letters!",
                                  sName.CStr(), 21);
                }
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWGlobalVariableTable::ClearIdentifiers()  // Xbox 0x00176760
{
    memset(m_aIdentifiers, 0, sizeof(m_aIdentifiers));
    m_nBooleanCount = 0;
    m_nNumberCount = 0;
    m_nLocationCount = 0;
    m_nStringCount = 0;
    m_nCollisions = 0;
    m_nCollisionSteps = 0;
    m_nMaximumCollisionSteps = 0;
    ClearValues();
}
// PC 0x005ACA70 GOG 0x005ACAE0 Xbox 0x00176A70
CSWGlobalVariableTable::CSWGlobalVariableTable()
{
    unsigned int nCRC;
    int i;

    for (unsigned int nValue = 0; nValue <= 0xFF; nValue++)
    {
        nCRC = nValue;
        for (i = 8; i != 0; i--)
        {
            if (nCRC & 1)
            {
                nCRC = (nCRC >> 1) ^ 0xEDB88320;
            }
            else
            {
                nCRC >>= 1;
            }
        }
        m_anCRCTable[nValue] = nCRC;
    }

    ClearIdentifiers();
}
