#ifndef SMARTOBJECT_H
#define SMARTOBJECT_H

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
    void RegisterMember(const ECBase::ECString& sName, IAttribute* pAttribute);
};

}

#endif // SMARTOBJECT_H
