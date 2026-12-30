///////////////////////////////////////////////////////////////////////////////
//  cgameeffect.cpp
//
//  An effect applied to a game object.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "cgameeffect.h"
#include "cgameobject.h"
#include "CCreature.h"
#include "cappbase.h"
#include "worldtimer.h"
#include "resgff.h"

const unsigned short CGameEffect::DURATION_TYPE_INSTANTANEOUS = 0;
const unsigned short CGameEffect::DURATION_TYPE_EQUIPPED = 3;
const unsigned short CGameEffect::DURATION_TYPE_TEMPORARY = 1;
const unsigned short CGameEffect::DURATION_TYPE_PERMANENT = 2;
const unsigned short CGameEffect::DURATION_TYPE_INNATE = 4;
const unsigned short CGameEffect::DURATION_TYPE_HEARTBEAT = 5;
const unsigned short CGameEffect::DURATION_TYPE_TEMPORARY2 = 6;
const unsigned short CGameEffect::DURATION_TYPE_HEARTBEAT2 = 7;

unsigned __int64 CGameEffect::m_nNextID = 1;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0050F480
CGameEffect::CGameEffect(BOOL bCreateNewID)
{
    if (bCreateNewID == TRUE)
    {
        m_nID = m_nNextID++;
    }
    else
    {
        m_nID = 0;
    }

    m_bExpose = bCreateNewID;
    m_bShowIcon = bCreateNewID;
    m_bSkipOnLoad = FALSE;
    m_nType = 0;
    m_nSubType = 0;
    m_fDuration = 0.0f;
    m_nExpiryCalendarDay = 0;
    m_nExpiryTimeOfDay = 0;
    m_oidCreator = 0xFFFFFFFF;
    m_nSpellId = 0xFFFFFFFF;
    m_bShowFloaties = TRUE;
    m_pLinkLeft = NULL;
    m_pLinkRight = NULL;
    m_bBeingRemoved = FALSE;
    m_nEffectiveDamage = 0;

    memset(m_nParamInteger, 0, sizeof(m_nParamInteger));
    memset(m_fParamFloat, 0, sizeof(m_fParamFloat));

    int nLocation;
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_STRINGS; nLocation++)
    {
        m_sParamString[nLocation] = "";
    }
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_OBJECTS; nLocation++)
    {
        m_oidParamObjectID[nLocation] = 0xFFFFFFFF;
    }

    m_fHeartbeatInterval = 0.0f;
    m_nHeartbeatCalendarDay = 0;
    m_nHeartbeatTimeOfDay = 0;
    m_fDelay = 0.0f;
    m_nDelayCalendarDay = 0;
    m_nDelayTimeOfDay = 0;
    m_bScripted = FALSE;
    m_fOverrideDuration = 0.0f;
    m_bImmediatePulse = FALSE;
    m_nManagedFloatyID = 0;
    m_bKeepBlockEffect = FALSE;
    m_n2DAEffect = -1;
    m_nRowIndex = -1;
    m_nGemSlot = -1;
}

// PC 0x0050F630
CGameEffect::CGameEffect(CGameEffect* pParent, BOOL bCopyIconVisibility)
{
    m_nID = 0;
    m_bExpose = FALSE;
    m_bShowIcon = FALSE;
    m_nType = 0;
    m_nSubType = 0;
    m_fDuration = 0.0f;
    m_nExpiryCalendarDay = 0;
    m_nExpiryTimeOfDay = 0;
    m_oidCreator = 0xFFFFFFFF;
    m_nSpellId = 0xFFFFFFFF;
    m_pLinkLeft = NULL;
    m_pLinkRight = NULL;
    m_nEffectiveDamage = 0;
    m_bShowFloaties = TRUE;

    memset(m_nParamInteger, 0, sizeof(m_nParamInteger));
    memset(m_fParamFloat, 0, sizeof(m_fParamFloat));

    int nLocation;
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_STRINGS; nLocation++)
    {
        m_sParamString[nLocation] = "";
    }
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_OBJECTS; nLocation++)
    {
        m_oidParamObjectID[nLocation] = 0xFFFFFFFF;
    }

    if (pParent)
    {
        if (bCopyIconVisibility)
        {
            m_bShowIcon = pParent->m_bShowIcon;
        }
        m_nID = pParent->GetID();
        m_nSubType = pParent->m_nSubType;
        m_fDuration = pParent->GetDuration();
        m_nExpiryCalendarDay = pParent->m_nExpiryCalendarDay;
        m_nExpiryTimeOfDay = pParent->m_nExpiryTimeOfDay;
        m_oidCreator = pParent->GetCreator();
        m_nSpellId = pParent->GetSpellId();
        m_nEffectiveDamage = pParent->m_nEffectiveDamage;
        m_bScripted = pParent->m_bScripted;
        m_bImmediatePulse = pParent->m_bImmediatePulse;
        m_bKeepBlockEffect = pParent->m_bKeepBlockEffect;
        m_bSkipOnLoad = FALSE;
    }
}

// PC 0x0050F7D0
CGameEffect::~CGameEffect()
{
    if (m_pLinkLeft)
    {
        delete m_pLinkLeft;
        m_pLinkLeft = NULL;
    }

    if (m_pLinkRight)
    {
        delete m_pLinkRight;
        m_pLinkRight = NULL;
    }
}

// PC 0x0050F860
int CGameEffect::GetInteger(int nStorageLocation)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_INTEGERS);
    return m_nParamInteger[nStorageLocation];
}

//
//
//
//
//
//

// PC 0x0050F8A0
void CGameEffect::SetInteger(int nStorageLocation, int nValue)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_INTEGERS);
    m_nParamInteger[nStorageLocation] = nValue;
}

//
//
//
//
//

// PC 0x0050F8F0
float CGameEffect::GetFloat(int nStorageLocation)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_FLOATS);
    return m_fParamFloat[nStorageLocation];
}

//
//
//
//
//

// PC 0x0050F930
void CGameEffect::SetFloat(int nStorageLocation, float fValue)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_FLOATS);
    m_fParamFloat[nStorageLocation] = fValue;
}

//
//
//
//
//

// PC 0x0050F970
const CObjectId& CGameEffect::GetObjectID(int nStorageLocation)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_OBJECTS);
    return m_oidParamObjectID[nStorageLocation];
}

//
//
//
//
//

// PC 0x0050F9B0
void CGameEffect::SetObjectID(int nStorageLocation, const CObjectId& oidValue)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_OBJECTS);
    m_oidParamObjectID[nStorageLocation] = oidValue;
}

//
//
//
//
//

// PC 0x0050FA00
const CExoString& CGameEffect::GetString(int nStorageLocation)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_STRINGS);
    return m_sParamString[nStorageLocation];
}

//
//
//
//
//

// PC 0x0050FA40
void CGameEffect::SetString(int nStorageLocation, const CExoString& sString)
{
    EXOASSERT(nStorageLocation >= 0 && nStorageLocation < GAMEEFFECT_NUM_STRINGS);
    m_sParamString[nStorageLocation] = sString;
}

// PC 0x0050FA80
void CGameEffect::SetExpiryTime(unsigned long nCalendarDayExpiry, unsigned long nTimeOfDayExpiry)
{
    m_nExpiryCalendarDay = nCalendarDayExpiry;
    m_nExpiryTimeOfDay = nTimeOfDayExpiry;
}

// PC 0x0050FAA0
void CGameEffect::GetExpiryTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay)
{
    *pCalendarDay = m_nExpiryCalendarDay;
    *pTimeOfDay = m_nExpiryTimeOfDay;
}

// PC 0x0050FAC0
void CGameEffect::AddToExpiryTime(float fSeconds, BOOL bShortLimit)
{
    unsigned long nExpiryTimeOfDay = m_nExpiryTimeOfDay;
    CWorldTimer* pTimer;
    if (m_bScripted)
    {
        pTimer = g_pAppBase->GetWorldTimer();
    }
    else
    {
        pTimer = g_pAppBase->GetGameTimer();
    }

    unsigned long nCalendarDay = 0;
    unsigned long nTimeOfDay = 0;
    pTimer->GetWorldTime(&nCalendarDay, &nTimeOfDay);

    unsigned long nTimeLeft = nExpiryTimeOfDay - nTimeOfDay;
    float fDuration = (float)nTimeLeft / (float)CWorldTimer::MILLISECONDS_IN_SECOND + fSeconds;
    if (bShortLimit && fDuration > 5.0f)
    {
        fDuration = 5.0f;
    }
    else if (fDuration > 20.0f)
    {
        fDuration = 20.0f;
    }

    unsigned long nAddCalendarDay = pTimer->GetCalendarDayFromSeconds(fDuration);
    unsigned long nAddTimeOfDay = pTimer->GetTimeOfDayFromSeconds(fDuration);
    unsigned long nNewCalendarDay = 0;
    unsigned long nNewTimeOfDay = 0;
    pTimer->AddWorldTimes(nCalendarDay, nTimeOfDay, nAddCalendarDay, nAddTimeOfDay, &nNewCalendarDay, &nNewTimeOfDay);

    m_fDuration = fDuration;
    SetExpiryTime(nNewCalendarDay, nNewTimeOfDay);
}

// PC 0x0050FBE0
void CGameEffect::GetNextHeartbeatTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay)
{
    *pCalendarDay = m_nHeartbeatCalendarDay;
    *pTimeOfDay = m_nHeartbeatTimeOfDay;
}

// PC 0x0050FC00
void CGameEffect::SetNextHeartbeatTime(unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    m_nHeartbeatCalendarDay = nCalendarDay;
    m_nHeartbeatTimeOfDay = nTimeOfDay;
}

// PC 0x0050FC20
void CGameEffect::GetDelayTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay)
{
    *pCalendarDay = m_nDelayCalendarDay;
    *pTimeOfDay = m_nDelayTimeOfDay;
}

// PC 0x0050FC40
void CGameEffect::SetDelayTime(unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    m_nDelayCalendarDay = nCalendarDay;
    m_nDelayTimeOfDay = nTimeOfDay;
}

// PC 0x0050FC60
void CGameEffect::CopyEffect(const CGameEffect* pEffect, BOOL bIgnoreArrayLists)
{
    if (pEffect)
    {
        if (m_nID == 0)
        {
            m_nID = pEffect->GetID();
        }

        m_nType = pEffect->m_nType;
        m_nSubType = pEffect->m_nSubType;
        m_bExpose = pEffect->m_bExpose;
        m_bShowIcon = pEffect->m_bShowIcon;
        m_fDuration = pEffect->GetDuration();
        m_nExpiryCalendarDay = pEffect->m_nExpiryCalendarDay;
        m_nExpiryTimeOfDay = pEffect->m_nExpiryTimeOfDay;
        m_oidCreator = pEffect->GetCreator();
        m_nSpellId = pEffect->m_nSpellId;
        m_nEffectiveDamage = pEffect->m_nEffectiveDamage;
        m_bScripted = pEffect->m_bScripted;
        m_bImmediatePulse = pEffect->m_bImmediatePulse;
        m_bKeepBlockEffect = pEffect->m_bKeepBlockEffect;
        m_fHeartbeatInterval = pEffect->GetHeartbeatInterval();
        m_nHeartbeatCalendarDay = pEffect->m_nHeartbeatCalendarDay;
        m_nHeartbeatTimeOfDay = pEffect->m_nHeartbeatTimeOfDay;
        m_n2DAEffect = pEffect->m_n2DAEffect;
        m_nRowIndex = pEffect->m_nRowIndex;

        if (pEffect->m_pLinkLeft)
        {
            m_pLinkLeft = new CGameEffect(FALSE);
            m_pLinkLeft->CopyEffect(pEffect->m_pLinkLeft, FALSE);
        }

        if (pEffect->m_pLinkRight)
        {
            m_pLinkRight = new CGameEffect(FALSE);
            m_pLinkRight->CopyEffect(pEffect->m_pLinkRight, FALSE);
        }

        if (!bIgnoreArrayLists)
        {
            int nLocation;
            for (nLocation = 0; nLocation < GAMEEFFECT_NUM_INTEGERS; nLocation++)
            {
                m_nParamInteger[nLocation] = pEffect->m_nParamInteger[nLocation];
            }
            for (nLocation = 0; nLocation < GAMEEFFECT_NUM_FLOATS; nLocation++)
            {
                m_fParamFloat[nLocation] = pEffect->m_fParamFloat[nLocation];
            }
            for (nLocation = 0; nLocation < GAMEEFFECT_NUM_OBJECTS; nLocation++)
            {
                m_oidParamObjectID[nLocation] = pEffect->m_oidParamObjectID[nLocation];
            }
            for (nLocation = 0; nLocation < GAMEEFFECT_NUM_STRINGS; nLocation++)
            {
                m_sParamString[nLocation] = pEffect->m_sParamString[nLocation];
            }
        }
    }
}

CGameEffect& CGameEffect::operator=(const CGameEffect& cEffect)
{
    CopyEffect(&cEffect, FALSE);
    return *this;
}

BOOL CGameEffect::operator==(const CGameEffect& cEffect) const
{
    int i;

    if (m_nID != cEffect.m_nID || m_nType != cEffect.m_nType ||
        m_nSubType != cEffect.m_nSubType || m_oidCreator != cEffect.m_oidCreator ||
        m_nSpellId != cEffect.m_nSpellId || m_nEffectiveDamage != cEffect.m_nEffectiveDamage ||
        m_bShowFloaties != cEffect.m_bShowFloaties)
    {
        return FALSE;
    }

    for (i = 0; i < GAMEEFFECT_NUM_INTEGERS; i++)
    {
        if (m_nParamInteger[i] != cEffect.m_nParamInteger[i])
        {
            return FALSE;
        }
    }

    for (i = 0; i < GAMEEFFECT_NUM_FLOATS; i++)
    {
        if (m_fParamFloat[i] != cEffect.m_fParamFloat[i])
        {
            return FALSE;
        }
    }

    for (i = 0; i < GAMEEFFECT_NUM_OBJECTS; i++)
    {
        if (m_oidParamObjectID[i] != cEffect.m_oidParamObjectID[i])
        {
            return FALSE;
        }
    }

    for (i = 0; i < GAMEEFFECT_NUM_STRINGS; i++)
    {
        if (m_sParamString[i] != cEffect.m_sParamString[i])
        {
            return FALSE;
        }
    }

    return TRUE;
}

BOOL CGameEffect::operator!=(const CGameEffect& cEffect) const
{
    return !(*this == cEffect);
}

// PC 0x00510950
void CGameEffect::SetLinked(CGameEffect* pLeft, CGameEffect* pRight)
{
    m_pLinkLeft = pLeft;
    m_pLinkRight = pRight;
    UpdateLinked();
}

// PC 0x0050FF00
void CGameEffect::UpdateLinked()
{
    if (m_pLinkLeft)
    {
        m_pLinkLeft->SetSubType(GetSubType());
        m_pLinkLeft->UpdateLinked();
        m_pLinkLeft->SetCreator(m_oidCreator);
        m_pLinkLeft->SetDuration(m_fDuration);
        m_pLinkLeft->SetDurationType(GetDurationType());
        m_pLinkLeft->m_nExpiryCalendarDay = m_nExpiryCalendarDay;
        m_pLinkLeft->m_nExpiryTimeOfDay = m_nExpiryTimeOfDay;
        m_pLinkLeft->m_nSpellId = m_nSpellId;
        m_pLinkLeft->m_nEffectiveDamage = m_nEffectiveDamage;
        m_pLinkLeft->m_nID = m_nID;
    }

    if (m_pLinkRight)
    {
        m_pLinkRight->SetSubType(GetSubType());
        m_pLinkRight->UpdateLinked();
        m_pLinkRight->SetCreator(m_oidCreator);
        m_pLinkRight->SetDuration(m_fDuration);
        m_pLinkRight->SetDurationType(GetDurationType());
        m_pLinkRight->m_nExpiryCalendarDay = m_nExpiryCalendarDay;
        m_pLinkRight->m_nExpiryTimeOfDay = m_nExpiryTimeOfDay;
        m_pLinkRight->m_nSpellId = m_nSpellId;
        m_pLinkRight->m_nEffectiveDamage = m_nEffectiveDamage;
        m_pLinkRight->m_nID = m_nID;
    }
}

// PC 0x0050FFF0
void CGameEffect::LoadGameEffect(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct cElement;
    CResList cList;
    CExoString sValue;

    m_nID = pRes->ReadFieldDWORD64(pStruct, "Id", bSuccess, 0);
    int nType = pRes->ReadFieldWORD(pStruct, "Type", bSuccess, 0);
    m_nType = nType;
    m_nSubType = pRes->ReadFieldWORD(pStruct, "Subtype", bSuccess, 0);
    m_fDuration = pRes->ReadFieldFLOAT(pStruct, "Duration", bSuccess, 0.0f);
    int nSkip = pRes->ReadFieldBYTE(pStruct, "SkipOnLoad", bSuccess, 0);
    m_bSkipOnLoad = nSkip;
    unsigned long nCalendarDay = pRes->ReadFieldDWORD(pStruct, "ExpireDay", bSuccess, 0);
    unsigned long nTimeOfDay = pRes->ReadFieldDWORD(pStruct, "ExpireTime", bSuccess, 0);
    SetExpiryTime(nCalendarDay, nTimeOfDay);
    SetCreator(pRes->ReadFieldDWORD(pStruct, "Creator", bSuccess, 0));
    m_nSpellId = pRes->ReadFieldDWORD(pStruct, "SpellId", bSuccess, 0);
    m_nEffectiveDamage = pRes->ReadFieldDWORD(pStruct, "EffectiveDamage", bSuccess, 0);
    m_bExpose = pRes->ReadFieldINT(pStruct, "Exposed", bSuccess, 0);
    m_nRowIndex = pRes->ReadFieldINT(pStruct, "RowIndex", bSuccess, 0);
    m_n2DAEffect = pRes->ReadFieldINT(pStruct, "2DA", bSuccess, 0);
    m_fDelay = pRes->ReadFieldFLOAT(pStruct, "Delay", bSuccess, 0.0f);
    m_bShowFloaties = pRes->ReadFieldINT(pStruct, "ShowFloaties", bSuccess, 0);
    m_bScripted = pRes->ReadFieldINT(pStruct, "Scripted", bSuccess, 0);
    m_fOverrideDuration = pRes->ReadFieldFLOAT(pStruct, "OverrideDuration", bSuccess, 0.0f);
    m_bImmediatePulse = pRes->ReadFieldINT(pStruct, "ImmediatePulse", bSuccess, 0);
    m_nManagedFloatyID = pRes->ReadFieldDWORD(pStruct, "ManagedFloatyID", bSuccess, 0);
    m_bKeepBlockEffect = pRes->ReadFieldINT(pStruct, "KeepBlockEffect", bSuccess, 0);

    unsigned int nLocation;
    pRes->GetList(&cList, pStruct, "IntegerList");
    for (nLocation = 0; nLocation < pRes->GetListCount(&cList); nLocation++)
    {
        pRes->GetListElement(&cElement, &cList, nLocation);
        int nValue = pRes->ReadFieldINT(&cElement, "Value", bSuccess, 0);
        SetInteger(nLocation, nValue);
    }

    pRes->GetList(&cList, pStruct, "FloatList");
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_FLOATS; nLocation++)
    {
        pRes->GetListElement(&cElement, &cList, nLocation);
        float fValue = pRes->ReadFieldFLOAT(&cElement, "Value", bSuccess, 0.0f);
        SetFloat(nLocation, fValue);
    }

    pRes->GetList(&cList, pStruct, "StringList");
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_STRINGS; nLocation++)
    {
        pRes->GetListElement(&cElement, &cList, nLocation);
        sValue = pRes->ReadFieldCExoString(&cElement, "Value", bSuccess, "");
        SetString(nLocation, sValue);
    }

    pRes->GetList(&cList, pStruct, "ObjectList");
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_OBJECTS; nLocation++)
    {
        pRes->GetListElement(&cElement, &cList, nLocation);
        unsigned long oidValue = pRes->ReadFieldDWORD(&cElement, "Value", bSuccess, 0);
        SetObjectID(nLocation, oidValue);
    }
}

// PC 0x005104D0
void CGameEffect::SaveGameEffect(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cElement;
    CResList cList;

    if (m_nID != 0)
    {
        pRes->WriteFieldDWORD64(pStruct, m_nID, "Id");
    }
    if (m_nType != 0)
    {
        pRes->WriteFieldWORD(pStruct, m_nType, "Type");
    }
    if (m_nSubType != 0)
    {
        pRes->WriteFieldWORD(pStruct, m_nSubType, "Subtype");
    }
    float fValue = m_fDuration;
    if (fValue != 0.0f)
    {
        pRes->WriteFieldFLOAT(pStruct, fValue, "Duration");
    }
    BOOL bSkipOnLoad = m_bSkipOnLoad;
    if ((unsigned char)bSkipOnLoad != FALSE)
    {
        pRes->WriteFieldBYTE(pStruct, (unsigned char)bSkipOnLoad, "SkipOnLoad");
    }

    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    GetExpiryTime(&nCalendarDay, &nTimeOfDay);
    if (nCalendarDay != 0)
    {
        pRes->WriteFieldDWORD(pStruct, nCalendarDay, "ExpireDay");
    }
    if (nTimeOfDay != 0)
    {
        pRes->WriteFieldDWORD(pStruct, nTimeOfDay, "ExpireTime");
    }
    if (m_oidCreator.GetId() != 0)
    {
        pRes->WriteFieldDWORD(pStruct, m_oidCreator.GetId(), "Creator");
    }
    if (m_nSpellId != 0)
    {
        pRes->WriteFieldDWORD(pStruct, m_nSpellId, "SpellId");
    }
    if (m_nEffectiveDamage != 0)
    {
        pRes->WriteFieldDWORD(pStruct, m_nEffectiveDamage, "EffectiveDamage");
    }
    if (m_bExpose)
    {
        pRes->WriteFieldINT(pStruct, m_bExpose, "Exposed");
    }
    if (m_nRowIndex != 0)
    {
        pRes->WriteFieldINT(pStruct, m_nRowIndex, "RowIndex");
    }
    if (m_n2DAEffect != 0)
    {
        pRes->WriteFieldINT(pStruct, m_n2DAEffect, "2DA");
    }
    fValue = m_fDelay;
    if (fValue != 0.0f)
    {
        pRes->WriteFieldFLOAT(pStruct, fValue, "Delay");
    }
    if (GetShowFloaties(NULL))
    {
        pRes->WriteFieldINT(pStruct, GetShowFloaties(NULL), "ShowFloaties");
    }
    if (m_bScripted)
    {
        pRes->WriteFieldINT(pStruct, m_bScripted, "Scripted");
    }
    fValue = m_fOverrideDuration;
    if (fValue != 0.0f)
    {
        pRes->WriteFieldFLOAT(pStruct, fValue, "OverrideDuration");
    }
    if (m_bImmediatePulse)
    {
        pRes->WriteFieldINT(pStruct, m_bImmediatePulse, "ImmediatePulse");
    }
    if (m_nManagedFloatyID != 0)
    {
        pRes->WriteFieldDWORD(pStruct, m_nManagedFloatyID, "ManagedFloatyID");
    }
    if (m_bKeepBlockEffect)
    {
        pRes->WriteFieldINT(pStruct, m_bKeepBlockEffect, "KeepBlockEffect");
    }

    unsigned int nLocation;
    pRes->AddList(&cList, pStruct, "IntegerList");
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_INTEGERS; nLocation++)
    {
        pRes->AddListElement(&cElement, &cList, 0);
        int nValue = GetInteger(nLocation);
        if (nValue != 0)
        {
            pRes->WriteFieldINT(&cElement, nValue, "Value");
        }
    }

    pRes->AddList(&cList, pStruct, "FloatList");
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_FLOATS; nLocation++)
    {
        pRes->AddListElement(&cElement, &cList, 0);
        fValue = GetFloat(nLocation);
        if (fValue != 0.0f)
        {
            pRes->WriteFieldFLOAT(&cElement, fValue, "Value");
        }
    }

    pRes->AddList(&cList, pStruct, "StringList");
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_STRINGS; nLocation++)
    {
        pRes->AddListElement(&cElement, &cList, 0);
        CExoString sEmpty("");
        const CExoString& sValue = GetString(nLocation);
        if (!(sValue == sEmpty))
        {
            pRes->WriteFieldCExoString(&cElement, sValue, "Value");
        }
    }

    pRes->AddList(&cList, pStruct, "ObjectList");
    for (nLocation = 0; nLocation < GAMEEFFECT_NUM_OBJECTS; nLocation++)
    {
        pRes->AddListElement(&cElement, &cList, 0);
        unsigned long oidValue = GetObjectID(nLocation).GetId();
        if (oidValue != 0)
        {
            pRes->WriteFieldDWORD(&cElement, oidValue, "Value");
        }
    }
}

// PC 0x0050FE80
void CGameEffect::SetCreator(const CObjectId& oidCreator)
{
    m_oidCreator = oidCreator;
}

// PC 0x0050FE90
BOOL CGameEffect::GetShowFloaties(CGameObject* pObject)
{
    BOOL bShowFloaties = FALSE;
    if (m_bShowFloaties)
    {
        if (pObject && pObject->AsCCreature())
        {
            if (pObject->AsCCreature()->GetIsNeutral() && pObject->AsCCreature()->GetCombatState())
            {
                bShowFloaties = FALSE;
            }
            else if (!pObject->AsCCreature()->GetIsStunnedOrKnockedDown())
            {
                bShowFloaties = TRUE;
            }
        }
        else
        {
            bShowFloaties = TRUE;
        }
    }
    return bShowFloaties;
}
