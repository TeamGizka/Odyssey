#ifndef RENDERSYSTEM_H
#define RENDERSYSTEM_H
#include "RenderDevice.h"
#include "Lti/RenderSettings.h"

extern bool g_bDeviceResetting;
extern int enableshadowblur;

#define NO_ADAPTER              0xFFFFFFFF
#define LOG_LINE_LENGTH         512
#define MIN_SKINNING_CONSTANTS  189
#define DEFAULT_WIDTH           640
#define DEFAULT_HEIGHT          480
#define DEFAULT_REFRESH_RATE    60

class RenderSystem
{
public:
    static bool CheckDevice();
    static bool LogError(HRESULT hResult, const char* sFile, int nLine);
    static void Log(const char* sFormat, ...);
    static int Shutdown();
    static int ShutdownDevice();
    static HRESULT Init(HWND hWindow);
    static HRESULT InitDevice(UINT nAdapter);
    static HRESULT ApplySettings(RenderSettings* pSettings);
    static int CreateDeviceResources();
    static void SaveStencilBuffer();
    static int DestroyDeviceResources();
    static const char* FormatName(D3DFORMAT eFormat);

    static IDirect3D9* lpD3D;
    static RenderDevice* devices;
    static UINT device_count;
    static UINT iCurDev;
    static RenderDevice* pCurDev;
    static RenderSettings r_settings;
    static BOOL ResetDevice;
};
extern HWND ApplicationWindow;

#endif
