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

#define STRREF_YES                  0x8980
#define STRREF_NO                   0x8981
#define STRREF_CONFIRM_SAVE         0x1A1EF
#define STRREF_SELECT_ACTION        0x1FE59
#define STRREF_PRESS_KEY_OR_MOUSE   0x1FE5A
#define STRREF_PRESS_KEY            0x1FE5B
#define STRREF_NOT_BOUND            0x1FE5C
#define STRREF_BOUND                0x1FE5D
#define STRREF_CANNOT_REBIND        0x1FE6E
#define STRREF_PRESS_BUTTON         0x1FC49
#define STRREF_PRESS_LEFT_RIGHT     0x1FE81
#define STRREF_BUTTON_OR_TRIGGERS   0x1FE82
#define STRREF_DPAD                 0x1FE87
#define STRREF_CANNOT_CHANGE        0x1FE88

// The actions whose keys stay as they are.
#define ACTION_FIXED_1              13
#define ACTION_FIXED_2              29

// Only these actions can have a mouse button.
#define ACTION_FIRST_MOUSE          4
#define ACTION_LAST_MOUSE           11

// The rows of the controller list: four axes, two sticks, then the buttons.
#define ROW_LAST_AXIS               3
#define ROW_FIRST_BUTTON            6
#define ROW_TRIGGERS                14
#define ROW_DPAD                    15
#define NUM_AXIS_ACTIONS            4

// The row of the list is an action; four actions have no row.
static inline int RowToAction(int nRow)
{
    return nRow >= ROW_FIRST_BUTTON ? nRow + NUM_AXIS_ACTIONS : nRow;
}

// A control that can be clicked, and one that cannot.
static inline void SetHilightOnOver(CGuiControl& cControl, BOOL bHilight)
{
    cControl.m_bHilightOnOver = bHilight;
    if (bHilight)
    {
        cControl.m_bSelectable = FALSE;
        cControl.m_bIgnoreMouse = FALSE;
    }
}

static inline void SetMouseClicks(CGuiControl& cControl, BOOL bClicks)
{
    cControl.m_bMouseClicks = bClicks;
    if (bClicks)
    {
        cControl.m_bIgnoreMouse = FALSE;
    }
}

static inline void SetIgnoreMouse(CGuiControl& cControl, BOOL bIgnore)
{
    cControl.m_bIgnoreMouse = bIgnore;
    if (bIgnore)
    {
        cControl.m_bMouseClicks = FALSE;
        cControl.m_bHilightOnOver = FALSE;
        cControl.m_bSelectable = FALSE;
    }
}

// PC 0x00543500
void CPanelControlDisplay::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == 1)
    {
        if (m_nShowMode == CONTROL_MODE_SELECT && m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            int nColumn = m_nColumn == 0;
            m_lbKeys[nColumn].SetSelectedControl(m_lbKeys[m_nColumn].m_nSelectedItem, FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
            m_nColumn = nColumn;
            m_lbAction.SetSelectedControl(m_lbKeys[nColumn].m_nSelectedItem, FALSE);
        }
    }
}

void CPanelControlDisplay::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == 1)
    {
        if (m_nShowMode == CONTROL_MODE_SELECT && m_pActiveControl != NULL && m_pActiveControl->AsCGuiListBox() != NULL)
        {
            int nColumn = m_nColumn == 0;
            m_lbKeys[nColumn].SetSelectedControl(m_lbKeys[m_nColumn].m_nSelectedItem, FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(-1, FALSE);
            m_nColumn = nColumn;
            m_lbAction.SetSelectedControl(m_lbKeys[nColumn].m_nSelectedItem, FALSE);
        }
    }
}

// PC 0x005435E0
void CPanelControlDisplay::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->PlayGuiSound(1);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONTROL_DISPLAY);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        if (!g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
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

// PC 0x005436A0
void CPanelControllerDisplay::SetWaitTimer()
{
    m_nWaitTime = CONTROL_MODE_WAIT_TIME;
    m_nWaitStart = GetTickCount();
}

// PC 0x005436C0
void CPanelControllerDisplay::SetNextShowMode()
{
    switch (m_nShowMode)
    {
        case CONTROL_MODE_START:
            m_nShowMode = CONTROL_MODE_SELECT;
            if (m_lbBound.m_nSelectedItem == ROW_DPAD)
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
            SetIgnoreMouse(m_lbAction, FALSE);
            m_lbBound.SetClickSelectItems(FALSE);
            SetIgnoreMouse(m_lbBound, FALSE);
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
                        if (stricmp(m_cSettings.GetJoystickSettingName(16), "-") == 0 ||
                            stricmp(m_cSettings.GetJoystickSettingName(17), "-") == 0 || g_bSharedTriggers)
                        {
                            strcpy(szText, m_cSettings.GetJoystickSettingName(18));
                        }
                        else
                        {
                            STR_RES cFormat;
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_BUTTON_OR_TRIGGERS, cFormat, 0, FALSE, TRUE);
                            sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetJoystickSettingName(18),
                                    m_cSettings.GetJoystickSettingName(17), m_cSettings.GetJoystickSettingName(16));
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
            SetIgnoreMouse(m_lbAction, FALSE);
            m_lbBound.SetClickSelectItems(FALSE);
            SetIgnoreMouse(m_lbBound, FALSE);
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
                        if (stricmp(m_cSettings.GetJoystickSettingName(16), "-") == 0 ||
                            stricmp(m_cSettings.GetJoystickSettingName(17), "-") == 0 || g_bSharedTriggers)
                        {
                            strcpy(szText, m_cSettings.GetJoystickSettingName(18));
                        }
                        else
                        {
                            STR_RES cFormat;
                            g_pExoBase->GetTlkTable()->Fetch(STRREF_BUTTON_OR_TRIGGERS, cFormat, 0, FALSE, TRUE);
                            sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetJoystickSettingName(18),
                                    m_cSettings.GetJoystickSettingName(17), m_cSettings.GetJoystickSettingName(16));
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

// PC 0x00543DE0
void CPanelControllerDisplay::OnLeft(CGuiControl* pControl, long nParam)
{
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_AXIS)
    {
        int nAxis = m_lbBound.m_nSelectedItem;
        CGuiButton* pButton = (CGuiButton*)m_lbBound.GetSelectedControl();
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
                        pButton->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(nAxis)));
                        return;
                    }
                }
                else
                {
                    pButton->m_cText.m_cParams.SetText("***ERROR***");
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
        int nAxis = m_lbBound.m_nSelectedItem;
        CGuiButton* pButton = (CGuiButton*)m_lbBound.GetSelectedControl();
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
                        pButton->m_cText.m_cParams.SetStrRef(m_cSettings.StrToStrRef(m_cSettings.GetJoystickSettingName(nAxis)));
                        return;
                    }
                }
                else
                {
                    pButton->m_cText.m_cParams.SetText("***ERROR***");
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
            m_pManager->AsWarriorsManager()->PlayGuiSound(1);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONTROLLER_DISPLAY);
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
            if (!g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
            }
        }
    }
}

// PC 0x005440F0
void CPanelControllerDisplay::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    if (g_nJoystick != -1)
    {
        m_cSettings.m_anJoystick[6] = g_aJoysticks[g_nJoystick].m_anSettings[6];
        m_cSettings.m_anJoystick[7] = g_aJoysticks[g_nJoystick].m_anSettings[7];
        m_cSettings.m_anJoystick[8] = g_aJoysticks[g_nJoystick].m_anSettings[8];
        m_cSettings.m_anJoystick[9] = g_aJoysticks[g_nJoystick].m_anSettings[9];
    }
    m_cSettings.Save();
    g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings = m_cSettings;
    OnExitNoSave(pControl, nParam);
}

// PC 0x005441B0
void CPanelControlDisplay::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    if ((nParam == -1 || nParam == 1) && m_nShowMode == CONTROL_MODE_SELECT)
    {
        m_lbAction.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
        m_lbKeys[0].m_nTopVisibleItem = m_lbAction.m_nTopVisibleItem;
        if (m_lbKeys[0].GetSelectedControl() != NULL)
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
        }
        else
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
        }
        m_lbKeys[1].m_nTopVisibleItem = m_lbAction.m_nTopVisibleItem;
        if (m_lbKeys[1].GetSelectedControl() != NULL)
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
        }
        else
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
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
        m_lbKeys[0].m_nTopVisibleItem = m_lbAction.m_nTopVisibleItem;
        if (m_lbKeys[0].GetSelectedControl() != NULL)
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
        }
        else
        {
            m_lbKeys[0].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
        }
        m_lbKeys[1].m_nTopVisibleItem = m_lbAction.m_nTopVisibleItem;
        if (m_lbKeys[1].GetSelectedControl() != NULL)
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
        }
        else
        {
            m_lbKeys[1].SetSelectedControl(m_lbAction.m_nSelectedItem, FALSE);
            m_lbKeys[1].SetSelectedControl(-1, FALSE);
        }
    }
}

// PC 0x00544370
CPanelControlDisplay::~CPanelControlDisplay()
{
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
            if (m_lbAction.m_nSelectedItem == 0)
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
            m_lbAction.SetSelectedControl(m_lbAction.m_lItems.num - 1, TRUE);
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
            if (m_lbAction.m_nSelectedItem == m_lbAction.m_lItems.num - 1)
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
        int nSelected = pControl->AsCGuiListBox()->m_nSelectedItem;
        if (pControl == &m_lbKeys[0])
        {
            SetActiveControl(&m_lbAction, FALSE);
            m_nColumn = 0;
            if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbAction.m_nSelectedItem)
            {
                CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
                m_lbAction.m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
                m_lbAction.SetSelectedControl(nSelected, FALSE);
            }
            m_lbKeys[1].m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
            m_lbKeys[1].SetSelectedControl(pControl->AsCGuiListBox()->m_nSelectedItem, FALSE);
            m_lbKeys[1].SetSelectedControl(-1, FALSE);
        }
        else if (pControl == &m_lbKeys[1])
        {
            SetActiveControl(&m_lbAction, FALSE);
            m_nColumn = 1;
            if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbAction.m_nSelectedItem)
            {
                CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
                m_lbAction.m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
                m_lbAction.SetSelectedControl(nSelected, FALSE);
            }
            m_lbKeys[0].m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
            m_lbKeys[0].SetSelectedControl(pControl->AsCGuiListBox()->m_nSelectedItem, FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
        }
        else if (pControl == &m_lbAction)
        {
            SetActiveControl(&m_lbAction, FALSE);
            m_lbKeys[0].m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
            m_lbKeys[0].SetSelectedControl(pControl->AsCGuiListBox()->m_nSelectedItem, FALSE);
            m_lbKeys[0].SetSelectedControl(-1, FALSE);
            m_lbKeys[1].m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
            m_lbKeys[1].SetSelectedControl(pControl->AsCGuiListBox()->m_nSelectedItem, FALSE);
            m_lbKeys[1].SetSelectedControl(-1, FALSE);
            m_lbKeys[m_nColumn].SetSelectedControl(pControl->AsCGuiListBox()->m_nSelectedItem, FALSE);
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
            if (!g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
            }
        }
    }
}

// PC 0x00544B80
void CPanelControlDisplay::OnSetDefault(CGuiControl* pControl, long nParam)
{
    for (int nAction = 0; nAction < m_lbKeys[0].m_lItems.num; nAction++)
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

// PC 0x00544D10
void CPanelControllerDisplay::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_bPassInputToControl = FALSE;
    m_lbBound.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    CGuiListBox* pAction = &m_lbAction;
    short nTopItem = m_lbBound.m_nTopVisibleItem;
    pAction->m_nTopVisibleItem = nTopItem;
    pAction->SetSelectedControl(m_lbBound.GetSelectedItem(), FALSE);
    if (m_lbBound.m_nSelectedItem == ROW_DPAD)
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
    pAction->m_nTopVisibleItem = nTopItem;
    pAction->SetSelectedControl(m_lbBound.GetSelectedItem(), FALSE);
    if (m_lbBound.m_nSelectedItem == ROW_DPAD)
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

// PC 0x005450C0
void CPanelControllerDisplay::OnReboundConfirmYes(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nConflictAction != -1 && m_nNewButton != -1)
        {
            m_cSettings.m_anJoystick[m_nConflictAction] = -1;
            int nAction = m_lbAction.m_nSelectedItem;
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
            if (m_lbAction.m_nSelectedItem == 0)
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
                pAction->m_nTopVisibleItem = nTopItem;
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
    if (m_lbBound.m_nSelectedItem == ROW_DPAD)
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
            if (m_lbAction.GetNumItems() - 1 == m_lbAction.GetSelectedItem())
            {
                if (nParam == -1)
                {
                    m_lbAction.SetSelectedControl(-1, FALSE);
                    m_lbBound.SetSelectedControl(-1, FALSE);
                    SetActiveControl(&m_btnAccept, FALSE);
                }
            }
            else if (nParam == -1 && m_nShowMode == CONTROL_MODE_SELECT)
            {
                m_bPassInputToControl = FALSE;
                m_lbBound.HandleInputEvent(GUIEVENT_DOWN, nParam);
                CGuiListBox* pAction = &m_lbAction;
                short nTopItem = m_lbBound.m_nTopVisibleItem;
                pAction->m_nTopVisibleItem = nTopItem;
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
    if (m_lbBound.m_nSelectedItem == ROW_DPAD)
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
            int nSelected = pControl->AsCGuiListBox()->m_nSelectedItem;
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
                if (nSelected >= 0 && nSelected < m_nNumActions && nSelected != m_lbAction.m_nSelectedItem)
                {
                    CGuiButton* pButton = pControl->AsCGuiListBox()->GetSelectedControl()->AsButton();
                    m_lbAction.m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
                    m_lbAction.SetSelectedControl(nSelected, FALSE);
                }
            }
            else if (pControl == &m_lbAction)
            {
                m_lbBound.m_nTopVisibleItem = pControl->AsCGuiListBox()->m_nTopVisibleItem;
                m_lbBound.SetSelectedControl(pControl->AsCGuiListBox()->m_nSelectedItem, FALSE);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
            if (!g_pAppBase->GetGuiManager()->m_bGameSceneSaved)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS_CONTROL, 0);
            }
        }
    }
}

// PC 0x00545930
void CPanelControllerDisplay::OnSetDefault(CGuiControl* pControl, long nParam)
{
    for (int nRow = 0; nRow < m_lbBound.m_lItems.num; nRow++)
    {
        m_cSettings.m_anJoystick[RowToAction(nRow)] = m_cSettings.GetDefaultJoystickSetting(RowToAction(nRow));
        if (nRow == ROW_TRIGGERS)
        {
            char szText[128];
            memset(szText, 0, sizeof(szText));
            if (stricmp(m_cSettings.GetJoystickSettingName(16), "-") == 0 ||
                stricmp(m_cSettings.GetJoystickSettingName(17), "-") == 0 || g_bSharedTriggers)
            {
                strcpy(szText, m_cSettings.GetJoystickSettingName(18));
            }
            else
            {
                STR_RES cFormat;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_BUTTON_OR_TRIGGERS, cFormat, 0, FALSE, TRUE);
                sprintf(szText, cFormat.m_sString.CStr(), m_cSettings.GetJoystickSettingName(18),
                        m_cSettings.GetJoystickSettingName(17), m_cSettings.GetJoystickSettingName(16));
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

// PC 0x00545BD0
void CPanelControlDisplay::OnOk(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 && (m_nShowMode == CONTROL_MODE_SELECT || m_nShowMode == CONTROL_MODE_START))
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(1);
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
            SetIgnoreMouse(m_lbAction, FALSE);
            SetIgnoreMouse(m_lbKeys[0], FALSE);
            SetIgnoreMouse(m_lbKeys[1], FALSE);
            SetIgnoreMouse(m_btnAccept, FALSE);
            SetHilightOnOver(m_btnAccept, TRUE);
            SetMouseClicks(m_btnAccept, TRUE);
            SetIgnoreMouse(m_btnCancel, FALSE);
            SetHilightOnOver(m_btnCancel, TRUE);
            SetMouseClicks(m_btnCancel, TRUE);
            SetIgnoreMouse(m_btnDefault, FALSE);
            SetHilightOnOver(m_btnDefault, TRUE);
            SetMouseClicks(m_btnDefault, TRUE);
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
            SetIgnoreMouse(m_lbAction, FALSE);
            SetIgnoreMouse(m_lbKeys[0], FALSE);
            SetIgnoreMouse(m_lbKeys[1], FALSE);
            SetIgnoreMouse(m_btnAccept, FALSE);
            SetHilightOnOver(m_btnAccept, TRUE);
            SetMouseClicks(m_btnAccept, TRUE);
            SetIgnoreMouse(m_btnCancel, FALSE);
            SetHilightOnOver(m_btnCancel, TRUE);
            SetMouseClicks(m_btnCancel, TRUE);
            SetIgnoreMouse(m_btnDefault, FALSE);
            SetHilightOnOver(m_btnDefault, TRUE);
            SetMouseClicks(m_btnDefault, TRUE);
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

// PC 0x005462B0
void CPanelControllerDisplay::OnOk(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 && (m_nShowMode == CONTROL_MODE_SELECT || m_nShowMode == CONTROL_MODE_START))
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(1);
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
        int nAction = m_lbBound.m_nSelectedItem;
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
                SetIgnoreMouse(m_lbAction, FALSE);
                m_lbBound.SetClickSelectItems(FALSE);
                SetIgnoreMouse(m_lbBound, FALSE);
                SetIgnoreMouse(m_btnAccept, FALSE);
                SetIgnoreMouse(m_btnCancel, FALSE);
                SetIgnoreMouse(m_btnDefault, FALSE);
                SetHilightOnOver(m_btnAccept, TRUE);
                SetMouseClicks(m_btnAccept, TRUE);
                SetHilightOnOver(m_btnCancel, TRUE);
                SetMouseClicks(m_btnCancel, TRUE);
                SetHilightOnOver(m_btnDefault, TRUE);
                SetMouseClicks(m_btnDefault, TRUE);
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
                    SetIgnoreMouse(m_lbAction, TRUE);
                    m_lbBound.SetClickSelectItems(TRUE);
                    SetIgnoreMouse(m_lbBound, TRUE);
                    SetIgnoreMouse(m_btnAccept, FALSE);
                    SetHilightOnOver(m_btnAccept, FALSE);
                    SetMouseClicks(m_btnAccept, TRUE);
                    SetIgnoreMouse(m_btnCancel, FALSE);
                    SetHilightOnOver(m_btnCancel, FALSE);
                    SetMouseClicks(m_btnCancel, TRUE);
                    SetIgnoreMouse(m_btnDefault, FALSE);
                    SetHilightOnOver(m_btnDefault, FALSE);
                    SetMouseClicks(m_btnDefault, TRUE);
                }
                else if (nAction == 4 || nAction == 5 || (nAction >= 10 && nAction <= 18))
                {
                    m_lblDirections.m_cText.m_cParams.SetStrRef(STRREF_PRESS_BUTTON);
                    SetWaitTimer();
                    m_lbAction.SetClickSelectItems(TRUE);
                    SetIgnoreMouse(m_lbAction, TRUE);
                    m_lbBound.SetClickSelectItems(TRUE);
                    SetIgnoreMouse(m_lbBound, TRUE);
                    SetIgnoreMouse(m_btnAccept, FALSE);
                    SetHilightOnOver(m_btnAccept, FALSE);
                    SetMouseClicks(m_btnAccept, TRUE);
                    SetIgnoreMouse(m_btnCancel, FALSE);
                    SetHilightOnOver(m_btnCancel, FALSE);
                    SetMouseClicks(m_btnCancel, TRUE);
                    SetIgnoreMouse(m_btnDefault, FALSE);
                    SetHilightOnOver(m_btnDefault, FALSE);
                    SetMouseClicks(m_btnDefault, TRUE);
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

// PC 0x00546960
void CPanelControlDisplay::OnSelect(CGuiControl* pControl, long nParam)
{
    if (m_pActiveControl != &m_btnAccept && m_pActiveControl != &m_btnCancel && m_pActiveControl != &m_btnDefault)
    {
        int nAction = m_lbKeys[m_nColumn].m_nSelectedItem;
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
            char szAction[128];
            if (nAction >= ACTION_FIRST_MOUSE && nAction <= ACTION_LAST_MOUSE)
            {
                STR_RES cFormat;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_PRESS_KEY_OR_MOUSE, cFormat, 0, FALSE, TRUE);
                m_cSettings.GetActionName(nAction, szAction);
                sprintf(szText, cFormat.m_sString.CStr(), szAction);
            }
            else
            {
                STR_RES cFormat;
                g_pExoBase->GetTlkTable()->Fetch(STRREF_PRESS_KEY, cFormat, 0, FALSE, TRUE);
                m_cSettings.GetActionName(nAction, szAction);
                sprintf(szText, cFormat.m_sString.CStr(), szAction);
            }
            m_lblDirections.m_cText.m_cParams.SetText(szText);
            SetNextShowMode();
            SetIgnoreMouse(m_lbAction, TRUE);
            SetIgnoreMouse(m_lbKeys[0], TRUE);
            SetIgnoreMouse(m_lbKeys[1], TRUE);
            SetIgnoreMouse(m_btnAccept, TRUE);
            SetIgnoreMouse(m_btnCancel, TRUE);
            SetIgnoreMouse(m_btnDefault, TRUE);
        }
    }
}

// PC 0x00546C00
void CPanelControlDisplay::OnReboundConfirmYes(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nConflictAction != -1 && m_nNewKey != -1)
        {
            int nAction = m_lbAction.m_nSelectedItem;
            m_cSettings.m_anKeys[m_nConflictAction][m_nConflictColumn] = 0;
            m_cSettings.m_anKeys[nAction][m_nColumn + 1] = m_nNewKey;
        }
        OnReboundConfirmNo(pControl, nParam);
        m_nShowMode = CONTROL_MODE_NOT_BOUND;
        SetNextShowMode();
    }
}
