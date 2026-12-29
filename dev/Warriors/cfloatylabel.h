#ifndef _CFLOATYLABEL_H_
#define _CFLOATYLABEL_H_

///////////////////////////////////////////////////////////////////////////////
//  cfloatylabel.h
//
//  A floating text, with or without an icon, or a floating image (64 bytes).
///////////////////////////////////////////////////////////////////////////////

#include "cfloatymanager.h"
#include "cfloatystorageelement.h"
#include "cpanelonelabel.h"
#include "cpanellabelandicon.h"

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

#endif
