#include "WDObject.h"
#include "../Synchronization/ThreadManager.h"
#include "../Logging.h"
#include "../../include/cgameobject.h"

namespace EC
{

// PC 0x004EB9F0
WDObject::WDObject(unsigned int a_nId)
{
    m_nReferenceCount = 1;
    m_nId = a_nId;
}

void WDObject::RegisterTypes()
{
}

// PC 0x004EBA10
WDObject::~WDObject()
{
}

void WDObject::AddReference()
{
    EC_ASSERT(GetCurrentThreadId() == Multithreading::ThreadManager::s_nMainThreadId,
              L"Attempting to access a world database object (%x) from the wrong thread!", this);
    m_nReferenceCount++;
}

// PC 0x004EBA20
void WDObject::RemoveReference()
{
    EC_ASSERT(GetCurrentThreadId() == Multithreading::ThreadManager::s_nMainThreadId,
              L"Attempting to access a world database object (%x) from the wrong thread!", this);
    if (m_nReferenceCount > 0)
    {
        m_nReferenceCount--;
    }
    EC_ASSERT(m_nReferenceCount > 0, L"Orphaning WDObject");
}

// PC 0x004EBA30
void WDObject::GetTypeName(ECBase::ECString& a_sName)
{
    a_sName = L"Unknown Type";
}

// PC 0x004EBA50
GameObjectProxy::GameObjectProxy(unsigned int a_nId)
    : WDObject(a_nId)
{
    m_pGameObject = NULL;
}

// PC 0x004EBA70
GameObjectProxy::~GameObjectProxy()
{
}

void GameObjectProxy::SetGameObject(CGameObject* a_pGameObject)
{
    m_pGameObject = a_pGameObject;
}

// PC 0x004EBA80
void GameObjectProxy::GetTypeName(ECBase::ECString& a_sName)
{
    if (m_pGameObject != NULL)
    {
        m_pGameObject->GetDebugString(a_sName);
    }
    else
    {
        a_sName = L"No Game Object on Proxy";
    }
}

// PC 0x004EBAB0
bool WDObject::operator==(unsigned int a_nId)
{
    return GetId() == a_nId;
}

// PC 0x004EBAD0
bool WDObject::operator<(WDObject& a_Object)
{
    return GetId() < a_Object.GetId();
}

}
