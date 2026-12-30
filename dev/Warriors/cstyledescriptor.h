#ifndef _CSTYLEDESCRIPTOR_H_
#define _CSTYLEDESCRIPTOR_H_

#include "exobase.h"
#include "cobjectid.h"
#include "exoresman.h"
#include "canimbase.h"
#include "cdtree.h"

class CResGFF;
class CResStruct;

#define STYLEMAPPING_NUM_SLOTS 10

// The style mapping a script asks for (STYLEMAP_ in nwscript)
#define STYLEMAP_NONE           0
#define STYLEMAP_AUTO           1
#define STYLEMAP_1              2
#define STYLE_SINGLESWORD           29
#define STYLE_TWOAXES               39
#define STYLE_STAFF                 49

///////////////////////////////////////////////////////////////////////////////
//  CStyleMapping
//  The styles mapped to the style slots of the player.
///////////////////////////////////////////////////////////////////////////////

class CStyleMapping
{
public:
    CStyleMapping();
    // PC 0x00408A90
    void Clear()
    {
        for (int i = 0; i < STYLEMAPPING_NUM_SLOTS; i++)
            m_anStyle[i] = -1;
        m_nCurrentSlot = -1;
        m_nCombatStylePoints = 0;
    }

    int m_anStyle[STYLEMAPPING_NUM_SLOTS];  // +0
    int m_nCurrentSlot;                     // +40
    unsigned int m_nCombatStylePoints;      // +44
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleDescriptorSimple
//  One row of a style: the values that are copied between levels (200 bytes).
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//  CStyleLevelInfo
//  The choices the player made at each level of a style: five bits a level.
///////////////////////////////////////////////////////////////////////////////

#define STYLE_MAX_LEVELS            12
#define STYLE_CHOICES_PER_LEVEL     5

class CStyleLevelInfo
{
public:
    void Clear() { m_nChoices = 0; }

    CStyleLevelInfo() { Clear(); }
    BOOL IsChoiceMade(unsigned int nLevel, int nChoice);
    unsigned __int64 GetChoices(unsigned int nLevel)
    {
        if (nLevel > STYLE_MAX_LEVELS)
        {
            return 0;
        }
        return (m_nChoices & (31i64 << ((nLevel - 1) * STYLE_CHOICES_PER_LEVEL))) >> ((nLevel - 1) * STYLE_CHOICES_PER_LEVEL);
    }
    // [INFERRED] no PC address: expanded in CCreature::ApplyStyleLevelUp, which stores the choices of a level into a
    // local of the function in two halves, the zero of a level out of range apart from the value.
    void GetChoices(unsigned int nLevel, unsigned __int64* pnChoices)
    {
        if (nLevel > STYLE_MAX_LEVELS)
        {
            *pnChoices = 0;
            return;
        }
        *pnChoices = (m_nChoices & (31i64 << ((nLevel - 1) * STYLE_CHOICES_PER_LEVEL))) >> ((nLevel - 1) * STYLE_CHOICES_PER_LEVEL);
    }

    unsigned __int64 m_nChoices;
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleAdvanceInfo
//
//  The moves of a style bought at level up: one bit a move.
///////////////////////////////////////////////////////////////////////////////

class CStyleAdvanceInfo
{
public:
    void Clear() { m_nMovesLearned = 0; }

    CStyleAdvanceInfo() { Clear(); }
    void SetMovesLearned(unsigned long nMoves) { m_nMovesLearned = nMoves; }

    unsigned long m_nMovesLearned;
};

// The values of a style an effect can change
#define STYLESTAT_HEALTH               0
#define STYLESTAT_CHI                  1
#define STYLESTAT_FOCUS                2
#define STYLESTAT_DRUNK                3
#define STYLESTAT_HEALTH_DAMAGE        4
#define STYLESTAT_CHI_DAMAGE           5
#define STYLESTAT_FOCUS_DAMAGE         6
#define STYLESTAT_DRUNK_DAMAGE         7
#define STYLESTAT_EFFECT_DAMAGE        8
#define STYLESTAT_HEALTH_BLOCK         9
#define STYLESTAT_CHI_BLOCK            10
#define STYLESTAT_FOCUS_BLOCK          11
#define STYLESTAT_DRUNK_BLOCK          12
#define STYLESTAT_EFFECT_BLOCK         13
#define STYLESTAT_SPEED                14
#define STYLESTAT_HEAL_SPEED           15
#define STYLESTAT_CHI_CHARGE           16
#define STYLESTAT_RANGE                17
#define STYLESTAT_DURATION             18
#define STYLESTAT_AREA                 19
#define STYLESTAT_CHI_HEAL_COST        20
#define STYLESTAT_RESISTANCE           1000   // and the resistance to each style after it

#define STYLE_FLAG_INVALID      0x80000000

class CStyleDescriptorSimple
{
public:
    CStyleDescriptorSimple();

    void Init(unsigned long nStyle, unsigned char nLevel, unsigned char nType);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    BOOL IsValid() { return ~((unsigned long)m_nStyle >> 31) & 1; }
    int GetDuration() { return m_nDuration; }
    void Invalidate() { m_nStyle |= STYLE_FLAG_INVALID; }

    int m_nStyle;                           // +0
    unsigned char m_nType;                  // +4
    unsigned char m_nLevel;                 // +5
    CStyleAdvanceInfo m_cAdvanceInfo;       // +8, GFF StyleAdvanceInfo
    CStyleLevelInfo m_cLevelInfo;           // +16, GFF StyleLevelInfo
    float m_fHealthMod;                     // +24, GFF StyleHealthMod
    float m_fChiMod;                        // +28, GFF StyleChiMod
    float m_fFocusMod;                      // +32, GFF StyleFocusMod
    float m_fDrunkMod;                      // +36, GFF StyleDrunkMod
    float m_fHealthDamageModifier;          // +40
    float m_fChiDamageModifier;             // +44
    float m_fFocusDamageModifier;           // +48
    float m_fDrunkDamageModifier;           // +52
    float m_fEffectDamageModifier;          // +56
    float m_fHealthBlockModifier;           // +60, GFF StyleHealthBlk
    float m_fChiBlockModifier;              // +64, GFF StyleChiBlk
    float m_fFocusBlockModifier;            // +68, GFF StyleFocusBlk
    float m_fDrunkBlockModifier;            // +72, GFF StyleDrunkBlk
    float m_fEffectBlockModifier;           // +76, GFF StyleEffectBlk
    int m_nVisualEffect;                    // +80, GFF VisualEffect
    CExoString m_sVisualEffectNode;         // +84, GFF VisualEffectNode
    int m_nImpactEffect;                    // +96, GFF ImpactEffect
    float m_fSpeedMod;                      // +100, GFF SpeedMult
    float m_fHealSpeed;                     // +104, GFF HealSpeed
    float m_fChiHealCost;                   // +108, GFF ChiHealCost
    float m_fUsage;                         // +112, how much the player has fought in the style
    float m_fChiChargeMod;                  // +116, GFF ChiChMult
    int m_nNameStrRef;                      // +120, GFF NameRef
    int m_nDescriptionStrRef;               // +124, GFF DescRef
    CExoString m_sIcon;                     // +128, GFF IconRef
    int m_nDuration;                        // +140, GFF Duration
    int m_nWeaponCount;                     // +144, GFF WeaponCount
    CExoString m_sWeapon;                   // +148, GFF WeaponRef
    int m_nSecondaryWeaponCount;            // +160, GFF SecWeaponCount
    CExoString m_sSecondaryWeapon;          // +164, GFF SecWeaponRef
    float m_fDurationMod;                   // +176, GFF DurationMult
    float m_fRangeMod;                      // +180, scales the range of a move's spell
    float m_fAreaMod;                       // +184, GFF AOEMult
    BOOL m_bFillByChoices;                   // +188, GFF FillByChoices
    BOOL m_bFirstLoad;                       // +192, GFF FirstLoad
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleResist
//
//  The resistance of a style to the attacks of another (8 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStyleResist
{
public:
    int m_nStyle;                           // +0, GFF ResistStyle
    float m_fAmount;                        // +4, GFF ResistAmount
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleWeaponDefinition
//
//  The weapon model of a style and how many of it the creature holds
//  (20 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStyleWeaponDefinition
{
public:
    CStyleWeaponDefinition() { m_nCount = 0; }

    BOOL operator==(const CStyleWeaponDefinition& cOther) const { return m_cModel == cOther.m_cModel && m_nCount == cOther.m_nCount; }
    CStyleWeaponDefinition& operator=(const CStyleWeaponDefinition& cOther)
    {
        m_cModel = cOther.m_cModel;
        m_nCount = cOther.m_nCount;
        return *this;
    }
    void Clear()
    {
        m_cModel = (char*)NULL;
        m_nCount = 0;
    }

    CResRef m_cModel;                       // +0
    int m_nCount;                           // +16
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleDescriptor
//
//  A style a creature knows (272 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStyleDescriptor : public CStyleDescriptorSimple
{
public:
    CStyleDescriptor();
    ~CStyleDescriptor();
    CStyleDescriptor& operator=(CStyleDescriptor& cOther);

    BOOL Init(unsigned long nStyle, unsigned char nLevel, unsigned char nType, int nAppearance);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    int AddRef();
    void Release();
    BOOL LoadWeapon();
    BOOL FreeWeapon();
    float* GetStatRef(int nStat);
    void ModStat(int nStat, float fAmount, BOOL bBase);
    void ModifyResistanceBasedOnAppearance(int nAppearance);
    int GetResistances(unsigned long nEffectType, CObjectId oidCreator);
    BOOL LoadWeaponDefinition();
    int GetNumOpenPips();
    CCdTree* GetWeaponTrees() { return m_pWeaponTrees; }
    CAnimBase* GetWeapons() { return m_pWeapons; }
    int GetWeaponCount() { return m_cWeapon.m_nCount; }
    CCdTree* GetSecondaryWeaponTrees() { return m_pSecondaryWeaponTrees; }
    int GetSecondaryWeaponCount() { return m_cSecondaryWeapon.m_nCount; }

    int* m_pnRefCount;                      // +200, shared by the copies of the style
    CAnimBase* m_pWeapons;                  // +204
    CCdTree* m_pWeaponTrees;                // +208
    CAnimBase* m_pSecondaryWeapons;         // +212
    CCdTree* m_pSecondaryWeaponTrees;       // +216
    CStyleWeaponDefinition m_cWeapon;       // +220
    CStyleWeaponDefinition m_cSecondaryWeapon; // +240
    CExoArrayList<CStyleResist*> m_lResistances; // +260
};

#endif
