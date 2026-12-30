#ifndef _CANIMBASEDOOR_H_
#define _CANIMBASEDOOR_H_

#include "canimbase.h"

//
//
//
//
//

class CAnimBaseDoor : public CAnimBase
{
public:
    CAnimBaseDoor() { m_nAnimationType = ANIMATION_TYPE_DOOR; }
    virtual ~CAnimBaseDoor() { UnloadModel(CANIMBASE_CREATURE_BODY); }

    virtual BOOL LoadModel(CResRef cResRef, unsigned char nType);
    virtual char* GetAnimationName(unsigned short nAnimation);
};

#endif
