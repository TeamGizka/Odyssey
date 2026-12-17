namespace ECBase
{

template <class T>
ECRecycler<T>::ECRecycler(unsigned int a_nBlockSize)
    : m_nUsed(0)
    , m_CriticalSection(false, 0)
{
    if (a_nBlockSize > 0)
    {
        AllocBlock(a_nBlockSize);
    }
}

template <class T>
ECRecycler<T>::~ECRecycler()
{
    EC_ASSERT(m_nUsed == 0, L"Resource leak: %d objects not deleted in ECRecycler", m_nUsed);
    FreeAll();
    for (unsigned int nIndex = 0; nIndex < m_aBlocks.GetCount(); nIndex++)
    {
        operator delete(m_aBlocks[nIndex]);
    }
}

template <class T>
void ECRecycler<T>::FreeAll()
{
    if (m_nUsed != 0)
    {
        EC_LOG(EC::LogType_Warning, L"Manually releasing unreleased ECRecycler pointers");
    }
    for (unsigned int nIndex = 0; nIndex < m_nUsed; nIndex++)
    {
        Free(m_aObjects[nIndex]);
    }
    m_nUsed = 0;
}

template <class T>
bool ECRecycler<T>::AllocBlock(unsigned int a_nCount)
{
    EC_ASSERT(a_nCount != 0, L"Attempting to create an empty memory block, setting block size to 1.");
    if (a_nCount <= 1)
    {
        a_nCount = 1;
    }
    T* pBlock = (T*)operator new(sizeof(T) * a_nCount);
    if (pBlock == NULL)
    {
        return false;
    }
    m_aBlocks.Add(pBlock);
    unsigned int nIndex = m_aObjects.GetSize();
    m_aObjects.SetSize(nIndex + a_nCount);
    for (unsigned int nObject = 0; nObject < a_nCount; nObject++)
    {
        m_aObjects[nIndex + nObject] = &pBlock[nObject];
    }
    return true;
}

template <class T>
T* ECRecycler<T>::Alloc()
{
    T* pObject = NULL;
    Multithreading::SingleLock lock(&m_CriticalSection, false);
    if (lock.Lock(INFINITE))
    {
        unsigned int nSize = m_aObjects.GetSize();
        if (m_nUsed < nSize)
        {
            pObject = m_aObjects[m_nUsed++];
        }
        else
        {
            if (nSize <= 1)
            {
                nSize = 1;
            }
            if (AllocBlock(nSize))
            {
                pObject = m_aObjects[m_nUsed++];
            }
            else
            {
                EC_ASSERT(false, L"Unable to allocate memory. Pool size: %d", m_nUsed);
            }
        }
        lock.Unlock();
    }
    else
    {
        EC_ASSERT(false, L"Unable to lock critical section in Alloc function for ECRecycler");
    }
    return pObject;
}

template <class T>
T* ECRecycler<T>::New()
{
    T* pObject = Alloc();
    if (pObject != NULL)
    {
        new (pObject) T();
    }
    return pObject;
}

template <class T>
void ECRecycler<T>::Free(T*& a_pObject)
{
    Multithreading::SingleLock lock(&m_CriticalSection, false);
    lock.Lock(INFINITE);
    int nIndex = m_aObjects.Find(a_pObject);
    if (nIndex == -1)
    {
        EC_ASSERT(false, L"Attempted to free memory not managed by ECRecycler");
        return;
    }
    if (nIndex >= m_nUsed)
    {
        EC_ASSERT(false, L"Attempted to free an unallocated pointer in ECRecycler (check if it was already freed)");
        return;
    }
    a_pObject->~T();
    m_aObjects[nIndex] = m_aObjects[--m_nUsed];
    m_aObjects[m_nUsed] = a_pObject;
    a_pObject = NULL;
}

}
