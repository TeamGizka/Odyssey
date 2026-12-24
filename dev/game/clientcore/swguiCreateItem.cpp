#include "swguiCreateItem.h"

#include "appmanager.h"
#include "clientexoapp.h"
#include "exoresman.h"
#include "guiingame.h"
#include "nwitem.h"
#include "nwrules.h"
#include "twodimarray.h"
#include "swmain.h"

static inline void TraceCreateItemMenu();
// PC 0x006D03A0  Xbox 0x000F77D0
void CSWGuiCreateItemMenu::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_LEFT_STICK_UP:
            if (m_nSelectedSubType > 0)
            {
                m_nSelectedSubType--;
            }
            else if (m_nSelectedSubType == 0)
            {
                m_nSelectedSubType = g_pRules->m_pBaseItemArray->m_nNumBaseItems;
            }
            if (m_pManager != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
            break;

        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_DOWN:
        {
            int nBaseItems = g_pRules->m_pBaseItemArray->m_nNumBaseItems;
            int nSelection = m_nSelectedSubType;
            if (nSelection < nBaseItems)
            {
                m_nSelectedSubType = nSelection + 1;
            }
            else if (nSelection == nBaseItems)
            {
                m_nSelectedSubType = 0;
            }
            if (m_pManager != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
            break;
        }

        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            g_pAppManager->m_pClientExoApp->GetInGameGui()->HideItemCreateMenu();
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006D0490  Xbox 0x000F7950
CSWGuiButton* CSWGuiCreateItemMenu::CreateOption(const CExoString& sText,
                                                 CSWGuiHandler pHandler,
                                                 CSWGuiButton* pPrototype)
{
    CSWGuiExtent cExtent;
    CSWGuiButton* pButton;
    CSWGuiBorderParams* pBorder;
    CSWGuiBorderParams* pHilite;
    int nBorderDim;
    int nMaxDim;

    cExtent.m_nHeight = 0;
    cExtent.m_nWidth = 0;
    cExtent.m_nTop = 0;
    cExtent.m_nLeft = 0;
    pButton = new CSWGuiButton();
    pButton->Initialize(cExtent, pPrototype);
    pButton->m_cText.m_cParams.SetText(sText);
    pHilite = &pButton->m_cHilite.m_cParams;
    pBorder = &pButton->m_cBorder.m_cParams;
    nBorderDim = pBorder->GetBorderDim();
    if (pHilite->GetBorderDim() > nBorderDim)
    {
        nMaxDim = pHilite->GetBorderDim();
    }
    else
    {
        nMaxDim = pBorder->GetBorderDim();
    }
    cExtent.m_nHeight = pButton->m_cText.GetIdealHeight() + 2 * nMaxDim;
    pButton->SetExtent(cExtent);
    pButton->AddEvent(GUIEVENT_A_BUTTON, this, pHandler);
    pButton->AddEvent(GUIEVENT_START_BUTTON, this, pHandler);
    return pButton;
}
// PC 0x006D05A0
void CSWGuiCreateItemMenu::Back(CSWGuiControl* pControl)
{
    TraceCreateItemMenu();
    if (pControl->m_bSelected)
    {
        g_pAppManager->m_pClientExoApp->GetInGameGui()->HideItemCreateMenu();
        g_pAppManager->m_pClientExoApp->GetInGameGui()->ShowDebugMenu();
    }
}
// PC 0x006D05E0
void CSWGuiCreateItemMenu::ItemSubTypeMenu(CSWGuiControl* pControl)
{
    TraceCreateItemMenu();
    unsigned long nSubType;

    if (pControl->m_bSelected)
    {
        g_pAppManager->m_pClientExoApp->GetInGameGui()->HideItemCreateMenu();
        nSubType = pControl->m_nID - 1;
        g_pAppManager->m_pClientExoApp->GetInGameGui()->ShowSubItemCreateMenu(
            nSubType);
    }
}
// PC 0x006D0620  Xbox 0x000F7A50
CSWGuiCreateItemMenu::CSWGuiCreateItemMenu(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager), m_nSelectedSubType(0)
{
    CSWGuiControl* pPrototype;
    int nBaseItems;
    int i;

    StartLoadFromLayout("debug");
    InitControl(m_lbOptions, "LB_OPTIONS", TRUE);
    InitControl(m_lblBuild, "LBL_BUILD", TRUE);
    StopLoadFromLayout();

    CExoString sBuildText = CExoString("Build: ") + g_sBuildNumber;
    m_lblBuild.m_cText.m_cParams.SetText(sBuildText);

    CExoArrayList<CSWGuiControl*> aControls;
    pPrototype = m_lbOptions.m_pProtoItem;
    nBaseItems = g_pRules->m_pBaseItemArray->m_nNumBaseItems;
    aControls.SetSize(nBaseItems + 1);

    {
        CExoString sBack("Back");
        CSWGuiControl** ppOption = &aControls.element[0];
        *ppOption = CreateOption(
            sBack, (CSWGuiHandler)&CSWGuiCreateItemMenu::Back,
            (CSWGuiButton*)pPrototype);
    }

    for (i = 1; i <= nBaseItems; i++)
    {
        CExoString sText;

        if (g_pRules->m_pBaseItemArray->GetBaseItem(i - 1)->m_nName != 0)
        {
            sText = g_pRules->m_pBaseItemArray->GetBaseItem(i - 1)->GetNameText();
        }
        else
        {
            C2DA* pBaseItems = new C2DA("BASEITEMS", FALSE);
#ifdef _XBOX
            EXOXBOXASSERT(pBaseItems->Load2DArray());
#else
            pBaseItems->Load2DArray();
#endif
            CExoString sLabel;
            pBaseItems->GetCExoStringEntry(i - 1, "Label", &sLabel);
            sText.Format("No StrRef: %s", sLabel);
            delete pBaseItems;
        }
        CSWGuiControl** ppOption = &aControls.element[i];
        *ppOption = CreateOption(
            sText, (CSWGuiHandler)&CSWGuiCreateItemMenu::ItemSubTypeMenu,
            (CSWGuiButton*)pPrototype);
    }

    CSWGuiListBox* pListBox = &m_lbOptions;
    pListBox->AddControls(aControls, TRUE, FALSE, FALSE);
    pListBox->m_bLooping = 1;
    SetActiveControl(pListBox, FALSE);
    CenterPanel();
}

static inline void TraceCreateItemMenu()
{
}
