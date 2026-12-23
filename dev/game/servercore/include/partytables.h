#ifndef __PARTYTABLES_H__
#define __PARTYTABLES_H__

#include "exobase.h"
#include "math3d.h"

class CItemRepository;
class CSWSJournal;
class CSWSCreature;
class CResGFF;
class CResStruct;

class CSWPartyTable
{
public:

    static const int MAX_NPCS = 12;

    static const int MAX_PUPPETS = 3;

    enum { GALAXY_MAP_NUM_POINTS = 16, GALAXY_MAP_SELECTABLE_SHIFT = 16 };

    static const int PARTY_XP_ROW = 13;

    CSWPartyTable();
    ~CSWPartyTable();

    void ClearTable();
    CItemRepository* GetPartyItems();
    CSWSJournal* GetPartyJournal();
    void ClearInventory();
    BOOL GetIsNPCAvailable(int nNPC);
    CExoString GetPupFilename(int nPUP);
    BOOL GetIsPUPAvailable(int nPUP);
    void SetDisableMap(BOOL bDisable) { m_bDisableMap = bDisable; }
    void SetDisableRegen(BOOL bDisable) { m_bDisableRegen = bDisable; }
    int GetInfluence(int nNPC);
    int SetInfluence(int nNPC, int nInfluence);
    int SetPUPObject(int nPUP, OBJECT_ID oidPUP);
    BOOL GetIsPuppet(int nPUP);
    BOOL KillPUPObject(int nPUP, BOOL bFade);
    int GetPUPID(OBJECT_ID oidObject);
    void ClearPuppets();
    int ClearPuppet(int nPUP);
#ifdef _XBOX
    CExoString GetPCName() { return m_sPCName; }
#else
    CExoString GetPCName();
#endif
    CExoString GetPCFirstName();
    CExoString GetPCLastName();
    OBJECT_ID GetNextPC();
    void SaveMemberByObject(int nNPC, OBJECT_ID oidMember);
    void SavePuppet(int nPUP, BOOL bClearActions);
    void SavePuppetByObject(int nPUP, OBJECT_ID oidPuppet);
    BOOL AddPuppet(int nPUP, OBJECT_ID oidPuppet);
    BOOL AddPUP(int nPUP, CSWSCreature* pCreature);
    BOOL AddPUP(int nPUP, const CExoString& sTemplate);
    OBJECT_ID GetPUPObject(int nPUP, BOOL bLoad, BOOL bResurrect);
    int SpawnPUP(int nPUP, BOOL bUsePosition, const Vector& vPosition,
                 const Vector& vOrientation, BOOL bResurrect);
    CSWSCreature* GetPUPOwner(int nPUP);
    BOOL RemovePuppet(int nPUP);
    BOOL AssignPUP(int nPUP, int nNPC);
    unsigned char GetNumNPCAvailable();
    int SetNPCObject(int nNPC, OBJECT_ID oidNPC);
    BOOL GetIsMember(int nNPC);
    BOOL GetIsMember(OBJECT_ID oidObject);
    BOOL GetIsAvailable(OBJECT_ID oidObject);
    unsigned char GetNPCSelectability(int nNPC);
    int SetNPCSelectability(int nNPC, unsigned char nSelectability);
    int GetNPCID(OBJECT_ID oidObject);
#ifdef _XBOX
    void AddGameInProgress();
#else
    int AddGameInProgress();
#endif
    void RemoveGameInProgress();
#ifdef _XBOX
    void ClearMembers();
#else
    int ClearMembers();
#endif
    int ClearMember(int nNPC);
    BOOL GetIsLeader(OBJECT_ID oidObject);
    void SetLeader(OBJECT_ID oidObject);
    void SetPartyFollowState(int nFollowState);
    int SetReturnStrref(int nReturnFlag, unsigned long nStrref,
                        unsigned long nTitleStrref);
    int SetPlanetSelectable(unsigned long nPlanet, BOOL bSelectable);
    BOOL GetPlanetSelectable(unsigned long nPlanet);
    int SetPlanetAvailable(unsigned long nPlanet, BOOL bAvailable);
    BOOL GetPlanetAvailable(unsigned long nPlanet);
    int SetSelectedPlanet(int nPlanet);
    int GetSelectedPlanet() { return m_nSelectedPlanet; }
    void AutoLevelUpNPCs();
    BOOL KillNPCObject(int nNPC, BOOL bFade);
    BOOL RemoveMember(int nNPC);
    BOOL AddMember(int nNPC, OBJECT_ID oidMember);
    void TransferInventory(CSWSCreature* pCreature);
    BOOL AddNPC(int nNPC, CSWSCreature* pCreature);
    BOOL AddNPC(int nNPC, const CExoString& sTemplate);
    OBJECT_ID GetNPCObject(int nNPC, BOOL bLoad, BOOL bResurrect);
    void DistributeExperience(int nExperience, BOOL bFeedback);
    int SpawnNPC(int nNPC, BOOL bUseSpawnPoint, const Vector& vPosition,
                 const Vector& vOrientation, BOOL bResurrect);
    void CreateParty();
    void PositionParty();
    BOOL LoadTableInfo();
    void GivePlotXP(const CExoString& sPlotID, int nPercent);
    void GivePlotXP(unsigned long nPlotIndex, int nPercent);
    BOOL SwitchPlayerCharacter(int nNPC);
    int GetTotalPlayedSeconds();
    void UnstealthParty(int nStealthModeValue);
    static int ResetCurrentSessionStartTime();
    BOOL RemoveNPC(int nNPC);
    void SetSoloMode(BOOL bSoloMode, BOOL bUnstealth);
    void UpdateMembers(BOOL bClearActions);
    void SaveMember(int nNPC, BOOL bClearActions);
    void UpdateInventory(BOOL bClearItems);
    void SaveTableInfo(const CExoString& sAlias);
    void Save(const CExoString& sAlias, BOOL bSaveMembers);
    CExoString GetFilename(int nNPC);
    void SaveJournal(CResGFF* pRes, CResStruct* pStruct);
    void LoadJournal(CResGFF* pRes, CResStruct* pStruct);
    int GetTotalPotentialLevels();
    int GetTotalEffectiveCRForPotentialLevels();

    int GetSwoopUpgrade(int nSlot)
    {
        return m_anSwoopUpgrade[nSlot];
    }
    void SetSwoopUpgrade(int nSlot, int nUpgrade)
    {
        m_anSwoopUpgrade[nSlot] = nUpgrade;
    }

    int m_nNumMembers;
    int m_nNumPuppets;
    int m_anMembers[2];
    int m_anPuppets[MAX_PUPPETS];
    OBJECT_ID m_aoidNPC[MAX_NPCS];
    BOOL m_abNPCAvailable[MAX_NPCS];
    unsigned char m_anNPCSelectability[MAX_NPCS];
    BOOL m_abPlanetAvailable[GALAXY_MAP_NUM_POINTS];
    BOOL m_abPlanetSelectable[GALAXY_MAP_NUM_POINTS];
    int m_nSelectedPlanet;
    int m_nAIState;
    int m_nFollowState;
    int m_nLeader;
    int m_nControlledNPC;
    int m_anNPCInfluence[MAX_NPCS];
    OBJECT_ID m_aoidPuppet[MAX_PUPPETS];
    BOOL m_abPuppetAvailable[MAX_PUPPETS];
    unsigned char m_anPuppetSelectability[MAX_PUPPETS];
    int m_nGameInProgress;
    int m_nXPPool;
    unsigned long m_nGold;
    int m_nItemComponent;
    int m_nItemChemical;
    int m_anSwoopUpgrade[6];
    int m_nReturnFlag;
    unsigned long m_nReturnStrref;
    unsigned long m_nReturnTitleStrref;
    BOOL m_bSkipPartyPositioning;
    BOOL m_bInventoryDirty;
    unsigned long m_nPlayedSeconds;
    CItemRepository* m_pPartyItems;
    CSWSJournal* m_pPartyJournal;

    enum { PAZAAK_CARD_COUNT = 23 };
    int m_anPazaakCards[PAZAAK_CARD_COUNT];

    enum { PAZAAK_SIDE_DECK_SIZE = 10 };
    int m_anPazaakSideDeck[PAZAAK_SIDE_DECK_SIZE];
    BOOL m_bSoloMode;
#ifndef _XBOX
    BOOL m_bCheatUsed;
#endif
    CExoString m_sPCName;
    int m_nSaveNumber;
    int m_nForfeitViolation;
    int m_nForfeitConditions;
    int m_nNextPCIndex;
    BOOL m_bDisableMap;
    BOOL m_bDisableRegen;
};

#endif
