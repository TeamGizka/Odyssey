#ifndef CCLIENTEXOAPP_H
#define CCLIENTEXOAPP_H

#include "../Shared/BaseClasses/ECString.h"
#include "../include/Message.h"
#include "../SmartData/Attribute.h"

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
class CCVisualEffectsManager;
class CCPlayerList;
class GameObjectArray;

namespace GUI
{
class DragonAgeGUISystem;
}


class CSAIMaster
{
public:
    unsigned char m_aMasterState[108];
    void*         m_pCommandFactory;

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

class ProgressDisplay
{
public:
    void Show();
    void Update(CCParty* a_pParty, float a_fDeltaTime, bool a_bForce);

    unsigned char m_aDisplayData[48];
};

class CCPlayer
{
public:
    unsigned char m_aPlayerState[88];
    CCParty*      m_pParty;
    unsigned int  m_nCreatureId;
};

class CPlotManager;
extern CPlotManager* g_pPlotManager;
extern bool g_bHighlightAll;
extern const float GAME_SPEED_EVENT_DURATION;

class CAIMaster
{
public:
    void RemoveObject(CCObject* pObject);
    void AddObject(CCObject* pObject);
};

class CClientOptions
{
public:
    unsigned char m_aOptions[216];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrShowPartyDamageNumbers;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrShowHostileDamageNumbers;
};

extern CClientOptions* g_pClientOptions;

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
    bool IsObstructionFadeEnabled();
    bool IsCreatureInParty(unsigned int nId);
    int GetGameMode();
    void SetGameSpeed(float fSpeed, float fDuration, unsigned int nSource);

    unsigned char  m_aState[196];
    CAIMaster*     m_pAIMaster;
    unsigned char  m_aAIState[4];
    GameObjectArray* m_pObjectArray;
    CCPlayer*      m_pPlayer;
    unsigned char  m_aModuleState[4];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrPaused;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrUserPaused;
    unsigned char  m_aGameState[28];
    GameModeController* m_pGameModeController;
    unsigned char  m_aLoadingState[4];
    ProgressDisplay m_ProgressDisplay;
    CCSaveGame*    m_pSaveGame;
    unsigned char  m_aDisplayState[8];
    GUI::DragonAgeGUISystem* m_pGUISystem;
    unsigned char  m_aSessionState[80];
    CSAIMaster*    m_pServerAIMaster;
    unsigned char  m_aWorldState[264];
    unsigned int   m_nModuleId;
};

class CJournal
{
public:
    static void RefreshPlotDestinations();
    static void RefreshPlotGivers(CJournal* pJournal);
};

extern CClientExoApp* g_pAppManager;

#endif // CCLIENTEXOAPP_H
