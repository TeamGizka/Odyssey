///////////////////////////////////////////////////////////////////////////////
//  cpanelmaster.cpp
//
//  The panel that starts a Jade Master game from a finished game.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exotlktable.h"
#include "resgff.h"
#include "Lti/RenderSystem.h"
#include "cpanelmaster.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelload.h"
#include "cpanelloadingscreen.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "crebootinfo.h"

// The part of the character select panel this unit uses.
class CPanelCharacterSelect : public CGuiPanel
{
public:
    void SetToPlayer(int nPlayer);
    void SetToPlayerIndex(int nAppearance, int bForce);

    CAurObject* m_pModel;                   // +212
    int m_nCurrentPlayer;                   // +216
};

void SortSaves(CExoArrayList<CGuiControl*>& lSaves, int bSkipFirst, int bAscending);

#define STRREF_HELP_ACCEPT          130256
#define STRREF_HELP_CANCEL          130257
#define STRREF_HELP_STYLES          130258
#define STRREF_MASTER_DAMAGED       130277
#define STRREF_ALIGNMENT_GOOD       130278
#define STRREF_ALIGNMENT_EVIL       130279
#define STRREF_ALIGNMENT_NEUTRAL    130280
#define STRREF_SILVER               130281
#define STRREF_MASTER_CONFIRM       130662

// The alignment stat runs from evil to good around the neutral value.
#define ALIGNMENT_EVIL              25
#define ALIGNMENT_NEUTRAL           127
#define ALIGNMENT_GOOD              230
#define ALIGNMENT_PER_EVIL_POINT    0.0098039219f
#define ALIGNMENT_PER_GOOD_POINT    0.009708738f

#define MASTER_LOAD_STEPS           30
#define MASTER_LOADING_SCREEN_SET   667

// PC 0x00568FF0
CPanelMaster::CPanelMaster(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_master");
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_lblInstructions, "lInstructions", TRUE);
    InitControl(m_lbGames, "lbGames", TRUE);
    InitControl(m_btnAccept, "bAccept", TRUE);
    InitControl(m_btnCancel, "bCancel", TRUE);
    InitControl(m_btnStyles, "bStyles", TRUE);
    InitControl(m_lblBody, "lBody", TRUE);
    InitControl(m_lblHealth, "lHealth", TRUE);
    InitControl(m_lblSpirit, "lSpirit", TRUE);
    InitControl(m_lblChi, "lChi", TRUE);
    InitControl(m_lblMind, "lMind", TRUE);
    InitControl(m_lblFocus, "lFocus", TRUE);
    InitControl(m_lblBodyStat, "lBodyStat", TRUE);
    InitControl(m_lblHealthStat, "lHealthStat", TRUE);
    InitControl(m_lblSpiritStat, "lSpiritStat", TRUE);
    InitControl(m_lblChiStat, "lChiStat", TRUE);
    InitControl(m_lblMindStat, "lMindStat", TRUE);
    InitControl(m_lblFocusStat, "lFocusStat", TRUE);
    InitControl(m_lblAlignment, "lAlignment", TRUE);
    InitControl(m_lblSilver, "lSilver", TRUE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelMaster::OnControlUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelMaster::OnControlDown);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelMaster::OnCancel);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_UP, this, (PFNGUIEVENT)&CPanelMaster::OnCancel);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMaster::OnAccept);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMaster::OnAccept);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMaster::OnEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMaster::OnCancel);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMaster::OnCancel);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMaster::OnEnter);
    m_btnStyles.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMaster::OnStyles);
    m_btnStyles.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMaster::OnStyles);
    m_btnStyles.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMaster::OnEnter);
    m_btnStyles.SetEnabledFlag(FALSE);
    StopLoadFromLayout();
    m_lbGames.SetClickSelectItems(TRUE);
    m_lbGames.SetActivateSelection(TRUE);
    m_pCharacterSelect = (CPanelCharacterSelect*)pManager->AsWarriorsManager()->GetPanel(PANEL_CHARACTER_SELECT);
    m_nCurrentPlayer = m_pCharacterSelect ? m_pCharacterSelect->m_nCurrentPlayer : -1;
    FillGamesList();
    CGuiPanel::SetActiveControl(&m_btnAccept, FALSE);
}

// PC 0x005680C0
void CPanelMaster::OnCancel(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->PlayGuiSound(1);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_MASTER);
        if (m_pCharacterSelect && m_nCurrentPlayer >= 0)
        {
            m_pCharacterSelect->SetToPlayer(m_nCurrentPlayer);
        }
    }
}

// PC 0x00568B70
void CPanelMaster::OnAccept(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pPanel = (CPanelConfirmation*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONFIRMATION);
        pPanel->SetTextLabel(STRREF_MASTER_CONFIRM);
        pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMaster::OnAcceptConfirm);
        pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMaster::OnAcceptConfirm);
        pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMaster::OnAcceptConfirm);
        pPanel->HideCancelButton(FALSE);
    }
}

// PC 0x00568050
void CPanelMaster::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnAccept)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnCancel)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CANCEL);
    }
    else if (pControl == &m_btnStyles)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_STYLES);
    }
}

// PC 0x00568C00
void CPanelMaster::FillGamesList()
{
    CExoArrayList<CGuiControl*> lSaves;
    CGuiExtent cExtent = m_lbGames.m_cItemExtent;
    CGuiButton* pProto = (CGuiButton*)m_lbGames.m_pProtoItem;
    WIN32_FIND_DATA cFindData;
    char szFileName[MAX_PATH * 2 + 2];
    wchar_t szWideName[MAX_PATH * 2 + 2];
    CExoString sSearch("SAVE:\\*");
    sSearch = g_pExoBase->GetExoAliasList()->ResolveFileName(sSearch, RESTYPE_INVALID, FALSE);
    HANDLE hFind = FindFirstFile(sSearch.CStr(), &cFindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            if (cFindData.cFileName[0] != '.')
            {
                strcpy(szFileName, cFindData.cFileName);
                int nLength = strlen(szFileName);
                if (g_pAppBase->IsJadeMasterSave(szFileName))
                {
                    CSaveGameButton* pEntry = new CSaveGameButton;
                    pEntry->Initialize(cExtent, pProto);
                    CGuiText* pText = &pEntry->m_cText;
                    if (pText != NULL)
                    {
                        CGuiTextParams* pParams = &pText->m_cParams;
                        if (pParams != NULL)
                        {
                            pParams->SetText(CExoString(szFileName, nLength));
                        }
                    }
                    MultiByteToWideChar(CP_UTF8, 0, szFileName, strlen(szFileName), szWideName, MAX_PATH * 2 + 2);
                    szWideName[strlen(szFileName)] = 0;
                    wcscpy(pEntry->m_sFileName, szWideName);
                    char* pSlash = strrchr(szFileName, '\\');
                    if (pSlash != NULL)
                    {
                        *pSlash = 0;
                    }
                    pEntry->m_sSaveName = szFileName;
                    if (pSlash != NULL)
                    {
                        *pSlash = '\\';
                    }
                    cExtent.m_nHeight = 2 * pEntry->m_cBorder.m_cParams.GetBorderDim() + pEntry->m_cText.GetIdealHeight(-1);
                    pEntry->SetExtent(cExtent);
                    pEntry->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelMaster::OnGameChange);
                    pEntry->AddEvent(GUIEVENT_SELECT_UP, this, (PFNGUIEVENT)&CPanelMaster::OnAccept);
                    lSaves.Add(pEntry);
                }
            }
        }
        while (FindNextFile(hFind, &cFindData));
        FindClose(hFind);
    }
    SortSaves(lSaves, FALSE, FALSE);
    m_lbGames.AddControls(lSaves, TRUE, FALSE, FALSE, TRUE);
    m_lbGames.SetSelectedControl(0, FALSE);
}

// PC 0x005682A0
void CPanelMaster::OnGameChange(CGuiControl* pControl, long nParam)
{
    if (!pControl->AsButton())
    {
        return;
    }
    CSaveGameButton* pButton = (CSaveGameButton*)pControl;
    CResStruct cTop;
    CResStruct cPlayer;
    CResStruct cStats;
    CResStruct cFocus;
    CExoString sFileName;
    CExoString sText;
    int bSuccess;
    if (CCampaign::CopyToInProgress(pButton->m_sSaveName, TRUE))
    {
        ShowError(STRREF_MASTER_DAMAGED);
        return;
    }
    sFileName.Format("SCRATCH:\\%s\\save.sav", CAMPAIGN_INPROGRESS);
    sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_INVALID, FALSE);
    CResGFF* pGFF = new CResGFF;
    if (pGFF->GetFileData(sFileName.CStr()))
    {
        ShowError(STRREF_MASTER_DAMAGED);
        delete pGFF;
        return;
    }
    if (!pGFF->GetTopLevelStruct(&cTop))
    {
        ShowError(STRREF_MASTER_DAMAGED);
        delete pGFF;
        return;
    }
    if (!pGFF->GetStructFromStruct(&cPlayer, &cTop, "PlayerCreature"))
    {
        ShowError(STRREF_MASTER_DAMAGED);
        delete pGFF;
        return;
    }
    if (!pGFF->GetStructFromStruct(&cStats, &cPlayer, "Stats"))
    {
        ShowError(STRREF_MASTER_DAMAGED);
        delete pGFF;
        return;
    }
    if (!pGFF->GetStructFromStruct(&cFocus, &cStats, "Focus"))
    {
        ShowError(STRREF_MASTER_DAMAGED);
        delete pGFF;
        return;
    }
    m_lblBodyStat.m_cText.m_cParams.SetText(CExoString(pGFF->ReadFieldDWORD(&cStats, "Body", bSuccess, 0)));
    m_lblHealthStat.m_cText.m_cParams.SetText(CExoString(pGFF->ReadFieldDWORD(&cStats, "HealthBase", bSuccess, 0)));
    m_lblSpiritStat.m_cText.m_cParams.SetText(CExoString(pGFF->ReadFieldDWORD(&cStats, "Spirit", bSuccess, 0)));
    m_lblChiStat.m_cText.m_cParams.SetText(CExoString(pGFF->ReadFieldDWORD(&cStats, "ChiBase", bSuccess, 0)));
    m_lblMindStat.m_cText.m_cParams.SetText(CExoString(pGFF->ReadFieldDWORD(&cStats, "Mind", bSuccess, 0)));
    m_lblFocusStat.m_cText.m_cParams.SetText(CExoString((int)(pGFF->ReadFieldFLOAT(&cFocus, "STAT_MAX", bSuccess, 0.0f) + 0.5f)));

    int nAlignment = pGFF->ReadFieldINT(&cStats, "Alignment", bSuccess, ALIGNMENT_NEUTRAL);
    if (nAlignment == ALIGNMENT_NEUTRAL)
    {
        STR_RES cAlignment;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_ALIGNMENT_NEUTRAL, cAlignment, 0, FALSE, TRUE);
        sText = cAlignment.m_sString.CStr();
    }
    else if (nAlignment < ALIGNMENT_NEUTRAL)
    {
        if (nAlignment < ALIGNMENT_EVIL)
        {
            RenderSystem::Log("  Master.ALIGNMENT: Evil Clamp, stat = %i\n", nAlignment);
            nAlignment = ALIGNMENT_EVIL;
        }
        float fEvil = (ALIGNMENT_NEUTRAL - nAlignment) * ALIGNMENT_PER_EVIL_POINT;
        int nPercent = (int)(100.0f * fEvil + 0.5f);
        STR_RES cAlignment;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_ALIGNMENT_EVIL, cAlignment, 0, FALSE, TRUE);
        sText.Format(cAlignment.m_sString.CStr(), nPercent);
    }
    else if (nAlignment > ALIGNMENT_NEUTRAL)
    {
        if (nAlignment > ALIGNMENT_GOOD)
        {
            RenderSystem::Log("  Master.ALIGNMENT: Good Clamp, stat = %i\n", nAlignment);
            nAlignment = ALIGNMENT_GOOD;
        }
        float fGood = (nAlignment - ALIGNMENT_NEUTRAL) * ALIGNMENT_PER_GOOD_POINT;
        int nPercent = (int)(100.0f * fGood + 0.5f);
        STR_RES cAlignment;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_ALIGNMENT_GOOD, cAlignment, 0, FALSE, TRUE);
        sText.Format(cAlignment.m_sString.CStr(), nPercent);
    }
    m_lblAlignment.m_cText.m_cParams.SetText(sText);

    unsigned int nGold = pGFF->ReadFieldDWORD(&cStats, "Gold", bSuccess, 0);
    STR_RES cSilver;
    g_pExoBase->GetTlkTable()->Fetch(STRREF_SILVER, cSilver, 0, FALSE, TRUE);
    sText.Format(cSilver.m_sString.CStr(), nGold);
    m_lblSilver.m_cText.m_cParams.SetText(sText);
    if (m_pCharacterSelect)
    {
        m_pCharacterSelect->SetToPlayerIndex(pGFF->ReadFieldINT(&cPlayer, "PlayerOrigApp", bSuccess, 0), FALSE);
    }
    delete pGFF;
}

// PC 0x00568210
void CPanelMaster::ShowError(unsigned int nStrRef)
{
    STR_RES cError;
    g_pExoBase->GetTlkTable()->Fetch(nStrRef, cError, 0, FALSE, TRUE);
    ShowError(cError.m_sString);
}

// PC 0x00568960
void CPanelMaster::OnAcceptConfirm(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        pControl = m_lbGames.GetSelectedControl();
        if (pControl && pControl->AsButton())
        {
            m_pManager->PlayGuiSound(0);
            CSaveGameButton* pButton = (CSaveGameButton*)pControl;
            if (CCampaign::CopyToInProgress(pButton->m_sSaveName, TRUE))
            {
                ShowError(STRREF_MASTER_DAMAGED);
            }
            else
            {
                CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame;
                pRebootInfo->SetSaveName(pButton->m_sSaveName);
                pRebootInfo->m_nBuildType = g_nE3Num;
                pRebootInfo->m_nGamepad = g_pAppBase->m_cXbInput.m_cGUIInput.m_aActions[GUIACTION_GAMEPAD].m_nState;
                pRebootInfo->m_bJadeMaster = true;
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(MASTER_LOAD_STEPS);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(-1, TRUE);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(MASTER_LOADING_SCREEN_SET);
                UpdateScreen(FALSE, CPreventGameFromDrawing::m_nReferences == 0);
                g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
                ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
                UpdateScreen(FALSE, CPreventGameFromDrawing::m_nReferences == 0);
            }
        }
        else
        {
            m_pManager->PlayGuiSound(1);
        }
    }
}

// PC 0x00568110
void CPanelMaster::OnErrorClose(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}

// PC 0x00568140
void CPanelMaster::ShowError(CExoString sError)
{
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pPanel = (CPanelConfirmation*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONFIRMATION);
    pPanel->SetTextLabel(sError);
    pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelMaster::OnErrorClose);
    pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelMaster::OnErrorClose);
    pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelMaster::OnErrorClose);
    pPanel->HideCancelButton(TRUE);
}

// PC 0x00568010
void CPanelMaster::OnControlUp(CGuiControl* pControl, long nParam)
{
    m_lbGames.HandleInputEvent(GUIEVENT_UP, nParam);
}

// PC 0x00568030
void CPanelMaster::OnControlDown(CGuiControl* pControl, long nParam)
{
    m_lbGames.HandleInputEvent(GUIEVENT_DOWN, nParam);
}

// Shares its body with the other empty handlers.
void CPanelMaster::OnStyles(CGuiControl* pControl, long nParam)
{
}
