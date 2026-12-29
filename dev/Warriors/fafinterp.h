#ifndef _FAFINTERP_H_
#define _FAFINTERP_H_

#include "exobase.h"
#include "../Aurora/aurpointer.h"
#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  CInterpNodeBase
//
//  A value interpolated over time and handed to a set function each update.
///////////////////////////////////////////////////////////////////////////////

class CInterpNodeBase
{
public:
    CInterpNodeBase() {}
    virtual ~CInterpNodeBase() {}
    // PC 0x00467700
    virtual float Update(float fDeltaTime) { return 1.0f; }
    virtual void* GetSetFunction() { return NULL; }
    virtual void* GetDataPointer() { return NULL; }
    // PC 0x00467710
    virtual int Interp(int& nStart, int& nEnd, float fT) { return nStart + (int)((nEnd - nStart) * fT); }
    // PC 0x00467750
    virtual float Interp(float& fStart, float& fEnd, float fT) { return fStart + (fEnd - fStart) * fT; }
    // PC 0x00467770
    virtual Vector Interp(Vector& vStart, Vector& vEnd, float fT)
    {
        Vector vValue = vStart + (vEnd - vStart) * fT;
        return vValue;
    }
};

///////////////////////////////////////////////////////////////////////////////
//  CInterpNode
//
//  An interpolated value of type T for an object of type O (32 bytes for a
//  float).
///////////////////////////////////////////////////////////////////////////////

template <class T, class O>
class CInterpNode : public CInterpNodeBase
{
public:
    typedef void (*SetFunction)(T tValue, O* pObject);
    typedef T (*InterpFunction)(T* pStart, T* pEnd, float fT);

    CInterpNode(T tStart, T tEnd, float fDuration, SetFunction pSetFunction, O* pObject, InterpFunction pInterpFunction)
    {
        m_tStart = tStart;
        m_tEnd = tEnd;
        m_fElapsed = 0.0f;
        m_fInvDuration = fDuration == 0.0f ? 0.0f : 1.0f / fDuration;
        m_pObject = pObject;
        m_pSetFunction = pSetFunction;
        m_pInterpFunction = pInterpFunction;
    }

    virtual float Update(float fDeltaTime)
    {
        m_fElapsed += fDeltaTime;
        float fT;
        if (m_fInvDuration == 0.0f)
        {
            fT = 1.0f;
        }
        else
        {
            fT = m_fElapsed * m_fInvDuration;
            fT = min(1.0f, max(0.0f, fT));
        }
        if (m_pInterpFunction == NULL)
        {
            T tValue = Interp(m_tStart, m_tEnd, fT);
            m_pSetFunction(tValue, m_pObject);
        }
        else
        {
            T tValue = m_pInterpFunction(&m_tStart, &m_tEnd, fT);
            m_pSetFunction(tValue, m_pObject);
        }
        return fT;
    }
    virtual void* GetSetFunction() { return m_pSetFunction; }
    virtual void* GetDataPointer() { return m_pObject; }

    T m_tStart;                             // +4
    T m_tEnd;                               // +8
    float m_fElapsed;                       // +12
    float m_fInvDuration;                   // +16
    SetFunction m_pSetFunction;             // +20
    InterpFunction m_pInterpFunction;       // +24
    O* m_pObject;                           // +28
};

///////////////////////////////////////////////////////////////////////////////
//  CSafeInterpNode
//
//  An interpolated value of an object that can go away while it runs.
///////////////////////////////////////////////////////////////////////////////

template <class T, class O>
class CSafeInterpNode : public CInterpNodeBase
{
public:
    typedef void (*SetFunction)(T tValue, O* pObject);
    typedef T (*InterpFunction)(T& tStart, T& tEnd, float fT);

    CSafeInterpNode(T tStart, T tEnd, float fDuration, SetFunction pSetFunction, O* pObject, InterpFunction pInterpFunction)
    {
        m_tStart = tStart;
        m_tEnd = tEnd;
        m_fElapsed = 0.0f;
        m_fInvDuration = fDuration == 0.0f ? 0.0f : 1.0f / fDuration;
        m_pObject = pObject;
        m_pSetFunction = pSetFunction;
        m_pInterpFunction = pInterpFunction;
    }

    virtual float Update(float fDeltaTime)
    {
        if (m_pObject == NULL)
        {
            return 1.0f;
        }
        m_fElapsed += fDeltaTime;
        float fT;
        if (m_fInvDuration == 0.0f)
        {
            fT = 1.0f;
        }
        else
        {
            fT = m_fElapsed * m_fInvDuration;
            fT = min(1.0f, max(0.0f, fT));
        }
        if (m_pInterpFunction == NULL)
        {
            T tValue = Interp(m_tStart, m_tEnd, fT);
            m_pSetFunction(tValue, m_pObject);
        }
        else
        {
            T tValue = m_pInterpFunction(m_tStart, m_tEnd, fT);
            m_pSetFunction(tValue, m_pObject);
        }
        return fT;
    }
    virtual void* GetSetFunction() { return m_pSetFunction; }
    virtual void* GetDataPointer() { return m_pObject; }

    T m_tStart;                             // +4
    T m_tEnd;                               // +8
    float m_fElapsed;                       // +12
    float m_fInvDuration;                   // +16
    SetFunction m_pSetFunction;             // +20
    InterpFunction m_pInterpFunction;       // +24
    SafePointer<O> m_pObject;               // +28
};

///////////////////////////////////////////////////////////////////////////////
//  CInterpManager
//
//  The interpolations running in the game (12 bytes).
///////////////////////////////////////////////////////////////////////////////

class CInterpManager
{
public:
    void AddOrReplace(CInterpNodeBase* pNode);
    void Update(float fDeltaTime);
    void Clean();
    void Add(CInterpNodeBase* pNode) { m_lNodes.Add(pNode); }
    void Remove(CInterpNodeBase* pNode) { m_lNodes.Remove(pNode); }

    CExoArrayList<CInterpNodeBase*> m_lNodes;   // +0
};

class CAurObject;
class CAurScene;
class CAurCamera;
class Vector;

void FadeCAurObjectAlpha(float fAlpha, CAurObject* pObject);
void FadeSaturation(float fSaturation, void* pData);
void FadeFogNear(float fNear, CAurScene* pScene);
void FadeFogFar(float fFar, CAurScene* pScene);
void FadeFogColor(Vector vColor, CAurScene* pScene);
void FadePixelFlareColor(Vector vColor, CAurScene* pScene);
void FadePixelFlareCutoff(float fCutoff, CAurScene* pScene);
void SetCAurCameraViewAngle(float fViewAngle, CAurCamera* pCamera);

#endif
