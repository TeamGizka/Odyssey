#ifndef ATTRIBUTEMEMBERLOOKUPPOLICIES_H
#define ATTRIBUTEMEMBERLOOKUPPOLICIES_H

#include "../Shared/BaseClasses/CRC.h"
#include "../Shared/BaseClasses/ECHashMap.h"
#include "../SmartData/MemberIterator.h"

namespace SmartData
{

class NoMemberLookup
{
public:
    template <class T>
    IAttribute* GetMember(const T& a_Data, unsigned int a_nKey)
    {
        return &NullAttribute::s_Instance;
    }

    template <class T>
    bool HasMember(const T& a_Data, unsigned int a_nKey) const
    {
        return false;
    }

    template <class T>
    void AddMember(const T& a_Data, unsigned int a_nKey, IAttribute* a_pMember)
    {
    }

    template <class T>
    void RemoveMember(const T& a_Data, unsigned int a_nKey)
    {
    }

    template <class T>
    void SetMemberName(const T& a_Data, const ECBase::ECString& a_sName, unsigned int a_nKey)
    {
    }

    template <class T>
    unsigned int GetMemberKey(const T& a_Data, const ECBase::ECString& a_sName) const
    {
        return 0;
    }

    template <class T>
    const ECBase::ECString& GetMemberName(const T& a_Data, unsigned int a_nKey) const
    {
        return ECBase::ECString::s_sEmptyString;
    }

    bool HasNamedMembers() const
    {
        return false;
    }

    template <class T>
    unsigned int GetNumMembers(const T& a_Data) const
    {
        return 0;
    }

    template <class T>
    MemberIteratorImpl* CreateMemberIterator(T& a_Data)
    {
        return NULL;
    }

    template <class T>
    SmartObject* GetSmartObject(T& a_Data)
    {
        return NULL;
    }
};

class PointerMemberLookup
{
public:
    template <class T>
    IAttribute* GetMember(T* a_pData, unsigned int a_nKey)
    {
        if (a_pData != NULL)
        {
            return a_pData->FindMember(a_nKey);
        }
        return &NullAttribute::s_Instance;
    }

    template <class T>
    bool HasMember(T* a_pData, unsigned int a_nKey) const
    {
        if (a_pData != NULL)
        {
            return a_pData->HasMember(a_nKey);
        }
        return false;
    }

    template <class T>
    void AddMember(T* a_pData, unsigned int a_nKey, IAttribute* a_pMember)
    {
        if (a_pData != NULL)
        {
            a_pData->AddMember(a_nKey, a_pMember);
        }
    }

    template <class T>
    void RemoveMember(T* a_pData, unsigned int a_nKey)
    {
        if (a_pData != NULL)
        {
            a_pData->RemoveMember(a_nKey);
        }
    }

    template <class T>
    void SetMemberName(T* a_pData, const ECBase::ECString& a_sName, unsigned int a_nKey)
    {
        if (a_pData != NULL)
        {
            a_pData->SetMemberName(a_sName, a_nKey);
        }
    }

    template <class T>
    unsigned int GetMemberKey(T* a_pData, const ECBase::ECString& a_sName) const
    {
        if (a_pData != NULL)
        {
            return a_pData->GetMemberKey(a_sName);
        }
        return 0;
    }

    template <class T>
    const ECBase::ECString& GetMemberName(T* a_pData, unsigned int a_nKey) const
    {
        if (a_pData != NULL)
        {
            return a_pData->GetMemberName(a_nKey);
        }
        return ECBase::ECString::s_sEmptyString;
    }

    bool HasNamedMembers() const
    {
        return false;
    }

    template <class T>
    unsigned int GetNumMembers(T* a_pData) const
    {
        if (a_pData != NULL)
        {
            return a_pData->GetNumMembers();
        }
        return 0;
    }

    template <class T>
    MemberIteratorImpl* CreateMemberIterator(T* a_pData)
    {
        if (a_pData != NULL)
        {
            return a_pData->CreateMemberIterator();
        }
        return NULL;
    }

    template <class T>
    SmartObject* GetSmartObject(T* a_pData)
    {
        if (a_pData != NULL)
        {
            return a_pData->GetSmartObject();
        }
        return NULL;
    }
};

class IndexedMemberLookup
{
public:
    template <class T>
    IAttribute* GetMember(T& a_aData, unsigned int a_nKey)
    {
        if (a_nKey < a_aData.size())
        {
            return &a_aData[a_nKey];
        }
        return &NullAttribute::s_Instance;
    }

    template <class T>
    bool HasMember(const T& a_aData, unsigned int a_nKey) const
    {
        return a_nKey < a_aData.size();
    }

    template <class T>
    void AddMember(const T& a_aData, unsigned int a_nKey, IAttribute* a_pMember)
    {
    }

    template <class T>
    void RemoveMember(const T& a_aData, unsigned int a_nKey)
    {
    }

    template <class T>
    void SetMemberName(const T& a_aData, const ECBase::ECString& a_sName, unsigned int a_nKey)
    {
    }

    template <class T>
    unsigned int GetMemberKey(const T& a_aData, const ECBase::ECString& a_sName) const
    {
        return a_sName.AsINT();
    }

    template <class T>
    const ECBase::ECString& GetMemberName(const T& a_aData, unsigned int a_nKey) const
    {
        static ECBase::ECString s_sName;
        s_sName = (int)a_nKey;
        return s_sName;
    }

    bool HasNamedMembers() const
    {
        return false;
    }

    template <class T>
    unsigned int GetNumMembers(const T& a_aData) const
    {
        return a_aData.size();
    }

    template <class T>
    MemberIteratorImpl* CreateMemberIterator(T& a_aData)
    {
        return new ArrayMemberIteratorImpl<T>(&a_aData);
    }

    template <class T>
    SmartObject* GetSmartObject(T& a_aData)
    {
        return NULL;
    }
};

class IndexedPointerMemberLookup
{
public:
    template <class T>
    IAttribute* GetMember(const T& a_aData, unsigned int a_nKey)
    {
        if (a_nKey < a_aData.size())
        {
            return a_aData[a_nKey];
        }
        return &NullAttribute::s_Instance;
    }

    template <class T>
    IAttribute* GetMember(T* a_pData, unsigned int a_nKey)
    {
        if (a_pData != NULL && a_nKey < a_pData->GetSize())
        {
            return (*a_pData)[a_nKey];
        }
        return &NullAttribute::s_Instance;
    }

    template <class T>
    bool HasMember(const T& a_aData, unsigned int a_nKey) const
    {
        return a_nKey < a_aData.size();
    }

    template <class T>
    bool HasMember(T* a_pData, unsigned int a_nKey) const
    {
        if (a_pData != NULL)
        {
            return a_nKey < a_pData->GetSize();
        }
        return false;
    }

    template <class T>
    void AddMember(const T& a_aData, unsigned int a_nKey, IAttribute* a_pMember)
    {
    }

    template <class T>
    void RemoveMember(const T& a_aData, unsigned int a_nKey)
    {
    }

    template <class T>
    void SetMemberName(const T& a_aData, const ECBase::ECString& a_sName, unsigned int a_nKey)
    {
    }

    template <class T>
    unsigned int GetMemberKey(const T& a_aData, const ECBase::ECString& a_sName) const
    {
        return a_sName.AsINT();
    }

    template <class T>
    const ECBase::ECString& GetMemberName(const T& a_aData, unsigned int a_nKey) const
    {
        static ECBase::ECString s_sName;
        s_sName = (int)a_nKey;
        return s_sName;
    }

    bool HasNamedMembers() const
    {
        return false;
    }

    template <class T>
    unsigned int GetNumMembers(const T& a_aData) const
    {
        return a_aData.size();
    }

    template <class T>
    unsigned int GetNumMembers(T* a_pData) const
    {
        if (a_pData != NULL)
        {
            return a_pData->GetSize();
        }
        return 0;
    }

    template <class T>
    MemberIteratorImpl* CreateMemberIterator(T& a_aData)
    {
        return new PointerArrayMemberIteratorImpl<T>(&a_aData);
    }

    template <class T>
    MemberIteratorImpl* CreateMemberIterator(T* a_pData)
    {
        if (a_pData != NULL)
        {
            return new PointerArrayMemberIteratorImpl<T>(a_pData);
        }
        return NULL;
    }

    template <class T>
    SmartObject* GetSmartObject(const T& a_aData)
    {
        return NULL;
    }
};

class NamedMemberLookup
{
public:
    template <class T>
    static IAttribute* GetMember(T& a_Data, unsigned int a_nKey);

    template <class T>
    bool HasMember(const T& a_Data, unsigned int a_nKey) const
    {
        return a_Data.size() != 0 && a_Data.find(a_nKey) != a_Data.end();
    }

    template <class T>
    static void AddMember(T& a_Data, unsigned int a_nKey, IAttribute* a_pMember);

    template <class T>
    void RemoveMember(T& a_Data, unsigned int a_nKey)
    {
        a_Data.erase(a_nKey);
    }

    template <class T>
    void SetMemberName(const T& a_Data, const ECBase::ECString& a_sName, unsigned int a_nKey)
    {
        s_MemberNames.Insert(a_nKey, a_sName);
    }

    template <class T>
    unsigned int GetMemberKey(const T& a_Data, const ECBase::ECString& a_sName) const
    {
        return ECBase::ComputeCRC32(a_sName.c_str(), a_sName.size());
    }

    template <class T>
    const ECBase::ECString& GetMemberName(const T& a_Data, unsigned int a_nKey) const;

    bool HasNamedMembers() const
    {
        return true;
    }

    template <class T>
    unsigned int GetNumMembers(const T& a_Data) const
    {
        return a_Data.size();
    }

    template <class T>
    MemberIteratorImpl* CreateMemberIterator(T& a_Data)
    {
        return new MapMemberIteratorImpl<T>(&a_Data);
    }

    template <class T>
    SmartObject* GetSmartObject(const T& a_Data)
    {
        return NULL;
    }

    static ECBase::ECHashMap<unsigned int, ECBase::ECString> s_MemberNames;
};

template <class T>
IAttribute* NamedMemberLookup::GetMember(T& a_Data, unsigned int a_nKey)
{
    if (a_Data.size() != 0 && a_Data.find(a_nKey) != a_Data.end())
    {
        return a_Data.Get(a_nKey);
    }
    return &NullAttribute::s_Instance;
}

template <class T>
void NamedMemberLookup::AddMember(T& a_Data, unsigned int a_nKey, IAttribute* a_pMember)
{
    if (a_Data.size() == 0 || a_Data.find(a_nKey) == a_Data.end())
    {
        a_Data.Insert(a_nKey, a_pMember);
    }
}

template <class T>
const ECBase::ECString& NamedMemberLookup::GetMemberName(const T& a_Data, unsigned int a_nKey) const
{
    if (s_MemberNames.size() != 0 && s_MemberNames.find(a_nKey) != s_MemberNames.end())
    {
        return s_MemberNames.Get(a_nKey);
    }
    return ECBase::ECString::s_sEmptyString;
}

}

#endif // ATTRIBUTEMEMBERLOOKUPPOLICIES_H
