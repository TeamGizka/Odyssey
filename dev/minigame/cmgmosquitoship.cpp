///////////////////////////////////////////////////////////////////////////////
//  cmgmosquitoship.cpp
//
//  The ship of the mini-game missions: its weapons.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "../Aurora/aurora.h"
#include "../exosound/exosound.h"
#include "../Warriors/cguimanager.h"
#include "../Warriors/cmgingamestats.h"
#include "../Warriors/cappbase.h"
#include "cmgmosquitoship.h"
#include "mgweaponparams.h"
#include "mgobjmanager.h"
#include "cminigame.h"

#define MG_TEAM_PLAYER                  1

#define MGWEAPONSTYLE_AIR               0
#define MGWEAPONSTYLE_GROUND            1

#define MGSPREAD_ANGLE                  15.0f
#define MGSPREAD_SIN                    0.26f
#define MGSPREAD_COS                    0.966f

// PC 0x00693680
CMGMosquitoShip::CMGMosquitoShip()
{
    m_fMaxRoll = 45.0f;
    m_fTurnRate = 180.0f;
}

// PC 0x006936B0
int CMGMosquitoShip::FireAir()
{
    Vector vForward(0.0f, 1.0f, 0.0f);
    Vector vLeft(-MGSPREAD_SIN, MGSPREAD_COS, 0.0f);
    Vector vRight(MGSPREAD_SIN, MGSPREAD_COS, 0.0f);
    Vector vPosition = GetPosition();
    CMGWeaponParams* pWeaponParams = g_pMiniGame->m_cObjManager.m_pWeaponParams;

    if (pWeaponParams[m_cWeaponStyle.GetWeapon(m_nAirLevel, MGWEAPONSTYLE_AIR)].m_fFireRate > m_fAirTimer)
    {
        return 0;
    }

    CMGObjManager* pObjManager = &g_pMiniGame->m_cObjManager;
    CMGProjectile* pProjectile = pObjManager->AddWeapon(m_cWeaponStyle.GetWeapon(m_nAirLevel, MGWEAPONSTYLE_AIR), vPosition, MG_TEAM_PLAYER, m_eElement);

    if (pProjectile != NULL)
    {
        m_fAirTimer = 0.0f;
        pProjectile->m_vVelocity = vForward;
        pProjectile->CompensateScrollSpeed(true);
        pProjectile->SetOwner(this, NULL);
        m_nNumShots++;
    }

    if (pWeaponParams[m_cWeaponStyle.GetWeapon(m_nAirLevel, MGWEAPONSTYLE_AIR)].m_bSpread)
    {
        pObjManager = &g_pMiniGame->m_cObjManager;
        pProjectile = pObjManager->AddWeapon(m_cWeaponStyle.GetWeapon(m_nAirLevel, MGWEAPONSTYLE_AIR), vPosition, MG_TEAM_PLAYER, m_eElement);

        if (pProjectile != NULL)
        {
            CAurObject* pModel = pProjectile->m_pModel;

            pProjectile->m_vVelocity = vLeft;
            pModel->SetOrientation(YawPitchRoll(MGSPREAD_ANGLE, 0.0f, 0.0f));
            pProjectile->CompensateScrollSpeed(true);
            pProjectile->SetOwner(this, NULL);
        }

        pObjManager = &g_pMiniGame->m_cObjManager;
        pProjectile = pObjManager->AddWeapon(m_cWeaponStyle.GetWeapon(m_nAirLevel, MGWEAPONSTYLE_AIR), vPosition, MG_TEAM_PLAYER, m_eElement);

        if (pProjectile != NULL)
        {
            CAurObject* pModel = pProjectile->m_pModel;

            pProjectile->m_vVelocity = vRight;
            pModel->SetOrientation(YawPitchRoll(-MGSPREAD_ANGLE, 0.0f, 0.0f));
            pProjectile->CompensateScrollSpeed(true);
            pProjectile->SetOwner(this, NULL);
        }
    }

    if (m_pShield != NULL && m_nShieldWeapon != MGWEAPON_NONE)
    {
        m_pShield->FireSideCar(m_nShieldWeapon);
    }

    return 0;
}

// PC 0x00693950
int CMGMosquitoShip::FireGround()
{
    Vector vPosition = GetPosition();
    CMGWeaponParams* pWeaponParams = g_pMiniGame->m_cObjManager.m_pWeaponParams;
    Vector vForward(0.0f, 1.0f, 0.0f);

    if (pWeaponParams[m_cWeaponStyle.GetWeapon(m_nAirLevel, MGWEAPONSTYLE_GROUND)].m_fFireRate > m_fGroundTimer)
    {
        return 0;
    }

    CMGObjManager* pObjManager = &g_pMiniGame->m_cObjManager;
    CMGProjectile* pProjectile = pObjManager->AddWeapon(m_cWeaponStyle.GetWeapon(m_nGroundLevel, MGWEAPONSTYLE_GROUND), vPosition, MG_TEAM_PLAYER, m_eElement);

    if (pProjectile != NULL)
    {
        m_fGroundTimer = 0.0f;
        pProjectile->m_vVelocity = vForward;
        pProjectile->SetOwner(this, NULL);
        m_nNumShots++;
    }

    return 0;
}

// PC 0x00693A30
int CMGMosquitoShip::FireSpecial()
{
    bool bNewShield = false;
    CMGObjManager* pObjManager = &g_pMiniGame->m_cObjManager;

    if (m_nSpecial > -1 && m_anSpecials[m_nSpecial] != MGWEAPON_NONE)
    {
        if (m_nChi >= pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nChiCost)
        {
            Vector vPosition = GetPosition();

            if (pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nType == MG_WEAPONTYPE_INVISIBILITY)
            {
                SetInvisibility(pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_fDuration);
                g_pExoSound->Play3DOneShotCue(pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_sFireSound, vPosition, 0xFFFFFFFF);
            }
            else
            {
                CMGProjectile* pProjectile = NULL;

                if (pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nType == MG_WEAPONTYPE_HEALTHDRAIN)
                {
                    g_pMiniGame->m_pHealthDrainShip = this;
                }

                if (pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nType == MG_WEAPONTYPE_TRACKING)
                {
                    if (m_pShield == NULL || !m_pShield->IsAlive())
                    {
                        bNewShield = true;
                        pProjectile = pObjManager->AddWeapon(m_anSpecials[m_nSpecial], vPosition, MG_TEAM_PLAYER, m_eElement);

                        if (pProjectile != NULL)
                        {
                            pProjectile->SetOwner(this, NULL);
                        }

                        m_pShield = (CMGTrackingProjectile*)pProjectile;
                        m_nShieldWeapon = (int)g_pMiniGame->m_cObjManager.m_pWeaponParams[m_anSpecials[m_nSpecial]].m_fAcceleration;
                    }
                }
                else if (pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nType == MG_WEAPONTYPE_DAMAGEOVERTIME)
                {
                    if (pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nPositionType != 0)
                    {
                        pProjectile = pObjManager->AddWeapon((int)pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_fFireRate, vPosition, MG_TEAM_PLAYER, m_eElement);

                        if (pProjectile != NULL)
                        {
                            pProjectile->SetOwner(this, NULL);
                        }
                    }

                    pProjectile = pObjManager->AddWeapon(m_anSpecials[m_nSpecial], vPosition, MG_TEAM_PLAYER, m_eElement);
                }
                else
                {
                    pProjectile = pObjManager->AddWeapon(m_anSpecials[m_nSpecial], vPosition, MG_TEAM_PLAYER, m_eElement);
                }

                if (pProjectile != NULL)
                {
                    pProjectile->SetOwner(this, NULL);
                }
            }

            if (pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nType != MG_WEAPONTYPE_TRACKING || bNewShield == true)
            {
                m_nChi -= pObjManager->m_pWeaponParams[m_anSpecials[m_nSpecial]].m_nChiCost;
            }
        }
        else
        {
            CPanelMGInGameStats* pPanel = (CPanelMGInGameStats*)g_pAppBase->m_pGuiManager->m_pPanel132;

            pPanel->SetChiIsPulsing(TRUE);
            g_pExoSound->Play2DOneShotCue("mg_nochi", 0xFFFFFFFF);
        }
    }

    return 0;
}

// PC 0x00693D30
Vector CMGMosquitoShip::GetReticlePosition()
{
    int nWeapon = m_cWeaponStyle.GetWeapon(m_nAirLevel, MGWEAPONSTYLE_GROUND);
    Vector vPosition = GetPosition();

    vPosition.m_fY += g_pMiniGame->m_cObjManager.m_pWeaponParams[nWeapon].m_fAcceleration;
    vPosition.m_fZ -= 1.0f;

    return vPosition;
}
