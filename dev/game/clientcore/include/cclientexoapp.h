#ifndef CCLIENTEXOAPP_H
#define CCLIENTEXOAPP_H

#include "../Shared/BaseClasses/ECString.h"

class CGameObject;
class CCArea;
class CCCreature;
class CCModule;
class CCObject;
class CCParty;
class CCProjectile;
class CJournal;
class CAIMaster;
class CSAIMaster;
class CCVisualEffectsManager;
class CCPlayerList;
class GameObjectArray;


class CSAIMaster
{
public:
    unsigned char m_aMasterState[108];
    void*         m_pCommandFactory;

    void RemoveObject(CCObject* pObject);
    void AddEventDeltaTime(int nDelay, int nParam, unsigned int nSource, unsigned int nTarget, int nEventType, void* pEvent);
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

class CClientExoApp
{
public:
    CGameObject* GetGameObject(unsigned int nId);
    CCObject* GetObjectById(unsigned int nId);
    CGameObject* GetGameObjectById(unsigned int nId);
    CCProjectile* GetProjectileById(unsigned int nId);
    CJournal* GetJournal();
    bool IsObjectUpdating(unsigned int nId);
    CCArea* GetAreaById(unsigned int nId);
    CCCreature* GetCreatureById(unsigned int nId);
    unsigned int GetPlayerCreatureId();
    CCCreature* GetPlayerCreature();
    CCModule* GetModule();
    CCParty* GetParty();
    bool IsInConversation();
    bool IsPlotIconDisplayEnabled();
    bool IsObstructionFadeEnabled();
    bool IsCreatureInParty(unsigned int nId);
    unsigned char GetGameMode();
    void SetGameSpeed(float fSpeed, float fDuration, unsigned int nSource);

    unsigned char  m_aState[196];
    CAIMaster*     m_pAIMaster;
    CSAIMaster*    m_pServerAIMaster;
    GameObjectArray* m_pObjectArray;
    unsigned char  m_aModuleState[68];
    CCParty*       m_pParty;
    unsigned char  m_aSessionState[148];
    void*          m_pSessionManager;
};

class CJournal
{
public:
    static void RefreshPlotDestinations();
    static void RefreshPlotGivers(CJournal* pJournal);
};

extern CClientExoApp* g_pAppManager;

#endif // CCLIENTEXOAPP_H
