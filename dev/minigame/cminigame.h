#ifndef _CMINIGAME_H_
#define _CMINIGAME_H_

///////////////////////////////////////////////////////////////////////////////
//  CMiniGame
//
//  The flying mini-game: the declaration the panels need.
///////////////////////////////////////////////////////////////////////////////

#include "mgobject.h"

class CAurCamera;
class CMGPlayerShip;

class CMiniGame
{
public:
    CMiniGame();
    virtual ~CMiniGame();

    void Go(int nMission, int nMissionGroup, int nWeapon1, int nWeapon2, bool bUnused1, int nUnused2, bool bUnused3, int* pStats);
    void Stop();
    void Update();
    bool InScreen(const Vector& vPosition, float fRadius);
    int SpawnWeapon(CMGWeaponDef nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);

    unsigned char m_pReserved4[980];        // +4, not named yet
    unsigned char m_bReserved984;           // +984, not named yet
    unsigned char m_pReserved985[35];       // +985, not named yet
    CAurCamera* m_pCamera;                  // +1020
    unsigned char m_pReserved1024[68];      // +1024, not named yet
    CMGPlayerShip* m_pPlayerShips;          // +1092
    unsigned char m_pReserved1096[173720];  // +1096, not named yet
    bool m_bFromMenu;                       // +174816
    unsigned char m_pReserved174817[335];   // +174817, not named yet (175152 bytes)
};

extern CMiniGame* g_pMiniGame;

#endif
