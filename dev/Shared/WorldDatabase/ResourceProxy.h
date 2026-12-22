#ifndef RESOURCEPROXY_H
#define RESOURCEPROXY_H

#include "../BaseClasses/ECString.h"

class Resource;

class ResourceProxy
{
public:
    ResourceProxy();
    ResourceProxy(Resource* a_pResource);
    ResourceProxy(const ResourceProxy& a_Proxy);
    ~ResourceProxy();

    ResourceProxy& operator=(const ResourceProxy& a_Proxy);

    int GetStatus() const;
    bool Lock() const;
    bool Unlock() const;
    ECBase::ECString GetSourceName() const;
    bool IsFromRIM() const;
    void* GetData();
    unsigned int GetSize();
    ECBase::ECString GetName();
    void Release();

    Resource* m_pResource;

private:
    void Assign(const ResourceProxy& a_Proxy);
};

#endif // RESOURCEPROXY_H
