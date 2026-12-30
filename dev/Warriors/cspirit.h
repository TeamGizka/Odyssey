//
//
//
//
//
//

#ifndef _CSPIRIT_H_
#define _CSPIRIT_H_

#include <string.h>
#include "exobase.h"
#include "exoresman.h"

#define SPIRIT_ELEMENT_NUM_MODIFIERS 12

//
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

//
//
struct CSpiritTemplate
{
    CSpiritTemplate() { memset(this, 0, sizeof(*this)); }

    int m_nNameStrRef;
    int m_nDescStrRef;
    int m_nLongDescStrRef;
    int m_nType;
    CResRef m_cIcon;
    CResRef m_cEmptyPic;
    CResRef m_cFilledPic;
    int m_anColumns[23];
//
//
//
//
//
//
//
//
//
//
//
//
//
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

//
struct CSpiritElement
{
    CSpiritElement() { memset(this, 0, sizeof(*this)); }

    STRREF m_nNameStrRef;
    STRREF m_nDescStrRef;
    short m_aModifiers[SPIRIT_ELEMENT_NUM_MODIFIERS];
};

//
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
