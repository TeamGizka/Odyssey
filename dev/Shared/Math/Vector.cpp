#include "Vector.h"
#include "../BaseClasses/ByteSwap.h"

#include <sstream>
#include <stdlib.h>

namespace
{
    const float VECTOR_PI = 3.14159265f;
    const double VECTOR_RADIANS_TO_DEGREES = 180.0f / 3.14159f;
}

// PC 0x004D45A0
Vector3::Vector3(const Vector4& vOther)
{
    Vector4 vPoint(vOther);
    vPoint.Homogenize();
    x = vPoint.x;
    y = vPoint.y;
    z = vPoint.z;
}

// PC 0x004D45E0
void Vector3::ByteSwap()
{
    ECBase::ByteSwap((int*)this, 3);
}

// PC 0x004D45F0
void ByteSwap(Vector3* a_pValues, int a_nCount)
{
    for (int i = 0; i < a_nCount; i++)
    {
        a_pValues[i].ByteSwap();
    }
}

// PC 0x004D4620
void ByteSwap(Vector4* a_pValues, int a_nCount)
{
    for (int i = 0; i < a_nCount; i++)
    {
        a_pValues[i].ByteSwap();
    }
}

void ByteSwap(Quaternion* a_pValues, int a_nCount)
{
    for (int i = 0; i < a_nCount; i++)
    {
        a_pValues[i].ByteSwap();
    }
}

// PC 0x004D4650
Vector4& Vector4::DivideByW()
{
    float fW = (-fabsf(w) >= 0.0f) ? 1.0f : w;
    float fScale = 1.0f / fW;
    Vector4 vScale;
    vScale.x = fScale;
    vScale.y = fScale;
    vScale.z = fScale;
    vScale.w = fScale;
    _mm_store_ps(&x, _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&vScale.x)));
    return *this;
}

// PC 0x004D46C0
Vector4 operator+(const Vector4& vFirst, const Vector4& vSecond)
{
    Vector4 vResult(vFirst);
    Vector4 vOther(vSecond);
    vResult.DivideByW();
    vOther.DivideByW();
    float fW = (vResult.w > vOther.w) ? vResult.w : vOther.w;
    _mm_store_ps(&vResult.x, _mm_add_ps(_mm_load_ps(&vResult.x), _mm_load_ps(&vOther.x)));
    vResult.w = fW;
    return vResult;
}

// PC 0x004D4750
Vector4 operator-(const Vector4& vFirst, const Vector4& vSecond)
{
    Vector4 vResult(vFirst);
    Vector4 vOther(vSecond);
    vResult.DivideByW();
    vOther.DivideByW();
    float fW = (vResult.w > vOther.w) ? vResult.w : vOther.w;
    _mm_store_ps(&vResult.x, _mm_sub_ps(_mm_load_ps(&vResult.x), _mm_load_ps(&vOther.x)));
    vResult.w = fW;
    return vResult;
}

// PC 0x004D47E0
Vector3 operator/(const Vector3& vVector, float fScale)
{
    float fInverse = 1.0f / fScale;
    return Vector3(vVector.x * fInverse, vVector.y * fInverse, fInverse * vVector.z);
}

// PC 0x004D4820
Vector4 operator/(const Vector4& vVector, float fScale)
{
    float fInverse = 1.0f / fScale;
    Vector4 vResult(vVector);
    Vector4 vScale;
    vScale.x = fInverse;
    vScale.y = fInverse;
    vScale.z = fInverse;
    vScale.w = 1.0f;
    _mm_store_ps(&vResult.x, _mm_mul_ps(_mm_load_ps(&vResult.x), _mm_load_ps(&vScale.x)));
    return vResult;
}

// PC 0x004D4880
bool operator==(const Vector4& vFirst, const Vector4& vSecond)
{
    Vector4 vA(vFirst);
    Vector4 vB(vSecond);
    vA.DivideByW();
    vB.DivideByW();
    return vA.x == vB.x && vA.y == vB.y && vA.z == vB.z && vA.w == vB.w;
}

// PC 0x004D4930
bool operator!=(const Vector4& vFirst, const Vector4& vSecond)
{
    return !(vFirst == vSecond);
}

// PC 0x004D4950
float Dot(const Vector4& vFirst, const Vector4& vSecond)
{
    Vector4 vProduct;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(&vFirst.x), _mm_load_ps(&vSecond.x)));
    return vProduct.x + vProduct.y + vProduct.z + vProduct.w;
}

// PC 0x004D4990
Vector3 SphericalToCartesian(float fRadius, float fTheta, float fPhi)
{
    float fSinTheta;
    float fCosTheta;
    float fSinPhi;
    float fCosPhi;
    SinCos(fTheta, &fSinTheta, &fCosTheta);
    SinCos(fPhi, &fSinPhi, &fCosPhi);
    Vector3 vResult; vResult.x = fCosTheta * fRadius * fSinPhi; vResult.y = fSinPhi * (fSinTheta * fRadius); vResult.z = fRadius * fCosPhi; return vResult;
}

// PC 0x004D4A10
Vector3 SphericalToCartesian(const Vector3& vSpherical)
{
    return SphericalToCartesian(vSpherical.x, vSpherical.y, vSpherical.z);
}

// PC 0x004D4A40
Vector3 CartesianToSpherical(const Vector3& vVector)
{
    float fX = vVector.x;
    float fY = vVector.y;
    float fZ = vVector.z;
    Vector3 vResult;
    float fRadius = sqrtf(fX * fX + fY * fY + fZ * fZ);
    vResult.x = fRadius;
    vResult.y = atan2f(fY, fX);
    vResult.z = 0.0f;
    if (fRadius > 0.0f)
    {
        float fCos = fZ / fRadius;
        vResult.z = acosf(__min(__max(fCos, -1.0f), 1.0f));
    }
    return vResult;
}

// PC 0x004D4B80
float AngleBetween(const Vector3& vFirst, const Vector3& vSecond)
{
    float fDot = vFirst.x * vSecond.x + vFirst.y * vSecond.y + vFirst.z * vSecond.z;
    if (fabsf(fDot) >= 1.0f) { return (fDot < 0.0f) ? VECTOR_PI : 0.0f; } return acosf(fDot);
}

// PC 0x004D4BF0
float AngleBetweenDegrees(const Vector3& vFirst, const Vector3& vSecond)
{
    return (float)(AngleBetween(vFirst, vSecond) * VECTOR_RADIANS_TO_DEGREES);
}

// PC 0x004D4C20
float AngleBetween2D(const Vector3& vFirst, const Vector3& vSecond)
{
    Vector3 vFirst2D(vFirst.x, vFirst.y, 0.0f);
    Vector3 vSecond2D(vSecond.x, vSecond.y, 0.0f);
    return AngleBetween(Vector3::Normalize(vFirst2D), Vector3::Normalize(vSecond2D));
}

// PC 0x004D4C90
float AngleBetween2DDegrees(const Vector3& vFirst, const Vector3& vSecond)
{
    return (float)(AngleBetween2D(vFirst, vSecond) * VECTOR_RADIANS_TO_DEGREES);
}

// PC 0x004D4CC0
float SignedAngleBetween2D(const Vector3& vFirst, const Vector3& vSecond)
{
    float fAngle = AngleBetween(vFirst, vSecond);
    return (vFirst.x * vSecond.y - vFirst.y * vSecond.x < 0.0f) ? -fAngle : fAngle;
}

// PC 0x004D4D10
float SignedAngleBetween2DDegrees(const Vector3& vFirst, const Vector3& vSecond)
{
    return (float)(SignedAngleBetween2D(vFirst, vSecond) * VECTOR_RADIANS_TO_DEGREES);
}

// PC 0x004D4D40
std::wstringstream& operator<<(std::wstringstream& sStream, const Vector3& vVector)
{
    sStream << L"[";
    sStream << vVector.x << L" ";
    sStream << vVector.y << L" ";
    sStream << vVector.z;
    sStream << L"]";
    return sStream;
}

// PC 0x004D4DD0
Vector4::Vector4(float fX, float fY, float fZ, float fW)
{
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
}

// PC 0x004D4DF0
void Vector4::Set(float fX, float fY, float fZ, float fW)
{
    x = fX;
    y = fY;
    z = fZ;
    w = fW;
}

// PC 0x004D4E10
Vector4& Vector4::Homogenize()
{
    if (w != 0.0f)
    {
        float fInverse = 1.0f / w;
        x *= fInverse;
        y *= fInverse;
        z = fInverse * z;
        w = 1.0f;
    }
    return *this;
}

// PC 0x004D4E50
const Vector4& Vector4::GetZero()
{
    static const Vector4 s_vZero(0.0f, 0.0f, 0.0f, 0.0f);
    return s_vZero;
}

// PC 0x004D4E90
Vector4::Vector4(const Vector3& vVector, float fW)
{
    x = vVector.x;
    y = vVector.y;
    z = vVector.z;
    w = fW;
}

// PC 0x004D4EB0
bool operator==(const Vector3& vFirst, const Vector3& vSecond)
{
    return vFirst.x == vSecond.x && vFirst.y == vSecond.y && vFirst.z == vSecond.z;
}

// PC 0x004D4EF0
bool operator!=(const Vector3& vFirst, const Vector3& vSecond)
{
    return !(vFirst == vSecond);
}

void Vector4::ByteSwap()
{
    ECBase::ByteSwap((int*)this, 4);
}

void Quaternion::ByteSwap()
{
    ECBase::ByteSwap((int*)this, 4);
}
