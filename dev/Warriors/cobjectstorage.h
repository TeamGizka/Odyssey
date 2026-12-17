#ifndef _COBJECTSTORAGE_H_
#define _COBJECTSTORAGE_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CGameObject;
class CCreature;
class CProjectile;
class CArtPlaceable;
class CResGFF;

#define OBJECTSTORAGE_NUM_LISTS 11
#define OBJECTSTORAGE_LIST_PROJECTILE 8

///////////////////////////////////////////////////////////////////////////////
//  CObjectStorageLists
//
//  The game objects of one object type.
///////////////////////////////////////////////////////////////////////////////

class CObjectStorageLists
{
public:
    CObjectStorageLists();
    CObjectStorageLists(unsigned long nObjectType, unsigned long nPersistent, unsigned long nNonPersistent, unsigned long nArea);
    ~CObjectStorageLists();

    BOOL Init(unsigned long nObjectType, unsigned long nPersistent, unsigned long nNonPersistent, unsigned long nArea);
    void Clean();
    void Update();
    void CalculateRoom();
    int GetNearestList(const Vector& vPosition, float fRange, CObjectId* pList, int nMax, int bSelectable);
    int GetAllInRange(const Vector& vPosition, float fRange, CObjectId** ppList, int nMax, int bSelectable);
    int GetAllInArc(const Vector& vPosition, const Vector& vDirection, float fRange, float fAngle, CObjectId** ppList);
    CGameObject* GetFirst(unsigned long& nIterator);
    CGameObject* GetNext(unsigned long& nIterator);
    CGameObject* GetLast(unsigned long& nIterator);
    CGameObject* GetPrev(unsigned long& nIterator);
    CGameObject* GetElementAt(unsigned long nIndex);
    unsigned char GetGameObject(const CObjectId& oid, CGameObject** ppObject);
    CGameObject* GetGameObject(unsigned long nIndex, int bPersistent);
    CGameObject* GetNearest(const Vector& vPosition, float fRange, unsigned char nFlags, int bSelectable);
    CGameObject* GetNextAvailGameObject();
    int GetTotalGameObject(unsigned long nArea);
    unsigned char DeleteGameObject(const CObjectId& oid);

    CGameObject** m_pPersistent;            // +0
    CGameObject** m_pNonPersistent;         // +4
    unsigned long m_nNumPersistent;         // +8
    unsigned long m_nNumNonPersistent;      // +12
    unsigned long m_nObjectType;            // +16
    unsigned long m_nArea;                  // +20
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
    static const unsigned char RC_UNKNOWN;
    static const unsigned char RC_DELETED;
    static const unsigned char RC_UNLOADED;
    static const unsigned char RC_UNKNOWNTYPE;
    static const unsigned char RC_AREAMISMATCH;
    static const unsigned char RC_INDEXMISMATCH;
    static const unsigned char RC_BADSTATICINDEX;
    static const unsigned char RC_BADDYNAMICINDEX;
    static const unsigned char RC_PERSISTANTMISMATCH;

    CObjectStorage();

    void Clean();
    BOOL SaveAreaSave(const CExoString& sArea, int bClear);
    BOOL LoadAreaSave(CResGFF* pRes, const CExoString& sArea);
    BOOL InitStorageList(unsigned long nObjectType, unsigned long nPersistent, unsigned long nNonPersistent, unsigned long nArea);
    void DestroyStorageLists();
    void Update(unsigned long nObjectType);
    void CalculateRoom(unsigned long nObjectType);

    unsigned char GetGameObject(const CObjectId& oid, CGameObject** ppObject);
    CGameObject* GetGameObject(const CObjectId& oid);
    CGameObject* GetGameObject(unsigned long nObjectType, unsigned long nArea, unsigned long nIndex, int bPersistent);
    CCreature* GetCreature(const CObjectId& oid);
    CProjectile* GetProjectile(const CObjectId& oid);
    CGameObject* GetObjectByTag(char* sTag, unsigned long nObjectType, unsigned long nNth);
    CArtPlaceable* GetPlaceableByUniqueId(unsigned long nUniqueId);
    int GetTotalGameObject(unsigned long nObjectType, unsigned long nArea, unsigned long nFlags);
    CGameObject* GetFirst(unsigned long nObjectType, unsigned long nArea, unsigned long& nIterator);
    CGameObject* GetNext(unsigned long nObjectType, unsigned long nArea, unsigned long& nIterator);
    CGameObject* GetLast(unsigned long nObjectType, unsigned long nArea, unsigned long& nIterator);
    CGameObject* GetPrev(unsigned long nObjectType, unsigned long nArea, unsigned long& nIterator);
    CGameObject* GetElementAt(unsigned long nObjectType, unsigned long nArea, unsigned long nIndex);
    int GetListSize(unsigned long nObjectType, unsigned long nArea, int bPersistent);
    int GetTotalListSize(unsigned long nObjectType, unsigned long nArea);
    int GetAllInRange(unsigned long nObjectType, const Vector& vPosition, unsigned long nArea, float fRange, CObjectId** ppList, int nMax, int bSelectable);
    int GetAllInArc(unsigned long nObjectType, const Vector& vPosition, const Vector& vDirection, unsigned long nArea, float fRange, float fAngle, int nMax, CObjectId** ppList);
    CGameObject* GetNearest(unsigned long nObjectType, const Vector& vPosition, unsigned long nArea, float fRange, unsigned char nFlags);
    CGameObject* GetNearestSelectable(unsigned long nObjectType, const Vector& vPosition, float fRange, int& nCount, float fAngle, CObjectId oidExclude, int bHostile);
    CGameObject* GetNextAvailGameObject(unsigned long nObjectType, unsigned long nArea);
    unsigned char DeleteGameObject(const CObjectId& oid);
    CGameObject* CreateDynamicGameObject(CResRef cResRef, unsigned long nObjectType);
    CProjectile* CreateDynamicProjectile();

    unsigned long m_nReserved0;             // +0, not named yet
    CObjectStorageLists m_aLists[OBJECTSTORAGE_NUM_LISTS];  // +4
};

#endif
