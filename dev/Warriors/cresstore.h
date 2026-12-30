#ifndef _CRESSTORE_H_
#define _CRESSTORE_H_

#include "cresstaticfile.h"

//
//
//
//
//

class CResStore : public CResStaticFile
{
public:

    virtual BOOL ParseFile(void* pData);

    CResStaticScriptArray m_aScripts;       // +160
};

#endif
