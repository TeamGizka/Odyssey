#ifndef ECHASHMAP_H
#define ECHASHMAP_H

#include <hash_map>
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/CRC.h"

namespace ECBase
{

template <class K>
class ECHashParams : public stdext::hash_compare<K>
{
public:
    size_t operator()(const K& a_Key) const
    {
        return (size_t)a_Key;
    }

    bool operator()(const K& a_Key1, const K& a_Key2) const
    {
        return a_Key1 < a_Key2;
    }
};

template <>
class ECHashParams<ECString> : public stdext::hash_compare<ECString>
{
public:
    size_t operator()(const ECString& a_sKey) const
    {
        return ComputeCRC32(a_sKey.c_str(), a_sKey.length());
    }

    bool operator()(const ECString& a_sKey1, const ECString& a_sKey2) const
    {
        return a_sKey1.compare(a_sKey2) < 0;
    }
};

template <>
class ECHashParams<const ECString*> : public stdext::hash_compare<const ECString*>
{
public:
    size_t operator()(const ECString* const& a_pKey) const
    {
        return ComputeCRC32(a_pKey->c_str(), a_pKey->length());
    }

    bool operator()(const ECString* const& a_pKey1, const ECString* const& a_pKey2) const
    {
        return a_pKey1->compare(*a_pKey2) < 0;
    }
};

template <class K, class V, class P = ECHashParams<K> >
class ECHashMap : public stdext::hash_map<K, V, P>
{
public:
    typedef stdext::hash_map<K, V, P> BaseMap;

    class Position
    {
    public:
        Position()
            : m_bValid(false)
        {
        }

        Position& operator=(const Position& a_Position)
        {
            m_It = a_Position.m_It;
            m_bValid = a_Position.m_bValid;
            return *this;
        }

        typename BaseMap::iterator m_It;
        bool                       m_bValid;
    };

    ECHashMap(V a_DefaultValue = V())
        : m_DefaultKey()
        , m_DefaultValue(a_DefaultValue)
    {
    }

    ECHashMap(const ECHashMap& a_Other)
        : BaseMap(a_Other)
    {
    }

    ECHashMap& operator=(const ECHashMap& a_Other)
    {
        BaseMap::operator=(a_Other);
        return *this;
    }

    void GetHeadPosition(Position& a_Position)
    {
        if (!this->empty())
        {
            a_Position.m_It = this->begin();
            a_Position.m_bValid = true;
        }
    }
    void GetFirstPosition(Position& a_Position);

    void GetTailPosition(Position& a_Position)
    {
        if (!this->empty())
        {
            a_Position.m_It = this->end();
            a_Position.m_bValid = true;
        }
        GetPrev(a_Position);
    }

    void GetNext(Position& a_Position)
    {
        if (a_Position.m_bValid)
        {
            ++a_Position.m_It;
            if (a_Position.m_It == this->end())
            {
                a_Position.m_bValid = false;
            }
        }
    }

    void GetPrev(Position& a_Position)
    {
        if (a_Position.m_bValid)
        {
            if (a_Position.m_It == this->begin())
            {
                a_Position.m_bValid = false;
            }
            else
            {
                --a_Position.m_It;
            }
        }
    }

    Position Find(const K& a_Key);
    void Next(Position& a_Position);
    Position Remove(Position& a_Position);
    void Delete(const K& a_Key);

    const K& GetKey(const Position& a_Position) const
    {
        if (a_Position.m_bValid)
        {
            return (*a_Position.m_It).first;
        }
        return m_DefaultKey;
    }

    V& GetValue(Position& a_Position)
    {
        if (a_Position.m_bValid)
        {
            return (*a_Position.m_It).second;
        }
        return m_DefaultValue;
    }

    void Add(const K& a_Key, const V& a_Value)
    {
        (*this)[a_Key] = a_Value;
    }

    bool Insert(const K& a_Key, const V& a_Value)
    {
        return this->insert(typename BaseMap::value_type(a_Key, a_Value)).second;
    }

    const V& Get(const K& a_Key) const;

    K m_DefaultKey;
    V m_DefaultValue;
};

template <class K, class V, class P>
void ECHashMap<K, V, P>::GetFirstPosition(Position& a_Position)
{
    if (this->size() != 0)
    {
        a_Position.m_It = this->begin();
        a_Position.m_bValid = true;
    }
    else
    {
        a_Position.m_bValid = false;
    }
}

template <class K, class V, class P>
typename ECHashMap<K, V, P>::Position ECHashMap<K, V, P>::Find(const K& a_Key)
{
    Position position;
    typename BaseMap::iterator it = this->find(a_Key);
    if (it != this->end())
    {
        position.m_bValid = true;
        position.m_It = it;
    }
    return position;
}

template <class K, class V, class P>
void ECHashMap<K, V, P>::Next(Position& a_Position)
{
    if (a_Position.m_bValid)
    {
        ++a_Position.m_It;
        if (a_Position.m_It == this->end())
        {
            a_Position.m_bValid = false;
        }
    }
}

template <class K, class V, class P>
void ECHashMap<K, V, P>::Delete(const K& a_Key)
{
    if (this->size() != 0)
    {
        typename BaseMap::iterator it = this->find(a_Key);
        if (it != this->end())
        {
            V value = (*it).second;
            this->erase(it);
            delete value;
        }
    }
}

template <class K, class V, class P>
const V& ECHashMap<K, V, P>::Get(const K& a_Key) const
{
    if (this->size() == 0)
    {
        return m_DefaultValue;
    }
    typename BaseMap::const_iterator it = this->find(a_Key);
    if (it == this->end())
    {
        return m_DefaultValue;
    }
    return (*it).second;
}

template <class K, class V, class P>
typename ECHashMap<K, V, P>::Position ECHashMap<K, V, P>::Remove(Position& a_Position)
{
    Position position;
    if (a_Position.m_bValid)
    {
        typename BaseMap::iterator it = a_Position.m_It;
        a_Position.m_bValid = false;
        position.m_It = this->erase(it);
        if (position.m_It != this->end())
        {
            position.m_bValid = true;
        }
    }
    return position;
}

}

#endif // ECHASHMAP_H
