///////////////////////////////////////////////////////////////////////////////
//  cgemrules.cpp
//
//  The gem recipes, shared by every instance of the rules.
///////////////////////////////////////////////////////////////////////////////

#include "cgemrules.h"
#include "exo2da.h"
#include "../Math3D/math3d.h"

int CGemRules::m_nInstances = 0;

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

// PC 0x00457E80
CGemRules::~CGemRules()
{
    if (--m_nInstances <= 0)
    {
        PurgeRecipes();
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
