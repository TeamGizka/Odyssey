#ifndef __NWSPARTY_H__
#define __NWSPARTY_H__

#include "exobase.h"

class CSWSCreature;
class CFactionManager;

class CSWSFaction
{
public:
    CSWSFaction();
    CSWSFaction(OBJECT_ID oidCreature);
    ~CSWSFaction();

    void Initialise();
    CFactionManager* GetFactionManager();
    unsigned long GetMemberList(OBJECT_ID** ppMembers);
    int GetMemberCount() { return m_lstMembers.num; }
    BOOL GetCreatureInParty(OBJECT_ID oidCreature);
    BOOL InviteMember(OBJECT_ID oidCreature, OBJECT_ID oidInvitedBy);
    void SendChatMessage(OBJECT_ID oidSpeaker, const CExoString& sMessage);
    int SendFactionUpdateList();
    void SendFactionUpdateAdd(OBJECT_ID oidCreature);
    void SendFactionUpdateRemove(OBJECT_ID oidCreature);
    OBJECT_ID GetWeakestMember(OBJECT_ID oidArea, BOOL bLineOfSight = TRUE);
    OBJECT_ID GetStrongestMember(OBJECT_ID oidArea, BOOL bLineOfSight = TRUE);
    OBJECT_ID GetMostDamagedMember(OBJECT_ID oidArea, BOOL bLineOfSight = TRUE);
    OBJECT_ID GetLeastDamagedMember(OBJECT_ID oidArea,
                                    BOOL bLineOfSight = TRUE);
    int GetGold();
    int GetAverageReputation(OBJECT_ID oidCreature);
    int GetAverageGoodEvilAlignment();
    int GetAverageLevel();
    int GetAverageXP();
    int GetMostFrequentClass();
    OBJECT_ID GetWorstAC(OBJECT_ID oidArea, BOOL bLineOfSight = TRUE);
    OBJECT_ID GetBestAC(OBJECT_ID oidArea, BOOL bLineOfSight = TRUE);
    OBJECT_ID GetLeader();
    BOOL GetSingletonParty();
    OBJECT_ID GetFactionMember(int nMember, BOOL bPCOnly);
    void RemoveMember(OBJECT_ID oidCreature);
    BOOL TransferLeadership(OBJECT_ID oidCreature, OBJECT_ID oidLeader);
    void AddMember(OBJECT_ID oidCreature, BOOL bSilent = FALSE);
    void AttemptJoin(OBJECT_ID oidCreature);
    BOOL GetIsInvited(OBJECT_ID oidCreature);
    BOOL AttemptRemove(OBJECT_ID oidCreature, OBJECT_ID oidLeader);

    CExoArrayList<OBJECT_ID> m_lstMembers;
    int m_nFactionId;
    int m_nParentFactionId;
    int m_nLastFactionMember;
    CExoString m_sName;
    BOOL m_bGlobal;
};

#endif
