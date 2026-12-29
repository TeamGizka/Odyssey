///////////////////////////////////////////////////////////////////////////////
//  cstyledescriptor.cpp
//
//  The styles a creature knows: their level, their modifiers and the weapons
//  they put in the hands of the creature.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cstyledescriptor.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "CCreature.h"
#include "crules.h"
#include "resgff.h"

#define TWODA_STYLERESISTANCES      92
#define MODEL_ALL_PARTS             255

//
//
//
//
//
//
//

// PC 0x0046B4B0
BOOL CStyleLevelInfo::IsChoiceMade(unsigned int nLevel, int nChoice)
{
    return (GetChoices(nLevel) & (1i64 << (nChoice - 1))) != 0;
}

// PC 0x0046B510
void CStyleDescriptorSimple::Init(unsigned long nStyle, unsigned char nLevel, unsigned char nType)
{
    m_nStyle = nStyle;
    m_nType = nType;
    m_nLevel = 1;
    memset(&m_cAdvanceInfo, 0, sizeof(CStyleAdvanceInfo));
    CStyleLevelInfo& cLevelInfo = m_cLevelInfo;
    cLevelInfo.Clear();
    CStyleAdvanceInfo& cAdvanceInfo = m_cAdvanceInfo;
    cAdvanceInfo.Clear();
    m_fHealthMod = 1.0f;
    m_fChiMod = 1.0f;
    m_fFocusMod = 1.0f;
    m_fDrunkMod = 1.0f;
    m_fHealthDamageModifier = 1.0f;
    m_fChiDamageModifier = 1.0f;
    m_fFocusDamageModifier = 1.0f;
    m_fDrunkDamageModifier = 1.0f;
    m_fEffectDamageModifier = 1.0f;
    m_fHealthBlockModifier = 1.0f;
    m_fChiBlockModifier = 1.0f;
    m_fFocusBlockModifier = 1.0f;
    m_fDrunkBlockModifier = 1.0f;
    m_fEffectBlockModifier = 1.0f;
    m_nVisualEffect = -1;
    m_sVisualEffectNode = "";
    m_nImpactEffect = -1;
    m_nNameStrRef = STRREF_INVALID;
    m_nDescriptionStrRef = STRREF_INVALID;
    m_fSpeedMod = 1.0f;
    m_fHealSpeed = 1.0f;
    m_fChiHealCost = 1.0f;
    m_fChiChargeMod = 1.0f;
    m_fUsage = 0.0f;
    m_sIcon = "";
    m_nDuration = 0;
    m_nWeaponCount = 0;
    m_sWeapon = "";
    m_fDurationMod = 1.0f;
    m_fRangeMod = 1.0f;
    m_fAreaMod = 1.0f;
    m_bFirstLoad = TRUE;
    m_nNameStrRef = g_pAppBase->GetCombat()->GetStyleNameStrRef(nStyle);
    m_nDescriptionStrRef = g_pAppBase->GetCombat()->GetStyleDescriptionStrRef(nStyle);
    m_sIcon = g_pAppBase->GetCombat()->GetStyleIcon(nStyle).GetResRefStr();
    m_nDuration = g_pAppBase->GetCombat()->GetStyleDuration(nStyle);
    m_fHealSpeed = g_pAppBase->GetCombat()->GetStyleHealRate(nStyle);
    m_fChiHealCost = g_pAppBase->GetCombat()->GetStyleChiHealCost(nStyle);
    m_nWeaponCount = g_pAppBase->GetCombat()->GetStyleWeaponCount(nStyle);
    m_sWeapon = g_pAppBase->GetCombat()->GetStyleWeapon(nStyle).GetResRefStr();
}

// PC 0x0046B820
CStyleDescriptorSimple::CStyleDescriptorSimple()
{
    m_nStyle = STYLE_FLAG_INVALID;
    CStyleAdvanceInfo& cAdvanceInfo = m_cAdvanceInfo;
    cAdvanceInfo.Clear();
    CStyleLevelInfo& cLevelInfo = m_cLevelInfo;
    cLevelInfo.Clear();
    m_fHealSpeed = 1.0f;
    m_fChiHealCost = 1.0f;
    m_fChiChargeMod = 1.0f;
    m_fHealthMod = 1.0f;
    m_fChiMod = 1.0f;
    m_fFocusMod = 1.0f;
    m_fDrunkMod = 1.0f;
    m_fHealthDamageModifier = 1.0f;
    m_fChiDamageModifier = 1.0f;
    m_fFocusDamageModifier = 1.0f;
    m_fDrunkDamageModifier = 1.0f;
    m_fEffectDamageModifier = 1.0f;
    m_fHealthBlockModifier = 1.0f;
    m_fChiBlockModifier = 1.0f;
    m_fFocusBlockModifier = 1.0f;
    m_fDrunkBlockModifier = 1.0f;
    m_fEffectBlockModifier = 1.0f;
    m_nVisualEffect = -1;
    m_sVisualEffectNode = "";
    m_nImpactEffect = -1;
    m_fSpeedMod = 1.0f;
    m_fUsage = 0.0f;
    m_nNameStrRef = STRREF_INVALID;
    m_nDescriptionStrRef = STRREF_INVALID;
    m_sIcon = "";
    m_nDuration = 0;
    m_nWeaponCount = 0;
    m_sWeapon = "";
    m_nSecondaryWeaponCount = 0;
    m_sSecondaryWeapon = "";
    m_fDurationMod = 1.0f;
    m_fRangeMod = 1.0f;
    m_fAreaMod = 1.0f;
    m_bFillByChoices = FALSE;
}

// PC 0x0046B970
BOOL CStyleDescriptorSimple::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    m_nStyle = pRes->ReadFieldDWORD(pStruct, "StyleId", bSuccess, 0);
    m_nType = pRes->ReadFieldBYTE(pStruct, "StyleSchool", bSuccess, 0);
    m_nLevel = pRes->ReadFieldBYTE(pStruct, "StyleLevel", bSuccess, 1);
    if (m_nLevel < 1)
    {
        m_nLevel = 1;
    }
    m_cAdvanceInfo.SetMovesLearned(pRes->ReadFieldDWORD(pStruct, "StyleAdvanceInfo", bSuccess, 0));
    m_cLevelInfo.m_nChoices = pRes->ReadFieldDWORD64(pStruct, "StyleLevelInfo", bSuccess, 0);
    m_fHealthMod = pRes->ReadFieldFLOAT(pStruct, "StyleHealthMod", bSuccess, 1.0f);
    m_fChiMod = pRes->ReadFieldFLOAT(pStruct, "StyleChiMod", bSuccess, 1.0f);
    m_fFocusMod = pRes->ReadFieldFLOAT(pStruct, "StyleFocusMod", bSuccess, 1.0f);
    m_fDrunkMod = pRes->ReadFieldFLOAT(pStruct, "StyleDrunkMod", bSuccess, 1.0f);
    m_fHealthDamageModifier = pRes->ReadFieldFLOAT(pStruct, "StyleHealthOpp", bSuccess, 1.0f);
    m_fChiDamageModifier = pRes->ReadFieldFLOAT(pStruct, "StyleChiOpp", bSuccess, 1.0f);
    m_fFocusDamageModifier = pRes->ReadFieldFLOAT(pStruct, "StyleFocusOpp", bSuccess, 1.0f);
    m_fDrunkDamageModifier = pRes->ReadFieldFLOAT(pStruct, "StyleDrunkOpp", bSuccess, 1.0f);
    m_fEffectDamageModifier = pRes->ReadFieldFLOAT(pStruct, "StyleEffectOpp", bSuccess, 1.0f);
    m_fHealthBlockModifier = pRes->ReadFieldFLOAT(pStruct, "StyleHealthBlk", bSuccess, 1.0f);
    m_fChiBlockModifier = pRes->ReadFieldFLOAT(pStruct, "StyleChiBlk", bSuccess, 1.0f);
    m_fFocusBlockModifier = pRes->ReadFieldFLOAT(pStruct, "StyleFocusBlk", bSuccess, 1.0f);
    m_fDrunkBlockModifier = pRes->ReadFieldFLOAT(pStruct, "StyleDrunkBlk", bSuccess, 1.0f);
    m_fEffectBlockModifier = pRes->ReadFieldFLOAT(pStruct, "StyleEffectBlk", bSuccess, 1.0f);
    m_fSpeedMod = pRes->ReadFieldFLOAT(pStruct, "SpeedMult", bSuccess, 1.0f);
    m_nVisualEffect = pRes->ReadFieldINT(pStruct, "VisualEffect", bSuccess, -1);
    m_sVisualEffectNode = pRes->ReadFieldCExoString(pStruct, "VisualEffectNode", bSuccess, "Root");
    m_nImpactEffect = pRes->ReadFieldINT(pStruct, "ImpactEffect", bSuccess, -1);
    if (pRes->GetFieldType(pStruct, "HealSpeed", 0) == CResGFF::FIELD_INT)
    {
        m_fHealSpeed = (float)pRes->ReadFieldINT(pStruct, "HealSpeed", bSuccess, 1);
    }
    else
    {
        m_fHealSpeed = pRes->ReadFieldFLOAT(pStruct, "HealSpeed", bSuccess, 1.0f);
    }
    m_fHealSpeed = __max(1.0f, m_fHealSpeed);
    m_fChiHealCost = pRes->ReadFieldFLOAT(pStruct, "ChiHealCost", bSuccess, 1.0f);
    m_fChiChargeMod = pRes->ReadFieldFLOAT(pStruct, "ChiChMult", bSuccess, 1.0f);
    m_bFillByChoices = pRes->GetFieldType(pStruct, "FillByChoices", 0) == CResGFF::FIELD_INT ? pRes->ReadFieldINT(pStruct, "FillByChoices", bSuccess, FALSE) : pRes->ReadFieldBYTE(pStruct, "FillByChoices", bSuccess, FALSE);
    m_fUsage = pRes->ReadFieldFLOAT(pStruct, "TimeSpentInStyle", bSuccess, 0.0f);
    m_nNameStrRef = pRes->ReadFieldINT(pStruct, "NameRef", bSuccess, 0);
    m_nDescriptionStrRef = pRes->ReadFieldINT(pStruct, "DescRef", bSuccess, 0);
    m_sIcon = pRes->ReadFieldCExoString(pStruct, "IconRef", bSuccess, "");
    m_nDuration = pRes->ReadFieldINT(pStruct, "Duration", bSuccess, 0);
    m_nWeaponCount = pRes->ReadFieldINT(pStruct, "WeaponCount", bSuccess, 0);
    m_sWeapon = pRes->ReadFieldCExoString(pStruct, "WeaponRef", bSuccess, "");
    m_nSecondaryWeaponCount = pRes->ReadFieldINT(pStruct, "SecWeaponCount", bSuccess, 0);
    m_sSecondaryWeapon = pRes->ReadFieldCExoString(pStruct, "SecWeaponRef", bSuccess, "");
    m_fDurationMod = pRes->ReadFieldFLOAT(pStruct, "DurationMult", bSuccess, m_fDurationMod);
    m_fRangeMod = pRes->ReadFieldFLOAT(pStruct, "RangeMult", bSuccess, m_fRangeMod);
    m_fAreaMod = pRes->ReadFieldFLOAT(pStruct, "AOEMult", bSuccess, m_fAreaMod);
    m_bFirstLoad = pRes->ReadFieldINT(pStruct, "FirstLoad", bSuccess, TRUE);
    return TRUE;
}

// PC 0x0046BF60
BOOL CStyleDescriptorSimple::Save(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;

    bSuccess &= pRes->WriteFieldDWORD(pStruct, m_nStyle, "StyleId", 0);
    bSuccess &= pRes->WriteFieldBYTE(pStruct, m_nType, "StyleSchool", 0);
    bSuccess &= pRes->WriteFieldBYTE(pStruct, m_nLevel, "StyleLevel", 1);
    bSuccess &= pRes->WriteFieldDWORD(pStruct, m_cAdvanceInfo.m_nMovesLearned, "StyleAdvanceInfo", 0);
    bSuccess &= pRes->WriteFieldDWORD64(pStruct, m_cLevelInfo.m_nChoices, "StyleLevelInfo", 0);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fHealthMod, "StyleHealthMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fChiMod, "StyleChiMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fFocusMod, "StyleFocusMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fDrunkMod, "StyleDrunkMod", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fHealthDamageModifier, "StyleHealthOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fChiDamageModifier, "StyleChiOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fFocusDamageModifier, "StyleFocusOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fDrunkDamageModifier, "StyleDrunkOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fEffectDamageModifier, "StyleEffectOpp", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fHealthBlockModifier, "StyleHealthBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fChiBlockModifier, "StyleChiBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fFocusBlockModifier, "StyleFocusBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fDrunkBlockModifier, "StyleDrunkBlk", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fEffectBlockModifier, "StyleEffectBlk", 1.0f);
    bSuccess &= pRes->WriteFieldINT(pStruct, m_nVisualEffect, "VisualEffect", -1);
    bSuccess &= pRes->WriteFieldCExoString(pStruct, m_sVisualEffectNode, "VisualEffectNode", "Root");
    bSuccess &= pRes->WriteFieldINT(pStruct, m_nImpactEffect, "ImpactEffect", -1);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fSpeedMod, "SpeedMult", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fHealSpeed, "HealSpeed", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fChiHealCost, "ChiHealCost", 1.0f);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fChiChargeMod, "ChiChMult", 1.0f);
    bSuccess &= pRes->WriteFieldBYTE(pStruct, m_bFillByChoices, "FillByChoices", 0);
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fUsage, "TimeSpentInStyle", 0.0f);
    bSuccess &= pRes->WriteFieldINT(pStruct, m_nNameStrRef, "NameRef", 0);
    bSuccess &= pRes->WriteFieldINT(pStruct, m_nDescriptionStrRef, "DescRef", 0);
    bSuccess &= pRes->WriteFieldCExoString(pStruct, m_sIcon, "IconRef", "");
    bSuccess &= pRes->WriteFieldINT(pStruct, m_nDuration, "Duration", 0);
    bSuccess &= pRes->WriteFieldINT(pStruct, m_nWeaponCount, "WeaponCount", 0);
    bSuccess &= pRes->WriteFieldCExoString(pStruct, m_sWeapon, "WeaponRef", "");
    bSuccess &= pRes->WriteFieldINT(pStruct, m_nSecondaryWeaponCount, "SecWeaponCount", 0);
    bSuccess &= pRes->WriteFieldCExoString(pStruct, m_sSecondaryWeapon, "SecWeaponRef", "");
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fDurationMod, "DurationMult");
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fRangeMod, "RangeMult");
    bSuccess &= pRes->WriteFieldFLOAT(pStruct, m_fAreaMod, "AOEMult");
    bSuccess &= pRes->WriteFieldINT(pStruct, FALSE, "FirstLoad");
    return bSuccess;
}

// PC 0x0046D520
CStyleDescriptor::CStyleDescriptor()
{
    m_pnRefCount = NULL;
    m_pWeapons = NULL;
    m_pWeaponTrees = NULL;
    m_cWeapon.Clear();
    m_pSecondaryWeapons = NULL;
    m_pSecondaryWeaponTrees = NULL;
    m_cSecondaryWeapon.Clear();
}

// PC 0x0046CF20
CStyleDescriptor::~CStyleDescriptor()
{
    Release();
    delete[] m_pSecondaryWeapons;
    delete[] m_pSecondaryWeaponTrees;
    for (int nResist = 0; nResist < m_lResistances.num; nResist++)
    {
        delete m_lResistances[nResist];
    }
    m_lResistances.num = 0;
}

// PC 0x0046C760
int CStyleDescriptor::AddRef()
{
    if (m_pnRefCount != NULL)
    {
        return ++*m_pnRefCount;
    }
    return -1;
}

// PC 0x0046C780
void CStyleDescriptor::Release()
{
    if (m_pnRefCount != NULL)
    {
        --*m_pnRefCount;
        if (*m_pnRefCount == 0)
        {
            delete[] m_pWeapons;
            delete[] m_pWeaponTrees;
            delete m_pnRefCount;
        }
        m_pnRefCount = NULL;
        m_pWeapons = NULL;
        m_pWeaponTrees = NULL;
    }
}

// PC 0x0046DAA0
BOOL CStyleDescriptor::Init(unsigned long nStyle, unsigned char nLevel, unsigned char nType, int nAppearance)
{
    CStyleDescriptorSimple::Init(nStyle, nLevel, nType);
    C2DA* pResistances = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLERESISTANCES);
    int nRow = 0;
    BOOL bFound = g_pRules->Get2DArrays()->Get2DA(TWODA_APPEARANCE)->GetINTEntry(nAppearance, "ResistanceID", &nRow);
    if (!bFound || nRow < 0)
    {
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "ResistanceID", &nRow);
    }
    for (int nColumn = 1; nColumn < pResistances->GetNumColumns(); nColumn++)
    {
        float fAmount;
        if (pResistances->GetFLOATEntry(nRow, nColumn, &fAmount) && fAmount != 0.0f)
        {
            ModStat(STYLESTAT_RESISTANCE + nColumn - 1, fAmount, TRUE);
        }
    }
    m_nWeaponCount = g_pAppBase->GetCombat()->GetStyleWeaponCount(nStyle);
    m_sWeapon = g_pAppBase->GetCombat()->GetStyleWeapon(nStyle).GetResRefStr();
    m_nSecondaryWeaponCount = g_pAppBase->GetCombat()->GetStyleSecondaryWeaponCount(nStyle);
    m_sSecondaryWeapon = g_pAppBase->GetCombat()->GetStyleSecondaryWeapon(nStyle).GetResRefStr();
    BOOL bResult = LoadWeaponDefinition();
    if (bResult)
    {
        bResult = LoadWeapon();
    }
    return bResult;
}

// PC 0x0046C820
BOOL CStyleDescriptor::LoadWeaponDefinition()
{
    CStyleWeaponDefinition cWeapon;

    cWeapon.m_nCount = m_nWeaponCount;
    cWeapon.m_cModel = m_sWeapon;
    if (!(cWeapon == m_cWeapon) || m_pWeapons == NULL)
    {
        if (cWeapon.m_nCount <= 0)
        {
            Release();
            m_cWeapon = cWeapon;
        }
        else
        {
            m_cWeapon = cWeapon;
        }
    }

    cWeapon.m_nCount = m_nSecondaryWeaponCount;
    cWeapon.m_cModel = m_sSecondaryWeapon;
    if (!(cWeapon == m_cSecondaryWeapon) || m_pSecondaryWeapons == NULL)
    {
        if (cWeapon.m_nCount <= 0)
        {
            delete[] m_pSecondaryWeapons;
            m_pSecondaryWeapons = NULL;
            delete[] m_pSecondaryWeaponTrees;
            m_pSecondaryWeaponTrees = NULL;
            m_cSecondaryWeapon = cWeapon;
        }
        else
        {
            m_cSecondaryWeapon = cWeapon;
        }
    }
    return TRUE;
}

// PC 0x0046C980
BOOL CStyleDescriptor::LoadWeapon()
{
    BOOL bSuccess = TRUE;
    int nWeapon;

    Release();
    m_pWeapons = NULL;
    m_pWeaponTrees = NULL;
    delete[] m_pSecondaryWeapons;
    delete[] m_pSecondaryWeaponTrees;
    m_pSecondaryWeapons = NULL;
    m_pSecondaryWeaponTrees = NULL;
    if (m_cWeapon.m_nCount > 0)
    {
        m_pnRefCount = new int(1);
        m_pWeapons = new CAnimBase[m_cWeapon.m_nCount];
        m_pWeaponTrees = new CCdTree[m_cWeapon.m_nCount];
    }
    if (m_cSecondaryWeapon.m_nCount > 0)
    {
        m_pSecondaryWeapons = new CAnimBase[m_cSecondaryWeapon.m_nCount];
        m_pSecondaryWeaponTrees = new CCdTree[m_cSecondaryWeapon.m_nCount];
    }
    for (nWeapon = 0; nWeapon < m_cWeapon.m_nCount; nWeapon++)
    {
        bSuccess &= m_pWeapons[nWeapon].LoadModel(m_cWeapon.m_cModel, MODEL_ALL_PARTS);
        bSuccess &= m_pWeaponTrees[nWeapon].BuildUnknown(&m_pWeapons[nWeapon], TRUE);
    }
    for (nWeapon = 0; nWeapon < m_cSecondaryWeapon.m_nCount; nWeapon++)
    {
        bSuccess &= m_pSecondaryWeapons[nWeapon].LoadModel(m_cSecondaryWeapon.m_cModel, MODEL_ALL_PARTS);
        bSuccess &= m_pSecondaryWeaponTrees[nWeapon].BuildUnknown(&m_pSecondaryWeapons[nWeapon], TRUE);
    }
    if (bSuccess != TRUE)
    {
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CStyleDescriptor::LoadWeapon(): Couldn't load model");
        Release();
        m_pWeapons = NULL;
        m_pWeaponTrees = NULL;
        delete[] m_pSecondaryWeapons;
        delete[] m_pSecondaryWeaponTrees;
        m_pSecondaryWeapons = NULL;
        m_pSecondaryWeaponTrees = NULL;
        m_cWeapon.Clear();
    }
    return bSuccess;
}

// PC 0x0046CE60
BOOL CStyleDescriptor::FreeWeapon()
{
    Release();
    m_pWeapons = NULL;
    m_pWeaponTrees = NULL;
    delete[] m_pSecondaryWeapons;
    delete[] m_pSecondaryWeaponTrees;
    m_pSecondaryWeapons = NULL;
    m_pSecondaryWeaponTrees = NULL;
    return TRUE;
}

// PC 0x0046D5E0
BOOL CStyleDescriptor::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;

    bSuccess &= CStyleDescriptorSimple::Load(pRes, pStruct);
    if (m_bFirstLoad)
    {
        m_nNameStrRef = g_pAppBase->GetCombat()->GetStyleNameStrRef(m_nStyle);
        m_nDescriptionStrRef = g_pAppBase->GetCombat()->GetStyleDescriptionStrRef(m_nStyle);
        m_sIcon = g_pAppBase->GetCombat()->GetStyleIcon(m_nStyle).GetResRefStr();
        m_nDuration = g_pAppBase->GetCombat()->GetStyleDuration(m_nStyle);
        m_fHealSpeed = g_pAppBase->GetCombat()->GetStyleHealRate(m_nStyle);
        m_fChiHealCost = g_pAppBase->GetCombat()->GetStyleChiHealCost(m_nStyle);
        m_nWeaponCount = g_pAppBase->GetCombat()->GetStyleWeaponCount(m_nStyle);
        m_sWeapon = g_pAppBase->GetCombat()->GetStyleWeapon(m_nStyle).GetResRefStr();
        m_nSecondaryWeaponCount = g_pAppBase->GetCombat()->GetStyleSecondaryWeaponCount(m_nStyle);
        m_sSecondaryWeapon = g_pAppBase->GetCombat()->GetStyleSecondaryWeapon(m_nStyle).GetResRefStr();
    }
    bSuccess &= LoadWeaponDefinition();

    CResList cList;
    CResStruct cElement;
    if (!pRes->GetList(&cList, pStruct, "ResistList"))
    {
        return FALSE;
    }
    int nCount = pRes->GetListCount(&cList);
    BOOL bRead = TRUE;
    for (int nResist = 0; nResist < nCount; nResist++)
    {
        pRes->GetListElement(&cElement, &cList, nResist);
        CStyleResist* pResist = new CStyleResist;
        pResist->m_nStyle = pRes->ReadFieldINT(&cElement, "ResistStyle", bRead, 0);
        if (bRead)
        {
            pResist->m_fAmount = pRes->ReadFieldFLOAT(&cElement, "ResistAmount", bRead, 0.0f);
        }
        if (bRead)
        {
            m_lResistances.Add(pResist);
        }
        else
        {
            delete pResist;
        }
    }
    return bSuccess;
}

// PC 0x0046D030
BOOL CStyleDescriptor::Save(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;

    bSuccess &= CStyleDescriptorSimple::Save(pRes, pStruct);
    CResList cList;
    CResStruct cElement;
    if (!pRes->AddList(&cList, pStruct, "ResistList"))
    {
        return FALSE;
    }
    for (int nResist = 0; nResist < m_lResistances.num; nResist++)
    {
        pRes->AddListElement(&cElement, &cList, 0);
        pRes->WriteFieldINT(&cElement, m_lResistances[nResist]->m_nStyle, "ResistStyle");
        pRes->WriteFieldFLOAT(&cElement, m_lResistances[nResist]->m_fAmount, "ResistAmount");
    }
    return bSuccess;
}

// PC 0x0046DD90
void CStyleDescriptor::ModifyResistanceBasedOnAppearance(int nAppearance)
{
    C2DA* pResistances = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLERESISTANCES);
    int nRow = 0;
    float fAmount;
    BOOL bFound = g_pRules->Get2DArrays()->Get2DA(TWODA_APPEARANCE)->GetINTEntry(nAppearance, "ResistanceID", &nRow);
    if (bFound && nRow >= 0)
    {
        for (int nColumn = 1; nColumn < pResistances->GetNumColumns(); nColumn++)
        {
            if (pResistances->GetFLOATEntry(nRow, nColumn, &fAmount) && fAmount != 0.0f)
            {
                ModStat(STYLESTAT_RESISTANCE + nColumn - 1, fAmount, TRUE);
            }
        }
    }
}

CStyleDescriptor& CStyleDescriptor::operator=(CStyleDescriptor& cOther)
{
    EXOASSERTMSG(FALSE, "DON'T CALL THIS!!!!!");
    m_nStyle = cOther.m_nStyle;
    m_nType = cOther.m_nType;
    m_nLevel = cOther.m_nLevel;
    m_cAdvanceInfo = cOther.m_cAdvanceInfo;
    m_cLevelInfo = cOther.m_cLevelInfo;
    m_fHealSpeed = cOther.m_fHealSpeed;
    m_fChiHealCost = cOther.m_fChiHealCost;
    m_fChiChargeMod = cOther.m_fChiChargeMod;
    m_fHealthMod = cOther.m_fHealthMod;
    m_fChiMod = cOther.m_fChiMod;
    m_fFocusMod = cOther.m_fFocusMod;
    m_fDrunkMod = cOther.m_fDrunkMod;
    m_fHealthDamageModifier = cOther.m_fHealthDamageModifier;
    m_fChiDamageModifier = cOther.m_fChiDamageModifier;
    m_fFocusDamageModifier = cOther.m_fFocusDamageModifier;
    m_fDrunkDamageModifier = cOther.m_fDrunkDamageModifier;
    m_fEffectDamageModifier = cOther.m_fEffectDamageModifier;
    m_fHealthBlockModifier = cOther.m_fHealthBlockModifier;
    m_fChiBlockModifier = cOther.m_fChiBlockModifier;
    m_fFocusBlockModifier = cOther.m_fFocusBlockModifier;
    m_fDrunkBlockModifier = cOther.m_fDrunkBlockModifier;
    m_fEffectBlockModifier = cOther.m_fEffectBlockModifier;
    m_nVisualEffect = cOther.m_nVisualEffect;
    m_nImpactEffect = cOther.m_nImpactEffect;
    m_fSpeedMod = cOther.m_fSpeedMod;
    m_cWeapon = cOther.m_cWeapon;
    m_pWeapons = cOther.m_pWeapons;
    m_pWeaponTrees = cOther.m_pWeaponTrees;
    return *this;
}

// PC 0x0046D150
float* CStyleDescriptor::GetStatRef(int nStat)
{
    if (nStat < STYLESTAT_RESISTANCE)
    {
        switch (nStat)
        {
        case STYLESTAT_HEALTH:
            return &m_fHealthMod;
        case STYLESTAT_CHI:
            return &m_fChiMod;
        case STYLESTAT_FOCUS:
            return &m_fFocusMod;
        case STYLESTAT_DRUNK:
            return &m_fDrunkMod;
        case STYLESTAT_HEALTH_DAMAGE:
            return &m_fHealthDamageModifier;
        case STYLESTAT_CHI_DAMAGE:
            return &m_fChiDamageModifier;
        case STYLESTAT_FOCUS_DAMAGE:
            return &m_fFocusDamageModifier;
        case STYLESTAT_DRUNK_DAMAGE:
            return &m_fDrunkDamageModifier;
        case STYLESTAT_EFFECT_DAMAGE:
            return &m_fEffectDamageModifier;
        case STYLESTAT_HEALTH_BLOCK:
            return &m_fHealthBlockModifier;
        case STYLESTAT_CHI_BLOCK:
            return &m_fChiBlockModifier;
        case STYLESTAT_FOCUS_BLOCK:
            return &m_fFocusBlockModifier;
        case STYLESTAT_EFFECT_BLOCK:
            return &m_fEffectBlockModifier;
        case STYLESTAT_DRUNK_BLOCK:
            return &m_fDrunkBlockModifier;
        case STYLESTAT_SPEED:
            return &m_fSpeedMod;
        case STYLESTAT_HEAL_SPEED:
            return &m_fHealSpeed;
        case STYLESTAT_CHI_CHARGE:
            return &m_fChiChargeMod;
        case STYLESTAT_RANGE:
            return &m_fRangeMod;
        case STYLESTAT_DURATION:
            return &m_fDurationMod;
        case STYLESTAT_AREA:
            return &m_fAreaMod;
        case STYLESTAT_CHI_HEAL_COST:
            return &m_fChiHealCost;
        }
    }
    else
    {
        nStat -= STYLESTAT_RESISTANCE;
        for (int nResist = 0; nResist < m_lResistances.num; nResist++)
        {
            if (m_lResistances[nResist]->m_nStyle == nStat)
            {
                return &m_lResistances[nResist]->m_fAmount;
            }
        }
    }
    return NULL;
}

// PC 0x0046DA30
void CStyleDescriptor::ModStat(int nStat, float fAmount, BOOL bBase)
{
    float* pfStat = GetStatRef(nStat);
    if (pfStat)
    {
        if (bBase)
        {
            *pfStat = fAmount;
        }
        else
        {
            *pfStat += fAmount;
        }
    }
    else if (nStat >= STYLESTAT_RESISTANCE)
    {
        CStyleResist* pResist = new CStyleResist;
        pResist->m_nStyle = nStat - STYLESTAT_RESISTANCE;
        pResist->m_fAmount = fAmount;
        m_lResistances.Add(pResist);
    }
}

// PC 0x0046D320
int CStyleDescriptor::GetResistances(unsigned long nEffectType, CObjectId oidCreator)
{
    if (nEffectType == -1)
    {
        return 0;
    }

    int nResistance = -1;
    CCreature* pCreator = g_pAppBase->GetCampaign()->GetCreature(oidCreator);
    if (pCreator)
    {
        int nAppearance = pCreator->GetAppearanceType();
        BOOL bFound = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nEffectType, "ResistanceID", &nResistance);
        if (!bFound || nResistance < 0)
        {
            g_pRules->Get2DArrays()->Get2DA(TWODA_APPEARANCE)->GetINTEntry(nAppearance, "ResistanceID", &nResistance);
        }
    }
    else
    {
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nEffectType, "ResistanceID", &nResistance);
    }
    for (int nResist = 0; nResist < m_lResistances.num; nResist++)
    {
        if (m_lResistances[nResist]->m_nStyle == nResistance)
        {
            return (int)m_lResistances[nResist]->m_fAmount;
        }
    }
    return 0;
}

int CStyleDescriptor::GetNumOpenPips()
{
    int nPips = 0;
    for (unsigned int nLevel = 1; nLevel <= STYLE_MAX_LEVELS; nLevel++)
    {
        int nChoices = (int)m_cLevelInfo.GetChoices(nLevel);
        for (int nChoice = 0; nChoice < STYLE_CHOICES_PER_LEVEL; nChoice++)
        {
            if (nChoices & (1 << nChoice))
            {
                nPips++;
            }
        }
    }
    return nPips;
}

// PC 0x0046CEF0
CStyleMapping::CStyleMapping()
{
    for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
    {
        m_anStyle[nSlot] = -1;
    }
    m_nCurrentSlot = 0;
}
