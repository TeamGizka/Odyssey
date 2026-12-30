#ifndef _CRESSOUNDOBJECT_H_
#define _CRESSOUNDOBJECT_H_

#include "cresstaticfile.h"

//
//
//
//
//

class CResSoundObject : public CResStaticFile
{
public:


    virtual BOOL ParseFile(void* pData);
};

#endif
