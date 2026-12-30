///////////////////////////////////////////////////////////////////////////////
//  cvisualeffect.cpp
//
//  A visual effect played on an object or in an area: its model, its sound,
//  its shake and rumble, and the parts the engine draws itself.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdio.h>
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurmodel.h"
#include "../exosound/exosound.h"
#include "cvisualeffect.h"
#include "canimvisualeffect.h"
#include "cappbase.h"
#include "carea.h"
#include "cbehaviourcamera.h"
#include "ccampaign.h"
#include "CCreature.h"
#include "ceffectlodmanager.h"
#include "cgameobject.h"
#include "cgameoptions.h"
#include "controllerrumble.h"
#include "cplayercreature.h"
#include "crules.h"

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

#define OBJECT_INVALID              0xFFFFFFFF
#define LIGHT_PRIORITY_VISUAL_EFFECT    3
#define ATTACH_FLAGS                3
#define BUMPED_OUT_ALPHA            20
#define BUMPED_OUT_SCALE            0.02f
#define MOTION_BLUR_RATIO           0.75f
#define MILLISECONDS                1000.0f
#define HARDCODED_CESSATION_TIME    1000
#define IMPACT_FALLBACK_TIME        1000
#define FADE_TIME                   3000
#define RUMBLE_PATTERN_NONE         -1

// The effects whose rumble replaces the one that plays
#define VFX_FORCED_RUMBLE_FIRST     9035
#define VFX_FORCED_RUMBLE_LAST      9037

short CVisualEffect::m_nMotionBlurVFXCount;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00512270
CVisualEffect::CVisualEffect(CGameObject_VisualEffects* pVisualEffects)
{
    m_pVisualEffects = pVisualEffects;
    Construct();
}

// PC 0x00511BD0
void CVisualEffect::Construct()
{
    m_oidTarget = OBJECT_INVALID;
    m_oidCreator = OBJECT_INVALID;
    m_pModel = NULL;
    m_nAnimationTime = 0;
    m_nAnimationState = VISUAL_EFFECT_NONE;
    m_bVisualEffectShown = FALSE;
    m_nVisualEffect = 0;
    m_nHardCodedEffectClass = HARDCODED_EFFECT_NONE;
    m_bVisualEffectDone = FALSE;
    m_bFading = FALSE;
    m_nFadeTime = 0;
    m_nHardCodedEffectTime = 0;
    m_nHardCodedEffectState = HARDCODED_STATE_NONE;
    m_nHardCodedEffectAlpha = 0;
    m_pEffectModel = NULL;
    m_bVisualEffectStopped = FALSE;
    m_bHardCodedEffectDone = FALSE;
    m_bHardCodedEffectShadow = 0;
    m_nBumpedOutAlpha = 0;
    m_bAttached = FALSE;
    m_nAttachType = 0;
    m_bRumblePerformed = FALSE;
    m_bHardCodedEffectApplied = FALSE;
    m_pAnimBase = NULL;
    m_pArea = NULL;
    m_nReferenceCount = 0;
    m_eLod = EFFECT_LOD_HIGH;
    m_bLodReported = FALSE;
    m_bInLodList = FALSE;
    m_bDeletedByLod = FALSE;
}

// PC 0x00512F50
CVisualEffect::~CVisualEffect()
{
    if (m_bInLodList)
    {
        CEffectLodManager::RemoveLodEffect(this);
        m_bInLodList = FALSE;
    }
    UnloadVisualEffect();
}

// Dead code: not in the PC executable
void CVisualEffect::RemoveFromLodabilityTable()
{
    if (m_bInLodList)
    {
        CEffectLodManager::RemoveLodEffect(this);
        m_bInLodList = FALSE;
    }
}

// PC 0x00512310
BOOL CVisualEffect::LoadVisualEffect(unsigned short nVisualEffect, BOOL bOneShot, unsigned long nDuration, EffectLodability eLod, unsigned long oidTarget, unsigned long oidCreator, const CExoString& sCreatorNode, const CExoString& sTargetNode, Vector vOffset, Vector vPosition)
{
    CExoString sType;
    CExoString sModel;
    C2DA* p2DA = g_pRules->Get2DArrays()->GetVisualEffectTable();

    if (nDuration == 0 && !bOneShot)
    {
        m_nReferenceCount = 1;
    }
    m_eLod = eLod;
    m_oidTarget = oidTarget;
    m_nVisualEffect = nVisualEffect;
    m_bVisualEffectDone = TRUE;
    m_oidCreator = oidCreator;
    m_sCreatorNode = sCreatorNode;
    m_sTargetNode = sTargetNode;

    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget == NULL)
    {
        return FALSE;
    }
    CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(m_oidCreator);
    int nRow = g_pRules->GetVisualEffectRowIndex(nVisualEffect);

    BOOL bGore = g_pAppBase->GetGameOptions()->m_bGore;
    if (!bGore)
    {
        p2DA->GetCExoStringEntry(nRow, "LowGoreModel", &sModel);
    }
    if (bGore || sModel.IsEmpty())
    {
        p2DA->GetCExoStringEntry(nRow, "Model", &sModel);
    }
    p2DA->GetCExoStringEntry(nRow, "Type", &sType);
    p2DA->GetCExoStringEntry(nRow, "ProgModel", &m_sProgModel);
    p2DA->GetCExoStringEntry(nRow, "ProgTexture", &m_sProgTexture);
    if (!p2DA->GetINTEntry(nRow, "ShakeType", &m_nShakeType))
    {
        m_nShakeType = 0;
    }
    if (!p2DA->GetINTEntry(nRow, "ShakeDelay", &m_nShakeDelay))
    {
        m_nShakeDelay = 0;
    }
    if (!p2DA->GetINTEntry(nRow, "ShakeDuration", &m_nShakeDuration))
    {
        m_nShakeDuration = 0;
    }
    if (!p2DA->GetINTEntry(nRow, "RumblePattern", &m_nRumblePattern))
    {
        m_nRumblePattern = RUMBLE_PATTERN_NONE;
    }
    if (!p2DA->GetFLOATEntry(nRow, "RumbleCutOff", &m_fRumbleCutOff))
    {
        m_fRumbleCutOff = 0.0f;
    }
    if (!p2DA->GetFLOATEntry(nRow, "RumbleRadius", &m_fRumbleRadius))
    {
        m_fRumbleRadius = 0.0f;
    }
    BOOL bCameraShake = FALSE;
    p2DA->GetINTEntry(nRow, "CameraShake", &bCameraShake);
    p2DA->GetCExoStringEntry(nRow, "Sound", &m_sSound);

    if (sType == "M")
    {
        m_nHardCodedEffectClass = HARDCODED_EFFECT_BUMPED_OUT_SHELL;
    }
    else if (sType == "T")
    {
        m_nHardCodedEffectClass = HARDCODED_EFFECT_TEXTURE;
    }
    else if (sType == "E")
    {
        m_nHardCodedEffectClass = HARDCODED_EFFECT_ENVIRONMENT_MAP;
    }
    else if (sType == "B")
    {
        m_nHardCodedEffectClass = HARDCODED_EFFECT_BEAM;
    }
    else if (sType == "R")
    {
        m_nHardCodedEffectClass = HARDCODED_EFFECT_MOTION_BLUR;
    }
    else
    {
        m_nHardCodedEffectClass = HARDCODED_EFFECT_NONE;
    }

    if (bOneShot)
    {
        m_bHasDuration = FALSE;
    }
    else
    {
        m_bHasDuration = TRUE;
    }

    CAurObject* pModel = NULL;
    m_pArea = pTarget->AsCArea();
    if (m_pArea)
    {
        m_oidCreator = OBJECT_INVALID;
        m_pAnimBase = new CAnimBaseVisualEffect();
        if ((m_pAnimBase == NULL || !m_pAnimBase->LoadModel(sModel, ANIMBASE_MODEL_BODY)) && !bCameraShake)
        {
            return FALSE;
        }
        m_pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
        if (m_pModel == NULL && !bCameraShake)
        {
            return FALSE;
        }
        m_bVisualEffectDone = FALSE;
        m_pAnimBase->SetPosition(vPosition, TRUE);
    }
    else
    {
        if (pCreator)
        {
            pModel = pCreator->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            if (pModel && !pModel->GetPart(m_sCreatorNode.CStr()))
            {
                m_sCreatorNode = "root";
            }
        }
        if (pTarget->GetAnimBase())
        {
            pModel = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
        }
        if (pModel && !pModel->GetPart(m_sTargetNode.CStr()))
        {
            m_sTargetNode = "root";
        }
        if (sModel.GetLength() > 0)
        {
            m_pModel = NewCAurObject(sModel.CStr(), "fxnode", NULL, NULL, NULL);
            if (m_pModel)
            {
                m_bVisualEffectDone = FALSE;
                m_pModel->SetLightPriority(LIGHT_PRIORITY_VISUAL_EFFECT);
                m_pModel->DisableFog();
            }
            else
            {
                EXOWARNING(FALSE, "CVisualEffect::LoadVisualEffect: Failed to load visual effect.");
            }
        }
    }

    m_vOffset = vOffset;
    if (!m_bHasDuration)
    {
        m_nDuration = 0;
        m_nHardCodedEffectTime = HARDCODED_CESSATION_TIME;
    }
    else
    {
        m_nDuration = nDuration;
        m_nHardCodedEffectTime = 0;
    }
    m_bVisualEffectStopped = TRUE;
    m_bRumblePerformed = FALSE;
    ReportEffectLodability();
    return TRUE;
}

BOOL CVisualEffect::FireAndForget(CResRef& cModel, EffectLodability eLod, const Vector& vPosition, unsigned long oidTarget)
{
    CExoString sModel;
    m_eLod = eLod;
    m_nVisualEffect = 0;
    m_bVisualEffectDone = TRUE;
    m_oidTarget = oidTarget;
    m_oidCreator = CObjectId::INVALID_OID.GetId();
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget);
    if (pTarget == NULL)
    {
        return FALSE;
    }
    CExoString sVisualEffect(m_nVisualEffect);
    m_nShakeType = 0;
    m_nShakeDelay = 0;
    m_nShakeDuration = 0;
    m_nRumblePattern = RUMBLE_PATTERN_NONE;
    m_fRumbleCutOff = 0.0f;
    m_fRumbleRadius = 0.0f;
    m_nHardCodedEffectClass = HARDCODED_EFFECT_NONE;
    m_bHasDuration = FALSE;
    m_pArea = NULL;
    if (pTarget->GetAnimBase())
    {
        CAurObject* pModel = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
        if (pModel && !pModel->GetPart(m_sTargetNode.CStr()))
        {
            m_sTargetNode = "root";
        }
    }
    cModel.CopyToString(sModel);
    if (sModel.GetLength() > 0)
    {
        m_pModel = NewCAurObject(sModel.CStr(), "fxnode", NULL, NULL, NULL);
        if (m_pModel == NULL)
        {
            EXOWARNING(FALSE, "CVisualEffect::LoadVisualEffect: Failed to load visual effect.");
            return FALSE;
        }
        m_bVisualEffectDone = FALSE;
        m_pModel->SetLightPriority(LIGHT_PRIORITY_VISUAL_EFFECT);
        m_pModel->DisableFog();
    }
    m_vOffset = Vector(0.0f, 0.0f, 0.0f);
    m_nDuration = 0;
    m_nHardCodedEffectTime = HARDCODED_CESSATION_TIME;
    m_bVisualEffectStopped = TRUE;
    m_bRumblePerformed = FALSE;
    ReportEffectLodability();
    return TRUE;
}

// PC 0x00512AD0
void CVisualEffect::UnloadVisualEffect()
{
    UnloadHardCodedVisualEffect();
    if (m_pAnimBase)
    {
        m_pAnimBase->UnloadModel(ANIMBASE_MODEL_BODY);
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }
    if (m_pArea == NULL && m_pModel)
    {
        delete m_pModel;
        m_pModel = NULL;
    }
}

// PC 0x005132F0
BOOL CVisualEffect::ShowVisualEffect(BOOL bForce)
{
    if (!bForce && m_bVisualEffectShown)
    {
        return TRUE;
    }
    if (m_pArea)
    {
        if (m_pAnimBase)
        {
            m_pAnimBase->AttachToScene(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene());
        }
    }
    else
    {
        CGameObject* pTarget = GetTargetGameObject();
        if (pTarget && pTarget->GetAnimBase())
        {
            CAurObject* pTargetModel = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            if (pTargetModel)
            {
                if (m_pModel)
                {
                    AttachVFXModelToTargetModel(m_pModel, pTargetModel, m_sTargetNode);
                }
                if (m_pEffectModel)
                {
                    m_pEffectModel->AttachToScene(pTargetModel->GetScene(), ATTACH_FLAGS);
                    m_pEffectModel->AttachToObject(pTargetModel, "root", 0, 0);
                }
            }
        }
    }
    m_bVisualEffectShown = TRUE;
    m_bAttached = TRUE;
    ApplyHardCodedVisualEffect();
    return TRUE;
}

// Dead code: not in the PC executable
void CVisualEffect::HideVisualEffect()
{
    if (m_bVisualEffectShown)
    {
        if (m_pModel)
        {
            m_pModel->AttachToObject(NULL, NULL, 0, ATTACH_FLAGS);
            m_pModel->AttachToScene(NULL, ATTACH_FLAGS);
        }
        RemoveBeam();
        RemoveHardCodedVisualEffect();
        m_bVisualEffectShown = FALSE;
        m_bAttached = FALSE;
    }
}

// PC 0x00511C70
BOOL CVisualEffect::IsDone()
{
    return m_nShakeDuration == 0 && m_bVisualEffectDone && m_bHardCodedEffectDone && m_nHardCodedEffectState == HARDCODED_STATE_NONE;
}

// PC 0x00511CA0
void CVisualEffect::RemoveBeam()
{
    if (m_pEffectModel)
    {
        m_pEffectModel->AttachToObject(NULL, NULL, 0, ATTACH_FLAGS);
        m_pEffectModel->AttachToScene(NULL, ATTACH_FLAGS);
    }
}

// PC 0x00513400
void CVisualEffect::StartVisualEffect()
{
    float fTime;
    float fLength;
    BOOL bDone = TRUE;

    if (m_bVisualEffectStopped && !m_bHardCodedEffectDone)
    {
        m_nAnimationTime = 0;
        if (m_pModel)
        {
            bDone = FALSE;
            if (m_pModel->PlayAnimation("impact", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL))
            {
                m_nAnimationState = VISUAL_EFFECT_IMPACT;
                m_pModel->GetAnimation("impact", &fTime, &fLength);
                m_nAnimationTime = (unsigned long)(fLength * MILLISECONDS);
                if (!m_bDeletedByLod)
                {
                    g_pExoSound->Play3DOneShotCue(m_sSound, GetPosition(), SOUND_CUE_ONE_SHOT);
                }
            }
            else if (m_bHasDuration == TRUE)
            {
                m_nAnimationState = VISUAL_EFFECT_DURATION;
                m_pModel->PlayAnimation("duration", 1.0f, 0, 0.0f, -1.0f, NULL);
                if (!m_bDeletedByLod)
                {
                    g_pExoSound->Play3DCue(&m_cSoundCue, m_sSound, GetPosition(), SOUND_CUE_LOOP);
                }
            }
            else
            {
                m_nAnimationState = VISUAL_EFFECT_IMPACT;
                m_nAnimationTime = IMPACT_FALLBACK_TIME;
            }
        }
        m_nHardCodedEffectState = HARDCODED_STATE_NONE;
        UnloadHardCodedVisualEffect();
        if (m_nHardCodedEffectClass == HARDCODED_EFFECT_BEAM)
        {
            LoadBeam();
        }
        ApplyHardCodedVisualEffect();
        if (m_nHardCodedEffectClass != HARDCODED_EFFECT_NONE)
        {
            if (!m_bHasDuration)
            {
                m_nHardCodedEffectState = HARDCODED_STATE_TIMED;
                m_nHardCodedEffectTime = HARDCODED_CESSATION_TIME;
            }
            else
            {
                m_nHardCodedEffectState = HARDCODED_STATE_DURATION;
            }
            bDone = FALSE;
        }
        m_bVisualEffectStopped = FALSE;
        if (bDone)
        {
            m_bHardCodedEffectDone = TRUE;
        }
        if (m_nRumblePattern != RUMBLE_PATTERN_NONE && !m_bRumblePerformed)
        {
            BOOL bPlayer = FALSE;
            float fRadius = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPersonalSpace() + m_fRumbleRadius;
            if (GetTargetGameObject() && GetTargetGameObject()->AsCPlayerCreature())
            {
                bPlayer = TRUE;
            }
            BOOL bRumble = FALSE;
            if (m_fRumbleRadius > 0.0f)
            {
                if (bPlayer)
                {
                    bRumble = TRUE;
                }
                else
                {
                    Vector vDistance = GetPosition() - g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.GetPosition();
                    if (vDistance.m_fX * vDistance.m_fX + vDistance.m_fY * vDistance.m_fY + vDistance.m_fZ * vDistance.m_fZ < pow(fRadius, 2))
                    {
                        bRumble = TRUE;
                    }
                }
            }
            else if (bPlayer)
            {
                bRumble = TRUE;
            }
            if (bRumble)
            {
                g_pAppBase->GetControllerRumble()->PlayRumblePattern(m_nRumblePattern, TRUE, m_nVisualEffect >= VFX_FORCED_RUMBLE_FIRST && m_nVisualEffect <= VFX_FORCED_RUMBLE_LAST);
                m_bRumblePerformed = TRUE;
            }
        }
        ReportEffectLodability();
    }
}

// Dead code: not in the PC executable
BOOL CVisualEffect::LodAllowsSound()
{
    return !m_bDeletedByLod;
}

// Dead code: not in the PC executable
BOOL CVisualEffect::LoadHardCodedVisualEffect()
{
    if (m_nHardCodedEffectClass == HARDCODED_EFFECT_BEAM)
    {
        LoadBeam();
    }
    return TRUE;
}

// Dead code: not in the PC executable
int CVisualEffect::GetHardCodedImpactLength()
{
    if (m_nHardCodedEffectClass == HARDCODED_EFFECT_NONE)
    {
        return 0;
    }
    return IMPACT_FALLBACK_TIME;
}

// PC 0x00513710
void CVisualEffect::StopVisualEffect(BOOL bRemoveAll)
{
    float fTime;
    float fLength;

    if (m_bInLodList)
    {
        CEffectLodManager::RemoveLodEffect(this);
        m_bInLodList = FALSE;
    }
    if (bRemoveAll)
    {
        m_nReferenceCount = 0;
    }
    else
    {
        if (m_nReferenceCount)
        {
            m_nReferenceCount--;
        }
        if (m_nReferenceCount)
        {
            return;
        }
    }
    if (m_bVisualEffectStopped)
    {
        m_bHardCodedEffectDone = TRUE;
        return;
    }
    m_bVisualEffectStopped = TRUE;
    m_bHardCodedEffectDone = TRUE;
    m_nAnimationTime = 0;
    if (m_pModel)
    {
        m_pModel->GetAnimation("cessation", &fTime, &fLength);
        if (m_pModel->PlayAnimation("cessation", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL))
        {
            m_nAnimationState = VISUAL_EFFECT_CESSATION;
            m_nAnimationTime = (unsigned long)(fLength * MILLISECONDS);
        }
        else
        {
            m_bVisualEffectDone = TRUE;
            m_bFading = TRUE;
        }
    }
    else
    {
        m_bFading = TRUE;
    }
    RemoveHardCodedVisualEffect();
    UnloadHardCodedVisualEffect();
    m_nHardCodedEffectState = HARDCODED_STATE_NONE;
    g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget);
    CExoString sVisualEffect(m_nVisualEffect);
    if (!m_bDeletedByLod)
    {
        g_pExoSound->Play3DOneShotCue(m_sSound, GetPosition(), 0);
    }
    m_cSoundCue.Stop(TRUE);
    if (!m_bAttached)
    {
        DetachVisualEffect();
    }
}

//
//
// PC 0x005138D0
void CVisualEffect::KillVisualEffect()
{
    if (m_nHardCodedEffectClass != HARDCODED_EFFECT_NONE)
    {
        RemoveHardCodedVisualEffect();
    }
    UnloadVisualEffect();
    m_nHardCodedEffectState = HARDCODED_STATE_NONE;
    m_cSoundCue.Stop(TRUE);
}

// PC 0x00513000
void CVisualEffect::ApplyHardCodedVisualEffect()
{
    if (m_bVisualEffectShown && !m_bHardCodedEffectApplied)
    {
        switch (m_nHardCodedEffectClass)
        {
        case HARDCODED_EFFECT_ENVIRONMENT_MAP:
            ApplyEnvironmentMap();
            m_bHardCodedEffectApplied = TRUE;
            break;
        case HARDCODED_EFFECT_BEAM:
            ApplyBeam();
            m_bHardCodedEffectApplied = TRUE;
            break;
        case HARDCODED_EFFECT_TEXTURE:
            ApplyTextureReplace();
            m_bHardCodedEffectApplied = TRUE;
            break;
        case HARDCODED_EFFECT_BUMPED_OUT_SHELL:
            ApplyBumpedOutShell();
            m_bHardCodedEffectApplied = TRUE;
            break;
        case HARDCODED_EFFECT_MOTION_BLUR:
            ApplyMotionBlur();
            m_bHardCodedEffectApplied = TRUE;
            break;
        }
    }
}

// PC 0x005130A0
void CVisualEffect::RemoveHardCodedVisualEffect()
{
    if (!m_bVisualEffectShown || !m_bHardCodedEffectApplied)
    {
        return;
    }
    switch (m_nHardCodedEffectClass)
    {
    case HARDCODED_EFFECT_ENVIRONMENT_MAP:
        RemoveEnvironmentMap();
        break;
    case HARDCODED_EFFECT_BEAM:
        RemoveBeam();
        break;
    case HARDCODED_EFFECT_TEXTURE:
        RemoveTextureReplace();
        break;
    case HARDCODED_EFFECT_BUMPED_OUT_SHELL:
        RemoveBumpedOutShell();
        break;
    case HARDCODED_EFFECT_MOTION_BLUR:
        RemoveMotionBlur();
        break;
    default:
        return;
    }
    m_bHardCodedEffectApplied = FALSE;
}

// PC 0x00512B60
void CVisualEffect::ApplyTextureReplace()
{
    CExoString sTexture;
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget)
    {
        CAnimBase* pAnimBase = pTarget->GetAnimBase();
        if (pAnimBase)
        {
            pTarget->AsCCreature();
            pAnimBase->ReplaceTexture("", m_sProgTexture, FALSE, ANIMBASE_MODEL_BODY);
        }
    }
}

// PC 0x00512C20
void CVisualEffect::ApplyEnvironmentMap()
{
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget)
    {
        CAnimBase* pAnimBase = pTarget->GetAnimBase();
        if (pAnimBase)
        {
            pAnimBase->ReplaceTexture("", "", FALSE, ANIMBASE_MODEL_BODY);
            pAnimBase->SetEnvMap(1, FALSE, m_sProgTexture, ANIMBASE_MODEL_BODY);
        }
    }
}

// PC 0x00512CB0
void CVisualEffect::ApplyBeam()
{
    AttachBeam();
    m_pEffectModel->PlayAnimation("cast01", 1.0f, 0, 0.0f, -1.0f, NULL);
}

// PC 0x00512CE0
void CVisualEffect::RemoveTextureReplace()
{
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget)
    {
        CAnimBase* pAnimBase = pTarget->GetAnimBase();
        if (pAnimBase)
        {
            pAnimBase->RestoreTexture();
        }
    }
}

// PC 0x00512D20
void CVisualEffect::RemoveEnvironmentMap()
{
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget)
    {
        CAnimBase* pAnimBase = pTarget->GetAnimBase();
        if (pAnimBase)
        {
            pAnimBase->RestoreEnvMap();
            pAnimBase->RestoreTexture();
        }
    }
}

// PC 0x00513900
void CVisualEffect::Update()
{
    float fTime;
    float fLength;

    if (IsDone())
    {
        return;
    }
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget == NULL)
    {
        return;
    }
    m_nFrameTime = (unsigned long)((unsigned __int64)(g_pAppBase->GetFrameTime() * MILLISECONDS));
    BOOL bCameraShake = FALSE;
    if (m_nShakeType)
    {
        if (m_nShakeDelay > (int)m_nFrameTime)
        {
            m_nShakeDelay -= m_nFrameTime;
        }
        else
        {
            int nRow = g_pRules->GetVisualEffectRowIndex(m_nVisualEffect);
            g_pRules->Get2DArrays()->Get2DA(TWODA_VISUALEFFECTS)->GetINTEntry(nRow, "CameraShake", &bCameraShake);
            if (m_nShakeDuration > (int)m_nFrameTime - m_nShakeDelay)
            {
                m_nShakeDuration -= m_nFrameTime - m_nShakeDelay;
                m_nShakeDelay = 0;
                CBehaviourCamera* pCamera = (CBehaviourCamera*)g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1);
                if (!pCamera->IsShakeTimed())
                {
                    pCamera->Shake(m_nShakeType, 0, m_nShakeDuration);
                }
            }
            else
            {
                m_nShakeDelay = 0;
                m_nShakeDuration = 0;
            }
        }
    }
    if (m_nHardCodedEffectState == HARDCODED_STATE_TIMED)
    {
        if (m_nHardCodedEffectTime <= m_nFrameTime)
        {
            m_nHardCodedEffectTime = 0;
            RemoveHardCodedVisualEffect();
            UnloadHardCodedVisualEffect();
            m_nHardCodedEffectState = HARDCODED_STATE_NONE;
            m_bHardCodedEffectDone = TRUE;
        }
        else
        {
            m_nHardCodedEffectTime -= m_nFrameTime;
            if (m_bVisualEffectShown && m_bAttached && !m_bHardCodedEffectDone && m_nHardCodedEffectClass == HARDCODED_EFFECT_MOTION_BLUR)
            {
                UpdateMotionBlur();
            }
        }
    }
    else if (m_nHardCodedEffectState == HARDCODED_STATE_DURATION)
    {
        if (m_bVisualEffectShown && m_bAttached && !m_bHardCodedEffectDone && m_nHardCodedEffectClass == HARDCODED_EFFECT_MOTION_BLUR)
        {
            UpdateMotionBlur();
        }
    }
    if (m_nAnimationTime > 0)
    {
        if (m_nAnimationTime > m_nFrameTime)
        {
            m_nAnimationTime -= m_nFrameTime;
        }
        else
        {
            m_nAnimationTime = 0;
            if (m_nAnimationState == VISUAL_EFFECT_IMPACT)
            {
                if (m_bHasDuration)
                {
                    m_nAnimationState = VISUAL_EFFECT_DURATION;
                    m_pModel->PlayAnimation("duration", 1.0f, 0, 0.0f, -1.0f, NULL);
                    if (!m_bDeletedByLod)
                    {
                        g_pExoSound->Play3DCue(&m_cSoundCue, m_sSound, GetPosition(), SOUND_CUE_LOOP);
                    }
                    if (m_nDuration)
                    {
                        m_nAnimationTime = m_nDuration;
                        m_bFading = TRUE;
                    }
                }
                else
                {
                    m_nFadeTime = FADE_TIME;
                    m_bHardCodedEffectDone = TRUE;
                    m_bFading = TRUE;
                }
            }
            else if (m_nAnimationState == VISUAL_EFFECT_DURATION)
            {
                if (m_nReferenceCount == 0)
                {
                    m_pModel->GetAnimation("cessation", &fTime, &fLength);
                    if (m_pModel->PlayAnimation("cessation", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL))
                    {
                        m_nAnimationState = VISUAL_EFFECT_CESSATION;
                        m_nAnimationTime = (unsigned long)(fLength * MILLISECONDS);
                        if (!m_bDeletedByLod)
                        {
                            g_pExoSound->Play3DOneShotCue(m_sSound, GetPosition(), 0);
                        }
                        m_cSoundCue.Stop(TRUE);
                    }
                }
            }
            else if (m_nAnimationState == VISUAL_EFFECT_CESSATION)
            {
                m_nFadeTime = FADE_TIME;
                m_bHardCodedEffectDone = TRUE;
                m_bFading = TRUE;
            }
        }
    }
    if (!bCameraShake)
    {
        m_cSoundCue.SetPosition(GetPosition());
    }
    if (m_bFading && !m_bVisualEffectDone)
    {
        if (m_nFadeTime <= m_nFrameTime)
        {
            m_bVisualEffectDone = TRUE;
        }
        else
        {
            m_nFadeTime -= m_nFrameTime;
        }
    }
}

// Dead code: not in the PC executable
void CVisualEffect::UpdateHardCodedVisualEffect()
{
    if (m_nHardCodedEffectClass == HARDCODED_EFFECT_MOTION_BLUR)
    {
        UpdateMotionBlur();
    }
}

// Dead code: not in the PC executable
void CVisualEffect::SetEffectDone()
{
    m_nFadeTime = FADE_TIME;
}

// Dead code: not in the PC executable
int CVisualEffect::GetHardCodedCessationLength()
{
    if (m_nHardCodedEffectClass == HARDCODED_EFFECT_NONE)
    {
        return 0;
    }
    return HARDCODED_CESSATION_TIME;
}

// PC 0x00511CD0
BOOL CVisualEffect::LoadBeam()
{
    m_pEffectModel = NewCAurObject(m_sProgModel.CStr(), "fxbeam", NULL, NULL, NULL);
    if (m_pEffectModel == NULL)
    {
        return FALSE;
    }
    m_pEffectModel->SetLightPriority(LIGHT_PRIORITY_VISUAL_EFFECT);
    m_pEffectModel->DisableFog();
    return TRUE;
}

// Dead code: not in the PC executable
void CVisualEffect::RestoreObjectPosition()
{
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget)
    {
        pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetPartLocalPosition("root", Vector(0.0f, 0.0f, 0.0f), Quaternion());
    }
}

// Dead code: not in the PC executable
void CVisualEffect::EnableHardCodedEffectShadow(BOOL bEnable)
{
    if (m_pEffectModel)
    {
        m_bHardCodedEffectShadow = bEnable != FALSE;
    }
}

// PC 0x00511D20
void CVisualEffect::UnloadHardCodedVisualEffect()
{
    if (m_pEffectModel)
    {
        m_pEffectModel->AttachToObject(NULL, NULL, 0, ATTACH_FLAGS);
        m_pEffectModel->AttachToScene(NULL, ATTACH_FLAGS);
        delete m_pEffectModel;
        m_pEffectModel = NULL;
    }
}

// PC 0x00511D60
CGameObject* CVisualEffect::GetTargetGameObject()
{
    return g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget);
}

// Dead code: not in the PC executable
CGameObject* CVisualEffect::GetSourceGameObject()
{
    return g_pAppBase->GetCampaign()->GetGameObject(m_oidCreator);
}

// PC 0x00511D80
void CVisualEffect::DetachVisualEffect()
{
    m_bAttached = FALSE;
    if (m_pArea == NULL && m_pModel)
    {
        m_pModel->AttachToObject(NULL, NULL, 0, ATTACH_FLAGS);
        m_pModel->AttachToScene(NULL, ATTACH_FLAGS);
    }
    RemoveBeam();
}

// PC 0x00513140
void CVisualEffect::ReAttachVisualEffect()
{
    CExoString sNode;
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget == NULL)
    {
        return;
    }
    CAurObject* pTargetModel = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    if (pTargetModel)
    {
        m_bAttached = TRUE;
        if (m_pArea == NULL && m_pModel)
        {
            AttachVFXModelToTargetModel(m_pModel, pTargetModel, m_sTargetNode);
        }
        if (m_pEffectModel)
        {
            if (m_nHardCodedEffectClass != HARDCODED_EFFECT_BEAM)
            {
                m_pEffectModel->AttachToObject(pTargetModel, m_sTargetNode.CStr(), 0, 0);
            }
            else
            {
                ApplyBeam();
            }
        }
        switch (m_nHardCodedEffectClass)
        {
        case HARDCODED_EFFECT_TEXTURE:
            ApplyTextureReplace();
            break;
        case HARDCODED_EFFECT_ENVIRONMENT_MAP:
            ApplyEnvironmentMap();
            break;
        case HARDCODED_EFFECT_BUMPED_OUT_SHELL:
            ApplyBumpedOutShell();
            break;
        }
    }
}

// PC 0x00511DF0
void CVisualEffect::AttachBeam()
{
    CGameObject* pTarget = GetTargetGameObject();
    CGameObject* pCreator = g_pAppBase->GetCampaign()->GetGameObject(m_oidCreator);
    if (pTarget && pCreator && m_pEffectModel)
    {
        m_pEffectModel->AttachToObject(pCreator->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY), m_sCreatorNode.CStr(), 0, 0);
        m_pEffectModel->ReattachReference(pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY), m_sTargetNode.CStr());
    }
}

// PC 0x00511EB0
void CVisualEffect::ApplyBumpedOutShell()
{
    m_nBumpedOutAlpha = BUMPED_OUT_ALPHA;
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget)
    {
        CAnimBase* pAnimBase = pTarget->GetAnimBase();
        if (pAnimBase)
        {
            pAnimBase->EnableBumpedOutShell(m_sProgTexture, BUMPED_OUT_SCALE);
        }
    }
}

// PC 0x00511F20
void CVisualEffect::RemoveBumpedOutShell()
{
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget))
    {
        CAnimBase* pAnimBase = g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget)->GetAnimBase();
        if (pAnimBase)
        {
            pAnimBase->DisableBumpedOutShell();
        }
    }
}

// PC 0x00511F80
void CVisualEffect::ApplyMotionBlur()
{
    CGameObject* pTarget = GetTargetGameObject();
    if (pTarget)
    {
        m_nMotionBlurVFXCount++;
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if ((pPlayer == NULL || pPlayer->GetId() == pTarget->GetId()) && m_nMotionBlurVFXCount == 1)
        {
            CAurRenderOptions::SetAccumulationRatio(MOTION_BLUR_RATIO);
            AurEnableSpeedBlur();
        }
    }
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

// PC 0x00511FF0
void CVisualEffect::RemoveMotionBlur()
{
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget))
    {
        m_nMotionBlurVFXCount--;
        if (m_nMotionBlurVFXCount < 0)
        {
            EXOWARNING(FALSE, "CVisualEffect::RemoveMotionBlur(): Motion blur count is negative somehow...Capping at 0...I suppose you should tell Howard about this...");
            m_nMotionBlurVFXCount = 0;
        }
        if (m_nMotionBlurVFXCount == 0)
        {
            AurDisableSpeedBlur();
        }
    }
}

// PC 0x00512D70
void CVisualEffect::AttachVFXModelToTargetModel(CAurObject* pEffectModel, CAurObject* pTargetModel, const CExoString& sNode)
{
    BOOL bOrientationOff;
    int nRow = g_pRules->GetVisualEffectRowIndex(m_nVisualEffect);
    if (!g_pRules->Get2DArrays()->GetVisualEffectTable()->GetINTEntry(nRow, "OrientationOff", &bOrientationOff))
    {
        bOrientationOff = FALSE;
    }
    if (pTargetModel)
    {
        pEffectModel->AttachToScene(pTargetModel->GetScene(), ATTACH_FLAGS);
    }
    if (bOrientationOff)
    {
        Quaternion qOrientation;
        Vector vPosition(0.0f, 0.0f, 0.0f);
        pEffectModel->AttachToObject(pTargetModel, sNode.CStr(), ATTACH_FLAGS, 0);
        pEffectModel->GetPartPosition("root", &vPosition, &qOrientation);
        pEffectModel->SetPartPosition("root", vPosition, Quaternion(1.0f, 0.0f, 0.0f, 0.0f));
    }
    else
    {
        pEffectModel->AttachToObject(pTargetModel, sNode.CStr(), 0, 0);
    }
}

// PC 0x00512060
BOOL CVisualEffect::Reapply_IncrementReferenceCount(unsigned long nDuration)
{
    if (nDuration == 0)
    {
        m_nReferenceCount++;
    }
    else
    {
        switch (m_nAnimationState)
        {
        case VISUAL_EFFECT_IMPACT:
            nDuration = max(m_nDuration, nDuration);
            m_nDuration = nDuration;
            break;
        case VISUAL_EFFECT_DURATION:
            if (m_nDuration)
            {
                nDuration = max(m_nAnimationTime, nDuration);
                m_nAnimationTime = nDuration;
                m_nDuration = nDuration;
            }
            else
            {
                m_nAnimationTime = nDuration;
                m_bFading = TRUE;
                m_nDuration = nDuration;
            }
            break;
        default:
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x005120E0
Vector CVisualEffect::GetPosition()
{
    if (m_pAnimBase)
    {
        return m_pAnimBase->GetPosition();
    }
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget))
    {
        return g_pAppBase->GetCampaign()->GetGameObject(m_oidTarget)->GetPosition();
    }
    return Vector(0.0f, 0.0f, 0.0f);
}

// PC 0x005121B0
void CVisualEffect::ReportEffectLodability()
{
    if (!m_bInLodList && CEffectLodManager::IsEffectLodEnabled())
    {
        m_bDeletedByLod = FALSE;
        if (m_eLod == EFFECT_LOD_HIGH)
        {
            m_eLod = EFFECT_LOD_NEVER;
        }
        else if (m_eLod == EFFECT_LOD_LOW)
        {
            m_eLod = EFFECT_LOD_ALWAYS;
        }
        if (m_eLod == EFFECT_LOD_ALWAYS)
        {
            CEffectLodManager::AddLodEffect(this);
            m_bInLodList = TRUE;
            m_bLodReported = FALSE;
            CEffectLodManager::PruneLodEffectList();
            m_bLodReported = TRUE;
        }
    }
}

// PC 0x00512230
void CVisualEffect::SetDeletedByLod()
{
    if (m_bInLodList)
    {
        m_bInLodList = FALSE;
        if (m_bLodReported)
        {
            m_bDeletedByLod = TRUE;
            m_pVisualEffects->Destroy(m_nVisualEffect);
        }
    }
}

// PC 0x00513280
void CVisualEffect::UpdateMotionBlur()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        CGameObject* pTarget = GetTargetGameObject();
        if (pTarget)
        {
            BOOL bNotControlled = FALSE;
            if (pTarget->GetId() != pPlayer->GetId())
            {
                bNotControlled = TRUE;
            }
            pTarget->AsCCreature();
            if (bNotControlled)
            {
                RemoveHardCodedVisualEffect();
                return;
            }
        }
        ApplyHardCodedVisualEffect();
    }
}
