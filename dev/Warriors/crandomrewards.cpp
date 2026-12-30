///////////////////////////////////////////////////////////////////////////////
//  crandomrewards.cpp
//
//  What a creature leaves behind when it is defeated: silver, experience,
//  treasure and powerups, shared out by the weight of each blow.
///////////////////////////////////////////////////////////////////////////////

#include "crandomrewards.h"
#include "cgameobject.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "cgameoptions.h"
#include "cgroundpile.h"
#include "crules.h"
#include "exo2da.h"

// The columns of the rewards table (the area's rewards 2DA).
#define REWARDS_COLUMN_XP               0
#define REWARDS_COLUMN_SILVER           1
#define REWARDS_COLUMN_TREASURE         2
#define REWARDS_COLUMN_MAXITEM          3
#define REWARDS_COLUMN_POWERUPCLASS     4
#define REWARDS_COLUMN_POWERUPCHANCE    5
#define REWARDS_COLUMN_REFRESH          6
#define REWARDS_COLUMN_VICTORYANIMATION 7
#define REWARDS_COLUMN_VICTORYMUSIC     8

// The column of the treasure table that holds the value and the item.
#define TREASURE_COLUMN_VALUE           2

// The columns of the powerup chance table, one row a difficulty.
#define POWERUPCHANCE_COLUMN_HEALTH_MAX     3
#define POWERUPCHANCE_COLUMN_HEALTH_CHANCE  4
#define POWERUPCHANCE_COLUMN_HEALTH_CLASS   5
#define POWERUPCHANCE_COLUMN_CHI_MAX        6
#define POWERUPCHANCE_COLUMN_CHI_CHANCE     7
#define POWERUPCHANCE_COLUMN_CHI_CLASS      8

// The powerup chance at the easy and at the other difficulties.
#define POWERUP_CHANCE_MODIFIER_EASY    1.15f
#define POWERUP_CHANCE_MODIFIER         0.85f

// PC 0x00466AE0
int CRandomRewards::GivePlayerSilver(int nWeight)
{
    if (m_nWeight <= 0)
    {
        return 0;
    }

    if (nWeight > m_nWeight)
    {
        nWeight = m_nWeight;
    }
    int nSilver = nWeight * m_nSilver / m_nWeight;
    m_nSilver -= nSilver;

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        pPlayer->SetMoney(pPlayer->GetMoney() + nSilver, TRUE);
    }
    return nSilver;
}

// PC 0x00466B40
int CRandomRewards::GivePlayerXP(int nWeight)
{
    if (m_nWeight <= 0)
    {
        return 0;
    }

    if (nWeight > m_nWeight)
    {
        nWeight = m_nWeight;
    }
    int nXP = nWeight * m_nXP / m_nWeight;
    m_nXP -= nXP;

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        pPlayer->AddCurrentExperience(nXP, COMBATLOG_MESSAGE_SCRIPT_EXPERIENCE);
    }
    return nXP;
}

// PC 0x00467660
void CRandomRewards::Load(CGameObject* pObject)
{
    if (pObject)
    {
        m_sTreasureTable = pObject->m_sTag;
    }
    if (m_nRefresh && pObject)
    {
        CArea* pArea = pObject->GetArea();
        if (pArea && pArea->GetRewardsTable())
        {
            CExoString sTag(pObject->m_sTag);
            Load(pArea->GetRewardsTable(), sTag);
        }
    }
}

// PC 0x00466B90
void CRandomRewards::Load(C2DA* p2DA, const CExoString& sRow)
{
    if (p2DA)
    {
        if (!p2DA->GetINTEntry(sRow, REWARDS_COLUMN_XP, &m_nXP))
        {
            m_bActive = FALSE;
            return;
        }
        p2DA->GetINTEntry(sRow, REWARDS_COLUMN_SILVER, &m_nSilver);
        p2DA->GetINTEntry(sRow, REWARDS_COLUMN_TREASURE, &m_nTreasure);
        p2DA->GetINTEntry(sRow, REWARDS_COLUMN_MAXITEM, &m_nMaxItem);
        p2DA->GetCExoStringEntry(sRow, REWARDS_COLUMN_POWERUPCLASS, &m_sPowerUpClass);
        p2DA->GetINTEntry(sRow, REWARDS_COLUMN_POWERUPCHANCE, &m_nPowerUpChance);
        p2DA->GetINTEntry(sRow, REWARDS_COLUMN_REFRESH, &m_nRefresh);
        p2DA->GetINTEntry(sRow, REWARDS_COLUMN_VICTORYANIMATION, &m_nVictoryAnimation);
        p2DA->GetINTEntry(sRow, REWARDS_COLUMN_VICTORYMUSIC, &m_nVictoryMusic);
        m_bActive = TRUE;
    }
}

// PC 0x00466C40
int CRandomRewards::CreateTreasure(int nWeight, CGameObject* pObject)
{
    if (m_nWeight <= 0)
    {
        return 0;
    }

    CArea* pArea = pObject ? pObject->GetArea() : NULL;
    if (pArea && pObject->GetArea()->m_pTreasureTable && pObject->GetArea()->m_pTreasureTable->GetNumRows() < 0)
    {
        int nShare = nWeight > m_nWeight ? m_nWeight : nWeight;
        int nMaxValue = nShare * m_nTreasure / m_nWeight;
        if (nMaxValue >= m_nMaxItem)
        {
            nMaxValue = m_nMaxItem;
        }

        C2DA* pTreasureTable = pObject->GetArea()->m_pTreasureTable;
        int nStartRow = g_pExoBase->GetExoRand()->Rand() % pTreasureTable->GetNumRows();
        int nValue;
        pTreasureTable->GetINTEntry(nStartRow, TREASURE_COLUMN_VALUE, &nValue);
        int nRow = nStartRow;
        nWeight = 0;
        while (nValue > nMaxValue && nWeight < pTreasureTable->GetNumRows())
        {
            nRow = (nRow + 1) % pTreasureTable->GetNumRows();
            pTreasureTable->GetINTEntry(nRow, TREASURE_COLUMN_VALUE, &nValue);
            nWeight++;
        }
        if (nValue > nMaxValue)
        {
            return -1;
        }

        m_nTreasure -= nValue;
        pTreasureTable->GetINTEntry(nRow, TREASURE_COLUMN_VALUE, &nWeight);
        if (nWeight < 0)
        {
            return -1;
        }

        CGroundPile* pGroundPile = new CGroundPile;
        Vector vPosition;
        Vector vOrientation;
        if (pObject->GetPositional())
        {
            CGameObject_Positional* pPositional = pObject->GetCGameObject_Positional();
            vPosition = pPositional->m_vPosition;
            vOrientation = pObject->GetCGameObject_Positional()->m_vOrientation;
        }
        pGroundPile->Init(nWeight, 1, vPosition, vOrientation, 0, 0xFFFFFFFF);
        pGroundPile->Activate();
        return nWeight;
    }
    return 0;
}

// PC 0x00466EC0
void CRandomRewards::CreatePowerup(CGameObject* pObject)
{
    int nRoll = g_pExoBase->GetExoRand()->Rand() % 100;
    if (g_pAppBase->GetGameOptions()->GetCombatDifficulty() >= GAME_DIFFICULTY_HARD)
    {
        return;
    }

    BOOL bDrop = FALSE;
    if (g_pAppBase->GetGameOptions()->GetCombatDifficulty() == GAME_DIFFICULTY_EASY)
    {
        if (nRoll < (int)(m_nPowerUpChance * POWERUP_CHANCE_MODIFIER_EASY))
        {
            bDrop = TRUE;
        }
    }
    else
    {
        if (nRoll < (int)(m_nPowerUpChance * POWERUP_CHANCE_MODIFIER))
        {
            bDrop = TRUE;
        }
    }

    if (bDrop)
    {
        int nPowerups;
        g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPCLASSES)->GetINTEntry(0, m_sPowerUpClass, &nPowerups);
        if (nPowerups > 0)
        {
            int nItem;
            int nRow = g_pExoBase->GetExoRand()->Rand() % nPowerups + 1;
            g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPCLASSES)->GetINTEntry(nRow, m_sPowerUpClass, &nItem);

            CGroundPile* pGroundPile = new CGroundPile;
            Vector vPosition;
            Vector vOrientation;
            if (pObject->GetPositional())
            {
                vPosition = pObject->GetCGameObject_Positional()->GetPosition();
                vOrientation = pObject->GetCGameObject_Positional()->GetOrientation();
            }
            pGroundPile->Init(nItem, 1, vPosition, vOrientation, 0, 0xFFFFFFFF);
            pGroundPile->Activate();
        }
    }
    else
    {
        unsigned int nDifficulty = g_pAppBase->GetGameOptions()->GetCombatDifficulty();
        C2DA* pChanceTable = g_pRules->Get2DArrays()->Get2DA(TWODA_DIFFMODIFY);
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        BOOL bCreated = FALSE;
        int nMax;
        int nPercent;
        nRoll = g_pExoBase->GetExoRand()->Rand() % 100;

        BOOL bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_HEALTH_MAX, &nMax);
        bool bAllowed = true;
        if (g_pAppBase->GetGameOptions()->GetCombatDifficulty())
        {
            bAllowed = (int)pPlayer->m_fHealth < nMax;
        }
        if (bFound && bAllowed)
        {
            bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_HEALTH_CHANCE, &nPercent);
            int nHealthCheck = nRoll;
            if (g_pAppBase->GetGameOptions()->GetCombatDifficulty())
            {
                nHealthCheck = (int)((float)nRoll + (float)nRoll);
            }
            if (bFound && nPercent > nHealthCheck)
            {
                CExoString sClass;
                pChanceTable->GetCExoStringEntry(nDifficulty, POWERUPCHANCE_COLUMN_HEALTH_CLASS, &sClass);
                int nItem = 0;
                int nPowerups;
                g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPCLASSES)->GetINTEntry(0, sClass, &nPowerups);
                if (nItem > 0 && nPowerups > 0)
                {
                    int nRow = g_pExoBase->GetExoRand()->Rand() % nPowerups + 1;
                    g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPCLASSES)->GetINTEntry(nRow, sClass, &nItem);

                    CGroundPile* pGroundPile = new CGroundPile;
                    Vector vPosition;
                    Vector vOrientation;
                    if (pObject->GetPositional())
                    {
                        vPosition = pObject->GetCGameObject_Positional()->GetPosition();
                        vOrientation = pObject->GetCGameObject_Positional()->GetOrientation();
                    }
                    pGroundPile->Init(nItem, 1, vPosition, vOrientation, 0, 0xFFFFFFFF);
                    pGroundPile->Activate();
                    bCreated = TRUE;
                }
            }
        }

        if (!bCreated)
        {
            nRoll = g_pExoBase->GetExoRand()->Rand() % 100;
            bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_CHI_MAX, &nMax);
            bAllowed = true;
            if (g_pAppBase->GetGameOptions()->GetCombatDifficulty())
            {
                bAllowed = pPlayer->GetChi() < nMax;
            }
            if (bFound && bAllowed)
            {
                bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_CHI_CHANCE, &nPercent);
                int nChiCheck = nRoll;
                if (g_pAppBase->GetGameOptions()->GetCombatDifficulty())
                {
                    nChiCheck = (int)((float)nRoll + (float)nRoll);
                }
                if (bFound && nPercent > nChiCheck)
                {
                    CExoString sClass;
                    pChanceTable->GetCExoStringEntry(nDifficulty, POWERUPCHANCE_COLUMN_CHI_CLASS, &sClass);
                    int nPowerups;
                    g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPCLASSES)->GetINTEntry(0, sClass, &nPowerups);
                    if (nPowerups > 0)
                    {
                        int nItem;
                        int nRow = g_pExoBase->GetExoRand()->Rand() % nPowerups + 1;
                        g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPCLASSES)->GetINTEntry(nRow, sClass, &nItem);

                        CGroundPile* pGroundPile = new CGroundPile;
                        Vector vPosition;
                        Vector vOrientation;
                        if (pObject->GetPositional())
                        {
                            vPosition = pObject->GetCGameObject_Positional()->GetPosition();
                            vOrientation = pObject->GetCGameObject_Positional()->GetOrientation();
                        }
                        pGroundPile->Init(nItem, 1, vPosition, vOrientation, 0, 0xFFFFFFFF);
                        pGroundPile->Activate();
                    }
                }
            }
        }
    }
}

// PC 0x00467600
void CRandomRewards::DoRewardPass(CGameObject* pObject, int nWeight, int bScripted)
{
    if (m_bActive && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
    {
        GivePlayerSilver(nWeight);
        GivePlayerXP(nWeight);
        CreateTreasure(nWeight, pObject);
        CreatePowerup(pObject);
        m_nWeight -= nWeight;
    }
}
