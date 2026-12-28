///////////////////////////////////////////////////////////////////////////////
//  cguifloatytext.cpp
//
//  A label that floats over an object, emptied when CFloatyManager took over.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "cguifloatytext.h"

void CGuiFloatyText::CreateEntry(unsigned long nObject, const CExoString& sText, const Vector& vPosition, float fDuration)
{
}

BOOL CGuiFloatyText::IncrementPosition()
{
    return TRUE;
}

void CGuiFloatyText::Update(float fElapsed)
{
}
