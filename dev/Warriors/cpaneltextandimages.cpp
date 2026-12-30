///////////////////////////////////////////////////////////////////////////////
//  cpaneltextandimages.cpp
//
//  A panel with a text and the images of the buttons it names.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurrenderdx.h"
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
    m_lblImage1.SetVisible(FALSE);
    m_lblImage2.SetVisible(FALSE);
}

void CPanelTextAndImages::SetImage1(CResRef cImage, BOOL bResize)
{
    m_lblImage1.SetVisible(TRUE);
    m_lblImage1.m_cBorder.GetParams().SetFillImage(cImage, FALSE);
    m_bTextSet = TRUE;
    if (bResize)
    {
        MakeHeightOptimal();
    }
}

void CPanelTextAndImages::SetImage2(CResRef cImage, BOOL bResize)
{
    m_lblImage2.SetVisible(TRUE);
    m_lblImage2.m_cBorder.GetParams().SetFillImage(cImage, FALSE);
    m_bTextSet = TRUE;
    if (bResize)
    {
        MakeHeightOptimal();
    }
}

// PC 0x0058B120
void CPanelTextAndImages::SetText(CExoString sText, BOOL bResize)
{
    m_lblText.m_cText.m_cParams.SetText(sText);
    m_bTextSet = TRUE;
    if (bResize)
    {
        MakeHeightOptimal();
    }
}

void CPanelTextAndImages::SetText(STRREF nStrRef)
{
    m_lblText.m_cText.m_cParams.SetStrRef(nStrRef);
    m_bTextSet = TRUE;
}

void CPanelTextAndImages::OnA(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_TEXT_AND_IMAGES);
}

void CPanelTextAndImages::Reorganize()
{
    CGuiExtent cExtent = m_cExtent;
    CGuiExtent cTextExtent = m_lblText.m_cExtent;
    CGuiExtent cPromptExtent = m_lblPrompt.m_cExtent;
    int nRight = cExtent.m_nWidth - cTextExtent.m_nLeft - cTextExtent.m_nWidth;
    int nBottom = cExtent.m_nHeight - cTextExtent.m_nTop - cTextExtent.m_nHeight;
    int nPrompt = cPromptExtent.m_nTop - cTextExtent.m_nTop - cTextExtent.m_nHeight;

    int nLines = 1;
    int nWidth = m_lblText.m_cText.GetIdealWidth(nLines);
    while (nWidth > 2 * g_nScreenWidth / 3)
    {
        nLines++;
        nWidth = m_lblText.m_cText.GetIdealWidth(nLines);
    }
    cTextExtent.m_nWidth = nWidth;
    m_lblText.SetExtent(cTextExtent);
    cTextExtent.m_nHeight = m_lblText.m_cText.GetIdealHeight();
    cTextExtent.m_nWidth = nWidth;

    cExtent.m_nHeight = cTextExtent.m_nTop + cTextExtent.m_nHeight + nBottom;
    cExtent.m_nWidth = cTextExtent.m_nLeft + cTextExtent.m_nWidth + nRight;
    cPromptExtent.m_nTop = cTextExtent.m_nTop + cTextExtent.m_nHeight + nPrompt;
    cPromptExtent.m_nLeft = (cExtent.m_nWidth >> 1) - (cPromptExtent.m_nWidth >> 1);
    cExtent.m_nTop = GUI_SCREEN_HEIGHT / 2 - (cExtent.m_nHeight >> 1);
    cExtent.m_nLeft = GUI_SCREEN_WIDTH / 2 - (cExtent.m_nWidth >> 1);
    SetExtent(cExtent);
    m_lblText.SetExtent(cTextExtent);
    m_lblPrompt.SetExtent(cPromptExtent);
}

// PC 0x0058AEB0
int CPanelTextAndImages::GetOptimalHeight()
{
    CGuiBorder* pBackground = m_pBackground;
    int nBorders = 2 * pBackground->GetParams().GetBorderDim();
    int nImages = 0;
    if (m_lblImage1.GetVisible())
    {
        nImages = m_lblImage1.m_cExtent.m_nHeight;
    }
    if (m_lblImage2.GetVisible())
    {
        nImages += m_lblImage2.m_cExtent.m_nHeight;
    }
    int nText = m_lblText.m_cText.GetIdealHeight();
    if (nImages > nText)
    {
        return nImages + nBorders;
    }
    return nText + nBorders;
}

// PC 0x0058AF10
void CPanelTextAndImages::MakeHeightOptimal()
{
    int nHeight = GetOptimalHeight();
    CGuiExtent cExtent = m_cExtent;
    int nBottom;
    if (m_pManager->AsWarriorsManager()->GetCurrentSelectedObject())
    {
        int nPanelTop = m_pManager->AsWarriorsManager()->GetCurrentSelectedObject()->m_cExtent.m_nTop;
        nBottom = min(GUI_SCREEN_HEIGHT, nPanelTop);
    }
    else if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector())
    {
        int nPanelTop = m_pManager->AsWarriorsManager()->GetCurrentSelectedObject()->m_cExtent.m_nTop;
        nBottom = min(GUI_SCREEN_HEIGHT, nPanelTop);
    }
    else
    {
        nBottom = cExtent.m_nHeight + cExtent.m_nTop;
    }
    cExtent.m_nTop = nBottom - nHeight;
    cExtent.m_nHeight = nHeight;
    SetExtent(cExtent);

    int nTop = m_pBackground->GetBorderDim();
    if (m_lblImage1.GetVisible())
    {
        CGuiExtent cImageExtent = m_lblImage1.m_cExtent;
        cImageExtent.m_nTop = nTop;
        m_lblImage1.SetExtent(cImageExtent);
        nTop += cImageExtent.m_nHeight;
    }
    if (m_lblImage2.GetVisible())
    {
        CGuiExtent cImageExtent = m_lblImage2.m_cExtent;
        cImageExtent.m_nTop = nTop;
        m_lblImage2.SetExtent(cImageExtent);
    }
    CGuiExtent cTextExtent = m_lblText.m_cExtent;
    cTextExtent.m_nHeight = cExtent.m_nHeight - 2 * m_pBackground->GetBorderDim();
    m_lblText.SetExtent(cTextExtent);
}
