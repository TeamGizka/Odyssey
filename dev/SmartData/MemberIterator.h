#ifndef MEMBERITERATOR_H
#define MEMBERITERATOR_H

namespace SmartData
{

class IAttribute;

class MemberIteratorImpl
{
public:
    virtual ~MemberIteratorImpl() {}
    virtual void Next() = 0;
    virtual bool IsValid() const = 0;
    virtual int GetIndex() const = 0;
    virtual IAttribute* GetCurrentMember() = 0;
};

template <class T>
class PointerArrayMemberIteratorImpl : public MemberIteratorImpl
{
public:
    PointerArrayMemberIteratorImpl(T* a_pArray)
        : m_pArray(a_pArray)
        , m_nIndex(0)
    {
    }

    virtual void Next()
    {
        m_nIndex++;
    }

    virtual bool IsValid() const
    {
        return m_nIndex >= 0 && m_nIndex < (int)m_pArray->GetSize();
    }

    virtual int GetIndex() const
    {
        return m_nIndex;
    }

    virtual IAttribute* GetCurrentMember()
    {
        return (*m_pArray)[m_nIndex];
    }

protected:
    T*  m_pArray;
    int m_nIndex;
};

template <class T>
class ArrayMemberIteratorImpl : public MemberIteratorImpl
{
public:
    ArrayMemberIteratorImpl(T* a_pArray)
        : m_pArray(a_pArray)
        , m_nIndex(0)
    {
    }

    virtual void Next()
    {
        m_nIndex++;
    }

    virtual bool IsValid() const
    {
        return m_nIndex >= 0 && m_nIndex < (int)m_pArray->GetSize();
    }

    virtual int GetIndex() const
    {
        return m_nIndex;
    }

    virtual IAttribute* GetCurrentMember()
    {
        return &(*m_pArray)[m_nIndex];
    }

protected:
    T*  m_pArray;
    int m_nIndex;
};

}

#endif // MEMBERITERATOR_H
