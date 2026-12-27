#ifndef _MGPOWERUP_H_
#define _MGPOWERUP_H_

#include "mgobject.h"

#define MGPOWERUP_NONE                  0
#define MGPOWERUP_HEALTH                1
#define MGPOWERUP_WEAPON                2
#define MGPOWERUP_BOMB                  3
#define MGPOWERUP_LIFE                  4

///////////////////////////////////////////////////////////////////////////////
//  CMGPowerUp: what a destroyed enemy leaves for the player (220 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGPowerUp : public CMGObject
{
public:
    CMGPowerUp();

    virtual void Update(float fDeltaTime);
    virtual CMGObject* GetNext() { return this + 1; }
    virtual bool TakeDamage(int nDamage);

    int Spawn(char* sModel, Vector& vPosition, unsigned int nType);

    static char* GetModelFromType(int nType);
    void Cycle();

    unsigned int m_nType;                   // +212
    int m_nReserved216;                     // +216, not named yet
};

#endif
