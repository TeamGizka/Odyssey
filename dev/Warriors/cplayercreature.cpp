///////////////////////////////////////////////////////////////////////////////
//  cplayercreature.cpp
//
//  The creature of the player.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "cplayercreature.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "aimaster.h"
#include "cscriptevent.h"
#include "crules.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "cpanelplayerstatus.h"
#include "cpanelcombathealth.h"
#include "cfloatymanager.h"
#include "ccombatlog.h"
#include "cstore.h"
#include "canimbase.h"
#include "ccameracombat.h"
#include "cinputtypemanager.h"
#include "ctargetingsystem.h"
#include "cstatuslist.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurbehavior.h"
#include "../Aurora/aurcamera.h"
#include "cbehaviourcamera.h"
#include "../exosound/exosound.h"
#include "../script/script.h"

#define PLAYER_MAX_JITTER_FRAMES 30

// the status that keeps the explore button from using the selection
#define STATUS_EXPLORE_DISABLED 68

// the row of the money sound in the gui sounds table
#define GUISOUND_MONEY 10

// TODO 0x004F0390 CPlayerCreature::CPlayerCreature()

// TODO 0x004EBBF0 CPlayerCreature::InitHenchmen()

// TODO 0x004ED840 CPlayerCreature::~CPlayerCreature()

// PC 0x004E6170
void CPlayerCreature::Clean()
{
    CCreature::Clean();
    delete m_pReserved2028;
    m_pReserved2028 = NULL;
    delete m_pJournal;
    m_pJournal = NULL;
    m_nReserved2416 = 0;
    m_nReserved4480 = 0;
    m_nReserved4832 = 0;
    m_bIgnoreCombatEndTransition = FALSE;
    m_oidLastHenchman = OBJECT_INVALID;
    m_nReserved4684 = -1;
    m_nReserved4688 = 8;
}

// PC 0x004E61F0
void CPlayerCreature::Init()
{
    CCreature::Init();
    m_oidReserved2024 = CObjectId();
    if (m_pJournal == NULL)
    {
        m_pJournal = new CJournal(this);
    }
    m_nDriveState = 0;
    m_nReserved4480 = 0;
    m_pReserved2428[0] = 0;
    m_pReserved2428[4] = 0;
    m_pReserved2428[3] = 0;
    m_pReserved2428[2] = 0;
    m_pReserved2428[1] = 0;
    m_nBonusStyleType = -1;
    m_fBonusStyleDamageModifier = -1.0f;
    m_nReserved4684 = -1;
    m_nReserved4688 = 8;
}

// TODO 0x004EDCF0 CPlayerCreature::Load(CResGFF*, CResStruct*)

// TODO 0x004E79D0 CPlayerCreature::LoadHenchmanData(CResGFF*, CResStruct*)

// TODO 0x004E74A0 CPlayerCreature::LoadHenchmanStore(CResGFF*, CResStruct*)

// TODO 0x004E98D0 CPlayerCreature::Save(CResGFF*, CResStruct*)

// TODO 0x004E7750 CPlayerCreature::SaveHenchmanData(CResGFF*, CResStruct*)

// TODO 0x004E73F0 CPlayerCreature::SaveHenchmanStore(CResGFF*, CResStruct*)

// TODO 0x004F4F80 CPlayerCreature::Transform(int, int)

// TODO 0x004F4ED0 CCamTransitionManager::ReAttachPlayer()

// TODO 0x004F1B40 CPlayerCreature::SetCameraBehavior(int, CCameraParameters*)

// TODO 0x004F20D0 CPlayerCreature::Activate(CExoString const&)

// TODO 0x004E9410 CPlayerCreature::UpdateHeartbeatFeedback()

// TODO 0x004EA470 CPlayerCreature::Deactivate(int)

// TODO 0x004E9610 CPlayerCreature::StopHeartbeatFeedback()

// PC 0x004E62B0
void CPlayerCreature::ClearPassiveSelection(int bUpdatePanel)
{
    if (m_oidSelectedObject != CObjectId::INVALID_OID)
    {
        CGameObject* pObject = g_pAppBase->m_pCampaign->GetGameObject(m_oidSelectedObject);
        if (pObject && bUpdatePanel)
        {
            pObject->Unhilite();
            ((CPanelCurrentSelectedObject*)g_pAppBase->m_pGuiManager->m_pPanel100)->SetCurrentSelectedObject(NULL);
        }
        m_oidSelectedObject = CObjectId::INVALID_OID;
    }
    else
    {
        if (bUpdatePanel)
        {
            ((CPanelCurrentSelectedObject*)g_pAppBase->m_pGuiManager->m_pPanel100)->SetCurrentSelectedObject(NULL);
        }
        m_oidSelectedObject = CObjectId::INVALID_OID;
        if (m_nSelectionFloaty != (unsigned int)-1)
        {
            CFloatyManager().KillElementManaged(m_nSelectionFloaty, CObjectId::INVALID_OID);
            m_bSelectionFloaty = FALSE;
            m_nSelectionFloaty = (unsigned int)-1;
        }
    }
    m_bSelectionChanged = TRUE;
}

// TODO 0x004EA530 CPlayerCreature::DoPassiveSelection()

// PC 0x004E7DB0
BOOL CPlayerCreature::IsCurrentlySelectedHenchman(CCreature* pCreature)
{
    BOOL bSelected = FALSE;
    if (pCreature)
    {
        for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
        {
            if (m_aHenchmen[nHenchman].m_oidHenchman == pCreature->m_oidSelf)
            {
                if (m_nCurrentHenchman == nHenchman)
                {
                    bSelected = TRUE;
                }
                break;
            }
        }
    }
    return bSelected;
}

// PC 0x004E63C0
CObjectId CPlayerCreature::GetSelectedObjectId()
{
    return m_oidSelectedObject;
}

// PC 0x004E63E0
void CPlayerCreature::OnExploreButtonAction()
{
    if (m_oidSelectedObject != CObjectId::INVALID_OID && !GetStatus(STATUS_EXPLORE_DISABLED))
    {
        CGameObject* pObject = g_pAppBase->m_pCampaign->GetGameObject(m_oidSelectedObject);
        if (pObject)
        {
            CScriptEvent* pScriptEvent = new CScriptEvent;
            pScriptEvent->m_nType = SCRIPTEVENT_TYPE_CLICKED;
            pScriptEvent->SetObjectID(0, m_oidSelf.m_nId);
            g_pAppBase->m_pAIMaster->AddEventDeltaTime(0, 0, m_oidSelf, pObject->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        }
    }
}

// TODO 0x004F2880 CPlayerCreature::Update()

// TODO 0x004E9200 CFeedbackAccumulator::ProcessFeedback(CCreature*)

// PC 0x004E8FB0
void CCamTransitionManager::UpdateCameraPointers()
{
    if (m_pFixedCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_FIXED_CAMERA);
    }
    if (m_pDialogCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_CUTSCENE_CAMERA);
    }
    if (m_pCombatCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_COMBAT_CAMERA);
    }
    if (m_pTrackFollowerCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA);
    }
    if (m_pExploreCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_EXPLORE_CAMERA);
    }
    if (m_pFirstPersonCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA);
    }
    if (m_pOrbitCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_ORBIT_CAMERA);
    }
}

// TODO 0x004ED2B0 CCamTransitionManager::EndTransition()

// TODO 0x004E9150 CCamTransitionManager::CheckPlayerIdle()

// TODO 0x004E8290 CPlayerCreature::ControlPlayerAlpha()

// TODO 0x004ECED0 CPlayerCreature::PlayReadyToPauseAnimation()

// PC 0x004E8C50
void CCamTransitionManager::CleanTransitionInput()
{
    if (m_pTransitionInput)
    {
        delete m_pTransitionInput;
        m_pTransitionInput = NULL;
    }
}

// TODO 0x004EABF0 CPlayerCreature::DisplayRewards()

// TODO 0x004EA980 CPlayerCreature::UpdateBreadcrumbs()

// TODO 0x004F0760 CPlayerCreature::UpdateHenchman()

// TODO 0x004E87D0 CPlayerCreature::DoIdleEffect(int)

// TODO 0x004EEAE0 CPlayerCreature::HandleHenchmanResurrection(CCreature*)

// TODO 0x004EC620 CPlayerCreature::RestoreHenchmanStats(int)

// PC 0x004E64C0
void CPlayerCreature::RemoveBreadcrumbs()
{
    while (m_lFeedback.GetHeadPos())
    {
        delete (Vector*)m_lFeedback.GetHead();
        m_lFeedback.RemoveHead();
    }
}

// PC 0x004E64F0
void CPlayerCreature::ResetPhysicalStates()
{
    Gob* pHead = GetAnimBase() ? GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) : NULL;
    Gob* pBody = GetAnimBase() ? GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) : NULL;
    if (pBody)
    {
        pBody->ResetPhysicalStates();
    }
    if (pHead)
    {
        pHead->ResetPhysicalStates();
    }
}

// TODO 0x004F2F70 CPlayerCreature::SetCombatState(int)

// PC 0x004E8980
void CPlayerCreature::SetTargetLock(int bLock)
{
    if (GetStatus(STATUS_TRANSFORMED))
    {
        return;
    }
    m_bTargetLock = bLock;
    if (!bLock && !g_pAppBase->m_pGuiManager->GetPanel(PANEL_FREE_TARGET_MODE))
    {
        if (g_pAppBase->m_pCampaign->m_nReserved416 <= 1)
        {
            g_pAppBase->m_pGuiManager->NewPanel(PANEL_FREE_TARGET_MODE, 0);
        }
        if (g_pAppBase->m_pGuiManager->m_pPanel100)
        {
            g_pAppBase->m_pGuiManager->m_pPanel100->SetVisible(FALSE);
        }
    }
    else if (m_bTargetLock && g_pAppBase->m_pGuiManager->GetPanel(PANEL_FREE_TARGET_MODE))
    {
        g_pAppBase->m_pGuiManager->DeletePanel(PANEL_FREE_TARGET_MODE);
        if (g_pAppBase->m_pGuiManager->m_pPanel100)
        {
            g_pAppBase->m_pGuiManager->m_pPanel100->SetVisible(TRUE);
        }
    }
}

// PC 0x004EB690
int CPlayerCreature::GetStyleIndexOfStyleID(unsigned long nStyleID)
{
    int nCount = m_lStyles.num;
    int nResult = -1;
    for (int nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (m_lStyles[nIndex]->m_nStyle == nStyleID)
        {
            nResult = nIndex;
            break;
        }
    }
    return nResult;
}

// PC 0x004ED6D0
void CPlayerCreature::PlaySoundSetOnHenchman(int nEntry)
{
    CCreature* pHenchman = GetHenchmanObject(m_nCurrentHenchman);
    if (pHenchman && !pHenchman->GetStatus(STATUS_STUNNED) && !pHenchman->GetStatus(STATUS_KNOCKED_DOWN) && pHenchman->IsActive())
    {
        pHenchman->GetCGameObject_SoundSource()->PlaySoundSet(nEntry);
    }
}

// TODO 0x004EF6F0 CPlayerCreature::CleanHenchmenCombatMode(int, int)

// TODO 0x004EAB50 CPlayerCreature::DeactivateProjectiles()

// TODO 0x004F3600 CPlayerCreature::MovePlayer(float, float, CActionTrigger const*, int)

// TODO 0x004EFCC0 CCamTransitionManager::InitiateTransition(int, CCameraParameters*)

// TODO 0x004F3B30 CPlayerCreature::HandleInputEvent(CActionTrigger*)

// TODO 0x004F0B80 CPlayerCreature::AddCurrentExperience(unsigned int, int)

// TODO 0x004EFAC0 CPlayerCreature::CheckLevelUp()

// TODO 0x004F0CF0 CPlayerCreature::SetCurrentExperience(unsigned int)

// PC 0x004E6570
int CPlayerCreature::GetStatBase(int nStat)
{
    int nBase = CCreature::GetStatBase(nStat);
    switch (nStat)
    {
    case STAT_BODY:
        return GetBody();
    case STAT_MIND:
        return GetMind();
    case STAT_SPIRIT:
        return GetSpirit();
    }
    return nBase;
}

// PC 0x004E65C0
void CPlayerCreature::ModifyStatBase(int nStat, int nAmount, int bForce)
{
    int nCreatureStat = nStat;
    switch (nStat)
    {
    case STAT_SPIRIT:
        m_nSpirit += nAmount;
        nCreatureStat = STAT_CHI;
        break;
    case STAT_MIND:
        m_nMind += nAmount;
        nCreatureStat = STAT_FOCUS;
        break;
    case STAT_BODY:
        m_nBody += nAmount;
        nCreatureStat = STAT_HEALTH;
        break;
    default:
        CCreature::ModifyStatBase(nCreatureStat, nAmount, bForce);
        return;
    }
    CCreature::ModifyStatBase(nCreatureStat, (int)(nAmount * PLAYER_STAT_POINTS), bForce);
}

// PC 0x004E6640
unsigned long CPlayerCreature::GetMoney()
{
    return m_nMoney;
}

// PC 0x004E6650
void CPlayerCreature::SetMoney(unsigned long nMoney, int bFeedback)
{
    int nDelta = nMoney - m_nMoney;
    if (nDelta == 0)
    {
        return;
    }
    m_nMoney = nMoney;
    CExoString sMessage;
    if (nDelta > 0)
    {
        CExoString sSound;
        if (g_pRules->m_p2DArrays->Get2DA(TWODA_GUISOUNDS)->GetCExoStringEntry(GUISOUND_MONEY, 4, &sSound))
        {
            g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
        }
        sMessage.Format("Set Money - Add %d", nDelta);
    }
    else
    {
        if (nDelta < 0)
        {
            CExoString sSound;
            if (g_pRules->m_p2DArrays->Get2DA(TWODA_GUISOUNDS)->GetCExoStringEntry(GUISOUND_MONEY, 4, &sSound))
            {
                g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
            }
        }
        sMessage.Format("Set Money - Subtract %d", nDelta);
    }
    if (!g_pAppBase->m_pGuiManager->GetPanel(PANEL_STORE))
    {
        m_nMoneyEarned += nDelta;
    }
    if (m_nCombatState)
    {
        if (bFeedback && g_pAppBase->m_pGuiManager->GetPanel(PANEL_PLAYER_STATUS))
        {
            ((CPanelPlayerStatus*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_MONEY, 10.0f, 1, NULL, nDelta);
        }
    }
    else if (bFeedback)
    {
        SetStatus(STATUS_ALIGNMENT_CHANGED, 1, (unsigned int)-1, 2.0f);
    }
    g_pAppBase->m_pCombatLog->LogMessage(COMBATLOG_MESSAGE_MONEY, sMessage, CExoString(""), CExoString(""), CExoString(""));
}

// PC 0x004E68A0
void CPlayerCreature::AddMoney(unsigned long nMoney, int bFeedback)
{
    SetMoney(m_nMoney + nMoney, bFeedback);
}

// PC 0x004E68C0
void CPlayerCreature::SubtractMoney(unsigned long nMoney)
{
    SetMoney(m_nMoney - nMoney, FALSE);
}

// PC 0x004E68E0
BOOL CPlayerCreature::IsLevelUpPending()
{
    return m_nExperience >= g_pRules->GetXpNeededForLevel(m_nLevel + 1);
}

// TODO 0x004EEC40 CPlayerCreature::AdvanceLevelIfPossible()

// TODO 0x004EC500 CPlayerCreature::SetHenchmanLevel(int, int, int)

// TODO 0x004EB4F0 CPlayerCreature::GetMostPopularStyleDescriptor(int)

// PC 0x004EB700
int CPlayerCreature::CountGemsOfType(int nType)
{
    int nCount = 0;
    for (int nIndex = 0; nIndex < m_lGemRepository.num; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nGemId == nType)
        {
            nCount++;
        }
    }
    return nCount;
}

// PC 0x004EB760
int CPlayerCreature::GetGemIdFromItemId(int nItemId)
{
    int nCount = m_lGemRepository.num;
    int nGemId = -1;
    for (int nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nItemId == nItemId)
        {
            nGemId = m_lGemRepository[nIndex]->m_nGemId;
            break;
        }
    }
    return nGemId;
}

// PC 0x004EB800
CGem* CPlayerCreature::RemoveGemFromRepository(int nIndex)
{
    CGem* pGem = m_lGemRepository[nIndex];
    m_lGemRepository.DelIndex(nIndex);
    return pGem;
}

// PC 0x004EB850
CGem* CPlayerCreature::GetGemFromRepository(int nGemId)
{
    for (int nIndex = 0; nIndex < m_lGemRepository.num; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nGemId == nGemId)
        {
            return m_lGemRepository[nIndex];
        }
    }
    return NULL;
}

// PC 0x004EB8E0
int CPlayerCreature::GetIndexOfFirstGemFromRepository(int nGemId)
{
    for (int nIndex = 0; nIndex < m_lGemRepository.num; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nGemId == nGemId)
        {
            return nIndex;
        }
    }
    return -1;
}

// TODO 0x004F0D50 CPlayerCreature::SortGemRepositoryByPrice()

// TODO 0x004EB950 CPlayerCreature::IsGemRepositorySortedByPrice()

// TODO 0x004F1090 CPlayerCreature::MoveGemFromInventoryToAmulet(int, int)

// TODO 0x004EEE50 CPlayerCreature::MoveGemFromAmuletToInventory(int)

// TODO 0x004EEEE0 CPlayerCreature::FeedbackLostItem(unsigned short, unsigned char)

// PC 0x004E6910
CExoString CPlayerCreature::GetHenchmanBaseResref(int nHenchman)
{
    CExoString sResRef;
    g_pRules->m_p2DArrays->Get2DA(TWODA_HENCHMEN)->GetCExoStringEntry(nHenchman, 1, &sResRef);
    return sResRef;
}

// TODO 0x004EBFD0 CPlayerCreature::LoadHenchmanLevelData(int, CCreature*, int)

// PC 0x004E69A0
CExoString CPlayerCreature::GetHenchmanResref(int nHenchman)
{
    CExoString sResRef = GetHenchmanBaseResref(nHenchman);
    sResRef = sResRef + "0";
    return sResRef;
}

// PC 0x004E6A70
int CPlayerCreature::GetHenchmanAvailable(int nHenchman, int nType)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return FALSE;
    }
    return m_aHenchmen[nHenchman].m_pAvailable[nType];
}

// PC 0x004E6AA0
void CPlayerCreature::SetHenchmanLockStrRef(int nHenchman, unsigned long nStrRef)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    m_aHenchmen[nHenchman].m_nLockStrRef = nStrRef;
}

// PC 0x004E6AD0
unsigned char CPlayerCreature::GetHenchmanState(int nHenchman, int nType)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return 0;
    }
    return m_aHenchmen[nHenchman].m_pStates[nType];
}

// TODO 0x004F4CC0 CPlayerCreature::SetHenchmanState(int, int, int)

// TODO 0x004F1C30 CPlayerCreature::SetCurrentlySelectedHenchman(unsigned char, unsigned char, CObjectId, CObjectId, int)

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
// PC 0x004E6B00
CExoString& CPlayerCreature::GetHenchmanQuote(int nHenchman, int bAlternate)
{
    EXOASSERTMSG(nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN, "CPlayerCreature::GetHenchmanQuote(): Invalid henchman index.");
    if (nHenchman == HENCHMAN_WILD_FLOWER)
    {
        nHenchman = bAlternate ? HENCHMAN_WILD_FLOWER_ALTERNATE_QUOTE : HENCHMAN_WILD_FLOWER_QUOTE;
    }
    return m_aHenchmen[nHenchman].m_sConversation;
}

// TODO 0x004EEF00 CPlayerCreature::ActivateHenchman(int, int, Vector&, Vector&, int, CObjectId, int, int)

// TODO 0x004F1140 CPlayerCreature::DeactivateHenchman(int)

// TODO 0x004F11A0 CPlayerCreature::DeactivateAllHenchmen()

// PC 0x004E6B60
int CPlayerCreature::GetHenchmanLevel(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return -1;
    }
    return m_aHenchmen[nHenchman].m_nLevel;
}

// PC 0x004E6B90
BOOL CPlayerCreature::IsValidCombatMode(int nHenchman, int nCombatMode)
{
    BOOL bValid = FALSE;
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return FALSE;
    }
    C2DA* pModeTypes = g_pRules->m_p2DArrays->Get2DA(TWODA_COMBATMODETYPES);
    C2DA* pModes = g_pRules->m_p2DArrays->Get2DA(TWODA_COMBATMODES);
    int nModeGroup = 0;
    pModes->GetINTEntry(nCombatMode, 8, &nModeGroup);
    for (int nColumn = 1; nColumn <= 3; nColumn++)
    {
        int nGroup = 0;
        pModeTypes->GetINTEntry(m_aHenchmen[nHenchman].m_nCombatModeType, nColumn, &nGroup);
        if (nGroup > 0 && nGroup == nModeGroup)
        {
            return TRUE;
        }
    }
    return bValid;
}

// PC 0x004E6C60
int CPlayerCreature::GetHenchmanCombatModeType(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return -1;
    }
    return m_aHenchmen[nHenchman].m_nCombatModeType;
}

// PC 0x004E6C90
int CPlayerCreature::GetHenchmanCombatMode(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return -1;
    }
    return m_aHenchmen[nHenchman].m_nCombatMode;
}

// TODO 0x004F4E80 CPlayerCreature::SetHenchmanCombatMode(int, int)

// TODO 0x004F1200 CPlayerCreature::ActivateHenchmenCombatMode(int)

// PC 0x004E6CC0
void CPlayerCreature::SetHenchmanFollowPlayer(int nHenchman, int bFollow)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    m_aHenchmen[nHenchman].m_bFollowPlayer = bFollow;
}

// PC 0x004E6CF0
int CPlayerCreature::GetHenchmanFollowPlayer(int nHenchman)
{
    int nResult = 0;
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        nResult = m_aHenchmen[nHenchman].m_bFollowPlayer;
    }
    return nResult;
}

// TODO 0x004E6D20 CPlayerCreature::PlayHenchmanSupportTransitionAnimation(int, CCreature*)

// TODO 0x004F1890 CPlayerCreature::TransformHenchman(int, int)

// TODO 0x004E6E20 CPlayerCreature::GetHenchmanPortrait(int, int)

// PC 0x004E7210
int CPlayerCreature::GetHenchmanDecription(int nHenchman)
{
    int nResult = 0;
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        nResult = m_aHenchmen[nHenchman].m_nDescription;
    }
    return nResult;
}

// PC 0x004E7240
CObjectId CPlayerCreature::GetCurrentHenchmenObjectId()
{
    CObjectId oidHenchman = CObjectId::INVALID_OID;
    if (m_nCurrentHenchman < PLAYER_NUM_HENCHMEN)
    {
        oidHenchman = m_aHenchmen[m_nCurrentHenchman].m_oidHenchman;
    }
    return oidHenchman;
}

// PC 0x004E7280
void CPlayerCreature::SetHenchmanPortraitType(int nHenchman, int nType)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    m_aHenchmen[nHenchman].m_nPortraitType = nType;
}

// PC 0x004E72B0
BOOL CPlayerCreature::AcquireHenchmanStore()
{
    CObjectId oidStore = g_pAppBase->m_pCampaign->FindObjectInTagLookup(CExoString(HENCHMAN_STORE_TAG), 0, 0);
    CGameObject* pStore = g_pAppBase->m_pCampaign->GetGameObject(oidStore);
    if (pStore == NULL)
    {
        return FALSE;
    }
    CGameObject* pCopy = g_pAppBase->m_pCampaign->CreateDynamicGameObject(pStore->m_cResRef, OBJECT_TYPE_STORE);
    if (pCopy)
    {
        pCopy->Activate();
        pCopy->AsCStore()->CopyStore((CStore*)pStore);
        pCopy->m_sTag = CExoString(HENCHMAN_STORE_COPY_TAG);
        g_pAppBase->m_pCampaign->AddObjectToTagLookup(pCopy->m_sTag, pCopy->m_oidSelf.m_nId, TRUE);
    }
    return TRUE;
}

// TODO 0x004F1B90 CPlayerCreature::RestoreDefRoomCameraBehavior()

// TODO 0x004E7570 CPlayerCreature::CanAffordStyleSwitch(int, int)

// PC 0x004E7700
BOOL CPlayerCreature::SetCombatCameraBehavior(int nBehavior)
{
    if (g_pAppBase->m_pCampaign->m_pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_COMBAT_CAMERA)
    {
        m_pCamTransitionManager->m_pCombatCamera->SetCombatCameraBehavior(nBehavior, FALSE);
        return TRUE;
    }
    return FALSE;
}

// TODO 0x004E7E00 CPlayerCreature::GetHenchmanIndex(CCreature*)

// TODO 0x004E7F50 CPlayerCreature::GetHenchmanIndex(CExoString&)

// PC 0x004E8050
BOOL CPlayerCreature::GetUseCombatWalk()
{
    return m_nCombatState &&
           m_bTargetLock &&
           (m_cTargetingSystem.GetMainCombatTarget() != CObjectId::INVALID_OID ||
            m_cTargetingSystem.GetBackgroundCombatTarget() != CObjectId::INVALID_OID ||
            m_bCombatAITargetted) &&
           !GetStatus(STATUS_NO_COMBAT_WALK);
}

// TODO 0x004E80D0 CPlayerCreature::GetCombatForwardRunOverrideFactor()

// TODO 0x004EC6B0 CPlayerCreature::SetHenchmanLocationOnConversation(CObjectId)

// TODO 0x004EC8C0 CPlayerCreature::OverrideAllCombatAreas()

// TODO 0x004EC900 CPlayerCreature::GetNumberOfHostilesInCombatArea()

// TODO 0x004EC9A0 CPlayerCreature::IsInCombatOverrideArea()

// TODO 0x004E8220 CPlayerCreature::GetHenchmanObject(int)

// TODO 0x004EC9F0 CPlayerCreature::GetMaxDyingAnimLength()

// TODO 0x004ECC70 CPlayerCreature::ShouldPlayCombatEndTransition()

// TODO 0x004ECCB0 CPlayerCreature::GetUnlockedSpecialWeapons(int*)

// TODO 0x004ECD90 CPlayerCreature::StartCombatCameraTransition()

// TODO 0x004ECE30 CPlayerCreature::EndCombatCameraTransition()

// TODO 0x004E8570 CPlayerCreature::GetAlignmentIdleEffect(int)

// TODO 0x004E8600 CPlayerCreature::GetAlignmentGuiRoom(int)

// TODO 0x004E8740 CPlayerCreature::GetAlignmentAnimation(int)

// TODO 0x004ED1E0 CCamTransitionManager::CCamTransitionManager(CPlayerCreature*)

// TODO 0x004E8D00 CCamTransitionManager::NewCameraPointer(int)

// TODO 0x004E8A50 CCamTransitionManager::~CCamTransitionManager()

// TODO 0x004ED480 CCamTransitionManager::CheckCombatCamera(int, CPlayerCreature*)

// TODO 0x004E9040 CCamTransitionManager::SetPreviousPosition()

// TODO 0x004ED3C0 CCamTransitionManager::StartCombatEndTransition(CPlayerCreature*)

// TODO 0x004E8C80 CCamTransitionManager::CleanCameraPointer(int)

// PC 0x004E92F0
BOOL CPlayerCreature::ShouldPreventJitter() const
{
    return m_bPreventJitter;
}

// PC 0x004E9300
Vector CPlayerCreature::GetJitterPreviousMovement() const
{
    return m_vJitterPreviousMovement;
}

// PC 0x004E9330
Vector CPlayerCreature::GetJitterPreviousDesiredMovement() const
{
    return m_vJitterPreviousDesiredMovement;
}

// PC 0x004E9360
int CPlayerCreature::GetJitterFrameCount() const
{
    return m_nJitterFrameCount;
}

// PC 0x004E9370
void CPlayerCreature::ClearJittering()
{
    m_bPreventJitter = FALSE;
}

// PC 0x004E9380
void CPlayerCreature::SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount)
{
    if (nFrameCount < PLAYER_MAX_JITTER_FRAMES)
    {
        m_nJitterFrameCount = nFrameCount;
        m_bPreventJitter = TRUE;
        m_vJitterPreviousMovement = vMovement;
        m_vJitterPreviousDesiredMovement = vDesiredMovement;
    }
    else
    {
        m_bPreventJitter = FALSE;
    }
}

// TODO 0x004ED540 CPlayerCreature::SetStuckThisFrame(int)

// PC 0x004E9650
void CPlayerCreature::SetHealthBase(unsigned int nHealth)
{
    m_nHealthBase = nHealth;
    if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_COMBAT_HEALTH))
    {
        ((CPanelCombatHealth*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_COMBAT_HEALTH))->m_bStatsChanged = TRUE;
    }
}

// PC 0x004E96A0
void CPlayerCreature::SetChiBase(unsigned int nChi)
{
    m_nChiBase = nChi;
    if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_COMBAT_HEALTH))
    {
        ((CPanelCombatHealth*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_COMBAT_HEALTH))->m_bStatsChanged = TRUE;
    }
}

// PC 0x004E96F0
void CPlayerCreature::LockCurrentHenchman(int bLock)
{
    m_bLockCurrentHenchman = bLock;
}

// TODO 0x004ED730 CPlayerCreature::StyleSwitchProgression(int, unsigned int, int)

// PC 0x004EDAC0
const CExoString& CPlayerCreature::GetFullName()
{
    return m_sFullName;
}

// PC 0x004EDC80
unsigned char CPlayerCreature::GetGender()
{
    return m_nGender;
}

// PC 0x004EDAE0
unsigned long CPlayerCreature::GetHealthBase()
{
    return m_nHealthBase;
}

// PC 0x004EDAF0
unsigned long CPlayerCreature::GetChiBase()
{
    return m_nChiBase;
}

// PC 0x004EDAD0
void CPlayerCreature::SetDrunkBase(unsigned int nDrunk)
{
    m_nDrunkBase = nDrunk;
}

// PC 0x004EDC90
const CExoString& CPlayerCreature::GetSoundSet()
{
    return m_sSoundSet;
}

// PC 0x004EDCA0
CStyleDescriptor* CPlayerCreature::GetCurrentStyleDescriptor()
{
    return m_lStyles[m_nCurrentStyleIndex];
}

// PC 0x004EDB00
int CPlayerCreature::GetCharm()
{
    return m_nCharm + (int)ceil((GetBody() + GetMind()) * 0.5f);
}

// PC 0x004EDB80
int CPlayerCreature::GetIntimidate()
{
    return m_nIntimidate + (int)ceil((GetBody() + GetSpirit()) * 0.5f);
}

// PC 0x004EDC00
int CPlayerCreature::GetIntuition()
{
    return m_nIntuition + (int)ceil((GetSpirit() + GetMind()) * 0.5f);
}
