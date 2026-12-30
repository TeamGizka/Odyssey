#include "math3d.h"
#include "../Aurora/aurmodel.h"
#include <math.h>

BSPNode::BSPNode(Vector vNormal, float fDistance)
    : m_Plane(vNormal, fDistance),
      m_vMinimum(0.0f, 0.0f, 0.0f),
      m_vMaximum(0.0f, 0.0f, 0.0f),
      m_lstNegativePlanes(),
      m_lstPositivePlanes(),
      m_lstVertices()
{
    m_pNegative = NULL;
    m_pPositive = NULL;
    m_bLeaf = 0;
    m_pData = NULL;
}

BSPNode::~BSPNode()
{
    if (m_pNegative != NULL)
    {
        delete m_pNegative;
    }
    if (m_pPositive != NULL)
    {
        delete m_pPositive;
    }
}

int HitCheck(BSPNode* pNode, int nSide, Vector vStart, Vector vEnd, Vector* pHit)
{
    if (pNode == NULL || pNode->m_bLeaf)
    {
        if (nSide && pHit != NULL)
        {
            *pHit = vStart;
        }
        return nSide;
    }

    int bStartPositive = pNode->m_Plane.m_vNormal * vStart + pNode->m_Plane.m_fDistance > 0.0f;
    int bEndPositive = pNode->m_Plane.m_vNormal * vEnd + pNode->m_Plane.m_fDistance > 0.0f;

    if (!bStartPositive && !bEndPositive)
    {
        return HitCheck(pNode->m_pNegative, 1, vStart, vEnd, pHit);
    }
    if (bStartPositive == 1 && bEndPositive == 1)
    {
        return HitCheck(pNode->m_pPositive, 0, vStart, vEnd, pHit);
    }

    Vector vIntersection = planelineintersection(pNode->m_Plane.m_vNormal, pNode->m_Plane.m_fDistance, vStart, vEnd);
    if (!bStartPositive)
    {
        if (HitCheck(pNode->m_pNegative, 1, vStart, vIntersection, pHit))
        {
            return 1;
        }
        return HitCheck(pNode->m_pPositive, 0, vIntersection, vEnd, pHit);
    }
    if (HitCheck(pNode->m_pPositive, 0, vStart, vIntersection, pHit))
    {
        return 1;
    }
    return HitCheck(pNode->m_pNegative, 1, vIntersection, vEnd, pHit);
}

void BSPTraverse(BSPNode* pNode, BSPTraverseCallback pCallback, void* pData)
{
    while (pNode != NULL)
    {
        pCallback(pNode, pData);
        BSPTraverse(pNode->m_pNegative, pCallback, pData);
        pNode = pNode->m_pPositive;
    }
}

void BSPTraverse(BSPNode* pNode, Vector vPoint, BSPPlaneCallback pCallback,
                 void* pData)
{
    if (pNode == NULL)
    {
        return;
    }

    List<Plane> planes;
    pCallback(pNode, pData, planes);

    float fDistance =
        pNode->m_Plane.m_vNormal * vPoint + pNode->m_Plane.m_fDistance;
    BSPNode* pFar = fDistance > 0.0f ? pNode->m_pPositive : pNode->m_pNegative;
    BSPNode* pNear = fDistance > 0.0f ? pNode->m_pNegative : pNode->m_pPositive;

    BSPTraverse(pNear, vPoint, pCallback, pData);
    BSPTraverse(pFar, vPoint, pCallback, pData);
}

void BSPTraverse(BSPNode* pNode, const Vector& vCenter, float fRadiusSquared,
                 BSPVolumeCallback pCallback)
{
    if (pNode != NULL)
    {
        float fRadius = (float)sqrt(fRadiusSquared);
        do
        {
            pCallback(pNode, vCenter, fRadiusSquared);
            float fDistance =
                pNode->m_Plane.m_vNormal * vCenter + pNode->m_Plane.m_fDistance;
            if (fDistance > -fRadius)
            {
                BSPTraverse(pNode->m_pPositive, vCenter, fRadiusSquared,
                            pCallback);
            }
            if (!(fDistance < fRadius))
            {
                break;
            }
            pNode = pNode->m_pNegative;
        } while (pNode != NULL);
    }
}

int RFaceSplitTest(List<Vector>& vertices, const Plane& plane)
{
    int nResult = 0;
    for (int i = 0; i < vertices.m_nCount; i++)
    {
        nResult |=
            vertices.m_pList[i] * plane.m_vNormal + plane.m_fDistance < 0.0f ? 1 : 2;
        if (nResult == 3)
        {
            break;
        }
    }
    return nResult;
}

void BSPTraverseVolumeApprox(BSPNode* pNode, const Vector& vPoint,
                             List<Plane>& planes,
                             BSPPlaneCallback pCallback, void* pData)
{
    if (pNode == NULL)
    {
        return;
    }

    pCallback(pNode, pData, planes);
    if (pNode->m_bLeaf)
    {
        return;
    }

    pNode->m_lstNegativePlanes.m_nCount = 0;
    pNode->m_lstPositivePlanes.m_nCount = 0;
    bool bNegativeRejected = false;
    bool bPositiveRejected = false;

    int i = planes.m_nCount;
    while (i != 0)
    {
        i--;
        int nSide = RFaceSplitTest(pNode->m_lstVertices, planes[i]);
        if (nSide == BSP_FACE_SPLIT)
        {
            pNode->m_lstPositivePlanes.Add(planes[i]);
            pNode->m_lstNegativePlanes.Add(planes[i]);
        }

        bool bSameNormal = planes[i].m_vNormal * pNode->m_Plane.m_vNormal > 0.0f;
        if (nSide == BSP_FACE_NEGATIVE)
        {
            if (bSameNormal)
            {
                if (!bPositiveRejected)
                {
                    pNode->m_lstPositivePlanes.Add(planes[i]);
                }
            }
            else
            {
                if (!bNegativeRejected)
                {
                    pNode->m_lstNegativePlanes.Add(planes[i]);
                }
            }
        }
        else if (nSide == BSP_FACE_POSITIVE)
        {
            if (bSameNormal)
            {
                bPositiveRejected = true;
                if (!bNegativeRejected)
                {
                    pNode->m_lstNegativePlanes.Add(planes[i]);
                }
            }
            else
            {
                bNegativeRejected = true;
                if (!bPositiveRejected)
                {
                    pNode->m_lstPositivePlanes.Add(planes[i]);
                }
            }
        }

        if (bPositiveRejected && bNegativeRejected)
        {
            return;
        }
    }

    float fDistance =
        pNode->m_Plane.m_vNormal * vPoint + pNode->m_Plane.m_fDistance;
    BSPNode* pFirst = fDistance > 0.0f ? pNode->m_pPositive : pNode->m_pNegative;
    BSPNode* pSecond = fDistance > 0.0f ? pNode->m_pNegative : pNode->m_pPositive;
    int nFirstPlanes = fDistance > 0.0f ? pNode->m_lstPositivePlanes.m_nCount
                                      : pNode->m_lstNegativePlanes.m_nCount;
    int nSecondPlanes = fDistance > 0.0f ? pNode->m_lstNegativePlanes.m_nCount
                                       : pNode->m_lstPositivePlanes.m_nCount;
    bool bFirstRejected = fDistance > 0.0f ? bPositiveRejected : bNegativeRejected;
    bool bSecondRejected = fDistance > 0.0f ? bNegativeRejected : bPositiveRejected;

    if (!bFirstRejected)
    {
        if (nFirstPlanes)
        {
            BSPTraverseVolumeApprox(pFirst, vPoint,
                fDistance > 0.0f ? pNode->m_lstPositivePlanes : pNode->m_lstNegativePlanes,
                pCallback, pData);
        }
        else
        {
            BSPTraverse(pFirst, vPoint, pCallback, pData);
        }
    }
    if (!bSecondRejected)
    {
        if (nSecondPlanes)
        {
            BSPTraverseVolumeApprox(pSecond, vPoint,
                fDistance > 0.0f ? pNode->m_lstNegativePlanes : pNode->m_lstPositivePlanes,
                pCallback, pData);
        }
        else
        {
            BSPTraverse(pSecond, vPoint, pCallback, pData);
        }
    }
}

BSPNode* BSPFitSphere(BSPNode* pNode, const Vector& vCenter, float fRadius)
{
    while (!pNode->m_bLeaf)
    {
        float fDistance =
            pNode->m_Plane.m_vNormal * vCenter + pNode->m_Plane.m_fDistance;
        if (fDistance <= -fRadius)
        {
            pNode = pNode->m_pNegative;
        }
        else
        {
            if (!(fDistance >= fRadius))
            {
                return pNode;
            }
            pNode = pNode->m_pPositive;
        }
    }
    return pNode;
}

BSPNode* BSPFitBox(BSPNode* pNode, const Vector& vMinimum,
                   const Vector& vMaximum)
{
    if (pNode->m_bLeaf)
    {
        return pNode;
    }

    Vector vInverseNormal(-pNode->m_Plane.m_vNormal.m_fX,
                          -pNode->m_Plane.m_vNormal.m_fY,
                          -pNode->m_Plane.m_vNormal.m_fZ);
    Plane inverse(vInverseNormal, -pNode->m_Plane.m_fDistance);

    if (BoxAbovePlane(vMinimum, vMaximum, inverse) >= -0.02f)
    {
        return BSPFitBox(pNode->m_pNegative, vMinimum, vMaximum);
    }
    if (BoxAbovePlane(vMinimum, vMaximum, pNode->m_Plane) >= -0.02f)
    {
        return BSPFitBox(pNode->m_pPositive, vMinimum, vMaximum);
    }
    return pNode;
}

void BSPSphereCheck(BSPNode* pNode, const Vector& vCenter, float fRadius,
                    List<BSPNode*>& nodes)
{
    while (!pNode->m_bLeaf)
    {
        float fDistance =
            pNode->m_Plane.m_vNormal * vCenter + pNode->m_Plane.m_fDistance;
        if (fDistance <= -fRadius)
        {
            pNode = pNode->m_pNegative;
        }
        else
        {
            if (!(fDistance >= fRadius))
            {
                BSPSphereCheck(pNode->m_pNegative, vCenter, fRadius, nodes);
            }
            pNode = pNode->m_pPositive;
        }
    }
    nodes.Add(pNode);
}

BSPNode* BSPSearch(BSPNode* pNode, Vector vPoint, BSPSearchCallback pCallback,
                   void* pData)
{
    if (pCallback(pNode, pData))
    {
        return pNode;
    }
    if (pNode->m_bLeaf)
    {
        return NULL;
    }

    BSPNode* pFirst;
    BSPNode* pSecond;
    if (pNode->m_Plane.m_vNormal * vPoint + pNode->m_Plane.m_fDistance < 0.0f)
    {
        pFirst = pNode->m_pNegative;
        pSecond = pNode->m_pPositive;
    }
    else
    {
        pFirst = pNode->m_pPositive;
        pSecond = pNode->m_pNegative;
    }

    BSPNode* pResult = BSPSearch(pFirst, vPoint, pCallback, pData);
    if (pResult != NULL)
    {
        return pResult;
    }
    return BSPSearch(pSecond, vPoint, pCallback, pData);
}

int BSPHitCheck(BSPNode* pNode, Vector vStart, Vector vEnd, Vector* pHit,
                BSPHitCallback pCallback)
{
    int nHit = 0;
    if (pNode == NULL)
    {
        return 0;
    }

    if (pCallback != NULL && (nHit = pCallback(pNode, vStart, vEnd, &vEnd)) != 0)
    {
        *pHit = vEnd;
        nHit = 1;
    }

    if (pNode->m_bLeaf)
    {
        if (pCallback == NULL && pNode->m_bLeaf == 1)
        {
            if (pHit != NULL)
            {
                *pHit = vStart;
            }
            return 1;
        }
        return nHit;
    }

    int bStartPositive =
        pNode->m_Plane.m_vNormal * vStart + pNode->m_Plane.m_fDistance > 0.0f;
    int bEndPositive =
        pNode->m_Plane.m_vNormal * vEnd + pNode->m_Plane.m_fDistance > 0.0f;

    if (!bStartPositive && !bEndPositive)
    {
        return nHit |
               BSPHitCheck(pNode->m_pNegative, vStart, vEnd, pHit, pCallback);
    }
    if (bStartPositive == 1 && bEndPositive == 1)
    {
        return nHit |
               BSPHitCheck(pNode->m_pPositive, vStart, vEnd, pHit, pCallback);
    }

    Vector vIntersection = planelineintersection(
        pNode->m_Plane.m_vNormal, pNode->m_Plane.m_fDistance, vStart, vEnd);
    if (!bStartPositive)
    {
        if (BSPHitCheck(pNode->m_pNegative, vStart, vIntersection, pHit,
                        pCallback) != 0)
        {
            return 1;
        }
        return nHit | BSPHitCheck(pNode->m_pPositive, vIntersection, vEnd, pHit,
                                  pCallback);
    }
    if (BSPHitCheck(pNode->m_pPositive, vStart, vIntersection, pHit,
                    pCallback) != 0)
    {
        return 1;
    }
    return nHit | BSPHitCheck(pNode->m_pNegative, vIntersection, vEnd, pHit,
                              pCallback);
}

int HitCheckAABB(AABB* pNode, Vector vStart, Vector vEnd, List<int>& faces)
{
    Vector vMargin(0.01f, 0.01f, 0.01f);
    if (!BoxIntersect(vStart, vEnd, pNode->m_vMinimum - vMargin, pNode->m_vMaximum + vMargin))
    {
        return 0;
    }
    if (pNode->m_nFaceIndex != AABB::INTERNAL_NODE)
    {
        faces.Add(pNode->m_nFaceIndex);
        return 1;
    }
    return HitCheckAABB(pNode->m_pLeftChild, vStart, vEnd, faces) + HitCheckAABB(pNode->m_pRightChild, vStart, vEnd, faces);
}
