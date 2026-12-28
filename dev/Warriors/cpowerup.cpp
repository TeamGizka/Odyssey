///////////////////////////////////////////////////////////////////////////////
//  cpowerup.cpp
//
//  A power-up lying on the ground, replaced by the ground piles.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "cpowerup.h"
#include "CCreature.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "canimbase.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "crules.h"

#define ITEMS_COLUMN_TABLE          1
#define ITEMS_COLUMN_ROW            2

#define POWERUP_SPAWN_DISTANCE      2.0f

void PowerUpAnimationDone(CAurObject* pObject, char* szEvent, void* pUserData)
{
    ((CPowerUp*)pUserData)->Deactivate();
}

CPowerUp::CPowerUp()
{
    m_sModel = "";
    m_nPowerUpType = (unsigned short)-1;
    m_cResRef = "";
    m_nReserved28 = -1;
    m_nStartDay = 0;
    m_nStartTime = 0;
    m_nDuration = 0;
    m_nDurationType = 0xFF;
    m_nReserved124 = 0;
    m_pAnimBase = NULL;
    m_bActive = FALSE;
    m_bAnimationDone = FALSE;
}

CPowerUp::~CPowerUp()
{
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pAnimBase = NULL;
}

BOOL CPowerUp::Init(unsigned short nPowerUpType, const Vector& vPosition, const Vector& vOrientation)
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
    return TRUE;
}

BOOL CPowerUp::SetPowerUpType(unsigned short nPowerUpType)
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
    return TRUE;
}

void CPowerUp::LoadAnimBase(const CResRef& cResRef, unsigned char nType)
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
}

void CPowerUp::SetAnimationState(unsigned char nState)
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
}

BOOL CPowerUp::SetAnimation(unsigned short nAnimation)
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
    return FALSE;
}

BOOL CPowerUp::Activate()
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
    return TRUE;
}

BOOL CPowerUp::Deactivate()
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
    return TRUE;
}

void CPowerUp::SetPositionFar(const Vector& vPosition)
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
}

void CPowerUp::Update()
{
    EXOWARNING(FALSE, "Use of deprecated function, use a groundpile instead of a powerup");
}

void CPowerUp::PickUp(CCreature* pCreature)
{
    m_bActive = FALSE;
    ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->PlayAnimation("pickedup", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
    pCreature->AcquirePowerUp(m_nPowerUpType, 1);
}

// The console command: puts a power-up beside the player
char* SpawnPowerUp(char* szArguments)
{
    static char szResult[256];
    CExoString sTable;
    int nItem = 0;
    int nPowerUp;

    if (sscanf(szArguments, "%d", &nItem) != 1)
    {
        return "Usage: SpawnPowerUp <ItemId>";
    }
    sscanf(szArguments, "%d", &nItem);
    g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(nItem, ITEMS_COLUMN_TABLE, &sTable);
    if (sTable != "powerups")
    {
        sprintf(szResult, "ItemId: %d IS not of type powerup", nItem);
        return szResult;
    }
    CPowerUp* pPowerUp = new CPowerUp();
    Vector vPosition = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.GetPosition() + Vector(POWERUP_SPAWN_DISTANCE, 0.0f, 0.0f);
    Vector vOrientation = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.GetOrientation();
    g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ROW, &nPowerUp);
    pPowerUp->Init(nPowerUp, vPosition, vOrientation);
    pPowerUp->Activate();
    sprintf(szResult, "Spawning PowerUp at (%.2f, %.2f, %.2f", vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ);
    return szResult;
}
