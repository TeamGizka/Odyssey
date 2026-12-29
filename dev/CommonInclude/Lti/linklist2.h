#ifndef LINKLIST2_H
#define LINKLIST2_H

///////////////////////////////////////////////////////////////////////////////
//  LinkList2
//
//  The base of an object that is a node of a list of its own kind: the list
//  is a pointer to its first node, and every node knows that pointer.
///////////////////////////////////////////////////////////////////////////////

template <class T> class LinkList2
{
public:
    LinkList2()
    {
        m_pNext = NULL;
        m_pPrev = NULL;
        m_ppHead = NULL;
    }
    ~LinkList2()
    {
        Remove();
    }

    // Below zero when the other node comes first
    virtual int NodeCompare(T* pOther)
    {
        return 0;
    }

    void Remove()
    {
        if (m_ppHead && this == *m_ppHead)
            *m_ppHead = m_pNext;
        if (m_pPrev)
            m_pPrev->m_pNext = m_pNext;
        if (m_pNext)
            m_pNext->m_pPrev = m_pPrev;
        m_pNext = NULL;
        m_pPrev = NULL;
        m_ppHead = NULL;
    }

    T* GetNext() { return m_pNext; }

    T* GetTail()
    {
        if (m_ppHead == NULL)
            return NULL;
        T* pNode = *m_ppHead;
        while (pNode->m_pNext)
            pNode = pNode->m_pNext;
        return pNode;
    }

    void InsertHead(T** ppHead)
    {
        m_ppHead = ppHead;
        m_pNext = *ppHead;
        m_pPrev = NULL;
        if (m_pNext)
            m_pNext->m_pPrev = (T*)this;
        *m_ppHead = (T*)this;
    }

    void InsertTail(T** ppHead)
    {
        m_ppHead = ppHead;
        if (*m_ppHead == NULL)
        {
            *m_ppHead = (T*)this;
            m_pPrev = NULL;
        }
        else
        {
            T* pTail = GetTail();
            pTail->m_pNext = (T*)this;
            m_pPrev = pTail;
        }
        m_pNext = NULL;
    }

    void InsertSorted(T** ppHead, bool bAscending);

    T* m_pNext;                             // +4
    T* m_pPrev;                             // +8
    T** m_ppHead;                           // +12
};

template <class T> void LinkList2<T>::InsertSorted(T** ppHead, bool bAscending)
{
    T* pNode = *ppHead;
    if (pNode)
    {
        if (bAscending)
        {
            while (pNode && NodeCompare(pNode) < 0)
                pNode = pNode->m_pNext;
        }
        else
        {
            while (pNode && NodeCompare(pNode) > 0)
                pNode = pNode->m_pNext;
        }
        if (pNode)
        {
            m_ppHead = pNode->m_ppHead;
            m_pNext = pNode;
            m_pPrev = pNode->m_pPrev;
            if (m_pPrev)
                m_pPrev->m_pNext = (T*)this;
            else
                *m_ppHead = (T*)this;
            pNode->m_pPrev = (T*)this;
        }
        else
        {
            InsertTail(ppHead);
        }
    }
    else
    {
        m_ppHead = ppHead;
        m_pNext = NULL;
        m_pPrev = NULL;
        *ppHead = (T*)this;
    }
}

#endif
