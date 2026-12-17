#ifndef _PATHFIND_H_
#define _PATHFIND_H_

#include "exobase.h"

class CCreature;

///////////////////////////////////////////////////////////////////////////////
//  CPathInfo
//
//  The path a creature walks: the declaration the creature needs (76 bytes);
//  members not declared yet.
///////////////////////////////////////////////////////////////////////////////

class CPathInfo
{
public:
    CPathInfo();
    ~CPathInfo();

    unsigned char m_pData[72];
    CCreature* m_pCreature;                 // +72
};

#endif
