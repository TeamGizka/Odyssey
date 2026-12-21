///////////////////////////////////////////////////////////////////////////////
//  cgameobject_visualeffects.cpp
//
//  The visual effects attached to a game object.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "../exosound/exosound.h"
#include "cgameobject_visualeffects.h"
#include "ampeffect.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameobject.h"
#include "crules.h"
#include "cvisualeffect.h"

// The effects of a class stand in the order of their bumped out alpha, this is none of them
#define HARDCODED_EFFECT_NONE       255
#define HARDCODED_EFFECT_ANY        3

// The effect that keeps moving while the game is paused
#define VFX_PAUSED_SELECTION        8009

// PC 0x004E3770
CGameObject_VisualEffects::CGameObject_VisualEffects()
{
    m_pParent = NULL;
}

// PC 0x004E3A40
CVisualEffect* CGameObject_VisualEffects::CreateAmpEffect(int nAmp)
{
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_AMPEFFECTS);
    CExoString sFile;
    pTable->GetCExoStringEntry(nAmp, "File", &sFile);
    if (!sFile.IsEmpty())
    {
        float fBlendTime = 0.0f;
        pTable->GetFLOATEntry(nAmp, "BlendTime", &fBlendTime);
        CAmpEffect::Create(CResRef(sFile), fBlendTime);
    }
    return (CVisualEffect*)TRUE;
}

// PC 0x004E3B60
void CGameObject_VisualEffects::KillAllVisualEffects()
{
    while (m_lVisualEffects.GetHeadPos())
    {
        CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.RemoveHead();
        if (pEffect)
        {
            pEffect->KillVisualEffect();
            delete pEffect;
        }
    }
}

// PC 0x004E3BA0
void CGameObject_VisualEffects::ActivateHardCodedVisualWithHighestPriority(unsigned char nClass, CVisualEffect* pExclude)
{
    unsigned char nPriority = HARDCODED_EFFECT_NONE;
    if (nClass == HARDCODED_EFFECT_NONE)
    {
        return;
    }
    CVisualEffect* pHighest = NULL;
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    while (pPosition)
    {
        if (!pEffect->m_bHardCodedEffectDone && pEffect->m_nHardCodedEffectClass == nClass)
        {
            if (pEffect->m_nBumpedOutAlpha == 0)
            {
                if (!pEffect->m_bAttached)
                {
                    pEffect->ReAttachVisualEffect();
                }
            }
            else if (pEffect->m_nBumpedOutAlpha <= nPriority)
            {
                nPriority = pEffect->m_nBumpedOutAlpha;
                pHighest = pEffect;
            }
        }
        pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
    }
    pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
    pPosition = m_lVisualEffects.GetHeadPos();
    while (pPosition)
    {
        if (!pEffect->m_bHardCodedEffectDone && pEffect->m_nHardCodedEffectClass == nClass && pEffect->m_nBumpedOutAlpha != 0)
        {
            if (pEffect == pHighest)
            {
                if (!pEffect->m_bAttached)
                {
                    pEffect->ReAttachVisualEffect();
                }
            }
            else if (pEffect->m_bAttached)
            {
                pEffect->DetachVisualEffect();
            }
        }
        pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
    }
}

// PC 0x004E3C90
void CGameObject_VisualEffects::DetachVisualEffectsMatchingHardCodedClass(CVisualEffect* pEffect)
{
    CVisualEffect* pOther = (CVisualEffect*)m_lVisualEffects.GetTail();
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetTailPos();
    while (pPosition)
    {
        if (pEffect->m_nHardCodedEffectClass != HARDCODED_EFFECT_ANY && pEffect->m_nHardCodedEffectClass == pOther->m_nHardCodedEffectClass && pEffect != pOther && pOther->m_nBumpedOutAlpha != 0 && !pOther->m_bHardCodedEffectDone)
        {
            if (pOther->m_bAttached)
            {
                pOther->DetachVisualEffect();
            }
            return;
        }
        pOther = (CVisualEffect*)m_lVisualEffects.GetPrev(pPosition);
    }
}

// PC 0x004E3D10
BOOL CGameObject_VisualEffects::HasVisualEffectApplied(unsigned long nVisualEffect)
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetTailPos();
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetTail();
    while (pPosition)
    {
        if (pEffect->m_nVisualEffect == nVisualEffect)
        {
            return TRUE;
        }
        pEffect = (CVisualEffect*)m_lVisualEffects.GetPrev(pPosition);
    }
    return FALSE;
}

// PC 0x004E3D60
CGameObject_VisualEffects::~CGameObject_VisualEffects()
{
    KillAllVisualEffects();
}

// PC 0x004E4360
BOOL CGameObject_VisualEffects::Destroy(unsigned short nVisualEffect)
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
    while (pPosition)
    {
        if (pEffect->m_nVisualEffect == nVisualEffect && !pEffect->m_bHardCodedEffectDone)
        {
            DetachVisualEffectsMatchingHardCodedClass(pEffect);
            pEffect->StopVisualEffect(FALSE);
            ActivateHardCodedVisualWithHighestPriority(pEffect->m_nHardCodedEffectClass, pEffect);
            return TRUE;
        }
        pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
    }
    return FALSE;
}

// PC 0x004E43E0
void CGameObject_VisualEffects::UpdateVisualEffectsList()
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    if (pPosition)
    {
        CVisualEffect* pEffect = (CVisualEffect*)pPosition->m_pData;
        while (pEffect)
        {
            pEffect->Update();
            ActivateHardCodedVisualWithHighestPriority(pEffect->m_nHardCodedEffectClass, pEffect);
            if (pEffect->IsDone())
            {
                if (!pEffect->m_bHasDuration)
                {
                    DetachVisualEffectsMatchingHardCodedClass(pEffect);
                    ActivateHardCodedVisualWithHighestPriority(pEffect->m_nHardCodedEffectClass, pEffect);
                }
                CExoLinkedListNode* pNext = pPosition;
                CVisualEffect* pNextEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pNext);
                m_lVisualEffects.Remove(pPosition);
                delete pEffect;
                pEffect = pNextEffect;
                pPosition = pNext;
            }
            else
            {
                if (g_pAppBase->m_bCombatPaused && pEffect->m_nVisualEffect == VFX_PAUSED_SELECTION)
                {
                    pEffect->m_pModel->SetForceAnimate(true);
                    pEffect->m_pModel->AnimateExternal(g_pAppBase->m_fFrameTime);
                }
                pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
            }
        }
    }
}

BOOL CGameObject_VisualEffects::Load(CResGFF* pRes, CResStruct* pStruct)
{
    return TRUE;
}

BOOL CGameObject_VisualEffects::Save(CResGFF* pRes, CResStruct* pStruct)
{
    return TRUE;
}
