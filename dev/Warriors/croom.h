#ifndef _CROOM_H_
#define _CROOM_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CRoom
//
//  One room of an area: the declaration the interface needs.
///////////////////////////////////////////////////////////////////////////////
class CRoom
{
public:
    CRoom();
    virtual ~CRoom();

    int FakePreDestruct();

    unsigned char m_pReserved4[432];        // +4, not named yet
};

#endif
