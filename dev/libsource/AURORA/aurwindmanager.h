#ifndef AURWINDMANAGER_H
#define AURWINDMANAGER_H

class PartEmitter;
class Vector;
#include "auremitter.h"
#include <aurlist.h>
#include <aurpointer.h>
#include "math3d.h"

class PointSourceWind
{
public:
    PointSourceWind();
    ~PointSourceWind();

#ifdef _XBOX
    PointSourceWind(Vector vPosition, float fRadius, float fDuration,
                    float fStrength);
#else
    PointSourceWind(Vector vPosition, float fRadius, float fDuration,
                    float fStrength)
        : m_vPosition(vPosition),
          m_fRadius(fRadius),
          m_fTimeRemaining(fDuration),
          m_fStrength(fStrength)
    {
    }
#endif

private:
    friend class WindManager;

    Vector m_vPosition;
    float m_fRadius;
    float m_fTimeRemaining;
    float m_fStrength;
};

class WindManager : public SafePointerList<WindManager>
{
public:
    WindManager();
    WindManager(Vector vWind, float fMaximumDeviation, float fVariation,
                float fNoiseInterval);
    ~WindManager();

    void fillNoiseField(float (*fField)[16]);
    void updateTimer(float fTime);
    void SetMaximumDeviation(float fMaximumDeviation, float fVariation);
    void SetGlobalWind(Vector vWind);

    Vector GetBaseWind() { return m_vGlobalWind; }
    Vector GetGlobalWindNoPoint(const Vector& vPosition, float fScale);
    Vector GetGlobalWind(Vector vPosition, float fScale);
    void RegisterWindyEmitter(PartEmitter* pEmitter);
    void DeregisterWindyEmitter(PartEmitter* pEmitter);
    void AddPointSourceWind(Vector vPosition, float fRadius,
                           float fDuration, float fStrength);
    Vector pointSourceWindVector(Vector vPosition);
    Vector GetGlobalPointWind(const Vector& vPosition, float fTime);

private:

    friend class CAurTriangleBin;
    List<PointSourceWind> m_lstPointSourceWinds;
    Vector m_vGlobalWind;
    Vector m_vWindVelocity;
    float m_fNoiseFields[2][16][16];
    float (*m_pCurrentNoiseField)[16];
    float (*m_pNextNoiseField)[16];
    float m_fMaximumDeviation;
    float m_fMaximumDeviationVariation;
    float m_fNoiseInterpolation;
    float m_fNoiseTimer;
    float m_fNoiseInterval;
    List<PartEmitter*> m_lstWindyEmitters;
};

#endif
