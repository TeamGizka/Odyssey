#ifndef _CJOURNAL_H_
#define _CJOURNAL_H_

#include "exobase.h"
#include "exoresman.h"

class CResStruct;
class CResGFF;
class CPlayerCreature;
enum EJournalQuestType
{
    JOURNAL_QUEST_TYPE_SIDE = 0,
    JOURNAL_QUEST_TYPE_MAIN = 1
};
class CQuest;
class CTaskGroup;

///////////////////////////////////////////////////////////////////////////////
//  CQuest, CJournal
//
//  The quests of the player and their journal entries.
///////////////////////////////////////////////////////////////////////////////

#define CJOURNAL_NEXT_TASKGROUP_NONE        -1
#define CJOURNAL_NEXT_TASKGROUP_COMPLETE    -2

#define CJOURNAL_SORT_NONE                  -1
#define CJOURNAL_SORT_IMPORTANCE            0
#define CJOURNAL_SORT_TIMESTAMP             1

///////////////////////////////////////////////////////////////////////////////
//  CTask (92 bytes)
///////////////////////////////////////////////////////////////////////////////

class CTask
{
public:
    CTask();

    void SetComplete(BOOL bComplete);

    CExoLocString m_lsName;                 // +0
    CExoLocString m_lsSummary;              // +20
    CExoLocString m_lsQuestSummaryPre;      // +40
    CExoLocString m_lsQuestSummaryPost;     // +60
    CTaskGroup* m_pTaskGroup;               // +80
    short m_nIdentifier;                    // +84
    char m_nIndex;                          // +86
    char m_nQuestIndex;                     // +87
    char m_nNextTaskGroup;                  // +88
    unsigned char m_bComplete : 1;          // +89
    unsigned char m_bNotifyActive : 1;      // +89
    unsigned char m_bNotifyComplete : 1;    // +89
};

///////////////////////////////////////////////////////////////////////////////
//  CTaskGroup (36 bytes)
///////////////////////////////////////////////////////////////////////////////

class CTaskGroup
{
public:
    CTaskGroup()
    {
        m_bComplete = FALSE;
        m_pQuest = NULL;
    }

    void SetComplete(BOOL bComplete);
    CTask* GetTask(int nTask);
    CTask* GetTaskByIdentifier(int nTaskIdentifier);
    void SetActive(BOOL bActive);
    BOOL IsComplete();
    BOOL AddTask(int);
    BOOL AddTaskList(int*, int);
    void SetOnComplete(CResRef cScript) { m_cOnComplete = cScript; }

    CResRef m_cOnComplete;                  // +0
    CQuest* m_pQuest;                       // +16
    short m_nIdentifier;                    // +20
    unsigned char m_bComplete : 1;          // +22
    unsigned char m_bActive : 1;            // +22
    unsigned char m_bANDGroup : 1;          // +22
    CExoArrayList<char> m_lstTasks;         // +24
};

///////////////////////////////////////////////////////////////////////////////
//  CQuest (96 bytes)
///////////////////////////////////////////////////////////////////////////////

class CQuest
{
public:
    CQuest();
    ~CQuest();

    void SetDescription(const CExoLocString& lsDescription)
    {
        m_lsDescription = lsDescription;
    }
    void SetComplete()
    {
        m_bComplete = TRUE;
        m_bFailed = FALSE;
    }

    CTaskGroup* GetTaskGroupByIdentifier(int nTaskGroup);
    CTaskGroup* GetTaskGroup(int nTaskGroup);
    CTask* GetTask(int nTask);
    CTask* GetTaskByIdentifier(int nTaskIdentifier);
    CTask* GetTaskFromTaskGroupByIdentifier(int nTaskGroup, int nTaskIdentifier);
    CTask* GetTaskFromTaskGroup(int nTaskGroup, int nTask);
    void FailQuest();
    BOOL IsActive();
    CTaskGroup* AddNewTaskGroup();
    CTask* AddTask(CExoLocString& lsName);
    BOOL AddTaskGroup(int*, int);
    BOOL AddTaskToTaskGroup(int, CTask*);
    int GetNumTaskGroupsCompleted();
    int GetNumTasksCompleted();
    CTask* GetTaskByName(CExoLocString&);
    BOOL AddTaskToTaskGroup(int nTaskGroup, int nTask)
    {
        if (nTaskGroup >= m_lstTaskGroups.num)
        {
            AddNewTaskGroup();
        }
        m_lstTaskGroups[nTaskGroup]->m_lstTasks.Add((char)nTask);
        return TRUE;
    }

    CExoLocString m_lsName;                 // +0
    CExoLocString m_lsDescription;          // +20
    CResRef m_cResRef;                      // +40
    unsigned char m_bMainQuest : 1;         // +56
    unsigned char m_bActive : 1;            // +56
    unsigned char m_bComplete : 1;          // +56
    unsigned char m_bFailed : 1;            // +56
    unsigned char m_bUpdated : 1;           // +56
    int m_nIndex;                           // +60
    FILETIME m_ftTimestamp;                 // +64
    CExoArrayList<CTask*> m_lstTasks;       // +72
    CExoArrayList<CTaskGroup*> m_lstTaskGroups; // +84
};

///////////////////////////////////////////////////////////////////////////////
//  CJournal (28 bytes)
///////////////////////////////////////////////////////////////////////////////

class CJournal
{
public:
    CJournal(CPlayerCreature* pPlayerCreature);
    ~CJournal();

    CQuest* GetQuestByResRef(CResRef& cResRef);
    BOOL RemoveQuest(CResRef& cResRef);
    CQuest* GetQuestByName(CExoLocString& lsName);
    BOOL SaveQuest(CResStruct* pStruct, CResGFF* pGFF, int nQuest);
    void Sort(int nSortType);
    CQuest* AddQuest(CResStruct* pStruct, CResGFF* pGFF);
    CQuest* AddQuest(CResRef& cResRef);
    CQuest* GetQuest(int nQuest, BOOL bSorted);

    static int QuestCompTimestamp(const void* pElem1, const void* pElem2);
    static int QuestCompImportance(const void* pElem1, const void* pElem2);
    CTask* AddTask(int, CExoLocString&);
    int GetNumQuestsCompleted(EJournalQuestType nType);
    int GetNumTasksCompleted(EJournalQuestType nType, int nQuest);
    BOOL GetQuestComplete(CResRef&);
    CTask* GetTaskByName(CExoLocString&);
    void SetQuestComplete(CResRef&);

    CPlayerCreature* m_pPlayerCreature;     // +0
    CExoArrayList<CQuest*> m_lstSortedQuests; // +4
    CExoArrayList<CQuest*> m_lstQuests;     // +16
};

#endif
