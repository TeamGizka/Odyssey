#ifndef GRAPHICSDRIVER_H
#define GRAPHICSDRIVER_H

#include <windows.h>
#include "../Shared/Math/Vector.h"
#include "../Shared/BaseClasses/ECString.h"

namespace Renderer
{
class IUmbraRenderer;
}

namespace GraphicsStructures
{
class GraphicsFont;
}

namespace General
{

class Token
{
public:
    virtual ~Token() {}
};

}

namespace Graphics
{

class GraphicsDriver;
class VertexRenderStream;
class IndexRenderStream;
class Batch;
class RenderFX;
class PixelShader;
class VertexShader;
class TextureCubeMap;
class TextureVolume;
class RenderTarget;

class IMemoryFootprint
{
public:
    virtual ~IMemoryFootprint() {}
    virtual unsigned int GetFootprint() = 0;
};

class SwapChain
{
public:
    virtual ~SwapChain() {}
    virtual bool Present() = 0;
    virtual bool Present(int a_nLeft, int a_nTop, int a_nRight, int a_nBottom, HWND a_hWindow) = 0;
    virtual bool Apply() = 0;
};

class IViewport : public General::Token
{
public:
    virtual void Set(int a_nX, int a_nY, int a_nWidth, int a_nHeight, float a_fMinZ, float a_fMaxZ) = 0;
    virtual void Apply() = 0;
};

class Shader : public General::Token
{
public:
    virtual int GetShaderType() = 0;
    virtual int GetParameter(const char* a_szName) = 0;
    virtual void SetData(int a_nParameter, const void* a_pData, int a_nSize) = 0;
    virtual void SetParameter(int a_nParameter, const float& a_fValue) = 0;
    virtual void SetParameter(int a_nParameter, const Math::Color4f& a_cValue) = 0;
    virtual void SetParameter(int a_nParameter, const Math::Vector4f& a_vValue) = 0;
    virtual void SetParameter(int a_nParameter, const Math::Matrix4x4f& a_mValue) = 0;
    virtual void SetParameter(int a_nParameter, bool a_bValue) = 0;
    virtual bool IsValid() = 0;
    virtual int GetSamplerIndex(const char* a_szName) = 0;
};

class RenderStream : public General::Token, public IMemoryFootprint
{
    friend class GraphicsDriver;

public:
    enum
    {
        LOCK_DYNAMIC = 2
    };

    virtual int GetSize() = 0;
    virtual void* Lock(int a_nOffset, int a_nSize, unsigned int a_nFlags) = 0;
    virtual void Unlock() = 0;
    virtual int GetStride() = 0;
    virtual void Apply(int a_nStream) = 0;
    virtual unsigned char* GetDynamicData() = 0;

protected:
    int m_nSize;
    int m_nLockSize;
    int m_nLockOffset;
    unsigned int m_nLockFlags;
    bool m_bHardwareLocked;
    int m_nStride;
};

class TextureInternal : public General::Token, public IMemoryFootprint
{
public:
    virtual int GetFormat() = 0;
    virtual void SetSampler(int a_nSampler) = 0;
    virtual void Apply(int a_nSampler) = 0;
    virtual bool Save(const wchar_t* a_szFileName, int a_nFormat, int a_nLevel, RECT a_rSource, int a_nWidth, int a_nHeight, int a_nFace = -1) = 0;
};

class Texture2D : public TextureInternal
{
public:
    void* GetDynamicData(int a_nLevel, const RECT* a_pRect, int* a_pPitch);
};

struct DisplayMode
{
    int m_nWidth;
    int m_nHeight;
    bool m_bWindowed;
};

class GraphicsDriver
{
public:
    virtual ~GraphicsDriver() {}

    virtual bool ToggleFullScreen() { return false; }
    virtual bool ChangeDisplayMode(int* a_pWidth, int* a_pHeight, bool a_bWindowed) { return false; }
    virtual SwapChain* CreateSwapChain(HWND a_hWindow, int a_nWidth, int a_nHeight, int a_nFormat, int a_nDepthFormat, bool a_bDepthBuffer) = 0;
    virtual SwapChain* AcquireImplicitSwapChain(bool a_bDepthBuffer) = 0;
    virtual void DestroySwapChain(SwapChain* a_pSwapChain) = 0;
    virtual void GetDisplayMode(DisplayMode& a_rDisplayMode) = 0;
    virtual HWND GetWindow() = 0;
    virtual void BeginFrame() {}
    virtual void EndFrame() {}
    virtual bool Present() = 0;
    virtual void Clear(bool a_bWholeTarget) = 0;
    virtual void SetClearColor(float a_fRed, float a_fGreen, float a_fBlue, float a_fAlpha) = 0;
    virtual void SetClearDepth(float a_fDepth) = 0;
    virtual void SetClearStencil(unsigned int a_nStencil) = 0;
    virtual IViewport* CreateViewport() = 0;
    virtual void DestroyViewport(IViewport* a_pViewport) = 0;
    virtual void SetScissorRect(const RECT* a_pRect) = 0;
    virtual void BeginScene() = 0;
    virtual void EndScene() = 0;
    virtual bool IsInScene() = 0;
    virtual VertexRenderStream* CreateVertexStream(const void* a_pData, size_t a_nSize, int a_nUsage, int a_nStride, bool a_bDynamic, bool a_bWriteOnly) = 0;
    virtual IndexRenderStream* CreateIndexStream(const void* a_pData, size_t a_nSize, const void* a_pFormat, int a_nUsage) = 0;
    virtual void DestroyStream(RenderStream* a_pStream) = 0;
    virtual Batch* CreateIndexedBatch(int a_nPrimitiveType, VertexRenderStream* a_pVertexStream, int a_nVertexStart, int a_nVertexCount, IndexRenderStream* a_pIndexStream, int a_nIndexStart, int a_nIndexCount, const void* a_pVertexElements, int a_nElementCount, int a_nInstanceCount, bool a_bDynamic) = 0;
    virtual Batch* CreateBatch(int a_nPrimitiveType, VertexRenderStream* a_pVertexStream, int a_nVertexStart, int a_nVertexCount, const void* a_pVertexElements, int a_nElementCount) = 0;
    virtual Batch* CreateInstancedBatch(int a_nPrimitiveType, VertexRenderStream* a_pVertexStream, int a_nVertexStart, int a_nVertexCount, const void* a_pVertexElements, int a_nElementCount, int a_nInstanceCount) = 0;
    virtual void DestroyBatch(Batch* a_pBatch) = 0;
    virtual void RenderBatch(Batch* a_pBatch, int a_nFirstPrimitive, int a_nPrimitiveCount, int a_nFirstInstance, int a_nInstanceCount) = 0;
    virtual void RenderPrimitiveUP(int a_nPrimitiveType, int a_nPrimitiveCount, const void* a_pVertexData, int a_nVertexStride, const void* a_pVertexElements, int a_nElementCount, int a_nVertexCount) = 0;
    virtual void RenderIndexedPrimitiveUP(int a_nPrimitiveType, int a_nMinIndex, int a_nVertexCount, int a_nPrimitiveCount, const void* a_pIndexData, int a_nIndexFormat, const void* a_pVertexData, int a_nVertexStride, const void* a_pVertexElements, int a_nElementCount) = 0;
    virtual RenderFX* CreateRenderFX(const void* a_pData, int a_nSize) = 0;
    virtual PixelShader* CompilePixelShader(const char* a_szSource, const char* a_szEntryPoint, const char* a_szProfile) = 0;
    virtual PixelShader* CreatePixelShader(const void* a_pByteCode) = 0;
    virtual VertexShader* CompileVertexShader(const char* a_szSource, const char* a_szEntryPoint, const char* a_szProfile) = 0;
    virtual VertexShader* CreateVertexShader(const void* a_pByteCode) = 0;
    virtual void DestroyShader(Shader* a_pShader) = 0;
    virtual void SetPixelShader(PixelShader* a_pShader) = 0;
    virtual void SetVertexShader(VertexShader* a_pShader) = 0;
    virtual void SetRenderState(int a_nState, unsigned int a_nValue) = 0;
    virtual void SetSamplerState(int a_nSampler, int a_nState, unsigned int a_nValue) = 0;
    virtual void SetTextureSamplerState(int a_nSampler, int a_nState, unsigned int a_nValue) = 0;
    virtual void* GetStateManager() = 0;
    virtual Texture2D* CreateTexture2D(int a_nWidth, int a_nHeight, int a_nLevels, int a_nFormat, int a_nUsage, bool a_bRenderTarget) = 0;
    virtual TextureCubeMap* CreateTextureCubeMap(int a_nSize, int a_nLevels, int a_nFormat, int a_nUsage, bool a_bRenderTarget) = 0;
    virtual TextureVolume* CreateTextureVolume(int a_nWidth, int a_nHeight, int a_nDepth, int a_nLevels, bool a_bDynamic, int a_nFormat) = 0;
    virtual TextureVolume* CreateTextureVolumeFromFileInMemory(const void* a_pData, int a_nSize, int a_nWidth, int a_nHeight, int a_nDepth, int a_nLevels, int a_nFormat, int a_nUsage) = 0;
    virtual void SetRenderResolution(int a_nWidth, int a_nHeight) = 0;
    virtual Texture2D* CreateTexture2DFromFileInMemory(const void* a_pData, int a_nSize) = 0;
    virtual void DestroyTexture(TextureInternal* a_pTexture) = 0;
    virtual void CopyTexture2D(Texture2D* a_pDestination, Texture2D* a_pSource) = 0;
    virtual void CopyBackbufferIntoTarget(RenderTarget* a_pTarget, int a_nBackBufferIndex) = 0;
    virtual RenderTarget* AcquireBackBuffer(int a_nBackBufferIndex, bool a_bDepthBuffer) = 0;
    virtual RenderTarget* AcquireTexture2DTarget(Texture2D* a_pTexture, int a_nLevel, bool a_bDepthBuffer) = 0;
    virtual void ReleaseRenderTarget(RenderTarget* a_pTarget) = 0;
    virtual void UnsetRenderTarget(int a_nIndex) = 0;
    virtual void CopyRenderTarget(const RECT* a_pRect, RenderTarget* a_pDestination, RenderTarget* a_pSource, int a_nDestinationLevel, int a_nSourceLevel) = 0;
    virtual GraphicsStructures::GraphicsFont* CreateGraphicsFont(const ECBase::ECString& a_sName, int a_nSize, int a_nWeight, bool a_bItalic);
    virtual void DestroyGraphicsFont(GraphicsStructures::GraphicsFont* a_pFont);
    virtual unsigned int PackColor(const Math::Color4f& a_cColor) = 0;
    virtual void GetClearColor(float* a_pRed, float* a_pGreen, float* a_pBlue, float* a_pAlpha) {}
    virtual bool ExtractMeshData(const ECBase::ECString& a_sFileName, void* a_pVertices, int a_nVertexStride, void* a_pIndices, int a_nIndexSize, int a_nFlags, void* a_pMeshData) { return false; }
    virtual void* GetDevice() { return NULL; }
    virtual GraphicsDriver* GetImmediateDriver() { return this; }
    virtual void SetSwapChain(SwapChain* a_pSwapChain);
    virtual void PresentSwapChain(SwapChain* a_pSwapChain);
    virtual void PresentSwapChain(SwapChain* a_pSwapChain, int a_nLeft, int a_nTop, int a_nRight, int a_nBottom, HWND a_hWindow);
    virtual void SetRenderTarget(RenderTarget* a_pTarget, int a_nIndex, bool a_bClearColor, bool a_bClearDepth);
    virtual void SetViewport(IViewport* a_pViewport);
    virtual int GetShaderSamplerIndex(Shader* a_pShader, const char* a_szName);
    virtual int GetPixelShaderParameter(Shader* a_pShader, const char* a_szName);
    virtual void SetTexture(TextureInternal* a_pTexture, int a_nSampler);
    virtual int GetVertexShaderParameter(Shader* a_pShader, const char* a_szName);
    virtual void SetShaderConstants(int a_nRegister, const void* a_pData, int a_nCount, bool a_bVertexShader, bool a_bFloat) = 0;
    virtual void SetShaderParameter(Shader* a_pShader, int a_nParameter, const float& a_fValue);
    virtual void SetShaderParameter(Shader* a_pShader, int a_nParameter, const Math::Color4f& a_cValue);
    virtual void SetShaderParameter(Shader* a_pShader, int a_nParameter, const Math::Vector4f& a_vValue);
    virtual void SetShaderParameter(Shader* a_pShader, int a_nParameter, const Math::Matrix4x4f& a_mValue);
    virtual void SetShaderParameter(Shader* a_pShader, int a_nParameter, bool a_bValue);
    virtual void SetShaderData(Shader* a_pShader, int a_nParameter, const void* a_pData, int a_nSize);
    virtual void SetVertexShaderConstantF(int a_nRegister, const float* a_pData, int a_nCount) = 0;
    virtual void SetVertexShaderConstantI(int a_nRegister, const int* a_pData, int a_nCount) = 0;
    virtual void SetPixelShaderConstantF(int a_nRegister, const float* a_pData, int a_nCount) = 0;
    virtual void SetPixelShaderConstantI(int a_nRegister, const int* a_pData, int a_nCount) = 0;
    virtual bool SaveTexture(Texture2D* a_pTexture, const ECBase::ECString& a_sFileName, int a_nFormat, int a_nLevel, RECT a_rSource, int a_nWidth, int a_nHeight);
    virtual bool SaveRenderTarget(RenderTarget* a_pTarget, const ECBase::ECString& a_sFileName, int a_nFormat, int a_nX, int a_nY, int a_nWidth, int a_nHeight, bool a_bAsync);
    virtual void* LockStream(RenderStream* a_pStream, int a_nOffset, int a_nSize, unsigned int a_nFlags);
    virtual void UnlockStream(RenderStream* a_pStream);
    virtual bool Reset() { return true; }
    virtual Renderer::IUmbraRenderer* GetUmbraRenderer() { return NULL; }
    virtual void ReleaseUmbraRenderer(Renderer::IUmbraRenderer* a_pUmbraRenderer) {}
    virtual void* LockTexture(Texture2D* a_pTexture, int a_nLevel, const RECT* a_pRect, int* a_pPitch, unsigned int a_nFlags);
    virtual void UnlockTexture(Texture2D* a_pTexture, int a_nLevel, const RECT* a_pRect, const void* a_pLockedData, unsigned int a_nFlags);
    virtual void SetGammaRamp(const unsigned short* a_pRed, const unsigned short* a_pGreen, const unsigned short* a_pBlue) {}
    virtual void SetPresentInterval(unsigned int a_nInterval) {}
    virtual unsigned int GetPresentInterval() { return 1; }
    virtual void UpdateUmbraRenderer() {}
    virtual float GetAspectSkew() { return 1.0f; }

    void SetGamma(float a_fBrightness, float a_fContrast, float a_fGamma);
};

}

#endif // GRAPHICSDRIVER_H
