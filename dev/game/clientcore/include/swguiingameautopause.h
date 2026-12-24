#ifndef __SWGUIINGAMEAUTOPAUSE_H__
#define __SWGUIINGAMEAUTOPAUSE_H__

class CResGFF;
class CResStruct;
class CSWGuiControl;
class CSWGuiExtent;
class CSWGuiManager;
#include "exobase.h"
#include "swgui.h"
#include "swguicontrol.h"
#include "swguioptions.h"

class CSWGuiInGameAutoPause : public CSWGuiPanel
{
public:
    enum
    {
        STRREF_DESC_END_ROUND = 42445,
        STRREF_DESC_ENEMY_SIGHTED = 42446,
#ifdef _XBOX
        STRREF_DESC_HORIZ_MENU = 42448,
        STRREF_DESC_VERT_MENU = 42449,
        STRREF_DESC_TRIGGERS = 42480,
#else
        STRREF_DESC_MINE_SIGHTED = 49117,
        STRREF_DESC_ACTION_MENU = 48416,
        STRREF_DESC_TARGET_CHANGE = 48214,
#endif
        STRREF_DESC_PARTY_KILLED = 42447
    };
    CSWGuiInGameAutoPause(CSWGuiManager* pManager);

    virtual void HandleInputEvent(int nEvent, int nState);

    void SetupOptions();
    void ClosePanel();
    void SaveOptions();
    void OnDefault(CSWGuiControl* pControl);
    void SetDescription(unsigned long nStrRef);
    void OnEnterSlot(CSWGuiControl* pControl);

    CSWGuiOptionsCheckbox m_aCheckboxes[6];
#ifdef _XBOX
    CSWGuiLabel m_lblA; CSWGuiLabel m_lblB; CSWGuiLabel m_lblSelect; CSWGuiLabel m_lblBack; CSWGuiLabel m_lblRAnalog; CSWGuiLabel m_lblDescription; CSWGuiLabel m_lblTitle; CSWGuiListBox m_lbxDetails;
#else
    CSWGuiLabel m_lblDescription; CSWGuiLabel m_lblTitle; CSWGuiButton m_btnBack; CSWGuiButton m_btnDefault; CSWGuiListBox m_lbxDetails;
#endif
};

#endif
