#ifndef _CPANELONEPROGRESSBAR_H_
#define _CPANELONEPROGRESSBAR_H_

///////////////////////////////////////////////////////////////////////////////
//  cpaneloneprogressbar.h
//
//  A floating panel with a health and a chi bar.
///////////////////////////////////////////////////////////////////////////////

#include "cfloatypanels.h"

class CPanelOneProgressBar : public CPanelFloaty
{
public:
    CPanelOneProgressBar(CManagerWarriors* pManager);

    CGuiProgressBar* GetChiBar() { return &m_pbChi; }
    void SetMaxValue(int nMaxValue);
    void SetCurValue(int nValue, float fTime);
    void SetHealthBarImage(CExoString sImage);

    CGuiProgressBar m_pbHealth;             // +216
    CGuiProgressBar m_pbChi;                // +772
};

#endif
