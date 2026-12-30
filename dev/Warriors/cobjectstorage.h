#ifndef _COBJECTSTORAGE_H_
#define _COBJECTSTORAGE_H_

#include <float.h>
#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CGameObject;
class CCreature;
class CProjectile;
class CArtPlaceable;
class CResGFF;

// The most objects GetNearestList sorts
#define OBJECTSTORAGE_MAX_NEAREST 31

// The save type of SaveAreaSave that writes the area to the combat retry data
#define AREASAVE_COMBAT_RETRY 3

///////////////////////////////////////////////////////////////////////////////
//  COIdAngle
//
//  An object id with its angle from a direction, sorted with qsort.
///////////////////////////////////////////////////////////////////////////////

class COIdAngle
{
public:
    COIdAngle()
    {
        m_oid = CObjectId::INVALID_OID;
        m_fAngle = FLT_MAX;
        m_fDistance = FLT_MAX;
    }
    // PC 0x0045EBB0
    static int Compare(const void* pFirst, const void* pSecond)
    {
        if (((COIdAngle*)pFirst)->m_fAngle < ((COIdAngle*)pSecond)->m_fAngle)
        {
            return -1;
        }
        return 1;
    }

    CObjectId m_oid;                        // +0
    float m_fAngle;                         // +4
    float m_fDistance;                      // +8
};

///////////////////////////////////////////////////////////////////////////////
//  CObjectStorageLists
//
//  The game objects of one object type: a static list (loaded with the
//  area) followed by a dynamic list (created at run time). A dynamic slot
//  that is free has the deleted bit set in its object's id.
///////////////////////////////////////////////////////////////////////////////

class CObjectStorageLists
{
public:
    static const int USE_DEFAULT_DYNAMIC_LIST_SIZE;
    static const int MINIMUM_DYNAMIC_LIST_SIZE;

    CObjectStorageLists()
    {
        m_nStaticList = 0;
        m_nDynamicList = 0;
        m_pObjects = NULL;
        m_pnUseStamp = NULL;
        m_nUseStamp = 0;
        m_pObjectIdList = NULL;
    }
    CObjectStorageLists(unsigned long nArea, unsigned long nObjectType, unsigned long nStaticListSize, unsigned long nDynamicListSize);
    ~CObjectStorageLists();

    void Init(unsigned long nArea, unsigned long nObjectType, unsigned long nStaticListSize, unsigned long nDynamicListSize);
    CGameObject* GetGameObject(unsigned long nIndex, BOOL bPersistant);
    CGameObject* GetTotalGameObject(unsigned long nIndex);
    void Update();
    void CalculateRoom();
    void GetNearestList(const Vector& vPosition, float fRange, CObjectId* pList, int nMax, BOOL bSelectable);
    int GetAllInRange(const Vector& vPosition, float fRange, CObjectId** ppList, BOOL bUpdateable, BOOL bFlat);
    CGameObject* GetNext(unsigned long& nIterator);
    CGameObject* GetElementAt(unsigned long nIndex);
    unsigned char GetGameObject(const CObjectId& oid, CGameObject** ppObject);
    CObjectId GetNearest(const Vector& vPosition, float fRange, unsigned char nNth, BOOL bSelectable);
    CGameObject* GetNextAvailGameObject();
    unsigned char DeleteGameObject(const CObjectId& oid);
    CGameObject* GetFirst(unsigned long& nIterator);
    CGameObject* GetLast(unsigned long& nIterator);
    CGameObject* GetPrev(unsigned long& nIterator);

    void Clean();
    int GetAllInArc(const Vector&, const Vector&, float, float, CObjectId**);

    CGameObject** m_pObjects;               // +0
    unsigned int m_nStaticList;             // +4
    unsigned int m_nDynamicList;            // +8
    unsigned int* m_pnUseStamp;             // +12, when each slot was last handed out
    unsigned int m_nUseStamp;               // +16
    CObjectId* m_pObjectIdList;             // +20, the result list of GetAllInRange
};

///////////////////////////////////////////////////////////////////////////////
//  CObjectStorage
//
//  Every game object of the campaign, by object type.
///////////////////////////////////////////////////////////////////////////////

class CObjectStorage
{
public:
    static const unsigned char RC_SUCCESS;
    static const unsigned char RC_BADSTATICINDEX;
    static const unsigned char RC_BADDYNAMICINDEX;
    static const unsigned char RC_DELETED;
    static const unsigned char RC_UNLOADED;
    static const unsigned char RC_UNKNOWNTYPE;
    static const unsigned char RC_INDEXMISMATCH;
    static const unsigned char RC_PERSISTANTMISMATCH;
    static const unsigned char RC_UNKNOWN;
    static const unsigned char RC_AREAMISMATCH;

    CObjectStorage();

    void Clean();
    BOOL SaveAreaSave(const CExoString& sDirectory, int nSaveType);
    CGameObject* GetGameObject(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex, BOOL bPersistant = TRUE);
    CGameObject* GetTotalGameObject(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex);
    CGameObject* GetNext(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator);
    CGameObject* GetElementAt(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex);
    unsigned int GetListSize(unsigned long nArea, unsigned long nObjectType, BOOL bPersistant);
    unsigned int GetTotalListSize(unsigned long nArea, unsigned long nObjectType);
    void Update(unsigned long nArea);
    void CalculateRoom(unsigned long nArea);
    int GetAllInRange(unsigned long nArea, const Vector& vPosition, unsigned long nObjectType, float fRange, CObjectId** ppList, BOOL bUpdateable, BOOL bFlat);
    void InitStorageList(unsigned long nArea, unsigned long nObjectType, unsigned long nStaticListSize, unsigned long nDynamicListSize);
    void DestroyStorageLists();
    unsigned char GetGameObject(const CObjectId& oid, CGameObject** ppObject);
    CCreature* GetCreature(const CObjectId& oid);
    CGameObject* GetFirst(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator);
    CGameObject* GetLast(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator);
    CGameObject* GetPrev(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator);
    CGameObject* GetObjectByTag(char* sTag, unsigned long nArea, unsigned long nObjectType);
    CArtPlaceable* GetPlaceableByUniqueId(unsigned long nUniqueId);
    CObjectId GetNearest(unsigned long nArea, const Vector& vPosition, unsigned long nObjectType, float fRange, unsigned char nNth);
    CGameObject* GetNextAvailGameObject(unsigned long nArea, unsigned long nObjectType);
    unsigned char DeleteGameObject(const CObjectId& oid);
    CGameObject* CreateDynamicGameObject(CResRef cResRef, unsigned long nObjectType);
    CProjectile* CreateDynamicProjectile();
    CGameObject* GetGameObject(const CObjectId& oid);
    CObjectId GetNearestSelectable(unsigned long nObjectType, const Vector& vPosition, float fRange, int& nCurrent, float fHeight, CObjectId oidExclude, BOOL bPrevious);
    BOOL LoadAreaSave(CResGFF* pRes, const CExoString& sArea);
    int GetAllInArc(unsigned long, const Vector&, const Vector&, unsigned long, float, float, BOOL, CObjectId**);
    CProjectile* GetProjectile(const CObjectId& oid);

    CObjectStorageLists m_lPlayerCreatures; // +0
    CObjectStorageLists m_lAreas;           // +24
    unsigned int m_nNumAreas;               // +48
    CObjectStorageLists m_lCreatures;       // +52
    CObjectStorageLists m_lTriggers;        // +76
    CObjectStorageLists m_lPlaceables;      // +100
    CObjectStorageLists m_lWaypoints;       // +124
    CObjectStorageLists m_lSoundObjects;    // +148
    CObjectStorageLists m_lCrowdObjects;    // +172
    CObjectStorageLists m_lProjectiles;     // +196
    CObjectStorageLists m_lStores;          // +220
    CObjectStorageLists m_lCameraWaypoints; // +244
};
extern BOOL g_bAreaOverride;

#endif
