#ifndef _CGAMEPAUSE_H_
#define _CGAMEPAUSE_H_

///////////////////////////////////////////////////////////////////////////////
//  cgamepause.h
//
//  Pauses the game while it lives (counted: the game runs again when the last
//  one goes). The declaration the interface needs.
///////////////////////////////////////////////////////////////////////////////

class CGamePause
{
public:
    CGamePause();
    virtual ~CGamePause();

    static int m_nRefCount;
};

#endif
