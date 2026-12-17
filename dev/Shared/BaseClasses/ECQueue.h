#ifndef ECQUEUE_H
#define ECQUEUE_H

#include <deque>
#include <map>
#include <functional>
#include <algorithm>

namespace ECBase
{

template <class T>
class ECQueue : public std::deque<T>
{
public:
    T PopFront();
    bool Remove(const T& a_Element);

    static T s_Default;
};

// PC 0x004BC1E0
template <class T>
T ECQueue<T>::PopFront()
{
    if (this->empty())
    {
        return s_Default;
    }
    T& element = this->front();
    this->pop_front();
    return element;
}

// PC 0x004BC9D0
template <class T>
bool ECQueue<T>::Remove(const T& a_Element)
{
    typename std::deque<T>::iterator it = std::find(this->begin(), this->end(), a_Element);
    if (it != this->end())
    {
        this->erase(it);
        return true;
    }
    return false;
}

template <class T>
T ECQueue<T>::s_Default;

template <class T, class P>
class ECPriorityQueue : public std::map<unsigned int, ECQueue<T>, std::greater<unsigned int> >
{
public:
    typedef std::map<unsigned int, ECQueue<T>, std::greater<unsigned int> > BaseMap;

    void Push(const T& a_Element)
    {
        ECQueue<T>& queue = (*this)[P()(a_Element)];
        queue.push_back(a_Element);
    }

    bool IsEmpty();
    T& GetFront();
    T Pop();
    bool Remove(const T& a_Element);

    static T s_Default;
};

// PC 0x004BC080
template <class T, class P>
bool ECPriorityQueue<T, P>::IsEmpty()
{
    for (typename BaseMap::iterator it = this->begin(); it != this->end(); ++it)
    {
        if (!(*it).second.empty())
        {
            return false;
        }
    }
    return true;
}

// PC 0x004BC0F0
template <class T, class P>
T& ECPriorityQueue<T, P>::GetFront()
{
    for (typename BaseMap::iterator it = this->begin(); it != this->end(); ++it)
    {
        if (!(*it).second.empty())
        {
            return (*it).second.front();
        }
    }
    return s_Default;
}

// PC 0x004BC540
template <class T, class P>
T ECPriorityQueue<T, P>::Pop()
{
    for (typename BaseMap::iterator it = this->begin(); it != this->end(); ++it)
    {
        if (!(*it).second.empty())
        {
            return (*it).second.PopFront();
        }
    }
    return s_Default;
}

// PC 0x004BCC80
template <class T, class P>
bool ECPriorityQueue<T, P>::Remove(const T& a_Element)
{
    typename BaseMap::iterator it;
    it = this->find(P()(a_Element));
    if (it != this->end())
    {
        return (*it).second.Remove(a_Element);
    }
    return false;
}

template <class T, class P>
T ECPriorityQueue<T, P>::s_Default;

}

#endif // ECQUEUE_H
