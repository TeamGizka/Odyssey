#ifndef AURTYPES_H
#define AURTYPES_H

///////////////////////////////////////////////////////////////////////////////
//  aurtypes.h
//
//  The vertices of the renderer and the vertex a model file is read into.
///////////////////////////////////////////////////////////////////////////////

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
    // nFlag: 1, 2, 4 or 8 for the first to the fourth texture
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
