///////////////////////////////////////////////////////////////////////////////
//  cguistance.cpp
//
//  The choices for one style, a small list beside the page of the styles.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cguistance.h"
#include "cguimessagebox.h"
#include "cpanelpcstyles.h"
#include "cpanelstyleinfo.h"
#include "cpanelstylelevelup.h"
#include "cappbase.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "crules.h"

// The texts of the list
#define STRREF_STYLE_CHOICE_MAP         6172
#define STRREF_STYLE_CHOICE_LEVEL_UP    71774
#define STRREF_STYLE_CHOICE_INFO        6170

// Shown for a style that takes no points
#define STRREF_STYLE_NO_LEVEL_UP        17187

#define STYLE_CHOICES_ROW_HEIGHT        25

// The panel ends above the legend of the page
#define STYLE_CHOICES_BOTTOM            400

CPanelStyleChoices::CPanelStyleChoices(CManagerWarriors* pManager, CStyleDescriptorSimple* pStyle, unsigned char nIndex, unsigned long nLeft, unsigned long nTop)
    : CGuiPanel(pManager)
{
    CGuiExtent cExtent;
    m_pStyle = pStyle;
    m_nIndex = nIndex;

    StartLoadFromLayout("stancechoices");
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelStyleChoices::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelStyleChoices::OnBackButton);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleChoices::OnActionButton);
    InitControl(m_lbChoices, "lsChoices", TRUE);
    InitControl(m_lblButtonA, "LabelButtonA", TRUE);
    InitControl(m_lblButtonAText, "LabelButtonAText", TRUE);
    InitControl(m_lblButtonB, "LabelButtonB", TRUE);
    InitControl(m_lblButtonBText, "LabelButtonBText", TRUE);
    StopLoadFromLayout();
    SetActiveControl(&m_lbChoices, FALSE);

    CExoArrayList<CGuiControl*> lChoices;
    lChoices.SetSize(NUM_STYLE_CHOICES);
    cExtent = m_lbChoices.m_cItemExtent;
    CGuiButton* pProto = (CGuiButton*)m_lbChoices.GetProtoItem();

    CGuiButton* pButton = new CGuiButton();
    pButton->Initialize(cExtent, pProto);
    pButton->m_cText.m_cParams.SetStrRef(STRREF_STYLE_CHOICE_MAP);
    cExtent.m_nHeight = STYLE_CHOICES_ROW_HEIGHT;
    pButton->SetExtent(cExtent);
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyleChoices::OnControlSelect);
    lChoices[STYLE_CHOICE_MAP] = pButton;

    pButton = new CGuiButton();
    pButton->Initialize(cExtent, pProto);
    pButton->m_cText.m_cParams.SetStrRef(STRREF_STYLE_CHOICE_LEVEL_UP);
    cExtent.m_nHeight = STYLE_CHOICES_ROW_HEIGHT;
    pButton->SetExtent(cExtent);
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyleChoices::OnControlSelect);
    int nType = 0;
    CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(m_pStyle->m_nStyle);
    if (pGroup)
    {
        nType = pGroup->GetType();
    }
    BOOL bLevelUp;
    if (!g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES)->GetINTEntry(nType, STYLETYPES_COLUMN_LEVELUP, &bLevelUp) || !bLevelUp || Kiosk)
    {
        pButton->m_cText.m_cParams.SetColor(Vector(0.5f, 0.5f, 0.5f));
    }
    lChoices[STYLE_CHOICE_LEVEL_UP] = pButton;

    pButton = new CGuiButton();
    pButton->Initialize(cExtent, pProto);
    pButton->m_cText.m_cParams.SetStrRef(STRREF_STYLE_CHOICE_INFO);
    cExtent.m_nHeight = STYLE_CHOICES_ROW_HEIGHT;
    pButton->SetExtent(cExtent);
    pButton->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyleChoices::OnControlSelect);
    lChoices[STYLE_CHOICE_INFO] = pButton;
    if (Kiosk)
    {
        pButton->m_cText.m_cParams.SetColor(Vector(0.5f, 0.5f, 0.5f));
    }

    m_lbChoices.AddControls(lChoices, TRUE, FALSE, FALSE, TRUE);
    m_lbChoices.SetSelectedControl(STYLE_CHOICE_MAP, FALSE);

    cExtent = m_cExtent;
    cExtent.m_nLeft = nLeft;
    cExtent.m_nTop = nTop;
    if (cExtent.m_nTop + cExtent.m_nHeight >= STYLE_CHOICES_BOTTOM)
    {
        cExtent.m_nTop = STYLE_CHOICES_BOTTOM - cExtent.m_nHeight;
    }
    SetExtent(cExtent);
}

void CPanelStyleChoices::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->HideStyleInfoPanel();
    }
}

void CPanelStyleChoices::OnActionButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        switch (m_lbChoices.GetSelectedItem())
        {
        case STYLE_CHOICE_LEVEL_UP:
            if (!Kiosk)
            {
                int nType = 0;
                CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(m_pStyle->m_nStyle);
                if (pGroup)
                {
                    nType = pGroup->GetType();
                }
                BOOL bLevelUp;
                if (g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES)->GetINTEntry(nType, STYLETYPES_COLUMN_LEVELUP, &bLevelUp) && bLevelUp)
                {
                    g_pAppBase->GetGuiManager()->NewStyleLevelUp(m_pStyle);
                }
                else
                {
                    DisplayErrorMessage(STRREF_STYLE_NO_LEVEL_UP);
                }
            }
            break;
        case STYLE_CHOICE_MAP:
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_PC_STYLE_MAP, 0);
            break;
        case STYLE_CHOICE_INFO:
            if (!Kiosk)
            {
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_STYLE_INFO, 0);
                ((CPanelStyleInfo*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_STYLE_INFO))->SetStyle(m_pStyle->m_nStyle);
            }
            break;
        }
    }
}

void CPanelStyleChoices::OnControlSelect(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        pControl->AsButton();
    }
}

void CPanelStyleChoices::DisplayErrorMessage(unsigned long nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirmation = g_pAppBase->GetGuiManager()->GetConfirmation();
    pConfirmation->SetTextLabel(nStrRef);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleChoices::OnErrorMessageConfirmation);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelStyleChoices::OnErrorMessageConfirmation);
    pConfirmation->HideCancelButton(TRUE);
}

void CPanelStyleChoices::OnErrorMessageConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}
