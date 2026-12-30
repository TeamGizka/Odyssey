#include <windows.h>
#include "Vector.h"

namespace Math
{

// PC 0x004D4250
Plane::Plane()
    : m_vNormal(0.0f, 0.0f, 1.0f)
{
    m_vNormal.w = 0.0f;
}

// PC 0x004D4270
Plane::Plane(const Vector3f& vPoint, const Vector3f& vNormal)
    : m_vNormal(0.0f, 0.0f, 0.0f)
{
    m_vNormal = Vector3f::Normalize(vNormal);
    m_vNormal.w = m_vNormal.x * vPoint.x + m_vNormal.y * vPoint.y + m_vNormal.z * vPoint.z;
}

// PC 0x004D42D0
float Plane::GetDistance(const Vector3f& vPoint) const
{
    float fDot = m_vNormal.x * vPoint.x + m_vNormal.y * vPoint.y + m_vNormal.z * vPoint.z;
    return fDot - m_vNormal.w;
}

// PC 0x004D4300
bool Plane::Intersect(const Vector3f& vStart, const Vector3f& vEnd, Vector3f& vHit, bool bSegment) const
{
    static Vector3f s_vDirection(0.0f, 0.0f, 0.0f);
    s_vDirection = vEnd - vStart;
    float fDenominator = s_vDirection.x * m_vNormal.x + m_vNormal.y * s_vDirection.y + m_vNormal.z * s_vDirection.z;
    if (0.0f == fDenominator)
    {
        return false;
    }
    float fT = -GetDistance(vStart) / fDenominator;
    bool bResult = true;
    if (bSegment)
    {
        float fClamped = min(1.0, max(0.0f, fT));
        if (fT != fClamped)
        {
            bResult = false;
            fT = fClamped;
        }
    }
    vHit = vStart + s_vDirection * fT;
    return bResult;
}

// PC 0x004D4450
void Plane::Set(const Vector3f& vPoint, const Vector3f& vNormal)
{
    m_vNormal = Vector3f::Normalize(vNormal);
    m_vNormal.w = vPoint.x * m_vNormal.x + m_vNormal.y * vPoint.y + m_vNormal.z * vPoint.z;
}

// PC 0x004D44A0
void Plane::Set(const Vector3f& vNormal, float fDistance, bool bNormalize)
{
    Vector3f vDirection(vNormal.x, vNormal.y, vNormal.z);
    float fPlaneDistance = fDistance;
    float fLength;
    if (bNormalize && (fLength = sqrtf(vNormal.x * vNormal.x + vNormal.y * vNormal.y + vNormal.z * vNormal.z)) >= VECTOR_EPSILON)
    {
        float fScale = 1.0f / fLength;
        vDirection *= fScale;
        fPlaneDistance /= fLength;
    }
    m_vNormal = vDirection;
    m_vNormal.w = fPlaneDistance;
}

}
