#ifndef SMARTOBJECT_H
#define SMARTOBJECT_H

#include "../Shared/BaseClasses/CRC.h"
#include "../Shared/BaseClasses/ECHashMap.h"
#include "../Shared/Messages/Observable.h"
#include "../include/Message.h"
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
    SmartObject(const SmartObject& a_Object);
    virtual ~SmartObject();

    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::MessageObserver::GetStaticType());
        return &s_Type;
    }

    // PC 0x004A9C40
    virtual Messages::MessageType* GetType() const
    {
        return GetStaticType();
    }

    // PC 0x004A9C80
    virtual Messages::MessageReceiver* Clone() const
    {
        return new SmartObject(*this);
    }

    // PC 0x00402B30
    virtual void RegisterType()
    {
        if (GetStaticType()->m_nId == -1)
        {
            Messages::MessageObserver::RegisterType();
            SmartObject::RegisterMessageHandlers();
        }
    }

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
