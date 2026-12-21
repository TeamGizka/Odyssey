#include "exosynch.h"

// PC 0x0065FBB0
void CreateCriticalSection(void** ppCriticalSection)
{
    if (*ppCriticalSection == NULL)
    {
        CRITICAL_SECTION* pCriticalSection = new CRITICAL_SECTION;
        InitializeCriticalSection(pCriticalSection);
        *ppCriticalSection = pCriticalSection;
    }
}

// PC 0x0065FBE0
void FreeCriticalSection(void** ppCriticalSection)
{
    CRITICAL_SECTION* pCriticalSection = (CRITICAL_SECTION*)*ppCriticalSection;

    if (pCriticalSection != NULL)
    {
        DeleteCriticalSection(pCriticalSection);
        delete pCriticalSection;
        *ppCriticalSection = NULL;
    }
}

// PC 0x0065FC10
void LockCriticalSection(void** ppCriticalSection)
{
    EnterCriticalSection((CRITICAL_SECTION*)*ppCriticalSection);
}

// PC 0x0065FC20
void UnlockCriticalSection(void** ppCriticalSection)
{
    LeaveCriticalSection((CRITICAL_SECTION*)*ppCriticalSection);
}
