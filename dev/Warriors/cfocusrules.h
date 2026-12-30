#ifndef _CFOCUSRULES_H_
#define _CFOCUSRULES_H_
#include "exobase.h"

class CCreature;

// The columns of focuseffects.2da
#define FOCUSEFFECTS_COLUMN_THRESHOLD   1
#define FOCUSEFFECTS_COLUMN_EFFECT      2
#define FOCUSEFFECTS_COLUMN_MAGNITUDE   3

///////////////////////////////////////////////////////////////////////////////
//  CFocusEffect
//
//  An effect a creature gains when its focus passes a threshold (12 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFocusEffect
{
public:
    int m_nThreshold;                       // +0
    int m_nEffect;                          // +4, a row of effects.2da
    float m_fMagnitude;                     // +8
};

///////////////////////////////////////////////////////////////////////////////
//  CFocusRules
//
//  The effects of raising the focus. The table is shared by every instance.
///////////////////////////////////////////////////////////////////////////////

class CFocusRules
{
public:
    CFocusRules();

    BOOL ApplyEffects(CCreature* pCreature, int nOldFocus, int nNewFocus);
    void Clean();
    void LoadRules();

    static int m_nMaxPackets;
    static CExoArrayList<CFocusEffect> m_aEffects;
};
extern BOOL g_boForceAllowEffects;

#endif
