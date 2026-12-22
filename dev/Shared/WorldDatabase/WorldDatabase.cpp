#include "WorldDatabase.h"
#include "WDObject.h"
#include "../ResMan/Resource.h"
#include "../ResMan/ResourceManager.h"
#include "../Synchronization/ThreadManager.h"
#include "../Logging.h"
#include "MutableGFF.h"
#include "cgameobject.h"
#include "../../game/clientcore/include/cclientexoapp.h"

using ECBase::ECString;

enum
{
    GFF_STRUCT_TYPE_OBJECT_ID_RANGE = 0x45424457,
    GFF_FIELD_OBJECT_ID_RANGE_LIST = 16500,
    GFF_FIELD_OBJECT_ID_RANGE_TYPE = 16501,
    GFF_FIELD_OBJECT_ID_RANGE_CURRENT = 16502
};

// PC 0x004D5920
WorldDatabase::ObjectIdRange::ObjectIdRange(unsigned int a_nFirstId, unsigned int a_nLastId)
{
    if (a_nFirstId == 0)
    {
        a_nFirstId = 1;
    }
    m_nFirstId = a_nFirstId;
    m_nLastId = a_nLastId;
    m_nCurrentId = a_nFirstId - 1;
    m_bWrapped = false;
}

// PC 0x004D5950
bool WorldDatabase::LockForRead(EC::WDObject* a_pObject, bool a_bWait)
{
    a_pObject->AddReference();
    return true;
}

bool WorldDatabase::LockForWrite(EC::WDObject* a_pObject, bool a_bWait)
{
    a_pObject->AddReference();
    return true;
}

// PC 0x004D5960
bool WorldDatabase::WaitForResource(ResourceProxy& a_Resource)
{
    int nStatus;
    while ((nStatus = a_Resource.GetStatus()) == Resource::RESOURCE_STATUS_LOADING)
    {
        ECBase::SwitchToThread();
    }
    if (nStatus == Resource::RESOURCE_STATUS_LOADED)
    {
        return true;
    }
    a_Resource.Release();
    EC_LOG(EC::LogType_Error, L"Failed to demand resource [%ls].", a_Resource.GetName().c_str());
    return false;
}

// PC 0x004D59A0
void WorldDatabase::CreateIdRanges()
{
    m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC] = new ObjectIdRange(0x00000001, 0x3FFFFFFF);
    m_apIdRanges[OBJECT_ID_RANGE_STATIC] = new ObjectIdRange(0x40000000, 0x7FFFFFFF);
    m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY] = new ObjectIdRange(0x80000000, 0xFFFFFFFE);
}

// PC 0x004D5A20
void WorldDatabase::ObjectIdRange::SaveToGFF(MutableGFFStructInstance& a_Struct, unsigned int a_nRange)
{
    a_Struct.WriteUInt(GFF_FIELD_OBJECT_ID_RANGE_TYPE, a_nRange);
    a_Struct.WriteUInt(GFF_FIELD_OBJECT_ID_RANGE_CURRENT, m_nCurrentId);
}

// PC 0x004D5A50
ResourceProxy WorldDatabase::RequestResource(const ECString& a_sName, int a_nPriority)
{
    Resource* pResource = NULL;
    if (!a_sName.IsEmpty())
    {
        pResource = ResourceManager::GetInstance()->GetResource(a_sName, a_nPriority, NULL, false);
    }
    return ResourceProxy(pResource);
}

// PC 0x004D5A90
ResourceProxy WorldDatabase::LoadResourceSynchronously(const ECString& a_sName)
{
    Resource* pResource = NULL;
    if (!a_sName.IsEmpty())
    {
        int nPriority = s_nImmediatePriority;
        pResource = ResourceManager::GetInstance()->GetResource(a_sName, nPriority, NULL, true);
    }
    return ResourceProxy(pResource);
}

// PC 0x004D5AD0
void WorldDatabase::SaveToGFF(MutableGFFStructInstance& a_Struct)
{
    if (a_Struct.IsValid())
    {
        MutableGFFList<MutableGFFStructInstance> cList = a_Struct.GetList(GFF_FIELD_OBJECT_ID_RANGE_LIST);
        if (cList.IsValid())
        {
            cList.SetListSize(OBJECT_ID_RANGE_COUNT);
            MutableGFFStructInstance cRange = cList.GetElement(0);
            m_apIdRanges[OBJECT_ID_RANGE_STATIC]->SaveToGFF(cRange, OBJECT_ID_RANGE_STATIC);
            cRange = cList.GetElement(1);
            m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC]->SaveToGFF(cRange, OBJECT_ID_RANGE_DYNAMIC);
            cRange = cList.GetElement(2);
            m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY]->SaveToGFF(cRange, OBJECT_ID_RANGE_TEMPORARY);
        }
    }
}

// PC 0x004D5BA0
ResourceProxy WorldDatabase::DemandResource(const ECString& a_sName, int a_nPriority)
{
    bool bMainThread = GetCurrentThreadId() == Multithreading::ThreadManager::s_nMainThreadId;
    if (bMainThread && g_pAppManager != NULL && (g_pAppManager->GetGameMode() == 0 || g_pAppManager->GetGameMode() == 1))
    {
        return LoadResourceSynchronously(a_sName);
    }
    EC_LOG(EC::LogType_FW_FileAccess, L"Demanding Resource: %ls", a_sName.c_str());
    ResourceProxy cResource = RequestResource(a_sName, a_nPriority);
    if (cResource.m_pResource != NULL)
    {
        WaitForResource(cResource);
    }
    return cResource;
}

// PC 0x004D5CD0
void WorldDatabase::ObjectIdRange::LoadFromGFF(MutableGFFStructInstance& a_Struct)
{
    unsigned int nCurrentId = a_Struct.ReadUInt(GFF_FIELD_OBJECT_ID_RANGE_CURRENT, m_nCurrentId);
    if (nCurrentId < m_nLastId && nCurrentId >= m_nFirstId)
    {
        m_nCurrentId = nCurrentId;
    }
}

// PC 0x004D5D00
void WorldDatabase::LoadFromGFF(MutableGFFStructInstance& a_Struct)
{
    if (a_Struct.IsValid())
    {
        MutableGFFList<MutableGFFStructInstance> cList = a_Struct.GetList(GFF_FIELD_OBJECT_ID_RANGE_LIST);
        if (cList.IsValid())
        {
            unsigned int nCount = cList.GetListSize();
            MutableGFFStructInstance cRange;
            for (unsigned int i = 0; i < nCount; i++)
            {
                cRange = cList.GetElement(i);
                unsigned int nRange = cRange.ReadUInt(GFF_FIELD_OBJECT_ID_RANGE_TYPE, INVALID_OBJECT_ID);
                if (nRange == OBJECT_ID_RANGE_STATIC)
                {
                    m_apIdRanges[OBJECT_ID_RANGE_STATIC]->LoadFromGFF(cRange);
                }
                else if (nRange == OBJECT_ID_RANGE_DYNAMIC)
                {
                    m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC]->LoadFromGFF(cRange);
                }
                else if (nRange == OBJECT_ID_RANGE_TEMPORARY)
                {
                    m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY]->LoadFromGFF(cRange);
                }
            }
        }
    }
}

// PC 0x004D5DC0
unsigned int WorldDatabase::GetNextId(int a_nRange)
{
    unsigned int nId = INVALID_OBJECT_ID;
    ObjectIdRange* pRange = m_apIdRanges[a_nRange];
    if (pRange != NULL)
    {
        pRange->m_nCurrentId++;
        if (pRange->m_nCurrentId >= pRange->m_nLastId)
        {
            pRange->m_bWrapped = true;
            pRange->m_nCurrentId = pRange->m_nFirstId - 1;
            EC_LOG(EC::LogType_FW_WorldDatabase, L"Object ID space exhausted, reusing old IDs");
        }
        if (!pRange->m_bWrapped)
        {
            nId = pRange->m_nCurrentId;
        }
        else
        {
            unsigned int nStartId = pRange->m_nCurrentId;
            nId = nStartId;
            while (m_Objects.Get(nId) != NULL)
            {
                nId++;
                if (nId >= INVALID_OBJECT_ID)
                {
                    nId = pRange->m_nFirstId - 1;
                }
                if (nId == nStartId)
                {
                    EC_LOG(EC::LogType_FW_WorldDatabase, L"No object IDs available");
                    nId = INVALID_OBJECT_ID;
                    break;
                }
                pRange->m_nCurrentId = nId;
            }
        }
    }
    return nId;
}

// PC 0x004D5E60
bool WorldDatabase::ReserveId(unsigned int a_nId, int a_nRange)
{
    EC_ASSERT(a_nId != INVALID_OBJECT_ID, L"Requesting invalid ID");
    ObjectIdRange* pRange = m_apIdRanges[a_nRange];
    bool bReserved = false;
    if (pRange != NULL)
    {
        EC_ASSERT(a_nId >= pRange->m_nFirstId && a_nId <= pRange->m_nLastId, L"Requesting OID out of range");
        if (a_nId > pRange->m_nCurrentId && !pRange->m_bWrapped)
        {
            pRange->m_nCurrentId = a_nId;
            bReserved = true;
        }
        else if (m_Objects.Get(a_nId) == NULL)
        {
            if (a_nId > pRange->m_nCurrentId)
            {
                pRange->m_nCurrentId = a_nId;
            }
            bReserved = true;
        }
    }
    return bReserved;
}

// PC 0x004D5EB0
EC::WDObject* WorldDatabase::LockObject(unsigned int a_nId, bool a_bWrite)
{
    if (a_nId == INVALID_OBJECT_ID)
    {
        return NULL;
    }
    EC::WDObject* pObject = m_Objects.Get(a_nId);
    if (pObject != NULL)
    {
        bool bLocked;
        if (a_bWrite)
        {
            bLocked = LockForWrite(pObject, false);
        }
        else
        {
            bLocked = LockForRead(pObject, false);
        }
        if (!bLocked)
        {
            pObject = NULL;
        }
    }
    return pObject;
}

// PC 0x004D5F00
bool WorldDatabase::GetObjectIds(ECBase::ECDynArray<unsigned int>& a_aIds)
{
    ECBase::ECHashMap<unsigned int, EC::WDObject*>::Position position;
    m_Objects.GetHeadPosition(position);
    while (position.m_bValid)
    {
        EC::WDObject* pObject = m_Objects.GetValue(position);
        if (pObject != NULL)
        {
            a_aIds.push_back(pObject->GetId());
        }
        m_Objects.GetNext(position);
    }
    return true;
}

// PC 0x004D64C0
unsigned int WorldDatabase::DeclareGFFStruct(MutableGFF& a_GFF)
{
    GFFStructDefinitionEntry definition;
    definition.m_nStructType = GFF_STRUCT_TYPE_OBJECT_ID_RANGE;
    definition.AddField(GFF_FIELD_OBJECT_ID_RANGE_TYPE, GFF_TYPE_UINT32);
    definition.AddField(GFF_FIELD_OBJECT_ID_RANGE_CURRENT, GFF_TYPE_UINT32);
    return a_GFF.ChangeStruct(definition);
}

// PC 0x004D6570
void WorldDatabase::DeclareGFFFields(GFFStructDefinitionEntry& a_Definition, MutableGFF& a_GFF)
{
    a_Definition.AddField(GFF_FIELD_OBJECT_ID_RANGE_LIST, GFF_FIELD_TYPE_LIST | GFF_FIELD_TYPE_STRUCT | DeclareGFFStruct(a_GFF));
}

// PC 0x004D65A0
WorldDatabase::WorldDatabase()
{
    CreateIdRanges();
}

// PC 0x004D6610
unsigned int WorldDatabase::AddObject(EC::WDObject* a_pObject, unsigned int a_nId)
{
    unsigned int nId = INVALID_OBJECT_ID;
    if (a_pObject != NULL)
    {
        if (a_nId != INVALID_OBJECT_ID)
        {
            nId = a_nId;
            int nRange = OBJECT_ID_RANGE_STATIC;
            if (a_nId >= m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC]->m_nFirstId && a_nId <= m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC]->m_nLastId)
            {
                nRange = OBJECT_ID_RANGE_DYNAMIC;
            }
            else if (a_nId >= m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY]->m_nFirstId &&
                     a_nId <= m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY]->m_nLastId)
            {
                nRange = OBJECT_ID_RANGE_TEMPORARY;
            }
            if (!ReserveId(a_nId, nRange))
            {
                nId = GetNextId(nRange);
                EC_LOG(EC::LogType_FW_WorldDatabase, L"Object ID %08u is in use, assigned %08u", a_nId, nId);
            }
        }
        else
        {
            nId = GetNextId(OBJECT_ID_RANGE_DYNAMIC);
        }
        a_pObject->SetId(nId);
        bool bAdded = m_Objects.Insert(nId, a_pObject);
        EC_ASSERT(bAdded, L"Failed to add object to the World Database");
    }
    EC_LOG(EC::LogType_FW_WorldDatabase, L"CREATE Game Object: %08u", nId);
    return nId;
}

// PC 0x004D66A0
void WorldDatabase::DeleteAllObjects()
{
    ECBase::ECHashMap<unsigned int, EC::WDObject*>::iterator it;
    for (it = m_Objects.begin(); it != m_Objects.end(); ++it)
    {
        delete (*it).second;
    }
    m_Objects.clear();
}

// PC 0x004D6700
void WorldDatabase::Reset(bool a_bRecreate)
{
    DeleteAllObjects();
    if (m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC] != NULL)
    {
        delete m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC];
        m_apIdRanges[OBJECT_ID_RANGE_DYNAMIC] = NULL;
    }
    if (m_apIdRanges[OBJECT_ID_RANGE_STATIC] != NULL)
    {
        delete m_apIdRanges[OBJECT_ID_RANGE_STATIC];
        m_apIdRanges[OBJECT_ID_RANGE_STATIC] = NULL;
    }
    if (m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY] != NULL)
    {
        delete m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY];
        m_apIdRanges[OBJECT_ID_RANGE_TEMPORARY] = NULL;
    }
    if (a_bRecreate)
    {
        CreateIdRanges();
    }
}

// PC 0x004D6760
unsigned int WorldDatabase::AddGameObject(unsigned int a_nId, CGameObject* a_pGameObject)
{
    EC::GameObjectProxy* pProxy = new EC::GameObjectProxy(a_nId);
    pProxy->SetGameObject(a_pGameObject);
    return AddObject(pProxy, a_nId);
}

// PC 0x004D67E0
void WorldDatabase::DestroyObject(unsigned int a_nId)
{
    if (a_nId != INVALID_OBJECT_ID)
    {
        EC::WDObject* pObject = m_Objects.Get(a_nId);
        if (pObject != NULL)
        {
            if (pObject->GetReferenceCount() > 1)
            {
                pObject->RemoveReference();
            }
            else
            {
                m_Objects.erase(a_nId);
                EC_LOG(EC::LogType_FW_WorldDatabase, L"DESTROY Game Object: %08u", a_nId);
                delete pObject;
            }
        }
        else
        {
            EC_LOG(EC::LogType_FW_WorldDatabase, L"Attempting to destroy an object which is not in the World Database");
        }
    }
}

// PC 0x004D6840
void WorldDatabase::ReleaseObject(EC::WDObject*& a_pObject)
{
    if (a_pObject != NULL)
    {
        if (a_pObject->GetReferenceCount() > 1)
        {
            a_pObject->RemoveReference();
        }
        else
        {
            m_Objects.erase(a_pObject->GetId());
            delete a_pObject;
            a_pObject = NULL;
        }
    }
}

// PC 0x004D68A0
void WorldDatabase::Unlock(EC::WDObject* a_pObject, bool a_bWrite)
{
    ReleaseObject(a_pObject);
}

// PC 0x004D68B0
void WorldDatabase::UnlockObject(EC::WDObject*& a_pObject)
{
    if (a_pObject != NULL)
    {
        Unlock(a_pObject, false);
    }
    a_pObject = NULL;
}
