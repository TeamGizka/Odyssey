#ifndef ATTRIBUTE_H
#define ATTRIBUTE_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/TlkString.h"
#include "../Shared/Messages/Observable.h"
#include "../SmartData/AttributeStoragePolicies.h"

namespace SmartData
{

class MemberIteratorImpl;
class SmartObject;

class IAttribute
{
public:
    virtual IAttribute* GetMember(unsigned int nKey) = 0;
    virtual ~IAttribute() {}
    virtual bool HasMember(unsigned int nKey) const = 0;
    virtual void AddMember(unsigned int nKey, IAttribute* pMember) = 0;
    virtual void RemoveMember(unsigned int nKey) = 0;
    virtual void SetMemberName(const ECBase::ECString& sName, unsigned int nKey) = 0;
    virtual unsigned int GetMemberKey(const ECBase::ECString& sName) const = 0;
    virtual const ECBase::ECString& GetMemberName(unsigned int nKey) const = 0;
    virtual bool HasNamedMembers() const = 0;
    virtual void Notify() = 0;
    virtual void SetFromString(const ECBase::ECString& sValue) = 0;
    virtual ECBase::ECString GetAsString() const = 0;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const = 0;
    virtual double GetAsNumber() const = 0;
    virtual const void* GetTypeId() const = 0;
    virtual bool CopyFrom(const IAttribute* pOther) = 0;
    virtual unsigned int GetNumMembers() const = 0;
    virtual MemberIteratorImpl* CreateMemberIterator() = 0;
    virtual Messages::IObservable* GetObservable() = 0;
    virtual SmartObject* GetSmartObject() = 0;
    virtual void Reset() = 0;

    IAttribute* FindMember(unsigned int nKey);
};

class NullAttribute : public IAttribute
{
public:
    virtual IAttribute* GetMember(unsigned int nKey);
    virtual bool HasMember(unsigned int nKey) const;
    virtual void AddMember(unsigned int nKey, IAttribute* pMember);
    virtual void RemoveMember(unsigned int nKey);
    virtual void SetMemberName(const ECBase::ECString& sName, unsigned int nKey);
    virtual unsigned int GetMemberKey(const ECBase::ECString& sName) const;
    virtual const ECBase::ECString& GetMemberName(unsigned int nKey) const;
    virtual bool HasNamedMembers() const;
    virtual void Notify();
    virtual void SetFromString(const ECBase::ECString& sValue);
    virtual ECBase::ECString GetAsString() const;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const;
    virtual double GetAsNumber() const;
    virtual const void* GetTypeId() const;
    virtual bool CopyFrom(const IAttribute* pOther);
    virtual unsigned int GetNumMembers() const;
    virtual MemberIteratorImpl* CreateMemberIterator();
    virtual Messages::IObservable* GetObservable();
    virtual SmartObject* GetSmartObject();
    virtual void Reset();

    static NullAttribute s_Instance;
};

class ObserverNotification : public Messages::Observable
{
public:
    void NotifyChange(IAttribute* pAttribute);
    Messages::IObservable* GetObservable()
    {
        return this;
    }
};

template <class T>
struct AttributeParameter
{
    typedef const T& Type;
};

template <class T>
struct AttributeParameter<T*>
{
    typedef T* Type;
};

#define SMARTDATA_PASS_BY_VALUE(T) template <> struct AttributeParameter<T> {     typedef T Type; };

SMARTDATA_PASS_BY_VALUE(bool)
SMARTDATA_PASS_BY_VALUE(char)
SMARTDATA_PASS_BY_VALUE(unsigned char)
SMARTDATA_PASS_BY_VALUE(short)
SMARTDATA_PASS_BY_VALUE(unsigned short)
SMARTDATA_PASS_BY_VALUE(int)
SMARTDATA_PASS_BY_VALUE(unsigned int)
SMARTDATA_PASS_BY_VALUE(long)
SMARTDATA_PASS_BY_VALUE(unsigned long)
SMARTDATA_PASS_BY_VALUE(float)
SMARTDATA_PASS_BY_VALUE(double)

#undef SMARTDATA_PASS_BY_VALUE

}

#include "../SmartData/AttributeMemberLookupPolicies.h"

namespace SmartData
{

template <class T, class Lookup, template <class> class Storage, class Notification>
class Attribute : public IAttribute, public Lookup, public Storage<T>, public Notification
{
public:
    typedef typename AttributeParameter<T>::Type ParameterType;

    explicit Attribute(const T& value = T());
    virtual ~Attribute() {}

    const T& Get() const;
    T& Get();
    ParameterType GetValue() const;
    Attribute& operator=(ParameterType value) { return Set(value); }
    virtual IAttribute* GetMember(unsigned int nKey);
    virtual bool HasMember(unsigned int nKey) const;
    virtual void AddMember(unsigned int nKey, IAttribute* pMember);
    virtual void RemoveMember(unsigned int nKey);
    virtual void SetMemberName(const ECBase::ECString& sName, unsigned int nKey);
    virtual unsigned int GetMemberKey(const ECBase::ECString& sName) const;
    virtual const ECBase::ECString& GetMemberName(unsigned int nKey) const;
    virtual bool HasNamedMembers() const;
    virtual void Notify();
    virtual void SetFromString(const ECBase::ECString& sValue);
    virtual ECBase::ECString GetAsString() const;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const;
    virtual double GetAsNumber() const;
    virtual const void* GetTypeId() const;
    virtual bool CopyFrom(const IAttribute* pOther);
    virtual unsigned int GetNumMembers() const;
    virtual MemberIteratorImpl* CreateMemberIterator();
    virtual Messages::IObservable* GetObservable();
    virtual SmartObject* GetSmartObject();
    virtual void Reset();
    virtual Attribute& Set(ParameterType value);
};

template <class T, class Lookup, template <class> class Storage, class Notification>
Attribute<T, Lookup, Storage, Notification>::Attribute(const T& value)
    : Storage<T>(value)
{
}

template <class T, class Lookup, template <class> class Storage, class Notification>
bool operator==(const Attribute<T, Lookup, Storage, Notification>& a_First, const Attribute<T, Lookup, Storage, Notification>& a_Second)
{
    return a_First.GetValue() == a_Second.GetValue();
}

}

#include "../SmartData/Attribute.inl"

#endif // ATTRIBUTE_H
