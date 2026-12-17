#include "../MemoryMan/MemManager.h"

// PC 0x00413660
void* operator new(size_t a_nSize)
{
    return MemManager::Allocate(a_nSize, MemManager::DEFAULT_ALIGNMENT);
}

// PC 0x00413680
void ECPushMemoryPool(unsigned int a_nPool)
{
    MemManager::PushPool(a_nPool);
}

// PC 0x00413690
void ECPopMemoryPool(unsigned int a_nPool) throw()
{
    MemManager::PopPool(a_nPool);
}

// PC 0x004136A0
void* ECReallocate(void* a_pMemory, size_t a_nSize)
{
    if (a_pMemory == NULL)
    {
        return operator new(a_nSize);
    }
    return MemManager::Reallocate(a_pMemory, a_nSize);
}

// PC 0x004136C0
void operator delete(void* a_pMemory)
{
    MemManager::Free(a_pMemory);
}

// PC 0x004136D0
void* ECAllocateAligned(unsigned int a_nAlignmentShift, unsigned int a_nSize)
{
    return MemManager::Allocate(a_nSize, a_nAlignmentShift);
}

// PC 0x00413700
void* operator new(size_t a_nSize, unsigned int a_nPool)
{
    ECMemoryPoolScope scope(a_nPool);
    return MemManager::Allocate(a_nSize, MemManager::DEFAULT_ALIGNMENT);
}
