#include "clientaimaster.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "nwsobject.h"
#include "nwcmodule.h"
#include "nwccreature.h"
#include "nwccreatureappearance.h"

static unsigned __int64 g_starttime;
static unsigned __int64 g_endtime;
float g_AIModuleTime2 = 0;
float g_AIObjectTime = 0;
// PC 0x00650780 GOG 0x00650630 Xbox 0x00030F30
BOOL CClientAIList::AddObject(CSWCObject* pObject)
{
    CExoLinkedListNode* pPos = m_lstObjects.GetHeadPos();

    while (pPos != NULL)
    {
        if ((OBJECT_ID)m_lstObjects.GetAtPos(pPos) == pObject->m_nId)
        {
            return FALSE;
        }
        m_lstObjects.GetNext(pPos);
    }

    m_nCount++;
    pObject->m_pAIListPos =
        m_lstObjects.AddTail((OBJECT_ID*)pObject->m_nId);
    if (m_pCurrent == NULL)
    {
        m_pCurrent = pObject->m_pAIListPos;
    }
    return TRUE;
}
// PC 0x006507F0 GOG 0x006506A0 Xbox 0x00030FA0
BOOL CClientAIList::RemoveObject(CSWCObject* pObject)
{
    CExoLinkedListNode* pPos = pObject->m_pAIListPos;

    if (pPos == NULL)
    {
        return TRUE;
    }

    if (m_pCurrent == pPos)
    {
        m_lstObjects.GetNext(m_pCurrent);
        if (m_pCurrent == NULL)
        {
            m_pCurrent = m_lstObjects.GetHeadPos();
            if (m_pCurrent == pPos)
            {
                m_pCurrent = NULL;
            }
        }
    }

    m_nCount--;
    m_lstObjects.Remove(pPos);
    pObject->m_pAIListPos = NULL;
    return FALSE;
}
// PC 0x00650850 GOG 0x00650700 Xbox 0x00031000
CSWCObject* CClientAIList::GetNextObject()
{
    if (m_lstObjects.GetHeadPos() == NULL)
    {
        return NULL;
    }

    m_lstObjects.GetNext(m_pCurrent);
    if (m_pCurrent == NULL)
    {
        m_pCurrent = m_lstObjects.GetHeadPos();
    }

    CGameObject* pGameObject =
        g_pAppManager->m_pClientExoApp->m_pcExoAppInternal->GetGameObject(
            (OBJECT_ID)m_lstObjects.GetAtPos(m_pCurrent));
    CSWCObject* pObject = pGameObject != NULL ? pGameObject->AsSWCObject() : NULL;
    return pObject;
}
// PC 0x006508C0 GOG 0x00650770 Xbox 0x00031070
int CClientAIMaster::UpdateState()
{
    CSWCObject* pObject = m_lstObjects.GetNextObject();
    int nCount = m_lstObjects.m_nCount;

    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    if (pObject != NULL)
    {
        while (nCount > 0)
        {
            if (pObject != NULL)
            {
                pObject->AIUpdate();
            }
            pObject = m_lstObjects.GetNextObject();
            nCount--;
        }
    }
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_AIObjectTime = (float)(int)(g_endtime - g_starttime) * 0.001f;

    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    __int64 nSnapshotDifference =
        pClientExoApp->m_pcExoAppInternal->m_pPauseTimer
            ->GetSnapshotTimeDifference();
    pClientExoApp->GetModule()->Update((float)nSnapshotDifference / 1000000.0f);
    g_endtime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    g_AIModuleTime2 =
        (float)(int)(g_endtime - g_starttime) * 0.001f;
    return g_endtime - g_starttime;
}

// Dead code: not in the PC executable
BOOL CClientAIMaster::NoCreaturesOnLine(float fStartX, float fStartY, float fEndX, float fEndY,
                                        OBJECT_ID oidIgnore, float fRadius)
{
    if (fEndX == fStartX && fEndY == fStartY)
    {
        return TRUE;
    }

    float fDeltaX = fEndX - fStartX;
    float fMaxX = (fEndX > fStartX) ? fEndX : fStartX;
    float fMinX = (fEndX < fStartX) ? fEndX : fStartX;
    float fMaxY = (fEndY > fStartY) ? fEndY : fStartY;
    float fMinY = (fEndY < fStartY) ? fEndY : fStartY;
    float fIntercept;
    float fSlope;
    float fNormal;
    if (fDeltaX != 0.0f)
    {
        fSlope = (fEndY - fStartY) / fDeltaX;
        fIntercept = fStartY - fStartX * fSlope;
        fNormal = sqrtf(1.0f / (fSlope * fSlope + 1.0f));
    }
    else
    {
        fSlope = 0.0f;
        fIntercept = 0.0f;
    }

    CSWCObject* pFirstObject = m_lstObjects.GetNextObject();
    CSWCObject* pObject = pFirstObject;
    if (pFirstObject == NULL)
    {
        return TRUE;
    }

    do
    {
        if (pObject != NULL && pObject->GetId() != oidIgnore &&
            pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            float fDistance = pObject->AsSWCCreature()->m_pAppearance->m_fPersonalSpace + fRadius;
            float fX = pObject->m_vPosition.m_fX;
            float fY = pObject->m_vPosition.m_fY;
            if (fDeltaX != 0.0f)
            {
                float fLineY = fSlope * fX + fIntercept;
                float fOffset = fabsf(fY - fLineY) * fNormal;
                if (fOffset < fDistance)
                {
                    float fSign = 1.0f;
                    if (fLineY > fY)
                    {
                        fSign = -1.0f;
                    }
                    float fFootX = fSign * fOffset * fSlope * fNormal + fX;
                    if (fFootX >= fMinX && fMaxX >= fFootX)
                    {
                        return FALSE;
                    }
                }
                if (magnitude(Vector(fX - fEndX, fY - fEndY, 0.0f)) <= fDistance)
                {
                    return FALSE;
                }
            }
            else if (fMinY >= fY)
            {
                if (magnitude(Vector(fX - fMinX, fY - fMinY, 0.0f)) <= fDistance)
                {
                    return FALSE;
                }
            }
            else if (fY >= fMaxY)
            {
                if (magnitude(Vector(fX - fMaxX, fY - fMaxY, 0.0f)) <= fDistance)
                {
                    return FALSE;
                }
            }
            else if (fX >= fMaxX - fDistance && fDistance + fMaxX >= fX)
            {
                return FALSE;
            }
        }
        pObject = m_lstObjects.GetNextObject();
    }
    while (pObject != pFirstObject);

    return TRUE;
}
// PC 0x00650A30 GOG 0x006508E0 Xbox 0x000311E0
BOOL CClientAIMaster::AddObject(CSWCObject* pObject)
{
    return m_lstObjects.AddObject(pObject);
}
// PC 0x00650A40 GOG 0x006508F0 Xbox 0x000311F0
BOOL CClientAIMaster::RemoveObject(CSWCObject* pObject)
{
    return m_lstObjects.RemoveObject(pObject);
}
// PC 0x00650A50 GOG 0x00650900 Xbox 0x00031200
CClientAIList::~CClientAIList()
{
    while (!m_lstObjects.IsEmpty())
    {
        OBJECT_ID nId = (OBJECT_ID)m_lstObjects.GetHead();
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        CClientExoAppInternal* pInternal = pClientExoApp->m_pcExoAppInternal;
        CGameObject* pGameObject = pInternal->GetGameObject(nId);
        RemoveObject(pGameObject->AsSWCObject());
    }
}
// PC 0x00650B50 GOG 0x00650A00 Xbox 0x000312C0
CClientAIMaster::CClientAIMaster()
{
}
// PC 0x00650B70 GOG 0x00650A20 Xbox 0x00031300
CClientAIMaster::~CClientAIMaster()
{
}
// PC 0x00650770 GOG 0x00650620 Xbox 0x00171F80
void CClientAIMaster::SetExoAppInternal(CClientExoAppInternal* pInternal)
{
    m_pExoAppInternal = pInternal;
}
