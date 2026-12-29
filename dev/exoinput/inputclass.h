#ifndef _INPUTCLASS_H_
#define _INPUTCLASS_H_

///////////////////////////////////////////////////////////////////////////////
//  inputclass.h
//
//  An input class: what the controls of the gamepad do while the player is
//  in one part of the game.
///////////////////////////////////////////////////////////////////////////////

// The controls of a gamepad
#define CONTROL_DPAD_UP                 0
#define CONTROL_DPAD_DOWN               1
#define CONTROL_DPAD_LEFT               2
#define CONTROL_DPAD_RIGHT              3
#define CONTROL_A                       4
#define CONTROL_B                       5
#define CONTROL_X                       6
#define CONTROL_Y                       7
#define CONTROL_BLACK                   8
#define CONTROL_WHITE                   9
#define CONTROL_START                   10
#define CONTROL_BACK                    11
#define CONTROL_LEFT_TRIGGER            12
#define CONTROL_RIGHT_TRIGGER           13
#define CONTROL_RIGHT_THUMB             14
#define CONTROL_LEFT_THUMB              15
#define CONTROL_THUMB_LX                16
#define CONTROL_THUMB_LY                17
#define CONTROL_THUMB_RX                18
#define CONTROL_THUMB_RY                19
#define CONTROL_QUICK_1                 20
#define CONTROL_QUICK_2                 21
#define CONTROL_QUICK_3                 22
#define CONTROL_QUICK_4                 23
#define CONTROL_MOUSE_LEFT              24
#define CONTROL_MOUSE_MIDDLE            25
#define CONTROL_MOUSE_RIGHT             26
#define CONTROL_WHEEL_UP                27
#define CONTROL_WHEEL_DOWN              28
#define CONTROL_KEY_1                   29
#define CONTROL_KEY_2                   30
#define CONTROL_KEY_3                   31
#define CONTROL_KEY_4                   32
#define CONTROL_KEY_5                   33
#define CONTROL_KEY_6                   34
#define CONTROL_KEY_7                   35
#define CONTROL_KEY_8                   36
#define CONTROL_KEY_9                   37
#define CONTROL_KEY_10                  38
#define CONTROL_KEY_11                  39
#define CONTROL_KEY_12                  40
#define CONTROL_KEY_13                  41
#define CONTROL_KEY_14                  42
#define CONTROL_KEY_15                  43
#define NUM_CONTROLS                    44

// How a control sets its action
#define INPUT_MODE_ANALOG               0   // the position, -1 to 1
#define INPUT_MODE_PRESSED              1   // 1 or -1 in the frame it is pressed
#define INPUT_MODE_TRANSITION           2   // the last and the present position in one value
#define INPUT_MODE_TRIGGER              3   // how far a trigger is pulled, 0 to 1
#define INPUT_MODE_BUTTON               4   // 1 when it is pressed, -1 when it is released
#define INPUT_MODE_STATE                5   // bit 0 this frame, bit 1 the frame before
#define NUM_INPUT_MODES                 6

///////////////////////////////////////////////////////////////////////////////
//  CActionTrigger
//
//  The state of one action (28 bytes).
///////////////////////////////////////////////////////////////////////////////

class CActionTrigger
{
public:
    union
    {
        int m_nState;                       // +0, a button
        float m_fValue;                     // +0, an axis
    };
    int m_nHoldTime;                        // +4, the milliseconds it is held
    BOOL m_bReleased;                        // +8, let go after a short time
    BOOL m_bOpposite;                        // +12, both keys of the axis were down
    unsigned long m_nReleaseTime;           // +16
    int m_nNumTaps;                         // +20, the taps in a row
    int m_nLastValue;                       // +24, of the control when it was let go
};

///////////////////////////////////////////////////////////////////////////////
//  CInputClass
//
//  The actions of an input class, and for each control the action it sets.
///////////////////////////////////////////////////////////////////////////////

template <int NUM_ACTIONS>
class CInputClass
{
public:
    CInputClass()
    {
        for (int i = 0; i < NUM_CONTROLS; i++)
        {
            m_anActions[i] = -1;
            m_anModes[i] = GetDefaultMode(i);
        }
        memset(m_aActions, 0, sizeof(m_aActions));
        m_pActionsSec = NULL;
    }

    ~CInputClass()
    {
        delete[] m_pActionsSec;
    }

    // The actions of a second player
    BOOL AllocActionsSec()
    {
        delete[] m_pActionsSec;
        m_pActionsSec = new CActionTrigger[NUM_ACTIONS];
        return TRUE;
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
    void MapControl(int nControl, int nAction, int nMode)
    {
        if (nControl >= 0 && nControl < NUM_CONTROLS)
        {
            if (nAction == -1 || (nAction >= 0 && nAction < NUM_ACTIONS))
            {
                m_anActions[nControl] = nAction;
            }
            else
            {
                m_anActions[nControl] = -1;
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "action_id out of range");
            }

            // -1 keeps the mode
            if (nMode != -1)
            {
                if (nMode >= 0 && nMode < NUM_INPUT_MODES)
                {
                    m_anModes[nControl] = nMode;
                }
                else
                {
                    m_anModes[nControl] = GetDefaultMode(nControl);
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "mode_id out of range");
                }
            }
        }
        else
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "control_id out of range");
        }
    }

    int GetMappedControl(int nAction)
    {
        for (int i = 0; i < NUM_ACTIONS; i++)
        {
            if (m_anActions[i] == nAction)
                return i;
        }
        return -1;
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
    // PC 0x0040A920
    int GetDefaultMode(int nControl)
    {
        int nMode;
        switch (nControl)
        {
            case CONTROL_DPAD_UP:
            case CONTROL_DPAD_DOWN:
            case CONTROL_DPAD_LEFT:
            case CONTROL_DPAD_RIGHT:
                nMode = INPUT_MODE_PRESSED;
                break;
            case CONTROL_A:
            case CONTROL_B:
            case CONTROL_X:
            case CONTROL_Y:
            case CONTROL_BLACK:
            case CONTROL_WHITE:
            case CONTROL_START:
            case CONTROL_BACK:
            case CONTROL_RIGHT_THUMB:
            case CONTROL_LEFT_THUMB:
            case CONTROL_QUICK_1:
            case CONTROL_QUICK_2:
            case CONTROL_QUICK_3:
            case CONTROL_QUICK_4:
            case CONTROL_MOUSE_LEFT:
            case CONTROL_MOUSE_MIDDLE:
            case CONTROL_MOUSE_RIGHT:
            case CONTROL_WHEEL_UP:
            case CONTROL_WHEEL_DOWN:
            case CONTROL_KEY_1:
            case CONTROL_KEY_2:
            case CONTROL_KEY_3:
            case CONTROL_KEY_4:
            case CONTROL_KEY_5:
            case CONTROL_KEY_6:
            case CONTROL_KEY_7:
            case CONTROL_KEY_8:
            case CONTROL_KEY_9:
            case CONTROL_KEY_10:
            case CONTROL_KEY_11:
            case CONTROL_KEY_12:
            case CONTROL_KEY_13:
            case CONTROL_KEY_14:
            case CONTROL_KEY_15:
                nMode = INPUT_MODE_BUTTON;
                break;
            case CONTROL_LEFT_TRIGGER:
            case CONTROL_RIGHT_TRIGGER:
                nMode = INPUT_MODE_TRIGGER;
                break;
            case CONTROL_THUMB_LX:
            case CONTROL_THUMB_LY:
            case CONTROL_THUMB_RX:
            case CONTROL_THUMB_RY:
                nMode = INPUT_MODE_ANALOG;
                break;
            default:
                nMode = -1;
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Unrecognized control_id");
                break;
        }
        return nMode;
    }

    CActionTrigger* GetActions() { return m_aActions; }

    CActionTrigger m_aActions[NUM_ACTIONS];
    CActionTrigger* m_pActionsSec;
    int m_anActions[NUM_CONTROLS];          // the action of each control, or -1
    int m_anModes[NUM_CONTROLS];            // INPUT_MODE_*
};

#endif
