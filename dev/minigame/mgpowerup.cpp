///////////////////////////////////////////////////////////////////////////////
//  mgpowerup.cpp
//
//  What a destroyed enemy leaves for the player.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "../Aurora/aurora.h"
#include "mgpowerup.h"
#include "cminigame.h"

#define MG_DESTROY_DAMAGE               0x40000000

#define MGPOWERUP_HITPOINTS             4
#define MGPOWERUP_SCROLL_FACTOR         0.5f

// PC 0x00693DB0
char* CMGPowerUp::GetModelFromType(int nType)
{
    if (nType == MGPOWERUP_HEALTH)
    {
        return "MG_PUHealth";
    }

    if (nType == MGPOWERUP_WEAPON)
    {
        return "MG_PUWeapon";
    }

    if (nType == MGPOWERUP_LIFE)
    {
        return "MG_PULife";
    }

    if (nType == MGPOWERUP_BOMB)
    {
        return "MG_PUBomb";
    }

    return "Could not find model";
}

// PC 0x00693DF0
CMGPowerUp::CMGPowerUp()
{
    m_nType = MGPOWERUP_NONE;
    m_nReserved216 = 0;
}

// PC 0x00693E10
int CMGPowerUp::Spawn(char* sModel, Vector& vPosition, unsigned int nType)
{
    m_nType = nType;

    return CMGObject::Spawn(sModel, vPosition, 0.0f, MGPOWERUP_HITPOINTS, 0, 0, MG_ELEMENT_NONE);
}

// PC 0x00693E40
bool CMGPowerUp::TakeDamage(int nDamage)
{
    if (nDamage == MG_DESTROY_DAMAGE)
    {
        return CMGObject::TakeDamage(nDamage);
    }

    return false;
}

// PC 0x00693E60
void CMGPowerUp::Update(float fDeltaTime)
{
    CMGObject::Update(fDeltaTime);

    if (IsAlive())
    {
        Vector vPosition = m_pModel->GetPosition();

        vPosition.m_fY += fDeltaTime * g_pMiniGame->m_fScrollSpeed * MGPOWERUP_SCROLL_FACTOR;
        m_pModel->SetPosition(vPosition);
    }
}
