#include "swguiDebugLoadModule.h"

#include "appmanager.h"
#include "clientexoapp.h"
#include "guiingame.h"
#include "serverexoapp.h"
#include "exotlktable.h"
#include "swmain.h"

static inline void TraceLoadModuleInput();
static inline void TraceLoadModuleMenu();
#define SWGUIDEBUGLOADMODULE_TRACE() TraceLoadModuleInput()
// PC 0x006CF890  Xbox 0x000F6E80
CSWGuiControl* CSWGuiLoadModuleDebugMenu::CreateOption(
    const CExoString& sText, PFNGUIEVENT pHandler, CSWGuiButton* pPrototype)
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
    pButton->AddEvent(GUIEVENT_START_BUTTON, this, pHandler);
    pButton->AddEvent(GUIEVENT_A_BUTTON, this, pHandler);
    return pButton;
}
// PC 0x006CF9A0  Xbox 0x000F6CD0
void CSWGuiLoadModuleDebugMenu::Back()
{
    TraceLoadModuleMenu();
    g_pAppManager->m_pClientExoApp->GetInGameGui()
        ->HideLoadModuleDebugMenu();
    g_pAppManager->m_pClientExoApp->GetInGameGui()
        ->ShowDebugMenu();
}
// PC 0x006CF9D0  Xbox 0x000F6D00
void CSWGuiLoadModuleDebugMenu::OnModulePicked(CSWGuiControl* pControl)
{
    TraceLoadModuleMenu();
    if (pControl->m_bSelected)
    {
        g_pAppManager->m_pClientExoApp->GetInGameGui()
            ->HideLoadModuleDebugMenu();
        CExoString sModule(
            ((CSWGuiButton*)pControl)->m_cText.m_cParams.m_sText);
        CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
        pServer->SetMoveToModuleString(sModule);
        g_pAppManager->m_pServerExoApp->SetMoveToModulePending(TRUE);
    }
}
// PC 0x006CFA70  Xbox 0x000F6F80
CSWGuiLoadModuleDebugMenu::CSWGuiLoadModuleDebugMenu(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_nSelection = 0;
    StartLoadFromLayout("debug");
    InitControl(m_lbOptions, "LB_OPTIONS", TRUE);
    InitControl(m_lblBuild, "LBL_BUILD", TRUE);
    StopLoadFromLayout();
    CExoString sBuild = CExoString("Build: ") + g_sBuildNumber;
    m_lblBuild.m_cText.m_cParams.SetText(sBuild);

    CExoArrayList<CSWGuiControl*> aControls;
    CSWGuiControl* pProto = m_lbOptions.m_pProtoItem;
    CExoString sModule;
    CExoString sRim;
    CExoString sMod;
    CExoArrayList<CExoString> aRims;
    CExoArrayList<CExoString> aModules;
    CExoArrayList<CExoString> aUnusedRims;
    CExoArrayList<CExoString> aUnusedModules;
    int nRim = 0;
    int nModule = 0;
    CExoString sModulePath;
    g_pExoBase->GetDirectoryList(&aModules, "MODULES:", RESTYPE_MOD, FALSE, 1);
    g_pExoBase->GetDirectoryList(&aRims, "MODULES:", RESTYPE_RIM, FALSE, 1);
    CExoString sAlias;
    for (int i = 1; i < CTlkTable::NUM_CONTENT_PKGS; i++)
    {
        sAlias.Format("live%d", i);
        if (g_pExoBase->m_pcExoAliasList->GetAliasPath(sAlias).GetLength() > 0)
        {
            sAlias = sAlias + ":modules";
            g_pExoBase->GetDirectoryList(&aModules, sAlias, RESTYPE_MOD, FALSE, 1);
            g_pExoBase->GetDirectoryList(&aRims, sAlias, RESTYPE_RIM, FALSE, 1);
        }
    }
    int nRims = aRims.num;
    int nModules = aModules.num;
    while (nRim < nRims || nModule < nModules)
    {
        if (nRim >= nRims)
        {
            sRim = CExoString("zzzzzzzz.zzz");
        }
        else
        {
            sRim = aRims.element[nRim];
            int nFound = sRim.Find(CExoString("_s.rim"));
            if (nFound != -1)
            {
                nRim++;
                continue;
            }
        }
        if (nModule >= nModules)
        {
            sMod = CExoString("zzzzzzzz.zzz");
        }
        else
        {
            sMod = aModules.element[nModule];
            int nFound = sMod.Find(CExoString("_s.rim"));
            if (nFound != -1)
            {
                nRim++;
                continue;
            }
        }
        sRim = sRim.SubString(0, sRim.GetLength() - 4);
        sMod = sMod.SubString(0, sMod.GetLength() - 4);
        if (sRim.LowerCase() <= sMod.LowerCase())
        {
            sModule = sRim;
            nRim++;
            if (sRim == sMod)
            {
                nModule++;
            }
        }
        else
        {
            sModule = sMod;
            nModule++;
        }
        CSWGuiControl* pOption = CreateOption(sModule,
                                             (PFNGUIEVENT)OnModulePicked,
                                             (CSWGuiButton*)pProto);
        aControls.Add(pOption);
    }
    CSWGuiListBox* pList = &m_lbOptions;
    pList->AddControls(aControls, TRUE, FALSE, FALSE);
    pList->m_bLooping = 1;
    SetActiveControl(pList, FALSE);
    CenterPanel();
}
// PC 0x006D02C0  Xbox 0x000F6DA0
void CSWGuiLoadModuleDebugMenu::HandleInputEvent(int nEvent, int nState)
{
    SWGUIDEBUGLOADMODULE_TRACE();
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_LEFT_STICK_UP:
        {
            int nSelection = m_nSelection;
            if (nSelection > 0)
            {
                m_nSelection = nSelection - 1;
            }
            else if (nSelection == 0)
            {
                m_nSelection = m_nNumOptions - 1;
            }
            if (m_pManager != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
            break;
        }

        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_LEFT_STICK_DOWN:
        {
            int nSelection = m_nSelection;
            int nOptions = m_nNumOptions;
            if (nSelection < nOptions)
            {
                m_nSelection = nSelection + 1;
            }
            else if (nSelection == nOptions - 1)
            {
                m_nSelection = 0;
            }
            if (m_pManager != NULL)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
            break;
        }

        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            Back();
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}

static inline void TraceLoadModuleInput()
{
    TraceLoadModuleMenu();
}

static inline void TraceLoadModuleMenu()
{
}
