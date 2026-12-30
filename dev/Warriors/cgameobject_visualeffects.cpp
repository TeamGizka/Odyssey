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
#include "ccrusteffect.h"
#include "cgameobject.h"
#include "crules.h"
#include "cvisualeffect.h"
#include "carea.h"
#include "croom.h"
#include "cengineanimation.h"
#include "canimvisualeffect.h"

// The effects of a class stand in the order of their bumped out alpha, this is none of them
#define HARDCODED_EFFECT_NONE       255
#define HARDCODED_EFFECT_ANY        3

// The effects that may stand on an object more than once
#define VFX_REPEATED_FIRST          3
#define VFX_REPEATED_SECOND         4

// The columns of the pixel flare table
#define PIXELFLARE_COLUMN_RED       1
#define PIXELFLARE_COLUMN_GREEN     2
#define PIXELFLARE_COLUMN_BLUE      3
#define PIXELFLARE_COLUMN_ALPHA     4
#define PIXELFLARE_COLUMN_TIME      5
#define PIXELFLARE_COLUMN_BLEND     6

#define DEGREES_TO_RADIANS          0.017453292f

// The effect that keeps moving while the game is paused

// PC 0x004E3770
CGameObject_VisualEffects::CGameObject_VisualEffects()
{
    m_pParent = NULL;
}

// PC 0x004E3D60
CGameObject_VisualEffects::~CGameObject_VisualEffects()
{
    KillAllVisualEffects();
}

BOOL CGameObject_VisualEffects::Load(CResGFF* pRes, CResStruct* pStruct)
{
    return TRUE;
}

BOOL CGameObject_VisualEffects::Save(CResGFF* pRes, CResStruct* pStruct)
{
    return TRUE;
}

BOOL CGameObject_VisualEffects::FireAndForget(CResRef& cResRef, const Vector& vPosition)
{
    Vector vEffect = vPosition;
    return CCrustEffect::CreateFireAndForget(cResRef, vEffect, EFFECT_LOD_HIGH, CRUST_DURATION_ANIMATION, Vector(0.0f, 0.0f, 0.0f)) != NULL;
}

// PC 0x004E3DB0
BOOL CGameObject_VisualEffects::Create(unsigned short nVisualEffect, BOOL bOneShot, EffectLodability eLod, unsigned long nDuration, int nAngle, unsigned long oidCreator, const CExoString& sCreatorNode, const CExoString& sTargetNode, const Vector& vOffset)
{
    if (m_pParent->AsCArea())
    {
        return FALSE;
    }
    int nPixelFlare = 0;
    int nRow = g_pRules->GetVisualEffectRowIndex(nVisualEffect);
    g_pRules->Get2DArrays()->Get2DA(TWODA_VISUALEFFECTS)->GetINTEntry(nRow, "PixelFlare", &nPixelFlare);
    if (nPixelFlare > 0)
    {
        return CreatePixelFlare(nPixelFlare);
    }
    int nAmpEffect = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_VISUALEFFECTS)->GetINTEntry(nRow, "AmpEffect", &nAmpEffect);
    if (nAmpEffect > 0)
    {
        return CreateAmpEffect(nAmpEffect);
    }
    if (!bOneShot && nVisualEffect != VFX_REPEATED_SECOND && nVisualEffect != VFX_REPEATED_FIRST)
    {
        CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
        CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
        while (pPosition)
        {
            if (pEffect->GetVisualEffect() == nVisualEffect && pEffect->GetTargetNode() == sTargetNode && pEffect->m_bHasDuration == TRUE && !pEffect->m_bHardCodedEffectDone)
            {
                if (pEffect->Reapply_IncrementReferenceCount(nDuration))
                {
                    return TRUE;
                }
                break;
            }
            pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
        }
    }

    CVisualEffect* pEffect = new CVisualEffect(this);
    if (!pEffect)
    {
        return FALSE;
    }
    if (!pEffect->LoadVisualEffect(nVisualEffect, bOneShot, nDuration, eLod, m_pParent->GetId().GetId(), oidCreator, sCreatorNode, sTargetNode, vOffset, Vector(0.0f, 0.0f, 0.0f)))
    {
        delete pEffect;
        return FALSE;
    }
    m_lVisualEffects.AddTail(pEffect);
    Quaternion qOrientation(Vector(0.0f, 0.0f, 1.0f), nAngle * DEGREES_TO_RADIANS);
    if (pEffect->m_pAnimBase)
    {
        pEffect->m_pAnimBase->SetOrientation(qOrientation);
    }
    pEffect->ShowVisualEffect(FALSE);
    pEffect->StartVisualEffect();
    if (pEffect->m_nHardCodedEffectClass != HARDCODED_EFFECT_NONE)
    {
        pEffect->DetachVisualEffect();
        ActivateHardCodedVisualWithHighestPriority(pEffect->m_nHardCodedEffectClass, pEffect);
    }
    return TRUE;
}

// PC 0x004E4150
BOOL CGameObject_VisualEffects::CreateInArea(unsigned short nVisualEffect, BOOL bOneShot, EffectLodability eLod, const Vector& vPosition, unsigned long nDuration, int nAngle)
{
    if (!GetParent()->AsCArea())
    {
        return FALSE;
    }
    CVisualEffect* pEffect = new CVisualEffect(this);
    if (!pEffect)
    {
        return FALSE;
    }
    if (!pEffect->LoadVisualEffect(nVisualEffect, bOneShot, nDuration, eLod, GetParent()->GetId().GetId(), 0xFFFFFFFF, "", "", Vector(0.0f, 0.0f, 0.0f), vPosition))
    {
        delete pEffect;
        return FALSE;
    }
    m_lVisualEffects.AddTail(pEffect);
    Quaternion qOrientation(Vector(0.0f, 0.0f, 1.0f), nAngle * DEGREES_TO_RADIANS);
    if (pEffect->m_pAnimBase)
    {
        pEffect->m_pAnimBase->SetOrientation(qOrientation);
    }
    pEffect->ShowVisualEffect(FALSE);
    pEffect->StartVisualEffect();
    if (pEffect->m_nHardCodedEffectClass != HARDCODED_EFFECT_NONE)
    {
        pEffect->DetachVisualEffect();
        ActivateHardCodedVisualWithHighestPriority(pEffect->m_nHardCodedEffectClass, pEffect);
    }
    return TRUE;
}

// PC 0x004E3780
BOOL CGameObject_VisualEffects::CreatePixelFlare(int nFlare)
{
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_PIXELFLARE);
    float fAlpha = 0.0f;
    float fTime = 0.0f;
    Vector vThreshold(0.0f, 0.0f, 0.0f);
    BOOL bRestoreDefault = FALSE;
    pTable->GetINTEntry(nFlare, "RestoreDefault", &bRestoreDefault);
    if (bRestoreDefault > 0 && m_pParent->GetArea()->GetRoom(m_pParent->GetRoom()))
    {
        vThreshold = m_pParent->GetArea()->GetRoom(m_pParent->GetRoom())->m_vPixelFlareThreshold;
        fAlpha = m_pParent->GetArea()->GetRoom(m_pParent->GetRoom())->m_fPixelFlareThresholdAlpha;
    }
    else
    {
        float fRed = 0.0f;
        float fGreen = 0.0f;
        float fBlue = 0.0f;
        pTable->GetFLOATEntry(nFlare, PIXELFLARE_COLUMN_RED, &fRed);
        pTable->GetFLOATEntry(nFlare, PIXELFLARE_COLUMN_GREEN, &fGreen);
        pTable->GetFLOATEntry(nFlare, PIXELFLARE_COLUMN_BLUE, &fBlue);
        pTable->GetFLOATEntry(nFlare, PIXELFLARE_COLUMN_ALPHA, &fAlpha);
        vThreshold = Vector(fRed, fGreen, fBlue);
    }

    int nBlendType = pTable->GetINTEntry(nFlare, PIXELFLARE_COLUMN_BLEND);
    pTable->GetFLOATEntry(nFlare, PIXELFLARE_COLUMN_TIME, &fTime);
    CAnimateVector* pThreshold = new CAnimateVector(ENGINEANIMATION_TYPE_PIXEL_FLARE_THRESHOLD, vThreshold, fTime, nBlendType);
    CAnimateFloat* pAlpha = new CAnimateFloat(ENGINEANIMATION_TYPE_PIXEL_FLARE_MAX_SCALE, fAlpha, fTime, nBlendType);
    pThreshold->AddToCurrentArea();
    pAlpha->AddToCurrentArea();
    return TRUE;
}

// PC 0x004E3A40
BOOL CGameObject_VisualEffects::CreateAmpEffect(int nAmp)
{
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_AMPEFFECTS);
    CExoString sFile;
    pTable->GetCExoStringEntry(nAmp, "File", &sFile);
    if (!sFile.IsEmpty())
    {
        float fValue = 0.0f;
        pTable->GetFLOATEntry(nAmp, "BlendTime", &fValue);
        {
            float fBlendTime = fValue;
            CResRef cFile(sFile);
            CAmpEffect::Create(cFile, fBlendTime);
        }
    }
    return TRUE;
}

// PC 0x004E4360
BOOL CGameObject_VisualEffects::Destroy(unsigned short nVisualEffect)
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
    while (pPosition)
    {
        if (pEffect->GetVisualEffect() == nVisualEffect && !pEffect->m_bHardCodedEffectDone)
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

// PC 0x004E43E0
void CGameObject_VisualEffects::UpdateVisualEffectsList()
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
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
            if (g_pAppBase->m_bCombatPaused && pEffect->GetVisualEffect() == VFX_PAUSED_SELECTION)
            {
                pEffect->m_pModel->SetForceAnimate(true);
                pEffect->m_pModel->AnimateExternal(g_pAppBase->GetFrameTime());
            }
            pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
        }
    }
}

// PC 0x004E3BA0
void CGameObject_VisualEffects::ActivateHardCodedVisualWithHighestPriority(unsigned char nEffectClass, CVisualEffect* pExclude)
{
    unsigned char nPriority = HARDCODED_EFFECT_NONE;
    if (nEffectClass == HARDCODED_EFFECT_NONE)
    {
        return;
    }
    CVisualEffect* pHighest = NULL;
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    while (pPosition)
    {
        if (!pEffect->m_bHardCodedEffectDone && pEffect->m_nHardCodedEffectClass == nEffectClass)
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
        if (!pEffect->m_bHardCodedEffectDone && pEffect->m_nHardCodedEffectClass == nEffectClass && pEffect->m_nBumpedOutAlpha != 0)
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
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetTailPos();
    CVisualEffect* pOther = (CVisualEffect*)m_lVisualEffects.GetTail();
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

void CGameObject_VisualEffects::StopAllVisualEffects()
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
    while (pEffect)
    {
        pEffect->StopVisualEffect(TRUE);
        pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
    }
}

BOOL CGameObject_VisualEffects::RefreshVisualEffects(BOOL bForce)
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetHeadPos();
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetHead();
    while (pPosition)
    {
        if (!pEffect->m_bHardCodedEffectDone && pEffect->m_bVisualEffectShown)
        {
            pEffect->HideVisualEffect();
            pEffect->ShowVisualEffect(FALSE);
        }
        pEffect = (CVisualEffect*)m_lVisualEffects.GetNext(pPosition);
    }
    return TRUE;
}

// PC 0x004E3D10
BOOL CGameObject_VisualEffects::HasVisualEffectApplied(unsigned long nVisualEffect)
{
    CExoLinkedListNode* pPosition = m_lVisualEffects.GetTailPos();
    CVisualEffect* pEffect = (CVisualEffect*)m_lVisualEffects.GetTail();
    while (pPosition)
    {
        if (pEffect->GetVisualEffect() == nVisualEffect)
        {
            return TRUE;
        }
        pEffect = (CVisualEffect*)m_lVisualEffects.GetPrev(pPosition);
    }
    return FALSE;
}
