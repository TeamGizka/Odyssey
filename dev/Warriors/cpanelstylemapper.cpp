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
    m_lbStyles.m_bEnabled = TRUE;
}

// PC 0x00589C00
ePanelTypes CPanelStyleMapper::GetPanelEnum()
{
    return PANEL_STYLE_MAPPER;
}
