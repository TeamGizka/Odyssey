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
// PC 0x006047A0  Xbox 0x00034780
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
// PC 0x00604810  Xbox 0x000347F0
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
// PC 0x00604870  Xbox 0x00034850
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

    OBJECT_ID nId = (OBJECT_ID)m_lstObjects.GetAtPos(m_pCurrent);
    CClientExoAppInternal* pInternal =
        g_pAppManager->m_pClientExoApp->m_pcExoAppInternal;
    CGameObject* pGameObject = pInternal->GetGameObject(nId);
    CSWCObject* pObject =
        pGameObject != NULL ? pGameObject->AsSWCObject() : NULL;
    return pObject;
}
// PC 0x006048C0  Xbox 0x000348A0
int CClientAIMaster::UpdateState()
{
    CSWCObject* pObject = m_lstObjects.GetNextObject();
    int nCount = m_lstObjects.m_nCount;

    g_starttime = g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
    if (pObject != NULL && nCount > 0)
    {
        do
        {
            if (pObject != NULL)
            {
                pObject->AIUpdate();
            }
            pObject = m_lstObjects.GetNextObject();
            nCount--;
        } while (nCount != 0);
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
    if (fEndX == fStartX)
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

// PC 0x00604A20  Xbox 0x00034A00
BOOL CClientAIMaster::AddObject(CSWCObject* pObject)
{
    return m_lstObjects.AddObject(pObject);
}
// PC 0x00604A30  Xbox 0x00034A10
BOOL CClientAIMaster::RemoveObject(CSWCObject* pObject)
{
    return m_lstObjects.RemoveObject(pObject);
}
// PC 0x00604A40  Xbox 0x00034A20
CClientAIList::~CClientAIList()
{
    while (m_lstObjects.GetHeadPos() != NULL)
    {
        OBJECT_ID nId = (OBJECT_ID)m_lstObjects.GetHead();
        CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
        CClientExoAppInternal* pInternal = pClientExoApp->m_pcExoAppInternal;
        CGameObject* pGameObject = pInternal->GetGameObject(nId);
        RemoveObject(pGameObject->AsSWCObject());
    }
}
// PC 0x00604B20  Xbox 0x00034B00
CClientAIMaster::CClientAIMaster()
{
}
// PC 0x00604B40  Xbox 0x00034B20
CClientAIMaster::~CClientAIMaster()
{
}
// PC 0x00604790
void CClientAIMaster::SetExoAppInternal(CClientExoAppInternal* pInternal)
{
    m_pExoAppInternal = pInternal;
}
