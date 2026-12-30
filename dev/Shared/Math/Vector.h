#ifndef VECTOR_H
#define VECTOR_H

#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include <iosfwd>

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

namespace Math
{

class Vector4f;

__declspec(align(16)) class Vector3f
{
public:
    Vector3f() {}
    Vector3f(float fX, float fY, float fZ)
    {
        x = fX;
        y = fY;
        z = fZ;
    }
    Vector3f(const Vector4f& vOther);

    Vector3f& operator=(const Vector3f& vOther)
    {
        _mm_store_ps(&x, _mm_load_ps(&vOther.x));
        return *this;
    }

    Vector3f operator+(const Vector3f& vOther) const
    {
        Vector3f vResult;
        _mm_store_ps(&vResult.x, _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&vOther.x)));
        return vResult;
    }

    Vector3f operator-(const Vector3f& vOther) const
    {
        Vector3f vResult;
        _mm_store_ps(&vResult.x, _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&vOther.x)));
        return vResult;
    }

    Vector3f& operator*=(float fScale)
    {
        Vector3f vScale(fScale, fScale, fScale);
        _mm_store_ps(&x, _mm_mul_ps(_mm_load_ps(&x), _mm_load_ps(&vScale.x)));
        return *this;
    }
    float Length() const;
    Vector3f Normalize() const;
    static float GetFacing(const Vector3f& vVector);
    static float GetPitch(const Vector3f& vVector);
    static Vector3f Cross(const Vector3f& vFirst, const Vector3f& vSecond);

    // PC 0x00451A30
    static Vector3f Normalize(const Vector3f& vVector)
    {
        float fLength = vVector.x * vVector.x + vVector.y * vVector.y + vVector.z * vVector.z;
        if (fLength <= VECTOR_EPSILON)
        {
            static const Vector3f s_vDefault(1.0f, 0.0f, 0.0f);
            return Vector3f(s_vDefault.x, s_vDefault.y, s_vDefault.z);
        }
        fLength = 1.0f / sqrtf(fLength);
        return Vector3f(vVector.x * fLength, fLength * vVector.y, fLength * vVector.z);
    }

    static float Distance(const Vector3f& vFirst, const Vector3f& vSecond);
    bool IsEqual(const Vector3f& vOther) const;
    void ByteSwap();

    float x;
    float y;
    float z;
    float w;
};

Vector3f operator*(const Vector3f& vVector, float fScale);
Vector3f operator/(const Vector3f& vVector, float fScale);
bool operator==(const Vector3f& vFirst, const Vector3f& vSecond);
bool operator!=(const Vector3f& vFirst, const Vector3f& vSecond);
Vector3f AngleToVector(float fAngle);
Vector3f SphericalToCartesian(float fRadius, float fTheta, float fPhi);
Vector3f SphericalToCartesian(const Vector3f& vSpherical);
Vector3f CartesianToSpherical(const Vector3f& vVector);
float AngleBetween(const Vector3f& vFirst, const Vector3f& vSecond);
float AngleBetweenDegrees(const Vector3f& vFirst, const Vector3f& vSecond);
float AngleBetween2D(const Vector3f& vFirst, const Vector3f& vSecond);
float AngleBetween2DDegrees(const Vector3f& vFirst, const Vector3f& vSecond);
float SignedAngleBetween2D(const Vector3f& vFirst, const Vector3f& vSecond);
float SignedAngleBetween2DDegrees(const Vector3f& vFirst, const Vector3f& vSecond);
std::wstringstream& operator<<(std::wstringstream& sStream, const Vector3f& vVector);
void ByteSwap(Vector3f* a_pValues, int a_nCount);

__declspec(align(16)) class Vector4f
{
public:
    Vector4f() {}
    Vector4f(float fX, float fY, float fZ, float fW);
    Vector4f(const Vector3f& vVector, float fW);
    Vector4f(const Vector4f& vOther)
    {
        x = vOther.x;
        y = vOther.y;
        z = vOther.z;
        w = vOther.w;
    }

    void Set(float fX, float fY, float fZ, float fW);
    Vector4f& DivideByW();
    Vector4f& Homogenize();
    void ByteSwap();
    static const Vector4f& GetZero();

    float x;
    float y;
    float z;
    float w;
};

__declspec(align(16)) class Quaternionf
{
public:
    Quaternionf() {}
    Quaternionf(float fX, float fY, float fZ, float fW)
    {
        x = fX;
        y = fY;
        z = fZ;
        w = fW;
    }

    float GetFacing() const;
    float GetPitch() const;
    Vector3f GetDirection() const;
    static Quaternionf FromAngles(float fFacing, float fPitch, float fRoll);
    void ByteSwap();

    float x;
    float y;
    float z;
    float w;
};

Vector4f operator+(const Vector4f& vFirst, const Vector4f& vSecond);
Vector4f operator-(const Vector4f& vFirst, const Vector4f& vSecond);
Vector4f operator/(const Vector4f& vVector, float fScale);
bool operator==(const Vector4f& vFirst, const Vector4f& vSecond);
bool operator!=(const Vector4f& vFirst, const Vector4f& vSecond);
float Dot(const Vector4f& vFirst, const Vector4f& vSecond);
void ByteSwap(Vector4f* a_pValues, int a_nCount);
void ByteSwap(Quaternionf* a_pValues, int a_nCount);

class Plane
{
public:
    Plane();
    Plane(const Vector3f& vPoint, const Vector3f& vNormal);
    virtual ~Plane()
    {
    }

    float GetDistance(const Vector3f& vPoint) const;
    bool Intersect(const Vector3f& vStart, const Vector3f& vEnd, Vector3f& vHit, bool bSegment) const;
    void Set(const Vector3f& vPoint, const Vector3f& vNormal);
    void Set(const Vector3f& vNormal, float fDistance, bool bNormalize);

    Vector3f m_vNormal;
};

class Color4f
{
public:
    void ByteSwap();

    float r;
    float g;
    float b;
    float a;
};

void ByteSwap(Color4f* a_pValues, unsigned int a_nCount);
std::wistream& operator>>(std::wistream& sStream, Color4f& cColor);
float WrapDegrees(float fDegrees, float fMinDegrees, float fMaxDegrees);

__declspec(align(16)) class Matrix4x4f
{
public:
    Matrix4x4f() {}
    Matrix4x4f(const float* a_pfValues);
    Matrix4x4f(const Matrix4x4f& mOther)
    {
        *this = mOther;
    }

    Matrix4x4f& operator=(const Matrix4x4f& mOther)
    {
        _mm_store_ps(m_aafValues[0], _mm_load_ps(mOther.m_aafValues[0]));
        _mm_store_ps(m_aafValues[1], _mm_load_ps(mOther.m_aafValues[1]));
        _mm_store_ps(m_aafValues[2], _mm_load_ps(mOther.m_aafValues[2]));
        _mm_store_ps(m_aafValues[3], _mm_load_ps(mOther.m_aafValues[3]));
        return *this;
    }

    void SetZero()
    {
        memset(m_aafValues, 0, sizeof(m_aafValues));
    }

    void SetIdentity()
    {
        SetZero();
        m_aafValues[0][0] = 1.0f;
        m_aafValues[1][1] = 1.0f;
        m_aafValues[2][2] = 1.0f;
        m_aafValues[3][3] = 1.0f;
    }

    void ByteSwap();
    Quaternionf* GetQuaternion(Quaternionf* pOut, float fScale) const;
    void SetRow(int nRow, const Vector4f& vRow);
    Matrix4x4f GetTranspose() const;
    Matrix4x4f GetInverse() const;
    Matrix4x4f GetInverse(const Vector3f& vScale) const;

    static const Matrix4x4f& GetZero();
    static const Matrix4x4f& GetIdentity();

    static Matrix4x4f* MakeOrthographic(Matrix4x4f* pOut, float fLeft, float fRight, float fBottom, float fTop, float fNear, float fFar);
    static Matrix4x4f* MakeRotation(Matrix4x4f* pOut, const Quaternionf* pRotation);
    static Matrix4x4f* MakePerspective(Matrix4x4f* pOut, float fFovY, float fAspect, float fNear, float fFar);
    static Matrix4x4f* MakeScale(Matrix4x4f* pOut, const Vector3f* pScale);
    static Matrix4x4f* MakeTranslation(Matrix4x4f* pOut, const Vector3f* pTranslation);
    static Matrix4x4f* MakeTranslation(Matrix4x4f* pOut, const Vector4f* pTranslation);
    static Matrix4x4f* MakeRotation(Matrix4x4f* pOut, const Vector3f* pAxis, float fAngle);
    static Matrix4x4f* MakeTransform(Matrix4x4f* pOut, const Quaternionf* pRotation, const Vector3f* pTranslation);
    static Matrix4x4f* MakeTransform(Matrix4x4f* pOut, const Quaternionf* pRotation, const Vector3f* pTranslation, const Vector3f* pScale);
    float m_aafValues[4][4];
};

Vector4f* Transform(Vector4f* pOut, const Matrix4x4f* pMatrix, const Vector4f* pVector);
void ByteSwap(Matrix4x4f* a_pValues, int a_nCount);
} // namespace Math

#endif // VECTOR_H
