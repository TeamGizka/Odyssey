///////////////////////////////////////////////////////////////////////////////
//  lti_debug.cpp
//
//  The switches of the allocation log.
///////////////////////////////////////////////////////////////////////////////

struct LtiDebugMemDelta;

static LtiDebugMemDelta* s_pMemDeltas = 0;
static bool s_bAllocLogging = false;
static int s_nAllocHooks = 0;

// PC 0x00595850
bool LtiDebug_SetMemAllocDeltas(LtiDebugMemDelta* pDeltas)
{
    bool bWasActive = s_pMemDeltas != 0;
    bool bIsActive = pDeltas != 0;
    s_pMemDeltas = pDeltas;
    if (bWasActive != bIsActive)
    {
        if (bWasActive)
        {
            if (s_nAllocHooks > 0)
                s_nAllocHooks--;
        }
        else
        {
            s_nAllocHooks++;
        }
    }
    return bWasActive;
}

// PC 0x00595890
bool LtiDebug_EnableAllocLogging(bool bEnable)
{
    bool bWasActive = s_bAllocLogging;
    s_bAllocLogging = bEnable;
    if (bWasActive != bEnable)
    {
        if (bWasActive)
        {
            if (s_nAllocHooks > 0)
                s_nAllocHooks--;
        }
        else
        {
            s_nAllocHooks++;
        }
    }
    return bWasActive;
}
