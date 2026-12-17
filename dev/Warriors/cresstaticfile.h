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

#ifndef GAMEOBJECT_NUM_SCRIPTS
#define GAMEOBJECT_NUM_SCRIPTS          30
#endif

///////////////////////////////////////////////////////////////////////////////
//  CResStaticScriptArray
//
//  The scripts named in the template of an object.
///////////////////////////////////////////////////////////////////////////////

class CResStaticScriptArray
{
public:
    CResStaticScriptArray();
    ~CResStaticScriptArray();

    BOOL SetScript(int nScript, CResGFF* pRes, CResStruct* pStruct, char* szLabel);

    CResRef* m_apScripts[GAMEOBJECT_NUM_SCRIPTS];
};

#endif
