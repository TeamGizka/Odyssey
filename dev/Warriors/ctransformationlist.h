#ifndef _CTRANSFORMATIONLIST_H_
#define _CTRANSFORMATIONLIST_H_

#include "exobase.h"

class CTransformation;

///////////////////////////////////////////////////////////////////////////////
//  CTemporaryStyle
//
//  A style a creature holds for a time: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

class CTemporaryStyle
{
public:
    virtual void GetInfo(int& nStyle, unsigned __int64& nEndTime, int& nDuration, int& nLevel);
    virtual CTransformation* AsCTransformation() { return NULL; }

    unsigned char m_pReserved4[8];          // +4, not named yet
    int m_nStyle;                           // +12
    unsigned __int64 m_nEffectId;           // +16, the effect that keeps the style on
};

///////////////////////////////////////////////////////////////////////////////
//  CTransformation
//
//  A temporary style that changes the creature into another (row of
//  transformation.2da).
///////////////////////////////////////////////////////////////////////////////

class CTransformation : public CTemporaryStyle
{
public:
    virtual CTransformation* AsCTransformation() { return this; }

    unsigned char m_pReserved24[16];        // +24, not named yet
    int m_nAppearance;                      // +40
};

///////////////////////////////////////////////////////////////////////////////
//  CTransformationList
//
//  The temporary styles of a creature, the current one last.
///////////////////////////////////////////////////////////////////////////////

class CTransformationList
{
public:
    CTemporaryStyle* GetCurrentTransformation();
    void ClearAllTransformations(int bKeepCurrent);
    void AddTransformation(CTemporaryStyle* pStyle, int bReplace);

    CExoArrayList<CTemporaryStyle*> m_lTransformations; // +0
};

#endif
