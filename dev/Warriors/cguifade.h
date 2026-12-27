#ifndef _CGUIFADE_H_
#define _CGUIFADE_H_

#include "cgui.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  CGuiFade
//
//  The full screen fade to and from a colour.
///////////////////////////////////////////////////////////////////////////////
class CGuiFade : public CGuiPanel
{
public:
    CGuiFade(CManagerWarriors* pManager);
    virtual ~CGuiFade()
    {
    }
    virtual void Draw(float fElapsed);
    virtual void Update(float fElapsed);

    void SetFade(BOOL bFadeIn, float fFadeStart, float fFadeLength, Vector vColor);
    void FadeOutAndIn(float fFadeStart, float fFadeLength, Vector vColor);
    BOOL IsFadeDone();
    void ResetFade();

    float m_fFadeStart;
    float m_fFadeLength;
    float m_fFadeElapsed;
    BOOL m_bFadeIn;
    BOOL m_bFadeOutAndIn;
    unsigned long m_nFadeTime;
};

#endif
