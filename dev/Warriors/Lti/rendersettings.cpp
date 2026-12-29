///////////////////////////////////////////////////////////////////////////////
//  rendersettings.cpp
//  The render settings of the PC build.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "Lti/RenderSystem.h"
#include "../cgui.h"
#include "Lti/SettingsSerializer.h"

#define RENDER_DEFAULT_WIDTH    640
#define RENDER_DEFAULT_HEIGHT   480
#define RENDER_DEFAULT_REFRESH  60

// The width that takes the smallest letters with a height of 768 or less
#define RENDER_WIDTH_1152       1152

extern float g_fFontScale;

D3DFORMAT RenderSettings::d3dDispFmt[2] = { D3DFMT_R5G6B5, D3DFMT_X8R8G8B8 };

// PC 0x00596800
RenderSettings::RenderSettings()
{
    m_nAdapter = 0;
    m_nWidth = RENDER_DEFAULT_WIDTH;
    m_nHeight = RENDER_DEFAULT_HEIGHT;
    m_nDisplayFormat = 1;
    m_nRefreshRate = RENDER_DEFAULT_REFRESH;
    m_bWindowed = false;
    m_bShowFPS = false;
    m_bSoftwareSkinning = false;
    m_bSoftShadows = true;
    m_bWidescreen = false;
    m_nAntiAliasing = 0;
    m_bBloomLighting = true;
    m_bFrameBufferEffects = true;
    m_bMotionTrails = true;
    m_bAllowAtiAntiAliasing = false;
}

RenderSettings::RenderSettings(const RenderSettings& cSettings)
{
    m_nAdapter = cSettings.m_nAdapter;
    m_nWidth = cSettings.m_nWidth;
    m_nHeight = cSettings.m_nHeight;
    m_nDisplayFormat = cSettings.m_nDisplayFormat;
    m_nRefreshRate = cSettings.m_nRefreshRate;
    m_bWindowed = cSettings.m_bWindowed;
    m_bShowFPS = cSettings.m_bShowFPS;
    m_bSoftwareSkinning = cSettings.m_bSoftwareSkinning;
    m_bSoftShadows = cSettings.m_bSoftShadows;
    m_bWidescreen = cSettings.m_bWidescreen;
    m_nAntiAliasing = cSettings.m_nAntiAliasing;
    m_bBloomLighting = cSettings.m_bBloomLighting;
    m_bFrameBufferEffects = cSettings.m_bFrameBufferEffects;
    m_bMotionTrails = cSettings.m_bMotionTrails;
    m_bAllowAtiAntiAliasing = cSettings.m_bAllowAtiAntiAliasing;
}

RenderSettings::~RenderSettings()
{
}

// PC 0x00596850
void RenderSettings::Load()
{
    m_nAdapter = SettingsSerializer::GetSetting("Render", "D3DAdapter", 0, false, false);
    m_nWidth = SettingsSerializer::GetSetting("Render", "ScrW", RENDER_DEFAULT_WIDTH, false, false);
    m_nHeight = SettingsSerializer::GetSetting("Render", "ScrH", RENDER_DEFAULT_HEIGHT, false, false);
    m_nDisplayFormat = SettingsSerializer::GetSetting("Render", "DispFmt", 1, false, false);
    m_nRefreshRate = SettingsSerializer::GetSetting("Render", "RefreshRate", RENDER_DEFAULT_REFRESH, false, false);
    m_bWindowed = SettingsSerializer::GetSetting("Render", "Windowed", 0, false, false) != 0;
    m_bShowFPS = SettingsSerializer::GetSetting("Debug", "ShowFPS", 0, false, false) != 0;
    m_bSoftwareSkinning = SettingsSerializer::GetSetting("Render", "SkinSW", 0, false, false) != 0;
    m_bSoftShadows = SettingsSerializer::GetSetting("Render", "SoftShadows", 1, false, false) != 0;
    m_bWidescreen = SettingsSerializer::GetSetting("Render", "Widescreen", 0, false, false) != 0;
    m_nAntiAliasing = SettingsSerializer::GetSetting("Render", "FSAA", 0, false, false);
    m_bBloomLighting = SettingsSerializer::GetSetting("Render", "BloomLighting", 1, false, false) != 0;
    m_bFrameBufferEffects = SettingsSerializer::GetSetting("Render", "FrameBufferFx", 1, false, false) != 0;
    m_bMotionTrails = SettingsSerializer::GetSetting("Render", "FocusTrails", 1, false, false) != 0;
    m_bAllowAtiAntiAliasing = SettingsSerializer::GetSetting("Render", "AllowAtiFSAA", 0, false, false) != 0;
    // The letters are drawn smaller on a higher picture
    if (m_nHeight <= 480)
        g_fFontScale = 0.89f;
    else if (m_nHeight <= 600)
        g_fFontScale = 0.85f;
    else if (m_nHeight <= 800 && m_nWidth != RENDER_WIDTH_1152)
        g_fFontScale = 0.75f;
    else
        g_fFontScale = 0.7f;
}

// PC 0x00596A50
void RenderSettings::Save()
{
    SettingsSerializer::WriteSetting("Render", "D3DAdapter", m_nAdapter, false);
    SettingsSerializer::WriteSetting("Render", "ScrW", m_nWidth, false);
    SettingsSerializer::WriteSetting("Render", "ScrH", m_nHeight, false);
    SettingsSerializer::WriteSetting("Render", "DispFmt", m_nDisplayFormat, false);
    SettingsSerializer::WriteSetting("Render", "RefreshRate", m_nRefreshRate, false);
    SettingsSerializer::WriteSetting("Render", "Windowed", m_bWindowed ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Debug", "ShowFPS", m_bShowFPS ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Render", "SkinSW", m_bSoftwareSkinning ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Render", "SoftShadows", m_bSoftShadows ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Render", "Widescreen", m_bWidescreen ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Render", "FSAA", m_nAntiAliasing, false);
    SettingsSerializer::WriteSetting("Render", "BloomLighting", m_bBloomLighting ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Render", "FrameBufferFx", m_bFrameBufferEffects ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Render", "FocusTrails", m_bMotionTrails ? 1 : 0, false);
    SettingsSerializer::WriteSetting("Render", "AllowAtiFSAA", m_bAllowAtiAntiAliasing ? 1 : 0, false);
    if (m_nHeight <= 480)
        g_fFontScale = 0.89f;
    else if (m_nHeight <= 600)
        g_fFontScale = 0.85f;
    else if (m_nHeight <= 800 && m_nWidth != RENDER_WIDTH_1152)
        g_fFontScale = 0.75f;
    else
        g_fFontScale = 0.7f;
    ClipCursor(NULL);
    CGuiManager::m_MouseInfo.HideMouseCursor();
    CGuiManager::m_MouseInfo.ShowMouseCursor();
    RECT cScreen;
    cScreen.left = cScreen.top = 0;
    cScreen.right = m_nWidth;
    cScreen.bottom = m_nHeight;
    ClipCursor(&cScreen);
}
