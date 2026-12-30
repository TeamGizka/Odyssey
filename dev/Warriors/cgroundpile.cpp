///////////////////////////////////////////////////////////////////////////////
//  cgroundpile.cpp
//
//  Items lying on the ground.
///////////////////////////////////////////////////////////////////////////////

#include "cgroundpile.h"
#include "CCreature.h"
#include "cappbase.h"
#include "carea.h"
#include "canimbase.h"
#include "ccampaign.h"
#include "cgameoptions.h"
#include "cmovedata.h"
#include "cmovementsystem.h"
#include "cplayercreature.h"
#include "crules.h"
#include "worldtimer.h"

#define GROUNDPILE_DEFAULT_MODEL    "w_icon_test"
#define GROUNDPILE_GRAVITY_DELAY    5000
#define GROUNDPILE_GRAVITY_SPEED    10.0f

#define ITEMS_COLUMN_TABLE          1
#define ITEMS_COLUMN_ROW            2
#define ITEMS_COLUMN_MODEL          4

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00458560
void GroundPileAnimationDone(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CGroundPile*)pUserData)->Deactivate();
}

BOOL CGroundPile::Deactivate()
{
    m_bAnimationDone = TRUE;
    return TRUE;
}

// PC 0x004581C0
CGroundPile::CGroundPile()
{
    m_sModel = "";
    m_nStartDay = 0;
    m_nStartTime = 0;
    m_nDuration = 0;
    m_pAnimBase = NULL;
    m_nDurationType = 0xFF;
    m_bActive = FALSE;
    m_bAnimationDone = FALSE;
    m_bUseableByNPC = FALSE;
    m_bCombatOnly = FALSE;
    m_fGravityRange = 9.0f;
    m_bCanUseTransformed = TRUE;
}

// PC 0x00458250
CGroundPile::~CGroundPile()
{
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pAnimBase = NULL;
}

// PC 0x00458570
BOOL CGroundPile::Init(CGameObject_Inventory* pInventory, const Vector& vPosition, const Vector& vOrientation)
{
    m_nDurationType = 0;
    m_nDuration = (unsigned int)-1;
    m_bUseableByNPC = FALSE;
    m_bCombatOnly = FALSE;
    pInventory->MoveAllTo(&m_cInventory, FALSE);
    if (m_cInventory.GetNumSlots() > 1)
    {
        m_sModel = GROUNDPILE_DEFAULT_MODEL;
    }
    else
    {
        CExoString sValue;
        CInventorySlot* pSlot = m_cInventory.GetFirst();
        g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(pSlot->GetItemId(), ITEMS_COLUMN_MODEL, &sValue);
        if (sValue != "")
        {
            m_sModel = sValue;
        }
        else
        {
            m_sModel = GROUNDPILE_DEFAULT_MODEL;
        }
        g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(pSlot->GetItemId(), ITEMS_COLUMN_TABLE, &sValue);
        if (sValue == "powerups")
        {
            int nPowerUp;
            g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(pSlot->GetItemId(), ITEMS_COLUMN_ROW, &nPowerUp);
            g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "UseableByNPC", &m_bUseableByNPC);
            g_pRules->Get2DArrays()->GetPowerUpTable()->GetFLOATEntry(nPowerUp, "GravityRange", &m_fGravityRange);
            g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "CanUseTransformed", &m_bCanUseTransformed);
            int nValue = 0;
            g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "DurationType", &nValue);
            m_nDurationType = (unsigned char)nValue;
            g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "Duration", &nValue);
            m_nDuration = nValue;
            g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "UseableByNPC", &nValue);
            m_bUseableByNPC = nValue;
            g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "CombatOnly", &nValue);
            m_bCombatOnly = nValue;
        }
    }
    m_cPositional.SetPosition(vPosition);
    m_cPositional.SetOrientation(vOrientation);
    return TRUE;
}

// PC 0x00458A00
BOOL CGroundPile::Init(int nItem, int nCount, const Vector& vPosition, const Vector& vOrientation, unsigned char nDurationType, unsigned long nDuration)
{
    CExoString sValue;
    m_nDurationType = nDurationType;
    m_nDuration = nDuration;
    m_cInventory.AddItem(nItem, nCount, FALSE);
    g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(nItem, ITEMS_COLUMN_MODEL, &sValue);
    if (sValue == "")
    {
        m_sModel = GROUNDPILE_DEFAULT_MODEL;
    }
    else
    {
        m_sModel = sValue;
    }
    g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(nItem, ITEMS_COLUMN_TABLE, &sValue);
    if (sValue == "powerups")
    {
        int nPowerUp;
        g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ROW, &nPowerUp);
        g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "UseableByNPC", &m_bUseableByNPC);
        g_pRules->Get2DArrays()->GetPowerUpTable()->GetFLOATEntry(nPowerUp, "GravityRange", &m_fGravityRange);
        g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "CanUseTransformed", &m_bCanUseTransformed);
        int nValue = 0;
        g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "DurationType", &nValue);
        m_nDurationType = (unsigned char)nValue;
        g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "Duration", &nValue);
        m_nDuration = nValue;
        g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "UseableByNPC", &nValue);
        m_bUseableByNPC = nValue;
        g_pRules->Get2DArrays()->GetPowerUpTable()->GetINTEntry(nPowerUp, "CombatOnly", &nValue);
        m_bCombatOnly = nValue;
    }
    m_cPositional.SetPosition(vPosition);
    m_cPositional.SetOrientation(vOrientation);
    return TRUE;
}

// PC 0x004582C0
void CGroundPile::LoadAnimBase(const CResRef& cResRef, unsigned char nType)
{
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pAnimBase = new CAnimBasePowerUp();
    if (cResRef.IsValid())
    {
        m_pAnimBase->LoadModel(cResRef, nType);
    }
}

// Dead code: not in the PC executable
void CGroundPile::SetAnimationState(unsigned char nAnimationState)
{
    unsigned short nAnimation;
    switch (nAnimationState)
    {
    case 0:
        nAnimation = 211;
        break;
    case 1:
        nAnimation = 209;
        break;
    case 2:
        nAnimation = 210;
        break;
    case 3:
        nAnimation = 212;
        break;
    default:
        nAnimation = 209;
        break;
    }
    m_nAnimationState = nAnimationState;
    if (m_pAnimBase)
    {
        m_nAnimation = nAnimation;
        m_pAnimBase->SetAnimation(nAnimation, 1.0f, FALSE, 0.0f);
    }
}

// Dead code: not in the PC executable
BOOL CGroundPile::SetAnimation(unsigned short nAnimation)
{
    if (m_pAnimBase)
    {
        m_nAnimation = nAnimation;
        return m_pAnimBase->SetAnimation(nAnimation, 1.0f, FALSE, 0.0f);
    }
    return FALSE;
}

// PC 0x00458E50
BOOL CGroundPile::Activate()
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    CExoString sLabel;
    LoadAnimBase(m_sModel.CStr(), ANIMBASE_MODEL_BODY);
    GetAnimBase()->AttachToScene(pArea->GetScene());
    SetPositionFar(m_cPositional.GetPosition());
    m_cPositional.SetOrientation(m_cPositional.GetOrientation());
    EXOASSERTMSG(m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY), "No model for this ground pile. Missing resource?");
    ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->PlayAnimation("appear", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
    ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->PlayAnimation("default", 1.0f, Gob::ANIMATION_FLAG_QUEUE, 0.0f, -1.0f, NULL);
    pArea->AddGroundPile(this);
    g_pAppBase->GetWorldTimer()->GetWorldTime(&m_nStartDay, &m_nStartTime);
    if (m_nDurationType == GROUNDPILE_DURATION_TEMPORARY)
    {
        g_pAppBase->GetWorldTimer()->AddWorldTimes(m_nStartDay, m_nStartTime, 0, m_nDuration * 1000, &m_nExpireDay, &m_nExpireTime);
    }
    else
    {
        m_nExpireDay = (unsigned long)-1;
        m_nExpireTime = (unsigned long)-1;
    }
    g_pAppBase->GetWorldTimer()->AddWorldTimes(m_nStartDay, m_nStartTime, 0, GROUNDPILE_GRAVITY_DELAY, &m_nGravityDay, &m_nGravityTime);
    m_bActive = TRUE;
    ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->RegisterStringCallBack(GroundPileAnimationDone, "donepickedup", this, 10.0f, TRUE);
    ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->RegisterStringCallBack(GroundPileAnimationDone, "donedisappear", this, 10.0f, TRUE);
    return TRUE;
}

// PC 0x00458370
void CGroundPile::Hide()
{
    m_bActive = FALSE;
    m_pAnimBase->AttachToScene(NULL);
}

// PC 0x00458390
void CGroundPile::UnHide()
{
    m_bActive = TRUE;
    GetAnimBase()->AttachToScene(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene());
}

// PC 0x004583C0
void CGroundPile::SetPositionFar(const Vector& vPosition)
{
    m_cPositional.SetPositionWithHeightCheck(vPosition, g_pAppBase->GetCampaign()->GetActiveArea());
    if (m_pAnimBase)
    {
        Vector vNewPosition = m_cPositional.GetPosition();
        m_pAnimBase->SetPositionFar(vNewPosition);
    }
}

// PC 0x00459070
void CGroundPile::Update()
{
    if (m_bAnimationDone == TRUE)
    {
        g_pAppBase->GetCampaign()->GetActiveArea()->RemoveGroundPile(this);
        delete this;
    }
    else
    {
        unsigned long nDay;
        unsigned long nTime;
        unsigned long nElapsedDay;
        unsigned long nElapsedTime;
        g_pAppBase->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
        g_pAppBase->GetWorldTimer()->SubtractWorldTimes(nDay, nTime, m_nStartDay, m_nStartTime, &nElapsedDay, &nElapsedTime);
        if (m_bActive && m_nExpireDay != (unsigned long)-1 && m_nExpireTime != (unsigned long)-1 && g_pAppBase->GetWorldTimer()->CompareWorldTimes(nDay, nTime, m_nExpireDay, m_nExpireTime) >= 0)
        {
            m_bActive = FALSE;
            ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->PlayAnimation("disappear", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
        }
        else if (m_bActive && m_bCombatOnly && !g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCombatState())
        {
            m_bActive = FALSE;
            ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->PlayAnimation("disappear", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
        }
        else
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            float fDistance = magnitude(pPlayer->m_cPositional.GetPosition() - m_cPositional.GetPosition());
            if (m_bActive && pPlayer->GetPersonalSpace() > fDistance)
            {
                PickUp(pPlayer);
            }
            if (g_pAppBase->GetGameOptions()->GetCombatDifficulty() < GAME_DIFFICULTY_HARD)
            {
                float fGravityRange = m_fGravityRange / (g_pAppBase->GetGameOptions()->GetCombatDifficulty() + 1);
                if (fDistance < fGravityRange && m_bActive && g_pAppBase->GetWorldTimer()->CompareWorldTimes(nDay, nTime, m_nGravityDay, m_nGravityTime) > 0)
                {
                    Vector vDirection = pPlayer->m_cPositional.GetPosition() - m_cPositional.GetPosition();
                    CMoveDataGroundPile cMoveData(this);
                    cMoveData.m_vDesiredPosition = pPlayer->m_cPositional.GetPosition();
                    cMoveData.SetDesiredVelocity(fastnormalize(vDirection) * (GROUNDPILE_GRAVITY_SPEED - fastmag(vDirection)));
                    cMoveData.m_fTime = g_pAppBase->GetFrameTime();
                    cMoveData.m_pArea = pPlayer->GetArea();
                    cMoveData.m_nMoveFlags |= MOVE_FLAG_ALL;
                    CMovementSystem().Move(cMoveData);
                }
            }
        }
    }
}

// PC 0x00458420
void CGroundPile::PickUp(CCreature* pCreature)
{
    if (pCreature && !pCreature->GetStatus(STATUS_STUNNED) && !pCreature->GetStatus(STATUS_KNOCKED_DOWN) && (!pCreature->GetStatus(STATUS_TRANSFORMED) || m_bCanUseTransformed))
    {
        CExoString sLabel;
        m_bActive = FALSE;
        ((CAurObject*)m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))->PlayAnimation("pickedup", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
        for (CInventorySlot* pSlot = m_cInventory.GetFirst(); pSlot; pSlot = m_cInventory.GetNext())
        {
            int nItem = pSlot->GetItemId();
            unsigned short nCount = pSlot->GetCount();
            pCreature->AcquireItem(nItem, nCount, FALSE);
        }
        m_cInventory.RemoveAll();
    }
}
