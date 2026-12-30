#ifndef _CFLOATYCONFIG_H_
#define _CFLOATYCONFIG_H_

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"
#include "exoresman.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  cfloatyconfig.h
//
//  What a floating element is made from: a text, an image or a progress bar.
///////////////////////////////////////////////////////////////////////////////

#define FLOATY_CONFIG_TEXT          1
#define FLOATY_CONFIG_IMAGE         2
#define FLOATY_CONFIG_PROGRESSBAR   3

class CFloatyConfigBase
{
public:
    CFloatyConfigBase()
        : m_nType(0), m_fDuration(0.0f), m_fStartHeight(0.0f), m_fEndHeight(0.0f), m_fFanX(0.0f), m_nReserved20(0),
          m_pObject(NULL), m_nID(0), m_sHook("camerahook"), m_nElement(0)
    {
    }

    float GetStartHeight()
    {
        return m_fStartHeight;
    }
    float GetDuration()
    {
        return m_fDuration;
    }
    CExoString GetHook()
    {
        return m_sHook;
    }
    void UseFanX(BOOL bFan);
    // PC 0x0046F100
    void SetHook(CExoString sHook) { m_sHook = sHook; }

    int m_nType;                            // +0, the kind of element (1 text, 2 image, 3 progress bar)
    float m_fDuration;                      // +4
    float m_fStartHeight;                         // +8, the start height
    float m_fEndHeight;                        // +12, the end height
    float m_fFanX;                          // +16
    int m_nReserved20;                      // +20, not named yet
    CGameObject* m_pObject;                 // +24
    int m_nID;                              // +28
    CExoString m_sHook;                     // +32, "camerahook"
    unsigned int m_nElement;                // +44, the managed element's ID

    static int m_eFanX;
};

class CFloatyText : public CFloatyConfigBase
{
public:
    CFloatyText();

    void SetText(unsigned long nStrRef);
    CExoString GetText()
    {
        return m_sText;
    }
    CExoString GetImage()
    {
        return m_sImage;
    }
    void SetImage(CExoString sImage)
    {
        m_sImage = sImage;
    }

    CExoString m_sText;                     // +48
    CExoString m_sImage;                    // +60
    int m_nReserved72;                      // +72, not named yet
    Vector m_vColor;                        // +76
};

class CFloatyImage : public CFloatyConfigBase
{
public:
    CFloatyImage();

    CResRef m_cImage;                       // +48
    int m_nWidth;                           // +64
    int m_nHeight;                          // +68
};

class CFloatyProgressBar : public CFloatyConfigBase
{
public:
    CFloatyProgressBar();

    int m_nReserved48;                      // +48, not named yet
    int m_nMaximum;                         // +52
};

#endif
