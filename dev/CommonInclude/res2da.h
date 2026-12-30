#ifndef _RES2DA_H_
#define _RES2DA_H_

#include "exobase.h"
#include "exoresman.h"

class CRes2DA : public CRes
{
public:
    CRes2DA();
    virtual ~CRes2DA();
    unsigned long* Get2DAHeaderPtr();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    unsigned char* Get2DADataPtr();
    unsigned long Get2DASize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned long m_n2DASize;
    unsigned char* m_p2DAData;
    unsigned long* m_p2DAHeader;
    BOOL m_bPacked;
};

#endif
