///////////////////////////////////////////////////////////////////////////////
//  cpanelscoreboard.cpp
//
//  A list of names and scores kept in a file, and the panel that shows it.
///////////////////////////////////////////////////////////////////////////////

#include <stdlib.h>
#include "exobase.h"
#include "exotlktable.h"
#include "exo2da.h"
#include "resgff.h"
#include "cpanelscoreboard.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "crules.h"
#include "crules.h"

// The columns of the table of score boards
#define SCORE_BOARD_COLUMN_FILE             1
#define SCORE_BOARD_COLUMN_FORMAT           2
#define SCORE_BOARD_COLUMN_MOVE             3
#define SCORE_BOARD_COLUMN_DESCENDING       4
#define SCORE_BOARD_COLUMN_HAS_TITLE        5
#define SCORE_BOARD_COLUMN_TITLE            6
#define SCORE_BOARD_COLUMN_HAS_NAME         7
#define SCORE_BOARD_COLUMN_NAME             8
#define SCORE_BOARD_COLUMN_HAS_SCORE        9
#define SCORE_BOARD_COLUMN_SCORE            10
#define SCORE_BOARD_COLUMN_HAS_BACKGROUND   11
#define SCORE_BOARD_COLUMN_BACKGROUND       12
#define SCORE_BOARD_COLUMN_TIME             13

// How a score is written
#define SCORE_FORMAT_MILLISECONDS           1
#define SCORE_FORMAT_SECONDS                2

// How the entries come onto the screen
#define SCORE_MOVE_NONE                     0
#define SCORE_MOVE_DOWN                     1
#define SCORE_MOVE_UP                       2
#define SCORE_MOVE_DOWN_TOGETHER            3
#define SCORE_MOVE_UP_TOGETHER              4
#define SCORE_MOVE_DOWN_FADE                5
#define SCORE_MOVE_UP_FADE                  6
#define SCORE_MOVE_DOWN_TOGETHER_FADE       7
#define SCORE_MOVE_UP_TOGETHER_FADE         8

#define SCORE_MILLISECONDS_PER_MINUTE       60000
#define SCORE_SECONDS_PER_HOUR              3600

#define TLK_STRREF_SCORE_MILLISECONDS       43433
#define TLK_STRREF_SCORE_SECONDS            43434

// PC 0x00580FE0
int ScoreListCompareUp(const void* pFirst, const void* pSecond)
{
    return ((const CScoreEntry*)pFirst)->m_nScore - ((const CScoreEntry*)pSecond)->m_nScore;
}

// PC 0x00580FF0
int ScoreListCompareDown(const void* pFirst, const void* pSecond)
{
    return ((const CScoreEntry*)pSecond)->m_nScore - ((const CScoreEntry*)pFirst)->m_nScore;
}

// PC 0x00581380
BOOL CScoreList::Load(const CResRef& cResRef, int bAscending)
{
    CExoString sFileName;
    m_bAscending = bAscending;
    CResStruct cTop;
    CResGFF* pGFF = new CResGFF;
    sFileName.Format("SCRATCH:\\%s.gff", cResRef.GetResRefStr());
    if (pGFF->GetFileData(sFileName.CStr()))
    {
        delete pGFF;
        pGFF = new CResGFF(RESTYPE_GFF, "GFF ", cResRef);
        if (!pGFF->m_bLoaded)
        {
            delete pGFF;
            return FALSE;
        }
    }
    if (!pGFF->GetTopLevelStruct(&cTop))
    {
        delete pGFF;
        return FALSE;
    }
    CResList cList;
    CResStruct cEntry;
    if (!pGFF->GetList(&cList, &cTop, "ScoreBoard"))
    {
        delete pGFF;
        return FALSE;
    }
    int bSuccess;
    CScoreEntry* pEntries = new CScoreEntry[pGFF->GetListCount(&cList)];
    unsigned int i;
    for (i = 0; i < pGFF->GetListCount(&cList); i++)
    {
        if (!pGFF->GetListElement(&cEntry, &cList, i))
        {
            delete pGFF;
            return FALSE;
        }
        pEntries[i].m_sName = pGFF->ReadFieldCExoLocString(&cEntry, "Name", bSuccess, CExoLocString());
        pEntries[i].m_nScore = pGFF->ReadFieldINT(&cEntry, "Score", bSuccess, 0);
    }
    if (bAscending)
    {
        qsort(pEntries, pGFF->GetListCount(&cList), sizeof(CScoreEntry), ScoreListCompareUp);
    }
    else
    {
        qsort(pEntries, pGFF->GetListCount(&cList), sizeof(CScoreEntry), ScoreListCompareDown);
    }
    for (i = 0; i < pGFF->GetListCount(&cList); i++)
    {
        CScoreEntry* pEntry = new CScoreEntry;
        *pEntry = pEntries[i];
        m_lEntries.Add(pEntry);
    }
    delete pGFF;
    return TRUE;
}

// PC 0x00581030
BOOL CScoreList::Save(const CResRef& cResRef)
{
    CResStruct cTop;
    CResGFF* pGFF = new CResGFF;
    if (!pGFF->CreateGFFFile(&cTop, "GFF "))
    {
        delete pGFF;
        return FALSE;
    }
    CResList cList;
    CResStruct cEntry;
    if (!pGFF->AddList(&cList, &cTop, "ScoreBoard"))
    {
        delete pGFF;
        return FALSE;
    }
    for (int i = 0; i < m_lEntries.num; i++)
    {
        if (!pGFF->AddListElement(&cEntry, &cList, 0))
        {
            delete pGFF;
            return FALSE;
        }
        pGFF->WriteFieldCExoLocString(&cEntry, m_lEntries[i]->m_sName, "Name");
        pGFF->WriteFieldINT(&cEntry, m_lEntries[i]->m_nScore, "Score");
    }
    CExoString sFileName;
    sFileName.Format("SCRATCH:\\%s", cResRef.GetResRefStr());
    if (!pGFF->WriteGFFFile(sFileName, RESTYPE_GFF))
    {
        delete pGFF;
        return FALSE;
    }
    delete pGFF;
    return TRUE;
}

// PC 0x00581260
void CScoreList::Clear()
{
    while (m_lEntries.num > 0)
    {
        CScoreEntry* pEntry = m_lEntries[m_lEntries.num - 1];
        m_lEntries.DelIndex(m_lEntries.num - 1);
        delete pEntry;
    }
    m_lEntries.num = 0;
}

// PC 0x005812D0
int CScoreList::GetPosition(int nScore)
{
    int i;
    if (m_bAscending)
    {
        for (i = 0; i < m_lEntries.num; i++)
        {
            if (m_lEntries[i]->m_nScore >= nScore)
            {
                return i;
            }
        }
    }
    else
    {
        for (i = m_lEntries.num - 1; i >= 0; i--)
        {
            if (m_lEntries[i]->m_nScore >= nScore)
            {
                return i;
            }
        }
    }
    return -1;
}

// PC 0x00581000
void CPanelScoreBoard::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->HideScoreBoard();
    }
}

// PC 0x005817B0
CPanelScoreBoard::CPanelScoreBoard(CManagerWarriors* pManager, int nBoard)
    : CGuiPanel(pManager)
{
    CExoString sFile;
    CExoString sBackground;
    CExoString sText;
    int nFormat;
    int nMove;
    int bDescending;
    int bTitle;
    int nTitle;
    int bName;
    int nName;
    int bScore;
    int nScore;
    int bBackground;
    float fTime;
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetCExoStringEntry(nBoard, SCORE_BOARD_COLUMN_FILE, &sFile);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_FORMAT, &nFormat);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_MOVE, &nMove);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_DESCENDING, &bDescending);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_HAS_TITLE, &bTitle);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_TITLE, &nTitle);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_HAS_NAME, &bName);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_NAME, &nName);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_HAS_SCORE, &bScore);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_SCORE, &nScore);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetINTEntry(nBoard, SCORE_BOARD_COLUMN_HAS_BACKGROUND, &bBackground);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetCExoStringEntry(nBoard, SCORE_BOARD_COLUMN_BACKGROUND, &sBackground);
    g_pRules->m_p2DArrays->GetScoreboardTable()->GetFLOATEntry(nBoard, SCORE_BOARD_COLUMN_TIME, &fTime);
    CScoreList cScoreList;
    cScoreList.Load(sFile, bDescending == 0);

    StartLoadFromLayout("scoreboard");
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelScoreBoard::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelScoreBoard::OnBackButton);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelScoreBoard::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelScoreBoard::OnBackButton);
    InitControl(m_lblTitle, "lTitle", TRUE);
    InitControl(m_lblName, "lName", TRUE);
    InitControl(m_lblScore, "lScore", TRUE);
    InitControl(m_lblLegend, "lLegend", TRUE);
    InitControl(m_lblProtoIcon, "lProtoIcon", TRUE);
    InitControl(m_lblProtoName, "lProtoName", TRUE);
    InitControl(m_lblProtoScore, "lProtoScore", TRUE);
    CGuiExtent cIconExtent = m_lblProtoIcon.m_cExtent;
    CGuiExtent cNameExtent = m_lblProtoName.m_cExtent;
    int nHeight = cIconExtent.m_nHeight;
    CGuiExtent cScoreExtent = m_lblProtoScore.m_cExtent;
    CGuiExtent cBottom;
    CGuiExtent cTop;
    if (nMove != SCORE_MOVE_NONE)
    {
        m_lblTitle.SetEnabledFlag(FALSE);
        m_lblName.SetEnabledFlag(FALSE);
        m_lblScore.SetEnabledFlag(FALSE);
        m_lblLegend.SetEnabledFlag(FALSE);
        cIconExtent.m_nTop = m_cExtent.GetBottom();
        cNameExtent.m_nTop = m_cExtent.GetBottom();
        cScoreExtent.m_nTop = m_cExtent.GetBottom();
    }
    int nTop = m_cExtent.m_nTop;
    int nBottom = m_cExtent.GetBottom();
    int nEntries = cScoreList.m_lEntries.num;
    m_plblIcons = new CGuiLabel[nEntries];
    m_plblNames = new CGuiLabel[nEntries];
    m_plblScores = new CGuiLabel[nEntries];

    BOOL bTogether = nMove == SCORE_MOVE_DOWN_TOGETHER || nMove == SCORE_MOVE_UP_TOGETHER || nMove == SCORE_MOVE_DOWN_TOGETHER_FADE || nMove == SCORE_MOVE_UP_TOGETHER_FADE;
    BOOL bFade = nMove == SCORE_MOVE_DOWN_FADE || nMove == SCORE_MOVE_UP_FADE || nMove == SCORE_MOVE_DOWN_TOGETHER_FADE || nMove == SCORE_MOVE_UP_TOGETHER_FADE;
    BOOL bMoveDown = nMove == SCORE_MOVE_DOWN || nMove == SCORE_MOVE_DOWN_TOGETHER || nMove == SCORE_MOVE_DOWN_FADE || nMove == SCORE_MOVE_DOWN_TOGETHER_FADE;
    BOOL bMoveUp = nMove == SCORE_MOVE_UP || nMove == SCORE_MOVE_UP_TOGETHER || nMove == SCORE_MOVE_UP_FADE || nMove == SCORE_MOVE_UP_TOGETHER_FADE;
    float fStep;
    if (bTogether)
    {
        fStep = fTime;
    }
    else
    {
        fStep = nHeight / (m_cExtent.m_nHeight / fTime);
    }
    float fHalf = fTime * 0.5f;
    for (int i = 0; i < cScoreList.m_lEntries.num; i++)
    {
        float fDelay = i * fStep;
        m_plblIcons[i].Initialize(cIconExtent, &m_lblProtoIcon);
        m_plblIcons[i].SetExtent(cIconExtent);
        m_plblIcons[i].SetEnabledFlag(TRUE);
        if (bMoveDown)
        {
            cTop = CGuiExtent(cIconExtent.m_nLeft, nTop, cIconExtent.m_nWidth, cIconExtent.m_nHeight);
            cBottom = CGuiExtent(cIconExtent.m_nLeft, nBottom, cIconExtent.m_nWidth, cIconExtent.m_nHeight);
            m_plblIcons[i].m_cEventScheduler.AddEventMove(cTop, cBottom, fTime, fDelay, GUI_EVENT_TYPE_REPLACE);
        }
        else if (bMoveUp)
        {
            cTop = CGuiExtent(cIconExtent.m_nLeft, nTop, cIconExtent.m_nWidth, cIconExtent.m_nHeight);
            cBottom = CGuiExtent(cIconExtent.m_nLeft, nBottom, cIconExtent.m_nWidth, cIconExtent.m_nHeight);
            m_plblIcons[i].m_cEventScheduler.AddEventMove(cBottom, cTop, fTime, fDelay, GUI_EVENT_TYPE_REPLACE);
        }
        AddControl(&m_plblIcons[i]);
        m_plblNames[i].Initialize(cNameExtent, &m_lblProtoName);
        sText = cScoreList.m_lEntries[i]->m_sName.GetString(0);
        m_plblNames[i].m_cText.m_cParams.SetText(sText);
        m_plblNames[i].SetExtent(cNameExtent);
        m_plblNames[i].SetEnabledFlag(TRUE);
        if (bMoveDown)
        {
            cTop = CGuiExtent(cNameExtent.m_nLeft, nTop, cNameExtent.m_nWidth, cNameExtent.m_nHeight);
            cBottom = CGuiExtent(cNameExtent.m_nLeft, nBottom, cNameExtent.m_nWidth, cNameExtent.m_nHeight);
            m_plblNames[i].m_cEventScheduler.AddEventMove(cTop, cBottom, fTime, fDelay, GUI_EVENT_TYPE_REPLACE);
        }
        else if (bMoveUp)
        {
            cTop = CGuiExtent(cNameExtent.m_nLeft, nTop, cNameExtent.m_nWidth, cNameExtent.m_nHeight);
            cBottom = CGuiExtent(cNameExtent.m_nLeft, nBottom, cNameExtent.m_nWidth, cNameExtent.m_nHeight);
            m_plblNames[i].m_cEventScheduler.AddEventMove(cBottom, cTop, fTime, fDelay, GUI_EVENT_TYPE_REPLACE);
        }
        AddControl(&m_plblNames[i]);
        m_plblScores[i].Initialize(cScoreExtent, &m_lblProtoScore);
        if (nFormat == SCORE_FORMAT_MILLISECONDS)
        {
            int nRest = cScoreList.m_lEntries.element[i]->m_nScore % SCORE_MILLISECONDS_PER_MINUTE;
            sText.Format("%d", cScoreList.m_lEntries.element[i]->m_nScore / SCORE_MILLISECONDS_PER_MINUTE);
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sText);
            int nSeconds = nRest / 60;
            nRest = nRest % 60;
            sText.Format("%d", nSeconds);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sText);
            sText.Format("%d", nRest);
            g_pExoBase->GetTlkTable()->SetCustomToken(2, nRest);
            sText.Format("%d", cScoreList.m_lEntries[i]->m_nScore);
            m_plblScores[i].m_cText.m_cParams.SetStrRef(TLK_STRREF_SCORE_MILLISECONDS);
        }
        else if (nFormat == SCORE_FORMAT_SECONDS)
        {
            int nRest = cScoreList.m_lEntries.element[i]->m_nScore % SCORE_SECONDS_PER_HOUR;
            sText.Format("%d", cScoreList.m_lEntries.element[i]->m_nScore / SCORE_SECONDS_PER_HOUR);
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sText);
            int nSeconds = nRest / 60;
            nRest = nRest % 60;
            sText.Format("%d", nSeconds);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sText);
            sText.Format("%d", nRest);
            g_pExoBase->GetTlkTable()->SetCustomToken(2, nRest);
            sText.Format("%d", cScoreList.m_lEntries[i]->m_nScore);
            m_plblScores[i].m_cText.m_cParams.SetStrRef(TLK_STRREF_SCORE_SECONDS);
        }
        else
        {
            sText.Format("%d", cScoreList.m_lEntries.element[i]->m_nScore);
            m_plblScores[i].m_cText.m_cParams.SetText(sText);
        }
        m_plblScores[i].SetExtent(cScoreExtent);
        m_plblScores[i].SetEnabledFlag(TRUE);
        if (bMoveDown)
        {
            cTop = CGuiExtent(cScoreExtent.m_nLeft, nTop, cScoreExtent.m_nWidth, cScoreExtent.m_nHeight);
            cBottom = CGuiExtent(cScoreExtent.m_nLeft, nBottom, cScoreExtent.m_nWidth, cScoreExtent.m_nHeight);
            m_plblScores[i].m_cEventScheduler.AddEventMove(cTop, cBottom, fTime, fDelay, GUI_EVENT_TYPE_REPLACE);
        }
        else if (bMoveUp)
        {
            cTop = CGuiExtent(cScoreExtent.m_nLeft, nTop, cScoreExtent.m_nWidth, cScoreExtent.m_nHeight);
            cBottom = CGuiExtent(cScoreExtent.m_nLeft, nBottom, cScoreExtent.m_nWidth, cScoreExtent.m_nHeight);
            m_plblScores[i].m_cEventScheduler.AddEventMove(cBottom, cTop, fTime, fDelay, GUI_EVENT_TYPE_REPLACE);
        }
        AddControl(&m_plblScores[i]);
        if (bFade)
        {
            m_plblIcons[i].m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fHalf, fDelay, GUI_EVENT_TYPE_REPLACE);
            m_plblIcons[i].m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fHalf, fDelay + fHalf, GUI_EVENT_TYPE_APPEND);
            m_plblNames[i].m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fHalf, fDelay, GUI_EVENT_TYPE_REPLACE);
            m_plblNames[i].m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fHalf, fDelay + fHalf, GUI_EVENT_TYPE_APPEND);
            m_plblScores[i].m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fHalf, fDelay, GUI_EVENT_TYPE_REPLACE);
            m_plblScores[i].m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fHalf, fDelay + fHalf, GUI_EVENT_TYPE_APPEND);
        }
        if (nMove == SCORE_MOVE_NONE)
        {
            cIconExtent.m_nTop += nHeight;
            cNameExtent.m_nTop += nHeight;
            cScoreExtent.m_nTop += nHeight;
        }
    }
    StopLoadFromLayout();
    m_lblProtoIcon.SetEnabledFlag(FALSE);
    m_lblProtoName.SetEnabledFlag(FALSE);
    m_lblProtoScore.SetEnabledFlag(FALSE);
    if (bTitle)
    {
        m_lblTitle.m_cText.m_cParams.SetStrRef(nTitle);
    }
    if (bName)
    {
        m_lblTitle.m_cText.m_cParams.SetStrRef(nName);
    }
    if (bScore)
    {
        m_lblTitle.m_cText.m_cParams.SetStrRef(nScore);
    }
    if (bBackground)
    {
        SetBackground(sBackground);
    }
}
