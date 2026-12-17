#ifndef _CAPPBASE_H_
#define _CAPPBASE_H_

#include "exobase.h"
#include "cobjectid.h"

class CCampaign;
class CAIMaster;
class CCombat;
class CGameOptions;
class CManagerWarriors;
class CWorldTimer;

///////////////////////////////////////////////////////////////////////////////
//  CDeathType
//
//  One row of death.2da: the effect a death of this type applies (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CDeathType
{
public:
    unsigned char m_pReserved0[12];         // +0, not named yet
    int m_nEffect;                          // +12
    int m_nEffectParameter;                 // +16
    unsigned char m_pReserved20[4];         // +20, not named yet
};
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
    BOOL IsPlayerInCombatState();
    void DeactivatePlayerCombatAreas();
    CVirtualMachine* GetVirtualMachine() { return m_pVirtualMachine; }
    CCampaign* GetCampaign() { return m_pCampaign; }

    int m_nBuildNumber;                     // +0
    unsigned char m_pReserved4[76];         // +4, not named yet
    unsigned __int64 m_nFadeEndTime;        // +80
    unsigned char m_pReserved88[64];        // +88, not named yet
    CVirtualMachineCommands* m_pVirtualMachineCommands; // +152
    CVirtualMachine* m_pVirtualMachine;     // +156
    CCampaign* m_pCampaign;                 // +160
    unsigned char m_pReserved164[4];        // +164, not named yet
    CAIMaster* m_pAIMaster;                 // +168
    CCombat* m_pCombat;                     // +172
    unsigned char m_pReserved176[4];        // +176, not named yet
    CManagerWarriors* m_pGuiManager;        // +180
    CGameOptions* m_pGameOptions;           // +184
    unsigned char m_pReserved188[16];       // +188, not named yet
    CWorldTimer* m_pGameTimer;              // +204
    CWorldTimer* m_pWorldTimer;             // +208
    CWorldTimer* m_pPauseTimer;             // +212
    unsigned char m_pReserved216[60080];    // +216, not named yet
    CObjectId m_oidFocusCreature;           // +60296
    int m_nNumDeathTypes;                   // +60300
    CDeathType* m_pDeathTypes;              // +60304

    CObjectId GetFocusCreature() { return m_oidFocusCreature; }
    CDeathType* GetDeathType(int nDeathType)
    {
        if (nDeathType >= 0 && nDeathType < m_nNumDeathTypes)
        {
            return &m_pDeathTypes[nDeathType];
        }
        return m_pDeathTypes;
    }
};

extern CAppBase* g_pAppBase;

#endif
