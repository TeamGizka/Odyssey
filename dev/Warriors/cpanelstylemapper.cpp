///////////////////////////////////////////////////////////////////////////////
//  cpanelstylemapper.cpp
//
//  The mapping cross of the style menu.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpanelstylemapper.h"

// PC 0x00589BC0
CPanelStyleMapper::CPanelStyleMapper(CManagerWarriors* pManager)
    : CPanelMappingCross(pManager)
{
}

// PC 0x00589BE0
CPanelStyleMapper::~CPanelStyleMapper()
{
}

// PC 0x00589BF0
void CPanelStyleMapper::OnLeft(CGuiControl* pControl, long nParam)
{
    m_lbStyles.m_bVisible = TRUE;
}

// PC 0x0059F580
void CPanelStyleMapper::OnRight(CGuiControl* pControl, long nParam)
{
}

// PC 0x0059F580
void CPanelStyleMapper::OnUp(CGuiControl* pControl, long nParam)
{
}

// PC 0x0059F580
void CPanelStyleMapper::OnDown(CGuiControl* pControl, long nParam)
{
}

// PC 0x00589C00
ePanelTypes CPanelStyleMapper::GetPanelEnum()
{
    return PANEL_STYLE_MAPPER;
}
