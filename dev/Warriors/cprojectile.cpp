///////////////////////////////////////////////////////////////////////////////
//  cprojectile.cpp
//  A projectile in flight: its model and sound, the behaviours that move it
//  to its target, and what happens when it arrives.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include <math.h>
#include <stdlib.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/partcollision.h"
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
#include "aimaster.h"
#include "artplaceable.h"
#include "ccombatcd.h"
#include "ccrusteffect.h"
#include "cdfighter.h"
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
#define BOLT_MAX_TARGET_ANGLE       0.5235988f      // 30 degrees
#define BOLT_MIN_TARGET_DISTANCE    6.0f            // squared
#define BOLT_COLLISION_RANGE        2.0f
#define TARGET_CHEST_HEIGHT         1.3f
#define IMPACT_CRUST_DURATION       1000
#define MAX_FAKE_REFERENCES         3
#define MOVE_NONE                   -1
#define SCRIPTEVENT_TYPE_ATTACKED   4
#define EFFECT_SUBTYPE_UNBLOCKABLE  0x20
#define ZOT_RADIUS_DRIFT_BACK       -5

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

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
        if (m_oidTarget.GetId() == CObjectId::INVALID_ID)
        {
            bResult = TRUE;
        }
        else
        {
            bResult = pRes->WriteFieldDWORD(pStruct, m_oidTarget.GetId(), "DesiredTarget");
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
        return fSpeed * pOwner->GetTimeFactor() * fFrameTime;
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
    C2DA* pSpells = g_pRules->Get2DArrays()->GetSpellsTable();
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
                    m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("expire", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
                }
                else if (!m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetAnimation("cessation", NULL, NULL))
                {
                    m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("cessation", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
                }
            }

            CExoString sImpactScript;
            C2DA* pSpells = g_pRules->Get2DArrays()->GetSpellsTable();
            pSpells->GetCExoStringEntry(m_nSpellId, "ImpactScript", &sImpactScript);
            m_cSoundCue.Stop(TRUE);
            if (sImpactScript.GetLength())
            {
                g_pAppBase->GetVirtualMachine()->RunScript(&sImpactScript, GetId().GetId(), TRUE);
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

// PC 0x004F6290
CObjectId CProjectileBehaviorBolt::CheckCollisions(unsigned int& nParts)
{
    CObjectId oidObject;
    CObjectId oidHit;
    CCdTree* pTree = NULL;
    int anObjectTypes[4] = { OBJECT_TYPE_CREATURE, OBJECT_TYPE_PLACEABLE, OBJECT_TYPE_PROJECTILE, OBJECT_TYPE_PLAYERCREATURE };
    unsigned int nArea = g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex();
    nParts = 0;
    for (int i = 0; nParts == 0 && i < 4; i++)
    {
        int nObjectType = anObjectTypes[i];
        CObjectId* pObjects = NULL;
        unsigned int nObjects = g_pAppBase->GetCampaign()->GetAllInRange(nArea, m_vPosition, nObjectType, BOLT_COLLISION_RANGE, &pObjects, TRUE, TRUE);
        for (unsigned int n = 0; nParts == 0 && n < nObjects; n++)
        {
            oidObject = pObjects[n];
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
            if (pObject && pObject != m_pProjectile && pObject->IsActive() && oidObject != m_pProjectile->m_oidCreator)
            {
                switch (nObjectType)
                {
                case OBJECT_TYPE_PLACEABLE:
                    pTree = pObject->AsCArtPlaceable()->GetCdTree();
                    break;
                case OBJECT_TYPE_PLAYERCREATURE:
                    if (pObject->AsCCreature()->GetDead())
                    {
                        pTree = NULL;
                    }
                    else
                    {
                        pTree = pObject->AsCCreature()->GetCdFighter();
                    }
                    break;
                case OBJECT_TYPE_CREATURE:
                    if (!pObject->AsCCreature()->GetDead())
                    {
                        pTree = pObject->AsCCreature()->GetCdFighter();
                    }
                    else
                    {
                        pTree = NULL;
                    }
                    break;
                }
                if (pTree)
                {
                    nParts = m_pCollisionTree->AttackViciously(*pTree, 0.0f);
                    if (nParts != 0)
                    {
                        for (int nPart = 0; nPart < pTree->GetParts(); nPart++)
                        {
                            if (nParts & (1 << nPart))
                            {
                                m_vImpactPoint = pTree->m_ppParts[nPart]->m_vIntersectionPoint;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    if (nParts != 0)
    {
        oidHit = oidObject;
    }
    return oidHit;
}

// PC 0x004F64D0
BOOL CProjectileBehaviorHoming::GetTargetPosition(Vector* pvPosition)
{
    BOOL bFound = FALSE;
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
    if (pTarget && pTarget->GetAnimBase())
    {
        CExoString sHook;
        g_pRules->Get2DArrays()->GetCreatureHooksTable()->GetCExoStringEntry(m_nTargetHook, "Hook", &sHook);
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
    SetAILevel(0);
    m_pBeamModel = NULL;
    m_bOwnerInChiMode = FALSE;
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
void CProjectile::Deactivate(BOOL bKeepActive)
{
    CGameObject::Deactivate(bKeepActive);
    m_n2DAEffect = EFFECT_2DA_NONE;
    m_n2DAEffectRow = EFFECT_2DA_NONE;
    for (int i = 0; i < m_lstBehaviors.GetSize(); i++)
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
        CExoString sModelRims(g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.m_pStyleGroups[m_nStyle].m_cModelRims.GetResRefStr());
        sFileName = sFileName + sModelRims;
        g_pExoResMan->RemoveFakeResourceReference(sFileName);
    }
    m_bFakeResource = FALSE;
}

// PC 0x004F6C10
void CProjectile::Update()
{
    if (!m_bInFlight)
    {
        if (!m_pAnimBase || !m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY) ||
            (!m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetAnimation("cessation", NULL, NULL) && !m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetAnimation("expire", NULL, NULL)))
        {
            g_pAppBase->GetCampaign()->DeleteGameObject(m_oidSelf);
        }
        return;
    }

    DefaultUpdate();
    BOOL bDone = FALSE;
    BOOL bExpired = FALSE;
    CObjectId oidImpact;
    Vector vImpact(0.0f, 0.0f, 0.0f);
    if (m_nRoom >= 0)
    {
        if (m_lstBehaviors.num > 0)
        {
            CProjectileBehavior* pBehavior = m_lstBehaviors[0];
            if (pBehavior)
            {
                float fFrameTime = g_pAppBase->GetFrameTime();
                BOOL bImpact = pBehavior->Update(fFrameTime);
                if (!pBehavior->m_bHit)
                {
                    SetPositionFar(pBehavior->m_vPosition);
                }
                if (!bImpact)
                {
                    if (pBehavior->m_bHit)
                    {
                        bDone = TRUE;
                        bExpired = TRUE;
                    }
                }
                else
                {
                    oidImpact = pBehavior->GetImpactTarget();
                    vImpact = pBehavior->GetImpactPoint();
                    CCreature* pImpact = g_pAppBase->GetCampaign()->GetCreature(oidImpact);
                    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(m_oidCreator);
                    if (pImpact && pCreator && !pImpact->SameCombatArea(pCreator))
                    {
                        int nMinimumHealth = pCreator->m_nMinimumHealth;
                        if (pCreator->GetHealth() > nMinimumHealth)
                        {
                            m_bExpired = FALSE;
                            return;
                        }
                    }
                }
            }
        }
    }
    else
    {
        bDone = TRUE;
        bExpired = TRUE;
    }

    if (oidImpact != CObjectId::INVALID_OID)
    {
        CCreature* pImpact = g_pAppBase->GetCampaign()->GetCreature(oidImpact);
        if (pImpact)
        {
            bDone = TRUE;
            if (m_nMove != MOVE_NONE && m_nStyle != STYLE_NONE)
            {
                CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(m_oidCreator);
                if (pCreator)
                {
                    CCombatCD::ApplyAllDamageEffectsWork(m_oidCreator, oidImpact, m_nMove, m_nStyle, -1, TRUE, vImpact, FALSE, 0, 0, pCreator->GetStatus(STATUS_CHI_MODE), TRUE);
                }
                int nImpactEffect = g_pAppBase->GetCombat()->GetMoveImpactEffect(m_nMove, m_nStyle);
                if (nImpactEffect >= 0 && GetArea())
                {
                    GetArea()->VisualEffect_CreateInArea(nImpactEffect, TRUE, EFFECT_LOD_ALWAYS, m_cPositional.GetPosition(), 0, 0);
                }
                int nImpactCrust = g_pAppBase->GetCombat()->GetMoveImpactCrust(m_nMove, m_nStyle);
                if (nImpactCrust >= 0 && GetArea())
                {
                    CCrustEffect::Create(nImpactCrust, pImpact->GetId(), EFFECT_LOD_ALWAYS, IMPACT_CRUST_DURATION, TRUE, FALSE, TRUE);
                }
            }
            else if (m_n2DAEffect != EFFECT_2DA_NONE)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(m_n2DAEffect, m_n2DAEffectRow);
                pEffect->SetCreator(m_oidCreator);
                pEffect->m_nSubType |= EFFECT_SUBTYPE_UNBLOCKABLE;
                pImpact->ApplyEffect(pEffect, FALSE, FALSE);
            }
            else if (m_pImpactEffect)
            {
                pImpact->ApplyEffect(m_pImpactEffect, FALSE, FALSE);
            }
        }
        else
        {
            CArtPlaceable* pPlaceable = g_pAppBase->GetCampaign()->GetGameObject(oidImpact)->AsCArtPlaceable();
            if (pPlaceable)
            {
                CScriptEvent* pScriptEvent = new CScriptEvent();
                pScriptEvent->m_nType = SCRIPTEVENT_TYPE_ATTACKED;
                pScriptEvent->SetObjectID(0, oidImpact.GetId());
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidCreator, oidImpact, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
            }
        }
    }
    if (bDone)
    {
        if (bExpired)
        {
            m_bExpired = TRUE;
        }
        else
        {
            m_bExpired = FALSE;
        }
        CScriptEvent* pScriptEvent = new CScriptEvent();
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_DESTROY;
        EventHandler(CAIMaster::EVENT_SIGNAL_EVENT, m_oidSelf, pScriptEvent, 0, 0);
        EndCurrentBehavior();
        if (m_bExpired)
        {
            int nTargetEffect = 0;
            g_pRules->Get2DArrays()->Get2DA(TWODA_PROJECTILES)->GetINTEntry(GetBehavior(), "TargetEffect", &nTargetEffect);
            if (nTargetEffect > 0 && GetArea())
            {
                GetArea()->VisualEffect_CreateInArea(nTargetEffect, TRUE, EFFECT_LOD_ALWAYS, m_cPositional.GetPosition(), 0, 0);
            }
        }
        if (m_pBeamModel)
        {
            delete m_pBeamModel;
            m_pBeamModel = NULL;
        }
    }
    else
    {
        m_bExpired = FALSE;
    }
}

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

// PC 0x004F7300
BOOL CProjectile::ResolveBehaviors(int nBehavior, const CObjectId& oidOwner, const CObjectId& oidTarget, float fStartSpeed, float fEndSpeed)
{
    m_nBehavior = nBehavior;
    CExoString sModel;
    g_pRules->Get2DArrays()->GetProjectileTable()->GetCExoStringEntry(nBehavior, "Model", &sModel);
    SetResRef(sModel.CStr());
    if (g_pAppBase->GetCombat() && !m_bFakeResource && m_nStyle >= 0)
    {
        CExoString sFileName("HD0:\\Data\\");
        CExoString sModelRims(g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.m_pStyleGroups[m_nStyle].m_cModelRims.GetResRefStr());
        sFileName = sFileName + sModelRims;
        g_pExoResMan->AddFakeResourceReference(sFileName);
        m_bFakeResource = TRUE;
        if (g_pExoResMan->m_nFakeReferences > MAX_FAKE_REFERENCES)
        {
            return FALSE;
        }
    }
    LoadAnimBase(sModel, ANIMBASE_MODEL_BODY);
    if (m_pAnimBase)
    {
        m_pAnimBase->AttachToScene(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene());
    }
    if (m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
    {
        m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("travel01", 1.0f, 0, 0.0f, -1.0f, NULL);
    }

    int nType = 0;
    int nTypeNoTarget = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_PROJECTILES)->GetINTEntry(nBehavior, "Type", &nType);
    g_pRules->Get2DArrays()->Get2DA(TWODA_PROJECTILES)->GetINTEntry(nBehavior, "TypeNoTarget", &nTypeNoTarget);
    if (oidTarget == CObjectId::INVALID_OID)
    {
        nType = nTypeNoTarget;
    }
    m_nBehaviorType = nType;
    CCreature* pOwner = g_pAppBase->GetCampaign()->GetCreature(oidOwner);
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pOwner && pOwner->GetStatus(STATUS_CHI_MODE))
    {
        m_bOwnerInChiMode = TRUE;
    }

    if (nType == PROJECTILE_BEHAVIOR_TYPE_BOLT)
    {
        CProjectileBehaviorBolt* pBehavior = new CProjectileBehaviorBolt();
        pBehavior->m_oidOwner = oidOwner;
        if (pOwner)
        {
            int nSpawnPoint = 0;
            CExoString sHook;
            Vector vPosition(0.0f, 0.0f, 0.0f);
            Quaternion qOrientation;
            g_pRules->Get2DArrays()->GetProjectileTable()->GetINTEntry(nBehavior, "SpawnPoint", &nSpawnPoint);
            g_pRules->Get2DArrays()->GetCreatureHooksTable()->GetCExoStringEntry(nSpawnPoint, "Hook", &sHook);
            pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
            pBehavior->SetCurrentPosition(vPosition);
            SetPositionFar(vPosition);
            Vector vDirection(0.0f, 0.0f, 0.0f);
            Vector vOrientation(0.0f, 0.0f, 0.0f);
            if (pOwner->AsCPlayerCreature())
            {
                vOrientation = normalize(pOwner->GetAnimBase()->GetOrientation());
            }
            else
            {
                vOrientation = normalize(pOwner->m_cPositional.GetOrientation());
            }
            if (pTarget)
            {
                Vector vTarget = pTarget->m_cPositional.GetPosition();
                int nTargetPoint = 0;
                CExoString sTargetHook;
                g_pRules->Get2DArrays()->Get2DA(TWODA_PROJECTILES)->GetINTEntry(nBehavior, "TargetPoint", &nTargetPoint);
                if (nTargetPoint > 0)
                {
                    g_pRules->Get2DArrays()->Get2DA(TWODA_CREATUREHOOKS)->GetCExoStringEntry(nTargetPoint, "Hook", &sTargetHook);
                    if (!sTargetHook.IsEmpty())
                    {
                        CAnimBase* pAnimBase = pTarget->GetAnimBase();
                        if (pAnimBase)
                        {
                            Gob* pModel = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
                            if (pModel)
                            {
                                pModel->GetPartPosition(sTargetHook.CStr(), &vTarget, &qOrientation);
                            }
                            else
                            {
                                delete pBehavior;
                                return FALSE;
                            }
                        }
                        else
                        {
                            delete pBehavior;
                            return FALSE;
                        }
                    }
                }
                vDirection = normalize(vTarget - vPosition);
            }
            else
            {
                vDirection = vOrientation;
                vDirection.m_fZ = 0.0f;
            }
            vOrientation.m_fZ = vDirection.m_fZ;
            float fDistance = FLT_MAX;
            if (pTarget)
            {
                Vector vDistance = pOwner->m_cPositional.GetPosition() - pTarget->m_cPositional.GetPosition();
                fDistance = vDistance * vDistance;
            }
            float fAngle = acos(vDirection * vOrientation);
            if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
            {
                pBehavior->m_vDirection = vDirection;
            }
            else if (fAngle > BOLT_MAX_TARGET_ANGLE || fDistance < BOLT_MIN_TARGET_DISTANCE)
            {
                pBehavior->m_vDirection = vOrientation;
            }
            else
            {
                pBehavior->m_vDirection = vDirection;
            }
            pBehavior->m_fSpeed = fStartSpeed;
            pBehavior->m_fEndSpeed = fEndSpeed;
            g_pRules->Get2DArrays()->GetProjectileTable()->GetCExoStringEntry(nBehavior, "Sound", &m_sSound);
            if (m_pAnimBase)
            {
                pBehavior->m_pCollisionTree = new CCdTree();
                pBehavior->m_pCollisionTree->BuildUnknown(m_pAnimBase, FALSE);
            }
            pBehavior->m_pProjectile = this;
            AddBehavior(pBehavior);
            if (fAngle > BOLT_MAX_TARGET_ANGLE)
            {
                SetOrientation(vOrientation);
            }
            else
            {
                SetOrientation(vDirection);
            }
        }
    }
    else if (nType == PROJECTILE_BEHAVIOR_TYPE_HOMING)
    {
        CProjectileBehaviorHoming* pBehavior = new CProjectileBehaviorHoming();
        pBehavior->SetTarget(oidTarget);
        pBehavior->m_oidOwner = oidOwner;
        if (pOwner && pOwner->GetAnimBase())
        {
            int nSpawnPoint = 0;
            CExoString sHook;
            Vector vPosition(0.0f, 0.0f, 0.0f);
            Quaternion qOrientation;
            g_pRules->Get2DArrays()->GetProjectileTable()->GetINTEntry(nBehavior, "SpawnPoint", &nSpawnPoint);
            g_pRules->Get2DArrays()->GetCreatureHooksTable()->GetCExoStringEntry(nSpawnPoint, "Hook", &sHook);
            Gob* pModel = pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            pModel->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
            SetPositionFar(vPosition);
            pBehavior->SetCurrentPosition(vPosition);
            g_pRules->Get2DArrays()->GetProjectileTable()->GetINTEntry(nBehavior, "TargetPoint", &nSpawnPoint);
            pBehavior->m_nTargetHook = nSpawnPoint;
            pBehavior->m_fSpeed = fStartSpeed;
            pBehavior->m_pProjectile = this;
            AddBehavior(pBehavior);
        }
    }
    else if (nType == PROJECTILE_BEHAVIOR_TYPE_HOMING_ZOT)
    {
        CProjectileBehaviorHomingZot* pBehavior = new CProjectileBehaviorHomingZot();
        pBehavior->SetTarget(oidTarget);
        pBehavior->m_oidOwner = oidOwner;
        if (pOwner && pOwner->GetAnimBase())
        {
            int nSpawnPoint = 0;
            CExoString sHook;
            Vector vPosition(0.0f, 0.0f, 0.0f);
            Quaternion qOrientation;
            g_pRules->Get2DArrays()->GetProjectileTable()->GetINTEntry(nBehavior, "SpawnPoint", &nSpawnPoint);
            g_pRules->Get2DArrays()->GetCreatureHooksTable()->GetCExoStringEntry(nSpawnPoint, "Hook", &sHook);
            Gob* pModel = pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            pModel->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
            SetPositionFar(vPosition);
            pBehavior->SetCurrentPosition(vPosition);
            g_pRules->Get2DArrays()->GetProjectileTable()->GetINTEntry(nBehavior, "TargetPoint", &nSpawnPoint);
            pBehavior->m_nTargetHook = nSpawnPoint;
            pBehavior->m_fSpeed = fStartSpeed;
            pBehavior->m_pProjectile = this;
            AddBehavior(pBehavior);
        }
    }
    else if (nType == PROJECTILE_BEHAVIOR_TYPE_BOLT_BEAM)
    {
        CProjectileBehaviorBolt* pBehavior = new CProjectileBehaviorBolt();
        pBehavior->m_oidOwner = oidOwner;
        if (pOwner)
        {
            int nSpawnPoint = 0;
            CExoString sHook;
            Vector vPosition(0.0f, 0.0f, 0.0f);
            Quaternion qOrientation;
            g_pRules->Get2DArrays()->GetProjectileTable()->GetINTEntry(nBehavior, "SpawnPoint", &nSpawnPoint);
            g_pRules->Get2DArrays()->GetCreatureHooksTable()->GetCExoStringEntry(nSpawnPoint, "Hook", &sHook);
            pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
            pBehavior->SetCurrentPosition(vPosition);
            SetPositionFar(vPosition);
            Vector vDirection;
            Vector vOrientation = normalize(pOwner->m_cPositional.GetOrientation());
            if (pTarget)
            {
                vDirection = normalize(pTarget->m_cPositional.GetPosition() - pOwner->m_cPositional.GetPosition());
            }
            else
            {
                vDirection = vOrientation;
                vDirection.m_fZ = 0.0f;
            }
            vOrientation.m_fZ = vDirection.m_fZ;
            float fAngle = acos(vDirection * vOrientation);
            if (fAngle > BOLT_MAX_TARGET_ANGLE)
            {
                pBehavior->m_vDirection = vOrientation;
            }
            else
            {
                pBehavior->m_vDirection = vDirection;
            }
            g_pRules->Get2DArrays()->GetProjectileTable()->GetCExoStringEntry(nBehavior, "Sound", &m_sSound);
            pBehavior->m_fSpeed = fStartSpeed;
            pBehavior->m_fEndSpeed = fEndSpeed;
            if (m_pAnimBase)
            {
                pBehavior->m_pCollisionTree = new CCdTree();
                pBehavior->m_pCollisionTree->BuildUnknown(m_pAnimBase, FALSE);
            }
            pBehavior->m_pProjectile = this;
            AddBehavior(pBehavior);
            if (fAngle > BOLT_MAX_TARGET_ANGLE)
            {
                SetOrientation(vOrientation);
            }
            else
            {
                SetOrientation(vDirection);
            }
            if (m_pAnimBase)
            {
                CExoString sBeamModel;
                g_pRules->Get2DArrays()->Get2DA(TWODA_PROJECTILES)->GetCExoStringEntry(nBehavior, "BeamModel", &sBeamModel);
                m_pBeamModel = NewCAurObject(sBeamModel.CStr(), "beam", NULL, NULL, NULL);
                m_pBeamModel->AttachToObject(pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY), sHook.CStr(), 0, 3);
                m_pBeamModel->ReattachReference(m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY), m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetModelName());
            }
        }
    }
    else if (nType == PROJECTILE_BEHAVIOR_TYPE_BEAM)
    {
        CProjectileBehaviorBeam* pBehavior = new CProjectileBehaviorBeam();
        pBehavior->m_oidOwner = oidOwner;
        if (pOwner)
        {
            int nSpawnPoint = 0;
            CExoString sHook;
            Vector vPosition(0.0f, 0.0f, 0.0f);
            Quaternion qOrientation;
            g_pRules->Get2DArrays()->GetProjectileTable()->GetINTEntry(nBehavior, "SpawnPoint", &nSpawnPoint);
            g_pRules->Get2DArrays()->GetCreatureHooksTable()->GetCExoStringEntry(nSpawnPoint, "Hook", &sHook);
            pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
            pBehavior->SetCurrentPosition(vPosition);
            SetPositionFar(vPosition);
            Vector vDirection;
            Vector vOrientation = normalize(pOwner->m_cPositional.GetOrientation());
            if (pTarget)
            {
                vDirection = normalize(pTarget->m_cPositional.GetPosition() - pOwner->m_cPositional.GetPosition());
            }
            else
            {
                vDirection = vOrientation;
                vDirection.m_fZ = 0.0f;
            }
            vOrientation.m_fZ = vDirection.m_fZ;
            float fAngle = acos(vDirection * vOrientation);
            if (fAngle > BOLT_MAX_TARGET_ANGLE)
            {
                pBehavior->m_vDirection = vOrientation;
            }
            else
            {
                pBehavior->m_vDirection = vDirection;
            }
            g_pRules->Get2DArrays()->GetProjectileTable()->GetCExoStringEntry(nBehavior, "Sound", &m_sSound);
            pBehavior->m_fSpeed = fStartSpeed;
            pBehavior->m_fEndSpeed = fEndSpeed;
            if (m_pAnimBase)
            {
                pBehavior->m_pCollisionTree = new CCdTree();
                pBehavior->m_pCollisionTree->BuildUnknown(m_pAnimBase, FALSE);
            }
            pBehavior->m_pProjectile = this;
            AddBehavior(pBehavior);
            if (fAngle > BOLT_MAX_TARGET_ANGLE)
            {
                SetOrientation(vOrientation);
            }
            else
            {
                SetOrientation(vDirection);
            }
            if (m_pAnimBase)
            {
                CExoString sBeamModel;
                g_pRules->Get2DArrays()->Get2DA(TWODA_PROJECTILES)->GetCExoStringEntry(nBehavior, "BeamModel", &sBeamModel);
                m_pBeamModel = NewCAurObject(sBeamModel.CStr(), "beam", NULL, NULL, NULL);
                m_pBeamModel->AttachToObject(pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY), sHook.CStr(), 0, 3);
                m_pBeamModel->ReattachReference(m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY), m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->GetModelName());
            }
        }
    }
    return TRUE;
}

// PC 0x004F8AA0
int CProjectile::ResolveBehaviorsNonCreatureOwner(int nBehavior, const CObjectId& oidOwner, Vector vStart, const CObjectId& oidTarget, float fStartSpeed, float fEndSpeed)
{
    m_nBehavior = nBehavior;
    CExoString sModel;
    g_pRules->Get2DArrays()->GetProjectileTable()->GetCExoStringEntry(nBehavior, "Model", &sModel);
    SetResRef(sModel.CStr());
    LoadAnimBase(sModel, ANIMBASE_MODEL_BODY);
    if (m_pAnimBase)
    {
        m_pAnimBase->AttachToScene(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene());
    }
    if (m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
    {
        m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("travel01", 1.0f, 0, 0.0f, -1.0f, NULL);
    }

    int nType = 0;
    int nTypeNoTarget = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_PROJECTILES)->GetINTEntry(nBehavior, "TypeNoTarget", &nTypeNoTarget);
    nType = nTypeNoTarget;
    m_nBehaviorType = nType;
    CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (nType == PROJECTILE_BEHAVIOR_TYPE_BOLT)
    {
        CProjectileBehaviorBolt* pBehavior = new CProjectileBehaviorBolt();
        pBehavior->m_oidOwner = oidOwner;
        if (pOwner)
        {
            Vector vPosition = vStart;
            pBehavior->SetCurrentPosition(vPosition);
            SetPositionFar(vPosition);
            Vector vDirection(0.0f, 0.0f, 0.0f);
            Vector vOrientation = normalize(pOwner->GetCGameObject_Positional()->GetOrientation());
            if (pTarget)
            {
                Vector vTarget = pTarget->GetCGameObject_Positional()->GetPosition();
                vTarget.m_fZ += TARGET_CHEST_HEIGHT;
                vDirection = normalize(vTarget - vPosition);
            }
            else
            {
                vDirection = vOrientation;
                vDirection.m_fZ = 0.0f;
            }
            pBehavior->m_vDirection = vDirection;
            pBehavior->m_fSpeed = fStartSpeed;
            pBehavior->m_fEndSpeed = fEndSpeed;
            g_pRules->Get2DArrays()->GetProjectileTable()->GetCExoStringEntry(nBehavior, "Sound", &m_sSound);
            if (m_pAnimBase)
            {
                pBehavior->m_pCollisionTree = new CCdTree();
                pBehavior->m_pCollisionTree->BuildUnknown(m_pAnimBase, FALSE);
            }
            pBehavior->m_pProjectile = this;
            AddBehavior(pBehavior);
            SetOrientation(vDirection);
        }
    }
    return TRUE;
}

// PC 0x004F8ED0
BOOL CProjectileBehaviorBeam::Update(float fFrameTime)
{
    Vector vStart = m_vPosition;
    Vector vEnd = m_vPosition + GetCurrentSpeed(fFrameTime) * m_vDirection;
    SetCurrentPosition(vEnd);
    m_fDistance = GetDistance() + GetCurrentSpeed(fFrameTime);

    CCdTree* pCollisionTree = m_pCollisionTree;
    MdlNodeCollisionCapsule* pNode = NULL;
    if (pCollisionTree && pCollisionTree->GetPartList())
    {
        m_pCollisionTree = new CCdTree();
        pNode = new MdlNodeCollisionCapsule("Projectile");
        pNode->m_fRadius = pCollisionTree->GetPartList()[0]->AsPartCollision()->GetRadius();
        pNode->m_fClothRadius = pCollisionTree->GetPartList()[0]->AsPartCollision()->GetRadius();
        pNode->m_vPointA = vStart;
        pNode->m_vPointB = vEnd;
        PartCollision* pPart = new PartCollisionCapsule(pNode);
        pPart->ResetDefaultValues();
        m_pCollisionTree->BuildUnknown(pPart);
        m_pCollisionTree->m_bOwnPart = true;
    }

    unsigned int nParts = 0;
    CObjectId oidImpact = CheckCollisions(nParts);
    BOOL bImpact = FALSE;
    if (nParts)
    {
        m_oidImpactTarget = oidImpact;
        bImpact = TRUE;
    }
    else
    {
        CCreature* pCreator = g_pAppBase->m_pCampaign->GetCreature(m_pProjectile->m_oidCreator);
        if (pCreator && pCreator->GetAnimBase() && pCreator->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            CHitInfo cHitInfo(0, 0);
            cHitInfo.m_nType = CHitInfo::HIT_STATIC;
            cHitInfo.m_bIgnoreCutSceneObjects = TRUE;
            Vector vHit(0.0f, 0.0f, 0.0f);
            if (pCreator->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetScene()->HitCheck(vStart, vEnd, &vHit, &cHitInfo))
            {
                m_bHit = TRUE;
            }
        }
    }
    if (m_fDistance >= m_fEndSpeed)
    {
        m_bHit = TRUE;
    }
    if (pCollisionTree != m_pCollisionTree)
    {
        delete m_pCollisionTree;
        m_pCollisionTree = pCollisionTree;
        delete pNode;
    }
    return bImpact;
}

// PC 0x004F9240
BOOL CProjectileBehaviorBolt::Update(float fFrameTime)
{
    CProjectile* pProjectile = m_pProjectile;
    float fDistance = GetCurrentSpeed(fFrameTime) * pProjectile->GetTimeFactor();
    Vector vStart = m_vPosition;
    Vector vEnd = m_vPosition + fDistance * m_vDirection;
    SetCurrentPosition(vEnd);
    m_fDistance = GetDistance() + fDistance;

    CCdTree* pCollisionTree = m_pCollisionTree;
    MdlNodeCollisionCapsule* pNode = NULL;
    if (pCollisionTree && pCollisionTree->GetPartList())
    {
        m_pCollisionTree = new CCdTree();
        pNode = new MdlNodeCollisionCapsule("Projectile");
        pNode->m_fRadius = pCollisionTree->GetPartList()[0]->AsPartCollision()->GetRadius();
        pNode->m_fClothRadius = pCollisionTree->GetPartList()[0]->AsPartCollision()->GetRadius();
        pNode->m_vPointA = vStart;
        pNode->m_vPointB = vEnd;
        PartCollision* pPart = new PartCollisionCapsule(pNode);
        pPart->ResetDefaultValues();
        m_pCollisionTree->BuildUnknown(pPart);
        m_pCollisionTree->m_bOwnPart = true;
    }

    unsigned int nParts = 0;
    CObjectId oidImpact = CheckCollisions(nParts);
    BOOL bImpact = FALSE;
    if (nParts)
    {
        m_oidImpactTarget = oidImpact;
        bImpact = TRUE;
    }
    else
    {
        CCreature* pCreator = g_pAppBase->m_pCampaign->GetCreature(m_pProjectile->m_oidCreator);
        if (pCreator && pCreator->GetAnimBase() && pCreator->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            CAurScene* pScene = pCreator->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetScene();
            if (pScene)
            {
                CHitInfo cHitInfo(0, 0);
                cHitInfo.m_nType = CHitInfo::HIT_STATIC;
                cHitInfo.m_bIgnoreCutSceneObjects = TRUE;
                cHitInfo.m_bIgnoreCharacters = TRUE;
                Vector vHit(0.0f, 0.0f, 0.0f);
                if (pScene->HitCheck(vStart, vEnd, &vHit, &cHitInfo))
                {
                    m_bHit = TRUE;
                }
            }
        }
    }
    if (m_fDistance >= m_fEndSpeed)
    {
        m_bHit = TRUE;
    }
    if (pCollisionTree != m_pCollisionTree)
    {
        delete m_pCollisionTree;
        m_pCollisionTree = pCollisionTree;
        delete pNode;
    }
    return bImpact;
}
