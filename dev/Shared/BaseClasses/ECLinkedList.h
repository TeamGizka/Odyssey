#ifndef ECLINKEDLIST_H
#define ECLINKEDLIST_H

#include <list>

namespace ECBase
{

template <class T>
class ECLinkedList
{
public:
    typedef typename std::list<T>::iterator Iterator;

    ECLinkedList();
    ECLinkedList(unsigned int nMaxSize);

    unsigned int GetCount() const;

    Iterator Begin()
    {
        return m_List.begin();
    }

    Iterator End()
    {
        return m_List.end();
    }

    T& GetHead()
    {
        return *Begin();
    }

    void RemoveHead()
    {
        m_List.erase(m_List.begin());
    }

    T PopHead()
    {
        T head = (T)-1;
        if (GetCount())
        {
            head = GetHead();
            RemoveHead();
        }
        return head;
    }

    void Clear()
    {
        while (m_List.size())
        {
            m_List.pop_front();
        }
    }

    void AddTail(const T& element)
    {
        m_List.push_back(element);
    }

    std::list<T> m_List;
    unsigned int m_nMaxSize;
};

}

#endif // ECLINKEDLIST_H
