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
    virtual IAttribute* GetMember(unsigned int nNameHash) = 0;
    virtual ~IAttribute() {}
    virtual bool HasMember(unsigned int nNameHash) const = 0;
    virtual void AddMember(unsigned int nNameHash, IAttribute* pMember) = 0;
    virtual void RemoveMember(unsigned int nNameHash) = 0;
    virtual void SetMemberName(const ECBase::ECString& sName, unsigned int nNameHash) = 0;
    virtual unsigned int GetMemberKey(const ECBase::ECString& sName) const = 0;
    virtual ECBase::ECString GetMemberName(unsigned int nNameHash) const = 0;
    virtual unsigned int GetSize() const = 0;
    virtual void Notify() = 0;
    virtual bool IsReadOnly() const = 0;
    virtual bool IsSerialized() const = 0;
    virtual void SetFromString(const ECBase::ECString& sValue) = 0;
    virtual ECBase::ECString GetAsString() const = 0;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const = 0;
    virtual void CopyFrom(const IAttribute* pOther) = 0;
    virtual bool IsEqual(const IAttribute* pOther) const = 0;
    virtual unsigned int GetMemberCount() const = 0;
    virtual Messages::IObservable* GetObservable() = 0;
    virtual void Reset() = 0;
    virtual void* GetDataPointer() = 0;
};

class NullAttribute : public IAttribute
{
public:
    virtual IAttribute* GetMember(unsigned int nNameHash);
    virtual bool HasMember(unsigned int nNameHash) const;
    virtual void AddMember(unsigned int nNameHash, IAttribute* pMember);
    virtual void RemoveMember(unsigned int nNameHash);
    virtual void SetMemberName(const ECBase::ECString& sName, unsigned int nNameHash);
    virtual unsigned int GetMemberKey(const ECBase::ECString& sName) const;
    virtual ECBase::ECString GetMemberName(unsigned int nNameHash) const;
    virtual unsigned int GetSize() const;
    virtual void Notify();
    virtual bool IsReadOnly() const;
    virtual bool IsSerialized() const;
    virtual void SetFromString(const ECBase::ECString& sValue);
    virtual ECBase::ECString GetAsString() const;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const;
    virtual void CopyFrom(const IAttribute* pOther);
    virtual bool IsEqual(const IAttribute* pOther) const;
    virtual unsigned int GetMemberCount() const;
    virtual Messages::IObservable* GetObservable();
    virtual void Reset();
    virtual void* GetDataPointer();

    static NullAttribute s_Instance;
};

class ObserverNotification : public Messages::Observable
{
public:
    void NotifyChange(IAttribute* pAttribute);
};

class NoMemberLookup
{
};

class PointerMemberLookup
{
};

class IndexedMemberLookup
{
};

class IndexedPointerMemberLookup
{
};

template <class T>
class NamedMemberLookup
{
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

template <class T, class Lookup, template <class> class Storage, class Notification>
class Attribute : public IAttribute, public Notification, public Lookup, public Storage<T>
{
public:
    explicit Attribute(const T& value = T());
    virtual ~Attribute() {}

    const T& Get() const;
    T& Get();
    T GetValue() const;
    virtual IAttribute* GetMember(unsigned int nNameHash);
    virtual bool HasMember(unsigned int nNameHash) const;
    virtual void AddMember(unsigned int nNameHash, IAttribute* pMember);
    virtual void RemoveMember(unsigned int nNameHash);
    virtual void SetMemberName(const ECBase::ECString& sName, unsigned int nNameHash);
    virtual unsigned int GetMemberKey(const ECBase::ECString& sName) const;
    virtual ECBase::ECString GetMemberName(unsigned int nNameHash) const;
    virtual unsigned int GetSize() const;
    virtual void Notify();
    virtual bool IsReadOnly() const;
    virtual bool IsSerialized() const;
    virtual void SetFromString(const ECBase::ECString& sValue);
    virtual ECBase::ECString GetAsString() const;
    virtual ECBase::ECString& GetAsString(ECBase::ECString& sValue) const;
    virtual void CopyFrom(const IAttribute* pOther);
    virtual bool IsEqual(const IAttribute* pOther) const;
    virtual unsigned int GetMemberCount() const;
    virtual Messages::IObservable* GetObservable();
    virtual void Reset();
    virtual void* GetDataPointer();
    void SetDataPointer(void* pData);
    virtual Attribute& Set(typename AttributeParameter<T>::Type value);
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
