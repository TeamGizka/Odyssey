#ifndef CVISUALEFFECTSMANAGER_H
#define CVISUALEFFECTSMANAGER_H

namespace Math
{
class Vector3f;
}

class CCVisualEffectsManager
{
public:
    static CCVisualEffectsManager* GetInstance();

    void RemoveEffect(int nEffectId, int nTarget);
    void RemoveEffects(int nEffectId, int nFirst, int nSecond, int nThird, int nFourth);
    void RemoveObjectEffects(unsigned int nObjectId, int nReason);
    void GetObjectEffects(unsigned int nObjectId, void* aEffects);
    int HandleNewVFX(void* pVisualEffect, int nEffectId, int nTarget, const Math::Vector3f* pSource, const Math::Vector3f* pTarget, int nParam);
};

#endif // CVISUALEFFECTSMANAGER_H
