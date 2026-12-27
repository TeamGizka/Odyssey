///////////////////////////////////////////////////////////////////////////////
//  mgobjmanager.cpp
//
//  The pools of objects of the mini-game: their tables, their creation and
//  their collisions.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "exobase.h"
#include "exo2da.h"
#include "../Aurora/aurora.h"
#include "../exosound/exosound.h"
#include "../Warriors/cdtree.h"
#include "mgobjmanager.h"
#include "mgenemyparams.h"
#include "mgweaponparams.h"
#include "cmgplayership.h"
#include "cminigame.h"

#define MG_TEAM_ENEMY                   0
#define MG_TEAM_PLAYER                  1

//

#define MGSPIRITBALL_HITPOINTS          4000
#define MGSPIRITBALL_HITDAMAGE          1000


#define MGWEAPON_SHOCKWAVE              38
//

#define MG2DA_COLUMN_SCALE              1

static char* s_asElementNames[] = {"BODY", "MIND", "SPIRIT"};

float CMGEnemy::m_MinSkill;

// PC 0x0068E840
CMGObjManager::CMGObjManager()
{
    m_nNextPowerUp = 0;
    m_nNextKamikaze = 0;
    m_nNextWaypointEnemy = 0;
    m_nNextEndBoss = 0;
    m_nNextSpiritBoss = 0;
    m_nNextSpiritBossBall = 0;
    m_nNextAirRocket = 0;
    m_nNextGroundRocket = 0;
    m_nNextTurret = 0;
    m_nNextBomb = 0;
    m_nNextFlak = 0;
    m_nNextMine = 0;
    m_nNextBarrel = 0;
    m_nNextShockWave = 0;
    m_nNextDamageOverTime = 0;
    m_pEnemyArray = NULL;
    m_nEnemyIndex = 0;
    m_pCurrentEnemy = NULL;
    m_nEnemyCount = 0;
    m_nNextHomingProjectile = 0;
    m_nNextTrackingProjectile = 0;
    m_pWeaponParams = NULL;
    m_nNumWeaponParams = 0;
    m_nNextExplosion = 0;
    m_pEnemyParams = NULL;
    m_nNumEnemyParams = 0;
}

// PC 0x00690BD0
int CMGObjManager::LoadParams()
{
    CExoString sModel;
    CExoString sBombReticle;
    CExoString sReticle;
    CExoString sShip;
    BOOL bResult;

    C2DA* pModels = new C2DA("mgmodels", FALSE);

    if (pModels != NULL)
    {
        if (!pModels->Load2DArray())
        {
            EXOWARNING(FALSE, "CMGObjManager::LoadParams(): Could not load mgmodels.2da");
        }

        bResult = LoadEnemyParams(pModels) && LoadWeaponParams(pModels);

        float fScale = 1.0f;

        CMGBomb::m_ReticleResRef.CopyToString(sBombReticle);

        if (g_pMiniGame->m_pPlayerShips != NULL)
        {
            CMGPlayerShip* pShip = g_pMiniGame->m_pPlayerShips;
            pShip->m_cReticleResRef.CopyToString(sReticle);
            pShip = g_pMiniGame->m_pPlayerShips;
            pShip->m_cResRef.CopyToString(sShip);
        }

        for (int nRow = 0; nRow < pModels->GetNumRows(); nRow++)
        {
            if (pModels->GetCExoStringEntry(nRow, 0, &sModel) && pModels->GetFLOATEntry(nRow, MG2DA_COLUMN_SCALE, &fScale))
            {
                sModel = sModel.LowerCase();

                if (sModel == sBombReticle.LowerCase())
                {
                    CMGBomb::m_fReticleScale = fScale;
                }
                else if (g_pMiniGame->m_pPlayerShips != NULL)
                {
                    if (sModel == sReticle.LowerCase())
                    {
                        CMGPlayerShip* pShip = g_pMiniGame->m_pPlayerShips;
                        pShip->SetReticleScale(fScale);
                    }
                    else if (sModel == sShip.LowerCase())
                    {
                        CMGPlayerShip* pShip = g_pMiniGame->m_pPlayerShips;
                        pShip->SetModelScale(fScale);
                    }
                }
            }
        }

        delete pModels;
    }
    else
    {
        bResult = FALSE;
    }

    return bResult;
}

// PC 0x0068F400
int CMGObjManager::LoadEnemyParams(C2DA* pModels)
{
    BOOL bResult = FALSE;
    C2DA* pEnemies = new C2DA("mgenemies", FALSE);

    if (pEnemies != NULL)
    {
        if (pEnemies->Load2DArray())
        {
            m_pEnemyParams = new CMGEnemyParams[pEnemies->GetNumRows()];

            if (m_pEnemyParams != NULL)
            {
                for (int nRow = 0; nRow < pEnemies->GetNumRows(); nRow++)
                {
                    CMGEnemyParams* pParams = &m_pEnemyParams[nRow];

                    bResult = pEnemies->GetCExoStringEntry(nRow, MGENEMIES_COLUMN_MODEL_NAME, &pParams->m_sModel) &&
                              pEnemies->GetINTEntry(nRow, MGENEMIES_COLUMN_INVERT_MODEL, &pParams->m_nOrientation) &&
                              pEnemies->GetINTEntry(nRow, MGENEMIES_COLUMN_MAX_DAMAGE, &pParams->m_nHitPoints) &&
                              pEnemies->GetINTEntry(nRow, MGENEMIES_COLUMN_INFLICT_DAMAGE, &pParams->m_nHitDamage) &&
                              pEnemies->GetINTEntry(nRow, MGENEMIES_COLUMN_PRIMARY_WEAPON, &pParams->m_nPrimaryWeapon) &&
                              pEnemies->GetINTEntry(nRow, MGENEMIES_COLUMN_SECONDARY_WEAPON, &pParams->m_nSecondaryWeapon) &&
                              pEnemies->GetCExoStringEntry(nRow, MGENEMIES_COLUMN_DIE_SOUND, &pParams->m_sDeathSound);

                    if (pParams->m_sDeathSound == "*")
                    {
                        pParams->m_sDeathSound = "";
                    }

                    bResult = bResult &&
                              pEnemies->GetINTEntry(nRow, MGENEMIES_COLUMN_SCORE_POINTS, &pParams->m_nScorePoints) &&
                              pEnemies->GetINTEntry(nRow, MGENEMIES_COLUMN_ALLEGIANCE_POINTS, &pParams->m_nAllegiancePoints) &&
                              pEnemies->GetCExoStringEntry(nRow, MGENEMIES_COLUMN_EXPL_MATERIAL, &pParams->m_sExplosion) &&
                              pEnemies->GetCExoStringEntry(nRow, MGENEMIES_COLUMN_ENGINE_SOUND, &pParams->m_sAmbientSound);

                    if (pParams->m_sAmbientSound == "*")
                    {
                        pParams->m_sAmbientSound = "";
                    }

                    CExoString sElement;

                    bResult = bResult && pEnemies->GetCExoStringEntry(nRow, MGENEMIES_COLUMN_ELEMENT, &sElement);

                    if (sElement == s_asElementNames[0])
                    {
                        pParams->m_eElement = MG_ELEMENT_BODY;
                    }
                    else if (sElement == s_asElementNames[1])
                    {
                        pParams->m_eElement = MG_ELEMENT_MIND;
                    }
                    else if (sElement == s_asElementNames[2])
                    {
                        pParams->m_eElement = MG_ELEMENT_SPIRIT;
                    }
                    else
                    {
                        pParams->m_eElement = MG_ELEMENT_NONE;
                    }

                    int nModel = FindModel(pParams->m_sModel, pModels);

                    if (nModel != -1)
                    {
                        if (!pModels->GetFLOATEntry(nModel, MG2DA_COLUMN_SCALE, &pParams->m_fScale))
                        {
                            pParams->m_fScale = 1.0f;
                        }
                    }
                    else
                    {
                        pParams->m_fScale = 1.0f;
                    }
                }

                if (bResult)
                {
                    m_nNumEnemyParams = pEnemies->GetNumRows();
                }
                else
                {
                    delete[] m_pEnemyParams;
                    m_nNumEnemyParams = 0;
                }
            }
        }

        delete pEnemies;
    }

    return bResult;
}

// PC 0x0068EB70
int CMGObjManager::LoadWeaponParams(C2DA* pModels)
{
    BOOL bResult = FALSE;
    CExoString sEntry;
    C2DA* pWeapons = new C2DA("mgweapons", FALSE);

    if (pWeapons != NULL)
    {
        if (pWeapons->Load2DArray())
        {
            m_pWeaponParams = new CMGWeaponParams[pWeapons->GetNumRows()];

            if (m_pWeaponParams != NULL)
            {
                for (int nRow = 0; nRow < pWeapons->GetNumRows(); nRow++)
                {
                    CMGWeaponParams* pParams = &m_pWeaponParams[nRow];
                    int nEntry;

                    pParams->m_bSpread = FALSE;
                    pWeapons->GetCExoStringEntry(nRow, MGWEAPONS_COLUMN_MODEL_NAME, &pParams->m_sModel);
                    bResult = pWeapons->GetCExoStringEntry(nRow, MGWEAPONS_COLUMN_CLASS, &sEntry);

                    if (bResult)
                    {
                        if (sEntry == CExoString("AIR_TO_AIR"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_AIRROCKET;
                        }
                        else if (sEntry == CExoString("SPREAD"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_AIRROCKET;
                            pParams->m_bSpread = TRUE;
                        }
                        else if (sEntry == CExoString("AIR_TO_GROUND"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_BOMB;
                        }
                        else if (sEntry == CExoString("GROUND_ROCKET"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_GROUNDROCKET;
                        }
                        else if (sEntry == CExoString("EXPLOSION"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_EXPLOSION;
                        }
                        else if (sEntry == CExoString("GROUND_TO_AIR"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_FLAK;
                        }
                        else if (sEntry == CExoString("MINE"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_MINE;
                        }
                        else if (sEntry == CExoString("BARREL"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_BARREL;
                        }
                        else if (sEntry == CExoString("HOMING"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_HOMING;
                        }
                        else if (sEntry == CExoString("TRACKING"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_TRACKING;
                        }
                        else if (sEntry == CExoString("DOT"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_DAMAGEOVERTIME;
                        }
                        else if (sEntry == CExoString("INVISIBILITY"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_INVISIBILITY;
                        }
                        else if (sEntry == CExoString("FREEZE"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_FREEZE;
                        }
                        else if (sEntry == CExoString("LIFE_DRAIN"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_HEALTHDRAIN;
                        }
                        else if (sEntry == CExoString("A2A_WEAPHOOK"))
                        {
                            pParams->m_nType = MG_WEAPONTYPE_STRAIGHTROCKET;
                        }
                        else
                        {
                            pParams->m_nType = -1;
                        }
                    }

                    bResult = bResult &&
                              pWeapons->GetFLOATEntry(nRow, MGWEAPONS_COLUMN_MAX_RATE_OF_FIRE, &pParams->m_fFireRate) &&
                              pWeapons->GetINTEntry(nRow, MGWEAPONS_COLUMN_RAPID_FIRE, &pParams->m_nPositionType) &&
                              pWeapons->GetFLOATEntry(nRow, MGWEAPONS_COLUMN_PARAM1, &pParams->m_fDuration) &&
                              pWeapons->GetFLOATEntry(nRow, MGWEAPONS_COLUMN_PARAM2, &pParams->m_fAcceleration) &&
                              pWeapons->GetFLOATEntry(nRow, MGWEAPONS_COLUMN_SPEED, &pParams->m_fSpeed) &&
                              pWeapons->GetINTEntry(nRow, MGWEAPONS_COLUMN_MAX_DAMAGE, &pParams->m_nHitPoints) &&
                              pWeapons->GetINTEntry(nRow, MGWEAPONS_COLUMN_INFLICT_DAMAGE, &pParams->m_nHitDamage) &&
                              pWeapons->GetCExoStringEntry(nRow, MGWEAPONS_COLUMN_LAUNCH_SOUND, &pParams->m_sFireSound);

                    if (pParams->m_sFireSound == "*")
                    {
                        pParams->m_sFireSound = "";
                    }

                    bResult = bResult && pWeapons->GetCExoStringEntry(nRow, MGWEAPONS_COLUMN_DIE_SOUND, &pParams->m_sDeathSound);

                    if (pParams->m_sDeathSound == "*")
                    {
                        pParams->m_sDeathSound = "";
                    }

                    bResult = bResult &&
                              pWeapons->GetCExoStringEntry(nRow, MGWEAPONS_COLUMN_EXPLOSION_MODE, &pParams->m_sExplosion) &&
                              pWeapons->GetINTEntry(nRow, MGWEAPONS_COLUMN_SCORE_POINTS, &pParams->m_nScorePoints) &&
                              pWeapons->GetCExoStringEntry(nRow, MGWEAPONS_COLUMN_EXPL_TYPE, &pParams->m_sIcon) &&
                              pWeapons->GetINTEntry(nRow, MGWEAPONS_COLUMN_CHI_COST, &pParams->m_nChiCost);

                    nEntry = -1;
                    bResult = bResult && pWeapons->GetINTEntry(nRow, MGWEAPONS_COLUMN_NAME_STRREF, &nEntry);
                    pParams->m_nColumn16 = nEntry;

                    bResult = bResult && pWeapons->GetCExoStringEntry(nRow, MGWEAPONS_COLUMN_ICON, &sEntry);
                    pParams->m_cResRef = CResRef(sEntry);

                    nEntry = -1;
                    bResult = bResult && pWeapons->GetINTEntry(nRow, MGWEAPONS_COLUMN_DESC_STRREF, &nEntry);
                    pParams->m_nColumn19 = nEntry;

                    int nModel = FindModel(pParams->m_sModel, pModels);

                    if (nModel != -1)
                    {
                        if (!pModels->GetFLOATEntry(nModel, MG2DA_COLUMN_SCALE, &pParams->m_fScale))
                        {
                            pParams->m_fScale = 1.0f;
                        }
                    }
                    else
                    {
                        pParams->m_fScale = 1.0f;
                    }
                }

                if (bResult)
                {
                    m_nNumWeaponParams = pWeapons->GetNumRows();
                }
                else
                {
                    delete[] m_pWeaponParams;
                    m_nNumWeaponParams = 0;
                }
            }
        }

        delete pWeapons;
    }

    return bResult;
}

// PC 0x0068E260
int CMGObjManager::FindModel(CExoString& sModel, C2DA* pModels)
{
    int nModel = -1;
    CExoString sEntry;

    for (int nRow = 0; nRow < pModels->GetNumRows(); nRow++)
    {
        pModels->GetCExoStringEntry(nRow, 0, &sEntry);

        if (_stricmp(sEntry.CStr(), sModel.CStr()) == 0)
        {
            nModel = nRow;
            nRow = pModels->GetNumRows();
        }
    }

    return nModel;
}

// PC 0x0068F7E0
int CMGObjManager::AddKamikaze(int nType, Vector& vPosition, float fSpeed, float fFrequency, float fHomingTime, float fRange, int nPowerUp)
{
    int nSlot = FindOpenSlot(m_aKamikazes, 30, &m_aKamikazes[m_nNextKamikaze], m_nNextKamikaze);

    if (nSlot != -1)
    {
        return m_aKamikazes[nSlot].Spawn(nType, vPosition, fSpeed, fFrequency, fHomingTime, fRange, nPowerUp);
    }

    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0068E3F0
int CMGObjManager::FindOpenSlot(CMGObject* pFirst, int nCount, CMGObject* pNext, int& nNext)
{
    CMGObject* pObject = pNext;
    int nSlot = nNext;
    int nTested = 0;

    while (nTested < nCount)
    {
        if (pObject->m_nState == MGOBJECT_STATE_INACTIVE)
        {
            break;
        }

        nSlot++;
        nTested++;

        if (nSlot == nCount)
        {
            nSlot = 0;
            pObject = pFirst;
        }
        else
        {
            pObject = pObject->GetNext();
        }
    }

    if (nTested < nCount)
    {
        nNext = nSlot;
    }
    else
    {
        nSlot = -1;
        EXOWARNING(FALSE, "CMGObjManager::FindOpenSlot(): Couldn't find an open slot.");
    }

    return nSlot;
}

// PC 0x0068F850
int CMGObjManager::AddWayPointEnemy(int nType, int nNumWaypoints, int* pnWaypoints, int nCurveType, float fSpeed, float fUnused, int nPowerUp)
{
    int nSlot = FindOpenSlot(m_aWaypointEnemies, 30, &m_aWaypointEnemies[m_nNextWaypointEnemy], m_nNextWaypointEnemy);

    if (nSlot != -1)
    {
        return m_aWaypointEnemies[nSlot].Spawn(nType, nNumWaypoints, pnWaypoints, nCurveType, fSpeed, fUnused, nPowerUp);
    }

    return 0;
}

// PC 0x0068F8D0
int CMGObjManager::AddEndBoss(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, int nPowerUp)
{
    int nSlot = FindOpenSlot(m_aEndBosses, 3, &m_aEndBosses[m_nNextEndBoss], m_nNextEndBoss);

    if (nSlot != -1)
    {
        return m_aEndBosses[nSlot].Spawn(nType, vPosition, vTarget, fSpeed, 1.0f, nPowerUp);
    }

    return 0;
}

// PC 0x0068F950
int CMGObjManager::AddSpiritBoss(int nType, Vector& vPosition, Vector& vTarget, float fSpeed, int nPowerUp)
{
    int nSlot = FindOpenSlot(m_aSpiritBosses, 1, &m_aSpiritBosses[m_nNextSpiritBoss], m_nNextSpiritBoss);

    if (nSlot != -1)
    {
        int nResult = m_aSpiritBosses[nSlot].Spawn(nType, vPosition, vTarget, fSpeed, 1.0f, nPowerUp);
        Vector vBallPosition = vPosition;

        for (int nBall = 0; nBall < MG_SPIRITBOSS_BALLS; nBall++)
        {
            m_aSpiritBossBalls[nBall].Spawn("MG_096_SpirBall", vBallPosition, 0.0f, MGSPIRITBALL_HITPOINTS, MGSPIRITBALL_HITDAMAGE,
                                            MG_TEAM_ENEMY);
            m_aSpiritBosses[nSlot].m_apBalls[nBall] = &m_aSpiritBossBalls[nBall];
            m_aSpiritBossBalls[nBall].m_pBoss = &m_aSpiritBosses[nSlot];
        }

        return nResult;
    }

    return 0;
}

// PC 0x0068FA50
int CMGObjManager::AddTurret(int nType, Vector& vPosition, float fSpeed, float fYaw)
{
    int nSlot = FindOpenSlot(m_aTurrets, 30, &m_aTurrets[m_nNextTurret], m_nNextTurret);

    if (nSlot != -1)
    {
        return m_aTurrets[nSlot].Spawn(nType, vPosition, fSpeed, fYaw);
    }

    return 0;
}

// PC 0x0068FAD0
int CMGObjManager::AddPowerUp(char* sModel, Vector& vPosition, unsigned int nType)
{
    int nSlot = FindOpenSlot(m_aPowerUps, 10, &m_aPowerUps[m_nNextPowerUp], m_nNextPowerUp);

    if (nSlot != -1)
    {
        return m_aPowerUps[nSlot].Spawn(sModel, vPosition, nType);
    }

    return 0;
}

// PC 0x00690F10
CMGProjectile* CMGObjManager::AddWeapon(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    CMGProjectile* pProjectile;

    switch (m_pWeaponParams[nWeapon].m_nType)
    {
    case MG_WEAPONTYPE_AIRROCKET:
    case MG_WEAPONTYPE_STRAIGHTROCKET:
        pProjectile = AddAirRocket(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_GROUNDROCKET:
        pProjectile = AddGroundRocket(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_BOMB:
        pProjectile = AddBomb(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_FLAK:
        pProjectile = AddFlak(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_MINE:
        pProjectile = AddMine(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_BARREL:
        pProjectile = AddBarrel(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_HOMING:
        pProjectile = AddHoming(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_TRACKING:
        pProjectile = AddTrackingProjectile(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_DAMAGEOVERTIME:
        pProjectile = AddDamageOverTime(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_FREEZE:
        pProjectile = AddFreeze(nWeapon, vPosition, nTeam, eElement);
        break;

    case MG_WEAPONTYPE_HEALTHDRAIN:
        HealthDrain(g_pMiniGame->m_pHealthDrainShip, nWeapon);
        g_pMiniGame->m_pHealthDrainShip = NULL;
        pProjectile = NULL;
        break;

    default:
        pProjectile = NULL;
        break;
    }

    if (pProjectile != NULL)
    {
        pProjectile->m_pParams = &m_pWeaponParams[nWeapon];
    }

    return pProjectile;
}

// PC 0x0068FB40
CMGProjectile* CMGObjManager::AddAirRocket(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon == MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aAirRockets, 70, &m_aAirRockets[m_nNextAirRocket], m_nNextAirRocket);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGAirRocket* pProjectile = &m_aAirRockets[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

    return pProjectile;
}

// PC 0x0068FDA0
CMGProjectile* CMGObjManager::AddGroundRocket(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon <= MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aGroundRockets, 70, &m_aGroundRockets[m_nNextGroundRocket], m_nNextGroundRocket);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGGroundRocket* pProjectile = &m_aGroundRockets[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

    return pProjectile;
}

// PC 0x0068FE70
CMGProjectile* CMGObjManager::AddBomb(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon <= MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aBombs, 10, &m_aBombs[m_nNextBomb], m_nNextBomb);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGBomb* pProjectile = &m_aBombs[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

    return pProjectile;
}

// PC 0x0068FF40
CMGProjectile* CMGObjManager::AddFlak(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon <= MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aFlaks, 50, &m_aFlaks[m_nNextFlak], m_nNextFlak);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGFlak* pProjectile = &m_aFlaks[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

    return pProjectile;
}

// PC 0x00690010
CMGProjectile* CMGObjManager::AddMine(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon <= MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aMines, 30, &m_aMines[m_nNextMine], m_nNextMine);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGMine* pProjectile = &m_aMines[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);
    pProjectile->m_pParams = &m_pWeaponParams[nWeapon];

    return pProjectile;
}

// PC 0x006900E0
CMGProjectile* CMGObjManager::AddBarrel(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon <= MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aBarrels, 20, &m_aBarrels[m_nNextBarrel], m_nNextBarrel);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGBarrel* pProjectile = &m_aBarrels[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

    return pProjectile;
}

// PC 0x0068FC10
CMGProjectile* CMGObjManager::AddHoming(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon == MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aHomingProjectiles, 50, &m_aHomingProjectiles[m_nNextHomingProjectile], m_nNextHomingProjectile);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGHomingProjectile* pProjectile = &m_aHomingProjectiles[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

    return pProjectile;
}

// PC 0x0068FCD0
CMGProjectile* CMGObjManager::AddTrackingProjectile(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon == MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aTrackingProjectiles, 30, &m_aTrackingProjectiles[m_nNextTrackingProjectile], m_nNextTrackingProjectile);

    if (nSlot == -1)
    {
        return NULL;
    }

    CMGTrackingProjectile* pProjectile = &m_aTrackingProjectiles[nSlot];

    pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
    pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
    pProjectile->Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

    return pProjectile;
}

// PC 0x006902A0
CMGProjectile* CMGObjManager::AddDamageOverTime(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (nWeapon == MGWEAPON_NONE || nWeapon >= m_nNumWeaponParams)
    {
        return NULL;
    }

    int nSlot = FindOpenSlot(m_aDamageOverTimes, 5, &m_aDamageOverTimes[m_nNextDamageOverTime], m_nNextDamageOverTime);

    if (nSlot != -1)
    {
        if (m_pWeaponParams[nWeapon].m_nPositionType == 1)
        {
            vPosition = CMGTimeLine::GeneratePosition(MGPOSITION_INSIDE_CENTER, 0.0f);
        }

        CMGDamageOverTimeAttack* pProjectile = &m_aDamageOverTimes[nSlot];

        pProjectile->m_sFireSound = m_pWeaponParams[nWeapon].m_sFireSound.CStr();
        pProjectile->m_sDeathSound = m_pWeaponParams[nWeapon].m_sDeathSound.CStr();
        m_aDamageOverTimes[nSlot].Spawn(&m_pWeaponParams[nWeapon], vPosition, nTeam, eElement);

        return pProjectile;
    }

    return NULL;
}

// PC 0x0068E320
CMGProjectile* CMGObjManager::AddFreeze(int nWeapon, Vector& vPosition, int nTeam, CMGElement eElement)
{
    if (!g_pMiniGame->m_bFrozen)
    {
        g_pMiniGame->SetFreezeDuration(m_pWeaponParams[nWeapon].m_fDuration);
        g_pExoSound->Play3DOneShotCue(m_pWeaponParams[nWeapon].m_sFireSound, vPosition, SOUND_CUE_DEFAULT_FLAGS);
    }

    return NULL;
}

// PC 0x00690AB0
void CMGObjManager::HealthDrain(CMGPlayerShip* pShip, int nWeapon)
{
    CMGEnemy* pEnemy = GetFirstEnemy();
    int nNumHit = 0;
    int nProjectile = (int)m_pWeaponParams[nWeapon].m_fDuration;

    do
    {
        if (pEnemy->IsAlive() && pEnemy->IsOnScreen() && pEnemy->m_lstPrimWeapHooks.GetSize() > 0)
        {
            pEnemy->FireWeaponAt(nProjectile, pShip);
            pEnemy->TakeDamage(m_pWeaponParams[nWeapon].m_nHitDamage);
            nNumHit++;
        }

        pEnemy = GetNextEnemy();
    } while (pEnemy != NULL);

    pShip->TakeDamage(-(nNumHit * m_pWeaponParams[nWeapon].m_nHitDamage));
    g_pExoSound->Play3DOneShotCue(m_pWeaponParams[nWeapon].m_sFireSound, pShip->GetPosition(), SOUND_CUE_DEFAULT_FLAGS);
}

// PC 0x006901B0
int CMGObjManager::AddShockWave(Vector& vPosition, int nTeam, CMGElement eElement)
{
    int nSlot = FindOpenSlot(m_aShockWaves, 20, &m_aShockWaves[m_nNextShockWave], m_nNextShockWave);

    if (nSlot != -1)
    {
        return m_aShockWaves[nSlot].Spawn(&m_pWeaponParams[MGWEAPON_SHOCKWAVE], vPosition, nTeam, eElement);
    }

    return 0;
}

// PC 0x00690230
int CMGObjManager::AddExplosion(char* sModel, Vector& vPosition, CMGObject* pOwner)
{
    int nSlot = FindOpenSlot(m_aExplosions, 20, &m_aExplosions[m_nNextExplosion], m_nNextExplosion);

    if (nSlot != -1)
    {
        return m_aExplosions[nSlot].Spawn(sModel, vPosition, pOwner);
    }

    return 0;
}

// PC 0x00691630
void CMGObjManager::Update(float fDeltaTime)
{
    ResolveCollisions();

    CMGEnemy::m_MinSkill = rand() / (float)RAND_MAX;
    m_nNumActiveEnemies = 0;

    m_nNumActiveEnemies += UpdateArray(m_aKamikazes, 30, fDeltaTime);
    m_nNumActiveEnemies += UpdateArray(m_aWaypointEnemies, 30, fDeltaTime);
    UpdateArray(m_aAirRockets, 70, fDeltaTime);
    UpdateArray(m_aGroundRockets, 70, fDeltaTime);
    m_nNumActiveEnemies += UpdateArray(m_aTurrets, 30, fDeltaTime);
    UpdateArray(m_aBombs, 10, fDeltaTime);
    UpdateArray(m_aFlaks, 50, fDeltaTime);
    UpdateArray(m_aPowerUps, 10, fDeltaTime);
    UpdateArray(m_aMines, 30, fDeltaTime);
    UpdateArray(m_aBarrels, 20, fDeltaTime);
    UpdateArray(m_aShockWaves, 20, fDeltaTime);
    UpdateArray(m_aHomingProjectiles, 50, fDeltaTime);
    UpdateArray(m_aTrackingProjectiles, 30, fDeltaTime);
    UpdateArray(m_aDamageOverTimes, 5, fDeltaTime);
    m_nNumActiveEnemies += UpdateArray(m_aEndBosses, 3, fDeltaTime);
    m_nNumActiveEnemies += UpdateArray(m_aSpiritBossBalls, 5, fDeltaTime);
    m_nNumActiveEnemies += UpdateArray(m_aSpiritBosses, 1, fDeltaTime);
    UpdateArray(m_aExplosions, 20, fDeltaTime);
}

// PC 0x006910D0
void CMGObjManager::ResolveCollisions()
{
    int nObject;
    CMGEnemy* pEnemy;

    for (nObject = 0; nObject < 70; nObject++)
    {
        if (m_aAirRockets[nObject].IsAlive())
        {
            if (m_aAirRockets[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                CollideEnemies(&m_aAirRockets[nObject], false);
            }
            else
            {
                CollidePlayers(&m_aAirRockets[nObject]);

                pEnemy = GetFirstEnemy();

                do
                {
                    if (pEnemy->IsAlive() && pEnemy->m_pParams->m_nAllegiancePoints < 0)
                    {
                        CollideEnemies(&m_aAirRockets[nObject], true);
                    }

                    pEnemy = GetNextEnemy();
                } while (pEnemy != NULL);
            }
        }
    }

    for (nObject = 0; nObject < 50; nObject++)
    {
        if (m_aHomingProjectiles[nObject].IsAlive())
        {
            if (m_aHomingProjectiles[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                CollideEnemies(&m_aHomingProjectiles[nObject], false);
            }
            else
            {
                CollidePlayers(&m_aHomingProjectiles[nObject]);

                pEnemy = GetFirstEnemy();

                do
                {
                    if (pEnemy->IsAlive() && pEnemy->m_pParams->m_nAllegiancePoints < 0)
                    {
                        CollideEnemies(&m_aHomingProjectiles[nObject], true);
                    }

                    pEnemy = GetNextEnemy();
                } while (pEnemy != NULL);
            }
        }
    }

    for (nObject = 0; nObject < 30; nObject++)
    {
        if (m_aTrackingProjectiles[nObject].IsAlive())
        {
            if (m_aTrackingProjectiles[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                if (m_aTrackingProjectiles[nObject].m_nState != MGOBJECT_STATE_INACTIVE)
                {
                    CollideEnemies(&m_aTrackingProjectiles[nObject], false);
                }
            }
            else
            {
                CollidePlayers(&m_aTrackingProjectiles[nObject]);

                pEnemy = GetFirstEnemy();

                do
                {
                    if (pEnemy->IsAlive() && pEnemy->m_pParams->m_nAllegiancePoints < 0)
                    {
                        CollideEnemies(&m_aTrackingProjectiles[nObject], true);
                    }

                    pEnemy = GetNextEnemy();
                } while (pEnemy != NULL);
            }
        }
    }

    for (nObject = 0; nObject < 70; nObject++)
    {
        if (m_aGroundRockets[nObject].IsAlive())
        {
            if (m_aGroundRockets[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                CollideEnemies(&m_aGroundRockets[nObject], false);
            }
            else
            {
                CollidePlayers(&m_aGroundRockets[nObject]);
            }
        }
    }

    for (nObject = 0; nObject < 10; nObject++)
    {
        if (m_aBombs[nObject].IsAlive())
        {
            if (m_aBombs[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                CollideEnemies(&m_aBombs[nObject], false);
            }
            else
            {
                CollidePlayers(&m_aBombs[nObject]);
            }
        }
    }

    for (nObject = 0; nObject < 50; nObject++)
    {
        if (m_aFlaks[nObject].IsAlive())
        {
            if (m_aFlaks[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                CollideEnemies(&m_aFlaks[nObject], false);
            }
            else
            {
                CollidePlayers(&m_aFlaks[nObject]);

                pEnemy = GetFirstEnemy();

                do
                {
                    if (pEnemy->IsAlive() && pEnemy->m_pParams->m_nAllegiancePoints < 0)
                    {
                        CollideEnemies(&m_aFlaks[nObject], false);
                    }

                    pEnemy = GetNextEnemy();
                } while (pEnemy != NULL);
            }
        }
    }

    for (nObject = 0; nObject < 30; nObject++)
    {
        if (m_aMines[nObject].IsAlive())
        {
            if (m_aMines[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                CollideEnemies(&m_aMines[nObject], false);
            }
            else
            {
                CollidePlayers(&m_aMines[nObject]);
            }
        }
    }

    for (nObject = 0; nObject < 20; nObject++)
    {
        if (m_aBarrels[nObject].IsAlive())
        {
            if (m_aBarrels[nObject].m_nTeam == MG_TEAM_PLAYER)
            {
                CollideEnemies(&m_aBarrels[nObject], false);
            }
            else
            {
                CollidePlayers(&m_aBarrels[nObject]);
            }
        }
    }

    for (nObject = 0; nObject < 20; nObject++)
    {
        if (m_aShockWaves[nObject].IsAlive())
        {
            CollidePlayersShockWave(&m_aShockWaves[nObject]);
        }
    }

    pEnemy = GetFirstEnemy();

    do
    {
        if (pEnemy->IsAlive() && pEnemy->m_pParams->m_nAllegiancePoints >= 0)
        {
            CollidePlayers(pEnemy);
        }

        pEnemy = GetNextEnemy();
    } while (pEnemy != NULL);

    pEnemy = GetFirstEnemy();

    do
    {
        if (pEnemy->IsAlive() && pEnemy->m_pParams->m_nAllegiancePoints < 0)
        {
            CollideEnemies(pEnemy, false);
        }

        pEnemy = GetNextEnemy();
    } while (pEnemy != NULL);

    for (nObject = 0; nObject < 10; nObject++)
    {
        if (m_aPowerUps[nObject].IsAlive())
        {
            for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++)
            {
                if (m_aPowerUps[nObject].IsAlive())
                {
                    CMGMosquitoShip* pShips = g_pMiniGame->m_pPlayerShips;
                    if (pShips[nPlayer].InRange(&m_aPowerUps[nObject]) && g_pMiniGame->CollidePlayer(&m_aPowerUps[nObject], nPlayer))
                    {
                        g_pMiniGame->m_pPlayerShips[nPlayer].PowerUp(m_aPowerUps[nObject].m_nType);
                        m_aPowerUps[nObject].TakeDamage(MG_DESTROY_DAMAGE);
                    }
                }
            }
        }
    }
}

// PC 0x0068E390
int CMGObjManager::UpdateArray(CMGObject* pFirst, int nCount, float fDeltaTime)
{
    CMGObject* pObject = pFirst;
    int nNumAlive = 0;

    for (int nObject = 0; nObject < nCount; nObject++)
    {
        if (pObject->IsAlive() && pObject->m_nState != MGOBJECT_STATE_DYING)
        {
            pObject->Update(fDeltaTime);
            nNumAlive++;
        }

        pObject = pObject->GetNext();
    }

    return nNumAlive;
}

// PC 0x006903C0
void CMGObjManager::CollideEnemies(CMGObject* pObject, bool bAllies)
{
    CMGEnemy* pEnemy = GetFirstEnemy();

    do
    {
        if (pEnemy->IsAlive() && ((bAllies && pEnemy->m_pParams->m_nAllegiancePoints < 0) ||
                                   (!bAllies && pEnemy->m_pParams->m_nAllegiancePoints >= 0)) &&
            pObject->Collides(pEnemy))
        {
            pEnemy->m_pAttacker = pObject;

            if (DoDamage(pObject, pEnemy))
            {
                if (pObject->IsPlayerShip())
                {
                    ((CMGPlayerShip*)pObject)->AddScorePoints(pEnemy->m_pParams->m_nScorePoints);
                }
                else if (pObject->IsProjectile())
                {
                    CMGObject* pOwner = ((CMGProjectile*)pObject)->m_pOwner;

                    if (pOwner != NULL && pOwner->IsPlayerShip())
                    {
                        ((CMGPlayerShip*)pOwner)->AddScorePoints(pEnemy->m_pParams->m_nScorePoints);
                    }
                }
            }

            if (DoDamage(pEnemy, pObject))
            {
                return;
            }

            pEnemy->m_pAttacker = NULL;
        }

        pEnemy = GetNextEnemy();
    } while (pEnemy != NULL);

    for (int nObject = 0; nObject < 30; nObject++)
    {
        if (m_aMines[nObject].IsAlive() && m_aMines[nObject].m_nTeam != MG_TEAM_PLAYER && pObject->Collides(&m_aMines[nObject]))
        {
            if (DoDamage(pObject, &m_aMines[nObject]))
            {
                if (pObject->IsPlayerShip())
                {
                    ((CMGPlayerShip*)pObject)->AddScorePoints(m_aMines[nObject].m_pParams->m_nScorePoints);
                }
                else if (pObject->IsProjectile())
                {
                    CMGObject* pOwner = ((CMGProjectile*)pObject)->m_pOwner;

                    if (pOwner->IsPlayerShip())
                    {
                        ((CMGPlayerShip*)pOwner)->AddScorePoints(m_aMines[nObject].m_pParams->m_nScorePoints);
                    }
                }
            }

            if (DoDamage(&m_aMines[nObject], pObject))
            {
                return;
            }
        }
    }

    for (int nObject = 0; nObject < 20; nObject++)
    {
        if (m_aBarrels[nObject].IsAlive() && m_aBarrels[nObject].m_nTeam != MG_TEAM_PLAYER && pObject->Collides(&m_aBarrels[nObject]))
        {
            if (DoDamage(pObject, &m_aBarrels[nObject]))
            {
                if (pObject->IsPlayerShip())
                {
                    ((CMGPlayerShip*)pObject)->AddScorePoints(m_aBarrels[nObject].m_pParams->m_nScorePoints);
                }
                else if (pObject->IsProjectile())
                {
                    CMGObject* pOwner = ((CMGProjectile*)pObject)->m_pOwner;

                    if (pOwner->IsPlayerShip())
                    {
                        ((CMGPlayerShip*)pOwner)->AddScorePoints(m_aBarrels[nObject].m_pParams->m_nScorePoints);
                    }
                }
            }

            if (DoDamage(&m_aBarrels[nObject], pObject))
            {
                return;
            }
        }
    }

    for (int nObject = 0; nObject < 30; nObject++)
    {
        if (m_aTrackingProjectiles[nObject].IsAlive() && m_aTrackingProjectiles[nObject].m_nTeam != MG_TEAM_PLAYER && pObject->Collides(&m_aTrackingProjectiles[nObject]))
        {
            if (DoDamage(pObject, &m_aTrackingProjectiles[nObject]))
            {
                if (pObject->IsPlayerShip())
                {
                    ((CMGPlayerShip*)pObject)->AddScorePoints(m_aTrackingProjectiles[nObject].m_pParams->m_nScorePoints);
                }
                else if (pObject->IsProjectile())
                {
                    CMGObject* pOwner = ((CMGProjectile*)pObject)->m_pOwner;

                    if (pOwner->IsPlayerShip())
                    {
                        ((CMGPlayerShip*)pOwner)->AddScorePoints(m_aTrackingProjectiles[nObject].m_pParams->m_nScorePoints);
                    }
                }
            }

            if (DoDamage(&m_aTrackingProjectiles[nObject], pObject))
            {
                return;
            }
        }
    }

    for (int nObject = 0; nObject < 50; nObject++)
    {
        if (m_aHomingProjectiles[nObject].IsAlive() && m_aHomingProjectiles[nObject].m_nTeam != MG_TEAM_PLAYER && pObject->Collides(&m_aHomingProjectiles[nObject]))
        {
            if (DoDamage(pObject, &m_aHomingProjectiles[nObject]))
            {
                if (pObject->IsPlayerShip())
                {
                    ((CMGPlayerShip*)pObject)->AddScorePoints(m_aHomingProjectiles[nObject].m_pParams->m_nScorePoints);
                }
                else if (pObject->IsProjectile())
                {
                    CMGObject* pOwner = ((CMGProjectile*)pObject)->m_pOwner;

                    if (pOwner->IsPlayerShip())
                    {
                        ((CMGPlayerShip*)pOwner)->AddScorePoints(m_aHomingProjectiles[nObject].m_pParams->m_nScorePoints);
                    }
                }
            }

            if (DoDamage(&m_aHomingProjectiles[nObject], pObject))
            {
                return;
            }
        }
    }
}

// PC 0x00690880
void CMGObjManager::CollidePlayers(CMGObject* pObject)
{
    for (int nObject = 0; nObject < 30; nObject++)
    {
        if (m_aTrackingProjectiles[nObject].IsAlive() && m_aTrackingProjectiles[nObject].m_nTeam == MG_TEAM_PLAYER &&
            pObject->m_pCdTree->AttackViciously(*m_aTrackingProjectiles[nObject].m_pCdTree, 0.0f))
        {
            DoDamage(pObject, &m_aTrackingProjectiles[nObject]);

            if (DoDamage(&m_aTrackingProjectiles[nObject], pObject))
            {
                return;
            }
        }
    }

    for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++)
    {
        CMGPlayerShip* pShip = &g_pMiniGame->m_pPlayerShips[nPlayer];

        if (!pShip->IsInvulnerable() && pShip->m_nState == MGOBJECT_STATE_ACTIVE && pObject->IsAlive() &&
            g_pMiniGame->CollidePlayer(pObject, nPlayer))
        {
            DoDamage(pObject, pShip);

            if (DoDamage(pShip, pObject))
            {
                return;
            }
        }
    }
}

// PC 0x0068E4C0
CMGEnemy* CMGObjManager::GetFirstEnemy()
{
    m_pEnemyArray = m_aKamikazes;
    m_nEnemyIndex = 0;
    m_nEnemyCount = 30;
    m_pCurrentEnemy = m_pEnemyArray;

    return m_pCurrentEnemy;
}

// PC 0x0068E4F0
CMGEnemy* CMGObjManager::GetNextEnemy()
{
    m_nEnemyIndex++;

    if (m_nEnemyIndex < m_nEnemyCount)
    {
        m_pCurrentEnemy = (CMGEnemy*)m_pCurrentEnemy->GetNext();
    }
    else
    {
        m_nEnemyIndex = 0;

        if (m_pEnemyArray == m_aKamikazes)
        {
            m_pEnemyArray = m_aWaypointEnemies;
            m_nEnemyCount = 30;
            m_pCurrentEnemy = m_pEnemyArray;

            return m_pCurrentEnemy;
        }
        else if (m_pEnemyArray == m_aWaypointEnemies)
        {
            m_pEnemyArray = m_aTurrets;
            m_nEnemyCount = 30;
            m_pCurrentEnemy = m_pEnemyArray;

            return m_pCurrentEnemy;
        }
        else if (m_pEnemyArray == m_aTurrets)
        {
            m_pEnemyArray = m_aEndBosses;
            m_nEnemyCount = 3;
            m_pCurrentEnemy = m_pEnemyArray;

            return m_pCurrentEnemy;
        }
        else if (m_pEnemyArray == m_aEndBosses)
        {
            m_pEnemyArray = m_aSpiritBosses;
            m_nEnemyCount = 1;
            m_pCurrentEnemy = m_pEnemyArray;

            return m_pCurrentEnemy;
        }
        else if (m_pEnemyArray == m_aSpiritBosses)
        {
            m_pEnemyArray = m_aSpiritBossBalls;
            m_nEnemyCount = 5;
            m_pCurrentEnemy = m_pEnemyArray;

            return m_pCurrentEnemy;
        }
        else
        {
            m_pEnemyArray = NULL;
            m_pCurrentEnemy = NULL;
            m_nEnemyCount = 0;

            return NULL;
        }
    }

    return m_pCurrentEnemy;
}

// PC 0x006909F0
void CMGObjManager::CollidePlayersShockWave(CMGShockWave* pShockWave)
{
    for (int nPlayer = 0; nPlayer < g_pMiniGame->m_nNumPlayers; nPlayer++)
    {
        CMGPlayerShip* pShip = &g_pMiniGame->m_pPlayerShips[nPlayer];

        if (!pShip->IsInvulnerable() && pShip->m_nState == MGOBJECT_STATE_ACTIVE && pShockWave->IsAlive() && !pShockWave->m_bHitPlayer)
        {
            Vector vPosition = pShockWave->GetPosition();

            if (pShip->m_pCdTree->AttackSphereViciously(vPosition, pShockWave->m_fScale))
            {
                DoDamage(pShockWave, pShip);
                pShockWave->m_bHitPlayer = true;
            }
        }
    }
}

// PC 0x0068E470
bool CMGObjManager::DoDamage(CMGObject* pAttacker, CMGObject* pTarget)
{
    int nDamage = pAttacker->m_nHitDamage;
    bool bDestroyed = pTarget->TakeDamage(nDamage);

    if (bDestroyed && pTarget->IsPlayerShip() && ((CMGPlayerShip*)pTarget)->GetLives() <= 0)
    {
        g_pMiniGame->StopGracefully();
    }

    return bDestroyed;
}

// PC 0x0068E610
void CMGObjManager::DamageAll(int nDamage, bool bEverything)
{
    int nObject;

    if (bEverything)
    {
        for (nObject = 0; nObject < 70; nObject++)
        {
            if (m_aAirRockets[nObject].IsAlive())
            {
                m_aAirRockets[nObject].TakeDamage(nDamage);
            }

            if (m_aGroundRockets[nObject].IsAlive())
            {
                m_aGroundRockets[nObject].TakeDamage(nDamage);
            }
        }

        for (nObject = 0; nObject < 10; nObject++)
        {
            if (m_aBombs[nObject].IsAlive())
            {
                m_aBombs[nObject].TakeDamage(nDamage);
            }
        }

        for (nObject = 0; nObject < 50; nObject++)
        {
            if (m_aFlaks[nObject].IsAlive())
            {
                m_aFlaks[nObject].TakeDamage(nDamage);
            }
        }
    }

    for (nObject = 0; nObject < 30; nObject++)
    {
        if (m_aMines[nObject].IsAlive())
        {
            m_aMines[nObject].TakeDamage(nDamage);
        }
    }

    for (nObject = 0; nObject < 20; nObject++)
    {
        if (m_aBarrels[nObject].IsAlive())
        {
            m_aBarrels[nObject].TakeDamage(nDamage);
        }
    }

    CMGEnemy* pEnemy = GetFirstEnemy();

    do
    {
        if (pEnemy->IsAlive() && (pEnemy->IsOnScreen() || bEverything) && pEnemy->m_nTeam != MG_TEAM_PLAYER)
        {
            pEnemy->TakeDamage(nDamage);
        }

        pEnemy = GetNextEnemy();
    } while (pEnemy != NULL);

    for (nObject = 0; nObject < 10; nObject++)
    {
        if (m_aPowerUps[nObject].IsAlive())
        {
            m_aPowerUps[nObject].TakeDamage(nDamage);
        }
    }
}
