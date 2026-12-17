#ifndef _CRESSTATICFILE_H_
#define _CRESSTATICFILE_H_

#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"

///////////////////////////////////////////////////////////////////////////////
//  CResStaticFile
//
//  A GFF resource that is parsed once into the members of the derived class
//  (the template of a creature, a placeable, an area).
///////////////////////////////////////////////////////////////////////////////

class CResStaticFile : public CResGFF
{
public:
    virtual void* Demand();
    virtual int OnResourceServiced();
    virtual int Release();
    virtual BOOL ParseFile(void* pData) = 0;
};

#endif
