///////////////////////////////////////////////////////////////////////////////
//  cgemrules.cpp
//
//  The gem recipes, shared by every instance of the rules.
///////////////////////////////////////////////////////////////////////////////

#include "cgemrules.h"
#include <stdlib.h>
#include "exo2da.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cgem.h"
#include "cplayercreature.h"
#include "crules.h"

#define ITEMS_COLUMN_TYPE           1
#define ITEMS_COLUMN_ID             2
#define ITEMS_COLUMN_ICON           5
#define ITEMS_COLUMN_NAME           6

// How many gems of a recipe are the same (CGemRecipe::IsSimple)
#define GEM_RECIPE_TWO_SAME         2
#define GEM_RECIPE_ALL_SAME         3
const float GEM_RECIPE_COST_FACTOR = 0.5f;
int CGemRules::m_nInstances = 0;

// Dead code: not in the PC executable
int CGemRecipe::GetRecipeName()
{
    int nNameStrRef;
    int nRow = GetGemItem2daRow();
    g_pRules->Get2DArrays()->Get2DA(TWODA_ITEMS)->GetINTEntry(nRow, ITEMS_COLUMN_NAME, &nNameStrRef);
    return nNameStrRef;
}

// Dead code: not in the PC executable
int CGemRecipe::GetGemItem2daRow()
{
    C2DA* pItems = g_pRules->Get2DArrays()->Get2DA(TWODA_ITEMS);
    int nGemId = -1;
    CExoString sType;
    for (int nRow = 0; nRow < pItems->GetNumRows(); nRow++)
    {
        pItems->GetINTEntry(nRow, ITEMS_COLUMN_ID, &nGemId);
        if (nGemId == m_nResult)
        {
            pItems->GetCExoStringEntry(nRow, ITEMS_COLUMN_TYPE, &sType);
            if (sType == "gems")
            {
                return nRow;
            }
        }
    }
    return -1;
}

// Dead code: not in the PC executable
CResRef CGemRecipe::GetIcon()
{
    int nRow = GetGemItem2daRow();
    C2DA* pItems = g_pRules->Get2DArrays()->Get2DA(TWODA_ITEMS);
    CExoString sIcon;
    pItems->GetCExoStringEntry(nRow, ITEMS_COLUMN_ICON, &sIcon);
    return CResRef(sIcon);
}

// Dead code: not in the PC executable
BOOL CGemRecipe::CheckPlayerBackpackForGems()
{
    int aGems[GEM_RECIPE_NUM_GEMS];
    aGems[0] = m_nGem1;
    aGems[1] = m_nGem2;
    aGems[2] = m_nGem3;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    for (int i = 0; i < GEM_RECIPE_NUM_GEMS; i++)
    {
        int nNeeded = 1;
        for (int j = 0; j < i; j++)
        {
            if (aGems[j] == aGems[i])
            {
                nNeeded++;
            }
        }
        for (int nGem = 0; nGem < pPlayer->GetGemRepository()->num; nGem++)
        {
            if (pPlayer->m_lGemRepository[nGem]->m_nGemId == aGems[i])
            {
                nNeeded--;
                if (nNeeded == 0)
                {
                    break;
                }
            }
        }
        if (nNeeded > 0)
        {
            return FALSE;
        }
    }
    return TRUE;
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
// Dead code: not in the PC executable
BOOL CGemRecipe::UseRecipeOnPlayer()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nMoney = pPlayer->GetMoney();
    if (nMoney >= m_nCost && CheckPlayerBackpackForGems())
    {
        pPlayer->SetMoney(nMoney - m_nCost, TRUE);
        EXOASSERT(FALSE);
        pPlayer->RemoveGemFromRepository(m_nGem1);
        pPlayer->RemoveGemFromRepository(m_nGem2);
        pPlayer->RemoveGemFromRepository(m_nGem3);
        pPlayer->AcquireGem(g_pAppBase->m_pGemRepository->GetItemIdByGemId(m_nResult), 1, FALSE);
        return TRUE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CGemRecipe::UseUnknownRecipeOnPlayer(int nMoney)
{
    int nPercent = GetPercentChanceOfCombining(nMoney, FALSE);
    int nRoll = rand() % 100;
    if (m_nResult > 0 && (m_nIndex >= 0 || IsSimple()) && nRoll < nPercent)
    {
        return UseRecipeOnPlayer();
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    pPlayer->SetMoney(pPlayer->GetMoney() - nMoney, TRUE);
    return FALSE;
}

// Dead code: not in the PC executable
int CGemRecipe::GetPercentChanceOfCombining(int nMoney, BOOL bAssumeValid)
{
    int nPercent;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nSimple = IsSimple();
    if (nSimple == GEM_RECIPE_ALL_SAME)
    {
        nPercent = 100;
    }
    else
    {
        int nKnown = 0;
        for (int i = 0; i < pPlayer->m_lKnownRecipes.num; i++)
        {
            if (pPlayer->m_lKnownRecipes[i] == (unsigned long)m_nIndex)
            {
                nKnown++;
            }
        }
        if (nSimple == GEM_RECIPE_TWO_SAME || nKnown)
        {
            nPercent = 100;
        }
        else if (bAssumeValid)
        {
            nPercent = 75;
        }
        else if (m_nResult > 0 && (m_nIndex >= 0 || IsSimple()))
        {
            nPercent = 75;
        }
        else
        {
            nPercent = 0;
        }
    }
    if (m_nCost != 0)
    {
        nPercent = (int)((float)nMoney * nPercent / m_nCost + 0.5f);
    }
    if (nPercent > 100)
    {
        nPercent = 100;
    }
    if (nPercent < 0)
    {
        nPercent = 0;
    }
    return nPercent;
}

// Dead code: not in the PC executable
int CGemRecipe::IsSimple()
{
    int nSame = 0;
    CGemRepository* pRepository = g_pAppBase->m_pGemRepository;
    if (pRepository && m_nIndex < 0)
    {
        CGem cGem1;
        CGem cGem2;
        CGem cGem3;
        pRepository->GetGemByIndex(m_nGem1, &cGem1);
        pRepository->GetGemByIndex(m_nGem2, &cGem2);
        pRepository->GetGemByIndex(m_nGem3, &cGem3);
        if (cGem1.m_nLevel == cGem2.m_nLevel && cGem1.m_nLevel == cGem3.m_nLevel)
        {
            if (m_nGem1 == m_nGem2)
            {
                nSame = m_nGem1 == m_nGem3 ? GEM_RECIPE_ALL_SAME : GEM_RECIPE_TWO_SAME;
            }
            else if (m_nGem2 == m_nGem3 || m_nGem3 == m_nGem1)
            {
                nSame = GEM_RECIPE_TWO_SAME;
            }
        }
    }
    return nSame;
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
// PC 0x004580C0
CGemRules::CGemRules()
{
    m_nInstances++;
    m_lSelectedGems.SetSize(GEM_RECIPE_NUM_GEMS);
    m_nSelectedRecipe = -1;
    for (int i = 0; i < GEM_RECIPE_NUM_GEMS; i++)
    {
        m_lSelectedGems[i] = -1;
    }
    if (m_nInstances <= 1)
    {
        LoadRecipes();
    }
}

// PC 0x00457E80
CGemRules::~CGemRules()
{
    if (--m_nInstances <= 0)
    {
        PurgeRecipes();
    }
}

// PC 0x00457F00
void CGemRules::LoadRecipes()
{
    PurgeRecipes();

    C2DA* p2DA = new C2DA("recipes", FALSE);
    if (p2DA->Load2DArray())
    {
        int nRows = p2DA->GetNumRows();
        m_lRecipes.SetSize(nRows);
        for (int i = 0; i < nRows; i++)
        {
            CGemRecipe* pRecipe = new CGemRecipe;
            int nGem1, nGem2, nGem3, nResult, nCost;
            pRecipe->m_nGem1 = p2DA->GetINTEntry(i, RECIPES_COLUMN_GEM1, &nGem1) ? nGem1 : 0;
            pRecipe->m_nGem2 = p2DA->GetINTEntry(i, RECIPES_COLUMN_GEM2, &nGem2) ? nGem2 : 0;
            pRecipe->m_nGem3 = p2DA->GetINTEntry(i, RECIPES_COLUMN_GEM3, &nGem3) ? nGem3 : 0;
            pRecipe->m_nResult = p2DA->GetINTEntry(i, RECIPES_COLUMN_RESULT, &nResult) ? nResult : 0;
            pRecipe->m_nCost = p2DA->GetINTEntry(i, RECIPES_COLUMN_COST, &nCost) ? nCost : 0;
            pRecipe->m_nIndex = i;
            EXOASSERT(pRecipe->m_nGem1 <= pRecipe->m_nGem2 && pRecipe->m_nGem2 <= pRecipe->m_nGem3);
            m_lRecipes[i] = pRecipe;
        }
        delete p2DA;
    }
}

// PC 0x00457DC0
void CGemRules::PurgeRecipes()
{
    int nRecipes = m_lRecipes.num;
    for (int i = 0; i < nRecipes; i++)
    {
        delete m_lRecipes[i];
    }
    m_lRecipes.num = 0;
}

BOOL CGemRules::AddGem(int nGem)
{
    BOOL bAdded = FALSE;
    for (int i = 0; i < GEM_RECIPE_NUM_GEMS; i++)
    {
        if (m_lSelectedGems[i] == -1)
        {
            m_lSelectedGems[i] = nGem;
            bAdded = TRUE;
        }
        else if (m_lSelectedGems[i] < nGem)
        {
            int nPrevious = m_lSelectedGems[i];
            m_lSelectedGems[i] = nGem;
            nGem = nPrevious;
            bAdded = TRUE;
        }
    }
    return bAdded;
}

BOOL CGemRules::RemoveGem(int nGem)
{
    m_lSelectedGems.Remove(nGem);
    if (m_lSelectedGems.num < GEM_RECIPE_NUM_GEMS)
    {
        m_lSelectedGems.SetSize(GEM_RECIPE_NUM_GEMS);
    }
    return TRUE;
}

int CGemRules::GetResultingGem()
{
    return -1;
}

int CGemRules::CheckForStandardRecipe()
{
    int nPairs = m_lSelectedGems.num - 1;
    int nSame = 1;
    for (int i = 0; i < nPairs; i++)
    {
        if (m_lSelectedGems[i] == m_lSelectedGems[i + 1])
        {
            nSame++;
        }
        if (nSame >= (nPairs >> 1) + 1)
        {
            return m_lSelectedGems[i];
        }
    }
    return -1;
}

int CGemRules::CheckForSpecialRecipe()
{
    return -1;
}

CGemRecipe CGemRules::GetRecipeByIngredients(int* pnGems)
{
    CGemRecipe cRecipe;
    int nLow = min(pnGems[0], pnGems[1]);
    int nHigh = max(pnGems[0], pnGems[1]);
    int nMiddle = min(nHigh, pnGems[2]);
    nHigh = max(nHigh, pnGems[2]);
    int nFirst = min(nLow, nMiddle);
    nMiddle = max(nLow, nMiddle);
    for (int i = 0; i < m_lRecipes.num; i++)
    {
        if (m_lRecipes[i]->m_nGem1 == nFirst && m_lRecipes[i]->m_nGem2 == nMiddle && m_lRecipes[i]->m_nGem3 == nHigh)
        {
            return *m_lRecipes[i];
        }
    }

    // No recipe of the table: gems of one kind make the next one
    cRecipe.m_nGem1 = pnGems[0];
    cRecipe.m_nGem2 = pnGems[1];
    cRecipe.m_nGem3 = pnGems[2];
    CGemRepository* pRepository = g_pAppBase->m_pGemRepository;
    if (pnGems[0] == pnGems[2] || pnGems[0] == pnGems[1] || pnGems[1] == pnGems[2])
    {
        CGem cGem;
        pRepository->GetGemByIndex(pnGems[1] == pnGems[2] ? pnGems[2] : pnGems[0], &cGem);
        cRecipe.m_nResult = cGem.m_nUpgrade;
        cRecipe.m_nCost = cGem.m_nUpgradeCost;
    }
    if (cRecipe.m_nResult > 0 && cRecipe.IsSimple())
    {
        return cRecipe;
    }

    // Any other three make nothing, for half of their price
    cRecipe.m_nResult = 0;
    cRecipe.m_nCost = 0;
    for (int nGem = 0; nGem < GEM_RECIPE_NUM_GEMS; nGem++)
    {
        CGem cGem;
        pRepository->GetGemByIndex(pnGems[nGem], &cGem);
        cRecipe.m_nCost += cGem.GetPrice();
    }
    cRecipe.m_nCost = (int)(cRecipe.m_nCost * GEM_RECIPE_COST_FACTOR);
    return cRecipe;
}
