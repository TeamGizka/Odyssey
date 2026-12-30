///////////////////////////////////////////////////////////////////////////////
//  cspirit.cpp
//
//  Loads the tables of the spirits.
///////////////////////////////////////////////////////////////////////////////

#include "cspirit.h"
#include "exo2da.h"

#define SPIRITMOVES_COLUMN_NAMEREF                      1
#define SPIRITMOVES_COLUMN_DESC                         2
#define SPIRITMOVES_COLUMN_LONGDESC                     3
#define SPIRITMOVES_COLUMN_TYPE                         4
#define SPIRITMOVES_COLUMN_BODYMODATTACKER              5
#define SPIRITMOVES_COLUMN_BODYMODDEFENDER              6
#define SPIRITMOVES_COLUMN_MINDMODATTACKER              7
#define SPIRITMOVES_COLUMN_MINDMODDEFENDER              8
#define SPIRITMOVES_COLUMN_SPIRITMODATTACKER            9
#define SPIRITMOVES_COLUMN_SPIRITMODDEFENDER            10
#define SPIRITMOVES_COLUMN_HITPOINTSMODATTACKER         11
#define SPIRITMOVES_COLUMN_HITPOINTSMODDEFENDER         12
#define SPIRITMOVES_COLUMN_SECONDSIGHTPOINTSMODATTACKER 13
#define SPIRITMOVES_COLUMN_SECONDSIGHTPOINTSMODDEFENDER 14
#define SPIRITMOVES_COLUMN_CHIPOINTSMODATTACKER         15
#define SPIRITMOVES_COLUMN_CHIPOINTSMODDEFENDER         16
#define SPIRITMOVES_COLUMN_SPEED                        17

#define SPIRITELEMENTS_COLUMN_NAMEREF                   1
#define SPIRITELEMENTS_COLUMN_DESC                      2
#define SPIRITELEMENTS_COLUMN_MODIFIERS                 3

void CSpiritMoves::LoadMoves()
{
    C2DA cTable("spiritMoves", FALSE);

    m_nNumMoves = cTable.GetNumRows();
    m_pMoves = new CSpiritMove[m_nNumMoves];
    for (int nRow = 0; nRow < m_nNumMoves; nRow++)
    {
        m_pMoves[nRow].m_nNameStrRef = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_NAMEREF);
        m_pMoves[nRow].m_nDescStrRef = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_DESC);
        m_pMoves[nRow].m_nLongDescStrRef = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_LONGDESC);
        m_pMoves[nRow].m_nType = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_TYPE);
        m_pMoves[nRow].m_nBodyModAttacker = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_BODYMODATTACKER);
        m_pMoves[nRow].m_nBodyModDefender = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_BODYMODDEFENDER);
        m_pMoves[nRow].m_nMindModAttacker = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_MINDMODATTACKER);
        m_pMoves[nRow].m_nMindModDefender = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_MINDMODDEFENDER);
        m_pMoves[nRow].m_nSpiritModAttacker = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_SPIRITMODATTACKER);
        m_pMoves[nRow].m_nSpiritModDefender = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_SPIRITMODDEFENDER);
        m_pMoves[nRow].m_nHitPointsModAttacker = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_HITPOINTSMODATTACKER);
        m_pMoves[nRow].m_nHitPointsModDefender = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_HITPOINTSMODDEFENDER);
        m_pMoves[nRow].m_nSecondSightPointsModAttacker = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_SECONDSIGHTPOINTSMODATTACKER);
        m_pMoves[nRow].m_nSecondSightPointsModDefender = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_SECONDSIGHTPOINTSMODDEFENDER);
        m_pMoves[nRow].m_nChiPointsModAttacker = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_CHIPOINTSMODATTACKER);
        m_pMoves[nRow].m_nChiPointsModDefender = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_CHIPOINTSMODDEFENDER);
        m_pMoves[nRow].m_nSpeed = cTable.GetINTEntry(nRow, SPIRITMOVES_COLUMN_SPEED);
    }
}

void CSpiritTemplates::LoadTemplates()
{
    C2DA cTable("spirits", FALSE);

    m_nNumTemplates = cTable.GetNumRows();
    m_pTemplates = new CSpiritTemplate[m_nNumTemplates];
    for (int nRow = 0; nRow < m_nNumTemplates; nRow++)
    {
        m_pTemplates[nRow].m_nNameStrRef = cTable.GetINTEntry(nRow, 1);
        m_pTemplates[nRow].m_nDescStrRef = cTable.GetINTEntry(nRow, 2);
        m_pTemplates[nRow].m_nLongDescStrRef = cTable.GetINTEntry(nRow, 3);

        CExoString sImage;
        cTable.GetCExoStringEntry(nRow, 5, &sImage);
        m_pTemplates[nRow].m_cIcon = sImage;
        cTable.GetCExoStringEntry(nRow, 6, &sImage);
        m_pTemplates[nRow].m_cEmptyPic = sImage;
        cTable.GetCExoStringEntry(nRow, 7, &sImage);
        m_pTemplates[nRow].m_cFilledPic = sImage;

        m_pTemplates[nRow].m_anColumns[0] = cTable.GetINTEntry(nRow, 8);
        m_pTemplates[nRow].m_anColumns[1] = cTable.GetINTEntry(nRow, 9);
        m_pTemplates[nRow].m_anColumns[2] = cTable.GetINTEntry(nRow, 10);
        m_pTemplates[nRow].m_anColumns[3] = cTable.GetINTEntry(nRow, 11);
        m_pTemplates[nRow].m_anColumns[4] = cTable.GetINTEntry(nRow, 12);
        m_pTemplates[nRow].m_anColumns[5] = cTable.GetINTEntry(nRow, 13);
        m_pTemplates[nRow].m_anColumns[6] = cTable.GetINTEntry(nRow, 14);
        m_pTemplates[nRow].m_anColumns[7] = cTable.GetINTEntry(nRow, 15);
        m_pTemplates[nRow].m_anColumns[8] = cTable.GetINTEntry(nRow, 16);
        m_pTemplates[nRow].m_anColumns[9] = cTable.GetINTEntry(nRow, 17);
        m_pTemplates[nRow].m_anColumns[10] = cTable.GetINTEntry(nRow, 18);
        m_pTemplates[nRow].m_anColumns[11] = cTable.GetINTEntry(nRow, 19);
        m_pTemplates[nRow].m_anColumns[12] = cTable.GetINTEntry(nRow, 20);
        m_pTemplates[nRow].m_anColumns[13] = cTable.GetINTEntry(nRow, 21);
        m_pTemplates[nRow].m_anColumns[14] = cTable.GetINTEntry(nRow, 22);
        m_pTemplates[nRow].m_anColumns[15] = cTable.GetINTEntry(nRow, 23);
        m_pTemplates[nRow].m_anColumns[16] = cTable.GetINTEntry(nRow, 24);
        m_pTemplates[nRow].m_anColumns[17] = cTable.GetINTEntry(nRow, 25);
        m_pTemplates[nRow].m_anColumns[18] = cTable.GetINTEntry(nRow, 26);
        m_pTemplates[nRow].m_anColumns[19] = cTable.GetINTEntry(nRow, 27);
        m_pTemplates[nRow].m_anColumns[20] = cTable.GetINTEntry(nRow, 28);
        m_pTemplates[nRow].m_anColumns[21] = cTable.GetINTEntry(nRow, 29);
        m_pTemplates[nRow].m_anColumns[22] = cTable.GetINTEntry(nRow, 30);
    }
}

void CSpiritElements::LoadElements()
{
    C2DA cTable("spiritelements", FALSE);

    m_nNumElements = cTable.GetNumRows();
    m_pElements = new CSpiritElement[m_nNumElements];
    for (int nRow = 0; nRow < m_nNumElements; nRow++)
    {
        m_pElements[nRow].m_nNameStrRef = cTable.GetINTEntry(nRow, SPIRITELEMENTS_COLUMN_NAMEREF);
        m_pElements[nRow].m_nDescStrRef = cTable.GetINTEntry(nRow, SPIRITELEMENTS_COLUMN_DESC);
        for (int nModifier = 0; nModifier < SPIRIT_ELEMENT_NUM_MODIFIERS; nModifier++)
        {
            m_pElements[nRow].m_aModifiers[nModifier] = (short)cTable.GetINTEntry(nRow, nModifier + SPIRITELEMENTS_COLUMN_MODIFIERS);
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
