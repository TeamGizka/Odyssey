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

    int m_nNameStrRef;                      // column 1
    int m_nDescStrRef;                      // column 2
    int m_nLongDescStrRef;                  // column 3
    int m_nType;                            // never read from the table
    CResRef m_cIcon;                        // column 5
    CResRef m_cEmptyPic;                    // column 6
    CResRef m_cFilledPic;                   // column 7
    int m_anColumns[23];                     // columns 8 to 30
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
