#ifndef ECARRAY_H
#define ECARRAY_H

namespace ECBase
{

template <class T>
class ECArray
{
public:
    ECArray();
    ~ECArray();

    T& operator[](unsigned int nIndex)
    {
        if (nIndex < m_nSize)
        {
            return m_pData[nIndex];
        }
        return s_InvalidElement;
    }

    void SetSize(unsigned int nSize);
    void Grow(unsigned int nSize);

    T*           m_pData;
    unsigned int m_nSize;

    static T s_InvalidElement;
};

}

#endif // ECARRAY_H
