#ifndef _CRESITEM_H_
#define _CRESITEM_H_

#include "cresstaticfile.h"

//
//
//
//
//

class CResItem : public CResStaticFile
{
public:
    virtual BOOL ParseFile(void* pData);
};

#endif
