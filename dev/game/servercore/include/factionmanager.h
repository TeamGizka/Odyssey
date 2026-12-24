#ifndef __FACTIONMANAGER_H__
#define __FACTIONMANAGER_H__

class CResGFF;
class CResList;
#include "exobase.h"
#include "resgff.h"

class CSWSFaction;

#define INVALID_STANDARD_FACTION -1
#define STANDARD_FACTION_HOSTILE_1 1
#define STANDARD_FACTION_FRIENDLY_1 2
#define STANDARD_FACTION_HOSTILE_2 3
#define STANDARD_FACTION_FRIENDLY_2 4
#define STANDARD_FACTION_NEUTRAL 5
#define STANDARD_FACTION_INSANE 6
#define STANDARD_FACTION_PARTYPUPPET 23

class CFactionManager
{
public:
    CFactionManager();
    ~CFactionManager();

    BOOL GetIsNPCFaction(int nFaction);
    void ResolveFactionName(const CExoString& sName, CSWSFaction* pFaction);
    void DeleteFaction(int nFaction);
    int GetFactionIdByName(const CExoString& sName);
    CSWSFaction* GetFaction(int nFaction);
    void SetNPCFactionReputation(int nFaction1, int nFaction2, int nReputation);
    int GetNPCFactionReputation(int nFaction1, int nFaction2);
    BOOL LoadFactions(BOOL bAppend);
    BOOL LoadFactionsFromSaveGame(CResGFF* pRes, CResList* pList);
    BOOL SaveFactions(CResGFF* pRes, CResList* pList);
    BOOL SaveReputations(CResGFF* pRes, CResList* pList);
    BOOL LoadReputations();
    BOOL LoadReputationsFromSaveGame(CResGFF* pRes, CResList* pList);
    void CreateDefaultFactions();

    CSWSFaction* m_pNeutral;
    CSWSFaction* m_pInsane;
    CSWSFaction* m_pFriendly2;
    CSWSFaction* m_pFriendly1;
    CSWSFaction* m_pHostile1;
    CSWSFaction* m_pHostile2;
    CSWSFaction* m_pPlayer;
    int m_nNPCFactionCount;
    CExoArrayList<int>* m_pNPCReputations;
    CExoArrayList<CSWSFaction*>* m_pFactionList;
};

#endif
