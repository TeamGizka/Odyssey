///////////////////////////////////////////////////////////////////////////////
//  ccrusteffect.cpp
//  An effect drawn as a crust over a creature's model: the models it is made
//  of, its states from impact to cessation, and the lists of those in play.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdio.h>
#include <windows.h>
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurscene.h"
#include "../exosound/exosound.h"
#include "ccrusteffect.h"
#include "ampeffect.h"
#include "canimbase.h"
#include "cappbase.h"
#include "carea.h"
#include "cbehaviourcamera.h"
#include "ccampaign.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "ceffectlodmanager.h"
#include "cgameeffect.h"
#include "cgameoptions.h"
#include "controllerrumble.h"
#include "cplayercreature.h"
#include "crules.h"

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

#define MAX_CRUST_EFFECTS           500
#define FIRST_CRUST_EFFECT          2
#define VISUAL_EFFECT_WILDCARD_MODEL 1
#define ATTACH_FLAG_REFERENCE       1
#define ATTACH_FLAG_LOOP            2
#define ATTACH_FLAGS                (ATTACH_FLAG_REFERENCE | ATTACH_FLAG_LOOP)
#define ANIMATION_FLAGS_ONCE        65
#define ANIMATION_FLAGS_LOOP        64
#define SOUND_CUE_LOOP              1
#define SOUND_CUE_ONE_SHOT          2
#define SOUND_CUE_CESSATION         3
#define RUMBLE_PATTERN_NONE         -1
#define EFFECT_NONE                 -1
#define MATERIAL_NONE               -1
#define MATERIAL_COLUMN             1
#define AUR_BEHAVIOR_CAMERA         4200
#define MILLISECONDS                1000.0f
#define REPOSITION_DISTANCE         0.25f
#define GROUND_CHECK_HEIGHT         10.0f
#define DEGREES_TO_RADIANS          0.017453292f

// The effects of low detail that play all the same
#define CRUST_EFFECT_LOW_KEPT_FIRST 19
#define CRUST_EFFECT_LOW_KEPT_SECOND 41

int enable_crusteffects = TRUE;

#define VISUALEFFECTS_COLUMN_MODEL                0
#define VISUALEFFECTS_COLUMN_RUMBLE_PATTERN       1
#define VISUALEFFECTS_COLUMN_RUMBLE_CUT_OFF       2
#define VISUALEFFECTS_COLUMN_RUMBLE_RADIUS        3
#define VISUALEFFECTS_COLUMN_SHAKE_TYPE           4
#define VISUALEFFECTS_COLUMN_SHAKE_DELAY          5
#define VISUALEFFECTS_COLUMN_SHAKE_DURATION       6
#define VISUALEFFECTS_COLUMN_SOUND                7
#define VISUALEFFECTS_COLUMN_AMP_EFFECT           8
#define VISUALEFFECTS_COLUMN_ORIENT_WITH_GROUND   9
#define VISUALEFFECTS_COLUMN_LOW_GORE_MODEL       10
#define AMPEFFECTS_COLUMN_FILE                    0
#define AMPEFFECTS_COLUMN_BLEND_TIME              1

int CCrustEffect::m_pVisualEffectColumnIndexLUT[11] = { 0 };
int CCrustEffect::m_pAmpEffectColumnIndexLUT[2] = { 0 };
int CCrustEffect::m_nNumActive = 0;
CExoArrayList<CCrustEffect*> CCrustEffect::m_lstPendingEffects;
CExoArrayList<CCrustEffect*> CCrustEffect::m_lstPostponedEffects;
CExoArrayList<CCrustEffect*> CCrustEffect::m_lstActiveEffects;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
char* ApplyPlayerCrustEffect(char* sArguments)
{
    int nEffect;
    if (!sArguments)
    {
        return "Need to specify EffectID and Duration (ms)";
    }
    int nDuration = -1;
    if (sscanf(sArguments, "%d %d", &nEffect, &nDuration) > 0 && CCrustEffect::Create(nEffect, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId(), EFFECT_LOD_NEVER, nDuration, TRUE, FALSE, TRUE))
    {
        return "Crusty Player.";
    }
    return "Could not Create Effect.";
}

// Dead code: not in the PC executable
char* CCRUSTEFFECT_Reload2DAs(char* sArguments)
{
    g_pRules->Get2DArrays()->GetVisualEffectTable()->Unload2DArray();
    g_pRules->Get2DArrays()->GetVisualEffectTable()->Load2DArray();
    g_pRules->Get2DArrays()->GetCrustEffectsTable()->Unload2DArray();
    g_pRules->Get2DArrays()->GetCrustEffectsTable()->Load2DArray();
    g_pRules->Get2DArrays()->GetEffectsMaterialsTable()->Unload2DArray();
    g_pRules->Get2DArrays()->GetEffectsMaterialsTable()->Load2DArray();
    g_pRules->Get2DArrays()->GetSkeletonTable()->Unload2DArray();
    g_pRules->Get2DArrays()->GetSkeletonTable()->Load2DArray();
    return "Reloaded.";
}

// Dead code: not in the PC executable
char* CCRUSTEFFECT_CancelEffect(char* sArguments)
{
    CCrustEffect::FinishAllEffects(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId());
    return "Effects Finished.";
}

// Dead code: not in the PC executable
char* CCRUSTEFFECT_ViewEffect(char* sArguments)
{
    int nEffect;
    int nDuration;
    CCRUSTEFFECT_Reload2DAs(sArguments);
    if (sscanf(sArguments, "%d %d", &nEffect, &nDuration) == 1)
    {
        nDuration = -1;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CCrustEffect::FinishAllEffects(pPlayer->GetId());
    if (!CCrustEffect::Create(nEffect, pPlayer->GetId(), EFFECT_LOD_NEVER, nDuration, TRUE, FALSE, TRUE))
    {
        return "Could not Create Effect.";
    }
    return "Crusty Player.";
}

CCrustVisualEffect::CCrustVisualEffect()  // PC 0x00501970
{
    m_pModel = NULL;
    m_fRumbleCutOff = 0.0f;
    m_fRumbleRadius = 0.0f;
    m_nShakeType = 0;
    m_nShakeDelay = 0;
    m_nShakeDuration = 0;
    m_bHasSound = FALSE;
    m_bOrientWithGround = FALSE;
    m_nRumblePattern = RUMBLE_PATTERN_NONE;
    m_nMaterial = MATERIAL_NONE;
}

// PC 0x00501A00
CCrustVisualEffect::~CCrustVisualEffect()
{
    CAmpEffect::Remove(m_cAmpEffect);
    m_cSoundCue.Stop(TRUE);
    if (m_pModel)
    {
        delete m_pModel;
    }
}

// PC 0x00501A90
CCreature* CCrustEffect::GetTargetCreature()
{
    return g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
}

// PC 0x005031C0
CCrustEffect::CCrustEffect()
{
    m_lstVisualEffects.SetSize(0);
    m_nEffect = EFFECT_NONE;
    m_nDuration = 0;
    m_nState = CRUST_STATE_NONE;
    m_nSoundIndex = -1;
    m_nStartTime = 0;
    m_pCessationEffect = NULL;
    m_pImpactEffect = NULL;
    m_pDurationEffect = NULL;
    m_bTargetGone = FALSE;
    m_bPositional = FALSE;
    m_bDurationFromAnimation = FALSE;
    m_bPostponeable = TRUE;
    m_eLod = EFFECT_LOD_HIGH;
    m_sCessationAnimation = "cessation";
    m_nCessationSoundFlags = 0;
    m_bInLodList = FALSE;
    m_bDeletedByLod = FALSE;
    m_nAttachFlags = ATTACH_FLAG_LOOP;
    m_nNumActive++;
}

// PC 0x00503C30
CCrustEffect::~CCrustEffect()
{
    Deactivate();
    DeleteVisualEffects();
    m_cSoundCue.Stop(TRUE);
    m_nNumActive--;
}

// Dead code: not in the PC executable
void CCrustEffect::UpdateAnimationSpeeds()
{
}

// PC 0x00501AB0
void CCrustEffect::InitializeColumnIndexLUTs()
{
    C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_VISUALEFFECTS);
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_MODEL] = p2DA->GetColumnIndex("Model");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_RUMBLE_PATTERN] = p2DA->GetColumnIndex("RumblePattern");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_RUMBLE_CUT_OFF] = p2DA->GetColumnIndex("RumbleCutOff");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_RUMBLE_RADIUS] = p2DA->GetColumnIndex("RumbleRadius");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SHAKE_TYPE] = p2DA->GetColumnIndex("ShakeType");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SHAKE_DELAY] = p2DA->GetColumnIndex("ShakeDelay");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SHAKE_DURATION] = p2DA->GetColumnIndex("ShakeDuration");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SOUND] = p2DA->GetColumnIndex("Sound");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_AMP_EFFECT] = p2DA->GetColumnIndex("AmpEffect");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_ORIENT_WITH_GROUND] = p2DA->GetColumnIndex("OrientWithGround");
    m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_LOW_GORE_MODEL] = p2DA->GetColumnIndex("LowGoreModel");

    p2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_AMPEFFECTS);
    m_pAmpEffectColumnIndexLUT[AMPEFFECTS_COLUMN_FILE] = p2DA->GetColumnIndex("File");
    m_pAmpEffectColumnIndexLUT[AMPEFFECTS_COLUMN_BLEND_TIME] = p2DA->GetColumnIndex("BlendTime");
}

// PC 0x00501F30
CCrustVisualEffect* CCrustEffect::LoadVisualEffect(int nVisualEffect, int nMaterial, BOOL bSound)
{
    CExoString sModel;
    CCrustVisualEffect* pEffect = NULL;
    CExoString sLowGoreModel;
    C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_VISUALEFFECTS);
    int nRow = g_pRules->GetVisualEffectRowIndex(nVisualEffect);

    p2DA->GetCExoStringEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_LOW_GORE_MODEL], &sLowGoreModel);
    p2DA->GetCExoStringEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_MODEL], &sModel);
    if (!g_pAppBase->GetGameOptions()->m_bGore && !sLowGoreModel.IsEmpty())
    {
        sModel = sLowGoreModel;
        OutputDebugStringA("LoadVisualEffect: LOW GORE MODEL\n");
    }
    if (sModel.IsEmpty())
    {
        return pEffect;
    }

    pEffect = new CCrustVisualEffect();
    if (!p2DA->GetINTEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_RUMBLE_PATTERN], &pEffect->m_nRumblePattern))
    {
        pEffect->m_nRumblePattern = RUMBLE_PATTERN_NONE;
    }
    if (!p2DA->GetFLOATEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_RUMBLE_CUT_OFF], &pEffect->m_fRumbleCutOff))
    {
        pEffect->m_fRumbleCutOff = 0.0f;
    }
    if (!p2DA->GetFLOATEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_RUMBLE_RADIUS], &pEffect->m_fRumbleRadius))
    {
        pEffect->m_fRumbleRadius = 0.0f;
    }
    if (!p2DA->GetINTEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SHAKE_TYPE], &pEffect->m_nShakeType))
    {
        pEffect->m_nShakeType = 0;
    }
    if (!p2DA->GetINTEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SHAKE_DELAY], &pEffect->m_nShakeDelay))
    {
        pEffect->m_nShakeDelay = 0;
    }
    if (!p2DA->GetINTEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SHAKE_DURATION], &pEffect->m_nShakeDuration))
    {
        pEffect->m_nShakeDuration = 0;
    }
    p2DA->GetINTEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_ORIENT_WITH_GROUND], &pEffect->m_bOrientWithGround);
    if (bSound)
    {
        p2DA->GetCExoStringEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_SOUND], &pEffect->m_sSound);
        pEffect->m_bHasSound = TRUE;
    }

    pEffect->m_pModel = NewCAurObject(sModel.CStr(), "CrustEffect", NULL, NULL, NULL);
    if (pEffect->m_pModel == NULL)
    {
        delete pEffect;
        return NULL;
    }

    int nAmpEffect = 0;
    p2DA->GetINTEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_AMP_EFFECT], &nAmpEffect);
    if (nAmpEffect > 0)
    {
        C2DA* pAmpEffects = g_pRules->Get2DArrays()->Get2DA(TWODA_AMPEFFECTS);
        CExoString sFile;
        pAmpEffects->GetCExoStringEntry(nAmpEffect, m_pAmpEffectColumnIndexLUT[AMPEFFECTS_COLUMN_FILE], &sFile);
        if (!sFile.IsEmpty())
        {
            float fBlendTime = 0.0f;
            pAmpEffects->GetFLOATEntry(nAmpEffect, m_pAmpEffectColumnIndexLUT[AMPEFFECTS_COLUMN_BLEND_TIME], &fBlendTime);
            pEffect->m_cAmpEffect = sFile;
            CAmpEffect::Create(pEffect->m_cAmpEffect, fBlendTime);
        }
    }

    C2DA* pMaterials = g_pRules->Get2DArrays()->GetEffectsMaterialsTable();
    if (nMaterial >= 0 && pMaterials)
    {
        CExoString sMaterial;
        if (pMaterials->GetCExoStringEntry(nMaterial, MATERIAL_COLUMN, &sMaterial))
        {
            pEffect->m_pModel->SetLocalMaterial(sMaterial.CStr());
        }
    }
    pEffect->m_nMaterial = nMaterial;
    pEffect->m_cModel = sModel;
    return pEffect;
}

// PC 0x005022E0
CCrustVisualEffect* CCrustEffect::LoadVisualEffect(CResRef& cResRef, int nMaterial)
{
    CCrustVisualEffect* pEffect = new CCrustVisualEffect();
    pEffect->m_pModel = NewCAurObject(cResRef.GetResRefStr(), "CrustEffect", NULL, NULL, NULL);
    if (pEffect->m_pModel == NULL)
    {
        delete pEffect;
        return NULL;
    }

    C2DA* pMaterials = g_pRules->Get2DArrays()->GetEffectsMaterialsTable();
    if (nMaterial >= 0 && pMaterials)
    {
        CExoString sMaterial;
        if (pMaterials->GetCExoStringEntry(nMaterial, MATERIAL_COLUMN, &sMaterial))
        {
            pEffect->m_pModel->SetLocalMaterial(sMaterial.CStr());
        }
    }
    pEffect->m_nMaterial = nMaterial;
    pEffect->m_cModel = cResRef;
    return pEffect;
}

// PC 0x00504870
BOOL CCrustEffect::AddVisualEffect(CCreature* pCreature, int nVisualEffect, int nMaterial, CExoString& sNode)
{
    if (pCreature != NULL)
    {
        CCrustVisualEffect* pEffect = NULL;
        if (nVisualEffect == VISUAL_EFFECT_WILDCARD_MODEL)
        {
            CExoString sModel;
            CResRef cModel;
            g_pRules->Get2DArrays()->GetSkeletonTable()->GetCExoStringEntry(pCreature->GetAppearance()->GetSkeletonRow(), sNode, &sModel);
            cModel = sModel;
            if (cModel.IsValid()) pEffect = LoadVisualEffect(cModel, nMaterial);
        }
        else pEffect = LoadVisualEffect(nVisualEffect, nMaterial, FALSE);
        if (pEffect == NULL) return FALSE;
        pEffect->m_sNode = sNode;
        CAurObject* pModel = NULL;
        CAurPart* pPart = NULL;
        if (pCreature->GetAnimBase())
        {
            pModel = pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            if (pModel) pPart = (CAurPart*)pModel->GetPart(sNode.CStr());
        }
        if (pPart == NULL)
        {
            delete pEffect;
            return FALSE;
        }
        if (!(m_nAttachFlags & ATTACH_FLAG_REFERENCE)) pEffect->m_pModel->AttachToScene(pModel->GetScene(), ATTACH_FLAGS);
        if (!pEffect->m_pModel->AttachToPart(pModel, pPart, 0, m_nAttachFlags)) return FALSE;
        float fScale = pCreature->GetAppearance()->m_fVisualEffectScale;
        pEffect->m_pModel->SetObjectScale(fScale, true);
        if (pEffect->m_bOrientWithGround)
        {
            CHitInfo cHitInfo(0, 0);
            Vector vHit(0.0f, 0.0f, 0.0f);
            cHitInfo.m_nType = CHitInfo::HIT_STATIC;
            Vector vStart;
            vStart = pModel->GetPosition();
            vStart.m_fZ += GROUND_CHECK_HEIGHT;
            Vector vEnd;
            vEnd = pModel->GetPosition();
            vEnd.m_fZ -= GROUND_CHECK_HEIGHT;
            if (pModel->GetScene()->HitCheck(vStart, vEnd, &vHit, &cHitInfo))
            {
                Quaternion qOrientation = RotationArc(Vector(0.0f, 0.0f, 1.0f), cHitInfo.m_vOutputNormal);
                pEffect->m_pModel->SetOrientation(qOrientation);
            }
        }
        m_lstVisualEffects.Add(pEffect);
        return TRUE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CCrustEffect::AddVisualEffectPositional(int nVisualEffect, int nMaterial, Vector& vPosition, BOOL bSound)
{
    CCrustVisualEffect* pEffect = LoadVisualEffect(nVisualEffect, nMaterial, bSound);
    if (pEffect == NULL) return FALSE;
    CAurScene* pScene = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene();
    pEffect->m_pModel->AttachToScene(pScene, ATTACH_FLAGS);
    pEffect->m_pModel->SetPosition(vPosition);
    if (pEffect->m_bOrientWithGround)
    {
        CHitInfo cHitInfo(0, 0);
        Vector vHit(0.0f, 0.0f, 0.0f);
        cHitInfo.m_nType = CHitInfo::HIT_STATIC;
        Vector vStart = vPosition;
        vStart.m_fZ += GROUND_CHECK_HEIGHT;
        Vector vEnd = vPosition;
        vEnd.m_fZ -= GROUND_CHECK_HEIGHT;
        if (pScene->HitCheck(vStart, vEnd, &vHit, &cHitInfo))
            pEffect->m_pModel->SetOrientation(RotationArc(Vector(0.0f, 0.0f, 1.0f), cHitInfo.m_vOutputNormal));
    }
    m_lstVisualEffects.Add(pEffect);
    return TRUE;
}

// PC 0x00504020
BOOL CCrustEffect::AddVisualEffectPositional(int nVisualEffect, int nMaterial, Vector& vPosition, Quaternion& qOrientation, BOOL bSound)
{
    CCrustVisualEffect* pEffect = LoadVisualEffect(nVisualEffect, nMaterial, bSound);
    if (pEffect == NULL) return FALSE;
    CAurScene* pScene = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene();
    pEffect->m_pModel->AttachToScene(pScene, ATTACH_FLAGS);
    pEffect->m_pModel->SetPosition(vPosition);
    if (pEffect->m_bOrientWithGround)
    {
        CHitInfo cHitInfo(0, 0);
        Vector vHit(0.0f, 0.0f, 0.0f);
        cHitInfo.m_nType = CHitInfo::HIT_STATIC;
        Vector vStart = vPosition;
        vStart.m_fZ += GROUND_CHECK_HEIGHT;
        Vector vEnd = vPosition;
        vEnd.m_fZ -= GROUND_CHECK_HEIGHT;
        if (pScene->HitCheck(vStart, vEnd, &vHit, &cHitInfo))
            qOrientation = RotationArc(Vector(0.0f, 0.0f, 1.0f), cHitInfo.m_vOutputNormal) * qOrientation;
    }
    pEffect->m_pModel->SetOrientation(qOrientation);
    m_lstVisualEffects.Add(pEffect);
    return TRUE;
}

// PC 0x005032B0
void CCrustEffect::DeleteVisualEffects()
{
    for (int i = 0; i < m_lstVisualEffects.num; i++)
    {
        CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
        pEffect->m_pModel->AttachToScene(NULL, ATTACH_FLAGS);
        delete pEffect;
    }
    m_lstVisualEffects.SetSize(0);
}

// PC 0x00503340
BOOL CCrustEffect::AddVisualEffectPositional(CResRef& cResRef, int nMaterial, Vector& vPosition, Vector& vOrientation)
{
    CCrustVisualEffect* pEffect = LoadVisualEffect(cResRef, nMaterial);
    if (pEffect == NULL)
    {
        return FALSE;
    }
    pEffect->m_pModel->AttachToScene(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene(), ATTACH_FLAGS);
    pEffect->m_pModel->SetPosition(vPosition);
    if (vOrientation.m_fX != 0.0f || vOrientation.m_fY != 0.0f)
    {
        Quaternion qOrientation(Vector(0.0f, 0.0f, 1.0f), Yaw(vOrientation) * DEGREES_TO_RADIANS);
        pEffect->m_pModel->SetOrientation(qOrientation);
    }
    m_lstVisualEffects.Add(pEffect);
    return TRUE;
}

// PC 0x00502430
void CCrustEffect::PlaySoundA()
{
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
    switch (m_nState)
    {
    case CRUST_STATE_IMPACT:
        if (pTarget && pTarget->GetAnimBase() && !m_bDeletedByLod)
        {
            pTarget->m_cSoundSource.PlayOneShotCue(m_sSound, SOUND_CUE_ONE_SHOT);
        }
        break;
    case CRUST_STATE_DURATION:
        if (pTarget && pTarget->GetAnimBase() && !m_bDeletedByLod)
        {
            pTarget->PlayLoopingSound(&m_cSoundCue, m_sSound, SOUND_CUE_LOOP);
        }
        break;
    case CRUST_STATE_CESSATION:
        m_cSoundCue.Stop(TRUE);
        if (pTarget && pTarget->GetAnimBase() && !m_bDeletedByLod)
        {
            pTarget->m_cSoundSource.PlayOneShotCue(m_sSound, m_nCessationSoundFlags);
        }
        break;
    case CRUST_STATE_DONE:
        m_cSoundCue.Stop(TRUE);
        break;
    }

    for (int i = 0; i < m_lstVisualEffects.num; i++)
    {
        CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
        if (pEffect->m_bHasSound)
        {
            switch (m_nState)
            {
            case CRUST_STATE_IMPACT:
                if (!m_bDeletedByLod)
                {
                    g_pExoSound->Play3DOneShotCue(pEffect->m_sSound, pEffect->m_pModel->GetPosition(), SOUND_CUE_ONE_SHOT);
                }
                break;
            case CRUST_STATE_DURATION:
                if (pEffect->m_cSoundCue.IsPlaying())
                {
                    pEffect->m_cSoundCue.SetPosition(pEffect->m_pModel->GetPosition());
                }
                else if (!m_bDeletedByLod)
                {
                    g_pExoSound->Play3DCue(&pEffect->m_cSoundCue, pEffect->m_sSound, pEffect->m_pModel->GetPosition(), SOUND_CUE_LOOP);
                }
                break;
            case CRUST_STATE_CESSATION:
                pEffect->m_cSoundCue.Stop(TRUE);
                if (!m_bDeletedByLod)
                {
                    g_pExoSound->Play3DOneShotCue(pEffect->m_sSound, pEffect->m_pModel->GetPosition(), m_nCessationSoundFlags);
                }
                break;
            }
        }
    }
}

// Dead code: not in the PC executable
BOOL CCrustEffect::LodAllowsSound()
{
    return !m_bDeletedByLod;
}

// PC 0x005026A0
void CCrustEffect::PlayAnimation()
{
    for (int i = 0; i < m_lstVisualEffects.num; i++)
    {
        CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
        switch (m_nState)
        {
        case CRUST_STATE_IMPACT:
            pEffect->m_pModel->PlayAnimation("impact", 1.0f, ANIMATION_FLAGS_ONCE, 0.0f, -1.0f, NULL);
            break;
        case CRUST_STATE_DURATION:
            pEffect->m_pModel->PlayAnimation("duration", 1.0f, ANIMATION_FLAGS_LOOP, 0.0f, -1.0f, NULL);
            break;
        case CRUST_STATE_CESSATION:
            pEffect->m_pModel->PlayAnimation(m_sCessationAnimation.CStr(), 1.0f, ANIMATION_FLAGS_ONCE, 0.0f, -1.0f, NULL);
            break;
        }
    }
}

// PC 0x00502760
BOOL CCrustEffect::AnimationDone()
{
    float fTime = 0.0f;
    float fLength = 0.0f;
    BOOL bDone = TRUE;
    void* pAnimation = NULL;
    for (int i = 0; i < m_lstVisualEffects.num; i++)
    {
        CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
        if (pEffect->m_pModel->GetScene() == NULL)
        {
            break;
        }
        switch (m_nState)
        {
        case CRUST_STATE_IMPACT:
        case CRUST_STATE_IMPACT_PLAYING:
            pAnimation = pEffect->m_pModel->GetAnimation("impact", &fTime, &fLength);
            break;
        case CRUST_STATE_DURATION:
            pAnimation = pEffect->m_pModel->GetAnimation("duration", &fTime, &fLength);
            break;
        case CRUST_STATE_CESSATION:
            pAnimation = pEffect->m_pModel->GetAnimation(m_sCessationAnimation.CStr(), &fTime, &fLength);
            break;
        }
        bDone = bDone && (fTime >= fLength || pAnimation == NULL);
    }
    return bDone;
}

// PC 0x00502890
int CCrustEffect::GetLongestAnimation()
{
    float fLongest = 0.0f;
    for (int i = 0; i < m_lstVisualEffects.num; i++)
    {
        float fLength = 0.0f;
        float fTime = 0.0f;
        switch (m_nState)
        {
        case CRUST_STATE_IMPACT:
        case CRUST_STATE_IMPACT_PLAYING:
            m_lstVisualEffects[i]->m_pModel->GetAnimation("impact", &fTime, &fLength);
            break;
        case CRUST_STATE_DURATION:
            m_lstVisualEffects[i]->m_pModel->GetAnimation("duration", &fTime, &fLength);
            break;
        case CRUST_STATE_CESSATION:
            m_lstVisualEffects[i]->m_pModel->GetAnimation(m_sCessationAnimation.CStr(), &fTime, &fLength);
            break;
        }
        if (fLength > fLongest)
        {
            fLongest = fLength;
        }
    }
    return (int)(fLongest * MILLISECONDS);
}

// PC 0x00503480
void CCrustEffect::Activate(BOOL bRealTime)
{
    m_cSoundCue.Stop(TRUE);
    for (int i = 0; i < m_lstVisualEffects.num; i++)
    {
        CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
        if (pEffect->m_nRumblePattern != RUMBLE_PATTERN_NONE)
        {
            BOOL bPlay = FALSE;
            Vector vDistance(0.0f, 0.0f, 0.0f);
            float fRadius = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPersonalSpace() + pEffect->m_fRumbleRadius;
            if (g_pAppBase->GetCampaign()->GetCreature(m_oidTarget))
            {
                if (g_pAppBase->GetCampaign()->GetCreature(m_oidTarget)->AsCPlayerCreature())
                {
                    bPlay = TRUE;
                }
                else if (pEffect->m_fRumbleRadius > 0.0f)
                {
                    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                    vDistance = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget)->GetPosition() - pPlayer->m_cPositional.m_vPosition;
                    fRadius += g_pAppBase->GetCampaign()->GetCreature(m_oidTarget)->GetPersonalSpace();
                }
            }
            else if (pEffect->m_fRumbleRadius > 0.0f)
            {
                if (!m_bPositional)
                {
                    continue;
                }
                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                vDistance = pEffect->m_pModel->GetPosition() - pPlayer->m_cPositional.m_vPosition;
            }
            if (bPlay || vDistance * vDistance < pow(fRadius, 2))
            {
                g_pAppBase->GetControllerRumble()->PlayRumblePattern(pEffect->m_nRumblePattern, bRealTime, FALSE);
            }
        }
    }
    m_bDurationFromAnimation = m_nDuration == CRUST_DURATION_ANIMATION;
    SetState(CRUST_STATE_START);
    ReportEffectLodability();
}

//
//
//
//

// Dead code: not in the PC executable
BOOL CCrustEffect::ReattachCrustEffects(CObjectId oidObject)
{
    C2DA* pMaterials = g_pRules->Get2DArrays()->GetEffectsMaterialsTable();
    if (pMaterials)
    {
        CExoString sMaterial;
        for (int i = 0; i < m_lstActiveEffects.num; i++)
        {
            CCrustEffect* pEffect = m_lstActiveEffects[i];
            if (pEffect->GetTargetId() == oidObject)
            {
                CCreature* pTarget = pEffect->GetTargetCreature();
                if (!pTarget)
                {
                    DestroyAllEffects(oidObject);
                    return FALSE;
                }
                CAurObject* pModel = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
                if (!pModel)
                {
                    DestroyAllEffects(oidObject);
                    return FALSE;
                }
                int j = 0;
                while (j < pEffect->m_lstVisualEffects.num)
                {
                    CCrustVisualEffect* pVisualEffect = pEffect->m_lstVisualEffects[j];
                    pVisualEffect->m_pModel = NewCAurObject(pVisualEffect->m_cModel.GetResRefStr(), "CrustEffect", NULL, NULL, NULL);
                    if (pVisualEffect->m_pModel && pVisualEffect->m_nMaterial >= 0 && pMaterials->GetCExoStringEntry(pVisualEffect->m_nMaterial, MATERIAL_COLUMN, &sMaterial))
                    {
                        pVisualEffect->m_pModel->SetLocalMaterial(sMaterial.CStr());
                    }
                    CAurPart* pPart = (CAurPart*)pModel->GetPart(pVisualEffect->m_sNode.CStr());
                    if (!pPart)
                    {
                        pEffect->m_lstVisualEffects.DelIndex(j);
                        delete pVisualEffect;
                        continue;
                    }
                    if (!(pEffect->m_nAttachFlags & ATTACH_FLAG_REFERENCE))
                    {
                        pVisualEffect->m_pModel->AttachToScene(pModel->GetScene(), ATTACH_FLAGS);
                    }
                    if (!pVisualEffect->m_pModel->AttachToPart(pModel, pPart, 0, pEffect->m_nAttachFlags))
                    {
                        pEffect->m_lstVisualEffects.DelIndex(j);
                        delete pVisualEffect;
                        continue;
                    }
                    pVisualEffect->m_pModel->SetObjectScale(pTarget->GetAppearance()->m_fVisualEffectScale, true);
                    j++;
                }
            }
        }
        return TRUE;
    }
    else
    {
        EXOWARNING(FALSE, "CCrustEffect::RenewCrustEffects(): Could Not load effectsmat.2da");
        return FALSE;
    }
}

// PC 0x00503730
void CCrustEffect::Deactivate()
{
    RemoveFromLodabilityTable();
    if (g_pAppBase->GetCampaign()->GetCreature(m_oidTarget))
    {
        if (g_pAppBase->GetCampaign()->GetCreature(m_oidTarget)->m_nCastVFXCrust == m_nEffect)
        {
            g_pAppBase->GetCampaign()->GetCreature(m_oidTarget)->m_nCastVFXCrust = EFFECT_NONE;
        }
    }
    SetState(CRUST_STATE_DONE);
    m_cSoundCue.Stop(TRUE);
}

// PC 0x00502A00
void CCrustEffect::Reposition()
{
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
    int nCount = m_lstVisualEffects.num;
    if (nCount && pTarget)
    {
        CCrustVisualEffect* pEffect = m_lstVisualEffects[0];
        Vector vPosition;
        vPosition = pEffect->m_pModel->GetPosition() - pTarget->m_cPositional.m_vPosition;
        if (vPosition * vPosition > REPOSITION_DISTANCE)
        {
            vPosition = pTarget->m_cPositional.m_vPosition;
            for (int i = 0; i < nCount; i++)
            {
                CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
                pEffect->m_pModel->SetPosition(vPosition);
            }
        }
        if (m_bPositional && pTarget->GetAnimBase() && pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            Quaternion qOrientation = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetOrientation();
            for (int i = 0; i < nCount; i++)
            {
                CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
                pEffect->m_pModel->SetOrientation(qOrientation);
            }
        }
    }
}

// PC 0x00502C10
void CCrustEffect::SetState(int nState)
{
    if (m_nState < CRUST_STATE_CESSATION || nState != CRUST_STATE_CESSATION)
    {
        if (m_nState != nState && m_bDurationFromAnimation)
        {
            m_nDuration = CRUST_DURATION_ANIMATION;
        }
        m_nState = nState;
        PlayAnimation();
        PlaySoundA();
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
        if (!m_bTargetGone && pTarget)
        {
            switch (m_nState)
            {
            case CRUST_STATE_IMPACT:
                if (m_pImpactEffect)
                {
                    pTarget->ApplyEffect(m_pImpactEffect, FALSE, FALSE);
                }
                break;
            case CRUST_STATE_DURATION:
                if (m_pDurationEffect)
                {
                    pTarget->ApplyEffect(m_pDurationEffect, FALSE, FALSE);
                }
                break;
            case CRUST_STATE_CESSATION:
                if (m_pCessationEffect)
                {
                    pTarget->ApplyEffect(m_pCessationEffect, FALSE, FALSE);
                }
                break;
            }
        }
        else
        {
            if (m_pCessationEffect)
            {
                delete m_pCessationEffect;
                m_pCessationEffect = NULL;
            }
            if (m_pImpactEffect)
            {
                delete m_pImpactEffect;
                m_pImpactEffect = NULL;
            }
            if (m_pDurationEffect)
            {
                delete m_pDurationEffect;
                m_pDurationEffect = NULL;
            }
        }
    }
}

// PC 0x00502D00
BOOL CCrustEffect::ResolveWildCardBoneName(CCreature* pCreature, CExoString& sWildCard, CExoString* pBoneName)
{
    if (pCreature && pBoneName)
    {
        C2DA* pSkeletons = g_pRules->Get2DArrays()->GetSkeletonTable();
        if (pSkeletons && pCreature->GetAppearance() && pSkeletons->GetCExoStringEntry(pCreature->GetAppearance()->GetSkeletonRow(), sWildCard, pBoneName))
        {
            if (pBoneName->CompareNoCase("OmenBase"))
            {
                *pBoneName = pCreature->GetAnimBase() ? pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModelName() : NULL;
            }
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
CCrustEffect* CCrustEffect::IsEffectActive(CObjectId oidTarget, CCrustEffect* pEffect)
{
    if (pEffect)
    {
        for (int i = 0; i < m_lstActiveEffects.num; i++)
        {
            if (m_lstActiveEffects[i] == pEffect && pEffect->GetTargetId() == oidTarget)
            {
                if (pEffect->m_nState != CRUST_STATE_CESSATION && pEffect->m_nState != CRUST_STATE_DONE)
                {
                    return pEffect;
                }
            }
        }
    }
    return NULL;
}

// PC 0x00502E30
CCrustEffect* CCrustEffect::IsEffectActive(CObjectId oidTarget, int nEffect, BOOL bAny)
{
    for (int i = 0; i < m_lstActiveEffects.num; i++)
    {
        CCrustEffect* pEffect = m_lstActiveEffects[i];
        if (pEffect->GetTargetId() == oidTarget && pEffect->m_nEffect == nEffect)
        {
            if (!bAny || (pEffect->m_nState != CRUST_STATE_CESSATION && pEffect->m_nState != CRUST_STATE_DONE))
            {
                return pEffect;
            }
        }
    }
    return NULL;
}

// PC 0x00502EC0
void CCrustEffect::FinishAllEffects(CObjectId oidTarget)
{
    int i;
    for (i = 0; i < m_lstActiveEffects.num; i++)
    {
        CCrustEffect* pEffect = m_lstActiveEffects[i];
        if (pEffect->GetTargetId() == oidTarget)
        {
            pEffect->SetState(CRUST_STATE_CESSATION);
        }
    }
    for (i = 0; i < m_lstPostponedEffects.num; i++)
    {
        CCrustEffect* pEffect = m_lstPostponedEffects[i];
        if (pEffect->GetTargetId() == oidTarget)
        {
            pEffect->SetState(CRUST_STATE_CESSATION);
        }
    }
}

// PC 0x00504330
void CCrustEffect::Destroy(CCrustEffect* pEffect)
{
    if (pEffect)
    {
        pEffect->SetState(CRUST_STATE_DONE);
        if (m_lstActiveEffects.Contains(pEffect)) m_lstActiveEffects.Remove(pEffect);
        if (m_lstPendingEffects.Contains(pEffect)) m_lstPendingEffects.Remove(pEffect);
        delete pEffect;
    }
}

// Dead code: not in the PC executable
void CCrustEffect::FinishWithAnimation(CCrustEffect* pEffect, CExoString& sAnimation, BOOL bInstant)
{
    if (pEffect)
    {
        if (bInstant)
        {
            pEffect->Deactivate();
        }
        else if (m_lstActiveEffects.Contains(pEffect))
        {
            if (pEffect->m_nState != CRUST_STATE_DONE)
            {
                pEffect->m_nCessationSoundFlags = SOUND_CUE_CESSATION;
                pEffect->m_sCessationAnimation = sAnimation;
                pEffect->SetState(CRUST_STATE_CESSATION);
            }
        }
        else
        {
            if (m_lstPendingEffects.Contains(pEffect))
            {
                m_lstPendingEffects.Remove(pEffect);
            }
            delete pEffect;
        }
    }
}

// PC 0x005037C0
void CCrustEffect::FinishWithAnimation(CObjectId oidTarget, int nEffect, CExoString& sAnimation, BOOL bInstant)
{
    if (nEffect >= 0)
    {
        int i;
        for (i = 0; i < m_lstActiveEffects.num; i++)
        {
            CCrustEffect* pEffect = m_lstActiveEffects[i];
            if (pEffect->GetTargetId() == oidTarget && pEffect->m_nEffect == nEffect)
            {
                if (bInstant)
                {
                    pEffect->Deactivate();
                }
                else if (pEffect->m_nState != CRUST_STATE_DONE)
                {
                    pEffect->m_nCessationSoundFlags = SOUND_CUE_CESSATION;
                    pEffect->m_sCessationAnimation = sAnimation;
                    pEffect->SetState(CRUST_STATE_CESSATION);
                }
            }
        }
        for (i = m_lstPendingEffects.num - 1; i >= 0; i--)
        {
            CCrustEffect* pEffect = m_lstPendingEffects[i];
            if (pEffect->GetTargetId() == oidTarget && pEffect->m_nEffect == nEffect)
            {
                pEffect->Deactivate();
                m_lstPendingEffects.DelIndex(i);
            }
        }
    }
}

// PC 0x00503CD0
void CCrustEffect::Finish(CCrustEffect* pEffect, BOOL bInstant)
{
    if (pEffect)
    {
        if (bInstant)
        {
            pEffect->Deactivate();
        }
        else if (m_lstActiveEffects.Contains(pEffect))
        {
            if (pEffect->m_nState != CRUST_STATE_DONE)
            {
                pEffect->SetState(CRUST_STATE_CESSATION);
            }
        }
        else
        {
            delete pEffect;
        }
    }
}

// PC 0x005039C0
void CCrustEffect::Finish(CObjectId oidTarget, int nEffect, BOOL bInstant)
{
    if (nEffect >= 0)
    {
        for (int i = 0; i < m_lstActiveEffects.num; i++)
        {
            CCrustEffect* pEffect = m_lstActiveEffects[i];
            if (pEffect->GetTargetId() == oidTarget && pEffect->m_nEffect == nEffect)
            {
                if (bInstant)
                {
                    pEffect->Deactivate();
                }
                else if (pEffect->m_nState != CRUST_STATE_DONE)
                {
                    pEffect->SetState(CRUST_STATE_CESSATION);
                }
            }
        }
    }
}

// PC 0x00503B30
void CCrustEffect::DestroyAllEffects(CObjectId oidTarget)
{
    int i;
    for (i = 0; i < m_lstActiveEffects.num; i++)
    {
        CCrustEffect* pEffect = m_lstActiveEffects[i];
        if (pEffect->GetTargetId() == oidTarget)
        {
            pEffect->Deactivate();
        }
    }
    for (i = 0; i < m_lstPostponedEffects.num; i++)
    {
        CCrustEffect* pEffect = m_lstPostponedEffects[i];
        if (pEffect->GetTargetId() == oidTarget)
        {
            pEffect->Deactivate();
        }
    }
}

// Dead code: not in the PC executable
void CCrustEffect::ActivatePendingEffects(CObjectId oidObject)
{
    for (int i = m_lstPendingEffects.num - 1; i > 0; i--)
    {
        CCrustEffect* pEffect = m_lstPendingEffects[i];
        if (pEffect->GetTargetId() == oidObject)
        {
            m_lstPendingEffects.DelIndex(i);
            int nEffect = pEffect->m_nEffect;
            int nDuration = pEffect->m_nDuration;
            Destroy(pEffect);
            Create(nEffect, oidObject, pEffect->m_eLod, nDuration, TRUE, FALSE, TRUE);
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

// Dead code: not in the PC executable
CCrustEffect* CCrustEffect::CreatePositional(int nEffect, Vector& vPosition, EffectLodability nLod, int nDuration)
{
    if (nEffect < FIRST_CRUST_EFFECT) return NULL;
    if (!enable_crusteffects) return NULL;
    if (m_nNumActive >= MAX_CRUST_EFFECTS) return NULL;
    C2DA* p2DA = g_pRules->Get2DArrays()->GetCrustEffectsTable();
    if (p2DA == NULL)
    {
        EXOWARNING(FALSE, "CCrustEffect::CreatePositional(): Could Not load visualcrusts.2da");
        return NULL;
    }

    CCrustEffect* pEffect = new CCrustEffect();
    m_lstActiveEffects.Add(pEffect);
    pEffect->m_bPositional = TRUE;
    pEffect->m_nEffect = nEffect;
    pEffect->m_nDuration = nDuration;
    pEffect->m_oidTarget = CObjectId::INVALID_OID;
    pEffect->m_eLod = nLod;
    if (pEffect->GetTargetCreature() == NULL)
    {
        Destroy(pEffect);
        return NULL;
    }

    CExoString sNode;
    p2DA->GetCExoStringEntry(nEffect, CExoString("Sound"), &pEffect->m_sSound);
    int nColumn = 1;
    while (nColumn > 0)
    {
        int nMaterial = MATERIAL_NONE;
        int nVisualEffect = 0;
        if (!p2DA->GetCExoStringEntry(0, nColumn, &sNode)) break;
        if (sNode.Left(8).CompareNoCase("Position"))
        {
            if (p2DA->GetINTEntry(nEffect, nColumn, &nVisualEffect))
            {
                if (!p2DA->GetINTEntry(nEffect, nColumn + 1, &nMaterial))
                {
                    nMaterial = MATERIAL_NONE;
                }
            }
            pEffect->AddVisualEffectPositional(nVisualEffect, nMaterial, vPosition, FALSE);
            nColumn = 0;
        }
        nColumn += 2;
    }
    pEffect->Activate(TRUE);
    return pEffect;
}

CCrustEffect* CCrustEffect::CreateFireAndForget(int nVisualEffect, Vector& vPosition, EffectLodability nLod, int nDuration)
{
    if (!enable_crusteffects) return NULL;
    if (m_nNumActive >= MAX_CRUST_EFFECTS) return NULL;
    CCrustEffect* pEffect = new CCrustEffect();
    m_lstActiveEffects.Add(pEffect);
    pEffect->m_bPositional = TRUE;
    pEffect->m_nEffect = EFFECT_NONE;
    pEffect->m_nDuration = nDuration;
    pEffect->m_oidTarget = CObjectId::INVALID_OID;
    pEffect->m_eLod = nLod;
    if (!pEffect->AddVisualEffectPositional(nVisualEffect, MATERIAL_NONE, vPosition, TRUE))
    {
        m_lstActiveEffects.Remove(pEffect);
        delete pEffect;
        return NULL;
    }
    pEffect->Activate(TRUE);
    return pEffect;
}

// PC 0x00503E20
CCrustEffect* CCrustEffect::CreateFireAndForget(CResRef cResRef, Vector& vPosition, EffectLodability nLod, int nDuration, Vector vOrientation)
{
    if (!enable_crusteffects)
    {
        return NULL;
    }
    if (m_nNumActive >= MAX_CRUST_EFFECTS)
    {
        return NULL;
    }
    CCrustEffect* pEffect = new CCrustEffect();
    if (pEffect == NULL)
    {
        EXOWARNING(FALSE, "CCrustEffect::CreateFireAndForget(): Could not allocate effect.");
        return NULL;
    }
    m_lstActiveEffects.Add(pEffect);
    pEffect->m_bPositional = TRUE;
    pEffect->m_nEffect = EFFECT_NONE;
    pEffect->m_nDuration = nDuration;
    pEffect->m_oidTarget = CObjectId::INVALID_OID;
    pEffect->m_eLod = nLod;
    if (!pEffect->AddVisualEffectPositional(cResRef, MATERIAL_NONE, vPosition, vOrientation))
    {
        m_lstActiveEffects.Remove(pEffect);
        delete pEffect;
        return NULL;
    }
    pEffect->Activate(TRUE);
    return pEffect;
}

// PC 0x005043D0
void CCrustEffect::UpdateCrustEffects(float fFrameTime)
{
    if (!enable_crusteffects) return;
    int nFrameTime = (int)(fFrameTime * MILLISECONDS);
    int i;
    for (i = 0; i < m_lstActiveEffects.num; i++)
    {
        CCrustEffect* pEffect = m_lstActiveEffects[i];
        int nState = pEffect->m_nState;
        if (!pEffect->m_bPositional && pEffect->GetTargetId() == CObjectId::INVALID_OID && (g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidTarget) == NULL || !g_pAppBase->GetCampaign()->GetCreature(pEffect->m_oidTarget)->IsActive()))
        {
            pEffect->m_bTargetGone = TRUE;
            if (nState != CRUST_STATE_CESSATION) Finish(pEffect, FALSE);
        }
        switch (nState)
        {
        case CRUST_STATE_START:
            pEffect->SetState(CRUST_STATE_IMPACT);
            pEffect->SetState(CRUST_STATE_IMPACT_PLAYING);
            break;
        case CRUST_STATE_IMPACT_PLAYING:
            pEffect->UpdateCamShake(nFrameTime);
            if (pEffect->AnimationDone()) pEffect->SetState(CRUST_STATE_DURATION);
            break;
        case CRUST_STATE_DURATION:
            pEffect->UpdateCamShake(nFrameTime);
            if (pEffect->m_nDuration != CRUST_DURATION_PERMANENT)
            {
                if (pEffect->m_nDuration == CRUST_DURATION_ANIMATION) pEffect->m_nDuration = pEffect->GetLongestAnimation();
                pEffect->m_nDuration -= nFrameTime;
                if (pEffect->m_nDuration <= 0) pEffect->SetState(CRUST_STATE_CESSATION);
            }
            break;
        case CRUST_STATE_CESSATION:
            if (pEffect->AnimationDone()) pEffect->Deactivate();
            break;
        }
    }
    for (i = m_lstPendingEffects.num - 1; i >= 0; i--)
    {
        CCrustEffect* pEffect = m_lstPendingEffects[i];
        if (pEffect->m_nDuration >= 0)
        {
            pEffect->m_nDuration -= nFrameTime;
            if (pEffect->m_nDuration <= 0)
            {
                Destroy(pEffect);
                m_lstPendingEffects.DelIndex(i);
            }
        }
    }
    i = 0;
    while (i < m_lstActiveEffects.num)
    {
        CCrustEffect* pEffect = m_lstActiveEffects[i];
        if (pEffect->m_nState == CRUST_STATE_DONE) Destroy(pEffect);
        else i++;
    }
}

// PC 0x00503130
void CCrustEffect::UpdateCamShake(int nFrameTime)
{
    for (int i = 0; i < m_lstVisualEffects.num; i++)
    {
        CCrustVisualEffect* pEffect = m_lstVisualEffects[i];
        if (pEffect->m_nShakeType)
        {
            CBehaviourCamera* pCamera = (CBehaviourCamera*)g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(AUR_BEHAVIOR_CAMERA);
            if (pCamera && !pCamera->IsShakeTimed())
            {
                pCamera->Shake(pEffect->m_nShakeType, pEffect->m_nShakeDelay, pEffect->m_nShakeDuration);
            }
        }
    }
}

// PC 0x00503F60
void CCrustEffect::PostponeAllEffects(CObjectId oidTarget)
{
    for (int i = m_lstActiveEffects.num - 1; i >= 0; i--)
    {
        CCrustEffect* pEffect = m_lstActiveEffects[i];
        if (pEffect->GetTargetId() == oidTarget)
        {
            if (pEffect->m_bPostponeable && pEffect->m_nState < CRUST_STATE_CESSATION)
            {
                m_lstPostponedEffects.Add(pEffect);
                m_lstActiveEffects.DelIndex(i);
                pEffect->m_cSoundCue.Stop(TRUE);
            }
            else if (!pEffect->m_bPostponeable) Finish(pEffect, FALSE);
        }
    }
}

// PC 0x00505290
void CCrustEffect::RestorePostponedEffects(CObjectId oidTarget)
{
    for (int i = m_lstPostponedEffects.num - 1; i >= 0; i--)
    {
        CCrustEffect* pEffect = m_lstPostponedEffects[i];
        if (pEffect->GetTargetId() == oidTarget)
        {
            m_lstPostponedEffects.DelIndex(i);
            int nEffect = pEffect->m_nEffect;
            int nDuration = pEffect->m_nDuration;
            Destroy(pEffect);
            EffectLodability nLod = pEffect->m_eLod;
            Create(nEffect, oidTarget, nLod, nDuration, TRUE, FALSE, TRUE);
        }
    }
}

// PC 0x00501DB0
void CCrustEffect::ReportEffectLodability()
{
    m_bDeletedByLod = FALSE;
    if (!m_bInLodList && CEffectLodManager::IsEffectLodEnabled())
    {
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(m_oidTarget);
        if (pTarget && pTarget->AsCPlayerCreature())
        {
            m_eLod = EFFECT_LOD_NEVER;
        }
        else if (m_eLod == EFFECT_LOD_HIGH)
        {
            m_eLod = EFFECT_LOD_NEVER;
        }
        else if (m_eLod == EFFECT_LOD_LOW)
        {
            if (m_nEffect == CRUST_EFFECT_LOW_KEPT_FIRST || m_nEffect == CRUST_EFFECT_LOW_KEPT_SECOND)
                m_eLod = EFFECT_LOD_NEVER;
            else
                m_eLod = EFFECT_LOD_ALWAYS;
        }
        if (m_eLod == EFFECT_LOD_ALWAYS)
        {
            CEffectLodManager::AddLodEffect(this);
            m_bInLodList = TRUE;
            CEffectLodManager::PruneLodEffectList();
        }
    }
}

// PC 0x00501E40
void CCrustEffect::RemoveFromLodabilityTable()
{
    if (m_bInLodList)
    {
        CEffectLodManager::RemoveLodEffect(this);
        m_bInLodList = FALSE;
    }
}

// PC 0x00503C00
void CCrustEffect::SetDeletedByLod()
{
    DeleteVisualEffects();
    m_cSoundCue.Stop(TRUE);
    m_bInLodList = FALSE;
    m_bDeletedByLod = TRUE;
}

// PC 0x00504710
void CCrustEffect::Clean()
{
    int i;
    for (i = m_lstPostponedEffects.num - 1; i >= 0; i--)
    {
        Destroy(m_lstPostponedEffects[i]);
        m_lstPostponedEffects.DelIndex(i);
    }
    m_lstPostponedEffects.SetSize(0);
    for (i = m_lstActiveEffects.num - 1; i >= 0; i--) Destroy(m_lstActiveEffects[i]);
    m_lstActiveEffects.SetSize(0);
    for (i = m_lstPendingEffects.num - 1; i >= 0; i--) Destroy(m_lstPendingEffects[i]);
    m_lstPendingEffects.SetSize(0);
}

//
// PC 0x00504C20
CCrustEffect* CCrustEffect::Create(int nEffect, CObjectId oidTarget, EffectLodability nLod, int nDuration, BOOL bLoop, BOOL bInstant, BOOL bAttach)
{
    int nAttachFlags = ATTACH_FLAGS;
    if (!bLoop) nAttachFlags = ATTACH_FLAG_REFERENCE;
    if (!bInstant) nAttachFlags &= ~ATTACH_FLAG_REFERENCE;
    if (!enable_crusteffects) return NULL;
    if (m_nNumActive >= MAX_CRUST_EFFECTS) return NULL;
    if (nEffect < FIRST_CRUST_EFFECT) return NULL;
    C2DA* p2DA = g_pRules->Get2DArrays()->GetCrustEffectsTable();
    if (p2DA == NULL)
    {
        EXOWARNING(FALSE, "CCrustEffect::Create(): Could Not load visualcrusts.2da");
        return NULL;
    }

    CExoString sCessation("cessation");
    CCrustEffect* pEffect = IsEffectActive(oidTarget, nEffect, FALSE);
    if (pEffect)
    {
        CCreature* pTarget = pEffect->GetTargetCreature();
        if (pTarget && pTarget->IsUpdateable())
        {
            pEffect->RemoveFromLodabilityTable();
            pEffect->m_eLod = nLod;
            pEffect->m_nAttachFlags = nAttachFlags;
            pEffect->m_nDuration = nDuration;
            pEffect->m_sCessationAnimation = sCessation;
            pEffect->m_nCessationSoundFlags = 0;
            pEffect->Reposition();
            pEffect->Activate(bAttach);
            return pEffect;
        }
        Destroy(pEffect);
        return NULL;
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
    pEffect = new CCrustEffect();
    if (pEffect == NULL)
    {
        EXOWARNING(FALSE, "CCrustEffect::Create(): Could not allocate effect.");
        return NULL;
    }
    pEffect->m_eLod = nLod;
    m_lstActiveEffects.Add(pEffect);
    pEffect->m_oidTarget = oidTarget;
    pEffect->m_nEffect = nEffect;
    CCreature* pTarget = pEffect->GetTargetCreature();
    if (pTarget == NULL)
    {
        Destroy(pEffect);
        return NULL;
    }
    if (!pTarget->IsUpdateable())
    {
        Destroy(pEffect);
        return NULL;
    }
    pEffect->m_nAttachFlags = nAttachFlags;
    pEffect->m_nDuration = nDuration;

    CExoString sNode;
    int nColumn = 1;
    int nNumColumns = p2DA->GetNumColumns();
    int nPositionModelColumn = p2DA->GetColumnIndex("PositionMdl");
    int nSoundColumn = p2DA->GetColumnIndex("Sound");
    int nPostponeableColumn = p2DA->GetColumnIndex("Postponeable");
    p2DA->GetCExoStringEntry(nEffect, nSoundColumn, &pEffect->m_sSound);
    while (nColumn < nNumColumns)
    {
        int nMaterial = MATERIAL_NONE;
        int nVisualEffect = 0;
        if (nColumn == nSoundColumn)
        {
            nColumn++;
        }
        if (nColumn == nPostponeableColumn)
        {
            if (!p2DA->GetINTEntry(nEffect, nColumn, &pEffect->m_bPostponeable))
            {
                pEffect->m_bPostponeable = TRUE;
            }
            nColumn++;
        }
        if (p2DA->GetCExoStringEntry(0, nColumn, &sNode))
        {
            if (p2DA->GetINTEntry(nEffect, nColumn, &nVisualEffect))
            {
                if (!p2DA->GetINTEntry(nEffect, nColumn + 1, &nMaterial))
                {
                    nMaterial = MATERIAL_NONE;
                }
                if (sNode.Left(8).CompareNoCase("WildCard"))
                {
                    CExoString sBoneName;
                    if (pEffect->ResolveWildCardBoneName(pTarget, sNode, &sBoneName))
                    {
                        sNode = sBoneName;
                    }
                }
                if (nColumn == nPositionModelColumn)
                {
                    if (pTarget->GetAnimBase() && pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
                    {
                        pEffect->m_bPositional = TRUE;
                        Vector vPosition = pTarget->m_cPositional.m_vPosition;
                        Quaternion qOrientation = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetOrientation();
                        pEffect->AddVisualEffectPositional(nVisualEffect, nMaterial, vPosition, qOrientation, FALSE);
                    }
                }
                else
                {
                    CExoString sLowGoreModel;
                    C2DA* pVisualEffects = g_pRules->Get2DArrays()->Get2DA(TWODA_VISUALEFFECTS);
                    int nRow = g_pRules->GetVisualEffectRowIndex(nVisualEffect);
                    pVisualEffects->GetCExoStringEntry(nRow, m_pVisualEffectColumnIndexLUT[VISUALEFFECTS_COLUMN_LOW_GORE_MODEL], &sLowGoreModel);
                    if (!g_pAppBase->GetGameOptions()->m_bGore && !sLowGoreModel.IsEmpty())
                    {
                        pEffect->m_bPositional = TRUE;
                        Vector vPosition = pTarget->m_cPositional.m_vPosition;
                        Quaternion qOrientation = pTarget->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetOrientation();
                        pEffect->AddVisualEffectPositional(nVisualEffect, nMaterial, vPosition, qOrientation, FALSE);
                    }
                    else
                    {
                        pEffect->AddVisualEffect(pTarget, nVisualEffect, nMaterial, sNode);
                    }
                }
            }
            nColumn += 2;
        }
    }
    pEffect->Activate(bAttach);
    return pEffect;
}
