#include "cclientexoapp.h"
#include "cgameobject.h"
#include "cobject.h"
#include "ccreature.h"
#include "cparty.h"
#include "gameobjectarray.h"

// PC 0x005D4FC0
CCModule* CClientExoApp::GetModule()
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray != NULL)
    {
        m_pObjectArray->GetGameObject(m_nModuleId, &pObject);
        if (pObject != NULL)
        {
            return pObject->AsModule();
        }
    }
    return NULL;
}

// PC 0x005D57C0
CCParty* CClientExoApp::GetParty()
{
    if (m_pPlayer != NULL)
    {
        return m_pPlayer->m_pParty;
    }
    return NULL;
}

// PC 0x005D5840
CGameObject* CClientExoApp::GetGameObjectById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    return m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS ? pObject : NULL;
}

// PC 0x005D5870
CCItem* CClientExoApp::GetItemById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_ITEM)
        {
            return pObject->AsItem();
        }
    }
    return NULL;
}

// PC 0x005D58C0
CCCreature* CClientExoApp::GetCreatureById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
        {
            return pObject->AsCreature();
        }
    }
    return NULL;
}

// PC 0x005D5910
CCModule* CClientExoApp::GetModuleById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_MODULE)
        {
            return pObject->AsModule();
        }
    }
    return NULL;
}

// PC 0x005D5960
CCArea* CClientExoApp::GetAreaById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREA)
        {
            return pObject->AsArea();
        }
    }
    return NULL;
}

// PC 0x005D59B0
CCSoundObject* CClientExoApp::GetSoundObjectById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_SOUND)
        {
            return pObject->AsSoundObject();
        }
    }
    return NULL;
}

// PC 0x005D5A00
MapObject* CClientExoApp::GetMapObjectById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_MAPOBJECT)
        {
            return pObject->AsMapObject();
        }
    }
    return NULL;
}

// PC 0x005D5A50
MapLocation* CClientExoApp::GetMapLocationById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_MAPLOCATION)
        {
            return pObject->AsMapLocation();
        }
    }
    return NULL;
}

// PC 0x005D5AA0
CCTrigger* CClientExoApp::GetTriggerById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
        {
            return pObject->AsTrigger();
        }
    }
    return NULL;
}

// PC 0x005D5AF0
CCProjectile* CClientExoApp::GetProjectileById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PROJECTILE)
        {
            return pObject->AsProjectile();
        }
    }
    return NULL;
}

// PC 0x005D5B40
CCPlaceable* CClientExoApp::GetPlaceableById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
        {
            return pObject->AsPlaceable();
        }
    }
    return NULL;
}

// PC 0x005D5B90
CCAreaOfEffectObject* CClientExoApp::GetAreaOfEffectObjectById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL && pObject->m_nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
        {
            return pObject->AsAreaOfEffectObject();
        }
    }
    return NULL;
}

// PC 0x005D5BE0
CCObject* CClientExoApp::GetObjectById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL)
        {
            return pObject->AsObject();
        }
    }
    return NULL;
}

// PC 0x005D5C20
ItemPossessor* CClientExoApp::GetItemPossessorById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL)
        {
            return pObject->AsItemPossessor();
        }
    }
    return NULL;
}

// PC 0x005D5C60
CCWayPoint* CClientExoApp::GetWayPointById(unsigned int nId)
{
    CGameObject* pObject = NULL;
    if (m_pObjectArray->GetGameObject(nId, &pObject) == GameObjectArray::SUCCESS)
    {
        if (pObject != NULL)
        {
            return pObject->AsWayPoint();
        }
    }
    return NULL;
}

// PC 0x005D5CA0
unsigned int CClientExoApp::GetPlayerCreatureId()
{
    if (m_pPlayer != NULL)
    {
        return m_pPlayer->m_nCreatureId;
    }
    return INVALID_OBJECT_ID;
}

// PC 0x005D5CC0
CCCreature* CClientExoApp::GetPlayerCreature()
{
    return GetCreatureById(GetPlayerCreatureId());
}

// PC 0x005D5CD0
unsigned int CClientExoApp::GetPlayerAreaId()
{
    unsigned int nAreaId = INVALID_OBJECT_ID;
    CCCreature* pCreature = GetPlayerCreature();
    if (pCreature != NULL)
    {
        nAreaId = pCreature->m_nAreaId;
    }
    return nAreaId;
}
