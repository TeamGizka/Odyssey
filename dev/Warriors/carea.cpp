///////////////////////////////////////////////////////////////////////////////
//  carea.cpp
//  An area of the campaign: its rooms, objects, hex grid and fog of war.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "exoresman.h"
#include "carea.h"
#include "croomsurfacemesh.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "crules.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "careamap.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ccreatureappearance.h"
#include "cgroundpile.h"
#include "careaambients.h"
#include "scriptevent.h"
#include "hexgridparser.h"
#include "aimaster.h"
#include "beziertrack.h"
#include "cameraparameters.h"
#include "cengineanimation.h"
#include "../script/script.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/auremitter.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurgrass.h"
#include "../Aurora/cdgeometry.h"
#include "../exobase/xbox_port/iniparser.h"
#include "cpanelcombatstyleselector.h"
#include "cpanelloadingscreen.h"
#include <stdio.h>

const float CArea::EPSILON = 0.004f;
// The area performance settings, a section per area tag
char* szGlobalPerformanceINI = "OVERRIDE4:gg_performance";

// The layout an artist loads in place of the area's own
extern CExoString g_strArtOverrideINI;
BOOL g_bOverrideStartPosition = FALSE;
Vector g_vPlayerStartPosition;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
static void AreaTrace(const char* szAreaName)
{
}

//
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
    m_bArtSettingsLoaded = FALSE;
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
    m_pCurrentRoom = NULL;
    m_pAreaAmbients = NULL;
    m_bOceanOverride = FALSE;
    m_bMusicOverride = FALSE;
    m_nMusicOverride = 0xFFFF;
}

// One step of the loading screen's progress, when it is up
#define LOADING_SCREEN_STEP() \
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN)) \
    { \
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->IncrementStep(); \
        UpdateScreen(FALSE, TRUE); \
    }

// PC 0x004AF570
void CArea::DeactivateArea()
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AREA_MAP);
    g_pAppBase->GetCampaign()->GetPlayerCreature()->Deactivate(FALSE);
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
    g_pAppBase->GetCampaign()->ClearTagLookup();
    CGameObject::Deactivate(FALSE);
    delete m_pRewardsTable;
    m_pRewardsTable = NULL;
    delete m_pTreasureTable;
    m_pTreasureTable = NULL;
}

// PC 0x004B51C0
void CArea::ActivateArea(CAurScene* pScene, const CExoString& sWaypoint)
{
    CMiniGame* pMiniGame = g_pAppBase->GetCampaign()->m_pMiniGame;
    if (pMiniGame == NULL)
    {
        AreaTrace(m_sTag.CStr());
        LOADING_SCREEN_STEP();

        delete m_pVisibilityGraph;
        m_pVisibilityGraph = NULL;

        CGameObject::Activate();
        m_pScene = pScene;
        LOADING_SCREEN_STEP();

        LoadGlobalPerformanceSettings(m_sTag);
        LoadRooms(*GetLayout());
        LoadHexGrid();
        LOADING_SCREEN_STEP();

        g_pAppBase->GetCampaign()->GetPathEngine()->m_pGrid = &m_cGrid;
        LOADING_SCREEN_STEP();

        // The sound sets every area needs at once
        CSoundSet* pSoundSet;
        g_pExoSound->AcquireSoundSet("SS_J0S_DMNTOAD", &pSoundSet);
        g_pExoSound->AcquireSoundSet("SS_J0S_DMNHORSE", &pSoundSet);
        g_pExoSound->AcquireSoundSet("SS_J0S_JADE_GOLUM", &pSoundSet);

        CExoString sTag = m_sTag;
        if (sTag == "j07_outercourt")
        {
            CSoundSet* pAreaSoundSet;
            g_pExoSound->AcquireSoundSet("SS_J0S_JADE_GOLUM", &pAreaSoundSet);
        }
        else if (sTag == "j07_templecourt")
        {
            CSoundSet* pAreaSoundSet;
            g_pExoSound->AcquireSoundSet("SS_J0S_SCHOLARLING", &pAreaSoundSet);
            g_pExoSound->AcquireSoundSet("SS_J0S_WULOTUS", &pAreaSoundSet);
        }

        g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("---Done Activating Area (%s)---\n", m_sTag.CStr());
    }
}

// PC 0x004B2DC0
void CArea::ActivateAreaObjects(CAurScene* pScene, const CExoString& sWaypoint)
{
    if (g_bArtistOverride)
    {
        DeactivateObjects(OBJECT_TYPE_TRIGGER, FALSE);
        DeactivateObjects(OBJECT_TYPE_PROJECTILE, FALSE);
        DeactivateObjects(OBJECT_TYPE_PLACEABLE, FALSE);
        DeactivateObjects(OBJECT_TYPE_WAYPOINT, FALSE);
        DeactivateObjects(OBJECT_TYPE_SOUND, FALSE);
        DeactivateObjects(OBJECT_TYPE_CROWD, FALSE);
        DeactivateObjects(OBJECT_TYPE_STORE, FALSE);
        DeactivateObjects(OBJECT_TYPE_CAMERAWAYPOINT, FALSE);
        DeactivateObjects(OBJECT_TYPE_CREATURE, FALSE);
    }
    else
    {
        ActivateObjects(OBJECT_TYPE_TRIGGER, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_PROJECTILE, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_PLACEABLE, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_WAYPOINT, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_SOUND, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_CROWD, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_STORE, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_CAMERAWAYPOINT, TRUE);
        LOADING_SCREEN_STEP();
        ActivateObjects(OBJECT_TYPE_CREATURE, TRUE);
        LOADING_SCREEN_STEP();
    }

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    pPlayer->Activate(sWaypoint);
    g_pAppBase->GetCampaign()->AddObjectToTagLookup(pPlayer->GetTag(), pPlayer->GetId().GetId(), 1);
    g_pAppBase->GetCampaign()->AddObjectToTagLookup(m_sTag, m_oidSelf.GetId(), 1);
    InitFogOfWar();
    m_pAreaAmbients = new CAreaAmbients(this);
    LOADING_SCREEN_STEP();

    Sleep(0);
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_COMBAT_HEALTH, 0);
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_PLAYER_STATUS, 0);
    g_pAppBase->GetGuiManager()->NewCombatStyleSelector();
    g_pAppBase->GetGuiManager()->NewCurrentSelectedObject();
    g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH)->SetVisible(TRUE);
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CURRENT_SELECTED_HENCHMAN, 0);
    }
    g_pExoSound->SetListenerVolume(0.9f);

    CExoString sPath;
    sPath.Format("HD0:\\Data\\%s\\", m_cResRef.GetResRefStr());
    g_pExoResMan->m_sResourceImagePath = sPath;
    LOADING_SCREEN_STEP();

    g_pExoSound->ActivateWaveBank("FOOTSTEPS", TRUE);
    g_pExoSound->ActivateSoundBank("FOOTSTEPS", TRUE);
    g_pExoSound->ActivateWaveBank("BODYFALLS", TRUE);
    g_pExoSound->ActivateSoundBank("BODYFALLS", TRUE);
    g_pExoSound->ActivateWaveBank("AMBIENTCREATURE", TRUE);
    g_pExoSound->ActivateSoundBank("AMBIENTCREATURE", TRUE);

    // The banks of the areas with their own creatures
    CExoString sTag = m_sTag;
    if (sTag == "j04_scholar" || sTag == "j05_throne")
    {
        g_pExoSound->ActivateWaveBank("J05PLCE", TRUE);
        g_pExoSound->ActivateSoundBank("J05PLCE", TRUE);
    }
    else if (sTag == "j04_arena_silv")
    {
        g_pExoSound->ActivateWaveBank("J04ARENABRNZ", TRUE);
        g_pExoSound->ActivateSoundBank("J04ARENABRNZ", TRUE);
    }
    else if (sTag == "j04_lotus" || sTag == "j06_outercourt")
    {
        g_pExoSound->ActivateWaveBank("J04NECRP", TRUE);
        g_pExoSound->ActivateSoundBank("J04NECRP", TRUE);
    }
    else if (sTag == "j04_necropolis")
    {
        g_pExoSound->ActivateWaveBank("J04LOTUS", TRUE);
        g_pExoSound->ActivateSoundBank("J04LOTUS", TRUE);
    }
    LOADING_SCREEN_STEP();
}

// PC 0x004ACF30
void CArea::LoadGlobalPerformanceSettings(const CExoString& sAreaTag)
{
    char* szSection = sAreaTag.CStr();
    CIniParser cParser;
    cParser.LoadFile(szGlobalPerformanceINI);

    char szValue[512];
    float fValue;
    int nValue;

    float fGrassBinSize = CAurRenderOptions::GetGrassBinSizeDefault();
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "grassbinsize", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fGrassBinSize = fValue;
    }
    CAurRenderOptions::SetGrassBinSize(fGrassBinSize);

    BOOL b2PassOcean = CAurRenderOptions::Get2PassOceanDefault();
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "use2passocean", FALSE, FALSE) == 1 && sscanf(szValue, "%d", &nValue) == 1)
    {
        b2PassOcean = nValue;
    }
    CAurRenderOptions::Set2PassOcean(b2PassOcean);

    float fShadowLODFar = CAurRenderOptions::GetShadowLODFarDefault();
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "shadowlodfar", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fShadowLODFar = fValue;
    }
    CAurRenderOptions::SetShadowLODFar(fShadowLODFar);

    float fAnimateHierarchyLODFar = CAurRenderOptions::GetAnimateHierarchyLODFarDefault();
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "animatehierarchylodfar", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fAnimateHierarchyLODFar = fValue;
    }
    CAurRenderOptions::SetAnimateHierarchyLODFar(fAnimateHierarchyLODFar);

    float fClothLODFar = CAurRenderOptions::GetClothLODFarDefault();
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "clothlodfar", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fClothLODFar = fValue;
    }
    CAurRenderOptions::SetClothLODFar(fClothLODFar);

    float fWindUpdateLODFar = CAurRenderOptions::GetWindUpdateLODFarDefault();
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "windupdatelodfar", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fWindUpdateLODFar = fValue;
    }
    CAurRenderOptions::SetWindUpdateLODFar(fWindUpdateLODFar);

    float fDanglyBoneLODFar = CAurRenderOptions::GetDanglyBoneLODFarDefault();
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "danglybonelodfar", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fDanglyBoneLODFar = fValue;
    }
    CAurRenderOptions::SetDanglyBoneLODFar(fDanglyBoneLODFar);

    float fFadeNear;
    float fFadeFar;
    CAurRenderOptions::GetCharacterFadeDistanceDefault(&fFadeNear, &fFadeFar);
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "characterfadefar", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fFadeFar = fValue;
    }
    if (cParser.ReadIniEntry(szValue, NULL, szSection, "characterfadenear", FALSE, FALSE) == 1 && sscanf(szValue, "%f", &fValue) == 1)
    {
        fFadeNear = fValue;
    }
    CAurRenderOptions::SetCharacterFadeDistance(fFadeNear, fFadeFar);
}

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

// PC 0x004AF6A0
void CArea::ActivateObjects(unsigned long nObjectType, BOOL bSleep)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = m_oidSelf.GetArea();
    unsigned long nObject;
    unsigned long nObjects = pCampaign->GetListSize(nArea, nObjectType, TRUE);
    for (nObject = 0; nObject < nObjects; nObject++)
    {
        CGameObject* pObject = pCampaign->GetGameObject(nArea, nObjectType, nObject, TRUE);
        if (pObject->GetId().GetDeleted())
        {
            continue;
        }
        g_pAppBase->GetCampaign()->AddObjectToTagLookup(pObject->GetTag(), pObject->GetId().GetId(), nObjects - nObject);
        if (pObject->AsCCreature())
        {
            if (!pObject->AsCCreature()->GetSoundSet().IsEmpty())
            {
                pObject->GetCGameObject_SoundSource()->SetSoundSet(pObject->AsCCreature()->GetSoundSet());
            }
            else
            {
                CExoString sSoundSet;
                g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(pObject->AsCCreature()->GetAppearanceType(), "DefaultSoundSet", &sSoundSet);
                pObject->AsCCreature()->SoundSource_SetSoundSet(sSoundSet);
            }
        }
        if (pObject->IsUpdateable())
        {
            pObject->Activate();
            if (bSleep)
            {
                Sleep(10);
            }
        }
    }
    nObjects = pCampaign->GetListSize(nArea, nObjectType, FALSE);
    for (nObject = 0; nObject < nObjects; nObject++)
    {
        CGameObject* pObject = pCampaign->GetGameObject(nArea, nObjectType, nObject, FALSE);
        if (pObject->GetId().GetDeleted())
        {
            continue;
        }
        g_pAppBase->GetCampaign()->AddObjectToTagLookup(pObject->GetTag(), pObject->GetId().GetId(), nObjects - nObject);
        if (pObject->IsUpdateable())
        {
            pObject->Activate();
            if (bSleep)
            {
                Sleep(10);
            }
        }
    }
}

// PC 0x004AD3A0
void CArea::DeactivateObjects(unsigned long nObjectType, BOOL bKeepActive)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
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

// Dead code: not in the PC executable
void CArea::ActivateAllGroundPiles(BOOL bActivate)
{
    int nGroundPiles = m_lGroundPiles.num;
    for (int nGroundPile = 0; nGroundPile < nGroundPiles; nGroundPile++)
    {
        if (bActivate)
        {
            m_lGroundPiles[nGroundPile]->Activate();
        }
        else
        {
            m_lGroundPiles[nGroundPile]->Deactivate();
        }
    }
}

// PC 0x004AF980
void CArea::ShowAllGroundPiles(BOOL bShow)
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
            pScene->UnloadRoom(m_pRooms[nRoom].GetAuroraRoom());
        }
    }
}

// PC 0x004B3610
void CArea::LoadRooms(const CResRef& cLayout)
{
    int nRoomCount;
    CLYT* pLayout = new CLYT();
    CExoString sLayout;
    CExoString sValue;
    CExoString sSection;
    CExoString sEntry;
    if (g_bArtistOverride == TRUE)
    {
        sSection = "autoload";
        sEntry = "StartPosition";
        if (CExoIni::ReadIniEntry(sValue, g_strArtOverrideINI.CStr(), sSection, sEntry, FALSE) == TRUE)
        {
            g_bOverrideStartPosition = TRUE;
            float fX;
            float fY;
            float fZ;
            if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
            {
                g_vPlayerStartPosition = Vector(fX, fY, fZ);
            }
        }
        g_cOverrideLayout.CopyToString(sLayout);
    }
    else
    {
        cLayout.CopyToString(sLayout);
    }
    pLayout->LoadLayout(sLayout);

    CIniParser cParser;
    if (cParser.LoadResource(sLayout.CStr(), RESTYPE_ART) == NULL)
    {
        m_bArtSettingsLoaded = FALSE;
    }
    else
    {
        m_bArtSettingsLoaded = TRUE;
    }
    if (m_bArtSettingsLoaded)
    {
        DotArtLoadScene(cParser);
    }

    nRoomCount = pLayout->GetRoomCount();
    m_pRooms = new CRoom[nRoomCount];
    m_nRooms = nRoomCount;

    int nRoom;
    CExoString sPath("HD0:\\Data\\");
    CExoString sRoomFile;
    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        m_pRooms[nRoom].SetResRef(pLayout->GetRoomName(nRoom));
        m_pRooms[nRoom].SetPosition(pLayout->GetRoomPosition(nRoom));
        EXOASSERT(m_pRooms[nRoom].LoadWalkMesh() == 1);
        m_pRooms[nRoom].TransformToWorld();
        m_pRooms[nRoom].SpawnRoom(pLayout->GetRoomName(nRoom), pLayout->GetRoomPosition(nRoom), m_pScene);
        if (m_bArtSettingsLoaded)
        {
            DotArtLoadRoom(cParser, m_pRooms[nRoom]);
        }
        sRoomFile = sPath + m_pRooms[nRoom].m_cResRef.GetResRefStr();
        if (sRoomFile.Right(1) != "_")
        {
            sRoomFile = sRoomFile + "-a";
        }
    }

    // A room whose name ends in '_' holds the walk mesh of the rooms named
    // like it
    CExoString sRoomName;
    CExoString sOtherName;
    int nOther;
    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        m_pRooms[nRoom].m_cResRef.CopyToString(sRoomName);
        if (sRoomName.Right(1) == "_")
        {
            m_pRooms[nRoom].SetWalkMeshRoom(m_pRooms[nRoom].GetAuroraRoom());
        }
        else
        {
            for (nOther = 0; nOther < nRoomCount; nOther++)
            {
                m_pRooms[nOther].m_cResRef.CopyToString(sOtherName);
                if (sOtherName.Right(1) != "_")
                {
                    continue;
                }
                if (sOtherName.Find(sRoomName) >= 0)
                {
                    m_pRooms[nRoom].SetWalkMeshRoom(m_pRooms[nOther].GetAuroraRoom());
                    break;
                }
            }
        }
    }

    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        for (nOther = 0; nOther < nRoomCount; nOther++)
        {
            m_pRooms[nOther].m_cResRef.CopyToString(sOtherName);
            if (sOtherName.Right(1) == "_")
            {
                ((Scene*)m_pScene)->LoadRoom(m_pRooms[nOther].GetAuroraRoom());
                m_pRooms[nRoom].GetAuroraRoom()->m_lstVisibleRooms.AddUnique(m_pRooms[nOther].GetAuroraRoom());
                m_pRooms[nOther].GetAuroraRoom()->m_bAlwaysLoaded = TRUE;
            }
        }
        m_pRooms[nRoom].m_cResRef.CopyToString(sRoomName);
        m_pRooms[nRoom].GetWalkMesh()->SetTriangleCount(m_pRooms[nRoom].GetWalkMesh()->GetNumTriangles());
        m_pRooms[nRoom].GetWalkMesh()->CreateNewMaterialIDs();
    }

    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        m_pRooms[nRoom].CalculateBoundingData();
    }

    pLayout->UnloadLayout();
    delete pLayout;
}

// PC 0x004AD500
BOOL CArea::ClearLineOfSight(const Vector& vStart, const Vector& vEnd, Vector* pvHit)
{
    Vector vHit;
    float fNearest = 10000000.0f;
    BOOL bClear = TRUE;
    if (pvHit != NULL)
    {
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
    }
    return bClear;
}

// Dead code: not in the PC executable
int CArea::GetSurfaceMaterial(Vector& vPosition)
{
    CRoom* pRoom = GetRoom(vPosition, NULL, NULL);
    if (pRoom)
    {
        return pRoom->GetWalkMesh()->GetSurfaceMaterial(vPosition);
    }
    return 0;
}

// Dead code: not in the PC executable
BOOL CArea::PositionWalkable(Vector& vPosition)
{
    CRoom* pRoom = GetRoom(vPosition, NULL, NULL);
    if (pRoom)
    {
        return (pRoom->GetWalkMesh()->GetSurfaceMaterial(vPosition) & pRoom->GetWalkMesh()->GetWalkableMaterialMask()) != 0;
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CArea::PositionDrivable(Vector& vPosition)
{
    CRoom* pRoom = GetRoom(vPosition, NULL, NULL);
    if (pRoom)
    {
        return (pRoom->GetWalkMesh()->GetSurfaceMaterial(vPosition) & pRoom->GetWalkMesh()->GetDrivableMaterialMask()) != 0;
    }
    return FALSE;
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004B3F20
BOOL CArea::Load(CResGFF* pRes, CResStruct* pStruct, const CExoString& sAreaTag)
{
    g_pExoSound->SetListenerVolume(0.0f);
    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }

    AreaTrace(sAreaTag.CStr());
    m_sTag = sAreaTag;
    if (!LoadObjectList(pRes, pStruct, "CrowdList", OBJECT_TYPE_CROWD))
    {
        EXOASSERTMSG(FALSE, "Failed to load crowd object list.");
    }
    if (!LoadObjectList(pRes, pStruct, "CreatureList", OBJECT_TYPE_CREATURE))
    {
        EXOASSERTMSG(FALSE, "Failed to load creature object list.");
    }
    if (!LoadObjectList(pRes, pStruct, "TriggerList", OBJECT_TYPE_TRIGGER))
    {
        EXOASSERTMSG(FALSE, "Failed to load trigger object list.");
    }
    if (!LoadObjectList(pRes, pStruct, "PlaceableList", OBJECT_TYPE_PLACEABLE))
    {
        EXOASSERTMSG(FALSE, "Failed to load placeable object list.");
    }
    if (!LoadObjectList(pRes, pStruct, "WaypointList", OBJECT_TYPE_WAYPOINT))
    {
        EXOASSERTMSG(FALSE, "Failed to load waypoint object list.");
    }
    if (!LoadObjectList(pRes, pStruct, "SoundList", OBJECT_TYPE_SOUND))
    {
        EXOASSERTMSG(FALSE, "Failed to load sound object list.");
    }
    if (!LoadObjectList(pRes, pStruct, "ProjectileList", OBJECT_TYPE_PROJECTILE))
    {
        EXOASSERTMSG(FALSE, "Failed to load projectile object list.");
    }
    //
    //
    //
    //
    //
    if (!LoadObjectList(pRes, pStruct, "StoreList", OBJECT_TYPE_STORE))
    {
        EXOASSERTMSG(FALSE, "Failed to load store object list.");
    }
    LoadObjectList(pRes, pStruct, "CameraList", OBJECT_TYPE_CAMERAWAYPOINT);

    BOOL bSuccess;
    m_lsName = pRes->ReadFieldCExoLocString(pStruct, "AreaName", bSuccess, CExoLocString());
    m_bOceanOverride = pRes->ReadFieldINT(pStruct, "OceanOverride", bSuccess, 0);

    Scene* pScene = (Scene*)m_pScene;
    if (pScene == NULL)
    {
        pScene = (Scene*)g_pScene;
    }
    if (pScene != NULL && m_bOceanOverride)
    {
        Vector vOceanMinimum(0.0f, 0.0f, 0.0f);
        Vector vOceanMaximum(0.0f, 0.0f, 0.0f);
        pScene->SetOceanPlaneHeight(pRes->ReadFieldFLOAT(pStruct, "OceanHeight", bSuccess, 0.0f));
        pScene->SetOceanFresnel(pRes->ReadFieldFLOAT(pStruct, "OceanFresnel", bSuccess, 0.0f));
        pScene->m_bOceanEnabled = pRes->ReadFieldINT(pStruct, "OceanEnabled", bSuccess, 0) != 0;
        float afWave[4];
        afWave[0] = pRes->ReadFieldFLOAT(pStruct, "OceanUVDirX", bSuccess, 0.0f);
        afWave[1] = pRes->ReadFieldFLOAT(pStruct, "OceanUVDirY", bSuccess, 0.0f);
        pScene->SetOceanUVDir(afWave[0], afWave[1]);
        vOceanMinimum = pRes->ReadFieldVector(pStruct, "OceanMin", bSuccess, Vector());
        vOceanMaximum = pRes->ReadFieldVector(pStruct, "OceanMax", bSuccess, Vector());
        pScene->SetOceanBounds(vOceanMinimum, vOceanMaximum);
        afWave[0] = pRes->ReadFieldFLOAT(pStruct, "OceanClipMin", bSuccess, 0.0f);
        afWave[1] = pRes->ReadFieldFLOAT(pStruct, "OceanClipMax", bSuccess, 0.0f);
        pScene->GetOceanClip(afWave[0], afWave[0]);
        pScene->SetOceanTiling(pRes->ReadFieldFLOAT(pStruct, "OceanTiling", bSuccess, 0.0f));
        pScene->m_fOceanUVSpeed = pRes->ReadFieldFLOAT(pStruct, "OceanUVSpeed", bSuccess, 0.0f);
        pRes->ReadFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveX", bSuccess, NULL);
        pScene->SetOceanWaveDirX(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->ReadFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveY", bSuccess, NULL);
        pScene->SetOceanWaveDirY(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->ReadFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveFreq", bSuccess, NULL);
        pScene->SetOceanWaveFreqs(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->ReadFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveHeight", bSuccess, NULL);
        pScene->SetOceanWaveHeights(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->ReadFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveOffset", bSuccess, NULL);
        pScene->SetOceanWaveOffsets(afWave[0], afWave[1], afWave[2], afWave[3]);
    }

    LoadFogOfWar(pStruct, pRes);
    bSuccess = g_pAppBase->GetAIMaster()->LoadEventQueue(pRes, pStruct);
    unsigned short nMusic = pRes->ReadFieldWORD(pStruct, "CurrentMusic", bSuccess, 0);
    if (bSuccess)
    {
        m_bMusicOverride = TRUE;
        g_pExoSound->SetNormalMusicState(nMusic);
    }
    m_nMusicOverride = pRes->ReadFieldWORD(pStruct, "OverrideMusic", bSuccess, 0xFFFF);
    PreLoadVOBanks();
    g_pExoSound->LoadCutsceneLipList(m_sTag);
    AreaTrace(sAreaTag.CStr());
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

// PC 0x004B45D0
BOOL CArea::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (!CGameObject::Save(pRes, pStruct))
    {
        return FALSE;
    }

    if (!SaveObjectList(pRes, pStruct, "CrowdList", OBJECT_TYPE_CROWD))
    {
        EXOASSERTMSG(FALSE, "Failed to save crowd object list.");
    }
    if (!SaveObjectList(pRes, pStruct, "CreatureList", OBJECT_TYPE_CREATURE))
    {
        EXOASSERTMSG(FALSE, "Failed to save creature object list.");
    }
    if (!SaveObjectList(pRes, pStruct, "TriggerList", OBJECT_TYPE_TRIGGER))
    {
        EXOASSERTMSG(FALSE, "Failed to save trigger object list.");
    }
    if (!SaveObjectList(pRes, pStruct, "PlaceableList", OBJECT_TYPE_PLACEABLE))
    {
        EXOASSERTMSG(FALSE, "Failed to save placeable object list.");
    }
    if (!SaveObjectList(pRes, pStruct, "WaypointList", OBJECT_TYPE_WAYPOINT))
    {
        EXOASSERTMSG(FALSE, "Failed to save waypoint object list.");
    }
    if (!SaveObjectList(pRes, pStruct, "SoundList", OBJECT_TYPE_SOUND))
    {
        EXOASSERTMSG(FALSE, "Failed to save sound object list.");
    }
    if (!SaveObjectList(pRes, pStruct, "ProjectileList", OBJECT_TYPE_PROJECTILE))
    {
        EXOASSERTMSG(FALSE, "Failed to save projectile object list.");
    }
    //
    //
    //
    //
    //
    if (!SaveObjectList(pRes, pStruct, "StoreList", OBJECT_TYPE_STORE))
    {
        EXOASSERTMSG(FALSE, "Failed to save store object list.");
    }
    if (!SaveObjectList(pRes, pStruct, "CameraList", OBJECT_TYPE_CAMERAWAYPOINT))
    {
        EXOASSERTMSG(FALSE, "Failed to save camera waypoint object list.");
    }

    if (m_bOceanOverride)
    {
        pRes->WriteFieldINT(pStruct, m_bOceanOverride, "OceanOverride");
    }
    Scene* pScene = (Scene*)m_pScene;
    if (pScene != NULL)
    {
        float fHeight = pScene->GetOceanPlaneHeight();
        if (fHeight != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fHeight, "OceanHeight");
        }
        float fFresnel = pScene->GetOceanFresnel();
        if (fFresnel != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fFresnel, "OceanFresnel");
        }
        BOOL bOceanEnabled = pScene->m_bOceanEnabled;
        if (bOceanEnabled)
        {
            pRes->WriteFieldINT(pStruct, bOceanEnabled, "OceanEnabled");
        }
        float fX = pScene->m_fOceanUVDirX;
        float fY = pScene->m_fOceanUVDirY;
        if (fX != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fX, "OceanUVDirX");
        }
        if (fY != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fY, "OceanUVDirY");
        }
        Vector vOceanMinimum;
        Vector vOceanMaximum;
        pScene->GetOceanBounds(&vOceanMinimum, &vOceanMaximum);
        if (!equal(vOceanMinimum, Vector(0.0f, 0.0f, 0.0f)))
        {
            pRes->WriteFieldVector(pStruct, vOceanMinimum, "OceanMin");
        }
        if (!equal(vOceanMaximum, Vector(0.0f, 0.0f, 0.0f)))
        {
            pRes->WriteFieldVector(pStruct, vOceanMaximum, "OceanMax");
        }
        pScene->GetOceanClip(fX, fY);
        if (fX != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fX, "OceanClipMin");
        }
        if (fY != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fY, "OceanClipMax");
        }
        float fTiling = pScene->GetOceanTiling();
        if (fTiling != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fTiling, "OceanTiling");
        }
        float fUVSpeed = pScene->m_fOceanUVSpeed;
        if (fUVSpeed != 0.0f)
        {
            pRes->WriteFieldFLOAT(pStruct, fUVSpeed, "OceanUVSpeed");
        }
        float afWave[4];
        pScene->GetOceanWaveDirX(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->WriteFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveX");
        pScene->GetOceanWaveDirY(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->WriteFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveY");
        pScene->GetOceanWaveFreqs(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->WriteFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveFreq");
        pScene->GetOceanWaveHeights(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->WriteFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveHeight");
        pScene->GetOceanWaveOffsets(afWave[0], afWave[1], afWave[2], afWave[3]);
        pRes->WriteFieldVOID(pStruct, afWave, sizeof(afWave), "OceanWaveOffset");
    }

    if (m_ppFogOfWar)
    {
        SaveFogOfWar(pStruct, pRes);
    }
    g_pAppBase->GetAIMaster()->SaveEventQueue(pRes, pStruct);
    pRes->WriteFieldWORD(pStruct, g_pExoSound->m_nNormalMusicState, "CurrentMusic");
    pRes->WriteFieldWORD(pStruct, m_nMusicOverride, "OverrideMusic");
    return TRUE;
}

// PC 0x004AFA20
BOOL CArea::LoadObjectList(CResGFF* pRes, CResStruct* pStruct, char* szList, unsigned long nObjectType)
{
    CResList cStaticList;
    CResList cDynamicList;
    CResStruct cListStruct;
    if (!pRes->GetStructFromStruct(&cListStruct, pStruct, szList))
    {
        return FALSE;
    }
    if (!pRes->GetList(&cStaticList, &cListStruct, "StaticList"))
    {
        return FALSE;
    }
    if (!pRes->GetList(&cDynamicList, &cListStruct, "DynamicList"))
    {
        return FALSE;
    }

    unsigned long nStatic = pRes->GetListCount(&cStaticList);
    unsigned long nDynamic = pRes->GetListCount(&cDynamicList);
    g_pAppBase->GetCampaign()->InitStorageList(m_oidSelf.GetArea(), nObjectType, nStatic, nDynamic);

    CResStruct cElement;
    unsigned long nObject;
    for (nObject = 0; nObject < nStatic; nObject++)
    {
        if (!pRes->GetListElement(&cElement, &cStaticList, nObject))
        {
            return FALSE;
        }
        CObjectId oidObject;
        int nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(m_sTag);
        oidObject.Set(nArea, nObjectType, nObject, FALSE, TRUE, 1);
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
        pObject->SetId(oidObject);
        if (!pObject->Load(pRes, &cElement))
        {
            return FALSE;
        }
    }
    if (nDynamic > g_pAppBase->GetCampaign()->GetListSize(m_oidSelf.GetIndex(), nObjectType, FALSE))
    {
        nDynamic = g_pAppBase->GetCampaign()->GetListSize(m_oidSelf.GetIndex(), nObjectType, FALSE);
    }
    for (nObject = 0; nObject < nDynamic; nObject++)
    {
        if (!pRes->GetListElement(&cElement, &cDynamicList, nObject))
        {
            return FALSE;
        }
        CObjectId oidObject;
        oidObject.SetArea(g_pAppBase->GetCampaign()->GetAreaNumberByTag(m_sTag));
        oidObject.SetObjectType(nObjectType);
        oidObject.SetIndex(nObject);
        oidObject.SetDeleted(FALSE);
        oidObject.SetPersistant(FALSE);
        oidObject.SetWrap(1);
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
        if (pObject == NULL)
        {
            return FALSE;
        }
        oidObject.SetDeleted(TRUE);
        pObject->SetId(oidObject);
        if (!pObject->Load(pRes, &cElement))
        {
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x004AFD90
BOOL CArea::SaveObjectList(CResGFF* pRes, CResStruct* pStruct, char* szList, unsigned long nObjectType)
{
    CResList cStaticList;
    CResList cDynamicList;
    CResStruct cListStruct;
    if (!pRes->AddStructToStruct(&cListStruct, pStruct, szList, 0))
    {
        return FALSE;
    }
    if (!pRes->AddList(&cStaticList, &cListStruct, "StaticList"))
    {
        return FALSE;
    }
    if (!pRes->AddList(&cDynamicList, &cListStruct, "DynamicList"))
    {
        return FALSE;
    }

    CResStruct cElement;
    unsigned long nObject;
    for (nObject = 0; nObject < g_pAppBase->GetCampaign()->GetListSize(m_oidSelf.GetArea(), nObjectType, TRUE); nObject++)
    {
        if (!pRes->AddListElement(&cElement, &cStaticList, 0))
        {
            return FALSE;
        }
        CObjectId oidObject;
        oidObject.Set(m_oidSelf.GetIndex(), nObjectType, nObject, FALSE, TRUE, 1);
        if (g_pAppBase->GetCampaign()->GetGameObject(oidObject) == NULL)
        {
            oidObject.SetDeleted(TRUE);
        }
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
        if (pObject == NULL)
        {
            return FALSE;
        }
        if (!pObject->Save(pRes, &cElement))
        {
            return FALSE;
        }
    }

    for (nObject = 0; nObject < g_pAppBase->GetCampaign()->GetListSize(m_oidSelf.GetArea(), nObjectType, FALSE); nObject++)
    {
        if (!pRes->AddListElement(&cElement, &cDynamicList, 0))
        {
            return FALSE;
        }
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidSelf.GetIndex(), nObjectType, nObject, FALSE);
        if (pObject == NULL)
        {
            return FALSE;
        }
        if (!pObject->Save(pRes, &cElement))
        {
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x004B0030
void CArea::Update()
{
    g_pAppBase->m_cInterpManager.Update(g_pAppBase->GetFrameTime());
    if (GetCGameObject_VisualEffects())
    {
        GetCGameObject_VisualEffects()->UpdateVisualEffectsList();
    }

    int nIndex;
    for (nIndex = 0; nIndex < m_lGroundPiles.num; nIndex++)
    {
        m_lGroundPiles[nIndex]->Update();
    }
    for (nIndex = 0; nIndex < m_lEngineAnimations.num; nIndex++)
    {
        m_lEngineAnimations[nIndex]->Update();
        if (m_lEngineAnimations[nIndex]->m_bFinished)
        {
            CEngineAnimation* pAnimation = m_lEngineAnimations[nIndex];
            m_lEngineAnimations.DelIndex(nIndex);
            delete pAnimation;
        }
    }

    g_pAppBase->GetCampaign()->CObjectStorage::Update(m_oidSelf.GetArea());

    // The rooms follow the listener: the camera or the player
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    Vector vPosition;
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        vPosition = g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
    }
    else
    {
        vPosition = pPlayer->m_cPositional.GetPosition();
    }
    Vector vMoved;
    vMoved = m_vLastPosition - vPosition;
    if ((m_pCurrentRoom == NULL || vMoved * vMoved >= 0.05f * 0.05f) && ShouldCutsceneUpdateRooms() && pPlayer->GetCombatState() == FALSE)
    {
        int nRoom = GetRoomIndex(vPosition);
        CRoom* pRoom = GetRoom(nRoom);
        m_nRoom = nRoom;
        if (pRoom)
        {
            if (pRoom != m_pCurrentRoom)
            {
                OnEnterNewRoom(m_pCurrentRoom, pRoom, FALSE);
                m_pCurrentRoom = pRoom;
            }
            if (m_pCurrentRoom->GetEnvironmentModel())
            {
                Vector vCamera = g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
                m_pCurrentRoom->GetEnvironmentModel()->SetPosition(vCamera);
            }
        }
    }
    m_vLastPosition = vPosition;
}

static float Clamp(float fValue, float fMin, float fMax) { return fValue > fMax ? fMax : (fValue < fMin ? fMin : fValue); }

// PC 0x004AD6F0
void CArea::CalculateRoom()
{
    g_pAppBase->GetCampaign()->CObjectStorage::CalculateRoom(m_oidSelf.GetArea());
}

// PC 0x004AD720
CObjectId CArea::GetNearest(const Vector& vPosition, unsigned long nObjectType, float fRange, unsigned char nNth)
{
    return g_pAppBase->GetCampaign()->GetNearest(m_oidSelf.GetArea(), vPosition, nObjectType, fRange, nNth);
}

// PC 0x004AD770
int CArea::GetAllInRange(const Vector& vPosition, unsigned long nObjectType, float fRange, CObjectId** ppList, BOOL bSelectable)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    return pCampaign->GetAllInRange(m_oidSelf.GetArea(), vPosition, nObjectType, fRange, ppList, TRUE, FALSE);
}

// Dead code: not in the PC executable
int CArea::GetAllInArc(const Vector& vPosition, const Vector& vOrientation, unsigned long nObjectType, float fRange, float fAngle, BOOL bSelectable, CObjectId** ppList)
{
    return g_pAppBase->GetCampaign()->GetAllInArc(m_oidSelf.GetArea(), vPosition, vOrientation, nObjectType, fRange, fAngle, bSelectable, ppList);
}

// PC 0x004AD7B0
CObjectId CArea::GetNearestSelectable(const Vector& vPosition, float fRange, int& nCount, float fAngle, CObjectId oidExclude, BOOL bHostile)
{
    return g_pAppBase->GetCampaign()->GetNearestSelectable(m_oidSelf.GetArea(), vPosition, fRange, nCount, fAngle, oidExclude, bHostile);
}

// PC 0x004AD810
CGameObject* CArea::GetFirstObject(unsigned long nObjectFilter, unsigned long& nIterator)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    return pCampaign->GetFirst(m_oidSelf.GetArea(), nObjectFilter, nIterator);
}

// PC 0x004AD850
CGameObject* CArea::GetNextObject(unsigned long nObjectFilter, unsigned long& nIterator)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    return pCampaign->GetNext(m_oidSelf.GetArea(), nObjectFilter, nIterator);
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
        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
    }
}

// The surface materials whose footsteps a room can replace
#define SURFACE_MATERIAL_DIRT       1
#define SURFACE_MATERIAL_WATER      11

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004B03E0
void CArea::DotArtLoadRoom(CIniParser& cParser, CRoom& cRoom)
{
    CExoString sValue;
    CExoString sSection;
    CExoString sEntry;
    sValue = "                                                          ";
    cRoom.m_cResRef.CopyToString(sSection);
    char* szSection = cParser.FindSection(sSection.CStr(), TRUE);
    if (szSection == NULL)
        return;
    float fX;
    float fY;
    float fZ;
    float fW;
    sEntry = "windvariation";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f", &fX, &fY) == 2)
        {
            cRoom.m_fWindVariation = fY;
            cRoom.m_fWindMaximumDeviation = fX;
        }
    }
    sEntry = "winddirection";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
        {
            cRoom.m_vWindDirection.m_fX = fX;
            cRoom.m_vWindDirection.m_fY = fY;
            cRoom.m_vWindDirection.m_fZ = fZ;
        }
    }
    sEntry = "windgustmultiplier";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fWindGustMax = sValue.AsFLOAT();
    }
    sEntry = "FogNear";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fFogNear = sValue.AsFLOAT();
    }
    sEntry = "fogfar";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fFogFar = sValue.AsFLOAT();
    }
    sEntry = "fogcolor";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
        {
            cRoom.m_vFogColour.m_fX = fX;
            cRoom.m_vFogColour.m_fY = fY;
            cRoom.m_vFogColour.m_fZ = fZ;
        }
    }
    sEntry = "fogenabled";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.SetFog(sValue.AsINT());
    }
    sEntry = "WindUpdate";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fWindUpdate = sValue.AsFLOAT();
    }
    sEntry = "pixelflarethreshold";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f %f", &fX, &fY, &fZ, &fW) == 4)
        {
            cRoom.m_vPixelFlareThreshold = Vector(fX, fY, fZ);
            cRoom.m_fPixelFlareThresholdAlpha = fW;
        }
    }
    sEntry = "AmpFile";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        CResRef cAmpFile(sValue);
        cRoom.SetAmpFile(cAmpFile);
    }
    sEntry = "FadeTime";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fFadeTime = sValue.AsFLOAT();
    }
    else
    {
        cRoom.m_fFadeTime = 1.0f;
    }
    sEntry = "oceanEnabled";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.SetOcean(sValue.AsINT());
    }
    sEntry = "OceanTiling";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fOceanTiling = sValue.AsFLOAT();
    }
    sEntry = "oceanHeight";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fOceanHeight = sValue.AsFLOAT();
    }
    sEntry = "oceanCubemap";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_cOceanCubeMap = sValue;
    }
    sEntry = "oceanBumpMap";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_cOceanBumpMap = sValue;
    }
    sEntry = "oceanAmbient";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
        {
            cRoom.m_vOceanAmbient.m_fX = fX;
            cRoom.m_vOceanAmbient.m_fY = fY;
            cRoom.m_vOceanAmbient.m_fZ = fZ;
        }
    }
    sEntry = "oceanDiffuse";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
        {
            cRoom.m_vOceanDiffuse.m_fX = fX;
            cRoom.m_vOceanDiffuse.m_fY = fY;
            cRoom.m_vOceanDiffuse.m_fZ = fZ;
        }
    }
    sEntry = "oceanFresnel";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        cRoom.m_fOceanFresnel = sValue.AsFLOAT();
    }
    sEntry = "oceanFalloff";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f", &fX, &fY) == 2)
        {
            cRoom.m_fOceanClipNear = fX;
            cRoom.m_fOceanClipFar = fY;
        }
    }
    sEntry = "oceanwavedirx";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f %f", &fX, &fY, &fZ, &fW) == 4)
        {
            cRoom.m_afOceanWaveDirX[0] = fX;
            cRoom.m_afOceanWaveDirX[1] = fY;
            cRoom.m_afOceanWaveDirX[2] = fZ;
            cRoom.m_afOceanWaveDirX[3] = fW;
        }
    }
    sEntry = "oceanwavediry";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f %f", &fX, &fY, &fZ, &fW) == 4)
        {
            cRoom.m_afOceanWaveDirY[0] = fX;
            cRoom.m_afOceanWaveDirY[1] = fY;
            cRoom.m_afOceanWaveDirY[2] = fZ;
            cRoom.m_afOceanWaveDirY[3] = fW;
        }
    }
    sEntry = "oceanwavefreqs";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f %f", &fX, &fY, &fZ, &fW) == 4)
        {
            cRoom.m_afOceanWaveFreq[0] = fX;
            cRoom.m_afOceanWaveFreq[1] = fY;
            cRoom.m_afOceanWaveFreq[2] = fZ;
            cRoom.m_afOceanWaveFreq[3] = fW;
        }
    }
    sEntry = "oceanwaveheights";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f %f", &fX, &fY, &fZ, &fW) == 4)
        {
            cRoom.m_afOceanWaveHeight[0] = fX;
            cRoom.m_afOceanWaveHeight[1] = fY;
            cRoom.m_afOceanWaveHeight[2] = fZ;
            cRoom.m_afOceanWaveHeight[3] = fW;
        }
    }
    sEntry = "oceanwaveoffsets";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f %f", &fX, &fY, &fZ, &fW) == 4)
        {
            cRoom.m_afOceanWaveOffset[0] = fX;
            cRoom.m_afOceanWaveOffset[1] = fY;
            cRoom.m_afOceanWaveOffset[2] = fZ;
            cRoom.m_afOceanWaveOffset[3] = fW;
        }
    }
    sEntry = "oceanuvdir";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f", &fX, &fY) == 2)
        {
            cRoom.m_fOceanUVDirY = fX;
            cRoom.m_fOceanUVDirX = fY;
        }
    }
    sEntry = "oceanuvspeed";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f", &fX) == 1)
        {
            cRoom.m_fOceanUVSpeed = fX;
        }
    }
    sEntry = "oceanminimum";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
        {
            cRoom.m_vOceanMinimum = Vector(fX, fY, fZ);
        }
    }
    sEntry = "oceanmaximum";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
        {
            cRoom.m_vOceanMaximum = Vector(fX, fY, fZ);
        }
    }
    CCameraParameters* pCameraParameters = new CCameraParameters;
    CBezierTrack* pBezierTrack = NULL;
    sEntry = "CamPointCount";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        CBezierTrack* pTrack = new CBezierTrack;
        pBezierTrack = pTrack;
        int nCount = sValue.AsINT();
        Vector vPoint, vStartControl, vEndControl, vIn, vOut, vLastPoint;
        for (int i = 0; i < nCount; i++)
        {
            sEntry.Format("CamPoint%d", i);
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
            {
                vStartControl = vOut;
                if (sscanf(sValue.CStr(), "%f %f %f %f %f %f %f %f %f", &vPoint.m_fX, &vPoint.m_fY, &vPoint.m_fZ, &vIn.m_fX, &vIn.m_fY, &vIn.m_fZ, &vOut.m_fX, &vOut.m_fY, &vOut.m_fZ) != 9)
                {
                    char szWarning[256];
                    _snprintf(szWarning, sizeof(szWarning), ".art file for room %s has badly formed CamPoint%d (need 9 floats)", sSection.CStr(), i);
                    EXOWARNING(FALSE, szWarning);
                }
                else
                {
                    vIn = vIn + vPoint;
                    vOut = vOut + vPoint;
                    vEndControl = vIn;
                    if (i > 0)
                    {
                        pTrack->AddCurve(vLastPoint, vStartControl, vEndControl, vPoint);
                    }
                    vLastPoint = vPoint;
                }
            }
        }
        sEntry = "CamStationary";
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            pTrack->m_bStationary = sValue.AsINT();
        }
        sEntry = "CamTargetType";
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            pTrack->m_nTargetType = sValue.AsINT();
        }
        sEntry = "CamTargetDistance";
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            pTrack->m_fTargetDistance = sValue.AsFLOAT();
        }
        sEntry = "CamTargetDistanceMin";
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            pTrack->m_fTargetDistanceMin = sValue.AsFLOAT();
        }
        sEntry = "CamStartPosition";
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            pTrack->m_fCurvePosition = sValue.AsFLOAT();
        }
        sEntry = "CamPathOffset";
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            Vector vOffset;
            if (sscanf(sValue.CStr(), "%f %f %f", &vOffset.m_fX, &vOffset.m_fY, &vOffset.m_fZ) == 3)
            {
                pTrack->m_vPathOffset = vOffset;
            }
        }
    }
    sEntry = "CamAllowFirstPerson";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->m_bAllowFirstPerson = sValue.AsINT();
    }
    sEntry = "CamTransTime";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->m_fTransitionTime = sValue.AsFLOAT();
    }
    sEntry = "CamTransitions";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        int nBlendType;
        int nBlendOutType;
        if (sscanf(sValue.CStr(), "%d %d", &nBlendType, &nBlendOutType) == 2)
        {
            pCameraParameters->m_nBlendType = nBlendType;
            pCameraParameters->m_nBlendOutType = nBlendOutType;
        }
    }
    sEntry = "CamTargetOffset";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->m_fTargetHeight = Clamp(sValue.AsFLOAT(), 0.0f, 10.0f);
    }
    sEntry = "CamDistance";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->m_fDistance = Clamp(sValue.AsFLOAT(), 1.0f, 10.0f);
    }
    sEntry = "CamHeight";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->m_fHeight = Clamp(sValue.AsFLOAT(), 1.0f, 100.0f);
    }
    sEntry = "CamHeightMax";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->m_fMaxHeight = Clamp(sValue.AsFLOAT(), 1.0f, 100.0f);
    }
    sEntry = "CamGroundFollow";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->m_bGroundFollow = sValue.AsINT();
    }
    sEntry = "CamFOV";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        pCameraParameters->SetViewAngle(sValue.AsFLOAT());
    }
    pCameraParameters->SetBezierTrack(pBezierTrack);
    cRoom.SetCameraParameters(pCameraParameters);
    sEntry = "FootstepDust";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        CResRef cFootstep(sValue);
        cRoom.m_cFootstepDust = cFootstep;
    }
    else
    {
        CExoString sFootstep;
        g_pRules->Get2DArrays()->GetSurfaceMaterialTable()->GetCExoStringEntry(SURFACE_MATERIAL_DIRT, "Footstep", &sFootstep);
        CResRef cFootstep(sFootstep);
        cRoom.m_cFootstepDust = cFootstep;
    }
    sEntry = "FootstepSplash";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        CResRef cFootstep(sValue);
        cRoom.m_cFootstepSplash = cFootstep;
    }
    else
    {
        CExoString sFootstep;
        g_pRules->Get2DArrays()->GetSurfaceMaterialTable()->GetCExoStringEntry(SURFACE_MATERIAL_WATER, "Footstep", &sFootstep);
        CResRef cFootstep(sFootstep);
        cRoom.m_cFootstepSplash = cFootstep;
    }
    sEntry = "Raining";
    if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
    {
        CResRef cRain(sValue);
        cRoom.SetRain(cRain);
    }
}

// PC 0x004AD960
void CArea::DotArtLoadScene(CIniParser& cParser)
{
    CExoString sValue;
    int nGrass = 0;
    CExoString sSection;
    CExoString sEntry;
    CAurGrassInfo cGrassInfo;
    int nGrassCount = 0;
    int nGrassId = 0;
    sValue = "                                                          ";
    sSection = "scene";
    AurGrassClearInfo();
    char* szSection = cParser.FindSection(sSection.CStr(), TRUE);
    sEntry = "grasstexture";
    if (szSection != NULL)
    {
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            strncpy(cGrassInfo.m_szTextureName, sValue.CStr(), sizeof(cGrassInfo.m_szTextureName));
        }
    }
    sEntry = "grasscount";
    if (szSection != NULL)
    {
        if (cParser.ReadIniEntryFromSection(sValue.CStr(), szSection, sEntry.CStr(), FALSE) == 1)
        {
            nGrassCount = sValue.AsINT();
        }
    }

    float fX;
    float fY;
    float fZ;
    float fW;
    for (nGrass = 0; nGrass < nGrassCount; nGrass++)
    {
        sSection.Format("Grass%0.2d", nGrass);
        char* szGrassSection = cParser.FindSection(sSection.CStr(), TRUE);
        if (szGrassSection != NULL)
        {
            sEntry = "grassid";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                nGrassId = sValue.AsINT();
            }
            sEntry = "grassdiffuse";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
                {
                    cGrassInfo.m_vDiffuse.m_fX = fX;
                    cGrassInfo.m_vDiffuse.m_fY = fY;
                    cGrassInfo.m_vDiffuse.m_fZ = fZ;
                }
            }
            sEntry = "grassambient";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                if (sscanf(sValue.CStr(), "%f %f %f", &fX, &fY, &fZ) == 3)
                {
                    cGrassInfo.m_vAmbient.m_fX = fX;
                    cGrassInfo.m_vAmbient.m_fY = fY;
                    cGrassInfo.m_vAmbient.m_fZ = fZ;
                }
            }
            sEntry = "grasssize";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                cGrassInfo.m_fQuadSize = sValue.AsFLOAT();
            }
            sEntry = "grasssize_rand";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                cGrassInfo.m_fSizeVariation = sValue.AsFLOAT();
            }
            sEntry = "grassdensity";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                cGrassInfo.m_fDensity = sValue.AsFLOAT();
            }
            sEntry = "grassprobability";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                if (sscanf(sValue.CStr(), "%f %f %f %f", &fX, &fY, &fZ, &fW) == 4)
                {
                    cGrassInfo.m_afProbability[0] = fX;
                    cGrassInfo.m_afProbability[1] = fY;
                    cGrassInfo.m_afProbability[2] = fZ;
                    cGrassInfo.m_afProbability[3] = fW;
                }
            }
            sEntry = "grassfalloff";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                if (sscanf(sValue.CStr(), "%f %f", &fX, &fY) == 2)
                {
                    cGrassInfo.m_fNearRadiusSquared = fX * fX;
                    cGrassInfo.m_fFarRadiusSquared = fY * fY;
                }
            }
            sEntry = "GrasssParselevel";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                cGrassInfo.m_fClumpDensity = sValue.AsFLOAT();
            }
            sEntry = "GrasssParseclumpsize";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                cGrassInfo.m_nClumpSize = sValue.AsINT();
            }
            sEntry = "GrasssParseclumpradius";
            if (cParser.ReadIniEntryFromSection(sValue.CStr(), szGrassSection, sEntry.CStr(), FALSE) == 1)
            {
                cGrassInfo.m_fClumpRadius = sValue.AsFLOAT();
            }
            AurGrassAddInfo(nGrassId, cGrassInfo);
        }
    }
}

// PC 0x004ADF00
void CArea::OnEnterNewRoom(CRoom* pPreviousRoom, CRoom* pRoom, BOOL bFade)
{
    if (m_bArtSettingsLoaded == TRUE)
    {
        pRoom->SetRoomSettings(this, pPreviousRoom, TRUE, bFade);
    }
}

// Dead code: not in the PC executable
int CArea::ApplyFireAndForgetVisualEffect(unsigned short nEffect, Vector vPosition)
{
    VisualEffect_CreateInArea(nEffect, TRUE, EFFECT_LOD_HIGH, vPosition, 0, 0);
    return TRUE;
}

CAurScene* CArea::RSRGetScene()
{
    return m_pScene;
}

CAurCamera* CArea::RSRGetCamera()
{
    return g_pAppBase->GetCampaign()->GetCamera();
}

CPlayerCreature* CArea::RSRGetPlayerCreature()
{
    return g_pAppBase->GetCampaign()->GetPlayerCreature();
}

BOOL CArea::RSRAllowFadingSettings()
{
    return m_pCurrentRoom != NULL;
}

// Dead code: not in the PC executable
CRoom* CArea::LoadRooms(CLYT* pLayout)
{
    int nRoomCount = pLayout->GetRoomCount();
    if (nRoomCount == 0)
    {
        return NULL;
    }

    CRoom* pRooms = new CRoom[nRoomCount];
    int nRoom;
    int nOther;
    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        pRooms[nRoom].SetResRef(pLayout->GetRoomName(nRoom));
        pRooms[nRoom].SetPosition(pLayout->GetRoomPosition(nRoom));
        pRooms[nRoom].LoadWalkMesh();
        pRooms[nRoom].TransformToWorld();
    }

    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        for (nOther = nRoom + 1; nOther < nRoomCount; nOther++)
        {
            pRooms[nRoom].WeldRoom(pRooms[nOther], 0.01f);
        }
    }

    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        for (nOther = nRoom + 1; nOther < nRoomCount; nOther++)
        {
            pRooms[nRoom].SetRoomAdjacency(pRooms[nOther], nRoom, nOther);
        }
    }

    for (nRoom = 0; nRoom < nRoomCount; nRoom++)
    {
        pRooms[nRoom].ComputeMeshNormals();
    }
    return pRooms;
}

// PC 0x004B1BB0
BOOL CArea::ClearCreaturesFromPath(CGameObject* pMover, Vector& vStart, Vector& vEnd, float fWidth)
{
    Vector vClosest(0.0f, 0.0f, 0.0f);
    Vector vCreature(0.0f, 0.0f, 0.0f);
    Vector vAway(0.0f, 0.0f, 0.0f);
    Vector vSafe(0.0f, 0.0f, 0.0f);
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
        return FALSE;
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    unsigned long nIterator;
    CGameObject* pObject = pCampaign->GetFirst(g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex(), OBJECT_TYPE_CREATURE, nIterator);
    if (pObject)
    {
        CCreature* pCreature;
        for (pCreature = pObject->AsCCreature(); pCreature; pCreature = pObject->AsCCreature())
        {
            if (pCreature != pMover && pCreature->IsActive() && pCreature->GetCombatState() == FALSE)
            {
                int nAction = pCreature->GetCGameObject_AI()->GetCurrentActionId();
                if (nAction != ACTION_MOVETOPOINT && nAction != ACTION_JUMPTOOBJECT && nAction != ACTION_WAIT)
                {
                    vCreature = pCreature->m_cPositional.GetPosition();
                    vEnd.m_fZ = vStart.m_fZ;
                    float fDistance = DistPointSeg(vCreature, vStart, vEnd, &vClosest);
                    float fRadius = pCreature->GetPersonalSpace() + fWidth * 1.5f;
                    if (fRadius * fRadius >= fDistance)
                    {
                        vAway = vCreature - vClosest;
                        vAway.Normalize();
                        vAway *= fRadius;
                        CWalkHitInfo cHitInfo;
                        cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_WALKABLE;
                        if (ComputeSafeLocationInDirection(vCreature, vAway, pCreature->GetPersonalSpace(), &pCreature->m_cPathInfo, FALSE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE))
                        {
                            pCreature->AddMoveToPointActionToFront(ACTION_GROUP_NEW, vSafe, OBJECT_INVALID, FALSE, 0.0f, 0.0f, -1, -1);
                        }
                        else
                        {
                            fRadius = pCreature->GetPersonalSpace() + fWidth;
                            if (fRadius * fRadius >= fDistance)
                            {
                                vAway = vCreature - vClosest;
                                vAway.Normalize();
                                vAway *= fRadius;
                                cHitInfo.Reset();
                                cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_WALKABLE;
                            if (ComputeSafeLocationInDirection(vCreature, vAway, pCreature->GetPersonalSpace(), &pCreature->m_cPathInfo, FALSE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE))
                                {
                                    pCreature->AddMoveToPointActionToFront(ACTION_GROUP_NEW, vSafe, OBJECT_INVALID, FALSE, 0.0f, 0.0f, -1, -1);
                                }
                            }
                        }
                    }
                }
            }
            pObject = pCampaign->GetNext(g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex(), OBJECT_TYPE_CREATURE, nIterator);
            if (!pObject)
                break;
        }
    }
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

// PC 0x004B1FC0
void CArea::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    CExoString sScript;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (nEventId == CAIMaster::EVENT_TIMED_EVENT)
    {
        CVirtualMachineScript* pTimedScript = cData.GetAsCVirtualMachineScript();
        if (pTimedScript)
        {
            g_pAppBase->GetVirtualMachine()->RunScriptSituation(pTimedScript, m_oidSelf.GetId(), TRUE);
            cData.SetNull();
        }
    }
    if (nEventId == CAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pEvent = cData.ReleaseAsCScriptEvent();
        EXOASSERTMSG(pEvent, "CArea::EventHandler processing an event without a CScriptEvent when one was expected.");
        if (pEvent->GetType() == SCRIPTEVENT_TYPE_USERDEFINED)
        {
            int nEventNumber = pEvent->GetInteger(0);
            GetCGameObject_AI()->SetUserDefinedEventNumber(nEventNumber);
            CResRef* pScript = GetScript(SCRIPT_AREA_ON_USER_DEFINED);
            if (pScript)
            {
                pScript->CopyToString(sScript);
                pVirtualMachine->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
            }
            delete pEvent;
            return;
        }
        delete pEvent;
    }
    cData.Free();
}

// PC 0x004ADF80
void CArea::EnableHalfShadowsAllCreatures()
{
    unsigned long nIterator;
    for (CGameObject* pObject = g_pAppBase->GetCampaign()->m_lCreatures.GetFirst(nIterator); pObject;
         pObject = g_pAppBase->GetCampaign()->m_lCreatures.GetNext(nIterator))
    {
        CCreatureAppearance* pAppearance = ((CCreature*)pObject)->GetAppearance();
        if (pAppearance)
        {
            pAppearance->EnableHalfShadows();
        }
    }
}

// Dead code: not in the PC executable
void CArea::EnableFullShadowsAllCreatures()
{
    unsigned long nIterator;
    for (CGameObject* pObject = g_pAppBase->GetCampaign()->m_lCreatures.GetFirst(nIterator); pObject;
         pObject = g_pAppBase->GetCampaign()->m_lCreatures.GetNext(nIterator))
    {
        CCreatureAppearance* pAppearance = ((CCreature*)pObject)->GetAppearance();
        if (pAppearance)
        {
            pAppearance->EnableFullShadows();
        }
    }
}

// Dead code: not in the PC executable
BOOL CArea::EnableHalfShadows(CObjectId oidObject)
{
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidObject);
    if (pCreature)
    {
        CCreatureAppearance* pAppearance = pCreature->GetAppearance();
        if (pAppearance)
        {
            pAppearance->EnableHalfShadows();
        }
        return TRUE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CArea::EnableFullShadows(CObjectId oidObject)
{
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidObject);
    if (pCreature)
    {
        CCreatureAppearance* pAppearance = pCreature->GetAppearance();
        if (pAppearance)
        {
            pAppearance->EnableFullShadows();
        }
        return TRUE;
    }
    return FALSE;
}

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
    C2DA* pWorldMapInfo = g_pRules->Get2DArrays()->GetWorldMapTable();
    CExoString sAreaTag = g_pAppBase->GetCampaign()->GetActiveArea()->GetTag();
    CExoString sTag;
    for (nRow = 0; nRow < pWorldMapInfo->GetNumRows(); nRow++)
    {
        BOOL bTag = pWorldMapInfo->GetCExoStringEntry(nRow, "Tag", &sTag);
        if (bTag && sTag.CompareNoCase(sAreaTag))
        {
            pWorldMapInfo->GetFLOATEntry(nRow, "Top", &fTop);
            pWorldMapInfo->GetFLOATEntry(nRow, "Bottom", &m_fWorldBottom);
            pWorldMapInfo->GetFLOATEntry(nRow, "Right", &fRight);
            pWorldMapInfo->GetFLOATEntry(nRow, "Left", &m_fWorldLeft);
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
        return;
    }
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

// PC 0x004B2460
BOOL CArea::GetFOWCellWorldSpace(Vector& vPosition)
{
    float fY = (vPosition.m_fY - m_fWorldBottom) / m_fWorldHeight;
    int nX = (int)ceil((vPosition.m_fX - m_fWorldLeft) / m_fWorldWidth * m_nFogOfWarWidth);
    return GetFOWCellByCellIndex(nX, (int)ceil((double)(m_nFogOfWarHeight * (1.0f - fY))));
}

// Dead code: not in the PC executable
BOOL CArea::GetFOWCell(int nX, int nY)
{
    return GetFOWCellByCellIndex(nX / (int)m_fFogOfWarScaleX, nY / (int)m_fFogOfWarScaleY);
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

// Dead code: not in the PC executable
void CArea::SetAllFOWCell()
{
    if (m_ppFogOfWar)
    {
        int nLongs = (int)ceil(m_nFogOfWarWidth / 32.0f);
        for (int nRow = 0; nRow < m_nFogOfWarHeight; nRow++)
            memset(m_ppFogOfWar[nRow], 0xFF, nLongs * sizeof(unsigned long));

        SetFogOfWarDirtyRectToAll();
    }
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
                float fY = ceil((1.0f - fRelativeY) * m_nFogOfWarHeight);
                int nY = (int)fY;
                if (nX >= 0 && nX < m_nFogOfWarWidth && nY >= 0 && nY < m_nFogOfWarHeight)
                {
                    m_ppFogOfWar[nY][nX >> 5] &= ~(1 << (nX & 31));
                    AddFogOfWarDirtyRect(nX, nY, nX, nY);
                }
            }
        }
    }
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
                float fY = ceil((1.0f - fRelativeY) * m_nFogOfWarHeight);
                int nY = (int)fY;
                if (nX >= 0 && nX < m_nFogOfWarWidth && nY >= 0 && nY < m_nFogOfWarHeight)
                {
                    m_ppFogOfWar[nY][nX >> 5] |= 1 << (nX & 31);
                    AddFogOfWarDirtyRect(nX, nY, nX, nY);
                }
            }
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

// Dead code: not in the PC executable
void CArea::SetFOWCell(int nX, int nY)
{
    EXOASSERT(nX < 0 || nY < 0);
}

// PC 0x004AE050
void CArea::GetFogOfWarDirtyRect(int& nLeft, int& nTop, int& nRight, int& nBottom)
{
    nLeft = m_nFogOfWarDirtyLeft;
    nTop = m_nFogOfWarDirtyTop;
    nRight = m_nFogOfWarDirtyRight;
    nBottom = m_nFogOfWarDirtyBottom;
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

// PC 0x004AE130
void CArea::ClearFogOfWarDirtyRect()
{
    m_nFogOfWarDirtyLeft = 1;
    m_nFogOfWarDirtyTop = 1;
    m_nFogOfWarDirtyRight = 0;
    m_nFogOfWarDirtyBottom = 0;
}

// PC 0x004AE150
void CArea::SetAllFOWExplored()
{
    if (m_ppFogOfWar)
    {
        float fLongs = ceil(m_nFogOfWarWidth / 32.0f);
        int nLongs = (int)fLongs;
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
void CArea::ClearFOWCell(int nX, int nY)
{
    if (!m_ppFogOfWar)
    {
        return;
    }
    EXOASSERT(nX >= 0 && nY >= 0);
    nX = nX / (int)m_fFogOfWarScaleX;
    nY = nY / (int)m_fFogOfWarScaleY;
    if (nY < m_nFogOfWarHeight && nX < m_nFogOfWarWidth)
    {
        m_ppFogOfWar[nY][nX >> 5] &= ~(1 << (nX & 31));
        AddFogOfWarDirtyRect(nX, nY, nX, nY);
    }
}

// Dead code: not in the PC executable
void CArea::ToggleMiniMap(BOOL bShow)
{
    if (bShow)
    {
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_MINI_MAP, 0);
        }
        g_pAppBase->GetGuiManager()->GetAreaMiniMap()->SetArea(m_sTag);
    }
    else
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AREA_MINI_MAP);
    }
}

// PC 0x004B2950
void CArea::LoadFogOfWar(CResStruct* pStruct, CResGFF* pRes)
{
    BOOL bSuccess = FALSE;
    m_ppFogOfWar = NULL;
    m_nFogOfWarWidth = pRes->ReadFieldINT(pStruct, "FogOfWarW", bSuccess, 0);
    m_nFogOfWarHeight = pRes->ReadFieldINT(pStruct, "FogOfWarH", bSuccess, 0);
    if (m_nFogOfWarWidth && m_nFogOfWarHeight)
    {
        AllocFogOfWar();
        int nLongs = (int)ceil((double)(m_nFogOfWarWidth / 32.0f));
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
    int nLongs = (int)ceil((double)(m_nFogOfWarWidth / 32.0f));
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

// Dead code: not in the PC executable
void CArea::SetFogOfWarDirtyRectToAll()
{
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
    if (pRoom == NULL || pRoom->GetAuroraRoom() == NULL)
    {
        return FALSE;
    }
    m_pVisibilityGraph = new CVisibilityGraph;
    m_pVisibilityGraph->m_nRoom = m_nRoom;
    for (nRoom = 0; nRoom < pRoom->GetAuroraRoom()->m_lstVisibleRooms.m_nCount; nRoom++)
    {
        m_pVisibilityGraph->m_lVisibleRooms.Add(pRoom->GetAuroraRoom()->m_lstVisibleRooms[nRoom]);
    }
    for (nRoom = 0; nRoom < pRoom->GetAuroraRoom()->m_lstWalkableRooms.m_nCount; nRoom++)
    {
        m_pVisibilityGraph->m_lWalkableRooms.Add(pRoom->GetAuroraRoom()->m_lstWalkableRooms[nRoom]);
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
    CAurRoom* pAuroraRoom = pRoom ? pRoom->GetAuroraRoom() : NULL;
    if (pAuroraRoom)
    {
        pRoom->GetAuroraRoom()->m_lstVisibleRooms.SetSize(0);
        for (nRoom = 0; nRoom < m_pVisibilityGraph->m_lVisibleRooms.num; nRoom++)
        {
            pRoom->GetAuroraRoom()->m_lstVisibleRooms.Add(m_pVisibilityGraph->m_lVisibleRooms[nRoom]);
        }
        pRoom->GetAuroraRoom()->m_lstWalkableRooms.SetSize(0);
        for (nRoom = 0; nRoom < m_pVisibilityGraph->m_lWalkableRooms.num; nRoom++)
        {
            pRoom->GetAuroraRoom()->m_lstWalkableRooms.Add(m_pVisibilityGraph->m_lWalkableRooms[nRoom]);
        }
        delete m_pVisibilityGraph;
        m_pVisibilityGraph = NULL;
        return TRUE;
    }
    delete m_pVisibilityGraph;
    m_pVisibilityGraph = NULL;
    return FALSE;
}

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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CArea::PreloadRoom(): SaveVisibilityGraph() not yet Called! Danger!");
    }
    CRoom* pCurrentRoom = GetRoom(m_nRoom);
    if (pCurrentRoom && pCurrentRoom->GetAuroraRoom())
    {
        for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
            if (GetRoom(nRoom) && GetRoom(nRoom)->m_cResRef == cRoom)
            {
                pCurrentRoom->GetAuroraRoom()->m_lstVisibleRooms.AddUnique(GetRoom(nRoom)->GetAuroraRoom());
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CArea::PreloadRoom(): SaveVisibilityGraph() not yet Called! Danger!");
    }
    CRoom* pCurrentRoom = GetRoom(m_nRoom);
    if (pCurrentRoom && pCurrentRoom->GetAuroraRoom())
    {
        for (int nRoom = 0; nRoom < m_nRooms; nRoom++)
            if (GetRoom(nRoom) && GetRoom(nRoom)->m_cResRef == cRoom)
            {
                pCurrentRoom->GetAuroraRoom()->m_lstVisibleRooms.AddUnique(GetRoom(nRoom)->GetAuroraRoom());
                return TRUE;
            }
    }
    return FALSE;
}

// PC 0x004AE5D0
BOOL CArea::HandleHenchmenRims(int nBaseCamp, int nState, CAurRoom* pAuroraRoom)
{
    C2DA* pFollowerRooms = g_pRules->Get2DArrays()->Get2DA(TWODA_FOLLOWERROOMS);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer == NULL || pFollowerRooms == NULL)
    {
        return FALSE;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    if (pCampaign != NULL && pCampaign->GetHexGridSize() > 0)
    {
        return FALSE;
    }

    CExoString sPath("HD0:\\Data\\");
    sPath = sPath + "h_";
    pCampaign = g_pAppBase->GetCampaign();
    CCreature* pHenchman = pCampaign->GetCreature(pPlayer->GetCurrentHenchmenObjectId());
    if (pHenchman != NULL)
    {
        pPlayer->GetHenchmanIndex(pHenchman);
    }
    if (pAuroraRoom != NULL)
    {
        g_pAppBase->SetHenchmenRims(nBaseCamp, nState);
        g_pAppBase->HideLoad(3.0f, TRUE, TRUE);
        return TRUE;
    }

    // A column per henchman: the rooms of the base camp they stand in
    int nColumns = pFollowerRooms->GetNumColumns();
    CExoString sHenchman;
    CExoString sRim;
    for (int nColumn = 2; nColumn < nColumns; nColumn++)
    {
        BOOL bInRoom;
        if (pFollowerRooms->GetINTEntry(nBaseCamp, nColumn, &bInRoom) && bInRoom)
        {
            pFollowerRooms->GetColumnLabel(nColumn, &sHenchman);
            sRim = sPath + sHenchman;
            sRim = sRim + "-a";
            CExoString sTag("j00h_");
            sTag = sTag + sHenchman;
            CCreature* pFollower = pPlayer->GetHenchmanObject(pPlayer->GetHenchmanIndex(sTag));
            if (pFollower == NULL)
            {
                continue;
            }
            if (nState == 2 && pFollower->m_bSelectedHenchman != 2)
            {
                pFollower->Activate();
                return TRUE;
            }
        }
    }
    return FALSE;
}

BOOL CArea::AttachHenchmen(int nBaseCamp)
{
    return TRUE;
}

BOOL CArea::RemoveHenchmen(int nBaseCamp)
{
    return TRUE;
}

// PC 0x004AE9C0
void CArea::PreLoadVOBanks()
{
    CResStruct cTopLevel;
    CResStruct cElement;
    CResList cList;
    CExoString sName;
    CVOSoundBank* pVOSoundBank = NULL;
    CResGFF* pGFF = new CResGFF(RESTYPE_GFF, "GFF ", "voperarea");
    if (!pGFF->GetLoaded())
    {
        delete pGFF;
        return;
    }
    if (!pGFF->GetTopLevelStruct(&cTopLevel))
    {
        delete pGFF;
        return;
    }
    // The banks of the henchmen, wherever the player is
    CExoString sBank;
    if (!pGFF->GetList(&cList, &cTopLevel, "HenchMen"))
    {
        delete pGFF;
        return;
    }
    BOOL bSuccess;
    unsigned long nEntry;
    for (nEntry = 0; nEntry < pGFF->GetListCount(&cList); nEntry++)
    {
        if (!pGFF->GetListElement(&cElement, &cList, nEntry))
        {
            delete pGFF;
            return;
        }
        sBank = pGFF->ReadFieldCExoString(&cElement, CExoString((int)nEntry).CStr(), bSuccess, "");
        if (bSuccess)
        {
            g_pExoSound->AcquireVOSoundBank(sBank, &pVOSoundBank);
        }
    }
    LOADING_SCREEN_STEP();
    // The banks of this area
    CExoString sArea(m_sTag);
    sArea = sArea.LowerCase();
    if (!pGFF->GetList(&cList, &cTopLevel, sArea.CStr()))
    {
        delete pGFF;
        return;
    }
    for (nEntry = 0; nEntry < pGFF->GetListCount(&cList); nEntry++)
    {
        if (!pGFF->GetListElement(&cElement, &cList, nEntry))
        {
            delete pGFF;
            return;
        }
        sArea = pGFF->ReadFieldCExoString(&cElement, CExoString((int)nEntry).CStr(), bSuccess, "");
        if (bSuccess)
        {
            g_pExoSound->AcquireVOSoundBank(sArea, &pVOSoundBank);
        }
    }
    delete pGFF;
}

// PC 0x004AEE00
BOOL CArea::ShouldCutsceneUpdateRooms()
{
    BOOL bUpdate = TRUE;
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {

    // The cutscenes that move the camera through rooms the player is not in
    CGameObject* pObject = g_pAppBase->GetCampaign()->m_pConversationObject;
    CExoString sConversation;
    if (pObject && pObject->GetCGameObject_AI())
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        sConversation = pPlayer->GetConversationResRef().GetResRefStr();
        if (sConversation.CompareNoCase("j01_cut_trn_end") ||
            sConversation.CompareNoCase("j02_ac_orphan") ||
            sConversation.CompareNoCase("j02_ac_sfintroa") ||
            sConversation.CompareNoCase("j02_ac_sfintroc") ||
            sConversation.CompareNoCase("j02_ac_sfintroa") ||
            sConversation.CompareNoCase("j03_ac_foxattack") ||
            sConversation.CompareNoCase("j03_ac_momintro") ||
            sConversation.CompareNoCase("j05_ac_li04") ||
            sConversation.CompareNoCase("j05_ac_end01") ||
            sConversation.CompareNoCase("j05_ac_end02") ||
            sConversation.CompareNoCase("j07_ac_skykiss") ||
            sConversation.CompareNoCase("j07_ac_silkkissn") ||
            sConversation.CompareNoCase("j07_ac_dawnkissn") ||
            sConversation.CompareNoCase("j07_ac_silkkissm") ||
            sConversation.CompareNoCase("j07_ac_dawnkissm") ||
            sConversation.CompareNoCase("j08_ac_wdgood") ||
            sConversation.CompareNoCase("j08_ac_wdevil"))
        {
            bUpdate = FALSE;
        }
    }
}
return bUpdate;
}
