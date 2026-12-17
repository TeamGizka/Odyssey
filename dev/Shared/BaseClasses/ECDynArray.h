#ifndef ECDYNARRAY_H
#define ECDYNARRAY_H

#include <vector>

namespace ECBase
{

template <class T>
class ECDynArray : public std::vector<T>
{
public:
    T& operator[](unsigned int a_nIndex)
    {
        if (this->_Myfirst != NULL && a_nIndex < this->size())
        {
            return this->_Myfirst[a_nIndex];
        }
        return s_Default;
    }

    const T& operator[](unsigned int a_nIndex) const
    {
        if (this->_Myfirst != NULL && a_nIndex < this->size())
        {
            return this->_Myfirst[a_nIndex];
        }
        return s_Default;
    }

    unsigned int GetSize() const
    {
        return this->size();
    }

    void Add(const T& a_Element)
    {
        this->push_back(a_Element);
    }

    static T s_Default;
};

template <class T>
T ECDynArray<T>::s_Default;

}

#endif // ECDYNARRAY_H
