#ifndef _MGSPECIALS_H_
#define _MGSPECIALS_H_

#include "cgui.h"
#include "cguicontrol.h"

#define MGSPECIALS_NUM                  3

///////////////////////////////////////////////////////////////////////////////
//  CMGSpecials
//
//  The special weapons and the score of the mini-game: the declaration the
//  mini-game needs.
///////////////////////////////////////////////////////////////////////////////

class CMGSpecials : public CGuiPanel
{
public:
    CMGSpecials(CGuiManager* pManager);

    void Cycle(int nDirection);
    void SetIndices(int* pnIndices);
    void SetScore(int nScore);
    void SetHighScore(int nScore);

    CGuiLabel m_albSpecial[MGSPECIALS_NUM]; // +212
    CGuiLabel m_lblName;                    // +1700, of the current special
    CGuiLabel m_lblHighScoreTitle;          // +2196
    CGuiLabel m_lblHighScoreTitleShadow;    // +2692
    CGuiLabel m_lblHighScore;               // +3188
    CGuiLabel m_lblHighScoreShadow;         // +3684
    CGuiLabel m_lblScore;                   // +4180
    CGuiLabel m_lblScoreShadow;             // +4676
    CGuiExtent m_acExtent[MGSPECIALS_NUM];  // +5172, the places on the screen, the current special first
    int m_anPositions[MGSPECIALS_NUM];      // +5220, the place of each special
    int m_anIndices[MGSPECIALS_NUM];        // +5232, the weapon of each special
    int m_nCurrent;                         // +5244
    int m_nNumSpecials;                     // +5248
    int m_nHighScore;                       // +5252
};

#endif
