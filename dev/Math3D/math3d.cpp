#include "math3d.h"

int quaternionidentityoptimization = 1;

unsigned int topMask[5] = {0xffff0000, 0xff00ff00, 0xf0f0f0f0, 0xcccccccc,
                           0xaaaaaaaa};

Vector xaxis(1.0f, 0.0f, 0.0f);
Vector yaxis(0.0f, 1.0f, 0.0f);
Vector zaxis(0.0f, 0.0f, 1.0f);
// PC 0x005C0310
float DegToRad(float fDegrees)
{
    return fDegrees * DEG_TO_RAD;
}

#include <math.h>
#include <stdlib.h>
#include <string.h>

// PC 0x005C0320
double fastsqrt(double fValue)
{
    double fEstimate;
    unsigned long* pnEstimate = ((unsigned long*)&fEstimate) + 1;
    fEstimate = fValue;
    *pnEstimate = (0xBFCD4600 - *pnEstimate) >> 1;
    double fRoot = fEstimate;
    double fHalf = fValue * 0.5;
    fRoot = fRoot * (1.5 - fHalf * fRoot * fRoot);
    fRoot = fRoot * (1.5 - fHalf * fRoot * fRoot);
    fRoot = fRoot * (1.5 - fHalf * fRoot * fRoot);
    fRoot = fRoot * (1.5 - fHalf * fRoot * fRoot);
    return fValue * fRoot;
}
// PC 0x005C0390
double Round(float fValue, float fRoundTo)
{
    return floor(fValue / fRoundTo + 0.5f) * fRoundTo;
}
// PC 0x005C03C0
Vector VectorMin(const Vector& vFirst, const Vector& vSecond)
{
    return Vector(vFirst.m_fX < vSecond.m_fX ? vFirst.m_fX : vSecond.m_fX,
                  vFirst.m_fY < vSecond.m_fY ? vFirst.m_fY : vSecond.m_fY,
                  vFirst.m_fZ < vSecond.m_fZ ? vFirst.m_fZ : vSecond.m_fZ);
}
// PC 0x005C0420
Vector VectorMax(const Vector& vFirst, const Vector& vSecond)
{
    return Vector(vFirst.m_fX > vSecond.m_fX ? vFirst.m_fX : vSecond.m_fX,
                  vFirst.m_fY > vSecond.m_fY ? vFirst.m_fY : vSecond.m_fY,
                  vFirst.m_fZ > vSecond.m_fZ ? vFirst.m_fZ : vSecond.m_fZ);
}

// PC 0x005C41E0
Vector NormalOf(const Vector& vFirst, const Vector& vSecond,
                const Vector& vThird)
{
    Vector vNormal = cross(vSecond - vFirst, vThird - vSecond);
    float fMagnitude = magnitude(vNormal);
    if (fMagnitude == 0.0f)
    {
        return Vector(1.0f, 0.0f, 0.0f);
    }
    return vNormal * (1.0f / fMagnitude);
}

// PC 0x005C42B0
Vector Orth(const Vector& vector)
{
    float fX = xaxis * vector;
    float fY = yaxis * vector;
    if (fX * fX <= fY * fY)
    {
        return normalize(cross(vector, xaxis));
    }
    return normalize(cross(vector, yaxis));
}

Vector RandomOrth(const Vector& vector)
{
    Vector vDirection = vector;
    float fMagnitude = magnitude(vector);
    if (fMagnitude != 0.0f)
    {
        vDirection = vector * (1.0f / fMagnitude);
    }
    float fX = xaxis * vDirection;
    float fY = yaxis * vDirection;
    Vector vFirst;
    if (fX * fX <= fY * fY)
    {
        vFirst = normalize(cross(vDirection, xaxis));
    }
    else
    {
        vFirst = normalize(cross(vector, yaxis));
    }
    Vector vSecond = cross(vDirection, vFirst);
    float fAngle = (float)rand() * (1.0f / 32768.0f) * 2.0f * PI;
    float fCosine = (float)cos(fAngle);
    float fSine = (float)sin(fAngle);
    return vFirst * fCosine + vSecond * fSine;
}

// PC 0x005C0480
float BoxAbovePlane(const Vector& vMinimum, const Vector& vMaximum,
                    const Plane& plane)
{
    float fX = plane.m_vNormal.m_fX > 0.0f ? vMinimum.m_fX : vMaximum.m_fX;
    float fY = plane.m_vNormal.m_fY > 0.0f ? vMinimum.m_fY : vMaximum.m_fY;
    float fZ = plane.m_vNormal.m_fZ > 0.0f ? vMinimum.m_fZ : vMaximum.m_fZ;
    return fY * plane.m_vNormal.m_fY + fX * plane.m_vNormal.m_fX +
           fZ * plane.m_vNormal.m_fZ + plane.m_fDistance;
}
// PC 0x005C04F0
float SphereAbovePlane(const Vector& vCenter, float fRadius, const Plane& plane)
{
    return vCenter.m_fX * plane.m_vNormal.m_fX +
           vCenter.m_fY * plane.m_vNormal.m_fY +
           vCenter.m_fZ * plane.m_vNormal.m_fZ + plane.m_fDistance - fRadius;
}
// PC 0x005C0520
bool CapsuleAABBIntersect(const Vector& vStart, const Vector& vEnd, float fRadius,
                          const Vector& vMinimum, const Vector& vMaximum)
{
    Vector vFirst;
    Vector vSecond;
    Plane cPlane;

    vFirst = vStart - vMinimum;
    vSecond = vEnd - vMinimum;

    cPlane.m_vNormal = Vector(0.0f, 0.0f, -1.0f);
    if (SphereAbovePlane(vFirst, fRadius, cPlane) >= 0.0f && SphereAbovePlane(vSecond, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    cPlane.m_vNormal = Vector(0.0f, -1.0f, 0.0f);
    if (SphereAbovePlane(vFirst, fRadius, cPlane) >= 0.0f && SphereAbovePlane(vSecond, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    cPlane.m_vNormal = Vector(-1.0f, 0.0f, 0.0f);
    if (SphereAbovePlane(vFirst, fRadius, cPlane) >= 0.0f && SphereAbovePlane(vSecond, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }

    vFirst = vStart - vMaximum;
    vSecond = vEnd - vMaximum;

    cPlane.m_vNormal = Vector(0.0f, 0.0f, 1.0f);
    if (SphereAbovePlane(vFirst, fRadius, cPlane) >= 0.0f && SphereAbovePlane(vSecond, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    cPlane.m_vNormal = Vector(0.0f, 1.0f, 0.0f);
    if (SphereAbovePlane(vFirst, fRadius, cPlane) >= 0.0f && SphereAbovePlane(vSecond, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    cPlane.m_vNormal = Vector(1.0f, 0.0f, 0.0f);
    if (SphereAbovePlane(vFirst, fRadius, cPlane) >= 0.0f && SphereAbovePlane(vSecond, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    return true;
}

bool SphereAABBIntersect(const Vector& vCenter, float fRadius, const Vector& vMinimum, const Vector& vMaximum)
{
    Vector vOffset;
    Plane cPlane;

    vOffset = vCenter - vMinimum;

    cPlane.m_vNormal = Vector(0.0f, 0.0f, -1.0f);
    if (SphereAbovePlane(vOffset, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    cPlane.m_vNormal = Vector(0.0f, -1.0f, 0.0f);
    if (SphereAbovePlane(vOffset, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    cPlane.m_vNormal = Vector(-1.0f, 0.0f, 0.0f);
    if (SphereAbovePlane(vOffset, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }

    vOffset = vCenter - vMaximum;

    if (SphereAbovePlane(vOffset, fRadius, cPlane) >= 0.0f)
    {
        return false;
    }
    return true;
}

// PC 0x005C43B0
Vector VectorMax(List<Vector>& vectors)
{
    Vector vResult = vectors[0];
    for (int i = 0; i < vectors.GetSize(); i++)
    {
        if (!(vResult.m_fX > vectors[i].m_fX))
        {
            vResult.m_fX = vectors[i].m_fX;
        }
        if (!(vResult.m_fY > vectors[i].m_fY))
        {
            vResult.m_fY = vectors[i].m_fY;
        }
        if (!(vResult.m_fZ > vectors[i].m_fZ))
        {
            vResult.m_fZ = vectors[i].m_fZ;
        }
    }
    return vResult;
}
// PC 0x005C4570
Vector VectorMin(List<Vector>& vectors)
{
    Vector vResult = vectors[0];
    for (int i = 0; i < vectors.GetSize(); i++)
    {
        if (!(vResult.m_fX < vectors[i].m_fX))
        {
            vResult.m_fX = vectors[i].m_fX;
        }
        if (!(vResult.m_fY < vectors[i].m_fY))
        {
            vResult.m_fY = vectors[i].m_fY;
        }
        if (!(vResult.m_fZ < vectors[i].m_fZ))
        {
            vResult.m_fZ = vectors[i].m_fZ;
        }
    }
    return vResult;
}

// PC 0x005C0960
float fastmag(const Vector& vector)
{
    float fX = vector.m_fX;
    float fY = vector.m_fY;
    float fZ = vector.m_fZ;
    return (float)fastsqrt(fX * fX + fY * fY + fZ * fZ);
}
// PC 0x005C09A0
float magnitude(const Vector& vector)
{
    float fX = vector.m_fX;
    float fY = vector.m_fY;
    float fZ = vector.m_fZ;
    return (float)sqrt(fX * fX + fY * fY + fZ * fZ);
}
// PC 0x005C09D0
float magnitudesqr(const Vector& vector)
{
    float fX = vector.m_fX;
    float fY = vector.m_fY;
    float fZ = vector.m_fZ;
    return fX * fX + fY * fY + fZ * fZ;
}
// PC 0x005C0A00
void Vector::FastNormalize()
{
    float fMagnitude = fastmag(*this);
    if (fMagnitude < 1e-9)
    {
        m_fX = 1.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
        return;
    }

    float fReciprocal = 1.0f / fMagnitude;
    m_fX *= fReciprocal;
    m_fY *= fReciprocal;
    m_fZ *= fReciprocal;
}
// PC 0x005C0A70
void Vector::Normalize()
{
    float fMagnitude = magnitude(*this);
    if (fMagnitude < 1e-9)
    {
        m_fX = 1.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
        return;
    }

    float fReciprocal = 1.0f / fMagnitude;
    m_fX *= fReciprocal;
    m_fY *= fReciprocal;
    m_fZ *= fReciprocal;
}
// PC 0x005C0AD0
Vector fastnormalize(const Vector& vector)
{
    float fMagnitude = fastmag(vector);
    if (fMagnitude < 1e-9)
    {
        return Vector(1.0f, 0.0f, 0.0f);
    }

    float fReciprocal = 1.0f / fMagnitude;
    return Vector(vector.m_fX * fReciprocal, vector.m_fY * fReciprocal,
                  vector.m_fZ * fReciprocal);
}

// PC 0x005C0B50
Vector normalize(const Vector& vector)
{
    float fMagnitude = magnitude(vector);
    if (fMagnitude < 1e-9)
    {
        return Vector(1.0f, 0.0f, 0.0f);
    }

    float fReciprocal = 1.0f / fMagnitude;
    return Vector(vector.m_fX * fReciprocal, vector.m_fY * fReciprocal,
                  vector.m_fZ * fReciprocal);
}

// PC 0x005C0BD0
Vector cmul(const Vector& left, const Vector& right)
{
    return Vector(left.m_fX * right.m_fX, left.m_fY * right.m_fY,
                  left.m_fZ * right.m_fZ);
}

// PC 0x005C0C00
Vector cross(const Vector& vFirst, const Vector& vSecond)
{
    return Vector(vFirst.m_fY * vSecond.m_fZ - vFirst.m_fZ * vSecond.m_fY,
                  vFirst.m_fZ * vSecond.m_fX - vFirst.m_fX * vSecond.m_fZ,
                  vFirst.m_fX * vSecond.m_fY - vFirst.m_fY * vSecond.m_fX);
}

// PC 0x005C0C40
float cross_z(const Vector& vFirst, const Vector& vSecond)
{
    return vFirst.m_fX * vSecond.m_fY - vFirst.m_fY * vSecond.m_fX;
}
// PC 0x005C0C60
Vector& Vector::operator-=(const Vector& other)
{
    m_fX -= other.m_fX;
    m_fY -= other.m_fY;
    m_fZ -= other.m_fZ;
    return *this;
}
// PC 0x005C0C90
Vector& Vector::operator*=(float fScale)
{
    m_fX *= fScale;
    m_fY *= fScale;
    m_fZ *= fScale;
    return *this;
}
// PC 0x005C0CC0
Vector& Vector::operator/=(float fScale)
{
    if (fScale != 0.0f)
    {
        float fReciprocal = 1.0f / fScale;
        m_fX *= fReciprocal;
        m_fY *= fReciprocal;
        m_fZ *= fReciprocal;
    }
    return *this;
}
// PC 0x005C0D00
Vector planelineintersection(const Vector& vNormal, float fDistance,
                             const Vector& vStart, const Vector& vEnd)
{

    static Vector dif(0.0f, 0.0f, 0.0f);
    dif = vEnd - vStart;
    float fDenominator = dif * vNormal;
    float fProjection = 0.0f;
    if (fDenominator != 0.0f)
    {
        fProjection =
            -(vStart * vNormal + fDistance) /
            fDenominator;
    }
    return vStart + dif * fProjection;
}

float PlaneHeightAtPoint(const Vector& vNormal, float fDistance,
                         const Vector& vPoint);

// PC 0x005C4730
float PlaneHeightAtPoint(const Vector& vNormal, const Vector& vOrigin,
                         const Vector& vPoint)
{
    return PlaneHeightAtPoint(vNormal, 0.0f - vNormal * vOrigin, vPoint);
}

// PC 0x005C0E10
float PlaneHeightAtPoint(const Vector& vNormal, float fDistance,
                         const Vector& vPoint)
{
    if (vNormal.m_fZ == 0.0f)
    {
        return 0.0f;
    }
    return -(vNormal.m_fX * vPoint.m_fX + vNormal.m_fY * vPoint.m_fY +
             fDistance) /
           vNormal.m_fZ;
}
// PC 0x005C0E50
Vector lineproject(const Vector& vStart, const Vector& vEnd,
                   const Vector& vPoint)
{

    static Vector w(0.0f, 0.0f, 0.0f);
    w = vEnd - vStart;
    float fProjection = w * w;
    if (fProjection != 0.0f)
    {
        fProjection = ((vPoint - vStart) * w) / fProjection;
    }
    return vStart + w * fProjection;
}

// PC 0x005C4780
Vector segmentproject(const Vector& vStart, const Vector& vEnd,
                      const Vector& vPoint)
{
    if (equal(vStart, vEnd))
    {
        return vStart;
    }

    static Vector w(0.0f, 0.0f, 0.0f);
    w = vEnd - vStart;
    float fProjection = w * w;
    if (fProjection != 0.0f)
    {
        fProjection = ((vPoint - vStart) * w) / fProjection;
    }
    if (1.0f < fProjection)
    {
        fProjection = 1.0f;
    }
    else if (0.0f > fProjection)
    {
        fProjection = 0.0f;
    }
    return vStart + w * fProjection;
}

// PC 0x005C0F80
Matrix Transpose(const Matrix& matrix)
{
    return Matrix(Vector(matrix.m_vFirst.m_fX, matrix.m_vSecond.m_fX,
                         matrix.m_vThird.m_fX),
                  Vector(matrix.m_vFirst.m_fY, matrix.m_vSecond.m_fY,
                         matrix.m_vThird.m_fY),
                  Vector(matrix.m_vFirst.m_fZ, matrix.m_vSecond.m_fZ,
                         matrix.m_vThird.m_fZ));
}

#define SEGMENT_MAX(a, b) ((a) > (b) ? (a) : (b))

float norm(const Vector& vector)
{
    return SEGMENT_MAX(AbsoluteValue(vector.m_fX),
                       SEGMENT_MAX(AbsoluteValue(vector.m_fY), AbsoluteValue(vector.m_fZ)));
}
// PC 0x005C1010
Vector operator*(const Matrix& matrix, const Vector& vector)
{
    return Vector(matrix.m_vFirst.m_fX * vector.m_fX +
                      matrix.m_vSecond.m_fX * vector.m_fY +
                      matrix.m_vThird.m_fX * vector.m_fZ,
                  matrix.m_vFirst.m_fY * vector.m_fX +
                      matrix.m_vSecond.m_fY * vector.m_fY +
                      matrix.m_vThird.m_fY * vector.m_fZ,
                  matrix.m_vFirst.m_fZ * vector.m_fX +
                      matrix.m_vSecond.m_fZ * vector.m_fY +
                      matrix.m_vThird.m_fZ * vector.m_fZ);
}

// PC 0x005C4920
void Plane::Transform(const Vector& vPosition, const Quaternion& qOrientation)
{
    static Vector newnormal;
    static Vector origin;

    newnormal = -qOrientation * m_vNormal;
    origin = -qOrientation * (-m_vNormal * m_fDistance - vPosition);
    m_vNormal = newnormal;
    m_fDistance = -(origin * newnormal);
}

// PC 0x005C1070
Quaternion operator-(const Quaternion& quaternion)
{
    return Quaternion(quaternion.m_fW * -1.0f, quaternion.m_fX, quaternion.m_fY,
                      quaternion.m_fZ);
}
// PC 0x005C10A0
Quaternion operator*(const Quaternion& quaternion, float fScale)
{
    return Quaternion(quaternion.m_fW * fScale, quaternion.m_fX * fScale,
                      quaternion.m_fY * fScale, quaternion.m_fZ * fScale);
}

void Quaternion::operator*=(float fScale)
{
    m_fX *= fScale;
    m_fY *= fScale;
    m_fZ *= fScale;
    m_fW *= fScale;
}
// PC 0x005C10D0
Quaternion normalize(Quaternion quaternion)
{
    float fMagnitude = (float)sqrt(
        quaternion.m_fW * quaternion.m_fW + quaternion.m_fX * quaternion.m_fX +
        quaternion.m_fY * quaternion.m_fY + quaternion.m_fZ * quaternion.m_fZ);
    if (fMagnitude < 1e-9)
    {
        quaternion.m_fW = 1.0f;
        quaternion.m_fX = 0.0f;
        quaternion.m_fY = 0.0f;
        quaternion.m_fZ = 0.0f;
        return quaternion;
    }
    return quaternion * (1.0f / fMagnitude);
}

Quaternion operator+(const Quaternion& left, const Quaternion& right)
{
    return Quaternion(left.m_fW + right.m_fW, left.m_fX + right.m_fX, left.m_fY + right.m_fY,
                      left.m_fZ + right.m_fZ);
}

// PC 0x005C1180
Quaternion slerp(Quaternion first, const Quaternion& second, float fPosition)
{
    float fDot = dot(first, second);
    if (fDot < 0.0f)
    {
        first.m_fX = -first.m_fX;
        first.m_fY = -first.m_fY;
        first.m_fZ = -first.m_fZ;
        first.m_fW = -first.m_fW;
        fDot = -fDot;
    }
    if (fDot >= 1.0)
    {
        return normalize(first * (1.0f - fPosition) + second * fPosition);
    }
    float fAngle = (float)acos(fDot);
    float fInverseSine = 1.0f / (float)sqrt(1.0f - fDot * fDot);
    float fFirst = (float)sin((1.0f - fPosition) * fAngle) * fInverseSine;
    float fSecond = (float)sin(fAngle * fPosition) * fInverseSine;
    return first * fFirst + second * fSecond;
}

// PC 0x005C4CC0
Quaternion YawPitchRoll(float fYaw, float fPitch, float fRoll)
{
    fYaw *= DEG_TO_RAD;
    fPitch *= DEG_TO_RAD;
    fRoll *= DEG_TO_RAD;
    return Quaternion(zaxis, fYaw) *
           Quaternion(xaxis, fPitch) *
           Quaternion(yaxis, fRoll);
}
// PC 0x005C4E80
Quaternion LocalYawPitchRoll(Quaternion quaternion, float fYaw, float fPitch,
                             float fRoll)
{
    Vector vUp = Vector(0.0f, 0.0f, 0.0f) - quaternion.zdir();
    Vector vRight;
    vRight = quaternion.xdir();
    Vector vForward;
    vForward = quaternion.ydir();
    float fYawAngle = fYaw * DEG_TO_RAD;
    return Quaternion(vForward, fYawAngle) * Quaternion(vRight, fPitch * DEG_TO_RAD) * Quaternion(vUp, fRoll * DEG_TO_RAD);
}

// PC 0x005C1370
float Yaw(const Quaternion& quaternion)
{
    return atan2f(-2.0f * (quaternion.m_fY * quaternion.m_fX - quaternion.m_fZ * quaternion.m_fW), 1.0f - 2.0f * (quaternion.m_fX * quaternion.m_fX + quaternion.m_fZ * quaternion.m_fZ)) *
           RAD_TO_DEG;
}

// PC 0x005C13B0
float Pitch(const Quaternion& quaternion)
{
    static Vector v(0.0f, 0.0f, 0.0f);
    v = Vector(2.0f * (quaternion.m_fY * quaternion.m_fX -
                                quaternion.m_fZ * quaternion.m_fW),
                        1.0f - 2.0f * (quaternion.m_fZ * quaternion.m_fZ +
                                       quaternion.m_fX * quaternion.m_fX),
                        2.0f * (quaternion.m_fY * quaternion.m_fZ +
                                quaternion.m_fW * quaternion.m_fX));
    float fX = v.m_fX;
    float fY = v.m_fY;
    float fZ = v.m_fZ;
    return (float)atan2(fZ, (float)sqrt(fX * fX + fY * fY)) * RAD_TO_DEG;
}

// PC 0x005C5130
float Roll(Quaternion quaternion)
{
    quaternion =
        Quaternion(zaxis, Yaw(quaternion) * -DEG_TO_RAD) * quaternion;
    quaternion =
        Quaternion(xaxis, Pitch(quaternion) * -DEG_TO_RAD) * quaternion;
    return (float)atan2(-quaternion.xdir().m_fZ, quaternion.xdir().m_fX) *
           RAD_TO_DEG;
}

// PC 0x005C1480
float Yaw(const Vector& vector)
{
    return (float)atan2(-vector.m_fX, vector.m_fY) * RAD_TO_DEG;
}
// PC 0x005C14A0
float Pitch(const Vector& vector)
{
    float fX = vector.m_fX;
    float fY = vector.m_fY;
    float fZ = vector.m_fZ;
    return (float)atan2(fZ, (float)sqrt(fX * fX + fY * fY)) * RAD_TO_DEG;
}

// PC 0x005C5380
Quaternion pointto(const Vector& vector)
{
    static Vector v(0.0f, 0.0f, 0.0f);
    static Vector a(0.0f, 0.0f, 0.0f);
    v = normalize(vector);

    Vector vUp(0.0f, 0.0f, 1.0f);
    a = cross(vUp, v);
    float fSin = magnitude(a);
    if (fSin > 1.0f)
    {
        fSin = 1.0f;
    }
    else if (fSin < -1.0f)
    {
        fSin = -1.0f;
    }
    else if (fSin == 0.0f)
    {
        float fAngle = 0.0f;
        if (!(v.m_fZ > 0.0f))
        {
            fAngle = PI;
        }
        return Quaternion(xaxis, fAngle);
    }

    float fAngle = (float)asin(fSin);
    if (vUp * v < 0.0f)
    {
        fAngle = PI - fAngle;
    }
    return Quaternion(normalize(a), fAngle);
}

// PC 0x005C14D0
Quaternion RotationArc(Vector vFirst, Vector vSecond)
{
    static Quaternion q;
    vFirst.Normalize();
    vSecond.Normalize();
    Vector vCross = cross(vFirst, vSecond);
    float fDot = vFirst * vSecond;
    if (fDot <= -1.0f)
    {
        return Quaternion(0.0f, 1.0f, 0.0f, 0.0f);
    }

    float fScale = (float)sqrt((fDot + 1.0f) * 2.0f);
    q.m_fX = vCross.m_fX * (1.0f / fScale);
    q.m_fY = vCross.m_fY * (1.0f / fScale);
    q.m_fZ = (1.0f / fScale) * vCross.m_fZ;
    q.m_fW = fScale * 0.5f;
    return q;
}
// PC 0x005C1610
int polyhit(const Vector* pVertices, int nVertices, const Vector& vNormal,
            const float& fDistance, const Vector& vStart, const Vector& vEnd,
            Vector* pHit)
{

    float fStart = vNormal * vStart + fDistance;
    float fEnd = vNormal * vEnd + fDistance;
    if (fStart < 0.0f || fEnd > 0.0f || fStart == fEnd)
    {
        return 0;
    }

    static Vector the_point(0.0f, 0.0f, 0.0f);
    static Vector side(0.0f, 0.0f, 0.0f);
    static Vector vDiff(0.0f, 0.0f, 0.0f);
    float fPosition = fStart / (fStart - fEnd);
    the_point = (1.0f - fPosition) * vStart + fPosition * vEnd;
    int nHit = 1;
    int nShortEdges = 0;
    for (int i = 0; nHit && i < nVertices; i++)
    {
        vDiff = pVertices[(i + 1) % nVertices] - pVertices[i];
        if (vDiff * vDiff < 1e-6f)
        {
            nShortEdges++;
        }
        side = cross(vDiff, the_point - pVertices[i]);
        nHit = side * vNormal >= -POLYHIT_EDGE_TOLERANCE;
    }
    if (nShortEdges >= nVertices - 2)
    {
        return 0;
    }
    if (nHit && pHit)
    {
        *pHit = the_point;
    }
    return nHit;
}

// PC 0x005C1940
int polyhit(const Vector* pVertices, int nVertices, const Vector& vStart,
            const Vector& vEnd, Vector* pHit, Vector* pNormal)
{

    Vector vNormal(0.0f, 0.0f, 0.0f);
    for (int i = 0; i < nVertices - 2; i++)
    {
        const Vector* pVertex = &pVertices[i];
        const Vector* pNext = &pVertices[i + 1];
        Vector vFirst;
        vFirst.m_fX = pNext->m_fX - pVertex->m_fX;
        vFirst.m_fY = pNext->m_fY - pVertex->m_fY;
        vFirst.m_fZ = pNext->m_fZ - pVertex->m_fZ;
        Vector vSecond;
        vSecond.m_fX = pNext[1].m_fX - pVertex->m_fX;
        vSecond.m_fY = pNext[1].m_fY - pVertex->m_fY;
        vSecond.m_fZ = pNext[1].m_fZ - pVertex->m_fZ;
        vNormal.m_fX += vFirst.m_fY * vSecond.m_fZ - vFirst.m_fZ * vSecond.m_fY;
        vNormal.m_fY += vFirst.m_fZ * vSecond.m_fX - vFirst.m_fX * vSecond.m_fZ;
        vNormal.m_fZ += vFirst.m_fX * vSecond.m_fY - vFirst.m_fY * vSecond.m_fX;
    }
    float fMagnitude = magnitude(vNormal);
    if (fMagnitude < 1e-8f)
    {
        return 0;
    }
    vNormal *= 1.0f / fMagnitude;
    float fDistance = -(vNormal.m_fX * pVertices[0].m_fX + (vNormal.m_fY * pVertices[0].m_fY + vNormal.m_fZ * pVertices[0].m_fZ));
    float fStart = vNormal * vStart + fDistance;
    float fEnd = vNormal * vEnd + fDistance;
    if (fStart < 0.0f || fEnd > 0.0f || fStart == fEnd)
    {
        return 0;
    }
    float fPosition = fStart / (fStart - fEnd);
    Vector vPoint;
    vPoint.m_fX = (1.0f - fPosition) * vStart.m_fX + fPosition * vEnd.m_fX;
    vPoint.m_fY = (1.0f - fPosition) * vStart.m_fY + fPosition * vEnd.m_fY;
    vPoint.m_fZ = (1.0f - fPosition) * vStart.m_fZ + fPosition * vEnd.m_fZ;
    bool bHit = true;
    int nShortEdges = 0;
    for (i = 0; bHit && i < nVertices; i++)
    {
        Vector vEdge = pVertices[(i + 1) % nVertices] - pVertices[i];
        if (vEdge.m_fX * vEdge.m_fX + vEdge.m_fY * vEdge.m_fY + vEdge.m_fZ * vEdge.m_fZ < 1e-6f)
        {
            nShortEdges++;
        }
        Vector vSide = cross(vEdge, vPoint - pVertices[i]);
        bHit = vSide * vNormal >= 0.0f;
    }
    if (nShortEdges < nVertices - 2)
    {
        if (bHit)
        {
            if (pNormal)
            {
                *pNormal = vNormal;
            }
            if (pHit)
            {
                *pHit = vPoint;
            }
        }
    }
    else
    {
        bHit = false;
    }
    return bHit != false;
}
// PC 0x005C1E70
void BoxOutCode(const Vector& vPoint, const Vector& vMinimum,
                const Vector& vMaximum, unsigned char& nOutCode)
{
    nOutCode = 0;
    if (vPoint.m_fX < vMinimum.m_fX)
        nOutCode = 0x20;
    else if (vPoint.m_fX > vMaximum.m_fX)
        nOutCode = 0x10;
    if (vPoint.m_fY < vMinimum.m_fY)
        nOutCode |= 0x08;
    else if (vPoint.m_fY > vMaximum.m_fY)
        nOutCode |= 0x04;
    if (vPoint.m_fZ < vMinimum.m_fZ)
        nOutCode |= 0x02;
    else if (vPoint.m_fZ > vMaximum.m_fZ)
        nOutCode |= 0x01;
}
// PC 0x005C1F00
int BoxIntersect(Vector const& vStart, Vector const& vEnd,
                 Vector const& vMinimum, Vector const& vMaximum, Vector* vHit)
{
    unsigned char nCode1;
    BoxOutCode(vStart, vMinimum, vMaximum, nCode1);
    if (nCode1 == 0)
        return -1;

    unsigned char nCode2;
    BoxOutCode(vEnd, vMinimum, vMaximum, nCode2);
    if ((nCode2 & nCode1) != 0)
        return 0;

    if (nCode1 & 0x20)
    {
        float fT = (vMinimum.m_fX - vStart.m_fX) / (vEnd.m_fX - vStart.m_fX);
        float fY = (1.0f - fT) * vStart.m_fY + fT * vEnd.m_fY;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            vHit->m_fX = vMinimum.m_fX;
            vHit->m_fY = fY;
            vHit->m_fZ = fZ;
            return 1;
        }
    }
    else if (nCode1 & 0x10)
    {
        float fT = (vMaximum.m_fX - vStart.m_fX) / (vEnd.m_fX - vStart.m_fX);
        float fY = (1.0f - fT) * vStart.m_fY + fT * vEnd.m_fY;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            vHit->m_fX = vMaximum.m_fX;
            vHit->m_fY = fY;
            vHit->m_fZ = fZ;
            return 2;
        }
    }

    if (nCode1 & 8)
    {
        float fT = (vMinimum.m_fY - vStart.m_fY) / (vEnd.m_fY - vStart.m_fY);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fX >= vMinimum.m_fX && fX <= vMaximum.m_fX && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            vHit->m_fX = fX;
            vHit->m_fY = vMinimum.m_fY;
            vHit->m_fZ = fZ;
            return 3;
        }
    }
    else if (nCode1 & 4)
    {
        float fT = (vMaximum.m_fY - vStart.m_fY) / (vEnd.m_fY - vStart.m_fY);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fX >= vMinimum.m_fX && fX <= vMaximum.m_fX && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            vHit->m_fX = fX;
            vHit->m_fY = vMaximum.m_fY;
            vHit->m_fZ = fZ;
            return 4;
        }
    }

    if (nCode1 & 2)
    {
        float fT = (vMinimum.m_fZ - vStart.m_fZ) / (vEnd.m_fZ - vStart.m_fZ);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fY = (1.0f - fT) * vStart.m_fY + fT * vEnd.m_fY;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fX >= vMinimum.m_fX &&
            fX <= vMaximum.m_fX)
        {
            vHit->m_fX = fX;
            vHit->m_fY = fY;
            vHit->m_fZ = vMinimum.m_fZ;
            return 5;
        }
    }
    else if (nCode1 & 1)
    {
        float fT = (vMaximum.m_fZ - vStart.m_fZ) / (vEnd.m_fZ - vStart.m_fZ);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fY = fT * vEnd.m_fY + (1.0f - fT) * vStart.m_fY;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fX >= vMinimum.m_fX &&
            fX <= vMaximum.m_fX)
        {
            vHit->m_fX = fX;
            vHit->m_fY = fY;
            vHit->m_fZ = vMaximum.m_fZ;
            return 6;
        }
    }

    return 0;
}
// PC 0x005C2320
int BoxIntersect(Vector const& vStart, Vector const& vEnd,
                 Vector const& vMinimum, Vector const& vMaximum)
{
    unsigned char nCode1;
    BoxOutCode(vStart, vMinimum, vMaximum, nCode1);
    if (nCode1 == 0)
        return -1;

    unsigned char nCode2;
    BoxOutCode(vEnd, vMinimum, vMaximum, nCode2);
    if ((nCode2 & nCode1) != 0)
        return 0;

    if (nCode1 & 0x20)
    {
        float fT = (vMinimum.m_fX - vStart.m_fX) / (vEnd.m_fX - vStart.m_fX);
        float fY = (1.0f - fT) * vStart.m_fY + fT * vEnd.m_fY;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            return 1;
        }
    }
    else if (nCode1 & 0x10)
    {
        float fT = (vMaximum.m_fX - vStart.m_fX) / (vEnd.m_fX - vStart.m_fX);
        float fY = (1.0f - fT) * vStart.m_fY + fT * vEnd.m_fY;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            return 2;
        }
    }

    if (nCode1 & 8)
    {
        float fT = (vMinimum.m_fY - vStart.m_fY) / (vEnd.m_fY - vStart.m_fY);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fX >= vMinimum.m_fX && fX <= vMaximum.m_fX && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            return 3;
        }
    }
    else if (nCode1 & 4)
    {
        float fT = (vMaximum.m_fY - vStart.m_fY) / (vEnd.m_fY - vStart.m_fY);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fZ = (1.0f - fT) * vStart.m_fZ + fT * vEnd.m_fZ;
        if (fX >= vMinimum.m_fX && fX <= vMaximum.m_fX && fZ >= vMinimum.m_fZ &&
            fZ <= vMaximum.m_fZ)
        {
            return 4;
        }
    }

    if (nCode1 & 2)
    {
        float fT = (vMinimum.m_fZ - vStart.m_fZ) / (vEnd.m_fZ - vStart.m_fZ);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fY = (1.0f - fT) * vStart.m_fY + fT * vEnd.m_fY;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fX >= vMinimum.m_fX &&
            fX <= vMaximum.m_fX)
        {
            return 5;
        }
    }
    else if (nCode1 & 1)
    {
        float fT = (vMaximum.m_fZ - vStart.m_fZ) / (vEnd.m_fZ - vStart.m_fZ);
        float fX = (1.0f - fT) * vStart.m_fX + fT * vEnd.m_fX;
        float fY = fT * vEnd.m_fY + (1.0f - fT) * vStart.m_fY;
        if (fY >= vMinimum.m_fY && fY <= vMaximum.m_fY && fX >= vMinimum.m_fX &&
            fX <= vMaximum.m_fX)
        {
            return 6;
        }
    }

    return 0;
}

// PC 0x005C55C0
int CapsuleBoxIntersect(const Vector& vStart, const Vector& vEnd,
                        const Vector& vDirection, float fRadius,
                        const Vector& vMinimum, const Vector& vMaximum)
{
    Vector vSize(vMaximum.m_fX - vMinimum.m_fX, vMaximum.m_fY - vMinimum.m_fY,
                 vMaximum.m_fZ - vMinimum.m_fZ);
    float fBoxRadius = (float)fastsqrt(vSize * vSize) * 0.5f;
    Vector vCenter = (vMinimum + vMaximum) / 2.0f;
    return CapsuleSphereIntersect(vStart, vEnd, vDirection, fRadius, vCenter, fBoxRadius) != 0;
}

// PC 0x005C2690
int CapsuleSphereIntersect(const Vector& vStart, const Vector& vEnd,
                           const Vector& vDirection, float fRadius,
                           const Vector& vCenter, float fSphereRadius)
{
    Vector vPoint;
    Vector vDelta = vEnd - vStart;
    float fProjection = (vCenter - vStart) * vDirection;
    vPoint = vDirection * fProjection;
    if (fProjection < 0.0f)
    {
        vPoint = vStart;
    }
    else if (vPoint * vPoint > vDelta * vDelta)
    {
        vPoint = vEnd;
    }
    else
    {
        vPoint = vStart + vPoint;
    }
    Vector vDistance = vPoint - vCenter;
    float fTotal = fRadius + fSphereRadius;
    if (vDistance * vDistance > fTotal * fTotal)
    {
        return 0;
    }
    return 1;
}

int SphereSphereIntersect(const Vector& vFirst, float fFirstRadius, const Vector& vSecond,
                          float fSecondRadius)
{
    Vector vDifference = vFirst - vSecond;
    float fRadius = fFirstRadius + fSecondRadius;
    if (vDifference * vDifference > fRadius * fRadius)
    {
        return 0;
    }
    return 1;
}

// PC 0x005C2800
int SphereIntersect(const Vector& vStart, const Vector& vEnd,
                    const Vector& vCenter, float fRadius)
{
    Vector vDirection = vEnd - vStart;
    float fLengthSquared = vDirection * vDirection;
    if (fLengthSquared < 1e-9)
    {
        return 0;
    }

    float fPosition = ((vCenter - vStart) * vDirection) / fLengthSquared;
    fPosition = __min(1.0f, __max(0.0f, fPosition));

    Vector vClosest = vStart + vDirection * fPosition;
    if (magnitude(vClosest - vCenter) < fRadius)
    {
        return 1;
    }
    return 0;
}

// PC 0x005C2930
int equal(const Vector& vFirst, const Vector& vSecond)
{
    return vFirst.m_fX == vSecond.m_fX && vFirst.m_fY == vSecond.m_fY &&
           vFirst.m_fZ == vSecond.m_fZ;
}

// PC 0x005C2970
void MakeMatrix4x4(float* pMatrix, const Vector& vTranslation,
                   const Quaternion& quaternion)
{
    float fXX = quaternion.m_fX * quaternion.m_fX;
    float fYY = quaternion.m_fY * quaternion.m_fY;
    float fZZ = quaternion.m_fZ * quaternion.m_fZ;
    float fXY = quaternion.m_fX * quaternion.m_fY;
    float fXZ = quaternion.m_fX * quaternion.m_fZ;
    float fXW = quaternion.m_fX * quaternion.m_fW;
    float fYZ = quaternion.m_fY * quaternion.m_fZ;
    float fYW = quaternion.m_fY * quaternion.m_fW;
    float fZW = quaternion.m_fZ * quaternion.m_fW;

    pMatrix[3] = 0.0f;
    pMatrix[7] = 0.0f;
    pMatrix[11] = 0.0f;
    pMatrix[0] = 1.0f - 2.0f * (fZZ + fYY);
    pMatrix[1] = 2.0f * (fZW + fXY);
    pMatrix[2] = 2.0f * (fXZ - fYW);
    pMatrix[4] = 2.0f * (fXY - fZW);
    pMatrix[5] = 1.0f - 2.0f * (fZZ + fXX);
    pMatrix[6] = 2.0f * (fYZ + fXW);
    pMatrix[8] = 2.0f * (fYW + fXZ);
    pMatrix[9] = 2.0f * (fYZ - fXW);
    pMatrix[10] = 1.0f - 2.0f * (fYY + fXX);
    pMatrix[12] = vTranslation.m_fX;
    pMatrix[13] = vTranslation.m_fY;
    pMatrix[14] = vTranslation.m_fZ;
    pMatrix[15] = 1.0f;
}

void MakeMatrix4x4Transpose(float* pMatrix, const Vector& vTranslation,
                            const Quaternion& qRotation)
{
    float fXX = qRotation.m_fX * qRotation.m_fX;
    float fXY = qRotation.m_fX * qRotation.m_fY;
    float fXZ = qRotation.m_fX * qRotation.m_fZ;
    float fXW = qRotation.m_fX * qRotation.m_fW;
    float fYY = qRotation.m_fY * qRotation.m_fY;
    float fYZ = qRotation.m_fY * qRotation.m_fZ;
    float fYW = qRotation.m_fY * qRotation.m_fW;
    float fZZ = qRotation.m_fZ * qRotation.m_fZ;
    float fZW = qRotation.m_fZ * qRotation.m_fW;

    pMatrix[0] = -(1.0f - 2.0f * (fYY + fZZ));
    pMatrix[1] = -2.0f * (fXY + fZW);
    pMatrix[2] = -2.0f * (fXZ - fYW);
    pMatrix[3] = 0.0f;
    pMatrix[4] = 2.0f * (fXY - fZW);
    pMatrix[5] = 1.0f - 2.0f * (fXX + fZZ);
    pMatrix[6] = 2.0f * (fYZ + fXW);
    pMatrix[7] = 0.0f;
    pMatrix[8] = 2.0f * (fXZ + fYW);
    pMatrix[9] = 2.0f * (fYZ - fXW);
    pMatrix[10] = 1.0f - 2.0f * (fXX + fYY);
    pMatrix[11] = 0.0f;
    pMatrix[12] = vTranslation.m_fX;
    pMatrix[13] = vTranslation.m_fY;
    pMatrix[14] = vTranslation.m_fZ;
    pMatrix[15] = 1.0f;
}
// PC 0x005C2A60
float* Homogenize(const Vector& vector, const float& fW)
{
    static float a[4];
    a[0] = vector.m_fX;
    a[1] = vector.m_fY;
    a[2] = vector.m_fZ;
    a[3] = fW;
    return a;
}
bool Interpolate(const bool& bFirst, const bool& bSecond, float fPosition)
{
    return bSecond;
}

int Interpolate(const int& nFirst, const int& nSecond, float fPosition)
{
    int nResult;
    roundToInt(nResult, nFirst * (1.0f - fPosition) + nSecond * fPosition);
    return nResult;
}

// PC 0x005C2A90
Quaternion InterpolateBezier(const Quaternion& qStart, const Quaternion& qEnd,
                             const Quaternion& qControl1,
                             const Quaternion& qControl2, float fPosition)
{
    Quaternion qFirst = slerp(qStart, qControl1, fPosition);
    Quaternion qSecond = slerp(qControl1, qControl2, fPosition);
    Quaternion qThird = slerp(qControl2, qEnd, fPosition);

    Quaternion qFourth = slerp(qFirst, qSecond, fPosition);
    Quaternion qFifth = slerp(qSecond, qThird, fPosition);
    return slerp(qFourth, qFifth, fPosition);
}

// PC 0x005C5670
Vector InterpolateBezier(const Vector& vStart, const Vector& vEnd,
                         const Vector& vControl1, const Vector& vControl2,
                         float fPosition)
{
    float fInverse = 1.0f - fPosition;
    Vector avPoints[3];

    avPoints[0] = fInverse * vStart + fPosition * vControl1;
    avPoints[1] = fInverse * vControl1 + fPosition * vControl2;
    avPoints[2] = fInverse * vControl2 + fPosition * vEnd;

    avPoints[0] = fInverse * avPoints[0] + fPosition * avPoints[1];
    avPoints[1] = fInverse * avPoints[1] + fPosition * avPoints[2];

    Vector vResult = fInverse * avPoints[0] + fPosition * avPoints[1];
    return vResult;
}

// PC 0x005C2BD0
float InterpolateBezier(float fStart, float fEnd, float fControl1,
                        float fControl2, float fPosition)
{
    float fInverse = 1.0f - fPosition;
    float afPoints[3];

    afPoints[0] = fInverse * fStart + fPosition * fControl1;
    afPoints[1] = fInverse * fControl1 + fPosition * fControl2;
    afPoints[2] = fInverse * fControl2 + fPosition * fEnd;

    afPoints[0] = fInverse * afPoints[0] + fPosition * afPoints[1];
    afPoints[1] = fInverse * afPoints[1] + fPosition * afPoints[2];

    float fResult = fInverse * afPoints[0] + fPosition * afPoints[1];
    return fResult;
}
// PC 0x005C2C40
static double IntersectLineSegments2d_NumericAdd(double* pValues, int nCount)
{
    double afMagnitudes[10];
    int i;
    for (i = 0; i < nCount; i++)
    {
        afMagnitudes[i] = fabs(pValues[i]);
    }

    for (i = 0; i < nCount; i++)
    {
        double fLargest = afMagnitudes[i];
        int nLargest = i;
        for (int j = i + 1; j < nCount; j++)
        {
            double fMagnitude = afMagnitudes[j];
            if (fMagnitude > fLargest)
            {
                nLargest = j;
                fLargest = fMagnitude;
            }
        }
        double fSwap = pValues[nLargest];
        pValues[nLargest] = pValues[i];
        pValues[i] = fSwap;
        afMagnitudes[nLargest] = afMagnitudes[i];
    }

    double fSum = pValues[0];
    for (i = 1; i < nCount; i++)
    {
        fSum += pValues[i];
    }
    return fSum;
}
int descendingdoubles(const void* pFirst, const void* pSecond)
{
    double fFirst = fabs(*(const double*)pFirst);
    double fSecond = fabs(*(const double*)pSecond);
    if (fSecond > fFirst)
    {
        return 1;
    }
    if (fSecond < fFirst)
    {
        return -1;
    }
    return 0;
}

// PC 0x005C2E10
int IntersectLineSegments2d(const Vector& vStart, const Vector& vEnd,
                            const Vector& vSideStart, const Vector& vSideEnd,
                            Vector& vIntersection, bool bInfiniteStart,
                            bool bInfiniteEnd, bool bInfiniteSideStart,
                            bool bInfiniteSideEnd)
{
    float fStartX = vStart.m_fX;
    float fStartY = vStart.m_fY;
    float fDeltaX = vEnd.m_fX - vStart.m_fX;
    float fDeltaY = vEnd.m_fY - vStart.m_fY;
    float fSideStartX = vSideStart.m_fX;
    float fSideStartY = vSideStart.m_fY;
    float fSideDeltaX = vSideEnd.m_fX - vSideStart.m_fX;
    float fSideDeltaY = vSideEnd.m_fY - vSideStart.m_fY;
    float fDenominator = fDeltaX * fSideDeltaY - fSideDeltaX * fDeltaY;
    if (fabs(fDenominator) < 1e-12f)
    {
        return 0;
    }

    double afFirst[4];
    double fFactor = fSideStartX;
    afFirst[0] = fFactor * fSideDeltaY;
    afFirst[1] = (double)-fSideStartY * fSideDeltaX;
    afFirst[2] = (double)-fStartX * fSideDeltaY;
    afFirst[3] = (double)fSideDeltaX * fStartY;
    double afSecond[4];
    afSecond[0] = (double)fStartX * fDeltaY;
    afSecond[1] = (double)-fStartY * fDeltaX;
    afSecond[2] = (double)-fSideStartX * fDeltaY;
    afSecond[3] = (double)fSideStartY * fDeltaX;

    float fPosition = (float)(IntersectLineSegments2d_NumericAdd(afFirst, 4) / fDenominator);
    float fSidePosition = (float)(IntersectLineSegments2d_NumericAdd(afSecond, 4) / -fDenominator);
    if (!bInfiniteStart && fPosition < -1e-12f)
    {
        return 0;
    }
    if (!bInfiniteEnd && 1.0f < fPosition)
    {
        return 0;
    }
    if (!bInfiniteSideStart && fSidePosition < -1e-12f)
    {
        return 0;
    }
    if (!bInfiniteSideEnd && 1.0f < fSidePosition)
    {
        return 0;
    }

    vIntersection = vSideStart + (vSideEnd - vSideStart) * fSidePosition;
    return 1;
}
// PC 0x005C3010
Quaternion::Quaternion(Vector vAxis, float fAngle)
{
    if (fAngle == 0.0f)
    {
        m_fX = m_fY = m_fZ = 0.0f;
        m_fW = 1.0f;
        return;
    }

    vAxis = normalize(vAxis);
    float fHalfAngle = fAngle * 0.5f;
    m_fW = (float)cos(fHalfAngle);
    vAxis *= (float)sin(fHalfAngle);
    m_fX = vAxis.m_fX;
    m_fY = vAxis.m_fY;
    m_fZ = vAxis.m_fZ;
}

// PC 0x005C5EC0
void BuildCubicSpline(int nPoints, const float* pValues, const float* pTimes,
                      bool bNaturalStart, float fStartTangent, bool bNaturalEnd,
                      float fEndTangent, List<float>& lstA, List<float>& lstB,
                      List<float>& lstC, List<float>& lstD)
{
    lstA.m_nCount = 0;
    lstB.m_nCount = 0;
    lstC.m_nCount = 0;
    lstD.m_nCount = 0;
    lstA.SetSize(nPoints - 1);
    lstB.SetSize(nPoints - 1);
    lstC.SetSize(nPoints - 1);
    lstD.SetSize(nPoints - 1);

    if (nPoints == 2)
    {
        lstA[0] = pValues[0];
        lstB[0] = pValues[1] - pValues[0];
        lstC[0] = 0.0f;
        lstD[0] = 0.0f;
        return;
    }

    int i;
    List<float> lstSecond;
    List<float> lstWork;

    lstWork.SetSize(nPoints);
    lstSecond.SetSize(nPoints);

    if (bNaturalStart)
    {
        lstSecond[0] = 0.0f;
        lstWork[0] = 0.0f;
    }
    else
    {
        lstSecond[0] = -0.5f;
        lstWork[0] = (3.0f / (pTimes[1] - pTimes[0])) *
                     ((pValues[1] - pValues[0]) / (pTimes[1] - pTimes[0]) - fStartTangent);
    }

    for (i = 1; i < nPoints - 1; i++)
    {
        float fRatio = (pTimes[i] - pTimes[i - 1]) / (pTimes[i + 1] - pTimes[i - 1]);
        float fPivot = fRatio * lstSecond[i - 1] + 2.0f;

        lstSecond[i] = (fRatio - 1.0f) / fPivot;
        lstWork[i] = (pValues[i + 1] - pValues[i]) / (pTimes[i + 1] - pTimes[i]) -
                     (pValues[i] - pValues[i - 1]) / (pTimes[i] - pTimes[i - 1]);
        lstWork[i] = (6.0f * lstWork[i] / (pTimes[i + 1] - pTimes[i - 1]) - fRatio * lstWork[i - 1]) / fPivot;
    }

    if (bNaturalEnd)
    {
        lstSecond[nPoints - 1] = 0.0f;
        lstWork[nPoints - 1] = 0.0f;
    }
    else
    {
        float fHalf = 0.5f;
        float fEnd = (3.0f / (pTimes[nPoints - 1] - pTimes[nPoints - 2])) *
                     (fEndTangent - (pValues[nPoints - 1] - pValues[nPoints - 2]) / (pTimes[nPoints - 1] - pTimes[nPoints - 2]));

        lstSecond[nPoints - 1] = (fEnd - fHalf * lstWork[nPoints - 2]) / (fHalf * lstSecond[nPoints - 2] + 1.0f);
    }

    for (i = nPoints - 2; i >= 0; i--)
    {
        lstSecond[i] = lstSecond[i] * lstSecond[i + 1] + lstWork[i];
    }

    for (i = 0; i < nPoints - 1; i++)
    {
        float fStep = pTimes[i + 1] - pTimes[i];
        float fStartSquared = pTimes[i] * pTimes[i];
        float fEndSquared = pTimes[i + 1] * pTimes[i + 1];
        float fStartCubed = fStartSquared * pTimes[i];
        float fEndCubed = fEndSquared * pTimes[i + 1];

        lstA[i] = (pValues[i] * pTimes[i + 1] - pValues[i + 1] * pTimes[i]) / fStep +
                  (fEndCubed / fStep - fStep * pTimes[i + 1]) * (lstSecond[i] / 6.0f) +
                  (fStep * pTimes[i] - fStartCubed / fStep) * (lstSecond[i + 1] / 6.0f);
        lstB[i] = (pValues[i + 1] - pValues[i]) / fStep +
                  (fStep - 3.0f * fEndSquared / fStep) * (lstSecond[i] / 6.0f) +
                  (3.0f * fStartSquared / fStep - fStep) * (lstSecond[i + 1] / 6.0f);
        lstC[i] = 0.5f * (lstSecond[i] * pTimes[i + 1] - lstSecond[i + 1] * pTimes[i]) / fStep;
        lstD[i] = (lstSecond[i + 1] - lstSecond[i]) / (6.0f * fStep);
    }
}
// PC 0x005C6370
void BuildCubicSpline(int nPoints, const Vector* pValues, const float* pTimes,
                      bool bNaturalStart, Vector vStartTangent, bool bNaturalEnd,
                      Vector vEndTangent, List<Vector>& lstA, List<Vector>& lstB,
                      List<Vector>& lstC, List<Vector>& lstD)
{
    int i;
    List<float> lstValues;
    List<float> lstAxisA;
    List<float> lstAxisB;
    List<float> lstAxisC;
    List<float> lstAxisD;

    lstA.m_nCount = 0;
    lstB.m_nCount = 0;
    lstC.m_nCount = 0;
    lstD.m_nCount = 0;
    lstA.SetSize(nPoints - 1);
    lstB.SetSize(nPoints - 1);
    lstC.SetSize(nPoints - 1);
    lstD.SetSize(nPoints - 1);
    lstValues.SetSize(nPoints);

    for (i = 0; i < nPoints; i++)
    {
        lstValues[i] = pValues[i].m_fX;
    }
    BuildCubicSpline(nPoints, lstValues.m_pList, pTimes, bNaturalStart, vStartTangent.m_fX, bNaturalEnd,
                     vEndTangent.m_fX, lstAxisA, lstAxisB, lstAxisC, lstAxisD);
    for (i = 0; i < nPoints - 1; i++)
    {
        lstValues[i] = pValues[i].m_fY;
        lstA[i].m_fX = lstAxisA[i];
        lstB[i].m_fX = lstAxisB[i];
        lstC[i].m_fX = lstAxisC[i];
        lstD[i].m_fX = lstAxisD[i];
    }
    lstValues[nPoints - 1] = pValues[nPoints - 1].m_fY;
    BuildCubicSpline(nPoints, lstValues.m_pList, pTimes, bNaturalStart, vStartTangent.m_fY, bNaturalEnd,
                     vEndTangent.m_fY, lstAxisA, lstAxisB, lstAxisC, lstAxisD);
    for (i = 0; i < nPoints - 1; i++)
    {
        lstValues[i] = pValues[i].m_fZ;
        lstA[i].m_fY = lstAxisA[i];
        lstB[i].m_fY = lstAxisB[i];
        lstC[i].m_fY = lstAxisC[i];
        lstD[i].m_fY = lstAxisD[i];
    }
    lstValues[nPoints - 1] = pValues[nPoints - 1].m_fZ;
    BuildCubicSpline(nPoints, lstValues.m_pList, pTimes, bNaturalStart, vStartTangent.m_fZ, bNaturalEnd,
                     vEndTangent.m_fZ, lstAxisA, lstAxisB, lstAxisC, lstAxisD);
    for (i = 0; i < nPoints - 1; i++)
    {
        lstA[i].m_fZ = lstAxisA[i];
        lstB[i].m_fZ = lstAxisB[i];
        lstC[i].m_fZ = lstAxisC[i];
        lstD[i].m_fZ = lstAxisD[i];
    }
}

// The middle one of the three pieces through four points
void BuildCubicSpline(const float* pValues, const float* pTimes, bool bNaturalStart, float fStartTangent,
                      bool bNaturalEnd, float fEndTangent, float* pCoefficients)
{
    float afSecond[4];
    float afWork[4];

    if (bNaturalStart)
    {
        afSecond[0] = 0.0f;
        afWork[0] = 0.0f;
    }
    else
    {
        afSecond[0] = -0.5f;
        afWork[0] = (3.0f / (pTimes[1] - pTimes[0])) *
                    ((pValues[1] - pValues[0]) / (pTimes[1] - pTimes[0]) - fStartTangent);
    }

    int i;
    for (i = 1; i < 3; i++)
    {
        float fRatio = (pTimes[i] - pTimes[i - 1]) / (pTimes[i + 1] - pTimes[i - 1]);
        float fPivot = fRatio * afSecond[i - 1] + 2.0f;

        afSecond[i] = (fRatio - 1.0f) / fPivot;
        afWork[i] = (pValues[i + 1] - pValues[i]) / (pTimes[i + 1] - pTimes[i]) -
                    (pValues[i] - pValues[i - 1]) / (pTimes[i] - pTimes[i - 1]);
        afWork[i] = (6.0f * afWork[i] / (pTimes[i + 1] - pTimes[i - 1]) - fRatio * afWork[i - 1]) / fPivot;
    }

    if (bNaturalEnd)
    {
        afSecond[3] = 0.0f;
    }
    else
    {
        float fEnd = (3.0f / (pTimes[3] - pTimes[2])) *
                     (fEndTangent - (pValues[3] - pValues[2]) / (pTimes[3] - pTimes[2]));

        afSecond[3] = (fEnd - 0.5f * afWork[2]) / (0.5f * afSecond[2] + 1.0f);
    }

    for (i = 2; i >= 1; i--)
    {
        afSecond[i] = afSecond[i] * afSecond[i + 1] + afWork[i];
    }

    float fStep = pTimes[2] - pTimes[1];
    float fStartSquared = pTimes[1] * pTimes[1];
    float fEndSquared = pTimes[2] * pTimes[2];
    float fStartCubed = fStartSquared * pTimes[1];
    float fEndCubed = fEndSquared * pTimes[2];

    pCoefficients[0] = (pValues[1] * pTimes[2] - pValues[2] * pTimes[1]) / fStep +
                       (fEndCubed / fStep - fStep * pTimes[2]) * (afSecond[1] / 6.0f) +
                       (fStep * pTimes[1] - fStartCubed / fStep) * (afSecond[2] / 6.0f);
    pCoefficients[1] = (pValues[2] - pValues[1]) / fStep +
                       (fStep - 3.0f * fEndSquared / fStep) * (afSecond[1] / 6.0f) +
                       (3.0f * fStartSquared / fStep - fStep) * (afSecond[2] / 6.0f);
    pCoefficients[2] = 0.5f * (afSecond[1] * pTimes[2] - afSecond[2] * pTimes[1]) / fStep;
    pCoefficients[3] = (afSecond[2] - afSecond[1]) / (6.0f * fStep);
}

// PC 0x005C30B0
static void SwapRows(int nFirst, int nSecond, float* pMatrix, float* pVector, int nColumns, float* pWork)
{
    memcpy(pWork, pMatrix + nColumns * nSecond, nColumns * sizeof(float));
    memcpy(pMatrix + nColumns * nSecond, pMatrix + nColumns * nFirst, nColumns * sizeof(float));
    memcpy(pMatrix + nColumns * nFirst, pWork, nColumns * sizeof(float));

    float fValue = pVector[nSecond];
    pVector[nSecond] = pVector[nFirst];
    pVector[nFirst] = fValue;
}
// PC 0x005C3140
static void SwapColumns(int nFirst, int nSecond, float* pMatrix, int* pnOrder, int nRows, int nColumns, float* pWork)
{
    int i;

    for (i = 0; i < nRows; i++)
    {
        pWork[i] = pMatrix[nColumns * i + nSecond];
    }
    for (i = 0; i < nRows; i++)
    {
        pMatrix[nColumns * i + nSecond] = pMatrix[nColumns * i + nFirst];
    }
    for (i = 0; i < nRows; i++)
    {
        pMatrix[nColumns * i + nFirst] = pWork[i];
    }

    int nOrder = pnOrder[nSecond];
    pnOrder[nSecond] = pnOrder[nFirst];
    pnOrder[nFirst] = nOrder;
}
// PC 0x005C3470
static void EliminateRows(int nRow, int nColumn, float* pMatrix, float* pVector, int nRows, int nColumns)
{
    float fPivot = pMatrix[nColumns * nRow + nColumn];

    for (int i = nRow + 1; i < nRows; i++)
    {
        float fFactor = pMatrix[nColumns * i + nColumn] / fPivot;

        pMatrix[nColumns * i + nColumn] = 0.0f;
        for (int j = nColumn + 1; j < nColumns; j++)
        {
            pMatrix[nColumns * i + j] -= fFactor * pMatrix[nColumns * nRow + j];
        }
        pVector[i] -= fFactor * pVector[nRow];
    }
}

// PC 0x005C6870
void GaussianElimination(bool* pbSolved, float* pResult, List<float*>& lstNullSpace,
                         const float* pMatrix, const float* pVector, int nRows,
                         int nColumns)
{
    if (nColumns <= 0 || nRows < 0)
    {
        return;
    }

    int i;
    int j;
    int nWork = nRows > nColumns ? nRows : nColumns;
    float* pWork = new float[nWork + nRows * nColumns + nRows];
    int* pnOrder = new int[nColumns];
    float* pA = pWork + nWork;
    float* pB = pA + nRows * nColumns;

    memcpy(pA, pMatrix, nRows * nColumns * sizeof(float));
    memcpy(pB, pVector, nRows * sizeof(float));
    for (i = 0; i < nColumns; i++)
    {
        pnOrder[i] = i;
    }

    int nStep = 0;
    int nColumn = 0;
    int nPivotRow = 0;
    int nPivotColumn = 0;

    for (; nStep < nRows && nColumn < nColumns; nStep++, nColumn++)
    {
        float fLargest = 0.0f;

        for (i = nStep; i < nRows; i++)
        {
            for (j = nColumn; j < nColumns; j++)
            {
                if (fabs(pA[j + nColumns * i]) > fLargest)
                {
                    nPivotRow = i;
                    nPivotColumn = j;
                    fLargest = (float)fabs(pA[j + nColumns * i]);
                }
            }
        }
        if (fLargest == 0.0f)
        {
            break;
        }
        SwapRows(nStep, nPivotRow, pA, pB, nColumns, pWork);
        SwapColumns(nColumn, nPivotColumn, pA, pnOrder, nRows, nColumns, pWork);
        EliminateRows(nStep, nColumn, pA, pB, nRows, nColumns);
    }

    float* pSolution = new float[nColumns];

    memset(pSolution, 0, nColumns * sizeof(float));

    List<float*> lstVectors;

    for (nStep = nColumns - 1; nStep >= nRows || (nStep >= 0 && pA[nColumns * nStep + nStep] == 0.0f); nStep--)
    {
        float* pFree = new float[nColumns];

        memset(pFree, 0, nColumns * sizeof(float));
        pFree[nStep] = 1.0f;
        lstVectors.Add(pFree);
    }
    for (; nStep >= 0; nStep--)
    {
        float fPivot = pA[nColumns * nStep + nStep];

        for (j = nStep + 1; j < nColumns; j++)
        {
            float fFactor = pA[nColumns * nStep + j];

            pB[nStep] -= fFactor * pSolution[j];
            for (i = 0; i < lstVectors.GetSize(); i++)
            {
                lstVectors[i][nStep] -= fFactor * lstVectors[i][j];
            }
        }
        pSolution[nStep] = pB[nStep] / fPivot;
        pB[nStep] = 0.0f;
        for (i = 0; i < lstVectors.GetSize(); i++)
        {
            float* pFree = lstVectors[i];
            pFree[nStep] /= fPivot;
        }
    }

    *pbSolved = true;
    for (i = 0; i < nRows; i++)
    {
        if (pB[i] != 0.0f)
        {
            *pbSolved = false;
            break;
        }
    }

    for (i = 0; i < lstVectors.GetSize(); i++)
    {
        lstNullSpace.Add(new float[nColumns]);
    }
    for (i = 0; i < nColumns; i++)
    {
        for (j = 0; j < nColumns; j++)
        {
            if (pnOrder[j] == i)
            {
                pResult[i] = pSolution[j];
                for (int k = 0; k < lstVectors.GetSize(); k++)
                {
                    lstNullSpace[k][i] = lstVectors[k][j];
                }
                break;
            }
        }
    }

    delete[] pnOrder;
    delete[] pWork;
    for (i = 0; i < lstVectors.GetSize(); i++)
    {
        delete[] lstVectors[i];
    }
}
// PC 0x005C6E50
Vector GetBarycentrics(const Vector& vPoint, const Vector* pTriangle,
                       const Vector& vNormal, bool bClamp)
{
    Vector vRight = Orth(vNormal);
    Vector vUp = cross(vNormal, vRight);
    Vector vFirst = pTriangle[1] - pTriangle[0];
    Vector vSecond = pTriangle[2] - pTriangle[0];
    Vector vOffset = vPoint - pTriangle[0];
    float afMatrix[9];
    float afVector[3];

    afMatrix[0] = 0.0f;
    afMatrix[3] = 0.0f;
    afMatrix[6] = 1.0f;
    afMatrix[1] = vRight * vFirst;
    afMatrix[4] = vUp * vFirst;
    afMatrix[7] = 1.0f;
    afMatrix[2] = vRight * vSecond;
    afMatrix[5] = vUp * vSecond;
    afMatrix[8] = 1.0f;
    afVector[0] = vRight * vOffset;
    afVector[1] = vUp * vOffset;
    afVector[2] = 1.0f;

    bool bSolved;
    Vector vResult;
    List<float*> lstNullSpace;
    float* pResult = &vResult.m_fX;

    GaussianElimination(&bSolved, pResult, lstNullSpace, afMatrix, afVector, 3, 3);
    while (lstNullSpace.GetSize())
    {
        delete[] lstNullSpace[lstNullSpace.GetSize() - 1];
        lstNullSpace.m_nCount--;
    }
    if (!bSolved)
    {
        vResult = Vector(1.0f, 1.0f, 1.0f) / 3.0f;
    }

    if (bClamp)
    {
        while (true)
        {
            int i;
            int nSmallest = 0;

            for (i = 1; i < 3; i++)
            {
                if (pResult[i] < pResult[nSmallest])
                {
                    nSmallest = i;
                }
            }
            if (pResult[nSmallest] >= 0.0f)
            {
                break;
            }

            int nPositive = 0;
            int nLeast = -1;

            for (i = 0; i < 3; i++)
            {
                if (pResult[i] > 0.0f)
                {
                    nPositive++;
                    if (nLeast == -1 || pResult[i] < pResult[nLeast])
                    {
                        nLeast = i;
                    }
                }
            }

            float fShare = __min(-pResult[nSmallest] / nPositive, pResult[nLeast]);

            for (i = 0; i < 3; i++)
            {
                if (pResult[i] > 0.0f)
                {
                    pResult[i] -= fShare;
                }
            }
            pResult[nSmallest] += nPositive * fShare;
        }
    }
    return vResult;
}

// PC 0x005C35A0
Vector PutPointInsideTriangle(const Vector& vPoint, const Vector* pTriangle,
                              const Vector& vNormal)
{
    Vector avEdges[3];
    float pfSides[3];

    avEdges[0] = pTriangle[1] - pTriangle[0];
    avEdges[1] = pTriangle[2] - pTriangle[1];
    avEdges[2] = pTriangle[0] - pTriangle[2];

    pfSides[0] = cross(avEdges[0], vPoint - pTriangle[0]) * vNormal;
    pfSides[1] = cross(avEdges[1], vPoint - pTriangle[1]) * vNormal;
    pfSides[2] = cross(avEdges[2], vPoint - pTriangle[2]) * vNormal;

    if (pfSides[0] >= 0.0f && pfSides[1] >= 0.0f && pfSides[2] >= 0.0f)
    {
        return vPoint;
    }
    int nEdge = 0;
    for (int i = 1; i < 3; i++)
    {
        if (pfSides[i] < pfSides[nEdge])
        {
            nEdge = i;
        }
    }

    float fLength = avEdges[nEdge] * avEdges[nEdge];
    Vector vOutward = cross(vNormal, avEdges[nEdge]);
    float fDistance = vOutward * vPoint;
    Vector vResult = vPoint - vOutward * fDistance / fLength;

    Vector vAlong = vResult - pTriangle[nEdge];
    float fPosition = vAlong * vAlong;

    if (fPosition < 0.0f)
    {
        return pTriangle[nEdge];
    }
    if (fPosition > fLength)
    {
        return pTriangle[(nEdge + 1) % 3];
    }
    return vResult;
}
// PC 0x005C39A0
float radiandifference(const Vector& vFirst, const Vector& vSecond,
                       bool* pbDegenerate, float fEpsilon)
{
    float fFirst = magnitude(vFirst);
    float fSecond;
    if (fFirst <= fEpsilon)
    {
        if (pbDegenerate != NULL)
        {
            *pbDegenerate = true;
        }
        return 0.0f;
    }
    fSecond = magnitude(vSecond);
    if (fSecond <= fEpsilon)
    {
        if (pbDegenerate != NULL)
        {
            *pbDegenerate = true;
        }
        return 0.0f;
    }
    if (pbDegenerate != 0)
    {
        *pbDegenerate = false;
    }
    float fCosine = (vSecond * vFirst) / (fFirst * fSecond);
    return (float)acos(fCosine < -1.0f ? -1.0f : fCosine > 1.0f ? 1.0f : fCosine);
}
// PC 0x005C3A90
float radiandifference_fast(const Vector& vFirst, const Vector& vSecond)
{
    float fFirst = fastmag(vFirst);
    if (fFirst == 0.0f)
    {
        return 0.0f;
    }
    float fSecond = fastmag(vSecond);
    if (fSecond == 0.0f)
    {
        return 0.0f;
    }
    float fCosine = (vFirst * vSecond) / (fFirst * fSecond);
    return (float)acos(fCosine < -1.0f ? -1.0f : fCosine > 1.0f ? 1.0f : fCosine);
}

// The roots of fC0 + fC1 x + fC2 x^2 + x^3, each made better by Newton's method
void SolveCubic(float fC0, float fC1, float fC2, float* pReal, float* pImaginary, int* pnRoots)
{
    float fP = fC1 - fC2 * fC2 / 3.0f;
    float fQ = fC1 * fC2 / 3.0f - fC0 - 2.0f * fC2 * fC2 * fC2 / 27.0f;
    float fP3 = fP * fP * fP;
    float fDiscriminant = fP3 / 27.0f + fQ * fQ * 0.25f;

    if (fDiscriminant < 0.0f)
    {
        if (pnRoots)
        {
            *pnRoots = 3;
        }
        float fRadius = sqrtf(fP3 / -27.0f);
        float fCosine = fQ / (2.0f * fRadius);
        if (fCosine < -1.0f)
        {
            fCosine = -1.0f;
        }
        else if (fCosine > 1.0f)
        {
            fCosine = 1.0f;
        }
        float fAngle = acosf(fCosine);
        fRadius = 2.0f * sqrtf(-fP / 3.0f);
        pReal[0] = fRadius * cosf(fAngle / 3.0f);
        pImaginary[0] = 0.0f;
        pReal[1] = fRadius * cosf(fAngle / 3.0f + 2.0f * PI / 3.0f);
        pImaginary[1] = 0.0f;
        pReal[2] = fRadius * cosf(fAngle / 3.0f + 4.0f * PI / 3.0f);
        pImaginary[2] = 0.0f;

        float fShift = -fC2 / 3.0f;
        pReal[0] += fShift;
        pReal[1] += fShift;
        pReal[2] += fShift;
        for (int i = 0; i < 3; i++)
        {
            float fRoot = pReal[i];
            float fValue = ((fRoot + fC2) * fRoot + fC1) * fRoot + fC0;
            float fOldRoot;
            float fOldValue;
            do
            {
                fOldRoot = fRoot;
                fOldValue = fValue;
                float fSlope = (3.0f * fRoot + 2.0f * fC2) * fRoot + fC1;
                if (fSlope == 0.0f)
                {
                    break;
                }
                fRoot -= fValue / fSlope;
                fValue = ((fRoot + fC2) * fRoot + fC1) * fRoot + fC0;
            } while (fabsf(fValue) < 0.5f * fabsf(fOldValue));
            pReal[i] = fabsf(fValue) < fabsf(fOldValue) ? fRoot : fOldRoot;
        }
        return;
    }

    if (pnRoots)
    {
        *pnRoots = 3;
    }
    float fHalf = fQ * 0.5f;
    float fSquareRoot = sqrtf(fDiscriminant);
    float fFirst = fHalf + fSquareRoot;
    float fSecond = fHalf - fSquareRoot;
    fFirst = fFirst >= 0.0f ? powf(fFirst, 1.0f / 3.0f) : -powf(-fFirst, 1.0f / 3.0f);
    fSecond = fSecond < 0.0f ? -powf(-fSecond, 1.0f / 3.0f) : powf(fSecond, 1.0f / 3.0f);

    float fSum = fFirst + fSecond;
    float fThird = fC2 / 3.0f;
    float fStart = fSum - fThird;
    float fRoot = fStart;
    float fValue = ((fRoot + fC2) * fRoot + fC1) * fRoot + fC0;
    float fOldRoot;
    float fOldValue;
    do
    {
        fOldRoot = fRoot;
        fOldValue = fValue;
        float fSlope = (3.0f * fRoot + 2.0f * fC2) * fRoot + fC1;
        if (fSlope == 0.0f)
        {
            break;
        }
        fRoot -= fValue / fSlope;
        fValue = ((fRoot + fC2) * fRoot + fC1) * fRoot + fC0;
    } while (fabsf(fValue) < 0.5f * fabsf(fOldValue));
    fRoot = fabsf(fValue) < fabsf(fOldValue) ? fRoot : fOldRoot;

    // The pair of complex roots
    float fReal;
    float fImaginary;
    float fSquare = fP + (fThird + fRoot) * (fThird + fRoot) * 0.75f;
    if (fSquare >= 0.0f)
    {
        fReal = (fC2 + fRoot) * -0.5f;
        fImaginary = sqrtf(fSquare);
    }
    else
    {
        fRoot = fStart;
        fReal = fSum * -0.5f - fThird;
        fImaginary = (fFirst - fSecond) * 0.8660254f;
    }
    pReal[0] = fRoot;
    pImaginary[0] = 0.0f;
    pReal[1] = fReal;
    pImaginary[1] = fImaginary;
    pReal[2] = fReal;
    pImaginary[2] = -fImaginary;
    if ((pReal[0] > 0.0f) == (fC0 > 0.0f))
    {
        pReal[0] = -fC0 / (pReal[1] * pReal[2] - pImaginary[1] * pImaginary[2]);
    }
}

void EvalCubic(float fC0, float fC1, float fC2, float fReal, float fImaginary, float* pReal,
               float* pImaginary)
{
    if (fImaginary == 0.0f)
    {
        float fSquare = fReal * fReal;
        *pReal = fC0 + fC1 * fReal + fSquare * fC2 + fSquare * fReal;
        *pImaginary = 0.0f;
    }
    else if (fReal == 0.0f)
    {
        float fSquare = fImaginary * fImaginary;
        *pReal = fC0 - fSquare * fC2;
        *pImaginary = fC1 * fImaginary - fSquare * fImaginary;
    }
    else
    {
        float fSquare = fReal * fReal + fImaginary * fImaginary;
        float fCube = sqrtf(fSquare) * fSquare;
        float fAngle = atan2f(fImaginary, fReal);
        fSquare *= fC2;
        *pReal = fC0 + fReal * fC1 + cosf(2.0f * fAngle) * fSquare + cosf(3.0f * fAngle) * fCube;
        *pImaginary = fC1 * fImaginary + fSquare * sinf(2.0f * fAngle) + fCube * sinf(3.0f * fAngle);
    }
}

void EvalQuartic(float fC0, float fC1, float fC2, float fC3, float fReal, float fImaginary,
                 float* pReal, float* pImaginary)
{
    if (fImaginary == 0.0f)
    {
        float fSquare = fReal * fReal;
        *pReal = fC0 + fC1 * fReal + fSquare * fC2 + fSquare * fReal * fC3 + fSquare * fSquare;
        *pImaginary = 0.0f;
    }
    else if (fReal == 0.0f)
    {
        float fSquare = fImaginary * fImaginary;
        *pReal = fC0 - fSquare * fC2 + fSquare * fSquare;
        *pImaginary = fC1 * fImaginary - fSquare * fImaginary * fC3;
    }
    else
    {
        float fSquare = fReal * fReal + fImaginary * fImaginary;
        float fFourth = fSquare * fSquare;
        float fCube = sqrtf(fSquare) * fSquare * fC3;
        float fAngle = atan2f(fImaginary, fReal);
        fSquare *= fC2;
        *pReal = fC0 + fReal * fC1 + cosf(2.0f * fAngle) * fSquare + cosf(3.0f * fAngle) * fCube +
                 cosf(4.0f * fAngle) * fFourth;
        *pImaginary = fC1 * fImaginary + fSquare * sinf(2.0f * fAngle) +
                      fCube * sinf(3.0f * fAngle) + fFourth * sinf(4.0f * fAngle);
    }
}

// The roots of fC0 + fC1 x + fC2 x^2 + fC3 x^3 + x^4
void SolveQuartic(float fC0, float fC1, float fC2, float fC3, float* pReal, float* pImaginary,
                  int* pnRoots)
{
    float afExtraReal[3];
    float afExtraImaginary[3];
    float fA = -0.375f * fC3 * fC3 + fC2;
    float fB = 0.125f * fC3 * fC3 * fC3 + (-0.5f * fC2 * fC3 + fC1);
    float fC = -0.01171875f * fC3 * fC3 * fC3 * fC3 + (0.0625f * fC2 * fC3 * fC3 + (-0.25f * fC1 * fC3 + fC0));
    float fLinear = fB * fB * 0.015625f;
    int nRoots = 0;
    int nExtra = 0;
    int i;

    if (fLinear < 0.000001f)
    {
        // A quadratic in the square of x
        float fSquare = fA * fA * 0.25f;
        float fDiscriminant = fSquare - fC;
        float fCenter = fA * -0.5f;
        if (fDiscriminant > 0.0f)
        {
            float afSquare[2];
            float fOffset = sqrtf(fDiscriminant);
            afSquare[0] = fCenter + fOffset;
            afSquare[1] = fCenter - fOffset;
            for (i = 0; i < 2; i++)
            {
                if (afSquare[i] > 0.0f)
                {
                    float fRoot = sqrtf(afSquare[i]);
                    pReal[nRoots] = fRoot;
                    pImaginary[nRoots] = 0.0f;
                    pReal[nRoots + 1] = -fRoot;
                    pImaginary[nRoots + 1] = 0.0f;
                    nRoots += 2;
                }
                else if (afSquare[i] < 0.0f)
                {
                    float fRoot = sqrtf(-afSquare[i]);
                    pReal[nRoots] = 0.0f;
                    pImaginary[nRoots] = fRoot;
                    pReal[nRoots + 1] = 0.0f;
                    pImaginary[nRoots + 1] = -fRoot;
                    nRoots += 2;
                }
                else
                {
                    pReal[nRoots] = 0.0f;
                    pImaginary[nRoots] = 0.0f;
                    afExtraReal[nExtra] = pReal[nRoots];
                    afExtraImaginary[nExtra] = 0.0f;
                    nExtra++;
                    nRoots++;
                }
            }
        }
        else if (fDiscriminant < 0.0f)
        {
            float fRadius = sqrtf(sqrtf(fSquare - fDiscriminant));
            float fAngle = atan2f(sqrtf(-fDiscriminant), fCenter);
            pReal[0] = fRadius * cosf(0.5f * fAngle);
            pImaginary[0] = fRadius * sinf(0.5f * fAngle);
            pReal[1] = fRadius * cosf(-0.5f * fAngle);
            pImaginary[1] = fRadius * sinf(-0.5f * fAngle);
            pReal[2] = fRadius * cosf(PI - 0.5f * fAngle);
            pImaginary[2] = fRadius * sinf(PI - 0.5f * fAngle);
            pReal[3] = fRadius * cosf(0.5f * fAngle + PI);
            pImaginary[3] = fRadius * sinf(0.5f * fAngle + PI);
            nRoots = 4;
        }
        else
        {
            if (fCenter > 0.0f)
            {
                float fRoot = sqrtf(fCenter);
                pReal[0] = fRoot;
                pImaginary[0] = 0.0f;
                pReal[1] = -fRoot;
                pImaginary[1] = 0.0f;
                nRoots = 2;
            }
            else if (fCenter < 0.0f)
            {
                float fRoot = sqrtf(-fCenter);
                pReal[0] = 0.0f;
                pImaginary[0] = fRoot;
                pReal[1] = 0.0f;
                pImaginary[1] = -fRoot;
                nRoots = 2;
            }
            else
            {
                pReal[0] = 0.0f;
                pImaginary[0] = 0.0f;
                nRoots = 1;
            }
            for (i = nRoots; i < 4; i++)
            {
                afExtraReal[i - nRoots] = pReal[0];
                afExtraImaginary[i - nRoots] = pImaginary[nRoots - 1];
            }
        }
    }
    else if (fC == 0.0f)
    {
        // One root is zero
        float afReal[3];
        float afImaginary[3];
        int nCubic;
        pReal[0] = 0.0f;
        pImaginary[0] = 0.0f;
        nRoots = 1;
        SolveCubic(fB, fA, 0.0f, afReal, afImaginary, &nCubic);
        for (i = 0; i < nCubic; i++)
        {
            pReal[nRoots] = afReal[i];
            pImaginary[nRoots] = afImaginary[i];
            nRoots++;
        }
        for (; i < 3; i++)
        {
            afExtraReal[nExtra] = afReal[i];
            afExtraImaginary[nExtra] = afImaginary[i];
            nExtra++;
        }
    }
    else
    {
        // The roots of the cubic resolvent, and the square root of each
        float afReal[3];
        float afImaginary[3];
        float afRadius[3];
        float afAngle[3];
        SolveCubic(-fLinear, (-4.0f * fC + fA * fA) * 0.0625f, 0.5f * fA, afReal, afImaginary, NULL);
        for (i = 0; i < 3; i++)
        {
            afRadius[i] = sqrtf(afReal[i] * afReal[i] + afImaginary[i] * afImaginary[i]);
            afAngle[i] = atan2f(afImaginary[i], afReal[i]);
        }
        afAngle[0] *= 0.5f;
        afAngle[1] *= 0.5f;
        afAngle[2] *= 0.5f;

        // The three angles together have to give the sign of the linear part
        float fDifference = (fB > 0.0f ? PI : TWO_PI) - (afAngle[0] + afAngle[1] + afAngle[2]);
        fDifference -= (int)(fDifference / TWO_PI) * TWO_PI;
        if (fabsf(fDifference) > HALF_PI)
        {
            afAngle[2] += PI;
        }
        for (i = 0; i < 3; i++)
        {
            afRadius[i] = sqrtf(afRadius[i]);
            afReal[i] = afRadius[i] * cosf(afAngle[i]);
            afImaginary[i] = afRadius[i] * sinf(afAngle[i]);
        }
        pReal[0] = afReal[0] + afReal[1] + afReal[2];
        pImaginary[0] = afImaginary[0] + afImaginary[1] + afImaginary[2];
        pReal[1] = afReal[0] - afReal[1] - afReal[2];
        pImaginary[1] = afImaginary[0] - afImaginary[1] - afImaginary[2];
        pReal[2] = afReal[1] - afReal[0] - afReal[2];
        pImaginary[2] = afImaginary[1] - afImaginary[0] - afImaginary[2];
        pReal[3] = -afReal[0] - afReal[1] + afReal[2];
        pImaginary[3] = -afImaginary[0] - afImaginary[1] + afImaginary[2];
        nRoots = 4;
    }

    float fShift = 0.25f * fC3;
    for (i = 0; i < nRoots; i++)
    {
        pReal[i] -= fShift;
    }

    // Each root made better
    for (i = 0; i < nRoots; i++)
    {
        float fX = pReal[i];
        float fY = pImaginary[i];
        if (fabsf(fY) < 0.000001f)
        {
            float fSquare = fX * fX;
            float fCube = fX * fSquare;
            float fValue = fCube * fC3 + (fSquare * fC2 + (fX * fC1 + fC0)) + fSquare * fSquare;
            float fSlope = 4.0f * fCube + (2.0f * fC2 * fX + fC1 + 3.0f * fC3 * fSquare);
            float fOldX = fX + (fSlope == 0.0f ? 0.001f : fValue / fSlope);
            float fOldSlope = 4.0f * (fOldX * fOldX * fOldX) + (3.0f * fC3 * (fOldX * fOldX) + (2.0f * fC2 * fOldX + fC1));
            while (fX != fOldX)
            {
                float fNewX;
                float fOldValue = fValue;
                float fCurve = (fSlope - fOldSlope) / (2.0f * (fX - fOldX));
                float fSlopeSquare = fSlope * fSlope;
                if (fabsf(fValue * fCurve) < 0.005f * fSlopeSquare)
                {
                    fNewX = fX - fValue / fSlope - fValue * fValue * fCurve / (fSlopeSquare * fSlope);
                }
                else if (fValue == 0.0f)
                {
                    break;
                }
                else
                {
                    float fDiscriminant = -4.0f * fValue * fCurve + fSlopeSquare;
                    if (fDiscriminant >= 0.0f)
                    {
                        if (fSlope >= 0.0f)
                        {
                            fNewX = (sqrtf(fDiscriminant) - fSlope) / (2.0f * fValue) + fX;
                        }
                        else
                        {
                            fNewX = (-fSlope - sqrtf(fDiscriminant)) / (2.0f * fValue) + fX;
                        }
                    }
                    else
                    {
                        fNewX = fX - fValue / fSlope;
                    }
                }
                fOldX = fX;
                fOldSlope = fSlope;
                fX = fNewX;
                fSquare = fX * fX;
                fCube = fX * fSquare;
                fValue = fCube * fC3 + (fSquare * fC2 + (fX * fC1 + fC0)) + fSquare * fSquare;
                if (fabsf(fValue) >= 0.5f * fabsf(fOldValue))
                {
                    if (fabsf(fValue) > fabsf(fOldValue))
                    {
                        fX = fOldX;
                    }
                    break;
                }
                fSlope = 4.0f * fCube + (fSquare * (3.0f * fC3) + (2.0f * fC2 * fX + fC1));
            }
            pReal[i] = fX;
            pImaginary[i] = 0.0f;
        }
        else
        {
            float fSquareX = fX * fX - fY * fY;
            float fSquareY = 2.0f * (fY * fX);
            float fCubeX = fX * fSquareX - fY * fSquareY;
            float fCubeY = fX * fSquareY + fY * fSquareX;
            float fValueX = fCubeX * fC3 + (fSquareX * fC2 + (fX * fC1 + fC0)) + (fX * fCubeX - fY * fCubeY);
            float fValueY = fCubeY * fC3 + (fSquareY * fC2 + fY * fC1) + (fX * fCubeY + fY * fCubeX);
            float fError = fValueY * fValueY + fValueX * fValueX;
            float fOldX;
            float fOldY;
            float fOldError;
            do
            {
                fOldX = fX;
                fOldY = fY;
                fOldError = fError;
                float fSlopeY = 4.0f * fCubeY + (fSquareY * (3.0f * fC3) + 2.0f * fC2 * fY);
                float fSlopeX = 4.0f * fCubeX + (fSquareX * (3.0f * fC3) + (2.0f * fC2 * fX + fC1));
                float fSlope = fSlopeY * fSlopeY + fSlopeX * fSlopeX;
                if (fSlope == 0.0f)
                {
                    break;
                }
                fX = fOldX - (fValueY * fSlopeY + fValueX * fSlopeX) / fSlope;
                fY = (fValueX * fSlopeY - fValueY * fSlopeX) / fSlope + fOldY;
                fSquareX = fX * fX - fY * fY;
                fSquareY = 2.0f * (fX * fY);
                fCubeX = fX * fSquareX - fY * fSquareY;
                fCubeY = fX * fSquareY + fY * fSquareX;
                fValueX = fCubeX * fC3 + (fSquareX * fC2 + (fX * fC1 + fC0)) + (fX * fCubeX - fY * fCubeY);
                fValueY = fCubeY * fC3 + (fSquareY * fC2 + fY * fC1) + (fX * fCubeY + fY * fCubeX);
                fError = fValueY * fValueY + fValueX * fValueX;
            } while (0.25f * fOldError > fError);
            if (fError < fOldError)
            {
                pReal[i] = fX;
                pImaginary[i] = fY;
            }
            else
            {
                pReal[i] = fOldX;
                pImaginary[i] = fOldY;
            }
        }
    }

    // The roots that stand more than once
    for (i = 0; i < 4 - nRoots; i++)
    {
        pReal[nRoots + i] = afExtraReal[i];
        pImaginary[nRoots + i] = afExtraImaginary[i];
    }
    if (pnRoots)
    {
        *pnRoots = nRoots;
    }
}

// The real roots of fC0 + fC1 x + fC2 x^2
void RealSolveQuadratic(float fC0, float fC1, float fC2, float* pRoots, int* pnRoots)
{
    float fSquare = fC1 * fC1;
    float fDiscriminant = -4.0f * fC0 * fC2 + fSquare;
    if (fDiscriminant >= 0.0f)
    {
        if (fabsf(fC2) * (fC0 * fC0) >= 0.000001f * fSquare)
        {
            if (fSquare >= fC2 * fC2 * (fC0 * fC0 * 0.000064f))
            {
                if (fDiscriminant >= 0.0000005f * fC1)
                {
                    float fSquareRoot = sqrtf(fDiscriminant);
                    pRoots[0] = (fSquareRoot - fC1) / (2.0f * fC2);
                    pRoots[1] = (-fC1 - fSquareRoot) / (2.0f * fC2);
                    *pnRoots = 2;
                }
                else
                {
                    pRoots[0] = fC1 / (-2.0f * fC2);
                    *pnRoots = 1;
                }
            }
            else
            {
                // Nearly without a linear part
                float fOffset = (fSquare / (-8.0f * fC0 * fC2) + 1.0f) * sqrtf(-fC0 / fC2);
                float fCenter = fC1 / (-2.0f * fC2);
                pRoots[0] = fCenter + fOffset;
                pRoots[1] = fCenter - fOffset;
                *pnRoots = 2;
            }
        }
        else if (fC1 == 0.0f)
        {
            *pnRoots = 0;
        }
        else if (fC2 == 0.0f)
        {
            pRoots[0] = -fC2 / fC1;
            *pnRoots = 1;
        }
        else
        {
            // Nearly a line
            pRoots[0] = -fC0 / fC1;
            pRoots[1] = -fC1 / fC2 - pRoots[0];
            *pnRoots = 2;
        }
    }
    else
    {
        *pnRoots = 0;
    }
}
// PC 0x005C3BA0
bool IsNan(float fValue)
{
    return !(fValue <= 0.0f) && !(fValue > 0.0f);
}
// PC 0x005C3BD0
bool IsNan(const Vector& vector)
{
    return IsNan(vector.m_fX) || IsNan(vector.m_fY) || IsNan(vector.m_fZ);
}

// PC 0x005C5910
float RollWithRespectTo(Quaternion& qFirst, Quaternion& qSecond, Vector& vAxis)
{
    Quaternion qRotation = RotationArc(qFirst * vAxis, qSecond * vAxis) * qFirst;
    Vector vRight = Orth(vAxis);
    Vector vUp = cross(normalize(vAxis), vRight);
    Vector vRolled = -qSecond * (qRotation * vRight);

    float fAngle = (float)atan2(vUp * vRolled, vRight * vRolled);
    return fAngle * RAD_TO_DEG;
}

Vector FastRotation(const Vector& vPoint, const Vector& vAxis, float fAngle)
{
    float fSine = sinf(fAngle);
    float fCosine = cosf(fAngle);
    float fRest = 1.0f - fCosine;
    float fXY = fRest * vAxis.m_fX * vAxis.m_fY;
    float fXZ = fRest * vAxis.m_fX * vAxis.m_fZ;
    float fYZ = fRest * vAxis.m_fY * vAxis.m_fZ;
    float fX = fSine * vAxis.m_fX;
    float fY = fSine * vAxis.m_fY;
    float fZ = fSine * vAxis.m_fZ;
    return Vector(
        ((vAxis.m_fX * vAxis.m_fX - 1.0f) * fRest + 1.0f) * vPoint.m_fX + (fXY - fZ) * vPoint.m_fY + (fXZ + fY) * vPoint.m_fZ,
        (fZ + fXY) * vPoint.m_fX + ((vAxis.m_fY * vAxis.m_fY - 1.0f) * fRest + 1.0f) * vPoint.m_fY + (fYZ - fX) * vPoint.m_fZ,
        (fXZ - fY) * vPoint.m_fX + (fX + fYZ) * vPoint.m_fY + ((vAxis.m_fZ * vAxis.m_fZ - 1.0f) * fRest + 1.0f) * vPoint.m_fZ);
}

// PC 0x005C3C40
Vector RobustRotation(const Vector& vPoint, const Vector& vAxis, float fAngle)
{
    float fMagnitude = magnitude(vAxis);
    Vector vNormal = vAxis / fMagnitude;
    Vector vCross = cross(vNormal, vPoint);
    if (magnitude(vCross) <= 1e-6)
    {
        return vPoint;
    }
    Vector vPerpendicular = cross(vCross, vNormal);
    return vNormal * (vNormal * vPoint) + vPerpendicular * (float)cos(fAngle) + vCross * (float)sin(fAngle);
}
// PC 0x005C3DF0
int IsCounterClockwise(const Vector& vFirst, const Vector& vSecond,
                       const Vector& vThird, const Vector& vNormal)
{
    float fDot = cross(vSecond - vFirst, vThird - vFirst) * vNormal;
    if (fDot > 0.0f)
    {
        return 1;
    }
    if (fDot < 0.0f)
    {
        return -1;
    }
    return 0;
}

// The polynomial of nCount coefficients through the points (pX, pY); pWork holds nCount values or is NULL
void SolveVandermonde(float* pCoefficients, float* pX, float* pY, int nCount, float* pWork)
{
    if (nCount <= 0)
    {
        return;
    }
    if (nCount == 1)
    {
        pCoefficients[0] = pY[0];
        return;
    }
    float* pAllocated = NULL;
    if (pWork == NULL)
    {
        pAllocated = new float[nCount];
        pWork = pAllocated;
    }

    // The product of (x - pX[i])
    int i;
    int j;
    pWork[0] = -pX[0];
    for (i = 1; i < nCount; i++)
    {
        float fRoot = -pX[i];
        pWork[i] = pWork[i - 1] + fRoot;
        for (j = i - 1; j >= 1; j--)
        {
            pWork[j] = fRoot * pWork[j] + pWork[j - 1];
        }
        pWork[0] = fRoot * pWork[0] + 0.0f;
    }

    memset(pCoefficients, 0, nCount * sizeof(float));
    for (i = 0; i < nCount; i++)
    {
        float fSlope = (float)nCount;
        for (j = nCount - 1; j >= 1; j--)
        {
            fSlope = (float)j * pWork[j] + fSlope * pX[i];
        }
        float fScale = pY[i] / fSlope;
        float fTerm = 1.0f;
        for (j = nCount - 1; j >= 0; j--)
        {
            pCoefficients[j] += fScale * fTerm;
            fTerm = fTerm * pX[i] + pWork[j];
        }
    }
    delete[] pAllocated;
}

// PC 0x005C7230
void AddGroup(const List<int>& lstGroup, List<Vector> lstPoints, float fTolerance,
              List<Vector>& lstResult, List<int>& lstMap)
{
    int i;
    int j;
    float fToleranceSquared = fTolerance * fTolerance;
    int nCount = lstGroup.GetSize();
    List<int> lstLabels;

    lstLabels.SetSize(nCount);
    for (i = 0; i < nCount; i++)
    {
        lstLabels[i] = i;
    }

    List<int> lstNear;

    for (i = 0; i < nCount; i++)
    {
        const Vector& vPoint = lstPoints[lstGroup[i]];

        lstNear.m_nCount = 0;
        for (j = 0; j < i; j++)
        {
            Vector vDifference;

            vDifference = vPoint - lstPoints[lstGroup[j]];
            if (magnitudesqr(vDifference) < fToleranceSquared)
            {
                lstNear.Add(lstLabels[j]);
            }
        }
        for (j = 0; j < i; j++)
        {
            if (lstNear.Contains(lstLabels[j]))
            {
                lstLabels[j] = lstLabels[i];
            }
        }
    }

    List<bool> lstDone;

    lstDone.SetSize(nCount);
    for (i = 0; i < nCount; i++)
    {
        lstDone[i] = false;
    }
    for (i = 0; i < nCount; i++)
    {
        if (!lstDone[i])
        {
            int nLabel = lstLabels[i];
            int nIndex = lstResult.GetSize();
            int nMembers = 0;
            Vector vSum(0.0f, 0.0f, 0.0f);

            for (j = i; j < nCount; j++)
            {
                if (lstLabels[j] == nLabel)
                {
                    lstDone[j] = true;
                    vSum += lstPoints[lstGroup[j]];
                    nMembers++;
                    lstMap[j] = nIndex;
                }
            }
            vSum /= (float)nMembers;
            lstResult.Add(vSum);
        }
    }
}
// PC 0x005C75F0
void RemoveDuplicatePoints(const List<Vector>& lstPoints, float fTolerance,
                           List<Vector>& lstResult, List<int>& lstMap)
{
    lstMap.SetSize(lstPoints.GetSize());
    lstResult.EnsureCapacity(lstPoints.GetSize());
    lstResult.m_nCount = 0;

    List<int> lstGroup;

    lstGroup.SetSize(lstPoints.GetSize());
    for (int i = 0; i < lstPoints.GetSize(); i++)
    {
        lstGroup[i] = i;
    }
    AddGroup(lstGroup, lstPoints, fTolerance, lstResult, lstMap);
}

static float interpolateLinear(float fStart, float fEnd, float fPosition)
{
    return fStart * (1.0f - fPosition) + fEnd * fPosition;
}
Vector planeproject(const Vector& vNormal, float fDistance,
                    const Vector& vPoint)
{
    return vPoint -
           vNormal * (vPoint.m_fX * vNormal.m_fX + vPoint.m_fY * vNormal.m_fY +
                      vPoint.m_fZ * vNormal.m_fZ + fDistance);
}
int IntersectCircle2d(const Vector& vCenter, float fRadius,
                      const Vector& vStart, const Vector& vEnd, Vector& vHit1,
                      Vector& vHit2, bool bSegment)
{
    Vector vDelta = vEnd - vStart;
    Vector vOffset = vStart - vCenter;
    float fA = vDelta * vDelta;
    float fB = 2.0f * (vOffset * vDelta);
    float fC = vOffset * vOffset - fRadius * fRadius;
    float fDiscriminant = fB * fB - 4.0f * fA * fC;

    if (fDiscriminant == 0.0f)
    {
        float fT = -fB / (2.0f * fA);
        if (fT >= 0.0f && fT <= 1.0f)
        {
            vHit1 = vStart + fT * vDelta;
            return 1;
        }
    }
    else if (fDiscriminant > 0.0f)
    {
        int nHits = 2;
        float fRoot = (float)sqrt(fDiscriminant);
        float fT = (-fB + fRoot) / (2.0f * fA);
        if (fT >= 0.0f && fT <= 1.0f)
        {
            vHit1 = vStart + fT * vDelta;
        }
        else
        {
            nHits = 1;
        }
        fT = (-fB - fRoot) / (2.0f * fA);
        if (fT >= 0.0f && fT <= 1.0f)
        {
            if (nHits == 2)
            {
                vHit2 = vStart + vDelta * fT;
            }
            else
            {
                vHit1 = vStart + vDelta * fT;
            }
        }
        else
        {
            nHits--;
        }
        return nHits;
    }
    return 0;
}

float DistanceBetweenLines(const Vector& vFirstPoint, const Vector& vFirstDirection,
                           const Vector& vSecondPoint, const Vector& vSecondDirection,
                           Vector* pvFirstClosest, Vector* pvSecondClosest)
{
    static Vector cp;
    cp = cross(vFirstDirection, vSecondDirection);
    cp.Normalize();

    float fSignedDistance = -(cp * vFirstPoint) - -(cp * vSecondPoint);
    float fDistance = fSignedDistance < 0.0f ? -fSignedDistance : fSignedDistance;

    if (pvFirstClosest != 0)
    {
        Vector vNormal = normalize(cross(vSecondDirection, cp));
        float fPlaneDistance = -(vNormal * vSecondPoint);
        *pvFirstClosest = planelineintersection(vNormal, fPlaneDistance,
                                               vFirstPoint, vFirstPoint + vFirstDirection);
    }
    if (pvSecondClosest != 0)
    {
        Vector vNormal = normalize(cross(vFirstDirection, cp));
        float fPlaneDistance = -(vNormal * vFirstPoint);
        *pvSecondClosest = planelineintersection(vNormal, fPlaneDistance,
                                                vSecondPoint, vSecondPoint + vSecondDirection);
    }
    return fDistance;
}

#ifdef _XBOX
int logbase2(unsigned int nValue)  // Xbox 0x00278AE0
{
    int nLog = 0;
    for (int i = 0; i < 5; i++)
    {
        if (nValue & topMask[i])
        {
            nValue &= topMask[i];
            nLog += 16 >> i;
        }
    }
    return nLog;
}
#endif
// Dead code: not in the PC executable
float clampf(float fValue)
{
    if (fValue < 0.0f)
    {
        return 0.0f;
    }
    if (fValue > 1.0f)
    {
        return 1.0f;
    }
    return fValue;
}
// Dead code: not in the PC executable
int argmin(float* pValues, int nValues)
{
    int nMinimum = 0;
    for (int i = 1; i < nValues; i++)
    {
        if (pValues[i] < pValues[nMinimum])
        {
            nMinimum = i;
        }
    }
    return nMinimum;
}
// Dead code: not in the PC executable
float norm(const Matrix& matrix)
{
    return SEGMENT_MAX(norm(matrix.m_vFirst),
                       SEGMENT_MAX(norm(matrix.m_vSecond), norm(matrix.m_vThird)));
}
// Dead code: not in the PC executable
Matrix operator*(const Matrix& left, const Matrix& right)
{
    return Matrix(left * right.m_vFirst, left * right.m_vSecond, left * right.m_vThird);
}
// Dead code: not in the PC executable
float* Augment(const Matrix& matrix)
{
    static float a[16];
    for (int i = 0; i < 16; i++)
    {
        a[i] = 0.0f;
    }
    a[15] = 1.0f;
    a[0] = matrix.m_vFirst.m_fX;
    a[4] = matrix.m_vFirst.m_fY;
    a[8] = matrix.m_vFirst.m_fZ;
    a[1] = matrix.m_vSecond.m_fX;
    a[5] = matrix.m_vSecond.m_fY;
    a[9] = matrix.m_vSecond.m_fZ;
    a[2] = matrix.m_vThird.m_fX;
    a[6] = matrix.m_vThird.m_fY;
    a[10] = matrix.m_vThird.m_fZ;
    return a;
}
// Dead code: not in the PC executable
float Determinant(Matrix matrix)
{
    return matrix.m_vFirst.m_fX * matrix.m_vSecond.m_fY * matrix.m_vThird.m_fZ +
           matrix.m_vSecond.m_fX * matrix.m_vThird.m_fY * matrix.m_vFirst.m_fZ +
           matrix.m_vThird.m_fX * matrix.m_vFirst.m_fY * matrix.m_vSecond.m_fZ -
           matrix.m_vFirst.m_fX * matrix.m_vThird.m_fY * matrix.m_vSecond.m_fZ -
           matrix.m_vSecond.m_fX * matrix.m_vFirst.m_fY * matrix.m_vThird.m_fZ -
           matrix.m_vThird.m_fX * matrix.m_vSecond.m_fY * matrix.m_vFirst.m_fZ;
}
// Dead code: not in the PC executable
Matrix Inverse(Matrix matrix)
{
    static Matrix b;
    float fDeterminant = Determinant(matrix);
    float (*aafMatrix)[3] = (float (*)[3])&matrix;
    float (*aafInverse)[3] = (float (*)[3])&b;
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            aafInverse[j][i] = (aafMatrix[(i + 1) % 3][(j + 1) % 3] * aafMatrix[(i + 2) % 3][(j + 2) % 3] -
                                aafMatrix[(i + 1) % 3][(j + 2) % 3] * aafMatrix[(i + 2) % 3][(j + 1) % 3]) /
                               fDeterminant;
        }
    }
    return b;
}
// Dead code: not in the PC executable
Matrix inverse2(Matrix matrix)
{
    matrix.m_vThird = Vector(0.0f, 0.0f, 1.0f);
    matrix.m_vSecond.m_fZ = 0.0f;
    matrix.m_vFirst.m_fZ = 0.0f;
    float fDeterminant = Determinant(matrix);
    float fTemp = matrix.m_vFirst.m_fX;
    matrix.m_vFirst.m_fX = matrix.m_vSecond.m_fY;
    matrix.m_vSecond.m_fY = fTemp;
    matrix.m_vFirst.m_fY = -matrix.m_vFirst.m_fY;
    matrix.m_vSecond.m_fX = -matrix.m_vSecond.m_fX;
    float fInverse = 1.0f / fDeterminant;
    matrix.m_vFirst = matrix.m_vFirst * fInverse;
    matrix.m_vSecond = matrix.m_vSecond * fInverse;
    return matrix;
}
// Dead code: not in the PC executable
Vector operator*(const Vector& vector, const Quaternion& quaternion)
{
    return Vector();
}
// Dead code: not in the PC executable
Quaternion Matrix::getquaternion() const
{
    Quaternion quaternion;
    Vector vFirst = m_vFirst;
    Vector vSecond = m_vSecond;
    Vector vThird = m_vThird;
    int anNext[3] = {1, 2, 0};
    float aafMatrix[3][3];

    for (int i = 0; i < 3; i++)
    {
        aafMatrix[0][i] = (&vFirst.m_fX)[i];
        aafMatrix[1][i] = (&vSecond.m_fX)[i];
        aafMatrix[2][i] = (&vThird.m_fX)[i];
    }

    float fTrace = aafMatrix[0][0] + aafMatrix[1][1] + aafMatrix[2][2];
    if (fTrace > 0.0f)
    {
        float fScale = (float)sqrt(fTrace + 1.0);
        quaternion.m_fW = fScale * 0.5f;
        fScale = 0.5f / fScale;
        quaternion.m_fX = (aafMatrix[1][2] - aafMatrix[2][1]) * fScale;
        quaternion.m_fY = (aafMatrix[2][0] - aafMatrix[0][2]) * fScale;
        quaternion.m_fZ = (aafMatrix[0][1] - aafMatrix[1][0]) * fScale;
    }
    else
    {
        float afQuaternion[4];
        int i = 0;
        if (aafMatrix[1][1] > aafMatrix[0][0])
        {
            i = 1;
        }
        if (aafMatrix[2][2] > aafMatrix[i][i])
        {
            i = 2;
        }
        int j = anNext[i];
        int k = anNext[j];

        float fScale = (float)sqrt((aafMatrix[i][i] - (aafMatrix[j][j] + aafMatrix[k][k])) + 1.0);
        afQuaternion[i] = fScale * 0.5f;
        if (fScale != 0.0f)
        {
            fScale = 0.5f / fScale;
        }
        afQuaternion[3] = (aafMatrix[j][k] - aafMatrix[k][j]) * fScale;
        afQuaternion[j] = (aafMatrix[i][j] + aafMatrix[j][i]) * fScale;
        afQuaternion[k] = (aafMatrix[i][k] + aafMatrix[k][i]) * fScale;

        quaternion.m_fX = afQuaternion[0];
        quaternion.m_fY = afQuaternion[1];
        quaternion.m_fZ = afQuaternion[2];
        quaternion.m_fW = afQuaternion[3];
    }

    return quaternion;
}
// Dead code: not in the PC executable
int isnormalized(const Vector& vector)
{
    float fLengthSquared = vector * vector;
    return fLengthSquared >= 0.99 && fLengthSquared <= 1.01;
}
// Dead code: not in the PC executable
int IsPowerOf2(int nValue)
{
    return (nValue & (nValue - 1)) == 0;
}
// Dead code: not in the PC executable
Quaternion VirtualTrackBall(const Vector& vProjectionCenter, const Vector& vRotationCenter,
                            const Vector& vFirstDirection, const Vector& vSecondDirection)
{
    Vector vNormal = vRotationCenter - vProjectionCenter;
    float fFudgeFactor = 1.0f / (magnitude(vNormal) * 0.25f);
    vNormal = normalize(vNormal);
    float fDistance = -(vNormal * vRotationCenter);

    Vector vFirst = planelineintersection(vNormal, fDistance, vProjectionCenter,
                                          vProjectionCenter + vFirstDirection);
    vFirst = vFirst - vRotationCenter;
    vFirst = vFirst * fFudgeFactor;
    float fMagnitude = magnitude(vFirst);
    if (fMagnitude > 1.0f)
    {
        vFirst /= fMagnitude;
    }
    else
    {
        vFirst = vFirst - vNormal * (float)sqrt(1.0f - fMagnitude * fMagnitude);
    }

    Vector vSecond = planelineintersection(vNormal, fDistance, vProjectionCenter,
                                           vProjectionCenter + vSecondDirection);
    vSecond = vSecond - vRotationCenter;
    vSecond = vSecond * fFudgeFactor;
    fMagnitude = magnitude(vSecond);
    if (fMagnitude > 1.0f)
    {
        vSecond /= fMagnitude;
    }
    else
    {
        vSecond = vSecond - vNormal * (float)sqrt(1.0f - fMagnitude * fMagnitude);
    }

    return RotationArc(vFirst, vSecond);
}
// Dead code: not in the PC executable
int FloorLogBase2(unsigned long nValue)
{
    int nLog = 0;
    int nShift = 16;
    for (int i = 0; i < 5; i++)
    {
        if (nValue & topMask[i])
        {
            nValue &= topMask[i];
            nLog += nShift;
        }
        nShift /= 2;
    }
    return nLog;
}
// Dead code: not in the PC executable
int VectorMaxDir(List<Vector>& vectors, Vector vDirection)
{
    int nMaximum = 0;
    for (int i = 0; i < vectors.GetSize(); i++)
    {
        if (vectors[i] * vDirection > vectors[nMaximum] * vDirection)
        {
            nMaximum = i;
        }
    }
    return nMaximum;
}

void Translate(List<Vector>& vectors, Vector vOffset)
{
    for (int i = 0; i < vectors.GetSize(); i++)
    {
        vectors[i] = vectors[i] + vOffset;
    }
}

void Scale(List<Vector>& vectors, float fScale)
{
    for (int i = 0; i < vectors.GetSize(); i++)
    {
        vectors[i] = vectors[i] * fScale;
    }
}

// Dead code: not in the PC executable
float ComputeArea(List<Vector>& vectors)
{
    float fArea = 0.0f;
    for (int i = 0; i < vectors.GetSize(); i++)
    {
        Vector vFirst = vectors[0];
        Vector vSecond = vectors[(i + 1) % vectors.GetSize()];
        Vector vThird = vectors[(i + 2) % vectors.GetSize()];
        fArea += magnitude(cross(vSecond - vFirst, vThird - vSecond)) * 0.5f;
    }
    return fArea;
}
// Dead code: not in the PC executable
int BoxInside(const Vector& vPoint, const Vector& vMinimum, const Vector& vMaximum)
{
    return vPoint.m_fX >= vMinimum.m_fX && vPoint.m_fX <= vMaximum.m_fX &&
           vPoint.m_fY >= vMinimum.m_fY && vPoint.m_fY <= vMaximum.m_fY &&
           vPoint.m_fZ >= vMinimum.m_fZ && vPoint.m_fZ <= vMaximum.m_fZ;
}
// Dead code: not in the PC executable
Vector Orth(const Vector& vFirst, const Vector& vSecond)
{
    Vector vOrth = cross(vFirst, vSecond);
    vOrth = normalize(vOrth);
    return vOrth;
}
// Dead code: not in the PC executable
int bitcount(unsigned char nValue)
{
    int nCount = 0;
    for (int i = 0; i < 8; i++)
    {
        if ((nValue >> i) & 1)
        {
            nCount++;
        }
    }
    return nCount;
}
// Dead code: not in the PC executable
Vector planesegmentintersection(const Vector& vNormal, float fDistance,
                                const Vector& vStart, const Vector& vEnd)
{

    static Vector dif(0.0f, 0.0f, 0.0f);
    dif = vEnd - vStart;
    float fDenominator = dif * vNormal;
    float fProjection = 0.0f;
    if (fDenominator != 0.0f)
    {
        fProjection =
            -(vStart.m_fX * vNormal.m_fX + vStart.m_fY * vNormal.m_fY +
              vStart.m_fZ * vNormal.m_fZ + fDistance) /
            fDenominator;
        if (1.0f < fProjection)
        {
            fProjection = 1.0f;
        }
        else if (0.0f > fProjection)
        {
            fProjection = 0.0f;
        }
    }
    return vStart + dif * fProjection;
}

// PC 0x005C3EB0
void GetRotatedAABB(const Matrix& matrix, const Vector& vMinimum,
                    const Vector& vMaximum, Vector& vNewMinimum,
                    Vector& vNewMaximum)
{
    Vector avBox[2];
    avBox[0] = vMinimum;
    avBox[1] = vMaximum;

    int nFirst = matrix.m_vFirst.GetX() >= 0.0f;
    int nSecond = matrix.m_vSecond.m_fX >= 0.0f;
    int nThird = matrix.m_vThird.GetX() >= 0.0f;
    vNewMaximum.m_fX = avBox[nFirst].m_fX * matrix.m_vFirst.GetX() +
                       avBox[nSecond].m_fY * matrix.m_vSecond.GetX() +
                       avBox[nThird].m_fZ * matrix.m_vThird.GetX();
    vNewMinimum.m_fX = avBox[1 - nFirst].m_fX * matrix.m_vFirst.GetX() +
                       avBox[1 - nSecond].m_fY * matrix.m_vSecond.GetX() +
                       avBox[1 - nThird].m_fZ * matrix.m_vThird.GetX();

    nFirst = matrix.m_vFirst.m_fY >= 0.0f;
    nSecond = matrix.m_vSecond.m_fY >= 0.0f;
    nThird = matrix.m_vThird.m_fY >= 0.0f;
    vNewMaximum.m_fY = avBox[nFirst].m_fX * matrix.m_vFirst.m_fY +
                       avBox[nSecond].m_fY * matrix.m_vSecond.m_fY +
                       avBox[nThird].m_fZ * matrix.m_vThird.m_fY;
    vNewMinimum.m_fY = avBox[1 - nFirst].m_fX * matrix.m_vFirst.m_fY +
                       avBox[1 - nSecond].m_fY * matrix.m_vSecond.m_fY +
                       avBox[1 - nThird].m_fZ * matrix.m_vThird.m_fY;

    nFirst = matrix.m_vFirst.m_fZ >= 0.0f;
    nSecond = matrix.m_vSecond.m_fZ >= 0.0f;
    nThird = matrix.m_vThird.m_fZ >= 0.0f;
    vNewMaximum.m_fZ = avBox[nFirst].m_fX * matrix.m_vFirst.m_fZ +
                       avBox[nSecond].m_fY * matrix.m_vSecond.m_fZ +
                       avBox[nThird].m_fZ * matrix.m_vThird.m_fZ;
    vNewMinimum.m_fZ = avBox[1 - nFirst].m_fX * matrix.m_vFirst.m_fZ +
                       avBox[1 - nSecond].m_fY * matrix.m_vSecond.m_fZ +
                       avBox[1 - nThird].m_fZ * matrix.m_vThird.m_fZ;
}

void GetRotatedAABB(Quaternion& qRotation, const Vector& vMinimum,
                    const Vector& vMaximum, Vector& vNewMinimum,
                    Vector& vNewMaximum)
{
    GetRotatedAABB(qRotation.getmatrix(), vMinimum, vMaximum, vNewMinimum, vNewMaximum);
}
