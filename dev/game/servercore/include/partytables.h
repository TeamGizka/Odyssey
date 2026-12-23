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

    static const int MAX_NPCS = 9;

    enum { GALAXY_MAP_NUM_POINTS = 16, GALAXY_MAP_SELECTABLE_SHIFT = 16 };

    static const int PARTY_XP_ROW = 9;

    CSWPartyTable();
    ~CSWPartyTable();

    void ClearTable();
    CItemRepository* GetPartyItems();
    CSWSJournal* GetPartyJournal();
    void ClearInventory();
    BOOL GetIsNPCAvailable(int nNPC);
    unsigned char GetNumNPCAvailable();
    int SetNPCObject(int nNPC, OBJECT_ID oidNPC);
    BOOL GetIsMember(int nNPC);
    BOOL GetIsMember(OBJECT_ID oidObject);
    BOOL GetIsAvailable(OBJECT_ID oidObject);
    unsigned char GetNPCSelectability(int nNPC);
    int SetNPCSelectability(int nNPC, unsigned char nSelectability);
    int GetNPCID(OBJECT_ID oidObject);
    int AddGameInProgress();
    void RemoveGameInProgress();
    int ClearMembers();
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
    int GetTotalPotentialLevels();
    int GetTotalEffectiveCRForPotentialLevels();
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

    int m_nNumMembers;
    int m_anMembers[2];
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
    int m_nGameInProgress;
    int m_nXPPool;
    unsigned long m_nGold;
    int m_nReturnFlag;
    unsigned long m_nReturnStrref;
    unsigned long m_nReturnTitleStrref;
    BOOL m_bSkipPartyPositioning;
    BOOL m_bInventoryDirty;
    unsigned long m_nPlayedSeconds;
    CItemRepository* m_pPartyItems;
    CSWSJournal* m_pPartyJournal;

    enum { PAZAAK_CARD_COUNT = 18 };
    int m_anPazaakCards[PAZAAK_CARD_COUNT];

    enum { PAZAAK_SIDE_DECK_SIZE = 10 };
    int m_anPazaakSideDeck[PAZAAK_SIDE_DECK_SIZE];
    BOOL m_bSoloMode;
#ifndef _XBOX
    BOOL m_bCheatUsed;
#endif
};

#endif
