///////////////////////////////////////////////////////////////////////////////
//  cpanelcontroldisplay.cpp
//
//  The panels that show and change the keys and the controller buttons.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "exobase.h"
#include "exotlktable.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cappbase.h"
#include "cpanelcontroldisplay.h"

#define STRREF_YES                  35200
#define STRREF_NO                   35201
#define STRREF_CONFIRM_SAVE         106991
#define STRREF_ALREADY_BOUND        130654
#define STRREF_UNKNOWN_BUTTON       130658
#define STRREF_STYLES               130694
#define STRREF_NO_JOYSTICK          130120
#define STRREF_CANNOT_REBIND        130670
#define STRREF_PRESS_BUTTON         130121
#define STRREF_PRESS_LEFT_RIGHT     130689
#define STRREF_BUTTON_OR_TRIGGERS   130690
#define STRREF_DPAD                 130695
#define STRREF_CANNOT_CHANGE        130696

const STRREF CPanelControlDisplay::STRREF_SELECT_ACTION = 130649;
const STRREF CPanelControlDisplay::STRREF_PRESS_KEY_OR_MOUSE = 130650;
const STRREF CPanelControlDisplay::STRREF_PRESS_KEY = 130651;
const STRREF CPanelControlDisplay::STRREF_NOT_BOUND = 130652;
const STRREF CPanelControlDisplay::STRREF_BOUND = 130653;
const STRREF CPanelControllerDisplay::STRREF_SELECT_ACTION = 130649;
const STRREF CPanelControllerDisplay::STRREF_PRESS_KEY_OR_MOUSE = 130656;
const STRREF CPanelControllerDisplay::STRREF_PRESS_KEY = 130657;
const STRREF CPanelControllerDisplay::STRREF_NOT_BOUND = 130652;
const STRREF CPanelControllerDisplay::STRREF_BOUND = 130653;

// The actions whose keys stay as they are.
#define ACTION_FIXED_1              13
#define ACTION_FIXED_2              29

// Only these actions can have a mouse button.
#define ACTION_FIRST_MOUSE          4
#define ACTION_LAST_MOUSE           11

// The action that shows the fight styles, only bound with its option.
#define ACTION_KEY_STYLES           35
#define ACTION_JOYSTICK_STYLES      19
#define INPUT_OPTION_STYLES         5

// The mouse buttons follow the 256 keys.
#define FIRST_MOUSE_KEY             256

#define NUM_KEY_ROWS                35
#define NUM_CONTROLLER_ROWS         16

// The rows of the controller list: four axes, two sticks, then the buttons.
#define ROW_LAST_AXIS               3
#define ROW_FIRST_BUTTON            6
#define ROW_TRIGGERS                14
#define ROW_DPAD                    15
#define NUM_AXIS_ACTIONS            4

// The size of the panels on the screen, 1 as built.
extern float g_ScrYScale;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

static int ScaleToGui(int nSize)
{
    return (int)(nSize * g_ScrYScale + 0.5f);
}

// The row of the list is an action; four actions have no row.
static int RowToAction(int nRow)
{
    return nRow >= ROW_FIRST_BUTTON ? nRow + NUM_AXIS_ACTIONS : nRow;
}

// PC 0x00547980
CPanelControlDisplay::CPanelControlDisplay(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_nReserved26476(1),
      m_cInputType(INPUT_TYPE_GUI)
{
    m_cSettings = g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings;
    CGuiExtent cActionExtent;
    CGuiExtent cKeyExtent1;
    CGuiExtent cKeyExtent2;
    CExoArrayList<CGuiControl*> lKeys1;
    CExoArrayList<CGuiControl*> lKeys2;
    CExoArrayList<CGuiControl*> lActions;

    StartLoadFromLayout("lti_kbms_cfg");
    InitControl(m_lbAction, "ListBoxAction", TRUE);
    InitControl(m_lbKeys[0], "ListBoxKey1", TRUE);
    InitControl(m_lbKeys[1], "ListBoxKey2", TRUE);
    InitControl(m_lblBG, "LabelBG", TRUE);
    InitControl(m_lblAction, "LabelAction", TRUE);
    InitControl(m_lblKey1, "LabelKey1", TRUE);
    InitControl(m_lblKey2, "LabelKey2", TRUE);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblDirections, "LabelDirections", TRUE);
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::ConfirmSaveChanges);
    m_btnAccept.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::ConfirmSaveChanges);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    m_btnCancel.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    m_btnCancel.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    m_btnDefault.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnSetDefault);
    m_btnDefault.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnSetDefault);
    cActionExtent = m_lbAction.m_cItemExtent;
    cKeyExtent1 = m_lbKeys[0].m_cItemExtent;
    cKeyExtent2 = m_lbKeys[1].m_cItemExtent;
    CGuiLabelHilight* pActionProto = (CGuiLabelHilight*)m_lbAction.GetProtoItem();
    CGuiButton* pKeyProto1 = (CGuiButton*)m_lbKeys[0].GetProtoItem();
    CGuiButton* pKeyProto2 = (CGuiButton*)m_lbKeys[1].GetProtoItem();
    m_lbKeys[0].AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    m_lbKeys[0].AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbKeys[1].AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    m_lbKeys[1].AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
    m_lbAction.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbKeys[0].AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbKeys[1].AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_SCROLL_UP, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_SCROLL_DOWN, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelControlDisplay::OnMouseChangeItem);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelControlDisplay::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelControlDisplay::OnPageDown);
    unsigned int nPadding = ScaleToGui(m_lbKeys[0].m_nPadding);
    unsigned int nNumActions = NUM_KEY_ROWS;
    m_nNumActions = nNumActions;
    lActions.SetSize(nNumActions);
    lKeys1.SetSize(nNumActions);
    lKeys2.SetSize(nNumActions);
    for (unsigned int nAction = 0; nAction <= NUM_KEY_ROWS - 1; nAction++)
    {
        CGuiLabelHilight* pLabel = new CGuiLabelHilight();
        pLabel->Initialize(cActionExtent, pActionProto);
        char szAction[128];
        m_cSettings.GetActionName(nAction, szAction);
        pLabel->m_cText.m_cParams.SetText(szAction);
        cActionExtent.m_nHeight = ScaleToGui(15);
        pLabel->SetExtent(cActionExtent);
        lActions[nAction] = pLabel;
        char szName[80];
        CGuiButton* pKey1 = new CGuiButton();
        pKey1->Initialize(cKeyExtent1, pKeyProto1);
        pKey1->SetActive(FALSE);
        m_cSettings.GetKeySettingName(nAction, 1, szName);
        pKey1->m_cText.m_cParams.SetText(szName);
        cKeyExtent1.m_nHeight = cActionExtent.m_nHeight - nPadding;
        pKey1->SetExtent(cKeyExtent1);
        lKeys1[nAction] = pKey1;
        CGuiButton* pKey2 = new CGuiButton();
        pKey2->Initialize(cKeyExtent2, pKeyProto2);
        pKey2->SetActive(FALSE);
        m_cSettings.GetKeySettingName(nAction, 2, szName);
        pKey2->m_cText.m_cParams.SetText(szName);
        cKeyExtent2.m_nHeight = cActionExtent.m_nHeight - nPadding;
        pKey2->SetExtent(cKeyExtent2);
        lKeys2[nAction] = pKey2;
        pKey1->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnSelect);
        pKey2->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnSelect);
    }
    StopLoadFromLayout();
    STR_RES cText;
    g_pExoBase->GetTlkTable()->Fetch(STRREF_NOT_BOUND, cText, 0, FALSE, TRUE);
    m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnSelect);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControlDisplay::OnOk);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelControlDisplay::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelControlDisplay::OnDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnRight);
    m_lbAction.AddControls(lActions, TRUE, FALSE, FALSE, TRUE);
    m_lbKeys[0].AddControls(lKeys1, TRUE, FALSE, FALSE, TRUE);
    m_lbKeys[1].AddControls(lKeys2, TRUE, FALSE, FALSE, TRUE);
    m_lbAction.SetIgnoreMouse(FALSE);
    m_lbAction.SetSelectedControl(-1, FALSE);
    m_lbKeys[0].SetIgnoreMouse(FALSE);
    m_lbKeys[0].SetSelectedControl(-1, FALSE);
    m_lbKeys[1].SetIgnoreMouse(FALSE);
    m_lbKeys[1].SetSelectedControl(-1, FALSE);
    m_nWaitTime = 0;
    m_nReserved26476 = 1;
    m_nShowMode = CONTROL_MODE_START;
    m_nColumn = 0;
    m_lbKeys[0].SetSelectedControl(0, FALSE);
    OnMouseChangeItem(&m_lbKeys[m_nColumn], 1);
    SetNextShowMode();
}

// PC 0x005441B0
void CPanelControlDisplay::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_SELECT)
    {
        m_lbAction.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
        m_lbKeys[0].SetTopVisible(m_lbAction.m_nTopVisibleItem, false);
        if (m_lbKeys[0].GetSelectedControl() != NULL)
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
        }
        else
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
        }
        m_lbKeys[1].SetTopVisible(m_lbAction.m_nTopVisibleItem, false);
        if (m_lbKeys[1].GetSelectedControl() != NULL)
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
        }
        else
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
            m_lbKeys[1].SetSelectedControl(-1, FALSE);
        }
    }
}

// PC 0x00544290
void CPanelControlDisplay::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_SELECT)
    {
        m_lbAction.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
        m_lbKeys[0].SetTopVisible(m_lbAction.m_nTopVisibleItem, false);
        if (m_lbKeys[0].GetSelectedControl() != NULL)
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
        }
        else
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
        }
        m_lbKeys[1].SetTopVisible(m_lbAction.m_nTopVisibleItem, false);
        if (m_lbKeys[1].GetSelectedControl() != NULL)
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
        }
        else
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.GetSelectedItem(), FALSE);
            m_lbKeys[1].SetSelectedControl(-1, FALSE);
        }
    }
}

// PC 0x00544370
CPanelControlDisplay::~CPanelControlDisplay()
{
}

// PC 0x00546960
void CPanelControlDisplay::OnSelect(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_btnAccept && m_pActiveControl != &m_btnCancel && m_pActiveControl != &m_btnDefault)
    {
        int nAction = m_lbKeys[m_nColumn].GetSelectedItem();
        if (nAction == ACTION_FIXED_2 || nAction == ACTION_FIXED_1)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
            pConfirm->HideCancelButton(TRUE);
            pConfirm->SetTextLabel(STRREF_CANNOT_REBIND);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmNo);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmNo);
            return;
        }
        char szText[128];
        memset(szText, 0, sizeof(szText));
        if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) && m_nShowMode == CONTROL_MODE_SELECT)
        {
            if (nAction >= ACTION_FIRST_MOUSE && nAction <= ACTION_LAST_MOUSE)
            {
                char szAction[128];
                STR_RES cFormat;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_PRESS_KEY_OR_MOUSE, cFormat, 0, FALSE, TRUE);
                m_cSettings.GetActionName(nAction, szAction);
                sprintf(szText, cFormat.m_sString.CStr(), szAction);
            }
            else
            {
                char szAction[128];
                STR_RES cFormat;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_PRESS_KEY, cFormat, 0, FALSE, TRUE);
                m_cSettings.GetActionName(nAction, szAction);
                sprintf(szText, cFormat.m_sString.CStr(), szAction);
            }
            m_lblDirections.m_cText.m_cParams.SetText(szText);
            SetNextShowMode();
            m_lbAction.SetIgnoreMouse(TRUE);
            m_lbKeys[0].SetIgnoreMouse(TRUE);
            m_lbKeys[1].SetIgnoreMouse(TRUE);
            m_btnAccept.SetIgnoreMouse(TRUE);
            m_btnCancel.SetIgnoreMouse(TRUE);
            m_btnDefault.SetIgnoreMouse(TRUE);
        }
    }
}

// PC 0x005486C0
void CPanelControlDisplay::Update(float fElapsed)
{
    int nAction = m_lbAction.GetSelectedItem();
    char szText[128];
    memset(szText, 0, sizeof(szText));
    if (m_nWaitTime > 0)
    {
        m_nWaitTime += m_nWaitStart - GetTickCount();
        if (m_nWaitTime <= 0)
        {
            SetNextShowMode();
            m_nWaitTime = 0;
        }
    }
    else if (m_nShowMode == CONTROL_MODE_LISTEN)
    {
        BOOL bNewKey = FALSE;
        for (int nKey = 0; nKey < 255; nKey++)
        {
            if ((g_KeyState[nKey] & 0x80) && nKey != DIK_SYSRQ && nKey != DIK_PRIOR && nKey != DIK_NEXT)
            {
                for (int nSetting = 1; nSetting < NUM_KEY_SETTINGS; nSetting++)
                {
                    for (int nBound = 0; nBound < NUM_KEY_ACTIONS; nBound++)
                    {
                        if (nBound == ACTION_KEY_STYLES && !m_cSettings.m_anOptions[INPUT_OPTION_STYLES])
                        {
                            continue;
                        }
                        if (nBound == nAction && m_cSettings.GetKeySetting(nBound, nSetting) == nKey)
                        {
                            m_nConflictAction = -1;
                            m_nNewKey = -1;
                            m_nConflictColumn = -1;
                            m_nShowMode = CONTROL_MODE_NOT_BOUND;
                            SetNextShowMode();
                            return;
                        }
                        if (m_cSettings.GetKeySetting(nBound, nSetting) == nKey)
                        {
                            STR_RES cFormat;
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_ALREADY_BOUND, cFormat, 0, FALSE, TRUE);
                            char szBound[128];
                            char szAction[128];
                            char szKey[64];
                            m_cSettings.GetActionName(nBound, szBound);
                            m_cSettings.GetActionName(nAction, szAction);
                            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                            CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
                            EXOASSERT(pConfirm);
                            sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetKeyName(nKey, szKey), szBound, szAction);
                            m_nConflictAction = nBound;
                            m_nConflictColumn = nSetting;
                            m_nNewKey = nKey;
                            pConfirm->SetTextLabel(CExoString(szText));
                            pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
                            pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
                            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmYes);
                            pConfirm->m_btnNo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmNo);
                            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmYes);
                            pConfirm->m_btnNo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmNo);
                            m_nShowMode = CONTROL_MODE_CONFIRM;
                            return;
                        }
                    }
                }
                bNewKey = TRUE;
                m_nNewKey = nKey;
            }
        }
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        if (!bNewKey && nAction >= ACTION_FIRST_MOUSE && nAction <= ACTION_LAST_MOUSE)
        {
            for (int nButton = 0; nButton < 4; nButton++)
            {
                if (g_MouseState->rgbButtons[nButton])
                {
                    for (int nSetting = 1; nSetting < NUM_KEY_SETTINGS; nSetting++)
                    {
                        int nBound = m_cSettings.GetMouseSetting(nButton + FIRST_MOUSE_KEY, nSetting);
                        if (nBound + ACTION_FIRST_MOUSE == ACTION_KEY_STYLES && !m_cSettings.m_anOptions[INPUT_OPTION_STYLES])
                        {
                            continue;
                        }
                        if (nBound + ACTION_FIRST_MOUSE == nAction)
                        {
                            m_nConflictAction = -1;
                            m_nNewKey = -1;
                            m_nConflictColumn = -1;
                            m_nShowMode = CONTROL_MODE_NOT_BOUND;
                            SetNextShowMode();
                            return;
                        }
                        if (nBound != -1)
                        {
                            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                            CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
                            EXOASSERT(pConfirm);
                            char szKey[32];
                            char szBound[128];
                            char szAction[128];
                            memset(szKey, 0, sizeof(szKey));
                            STR_RES cFormat;
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_ALREADY_BOUND, cFormat, 0, FALSE, TRUE);
                            m_cSettings.GetActionName(nBound + ACTION_FIRST_MOUSE, szBound);
                            m_cSettings.GetActionName(nAction, szAction);
                            sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetKeyName(nButton + FIRST_MOUSE_KEY, szKey), szBound, szAction);
                            m_nConflictAction = nBound + ACTION_FIRST_MOUSE;
                            m_nConflictColumn = nSetting;
                            m_nNewKey = nButton + FIRST_MOUSE_KEY;
                            pConfirm->SetTextLabel(CExoString(szText));
                            pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
                            pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
                            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmYes);
                            pConfirm->m_btnNo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmNo);
                            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmYes);
                            pConfirm->m_btnNo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnReboundConfirmNo);
                            m_nShowMode = CONTROL_MODE_CONFIRM;
                            return;
                        }
                    }
                    bNewKey = TRUE;
                    m_nNewKey = nButton + FIRST_MOUSE_KEY;
                }
            }
        }
        if (bNewKey)
        {
            if (m_nNewKey != -1)
            {
                m_cSettings.m_anKeys[nAction][m_nColumn + 1] = m_nNewKey;
            }
            m_nShowMode = CONTROL_MODE_NOT_BOUND;
            SetNextShowMode();
        }
    }
    CGuiPanel::Update(fElapsed);
}

void CPanelControlDisplay::OnChangeItem(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        int nSelected = pControl->AsCGuiListBox()->GetSelectedItem();
        if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbKeys[m_nColumn].GetSelectedItem())
        {
            CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
            m_lbKeys[m_nColumn].SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
            m_lbKeys[m_nColumn].SetSelectedControl(nSelected, FALSE);
        }
    }
}

// PC 0x00544520
void CPanelControlDisplay::OnUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_SELECT)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbAction.GetSelectedItem() == 0)
            {
                if (nParam == 1)
                {
                    m_lbAction.SetSelectedControl(-1, FALSE);
                    m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == 1)
        {
            m_lbAction.SetSelectedControl(m_lbAction.GetNumItems() - 1, TRUE);
            SetActiveControl(&m_lbAction, FALSE);
        }
    }
}

// PC 0x005445F0
void CPanelControlDisplay::OnDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_SELECT)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbAction.GetSelectedItem() == m_lbAction.GetNumItems() - 1)
            {
                if (nParam == -1)
                {
                    m_lbAction.SetSelectedControl(-1, FALSE);
                    m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else
            {
                m_bPassInputToControl = TRUE;
            }
        }
        else if (nParam == -1)
        {
            m_lbAction.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbAction, FALSE);
        }
    }
}

// PC 0x005446C0
void CPanelControlDisplay::OnMouseChangeItem(CGuiControl* pControl, long nParam)
{
    if (pControl->AsCGuiListBox() != NULL)
    {
        int nSelected = pControl->AsCGuiListBox()->GetSelectedItem();
        if (pControl == &m_lbKeys[0])
        {
            SetActiveControl(&m_lbAction, FALSE);
            m_nColumn = 0;
            if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbAction.GetSelectedItem())
            {
                CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
                m_lbAction.SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
                m_lbAction.SetSelectedControl(nSelected, FALSE);
            }
            m_lbKeys[1].SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
            m_lbKeys[1].SetSelectedControl(pControl->AsCGuiListBox()->GetSelectedItem(), FALSE);
            m_lbKeys[1].SetSelectedControl(-1, FALSE);
        }
        else if (pControl == &m_lbKeys[1])
        {
            SetActiveControl(&m_lbAction, FALSE);
            m_nColumn = 1;
            if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbAction.GetSelectedItem())
            {
                CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
                m_lbAction.SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
                m_lbAction.SetSelectedControl(nSelected, FALSE);
            }
            m_lbKeys[0].SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
            m_lbKeys[0].SetSelectedControl(pControl->AsCGuiListBox()->GetSelectedItem(), FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
        }
        else if (pControl == &m_lbAction)
        {
            SetActiveControl(&m_lbAction, FALSE);
            m_lbKeys[0].SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
            m_lbKeys[0].SetSelectedControl(pControl->AsCGuiListBox()->GetSelectedItem(), FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
            m_lbKeys[1].SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
            m_lbKeys[1].SetSelectedControl(pControl->AsCGuiListBox()->GetSelectedItem(), FALSE);
            m_lbKeys[1].SetSelectedControl(-1, FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(pControl->AsCGuiListBox()->GetSelectedItem(), FALSE);
        }
    }
    else
    {
        if (pControl == &m_btnAccept)
        {
            m_lbAction.SetSelectedControl(-1, FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_btnAccept, FALSE);
        }
        if (pControl == &m_btnCancel)
        {
            m_lbAction.SetSelectedControl(-1, FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_btnCancel, FALSE);
        }
        if (pControl == &m_btnDefault)
        {
            m_lbAction.SetSelectedControl(-1, FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_btnDefault, FALSE);
        }
    }
}

// PC 0x00543500
void CPanelControlDisplay::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == 1)
    {
        if (m_nShowMode == CONTROL_MODE_SELECT && m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            int& nOldColumn = m_nColumn;
            int nColumn = nOldColumn == 0;
            m_lbKeys[nColumn].SetSelectedControl(m_lbKeys[m_nColumn].GetSelectedItem(), FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
            m_nColumn = nColumn;
            m_lbAction.SetSelectedControl(m_lbKeys[nColumn].GetSelectedItem(), FALSE);
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00544A00
void CPanelControlDisplay::ConfirmSaveChanges(CGuiControl* pControl, long nParam)
{
    InputSettings* pSettings = &g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings;
    BOOL bChanged = FALSE;
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        for (int nSetting = 1; nSetting < NUM_KEY_SETTINGS; nSetting++)
        {
            for (int nAction = 0; nAction < NUM_KEY_ACTIONS; nAction++)
            {
                if (pSettings->GetKeySetting(nAction, nSetting) != m_cSettings.GetKeySetting(nAction, nSetting))
                {
                    bChanged = TRUE;
                    break;
                }
            }
        }
        if (bChanged)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
            EXOASSERT(pConfirm);
            pConfirm->SetTextLabel(STRREF_CONFIRM_SAVE);
            pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
            pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnSaveAndExit);
            pConfirm->m_btnNo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnSaveAndExit);
            pConfirm->m_btnNo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControlDisplay::OnExitNoSave);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONTROL_DISPLAY);
            if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
            }
        }
    }
}

// PC 0x005435E0
void CPanelControlDisplay::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONTROL_DISPLAY);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
        }
    }
}

// PC 0x00544B80
void CPanelControlDisplay::OnSetDefault(CGuiControl* pControl, long nParam)
{
    for (int nAction = 0; nAction < m_lbKeys[0].GetNumItems(); nAction++)
    {
        m_cSettings.m_anKeys[nAction][1] = m_cSettings.GetDefaultKeySetting(nAction, 1);
        m_cSettings.m_anKeys[nAction][2] = m_cSettings.GetDefaultKeySetting(nAction, 2);
        char szName[80];
        memset(szName, 0, sizeof(szName));
        m_cSettings.GetKeySettingName(nAction, 1, szName);
        {
            CExoString sKey(szName);
            CGuiButton* pButton = m_lbKeys[0].GetControl(nAction)->AsButton();
            pButton->m_cText.m_cParams.SetText(sKey);
        }
        memset(szName, 0, sizeof(szName));
        m_cSettings.GetKeySettingName(nAction, 2, szName);
        {
            CExoString sKey(szName);
            CGuiButton* pButton = m_lbKeys[1].GetControl(nAction)->AsButton();
            pButton->m_cText.m_cParams.SetText(sKey);
        }
    }
}

void CPanelControlDisplay::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == 1)
    {
        if (m_nShowMode == CONTROL_MODE_SELECT && m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            int& nOldColumn = m_nColumn;
            int nColumn = nOldColumn == 0;
            m_lbKeys[nColumn].SetSelectedControl(m_lbKeys[m_nColumn].GetSelectedItem(), FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
            m_nColumn = nColumn;
            m_lbAction.SetSelectedControl(m_lbKeys[nColumn].GetSelectedItem(), FALSE);
        }
    }
}

// PC 0x00543660
void CPanelControlDisplay::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    m_cSettings.Save();
    g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings = m_cSettings;
    OnExitNoSave(pControl, nParam);
}

void CPanelControlDisplay::OnModeLeft(CGuiControl* pControl, long nParam)
{
    m_nReserved26476--;
    if (m_nReserved26476 < 0)
    {
        m_nReserved26476 = 2;
    }
}

void CPanelControlDisplay::OnModeRight(CGuiControl* pControl, long nParam)
{
    m_nReserved26476++;
    if (m_nReserved26476 > 2)
    {
        m_nReserved26476 = 0;
    }
}

void CPanelControlDisplay::UpdateScreenInfo()
{
}

// PC 0x00546C00
void CPanelControlDisplay::OnReboundConfirmYes(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nConflictAction != -1 && m_nNewKey != -1)
        {
            int nAction = m_lbAction.GetSelectedItem();
            m_cSettings.m_anKeys[m_nConflictAction][m_nConflictColumn] = 0;
            m_cSettings.m_anKeys[nAction][m_nColumn + 1] = m_nNewKey;
        }
        OnReboundConfirmNo(pControl, nParam);
        m_nShowMode = CONTROL_MODE_NOT_BOUND;
        SetNextShowMode();
    }
}

// PC 0x00546C80
CPanelControllerDisplay::CPanelControllerDisplay(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_nReserved24620(1),
      m_cInputType(INPUT_TYPE_GUI)
{
    m_cSettings = g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings;
    m_bJoystickLoaded = m_cSettings.m_bJoystickLoaded;
    CGuiExtent cActionExtent;
    CGuiExtent cBoundExtent;
    CExoArrayList<CGuiControl*> lBound;
    CExoArrayList<CGuiControl*> lActions;

    StartLoadFromLayout("lti_cont_cfg");
    InitControl(m_lbAction, "ListBoxAction", TRUE);
    InitControl(m_lbBound, "ListBoxBound", TRUE);
    InitControl(m_lblBG, "LabelBG", TRUE);
    InitControl(m_lblAction, "LabelAction", TRUE);
    InitControl(m_lblBound, "LabelBound", TRUE);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblDirections, "LabelDirections", TRUE);
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    m_btnAccept.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::ConfirmSaveChanges);
    m_btnAccept.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::ConfirmSaveChanges);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    m_btnCancel.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
    m_btnCancel.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
    InitControl(m_btnDefault, "ButtonDefault", TRUE);
    m_btnDefault.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
    m_btnDefault.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnSetDefault);
    m_btnDefault.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_btnDefault.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnSetDefault);
    cActionExtent = m_lbAction.m_cItemExtent;
    cBoundExtent = m_lbBound.m_cItemExtent;
    CGuiLabelHilight* pActionProto = (CGuiLabelHilight*)m_lbAction.GetProtoItem();
    CGuiButton* pBoundProto = (CGuiButton*)m_lbBound.GetProtoItem();
    m_lbBound.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
    m_lbAction.AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
    m_lbBound.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_MOUSE_ENTER, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_lbBound.AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_SCROLL_UP, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_SCROLL_DOWN, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    m_lbAction.AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnMouseChangeItem);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnPageDown);
    unsigned int nPadding = ScaleToGui(m_lbBound.m_nPadding);
    unsigned int nNumActions = NUM_CONTROLLER_ROWS;
    m_nNumActions = nNumActions;
    lActions.SetSize(nNumActions);
    lBound.SetSize(nNumActions);
    for (unsigned int nAction = 0; nAction <= ACTION_JOYSTICK_STYLES; nAction++)
    {
        CGuiLabelHilight* pLabel = new CGuiLabelHilight();
        pLabel->Initialize(cActionExtent, pActionProto);
        if (nAction == ACTION_JOYSTICK_STYLES)
        {
            pLabel->m_cText.m_cParams.SetStrRef(STRREF_STYLES);
        }
        else
        {
            pLabel->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickActionName(nAction)));
        }
        cActionExtent.m_nHeight = ScaleToGui(15);
        pLabel->SetExtent(cActionExtent);
        if (nAction >= JOYACTION_FIGHT_STYLE_1 && nAction <= JOYACTION_FIGHT_STYLE_4)
        {
            continue;
        }
        if (nAction > 9)
        {
            nAction -= NUM_AXIS_ACTIONS;
        }
        lActions[nAction] = pLabel;
        if (nAction >= ROW_FIRST_BUTTON)
        {
            nAction += NUM_AXIS_ACTIONS;
        }
        CGuiButton* pButton = new CGuiButton();
        pButton->Initialize(cBoundExtent, pBoundProto);
        pButton->SetActive(FALSE);
        if (m_cSettings.m_bJoystickLoaded)
        {
            if (nAction == JOYACTION_NO_TARGET)
            {
                char szText[128];
                memset(szText, 0, sizeof(szText));
                if (stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT), "-") == 0 ||
                    stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), "-") == 0 || bIs360Controller)
                {
                    strcpy(szText, m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET));
                }
                else
                {
                    STR_RES cFormat;
                    g_pExoBase->GetTlkTable()->Fetch(STRREF_BUTTON_OR_TRIGGERS, cFormat, 0, FALSE, TRUE);
                    sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET),
                            m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT));
                }
                pButton->m_cText.m_cParams.SetText(szText);
            }
            else if (nAction == ACTION_JOYSTICK_STYLES)
            {
                pButton->m_cText.m_cParams.SetStrRef(STRREF_DPAD);
            }
            else
            {
                pButton->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(nAction)));
            }
        }
        else
        {
            STR_RES cText;
            g_pExoBase->GetTlkTable()->Fetch(STRREF_UNKNOWN_BUTTON, cText, 0, FALSE, TRUE);
            pButton->m_cText.m_cParams.SetText(cText.m_sString.CStr());
        }
        cBoundExtent.m_nHeight = cActionExtent.m_nHeight - nPadding;
        pButton->SetExtent(cBoundExtent);
        if (nAction >= JOYACTION_FIGHT_STYLE_1 && nAction <= JOYACTION_FIGHT_STYLE_4)
        {
            continue;
        }
        if (nAction > 9)
        {
            nAction -= NUM_AXIS_ACTIONS;
        }
        lBound[nAction] = pButton;
        if (nAction >= ROW_FIRST_BUTTON)
        {
            nAction += NUM_AXIS_ACTIONS;
        }
        if (nAction != ACTION_JOYSTICK_STYLES && m_bJoystickLoaded)
        {
            pButton->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnSelect);
        }
    }
    StopLoadFromLayout();
    if (m_bJoystickLoaded)
    {
        STR_RES cText;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_NOT_BOUND, cText, 0, FALSE, TRUE);
        m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
    }
    else
    {
        m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_NO_JOYSTICK);
    }
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnSelect);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnOk);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnRight);
    m_lbAction.AddControls(lActions, TRUE, FALSE, FALSE, TRUE);
    m_lbBound.AddControls(lBound, TRUE, FALSE, FALSE, TRUE);
    m_lbAction.SetIgnoreMouse(FALSE);
    m_lbAction.SetSelectedControl(-1, FALSE);
    m_lbBound.SetIgnoreMouse(FALSE);
    m_lbBound.SetSelectedControl(-1, FALSE);
    m_nWaitTime = 0;
    m_nReserved24620 = 1;
    m_nShowMode = CONTROL_MODE_START;
    m_lbBound.SetSelectedControl(0, FALSE);
    SetActiveControl(&m_lbBound, FALSE);
    OnMouseChangeItem(&m_lbBound, 1);
    SetNextShowMode();
}

// PC 0x00544D10
void CPanelControllerDisplay::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbBound.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    CGuiListBox* pAction = &m_lbAction;
    short nTopItem = m_lbBound.m_nTopVisibleItem;
    pAction->SetTopVisible(nTopItem, false);
    pAction->SetSelectedControl(m_lbBound.GetSelectedItem(), FALSE);
    if (m_lbBound.GetSelectedItem() == ROW_DPAD)
    {
        m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_CANNOT_CHANGE);
    }
    else
    {
        STR_RES cText;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
        m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
    }
}

// PC 0x00544E20
void CPanelControllerDisplay::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbBound.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
    CGuiListBox* pAction = &m_lbAction;
    short nTopItem = m_lbBound.m_nTopVisibleItem;
    pAction->SetTopVisible(nTopItem, false);
    pAction->SetSelectedControl(m_lbBound.GetSelectedItem(), FALSE);
    if (m_lbBound.GetSelectedItem() == ROW_DPAD)
    {
        m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_CANNOT_CHANGE);
    }
    else
    {
        STR_RES cText;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
        m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
    }
}

// PC 0x00544F30
CPanelControllerDisplay::~CPanelControllerDisplay()
{
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00546620
void CPanelControllerDisplay::Update(float fElapsed)
{
    int nAction = m_lbAction.GetSelectedItem();
    if (nAction >= ROW_FIRST_BUTTON)
    {
        nAction += NUM_AXIS_ACTIONS;
    }
    char szText[256];
    memset(szText, 0, sizeof(szText));
    if (m_nWaitTime > 0)
    {
        m_nWaitTime += m_nWaitStart - GetTickCount();
        if (m_nWaitTime <= 0)
        {
            SetNextShowMode();
            m_nWaitTime = 0;
        }
    }
    else if (m_nShowMode == CONTROL_MODE_LISTEN)
    {
        BOOL bNewButton = FALSE;
        for (int nButton = 0; nButton < 32; nButton++)
        {
            if (g_JoyState->rgbButtons[nButton] & 0x80)
            {
                for (int nBound = 0; nBound < NUM_JOYSTICK_ACTIONS; nBound++)
                {
                    if (m_cSettings.m_anJoystick[nBound] == DIJOFS_BUTTON(nButton) && (nBound != ACTION_JOYSTICK_STYLES || m_cSettings.m_anOptions[INPUT_OPTION_STYLES]))
                    {
                        if (nBound == nAction)
                        {
                            m_nConflictAction = -1;
                            m_nNewButton = -1;
                            m_nShowMode = CONTROL_MODE_NOT_BOUND;
                            SetNextShowMode();
                            return;
                        }
                        STR_RES cFormat;
                        g_pExoBase->GetTlkTable()->Fetch(STRREF_ALREADY_BOUND, cFormat, 0, FALSE, TRUE);
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                        CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
                        EXOASSERT(pConfirm);
                        unsigned int nButtonStrRef = m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(nBound));
                        STR_RES cButton;
                        g_pExoBase->GetTlkTable()->Fetch(nButtonStrRef, cButton, 0, TRUE, TRUE);
                        sprintf(szText, cFormat.m_sString.CStr(), cButton.m_sString.CStr(), m_cSettings.GetJoystickActionName(nBound), m_cSettings.GetJoystickActionName(nAction));
                        m_nConflictAction = nBound;
                        m_nNewButton = DIJOFS_BUTTON(nButton);
                        pConfirm->SetTextLabel(CExoString(szText));
                        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
                        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
                        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnReboundConfirmYes);
                        pConfirm->m_btnNo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnReboundConfirmNo);
                        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnReboundConfirmYes);
                        pConfirm->m_btnNo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnReboundConfirmNo);
                        m_nShowMode = CONTROL_MODE_CONFIRM;
                        return;
                    }
                }
                bNewButton = TRUE;
                m_nNewButton = DIJOFS_BUTTON(nButton);
            }
        }
        if (bNewButton)
        {
            if (m_nNewButton != -1)
            {
                m_cSettings.m_anJoystick[nAction] = m_nNewButton;
            }
            m_nShowMode = CONTROL_MODE_NOT_BOUND;
            SetNextShowMode();
        }
    }
    CGuiPanel::Update(fElapsed);
}

// PC 0x005450C0
void CPanelControllerDisplay::OnReboundConfirmYes(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nConflictAction != -1 && m_nNewButton != -1)
        {
            m_cSettings.m_anJoystick[m_nConflictAction] = -1;
            int nAction = m_lbAction.GetSelectedItem();
            if (nAction >= ROW_FIRST_BUTTON)
            {
                nAction += NUM_AXIS_ACTIONS;
            }
            m_cSettings.m_anJoystick[nAction] = m_nNewButton;
        }
        OnReboundConfirmNo((CGuiControl*)1, nParam);
        m_nShowMode = CONTROL_MODE_NOT_BOUND;
        SetNextShowMode();
    }
}

// PC 0x00545180
void CPanelControllerDisplay::OnUp(CGuiControl* pControl, long nParam)
{
    if (m_nShowMode == CONTROL_MODE_AXIS || m_nShowMode == CONTROL_MODE_LISTEN)
    {
        m_bPassInputToControl = FALSE;
        return;
    }
    if (nParam == -1 || nParam == 1)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbAction.GetSelectedItem() == 0)
            {
                if (nParam == 1)
                {
                    m_lbAction.SetSelectedControl(-1, FALSE);
                    m_lbBound.SetSelectedControl(-1, FALSE);
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else if (nParam == 1 && m_nShowMode == CONTROL_MODE_SELECT)
            {
                m_bPassInputToControl = FALSE;
                m_lbBound.HandleInputEvent(GUIEVENT_UP, nParam);
                CGuiListBox* pAction = &m_lbAction;
                short nTopItem = m_lbBound.m_nTopVisibleItem;
                pAction->SetTopVisible(nTopItem, false);
                pAction->SetSelectedControl(m_lbBound.GetSelectedItem(), FALSE);
            }
        }
        else if (nParam == 1)
        {
            m_lbBound.SetSelectedControl(m_lbBound.GetNumItems() - 1, TRUE);
            SetActiveControl(&m_lbBound, FALSE);
            m_lbAction.SetSelectedControl(m_lbAction.GetNumItems() - 1, TRUE);
            SetActiveControl(&m_lbAction, FALSE);
        }
    }
    if (m_lbBound.GetSelectedItem() == ROW_DPAD)
    {
        m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_CANNOT_CHANGE);
    }
    else
    {
        STR_RES cText;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
        m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
    }
}

// PC 0x005453A0
void CPanelControllerDisplay::OnDown(CGuiControl* pControl, long nParam)
{
    if (m_nShowMode == CONTROL_MODE_AXIS || m_nShowMode == CONTROL_MODE_LISTEN)
    {
        m_bPassInputToControl = FALSE;
        return;
    }
    if (nParam == -1 || nParam == -3)
    {
        if (m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            m_bPassInputToControl = FALSE;
            if (m_lbAction.GetSelectedItem() == m_lbAction.GetNumItems() - 1)
            {
                if (nParam == -1)
                {
                    m_lbAction.SetSelectedControl(-1, FALSE);
                    m_lbBound.SetSelectedControl(-1, FALSE);
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_SELECT)
            {
                m_bPassInputToControl = FALSE;
                m_lbBound.HandleInputEvent(GUIEVENT_DOWN, nParam);
                CGuiListBox* pAction = &m_lbAction;
                short nTopItem = m_lbBound.m_nTopVisibleItem;
                pAction->SetTopVisible(nTopItem, false);
                pAction->SetSelectedControl(m_lbBound.GetSelectedItem(), FALSE);
            }
        }
        else if (nParam == -1)
        {
            m_lbBound.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbBound, FALSE);
            m_lbAction.SetSelectedControl(0, TRUE);
            SetActiveControl(&m_lbAction, FALSE);
        }
    }
    if (m_lbBound.GetSelectedItem() == ROW_DPAD)
    {
        m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_CANNOT_CHANGE);
    }
    else
    {
        STR_RES cText;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
        m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
    }
}

// PC 0x005455B0
void CPanelControllerDisplay::OnMouseChangeItem(CGuiControl* pControl, long nParam)
{
    if (m_nShowMode != CONTROL_MODE_AXIS && m_nShowMode != CONTROL_MODE_LISTEN)
    {
        if (pControl->AsCGuiListBox() != NULL)
        {
            CGuiListBox* pListBox = pControl->AsCGuiListBox();
            int nSelected = pListBox->GetSelectedItem();
            SetActiveControl(&m_lbBound, FALSE);
            if (nSelected == ROW_DPAD)
            {
                m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_CANNOT_CHANGE);
            }
            else
            {
                STR_RES cText;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
                m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
            }
            if (pControl == &m_lbBound)
            {
                if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbAction.GetSelectedItem())
                {
                    CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
                    m_lbAction.SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
                    m_lbAction.SetSelectedControl(nSelected, FALSE);
                }
            }
            else if (pControl == &m_lbAction)
            {
                m_lbBound.SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
                m_lbBound.SetSelectedControl(pControl->AsCGuiListBox()->GetSelectedItem(), FALSE);
            }
        }
        else
        {
            if (pControl == &m_btnAccept)
            {
                m_lbAction.SetSelectedControl(-1, FALSE);
                SetActiveControl(&m_btnAccept, FALSE);
            }
            if (pControl == &m_btnCancel)
            {
                m_lbAction.SetSelectedControl(-1, FALSE);
                SetActiveControl(&m_btnCancel, FALSE);
            }
            if (pControl == &m_btnDefault)
            {
                m_lbAction.SetSelectedControl(-1, FALSE);
                SetActiveControl(&m_btnDefault, FALSE);
            }
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005457D0
void CPanelControllerDisplay::ConfirmSaveChanges(CGuiControl* pControl, long nParam)
{
    InputSettings* pSettings = &g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings;
    BOOL bChanged = FALSE;
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        for (int nAction = 0; nAction < NUM_JOYSTICK_ACTIONS; nAction++)
        {
            if (pSettings->GetJoystickSetting(nAction) != m_cSettings.GetJoystickSetting(nAction))
            {
                bChanged = TRUE;
                break;
            }
        }
        if (bChanged)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
            EXOASSERT(pConfirm);
            pConfirm->SetTextLabel(STRREF_CONFIRM_SAVE);
            pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
            pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnSaveAndExit);
            pConfirm->m_btnNo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnSaveAndExit);
            pConfirm->m_btnNo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelControllerDisplay::OnExitNoSave);
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONTROLLER_DISPLAY);
            if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
            }
        }
    }
}

// PC 0x00545930
void CPanelControllerDisplay::OnSetDefault(CGuiControl* pControl, long nParam)
{
    for (int nRow = 0; nRow < m_lbBound.GetNumItems(); nRow++)
    {
        m_cSettings.m_anJoystick[RowToAction(nRow)] = m_cSettings.GetDefaultJoystickSetting(RowToAction(nRow));
        if (nRow == ROW_TRIGGERS)
        {
            char szText[128];
            memset(szText, 0, sizeof(szText));
            if (stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT), "-") == 0 ||
                stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), "-") == 0 || bIs360Controller)
            {
                strcpy(szText, m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET));
            }
            else
            {
                STR_RES cFormat;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_BUTTON_OR_TRIGGERS, cFormat, 0, FALSE, TRUE);
                sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET),
                        m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT));
            }
            CExoString sText(szText);
            CGuiButton* pButton = m_lbBound.GetControl(nRow)->AsButton();
            pButton->m_cText.m_cParams.SetText(sText);
        }
        else if (nRow == ROW_DPAD)
        {
            CGuiButton* pButton = m_lbBound.GetControl(nRow)->AsButton();
            pButton->m_cText.m_cParams.SetStrRef(STRREF_DPAD);
        }
        else
        {
            int nAction = RowToAction(nRow);
            CGuiButton* pButton = m_lbBound.GetControl(nRow)->AsButton();
            pButton->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(nAction)));
        }
    }
}

// PC 0x005436A0
void CPanelControllerDisplay::SetWaitTimer()
{
    m_nWaitTime = CONTROL_MODE_WAIT_TIME;
    m_nWaitStart = GetTickCount();
}

// PC 0x00545BD0
void CPanelControlDisplay::OnOk(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 && (m_nShowMode == CONTROL_MODE_SELECT || m_nShowMode == CONTROL_MODE_START))
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        ConfirmSaveChanges(NULL, 0);
    }
}

// PC 0x00545C10
void CPanelControlDisplay::SetNextShowMode()
{
    char szName[80];
    char szOldName[80];
    switch (m_nShowMode)
    {
        case CONTROL_MODE_START:
        {
            m_nShowMode = CONTROL_MODE_SELECT;
            STR_RES cText;
            g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
            m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
            break;
        }
        case CONTROL_MODE_SELECT:
            m_nShowMode = CONTROL_MODE_WAIT;
            SetWaitTimer();
            break;
        case CONTROL_MODE_WAIT:
            m_nShowMode = CONTROL_MODE_LISTEN;
            break;
        case CONTROL_MODE_BOUND:
        {
            m_nShowMode = CONTROL_MODE_START;
            SetWaitTimer();
            STR_RES cText;
            g_pExoBase->GetTlkTable()->Fetch(STRREF_BOUND, cText, 0, FALSE, TRUE);
            m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
            for (int nAction = 0; nAction < NUM_KEY_ACTIONS; nAction++)
            {
                if (m_lbKeys[0].GetControl(nAction) != NULL && m_lbKeys[0].GetControl(nAction)->AsButton() != NULL)
                {
                    CGuiButton* pButton = m_lbKeys[0].GetControl(nAction)->AsButton();
                    memset(szName, 0, sizeof(szName));
                    m_cSettings.GetKeySettingName(nAction, 1, szName);
                    pButton->m_cText.m_cParams.SetText(szName);
                }
                if (m_lbKeys[1].GetControl(nAction) != NULL && m_lbKeys[1].GetControl(nAction)->AsButton() != NULL)
                {
                    CGuiButton* pButton = m_lbKeys[1].GetControl(nAction)->AsButton();
                    memset(szName, 0, sizeof(szName));
                    m_cSettings.GetKeySettingName(nAction, 2, szName);
                    pButton->m_cText.m_cParams.SetText(szName);
                }
            }
            m_lbAction.SetIgnoreMouse(FALSE);
            m_lbKeys[0].SetIgnoreMouse(FALSE);
            m_lbKeys[1].SetIgnoreMouse(FALSE);
            m_btnAccept.SetIgnoreMouse(FALSE);
            m_btnAccept.SetHilightOnOver(TRUE);
            m_btnAccept.SetMouseClicks(TRUE);
            m_btnCancel.SetIgnoreMouse(FALSE);
            m_btnCancel.SetHilightOnOver(TRUE);
            m_btnCancel.SetMouseClicks(TRUE);
            m_btnDefault.SetIgnoreMouse(FALSE);
            m_btnDefault.SetHilightOnOver(TRUE);
            m_btnDefault.SetMouseClicks(TRUE);
            break;
        }
        case CONTROL_MODE_NOT_BOUND:
        {
            m_nShowMode = CONTROL_MODE_START;
            SetWaitTimer();
            STR_RES cText;
            g_pExoBase->GetTlkTable()->Fetch(STRREF_NOT_BOUND, cText, 0, FALSE, TRUE);
            m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
            for (int nAction = 0; nAction < NUM_KEY_ACTIONS; nAction++)
            {
                if (m_lbKeys[0].GetControl(nAction) != NULL && m_lbKeys[0].GetControl(nAction)->AsButton() != NULL)
                {
                    CGuiButton* pButton = m_lbKeys[0].GetControl(nAction)->AsButton();
                    memset(szOldName, 0, sizeof(szOldName));
                    m_cSettings.GetKeySettingName(nAction, 1, szOldName);
                    pButton->m_cText.m_cParams.SetText(szOldName);
                }
                if (m_lbKeys[1].GetControl(nAction) != NULL && m_lbKeys[1].GetControl(nAction)->AsButton() != NULL)
                {
                    CGuiButton* pButton = m_lbKeys[1].GetControl(nAction)->AsButton();
                    memset(szOldName, 0, sizeof(szOldName));
                    m_cSettings.GetKeySettingName(nAction, 2, szOldName);
                    pButton->m_cText.m_cParams.SetText(szOldName);
                }
            }
            m_lbAction.SetIgnoreMouse(FALSE);
            m_lbKeys[0].SetIgnoreMouse(FALSE);
            m_lbKeys[1].SetIgnoreMouse(FALSE);
            m_btnAccept.SetIgnoreMouse(FALSE);
            m_btnAccept.SetHilightOnOver(TRUE);
            m_btnAccept.SetMouseClicks(TRUE);
            m_btnCancel.SetIgnoreMouse(FALSE);
            m_btnCancel.SetHilightOnOver(TRUE);
            m_btnCancel.SetMouseClicks(TRUE);
            m_btnDefault.SetIgnoreMouse(FALSE);
            m_btnDefault.SetHilightOnOver(TRUE);
            m_btnDefault.SetMouseClicks(TRUE);
            break;
        }
    }
}

// PC 0x00546230
void CPanelControlDisplay::OnReboundConfirmNo(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_nConflictAction = -1;
        m_nNewKey = -1;
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONTROL_DISPLAY, 0);
        m_nShowMode = CONTROL_MODE_BOUND;
        SetNextShowMode();
    }
}

void CPanelControlDisplay::SetWaitTimer()
{
    m_nWaitTime = CONTROL_MODE_WAIT_TIME;
    m_nWaitStart = GetTickCount();
}

// PC 0x005462B0
void CPanelControllerDisplay::OnOk(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 && (m_nShowMode == CONTROL_MODE_SELECT || m_nShowMode == CONTROL_MODE_START))
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        if (m_bJoystickLoaded)
        {
            ConfirmSaveChanges(NULL, 0);
        }
    }
}

// PC 0x00546300
void CPanelControllerDisplay::OnSelect(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_btnAccept && m_pActiveControl != &m_btnCancel && m_pActiveControl != &m_btnDefault)
    {
        int nAction = m_lbBound.GetSelectedItem();
        if (nAction >= ROW_FIRST_BUTTON)
        {
            nAction += NUM_AXIS_ACTIONS;
        }
        if (nParam == 1)
        {
            if (m_nShowMode == CONTROL_MODE_AXIS)
            {
                m_nShowMode = CONTROL_MODE_SELECT;
                m_lbAction.SetClickSelectItems(FALSE);
                m_lbAction.SetIgnoreMouse(FALSE);
                m_lbBound.SetClickSelectItems(FALSE);
                m_lbBound.SetIgnoreMouse(FALSE);
                m_btnAccept.SetIgnoreMouse(FALSE);
                m_btnCancel.SetIgnoreMouse(FALSE);
                m_btnDefault.SetIgnoreMouse(FALSE);
                m_btnAccept.SetHilightOnOver(TRUE);
                m_btnAccept.SetMouseClicks(TRUE);
                m_btnCancel.SetHilightOnOver(TRUE);
                m_btnCancel.SetMouseClicks(TRUE);
                m_btnDefault.SetHilightOnOver(TRUE);
                m_btnDefault.SetMouseClicks(TRUE);
                char szReserved[128];        // not used, only the stack check is left of it
                {
                    STR_RES cText;
                    g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
                    m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
                }
            }
            else if (m_nShowMode == CONTROL_MODE_SELECT && m_bJoystickLoaded)
            {
                if (nAction >= 0 && nAction <= ROW_LAST_AXIS)
                {
                    m_nShowMode = CONTROL_MODE_AXIS;
                    m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_PRESS_LEFT_RIGHT);
                    SetWaitTimer();
                    m_lbAction.SetClickSelectItems(TRUE);
                    m_lbAction.SetIgnoreMouse(TRUE);
                    m_lbBound.SetClickSelectItems(TRUE);
                    m_lbBound.SetIgnoreMouse(TRUE);
                    m_btnAccept.SetIgnoreMouse(FALSE);
                    m_btnAccept.SetHilightOnOver(FALSE);
                    m_btnAccept.SetMouseClicks(TRUE);
                    m_btnCancel.SetIgnoreMouse(FALSE);
                    m_btnCancel.SetHilightOnOver(FALSE);
                    m_btnCancel.SetMouseClicks(TRUE);
                    m_btnDefault.SetIgnoreMouse(FALSE);
                    m_btnDefault.SetHilightOnOver(FALSE);
                    m_btnDefault.SetMouseClicks(TRUE);
                }
                else if (nAction == JOYACTION_MENU || nAction == JOYACTION_COMBAT_PAUSE || (nAction >= JOYACTION_ATTACK && nAction <= JOYACTION_NO_TARGET))
                {
                    m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_PRESS_BUTTON);
                    SetWaitTimer();
                    m_lbAction.SetClickSelectItems(TRUE);
                    m_lbAction.SetIgnoreMouse(TRUE);
                    m_lbBound.SetClickSelectItems(TRUE);
                    m_lbBound.SetIgnoreMouse(TRUE);
                    m_btnAccept.SetIgnoreMouse(FALSE);
                    m_btnAccept.SetHilightOnOver(FALSE);
                    m_btnAccept.SetMouseClicks(TRUE);
                    m_btnCancel.SetIgnoreMouse(FALSE);
                    m_btnCancel.SetHilightOnOver(FALSE);
                    m_btnCancel.SetMouseClicks(TRUE);
                    m_btnDefault.SetIgnoreMouse(FALSE);
                    m_btnDefault.SetHilightOnOver(FALSE);
                    m_btnDefault.SetMouseClicks(TRUE);
                    SetNextShowMode();
                }
                else
                {
                    SetWaitTimer();
                    m_nShowMode = CONTROL_MODE_START;
                }
            }
        }
    }
}

// PC 0x005436C0
void CPanelControllerDisplay::SetNextShowMode()
{
    switch (m_nShowMode)
    {
        case CONTROL_MODE_START:
            m_nShowMode = CONTROL_MODE_SELECT;
            if (m_lbBound.GetSelectedItem() == ROW_DPAD)
            {
                m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_CANNOT_CHANGE);
            }
            else
            {
                STR_RES cText;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_SELECT_ACTION, cText, 0, FALSE, TRUE);
                m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
            }
            break;
        case CONTROL_MODE_SELECT:
            m_nShowMode = CONTROL_MODE_WAIT;
            SetWaitTimer();
            break;
        case CONTROL_MODE_WAIT:
            m_nShowMode = CONTROL_MODE_LISTEN;
            break;
        case CONTROL_MODE_BOUND:
        {
            m_nShowMode = CONTROL_MODE_START;
            SetWaitTimer();
            m_lbAction.SetClickSelectItems(FALSE);
            m_lbAction.SetIgnoreMouse(FALSE);
            m_lbBound.SetClickSelectItems(FALSE);
            m_lbBound.SetIgnoreMouse(FALSE);
            STR_RES cText;
            g_pExoBase->GetTlkTable()->Fetch(STRREF_BOUND, cText, 0, FALSE, TRUE);
            m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
            for (int nRow = 0; nRow < NUM_JOYSTICK_ACTIONS; nRow++)
            {
                if (m_lbBound.GetControl(nRow) != NULL && m_lbBound.GetControl(nRow)->AsButton() != NULL)
                {
                    CGuiButton* pButton = m_lbBound.GetControl(nRow)->AsButton();
                    if (nRow == ROW_TRIGGERS)
                    {
                        char szText[128];
                        memset(szText, 0, sizeof(szText));
                        if (stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT), "-") == 0 ||
                            stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), "-") == 0 || bIs360Controller)
                        {
                            strcpy(szText, m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET));
                        }
                        else
                        {
                            STR_RES cFormat;
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_BUTTON_OR_TRIGGERS, cFormat, 0, FALSE, TRUE);
                            sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET),
                                    m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT));
                        }
                        pButton->m_cText.m_cParams.SetText(szText);
                    }
                    else if (nRow == ROW_DPAD)
                    {
                        pButton->m_cText.m_cParams.SetStrRef(STRREF_DPAD);
                    }
                    else
                    {
                        pButton->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(RowToAction(nRow))));
                    }
                }
            }
            break;
        }
        case CONTROL_MODE_NOT_BOUND:
        {
            m_nShowMode = CONTROL_MODE_START;
            SetWaitTimer();
            m_lbAction.SetClickSelectItems(FALSE);
            m_lbAction.SetIgnoreMouse(FALSE);
            m_lbBound.SetClickSelectItems(FALSE);
            m_lbBound.SetIgnoreMouse(FALSE);
            STR_RES cText;
            g_pExoBase->GetTlkTable()->Fetch(STRREF_NOT_BOUND, cText, 0, FALSE, TRUE);
            m_lblDirections.m_cText.m_cParams.SetText(cText.m_sString.CStr());
            for (int nRow = 0; nRow < NUM_JOYSTICK_ACTIONS; nRow++)
            {
                if (m_lbBound.GetControl(nRow) != NULL && m_lbBound.GetControl(nRow)->AsButton() != NULL)
                {
                    CGuiButton* pButton = m_lbBound.GetControl(nRow)->AsButton();
                    if (nRow == ROW_TRIGGERS)
                    {
                        char szText[128];
                        memset(szText, 0, sizeof(szText));
                        if (stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT), "-") == 0 ||
                            stricmp(m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), "-") == 0 || bIs360Controller)
                        {
                            strcpy(szText, m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET));
                        }
                        else
                        {
                            STR_RES cFormat;
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_BUTTON_OR_TRIGGERS, cFormat, 0, FALSE, TRUE);
                            sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetJoystickSettingName(JOYACTION_NO_TARGET),
                                    m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_RIGHT), m_cSettings.GetJoystickSettingName(JOYACTION_TARGET_LEFT));
                        }
                        pButton->m_cText.m_cParams.SetText(szText);
                    }
                    else if (nRow == ROW_DPAD)
                    {
                        pButton->m_cText.m_cParams.SetStrRef(STRREF_DPAD);
                    }
                    else
                    {
                        pButton->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(RowToAction(nRow))));
                    }
                }
            }
            break;
        }
    }
}

// PC 0x00543D70
void CPanelControllerDisplay::OnReboundConfirmNo(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_nConflictAction = -1;
        m_nNewButton = -1;
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONTROLLER_DISPLAY, 0);
        m_nShowMode = CONTROL_MODE_BOUND;
        if (pControl != (CGuiControl*)1)
        {
            SetNextShowMode();
        }
    }
}

void CPanelControllerDisplay::OnChangeItem(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        int nSelected = pControl->AsCGuiListBox()->GetSelectedItem();
        if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbAction.GetSelectedItem())
        {
            CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
            m_lbAction.SetTopVisible(pControl->AsCGuiListBox()->m_nTopVisibleItem, false);
            m_lbAction.SetSelectedControl(nSelected, FALSE);
        }
    }
}

// PC 0x00543DE0
void CPanelControllerDisplay::OnLeft(CGuiControl* pControl, long nParam)
{
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_AXIS)
    {
        int nAxis = m_lbBound.GetSelectedItem();
        pControl = m_lbBound.GetSelectedControl();
        if (nAxis >= 0 && nAxis <= ROW_LAST_AXIS)
        {
            for (int nTried = 0; nTried < 8; nTried++)
            {
                m_cSettings.m_anJoystick[nAxis] -= 4;
                if (m_cSettings.m_anJoystick[nAxis] < 0)
                {
                    m_cSettings.m_anJoystick[nAxis] = DIJOFS_SLIDER(1);
                }
                if (m_cSettings.GetJoystickSettingName(nAxis) != NULL)
                {
                    if (stricmp(m_cSettings.GetJoystickSettingName(nAxis), "-") != 0)
                    {
                        ((CGuiButton*)pControl)->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(nAxis)));
                        return;
                    }
                }
                else
                {
                    ((CGuiButton*)pControl)->m_cText.m_cParams.SetText("***ERROR***");
                }
            }
        }
    }
}

// PC 0x00543F10
void CPanelControllerDisplay::OnRight(CGuiControl* pControl, long nParam)
{
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_AXIS)
    {
        int nAxis = m_lbBound.GetSelectedItem();
        pControl = m_lbBound.GetSelectedControl();
        if (nAxis >= 0 && nAxis <= ROW_LAST_AXIS)
        {
            for (int nTried = 0; nTried < 8; nTried++)
            {
                m_cSettings.m_anJoystick[nAxis] += 4;
                if (m_cSettings.m_anJoystick[nAxis] > DIJOFS_SLIDER(1))
                {
                    m_cSettings.m_anJoystick[nAxis] = DIJOFS_X;
                }
                if (m_cSettings.GetJoystickSettingName(nAxis) != NULL)
                {
                    if (stricmp(m_cSettings.GetJoystickSettingName(nAxis), "-") != 0)
                    {
                        ((CGuiButton*)pControl)->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(nAxis)));
                        return;
                    }
                }
                else
                {
                    ((CGuiButton*)pControl)->m_cText.m_cParams.SetText("***ERROR***");
                }
            }
        }
    }
}

// PC 0x00544060
void CPanelControllerDisplay::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (pControl->AsListBox() == NULL)
        {
            m_pManager->AsWarriorsManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONTROLLER_DISPLAY);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
            if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
            }
        }
    }
}

// PC 0x005440F0
void CPanelControllerDisplay::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    if (nWhichController != -1)
    {
        m_cSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_1] = g_aJoysticks[nWhichController].m_anSettings[JOYACTION_FIGHT_STYLE_1];
        m_cSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_2] = g_aJoysticks[nWhichController].m_anSettings[JOYACTION_FIGHT_STYLE_2];
        m_cSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_3] = g_aJoysticks[nWhichController].m_anSettings[JOYACTION_FIGHT_STYLE_3];
        m_cSettings.m_anJoystick[JOYACTION_FIGHT_STYLE_4] = g_aJoysticks[nWhichController].m_anSettings[JOYACTION_FIGHT_STYLE_4];
    }
    m_cSettings.Save();
    g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings = m_cSettings;
    OnExitNoSave(pControl, nParam);
}

void CPanelControllerDisplay::OnModeLeft(CGuiControl* pControl, long nParam)
{
    m_nReserved24620--;
    if (m_nReserved24620 < 0)
    {
        m_nReserved24620 = 2;
    }
}

void CPanelControllerDisplay::OnModeRight(CGuiControl* pControl, long nParam)
{
    m_nReserved24620++;
    if (m_nReserved24620 > 2)
    {
        m_nReserved24620 = 0;
    }
}

void CPanelControllerDisplay::UpdateScreenInfo()
{
}
