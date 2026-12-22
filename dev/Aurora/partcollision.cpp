#include "partcollision.h"

#include <math.h>
#include <string.h>

// PC 0x005E1540
const Vector& PartCollision::GetMovementDirection() const
{
    return m_vMovementDirection;
}
// PC 0x005E2030
PartCollision::~PartCollision()
{
}
// PC 0x005E1570
float PartCollision::GetRadius() const
{
    return GetObjectScale() * ((MdlNodeCollision*)m_pNode)->m_fRadius;
}
// PC 0x005E15A0
float PartCollision::GetClothRadius() const
{
    return GetObjectScale() * ((MdlNodeCollision*)m_pNode)->m_fClothRadius;
}
// PC 0x005E15D0
bool PartCollision::CollideSphere(const Vector& vCenter, float fRadius) const
{
    return CollideSphere(vCenter, fRadius, GetRadius());
}
// PC 0x005E1610
int PartCollision::SetState(char nState)
{
    int bResult = 1;
    switch (nState)
    {
    case COLLISION_STATE_NONE:
        m_nState = COLLISION_STATE_NONE;
        break;
    case COLLISION_STATE_CHARACTER:
        m_nState = COLLISION_STATE_CHARACTER;
        break;
    case COLLISION_STATE_CLOTH:
        m_nState = COLLISION_STATE_CLOTH;
        break;
    case COLLISION_STATE_ALL:
        m_nState = COLLISION_STATE_ALL;
        break;
    default:
        bResult = 0;
        break;
    }
    return bResult;
}
// PC 0x005E1660
int PartCollision::AddState(char nState)
{
    int bResult = TRUE;
    switch (nState)
    {
    case COLLISION_STATE_CLOTH:
        m_nState = m_nState == COLLISION_STATE_CLOTH ? COLLISION_STATE_ALL : COLLISION_STATE_CLOTH;
        break;
    case COLLISION_STATE_CHARACTER:
        m_nState = m_nState == COLLISION_STATE_CLOTH ? COLLISION_STATE_ALL : COLLISION_STATE_CHARACTER;
        break;
    default:
        bResult = FALSE;
        break;
    }
    return bResult;
}
// PC 0x005E16A0
Vector PartCollision::CalculateMedialToMedialIntersectionWithEdge(const Vector& vFrom,
                                                                  const Vector& vTo,
                                                                  float fRadius)
{
    Vector vDirection;

    vDirection = vTo - vFrom;
    return fRadius * normalize(vDirection) + vFrom;
}
// PC 0x005E1740
Vector PartCollisionSphere::GetCenter() const
{
    return m_vCenter;
}
// PC 0x005E1760
void PartCollisionSphere::ResetDefaultValues()
{
    MdlNodeCollision* pNode = (MdlNodeCollision*)m_pNode;
    float fScale = GetObjectScale();
    m_vCenter = fScale * pNode->m_vPointA;
    Part::ResetDefaultValues();
}
// PC 0x005E17C0
void PartCollisionSphere::GetCollisionBox(Vector& vMinimum, Vector& vMaximum, float fRadius) const
{
    vMinimum = m_vCenter - fRadius * Vector(1.0f, 1.0f, 1.0f);
    vMaximum = m_vCenter + fRadius * Vector(1.0f, 1.0f, 1.0f);
}
// PC 0x005E1850
bool PartCollisionSphere::CollideSegment(Vector& vStart, Vector& vEnd, Vector& vPushOut, bool bCharacter) const
{
    Vector vClosest(0.0f, 0.0f, 0.0f);
    Vector vCenter(0.0f, 0.0f, 0.0f);
    float fRadius = bCharacter ? GetRadius() : GetClothRadius();
    vCenter = GetCenter();
    if (DistPointSeg(vCenter, vStart, vEnd, &vClosest) <= fRadius * fRadius)
    {
        Vector vDirection = vClosest - vCenter;
        vDirection = normalize(vDirection);
        vDirection = (vDirection * fRadius) * COLLISION_PUSH_OUT_SCALE;
        vPushOut = vDirection + vCenter;
        return true;
    }
    return false;
}
// PC 0x005E1A10
bool PartCollisionSphere::CollidePoint(Vector& vPoint, Vector& vPushOut) const
{
    Vector vCenter = GetCenter();
    float fRadius = GetClothRadius();
    if ((vPoint - vCenter) * (vPoint - vCenter) <= fRadius * fRadius)
    {
        vPushOut = (fRadius * normalize(vPoint - vCenter)) * COLLISION_PUSH_OUT_SCALE + vCenter;
        return true;
    }
    return false;
}
// PC 0x005E1B50
bool PartCollisionSphere::CollideSphere(const Vector& vCenter, float fRadius, float fOwnRadius) const
{
    fRadius += fOwnRadius;
    Vector vOffset = vCenter - m_vCenter;
    if (vOffset * vOffset <= fRadius * fRadius)
    {
        return true;
    }
    return false;
}
// PC 0x005E1BA0
float PartCollisionSphere::DistanceToPoint(const Vector& vPoint, float fRadius) const
{
    return magnitude(vPoint - m_vCenter) - fRadius;
}
// PC 0x005E1BE0
Vector PartCollisionSphere::NormalAtPoint(const Vector& vPoint) const
{
    Vector vOffset = vPoint - m_vCenter;
    float fLength = magnitude(vOffset);
    if (fLength < 0.000001f)
    {
        return zaxis;
    }
    return vOffset / fLength;
}
// PC 0x005E1C70
void PartCollisionSphere::UpdatePos()
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    float fScale = GetObjectScale();
    GetWorld(vPosition, qOrientation);
    Vector vCenter;
    vCenter = qOrientation * m_pNode->AsMdlNodeCollisionSphere()->m_vPointA * fScale + vPosition;
    m_vMovementDirection = vCenter - m_vCenter;
    m_vCenter = vCenter;
}
// PC 0x005E1EA0
int PartCollisionSphere::IntersectSphereSphere(PartCollisionSphere* pSphere1, float fRadius1,
                                                PartCollisionSphere* pSphere2, float fRadius2)
{
    int bIntersects;
    float fTotal = fRadius1 + fRadius2;
    Vector vOffset;
    vOffset = pSphere2->GetCenter() - pSphere1->GetCenter();
    if (vOffset * vOffset <= fTotal * fTotal)
    {
        bIntersects = TRUE;
        pSphere1->m_vIntersectionPoint = pSphere1->CalculateMedialToMedialIntersectionWithEdge(
            pSphere1->GetCenter(), pSphere2->GetCenter(), fRadius1);
        pSphere2->m_vIntersectionPoint = pSphere2->CalculateMedialToMedialIntersectionWithEdge(
            pSphere2->GetCenter(), pSphere1->GetCenter(), fRadius2);
    }
    else
    {
        bIntersects = FALSE;
    }
    return bIntersects;
}
// PC 0x005E1FE0
PartCollisionCapsule::PartCollisionCapsule(MdlNode* pNode) : PartCollision(pNode)
{
}
// PC 0x005E2040
void PartCollisionCapsule::ResetDefaultValues()
{
    MdlNodeCollisionCapsule* pNode = (MdlNodeCollisionCapsule*)m_pNode;
    float fScale = GetObjectScale();
    m_vCenter = fScale * pNode->m_vPointA;
    m_vEnd2 = fScale * pNode->m_vPointB;
    Part::ResetDefaultValues();
}
// PC 0x005E20D0
Vector PartCollisionCapsule::GetCenter() const
{
    return (m_vCenter + m_vEnd2) / 2.0f;
}
// PC 0x005E2120
void PartCollisionCapsule::GetCollisionBox(Vector& vMinimum, Vector& vMaximum, float fRadius) const
{
    if (m_vCenter.m_fX <= m_vEnd2.m_fX)
    {
        vMinimum.m_fX = m_vCenter.m_fX - fRadius;
        vMaximum.m_fX = fRadius + m_vEnd2.m_fX;
    }
    else
    {
        vMinimum.m_fX = m_vEnd2.m_fX - fRadius;
        vMaximum.m_fX = fRadius + m_vCenter.m_fX;
    }
    if (m_vCenter.m_fY <= m_vEnd2.m_fY)
    {
        vMinimum.m_fY = m_vCenter.m_fY - fRadius;
        vMaximum.m_fY = fRadius + m_vEnd2.m_fY;
    }
    else
    {
        vMinimum.m_fY = m_vEnd2.m_fY - fRadius;
        vMaximum.m_fY = fRadius + m_vCenter.m_fY;
    }
    if (m_vCenter.m_fZ <= m_vEnd2.m_fZ)
    {
        vMinimum.m_fZ = m_vCenter.m_fZ - fRadius;
        vMaximum.m_fZ = fRadius + m_vEnd2.m_fZ;
    }
    else
    {
        vMinimum.m_fZ = m_vEnd2.m_fZ - fRadius;
        vMaximum.m_fZ = fRadius + m_vCenter.m_fZ;
    }
}
// PC 0x005E21D0
bool PartCollisionCapsule::CollideSegment(Vector& vStart, Vector& vEnd, Vector& vPushOut, bool bCharacter) const
{
    Vector vClosest1(0.0f, 0.0f, 0.0f);
    Vector vClosest2(0.0f, 0.0f, 0.0f);
    float fRadius = bCharacter ? GetRadius() : GetClothRadius();
    if (DistSegSeg(vStart, vEnd, m_vCenter, m_vEnd2, &vClosest1, &vClosest2) <= fRadius * fRadius)
    {
        Vector vDirection = vClosest1 - vClosest2;
        vPushOut = (fRadius * normalize(vDirection)) * COLLISION_PUSH_OUT_SCALE + vClosest2;
        return true;
    }
    return false;
}
// PC 0x005E2330
bool PartCollisionCapsule::CollidePoint(Vector& vPoint, Vector& vPushOut) const
{
    Vector vClosest(0.0f, 0.0f, 0.0f);
    float fRadius = GetClothRadius();
    if (DistPointSeg(vPoint, m_vCenter, m_vEnd2, &vClosest) <= fRadius * fRadius)
    {
        Vector vDirection = vPoint - vClosest;
        vPushOut = (fRadius * normalize(vDirection)) * COLLISION_PUSH_OUT_SCALE + vClosest;
        return true;
    }
    return false;
}
// PC 0x005E2450
bool PartCollisionCapsule::CollideSphere(const Vector& vCenter, float fRadius, float fOwnRadius) const
{
    fRadius += fOwnRadius;
    if (DistPointSeg(vCenter, m_vCenter, m_vEnd2, 0) <= fRadius * fRadius)
    {
        return true;
    }
    return false;
}
// PC 0x005E2490
float PartCollisionCapsule::DistanceToPoint(const Vector& vPoint, float fRadius) const
{
    return (float)sqrt(DistPointSeg(vPoint, m_vCenter, m_vEnd2, 0)) - fRadius;
}
// PC 0x005E24B0
Vector PartCollisionCapsule::NormalAtPoint(const Vector& vPoint) const
{
    Vector vOffset = vPoint - m_vCenter;
    Vector vAxis = m_vEnd2 - m_vCenter;
    float fLength = magnitude(vAxis);
    if (fLength < 0.001f)
    {
        fLength = magnitude(vOffset);
        if (fLength < 0.001f)
        {
            return zaxis;
        }
        return vOffset / fLength;
    }

    vAxis /= fLength;
    float fProjection = vAxis * vOffset;
    if (!(fProjection < 0.0f))
    {
        if (fProjection > fLength)
        {
            vOffset = vPoint - m_vEnd2;
        }
        else
        {
            vOffset = vOffset - vAxis * (vAxis * vOffset);
        }
    }
    fLength = magnitude(vOffset);
    if (fLength < 0.001f)
    {
        return zaxis;
    }
    return vOffset / fLength;
}
// PC 0x005E26A0
void PartCollisionCapsule::UpdatePos()
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    float fObjectScale = GetObjectScale();
    float fScale = fObjectScale;
    GetWorld(vPosition, qOrientation);
    Vector vStart;
    MdlNodeCollisionCapsule* pStartNode = m_pNode->AsMdlNodeCollisionCapsule();
    vStart = (qOrientation * pStartNode->m_vPointA) * fScale + vPosition;
    Vector vEnd;
    MdlNodeCollisionCapsule* pNode = m_pNode->AsMdlNodeCollisionCapsule();
    vEnd = (qOrientation * pNode->m_vPointB) * fScale + vPosition;
    m_vMovementDirection = ((vEnd + vStart) / 2.0f) - ((m_vCenter + m_vEnd2) / 2.0f);
    m_vCenter = vStart;
    m_vEnd2 = vEnd;
}
// PC 0x005E2B10
int PartCollisionCapsule::IntersectSphereCapsule(PartCollisionSphere* pSphere, float fSphereRadius,
                                                  PartCollisionCapsule* pCapsule, float fCapsuleRadius)
{
    int bIntersects;
    float fTotal = fSphereRadius + fCapsuleRadius;
    Vector vClosest(0.0f, 0.0f, 0.0f);
    if (DistPointSeg(pSphere->GetCenter(), pCapsule->m_vCenter, pCapsule->m_vEnd2, &vClosest) <= fTotal * fTotal)
    {
        bIntersects = TRUE;
        pSphere->m_vIntersectionPoint = pSphere->CalculateMedialToMedialIntersectionWithEdge(
            pSphere->GetCenter(), vClosest, fSphereRadius);
        pCapsule->m_vIntersectionPoint = pCapsule->CalculateMedialToMedialIntersectionWithEdge(
            vClosest, pSphere->GetCenter(), fCapsuleRadius);
    }
    else
    {
        bIntersects = FALSE;
    }
    return bIntersects;
}
// PC 0x005E2C10
int PartCollisionCapsule::IntersectCapsuleCapsule(PartCollisionCapsule* pCapsule1, float fRadius1,
                                                   PartCollisionCapsule* pCapsule2, float fRadius2)
{
    int bIntersects;
    float fTotal = fRadius1 + fRadius2;
    Vector vClosest1(0.0f, 0.0f, 0.0f);
    Vector vClosest2(0.0f, 0.0f, 0.0f);
    if (DistSegSeg(pCapsule1->m_vCenter, pCapsule1->m_vEnd2,
                                     pCapsule2->m_vCenter, pCapsule2->m_vEnd2,
                                     &vClosest1, &vClosest2) <= fTotal * fTotal)
    {
        bIntersects = TRUE;
        pCapsule1->m_vIntersectionPoint = pCapsule1->CalculateMedialToMedialIntersectionWithEdge(vClosest1, vClosest2, fRadius1);
        pCapsule2->m_vIntersectionPoint = pCapsule2->CalculateMedialToMedialIntersectionWithEdge(vClosest2, vClosest1, fRadius2);
    }
    else
    {
        bIntersects = FALSE;
    }
    return bIntersects;
}
// PC 0x005E2D00
void PartCollisionLozenge::ResetDefaultValues()
{
    MdlNodeCollisionLozenge* pNode = (MdlNodeCollisionLozenge*)m_pNode;
    float fScale = GetObjectScale();
    m_Parallelogram.Init(fScale * pNode->m_vPointA, fScale * pNode->m_vPointB, fScale * pNode->m_vPointC);
    Part::ResetDefaultValues();
}
// PC 0x005E2D90
Vector PartCollisionLozenge::GetCenter() const
{
    const Vector& vSecond = m_Parallelogram.GetVertex(1);
    Vector vFirstTwo = m_Parallelogram.GetVertex(0) + vSecond;
    Vector vFirstThree = vFirstTwo + m_Parallelogram.GetVertex(2);
    return (vFirstThree + m_Parallelogram.GetVertex(3)) / 4.0f;
}
// PC 0x005E2E40
void PartCollisionLozenge::GetCollisionBox(Vector& vMinimum, Vector& vMaximum, float fRadius) const
{
    Vector vVertex = m_Parallelogram.GetVertex(0);
    Vector vLow = vVertex;
    Vector vHigh = vVertex;
    for (int i = 1; i < 4; i++)
    {
        vVertex = m_Parallelogram.GetVertex(i);
        vLow.m_fX = min(vLow.m_fX, vVertex.m_fX);
        vHigh.m_fX = max(vHigh.m_fX, vVertex.m_fX);
        vLow.m_fY = min(vLow.m_fY, vVertex.m_fY);
        vHigh.m_fY = max(vHigh.m_fY, vVertex.m_fY);
        vLow.m_fZ = min(vLow.m_fZ, vVertex.m_fZ);
        vHigh.m_fZ = max(vHigh.m_fZ, vVertex.m_fZ);
    }
    vMinimum.m_fX = vLow.m_fX - fRadius;
    vMinimum.m_fY = vLow.m_fY - fRadius;
    vMinimum.m_fZ = vLow.m_fZ - fRadius;
    vMaximum.m_fX = vHigh.m_fX + fRadius;
    vMaximum.m_fY = vHigh.m_fY + fRadius;
    vMaximum.m_fZ = vHigh.m_fZ + fRadius;
}
// PC 0x005E2F90
Vector PartCollisionLozenge::NormalAtPoint(const Vector& vPoint) const
{
    Vector vEdges[4];
    float fEdgeLengths[4];
    Vector vOffset(0.0f, 0.0f, 0.0f);
    int i;

    for (i = 0; i < 4; i++)
    {
        const Vector& vStart = m_Parallelogram.GetVertex(i);
        const Vector& vEnd = m_Parallelogram.GetVertex((i + 1) % 4);
        vEdges[i] = vEnd - vStart;
        fEdgeLengths[i] = magnitudesqr(vEdges[i]);
        if (fEdgeLengths[i] < 0.000001f)
        {
            vOffset = vPoint - GetCenter();
            float fLength = magnitude(vOffset);
            if (fLength < 0.001f)
            {
                return zaxis;
            }
            return vOffset / fLength;
        }
    }

    Vector vNormal(0.0f, 0.0f, 0.0f);
    vOffset = vPoint - m_Parallelogram.GetVertex(0);
    float fPlaneDistance = vOffset * m_vNormal;
    if (fPlaneDistance < 0.0f)
    {
        vNormal = Vector(-m_vNormal.m_fX, -m_vNormal.m_fY, -m_vNormal.m_fZ);
    }
    else
    {
        vNormal = m_vNormal;
    }

    float fBest = fPlaneDistance * fPlaneDistance;
    for (i = 0; i < 4; i++)
    {
        float fDistance = DistPointSeg(vPoint, m_Parallelogram.GetVertex(i),
                                       m_Parallelogram.GetVertex((i + 1) % 4), 0);
        if (fDistance < fBest)
        {
            fBest = fDistance;
            vOffset = vPoint - m_Parallelogram.GetVertex(i);
            Vector vAlong = (vOffset * vEdges[i]) * vEdges[i];
            if (fEdgeLengths[i] != 0.0f)
            {
                vAlong = vAlong * (1.0f / fEdgeLengths[i]);
            }
            vNormal = vOffset - vAlong;
        }

        vOffset = vPoint - m_Parallelogram.GetVertex(i);
        float fCorner = magnitudesqr(vOffset);
        if (fCorner < fBest)
        {
            fBest = fCorner;
            vNormal = vOffset;
        }
    }

    float fLength = magnitude(vNormal);
    if (fLength < 0.001f)
    {
        return m_vNormal;
    }
    if (fLength != 0.0f)
    {
        return vNormal * (1.0f / fLength);
    }
    return vNormal;
    return vNormal * (1.0f / fLength);
}
// PC 0x005E34D0
void PartCollisionLozenge::UpdatePos()
{
    Vector vCorner(0.0f, 0.0f, 0.0f);
    Vector vSide1(0.0f, 0.0f, 0.0f);
    Vector vSide2(0.0f, 0.0f, 0.0f);
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    float fScale = GetObjectScale();
    Vector vOldCenter;
    vOldCenter = m_Parallelogram.GetVertex(0) + m_Parallelogram.GetVertex(2);
    GetWorld(vPosition, qOrientation);
    vCorner = (qOrientation * m_pNode->AsMdlNodeCollisionLozenge()->m_vPointA) * fScale + vPosition;
    vSide1 = (qOrientation * m_pNode->AsMdlNodeCollisionLozenge()->m_vPointB) * fScale + vPosition;
    vSide2 = (qOrientation * m_pNode->AsMdlNodeCollisionLozenge()->m_vPointC) * fScale + vPosition;
    m_Parallelogram.Init(vCorner, vSide1, vSide2);
    m_vNormal = cross(vSide1 - vCorner, vSide2 - vCorner);
    m_vNormal.Normalize();
    Vector vNewCenter;
    vNewCenter = vSide1 + vCorner;
    m_vMovementDirection = (vNewCenter - vOldCenter) * 0.5f;
}
// PC 0x005E3B60
Vector* PartCollisionCapsule::GetEnd2()
{
    return &m_vEnd2;
}
// PC 0x005E3B60
const CCdParallelogram* PartCollisionLozenge::GetParallelogram() const
{
    return &m_Parallelogram;
}
// PC 0x005E3B70
const Vector* PartCollisionLozenge::GetNormal() const
{
    return &m_vNormal;
}
// PC 0x005E3B80
int PartCollisionLozenge::IntersectSphereLozenge(PartCollisionSphere* pSphere, float fSphereRadius,
                                                  PartCollisionLozenge* pLozenge, float fLozengeRadius)
{
    int bIntersects;
    float fTotal = fSphereRadius + fLozengeRadius;
    Vector vClosest(0.0f, 0.0f, 0.0f);
    if (DistPointParallelogram(pSphere->GetCenter(), pLozenge->m_Parallelogram,
                                                 pLozenge->m_vNormal, &vClosest) <= fTotal * fTotal)
    {
        bIntersects = TRUE;
        pSphere->m_vIntersectionPoint = pSphere->CalculateMedialToMedialIntersectionWithEdge(
            pSphere->GetCenter(), vClosest, fSphereRadius);
        pLozenge->m_vIntersectionPoint = pLozenge->CalculateMedialToMedialIntersectionWithEdge(
            vClosest, pSphere->GetCenter(), fLozengeRadius);
    }
    else
    {
        bIntersects = FALSE;
    }
    return bIntersects;
}
// PC 0x005E3C80
int PartCollisionLozenge::IntersectCapsuleLozenge(PartCollisionCapsule* pCapsule, float fCapsuleRadius,
                                                   PartCollisionLozenge* pLozenge, float fLozengeRadius)
{
    int bIntersects;
    float fTotal = fCapsuleRadius + fLozengeRadius;
    Vector vClosest1(0.0f, 0.0f, 0.0f);
    Vector vClosest2(0.0f, 0.0f, 0.0f);
    if (DistSegParallelogram(pCapsule->m_vCenter, pCapsule->m_vEnd2,
                                               pLozenge->m_Parallelogram, pLozenge->m_vNormal,
                                               &vClosest1, &vClosest2) <= fTotal * fTotal)
    {
        bIntersects = TRUE;
        pCapsule->m_vIntersectionPoint = pCapsule->CalculateMedialToMedialIntersectionWithEdge(vClosest1, vClosest2, fCapsuleRadius);
        pLozenge->m_vIntersectionPoint = pLozenge->CalculateMedialToMedialIntersectionWithEdge(vClosest2, vClosest1, fLozengeRadius);
    }
    else
    {
        bIntersects = FALSE;
    }
    return bIntersects;
}
// PC 0x005E3D80
int PartCollision::Intersect(PartCollision* pOther, float fRadius, float fOtherRadius)
{
    int bResult = FALSE;
    if (pOther == 0)
    {
        return FALSE;
    }

    if (m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
    {
        if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
            bResult = PartCollisionSphere::IntersectSphereSphere((PartCollisionSphere*)this, fRadius, (PartCollisionSphere*)pOther, fOtherRadius);
        else if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
            bResult = PartCollisionCapsule::IntersectSphereCapsule((PartCollisionSphere*)this, fRadius, (PartCollisionCapsule*)pOther, fOtherRadius);
        else if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONLOZENGE_ID)
            bResult = PartCollisionLozenge::IntersectSphereLozenge((PartCollisionSphere*)this, fRadius, (PartCollisionLozenge*)pOther, fOtherRadius);
    }
    else if (m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
    {
        if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
            bResult = PartCollisionCapsule::IntersectSphereCapsule((PartCollisionSphere*)pOther, fOtherRadius, (PartCollisionCapsule*)this, fRadius);
        else if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
            bResult = PartCollisionCapsule::IntersectCapsuleCapsule((PartCollisionCapsule*)this, fRadius, (PartCollisionCapsule*)pOther, fOtherRadius);
        else if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONLOZENGE_ID)
            bResult = PartCollisionLozenge::IntersectCapsuleLozenge((PartCollisionCapsule*)this, fRadius, (PartCollisionLozenge*)pOther, fOtherRadius);
    }
    else if (m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONLOZENGE_ID)
    {
        if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
            bResult = PartCollisionLozenge::IntersectSphereLozenge((PartCollisionSphere*)pOther, fOtherRadius, (PartCollisionLozenge*)this, fRadius);
        else if (pOther->m_pNode->AsMdlNodeCollision()->m_nNodeType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
            bResult = PartCollisionLozenge::IntersectCapsuleLozenge((PartCollisionCapsule*)pOther, fOtherRadius, (PartCollisionLozenge*)this, fRadius);
    }
    return bResult;
}
// PC 0x005E3F50
Part* MdlNodeCollisionSphere::InternalCreateInstance()
{
    Part* pPart = new PartCollisionSphere(this);
    pPart->ResetDefaultValues();
    return pPart;
}
// PC 0x005E3FE0
Part* MdlNodeCollisionCapsule::InternalCreateInstance()
{
    Part* pPart = new PartCollisionCapsule(this);
    pPart->ResetDefaultValues();
    return pPart;
}
// PC 0x005E4080
PartCollisionLozenge::PartCollisionLozenge(MdlNode* pNode) : PartCollision(pNode)
{
}
// PC 0x005E4100
bool PartCollisionLozenge::CollideSegment(Vector& vStart, Vector& vEnd, Vector& vPushOut, bool bCharacter) const
{
    Vector vClosest1(0.0f, 0.0f, 0.0f);
    Vector vClosest2(0.0f, 0.0f, 0.0f);
    float fRadius = bCharacter ? GetRadius() : GetClothRadius();
    if (DistSegParallelogram(vStart, vEnd, m_Parallelogram, m_vNormal, &vClosest1, &vClosest2) <= fRadius * fRadius)
    {
        Vector vDirection = vClosest1 - vClosest2;
        vPushOut = (fRadius * normalize(vDirection)) * COLLISION_PUSH_OUT_SCALE + vClosest2;
        return true;
    }
    return false;
}
// PC 0x005E4270
bool PartCollisionLozenge::CollidePoint(Vector& vPoint, Vector& vPushOut) const
{
    Vector vClosest(0.0f, 0.0f, 0.0f);
    float fRadius = GetClothRadius();
    if (DistPointParallelogram(vPoint, m_Parallelogram, m_vNormal, &vClosest) <= fRadius * fRadius)
    {
        Vector vDirection = vPoint - vClosest;
        vPushOut = (fRadius * normalize(vDirection)) * COLLISION_PUSH_OUT_SCALE + vClosest;
        return true;
    }
    return false;
}
// PC 0x005E4390
bool PartCollisionLozenge::CollideSphere(const Vector& vCenter, float fRadius, float fOwnRadius) const
{
    fRadius += fOwnRadius;
    if (DistPointParallelogram(vCenter, m_Parallelogram, m_vNormal, 0) <= fRadius * fRadius)
    {
        return true;
    }
    return false;
}
// PC 0x005E43E0
float PartCollisionLozenge::DistanceToPoint(const Vector& vPoint, float fRadius) const
{
    return (float)sqrt(DistPointParallelogram(vPoint, m_Parallelogram, m_vNormal, 0)) - fRadius;
}
// PC 0x005E4410
Part* MdlNodeCollisionLozenge::InternalCreateInstance()
{
    Part* pPart = new PartCollisionLozenge(this);
    pPart->ResetDefaultValues();
    return pPart;
}
