#ifndef MEMMANAGER_H
#define MEMMANAGER_H

#include <stddef.h>

namespace MemManager
{

enum
{
    DEFAULT_ALIGNMENT = -1,
    INVALID_POOL = 0xFFFFFFFF
};

bool Initialize();
void* Allocate(size_t a_nSize, int a_nAlignment);
void* Reallocate(void* a_pMemory, size_t a_nSize);
void Free(void* a_pMemory);
size_t GetAllocationSize(void* a_pMemory);
unsigned int GetCurrentPool();
void PushPool(unsigned int a_nPool);
void PopPool(unsigned int a_nPool);

}

void* ECAllocateAligned(unsigned int a_nAlignmentShift, unsigned int a_nSize);
void* ECReallocate(void* a_pMemory, size_t a_nSize);
void ECPushMemoryPool(unsigned int a_nPool);
void ECPopMemoryPool(unsigned int a_nPool) throw();

class ECMemoryPoolScope
{
public:
    ECMemoryPoolScope(unsigned int a_nPool)
        : m_nPool(a_nPool)
    {
        ECPushMemoryPool(m_nPool);
    }
    // PC 0x004136F0
    ~ECMemoryPoolScope()
    {
        ECPopMemoryPool(m_nPool);
    }

private:
    unsigned int m_nPool;
};

void* operator new(size_t a_nSize, unsigned int a_nPool);

#endif // MEMMANAGER_H
