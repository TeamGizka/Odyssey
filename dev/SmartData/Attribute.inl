namespace SmartData
{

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
T Attribute<T, Lookup, Storage, Notification>::GetValue() const
{
    return this->GetData();
}

}
