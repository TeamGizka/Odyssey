///////////////////////////////////////////////////////////////////////////////
//  cgemrules.h
//
//  The gem recipes: which three gems make which gem, read from recipes.2da.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CGEMRULES_H_
#define _CGEMRULES_H_

#include "exobase.h"

class CResRef;

#define GEM_RECIPE_NUM_GEMS         3

#define RECIPES_COLUMN_GEM1         1
#define RECIPES_COLUMN_GEM2         2
#define RECIPES_COLUMN_GEM3         3
#define RECIPES_COLUMN_RESULT       4
#define RECIPES_COLUMN_COST         5

///////////////////////////////////////////////////////////////////////////////
//  CGemRecipe (24 bytes)
///////////////////////////////////////////////////////////////////////////////

class CGemRecipe
{
public:
    BOOL CheckPlayerBackpackForGems();
    int GetGemItem2daRow();
    CResRef GetIcon();
    int GetPercentChanceOfCombining(int, BOOL);
    int GetRecipeName();
    int IsSimple();
    BOOL UseRecipeOnPlayer();
    BOOL UseUnknownRecipeOnPlayer(int);
    CGemRecipe()
    {
        m_nCost = 0;
        m_nGem1 = -1;
        m_nGem2 = -1;
        m_nGem3 = -1;
        m_nResult = -1;
        m_nIndex = -1;
    }

    int m_nGem1;                            // +0
    int m_nGem2;                            // +4
    int m_nGem3;                            // +8
    int m_nResult;                          // +12
    int m_nCost;                            // +16
    int m_nIndex;                           // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CGemRules (28 bytes)
///////////////////////////////////////////////////////////////////////////////

class CGemRules
{
public:
    CGemRules();
    ~CGemRules();

    void LoadRecipes();
    void PurgeRecipes();
    BOOL AddGem(int);
    int CheckForSpecialRecipe();
    int CheckForStandardRecipe();
    int GetResultingGem();
    CGemRecipe GetRecipeByIngredients(int*);
    BOOL RemoveGem(int);

    CExoArrayList<int> m_lSelectedGems;     // +0
    int m_nSelectedRecipe;                  // +12
    CExoArrayList<CGemRecipe*> m_lRecipes;  // +16

    static int m_nInstances;
};

#endif
