#ifndef __NWSPARTY_H__
#define __NWSPARTY_H__

#include "exobase.h"

class CSWSCreature;
class CFactionManager;

class CSWSFaction
{
public:
    CSWSFaction();
    CSWSFaction(unsigned long oidCreature);
    ~CSWSFaction();

    void Initialise();
    CFactionManager* GetFactionManager();
    unsigned long GetMemberList(unsigned long** ppMembers);
    int GetMemberCount() { return m_lstMembers.num; }
    BOOL GetCreatureInParty(unsigned long oidCreature);
    BOOL InviteMember(unsigned long oidCreature, unsigned long oidInvitedBy);
    void SendChatMessage(unsigned long nVolume, const CExoString& sMessage);
    int SendFactionUpdateList();
    void SendFactionUpdateAdd(unsigned long oidCreature);
    void SendFactionUpdateRemove(unsigned long oidCreature);
    unsigned long GetWeakestMember(unsigned long oidArea, BOOL bLineOfSight);
    unsigned long GetStrongestMember(unsigned long oidArea, BOOL bLineOfSight);
    unsigned long GetMostDamagedMember(unsigned long oidArea, BOOL bLineOfSight);
    unsigned long GetLeastDamagedMember(unsigned long oidArea,
                                        BOOL bLineOfSight);
    int GetGold();
    int GetAverageReputation(unsigned long oidCreature);
    int GetAverageGoodEvilAlignment();
    int GetAverageLevel();
    int GetAverageXP();
    int GetMostFrequentClass();
    unsigned long GetWorstAC(unsigned long oidArea, BOOL bLineOfSight);
    unsigned long GetBestAC(unsigned long oidArea, BOOL bLineOfSight);
    unsigned long GetLeader();
    BOOL GetSingletonParty();
    unsigned long GetFactionMember(int nMember, int nFaction);
    void RemoveMember(unsigned long oidCreature);
    BOOL TransferLeadership(unsigned long oidCreature, unsigned long oidLeader);
    void AddMember(unsigned long oidCreature, BOOL bSilent);
    void AttemptJoin(unsigned long oidCreature);
    BOOL GetIsInvited(unsigned long oidCreature);
    BOOL AttemptRemove(unsigned long oidCreature, unsigned long oidLeader);

    CExoArrayList<unsigned long> m_lstMembers;
    int m_nFactionId;
    int m_nParentFactionId;
    int m_nLastFactionMember;
    CExoString m_sName;
    BOOL m_bGlobal;
};

#endif
