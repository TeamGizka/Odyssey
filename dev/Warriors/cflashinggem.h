#ifndef _CFLASHINGGEM_H_
#define _CFLASHINGGEM_H_

#include "cguicontrol.h"
#include "cpanelingameloop.h"

///////////////////////////////////////////////////////////////////////////////
//  cflashinggem.h
//
//  A gem button that flashes for a while when it is chosen.
///////////////////////////////////////////////////////////////////////////////

// How long a chosen gem flashes, in seconds
#define FLASHING_GEM_FLASH_TIME     2.0f

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

///////////////////////////////////////////////////////////////////////////////
//  CFlashingGem
///////////////////////////////////////////////////////////////////////////////
class CFlashingGem : public CGuiButton_OverlayHilite
{
public:
    CFlashingGem()
    {
        m_fFlashTime = -1.0f;
    }

    virtual void Draw(float fElapsed)
    {
        CGuiButton_OverlayHilite::Draw(fElapsed);
        if (m_fFlashTime > 0.0f)
        {
            EXOWARNING(m_cFlash.m_cExtent.m_nWidth > 0, NULL);
            m_fFlashTime -= fElapsed;
            m_cFlash.Draw(fElapsed);
        }
    }

    float m_fFlashTime;                     // +708
    CGuiBorder m_cFlash;                    // +712
};

#endif
