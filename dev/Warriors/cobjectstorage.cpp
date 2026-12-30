///////////////////////////////////////////////////////////////////////////////
//  cobjectstorage.cpp
//
//  The game objects of the campaign, one list per object type.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "cgameobject.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ctrigger.h"
#include "carea.h"
#include "cprojectile.h"
#include "artplaceable.h"
#include "cobjectstorage.h"
#include "cwaypoint.h"
#include "csoundobject.h"
#include "ccrowdobject.h"
#include "cstore.h"
#include "ccamerawaypoint.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "resgff.h"
#include "../Aurora/aurmodel.h"
#include "cstatuslist.h"
#include "canimbase.h"
#include "ccollisionmesh.h"
#include "artplaceablemesh.h"

#define MAX_SELECTABLE_OBJECTS      32
#define SELECTABLE_NEAR_RANGE       0.5f
#define SELECTABLE_ANGLE_BIAS       0.017453292f

// CResGFF::GetFileData found the file but could not read it
#define GFF_FILE_CORRUPT            3

const unsigned char CObjectStorage::RC_SUCCESS = 0;
const unsigned char CObjectStorage::RC_BADSTATICINDEX = 1;
const unsigned char CObjectStorage::RC_BADDYNAMICINDEX = 2;
const unsigned char CObjectStorage::RC_DELETED = 3;
const unsigned char CObjectStorage::RC_UNLOADED = 4;
const unsigned char CObjectStorage::RC_UNKNOWNTYPE = 5;
const unsigned char CObjectStorage::RC_INDEXMISMATCH = 6;
const unsigned char CObjectStorage::RC_PERSISTANTMISMATCH = 7;
const unsigned char CObjectStorage::RC_UNKNOWN = 8;
const unsigned char CObjectStorage::RC_AREAMISMATCH = 9;

const int CObjectStorageLists::USE_DEFAULT_DYNAMIC_LIST_SIZE = -1;
const int CObjectStorageLists::MINIMUM_DYNAMIC_LIST_SIZE = 8;
BOOL g_bAreaOverride = FALSE;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
CObjectStorageLists::CObjectStorageLists(unsigned long nArea, unsigned long nObjectType, unsigned long nStaticListSize, unsigned long nDynamicListSize)
{
    m_nStaticList = 0;
    m_nDynamicList = 0;
    m_pObjects = NULL;
    m_pnUseStamp = NULL;
    m_nUseStamp = 0;
    m_pObjectIdList = NULL;
    Init(nArea, nObjectType, nStaticListSize, nDynamicListSize);
}

// PC 0x0045EBD0
CObjectStorageLists::~CObjectStorageLists()
{
    if (m_pObjects)
    {
        for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
        {
            if (m_pObjects[nObject])
            {
                delete m_pObjects[nObject];
            }
        }
        delete[] m_pObjects;
    }

    delete[] m_pnUseStamp;

    if (m_pObjectIdList)
    {
        delete[] m_pObjectIdList;
        m_pObjectIdList = NULL;
    }
}

// PC 0x0045EC30
void CObjectStorageLists::Init(unsigned long nArea, unsigned long nObjectType, unsigned long nStaticListSize, unsigned long nDynamicListSize)
{
    if (nDynamicListSize == USE_DEFAULT_DYNAMIC_LIST_SIZE)
    {
        nDynamicListSize = MINIMUM_DYNAMIC_LIST_SIZE;
    }
    unsigned int nOldListSize = m_nStaticList + m_nDynamicList;
    unsigned int nListSize = nStaticListSize + nDynamicListSize;
    if (nListSize != nOldListSize)
    {
        if (m_pObjects)
        {
            for (unsigned long nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
            {
                if (m_pObjects[nObject])
                {
                    delete m_pObjects[nObject];
                }
            }
            delete[] m_pObjects;
            m_pObjects = NULL;
        }

        delete[] m_pnUseStamp;
        m_pnUseStamp = NULL;
        m_nUseStamp = 0;

        if (m_pObjectIdList)
        {
            delete[] m_pObjectIdList;
            m_pObjectIdList = NULL;
        }

        m_nStaticList = nStaticListSize;
        m_nDynamicList = nDynamicListSize;

        if (nListSize)
        {
            m_pObjects = new CGameObject*[nListSize];
            m_pnUseStamp = new unsigned int[nListSize];
            m_pObjectIdList = new CObjectId[nListSize];
            memset(m_pObjects, 0, nListSize * sizeof(CGameObject*));

            for (unsigned long nObject = 0; nObject < nListSize; nObject++)
            {
                m_pnUseStamp[nObject] = 0;
                switch (nObjectType)
                {
                case OBJECT_TYPE_CREATURE:
                    m_pObjects[nObject] = new CCreature();
                    break;
                case OBJECT_TYPE_TRIGGER:
                    m_pObjects[nObject] = new CTrigger();
                    break;
                case OBJECT_TYPE_PLAYERCREATURE:
                    m_pObjects[nObject] = new CPlayerCreature();
                    break;
                case OBJECT_TYPE_AREA:
                    m_pObjects[nObject] = new CArea();
                    break;
                case OBJECT_TYPE_PLACEABLE:
                    m_pObjects[nObject] = new CArtPlaceable();
                    break;
                case OBJECT_TYPE_WAYPOINT:
                    m_pObjects[nObject] = new CWaypoint();
                    break;
                case OBJECT_TYPE_SOUND:
                    m_pObjects[nObject] = new CSoundObject();
                    break;
                case OBJECT_TYPE_CROWD:
                    m_pObjects[nObject] = new CCrowdObject();
                    break;
                case OBJECT_TYPE_PROJECTILE:
                    m_pObjects[nObject] = new CProjectile();
                    break;
                case OBJECT_TYPE_STORE:
                    m_pObjects[nObject] = new CStore();
                    break;
                case OBJECT_TYPE_CAMERAWAYPOINT:
                    m_pObjects[nObject] = new CCameraWaypoint();
                    break;
                }
            }
        }
    }

    CObjectId oid;
    oid.SetObjectType(nObjectType);

    unsigned long nObject;
    for (nObject = 0; nObject < m_nStaticList; nObject++)
    {
        m_pObjects[nObject]->Init();
        if (nObjectType == OBJECT_TYPE_AREA)
        {
            oid.SetArea(nObject);
        }
        else
        {
            oid.SetArea(nArea);
        }
        oid.SetPersistant(TRUE);
        oid.SetIndex(nObject);
        m_pObjects[nObject]->SetId(oid);
    }

    for (nObject = m_nStaticList; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        m_pObjects[nObject]->Init();
        if (nObjectType == OBJECT_TYPE_AREA)
        {
            oid.SetArea(nObject);
        }
        else
        {
            oid.SetArea(nArea);
        }
        oid.SetPersistant(FALSE);
        oid.SetDeleted(TRUE);
        oid.SetWrap(1);
        oid.SetIndex(nObject - m_nStaticList);
        m_pObjects[nObject]->SetId(oid);
    }
}

void CObjectStorageLists::Clean()
{
    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        m_pObjects[nObject]->Clean();
        m_pnUseStamp[nObject] = 0;
    }
}

// PC 0x00460CB0
unsigned char CObjectStorageLists::GetGameObject(const CObjectId& oid, CGameObject** ppObject)
{
    unsigned long nIndex = oid.GetIndex();
    if (oid.GetObjectType() == OBJECT_TYPE_AREA)
    {
        nIndex = 0;
    }

    *ppObject = NULL;


    if (!(oid.m_nId & CObjectId::MASK_PERSISTANT))
    {
        nIndex += m_nStaticList;
    }

    if ((oid.m_nId & CObjectId::MASK_PERSISTANT) && nIndex >= m_nStaticList)
    {
        return CObjectStorage::RC_BADSTATICINDEX;
    }
    if (!(oid.m_nId & CObjectId::MASK_PERSISTANT) && nIndex >= m_nStaticList + m_nDynamicList)
    {
        return CObjectStorage::RC_BADDYNAMICINDEX;
    }

    if (oid.GetDeleted())
    {
        return CObjectStorage::RC_DELETED;
    }

    *ppObject = m_pObjects[nIndex];
    return CObjectStorage::RC_SUCCESS;
}

// PC 0x0045F1B0
CGameObject* CObjectStorageLists::GetGameObject(unsigned long nIndex, BOOL bPersistant)
{
    if (bPersistant && nIndex < m_nStaticList)
    {
        return m_pObjects[nIndex];
    }
    if (nIndex < m_nDynamicList)
    {
        return m_pObjects[m_nStaticList + nIndex];
    }
    return NULL;
}

// PC 0x0045F1E0
CGameObject* CObjectStorageLists::GetTotalGameObject(unsigned long nIndex)
{
    if (nIndex < m_nStaticList + m_nDynamicList)
    {
        return m_pObjects[nIndex];
    }
    return NULL;
}

// PC 0x0045F200
void CObjectStorageLists::Update()
{
    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        if (m_pObjects[nObject]->IsUpdateable())
        {
            m_pObjects[nObject]->Update();
        }
    }
}

// PC 0x0045F240
void CObjectStorageLists::CalculateRoom()
{
    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        if (m_pObjects[nObject]->IsUpdateable())
        {
            m_pObjects[nObject]->DetermineRoom();
        }
        else
        {
            m_pObjects[nObject]->m_nRoom = -1;
        }
    }
}

// PC 0x00460D60
CObjectId CObjectStorageLists::GetNearest(const Vector& vPosition, float fRange, unsigned char nNth, BOOL bSelectable)
{
    if (nNth > OBJECTSTORAGE_MAX_NEAREST - 1)
    {
        return CObjectId::INVALID_ID;
    }

    CObjectId aList[OBJECTSTORAGE_MAX_NEAREST];
    GetNearestList(vPosition, fRange, aList, OBJECTSTORAGE_MAX_NEAREST, bSelectable);
    return aList[nNth];
}

// PC 0x0045F290
void CObjectStorageLists::GetNearestList(const Vector& vPosition, float fRange, CObjectId* pList, int nMax, BOOL bSelectable)
{
    float afDistance[OBJECTSTORAGE_MAX_NEAREST];
    Vector vTarget;
    if (nMax > OBJECTSTORAGE_MAX_NEAREST)
    {
        nMax = OBJECTSTORAGE_MAX_NEAREST;
    }
    int nEntry;
    BOOL bWalkTo = FALSE;
    float fRadius = 0.0f;
    for (nEntry = 0; nEntry < nMax; nEntry++)
    {
        afDistance[nEntry] = fRange * fRange + 1.0f;
        pList[nEntry] = CObjectId::INVALID_ID;
    }
    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        CGameObject* pObject = m_pObjects[nObject];
        if (!pObject->IsActive() || (pObject->GetId().m_nId & CObjectId::MASK_DELETED))
        {
            continue;
        }
        if (bSelectable == TRUE)
        {
            if (pObject->AsCCreature())
            {
                if (pObject->AsCCreature()->GetIsStunnedOrKnockedDown())
                {
                    continue;
                }
            }
            if (pObject->AsCTrigger())
            {
                if (pObject->m_nRoom == -1 || !pObject->AsCTrigger()->GetIsAreaTransition())
                {
                    continue;
                }
            }
        }
        if (!pObject->GetPositional())
        {
            continue;
        }
        if (pObject->AsCArtPlaceable())
        {
            CWalkToPoint* pWalkTo = pObject->AsCArtPlaceable()->GetNearestWalkTo(vPosition);
            if (pWalkTo)
            {
                Quaternion qOrientation = pObject->AsCArtPlaceable()->m_cAnimBase.GetModel(ANIMBASE_MODEL_BODY)->GetOrientation();
                vTarget = pWalkTo->GetWorldPosition(pObject->GetPosition(), qOrientation);
                fRadius = 0.0f;
                if (((CResFSM*)pObject->AsCArtPlaceable()->m_pResArtPlaceable)->m_cFSM.m_nClass == 1)
                {
                    fRadius = 2.0f;
                }
                bWalkTo = TRUE;
            }
            else
            {
                if (bSelectable == TRUE)
                {
                    continue;
                }
                vTarget = pObject->GetPosition();
            }
        }
        else if (pObject->AsCCreature())
        {
            vTarget = pObject->GetPosition();
            if (pObject->GetId() == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetSelectedObjectId())
            {
                fRadius = pObject->AsCCreature()->GetPersonalSpace() * 2.0f;
            }
            else
            {
                fRadius = pObject->AsCCreature()->GetPersonalSpace() - 0.5f;
            }
        }
        else
        {
            vTarget = pObject->GetPosition();
        }
        float fZ = vPosition.m_fZ - vTarget.m_fZ;
        float fY = vPosition.m_fY - vTarget.m_fY;
        float fX = vPosition.m_fX - vTarget.m_fX;
        float fDistance = fZ * fZ;
        fDistance += fX * fX;
        fDistance += fY * fY;
        if (fRadius > 0.0f)
        {
            fDistance = (float)fastsqrt(fDistance) - fRadius;
            if (fDistance > 0.0f)
            {
                fDistance = fDistance * fDistance;
            }
            else
            {
                fDistance = 0.0f;
            }
        }
        if (bWalkTo && !(pObject->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNSELECTABLE)) &&
                pObject->AsCArtPlaceable() &&
                ((CResFSM*)pObject->AsCArtPlaceable()->m_pResArtPlaceable)->m_cFSM.m_nClass == 1 &&
                g_pAppBase->GetCampaign()->GetPlayerCreature()->m_bPlaceableInUseRange)
        {
            if (fDistance < 225.0f)
            {
                pObject->AsCArtPlaceable()->m_bInUseRange = TRUE;
            }
            else
            {
                pObject->AsCArtPlaceable()->m_bInUseRange = FALSE;
            }
        }
        for (nEntry = 0; nEntry < nMax - 1; nEntry++)
        {
            if (fDistance < afDistance[nEntry])
            {
                memmove(&afDistance[nEntry + 1], &afDistance[nEntry], (nMax - nEntry - 1) * sizeof(float));
                memmove(&pList[nEntry + 1], &pList[nEntry], (nMax - nEntry - 1) * sizeof(CObjectId));
                afDistance[nEntry] = fDistance;
                pList[nEntry] = pObject->GetId();
                break;
            }
        }
    }
}

// PC 0x0045F7B0
int CObjectStorageLists::GetAllInRange(const Vector& vPosition, float fRange, CObjectId** ppList, BOOL bUpdateable, BOOL bFlat)
{
    int nCount = 0;
    float fRangeSquared = fRange * fRange;

    if (!ppList)
    {
        return 0;
    }

    *ppList = m_pObjectIdList;

    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        CGameObject* pObject = m_pObjects[nObject];
        BOOL bValid = TRUE;
        if ((pObject->GetId().m_nId & CObjectId::MASK_DELETED) || (bUpdateable && !pObject->IsActive()))
        {
            bValid = FALSE;
        }
        if (!bValid)
        {
            continue;
        }

        if (!pObject->GetPositional())
        {
            return 0;
        }

        float fDistance;
        if (bFlat)
        {
            fDistance = (vPosition.m_fX - pObject->GetPosition().m_fX) * (vPosition.m_fX - pObject->GetPosition().m_fX) +
                        (vPosition.m_fY - pObject->GetPosition().m_fY) * (vPosition.m_fY - pObject->GetPosition().m_fY);
        }
        else
        {
            fDistance = (vPosition.m_fX - pObject->GetPosition().m_fX) * (vPosition.m_fX - pObject->GetPosition().m_fX) +
                        (vPosition.m_fY - pObject->GetPosition().m_fY) * (vPosition.m_fY - pObject->GetPosition().m_fY) +
                        (vPosition.m_fZ - pObject->GetPosition().m_fZ) * (vPosition.m_fZ - pObject->GetPosition().m_fZ);
        }

        if (fDistance < fRangeSquared)
        {
            m_pObjectIdList[nCount++] = pObject->GetId();
        }
    }

    return nCount;
}

// Dead code: not in the PC executable
int CObjectStorageLists::GetAllInArc(const Vector& vPosition, const Vector& vDirection, float fRange, float fCosArc, CObjectId** ppList)
{
    int nCount = 0;
    float fRangeSquared = fRange * fRange;

    if (!ppList)
    {
        return 0;
    }

    *ppList = m_pObjectIdList;

    Vector vNormal = vDirection;
    vNormal.Normalize();
    Vector vArc;    // never filled in: the arc is always measured against the null vector

    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        CGameObject* pObject = m_pObjects[nObject];
        if (pObject->GetId().m_nId & CObjectId::MASK_DELETED)
        {
            continue;
        }

        if (!pObject->GetPositional())
        {
            return 0;
        }

        Vector vObject = pObject->GetPosition();
        float fDistance = (vPosition.m_fX - vObject.m_fX) * (vPosition.m_fX - vObject.m_fX) +
                          (vPosition.m_fY - vObject.m_fY) * (vPosition.m_fY - vObject.m_fY) +
                          (vPosition.m_fZ - vObject.m_fZ) * (vPosition.m_fZ - vObject.m_fZ);

        if (fDistance < fRangeSquared)
        {
            Vector vOffset = vObject - vPosition;
            vOffset.Normalize();
            if (vOffset * vArc >= fCosArc)
            {
                m_pObjectIdList[nCount++] = pObject->GetId();
            }
        }
    }

    return nCount;
}

// PC 0x00460DF0
CGameObject* CObjectStorageLists::GetNextAvailGameObject()
{
    if (m_nDynamicList == 0)
    {
        EXOWARNING(FALSE, "m_nDynamicList size == 0 on a CObjectStorageList.  Returning NULL");
        return NULL;
    }

    unsigned int nListSize = m_nStaticList + m_nDynamicList;
    CObjectId oid = CObjectId::INVALID_OID;
    unsigned int nSlot = nListSize;
    for (unsigned int nObject = m_nStaticList; nObject < nListSize; nObject++)
    {
        if (m_pObjects[nObject]->GetId().m_nId & CObjectId::MASK_DELETED)
        {
            nSlot = nObject;
            break;
        }
    }

    if (nSlot == nListSize)
    {
        unsigned int nOldest = m_pnUseStamp[m_nStaticList];
        unsigned int nOldestSlot = m_nStaticList;
        for (unsigned int nObject = m_nStaticList + 1; nObject < nListSize; nObject++)
        {
            if (m_pnUseStamp[nObject] < nOldest)
            {
                nOldest = m_pnUseStamp[nObject];
                nOldestSlot = nObject;
            }
        }
        nSlot = nOldestSlot;
    }

    m_pnUseStamp[nSlot] = m_nUseStamp;
    if (m_nUseStamp == 0xFFFFFFFF)
    {
        unsigned int nObject;
        unsigned int nLowest = m_pnUseStamp[m_nStaticList];
        unsigned int nHighest = nLowest;
        for (nObject = m_nStaticList; nObject < nListSize; nObject++)
        {
            if (m_pnUseStamp[nObject] < nLowest)
            {
                nLowest = m_pnUseStamp[nObject];
            }
            else if (m_pnUseStamp[nObject] > nHighest)
            {
                nHighest = m_pnUseStamp[nObject];
            }
        }

        if (nLowest <= 0x80000000)
        {
            nLowest = 0x80000000;
        }

        for (nObject = m_nStaticList; nObject < nListSize; nObject++)
        {
            if (nLowest < m_pnUseStamp[nObject])
            {
                m_pnUseStamp[nObject] -= nLowest;
            }
            else
            {
                m_pnUseStamp[nObject] = 0;
            }
        }

        m_nUseStamp = nHighest - nLowest;
    }
    m_nUseStamp++;
    CGameObject* pObject = m_pObjects[nSlot];
    oid.SetObjectType(pObject->GetId().GetObjectType());
    oid.SetArea(pObject->GetId().GetArea());
    oid.SetPersistant(FALSE);
    oid.SetDeleted(FALSE);
    oid.SetIndex(nSlot - m_nStaticList);
    unsigned long nWrap = pObject->GetId().GetWrap();
    nWrap++;
    oid.SetWrap(nWrap);

    pObject->Clean();
    pObject->Init();
    pObject->SetId(oid);
    return pObject;
}

// PC 0x00461040
unsigned char CObjectStorageLists::DeleteGameObject(const CObjectId& oid)
{
    CGameObject* pObject = NULL;
    unsigned char nResult = GetGameObject(oid, &pObject);
    if (nResult != CObjectStorage::RC_SUCCESS)
    {
        return nResult;
    }

    pObject->Deactivate(FALSE);
    pObject->m_oidSelf.SetDeleted(TRUE);
    return CObjectStorage::RC_SUCCESS;
}

// PC 0x00461090
CGameObject* CObjectStorageLists::GetFirst(unsigned long& nIterator)
{
    nIterator = 0;
    return GetNext(nIterator);
}

// PC 0x0045FAF0
CGameObject* CObjectStorageLists::GetNext(unsigned long& nIterator)
{
    CGameObject* pObject = NULL;
    while (nIterator < m_nStaticList + m_nDynamicList && m_pObjects[nIterator])
    {
        if (!(m_pObjects[nIterator]->GetId().m_nId & CObjectId::MASK_DELETED))
        {
            pObject = m_pObjects[nIterator++];
            break;
        }
        nIterator++;
    }
    return pObject;
}

// Dead code: not in the PC executable
CGameObject* CObjectStorageLists::GetLast(unsigned long& nIterator)
{
    nIterator = m_nStaticList + m_nDynamicList - 1;
    return GetPrev(nIterator);
}

// Dead code: not in the PC executable
CGameObject* CObjectStorageLists::GetPrev(unsigned long& nIterator)
{
    CGameObject* pObject = NULL;
    while ((int)nIterator >= 0 && m_pObjects[nIterator])
    {
        if (!(m_pObjects[nIterator]->GetId().m_nId & CObjectId::MASK_DELETED))
        {
            pObject = m_pObjects[nIterator--];
            break;
        }
        nIterator--;
    }
    return pObject;
}

// PC 0x0045FB40
CGameObject* CObjectStorageLists::GetElementAt(unsigned long nIndex)
{
    CGameObject* pObject = NULL;
    if (nIndex >= m_nStaticList + m_nDynamicList)
    {
        return pObject;
    }
    if (m_pObjects[nIndex] && !(m_pObjects[nIndex]->GetId().m_nId & CObjectId::MASK_DELETED))
    {
        pObject = m_pObjects[nIndex];
    }
    return pObject;
}

// PC 0x0045FB70
CObjectStorage::CObjectStorage()
{
    m_nNumAreas = 0;
}

// PC 0x0045FCB0
void CObjectStorage::Clean()
{
    for (unsigned int nArea = 0; nArea < m_nNumAreas; nArea++)
    {
        m_lCreatures.Clean();
        m_lTriggers.Clean();
        m_lPlaceables.Clean();
        m_lWaypoints.Clean();
        m_lSoundObjects.Clean();
        m_lCrowdObjects.Clean();
        m_lProjectiles.Clean();
        m_lStores.Clean();
        m_lCameraWaypoints.Clean();
    }
    m_lAreas.Clean();
    m_lPlayerCreatures.Clean();
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004625C0
BOOL CObjectStorage::LoadAreaSave(CResGFF* pRes, const CExoString& sArea)
{
    CObjectId oidArea;
    CResStruct cTopLevelStruct;
    CResStruct cElementStruct;
    CResStruct cPlayerStruct;
    CResStruct cAreaStruct;
    CResList cAreaList;
    CResRef cResRef;
    CExoString sTag;
    CExoString sPendingArea;
    CExoString sPendingWaypoint;
    CExoString sPendingAreaFrom;

    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        Clean();
    }
    if (!pRes->GetTopLevelStruct(&cTopLevelStruct))
    {
        return FALSE;
    }
    if (!pRes->GetStructFromStruct(&cPlayerStruct, &cTopLevelStruct, "PlayerCreature"))
    {
        return FALSE;
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType == CAMPAIGN_LOAD_JADEMASTER)
    {
        m_lPlayerCreatures.Init(0, OBJECT_TYPE_PLAYERCREATURE, 1, 0);
        if (!m_lPlayerCreatures.GetGameObject(0, TRUE)->AsCPlayerCreature()->Load(pRes, &cPlayerStruct))
        {
            return FALSE;
        }
        m_lPlayerCreatures.GetGameObject(0, TRUE)->CreateStaticCResObject();
        return TRUE;
    }

    BOOL bSuccess = FALSE;
    unsigned int nArea;
    sPendingArea = pRes->ReadFieldCExoString(&cPlayerStruct, "PendingArea", bSuccess, "");
    if (bSuccess)
    {
        sPendingWaypoint = pRes->ReadFieldCExoString(&cPlayerStruct, "PendingWP", bSuccess, "");
        nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag(sPendingArea);
        sPendingAreaFrom = pRes->ReadFieldCExoString(&cPlayerStruct, "PendingAreaFrom", bSuccess, "");
    }
    else
    {
        nArea = pRes->ReadFieldDWORD(&cPlayerStruct, "CurrentArea", bSuccess, 0);
        if (Kiosk || CoverMount)
        {
            nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag("jdk_03");
        }
    }

    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        m_lPlayerCreatures.Init(0, OBJECT_TYPE_PLAYERCREATURE, 1, 0);
    }
    m_lAreas.Init(0, OBJECT_TYPE_AREA, 1, 0);
    m_nNumAreas = 1;

    if (!pRes->GetList(&cAreaList, &cTopLevelStruct, "AreaList"))
    {
        return FALSE;
    }
    if (!pRes->GetListElement(&cElementStruct, &cAreaList, nArea))
    {
        return FALSE;
    }
    cResRef = pRes->ReadFieldCResRef(&cElementStruct, "ResRef", bSuccess, "");
    sTag = pRes->ReadFieldCExoString(&cElementStruct, "Tag", bSuccess, "");

    CResGFF* pGFF;
    BOOL bNewArea = FALSE;
    if (sArea != "")
    {
        // The state the area was left in, when it was visited before
        CExoString sFileName;
        sFileName.Format("SCRATCH:\\%s\\%s.sav", CAMPAIGN_INPROGRESS, cResRef.GetResRefStr());
        sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, 0xFFFF, FALSE);
        pGFF = new CResGFF();
        int nResult = pGFF->GetFileData(sFileName.CStr());
        if (nResult != 0)
        {
            bNewArea = TRUE;
        }
        if (nResult == GFF_FILE_CORRUPT)
        {
            return FALSE;
        }
    }
    else
    {
        bNewArea = TRUE;
    }
    if (bNewArea)
    {
        pGFF = new CResGFF(RESTYPE_SAV, "SAV ", cResRef.GetResRefStr());
        if (!pGFF->m_bLoaded)
        {
            g_pExoBase->GetExoDebug()->Assert(__LINE__, __FILE__, (CExoString("Missing area resource ") + cResRef.GetResRefStr() + ".SAV").CStr());
        }
    }
    if (!pRes->GetTopLevelStruct(&cAreaStruct))
    {
        return FALSE;
    }

    oidArea.Set(nArea, OBJECT_TYPE_AREA, nArea, FALSE, TRUE, 1);
    CArea* pArea = (CArea*)GetGameObject(oidArea);
    if (!pArea)
    {
        return FALSE;
    }
    if (!pArea->Load(pGFF, &cAreaStruct, sTag))
    {
        return FALSE;
    }
    delete pGFF;
    pArea->SetResRef(cResRef);
    pArea->m_sTag = sTag;

    if (!m_lPlayerCreatures.GetGameObject(0, TRUE)->AsCPlayerCreature()->Load(pRes, &cPlayerStruct))
    {
        return FALSE;
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        m_lPlayerCreatures.GetGameObject(0, TRUE)->CreateStaticCResObject();
    }
    if (sPendingWaypoint != "")
    {
        CPlayerCreature* pPlayer = m_lPlayerCreatures.GetGameObject(0, TRUE)->AsCPlayerCreature();
        pPlayer->m_sMiniGameAreaTag = sPendingArea;
        m_lPlayerCreatures.GetGameObject(0, TRUE)->AsCPlayerCreature()->SetMiniGameWaypoint(sPendingWaypoint);
        m_lPlayerCreatures.GetGameObject(0, TRUE)->AsCPlayerCreature()->SetAreaFromTag(sPendingAreaFrom);
    }
    return TRUE;
}

// PC 0x0045FF40
BOOL CObjectStorage::SaveAreaSave(const CExoString& sDirectory, int nSaveType)
{
    CResStruct cTopLevelStruct;
    CExoString sFileName;

    if (nSaveType != AREASAVE_COMBAT_RETRY)
    {
        CArea* pActiveArea = g_pAppBase->GetCampaign()->GetActiveArea();
        sFileName.Format("%s%s", sDirectory.CStr(), pActiveArea->m_cResRef.GetResRefStr());
    }

    CResGFF* pGFF = new CResGFF();
    if (!pGFF->CreateGFFFile(&cTopLevelStruct, "SAV "))
    {
        delete pGFF;
        return FALSE;
    }

    if (!pGFF->GetTopLevelStruct(&cTopLevelStruct))
    {
        return FALSE;
    }

    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (!pArea)
    {
        delete pGFF;
        return FALSE;
    }

    if (!pArea->Save(pGFF, &cTopLevelStruct))
    {
        delete pGFF;
        return FALSE;
    }

    if (nSaveType == AREASAVE_COMBAT_RETRY)
    {
        CCombatRetryData* pRetryData = g_pAppBase->GetCampaign()->m_pCombatRetryData;
        if (!pRetryData || !pGFF->WriteGFFToPointer(&pRetryData->m_pAreaData, pRetryData->m_nAreaDataSize))
        {
            delete pGFF;
            return FALSE;
        }
    }
    else if (!pGFF->WriteGFFFile(sFileName, RESTYPE_SAV))
    {
        delete pGFF;
        return FALSE;
    }

    delete pGFF;
    return TRUE;
}

// PC 0x00461950
CGameObject* CObjectStorage::GetGameObject(const CObjectId& oid)
{
    CGameObject* pObject;
    unsigned char nResult = GetGameObject(oid, &pObject);
    if (nResult == RC_SUCCESS)
    {
        return pObject;
    }
    return NULL;
}

// PC 0x004601B0
CGameObject* CObjectStorage::GetGameObject(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex, BOOL bPersistant)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetGameObject(nIndex, bPersistant);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetGameObject(nIndex, bPersistant);
    }
    return NULL;
}

// PC 0x004610B0
unsigned char CObjectStorage::GetGameObject(const CObjectId& oid, CGameObject** ppObject)
{
    switch (oid.GetObjectType())
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetGameObject(oid, ppObject);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetGameObject(oid, ppObject);
    }
    return RC_UNKNOWNTYPE;
}

// PC 0x00460300
CGameObject* CObjectStorage::GetTotalGameObject(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetTotalGameObject(nIndex);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetTotalGameObject(nIndex);
    }
    return NULL;
}

// PC 0x004611B0
CCreature* CObjectStorage::GetCreature(const CObjectId& oid)
{
    CCreature* pCreature = NULL;
    CGameObject* pObject = NULL;
    if (GetGameObject(oid, &pObject) == RC_SUCCESS && pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pCreature = pObject->AsCCreature();
    }
    return pCreature;
}

// Dead code: not in the PC executable
CProjectile* CObjectStorage::GetProjectile(const CObjectId& oid)
{
    CProjectile* pProjectile = NULL;
    CGameObject* pObject = NULL;
    if (GetGameObject(oid, &pObject) == RC_SUCCESS && pObject != NULL && pObject->AsCProjectile() != NULL)
    {
        pProjectile = pObject->AsCProjectile();
    }
    return pProjectile;
}

// PC 0x00461200
CGameObject* CObjectStorage::GetFirst(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetFirst(nIterator);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetFirst(nIterator);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetFirst(nIterator);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetFirst(nIterator);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetFirst(nIterator);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetFirst(nIterator);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetFirst(nIterator);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetFirst(nIterator);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetFirst(nIterator);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetFirst(nIterator);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetFirst(nIterator);
    }
    return NULL;
}

// PC 0x00460410
CGameObject* CObjectStorage::GetNext(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetNext(nIterator);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetNext(nIterator);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetNext(nIterator);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetNext(nIterator);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetNext(nIterator);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetNext(nIterator);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetNext(nIterator);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetNext(nIterator);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetNext(nIterator);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetNext(nIterator);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetNext(nIterator);
    }
    return NULL;
}

// Dead code: not in the PC executable
CGameObject* CObjectStorage::GetLast(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetLast(nIterator);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetLast(nIterator);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetLast(nIterator);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetLast(nIterator);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetLast(nIterator);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetLast(nIterator);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetLast(nIterator);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetLast(nIterator);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetLast(nIterator);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetLast(nIterator);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetLast(nIterator);
    }
    return NULL;
}

// Dead code: not in the PC executable
CGameObject* CObjectStorage::GetPrev(unsigned long nArea, unsigned long nObjectType, unsigned long& nIterator)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetPrev(nIterator);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetPrev(nIterator);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetPrev(nIterator);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetPrev(nIterator);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetPrev(nIterator);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetPrev(nIterator);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetPrev(nIterator);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetPrev(nIterator);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetPrev(nIterator);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetPrev(nIterator);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetPrev(nIterator);
    }
    return NULL;
}

// PC 0x00460520
CGameObject* CObjectStorage::GetElementAt(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetElementAt(nIndex);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetElementAt(nIndex);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetElementAt(nIndex);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetElementAt(nIndex);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetElementAt(nIndex);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetElementAt(nIndex);
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetElementAt(nIndex);
    case OBJECT_TYPE_AREA:
        return m_lAreas.GetElementAt(nIndex);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetElementAt(nIndex);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetElementAt(nIndex);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetElementAt(nIndex);
    }
    return NULL;
}

// PC 0x00461360
CGameObject* CObjectStorage::GetObjectByTag(char* sTag, unsigned long nArea, unsigned long nObjectType)
{
    if (nArea == 0xFFFFFFFF)
    {
        nArea = g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex();
    }
    CGameObject* pObject;
    if (nObjectType != 0xFFFFFFFF)
    {
        BOOL bFound = FALSE;
        unsigned long nIterator;
        pObject = GetFirst(nArea, nObjectType, nIterator);
        while (pObject && !bFound)
        {
            if (strncmp(pObject->m_sTag.CStr(), sTag, strlen(sTag)) == 0)
            {
                bFound = TRUE;
            }
            else
            {
                pObject = GetNext(nArea, nObjectType, nIterator);
            }
        }
    }
    else
    {
        pObject = NULL;
    }
    return pObject;
}

// PC 0x00461440
CArtPlaceable* CObjectStorage::GetPlaceableByUniqueId(unsigned long nUniqueId)
{
    CArtPlaceable* pPlaceable = NULL;
    bool bFound = false;
    unsigned long nIterator;
    CGameObject* pObject = m_lPlaceables.GetFirst(nIterator);
    while (pObject && !bFound)
    {
        pPlaceable = pObject->AsCArtPlaceable();
        bFound = pPlaceable->m_nUniqueId == nUniqueId;
        pObject = m_lPlaceables.GetNext(nIterator);
    }
    if (!bFound)
    {
        return NULL;
    }
    return pPlaceable;
    return NULL;
}

// PC 0x00460630
unsigned int CObjectStorage::GetListSize(unsigned long nArea, unsigned long nObjectType, BOOL bPersistant)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return bPersistant ? m_lCreatures.m_nStaticList : m_lCreatures.m_nDynamicList;
    case OBJECT_TYPE_TRIGGER:
        return bPersistant ? m_lTriggers.m_nStaticList : m_lTriggers.m_nDynamicList;
    case OBJECT_TYPE_PLACEABLE:
        return bPersistant ? m_lPlaceables.m_nStaticList : m_lPlaceables.m_nDynamicList;
    case OBJECT_TYPE_WAYPOINT:
        return bPersistant ? m_lWaypoints.m_nStaticList : m_lWaypoints.m_nDynamicList;
    case OBJECT_TYPE_SOUND:
        return bPersistant ? m_lSoundObjects.m_nStaticList : m_lSoundObjects.m_nDynamicList;
    case OBJECT_TYPE_CROWD:
        return bPersistant ? m_lCrowdObjects.m_nStaticList : m_lCrowdObjects.m_nDynamicList;
    case OBJECT_TYPE_PLAYERCREATURE:
        return bPersistant ? m_lPlayerCreatures.m_nStaticList : m_lPlayerCreatures.m_nDynamicList;
    case OBJECT_TYPE_AREA:
        return bPersistant ? m_lAreas.m_nStaticList : m_lAreas.m_nDynamicList;
    case OBJECT_TYPE_PROJECTILE:
        return bPersistant ? m_lProjectiles.m_nStaticList : m_lProjectiles.m_nDynamicList;
    case OBJECT_TYPE_STORE:
        return bPersistant ? m_lStores.m_nStaticList : m_lStores.m_nDynamicList;
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return bPersistant ? m_lCameraWaypoints.m_nStaticList : m_lCameraWaypoints.m_nDynamicList;
    }
    return 0;
}

// PC 0x00460780
unsigned int CObjectStorage::GetTotalListSize(unsigned long nArea, unsigned long nObjectType)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.m_nStaticList + m_lCreatures.m_nDynamicList;
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.m_nStaticList + m_lTriggers.m_nDynamicList;
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.m_nStaticList + m_lPlaceables.m_nDynamicList;
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.m_nStaticList + m_lWaypoints.m_nDynamicList;
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.m_nStaticList + m_lSoundObjects.m_nDynamicList;
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.m_nStaticList + m_lCrowdObjects.m_nDynamicList;
    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.m_nStaticList + m_lPlayerCreatures.m_nDynamicList;
    case OBJECT_TYPE_AREA:
        return m_lAreas.m_nStaticList + m_lAreas.m_nDynamicList;
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.m_nStaticList + m_lProjectiles.m_nDynamicList;
    case OBJECT_TYPE_STORE:
        return m_lStores.m_nStaticList + m_lStores.m_nDynamicList;
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.m_nStaticList + m_lCameraWaypoints.m_nDynamicList;
    }
    return 0;
}

// PC 0x00460860
void CObjectStorage::Update(unsigned long nArea)
{
    m_lPlayerCreatures.Update();
    m_lTriggers.Update();
    m_lCreatures.Update();
    m_lPlaceables.Update();
    m_lWaypoints.Update();
    m_lSoundObjects.Update();
    m_lCrowdObjects.Update();
    m_lProjectiles.Update();
    m_lStores.Update();
}

// PC 0x004608C0
void CObjectStorage::CalculateRoom(unsigned long nArea)
{
    m_lPlayerCreatures.CalculateRoom();
    m_lCreatures.CalculateRoom();
    m_lTriggers.CalculateRoom();
    m_lPlaceables.CalculateRoom();
    m_lWaypoints.CalculateRoom();
    m_lSoundObjects.CalculateRoom();
    m_lCrowdObjects.CalculateRoom();
    m_lProjectiles.CalculateRoom();
    m_lStores.CalculateRoom();
}

// PC 0x004614B0
CObjectId CObjectStorage::GetNearest(unsigned long nArea, const Vector& vPosition, unsigned long nObjectType, float fRange, unsigned char nNth)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetNearest(vPosition, fRange, nNth, FALSE);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetNearest(vPosition, fRange, nNth, FALSE);
    }
    return CObjectId::INVALID_OID;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00461970
CObjectId CObjectStorage::GetNearestSelectable(unsigned long nObjectType, const Vector& vPosition, float fRange, int& nCurrent, float fHeight, CObjectId oidExclude, BOOL bPrevious)
{
    Vector vObject;
    Vector vTemp;
    CObjectId aCreatures[MAX_SELECTABLE_OBJECTS];
    CObjectId aPlaceables[MAX_SELECTABLE_OBJECTS];
    CArea* pArea = g_pAppBase->GetCampaign() ? g_pAppBase->GetCampaign()->GetActiveArea() : NULL;
    int nCreatures = 0;
    int nPlaceables = 0;
    Vector vCenter = vPosition;
    vCenter.m_fZ += fHeight;
    float aCreatureDistances[MAX_SELECTABLE_OBJECTS + 1];
    float aPlaceableDistances[MAX_SELECTABLE_OBJECTS + 1];
    CObjectId aNearest[OBJECTSTORAGE_MAX_NEAREST];
    m_lCreatures.GetNearestList(vCenter, fRange, aNearest, OBJECTSTORAGE_MAX_NEAREST, TRUE);
    CObjectId oid;
    int i;
    for (i = 0; i < MAX_SELECTABLE_OBJECTS; i++)
    {
        if (i <= OBJECTSTORAGE_MAX_NEAREST - 1)
        {
            CGameObject* pObject;
            oid = aNearest[i];
            if (oid != CObjectId::INVALID_OID && GetGameObject(oid, &pObject) == RC_SUCCESS && pObject && pObject->GetPositional() && !(pObject->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNSELECTABLE)) && ((CCreature*)pObject)->m_nCombatState == 0)
            {
                vObject = pObject->AsCCreature()->GetPosition();
                vObject.m_fZ += fHeight;
                vTemp = vObject - vCenter;
                aCreatures[nCreatures] = oid;
                aCreatureDistances[nCreatures] = vTemp * vTemp;
                nCreatures++;
            }
        }
    }
    aCreatureDistances[nCreatures] = FLT_MAX;

    m_lPlaceables.GetNearestList(vCenter, fRange, aNearest, OBJECTSTORAGE_MAX_NEAREST, TRUE);
    i = 0;
    while (i < MAX_SELECTABLE_OBJECTS)
    {
        if (i <= OBJECTSTORAGE_MAX_NEAREST - 1)
        {
            CGameObject* pObject;
            oid = aNearest[i];
            if (aNearest[i] != CObjectId::INVALID_OID && GetGameObject(oid, &pObject) == RC_SUCCESS && pObject && pObject->GetPositional() && !(pObject->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_UNSELECTABLE)))
            {
                Vector vPlaceable;
                CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
                CWalkToPoint* pWalkToPoint = pPlaceable->m_pWalkToPoint;
                if (pWalkToPoint)
                {
                    vPlaceable = pWalkToPoint->GetWorldPosition(pObject->GetPosition(), pObject->AsCArtPlaceable()->GetAuroraOrientation());
                }
                else
                {
                    vPlaceable = pObject->GetPosition();
                }
                vTemp = vPlaceable - vCenter;
                aPlaceables[nPlaceables] = oid;
                aPlaceableDistances[nPlaceables] = vTemp * vTemp;
                nPlaceables++;
            }
        }
        i++;
    }
    aPlaceableDistances[nPlaceables] = FLT_MAX;

    Vector vFacing = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vOrientation;
    vFacing.m_fZ = 0.0f;
    vFacing.Normalize();
    float fFacing = atan2f(vFacing.m_fY, vFacing.m_fX);

    // Merge the two lists by distance and note the angle to each object
    COIdAngle aAngles[MAX_SELECTABLE_OBJECTS];
    int nTotal = 0;
    int nCreature = 0;
    int nPlaceable = 0;
    while (nTotal < MAX_SELECTABLE_OBJECTS)
    {
        float fDistance;
        if (nCreature < nCreatures && aCreatureDistances[nCreature] <= aPlaceableDistances[nPlaceable])
        {
            aAngles[nTotal].m_oid = aCreatures[nCreature];
            fDistance = aCreatureDistances[nCreature];
            nCreature++;
        }
        else if (nPlaceable < nPlaceables)
        {
            aAngles[nTotal].m_oid = aPlaceables[nPlaceable];
            fDistance = aPlaceableDistances[nPlaceable];
            nPlaceable++;
        }
        else
        {
            break;
        }

        CGameObject* pObject = GetGameObject(aAngles[nTotal].m_oid);
        EXOASSERT(pObject);
        if (pObject->AsCArtPlaceable())
        {
            CWalkToPoint* pWalkToPoint = pObject->AsCArtPlaceable()->m_pWalkToPoint;
            if (pWalkToPoint)
            {
                Gob* pModel = pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
                vTemp = pWalkToPoint->GetWorldPosition(pObject->GetPosition(), pModel->GetOrientation());
            }
            else
            {
                vTemp = pObject->GetPosition();
            }
        }
        else
        {
            vTemp = pObject->GetPosition();
        }
        Vector vDelta;
        vDelta = vTemp - vCenter;
        aAngles[nTotal].m_fAngle = fFacing - atan2f(vDelta.m_fY, vDelta.m_fX);
        aAngles[nTotal].m_fDistance = sqrtf(fDistance);
        nTotal++;
    }
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    qsort(aAngles, nTotal, sizeof(COIdAngle), COIdAngle::Compare);

    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    // The object closest to the facing is where the count starts
    float fBest = 10000000.0f;
    int nBest = 0;
    for (i = 0; nTotal > i; i++)
    {
        float fScore = fabsf(aAngles[i].m_fAngle);
        if (aAngles[i].m_fDistance >= SELECTABLE_NEAR_RANGE)
        {
            fScore = (fScore + SELECTABLE_ANGLE_BIAS) * aAngles[i].m_fDistance;
        }
        else
        {
            fScore *= SELECTABLE_NEAR_RANGE;
        }
        if (fScore < fBest)
        {
            fBest = fScore;
            nBest = i;
        }
    }
    if (nTotal == 0)
    {
        nCurrent = 0;
        return CObjectId();
    }
    else
    {
        int nIndex = (nCurrent + nBest) % nTotal;
        if (nIndex < 0)
        {
            nIndex += nTotal;
        }
        CWalkHitInfo cHitInfo;
        cHitInfo.m_bIgnoreHeight = TRUE;
        cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_NOT_DRIVABLE;
        int nStart = nIndex;
        int nFound = -1;
        do
        {
            CGameObject* pObject = GetGameObject(aAngles[nIndex].m_oid);
            EXOASSERT(pObject);
            BOOL bClear;
            if (pObject->AsCCreature())
            {
                cHitInfo.Clear();
                cHitInfo.m_bIgnoreHeight = FALSE;
                cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_LINE_OF_SIGHT;
                vObject = pObject->AsCCreature()->GetPosition();
                vObject.m_fZ += fHeight;
                bClear = pArea->TestDirectLine(vCenter, vObject,
                    0.1f, 2.0f,
                    &cHitInfo, oidExclude, TRUE) == TRUE;
            }
            else
            {
                EXOASSERT(pObject->AsCArtPlaceable());
                cHitInfo.Clear();
                cHitInfo.m_bIgnoreHeight = TRUE;
                cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_NOT_DRIVABLE;
                Vector vPlaceable;
                CWalkToPoint* pWalkToPoint = pObject->AsCArtPlaceable()->m_pWalkToPoint;
                if (pWalkToPoint)
                {
                    vPlaceable = pWalkToPoint->GetWorldPosition(pObject->GetPosition(), pObject->AsCArtPlaceable()->GetAuroraOrientation());
                }
                else
                {
                    vPlaceable = pObject->GetPosition();
                }
                bClear = pArea->TestDirectLine(vCenter, vPlaceable, 0.1f, 2.0f, &cHitInfo, pObject->m_oidSelf, FALSE) == TRUE;
            }
            if (bClear)
            {
                nFound = nIndex;
                break;
            }
            if (bPrevious)
            {
                nIndex--;
                if (nIndex == -1)
                {
                    nIndex = nTotal - 1;
                }
            }
            else
            {
                nIndex++;
                if (nIndex == nTotal)
                {
                    nIndex = 0;
                }
            }
        }
        while (nIndex != nStart);

        if (nFound >= 0)
        {
            nCurrent = nFound - nBest;
            if (nCurrent < 0)
            {
                nCurrent += nTotal;
            }
            return aAngles[nFound].m_oid;
        }
        nCurrent = 0;
    }
    return CObjectId();
}

// PC 0x00460920
int CObjectStorage::GetAllInRange(unsigned long nArea, const Vector& vPosition, unsigned long nObjectType, float fRange, CObjectId** ppList, BOOL bUpdateable, BOOL bFlat)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);    case OBJECT_TYPE_PLAYERCREATURE:
        return m_lPlayerCreatures.GetAllInRange(vPosition, fRange, ppList, bUpdateable, bFlat);

    }
    return 0;
}

int CObjectStorage::GetAllInArc(unsigned long nArea, const Vector& vPosition, const Vector& vDirection, unsigned long nObjectType, float fRange, float fArc, BOOL bRadians, CObjectId** ppList)
{
    fArc *= 0.5f;
    if (!bRadians)
    {
        fArc *= 0.5f;
        fArc *= DEG_TO_RAD;
    }
    float fCosArc = (float)cos(fArc);

    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_STORE:
        return m_lStores.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetAllInArc(vPosition, vDirection, fRange, fCosArc, ppList);
    }
    return 0;
}

// PC 0x00460AF0
void CObjectStorage::InitStorageList(unsigned long nArea, unsigned long nObjectType, unsigned long nStaticListSize, unsigned long nDynamicListSize)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        m_lCreatures.Init(nArea, nObjectType, nStaticListSize, 13);
        break;
    case OBJECT_TYPE_TRIGGER:
        m_lTriggers.Init(nArea, nObjectType, nStaticListSize, nDynamicListSize);
        break;
    case OBJECT_TYPE_SOUND:
        m_lSoundObjects.Init(nArea, nObjectType, nStaticListSize, nDynamicListSize);
        break;
    case OBJECT_TYPE_CROWD:
        m_lCrowdObjects.Init(nArea, nObjectType, nStaticListSize, nDynamicListSize);
        break;
    case OBJECT_TYPE_PLACEABLE:
        m_lPlaceables.Init(nArea, nObjectType, nStaticListSize, nDynamicListSize);
        break;
    case OBJECT_TYPE_WAYPOINT:
        m_lWaypoints.Init(nArea, nObjectType, nStaticListSize, nDynamicListSize);
        break;
    case OBJECT_TYPE_PROJECTILE:
        m_lProjectiles.Init(nArea, nObjectType, nStaticListSize, 48);
        break;
    case OBJECT_TYPE_STORE:
        m_lStores.Init(nArea, nObjectType, nStaticListSize, 2);
        break;
    case OBJECT_TYPE_CAMERAWAYPOINT:
        m_lCameraWaypoints.Init(nArea, nObjectType, nStaticListSize, nDynamicListSize);
        break;
    }
}

// PC 0x00460BE0
void CObjectStorage::DestroyStorageLists()
{
    m_lCreatures.Init(0, OBJECT_TYPE_CREATURE, 0, 0);
    m_lTriggers.Init(0, OBJECT_TYPE_TRIGGER, 0, 0);
    m_lPlaceables.Init(0, OBJECT_TYPE_PLACEABLE, 0, 0);
    m_lWaypoints.Init(0, OBJECT_TYPE_WAYPOINT, 0, 0);
    m_lSoundObjects.Init(0, OBJECT_TYPE_SOUND, 0, 0);
    m_lCrowdObjects.Init(0, OBJECT_TYPE_CROWD, 0, 0);
    m_lProjectiles.Init(0, OBJECT_TYPE_PROJECTILE, 0, 0);
    m_lStores.Init(0, OBJECT_TYPE_STORE, 0, 0);
    m_lCameraWaypoints.Init(0, OBJECT_TYPE_CAMERAWAYPOINT, 0, 0);
    m_lPlayerCreatures.Init(0, OBJECT_TYPE_PLAYERCREATURE, 0, 0);
    m_lAreas.Init(0, OBJECT_TYPE_AREA, 0, 0);
}

// PC 0x00461670
CGameObject* CObjectStorage::GetNextAvailGameObject(unsigned long nArea, unsigned long nObjectType)
{
    switch (nObjectType)
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.GetNextAvailGameObject();
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.GetNextAvailGameObject();
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.GetNextAvailGameObject();
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.GetNextAvailGameObject();
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.GetNextAvailGameObject();
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.GetNextAvailGameObject();
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.GetNextAvailGameObject();
    case OBJECT_TYPE_STORE:
        return m_lStores.GetNextAvailGameObject();
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.GetNextAvailGameObject();
    }
    return NULL;
}

// PC 0x00461740
unsigned char CObjectStorage::DeleteGameObject(const CObjectId& oid)
{
    switch (oid.GetObjectType())
    {
    case OBJECT_TYPE_CREATURE:
        return m_lCreatures.DeleteGameObject(oid);
    case OBJECT_TYPE_TRIGGER:
        return m_lTriggers.DeleteGameObject(oid);
    case OBJECT_TYPE_SOUND:
        return m_lSoundObjects.DeleteGameObject(oid);
    case OBJECT_TYPE_CROWD:
        return m_lCrowdObjects.DeleteGameObject(oid);
    case OBJECT_TYPE_PLACEABLE:
        return m_lPlaceables.DeleteGameObject(oid);
    case OBJECT_TYPE_WAYPOINT:
        return m_lWaypoints.DeleteGameObject(oid);
    case OBJECT_TYPE_PROJECTILE:
        return m_lProjectiles.DeleteGameObject(oid);
    case OBJECT_TYPE_STORE:
        return m_lStores.DeleteGameObject(oid);
    case OBJECT_TYPE_CAMERAWAYPOINT:
        return m_lCameraWaypoints.DeleteGameObject(oid);
    }
    return RC_UNKNOWN;
}

// PC 0x00461830
CGameObject* CObjectStorage::CreateDynamicGameObject(CResRef cResRef, unsigned long nObjectType)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CGameObject* pObject = pCampaign->GetNextAvailGameObject(pCampaign->m_oidActiveArea.GetIndex(), nObjectType);
    if (!pObject)
    {
        return NULL;
    }
    if (nObjectType != OBJECT_TYPE_STORE)
    {
        pObject->SetResRef(cResRef);
        pObject->CreateStaticCResObject();
    }
    else if (cResRef != "")
    {
        pObject->SetResRef(cResRef);
        pObject->CreateStaticCResObject();
    }
    return pObject;
}

// PC 0x00461930
CProjectile* CObjectStorage::CreateDynamicProjectile()
{
    return (CProjectile*)g_pAppBase->GetCampaign()->m_lProjectiles.GetNextAvailGameObject();
}

