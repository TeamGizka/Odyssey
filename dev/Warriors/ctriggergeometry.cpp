///////////////////////////////////////////////////////////////////////////////
//  ctriggergeometry.cpp
//
//  The outline of a trigger: its load and save, the tests against it and the
//  way it is drawn.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include <math.h>
#include "ctriggergeometry.h"
#include "resgff.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurtrigger.h"
#include "../Aurora/cdgeometry.h"

// How a trigger shows

const Vector CTriggerGeometry::COLOR_TRAP(1.0f, 0.0f, 0.0f);
const Vector CTriggerGeometry::COLOR_AREATRANSITION(0.0f, 0.0f, 1.0f);
const Vector CTriggerGeometry::COLOR_GENERIC(1.0f, 0.0f, 1.0f);
const Vector CTriggerGeometry::COLOR_SELECT(0.0f, 1.0f, 0.0f);
const float CTriggerGeometry::COLOR_ALPHA = 0.25f;
const float CTriggerGeometry::PULSE_FREQUENCY = 0.4f;
const float CTriggerGeometry::COLOR_UNDETECTABLE = 0.01f;

// PC 0x004FE180
CTriggerGeometry::CTriggerGeometry()
{
    m_pVertices = NULL;
    m_nVertices = 0;
    m_pPartTrigger = NULL;
    m_fMinX = FLT_MAX;
    m_fMaxX = -FLT_MAX;
    m_fMinY = FLT_MAX;
    m_fMaxY = -FLT_MAX;
}

// PC 0x004FE880
CTriggerGeometry::~CTriggerGeometry()
{
    Clean();
}

void CTriggerGeometry::Clean()
{
    RemoveFromRender();
    delete[] m_pVertices;
    m_pVertices = NULL;
    m_nVertices = 0;
}

// PC 0x004FE1B0
BOOL CTriggerGeometry::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cVertex;
    CResList cList;
    BOOL bSuccess;

    if (!pRes->GetList(&cList, pStruct, "Geometry"))
        return FALSE;
    m_nVertices = pRes->GetListCount(&cList);
    m_pVertices = new Vector[m_nVertices];
    for (unsigned int i = 0; i < m_nVertices; i++)
    {
        if (!pRes->GetListElement(&cVertex, &cList, i))
            return FALSE;

        Vector vVertex;
        vVertex = pRes->ReadFieldVector(&cVertex, "Vertex", bSuccess, Vector());
        m_pVertices[i] = vVertex;
        if (vVertex.m_fX < m_fMinX)
            m_fMinX = vVertex.m_fX;
        if (vVertex.m_fX > m_fMaxX)
            m_fMaxX = vVertex.m_fX;
        if (vVertex.m_fY < m_fMinY)
            m_fMinY = vVertex.m_fY;
        if (vVertex.m_fY > m_fMaxY)
            m_fMaxY = vVertex.m_fY;
    }
    return TRUE;
}

// PC 0x004FE380
BOOL CTriggerGeometry::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cList;

    if (!pRes->AddList(&cList, pStruct, "Geometry"))
        return FALSE;
    for (unsigned int i = 0; i < m_nVertices; i++)
    {
        CResStruct cVertex;
        pRes->AddListElement(&cVertex, &cList, 0);
        pRes->WriteFieldVector(&cVertex, m_pVertices[i], "Vertex", Vector());
    }
    return TRUE;
}

void CTriggerGeometry::ReverseOrder()
{
    Vector* pVertices = new Vector[m_nVertices];
    unsigned int i;
    for (i = 0; i < m_nVertices; i++)
    {
        pVertices[m_nVertices - i - 1] = m_pVertices[i];
    }
    for (i = 0; i < m_nVertices; i++)
    {
        m_pVertices[i] = pVertices[i];
    }
    delete[] pVertices;
}

// PC 0x004FE440
BOOL CTriggerGeometry::InTrigger(const Vector& vPosition)
{
    if (vPosition.m_fX < m_fMinX || vPosition.m_fX > m_fMaxX ||
        vPosition.m_fY < m_fMinY || vPosition.m_fY > m_fMaxY)
    {
        return FALSE;
    }

    Vector* pVertices = m_pVertices;
    int nVertices = m_nVertices;
    int nIntersections = 0;
    for (int i = 0; i < nVertices; i++)
    {
        int nNext = i != nVertices - 1 ? i + 1 : 0;
        Vector* pPoint = &pVertices[i];
        Vector* pNextPoint = &pVertices[nNext];
        if (pNextPoint->m_fX == pPoint->m_fX && pNextPoint->m_fY == pPoint->m_fY)
            continue;
        if (pNextPoint->m_fX != pPoint->m_fX)
        {
            float fPointY = pPoint->m_fY;
            float fSlope = (pNextPoint->m_fY - fPointY) / (pNextPoint->GetX() - pPoint->m_fX);
            float fY = fPointY - (pPoint->m_fX - vPosition.m_fX) * fSlope;
            if (fY > vPosition.m_fY)
            {
                if (pNextPoint->m_fX == pPoint->m_fX ||
                    fabs(pNextPoint->m_fY - pPoint->m_fY) / (pNextPoint->m_fX - pPoint->m_fX) > 1.0f)
                {
                    if (pNextPoint->m_fY > pPoint->m_fY)
                    {
                        if (fY >= pPoint->m_fY && fY < pNextPoint->m_fY)
                            nIntersections++;
                    }
                    else if (pPoint->m_fY > pNextPoint->m_fY &&
                             fY > pNextPoint->m_fY && fY <= pPoint->m_fY)
                    {
                        nIntersections++;
                    }
                }
                else
                {
                    if (pNextPoint->m_fX > pPoint->m_fX)
                    {
                        if (vPosition.m_fX >= pPoint->m_fX && vPosition.m_fX < pNextPoint->m_fX)
                            nIntersections++;
                    }
                    else if (pPoint->m_fX > pNextPoint->m_fX &&
                             vPosition.m_fX > pNextPoint->m_fX && vPosition.m_fX <= pPoint->m_fX)
                    {
                        nIntersections++;
                    }
                }
            }
        }
        if (pPoint->m_fX == vPosition.m_fX && pNextPoint->m_fX == vPosition.m_fX &&
            (pNextPoint->m_fY > vPosition.m_fY || pPoint->m_fY >= vPosition.m_fY))
        {
            nIntersections++;
        }
    }
    return nIntersections % 2 == 1;
}

// PC 0x004FE650
BOOL CTriggerGeometry::IntersectTrigger(const Vector& vStart, const Vector& vEnd, Vector* pvIntersection, Vector* pvNormal)
{
    BOOL bIntersect = FALSE;
    Vector vIntersection;
    Vector* pVertices = m_pVertices;

    for (int i = 0; i < m_nVertices; i++)
    {
        int nNext = i != m_nVertices - 1 ? i + 1 : 0;
        if (IntersectLineSegments2d(vStart, vEnd, pVertices[i], pVertices[nNext], vIntersection, false, false, false, false))
        {
            bIntersect = TRUE;
            if (pvIntersection)
                *pvIntersection = vIntersection;
            if (pvNormal)
            {
                Vector vEdge = pVertices[nNext] - pVertices[i];
                *pvNormal = Vector(vEdge.m_fY, -vEdge.m_fX, 0.0f);
                pvNormal->FastNormalize();
            }
            break;
        }
    }
    return bIntersect;
}

// PC 0x004FE760
void CTriggerGeometry::AddToRender(CAurScene* pScene, float fRed, float fGreen, float fBlue, float fAlpha)
{
    m_pScene = pScene;
    if (m_pScene && !m_pPartTrigger)
    {
        float afColor[4] = { fRed, fGreen, fBlue, fAlpha };
        int nVertices = m_nVertices;
        Vector* pVertices = m_pVertices;
        m_pPartTrigger = AurPartTriggerCreate(m_pScene, pVertices, nVertices, FALSE, afColor, this);
    }
}

// PC 0x004FE7C0
void CTriggerGeometry::RemoveFromRender()
{
    if (m_pScene && m_pPartTrigger)
    {
        AurPartTriggerDelete(m_pScene, m_pPartTrigger);
        delete m_pPartTrigger;
        m_pPartTrigger = NULL;
    }
}

// PC 0x004FE7F0
void CTriggerGeometry::UpdateTriggerColor(BOOL bHilited, BOOL bDetectable, BOOL bTrap, BOOL bAreaTransition)
{
    if (m_pPartTrigger)
    {
        if (!bHilited)
        {
            if (!bDetectable)
                AurPartTriggerSetHighlightParams(m_pPartTrigger, COLOR_TRAP, COLOR_UNDETECTABLE, false, PULSE_FREQUENCY, true);
            else if (bTrap)
                AurPartTriggerSetHighlightParams(m_pPartTrigger, COLOR_TRAP, COLOR_ALPHA, true, PULSE_FREQUENCY, true);
            else if (bAreaTransition)
                AurPartTriggerSetHighlightParams(m_pPartTrigger, COLOR_AREATRANSITION, COLOR_ALPHA, true, PULSE_FREQUENCY, true);
            else
                AurPartTriggerSetHighlightParams(m_pPartTrigger, COLOR_GENERIC, COLOR_ALPHA, true, PULSE_FREQUENCY, true);
        }
        AurPartTriggerSetHighlight(m_pPartTrigger, false, 0.0f, false);
    }
}

// PC 0x004FE860
BOOL CTriggerGeometry::CalculateNearestPoint(Vector vPoint, Vector* pvNearest)
{
    *pvNearest = m_pVertices[0];
    return TRUE;
}
