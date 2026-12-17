#ifndef _CPANELOPTIONS_H_
#define _CPANELOPTIONS_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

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

    static const unsigned int aButtonStrRefOptions[NUM_OPTIONS_BUTTONS];
    static const unsigned int aDescStrRefOptions[NUM_OPTIONS_BUTTONS];
    static int iLastKnownIndex;

    CGuiButton m_btnBack;                   // +212
    CGuiButton m_btnAccept;                 // +920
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

#endif
