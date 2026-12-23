#include "exobase.h"
#include "exoresman.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "clientexoappinternal.h"
#include "exotlktable.h"
#include "gameobjectarray.h"
#include "nwmessage.h"
#define NWSMESSAGE_DEBUG 0
// PC 0x005A0AF0 GOG 0x005A0B60 Xbox 0x0027DC00
OBJECT_ID CSWSMessage::ReadOBJECTIDServer()
{
    unsigned long nOldIndex = m_nReadBufferPtr;
    unsigned long nNewIndex = nOldIndex + 4;
    OBJECT_ID oidObject;

    if (nNewIndex > m_nReadBufferSize)
    {
        oidObject = 0;
    }
    else
    {
        unsigned long* pValue = (unsigned long*)(m_pnReadBuffer + nOldIndex);
        oidObject = *pValue & 0x7FFFFFFF;
    }
    m_nReadBufferPtr = nNewIndex;
    return oidObject;
}
// PC 0x005A0B20 GOG 0x005A0B90 Xbox 0x0027DC30
void CSWSMessage::WriteOBJECTIDServer(OBJECT_ID oidObject)
{
    if (m_nWriteBufferPtr + 4 > m_nWriteBufferSize)
    {
        ExtendWriteBuffer(4);
    }
    if (oidObject != CGameObjectArray::INVALIDOBJID)
    {
        oidObject |= CGameObjectArray::LISTTYPE_MASK;
    }
    OBJECT_ID* pValue = (OBJECT_ID*)(m_pnWriteBuffer + m_nWriteBufferPtr);
    *pValue = oidObject;
    m_nWriteBufferPtr += 4;
    m_nTotalBytesWritten += 4;
}
// PC 0x005A0B70 GOG 0x005A0BE0 Xbox 0x0027DC80
void CSWSMessage::WriteCExoLocStringServer(CExoLocString& lsString,
                                           unsigned char nGender)
{
    CExoString sString;
    int nPlayerLanguage;
    int nModuleLanguage;
    unsigned char nStringGender;

    if (g_pAppManager->m_pServerExoApp == NULL)
    {
        return;
    }
    nPlayerLanguage =
        g_pAppManager->m_pServerExoApp->GetPlayerLanguage(m_dwPlayerID);
    nModuleLanguage = g_pAppManager->m_pServerExoApp->GetModuleLanguage();

    if (lsString.GetStringLoc(nPlayerLanguage, &sString, nGender))
    {
        if (m_nWriteBufferPtr + sString.GetLength() + 4 > m_nWriteBufferSize)
        {
            ExtendWriteBuffer(sString.GetLength() + 4);
        }
        WriteBOOL(FALSE);
        WriteCExoString(sString);
        return;
    }
    if (nPlayerLanguage != 0 && lsString.GetStringLoc(0, &sString, nGender))
    {
        if (m_nWriteBufferPtr + sString.GetLength() + 4 > m_nWriteBufferSize)
        {
            ExtendWriteBuffer(sString.GetLength() + 4);
        }
        WriteBOOL(FALSE);
        WriteCExoString(sString);
        return;
    }
    if (nModuleLanguage != nPlayerLanguage && nModuleLanguage != 0 &&
        lsString.GetStringLoc(nModuleLanguage, &sString, nGender))
    {
        if (m_nWriteBufferPtr + sString.GetLength() + 4 > m_nWriteBufferSize)
        {
            ExtendWriteBuffer(sString.GetLength() + 4);
        }
        WriteBOOL(FALSE);
        WriteCExoString(sString);
        return;
    }
    if (lsString.GetString(0, &nPlayerLanguage, &sString, &nStringGender))
    {
        if (m_nWriteBufferPtr + sString.GetLength() + 4 > m_nWriteBufferSize)
        {
            ExtendWriteBuffer(sString.GetLength() + 4);
        }
        WriteBOOL(FALSE);
        WriteCExoString(sString);
        return;
    }
    if ((int)lsString.m_dwStringRef != -1)
    {
        if (m_nWriteBufferPtr + 9 > m_nWriteBufferSize)
        {
            ExtendWriteBuffer(9);
        }
        WriteBOOL(TRUE);
        WriteBYTE(nGender, 8);
        unsigned long nStrRef = lsString.m_dwStringRef;
        WriteDWORD(nStrRef);
    }
    else
    {
        if (m_nWriteBufferPtr + sString.GetLength() > m_nWriteBufferSize)
        {
            ExtendWriteBuffer(sString.GetLength());
        }
        WriteBOOL(FALSE);
        WriteCExoString(sString);
    }
}
// PC 0x005A0E70 GOG 0x005A0EE0 Xbox 0x0027DEE0
BOOL CSWSMessage::GetLocStringServer(unsigned long nPlayerId,
                                     CExoLocString& lsFirst,
                                     CExoLocString& lsSecond,
                                     CExoString& sResult, unsigned char nGender)
{
    CExoString sFirst;
    CExoString sSecond;
    int nPlayerLanguage;

    sResult = "";
    if (g_pAppManager->m_pServerExoApp == NULL)
    {
        return FALSE;
    }
    nPlayerLanguage =
        g_pAppManager->m_pServerExoApp->GetPlayerLanguage(nPlayerId);
    lsFirst.GetString(nPlayerLanguage, &sFirst, nGender);
    lsSecond.GetString(nPlayerLanguage, &sSecond, nGender);
    if (sSecond.IsEmpty() || sFirst.IsEmpty())
    {
        sResult = sFirst + sSecond;
    }
    else
    {
        CExoString sSpace(" ");
        sResult = sFirst + sSpace + sSecond;
    }
    return TRUE;
}
// PC 0x005A1020 GOG 0x005A1090 Xbox 0x0027E010
BOOL CSWSMessage::GetLocStringServerTime(unsigned long nPlayerId,
                                         CExoLocString& lsString,
                                         CExoString& sResult, float& fTime,
                                         unsigned char nGender)
{
    CExoString sFirst;
    CExoString sSecond;
    STR_RES strRes;
    int nPlayerLanguage;
    int nModuleLanguage;
    unsigned char nStringGender;

    sResult = "";
    fTime = 0.0f;
    if (NWSMESSAGE_DEBUG)
    {
        EXOLOG("CNWSMessage: loc string %d\n", GetLocStringServer(nPlayerId, lsString, lsString, sResult, nGender));
    }
    if (g_pAppManager->m_pServerExoApp == NULL)
    {
        return FALSE;
    }
    nPlayerLanguage =
        g_pAppManager->m_pServerExoApp->GetPlayerLanguage(nPlayerId);
    nModuleLanguage = g_pAppManager->m_pServerExoApp->GetModuleLanguage();
    if (!lsString.GetStringLoc(nPlayerLanguage, &sResult, nGender) &&
        (nPlayerLanguage == 0 ||
         !lsString.GetStringLoc(0, &sResult, nGender)) &&
        (nModuleLanguage == nPlayerLanguage || nModuleLanguage == 0 ||
         !lsString.GetStringLoc(nModuleLanguage, &sResult, nGender)) &&
        !lsString.GetString(0, &nPlayerLanguage, &sResult, &nStringGender))
    {
        if (lsString.m_dwStringRef != 0xFFFFFFFF)
        {
            g_pTlkTable->Fetch(lsString.m_dwStringRef, strRes, nStringGender);
            sResult = strRes.m_sString;
            fTime = strRes.m_fSoundLength + fTime;
        }
    }
    return TRUE;
}
