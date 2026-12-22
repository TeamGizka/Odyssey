#include <stdio.h>
#include "../../libsource/AURORA/aurpointer.h"

#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "aurmodel.h"
#include "gameobjectarray.h"
#include "clientaimaster.h"
#include "worldtimer.h"
#include "exobase.h"
#include "nwcanimbase.h"
#include "nwcvisualeffect.h"
#include "nwcanimbase.h"
#include "clientoptions.h"
#include "nwcmodule.h"
#include "nwsobject.h"
#include "nwcanimbase.h"
#include "nwclass.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "nwccreature.h"
#include "nwcarea.h"
#include "aurscene.h"
#include "nwrules.h"

float weirdanimspeed = 0.8f;
CExoLinkedList<CAurObject> CSWCVisualEffect::m_lstCachedVFX;
// PC 0x006E93C0 GOG 0x006E9080 Xbox 0x000B3340
CSWCVisualEffect::CSWCVisualEffect(BOOL bAddToGameObjectArray)
    : CSWCObject(SW_OBJECT_TYPE_AREA_OF_EFFECT)
{
    unsigned long nDay;
    unsigned long nTime;
    CClientExoApp* pExoApp;

    pExoApp = g_pAppManager->m_pClientExoApp;
    pExoApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
    m_nDuration = 0;
    m_bDurationActive = FALSE;
    m_bFinished = FALSE;
    m_bOneShot = FALSE;
    m_bDeleteWhenFinished = TRUE;
    m_nAnimationDelay = 0;
    m_nAnimation = 0;
    if (bAddToGameObjectArray != FALSE)
    {
        pExoApp = g_pAppManager->m_pClientExoApp;
        pExoApp->GetGameObjectArray()->AddInternalObject(
            m_nId, this, 0);
        pExoApp = g_pAppManager->m_pClientExoApp;
        pExoApp->GetClientAIMaster()->AddObject(this);
    }
    m_pSoundSource = NULL;
    m_bGroundEffect = FALSE;
    m_bAttachWhenFinished = FALSE;
    m_bNoExpirationDelay = FALSE;
    m_bAnimateWhilePaused = FALSE;
    m_nEffect = INVALID_EFFECT;
}
// PC 0x006E94C0 GOG 0x006E9220 Xbox 0x000B3480
BOOL CSWCVisualEffect::LoadEffect(unsigned long nEffect)
{
    CExoString sModel;
    CExoString sRow(nEffect);
    BOOL bOrientWithGround;
    BOOL bModelFound;
    int nShakeType;
    float fShakeDuration;
    float fShakeDelay;

    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetINTEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_ORIENTWITHGROUND,
                &bOrientWithGround) == 0)
        {
            bOrientWithGround = FALSE;
        }
    }
    if (bOrientWithGround != FALSE)
    {
        m_bGroundEffect = TRUE;
    }
    else
    {
        m_bGroundEffect = FALSE;
    }

    bModelFound = FALSE;
    if (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_bHighQualityPersistentVFX == 0)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetCExoStringEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_LOWQUALITY, &sModel) != 0)
        {
            bModelFound = TRUE;
        }
    }
    if (bModelFound == FALSE)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetCExoStringEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_HEADCON_NODE, &sModel) != 0)
        {
            bModelFound = TRUE;
        }
    }
    if (bModelFound == FALSE)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetCExoStringEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_IMPACT_NODE, &sModel) != 0)
        {
            bModelFound = TRUE;
        }
    }
    if (bModelFound == FALSE)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetCExoStringEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_M_NODE, &sModel) != 0)
        {
            bModelFound = TRUE;
        }
    }
    if (bModelFound == FALSE)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetCExoStringEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_S_NODE, &sModel) != 0)
        {
            bModelFound = TRUE;
        }
    }
    if (bModelFound == FALSE)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetCExoStringEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_L_NODE, &sModel) != 0)
        {
            bModelFound = TRUE;
        }
    }
    if (bModelFound == FALSE)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetCExoStringEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_H_NODE, &sModel) != 0)
        {
            bModelFound = TRUE;
        }
    }

    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetINTEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_SHAKETYPE, &nShakeType) == 0)
        {
            nShakeType = CTwoDimArrays::VISUALEFFECT_SHAKE_NONE;
        }
    }
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetFLOATEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_SHAKEDURATION, &fShakeDuration) == 0)
        {
            fShakeDuration = 0.0f;
        }
    }
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* p2DA = p2DArrays->m_pVisualEffect;
        if (p2DA->GetFLOATEntry(
                sRow, CTwoDimArrays::COL2DA_VISUALEFFECT_SHAKEDELAY, &fShakeDelay) == 0)
        {
            fShakeDelay = 0.0f;
        }
    }
    if (nShakeType == CTwoDimArrays::VISUALEFFECT_SHAKE_BUMP)
    {
        CClientExoApp* pExoApp = g_pAppManager->m_pClientExoApp;
        pExoApp->GetModule()->BumpCamera(
            (unsigned long)(fShakeDelay * 1000.0f));
    }
    else if (nShakeType == CTwoDimArrays::VISUALEFFECT_SHAKE_CAMERA)
    {
        CClientExoApp* pExoApp = g_pAppManager->m_pClientExoApp;
        pExoApp->GetModule()->ShakeCamera(
            (unsigned long)(fShakeDelay * 1000.0f),
            (unsigned long)(fShakeDuration * 1000.0f));
    }
    if (bModelFound != FALSE)
    {
        if (LoadModel(sModel, CSWCAnimBase::MODEL_SLOT_MAIN,
                      LOAD_MODEL_FLAG_VISUAL_EFFECT) == 0)
        {
            return FALSE;
        }
    }
    if (nEffect == EFFECT_UNHILITED_FIRST || nEffect == EFFECT_UNHILITED_SECOND)
    {
        UnHilite(HILITE_CHANNEL_VISUAL_EFFECT);
    }
    m_nEffect = nEffect;
    return TRUE;
}
// PC 0x006E9860 GOG 0x006E95C0 Xbox 0x000B37D0
BOOL CSWCVisualEffect::LoadModel(const CResRef& cModel, unsigned char nModel,
                                 unsigned char nFlags)
{
    char szError[256];
    Gob* pModel;

    if (m_pAnimBase == NULL)
    {
        m_pAnimBase = new CSWCAnimBaseVisualEffect;
        if (m_pAnimBase == NULL)
        {
            return FALSE;
        }
    }
    cModel.GetResRefStr();
    if (m_pAnimBase->LoadModel(cModel, CSWCObject::MODEL_SLOT_DEFAULT) == 0)
    {
        sprintf(szError,
                "CSWCVisualEffect::LoadModel: Failed to load visual effect "
                "model '%s'.",
                cModel.GetResRefStr());
        return FALSE;
    }
    pModel = static_cast<Gob*>(m_pAnimBase->GetModel(CSWCObject::MODEL_SLOT_DEFAULT));
    if (pModel == NULL)
    {
        return FALSE;
    }
    pModel->SetExternalDataType(CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT);
    pModel->SetExternalData(this);
    pModel->SetLightPriority(Gob::LIGHT_PRIORITY_VISUAL_EFFECT);
    Vector vColor(1.0f, 1.0f, 1.0f);
    Hilite(vColor, 3, 0, 0);
    if (m_bAnimateWhilePaused != FALSE)
    {
        pModel->EnableForceAnimations();
    }
    return TRUE;
}
// PC 0x006DB7A0 GOG 0x0069CD00 Xbox 0x0009D4B0
void CSWCVisualEffect::UnloadModel()
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel();
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }
}
// PC 0x006945B0 GOG 0x00694350 Xbox 0x000930F0
void CSWCVisualEffect::AttachToScene(CAurScene* pScene)
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->AttachToScene(pScene);
    }
}
// PC 0x0069CF50 GOG 0x0069CD30 Xbox 0x0009F220
void CSWCVisualEffect::UnloadModel(unsigned char nModel)
{
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel(nModel);
    }
}
// PC 0x006E99A0 GOG 0x006E9700 Xbox 0x000B3910
void CSWCVisualEffect::SetAnimation(unsigned short nAnimation)
{
    float fSpeed;

    m_nAnimationDelay = 0;
    m_nAnimation = nAnimation;
    CExoString sRow(m_nEffect);
    if (m_nEffect == 40)
    {
        fSpeed = weirdanimspeed;
    }
    else
    {
        fSpeed = 1.0f;
    }
    if (nAnimation == 1)
    {
        CExoString sSound;
        bool bMissing;

        {
            CExoString sColumn("SoundImpact");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* p2DA = p2DArrays->m_pVisualEffect;
            bMissing = p2DA->GetCExoStringEntry(sRow, sColumn, &sSound) == 0;
        }
        if (bMissing)
        {
            sSound = "";
        }
        {
            g_pExoSound->Play3DOneShotSound(sSound, m_vPosition, 1.5f, 13, 0, 0,
                                            0.0f, 0.0f);
        }
        if (m_pAnimBase != NULL)
        {
            m_nAnimationDelay =
                (unsigned long)m_pAnimBase->GetAnimationLength(1);
            if (m_bAnimateWhilePaused != FALSE)
            {
                m_pAnimBase->SetAnimation(1, fSpeed, 0, 0);
            }
            else
            {
                m_pAnimBase->SetAnimation(1, fSpeed, 1, 0);
            }
        }
    }
    else if (nAnimation == 3)
    {
        CExoString sSound;
        bool bMissing;

        {
            CExoString sColumn("SoundCessation");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* p2DA = p2DArrays->m_pVisualEffect;
            bMissing = p2DA->GetCExoStringEntry(sRow, sColumn, &sSound) == 0;
        }
        if (bMissing)
        {
            sSound = "";
        }
        {
            g_pExoSound->Play3DOneShotSound(sSound, m_vPosition, 1.5f, 13, 0, 0,
                                            0.0f, 0.0f);
        }
        if (m_pSoundSource != NULL)
        {
            m_pSoundSource->Stop();
            if (m_pSoundSource != NULL)
            {
                delete m_pSoundSource;
            }
            m_pSoundSource = NULL;
        }
        if (m_pAnimBase != NULL)
        {
            m_nAnimationDelay =
                (unsigned long)m_pAnimBase->GetAnimationLength(3);
            if (m_bAnimateWhilePaused != FALSE)
            {
                m_pAnimBase->SetAnimation(3, fSpeed, 0, 0);
            }
            else
            {
                m_pAnimBase->SetAnimation(3, fSpeed, 1, 0);
            }
        }
    }
    else
    {
        CExoString sSound;
        bool bMissing;

        {
            CExoString sColumn("SoundDuration");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* p2DA = p2DArrays->m_pVisualEffect;
            bMissing = p2DA->GetCExoStringEntry(sRow, sColumn, &sSound) == 0;
        }
        if (bMissing)
        {
            sSound = "";
        }
        m_pSoundSource = new CExoSoundSource(sSound);
        if (m_pSoundSource != NULL)
        {
            m_pSoundSource->Set3D(1);
            m_pSoundSource->SetPriorityGroup(CExoSound::PRIORITY_GROUP_VISUAL_EFFECT);
            m_pSoundSource->SetLooping(1);
            m_pSoundSource->Play();
        }
        if (m_pAnimBase != NULL)
        {
            m_pAnimBase->SetAnimation(nAnimation, fSpeed, 0, 0);
        }
    }
}
// PC 0x006E9D90 GOG 0x006E9B20 Xbox 0x000B3C90
void CSWCVisualEffect::DoVFXRumble()
{
    g_pAppManager->m_pClientExoApp->LookUpAndPerformRumbleWithCutOff(
        m_nEffect, CClientExoApp::RUMBLE_TABLE_VISUALEFFECTS, m_vPosition);
}
// PC 0x006E9DB0 GOG 0x006E9180 Xbox 0x000B3420
CSWCVisualEffect::~CSWCVisualEffect()
{
    g_pAppManager->m_pClientExoApp->GetGameObjectArray()->Delete(m_nId);
    if (m_pSoundSource != NULL)
    {
        delete m_pSoundSource;
    }
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->UnloadModel();
        delete m_pAnimBase;
        m_pAnimBase = NULL;
    }
}
// PC 0x006E9E50 GOG 0x006E9B60 Xbox 0x000B3CD0
void CSWCVisualEffect::AIUpdate()
{
    unsigned long nDay;
    unsigned long nTime;
    unsigned long nSubDay;
    unsigned long nSubTime;
    CClientExoApp* pExoApp;

    if (m_bFinished != FALSE)
    {
        return;
    }
    pExoApp = g_pAppManager->m_pClientExoApp;
    pExoApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    pExoApp = g_pAppManager->m_pClientExoApp;
    pExoApp->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastUpdateDay, m_nLastUpdateTime, &nSubDay, &nSubTime);
    m_nTimeDelta = nSubTime;
    m_nLastUpdateDay = nDay;
    m_nLastUpdateTime = nTime;
    if (m_pSoundSource != NULL)
    {
        m_pSoundSource->SetPosition(m_vPosition, 1.5f);
    }
    if (m_nAnimationDelay > 0)
    {
        if (m_nAnimationDelay > m_nTimeDelta)
        {
            m_nAnimationDelay -= m_nTimeDelta;
        }
        else
        {
            m_nAnimationDelay = 0;
            if (m_nAnimation == 1)
            {
                if (m_bOneShot != FALSE)
                {
                    m_nDuration = m_bNoExpirationDelay != 0 ? 0 : 3000;
                    m_bDurationActive = TRUE;
                }
                else
                {
                    SetAnimation(2);
                }
            }
            else if (m_nAnimation == 3)
            {
                m_nDuration = 3000;
                m_bDurationActive = TRUE;
            }
        }
    }
    if (m_bDurationActive != FALSE)
    {
        if (m_nDuration <= m_nTimeDelta)
        {
            if (m_bDeleteWhenFinished != FALSE)
            {
                delete this;
                return;
            }
            if (m_bAttachWhenFinished != FALSE)
            {
                AttachToScene(NULL);
            }
            m_bFinished = TRUE;
            m_bDurationActive = FALSE;
        }
        else
        {
            m_nDuration -= m_nTimeDelta;
        }
    }
}
// PC 0x006E9FD0 GOG 0x006E9AF0 Xbox 0x000B3C60
void CSWCVisualEffect::UnloadCachedVFX()
{
    CAurObject* pCachedObject;

    while (m_lstCachedVFX.m_pcExoLinkedListInternal->m_pHead != NULL)
    {
        pCachedObject = (CAurObject*)m_lstCachedVFX.m_pcExoLinkedListInternal->RemoveHead();
        delete pCachedObject;
    }
}
// PC 0x006EA020 GOG 0x006E9CE0 Xbox 0x000B3E50
void CSWCVisualEffect::SetPosition(const Vector& vPosition)
{
    if (m_pSoundSource != NULL)
    {
        m_pSoundSource->SetPosition(vPosition, 1.5f);
    }
    CSWCObject::SetPosition(vPosition);

    Quaternion qOrientation;
    if (m_nEffect == EFFECT_UNHILITED_FIRST ||
        m_nEffect == EFFECT_UNHILITED_SECOND)
    {
        if (g_pAppManager->m_pClientExoApp->GetPlayerCreature() != NULL)
        {
            Vector vDirection;
            Vector vPlayerPosition = g_pAppManager->m_pClientExoApp->GetPlayerCreature()->m_vPosition;
            vDirection = vPlayerPosition - vPosition;
            if (vDirection * vDirection > 0.00001f)
            {
                vDirection = normalize(vDirection);
                qOrientation = RotationArc(Vector(0.0f, 1.0f, 0.0f), vDirection);
                qOrientation = YawPitchRoll(Yaw(qOrientation), 0.0f, 0.0f);
            }
        }
        UnHilite(HILITE_CHANNEL_VISUAL_EFFECT);
    }
    if (m_bGroundEffect != FALSE)
    {
        CSWCArea* pArea = g_pAppManager->m_pClientExoApp->GetModule()->m_pArea;
        CAurScene* pScene = pArea->m_pScene;
        if (pScene != NULL)
        {
            CHitInfo cHitInfo(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
            Vector vHit;
            cHitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
            cHitInfo.m_nFlags = g_pAppManager->GetClientExoApp()->GetHitCheckMaterialMask();
            Vector vStart = vPosition;
            vStart.m_fZ += 10.0f;
            Vector vEnd = vPosition;
            vEnd.m_fZ -= 10.0f;
            if (pScene->HitCheck(vStart, vEnd, &vHit, &cHitInfo) != 0)
            {
                qOrientation = RotationArc(Vector(0.0f, 0.0f, 1.0f),
                                           cHitInfo.m_vOutputNormal) * qOrientation;
            }
        }
    }
    if (m_pAnimBase != NULL)
    {
        m_pAnimBase->SetOrientation(qOrientation);
    }
}
