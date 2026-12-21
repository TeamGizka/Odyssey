#ifndef _MGTIMELINE_H_
#define _MGTIMELINE_H_

#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  CMGTimeLine: the declaration the enemies need.
///////////////////////////////////////////////////////////////////////////////

class CMGTimeLine
{
public:
    void Reset();
    static Vector GeneratePosition(int nPosition, float fOffset);

    unsigned char m_pReserved0[4];          // +0, its size is not attested yet
};

#endif
