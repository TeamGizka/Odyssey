#ifndef WORLDDATABASE_H
#define WORLDDATABASE_H

#include "../BaseClasses/ECString.h"
#include "../BaseClasses/ECDynArray.h"
#include "../BaseClasses/ECHashMap.h"
#include "ResourceProxy.h"

class CGameObject;
class GFFStructDefinitionEntry;
class MutableGFF;
class MutableGFFStructInstance;

namespace EC
{
class WDObject;
}

class WorldDatabase
{
public:
    enum
    {
        OBJECT_ID_RANGE_DYNAMIC = 0,
        OBJECT_ID_RANGE_STATIC = 1,
        OBJECT_ID_RANGE_TEMPORARY = 2,
        OBJECT_ID_RANGE_COUNT = 3
    };

    class ObjectIdRange
    {
    public:
        ObjectIdRange(unsigned int a_nFirstId, unsigned int a_nLastId);

        void SaveToGFF(MutableGFFStructInstance& a_Struct, unsigned int a_nRange);
        void LoadFromGFF(MutableGFFStructInstance& a_Struct);

        unsigned int m_nFirstId;
        unsigned int m_nLastId;
        unsigned int m_nCurrentId;
        bool         m_bWrapped;
    };

    WorldDatabase();

    static void StartServices();
    static void StopServices();
    static WorldDatabase* GetInstance();

    static const int s_nImmediatePriority;
    static const int s_nHighPriority;
    static const int s_nDefaultPriority;

    static bool WaitForResource(ResourceProxy& a_Resource);
    static ResourceProxy RequestResource(const ECBase::ECString& a_sName, int a_nPriority = s_nDefaultPriority);
    static ResourceProxy LoadResourceSynchronously(const ECBase::ECString& a_sName);
    static ResourceProxy DemandResource(const ECBase::ECString& a_sName, int a_nPriority = s_nDefaultPriority);

    static unsigned int DeclareGFFStruct(MutableGFF& a_GFF);
    static void DeclareGFFFields(GFFStructDefinitionEntry& a_Definition, MutableGFF& a_GFF);
    void SaveToGFF(MutableGFFStructInstance& a_Struct);
    void LoadFromGFF(MutableGFFStructInstance& a_Struct);

    unsigned int AddObject(EC::WDObject* a_pObject, unsigned int a_nId);
    unsigned int AddGameObject(unsigned int a_nId, CGameObject* a_pGameObject);
    EC::WDObject* LockObject(unsigned int a_nId, bool a_bWrite);
    void UnlockObject(EC::WDObject*& a_pObject);
    void DestroyObject(unsigned int a_nId);
    void ReleaseObject(EC::WDObject*& a_pObject);
    bool GetObjectIds(ECBase::ECDynArray<unsigned int>& a_aIds);
    void Reset(bool a_bRecreate);

private:
    void CreateIdRanges();
    unsigned int GetNextId(int a_nRange);
    bool ReserveId(unsigned int a_nId, int a_nRange);
    bool LockForRead(EC::WDObject* a_pObject, bool a_bWait);
    bool LockForWrite(EC::WDObject* a_pObject, bool a_bWait);
    void Unlock(EC::WDObject* a_pObject, bool a_bWrite);
    void DeleteAllObjects();

    ECBase::ECHashMap<unsigned int, EC::WDObject*> m_Objects;
    ObjectIdRange*                                 m_apIdRanges[OBJECT_ID_RANGE_COUNT];

    static WorldDatabase* s_pInstance;
};

#endif // WORLDDATABASE_H
