#ifndef VECTOR_H
#define VECTOR_H

#include <math.h>
#include <string.h>
#include <xmmintrin.h>
#include <iosfwd>

const float VECTOR_EPSILON = 0.000001f;

class Vector4;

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
    Vector3(const Vector4& vOther);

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
    void ByteSwap();

    float x;
    float y;
    float z;
    float w;
};

Vector3 operator*(const Vector3& vVector, float fScale);
Vector3 operator/(const Vector3& vVector, float fScale);
bool operator==(const Vector3& vFirst, const Vector3& vSecond);
bool operator!=(const Vector3& vFirst, const Vector3& vSecond);
Vector3 AngleToVector(float fAngle);
Vector3 SphericalToCartesian(float fRadius, float fTheta, float fPhi);
Vector3 SphericalToCartesian(const Vector3& vSpherical);
Vector3 CartesianToSpherical(const Vector3& vVector);
float AngleBetween(const Vector3& vFirst, const Vector3& vSecond);
float AngleBetweenDegrees(const Vector3& vFirst, const Vector3& vSecond);
float AngleBetween2D(const Vector3& vFirst, const Vector3& vSecond);
float AngleBetween2DDegrees(const Vector3& vFirst, const Vector3& vSecond);
float SignedAngleBetween2D(const Vector3& vFirst, const Vector3& vSecond);
float SignedAngleBetween2DDegrees(const Vector3& vFirst, const Vector3& vSecond);
std::wstringstream& operator<<(std::wstringstream& sStream, const Vector3& vVector);
void ByteSwap(Vector3* a_pValues, int a_nCount);

__declspec(align(16)) class Vector4
{
public:
    Vector4() {}
    Vector4(float fX, float fY, float fZ, float fW);
    Vector4(const Vector3& vVector, float fW);
    Vector4(const Vector4& vOther)
    {
        x = vOther.x;
        y = vOther.y;
        z = vOther.z;
        w = vOther.w;
    }

    void Set(float fX, float fY, float fZ, float fW);
    Vector4& DivideByW();
    Vector4& Homogenize();
    void ByteSwap();
    static const Vector4& GetZero();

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
    void ByteSwap();

    float x;
    float y;
    float z;
    float w;
};

Vector4 operator+(const Vector4& vFirst, const Vector4& vSecond);
Vector4 operator-(const Vector4& vFirst, const Vector4& vSecond);
Vector4 operator/(const Vector4& vVector, float fScale);
bool operator==(const Vector4& vFirst, const Vector4& vSecond);
bool operator!=(const Vector4& vFirst, const Vector4& vSecond);
float Dot(const Vector4& vFirst, const Vector4& vSecond);
void ByteSwap(Vector4* a_pValues, int a_nCount);
void ByteSwap(Quaternion* a_pValues, int a_nCount);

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

namespace Math
{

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
    Quaternion* GetQuaternion(Quaternion* pOut, float fScale) const;
    void SetRow(int nRow, const Vector4& vRow);
    Matrix4x4f GetTranspose() const;
    Matrix4x4f GetInverse() const;
    Matrix4x4f GetInverse(const Vector3& vScale) const;

    static const Matrix4x4f& GetZero();
    static const Matrix4x4f& GetIdentity();

    static Matrix4x4f* MakeOrthographic(Matrix4x4f* pOut, float fLeft, float fRight, float fBottom, float fTop, float fNear, float fFar);
    static Matrix4x4f* MakeRotation(Matrix4x4f* pOut, const Quaternion* pRotation);
    static Matrix4x4f* MakePerspective(Matrix4x4f* pOut, float fFovY, float fAspect, float fNear, float fFar);
    static Matrix4x4f* MakeScale(Matrix4x4f* pOut, const Vector3* pScale);
    static Matrix4x4f* MakeTranslation(Matrix4x4f* pOut, const Vector3* pTranslation);
    static Matrix4x4f* MakeTranslation(Matrix4x4f* pOut, const Vector4* pTranslation);
    static Matrix4x4f* MakeRotation(Matrix4x4f* pOut, const Vector3* pAxis, float fAngle);
    static Matrix4x4f* MakeTransform(Matrix4x4f* pOut, const Quaternion* pRotation, const Vector3* pTranslation);
    static Matrix4x4f* MakeTransform(Matrix4x4f* pOut, const Quaternion* pRotation, const Vector3* pTranslation, const Vector3* pScale);
    float m_aafValues[4][4];
};

Vector4* Transform(Vector4* pOut, const Matrix4x4f* pMatrix, const Vector4* pVector);
void ByteSwap(Matrix4x4f* a_pValues, int a_nCount);
} // namespace Math

#endif // VECTOR_H
