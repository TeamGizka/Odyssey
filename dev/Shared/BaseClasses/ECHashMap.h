#ifndef ECHASHMAP_H
#define ECHASHMAP_H

#include "../Shared/BaseClasses/ECDynArray.h"

namespace ECBase
{

template <class K>
class ECHashParams
{
};

template <class K, class V, class P>
class ECHashMap
{
public:
    ECHashMap();
    ~ECHashMap();

private:
    struct Entry
    {
        K            m_Key;
        V            m_Value;
        unsigned int m_nNext;
    };

    ECDynArray<unsigned int> m_aBuckets;
    ECDynArray<Entry>        m_aEntries;
    unsigned int             m_nCount;
    unsigned int             m_nFreeList;
    unsigned int             m_nBucketMask;
    unsigned int             m_nGrowBy;
};

}

#endif // ECHASHMAP_H
