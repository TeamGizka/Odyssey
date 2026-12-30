///////////////////////////////////////////////////////////////////////////////
//  cspirit.h
//
//  The tables of the spirits: their moves, the spirits, the elements they
//  belong to and their types.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CSPIRIT_H_
#define _CSPIRIT_H_

#include <string.h>
#include "exobase.h"
#include "exoresman.h"

#define SPIRIT_ELEMENT_NUM_MODIFIERS 12

// A row of spiritmoves.2da
struct CSpiritMove
{
    CSpiritMove() { memset(this, 0, sizeof(*this)); }

    STRREF m_nNameStrRef;
    STRREF m_nDescStrRef;
    STRREF m_nLongDescStrRef;
    int m_nType;
    int m_nBodyModAttacker;
    int m_nBodyModDefender;
    int m_nMindModAttacker;
    int m_nMindModDefender;
    int m_nSpiritModAttacker;
    int m_nSpiritModDefender;
    int m_nHitPointsModAttacker;
    int m_nHitPointsModDefender;
    int m_nSecondSightPointsModAttacker;
    int m_nSecondSightPointsModDefender;
    int m_nChiPointsModAttacker;
    int m_nChiPointsModDefender;
    int m_nSpeed;
};

// A row of the older, wider spirits.2da: no copy of that table is known, so
// its columns have no names
struct CSpiritTemplate
{
    CSpiritTemplate() { memset(this, 0, sizeof(*this)); }

    int m_nReserved0;                       // column 1
    int m_nReserved4;                       // column 2
    int m_nReserved8;                       // column 3
    int m_nReserved12;                      // never read from the table
    CResRef m_cReserved16;                  // column 5
    CResRef m_cReserved32;                  // column 6
    CResRef m_cReserved48;                  // column 7
    int m_nReserved64;                       // column 8
    int m_nReserved68;                       // column 9
    int m_nReserved72;                       // column 10
    int m_nReserved76;                       // column 11
    int m_nReserved80;                       // column 12
    int m_nReserved84;                       // column 13
    int m_nReserved88;                       // column 14
    int m_nReserved92;                       // column 15
    int m_nReserved96;                       // column 16
    int m_nReserved100;                      // column 17
    int m_nReserved104;                      // column 18
    int m_nReserved108;                      // column 19
    int m_nReserved112;                      // column 20
    int m_nReserved116;                      // column 21
    int m_nReserved120;                      // column 22
    int m_nReserved124;                      // column 23
    int m_nReserved128;                      // column 24
    int m_nReserved132;                      // column 25
    int m_nReserved136;                      // column 26
    int m_nReserved140;                      // column 27
    int m_nReserved144;                      // column 28
    int m_nReserved148;                      // column 29
    int m_nReserved152;                      // column 30
};

// A row of spiritelements.2da
struct CSpiritElement
{
    CSpiritElement() { memset(this, 0, sizeof(*this)); }

    STRREF m_nNameStrRef;
    STRREF m_nDescStrRef;
    short m_aModifiers[SPIRIT_ELEMENT_NUM_MODIFIERS];
};

// A row of spirittypes.2da
struct CSpiritType
{
    CSpiritType() { memset(this, 0, sizeof(*this)); }

    STRREF m_nNameStrRef;
    STRREF m_nDescStrRef;
};

class CSpiritMoves
{
public:
    void LoadMoves();

    int m_nNumMoves;
    CSpiritMove* m_pMoves;
};

class CSpiritTemplates
{
public:
    void LoadTemplates();

    int m_nNumTemplates;
    CSpiritTemplate* m_pTemplates;
};

class CSpiritElements
{
public:
    void LoadElements();

    int m_nNumElements;
    CSpiritElement* m_pElements;
};

class CSpiritTypes
{
public:
    void LoadTypes();

    int m_nNumTypes;
    CSpiritType* m_pTypes;
};

#endif
