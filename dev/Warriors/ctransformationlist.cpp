///////////////////////////////////////////////////////////////////////////////
//  ctransformationlist.cpp
//
//  The transformations and temporary styles of a creature, newest last.
///////////////////////////////////////////////////////////////////////////////

#include "../Math3D/math3d.h"
#include "ctransformationlist.h"

// PC 0x00470F20
void CTransformationList::AddTransformation(CTemporaryStyle* pStyle, BOOL bKeepStyle)
{
    if (bKeepStyle && m_lTransformations.num > 0)
    {
        pStyle->m_nStyle = GetCurrentTransformation()->m_nStyle;
    }
    m_lTransformations.Add(pStyle);
}

// PC 0x00470E70
CTemporaryStyle* CTransformationList::GetCurrentTransformation()
{
    CTemporaryStyle* pStyle = NULL;
    if (m_lTransformations.num > 0)
    {
        pStyle = m_lTransformations[m_lTransformations.num - 1];
    }
    return pStyle;
}

void CTransformationList::ClearCurrentTransformation()
{
    if (m_lTransformations.num > 0)
    {
        int nLast = m_lTransformations.num - 1;
        delete m_lTransformations[nLast];
        m_lTransformations.DelIndex(nLast);
    }
}

// PC 0x00470EB0
void CTransformationList::ClearAllTransformations(BOOL bKeepFirst)
{
    int nCount = m_lTransformations.num;
    if (bKeepFirst)
    {
        nCount--;
    }
    for (int i = nCount; i >= 0; i--)
    {
        ClearCurrentTransformation();
    }
}

// PC 0x00470E10
void CTemporaryStyle::GetInfo(int& nStyle, unsigned __int64& nEffectId, int& nAppearance, int& nLevel)
{
    nStyle = m_nStyle;
    nEffectId = m_nEffectId;
    nAppearance = -1;
    nLevel = -1;
}

// PC 0x00470E40
void CTransformation::GetInfo(int& nStyle, unsigned __int64& nEffectId, int& nAppearance, int& nLevel)
{
    nStyle = m_nStyle;
    nEffectId = m_nEffectId;
    nAppearance = m_nPreviousAppearance;
    nLevel = m_nPreviousLevel;
}
