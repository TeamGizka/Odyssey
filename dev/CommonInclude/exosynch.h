#ifndef _EXOSYNCH_H_
#define _EXOSYNCH_H_

#include <windows.h>

//
void CreateCriticalSection(void** ppCriticalSection);
void FreeCriticalSection(void** ppCriticalSection);
void LockCriticalSection(void** ppCriticalSection);
void UnlockCriticalSection(void** ppCriticalSection);

#endif
