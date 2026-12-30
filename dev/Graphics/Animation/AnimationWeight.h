#ifndef ANIMATIONWEIGHT_H
#define ANIMATIONWEIGHT_H

namespace Animation
{

struct BlendWeightCurvePoint
{
    float m_fTime;
    float m_fWeight;
};

class AnimationWeight
{
public:
    enum WeightType
    {
        WEIGHT_TYPE_CONSTANT = 0,
        WEIGHT_TYPE_LINEAR   = 1,
        WEIGHT_TYPE_SMOOTH   = 2,
        WEIGHT_TYPE_CURVE    = 3
    };

    enum
    {
        CURVE_POINT_COUNT = 4
    };

    AnimationWeight();

    void SetWeight(float a_fWeight);
    void SetWeightCurve(const BlendWeightCurvePoint* a_pCurve, bool a_bInverted);
    void SetWeightLinear(float a_fWeight, float a_fRate);
    void SetWeightSmooth(float a_fWeight, float a_fRate);
    float Update(float a_fDeltaTime);

    WeightType GetWeightType() const { return m_eWeightType; }
    float GetWeight() const { return m_fWeight; }

private:
    WeightType m_eWeightType;
    float      m_fWeight;
    union
    {
        float                        m_fStartWeight;
        const BlendWeightCurvePoint* m_pCurve;
    };
    union
    {
        float m_fEndWeight;
        float m_fCurveStart;
    };
    union
    {
        float m_fRate;
        bool  m_bInverted;
    };
    float      m_fTime;
};

}

#endif // ANIMATIONWEIGHT_H
