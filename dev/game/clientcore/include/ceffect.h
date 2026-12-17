#ifndef CEFFECT_H
#define CEFFECT_H

#include "../Shared/Math/Vector.h"

enum
{
    EFFECT_TYPE_VISUAL_EFFECT = 1,
    EFFECT_DURATION_TEMPORARY = 32
};

class CCEffect
{
public:
    CCEffect(int nParameterCount);

    int GetInteger(int nIndex) const;
    const Vector3& GetVector(int nIndex) const;
    void SetInteger(int nIndex, int nValue);
    void SetObject(int nIndex, unsigned int nObjectId);
    void SetCreator(unsigned int nObjectId);
    int GetVisualEffectId() const;
    int GetDuration() const;
    void GetVisualEffectTransform(Quaternion& qOrientation, int& nTarget) const;
    static bool IsEffectTypeActive(int nEffectType);
    static void ClearObjectEffects(int nType, int nReason);

    unsigned char m_aParameters[40];
    int           m_nEffectType;
    int           m_nEffectId;
    unsigned char m_aState[16];
    unsigned int  m_nCreator;
    unsigned char m_aVisualState[48];
    int           m_nVisualEffectId;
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
