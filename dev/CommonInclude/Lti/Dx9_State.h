#ifndef DX9_STATE_H
#define DX9_STATE_H

#include <stdio.h>
#include <d3d9.h>
#include "RenderSystem.h"

// Shadow copies of the device states, so a state is only read back from here.
class Dx9State
{
public:
    enum
    {
        MAX_RENDER_STATES = 256,
        MAX_SAMPLERS = 8,
        MAX_SAMPLER_STATES = 16,
        MAX_TEXTURE_STAGES = 8,
        MAX_TEXTURE_STATES = 36
    };

    static void ApplyDefaults();
    static void DumpRenderStates(FILE*);
    static void DumpSamplerStates(FILE*, unsigned long);
    static void DumpTextureStates(FILE*, unsigned long);

    static void SetRenderState(D3DRENDERSTATETYPE eState, DWORD nValue);
    static void SetTextureStageState(DWORD nStage, D3DTEXTURESTAGESTATETYPE eState, DWORD nValue);
    static void SetSamplerState(DWORD nSampler, D3DSAMPLERSTATETYPE eState, DWORD nValue);
    static void SetStreamSource(UINT nStream, IDirect3DVertexBuffer9* pBuffer, UINT nOffset, UINT nStride);

    static DWORD RenderStates[MAX_RENDER_STATES];
    static DWORD SamplerStates[MAX_SAMPLERS][MAX_SAMPLER_STATES];
    static DWORD TextureStates[MAX_TEXTURE_STAGES][MAX_TEXTURE_STATES];

    static const char* RenderStateNames[MAX_RENDER_STATES];
    static const char* SamplerStateNames[MAX_SAMPLER_STATES];
    static const char* TextureStateNames[MAX_TEXTURE_STATES];
    static const DWORD RenderStateDefaults[MAX_RENDER_STATES];
    static const DWORD SamplerStateDefaults[MAX_SAMPLER_STATES];
    static const DWORD TextureStateDefaults[MAX_TEXTURE_STATES];
};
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
// PC 0x004A33D0
inline void Dx9State::SetRenderState(D3DRENDERSTATETYPE eState, DWORD nValue)
{
    HRESULT hResult = RenderSystem::pCurDev->m_pD3DDevice->SetRenderState(eState, nValue);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    RenderStates[eState] = nValue;
}
//
//
//
//
//
//
//
// PC 0x00597590
inline void Dx9State::SetTextureStageState(DWORD nStage, D3DTEXTURESTAGESTATETYPE eState, DWORD nValue)
{
    HRESULT hResult = RenderSystem::pCurDev->m_pD3DDevice->SetTextureStageState(nStage, eState, nValue);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    TextureStates[nStage][eState] = nValue;
}
//
//
//
//
//
//
//

inline void Dx9State::SetSamplerState(DWORD nSampler, D3DSAMPLERSTATETYPE eState, DWORD nValue)
{
    HRESULT hResult = RenderSystem::pCurDev->m_pD3DDevice->SetSamplerState(nSampler, eState, nValue);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    SamplerStates[nSampler][eState] = nValue;
}
//
//
//
//
//
//
//
// PC 0x00593A10
inline void Dx9State::SetStreamSource(UINT nStream, IDirect3DVertexBuffer9* pBuffer, UINT nOffset, UINT nStride)
{
    HRESULT hResult = RenderSystem::pCurDev->m_pD3DDevice->SetStreamSource(nStream, pBuffer, nOffset, nStride);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}

#endif
