// careamap.cpp: the map of the area and the mini map on the game screen
#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "careamap.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "cgameoptions.h"
#include "ccampaign.h"
#include "carea.h"
#include "cplayercreature.h"
#include "cwaypoint.h"
#include "crules.h"
#include "../Aurora/aurgui.h"
#include "../Math3D/math3d.h"

// Columns of worldmapinfo.2da the mini map reads.
#define WORLDMAPINFO_COLUMN_TAG             1
#define WORLDMAPINFO_COLUMN_MAP             2
#define WORLDMAPINFO_COLUMN_LEFT            3
#define WORLDMAPINFO_COLUMN_TOP             4
#define WORLDMAPINFO_COLUMN_RIGHT           5
#define WORLDMAPINFO_COLUMN_BOTTOM          6
#define WORLDMAPINFO_COLUMN_SCALE           15
#define WORLDMAPINFO_COLUMN_FLIPPED         17
#define WORLDMAPINFO_COLUMN_FOLLOW_PLAYER   19
#define WORLDMAPINFO_COLUMN_FOG_ALPHA       20

#define AREAMAP_EXPLORE_RADIUS  23.0f

static CGuiExtent g_cOffExtent(-1, -1, 1, 1);
static CGuiExtent g_cSmallExtent(512, 8, 120, 120);
static CGuiExtent g_cLargeExtent(432, 8, 200, 200);
CPanelAreaMiniMap::eMapMode CPanelAreaMiniMap::m_eMode;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

static int GetMapInfoINT(C2DA* pMapInfo, int nRow, int nColumn)
{
    int nValue;
    if (!pMapInfo->GetINTEntry(nRow, nColumn, &nValue))
        return 0;
    return nValue;
}

static float GetMapInfoFLOAT(C2DA* pMapInfo, int nRow, int nColumn)
{
    float fValue;
    if (!pMapInfo->GetFLOATEntry(nRow, nColumn, &fValue))
        return 0.0f;
    return fValue;
}

// PC 0x00516880
CPanelAreaMap::CPanelAreaMap(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cExtent;
    CGuiImageParams cArrow("maparrow", FALSE, 0, 0.0f, CGuiImageParams::ALIGNMENT_DEFAULT, 1.0f, Vector(1.0f, 1.0f, 1.0f));
    CGuiImageParams cPoint("mappoint", FALSE, 0, 0.0f, CGuiImageParams::ALIGNMENT_DEFAULT, 1.0f, Vector(1.0f, 1.0f, 1.0f));
    m_pReserved2216 = NULL;
    StartLoadFromLayout("areamap");
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelAreaMap::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelAreaMap::OnBackButton);
    InitControl(m_lblMapImage, "LabelMapImage", TRUE);
    InitControl(m_lbPoints, "ListBoxPoints", TRUE);
    StopLoadFromLayout();
    m_pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    m_pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    m_nMapWidth = m_pArea->GetMapImageWidth();
    m_nMapHeight = m_pArea->GetMapImageHeight();
    m_lblMapImage.m_cBorder.m_cParams.SetFillImage(*m_pArea->GetMapImage(), FALSE);
    m_lblMapImage.SetEnabledFlag(TRUE);
    m_lblMapImage.m_cBorder.m_bRotateCentered = true;
    cExtent.m_nWidth = cExtent.m_nHeight = 16;
    m_cArrow.Initialize(cExtent, cArrow);
    cExtent.m_nWidth = cExtent.m_nHeight = 16;
    for (int i = 0; i < AREAMAP_MAX_POINTS; i++)
    {
        m_acPoints[i].Initialize(cExtent, cPoint);
    }
    m_nNumPoints = 0;
    SetMiniMapMode(TRUE);
}

// PC 0x00513E70
CPanelAreaMap::~CPanelAreaMap()
{
    if (m_pReserved2216)
        delete m_pReserved2216;
}

// PC 0x00515990
void CPanelAreaMap::Update()
{
    CGuiExtent cExtent;
    CGuiExtent cArrow;
    Vector vMap;
    m_lblMapImage.m_cBorder.m_cParams.SetFillImage(*m_pArea->GetMapImage(), FALSE);
    m_lblMapImage.SetEnabledFlag(TRUE);
    WayPointUpdate(FALSE);

    // the cells around the player are explored
    Vector vCell = m_pPlayer->m_cPositional.m_vPosition;
    vCell.m_fY += AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    vCell.m_fX += AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    vCell.m_fY -= AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    vCell.m_fY -= AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    vCell.m_fX -= AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    vCell.m_fX -= AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    vCell.m_fY += AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    vCell.m_fY += AREAMAP_EXPLORE_RADIUS;
    WorldSpaceToMapSpace(vCell, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);

    Vector vPosition = m_pPlayer->m_cPositional.m_vPosition;
    WorldSpaceToMapSpace(vPosition, vMap);
    SetFOWCell((int)vMap.m_fX, (int)vMap.m_fY);
    if (m_bMiniMap)
    {
        // the map moves under the player, who stays in the middle
        vMap = vMap * m_fScale;
        cExtent = m_lblMapImage.m_cExtent;
        cExtent.m_nLeft = 44 - (int)vMap.m_fX;
        cExtent.m_nTop = 44 - (int)vMap.m_fY;
        if (cExtent.m_nLeft > 0)
            cExtent.m_nLeft = 0;
        if (cExtent.m_nTop > 0)
            cExtent.m_nTop = 0;
        if (cExtent.m_nLeft + cExtent.m_nWidth < m_cExtent.m_nWidth)
            cExtent.m_nLeft = m_cExtent.m_nWidth - cExtent.m_nWidth;
        if (cExtent.m_nTop + cExtent.m_nHeight < m_cExtent.m_nHeight)
            cExtent.m_nTop = m_cExtent.m_nHeight - cExtent.m_nHeight;
        m_lblMapImage.SetExtent(cExtent);
    }
    else
    {
        cExtent = m_lblMapImage.m_cExtent;
        cExtent.m_nLeft = 65;
        cExtent.m_nTop = 80;
        m_lblMapImage.SetExtent(cExtent);
    }
    WorldSpaceToWindowSpace(vPosition, vMap);
    int nSize = (int)(m_fScale * AREAMAP_ICON_SIZE);
    float fHalf = (float)(nSize / 2);
    cArrow.m_nWidth = nSize;
    cArrow.m_nHeight = nSize;
    cArrow.m_nLeft = (int)(vMap.m_fX - fHalf);
    cArrow.m_nTop = (int)(vMap.m_fY - fHalf);
    m_cArrow.SetExtent(cArrow);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    EXOASSERT(pPlayer);
    float fYaw = Yaw(pPlayer->m_cPositional.m_vOrientation);
    m_cArrow.m_cParams.m_fRotation = fYaw;
    m_lblMapImage.m_cBorder.m_cParams.m_fRotation = fYaw;
}

void CPanelAreaMap::DrawFogOfWar()
{
}

// PC 0x00516070
void CPanelAreaMap::Draw(float fElapsed)
{
    Update();
    int nControls = m_lControls.num;
    if (AurGUISetupViewport(m_cExtent.m_nLeft, m_cExtent.m_nTop, m_cExtent.m_nWidth, m_cExtent.m_nHeight,
                            m_vColor, false, m_fAlpha))
    {
        m_pBackground->Draw(fElapsed);
        int i;
        for (i = 0; i < nControls; i++)
        {
            if (m_lControls[i] != NULL)
            {
                if (m_lControls[i]->m_bEnabled)
                    m_lControls[i]->Draw(fElapsed);
            }
        }
        for (i = 0; i < m_nNumPoints; i++)
        {
            m_acPoints[i].Draw(fElapsed);
        }
        m_cArrow.Draw(fElapsed);
        AurGUICloseViewport();
    }
}

// PC 0x005161A0
void CPanelAreaMap::SetMiniMapMode(BOOL bMiniMap)
{
    CGuiExtent cExtent = m_lblMapImage.m_cExtent;
    m_bMiniMap = bMiniMap;
    g_pAppBase->SetGamePaused(!bMiniMap, FALSE);
    if (m_bMiniMap)
    {
        m_fScale = 0.5f;
        m_cExtent.m_nTop = 40;
        m_cExtent.m_nLeft = 512;
        m_cExtent.m_nWidth = 88;
        m_cExtent.m_nHeight = 88;
        SetBackground("");
    }
    else
    {
        m_fScale = 1.0f;
        m_cExtent.m_nTop = 0;
        m_cExtent.m_nLeft = 0;
        m_cExtent.m_nWidth = GUI_SCREEN_WIDTH;
        m_cExtent.m_nHeight = GUI_SCREEN_HEIGHT;
        SetBackground("opt_control");
    }
    cExtent.m_nWidth = (int)(m_nMapWidth * m_fScale);
    cExtent.m_nHeight = (int)(m_nMapHeight * m_fScale);
    m_lblMapImage.SetExtent(cExtent);
    SetExtent(m_cExtent);
    m_lbPoints.SetEnabledFlag(!m_bMiniMap);
    SetActiveControl(&m_lbPoints, FALSE);
    WayPointUpdate(!m_bMiniMap);
}

// PC 0x00514A30
void CPanelAreaMap::WayPointUpdate(BOOL bFillList)
{
    CGuiExtent cItem;
    CGuiExtent cPoint;
    CGuiLabelHilight* pProto = NULL;
    Vector vMap;
    CExoArrayList<CGuiControl*> lItems;
    unsigned long nArea = g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex();
    unsigned long nIterator;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetFirst(nArea, OBJECT_TYPE_WAYPOINT, nIterator);
    m_nNumPoints = 0;
    if (bFillList == TRUE)
    {
        if (m_lbPoints.m_nSelectedItem >= 0)
        {
            m_acPoints[m_lbPoints.m_nSelectedItem].m_cParams.SetImage("mappoint");
        }
        m_lbPoints.ClearItems();
        cItem = m_lbPoints.m_cItemExtent;
        pProto = (CGuiLabelHilight*)m_lbPoints.m_pProtoItem;
    }
    int nSize = (int)(m_fScale * AREAMAP_ICON_SIZE);
    while (pObject)
    {
        CWaypoint* pWaypoint = (CWaypoint*)pObject;
        if (pWaypoint->GetMapNoteEnabled() && pWaypoint->GetMapNoteDisplay() && !pWaypoint->GetMapNote().IsEmpty())
        {
            Vector vPosition = pWaypoint->m_cPositional.m_vPosition;
            WorldSpaceToMapSpace(vPosition, vMap);
            if (GetFOWCell((int)vMap.m_fX, (int)vMap.m_fY))
            {
                WorldSpaceToWindowSpace(vPosition, vMap);
                int nHalf = nSize / 2;
                cPoint.m_nWidth = nSize;
                cPoint.m_nHeight = nSize;
                cPoint.m_nLeft = (int)vMap.m_fX - nHalf;
                cPoint.m_nTop = (int)vMap.m_fY - nHalf;
                m_acPoints[m_nNumPoints].SetExtent(cPoint);
                if (bFillList == TRUE)
                {
                    CGuiLabelHilight* pItem = new CGuiLabelHilight;
                    pItem->Initialize(cItem, pProto);
                    pItem->m_cText.m_cParams.SetText(pWaypoint->GetMapNoteString());
                    cItem.m_nHeight = 25;
                    pItem->SetExtent(cItem);
                    pItem->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAreaMap::OnEnterWaypoint);
                    pItem->AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelAreaMap::OnExitWaypoint);
                    lItems.Add(pItem);
                }
                m_nNumPoints++;
            }
        }
        pObject = g_pAppBase->GetCampaign()->GetNext(nArea, OBJECT_TYPE_WAYPOINT, nIterator);
    }
    pObject = g_pAppBase->GetCampaign()->GetFirst(nArea, OBJECT_TYPE_CREATURE, nIterator);
    while (pObject)
    {
        CCreature* pCreature = (CCreature*)pObject;
        if (pCreature->m_bPlotGiver && pCreature->IsActive() && !pCreature->GetIsStunnedOrKnockedDown())
        {
            Vector vPosition = pCreature->m_cPositional.m_vPosition;
            WorldSpaceToMapSpace(vPosition, vMap);
            if (GetFOWCell((int)vMap.m_fX, (int)vMap.m_fY))
            {
                WorldSpaceToWindowSpace(vPosition, vMap);
                int nHalf = nSize / 2;
                cPoint.m_nWidth = nSize;
                cPoint.m_nHeight = nSize;
                cPoint.m_nLeft = (int)vMap.m_fX - nHalf;
                cPoint.m_nTop = (int)vMap.m_fY - nHalf;
                m_acPoints[m_nNumPoints].SetExtent(cPoint);
                if (bFillList == TRUE)
                {
                    CGuiLabelHilight* pItem = new CGuiLabelHilight;
                    pItem->Initialize(cItem, pProto);
                    pItem->m_cText.m_cParams.SetText(pCreature->GetFullName().GetString(0));
                    cItem.m_nHeight = 25;
                    pItem->SetExtent(cItem);
                    pItem->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAreaMap::OnEnterWaypoint);
                    pItem->AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelAreaMap::OnExitWaypoint);
                    lItems.Add(pItem);
                }
                m_nNumPoints++;
            }
        }
        pObject = g_pAppBase->GetCampaign()->GetNext(nArea, OBJECT_TYPE_CREATURE, nIterator);
    }
    if (bFillList == TRUE)
        m_lbPoints.AddControls(lItems, TRUE, FALSE, FALSE, TRUE);
    if (m_bMiniMap || bFillList)
        SelectClosestWaypoint();
}

// PC 0x00514020
void CPanelAreaMap::WorldSpaceToMapSpace(const Vector& vWorld, Vector& vMap)
{
    vMap = Vector(vWorld.m_fX, vWorld.m_fY, vWorld.m_fZ);
    if (m_nMapWidth < vMap.m_fX)
        vMap.m_fX = (float)m_nMapWidth;
    if (m_nMapHeight < vMap.m_fY)
        vMap.m_fY = (float)m_nMapHeight;
    if (vMap.m_fY < 0.0f)
        vMap.m_fY = 0.0f;
    if (vMap.m_fX < 0.0f)
        vMap.m_fX = 0.0f;
}

// PC 0x005140C0
void CPanelAreaMap::WorldSpaceToWindowSpace(const Vector& vWorld, Vector& vWindow)
{
    CGuiExtent cExtent = m_lblMapImage.m_cExtent;
    WorldSpaceToMapSpace(vWorld, vWindow);
    vWindow = vWindow * m_fScale;
    vWindow.m_fX += cExtent.m_nLeft;
    vWindow.m_fY += cExtent.m_nTop;
}

// PC 0x00514150
void CPanelAreaMap::SelectClosestWaypoint()
{
    int nClosest = 0;
    int nMinDistance = 999999999;
    CGuiExtent cArrow = m_cArrow.m_cExtent;
    cArrow.m_nLeft += cArrow.m_nWidth / 2;
    cArrow.m_nTop += cArrow.m_nHeight / 2;
    for (int i = 0; i < m_nNumPoints; i++)
    {
        CGuiExtent cPoint = m_acPoints[i].m_cExtent;
        cPoint.m_nLeft += cPoint.m_nWidth / 2;
        cPoint.m_nTop += cPoint.m_nHeight / 2;
        int nDeltaX = cArrow.m_nLeft - cPoint.m_nLeft;
        int nDeltaY = cArrow.m_nTop - cPoint.m_nTop;
        int nDistance = nDeltaX * nDeltaX + nDeltaY * nDeltaY;
        if (nDistance < nMinDistance)
        {
            nMinDistance = nDistance;
            nClosest = i;
        }
    }
    if (m_lbPoints.m_nSelectedItem != nClosest)
        m_lbPoints.SetSelectedControl(nClosest, FALSE);
}

// PC 0x00514240
void CPanelAreaMap::OnEnterWaypoint(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        int nItem = m_lbPoints.GetSelectedItem();
        if (nItem >= 0)
            m_acPoints[nItem].m_cParams.SetImage("mapselect");
    }
}

// PC 0x00514290
void CPanelAreaMap::OnExitWaypoint(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        int nItem = m_lbPoints.GetSelectedItem();
        if (nItem >= 0)
            m_acPoints[nItem].m_cParams.SetImage("mappoint");
    }
}

void CPanelAreaMap::MapSpaceToWorldSpace(const Vector& vMap, Vector& vWorld)
{
    vWorld = vMap * m_fScale;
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

// PC 0x005142E0
int CPanelAreaMap::GetFOWCell(int nX, int nY)
{
    EXOASSERT(nX >= 0 && nY >= 0);
    nX /= AREAMAP_FOW_CELL_SIZE;
    nY /= AREAMAP_FOW_CELL_SIZE;
    return m_anFOWCells[nY + (nX >> 5)] & (1 << (nX & 31));
}

void CPanelAreaMap::SetAllFOWCell()
{
    memset(m_anFOWCells, 0xFF, sizeof(m_anFOWCells));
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

// PC 0x00514350
void CPanelAreaMap::SetFOWCell(int nX, int nY)
{
    EXOASSERT(nX >= 0 && nY >= 0);
    nX /= AREAMAP_FOW_CELL_SIZE;
    nY /= AREAMAP_FOW_CELL_SIZE;
    m_anFOWCells[nY + (nX >> 5)] |= 1 << (nX & 31);
}

//

void CPanelAreaMap::ClearFOWCell(int nX, int nY)
{
    EXOASSERT(nX >= 0 && nY >= 0);
    nX /= AREAMAP_FOW_CELL_SIZE;
    nY /= AREAMAP_FOW_CELL_SIZE;
    m_anFOWCells[nY + (nX >> 5)] &= ~(1 << (nX & 31));
}

void CPanelAreaMap::LoadFogOfWar(CResStruct* pStruct, CResGFF* pRes)
{
    BOOL bSuccess;
    pRes->ReadFieldVOID(pStruct, m_anFOWCells, sizeof(m_anFOWCells), "FogOfWar", bSuccess, NULL);
}

void CPanelAreaMap::SaveFogOfWar(CResStruct* pStruct, CResGFF* pRes)
{
    pRes->WriteFieldVOID(pStruct, m_anFOWCells, sizeof(m_anFOWCells), "FogOfWar");
}

// PC 0x00516EC0
CPanelAreaMiniMap::CPanelAreaMiniMap(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_nWorldLeft = 0;
    m_nWorldTop = 0;
    m_fScale = 2.5f;
    m_bMoving = TRUE;
    m_bFollowPlayer = TRUE;
    StartLoadFromLayout("areaminimap");
    InitControl(m_lblMapImage, "LabelMapImage", TRUE);
    InitControl(m_lblCompass, "LabelCompass", TRUE);
    InitControl(m_lblPlayer, "LabelPlayer", TRUE);
    InitControl(m_lblNorth, "lNorth", TRUE);
    InitControl(m_lblMapNote, "lMapNote", TRUE);
    m_lblMapNote.SetEnabledFlag(FALSE);
    StopLoadFromLayout();
    m_lblMapImage.m_cBorder.m_bRotateCentered = true;
    m_lblCompass.m_cBorder.m_bRotateCentered = true;
    m_lblPlayer.m_cBorder.m_bRotateCentered = false;
    m_bFlipped = FALSE;
    m_fFogOfWarAlpha = 1.0f;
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
    SendControlToBack(&m_lblMapImage);
    SetMapMode((eMapMode)g_pAppBase->GetGameOptions()->m_nMiniMapMode);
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

// PC 0x00517230
CPanelAreaMiniMap::~CPanelAreaMiniMap()
{
    if (m_pFogOfWar)
        delete m_pFogOfWar;
    m_pFogOfWar = NULL;
    CleanMapNotes();
}

// PC 0x00516320
void CPanelAreaMiniMap::Draw(float fElapsed)
{
    if (m_eMode != MAP_MODE_OFF)
    {
        Update();
        CGuiPanel::Draw(fElapsed);
    }
    if (m_bMoving && m_cEventScheduler.GetNumPendingEvents() <= 0)
        m_bMoving = FALSE;
}

// PC 0x005143C0
void CPanelAreaMiniMap::DrawBeforeAllControls(float fElapsed)
{
    m_lblCompass.m_bEnabled = FALSE;
    m_lblNorth.m_bEnabled = FALSE;
}

// PC 0x005143E0
void CPanelAreaMiniMap::DrawAfterAllControls(float fElapsed)
{
    if (m_pFogOfWar)
    {
        UpdateFogOfWar();
        CGuiExtent cExtent = m_lblMapImage.m_cExtent;
        Vector vColor(0.0f, 0.0f, 0.0f);
        AurGUIDrawData cData;
        cData.SetExtent(cExtent.m_nLeft, cExtent.m_nTop, cExtent.m_nWidth, cExtent.m_nHeight);
        cData.SetTransforms(CAurGUIImage::GUI_IMAGE_MAPPING_MIRRORED, m_bFlipped ? 180.0f : 0.0f, true);
        cData.SetColor(vColor, m_fFogOfWarAlpha);
        m_pFogOfWar->Draw(cData);
    }
    m_lblCompass.SetEnabledFlag(TRUE);
    m_lblNorth.SetEnabledFlag(TRUE);
    ((CGuiControl*)&m_lblCompass)->Draw(fElapsed);
    ((CGuiControl*)&m_lblNorth)->Draw(fElapsed);
}

// PC 0x005144D0
void CPanelAreaMiniMap::UpdateFogOfWar()
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    int nLeft;
    int nTop;
    int nRight;
    int nBottom;
    pArea->GetFogOfWarDirtyRect(nLeft, nTop, nRight, nBottom);
    m_pFogOfWar->SetBitsFromBitfield((unsigned int**)pArea->m_ppFogOfWar, nLeft, nTop, nRight, nBottom);
    pArea->ClearFogOfWarDirtyRect();
}

// PC 0x00515140
void CPanelAreaMiniMap::Update()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    Vector vPosition = pPlayer->m_cPositional.m_vPosition;
    CGuiExtent cMap = m_lblMapImage.m_cExtent;
    int nCenterX = m_cExtent.m_nWidth >> 1;
    int nCenterY = m_cExtent.m_nHeight >> 1;
    int nOffsetX = 0;
    int nOffsetY = 0;
    if (m_bFollowPlayer)
    {
        int nDiameter = (int)(m_fScale * 2.0f);
        cMap.m_nLeft = (int)((m_nWorldLeft - vPosition.m_fX + m_cExtent.m_nWidth / nDiameter) * m_fScale);
        cMap.m_nTop = (int)((m_cExtent.m_nHeight / nDiameter - (m_nWorldTop - vPosition.m_fY)) * m_fScale);
        if (cMap.m_nLeft > 0)
        {
            nOffsetX = -cMap.m_nLeft;
            cMap.m_nLeft = 0;
        }
        else if (cMap.m_nLeft + cMap.m_nWidth < m_cExtent.m_nWidth)
        {
            nOffsetX = m_cExtent.m_nWidth - cMap.m_nWidth - cMap.m_nLeft;
            cMap.m_nLeft = m_cExtent.m_nWidth - cMap.m_nWidth;
        }
        if (cMap.m_nTop > 0)
        {
            nOffsetY = -cMap.m_nTop;
            cMap.m_nTop = 0;
        }
        else if (cMap.m_nTop + cMap.m_nHeight < m_cExtent.m_nHeight)
        {
            nOffsetY = m_cExtent.m_nHeight - cMap.m_nHeight - cMap.m_nTop;
            cMap.m_nTop = m_cExtent.m_nHeight - cMap.m_nHeight;
        }
    }
    m_lblMapImage.SetExtent(cMap);
    m_cMapExtent = cMap;
    CGuiExtent cPlayer = m_lblPlayer.m_cExtent;
    int nX;
    int nY;
    if (m_bFlipped)
    {
        int nWidth = cPlayer.m_nWidth;
        nX = nCenterX - (nWidth >> 1) - nOffsetX;
        int nHeight = cPlayer.m_nHeight;
        nY = nCenterY - (nHeight >> 1) - nOffsetY;
    }
    else
    {
        nX = nCenterX + nOffsetX - (cPlayer.m_nWidth >> 1);
        nY = nCenterY + nOffsetY - (cPlayer.m_nHeight >> 1);
    }
    nX = max(nX, 0);
    nY = max(nY, 0);
    cPlayer.m_nLeft = min(nX + cPlayer.m_nWidth, m_cExtent.m_nWidth) - cPlayer.m_nWidth;
    cPlayer.m_nTop = min(nY + cPlayer.m_nHeight, m_cExtent.m_nHeight) - cPlayer.m_nHeight;
    m_lblPlayer.SetExtent(cPlayer);
    Vector vOrientation = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.GetOrientation();
    float fYaw = Yaw(vOrientation);
    if (m_bFlipped)
        fYaw += 180.0f;
    m_lblPlayer.m_cBorder.m_cParams.m_fRotation = fYaw;

    // the notes of creatures follow them
    int nNotes = m_lMapNotes.num;
    float fWidth = m_lblMapImage.m_cExtent.m_nWidth / m_fScale;
    float fHeight = m_lblMapImage.m_cExtent.m_nHeight / m_fScale;
    for (int i = 0; i < nNotes; i++)
    {
        CObjectId oid = ((CMiniMapNote*)m_lMapNotes[i].m_nUserData)->m_oidObject;
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oid);
        if (pObject)
        {
            CCreature* pCreature = pObject->AsCCreature();
            CWaypoint* pWaypoint = pObject->AsCWaypoint();
            if (pCreature)
            {
                ((CMiniMapNote*)m_lMapNotes[i].m_nUserData)->m_fX = (pCreature->m_cPositional.m_vPosition.m_fX - m_nWorldLeft) / fWidth;
                ((CMiniMapNote*)m_lMapNotes[i].m_nUserData)->m_fY = (pCreature->m_cPositional.m_vPosition.m_fY - m_nWorldTop + fHeight) / fHeight;
                if (pCreature->m_bPlotGiver && pCreature->IsActive() && !pCreature->GetIsStunnedOrKnockedDown())
                    m_lMapNotes[i].SetEnabledFlag(TRUE);
                else
                    m_lMapNotes[i].SetEnabledFlag(FALSE);
            }
            else if (pWaypoint)
            {
                BOOL bShow = pWaypoint->m_bMapNoteEnabled && pWaypoint->m_bMapNoteDisplay;
                m_lMapNotes[i].SetEnabledFlag(bShow);
            }
        }
    }
    RepositionMapNotes(cMap, 0.0f);
}

// PC 0x005147B0
void CPanelAreaMiniMap::RepositionMapNotes(CGuiExtent cExtent, float fDelay)
{
    int nNotes = m_lMapNotes.num;
    CGuiExtent cPanel = m_cExtent;
    for (int i = 0; i < nNotes; i++)
    {
        CGuiExtent cNote = m_lMapNotes[i].m_cExtent;
        CMiniMapNote* pNote = (CMiniMapNote*)m_lMapNotes[i].m_nUserData;
        int nX = cExtent.m_nLeft + (int)(cExtent.m_nWidth * pNote->m_fX);
        int nY = cExtent.m_nTop + (cExtent.m_nHeight - (int)(cExtent.m_nHeight * pNote->m_fY));
        if (m_bFlipped)
        {
            nX = cPanel.m_nWidth - nX;
            nY = cPanel.m_nHeight - nY;
        }
        cNote.m_nLeft = nX;
        cNote.m_nTop = nY;
        m_lMapNotes[i].m_cEventScheduler.AddEventMove(m_lMapNotes[i].m_cExtent, cNote, 0.0f, fDelay, GUI_EVENT_TYPE_REPLACE);
    }
}

// PC 0x00516370
void CPanelAreaMiniMap::SetImage(CResRef& cImage)
{
    m_lblMapImage.m_cBorder.m_cParams.SetFillImage(cImage, FALSE);
    if (!cImage.IsValid())
        SetMapMode(MAP_MODE_OFF);
    else if (m_bFlipped)
        m_lblMapImage.m_cBorder.m_cParams.m_fRotation = 180.0f;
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

// PC 0x005179B0
void CPanelAreaMiniMap::SetArea(int nRow)
{
    C2DA* pMapInfo = g_pRules->Get2DArrays()->GetWorldMapTable();
    if (pMapInfo->GetNumRows() <= nRow)
    {
        EXOWARNING(FALSE, "Trying to get the minimap of an area not in the mini map 2da");
    }
    else
    {
    m_nWorldLeft = GetMapInfoINT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_LEFT);
    m_nWorldTop = GetMapInfoINT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_TOP);
    int nWidth = GetMapInfoINT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_RIGHT) - m_nWorldLeft;
    int nHeight = m_nWorldTop - GetMapInfoINT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_BOTTOM);
    m_fScale = GetMapInfoFLOAT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_SCALE);
    m_bFlipped = GetMapInfoINT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_FLIPPED);
    m_fFogOfWarAlpha = GetMapInfoFLOAT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_FOG_ALPHA);
    nWidth = (int)(nWidth * m_fScale);
    nHeight = (int)(nHeight * m_fScale);
    m_lblMapImage.SetExtent(CGuiExtent(0, 0, nWidth, nHeight));
    CExoString sMap;
    pMapInfo->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_MAP, &sMap);
    CResRef cMap(sMap);
    SetImage(cMap);
    CExoString sTag;
    pMapInfo->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_TAG, &sTag);
    LoadMapNotes(sTag);
    m_bFollowPlayer = GetMapInfoINT(pMapInfo, nRow, WORLDMAPINFO_COLUMN_FOLLOW_PLAYER);
    }
}

// PC 0x00517320
void CPanelAreaMiniMap::LoadMapNotes(CExoString sAreaTag)
{
    CleanMapNotes();
    float fWidth = m_lblMapImage.m_cExtent.m_nWidth / m_fScale;
    float fHeight = m_lblMapImage.m_cExtent.m_nHeight / m_fScale;
    unsigned int nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(sAreaTag);
    unsigned int nCount = g_pAppBase->GetCampaign()->GetListSize(nArea, OBJECT_TYPE_WAYPOINT, TRUE);
    unsigned int nIndex;
    CMiniMapNote* pNote;
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        CWaypoint* pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_WAYPOINT, nIndex, TRUE)->AsCWaypoint();
        if (pWaypoint)
        {
            pNote = new CMiniMapNote;
            pNote->m_lsName = pWaypoint->GetMapNote();
            pNote->m_fX = (pWaypoint->m_cPositional.GetPosition().m_fX - m_nWorldLeft) / fWidth;
            pNote->m_fY = (pWaypoint->m_cPositional.GetPosition().m_fY - m_nWorldTop + fHeight) / fHeight;
            pNote->m_oidObject = pWaypoint->GetId();
            m_lMapNotes.Add();
            int nNote = m_lMapNotes.GetSize() - 1;
            m_lMapNotes[nNote].Initialize(m_lblMapNote.m_cExtent, &m_lblMapNote);
            m_lMapNotes[nNote].SetUserData((int)pNote);
            m_lMapNotes[nNote].SetEnabledFlag(TRUE);
            CResRef cIcon = pWaypoint->GetMapNoteIcon();
            if (cIcon.GetLength() <= 0)
                cIcon = "ui_mp_reg";
            m_lMapNotes[nNote].m_cBorder.GetParams().SetFillImage(cIcon);
        }
    }
    m_nNumWaypointNotes = m_lMapNotes.GetSize();
    nCount = g_pAppBase->GetCampaign()->GetListSize(nArea, OBJECT_TYPE_CREATURE, TRUE);
    for (nIndex = 0; nIndex < nCount; nIndex++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_CREATURE, nIndex, TRUE)->AsCCreature();
        if (pCreature)
        {
            pNote = new CMiniMapNote;
            pNote->m_lsName = pCreature->GetFullName();
            pNote->m_fX = (pCreature->m_cPositional.GetPosition().m_fX - m_nWorldLeft) / fWidth;
            pNote->m_fY = (pCreature->m_cPositional.GetPosition().m_fY - m_nWorldTop + fHeight) / fHeight;
            pNote->m_oidObject = pCreature->GetId();
            m_lMapNotes.Add();
            int nNote = m_lMapNotes.GetSize() - 1;
            m_lMapNotes[nNote].Initialize(m_lblMapNote.m_cExtent, &m_lblMapNote);
            m_lMapNotes[nNote].SetUserData((int)pNote);
            m_lMapNotes[nNote].SetEnabledFlag(TRUE);
            BOOL bPlotGiver = pCreature->m_bPlotGiver;
            if (!bPlotGiver || !pCreature->IsActive() || pCreature->GetIsStunnedOrKnockedDown())
                m_lMapNotes[nNote].SetEnabledFlag(FALSE);
            m_lMapNotes[nNote].m_cBorder.GetParams().SetFillImage("ui_mp_plot");
        }
    }
    int nNotes = m_lMapNotes.GetSize();
    for (int i = 0; i < nNotes; i++)
    {
        AddControl(&m_lMapNotes[i]);
    }
    RepositionMapNotes(m_cExtent, 0.0f);
}

// PC 0x00517C60
void CPanelAreaMiniMap::SetArea(CExoString sAreaTag)
{
    C2DA* pMapInfo = g_pRules->Get2DArrays()->GetWorldMapTable();
    int nRows = pMapInfo->GetNumRows();
    CExoString sTag;
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        pMapInfo->GetCExoStringEntry(nRow, WORLDMAPINFO_COLUMN_TAG, &sTag);
        if (sTag.CompareNoCase(sAreaTag))
        {
            SetArea(nRow);
            return;
        }
    }
}

// PC 0x00516500
void CPanelAreaMiniMap::CycleMode()
{
    if (!m_lblMapImage.m_cBorder.m_cParams.m_cFillImage.IsValid())
    {
        SetMapMode(MAP_MODE_OFF);
    }
    else
    {
        switch (m_eMode)
        {
        case MAP_MODE_OFF:
            SetMapMode(MAP_MODE_SMALL);
            break;
        case MAP_MODE_SMALL:
            SetMapMode(MAP_MODE_LARGE);
            break;
        case MAP_MODE_LARGE:
            SetMapMode(MAP_MODE_OFF);
            break;
        }
    }
}

// PC 0x00515630
void CPanelAreaMiniMap::SetMapMode(eMapMode eMode)
{
    m_eMode = eMode;
    CGuiExtent cFrom = m_cExtent;
    CGuiExtent cTo;
    float fDelay = 0.0f;
    switch (eMode)
    {
    case MAP_MODE_OFF:
        cTo = g_cOffExtent;
        fDelay = 0.0f;
        break;
    case MAP_MODE_SMALL:
        cTo = g_cSmallExtent;
        fDelay = 0.0f;
        break;
    case MAP_MODE_LARGE:
        cFrom = g_cSmallExtent;
        cTo = g_cLargeExtent;
        fDelay = 0.25f;
        break;
    }
    CGuiExtent cImageExtent = m_lblMapImage.m_cExtent;
    if (cTo.m_nWidth > cImageExtent.m_nWidth)
    {
        int nRight = cTo.GetRight();
        cTo.m_nWidth = cImageExtent.m_nWidth;
        cTo.m_nLeft = nRight - cTo.m_nWidth;
    }
    if (cTo.m_nHeight > cImageExtent.m_nHeight)
    {
        cTo.m_nHeight = cImageExtent.m_nHeight;
    }
    cTo.m_nWidth -= 3;
    cTo.m_nHeight -= 3;
    cTo.m_nTop += 1;
    cTo.m_nLeft += 1;
    m_cEventScheduler.AddEventMove(cFrom, cTo, fDelay, 0.0f, GUI_EVENT_TYPE_REPLACE);
    HideMapNotes(FALSE, 0.0f);
    RepositionMapNotes(cTo, fDelay);
    HideMapNotes(TRUE, fDelay);
    cTo.m_nWidth += 2;
    cTo.m_nHeight += 2;
    cTo.m_nLeft = cTo.m_nTop = -1;
    cFrom.m_nLeft = 0;
    cFrom.m_nTop = 0;
    m_lblCompass.m_cEventScheduler.AddEventMove(cFrom, cTo, fDelay, 0.0f, GUI_EVENT_TYPE_REPLACE);
    SetAlpha(1.0f);
    m_bMoving = TRUE;
    g_pAppBase->GetGameOptions()->m_nMiniMapMode = m_eMode;
}

// PC 0x00514980
void CPanelAreaMiniMap::HideMapNotes(BOOL bShow, float fDelay)
{
    int nNotes = m_lMapNotes.num;
    for (int i = 0; i < nNotes; i++)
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
        m_lMapNotes[i].m_cEventScheduler.AddEventFade(fFrom, fTo, 0.0f, fDelay, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
}

// PC 0x00514540
void CPanelAreaMiniMap::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    CGuiExtent cNorth = m_lblNorth.m_cExtent;
    cNorth.m_nLeft = cExtent.m_nWidth / 2 - cNorth.m_nWidth / 2;
    m_lblNorth.SetExtent(cNorth);
}

BOOL CPanelAreaMiniMap::IsOn()
{
    return m_eMode != MAP_MODE_OFF && GetVisible();
}

// PC 0x00517180
void CPanelAreaMiniMap::CleanMapNotes()
{
    for (int i = 0; i < m_lMapNotes.num; i++)
    {
        delete (CMiniMapNote*)m_lMapNotes[i].m_nUserData;
    }
    m_lMapNotes.SetSize(0);
}
