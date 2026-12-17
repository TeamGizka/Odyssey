#ifndef _CCOMBATADVANIMQUEUE_H_
#define _CCOMBATADVANIMQUEUE_H_

///////////////////////////////////////////////////////////////////////////////
//  CCombatAdvAnimQueue
//
//  The queue of combat animations ahead of the one playing (712 bytes): the
//  declaration the combat AI needs.
///////////////////////////////////////////////////////////////////////////////

class CCombatAdvAnimQueue
{
public:
    int GetTypeOnQueue(int nType);

    unsigned char m_pReserved0[712];        // +0, not named yet
};

#endif
