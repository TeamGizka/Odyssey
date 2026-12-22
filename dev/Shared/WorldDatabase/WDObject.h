#ifndef WDOBJECT_H
#define WDOBJECT_H

#include "../BaseClasses/ECString.h"

class CGameObject;

namespace EC
{

class WDObject
{
public:
    WDObject(unsigned int a_nId);

    static void RegisterTypes();

    virtual void Initialize() {}
    virtual void SetId(unsigned int a_nId)
    {
        m_nId = a_nId;
    }
    virtual void AddReference();
    virtual void RemoveReference();
    virtual unsigned int GetReferenceCount()
    {
        return m_nReferenceCount;
    }
    virtual ~WDObject();
    virtual unsigned int GetId()
    {
        return m_nId;
    }
    virtual CGameObject* GetGameObject()
    {
        return NULL;
    }
    virtual void* GetData()
    {
        return NULL;
    }
    virtual bool operator==(unsigned int a_nId);
    virtual bool operator<(WDObject& a_Object);
    virtual void GetTypeName(ECBase::ECString& a_sName);

protected:
    unsigned int m_nId;
    unsigned int m_nReferenceCount;
};

class GameObjectProxy : public WDObject
{
public:
    GameObjectProxy(unsigned int a_nId);
    virtual ~GameObjectProxy();

    virtual CGameObject* GetGameObject()
    {
        return m_pGameObject;
    }
    virtual void GetTypeName(ECBase::ECString& a_sName);

    void SetGameObject(CGameObject* a_pGameObject);

protected:
    CGameObject* m_pGameObject;
};

}

#endif // WDOBJECT_H
