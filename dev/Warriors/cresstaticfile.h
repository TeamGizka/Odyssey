#ifndef _CRESSTATICFILE_H_
#define _CRESSTATICFILE_H_

#include "exobase.h"
#include "exoresman.h"
#include "resgff.h"

//
//
//
//
//
//

class CResStaticFile : public CResGFF
{
public:
    virtual void* Demand();
    virtual BOOL OnResourceServiced();
    virtual int Release();
    virtual BOOL ParseFile(void* pData);
};

#ifndef GAMEOBJECT_NUM_SCRIPTS
#define GAMEOBJECT_NUM_SCRIPTS          30
#endif

//
//
//
//
//

class CResStaticScriptArray
{
public:
    CResStaticScriptArray();
    ~CResStaticScriptArray();

    BOOL SetScript(int nScript, CResGFF* pRes, CResStruct* pStruct, char* szLabel);

    CResRef* m_apScripts[GAMEOBJECT_NUM_SCRIPTS];
};

#endif
