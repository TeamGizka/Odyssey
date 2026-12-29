///////////////////////////////////////////////////////////////////////////////
//  Dx9_State.cpp
//
//  The states of the device: their names, their defaults and the shadow copies.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "Lti\Dx9_State.h"

DWORD Dx9State::RenderStates[MAX_RENDER_STATES] = { 0 };
DWORD Dx9State::SamplerStates[MAX_SAMPLERS][MAX_SAMPLER_STATES] = { 0 };
DWORD Dx9State::TextureStates[MAX_TEXTURE_STAGES][MAX_TEXTURE_STATES] = { 0 };

// The states without a name have no default
const char* Dx9State::RenderStateNames[MAX_RENDER_STATES] =
{
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, "ZEnable",
    "FillMode", "ShadeMode", NULL, NULL,
    NULL, NULL, "ZWriteEnable", "AlphaTestEnable",
    "LastPixel", NULL, NULL, "SrcBlend",
    "DestBlend", NULL, "CullMode", "ZFunc",
    "AlphaRef", "AlphaFunc", "DitherEnable", "AlphaBlendEnable",
    "FogEnable", "SpecularEnable", NULL, NULL,
    NULL, NULL, "FogColor", "FogTableMode",
    "FogStart", "FogEnd", "FogDensity", NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    "RangeFogEnable", NULL, NULL, NULL,
    "StencilEnable", "StencilFail", "StencilZFail", "StencilPass",
    "StencilFunc", "StencilRef", "StencilMask", "StencilWriteMask",
    "TextureFactor", NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    "Wrap0", "Wrap1", "Wrap2", "Wrap3",
    "Wrap4", "Wrap5", "Wrap6", "Wrap7",
    "Clipping", "Lighting", NULL, "Ambient",
    "FogVertexMode", "ColorVertex", "LocalViewer", "NormalizeNormals",
    NULL, "DiffuseMaterialSource", "SpecularMaterialSource", "AmbientMaterialSource",
    "EmissiveMaterialSource", NULL, NULL, "VertexBlend",
    "ClipPlaneEnable", NULL, "PointSize", "PointSize_Min",
    "PointSpriteEnable", "PointScaleEnable", "PointScale_A", "PointScale_B",
    "PointScale_C", "MultiSampleAntialias", "MultiSampleMask", "PatchedEdgeStyle",
    NULL, "DebugMonitorToken", "PointSize_Max", "IndexedVertexBlendEnable",
    "ColorWriteEnable", NULL, "TweenFactor", "BlendOp",
    "PositionDegree", "NormalDegree", "ScissorTestEnable", NULL,
    "AntialiasedLineEnable", NULL, "MinTessellationLevel", "MaxTessellationLevel",
    "AdaptiveTess_X", "AdaptiveTess_Y", "AdaptiveTess_Z", "AdaptiveTess_W",
    "EnableAdaptiveTessellation", "TwoSidedStencilMode", "CCW_StencilFail", "CCW_StencilZFail",
    "CCW_StencilPass", "CCW_StencilFunc", "ColorWriteEnable1", "ColorWriteEnable2",
    "ColorWriteEnable3", "BlendFactor", "SRGBWriteEnable", "DepthBias",
    NULL, NULL, "Wrap8", "Wrap9",
    "Wrap10", "Wrap11", "Wrap12", "Wrap13",
    "Wrap14", "Wrap15", "SeparateAlphaBlendEnable", "SrcBlendAlpha",
    "DestBlendAlpha", "BlendOpAlpha", NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL,
};

const DWORD Dx9State::RenderStateDefaults[MAX_RENDER_STATES] =
{
    0, 0, 0, 0, 0, 0, 0, 1,
    3, 2, 0, 0, 0, 0, 1, 0,
    1, 0, 0, 5, 6, 0, 2, 4,
    2, 8, 0, 1, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0x3F800000, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 1, 1, 1,
    8, 0, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    1, 1, 0, 0, 0, 1, 1, 0,
    0, 1, 2, 0, 0, 0, 0, 0,
    0, 0, 0, 0x3F800000, 0, 0, 0x3F800000, 0,
    0, 1, 0xFFFFFFFF, 0, 0, 0, 0, 0,
    0xF, 0, 0, 1, 3, 1, 0, 0,
    0, 0, 0x3F800000, 0x3F800000, 0, 0, 0x3F800000, 0,
    0, 0, 1, 1, 1, 8, 0xF, 0xF,
    0xF, 0xFFFFFFFF, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 2,
    1, 1, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
};

// The states without a name have no default
const char* Dx9State::TextureStateNames[MAX_TEXTURE_STATES] =
{
    NULL,
    "ColorOp",
    "ColorArg1",
    "ColorArg2",
    "AlphaOp",
    "AlphaArg1",
    "AlphaArg2",
    "BumpEnvMat00",
    "BumpEnvMat01",
    "BumpEnvMat10",
    "BumpEnvMat11",
    "TexCoordIndex",
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    "BumpEnvLScale",
    "BumpEnvLOffset",
    "TextureTransformFlags",
    NULL,
    "ColorArg0",
    "AlphaArg0",
    "ResultArg",
    NULL,
    NULL,
    NULL,
    "Constant",
    NULL,
    NULL,
    NULL,
};

const DWORD Dx9State::TextureStateDefaults[MAX_TEXTURE_STATES] =
{
    0, 1, 2, 1, 1, 2, 1, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 1, 1, 1, 0, 0, 0,
    0, 0, 0, 0,
};

// The states without a name have no default
const char* Dx9State::SamplerStateNames[MAX_SAMPLER_STATES] =
{
    NULL,
    "AddressU",
    "AddressV",
    "AddressW",
    "BorderColor",
    "MagFilter",
    "MinFilter",
    "MipFilter",
    "MipMapLodBias",
    "MaxMipLevel",
    "MaxAnisotropy",
    "SRGBTexture",
    "ElementIndex",
    "DMapOffset",
    NULL,
    NULL,
};

const DWORD Dx9State::SamplerStateDefaults[MAX_SAMPLER_STATES] =
{
    0, 1, 1, 1, 0, 1, 1, 0,
    0, 0, 1, 0, 0, 0, 0, 0,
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
// PC 0x00593830
void Dx9State::ApplyDefaults()
{
    for (DWORD nState = 0; nState < MAX_RENDER_STATES; nState++)
    {
        if (RenderStateNames[nState] != NULL)
        {
            HRESULT hResult = RenderSystem::pCurDev->m_pD3DDevice->SetRenderState((D3DRENDERSTATETYPE)nState, RenderStateDefaults[nState]);
            RenderSystem::LogError(hResult, __FILE__, __LINE__);
            RenderStates[nState] = RenderStateDefaults[nState];
        }
    }

    //
    //
    for (DWORD nStage = 0; nStage < MAX_TEXTURE_STAGES; nStage++)
    {
        for (DWORD nState = 0; nState < MAX_TEXTURE_STATES; nState++)
        {
            if (TextureStateNames[nState] != NULL)
            {
                if (RenderSystem::pCurDev->m_cCaps.MaxTextureBlendStages < nStage)
                {
                    HRESULT hResult = RenderSystem::pCurDev->m_pD3DDevice->SetTextureStageState(nStage, (D3DTEXTURESTAGESTATETYPE)nState, TextureStateDefaults[nState]);
                    RenderSystem::LogError(hResult, __FILE__, __LINE__);
                }
                TextureStates[nStage][nState] = TextureStateDefaults[nState];
            }
        }

        //
        if (RenderSystem::pCurDev->m_cCaps.MaxTextureBlendStages < nStage)
        {
            HRESULT hResult;
            if (nStage == 0)
            {
                TextureStates[0][D3DTSS_COLOROP] = D3DTOP_MODULATE;
                hResult = RenderSystem::pCurDev->m_pD3DDevice->SetTextureStageState(nStage, D3DTSS_COLOROP, D3DTOP_MODULATE);
                RenderSystem::LogError(hResult, __FILE__, __LINE__);

                TextureStates[0][D3DTSS_ALPHAOP] = D3DTOP_SELECTARG1;
                hResult = RenderSystem::pCurDev->m_pD3DDevice->SetTextureStageState(nStage, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1);
                RenderSystem::LogError(hResult, __FILE__, __LINE__);
            }

            TextureStates[nStage][D3DTSS_TEXCOORDINDEX] = nStage;
            hResult = RenderSystem::pCurDev->m_pD3DDevice->SetTextureStageState(nStage, D3DTSS_TEXCOORDINDEX, nStage);
            RenderSystem::LogError(hResult, __FILE__, __LINE__);

            for (DWORD nState = 0; nState < MAX_SAMPLER_STATES; nState++)
            {
                if (SamplerStateNames[nState] != NULL)
                {
                    hResult = RenderSystem::pCurDev->m_pD3DDevice->SetSamplerState(nStage, (D3DSAMPLERSTATETYPE)nState, SamplerStateDefaults[nState]);
                    RenderSystem::LogError(hResult, __FILE__, __LINE__);
                    SamplerStates[nStage][nState] = SamplerStateDefaults[nState];
                }
            }
        }
    }
}

void Dx9State::DumpRenderStates(FILE* pFile)
{
    for (DWORD nState = 0; nState < MAX_RENDER_STATES; nState++)
    {
        if (RenderStateNames[nState] != NULL)
        {
            fprintf(pFile, "%s = %u [%08x]\n", RenderStateNames[nState], RenderStates[nState], RenderStates[nState]);
        }
    }
}

void Dx9State::DumpTextureStates(FILE* pFile, unsigned long nStage)
{
    for (DWORD nState = 0; nState < MAX_TEXTURE_STATES; nState++)
    {
        if (TextureStateNames[nState] != NULL)
        {
            fprintf(pFile, "%s = %u [%08x]\n", TextureStateNames[nState], TextureStates[nStage][nState], TextureStates[nStage][nState]);
        }
    }
}

void Dx9State::DumpSamplerStates(FILE* pFile, unsigned long nSampler)
{
    for (DWORD nState = 0; nState < MAX_SAMPLER_STATES; nState++)
    {
        if (SamplerStateNames[nState] != NULL)
        {
            fprintf(pFile, "%s = %u [%08x]\n", SamplerStateNames[nState], SamplerStates[nSampler][nState], SamplerStates[nSampler][nState]);
        }
    }
}
