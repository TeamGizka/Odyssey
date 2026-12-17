#ifndef OBJECTIDLOOKUPPOLICIES_H
#define OBJECTIDLOOKUPPOLICIES_H

#include "cobject.h"
#include "cclientexoapp.h"
#include "../SmartData/Attribute.h"

class ObjectIDMemberLookup
{
public:
    SmartData::IAttribute* GetMember(unsigned int a_nId, unsigned int a_nKey)
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            return static_cast<SmartData::IAttribute*>(pObject)->FindMember(a_nKey);
        }
        return &SmartData::NullAttribute::s_Instance;
    }

    bool HasMember(unsigned int a_nId, unsigned int a_nKey) const
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            return static_cast<SmartData::IAttribute*>(pObject)->HasMember(a_nKey);
        }
        return false;
    }

    void AddMember(unsigned int a_nId, unsigned int a_nKey, SmartData::IAttribute* a_pMember)
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            static_cast<SmartData::IAttribute*>(pObject)->AddMember(a_nKey, a_pMember);
        }
    }

    void RemoveMember(unsigned int a_nId, unsigned int a_nKey)
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            static_cast<SmartData::IAttribute*>(pObject)->RemoveMember(a_nKey);
        }
    }

    void SetMemberName(unsigned int a_nId, const ECBase::ECString& a_sName, unsigned int a_nKey)
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            static_cast<SmartData::IAttribute*>(pObject)->SetMemberName(a_sName, a_nKey);
        }
    }

    unsigned int GetMemberKey(unsigned int a_nId, const ECBase::ECString& a_sName) const
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            return static_cast<SmartData::IAttribute*>(pObject)->GetMemberKey(a_sName);
        }
        return 0;
    }

    const ECBase::ECString& GetMemberName(unsigned int a_nId, unsigned int a_nKey) const
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            return static_cast<SmartData::IAttribute*>(pObject)->GetMemberName(a_nKey);
        }
        return ECBase::ECString::s_sEmptyString;
    }

    bool HasNamedMembers() const
    {
        return false;
    }

    unsigned int GetNumMembers(unsigned int a_nId) const
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            return static_cast<SmartData::IAttribute*>(pObject)->GetNumMembers();
        }
        return 0;
    }

    SmartData::MemberIteratorImpl* CreateMemberIterator(unsigned int a_nId)
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            return static_cast<SmartData::IAttribute*>(pObject)->CreateMemberIterator();
        }
        return NULL;
    }

    SmartData::SmartObject* GetSmartObject(unsigned int a_nId)
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        if (pObject != NULL)
        {
            return static_cast<SmartData::IAttribute*>(pObject)->GetSmartObject();
        }
        return NULL;
    }
};

class ObjectIDArrayIteratorImpl : public SmartData::MemberIteratorImpl
{
public:
    ObjectIDArrayIteratorImpl(ECBase::ECDynArray<unsigned int>* a_pArray)
        : m_pArray(a_pArray)
        , m_nIndex(0)
    {
    }

    virtual void Next()
    {
        m_nIndex++;
    }

    virtual bool IsValid() const
    {
        return m_nIndex >= 0 && m_nIndex < (int)m_pArray->GetSize();
    }

    virtual int GetIndex() const
    {
        return m_nIndex;
    }

    virtual SmartData::IAttribute* GetCurrentMember()
    {
        CCObject* pObject = g_pAppManager->GetObjectById((*m_pArray)[m_nIndex]);
        if (pObject != NULL)
        {
            return pObject;
        }
        return &SmartData::NullAttribute::s_Instance;
    }

protected:
    ECBase::ECDynArray<unsigned int>* m_pArray;
    int                               m_nIndex;
};

class ObjectIDArrayMemberLookup : public SmartData::IndexedPointerMemberLookup
{
public:
    SmartData::IAttribute* GetMember(const ECBase::ECDynArray<unsigned int>& a_aIds, unsigned int a_nKey)
    {
        if (a_nKey < a_aIds.size())
        {
            CCObject* pObject = g_pAppManager->GetObjectById(a_aIds[a_nKey]);
            if (pObject != NULL)
            {
                return pObject;
            }
        }
        return &SmartData::NullAttribute::s_Instance;
    }

    const ECBase::ECString& GetMemberName(const ECBase::ECDynArray<unsigned int>& a_aIds, unsigned int a_nKey) const
    {
        static ECBase::ECString s_sName;
        s_sName = (int)a_nKey;
        return s_sName;
    }

    SmartData::MemberIteratorImpl* CreateMemberIterator(ECBase::ECDynArray<unsigned int>& a_aIds)
    {
        return new ObjectIDArrayIteratorImpl(&a_aIds);
    }
};

#endif // OBJECTIDLOOKUPPOLICIES_H
