#ifndef _RESLTR_H_
#define _RESLTR_H_

#include "exobase.h"
#include "exoresman.h"

#pragma pack(push, 1)

struct LTRHeader
{
    unsigned long m_nFileType;
    unsigned long m_nVersion;
    unsigned char m_nLetterCount;
};

#pragma pack(pop)

class CResLTR : public CRes
{
public:
    CResLTR();
    virtual ~CResLTR();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    LTRHeader* GetLTRHeaderPtr() { return m_pLTRData; }
    float*** GetStartTripleLetterProb() { return m_pppnLetterTable; }
    float*** GetMiddleTripleLetterProb() { return m_pppnLetterTable2; }
    float*** GetEndTripleLetterProb() { return m_pppnLetterTable3; }
    float** GetStartDoubleLetterProb() { return m_ppnLetterTable; }
    float* GetStartSingleLetterProb() { return m_pnLetterTable; }

    float*** m_pppnLetterTable;
    float*** m_pppnLetterTable2;
    float*** m_pppnLetterTable3;
    float** m_ppnLetterTable;
    float** m_ppnLetterTable2;
    float** m_ppnLetterTable3;
    float* m_pnLetterTable;
    float* m_pnLetterTable2;
    float* m_pnLetterTable3;
    LTRHeader* m_pLTRData;
    unsigned char* m_pData;
    unsigned long m_nDataSize;
    BOOL m_bServiced;
};

#endif
