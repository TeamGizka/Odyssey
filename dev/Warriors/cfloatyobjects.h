#ifndef _CFLOATYOBJECTS_H_
#define _CFLOATYOBJECTS_H_

#include "exobase.h"
#include "cobjectid.h"
#include "cguidrawable.h"
#include "cfloatyconfig.h"
#include "cpanelonelabel.h"
#include "cpanellabelandicon.h"
#include "cpaneloneprogressbar.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CFloatyObject
//
//  One floating element over an object: a text or a progress bar (40 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFloatyObject
{
public:
    CFloatyObject(CGameObject* pObject)
        : m_nID(0), m_nEndTime(0xFFFFFFFFFFFFFFFF), m_pObject(pObject)
    {
    }
    virtual ~CFloatyObject()
    {
    }
    virtual BOOL IsAlive()
    {
        return m_nEndTime != 0;
    }
    virtual void Update(unsigned __int64 nTime)
    {
    }
    virtual void SetVisible(BOOL bVisible)
    {
    }
    CExoString GetHook()
    {
        return m_sHook;
    }
    CGameObject* GetGameObject()
    {
        return m_pObject;
    }
    unsigned __int64 GetEndTime()
    {
        return m_nEndTime;
    }
    void SetHook(CExoString sHook)
    {
        m_sHook = sHook;
    }
    virtual CGuiExtent& GetExtent() = 0;
    virtual void SetExtent(CGuiExtent& cExtent) = 0;

    unsigned int m_nID;                     // +8
    unsigned __int64 m_nEndTime;            // +16
    CExoString m_sHook;                     // +24, the part of the model it hangs on
    CGameObject* m_pObject;                 // +36
};

///////////////////////////////////////////////////////////////////////////////
//  CFloatyLabel
//
//  A floating text, with or without an icon, or a floating image (64 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFloatyLabel : public CFloatyObject
{
public:
    CFloatyLabel(CFloatyText& cConfig);
    CFloatyLabel(CFloatyImage& cConfig);
    virtual ~CFloatyLabel();
    virtual void Update(unsigned __int64 nTime);
    void MoveZ(Vector* pvPosition, unsigned __int64 nTime);
    virtual void SetVisible(BOOL bVisible);
    virtual CGuiExtent& GetExtent();
    virtual void SetExtent(CGuiExtent& cExtent);

    void Config(CFloatyText& cConfig);
    void Config(CFloatyImage& cConfig);
    void SetText(const CExoString& sText, Vector vColor);
    void SetImage(CResRef cImage, int nWidth, int nHeight)
    {
        if (m_pOneLabel)
        {
            m_pOneLabel->SetImage(cImage, nWidth, nHeight);
        }
    }

    CPanelOneLabel* m_pOneLabel;            // +40
    CPanelLabelAndIcon* m_pLabelAndIcon;    // +44
    float m_fHeight;                        // +48, the height it ends at
    float m_fClimbSpeed;                    // +52, by microsecond
    float m_fFanX;                          // +56
};

///////////////////////////////////////////////////////////////////////////////
//  CFloatyProgressBarObject
//
//  The floating health and chi bar over an object (56 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFloatyProgressBarObject : public CFloatyObject
{
public:
    CFloatyProgressBarObject(CFloatyProgressBar& cConfig);
    virtual ~CFloatyProgressBarObject();
    virtual BOOL IsAlive() { return TRUE; }
    virtual void Update(unsigned __int64 nTime);
    virtual void SetVisible(BOOL bVisible);
    virtual CGuiExtent& GetExtent();
    virtual void SetExtent(CGuiExtent& cExtent) {}

    void Config(CFloatyProgressBar& cConfig);

    CPanelOneProgressBar* m_pProgressBar;   // +40
    float m_fHeight;                        // +44
    CObjectId m_oidReserved48;              // +48, not named yet
};

#endif
