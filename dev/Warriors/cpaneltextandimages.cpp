///////////////////////////////////////////////////////////////////////////////
//  cpaneltextandimages.cpp
//
//  A panel with a text and the images of the buttons it names.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cpaneltextandimages.h"
#include "cguimanager.h"

// PC 0x0058AD50
CPanelTextAndImages::CPanelTextAndImages(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bTextSet = FALSE;
    StartLoadFromLayout("lti_texttwoimage");
    InitControl(m_lblImage1, "lImage1", TRUE);
    InitControl(m_lblImage2, "lImage2", TRUE);
    InitControl(m_lblText, "lText", TRUE);
    StopLoadFromLayout();
    m_lblImage1.SetEnabledFlag(FALSE);
    m_lblImage2.SetEnabledFlag(FALSE);
}

// PC 0x0058AF10
void CPanelTextAndImages::MakeHeightOptimal()
{
    int nHeight = GetOptimalHeight();
    CGuiExtent cExtent = m_cExtent;
    int nBottom;
    if (m_pManager->AsWarriorsManager()->m_pPanel100)
    {
        nBottom = m_pManager->AsWarriorsManager()->m_pPanel100->m_cExtent.m_nTop;
        if (nBottom > GUI_SCREEN_HEIGHT)
        {
            nBottom = GUI_SCREEN_HEIGHT;
        }
    }
    else if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector())
    {
        nBottom = m_pManager->AsWarriorsManager()->m_pPanel100->m_cExtent.m_nTop;
        if (nBottom > GUI_SCREEN_HEIGHT)
        {
            nBottom = GUI_SCREEN_HEIGHT;
        }
    }
    else
    {
        nBottom = cExtent.m_nTop + cExtent.m_nHeight;
    }
    cExtent.m_nTop = nBottom - nHeight;
    cExtent.m_nHeight = nHeight;
    SetExtent(cExtent);

    int nTop = m_pBackground->GetParams().GetBorderDim();
    if (m_lblImage1.m_bEnabled)
    {
        CGuiExtent cImageExtent = m_lblImage1.m_cExtent;
        cImageExtent.m_nTop = nTop;
        m_lblImage1.SetExtent(cImageExtent);
        nTop += cImageExtent.m_nHeight;
    }
    if (m_lblImage2.m_bEnabled)
    {
        CGuiExtent cImageExtent = m_lblImage2.m_cExtent;
        cImageExtent.m_nTop = nTop;
        m_lblImage2.SetExtent(cImageExtent);
    }
    CGuiExtent cTextExtent = m_lblText.m_cExtent;
    cTextExtent.m_nHeight = cExtent.m_nHeight - 2 * m_pBackground->GetParams().GetBorderDim();
    m_lblText.SetExtent(cTextExtent);
}

// PC 0x0058B120
void CPanelTextAndImages::SetText(CExoString sText, int bResize)
{
    m_lblText.m_cText.m_cParams.SetText(sText);
    m_bTextSet = TRUE;
    if (bResize)
    {
        MakeHeightOptimal();
    }
}

// PC 0x0058AEB0
int CPanelTextAndImages::GetOptimalHeight()
{
    int nBorders = 2 * m_pBackground->GetParams().GetBorderDim();
    int nImages = 0;
    if (m_lblImage1.m_bEnabled)
    {
        nImages = m_lblImage1.m_cExtent.m_nHeight;
    }
    if (m_lblImage2.m_bEnabled)
    {
        nImages += m_lblImage2.m_cExtent.m_nHeight;
    }
    int nText = m_lblText.m_cText.GetIdealHeight(-1);
    if (nImages > nText)
    {
        return nImages + nBorders;
    }
    return nText + nBorders;
}
