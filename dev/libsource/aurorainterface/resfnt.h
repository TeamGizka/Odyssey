#ifndef __RESFNT_H__
#define __RESFNT_H__

#include "exoresman.h"



#define FNT_FONT_INFO_OFFSET 24

class CResFNT : public CRes
{
public:
    CResFNT();
    virtual ~CResFNT();
    BOOL CopyFNTData(unsigned char* pFNTData);
    BOOL CopyTGAData(unsigned char* pTGAData);

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL GetTGAAttrib(unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnDepth);
    unsigned char* GetTGAColorMapPtr();
    unsigned char* GetTGADataPtr();
    unsigned char* GetFNTHeaderPtr();
    ExoTGAHeader_st* GetTGAHeaderPtr();
    unsigned long GetFNTSize();
    unsigned long GetTGASize();
    BOOL IsColorMapped();
    BOOL IsCompressed();
    BOOL IsLoaded();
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
    unsigned char* m_pTGAData;
    ExoTGAHeader_st* m_pHeader;
    unsigned long* m_pFNTData;
    unsigned char* m_pFNTHeader;
};

#endif
