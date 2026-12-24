#ifndef __SWGUIPARTYSELECTION_H__
#define __SWGUIPARTYSELECTION_H__

#include "swgui.h"

class CSWCCreature;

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
    CSWGuiPartySelectionData();
    ~CSWGuiPartySelectionData();

    CSWCCreature* m_pCreature;
    CSWGuiPartySelectionButton m_btnNPC;
    CSWGuiLabel m_lblNotAvailable;
    CSWGuiLabel m_lblCharacter;
    unsigned long m_bSelectable : 1;
    unsigned long m_bSpawned : 1;
    unsigned long m_bForced : 1;
    int m_nPartyIndex;
    int m_nNPC;
    BOOL m_bHidden;
};

class CSWGuiPartySelection : public CSWGuiPanel
{
public:
    CSWGuiPartySelection(CSWGuiManager* pManager);

    enum { MAX_SELECTED_NPCS = 2 };

    enum
    {
        NPC_ATTON = 0,
        NPC_BAO_DUR = 1,
        NPC_CANDEROUS = 2,
        NPC_G0T0 = 3,
        NPC_HANDMAIDEN = 4,
        NPC_HK_47 = 5,
        NPC_KREIA = 6,
        NPC_MIRA = 7,
        NPC_T3_M4 = 8,
        NPC_VISAS = 9,
        NPC_HANHARR = 10,
        NPC_DISCIPLE = 11
    };

    enum
    {
        STRREF_AVAILABLE_SLOTS = 1564,
        STRREF_LEVEL = 32154,
        STRREF_CONFIRM_PARTY = 38328,
        STRREF_CONFIRM_SMALL_PARTY = 38329,
        STRREF_ADD = 38455,
        STRREF_REMOVE = 38456,
        STRREF_UNABLE_TO_JOIN = 42376,
        STRREF_CANNOT_CANCEL = 42405,
        STRREF_MUST_BE_MEMBER = 42406,
        STRREF_UNABLE_TO_LEAVE = 108425,
        STRREF_CANNOT_CHANGE_PARTY = 108426,
        STRREF_CANNOT_CHANGE_COMBAT = 126692,
        STRREF_CANNOT_CHANGE_UNCONSCIOUS = 126693
    };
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
    void UpdateVisibleCharacters();
    void AcceptParty(BOOL bCancelled);
    void ConfirmPartySelection(CSWGuiControl* pControl);
    void SetAddRemoveLabel(BOOL bAdd);
    void OnToggled(CSWGuiControl* pControl);
    void OnDone(CSWGuiControl* pControl);
    void OnEnter(CSWGuiControl* pControl);
#ifdef _XBOX
    // PC 0x005EE1C0 GOG 0x005EE1A0
    void OnExit(CSWGuiControl* pControl);
#else
    void OnExit(CSWGuiControl* pControl);
#endif

    int m_nInputClass;
    int m_nSelectedCount;
    BOOL m_bForcedNPC;
    BOOL m_bPlaySound;
    BOOL m_bAllowCancel;
    CExoString m_sRunScript;
    CSWGuiPartySelectionData m_aPartyMembers[12];
    CSWGuiLabel m_lblCount;
#ifndef _XBOX
    CSWGuiButton m_btnDone;
#endif
    CSWGuiLabel m_lblNPCName;
    CSWGuiLabel m_lblNPCLevel;
    CSWGui3DSceneView m_lbl3D;
    CSWGuiLabel m_aLabels[7];
#ifdef _XBOX
    CSWGuiLabel m_lblBack;
    CSWGuiLabel m_lblB;
    CSWGuiLabel m_alblBar[6];
    Vector m_vLabelColor0;
    Vector m_vLabelColor1;
    Vector m_vLabelColor2;
    CSWGuiLabel m_lblStart;
    CSWGuiLabel m_lblExit;
    BOOL m_bCanChangeParty;
    unsigned long m_nCannotChangeStrRef;
    BOOL m_bPartyAccepted;
    BOOL m_bSwitchingPanel;
#else
    CSWGuiButton m_btnBack;
    CSWGuiButton m_btnAccept;
    CSWGuiPartySelectionData* m_pSelectedData;
    CSWGuiLabel m_alblBar[5];
    CSWGuiLabel m_lblNameBack;
    BOOL m_bCanChangeParty;
    unsigned long m_nCannotChangeStrRef;
#endif
    void OnEnterDone(CSWGuiControl*);
};

#endif
