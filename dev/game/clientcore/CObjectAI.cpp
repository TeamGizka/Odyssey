#include "cobject.h"
#include "ccreature.h"
#include "cclientexoapp.h"
#include "saicommand.h"
#include "SSubActionHandler.h"
#include "m2da.h"
#include "rules.h"

// PC 0x0073C5F0
CSAICommand* CCObject::GetCurrentCommand()
{
    return m_pSubActionQueue->m_pCurrentCommand;
}

// PC 0x0073C600
int CCObject::GetCurrentCommandType() const
{
    CSAICommand* pCommand = m_pSubActionQueue->m_pCurrentCommand;
    if (pCommand != NULL)
    {
        return pCommand->m_nCommandId;
    }
    return COMMAND_TYPE_INVALID;
}

// PC 0x0073C650
bool CCObject::HasCommand(int nCommandType)
{
    bool bFound = true;
    if (GetCurrentCommandType() != nCommandType)
    {
        bFound = false;
        ECBase::ECLinkedList<CSAICommand*>::Position position;
        for (CSAICommand* pCommand = m_lstCommands.First(position); pCommand != NULL; pCommand = m_lstCommands.Next(position))
        {
            if (pCommand->m_nCommandId == nCommandType)
            {
                bFound = true;
                break;
            }
        }
    }
    return bFound;
}

// PC 0x0073C6D0
CSAICommand* CCObject::GetCommandByIndex(unsigned short nIndex)
{
    ECBase::ECLinkedList<CSAICommand*>::Position position;
    CSAICommand* pCommand = m_lstCommands.First(position);
    int nCurrent = 0;
    while (pCommand != NULL)
    {
        if (nCurrent == nIndex)
        {
            return pCommand;
        }
        pCommand = m_lstCommands.Next(position);
        nCurrent++;
    }
    return NULL;
}

// PC 0x0073C730
void CCObject::ClearCurrentCommand(int nResult, BOOL bImmediate, bool bWithCore, bool bIncludeStatic)
{
    CSAICommand* pCommand = GetCurrentCommand();
    if (pCommand == NULL)
    {
        return;
    }
    if (pCommand->m_bStatic == FALSE || (pCommand->m_bStatic == TRUE && (bImmediate == TRUE || bIncludeStatic)))
    {
        CSAISubAction* pSubAction = m_pSubActionQueue->GetHeadSubAction();
        if (pSubAction == NULL || bWithCore == true || (bWithCore == false && pSubAction->m_bCore == false))
        {
            m_pSubActionQueue->ClearSubActions();
            g_pAppManager->m_pServerAIMaster->ClearCommand(this, pCommand, nResult, bImmediate);
        }
    }
}

// PC 0x0073C7B0
int CCObject::GetCurrentSubActionType()
{
    CSAISubAction* pSubAction = m_pSubActionQueue->GetHeadSubAction();
    if (pSubAction != NULL)
    {
        return pSubAction->m_nSubActionId;
    }
    return 0;
}

// PC 0x0073C7D0
void CCObject::StartNextCommand()
{
    if (m_lstCommands.GetCount() != 0)
    {
        CSAICommand* pCommand = m_lstCommands.PopHead();
        if (pCommand != NULL)
        {
            CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
            if (pAIMaster != NULL)
            {
                pAIMaster->ExecuteCommand(this, pCommand);
            }
        }
    }
}

// PC 0x0073C930
void CCObject::ClearAllCommands(bool bWithCore, bool bIncludeStatic)
{
    CSCommandHandler* pCommandHandler = g_pAppManager->m_pServerAIMaster->m_pCommandHandler;
    ECBase::ECLinkedList<CSAICommand*>::Position position;
    CSAICommand* pCommand = m_lstCommands.First(position);
    while (position.m_bValid == true)
    {
        CSAICommand* pNext = m_lstCommands.Next(position);
        if (pCommand != NULL && pCommand->m_bStatic == FALSE)
        {
            m_lstCommands.Remove(pCommand);
            pCommandHandler->m_Commands.Free(pCommand);
        }
        pCommand = pNext;
    }
    ClearCurrentCommand(COMMAND_FAILED_COMMAND_CLEARED, FALSE, bWithCore, bIncludeStatic);
}

// PC 0x0073C9E0
void CCObject::RemoveCommand(unsigned short nId)
{
    ECBase::ECLinkedList<CSAICommand*>::Position position;
    CSAICommand* pCommand = GetCurrentCommand();
    if (pCommand != NULL && pCommand->m_nId == nId)
    {
        ClearCurrentCommand(COMMAND_FAILED_COMMAND_CLEARED, FALSE, true, false);
        return;
    }
    for (pCommand = m_lstCommands.First(position); pCommand != NULL; pCommand = m_lstCommands.Next(position))
    {
        if (pCommand->m_nId == nId)
        {
            m_lstCommands.RemoveAt(position);
            g_pAppManager->m_pServerAIMaster->m_pCommandHandler->m_Commands.Free(pCommand);
            return;
        }
    }
}

// PC 0x0073CA90
void CCObject::RemoveCommandByIndex(unsigned short nIndex)
{
    ECBase::ECLinkedList<CSAICommand*>::Position position;
    CSAICommand* pCommand = m_lstCommands.First(position);
    int nCurrent = 0;
    while (pCommand != NULL)
    {
        if (nCurrent == nIndex)
        {
            m_lstCommands.RemoveAt(position);
            g_pAppManager->m_pServerAIMaster->m_pCommandHandler->m_Commands.Free(pCommand);
            return;
        }
        pCommand = m_lstCommands.Next(position);
        nCurrent++;
    }
}

// PC 0x0073CB20
void CCObject::SetLastCommand(CSAICommand* pCommand)
{
    if (m_pLastCommand != NULL)
    {
        g_pAppManager->m_pServerAIMaster->m_pCommandHandler->m_Commands.Free(m_pLastCommand);
    }
    m_pLastCommand = pCommand;
}

// PC 0x0073CB60
int CCObject::RunSubActions(unsigned long nCalendarDay, unsigned long nTimeOfDay, unsigned int nElapsedTime)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSSubActionHandler* pSubActionHandler = pAIMaster->m_pSubActionHandler;
    int nResult = COMMAND_SUCCESSFUL;
    int nTimeUsed = 0;
    ECBase::ECLinkedList<CSAISubAction*>::Position position;
    CSAISubAction* pSubAction = m_pSubActionQueue->m_lstSubActions.First(position);
    while (position.m_bValid == true)
    {
        if (pSubAction != NULL)
        {
            if (pSubAction->m_nDelay > 0 && pSubAction->m_nDuration > 0)
            {
                nTimeUsed = max(pSubAction->m_nDelay, nTimeUsed);
                pSubAction->SetDelay((int)(pSubAction->m_nDelay - nElapsedTime) < 0 ? 0 : pSubAction->m_nDelay - nElapsedTime);
            }
            if (nTimeUsed < nElapsedTime && pSubAction->m_nDelay == 0)
            {
                int nDuration = pSubAction->m_nDuration;
                if (nDuration > 0)
                {
                    int nElapsed = pSubAction->m_nElapsedTime;
                    if (nElapsed < nDuration)
                    {
                        unsigned int nEnd = nTimeUsed + nDuration - nElapsed;
                        if (nEnd >= nElapsedTime)
                        {
                            nEnd = nElapsedTime;
                        }
                        pSubAction->m_nElapsedTime += nEnd - nTimeUsed;
                        nTimeUsed = nEnd;
                    }
                }
                m_pSubActionQueue->m_pCurrentSubAction = pSubAction;
                nResult = pAIMaster->m_pSubActionHandler->RunSubAction(this, pSubAction);
                m_pSubActionQueue->m_pCurrentSubAction = NULL;
                if (m_pSubActionQueue->m_bClearRequested)
                {
                    nResult = COMMAND_FAILED_COMMAND_CLEARED;
                    m_pSubActionQueue->m_bClearRequested = false;
                }
                if (nResult != COMMAND_IN_PROGRESS)
                {
                    m_pSubActionQueue->RemoveSubAction(pSubAction);
                    pSubActionHandler->FreeSubAction(pSubAction);
                    if (nResult != COMMAND_SUCCESSFUL)
                    {
                        return nResult;
                    }
                    pSubAction = m_pSubActionQueue->m_lstSubActions.First(position);
                    continue;
                }
                nTimeUsed = nElapsedTime;
            }
        }
        pSubAction = m_pSubActionQueue->m_lstSubActions.Next(position);
    }
    return nResult;
}

// PC 0x0073CD10
BOOL CCObject::AddCommand(CSAICommand* pCommand, BOOL bAddToFront, int nAddBehavior)
{
    if (pCommand == NULL)
    {
        return FALSE;
    }
    BOOL bPlayerIssued = pCommand->m_bPlayerIssued;
    if (bPlayerIssued)
    {
        CScriptEvent* pEvent = new CScriptEvent();
        pEvent->m_nEventType = EVENT_TYPE_PLAYER_COMMAND_ADDED;
        pEvent->m_nCaller = m_idSelf.GetValue();
        pEvent->SetObjectID(0, m_idSelf.GetValue());
        pEvent->SetInteger(0, pCommand->m_nCommandId);
        ProcessScriptEvent(&pEvent);
    }
    unsigned int nColumn = TWODA_COLUMN_ADD_BEHAVIOR;
    if (GetCurrentCommandType() == pCommand->m_nCommandId)
    {
        nColumn = TWODA_COLUMN_ADD_BEHAVIOR_SELF;
    }
    if (nAddBehavior == ADD_BEHAVIOR_DEFAULT)
    {
        nAddBehavior = ADD_BEHAVIOR_QUEUE;
        C2DASource* pCommands = g_pRules->m_p2DArrays->Get2DA(TWODA_COMMANDS);
        if (pCommands != NULL)
        {
            pCommands->GetInteger(pCommand->m_nCommandId, nColumn, nAddBehavior);
        }
    }
    bool bWithCore = false;
    if (AsCreature() != NULL && nAddBehavior == ADD_BEHAVIOR_CLEAR_NEW_TARGET)
    {
        unsigned int oidTarget = pCommand->m_pParameters->GetObjectID(0);
        bWithCore = oidTarget != AsCreature()->m_pCombatController->m_nAttackTarget;
    }
    switch (nAddBehavior)
    {
        case ADD_BEHAVIOR_CLEAR:
            ClearAllCommands(false, false);
            break;
        case ADD_BEHAVIOR_CLEAR_WITH_CORE:
            ClearAllCommands(true, false);
            break;
        case ADD_BEHAVIOR_CLEAR_NEW_TARGET:
            ClearAllCommands(bWithCore, false);
            break;
    }
    if (bAddToFront == TRUE)
    {
        m_lstCommands.AddHead(pCommand);
    }
    else
    {
        m_lstCommands.AddTail(pCommand);
    }
    if (AsCreature() != NULL && pCommand->m_nCommandId == COMMAND_TYPE_USE_ABILITY)
    {
        int nAbility = pCommand->m_pParameters->GetInteger(0);
        CCCreature* pCreature = AsCreature();
        pCreature->m_attrStats.GetValue()->CancelModalAbilities(false, nAbility, false);
    }
    return TRUE;
}

// PC 0x0073CF20
void CCObject::InsertSubAction(CSAISubAction* pSubAction, BOOL bAddToFront)
{
    if (bAddToFront)
    {
        m_pSubActionQueue->m_lstSubActions.AddHead(pSubAction);
    }
    else
    {
        m_pSubActionQueue->m_lstSubActions.AddTail(pSubAction);
    }
}

// PC 0x0073D000
BOOL CCObject::AddCommand(unsigned char nCommandId, CDataArrays* pParameters, BOOL bAddToFront, BOOL bStatic, BOOL bPlayerIssued, int nAddBehavior, bool bCommandComplete)
{
    CSAICommand* pCommand = g_pAppManager->m_pServerAIMaster->m_pCommandHandler->NewCommand();
    pCommand->SetCommandId(nCommandId);
    pCommand->m_pParameters = pParameters;
    pCommand->m_bStatic = bStatic;
    pCommand->m_bCommandComplete = bCommandComplete;
    pCommand->m_bPlayerIssued = bPlayerIssued;
    AddCommand(pCommand, bAddToFront, nAddBehavior);
    return TRUE;
}

// PC 0x0073D060
BOOL CCObject::AddCommand(unsigned char nCommandId, CDataArrays* pParameters, BOOL bAddToFront)
{
    return AddCommand(nCommandId, pParameters, bAddToFront, FALSE, TRUE, ADD_BEHAVIOR_DEFAULT, true);
}

// PC 0x0073D080
BOOL CCObject::AddJumpToLocationCommand(const Math::Vector3f& vPosition, unsigned int oidArea, BOOL bInstant, BOOL bAddToFront, BOOL bStatic)
{
    CDataArrays* pParameters = new CDataArrays();
    pParameters->SetVector(0, vPosition);
    pParameters->SetVector(1, m_vOrientation);
    pParameters->SetBool(0, bInstant);
    pParameters->SetObjectID(0, oidArea);
    AddCommand(COMMAND_TYPE_JUMP_TO_LOCATION, pParameters, bAddToFront, bStatic, FALSE, ADD_BEHAVIOR_DEFAULT, true);
    return TRUE;
}

// PC 0x0073D4D0
void CCObject::AddSubAction(int nSubActionId, CDataArrays* pParameters, BOOL bAddToFront, bool bCore, int nDuration)
{
    CSAISubAction* pSubAction = g_pAppManager->m_pServerAIMaster->m_pSubActionHandler->NewSubAction();
    pSubAction->m_nSubActionId = nSubActionId;
    pSubAction->m_pParameters = pParameters;
    pSubAction->m_bCore = bCore;
    pSubAction->m_nDuration = nDuration;
    InsertSubAction(pSubAction, bAddToFront);
}
