#ifndef _CGAMEOBJECT_EFFECTS_H_
#define _CGAMEOBJECT_EFFECTS_H_

#include "exobase.h"

class CGameObject;
class CGameEffect;
class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CGameObject_Effects
//
//  The game effects applied to a game object.
///////////////////////////////////////////////////////////////////////////////

class CGameObject_Effects
{
public:
    CGameObject* m_pParent;
    CGameObject* GetParent() const { return m_pParent; }
    int m_nApplyDepth;
    BOOL m_bUpdatingEffects;
    int m_nCurrentEffect;
    CExoArrayList<CGameEffect*> m_lEffects;
    CExoArrayList<CGameEffect*>* GetEffectList() { return &m_lEffects; }  // name inferred: no symbol in the Android or Mac builds
    CExoArrayList<unsigned long> m_lEffectTargets;
    CExoArrayList<CGameEffect*> m_lPendingEffects;
    CExoArrayList<CGameEffect*> m_lDelayedEffects;
    unsigned short m_nEffectListPosition;
    BOOL m_bEffectsChanged;

    CGameObject_Effects();
    void Clean();

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    BOOL HasDelayExpired(CGameEffect* pEffect);
    BOOL HasEffectExpired(CGameEffect* pEffect);
    BOOL HasSpellEffectApplied(unsigned long nSpellId);
    CGameEffect* GetEffect(int nIndex);
    CGameEffect* GetEffectByID(unsigned __int64 nID);
    CGameEffect* FindEffect(int nType, int nRowIndex);
    CGameEffect* Find2DAEffect(int nRow, int nRowIndex);
    void DelayEffect(CGameEffect* pEffect);
    void RemoveDelayedEffect(int nIndex);
    void RemoveEffectTarget(unsigned long oidTarget);
    void AddEffectTarget(unsigned long oidTarget);
    void RemoveEffect(CGameEffect* pEffect);
    BOOL RemoveEffectById(unsigned __int64 nID, BOOL bRemoveLinked = FALSE);
    void RemoveEffectByCreator(unsigned long oidCreator);
    void RemoveSomeEffectsOfDurationType(unsigned short nDurationType);
    void ClearSpellEffectsOnOthers();
    BOOL UpdateHeartbeatEffect(CGameEffect* pEffect);
    void PulseHeartbeatEffect(CGameEffect* pEffect);
    BOOL ApplyEffect(CGameEffect* pEffect, BOOL bLoadingGame, BOOL bLinked);
    void UpdateEffectList(unsigned long nCalendarDay, unsigned long nTimeOfDay);
    void Activate();
};

#endif
