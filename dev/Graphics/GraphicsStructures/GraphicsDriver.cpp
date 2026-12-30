#include <math.h>
#include "../GraphicsIncludes/GraphicsDriver.h"
#include "IGraphicsInterface.h"

namespace Graphics
{

static const int GAMMA_RAMP_SIZE = 256;
static const float GAMMA_CONTRAST_SCALE = 0.52359879f;
static const float GAMMA_CONTRAST_OFFSET = 0.78539819f;
static const float GAMMA_RAMP_LAST = 255.0f;
static const float GAMMA_RAMP_MAXIMUM = 65535.0f;

// PC 0x0053A7A0
void GraphicsDriver::SetSwapChain(SwapChain* a_pSwapChain)
{
    a_pSwapChain->Apply();
}

// PC 0x0053A7B0
void GraphicsDriver::PresentSwapChain(SwapChain* a_pSwapChain)
{
    bool bSucceeded = a_pSwapChain->Present();
    GetGraphics()->SetPresentSucceeded(bSucceeded);
}

// PC 0x0053A7E0
void GraphicsDriver::PresentSwapChain(SwapChain* a_pSwapChain, int a_nLeft, int a_nTop, int a_nRight, int a_nBottom, HWND a_hWindow)
{
    bool bSucceeded = a_pSwapChain->Present(a_nLeft, a_nTop, a_nRight, a_nBottom, a_hWindow);
    GetGraphics()->SetPresentSucceeded(bSucceeded);
}

// PC 0x0053A820
void GraphicsDriver::SetViewport(IViewport* a_pViewport)
{
    a_pViewport->Apply();
}

// PC 0x0053A830
int GraphicsDriver::GetShaderSamplerIndex(Shader* a_pShader, const char* a_szName)
{
    return a_pShader->GetSamplerIndex(a_szName);
}

// PC 0x0053A850
void GraphicsDriver::SetTexture(TextureInternal* a_pTexture, int a_nSampler)
{
    a_pTexture->Apply(a_nSampler);
}

// PC 0x0053A870
int GraphicsDriver::GetPixelShaderParameter(Shader* a_pShader, const char* a_szName)
{
    return a_pShader->GetParameter(a_szName);
}

// PC 0x0053A870
int GraphicsDriver::GetVertexShaderParameter(Shader* a_pShader, const char* a_szName)
{
    return a_pShader->GetParameter(a_szName);
}

// PC 0x0053A890
void GraphicsDriver::SetShaderParameter(Shader* a_pShader, int a_nParameter, const float& a_fValue)
{
    a_pShader->SetParameter(a_nParameter, a_fValue);
}

// PC 0x0053A8B0
void GraphicsDriver::SetShaderParameter(Shader* a_pShader, int a_nParameter, const Math::Color4f& a_cValue)
{
    a_pShader->SetParameter(a_nParameter, a_cValue);
}

// PC 0x0053A8D0
void GraphicsDriver::SetShaderParameter(Shader* a_pShader, int a_nParameter, const Math::Vector4f& a_vValue)
{
    a_pShader->SetParameter(a_nParameter, a_vValue);
}

// PC 0x0053A8F0
void GraphicsDriver::SetShaderParameter(Shader* a_pShader, int a_nParameter, const Math::Matrix4x4f& a_mValue)
{
    a_pShader->SetParameter(a_nParameter, a_mValue);
}

// PC 0x0053A910
void GraphicsDriver::SetShaderParameter(Shader* a_pShader, int a_nParameter, bool a_bValue)
{
    a_pShader->SetParameter(a_nParameter, a_bValue);
}

// PC 0x0053A930
void GraphicsDriver::SetShaderData(Shader* a_pShader, int a_nParameter, const void* a_pData, int a_nSize)
{
    a_pShader->SetData(a_nParameter, a_pData, a_nSize);
}

// PC 0x0053A950
void* GraphicsDriver::LockTexture(Texture2D* a_pTexture, int a_nLevel, const RECT* a_pRect, int* a_pPitch, unsigned int a_nFlags)
{
    return a_pTexture->GetDynamicData(a_nLevel, a_pRect, a_pPitch);
}

// PC 0x0053AA00
void* GraphicsDriver::LockStream(RenderStream* a_pStream, int a_nOffset, int a_nSize, unsigned int a_nFlags)
{
    if ((a_nFlags & RenderStream::LOCK_DYNAMIC) != 0 && !a_pStream->m_bHardwareLocked)
    {
        a_pStream->m_nLockFlags = a_nFlags;
        a_pStream->m_nLockSize = a_nSize;
        a_pStream->m_nLockOffset = a_nOffset;
        return a_pStream->GetDynamicData() + a_nOffset;
    }
    return a_pStream->Lock(a_nOffset, a_nSize, a_nFlags);
}

// PC 0x0053AA50
void GraphicsDriver::UnlockStream(RenderStream* a_pStream)
{
    if ((a_pStream->m_nLockFlags & RenderStream::LOCK_DYNAMIC) != 0 && !a_pStream->m_bHardwareLocked)
    {
        a_pStream->m_nLockFlags = 0;
        a_pStream->m_nLockOffset = 0;
        a_pStream->m_nLockSize = 0;
    }
    else
    {
        a_pStream->Unlock();
    }
}

// PC 0x0053AB10
void GraphicsDriver::SetGamma(float a_fBrightness, float a_fContrast, float a_fGamma)
{
    unsigned short aRamp[GAMMA_RAMP_SIZE];
    a_fContrast = tan(a_fContrast * GAMMA_CONTRAST_SCALE + GAMMA_CONTRAST_OFFSET);
    float fExponent = 1.0f / a_fGamma;
    for (unsigned int i = 0; i < GAMMA_RAMP_SIZE; ++i)
    {
        float fValue = (pow(i / GAMMA_RAMP_LAST, fExponent) - 0.5f) * a_fContrast + 0.5f + a_fBrightness;
        if (fValue <= 0.0f)
        {
            fValue = 0.0f;
        }
        else if (fValue >= 1.0f)
        {
            fValue = 1.0f;
        }
        aRamp[i] = (unsigned short)(fValue * GAMMA_RAMP_MAXIMUM);
    }
    SetGammaRamp(aRamp, aRamp, aRamp);
}

// PC 0x0053AC70
bool GraphicsDriver::SaveTexture(Texture2D* a_pTexture, const ECBase::ECString& a_sFileName, int a_nFormat, int a_nLevel, RECT a_rSource, int a_nWidth, int a_nHeight)
{
    return a_pTexture->Save(a_sFileName.c_str(), a_nFormat, a_nLevel, a_rSource, a_nWidth, a_nHeight);
}

}
