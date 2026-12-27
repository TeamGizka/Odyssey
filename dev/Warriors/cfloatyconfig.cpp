///////////////////////////////////////////////////////////////////////////////
//  cfloatyconfig.cpp
//
//  What a floating element is made from: a text, an image or a progress bar.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exotlktable.h"
#include "cfloatymanager.h"
#include "cappbase.h"
#include "cwartlktable.h"

// The offsets the texts take in turn, so that they do not cover each other.
enum FloatyFanX
{
    FLOATY_FAN_X_CENTER,
    FLOATY_FAN_X_LEFT,
    FLOATY_FAN_X_RIGHT,
    FLOATY_FAN_X_FAR_LEFT,
    FLOATY_FAN_X_FAR_RIGHT,
    NUM_FLOATY_FAN_X
};

int CFloatyConfigBase::m_eFanX;

// PC 0x00518650
void CFloatyConfigBase::UseFanX(BOOL bFan)
{
    if (!bFan)
    {
        m_fFanX = 0.0f;
        return;
    }
    switch (m_eFanX)
    {
        case FLOATY_FAN_X_FAR_LEFT:
            m_fFanX = -20.0f;
            break;
        case FLOATY_FAN_X_LEFT:
            m_fFanX = -10.0f;
            break;
        case FLOATY_FAN_X_CENTER:
            m_fFanX = 0.0f;
            break;
        case FLOATY_FAN_X_RIGHT:
            m_fFanX = 10.0f;
            break;
        case FLOATY_FAN_X_FAR_RIGHT:
            m_fFanX = 20.0f;
            break;
    }
    m_eFanX = (m_eFanX + 1) % NUM_FLOATY_FAN_X;
}

// PC 0x00518800
CFloatyText::CFloatyText()
{
    m_nType = FLOATY_CONFIG_TEXT;
    m_vColor = Vector(1.0f, 1.0f, 1.0f);
}

// PC 0x005186D0
void CFloatyText::SetText(unsigned int nStrRef)
{
    CExoString sText = g_pAppBase->GetTlkTable()->GetSimpleString(nStrRef, TRUE, 0);
    m_sText = sText;
}

// PC 0x00518750
CFloatyImage::CFloatyImage()
{
    m_nType = FLOATY_CONFIG_IMAGE;
}

// PC 0x005187C0
CFloatyProgressBar::CFloatyProgressBar()
{
    m_nType = FLOATY_CONFIG_PROGRESSBAR;
}
