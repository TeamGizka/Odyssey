///////////////////////////////////////////////////////////////////////////////
//  cjournal.cpp
//
//  The journal of the player: quests, their task groups and tasks.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include "cjournal.h"
#include "resgff.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "../script/script.h"

// PC 0x004599E0
BOOL CQuest::IsActive()
{
    if (m_bActive && !m_bComplete)
    {
        return TRUE;
    }
    return FALSE;
}

// PC 0x00459A30
CTask::CTask()
{
    m_bComplete = FALSE;
    m_nIndex = -1;
    m_nQuestIndex = -1;
    m_nNextTaskGroup = CJOURNAL_NEXT_TASKGROUP_NONE;
    m_pTaskGroup = NULL;
}

// PC 0x0045AD90
void CTask::SetComplete(BOOL bComplete)
{
    m_bComplete = bComplete;
    if (m_bComplete && m_pTaskGroup != NULL)
    {
        CExoLocString& lsSummary = m_lsQuestSummaryPost;
        if (lsSummary.m_dwStringRef != STRREF_INVALID || (lsSummary.m_sString.m_sString != NULL && lsSummary.m_sString.m_sString[0] != 0))
        {
            m_pTaskGroup->m_pQuest->SetDescription(lsSummary);
        }

        if (!m_pTaskGroup->IsComplete())
        {
            CTask* pNextTask = m_pTaskGroup->GetTask(m_nIndex + 1);
            if (pNextTask != NULL)
            {
                CExoLocString& lsText = pNextTask->m_lsQuestSummaryPre;
                if (lsText.m_dwStringRef != STRREF_INVALID || (lsText.m_sString.m_sString != NULL && lsText.m_sString.m_sString[0] != 0))
                {
                    m_pTaskGroup->m_pQuest->SetDescription(lsText);
                }
            }
        }
        else
        {
            m_pTaskGroup->SetActive(FALSE);
            if (m_nNextTaskGroup != CJOURNAL_NEXT_TASKGROUP_NONE)
            {
                if (m_nNextTaskGroup == CJOURNAL_NEXT_TASKGROUP_COMPLETE)
                {
                    m_pTaskGroup->m_pQuest->SetComplete();
                    m_pTaskGroup->m_pQuest->m_bActive = FALSE;
                }
                else
                {
                    m_pTaskGroup->m_pQuest->GetTaskGroup(m_nNextTaskGroup)->SetActive(TRUE);
                }
            }
        }
    }
}

// PC 0x00459AD0
void CTaskGroup::SetComplete(BOOL bComplete)
{
    m_bComplete = bComplete;
    if (m_bComplete && m_cOnComplete.IsValid())
    {
        CExoString sScript;
        m_cOnComplete.CopyToString(sScript);
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            g_pAppBase->GetVirtualMachine()->RunScript(&sScript, pPlayer->GetId().GetId(), TRUE);
        }
    }
}

// PC 0x0045A2F0
BOOL CTaskGroup::IsComplete()
{
    if (m_bComplete)
    {
        return TRUE;
    }

    for (int nTask = 0; nTask < m_lstTasks.num; nTask++)
    {
        CTask* pTask = m_pQuest->GetTask(m_lstTasks[nTask]);
        if (pTask->m_bComplete != !m_bANDGroup)
        {
            continue;
        }
        SetComplete(!m_bANDGroup);
        return m_bComplete;
    }

    SetComplete(m_bANDGroup);
    return m_bComplete;
}
// PC 0x0045A230
CTask* CTaskGroup::GetTask(int nTask)
{
    if (nTask >= m_lstTasks.num)
    {
        return NULL;
    }
    return m_pQuest->GetTask(m_lstTasks[nTask]);
}

// PC 0x0045A280
void CTaskGroup::SetActive(BOOL bActive)
{
    m_bActive = bActive;
    if (m_bActive && m_pQuest != NULL && !m_pQuest->m_bComplete)
    {
        CTask* pTask = GetTask(0);
        if (pTask != NULL)
        {
            CExoLocString& lsText = pTask->m_lsQuestSummaryPre;
            if (lsText.m_dwStringRef != STRREF_INVALID || (lsText.m_sString.m_sString != NULL && lsText.m_sString.m_sString[0] != 0))
            {
                m_pQuest->SetDescription(lsText);
            }
        }
        m_pQuest->m_bUpdated = TRUE;
    }
}

// PC 0x0045A390
CQuest::CQuest()
{
    m_bMainQuest = FALSE;
    m_bActive = FALSE;
    m_bComplete = FALSE;
    m_bFailed = FALSE;
    m_bUpdated = FALSE;
    m_nIndex = 0;
    m_ftTimestamp.dwHighDateTime = 0;
    m_ftTimestamp.dwLowDateTime = 0;
}

// PC 0x0045AE80
CQuest::~CQuest()
{
    for (int nTaskGroup = 0; nTaskGroup < m_lstTaskGroups.GetSize(); nTaskGroup++)
    {
        delete m_lstTaskGroups[nTaskGroup];
    }
    m_lstTaskGroups.RemoveAll();

    for (int nIndex = 0; nIndex < m_lstTasks.GetSize(); nIndex++)
    {
        delete m_lstTasks[nIndex];
    }
    m_lstTasks.RemoveAll();
}

// PC 0x0045AD10
CTaskGroup* CQuest::AddNewTaskGroup()
{
    CTaskGroup* pTaskGroup = new CTaskGroup();
    m_lstTaskGroups.Add(pTaskGroup);
    return pTaskGroup;
}

// PC 0x0045B010
CTask* CQuest::AddTask(CExoLocString& lsName)
{
    CTask* pTask = new CTask();
    pTask->SetComplete(FALSE);
    pTask->m_lsName = lsName;
    pTask->m_nIndex = (char)m_lstTasks.num;
    pTask->m_nQuestIndex = (char)m_nIndex;
    m_lstTasks.Add(pTask);
    return pTask;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00459D70
CTaskGroup* CQuest::GetTaskGroup(int nTaskGroup)
{
    if (nTaskGroup >= 0 && nTaskGroup < m_lstTaskGroups.num)
    {
        return m_lstTaskGroups[nTaskGroup];
    }

    char sBuffer[80];
    _snprintf(sBuffer, 80, "GetTaskGroup(): TaskGroup \"%d\" Not Found!\n", nTaskGroup);
    sBuffer[79] = 0;
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sBuffer);
    return NULL;
}

//
//
//
//
//
//
//
//
//
//
// PC 0x0045A450
CTask* CQuest::GetTaskFromTaskGroup(int nTaskGroup, int nTask)
{
    if (nTaskGroup < 0 || nTaskGroup > m_lstTaskGroups.num)
    {
        char sBuffer[80];
        _snprintf(sBuffer, 80, "GetTaskFromTaskGroup(): Task \"%d\" in TaskGroup \"%d\" Not Found!\n", nTask, nTaskGroup);
        sBuffer[79] = 0;
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sBuffer);
        return NULL;
    }
    return m_lstTaskGroups[nTaskGroup]->GetTask(nTask);
}

// PC 0x0045A420
CTask* CQuest::GetTaskFromTaskGroupByIdentifier(int nTaskGroup, int nTaskIdentifier)
{
    CTaskGroup* pTaskGroup = GetTaskGroupByIdentifier(nTaskGroup);
    if (pTaskGroup != NULL)
    {
        return pTaskGroup->m_pQuest->GetTaskByIdentifier(nTaskIdentifier);
    }
    return NULL;
}

//
//
//
//
//
//
//
//
//
// PC 0x00459DF0
CTask* CQuest::GetTask(int nTask)
{
    if (nTask < 0 || nTask > m_lstTasks.num)
    {
        char sBuffer[80];
        _snprintf(sBuffer, 80, "GetTask(): Task \"%d\" Not Found!\n", nTask);
        sBuffer[79] = 0;
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sBuffer);
        return NULL;
    }
    return m_lstTasks[nTask];
}

// PC 0x00459CF0
CTaskGroup* CQuest::GetTaskGroupByIdentifier(int nTaskGroup)
{
    for (int nIndex = 0; nIndex < m_lstTaskGroups.num; nIndex++)
    {
        if (m_lstTaskGroups[nIndex]->m_nIdentifier == nTaskGroup)
        {
            return m_lstTaskGroups[nIndex];
        }
    }
    return NULL;
}

//
//
//
//
// PC 0x00459E90
CTask* CQuest::GetTaskByIdentifier(int nTaskIdentifier)
{
    for (int nIndex = 0; nIndex < m_lstTasks.num; nIndex++)
    {
        if (m_lstTasks[nIndex]->m_nIdentifier == nTaskIdentifier)
        {
            return m_lstTasks[nIndex];
        }
    }

    char sBuffer[80];
    _snprintf(sBuffer, 80, "GetTaskByIdentifier(): Task \"%d\" in Quest \"%s\" Not Found!\n", nTaskIdentifier, m_cResRef.GetResRefStr());
    sBuffer[79] = 0;
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sBuffer);
    return NULL;
}

// PC 0x0045A500
void CQuest::FailQuest()
{
    for (int nIndex = 0; nIndex < m_lstTaskGroups.num; nIndex++)
    {
        m_lstTaskGroups[nIndex]->SetActive(FALSE);
    }
    m_bComplete = FALSE;
    m_bFailed = TRUE;
}

// PC 0x0045A5D0
CJournal::CJournal(CPlayerCreature* pPlayerCreature)
{
    m_pPlayerCreature = pPlayerCreature;
    m_lstSortedQuests.RemoveAll();
}

// PC 0x0045BCD0
CJournal::~CJournal()
{
    m_lstSortedQuests.RemoveAll();
    for (int nIndex = 0; nIndex < m_lstQuests.num; nIndex++)
    {
        delete m_lstQuests[nIndex];
    }
    m_lstQuests.RemoveAll();
}

// PC 0x0045A640
BOOL CJournal::SaveQuest(CResStruct* pStruct, CResGFF* pGFF, int nQuest)
{
    if (nQuest < 0 || nQuest >= m_lstQuests.num)
    {
        return FALSE;
    }
    if (pStruct == NULL || pGFF == NULL)
    {
        return FALSE;
    }

    CResStruct cTaskStruct;
    CResStruct cTaskGroupStruct;
    CResList lTaskGroupList;
    CResList lTaskList;
    CResList lTaskIndexList;
    int nIndex;

    CQuest* pQuest = m_lstQuests[nQuest];
    pGFF->WriteFieldINT(pStruct, pQuest->m_bMainQuest, "QuestType");
    pGFF->WriteFieldCExoLocString(pStruct, pQuest->m_lsName, "QuestName", CExoLocString());
    pGFF->WriteFieldCExoLocString(pStruct, pQuest->m_lsDescription, "QuestDescription", CExoLocString());
    pGFF->WriteFieldCResRef(pStruct, pQuest->m_cResRef, "QuestResRef", "");
    if (pQuest->m_bActive && !pQuest->m_bComplete)
    {
        pGFF->WriteFieldINT(pStruct, TRUE, "QuestActive");
    }
    int bComplete = pQuest->m_bComplete;
    if (bComplete)
    {
        pGFF->WriteFieldINT(pStruct, bComplete, "QuestComplete");
    }
    if (pQuest->m_ftTimestamp.dwHighDateTime != 0)
    {
        pGFF->WriteFieldDWORD(pStruct, pQuest->m_ftTimestamp.dwHighDateTime, "TimeHi");
    }
    if (pQuest->m_ftTimestamp.dwLowDateTime != 0)
    {
        pGFF->WriteFieldDWORD(pStruct, pQuest->m_ftTimestamp.dwLowDateTime, "TimeLo");
    }
    int bUpdated = pQuest->m_bUpdated;
    if (bUpdated)
    {
        pGFF->WriteFieldINT(pStruct, bUpdated, "QuestUpdated");
    }

    pGFF->AddList(&lTaskList, pStruct, "TaskList");
    int nTasks = pQuest->m_lstTasks.num;
    for (nIndex = 0; nIndex < nTasks; nIndex++)
    {
        CTask* pTask = pQuest->GetTask(nIndex);
        pGFF->AddListElement(&cTaskStruct, &lTaskList, 0);
        pGFF->WriteFieldCExoLocString(&cTaskStruct, pTask->m_lsName, "TaskName", CExoLocString());
        pGFF->WriteFieldCExoLocString(&cTaskStruct, pTask->m_lsSummary, "TaskSummary", CExoLocString());
        pGFF->WriteFieldCExoLocString(&cTaskStruct, pTask->m_lsQuestSummaryPost, "QuestSummaryPost", CExoLocString());
        pGFF->WriteFieldCExoLocString(&cTaskStruct, pTask->m_lsQuestSummaryPre, "QuestSummaryPre", CExoLocString());
        int bComplete = pTask->m_bComplete;
        if (bComplete)
        {
            pGFF->WriteFieldINT(&cTaskStruct, bComplete, "Complete");
        }
        int nNextTaskGroup = pTask->m_nNextTaskGroup;
        if (nNextTaskGroup != 0)
        {
            pGFF->WriteFieldINT(&cTaskStruct, nNextTaskGroup, "NextTaskGroup");
        }
        int nIdentifier = pTask->m_nIdentifier;
        if (nIdentifier != 0)
        {
            pGFF->WriteFieldINT(&cTaskStruct, nIdentifier, "Identifier");
        }
        int bNotifyActive = pTask->m_bNotifyActive;
        if (bNotifyActive)
        {
            pGFF->WriteFieldINT(&cTaskStruct, bNotifyActive, "NotifyActive");
        }
        int bNotifyComplete = pTask->m_bNotifyComplete;
        if (bNotifyComplete)
        {
            pGFF->WriteFieldINT(&cTaskStruct, bNotifyComplete, "NotifyComplete");
        }
    }

    pGFF->AddList(&lTaskGroupList, pStruct, "TaskGroupList");
    int nTaskGroups = pQuest->m_lstTaskGroups.num;
    for (nIndex = 0; nIndex < nTaskGroups; nIndex++)
    {
        pGFF->AddListElement(&cTaskGroupStruct, &lTaskGroupList, 0);
        pGFF->AddList(&lTaskIndexList, &cTaskGroupStruct, "TaskIndexList");
        int nCount = pQuest->GetTaskGroup(nIndex)->m_lstTasks.num;
        for (int nTask = 0; nTask < nCount; nTask++)
        {
            pGFF->AddListElement(&cTaskStruct, &lTaskIndexList, 0);
            int nTaskIndex = pQuest->GetTaskFromTaskGroup(nIndex, nTask)->m_nIndex;
            if (nTaskIndex != 0)
            {
                pGFF->WriteFieldINT(&cTaskStruct, nTaskIndex, "Task");
            }
        }
        BOOL bActive = pQuest->GetTaskGroup(nIndex)->m_bActive;
        if (bActive)
        {
            pGFF->WriteFieldINT(&cTaskGroupStruct, bActive, "Active");
        }
        BOOL bANDGroup = pQuest->GetTaskGroup(nIndex)->m_bANDGroup;
        if (bANDGroup)
        {
            pGFF->WriteFieldINT(&cTaskGroupStruct, bANDGroup, "ANDGroup");
        }
        pGFF->WriteFieldCResRef(&cTaskGroupStruct, pQuest->GetTaskGroup(nIndex)->m_cOnComplete, "OnComplete", "");
        int nIdentifier = pQuest->GetTaskGroup(nIndex)->m_nIdentifier;
        if (nIdentifier != 0)
        {
            pGFF->WriteFieldINT(&cTaskGroupStruct, nIdentifier, "Identifier");
        }
    }

    return TRUE;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0045B0B0
CQuest* CJournal::AddQuest(CResStruct* pStruct, CResGFF* pGFF)
{
    CExoLocString lsText;
    CQuest* pQuest = NULL;
    int bSuccess;
    CResStruct cTaskStruct;
    CResStruct cTaskGroupStruct;
    CResList lTaskGroupList;
    CResList lTaskList;
    CResList lTaskIndexList;
    CResRef cResRef;

    if (pStruct == NULL || pGFF == NULL)
    {
        return NULL;
    }

    pQuest = new CQuest();
    pQuest->m_nIndex = m_lstQuests.num;
    pQuest->m_bMainQuest = pGFF->ReadFieldINT(pStruct, "QuestType", bSuccess, 0);
    lsText = pGFF->ReadFieldCExoLocString(pStruct, "QuestName", bSuccess, CExoLocString());
    pQuest->m_lsName = lsText;
    lsText = pGFF->ReadFieldCExoLocString(pStruct, "QuestDescription", bSuccess, CExoLocString());
    pQuest->m_lsDescription = lsText;
    cResRef = pGFF->ReadFieldCResRef(pStruct, "QuestResRef", bSuccess, CResRef(""));
    pQuest->m_cResRef = cResRef;
    pQuest->m_bActive = pGFF->ReadFieldINT(pStruct, "QuestActive", bSuccess, 0);
    pQuest->m_bComplete = pGFF->ReadFieldINT(pStruct, "QuestComplete", bSuccess, 0);
    pQuest->m_bFailed = FALSE;
    pQuest->m_ftTimestamp.dwHighDateTime = pGFF->ReadFieldDWORD(pStruct, "TimeHi", bSuccess, 0);
    pQuest->m_ftTimestamp.dwLowDateTime = pGFF->ReadFieldDWORD(pStruct, "TimeLo", bSuccess, 0);

    if (!pQuest->m_bComplete)
    {
        int nIndex;

        pGFF->GetList(&lTaskList, pStruct, "TaskList");
        int nTasks = pGFF->GetListCount(&lTaskList);
        for (nIndex = 0; nIndex < nTasks; nIndex++)
        {
            pGFF->GetListElement(&cTaskStruct, &lTaskList, nIndex);

            lsText = pGFF->ReadFieldCExoLocString(&cTaskStruct, "TaskName", bSuccess, CExoLocString());
            CTask* pTask = pQuest->AddTask(lsText);
            if (pTask == NULL)
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CJournal::AddQuest(): Too Many TASKS! Increase 'CJOURNAL_MAX_TASKS'");
                return NULL;
            }

            lsText = pGFF->ReadFieldCExoLocString(&cTaskStruct, "TaskSummary", bSuccess, CExoLocString());
            pTask->m_lsSummary = lsText;

            lsText = pGFF->ReadFieldCExoLocString(&cTaskStruct, "QuestSummaryPost", bSuccess, CExoLocString());
            pTask->m_lsQuestSummaryPost = lsText;

            lsText = pGFF->ReadFieldCExoLocString(&cTaskStruct, "QuestSummaryPre", bSuccess, CExoLocString());
            pTask->m_lsQuestSummaryPre = lsText;

            pTask->SetComplete(pGFF->ReadFieldINT(&cTaskStruct, "Complete", bSuccess, 0));
            pTask->m_nNextTaskGroup = (char)pGFF->ReadFieldINT(&cTaskStruct, "NextTaskGroup", bSuccess, 0);
            pTask->m_nIdentifier = (short)pGFF->ReadFieldINT(&cTaskStruct, "Identifier", bSuccess, 0);
            pTask->m_bNotifyActive = pGFF->ReadFieldINT(&cTaskStruct, "NotifyActive", bSuccess, 0);
            pTask->m_bNotifyComplete = pGFF->ReadFieldINT(&cTaskStruct, "NotifyComplete", bSuccess, 0);
        }

        // Each task group lists the indices of its tasks.

        pGFF->GetList(&lTaskGroupList, pStruct, "TaskGroupList");

        int nTaskGroups = pGFF->GetListCount(&lTaskGroupList); for (nIndex = 0; nIndex < nTaskGroups; nIndex++)
        {
            pGFF->GetListElement(&cTaskGroupStruct, &lTaskGroupList, nIndex);

            pGFF->GetList(&lTaskIndexList, &cTaskGroupStruct, "TaskIndexList");
            int nCount = pGFF->GetListCount(&lTaskIndexList);

            CTaskGroup* pTaskGroup = pQuest->AddNewTaskGroup();
            EXOASSERT(pTaskGroup != NULL);
            for (int nTask = 0; nTask < nCount; nTask++)
            {
                pGFF->GetListElement(&cTaskStruct, &lTaskIndexList, nTask);
                int nTaskIndex = pGFF->ReadFieldINT(&cTaskStruct, "Task", bSuccess, 0);
                pQuest->AddTaskToTaskGroup(nIndex, nTaskIndex);
                pQuest->GetTask(nTaskIndex)->m_pTaskGroup = pTaskGroup;
            }
            pTaskGroup->m_pQuest = pQuest;
            pTaskGroup->SetActive(pGFF->ReadFieldINT(&cTaskGroupStruct, "Active", bSuccess, 0));
            pTaskGroup->m_bANDGroup = pGFF->ReadFieldINT(&cTaskGroupStruct, "ANDGroup", bSuccess, 0);
            pTaskGroup->SetOnComplete(pGFF->ReadFieldCResRef(&cTaskGroupStruct, "OnComplete", bSuccess, CResRef("")));
            pTaskGroup->m_nIdentifier = (short)pGFF->ReadFieldINT(&cTaskGroupStruct, "Identifier", bSuccess, 0);
        }
    }

    pQuest->m_bUpdated = pGFF->ReadFieldINT(pStruct, "QuestUpdated", bSuccess, 0);
    m_lstQuests.Insert(pQuest, m_lstQuests.num);
    return pQuest;
}

// PC 0x0045BB20
CQuest* CJournal::AddQuest(CResRef& cResRef)
{
    CResStruct cStruct;
    CResGFF* pGFF = new CResGFF(RESTYPE_QST, "QST ", cResRef);
    if (!pGFF->m_bLoaded)
    {
        delete pGFF;
        return NULL;
    }

    pGFF->GetTopLevelStruct(&cStruct);
    CQuest* pQuest = AddQuest(&cStruct, pGFF);
    if (pQuest != NULL)
    {
        pQuest->m_cResRef = cResRef;
        if (pQuest->m_ftTimestamp.dwHighDateTime == 0 && pQuest->m_ftTimestamp.dwLowDateTime == 0)
        {
            GetSystemTimeAsFileTime(&pQuest->m_ftTimestamp);
        }
    }
    delete pGFF;
    return pQuest;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0045BC10
CQuest* CJournal::GetQuest(int nQuest, BOOL bSorted)
{
    if (nQuest < 0 || nQuest >= m_lstQuests.num)
    {
        char sBuffer[80];
        _snprintf(sBuffer, 80, "CJournal::GetQuest(): \"%d\" Invalid Quest Index!\n", nQuest);
        sBuffer[79] = 0;
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sBuffer);
        return NULL;
    }

    if (!bSorted)
    {
        return m_lstQuests[nQuest];
    }

    if (m_lstSortedQuests.num != m_lstQuests.num)
    {
        Sort(CJOURNAL_SORT_NONE);
    }
    return m_lstSortedQuests[nQuest];
}

// PC 0x00459F80
CQuest* CJournal::GetQuestByResRef(CResRef& cResRef)
{
    for (int nIndex = 0; nIndex < m_lstQuests.num; nIndex++)
    {
        if (m_lstQuests[nIndex]->m_cResRef == cResRef)
        {
            return m_lstQuests[nIndex];
        }
    }
    return NULL;
}

// PC 0x0045A010
BOOL CJournal::RemoveQuest(CResRef& cResRef)
{
    CQuest* pQuest = GetQuestByResRef(cResRef);
    if (pQuest == NULL)
    {
        return FALSE;
    }
    pQuest->m_bActive = FALSE;
    return TRUE;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0045A030
CQuest* CJournal::GetQuestByName(CExoLocString& lsName)
{
    CExoString sName = lsName.GetString(0);
    for (int nIndex = 0; nIndex < m_lstQuests.num; nIndex++)
    {
        if (m_lstQuests[nIndex]->m_lsName.GetString(0) == sName)
        {
            return m_lstQuests[nIndex];
        }
    }

    char sBuffer[80];
    _snprintf(sBuffer, 80, "GetQuestByName(): Quest \"%s\" Not Found!\n", lsName.GetString(0).CStr());
    sBuffer[79] = 0;
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sBuffer);
    return NULL;
}

// PC 0x00459B80
int CJournal::QuestCompTimestamp(const void* pElem1, const void* pElem2)
{
    int nResult = 0;
    CQuest* pQuest1 = *(CQuest**)pElem1;
    CQuest* pQuest2 = *(CQuest**)pElem2;

    if (pQuest1->m_ftTimestamp.dwHighDateTime > pQuest2->m_ftTimestamp.dwHighDateTime ||
        (pQuest1->m_ftTimestamp.dwHighDateTime == pQuest2->m_ftTimestamp.dwHighDateTime &&
         pQuest1->m_ftTimestamp.dwLowDateTime > pQuest2->m_ftTimestamp.dwLowDateTime))
    {
        nResult = -1;
    }
    else if (pQuest1->m_ftTimestamp.dwHighDateTime != pQuest2->m_ftTimestamp.dwHighDateTime)
    {
        nResult = 1;
    }
    return nResult;
}

// PC 0x0045A1D0
int CJournal::QuestCompImportance(const void* pElem1, const void* pElem2)
{
    CQuest* pQuest1 = *(CQuest**)pElem1;
    CQuest* pQuest2 = *(CQuest**)pElem2;

    if (pQuest1->m_bMainQuest == pQuest2->m_bMainQuest)
    {
        return QuestCompTimestamp(pElem1, pElem2);
    }
    return pQuest1->m_bMainQuest ? 1 : -1;
}

// PC 0x0045ABE0
void CJournal::Sort(int nSortType)
{
    m_lstSortedQuests.RemoveAll();
    for (int nIndex = 0; nIndex < m_lstQuests.GetSize(); nIndex++)
    {
        m_lstSortedQuests.Add(m_lstQuests[nIndex]);
    }

    if (nSortType == CJOURNAL_SORT_IMPORTANCE)
    {
        qsort(&m_lstSortedQuests[0], m_lstQuests.GetSize(), sizeof(CQuest*), QuestCompImportance);
    }
    else if (nSortType == CJOURNAL_SORT_TIMESTAMP)
    {
        qsort(&m_lstSortedQuests[0], m_lstQuests.GetSize(), sizeof(CQuest*), QuestCompTimestamp);
    }
}
