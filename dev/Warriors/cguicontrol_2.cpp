///////////////////////////////////////////////////////////////////////////////
//  cguicontrol_2.cpp
//
//  The button with an icon before its text.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguicontrol.h"

// PC 0x00525A20
CGuiIconTextButton::CGuiIconTextButton()
{
    m_bFixedIconSize = FALSE;
}

// PC 0x00525960
CGuiIconTextButton::~CGuiIconTextButton()
{
}

// PC 0x005254B0
void CGuiIconTextButton::Initialize(CGuiText& cText, CGuiBorder& cBorder, CGuiBorder& cHilite, int nWidth, int nHeight, BOOL bPulsing)
{
    m_cText.m_cParams = cText.m_cParams;
    m_cBorder.m_cParams = cBorder.m_cParams;
    m_cHilite.m_cParams = cHilite.m_cParams;
    m_cHilite.m_cParams.SetPulsingAlpha(bPulsing, TRUE, FALSE);
    m_cIcon.m_cParams = CGuiBorderParams("", "", "", GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
    CGuiBorderParams& cIconHilite = m_cIconHilite.m_cParams;
    cIconHilite = CGuiBorderParams("", "", "", GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0);
    cIconHilite.SetPulsingAlpha(bPulsing, FALSE, TRUE);
    SetExtent(CGuiExtent(0, 0, nWidth, nHeight));
}

// PC 0x00525650
void CGuiIconTextButton::InitializeIcon(CExoString sIcon, CExoString sIconHilite, BOOL bPulsing)
{
    m_cIcon.SetFillImage(sIcon);
    m_cIconHilite.SetFillImage(sIconHilite);
    m_cIconHilite.m_cParams.SetPulsingAlpha(bPulsing, FALSE, TRUE);
}

// PC 0x00525700
void CGuiIconTextButton::InitializeIcon(CResRef cIconImage, CResRef cIconHilite, CResRef cIcon, BOOL bPulsing, int nFillMode)
{
    m_cIconImage.m_cParams.SetFillMode(nFillMode);
    m_cIcon.m_cParams.SetFillMode(nFillMode);
    m_cIconHilite.m_cParams.SetFillMode(nFillMode);
    m_cIconImage.SetFillImage(cIconImage);
    m_cIconHilite.SetFillImage(cIconHilite);
    m_cIcon.SetFillImage(cIcon);
    m_cIconHilite.m_cParams.SetPulsingAlpha(bPulsing, FALSE, TRUE);
}

// PC 0x00525790
void CGuiIconTextButton::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    CGuiExtent cPart(m_cExtent.m_nLeft, m_cExtent.m_nTop, m_cExtent.m_nHeight, m_cExtent.m_nHeight);
    if (m_bFixedIconSize)
    {
        cPart.m_nWidth = m_cIcon.m_cExtent.m_nWidth;
        cPart.m_nHeight = m_cIcon.m_cExtent.m_nHeight;
    }
    m_cIcon.SetExtent(cPart);
    m_cIconHilite.SetExtent(cPart);
    m_cIconImage.SetExtent(cPart);
    cPart.m_nHeight = m_cExtent.m_nHeight;
    cPart.m_nLeft += cPart.m_nWidth;
    cPart.m_nWidth = m_cExtent.m_nWidth - cPart.m_nWidth;
    m_cBorder.SetExtent(cPart);
    m_cHilite.SetExtent(cPart);
    m_cText.SetExtent(CGuiExtent::Intersection(m_cBorder.GetInnerExtent(), m_cHilite.GetInnerExtent()));
}

// PC 0x005258B0
void CGuiIconTextButton::Draw(float fElapsed)
{
    if (m_bActive)
    {
        m_cHilite.Draw(fElapsed);
        m_cIcon.Draw(fElapsed);
        m_cIconImage.Draw(fElapsed);
        m_cIconHilite.Draw(fElapsed);
    }
    else
    {
        m_cBorder.Draw(fElapsed);
        m_cIcon.Draw(fElapsed);
        m_cIconImage.Draw(fElapsed);
    }
    m_cText.Draw(fElapsed);
}

// Halves the icon and text colours, or doubles them back
void CGuiIconTextButton::SetDimmed(BOOL bDimmed)
{
    float fFactor = bDimmed ? 0.5f : 2.0f;
    m_cIconImage.m_cParams.SetAlpha(m_cIconImage.m_cParams.m_fHilightAlpha * fFactor);
    m_cIconImage.m_cParams.SetColor(m_cIconImage.m_cParams.m_vColor * fFactor);
    m_cText.m_cParams.SetColor(m_cText.m_cParams.m_vColor * fFactor);
    m_cText.m_cParams.m_fAlpha *= fFactor;
}

BOOL CGuiIconTextButton::IsDimmed()
{
    return m_cIconImage.m_cParams.m_fHilightAlpha <= 0.5001f;
}
