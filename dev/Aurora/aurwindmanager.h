#ifndef AURWINDMANAGER_H
#define AURWINDMANAGER_H

class PartEmitter;
#include "aurlist.h"
#include "aurpointer.h"
#include "../Math3D/math3d.h"

class PointSourceWind
{
public:
    PointSourceWind()
    {
        m_vPosition = Vector(0.0f, 0.0f, 0.0f);
        m_fParameter0 = 0.0f;
        m_fTimeRemaining = 0.0f;
        m_fParameter2 = 0.0f;
    }
    ~PointSourceWind() {}

    PointSourceWind(const Vector& vPosition, float fParameter0, float fParameter1,
                    float fParameter2)
        : m_vPosition(vPosition),
          m_fParameter0(fParameter0),
          m_fTimeRemaining(fParameter1),
          m_fParameter2(fParameter2)
    {
    }

private:
    friend class WindManager;

    Vector m_vPosition;
    float m_fParameter0;
    float m_fTimeRemaining;
    float m_fParameter2;
};

class WindManager : public SafePointerList<WindManager>
{
public:
    WindManager();
    WindManager(const Vector& vWind, float fMaximumDeviation, float fVariation, float fNoiseInterval);
    ~WindManager();

    void fillNoiseField(float (*fField)[16]);
    void updateTimer(float fTime);
    void SetMaximumDeviation(float fMaximumDeviation, float fVariation);
    void SetGlobalWind(const Vector& vWind);
    // PC 0x005E4EB0
    void SetGustInterval(float fInterval)
    {
        if (fInterval < 1.0f)
            m_fGustInterval = 1.0f;
        else if (fInterval > fInterval)
            m_fGustInterval = fInterval;
        else
            m_fGustInterval = fInterval;
    }

    Vector GetBaseWind() { return m_vGlobalWind; }
    Vector GetGlobalWindNoPoint(const Vector& vPosition, float fScale, bool bFlat);
    Vector GetGlobalWind(const Vector& vPosition, float fScale);
    void RegisterWindyEmitter(PartEmitter* pEmitter);
    void DeregisterWindyEmitter(PartEmitter* pEmitter);
    void AddPointSourceWind(const Vector& vPosition, float fParameter0,
                           float fParameter1, float fParameter2);
    Vector pointSourceWindVector(const Vector& vPosition);
    Vector GetGlobalPointWind(const Vector& vPosition, float fTime);

private:
    friend class CAurTriangleBin;
    friend Vector AurGetGlobalWindVariation();
    friend bool AurSetGlobalWindUpdate(float fInterval);
    friend float AurGetGlobalWindUpdate();
    friend float AurGetGlobalWindGustMax();
    List<PointSourceWind> m_lstPointSourceWinds;
    Vector m_vGlobalWind;
    Vector m_vWindVelocity;
    Vector m_vWindDirection;
    float m_fNoiseFields[2][16][16];
    float (*m_pCurrentNoiseField)[16];
    float (*m_pNextNoiseField)[16];
    float m_fMaximumDeviation;
    float m_fMaximumDeviationVariation;
    float m_fNoiseInterpolation;
    float m_fGustInterpolation;
    float m_fNoiseTimer;
    float m_fGustTimer;
    float m_fNoiseInterval;
    float m_fWindStrength;
    float m_fGustInterval;
    List<PartEmitter*> m_lstWindyEmitters;
};

#endif
