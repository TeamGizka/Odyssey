#ifndef AURLIGHTMANAGER_H
#define AURLIGHTMANAGER_H

#include "aurlist.h"
#include "aurmodel.h"
#include "../Math3D/math3d.h"

class CAurObjectLightContainer;
class CAurRoom;
class Scene;

#define AUR_MINIMUM_SHADOW_COLOR 0.1f

#define AUR_INACTIVE_LIGHT_PRIORITY 100000.0f

#define AUR_MINIMUM_LIGHT_RADIUS 0.1f
#define AUR_LIGHT_ATTENUATION_SCALE 9.0f

#define AUR_EMITTER_LIGHT_MINIMUM_DISTANCE 0.000001f
#define AUR_EMITTER_LIGHT_DEFAULT_RADIUS 0.01f

#define AUR_PRIMARY_SHADOW_RADIUS 1000.0f

class LightManager
{
public:
    enum { MAX_ENABLED_LIGHTS = 3 };

    LightManager();
    ~LightManager();

    virtual void RemoveLight(PartLight* pLight, Scene* pScene);
    virtual void DebugPrintLightInfo(int nMaxLights, Vector vPosition);
    virtual void SetSceneLocalLights(List<PartLight*>& lstLights);
    virtual void UpdateOncePerSceneLights(const Vector& vPosition, float fTimeStep, float fRadius);
    virtual void SetupRenderLights(const Vector& vPosition, float fRadius, float fTimeStep,
                                   int nMaxLights, int nAffectType,
                                   CAurObjectLightContainer* pContainer);
    virtual PartLight* DetermineRimLightForThisPosition(const Vector& vPosition);
    // PC 0x0064CFB0
    virtual void SetupVolumeAffectingLights(const Vector& vPosition, float fRadius)
    {
        m_lstVolumeLights.m_nCount = 0;
        for (int i = 0; i < m_lstSceneLocalLights.m_nCount; i++)
        {
            PartLight* pLight = m_lstSceneLocalLights[i];
            float fDistanceX = AbsoluteValue(pLight->m_vWorldPosition.m_fX - vPosition.m_fX);
            float fDistanceY = AbsoluteValue(pLight->m_vWorldPosition.m_fY - vPosition.m_fY);
            if (fDistanceX - pLight->m_fRadius > fRadius + fRadius || fDistanceY - pLight->m_fRadius > fRadius + fRadius)
            {
                continue;
            }
            m_lstVolumeLights.Add(pLight);
            pLight->m_fPriorityValue = (fDistanceY * fDistanceY + fDistanceX * fDistanceX) / pLight->m_fRadius;
        }
    }
    virtual void SortAndPrioritizeLights(const Vector& vPosition);
    virtual void FadeIlluminationLightsInOut(float fTimeStep, int nMaxLights, int nAffectType,
                                             CAurObjectLightContainer* pContainer);
    virtual void SetupRenderLights(CAurObjectLightContainer* pContainer);
    virtual void SetupRenderLights(SafePointer<PartLight>* pLights, float* pfAlphas, int nLights);
    virtual void EnableThisLight(PartLight* pLight);
    virtual void DisableThisLight(PartLight* pLight);
    virtual void EnableBumpMapLights();
    virtual void DisableBumpMapLights();
    virtual void RefreshRenderLights();
    virtual void FilterSceneLocalLights();
    virtual void EnableHeadLight();
    virtual void FadeLightInOut(PartLight** ppLight, float* pfAlpha, PartLight* pNewLight,
                                float fTimeStep, float fFadeRate);
    virtual void FadeSceneAmbientInOut(PartLight** ppLight, float* pfAlpha, PartLight* pNewLight,
                                       float fTimeStep, float fFadeRate);

    bool GetAndSetIsChanged();
    List<PartLight*> GetRenderLights();
    List<float> GetRenderAlphas();
    Vector GetAmbientLightAtPosition(const Vector& vPosition, BOOL bDynamicOnly);
    void GetDiffuseLightColors(int nLights, Vector* pColors);
    void SetupVertexProgramLightShaderConstants(int nLights, bool bWorldSpace, bool bSkipAmbient);
    static char* SetupVertexProgramLights(char* sProgram, int nLights, bool bWorldSpace);

    float m_fFadeRate;
    bool m_bChanged;
    List<PartLight*> m_lstSceneLocalLights;
    List<PartLight*> m_lstVolumeLights;
    List<PartLight*> m_lstIlluminationLights;
    List<PartLight*> m_lstAmbientLights;
    List<PartLight*> m_lstShadowLights;
    List<PartLight*> m_lstRenderLights;
    List<float> m_lstRenderAlphas;
    List<bool> m_lstRenderEnabled;
    List<PartLight*> m_lstLensFlareLights;
    PartLight* m_pSceneAmbientLight;
    Vector m_vAmbient;
    CAurObjectLightContainer m_StaticLightContainer;
    CAurObjectLightContainer m_DynamicLightContainer;
};

int lightcmp(const void* pFirst, const void* pSecond);
int ambientlightcmp(const void* pFirst, const void* pSecond);
int rimlightcmp(const void* pFirst, const void* pSecond);
void SetLightGL(int nLight, const Vector& vPosition, const Vector& vColor,
                const float& fRadius, const int& bAmbientOnly);

#endif
