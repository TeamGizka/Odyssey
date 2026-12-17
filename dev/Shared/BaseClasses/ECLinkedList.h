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

    class Position
    {
    public:
        Position();

        Iterator m_It;
        bool     m_bValid;
    };

    ECLinkedList();
    ECLinkedList(T a_Invalid);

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

    void Sort()
    {
        m_List.sort();
    }

    void AddHead(const T& a_Element);
    void RemoveAll();
    T& First(Position& a_Position);
    T& Next(Position& a_Position);
    Position InsertBefore(const T& a_Element, const Position& a_Position);
    void Remove(const T& a_Element);
    Position RemoveAt(Position& a_Position);

    std::list<T> m_List;
    T            m_Invalid;
};

template <class T>
ECLinkedList<T>::Position::Position()
    : m_bValid(false)
{
}

template <class T>
ECLinkedList<T>::ECLinkedList(T a_Invalid)
    : m_Invalid(a_Invalid)
{
}

template <class T>
void ECLinkedList<T>::AddHead(const T& a_Element)
{
    m_List.push_front(a_Element);
}

template <class T>
void ECLinkedList<T>::RemoveAll()
{
    m_List.clear();
}

template <class T>
T& ECLinkedList<T>::First(Position& a_Position)
{
    if (m_List.size() != 0)
    {
        a_Position.m_It = m_List.begin();
        a_Position.m_bValid = true;
        return *a_Position.m_It;
    }
    a_Position.m_bValid = false;
    return m_Invalid;
}

template <class T>
T& ECLinkedList<T>::Next(Position& a_Position)
{
    if (!a_Position.m_bValid)
    {
        return m_Invalid;
    }
    ++a_Position.m_It;
    if (a_Position.m_It == m_List.end())
    {
        a_Position.m_bValid = false;
        return m_Invalid;
    }
    return *a_Position.m_It;
}

template <class T>
typename ECLinkedList<T>::Position ECLinkedList<T>::InsertBefore(const T& a_Element, const Position& a_Position)
{
    Position position;
    if (a_Position.m_bValid)
    {
        position.m_It = m_List.insert(a_Position.m_It, a_Element);
        position.m_bValid = true;
    }
    else
    {
        m_List.push_back(a_Element);
        position.m_It = --m_List.end();
        position.m_bValid = true;
    }
    return position;
}

template <class T>
typename ECLinkedList<T>::Position ECLinkedList<T>::RemoveAt(Position& a_Position)
{
    Position position;
    if (a_Position.m_bValid)
    {
        Iterator it = a_Position.m_It;
        a_Position.m_bValid = false;
        position.m_It = m_List.erase(it);
        if (position.m_It != m_List.end())
        {
            position.m_bValid = true;
        }
    }
    return position;
}

template <class T>
void ECLinkedList<T>::Remove(const T& a_Element)
{
    if (m_List.size() != 0)
    {
        m_List.remove(a_Element);
    }
}

}

#endif // ECLINKEDLIST_H
