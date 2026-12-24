#ifndef _CFLOATYPROGRESSBAR_H_
#define _CFLOATYPROGRESSBAR_H_

///////////////////////////////////////////////////////////////////////////////
//  cfloatyprogressbar.h
//
//  The floating health and chi bar over an object (56 bytes).
///////////////////////////////////////////////////////////////////////////////

#include "cfloatymanager.h"
#include "cfloatystorageelement.h"
#include "cpaneloneprogressbar.h"

class CFloatyProgressBarObject : public CFloatyObject
{
public:
    CFloatyProgressBarObject(CFloatyProgressBar& cConfig);
    virtual ~CFloatyProgressBarObject();
    virtual void Update(unsigned __int64 nTime);
    virtual void SetVisible(BOOL bVisible);
    virtual CGuiExtent& GetExtent();
    virtual void SetExtent(CGuiExtent& cExtent)
    {
        m_pProgressBar->SetExtent(cExtent);
    }

    void Config(CFloatyProgressBar& cConfig);

    CPanelOneProgressBar* m_pProgressBar;   // +40
    float m_fHeight;                        // +44
    CObjectId m_oidReserved48;              // +48, not named yet
};

#endif
