#ifndef _CGUIFLOATYTEXT_H_
#define _CGUIFLOATYTEXT_H_

///////////////////////////////////////////////////////////////////////////////
//  cguifloatytext.h
//
//  A label that floats over an object. The floating texts of the game are the
//  work of CFloatyManager (cfloatymanager.h); nothing is left of this one.
///////////////////////////////////////////////////////////////////////////////

#include "cguicontrol.h"

///////////////////////////////////////////////////////////////////////////////
//  CGuiFloatyText
///////////////////////////////////////////////////////////////////////////////
class CGuiFloatyText : public CGuiLabel
{
public:
    virtual void Update(float fElapsed);

    void CreateEntry(unsigned long nObject, const CExoString& sText, const Vector& vPosition, float fDuration);
    BOOL IncrementPosition();
};

#endif
