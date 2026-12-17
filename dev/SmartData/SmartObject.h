#ifndef SMARTOBJECT_H
#define SMARTOBJECT_H

#include "../Shared/BaseClasses/CRC.h"
#include "../Shared/BaseClasses/ECHashMap.h"
#include "../Shared/Messages/Observable.h"
#include "../SmartData/Attribute.h"

namespace SmartData
{

typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > AttributeMap;

class SmartObject
    : public Messages::MessageObserver
    , public Attribute<AttributeMap, NamedMemberLookup<AttributeMap>, InternalStorage, ObserverNotification>
{
public:
    SmartObject();
    virtual ~SmartObject();

    IAttribute* GetAttributeInterface();
    void RegisterMember(const ECBase::ECString& sName, IAttribute* pAttribute)
    {
        unsigned int nNameHash = ECBase::ComputeCRC32(sName.c_str(), sName.size());
        AddMember(nNameHash, pAttribute);
        SetMemberName(sName, nNameHash);
    }
};

}

#endif // SMARTOBJECT_H
