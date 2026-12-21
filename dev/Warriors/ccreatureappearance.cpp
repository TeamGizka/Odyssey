///////////////////////////////////////////////////////////////////////////////
//  ccreatureappearance.cpp
//
//  The appearance of a creature: models, skeleton and shadows.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "ccreatureappearance.h"
#include "canimbase.h"
#include "canimbasehead.h"
#include "cappbase.h"
#include "ccrusteffect.h"
#include "cgameobject.h"
#include "crules.h"

// The row of an appearance that was not set yet
#define APPEARANCE_NONE     0xFFFF

// The heights of a creature: a model without a head bone counts as this tall
#define DEFAULT_CREATURE_HEIGHT     1.5f

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00450250
CCreatureAppearance::CCreatureAppearance(CAnimBaseHead* pAnimBase)
{
    EXOWARNING(pAnimBase != NULL, "CCreatureAppearance(): pAnimBase is NULL!");
    m_nAppearance = APPEARANCE_NONE;
    m_nHeadAppearance = APPEARANCE_NONE;
    m_fAnimationScale = 1.0f;
    m_fVisualEffectScale = 1.0f;
    m_nReserved12 = 0;
    m_fRunAcceleration = 0.0f;
    m_fReserved56 = 0.0f;
    m_fReserved60 = 0.0f;
    m_fRunSpeed = 0.0f;
    m_nSpinRate = 0;
    m_nAnimModFlags = 0;
    m_nAnimGroupsBlocked = 0;
    m_nSkeletonRow = 0;
    m_bCanSkipBlock = FALSE;
    m_bFullShadows = TRUE;
    m_bKnockbackValid = 1;
    m_pAnimBase = pAnimBase;
    m_nSpawnCrust = -1;
}

// PC 0x00450310
int CCreatureAppearance::EnableHalfShadows()
{
    if (m_bFullShadows)
    {
        m_bFullShadows = FALSE;
        Gob* pModel = m_pAnimBase->GetModel(255);
        if (!pModel)
        {
            return FALSE;
        }
        pModel->TurnOnHalfShadows();
    }
    return TRUE;
}

// PC 0x00450340
int CCreatureAppearance::EnableFullShadows()
{
    if (m_bFullShadows != TRUE)
    {
        m_bFullShadows = TRUE;
        Gob* pModel = m_pAnimBase->GetModel(255);
        if (!pModel)
        {
            return FALSE;
        }
        pModel->TurnOnFullShadows();
    }
    return TRUE;
}

// PC 0x00450370
CAurObject* CCreatureAppearance::GetCameraFollowPart()
{
    CAurObject* pModel = m_pAnimBase->GetModel(255);
    CAurPart* pPart = pModel->GetPart("CAMERAHOOK");
    if (pPart)
    {
        return pPart->GetAurObject();
    }
    return pModel;
}

// PC 0x004503A0
float CCreatureAppearance::GetHeight()
{
    if (m_pAnimBase)
    {
        Vector vPosition(0.0f, 0.0f, 0.0f);
        Quaternion qOrientation;
        Gob* pModel = m_pAnimBase->GetModel(255);
        if (pModel)
        {
            pModel->GetPartPosition("HeadBone", &vPosition, &qOrientation);
            if (vPosition.m_fZ == 0.0f)
            {
                return DEFAULT_CREATURE_HEIGHT;
            }
            return vPosition.m_fZ - m_pAnimBase->GetPosition().m_fZ;
        }
    }
    return 0.0f;
}

// PC 0x00450450
void CCreatureAppearance::SetSkeletonType(const CExoString& sSkeleton)
{
    if (sSkeleton.LowerCase() == "human")
    {
        m_nSkeletonType = SKELETON_TYPE_HUMAN;
        return;
    }
    if (sSkeleton.LowerCase() == "golem")
    {
        m_nSkeletonType = SKELETON_TYPE_GOLEM;
        return;
    }
    if (sSkeleton.LowerCase() == "rat")
    {
        m_nSkeletonType = SKELETON_TYPE_RAT;
        return;
    }
    if (sSkeleton.LowerCase() == "toad")
    {
        m_nSkeletonType = SKELETON_TYPE_TOAD;
        return;
    }
    if (sSkeleton.LowerCase() == "elephant")
    {
        m_nSkeletonType = SKELETON_TYPE_ELEPHANT;
        return;
    }
    if (sSkeleton.LowerCase() == "bull")
    {
        m_nSkeletonType = SKELETON_TYPE_BULL;
        return;
    }
    if (sSkeleton.LowerCase() == "horse")
    {
        m_nSkeletonType = SKELETON_TYPE_HORSE;
        return;
    }
    if (sSkeleton.LowerCase() == "fox")
    {
        m_nSkeletonType = SKELETON_TYPE_FOX;
        return;
    }
    BOOL bDweller = sSkeleton.LowerCase() == "dweller";
    m_nSkeletonType = bDweller ? SKELETON_TYPE_DWELLER : SKELETON_TYPE_NONE;
}

// PC 0x00450740
BOOL CCreatureAppearance::CreateSpawnCrust(int nAppearance)
{
    int nSpawnCrust = -1;
    C2DA* pAppearanceTable = g_pRules->Get2DArrays()->GetAppearanceTable();
    if (pAppearanceTable && m_pAnimBase)
    {
        if (!pAppearanceTable->GetINTEntry(nAppearance, "SpawnCrust", &nSpawnCrust))
        {
            return FALSE;
        }
        if (m_nSpawnCrust == nSpawnCrust)
        {
            return TRUE;
        }
        CCrustEffect::Finish(m_pAnimBase->m_oidOwner, m_nSpawnCrust, FALSE);
        m_nSpawnCrust = nSpawnCrust;
        if (CCrustEffect::Create(m_nSpawnCrust, m_pAnimBase->m_oidOwner, EFFECT_LOD_NEVER, -2, TRUE, TRUE, TRUE))
        {
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x00450880
int CCreatureAppearance::InitShadowSets(int nAppearance)
{
    Gob* pModel = m_pAnimBase->GetModel(255);
    if (!pModel)
    {
        return FALSE;
    }
    CExoString sShadowModel;
    C2DA* pAppearanceTable = g_pRules->Get2DArrays()->GetAppearanceTable();
    if (!pAppearanceTable)
    {
        return FALSE;
    }
    if (!pAppearanceTable->GetFLOATEntry(nAppearance, "ShadowScale", &m_fVisualEffectScale))
    {
        m_fVisualEffectScale = 1.0f;
    }
    pAppearanceTable->GetCExoStringEntry(nAppearance, "ShadowModel", &sShadowModel);
    m_cSkeleton = sShadowModel;
    if (m_cSkeleton.IsValid())
    {
        pModel->GraftShadowModel(sShadowModel.CStr());
    }
    return EnableFullShadows();
}

// PC 0x00451670
float CCreatureAppearance::GetHeadHeightOffset()
{
    Gob* pModel = m_pAnimBase->GetModel(255);
    if (pModel)
    {
        if (pModel->GetPart("CAMERAHOOK"))
        {
            Vector vPosition(0.0f, 0.0f, 0.0f);
            Quaternion qOrientation;
            pModel->GetPartLocalPosition("CAMERAHOOK", &vPosition, &qOrientation);
            return vPosition.m_fZ;
        }
        return GetHeight();
    }
    return 0.0f;
}
