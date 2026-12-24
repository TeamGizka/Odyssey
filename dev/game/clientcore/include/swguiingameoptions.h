#ifndef __SWGUIINGAMEOPTIONS_H__
#define __SWGUIINGAMEOPTIONS_H__

#include "swguicontrol.h"
#include "swgui.h"
class CClientExoAppInternal;
class CSWGuiControl;
class CSWGuiManager;

class CSWGuiInGameOptions : public CSWGuiPanel
{
public:
    enum
    {
        STRREF_CONFIRM_QUIT = 42348,
        STRREF_DESC_LOAD_GAME = 42300,
        STRREF_DESC_SAVE_GAME = 42301,
#ifdef _XBOX
        STRREF_DESC_GAMEPLAY = 42273,
        STRREF_DESC_FEEDBACK = 42274,
        STRREF_DESC_AUTOPAUSE = 42275,
        STRREF_DESC_SOUND = 42276,
#else
        STRREF_DESC_GAMEPLAY = 48006,
        STRREF_DESC_FEEDBACK = 48537,
        STRREF_DESC_AUTOPAUSE = 48572,
        STRREF_DESC_SOUND = 48012,
        STRREF_DESC_GRAPHICS = 48010,
#endif
        STRREF_DESC_QUIT = 42302
    };
#ifdef _XBOX
    CSWGuiButton m_aOptions[7];
#else
    CSWGuiButton m_aOptions[8];
    CSWGuiButton m_btnResume;
#endif
    CSWGuiLabel m_lblTitle;
    CSWGuiLabel m_lblDescription;
    CSWGuiLabel m_lblA;
    CSWGuiLabel m_lblSelect;
    CSWGuiLabel m_lblStart;
    CSWGuiLabel m_lblExit;
    CSWGuiLabel m_lblScrollIcon;
    CSWGuiListBox m_lbDescription;
#ifndef _XBOX
    CSWGuiButton m_btnExit;
#endif
    virtual void OnPanelRemoved();
    void OnLoadGame(CSWGuiControl*);
    void OnSaveGame(CSWGuiControl*);
    void OnGameplay(CSWGuiControl*);
    void OnFeedback(CSWGuiControl*);
    void OnAutopause(CSWGuiControl*);
#ifndef _XBOX
    void OnGraphics(CSWGuiControl*);
#endif
    void OnSound(CSWGuiControl*);
    void ReallyQuit(CSWGuiControl*);
    virtual void HandleInputEvent(int, int);
    void SetDescription(unsigned long);
    virtual void OnPanelAdded();
    void OnQuit(CSWGuiControl*);
    void OnEnterSlot(CSWGuiControl*);
    void SetActiveButton(int);
    CSWGuiInGameOptions(CSWGuiManager*);
};

#endif
