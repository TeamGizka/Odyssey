///////////////////////////////////////////////////////////////////////////////
//  cpanelonelabel.cpp
//
//  A floating panel with one text and its shadow.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "cguimanager.h"
#include "cpanelonelabel.h"

// The colour of the shadow under the text.
static Vector dropshadowcolor;

// The room the shadow takes beside the text.
#define ONELABEL_SHADOW_OFFSET  2

// PC 0x0056EB40
CPanelOneLabel::CPanelOneLabel(CManagerWarriors* pManager)
    : CPanelFloaty(pManager)
{
    StartLoadFromLayout("onelabel");
    InitControl(m_lblText, "Label1", TRUE);
    InitControl(m_lblShadow, "Label2", TRUE);
    StopLoadFromLayout();
    SetActiveControl(&m_lblText, FALSE);
    SendControlToBack(&m_lblShadow);
    CGuiExtent cExtent = m_cExtent;
    Resize(cExtent.m_nWidth, cExtent.m_nHeight);
}

// PC 0x0056E8F0
void CPanelOneLabel::Resize(int nWidth, int nHeight)
{
    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nWidth = nWidth + ONELABEL_SHADOW_OFFSET;
    cExtent.m_nHeight = nHeight + ONELABEL_SHADOW_OFFSET;
    SetExtent(cExtent);
    cExtent.m_nLeft = 0;
    cExtent.m_nTop = 0;
    cExtent.m_nWidth -= ONELABEL_SHADOW_OFFSET;
    cExtent.m_nHeight -= ONELABEL_SHADOW_OFFSET;
    m_lblText.SetExtent(cExtent);
    cExtent.m_nLeft += ONELABEL_SHADOW_OFFSET;
    cExtent.m_nTop += ONELABEL_SHADOW_OFFSET;
    m_lblShadow.SetExtent(cExtent);
}

// PC 0x0056E990
void CPanelOneLabel::SetText(const CExoString& sText, Vector vColor, BOOL bResize, int nWidth)
{
    m_lblText.m_cText.m_cParams.SetText(sText);
    m_lblText.m_cText.m_cParams.SetColor(vColor);
    m_lblShadow.m_cText.m_cParams.SetText(sText);
    m_lblShadow.m_cText.m_cParams.SetColor(dropshadowcolor);
    m_lblShadow.m_cText.m_cParams.m_fAlpha = 0.8f;
    if (bResize)
    {
        CGuiExtent cExtent = m_cExtent;
        Resize(m_lblText.m_cText.GetIdealWidth(nWidth), cExtent.m_nHeight);
        cExtent = m_cExtent;
        Resize(cExtent.m_nWidth, m_lblText.m_cText.GetIdealHeight(-1));
    }
}

// PC 0x0056EA50
void CPanelOneLabel::SetImage(const CResRef& cImage, int nWidth, int nHeight)
{
    m_lblText.m_cBorder.m_cParams.SetFillImage(cImage, FALSE);
    Resize(nWidth, nHeight);
}

// PC 0x0056EA80
void CPanelOneLabel::Move(int nLeft, int nTop, int nWidth, int nHeight)
{
    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nLeft = nLeft;
    cExtent.m_nTop = nTop;
    if (nWidth >= 0)
    {
        cExtent.m_nWidth = nWidth + ONELABEL_SHADOW_OFFSET;
    }
    if (nHeight >= 0)
    {
        cExtent.m_nHeight = nHeight + ONELABEL_SHADOW_OFFSET;
    }
    SetExtent(cExtent);
    cExtent.m_nHeight -= ONELABEL_SHADOW_OFFSET;
    cExtent.m_nWidth -= ONELABEL_SHADOW_OFFSET;
    cExtent.m_nLeft = 0;
    cExtent.m_nTop = 0;
    m_lblText.SetExtent(cExtent);
    cExtent.m_nLeft += ONELABEL_SHADOW_OFFSET;
    cExtent.m_nTop += ONELABEL_SHADOW_OFFSET;
    m_lblShadow.SetExtent(cExtent);
}
