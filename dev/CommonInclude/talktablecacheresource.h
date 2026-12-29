#ifndef _TALKTABLECACHERESOURCE_H_
#define _TALKTABLECACHERESOURCE_H_

#include "exoresman.h"

class CResTTC : public CRes
{
};

// The cache of a talk table, as a resource
class TalkTableCacheResource : public CResHelper<CResTTC, RESTYPE_TTC>
{
public:
    TalkTableCacheResource(const CResRef& cResRef);
    virtual ~TalkTableCacheResource();

    BOOL LoadBytes();
    void UnloadBytes();
    void* GetDataBytes();
    unsigned int GetDataSize();

    BOOL m_bLoaded;
};

#endif
