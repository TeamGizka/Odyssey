#ifndef _MGOBJMANAGER_H_
#define _MGOBJMANAGER_H_

#include "exobase.h"
#include "mgobject.h"

class CMGEnemy;
class CMGEnemyParams;
class CMGProjectile;
class CMGWeaponParams;

///////////////////////////////////////////////////////////////////////////////
//  CMGObjManager
//
//  The pools of objects of the mini-game: the declaration the objects need.
//  It is a member of CMiniGame at +1096; its size is not attested yet.
///////////////////////////////////////////////////////////////////////////////

class CMGObjManager
{
public:
    CMGEnemy* GetFirstEnemy();
    CMGEnemy* GetNextEnemy();
    CMGObject* AddShockWave(Vector& vPosition, int nTeam, CMGElement eElement);
    CMGProjectile* AddWeapon(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement);
    void DamageAll(int nDamage, bool bEnemies);
    CMGObject* AddPowerUp(char* sModel, Vector& vPosition, unsigned int nType);
    CMGObject* AddExplosion(char* sModel, Vector& vPosition, CMGObject* pOwner);

    unsigned char m_pReserved0[133492];     // +0, not named yet
    CMGWeaponParams* m_pWeaponParams;       // +133492
    unsigned char m_pReserved133496[4];     // +133496, not named yet
    CMGEnemyParams* m_pEnemyParams;         // +133500
};

#endif
