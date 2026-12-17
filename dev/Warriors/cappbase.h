#ifndef _CAPPBASE_H_
#define _CAPPBASE_H_

#include "exobase.h"

class CCampaign;
class CAIMaster;
class CCombatCollisionManager;
class CGameOptions;
class CManagerWarriors;
class CWorldTimer;
class CVirtualMachine;
class CVirtualMachineCommands;

///////////////////////////////////////////////////////////////////////////////
//  CAppBase
//
//  The application: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CAppBase
{
public:
    void UpdateGlobalSaturationSetting();
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CCampaign* GetCampaign() { return m_pCampaign; }

    unsigned char m_pReserved0[152];        // +0, not named yet
    CVirtualMachineCommands* m_pVirtualMachineCommands; // +152
    CVirtualMachine* m_pVirtualMachine;     // +156
    CCampaign* m_pCampaign;                 // +160
    unsigned char m_pReserved164[4];        // +164, not named yet
    CAIMaster* m_pAIMaster;                 // +168
    CCombatCollisionManager* m_pCombatCollisionManager; // +172
    unsigned char m_pReserved176[4];        // +176, not named yet
    CManagerWarriors* m_pGuiManager;        // +180
    CGameOptions* m_pGameOptions;           // +184
    unsigned char m_pReserved188[20];       // +188, not named yet
    CWorldTimer* m_pWorldTimer;             // +208
};

extern CAppBase* g_pAppBase;

#endif
