#ifndef __NWCMAPPIN_H__
#define __NWCMAPPIN_H__

#include "nwcobject.h"

class CSWCMapPin : public CSWCObject
{
public:

    enum PinType
    {
        PIN_TYPE_OBJECT_ID = 0,
        PIN_TYPE_REFERENCE_NUMBER = 1
    };

    CSWCMapPin();
    virtual ~CSWCMapPin();
    // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    virtual void AIUpdate()
    {
    }
    // PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,
                           unsigned char nFlags)
    {
        return FALSE;
    }
    // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    virtual void UnloadModel(unsigned char nModel)
    {
    }
    // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    virtual void UnloadModel()
    {
    }

    BOOL m_bEnabled;
    CExoString m_sText;
    unsigned long m_nReference;
    int m_nType;
};

#endif
