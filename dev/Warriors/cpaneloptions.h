#ifndef _CPANELOPTIONS_H_
#define _CPANELOPTIONS_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"
#include "Lti/inputsettings.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpaneloptions.h
//
//  The options panels: the main options list and its pages.
///////////////////////////////////////////////////////////////////////////////

#define NUM_OPTIONS_BUTTONS         7
#define NUM_OPTIONS_BUTTONS_SHOWN   6

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptions
///////////////////////////////////////////////////////////////////////////////
class CPanelOptions : public CGuiPanel
{
public:
    CPanelOptions(CManagerWarriors* pManager);
    virtual ~CPanelOptions();

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam)
    {
    }
    void OnQuitConfirmation(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnYButton(CGuiControl* pControl, long nParam);

    static const unsigned int aButtonStrRefOptions[NUM_OPTIONS_BUTTONS];
    static const unsigned int aDescStrRefOptions[NUM_OPTIONS_BUTTONS];
    static int iLastKnownIndex;

    CGuiButton m_btnAccept;                 // +212
    CGuiButton m_btnBack;                   // +920
    CGuiLabel m_lblTitle;                   // +1628
    CGuiListBox m_lbOptions;                // +2124
    CGuiLabel m_lblDescription;             // +3480
    CGuiLabel m_lblHelp;                    // +3976
    CGuiLabel m_lblLegend;                  // +4472
    CGuiLabel m_lblOptions;                 // +4968
    CGamePause m_cGamePause;                // +5464
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptionsAudio
///////////////////////////////////////////////////////////////////////////////
#define NUM_AUDIO_OPTIONS           5

#define STRREF_OPTION_ON            147
#define STRREF_OPTION_OFF           148

class CPanelOptionsAudio : public CGuiPanel
{
public:
    CPanelOptionsAudio(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed)
    {
        CGuiPanel::Draw(fElapsed);
    }

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnCancelButton(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnResetSlider(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void OnScrollVal(CGuiControl* pControl, long nParam);
    void AdjustSlider(int nAmount, CGuiControl* pLabel, CGuiControl* pSlider);
    void ConfirmSaveChanges();
    void WriteOptions();

    static const unsigned int aButtonStrRefLabels[NUM_AUDIO_OPTIONS];
    static const unsigned int aButtonStrRefDescriptions[NUM_AUDIO_OPTIONS];

    CGuiLabel m_lblTitle;                   // +212
    CGuiListBox m_lbLabels;                 // +708
    CGuiListBox m_lbSliders;                // +2064
    CGuiLabel m_lblDescription;             // +3420
    CGuiLabel m_lblLegend;                  // +3916
    CGuiButton m_btnAccept;                 // +4412
    CGuiButton m_btnCancel;                 // +5120
    CGuiButton m_btnDefault;                // +5828
    CGuiLabel m_lblArrowLeft;               // +6536
    CGuiLabel m_lblArrowRight;              // +7032
    CGamePause m_cGamePause;                // +7528
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptionsVideo
///////////////////////////////////////////////////////////////////////////////
#define NUM_VIDEO_SCREENS           3
#define NUM_VIDEO_OPTIONS           1

class CPanelOptionsVideo : public CGuiPanel
{
public:
    CPanelOptionsVideo(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam)
    {
    }
    void OnDefault(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnScrollVal(CGuiControl* pControl, long nParam);
    void AdjustSlider(int nAmount, CGuiSlider* pSlider);
    void ConfirmSaveChanges();
    void WriteOptions();
    void InitScreensSetup();
    void CheckScreenScroll();
    void OnOkButton(CGuiControl* pControl, long nParam);
    void OnResetSlider(CGuiControl* pControl, long nParam);

    static const unsigned int aButtonStrRefLabels[NUM_VIDEO_OPTIONS];
    static const unsigned int aButtonStrRefDescriptions[NUM_VIDEO_OPTIONS];

    CGuiLabel m_lblTitle;                   // +212
    CGuiListBox m_lbToggle;                 // +708
    CGuiListBox m_lbLabels;                 // +2064
    CGuiSlider m_sldBright;                 // +3420
    CGuiLabel m_lblDescription;             // +4152
    CGuiButton m_btnAccept;                 // +4648
    CGuiButton m_btnCancel;                 // +5356
    CGuiButton m_btnDefault;                // +6064
    CGuiLabel m_lblLegend;                  // +6772
    CExoArrayList<CGuiLabel> m_lScreens;    // +7268
    CGuiLabel m_lblArrowLeft;               // +7280
    CGuiLabel m_lblArrowRight;              // +7776
    CGamePause m_cGamePause;                // +8272
    int m_nScreenScroll;                    // +8276
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptionsDifficulty
///////////////////////////////////////////////////////////////////////////////
#define NUM_DIFFICULTY_OPTIONS      2
#define NUM_DIFFICULTY_SETTINGS     4

#define STRREF_JADE_MASTER_LOCKED   0x1FC9A
#define STRREF_JADE_MASTER_ACTIVE   0x1FCEA
#define STRREF_JADE_MASTER_SAVED    0x1FCEB

class CPanelOptionsDifficulty : public CGuiPanel
{
public:
    CPanelOptionsDifficulty(CManagerWarriors* pManager);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnOkButton(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam)
    {
    }
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnMouseWheel(CGuiControl* pControl, long nParam);
    void OnX(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void AdjustSlider(int nAmount, CGuiControl* pControl);
    void ShowMessage(unsigned long nStrRef);
    void ConfirmSaveChanges();
    void WriteOptions();

    static const unsigned int aStrRefDifficulty[NUM_DIFFICULTY_SETTINGS];
    static const unsigned int aButtonStrRefLabels[NUM_DIFFICULTY_OPTIONS];
    static const unsigned int aButtonStrRefDescriptions[NUM_DIFFICULTY_OPTIONS * NUM_DIFFICULTY_SETTINGS];

    CGuiButton m_btnAccept;                 // +212
    CGuiButton m_btnCancel;                 // +920
    CGuiButton m_btnDefault;                // +1628
    CGuiLabel m_lblArrowLeft;               // +2336
    CGuiLabel m_lblArrowRight;              // +2832
    CGuiLabel m_lblTitle;                   // +3328
    CGuiListBox m_lbLabels;                 // +3824
    CGuiListBox m_lbDifficulty;             // +5180
    CGuiLabel m_lblDescription;             // +6536
    CGuiLabel m_lblLegend;                  // +7032
    CGamePause m_cGamePause;                // +7528
    BOOL m_bDifficultyLocked;                // +7532
    BOOL m_bDebugJadeMaster;                 // +7536
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptionsFeedback
///////////////////////////////////////////////////////////////////////////////
#define NUM_FEEDBACK_OPTIONS        3

class CPanelOptionsFeedback : public CGuiPanel
{
public:
    CPanelOptionsFeedback(CManagerWarriors* pManager);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnDefaultButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam)
    {
    }
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnListUp(CGuiControl* pControl, long nParam);
    void OnListDown(CGuiControl* pControl, long nParam);
    void ModSubtitleText(int nAmount);
    void ConfirmSaveChanges();
    void WriteOptions();
    void AdjustSlider(int, CGuiSlider*);
    void ModDamageText(int);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnOkButton(CGuiControl* pControl, long nParam);
    void OnResetSlider(CGuiControl* pControl, long nParam);

    static const unsigned int aButtonStrRefLabels[NUM_FEEDBACK_OPTIONS];
    static const unsigned int aButtonStrRefDescriptions[NUM_FEEDBACK_OPTIONS];

    CGuiButton m_btnAccept;                 // +212
    CGuiButton m_btnCancel;                 // +920
    CGuiButton m_btnDefault;                // +1628
    CGuiLabel m_lblArrowLeft;               // +2336
    CGuiLabel m_lblArrowRight;              // +2832
    CGuiLabel m_lblTitle;                   // +3328
    CGuiListBox m_lbToggle;                 // +3824
    CGuiListBox m_lbLabels;                 // +5180
    CGuiLabel m_lblDescription;             // +6536
    CGuiLabel m_lblLegend;                  // +7032
    CGuiLabel m_lblSubtitle;                // +7528
    CGamePause m_cGamePause;                // +8024
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelOptionsControl
///////////////////////////////////////////////////////////////////////////////
#define NUM_CONTROL_OPTIONS         5

class CPanelOptionsControl : public CGuiPanel
{
public:
    CPanelOptionsControl(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnOkButton(CGuiControl* pControl, long nParam);
    void OnSaveAndExit(CGuiControl* pControl, long nParam);
    void OnExitNoSave(CGuiControl* pControl, long nParam);
    void OnControlSelect(CGuiControl* pControl, long nParam);
    void OnDefault(CGuiControl* pControl, long nParam);
    void OnKBMSScreen(CGuiControl* pControl, long nParam);
    void OnContScreen(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void GetOptionText(int nOption, char* pText);
    void ConfirmSaveChanges();
    void WriteOptions();

    static const unsigned int aButtonStrRefLabels[NUM_CONTROL_OPTIONS];
    static const unsigned int aButtonStrRefDescriptions[NUM_CONTROL_OPTIONS];

    CGuiLabel m_lblTitle;                   // +212
    CGuiListBox m_lbToggle;                 // +708
    CGuiListBox m_lbLabels;                 // +2064
    CGuiLabel m_lblDescription;             // +3420
    CGuiLabel m_lblLegend;                  // +3916
    CGuiLabel m_lblArrowRight;              // +4412
    CGuiLabel m_lblArrowLeft;               // +4908
    CGuiButton m_btnCancel;                 // +5404
    CGuiButton m_btnAccept;                 // +6112
    CGuiButton m_btnDefault;                // +6820
    CGuiButton m_btnKBMS;                   // +7528
    CGuiButton m_btnCont;                   // +8236
    CGamePause m_cGamePause;                // +8944
    InputSettings m_cInputSettings;         // +8948
};

#endif
