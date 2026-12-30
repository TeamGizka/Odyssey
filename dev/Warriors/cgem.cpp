///////////////////////////////////////////////////////////////////////////////
//  cgem.cpp
//
//  The gems of the amulet and the repository of every gem of the game.
///////////////////////////////////////////////////////////////////////////////

#include "exo2da.h"
#include "cgem.h"
#include "resgff.h"
#include "crules.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgameeffect.h"
#include "cplayercreature.h"

#define TWODA_GEMS                  71

#define ITEMS_COLUMN_TYPE           1
#define ITEMS_COLUMN_GEMID          2
#define ITEMS_COLUMN_COST           3
#define ITEMS_COLUMN_MODEL          4
#define ITEMS_COLUMN_ICON           5
#define ITEMS_COLUMN_NAME           6
#define ITEMS_COLUMN_DESCRIPTION    7

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004E4C80
CGem::CGem()
{
    m_nGemId = -1;
}

// PC 0x004E55E0
CGem::CGem(int nGemId)
{
    CGemRepository* pRepository = g_pAppBase->m_pGemRepository;
    if (pRepository == NULL || nGemId >= pRepository->m_lGems.num)
    {
        return;
    }

    *this = pRepository->m_lGems[nGemId];
    for (int i = 0; i < m_EffectList.num; i++)
    {
        m_EffectList[i].m_nCurValue = m_EffectList[i].m_nValue;
    }
}

// PC 0x004E5260
CGem::~CGem()
{
    CleanOutList();
}
void CGem::CleanOutList()
{
    m_EffectList.num = 0;
    m_EffectList.SetSize(0);
}

// Dead code: not in the PC executable
int CGem::GetEffectID(int nEffect)
{
    if (nEffect >= 0 && nEffect < m_EffectList.num)
    {
        return m_EffectList[nEffect].m_nType;
    }
    return -1;
}

// Dead code: not in the PC executable
int CGem::GetEffectValue(int nEffect)
{
    if (nEffect >= 0 && nEffect < m_EffectList.num)
    {
        return m_EffectList[nEffect].m_nValue;
    }
    return 0;
}

// Dead code: not in the PC executable
int CGem::GetEffectCurValue(int nEffect)
{
    if (nEffect >= 0 && nEffect < m_EffectList.num)
    {
        return m_EffectList[nEffect].m_nCurValue;
    }
    return 0;
}

// Dead code: not in the PC executable
void CGem::SetEffectCurValue(int nEffect, int nValue)
{
    if (nEffect >= 0 && nEffect < m_EffectList.num)
    {
        m_EffectList[nEffect].m_nCurValue = nValue;
    }
}

// PC 0x004E47B0
BOOL CGem::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cEffectList;
    CResStruct cEffectStruct;
    CResStruct cGemStruct;

    if (!pRes->AddStructToStruct(&cGemStruct, pStruct, "Gem", 0))
    {
        return FALSE;
    }
    if (!pRes->WriteFieldWORD(&cGemStruct, (unsigned short)m_nItemId, "ItemID", 0))
    {
        return FALSE;
    }
    if (!pRes->AddList(&cEffectList, &cGemStruct, "GemsEffectList"))
    {
        return FALSE;
    }

    int nEffects = m_EffectList.num;
    for (int i = 0; i < nEffects; i++)
    {
        if (!pRes->AddListElement(&cEffectStruct, &cEffectList, 0))
        {
            return FALSE;
        }
        if (!pRes->WriteFieldDWORD(&cEffectStruct, m_EffectList[i].m_nType, "GemsEffectType", 0))
        {
            return FALSE;
        }
        if (!pRes->WriteFieldDWORD(&cEffectStruct, m_EffectList[i].m_nValue, "GemsEffectValue", 0))
        {
            return FALSE;
        }
        if (!pRes->WriteFieldDWORD(&cEffectStruct, m_EffectList[i].m_nCurValue, "GemsEffectCurValue"))
        {
            return FALSE;
        }
        if (!pRes->WriteFieldFLOAT(&cEffectStruct, m_EffectList[i].m_fDuration, "GemsEffectDuration"))
        {
            return FALSE;
        }
    }

    return TRUE;
}

// PC 0x004E4CE0
BOOL CGem::Load(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cEffectList;
    CResStruct cEffectStruct;
    CResStruct cGemStruct;
    CGemEffect cEffect;

    BOOL bSuccess;

    if (!pRes->GetStructFromStruct(&cGemStruct, pStruct, "Gem"))
    {
        return FALSE;
    }

    m_nItemId = pRes->ReadFieldWORD(&cGemStruct, "ItemID", bSuccess, 0);

    CExoString sValue;
    C2DA* pItems = g_pRules->Get2DArrays()->Get2DA(TWODA_ITEMS);
    m_nGemId = pItems->GetINTEntry(m_nItemId, ITEMS_COLUMN_GEMID);
    m_nNameStrRef = pItems->GetINTEntry(m_nItemId, ITEMS_COLUMN_NAME);
    m_nDescStrRef = pItems->GetINTEntry(m_nItemId, ITEMS_COLUMN_DESCRIPTION);
    pItems->GetCExoStringEntry(m_nItemId, ITEMS_COLUMN_MODEL, &sValue);
    m_sModel = sValue;
    pItems->GetCExoStringEntry(m_nItemId, ITEMS_COLUMN_ICON, &sValue);
    m_cIcon = sValue;
    m_nPrice = pItems->GetINTEntry(m_nItemId, ITEMS_COLUMN_COST);

    if (!pRes->GetList(&cEffectList, &cGemStruct, "GemsEffectList"))
    {
        return FALSE;
    }

    unsigned long nEffects = pRes->GetListCount(&cEffectList);
    for (unsigned int i = 0; i < nEffects; i++)
    {
        pRes->GetListElement(&cEffectStruct, &cEffectList, i);
        cEffect.m_nType = pRes->ReadFieldDWORD(&cEffectStruct, "GemsEffectType", bSuccess, 0);
        cEffect.m_nValue = pRes->ReadFieldDWORD(&cEffectStruct, "GemsEffectValue", bSuccess, 0);
        cEffect.m_nCurValue = pRes->ReadFieldDWORD(&cEffectStruct, "GemsEffectCurValue", bSuccess, cEffect.m_nValue);
        cEffect.m_fDuration = pRes->ReadFieldFLOAT(&cEffectStruct, "GemsEffectDuration", bSuccess, cEffect.m_fDuration);
        m_EffectList.Add(cEffect);
    }

    CGemRepository* pRepository = g_pAppBase->m_pGemRepository;
    if (pRepository != NULL)
    {
        m_nLevel = pRepository->m_lGems[m_nGemId].m_nLevel;
        m_nUpgradeCost = pRepository->m_lGems[m_nGemId].m_nUpgradeCost;
        m_nUpgrade = pRepository->m_lGems[m_nGemId].m_nUpgrade;
        m_nUniqueSet = pRepository->m_lGems[m_nGemId].m_nUniqueSet;
        m_nMinAlignment = pRepository->m_lGems[m_nGemId].m_nMinAlignment;
        m_nMaxAlignment = pRepository->m_lGems[m_nGemId].m_nMaxAlignment;
        m_nAlignmentStrRef = pRepository->m_lGems[m_nGemId].m_nAlignmentStrRef;
    }

    return TRUE;
}

void CGem::SetModel(CExoString& sModel)
{
    if (sModel == "")
    {
        m_sModel = "IW_groundpile";
    }
    else
    {
        m_sModel = sModel;
    }
}

// PC 0x004E52E0
CGem& CGem::operator=(CGem& cGem)
{
    m_nItemId = cGem.m_nItemId;
    m_nGemId = cGem.m_nGemId;
    m_nNameStrRef = cGem.GetNameStrRef();
    m_nDescStrRef = cGem.m_nDescStrRef;
    m_cIcon = cGem.m_cIcon;
    m_sModel = cGem.m_sModel;
    m_nPrice = cGem.GetPrice();
    m_nLevel = cGem.m_nLevel;
    m_nUpgrade = cGem.m_nUpgrade;
    m_nUpgradeCost = cGem.m_nUpgradeCost;
    m_nUniqueSet = cGem.m_nUniqueSet;
    m_nMinAlignment = cGem.m_nMinAlignment;
    m_nMaxAlignment = cGem.m_nMaxAlignment;
    m_nAlignmentStrRef = cGem.m_nAlignmentStrRef;
    m_EffectList.num = 0;
    m_EffectList.SetSize(0);
    m_EffectList = cGem.m_EffectList;
    return *this;
}

// PC 0x004E4940
void CGem::OnEquip(CPlayerCreature* pPlayer, int nSlot)
{
    CGemEffect cGemEffect;
    for (int i = 0; i < m_EffectList.num; i++)
    {
        cGemEffect = m_EffectList[i];
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(cGemEffect.m_nType, cGemEffect.m_nValue);
        EXOASSERTMSG(pEffect != NULL, "Bad effect tag in CGem's m_EffectList.");
        pEffect->SetCreator(pPlayer->GetId());
        pEffect->m_fOverrideDuration = cGemEffect.m_fDuration;
        pPlayer->ApplyEffect(pEffect, FALSE, FALSE);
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

// PC 0x004E4A10
void CGem::OnUnequip(CPlayerCreature* pPlayer, int nSlot)
{
    for (int i = 0; i < m_EffectList.num; i++)
    {
        CGemEffect* pGemEffect = &m_EffectList[i];
        int nValue = pGemEffect->m_nValue;
        int nType = pGemEffect->m_nType;

        C2DA* pEffects2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_EFFECTS);
        int nDurationType = 0;
        pEffects2DA->GetINTEntry(nType, "DurationType", &nDurationType);

        // instantaneous effects are undone by applying the opposite value
        if (nDurationType == 0)
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nType, -nValue);
            EXOASSERTMSG(pEffect != NULL, "Bad effect tag in CGem's m_EffectList.");
            pEffect->SetCreator(pPlayer->GetId());
            pPlayer->ApplyEffect(pEffect, FALSE, FALSE);
        }
        // permanent effects are removed
        else if (nDurationType == 2)
        {
            CGameEffect* pEffect = pPlayer->GetCGameObject_Effects()->Find2DAEffect(nType, nValue);
            if (pEffect != NULL)
            {
                pPlayer->m_cEffects.RemoveEffect(pEffect);
            }
        }
    }
}

// PC 0x004E4B90
BOOL CGem::CheckIsUsed()
{
    for (int i = 0; i < m_EffectList.num; i++)
    {
        if (m_EffectList[i].m_nValue > m_EffectList[i].m_nCurValue)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CGem::DamageProtection(unsigned char nType)
{
    return FALSE;
}

// PC 0x004E53A0
BOOL CGemRepository::GetGemByIndex(int nIndex, CGem* pGem)
{
    if (nIndex < 0)
    {
        return FALSE;
    }
    if (pGem == NULL)
    {
        return FALSE;
    }
    if (nIndex >= m_lGems.num)
    {
        return FALSE;
    }

    *pGem = m_lGems[nIndex];
    return TRUE;
}

// PC 0x004E5F50
CGemRepository::CGemRepository()
{
    LoadGem2DA();
}

// PC 0x004E5790
CGemRepository::~CGemRepository()
{
    m_lGems.SetSize(0);
}

// PC 0x004E53E0
void CGemRepository::AddEffect(C2DA* p2DA, int nRow, char* szColumn)
{
    int nColumn = p2DA->GetColumnIndex(szColumn);
    AddEffect(p2DA, nRow, nColumn);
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

// PC 0x004E5120
void CGemRepository::AddEffect(C2DA* p2DA, int nRow, int nColumn)
{
    EXOASSERT(p2DA != NULL);

    int nType;
    int nValue;
    float fDuration;
    p2DA->GetINTEntry(nRow, nColumn, &nType);
    p2DA->GetINTEntry(nRow, nColumn + 1, &nValue);
    p2DA->GetFLOATEntry(nRow, nColumn + 2, &fDuration);

    if (nType > 0)
    {
        CGemEffect cEffect;
        cEffect.m_nType = nType;
        cEffect.m_nValue = nValue;
        cEffect.m_nCurValue = nValue;
        cEffect.m_fDuration = fDuration;
        m_lGems[nRow].m_EffectList.Add(cEffect);
    }
}

// PC 0x004E5830
void CGemRepository::LoadGem2DA()
{
    C2DA* pGems2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_GEMS);
    C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
    CExoString sValue;

    m_lGems.SetSize(pGems2DA->GetNumRows());

    for (int nItem = 0; nItem < pItems->GetNumRows(); nItem++)
    {
        pItems->GetCExoStringEntry(nItem, ITEMS_COLUMN_TYPE, &sValue);
        if (sValue == "gems")
        {
            int nGemId;
            int nValue;
            pItems->GetINTEntry(nItem, ITEMS_COLUMN_GEMID, &nGemId);
            if (nGemId < m_lGems.GetSize())
            {
                m_lGems[nGemId].SetGemId(nGemId);
                m_lGems[nGemId].SetItemId(nItem);
                pItems->GetINTEntry(nItem, ITEMS_COLUMN_COST, &nValue);
                m_lGems[nGemId].SetPrice(nValue);
                pItems->GetCExoStringEntry(nItem, ITEMS_COLUMN_MODEL, &sValue);
                m_lGems[nGemId].SetModel(sValue);
                pItems->GetINTEntry(nItem, ITEMS_COLUMN_NAME, &nValue);
                m_lGems[nGemId].SetNameStrRef(nValue);
                pItems->GetINTEntry(nItem, ITEMS_COLUMN_DESCRIPTION, &nValue);
                m_lGems[nGemId].SetDescStrRef(nValue);
                pItems->GetCExoStringEntry(nItem, ITEMS_COLUMN_ICON, &sValue);
                m_lGems[nGemId].SetIcon(sValue);

                pGems2DA->GetINTEntry(nGemId, "Level", &nValue);
                m_lGems[nGemId].SetLevel(nValue);
                pGems2DA->GetINTEntry(nGemId, "UpgradeCost", &nValue);
                m_lGems[nGemId].SetUpgradeCost(nValue);
                pGems2DA->GetINTEntry(nGemId, "Upgrade", &nValue);
                m_lGems[nGemId].SetUpgrade(nValue);
                pGems2DA->GetINTEntry(nGemId, "UniqueSet", &nValue);
                m_lGems[nGemId].SetUniqueSet(nValue);
                pGems2DA->GetINTEntry(nGemId, "MinAlignment", &nValue);
                m_lGems[nGemId].SetMinAlignment(nValue);
                pGems2DA->GetINTEntry(nGemId, "MaxAlignment", &nValue);
                m_lGems[nGemId].SetMaxAlignment(nValue);
                pGems2DA->GetINTEntry(nGemId, "AlignmentSRTREF", &nValue);
                m_lGems[nGemId].SetAlignmentStrRef(nValue);

                AddEffect(pGems2DA, nGemId, "Effect0");
                AddEffect(pGems2DA, nGemId, "Effect1");
                AddEffect(pGems2DA, nGemId, "Effect2");
            }
        }
    }
}

int CGemRepository::GetItemIdByGemId(int nGemId)
{
    if (nGemId >= 0 && nGemId < m_lGems.num)
    {
        return m_lGems[nGemId].m_nItemId;
    }
    return -1;
}

// PC 0x005A07E0
BOOL CGem::GetIsPermanent()
{
    return FALSE;
}

// PC 0x004E44D0
BOOL CGem::IsCombatOnly()
{
    int nGemId = m_nGemId;
    int nCombatOnly = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_GEMS)->GetINTEntry(nGemId, "CombatOnly", &nCombatOnly);
    return nCombatOnly > 0;
}
