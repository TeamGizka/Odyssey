///////////////////////////////////////////////////////////////////////////////
//  crules.cpp
//
//  The rules of the game: the 2DA tables, and what is read from them.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include "exobase.h"
#include "crules.h"

// PC 0x00469EF0
int CRules::RollDice(unsigned char nNumDice, unsigned char nDieSize)
{
    int nTotal = 0;
    for (int i = 0; i < nNumDice; i++)
    {
        nTotal += g_pExoBase->Random() % nDieSize + 1;
    }
    return nTotal;
}

// PC 0x00469F40
unsigned long CRules::GetXpNeededForLevel(unsigned char nLevel)
{
    if (nLevel >= g_pRules->Get2DArrays()->Get2DA(TWODA_XPTABLE)->GetNumRows())
    {
        return 0x7FFFFFFF;
    }

    C2DA* pXPTable = g_pRules->Get2DArrays()->Get2DA(TWODA_XPTABLE);
    return pXPTable->GetINTEntry(nLevel, 0);
}

// PC 0x00469FA0
CRules::~CRules()
{
    if (m_p2DArrays)
    {
        m_p2DArrays->Unload2DArrays();
        delete m_p2DArrays;
        m_p2DArrays = NULL;
    }
    m_cFocusRules.Clean();
}

// PC 0x0046A050
int CRules::GetVisualEffectRowIndex(int nEffectId)
{
    int nLow = 0;
    int nHigh = m_lVisualEffects.num;
    while (nLow < nHigh)
    {
        int nMiddle = (nLow + nHigh) >> 1;
        int nMiddleId = m_lVisualEffects[nMiddle].m_nEffectId;
        if (nEffectId < nMiddleId)
        {
            nHigh = nMiddle;
        }
        else if (nEffectId > nMiddleId)
        {
            nLow = nMiddle + 1;
        }
        else
        {
            return m_lVisualEffects[nMiddle].m_nRow;
        }
    }
    return -1;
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
// PC 0x0046A1D0
void CRules::Create2DACaches()
{
    m_lVisualEffects.SetSize(0);

    C2DA* pVisualEffects = m_p2DArrays->GetVisualEffectTable();
    CExoString sLabel;
    int nNumRows = pVisualEffects->GetNumRows();
    for (int nRow = 0; nRow < nNumRows; nRow++)
    {
        pVisualEffects->GetRowLabel(nRow, &sLabel);
        int nEffectId = sLabel.AsINT();

        // keep the pairs in the order of the effect ids
        int nLow = 0;
        BOOL bDuplicate = FALSE;
        int nHigh = m_lVisualEffects.GetSize() - 1;
        while (nLow < nHigh)
        {
            int nMiddle = (nLow + nHigh) >> 1;
            int nMiddleId = m_lVisualEffects[nMiddle].m_nEffectId;
            if (nEffectId == nMiddleId)
            {
                char szBuffer[256];
                sprintf(szBuffer, "Duplicate effectids %d on rows %d and %d of the visual effect 2da", nMiddleId, m_lVisualEffects[nMiddle].m_nRow, nRow);
                EXOASSERTMSG(FALSE, szBuffer);
                bDuplicate = TRUE;
                break;
            }
            if (nEffectId < nMiddleId)
            {
                nHigh = nMiddle;
            }
            else if (nEffectId > nMiddleId)
            {
                nLow = nMiddle + 1;
            }
        }
        if (bDuplicate)
        {
            continue;
        }

        int nIndex = nLow;
        if (nIndex < m_lVisualEffects.GetSize() && m_lVisualEffects[nLow].m_nEffectId < nEffectId)
        {
            nIndex++;
        }
        if (nIndex < m_lVisualEffects.GetSize())
        {
            m_lVisualEffects.Insert(VisualEffectPair(nEffectId, nRow), nIndex);
        }
        else
        {
            m_lVisualEffects.Add(VisualEffectPair(nEffectId, nRow));
        }
    }
}

// PC 0x0046A440
CRules::CRules()
{
    m_p2DArrays = new CTwoDimArrays;
    m_p2DArrays->Load2DArrays();
    Create2DACaches();
    m_cAnimations.Load();
}
