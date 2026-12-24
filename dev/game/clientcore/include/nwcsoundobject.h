#ifndef __NWCSOUNDOBJECT_H__
#define __NWCSOUNDOBJECT_H__

#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"
#include "nwcobject.h"

class CExoSoundSource;
class CExoStreamingSoundSource;
class CSWCMessage;
class CSWCArea;
class CGameObjectArray;

class CSWCSoundObject : public CSWCObject
{
public:
    static const int MAX_VOLUME;

    enum
    {
        TIME_OF_DAY_CUSTOM = 0,
        TIME_OF_DAY_DAY = 1,
        TIME_OF_DAY_NIGHT = 2,
        TIME_OF_DAY_ALWAYS = 3
    };

    CSWCSoundObject();
    virtual ~CSWCSoundObject();
    // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual CSWCSoundObject* AsSWCSoundObject()
    {
        return this;
    }

    virtual void AIUpdate();
    virtual void SetPosition(const Vector& vPosition)  // PC 0x0069E4D0 GOG 0x0069E2B0 Xbox 0x000B96F0
    {
        CSWCObject::SetPosition(vPosition);
        if (!m_bStreaming && m_pSoundSource != NULL)
        {
            m_pSoundSource->SetPosition(vPosition);
        }
        else if (m_pStreamingSource != NULL)
        {
            m_pStreamingSource->SetPosition(vPosition);
        }
    }
    virtual BOOL LoadModel(const CResRef& cModel, unsigned char nModel,  // PC 0x0069E520 GOG 0x0069E300 Xbox 0x00124C90
                           unsigned char nFlags)
    {
        return FALSE;
    }
    virtual void UnloadModel(unsigned char nModel)  // PC 0x005EE1C0 GOG 0x005EE1A0 Xbox 0x00149D70
    {
    }
    virtual void UnloadModel()  // PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
    {
    }

    void LoadFromMessage(CSWCMessage* pMessage);
    BOOL AddToArea(CSWCArea* pArea, CGameObjectArray* pObjectArray);
    void ChangeVolume(int nVolume);
    void ChangePitchVariation(float fVariation);
    void ChangeFixedVariance(float fVariance);
    void ChangePosition(const Vector& vPosition);
    void SetIsActive(BOOL bActive);
    void SetPositional(BOOL bPositional)
    {
        if (!m_bStreaming && m_pSoundSource != NULL)
        {
            m_pSoundSource->Set3D(bPositional);
        }
        else if (m_pStreamingSource != NULL)
        {
            m_pStreamingSource->Set3D(bPositional);
        }
    }
    void SetLooping(BOOL bLooping)
    {
        if (!m_bStreaming && m_pSoundSource != NULL)
        {
            m_pSoundSource->SetLooping(bLooping);
        }
        else if (m_pStreamingSource != NULL)
        {
            m_pStreamingSource->SetLooping(bLooping);
        }
    }
    BOOL GetLooping();
    void SetDistance(float fMin, float fMax)
    {
        if (!m_bStreaming && m_pSoundSource != NULL)
        {
            m_pSoundSource->SetDistance(fMin, fMax);
        }
        else if (m_pStreamingSource != NULL)
        {
            m_pStreamingSource->SetDistance(fMin, fMax);
        }
    }
    void UpdateTimeOfDay();
    void UpdateRandomPosition();
    unsigned long GetTimeDiff();
    void UpdateVolumeVariation();
    void UpdateIntervalVariation();
    void ResetLastUpdate();
    void Play();
    void Stop();
    void FadeAndStop(unsigned long nFadeTime);
    void ShuffleList();
    CResRef GetNextSound();

    CExoSoundSource* m_pSoundSource;
    CExoStreamingSoundSource* m_pStreamingSource;
    BOOL m_bPlaying;
    int m_nVolume;
    int m_nVolumeVariation;
    int m_nTimeOfDay;
    BOOL m_bActiveNow;
    float m_fHeight;
    float m_fPitchVariation;
    unsigned long m_nHourMask;
    float m_fFixedVariance;
    BOOL m_bRestart;
    unsigned char m_nGeneratedType;
    BOOL m_bRandomPosition;
    float m_fRandomRangeX;
    float m_fRandomRangeY;
    CExoArrayList<CResRef>* m_pSounds;
    int m_nCurrentSound;
    unsigned long m_nInterval;
    int m_nIntervalVariation;
    unsigned long m_nIntervalTimer;
    unsigned long m_nSoundTimer;
    BOOL m_bContinuous;
    BOOL m_bRandomOrder;
    BOOL m_bFirstSound;
    unsigned long m_nLastUpdateDay;
    unsigned long m_nLastUpdateTime;
    BOOL m_bStreaming;
    CSWSSoundObject* GetServerSoundObject();
};

#endif
