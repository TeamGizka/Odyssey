#ifndef _CFLOATYMANAGER_H_
#define _CFLOATYMANAGER_H_

#include "exobase.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CFloatyManager
//
//  The floating texts over objects: the declaration the creature needs.
///////////////////////////////////////////////////////////////////////////////

#define FLOATY_TYPE_ACQUIRE     3

class CFloatyManager
{
public:
    CFloatyManager() {}
    virtual ~CFloatyManager() {}

    void CreateFloatyText(CGameObject* pObject, int nType, const CExoString& sText);
    void CreateFloatyTextManaged(CGameObject* pObject, int nType, const CExoString& sText);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, const CExoString& sText);
    void CreateFloatyTextFireAndForget(CGameObject* pObject, int nType, unsigned long nStrRef);
};

#endif
