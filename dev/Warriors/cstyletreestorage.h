#ifndef _CSTYLETREESTORAGE_H_
#define _CSTYLETREESTORAGE_H_

#include "exobase.h"
#include "exoresman.h"

class CStyleStorage;
class CStyleAnimStorage;

///////////////////////////////////////////////////////////////////////////////
//  CStyleGroup
//
//  One row of the style list (188 bytes): the style's moves and the values
//  of its columns.
///////////////////////////////////////////////////////////////////////////////

class CStyleGroup
{
public:
    CStyleGroup();
    ~CStyleGroup() { Clean(); }  // PC 0x0046E9C0

    void Load(int nStyleData, unsigned long nNameStrRef, unsigned long nDescriptionStrRef, const CResRef& cIcon,
              int nRows, int nWeaponCount, const CResRef& cWeapon, int nDuration, float fHealRate,
              float fChiHealCost, const CResRef& cStuntModel, BOOL bUseDefault, int nDefaultCombatAI,
              int nChargeQuanta, int nResistanceId, float fCombatWalkSpeed, int nType, int nStyleVFXCrust,
              int nReadyVFX, int nMoveVFX, const CExoString& sSoundSet, BOOL bEvasionAllowed,
              float fTargetingRange, BOOL bShowOpponentChi, int nDeathEffect, int nDeathEffectParameter,
              int nSecondaryWeaponCount, const CResRef& cSecondaryWeaponModel, const CResRef& cModelRims,
              const CResRef& cVFXRims);
    void Clean();

    CStyleStorage* m_pStyleStorage;         // +0
    unsigned int m_nNameStrRef;             // +4
    unsigned int m_nDescriptionStrRef;      // +8
    CResRef m_cIcon;                        // +12
    int m_nWeaponCount;                     // +28
    CResRef m_cWeapon;                      // +32
    int m_nSecondaryWeaponCount;            // +48
    CResRef m_cSecondaryWeaponModel;        // +52
    int m_nDuration;                        // +68
    float m_fHealRate;                      // +72
    float m_fChiHealCost;                   // +76
    CResRef m_cStuntModel;                  // +80
    BOOL m_bUseDefault;                      // +96
    int m_nDefaultCombatAI;                 // +100
    int m_nChargeQuanta;                    // +104
    int m_nResistanceId;                    // +108
    float m_fCombatWalkSpeed;               // +112
    int m_nType;                            // +116
    int GetType() { return m_nType; }
    int m_nStyleVFXCrust;                   // +120
    int m_nReadyVFX;                        // +124
    int m_nMoveVFX;                         // +128
    BOOL m_bEvasionAllowed;                  // +132
    float m_fTargetingRange;                // +136
    BOOL m_bShowOpponentChi;                 // +140
    int m_nDeathEffect;                     // +144
    int m_nDeathEffectParameter;            // +148
    int m_nStuntModelCount;                 // +152, how many creatures hold the stunt model
    CResRef m_cModelRims;                   // +156
    CResRef m_cVFXRims;                     // +172
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleTreeStorage
//
//  The style list: one group per style.
///////////////////////////////////////////////////////////////////////////////

class CStyleTreeStorage
{
public:
    CStyleTreeStorage();
    ~CStyleTreeStorage() { Clean(); }

    void Load();
    void Clean();

    // PC 0x00405B00
    CStyleGroup* GetStyleGroup(unsigned int nStyle)
    {
        if (nStyle < (unsigned int)m_nNumStyleGroups)
        {
            return &m_pStyleGroups[nStyle];
        }
        return NULL;
    }

    // PC 0x00423BA0
    CStyleStorage* GetStyleStorage(unsigned int nStyle)
    {
        if (nStyle < (unsigned int)m_nNumStyleGroups)
        {
            return m_pStyleGroups[nStyle].m_pStyleStorage;
        }
        return NULL;
    }

    BOOL GetShowOpponentChi(int nStyle)
    {
        return m_pStyleGroups[nStyle].m_bShowOpponentChi;
    }

    BOOL GetEvasionAllowed(int nStyle)
    {
        return m_pStyleGroups[nStyle].m_bEvasionAllowed;
    }

    CStyleGroup* m_pStyleGroups;            // +0
    int m_nNumStyleGroups;                  // +4
    CStyleAnimStorage* m_pSharedAnimStorage; // +8
    CStyleAnimStorage* GetSharedAnimStorage() const { return m_pSharedAnimStorage; }
};

#endif
