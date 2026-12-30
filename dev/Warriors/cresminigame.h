#ifndef _CRESMINIGAME_H_
#define _CRESMINIGAME_H_

#include "cresstaticfile.h"

//
//
//
//
//

class CResMiniGame : public CResStaticFile
{
public:
    virtual BOOL ParseFile(void* pData);
};

#endif
