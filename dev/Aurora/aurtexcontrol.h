#ifndef AURTEXCONTROL_H
#define AURTEXCONTROL_H

#include <stddef.h>
#include "aurlist.h"

class CAurTexture;

#define DISTORT_ANGLE_SCALE (TWO_PI / 256.0f)

class TextureController
{
public:
    TextureController(CAurTexture* pTexture);
    virtual ~TextureController();
    virtual void Control() = 0;
    virtual void Init() = 0;
    virtual void ParseField(char* sField);
    virtual bool IsLinear() { return false; }
    virtual unsigned char* Distort(unsigned char* pHeight);
    virtual void SetImage();

    enum
    {
        DISTORT_HEIGHT_BIAS = 127,
        DISTORT_HEIGHT_RANGE = 128,
        DISTORT_ANGLE_RANGE = 256
    };

    enum
    {
        CHANNEL_BYTE_COUNT = 4,
        DEFAULT_CHANNEL_COUNT = 4,
        CHANNEL_BYTE_MAX = 255,
        CHANNEL_NIBBLE_BITS = 4,
        CHANNEL_NIBBLE_MAX = 15,
        CHANNEL_LOW_MASK = 0x0f,
        CHANNEL_HIGH_MASK = 0xf0
    };

    unsigned char* Height2Channel(unsigned char* pHeight,
                                  unsigned char* pImage);
    static float GetDeltaT(float fMaxDeltaT);

    CAurTexture* m_pTexture;
    int m_nLastUpdate;
    BOOL m_bDistort;
    int m_nDistortAngle;
    float m_fDistortAmplitude;
    float m_fDistortSpeed;
    List<float> m_lstChannelScale;
    List<float> m_lstChannelTranslate;
    unsigned char* m_pImage;
    static unsigned char newimage[262144];
    static float externalspeed;
};

class LifeTextureController : public TextureController
{
public:
    LifeTextureController(CAurTexture* pTexture)
        : TextureController(pTexture)
    {
    }
    // PC 0x00598A60
    virtual ~LifeTextureController()
    {
        delete[] m_pState;
    }
    virtual void Control();
    virtual void Init();

    enum
    {
        LIFE_UPDATE_FRAMES = 5,
        LIFE_COLOR_STEP = 4,
        LIFE_DEATH_COLOR = 128,
        LIFE_SURVIVE_NEIGHBORS = 2,
        LIFE_BIRTH_NEIGHBORS = 3
    };

    unsigned char* m_pState;
};

class PerlinTextureController : public TextureController
{
public:
    PerlinTextureController(CAurTexture* pTexture)
        : TextureController(pTexture)
    {
    }
    // PC 0x00598AE0
    virtual ~PerlinTextureController()
    {
        delete[] m_pPerlinImage;
        delete[] m_pWorkImage;
    }
    virtual void Control();
    virtual void Init();
    virtual void ParseField(char* sField);
    virtual void BuildPerlinImage(unsigned char* pImage, int nSize);

    unsigned char* m_pPerlinImage;
    unsigned char* m_pWorkImage;
    float m_fElapsed;
};

class RandomTextureController : public TextureController
{
public:
    RandomTextureController(CAurTexture* pTexture)
        : TextureController(pTexture)
    {
        m_pRandomImage = NULL;
        m_pChannelImage = NULL;
    }
    // PC 0x00598B60
    virtual ~RandomTextureController()
    {
        delete[] m_pRandomImage;
        delete[] m_pChannelImage;
    }
    virtual void Control();
    virtual void Init();

    unsigned char* m_pRandomImage;
    unsigned char* m_pChannelImage;
};

class RingDistortTextureController : public TextureController
{
public:
    RingDistortTextureController(CAurTexture* pTexture)
        : TextureController(pTexture)
    {
        m_pRingImage = NULL;
        m_fAngle = 0.0f;
    }
    // PC 0x00598BE0
    virtual ~RingDistortTextureController()
    {
        delete[] m_pRingImage;
    }
    virtual void Control();
    virtual void Init();
    virtual bool IsLinear()
    {
        return true;
    }

    unsigned char* m_pRingImage;
    float m_fAngle;
};

class HeatDistortTextureController : public TextureController
{
public:
    HeatDistortTextureController(CAurTexture* pTexture)
        : TextureController(pTexture)
    {
        m_pHeatImage = NULL;
        m_fAngle = 0.0f;
    }
    virtual ~HeatDistortTextureController()
    {
        delete[] m_pHeatImage;
    }
    virtual void Control();
    virtual void Init();
    virtual bool IsLinear()
    {
        return true;
    }

    unsigned char* m_pHeatImage;
    float m_fAngle;
};

class WaterTextureController : public TextureController
{
public:
    WaterTextureController(CAurTexture* pTexture);
    // PC 0x0061C980
    virtual ~WaterTextureController()
    {
        delete[] m_pfHeight;
        delete[] m_pfVelocity;
        delete[] m_pfNextHeight;
        delete[] m_pWaterImage;
        delete[] m_pDistortImage;
    }
    virtual void Control();
    virtual void Init();
    virtual void ParseField(char* sField);

    int m_nWaterWidth;
    int m_nWaterHeight;
    float* m_pfHeight;
    float* m_pfNextHeight;
    float* m_pfVelocity;

    float m_fForceAngle;
    float m_fWaveAngle;
    float m_fForceCycleSpeed;
    float m_fAngleCycleSpeed;
    unsigned char* m_pWaterImage;
    unsigned char* m_pDistortImage;
    int m_nUpdateCount;
    int m_nWaveType;
};

class WaveTextureController : public TextureController
{
public:
    WaveTextureController(CAurTexture* pTexture);
    // PC 0x0061CA50
    virtual ~WaveTextureController()
    {
        delete[] m_pfWaveImage;
        delete[] m_pfOffsetImage;
    }
    virtual void Control();
    virtual void Init();
    virtual void ParseField(char* sField);

    float* m_pfWaveImage;
    float* m_pfOffsetImage;
};

#define ARTURO_SPEED_SCALE 1.5f

class ArturoTextureController : public TextureController
{
public:
    ArturoTextureController(CAurTexture* pTexture);
    // PC 0x0061CB10
    virtual ~ArturoTextureController()
    {
        delete[] m_pfArturoCurrent;
        delete[] m_pfArturoPrevious;
        delete[] m_pfArturoNext;
        delete[] m_pArturoIndex;
    }
    virtual void Control();
    virtual void Init();
    virtual void ParseField(char* sField);
    virtual void BuildArturoImage();

    enum
    {
        ARTURO_FIRST_HALF = 0,
        ARTURO_SECOND_HALF = 1,
        ARTURO_UPLOAD = 2,
        ARTURO_STAGE_COUNT = 3,
        ARTURO_HEIGHT_BIAS = 127,

        ARTURO_IMPULSE_RANGE = 256,
        ARTURO_IMPULSE_CENTER = 128,
        ARTURO_CHANNEL_MAX = 255
    };

    int m_nArturoWidth;
    int m_nArturoHeight;
    float* m_pfArturoNext;
    float* m_pfArturoCurrent;
    float* m_pfArturoPrevious;
    float m_fArturoFrame;
    unsigned char* m_pArturoIndex;
};

class CycleTIDTextureController : public TextureController
{
public:
    CycleTIDTextureController(CAurTexture* pTexture);
    virtual ~CycleTIDTextureController()
    {
    }
    virtual void Control();
    virtual void Init() {}
    virtual bool IsLinear()
    {
        return false;
    }
    virtual void ParseField(char* sField);

    float m_fCycleRate;
    int m_nLastTID;
    float m_fElapsed;
    bool m_bLoop;
    bool m_bFinished;
};

#endif
