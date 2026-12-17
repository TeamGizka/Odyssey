#ifndef _CARTPLACEABLE_H_
#define _CARTPLACEABLE_H_

#include "cgameobject.h"
#include "canimbase.h"
#include "resartplaceable.h"

///////////////////////////////////////////////////////////////////////////////
//  CWalkToPoint
//
//  A point of a placeable a creature walks to before it uses it.
///////////////////////////////////////////////////////////////////////////////

class CWalkToPoint
{
public:
    Vector GetWorldPosition(Vector vPosition, Quaternion qOrientation);
};

///////////////////////////////////////////////////////////////////////////////
//  CArtPlaceable
//
//  A placeable object (1448 bytes): the declaration the script commands need.
///////////////////////////////////////////////////////////////////////////////

class CArtPlaceable : public CGameObject
{
public:
    CArtPlaceable();

    virtual void CreateStaticCResObject();

    static void RelinquishInput();
    int CanUse(char* sUse);
    const CExoString& GetState();
    const CExoString& GetPreviousState();
    const CExoString& GetUse(int bFirst);
    int Use(char* sUse, unsigned long oidUser, int bForce);
    void CastSpell(int nSpellId, Vector vSourcePosition, CObjectId oidTarget, int nEffect, int nEffectParameter);
    CWalkToPoint* GetNearestWalkTo(Vector vPosition);

    unsigned char m_pReserved64[500];       // +64, not named yet
    CAnimBase m_cAnimBase;                  // +564
    unsigned char m_pReserved652[320];      // +652, not named yet
    CResArtPlaceable* m_pResArtPlaceable;   // +972
    unsigned char m_pReserved976[100];      // +976, not named yet
    unsigned int m_nUniqueId;               // +1076
    unsigned char m_pReserved1080[200];     // +1080, not named yet
    int m_bTransparent;                     // +1280
    unsigned char m_pReserved1284[24];      // +1284, not named yet
    int m_bInUseRange;                      // +1308
    unsigned char m_pReserved1312[136];     // +1312, not named yet
};

#endif
