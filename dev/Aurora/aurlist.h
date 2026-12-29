#ifndef MATH3D_AURLIST_H
#define MATH3D_AURLIST_H

#include <string.h>

template <class T> class List
{
public:

    enum { INITIAL_ALLOCATION = 8 };

    List(int nAllocated = 0);
    List(const List<T>& other);
    ~List();
    void Remove(const T& item);
    void RemoveAny(const T& item);
    void SetSize(int nSize);
    void Add(const T& item);
    void AddList(const List<T>& other);
    List<T>& operator=(const List<T>& other);
    void AddUnique(const T& item);
    void Insert(const T& item, int nIndex);
    void DelIndex(int nIndex);
    void EnsureCapacity(int nCapacity);
    void allocate(int nAllocated);

    int IndexOf(const T& item) const;

    int IndexOfAny(const T& item) const
    {
        for (int i = 0; i < m_nCount; i++)
        {
            if (m_pList[i] == item)
            {
                return i;
            }
        }
        return -1;
    }

    int Contains(const T& item) const
    {
        int nFound = 0;
        for (int i = 0; i < m_nCount; i++)
        {
            if (m_pList[i] == item)
            {
                nFound++;
            }
        }
        return nFound;
    }

    T& operator[](int nIndex)
    {
        return m_pList[nIndex];
    }

    const T& operator[](int nIndex) const
    {
        return m_pList[nIndex];
    }

    int GetSize() const
    {
        return m_nCount;
    }

    T* m_pList;
    int m_nCount;
    int m_nAllocated;
};

template <class T> List<T>::List(int nAllocated)
{
    m_nCount = 0;
    m_nAllocated = 0;
    m_pList = 0;
    allocate(nAllocated);
}

template <class T> List<T>::List(const List<T>& other)
{
    int nCount = other.m_nCount;

    m_nCount = 0;
    m_nAllocated = 0;
    m_pList = 0;
    allocate(nCount);
    m_nCount = nCount;
    for (int i = 0; i < nCount; i++)
    {
        m_pList[i] = other.m_pList[i];
    }
}

template <class T> List<T>::~List()
{
    if (m_pList != 0)
    {
        delete[] m_pList;
    }
}

template <class T> void List<T>::Remove(const T& item)
{
    DelIndex(IndexOf(item));
}

template <class T> void List<T>::RemoveAny(const T& item)
{
    int nIndex = IndexOfAny(item);

    if (nIndex >= 0)
    {
        DelIndex(nIndex);
    }
}

template <class T> void List<T>::SetSize(int nSize)
{
    allocate(nSize);
    m_nCount = nSize;
}

template <class T> void List<T>::Add(const T& item)
{
    if (m_nCount == m_nAllocated)
    {
        allocate(m_nAllocated ? m_nAllocated * 2 : INITIAL_ALLOCATION);
    }
    m_pList[m_nCount++] = item;
}

template <class T> void List<T>::AddList(const List<T>& other)
{
    EnsureCapacity(m_nCount + other.m_nCount);
    memcpy(m_pList + m_nCount, other.m_pList, other.m_nCount * sizeof(T));
    m_nCount += other.m_nCount;
}

template <class T> List<T>& List<T>::operator=(const List<T>& other)
{
    int nCount = other.m_nCount;

    m_nCount = 0;
    allocate(nCount);
    m_nCount = nCount;
    for (int i = 0; i < nCount; i++)
    {
        m_pList[i] = other.m_pList[i];
    }
    return *this;
}

template <class T> void List<T>::AddUnique(const T& item)
{
    if (!Contains(item))
    {
        Add(item);
    }
}

template <class T> void List<T>::Insert(const T& item, int nIndex)
{
    EnsureCapacity(m_nCount + 1);
    for (int i = m_nCount++; i > nIndex; i--)
    {
        m_pList[i] = m_pList[i - 1];
    }
    m_pList[nIndex] = item;
}

template <class T> void List<T>::DelIndex(int nIndex)
{
    m_nCount--;
    while (nIndex < m_nCount)
    {
        m_pList[nIndex] = m_pList[nIndex + 1];
        nIndex++;
    }
}

template <class T> void List<T>::EnsureCapacity(int nCapacity)
{
    if (nCapacity > m_nAllocated)
    {
        int nAllocated = m_nAllocated ? m_nAllocated * 2 : INITIAL_ALLOCATION;

        while (nAllocated < nCapacity)
        {
            nAllocated *= 2;
        }
        allocate(nAllocated);
    }
}

template <class T> void List<T>::allocate(int nAllocated)
{
    T* pOldList = m_pList;
    int nCopy = nAllocated < m_nCount ? nAllocated : m_nCount;

    if (nAllocated != 0)
    {
        m_pList = new T[nAllocated];
        if (m_pList != 0)
        {
            m_nAllocated = nAllocated;
        }
        else
        {
            m_pList = pOldList;
            return;
        }
    }
    else
    {
        m_nAllocated = 0;
        m_pList = 0;
    }
    for (int i = 0; i < nCopy; i++)
    {
        m_pList[i] = pOldList[i];
    }
    if (pOldList != 0)
    {
        delete[] pOldList;
    }
}

template <class T> int List<T>::IndexOf(const T& item) const
{
    for (int i = 0; i < m_nCount; i++)
    {
        if (m_pList[i] == item)
        {
            return i;
        }
    }
    return -1;
}

// A list that holds no spare room: every change of size reallocates.
template <class T> class TightList
{
public:
    TightList()
    {
        m_nCount = 0;
        m_pList = 0;
    }

    ~TightList();

    void SetSize(int nCount);

    void Clear()
    {
        SetSize(0);
    }

    void Add(const T& item);
    void AddUnique(const T& item)
    {
        int nFound = 0;
        for (int i = 0; i < m_nCount; i++)
        {
            if (m_pList[i] == item)
            {
                nFound++;
            }
        }
        if (nFound == 0)
        {
            SetSize(m_nCount + 1);
            m_pList[m_nCount - 1] = item;
        }
    }
    void Remove(const T& item);
    void DelIndex(int nIndex);

    int IndexOf(const T& item) const
    {
        for (int i = 0; i < m_nCount; i++)
        {
            if (m_pList[i] == item)
            {
                return i;
            }
        }
        return -1;
    }

    int Contains(const T& item) const
    {
        int nFound = 0;
        for (int i = 0; i < m_nCount; i++)
        {
            if (m_pList[i] == item)
            {
                nFound++;
            }
        }
        return nFound;
    }

    T& operator[](int nIndex)
    {
        return m_pList[nIndex];
    }

    int GetSize() const
    {
        return m_nCount;
    }

    T* m_pList;
    int m_nCount;
};

template <class T> TightList<T>::~TightList()
{
    delete[] m_pList;
}

template <class T> void TightList<T>::SetSize(int nCount)
{
    T* pOldList = m_pList;
    int nCopy = nCount < m_nCount ? nCount : m_nCount;
    m_nCount = nCount;
    if (nCount != 0)
    {
        m_pList = new T[m_nCount];
    }
    else
    {
        m_pList = 0;
    }
    for (int i = 0; i < nCopy; i++)
    {
        m_pList[i] = pOldList[i];
    }
    if (pOldList != 0)
    {
        delete[] pOldList;
    }
}

template <class T> void TightList<T>::Add(const T& item)
{
    SetSize(m_nCount + 1);
    m_pList[m_nCount - 1] = item;
}

template <class T> void TightList<T>::Remove(const T& item)
{
    DelIndex(IndexOf(item));
}

template <class T> void TightList<T>::DelIndex(int nIndex)
{
    while (nIndex < m_nCount - 1)
    {
        m_pList[nIndex] = m_pList[nIndex + 1];
        nIndex++;
    }
    SetSize(m_nCount - 1);
}

#endif
