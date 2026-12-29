///////////////////////////////////////////////////////////////////////////////
//  cspirit.cpp
//
//  Loads the tables of the spirits.
///////////////////////////////////////////////////////////////////////////////

#include "cspirit.h"
#include "exo2da.h"

void CSpiritMoves::LoadMoves()
{
    C2DA cTable("spiritMoves", FALSE);

    m_nNumMoves = cTable.GetNumRows();
    m_pMoves = new CSpiritMove[m_nNumMoves];
    for (int nRow = 0; nRow < m_nNumMoves; nRow++)
    {
        m_pMoves[nRow].m_nNameStrRef = cTable.GetINTEntry(nRow, 1);
        m_pMoves[nRow].m_nDescStrRef = cTable.GetINTEntry(nRow, 2);
        m_pMoves[nRow].m_nLongDescStrRef = cTable.GetINTEntry(nRow, 3);
        m_pMoves[nRow].m_nType = cTable.GetINTEntry(nRow, 4);
        m_pMoves[nRow].m_nBodyModAttacker = cTable.GetINTEntry(nRow, 5);
        m_pMoves[nRow].m_nBodyModDefender = cTable.GetINTEntry(nRow, 6);
        m_pMoves[nRow].m_nMindModAttacker = cTable.GetINTEntry(nRow, 7);
        m_pMoves[nRow].m_nMindModDefender = cTable.GetINTEntry(nRow, 8);
        m_pMoves[nRow].m_nSpiritModAttacker = cTable.GetINTEntry(nRow, 9);
        m_pMoves[nRow].m_nSpiritModDefender = cTable.GetINTEntry(nRow, 10);
        m_pMoves[nRow].m_nHitPointsModAttacker = cTable.GetINTEntry(nRow, 11);
        m_pMoves[nRow].m_nHitPointsModDefender = cTable.GetINTEntry(nRow, 12);
        m_pMoves[nRow].m_nSecondSightPointsModAttacker = cTable.GetINTEntry(nRow, 13);
        m_pMoves[nRow].m_nSecondSightPointsModDefender = cTable.GetINTEntry(nRow, 14);
        m_pMoves[nRow].m_nChiPointsModAttacker = cTable.GetINTEntry(nRow, 15);
        m_pMoves[nRow].m_nChiPointsModDefender = cTable.GetINTEntry(nRow, 16);
        m_pMoves[nRow].m_nSpeed = cTable.GetINTEntry(nRow, 17);
    }
}

void CSpiritTemplates::LoadTemplates()
{
    C2DA cTable("spirits", FALSE);

    m_nNumTemplates = cTable.GetNumRows();
    m_pTemplates = new CSpiritTemplate[m_nNumTemplates];
    for (int nRow = 0; nRow < m_nNumTemplates; nRow++)
    {
        m_pTemplates[nRow].m_nReserved0 = cTable.GetINTEntry(nRow, 1);
        m_pTemplates[nRow].m_nReserved4 = cTable.GetINTEntry(nRow, 2);
        m_pTemplates[nRow].m_nReserved8 = cTable.GetINTEntry(nRow, 3);

        CExoString sImage;
        cTable.GetCExoStringEntry(nRow, 5, &sImage);
        m_pTemplates[nRow].m_cReserved16 = sImage;
        cTable.GetCExoStringEntry(nRow, 6, &sImage);
        m_pTemplates[nRow].m_cReserved32 = sImage;
        cTable.GetCExoStringEntry(nRow, 7, &sImage);
        m_pTemplates[nRow].m_cReserved48 = sImage;

        m_pTemplates[nRow].m_nReserved64 = cTable.GetINTEntry(nRow, 8);
        m_pTemplates[nRow].m_nReserved68 = cTable.GetINTEntry(nRow, 9);
        m_pTemplates[nRow].m_nReserved72 = cTable.GetINTEntry(nRow, 10);
        m_pTemplates[nRow].m_nReserved76 = cTable.GetINTEntry(nRow, 11);
        m_pTemplates[nRow].m_nReserved80 = cTable.GetINTEntry(nRow, 12);
        m_pTemplates[nRow].m_nReserved84 = cTable.GetINTEntry(nRow, 13);
        m_pTemplates[nRow].m_nReserved88 = cTable.GetINTEntry(nRow, 14);
        m_pTemplates[nRow].m_nReserved92 = cTable.GetINTEntry(nRow, 15);
        m_pTemplates[nRow].m_nReserved96 = cTable.GetINTEntry(nRow, 16);
        m_pTemplates[nRow].m_nReserved100 = cTable.GetINTEntry(nRow, 17);
        m_pTemplates[nRow].m_nReserved104 = cTable.GetINTEntry(nRow, 18);
        m_pTemplates[nRow].m_nReserved108 = cTable.GetINTEntry(nRow, 19);
        m_pTemplates[nRow].m_nReserved112 = cTable.GetINTEntry(nRow, 20);
        m_pTemplates[nRow].m_nReserved116 = cTable.GetINTEntry(nRow, 21);
        m_pTemplates[nRow].m_nReserved120 = cTable.GetINTEntry(nRow, 22);
        m_pTemplates[nRow].m_nReserved124 = cTable.GetINTEntry(nRow, 23);
        m_pTemplates[nRow].m_nReserved128 = cTable.GetINTEntry(nRow, 24);
        m_pTemplates[nRow].m_nReserved132 = cTable.GetINTEntry(nRow, 25);
        m_pTemplates[nRow].m_nReserved136 = cTable.GetINTEntry(nRow, 26);
        m_pTemplates[nRow].m_nReserved140 = cTable.GetINTEntry(nRow, 27);
        m_pTemplates[nRow].m_nReserved144 = cTable.GetINTEntry(nRow, 28);
        m_pTemplates[nRow].m_nReserved148 = cTable.GetINTEntry(nRow, 29);
        m_pTemplates[nRow].m_nReserved152 = cTable.GetINTEntry(nRow, 30);
    }
}

void CSpiritElements::LoadElements()
{
    C2DA cTable("spiritelements", FALSE);

    m_nNumElements = cTable.GetNumRows();
    m_pElements = new CSpiritElement[m_nNumElements];
    for (int nRow = 0; nRow < m_nNumElements; nRow++)
    {
        m_pElements[nRow].m_nNameStrRef = cTable.GetINTEntry(nRow, 1);
        m_pElements[nRow].m_nDescStrRef = cTable.GetINTEntry(nRow, 2);
        for (int nModifier = 0; nModifier < SPIRIT_ELEMENT_NUM_MODIFIERS; nModifier++)
        {
            m_pElements[nRow].m_aModifiers[nModifier] = (short)cTable.GetINTEntry(nRow, nModifier + 3);
        }
    }
}

void CSpiritTypes::LoadTypes()
{
    C2DA cTable("spirittypes", FALSE);

    m_nNumTypes = cTable.GetNumRows();
    m_pTypes = new CSpiritType[m_nNumTypes];
    for (int nRow = 0; nRow < m_nNumTypes; nRow++)
    {
        m_pTypes[nRow].m_nNameStrRef = cTable.GetINTEntry(nRow, 1);
        m_pTypes[nRow].m_nDescStrRef = cTable.GetINTEntry(nRow, 2);
    }
}
