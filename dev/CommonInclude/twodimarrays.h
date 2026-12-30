#ifndef _TWODIMARRAYS_H_
#define _TWODIMARRAYS_H_

#include "exo2da.h"

#define TWODA_SURFACEMAT        0
#define TWODA_PROJECTILES       10
#define TWODA_APPEARANCE        3
#define TWODA_HEADS             4
#define TWODA_EFFECTS           6
#define TWODA_VISUALEFFECTS     7
#define TWODA_ITEMS             12
#define TWODA_COMBATAITEMPLATE  24
#define TWODA_IMPROVEMENTS      176
#define TWODA_STYLEADVANCE      87
#define TWODA_STYLESUPERLIST    18
#define TWODA_WORLDMAPINFO      20
#define TWODA_GLOBALS           21
#define TWODA_STYLEPOINTS       28
#define TWODA_POWERUPS          22
#define TWODA_SCRIPTLIST        23
#define TWODA_CUTSCENEFLAGS     26
#define TWODA_OVERMATERIALS     29
#define TWODA_SCOREBOARD        30
#define TWODA_QUESTXP           34
#define TWODA_VISUALCRUSTS      37
#define TWODA_EFFECTSMAT        38
#define TWODA_SKELETON          39
#define TWODA_CAMMOVEBEHAVIOR   48
#define TWODA_AMPEFFECT         110
#define TWODA_PIXELFLARE        73
#define TWODA_READYANIMATIONS   138
#define TWODA_DEATH             52
#define TWODA_SCRIPTEDPROGRESS  55
#define TWODA_HENCHSTATES       62
#define TWODA_STYLECOST         65
#define TWODA_SOUNDSET          74
#define TWODA_STYLEDATA         77
#define TWODA_HENCHMENAIDATA    80
#define TWODA_POWERUPCLASSES    81
#define TWODA_COMBATLOG         82
#define TWODA_CONFUSIONEFFECTS  83
#define TWODA_BODYFALLSOUNDS    50
#define TWODA_TEXTUREREPLACE    109
#define TWODA_BODYOVERMATS      78
#define TWODA_HEADOVERMATS      79
#define TWODA_KNOCKBACKINFO     75
#define TWODA_HENCHDEFAULTDATA  84
#define TWODA_SPELLS            13
#define TWODA_CREATUREHOOKS     25
#define TWODA_DIFFMODIFY        93
#define TWODA_COMBATNEUTRALS    91
#define TWODA_RANK              96
#define TWODA_EXTENDCHARS       95
#define TWODA_VIDEOSCROLL       147
#define TWODA_FOLLOWERROOMS     161
#define TWODA_LEVELXP           150
#define TWODA_HENCHCOMBATTYPE   159
#define TWODA_PAUSETYPES        163
#define TWODA_DEF_GOOD_EVIL     164
#define TWODA_MAPPINS           169
#define TWODA_REWARD            174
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
#define TWODA_MODELVIEW         175
#define TWODA_FLOATY            59

class CTwoDimArrays
{
public:
    CTwoDimArrays();
    ~CTwoDimArrays();

    BOOL Load2DArrays();
    BOOL Unload2DArrays();

    C2DA* Get2DA(int n2DA);
    C2DA* GetKnockBackInfoTable() { return m_lTables[TWODA_KNOCKBACKINFO]; }  // PC 0x0050CF30
    C2DA* GetVisualEffectTable() { return m_lTables[TWODA_VISUALEFFECTS]; }
    C2DA* GetSurfaceMaterialTable() { return m_lTables[TWODA_SURFACEMAT]; }
    C2DA* GetItemsTable() { return m_lTables[TWODA_ITEMS]; }
    C2DA* GetPlaceablesTable() { return m_lTables[TWODA_PLACEABLES]; }
    C2DA* GetAppearanceTable() { return m_lTables[TWODA_APPEARANCE]; }
    C2DA* GetProjectileTable() { return m_lTables[TWODA_PROJECTILES]; }
    C2DA* GetCamMoveBehaviorTable() { return m_lTables[TWODA_CAMMOVEBEHAVIOR]; }
    C2DA* GetWorldMapTable() { return m_lTables[TWODA_WORLDMAPINFO]; }
    C2DA* GetGlobalsTable() { return m_lTables[TWODA_GLOBALS]; }
    C2DA* GetHeadsTable() { return m_lTables[TWODA_HEADS]; }
    C2DA* GetPowerUpTable() { return m_lTables[TWODA_POWERUPS]; }
    C2DA* GetStyleSuperListTable() { return m_lTables[TWODA_STYLESUPERLIST]; }
    C2DA* GetQuestXPTable() { return m_lTables[TWODA_QUESTXP]; }
    C2DA* GetLevelUpStylePointsTable() { return m_lTables[TWODA_STYLEPOINTS]; }
    C2DA* GetHenchStatesTable();
    C2DA* GetScoreBoardsTable() { return m_lTables[TWODA_SCOREBOARD]; }
    C2DA* GetSpellsTable() { return m_lTables[TWODA_SPELLS]; }
    C2DA* GetCreatureHooksTable() { return m_lTables[TWODA_CREATUREHOOKS]; }
    C2DA* GetEffectsMaterialsTable() { return m_lTables[TWODA_EFFECTSMAT]; }
    C2DA* GetOverrideMaterialsTable() { return m_lTables[TWODA_OVERMATERIALS]; }
    C2DA* GetSkeletonTable() { return m_lTables[TWODA_SKELETON]; }
    C2DA* GetCrustEffectsTable() { return m_lTables[TWODA_VISUALCRUSTS]; }
    C2DA* GetAttackPatternsTable() { return m_lTables[TWODA_ATTACKPATTERNS]; }
    C2DA* GetCombatAITemplate() { return m_lTables[TWODA_COMBATAITEMPLATE]; }

    C2DA* m_p2DAs;                          // +0
    CExoArrayList<C2DA*> m_lTables;         // +4
    BOOL GetUseExcel() { return m_bUseExcel; }
    BOOL m_bUseExcel;                       // +16
};

#endif
