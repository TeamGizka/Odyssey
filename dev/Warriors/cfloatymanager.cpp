///////////////////////////////////////////////////////////////////////////////
//  cfloatymanager.cpp
//
//  The floating texts over objects: the two storages (managed elements, which
//  the caller kills, and fire-and-forget elements, which expire), and the
//  texts made from floaty.2da.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include "exobase.h"
#include "exo2da.h"
#include "exotlktable.h"
#include "cfloatymanager.h"
#include "cfloatystorage.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"
#include "cgameobject.h"
#include "ccreature.h"
#include "cplayercreature.h"
#include "crules.h"

CFloatyStorage* CFloatyManager::m_FireAndForget = NULL;
CFloatyStorage* CFloatyManager::m_Managed = NULL;
CGuiHideReasons CFloatyManager::m_cHideAllElementsReasons = {0};
unsigned int CFloatyManager::m_nNextAvailableID = FLOATY_FIRST_AVAILABLE_ID;

//

// PC 0x00519A20
void CFloatyManager::PurgeAllMemory(bool bFinal)
{
    if (m_FireAndForget)
    {
        delete m_FireAndForget;
        m_FireAndForget = NULL;
    }
    if (m_Managed)
    {
        delete m_Managed;
        m_Managed = NULL;
    }
    if (!bFinal)
    {
        m_FireAndForget = new CFloatyStorage;
        m_Managed = new CFloatyStorage;
    }
}

// PC 0x005198A0
void CFloatyManager::ShowAllElements(BOOL bShow, int nReason)
{
    if (!bShow)
    {
        m_cHideAllElementsReasons.m_nReasons |= nReason;
    }
    else
    {
        m_cHideAllElementsReasons.m_nReasons &= ~nReason;
    }
    BOOL bVisible = !m_cHideAllElementsReasons.IsHidden();
    m_FireAndForget->SetVisible(bVisible);
    m_Managed->SetVisible(bVisible);
}

// PC 0x005198F0
void CFloatyManager::AddElementFireAndForget(CFloatyConfigBase& cConfig)
{
    m_FireAndForget->Add(cConfig, GetNewID(cConfig));
}

// Dead code: not in the PC executable
unsigned int CFloatyManager::AddElementManaged(CGameObject* pObject, CExoString& sText, float fStartHeight, float fEndHeight)
{
    CFloatyText cText;
    cText.m_pObject = pObject;
    cText.m_sText = sText;
    cText.m_fStartHeight = fStartHeight;
    cText.m_fEndHeight = fEndHeight;
    return AddElementManaged(cText);
}

// PC 0x00519920
unsigned int CFloatyManager::AddElementManaged(CFloatyConfigBase& cConfig)
{
    if (cConfig.GetDuration() <= 0.0f)
    {
        cConfig.m_fDuration = -1.0f;
        cConfig.m_bFade = 0;
    }
    unsigned int nID = GetNewID(cConfig);
    m_Managed->Add(cConfig, nID);
    cConfig.m_nElement = nID;
    return nID;
}

unsigned int CFloatyManager::GetNewID(CFloatyConfigBase& cConfig)
{
    if (cConfig.m_nID == 0)
    {
        return m_nNextAvailableID++;
    }
    return cConfig.m_nID;
}

// PC 0x00519700
void CFloatyManager::KillElementManaged(unsigned long nElement, CObjectId oidObject)
{
    m_Managed->Remove(nElement, oidObject);
}

// PC 0x00519730
CFloatyStorageElement* CFloatyManager::GetElementManaged(unsigned long nElement, CObjectId oidObject)
{
    return m_Managed->Get(nElement, oidObject);
}

// PC 0x00519760
BOOL CFloatyManager::ResolveFloatyDisplayed(const CObjectId& oidSource, const CObjectId& oidTarget)
{
    BOOL bDisplayed = FALSE;
    int nFeedback = g_pAppBase->GetGameOptions()->m_nCombatFeedback;
    if (nFeedback != FLOATY_FEEDBACK_NONE)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidSource);
        if (pCreature)
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (oidSource == pPlayer->GetId() || oidTarget == pPlayer->GetId())
            {
                bDisplayed = TRUE;
            }
            else if (pCreature->GetIsNeutral() && pCreature->GetCombatState() != FALSE)
            {
                // a neutral creature in combat shows no feedback
            }
            else if (nFeedback == FLOATY_FEEDBACK_COMBAT_AREA)
            {
                bDisplayed = pPlayer->SameCombatArea(pCreature);
            }
            else if (nFeedback == FLOATY_FEEDBACK_PARTY)
            {
                CObjectId oidHenchman = pPlayer->GetCurrentHenchmenObjectId();
                if (oidSource == oidHenchman || oidTarget == oidHenchman)
                {
                    bDisplayed = TRUE;
                }
            }
        }
    }
    return bDisplayed;
}

// PC 0x00519F20
unsigned int CFloatyManager::CreateFloatyTextManaged(CGameObject* pObject, int nType, const CExoString& sText)
{
    CFloatyText cText = CreateFloatyText(pObject, nType, sText);
    return CFloatyManager().AddElementManaged(cText);
}

// PC 0x00519FE0
void CFloatyManager::CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, const CExoString& sText)
{
    CFloatyText cText = CreateFloatyText(pObject, nType, sText);
    C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_FLOATY);
    float fDuration = 0.0f;
    if (g_pAppBase->GetCampaign()->m_nConversationCutscenes > 0)
    {
        p2DA->GetFLOATEntry(nType, "DurationWidescreen", &fDuration);
    }
    else
    {
        p2DA->GetFLOATEntry(nType, "Duration", &fDuration);
    }
    cText.m_fDuration = fDuration;
    cText.m_bFade = 1;
    CFloatyManager().AddElementFireAndForget(cText);
}

// PC 0x00519AF0
CFloatyText CFloatyManager::CreateFloatyText(CGameObject* pObject, int nType, const CExoString& sText)
{
    CFloatyText cText;
    cText.m_pObject = pObject;
    cText.m_sText = sText;
    C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_FLOATY);

    float fStartHeight = 0.0f;
    p2DA->GetFLOATEntry(nType, "StartHeight", &fStartHeight);
    cText.m_fStartHeight = fStartHeight;

    float fEndHeight = 0.0f;
    p2DA->GetFLOATEntry(nType, "EndHeight", &fEndHeight);
    cText.m_fEndHeight = fEndHeight;

    BOOL bRandomize = FALSE;
    p2DA->GetINTEntry(nType, "Randomize", &bRandomize);
    if (bRandomize > 0)
    {
        cText.m_fEndHeight = (rand() % 100) / 100.0f + fEndHeight;
    }

    int nUniqueID = 0;
    p2DA->GetINTEntry(nType, "UniqueID", &nUniqueID);
    if (nUniqueID > 0)
    {
        cText.m_nID = nUniqueID;
    }

    Vector vColor;
    p2DA->GetFLOATEntry(nType, "ColorR", &vColor.m_fX);
    p2DA->GetFLOATEntry(nType, "ColorG", &vColor.m_fY);
    p2DA->GetFLOATEntry(nType, "ColorB", &vColor.m_fZ);
    cText.m_vColor = vColor;

    BOOL bFan = FALSE;
    p2DA->GetINTEntry(nType, "Fan", &bFan);
    cText.UseFanX(bFan);

    CExoString sImage;
    p2DA->GetCExoStringEntry(nType, "Image", &sImage);
    cText.SetImage(sImage);

    float fDuration = 0.0f;
    if (g_pAppBase->GetCampaign()->m_nConversationCutscenes > 0)
    {
        p2DA->GetFLOATEntry(nType, "DurationWidescreen", &fDuration);
    }
    else
    {
        p2DA->GetFLOATEntry(nType, "Duration", &fDuration);
    }
    cText.m_fDuration = fDuration;
    cText.m_bFade = 1;
    return cText;
}

void CFloatyManager::CreateFloatyTextFireAndForgetWithDuration(CGameObject* pObject, int nType, int nStrRef, float fDuration)
{
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(nStrRef, strRes, pObject ? pObject->GetGender() : 0, FALSE, TRUE);
    CFloatyText cText = CreateFloatyText(pObject, nType, strRes.m_sString);
    cText.m_fDuration = fDuration;
    cText.m_bFade = 1;
    AddElementFireAndForget(cText);
}

// PC 0x0051A120
unsigned int CFloatyManager::CreateFloatyTextManaged(CGameObject* pObject, int nType, int nStrRef)
{
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(nStrRef, strRes, pObject ? pObject->GetGender() : 0, FALSE, TRUE);
    return CreateFloatyTextManaged(pObject, nType, strRes.m_sString);
}

// PC 0x0051A1C0
void CFloatyManager::CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, int nStrRef)
{
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(nStrRef, strRes, pObject ? pObject->GetGender() : 0, FALSE, TRUE);
    CreateFloatyTextFireAndForget(pObject, nType, strRes.m_sString);
}

// PC 0x00519880
void CFloatyManager::Update()
{
    m_FireAndForget->Update();
    m_Managed->Update();
}

BOOL CFloatyManager::IsDuplicate(CFloatyConfigBase& cConfig)
{
    return FALSE;
}
