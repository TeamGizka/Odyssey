#ifndef _EXOSYNCH_H_
#define _EXOSYNCH_H_

#include <windows.h>

// A critical section held through an untyped handle, created on first use.
void CreateCriticalSection(void** ppCriticalSection);
void FreeCriticalSection(void** ppCriticalSection);
void LockCriticalSection(void** ppCriticalSection);
void UnlockCriticalSection(void** ppCriticalSection);

#endif
