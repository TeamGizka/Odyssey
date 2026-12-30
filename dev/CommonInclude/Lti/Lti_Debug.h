#ifndef LTI_DEBUG_H
#define LTI_DEBUG_H

///////////////////////////////////////////////////////////////////////////////
//  Lti_Debug.h
//
//  The switches of the allocation log and the report of an exception.
///////////////////////////////////////////////////////////////////////////////

struct _EXCEPTION_POINTERS;

struct LtiDebugMemDeltaEntry
{
    unsigned int m_nSize;
    int m_nCount;
    int m_nDelta;
};

struct LtiDebugMemDelta
{
    int m_nEntries;
    LtiDebugMemDeltaEntry* m_pEntries;
    int m_nMaxEntries;
    int m_nFirstAlloc;
    int m_nLastAlloc;
    int m_nTotalDelta;
};

bool LtiDebug_EnableAllocLogging(bool bEnable);
bool LtiDebug_SetMemAllocDeltas(LtiDebugMemDelta* pDeltas);
void LtiDebug_CheckMemory();
void LtiDebug_Init();
void LtiDebug_Shutdown();
void LtiDebug_LogStackTrace(const char* sMessage, const char* sFile, int nLine);
int LtiDebug_HandleException(_EXCEPTION_POINTERS* pPointers);

#endif
