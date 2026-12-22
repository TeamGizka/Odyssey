#ifndef __NWSPLAYER_H__
#define __NWSPLAYER_H__

class CResRef;
class CSWSCreature;
class CSWSObject;
class CSWSPlayerLastUpdateObject;
class CSWSPlayerLUOInventory;
class CSWCreatureStatsUpdate;
class CSWSPlayerCharSheetGUI;
class CLastUpdateObject;
class CLastUpdatePartyObject;
#include "exobase.h"
#include "exoresman.h"
#include "gameobjectarray.h"
#include "nwsobject.h"
#include "nwsclient.h"
#include "nwupdatestats.h"
#include "nwsplayerluo.h"

class CSWSPlayerInventoryGUI
{
public:
    CSWSPlayerInventoryGUI();
    ~CSWSPlayerInventoryGUI()
    {
        delete m_pLastUpdateObject;
    }
    void SetOpen(BOOL bOpen);

    CSWSPlayerLUOInventory* m_pLastUpdateObject;
    BOOL m_bOpen;
};

class CSWSPlayerJournalQuestUpdates
{
public:
    enum
    {
        QUEST_NAME = 0x0001,
        QUEST_TEXT = 0x0002,
        QUEST_DATE = 0x0004,
        QUEST_TIME = 0x0008,
        QUEST_STATE = 0x0010,
        QUEST_PRIORITY = 0x0020,
        QUEST_PICTURE = 0x0040,
        QUEST_COMPLETED = 0x0080,
        QUEST_QUIET = 0x0100,
        QUEST_PLOTINDEX = 0x0200,
        QUEST_PLANETID = 0x0400,
        QUEST_XP = 0x0800,
        QUEST_REMOVED = 0x4000,
        QUEST_NEW = 0x8000,
        QUEST_CLEAR_REMOVED = 0x4000
    };

    unsigned short m_nQuest;
    CExoString m_sTag;
};

class CSWSPlayerJournalGUI
{
public:
    CSWSPlayerJournalGUI()
    {
        m_bUpdateRequired = TRUE;
        m_bFullUpdate = FALSE;
    }

    BOOL m_bFullUpdate;

    int GetFullUpdate() { return m_bFullUpdate; }
    CExoArrayList<CSWSPlayerJournalQuestUpdates> m_lstQuestUpdates;
    BOOL m_bUpdateRequired;
};

class CSWSPlayerContainerGUI
{
public:
    CSWSPlayerContainerGUI()
    {
        m_bOpen = FALSE;
        m_oidContainer = CGameObjectArray::INVALIDOBJID;
    }

    unsigned long m_oidContainer;
    BOOL m_bOpen;
    void SetOpen(CSWSPlayer* pPlayer, unsigned long oidContainer, BOOL bOpen);
};

#define CHARACTER_TYPE_LOCAL 1
#define CHARACTER_TYPE_SERVER 3
#define CHARACTER_TYPE_SERVER_PLAYER 4

class CSWSPlayer : public CSWSClient
{
public:

    enum AreaTransition
    {
        AREA_TRANSITION_DEFAULT = -1,
        AREA_TRANSITION_RANDOM = 0,
        AREA_TRANSITION_USER_DEFINED = 1
    };

    enum AreaLoadState
    {
        AREA_LOAD_PENDING = 1,
        AREA_LOAD_COMPLETE = 2
    };

    enum { GAME_OBJECT_UPDATE_INTERVAL = 200000 };

    enum { CHARACTER_MESSAGE_INITIAL_SIZE = 4096 };

    BOOL PackCreatureIntoMessage();
    virtual ~CSWSPlayer();
    virtual CSWSPlayer* AsSWSPlayer()  // PC 0x00641DB0
    {
        return this;
    }

    CSWSPlayer(unsigned long nPlayerId);
    BOOL GetIsAllowedToSave();
    void SetAreaTransitionBMP(int nState, const CExoString& sBMP);
    int GetAreaTransitionBMP() { return m_nAreaTransitionState; }
    BOOL GetCharacterInfoFromIFO(unsigned char& nClassCount, int* pnClasses,
                                 unsigned char* pnClassLevels,
                                 unsigned long& nExperience);
    CSWSPlayerLastUpdateObject* CreateNewPlayerLastUpdateObject();
    CSWSObject* GetGameObject();
    unsigned long GetPCObject();
    CSWSPlayerInventoryGUI* GetInventoryGUIInfo() { return m_pInventoryGUI; }
    CSWSPlayerContainerGUI* GetContainerGUIInfo() { return m_pContainerGUI; }
    BOOL SaveServerCharacter();
    unsigned long LoadCreatureData(CResRef cResRef, CSWSCreature* pCreature);
    unsigned long LoadLocalCharacter();
    int LoadCharacterFromIFO(unsigned long nPlayerIndex, BOOL bLoadModuleCharacter,
                             BOOL bPostProcess);
    int LoadServerCharacter(CResRef cResRef);
    void ClearPlayerOnDestroyGame();
    CExoString GetPlayerName();
    BOOL PermittedToDisplayCharacterSheet(unsigned long oidCreature);
    CLastUpdateObject* GetLastUpdateObject(unsigned long oidObject);
    void ClearPlayerLastUpdateObject();
    void SetGameObject(CSWSObject* pObject);

    CExoLinkedList<CLastUpdateObject>* m_pActiveObjectsLastUpdate;
    CExoLinkedList<CLastUpdatePartyObject>* m_pPartyObjectsLastUpdate;
    int m_nAreaTransitionState;
    CExoString m_sAreaTransitionBMP;

    BOOL m_bFloatyEffects;
    char m_nAreaLoadState;
    char m_aAreaLoadStateAlignment[3];
    unsigned long m_oidNWSObject;

#ifdef _XBOX

    int m_nXboxAlign2C;
#endif
    unsigned long m_anLastGameObjectUpdateTime[2];
    unsigned long m_oidLastControlledObject;
    unsigned long m_oidPCObject;
    BOOL m_bIsAllowedToSave;
    BOOL m_bModuleCharacterLoaded;
    int m_nModulePlayerIndex;
    BOOL m_bPlayModuleListingCharacters;
    CSWSPlayerJournalGUI* m_pJournalGUI;
    CSWSPlayerCharSheetGUI* m_pCharSheetGUI;
    CSWSPlayerInventoryGUI* m_pInventoryGUI;
    CSWSPlayerContainerGUI* m_pContainerGUI;
    CSWSPlayerLastUpdateObject* m_pPlayerLUO;
    BOOL m_bAlwaysRun;
    unsigned char m_nCharacterType;
    CResRef m_cServerCharacter;
    char m_nServerCharacterState[7];
    BOOL m_bModuleInfoSucceeded;
    int m_nPlayerIndex;

public:

    int GetFloatyEffects()
    {
        return m_bFloatyEffects;
    }
    void SetFloatyEffects(int nFloatyEffects)
    {
        m_bFloatyEffects = nFloatyEffects;
    }
    void SetCharacterType(char nCharacterType)
    {
        m_nCharacterType = nCharacterType;
    }
    unsigned char GetCharacterType()
    {
        return m_nCharacterType;
    }
    void SetPCObject(unsigned long nPCObject)
    {
        m_oidPCObject = nPCObject;
    }
};

class CSWSPlayerCharSheetGUI
{
public:

    enum UpdateType
    {
        UPDATE_NONE = -1, UPDATE_STATS = 0, UPDATE_SKILLS = 1, UPDATE_FEATS = 2
    };
    enum UpdateMask
    {
        UPDATE_ABILITIES = 0x01, UPDATE_FORTITUDE = 0x02,
        UPDATE_WILL = 0x04, UPDATE_REFLEX = 0x08,
        UPDATE_EXPERIENCE = 0x10, UPDATE_ATTACK_BONUS = 0x20,
        UPDATE_COMBAT_INFORMATION = 0x40, UPDATE_SKILL_RANKS = 0x80,
        UPDATE_FEAT_LISTS = 0x200, UPDATE_ARMOR_CLASS = 0x400
    };
    unsigned long m_oidCreatureDisplayed;
    char m_nActivePanel;
    char m_aUpdateTypeAlignment[3];
    CSWCreatureStatsUpdate* m_pLastStatsUpdate;
    int m_nUpdateRequired;
    CSWSPlayerCharSheetGUI()  // PC 0x00560B30  Xbox 0x001BF6A0
    {
        m_oidCreatureDisplayed = OBJECT_INVALID;
        m_pLastStatsUpdate = new CSWCreatureStatsUpdate;
        m_nActivePanel = -1;
        m_nUpdateRequired = 1;
    }
    ~CSWSPlayerCharSheetGUI()
    {
        delete m_pLastStatsUpdate;
    }
    void SetCreatureDisplayed(unsigned long oidCreature);
    unsigned long ComputeCharacterSheetUpdateRequired(CSWSPlayer*);
};

#endif
