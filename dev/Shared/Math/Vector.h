#ifndef VECTOR_H
#define VECTOR_H

#include <math.h>
#include <xmmintrin.h>

const float VECTOR_EPSILON = 0.000001f;

inline void SinCos(float fAngle, float* pfSin, float* pfCos)
{
    __asm
    {
        fld fAngle
        fsincos
        mov ebx, pfCos
        fstp dword ptr [ebx]
        mov ebx, pfSin
        fstp dword ptr [ebx]
    }
}

__declspec(align(16)) class Vector3
{
public:
    Vector3() {}
    Vector3(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }

    Vector3& operator=(const Vector3& vOther)
    {
        _mm_store_ps(&x, _mm_load_ps(&vOther.x));
        return *this;
    }

    Vector3 operator+(const Vector3& vOther) const
    {
        Vector3 vResult;
        _mm_store_ps(&vResult.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&vOther.x)));
        return vResult;
    }

    Vector3 operator-(const Vector3& vOther) const
    {
        Vector3 vResult;
        _mm_store_ps(&vResult.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&vOther.x)));
        return vResult;
    }
    float Length() const;
    Vector3 Normalize() const;
    static float GetFacing(const Vector3& vVector);
    static float GetPitch(const Vector3& vVector);
    static Vector3 Cross(const Vector3& vFirst, const Vector3& vSecond);

    // PC 0x00451A30
    static Vector3 Normalize(const Vector3& vVector)
    {
        float fLength = vVector.x * vVector.x + vVector.y * vVector.y + vVector.z * vVector.z;
        if (fLength <= VECTOR_EPSILON)
        {
            static const Vector3 s_vDefault(1.0f, 0.0f, 0.0f);
            return Vector3(s_vDefault.x, s_vDefault.y, s_vDefault.z);
        }
        fLength = 1.0f / sqrtf(fLength);
        return Vector3(vVector.x * fLength, fLength * vVector.y, fLength * vVector.z);
    }

    static float Distance(const Vector3& vFirst, const Vector3& vSecond);
    bool IsEqual(const Vector3& vOther) const;

    float x;
    float y;
    float z;
    float w;
};

Vector3 operator*(const Vector3& vVector, float fScale);
Vector3 operator/(const Vector3& vVector, float fScale);
Vector3 AngleToVector(float fAngle);

__declspec(align(16)) class Vector4
{
public:
    Vector4() {}

    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) class Quaternion
{
public:
    Quaternion() {}
    Quaternion(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float GetFacing() const;
    float GetPitch() const;
    Vector3 GetDirection() const;
    static Quaternion FromAngles(float fFacing, float fPitch, float fRoll);

    float x;
    float y;
    float z;
    float w;
};

class Plane
{
public:
    Plane();
    ~Plane();

    void Set(const Vector3& vPoint, const Vector3& vNormal);
    bool Intersect(const Vector3& vStart, const Vector3& vEnd, Vector3& vHit, bool bSegment) const;

    Vector3 m_vNormal;
    float   m_fDistance;
};

#endif // VECTOR_H
