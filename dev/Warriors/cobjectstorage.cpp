///////////////////////////////////////////////////////////////////////////////
//  cobjectstorage.cpp
//
//  The game objects of the campaign, one list per object type.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include <stdlib.h>
#include <math.h>
#include "cobjectstorage.h"
#include "cgameobject.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "ctrigger.h"
#include "carea.h"
#include "cprojectile.h"
#include "artplaceable.h"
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

// PC 0x0045EBB0
int COIdAngle::Compare(const void* pFirst, const void* pSecond)
{
    if (((COIdAngle*)pFirst)->m_fAngle < ((COIdAngle*)pSecond)->m_fAngle)
    {
        return -1;
    }
    return 1;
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

void CObjectStorageLists::Clean()
{
    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        m_pObjects[nObject]->Clean();
        m_pnUseStamp[nObject] = 0;
    }
}

// PC 0x0045EC30
void CObjectStorageLists::Init(unsigned int nArea, unsigned int nObjectType, unsigned int nStaticListSize, unsigned int nDynamicListSize)
{
    if (nDynamicListSize == USE_DEFAULT_DYNAMIC_LIST_SIZE)
    {
        nDynamicListSize = MINIMUM_DYNAMIC_LIST_SIZE;
    }

    unsigned int nListSize = nStaticListSize + nDynamicListSize;
    if (nListSize != m_nStaticList + m_nDynamicList)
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

            for (unsigned int nObject = 0; nObject < nListSize; nObject++)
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

    unsigned int nObject;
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
        oid.SetDeleted(TRUE);
        oid.SetPersistant(FALSE);
        oid.SetWrap(1);
        oid.SetIndex(nObject - m_nStaticList);
        m_pObjects[nObject]->SetId(oid);
    }
}

// PC 0x0045F1B0
CGameObject* CObjectStorageLists::GetGameObject(unsigned int nIndex, BOOL bPersistant)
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
CGameObject* CObjectStorageLists::GetTotalGameObject(unsigned int nIndex)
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

// PC 0x0045F290
void CObjectStorageLists::GetNearestList(const Vector& vPosition, float fRange, CObjectId* pList, int nMax, int bSelectable)
{
    float afDistance[OBJECTSTORAGE_MAX_NEAREST];
    float fX;
    float fY;
    float fZ;

    if (nMax > OBJECTSTORAGE_MAX_NEAREST)
    {
        nMax = OBJECTSTORAGE_MAX_NEAREST;
    }

    int nEntry;
    BOOL bWalkTo = FALSE;
    float fRadius = 0.0f;

    if (nMax > 0)
    {
        float fMaxDistance = fRange * fRange + 1.0f;
        for (nEntry = 0; nEntry < nMax; nEntry++)
        {
            afDistance[nEntry] = fMaxDistance;
        }
        for (nEntry = 0; nEntry < nMax; nEntry++)
        {
            pList[nEntry] = CObjectId::INVALID_ID;
        }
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
                if (pObject->AsCCreature()->GetStatus(STATUS_STUNNED) || pObject->AsCCreature()->GetStatus(STATUS_KNOCKED_DOWN))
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
                Quaternion qOrientation = pObject->AsCArtPlaceable()->m_cAnimBase.GetModel(255)->GetOrientation();
                Vector vWalkTo = pWalkTo->GetWorldPosition(pObject->GetPosition(), qOrientation);
                fX = vWalkTo.m_fX;
                fY = vWalkTo.m_fY;
                fZ = vWalkTo.m_fZ;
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
                fX = pObject->GetPosition().m_fX;
                fY = pObject->GetPosition().m_fY;
                fZ = pObject->GetPosition().m_fZ;
            }
        }
        else if (pObject->AsCCreature())
        {
            fX = pObject->GetPosition().m_fX;
            fY = pObject->GetPosition().m_fY;
            fZ = pObject->GetPosition().m_fZ;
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
            fX = pObject->GetPosition().m_fX;
            fY = pObject->GetPosition().m_fY;
            fZ = pObject->GetPosition().m_fZ;
        }

        float fDistance = (vPosition.m_fZ - fZ) * (vPosition.m_fZ - fZ) +
                          (vPosition.m_fX - fX) * (vPosition.m_fX - fX) +
                          (vPosition.m_fY - fY) * (vPosition.m_fY - fY);
        if (fRadius > 0.0f)
        {
            fDistance = (float)sqrt(fDistance) - fRadius;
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
            pObject->AsCArtPlaceable()->m_bInUseRange = fDistance < 225.0f;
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
int CObjectStorageLists::GetAllInRange(const Vector& vPosition, float fRange, CObjectId** ppList, int bUpdateable, int bFlat)
{
    float fRangeSquared = fRange * fRange;
    int nCount = 0;

    if (!ppList)
    {
        return 0;
    }

    *ppList = m_pObjectIdList;

    for (unsigned int nObject = 0; nObject < m_nStaticList + m_nDynamicList; nObject++)
    {
        CGameObject* pObject = m_pObjects[nObject];
        if ((pObject->GetId().m_nId & CObjectId::MASK_DELETED) || (bUpdateable && !pObject->IsActive()))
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

// PC 0x0045FAF0
CGameObject* CObjectStorageLists::GetNext(unsigned int& nIterator)
{
    for (; nIterator < m_nStaticList + m_nDynamicList; nIterator++)
    {
        if (!m_pObjects[nIterator])
        {
            break;
        }
        if (!(m_pObjects[nIterator]->GetId().m_nId & CObjectId::MASK_DELETED))
        {
            return m_pObjects[nIterator++];
        }
    }
    return NULL;
}

// PC 0x0045FB40
CGameObject* CObjectStorageLists::GetElementAt(unsigned int nIndex)
{
    CGameObject* pObject = NULL;
    if (nIndex < m_nStaticList + m_nDynamicList)
    {
        if (m_pObjects[nIndex] && !(m_pObjects[nIndex]->GetId().m_nId & CObjectId::MASK_DELETED))
        {
            pObject = m_pObjects[nIndex];
        }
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

// PC 0x0045FF40
BOOL CObjectStorage::SaveAreaSave(const CExoString& sDirectory, int nSaveType)
{
    CResStruct cTopLevelStruct;
    CExoString sFileName;

    if (nSaveType != AREASAVE_COMBAT_RETRY)
    {
        sFileName.Format("%s%s", sDirectory.CStr(), g_pAppBase->GetCampaign()->GetActiveArea()->m_cResRef.GetResRefStr());
    }

    CResGFF* pGFF = new CResGFF();
    if (!pGFF->CreateGFFFile(&cTopLevelStruct, CExoString("SAV ")))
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

// PC 0x004601B0
CGameObject* CObjectStorage::GetGameObject(unsigned int nArea, unsigned int nObjectType, unsigned int nIndex, BOOL bPersistant)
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

// PC 0x00460300
CGameObject* CObjectStorage::GetTotalGameObject(unsigned int nArea, unsigned int nObjectType, unsigned int nIndex)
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

// PC 0x00460410
CGameObject* CObjectStorage::GetNext(unsigned int nArea, unsigned int nObjectType, unsigned int& nIterator)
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

// PC 0x00460520
CGameObject* CObjectStorage::GetElementAt(unsigned int nArea, unsigned int nObjectType, unsigned int nIndex)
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

// PC 0x00460630
unsigned int CObjectStorage::GetListSize(unsigned int nArea, unsigned int nObjectType, BOOL bPersistant)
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
unsigned int CObjectStorage::GetTotalListSize(unsigned int nArea, unsigned int nObjectType)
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
void CObjectStorage::Update(unsigned int nArea)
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
void CObjectStorage::CalculateRoom(unsigned int nArea)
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

// PC 0x00460920
int CObjectStorage::GetAllInRange(unsigned int nArea, const Vector& vPosition, unsigned int nObjectType, float fRange, CObjectId** ppList, int bUpdateable, int bFlat)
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

// PC 0x00460AF0
void CObjectStorage::InitStorageList(unsigned int nArea, unsigned int nObjectType, unsigned int nStaticListSize, unsigned int nDynamicListSize)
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

// PC 0x00460CB0
unsigned char CObjectStorageLists::GetGameObject(const CObjectId& oid, CGameObject** ppObject)
{
    unsigned int nIndex = oid.GetIndex();
    if (oid.GetObjectType() == OBJECT_TYPE_AREA)
    {
        nIndex = 0;
    }

    *ppObject = NULL;

    unsigned long nPersistant = oid.m_nId & CObjectId::MASK_PERSISTANT;
    if (!nPersistant)
    {
        nIndex += m_nStaticList;
    }

    if (nPersistant)
    {
        if (nIndex >= m_nStaticList)
        {
            return CObjectStorage::RC_BADSTATICINDEX;
        }
    }
    else if (nIndex >= m_nStaticList + m_nDynamicList)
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

// PC 0x00460D60
CObjectId CObjectStorageLists::GetNearest(const Vector& vPosition, float fRange, unsigned char nNth, int bSelectable)
{
    if (nNth > OBJECTSTORAGE_MAX_NEAREST - 1)
    {
        return CObjectId::INVALID_ID;
    }

    CObjectId aList[OBJECTSTORAGE_MAX_NEAREST];
    GetNearestList(vPosition, fRange, aList, OBJECTSTORAGE_MAX_NEAREST, bSelectable);
    return aList[nNth];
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
// PC 0x00460DF0
CGameObject* CObjectStorageLists::GetNextAvailGameObject()
{
    if (m_nDynamicList == 0)
    {
        EXOWARNING(FALSE, "m_nDynamicList size == 0 on a CObjectStorageList.  Returning NULL");
        return NULL;
    }

    unsigned int nListSize = m_nStaticList + m_nDynamicList;
    CObjectId oid;
    unsigned int nSlot;

    for (nSlot = m_nStaticList; nSlot < nListSize; nSlot++)
    {
        if (m_pObjects[nSlot]->GetId().m_nId & CObjectId::MASK_DELETED)
        {
            break;
        }
    }

    if (nSlot == nListSize)
    {
        unsigned int nOldest = m_pnUseStamp[m_nStaticList];
        nSlot = m_nStaticList;
        for (unsigned int nObject = m_nStaticList + 1; nObject < nListSize; nObject++)
        {
            if (m_pnUseStamp[nObject] < nOldest)
            {
                nOldest = m_pnUseStamp[nObject];
                nSlot = nObject;
            }
        }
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
            if (m_pnUseStamp[nObject] > nLowest)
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
    oid.SetDeleted(FALSE);
    oid.SetPersistant(FALSE);
    oid.SetIndex(nSlot - m_nStaticList);
    oid.SetWrap(pObject->GetId().GetWrap() + 1);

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
CGameObject* CObjectStorageLists::GetFirst(unsigned int& nIterator)
{
    nIterator = 0;
    return GetNext(nIterator);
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

// PC 0x004611B0
CCreature* CObjectStorage::GetCreature(const CObjectId& oid)
{
    CCreature* pCreature = NULL;
    CGameObject* pObject = NULL;
    if (GetGameObject(oid, &pObject) == RC_SUCCESS && pObject && pObject->AsCCreature())
    {
        return pObject->AsCCreature();
    }
    return pCreature;
}

// PC 0x00461200
CGameObject* CObjectStorage::GetFirst(unsigned int nArea, unsigned int nObjectType, unsigned int& nIterator)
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

// PC 0x00461360
CGameObject* CObjectStorage::GetObjectByTag(char* sTag, unsigned int nArea, unsigned int nObjectType)
{
    if (nArea == 0xFFFFFFFF)
    {
        nArea = g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex();
    }

    CGameObject* pObject = NULL;
    if (nObjectType != 0xFFFFFFFF)
    {
        BOOL bFound = FALSE;
        unsigned int nIterator;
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
    return pObject;
}

// PC 0x00461440
CArtPlaceable* CObjectStorage::GetPlaceableByUniqueId(unsigned int nUniqueId)
{
    CArtPlaceable* pPlaceable = NULL;
    bool bFound = false;
    unsigned int nIterator;
    CGameObject* pObject = m_lPlaceables.GetFirst(nIterator);
    while (pObject && !bFound)
    {
        pPlaceable = pObject->AsCArtPlaceable();
        bFound = pPlaceable->m_nUniqueId == nUniqueId;
        pObject = m_lPlaceables.GetNext(nIterator);
    }

    if (bFound)
    {
        return pPlaceable;
    }
    return NULL;
}

// PC 0x004614B0
CObjectId CObjectStorage::GetNearest(unsigned int nArea, const Vector& vPosition, unsigned int nObjectType, float fRange, unsigned char nNth)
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

// PC 0x00461670
CGameObject* CObjectStorage::GetNextAvailGameObject(unsigned int nArea, unsigned int nObjectType)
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
CGameObject* CObjectStorage::CreateDynamicGameObject(CResRef cResRef, unsigned int nObjectType)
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

// PC 0x00461950
CGameObject* CObjectStorage::GetGameObject(const CObjectId& oid)
{
    CGameObject* pObject;
    if (GetGameObject(oid, &pObject) != RC_SUCCESS)
    {
        return NULL;
    }
    return pObject;
}

// TODO 0x00461970 CObjectStorage::GetNearestSelectable

// TODO 0x004625C0 CObjectStorage::LoadAreaSave
