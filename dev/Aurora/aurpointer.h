#ifndef SAFEPOINTER_H
#define SAFEPOINTER_H

#include "aurlist.h"

template <class T> class SafePointer
{
public:
    SafePointer()  // PC 0x004204E0  Xbox 0x0027F830
        : m_pObject(0)
    {
    }

    // Xbox 0x000B05D0
    SafePointer(T* pObject)
        : m_pObject(pObject)
    {
        if (m_pObject)
        {
            m_pObject->AddPointer(this);
        }
    }
    // Xbox 0x002B6C10
    SafePointer(const SafePointer& other)
        : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->AddPointer(this);
        }
    }
    // PC 0x004227D5
    ~SafePointer()
    {
        if (m_pObject)
        {
            m_pObject->RemovePointer(this);
        }
    }

    SafePointer& operator=(T* pObject)
    {
        if (m_pObject)
        {
            m_pObject->RemovePointer(this);
        }
        m_pObject = pObject;
        if (pObject)
        {
            pObject->AddPointer(this);
        }
        return *this;
    }





    SafePointer& operator=(const SafePointer& other)
    {
        return operator=(other.m_pObject);
    }

    T* operator->() const
    {
        return m_pObject;
    }

    operator T*() const
    {
        return m_pObject;
    }

    void Clear()
    {
        m_pObject = 0;
    }




    T* m_pObject;
};



template <class T> class SafePointerList
{
public:
    SafePointerList() {}
    // Xbox 0x002BA530
    void AddPointer(SafePointer<T>* pPointer)
    {
#ifdef _XBOX
        if (m_lstSafePointers.m_nAllocated == 0)
            m_lstSafePointers.allocate(2);
#endif
        m_lstSafePointers.Add(pPointer);
    }
    // Xbox 0x002BB500
    void RemovePointer(SafePointer<T>* pPointer)
    {
        m_lstSafePointers.Remove(pPointer);
    }
    ~SafePointerList()
    {
        for (int i = m_lstSafePointers.m_nCount - 1; i >= 0; i--)
        {
            ClearSafePointer(m_lstSafePointers[i]);
        }
        m_lstSafePointers.SetSize(0);
    }

    List<SafePointer<T>*> m_lstSafePointers;
};


template <class T> inline void ClearSafePointer(SafePointer<T>* pPointer)
{
    pPointer->Clear();
}

#endif
