#ifndef _CMINIGAME_H_
#define _CMINIGAME_H_

///////////////////////////////////////////////////////////////////////////////
//  CMiniGame
//
//  The flying mini-game: the declaration the panels need.
///////////////////////////////////////////////////////////////////////////////

class CMiniGame
{
public:
    unsigned char m_pReserved0[984];        // +0, not named yet
    unsigned char m_bReserved984;           // +984, not named yet
    unsigned char m_pReserved985[173831];   // +985, not named yet
    bool m_bFromMenu;                       // +174816
};

#endif
