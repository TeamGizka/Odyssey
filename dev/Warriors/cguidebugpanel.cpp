///////////////////////////////////////////////////////////////////////////////
//  cguidebugpanel.cpp
//
//  The list of debug commands: the sections of an .ini file, one file a page.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../exobase/xbox_port/iniparser.h"
#include "cguidebugpanel.h"
#include "cguimanager.h"
#include "cappbase.h"

#define DEBUGPANEL_MAX_LINE     256
#define DEBUGPANEL_ROW_HEIGHT   25

// PC 0x005262F0
CPanelDebug::CPanelDebug(CManagerWarriors* pManager, char* szFile)
    : CGuiPanel(pManager)
{
    CIniParser cParser;
    StartLoadFromLayout("debugpanel");
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelDebug::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelDebug::OnBackButton);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelDebug::OnTrueButton);
    AddEvent(GUIEVENT_X, this, (PFNGUIEVENT)&CPanelDebug::OnFalseButton);
    AddEvent(GUIEVENT_LTRIGGER, this, (PFNGUIEVENT)&CPanelDebug::OnLeft);
    AddEvent(GUIEVENT_RTRIGGER, this, (PFNGUIEVENT)&CPanelDebug::OnRight);
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_lblLegend, "lLegend", TRUE);
    InitControl(m_lbChoices, "lsChoices", TRUE);
    StopLoadFromLayout();
    CGuiPanel::SetActiveControl(&m_lbChoices, FALSE);

    if (!szFile)
    {
        m_sFile = "OVERRIDE4:debugpanel";
    }
    else
    {
        m_sFile = szFile;
    }
    cParser.LoadFile(m_sFile.CStr());

    int nFiles = 0;
    int nPosition = 0;
    char szSection[DEBUGPANEL_MAX_LINE];
    char szEntry[DEBUGPANEL_MAX_LINE];
    szSection[0] = '\0';
    int nSections = cParser.CountSectionHeaders(NULL, FALSE);
    for (int nSection = 0; nSection < nSections; nSection++)
    {
        nPosition = cParser.GetNextSectionHeader(szSection, NULL, nPosition, FALSE);
        if (szSection[0] != '\0' && cParser.ReadIniEntry(szEntry, NULL, szSection, "file", FALSE, FALSE))
        {
            CExoString sFile;
            sFile.Format("OVERRIDE4:%s", szEntry);
            m_lFiles.Add(sFile);
            m_lTitles.Add(szSection);
            nFiles++;
        }
    }
    if (nFiles > 0)
    {
        m_nCurrentFile = 0;
        LoadPanel(m_lFiles[0].CStr(), m_lTitles[0].CStr());
    }
    else
    {
        m_nCurrentFile = -1;
    }
    m_bWasPaused = g_pAppBase->GetGamePaused();
    m_bWasCombatPaused = g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED) == NULL;
}

// PC 0x00525AC0
void CPanelDebug::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->HideDebugPanel();
        g_pAppBase->SetGamePaused(m_bWasPaused, m_bWasCombatPaused);
    }
}

// PC 0x00525B10
void CPanelDebug::OnTrueButton(CGuiControl* pControl, long nParam)
{
    CExoString sSection;
    CExoString sCommand;
    if (nParam > 0)
    {
        int nChoice = m_lbChoices.GetSelectedItem();
        CGuiControl* pChoice = nChoice >= 0 ? m_lbChoices.GetControl(nChoice) : NULL;
        if (pChoice)
        {
            sSection = pChoice->AsButton()->m_cText.m_cParams.m_sText;
            CExoIni::ReadIniEntry(sCommand, m_sFile, sSection, "command", TRUE);
            if (sSection.Find("t/f") != -1)
            {
                sCommand = sCommand + " 1";
            }
            g_pAppBase->GetGuiManager()->HideDebugPanel();
            g_pAppBase->SetGamePaused(m_bWasPaused, m_bWasCombatPaused);
        }
    }
}

// PC 0x00525CD0
void CPanelDebug::OnFalseButton(CGuiControl* pControl, long nParam)
{
    CExoString sSection;
    CExoString sCommand;
    if (nParam > 0)
    {
        int nChoice = m_lbChoices.GetSelectedItem();
        CGuiControl* pChoice = nChoice >= 0 ? m_lbChoices.GetControl(nChoice) : NULL;
        if (pChoice)
        {
            sSection = pChoice->AsButton()->m_cText.m_cParams.m_sText;
            CExoIni::ReadIniEntry(sCommand, m_sFile, sSection, "command", TRUE);
            if (sSection.Find("t/f") != -1)
            {
                sCommand = sCommand + " 0";
            }
            g_pAppBase->GetGuiManager()->HideDebugPanel();
            g_pAppBase->SetGamePaused(m_bWasPaused, m_bWasCombatPaused);
        }
    }
}

// PC 0x00526180
void CPanelDebug::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        if (m_nCurrentFile == -1)
        {
            m_nCurrentFile = m_lFiles.num;
        }
        else if (m_nCurrentFile == m_lFiles.num)
        {
            m_nCurrentFile = 1;
        }
        m_nCurrentFile--;
        if (m_nCurrentFile == -1)
        {
            m_nCurrentFile = m_lFiles.num - 1;
            if (m_nCurrentFile >= 0 && m_nCurrentFile < m_lFiles.num)
            {
                LoadPanel(m_lFiles[m_nCurrentFile].CStr(), m_lTitles[m_nCurrentFile].CStr());
            }
        }
        else if (m_nCurrentFile >= 0 && m_nCurrentFile < m_lFiles.num)
        {
            LoadPanel(m_lFiles[m_nCurrentFile].CStr(), m_lTitles[m_nCurrentFile].CStr());
        }
    }
}

// PC 0x00526240
void CPanelDebug::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        if (m_nCurrentFile == m_lFiles.num)
        {
            m_nCurrentFile = -1;
        }
        m_nCurrentFile++;
        if (m_nCurrentFile == m_lFiles.num)
        {
            m_nCurrentFile = 0;
            if (m_lFiles.num > 0)
            {
                LoadPanel(m_lFiles[m_nCurrentFile].CStr(), m_lTitles[m_nCurrentFile].CStr());
            }
        }
        else if (m_nCurrentFile >= 0 && m_nCurrentFile < m_lFiles.num)
        {
            LoadPanel(m_lFiles[m_nCurrentFile].CStr(), m_lTitles[m_nCurrentFile].CStr());
        }
    }
}

// PC 0x00525E90
void CPanelDebug::LoadPanel(char* szFile, char* szTitle)
{
    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lChoices;
    CIniParser cParser;
    cParser.LoadFile(szFile);
    m_sFile = szFile;
    int nSections = cParser.CountSectionHeaders(NULL, FALSE);
    if (szTitle)
    {
        m_lblTitle.m_cText.m_cParams.SetText(szTitle);
    }
    lChoices.SetSize(nSections);
    cExtent = m_lbChoices.m_cItemExtent;
    CGuiButton* pProto = (CGuiButton*)m_lbChoices.GetProtoItem();
    char szSection[DEBUGPANEL_MAX_LINE];
    int nPosition = 0;
    for (int nSection = 0; nSection < nSections; nSection++)
    {
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(cExtent, pProto);
        pButton->m_cHilite.m_cParams.SetCornerImage("ui_reddrk");
        pButton->m_cHilite.m_cParams.SetEdgeImage("ui_reddrk");
        pButton->m_cHilite.m_cParams.m_nBorderDim = 4;
        nPosition = cParser.GetNextSectionHeader(szSection, NULL, nPosition, FALSE);
        if (szSection[0] != '\0')
        {
            pButton->m_cText.m_cParams.SetText(szSection);
            cExtent.m_nHeight = DEBUGPANEL_ROW_HEIGHT;
            pButton->SetExtent(cExtent);
            lChoices[nSection] = pButton;
        }
    }
    m_lbChoices.AddControls(lChoices, TRUE, FALSE, FALSE, TRUE);
    m_lbChoices.SetSelectedControl(0, FALSE);
    cExtent = m_cExtent;
    SetExtent(cExtent);
}

BOOL CPanelDebug::LoadArtPlaceablePanel()
{
    return FALSE;
}
