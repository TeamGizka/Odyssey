///////////////////////////////////////////////////////////////////////////////
//  cprojectile.cpp
//  A projectile in flight: its model and sound, the behaviours that move it
//  to its target, and what happens when it arrives.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdlib.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurscene.h"
#include "../exosound/exosound.h"
#include "../script/script.h"
#include "cprojectile.h"
#include "canimbase.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "CCreature.h"
#include "cgameeffect.h"
#include "crules.h"
#include "cscriptevent.h"
#include "cstatuslist.h"
#include "cstyletreestorage.h"
#include "exoresman.h"
#include "resgff.h"

#define OBJECT_INVALID              0xFFFFFFFF
#define STYLE_NONE                  -1
#define EFFECT_2DA_NONE             -1
#define SOUND_CUE_DEFAULT_FLAGS     -1
#define IMPACT_DISTANCE             0.5f
#define PI                          3.1415927f
#define TWO_PI                      6.2831855f
#define ONE_THIRD                   0.33333334f
#define TEN_DEGREES                 0.17453292f
#define ZOT_START_ANGLE             0.78539819f
#define ZOT_RADIUS_STEP             0.75f
#define ZOT_FREAKY_RADIUS_STEP      0.1f
#define ZOT_MAX_RADIUS              1.0f
#define ZOT_RADIUS_DRIFT_BACK       -5

// Zero to one
#define RANDOM_FRACTION()           (rand() * (1.0f / 32768.0f))

// PC 0x004F5130
void CProjectile::Init()
{
    CGameObject::Init();
    m_nStyle = STYLE_NONE;
    m_bFakeResource = FALSE;
}

// PC 0x004F5150
void CProjectile::SetPositionFar(const Vector& vPosition)
{
    m_cPositional.SetPosition(vPosition);
    if (m_pAnimBase)
    {
        Vector vModelPosition = m_cPositional.GetPosition();
        m_pAnimBase->SetPositionFar(vModelPosition);
    }
}

// PC 0x004F51A0
BOOL CProjectile::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bResult = FALSE;
    if (CGameObject::Load(pRes, pStruct))
    {
        BOOL bSuccess = TRUE;
        m_nSpellId = pRes->ReadFieldDWORD(pStruct, "SpellId", bSuccess, 0);
        m_vDesiredPosition = pRes->ReadFieldVector(pStruct, "DesiredPos", bSuccess, Vector(0.0f, 0.0f, 0.0f));
        m_oidTarget = pRes->ReadFieldDWORD(pStruct, "DesiredTarget", bSuccess, CObjectId::INVALID_ID);
        g_pAppBase->GetCampaign()->DeleteGameObject(m_oidSelf);
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x004F5270
BOOL CProjectile::Save(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bResult = FALSE;
    if (CGameObject::Save(pRes, pStruct))
    {
        if (m_nSpellId)
        {
            pRes->WriteFieldDWORD(pStruct, m_nSpellId, "SpellId");
        }
        if (!equal(m_vDesiredPosition, Vector(0.0f, 0.0f, 0.0f)))
        {
            pRes->WriteFieldVector(pStruct, m_vDesiredPosition, "DesiredPos");
        }
        if (m_oidTarget.m_nId == CObjectId::INVALID_ID)
        {
            bResult = TRUE;
        }
        else
        {
            bResult = pRes->WriteFieldDWORD(pStruct, m_oidTarget.m_nId, "DesiredTarget");
        }
    }
    return bResult;
}

// PC 0x004F5330
void CProjectile::LoadAnimBase(const CResRef& cModel, unsigned char nType)
{
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pAnimBase = new CAnimBaseProjectile();
    if (cModel.IsValid())
    {
        m_pAnimBase->LoadModel(cModel, nType);
    }
}

// PC 0x004F53F0
void CProjectile::SetOrientation(const Vector& vOrientation)
{
    m_cPositional.SetOrientation(vOrientation);
    if (m_pAnimBase)
    {
        m_pAnimBase->SetOrientation(m_cPositional.GetOrientation());
    }
}

// PC 0x004F5450
void CProjectileBehavior::SetCurrentPosition(const Vector& vPosition)
{
    m_vPosition = vPosition;
}

// PC 0x004F5480
float CProjectileBehavior::GetCurrentSpeed(float fFrameTime)
{
    float fSpeed = m_fSpeed;
    CCreature* pOwner = g_pAppBase->GetCampaign()->GetCreature(m_oidOwner);
    if (pOwner && !pOwner->GetStatus(STATUS_HELPLESS))
    {
        return fSpeed * pOwner->m_fTimeFactor * fFrameTime;
    }
    return g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetEnvironmentSpeed() * fSpeed * fFrameTime;
}

// PC 0x004F5650
const CObjectId& CProjectileBehaviorHoming::GetImpactTarget()
{
    return m_oidTarget;
}

// PC 0x004F5660
void CProjectileBehaviorHoming::UpdatePosition(Vector& vTarget, float fFrameTime)
{
    Vector vDirection = normalize(vTarget - m_vPosition);
    m_vPosition = m_vPosition + vDirection * GetCurrentSpeed(fFrameTime);
    if (m_pProjectile)
    {
        m_pProjectile->SetOrientation(vDirection);
    }
}

// PC 0x004F5740
BOOL CProjectileBehaviorHoming::IsAtTarget(Vector& vTarget)
{
    BOOL bAtTarget = FALSE;
    if (fastmag(vTarget - m_vPosition) <= m_fImpactDistance)
    {
        bAtTarget = TRUE;
    }
    return bAtTarget;
}

// PC 0x004F5800
void CProjectileBehaviorHomingZot::UpdatePosition_Simple(Vector& vTarget)
{
    if (m_vDirection.m_fX == 0.0f && m_vDirection.m_fY == 0.0f && m_vDirection.m_fZ == 0.0f)
    {
        m_vDirection = fastnormalize(vTarget - m_vLinePosition);
    }

    Vector vDirection;
    if (m_bExpanding)
    {
        vDirection = m_vDirection;
    }
    else
    {
        float fDistance = fastmag(vTarget - m_vLinePosition);
        vDirection = (vTarget - m_vLinePosition) / fDistance;
    }
    m_vLinePosition = m_vLinePosition + vDirection * (GetCurrentSpeed(1.0f) * ONE_THIRD);

    Quaternion qRotation(vDirection, m_fAngle);
    Vector vOffset = normalize(qRotation.zdir());
    vOffset *= m_fRadius;
    m_fRadius += m_fRadiusStep;
    if (m_bExpanding)
    {
        m_fRadiusStep *= 0.8f;
        if (m_fRadiusStep <= 0.05)
        {
            m_bExpanding = FALSE;
            m_fRadiusStep *= -1.0f;
        }
    }
    else
    {
        m_fRadiusStep *= 1.25f;
    }
    m_vPosition = m_vLinePosition + vOffset;
}

// PC 0x004F5A80
float CProjectileBehaviorHomingZot::UpdatePosition_Freaky(Vector& vTarget)
{
    float fDistance = magnitude(vTarget - m_vLinePosition);
    if (fDistance < 1.0f)
    {
        Vector vStep = normalize(vTarget - m_vPosition);
        vStep *= GetCurrentSpeed(1.0f);
        m_vPosition += vStep;
    }
    else
    {
        Vector vDirection = (vTarget - m_vLinePosition) / fDistance;
        m_vLinePosition = m_vLinePosition + vDirection * GetCurrentSpeed(1.0f);

        if (rand() % 2)
        {
            m_nAngleDrift++;
        }
        else
        {
            m_nAngleDrift--;
        }
        if (rand() % 2)
        {
            m_nRadiusDrift++;
        }
        else
        {
            m_nRadiusDrift--;
        }

        if (m_nRadiusDrift > 0)
        {
            m_fRadius += ZOT_FREAKY_RADIUS_STEP;
            if (m_fRadius > ZOT_MAX_RADIUS)
            {
                m_fRadius = ZOT_MAX_RADIUS;
                m_nRadiusDrift = ZOT_RADIUS_DRIFT_BACK;
            }
        }
        else if (m_nRadiusDrift < 0)
        {
            m_fRadius -= ZOT_FREAKY_RADIUS_STEP;
            if (m_fRadius < 0.0f)
            {
                m_nRadiusDrift = -m_nRadiusDrift;
                m_fRadius *= -1.0f;
                m_fAngle += PI;
            }
        }

        if (m_nAngleDrift > 0)
        {
            m_fAngle += TEN_DEGREES;
        }
        else if (m_nAngleDrift < 0)
        {
            m_fAngle -= TEN_DEGREES;
        }
        while (m_fAngle > TWO_PI)
        {
            m_fAngle -= TWO_PI;
        }
        while (m_fAngle < 0.0f)
        {
            m_fAngle += TWO_PI;
        }

        Quaternion qRotation(vDirection, m_fAngle);
        Vector vOffset = normalize(qRotation.zdir());
        vOffset *= m_fRadius;
        m_vPosition = m_vLinePosition + vOffset;
    }
    return magnitude(vTarget - m_vLinePosition);
}

// PC 0x004F5DE0
BOOL CProjectileBehaviorHomingZot::IsAtTarget(Vector& vTarget)
{
    if (m_bFreaky)
    {
        return CProjectileBehaviorHoming::IsAtTarget(vTarget);
    }
    return FALSE;
}

// PC 0x004F5EB0
void CProjectile::Activate()
{
    CGameObject::Activate();
    CExoString sModel;
    C2DA* pSpells = g_pRules->m_p2DArrays->GetSpellsTable();
    pSpells->GetCExoStringEntry(m_nSpellId, "Model", &sModel);
    m_nReserved900 = 0;
    SoundSource_PlayCue(&m_cSoundCue, m_sSound, SOUND_CUE_DEFAULT_FLAGS, -1.0f);
    m_bInFlight = TRUE;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004F5FE0
void CProjectile::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    if (m_bInFlight && nEventId == CAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pEvent = cData.ReleaseAsCScriptEvent();
        EXOASSERTMSG(pEvent, "CProjectile::EventHandler is processing an event without a CScriptEvent.");
        if (pEvent->m_nType == SCRIPTEVENT_TYPE_DESTROY)
        {
            if (m_pAnimBase && m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
            {
                if (m_bExpired && !m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetAnimation("expire", NULL, NULL))
                {
                    m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("expire", 1.0f, 1, 0.0f, -1.0f, NULL);
                }
                else if (!m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetAnimation("cessation", NULL, NULL))
                {
                    m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("cessation", 1.0f, 1, 0.0f, -1.0f, NULL);
                }
            }

            CExoString sImpactScript;
            C2DA* pSpells = g_pRules->m_p2DArrays->GetSpellsTable();
            pSpells->GetCExoStringEntry(m_nSpellId, "ImpactScript", &sImpactScript);
            m_cSoundCue.Stop(TRUE);
            if (sImpactScript.GetLength())
            {
                g_pAppBase->GetVirtualMachine()->RunScript(&sImpactScript, m_oidSelf.m_nId, TRUE);
            }
            m_bInFlight = FALSE;
        }
        delete pEvent;
    }
    cData.Free();
}

// PC 0x004F6200
void CProjectile::EndCurrentBehavior()
{
    if (m_lstBehaviors.num > 0)
    {
        delete m_lstBehaviors[0];
        if (m_lstBehaviors.num > 0)
        {
            m_lstBehaviors.DelIndex(0);
        }
    }
}

// TODO 0x004F6290 CProjectileBehaviorBolt::CheckCollisions

// PC 0x004F64D0
BOOL CProjectileBehaviorHoming::GetTargetPosition(Vector* pvPosition)
{
    BOOL bFound = FALSE;
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
    if (pTarget && pTarget->GetAnimBase())
    {
        CExoString sHook;
        g_pRules->m_p2DArrays->GetCreatureHooksTable()->GetCExoStringEntry(m_nTargetHook, "Hook", &sHook);
        Vector vPosition(0.0f, 0.0f, 0.0f);
        Quaternion qOrientation;
        bFound = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
        if (bFound && pvPosition)
        {
            *pvPosition = vPosition;
        }
    }
    return bFound;
}

// PC 0x004F6680
CProjectileBehaviorHomingZot::CProjectileBehaviorHomingZot()
{
    m_fRadius = 0.0f;
    m_fRadiusStep = ZOT_RADIUS_STEP;
    m_nAngleDrift = 0;
    m_nRadiusDrift = 0;
    m_bExpanding = TRUE;
    m_bFreaky = FALSE;
    m_fAngle = RANDOM_FRACTION() * ZOT_START_ANGLE;
    if (rand() % 2)
    {
        m_fAngle *= -1.0f;
    }
}

// PC 0x004F6740
void CProjectileBehaviorHomingZot::SetCurrentPosition(const Vector& vPosition)
{
    m_vPosition = vPosition;
    m_vLinePosition = vPosition;
}

// PC 0x004F6780
void CProjectileBehaviorHomingZot::UpdatePosition(Vector& vTarget, float fFrameTime)
{
    if (m_bFreaky)
    {
        UpdatePosition_Freaky(vTarget);
    }
    else
    {
        UpdatePosition_Simple(vTarget);
        if (!m_bExpanding && m_fRadiusStep <= -ZOT_RADIUS_STEP)
        {
            m_bFreaky = TRUE;
            m_fAngle = RANDOM_FRACTION() * TWO_PI;
        }
    }
}

// PC 0x004F67F0
CProjectile::CProjectile()
    : m_vDesiredPosition(0.0f, 0.0f, 0.0f)
{
    SetParents();
    m_pAnimBase = NULL;
    m_pImpactEffect = NULL;
    AI_SetLevel(0);
    m_pBeamModel = NULL;
    m_nReserved928 = 0;
    m_bFakeResource = FALSE;
    m_n2DAEffect = EFFECT_2DA_NONE;
    m_n2DAEffectRow = EFFECT_2DA_NONE;
    m_nStyle = STYLE_NONE;
    m_fTimeFactor = 1.0f;
}

// PC 0x004F6910
CGameObject_AI* CProjectile::GetCGameObject_AI()
{
    return &m_cAI;
}

// PC 0x004F6920
CGameObject_SoundSource* CProjectile::GetCGameObject_SoundSource()
{
    return &m_cSoundSource;
}

// PC 0x004F6930
void CProjectile::Clean()
{
    CGameObject::Clean();
    m_n2DAEffect = EFFECT_2DA_NONE;
    m_n2DAEffectRow = EFFECT_2DA_NONE;
    for (int i = 0; i < m_lstBehaviors.num; i++)
    {
        delete m_lstBehaviors[i];
    }
    m_lstBehaviors.SetSize(0);
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pAnimBase = NULL;
    if (m_pBeamModel)
    {
        delete m_pBeamModel;
    }
    m_pBeamModel = NULL;
    m_bFakeResource = FALSE;
    m_nStyle = STYLE_NONE;
}

// PC 0x004F6A30
void CProjectile::Deactivate(int bKeepActive)
{
    CGameObject::Deactivate(bKeepActive);
    m_n2DAEffect = EFFECT_2DA_NONE;
    m_n2DAEffectRow = EFFECT_2DA_NONE;
    for (int i = 0; i < m_lstBehaviors.num; i++)
    {
        delete m_lstBehaviors[i];
    }
    m_lstBehaviors.SetSize(0);
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pAnimBase = NULL;
    if (m_pBeamModel)
    {
        delete m_pBeamModel;
    }
    m_pBeamModel = NULL;
    if (g_pAppBase->GetCombat() && m_bFakeResource && m_nStyle >= 0)
    {
        CExoString sFileName("HD0:\\Data\\");
        CExoString sModelRims(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[m_nStyle].m_cModelRims.GetResRefStr());
        sFileName = sFileName + sModelRims;
        g_pExoResMan->RemoveFakeResourceReference(sFileName);
    }
    m_bFakeResource = FALSE;
}

// TODO 0x004F6C10 CProjectile::Update

// PC 0x004F71B0
BOOL CProjectileBehaviorHoming::Update(float fFrameTime)
{
    BOOL bDone = TRUE;
    Vector vTarget(0.0f, 0.0f, 0.0f);
    if (GetTargetPosition(&vTarget))
    {
        if (!IsAtTarget(vTarget))
        {
            UpdatePosition(vTarget, fFrameTime);
            bDone = FALSE;
        }
        else
        {
            m_vPosition = vTarget;
        }
    }
    return bDone;
}

// PC 0x004F7250
CProjectile::~CProjectile()
{
    Clean();
}

// TODO 0x004F7300 CProjectile::ResolveBehaviors
// TODO 0x004F8AA0 CProjectile::ResolveBehaviorsNonCreatureOwner
