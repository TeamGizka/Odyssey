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

    if (pObject && pObject->GetArea() && pObject->GetArea()->m_pTreasureTable && pObject->GetArea()->m_pTreasureTable->GetNumRows() < 0)
    {
        int nShare = nWeight;
        if (nWeight > m_nWeight)
        {
            nShare = m_nWeight;
        }
        int nMaxValue = nShare * m_nTreasure / m_nWeight;
        if (nMaxValue >= m_nMaxItem)
        {
            nMaxValue = m_nMaxItem;
        }

        C2DA* pTreasureTable = pObject->GetArea()->m_pTreasureTable;
        int nRow = g_pExoBase->Random() % pTreasureTable->GetNumRows();
        int nValue;
        pTreasureTable->GetINTEntry(nRow, TREASURE_COLUMN_VALUE, &nValue);
        nWeight = 0;
        if (nValue > nMaxValue)
        {
            do
            {
                if (nWeight >= pTreasureTable->GetNumRows())
                {
                    break;
                }
                nRow = (nRow + 1) % pTreasureTable->GetNumRows();
                pTreasureTable->GetINTEntry(nRow, TREASURE_COLUMN_VALUE, &nValue);
                nWeight++;
            }
            while (nValue > nMaxValue);
            if (nValue > nMaxValue)
            {
                return -1;
            }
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
    int nRoll = g_pExoBase->Random() % 100;
    BOOL bCreated = FALSE;
    unsigned int nDifficulty = g_pAppBase->GetGameOptions()->m_nCombatDifficulty;
    if (nDifficulty >= GAME_DIFFICULTY_HARD)
    {
        return;
    }

    int nChance;
    if (nDifficulty == GAME_DIFFICULTY_EASY)
    {
        nChance = (int)(m_nPowerUpChance * POWERUP_CHANCE_MODIFIER_EASY);
    }
    else
    {
        nChance = (int)(m_nPowerUpChance * POWERUP_CHANCE_MODIFIER);
    }

    if (nRoll < nChance)
    {
        int nPowerups;
        g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPS)->GetINTEntry(0, m_sPowerUpClass, &nPowerups);
        if (nPowerups > 0)
        {
            int nItem;
            g_pRules->m_p2DArrays->Get2DA(TWODA_POWERUPS)->GetINTEntry(g_pExoBase->Random() % nPowerups + 1, m_sPowerUpClass, &nItem);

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
        return;
    }

    nDifficulty = g_pAppBase->GetGameOptions()->m_nCombatDifficulty;
    C2DA* pChanceTable = g_pRules->m_p2DArrays->Get2DA(TWODA_DIFFMODIFY);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nHealthRoll = g_pExoBase->Random() % 100;
    int nMax;
    int nPercent;
    int nPowerups;

    BOOL bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_HEALTH_MAX, &nMax);
    BOOL bAllowed = TRUE;
    if (g_pAppBase->GetGameOptions()->m_nCombatDifficulty)
    {
        bAllowed = (int)pPlayer->m_fHealth < nMax;
    }
    if (bFound && bAllowed)
    {
        bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_HEALTH_CHANCE, &nPercent);
        if (g_pAppBase->GetGameOptions()->m_nCombatDifficulty)
        {
            nHealthRoll = (int)((float)nHealthRoll + (float)nHealthRoll);
        }
        if (bFound && nPercent > nHealthRoll)
        {
            CExoString sClass;
            pChanceTable->GetCExoStringEntry(nDifficulty, POWERUPCHANCE_COLUMN_HEALTH_CLASS, &sClass);
            int nItem = 0;
            g_pRules->m_p2DArrays->Get2DA(TWODA_POWERUPS)->GetINTEntry(0, sClass, &nPowerups);
            if (nItem > 0 && nPowerups > 0)
            {
                g_pRules->m_p2DArrays->Get2DA(TWODA_POWERUPS)->GetINTEntry(g_pExoBase->Random() % nPowerups + 1, sClass, &nItem);

                CGroundPile* pGroundPile = new CGroundPile;
                Vector vPosition;
                Vector vOrientation;
                if (pObject->GetPositional())
                {
                    vPosition = pObject->GetCGameObject_Positional()->m_vPosition;
                    vOrientation = pObject->GetCGameObject_Positional()->m_vOrientation;
                }
                pGroundPile->Init(nItem, 1, vPosition, vOrientation, 0, 0xFFFFFFFF);
                pGroundPile->Activate();
                bCreated = TRUE;
            }
        }
    }

    if (!bCreated)
    {
        int nChiRoll = g_pExoBase->Random() % 100;
        bAllowed = TRUE;
        bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_CHI_MAX, &nMax);
        if (g_pAppBase->m_pGameOptions->m_nCombatDifficulty)
        {
            bAllowed = pPlayer->GetChi() < nMax;
        }
        if (bFound && bAllowed)
        {
            bFound = pChanceTable->GetINTEntry(nDifficulty, POWERUPCHANCE_COLUMN_CHI_CHANCE, &nPercent);
            if (g_pAppBase->GetGameOptions()->m_nCombatDifficulty)
            {
                nChiRoll = (int)((float)nChiRoll + (float)nChiRoll);
            }
            if (bFound && nPercent > nChiRoll)
            {
                CExoString sClass;
                pChanceTable->GetCExoStringEntry(nDifficulty, POWERUPCHANCE_COLUMN_CHI_CLASS, &sClass);
                g_pRules->Get2DArrays()->Get2DA(TWODA_POWERUPS)->GetINTEntry(0, sClass, &nPowerups);
                if (nPowerups > 0)
                {
                    int nItem;
                    g_pRules->m_p2DArrays->Get2DA(TWODA_POWERUPS)->GetINTEntry(g_pExoBase->Random() % nPowerups + 1, sClass, &nItem);

                    CGroundPile* pGroundPile = new CGroundPile;
                    Vector vPosition;
                    Vector vOrientation;
                    if (pObject->GetPositional())
                    {
                        vPosition = pObject->GetCGameObject_Positional()->m_vPosition;
                        vOrientation = pObject->GetCGameObject_Positional()->m_vOrientation;
                    }
                    pGroundPile->Init(nItem, 1, vPosition, vOrientation, 0, 0xFFFFFFFF);
                    pGroundPile->Activate();
                }
            }
        }
    }
}

// PC 0x00467600
void CRandomRewards::DoRewardPass(CGameObject* pObject, int nWeight, int nReserved)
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
