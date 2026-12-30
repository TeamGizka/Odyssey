// cworldmap.cpp: the world map page of the in-game ring
#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cpanelareaselect.h"
#include "cworldmap.h"
#include "cpanelingameloop.h"
#include "cguimessagebox.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "cplayercreature.h"
#include "cwaypoint.h"
#include "cstatuslist.h"
#include "crules.h"
#include "cwartlktable.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurrenderdx.h"
#include "../Math3D/math3d.h"
#include "../script/script.h"
#define STRREF_CONFIRM_TRAVEL           7673
#define STRREF_CANNOT_TRAVEL        8080
#define STRREF_HELP_BACK            88618
#define STRREF_EXIT                 115254
#define STRREF_ALREADY_IN_AREA      123921
#define STRREF_HELP_LEGEND          130041
#define STRREF_HELP_AREA_MAP        130042
#define STRREF_HELP_WORLD_MAP       130043
#define STRREF_WORLD                130053
#define STRREF_AREA                 130054
#define STRREF_HELP_OVERVIEW        130276
static BOOL s_bStartInAreaMap = TRUE;
float g_fWorldMapMovePerFrame = 2.25f;
float g_fWorldMapSpeedUpCount = 15.0f;
float g_fWorldMapSpeedUpMax = 2.25f;
static CGuiExtent s_cMapCoords(63, 129, 512, 256);
float g_fWorldMapSpeedUpAmount;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0058FFE0
CPanelWorldMap::CPanelWorldMap(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bUpdateSelection = TRUE;
    m_nViewMode = s_bStartInAreaMap != FALSE;
    m_nPlayerArea = -1;
    m_nCurrentMapNote = -1;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    m_bTravelFromRing = FALSE;
    m_bMoveCursor = FALSE;
    StartLoadFromLayout("lti_worldmap");
    InitControl(m_btnLegend, "ButtonLegend", TRUE);
    m_btnLegend.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::OnLegend);
    m_btnLegend.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::OnLegend);
    m_btnLegend.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnter);
    InitControl(m_btnToggle, "ButtonToggle", TRUE);
    if (pPlayer && pPlayer->GetCombatState())
    {
        m_nViewMode = WORLDMAP_VIEW_AREA;
        m_btnToggle.m_cBorder.m_cParams.SetAlpha(0.3f);
        m_btnToggle.SetIgnoreMouse(TRUE);
    }
    else
    {
        m_btnToggle.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::OnSwapViewButton);
        m_btnToggle.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSwapViewButton);
        m_btnToggle.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnter);
        if (m_nViewMode == WORLDMAP_VIEW_AREA)
            m_btnToggle.m_cText.m_cParams.SetStrRef(STRREF_WORLD);
        else
            m_btnToggle.m_cText.m_cParams.SetStrRef(STRREF_AREA);
    }
    InitControl(m_btnBack, "ButtonBack", TRUE);
    if (g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        CGuiButton* pButton = m_btnBack.AsButton();
        pButton->m_cText.m_cParams.SetStrRef(STRREF_EXIT);
    }
    CManagerWarriors* pWarriorsManager = pManager->AsWarriorsManager();
    CGuiObject* pLoop = pWarriorsManager->GetPanel(PANEL_IN_GAME_LOOP);
    if (pLoop)
    {
        m_btnBack.AddEvent(GUIEVENT_ACTIVATE, pLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
        m_btnBack.AddEvent(GUIEVENT_SELECT, pLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
        m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnter);
        AddEvent(GUIEVENT_BACK, pLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
        AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, pLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    }
    else
    {
        m_btnBack.m_cBorder.m_cParams.SetAlpha(0.3f);
        m_btnBack.SetIgnoreMouse(TRUE);
    }
    m_btnLegend.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnLegend.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnToggle.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnToggle.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnBack.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnBack.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelWorldMap::OnMouseMove);
    AddEvent(GUIEVENT_RSTICK_LEFT, this, (PFNGUIEVENT)&CPanelWorldMap::OnPlayerMovementX);
    AddEvent(GUIEVENT_RSTICK_RIGHT, this, (PFNGUIEVENT)&CPanelWorldMap::OnPlayerMovementX);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnPlayerMovementY);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnPlayerMovementY);
    InitControl(m_lblTitleArea, "TitleArea", TRUE);
    InitControl(m_lblMapImage, "LabelMapImage", TRUE);
    InitControl(m_lblAreaMap, "LabelAreaMap", TRUE);
    InitControl(m_lblLegend, "LegendLabel", TRUE);
    InitControl(m_lblPlayer, "LabelPlayer", TRUE);
    InitControl(m_lblSelect, "LabelSelect", TRUE);
    InitControl(m_lblLegendBar, "Llegend", TRUE);
    InitControl(m_lblWorld, "Lwor", TRUE);
    m_bFlipped = FALSE;
    InitControl(m_lblTextNA, "Ltextna", TRUE);
    m_lblTextNA.SetVisible(FALSE);
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_lblPlayerArea, "LabelPlayerArea", FALSE);
    InitControl(m_lblMapNote, "LabelMapNote", TRUE);
    m_lblMapNote.SetVisible(FALSE);
    InitControl(m_lblCloud, "LabelCloud", TRUE);
    m_lblCloud.SetVisible(FALSE);
    m_pWorldMapTable = g_pRules->Get2DArrays()->GetWorldMapTable();
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea)
    {
        m_pFogOfWar = NewCAurGUIBitfield();
        m_pFogOfWar->ResizeArray(pArea->m_nFogOfWarWidth, pArea->m_nFogOfWarHeight);
        m_pFogOfWar->SetBitsFromBitfield((unsigned int**)pArea->m_ppFogOfWar);
    }
    else
    {
        m_pFogOfWar = NULL;
    }
    AreaUpdate();
    StopLoadFromLayout();
    s_cMapCoords = m_lblMapImage.m_cExtent;
    s_cMapCoords.m_nLeft += (s_cMapCoords.m_nWidth - 512) / 2;
    s_cMapCoords.m_nTop += (s_cMapCoords.m_nHeight - 256) / 2;
    s_cMapCoords.m_nWidth = 512;
    s_cMapCoords.m_nHeight = 256;
    m_lblMapImage.SetExtent(s_cMapCoords);
    m_lblAreaMap.SetExtent(s_cMapCoords);
    m_nPlayerX = s_cMapCoords.m_nLeft + s_cMapCoords.m_nWidth / 2;
    m_nPlayerY = s_cMapCoords.m_nTop + s_cMapCoords.m_nHeight / 2;
    m_nCurrentArea = m_nPlayerArea;
    m_cAreaMapExtent = GetMaxScreenSize(m_nCurrentArea);
    GetAreaMapNotes(g_pAppBase->GetCampaign()->GetActiveArea()->GetTag());
    DisplayAreaMap(s_bStartInAreaMap, FALSE, m_nCurrentArea);
    DisplayWorldMap(!s_bStartInAreaMap, FALSE);
    CGuiExtent cSelect = m_lblSelect.m_cExtent;
    cSelect.m_nWidth = 40;
    cSelect.m_nHeight = 40;
    m_lblSelect.m_cBorder.m_cParams.m_nBorderDim = 4;
    m_lblSelect.SetExtent(cSelect);
    MovePlayerIcon(m_nPlayerX, m_nPlayerY, TRUE);
    m_lblMapImage.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnter);
    m_lblAreaMap.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnter);
    SetActiveControl(&m_btnBack, FALSE);
    CGuiManager::m_MouseInfo.ShowMouseCursor();
    BringControlToFront(&m_lblText);
}

// PC 0x0058EB00
CPanelWorldMap::~CPanelWorldMap()
{
    CExoArrayList<CWorldMapAreaStorage*>& lAreas = m_lAreas;
    int nAreas = lAreas.num;
    for (int nArea = 0; nArea < nAreas; nArea++)
    {
        delete lAreas[nArea];
    }
    lAreas.num = 0;
    delete m_pFogOfWar;
    m_pFogOfWar = NULL;
}

// PC 0x0058BBA0
void CPanelWorldMap::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack || pControl == &m_btnToggle || pControl == &m_btnLegend)
    {
        m_lblMapImage.AsLabel()->SetEdgeImage("UI_EX_BORDER2");
        m_lblMapImage.AsLabel()->SetCornerImage("UI_EX_BORDER1");
        m_lblAreaMap.AsLabel()->SetEdgeImage("UI_EX_BORDER2");
        m_lblAreaMap.AsLabel()->SetCornerImage("UI_EX_BORDER1");
    }
    else
    {
        m_lblMapImage.AsLabel()->SetEdgeImage("MAINSELECT");
        m_lblMapImage.AsLabel()->SetCornerImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->SetEdgeImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->SetCornerImage("MAINSELECT");
    }
    if (pControl == &m_btnLegend)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEGEND);
    }
    else if (pControl == &m_btnToggle)
    {
        if (m_nViewMode == WORLDMAP_VIEW_WORLD)
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_AREA_MAP);
        else
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_WORLD_MAP);
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_OVERVIEW);
    }
}

// PC 0x0058BDA0
void CPanelWorldMap::OnSetDefaultButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        SetActiveControl(&m_btnToggle, FALSE);
    }
}

// PC 0x0058BDD0
void CPanelWorldMap::SetActiveControl(CGuiControl* pControl, BOOL bPlaySound)
{
    if (pControl == &m_btnBack || pControl == &m_btnToggle || pControl == &m_btnLegend)
    {
        m_lblMapImage.AsLabel()->SetEdgeImage("UI_EX_BORDER2");
        m_lblMapImage.AsLabel()->SetCornerImage("UI_EX_BORDER1");
        m_lblAreaMap.AsLabel()->SetEdgeImage("UI_EX_BORDER2");
        m_lblAreaMap.AsLabel()->SetCornerImage("UI_EX_BORDER1");
    }
    else
    {
        m_lblMapImage.AsLabel()->SetEdgeImage("MAINSELECT");
        m_lblMapImage.AsLabel()->SetCornerImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->SetEdgeImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->SetCornerImage("MAINSELECT");
    }
    CGuiPanel::SetActiveControl(pControl, bPlaySound);
}

// PC 0x0058D760
void CPanelWorldMap::OnSetDefaultArea(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        int nIndex = 0;
        if (m_nViewMode == WORLDMAP_VIEW_AREA)
        {
            for (; nIndex < m_lMapNotes.num; nIndex++)
            {
                if (m_lMapNotes[nIndex].GetVisible())
                {
                    BOOL bValid = m_nCurrentMapNote >= 0 && m_nCurrentMapNote < m_lMapNotes.num;
                    if (bValid && m_lMapNotes[m_nCurrentMapNote].GetVisible())
                    {
                        nIndex = m_nCurrentMapNote;
                    }
                    SetCurrentMapNote(nIndex);
                    SetActiveControl(&m_lMapNotes[nIndex], FALSE);
                    return;
                }
            }
        }
        else
        {
            for (; nIndex < m_lAreas.num; nIndex++)
            {
                if (m_lAreas[nIndex]->m_cButton.m_cBorder.m_cParams.m_cFillImage != "")
                {
                    if (m_nCurrentArea >= 0 && m_nCurrentArea < m_lAreas.num &&
                        m_lAreas[m_nCurrentArea]->m_cButton.m_cBorder.m_cParams.m_cFillImage != "")
                    {
                        nIndex = m_nCurrentArea;
                    }
                    SetCurrentArea(nIndex);
                    SetActiveControl(&m_lAreas[nIndex]->m_cButton, FALSE);
                    return;
                }
            }
        }
    }
}

// PC 0x0058D930
void CPanelWorldMap::OnSetNextArea(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        if (m_nViewMode == WORLDMAP_VIEW_AREA && m_lMapNotes.num)
        {
            int nNote = m_nCurrentMapNote + 1;
            for (int nCount = 0; nCount < m_lMapNotes.num; nCount++, nNote++)
            {
                if (nNote >= m_lMapNotes.num)
                    nNote = 0;
                if (m_lMapNotes[nNote].GetVisible())
                {
                    SetCurrentMapNote(nNote);
                    return;
                }
            }
        }
        else if (m_nViewMode == WORLDMAP_VIEW_WORLD && m_lAreas.num)
        {
            int nArea = m_nCurrentArea + 1;
            for (int nCount = 0; nCount < m_lAreas.num; nCount++, nArea++)
            {
                if (nArea >= m_lAreas.num)
                    nArea = 0;
                if (m_lAreas[nArea]->m_cButton.m_cBorder.m_cParams.m_cFillImage != "")
                {
                    SetCurrentArea(nArea);
                    SetActiveControl(&m_lAreas[m_nCurrentArea]->m_cButton, FALSE);
                    return;
                }
            }
        }
    }
}

// PC 0x0058DAA0
void CPanelWorldMap::OnSetPrevArea(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        if (m_nViewMode == WORLDMAP_VIEW_AREA && m_lMapNotes.num)
        {
            int nNote = m_nCurrentMapNote - 1;
            for (int nCount = 0; nCount < m_lMapNotes.num; nCount++, nNote--)
            {
                if (nNote < 0)
                    nNote = m_lMapNotes.num - 1;
                if (m_lMapNotes[nNote].GetVisible())
                {
                    SetCurrentMapNote(nNote);
                    return;
                }
            }
        }
        else if (m_nViewMode == WORLDMAP_VIEW_WORLD && m_lAreas.num)
        {
            int nArea = m_nCurrentArea - 1;
            for (int nCount = 0; nCount < m_lAreas.num; nCount++, nArea--)
            {
                if (nArea < 0)
                    nArea = m_lAreas.num - 1;
                if (m_lAreas[nArea]->m_cButton.m_cBorder.m_cParams.m_cFillImage != "")
                {
                    SetCurrentArea(nArea);
                    SetActiveControl(&m_lAreas[m_nCurrentArea]->m_cButton, FALSE);
                    return;
                }
            }
        }
    }
}

// Dead code: not in the PC executable
void CPanelWorldMap::Update()
{
    AreaUpdate();
}

// PC 0x0058DC20
void CPanelWorldMap::Draw(float fElapsed)
{
    static int nLastAreaIndex = -2;
    static int nLastMapIndex = -2;
    if (m_bUpdateSelection)
    {
        if (m_nViewMode == WORLDMAP_VIEW_WORLD)
        {
            m_bUpdateSelection = FALSE;
            int nArea = FindClosestArea();
            if (nLastAreaIndex != nArea)
            {
                SetCurrentArea(nArea);
                nLastAreaIndex = nArea;
            }
            nLastMapIndex = -2;
        }
        else if (m_nViewMode == WORLDMAP_VIEW_AREA)
        {
            m_bUpdateSelection = FALSE;
            int nMapNote = FindClosestMapNote();
            if (nLastMapIndex != nMapNote)
            {
                SetCurrentMapNote(nMapNote);
                nLastMapIndex = nMapNote;
            }
            nLastAreaIndex = -2;
        }
    }
    CGuiPanel::Draw(fElapsed);
}

// PC 0x0058DCD0
void CPanelWorldMap::DrawBeforeAllControls(float fElapsed)
{
    m_lblPlayer.SetVisible(FALSE);
    int nNotes = m_lMapNotes.num;
    m_lMapNoteDrawn.SetSize(nNotes);
    for (int nNote = 0; nNote < nNotes; nNote++)
    {
        m_lMapNoteDrawn[nNote] = m_lMapNotes[nNote].GetVisible();
        m_lMapNotes[nNote].SetVisible(FALSE);
    }
    m_bDrawText = m_lblText.GetVisible();
    m_lblText.SetVisible(FALSE);
}

// PC 0x0058DDD0
void CPanelWorldMap::DrawAfterAllControls(float fElapsed)
{
    DrawFogOfWar();
    int nNotes = m_lMapNotes.num;
    for (int nNote = 0; nNote < nNotes; nNote++)
    {
        if (m_lMapNoteDrawn[nNote])
        {
            m_lMapNotes[nNote].SetVisible(TRUE);
            m_lMapNotes[nNote].Draw(fElapsed);
        }
    }
    m_lblPlayerArea.Draw(fElapsed);
    if (m_bDrawText)
    {
        m_lblText.SetVisible(TRUE);
        m_lblText.Draw(fElapsed);
    }
}

// Dead code: not in the PC executable
void CPanelWorldMap::WorldSpaceToWindowSpace(const Vector& vWorld, Vector& vWindow)
{
    CGuiExtent& cExtent = m_lblMapImage.m_cExtent;
    vWindow.m_fX = (float)cExtent.m_nWidth * vWorld.m_fX / (float)m_nWorldWidth + (float)cExtent.m_nLeft;
    vWindow.m_fY = (float)cExtent.m_nHeight * vWorld.m_fY / (float)m_nWorldHeight + (float)cExtent.m_nTop;
}

// PC 0x0058F090
void CPanelWorldMap::AreaUpdate()
{
    if (m_pWorldMapTable == NULL)
    {
        EXOWARNING(FALSE, "worldmapinfo.2DA not loaded.");
    }
    else
    {
        // The size of the world comes from the first row.
        if (m_lAreas.GetSize() <= 0)
        {
            m_pWorldMapTable->GetINTEntry(0, WORLDMAPINFO_COLUMN_RIGHT, &m_nWorldWidth);
            m_pWorldMapTable->GetINTEntry(0, WORLDMAPINFO_COLUMN_BOTTOM, &m_nWorldHeight);
        }
        CExoString sActiveArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetTag();
        CGuiExtent cExtent;
        CGuiExtent cWorldExtent;
        CExoString sUnused;
        Vector vPosition;

        // One button for each area the player may see.
        int nRows = m_pWorldMapTable->GetNumRows() - 1;
        for (int nRow = 1; nRow <= nRows; nRow++)
        {
            CExoString sTag;
            m_pWorldMapTable->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_TAG, &sTag);
            BOOL bActiveArea = sActiveArea.CompareNoCase(sTag);
            if (!m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_SHOW_ON_WORLD) && !bActiveArea)
            {
                continue;
            }

            // Place the button on the world map.
            m_pWorldMapTable->GetFLOATEntry(nRow, WORLDMAPINFO_COLUMN_POSITION_X, &vPosition.m_fX);
            m_pWorldMapTable->GetFLOATEntry(nRow, WORLDMAPINFO_COLUMN_POSITION_Y, &vPosition.m_fY);
            CGuiExtent cMap = m_lblMapImage.m_cExtent;
            Vector vMap;
            vMap.m_fX = (cMap.m_nWidth * vPosition.m_fX / m_nWorldWidth) + cMap.m_nLeft;
            vMap.m_fY = (cMap.m_nHeight * vPosition.m_fY / m_nWorldHeight) + cMap.m_nTop;
            cExtent.m_nLeft = (int)vMap.m_fX - 16;
            cExtent.m_nTop = (int)vMap.m_fY - 16;
            cExtent.m_nWidth = 32;
            cExtent.m_nHeight = 32;

            // The part of the world the area covers.
            cWorldExtent.m_nLeft = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_LEFT);
            cWorldExtent.m_nTop = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_BOTTOM);
            cWorldExtent.m_nWidth = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_RIGHT) - cWorldExtent.m_nLeft;
            cWorldExtent.m_nHeight = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_TOP) - cWorldExtent.m_nTop;
            CWorldMapAreaStorage* pArea = new CWorldMapAreaStorage;

            // The button sits where the area is on the world map.
            pArea->m_cMapExtent = cExtent;
            pArea->m_cWorldExtent = cWorldExtent;
            pArea->m_cButton.SetExtent(cExtent);

            // The name, the tag and the map of the area.
            pArea->m_nNameStrRef = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_AREA_NAME);
            pArea->m_sTag = sTag;
            pArea->m_nRow = nRow;
            pArea->m_bAllowQuickTravel = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_ALLOW_QUICK_TRAVEL);
            pArea->m_bFlipped = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_FLIPPED);
            pArea->m_fFogOfWarAlpha = m_pWorldMapTable->GetFLOATEntry(nRow, WORLDMAPINFO_COLUMN_FOG_ALPHA);

            // The image of the button follows the state of the area.
            CExoString sImage;
            switch (g_pAppBase->GetCampaign()->GetAreaStateByTag(pArea->m_sTag))
            {
                case AREA_STATE_INVISIBLE:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_IMAGE_INVISIBLE, &sImage);
                    break;
                case AREA_STATE_INACTIVE:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_IMAGE_INACTIVE, &sImage);
                    break;
                case AREA_STATE_VISITED:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_IMAGE_VISITED, &sImage);
                    break;
                case AREA_STATE_NOT_VISITED:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_IMAGE_NOT_VISITED, &sImage);
                    break;
                default:
                    EXOWARNING(FALSE, "Invalid Area State");
                    break;
            }
            if (sImage.IsEmpty())
            {
                sImage = "";
            }
            pArea->m_cButton.m_cHilite.m_cParams.SetFillImage(sImage);
            CGuiBorderParams* pBorder = &pArea->m_cButton.m_cBorder.m_cParams;
            pBorder->SetFillMode(GUI_BORDER_FILL_MODE_STRETCH);
            pBorder->SetFillImage(sImage);
            CExoString sAreaMap;
            m_pWorldMapTable->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_MAP, &sAreaMap);
            pArea->m_cAreaMap = sAreaMap;
            AddControl(&pArea->m_cButton);
            pArea->m_cButton.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::OnA);
            pArea->m_cButton.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::OnA);
            pArea->m_cButton.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultButton);
            pArea->m_cButton.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultButton);
            pArea->m_cButton.AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetNextArea);
            pArea->m_cButton.AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetPrevArea);
            pArea->m_cButton.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnterArea);
            pArea->m_cButton.SetUserData(m_lAreas.GetSize());
            m_lAreas.Add(pArea);
            if (bActiveArea)
            {
                m_nPlayerArea = m_lAreas.GetSize() - 1;
            }
        }
        if (m_nPlayerArea == -1)
        {
            m_nPlayerArea = 0;
        }
        BringControlToFront(&m_lblSelect);
        BringControlToFront(&m_lblAreaMap);
    }
}

// PC 0x0058BF60
void CPanelWorldMap::OnLegend(CGuiControl* pControl, long nParam)
{
    if (!(m_btnLegend.m_cBorder.m_cParams.m_fHilightAlpha < 1.0f) &&
        (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) &&
        m_nViewMode == WORLDMAP_VIEW_AREA)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MAP_LEGEND, 0);
    }
}

// PC 0x0058EF90
void CPanelWorldMap::OnA(CGuiControl* pControl, long nParam)
{
    if (m_nViewMode != WORLDMAP_VIEW_AREA && (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo))
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetArea();
        if (m_lAreas[m_nCurrentArea]->m_sTag == pArea->GetTag())
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pConfirmation = m_pManager->AsWarriorsManager()->GetConfirmation();
            pConfirmation->SetTextLabel(STRREF_ALREADY_IN_AREA);
            pConfirmation->HideCancelButton(TRUE);
        }
        else
        {
            DisplayConfirmationGui(pControl, nParam);
        }
    }
}

// PC 0x0058DEE0
void CPanelWorldMap::DisplayConfirmationGui(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (!m_bTravelFromRing)
        {
            DisplayErrorMessage(0);
            return;
        }
        int nState = g_pAppBase->GetCampaign()->GetAreaStateByTag(m_lAreas[m_nCurrentArea]->m_sTag);
        if (nState == AREA_STATE_VISITED || nState == AREA_STATE_NOT_VISITED)
        {
            CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_CONFIRM_TRAVEL, TRUE, 0);
            CExoString sName = g_pAppBase->GetTlkTable()->GetSimpleString(m_lAreas[m_nCurrentArea]->m_nNameStrRef, TRUE, 0);
            CExoString sText;
            sText.Format(sFormat.CStr(), sName.CStr());
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pConfirmation = m_pManager->AsWarriorsManager()->GetConfirmation();
            pConfirmation->SetTextLabel(sText);
            pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::TravelToArea);
            pConfirmation->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::TravelToArea);
        }
        else
        {
            DisplayErrorMessage(0);
        }
    }
}

// Dead code: not in the PC executable
void CPanelWorldMap::OnX(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_nViewMode != WORLDMAP_VIEW_AREA)
    {
        FindArea(pControl, nParam);
    }
}

// Dead code: not in the PC executable
void CPanelWorldMap::FindArea(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_AREA_SELECT, 0);
    CPanelAreaSelect* pPanel = (CPanelAreaSelect*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_AREA_SELECT);
    int nAreas = m_lAreas.num;
    for (int nArea = 0; nArea < nAreas; nArea++)
    {
        unsigned short nState = g_pAppBase->GetCampaign()->GetAreaStateByTag(m_lAreas[nArea]->m_sTag);
        if (nState == AREA_STATE_VISITED || nState == AREA_STATE_NOT_VISITED)
        {
            pPanel->AddArea(m_lAreas[nArea]->m_nNameStrRef, nArea, m_lAreas[nArea]->m_cButton.m_cBorder.m_cParams.m_cFillImage);
        }
    }
    pPanel->RefreshList();
    pPanel->SetDefaultArea(m_nCurrentArea);
}

// PC 0x0058C470
void CPanelWorldMap::DisplayErrorMessage(STRREF nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    pConfirmation->SetTextLabel(STRREF_CANNOT_TRAVEL);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::OnErrorMessageConfirmation);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::OnErrorMessageConfirmation);
    pConfirmation->HideCancelButton(TRUE);
}

// PC 0x0058E0E0
void CPanelWorldMap::DisplayAreaMap(BOOL bShow, BOOL bAnimate, int nArea)
{
    if (nArea >= 0 && nArea < m_lAreas.num)
    {
        float fDuration = 0.25f;
        if (!bAnimate)
            fDuration = 0.0f;
        CGuiExtent cExtent = m_lAreas[nArea]->m_cButton.m_cExtent;
        int nNotes = m_lMapNotes.num;
        if (bShow)
        {
            m_lblAreaMap.m_cBorder.SetFillImage(m_lAreas[nArea]->m_cAreaMap);
            if (m_lAreas[nArea]->m_bFlipped)
                m_lblAreaMap.m_cBorder.m_cParams.m_fRotation = 180.0f;
            m_lblAreaMap.m_cBorder.m_bShrinkFill = TRUE;
            m_lblTextNA.SetVisible(!m_lAreas[nArea]->m_cAreaMap.IsValid());
            m_lblTitleArea.m_cText.m_cParams.SetStrRef(m_lAreas[nArea]->m_nNameStrRef);
            m_lblAreaMap.m_cEventScheduler.AddEventMove(m_lblAreaMap.m_cExtent, cExtent, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblAreaMap.m_cEventScheduler.AddEventMove(cExtent, m_cAreaMapExtent, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblAreaMap.AddEventFade(0.0f, 1.0f, 0.1f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblTitleArea.AddEventFade(0.0f, 1.0f, 0.1f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);

            CExoString sActiveArea;
            CExoString sTag;
            sActiveArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetTag();
            m_pWorldMapTable->GetCExoStringEntry(nArea + 1, "Tag", &sTag);
            m_nAreaMapShown = sTag.CompareNoCase(sActiveArea) ? 1 : 2;
            if (m_nPlayerArea == nArea)
                PlacePlayerInArea();
            m_bUpdateSelection = TRUE;
            m_lblPlayerArea.AddEventFade(0.0f, 1.0f, 1.0f, 0.0f, fDuration, GUI_EVENT_TYPE_REPLACE);
            BOOL bExplored = !m_lAreas[m_nPlayerArea]->IsExplored();
            if (!m_lblTextNA.GetVisible())
            {
                for (int nNote = 0; nNote < nNotes; nNote++)
                {
                    if (bExplored || IsMapNoteExploredTo(nNote))
                            m_lMapNotes[nNote].AddEventFade(0.0f, 1.0f, 1.0f, 0.0f, fDuration, GUI_EVENT_TYPE_REPLACE);
                }
            }
            m_btnLegend.AddEventFade(0.3f, 1.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_btnLegend.SetHilightOnOver(TRUE);
            m_btnLegend.SetMouseClicks(TRUE);
            m_btnBack.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnToggle);
            m_btnBack.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnLegend);
            m_btnToggle.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnLegend);
            m_btnToggle.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnBack);
            m_btnLegend.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnBack);
            m_btnLegend.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnToggle);
            for (int nLabel = 0; nLabel < m_lMapNotes.num; nLabel++)
            {
                m_lMapNotes[nLabel].AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultButton);
                m_lMapNotes[nLabel].AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultButton);
                m_lMapNotes[nLabel].AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetNextArea);
                m_lMapNotes[nLabel].AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetPrevArea);
                m_lMapNotes[nLabel].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnter);
            }
        }
        else
        {
            m_lblTextNA.SetVisible(FALSE);
            m_lblAreaMap.m_cEventScheduler.AddEventMove(s_cMapCoords, m_lAreas[nArea]->m_cMapExtent, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblAreaMap.AddEventFade(1.0f, 0.0f, 0.1f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblTitleArea.AddEventFade(1.0f, 0.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblPlayerArea.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            for (int nNote = 0; nNote < nNotes; nNote++)
                m_lMapNotes[nNote].m_cEventScheduler.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        }
    }
}

// PC 0x0058C4E0
BOOL CPanelWorldMap::IsMapNoteExploredTo(int nMapNote)
{
    if (nMapNote >= 0 && nMapNote < m_lMapNotes.num)
    {
    unsigned int nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(m_lAreas[m_nCurrentArea]->m_sTag);
    unsigned long nIndex = m_lMapNotes[nMapNote].GetUserData();
    Vector vPosition(0.0f, 0.0f, 0.0f);
    if (nMapNote >= m_nNumWaypointNotes)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_CREATURE, nIndex, TRUE);
        if (pObject == NULL)
            return TRUE;
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature == NULL || !pCreature->IsActive())
            return TRUE;
        vPosition = pCreature->m_cPositional.m_vPosition;
    }
    else
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_WAYPOINT, nIndex, TRUE);
        if (pObject == NULL)
            return TRUE;
        CWaypoint* pWaypoint = pObject->AsCWaypoint();
        if (pWaypoint == NULL || !pWaypoint->GetMapNoteDisplay())
            return TRUE;
        vPosition = pWaypoint->m_cPositional.m_vPosition;
    }
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea == NULL)
    {
        return FALSE;
    }
    return pArea->GetFOWCellWorldSpace(vPosition) != FALSE;
}
return TRUE;
}

// PC 0x0058E6E0
void CPanelWorldMap::DisplayWorldMap(BOOL bShow, BOOL bAnimate)
{
    float fDuration = bAnimate ? 0.25f : 0.0f;
    float fDelay = fDuration * 0.25f;
    CGuiExtent cExtent = m_lblMapImage.m_cExtent;
    if (bShow)
    {
        m_lblMapImage.AddEventFade(0.0f, 1.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblBackground.AddEventFade(0.0f, 1.0f, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblSelect.AddEventFade(0.0f, 1.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        FadeWorldMapAreas(TRUE, fDuration);
        m_lblMapImage.m_cEventScheduler.AddEventMove(cExtent, s_cMapCoords, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_nAreaMapShown = 0;
        int nX;
        int nY;
        GetAreaCoords(m_nCurrentArea, &nX, &nY);
        CGuiExtent cPlayer = m_lblPlayer.m_cExtent;
        cPlayer.m_nLeft = nX - (cPlayer.m_nWidth >> 1);
        cPlayer.m_nTop = nY - (cPlayer.m_nHeight >> 1);
        m_lblPlayer.SetExtent(cPlayer);
        m_nPlayerX = nX;
        m_nPlayerY = nY;
        m_bUpdateSelection = TRUE;
        m_btnLegend.AddEventFade(1.0f, 0.3f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnLegend.SetIgnoreMouse(TRUE);
        m_btnToggle.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnBack);
        m_btnToggle.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnBack);
        m_btnBack.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnToggle);
        m_btnBack.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnToggle);
    }
    else
    {
        m_lblMapImage.AddEventFade(1.0f, 0.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblBackground.AddEventFade(1.0f, 0.0f, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblSelect.AddEventFade(1.0f, 0.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        FadeWorldMapAreas(FALSE, fDelay);
        m_lblMapImage.m_cEventScheduler.AddEventMove(cExtent, CGuiExtent(-640, -480, 1920, 1440), fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x0058C660
void CPanelWorldMap::FadeWorldMapAreas(BOOL bShow, float fDelay)
{
    float fFrom;
    float fTo;
    if (bShow)
    {
        fFrom = 0.0f;
        fTo = 1.0f;
    }
    else
    {
        fFrom = 1.0f;
        fTo = 0.0f;
    }
    int nAreas = m_lAreas.num;
    for (int nArea = 0; nArea < nAreas; nArea++)
    {
        m_lAreas[nArea]->m_cButton.m_cEventScheduler.AddEventFade(fFrom, fTo, 0.1f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x0058C700
int CPanelWorldMap::FindClosestArea()
{
    if (m_lAreas.num <= 0)
    {
        return -1;
    }
    int nClosest = 0;
    int nClosestDistance = 0x7fffffff;
    int nAreas = m_lAreas.num;
    for (int nArea = 0; nArea < nAreas; nArea++)
    {
        if (g_pAppBase->GetCampaign()->GetAreaStateByTag(m_lAreas[nArea]->m_sTag) != AREA_STATE_INVISIBLE)
        {
            CGuiExtent cExtent = m_lAreas[nArea]->m_cMapExtent;
            int nDX = m_nPlayerX - (cExtent.m_nWidth >> 1) - cExtent.m_nLeft;
            int nDY = m_nPlayerY - (cExtent.m_nHeight >> 1) - cExtent.m_nTop;
            int nDistance = nDX * nDX + nDY * nDY;
            if (nDistance < nClosestDistance)
            {
                nClosest = nArea;
                nClosestDistance = nDistance;
            }
        }
    }
    if (nClosestDistance > 900)
        nClosest = -1;
    return nClosest;
}

// PC 0x0058C820
int CPanelWorldMap::FindClosestMapNote()
{
    int nNotes = m_lMapNotes.num;
    if (nNotes <= 0)
    {
        return -1;
    }
    int nClosest = 0;
    int nClosestDistance = 0x7fffffff;
    for (int nNote = 0; nNote < nNotes; nNote++)
    {
        CGuiExtent cExtent = m_lMapNotes[nNote].m_cExtent;
        int nDX = m_nPlayerX - (cExtent.m_nWidth >> 1) - cExtent.m_nLeft;
        int nDY = m_nPlayerY - (cExtent.m_nHeight >> 1) - cExtent.m_nTop;
        int nDistance = nDX * nDX + nDY * nDY;
        if (nDistance < nClosestDistance)
        {
            nClosest = nNote;
            nClosestDistance = nDistance;
        }
    }
    if (nClosestDistance > 700)
        nClosest = -1;
    return nClosest;
}

// PC 0x0058C900
void CPanelWorldMap::SetCurrentArea(int nArea)
{
    if (nArea == -1)
    {
        m_lblText.SetVisible(FALSE);
        return;
    }
    if (nArea < m_lAreas.num)
    {
        m_lblText.SetVisible(TRUE);
        CGuiExtent cArea = m_lAreas[nArea]->m_cMapExtent;
        CGuiExtent cSelect = m_lblSelect.m_cExtent;
        cSelect.m_nLeft = cArea.m_nLeft - 4;
        cSelect.m_nTop = cArea.m_nTop - 4;
        m_lblSelect.SetExtent(cSelect);
        m_bFlipped = m_lAreas[nArea]->m_bFlipped;
        CGuiExtent cText;
        m_lblText.m_cText.m_cParams.SetStrRef(m_lAreas[nArea]->m_nNameStrRef);
        cText.m_nTop = cSelect.m_nTop + cSelect.m_nHeight;
        int nWidth = m_lblText.m_cText.GetIdealWidth(TRUE);
        if (nWidth > 200)
            nWidth = 200;
        cText.m_nWidth = nWidth + 2 * m_lblText.m_cBorder.m_cParams.GetBorderDim();
        m_lblText.SetExtent(cText);
        cText.m_nHeight = m_lblText.m_cText.GetIdealHeight(cText.m_nWidth) + 2 * m_lblText.m_cBorder.m_cParams.GetBorderDim();
        cText.m_nLeft = cSelect.m_nLeft + (cSelect.m_nWidth >> 1) - (cText.m_nWidth >> 1);
        m_lblText.SetExtent(cText);
        if (cText.m_nLeft + cText.m_nWidth > m_cExtent.m_nWidth)
        {
            cText.m_nLeft = m_cExtent.m_nWidth - cText.m_nWidth;
            m_lblText.SetExtent(cText);
        }
        else if (cText.m_nLeft < 0)
        {
            cText.m_nLeft = 0;
            m_lblText.SetExtent(cText);
        }
        m_nCurrentArea = nArea;
    }
}

// PC 0x0058CB30
void CPanelWorldMap::SetCurrentMapNote(int nMapNote)
{
    if (nMapNote == -1)
    {
        m_lblText.SetVisible(FALSE);
        return;
    }
    if (nMapNote < m_lMapNotes.num)
    {
        if (m_lAreas[m_nPlayerArea]->IsExplored() && !IsMapNoteExploredTo(nMapNote))
        {
            m_lblText.SetVisible(FALSE);
            return;
        }
        m_lblText.SetVisible(TRUE);
        CGuiExtent cNote = m_lMapNotes[nMapNote].m_cExtent;
        CExoLocString lsName;
        unsigned long nIndex = m_lMapNotes[nMapNote].GetUserData();
        unsigned int nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(m_lAreas[m_nCurrentArea]->m_sTag);
        if (nMapNote >= m_nNumWaypointNotes)
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_CREATURE, nIndex, TRUE);
            if (pObject == NULL)
                return;
            CCreature* pCreature = pObject->AsCCreature();
            if (pCreature == NULL || !pCreature->IsActive())
                return;
            lsName = pCreature->GetFullName();
        }
        else
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_WAYPOINT, nIndex, TRUE);
            if (pObject == NULL)
                return;
            CWaypoint* pWaypoint = pObject->AsCWaypoint();
            if (pWaypoint == NULL || !pWaypoint->GetMapNoteDisplay())
                return;
            lsName = pWaypoint->GetMapNote();
        }
        CGuiExtent cText;
        m_lblText.m_cText.m_cParams.SetText(lsName.GetString(0));
        cText.m_nTop = cNote.m_nHeight + cNote.m_nTop;
        int nWidth = m_lblText.m_cText.GetIdealWidth(TRUE);
        if (nWidth > 200)
            nWidth = 200;
        cText.m_nWidth = nWidth + 2 * m_lblText.m_cBorder.m_cParams.GetBorderDim();
        m_lblText.SetExtent(cText);
        cText.m_nHeight = m_lblText.m_cText.GetIdealHeight(cText.m_nWidth) + 2 * m_lblText.m_cBorder.m_cParams.GetBorderDim();
        cText.m_nLeft = cNote.m_nLeft + (cNote.m_nWidth >> 1) - (cText.m_nWidth >> 1);
        m_lblText.SetExtent(cText);
        if (cText.m_nLeft + cText.m_nWidth > m_cExtent.m_nWidth)
        {
            cText.m_nLeft = m_cExtent.m_nWidth - cText.m_nWidth;
            m_lblText.SetExtent(cText);
        }
        else if (cText.m_nLeft < 0)
        {
            cText.m_nLeft = 0;
            m_lblText.SetExtent(cText);
        }
        m_nCurrentMapNote = nMapNote;
    }
}

// PC 0x0058E950
void CPanelWorldMap::OnSwapViewButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        switch (m_nViewMode)
        {
        case WORLDMAP_VIEW_WORLD:
            DisplayAreaMap(TRUE, TRUE, m_nPlayerArea);
            DisplayWorldMap(FALSE, TRUE);
            m_nViewMode = WORLDMAP_VIEW_AREA;
            m_btnToggle.m_cText.m_cParams.SetStrRef(STRREF_WORLD);
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_WORLD_MAP);
            break;
        case WORLDMAP_VIEW_AREA:
            DisplayAreaMap(FALSE, TRUE, m_nPlayerArea);
            DisplayWorldMap(TRUE, TRUE);
            m_nViewMode = WORLDMAP_VIEW_WORLD;
            m_btnToggle.m_cText.m_cParams.SetStrRef(STRREF_AREA);
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_AREA_MAP);
            break;
        }
    }
}

// PC 0x0058BFB0
void CPanelWorldMap::OnEnterArea(CGuiControl* pControl, long nParam)
{
    CGuiButton* pButton = pControl->AsButton();
    if (pButton)
        m_nCurrentArea = pButton->GetUserData();
}

// PC 0x0058BFD0
void CPanelWorldMap::MovePlayerIcon(int nX, int nY, BOOL bAbsolute)
{
    m_bUpdateSelection = TRUE;
    m_nPlayerX = nX + (bAbsolute == FALSE) * m_nPlayerX;
    m_nPlayerY = nY + (bAbsolute == FALSE) * m_nPlayerY;
    if (m_bMoveCursor)
    {
        SetCursorPos((int)(g_nScreenWidth * m_nPlayerX / 640.0f), (int)(g_nScreenHeight * m_nPlayerY / 480.0f));
    }
    m_bMoveCursor = FALSE;
    CGuiExtent cExtent = m_lblPlayer.m_cExtent;
    cExtent.m_nLeft = m_nPlayerX;
    cExtent.m_nTop = m_nPlayerY;
    m_lblPlayer.SetExtent(cExtent);
}

// Dead code: not in the PC executable
void CPanelWorldMap::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_nViewMode == WORLDMAP_VIEW_WORLD)
    {
        SnapToArea();
        CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_CONFIRM_TRAVEL, TRUE, 0);
        CExoString sName = g_pAppBase->GetTlkTable()->GetSimpleString(m_lAreas[m_nCurrentArea]->m_nNameStrRef, TRUE, 0);
        CExoString sText;
        sText.Format(sFormat.CStr(), sName.CStr());
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirmation = m_pManager->AsWarriorsManager()->GetConfirmation();
        pConfirmation->SetTextLabel(sText);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::TravelToArea);
        pConfirmation->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::TravelToArea);
    }
}

// Dead code: not in the PC executable
void CPanelWorldMap::SnapToArea()
{
    int nLeft = m_lblPlayer.m_cExtent.m_nLeft;
    int nTop = m_lblPlayer.m_cExtent.m_nTop;
    CWorldMapAreaStorage* pArea = m_lAreas[m_nCurrentArea];
    MovePlayerIcon(pArea->m_cMapExtent.m_nLeft - nLeft, pArea->m_cMapExtent.m_nTop - nTop, FALSE);
}

// Dead code: not in the PC executable
void CPanelWorldMap::OnBackButton(CGuiControl* pControl, long nParam)
{
}

// Dead code: not in the PC executable
void CPanelWorldMap::ApplyGravity(int nArea, int nCount)
{
    static int nLastArea = -1;
    static int nLastCount = -1;
    static int nSpeed = 1;
    int nX = 0;
    int nY = 0;

    if (nArea == nLastArea && nCount < 900 && nCount < nLastCount)
    {
        int nLeft = m_lAreas[nArea]->m_cMapExtent.m_nLeft + 16;
        int nTop = m_lAreas[nArea]->m_cMapExtent.m_nTop + 16;

        if (m_nPlayerX < nLeft)
        {
            nX = m_nPlayerX + nSpeed > nLeft ? nLeft - m_nPlayerX : nSpeed;
        }
        else if (m_nPlayerX > nLeft)
        {
            nX = m_nPlayerX - nSpeed < nLeft ? nLeft - m_nPlayerX : -nSpeed;
        }
        if (m_nPlayerY < nTop)
        {
            nY = m_nPlayerY + nSpeed > nTop ? nTop - m_nPlayerY : nSpeed;
        }
        else if (m_nPlayerY > nTop)
        {
            nY = m_nPlayerY - nSpeed < nTop ? nTop - m_nPlayerY : -nSpeed;
        }
        MovePlayerIcon(nX, nY, FALSE);
    }
    nLastArea = nArea;
    nLastCount = nCount;
    if (nX != 0 || nY != 0)
    {
        if (nSpeed < 4)
        {
            nSpeed++;
        }
    }
    else
    {
        nSpeed = 1;
    }
}

// PC 0x0058EA20
void CPanelWorldMap::SetToArea(CExoString sArea)
{
    if (sArea.GetLength() > 0)
    {
        int nAreas = m_lAreas.num;
        for (int nArea = 0; nArea < nAreas; nArea++)
        {
            if (sArea.CompareNoCase(m_lAreas[nArea]->m_sTag))
                SetToArea(nArea);
        }
    }
}

// The folded twin of CPanelConfirmation's close handler (PC 0x005562F0)
void CPanelWorldMap::OnErrorMessageConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
}

// PC 0x0058CE70
void CPanelWorldMap::SetToArea(int nArea)
{
    SetCurrentArea(nArea);
}

// PC 0x0058CE80
void CPanelWorldMap::DrawFogOfWar()
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea && m_pFogOfWar && m_nAreaMapShown &&
        !(pArea->m_fFogOfWarScaleX <= 0.0f) && !(pArea->m_fFogOfWarScaleY <= 0.0f))
    {
        Vector vColor(0.0f, 0.0f, 0.0f);
        CGuiExtent cExtent;
        cExtent = m_lblAreaMap.m_cBorder.GetInnerExtent();
        AurGUIDrawData cData;
        cData.SetExtent(cExtent.m_nLeft, cExtent.m_nTop, cExtent.m_nWidth, cExtent.m_nHeight);
        cData.SetTransforms(CAurGUIImage::GUI_IMAGE_MAPPING_MIRRORED, m_bFlipped ? 180.0f : 0.0f, false);
        cData.SetColor(vColor, m_lAreas[m_nPlayerArea]->m_fFogOfWarAlpha);
        m_pFogOfWar->Draw(cData);
    }
}

// PC 0x0058C0F0
void CPanelWorldMap::OnPlayerMovementX(CGuiControl* pControl, long nParam)
{
    static float fMoveInPixels = g_fWorldMapMovePerFrame;
    static float fMoveThisCycle = 0.0f;
    static int nSpeedUpCount = 0;

    fMoveThisCycle += fMoveInPixels;
    if (fMoveThisCycle >= 1.0f)
    {
        switch (nParam)
        {
        case 1:
        case 3:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(2 * (int)fMoveThisCycle, 0, FALSE);
            nSpeedUpCount++;
            break;
        case -3:
        case -1:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(-2 * (int)fMoveThisCycle, 0, FALSE);
            nSpeedUpCount++;
            break;
        case -2:
        case 2:
            nSpeedUpCount = 0;
            fMoveInPixels = g_fWorldMapMovePerFrame;
            m_bMoveCursor = FALSE;
            break;
        }
        fMoveThisCycle = 0.0f;
    }
    if (nSpeedUpCount >= g_fWorldMapSpeedUpCount)
    {
        nSpeedUpCount = 0;
        if (fMoveInPixels < g_fWorldMapSpeedUpMax)
            fMoveInPixels += g_fWorldMapSpeedUpAmount;
    }
}

// PC 0x0058CFB0
void CPanelWorldMap::TravelToArea(CGuiControl* pControl, long nParam)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sUnused;
    CExoString sWaypoint("start");
    CExoString sScript("j96_map_travel");
    g_pAppBase->SetLastWorldMapDestination(m_lAreas[m_nCurrentArea]->m_sTag);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_IN_GAME_LOOP);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
    pVirtualMachine->RunScript(&sScript, g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetId(), TRUE);
}

// PC 0x0058C260
void CPanelWorldMap::OnPlayerMovementY(CGuiControl* pControl, long nParam)
{
    static float fMoveInPixels = g_fWorldMapMovePerFrame;
    static float fMoveThisCycle = 0.0f;
    static int nSpeedUpCount = 0;

    fMoveThisCycle += fMoveInPixels;
    if (fMoveThisCycle >= 1.0f)
    {
        switch (nParam)
        {
        case 1:
        case 3:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(0, -2 * (int)fMoveThisCycle, FALSE);
            nSpeedUpCount++;
            break;
        case -3:
        case -1:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(0, 2 * (int)fMoveThisCycle, FALSE);
            nSpeedUpCount++;
            break;
        case -2:
        case 2:
            nSpeedUpCount = 0;
            fMoveInPixels = g_fWorldMapMovePerFrame;
            m_bMoveCursor = FALSE;
            break;
        }
        fMoveThisCycle = 0.0f;
    }
    if (nSpeedUpCount >= g_fWorldMapSpeedUpCount)
    {
        nSpeedUpCount = 0;
        if (fMoveInPixels < g_fWorldMapSpeedUpMax)
            fMoveInPixels += g_fWorldMapSpeedUpAmount;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0058D0F0
void CPanelWorldMap::PlacePlayerInArea()
{
    if (m_pWorldMapTable == NULL)
    {
        EXOWARNING(FALSE, "worldmapinfo.2DA not loaded.");
        return;
    }

    // The row of the area in worldmapinfo.2DA.
    int nRow = m_lAreas[m_nCurrentArea]->m_nRow;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();

    // Where the player stands inside the area.
    EXOWARNING(pPlayer, "CPanelWorldMap::PlacePlayerInArea - PlayerCreature is NULL");
    Vector vPosition = pPlayer->m_cPositional.m_vPosition;
    CGuiExtent cMap = m_cAreaMapExtent;
    int nMinX = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_LEFT);
    int nMaxY = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_TOP);
    int nMinY = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_BOTTOM);
    CGuiExtent cWorld;
    cWorld.m_nWidth = m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_RIGHT) - nMinX;
    cWorld.m_nHeight = nMaxY - m_pWorldMapTable->GetINTEntry(nRow, WORLDMAPINFO_COLUMN_BOTTOM);
    float fX = (vPosition.m_fX - nMinX) / cWorld.m_nWidth;
    float fY = (vPosition.m_fY - nMinY) / cWorld.m_nHeight;
    if (m_lAreas[m_nCurrentArea]->m_bFlipped)
    {
        fX = 1.0f - fX;
        fY = 1.0f - fY;
    }
    int nX = cMap.m_nLeft + (int)(cMap.m_nWidth * fX);
    int nY = cMap.m_nTop + (int)((1.0f - fY) * cMap.m_nHeight);
    CGuiExtent cArea = m_lblPlayerArea.m_cExtent;
    cArea.m_nLeft = nX - (cArea.m_nWidth >> 1);
    cArea.m_nTop = nY - (cArea.m_nHeight >> 1);
    CGuiExtent cPlayer = m_lblPlayer.m_cExtent;
    cPlayer.m_nLeft = nX - (cPlayer.m_nWidth >> 1);
    cPlayer.m_nTop = nY - (cPlayer.m_nHeight >> 1);
    m_lblPlayerArea.SetExtent(cArea);
    m_nPlayerX = nX;
    m_nPlayerY = nY;
    m_lblPlayer.SetExtent(cPlayer);
    Vector vOrientation = pPlayer->m_cPositional.GetOrientation();
    float fYaw = Yaw(vOrientation);
    if (m_lAreas[m_nCurrentArea]->m_bFlipped)
        fYaw = fYaw + 180.0f;
    m_lblPlayerArea.m_cBorder.m_cParams.m_fRotation = fYaw;
}

// PC 0x0058EAE0
void CPanelWorldMap::ShowWorldMap()
{
    OnSwapViewButton(NULL, 1);
    m_bTravelFromRing = TRUE;
}

// PC 0x0058F7E0
void CPanelWorldMap::GetAreaMapNotes(CExoString sArea)
{
    CExoArrayList<int> lWaypoints;
    unsigned int nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(sArea);
    unsigned int nCount = g_pAppBase->GetCampaign()->GetListSize(nArea, OBJECT_TYPE_WAYPOINT, TRUE);
    unsigned long nIndex;
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_WAYPOINT, nIndex, TRUE);
        if (pObject->AsCWaypoint() && pObject->AsCWaypoint()->GetMapNoteEnabled() &&
            pObject->AsCWaypoint()->GetMapNoteDisplay())
        {
            lWaypoints.Add(nIndex);
        }
    }
    CExoArrayList<int> lCreatures;
    nCount = g_pAppBase->GetCampaign()->GetListSize(nArea, OBJECT_TYPE_CREATURE, TRUE);
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_CREATURE, nIndex, TRUE);
        if (pObject->AsCCreature() && pObject->AsCCreature()->m_bPlotGiver && pObject->IsActive())
        {
            if (!pObject->AsCCreature()->GetIsStunnedOrKnockedDown())
                lCreatures.Add(nIndex);
        }
    }
    m_bFlipped = m_lAreas[m_nPlayerArea]->m_bFlipped;
    int nNumNotes = lWaypoints.GetSize() + lCreatures.GetSize();
    m_nNumWaypointNotes = lWaypoints.GetSize();
    m_lMapNotes.SetSize(nNumNotes);
    unsigned int nNote;
    for (nNote = 0; nNote < (unsigned int)lWaypoints.GetSize(); nNote++)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_WAYPOINT, lWaypoints[nNote], TRUE);
        if (!pObject->AsCWaypoint()->GetMapNoteDisplay())
        {
            continue;
        }
        m_lMapNotes[nNote].Initialize(m_lblMapNote.m_cExtent, &m_lblMapNote);
        m_lMapNotes[nNote].SetUserData(lWaypoints[nNote]);
        CGuiExtent cExtent = m_lblMapNote.m_cExtent;
        cExtent.m_nLeft = (int)pObject->AsCWaypoint()->m_cPositional.m_vPosition.m_fX;
        cExtent.m_nTop = (int)pObject->AsCWaypoint()->m_cPositional.m_vPosition.m_fY;
        cExtent = ConvertAreaToScreen(cExtent);
        m_lMapNotes[nNote].SetExtent(cExtent);
        CResRef cIcon = pObject->AsCWaypoint()->GetMapNoteIcon();
        if (cIcon.GetLength() <= 0)
            cIcon = "ui_mp_reg";
        m_lMapNotes[nNote].m_cBorder.GetParams().SetFillImage(cIcon);
        AddControl(&m_lMapNotes[nNote]);
    }
    for (nNote = 0; nNote < (unsigned int)lCreatures.GetSize(); nNote++)
    {
        int nLabel = lWaypoints.GetSize() + nNote;
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_CREATURE, lCreatures[nNote], TRUE);
        m_lMapNotes[nLabel].Initialize(m_lblMapNote.m_cExtent, &m_lblMapNote);
        m_lMapNotes[nLabel].SetUserData(lCreatures[nNote]);
        CGuiExtent cExtent = m_lblMapNote.m_cExtent;
        cExtent.m_nLeft = (int)pObject->AsCCreature()->m_cPositional.m_vPosition.m_fX;
        cExtent.m_nTop = (int)pObject->AsCCreature()->m_cPositional.m_vPosition.m_fY;
        cExtent = ConvertAreaToScreen(cExtent);
        m_lMapNotes[nLabel].SetExtent(cExtent);
        m_lMapNotes[nLabel].m_cBorder.GetParams().SetFillImage("ui_mp_plot");
        AddControl(&m_lMapNotes[nLabel]);
    }
    unsigned int nNotes = m_lMapNotes.GetSize();
    for (unsigned int nLabel = 0; nLabel < nNotes; nLabel++)
        m_lMapNotes[nLabel].SetVisible(FALSE);
}

// PC 0x0058C3D0
void CPanelWorldMap::OnMouseMove(CGuiControl* pControl, long nParam)
{
    if (!m_bMoveCursor)
    {
        int* pPosition = (int*)nParam;
        MovePlayerIcon(pPosition[0], pPosition[1], TRUE);
    }
}

// PC 0x0058D470
void CPanelWorldMap::GetAreaCoords(int nArea, int* pX, int* pY)
{
    if (pX || pY)
    {
        CGuiExtent cExtent = m_lAreas[m_nCurrentArea]->m_cMapExtent;
        if (pX)
            *pX = cExtent.m_nLeft + (cExtent.m_nWidth >> 1);
        if (pY)
            *pY = cExtent.m_nTop + (cExtent.m_nHeight >> 1);
    }
}

// PC 0x0058D4F0
CGuiExtent CPanelWorldMap::ConvertAreaToScreen(CGuiExtent& cExtent)
{
    CGuiExtent cWorld = m_lAreas[m_nCurrentArea]->m_cWorldExtent;
    float fX = (float)(cExtent.m_nLeft - cWorld.m_nLeft) / cWorld.m_nWidth;
    if (m_bFlipped)
        fX = 1.0f - fX;
    int nX = m_cAreaMapExtent.m_nLeft + (int)(m_cAreaMapExtent.m_nWidth * fX);
    float fY = (float)(cExtent.m_nTop - cWorld.m_nTop) / cWorld.m_nHeight;
    if (m_bFlipped)
        fY = 1.0f - fY;
    int nY = m_cAreaMapExtent.GetBottom() - (int)(m_cAreaMapExtent.m_nHeight * fY);
    CGuiExtent cScreen(nX, nY, cExtent.m_nWidth, cExtent.m_nHeight);
    cScreen.m_nLeft -= cScreen.m_nWidth >> 1;
    cScreen.m_nTop -= cScreen.m_nHeight >> 1;
    return cScreen;
}

void CPanelWorldMap::InitClouds()
{
    m_lClouds.RemoveAll(FALSE);
    m_lClouds.SetSize(WORLDMAP_NUM_CLOUDS);
    for (int i = 0; i < WORLDMAP_NUM_CLOUDS; i++)
    {
        m_lClouds[i].Initialize(m_lblCloud.m_cExtent, &m_lblCloud);
        AddControl(&m_lClouds[i]);
    }
}

// PC 0x0058D620
CGuiExtent CPanelWorldMap::GetMaxScreenSize(int nArea)
{
    int nWorldWidth = m_lAreas[nArea]->m_cWorldExtent.m_nWidth;
    int nWorldHeight = m_lAreas[nArea]->m_cWorldExtent.m_nHeight;
    float fScale = min(s_cMapCoords.m_nWidth / (float)nWorldWidth, s_cMapCoords.m_nHeight / (float)nWorldHeight);

    CGuiExtent cExtent;
    cExtent.m_nWidth = (int)(nWorldWidth * fScale);
    cExtent.m_nHeight = (int)(nWorldHeight * fScale);
    cExtent.m_nLeft = s_cMapCoords.m_nLeft + (s_cMapCoords.m_nWidth >> 1) - (cExtent.m_nWidth >> 1);
    cExtent.m_nTop = s_cMapCoords.m_nTop + (s_cMapCoords.m_nHeight >> 1) - (cExtent.m_nHeight >> 1);
    return cExtent;
}
