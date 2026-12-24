#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "exotlktable.h"
#include "clientexoappinternal.h"
#include "twodimarray.h"
#include "swguiingamecharacter.h"

static inline void TraceScriptSelect();
// PC 0x006EA000  Xbox 0x00123D50
CSWGuiScriptSelect::CSWGuiScriptSelect(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    int nNameStrRef;
    int nDescriptionStrRef;
    int nAIState;

    m_nSelectedScript = 0;

#ifdef _XBOX
    StartLoadFromLayout("ScriptSelect");
#else
    {
        CResRef cLayout("ScriptSelect");
        StartLoadFromLayout(cLayout);
    }
#endif
    InitControl(m_lbxScripts, "LST_AIState", TRUE);
    InitControl(m_lbxDescription, "LB_DESC", TRUE);
    m_lbxDescription.m_nSelectSound = CSWGuiManager::GUISOUND_ENTERED_DEFAULT;
#ifdef _XBOX
    InitControl(m_lblAImg, "LBL_AImg", TRUE);
    InitControl(m_lblAccept, "LBL_Accept", TRUE);
    InitControl(m_lblBImg, "LBL_BImg", TRUE);
    InitControl(m_lblBack, "LBL_Back", TRUE);
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblRAnalog, "LBL_RANALOG", TRUE);
#else
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_btnBack, "BTN_Back", TRUE);
    InitControl(m_btnAccept, "BTN_Accept", TRUE);
#endif
    StopLoadFromLayout();

    CSWGuiLabel* pProtoLabel = (CSWGuiLabel*)m_lbxDescription.m_pProtoItem;
    m_lblDescription.Initialize(pProtoLabel->m_cExtent, pProtoLabel, 1.0f);

    CExoArrayList<CSWGuiControl*> aControls;
    CSWGuiButtonToggle* pProto = (CSWGuiButtonToggle*)m_lbxScripts.m_pProtoItem;
    C2DA* pScripts = new C2DA("aiscripts", FALSE);
    pScripts->Load2DArray();
    aControls.SetSize(pScripts->m_nNumRows);
    m_aScripts.SetSize(pScripts->m_nNumRows);
    for (int i = 0; i < pScripts->m_nNumRows; i++)
    {
        pScripts->GetINTEntry(i, "NAME_STRREF", &nNameStrRef);
        pScripts->GetINTEntry(i, "DESCRIPTION_STRREF",
                              &nDescriptionStrRef);
        pScripts->GetINTEntry(i, "AISTATE", &nAIState);
        aControls[i] = CreateOption(
            nNameStrRef, (PFNGUIEVENT)&CSWGuiScriptSelect::OnEnter, pProto);
        m_aScripts[i].m_nDescriptionStrRef = nDescriptionStrRef;
        m_aScripts[i].m_nAIState = nAIState;
    }
    delete pScripts;
    m_lbxScripts.AddControls(aControls, TRUE, FALSE, FALSE);

#ifndef _XBOX
    CSWGuiButton* pBack = &m_btnBack;
    pBack->m_bFocusable = 0;
    pBack->AddEvent(GUIEVENT_A_BUTTON, this,
                       (PFNGUIEVENT)&CSWGuiPanel::OnBButtonPressed);
    CSWGuiButton* pAccept = &m_btnAccept;
    pAccept->m_bFocusable = 0;
    pAccept->AddEvent(GUIEVENT_A_BUTTON, this,
                         (PFNGUIEVENT)&CSWGuiPanel::OnAButtonPressed);
#endif

    m_lbxScripts.SetSelectOnLeftClick(TRUE);
    SetActiveControl(&m_lbxScripts, FALSE);
}
// PC 0x006E9AC0  Xbox 0x00123C30
CSWGuiScriptSelect::~CSWGuiScriptSelect()
{
    m_lbxDescription.ClearItems();
}
// PC 0x006E9B90  Xbox 0x00123840
void CSWGuiScriptSelect::OnPanelAdded()
{
    TraceScriptSelect();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
    g_pAppManager->m_pClientExoApp->ShowTutorialWindow(TUTORIAL_ENTER_PARTY_SCRIPT_SCREEN, OBJECT_INVALID,
                                                       OBJECT_INVALID, 0);
}
// PC 0x006E9BC0  Xbox 0x00123860
void CSWGuiScriptSelect::HandleInputEvent(int nEvent, int nState)
{
    TraceScriptSelect();
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
        {
            OBJECT_ID oid = m_oidCreature;
            CSWGuiScriptCreature* pCreature =
                (CSWGuiScriptCreature*)g_pAppManager->m_pServerExoApp
                    ->GetCreatureByGameObjectID(oid);
            if (pCreature != NULL)
            {
                pCreature->m_pStats->m_nAIState =
                    m_aScripts.element[m_lbxScripts.GetSelectedControl()->m_nID]
                        .m_nAIState;
            }
#ifdef _XBOX
            else
            {
                EXOXBOXASSERT(0);
            }
#endif
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            SetModal(FALSE);
            break;
        }
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            SetModal(FALSE);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x006E9CA0  Xbox 0x00123A00
void CSWGuiScriptSelect::SetCreatureID(OBJECT_ID oidCreature)
{
    TraceScriptSelect();
    CSWGuiScriptCreature* pCreature =
        (CSWGuiScriptCreature*)g_pAppManager->m_pServerExoApp
            ->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        m_oidCreature = oidCreature;
        int nAIState = pCreature->m_pStats->m_nAIState;
        for (int i = 0; i < m_aScripts.num; i++)
        {
            CSWGuiButtonToggle* pToggle;
            if (nAIState == m_aScripts[i].m_nAIState)
            {
                m_lbxScripts.SetSelectedControl(i, FALSE);
                pToggle = m_lbxScripts.GetControl(i)->AsButtonToggle();
                pToggle->m_bIsSelected = 1;
            }
            else
            {
                pToggle = m_lbxScripts.GetControl(i)->AsButtonToggle();
                pToggle->m_bIsSelected = 0;
            }
        }
    }
    else
    {
        m_oidCreature = OBJECT_INVALID;
        EXOXBOXASSERT(0);
    }
}
// PC 0x006E9F10  Xbox 0x00123940
CSWGuiControl* CSWGuiScriptSelect::CreateOption(unsigned long nStrRef,
                                                PFNGUIEVENT pHandler,
                                                CSWGuiButtonToggle* pProto)
{
    CSWGuiExtent cExtent;
    cExtent.m_nHeight = 0;
    cExtent.m_nWidth = 0;
    cExtent.m_nTop = 0;
    cExtent.m_nLeft = 0;

    CSWGuiButtonToggle* pOption = new CSWGuiButtonToggle;
#ifdef _XBOX
    pOption->Initialize(cExtent, pProto);
#else
    pOption->Initialize(pProto->m_cExtent, pProto);
#endif
    pOption->m_cText.m_cParams.SetStrRef(nStrRef);
    cExtent.m_nHeight = pProto->GetIdealHeight();
    pOption->SetExtent(cExtent);
    pOption->AddEvent(GUIEVENT_MOUSE_ENTER, this, pHandler);
#ifndef _XBOX
    pOption->AddEvent(GUIEVENT_A_BUTTON, this,
                      (PFNGUIEVENT)&CSWGuiScriptSelect::OnScriptSelected);
#endif
    return pOption;
}
// PC 0x006E9FE0  Xbox 0x00123D30
void CSWGuiScriptSelect::OnEnter(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        SetDescription(
            m_aScripts[pControl->m_nID].m_nDescriptionStrRef);
    }
}
// PC 0x006E9D50  Xbox 0x00123AB0
void CSWGuiScriptSelect::SetDescription(unsigned long nStrRef)
{
    TraceScriptSelect();
    STR_RES strRes;

    g_pTlkTable->Fetch(nStrRef, strRes);
    m_lblDescription.m_cText.m_cParams.SetText(strRes.m_sString);
    m_lbxDescription.ClearItems();
    CSWGuiExtent cExtent = m_lblDescription.m_cExtent;
    if (strRes.m_sString.GetLength() > 0)
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetIdealHeight();
    }
    else
    {
        cExtent.m_nHeight = m_lblDescription.m_cText.GetFontHeight();
    }
    m_lblDescription.SetExtent(cExtent);
    CSWGuiControl* pControl = &m_lblDescription;
    m_lbxDescription.AddControls(&pControl, 1, FALSE, FALSE, FALSE);
    m_lbxDescription.SetSelectedControl(&m_lblDescription, FALSE);
}
// PC 0x006E9E70
void CSWGuiScriptSelect::OnScriptSelected(CSWGuiControl* pControl)
{
    TraceScriptSelect();
    CSWGuiScriptCreature* pCreature =
        (CSWGuiScriptCreature*)g_pAppManager->m_pServerExoApp
            ->GetCreatureByGameObjectID(m_oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_pStats->m_nAIState =
            m_aScripts.element[m_lbxScripts.GetSelectedControl()->m_nID]
                .m_nAIState;
    }
    m_pManager->PopModalPanel();
    m_bDeferredRemoval = 0;
    if (m_nExitState != EXITSTATE_DELETE)
    {
        m_nExitState = EXITSTATE_REMOVE;
    }
}

static inline void TraceScriptSelect()
{
}
