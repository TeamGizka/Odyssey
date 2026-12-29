///////////////////////////////////////////////////////////////////////////////
//  cpanelimprovweapon.cpp
//
//  The improvised weapon in the hand of the player and what is left of it.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanelimprovweapon.h"
#include "cpanelcombatstyleselector.h"

// PC 0x00554740
CPanelImprovWeapon::CPanelImprovWeapon(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("improv_weap");
    InitControl(m_lblIcon, "LabelIcon", TRUE);
    InitControl(m_pbRemain, "PBRemain", TRUE);
    m_pbRemain.m_cFill.m_cParams.m_bRoundTilesX = FALSE;
    StopLoadFromLayout();
    if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->SetToImprovWeaponMode(TRUE);
    }
}

// PC 0x00554650
CPanelImprovWeapon::~CPanelImprovWeapon()
{
    if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->SetToImprovWeaponMode(FALSE);
    }
}

// PC 0x005546E0
void CPanelImprovWeapon::InitWeapon(CResRef cIcon, unsigned long nWeapon, int nDuration)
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

BOOL CPanelImprovWeapon::IsValid()
{
    return m_pbRemain.m_nCurValue > 0;
}
