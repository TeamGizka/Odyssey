#ifndef CREATUREPROPERTY_H
#define CREATUREPROPERTY_H

#include "../Shared/BaseClasses/ECDynArray.h"

enum
{
    PROPERTY_TYPE_INVALID = 0,
    PROPERTY_TYPE_ATTRIBUTE = 1,
    PROPERTY_TYPE_SIMPLE = 2,
    PROPERTY_TYPE_DEPLETABLE = 3,
    PROPERTY_TYPE_DERIVED = 4
};

enum
{
    PROPERTY_OPTION_PLOT = 2
};

class CreatureProperty
{
public:
    virtual int GetType() const;
    virtual ~CreatureProperty();
    virtual CreatureProperty* Clone() const;
    virtual float GetTotalValue() const;
    virtual void SetBaseValue(float a_fValue);
    virtual float GetBaseValue() const;
    virtual float GetModifierValue() const;
    virtual void AddModifier(float a_fModifier);
    virtual void SetModifier(float a_fModifier);
    virtual float GetCurrentValue() const;
    virtual void AdjustCurrentValue(float a_fDelta);
    virtual void SetCurrentValue(float a_fValue);
    virtual void SetMinimumValue(float a_fValue);
    virtual void ApplyRegeneration(int a_nRegenerationType);
    virtual void SetOption(int a_nOption, int a_nValue);
};

class CreaturePropertyList : public ECBase::ECDynArray<CreatureProperty*>
{
public:
    bool HasProperty(unsigned int a_nProperty) const
    {
        return a_nProperty < this->size() && (*this)[a_nProperty] != NULL;
    }
    __forceinline float GetCurrentValue(unsigned int a_nProperty)
    {
        if (HasProperty(a_nProperty))
        {
            return GetAt(a_nProperty)->GetCurrentValue();
        }
        return 0.0f;
    }
    __forceinline float GetTotalValue(unsigned int a_nProperty)
    {
        if (HasProperty(a_nProperty))
        {
            return GetAt(a_nProperty)->GetTotalValue();
        }
        return 0.0f;
    }
    __forceinline void SetCurrentValue(unsigned int a_nProperty, float a_fValue)
    {
        if (HasProperty(a_nProperty))
        {
            GetAt(a_nProperty)->SetCurrentValue(a_fValue);
        }
        m_bChanged = true;
    }
    __forceinline void SetBaseValue(unsigned int a_nProperty, float a_fValue)
    {
        if (HasProperty(a_nProperty))
        {
            GetAt(a_nProperty)->SetBaseValue(a_fValue);
        }
        else
        {
            m_bChanged = true;
        }
    }
    void SetMinimumValue(unsigned int a_nProperty, float a_fValue)
    {
        if (HasProperty(a_nProperty))
        {
            GetAt(a_nProperty)->SetMinimumValue(a_fValue);
        }
        m_bChanged = true;
    }

    void SetOption(unsigned int a_nProperty, int a_nOption, int a_nValue)
    {
        if (HasProperty(a_nProperty))
        {
            GetAt(a_nProperty)->SetOption(a_nOption, a_nValue);
        }
    }

    ECBase::ECDynArray<CreatureProperty*> m_aAbilityProperties;
    bool m_bChanged;
};

#endif
