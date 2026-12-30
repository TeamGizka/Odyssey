///////////////////////////////////////////////////////////////////////////////
//  cpanellabelandicon.cpp
//
//  A floating panel with an icon and a text beside it.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguimanager.h"
#include "cpanellabelandicon.h"

// PC 0x00555A70
CPanelLabelAndIcon::CPanelLabelAndIcon(CManagerWarriors* pManager)
    : CPanelFloaty(pManager)
{
    CGuiLabelHilight cProto;
    StartLoadFromLayout("onelabel");
    InitControl(cProto, "Label1", TRUE);
    StopLoadFromLayout();
    m_btnText.Initialize(cProto.m_cText, cProto.m_cBorder, cProto.m_cHilite, 1, 1, FALSE);
    m_btnText.m_cIconImage.m_cParams.SetFillMode(GUI_BORDER_FILL_MODE_STRETCH);
    RemoveControl(&cProto);
    AddControl(&m_btnText);
    Resize(m_cExtent.m_nWidth, m_cExtent.m_nHeight);
}

// PC 0x00555840
void CPanelLabelAndIcon::Resize(int nWidth, int nHeight)
{
    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nWidth = nWidth;
    cExtent.m_nHeight = nHeight;
    SetExtent(cExtent);
    cExtent.m_nLeft = 0;
    cExtent.m_nTop = 0;
    m_btnText.SetExtent(cExtent);
}

// PC 0x005558B0
void CPanelLabelAndIcon::Move(int nLeft, int nTop, int nWidth, int nHeight)
{
    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nLeft = nLeft;
    cExtent.m_nTop = nTop;
    if (nWidth >= 0)
    {
        cExtent.m_nWidth = nWidth;
    }
    if (nHeight >= 0)
    {
        cExtent.m_nHeight = nHeight;
    }
    SetExtent(cExtent);
    cExtent.m_nLeft = 0;
    cExtent.m_nTop = 0;
    m_btnText.SetExtent(cExtent);
}

// PC 0x00555940
void CPanelLabelAndIcon::SetText(const CExoString& sText, Vector vColor, BOOL bResize, int nWidth)
{
    m_btnText.m_cText.m_cParams.SetText(sText);
    m_btnText.m_cText.m_cParams.SetColor(vColor);
    if (bResize)
    {
        CGuiExtent cExtent = m_cExtent;
        Resize(m_btnText.m_cText.GetIdealWidth(nWidth) + cExtent.m_nHeight, cExtent.m_nHeight);
        int nGrowth = m_btnText.m_cText.GetIdealHeight(-1) - cExtent.m_nHeight;
        cExtent = m_cExtent;
        Resize(cExtent.m_nWidth + nGrowth, m_btnText.m_cText.GetIdealHeight(-1));
    }
}

// PC 0x005559F0
void CPanelLabelAndIcon::SetIcon(const CResRef& cIcon)
{
    m_btnText.InitializeIcon((const char*)cIcon.GetResRef(), (const char*)cIcon.GetResRef(), FALSE);
}
