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
    virtual void GetInfo(int& nStyle, unsigned __int64& nEffectId, int& nAppearance, int& nLevel);
    virtual CTransformation* AsCTransformation() { return NULL; }

    unsigned __int64 GetEffectId() { return m_nEffectId; }

    int m_nReserved8;                       // +8, not named yet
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
    virtual void GetInfo(int& nStyle, unsigned __int64& nEffectId, int& nAppearance, int& nLevel);
    virtual CTransformation* AsCTransformation() { return this; }

    unsigned char m_pReserved24[8];         // +24, not named yet
    int m_nReserved32;                      // +32, not named yet
    int m_nReserved36;                      // +36, not named yet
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
    void ClearAllTransformations(int bKeepFirst);
    void AddTransformation(CTemporaryStyle* pStyle, int bKeepStyle);

    CExoArrayList<CTemporaryStyle*> m_lTransformations; // +0
};

#endif
