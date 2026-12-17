#ifndef _CPANELMESSAGE_H_
#define _CPANELMESSAGE_H_

#include "cgui.h"
#include "cguimanager.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelMessage
//
//  The review of the messages of the game (5572 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelMessage : public CGuiPanel
{
public:
    CPanelMessage(CManagerWarriors* pManager);

    unsigned char m_pReserved212[5360];     // +212, not written yet
};

inline void CManagerWarriors::ShowMessagePanel()
{
    m_pPanel124 = new CPanelMessage(this);
    AddPanel(m_pPanel124, TRUE, TRUE);
}

#endif
