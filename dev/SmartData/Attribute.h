#ifndef ATTRIBUTE_H
#define ATTRIBUTE_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Messages/Observable.h"
#include "../SmartData/AttributeStoragePolicies.h"

namespace SmartData
{

class IAttribute
{
public:
    virtual ~IAttribute() {}
    virtual unsigned int GetNameHash() const = 0;
    virtual const wchar_t* GetName() const = 0;
    virtual int GetType() const = 0;
    virtual const wchar_t* GetTypeName() const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool IsSerialized() const = 0;
    virtual IAttribute* GetMember(unsigned int nNameHash) = 0;
    virtual unsigned int GetMemberCount() const = 0;
    virtual void SetFromString(const ECBase::ECString& sValue) = 0;
    virtual ECBase::ECString GetAsString() const = 0;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const = 0;
    virtual void CopyFrom(const IAttribute* pOther) = 0;
    virtual bool IsEqual(const IAttribute* pOther) const = 0;
    virtual void Reset() = 0;
    virtual void* GetDataPointer() = 0;
    virtual void SetDataPointer(void* pData) = 0;
    virtual void Lock() = 0;
    virtual void Unlock() = 0;
    virtual void Notify() = 0;
};

class ObserverNotification : public Messages::Observable
{
public:
    void NotifyChange(IAttribute* pAttribute);
};

class NoMemberLookup
{
};

template <class T>
class NamedMemberLookup
{
};

template <class T, class Lookup, template <class> class Storage, class Notification>
class Attribute : public IAttribute, public Notification, public Lookup, public Storage<T>
{
public:
    virtual ~Attribute() {}

    const T& Get() const;
    virtual unsigned int GetNameHash() const;
    virtual const wchar_t* GetName() const;
    virtual int GetType() const;
    virtual const wchar_t* GetTypeName() const;
    virtual unsigned int GetSize() const;
    virtual bool IsReadOnly() const;
    virtual bool IsSerialized() const;
    virtual IAttribute* GetMember(unsigned int nNameHash);
    virtual unsigned int GetMemberCount() const;
    virtual void SetFromString(const ECBase::ECString& sValue);
    virtual ECBase::ECString GetAsString() const;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const;
    virtual void CopyFrom(const IAttribute* pOther);
    virtual bool IsEqual(const IAttribute* pOther) const;
    virtual void Reset();
    virtual void* GetDataPointer();
    virtual void SetDataPointer(void* pData);
    virtual void Lock();
    virtual void Unlock();
    virtual void Notify();
    virtual Attribute& Set(const T& value);
};

}

#endif // ATTRIBUTE_H
