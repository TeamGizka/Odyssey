#ifndef CEFFECT_H
#define CEFFECT_H

#include "sscriptevent.h"

enum
{
    EFFECT_DURATION_TYPE_INVALID = 0,
    EFFECT_DURATION_TYPE_INSTANT = 1,
    EFFECT_DURATION_TYPE_TEMPORARY = 2,
    EFFECT_DURATION_TYPE_PERMANENT = 3,
    EFFECT_DURATION_TYPE_DEATH = 6,
    EFFECT_DURATION_TEMPORARY = 32
};

enum
{
    EFFECT_TYPE_INVALID = 0,
    EFFECT_TYPE_VISUAL_EFFECT = 4,
    EFFECT_TYPE_PARALYZE = 8,
    EFFECT_TYPE_MODIFY_PROPERTY = 1012,
    EFFECT_TYPE_DAMAGE = 1013,
    EFFECT_TYPE_IMPACT = 1024,
    EFFECT_TYPE_DECREASE_PROPERTY = 1058
};

class CGameEffect : public CDataArrays
{
public:
    CGameEffect(int nType);
    virtual ~CGameEffect();

    void SetCreator(unsigned int oidCreator);
    int GetAnimation() const;
    int GetFlags() const;
    int GetPriority() const;
    static bool IsEffectTypeActive(int nEffectType);
    static void ClearObjectEffects(int nType, int nReason);

    unsigned int  m_nId;
    int           m_nType;
    int           m_nDurationType;
    int           m_nDuration;
    int           m_nTime;
    int           m_nAnimation;
    int           m_nPriority;
    int           m_nFlags;
    unsigned int  m_oidCreator;
    int           m_nAbilityId;
    unsigned char m_aEffectState[12];
    CDataArrays   m_EngineParameters;
    int           m_nVisualEffectId;
    unsigned char m_aVisualState[4];
};

class CCEffectVisual
{
public:
    CCEffectVisual();

    void SetInteger(int nIndex, int nValue);
    void SetObject(int nIndex, unsigned int nObjectId);

    unsigned char m_aHeader[4];
    unsigned int  m_nOwner;
    unsigned char m_aParameters[24];
};

#endif // CEFFECT_H
