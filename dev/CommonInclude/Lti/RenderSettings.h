#ifndef RENDERSETTINGS_H
#define RENDERSETTINGS_H

#include <d3d9.h>

// The device settings the render paths read.
struct RenderSettings
{
    RenderSettings();
    RenderSettings(const RenderSettings& cSettings);
    ~RenderSettings();

    void Load();
    void Save();
    static D3DFORMAT d3dDispFmt[2];

    UINT m_nAdapter;
    UINT m_nWidth;
    UINT m_nHeight;
    int m_nDisplayFormat;
    int m_nRefreshRate;
    bool m_bWindowed;
    bool m_bShowFPS;
    bool m_bSoftwareSkinning;
    bool m_bSoftShadows;
    bool m_bWidescreen;
    UINT m_nAntiAliasing;
    bool m_bBloomLighting;
    bool m_bFrameBufferEffects;
    bool m_bMotionTrails;
    bool m_bAllowAtiAntiAliasing;
};

#endif
