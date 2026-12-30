#ifndef _CFOCUSRULES_H_
#define _CFOCUSRULES_H_
#include "exobase.h"

class CCreature;

//
#define FOCUSEFFECTS_COLUMN_THRESHOLD   1
#define FOCUSEFFECTS_COLUMN_EFFECT      2
#define FOCUSEFFECTS_COLUMN_MAGNITUDE   3

//
//
//
//
//

class CFocusEffect
{
public:
    int m_nThreshold;                       // +0
    int m_nEffect;                          // +4
    float m_fMagnitude;                     // +8
};

//
//
//
//
//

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
