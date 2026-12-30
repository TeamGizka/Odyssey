#ifndef _CRULES_H_
#define _CRULES_H_

#include "exobase.h"
#include "exo2da.h"
#include "cfactions.h"
#include "canimationcontainer.h"
#include "cfocusrules.h"
#include "cgemrules.h"

///////////////////////////////////////////////////////////////////////////////
//  CTwoDimArrays
//
//  The 2DA tables of the rules: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

#define TWODA_SURFACEMAT        0
#define SURFACE_MATERIAL_RING_OUT 22
#define TWODA_PROJECTILES       10
#define TWODA_APPEARANCE        3
#define TWODA_EFFECTS           6
#define TWODA_VISUALEFFECTS     7
#define TWODA_ITEMS             12
#define TWODA_COMBATAIPROB      24
#define TWODA_IMPROVEMENTS      176
#define TWODA_STYLE_LEVEL_UP    87
#define TWODA_STYLESUPERLIST    18
#define TWODA_WORLDMAPINFO      20
#define TWODA_GLOBALS           21
#define TWODA_LEVELUP           28
#define TWODA_POWERUPITEMS      22
#define TWODA_SCRIPTLIST        23
#define TWODA_CUTSCENEFLAGS     26
#define TWODA_OVERMATERIALS     29
#define TWODA_SCOREBOARD        30

// What a script command returns for a name missing from globals.2da
#define GLOBALS_ERROR_NOT_FOUND -17389
#define TWODA_QUESTXP           34
#define TWODA_VISUALCRUSTS      37
#define TWODA_EFFECTSMATERIALS  38
#define TWODA_SKELETON          39
#define TWODA_CAMMOVEBEHAVIOR   48
#define TWODA_AMPEFFECTS        110
#define TWODA_PIXELFLARE        73
#define TWODA_READYANIMATIONS   138
#define TWODA_DEATH             52
#define TWODA_SCRIPTEDPROGRESS  55
#define TWODA_HENCHSTATES       62
#define TWODA_STYLECOST         65
#define TWODA_SOUNDSET          74
#define TWODA_STYLEDATA         77
#define TWODA_COMBATMODES       80
#define TWODA_POWERUPS          81
#define TWODA_COMBATLOG         82
#define TWODA_CONFUSION         83
#define TWODA_BODYFALLSOUNDS    50
#define TWODA_TEXTUREREPLACE    109
#define TWODA_BODYMATERIALS     78
#define TWODA_HEADMATERIALS     79
#define TWODA_KNOCKBACKINFO     75
#define TWODA_HENCHMEN          84
#define TWODA_SPELLS            13
#define TWODA_CREATUREHOOKS     25
#define TWODA_DIFFMODIFY        93
#define TWODA_COMBATNEUTRALS    91
#define TWODA_RANK              96
#define TWODA_EXTENDCHARS       95
#define TWODA_OPTIONSCREENS     147
#define TWODA_FOLLOWERROOMS     161
#define TWODA_XPTABLE           150
#define TWODA_COMBATMODETYPES   159
#define TWODA_PAUSETYPES        163
#define TWODA_ALIGNMENT         164
#define TWODA_MAPPINS           169
#define TWODA_GUISOUNDS         174
#define TWODA_NAMELIST          178
#define TWODA_ISFLAT_COMBAT     180
#define TWODA_DAMAGEARMOR       51
#define TWODA_STATMODIFY        58
#define TWODA_MODSTATOVERTIME   86
#define TWODA_STATTRANSFER      66
#define TWODA_STATMODIFYBASE    72
#define TWODA_STYLETYPES        43
#define TWODA_EFFECTSOVERTIME   44
#define TWODA_DECAPITATION      68
#define TWODA_VIRAL             69
#define TWODA_DELAYEDEFFECTS    98
#define TWODA_MULTIPLEEFFECTS   97
#define TWODA_STATBATTERY       49
#define TWODA_EVADE             64
#define TWODA_RELEASEPOWERUPS   90
#define TWODA_MODSTYLETYPEDAM   89
#define TWODA_STATSHIELD        160
#define TWODA_DEBILITATION      61
#define TWODA_STEALTH           94
#define TWODA_POISON            14
#define TWODA_PLACEABLES        9
#define TWODA_TRANSFORMATION    47
#define TWODA_ATTACKPATTERNS    63
#define TWODA_MODELOFFSETS      175
#define TWODA_FLOATY            59

#define READYANIMATIONS_COLUMN_NAME     0
#define READYANIMATIONS_COLUMN_ANIMSPEED 1
#define READYANIMATIONS_COLUMN_TRANSTIME 2
#define READYANIMATIONS_COLUMN_BACKUPANIM 3
#define MAPPINS_COLUMN_TGA              1

// Columns of worldmapinfo.2da.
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

class CTwoDimArrays
{
public:
    CTwoDimArrays();
    ~CTwoDimArrays();

    BOOL Load2DArrays();
    BOOL Unload2DArrays();

    C2DA* Get2DA(int n2DA);
    C2DA* GetKnockBackInfoTable() { return m_l2DAs[TWODA_KNOCKBACKINFO]; }  // PC 0x0050CF30
    C2DA* GetVisualEffectTable() { return m_l2DAs[TWODA_VISUALEFFECTS]; }
    C2DA* GetSurfaceMaterialTable() { return m_l2DAs[TWODA_SURFACEMAT]; }
    C2DA* GetItemsTable() { return m_l2DAs[TWODA_ITEMS]; }
    C2DA* GetPlaceablesTable() { return m_l2DAs[TWODA_PLACEABLES]; }
    C2DA* GetAppearanceTable() { return m_l2DAs[TWODA_APPEARANCE]; }
    C2DA* GetProjectileTable() { return m_l2DAs[TWODA_PROJECTILES]; }
    C2DA* GetCamMoveBehaviorTable() { return m_l2DAs[TWODA_CAMMOVEBEHAVIOR]; }
    C2DA* GetWorldMapTable() { return m_l2DAs[TWODA_WORLDMAPINFO]; }
    C2DA* GetGlobalsTable() { return m_l2DAs[TWODA_GLOBALS]; }
    C2DA* GetHeadsTable() { return m_l2DAs[4]; }
    C2DA* GetPowerUpTable() { return m_l2DAs[TWODA_POWERUPITEMS]; }
    C2DA* GetStyleSuperListTable() { return m_l2DAs[TWODA_STYLESUPERLIST]; }
    C2DA* GetQuestXPTable() { return m_l2DAs[TWODA_QUESTXP]; }
    C2DA* GetLevelUpStylePointsTable() { return m_l2DAs[TWODA_LEVELUP]; }
    C2DA* GetHenchStatesTable();
    C2DA* GetScoreBoardsTable() { return m_l2DAs[TWODA_SCOREBOARD]; }
    C2DA* GetSpellsTable() { return m_l2DAs[TWODA_SPELLS]; }
    C2DA* GetCreatureHooksTable() { return m_l2DAs[TWODA_CREATUREHOOKS]; }
    C2DA* GetEffectsMaterialsTable() { return m_l2DAs[TWODA_EFFECTSMATERIALS]; }
    C2DA* GetOverrideMaterialsTable() { return m_l2DAs[TWODA_OVERMATERIALS]; }
    C2DA* GetSkeletonTable() { return m_l2DAs[TWODA_SKELETON]; }
    C2DA* GetCrustEffectsTable() { return m_l2DAs[TWODA_VISUALCRUSTS]; }
    C2DA* GetAttackPatternsTable() { return m_l2DAs[TWODA_ATTACKPATTERNS]; }
    C2DA* GetCombatAITemplate() { return m_l2DAs[TWODA_COMBATAIPROB]; }

    unsigned long m_nReserved0;             // +0, not named yet
    CExoArrayList<C2DA*> m_l2DAs;           // +4
    BOOL GetUseExcel() { return m_bUseExcel; }
    BOOL m_bUseExcel;                       // +16, the tables are read from the workbooks
};

///////////////////////////////////////////////////////////////////////////////
//  CRules
///////////////////////////////////////////////////////////////////////////////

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

    CTwoDimArrays* m_p2DArrays;             // +0
    CFactions m_cFactions;                  // +4
    CAnimationContainer m_cAnimations;      // +24
    CFocusRules m_cFocusRules;              // +44
    CGemRules m_cGemRules;                  // +48
    CExoArrayList<VisualEffectPair> m_lVisualEffects;   // +76, sorted by effect id
};

extern CRules* g_pRules;

#endif
