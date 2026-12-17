#ifndef _CGUIMANAGER_H_
#define _CGUIMANAGER_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CGuiManager
//
//  The interface screens: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

#define GUI_SOUND_HEAL_DENIED   13

class CGuiManager
{
public:
    void PlayGuiSound(char nSound);
};

#endif
