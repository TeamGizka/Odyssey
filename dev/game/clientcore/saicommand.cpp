#include "cgameobject.h"
#include "saicommand.h"
#include "cobject.h"
#include "ccreature.h"
#include "cclientexoapp.h"
#include "SSubActionHandler.h"
#include "ceffect.h"

// PC 0x00740CC0
unsigned int ThreatTable::GetEnemy(unsigned int nIndex)
{
    unsigned int oidEnemy = INVALID_OBJECT_ID;
    if (nIndex < size())
    {
        oidEnemy = (*this)[nIndex].m_oidEnemy;
    }
    return oidEnemy;
}

// PC 0x00740D10
float ThreatTable::GetThreatValue(unsigned int nIndex)
{
    float fThreat = 0.0f;
    if (nIndex < size())
    {
        ThreatEntry& cEntry = (*this)[nIndex];
        fThreat = cEntry.m_fProximityThreat + cEntry.m_fThreat;
    }
    return fThreat;
}

// PC 0x00740D70
int ThreatTable::FindEnemy(unsigned int oidEnemy)
{
    int nFound = -1;
    unsigned int nSize = size();
    for (unsigned int nIndex = 0; nIndex < nSize; nIndex++)
    {
        if ((*this)[nIndex].m_oidEnemy == oidEnemy)
        {
            nFound = nIndex;
        }
    }
    return nFound;
}

// PC 0x00740FA0
float ThreatTable::GetThreatValueByObjectID(unsigned int oidEnemy)
{
    float fThreat = 0.0f;
    int nIndex = FindEnemy(oidEnemy);
    if (nIndex != -1)
    {
        ThreatEntry& cEntry = (*this)[nIndex];
        fThreat = cEntry.m_fProximityThreat + cEntry.m_fThreat;
    }
    return fThreat;
}

// PC 0x00741900
void ThreatTable::ClearEnemy(unsigned int oidEnemy)
{
    int nIndex = FindEnemy(oidEnemy);
    if (nIndex != -1)
    {
        RemoveAt(nIndex);
    }
}

// PC 0x00741D80
void ThreatTable::UpdateThreat(unsigned int oidEnemy, float fThreatChange)
{
    unsigned int nSize = size();
    int nIndex = FindEnemy(oidEnemy);
    ThreatEntry* pEntry;
    if (nIndex != -1)
    {
        pEntry = &(*this)[nIndex];
        fThreatChange = pEntry->m_fThreat + fThreatChange;
        if (fThreatChange < 0.0)
        {
            fThreatChange = 0.0f;
        }
    }
    else
    {
        if (nSize == MAX_ENEMIES)
        {
            ThreatEntry& cLast = GetAt(MAX_ENEMIES - 1);
            float fLowest = cLast.m_fProximityThreat + cLast.m_fThreat;
            if (fThreatChange < fLowest)
            {
                return;
            }
        }
        SetSize(size() + 1);
        pEntry = &GetLast();
        pEntry->m_oidEnemy = oidEnemy;
        if (fThreatChange < 0.0)
        {
            fThreatChange = 0.0f;
        }
    }
    pEntry->m_fThreat = fThreatChange;
    Sort(ThreatEntryGreater());
    if (nSize > MAX_ENEMIES)
    {
        RemoveAt(nSize - 1);
    }
}

// PC 0x00742120
CSAISubAction::CSAISubAction()
{
    m_nSubActionId = 0;
    m_bCore = false;
    m_nUnused1 = 0;
    m_nElapsedTime = 0;
    m_nUnused2 = 0;
    m_nDuration = 0;
    m_nDelay = 0;
    m_pParameters = NULL;
}

// PC 0x00742140
CSAISubAction::~CSAISubAction()
{
    if (m_pParameters != NULL)
    {
        delete m_pParameters;
        m_pParameters = NULL;
    }
}

// PC 0x00742160
float CSAISubAction::GetProgress() const
{
    float fProgress = 1.0f;
    if (m_nDuration > 0)
    {
        fProgress = (float)m_nElapsedTime / (float)m_nDuration;
    }
    return fProgress;
}

// PC 0x00742190
BOOL CSCommandHandler::ClearCommand(CCObject* pObject, CSAICommand* pCommand, int nResult, BOOL bImmediate)
{
    int nCommandId = COMMAND_TYPE_INVALID;
    if (pCommand != NULL)
    {
        nCommandId = pCommand->m_nCommandId;
    }
    m_bClearImmediate = bImmediate;
    m_nClearResult = nResult;
    if (m_pClearCommand[nCommandId] != NULL)
    {
        return (this->*m_pClearCommand[nCommandId])(pCommand, pObject);
    }
    return FALSE;
}

// PC 0x007421D0
BOOL CSCommandHandler::ExecuteEquipItemCommand(CSAICommand* pCommand, CCObject* pObject)
{
    return TRUE;
}

// PC 0x007421E0
BOOL CSCommandHandler::ExecuteExamineCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CCCreature* pCreature = pObject->AsCreature();
    return TRUE;
}

// PC 0x00742200
BOOL CSCommandHandler::ExecuteTurnCommand(CSAICommand* pCommand, CCObject* pObject)
{
    pObject->AddSubAction(SUBACTION_ID_TURN, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
    return TRUE;
}

// PC 0x00742280
BOOL CSCommandHandler::ExecuteDropItemCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CDataArrays* pParameters = NULL;
    CCCreature* pCreature = pObject->AsCreature();
    if (pCreature != NULL)
    {
        pParameters = new CDataArrays();
        pParameters->SetVector(0, pCommand->GetParameters()->GetVector(0));
        pCreature->AddSubAction(SUBACTION_ID_MOVE_TO_POINT, pParameters, FALSE, false, 0);
        pParameters = new CDataArrays();
        pParameters->SetVector(0, pCommand->GetParameters()->GetVector(0));
        pCreature->AddSubAction(SUBACTION_ID_CHANGE_FACING_POINT, pParameters, FALSE, false, 0);
        pCreature->AddSubAction(SUBACTION_ID_DROP_ITEM, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
    }
    return TRUE;
}

// PC 0x007423C0
BOOL CSCommandHandler::ExecutePickupItemCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CDataArrays* pParameters = NULL;
    CCCreature* pCreature = pObject->AsCreature();
    if (pCreature != NULL)
    {
        pParameters = new CDataArrays();
        pParameters->SetVector(0, pCommand->GetParameters()->GetVector(0));
        pCreature->AddSubAction(SUBACTION_ID_MOVE_TO_POINT, pParameters, FALSE, false, 0);
        pParameters = new CDataArrays();
        pParameters->SetVector(0, pCommand->GetParameters()->GetVector(0));
        pCreature->AddSubAction(SUBACTION_ID_CHANGE_FACING_POINT, pParameters, FALSE, false, 0);
        pCreature->AddSubAction(SUBACTION_ID_PICKUP_ITEM, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
    }
    return TRUE;
}

// PC 0x00742500
BOOL CSCommandHandler::ExecuteForceFollowObjectCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_FORCE_FOLLOW_OBJECT, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x007425A0
BOOL CSCommandHandler::ExecuteObjectCommand(CSAICommand* pCommand, CCObject* pObject)
{
    return pObject != NULL;
}

// PC 0x007425B0
BOOL CSCommandHandler::ExecuteDoFunctionCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_DO_FUNCTION, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
    }
    return TRUE;
}

// PC 0x00742640
BOOL CSCommandHandler::ExecuteDoEventCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_DO_EVENT, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
    }
    return TRUE;
}

// PC 0x007426D0
BOOL CSCommandHandler::ExecuteJumpToObjectCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_JUMP_TO_OBJECT, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00742770
BOOL CSCommandHandler::ExecuteJumpToPointCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_JUMP_TO_POINT, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00742810
BOOL CSCommandHandler::ExecuteSpeakStringCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_SPEAK, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x007428B0
BOOL CSCommandHandler::ExecuteSpeakStrRefCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_SPEAK_STRREF, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00742950
BOOL CSCommandHandler::ExecuteWaitCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_WAIT, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x007429F0
BOOL CSCommandHandler::ExecuteSheathingCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CDataArrays* pParameters = new CDataArrays();
    pParameters->SetInteger(0, pCommand->GetParameters()->GetInteger(1));
    pObject->AddSubAction(SUBACTION_ID_WAIT, pParameters, FALSE, false, 0);
    pObject->AddSubAction(SUBACTION_ID_SHEATHING, new CDataArrays(*pCommand->GetParameters()), FALSE, true, 0);
    return TRUE;
}

// PC 0x00742AD0
BOOL CSCommandHandler::ExecutePlaySoundCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_PLAY_SOUND, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00742B70
BOOL CSCommandHandler::ExecuteEffectCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject->AsCreature() == NULL || pCommand == NULL)
    {
        return FALSE;
    }
    CDataArrays* pParameters = new CDataArrays(*pCommand->GetParameters());
    pParameters->SetInteger(0, 0);
    pObject->AddSubAction(SUBACTION_ID_EXECUTE_EFFECT, pParameters, FALSE, false, 0);
    return TRUE;
}

// PC 0x00742C30
BOOL CSCommandHandler::ExecuteFlyCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject->AsCreature() != NULL)
    {
        pObject->AddSubAction(SUBACTION_ID_FLY, new CDataArrays(*pCommand->GetParameters()), FALSE, false, 0);
        return TRUE;
    }
    return FALSE;
}

// PC 0x00742DA0
BOOL CSCommandHandler::ExecuteCommand(CCObject* pObject, CSAICommand* pCommand)
{
    if (pCommand != NULL && pObject != NULL)
    {
        int nCommandId = pCommand->m_nCommandId;
        if (m_pExecuteCommand[nCommandId] != NULL)
        {
            if (pObject->m_pSubActionQueue != NULL)
            {
                pObject->m_pSubActionQueue->m_pCurrentCommand = pCommand;
            }
            pObject->OnCommandStarted(pCommand->m_nCommandId);
            return (this->*m_pExecuteCommand[nCommandId])(pCommand, pObject);
        }
    }
    return FALSE;
}

// PC 0x00745240
void CSAISubActionQueue::RemoveSubAction(CSAISubAction* pSubAction)
{
    m_lstSubActions.Remove(pSubAction);
}

// PC 0x00745AE0
CSAISubActionQueue::CSAISubActionQueue()
    : m_lstSubActions(NULL)
{
    m_pCurrentCommand = NULL;
    m_bClearRequested = false;
    m_pCurrentSubAction = NULL;
}

// PC 0x00745B10
void CSAISubActionQueue::ClearSubActions()
{
    CSSubActionHandler* pSubActionHandler = g_pAppManager->m_pServerAIMaster->m_pSubActionHandler;
    ECBase::ECLinkedList<CSAISubAction*>::Position position;
    CSAISubAction* pSubAction = m_lstSubActions.First(position);
    while (position.m_bValid == true)
    {
        CSAISubAction* pNext = m_lstSubActions.Next(position);
        if (pSubAction != m_pCurrentSubAction)
        {
            m_lstSubActions.Remove(pSubAction);
            pSubActionHandler->FreeSubAction(pSubAction);
            pSubAction = pNext;
        }
        else
        {
            m_bClearRequested = true;
        }
    }
}

// PC 0x00745C50
CSAISubActionQueue::~CSAISubActionQueue()
{
    ClearSubActions();
    if (m_pCurrentCommand != NULL)
    {
        g_pAppManager->m_pServerAIMaster->m_pCommandHandler->m_Commands.Free(m_pCurrentCommand);
        m_pCurrentCommand = NULL;
    }
}

// PC 0x00746B30
BOOL CSCommandHandler::ClearAttackCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CCCreature* pCreature = pObject->AsCreature();
    if (pCreature != NULL)
    {
        if (m_nClearResult != COMMAND_SUCCESSFUL && pCreature->GetRangeWeaponEquipped() == TRUE)
        {
            pCreature->PlayAnimation(1, 1.0f, -2.0f, true);
        }
        pCreature->ClearMotion();
    }
    return ClearGenericCommand(pCommand, pObject);
}

// PC 0x00746D60
BOOL CSCommandHandler::ClearMoveToPointCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CCCreature* pCreature = pObject->AsCreature();
    if (pCreature != NULL && m_nClearResult != COMMAND_SUCCESSFUL)
    {
        pCreature->StopMovement();
    }
    bool bDeactivatePending = pObject->m_bDeactivatePending;
    BOOL bResult = ClearGenericCommand(pCommand, pObject);
    if (bDeactivatePending)
    {
        pObject->SetActive(false);
    }
    return bResult;
}

// PC 0x00746DC0
BOOL CSCommandHandler::ClearMoveToMultiplePointsCommand(CSAICommand* pCommand, CCObject* pObject)
{
    return ClearMoveToPointCommand(pCommand, pObject);
}

// PC 0x00746DD0
BOOL CSCommandHandler::ClearMoveToObjectCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CCCreature* pCreature = pObject->AsCreature();
    if (pCreature != NULL && m_nClearResult != COMMAND_SUCCESSFUL)
    {
        pCreature->StopMovement();
    }
    return ClearGenericCommand(pCommand, pObject);
}

// PC 0x00746E10
BOOL CSCommandHandler::ClearTurnCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CCCreature* pCreature = pObject->AsCreature();
    if (pCreature != NULL)
    {
        MovementController* pMovementController = pCreature->GetMovementController();
        pMovementController->SetDesiredDirection(Math::Vector3f(0.0f, 0.0f, 0.0f));
        pMovementController->SetMovementMode(MOVEMENT_MODE_NONE);
    }
    return ClearGenericCommand(pCommand, pObject);
}

// PC 0x00746E70
BOOL CSCommandHandler::ClearEquipItemCommand(CSAICommand* pCommand, CCObject* pObject)
{
    return ClearGenericCommand(pCommand, pObject);
}

// PC 0x00746E80
BOOL CSCommandHandler::ClearPlayAnimationCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        CDataArrays* pParameters = pCommand->GetParameters();
        if (pParameters != NULL)
        {
            CCCreature* pCreature = pObject->AsCreature();
            if (pCreature != NULL)
            {
                if (pParameters->GetBool(5) == TRUE)
                {
                    pCreature->SetMovementEnabled(true);
                }
                pCreature->m_NodeAttachSystem.Detach();
            }
        }
    }
    bool bDeactivatePending = pObject->m_bDeactivatePending;
    BOOL bResult = ClearGenericCommand(pCommand, pObject);
    if (bDeactivatePending)
    {
        pObject->SetActive(false);
    }
    return bResult;
}

// PC 0x00747250
BOOL CSCommandHandler::ClearEffectCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL)
    {
        if (pCommand != NULL && pCommand->GetParameters() != NULL)
        {
            CCCreature* pCreature = pObject->AsCreature();
            if (pCreature != NULL)
            {
                pCreature->SetMovementEnabled(true);
                pCreature->ClearAnimatePosition();
                pCreature->m_NodeAttachSystem.Detach();
                pCreature->m_NodeAttachSystem.DetachAttachedCreature();
            }
        }
        if (pObject->m_pEffectsList != NULL)
        {
            CGameEffect* pEffect = pObject->m_pEffectsList->GetCurrentEffect();
            if (pEffect != NULL && pEffect->m_nType == EFFECT_TYPE_PARALYZE)
            {
                pObject->SetEffectsVisible(false);
            }
        }
    }
    return ClearGenericCommand(pCommand, pObject);
}

// PC 0x007472E0
BOOL CSCommandHandler::ClearInteractCommand(CSAICommand* pCommand, CCObject* pObject)
{
    if (pObject != NULL && pCommand != NULL)
    {
        CCCreature* pCreature = pObject->AsCreature();
        if (pCreature != NULL)
        {
            pCreature->SetMovementEnabled(true);
            pCreature->ClearAnimatePosition();
        }
    }
    return ClearGenericCommand(pCommand, pObject);
}

// PC 0x00747330
BOOL CSCommandHandler::ClearFlyCommand(CSAICommand* pCommand, CCObject* pObject)
{
    CCCreature* pCreature = pObject->AsCreature();
    if (pCreature != NULL)
    {
        pCreature->OnAnimatedMoveEnd();
    }
    return ClearGenericCommand(pCommand, pObject);
}
