///////////////////////////////////////////////////////////////////////////////
//  cgameobject.cpp
//
//  The base of every object of the game world.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cgameobject.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "croom.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "artplaceable.h"
#include "cscriptlocation.h"
#include "cstatuslist.h"
#include "worldtimer.h"
#include "resgff.h"
#include "cgameeffect.h"

// A room index below this one is a room that is not loaded: GAMEOBJECT_ROOM_UNLOADED - nRoom
#define GAMEOBJECT_ROOM_UNLOADED        -3

// The status a transformation ends with, and how long both statuses last
#define STATUS_TRANSFORM_ENDING         74
#define TRANSFORM_END_DURATION          2.0f
// The area in which no object has a room
#define AREA_TAG_CUTSCENE               "j00p_cutscene"
// What an action of a creature tells the queue
const int CCreature::ACTION_IN_PROGRESS = 1;
const int CCreature::ACTION_COMPLETE = 2;
const int CCreature::ACTION_FAILED = 3;
CExoLocString CGameObject::BLANKNAME;
Vector CGameObject::HILITE_RED(1.0f, 0.0f, 0.0f);
Vector CGameObject::HILITE_GREEN(0.0f, 1.0f, 0.0f);
Vector CGameObject::HILITE_BLUE(0.0f, 0.0f, 1.0f);
Vector CGameObject::HILITE_CYAN(0.0f, 1.0f, 1.0f);// PC 0x004D8030
CGameObject::CGameObject()
{
    m_aBitArray[0] = 0;
    m_sTag = "";
    m_oidLastAttacker.Invalidate();
    m_oidLastTarget.Invalidate();
    m_bClearingEffects = FALSE;
    m_pStaticCResObject = NULL;
    m_pnLastDamageAmount = NULL;
    m_nRoom = GAMEOBJECT_ROOM_UNKNOWN;
}

// PC 0x004D8DA0
CGameObject::~CGameObject()
{
    Clean();
}

// PC 0x004D8D00
void CGameObject::Clean()
{
    if (g_pAppBase && g_pAppBase->GetAIMaster())
    {
        g_pAppBase->GetAIMaster()->ClearAllEvents(m_oidSelf);
    }

    NoSeriously_ClearALLEffects();

    if (m_pnLastDamageAmount)
    {
        delete[] m_pnLastDamageAmount;
        m_pnLastDamageAmount = NULL;
    }

    DestroyStaticCResObject();
}

// PC 0x004D80D0
void CGameObject::Init()
{
    m_aBitArray[0] = 0;
    m_nRoom = GAMEOBJECT_ROOM_UNKNOWN;
    m_oidSelf.Invalidate();
    m_pStaticCResObject = NULL;
    SetBit(GAMEOBJECT_BIT_UNTARGETABLE);

    m_pnLastDamageAmount = new int[GAMEOBJECT_NUM_DAMAGE_TYPES];
    int i = 0;
    do
    {
        m_pnLastDamageAmount[i] = 0;
        i++;
    } while (i < GAMEOBJECT_NUM_DAMAGE_TYPES);
}

// PC 0x004D8120
void CGameObject::SetParents()
{
    CGameObject_Positional* pPositional = GetCGameObject_Positional();
    if (pPositional)
    {
        pPositional->m_pParent = this;
    }

    CGameObject_Inventory* pInventory = GetCGameObject_Inventory();
    if (pInventory)
    {
        pInventory->m_pParent = this;
    }

    CGameObject_AI* pAI = GetCGameObject_AI();
    if (pAI)
    {
        pAI->m_pParent = this;
    }

    CGameObject_Effects* pEffects = GetCGameObject_Effects();
    if (pEffects)
    {
        pEffects->m_pParent = this;
    }

    CGameObject_VisualEffects* pVisualEffects = GetCGameObject_VisualEffects();
    if (pVisualEffects)
    {
        pVisualEffects->m_pParent = this;
    }

    CGameObject_SoundSource* pSoundSource = GetCGameObject_SoundSource();
    if (pSoundSource)
    {
        pSoundSource->m_pParent = this;
    }
}

// PC 0x004D8180
CArea* CGameObject::GetArea()
{
    CObjectId oidArea = GetAreaId();
    CGameObject* pArea;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidArea, &pArea) == CObjectStorage::RC_SUCCESS)
    {
        return (CArea*)pArea;
    }
    return NULL;
}

// PC 0x004D81F0
void CGameObject::DefaultUpdate()
{
    unsigned long nCalendarDay = 0;
    unsigned long nTimeOfDay = 0;
    g_pAppBase->GetGameTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);

    if (GetCGameObject_Effects())
    {
        GetCGameObject_Effects()->UpdateEffectList(nCalendarDay, nTimeOfDay);
    }

    if (GetCGameObject_VisualEffects())
    {
        GetCGameObject_VisualEffects()->UpdateVisualEffectsList();
    }

    if (IsUpdateable())
    {
        DetermineRoom();
        if (GetPositional())
        {
            CGameObject_Positional* pPositional = GetCGameObject_Positional();
            pPositional->m_vLastPosition = pPositional->GetPosition();
        }
    }
}

// PC 0x004D82B0
void CGameObject::DetermineRoom()
{
    if (GetPositional() && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetActiveArea())
    {
        if (!equal(GetCGameObject_Positional()->GetPosition(), GetCGameObject_Positional()->GetLastPosition()) ||
            m_nRoom == GAMEOBJECT_ROOM_UNKNOWN || m_nRoom == GAMEOBJECT_ROOM_NONE)
        {
            m_nRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoomIndex(GetCGameObject_Positional()->GetPosition());
            if (m_nRoom >= 0)
            {
                CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(m_nRoom);
                if (!pRoom->IsLoaded() && !pRoom->IsLoading())
                {
                    m_nRoom = GAMEOBJECT_ROOM_UNLOADED - m_nRoom;
                }
            }
            else
            {
                m_nRoom = GAMEOBJECT_ROOM_NONE;
            }
        }
        else
        {
            int nRoom = m_nRoom;
            if (nRoom <= GAMEOBJECT_ROOM_UNLOADED)
            {
                nRoom = GAMEOBJECT_ROOM_UNLOADED - nRoom;
            }
            if (nRoom >= 0)
            {
                CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(nRoom);
                if (pRoom == NULL || pRoom->IsLoaded() || pRoom->IsLoading())
                {
                    m_nRoom = nRoom;
                }
                else
                {
                    m_nRoom = GAMEOBJECT_ROOM_UNLOADED - nRoom;
                }
            }
        }
    }
    else
    {
        m_nRoom = 0;
    }

    if (m_sTag == AREA_TAG_CUTSCENE)
    {
        m_nRoom = 0;
    }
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
// PC 0x004D8410
CScriptLocation CGameObject::GetScriptLocation()
{
    CScriptLocation cLocation;
    CGameObject_Positional* pPositional = GetCGameObject_Positional();
    EXOWARNING(pPositional, NULL);
    if (pPositional == NULL)
    {
        return cLocation;
    }

    cLocation.m_vPosition = pPositional->m_vPosition;
    cLocation.m_vOrientation = pPositional->GetOrientation();
    cLocation.m_oidArea = GetAreaId().GetId();
    return cLocation;
}

// PC 0x004D8540
BOOL CGameObject::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResRef cResRef;
    BOOL bSuccess;

    pRes->ReadFieldVOID(pStruct, m_aBitArray, sizeof(m_aBitArray), "BitArray", bSuccess, NULL);
    cResRef = pRes->ReadFieldCResRef(pStruct, "ResRef", bSuccess, "");
    SetResRef(cResRef);
    m_sTag = pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess, "");

    BOOL bActive = pRes->ReadFieldBYTE(pStruct, "Active", bSuccess, 0);
    if (bSuccess)
    {
        if (bActive)
        {
            SetBit(GAMEOBJECT_BIT_ACTIVE);
        }
        else
        {
            ClearBit(GAMEOBJECT_BIT_ACTIVE);
        }
    }

    BOOL bUntargetable;
    if (pRes->GetFieldType(pStruct, "Untargetable", 0) == CResGFF::FIELD_BYTE)
    {
        bUntargetable = pRes->ReadFieldBYTE(pStruct, "Untargetable", bSuccess, 0);
    }
    else
    {
        bUntargetable = pRes->ReadFieldINT(pStruct, "Untargetable", bSuccess, 0);
    }
    if (bSuccess)
    {
        if (bUntargetable)
        {
            SetBit(GAMEOBJECT_BIT_UNTARGETABLE);
        }
        else
        {
            ClearBit(GAMEOBJECT_BIT_UNTARGETABLE);
        }
    }

    BOOL bUnselectable = pRes->ReadFieldBYTE(pStruct, "Unselectable", bSuccess, 0);
    if (bSuccess)
    {
        if (bUnselectable)
        {
            SetBit(GAMEOBJECT_BIT_UNSELECTABLE);
        }
        else
        {
            ClearBit(GAMEOBJECT_BIT_UNSELECTABLE);
        }
    }

    if (pRes->ReadFieldBYTE(pStruct, "PlotObject", bSuccess, 0))
    {
        SetBit(GAMEOBJECT_BIT_PLOT);
    }
    else
    {
        ClearBit(GAMEOBJECT_BIT_PLOT);
    }

    unsigned long nId = pRes->ReadFieldDWORD(pStruct, "ObjectId", bSuccess, CObjectId::INVALID_ID);
    if (nId != CObjectId::INVALID_ID)
    {
        m_oidSelf.m_nId = nId;
    }

    CGameObject_Positional* pPositional = GetCGameObject_Positional();
    if (pPositional && !pPositional->Load(pRes, pStruct))
    {
        return FALSE;
    }

    if (!AsCPlayerCreature() || g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        CGameObject_Inventory* pInventory = GetCGameObject_Inventory();
        if (pInventory && !pInventory->Load(pRes, pStruct))
        {
            return FALSE;
        }
    }

    CGameObject_AI* pAI = GetCGameObject_AI();
    if (pAI && !pAI->Load(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_Effects* pEffects = GetCGameObject_Effects();
    if (pEffects && !pEffects->Load(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_VisualEffects* pVisualEffects = GetCGameObject_VisualEffects();
    if (pVisualEffects && !pVisualEffects->Load(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_SoundSource* pSoundSource = GetCGameObject_SoundSource();
    if (pSoundSource && !pSoundSource->Load(pRes, pStruct))
    {
        return FALSE;
    }

    return TRUE;
}

// PC 0x004D8840
BOOL CGameObject::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResRef cResRef;

    if (m_aBitArray && !pRes->WriteFieldVOID(pStruct, m_aBitArray, sizeof(m_aBitArray), "BitArray"))
    {
        return FALSE;
    }

    CResRef cEmpty("");
    if (!(m_cResRef == cEmpty) && !pRes->WriteFieldCResRef(pStruct, m_cResRef, "ResRef"))
    {
        return FALSE;
    }

    bool bFailed;
    {
        CExoString sEmpty("");
        bFailed = !((m_sTag == sEmpty) ? TRUE : pRes->WriteFieldCExoString(pStruct, m_sTag, "Tag"));
    }
    if (bFailed)
    {
        return FALSE;
    }

    if (m_oidSelf.GetId() != CObjectId::INVALID_ID && !pRes->WriteFieldDWORD(pStruct, m_oidSelf.GetId(), "ObjectId"))
    {
        return FALSE;
    }

    CGameObject_Positional* pPositional = GetCGameObject_Positional();
    if (pPositional && !pPositional->Save(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_Inventory* pInventory = GetCGameObject_Inventory();
    if (pInventory && !pInventory->Save(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_AI* pAI = GetCGameObject_AI();
    if (pAI && !pAI->Save(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_Effects* pEffects = GetCGameObject_Effects();
    if (pEffects && !pEffects->Save(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_VisualEffects* pVisualEffects = GetCGameObject_VisualEffects();
    if (pVisualEffects && !pVisualEffects->Save(pRes, pStruct))
    {
        return FALSE;
    }

    CGameObject_SoundSource* pSoundSource = GetCGameObject_SoundSource();
    if (pSoundSource && !pSoundSource->Save(pRes, pStruct))
    {
        return FALSE;
    }

    return TRUE;
}

// PC 0x004D8A20
void CGameObject::Activate()
{
    SetBit(GAMEOBJECT_BIT_ACTIVE);

    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->ActivateAI();
    }
}

// PC 0x004D8A50
void CGameObject::Deactivate(BOOL bKeepActive)
{
    if (!bKeepActive)
    {
        ClearBit(GAMEOBJECT_BIT_ACTIVE);
    }

    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->DeactivateAI();
    }

    if (GetCGameObject_SoundSource())
    {
        GetCGameObject_SoundSource()->CleanUp();
    }

    if (GetCGameObject_Inventory())
    {
        GetCGameObject_Inventory()->RemoveAll();
    }
}

// PC 0x004D8B90
void CGameObject::ClearAllEffects()
{
    m_bClearingEffects = TRUE;
    CExoArrayList<CGameEffect*>& lEffects = GetCGameObject_Effects()->m_lEffects;
    if (lEffects.num == 0)
    {
        return;
    }

    if (AsCCreature() && AsCCreature()->GetStatus(STATUS_TRANSFORMED))
    {
        AsCCreature()->SetStatus(STATUS_TRANSFORMING, TRUE, 1, TRANSFORM_END_DURATION);
        AsCCreature()->SetStatus(STATUS_TRANSFORM_ENDING, TRUE, -1, TRANSFORM_END_DURATION);
    }

    for (int i = lEffects.num - 1; i >= 0; i--)
    {
        CGameEffect* pEffect = lEffects[i];
        if (pEffect == NULL)
        {
            continue;
        }
        if (pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_INNATE || pEffect->GetDurationType() == CGameEffect::DURATION_TYPE_EQUIPPED)
        {
            continue;
        }

        // The effects a henchman puts on the player stay
        if (AsCPlayerCreature() && pEffect->GetCreator() == AsCPlayerCreature()->GetCurrentHenchmenObjectId() &&
            (pEffect->GetType() == EFFECT_TYPE_RELEASEPOWERUP || pEffect->GetType() == EFFECT_TYPE_MODSTATOVERTIME ||
             pEffect->GetType() == EFFECT_TYPE_MODSTYLETYPEDAMAGE))
        {
            continue;
        }

        if (!pEffect->m_bBeingRemoved)
        {
            if (GetCGameObject_Effects())
            {
                GetCGameObject_Effects()->RemoveEffect(pEffect);
            }
            i = lEffects.num;
        }
    }

    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->m_bAIActive = TRUE;
    }
    m_bClearingEffects = FALSE;
}

// PC 0x004D8AC0
int CGameObject::GetLastDamageAmountByType(int nDamageType)
{
    if (nDamageType >= 0 && nDamageType < GAMEOBJECT_NUM_DAMAGE_TYPES)
    {
        return m_pnLastDamageAmount[nDamageType];
    }
    return 0;
}

// PC 0x004D8AE0
void CGameObject::SetLastDamageAmount(int nDamageType, int nAmount)
{
    if (nDamageType >= 0 && nDamageType < GAMEOBJECT_NUM_DAMAGE_TYPES)
    {
        for (int i = 0; i < GAMEOBJECT_NUM_DAMAGE_TYPES; i++)
        {
            m_pnLastDamageAmount[i] = 0;
        }
        m_pnLastDamageAmount[nDamageType] = nAmount;
    }
}

// PC 0x004D8B20
BOOL CGameObject::SameCombatArea(CObjectId oidFirst, CObjectId oidSecond)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidFirst);
    if (pObject->AsCCreature())
    {
        return ((CCreature*)pObject)->SameCombatArea(oidSecond);
    }
    else if (pObject->AsCArtPlaceable())
    {
        return ((CArtPlaceable*)pObject)->SameCombatArea(oidSecond);
    }
    return FALSE;
}
