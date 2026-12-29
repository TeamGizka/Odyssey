#ifndef __AURINTERNAL_H__
#define __AURINTERNAL_H__

#include <windows.h>
#include <d3d9.h>

#include "aurora.h"

class CAurInternalDX;

class CAurora
{
public:
    CAurora() {}
    virtual ~CAurora() {}
    virtual int FullScreen() = 0;
    virtual int Initialize(HWND hApplicationWindow, HWND hRenderWindow,
                           unsigned long nWidth, unsigned long nHeight,
                           unsigned char nBitsPerPixel,
                           unsigned long nRefreshRate, BOOL bFullScreen,
                           int nColorDepth, int nDepthBits) = 0;
    virtual bool GetValidMode(unsigned long* pnWidth, unsigned long* pnHeight,
                              unsigned char* pnBitsPerPixel,
                              unsigned long* pnRefreshRate, bool bSetMode) = 0;
    virtual int InitEditor(HWND hApplicationWindow, HWND hRenderWindow,
                           unsigned long nWidth, unsigned long nHeight,
                           unsigned char nBitsPerPixel,
                           unsigned long nRefreshRate, BOOL bFullScreen) = 0;
    virtual void Reshape(int nWidth, int nHeight) = 0;
    virtual void RestoreDesktopDisplayMode() = 0;
    virtual void RestoreAuroraDisplayMode() = 0;
    virtual void ShutDown(BOOL bReleaseRenderer) = 0;
    virtual int ResetGammaRamp(float fGamma, BOOL bSaveGamma) = 0;
};

class CAurInternal : public CAurora
{
public:
    static CAurInternal* NewCAuroraInstance();
    CAurInternal()
    {
        m_fGamma = 1.0f;
        m_bDisplayModeChanged = 0;
        m_bFullScreen = 0;
        m_nColorDepth = 0;
    }
    virtual ~CAurInternal() {}

    virtual int FullScreen();
    virtual bool GetValidMode(unsigned long* pnWidth, unsigned long* pnHeight,
                              unsigned char* pnBitsPerPixel,
                              unsigned long* pnRefreshRate, bool bSetMode);
    virtual void RestoreDesktopDisplayMode();
    virtual void RestoreAuroraDisplayMode();
    virtual int ResetGammaRamp(float fGamma, BOOL bSaveGamma);
    static void DestroyCAuroraInstance();
    virtual int GetGLContext()
    {
        return 0;
    }
    virtual void MakeCurrentGLContext(HDC hDeviceContext, HGLRC hRenderContext) = 0;
    virtual void SwapBuffers() = 0;

    static CAurora* AuroraInstance;
    static int AuroraCount;

    static unsigned short m_nHeadLightEnabled;
    static short m_nColorDepth;

protected:
    char m_cDisplayMode[156];
    int m_nWidth;
    int m_nHeight;
    BOOL m_bDisplayModeChanged;
    BOOL m_bFullScreen;
    float m_fGamma;
};

class CAurInternalDX : public CAurInternal
{
public:
    CAurInternalDX();
    virtual ~CAurInternalDX();

    static CAurInternalDX* NewCAuroraInstance();

    virtual int Initialize(HWND hApplicationWindow, HWND hRenderWindow,
                           unsigned long nWidth, unsigned long nHeight,
                           unsigned char nBitsPerPixel, unsigned long nRefreshRate,
                           BOOL bFullScreen, int nColorDepth, int nDepthBits);
    virtual int InitEditor(HWND hApplicationWindow, HWND hRenderWindow,
                           unsigned long nWidth, unsigned long nHeight,
                           unsigned char nBitsPerPixel, unsigned long nRefreshRate,
                           BOOL bFullScreen);
    virtual void Reshape(int nWidth, int nHeight);
    virtual void ShutDown(BOOL bReleaseRenderer);
    virtual void MakeCurrentGLContext(HDC hDeviceContext, HGLRC hRenderContext)
    {
    }
    virtual void SwapBuffers();

protected:
    int m_nReservedB4;
    IDirect3DDevice9* m_pD3DDevice;
};

void AurEnableHeadLight();
void AurDisableHeadLight();

#endif
