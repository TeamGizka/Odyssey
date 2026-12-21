#ifndef _CMGPLAYERSHIP_H_
#define _CMGPLAYERSHIP_H_

#include "mgobject.h"
#include "mgprojectile.h"

class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CActionTrigger: the state of one action of the controller (28 bytes).
///////////////////////////////////////////////////////////////////////////////

class CActionTrigger
{
public:
    union
    {
        int m_nState;                       // +0, a button
        float m_fValue;                     // +0, an axis
    };
    unsigned char m_pReserved4[24];         // +4, not named yet
};

#define MGACTION_MOVE_X                 2
#define MGACTION_MOVE_Y                 11

#define MG_NUM_SPECIALS                 3

///////////////////////////////////////////////////////////////////////////////
//  CMGPlayerShip
//
//  The ship of a player (664 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMGPlayerShip : public CMGObject
{
public:
    CMGPlayerShip();
    virtual ~CMGPlayerShip() {}

    virtual void Update(float fDeltaTime);
    virtual bool IsInvulnerable() { return m_nState == MGOBJECT_STATE_INVULNERABLE || m_bInvisible; }
    virtual bool IsPlayerShip() { return true; }
    virtual CMGObject* GetNext() { return this + 1; }
    virtual void Activate();
    virtual bool TakeDamage(int nDamage);
    virtual void HandleInputEvent(const CActionTrigger* pTrigger);
    virtual void Load(CResGFF* pGFF, CResStruct* pStruct);
    virtual int FireAir() = 0;
    virtual int FireGround() = 0;
    virtual int FireSpecial() = 0;
    virtual Vector GetReticlePosition() = 0;
    virtual void PlayDamageAnimation();
    virtual void ResetShield() { m_pShield = NULL; }

    void Reset();
    bool LoadReticle(CResRef cResRef);
    void SetReticleScale(float fScale);
    int GetScorePoints() { return m_nScorePoints; }
    void SetGamepad(int nGamepad) { m_nGamepad = nGamepad; }
    int GetLives() { return m_nLives; }
    void SetModelScale(float fScale);
    void Scroll(float fDistance);
    void SpiralDown(float fDeltaTime);
    void UpdateStats();
    void UpdateHealth()
    {
        m_fHealth = (float)m_nMaxDamage - (float)m_nDamage;
        m_fMaxHealth = (float)m_nMaxDamage;
        UpdateStats();
    }
    void ShowReticle();
    void AddScorePoints(int nPoints);
    void SwitchSpecial(int nDirection);
    void SetSpecials(int* pnSpecials);
    void SetInvisibility(float fDuration);
    void PowerUp(unsigned int nType);

    float m_fMoveSpeed;                     // +212
    int m_nReserved216;                     // +216, not named yet
    int m_nReserved220;                     // +220, not named yet
    float m_fHealth;                        // +224
    float m_fBaseArmor;                     // +228
    float m_fMaxHealth;                     // +232
    int m_nSpecial;                         // +236, the special weapon in use
    int m_nReserved240;                     // +240, not named yet
    int m_nAirLevel;                        // +244
    int m_nGroundLevel;                     // +248
    int m_nReserved252;                     // +252, not named yet
    bool m_bInvisible;                      // +256
    float m_fInvisibleDuration;             // +260
    float m_fInvisibleTime;                 // +264
    float m_fBlinkDuration;                 // +268
    float m_fBlinkTime;                     // +272
    bool m_bBlink;                          // +276
    CMGWeaponStyle m_cWeaponStyle;          // +280
    float m_fMaxRoll;                       // +304
    float m_fTurnRate;                      // +308
    float m_fRoll;                          // +312
    float m_fPitch;                         // +316
    float m_fTargetRoll;                    // +320
    float m_fTargetPitch;                   // +324
    float m_fInvulnerableTime;              // +328
    CMGTrackingProjectile* m_pShield;       // +332
    int m_nShieldWeapon;                    // +336
    float m_fModelRadius;                   // +340
    int m_nScorePoints;                     // +344
    float m_fAirTimer;                      // +348
    float m_fGroundTimer;                   // +352
    float m_fDeathTime;                     // +356
    int m_nNumKills;                        // +360
    int m_nNumShots;                        // +364
    Vector m_vReserved368;                  // +368, not named yet
    Vector m_vLastPosition;                 // +380
    CAurObject* m_pReticle;                 // +392
    CResRef m_cReticleResRef;               // +396
    float m_fReticleScale;                  // +412
    float m_fModelScale;                    // +416
    int m_nGamepad;                         // +420
    CExoString m_sEngineSound;              // +424
    CExoString m_sReserved436;              // +436, not named yet
    CSoundCue m_cEngineSound;               // +448
    CSoundCue m_cReserved540;               // +540, not named yet
    int m_nNumDeaths;                       // +632
    int m_anSpecials[MG_NUM_SPECIALS];      // +636
    int m_nNumSpecials;                     // +648
    int m_nChi;                             // +652
    int m_nReserved656;                     // +656, not named yet
    int m_nLives;                           // +660
};

#endif
