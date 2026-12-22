#ifndef ECDYNARRAY_H
#define ECDYNARRAY_H

#include <vector>
#include <algorithm>

namespace ECBase
{

template <class T>
class ECDynArray : public std::vector<T>
{
public:
    ECDynArray(unsigned int a_nSize = 0);
    ECDynArray(const ECDynArray<T>& a_aArray);
    ~ECDynArray();

    T& operator[](unsigned int a_nIndex)
    {
        if (a_nIndex < this->size())
        {
            return std::vector<T>::operator[](a_nIndex);
        }
        return s_Default;
    }

    const T& operator[](unsigned int a_nIndex) const
    {
        if (a_nIndex < this->size())
        {
            return std::vector<T>::operator[](a_nIndex);
        }
        return s_Default;
    }

    ECDynArray<T>& operator=(const ECDynArray<T>& a_aArray);

    bool operator==(const ECDynArray<T>& a_aArray) const
    {
        return (const std::vector<T>&)*this == (const std::vector<T>&)a_aArray;
    }

    bool operator!=(const ECDynArray<T>& a_aArray) const;

    T* GetData()
    {
        if (!this->empty())
        {
            return &this->front();
        }
        return NULL;
    }
    T* GetDataEnd()
    {
        if (!this->empty())
        {
            return &this->back() + 1;
        }
        return NULL;
    }
    unsigned int GetSize() const
    {
        return this->size();
    }

    T& GetAt(unsigned int a_nIndex);
    T& GetLast();

    void Add(const T& a_Element)
    {
        this->push_back(a_Element);
    }

    unsigned int GetCount() const;
    void SetSize(unsigned int a_nSize);
    bool IsEmpty() const;
    int Find(const T& a_Element) const;
    int AddUnique(const T& a_Element);
    bool Contains(const T& a_Element) const;
    void Remove(const T& a_Element);
    void RemoveAt(unsigned int a_nIndex);
    void InsertAt(const T& a_Element, unsigned int a_nIndex);
    void DeleteAll(bool a_bRelease);
    void DeleteAllPointers(bool a_bRelease);
    void Reserve(unsigned int a_nSize);
    template <class Compare>
    void Sort(const Compare& a_Compare);

    static T s_Default;
};

// PC 0x005D27A0
// PC 0x0040D610
// PC 0x004D9100
// PC 0x004E5670
template <class T>
ECDynArray<T>::ECDynArray(unsigned int a_nSize)
{
    if (a_nSize > 0)
    {
        this->resize(a_nSize);
    }
}

// PC 0x004E5610
template <class T>
ECDynArray<T>::ECDynArray(const ECDynArray<T>& a_aArray)
{
    std::vector<T>::operator=(a_aArray);
}

// PC 0x0046C760
// PC 0x004E4C90
template <class T>
ECDynArray<T>::~ECDynArray()
{
}

// PC 0x0072BC30
template <class T>
ECDynArray<T>& ECDynArray<T>::operator=(const ECDynArray<T>& a_aArray)
{
    std::vector<T>::operator=(a_aArray);
    return *this;
}

// PC 0x00633160
template <class T>
bool ECDynArray<T>::operator!=(const ECDynArray<T>& a_aArray) const
{
    return !(*this == a_aArray);
}

// PC 0x0067D390
template <class T>
unsigned int ECDynArray<T>::GetCount() const
{
    return (unsigned int)this->size();
}

// PC 0x0063C4B0
template <class T>
int ECDynArray<T>::Find(const T& a_Element) const
{
    typename std::vector<T>::const_iterator it = std::find(this->begin(), this->end(), a_Element);
    if (it == this->end())
    {
        return -1;
    }
    return (int)(it - this->begin());
}

template <class T>
int ECDynArray<T>::AddUnique(const T& a_Element)
{
    int nIndex = Find(a_Element);
    if (nIndex == -1)
    {
        nIndex = (int)this->size();
        this->push_back(a_Element);
    }
    return nIndex;
}

template <class T>
void ECDynArray<T>::SetSize(unsigned int a_nSize)
{
    this->resize(a_nSize);
}

template <class T>
bool ECDynArray<T>::IsEmpty() const
{
    return this->size() == 0;
}

template <class T>
bool ECDynArray<T>::Contains(const T& a_Element) const
{
    return std::find(this->begin(), this->end(), a_Element) != this->end();
}

// PC 0x004E9640
template <class T>
void ECDynArray<T>::Remove(const T& a_Element)
{
    this->erase(std::remove(this->begin(), this->end(), a_Element), this->end());
}

// PC 0x004E4B10
template <class T>
void ECDynArray<T>::RemoveAt(unsigned int a_nIndex)
{
    if (this->_Myfirst != NULL && a_nIndex < this->size())
    {
        this->erase(this->begin() + a_nIndex, this->begin() + a_nIndex + 1);
    }
}

// PC 0x006CE860
// PC 0x004E56E0
template <class T>
void ECDynArray<T>::InsertAt(const T& a_Element, unsigned int a_nIndex)
{
    if (this->_Myfirst != NULL && a_nIndex < this->size())
    {
        this->insert(this->begin() + a_nIndex, a_Element);
    }
    else
    {
        this->push_back(a_Element);
    }
}

template <class T>
void ECDynArray<T>::DeleteAll(bool a_bRelease)
{
    if (a_bRelease)
    {
        this->clear();
        std::vector<T> aEmpty;
        this->swap(aEmpty);
    }
    else if (this->size() != 0)
    {
        this->resize(0);
    }
}

// PC 0x00642E20
// PC 0x004D7F40
// PC 0x004D7F80
template <class T>
T& ECDynArray<T>::GetAt(unsigned int a_nIndex)
{
    if (this->_Myfirst == NULL || a_nIndex >= this->size())
    {
        return s_Default;
    }
    return std::vector<T>::operator[](a_nIndex);
}

// PC 0x004BC4E0
template <class T>
T& ECDynArray<T>::GetLast()
{
    if (!this->empty())
    {
        return this->back();
    }
    return s_Default;
}

template <class T>
void ECDynArray<T>::Reserve(unsigned int a_nSize)
{
    if (a_nSize > this->size())
    {
        this->reserve(a_nSize);
    }
}

template <class T>
void ECDynArray<T>::DeleteAllPointers(bool a_bRelease)
{
    unsigned int nCount = GetSize();
    for (unsigned int nIndex = 0; nIndex < nCount; nIndex++)
    {
        T pElement = std::vector<T>::operator[](nIndex);
        if (pElement != NULL)
        {
            delete pElement;
        }
    }
    if (a_bRelease)
    {
        this->clear();
        std::vector<T> aEmpty;
        this->swap(aEmpty);
    }
    else
    {
        this->resize(0);
    }
}

template <class T>
template <class Compare>
void ECDynArray<T>::Sort(const Compare& a_Compare)
{
    std::sort(this->begin(), this->end(), a_Compare);
}

template <class T>
T ECDynArray<T>::s_Default;

}

#endif // ECDYNARRAY_H
