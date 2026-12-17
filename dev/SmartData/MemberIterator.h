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

template <class T>
class MapMemberIteratorImpl : public MemberIteratorImpl
{
public:
    MapMemberIteratorImpl(T* a_pMap)
        : m_pMap(a_pMap)
    {
        if (m_pMap->size() == 0)
        {
            m_Position.m_bValid = false;
        }
        else
        {
            m_Position.m_It = m_pMap->begin();
            m_Position.m_bValid = true;
        }
    }

    virtual void Next()
    {
        m_pMap->Next(m_Position);
    }

    virtual bool IsValid() const
    {
        return m_Position.m_bValid;
    }

    virtual int GetIndex() const
    {
        return m_pMap->GetKey(m_Position);
    }

    virtual IAttribute* GetCurrentMember()
    {
        return m_pMap->GetValue(m_Position);
    }

protected:
    T*                     m_pMap;
    typename T::Position   m_Position;
};

}

#endif // MEMBERITERATOR_H
