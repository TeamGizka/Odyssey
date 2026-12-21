///////////////////////////////////////////////////////////////////////////////
//  cpanelimprovweapon.cpp
//
//  The improvised weapon in the hand of the player and what is left of it.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelimprovweapon.h"
#include "cpanelcombatstyleselector.h"

// PC 0x005546E0
void CPanelImprovWeapon::InitWeapon(CResRef cIcon, unsigned int nWeapon, int nDuration)
{
    m_lblIcon.m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
    m_pbRemain.SetMaxValue(nDuration);
    m_pbRemain.SetCurValue(nDuration, 0.0f);
}

// PC 0x00554720
void CPanelImprovWeapon::ModValue(int nValue)
{
    m_pbRemain.SetCurValue(m_pbRemain.m_nCurValue + nValue, 0.0f);
}

// PC 0x00554740
CPanelImprovWeapon::CPanelImprovWeapon(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("improv_weap");
    InitControl(m_lblIcon, "LabelIcon", TRUE);
    InitControl(m_pbRemain, "PBRemain", TRUE);
    m_pbRemain.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    StopLoadFromLayout();
    if (m_pManager->AsWarriorsManager()->m_pPanel108 != NULL)
    {
        CPanelCombatStyleSelector1* pSelector = (CPanelCombatStyleSelector1*)m_pManager->AsWarriorsManager()->m_pPanel108;
        pSelector->SetToImprovWeaponMode(TRUE);
    }
//? if ( *(DW *)((**(int (***)(DW))m_x0+40)(m_x0+40) + 108) != 0 )
//? v3 = (**(int (***)(DW))m_x0+40)(m_x0+40);
//? (*(void T**(DW, int))(**(DW **)(v3 + 108) + 144))(*(DW *)(v3 + 108), 1);
}
