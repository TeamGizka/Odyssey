#ifndef AURTYPES_H
#define AURTYPES_H

//
//
//
//
//

#include <windows.h>
#include "../Math3D/math3d.h"

struct RenderVertexN
{
    Vector normal;
};

struct RenderVertexT
{
    float u;
    float v;
};

struct RenderVertexVT
{
    float position[3];
    float u;
    float v;
};

struct RenderVertexVC
{
    float position[3];
    DWORD color;
};

struct RenderVertexVTC
{
    RenderVertexVTC() {}
    void SetTexCoord(float fU, float fV)
    {
        u = fU;
        v = fV;
    }

    float position[3];
    DWORD color;
    float u;
    float v;
};

class VertexData
{
public:
    VertexData(const Vector& vPosition, const Vector& vNormal, const Vector* pTexture0,
               const Vector* pTexture1, const Vector* pTexture2, const Vector* pTexture3,
               const Vector* pColor, const float* pfAlpha);
    bool operator==(const VertexData& other);
    //
    bool HasTexture(int nFlag) const { return (m_nTextureFlags & nFlag) != 0; }

    Vector m_vPosition;
    Vector m_vTexture0;
    Vector m_vTexture1;
    Vector m_vTexture2;
    Vector m_vTexture3;
    Vector m_vNormal;
    Vector m_vColor;
    float m_fAlpha;
    unsigned char m_nTextureFlags;
};

#endif
