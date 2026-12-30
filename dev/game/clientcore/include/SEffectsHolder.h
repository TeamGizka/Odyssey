#ifndef SEFFECTSHOLDER_H
#define SEFFECTSHOLDER_H

class AnimBase;
namespace Math
{
class Vector3f;
}
class CGameEffect;
class CScriptEvent;
class MutableGFFStructInstance;
class CResGFF;
struct CResStruct;

namespace SmartData
{
class IAttribute;
}

class EffectsHolder
{
public:
    virtual ~EffectsHolder();
    virtual void* GetEffectsList() const = 0;
    virtual void* GetEffectsList() = 0;
    virtual CGameEffect* GetEffectOwner() const;

    int GetEffectFlags() const;

private:
    unsigned int m_nEffectCount;
};

struct VisualEffectParameters
{
    VisualEffectParameters()
        : m_nModel(0)
        , m_nAttachPoint(-1)
        , m_fScale(1.0f)
        , m_pColor(0)
    {
    }
    ~VisualEffectParameters();

    int    m_nModel;
    int    m_nAttachPoint;
    float  m_fScale;
    void*  m_pColor;
};

class SEffectsHolder : public EffectsHolder
{
public:
    virtual ~SEffectsHolder();
    virtual void ApplyEffect(CGameEffect* pEffect);
    virtual void RemoveEffect(CGameEffect* pEffect);
    virtual void RemoveAllEffects(CGameEffect* pEffect);
    void RemoveEffectsOnDestroy();
    virtual void OnEffectApplied(CGameEffect* pEffect);
    virtual unsigned int GetOwnerId() const = 0;
    virtual SmartData::IAttribute* GetAttributes() = 0;
    virtual void ProcessScriptEvent(CScriptEvent* pEvent) = 0;
    virtual void* GetEffectContext() const = 0;
    virtual void PlayEffectAnimation(int nAnimation);
    virtual void OnEffectsChanged();
    virtual void EnableMovement(bool bEnable);
    virtual int ApplyVisualEffect(CGameEffect* pEffect);
    virtual int HandleNewVisualEffect(void* pVisualEffect, int nEffectId, int nTarget, const Math::Vector3f* pSource, const Math::Vector3f* pTarget);
    virtual void RemoveVisualEffect(int nEffectId, int nTarget);
    virtual void RemoveVisualEffects(CGameEffect* pEffect);
    virtual void SetEffectsVisible(bool bVisible);
    virtual void UpdateEffects(float fDeltaTime);
    virtual void ClearEffects();
    virtual void OnEffectExpired(CGameEffect* pEffect);
    virtual void SetAnimationSpeedScale(float fScale);
    virtual AnimBase* GetAnimBase() const;
    virtual int GetAnimationLevelOfDetail() const;
    virtual bool CanReceiveEffects() const;
    virtual bool IsActive() const;
    virtual void OnEffectsLoaded(int nVersion);
    virtual void OnEffectsSaved(int nVersion);
    virtual void BeginEffectUpdate();
    virtual void EndEffectUpdate();
    virtual void OnEffectsCleared(int nReason);
    virtual void UpdateEffectDurations(float fDeltaTime);

    int GetDefaultAnimation();
    void GetVisualEffectParameters(CGameEffect* pEffect, VisualEffectParameters& Parameters, int& nTarget);
    bool HasEffectsToSave(MutableGFFStructInstance& gff);
    void SaveEffects(MutableGFFStructInstance& gff);
    void LoadEffects(int nVersion, int nFlags, MutableGFFStructInstance& gff);
    void ReadEffects(CResGFF* pGFF, CResStruct* pStruct, int* pEffectData);
    void RefreshEffects();
    void HideEffects();
    void RemoveEffectById(int nEffectId);
};

#endif // SEFFECTSHOLDER_H
