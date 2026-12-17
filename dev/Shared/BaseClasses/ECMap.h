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
        : m_DefaultValue(a_DefaultValue)
    {
    }

    const V& operator[](const K& a_Key) const;

    void Add(const K& a_Key, const V& a_Value)
    {
        this->insert(typename BaseMap::value_type(a_Key, a_Value));
    }

    K m_DefaultKey;
    V m_DefaultValue;
};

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

}

#endif // ECMAP_H
