#ifndef __SWGUIFADE_H__
#define __SWGUIFADE_H__

#include "swgui.h"
class CSWGuiManager;
class Vector;

class CSWGuiFade : public CSWGuiPanel
{
public:
    float m_fFadeStart;
    float m_fFadeLength;
    float m_fFadeElapsed;
    BOOL m_bFadeIn;
    CSWGuiLabel m_lblMessage;
    unsigned long m_nFadeTime;
    BOOL IsFadeDone();
    void SetFade(BOOL, float, float, Vector const&);
    virtual void Draw(float);
#ifndef _XBOX
    virtual CSWGuiControl* HitCheckMouse(int, int);
#else
    BOOL IsObscuring();
#endif
    void SetMsg(unsigned long);
    void ResetFade();
    CSWGuiFade(CSWGuiManager*);
};

#endif
