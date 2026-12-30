#ifndef _CGUIHIDEREASONS_H_
#define _CGUIHIDEREASONS_H_

//
//
//
//
//
//

class CGuiHideReasons
{
public:
    BOOL IsHidden(unsigned int nReason = 0) { return nReason ? GetReasons() == nReason : GetReasons() != 0; }
    unsigned int GetReasons() { return m_nReasons; }

    unsigned int m_nReasons;
};

#endif
