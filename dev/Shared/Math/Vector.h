#ifndef VECTOR_H
#define VECTOR_H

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

    Vector3 operator+(const Vector3& vOther) const;
    Vector3 operator-(const Vector3& vOther) const;
    float Length() const;
    Vector3 Normalize() const;
    float GetFacing() const;
    float GetPitch() const;
    static Vector3 Cross(const Vector3& vFirst, const Vector3& vSecond);
    static float Distance(const Vector3& vFirst, const Vector3& vSecond);
    bool IsEqual(const Vector3& vOther) const;

    float x;
    float y;
    float z;
    float w;
};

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
