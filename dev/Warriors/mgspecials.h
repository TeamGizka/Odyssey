#ifndef _MGSPECIALS_H_
#define _MGSPECIALS_H_

#include "cgui.h"

///////////////////////////////////////////////////////////////////////////////
//  CMGSpecials
//
//  The special weapons and the score of the mini-game: the declaration the
//  mini-game needs.
///////////////////////////////////////////////////////////////////////////////

class CMGSpecials : public CGuiPanel
{
public:
    void Cycle(int nDirection);
    void SetIndices(int* pnIndices);
    void SetScore(int nScore);
    void SetHighScore(int nScore);
};

#endif
