#ifndef _RES2DA_H_
#define _RES2DA_H_

#include "exobase.h"
#include "exoresman.h"

class CRes2DA : public CRes
{
public:
    CRes2DA();
    virtual ~CRes2DA();
    unsigned int* Get2DAHeaderPtr();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    void* Get2DADataPtr();
    unsigned int Get2DASize();
    BOOL IsLoaded();

    BOOL m_bLoaded;
    unsigned int m_n2DASize;
    void* m_p2DAData;
    unsigned int m_p2DAHeader;
    BOOL m_bPacked;
};

#endif
