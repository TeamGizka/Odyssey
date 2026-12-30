#include "Vector.h"
#include "../BaseClasses/ByteSwap.h"
#include "../Logging.h"

namespace Math
{

// PC 0x004D3360
Matrix4x4f::Matrix4x4f(const float* a_pfValues)
{
    memcpy(m_aafValues, a_pfValues, sizeof(m_aafValues));
}

// PC 0x004D3380
void Matrix4x4f::ByteSwap()
{
    ECBase::ByteSwap((int*)this, 16);
}

// PC 0x004D3390
void ByteSwap(Matrix4x4f* a_pValues, int a_nCount)
{
    for (int i = 0; i < a_nCount; i++)
    {
        a_pValues[i].ByteSwap();
    }
}

// PC 0x004D33C0
const Matrix4x4f& Matrix4x4f::GetZero()
{
    static const float s_afZero[16] = { 0.0f };
    static const Matrix4x4f s_mZero(s_afZero);
    return s_mZero;
}

// PC 0x004D33F0
Quaternionf* Matrix4x4f::GetQuaternion(Quaternionf* pOut, float fScale) const
{
    float afMatrix[4][4];
    int anNext[3] = {1, 2, 0};
    float aafMatrix[3][3];

    float fInverseScale = 1.0f / fScale;
    memcpy(afMatrix, m_aafValues, sizeof(afMatrix));
    for (int nRow = 0; nRow < 3; nRow++)
    {
        afMatrix[nRow][0] *= fInverseScale;
        afMatrix[nRow][1] *= fInverseScale;
        afMatrix[nRow][2] *= fInverseScale;
    }

    for (int nColumn = 0; nColumn < 3; nColumn++)
    {
        aafMatrix[0][nColumn] = afMatrix[nColumn][0];
        aafMatrix[1][nColumn] = afMatrix[nColumn][1];
        aafMatrix[2][nColumn] = afMatrix[nColumn][2];
    }

    float fTrace = aafMatrix[0][0] + aafMatrix[1][1] + aafMatrix[2][2];
    if (fTrace > 0.0f)
    {
        float fRoot = (float)sqrt(fTrace + 1.0);
        pOut->w = fRoot * 0.5;
        fRoot = 0.5 / fRoot;
        pOut->x = (aafMatrix[1][2] - aafMatrix[2][1]) * fRoot;
        pOut->y = (aafMatrix[2][0] - aafMatrix[0][2]) * fRoot;
        pOut->z = (aafMatrix[0][1] - aafMatrix[1][0]) * fRoot;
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

        float fRoot = (float)sqrt((aafMatrix[i][i] - (aafMatrix[j][j] + aafMatrix[k][k])) + 1.0);
        afQuaternion[i] = fRoot * 0.5;
        if (fRoot != 0.0f)
        {
            fRoot = 0.5 / fRoot;
        }
        afQuaternion[3] = (aafMatrix[j][k] - aafMatrix[k][j]) * fRoot;
        afQuaternion[j] = (aafMatrix[i][j] + aafMatrix[j][i]) * fRoot;
        afQuaternion[k] = (aafMatrix[i][k] + aafMatrix[k][i]) * fRoot;

        pOut->x = afQuaternion[0];
        pOut->y = afQuaternion[1];
        pOut->z = afQuaternion[2];
        pOut->w = afQuaternion[3];
    }
    return pOut;
}

// PC 0x004D3650
Matrix4x4f* Matrix4x4f::MakeOrthographic(Matrix4x4f* pOut, float fLeft, float fRight, float fBottom, float fTop, float fNear, float fFar)
{
    pOut->SetZero();
    pOut->m_aafValues[0][0] = 2.0 / (fRight - fLeft);
    pOut->m_aafValues[1][1] = 2.0 / (fTop - fBottom);
    pOut->m_aafValues[2][2] = 1.0f / (fFar - fNear);
    pOut->m_aafValues[0][3] = -((fRight + fLeft) / (fRight - fLeft));
    pOut->m_aafValues[1][3] = -((fTop + fBottom) / (fBottom - fTop));
    pOut->m_aafValues[2][3] = -fNear / (fFar - fNear);
    pOut->m_aafValues[3][3] = 1.0f;
    return pOut;
}

// PC 0x004D36E0
void Matrix4x4f::SetRow(int nRow, const Vector4f& vRow)
{
    m_aafValues[nRow][0] = vRow.x;
    m_aafValues[nRow][1] = vRow.y;
    m_aafValues[nRow][2] = vRow.z;
    m_aafValues[nRow][3] = vRow.w;
}

// PC 0x004D3730
Vector4f* Transform(Vector4f* pOut, const Matrix4x4f* pMatrix, const Vector4f* pVector)
{
    pOut->x = 0.0f;
    pOut->y = 0.0f;
    pOut->z = 0.0f;
    pOut->w = 1.0f;
    Vector4f vProduct;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(pMatrix->m_aafValues[0]), _mm_load_ps(&pVector->x)));
    pOut->x = vProduct.x + vProduct.y + vProduct.z + vProduct.w;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(pMatrix->m_aafValues[1]), _mm_load_ps(&pVector->x)));
    pOut->y = vProduct.x + vProduct.y + vProduct.z + vProduct.w;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(pMatrix->m_aafValues[2]), _mm_load_ps(&pVector->x)));
    pOut->z = vProduct.x + vProduct.y + vProduct.z + vProduct.w;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(pMatrix->m_aafValues[3]), _mm_load_ps(&pVector->x)));
    pOut->w = vProduct.x + vProduct.y + vProduct.z + vProduct.w;
    return pOut;
}

// PC 0x004D37E0
Matrix4x4f Matrix4x4f::GetTranspose() const
{
    Matrix4x4f mResult;
    for (int i = 0; i < 4; i++)
    {
        for (int j = 0; j < 4; j++)
        {
            mResult.m_aafValues[i][j] = m_aafValues[j][i];
        }
    }
    return mResult;
}

// PC 0x004D3830
Matrix4x4f Matrix4x4f::GetInverse() const
{
    Vector4f vTranslation;
    vTranslation.x = -m_aafValues[0][3];
    vTranslation.y = -m_aafValues[1][3];
    vTranslation.z = -m_aafValues[2][3];
    vTranslation.w = 1.0f;
    Matrix4x4f mResult = GetTranspose();
    Vector4f vProduct;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(&vTranslation.x), _mm_load_ps(mResult.m_aafValues[0])));
    mResult.m_aafValues[0][3] = vProduct.x + vProduct.y + vProduct.z + vProduct.w;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(mResult.m_aafValues[1]), _mm_load_ps(&vTranslation.x)));
    mResult.m_aafValues[1][3] = vProduct.x + vProduct.y + vProduct.z + vProduct.w;
    _mm_store_ps(&vProduct.x, _mm_mul_ps(_mm_load_ps(mResult.m_aafValues[2]), _mm_load_ps(&vTranslation.x)));
    mResult.m_aafValues[2][3] = vProduct.x + vProduct.y + vProduct.z + vProduct.w;
    mResult.m_aafValues[3][0] = 0.0f;
    mResult.m_aafValues[3][1] = 0.0f;
    mResult.m_aafValues[3][2] = 0.0f;
    return mResult;
}

// PC 0x004D38E0
const Matrix4x4f& Matrix4x4f::GetIdentity()
{
    static Matrix4x4f s_mIdentity;
    static bool s_bInitialized = false;
    if (!s_bInitialized)
    {
        s_mIdentity.SetIdentity();
        s_bInitialized = true;
    }
    return s_mIdentity;
}

// PC 0x004D3940
Matrix4x4f* Matrix4x4f::MakeRotation(Matrix4x4f* pOut, const Quaternionf* pRotation)
{
    float fX = pRotation->x;
    float fY = pRotation->y;
    float fZ = pRotation->z;
    float fW = pRotation->w;
    float fWW = fW * fW;
    float fXX = fX * fX;
    float fYY = fY * fY;
    float fZZ = fZ * fZ;
    pOut->m_aafValues[0][0] = fWW + fXX - fYY - fZZ;
    pOut->m_aafValues[0][1] = 2.0 * fX * fY - 2.0 * fW * fZ;
    pOut->m_aafValues[0][2] = 2.0 * fX * fZ + 2.0 * fW * fY;
    pOut->m_aafValues[0][3] = 0.0f;
    pOut->m_aafValues[1][0] = 2.0 * fX * fY + 2.0 * fW * fZ;
    pOut->m_aafValues[1][1] = fWW - fXX + fYY - fZZ;
    pOut->m_aafValues[1][2] = 2.0 * fY * fZ - 2.0 * fW * fX;
    pOut->m_aafValues[1][3] = 0.0f;
    pOut->m_aafValues[2][0] = 2.0 * fX * fZ - 2.0 * fW * fY;
    pOut->m_aafValues[2][1] = 2.0 * fY * fZ + 2.0 * fW * fX;
    pOut->m_aafValues[2][2] = fWW - fXX - fYY + fZZ;
    pOut->m_aafValues[2][3] = 0.0f;
    pOut->m_aafValues[3][0] = 0.0f;
    pOut->m_aafValues[3][1] = 0.0f;
    pOut->m_aafValues[3][2] = 0.0f;
    pOut->m_aafValues[3][3] = 1.0f;
    return pOut;
}

// PC 0x004D3A60
Matrix4x4f* Matrix4x4f::MakePerspective(Matrix4x4f* pOut, float fFovY, float fAspect, float fNear, float fFar)
{
    float fYScale = 1.0f / tanf(fFovY * 0.5);
    pOut->SetZero();
    pOut->m_aafValues[0][0] = fYScale / fAspect;
    pOut->m_aafValues[1][1] = fYScale;
    pOut->m_aafValues[2][2] = fFar / (fNear - fFar);
    pOut->m_aafValues[3][2] = -1.0f;
    pOut->m_aafValues[2][3] = fFar * fNear / (fNear - fFar);
    return pOut;
}

// PC 0x004D3AE0
Matrix4x4f* Matrix4x4f::MakeScale(Matrix4x4f* pOut, const Vector3f* pScale)
{
    *pOut = Matrix4x4f::GetIdentity();
    pOut->m_aafValues[0][0] = pScale->x;
    pOut->m_aafValues[1][1] = pScale->y;
    pOut->m_aafValues[2][2] = pScale->z;
    return pOut;
}

// PC 0x004D3B30
Matrix4x4f* Matrix4x4f::MakeTranslation(Matrix4x4f* pOut, const Vector3f* pTranslation)
{
    *pOut = Matrix4x4f::GetIdentity();
    pOut->m_aafValues[0][3] = pTranslation->x;
    pOut->m_aafValues[1][3] = pTranslation->y;
    pOut->m_aafValues[2][3] = pTranslation->z;
    return pOut;
}

// PC 0x004D3B80
Matrix4x4f* Matrix4x4f::MakeTranslation(Matrix4x4f* pOut, const Vector4f* pTranslation)
{
    *pOut = Matrix4x4f::GetIdentity();
    pOut->m_aafValues[0][3] = pTranslation->x / pTranslation->w;
    pOut->m_aafValues[1][3] = pTranslation->y / pTranslation->w;
    pOut->m_aafValues[2][3] = pTranslation->z / pTranslation->w;
    return pOut;
}

// PC 0x004D3BD0
Matrix4x4f* Matrix4x4f::MakeRotation(Matrix4x4f* pOut, const Vector3f* pAxis, float fAngle)
{
    float fSin;
    float fCos;
    SinCos(fAngle, &fSin, &fCos);
    float fOneMinusCos = 1.0f - fCos;
    float fX = pAxis->x;
    float fY = pAxis->y;
    float fZ = pAxis->z;
    float fXX = fX * fX;
    float fYY = fY * fY;
    float fZZ = fZ * fZ;
    pOut->m_aafValues[0][0] = fXX * fOneMinusCos + fCos;
    pOut->m_aafValues[1][0] = fZ * fSin + fY * (fX * fOneMinusCos);
    pOut->m_aafValues[2][0] = fX * fOneMinusCos * fZ - fY * fSin;
    pOut->m_aafValues[3][0] = 0.0f;
    pOut->m_aafValues[0][1] = fY * (fX * fOneMinusCos) - fZ * fSin;
    pOut->m_aafValues[1][1] = fYY * fOneMinusCos + fCos;
    pOut->m_aafValues[2][1] = fX * fSin + fY * fOneMinusCos * fZ;
    pOut->m_aafValues[3][1] = 0.0f;
    pOut->m_aafValues[0][2] = fY * fSin + fX * fOneMinusCos * fZ;
    pOut->m_aafValues[1][2] = fY * fOneMinusCos * fZ - fX * fSin;
    pOut->m_aafValues[2][2] = fCos + fOneMinusCos * fZZ;
    pOut->m_aafValues[3][2] = 0.0f;
    pOut->m_aafValues[0][3] = 0.0f;
    pOut->m_aafValues[1][3] = 0.0f;
    pOut->m_aafValues[2][3] = 0.0f;
    pOut->m_aafValues[3][3] = 1.0f;
    return pOut;
}

// PC 0x004D3D00
Matrix4x4f* Matrix4x4f::MakeTransform(Matrix4x4f* pOut, const Quaternionf* pRotation, const Vector3f* pTranslation)
{
    float fX = pRotation->x;
    float fY = pRotation->y;
    float fZ = pRotation->z;
    float fW = pRotation->w;
    float fWW = fW * fW;
    float fXX = fX * fX;
    float fYY = fY * fY;
    float fZZ = fZ * fZ;
    pOut->m_aafValues[0][0] = fWW + fXX - fYY - fZZ;
    pOut->m_aafValues[0][1] = 2.0 * fX * fY - 2.0 * fW * fZ;
    pOut->m_aafValues[0][2] = 2.0 * fX * fZ + 2.0 * fW * fY;
    pOut->m_aafValues[1][0] = 2.0 * fX * fY + 2.0 * fW * fZ;
    pOut->m_aafValues[1][1] = fWW - fXX + fYY - fZZ;
    pOut->m_aafValues[1][2] = 2.0 * fY * fZ - 2.0 * fW * fX;
    pOut->m_aafValues[2][0] = 2.0 * fX * fZ - 2.0 * fW * fY;
    pOut->m_aafValues[2][1] = 2.0 * fY * fZ + 2.0 * fW * fX;
    pOut->m_aafValues[2][2] = fWW - fXX - fYY + fZZ;
    pOut->m_aafValues[3][0] = 0.0f;
    pOut->m_aafValues[3][1] = 0.0f;
    pOut->m_aafValues[3][2] = 0.0f;
    pOut->m_aafValues[0][3] = pTranslation->x;
    pOut->m_aafValues[1][3] = pTranslation->y;
    pOut->m_aafValues[2][3] = pTranslation->z;
    pOut->m_aafValues[3][3] = 1.0f;
    return pOut;
}

// PC 0x004D3E30
Matrix4x4f* Matrix4x4f::MakeTransform(Matrix4x4f* pOut, const Quaternionf* pRotation, const Vector3f* pTranslation, const Vector3f* pScale)
{
    float fX = pRotation->x;
    float fY = pRotation->y;
    float fZ = pRotation->z;
    float fW = pRotation->w;
    float fWW = fW * fW;
    float fXX = fX * fX;
    float fYY = fY * fY;
    float fZZ = fZ * fZ;
    pOut->m_aafValues[0][0] = (fWW + fXX - fYY - fZZ) * pScale->x;
    pOut->m_aafValues[0][1] = (2.0 * fX * fY - 2.0 * fW * fZ) * pScale->y;
    pOut->m_aafValues[0][2] = (2.0 * fX * fZ + 2.0 * fW * fY) * pScale->z;
    pOut->m_aafValues[1][0] = (2.0 * fX * fY + 2.0 * fW * fZ) * pScale->x;
    pOut->m_aafValues[1][1] = (fWW - fXX + fYY - fZZ) * pScale->y;
    pOut->m_aafValues[1][2] = (2.0 * fY * fZ - 2.0 * fW * fX) * pScale->z;
    pOut->m_aafValues[2][0] = (2.0 * fX * fZ - 2.0 * fW * fY) * pScale->x;
    pOut->m_aafValues[2][1] = (2.0 * fY * fZ + 2.0 * fW * fX) * pScale->y;
    pOut->m_aafValues[2][2] = (fWW - fXX - fYY + fZZ) * pScale->z;
    pOut->m_aafValues[3][0] = 0.0f;
    pOut->m_aafValues[3][1] = 0.0f;
    pOut->m_aafValues[3][2] = 0.0f;
    pOut->m_aafValues[0][3] = pTranslation->x;
    pOut->m_aafValues[1][3] = pTranslation->y;
    pOut->m_aafValues[2][3] = pTranslation->z;
    pOut->m_aafValues[3][3] = 1.0f;
    return pOut;
}

// PC 0x004D3F80
Matrix4x4f Matrix4x4f::GetInverse(const Vector3f& vScale) const
{
    EC_ASSERT(vScale.x != 0.0f && vScale.y != 0.0f && vScale.z != 0.0f, L"Scale cannot be 0!");
    float afInverseScale[3];
    afInverseScale[0] = 1.0f / vScale.x;
    afInverseScale[1] = 1.0f / vScale.y;
    afInverseScale[2] = 1.0f / vScale.z;
    Matrix4x4f mResult(*this);
    mResult.m_aafValues[0][0] *= afInverseScale[0];
    mResult.m_aafValues[1][1] *= afInverseScale[1];
    mResult.m_aafValues[2][2] *= afInverseScale[2];
    mResult = mResult.GetInverse();
    mResult.m_aafValues[0][0] *= afInverseScale[0];
    mResult.m_aafValues[1][1] *= afInverseScale[1];
    mResult.m_aafValues[2][2] *= afInverseScale[2];
    mResult.m_aafValues[0][3] *= afInverseScale[0];
    mResult.m_aafValues[1][3] *= afInverseScale[1];
    mResult.m_aafValues[2][3] *= afInverseScale[2];
    return mResult;
}

} // namespace Math
