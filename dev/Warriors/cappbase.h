#ifndef _CAPPBASE_H_
#define _CAPPBASE_H_

#include "exobase.h"

class CCampaign;
class CGameOptions;
class CGuiManager;
class CWorldTimer;

///////////////////////////////////////////////////////////////////////////////
//  CAppBase
//
//  The application: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CAppBase
{
public:
    unsigned char m_pReserved0[160];        // +0, not named yet
    CCampaign* m_pCampaign;                 // +160
    unsigned char m_pReserved164[16];       // +164, not named yet
    CGuiManager* m_pGuiManager;             // +180
    CGameOptions* m_pGameOptions;           // +184
    unsigned char m_pReserved188[20];       // +188, not named yet
    CWorldTimer* m_pWorldTimer;             // +208
};

extern CAppBase* g_pAppBase;

#endif
