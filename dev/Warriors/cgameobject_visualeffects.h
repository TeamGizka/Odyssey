#ifndef _CGAMEOBJECT_VISUALEFFECTS_H_
#define _CGAMEOBJECT_VISUALEFFECTS_H_

#include "exobase.h"
#include "../Math3D/math3d.h"

class CGameObject;
class CVisualEffect;
class CResGFF;
class CResStruct;
class CResRef;

// The visual effects the game code names, rows of visualeffects.2da
#define VFX_PAUSED_SELECTION        8009
#define VFX_SELECTED_AIOPPONENT     8016
#define VFX_HENCHMAN_APPEAR         8104

enum EffectLodability
{
    EFFECT_LOD_NEVER = 0,
    EFFECT_LOD_ALWAYS = 1,
    EFFECT_LOD_LOW = 2,
    EFFECT_LOD_HIGH = 3
};

///////////////////////////////////////////////////////////////////////////////
//  CGameObject_VisualEffects
//
//  The visual effects attached to a game object.
///////////////////////////////////////////////////////////////////////////////

class CGameObject_VisualEffects
{
public:
    CGameObject* m_pParent;
    CGameObject* GetParent() const { return m_pParent; }
    CExoLinkedList m_lVisualEffects;

    CGameObject_VisualEffects();
    ~CGameObject_VisualEffects();

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    BOOL CreatePixelFlare(int nFlare);
    BOOL CreateAmpEffect(int nAmp);
    void KillAllVisualEffects();
    void StopAllVisualEffects();
    void ActivateHardCodedVisualWithHighestPriority(unsigned char nEffectClass, CVisualEffect* pExclude);
    void DetachVisualEffectsMatchingHardCodedClass(CVisualEffect* pEffect);
    BOOL HasVisualEffectApplied(unsigned long nVisualEffect);
    BOOL Create(unsigned short nVisualEffect, BOOL bOneShot, EffectLodability eLod, unsigned long nDuration, int nAngle, unsigned long oidCreator, const CExoString& sCreatorNode, const CExoString& sTargetNode, const Vector& vOffset);
    BOOL CreateInArea(unsigned short nVisualEffect, BOOL bOneShot, EffectLodability eLod, const Vector& vPosition, unsigned long nDuration, int nAngle);
    BOOL Destroy(unsigned short nVisualEffect);
    void UpdateVisualEffectsList();
    BOOL RefreshVisualEffects(BOOL bForce);
    BOOL FireAndForget(CResRef& cResRef, const Vector& vPosition);
};

#endif
