#ifndef CCLIENTEXOAPP_H
#define CCLIENTEXOAPP_H

#include "../Shared/BaseClasses/ECString.h"
#include "../include/Message.h"
#include "../SmartData/Attribute.h"
#include "../SmartData/SmartObject.h"

typedef int BOOL;

class CGameObject;
class CCArea;
class CCItem;
class CCCreature;
class CCModule;
class CCObject;
class CCParty;
class CCPlaceable;
class CCProjectile;
class CCTrigger;
class CCWayPoint;
class CCAreaOfEffectObject;
class CCSoundObject;
class ItemPossessor;
class MapObject;
class MapLocation;
class CJournal;
class CAIMaster;
class CSAIMaster;
class CSAICommand;
class CSCommandHandler;
class CSSubActionHandler;
class CCVisualEffectsManager;
class CCPlayerList;
class GameObjectArray;
class INetLayer;

namespace GUI
{
class DragonAgeGUISystem;
}

namespace EC
{
class WorldTimer;
}


class CSAIMaster
{
public:
    BOOL ExecuteCommand(CCObject* pObject, CSAICommand* pCommand);
    BOOL ClearCommand(CCObject* pObject, CSAICommand* pCommand, int nResult, BOOL bImmediate);

    unsigned char       m_aMasterState[108];
    CSCommandHandler*   m_pCommandHandler;
    CSSubActionHandler* m_pSubActionHandler;

    void RemoveObject(CCObject* pObject);
    void AddEvent(unsigned int nSource, unsigned int nTarget, int nEventType, void* pEvent);
    void AddEventDeltaTime(int nDelay, int nParam, unsigned int nSource, unsigned int nTarget, int nEventType, void* pEvent);
};

class GameModeController;
class MutableGFFStructInstance;

class CCSaveGame
{
public:
    MutableGFFStructInstance GetPartyStruct();
};

class CKeyboardLCD
{
public:
    virtual ~CKeyboardLCD();
    void Show();
    void Update(CCParty* a_pParty, float a_fDeltaTime, bool a_bForce);

    unsigned char m_aDisplayData[44];
};

class CCPlayer : public SmartData::SmartObject
{
public:
    CCParty*      m_pParty;
    unsigned int  m_nCreatureId;
    unsigned int  m_nPlayerState;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMapZoom;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrLegendVisible;
    unsigned char m_aPlayerTail[8];
};

class CAIMaster
{
public:
    void RemoveObject(CCObject* pObject);
    void AddObject(CCObject* pObject);
};

enum
{
    GM_INVALID = -1,
    GM_EXPLORE = 0,
    GM_COMBAT = 1,
    GM_DEAD = 2,
    GM_GUI = 3,
    GM_DIALOG = 4,
    GM_CUTSCENE = 5
};

class CGroupManager
{
public:
    BOOL IsObjectHostile(unsigned int oidSource, unsigned int oidTarget);
};

class CClientExoApp
{
public:
    CCObject* GetObjectById(unsigned int nId);
    CGameObject* GetGameObjectById(unsigned int nId);
    CCProjectile* GetProjectileById(unsigned int nId);
    CJournal* GetJournal();
    bool IsObjectUpdating(unsigned int nId);
    CCArea* GetAreaById(unsigned int nId);
    CCArea* GetCurrentArea();
    CCCreature* GetCreatureById(unsigned int nId);
    CCItem* GetItemById(unsigned int nId);
    CCPlaceable* GetPlaceableById(unsigned int nId);
    CCModule* GetModuleById(unsigned int nId);
    CCSoundObject* GetSoundObjectById(unsigned int nId);
    MapObject* GetMapObjectById(unsigned int nId);
    MapLocation* GetMapLocationById(unsigned int nId);
    CCTrigger* GetTriggerById(unsigned int nId);
    CCAreaOfEffectObject* GetAreaOfEffectObjectById(unsigned int nId);
    ItemPossessor* GetItemPossessorById(unsigned int nId);
    CCWayPoint* GetWayPointById(unsigned int nId);
    unsigned int GetPlayerAreaId();
    unsigned int GetPlayerCreatureId();
    CCCreature* GetPlayerCreature();
    CCModule* GetModule();
    bool IsInCombatMode();
    CCParty* GetParty();
    bool IsInConversation();
    bool IsPlotIconDisplayEnabled();
    bool IsCreatureInParty(unsigned int nId);
    int GetGameMode();
    void SetGameSpeed(float fSpeed, float fDuration, unsigned int nSource);
    int HandleMessage(unsigned long nPlayerId, unsigned char* pMessage, unsigned long nSize, BOOL bGuaranteed);
    void ShutDownToMainMenu(BOOL bShowMainMenu);

    unsigned char  m_aState[196];
    CAIMaster*     m_pAIMaster;
    INetLayer*     m_pNetLayer;
    GameObjectArray* m_pObjectArray;
    CCPlayer*      m_pPlayer;
    EC::WorldTimer* m_pWorldTimer;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrPaused;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrUserPaused;
    unsigned char  m_aGameState[28];
    GameModeController* m_pGameModeController;
    unsigned char  m_aLoadingState[4];
    CKeyboardLCD   m_KeyboardLCD;
    CCSaveGame*    m_pSaveGame;
    unsigned char  m_aDisplayState[8];
    GUI::DragonAgeGUISystem* m_pGUISystem;
    unsigned char  m_aSessionState[80];
    CSAIMaster*    m_pServerAIMaster;
    CGroupManager* m_pGroupManager;
    unsigned char  m_aWorldState[52];
    BOOL            m_bApplicationIdsMatch;
    unsigned char  m_aNetworkState[36];
    int            m_nConversationEntryParameter;
    bool           m_bConversationAmbient;
    unsigned char  m_aConversationState[163];
    unsigned int   m_nModuleId;
    unsigned char  m_aExoAppTail[52];
};

class CJournal
{
public:
    void RefreshPlotDestinations();
    void RefreshPlotGivers();
};

extern CClientExoApp* g_pAppManager;

#endif // CCLIENTEXOAPP_H
