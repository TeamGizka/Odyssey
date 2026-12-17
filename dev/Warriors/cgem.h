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

    int m_nItemId;                          // +4
    int m_nGemId;                           // +8
    unsigned char m_pReserved12[8];         // +12, not named yet
    CResRef m_cModel;                       // +20
    CExoString m_sName;                     // +36
    unsigned char m_pReserved48[44];        // +48, not named yet
};

#endif
