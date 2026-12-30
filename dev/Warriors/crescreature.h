#ifndef _CRESCREATURE_H_
#define _CRESCREATURE_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cresstaticfile.h"

#define CREATURE_MAX_STYLES 50

///////////////////////////////////////////////////////////////////////////////
//  CResCreatureStyle
//
//  A combat style a creature starts with (8 bytes).
///////////////////////////////////////////////////////////////////////////////

class CResCreatureStyle
{
public:
    CResCreatureStyle()
    {
        m_nLevel = 0;
        m_bActive = FALSE;
        m_nStyle = 0;
    }

    int m_nStyle;                           // +0
    unsigned char m_bActive;                // +4
    unsigned char m_nLevel;                 // +5
};

///////////////////////////////////////////////////////////////////////////////
//  CResCreature
//
//  The template of a creature (UTC), parsed once and shared by every
//  creature made from it.
///////////////////////////////////////////////////////////////////////////////

class CResCreature : public CResStaticFile
{
public:
    CResCreature();

    virtual BOOL ParseFile(void* pData);
    // PC 0x004A6F50
    virtual const CExoString& GetSoundSet()
    {
        return m_sSoundSet;
    }

    int GetTrainingBonus(int nStat);

    CExoLocString m_lsFullName;             // +160
    CExoString m_sTag;                      // +180
    CResRef m_cConversation;                // +192
    unsigned char m_nGender;                // +208
    int m_nReserved212;                     // +212, not named yet
    int m_nHealth;                          // +216
    int m_nChi;                             // +220
    int m_nFocus;                           // +224
    int m_nDrunk;                           // +228
    int m_nAppearance;                      // +232
    int m_nHeadType;                        // +236
    Vector m_vDecalTint;                    // +240
    int m_nRank;                            // +252
    unsigned char m_pReserved256[8];        // +256, not named yet
    CExoString m_sSoundSet;                 // +264
    int m_nExperienceValue;                 // +276
    int m_nReserved280;                     // +280, not named yet
    CResStaticScriptArray m_aScripts;       // +284
    CResCreatureStyle m_aStyles[CREATURE_MAX_STYLES]; // +404
    int m_nAutoBalance;                     // +804
};

#endif
