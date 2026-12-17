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
    void* GetData();
    void Load(int a_nPriority, int a_nFlags, bool a_bBlocking);
    bool SetData(unsigned int a_nSize, unsigned int a_nStoredSize, void* a_pData);

    ECBase::ECString          m_sName;
    ECResMan::ResourceSource* m_pSource;
    void*                     m_pData;
    ECResMan::ReadRequest*    m_pReadRequest;
    unsigned int              m_nOffset;
    unsigned int              m_nStoredSize;
    unsigned int              m_nSize;
    int                       m_eStatus;
    unsigned short            m_nReferences;
    bool                      m_bUnavailable;
    bool                      m_bDataValid;
    bool                      m_bLocked;
    bool                      m_bReadFailed;
};

#endif // RESOURCE_H
