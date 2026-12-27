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
    CTemporaryStyle()
    {
        m_nNewStyle = -1;
        m_nStyle = -1;
        m_nEffectId = 0;
    }
    virtual void GetInfo(int& nStyle, unsigned __int64& nEffectId, int& nAppearance, int& nLevel);
    virtual CTransformation* AsCTransformation() { return NULL; }

    unsigned __int64 GetEffectId() { return m_nEffectId; }
    void SetEffectId(unsigned __int64 nEffectId) { m_nEffectId = nEffectId; }

    int m_nNewStyle;                       // +8, the style it brings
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
    CTransformation()
    {
        m_nNewAppearance = -1;
        m_nReserved28 = -1;
        m_nPreviousAppearance = -1;
        m_nPreviousLevel = -1;
        m_nTransformation = 0;
        m_nReserved44 = 0;
    }
    virtual void GetInfo(int& nStyle, unsigned __int64& nEffectId, int& nAppearance, int& nLevel);
    virtual CTransformation* AsCTransformation() { return this; }

    int m_nNewAppearance;                   // +24
    int m_nReserved28;                      // +28, not named yet
    int m_nPreviousAppearance;              // +32
    int m_nPreviousLevel;                   // +36
    int m_nTransformation;                  // +40, row of transformation.2da
    int m_nReserved44;                      // +44, not named yet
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
    void ClearAllTransformations(BOOL bKeepFirst);
    void AddTransformation(CTemporaryStyle* pStyle, BOOL bKeepStyle);
    void ClearCurrentTransformation();

    CExoArrayList<CTemporaryStyle*> m_lTransformations; // +0
};

#endif
