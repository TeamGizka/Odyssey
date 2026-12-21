///////////////////////////////////////////////////////////////////////////////
//  ImmRender.cpp
//
//  Vertices sent one by one, drawn from a dynamic buffer.
///////////////////////////////////////////////////////////////////////////////

#include "Lti/ImmRender.h"
#include "Lti/RenderSystem.h"
#include "ImmRenderVertex.h"

#define IMMRENDER_DEFAULT_VERTICES  2048
#define IMMRENDER_NO_COUNT          0xFFFFFFFF

// The colour of a vertex that is sent without one
static DWORD s_dwDefaultColor = 0xFFFFFFFF;
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00593A50
void ImmRender::Init(unsigned long nVertices)
{
    IDirect3DDevice9* pDevice = RenderSystem::pCurDev ? RenderSystem::pCurDev->m_pD3DDevice : NULL;
    if (m_pBuffer)
    {
        m_pBuffer->Release();
        m_pBuffer = NULL;
    }
    if (nVertices == IMMRENDER_NO_COUNT)
        nVertices = IMMRENDER_DEFAULT_VERTICES;
    m_nMaxVertices = nVertices;
    HRESULT hResult = pDevice->CreateVertexBuffer(nVertices * m_nStride, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &m_pBuffer, NULL);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    m_pVertex = NULL;
}

// PC 0x00593AD0
void ImmRender::Destroy()
{
    if (m_pVertex)
    {
        m_pBuffer->Unlock();
        m_pVertex = NULL;
    }
    if (m_pBuffer)
    {
        m_pBuffer->Release();
        m_pBuffer = NULL;
    }
}
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00593B00
bool ImmRender::Begin(Aurora::AuroraPrimitiveTypes nType)
{
    if (m_pBuffer == NULL)
        return false;
    m_nType = nType;
    m_nVertices = 0;
    HRESULT hResult = m_pBuffer->Lock(0, 0, (void**)&m_pVertex, D3DLOCK_DISCARD);
    if (RenderSystem::LogError(hResult, __FILE__, __LINE__))
        return false;
    SetVertexDataDW(Aurora::STREAM_COLOR, s_dwDefaultColor);
    return true;
}

// TODO 0x00593B60 ImmRender::End(unsigned int)

// PC 0x00593DC0
void ImmRenderVTC::SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1)
{
    switch (nMode)
    {
        case Aurora::STREAM_TEXCOORD:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[4] = f0;
            pVertex[5] = f1;
            break;
        }
        default:
            RenderSystem::Log("SetVertexData2f(): Unexpected stream mode!\n");
            break;
    }
}

// PC 0x00593DF0
void ImmRenderVTC::SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3)
{
    switch (nMode)
    {
        case Aurora::STREAM_POSITION:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[0] = f0;
            pVertex[1] = f1;
            pVertex[2] = f2;
            m_pVertex += m_nStride;
            m_nVertices++;
            if (m_nVertices < m_nMaxVertices)
                SetVertexDataDW(Aurora::STREAM_COLOR, s_dwDefaultColor);
            break;
        }
        case Aurora::STREAM_COLOR:
            ((DWORD*)m_pVertex)[3] = D3DCOLOR_RGBA((int)(f0 * 255.0f), (int)(f1 * 255.0f), (int)(f2 * 255.0f), (int)(f3 * 255.0f));
            break;
    }
}

// PC 0x00593F10
void ImmRenderVTC::SetVertexDataDW(Aurora::AuroraStreamMode nMode, DWORD dwValue)
{
    ((DWORD*)m_pVertex)[3] = dwValue;
}

// PC 0x00593F20
void ImmRenderVT::SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1)
{
    switch (nMode)
    {
        case Aurora::STREAM_TEXCOORD:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[3] = f0;
            pVertex[4] = f1;
            break;
        }
        default:
            RenderSystem::Log("SetVertexData2f(): Unexpected stream mode!\n");
            break;
    }
}

// PC 0x00593F50
void ImmRenderVT2::SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1)
{
    switch (nMode)
    {
        case Aurora::STREAM_TEXCOORD:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[3] = f0;
            pVertex[4] = f1;
            break;
        }
        case IMMRENDER_STREAM_TEXCOORD1:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[5] = f0;
            pVertex[6] = f1;
            break;
        }
        default:
            RenderSystem::Log("SetVertexData2f(): Unexpected stream mode!\n");
            break;
    }
}

// PC 0x00593FA0
void ImmRenderVT3::SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1)
{
    switch (nMode)
    {
        case Aurora::STREAM_TEXCOORD:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[3] = f0;
            pVertex[4] = f1;
            break;
        }
        case IMMRENDER_STREAM_TEXCOORD1:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[5] = f0;
            pVertex[6] = f1;
            break;
        }
        case IMMRENDER_STREAM_TEXCOORD2:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[7] = f0;
            pVertex[8] = f1;
            break;
        }
        default:
            RenderSystem::Log("SetVertexData2f(): Unexpected stream mode!\n");
            break;
    }
}

// PC 0x00594000
void ImmRenderVT4::SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1)
{
    switch (nMode)
    {
        case Aurora::STREAM_TEXCOORD:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[3] = f0;
            pVertex[4] = f1;
            break;
        }
        case IMMRENDER_STREAM_TEXCOORD1:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[5] = f0;
            pVertex[6] = f1;
            break;
        }
        case IMMRENDER_STREAM_TEXCOORD2:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[7] = f0;
            pVertex[8] = f1;
            break;
        }
        case IMMRENDER_STREAM_TEXCOORD3:
        {
            float* pVertex = (float*)m_pVertex;
            pVertex[9] = f0;
            pVertex[10] = f1;
            break;
        }
        default:
            RenderSystem::Log("SetVertexData2f(): Unexpected stream mode!\n");
            break;
    }
}

// PC 0x00594090
void ImmRenderVT::SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3)
{
    if (nMode == Aurora::STREAM_POSITION)
    {
        float* pVertex = (float*)m_pVertex;
        pVertex[0] = f0;
        pVertex[1] = f1;
        pVertex[2] = f2;
        m_pVertex += m_nStride;
        m_nVertices++;
        if (m_nVertices < m_nMaxVertices)
            SetVertexDataDW(Aurora::STREAM_COLOR, s_dwDefaultColor);
    }
}

// PC 0x005940D0
ImmRenderVTC::ImmRenderVTC()
{
    m_nStride = IMMRENDER_STRIDE_VTC;
}

// PC 0x005940F0
ImmRenderVT::ImmRenderVT()
{
    m_nStride = IMMRENDER_STRIDE_VT;
}

// PC 0x00594110
ImmRenderVT2::ImmRenderVT2()
{
    m_nStride = IMMRENDER_STRIDE_VT2;
}

// PC 0x00594130
ImmRenderVT3::ImmRenderVT3()
{
    m_nStride = IMMRENDER_STRIDE_VT3;
}

// PC 0x00594150
ImmRenderVT4::ImmRenderVT4()
{
    m_nStride = IMMRENDER_STRIDE_VT4;
}
