#ifndef _CCRUSTEFFECT_H_
#define _CCRUSTEFFECT_H_

#include "exobase.h"
#include "exoresman.h"
#include "../exosound/exosound.h"
#include "cobjectid.h"
#include "ceffectlodmanager.h"
#include "cgameobject_visualeffects.h"

class CAurObject;
class CCreature;
class CGameEffect;
class Quaternion;

///////////////////////////////////////////////////////////////////////////////
//  CCrustEffect
//
//  An effect drawn as a crust over a creature's model, and the models it is
//  made of.
///////////////////////////////////////////////////////////////////////////////

#define CRUST_EFFECT_HEALING_DURATION 10
#define CRUST_EFFECT_CHI_MODE       16
#define CRUST_EFFECT_BLOCK          141
#define CRUST_EFFECT_GENERIC_UNBLOCKABLE 142
#define CRUST_EFFECT_UNBLOCKABLE_STATUS 174
#define CRUST_EFFECT_NO_CHI         180
#define CRUST_EFFECT_SLAM           182
#define CRUST_EFFECT_BLOCK_HIT      183
#define CRUST_EFFECT_BLOCK_HIT_LARGE 189
#define CRUST_EFFECT_BLOCK_LARGE    190
#define CRUST_EFFECT_SLAM_LARGE     191
#define CRUST_EFFECT_HARMONIC_START 241
#define CRUST_EFFECT_WFLOWER_CHAI_DIALOG 250
#define CRUST_EFFECT_WFLOWER_YAHZ_DIALOG 251

// The states of a crust effect, in the order it runs through them
#define CRUST_STATE_NONE            0
#define CRUST_STATE_START           1
#define CRUST_STATE_IMPACT          2
#define CRUST_STATE_IMPACT_PLAYING  3
#define CRUST_STATE_DURATION        4
#define CRUST_STATE_CESSATION       5
#define CRUST_STATE_DONE            6

// The durations with a meaning of their own
#define CRUST_DURATION_ANIMATION    -1
#define CRUST_DURATION_PERMANENT    -2

// A model of a crust effect (188 bytes)
class CCrustVisualEffect
{
public:
    CCrustVisualEffect();
    ~CCrustVisualEffect();

    CAurObject* m_pModel;                   // +0
    float m_fRumbleCutOff;                  // +4
    int m_nRumblePattern;                   // +8
    float m_fRumbleRadius;                  // +12
    int m_nShakeType;                       // +16
    int m_nShakeDelay;                      // +20
    int m_nShakeDuration;                   // +24
    int m_nMaterial;                        // +28, a row of effectsmaterials.2da
    CResRef m_cAmpEffect;                   // +32
    CResRef m_cModel;                       // +48
    CExoString m_sNode;                     // +64
    BOOL m_bOrientWithGround;                // +76
    BOOL m_bHasSound;                        // +80
    CExoString m_sSound;                    // +84
    CSoundCue m_cSoundCue;                  // +96
};

class CCrustEffect
{
public:
    CCrustEffect();
    ~CCrustEffect();

    static CCrustEffect* IsEffectActive(CObjectId oidTarget, int nEffect, BOOL bAny);
    static CCrustEffect* IsEffectActive(CObjectId oidTarget, CCrustEffect* pEffect);
    static void FinishAllEffects(CObjectId oidTarget);
    static void Finish(CObjectId oidTarget, int nEffect, BOOL bInstant);
    static void Finish(CCrustEffect* pEffect, BOOL bInstant);
    static void FinishWithAnimation(CObjectId oidTarget, int nEffect, CExoString& sAnimation, BOOL bInstant);
    static void PostponeAllEffects(CObjectId oidTarget);
    static void RestorePostponedEffects(CObjectId oidTarget);
    static void DestroyAllEffects(CObjectId oidTarget);
    static void Destroy(CCrustEffect* pEffect);
    static void UpdateCrustEffects(float fFrameTime);
    static void Clean();
    static CCrustEffect* Create(int nEffect, CObjectId oidTarget, EffectLodability nLod, int nDuration, BOOL bLoop, BOOL bInstant, BOOL bAttach);
    static CCrustEffect* CreateFireAndForget(CResRef cResRef, Vector& vPosition, EffectLodability nLod, int nDuration, Vector vOrientation);
    static void InitializeColumnIndexLUTs();

    CCreature* GetTargetCreature();
    CObjectId GetTargetId() const { return m_oidTarget; }
    void ReportEffectLodability();
    void RemoveFromLodList()
    {
        if (m_bInLodList)
        {
            CEffectLodManager::RemoveLodEffect(this);
            m_bInLodList = FALSE;
        }
    }
    void SetDeletedByLod();
    CCrustVisualEffect* LoadVisualEffect(int nVisualEffect, int nMaterial, BOOL bSound);
    CCrustVisualEffect* LoadVisualEffect(CResRef& cResRef, int nMaterial);
    void PlaySoundA();
    void PlayAnimation();
    BOOL AnimationDone();
    int GetLongestAnimation();
    void Reposition();
    void SetState(int nState);
    BOOL ResolveWildCardBoneName(CCreature* pCreature, CExoString& sWildCard, CExoString* pBoneName);
    void UpdateCamShake(int nFrameTime);
    void DeleteVisualEffects();
    BOOL AddVisualEffect(CCreature* pCreature, int nVisualEffect, int nMaterial, CExoString& sNode);
    BOOL AddVisualEffectPositional(CResRef& cResRef, int nMaterial, Vector& vPosition, Vector& vOrientation);
    BOOL AddVisualEffectPositional(int nVisualEffect, int nMaterial, Vector& vPosition, Quaternion& qOrientation, BOOL bSound);
    void Activate(BOOL bRealTime);
    void Deactivate();
    static void ActivatePendingEffects(CObjectId oidObject);
    BOOL AddVisualEffectPositional(int, int, Vector&, int);
    static CCrustEffect* CreateFireAndForget(int, Vector&, EffectLodability, int);
    static CCrustEffect* CreatePositional(int, Vector&, EffectLodability, int);
    static void FinishWithAnimation(CCrustEffect*, CExoString&, int);
    BOOL LodAllowsSound();
    static BOOL ReattachCrustEffects(CObjectId oidObject);
    void RemoveFromLodabilityTable();
    void UpdateAnimationSpeeds();
private:
    static int m_nNumActive;
    static int m_pVisualEffectColumnIndexLUT[11];
    static int m_pAmpEffectColumnIndexLUT[2];
    static CExoArrayList<CCrustEffect*> m_lstPostponedEffects;
    static CExoArrayList<CCrustEffect*> m_lstPendingEffects;
    static CExoArrayList<CCrustEffect*> m_lstActiveEffects;
public:
    CExoArrayList<CCrustVisualEffect*> m_lstVisualEffects; // +0
    int m_nEffect;                          // +12, a row of visualcrusts.2da
    int m_nDuration;                        // +16, in milliseconds, or CRUST_DURATION_
    int m_nState;                           // +20, CRUST_STATE_
    CObjectId m_oidTarget;                  // +24
    int m_nReserved28;                      // +28, not named yet
    int m_nReserved32;                      // +32, not named yet
    BOOL m_bTargetGone;                      // +36
    BOOL m_bPostponeable;                    // +40
    BOOL m_bPositional;                      // +44, placed in the area rather than on the model
    BOOL m_bDurationFromAnimation;           // +48
    EffectLodability m_eLod;                // +52
    CGameEffect* m_pCessationEffect;        // +56
    CGameEffect* m_pImpactEffect;           // +60
    CGameEffect* m_pDurationEffect;         // +64
    CExoString m_sCessationAnimation;       // +68
    unsigned long m_nCessationSoundFlags;   // +80
    int m_nAttachFlags;                     // +84
    CExoString m_sSound;                    // +88
    CSoundCue m_cSoundCue;                  // +100
    BOOL m_bInLodList;                       // +192
    BOOL m_bDeletedByLod;                    // +196
};

char* CCRUSTEFFECT_Reload2DAs(char* sArguments);
char* CCRUSTEFFECT_CancelEffect(char* sArguments);
char* CCRUSTEFFECT_ViewEffect(char* sArguments);

#endif
