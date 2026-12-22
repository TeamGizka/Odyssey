#include <string.h>
#include <math.h>
#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif

#include "appmanager.h"
#include "factionmanager.h"
#include "gameobjectarray.h"
#include "nwerffile.h"
#include "nwsarea.h"
#include "nwseffect.h"
#include "nwseffectlist.h"
#include "nwmessage.h"
#include "nwsmodule.h"
#include "gameobjectarray.h"
#include "nwsdoor.h"
#include "nwsobject.h"
#include "nwsplayer.h"
#include "nwsscriptevent.h"
#include "serveraimaster.h"
#include "nwreentrantserver.h"
#include "nwstrigger.h"
#include "pathfindinfo.h"
#include "nwscript.h"
#include "serverexoapp.h"
#include "serverexoappinternal.h"
#include "worldtimer.h"
#include "clientexoapp.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "partytables.h"
#include "serverinfo.h"
#include "swparty.h"
#include "nwccreature.h"
#include "swmain.h"

#define NWSMODULE_DEBUG 0
static const int MODULE_SAVE_BASE_RESOURCES = 3;
#define CSWSMODULE_MAX_AREA_PATH_DEPTH 10
void UpdateScreen(float fElapsed, BOOL bRunWorld, BOOL bSkipRender);
// PC 0x00504120 GOG 0x004FC200 Xbox 0x001B3130
inline CResIFO::CResIFO()
{
    strncpy(m_szFileType, "IFO ", 4);
}
// PC 0x00509340 GOG 0x005013F0 Xbox 0x001B7C30
CSWSModule::CSWSModule(const CExoString& sModuleName, BOOL bRequest, BOOL bIsSaveGame)
    : CGameObject(CGameObject::OBJECT_TYPE_MODULE, OBJECT_INVALID)
{
    CExoString sResourceName;
    m_pModuleInfo = new CSWSModuleInfo;
    m_pEntryInfo = new CSWSModuleEntryInfo;
    m_pAreaMap = new CSWSAreaMap;
    m_nLastHeartbeatScriptCalendarDay = 0;
    m_nLastHeartbeatScriptTimeOfDay = 0;
    sResourceName = CExoString("CURRENTGAME:") + sModuleName;
    m_sModuleResourceName = sResourceName;
    m_bAIUpdate = TRUE;
    m_nUserDefinedEvent = 0;
    m_oidClientEnter = CGameObjectArray::INVALIDOBJID;
    m_oidClientLeave = CGameObjectArray::INVALIDOBJID;
    m_oidAcquiredItem = CGameObjectArray::INVALIDOBJID;
    m_oidItemAcquirer = CGameObjectArray::INVALIDOBJID;
    m_oidDeadPlayer = CGameObjectArray::INVALIDOBJID;
    m_oidUnacquiredItem = CGameObjectArray::INVALIDOBJID;
    m_oidItemUnacquirer = CGameObjectArray::INVALIDOBJID;
    m_oidRestingPlayer = OBJECT_INVALID;
    m_bRestCancelled = 0;
    m_oidActivatedItem = OBJECT_INVALID;
    m_oidItemActivator = OBJECT_INVALID;
    m_oidActivatedTarget = OBJECT_INVALID;
    m_oidActivatedTarget2 = OBJECT_INVALID;
    m_oidLevelingPlayer = OBJECT_INVALID;
    m_oidItemEquippedBy = OBJECT_INVALID;
    m_oidEquippedItem = OBJECT_INVALID;
    m_oidDyingPlayer = CGameObjectArray::INVALIDOBJID;
    m_oidRespawningPlayer = CGameObjectArray::INVALIDOBJID;
    m_n214 = 0;
    m_bIsNWMFile = FALSE;
    m_sNWMResName = "";
    m_bIsSaveGame = FALSE;
    AddModuleResources(m_sModuleResourceName);
    m_nPlayerPathfindRule = 2;
    m_nMinutesPerHour = 5;
    m_nDawnHour = 0;
    m_nDuskHour = 0;
    m_nStartMonth = 1;
    m_nStartDay = 1;
    m_nStartHour = 0;
    m_nXPScale = 10;
    m_nYear = CWorldTimer::DEFAULT_YEAR;
    m_nMonth = 1;
    m_nDay = 1;
    m_nCurrentHour = 0;
    m_nTimeIntoTransition = 0;
    m_nTimeDawnDusk = 0;
    m_bModuleLoadFinished = TRUE;
    m_pOutFile = NULL;
    m_pERFStruct = NULL;
    m_pResIFO = NULL;
    m_plstPlayers = NULL;
    SetResRef("", 0);
    SetResRef("MODULE", bRequest);
    g_pAppManager->GetServerExoApp()->GetObjectArray()->AddInternalObject(
        m_nId, this, 0);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
        &m_nLastUpdateCalendarDay, &m_nLastUpdateTimeOfDay);
    m_sTag = "";
    m_nResourceCount = -1;
    m_pAreaCached = NULL;
    m_oidAreaCached = OBJECT_INVALID;
}
// PC 0x00506390 GOG 0x004FE420 Xbox 0x001B5270
void CSWSModule::EventHandler(unsigned long nEventId, unsigned long oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay)
{
    if (nEventId == CServerAIMaster::EVENT_TIMED_EVENT)
    {
        if (pEventData != NULL)
        {
            g_pVirtualMachine->RunScriptSituation(pEventData, m_nId, 1);
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pData = static_cast<CScriptEvent*>(pEventData);
        switch (pData->m_nType)
        {
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_HEARTBEAT:
            m_nLastHeartbeatScriptCalendarDay = nCalendarDay;
            m_nLastHeartbeatScriptTimeOfDay = nTimeOfDay;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_HEARTBEAT], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_USER_DEFINED:
            m_nUserDefinedEvent = pData->GetInteger(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_USER_DEFINED], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_ENTER:
            m_oidClientEnter = pData->GetObjectID(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_CLIENT_ENTER], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_EXIT:
            m_oidClientLeave = pData->GetObjectID(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_CLIENT_LEAVE], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_MODULE_START:
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_MODULE_START], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_MODULE_LOAD:
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_MODULE_LOAD], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_ACQUIRE_ITEM:
            m_oidItemAcquirer = pData->GetObjectID(1);
            m_oidAcquiredItem = pData->GetObjectID(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ACQUIRE_ITEM], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_LOSE_ITEM:
            m_oidUnacquiredItem = pData->GetObjectID(0);
            m_oidItemUnacquirer = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_UNACQUIRE_ITEM], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_ACTIVATE_ITEM:
            m_oidActivatedItem = pData->GetObjectID(0);
            m_oidItemActivator = pData->GetObjectID(1);
            m_oidActivatedTarget = pData->GetObjectID(2);
            m_oidActivatedTarget2 = pData->GetObjectID(3);
            m_vActivatedLocation = Vector(
                pData->GetFloat(0), pData->GetFloat(1), pData->GetFloat(2));
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_ACTIVATE_ITEM], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_DEATH:
            m_oidDeadPlayer = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_PLAYER_DEATH], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_DYING:
            m_oidDyingPlayer = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_PLAYER_DYING], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_RESPAWN_BUTTON_PRESSED:
            m_oidRespawningPlayer = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_SPAWN_BUTTON_DOWN], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_REST:
            m_oidRestingPlayer = oidCaller;
            m_bRestCancelled = pData->GetInteger(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_PLAYER_REST], m_nId, 1);
            break;
        case CSWSSCRIPTEVENT_EVENTTYPE_ON_PLAYER_LEVEL_UP:
            m_oidLevelingPlayer = oidCaller;
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_PLAYER_LEVEL_UP], m_nId, 1);
            break;
        case 36:
        {
            CGameObject* pObject = NULL;
            CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
            pExoApp->GetObjectArray()->GetGameObject(oidCaller, &pObject);
            if (pObject != NULL && pObject->AsSWSCreature() != NULL)
            {
                g_pAppManager->m_pServerExoApp->GetObjectArray()->Delete(
                    oidCaller);
            }
            break;
        }
        case 38:
            m_oidEquippedItem = pData->GetObjectID(0);
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_EQUIP_ITEM], m_nId, 1);
            break;
        }
        delete pData;
    }
}
// PC 0x00507A30 GOG 0x004FFAE0 Xbox 0x001B64D0
CSWSModule::~CSWSModule()
{
    if (m_bModuleLoadFinished == 0)
        m_pRes->Release();

    while (m_lstPlayers.GetHeadPos() != NULL)
    {
        NWPlayerListItem_st* pPlayer = m_lstPlayers.RemoveHead();
        delete pPlayer;
    }

    CSWSArea* pArea = g_pAppManager->GetServerExoApp()->GetAreaByGameObjectID(
        m_oidArea);
    if (pArea != NULL)
    {
        pArea->ClearObjects();
        delete pArea;
    }

    while (m_lstModuleCutScene.GetHeadPos() != NULL)
        delete m_lstModuleCutScene.RemoveHead();
    while (m_lstModuleExpansion.GetHeadPos() != NULL)
        delete m_lstModuleExpansion.RemoveHead();

    RemoveModuleResources(m_sModuleResourceName);
    m_sModuleResourceName = "";
    if (m_pEntryInfo != NULL)
        delete m_pEntryInfo;
    if (m_pModuleInfo != NULL)
        delete m_pModuleInfo;
    if (m_pAreaMap != NULL)
    {
        delete m_pAreaMap;
        m_pAreaMap = NULL;
    }

    g_pAppManager->GetServerExoApp()->GetObjectArray()->Delete(m_nId);
    g_pAppManager->GetServerExoApp()->ClearLastModuleFound();
    m_pAreaCached = NULL;
    m_oidAreaCached = OBJECT_INVALID;
}

// Dead code: not in the PC executable
void CSWSModule::ClearAreaVisitedFlags()
{
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSArea* pArea = pExoApp->GetAreaByGameObjectID(m_oidArea);
    if (pArea != NULL)
    {
        pArea->m_bInterAreaDFSVisited = FALSE;
    }
}
// PC 0x00507D60 GOG 0x004FFE10 Xbox 0x001B6750
BOOL CSWSModule::ComputeInterAreaPath(CPathfindInformation* pPathfind)
{
    int nDepth;

    pPathfind->m_nAreaPathLength = CSWSMODULE_MAX_AREA_PATH_DEPTH;
    pPathfind->m_pAreaPath = new int[CSWSMODULE_MAX_AREA_PATH_DEPTH];
    pPathfind->m_pAreaPathCost = new int[9];
    pPathfind->m_bAreaPathFound = FALSE;
    nDepth = 1;
    do
    {
        if (pPathfind->m_bAreaPathFound != FALSE)
        {
            break;
        }
        pPathfind->m_pAreaPath[0] = pPathfind->m_oidNewPointStartArea;
        ClearAreaVisitedFlags();
        if (InterAreaDFS(0, nDepth, pPathfind) == 1)
        {
            pPathfind->m_bAreaPathFound = TRUE;
        }
        nDepth++;
    } while (nDepth < CSWSMODULE_MAX_AREA_PATH_DEPTH);
    if (pPathfind->m_bAreaPathFound == FALSE)
    {
        return FALSE;
    }
    SetIntraAreaGoal(pPathfind);
    return TRUE;
}
// PC 0x00506710 GOG 0x004FE7A0 Xbox 0x001B55F0
unsigned long CSWSModule::GenerateInterAreaDFSSuccessors(
    int nArea, CPathfindInformation* pPathfind, unsigned long** ppSuccessors)
{
    CSWSArea* pArea = GetArea();
    if (pArea == NULL)
    {
        return 0;
    }
    int nCount = pArea->CountAreaTransitionTriggers(
        NULL, pPathfind->GetAreaListCount(), pPathfind->GetAreaList());
    if (nCount == 0)
    {
        return 0;
    }
    *ppSuccessors = new unsigned long[nCount];
    return pArea->CountAreaTransitionTriggers(
        *ppSuccessors, pPathfind->GetAreaListCount(), pPathfind->GetAreaList());
}
// PC 0x00504150 GOG 0x004FC230 Xbox 0x001B3160
CSWSArea* CSWSModule::GetArea()
{
    if (m_oidAreaCached != m_oidArea)
    {
        CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;

        m_pAreaCached = pExoApp->GetAreaByGameObjectID(m_oidArea);
    }

    if (m_pAreaCached != NULL)
    {
        m_oidAreaCached = m_oidArea;
    }
    else
    {
        m_pAreaCached = NULL;
        m_oidAreaCached = OBJECT_INVALID;
    }
    return m_pAreaCached;
}
// PC 0x005041B0 GOG 0x004FC290 Xbox 0x001B31C0
void CSWSModule::ClearAreaCache()
{
    m_pAreaCached = NULL;
    m_oidAreaCached = OBJECT_INVALID;
}
// PC 0x005041D0 GOG 0x004FC2B0 Xbox 0x001B31E0
void CSWSModule::PackModuleIntoMessage(unsigned long nPlayerId)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    {
        CExoString sModuleName(strchr(m_sModuleResourceName.CStr(), ':') + 1);

        pMessage->WriteCExoString(sModuleName, 32);
    }
    pMessage->WriteCExoLocStringServer(m_lsName, 0);
    pMessage->WriteBYTE(m_nMinutesPerHour, 8);
    pMessage->WriteCResRef(m_cHak, 16);
    pMessage->WriteCResRef(m_cStartMovie, 16);
}
// PC 0x005042C0 GOG 0x004FC3A0 Xbox 0x001B32A0
unsigned long CSWSModule::PlotPathInArea(CPathfindInformation* pPathfind,
                              unsigned long nFlags)
{
    float fStartX = pPathfind->m_fNewPointStartX;
    float fStartY = pPathfind->m_fNewPointStartY;
    float fEndX = pPathfind->m_fNewPointEndX;
    float fEndY = pPathfind->m_fNewPointEndY;
    float fDistance = pPathfind->m_fPersonalSpace;
    float fWidth = pPathfind->m_fHeight;
    CSWSArea* pArea = GetArea();
    int nDirectLine;
    int nResult;

    if (pArea == NULL || pArea->GetId() != pPathfind->m_oidNewPointStartArea)
    {
        nResult = CSWSObject::ACTION_FAILED;
    }
    else
    {
        ++pPathfind->m_nPlotAttempts;
        pArea->m_pSearchInfo = pPathfind;
        if (pPathfind->m_fPointTolerance > NWSMODULE_PATH_GOAL_MARGIN &&
            pPathfind->m_bStopAtUseRange == FALSE)
        {
            Vector vGoal(fEndX, fEndY, 0.0f);
            Vector vNewGoal = vGoal;
            Vector vDistance = vGoal - Vector(fStartX, fStartY, 0.0f);
            float fLengthSquared = vDistance * vDistance;
            float fGoalDistance = pPathfind->m_fPointTolerance;

            float fGoalDistanceSquared = fGoalDistance * fGoalDistance;
            if (fLengthSquared >= NWSMODULE_PATH_LENGTH_MIN * NWSMODULE_PATH_LENGTH_MIN)
            {
                if (fLengthSquared > fGoalDistanceSquared)
                {
                    vNewGoal = vGoal + (fGoalDistance - NWSMODULE_PATH_GOAL_MARGIN) *
                        normalize(Vector(fStartX - fEndX, fStartY - fEndY, 0.0f));
                }
                else
                {
                    vNewGoal = vGoal + (float)sqrt(fLengthSquared) *
                        normalize(Vector(fStartX - fEndX, fStartY - fEndY, 0.0f));
                }
            }
            fEndX = vNewGoal.m_fX;
            fEndY = vNewGoal.m_fY;
        }
        if (pPathfind->m_nPlotAttempts == 1)
        {
            nDirectLine = pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f),
                Vector(fEndX, fEndY, 0.0f), fDistance, fWidth, 1, NULL);
            pPathfind->m_nDirectLineResult = nDirectLine;
        }
        else
        {
            nDirectLine = pPathfind->m_nDirectLineResult;
        }
        if (pPathfind->m_bWalkStraightLineOnly == TRUE)
        {
            if (nDirectLine != CSWSArea::DIRECT_LINE_CLEAR &&
                pPathfind->m_bReversePoints == FALSE)
            {
                float fFraction = 0.5f;
                float fStep = 0.25f;
                BOOL bFound = FALSE;
                float fDeltaX = fEndX - fStartX;
                float fDeltaY = fEndY - fStartY;
                float fBestX, fBestY;
                do
                {
                    float fTestX = fDeltaX * fFraction + fStartX;
                    float fTestY = fDeltaY * fFraction + fStartY;
                    if (pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f),
                        Vector(fTestX, fTestY, 0.0f), fDistance, fWidth, 1, NULL) ==
                        CSWSArea::DIRECT_LINE_CLEAR)
                    {
                        fFraction += fStep;
                        fBestX = fTestX;
                        fBestY = fTestY;
                        bFound = TRUE;
                    }
                    else
                    {

                        if (bFound)
                            fFraction -= fStep;
                        else
                            fFraction -= fStep;
                    }
                    fStep *= 0.5f;
                } while (fStep > NWSMODULE_PARTIAL_PATH_SEARCH_MIN);
                if (bFound == TRUE)
                {
                    fEndX = fBestX;
                    fEndY = fBestY;
                    nDirectLine = CSWSArea::DIRECT_LINE_CLEAR;
                }
                else
                {
                    nDirectLine = PATH_PARTIAL_SEARCH_FAILED;
                }
            }
            pPathfind->m_bUsePlotGridPath = FALSE;
            pPathfind->m_bWalkStraightLineOnly = FALSE;
        }
        if (nDirectLine == CSWSArea::DIRECT_LINE_CLEAR)
        {
            pPathfind->m_nWayPointCount = 4;
            float* pPoints = new float[4];
            pPoints[0] = fStartX;
            pPoints[1] = fStartY;
            pPoints[2] = fEndX;
            pPoints[3] = fEndY;
            pPathfind->m_pWayPoints = pPoints;
            nResult = CSWSObject::ACTION_COMPLETE;
        }
        else
        {
            CSWSCreature* pCreature = g_pAppManager->m_pServerExoApp->
                GetCreatureByGameObjectID(pPathfind->m_oidSelf);
            if (pCreature != NULL && pCreature->m_nAILevel == CServerAIMaster::AI_LEVEL_EMPTY_AREA_CREATURE)
            {
                nResult = CSWSObject::ACTION_FAILED;
            }
            else
            {

                BOOL bRenderAi;
                if (pPathfind->m_bUsePlotGridPath != FALSE)
                {
                    nResult = pArea->PlotGridPath(pPathfind, nFlags);
                    if (RenderAi)
                        g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                            pPathfind->m_oidSelf);
                    bRenderAi = RenderAi;
                }
                else if (nDirectLine == CSWSArea::DIRECT_LINE_BLOCKED_OBJECT ||
                         nDirectLine == CSWSArea::DIRECT_LINE_BLOCKED_ROOM ||
                         nDirectLine == CSWSArea::DIRECT_LINE_BLOCKED_CREATURE ||
                         nDirectLine == CSWSArea::DIRECT_LINE_NO_ROOM)
                {
                    if ((unsigned long)pArea->m_nPathPointCount > 0)
                    {
                        if (RenderAi)
                            g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                                pPathfind->m_oidSelf);
                        nResult = pArea->PlotPathPointPath(pPathfind, nFlags);
                    }
                    else
                    {
                        if (RenderAi)
                            g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                                pPathfind->m_oidSelf);
                        nResult = pArea->PlotGridPath(pPathfind, nFlags);
                    }
                    bRenderAi = RenderAi;
                }
                else
                {
                    nResult = CSWSObject::ACTION_FAILED;
                    bRenderAi = RenderAi;
                }
                if (bRenderAi)
                {

                    unsigned long oidCreature = pPathfind->m_oidSelf;
                    if (pArea == NULL && oidCreature != 0)
                        return CSWSObject::ACTION_FAILED;
                    g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                        oidCreature);
                }
                if (pPathfind->m_nPlotAttempts > PATH_MAX_ATTEMPTS &&
                    nResult == CSWSObject::ACTION_IN_PROGRESS)
                    nResult = CSWSObject::ACTION_FAILED;
            }
        }
        if (nResult == CSWSObject::ACTION_FAILED)
        {
            if (pPathfind->m_bClientMoving == 0)
            {
                fStartX = pPathfind->m_fNewPointStartX;
                fStartY = pPathfind->m_fNewPointStartY;
                Vector vEnd(pPathfind->m_fNewPointEndX, pPathfind->m_fNewPointEndY, 0.0f);
                Vector vStart(fStartX, fStartY, 0.0f);
                pPathfind->m_bReversePoints = FALSE;

                BOOL bFound = FALSE;
                Vector vBest;
                Vector vDelta = vEnd - vStart;

                EXOLOG("PlotPathInArea: partial path search, delta %p", &vDelta);
                float fFraction = 0.5f;
                float fStep = 0.25f;
                if (nDirectLine != CSWSArea::DIRECT_LINE_BLOCKED_ROOM)
                {
                    do
                    {
                        vEnd = vStart + fFraction * vDelta;
                        if (pArea->TestDirectLine(Vector(fStartX, fStartY, 0.0f), vEnd,
                            fDistance, fWidth, 0, NULL) == CSWSArea::DIRECT_LINE_CLEAR)
                        {
                            vBest = vEnd;
                            fFraction += fStep;
                            bFound = TRUE;
                        }
                        else
                        {

                            if (pArea > NULL)
                                fFraction -= fStep;
                            else
                                fFraction -= fStep;
                        }
                        fStep *= 0.5f;
                    } while (fStep > NWSMODULE_PARTIAL_PATH_SEARCH_MIN);
                    if (bFound)
                    {
                        pPathfind->m_nWayPointCount = 4;
                        float* pPoints = new float[4];
                        pPoints[0] = fStartX;
                        pPoints[1] = fStartY;
                        pPoints[2] = vBest.m_fX;
                        pPoints[3] = vBest.m_fY;
                        pPathfind->m_pWayPoints = pPoints;
                        nResult = CSWSObject::ACTION_COMPLETE;
                    }
                }
            }
            pPathfind->m_nPathPointState = CPathfindInformation::PATH_POINT_STARTPOINTS;
        }
        if (nResult == CSWSObject::ACTION_COMPLETE && pPathfind->m_bReversePoints == TRUE)
        {
            int nCount = pPathfind->m_nWayPointCount;
            float* pOldPoints = pPathfind->m_pWayPoints;
            float* pNewPoints = new float[nCount];
            for (int i = 0; i < nCount; i += 2)
            {
                int nSource = nCount - i - 2;
                pNewPoints[i] = pOldPoints[nSource];
                pNewPoints[i + 1] = pOldPoints[nSource + 1];
            }
            pPathfind->m_pWayPoints = pNewPoints;
            if (pOldPoints != NULL)
                delete[] pOldPoints;
            pPathfind->m_bReversePoints = FALSE;
            pPathfind->FlipStartEndPoints();
        }
        if (nResult == CSWSObject::ACTION_FAILED ||
            nResult == CSWSObject::ACTION_COMPLETE)
            pPathfind->m_bFullComplete = TRUE;
    }
    return nResult;
}
// PC 0x005049D0 GOG 0x004FCAB0 Xbox 0x001B3B70
BOOL CSWSModule::SaveModuleFAC()
{
    CExoString sFileName;
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CServerExoAppInternal* pInternal = pExoApp->m_pcExoAppInternal;
    CFactionManager* pFactionManager = pInternal->m_pFactionManager;
    CResGFF* pGFF = new CResGFF;
#ifdef _XBOX
    CResStruct* pStruct = new CResStruct();
#else
    CResStruct* pStruct = new CResStruct;
#endif
    CResList cList;
    BOOL bSuccess = pGFF->CreateGFFFile(pStruct, "FAC ", "V2.0");

    if (bSuccess == TRUE)
    {
        pGFF->AddList(&cList, pStruct, "FactionList");
        pFactionManager->SaveFactions(pGFF, &cList);
        pGFF->AddList(&cList, pStruct, "RepList");
        pFactionManager->SaveReputations(pGFF, &cList);
        sFileName = "GAMEINPROGRESS:REPUTE";
        pGFF->WriteGFFFile(sFileName.CStr(), RESTYPE_FAC);
        delete pGFF;
    }
    else
    {
        delete pGFF;
    }
    delete pStruct;
    return bSuccess;
}
// PC 0x00504B80 GOG 0x004FCC60 Xbox 0x001B3CD0
BOOL CSWSModule::SaveModuleInProgress()
{
    CExoString sName;
    CExoString sAreaName;
    CExoString sGitName;

    if (m_pOutFile == NULL)
    {
        return FALSE;
    }
    sAreaName = "tmparea";
    sGitName = "tmpgit";
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    CSWSArea* pArea = pExoApp->GetAreaByGameObjectID(m_oidArea);
    sName = sGitName;
    pArea->SaveGIT(m_pOutFile, sName, *m_plstPlayers);
    CSWReentrantServerStats* pStats = g_pAppManager->m_pReentrantServerStats;
    pStats->m_nProgress = 1;
    CSWReentrantServerStats* pStatsNow = g_pAppManager->m_pReentrantServerStats;
    unsigned long nProgress = pStatsNow->m_nProgressTotal;
    pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetSWSMessage()->SendServerToPlayerLoadBar_UpdateStallEvent(
        1, nProgress);
    return TRUE;
}
// PC 0x00504CE0 GOG 0x004FCDC0 Xbox 0x001B3DD0
void CSWSModule::SavePrimaryPlayerInfo(CSWSCreature* pCreature,
                                      const CExoString& sPath)
{
#ifdef _XBOX
    CSWSPlayer* pPlayer = g_pAppManager->m_pServerExoApp->
        GetClientObjectByObjectId(pCreature->GetId());
#else
    CSWSPlayer* pPlayer = g_pAppManager->m_pServerExoApp->
        GetClientObjectByObjectId(pCreature->m_nId);
#endif
    CResGFF* pGFF = new CResGFF;
#ifdef _XBOX
    CResStruct* pStruct = new CResStruct();
#else
    CResStruct* pStruct = new CResStruct;
#endif
    BOOL bSuccess = pGFF->CreateGFFFile(pStruct, "BIC ", "V2.0");

    if (bSuccess)
    {
        CExoString sFileName;

        pGFF->WriteFieldCExoString(pStruct, pPlayer->GetPlayerName(),
                                  "Mod_CommntyName");
        BOOL bIsPrimaryPlayer = pPlayer->m_bIsAllowedToSave;
        pGFF->WriteFieldBYTE(pStruct, bIsPrimaryPlayer,
                             "Mod_IsPrimaryPlr");
        unsigned long oidPlayer = pCreature->m_nId;
        pGFF->WriteFieldDWORD(pStruct, oidPlayer, "ObjectId");
        pCreature->SaveCreature(pGFF, pStruct);
        sFileName = sPath + "\\" + "Player";
        pGFF->WriteGFFFile(sFileName, RESTYPE_BIC);
    }
    delete pGFF;
}
// PC 0x00504F10 GOG 0x004FCFF0 Xbox 0x001B3F80
void CSWSModule::SetIntraAreaGoal(CPathfindInformation* pPathfind)
{
    if (pPathfind->m_nAreaPathLength > 1)
    {
        pPathfind->m_fTempPointEndX = pPathfind->m_fNewPointEndX;
        pPathfind->m_fTempPointEndY = pPathfind->m_fNewPointEndY;
        pPathfind->m_fTempPointEndZ = pPathfind->m_fNewPointEndZ;
        pPathfind->m_oidTempPointEndArea = pPathfind->m_oidNewPointEndArea;
        pPathfind->m_fTempPointTolerance = pPathfind->m_fPointTolerance;

        CGameObject* pObject;
        int* pTransitions = pPathfind->m_pAreaPathCost;
        CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
        if (pExoApp->GetObjectArray()->GetGameObject(
                pTransitions[0], &pObject) ==
            CGameObjectArray::SUCCESS)
        {
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
            {
                CSWSTrigger* pTrigger = pObject->AsSWSTrigger();
                Vector vStart(pPathfind->m_fNewPointStartX, pPathfind->m_fNewPointStartY,
                            pPathfind->m_fNewPointStartZ);
                Vector vGoal;
                if (pTrigger->GetClosestPointWithinTrigger(
                        vStart, &vGoal) == 1)
                {
                    pPathfind->m_fNewPointEndX = vGoal.m_fX;
                    pPathfind->m_fNewPointEndY = vGoal.m_fY;
                    pPathfind->m_fNewPointEndZ = vGoal.m_fZ;
                    pPathfind->m_fPointTolerance = 0.0f;
                    pPathfind->ComputeStepTolerance();
                    pPathfind->m_oidNewPointEndArea = pPathfind->m_oidNewPointStartArea;
                    pPathfind->m_oidMovingTo = pTrigger->GetId();
                }
            }
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
            {
                CSWSDoor* pDoor = pObject->AsSWSDoor();
                Vector vGoal = pDoor->GetNearestActionPoint(
                    Vector(pPathfind->m_fNewPointStartX, pPathfind->m_fNewPointStartY,
                           pPathfind->m_fNewPointStartZ), 1);
                pPathfind->m_fNewPointEndX = vGoal.m_fX;
                pPathfind->m_fNewPointEndY = vGoal.m_fY;
                pPathfind->m_fNewPointEndZ = vGoal.m_fZ;
                pPathfind->m_fPointTolerance = pPathfind->m_fPersonalSpace +
                    NWSMODULE_DOOR_GOAL_DISTANCE_MARGIN;
                pPathfind->ComputeStepTolerance();
                pPathfind->m_oidNewPointEndArea = pPathfind->m_oidNewPointStartArea;
                pPathfind->m_oidMovingTo = pDoor->GetId();
            }
        }
    }
}
// PC 0x00506780 GOG 0x004FE810 Xbox 0x001B5660
BOOL CSWSModule::InterAreaDFS(int nArea, int nDepth,
                            CPathfindInformation* pPathfind)
{
    if (pPathfind->m_pAreaPath[nArea] == pPathfind->m_oidNewPointEndArea)
    {
        pPathfind->m_nAreaPathLength = nArea + 1;
        return TRUE;
    }
    if (nArea >= nDepth)
    {
        return FALSE;
    }
    for (int nLevel = 0; nLevel < nArea; nLevel++)
    {
        if (pPathfind->m_pAreaPath[nArea] == pPathfind->m_oidNewPointEndArea)
        {
            return FALSE;
        }
    }
    unsigned long* pSuccessors = NULL;
    int nCount = GenerateInterAreaDFSSuccessors(nArea, pPathfind, &pSuccessors);
    CGameObjectArray* pArray = g_pAppManager->m_pServerExoApp->GetObjectArray();
    for (int i = 0; i < nCount; i++)
    {
        pPathfind->m_pAreaPathCost[nArea] = pSuccessors[i];
        CGameObject* pObject;
        if (pArray->GetGameObject(pSuccessors[i], &pObject) ==
            CGameObjectArray::SUCCESS)
        {
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
            {
                CSWSTrigger* pTrigger = pObject->AsSWSTrigger();
                if (pTrigger->m_nTriggerType != 0)
                {
                    if (pArray->GetGameObject(pTrigger->GetTargetArea(), &pObject) ==
                        CGameObjectArray::SUCCESS)
                    {
                        CSWSArea* pArea = pObject->AsSWSArea();
                        if (pArea != NULL)
                        {
                            pPathfind->m_pAreaPath[nArea + 1] = pArea->GetId();
                            if (InterAreaDFS(nArea + 1, nDepth, pPathfind) == 1)
                            {
                                if (pSuccessors != NULL)
                                    delete[] pSuccessors;
                                return TRUE;
                            }
                        }
                    }
                }
            }
            else if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
            {
                CSWSDoor* pDoor = pObject->AsSWSDoor();
                if (pDoor != NULL && pDoor->GetIsLinked())
                {
                    CSWSObject* pLinkedObject = pDoor->GetLinkedObject();
                    if (pLinkedObject != NULL)
                    {
                        CSWSArea* pArea = pLinkedObject->GetArea();
                        if (pArea != NULL)
                        {
                            pPathfind->m_pAreaPath[nArea + 1] = pArea->GetId();
                            if (InterAreaDFS(nArea + 1, nDepth, pPathfind) == 1)
                            {
                                if (pSuccessors != NULL)
                                    delete[] pSuccessors;
                                return TRUE;
                            }
                        }
                    }
                }
            }
        }
    }
    if (pSuccessors != NULL)
        delete[] pSuccessors;
    return FALSE;
}
// PC 0x00506990 GOG 0x004FEA20 Xbox 0x001B5870
unsigned long CSWSModule::LoadModuleInProgress(int nAreasLoaded, int nAreasToLoad)
{
    CSWSArea* pArea;
    unsigned long oidArea;

    if (m_bIsSaveGame)
    {
        oidArea = m_oidArea;
    }
    if (m_bIsSaveGame)
    {
        pArea = new CSWSArea(m_cAreaResRef, 0, oidArea);
    }
    else
    {
        pArea = new CSWSArea(m_cAreaResRef, 0, OBJECT_INVALID);
    }
    if (pArea == NULL)
    {
        m_pRes->Release();
        RemoveModuleResources(m_sModuleResourceName);
        return 3;
    }
    if (!pArea->LoadArea(m_bIsSaveGame))
    {
        m_pRes->Release();
        RemoveModuleResources(m_sModuleResourceName);
        delete pArea;
        return 4;
    }
    if (!m_bIsSaveGame)
    {
        m_oidArea = pArea->m_nId;
    }
    g_pAppManager->m_pReentrantServerStats->m_nProgress = nAreasLoaded + 1;
    g_pAppManager->m_pServerExoApp->GetSWSMessage()
        ->SendServerToPlayerLoadBar_UpdateStallEvent(nAreasLoaded + 1, -1);
    return 0;
}
// PC 0x00506AF0 GOG 0x004FEB80 Xbox 0x001B5960
unsigned long CSWSModule::LoadModuleFinish()
{
    CResStruct cTopLevelStruct;

    m_pRes->GetTopLevelStruct(&cTopLevelStruct);
    CSWReentrantServerStats* pStats = g_pAppManager->m_pReentrantServerStats;
    int nProgress = pStats->m_nProgressTotal;
    pStats->m_nProgress = nProgress;
    CServerExoApp* pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetSWSMessage()->SendServerToPlayerLoadBar_UpdateStallEvent(
        nProgress, -1);
    PostProcess();

    CScriptEvent* pEvent = new CScriptEvent;

    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_MODULE_LOAD;
    pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetServerAIMaster()->AddEventDeltaTime(
        0, 0, m_nId, m_nId, CServerAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    g_pAppManager->m_pServerExoApp->GetServerAIMaster()->
        LoadReputationAdjustments();
    m_pRes->Release();
    m_bModuleLoadFinished = TRUE;
    if (g_nSetMovieFrameRate != 0)
    {
        SetFramesPerSecond("30");
        displayFPS = (float)g_nSetMovieFrameRate;
        g_bEnableAurPostString = FALSE;
    }
    return 0;
}

// Dead code: not in the PC executable
void CSWSModule::PostProcess()
{
}
// PC 0x00506C00 GOG 0x004FEC90 Xbox 0x001B5A40
BOOL CSWSModule::SaveStatic(CERFFile* pERFFile, const CExoString& sFileType,
                            unsigned short nResType, BOOL bIsGFF)
{
    int bCreated = FALSE;
    BOOL bSuccess = TRUE;
    CRes* pModule = g_pExoResMan->GetResObject("Module", RESTYPE_IFO);
    CExoStringList* pResources = g_pExoResMan->GetResOfType(nResType, pModule);

    if (pResources != NULL)
    {
        for (int nResource = 0; nResource < pResources->GetCount(); nResource++)
        {
            CExoString* pName = pResources->GetString(nResource);
            CRes* pRes = g_pExoResMan->GetResObject(
                (char*)pName->CStr(), nResType);

            if (pRes == NULL)
            {
                if (bIsGFF)
                {
                    CResGFF* pGFF = new CResGFF;
                    pRes = pGFF;
                    const char* szFileType = sFileType.CStr();
                    strncpy(pGFF->m_szFileType, szFileType, 4);
                }
                else
                {
                    pRes = new CRes;
                }
                g_pExoResMan->SetResObject((char*)pName->CStr(), nResType, pRes);
                bCreated = TRUE;
            }

            if (pRes != NULL)
            {
                if (pRes->Demand() != NULL)
                {
                    pERFFile->WriteResource((char*)pName->CStr(), nResType,
                                            pRes, bIsGFF, (void*)-1);
                    pRes->Release();
                }
                else
                {
                    bSuccess = FALSE;
                }
                g_pExoResMan->ReleaseResObject(pRes);
            }
            else
            {
                bSuccess = FALSE;
            }

            if (bCreated)
            {
                bCreated = FALSE;
                delete pRes;
            }
        }
    }
    g_pExoResMan->ReleaseResObject(pModule);
    delete pResources;
    return bSuccess;
}
// PC 0x00507E20 GOG 0x004FFED0 Xbox 0x001B6810
BOOL CSWSModule::AIUpdate()
{
    unsigned long nDiffDay;
    unsigned long nDiffTime;
    unsigned long nTime;
    unsigned long nDay;
    CServerExoApp* pExoApp;

    pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetWorldTimer()->SubtractWorldTimes(
        nDay, nTime, m_nLastHeartbeatScriptCalendarDay, m_nLastHeartbeatScriptTimeOfDay, &nDiffDay, &nDiffTime);
    if (nDiffTime >= 6000)
    {
        if (m_nLastHeartbeatScriptTimeOfDay != 0)
        {
            g_pVirtualMachine->RunScript(&m_sScripts[SCRIPT_HEARTBEAT], m_nId, 1);
        }
        m_nLastHeartbeatScriptCalendarDay = nDay;
        m_nLastHeartbeatScriptTimeOfDay = nTime;
        return TRUE;
    }
    pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetWorldTimer()->SubtractWorldTimes(nDay, nTime, m_nLastUpdateCalendarDay,
                                                 m_nLastUpdateTimeOfDay, &nDiffDay,
                                                 &nDiffTime);
    UpdateTime(nDay, nTime, nDiffTime);
    m_nLastUpdateCalendarDay = nDay;
    m_nLastUpdateTimeOfDay = nTime;
    if (g_pAppManager->m_pServerExoApp->GetActivePauseState() == 1)
    {
        TimeStopSanityCheck();
    }
    return FALSE;
}
// PC 0x00507F50 GOG 0x00500000 Xbox 0x001B6940
int CSWSModule::DoUpdate()
{
    CServerExoApp* pExoApp;
    CSWSArea* pArea;

    if (m_bAIUpdate != FALSE)
    {
        m_bAIUpdate = FALSE;
        return AIUpdate();
    }

    pExoApp = g_pAppManager->m_pServerExoApp;
    pArea = pExoApp->GetAreaByGameObjectID(m_oidArea);
    if (pArea != NULL)
    {
        pArea->AIUpdate();
    }
    m_bAIUpdate = TRUE;
}
// PC 0x00507F90 GOG 0x00500040 Xbox 0x001B6980
unsigned long CSWSModule::GetWaypoint(const CExoString& sTag)
{
    return FindObjectByTagTypeOrdinal(sTag, CGameObject::OBJECT_TYPE_WAYPOINT,
                                      0);
}
// PC 0x00507FB0 GOG 0x00500060 Xbox 0x001B69A0
unsigned long CSWSModule::PlotInterAreaPath(CPathfindInformation* pPathfind,
                                  unsigned long nFlags)
{
    int nResult;
    int nCount;
    unsigned long* pNewList;
    int* pStart;
    int i;

    if (pPathfind->m_oidNewPointEndArea == pPathfind->m_oidNewPointStartArea)
    {
        if (pPathfind->m_pAreaPath == NULL)
        {
            pPathfind->m_bAreaPathFound = TRUE;
            pPathfind->m_nAreaPathLength = 1;
            pStart = new int[1];
            pStart[0] = pPathfind->m_oidNewPointEndArea;
            pPathfind->m_pAreaPath = pStart;
            pPathfind->m_pAreaPathCost = NULL;
        }
    }
    else
    {
        if (pPathfind->m_pAreaPath == NULL)
        {
            if (ComputeInterAreaPath(pPathfind) == 0)
            {
                return CSWSObject::ACTION_FAILED;
            }
        }
        else
        {
            pPathfind->FlipTempEndPoints();
        }
    }
    nResult = PlotPathInArea(pPathfind, nFlags);
    if (nResult == CSWSObject::ACTION_FAILED)
    {
        if (pPathfind->m_nAreaPathLength > 1)
        {
            nCount = pPathfind->m_nAreaListCount;
            pNewList = new unsigned long[nCount + 1];
            for (i = 0; i < nCount; i++)
            {
                pNewList[i] = pPathfind->m_pAreaList[i];
            }
            pNewList[nCount] = pPathfind->m_pAreaPathCost[0];
            pPathfind->m_nAreaListCount = nCount + 1;
            if (pPathfind->m_pAreaList != NULL)
            {
                delete[] pPathfind->m_pAreaList;
            }
            pPathfind->m_pAreaList = pNewList;
            pPathfind->ResetInterAreaPathSearchData();
            pPathfind->FlipTempEndPoints();
            if (ComputeInterAreaPath(pPathfind) == 0)
            {
                return CSWSObject::ACTION_FAILED;
            }
            nResult = CSWSObject::ACTION_IN_PROGRESS;
            pPathfind->FlipTempEndPoints();
            return nResult;
        }
    }
    else
    {
        if (pPathfind->m_nAreaPathLength > 1)
        {
            pPathfind->FlipTempEndPoints();
        }
    }
    return nResult;
}
// PC 0x00508100 GOG 0x005001B0 Xbox 0x001B6AF0
unsigned long CSWSModule::PlotPath(CPathfindInformation* pPathfind, unsigned long nFlags)
{
    int nResult;
    int nSavedField;
    unsigned long oidCreature;
    CSWSCreature* pCreature;

    if (pPathfind == NULL)
    {
        return CSWSObject::ACTION_FAILED;
    }
    if (pPathfind->m_bNewPoints == FALSE && pPathfind->m_bFullComplete == TRUE)
    {
        return CSWSObject::ACTION_COMPLETE;
    }
    if (pPathfind->m_bNewPoints == TRUE)
    {
        if (pPathfind->m_bAreaLegStarted == TRUE)
        {
            pPathfind->ResetInterTileSearchData();
            pPathfind->ResetGridSearchData();
            pPathfind->m_bAreaLegStarted = FALSE;
        }
        else
        {
            nSavedField = pPathfind->m_bReversePoints;
            pPathfind->ResetInterAreaSearchData();
            pPathfind->m_bReversePoints = nSavedField;
        }
        pPathfind->m_nPlotAttempts = 0;
        pPathfind->m_bFullComplete = FALSE;
        pPathfind->m_bNewPoints = FALSE;
    }
    g_pAppManager->m_pServerExoApp->GetServerAIMaster()->m_nLastEvent[0] = 1;
    nResult = PlotInterAreaPath(pPathfind, nFlags);
    if (RenderAi)
    {
        oidCreature = pPathfind->m_oidSelf;
        pCreature = g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
            oidCreature);
        if (nResult == CSWSObject::ACTION_COMPLETE)
        {
            pCreature->ComputeTotalWalkDistance();
            pCreature->ComputeTotalWalkDistance();
        }
    }
    return nResult;
}
// PC 0x00509800 GOG 0x005018B0 Xbox 0x001B80B0
void CSWSModule::SaveModuleStart(CExoString& sPath, CExoString& sName)
{
    m_bIsSaveGame = TRUE;
    CExoString sFileName = g_pExoBase->m_pcExoAliasList->ResolveFileName(
        sName, RESTYPE_RSV);
    DeleteFileA(sFileName.CStr());

    m_pOutFile = new CERFFile;
    EXOXBOXASSERT(m_pOutFile);
    m_plstPlayers = new CExoArrayList<unsigned long>(0);
    m_pOutFile->Create(sName);
    m_pOutFile->SetVersion("MOD V1.0");
    m_pOutFile->WriteHeader();
    m_pOutFile->WriteStringTable();
    m_nResourceCount = MODULE_SAVE_BASE_RESOURCES;
    m_pOutFile->SetNumEntries(MODULE_SAVE_BASE_RESOURCES);
    m_pResIFO = new CResGFF;
#ifdef _XBOX
    m_pERFStruct = new CResStruct();
#else
    m_pERFStruct = new CResStruct;
#endif
    if (m_pResIFO->CreateGFFFile(m_pERFStruct, "IFO ", "V2.0"))
    {
        SaveModuleIFOStart(m_pResIFO, m_pERFStruct);
        SaveModuleFAC();
    }
    else
    {
        delete m_pOutFile;
        m_pOutFile = NULL;
        delete m_pResIFO;
        m_pResIFO = NULL;
        delete m_pERFStruct;
        m_pERFStruct = NULL;
    }
}
inline BOOL IsModuleCustomToken(unsigned long nIndex)
{
    CTlkTable* pTlkTable = g_pTlkTable;
    unsigned long nToken = pTlkTable->m_pCustomTokens[nIndex].m_nToken;
    return nToken > CTlkTable::CUSTOMTOKEN_RESERVED_END;
}
// PC 0x005081E0 GOG 0x00500290 Xbox 0x001B6BD0
BOOL CSWSModule::SaveModuleIFOStart(CResGFF* pRes, CResStruct* pStruct)
{
    CExoLocString lsDefault;
    CResList cList;
    CResStruct cElement;
    CExoLinkedListNode* pPos;
    unsigned long nCalendarDay, nTimeOfDay;
    unsigned long nHour, nMinute, nSecond, nMillisecond;

    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    pRes->WriteFieldVOID(pStruct, m_pModuleInfo->m_aModuleID, 32, "Mod_ID");
    pRes->WriteFieldINT(pStruct, m_pModuleInfo->m_nCreatorID, "Mod_Creator_ID");
    pRes->WriteFieldDWORD(pStruct, m_pModuleInfo->m_nVersion, "Mod_Version");
    pRes->WriteFieldCExoLocString(pStruct, m_lsName, "Mod_Name");
    pRes->WriteFieldCExoLocString(pStruct, m_sDescription, "Mod_Description");
    pRes->WriteFieldBYTE(pStruct, m_bIsSaveGame, "Mod_IsSaveGame");
    pRes->WriteFieldBYTE(pStruct, m_bIsNWMFile, "Mod_IsNWMFile");
    if (m_bIsNWMFile)
        pRes->WriteFieldCExoString(pStruct, m_sNWMResName, "Mod_NWMResName");
    pRes->WriteFieldCExoString(pStruct, m_cHak.GetResRefStr(), "Mod_Hak");
    pRes->WriteFieldDWORD64(pStruct, CGameEffect::m_nNextID, "Mod_Effect_NxtId");
    unsigned long oidNext0 = pObjectArray->m_nNextCharArrayID[0];
    pRes->WriteFieldDWORD(pStruct, oidNext0, "Mod_NextCharId0");
    unsigned long oidNext1 = pObjectArray->m_nNextCharArrayID[1];
    pRes->WriteFieldDWORD(pStruct, oidNext1, "Mod_NextCharId1");
    unsigned long oidNext2 = pObjectArray->m_nNextObjectId[0];
    pRes->WriteFieldDWORD(pStruct, oidNext2, "Mod_NextObjId0");
    unsigned long oidNext3 = pObjectArray->m_nNextObjectId[1];
    pRes->WriteFieldDWORD(pStruct, oidNext3, "Mod_NextObjId1");
    pRes->WriteFieldCExoString(pStruct, m_sTag, "Mod_Tag");
    pRes->WriteFieldCResRef(pStruct, m_pEntryInfo->m_cEntryArea, "Mod_Entry_Area");
    pRes->WriteFieldFLOAT(pStruct, m_pEntryInfo->m_fEntryX, "Mod_Entry_X");
    pRes->WriteFieldFLOAT(pStruct, m_pEntryInfo->m_fEntryY, "Mod_Entry_Y");
    pRes->WriteFieldFLOAT(pStruct, m_pEntryInfo->m_fEntryZ, "Mod_Entry_Z");
    pRes->WriteFieldFLOAT(pStruct, m_pEntryInfo->m_fEntryDirX, "Mod_Entry_Dir_X");
    pRes->WriteFieldFLOAT(pStruct, m_pEntryInfo->m_fEntryDirY, "Mod_Entry_Dir_Y");
    pRes->WriteFieldBYTE(pStruct, m_nMinutesPerHour, "Mod_MinPerHour");
    pRes->WriteFieldBYTE(pStruct, m_nDawnHour, "Mod_DawnHour");
    pRes->WriteFieldBYTE(pStruct, m_nDuskHour, "Mod_DuskHour");
    CServerExoApp* pExoApp = g_pAppManager->GetServerExoApp();
    pExoApp->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    pExoApp = g_pAppManager->GetServerExoApp();
    pExoApp->GetWorldTimer()->ConvertFromTimeOfDay(
        nTimeOfDay, &nHour, &nMinute, &nSecond, &nMillisecond);
    pExoApp = g_pAppManager->GetServerExoApp();
    unsigned long nPauseDay =
        pExoApp->GetWorldTimer()->m_nPausedCalendarDay;
    pExoApp = g_pAppManager->GetServerExoApp();
    unsigned long nPauseTime =
        pExoApp->GetWorldTimer()->m_nPausedTimeOfDay;
    pRes->WriteFieldDWORD(pStruct, m_nYear, "Mod_StartYear");
    pRes->WriteFieldBYTE(pStruct, m_nMonth, "Mod_StartMonth");
    pRes->WriteFieldBYTE(pStruct, m_nDay, "Mod_StartDay");
    pRes->WriteFieldBYTE(pStruct, m_nCurrentHour, "Mod_StartHour");
    pRes->WriteFieldDWORD(pStruct, m_nTimeIntoTransition, "Mod_Transition");
    pRes->WriteFieldWORD(pStruct, nMinute, "Mod_StartMinute");
    pRes->WriteFieldWORD(pStruct, nSecond, "Mod_StartSecond");
    pRes->WriteFieldWORD(pStruct, nMillisecond, "Mod_StartMiliSec");
    pRes->WriteFieldDWORD(pStruct, nPauseDay, "Mod_PauseDay");
    pRes->WriteFieldDWORD(pStruct, nPauseTime, "Mod_PauseTime");
    pRes->WriteFieldBYTE(pStruct, m_nXPScale, "Mod_XPScale");
    SaveLimboCreatures(pRes, pStruct);

    pRes->AddList(&cList, pStruct, "Mod_Expan_List");
    pPos = m_lstModuleExpansion.GetHeadPos();
    while (pPos != NULL)
    {
        NWModuleExpansion_st* pExpansion = m_lstModuleExpansion.GetAtPos(pPos);
        pRes->AddListElement(&cElement, &cList, GFF_STRUCT_EXPANSION);
        pRes->WriteFieldCExoLocString(&cElement, pExpansion->m_lsExpansionName, "Expansion_Name");
        pRes->WriteFieldINT(&cElement, pExpansion->m_nExpansionID, "Expansion_ID");
        m_lstModuleExpansion.GetNext(pPos);
    }
    pRes->AddList(&cList, pStruct, "Mod_CutSceneList");
    pPos = m_lstModuleCutScene.GetHeadPos();
    while (pPos != NULL)
    {
        NWModuleCutScene_st* pCutScene = m_lstModuleCutScene.GetAtPos(pPos);
        pRes->AddListElement(&cElement, &cList, GFF_STRUCT_CUTSCENE);
        pRes->WriteFieldCResRef(&cElement, pCutScene->m_cCutSceneName, "CutScene_Name");
        pRes->WriteFieldDWORD(&cElement, pCutScene->m_nCutSceneID, "CutScene_ID");
        m_lstModuleCutScene.GetNext(pPos);
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_HEARTBEAT];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnHeartbeat");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_USER_DEFINED];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnUsrDefined");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_CLIENT_ENTER];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnClientEntr");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_CLIENT_LEAVE];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnClientLeav");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_ACTIVATE_ITEM];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnActvtItem");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_ACQUIRE_ITEM];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnAcquirItem");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_UNACQUIRE_ITEM];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnUnAqreItem");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_MODULE_LOAD];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnModLoad");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_MODULE_START];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnModStart");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_PLAYER_DEATH];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnPlrDeath");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_PLAYER_DYING];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnPlrDying");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_SPAWN_BUTTON_DOWN];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnSpawnBtnDn");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_PLAYER_REST];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnPlrRest");
    }
    {
        CExoString* psScript = &m_sScripts[SCRIPT_PLAYER_LEVEL_UP];
        CResRef cScript(*psScript);
        pRes->WriteFieldCResRef(pStruct, cScript, "Mod_OnPlrLvlUp");
    }
    pRes->AddList(&cList, pStruct, "Mod_Area_list");
    CResRef cArea = g_pAppManager->GetServerExoApp()->GetAreaByGameObjectID(
        m_oidArea)->GetResRef();
    pRes->AddListElement(&cElement, &cList, GFF_STRUCT_AREA);
    pRes->WriteFieldCResRef(&cElement, cArea, "Area_Name");
    pRes->WriteFieldDWORD(&cElement, m_oidArea, "ObjectId");
    CSWReentrantServerStats* pProgressStats = g_pAppManager->m_pReentrantServerStats;
    pProgressStats->m_nProgressTotal = 1;
    pRes->AddList(&cList, pStruct, "Mod_Tokens");
    for (unsigned long i = 0; i < g_pTlkTable->m_nCustomTokenCount; i++)
    {
        if (IsModuleCustomToken(i))
        {
            pRes->AddListElement(&cElement, &cList, GFF_STRUCT_TOKEN);
            unsigned long nToken = g_pTlkTable->m_pCustomTokens[i].m_nToken;
            pRes->WriteFieldDWORD(&cElement, nToken,
                                 "Mod_TokensNumber");
            pRes->WriteFieldCExoString(&cElement, g_pTlkTable->m_pCustomTokens[i].m_sValue,
                                      "Mod_TokensValue");
        }
    }
    m_ScriptVarTable.SaveVarTable(pRes, pStruct);
    m_lVarTable.SaveVarTable(pRes, pStruct);
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->SaveEventQueue(pRes, pStruct);
    return TRUE;
}
// PC 0x00506E30 GOG 0x004FEEC0 Xbox 0x001B5C30
void CSWSModule::SaveLimboCreatures(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cList;
    CResStruct cCreatureStruct;
    CGameObject* pObject;
    CGameObjectArray* pArray = g_pAppManager->m_pServerExoApp->GetObjectArray();

    pRes->AddList(&cList, pStruct, "Creature List");
    for (int i = 0; i < m_aGameObjectsLimbo.num; i++)
    {
        if (pArray->GetGameObject(m_aGameObjectsLimbo[i], &pObject) ==
            CGameObjectArray::SUCCESS)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            EXOXBOXASSERT(pCreature);

            pRes->AddListElement(&cCreatureStruct, &cList, GFF_STRUCT_LIMBO_CREATURE);
            pRes->WriteFieldDWORD(&cCreatureStruct, pCreature->m_nId,
                                  "ObjectId");
            pCreature->SaveCreature(pRes, &cCreatureStruct);
        }
    }
}
// PC 0x00509A30 GOG 0x00501AE0 Xbox 0x001B82A0
BOOL CSWSModule::SaveModuleIFOFinish(CResGFF* pRes, CResStruct* pStruct,
                                     CERFFile* pERFFile, CExoString& sPath,
                                     CExoArrayList<unsigned long>& lstPlayers)
{
    CExoString sFileName;
    CExoString sDirectory;
    CExoString sResRef;

    SavePlayers(pRes, pStruct, sPath, lstPlayers);
    pERFFile->WriteResource("Module", RESTYPE_IFO, pRes, 1, (void*)-1);
    delete pRes;
    delete pStruct;
    return TRUE;
}
// PC 0x00508A00 GOG 0x00500AB0 Xbox 0x001B73A0
BOOL CSWSModule::SavePlayers(CResGFF* pRes, CResStruct* pStruct,
                             const CExoString& sPath,
                             CExoArrayList<unsigned long>& lstPlayers)
{
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CExoArrayList<unsigned long> lstSavedPlayers;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CResList cPlayerList;
    CResStruct cPlayerStruct;
    CGameObject* pObject;
    int nPlayer;

    pRes->AddList(&cPlayerList, pStruct, "Mod_PlayerList");
    int nNumPlayers = lstPlayers.num;
    for (int i = 0; i < nNumPlayers; i++)
    {
        if (pObjectArray->GetGameObject(lstPlayers[i], &pObject) ==
            CGameObjectArray::SUCCESS)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            EXOXBOXASSERT(pCreature);
            CSWSPlayer* pPlayer = pServer->GetClientObjectByObjectId(
                pCreature->GetId());
            if (pPlayer == NULL)
            {
                pPlayer = pServer->GetClientObjectByObjectId(
                    pServer->ClientToServerObjectId(g_pAppManager->
                        GetClientExoApp()->GetSWParty()->GetCharacter(0)->GetId()));
            }
            if (pPlayer != NULL)
            {
                pPlayer->SaveServerCharacter();
                nPlayer = GetPlayerIndexInPlayerList(pPlayer);
                if (nPlayer != -1)
                    lstSavedPlayers.Add(nPlayer);
                pRes->AddListElement(&cPlayerStruct, &cPlayerList,
                                     GFF_STRUCT_PLAYER);
                pRes->WriteFieldCExoString(&cPlayerStruct,
                    pPlayer->GetPlayerName(), "Mod_CommntyName");
                BOOL bIsPrimaryPlayer = pPlayer->m_bIsAllowedToSave;
                pRes->WriteFieldBYTE(&cPlayerStruct,
                    bIsPrimaryPlayer, "Mod_IsPrimaryPlr");
                pRes->WriteFieldCExoLocString(&cPlayerStruct,
                    pCreature->GetStats()->m_lsFirstName, "Mod_FirstName");
                pRes->WriteFieldCExoLocString(&cPlayerStruct,
                    pCreature->GetStats()->m_lsLastName, "Mod_LastName");
                pRes->WriteFieldDWORD(&cPlayerStruct,
                    pCreature->GetId(), "ObjectId");
                pCreature->SaveCreature(pRes, &cPlayerStruct);
            }
            else
            {
                pCreature->DumpToLog();
            }
        }
        nNumPlayers = lstPlayers.num;
    }

    CResGFF* pModule;
    pModule = (CResGFF*)g_pExoResMan->GetResObject("Module", RESTYPE_IFO);
    CExoString sPlayerName;
    CResStruct cModuleStruct;
    CResList cOldPlayerList;
    CResStruct cOldPlayerStruct;
    BOOL bSuccess;
    if (pModule == NULL)
        return FALSE;
    pModule->Demand();
    pModule->GetTopLevelStruct(&cModuleStruct);
    if (NWSMODULE_DEBUG)
    {
        if (!pModule->GetList(&cOldPlayerList, &cModuleStruct, "Mod_PlayerList"))
        {
            pModule->Release();
            g_pExoResMan->ReleaseResObject(pModule);
            return FALSE;
        }
        for (nPlayer = 0; nPlayer < m_lstPlayers.Count(); nPlayer++)
        {
            BOOL bSaved = FALSE;
            for (int nSaved = 0; nSaved < lstSavedPlayers.num; nSaved++)
            {
                if (lstSavedPlayers[nSaved] == nPlayer)
                {
                    bSaved = TRUE;
                    break;
                }
            }
            if (!bSaved)
            {
                if (!pModule->GetListElement(&cOldPlayerStruct, &cOldPlayerList, nPlayer))
                {
                    g_pExoResMan->ReleaseResObject(pModule);
                    return FALSE;
                }
                unsigned long oidPlayer = pModule->ReadFieldDWORD(&cOldPlayerStruct,
                    "ObjectId", bSuccess, OBJECT_INVALID);
                sPlayerName = pModule->ReadFieldCExoString(&cOldPlayerStruct,
                    "Mod_CommntyName", bSuccess, -1);
                if (!lstPlayers.Contains(oidPlayer) && oidPlayer != OBJECT_INVALID)
                {
                    CSWSPlayer* pPlayer = new CSWSPlayer(oidPlayer);
                    pPlayer->LoadCharacterFromIFO(nPlayer, 1, 0);
                    CSWSCreature* pCreature = (CSWSCreature*)pPlayer->GetGameObject();
                    pRes->AddListElement(&cPlayerStruct, &cPlayerList, GFF_STRUCT_PLAYER);
                    pRes->WriteFieldCExoString(&cPlayerStruct, sPlayerName, "Mod_CommntyName");
                    BOOL bIsPrimaryPlayer = pPlayer->m_bIsAllowedToSave;
                    pRes->WriteFieldBYTE(&cPlayerStruct,
                        bIsPrimaryPlayer, "Mod_IsPrimaryPlr");
                    pRes->WriteFieldCExoLocString(&cPlayerStruct,
                        pCreature->GetStats()->m_lsFirstName, "Mod_FirstName");
                    pRes->WriteFieldCExoLocString(&cPlayerStruct,
                        pCreature->GetStats()->m_lsLastName, "Mod_LastName");
                    pRes->WriteFieldDWORD(&cPlayerStruct, pCreature->GetId(), "ObjectId");
                    pCreature->SaveCreature(pRes, &cPlayerStruct);
                    pCreature->RemoveFromArea(0);
                    delete pPlayer;
                }
            }
        }
    }
    pModule->Release();
    g_pExoResMan->ReleaseResObject(pModule);
    return FALSE;
}
// PC 0x00506EF0 GOG 0x004FEF80 Xbox 0x001B5CF0
unsigned long CSWSModule::GetPlayerIndexInPlayerList(CSWSPlayer* pPlayer)
{
    int nIndex = 0;
    CExoLinkedListNode* pNode = m_lstPlayers.GetHeadPos();

    while (pNode != NULL)
    {
        NWPlayerListItem_st* pListItem =
            (NWPlayerListItem_st*)m_lstPlayers.GetAtPos(pNode);

        if (pListItem->m_sPlayerName == pPlayer->GetPlayerName())
        {
            CSWSCreature* pCreature =
                g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                    pPlayer->m_oidPCObject);

            CSWSCreatureStats* pStats = pCreature->m_pStats;
            if (pListItem->m_lsFirstName == pStats->m_lsFirstName)
            {
                pStats = pCreature->m_pStats;
                if (pListItem->m_lsLastName == pStats->m_lsLastName)
                    return nIndex;
            }
        }
        m_lstPlayers.GetNext(pNode);
        nIndex++;
    }
    return -1;
}
// PC 0x00507010 GOG 0x004FF0A0 Xbox 0x001B5DD0
unsigned long CSWSModule::GetPrimaryPlayerIndex()
{
    int nPrimaryPlayerIndex = -1;
    int nIndex = 0;
    CExoLinkedListNode* pNode = m_lstPlayers.GetHeadPos();

    if (pNode != NULL)
    {
        do
        {
            NWPlayerListItem_st* pPlayer =
                (NWPlayerListItem_st*)m_lstPlayers.GetAtPos(pNode);

            if (pPlayer->m_bIsPrimaryPlayer == 1)
            {
                nPrimaryPlayerIndex = nIndex;
                break;
            }
            m_lstPlayers.GetNext(pNode);
            nIndex++;
        } while (pNode != NULL);
    }
    return nPrimaryPlayerIndex;
}
#include "nwsmoduleinl.h"
// PC 0x00508CB0 GOG 0x00500D60 Xbox 0x001B7620
BOOL CSWSModule::AddObjectToLookupTable(const CExoString& sTag,
                                        unsigned long oidObject)
{
    CExoString sTagCopy = sTag;
    int nIndex = FindTagPositionInTable((char*)sTagCopy.CStr());
    CSWSTagNode cNode;

    cNode.m_oidObject = oidObject;
    strcpy(cNode.m_sTag, sTagCopy.CStr());
    for (; nIndex < m_aTagLookupTable.num; nIndex++)
    {
        if (!(sTag == m_aTagLookupTable[nIndex].m_sTag))
        {
            break;
        }
    }
    m_aTagLookupTable.Insert(cNode, nIndex);
    return TRUE;
}
// PC 0x005070E0 GOG 0x004FF170 Xbox 0x001B5E30
int CSWSModule::FindTagPositionInTable(char* sTag)
{
    int nLow = 0;
    int nHigh = m_aTagLookupTable.num - 1;

    while (nLow < nHigh || nLow == m_aTagLookupTable.num - 1)
    {
        int nMiddle = (nHigh + nLow) >> 1;

        if (strcmp(m_aTagLookupTable[nMiddle].m_sTag, sTag) >= 0)
        {
            if (nMiddle == nHigh)
                return nMiddle;
            nHigh = nMiddle;
        }
        else
        {
            nLow = nMiddle + 1;
        }
    }
    return nLow;
}
// PC 0x00507170 GOG 0x004FF200 Xbox 0x001B5EC0
BOOL CSWSModule::RemoveObjectFromLookupTable(const CExoString& sTag,
                                             unsigned long oidObject)
{
    CExoString sTagCopy = sTag;
    int nIndex = FindTagPositionInTable((char*)sTagCopy.CStr());

    while (nIndex < m_aTagLookupTable.num &&
           m_aTagLookupTable[nIndex].m_oidObject != oidObject)
    {
        nIndex++;
    }
    if (nIndex < m_aTagLookupTable.num &&
        sTagCopy == m_aTagLookupTable[nIndex].m_sTag)
    {
        m_aTagLookupTable.DelIndex(nIndex);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00507260 GOG 0x004FF2F0 Xbox 0x001B5F70
unsigned long CSWSModule::FindObjectByTagOrdinal(const CExoString& sTag,
                                                 unsigned long nNth)
{
    CExoString sTagCopy = sTag;
    int nIndex = nNth + FindTagPositionInTable((char*)sTagCopy.CStr());

    if (nIndex < m_aTagLookupTable.num &&
        sTagCopy == m_aTagLookupTable[nIndex].m_sTag)
    {
        return m_aTagLookupTable[nIndex].m_oidObject;
    }
    return OBJECT_INVALID;
}

// PC 0x00507330 GOG 0x004FF3C0 Xbox 0x001B6000
unsigned long CSWSModule::FindObjectByTagTypeOrdinal(const CExoString& sTag,
                                                     int nObjectType,
                                                     unsigned long nNth)
{
    CGameObject* pObject;
    CExoString sTagLower = sTag.LowerCase();
    CGameObjectArray* pArray = NULL;
    int nIndex = FindTagPositionInTable((char*)sTagLower.CStr());
    unsigned long nSkip = nNth;

    for (; nIndex < m_aTagLookupTable.num &&
           sTagLower == m_aTagLookupTable[nIndex].m_sTag;
         nIndex++)
    {
        if (pArray == NULL)
        {
            pArray = g_pAppManager->m_pServerExoApp->GetObjectArray();
        }
        if (pArray->GetGameObject(m_aTagLookupTable[nIndex].m_oidObject,
                                  &pObject) == CGameObjectArray::SUCCESS &&
            nObjectType == pObject->m_nObjectType)
        {
            if (nSkip == 0)
            {
                return m_aTagLookupTable[nIndex].m_oidObject;
            }
            nSkip--;
        }
    }
    return OBJECT_INVALID;
}
// PC 0x00507450 GOG 0x004FF4E0 Xbox 0x001B60F0
unsigned long CSWSModule::GetWorldJournalIndexUnique()
{
    int nEntryCount = m_lstWorldJournal.num;
    int nEntry = 0;
    int nIndex = 1;

    if (nEntryCount > 0)
    {
        do
        {
            if (m_lstWorldJournal[nEntry].m_bStringRef == 0 &&
                m_lstWorldJournal[nEntry].m_nIndex == nIndex)
            {
                ++nIndex;
                nEntry = -1;
            }
            ++nEntry;
        } while (nEntry < nEntryCount);
    }
    return nIndex;
}
// PC 0x00507490 GOG 0x004FF520 Xbox 0x001B6130
void CSWSModule::UpdateTime(unsigned long nDay, unsigned long nTime,
                           unsigned long nDeltaTime)
{
    unsigned long nYear;
    unsigned long nMonth;
    unsigned long nDayOfMonth;
    unsigned long nHour;
    unsigned long nMinute;
    unsigned long nSecond;
    unsigned long nMillisecond;
    unsigned char nPeriod;
    unsigned char nUpdateMask;
    CServerExoApp* pExoApp;

    pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetWorldTimer()->ConvertFromCalendarDay(
        nDay, &nYear, &nMonth, &nDayOfMonth);
    pExoApp = g_pAppManager->m_pServerExoApp;
    pExoApp->GetWorldTimer()->ConvertFromTimeOfDay(
        nTime, &nHour, &nMinute, &nSecond, &nMillisecond);

    if (m_nDawnHour == m_nDuskHour)
        nPeriod = TIME_DAY;
    else if (nHour == m_nDawnHour)
        nPeriod = TIME_DAWN;
    else if (nHour == m_nDuskHour)
        nPeriod = TIME_DUSK;
    else if (m_nDawnHour < m_nDuskHour)
    {
        if (nHour < m_nDawnHour || nHour > m_nDuskHour)
            nPeriod = TIME_NIGHT;
        else
            nPeriod = TIME_DAY;
    }
    else
    {
        if (nHour < m_nDuskHour || nHour > m_nDawnHour)
            nPeriod = TIME_DAY;
        else
            nPeriod = TIME_NIGHT;
    }

    if (m_nTimeDawnDusk == TIME_DAWN || m_nTimeDawnDusk == TIME_DUSK)
        m_nTimeIntoTransition += nDeltaTime;
    else
        m_nTimeIntoTransition = 0;

    nUpdateMask = 0;
    if (m_nTimeDawnDusk != nPeriod)
    {
        nUpdateMask |= TIME_UPDATE_PERIOD;
        m_nTimeDawnDusk = nPeriod;
    }
    if (m_nCurrentHour != nHour)
    {
        nUpdateMask |= TIME_UPDATE_HOUR;
        m_nCurrentHour = nHour;
    }
    if (m_nDay != nDayOfMonth)
    {
        nUpdateMask |= TIME_UPDATE_DAY;
        m_nDay = nDayOfMonth;
    }
    if (m_nMonth != nMonth)
    {
        nUpdateMask |= TIME_UPDATE_MONTH;
        m_nMonth = nMonth;
    }
    if (m_nYear != nYear)
    {
        nUpdateMask |= TIME_UPDATE_YEAR;
        m_nYear = nYear;
    }

    if (nUpdateMask != 0)
    {
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->m_pServerExoApp->GetPlayerList();
        CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
        while (pNode != NULL)
        {
            CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pNode);
            if (pPlayer != NULL)
            {
                pExoApp = g_pAppManager->m_pServerExoApp;
                pExoApp->GetSWSMessage()->
                    SendServerToPlayerModuleUpdate_Time(pPlayer, nUpdateMask,
                        nYear, nMonth, nDayOfMonth, nHour, m_nTimeDawnDusk,
                        m_nTimeIntoTransition);
            }
            pPlayerList->GetNext(pNode);
        }
    }
}
// PC 0x00507670 GOG 0x004FF700 Xbox 0x001B6310
void CSWSModule::RemoveObjectFromLimbo(unsigned long oidObject)
{
    for (int nIndex = m_aGameObjectsLimbo.num - 1; nIndex >= 0; nIndex--)
    {
        if (oidObject == m_aGameObjectsLimbo[nIndex])
        {
            m_aGameObjectsLimbo.DelIndex(nIndex);
            return;
        }
    }
}
// PC 0x005076D0 GOG 0x004FF760 Xbox 0x001B6370
BOOL CSWSModule::IsObjectInLimbo(unsigned long oidObject)
{
    for (int nIndex = m_aGameObjectsLimbo.num - 1; nIndex >= 0; nIndex--)
    {
        if (oidObject == m_aGameObjectsLimbo[nIndex])
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CSWSModule::CleanUpLimboList()
{
    CGameObject* pObject;

    for (int nIndex = m_aGameObjectsLimbo.num - 1; nIndex >= 0; nIndex--)
    {
        if (g_pAppManager->m_pServerExoApp->GetObjectArray()->GetGameObject(
                m_aGameObjectsLimbo[nIndex], &pObject) == CGameObjectArray::SUCCESS)
        {
            CSWSObject* pSWSObject = pObject->AsSWSObject();
            if (pSWSObject != NULL && pSWSObject->GetArea() != NULL)
            {
                m_aGameObjectsLimbo.DelIndex(nIndex);
            }
        }
    }
}
// PC 0x00508DA0 GOG 0x00500E50 Xbox 0x001B76E0
void CSWSModule::AddWorldJournalEntry(int nIndex, const CExoString& sText,
                                     const CExoString& sTag,
                                     unsigned long nCalendarDay,
                                     unsigned long nTimeOfDay)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    CExoLinkedListNode* pNext;
    CWorldJournalEntry entry;
    entry.m_nIndex = nIndex;
    entry.m_sText = sText;
    entry.m_sTag = sTag;
    entry.m_nCalendarDay = nCalendarDay;
    entry.m_nTimeOfDay = nTimeOfDay;
    entry.m_bStringRef = 0;
    m_lstWorldJournal.Add(entry);

    if (pMessage != NULL)
    {
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->m_pServerExoApp->GetPlayerList();

        if (pPlayerList != NULL)
        {
            CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
            pNext = pNode;

            if (pNode != NULL)
            {
                do
                {
                    CSWSPlayer* pPlayer =
                        (CSWSPlayer*)pPlayerList->GetAtPos(pNext);

                    if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                    {
                        pMessage->SendServerToPlayerJournalAddWorld(
                            pPlayer, nIndex, sText, sTag, nCalendarDay,
                            nTimeOfDay);
                    }
                    pPlayerList->GetNext(pNext);
                } while (pNext != NULL);
            }
        }
    }
}
// PC 0x00508F00 GOG 0x00500FB0 Xbox 0x001B7830
void CSWSModule::AddWorldJournalEntryStrref(unsigned long nIndex,
                                            unsigned long nStrRef,
                                            unsigned long nCalendarDay,
                                            unsigned long nTimeOfDay)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    CExoLinkedListNode* pNext;
    CWorldJournalEntry entry;
    entry.m_nIndex = nIndex;
    entry.m_nStringRef = nStrRef;
    entry.m_nCalendarDay = nCalendarDay;
    entry.m_nTimeOfDay = nTimeOfDay;
    entry.m_bStringRef = 1;
    m_lstWorldJournal.Add(entry);

    if (pMessage != NULL)
    {
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->m_pServerExoApp->GetPlayerList();

        if (pPlayerList != NULL)
        {
            CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
            pNext = pNode;

            if (pNode != NULL)
            {
                do
                {
                    CSWSPlayer* pPlayer =
                        (CSWSPlayer*)pPlayerList->GetAtPos(pNext);

                    if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                    {
                        pMessage->SendServerToPlayerJournalAddWorldStrref(
                            pPlayer, nIndex, nStrRef, nCalendarDay,
                            nTimeOfDay);
                    }
                    pPlayerList->GetNext(pNext);
                } while (pNext != NULL);
            }
        }
    }
}
// PC 0x00509040 GOG 0x005010F0 Xbox 0x001B7970
void CSWSModule::DeleteWorldJournalEntry(int nIndex)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    for (int nEntry = m_lstWorldJournal.num; nEntry >= 0; nEntry--)
    {
        if (m_lstWorldJournal[nEntry].m_bStringRef == 0 &&
            m_lstWorldJournal[nEntry].m_nIndex == nIndex)
        {
            m_lstWorldJournal.DelIndex(nEntry);
            break;
        }
    }
    if (pMessage != NULL)
    {
        CExoLinkedList<CSWSClient>* pPlayerList =
            g_pAppManager->m_pServerExoApp->GetPlayerList();

        if (pPlayerList != NULL)
        {
            CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
            CExoLinkedListNode* pNext = pNode;

            if (pNode != NULL)
            {
                do
                {
                    CSWSPlayer* pPlayer =
                        (CSWSPlayer*)pPlayerList->GetAtPos(pNext);

                    if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                    {
                        pMessage->SendServerToPlayerJournalDeleteWorld(pPlayer,
                                                                       nIndex);
                    }
                    pPlayerList->GetNext(pNext);
                } while (pNext != NULL);
            }
        }
    }
}
// PC 0x00509100 GOG 0x005011B0 Xbox 0x001B7A30
void CSWSModule::DeleteWorldJournalEntryStrref(unsigned long nStrRef)
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    for (int nEntry = m_lstWorldJournal.num; nEntry >= 0; nEntry--)
    {
        if (m_lstWorldJournal[nEntry].m_bStringRef != 0 &&
            m_lstWorldJournal[nEntry].m_nIndex == nStrRef)
        {
            m_lstWorldJournal.DelIndex(nEntry);
            break;
        }
    }

    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->m_pServerExoApp->GetPlayerList();

    if (pPlayerList != NULL)
    {
        CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
        CExoLinkedListNode* pNext = pNode;

        if (pNode != NULL)
        {
            do
            {
                CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pNext);

                if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                    pMessage != NULL)
                {
                    pMessage->SendServerToPlayerJournalDeleteWorldStrref(
                        pPlayer, nStrRef);
                }
                pPlayerList->GetNext(pNext);
            } while (pNext != NULL);
        }
    }
}
// PC 0x005091C0 GOG 0x00501270 Xbox 0x001B7AF0
void CSWSModule::DeleteWorldJournalAllEntries()
{
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();

    m_lstWorldJournal.SetSize(0);

    CExoLinkedList<CSWSClient>* pPlayerList =
        g_pAppManager->m_pServerExoApp->GetPlayerList();

    if (pPlayerList != NULL)
    {
        CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
        CExoLinkedListNode* pNext = pNode;

        if (pNode != NULL)
        {
            do
            {
                CSWSPlayer* pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pNext);

                if (pPlayer != NULL && pPlayer->GetGameObject() != NULL &&
                    pMessage != NULL)
                {
                    pMessage->SendServerToPlayerJournalDeleteWorldAll(pPlayer);
                }
                pPlayerList->GetNext(pNext);
            } while (pNext != NULL);
        }
    }
}
// PC 0x00509B10 GOG 0x00501BC0 Xbox 0x001B8340
BOOL CSWSModule::LoadLimboCreatures(CResGFF* pRes, CResStruct* pStruct,
                                    BOOL bIsSaveGame)
{
    CResList cList;
    CResStruct cCreatureStruct;
    BOOL bSuccess;

    if (pRes->GetList(&cList, pStruct, "Creature List"))
    {
        for (unsigned long i = 0; i < pRes->GetListCount(&cList); i++)
        {
            if (pRes->GetListElement(&cCreatureStruct, &cList, i) &&
                pRes->GetElementType(&cCreatureStruct) ==
                    GFF_STRUCT_LIMBO_CREATURE)
            {
                unsigned long oidCreature = pRes->ReadFieldDWORD(
                    &cCreatureStruct, "ObjectId", bSuccess, OBJECT_INVALID);
                CSWSCreature* pCreature = new CSWSCreature(oidCreature, 0);

                if (pCreature != NULL)
                {
                    if (!pCreature->LoadCreature(pRes, &cCreatureStruct,
                                                 bIsSaveGame))
                    {
                        delete pCreature;
                    }
                    else
                    {
                        if (bIsSaveGame)
                        {
                            pCreature->m_bCreationScriptFired = TRUE;
                        }

                        pRes->ReadFieldFLOAT(&cCreatureStruct, "XPosition",
                                             bSuccess, 0.0f);
                        pRes->ReadFieldFLOAT(&cCreatureStruct, "YPosition",
                                             bSuccess, 0.0f);
                        pRes->ReadFieldFLOAT(&cCreatureStruct, "ZPosition",
                                             bSuccess, 0.0f);
                        Vector vOrientation(
                            pRes->ReadFieldFLOAT(&cCreatureStruct,
                                                 "XOrientation", bSuccess,
                                                 0.0f),
                            pRes->ReadFieldFLOAT(&cCreatureStruct,
                                                 "YOrientation", bSuccess,
                                                 0.0f),
                            pRes->ReadFieldFLOAT(&cCreatureStruct,
                                                 "ZOrientation", bSuccess,
                                                 0.0f));
                        pCreature->CSWSObject::SetOrientation(vOrientation);
                        AddObjectToLimbo(pCreature->m_nId);
                    }
                }
            }
        }
    }
    return TRUE;
}
// PC 0x00509280 GOG 0x00501330 Xbox 0x001B7B70
void CSWSModule::AddObjectToLimbo(unsigned long oidObject)
{
    for (int i = 0; i < m_aGameObjectsLimbo.num; i++)
    {
        if (oidObject == m_aGameObjectsLimbo[i])
        {
            return;
        }
    }
    m_aGameObjectsLimbo.Add(oidObject);
}
// PC 0x00509D30 GOG 0x00501DE0 Xbox 0x001B8550
void CSWSModule::PackPlayerCharacterListIntoMessage(CSWSPlayer* pPlayer,
    CExoArrayList<NWPlayerCharacterList_st*>& lstCharacters)
{
    if (NWSMODULE_DEBUG)
    {
        EXOLOG("CSWSModule::PackPlayerCharacterListIntoMessage() limbo creatures %d\n", LoadLimboCreatures(NULL, NULL, 0));
    }
    int nIndex = 0;
    CResRef cPortrait;
    CExoString sPortrait;
    CExoLinkedListNode* pNode = m_lstPlayers.GetHeadPos();

    while (pNode != NULL)
    {
        NWPlayerListItem_st* pEntry = m_lstPlayers.GetAtPos(pNode);
        NWPlayerCharacterList_st* pCharacter = new NWPlayerCharacterList_st;

        pCharacter->m_lsFirstName = pEntry->m_lsFirstName;
        pCharacter->m_lsLastName = pEntry->m_lsLastName;
        pCharacter->m_bCharacterExists =
            NWPlayerCharacterList_st::CHARACTER_LIST_MODULE_PLAYER;
        sPortrait.Format("%i", (unsigned short)nIndex);
        cPortrait = sPortrait;
        pCharacter->m_cCharacter = cPortrait;

        if (!lstCharacters.DerefContains(pCharacter))
            lstCharacters.Add(pCharacter);
        else
            delete pCharacter;

        m_lstPlayers.GetNext(pNode);
        nIndex++;
    }
}

// Dead code: not in the PC executable
void CSWSModule::UnloadModule()
{
}
// PC 0x00509EF0 GOG 0x00501FA0 Xbox 0x001B8710
int CSWSModule::LoadModuleStart(const CExoString& sModule, BOOL bLoadModuleTime)
{
    CExoString sModuleName;
    CExoString sTokenValue;
    BOOL bSuccess;
    CResStruct cModuleStruct;
    CResStruct cElement;
    CResList cList;
    unsigned short nMinute, nSecond, nMillisecond;
    unsigned long nPauseTime, nPauseDay;

    g_pExoResMan->FreeChunk();
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    sModuleName = CExoString("CURRENTGAME:") + sModule;
    if (m_sModuleResourceName != sModuleName)
    {
        if (m_sModuleResourceName.GetLength() > 0)
            RemoveModuleResources(m_sModuleResourceName);
        m_sModuleResourceName = sModuleName;
        AddModuleResources(sModuleName);
    }
    if (m_pRes->Demand() == NULL)
        return LOAD_MODULE_RESOURCE_FAILED;

    m_pRes->GetTopLevelStruct(&cModuleStruct);
    m_bIsSaveGame = m_pRes->ReadFieldBYTE(&cModuleStruct, "Mod_IsSaveGame",
        bSuccess, (unsigned char)m_bIsSaveGame);
    m_bIsNWMFile = m_pRes->ReadFieldBYTE(&cModuleStruct, "Mod_IsNWMFile",
        bSuccess, (unsigned char)m_bIsNWMFile);
    if (m_bIsNWMFile == TRUE)
        m_sNWMResName = m_pRes->ReadFieldCExoString(&cModuleStruct,
            "Mod_NWMResName", bSuccess, m_sNWMResName);
    m_nResourceCount = g_pExoResMan->GetTableCount(m_pRes, m_bIsNWMFile == FALSE);
    m_pRes->ReadFieldVOID(&cModuleStruct, m_pModuleInfo->m_aModuleID,
        sizeof(m_pModuleInfo->m_aModuleID), "Mod_ID", bSuccess, NULL);
    m_pModuleInfo->m_nCreatorID = m_pRes->ReadFieldINT(&cModuleStruct,
        "Mod_Creator_ID", bSuccess, 0);
    m_pModuleInfo->m_nVersion = m_pRes->ReadFieldDWORD(&cModuleStruct,
        "Mod_Version", bSuccess, 0);
    g_pAppManager->GetServerExoApp()->GetServerInfo()->m_sModuleName = sModule;
    m_lsName = m_pRes->ReadFieldCExoLocString(&cModuleStruct,
        "Mod_Name", bSuccess, CExoLocString());
    m_sDescription = m_pRes->ReadFieldCExoLocString(&cModuleStruct,
        "Mod_Description", bSuccess, CExoLocString());
    m_cStartMovie = m_pRes->ReadFieldCResRef(&cModuleStruct,
        "Mod_StartMovie", bSuccess, "");
    SetTag(m_pRes->ReadFieldCExoString(&cModuleStruct,
        "Mod_Tag", bSuccess, ""));
    m_pEntryInfo->m_cEntryArea = m_pRes->ReadFieldCResRef(&cModuleStruct,
        "Mod_Entry_Area", bSuccess, "");
    m_pEntryInfo->m_fEntryX = m_pRes->ReadFieldFLOAT(&cModuleStruct,
        "Mod_Entry_X", bSuccess, 0.0f);
    m_pEntryInfo->m_fEntryY = m_pRes->ReadFieldFLOAT(&cModuleStruct,
        "Mod_Entry_Y", bSuccess, 0.0f);
    m_pEntryInfo->m_fEntryZ = m_pRes->ReadFieldFLOAT(&cModuleStruct,
        "Mod_Entry_Z", bSuccess, 0.0f);
    m_pEntryInfo->m_fEntryDirX = m_pRes->ReadFieldFLOAT(&cModuleStruct,
        "Mod_Entry_Dir_X", bSuccess, 0.0f);
    m_pEntryInfo->m_fEntryDirY = m_pRes->ReadFieldFLOAT(&cModuleStruct,
        "Mod_Entry_Dir_Y", bSuccess, 0.0f);
    if (!bSuccess)
    {
        m_pEntryInfo->m_fEntryDirX = 1.0f;
        m_pEntryInfo->m_fEntryDirY = 0.0f;
    }
    m_nMinutesPerHour = m_pRes->ReadFieldBYTE(&cModuleStruct,
        "Mod_MinPerHour", bSuccess, 0);
    m_nDawnHour = m_pRes->ReadFieldBYTE(&cModuleStruct,
        "Mod_DawnHour", bSuccess, 0);
    m_nDuskHour = m_pRes->ReadFieldBYTE(&cModuleStruct,
        "Mod_DuskHour", bSuccess, 0);
    if (bLoadModuleTime)
    {
        m_nYear = m_pRes->ReadFieldDWORD(&cModuleStruct,
            "Mod_StartYear", bSuccess, CWorldTimer::DEFAULT_YEAR);
        m_nStartMonth = m_pRes->ReadFieldBYTE(&cModuleStruct,
            "Mod_StartMonth", bSuccess, CWorldTimer::DEFAULT_MONTH);
        m_nStartDay = m_pRes->ReadFieldBYTE(&cModuleStruct,
            "Mod_StartDay", bSuccess, CWorldTimer::DEFAULT_DAY);
        m_nStartHour = m_pRes->ReadFieldBYTE(&cModuleStruct,
            "Mod_StartHour", bSuccess, CWorldTimer::DEFAULT_HOUR);
        m_nTimeIntoTransition = m_pRes->ReadFieldDWORD(&cModuleStruct,
            "Mod_Transition", bSuccess, 0);
        nMinute = m_pRes->ReadFieldWORD(&cModuleStruct,
            "Mod_StartMinute", bSuccess, 0);
        nSecond = m_pRes->ReadFieldWORD(&cModuleStruct,
            "Mod_StartSecond", bSuccess, 0);
        nMillisecond = m_pRes->ReadFieldWORD(&cModuleStruct,
            "Mod_StartMiliSec", bSuccess, 0);
        nPauseTime = m_pRes->ReadFieldDWORD(&cModuleStruct,
            "Mod_PauseTime", bSuccess, 0);
        nPauseDay = m_pRes->ReadFieldDWORD(&cModuleStruct,
            "Mod_PauseDay", bSuccess, 0);
    }
    else
    {
        g_pAppManager->GetServerExoApp()->GetMoveToWorldTime(m_nYear,
            m_nStartMonth, m_nStartDay, m_nStartHour,
            nMinute, nSecond, nMillisecond);
        nPauseTime = g_pAppManager->GetServerExoApp()->GetMoveToPausedTimeOfDay();
        nPauseDay = g_pAppManager->GetServerExoApp()->GetMoveToPausedCalendarDay();
    }
    m_nMonth = m_nStartMonth;
    m_nDay = m_nStartDay;
    m_nCurrentHour = m_nStartHour;
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SetMinutesPerHour(
        m_nMinutesPerHour);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->SetWorldTime(
        m_nYear, m_nStartMonth, m_nStartDay, m_nStartHour,
        nMinute, nSecond, nMillisecond, 1);
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->m_nPausedCalendarDay = nPauseDay;
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->m_nPausedTimeOfDay = nPauseTime;
    g_pAppManager->GetServerExoApp()->GetTimestopTimer()->ResetTimer(
        g_pAppManager->GetServerExoApp()->GetWorldTimer());
    g_pAppManager->GetServerExoApp()->GetPauseTimer()->ResetTimer(
        g_pAppManager->GetServerExoApp()->GetWorldTimer());
    g_pAppManager->GetServerExoApp()->GetWorldTimer()->GetWorldTime(
        &m_nLastUpdateCalendarDay, &m_nLastUpdateTimeOfDay);
    if (m_nDawnHour == m_nDuskHour)
        m_nTimeDawnDusk = TIME_DAY;
    else if (m_nCurrentHour == m_nDawnHour)
        m_nTimeDawnDusk = TIME_DAWN;
    else if (m_nCurrentHour == m_nDuskHour)
        m_nTimeDawnDusk = TIME_DUSK;
    else if (m_nDawnHour < m_nDuskHour)
    {
        if (m_nCurrentHour < m_nDawnHour || m_nCurrentHour > m_nDuskHour)
            m_nTimeDawnDusk = TIME_NIGHT;
        else
            m_nTimeDawnDusk = TIME_DAY;
    }
    else
    {
        if (m_nCurrentHour >= m_nDuskHour && m_nCurrentHour <= m_nDawnHour)
            m_nTimeDawnDusk = TIME_NIGHT;
        else
            m_nTimeDawnDusk = TIME_DAY;
    }
    m_nXPScale = m_pRes->ReadFieldBYTE(&cModuleStruct,
        "Mod_XPScale", bSuccess, 10);
    m_pRes->GetList(&cList, &cModuleStruct, "Mod_Expan_List");
    unsigned long nListCount = m_pRes->GetListCount(&cList);
    for (unsigned long i = 0; i < nListCount; ++i)
    {
        m_pRes->GetListElement(&cElement, &cList, i);
        NWModuleExpansion_st* pExpansion = new NWModuleExpansion_st;
        if (pExpansion == NULL)
        {
            m_pRes->Release();
            return LOAD_MODULE_OUT_OF_MEMORY;
        }
        pExpansion->m_lsExpansionName = m_pRes->ReadFieldCExoLocString(
            &cElement, "Expansion_Name", bSuccess, CExoLocString());
        pExpansion->m_nExpansionID = m_pRes->ReadFieldINT(
            &cElement, "Expansion_ID", bSuccess, 0);
        m_lstModuleExpansion.AddTail(pExpansion);
    }
    m_pRes->GetList(&cList, &cModuleStruct, "Mod_CutSceneList");
    nListCount = m_pRes->GetListCount(&cList);
    for (unsigned long j = 0; j < nListCount; ++j)
    {
        m_pRes->GetListElement(&cElement, &cList, j);
        NWModuleCutScene_st* pCutScene = new NWModuleCutScene_st;
        if (pCutScene == NULL)
        {
            m_pRes->Release();
            return LOAD_MODULE_OUT_OF_MEMORY;
        }
        pCutScene->m_cCutSceneName = m_pRes->ReadFieldCResRef(
            &cElement, "CutScene_Name", bSuccess, "");
        pCutScene->m_nCutSceneID = m_pRes->ReadFieldDWORD(
            &cElement, "CutScene_ID", bSuccess, 0);
        m_lstModuleCutScene.AddTail(pCutScene);
    }
    CExoString sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnHeartbeat", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_HEARTBEAT] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnUsrDefined", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_USER_DEFINED] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnClientEntr", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_CLIENT_ENTER] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnClientLeav", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_CLIENT_LEAVE] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnActvtItem", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_ACTIVATE_ITEM] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnAcquirItem", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_ACQUIRE_ITEM] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnUnAqreItem", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_UNACQUIRE_ITEM] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnModLoad", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_MODULE_LOAD] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnModStart", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_MODULE_START] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnPlrDeath", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_PLAYER_DEATH] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnPlrDying", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_PLAYER_DYING] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnSpawnBtnDn", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_SPAWN_BUTTON_DOWN] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnPlrRest", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_PLAYER_REST] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnPlrLvlUp", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_PLAYER_LEVEL_UP] = sScript;
    m_pRes->ReadFieldCResRef(&cModuleStruct, "Mod_OnEquipItem", bSuccess,
        "").CopyToString(sScript);
    m_sScripts[SCRIPT_EQUIP_ITEM] = sScript;
    m_pRes->GetList(&cList, &cModuleStruct, "Mod_Area_list");
    nListCount = m_pRes->GetListCount(&cList);
    EXOXBOXASSERT(nListCount == 1);
    m_pRes->GetListElement(&cElement, &cList, 0);
    m_cAreaResRef = m_pRes->ReadFieldCResRef(&cElement, "Area_Name",
        bSuccess, "");
    if (m_bIsSaveGame)
    {
        m_oidArea = m_pRes->ReadFieldDWORD(&cElement, "ObjectId",
            bSuccess, OBJECT_INVALID);
        if (m_bIsSaveGame)
        {
            CGameEffect::m_nNextID = m_pRes->ReadFieldDWORD64(&cModuleStruct,
                "Mod_Effect_NxtId", bSuccess, 0);
            pObjectArray->m_nNextCharArrayID[0] = m_pRes->ReadFieldDWORD(
                &cModuleStruct, "Mod_NextCharId0", bSuccess, 0);
            pObjectArray->m_nNextCharArrayID[1] = m_pRes->ReadFieldDWORD(
                &cModuleStruct, "Mod_NextCharId1", bSuccess, 0);
            pObjectArray->m_nNextObjectId[0] = m_pRes->ReadFieldDWORD(
                &cModuleStruct, "Mod_NextObjId0", bSuccess, 0);
            pObjectArray->m_nNextObjectId[1] = m_pRes->ReadFieldDWORD(
                &cModuleStruct, "Mod_NextObjId1", bSuccess, 0);
            m_pRes->GetList(&cList, &cModuleStruct, "Mod_PlayerList");
            for (unsigned long k = 0; k < m_pRes->GetListCount(&cList); ++k)
            {
                NWPlayerListItem_st* pPlayer = new NWPlayerListItem_st;
                if (pPlayer == NULL)
                {
                    m_pRes->Release();
                    return LOAD_MODULE_OUT_OF_MEMORY;
                }
                m_pRes->GetListElement(&cElement, &cList, k);
                pPlayer->m_sPlayerName = m_pRes->ReadFieldCExoString(
                    &cElement, "Mod_CommntyName", bSuccess, "");
                pPlayer->m_lsFirstName = m_pRes->ReadFieldCExoLocString(
                    &cElement, "Mod_FirstName", bSuccess, CExoLocString());
                pPlayer->m_lsLastName = m_pRes->ReadFieldCExoLocString(
                    &cElement, "Mod_LastName", bSuccess, CExoLocString());
                pPlayer->m_bIsPrimaryPlayer = m_pRes->ReadFieldBYTE(
                    &cElement, "Mod_IsPrimaryPlr", bSuccess, 0);
                m_lstPlayers.AddTail(pPlayer);
            }
            m_pRes->GetList(&cList, &cModuleStruct, "Mod_Tokens");
            for (unsigned long n = 0; n < m_pRes->GetListCount(&cList); ++n)
            {
                m_pRes->GetListElement(&cElement, &cList, n);
                unsigned long nToken = m_pRes->ReadFieldDWORD(
                    &cElement, "Mod_TokensNumber", bSuccess, 0);
                sTokenValue = m_pRes->ReadFieldCExoString(
                    &cElement, "Mod_TokensValue", bSuccess, "");
                g_pTlkTable->SetCustomToken(nToken, sTokenValue);
            }
            m_ScriptVarTable.LoadVarTable(m_pRes, &cModuleStruct);
            m_lVarTable.LoadVarTable(m_pRes, &cModuleStruct);
            g_pAppManager->GetServerExoApp()->GetServerAIMaster()->LoadEventQueue(
                m_pRes, &cModuleStruct);
        }
    }
    CServerExoAppInternal* pExoAppInternal =
        g_pAppManager->GetServerExoApp()->m_pcExoAppInternal;
    if (pExoAppInternal != NULL)
    {
        CFactionManager* pFactions = pExoAppInternal->m_pFactionManager;
        EXOXBOXASSERT(pFactions);
        BOOL bLoadFactions = TRUE;
        g_pAppManager->GetServerExoApp()->GetPartyTable()->AddGameInProgress();
        if (g_pExoResMan->Exists("REPUTE", RESTYPE_FAC,
                                CExoResMan::TABLE_DIRECTORY))
        {
            CResGFF* pFactionsGFF = new CResGFF(RESTYPE_FAC, "FAC ", "REPUTE");
            if (pFactionsGFF != NULL)
            {
                if (pFactionsGFF->m_bLoaded)
                {
                    CResStruct cFactions;
                    CResList cFactionList;
                    CResList cReputations;
                    pFactionsGFF->GetTopLevelStruct(&cFactions);
                    if (pFactionsGFF->GetList(&cFactionList, &cFactions, "FactionList") &&
                        pFactions->LoadFactionsFromSaveGame(pFactionsGFF, &cFactionList))
                    {
                        if (pFactionsGFF->GetList(&cReputations, &cFactions, "RepList"))
                            pFactions->LoadReputationsFromSaveGame(pFactionsGFF, &cReputations);
                        bLoadFactions = FALSE;
                    }
                }
                delete pFactionsGFF;
            }
        }
        g_pAppManager->GetServerExoApp()->GetPartyTable()->RemoveGameInProgress();
        if (bLoadFactions)
        {
            if (pFactions->LoadFactions(0))
                pFactions->LoadReputations();
            else
                pFactions->CreateDefaultFactions();
        }
    }
    LoadLimboCreatures(m_pRes, &cModuleStruct, 1);
    unsigned long nAreasToLoad = nListCount;
    CSWReentrantServerStats* pStats = g_pAppManager->m_pReentrantServerStats;
    pStats->m_nProgress = 0;
    CSWReentrantServerStats* pLoadStats = g_pAppManager->m_pReentrantServerStats;
    pLoadStats->m_nProgressTotal = nAreasToLoad;
    g_pAppManager->GetServerExoApp()->GetSWSMessage()->
        SendServerToPlayerLoadBar_UpdateStallEvent(0, nAreasToLoad);
    m_bModuleLoadFinished = FALSE;
    return LOAD_MODULE_SUCCESS;
}
// PC 0x0050B530 GOG 0x005035E0 Xbox 0x001B9B40
BOOL CSWSModule::SaveModuleFinish(CExoString& sPath, CExoString& sName)
{
    if (m_pOutFile == NULL)
    {
        return FALSE;
    }
    if (m_bIsNWMFile == FALSE)
    {
        CExoString sExtension = "ARE ";
        SaveStatic(m_pOutFile, sExtension, 2012, 1);
    }
    SaveModuleIFOFinish(m_pResIFO, m_pERFStruct, m_pOutFile, sPath,
                        *m_plstPlayers);
    m_pOutFile->Finish();
    delete m_pOutFile;
    m_pOutFile = NULL;
    delete m_plstPlayers;
    m_plstPlayers = NULL;
    return TRUE;
}
// PC 0x00507700 GOG 0x004FF790 Xbox 0x001B63A0
void CSWSModule::TimeStopSanityCheck()
{
    int bTimeStop = FALSE;
    CExoLinkedList<unsigned long>* pExclusionList =
        g_pAppManager->m_pServerExoApp->GetActiveExclusionList();
    CExoLinkedListNode* pPos = pExclusionList->GetHeadPos();

    while (pPos != NULL && bTimeStop == FALSE)
    {
        CSWSCreature* pCreature =
            g_pAppManager->m_pServerExoApp->GetCreatureByGameObjectID(
                (unsigned long)pExclusionList->GetAtPos(pPos));
        if (pCreature != NULL)
        {
            for (int i = 0; i < pCreature->m_appliedEffects.num; i++)
            {
                if (pCreature->m_appliedEffects.element[i]->m_nType ==
                    CSWSEffectListHandler::EFFECT_TIMESTOP)
                {
                    bTimeStop = TRUE;
                }
            }
        }
        pExclusionList->GetNext(pPos);
    }
    if (bTimeStop == FALSE)
    {
        g_pAppManager->m_pServerExoApp->TogglePauseState(1);
    }
}
// PC 0x00505170 GOG 0x004FD250 Xbox 0x001B4110
int CSWSModule::GetTime(unsigned long* pnYear, unsigned long* pnMonth,
                        unsigned long* pnDay, unsigned long* pnTimeOfDay,
                        unsigned char* pnDawnDusk, unsigned long* pnTimeOfDay2)
{
    int nTimeOfDay2;

    *pnYear = m_nYear;
    *pnMonth = m_nMonth;
    *pnDay = m_nDay;
    *pnTimeOfDay = m_nCurrentHour;
    *pnDawnDusk = m_nTimeDawnDusk;
    nTimeOfDay2 = m_nTimeIntoTransition;
    *pnTimeOfDay2 = nTimeOfDay2;
    return nTimeOfDay2;
}

#ifdef _XBOX
#define XB7_RESTYPE_ERF 9997
#define XB7_RESTYPE_MOD 2011
#endif
void CSWSModule::AddModuleResources(const CExoString& sModuleName)  // PC 0x005051C0 GOG 0x004FD2A0 Xbox 0x001B4160
{
    CExoString sResourceName;
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    int nWaitCount = 0;
    int nProgress = pClientExoApp->GetLoadStep(0);
    pClientExoApp = g_pAppManager->m_pClientExoApp;
    int nProgressEnd = nProgress + pClientExoApp->GetLoadStep(1);

    g_pExoResMan->FindModuleDownloadedPkg(sModuleName);
    int nProgressIncrement = (nProgressEnd - nProgress) / 15;
#ifdef _XBOX
    g_pExoResMan->AddResourceImageFile("HD0:footsteps");
    nProgress += nProgressIncrement;
    g_pAppManager->m_pClientExoApp->SetLoadBarProgress(nProgress, 1);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:gui", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    nProgress += nProgressIncrement;
    g_pAppManager->m_pClientExoApp->SetLoadBarProgress(nProgress, 1);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:p_mdl", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    nProgress += nProgressIncrement;
    g_pAppManager->m_pClientExoApp->SetLoadBarProgress(nProgress, 1);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:p_tex", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    nProgress += nProgressIncrement;
    g_pAppManager->m_pClientExoApp->SetLoadBarProgress(nProgress, 1);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:p_npc", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:effects", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:combat", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:footsteps", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    UpdateScreen(0.033333335f, 0, 0);
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource("HD0:weapons", RESTYPE_ERF), CExoResMan::PRIORITY_MODULE);
    nProgress += nProgressIncrement;
    g_pAppManager->m_pClientExoApp->SetLoadBarProgress(nProgress, 1);
    UpdateScreen(0.033333335f, 0, 0);
#else
    nProgress += nProgressIncrement;
    g_pAppManager->m_pClientExoApp->SetLoadBarProgress(nProgress, 1);
    UpdateScreen(0.033333335f, 0, 0);
#endif

    int nColon = sModuleName.Find(':', 0);
    if (nColon == -1)
    {
        sResourceName = sResourceName + sModuleName;
    }
    else
    {
        sResourceName = sResourceName +
            sModuleName.Right(sModuleName.GetLength() - nColon - 1);
    }

    g_pExoResMan->AddResourceDirectory("CURRENTGAME:");
    {
        CResRef cModuleResRef(sResourceName);
#ifdef _XBOX
        if (g_pExoResMan->Exists(cModuleResRef, RESTYPE_SAV, (unsigned long*)NULL))
#else
        if (g_pExoResMan->Exists(cModuleResRef, RESTYPE_SAV, (unsigned long*)NULL))
#endif
        {
            m_bIsSaveGame = TRUE;
        }
    }
    g_pExoResMan->RemoveResourceDirectory("CURRENTGAME:");

    CExoString sLipsName;
    sLipsName.Format("LIPS:%s_loc", sResourceName.CStr());
#ifdef _XBOX
    g_pExoResMan->AddEncapsulatedResourceFile(
        g_pExoResMan->CacheResource(sLipsName, XB7_RESTYPE_MOD), CExoResMan::PRIORITY_MODULE);
    {
        CExoString sLocalization("LIPS:localization");
        g_pExoResMan->AddEncapsulatedResourceFile(
            g_pExoResMan->CacheResource(sLocalization, XB7_RESTYPE_MOD), CExoResMan::PRIORITY_MODULE);
    }
#else
    g_pExoResMan->AddEncapsulatedResourceFile(
        sLipsName, CExoResMan::PRIORITY_MODULE);
    g_pExoResMan->AddEncapsulatedResourceFile(
        "LIPS:localization", CExoResMan::PRIORITY_MODULE);
#endif
    BOOL bIsSaveGame = m_bIsSaveGame;
#ifdef _XBOX
    g_pExoResMan->AddResourceImageFilesAsync(sResourceName, 1, bIsSaveGame);
#else
    g_pExoResMan->AddResourceImageFilesAsync(sResourceName, 1, bIsSaveGame);
#endif

    while (g_pExoResMan->m_nAsyncState == CExoResMan::ASYNC_LOAD_REQUESTED)
    {
        Sleep(10);
        if (nProgress < nProgressEnd)
        {
            ++nWaitCount;
            if (nWaitCount > 100)
            {
                nProgress = min(nProgress + nProgressIncrement, nProgressEnd);
                pClientExoApp = g_pAppManager->m_pClientExoApp;
                pClientExoApp->SetLoadBarProgress(nProgress, 1);
                UpdateScreen(0.033333335f, 0, 0);
                nWaitCount = 0;
            }
        }
    }
    unsigned char nLoadedFlags = g_pExoResMan->m_nAsyncLoadedFlags;
    pClientExoApp = g_pAppManager->m_pClientExoApp;
    pClientExoApp->SetModuleResourceLoaded(nLoadedFlags);
    g_pAppManager->m_pClientExoApp->SetLoadBarProgress(nProgressEnd, 1);
    UpdateScreen(0.033333335f, 0, 0);
}
// PC 0x00505500 GOG 0x004FD5E0 Xbox 0x001B47B0
void CSWSModule::RemoveModuleResources(const CExoString& sModuleName)
{
    g_pExoResMan->RemoveEncapsulatedResourceFile(sModuleName);

    CExoString sResourceName;
    int nColon = sModuleName.Find(':', 0);
    if (nColon == -1)
    {
        sResourceName = sModuleName;
    }
    else
    {
        sResourceName =
            sModuleName.Right(sModuleName.GetLength() - nColon - 1);
    }

    int nDownloadedPackage =
        g_pExoResMan->FindModuleDownloadedPkg(sResourceName);
    g_pExoResMan->AddResourceDirectory("CURRENTGAME:");
    g_pExoResMan->RemoveResourceImageFile(
        CExoString("CURRENTGAME:") + sResourceName);
    g_pExoResMan->RemoveEncapsulatedResourceFile(
        CExoString("CURRENTGAME:") + sResourceName);
    g_pExoResMan->RemoveResourceDirectory("CURRENTGAME:");

    g_pExoResMan->AddResourceDirectory("MODULES:");
    if (g_pExoResMan->Exists(sResourceName, RESTYPE_MOD,
                            (unsigned long*)NULL))
    {
        g_pExoResMan->RemoveEncapsulatedResourceFile(
            CExoString("MODULES:") + sResourceName);
    }
    else
    {
        if (g_pExoResMan->Exists(sResourceName + CExoString("_dlg"),
                                RESTYPE_ERF, (unsigned long*)NULL))
        {
            if (nDownloadedPackage == 0)
            {
                g_pExoResMan->RemoveEncapsulatedResourceFile(
                    CExoString("MODULES:") + sResourceName + CExoString("_dlg"));
            }
            else
            {
                CExoString sDirectory;
                sDirectory.Format("LIVE%d:MODULES\\", nDownloadedPackage);
                g_pExoResMan->RemoveEncapsulatedResourceFile(
                    sDirectory + sResourceName + CExoString("_dlg"));
            }
        }
        if (g_pExoResMan->Exists(sResourceName + CExoString("_s"),
                                RESTYPE_RIM, (unsigned long*)NULL))
        {
            if (nDownloadedPackage == 0)
            {
                g_pExoResMan->RemoveResourceImageFile(
                    CExoString("MODULES:") + sResourceName + CExoString("_s"));
            }
            else
            {
                CExoString sDirectory;
                sDirectory.Format("LIVE%d:MODULES\\", nDownloadedPackage);
                g_pExoResMan->RemoveResourceImageFile(
                    sDirectory + sResourceName + CExoString("_s"));
            }
        }
#ifdef _XBOX
        if (g_pExoResMan->Exists("scripts", RESTYPE_RIM, (unsigned long*)NULL))
        {
            if (nDownloadedPackage == 0)
            {
                g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:scripts");
            }
            else
            {
                CExoString sDirectory;
                sDirectory.Format("LIVE%d:RIMSXBOX\\scripts", nDownloadedPackage);
                g_pExoResMan->RemoveResourceImageFile(sDirectory);
            }
        }
#endif
    }
    g_pExoResMan->RemoveResourceDirectory("MODULES:");

#ifdef _XBOX

    if (g_pExoResMan->Exists(sResourceName + CExoString("_a"),
                            RESTYPE_RIM, (unsigned long*)NULL))
    {
        if (nDownloadedPackage == 0)
        {
            g_pExoResMan->RemoveResourceImageFile(
                CExoString("RIMSXBOX:") + sResourceName + CExoString("_a"));
        }
        else
        {
            CExoString sDirectory;
            sDirectory.Format("LIVE%d:MODULES\\", nDownloadedPackage);
            g_pExoResMan->RemoveResourceImageFile(sDirectory + sResourceName);
        }
    }
    if (g_pExoResMan->Exists(sResourceName + CExoString("_adx"),
                            RESTYPE_RIM, (unsigned long*)NULL))
    {
        if (nDownloadedPackage == 0)
        {
            g_pExoResMan->RemoveResourceImageFile(
                CExoString("RIMSXBOX:") + sResourceName + CExoString("_adx"));
        }
        else
        {
            CExoString sDirectory;
            sDirectory.Format("LIVE%d:MODULES\\", nDownloadedPackage);
            g_pExoResMan->RemoveResourceImageFile(sDirectory + sResourceName);
        }
    }

#else
    CExoString sLipsName;
    sLipsName.Format("LIPS:%s_loc", sResourceName.CStr());
    g_pExoResMan->RemoveEncapsulatedResourceFile(sLipsName);
    g_pExoResMan->RemoveEncapsulatedResourceFile("LIPS:localization");

    if (g_pExoResMan->Exists(sResourceName + CExoString("_a"),
                            RESTYPE_RIM, (unsigned long*)NULL))
    {
        g_pExoResMan->RemoveResourceImageFile(
            CExoString("RIMS:") + sResourceName + CExoString("_a"));
    }
    if (g_pExoResMan->Exists(sResourceName + CExoString("_adx"),
                            RESTYPE_RIM, (unsigned long*)NULL))
    {
        g_pExoResMan->RemoveResourceImageFile(
            CExoString("RIMS:") + sResourceName + CExoString("_adx"));
    }

    g_pExoResMan->RemoveEncapsulatedResourceFile("HD0:players");
#endif
    g_pAppManager->m_pClientExoApp->ResetModuleResourcesLoaded();
}
// PC 0x00505DB0 GOG 0x004FDE90 Xbox 0x001B4F00
CExoString CSWSModule::GetModuleResourceName()
{
    int nColon;
    CExoString sResourceName;

    sResourceName = m_sModuleResourceName;

    for (nColon = sResourceName.Find(':', 0); nColon != -1;
         nColon = sResourceName.Find(':', 0))
    {
        sResourceName =
            sResourceName.Right(sResourceName.GetLength() - nColon - 1);
    }
    return sResourceName;
}

// Dead code: not in the PC executable
CSWDomain::CSWDomain()
{
    m_nNameStrRef = 0xFFFFFFFF;
    m_nDescriptionStrRef = 0xFFFFFFFF;
    m_nSpell = 0xFFFFFFFF;
    m_nGrantedFeat = 0xFFFF;
    m_bValid = TRUE;
    m_bCastableFeat = FALSE;
}

// Dead code: not in the PC executable
CSWDomain::~CSWDomain()
{
}

// Dead code: not in the PC executable
CExoString CSWDomain::GetDescriptionText()
{
    STR_RES strRes;
    g_pTlkTable->Fetch(m_nDescriptionStrRef, strRes, CTlkTable::GENDER_MALE);
    return strRes.m_sString;
}

// Dead code: not in the PC executable
CExoString CSWDomain::GetNameText()
{
    STR_RES strRes;
    g_pTlkTable->Fetch(m_nNameStrRef, strRes, CTlkTable::GENDER_MALE);
    return strRes.m_sString;
}

#if defined(_XBOX) && defined(_DEBUG)

void CSWSModule::TestPathPoints(char* szArgs)
{
    float fPersonalSpace = (float)atof(szArgs);
    CSWSArea* pArea = GetArea();
    if (pArea != NULL)
    {
        pArea->TestPathPoint(fPersonalSpace, 1);
    }
}
#endif
