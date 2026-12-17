///////////////////////////////////////////////////////////////////////////////
//  carea.cpp
//
//  An area of the campaign: its rooms, objects, hex grid and fog of war.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "carea.h"
#include "croomsurfacemesh.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "crules.h"
#include "cguimanager.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ccreatureappearance.h"
#include "cgroundpile.h"
#include "careaambients.h"
#include "cscriptevent.h"
#include "hexgridparser.h"
#include "aimaster.h"
#include "../script/script.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"

// PC 0x004B2B20
CArea::CArea()
{
    SetParents();
    CGameObject* pObject = this;
    if (pObject->GetCGameObject_AI())
    {
        pObject->GetCGameObject_AI()->m_nAILevel = AI_LEVEL_LOW;
    }
    m_pRewardsTable = NULL;
    m_pTreasureTable = NULL;
    m_pVisibilityGraph = NULL;
    m_pScene = NULL;
}

// PC 0x004B50B0
void CArea::Clean()
{
    CGameObject::Clean();
    m_nAreaState = AREA_STATE_INACTIVE;
    while (m_lGroundPiles.num)
    {
        delete m_lGroundPiles[0];
        m_lGroundPiles.DelIndex(0);
    }
    delete m_pVisibilityGraph;
    m_pVisibilityGraph = NULL;
}

// PC 0x004ACF00
void CArea::Init()
{
    CGameObject::Init();
    m_bAllowFadingSettings = FALSE;
    m_pAreaAmbients = NULL;
    m_bOceanOverride = FALSE;
    m_bMusicOverride = FALSE;
    m_nMusicOverride = 0xFFFF;
}

// PC 0x004AF570
void CArea::DeactivateArea()
{
    g_pAppBase->m_pGuiManager->DeletePanel(PANEL_AREA_MAP);
    g_pAppBase->m_pCampaign->GetPlayerCreature()->Deactivate(FALSE);
    delete m_pAreaAmbients;
    m_pAreaAmbients = NULL;
    DeallocFogOfWar();
    delete[] m_pRooms;
    m_pRooms = NULL;
    m_nRooms = 0;
    DeactivateObjects(OBJECT_TYPE_CREATURE, TRUE);
    DeactivateObjects(OBJECT_TYPE_TRIGGER, TRUE);
    DeactivateObjects(OBJECT_TYPE_PROJECTILE, TRUE);
    DeactivateObjects(OBJECT_TYPE_PLACEABLE, TRUE);
    DeactivateObjects(OBJECT_TYPE_WAYPOINT, TRUE);
    DeactivateObjects(OBJECT_TYPE_SOUND, TRUE);
    DeactivateObjects(OBJECT_TYPE_CROWD, TRUE);
    DeactivateObjects(OBJECT_TYPE_STORE, TRUE);
    g_pAppBase->m_pCampaign->ClearTagLookup();
    CGameObject::Deactivate(FALSE);
    delete m_pRewardsTable;
    m_pRewardsTable = NULL;
    delete m_pTreasureTable;
    m_pTreasureTable = NULL;
}

// PC 0x004AE330
void CArea::DeallocFogOfWar()
{
    if (m_ppFogOfWar)
    {
        for (int nRow = 0; nRow < m_nFogOfWarHeight; nRow++)
        {
            delete[] m_ppFogOfWar[nRow];
        }
        delete[] m_ppFogOfWar;
        m_ppFogOfWar = NULL;
    }
}

// PC 0x004AD3A0
void CArea::DeactivateObjects(unsigned long nObjectType, int bKeepActive)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    unsigned long nArea = m_oidSelf.GetArea();
    unsigned long nObject;
    unsigned long nObjects = pCampaign->GetListSize(nArea, nObjectType, TRUE);
    for (nObject = 0; nObject < nObjects; nObject++)
    {
        pCampaign->GetGameObject(nArea, nObjectType, nObject, TRUE)->Deactivate(bKeepActive);
    }
    nObjects = pCampaign->GetListSize(nArea, nObjectType, FALSE);
    for (nObject = 0; nObject < nObjects; nObject++)
    {
        pCampaign->GetGameObject(nArea, nObjectType, nObject, FALSE)->Deactivate(bKeepActive);
    }
}

// TODO 0x004B51C0 CArea::ActivateArea
// TODO 0x004ACF30 CArea::LoadGlobalPerformanceSettings
// TODO 0x004B3610 CArea::LoadRooms
// PC 0x004AD2D0
BOOL CArea::LoadHexGrid()
{
    CRes cRes;
    BOOL bLoaded;
    g_pExoResMan->SetResObject(m_cResRef, RESTYPE_HEX, &cRes);
    char* pData = (char*)cRes.Demand();
    if (pData && (int)cRes.GetSize() > 0)
    {
        CHexGridParser cParser;
        bLoaded = cParser.LoadHexGrid(&m_cGrid, pData, pData + cRes.GetSize());
    }
    else
    {
        bLoaded = FALSE;
    }
    cRes.Release();
    g_pExoResMan->ReleaseResObject(&cRes);
    return bLoaded;
}
// TODO 0x004B2DC0 CArea::ActivateAreaObjects
// TODO 0x004AF6A0 CArea::ActivateObjects

// PC 0x004B2120
void CArea::InitFogOfWar()
{
    int nRow = 0;
    m_fWorldBottom = 0.0f;
    m_fWorldLeft = 0.0f;
    m_fFogOfWarScaleX = 0.0f;
    m_fFogOfWarScaleY = 0.0f;
    float fTop = 0.0f;
    float fRight = 0.0f;
    C2DA* pWorldMapInfo = g_pRules->m_p2DArrays->GetWorldMapInfoTable();
    CExoString sAreaTag = g_pAppBase->m_pCampaign->GetActiveArea()->m_sTag;
    CExoString sTag;
    for (nRow = 0; nRow < pWorldMapInfo->GetNumRows(); nRow++)
    {
        BOOL bTag = pWorldMapInfo->GetCExoStringEntry(nRow, CExoString("Tag"), &sTag);
        if (bTag && sTag.CompareNoCase(sAreaTag))
        {
            pWorldMapInfo->GetFLOATEntry(nRow, CExoString("Top"), &fTop);
            pWorldMapInfo->GetFLOATEntry(nRow, CExoString("Bottom"), &m_fWorldBottom);
            pWorldMapInfo->GetFLOATEntry(nRow, CExoString("Right"), &fRight);
            pWorldMapInfo->GetFLOATEntry(nRow, CExoString("Left"), &m_fWorldLeft);
            break;
        }
    }
    float fWidth = (float)fabs(m_fWorldLeft - fRight);
    m_fWorldWidth = fWidth;
    float fHeight = (float)fabs(fTop - m_fWorldBottom);
    m_fWorldHeight = fHeight;
    if (fWidth == 0.0f || fHeight == 0.0f)
    {
        m_ppFogOfWar = NULL;
    }
    else
    {
        m_fFogOfWarScaleX = FOG_OF_WAR_MAP_WIDTH / fWidth;
        m_fFogOfWarScaleY = FOG_OF_WAR_MAP_HEIGHT / fHeight;
        if (!m_nFogOfWarWidth || !m_nFogOfWarHeight)
        {
            m_nFogOfWarHeight = (int)ceil(fHeight);
            m_nFogOfWarWidth = (int)ceil(m_fWorldWidth);
            AllocFogOfWar();
        }
        m_nFogOfWarDirtyLeft = 0;
        m_nFogOfWarDirtyTop = 0;
        m_nFogOfWarDirtyRight = m_nFogOfWarWidth;
        m_nFogOfWarDirtyBottom = m_nFogOfWarHeight;
    }
}

// PC 0x004AF980
void CArea::ShowAllGroundPiles(int bShow)
{
    int nGroundPiles = m_lGroundPiles.num;
    for (int nGroundPile = 0; nGroundPile < nGroundPiles; nGroundPile++)
    {
        if (bShow)
        {
            m_lGroundPiles[nGroundPile]->UnHide();
        }
        else
        {
            m_lGroundPiles[nGroundPile]->Hide();
        }
    }
}

// PC 0x004AD450
void CArea::UnloadRooms()
{
    Scene* pScene = (Scene*)m_pScene;
    if (pScene)
    {
        for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
        {
            pScene->UnloadRoom(m_pRooms[nRoom].m_pAuroraRoom);
        }
    }
}

// PC 0x004AD500
BOOL CArea::ClearLineOfSight(const Vector& vStart, const Vector& vEnd, Vector* pvHit)
{
    Vector vHit;
    float fNearest = 10000000.0f;
    BOOL bClear = TRUE;
    if (pvHit == NULL)
    {
        return TRUE;
    }
    for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
    {
        if (!m_pRooms[nRoom].ClearLineOfSight(vStart, vEnd, &vHit))
        {
            Vector vDistance = vHit - vStart;
            float fDistance = vDistance * vDistance;
            if (fDistance < fNearest)
            {
                fNearest = fDistance;
                *pvHit = vHit;
                bClear = FALSE;
            }
        }
    }
    return bClear;
}

// PC 0x004AD620
int CArea::GetRoomIndex(const Vector& vPosition)
{
    Vector vTop(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ + 1000.0f);
    Vector vBottom(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ - 1000.0f);
    CRoomSurfaceMeshHitInfo cHitInfo(0xFFFFFFFF, REQUIREMENT_LIST_ALL);
    cHitInfo.m_nMaterialMask = 0;
    for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
    {
        if (m_pRooms[nRoom].CheckAABBAll(vTop, vBottom, cHitInfo))
        {
            return nRoom;
        }
    }
    return -1;
}

// TODO 0x004B3F20 CArea::Load
// TODO 0x004AFA20 CArea::LoadObjectList

// PC 0x004B2950
void CArea::LoadFogOfWar(CResStruct* pStruct, CResGFF* pRes)
{
    int bSuccess = FALSE;
    m_ppFogOfWar = NULL;
    m_nFogOfWarWidth = pRes->ReadFieldINT(pStruct, "FogOfWarW", bSuccess, 0);
    m_nFogOfWarHeight = pRes->ReadFieldINT(pStruct, "FogOfWarH", bSuccess, 0);
    if (m_nFogOfWarWidth && m_nFogOfWarHeight)
    {
        AllocFogOfWar();
        int nLongs = (int)ceil(m_nFogOfWarWidth / 32.0f);
        unsigned long* pFogOfWar = new unsigned long[nLongs * m_nFogOfWarHeight];
        pRes->ReadFieldVOID(pStruct, pFogOfWar, nLongs * m_nFogOfWarHeight * sizeof(unsigned long), "FogOfWar", bSuccess, NULL);
        for (int nRow = 0; nRow < m_nFogOfWarHeight; nRow++)
        {
            for (int nLong = 0; nLong < nLongs; nLong++)
            {
                m_ppFogOfWar[nRow][nLong] = pFogOfWar[nRow * nLongs + nLong];
            }
        }
        delete[] pFogOfWar;
    }
    m_nFogOfWarDirtyLeft = 0;
    m_nFogOfWarDirtyTop = 0;
    m_nFogOfWarDirtyRight = m_nFogOfWarWidth;
    m_nFogOfWarDirtyBottom = m_nFogOfWarHeight;
}

// TODO 0x004AE9C0 CArea::PreLoadVOBanks
// TODO 0x004B45D0 CArea::Save
// TODO 0x004AFD90 CArea::SaveObjectList

// PC 0x004AE210
void CArea::SaveFogOfWar(CResStruct* pStruct, CResGFF* pRes)
{
    if (m_nFogOfWarWidth)
    {
        pRes->WriteFieldINT(pStruct, m_nFogOfWarWidth, "FogOfWarW");
    }
    if (m_nFogOfWarHeight)
    {
        pRes->WriteFieldINT(pStruct, m_nFogOfWarHeight, "FogOfWarH");
    }
    int nLongs = (int)ceil(m_nFogOfWarWidth / 32.0f);
    unsigned long* pFogOfWar = new unsigned long[nLongs * m_nFogOfWarHeight];
    for (int nRow = 0; nRow < m_nFogOfWarHeight; nRow++)
    {
        for (int nLong = 0; nLong < nLongs; nLong++)
        {
            pFogOfWar[nRow * nLongs + nLong] = m_ppFogOfWar[nRow][nLong];
        }
    }
    pRes->WriteFieldVOID(pStruct, pFogOfWar, nLongs * m_nFogOfWarHeight * sizeof(unsigned long), "FogOfWar");
    delete[] pFogOfWar;
}

// TODO 0x004B0030 CArea::Update
// TODO 0x004AEE00 CArea::ShouldCutsceneUpdateRooms
// TODO 0x004AD960 CArea::DotArtLoadScene
// TODO 0x004B03E0 CArea::DotArtLoadRoom

// PC 0x004ADF00
void CArea::OnEnterNewRoom(CRoom* pPreviousRoom, CRoom* pRoom, int bFade)
{
    if (m_nAreaState == AREA_STATE_ACTIVE)
    {
        pRoom->SetRoomSettings(this, pPreviousRoom, TRUE, bFade);
    }
}

CAurCamera* CArea::RSRGetCamera()
{
    return g_pAppBase->m_pCampaign->m_pCamera;
}

CPlayerCreature* CArea::RSRGetPlayerCreature()
{
    return g_pAppBase->m_pCampaign->GetPlayerCreature();
}

// PC 0x004AD6F0
void CArea::CalculateRoom()
{
    g_pAppBase->m_pCampaign->CalculateRoom(m_oidSelf.GetArea());
}

// PC 0x004AD720
CObjectId CArea::GetNearest(const Vector& vPosition, unsigned long nObjectType, float fRange, unsigned char nNth)
{
    return g_pAppBase->m_pCampaign->GetNearest(m_oidSelf.GetArea(), vPosition, nObjectType, fRange, nNth);
}

// PC 0x004AD770
int CArea::GetAllInRange(const Vector& vPosition, unsigned long nObjectType, float fRange, CObjectId** ppList, int bSelectable)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    return pCampaign->GetAllInRange(m_oidSelf.GetArea(), vPosition, nObjectType, fRange, ppList, TRUE, FALSE);
}

// PC 0x004AD7B0
CObjectId CArea::GetNearestSelectable(const Vector& vPosition, float fRange, int& nCount, float fAngle, CObjectId oidExclude, int bHostile)
{
    return g_pAppBase->m_pCampaign->GetNearestSelectable(m_oidSelf.GetArea(), vPosition, fRange, nCount, fAngle, oidExclude, bHostile);
}

// PC 0x004AD810
CGameObject* CArea::GetFirstObject(unsigned long nObjectFilter, unsigned long& nIterator)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    return pCampaign->GetFirst(m_oidSelf.GetArea(), nObjectFilter, (unsigned int&)nIterator);
}

// PC 0x004AD850
CGameObject* CArea::GetNextObject(unsigned long nObjectFilter, unsigned long& nIterator)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    return pCampaign->GetNext(m_oidSelf.GetArea(), nObjectFilter, (unsigned int&)nIterator);
}

// PC 0x004B4B90
void CArea::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_ARE);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResArea();
        strncpy(((CResArea*)m_pStaticCResObject)->m_szFileType, "ARE ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_ARE, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004AD890
void CArea::OnCreate()
{
    CResRef* pScript = GetOnCreateScript();
    if (pScript && pScript->IsValid())
    {
        CExoString sScript;
        AurPostString("Area OnCreate", 0, 20, 1.0f);
        sScript = pScript->GetResRefStr();
        g_pAppBase->m_pVirtualMachine->RunScript(&sScript, m_oidSelf.m_nId, TRUE);
    }
}

// TODO 0x004B1BB0 CArea::ClearCreaturesFromPath

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004B1FC0
void CArea::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    CExoString sScript;
    CVirtualMachine* pVirtualMachine = g_pAppBase->m_pVirtualMachine;
    if (nEventId == CAIMaster::EVENT_TIMED_EVENT)
    {
        CVirtualMachineScript* pTimedScript = cData.GetAsCVirtualMachineScript();
        if (pTimedScript)
        {
            g_pAppBase->m_pVirtualMachine->RunScriptSituation(pTimedScript, m_oidSelf.m_nId, TRUE);
            cData.SetNull();
        }
    }
    if (nEventId != CAIMaster::EVENT_SIGNAL_EVENT)
    {
        cData.Free();
        return;
    }

    CScriptEvent* pEvent = cData.ReleaseAsCScriptEvent();
    EXOASSERTMSG(pEvent, "CArea::EventHandler processing an event without a CScriptEvent when one was expected.");
    if (pEvent->m_nType == SCRIPTEVENT_TYPE_USERDEFINED)
    {
        GetCGameObject_AI()->m_nUserDefinedEventNumber = pEvent->GetInteger(0);
        CResRef* pScript = GetScript(SCRIPT_AREA_ON_USER_DEFINED);
        if (pScript)
        {
            pScript->CopyToString(sScript);
            pVirtualMachine->RunScript(&sScript, m_oidSelf.m_nId, TRUE);
        }
        delete pEvent;
    }
    else
    {
        delete pEvent;
        cData.Free();
    }
}

// PC 0x004ADF80
void CArea::EnableHalfShadowsAllCreatures()
{
    unsigned int nIterator;
    for (CGameObject* pObject = g_pAppBase->m_pCampaign->m_lCreatures.GetFirst(nIterator); pObject;
         pObject = g_pAppBase->m_pCampaign->m_lCreatures.GetNext(nIterator))
    {
        CCreatureAppearance* pAppearance = ((CCreature*)pObject)->m_pAppearance;
        if (pAppearance)
        {
            pAppearance->EnableHalfShadows();
        }
    }
}

// PC 0x004AE390
void CArea::AllocFogOfWar()
{
    DeallocFogOfWar();
    if (m_nFogOfWarHeight != 0.0f && m_nFogOfWarWidth != 0.0f)
    {
        int nLongs = (int)ceil(m_nFogOfWarWidth / 32.0f);
        m_ppFogOfWar = new unsigned long*[m_nFogOfWarHeight];
        for (int nRow = 0; nRow < m_nFogOfWarHeight; nRow++)
        {
            m_ppFogOfWar[nRow] = new unsigned long[nLongs];
            memset(m_ppFogOfWar[nRow], 0, nLongs * sizeof(unsigned long));
        }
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
// PC 0x004ADFD0
BOOL CArea::GetFOWCellByCellIndex(int nX, int nY)
{
    if (!m_ppFogOfWar)
    {
        return FALSE;
    }
    EXOASSERTMSG(nX >= 0 && nY >= 0, "GetFOWCellByCellIndex(): Invalid values. Need Entry in Worldmapinfo.2da");
    if (nY >= m_nFogOfWarHeight || nX >= m_nFogOfWarWidth)
    {
        return FALSE;
    }
    return m_ppFogOfWar[nY][nX >> 5] & (1 << (nX & 31));
}

// PC 0x004B2460
BOOL CArea::GetFOWCellWorldSpace(Vector& vPosition)
{
    float fY = (vPosition.m_fY - m_fWorldBottom) / m_fWorldHeight;
    int nX = (int)ceil((vPosition.m_fX - m_fWorldLeft) / m_fWorldWidth * m_nFogOfWarWidth);
    return GetFOWCellByCellIndex(nX, (int)ceil(m_nFogOfWarHeight * (1.0f - fY)));
}

// PC 0x004B2510
void CArea::ClearFOWCellWorldSpace(Vector& vPosition)
{
    if (!m_ppFogOfWar)
    {
        return;
    }
    Vector vCell = vPosition;
    for (vCell.m_fX = vPosition.m_fX - FOG_OF_WAR_REVEAL_RADIUS; vPosition.m_fX + FOG_OF_WAR_REVEAL_RADIUS > vCell.m_fX; vCell.m_fX = vCell.m_fX + 1.0f)
    {
        for (vCell.m_fY = vPosition.m_fY - FOG_OF_WAR_REVEAL_RADIUS; vPosition.m_fY + FOG_OF_WAR_REVEAL_RADIUS > vCell.m_fY; vCell.m_fY = vCell.m_fY + 1.0f)
        {
            Vector vDistance;
            vDistance = vPosition - vCell;
            if (vDistance * vDistance <= FOG_OF_WAR_REVEAL_RADIUS * FOG_OF_WAR_REVEAL_RADIUS)
            {
                float fRelativeY = (vCell.m_fY - m_fWorldBottom) / m_fWorldHeight;
                int nX = (int)ceil((vCell.m_fX - m_fWorldLeft) / m_fWorldWidth * m_nFogOfWarWidth);
                int nY = (int)ceil((1.0f - fRelativeY) * m_nFogOfWarHeight);
                if (nX >= 0 && nX < m_nFogOfWarWidth && nY >= 0 && nY < m_nFogOfWarHeight)
                {
                    m_ppFogOfWar[nY][nX >> 5] &= ~(1 << (nX & 31));
                    AddFogOfWarDirtyRect(nX, nY, nX, nY);
                }
            }
        }
    }
}

// PC 0x004AE090
void CArea::AddFogOfWarDirtyRect(int nLeft, int nTop, int nRight, int nBottom)
{
    int nDirtyLeft = m_nFogOfWarDirtyLeft;
    int nDirtyRight = m_nFogOfWarDirtyRight;
    if (nDirtyLeft > nDirtyRight || m_nFogOfWarDirtyTop > m_nFogOfWarDirtyBottom)
    {
        m_nFogOfWarDirtyLeft = nLeft;
        m_nFogOfWarDirtyTop = nTop;
        m_nFogOfWarDirtyRight = nRight;
        m_nFogOfWarDirtyBottom = nBottom;
        return;
    }
    int nDirtyTop = m_nFogOfWarDirtyTop;
    int nDirtyBottom = m_nFogOfWarDirtyBottom;
    m_nFogOfWarDirtyLeft = nLeft < nDirtyLeft ? nLeft : nDirtyLeft;
    m_nFogOfWarDirtyTop = nTop < nDirtyTop ? nTop : nDirtyTop;
    m_nFogOfWarDirtyRight = nRight > nDirtyRight ? nRight : nDirtyRight;
    m_nFogOfWarDirtyBottom = nBottom > nDirtyBottom ? nBottom : nDirtyBottom;
}

// PC 0x004B2730
void CArea::SetFOWCellWorldSpace(Vector& vPosition)
{
    if (!m_ppFogOfWar)
    {
        return;
    }
    Vector vCell = vPosition;
    for (vCell.m_fX = vPosition.m_fX - FOG_OF_WAR_REVEAL_RADIUS; vPosition.m_fX + FOG_OF_WAR_REVEAL_RADIUS > vCell.m_fX; vCell.m_fX = vCell.m_fX + 1.0f)
    {
        for (vCell.m_fY = vPosition.m_fY - FOG_OF_WAR_REVEAL_RADIUS; vPosition.m_fY + FOG_OF_WAR_REVEAL_RADIUS > vCell.m_fY; vCell.m_fY = vCell.m_fY + 1.0f)
        {
            Vector vDistance;
            vDistance = vPosition - vCell;
            if (vDistance * vDistance <= FOG_OF_WAR_REVEAL_RADIUS * FOG_OF_WAR_REVEAL_RADIUS)
            {
                float fRelativeY = (vCell.m_fY - m_fWorldBottom) / m_fWorldHeight;
                int nX = (int)ceil((vCell.m_fX - m_fWorldLeft) / m_fWorldWidth * m_nFogOfWarWidth);
                int nY = (int)ceil((1.0f - fRelativeY) * m_nFogOfWarHeight);
                if (nX >= 0 && nX < m_nFogOfWarWidth && nY >= 0 && nY < m_nFogOfWarHeight)
                {
                    m_ppFogOfWar[nY][nX >> 5] |= 1 << (nX & 31);
                    AddFogOfWarDirtyRect(nX, nY, nX, nY);
                }
            }
        }
    }
}

// PC 0x004AE050
void CArea::GetFogOfWarDirtyRect(int& nLeft, int& nTop, int& nRight, int& nBottom)
{
    nLeft = m_nFogOfWarDirtyLeft;
    nTop = m_nFogOfWarDirtyTop;
    nRight = m_nFogOfWarDirtyRight;
    nBottom = m_nFogOfWarDirtyBottom;
}

// PC 0x004AE150
void CArea::SetAllFOWExplored()
{
    if (m_ppFogOfWar)
    {
        int nLongs = (int)ceil(m_nFogOfWarWidth / 32.0f);
        for (int nRow = 0; nRow < m_nFogOfWarHeight; nRow++)
        {
            memset(m_ppFogOfWar[nRow], 0xFF, nLongs * sizeof(unsigned long));
        }
    }
    m_nFogOfWarDirtyLeft = 0;
    m_nFogOfWarDirtyTop = 0;
    m_nFogOfWarDirtyRight = m_nFogOfWarWidth;
    m_nFogOfWarDirtyBottom = m_nFogOfWarHeight;
}

// PC 0x004AE480
void CArea::StopAllRoomAnimations()
{
    for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
    {
        m_pRooms[nRoom].StopLoopingAnimations();
    }
}

// PC 0x004AE4C0
void CArea::StartAllRoomAnimations()
{
    for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
    {
        m_pRooms[nRoom].PlayLoopingAnimations();
    }
}

// PC 0x004AE500
void CArea::ChangeSoundEnvironment(int nEnvironment)
{
    CSoundEnvironment* pEnvironment = GetSoundEnvironment(nEnvironment);
    if (pEnvironment)
    {
        g_pExoSound->SetEnvironment(pEnvironment->m_nReverb);
        if (!m_bMusicOverride)
        {
            if (m_nMusicOverride != 0xFFFF)
            {
                g_pExoSound->SetNormalMusicState(m_nMusicOverride);
            }
            else
            {
                g_pExoSound->SetNormalMusicState(pEnvironment->m_nMusicState);
            }
        }
        m_bMusicOverride = FALSE;
        m_pAreaAmbients->StartAmbients(nEnvironment);
    }
}

// PC 0x004AE5A0
void CArea::OverrideMainAreaMusic(unsigned short nState)
{
    m_nMusicOverride = nState;
    if (nState != 0xFFFF)
    {
        g_pExoSound->SetNormalMusicState(nState);
    }
}

// PC 0x004B5550
BOOL CArea::SaveVisibilityGraph()
{
    int nRoom;
    if (m_pVisibilityGraph)
    {
        return FALSE;
    }
    CRoom* pRoom = GetRoom(m_nRoom);
    if (pRoom == NULL || pRoom->m_pAuroraRoom == NULL)
    {
        return FALSE;
    }
    m_pVisibilityGraph = new CVisibilityGraph;
    m_pVisibilityGraph->m_nRoom = m_nRoom;
    for (nRoom = 0; nRoom < pRoom->m_pAuroraRoom->m_lstVisibleRooms.m_nCount; nRoom++)
    {
        m_pVisibilityGraph->m_lVisibleRooms.Add(pRoom->m_pAuroraRoom->m_lstVisibleRooms[nRoom]);
    }
    for (nRoom = 0; nRoom < pRoom->m_pAuroraRoom->m_lstWalkableRooms.m_nCount; nRoom++)
    {
        m_pVisibilityGraph->m_lWalkableRooms.Add(pRoom->m_pAuroraRoom->m_lstWalkableRooms[nRoom]);
    }
    return TRUE;
}
// PC 0x004B4C80
BOOL CArea::RestoreVisibilityGraph()
{
    int nRoom;
    if (!m_pVisibilityGraph)
    {
        return FALSE;
    }
    m_nRoom = m_pVisibilityGraph->m_nRoom;
    CRoom* pRoom = GetRoom(m_nRoom);
    if (pRoom == NULL || pRoom->m_pAuroraRoom == NULL)
    {
        delete m_pVisibilityGraph;
        m_pVisibilityGraph = NULL;
        return FALSE;
    }
    pRoom->m_pAuroraRoom->m_lstVisibleRooms.allocate(0);
    for (nRoom = 0; nRoom < m_pVisibilityGraph->m_lVisibleRooms.num; nRoom++)
    {
        pRoom->m_pAuroraRoom->m_lstVisibleRooms.Add(m_pVisibilityGraph->m_lVisibleRooms[nRoom]);
    }
    pRoom->m_pAuroraRoom->m_lstWalkableRooms.allocate(0);
    for (nRoom = 0; nRoom < m_pVisibilityGraph->m_lWalkableRooms.num; nRoom++)
    {
        pRoom->m_pAuroraRoom->m_lstWalkableRooms.Add(m_pVisibilityGraph->m_lWalkableRooms[nRoom]);
    }
    delete m_pVisibilityGraph;
    m_pVisibilityGraph = NULL;
    return TRUE;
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
// PC 0x004B4E90
BOOL CArea::PreloadRoom(CResRef& cRoom)
{
    if (!m_pVisibilityGraph)
    {
        g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "CArea::PreloadRoom(): SaveVisibilityGraph() not yet Called! Danger!");
    }
    CRoom* pCurrentRoom = GetRoom(m_nRoom);
    if (pCurrentRoom && pCurrentRoom->m_pAuroraRoom)
    {
        for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
            if (GetRoom(nRoom) && GetRoom(nRoom)->m_cResRef == cRoom)
            {
                pCurrentRoom->m_pAuroraRoom->m_lstVisibleRooms.AddUnique(GetRoom(nRoom)->GetAuroraRoom());
                return TRUE;
            }
    }
    return FALSE;
}
// PC 0x004B4FA0
BOOL CArea::UnloadRoom(CResRef& cRoom)
{
    if (!m_pVisibilityGraph)
    {
        g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, "CArea::PreloadRoom(): SaveVisibilityGraph() not yet Called! Danger!");
    }
    CRoom* pCurrentRoom = GetRoom(m_nRoom);
    if (pCurrentRoom && pCurrentRoom->m_pAuroraRoom)
    {
        for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
            if (GetRoom(nRoom) && GetRoom(nRoom)->m_cResRef == cRoom)
            {
                pCurrentRoom->m_pAuroraRoom->m_lstVisibleRooms.AddUnique(GetRoom(nRoom)->GetAuroraRoom());
                return TRUE;
            }
    }
    return FALSE;
}

// TODO 0x004AE5D0 CArea::HandleHenchmenRims

// PC 0x004B2C70
CGameObject_AI* CArea::GetCGameObject_AI()
{
    return &m_cAI;
}
