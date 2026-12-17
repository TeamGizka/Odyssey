#ifndef ECMAP_H
#define ECMAP_H

#include <map>

namespace ECBase
{

template <class K, class V>
class ECMap : public std::map<K, V>
{
public:
    typedef std::map<K, V> BaseMap;

    ECMap(V a_DefaultValue = V())
    {
        m_DefaultValue = a_DefaultValue;
    }

    class Position
    {
    public:
        Position()
            : m_bValid(false)
        {
        }

        typename BaseMap::iterator m_It;
        bool                       m_bValid;
    };

    const V& operator[](const K& a_Key) const;
    V& operator[](const K& a_Key)
    {
        return BaseMap::operator[](a_Key);
    }
    bool Insert(const K& a_Key, const V& a_Value)
    {
        return this->insert(typename BaseMap::value_type(a_Key, a_Value)).second;
    }
    bool Exists(const K& a_Key);
    void Delete(const K& a_Key);
    Position Find(const K& a_Key);
    Position Remove(Position& a_Position);
    void GetHeadPosition(Position& a_Position);

    Position GetHeadPosition()
    {
        Position position;
        if (this->size() != 0)
        {
            position.m_It = this->begin();
            position.m_bValid = true;
        }
        else
        {
            position.m_bValid = false;
        }
        return position;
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

    const K& GetKey(Position& a_Position)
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

    bool Add(const K& a_Key, const V& a_Value)
    {
        return this->insert(typename BaseMap::value_type(a_Key, a_Value)).second;
    }

    K m_DefaultKey;
    V m_DefaultValue;
};

template <class K, class V>
void ECMap<K, V>::Delete(const K& a_Key)
{
    typename BaseMap::iterator it = this->find(a_Key);
    if (it != this->end())
    {
        delete (*it).second;
        this->erase(it);
    }
}

template <class K, class V>
const V& ECMap<K, V>::operator[](const K& a_Key) const
{
    typename BaseMap::const_iterator it = this->find(a_Key);
    if (it == this->end())
    {
        return m_DefaultValue;
    }
    return (*it).second;
}

template <class K, class V>
void ECMap<K, V>::GetHeadPosition(Position& a_Position)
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

template <class K, class V>
bool ECMap<K, V>::Exists(const K& a_Key)
{
    return this->find(a_Key) != this->end();
}

template <class K, class V>
typename ECMap<K, V>::Position ECMap<K, V>::Find(const K& a_Key)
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

template <class K, class V>
typename ECMap<K, V>::Position ECMap<K, V>::Remove(Position& a_Position)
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

#endif // ECMAP_H
