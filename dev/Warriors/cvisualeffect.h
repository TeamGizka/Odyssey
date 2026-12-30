#ifndef _CVISUALEFFECT_H_
#define _CVISUALEFFECT_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../exosound/exosound.h"
#include "cgameobject_visualeffects.h"

class CAnimBaseVisualEffect;
class CArea;
class CAurObject;
class CGameObject;

// The hard coded classes of a visual effect, column Type of visualeffects.2da
#define HARDCODED_EFFECT_NONE       255
#define HARDCODED_EFFECT_TEXTURE    1
#define HARDCODED_EFFECT_ENVIRONMENT_MAP 2
#define HARDCODED_EFFECT_BEAM       3
#define HARDCODED_EFFECT_BUMPED_OUT_SHELL 5
#define HARDCODED_EFFECT_MOTION_BLUR 6

// The states of the model's animation
#define VISUAL_EFFECT_NONE          400
#define VISUAL_EFFECT_IMPACT        401
#define VISUAL_EFFECT_DURATION      402
#define VISUAL_EFFECT_CESSATION     403

// The states of the hard coded part
#define HARDCODED_STATE_NONE        0
#define HARDCODED_STATE_TIMED       1
#define HARDCODED_STATE_DURATION    2

///////////////////////////////////////////////////////////////////////////////
//  CVisualEffect
//
//  A visual effect played on an object or in an area (332 bytes).
///////////////////////////////////////////////////////////////////////////////

class CVisualEffect
{
public:
    CVisualEffect(CGameObject_VisualEffects* pVisualEffects);
    ~CVisualEffect();

    void Construct();
    // PC 0x004E3750
    CExoString GetTargetNode() { return m_sTargetNode; }
    unsigned short GetVisualEffect() const { return m_nVisualEffect; }
    BOOL IsDone();
    void RemoveBeam();
    BOOL LoadBeam();
    void UnloadHardCodedVisualEffect();
    CGameObject* GetTargetGameObject();
    void DetachVisualEffect();
    void AttachBeam();
    void ApplyBumpedOutShell();
    void RemoveBumpedOutShell();
    void ApplyMotionBlur();
    void RemoveMotionBlur();
    BOOL Reapply_IncrementReferenceCount(unsigned long nDuration);
    Vector GetPosition();
    void ReportEffectLodability();
    void SetDeletedByLod();
    BOOL LoadVisualEffect(unsigned short nVisualEffect, BOOL bOneShot, unsigned long nDuration, EffectLodability eLod, unsigned long oidTarget, unsigned long oidCreator, const CExoString& sCreatorNode, const CExoString& sTargetNode, Vector vOffset, Vector vPosition);
    BOOL FireAndForget(CResRef& cModel, EffectLodability eLod, const Vector& vPosition, unsigned long oidTarget);
    void UnloadVisualEffect();
    void ApplyTextureReplace();
    void ApplyEnvironmentMap();
    void ApplyBeam();
    void RemoveTextureReplace();
    void RemoveEnvironmentMap();
    void AttachVFXModelToTargetModel(CAurObject* pModel, CAurObject* pTargetModel, const CExoString& sNode);
    void ApplyHardCodedVisualEffect();
    void RemoveHardCodedVisualEffect();
    void ReAttachVisualEffect();
    void UpdateMotionBlur();
    BOOL ShowVisualEffect(BOOL bForce);
    void StartVisualEffect();
    void StopVisualEffect(BOOL bRemoveAll);
    void KillVisualEffect();
    void Update();
    void EnableHardCodedEffectShadow(BOOL);
    int GetHardCodedCessationLength();
    int GetHardCodedImpactLength();
    CGameObject* GetSourceGameObject();

    void HideVisualEffect();
    BOOL LoadHardCodedVisualEffect();
    BOOL LodAllowsSound();
    void RemoveFromLodabilityTable();
    void RestoreObjectPosition();
    void SetEffectDone();
    void UpdateHardCodedVisualEffect();

    static short m_nMotionBlurVFXCount;

    CExoString m_sCreatorNode;              // +0
    CExoString m_sTargetNode;               // +12
    CExoString m_sProgModel;                // +24, the model of the hard coded part
    CExoString m_sProgTexture;              // +36
    Vector m_vOffset;                       // +48
    unsigned long m_oidTarget;              // +60
    unsigned long m_oidCreator;             // +64
    unsigned long m_nAnimationTime;         // +68, what remains of the animation, in milliseconds
    unsigned short m_nAnimationState;       // +72, VISUAL_EFFECT_
    CAurObject* m_pModel;                   // +76
    CAurObject* m_pEffectModel;             // +80, the beam
    unsigned long m_nFadeTime;              // +84
    unsigned long m_nHardCodedEffectTime;   // +88
    BOOL m_bVisualEffectShown;               // +92
    BOOL m_bVisualEffectDone;                // +96
    BOOL m_bFading;                   // +100
    BOOL m_bVisualEffectStopped;             // +104
    BOOL m_bHardCodedEffectDone;             // +108
    unsigned short m_nVisualEffect;         // +112, a row label of visualeffects.2da
    unsigned char m_nHardCodedEffectState;  // +114, HARDCODED_STATE_
    unsigned char m_nReserved115;           // +115, not named yet
    unsigned char m_bHasDuration;           // +116, cleared for a one shot effect
    unsigned char m_pReserved117[11];       // +117, not named yet
    int m_nReserved128;                     // +128, not named yet
    unsigned char m_nBumpedOutAlpha;        // +132, name inferred: set with the bumped out shell
    unsigned char m_nHardCodedEffectClass;  // +133, HARDCODED_EFFECT_
    BOOL m_bAttached;                        // +136
    unsigned char m_pReserved140[4];        // +140, not named yet
    int m_nReserved144;                     // +144, not named yet
    CExoString m_sSound;                    // +148
    CSoundCue m_cSoundCue;                  // +160
    BOOL m_bRumblePerformed;                 // +252
    BOOL m_bHardCodedEffectApplied;          // +256
    unsigned char m_pReserved260[4];        // +260, not named yet
    unsigned long m_nFrameTime;             // +264, the last frame, in milliseconds
    int m_nShakeType;                       // +268
    int m_nShakeDelay;                      // +272
    int m_nShakeDuration;                   // +276
    int m_nRumblePattern;                   // +280
    float m_fRumbleCutOff;                  // +284
    float m_fRumbleRadius;                  // +288
    BOOL m_bLodReported;                     // +292
    BOOL m_bInLodList;                       // +296
    BOOL m_bDeletedByLod;                    // +300
    CAnimBaseVisualEffect* m_pAnimBase;     // +304, the model of an effect of an area
    CArea* m_pArea;                         // +308
    unsigned int m_nDuration;               // +312
    int m_nReferenceCount;                  // +316
    unsigned char m_pReserved320[4];        // +320, not named yet
    EffectLodability m_eLod;                // +324
    CGameObject_VisualEffects* m_pVisualEffects; // +328
};

#endif
