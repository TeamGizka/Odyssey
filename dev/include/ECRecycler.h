#ifndef ECRECYCLER_H
#define ECRECYCLER_H

#include <new>
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/Synchronization/CriticalSection.h"
#include "../Shared/Synchronization/SingleLock.h"
#include "../Shared/Logging.h"

namespace ECBase
{

template <class T>
class ECRecycler
{
public:
    ECRecycler(unsigned int a_nBlockSize);
    ~ECRecycler();

    T* Alloc();
    T* New();
    void Free(T*& a_pObject);
    void FreeAll();

private:
    bool AllocBlock(unsigned int a_nCount);

    ECDynArray<void*>               m_aBlocks;
    ECDynArray<T*>                  m_aObjects;
    unsigned int                    m_nUsed;
    Multithreading::CriticalSection m_CriticalSection;
};

}

#include "ECRecycler.inl"

#endif // ECRECYCLER_H
