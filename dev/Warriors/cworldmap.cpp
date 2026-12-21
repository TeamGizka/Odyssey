// cworldmap.cpp: the world map page of the in-game ring
#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "cguimanager.h"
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

static int s_bStartInAreaMap = 1;
float g_fWorldMapMovePerFrame = 2.25f;
float g_fWorldMapSpeedUpCount = 15.0f;
float g_fWorldMapSpeedUpMax = 2.25f;
static CGuiExtent s_cMapCoords(63, 129, 512, 256);
static int s_nLastMapNote = -2;
static int s_nLastArea = -2;
float g_fWorldMapSpeedUpAmount;

// PC 0x0058FFE0
CPanelWorldMap::CPanelWorldMap(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bUpdateSelection = TRUE;
    m_nPlayerArea = -1;
    m_nViewMode = s_bStartInAreaMap != 0;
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
    if (pPlayer && pPlayer->m_nCombatState)
    {
        m_nViewMode = WORLDMAP_VIEW_AREA;
        m_btnToggle.m_cBorder.m_cParams.m_fHilightAlpha = 0.3f;
        m_btnToggle.m_bIgnoreMouse = TRUE;
        m_btnToggle.m_bMouseClicks = FALSE;
        m_btnToggle.m_bHilightOnOver = FALSE;
        m_btnToggle.m_bSelectable = FALSE;
    }
    else
    {
        m_btnToggle.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::OnSwapViewButton);
        m_btnToggle.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSwapViewButton);
        m_btnToggle.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnter);
        if (m_nViewMode == WORLDMAP_VIEW_AREA)
            m_btnToggle.m_cText.m_cParams.SetStrRef(130053);
        else
            m_btnToggle.m_cText.m_cParams.SetStrRef(130054);
    }
    InitControl(m_btnBack, "ButtonBack", TRUE);
    if (g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
        m_btnBack.AsButton()->m_cText.m_cParams.SetStrRef(115254);
    CGuiObject* pLoop = pManager->AsWarriorsManager()->GetPanel(PANEL_IN_GAME_LOOP);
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
        m_btnBack.m_cBorder.m_cParams.m_fHilightAlpha = 0.3f;
        m_btnBack.m_bIgnoreMouse = TRUE;
        m_btnBack.m_bMouseClicks = FALSE;
        m_btnBack.m_bHilightOnOver = FALSE;
        m_btnBack.m_bSelectable = FALSE;
    }
    m_btnLegend.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnLegend.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnToggle.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnToggle.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnBack.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    m_btnBack.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultArea);
    AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelWorldMap::OnMouseMove);
    AddEvent(19, this, (PFNGUIEVENT)&CPanelWorldMap::OnPlayerMovementX);
    AddEvent(23, this, (PFNGUIEVENT)&CPanelWorldMap::OnPlayerMovementX);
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
    m_lblTextNA.m_bEnabled = FALSE;
    InitControl(m_lblText, "LabelText", TRUE);
    InitControl(m_lblPlayerArea, "LabelPlayerArea", FALSE);
    InitControl(m_lblMapNote, "LabelMapNote", TRUE);
    m_lblMapNote.m_bEnabled = FALSE;
    InitControl(m_lblCloud, "LabelCloud", TRUE);
    m_lblCloud.m_bEnabled = FALSE;
    m_pWorldMapTable = g_pRules->m_p2DArrays->GetWorldMapInfoTable();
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
    GetAreaMapNotes(g_pAppBase->GetCampaign()->GetActiveArea()->m_sTag);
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

// PC 0x0058BBA0
void CPanelWorldMap::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack || pControl == &m_btnToggle || pControl == &m_btnLegend)
    {
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("UI_EX_BORDER2");
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetCornerImage("UI_EX_BORDER1");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("UI_EX_BORDER2");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetCornerImage("UI_EX_BORDER1");
    }
    else
    {
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("MAINSELECT");
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetCornerImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetCornerImage("MAINSELECT");
    }
    if (pControl == &m_btnLegend)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(130041);
    }
    else if (pControl == &m_btnToggle)
    {
        if (m_nViewMode == WORLDMAP_VIEW_WORLD)
            m_pManager->AsWarriorsManager()->SetHelpBarText(130042);
        else
            m_pManager->AsWarriorsManager()->SetHelpBarText(130043);
    }
    else if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(88618);
    }
    else
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(130276);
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
            m_btnToggle.m_cText.m_cParams.SetStrRef(130053);
            m_pManager->AsWarriorsManager()->SetHelpBarText(130043);
            break;
        case WORLDMAP_VIEW_AREA:
            DisplayAreaMap(FALSE, TRUE, m_nPlayerArea);
            DisplayWorldMap(TRUE, TRUE);
            m_nViewMode = WORLDMAP_VIEW_WORLD;
            m_btnToggle.m_cText.m_cParams.SetStrRef(130054);
            m_pManager->AsWarriorsManager()->SetHelpBarText(130042);
            break;
        }
    }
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
                if (m_lMapNotes[nIndex].m_bEnabled)
                {
                    if (m_nCurrentMapNote >= 0 && m_nCurrentMapNote < m_lMapNotes.num &&
                        m_lMapNotes[m_nCurrentMapNote].m_bEnabled)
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

// PC 0x0058C3D0
void CPanelWorldMap::OnMouseMove(CGuiControl* pControl, long nParam)
{
    if (!m_bMoveCursor)
    {
        int* pPosition = (int*)nParam;
        MovePlayerIcon(pPosition[0], pPosition[1], TRUE);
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
        case -3:
        case -1:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(-2 * (int)fMoveThisCycle, 0, FALSE);
            nSpeedUpCount++;
            break;
        case 1:
        case 3:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(2 * (int)fMoveThisCycle, 0, FALSE);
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
        case -3:
        case -1:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(0, 2 * (int)fMoveThisCycle, FALSE);
            nSpeedUpCount++;
            break;
        case 1:
        case 3:
            m_bMoveCursor = TRUE;
            MovePlayerIcon(0, -2 * (int)fMoveThisCycle, FALSE);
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
        if (m_lAreas.num <= 0)
        {
            m_pWorldMapTable->GetINTEntry(0, 5, &m_nWorldWidth);
            m_pWorldMapTable->GetINTEntry(0, 6, &m_nWorldHeight);
        }

        CExoString sActiveArea = g_pAppBase->GetCampaign()->GetActiveArea()->m_sTag;
        CGuiExtent cExtent;
        CGuiExtent cWorldExtent;
        CExoString sUnused;
        Vector vPosition;

        // One button for each area the player may see.
        int nRows = m_pWorldMapTable->GetNumRows() - 1;
        for (int nRow = 1; nRow <= nRows; nRow++)
        {
            CExoString sTag;
            m_pWorldMapTable->GetCExoStringEntry(nRow, 1, &sTag);
            BOOL bActiveArea = sActiveArea.CompareNoCase(sTag);
            int nShow;
            if ((m_pWorldMapTable->GetINTEntry(nRow, 14, &nShow) && nShow) || bActiveArea)
            {
                // Place the button on the world map.
                m_pWorldMapTable->GetFLOATEntry(nRow, 11, &vPosition.m_fX);
                m_pWorldMapTable->GetFLOATEntry(nRow, 12, &vPosition.m_fY);
                CGuiExtent cMap = m_lblMapImage.m_cExtent;
                cExtent.m_nLeft = (int)(cMap.m_nWidth * vPosition.m_fX / m_nWorldWidth + cMap.m_nLeft) - 16;
                cExtent.m_nTop = (int)(cMap.m_nHeight * vPosition.m_fY / m_nWorldHeight + cMap.m_nTop) - 16;
                cExtent.m_nWidth = 32;
                cExtent.m_nHeight = 32;

                // The part of the world the area covers.
                int nValue;
                cWorldExtent.m_nLeft = m_pWorldMapTable->GetINTEntry(nRow, 3, &nValue) ? nValue : 0;
                cWorldExtent.m_nTop = m_pWorldMapTable->GetINTEntry(nRow, 6, &nValue) ? nValue : 0;
                cWorldExtent.m_nWidth = (m_pWorldMapTable->GetINTEntry(nRow, 5, &nValue) ? nValue : 0) - cWorldExtent.m_nLeft;
                cWorldExtent.m_nHeight = (m_pWorldMapTable->GetINTEntry(nRow, 4, &nValue) ? nValue : 0) - cWorldExtent.m_nTop;

                CWorldMapAreaStorage* pArea = new CWorldMapAreaStorage;

                // The button sits where the area is on the world map.
                pArea->m_cMapExtent = cExtent;
                pArea->m_cWorldExtent = cWorldExtent;
                pArea->m_cButton.SetExtent(cExtent);

                // The name, the tag and the map of the area.
                pArea->m_nNameStrRef = m_pWorldMapTable->GetINTEntry(nRow, 13, &nValue) ? nValue : 0;
                pArea->m_sTag = sTag;
                pArea->m_nRow = nRow;
                pArea->m_nReserved776 = m_pWorldMapTable->GetINTEntry(nRow, 18, &nValue) ? nValue : 0;
                pArea->m_bFlipped = m_pWorldMapTable->GetINTEntry(nRow, 17, &nValue) ? nValue : 0;

                float fThreshold;
                pArea->m_fExploreThreshold = m_pWorldMapTable->GetFLOATEntry(nRow, 20, &fThreshold) ? fThreshold : 0.0f;

                // The image of the button follows the state of the area.
                CExoString sImage;
                switch (g_pAppBase->GetCampaign()->GetAreaStateByTag(pArea->m_sTag))
                {
                case 0:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, 10, &sImage);
                    break;
                case 1:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, 9, &sImage);
                    break;
                case 2:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, 8, &sImage);
                    break;
                case 3:
                    m_pWorldMapTable->GetCExoStringEntry(nRow, 7, &sImage);
                    break;
                default:
                    EXOWARNING(FALSE, "Invalid Area State");
                    break;
                }
                if (sImage.IsEmpty())
                    sImage = "";
                pArea->m_cButton.m_cHilite.m_cParams.SetFillImage(sImage, 0);
                pArea->m_cButton.m_cBorder.m_cParams.m_nFillMode = GUI_BORDER_FILL_MODE_STRETCH;
                pArea->m_cButton.m_cBorder.m_cParams.SetFillImage(sImage, 0);
                CExoString sAreaMap;
                m_pWorldMapTable->GetCExoStringEntry(nRow, 2, &sAreaMap);
                pArea->m_cAreaMap = sAreaMap;

                AddControl(&pArea->m_cButton);
                pArea->m_cButton.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::OnA);
                pArea->m_cButton.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::OnA);
                pArea->m_cButton.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultButton);
                pArea->m_cButton.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetDefaultButton);
                pArea->m_cButton.AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetNextArea);
                pArea->m_cButton.AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelWorldMap::OnSetPrevArea);
                pArea->m_cButton.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelWorldMap::OnEnterArea);
                pArea->m_cButton.m_nUserData = m_lAreas.num;
                m_lAreas.Add(pArea);
                if (bActiveArea)
                    m_nPlayerArea = m_lAreas.num - 1;
            }
        }
        if (m_nPlayerArea == -1)
            m_nPlayerArea = 0;
        BringControlToFront(&m_lblSelect);
        BringControlToFront(&m_lblAreaMap);
    }
}

// PC 0x0058D620
CGuiExtent CPanelWorldMap::GetMaxScreenSize(int nArea)
{
    int nWorldWidth = m_lAreas[nArea]->m_cWorldExtent.m_nWidth;
    float fHeight = (float)m_lAreas[nArea]->m_cWorldExtent.m_nHeight;
    float fScale = s_cMapCoords.m_nWidth / (float)nWorldWidth;
    float fScaleY = s_cMapCoords.m_nHeight / fHeight;
    if (fScaleY <= fScale)
        fScale = fScaleY;
    int nHeight = (int)(fHeight * fScale);
    int nWidth = (int)(nWorldWidth * fScale);
    return CGuiExtent(s_cMapCoords.m_nLeft + (s_cMapCoords.m_nWidth >> 1) - (nWidth >> 1),
                      s_cMapCoords.m_nTop + (s_cMapCoords.m_nHeight >> 1) - (nHeight >> 1),
                      nWidth, nHeight);
}

// PC 0x0058F7E0
void CPanelWorldMap::GetAreaMapNotes(CExoString sArea)
{
    CExoArrayList<int> lWaypoints;
    unsigned int nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(sArea);
    unsigned int nCount = g_pAppBase->GetCampaign()->GetListSize(nArea, OBJECT_TYPE_WAYPOINT, TRUE);
    unsigned int nIndex;
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_WAYPOINT, nIndex, TRUE);
        if (pObject->AsCWaypoint() && pObject->AsCWaypoint()->m_bMapNoteEnabled &&
            pObject->AsCWaypoint()->m_bMapNoteDisplay)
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
    m_nNumWaypointNotes = lWaypoints.num;
    m_lMapNotes.SetSize(lWaypoints.num + lCreatures.num);
    unsigned int nNote;
    for (nNote = 0; nNote < (unsigned int)lWaypoints.num; nNote++)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_WAYPOINT, lWaypoints[nNote], TRUE);
        if (pObject->AsCWaypoint()->m_bMapNoteDisplay)
        {
            m_lMapNotes[nNote].Initialize(m_lblMapNote.m_cExtent, &m_lblMapNote);
            m_lMapNotes[nNote].m_nUserData = lWaypoints[nNote];
            CGuiExtent cExtent = m_lblMapNote.m_cExtent;
            cExtent.m_nLeft = (int)pObject->AsCWaypoint()->m_cPositional.m_vPosition.m_fX;
            cExtent.m_nTop = (int)pObject->AsCWaypoint()->m_cPositional.m_vPosition.m_fY;
            cExtent = ConvertAreaToScreen(cExtent);
            m_lMapNotes[nNote].SetExtent(cExtent);
            CResRef cIcon = pObject->AsCWaypoint()->GetMapNoteIcon();
            if (cIcon.GetLength() == 0)
                cIcon = "ui_mp_reg";
            m_lMapNotes[nNote].m_cBorder.m_cParams.SetFillImage(cIcon, 0);
            AddControl(&m_lMapNotes[nNote]);
        }
    }
    for (nNote = 0; nNote < (unsigned int)lCreatures.num; nNote++)
    {
        int nLabel = lWaypoints.num + nNote;
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_CREATURE, lCreatures[nNote], TRUE);
        m_lMapNotes[nLabel].Initialize(m_lblMapNote.m_cExtent, &m_lblMapNote);
        m_lMapNotes[nLabel].m_nUserData = lCreatures[nNote];
        CGuiExtent cExtent = m_lblMapNote.m_cExtent;
        cExtent.m_nLeft = (int)pObject->AsCCreature()->m_cPositional.m_vPosition.m_fX;
        cExtent.m_nTop = (int)pObject->AsCCreature()->m_cPositional.m_vPosition.m_fY;
        cExtent = ConvertAreaToScreen(cExtent);
        m_lMapNotes[nLabel].SetExtent(cExtent);
        m_lMapNotes[nLabel].m_cBorder.m_cParams.SetFillImage("ui_mp_plot", 0);
        AddControl(&m_lMapNotes[nLabel]);
    }
    for (int nLabel = 0; nLabel < m_lMapNotes.num; nLabel++)
        m_lMapNotes[nLabel].m_bEnabled = FALSE;
}

// PC 0x0058E0E0
void CPanelWorldMap::DisplayAreaMap(int bShow, int bAnimate, int nArea)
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
            m_lblAreaMap.m_cBorder.m_cParams.SetFillImage(m_lAreas[nArea]->m_cAreaMap, 0);
            if (m_lAreas[nArea]->m_bFlipped)
                m_lblAreaMap.m_cBorder.m_cParams.m_fRotation = 180.0f;
            m_lblAreaMap.m_cBorder.m_bShrinkFill = TRUE;
            m_lblTextNA.m_bEnabled = !m_lAreas[nArea]->m_cAreaMap.IsValid();
            m_lblTitleArea.m_cText.m_cParams.SetStrRef(m_lAreas[nArea]->m_nNameStrRef);
            m_lblAreaMap.m_cEventScheduler.AddEventMove(m_lblAreaMap.m_cExtent, cExtent, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblAreaMap.m_cEventScheduler.AddEventMove(cExtent, m_cAreaMapExtent, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblAreaMap.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.1f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblTitleArea.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.1f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            CExoString sActiveArea;
            CExoString sTag;
            sActiveArea = g_pAppBase->GetCampaign()->GetActiveArea()->m_sTag;
            m_pWorldMapTable->GetCExoStringEntry(nArea + 1, CExoString("Tag"), &sTag);
            m_nAreaMapShown = sTag.CompareNoCase(sActiveArea) ? 1 : 2;
            if (m_nPlayerArea == nArea)
                PlacePlayerInArea();
            m_bUpdateSelection = TRUE;
            m_lblPlayerArea.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 1.0f, 0.0f, fDuration, GUI_EVENT_TYPE_REPLACE);
            BOOL bExplored = !(m_lAreas[m_nPlayerArea]->m_fExploreThreshold > 0.95f);
            if (!m_lblTextNA.m_bEnabled)
            {
                for (int nNote = 0; nNote < nNotes; nNote++)
                {
                    if (bExplored || IsMapNoteExploredTo(nNote))
                        m_lMapNotes[nNote].m_cEventScheduler.AddEventFade(0.0f, 1.0f, 1.0f, 0.0f, fDuration, GUI_EVENT_TYPE_REPLACE);
                }
            }
            m_btnLegend.m_cEventScheduler.AddEventFade(0.3f, 1.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_btnLegend.m_bIgnoreMouse = FALSE;
            m_btnLegend.m_bMouseClicks = TRUE;
            m_btnLegend.m_bHilightOnOver = TRUE;
            m_btnLegend.m_bSelectable = FALSE;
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
            m_lblTextNA.m_bEnabled = FALSE;
            m_lblAreaMap.m_cEventScheduler.AddEventMove(s_cMapCoords, m_lAreas[nArea]->m_cMapExtent, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblAreaMap.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.1f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblTitleArea.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblPlayerArea.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            for (int nNote = 0; nNote < nNotes; nNote++)
                m_lMapNotes[nNote].m_cEventScheduler.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        }
    }
}

// PC 0x0058E6E0
void CPanelWorldMap::DisplayWorldMap(int bShow, int bAnimate)
{
    float fDuration = bAnimate ? 0.25f : 0.0f;
    float fDelay = fDuration * 0.25f;
    CGuiExtent cExtent = m_lblMapImage.m_cExtent;
    if (bShow)
    {
        m_lblMapImage.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblBackground.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblSelect.m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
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
        m_btnLegend.m_cEventScheduler.AddEventFade(1.0f, 0.3f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnLegend.m_bIgnoreMouse = TRUE;
        m_btnLegend.m_bMouseClicks = FALSE;
        m_btnLegend.m_bHilightOnOver = FALSE;
        m_btnLegend.m_bSelectable = FALSE;
        m_btnToggle.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnBack);
        m_btnToggle.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnBack);
        m_btnBack.SetMoveToControl(GUI_NAVIGATE_LEFT, &m_btnToggle);
        m_btnBack.SetMoveToControl(GUI_NAVIGATE_RIGHT, &m_btnToggle);
    }
    else
    {
        m_lblMapImage.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblBackground.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_lblSelect.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
        FadeWorldMapAreas(FALSE, fDelay);
        m_lblMapImage.m_cEventScheduler.AddEventMove(cExtent, CGuiExtent(-640, -480, 1920, 1440), fDuration, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x0058BFD0
void CPanelWorldMap::MovePlayerIcon(int nX, int nY, int bAbsolute)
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

// PC 0x0058EB00
CPanelWorldMap::~CPanelWorldMap()
{
    for (int nArea = 0; nArea < m_lAreas.num; nArea++)
    {
        delete m_lAreas[nArea];
    }
    m_lAreas.num = 0;
    delete m_pFogOfWar;
    m_pFogOfWar = NULL;
}

// PC 0x0058BDA0
void CPanelWorldMap::OnSetDefaultButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        SetActiveControl(&m_btnToggle, FALSE);
    }
}

// PC 0x0058CB30
void CPanelWorldMap::SetCurrentMapNote(int nMapNote)
{
    if (nMapNote == -1)
    {
        m_lblText.m_bEnabled = FALSE;
        return;
    }
    if (nMapNote < m_lMapNotes.num)
    {
        if (m_lAreas[m_nPlayerArea]->m_fExploreThreshold > 0.95f && !IsMapNoteExploredTo(nMapNote))
        {
            m_lblText.m_bEnabled = FALSE;
            return;
        }
        m_lblText.m_bEnabled = TRUE;
        CGuiExtent cNote = m_lMapNotes[nMapNote].m_cExtent;
        CExoLocString lsName;
        unsigned int nIndex = m_lMapNotes[nMapNote].m_nUserData;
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
            if (pWaypoint == NULL || !pWaypoint->m_bMapNoteDisplay)
                return;
            lsName = pWaypoint->GetMapNote();
        }
        CGuiExtent cText;
        m_lblText.m_cText.m_cParams.SetText(lsName.GetString(0));
        cText.m_nTop = cNote.m_nTop + cNote.m_nHeight;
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

// PC 0x0058C900
void CPanelWorldMap::SetCurrentArea(int nArea)
{
    if (nArea == -1)
    {
        m_lblText.m_bEnabled = FALSE;
        return;
    }
    if (nArea < m_lAreas.num)
    {
        m_lblText.m_bEnabled = TRUE;
        CGuiExtent cArea = m_lAreas[nArea]->m_cMapExtent;
        CGuiExtent cSelect = m_lblSelect.m_cExtent;
        cSelect.m_nTop = cArea.m_nTop - 4;
        cSelect.m_nLeft = cArea.m_nLeft - 4;
        m_lblSelect.SetExtent(cSelect);
        m_bFlipped = m_lAreas[nArea]->m_bFlipped;
        CGuiExtent cText;
        m_lblText.m_cText.m_cParams.SetStrRef(m_lAreas[nArea]->m_nNameStrRef);
        cText.m_nTop = cArea.m_nTop + cArea.m_nHeight;
        int nWidth = m_lblText.m_cText.GetIdealWidth(TRUE);
        if (nWidth > 200)
            nWidth = 200;
        cText.m_nWidth = nWidth + 2 * m_lblText.m_cBorder.m_cParams.GetBorderDim();
        m_lblText.SetExtent(cText);
        cText.m_nHeight = m_lblText.m_cText.GetIdealHeight(cText.m_nWidth) + 2 * m_lblText.m_cBorder.m_cParams.GetBorderDim();
        cText.m_nLeft = cArea.m_nLeft + (cArea.m_nWidth >> 1) - (cText.m_nWidth >> 1);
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
                if (m_lMapNotes[nNote].m_bEnabled)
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
                if (m_lMapNotes[nNote].m_bEnabled)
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

// PC 0x0058BDD0
void CPanelWorldMap::SetActiveControl(CGuiControl* pControl, int bPlaySound)
{
    if (pControl == &m_btnBack || pControl == &m_btnToggle || pControl == &m_btnLegend)
    {
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("UI_EX_BORDER2");
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetCornerImage("UI_EX_BORDER1");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("UI_EX_BORDER2");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetCornerImage("UI_EX_BORDER1");
    }
    else
    {
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("MAINSELECT");
        m_lblMapImage.AsLabel()->m_cBorder.m_cParams.SetCornerImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetEdgeImage("MAINSELECT");
        m_lblAreaMap.AsLabel()->m_cBorder.m_cParams.SetCornerImage("MAINSELECT");
    }
    CGuiPanel::SetActiveControl(pControl, bPlaySound);
}

// PC 0x0058DC20
void CPanelWorldMap::Draw(float fElapsed)
{
    if (m_bUpdateSelection)
    {
        if (m_nViewMode == WORLDMAP_VIEW_WORLD)
        {
            m_bUpdateSelection = FALSE;
            int nArea = FindClosestArea();
            if (s_nLastArea != nArea)
            {
                SetCurrentArea(nArea);
                s_nLastArea = nArea;
            }
            s_nLastMapNote = -2;
        }
        else if (m_nViewMode == WORLDMAP_VIEW_AREA)
        {
            m_bUpdateSelection = FALSE;
            int nMapNote = FindClosestMapNote();
            if (s_nLastMapNote != nMapNote)
            {
                SetCurrentMapNote(nMapNote);
                s_nLastMapNote = nMapNote;
            }
            s_nLastArea = -2;
        }
    }
    CGuiPanel::Draw(fElapsed);
}

// PC 0x0058C700
int CPanelWorldMap::FindClosestArea()
{
    int nClosest = 0;
    int nClosestDistance = 0x7fffffff;
    int nAreas = m_lAreas.num;
    for (int nArea = 0; nArea < nAreas; nArea++)
    {
        if (g_pAppBase->GetCampaign()->GetAreaStateByTag(m_lAreas[nArea]->m_sTag) != 3)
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
    int nClosest = 0;
    int nClosestDistance = 0x7fffffff;
    int nNotes = m_lMapNotes.num;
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

// PC 0x0058DCD0
void CPanelWorldMap::DrawBeforeAllControls(float fElapsed)
{
    m_lblPlayer.m_bEnabled = FALSE;
    int nNotes = m_lMapNotes.num;
    m_lMapNoteDrawn.SetSize(nNotes);
    for (int nNote = 0; nNote < nNotes; nNote++)
    {
        m_lMapNoteDrawn[nNote] = m_lMapNotes[nNote].m_bEnabled;
        m_lMapNotes[nNote].m_bEnabled = FALSE;
    }
    m_bDrawText = m_lblText.m_bEnabled;
    m_lblText.m_bEnabled = FALSE;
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
            m_lMapNotes[nNote].m_bEnabled = TRUE;
            m_lMapNotes[nNote].Draw(fElapsed);
        }
    }
    m_lblPlayerArea.Draw(fElapsed);
    if (m_bDrawText)
    {
        m_lblText.m_bEnabled = TRUE;
        m_lblText.Draw(fElapsed);
    }
}

// PC 0x0058CE80
void CPanelWorldMap::DrawFogOfWar()
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea && m_pFogOfWar && m_nAreaMapShown &&
        0.0f < pArea->m_fFogOfWarScaleX && 0.0f < pArea->m_fFogOfWarScaleY)
    {
        Vector vColor(0.0f, 0.0f, 0.0f);
        CGuiExtent cExtent;
        cExtent = m_lblAreaMap.m_cBorder.GetInnerExtent();
        AurGUIDrawData cData;
        cData.SetExtent(cExtent.m_nLeft, cExtent.m_nTop, cExtent.m_nWidth, cExtent.m_nHeight);
        cData.SetTransforms(CAurGUIImage::GUI_IMAGE_MAPPING_MIRRORED, m_bFlipped ? 180.0f : 0.0f, false);
        cData.SetColor(vColor, m_lAreas[m_nPlayerArea]->m_fExploreThreshold);
        m_pFogOfWar->Draw(cData);
    }
}

// PC 0x0058EF90
void CPanelWorldMap::OnA(CGuiControl* pControl, long nParam)
{
    if (m_nViewMode != WORLDMAP_VIEW_AREA && (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo))
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetArea();
        if (m_lAreas[m_nCurrentArea]->m_sTag == pArea->m_sTag)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pConfirmation = (CPanelConfirmation*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONFIRMATION);
            pConfirmation->SetTextLabel(124945);
            pConfirmation->HideCancelButton(TRUE);
        }
        else
        {
            DisplayConfirmationGui(pControl, nParam);
        }
    }
}

// PC 0x0058BFB0
void CPanelWorldMap::OnEnterArea(CGuiControl* pControl, long nParam)
{
    CGuiButton* pButton = pControl->AsButton();
    if (pButton)
        m_nCurrentArea = pButton->m_nUserData;
}

// PC 0x0058DEE0
void CPanelWorldMap::DisplayConfirmationGui(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_bTravelFromRing)
        {
            int nState = g_pAppBase->GetCampaign()->GetAreaStateByTag(m_lAreas[m_nCurrentArea]->m_sTag);
            if (nState == 1 || nState == 0)
            {
                CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(249, TRUE, 0);
                CExoString sName = g_pAppBase->GetTlkTable()->GetSimpleString(m_lAreas[m_nCurrentArea]->m_nNameStrRef, TRUE, 0);
                CExoString sText;
                sText.Format(sFormat.CStr(), sName.CStr());
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pConfirmation = (CPanelConfirmation*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONFIRMATION);
                pConfirmation->SetTextLabel(sText);
                pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::TravelToArea);
                pConfirmation->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::TravelToArea);
            }
            else
            {
                DisplayErrorMessage(0);
            }
        }
        else
        {
            DisplayErrorMessage(0);
        }
    }
}

// PC 0x0058C470
void CPanelWorldMap::DisplayErrorMessage(unsigned int nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirmation = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    pConfirmation->SetTextLabel(8080);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelWorldMap::OnErrorMessageConfirmation);
    pConfirmation->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelWorldMap::OnErrorMessageConfirmation);
    pConfirmation->HideCancelButton(TRUE);
}

// PC 0x0058CFB0
void CPanelWorldMap::TravelToArea(CGuiControl* pControl, long nParam)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->m_pVirtualMachine;
    CExoString sUnused;
    CExoString sWaypoint("start");
    CExoString sScript("j96_map_travel");
    g_pAppBase->SetLastWorldMapDestination(m_lAreas[m_nCurrentArea]->m_sTag);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_IN_GAME_LOOP);
    m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CONFIRMATION);
    pVirtualMachine->RunScript(&sScript, g_pAppBase->GetCampaign()->GetActiveArea()->GetId().m_nId, TRUE);
}

// The folded twin of CPanelConfirmation's close handler (PC 0x005562F0)
void CPanelWorldMap::OnErrorMessageConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
    int nValue;
    int nMinX = m_pWorldMapTable->GetINTEntry(nRow, 3, &nValue) ? nValue : 0;
    int nMaxY = m_pWorldMapTable->GetINTEntry(nRow, 4, &nValue) ? nValue : 0;
    int nMinY = m_pWorldMapTable->GetINTEntry(nRow, 6, &nValue) ? nValue : 0;
    int nWidth = (m_pWorldMapTable->GetINTEntry(nRow, 5, &nValue) ? nValue : 0) - nMinX;
    int nHeight = nMaxY - (m_pWorldMapTable->GetINTEntry(nRow, 6, &nValue) ? nValue : 0);
    float fX = (vPosition.m_fX - nMinX) / nWidth;
    float fY = (vPosition.m_fY - nMinY) / nHeight;
    if (m_lAreas[m_nCurrentArea]->m_bFlipped)
    {
        fX = 1.0f - fX;
        fY = 1.0f - fY;
    }
    CGuiExtent cArea = m_lblPlayerArea.m_cExtent;
    int nX = cMap.m_nLeft + (int)(cMap.m_nWidth * fX);
    int nY = cMap.m_nTop + (int)((1.0f - fY) * cMap.m_nHeight);
    cArea.m_nLeft = nX - (cArea.m_nWidth >> 1);
    cArea.m_nTop = nY - (cArea.m_nHeight >> 1);
    CGuiExtent cPlayer = m_lblPlayer.m_cExtent;
    cPlayer.m_nTop = nY - (cPlayer.m_nHeight >> 1);
    cPlayer.m_nLeft = nX - (cPlayer.m_nWidth >> 1);
    m_lblPlayerArea.SetExtent(cArea);
    m_nPlayerX = nX;
    m_nPlayerY = nY;
    m_lblPlayer.SetExtent(cPlayer);
    Vector vOrientation = pPlayer->m_cPositional.m_vOrientation;
    float fYaw = Yaw(vOrientation);
    if (m_lAreas[m_nCurrentArea]->m_bFlipped)
        fYaw = fYaw + 180.0f;
    m_lblPlayerArea.m_cBorder.m_cParams.m_fRotation = fYaw;
}

// PC 0x0058C4E0
BOOL CPanelWorldMap::IsMapNoteExploredTo(int nMapNote)
{
    if (nMapNote < 0 || nMapNote >= m_lMapNotes.num)
        return TRUE;
    unsigned int nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(m_lAreas[m_nCurrentArea]->m_sTag);
    unsigned int nIndex = m_lMapNotes[nMapNote].m_nUserData;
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
        if (pWaypoint == NULL || !pWaypoint->m_bMapNoteDisplay)
            return TRUE;
        vPosition = pWaypoint->m_cPositional.m_vPosition;
    }
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea)
        return pArea->GetFOWCellWorldSpace(vPosition) != FALSE;
    return FALSE;
}

// PC 0x0058C660
void CPanelWorldMap::FadeWorldMapAreas(int bShow, float fDelay)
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

// PC 0x0058EA20
void CPanelWorldMap::SetToArea(CExoString sArea)
{
    if (sArea.GetLength() > 0)
    {
        int nAreas = m_lAreas.num;
        for (int nArea = 0; nArea < nAreas; nArea++)
        {
            if (sArea.CompareNoCase(m_lAreas[nArea]->m_sTag))
                SetCurrentArea(nArea);
        }
    }
}

// PC 0x0058CE70
void CPanelWorldMap::SetToArea(int nArea)
{
    SetCurrentArea(nArea);
}

// PC 0x0058EAE0
void CPanelWorldMap::ShowWorldMap()
{
    OnSwapViewButton(NULL, 1);
    m_bTravelFromRing = TRUE;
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
    int nY = m_cAreaMapExtent.m_nTop + m_cAreaMapExtent.m_nHeight - (int)(m_cAreaMapExtent.m_nHeight * fY);
    return CGuiExtent(nX - (cExtent.m_nWidth >> 1), nY - (cExtent.m_nHeight >> 1), cExtent.m_nWidth, cExtent.m_nHeight);
}
