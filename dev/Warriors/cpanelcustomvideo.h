///////////////////////////////////////////////////////////////////////////////
//  cpanelcustomvideo.h
//
//  The advanced video options: resolution, refresh rate, antialiasing and the
//  effects of the renderer.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELCUSTOMVIDEO_H_
#define _CPANELCUSTOMVIDEO_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"
#include "Lti/RenderSystem.h"

class CManagerWarriors;

// The rows of the panel.
enum VideoOption
{
    VIDEO_OPTION_ASPECT_RATIO = 0,
    VIDEO_OPTION_RESOLUTION,
    VIDEO_OPTION_REFRESH_RATE,
    VIDEO_OPTION_SOFT_SHADOWS,
    VIDEO_OPTION_ANTIALIASING,
    VIDEO_OPTION_BLOOM_LIGHTING,
    VIDEO_OPTION_FRAME_BUFFER_EFFECTS,
    VIDEO_OPTION_MOTION_TRAILS,
    VIDEO_OPTION_BRIGHTNESS,
    NUM_CUSTOM_VIDEO_OPTIONS
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCustomVideo
///////////////////////////////////////////////////////////////////////////////
class CPanelCustomVideo : public CGuiPanel
{
public:
    CPanelCustomVideo(CManagerWarriors* pManager);
    virtual ~CPanelCustomVideo();

    int GetVideoButtonValue(CGuiButton* pButton);
    CGuiButton* GetVideoValueButton(int nOption);
    void SetDefaults(BOOL bKeepAdapter);
    void ConfirmCancelChanges();

    void OnBrightness(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnAccept(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnDefaults(CGuiControl* pControl, long nParam);
    void OnButtonClick(CGuiControl* pControl, long nParam);
    void OnCancel(CGuiControl* pControl, long nParam);
    void OnMouseWheel(CGuiControl* pControl, long nParam)
    {
    }

    CGamePause m_cGamePause;                // +212
    BOOL m_bBothAspectRatios;                // +216
    CGuiListBox m_lbOptions;                // +220
    CGuiListBox m_lbValues;                 // +1576
    CGuiLabel m_lblTitle;                   // +2932
    CGuiLabel m_lblOptions;                 // +3428
    CGuiLabel m_lblSettings;                // +3924
    CGuiButton m_btnAccept;                 // +4420
    CGuiButton m_btnDefaults;               // +5128
    CGuiButton m_btnCancel;                 // +5836
    CGuiLabel m_lblArrowLeft;               // +6544
    CGuiLabel m_lblArrowRight;              // +7040
    int m_nNumOptions;                      // +7536
    RenderSettings m_cSettings;             // +7540
};

#endif
