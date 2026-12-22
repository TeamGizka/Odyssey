#ifndef __RESPWK_H__
#define __RESPWK_H__

#include "exobase.h"
#include "exoresman.h"

class CResPWK : public CRes
{
public:
    CResPWK();
    virtual ~CResPWK();

    unsigned char* GetPWKDataPtr();
    unsigned long GetPWKSize();
    BOOL IsLoaded();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    BOOL m_bServiced;
    unsigned long m_nPWKSize;
    unsigned char* m_pPWKData;
};

#endif
