#ifndef _CPANELLOAD_H_
#define _CPANELLOAD_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CPanelLoad
//
//  The load game panel: the declaration the other panels need.
///////////////////////////////////////////////////////////////////////////////

class CPanelLoad : public CGuiPanel
{
public:
    unsigned char m_pReserved212[10748];    // +212, not named yet
    bool m_bInGame;                         // +10960, cleared when opened from the main menu
};

#endif
