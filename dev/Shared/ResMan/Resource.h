#ifndef RESOURCE_H
#define RESOURCE_H

#include "../BaseClasses/ECString.h"

namespace ECResMan
{
class ResourceSource;
class ReadRequest;
}

class Resource
{
public:
    enum ResourceStatus
    {
        RESOURCE_STATUS_UNLOADED = 0,
        RESOURCE_STATUS_LOADING = 1,
        RESOURCE_STATUS_LOADED = 2,
        RESOURCE_STATUS_FAILED = 3
    };

    void AddReference();
    void RemoveReference();
    int GetStatus();
    void Load(int a_nPriority, int a_nFlags, bool a_bBlocking);

    ECBase::ECString          m_sName;
    ECResMan::ResourceSource* m_pSource;
    unsigned int              m_nIndex;
    ECResMan::ReadRequest*    m_pReadRequest;
    void*                     m_pData;
    unsigned int              m_nSize;
    unsigned int              m_nOffset;
    int                       m_eStatus;
    short                     m_nReferences;
};

#endif // RESOURCE_H
