#ifndef _CRESCONTAINER_H_
#define _CRESCONTAINER_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResContainer
//
//  The template resource of a container (CON).
///////////////////////////////////////////////////////////////////////////////

class CResContainer : public CResStaticFile
{
public:
    virtual BOOL ParseFile(void* pData);

    int m_nAppearance;                      // +160
    unsigned short m_nKeyItemId;            // +164
    CResStaticScriptArray m_aScripts;       // +168
};

#endif
