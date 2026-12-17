#ifndef _CEFFECTLISTHANDLER_H_
#define _CEFFECTLISTHANDLER_H_

#include "exobase.h"

class CGameObject;
class CGameEffect;

///////////////////////////////////////////////////////////////////////////////
//  CGameEffectApplierRemover
//
//  What applies, removes and pulses the effects of game objects.
///////////////////////////////////////////////////////////////////////////////

class CGameEffectApplierRemover
{
public:
    CGameEffectApplierRemover() {}
    virtual ~CGameEffectApplierRemover() {}

    virtual void InitializeEffects() = 0;
    virtual int OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, int bLoadingGame) = 0;
    virtual int OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect) = 0;
    virtual int OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect) = 0;
};

///////////////////////////////////////////////////////////////////////////////
//  CEffectListHandler
//
//  The table of effect handlers (16 bytes): the declaration the AI master needs.
///////////////////////////////////////////////////////////////////////////////

class CEffectListHandler : public CGameEffectApplierRemover
{
public:
    // What a handler tells its caller to do with the effect
    static const int STORE_EFFECT;
    static const int DELETE_EFFECT;
    static const int EFFECT_INVALIDEFFECT;

    CEffectListHandler() {}
    virtual ~CEffectListHandler();

    virtual void InitializeEffects();
    virtual int OnEffectApplied(CGameObject* pObject, CGameEffect* pEffect, int bLoadingGame);
    virtual int OnEffectRemoved(CGameObject* pObject, CGameEffect* pEffect);
    virtual int OnEffectPulsed(CGameObject* pObject, CGameEffect* pEffect);

    unsigned char m_pReserved4[12];         // +4, not named yet
};

#endif
