#ifndef _TWODIMARRAYS_H_
#define _TWODIMARRAYS_H_

#include "exobase.h"
#include "exo2da.h"

extern BOOL gUsingDVD;

// The game's tables, listed by the 2DAs table and loaded in its row order.
class CTwoDimArrays
{
public:
    CTwoDimArrays();
    ~CTwoDimArrays();

    BOOL Load2DArrays();
    BOOL Unload2DArrays();
    C2DA* Get2DA(int nIndex);

    C2DA* GetSurfaceMaterialTable() { return m_lTables[0]; }
    C2DA* GetAppearanceTable() { return m_lTables[3]; }
    C2DA* GetHeadsTable() { return m_lTables[4]; }
    C2DA* GetVisualEffectTable() { return m_lTables[7]; }
    C2DA* GetPlaceablesTable() { return m_lTables[9]; }
    C2DA* GetProjectileTable() { return m_lTables[10]; }
    C2DA* GetItemsTable() { return m_lTables[12]; }
    C2DA* GetSpellsTable() { return m_lTables[13]; }
    C2DA* GetStyleSuperListTable() { return m_lTables[18]; }
    C2DA* GetWorldMapTable() { return m_lTables[20]; }
    C2DA* GetGlobalsTable() { return m_lTables[21]; }
    C2DA* GetPowerUpTable() { return m_lTables[22]; }
    C2DA* GetCombatAITemplate() { return m_lTables[24]; }
    C2DA* GetCreatureHooksTable() { return m_lTables[25]; }
    C2DA* GetLevelUpStylePointsTable() { return m_lTables[28]; }
    C2DA* GetOverrideMaterialsTable() { return m_lTables[29]; }
    C2DA* GetScoreBoardsTable() { return m_lTables[30]; }
    C2DA* GetQuestXPTable() { return m_lTables[34]; }
    C2DA* GetCrustEffectsTable() { return m_lTables[37]; }
    C2DA* GetEffectsMaterialsTable() { return m_lTables[38]; }
    C2DA* GetSkeletonTable() { return m_lTables[39]; }
    C2DA* GetCamMoveBehaviorTable() { return m_lTables[48]; }
    C2DA* GetHenchStatesTable() { return m_lTables[62]; }
    C2DA* GetAttackPatternsTable() { return m_lTables[63]; }
    C2DA* GetKnockBackInfoTable() { return m_lTables[75]; }

    C2DA* m_p2DAs;
    CExoArrayList<C2DA*> m_lTables;
    BOOL GetUseExcel() { return m_bUseExcel; }
    BOOL m_bUseExcel;
};

#endif
