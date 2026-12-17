#ifndef _CRESSTORE_H_
#define _CRESSTORE_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResStore
//
//  The template of a store (STO).
///////////////////////////////////////////////////////////////////////////////

class CResStore : public CResStaticFile
{
public:
    virtual ~CResStore() {}

    virtual BOOL ParseFile(void* pData);

    CResStaticScriptArray m_aScripts;       // +160
};

#endif
