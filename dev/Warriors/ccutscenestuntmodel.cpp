///////////////////////////////////////////////////////////////////////////////
//  ccutscenestuntmodel.cpp
//
//  The stunt models and props of a cutscene.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "ccutscenestuntmodel.h"
#include "canimbase.h"
#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "CCreature.h"
#include "cgameobject.h"
#include "cgameobject_ai.h"
#include "cobjectstorage.h"

#define ANIMATION_LOOPING           2
#define ANIMATION_HOLD_AND_BLOCK    67
#define ANIMATION_PAUSED            64
#define ANIMBASE_ATTACH_FLAGS       3
#define CREATURE_EMOTION_STUNT      6

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00452030
CCutsceneStuntModel::CCutsceneStuntModel()
{
    m_oidOwner = CObjectId::INVALID_OID;
    m_pModel = NULL;
    m_pHeadModel = NULL;
    m_pAnimBase = NULL;
    m_bPausingConversation = FALSE;
    m_fAnimationLength = 0.0f;
    m_sStuntTag = "";
    m_sAttachPart = "";
    m_sModel = "";
    m_bProp = FALSE;
    m_bKeepActive = TRUE;
}

// PC 0x004520E0
CCutsceneStuntModel::~CCutsceneStuntModel()
{
    if (!m_bProp && m_pModel)
    {
        m_pModel->RemoveAddInAnimations(m_sModel.CStr());
        m_pModel = NULL;
    }
    if (!m_bProp && m_pHeadModel)
    {
        m_pHeadModel->RemoveAddInAnimations(m_sModel.CStr());
        m_pHeadModel = NULL;
    }
    if (!m_bProp)
    {
        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidOwner);
        if (pOwner && !m_bKeepActive)
        {
            pOwner->Deactivate(FALSE);
        }
    }
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
}

// PC 0x004529C0
CCutsceneStuntModelManager::CCutsceneStuntModelManager()
{
    m_lStuntModels.num = 0;
}

// PC 0x004529D0
CCutsceneStuntModelManager::~CCutsceneStuntModelManager()
{
    Clean(NULL);
}

// PC 0x004521D0
void CCutsceneStuntModelManager::Update(CGameObject* pConversationObject)
{
    for (int i = 0; i < m_lStuntModels.num; i++)
    {
        if (m_lStuntModels[i]->m_fAnimationLength > 0.0f)
        {
            m_lStuntModels[i]->m_fAnimationLength -= g_pAppBase->GetFrameTime();
        }
        if (m_lStuntModels[i]->m_fAnimationLength < 0.0f && m_lStuntModels[i]->m_bPausingConversation && !m_lStuntModels[i]->m_bProp)
        {
            m_lStuntModels[i]->m_bPausingConversation = FALSE;
            CGameObject_AI* pAI = pConversationObject->GetCGameObject_AI();
            pAI->m_bInConversation -= min(pAI->m_bInConversation, 1);
        }
    }
}

// PC 0x00452350
void CCutsceneStuntModelManager::Clean(CGameObject* pConversationObject)
{
    while (m_lStuntModels.num > 0)
    {
        if (m_lStuntModels[0])
        {
            if (m_lStuntModels[0]->m_bPausingConversation && !m_lStuntModels[0]->m_bProp && pConversationObject)
            {
                CGameObject_AI* pAI = pConversationObject->GetCGameObject_AI();
                pAI->m_bInConversation -= min(pAI->m_bInConversation, 1);
            }
            if (m_lStuntModels[0] && !m_lStuntModels[0]->m_bProp)
            {
                m_lStuntModels[0]->m_pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
                m_lStuntModels[0]->m_pModel->DisableAlwaysRender();
                m_lStuntModels[0]->m_pModel->SetOverrideAnimScale(0.0f);
                if (m_lStuntModels[0]->m_pHeadModel)
                {
                    m_lStuntModels[0]->m_pHeadModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
                    m_lStuntModels[0]->m_pHeadModel->DisableAlwaysRender();
                    m_lStuntModels[0]->m_pModel->SetOverrideAnimScale(0.0f);
                }
            }
            CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_lStuntModels[0]->m_oidOwner);
            if (pOwner)
            {
                pOwner->ClearBit(GAMEOBJECT_BIT_ANIMATION_LOCKED);
                if (pOwner->AsCCreature())
                {
                    pOwner->AsCCreature()->SetPositionFar(pOwner->AsCCreature()->CCreature::GetCGameObject_Positional()->GetPosition(), TRUE);
                    pOwner->AsCCreature()->LoadSharedCombatStuntmodel();
                    pOwner->AsCCreature()->SetPauseAnimation(0);
                    pOwner->AsCCreature()->ResetHeight();
                }
            }
            delete m_lStuntModels[0];
            m_lStuntModels[0] = NULL;
            m_lStuntModels.DelIndex(0);
        }
    }
}

// PC 0x00452A30
void CCutsceneStuntModelManager::AddStuntModel(CObjectId& oidTarget, CExoString& sModel, CExoString& sAnimation, CGameObject* pConversationObject, bool bLoopingAnimation, bool bMoveToOrigin, bool bPauseConversation, float fTargetScale)
{
    if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0)
    {
        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pOwner && pOwner->GetAnimBase())
        {
            if (pOwner->AsCCreature() && fTargetScale != -1.0f)
            {
                pOwner->AsCCreature()->ResetHeight();
                pOwner->AsCCreature()->NormalizeHeight(fTargetScale);
            }
            CCutsceneStuntModel* pStuntModel = FindStuntModelByOwner(oidTarget);
            pOwner->GetCGameObject_AI()->SetLockOrientationToObject(CObjectId::INVALID_ID);
            pOwner->GetCGameObject_AI()->ClearAllActions();
            if (pStuntModel == NULL)
            {
                pStuntModel = new CCutsceneStuntModel();
                m_lStuntModels.Add(pStuntModel);
                pStuntModel->m_bKeepActive = TRUE;
            }
            Gob* pModel = pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            if (pModel && pStuntModel->m_sModel != sModel)
            {
                pModel->RemoveAddInAnimations(NULL);
                pModel->LoadAddInAnimations(sModel.CStr(), 0);
                pModel->EndLookAtAnimate();
                pModel->EnableAlwaysRender();
                pModel->EnableInCutscene();
                pModel->SetNeedsSpecialAnimReset();
                pModel->SetOverrideAnimScale(0.0f);
                Gob* pHeadModel = pOwner->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);
                if (pHeadModel)
                {
                    pHeadModel->RemoveAddInAnimations(NULL);
                    pHeadModel->LoadAddInAnimations(sModel.CStr(), 0);
                    pHeadModel->EndLookAtAnimate();
                    pHeadModel->EnableAlwaysRender();
                    pHeadModel->EnableInCutscene();
                    pHeadModel->SetNeedsSpecialAnimReset();
                    pHeadModel->SetOverrideAnimScale(0.0f);
                    pStuntModel->m_pHeadModel = pHeadModel;
                }
            }
            if (bMoveToOrigin)
            {
                pModel->SetPositionFar(Vector(0.0f, 0.0f, 0.0f));
                pModel->SetOrientation(Quaternion(Vector(0.0f, 0.0f, 1.0f), 0.0f));
            }
            pStuntModel->m_oidOwner = oidTarget;
            pStuntModel->m_pModel = pModel;
            pStuntModel->m_sModel = sModel;
            pOwner->SetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED);
            if (pOwner->AsCCreature())
            {
                pOwner->AsCCreature()->StopLipSync();
                pOwner->AsCCreature()->SetEmotion((ECreatureEmotions)CREATURE_EMOTION_STUNT, FALSE, 0.0f);
            }
            float fTime = 0.0f;
            pStuntModel->m_pModel->GetAnimation(sAnimation.CStr(), &fTime, &pStuntModel->m_fAnimationLength);
            if (bLoopingAnimation)
            {
                pStuntModel->m_pModel->PlayAnimation("pause", 1.0f, 0, 0.0f, -1.0f, NULL);
                EXOASSERTMSG(pStuntModel->m_pModel->PlayAnimation(sAnimation.CStr(), 1.0f, ANIMATION_LOOPING, 0.0f, -1.0f, NULL), (CExoString("Animator Cutscene: Model: ") + sModel + CExoString(" Animation: ") + sAnimation + CExoString(" NOT FOUND!")).CStr());

                if (pStuntModel->m_pHeadModel)
                {
                    pStuntModel->m_pHeadModel->PlayAnimation("pause", 1.0f, 0,
                                                             0.0f, -1.0f, NULL);
                    pStuntModel->m_pHeadModel->PlayAnimation(sAnimation.CStr(), 1.0f, ANIMATION_LOOPING,
                                                             0.0f, -1.0f, NULL);
                }
            }
            else
            {
                pStuntModel->m_pModel->PlayAnimation("pause", 1.0f, 0, 0.0f, -1.0f, NULL);
                EXOASSERTMSG(pStuntModel->m_pModel->PlayAnimation(sAnimation.CStr(), 1.0f, ANIMATION_HOLD_AND_BLOCK, 0.0f, -1.0f, NULL), (CExoString("Animator Cutscene: Model: ") + sModel + CExoString(" Animation: ") + sAnimation + CExoString(" NOT FOUND!")).CStr());
                if (pStuntModel->m_pHeadModel)
                {
                    pStuntModel->m_pHeadModel->PlayAnimation("pause", 1.0f, 0, 0.0f, -1.0f, NULL);
                    pStuntModel->m_pHeadModel->PlayAnimation(sAnimation.CStr(), 1.0f, ANIMATION_HOLD_AND_BLOCK, 0.0f, -1.0f, NULL);
                }
            }
            if (pConversationObject && bPauseConversation)
            {
                pStuntModel->m_bPausingConversation = TRUE;
                g_pAppBase->GetCampaign()->CutscenePauseConversation();
            }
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

// PC 0x004531A0
BOOL CCutsceneStuntModelManager::LoadProp(CResRef& cResRef, CExoString& sPropTag)
{
    CCutsceneStuntModel* pStuntModel = NULL;
    BOOL bResult = FALSE;
    if (!(g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
    {
        return FALSE;
    }
    pStuntModel = FindStuntModelByStuntTag(sPropTag);
    if (pStuntModel == NULL)
    {
        if (cResRef.IsValid())
        {
            pStuntModel = new CCutsceneStuntModel();
            pStuntModel->m_sStuntTag = sPropTag;
            pStuntModel->m_pAnimBase = new CAnimBase();
            BOOL bLoaded = pStuntModel->m_pAnimBase->LoadModel(cResRef, ANIMBASE_MODEL_BODY);
            if (!bLoaded)
            {
                CExoString sMessage;
                sMessage.Format("Failed to load model for stunt model prop ResRef : %s", cResRef.GetResRefStr());
                EXOWARNING(FALSE, sMessage.CStr());

                delete pStuntModel;
                return FALSE;
            }

            // A prop is part of the scene from the moment it is loaded
            pStuntModel->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->EnableAlwaysRender();
            pStuntModel->m_pAnimBase->AttachToScene(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene());

            // It has no owner, so the cutscene frees it by its tag
            pStuntModel->m_bProp = TRUE;
            m_lStuntModels.Add(pStuntModel);

            bResult = TRUE;
        }
        else
        {
            CExoString sMessage;
            sMessage.Format("Invalid ResRef for stunt model prop: %s",
                            cResRef.GetResRefStr());
            EXOWARNING(cResRef.IsValid(), sMessage.CStr());
        }
    }
    return bResult;
}

// PC 0x004533F0
BOOL CCutsceneStuntModelManager::UnloadProp(CExoString& sPropTag)
{
    if (!(g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
    {
        return FALSE;
    }
    return DeleteStuntModelByStuntTag(sPropTag);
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

// PC 0x00453410
BOOL CCutsceneStuntModelManager::AttachProp(CExoString& sPropTag, CExoString& sAttachTarget, CExoString& sPart)
{
    BOOL bResult = FALSE;
    if (!(g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
    {
        return FALSE;
    }
    CCutsceneStuntModel* pProp = FindStuntModelByStuntTag(sPropTag);
    if (pProp)
    {
        CCutsceneStuntModel* pTarget = FindStuntModelByStuntTag(sAttachTarget);
        if (pTarget == NULL)
        {
            CObjectId oidTarget = g_pAppBase->GetCampaign()->FindObjectInTagLookup(sAttachTarget.LowerCase().CStr(), 0, 0);
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
            if (pObject == NULL)
            {
                EXOWARNING(FALSE, "Could not find game object to attach prop!");
            }
            else if (pObject->GetAnimBase())
            {
                pProp->m_pModel = pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
                pProp->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->AttachToObject(pProp->m_pModel, sPart.CStr(), 0, ANIMBASE_ATTACH_FLAGS);
                pProp->m_sAttachPart = sPart;
                bResult = TRUE;
            }
        }
        else if (pTarget->m_bProp)
        {
            pProp->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->AttachToObject(pTarget->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY), sPart.CStr(), 0, ANIMBASE_ATTACH_FLAGS);
            pProp->m_sAttachPart = sPart;
        }
        else
        {
            pProp->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->AttachToObject(pProp->m_pModel, sPart.CStr(), 0, ANIMBASE_ATTACH_FLAGS);
            pProp->m_sAttachPart = sPart;
        }
    }
    return bResult;
}

// PC 0x00453630
BOOL CCutsceneStuntModelManager::DetachProp(CExoString& sPropTag)
{
    BOOL bResult = FALSE;
    if (!(g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
    {
        return FALSE;
    }
    CCutsceneStuntModel* pProp = FindStuntModelByStuntTag(sPropTag);
    if (pProp && pProp->m_pAnimBase)
    {
        pProp->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->AttachToObject(NULL, NULL, 0, ANIMBASE_ATTACH_FLAGS);
        pProp->m_sAttachPart = "";
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x004536A0
BOOL CCutsceneStuntModelManager::SetPropPosition(CExoString& sPropTag, Vector vPosition)
{
    BOOL bResult = FALSE;
    if (!(g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
    {
        return FALSE;
    }
    CCutsceneStuntModel* pProp = FindStuntModelByStuntTag(sPropTag);
    if (pProp)
    {
        pProp->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->SetPositionFar(vPosition);
        bResult = TRUE;
    }
    return bResult;
}

BOOL CCutsceneStuntModelManager::SetPropOrientation(CExoString& sPropTag, Vector vOrientation)
{
    BOOL bResult = FALSE;
    if (!(g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
    {
        return FALSE;
    }
    CCutsceneStuntModel* pProp = FindStuntModelByStuntTag(sPropTag);
    if (pProp)
    {
        pProp->m_pAnimBase->SetOrientation(vOrientation);
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00453720
BOOL CCutsceneStuntModelManager::SetPropOrientation(CExoString& sPropTag, const Quaternion& qOrientation)
{
    BOOL bResult = FALSE;
    if (!(g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
    {
        return FALSE;
    }
    CCutsceneStuntModel* pProp = FindStuntModelByStuntTag(sPropTag);
    if (pProp)
    {
        pProp->m_pAnimBase->SetOrientation(qOrientation);
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00453770
BOOL CCutsceneStuntModelManager::PlayPropAnimation(CExoString& sPropTag, CExoString& sAnimation, BOOL bLooping)
{
    BOOL bResult = FALSE;
    if (!(g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
    {
        return FALSE;
    }
    CCutsceneStuntModel* pProp = FindStuntModelByStuntTag(sPropTag);
    if (pProp)
    {
        Gob* pModel = pProp->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
        pModel->EnableAlwaysRender();
        float fTime = 0.0f;
        pModel->GetAnimation(sAnimation.CStr(), &fTime, &pProp->m_fAnimationLength);
        if (bLooping)
        {
            pModel->PlayAnimation(sAnimation.CStr(), 1.0f, ANIMATION_LOOPING, 0.0f, -1.0f, NULL);
        }
        else
        {
            pModel->PlayAnimation(sAnimation.CStr(), 1.0f, ANIMATION_HOLD_AND_BLOCK, 0.0f, -1.0f, NULL);
        }
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00452710
CCutsceneStuntModel* CCutsceneStuntModelManager::FindStuntModelByOwner(CObjectId oidOwner)
{
    for (int i = 0; i < m_lStuntModels.num; i++)
    {
        if (m_lStuntModels[i]->m_oidOwner == oidOwner && !m_lStuntModels[i]->m_bProp)
        {
            return m_lStuntModels[i];
        }
    }
    return NULL;
}

// PC 0x004527C0
CCutsceneStuntModel* CCutsceneStuntModelManager::FindStuntModelByStuntTag(CExoString& sStuntTag)
{
    for (int i = 0; i < m_lStuntModels.num; i++)
    {
        if (m_lStuntModels[i]->m_sStuntTag == sStuntTag)
        {
            return m_lStuntModels[i];
        }
    }
    return NULL;
}

// PC 0x00452850
BOOL CCutsceneStuntModelManager::DeleteStuntModelByStuntTag(CExoString& sStuntTag)
{
    CCutsceneStuntModel* pStuntModel = NULL;
    for (int i = 0; i < m_lStuntModels.num; i++)
    {
        if (m_lStuntModels[i] && m_lStuntModels[i]->m_sStuntTag == sStuntTag)
        {
            pStuntModel = m_lStuntModels[i];
        }
    }
    if (pStuntModel)
    {
        if (!pStuntModel->m_bProp)
        {
            CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(pStuntModel->m_oidOwner);
            if (pOwner)
            {
                pOwner->ClearBit(GAMEOBJECT_BIT_ANIMATION_LOCKED);
            }
            pStuntModel->m_pModel->PlayAnimation("pause", 1.0f, ANIMATION_PAUSED, 0.0f, -1.0f, NULL);
            pStuntModel->m_pModel->DisableAlwaysRender();
            pStuntModel->m_pModel->DisableInCutscene();
            if (pStuntModel->m_pHeadModel)
            {
                pStuntModel->m_pHeadModel->PlayAnimation("pause", 1.0f, ANIMATION_PAUSED, 0.0f, -1.0f, NULL);
                pStuntModel->m_pHeadModel->DisableAlwaysRender();
                pStuntModel->m_pHeadModel->DisableInCutscene();
            }
            pOwner->AsCCreature();
        }
        delete pStuntModel;
    }
    return TRUE;
}
