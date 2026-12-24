#ifndef __SWGUIPARTYSELECTION_H__
#define __SWGUIPARTYSELECTION_H__

#include "swgui.h"

#ifdef _XBOX

typedef CSWGuiButtonToggle CSWGuiPartySelectionButton;
#else
class CSWGuiPartySelectionButton : public CSWGuiRadioButton
{
public:
    CSWGuiPartySelectionButton();
    virtual ~CSWGuiPartySelectionButton();

    void SetSelected(BOOL bSelected);
    BOOL GetSelected();

    void SetPartyData(void* pData)
    {
        m_nIndex = (int)pData;
    }

    BOOL m_bPartySelected;
};
#endif

class CSWGuiPartySelectionData
{
public:
    ~CSWGuiPartySelectionData();

    CSWGuiPartySelectionButton m_btnNPC;
    CSWGuiLabel m_lblNotAvailable;
    CSWGuiLabel m_lblCharacter;
    unsigned long m_bSelectable : 1;
    unsigned long m_bSpawned : 1;
    unsigned long m_bForced : 1;
    int m_nPartyIndex;
    int m_nNPC;
};

class CSWGuiPartySelection : public CSWGuiPanel
{
public:
    enum
    {
        STRREF_CANNOT_CANCEL = 42405,
        STRREF_MUST_BE_MEMBER = 42406,
        STRREF_UNABLE_TO_JOIN = 42376,
        STRREF_CONFIRM_PARTY = 38328,
        STRREF_CONFIRM_SMALL_PARTY = 38329,
        STRREF_ACCEPT = 1073
    };
    CSWGuiPartySelection(CSWGuiManager* pManager);

    enum { MAX_SELECTED_NPCS = 2 };

    enum { STRREF_LEVEL = 32154 };
#ifdef _XBOX

    enum { RESTYPE_TXB = 3006 };
#endif

    enum LabelIndex
    {
        LABEL_TITLE = 0,
        LABEL_ADD_REMOVE = 2,
        LABEL_AVAILABLE = 3,
        LABEL_BEVEL_L = 4,
        LABEL_BEVEL_R = 5,
        LABEL_BEVEL_M = 6
    };

    virtual void HandleInputEvent(int nEvent, int nState);
    virtual void OnPanelAdded();
    virtual void OnPanelRemoved();

    void SetForcedNPC(int nFirstNPC, int nSecondNPC);
    void UpdateCount();
    void AcceptParty();
    void ConfirmPartySelection(CSWGuiControl* pControl);
    void SetAddRemoveLabel(BOOL bAdd);
    void OnToggled(CSWGuiControl* pControl);
    void OnDone(CSWGuiControl* pControl);
    void OnEnter(CSWGuiControl* pControl);
    // PC 0x0060E760
    void OnExit(CSWGuiControl*)
    {
    }
    void OnEnterDone(CSWGuiControl* pControl);

    int m_nInputClass;
    int m_nSelectedCount;
    BOOL m_bForcedNPC;
    BOOL m_bPlaySound;
    CExoString m_sRunScript;
    CSWGuiPartySelectionData m_aPartyMembers[9];
    CSWGuiLabel m_lblCount;
#ifdef _XBOX
    CSWGuiLabel m_lblBack;
    CSWGuiLabel m_lblB;
#endif
    CSWGuiButton m_btnDone;
    CSWGuiLabel m_lblNPCName;
    CSWGuiLabel m_lblNPCLevel;
    CSWGuiLabel m_lbl3D;
    CSWGuiLabel m_aLabels[7];
#ifndef _XBOX
    CSWGuiButton m_btnBack;
    CSWGuiButton m_btnAccept;
    CSWGuiControl* m_pSelectedControl;
#endif
};

#endif
