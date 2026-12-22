#ifndef __RESFNT_H__
#define __RESFNT_H__

#include "exoresman.h"

#define RESTYPE_FNT 2005

#define FNT_FONT_INFO_OFFSET 24

class CResFNT : public CRes
{
public:
    CResFNT();
    virtual ~CResFNT();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL GetTGAAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnDepth);
    unsigned char* GetTGADataPtr();
    unsigned long* GetFNTDataPtr();

    BOOL ReadColorMappedRLETGA();
    BOOL ReadUnmappedRLETGA();

    BOOL m_bDataOwned;
    BOOL m_bColorMapped;
    BOOL m_bRLE;
    BOOL m_bServiced;
    unsigned long m_nAllocSize;
    unsigned long m_nDataSize;
    unsigned long m_nRLESize;
    unsigned char* m_pColorMap;
    unsigned char* m_pFNTData;
    TGAHeader* m_pHeader;
    unsigned long* m_pFontInfo;
    unsigned char* m_pImageEnd;
};

#endif
