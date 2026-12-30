#ifndef _CRULES_H_
#define _CRULES_H_

#include "exobase.h"
#include "twodimarrays.h"
#include "cfactions.h"
#include "canimationcontainer.h"
#include "cfocusrules.h"
#include "cgemrules.h"

//
//
//
//
//

//
#define SURFACE_MATERIAL_RING_OUT 22
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

//
#define GLOBALS_ERROR_NOT_FOUND -17389
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

#define READYANIMATIONS_COLUMN_NAME     0
#define READYANIMATIONS_COLUMN_ANIMSPEED 1
#define READYANIMATIONS_COLUMN_TRANSTIME 2
#define READYANIMATIONS_COLUMN_BACKUPANIM 3
#define MAPPINS_COLUMN_TGA              1

//
#define WORLDMAPINFO_COLUMN_TAG                     1
#define WORLDMAPINFO_COLUMN_MAP                     2
#define WORLDMAPINFO_COLUMN_LEFT                    3
#define WORLDMAPINFO_COLUMN_TOP                     4
#define WORLDMAPINFO_COLUMN_RIGHT                   5
#define WORLDMAPINFO_COLUMN_BOTTOM                  6
#define WORLDMAPINFO_COLUMN_IMAGE_INVISIBLE         7
#define WORLDMAPINFO_COLUMN_IMAGE_INACTIVE          8
#define WORLDMAPINFO_COLUMN_IMAGE_VISITED           9
#define WORLDMAPINFO_COLUMN_IMAGE_NOT_VISITED       10
#define WORLDMAPINFO_COLUMN_POSITION_X              11
#define WORLDMAPINFO_COLUMN_POSITION_Y              12
#define WORLDMAPINFO_COLUMN_AREA_NAME               13
#define WORLDMAPINFO_COLUMN_SHOW_ON_WORLD           14
#define WORLDMAPINFO_COLUMN_SCALE                   15
#define WORLDMAPINFO_COLUMN_FLIPPED                 17
#define WORLDMAPINFO_COLUMN_ALLOW_QUICK_TRAVEL      18
#define WORLDMAPINFO_COLUMN_FOLLOW_PLAYER           19
#define WORLDMAPINFO_COLUMN_FOG_ALPHA               20

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

//
//
//

struct VisualEffectPair
{
    VisualEffectPair() {}
    VisualEffectPair(int nEffectId, int nRow)
    {
        m_nEffectId = nEffectId;
        m_nRow = nRow;
    }

    int m_nEffectId;                        // +0
    int m_nRow;                             // +4
};

class CRules
{
public:
    CRules();
    ~CRules();

    void Create2DACaches();
    int GetVisualEffectRowIndex(int nEffectId);
    int RollDice(unsigned char nNumDice, unsigned char nDieSize);
    unsigned long GetXpNeededForLevel(unsigned char nLevel);
    CTwoDimArrays* Get2DArrays() { return m_p2DArrays; }
    unsigned char GetReputation(int nFaction, int nOtherFaction) { return m_cFactions.GetReputation(nFaction, nOtherFaction); }

    CTwoDimArrays* m_p2DArrays;                         // +0
    CFactions m_cFactions;                              // +4
    CAnimationContainer m_cAnimations;                  // +24
    CFocusRules m_cFocusRules;                          // +44
    CGemRules m_cGemRules;                              // +48
    CExoArrayList<VisualEffectPair> m_lVisualEffects;   // +76
};

extern CRules* g_pRules;

#endif
