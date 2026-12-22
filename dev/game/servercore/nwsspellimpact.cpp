#include "nwsspellimpact.h"

#include "appmanager.h"
#include "gameobjectarray.h"
#include "math3d.h"
#include "nwsarea.h"
#include "nwscript.h"
#include "nwscreaturestats.h"
#include "nwsobject.h"
#include "nwsmodule.h"
#include "nwrules.h"
#include "nwsscriptevent.h"
#include "nwspell.h"
#include "resgff.h"
#include "serveraimaster.h"
#include "serverexoapp.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "worldtimer.h"

#include <math.h>

#define NWSSPELLIMPACT_DEBUG 0
#define AREA_OF_EFFECT_VERTEX_COUNT 4
// PC 0x005718F0 GOG 0x00571A20 Xbox 0x00278C60
CSWSAreaOfEffectObject::CSWSAreaOfEffectObject(OBJECT_ID oidObject)
    : CSWSObject(SW_OBJECT_TYPE_AREA_OF_EFFECT, oidObject, 0)
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;

    m_oidLinkedToObj = CGameObjectArray::INVALIDOBJID;
    m_oidLastEntered = CGameObjectArray::INVALIDOBJID;
    m_oidLastLeft = CGameObjectArray::INVALIDOBJID;
    m_oidCreator = CGameObjectArray::INVALIDOBJID;
    SetPosition(Vector(), TRUE, TRUE, FALSE);
    m_fRadius = 0.0f;
    m_nLastHeartbeatScriptTimeOfDay = 0;
    m_nLastHeartbeatScriptCalendarDay = 0;
    m_nShape = SHAPE_CIRCLE;
    m_pVertices = NULL;
    m_EffectSpellId = -1;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pServer->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    m_nLastUpdateCalendarDay = nCalendarDay;
    m_nLastUpdateTimeOfDay = nTimeOfDay;
    m_nDuration = 0;
    m_nDurationType = DURATION_TYPE_PERMANENT;
    g_pAppManager->GetServerExoApp()->GetServerAIMaster()->AddObject(
        this, CServerAIMaster::AI_LEVEL_AREA_OF_EFFECT);
    m_nSpellLevel = 0;
    m_nSpellSaveDC = DEFAULT_SPELL_SAVE_DC;
}
// Dead code: not in the PC executable
static Vector* AllocateVectorArray(int nCount)
{
    return new Vector[nCount];
}
// PC 0x00571A60 GOG 0x00571B90 Xbox 0x00278280
void CSWSAreaOfEffectObject::SetShape(unsigned char nShape, float fWidth,
                                      float fLength)
{
    float fHalfWidth;
    float fHalfLength;

    m_nShape = nShape;

    switch (nShape)
    {
    case SHAPE_CIRCLE:
        m_fRadius = fWidth;
        break;

    case SHAPE_RECTANGLE:
        m_fWidth = fWidth;
        m_fLength = fLength;
        fHalfWidth = fWidth * 0.5f;
        fHalfLength = fLength * 0.5f;
        m_fRadius =
            (float)sqrt(fHalfLength * fHalfLength + fHalfWidth * fHalfWidth);
        m_pVertices = new Vector[AREA_OF_EFFECT_VERTEX_COUNT];
        m_oidLinkedToObj = OBJECT_INVALID;
        break;
    }
}
// PC 0x00571C20 GOG 0x00571D50 Xbox 0x00278410
void CSWSAreaOfEffectObject::LoadAreaEffect(int nAreaEffectId)
{
    if (NWSSPELLIMPACT_DEBUG)
    {
        EXOLOG("CSWSAreaOfEffectObject::LoadAreaEffect() position %f %f %f\n", GetPosition().m_fX, GetPosition().m_fY, GetPosition().m_fZ);
    }
    m_nAreaEffectId = nAreaEffectId;
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DA* pAreaEffects = p2DArrays->m_pVisualEffectsPersistent;

    CExoString sShape;
    pAreaEffects->GetCExoStringEntry(m_nAreaEffectId, "SHAPE", &sShape);
    if (sShape == "C")
    {
        float fRadius;
        pAreaEffects->GetFLOATEntry(m_nAreaEffectId, "RADIUS", &fRadius);
        SetShape(SHAPE_CIRCLE, fRadius, 0.0f);
    }
    else if (sShape == "R")
    {
        float fWidth;
        float fLength;
        pAreaEffects->GetFLOATEntry(m_nAreaEffectId, "WIDTH", &fWidth);
        pAreaEffects->GetFLOATEntry(m_nAreaEffectId, "LENGTH", &fLength);
        SetShape(SHAPE_RECTANGLE, fWidth, fLength);
    }

    CExoString sOnEnter;
    pAreaEffects->GetCExoStringEntry(m_nAreaEffectId, "ONENTER", &sOnEnter);
    m_asScripts[SCRIPT_ON_ENTER] = sOnEnter;

    CExoString sHeartbeat;
    pAreaEffects->GetCExoStringEntry(m_nAreaEffectId, "HEARTBEAT", &sHeartbeat);
    m_asScripts[SCRIPT_HEARTBEAT] = sHeartbeat;

    CExoString sOnExit;
    pAreaEffects->GetCExoStringEntry(m_nAreaEffectId, "ONEXIT", &sOnExit);
    m_asScripts[SCRIPT_ON_EXIT] = sOnExit;

    CExoString sLabel;
    pAreaEffects->GetCExoStringEntry(m_nAreaEffectId, "LABEL", &sLabel);
    SetTag(sLabel);
#ifdef _XBOX
    g_pAppManager->GetServerExoApp()->GetModule()->AddObjectToLookupTable(m_sTag, GetId());
#else
    g_pAppManager->m_pServerExoApp->GetModule()->AddObjectToLookupTable(
        m_sTag, m_nId);
#endif
}
// PC 0x00571F70 GOG 0x005720A0 Xbox 0x002786C0
BOOL CSWSAreaOfEffectObject::LoadEffect(CResGFF* pRes, CResStruct* pStruct)
{
    if (NWSSPELLIMPACT_DEBUG)
    {
        EXOLOG("CSWSAreaOfEffectObject::LoadEffect() position %f %f %f\n", GetPosition().m_fX, GetPosition().m_fY, GetPosition().m_fZ);
    }
    BOOL bSuccess;
    unsigned char nShape;
    float fRadius;
    float fWidth;
    float fLength;

    SetTag(pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess, ""));

    m_nAreaEffectId = pRes->ReadFieldINT(pStruct, "AreaEffectId", bSuccess, 0);
    m_EffectSpellId = pRes->ReadFieldDWORD(pStruct, "SpellId", bSuccess, 0);
    nShape = pRes->ReadFieldBYTE(pStruct, "Shape", bSuccess, 0);
    m_nLastSpellCastMetaType = pRes->ReadFieldBYTE(pStruct, "MetaMagicType", bSuccess, 0);
    m_nSpellSaveDC = pRes->ReadFieldINT(pStruct, "SpellSaveDC", bSuccess, 0);
    m_nSpellLevel = pRes->ReadFieldINT(pStruct, "SpellLevel", bSuccess, 0);

    if (nShape == SHAPE_CIRCLE)
    {
        fRadius = pRes->ReadFieldFLOAT(pStruct, "Radius", bSuccess, 0.0f);
        SetShape(SHAPE_CIRCLE, fRadius, 0.0f);
    }
    else if (nShape == SHAPE_RECTANGLE)
    {
        fLength = pRes->ReadFieldFLOAT(pStruct, "Length", bSuccess, 0.0f);
        fWidth = pRes->ReadFieldFLOAT(pStruct, "Width", bSuccess, 0.0f);
        SetShape(SHAPE_RECTANGLE, fWidth, fLength);
    }

    m_oidCreator = pRes->ReadFieldDWORD(pStruct, "CreatorId", bSuccess, 0);
    m_oidLinkedToObj = pRes->ReadFieldDWORD(pStruct, "LinkedToObject", bSuccess, 0);
    m_oidLastEntered =
        pRes->ReadFieldDWORD(pStruct, "LastEntered", bSuccess, 0);
    m_oidLastLeft = pRes->ReadFieldDWORD(pStruct, "LastLeft", bSuccess, 0);
    m_nDuration = pRes->ReadFieldDWORD(pStruct, "Duration", bSuccess, 0);
    m_nDurationType = pRes->ReadFieldBYTE(pStruct, "DurationType", bSuccess, 0);
    m_nLastHeartbeatScriptCalendarDay =
        pRes->ReadFieldDWORD(pStruct, "LastHrtbtDay", bSuccess, 0);
    m_nLastHeartbeatScriptTimeOfDay =
        pRes->ReadFieldDWORD(pStruct, "LastHrtbtTime", bSuccess, 0);

    return TRUE;
}
// PC 0x005721F0 GOG 0x00572320 Xbox 0x00278920
BOOL CSWSAreaOfEffectObject::SaveEffect(CResGFF* pRes, CResStruct* pStruct)
{
    Vector vPosition;
    Vector vOrientation;

    pRes->WriteFieldCExoString(pStruct, m_sTag, "Tag");
    pRes->WriteFieldINT(pStruct, m_nAreaEffectId, "AreaEffectId");
    pRes->WriteFieldDWORD(pStruct, GetEffectSpellId(), "SpellId");
    pRes->WriteFieldBYTE(pStruct, m_nShape, "Shape");
    pRes->WriteFieldBYTE(pStruct, m_nLastSpellCastMetaType, "MetaMagicType");
    pRes->WriteFieldINT(pStruct, m_nSpellSaveDC, "SpellSaveDC");
    pRes->WriteFieldINT(pStruct, m_nSpellLevel, "SpellLevel");

    if (m_nShape == SHAPE_CIRCLE)
    {
        pRes->WriteFieldFLOAT(pStruct, GetRadius(), "Radius");
    }
    else if (m_nShape == SHAPE_RECTANGLE)
    {
        pRes->WriteFieldFLOAT(pStruct, m_fLength, "Length");
        pRes->WriteFieldFLOAT(pStruct, m_fWidth, "Width");
    }

    pRes->WriteFieldDWORD(pStruct, m_oidCreator, "CreatorId");
    pRes->WriteFieldDWORD(pStruct, m_oidLinkedToObj, "LinkedToObject");
    pRes->WriteFieldDWORD(pStruct, m_oidLastEntered, "LastEntered");
    pRes->WriteFieldDWORD(pStruct, m_oidLastLeft, "LastLeft");
    pRes->WriteFieldDWORD(pStruct, m_nDuration, "Duration");
    pRes->WriteFieldBYTE(pStruct, m_nDurationType, "DurationType");
    pRes->WriteFieldDWORD(pStruct, m_nLastHeartbeatScriptCalendarDay, "LastHrtbtDay");
    pRes->WriteFieldDWORD(pStruct, m_nLastHeartbeatScriptTimeOfDay, "LastHrtbtTime");
    pRes->WriteFieldCExoString(pStruct, m_asScripts[0], "OnHeartbeat");
    pRes->WriteFieldCExoString(pStruct, m_asScripts[1], "OnUserDefined");
    pRes->WriteFieldCExoString(pStruct, m_asScripts[2], "OnObjEnter");
    pRes->WriteFieldCExoString(pStruct, m_asScripts[3], "OnObjExit");

    vPosition = GetPosition();
    pRes->WriteFieldFLOAT(pStruct, vPosition.m_fX, "PositionX");
    pRes->WriteFieldFLOAT(pStruct, vPosition.m_fY, "PositionY");
    pRes->WriteFieldFLOAT(pStruct, vPosition.m_fZ, "PositionZ");

    vOrientation = m_vOrientation;
    pRes->WriteFieldFLOAT(pStruct, vOrientation.m_fX, "OrientationX");
    pRes->WriteFieldFLOAT(pStruct, vOrientation.m_fY, "OrientationY");
    pRes->WriteFieldFLOAT(pStruct, vOrientation.m_fZ, "OrientationZ");

    return TRUE;
}
// PC 0x00572460 GOG 0x00572590 Xbox 0x00278B90
void CSWSAreaOfEffectObject::SetCreator(OBJECT_ID oidCreator)
{
    if (NWSSPELLIMPACT_DEBUG)
    {
        EXOLOG("CSWSAreaOfEffectObject::SetCreator() position %f %f %f\n", GetPosition().m_fX, GetPosition().m_fY, GetPosition().m_fZ);
    }
    CSWSCreature* pCreator;
    CSWSpell* pSpell;

    m_oidCreator = oidCreator;

    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    pCreator = pServer->GetCreatureByGameObjectID(oidCreator);
    if (pCreator != NULL && pCreator->GetEffectSpellId() != -1)
    {
        m_nLastSpellCastMetaType = pCreator->m_nLastSpellCastMetaType;
        m_nSpellSaveDC =
            pCreator->CalculateSpellSaveDC(pCreator->GetEffectSpellId());

        if (pCreator->m_nLastSpellCastMultiClass != CASTING_CLASS_INNATE_FF &&
            pCreator->m_nLastSpellCastMultiClass != CASTING_CLASS_INNATE_FE)
        {
            unsigned char nClass = pCreator->m_nLastSpellCastMultiClass;
            m_nSpellLevel = pCreator->m_pStats->GetClassLevel(nClass, TRUE);
        }
        else
        {
            pSpell = g_pRules->m_pSpellArray->GetSpell(
                pCreator->GetEffectSpellId());
            if (pSpell != NULL)
            {
                m_nSpellLevel = pSpell->m_nInnateLevel * 2 - 1;
            }
        }
    }
}
// PC 0x00572530 GOG 0x00572660 Xbox 0x00278DB0
BOOL CSWSAreaOfEffectObject::LineSegmentIntersectAreaOfEffect(
    Vector vStart, Vector vEnd)
{
    if (m_nShape == SHAPE_CIRCLE)
    {
        if (vEnd.m_fX == vStart.m_fX)
        {
            float fOffset = GetPosition().m_fX - vEnd.m_fX;
            if (-m_fRadius > fOffset || fOffset > m_fRadius)
                return FALSE;
            float fMaximum = vStart.m_fY > vEnd.m_fY ?
                vStart.m_fY : vEnd.m_fY;
            float fMinimum = vStart.m_fY < vEnd.m_fY ?
                vStart.m_fY : vEnd.m_fY;
            float fHalfHeight = (float)sqrt(m_fRadius * m_fRadius -
                                           fOffset * fOffset);
            if (GetPosition().m_fY - fHalfHeight <= fMinimum &&
                GetPosition().m_fY - fHalfHeight >= fMaximum)
                return TRUE;
            if (fHalfHeight + GetPosition().m_fY <= fMinimum &&
                fHalfHeight + GetPosition().m_fY >= fMaximum)
                return TRUE;
            return FALSE;
        }

        float fSlope = (vEnd.m_fY - vStart.m_fY) /
                       (vEnd.m_fX - vStart.m_fX);
        float fIntercept = vEnd.m_fY - fSlope * vEnd.m_fX;
        float fA = fSlope * fSlope + 1.0f;
        float fB = 2.0f * ((fIntercept - GetPosition().m_fY) * fSlope -
                          GetPosition().m_fX);
        float fC = (GetPosition().m_fX * GetPosition().m_fX) -
                   (fIntercept - GetPosition().m_fY) *
                       (fIntercept - GetPosition().m_fY) -
                   m_fRadius * m_fRadius;
        float fDiscriminant = fB * fB - fC * fA * 4.0f;
        if (fDiscriminant < 0.0f)
            return FALSE;
        float fRoot = sqrtf(fDiscriminant);
        float fFirstX = (float)((-fB - fRoot) / (fA + fA));
        float fSecondX = (float)((fRoot - fB) / (fA + fA));
        float fMaximum = vStart.m_fX > vEnd.m_fX ? vStart.m_fX : vEnd.m_fX;
        float fMinimum = vStart.m_fX < vEnd.m_fX ? vStart.m_fX : vEnd.m_fX;
        if (fMinimum >= fFirstX && fMaximum <= fFirstX)
            return TRUE;
        if (fMinimum >= fSecondX && fMaximum <= fSecondX)
            return TRUE;
        return FALSE;
    }

    CSWSArea* pArea = GetArea();
    if (pArea == NULL)
        return FALSE;
    for (int nCorner = 0; nCorner < AREA_OF_EFFECT_VERTEX_COUNT; nCorner++)
    {
        int nNext = nCorner != 3 ? nCorner + 1 : 0;
        float fHitX, fHitY;
        if (pArea->IntersectLineSegments(
                vStart.m_fX, vStart.m_fY, vEnd.m_fX, vEnd.m_fY,
                m_pVertices[nCorner].m_fX,
                m_pVertices[nCorner].m_fY,
                m_pVertices[nNext].m_fX,
                m_pVertices[nNext].m_fY, &fHitX, &fHitY) == 1)
            return TRUE;
    }
    return FALSE;
}
// PC 0x00572990 GOG 0x00572AC0 Xbox 0x00279240
inline void CSWSCreature::AddToAreaOfEffectObjects(OBJECT_ID oidObject)
{
    m_aLinkedAreaOfEffectObjects.Add(oidObject);
}
// PC 0x005729D0 GOG 0x00572B00 Xbox 0x00279280
void CSWSAreaOfEffectObject::SetTargetObjID(OBJECT_ID oidTarget)
{
    CGameObject* pObject;

    if (m_oidLinkedToObj != CGameObjectArray::INVALIDOBJID)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        if (pServer->GetObjectArray()->GetGameObject(
                m_oidLinkedToObj, &pObject) == CGameObjectArray::SUCCESS &&
            pObject != NULL)
        {
            OBJECT_ID oidSelf = m_nId;
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            pCreature->m_aLinkedAreaOfEffectObjects.Remove(oidSelf);
        }
    }

    m_oidLinkedToObj = oidTarget;
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    if (pServer->GetObjectArray()->GetGameObject(
            oidTarget, &pObject) == CGameObjectArray::SUCCESS &&
        pObject != NULL)
    {
        OBJECT_ID oidSelf = m_nId;
        pObject->AsSWSCreature()->AddToAreaOfEffectObjects(oidSelf);
    }
}
// PC 0x00573140 GOG 0x00573270 Xbox 0x00279970
void CSWSAreaOfEffectObject::AIUpdate()
{
    unsigned __int64 nTimer;
    unsigned long nNowDay;
    unsigned long nNowTime;
    unsigned long nElapsedDay;
    unsigned long nElapsedTime;
    unsigned long nHeartbeatDay;
    unsigned long nHeartbeatTime;

    nTimer = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetWorldTimer()->GetWorldTime(
            &nNowDay, &nNowTime);
    }
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetWorldTimer()->SubtractWorldTimes(
            nNowDay, nNowTime, m_nLastUpdateCalendarDay, m_nLastUpdateTimeOfDay,
            &nElapsedDay, &nElapsedTime);
    }
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        pServer->GetWorldTimer()->SubtractWorldTimes(
            nNowDay, nNowTime, m_nLastHeartbeatScriptCalendarDay, m_nLastHeartbeatScriptTimeOfDay,
            &nHeartbeatDay, &nHeartbeatTime);
    }

    m_nLastUpdateCalendarDay = nNowDay;
    m_nLastUpdateTimeOfDay = nNowTime;
    m_nElapsedTime = nElapsedTime;

    if (nHeartbeatTime >= HEARTBEAT_INTERVAL)
    {
        if (m_nLastHeartbeatScriptTimeOfDay != 0)
        {
            g_pVirtualMachine->RunScript(&m_asScripts[SCRIPT_HEARTBEAT], m_nId, 1);
        }
        m_nLastHeartbeatScriptTimeOfDay = nNowTime;
        m_nLastHeartbeatScriptCalendarDay = nNowDay;
    }

    if (m_oidLinkedToObj != CGameObjectArray::INVALIDOBJID &&
        m_nShape == SHAPE_CIRCLE)
    {
        CGameObject* pObject;
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        if (pServer->GetObjectArray()->GetGameObject(
                m_oidLinkedToObj, &pObject) == CGameObjectArray::SUCCESS &&
            pObject != NULL)
        {
            Vector vPosition = ((CSWSObject*)pObject)->m_vPosition;
            if (GetArea() != NULL)
            {
                UpdateSubAreas(&vPosition);
            }
            SetPosition(vPosition, TRUE, TRUE, FALSE);
        }
        else
        {
            OBJECT_ID oidSelf = m_nId;
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            pServer->GetServerAIMaster()->
                AddEventDeltaTime(0, 0, oidSelf, oidSelf,
                                  CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
        }
    }

    if (m_nDurationType == DURATION_TYPE_TEMPORARY)
    {
        if (m_nDuration <= nElapsedTime)
        {
            CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
            pServer->GetServerAIMaster()->
                AddEventDeltaTime(0, 0, m_nId, m_nId,
                                  CServerAIMaster::EVENT_DESTROY_OBJECT, NULL);
            return;
        }
        m_nDuration -= nElapsedTime;
    }

    RunActions(nNowDay, nNowTime, nTimer);
}
// PC 0x00573360 GOG 0x00573490 Xbox 0x00279B90
void CSWSAreaOfEffectObject::AddToArea(CSWSArea* pArea, float fX, float fY,
                                      float fZ, BOOL bLoadingGame)
{
    if (pArea != NULL)
    {
        SetArea(pArea);
        SetPosition(Vector(fX, fY, fZ), FALSE, TRUE, FALSE);

        if (m_nShape == SHAPE_RECTANGLE && m_pVertices != NULL)
        {
            Vector vForward = normalize(m_vOrientation);
            Vector vSide(-vForward.m_fY, vForward.m_fX, vForward.m_fZ);

            float fWidth = m_fWidth;
            m_pVertices[0] = vForward * m_fLength + vSide * fWidth;
            m_pVertices[1] = vForward * m_fLength - vSide * m_fWidth;
            m_pVertices[2] = -vForward * m_fLength - vSide * m_fWidth;
            m_pVertices[3] = -vForward * m_fLength + vSide * m_fWidth;

            for (int nCorner = 0; nCorner < AREA_OF_EFFECT_VERTEX_COUNT; nCorner++)
            {
                m_pVertices[nCorner] =
                    m_pVertices[nCorner] / 2.0f + GetPosition();
            }
        }

        GetArea()->AddObjectToArea(m_nId, bLoadingGame);
        GetArea()->AddSubArea(this);
        SetAnimation(1);
        UpdateSubAreas(NULL);
    }
}
// PC 0x00572A70 GOG 0x00572BA0 Xbox 0x00279320
void CSWSAreaOfEffectObject::UpdateSubAreas(Vector* pvLastPosition)
{
    if (GetArea() == NULL)
    {
        return;
    }

    CSWSArea* pArea = GetArea();
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    int nStartIndex = 0;
    float fMinX = GetPosition().m_fX;
    float fMaxX = fMinX;

    if (pvLastPosition != NULL)
    {
        fMinX = min(GetPosition().m_fX, pvLastPosition->m_fX);
        fMaxX = max(GetPosition().m_fX, pvLastPosition->m_fX);
    }

    GetArea()->GetFirstObjectIndiceByX(&nStartIndex, fMinX - m_fRadius);

    for (int nObject = nStartIndex; nObject < pArea->m_aGameObjects.num;
         nObject++)
    {
        CGameObject* pObject;
        if (pObjectArray->GetGameObject(pArea->m_aGameObjects[nObject],
                                        &pObject) == CGameObjectArray::SUCCESS &&
            pObject->AsSWSObject() != NULL)
        {
            if (pObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
            {
                CSWSCreature* pCreature = pObject->AsSWSCreature();
                OBJECT_ID oidSelf = m_nId;
                int nInSubArea = pCreature->m_aInSubAreas.Contains(oidSelf);

                BOOL bInside;
                if (m_nShape == SHAPE_CIRCLE)
                {
                    if (pvLastPosition != NULL)
                    {

                        Vector vClosest;
                        vClosest = segmentproject(
                            GetPosition(), *pvLastPosition,
                            pCreature->m_vPosition + GetPosition());
                        Vector vOffset = pCreature->m_vPosition - vClosest;
                        float fDistance = vOffset * vOffset;
                        float fRadius = m_fRadius;
                        if (fDistance <= fRadius * fRadius)
                        {
                            Vector vLast =
                                pCreature->m_vPosition - *pvLastPosition;
                            if (vLast * vLast > m_fRadius * m_fRadius &&
                                nInSubArea == 0)
                            {

                                pCreature->m_aInSubAreas.AddUnique(m_nId);
                                CScriptEvent* pEvent = new CScriptEvent;
                                pEvent->m_nType =
                                    CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
                                pEvent->SetObjectID(0, pCreature->GetId());
                                OBJECT_ID oidCreature = pCreature->GetId();
                                CAppManager* pAppManager = g_pAppManager;
                                pAppManager->GetServerExoApp()->GetServerAIMaster()->
                                    AddEventDeltaTime(0, 0, oidCreature, m_nId,
                                                      CServerAIMaster::EVENT_SIGNAL_EVENT,
                                                      pEvent);
                                nInSubArea = 1;
                                bInside = FALSE;
                            }
                            else
                            {
                                bInside = TRUE;
                            }
                        }
                        else
                        {
                            bInside = FALSE;
                        }
                    }
                    else
                    {
                        Vector vOffset =
                            pCreature->m_vPosition - GetPosition();
                        float fDistance = vOffset * vOffset;
                        if (!(fDistance <= m_fRadius * m_fRadius))
                        {
                            bInside = FALSE;
                        }
                        else
                        {
                            bInside = TRUE;
                        }
                    }
                }
                else if (InAreaOfEffect(pCreature->m_vPosition) == TRUE)
                {
                    bInside = TRUE;
                }
                else
                {
                    bInside = FALSE;
                }

                if (bInside && nInSubArea == 0)
                {
                    pCreature->m_aInSubAreas.AddUnique(GetId());
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER;
                    pEvent->SetObjectID(0, pCreature->m_nId);
                    OBJECT_ID oidCreature = pCreature->GetId();
                    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                    pServer->GetServerAIMaster()->
                        AddEventDeltaTime(0, 0, oidCreature, GetId(),
                                          CServerAIMaster::EVENT_SIGNAL_EVENT,
                                          pEvent);
                }

                if (!bInside && nInSubArea != 0)
                {
                    pCreature->m_aInSubAreas.Remove(m_nId);
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_EXIT;
                    pEvent->SetObjectID(0, pCreature->GetId());
                    OBJECT_ID oidCreature = pCreature->GetId();
                    CAppManager* pAppManager = g_pAppManager;
                    pAppManager->GetServerExoApp()->GetServerAIMaster()->
                        AddEventDeltaTime(0, 0, oidCreature, m_nId,
                                          CServerAIMaster::EVENT_SIGNAL_EVENT,
                                          pEvent);
                }

                if (bInside)
                {
                    continue;
                }
            }

            if (pObject->AsSWSObject()->m_vPosition.m_fX - fMaxX > m_fRadius)
            {
                break;
            }
        }
    }
}
// PC 0x00573700 GOG 0x00573830 Xbox 0x00279F80
void CSWSAreaOfEffectObject::RemoveFromArea()
{
    if (GetArea() != NULL)
    {
        RemoveFromSubAreas(TRUE);
        GetArea()->RemoveObjectFromArea(m_nId);
        GetArea()->RemoveSubArea(this);
    }

    SetArea(NULL);
    SetPosition(Vector(), TRUE, TRUE, FALSE);
    SetAnimation(0);
}
// PC 0x00573790 GOG 0x005738C0 Xbox 0x0027A000
void CSWSAreaOfEffectObject::JumpToPoint(CSWSArea* pArea,
                                        const Vector& vPosition)
{
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServer->GetCreatureByGameObjectID(m_oidLinkedToObj);

    if (pCreature != NULL)
    {
        if (GetArea() == pArea)
        {
            pCreature->m_aInSubAreas.Remove(m_nId);
            RemoveFromSubAreas(FALSE);
            SetPosition(vPosition, TRUE, TRUE, FALSE);
            pCreature->m_aInSubAreas.AddUnique(m_nId);
            UpdateSubAreas(NULL);
        }
    }
}
// PC 0x00573800 GOG 0x00573930 Xbox 0x0027A070
CSWSAreaOfEffectObject::~CSWSAreaOfEffectObject()
{
    CGameObject* pObject;

    if (m_oidLinkedToObj != CGameObjectArray::INVALIDOBJID)
    {
        CServerExoApp* pServer = g_pAppManager->m_pServerExoApp;
        if (pServer->GetObjectArray()->GetGameObject(
                m_oidLinkedToObj, &pObject) == CGameObjectArray::SUCCESS)
        {
            OBJECT_ID oidSelf = m_nId;
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            pCreature->m_aLinkedAreaOfEffectObjects.Remove(oidSelf);
        }
    }

    RemoveFromArea();
    if (m_pVertices != NULL)
    {
        delete [] m_pVertices;
    }

    g_pAppManager->m_pServerExoApp->GetServerAIMaster()->RemoveObject(this);
    CSWSModule* pModule = g_pAppManager->m_pServerExoApp->GetModule();
    if (pModule != NULL)
    {
        OBJECT_ID oidSelf = m_nId;
        pModule->RemoveObjectFromLookupTable(m_sTag, oidSelf);
    }
}
// PC 0x00573910 GOG 0x00573A40 Xbox 0x0027A140
void CSWSAreaOfEffectObject::EventHandler(unsigned long nEventId,
                                          OBJECT_ID oidCaller,
                                          void* pEventData,
                                          unsigned long nCalendarDay,
                                          unsigned long nTimeOfDay)
{
    if (nEventId == CServerAIMaster::EVENT_TIMED_EVENT)
    {
        if (pEventData != NULL)
        {
            g_pVirtualMachine->RunScriptSituation(pEventData, m_nId, TRUE);
        }
    }
    else if (nEventId == CServerAIMaster::EVENT_SIGNAL_EVENT)
    {
        CScriptEvent* pEvent = (CScriptEvent*)pEventData;
        if (pEvent->m_nType == CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_ENTER)
        {
            m_oidLastEntered = pEvent->GetObjectID(0);
            g_pVirtualMachine->RunScript(&m_asScripts[2], m_nId, 1);
        }
        else if (pEvent->m_nType == CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_EXIT)
        {
            m_oidLastLeft = pEvent->GetObjectID(0);
            g_pVirtualMachine->RunScript(&m_asScripts[3], m_nId, 1);
        }
        delete pEvent;
    }
    else if (nEventId == CServerAIMaster::EVENT_DESTROY_OBJECT)
    {
        if (m_bDestroyable)
        {
            RemoveFromArea();
            delete this;
        }
    }
}
// PC 0x00572F90 GOG 0x005730C0 Xbox 0x002797F0
void CSWSAreaOfEffectObject::RemoveFromSubAreas(BOOL bNotify)
{
    CSWSArea* pArea = GetArea();
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetServerExoApp()->GetObjectArray();
    CGameObject* pObject;

    for (int nObject = 0; nObject < pArea->m_aGameObjects.num; nObject++)
    {
        if (pObjectArray->GetGameObject(pArea->m_aGameObjects[nObject],
                                        &pObject) == CGameObjectArray::SUCCESS &&
            pObject->m_nObjectType == SW_OBJECT_TYPE_CREATURE)
        {
            CSWSCreature* pCreature = pObject->AsSWSCreature();
            if (InAreaOfEffect(pCreature->m_vPosition))
            {
                OBJECT_ID oidSelf = m_nId;
                if (pCreature->m_aInSubAreas.Contains(oidSelf))
                {
                    pCreature->m_aInSubAreas.Remove(oidSelf);
                    CScriptEvent* pEvent = new CScriptEvent;
                    pEvent->m_nType = CSWSSCRIPTEVENT_EVENTTYPE_ON_OBJECT_EXIT;
                    pEvent->SetObjectID(0, pCreature->GetId());
                    if (!bNotify)
                    {
                        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
                        OBJECT_ID oidCreature = pCreature->GetId();
                        pServer->GetServerAIMaster()->
                            AddEventDeltaTime(0, 0, oidCreature,
                                              m_nId,
                                              CServerAIMaster::EVENT_SIGNAL_EVENT,
                                              pEvent);
                    }
                    else
                    {
                        EventHandler(CServerAIMaster::EVENT_SIGNAL_EVENT,
                                     pCreature->GetId(), pEvent, 0, 0);
                    }
                }
            }
        }
    }
}
// PC 0x005728C0 GOG 0x005729F0 Xbox 0x00279150
BOOL CSWSAreaOfEffectObject::InAreaOfEffect(Vector vPosition)
{
    Vector vOffset = vPosition - GetPosition();
    int nCorner;
    int nNext;

    if (vOffset * vOffset <= m_fRadius * m_fRadius)
    {
        if (m_nShape == SHAPE_CIRCLE)
        {
            return TRUE;
        }

        for (nCorner = 0; nCorner < AREA_OF_EFFECT_VERTEX_COUNT; nCorner++)
        {
            nNext = nCorner == 3 ? 0 : nCorner + 1;
            Vector vToPoint = vPosition - m_pVertices[nCorner];
            Vector vEdge = m_pVertices[nNext] - m_pVertices[nCorner];
            if (cross(vEdge, vToPoint).m_fZ > 0.0f)
            {
                return FALSE;
            }
        }

        return TRUE;
    }

    return FALSE;
}
// PC 0x00571B50 GOG 0x00571C80 Xbox 0x00278340
Vector CSWSAreaOfEffectObject::GetPosition()
{
    CGameObject* pObject;

    if (m_oidLinkedToObj != CGameObjectArray::INVALIDOBJID && m_nShape == SHAPE_CIRCLE)
    {
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        if (pServer->GetObjectArray()->GetGameObject(m_oidLinkedToObj, &pObject) ==
                CGameObjectArray::SUCCESS && pObject != NULL)
        {
            return pObject->AsSWSCreature()->m_vPosition;
        }
    }

    return GetPosition();
}
// PC 0x00571BE0 GOG 0x00571D10 Xbox 0x002783D0
void CSWSAreaOfEffectObject::SetDuration(unsigned char nDurationType,
                                         float fDuration)
{
    m_nDurationType = nDurationType;

    if (fDuration > 0.0f)
    {
        m_nDuration = (unsigned long)(fDuration * 1000.0f);
    }
}
