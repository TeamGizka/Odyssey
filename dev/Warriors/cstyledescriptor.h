#ifndef _CSTYLEDESCRIPTOR_H_
#define _CSTYLEDESCRIPTOR_H_

#include "exobase.h"
#include "cobjectid.h"

#define STYLEMAPPING_NUM_SLOTS 10

// The style mapping a script asks for (STYLEMAP_ in nwscript)
#define STYLEMAP_NONE           0
#define STYLEMAP_AUTO           1
#define STYLEMAP_1              2

///////////////////////////////////////////////////////////////////////////////
//  CStyleMapping
//
//  The styles mapped to the style slots of the player.
///////////////////////////////////////////////////////////////////////////////

class CStyleMapping
{
public:
    CStyleMapping();

    int m_anStyle[STYLEMAPPING_NUM_SLOTS];  // +0
    int m_nCurrentSlot;                     // +40
};

///////////////////////////////////////////////////////////////////////////////
//  CStyleDescriptorSimple
//
//  One row of a style: the values that are copied between levels (200 bytes).
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//  CStyleLevelInfo
//
//  The choices the player made at each level of a style: five bits a level.
///////////////////////////////////////////////////////////////////////////////

#define STYLE_MAX_LEVELS            12
#define STYLE_CHOICES_PER_LEVEL     5

class CStyleLevelInfo
{
public:
    BOOL IsChoiceMade(unsigned int nLevel, int nChoice);

    unsigned __int64 m_nChoices;
};

#define STYLE_FLAG_INVALID      0x80000000

class CStyleDescriptorSimple
{
public:
    CStyleDescriptorSimple();

    BOOL IsValid() { return ~((unsigned long)m_nStyle >> 31) & 1; }
    void Invalidate() { m_nStyle |= STYLE_FLAG_INVALID; }

    int m_nStyle;                           // +0
    unsigned char m_nType;                  // +4
    unsigned char m_nLevel;                 // +5
    unsigned long m_nMovesLearned;          // +8, the moves bought at level up
    int m_nReserved12;                      // +12, not named yet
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
    float m_afReserved60[5];                // +60, not named yet
    int m_nReserved80;                      // +80, not named yet
    CExoString m_sReserved84;               // +84, not named yet
    int m_nReserved96;                      // +96, not named yet
    float m_afReserved100[3];               // +100, not named yet
    float m_fUsage;                         // +112, how much the player has fought in the style
    float m_fReserved116;                   // +116, not named yet
    int m_nReserved120;                     // +120, not named yet
    int m_nReserved124;                     // +124, not named yet
    CExoString m_sReserved128;              // +128, not named yet
    int m_nReserved140;                     // +140, not named yet
    int m_nReserved144;                     // +144, not named yet
    CExoString m_sReserved148;              // +148, not named yet
    int m_nReserved160;                     // +160, not named yet
    CExoString m_sReserved164;              // +164, not named yet
    float m_fReserved176;                   // +176, not named yet
    float m_fRangeMod;                      // +180, scales the range of a move's spell
    float m_fReserved184;                   // +184, not named yet
    int m_nReserved188;                     // +188, not named yet
    int m_nReserved192;                     // +192, not named yet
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

    void ModStat(int nStat, float fAmount, int bBase);
    void ModifyResistanceBasedOnAppearance(int nAppearance);
    int GetResistances(unsigned int nEffectType, CObjectId oidCreator);
    void LoadWeaponDefinition();

    unsigned char m_pReserved200[72];       // +200, not named yet
};

#endif
