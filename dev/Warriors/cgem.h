///////////////////////////////////////////////////////////////////////////////
//  cgem.h
//
//  The gems of the amulet.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CGEM_H_
#define _CGEM_H_

#include "exobase.h"
#include "exoresman.h"

class CPlayerCreature;
class CResGFF;
class CResStruct;

class CGem
{
public:
    CGem();
    CGem(int nGemId);
    virtual ~CGem();

    BOOL IsCombatOnly();
    int CheckIsUsed();
    void OnEquip(CPlayerCreature* pPlayer, int nSlot);
    void OnUnequip(CPlayerCreature* pPlayer, int nSlot);

    int m_nItemId;                          // +4
    int m_nGemId;                           // +8
    unsigned long m_nNameStrRef;            // +12
    unsigned char m_pReserved16[4];         // +16, not named yet
    CResRef m_cModel;                       // +20
    CExoString m_sName;                     // +36
    int m_nPrice;                           // +48
    unsigned char m_pReserved52[40];        // +52, not named yet
};

#endif
