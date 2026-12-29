///////////////////////////////////////////////////////////////////////////////
//  cstyletreestorage.cpp
//
//  The style list: one group per row of stylesuperlist.2da, each with the
//  storage of its moves.
///////////////////////////////////////////////////////////////////////////////

#include "cstyletreestorage.h"
#include "cstylestorage.h"
#include "cstyleanimstorage.h"
#include "crules.h"
#include "exo2da.h"
#include "../Math3D/math3d.h"

#define STYLE_TYPE_UNUSED                   3

#define STYLESUPERLIST_COLUMN_NAMEREF       1
#define STYLESUPERLIST_COLUMN_DESCREF       2
#define STYLESUPERLIST_COLUMN_ICONREF       3
#define STYLESUPERLIST_COLUMN_STYLEDATA     4
#define STYLESUPERLIST_COLUMN_WEAPONCOUNT   5
#define STYLESUPERLIST_COLUMN_WEAPON        6
#define STYLESUPERLIST_COLUMN_DURATION      7
#define STYLESUPERLIST_COLUMN_STUNTMODEL    8
#define STYLESUPERLIST_COLUMN_USEDEFAULT    9
#define STYLESUPERLIST_COLUMN_DEFAULTCOMBATAI 10
#define STYLESUPERLIST_COLUMN_CHARGEQUANTA  12
#define STYLESUPERLIST_COLUMN_RESISTANCEID  13
#define STYLESUPERLIST_COLUMN_CWALKSPEED    14
#define STYLESUPERLIST_COLUMN_TYPE          15
#define STYLESUPERLIST_COLUMN_READY_VFX     16
#define STYLESUPERLIST_COLUMN_MOVE_VFX      17
#define STYLESUPERLIST_COLUMN_SOUNDSET      19
#define STYLESUPERLIST_COLUMN_EVASIONALLOWED 20
#define STYLESUPERLIST_COLUMN_TARGETINGRANGE 21
#define STYLESUPERLIST_COLUMN_SHOWOPPONENTCHI 22
#define STYLESUPERLIST_COLUMN_HEALRATE      23
#define STYLESUPERLIST_COLUMN_CHIHEALCOST   24
#define STYLESUPERLIST_COLUMN_DEATHEFFECT   25
#define STYLESUPERLIST_COLUMN_DEATHEFFECTPARAMETER 26
#define STYLESUPERLIST_COLUMN_STYLEVFXCRUST 27
#define STYLESUPERLIST_COLUMN_SECWEAPONCOUNT 37
#define STYLESUPERLIST_COLUMN_SECWEAPONMODEL 38
#define STYLESUPERLIST_COLUMN_MODELRIMS     39
#define STYLESUPERLIST_COLUMN_VFXRIMS       40

#define STYLE_DEFAULT_COMBAT_WALK_SPEED     2.0f
#define STYLE_SHARED_ANIMATIONS             33

// PC 0x0046E650
CStyleGroup::CStyleGroup()
{
    m_nWeaponCount = 0;
    m_nSecondaryWeaponCount = 0;
    m_pStyleStorage = NULL;
    m_nNameStrRef = 0;
    m_nDescriptionStrRef = 0;
    m_nDuration = 0;
    m_fHealRate = 0.0f;
    m_fChiHealCost = 0.0f;
    m_bUseDefault = FALSE;
    m_nDefaultCombatAI = 0;
    m_nChargeQuanta = 0;
    m_nResistanceId = 0;
    m_fCombatWalkSpeed = 0.0f;
    m_nStyleVFXCrust = 0;
    m_nReadyVFX = 0;
    m_nMoveVFX = 0;
    m_bEvasionAllowed = FALSE;
    m_fTargetingRange = 0.0f;
    m_bShowOpponentChi = FALSE;
    m_nDeathEffect = 0;
    m_nDeathEffectParameter = 0;
    m_nStuntModelCount = 0;
    m_nType = STYLE_TYPE_UNUSED;
}

// PC 0x0046E6F0
void CStyleGroup::Load(int nStyleData, unsigned long nNameStrRef, unsigned long nDescriptionStrRef, const CResRef& cIcon,
                       int nRows, int nWeaponCount, const CResRef& cWeapon, int nDuration, float fHealRate,
                       float fChiHealCost, const CResRef& cStuntModel, BOOL bUseDefault, int nDefaultCombatAI,
                       int nChargeQuanta, int nResistanceId, float fCombatWalkSpeed, int nType, int nStyleVFXCrust,
                       int nReadyVFX, int nMoveVFX, const CExoString& sSoundSet, BOOL bEvasionAllowed,
                       float fTargetingRange, BOOL bShowOpponentChi, int nDeathEffect, int nDeathEffectParameter,
                       int nSecondaryWeaponCount, const CResRef& cSecondaryWeaponModel, const CResRef& cModelRims,
                       const CResRef& cVFXRims)
{
    CExoString sMoveTable;
    CExoString sAnimTable;
    CResRef cTable;

    m_nNameStrRef = nNameStrRef;
    m_nDescriptionStrRef = nDescriptionStrRef;
    m_cIcon = cIcon;
    m_nWeaponCount = nWeaponCount;
    m_cWeapon = cWeapon;
    m_nSecondaryWeaponCount = nSecondaryWeaponCount;
    m_cSecondaryWeaponModel = cSecondaryWeaponModel;
    m_nDuration = nDuration;
    m_fHealRate = fHealRate;
    m_fChiHealCost = fChiHealCost;
    m_cStuntModel = cStuntModel;
    m_bUseDefault = bUseDefault;
    m_nDefaultCombatAI = nDefaultCombatAI;
    m_nChargeQuanta = nChargeQuanta;
    m_nResistanceId = nResistanceId;
    m_fCombatWalkSpeed = fCombatWalkSpeed;
    m_nType = nType;
    m_nStyleVFXCrust = nStyleVFXCrust;
    m_nReadyVFX = nReadyVFX;
    m_nMoveVFX = nMoveVFX;
    m_bEvasionAllowed = bEvasionAllowed;
    m_fTargetingRange = fTargetingRange;
    m_bShowOpponentChi = bShowOpponentChi;
    m_nDeathEffect = nDeathEffect;
    m_nDeathEffectParameter = nDeathEffectParameter;
    m_cModelRims = cModelRims;
    m_cVFXRims = cVFXRims;

    C2DA* pStyleData = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEDATA);
    CExoString sWorkbook;
    BOOL bUseExcel = FALSE;
    pStyleData->GetINTEntry(nStyleData, "UseExcel", &bUseExcel);
    if (g_pRules->Get2DArrays()->GetUseExcel() && bUseExcel)
    {
        pStyleData->GetCExoStringEntry(nStyleData, "Workbook", &sWorkbook);
    }

    m_pStyleStorage = new CStyleStorage(nStyleData, bUseDefault, sSoundSet);
}

// PC 0x0046E9C0
void CStyleGroup::Clean()
{
    delete m_pStyleStorage;
}

// PC 0x0046E9E0
void CStyleTreeStorage::Load()
{
    CExoString sLabel;
    CExoString sName;
    CExoString sDescription;
    CExoString sSecondaryWeaponModel;
    CExoString sStuntModel;
    CExoString sSoundSet;
    CExoString sVFXRims;
    CExoString sModelRims;
    CExoString sTransformation;
    CExoString sIcon;
    CExoString sWeapon;
    int nStyleVFXCrust = 0;
    int nDeathEffect = 0;
    int nDeathEffectParameter = 0;
    int nStyleData = 0;
    int nDescriptionStrRef = 0;
    int nDuration = 0;
    float fHealRate = 0.0f;
    float fChiHealCost = 0.0f;
    int nNameStrRef;
    int nWeaponCount;
    int nSecondaryWeaponCount;
    BOOL bUseDefault;
    int nDefaultCombatAI;
    int nChargeQuanta;
    int nResistanceId;
    float fCombatWalkSpeed;
    int nType;
    int nReadyVFX;
    int nMoveVFX;
    BOOL bEvasionAllowed;
    float fTargetingRange;
    BOOL bShowOpponentChi;

    C2DA* pStyleList = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST);
    m_nNumStyleGroups = pStyleList->GetNumRows();
    m_pStyleGroups = new CStyleGroup[m_nNumStyleGroups];

    for (unsigned int nStyle = 0; nStyle < (unsigned int)m_nNumStyleGroups; nStyle++)
    {
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_TYPE, &nType);
        if (nType == STYLE_TYPE_UNUSED)
        {
            continue;
        }

        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_DESCREF, &nDescriptionStrRef);
        pStyleList->GetCExoStringEntry(nStyle, STYLESUPERLIST_COLUMN_ICONREF, &sIcon);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_STYLEDATA, &nStyleData);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_NAMEREF, &nNameStrRef);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_WEAPONCOUNT, &nWeaponCount);
        pStyleList->GetCExoStringEntry(nStyle, STYLESUPERLIST_COLUMN_WEAPON, &sWeapon);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_SECWEAPONCOUNT, &nSecondaryWeaponCount);
        pStyleList->GetCExoStringEntry(nStyle, STYLESUPERLIST_COLUMN_SECWEAPONMODEL, &sSecondaryWeaponModel);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_DURATION, &nDuration);
        pStyleList->GetFLOATEntry(nStyle, STYLESUPERLIST_COLUMN_HEALRATE, &fHealRate);
        pStyleList->GetFLOATEntry(nStyle, STYLESUPERLIST_COLUMN_CHIHEALCOST, &fChiHealCost);
        pStyleList->GetCExoStringEntry(nStyle, STYLESUPERLIST_COLUMN_STUNTMODEL, &sStuntModel);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_USEDEFAULT, &bUseDefault);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_DEFAULTCOMBATAI, &nDefaultCombatAI);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_CHARGEQUANTA, &nChargeQuanta);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_RESISTANCEID, &nResistanceId);
        pStyleList->GetFLOATEntry(nStyle, STYLESUPERLIST_COLUMN_CWALKSPEED, &fCombatWalkSpeed);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_READY_VFX, &nReadyVFX);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_MOVE_VFX, &nMoveVFX);
        pStyleList->GetCExoStringEntry(nStyle, STYLESUPERLIST_COLUMN_SOUNDSET, &sSoundSet);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_EVASIONALLOWED, &bEvasionAllowed);
        pStyleList->GetFLOATEntry(nStyle, STYLESUPERLIST_COLUMN_TARGETINGRANGE, &fTargetingRange);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_SHOWOPPONENTCHI, &bShowOpponentChi);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_DEATHEFFECT, &nDeathEffect);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_DEATHEFFECTPARAMETER, &nDeathEffectParameter);
        pStyleList->GetINTEntry(nStyle, STYLESUPERLIST_COLUMN_STYLEVFXCRUST, &nStyleVFXCrust);
        pStyleList->GetCExoStringEntry(nStyle, STYLESUPERLIST_COLUMN_VFXRIMS, &sVFXRims);
        pStyleList->GetCExoStringEntry(nStyle, STYLESUPERLIST_COLUMN_MODELRIMS, &sModelRims);

        if (fCombatWalkSpeed <= 0.0f)
        {
            fCombatWalkSpeed = STYLE_DEFAULT_COMBAT_WALK_SPEED;
        }

        m_pStyleGroups[nStyle].Load(nStyleData, nNameStrRef, nDescriptionStrRef, sIcon, m_nNumStyleGroups,
                                    nWeaponCount, sWeapon, nDuration, fHealRate, fChiHealCost, sStuntModel,
                                    bUseDefault, nDefaultCombatAI, nChargeQuanta, nResistanceId, fCombatWalkSpeed,
                                    nType, nStyleVFXCrust, nReadyVFX, nMoveVFX, sSoundSet, bEvasionAllowed,
                                    fTargetingRange, bShowOpponentChi, nDeathEffect, nDeathEffectParameter,
                                    nSecondaryWeaponCount, sSecondaryWeaponModel, sVFXRims, sModelRims);
    }

    m_pSharedAnimStorage = new CStyleAnimStorage(STYLE_SHARED_ANIMATIONS, FALSE);
}

// PC 0x0046F040
CStyleTreeStorage::CStyleTreeStorage()
{
    Load();
}

// PC 0x0046EFE0
void CStyleTreeStorage::Clean()
{
    delete[] m_pStyleGroups;
    m_pStyleGroups = NULL;
    delete m_pSharedAnimStorage;
    m_pSharedAnimStorage = NULL;
}
