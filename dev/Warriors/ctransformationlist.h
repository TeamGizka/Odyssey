#ifndef _CTRANSFORMATIONLIST_H_
#define _CTRANSFORMATIONLIST_H_

#include "exobase.h"

class CTransformation;

//
//
//
//
//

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

    int m_nNewStyle;                        // +8
    int m_nStyle;                           // +12
    unsigned __int64 m_nEffectId;           // +16
};

//
//
//
//
//
//

class CTransformation : public CTemporaryStyle
{
public:
    CTransformation()
    {
        m_nNewAppearance = -1;
        m_nNewLevel = -1;
        m_nPreviousAppearance = -1;
        m_nPreviousLevel = -1;
        m_nTransformation = 0;
        m_nFlags = 0;
    }
    virtual void GetInfo(int& nStyle, unsigned __int64& nEffectId, int& nAppearance, int& nLevel);
    virtual CTransformation* AsCTransformation() { return this; }

    int m_nNewAppearance;                   // +24
    int m_nNewLevel;                        // +28
    int m_nPreviousAppearance;              // +32
    int m_nPreviousLevel;                   // +36
    int m_nTransformation;                  // +40
    int m_nFlags;                           // +44
};

//
//
//
//
//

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
