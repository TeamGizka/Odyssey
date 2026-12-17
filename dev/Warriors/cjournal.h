#ifndef _CJOURNAL_H_
#define _CJOURNAL_H_

#include "exobase.h"
#include "exoresman.h"

///////////////////////////////////////////////////////////////////////////////
//  CQuest, CJournal
//
//  The quests of the player and their journal entries.
///////////////////////////////////////////////////////////////////////////////

class CQuest
{
public:
    void FailQuest();
};

class CJournal
{
public:
    CQuest* GetQuestByResRef(CResRef& cResRef);
};

#endif
