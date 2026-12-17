namespace SmartData
{

template <class T>
void FromString(const ECBase::ECString& sValue, T& value);

template <class T>
void FromString(const ECBase::ECString& sValue, ECBase::ECDynArray<T>& aValue)
{
    aValue = ECBase::ECDynArray<T>();
}

template <class T>
inline void FromString(const ECBase::ECString& sValue, T*& pValue)
{
}

inline void FromString(const ECBase::ECString& sValue, ECBase::ECString& sResult)
{
    sResult = sValue;
}

inline void FromString(const ECBase::ECString& sValue, TlkString& lsResult)
{
    lsResult.SetString(sValue);
}

template <class T>
void ToString(const T& value, ECBase::ECString& sValue);

template <class T>
inline void ToString(const ECBase::ECDynArray<T>& aValue, ECBase::ECString& sValue)
{
}

template <class T>
void ToString(T* pValue, ECBase::ECString& sValue);

inline void ToString(const ECBase::ECString& sValue, ECBase::ECString& sResult)
{
    sResult = sValue;
}

inline void ToString(const TlkString& lsValue, ECBase::ECString& sResult)
{
    sResult = lsValue.GetString();
}

template <class K, class V, class P>
inline void ToString(const ECBase::ECHashMap<K, V, P>& aValue, ECBase::ECString& sValue)
{
}

template <class T>
double ToNumber(const T& value);

inline double ToNumber(bool value)
{
    return value ? 1.0 : 0.0;
}

inline double ToNumber(short value)
{
    return (double)value;
}

inline double ToNumber(unsigned short value)
{
    return (double)value;
}

inline double ToNumber(int value)
{
    return (double)value;
}

inline double ToNumber(unsigned int value)
{
    return (double)value;
}

inline double ToNumber(float value)
{
    return (double)value;
}

inline double ToNumber(const ECBase::ECString& sValue)
{
    return 0.0;
}

inline double ToNumber(const TlkString& lsValue)
{
    return 0.0;
}

template <class K, class V, class P>
inline double ToNumber(const ECBase::ECHashMap<K, V, P>& aValue)
{
    return 0.0;
}

template <class T>
inline double ToNumber(const ECBase::ECDynArray<T>& aValue)
{
    return 0.0;
}

template <class T>
inline double ToNumber(T* pValue)
{
    return 0.0;
}

// PC 0x00403C70
template <class T, class Lookup, template <class> class Storage, class Notification>
const T& Attribute<T, Lookup, Storage, Notification>::Get() const
{
    return this->GetData();
}

template <class T, class Lookup, template <class> class Storage, class Notification>
T& Attribute<T, Lookup, Storage, Notification>::Get()
{
    return this->GetData();
}

// PC 0x0053CC40
// PC 0x00838210
template <class T, class Lookup, template <class> class Storage, class Notification>
typename Attribute<T, Lookup, Storage, Notification>::ParameterType Attribute<T, Lookup, Storage, Notification>::GetValue() const
{
    return this->GetData();
}

template <class T, class Lookup, template <class> class Storage, class Notification>
IAttribute* Attribute<T, Lookup, Storage, Notification>::GetMember(unsigned int nKey)
{
    return Lookup::GetMember(Get(), nKey);
}

template <class T, class Lookup, template <class> class Storage, class Notification>
bool Attribute<T, Lookup, Storage, Notification>::HasMember(unsigned int nKey) const
{
    return Lookup::HasMember(GetValue(), nKey);
}

template <class T, class Lookup, template <class> class Storage, class Notification>
void Attribute<T, Lookup, Storage, Notification>::AddMember(unsigned int nKey, IAttribute* pMember)
{
    Lookup::AddMember(Get(), nKey, pMember);
    Notify();
}

template <class T, class Lookup, template <class> class Storage, class Notification>
void Attribute<T, Lookup, Storage, Notification>::RemoveMember(unsigned int nKey)
{
    Lookup::RemoveMember(Get(), nKey);
    Notify();
}

template <class T, class Lookup, template <class> class Storage, class Notification>
void Attribute<T, Lookup, Storage, Notification>::SetMemberName(const ECBase::ECString& sName, unsigned int nKey)
{
    Lookup::SetMemberName(Get(), sName, nKey);
}

template <class T, class Lookup, template <class> class Storage, class Notification>
unsigned int Attribute<T, Lookup, Storage, Notification>::GetMemberKey(const ECBase::ECString& sName) const
{
    return Lookup::GetMemberKey(GetValue(), sName);
}

template <class T, class Lookup, template <class> class Storage, class Notification>
const ECBase::ECString& Attribute<T, Lookup, Storage, Notification>::GetMemberName(unsigned int nKey) const
{
    return Lookup::GetMemberName(GetValue(), nKey);
}

template <class T, class Lookup, template <class> class Storage, class Notification>
bool Attribute<T, Lookup, Storage, Notification>::HasNamedMembers() const
{
    return Lookup::HasNamedMembers();
}

template <class T, class Lookup, template <class> class Storage, class Notification>
void Attribute<T, Lookup, Storage, Notification>::Notify()
{
    Notification::NotifyChange(this);
}

template <class T, class Lookup, template <class> class Storage, class Notification>
void Attribute<T, Lookup, Storage, Notification>::SetFromString(const ECBase::ECString& sValue)
{
    T value(GetValue());
    FromString(sValue, value);
    Set(value);
}

template <class T, class Lookup, template <class> class Storage, class Notification>
ECBase::ECString Attribute<T, Lookup, Storage, Notification>::GetAsString() const
{
    ECBase::ECString sValue;
    ToString(GetValue(), sValue);
    return sValue;
}

template <class T, class Lookup, template <class> class Storage, class Notification>
ECBase::ECString& Attribute<T, Lookup, Storage, Notification>::GetAsString(ECBase::ECString& sValue) const
{
    ToString(GetValue(), sValue);
    return sValue;
}

template <class T, class Lookup, template <class> class Storage, class Notification>
double Attribute<T, Lookup, Storage, Notification>::GetAsNumber() const
{
    return ToNumber(GetValue());
}

template <class T, class Lookup, template <class> class Storage, class Notification>
const void* Attribute<T, Lookup, Storage, Notification>::GetTypeId() const
{
    static const int s_nTypeId = 0;
    return &s_nTypeId;
}

template <class T, class Lookup, template <class> class Storage, class Notification>
bool Attribute<T, Lookup, Storage, Notification>::CopyFrom(const IAttribute* pOther)
{
    if (GetTypeId() == pOther->GetTypeId())
    {
        Set(static_cast<const Attribute*>(pOther)->GetValue());
        return true;
    }
    return false;
}

template <class T, class Lookup, template <class> class Storage, class Notification>
unsigned int Attribute<T, Lookup, Storage, Notification>::GetNumMembers() const
{
    return Lookup::GetNumMembers(this->GetData());
}

template <class T, class Lookup, template <class> class Storage, class Notification>
MemberIteratorImpl* Attribute<T, Lookup, Storage, Notification>::CreateMemberIterator()
{
    return Lookup::CreateMemberIterator(this->GetData());
}

template <class T, class Lookup, template <class> class Storage, class Notification>
Messages::IObservable* Attribute<T, Lookup, Storage, Notification>::GetObservable()
{
    return Notification::GetObservable();
}

template <class T, class Lookup, template <class> class Storage, class Notification>
SmartObject* Attribute<T, Lookup, Storage, Notification>::GetSmartObject()
{
    return Lookup::GetSmartObject(this->GetData());
}

template <class T, class Lookup, template <class> class Storage, class Notification>
void Attribute<T, Lookup, Storage, Notification>::Reset()
{
}

template <class T, class Lookup, template <class> class Storage, class Notification>
Attribute<T, Lookup, Storage, Notification>& Attribute<T, Lookup, Storage, Notification>::Set(ParameterType value)
{
    if (this->IsDifferent(value))
    {
        this->SetData(value);
        Notification::NotifyChange(this);
    }
    return *this;
}

}
