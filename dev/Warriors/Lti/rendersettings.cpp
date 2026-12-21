///////////////////////////////////////////////////////////////////////////////
//  rendersettings.cpp
//
//  The render settings of the PC build.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "Lti/RenderSystem.h"
#include "Lti/SettingsSerializer.h"

#define RENDER_DEFAULT_WIDTH    640
#define RENDER_DEFAULT_HEIGHT   480
#define RENDER_DEFAULT_REFRESH  60

// The width that takes the smallest letters with a height of 768 or less
#define RENDER_WIDTH_1152       1152

extern float g_fFontScale;

// The letters are drawn smaller on a higher picture
inline void SetFontScale(UINT nWidth, UINT nHeight)
{
    if (nHeight <= 480)
        g_fFontScale = 0.89f;
    else if (nHeight <= 600)
        g_fFontScale = 0.85f;
    else if (nHeight <= 800 && nWidth != RENDER_WIDTH_1152)
        g_fFontScale = 0.75f;
    else
        g_fFontScale = 0.7f;
}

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
    SetFontScale(m_nWidth, m_nHeight);
}

// TODO 0x00596A50 RenderSettings::Save()
