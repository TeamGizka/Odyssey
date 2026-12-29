///////////////////////////////////////////////////////////////////////////////
//  cguiamulet.cpp
//
//  The first panel of the amulet: every gem of the game on a page of
//  buttons and the open slots of the amulet beside it.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "cguiamulet.h"
#include "cguimanager.h"
#include "cpanelcombathealth.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "camulet.h"
#include "cgem.h"
#include "cinputtypemanager.h"

// The columns of gui_amulet.2da
#define GUI_AMULET_COLUMN_LEFT      1
#define GUI_AMULET_COLUMN_TOP       2
#define GUI_AMULET_COLUMN_WIDTH     3
#define GUI_AMULET_COLUMN_HEIGHT    4
#define GUI_AMULET_COLUMN_MOVE_TIME 5
#define GUI_AMULET_COLUMN_FADE_TIME 6

// Its rows
#define GUI_AMULET_ROW_AMULET       0
#define GUI_AMULET_ROW_AMULET_MODE  1
#define GUI_AMULET_ROW_BACKPACK_MODE 2

#define AMULET_FADE_STEP            0.1f
#define AMULET_FADE_TIME            0.125f

// The width of the frame round a gem of the page
#define AMULET_HILITE_BORDER        4

// The places of the amulet, of its slots and of the backpack in each mode
static int s_anAmuletExtent[4] = { 60, 108, 217, 269 };
static int s_anSlot1Extent[4] = { 160, 210, 20, 20 };
static int s_anSlot2Extent[4] = { 120, 125, 20, 20 };
static int s_anSlot3Extent[4] = { 60, 108, 20, 20 };
static int s_anSlot4Extent[4] = { 60, 108, 20, 20 };
static int s_anSlot5Extent[4] = { 60, 108, 20, 20 };
static int s_anSlot6Extent[4] = { 60, 108, 20, 20 };
static int s_anSlot7Extent[4] = { 60, 108, 20, 20 };
static int s_anSlot8Extent[4] = { 60, 108, 20, 20 };
static int s_anSlot9Extent[4] = { 60, 108, 20, 20 };
static int s_anBackpackExtents[CPanelAmulet::NUM_MODES][4] =
{
    { -277, 108, 277, 269 },
    { 0, 108, 277, 269 }
};

CPanelAmulet::CPanelAmulet(CManagerWarriors* pManager)
    : CGuiPanel(pManager), m_nMode(MODE_AMULET)
{
    m_pInputTypeManager = NULL;
    m_bStandAlone = FALSE;
    m_pAmulet = &g_pAppBase->GetCampaign()->GetPlayerCreature()->GetAmulet();
    InitStorage();
    Read2daInfo();

    StartLoadFromLayout("amulet");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblBackpack, "LabelBackpack", TRUE);
    InitControl(m_lblAmulet, "LabelAmulet", TRUE);
    m_lblAmulet.SetExtent(*(CGuiExtent*)s_anAmuletExtent);
    InitControl(m_lblInfoPopup, "LabelInfoPopup", TRUE);
    m_lblInfoPopup.SetEnabledFlag(FALSE);

    InitControl(m_ppInventoryButtons[0][0], "Button_1_1", TRUE);
    InitControl(m_ppInventoryButtons[0][1], "Button_1_2", TRUE);
    InitControl(m_ppInventoryButtons[0][2], "Button_1_3", TRUE);
    InitControl(m_ppInventoryButtons[0][3], "Button_1_4", TRUE);
    InitControl(m_ppInventoryButtons[0][4], "Button_1_5", TRUE);
    m_ppInventoryButtons[0][0].SetUserData(0);
    m_ppInventoryButtons[0][1].SetUserData(1);
    m_ppInventoryButtons[0][2].SetUserData(2);
    m_ppInventoryButtons[0][3].SetUserData(3);
    m_ppInventoryButtons[0][4].SetUserData(4);
    m_ppInventoryButtons[0][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[0][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[0][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[0][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[0][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[0][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[0][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[0][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[0][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[0][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[1][0], "Button_2_1", TRUE);
    InitControl(m_ppInventoryButtons[1][1], "Button_2_2", TRUE);
    InitControl(m_ppInventoryButtons[1][2], "Button_2_3", TRUE);
    InitControl(m_ppInventoryButtons[1][3], "Button_2_4", TRUE);
    InitControl(m_ppInventoryButtons[1][4], "Button_2_5", TRUE);
    m_ppInventoryButtons[1][0].SetUserData(5);
    m_ppInventoryButtons[1][1].SetUserData(6);
    m_ppInventoryButtons[1][2].SetUserData(7);
    m_ppInventoryButtons[1][3].SetUserData(8);
    m_ppInventoryButtons[1][4].SetUserData(9);
    m_ppInventoryButtons[1][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[1][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[1][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[1][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[1][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[1][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[1][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[1][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[1][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[1][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[2][0], "Button_3_1", TRUE);
    InitControl(m_ppInventoryButtons[2][1], "Button_3_2", TRUE);
    InitControl(m_ppInventoryButtons[2][2], "Button_3_3", TRUE);
    InitControl(m_ppInventoryButtons[2][3], "Button_3_4", TRUE);
    InitControl(m_ppInventoryButtons[2][4], "Button_3_5", TRUE);
    m_ppInventoryButtons[2][0].SetUserData(10);
    m_ppInventoryButtons[2][1].SetUserData(11);
    m_ppInventoryButtons[2][2].SetUserData(12);
    m_ppInventoryButtons[2][3].SetUserData(13);
    m_ppInventoryButtons[2][4].SetUserData(14);
    m_ppInventoryButtons[2][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[2][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[2][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[2][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[2][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[2][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[2][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[2][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[2][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[2][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[3][0], "Button_4_1", TRUE);
    InitControl(m_ppInventoryButtons[3][1], "Button_4_2", TRUE);
    InitControl(m_ppInventoryButtons[3][2], "Button_4_3", TRUE);
    InitControl(m_ppInventoryButtons[3][3], "Button_4_4", TRUE);
    InitControl(m_ppInventoryButtons[3][4], "Button_4_5", TRUE);
    m_ppInventoryButtons[3][0].SetUserData(15);
    m_ppInventoryButtons[3][1].SetUserData(16);
    m_ppInventoryButtons[3][2].SetUserData(17);
    m_ppInventoryButtons[3][3].SetUserData(18);
    m_ppInventoryButtons[3][4].SetUserData(19);
    m_ppInventoryButtons[3][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[3][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[3][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[3][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[3][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[3][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[3][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[3][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[3][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[3][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[4][0], "Button_5_1", TRUE);
    InitControl(m_ppInventoryButtons[4][1], "Button_5_2", TRUE);
    InitControl(m_ppInventoryButtons[4][2], "Button_5_3", TRUE);
    InitControl(m_ppInventoryButtons[4][3], "Button_5_4", TRUE);
    InitControl(m_ppInventoryButtons[4][4], "Button_5_5", TRUE);
    m_ppInventoryButtons[4][0].SetUserData(20);
    m_ppInventoryButtons[4][1].SetUserData(21);
    m_ppInventoryButtons[4][2].SetUserData(22);
    m_ppInventoryButtons[4][3].SetUserData(23);
    m_ppInventoryButtons[4][4].SetUserData(24);
    m_ppInventoryButtons[4][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[4][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[4][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[4][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[4][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[4][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[4][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[4][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[4][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[4][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[5][0], "Button_6_1", TRUE);
    InitControl(m_ppInventoryButtons[5][1], "Button_6_2", TRUE);
    InitControl(m_ppInventoryButtons[5][2], "Button_6_3", TRUE);
    InitControl(m_ppInventoryButtons[5][3], "Button_6_4", TRUE);
    InitControl(m_ppInventoryButtons[5][4], "Button_6_5", TRUE);
    m_ppInventoryButtons[5][0].SetUserData(25);
    m_ppInventoryButtons[5][1].SetUserData(26);
    m_ppInventoryButtons[5][2].SetUserData(27);
    m_ppInventoryButtons[5][3].SetUserData(28);
    m_ppInventoryButtons[5][4].SetUserData(29);
    m_ppInventoryButtons[5][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[5][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[5][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[5][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[5][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[5][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[5][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[5][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[5][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[5][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[6][0], "Button_7_1", TRUE);
    InitControl(m_ppInventoryButtons[6][1], "Button_7_2", TRUE);
    InitControl(m_ppInventoryButtons[6][2], "Button_7_3", TRUE);
    InitControl(m_ppInventoryButtons[6][3], "Button_7_4", TRUE);
    InitControl(m_ppInventoryButtons[6][4], "Button_7_5", TRUE);
    m_ppInventoryButtons[6][0].SetUserData(30);
    m_ppInventoryButtons[6][1].SetUserData(31);
    m_ppInventoryButtons[6][2].SetUserData(32);
    m_ppInventoryButtons[6][3].SetUserData(33);
    m_ppInventoryButtons[6][4].SetUserData(34);
    m_ppInventoryButtons[6][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[6][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[6][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[6][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[6][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[6][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[6][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[6][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[6][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[6][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[7][0], "Button_8_1", TRUE);
    InitControl(m_ppInventoryButtons[7][1], "Button_8_2", TRUE);
    InitControl(m_ppInventoryButtons[7][2], "Button_8_3", TRUE);
    InitControl(m_ppInventoryButtons[7][3], "Button_8_4", TRUE);
    InitControl(m_ppInventoryButtons[7][4], "Button_8_5", TRUE);
    m_ppInventoryButtons[7][0].SetUserData(35);
    m_ppInventoryButtons[7][1].SetUserData(36);
    m_ppInventoryButtons[7][2].SetUserData(37);
    m_ppInventoryButtons[7][3].SetUserData(38);
    m_ppInventoryButtons[7][4].SetUserData(39);
    m_ppInventoryButtons[7][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[7][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[7][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[7][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[7][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[7][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[7][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[7][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[7][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[7][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    InitControl(m_ppInventoryButtons[8][0], "Button_9_1", TRUE);
    InitControl(m_ppInventoryButtons[8][1], "Button_9_2", TRUE);
    InitControl(m_ppInventoryButtons[8][2], "Button_9_3", TRUE);
    InitControl(m_ppInventoryButtons[8][3], "Button_9_4", TRUE);
    InitControl(m_ppInventoryButtons[8][4], "Button_9_5", TRUE);
    m_ppInventoryButtons[8][0].SetUserData(40);
    m_ppInventoryButtons[8][1].SetUserData(41);
    m_ppInventoryButtons[8][2].SetUserData(42);
    m_ppInventoryButtons[8][3].SetUserData(43);
    m_ppInventoryButtons[8][4].SetUserData(44);
    m_ppInventoryButtons[8][0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[8][1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[8][2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[8][3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[8][4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectInventoryButton);
    m_ppInventoryButtons[8][0].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[8][1].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[8][2].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[8][3].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);
    m_ppInventoryButtons[8][4].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelAmulet::OnEnterButton);

    AddEvent(GUIEVENT_Y, this, (PFNGUIEVENT)&CPanelAmulet::OnSwitchModeButton);
    SetAmuletType(m_pAmulet->GetState());
    InitControl(m_lbCurrent, "ListBoxCurrent", TRUE);
    InitControl(m_lbSummary, "ListBoxSummary", TRUE);
    StopLoadFromLayout();

    SetActiveControl(m_pOpenButtons, FALSE);
    m_nOpenSlot = 0;
    m_nInventoryGem = 0;
    SetInventoryHighlight();
    UpdateAmuletIcons();
    SetMode(MODE_AMULET, FALSE, TRUE);
}

CPanelAmulet::~CPanelAmulet()
{
    ClearStorage();
    int nNumModes = m_lModes.num;
    for (int i = 0; i < nNumModes; i++)
    {
        delete m_lModes[i];
    }
    CPanelCombatHealth* pHealth = (CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH);
    if (pHealth != NULL)
    {
        pHealth->UpdateStats();
    }
    delete m_pInputTypeManager;
    m_pInputTypeManager = NULL;
}

void CPanelAmulet::InitStorage()
{
    m_ppInventoryButtons = new CGuiButton*[AMULET_NUM_GEM_ROWS];
    for (int nRow = 0; nRow < AMULET_NUM_GEM_ROWS; nRow++)
    {
        m_ppInventoryButtons[nRow] = new CGuiButton[AMULET_NUM_GEMS_IN_ROW];
    }
    m_pPermanentButtons = new CGuiButton[AMULET_NUM_PERMANENT_SLOTS];
    m_pOpenButtons = new CGuiButton[AMULET_NUM_OPEN_SLOTS];
}

void CPanelAmulet::ClearStorage()
{
    // only the first rows are given back, as many as a row has gems
    for (int nRow = 0; nRow < AMULET_NUM_GEMS_IN_ROW; nRow++)
    {
        delete[] m_ppInventoryButtons[nRow];
    }
    delete[] m_ppInventoryButtons;
    delete[] m_pPermanentButtons;
    m_pPermanentButtons = NULL;
    delete[] m_pOpenButtons;
    m_pOpenButtons = NULL;
}

void CPanelAmulet::Read2daInfo()
{
    C2DA* p2DA = new C2DA("gui_amulet", FALSE);
    if (!p2DA->Load2DArray())
    {
        return;
    }
    s_anAmuletExtent[0] = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET, GUI_AMULET_COLUMN_LEFT);
    s_anAmuletExtent[1] = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET, GUI_AMULET_COLUMN_TOP);
    s_anAmuletExtent[2] = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET, GUI_AMULET_COLUMN_WIDTH);
    s_anAmuletExtent[3] = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET, GUI_AMULET_COLUMN_HEIGHT);

    CModeInfo* pInfo = new CModeInfo;
    pInfo->m_cExtent.m_nLeft = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET_MODE, GUI_AMULET_COLUMN_LEFT);
    pInfo->m_cExtent.m_nTop = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET_MODE, GUI_AMULET_COLUMN_TOP);
    pInfo->m_cExtent.m_nWidth = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET_MODE, GUI_AMULET_COLUMN_WIDTH);
    pInfo->m_cExtent.m_nHeight = p2DA->GetINTEntry(GUI_AMULET_ROW_AMULET_MODE, GUI_AMULET_COLUMN_HEIGHT);
    p2DA->GetFLOATEntry(GUI_AMULET_ROW_AMULET_MODE, GUI_AMULET_COLUMN_MOVE_TIME, &pInfo->m_fMoveTime);
    p2DA->GetFLOATEntry(GUI_AMULET_ROW_AMULET_MODE, GUI_AMULET_COLUMN_FADE_TIME, &pInfo->m_fFadeTime);
    m_lModes.SetSize(NUM_MODES);
    m_lModes[MODE_AMULET] = pInfo;

    pInfo = new CModeInfo;
    pInfo->m_cExtent.m_nLeft = p2DA->GetINTEntry(GUI_AMULET_ROW_BACKPACK_MODE, GUI_AMULET_COLUMN_LEFT);
    pInfo->m_cExtent.m_nTop = p2DA->GetINTEntry(GUI_AMULET_ROW_BACKPACK_MODE, GUI_AMULET_COLUMN_TOP);
    pInfo->m_cExtent.m_nWidth = p2DA->GetINTEntry(GUI_AMULET_ROW_BACKPACK_MODE, GUI_AMULET_COLUMN_WIDTH);
    pInfo->m_cExtent.m_nHeight = p2DA->GetINTEntry(GUI_AMULET_ROW_BACKPACK_MODE, GUI_AMULET_COLUMN_HEIGHT);
    p2DA->GetFLOATEntry(GUI_AMULET_ROW_BACKPACK_MODE, GUI_AMULET_COLUMN_MOVE_TIME, &pInfo->m_fMoveTime);
    p2DA->GetFLOATEntry(GUI_AMULET_ROW_BACKPACK_MODE, GUI_AMULET_COLUMN_FADE_TIME, &pInfo->m_fFadeTime);
    m_lModes[MODE_BACKPACK] = pInfo;

    delete p2DA;
}

void CPanelAmulet::SetAmuletType(int nType)
{
    CExoString sButton("Button_Open_");
    for (int nSlot = 0; nSlot < AMULET_NUM_OPEN_SLOTS; nSlot++)
    {
        CExoString sTag = sButton + CExoString(nSlot + 1);
        InitControl(m_pOpenButtons[nSlot], sTag, TRUE);
        m_pOpenButtons[nSlot].SetEnabledFlag(FALSE);
        m_pOpenButtons[nSlot].SetUserData(nSlot);
    }
    switch (nType)
    {
    case 0:
    {
        InitControl(m_lblNoAmulet, "LabelNoAmulet", TRUE);
        CGuiExtent cExtent;
        cExtent.m_nLeft = 1;
        cExtent.m_nTop = 1;
        cExtent.m_nWidth = 638;
        cExtent.m_nHeight = 478;
        m_lblNoAmulet.SetExtent(cExtent);
        BringControlToFront(&m_lblNoAmulet);
        break;
    }
    case 3:
        m_pOpenButtons[3].SetEnabledFlag(TRUE);
        m_pOpenButtons[4].SetEnabledFlag(TRUE);
        m_pOpenButtons[3].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectOpenButton);
        m_pOpenButtons[4].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectOpenButton);
        SendControlToBack(&m_pOpenButtons[4]);
        SendControlToBack(&m_pOpenButtons[3]);
        // the first slots as well
    case 1:
    case 2:
        m_pOpenButtons[0].SetEnabledFlag(TRUE);
        m_pOpenButtons[1].SetEnabledFlag(TRUE);
        m_pOpenButtons[2].SetEnabledFlag(TRUE);
        m_pOpenButtons[0].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectOpenButton);
        m_pOpenButtons[1].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectOpenButton);
        m_pOpenButtons[2].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelAmulet::OnSelectOpenButton);
        if (nType == 3)
        {
            m_lblAmulet.m_cBorder.SetFillImage("ui_amulet_3");
        }
        else if (nType == 2)
        {
            m_lblAmulet.m_cBorder.SetFillImage("ui_amulet_2");
        }
        else if (nType == 1)
        {
            m_lblAmulet.m_cBorder.SetFillImage("ui_amulet_1");
        }
        break;
    }
}

void CPanelAmulet::SetInventoryHighlight()
{
    for (int nRow = 0; nRow < AMULET_NUM_GEM_ROWS; nRow++)
    {
        for (int nColumn = 0; nColumn < AMULET_NUM_GEMS_IN_ROW; nColumn++)
        {
            CheckInventoryForOneGem(nRow, nColumn, nRow * AMULET_NUM_GEMS_IN_ROW + nColumn);
        }
    }
}

void CPanelAmulet::UpdateAmuletIcons()
{
    for (int nSlot = 0; nSlot < AMULET_NUM_OPEN_SLOTS; nSlot++)
    {
        CResRef cIcon;
        if (m_pAmulet->m_pGems[nSlot] != NULL)
        {
            cIcon = CResRef(m_pAmulet->m_pGems[nSlot]->m_cIcon);
        }
        else
        {
            cIcon = "i_gemnone";
        }
        m_pOpenButtons[nSlot].m_cBorder.m_cParams.SetFillImage(cIcon);
        m_pOpenButtons[nSlot].m_cHilite.m_cParams.SetFillImage(cIcon);
    }
}

void CPanelAmulet::SetMode(eMode nMode, BOOL bAnimate, BOOL bForce)
{
    if (!bForce && m_nMode == nMode)
    {
        return;
    }
    float fMoveTime = 0.0f;
    float fFadeTime = 0.0f;
    float fFadeDelay = 0.0f;
    float fFadeFrom = 0.0f;
    float fFadeTo = 0.0f;
    if (bAnimate)
    {
        if (m_nMode == MODE_BACKPACK)
        {
            fFadeTime = m_lModes[MODE_BACKPACK]->m_fFadeTime;
            fMoveTime = m_lModes[MODE_BACKPACK]->m_fMoveTime;
        }
        else if (m_nMode == MODE_AMULET)
        {
            fFadeTime = m_lModes[MODE_AMULET]->m_fFadeTime;
            fMoveTime = m_lModes[MODE_AMULET]->m_fMoveTime;
        }
    }
    m_nMode = nMode;
    int nInfo = nMode == MODE_AMULET ? MODE_AMULET : MODE_BACKPACK;
    fFadeTime = bAnimate ? AMULET_FADE_TIME : 0.0f;
    if (nMode == MODE_BACKPACK)
    {
        CGuiExtent cFrom = m_lblBackpack.m_cExtent;
        CGuiExtent cTo = m_lModes[nInfo]->m_cExtent;
        m_lblBackpack.m_cEventScheduler.AddEventMove(cFrom, cTo, fMoveTime, 0.0f, GUI_EVENT_TYPE_APPEND);
        // the row is taken with the number of rows, the gem with the length of a row
        SetActiveControl(&m_ppInventoryButtons[m_nInventoryGem / AMULET_NUM_GEM_ROWS][m_nInventoryGem % AMULET_NUM_GEMS_IN_ROW], FALSE);
        fFadeTo = 1.0f;
        fFadeDelay += fMoveTime;
    }
    else if (nMode == MODE_AMULET)
    {
        CGuiExtent cFrom = m_lblBackpack.m_cExtent;
        CGuiExtent cTo = m_lModes[nInfo]->m_cExtent;
        m_lblBackpack.m_cEventScheduler.AddEventMove(cFrom, cTo, fMoveTime, fFadeTime, GUI_EVENT_TYPE_APPEND);
        SetActiveControl(&m_pOpenButtons[m_nOpenSlot], FALSE);
        fFadeFrom = 1.0f;
    }
    for (int nRow = 0; nRow < AMULET_NUM_GEM_ROWS; nRow++)
    {
        for (int nColumn = 0; nColumn < AMULET_NUM_GEMS_IN_ROW; nColumn++)
        {
            m_ppInventoryButtons[nRow][nColumn].AddEventFade(fFadeFrom, fFadeTo, AMULET_FADE_STEP, fFadeTime, fFadeDelay, GUI_EVENT_TYPE_APPEND);
        }
    }
}

void CPanelAmulet::OnSelectInventoryButton(CGuiControl* pControl, long nParam)
{
    CGuiButton* pButton = pControl->AsButton();
    if (pButton != NULL)
    {
        int nGem = pButton->GetUserData();
        m_nInventoryGem = nGem;
        EXOASSERT(FALSE);
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->MoveGemFromInventoryToAmulet(nGem, m_nOpenSlot))
        {
            SetMode(MODE_AMULET, TRUE, FALSE);
            UpdateAmuletIcons();
            SetInventoryHighlight();
        }
    }
}

void CPanelAmulet::OnSelectOpenButton(CGuiControl* pControl, long nParam)
{
    m_nOpenSlot = pControl->GetUserData();
    SetMode(MODE_BACKPACK, TRUE, FALSE);
}

void CPanelAmulet::OnSelectPermanentButton(CGuiControl* pControl, long nParam)
{
}

void CPanelAmulet::OnSwitchModeButton(CGuiControl* pControl, long nParam)
{
    if (m_nMode == MODE_BACKPACK)
    {
        SetMode(MODE_AMULET, TRUE, FALSE);
    }
    else if (m_nMode == MODE_AMULET)
    {
        SetMode(MODE_BACKPACK, TRUE, FALSE);
    }
}

void CPanelAmulet::OnEnterButton(CGuiControl* pControl, long nParam)
{
    if (pControl->AsButton() != NULL)
    {
        GetGemInfoString(pControl->GetUserData());
    }
}

void CPanelAmulet::OnExitButton(CGuiControl* pControl, long nParam)
{
}

// Shows whether the player has the gem: blue in the backpack, yellow in the
// amulet, red for none.
void CPanelAmulet::CheckInventoryForOneGem(int nRow, int nColumn, int nGem)
{
    CResRef cHilite;
    CResRef cIcon;
    BOOL bHasGem = FALSE;
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->CountGemsOfType(nGem) > 0)
    {
        cHilite = "blue";
        bHasGem = TRUE;
    }
    else if (m_pAmulet->GetGemCount(nGem) > 0)
    {
        cHilite = "yellow";
        bHasGem = TRUE;
    }
    else
    {
        cHilite = "red";
    }
    if (bHasGem)
    {
        if (g_pAppBase->m_pGemRepository != NULL)
        {
            CGem cGem;
            g_pAppBase->m_pGemRepository->GetGemByIndex(nGem, &cGem);
            cIcon = CResRef(cGem.m_cIcon);
        }
    }
    else
    {
        cIcon = "i_gemnone";
    }
    m_ppInventoryButtons[nRow][nColumn].m_cHilite.m_cParams.SetCornerImage(cHilite);
    m_ppInventoryButtons[nRow][nColumn].m_cHilite.m_cParams.SetEdgeImage(cHilite);
    m_ppInventoryButtons[nRow][nColumn].m_cHilite.m_cParams.m_nBorderDim = AMULET_HILITE_BORDER;
    m_ppInventoryButtons[nRow][nColumn].m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
    m_ppInventoryButtons[nRow][nColumn].m_cBorder.m_cParams.SetFillImage(cIcon);
    m_ppInventoryButtons[nRow][nColumn].m_cHilite.m_cParams.SetFillImage(cIcon);
}

void CPanelAmulet::SetAmuletInfo()
{
}

BOOL CPanelAmulet::GetGemInfoString(int nGem)
{
    CGem cGem;
    if (!g_pAppBase->m_pGemRepository->GetGemByIndex(nGem, &cGem))
    {
        return FALSE;
    }
    m_lbCurrent.ClearItems();
    CExoArrayList<CGuiControl*> lControls;
    lControls.SetSize(2);
    CGuiExtent cItem = m_lbCurrent.m_cItemExtent;
    CGuiLabel* pProto = (CGuiLabel*)m_lbCurrent.GetProtoItem();

    CGuiLabel* pLabel = new CGuiLabel;
    pLabel->Initialize(cItem, pProto);
    pLabel->m_cText.m_cParams.SetStrRef(cGem.m_nNameStrRef);
    CGuiExtent cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1) + 2 * pLabel->m_cBorder.GetBorderDim();
    pLabel->SetExtent(cExtent);
    lControls[0] = pLabel;

    pLabel = new CGuiLabel;
    pLabel->Initialize(cItem, pProto);
    pLabel->m_cText.m_cParams.SetStrRef(cGem.m_nDescStrRef);
    cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1) + 2 * pLabel->m_cBorder.GetBorderDim();
    pLabel->SetExtent(cExtent);
    lControls[1] = pLabel;

    m_lbCurrent.AddControls(lControls, TRUE, FALSE, TRUE, TRUE);
    return TRUE;
}

void CPanelAmulet::RemovePopupInfo()
{
}

void CPanelAmulet::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

void CPanelAmulet::SetAsStandAloneGUI()
{
    m_bStandAlone = TRUE;
    m_pManager->PushModalPanel(this);
    EXOASSERT(m_pInputTypeManager == NULL);
    m_pInputTypeManager = new CInputTypeManager(INPUT_TYPE_GUI);
}

void CPanelAmulet::HandleInputEvent(int nEvent, long nParam)
{
    if ((nEvent == GUIEVENT_BACK || nEvent == GUIEVENT_CANCEL) && nParam && m_bStandAlone)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AMULET);
    }
}
