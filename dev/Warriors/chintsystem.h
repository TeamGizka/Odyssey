#ifndef _CHINTSYSTEM_H_
#define _CHINTSYSTEM_H_

#include "exobase.h"

class CHint;

///////////////////////////////////////////////////////////////////////////////
//  chintsystem.h
//
//  The hints that wait to be shown, one after the other. The queue is shared,
//  the object itself holds nothing.
///////////////////////////////////////////////////////////////////////////////

class CHintSystem
{
public:
    CHintSystem();
    virtual ~CHintSystem();

    void Clean();
    void Update(float fElapsed);
    void AddToQueue(CHint* pHint);
    void RemoveFromQueue(CHint* pHint);

    static CExoArrayList<CHint*> m_HintQueue;
};

#endif
