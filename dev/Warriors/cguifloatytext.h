#ifndef _CGUIFLOATYTEXT_H_
#define _CGUIFLOATYTEXT_H_

//
//
//
//
//
//

#include "cguicontrol.h"

//
//
//
class CGuiFloatyText : public CGuiLabel
{
public:
    virtual void Update(float fElapsed);

    void CreateEntry(unsigned long nObject, const CExoString& sText, const Vector& vPosition, float fDuration);
    BOOL IncrementPosition();
};

#endif
