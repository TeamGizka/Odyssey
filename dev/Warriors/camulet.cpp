///////////////////////////////////////////////////////////////////////////////
//  camulet.cpp
//
//  The amulet of the player: the permanent gems, and the open slots the
//  player fills with gems.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "resgff.h"
#include "../Math3D/math3d.h"
#include "camulet.h"
#include "cgem.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"

// PC 0x004AC7E0
CAmulet::CAmulet()
{
    m_bActive = FALSE;
    m_nType = 0;
    m_bChanged = FALSE;
    m_pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();

    int i;
    for (i = 0; i < AMULET_NUM_PERMANENT_SLOTS; i++)
    {
        m_pPermanentGems[i] = NULL;
    }
    for (i = 0; i < AMULET_NUM_OPEN_SLOTS; i++)
    {
        m_pGems[i] = NULL;
    }
}

// PC 0x004AC840
CAmulet::~CAmulet()
{
    int i;
    for (i = 0; i < AMULET_NUM_PERMANENT_SLOTS; i++)
    {
        if (m_pPermanentGems[i])
        {
            delete m_pPermanentGems[i];
            m_pPermanentGems[i] = NULL;
        }
    }
    for (i = 0; i < AMULET_NUM_OPEN_SLOTS; i++)
    {
        if (m_pGems[i])
        {
            delete m_pGems[i];
            m_pGems[i] = NULL;
        }
    }
}

// PC 0x004AC8A0
BOOL CAmulet::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cGemList;
    CResStruct cGemStruct;

    if (m_bActive)
    {
        pRes->WriteFieldINT(pStruct, m_bActive, "Active");
    }
    unsigned char nType = m_nType;
    if (nType)
    {
        pRes->WriteFieldBYTE(pStruct, nType, "Type");
    }
    if (m_bChanged)
    {
        pRes->WriteFieldINT(pStruct, m_bChanged, "Changed");
    }

    BOOL bResult = pRes->AddList(&cGemList, pStruct, "OpenGemsList");
    for (int i = 0; i < AMULET_NUM_OPEN_SLOTS; i++)
    {
        bResult = pRes->AddListElement(&cGemStruct, &cGemList, 0);
        if (m_pGems[i])
        {
            bResult = m_pGems[i]->Save(pRes, &cGemStruct);
        }
    }
    return bResult;
}

// PC 0x004ACC70
BOOL CAmulet::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cGemList;
    CResStruct cGemStruct;
    BOOL bSuccess;

    m_bActive = pRes->ReadFieldINT(pStruct, "Active", bSuccess, 0);
    m_nType = pRes->ReadFieldBYTE(pStruct, "Type", bSuccess, 0);
    m_bChanged = pRes->ReadFieldINT(pStruct, "Changed", bSuccess, 0);

    if (!pRes->GetList(&cGemList, pStruct, "OpenGemsList"))
    {
        return FALSE;
    }

    unsigned int nCount = pRes->GetListCount(&cGemList);
    for (unsigned int i = 0; i < nCount; i++)
    {
        if (pRes->GetListElement(&cGemStruct, &cGemList, i) && pRes->GetFieldCount(&cGemStruct) > 0)
        {
            CGem* pGem = new CGem();
            pGem->Load(pRes, &cGemStruct);
            SetGem(pGem, i);
        }
    }
    return TRUE;
}

// PC 0x004AC960
int CAmulet::GetGemCount(int nGem)
{
    int nCount = 0;
    int i;
    for (i = 0; i < AMULET_NUM_PERMANENT_SLOTS; i++)
    {
        if (m_pPermanentGems[i] && m_pPermanentGems[i]->m_nGemId == nGem)
        {
            nCount++;
        }
    }
    for (i = 0; i < AMULET_NUM_OPEN_SLOTS; i++)
    {
        if (m_pGems[i] && m_pGems[i]->m_nGemId == nGem)
        {
            nCount++;
        }
    }
    return nCount;
}

BOOL CAmulet::GetHealActive(unsigned char nHealType)
{
    return FALSE;
}

BOOL CAmulet::GetShieldActive(unsigned char nDamageType)
{
    return FALSE;
}

// PC 0x004ACA30
int CAmulet::SetGem(CGem* pGem, int nSlot)
{
    if (pGem && pGem->GetIsPermanent() == TRUE)
    {
        int i;
        for (i = 0; i < AMULET_NUM_PERMANENT_SLOTS; i++)
        {
            if (m_pPermanentGems[i] == NULL)
            {
                m_pPermanentGems[i] = pGem;
                return i;
            }
        }
        return i;
    }
    CGem*& pSlot = m_pGems[nSlot];
    pSlot = pGem;
    return nSlot;
}

// PC 0x004ACA80
float CAmulet::AdjustDamage(float fDamage, unsigned char nDamageType)
{
    return fDamage;
}

void CAmulet::CrackGem(int nSlot)
{
    CExoString sGem;
    CExoString sMessage;
    CGem* pGem = m_pGems[nSlot];
    pGem->OnUnequip(m_pPlayer, -1);
    m_pGems[nSlot] = NULL;
    EXOASSERT(FALSE);
    m_pPlayer->MoveGemFromInventoryToAmulet(pGem->m_nGemId, nSlot);
    delete pGem;
}

// PC 0x004ACA90
void CAmulet::AddPermanentGem(CGem* pGem)
{
    for (int i = 0; i < AMULET_NUM_PERMANENT_SLOTS; i++)
    {
        if (m_pPermanentGems[i] == NULL)
        {
            SetGem(pGem, 0);
            pGem->OnEquip(m_pPlayer, -1);
            return;
        }
    }
}

// PC 0x004ACB20
int CAmulet::GetMaxNumOpenSlots()
{
    switch (m_nType)
    {
        case 1:
            return 3;
        case 2:
            return 5;
        case 3:
        case 4:
        case 5:
            return 7;
    }
    return 0;
}

// PC 0x004ACB60
int CAmulet::GetNumEmptySlots()
{
    int nEmpty = 0;
    int nSlots = GetMaxNumOpenSlots();
    for (int i = 0; i < nSlots; i++)
    {
        if (m_pGems[i] == NULL)
        {
            nEmpty++;
        }
    }
    return nEmpty;
}

// PC 0x004ACBC0
void CAmulet::ResolveCombatGems(BOOL bEquip)
{
    if (!g_pAppBase->GetCampaign()->GetPlayerCreature()->GetLevelUpDisabled())
    {
        for (int i = 0; i < AMULET_NUM_OPEN_SLOTS; i++)
        {
            CGem* pGem = m_pGems[i];
            if (pGem && pGem->IsCombatOnly())
            {
                if (bEquip)
                {
                    pGem->OnEquip(m_pPlayer, -1);
                }
                else
                {
                    pGem->OnUnequip(m_pPlayer, -1);
                }
            }
        }
    }
}

// Empty in this build
void CAmulet::SubtractGemEffects()
{
}

void CAmulet::AddGemEffects()
{
}

// PC 0x004ACC30
void CAmulet::SetState(int nState)
{
    m_nType = (unsigned char)nState;
    m_bActive = m_nType != 0;
}
