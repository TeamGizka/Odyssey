#ifndef _CRESSOUNDOBJECT_H_
#define _CRESSOUNDOBJECT_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResSoundObject
//
//  The template resource of a sound object (SND): the declaration the sound
//  object needs.
///////////////////////////////////////////////////////////////////////////////

class CResSoundObject : public CResStaticFile
{
public:
    CResSoundObject() {}
    virtual ~CResSoundObject() {}
    virtual BOOL ParseFile(void* pData);
};

#endif
