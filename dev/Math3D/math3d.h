#ifndef MATH3D_H
#define MATH3D_H
#include <math.h>



#define PI 3.1415927f
#define HALF_PI 1.5707964f
#define TWO_PI 6.2831855f
#define DEG_TO_RAD 0.017453292f
#define RAD_TO_DEG 57.29578f
#define DEGREES_TO_RADIANS (3.14159265358979323846 / 180.0)

template <class T> class List;


static inline void roundToInt(int& iResult, float fValue);


inline float AbsoluteValue(float fValue)
{
    return fValue < 0.0f ? -fValue : fValue;
}

class Quaternion;

class Vector
{
public:
    Vector()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
    }
    Vector(float fX, float fY, float fZ)
        : m_fX(fX),
          m_fY(fY),
          m_fZ(fZ)
    {
    }
    int IsZero() const
    {
        return m_fX == 0.0f && m_fY == 0.0f && m_fZ == 0.0f;
    }

    Vector& operator+=(const Vector& other);
    Vector& operator-=(const Vector& other);
    Vector& operator*=(float fScale);
    Vector& operator/=(float fScale);
    void FastNormalize();
    void Normalize();


    Vector operator-() const
    {
        return Vector(-m_fX, -m_fY, -m_fZ);
    }


    float GetX() const { return m_fX; }

    float m_fX;
    float m_fY;
    float m_fZ;
};

inline Vector operator/(const Vector& vector, float fScale)
{
    if (fScale != 0.0f)
    {
        float fReciprocal = 1.0f / fScale;
        return Vector(fReciprocal * vector.m_fX, fReciprocal * vector.m_fY,
                      fReciprocal * vector.m_fZ);
    }
    return vector;
}

class Matrix
{
public:
    Matrix()
        : m_vFirst(1.0f, 0.0f, 0.0f), m_vSecond(0.0f, 1.0f, 0.0f), m_vThird(0.0f, 0.0f, 1.0f)
    {
    }
    Matrix(float fXX, float fXY, float fXZ, float fYX, float fYY, float fYZ, float fZX, float fZY, float fZZ)
        : m_vFirst(fXX, fXY, fXZ), m_vSecond(fYX, fYY, fYZ), m_vThird(fZX, fZY, fZZ)
    {
    }
    Matrix(Vector vFirst, Vector vSecond, Vector vThird)
        : m_vFirst(vFirst), m_vSecond(vSecond), m_vThird(vThird)
    {
    }


    Vector m_vFirst;
    Vector m_vSecond;
    Vector m_vThird;
    Quaternion getquaternion() const;
};

class Quaternion
{
public:
    // PC 0x00412310
    Quaternion()
    {
        m_fX = m_fY = m_fZ = 0.0f;
        m_fW = 1.0f;
    }

    Quaternion(Vector vAxis, float fAngle);
    void operator*=(float fScale);
    Vector xdir() const
    {
        return Vector(1.0f - 2.0f * (m_fY * m_fY + m_fZ * m_fZ),
                      2.0f * (m_fX * m_fY + m_fW * m_fZ),
                      2.0f * (m_fX * m_fZ - m_fW * m_fY));
    }

    Vector ydir() const
    {
        return Vector(2.0f * (m_fX * m_fY - m_fW * m_fZ),
                      1.0f - 2.0f * (m_fX * m_fX + m_fZ * m_fZ),
                      2.0f * (m_fY * m_fZ + m_fX * m_fW));
    }
    Vector zdir() const
    {
        return Vector(2.0f * (m_fX * m_fZ + m_fY * m_fW),
                      2.0f * (m_fZ * m_fY - m_fW * m_fX),
                      1.0f - 2.0f * (m_fX * m_fX + m_fY * m_fY));
    }
    Vector axis() const;
    float angle() const
    {
        return (float)(2.0 * atan2(sqrt(m_fX * m_fX + m_fY * m_fY + m_fZ * m_fZ), m_fW));
    }
    Matrix getmatrix() const;

    Quaternion(float fW, float fX, float fY, float fZ)
        : m_fW(fW),
          m_fX(fX),
          m_fY(fY),
          m_fZ(fZ)
    {
    }

    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;
};


class Vector4
{
public:
    Vector4()
    {
        m_fX = 0.0f;
        m_fY = 0.0f;
        m_fZ = 0.0f;
        m_fW = 1.0f;
    }

    float m_fX;
    float m_fY;
    float m_fZ;
    float m_fW;
};

class Plane
{
public:
    Plane()
        : m_fDistance(0.0f)
    {
    }

    Plane(Vector vNormal, float fDistance)
        : m_vNormal(vNormal),
          m_fDistance(fDistance)
    {
    }

    void Transform(const Vector& vPosition, const Quaternion& qOrientation);

    Vector m_vNormal;
    float m_fDistance;
};

extern Vector xaxis;
extern Vector yaxis;
extern Vector zaxis;

double fastsqrt(double fValue);
float fastmag(const Vector& vector);
float magnitude(const Vector& vector);
float magnitudesqr(const Vector& vector);
Vector fastnormalize(const Vector& vector);
float cross_z(const Vector& vFirst, const Vector& vSecond);
bool IsNan(float fValue);
bool IsNan(const Vector& vector);
float PlaneHeightAtPoint(const Vector& vNormal, const Vector& vOrigin,
                         const Vector& vPoint);
Vector Orth(const Vector& vector);
int SphereIntersect(const Vector& vStart, const Vector& vEnd,
                    const Vector& vCenter, float fRadius);
float DistanceBetweenLines(const Vector& vFirstPoint, const Vector& vFirstDirection,
                           const Vector& vSecondPoint, const Vector& vSecondDirection,
                           Vector* pvFirstClosest, Vector* pvSecondClosest);
Vector cmul(const Vector& left, const Vector& right);
Vector normalize(const Vector& vector);
Quaternion normalize(Quaternion quaternion);
float DegToRad(float fDegrees);
double Round(float fValue, float fRoundTo);
Matrix Transpose(const Matrix& matrix);
Vector operator*(const Matrix& matrix, const Vector& vector);
Quaternion operator-(const Quaternion& quaternion);
Quaternion operator*(const Quaternion& left, const Quaternion& right);
Quaternion operator*(const Quaternion& quaternion, float fScale);
Vector operator*(const Quaternion& quaternion, const Vector& vector);
Quaternion slerp(Quaternion first, const Quaternion& second, float fPosition);
Quaternion YawPitchRoll(float fYaw, float fPitch, float fRoll);
float Roll(Quaternion quaternion);
void MakeMatrix4x4(float* pMatrix, const Vector& vTranslation,
                   const Quaternion& quaternion);
Quaternion RotationArc(Vector vFirst, Vector vSecond);
Quaternion pointto(const Vector& vector);
float InterpolateBezier(float fStart, float fEnd, float fControl1,
                        float fControl2, float fPosition);
Vector InterpolateBezier(const Vector& vStart, const Vector& vEnd,
                         const Vector& vControl1, const Vector& vControl2,
                         float fPosition);
Vector VectorMin(const Vector& vFirst, const Vector& vSecond);
Vector VectorMax(const Vector& vFirst, const Vector& vSecond);
Vector VectorMin(List<Vector>& vectors);
Vector VectorMax(List<Vector>& vectors);
Vector cross(const Vector& vFirst, const Vector& vSecond);
Vector NormalOf(const Vector& vFirst, const Vector& vSecond,
                const Vector& vThird);
float SphereAbovePlane(const Vector& vCenter, float fRadius,
                       const Plane& plane);
float PlaneHeightAtPoint(const Vector& vNormal, float fDistance,
                         const Vector& vPoint);
float Yaw(const Vector& vector);
float Pitch(const Vector& vector);
float Yaw(const Quaternion& quaternion);
float Pitch(const Quaternion& quaternion);
int BoxIntersect(const Vector& vStart, const Vector& vEnd,
                 const Vector& vMinimum, const Vector& vMaximum, Vector* pvHit);
int BoxIntersect(const Vector& vStart, const Vector& vEnd,
                 const Vector& vMinimum, const Vector& vMaximum);
int polyhit(const Vector* pVertices, int nVertices, const Vector& vStart,
            const Vector& vEnd, Vector* pHit, Vector* pNormal);

#define POLYHIT_EDGE_TOLERANCE 0.00001f

int polyhit(const Vector* pVertices, int nVertices, const Vector& vNormal,
            const float& fDistance, const Vector& vStart, const Vector& vEnd,
            Vector* pHit);
float BoxAbovePlane(const Vector& vMinimum, const Vector& vMaximum,
                    const Plane& plane);
Vector planeproject(const Vector& vNormal, float fDistance,
                    const Vector& vPoint);
Vector lineproject(const Vector& vStart, const Vector& vEnd,
                   const Vector& vPoint);
Vector planelineintersection(const Vector& vNormal, float fDistance,
                             const Vector& vStart, const Vector& vEnd);
Vector segmentproject(const Vector& vStart, const Vector& vEnd,
                      const Vector& vPoint);
int IntersectCircle2d(const Vector& vCenter, float fRadius,
                      const Vector& vStart, const Vector& vEnd, Vector& vHit1,
                      Vector& vHit2, bool bSegment);
int equal(const Vector& vFirst, const Vector& vSecond);
int IntersectLineSegments2d(const Vector& vStart, const Vector& vEnd,
                            const Vector& vSideStart, const Vector& vSideEnd,
                            Vector& vIntersection, bool bInfiniteStart,
                            bool bInfiniteEnd, bool bInfiniteSideStart,
                            bool bInfiniteSideEnd);
float* Homogenize(const Vector& vector, const float& fW);
int CapsuleSphereIntersect(const Vector& vStart, const Vector& vEnd,
                           const Vector& vDirection, float fRadius,
                           const Vector& vCenter, float fSphereRadius);
int CapsuleBoxIntersect(const Vector& vStart, const Vector& vEnd,
                        const Vector& vDirection, float fRadius,
                        const Vector& vMinimum, const Vector& vMaximum);
bool CapsuleAABBIntersect(const Vector& vStart, const Vector& vEnd, float fRadius,
                          const Vector& vMinimum, const Vector& vMaximum);
float radiandifference(const Vector& vFirst, const Vector& vSecond,
                       bool* pbDegenerate, float fEpsilon);
float radiandifference_fast(const Vector& vFirst, const Vector& vSecond);
int IsCounterClockwise(const Vector& vFirst, const Vector& vSecond,
                       const Vector& vThird, const Vector& vNormal);
Quaternion InterpolateBezier(const Quaternion& qStart, const Quaternion& qEnd,
                             const Quaternion& qControl1,
                             const Quaternion& qControl2, float fPosition);
void SolveVandermonde(float* pCoefficients, float* pX, float* pY, int nCount,
                      float* pWork);
Vector PutPointInsideTriangle(const Vector& vPoint, const Vector* pTriangle,
                              const Vector& vNormal);
Vector RobustRotation(const Vector& vPoint, const Vector& vAxis, float fAngle);
void GetRotatedAABB(const Matrix& matrix, const Vector& vMinimum,
                    const Vector& vMaximum, Vector& vNewMinimum,
                    Vector& vNewMaximum);
Quaternion LocalYawPitchRoll(Quaternion quaternion, float fYaw, float fPitch,
                             float fRoll);
float RollWithRespectTo(Quaternion& qFirst, Quaternion& qSecond, Vector& vAxis);
void BuildCubicSpline(int nPoints, const float* pValues, const float* pTimes,
                      bool bNaturalStart, float fStartTangent, bool bNaturalEnd,
                      float fEndTangent, List<float>& lstA, List<float>& lstB,
                      List<float>& lstC, List<float>& lstD);
void BuildCubicSpline(int nPoints, const Vector* pValues, const float* pTimes,
                      bool bNaturalStart, Vector vStartTangent, bool bNaturalEnd,
                      Vector vEndTangent, List<Vector>& lstA, List<Vector>& lstB,
                      List<Vector>& lstC, List<Vector>& lstD);
void GaussianElimination(bool* pbSolved, float* pResult, List<float*>& lstNullSpace,
                         const float* pMatrix, const float* pVector, int nRows,
                         int nColumns);
Vector GetBarycentrics(const Vector& vPoint, const Vector* pTriangle,
                       const Vector& vNormal, bool bClamp);
void AddGroup(const List<int>& lstGroup, List<Vector> lstPoints, float fTolerance,
              List<Vector>& lstResult, List<int>& lstMap);
void RemoveDuplicatePoints(const List<Vector>& lstPoints, float fTolerance,
                           List<Vector>& lstResult, List<int>& lstMap);
static const float cosLookUpTable[32] = {
    1.0f,         0.98078525f,  0.9238795f,   0.8314696f,   0.70710677f,
    0.55557024f,  0.38268343f,  0.19509032f,  0.0f,         -0.19509032f,
    -0.38268343f, -0.55557024f, -0.70710677f, -0.8314696f,  -0.9238795f,
    -0.98078525f, -1.0f,        -0.98078525f, -0.9238795f,  -0.8314696f,
    -0.70710677f, -0.55557024f, -0.38268343f, -0.19509032f, 0.0f,
    0.19509032f,  0.38268343f,  0.55557024f,  0.70710677f,  0.8314696f,
    0.9238795f,   0.98078525f,
};
// PC 0x005F3440
inline float cosineLUT(float fAngle)
{
    int nIndex;
    roundToInt(nIndex, fAngle * (16.0f / PI));
    return cosLookUpTable[nIndex & 31];
}
static const float sinLookUpTable[32] = {
    0.0f,         0.19509032f,  0.38268343f,  0.55557024f,  0.70710677f,
    0.8314696f,   0.9238795f,   0.98078525f,  1.0f,         0.98078525f,
    0.9238795f,   0.8314696f,   0.70710677f,  0.55557024f,  0.38268343f,
    0.19509032f,  0.0f,         -0.19509032f, -0.38268343f, -0.55557024f,
    -0.70710677f, -0.8314696f,  -0.9238795f,  -0.98078525f, -1.0f,
    -0.98078525f, -0.9238795f,  -0.8314696f,  -0.70710677f, -0.55557024f,
    -0.38268343f, -0.19509032f,
};
inline float sineLUT(float fAngle)
{
    int nIndex;
    roundToInt(nIndex, fAngle * (16.0f / PI));
    return sinLookUpTable[nIndex & 31];
}
static inline void roundToInt(int& iResult, float fValue)
{
    __asm
    {
        fld fValue
        mov edx, iResult
        frndint
        fistp dword ptr [edx]
    }
}
// PC 0x00402CB0
inline Vector operator+(const Vector& left, const Vector& right)
{
    return Vector(left.m_fX + right.m_fX, left.m_fY + right.m_fY,
                  left.m_fZ + right.m_fZ);
}
// PC 0x00402CE0
inline Vector operator-(const Vector& left, const Vector& right)
{
    return Vector(left.m_fX - right.m_fX, left.m_fY - right.m_fY,
                  left.m_fZ - right.m_fZ);
}
// PC 0x00402D10
inline Vector operator*(const Vector& vector, float fScale)
{
    return Vector(fScale * vector.m_fX, fScale * vector.m_fY,
                  fScale * vector.m_fZ);
}
// PC 0x0040EB50
inline Vector operator*(float fScale, const Vector& vector)
{
    return Vector(fScale * vector.m_fX, fScale * vector.m_fY,
                  fScale * vector.m_fZ);
}
// PC 0x0040EB80
inline int operator!=(const Vector& vFirst, const Vector& vSecond)
{
    return !equal(vFirst, vSecond);
}

// PC 0x00402D40
inline float operator*(const Vector& left, const Vector& right)
{
    return left.m_fX * right.m_fX + left.m_fY * right.m_fY +
           left.m_fZ * right.m_fZ;
}
__forceinline Vector& Vector::operator+=(const Vector& other)
{
    m_fX += other.m_fX;
    m_fY += other.m_fY;
    m_fZ += other.m_fZ;
    return *this;
}

// PC 0x005C7720
inline Vector Quaternion::axis() const
{
    Vector vAxis(m_fX, m_fY, m_fZ);
    float dAngle = angle();
    if (AbsoluteValue(dAngle) < 1e-7)
    {
        return Vector(1.0f, 0.0f, 0.0f);
    }
    float fScale = (float)(1.0 / sin(dAngle * 0.5));
    return Vector(vAxis.m_fX * fScale, vAxis.m_fY * fScale, vAxis.m_fZ * fScale);
}

inline Matrix Quaternion::getmatrix() const
{
    return Matrix(1.0f - 2.0f * (m_fY * m_fY + m_fZ * m_fZ), 2.0f * (m_fX * m_fY + m_fW * m_fZ), 2.0f * (m_fX * m_fZ - m_fW * m_fY),
                  2.0f * (m_fX * m_fY - m_fW * m_fZ), 1.0f - 2.0f * (m_fX * m_fX + m_fZ * m_fZ), 2.0f * (m_fY * m_fZ + m_fW * m_fX),
                  2.0f * (m_fX * m_fZ + m_fW * m_fY), 2.0f * (m_fY * m_fZ - m_fW * m_fX), 1.0f - 2.0f * (m_fX * m_fX + m_fY * m_fY));
}
__forceinline Quaternion operator*(const Quaternion& left, const Quaternion& right)
{
    return Quaternion(left.m_fW * right.m_fW - left.m_fX * right.m_fX -
                          left.m_fY * right.m_fY - left.m_fZ * right.m_fZ,
                      left.m_fW * right.m_fX + left.m_fX * right.m_fW +
                          left.m_fY * right.m_fZ - left.m_fZ * right.m_fY,
                      left.m_fW * right.m_fY - left.m_fX * right.m_fZ +
                          left.m_fY * right.m_fW + left.m_fZ * right.m_fX,
                      left.m_fW * right.m_fZ + left.m_fX * right.m_fY -
                          left.m_fY * right.m_fX + left.m_fZ * right.m_fW);
}
__forceinline Vector operator*(const Quaternion& quaternion, const Vector& vector)
{
    if (quaternion.m_fW == 1.0f || quaternion.m_fW == -1.0f)
    {
        return vector;
    }

    float fXX = quaternion.m_fX * quaternion.m_fX;
    float fYY = quaternion.m_fY * quaternion.m_fY;
    float fZZ = quaternion.m_fZ * quaternion.m_fZ;
    float fXY = quaternion.m_fX * quaternion.m_fY;
    float fXZ = quaternion.m_fX * quaternion.m_fZ;
    float fWX = quaternion.m_fW * quaternion.m_fX;
    float fYZ = quaternion.m_fY * quaternion.m_fZ;
    float fWY = quaternion.m_fW * quaternion.m_fY;
    float fWZ = quaternion.m_fW * quaternion.m_fZ;

    return Vector(vector.m_fX + 2.0f * (-(fYY + fZZ) * vector.m_fX + (fXY - fWZ) * vector.m_fY + (fXZ + fWY) * vector.m_fZ),
                  vector.m_fY + 2.0f * ((fXY + fWZ) * vector.m_fX + -(fXX + fZZ) * vector.m_fY + (fYZ - fWX) * vector.m_fZ),
                  vector.m_fZ + 2.0f * ((fXZ - fWY) * vector.m_fX + (fYZ + fWX) * vector.m_fY + -(fXX + fYY) * vector.m_fZ));
}
// PC 0x0055BB00
inline int operator!=(const Quaternion& left, const Quaternion& right)
{
    return left.m_fX != right.m_fX || left.m_fY != right.m_fY ||
           left.m_fZ != right.m_fZ || left.m_fW != right.m_fW;
}
Quaternion operator+(const Quaternion& left, const Quaternion& right);
inline float dot(const Quaternion& left, const Quaternion& right)
{
    return left.m_fW * right.m_fW + left.m_fX * right.m_fX +
           left.m_fY * right.m_fY + left.m_fZ * right.m_fZ;
}
inline Vector Interpolate(const Vector& vFirst, const Vector& vSecond, float fPosition)
{
    return vFirst * (1.0f - fPosition) + vSecond * fPosition;
}



#include "../Aurora/aurlist.h"
#include "math3d.h"

class AABB
{
public:
    enum
    {
        INTERNAL_NODE = -1,
        POSITIVE_X = 0, POSITIVE_Y = 1, POSITIVE_Z = 2,
        NEGATIVE_X = 3, NEGATIVE_Y = 4, NEGATIVE_Z = 5
    };

    AABB()
    {
        m_pRightChild = NULL;
        m_pLeftChild = NULL;
        m_nFaceIndex = INTERNAL_NODE;
        m_nSplitMask = 0;
    }
    ~AABB()
    {
        delete m_pLeftChild;
        delete m_pRightChild;
    }

    Vector m_vMinimum;
    Vector m_vMaximum;
    AABB* m_pLeftChild;
    AABB* m_pRightChild;
    int m_nFaceIndex;
    int m_nSplitMask;
};

class nodedata;

class BSPNode
{
public:
    BSPNode(Vector vNormal, float fDistance);
    ~BSPNode();

    Plane m_Plane;
    BSPNode* m_pNegative;
    BSPNode* m_pPositive;
    int m_bLeaf;
    Vector m_vMinimum;
    Vector m_vMaximum;
    List<Plane> m_lstNegativePlanes;
    List<Plane> m_lstPositivePlanes;
    List<Vector> m_lstVertices;
    nodedata* m_pData;
};

typedef void (*BSPTraverseCallback)(BSPNode*, void*);
typedef void (*BSPVolumeCallback)(BSPNode*, const Vector&, float);
typedef int (*BSPSearchCallback)(BSPNode*, void*);
typedef int (*BSPHitCallback)(BSPNode*, Vector, Vector, Vector*);
typedef void (*BSPPlaneCallback)(BSPNode*, void*, List<Plane>&);

enum BSPFaceSide
{
    BSP_FACE_NEGATIVE = 1,
    BSP_FACE_POSITIVE = 2,
    BSP_FACE_SPLIT = 3
};

void BSPTraverse(BSPNode* pNode, BSPTraverseCallback pCallback, void* pData);
void BSPTraverse(BSPNode* pNode, const Vector& vCenter, float fRadiusSquared,
                 BSPVolumeCallback pCallback);
int RFaceSplitTest(List<Vector>& vertices, const Plane& plane);
BSPNode* BSPFitSphere(BSPNode* pNode, const Vector& vCenter, float fRadius);
BSPNode* BSPFitBox(BSPNode* pNode, const Vector& vMinimum,
                   const Vector& vMaximum);
void BSPSphereCheck(BSPNode* pNode, const Vector& vCenter, float fRadius,
                    List<BSPNode*>& nodes);
BSPNode* BSPSearch(BSPNode* pNode, Vector vPoint, BSPSearchCallback pCallback,
                   void* pData);
int BSPHitCheck(BSPNode* pNode, Vector vStart, Vector vEnd, Vector* pHit,
                BSPHitCallback pCallback);
void BSPTraverse(BSPNode* pNode, Vector vPoint,
                 void (*pCallback)(BSPNode*, void*, List<Plane>&), void* pData);
void BSPTraverseVolumeApprox(BSPNode* pNode, const Vector& vPoint,
                              List<Plane>& planes,
                              void (*pCallback)(BSPNode*, void*, List<Plane>&),
                              void* pData);
int FloorLogBase2(unsigned long nValue);

#endif
