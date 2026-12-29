#ifndef _CGUIHIDEREASONS_H_
#define _CGUIHIDEREASONS_H_

///////////////////////////////////////////////////////////////////////////////
//  CGuiHideReasons
//
//  Why a group of interface elements is hidden, one bit per reason: the panels
//  of the game screen and the floating texts.
///////////////////////////////////////////////////////////////////////////////

class CGuiHideReasons
{
public:
    BOOL IsHidden(unsigned int nReason = 0) { return nReason ? GetReasons() == nReason : GetReasons() != 0; }
    unsigned int GetReasons() { return m_nReasons; }

    unsigned int m_nReasons;
};

#endif
