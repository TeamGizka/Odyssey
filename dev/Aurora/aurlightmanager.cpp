#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <d3dx9.h>

#include "aurlightmanager.h"
#include "aurmodel.h"
#include "aurscene.h"
#include "aurcamera.h"
#include "aurinternal.h"
#include "aurora.h"
#include "aurrenderdx.h"

#define AUR_RIM_LIGHT_MAXIMUM_PRIORITY 0.5625
#define AUR_MAX_ILLUMINATION_LIGHTS 3
#define AUR_AMBIENT_FADE_RATE 3.0f
#define AUR_DEBUG_LIGHT_HEIGHT 1.75f

Vector headlightambient(0.2f, 0.2f, 0.2f);
Vector headlightdiffuse(0.8f, 0.8f, 0.8f);
extern Scene* currentscene;

int enablerimlighting = 1;
int enablescenelocallights = 1;
// PC 0x0064B510
int lightcmp(const void* pFirst, const void* pSecond)
{
    PartLight* pLight1 = *(PartLight* const*)pFirst;
    PartLight* pLight2 = *(PartLight* const*)pSecond;
    MdlNodeLight* pNode1 = (MdlNodeLight*)pLight1->m_pNode;
    MdlNodeLight* pNode2 = (MdlNodeLight*)pLight2->m_pNode;
    int nPriority1 = pLight1->m_nPriority ? pLight1->m_nPriority : pNode1->m_nPriority;
    int nPriority2 = pLight2->m_nPriority ? pLight2->m_nPriority : pNode2->m_nPriority;
    if (nPriority1 != nPriority2)
        return nPriority1 - nPriority2;
    if (pLight1->m_nAffectType != pLight2->m_nAffectType)
        return pLight1->m_nAffectType - pLight2->m_nAffectType;
    if (pLight1->m_fPriorityValue < pLight2->m_fPriorityValue)
        return -1;
    if (pLight1->m_fPriorityValue > pLight2->m_fPriorityValue)
        return 1;
    return pLight2 < pLight1 ? 1 : -1;
}
// PC 0x0064B590
int ambientlightcmp(const void* pFirst, const void* pSecond)
{
    PartLight* pLight1 = *(PartLight* const*)pFirst;
    PartLight* pLight2 = *(PartLight* const*)pSecond;
    MdlNodeLight* pNode1 = (MdlNodeLight*)pLight1->m_pNode;
    MdlNodeLight* pNode2 = (MdlNodeLight*)pLight2->m_pNode;
    int nPriority1 = pLight1->m_nPriority ? pLight1->m_nPriority : pNode1->m_nPriority;
    int nPriority2 = pLight2->m_nPriority ? pLight2->m_nPriority : pNode2->m_nPriority;
    if (pLight1->m_fPriorityValue > 1.0f)
        return 1;
    if (pLight2->m_fPriorityValue > 1.0f)
        return -1;
    if (nPriority1 != nPriority2)
        return nPriority1 - nPriority2;
    if (pLight1->m_fPriorityValue < pLight2->m_fPriorityValue)
        return -1;
    if (pLight1->m_fPriorityValue > pLight2->m_fPriorityValue)
        return 1;
    if (pLight2 < pLight1)
        return 1;
    return -1;
}
// PC 0x0064B640
int rimlightcmp(const void* pFirst, const void* pSecond)
{
    PartLight* pLight1 = *(PartLight* const*)pFirst;
    PartLight* pLight2 = *(PartLight* const*)pSecond;
    if ((pLight1->m_nAffectType & 2) && !(pLight2->m_nAffectType & 2))
        return -1;
    if (!(pLight1->m_nAffectType & 2) && (pLight2->m_nAffectType & 2))
        return 1;
    if (pLight1->m_fPriorityValue < pLight2->m_fPriorityValue)
    {
        if (pLight2->m_fPriorityValue < AUR_RIM_LIGHT_MAXIMUM_PRIORITY &&
            pLight1->m_fRadius > pLight2->m_fRadius)
            return 1;
        return -1;
    }
    if (pLight1->m_fPriorityValue > pLight2->m_fPriorityValue)
    {
        if (pLight1->m_fPriorityValue < AUR_RIM_LIGHT_MAXIMUM_PRIORITY &&
            pLight2->m_fRadius > pLight1->m_fRadius)
            return -1;
        return 1;
    }
    if (pLight2 < pLight1)
        return 1;
    return -1;
}
// PC 0x0064B6F0
void LightManager::EnableHeadLight()
{
    Homogenize(headlightambient, 1.0f);
    Homogenize(headlightdiffuse, 1.0f);
    Homogenize(CurrentCamera->Gob::m_vPosition, 1.0f);
    AurEnableHeadLight();
}
// PC 0x0064B750
void LightManager::FadeSceneAmbientInOut(PartLight** ppLight, float* pfAlpha, PartLight* pNewLight,
                                         float fTimeStep, float fFadeRate)
{
    PartLight* pLight = *ppLight;
    if (pLight == 0 && pNewLight != 0)
    {
        *ppLight = pNewLight;
        pLight = pNewLight;
        if (((MdlNodeLight*)pLight->m_pNode->AsMdlNodeLight())->m_bFadingLight)
        {
            *pfAlpha = min(1.0f, fTimeStep * fFadeRate);
        }
        else
        {
            *pfAlpha = 1.0f;
        }
        pNewLight = 0;
    }
    else if (pLight == 0 || (pNewLight != 0 && pLight == pNewLight))
    {
        *pfAlpha = min(1.0f, fTimeStep * fFadeRate + *pfAlpha);
    }
    else if (((MdlNodeLight*)pLight->m_pNode->AsMdlNodeLight())->m_bFadingLight)
    {
        *pfAlpha -= fTimeStep * fFadeRate;
        if (*pfAlpha <= 0.0f)
        {
            *ppLight = pNewLight;
            pLight = pNewLight;
        }
    }
    else
    {
        *pfAlpha = 0.0f;
        *ppLight = pNewLight;
        pLight = pNewLight;
    }
    if (pLight != 0)
    {
        if (pNewLight != 0)
        {
            m_vAmbient = pLight->m_vColor * *pfAlpha + pNewLight->m_vColor * (1.0f - *pfAlpha);
            return;
        }
        m_vAmbient = pLight->m_vColor * *pfAlpha;
        return;
    }
    if (pNewLight != 0)
    {
        m_vAmbient = pNewLight->m_vColor * (1.0f - *pfAlpha);
        return;
    }
    m_vAmbient.m_fX = m_vAmbient.m_fY = m_vAmbient.m_fZ = 0.0f;
}
// PC 0x0064B960
void LightManager::FadeLightInOut(PartLight** ppLight, float* pfAlpha, PartLight* pNewLight,
                                  float fTimeStep, float fFadeRate)
{
    if (*ppLight == 0)
    {
        if (pNewLight == 0)
            return;
        *ppLight = pNewLight;
        if (((MdlNodeLight*)pNewLight->m_pNode->AsMdlNodeLight())->m_bFadingLight)
        {
            float fAlpha = fTimeStep * fFadeRate;
            if (fAlpha > pNewLight->m_fShadowAlpha)
                fAlpha = pNewLight->m_fShadowAlpha;
            *pfAlpha = fAlpha;
        }
        else
        {
            *pfAlpha = pNewLight->m_fShadowAlpha;
        }
        return;
    }
    if (pNewLight == 0)
    {
        if (((MdlNodeLight*)(*ppLight)->m_pNode->AsMdlNodeLight())->m_bFadingLight)
        {
            *pfAlpha -= fTimeStep * fFadeRate;
        }
        else
        {
            *pfAlpha = 0.0f;
        }
        if (*pfAlpha <= 0.0f)
        {
            *ppLight = 0;
        }
        return;
    }
    if (*ppLight != pNewLight)
    {
        if (((MdlNodeLight*)(*ppLight)->m_pNode->AsMdlNodeLight())->m_bFadingLight)
        {
            *pfAlpha -= fTimeStep * fFadeRate;
        }
        else
        {
            *pfAlpha = 0.0f;
        }
        if (*pfAlpha <= 0.0f)
        {
            *ppLight = pNewLight;
            if (((MdlNodeLight*)pNewLight->m_pNode->AsMdlNodeLight())->m_bFadingLight)
            {
                float fAlpha = fTimeStep * fFadeRate;
                if (fAlpha > pNewLight->m_fShadowAlpha)
                    fAlpha = pNewLight->m_fShadowAlpha;
                *pfAlpha = fAlpha;
            }
            else
            {
                *pfAlpha = pNewLight->m_fShadowAlpha;
            }
        }
        return;
    }
    float fAlpha = fTimeStep * fFadeRate + *pfAlpha;
    if (fAlpha > (*ppLight)->m_fShadowAlpha)
        fAlpha = (*ppLight)->m_fShadowAlpha;
    *pfAlpha = fAlpha;
}
// PC 0x0064BAA0
void LightManager::SetupRenderLights(CAurObjectLightContainer* pContainer)
{
    SetupRenderLights(pContainer->m_pRenderLights, pContainer->m_pfRenderAlphas,
                      pContainer->m_nRenderLights);
}
// PC 0x0064BAC0
PartLight* LightManager::DetermineRimLightForThisPosition(const Vector& vPosition)
{
    PartLight* pRimLight = 0;
    if (!enablerimlighting)
        return 0;
    for (int i = 0; i < m_lstIlluminationLights.m_nCount; i++)
    {
        PartLight* pLight = m_lstIlluminationLights[i];
        if ((pLight->m_vRimLightColor.m_fX != 0.0f || pLight->m_vRimLightColor.m_fY != 0.0f || pLight->m_vRimLightColor.m_fZ != 0.0f) &&
            (pLight->m_nAffectType & 2) &&
            pLight->m_fPriorityValue < AUR_RIM_LIGHT_MAXIMUM_PRIORITY &&
            (pRimLight == 0 || rimlightcmp(&pLight, &pRimLight) > 0))
        {
            Vector vFromCamera;
            Vector vFromLight;
            vFromCamera = vPosition - CurrentCamera->Gob::m_vPosition;
            vFromLight = vPosition - pLight->m_vWorldPosition;
            if (vFromLight * vFromCamera < 0.0f)
                pRimLight = pLight;
        }
    }
    return pRimLight;
}
// PC 0x0064BC50
bool LightManager::GetAndSetIsChanged()
{
    bool bChanged = m_bChanged;
    m_bChanged = false;
    return bChanged;
}
// PC 0x0064BC60
LightManager::~LightManager()
{
}
// [INFERRED] K2 closes its light loops by switching the unused slots off (aurlightmanager.cpp GetNearestLights,
// EnableHighestPriorityLights: for (j = nLights; j < MAX_ENABLED_LIGHTS; j++) GLRender_DisableLight(j + 1)).
// Jade's D3D9 renderer has no fixed-function light, so the call compiles out; the loop's read of nLight is what
// keeps the counter in a register in the PC image.
static inline void GLRender_DisableLight(unsigned long nLight)
{
}
// PC 0x0064BD80
void LightManager::RefreshRenderLights()
{
    int nLight = 1;
    Vector vColor;
    for (int i = 0; i < m_lstRenderLights.m_nCount; i++)
    {
        if (m_lstRenderEnabled[i])
        {
            PartLight* pLight = m_lstRenderLights[i];
            vColor = pLight->m_vColor * (m_lstRenderAlphas[i] * pLight->m_fMultiplier);
            vColor = VectorMin(vColor, pLight->m_vColor);
            Homogenize(vColor, 1.0f);
            Homogenize(pLight->m_vWorldPosition, 1.0f);
            nLight++;
        }
    }
    for (int j = nLight; j < MAX_ENABLED_LIGHTS; j++)
    {
        GLRender_DisableLight(j);
    }

    currentscene->m_vAmbient = m_vAmbient;
    for (int j = 0; j < m_lstAmbientLights.m_nCount; j++)
    {
        PartLight* pLight = m_lstAmbientLights[j];
        currentscene->m_vAmbient += pLight->m_vColor * pLight->m_fFadeAlpha;
    }
    currentscene->m_vAmbient = VectorMin(Vector(1.0f, 1.0f, 1.0f), currentscene->m_vAmbient);
}
// PC 0x0064BF40
void LightManager::DebugPrintLightInfo(int nMaxLights, Vector vPosition)
{
    if (m_lstIlluminationLights.m_nCount == 0)
    {
        AurPostString("<No active dynamic lights>", 2, 8, 0.25f);
        return;
    }
    AurPostString("        Name   Prior  Rad     Dist(x,y)     Height", 2, 8, 0.25f);
    for (int i = 0; i < m_lstIlluminationLights.m_nCount; i++)
    {
        char szColor[4];
        if (i == 0)
        {
            sprintf(szColor, "R");
        }
        else if (i == 1)
        {
            sprintf(szColor, "G");
        }
        else if (i == 2)
        {
            sprintf(szColor, "B");
        }
        else if (i == 3)
        {
            sprintf(szColor, "Y");
        }
        float fDistanceX = AbsoluteValue(m_lstIlluminationLights[i]->m_vWorldPosition.m_fX - vPosition.m_fX);
        float fDistanceY = AbsoluteValue(m_lstIlluminationLights[i]->m_vWorldPosition.m_fY - vPosition.m_fY);
        float fHeight = m_lstIlluminationLights[i]->m_vWorldPosition.m_fZ - (vPosition.m_fZ + AUR_DEBUG_LIGHT_HEIGHT);
        MdlNode* pNode = m_lstIlluminationLights[i]->m_pNode;
        char szLine[64];
        sprintf(szLine, "%s:%s  %d  %6.2f (%6.2f, %6.2f) %6.2f", szColor,
                pNode->TranslateNodeName(), ((MdlNodeLight*)pNode)->m_nPriority,
                m_lstIlluminationLights[i]->m_fRadius, fDistanceX, fDistanceY,
                fHeight);
        AurPostString(szLine, 2, i + 9, 0.25f);
    }
}
// PC 0x0064C100
void LightManager::EnableThisLight(PartLight* pLight)
{
    int nIndex = m_lstRenderLights.IndexOf(pLight);
    if (nIndex >= 0)
        m_lstRenderEnabled[nIndex] = true;
}
// PC 0x0064C140
void LightManager::DisableThisLight(PartLight* pLight)
{
    int nIndex = m_lstRenderLights.IndexOf(pLight);
    if (nIndex >= 0)
        m_lstRenderEnabled[nIndex] = false;
}
// PC 0x0064C180
Vector LightManager::GetAmbientLightAtPosition(const Vector& vPosition, int nMaxLights)
{
    int nLights = 0;
    Vector vAmbient;
    for (int i = 0; i < m_lstRenderLights.m_nCount && nLights < nMaxLights; i++)
    {
        if (m_lstRenderEnabled[i])
        {
            PartLight* pLight = m_lstRenderLights[i];
            nLights++;
            if (pLight->m_bAmbientOnly)
            {
                float fAlpha = m_lstRenderAlphas[i];
                float fDistanceSqr = magnitudesqr(pLight->m_vPosition - vPosition);
                float fRadiusSqr = pLight->m_fRadius * pLight->m_fRadius;
                float fAttenuation = 1.0f / (fDistanceSqr * (AUR_LIGHT_ATTENUATION_SCALE / (fRadiusSqr + fRadiusSqr)) + 1.0f);
                vAmbient += pLight->m_vColor * (fAttenuation * fAlpha);
            }
        }
    }
    return vAmbient;
}
// PC 0x0064C2A0
void LightManager::GetDiffuseLightColors(int nLights, Vector* pColors)
{
    int nColor = 0;
    for (int i = 0; i < m_lstRenderLights.m_nCount && nColor < nLights; i++)
    {
        if (m_lstRenderEnabled[i])
        {
            PartLight* pLight = m_lstRenderLights[i];
            if (pLight->m_bAmbientOnly)
            {
                pColors[nColor].m_fX = 0.0f;
                pColors[nColor].m_fY = 0.0f;
                pColors[nColor].m_fZ = 0.0f;
            }
            else
                pColors[nColor] = pLight->m_vColor * m_lstRenderAlphas[i];
            nColor++;
        }
    }
    while (nColor < nLights)
    {
        Vector& vColor = pColors[nColor++];
        vColor.m_fX = 0.0f;
        vColor.m_fY = 0.0f;
        vColor.m_fZ = 0.0f;
    }
}
// PC 0x0064C360
void LightManager::SetupVertexProgramLightShaderConstants(int nLights, bool bWorldSpace, bool bCameraSpace)
{
    if (CurrentCamera == 0)
        return;
    // The constants of the camera
    {
        Matrix mOrientation = CurrentCamera->Gob::m_qOrientation.getmatrix();
        Vector vCamera = CurrentCamera->Gob::m_vPosition;
        float afConstant[4];
        afConstant[0] = mOrientation.m_vFirst.m_fX;
        afConstant[1] = mOrientation.m_vSecond.m_fX;
        afConstant[2] = mOrientation.m_vThird.m_fX;
        afConstant[3] = vCamera.m_fX;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(92, afConstant, 1);
        afConstant[0] = mOrientation.m_vFirst.m_fY;
        afConstant[1] = mOrientation.m_vSecond.m_fY;
        afConstant[2] = mOrientation.m_vThird.m_fY;
        afConstant[3] = vCamera.m_fY;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(91, afConstant, 1);
        afConstant[0] = mOrientation.m_vFirst.m_fZ;
        afConstant[1] = mOrientation.m_vSecond.m_fZ;
        afConstant[2] = mOrientation.m_vThird.m_fZ;
        afConstant[3] = vCamera.m_fZ;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(90, afConstant, 1);
        afConstant[0] = 0.0f;
        afConstant[1] = 0.0f;
        afConstant[2] = 0.0f;
        afConstant[3] = 1.0f;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(89, afConstant, 1);
        afConstant[0] = 1.0f;
        afConstant[1] = 1.0f;
        afConstant[2] = 1.0f;
        afConstant[3] = 0.0f;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(15, afConstant, 1);
        afConstant[0] = CurrentCamera->Gob::m_vPosition.m_fX;
        afConstant[1] = CurrentCamera->Gob::m_vPosition.m_fY;
        afConstant[2] = CurrentCamera->Gob::m_vPosition.m_fZ;
        afConstant[3] = 1.0f;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(88, afConstant, 1);
    }
    int nLight = 0;
    int nRegister = 87;
    for (int i = 0; i < m_lstRenderLights.m_nCount && nLight < nLights; i++)
    {
        if (m_lstRenderEnabled[i])
        {
            float fAlpha = m_lstRenderAlphas[i];
            nLight++;
            Vector vAmbient;
            Vector vDiffuse;
            if (m_lstRenderLights[i]->m_bAmbientOnly)
                vAmbient = m_lstRenderLights[i]->m_vColor * fAlpha;
            else
                vDiffuse = m_lstRenderLights[i]->m_vColor * fAlpha;
            if (bCameraSpace)
            {
                Vector vPosition;
                vPosition = -CurrentCamera->Gob::m_qOrientation * (m_lstRenderLights[i]->m_vWorldPosition - CurrentCamera->Gob::m_vPosition);
                D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister,
                    D3DXVECTOR4(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ, 0.0f), 1);
            }
            else
            {
                D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister,
                    D3DXVECTOR4(m_lstRenderLights[i]->m_vWorldPosition.m_fX, m_lstRenderLights[i]->m_vWorldPosition.m_fY, m_lstRenderLights[i]->m_vWorldPosition.m_fZ, 0.0f), 1);
            }
            nRegister--;
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister,
                D3DXVECTOR4(vAmbient.m_fX, vAmbient.m_fY, vAmbient.m_fZ, 1.0f), 1);
            nRegister--;
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister,
                D3DXVECTOR4(vDiffuse.m_fX, vDiffuse.m_fY, vDiffuse.m_fZ, 1.0f), 1);
            nRegister--;
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister,
                D3DXVECTOR4(0.0f, 0.0f, 0.0f, 1.0f), 1);
            float fRadius = m_lstRenderLights[i]->m_fRadius;
            nRegister--;
            D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister,
                D3DXVECTOR4(1.0f, 0.0f, AUR_LIGHT_ATTENUATION_SCALE / (fRadius * fRadius + fRadius * fRadius), 1.0f), 1);
            nRegister--;
        }
    }
    for (; nLight < nLights; nLight++)
    {
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister, D3DXVECTOR4(0.0f, 0.0f, 0.0f, 0.0f), 1);
        nRegister--;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister, D3DXVECTOR4(0.0f, 0.0f, 0.0f, 1.0f), 1);
        nRegister--;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister, D3DXVECTOR4(0.0f, 0.0f, 0.0f, 1.0f), 1);
        nRegister--;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister, D3DXVECTOR4(0.0f, 0.0f, 0.0f, 1.0f), 1);
        nRegister--;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(nRegister, D3DXVECTOR4(1.0f, 1.0f, 1.0f, 1.0f), 1);
        nRegister--;
    }
}
// PC 0x0064CAB0
LightManager::LightManager()
{
    m_pSceneAmbientLight = 0;
    m_fFadeRate = 1.0f;
    m_bChanged = true;
}
// PC 0x0064CB90
void LightManager::RemoveLight(PartLight* pLight, Scene* pScene)
{
    m_lstSceneLocalLights.RemoveAny(pLight);
    m_lstVolumeLights.RemoveAny(pLight);
    m_lstIlluminationLights.RemoveAny(pLight);
    m_lstAmbientLights.RemoveAny(pLight);
    m_lstShadowLights.RemoveAny(pLight);
    int nIndex = m_lstRenderLights.IndexOf(pLight);
    if (nIndex >= 0)
    {
        m_lstRenderLights.DelIndex(nIndex);
        m_lstRenderAlphas.DelIndex(nIndex);
        m_lstRenderEnabled.DelIndex(nIndex);
    }
    m_lstLensFlareLights.RemoveAny(pLight);
    if (m_pSceneAmbientLight == pLight)
        m_pSceneAmbientLight = 0;
}
// PC 0x0064CC80
void LightManager::SetSceneLocalLights(List<PartLight*>& lstLights)
{
    m_lstSceneLocalLights = lstLights;
    m_lstLensFlareLights.m_nCount = 0;
    for (int i = 0; i < m_lstSceneLocalLights.m_nCount; i++)
    {
        PartLight* pLight = m_lstSceneLocalLights[i];
        if (((MdlNodeLight*)pLight->m_pNode)->m_lstFlareColorShifts.m_nCount > 0)
            m_lstLensFlareLights.Add(pLight);
    }
}
// PC 0x0064CCF0
void LightManager::UpdateOncePerSceneLights(const Vector& vPosition, float fTimeStep, float fRadius)
{
    FilterSceneLocalLights();
    SetupVolumeAffectingLights(vPosition, fTimeStep);

    List<PartLight*> lstSceneAmbientLights;
    for (int i = 0; i < m_lstVolumeLights.m_nCount; i++)
    {
        PartLight*& pLight = m_lstVolumeLights[i];
        if (pLight->m_bSceneAmbientOnly)
            lstSceneAmbientLights.Add(pLight);
    }
    for (int j = 0; j < lstSceneAmbientLights.m_nCount; j++)
    {
        PartLight* pLight = lstSceneAmbientLights[j];
        Vector vDiff(pLight->m_vWorldPosition.m_fX - vPosition.m_fX,
                     pLight->m_vWorldPosition.m_fY - vPosition.m_fY, 0.0f);
        pLight->m_fPriorityValue = magnitude(vDiff) / pLight->m_fRadius;
    }
    PartLight* pSceneAmbientLight = 0;
    if (lstSceneAmbientLights.m_nCount > 0)
    {
        qsort(lstSceneAmbientLights.m_pList, lstSceneAmbientLights.m_nCount, sizeof(PartLight*), ambientlightcmp);
        pSceneAmbientLight = lstSceneAmbientLights[0];
    }

    float fAlpha;
    if (m_pSceneAmbientLight)
        fAlpha = m_pSceneAmbientLight->m_fFadeAlpha;
    FadeSceneAmbientInOut(&m_pSceneAmbientLight, &fAlpha, pSceneAmbientLight, fRadius, AUR_AMBIENT_FADE_RATE);
    if (m_pSceneAmbientLight)
        m_pSceneAmbientLight->m_fFadeAlpha = fAlpha;

    if (CAurInternal::m_nHeadLightEnabled == 1)
        EnableHeadLight();
    else
        AurDisableHeadLight();
}
// PC 0x0064CE80
void LightManager::FilterSceneLocalLights()
{
    List<PartLight*> lstLights;
    if (enablescenelocallights)
    {
        for (int i = 0; i < m_lstSceneLocalLights.m_nCount; i++)
        {
            PartLight* pLight = m_lstSceneLocalLights[i];
            if (pLight->m_fRadius <= 0.0f || !(pLight->m_vColor != Vector()) || pLight->m_nAffectType == 0)
                continue;
            lstLights.Add(pLight);
        }
    }
    m_lstSceneLocalLights = lstLights;
}
// PC 0x0064CFB0
void LightManager::SetupVolumeAffectingLights(const Vector& vPosition, float fRadius)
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
// PC 0x0064D0A0
void LightManager::SortAndPrioritizeLights(const Vector& vPosition)
{
    int i;
    for (i = 0; i < m_lstVolumeLights.m_nCount; i++)
    {
        PartLight* pLight = m_lstVolumeLights[i];
        Vector vOffset(pLight->m_vWorldPosition.m_fX - vPosition.m_fX,
                       pLight->m_vWorldPosition.m_fY - vPosition.m_fY, 0.0f);
        pLight->m_fPriorityValue = magnitude(vOffset) / pLight->m_fRadius;
    }
    m_lstAmbientLights.m_nCount = 0;
    m_lstIlluminationLights.m_nCount = 0;
    m_lstShadowLights.m_nCount = 0;
    for (i = 0; i < m_lstVolumeLights.m_nCount; i++)
    {
        PartLight* pLight = m_lstVolumeLights[i];
        if (!pLight->m_bAmbientOnly)
        {
            if (!pLight->m_bSceneAmbientOnly)
                m_lstIlluminationLights.Add(pLight);
        }
        else if (!pLight->m_bSceneAmbientOnly)
        {
            m_lstAmbientLights.Add(pLight);
        }
    }
    qsort(m_lstIlluminationLights.m_pList, m_lstIlluminationLights.m_nCount, sizeof(PartLight*), lightcmp);
    qsort(m_lstAmbientLights.m_pList, m_lstAmbientLights.m_nCount, sizeof(PartLight*), ambientlightcmp);
    for (i = 0; i < m_lstIlluminationLights.m_nCount && i < AUR_MAX_ILLUMINATION_LIGHTS; i++)
    {
        PartLight* pLight = m_lstIlluminationLights[i];
        if (pLight->m_nAffectType & 2)
        {
            m_lstShadowLights.Add(pLight);
            return;
        }
    }
}
// PC 0x0064D220
void LightManager::SetupRenderLights(SafePointer<PartLight>* pLights, float* pfAlphas, int nLights)
{
    m_bChanged = true;
    if (nLights <= m_lstRenderAlphas.m_nAllocated)
    {
        m_lstRenderLights.m_nCount = nLights;
        m_lstRenderAlphas.m_nCount = nLights;
        m_lstRenderEnabled.m_nCount = nLights;
    }
    else
    {
        m_lstRenderLights.m_nCount = 0;
        m_lstRenderAlphas.m_nCount = 0;
        m_lstRenderEnabled.m_nCount = 0;
        m_lstRenderLights.SetSize(nLights);
        m_lstRenderAlphas.SetSize(nLights);
        m_lstRenderEnabled.SetSize(nLights);
    }

    int nRenderLights = 0;
    int i;
    if (pfAlphas)
    {
        for (i = 0; i < nLights; i++)
        {
            if (pLights[i])
            {
                m_lstRenderLights[nRenderLights] = pLights[i];
                m_lstRenderAlphas[nRenderLights] = pfAlphas[i];
                m_lstRenderEnabled[nRenderLights] = true;
                nRenderLights++;
            }
        }
    }
    else
    {
        for (i = 0; i < nLights; i++)
        {
            if (pLights[i])
            {
                m_lstRenderLights[nRenderLights] = pLights[i];
                m_lstRenderAlphas[nRenderLights] = 1.0f;
                m_lstRenderEnabled[nRenderLights] = true;
                nRenderLights++;
            }
        }
    }
    m_lstRenderLights.m_nCount = nRenderLights;
    m_lstRenderAlphas.m_nCount = nRenderLights;
    m_lstRenderEnabled.m_nCount = nRenderLights;
    RefreshRenderLights();
}
// PC 0x0064D4B0
void LightManager::EnableBumpMapLights()
{
    List<PartLight*> lstLights = m_lstShadowLights;
    for (int i = 0; i < lstLights.m_nCount; i++)
        EnableThisLight(lstLights[i]);
    RefreshRenderLights();
}
// PC 0x0064D540
void LightManager::DisableBumpMapLights()
{
    List<PartLight*> lstLights = m_lstShadowLights;
    for (int i = 0; i < lstLights.m_nCount; i++)
        DisableThisLight(lstLights[i]);
    RefreshRenderLights();
}
// PC 0x0064D7B0
void LightManager::FadeIlluminationLightsInOut(float fTimeStep, int nMaxLights, int nAffectType,
                                               CAurObjectLightContainer* pContainer)
{
    if (nMaxLights >= AUR_MAX_ILLUMINATION_LIGHTS)
        nMaxLights = AUR_MAX_ILLUMINATION_LIGHTS;
    SafePointer<PartLight>* pRenderLights = pContainer->m_pRenderLights;
    float* pfRenderAlphas = pContainer->m_pfRenderAlphas;
    int nOldLights = pContainer->m_nRenderLights;
    PartLight* apLights[AUR_MAX_ILLUMINATION_LIGHTS];
    float afAlphas[AUR_MAX_ILLUMINATION_LIGHTS];
    int nLights = 0;
    int i;
    for (i = 0; i < m_lstIlluminationLights.m_nCount && nLights < nMaxLights; i++)
    {
        PartLight* pLight = m_lstIlluminationLights[i];
        if ((pLight->m_nAffectType & nAffectType) == nAffectType)
            apLights[nLights++] = pLight;
    }
    List<PartLight*> lstFadingLights;
    List<float> lstFadingAlphas;
    int nSame = 0;
    while (nSame < nLights && nSame < nOldLights && apLights[nSame] == pRenderLights[nSame])
    {
        afAlphas[nSame] = pfRenderAlphas[nSame];
        nSame++;
    }
    for (i = nSame; i < nOldLights; i++)
    {
        if (pRenderLights[i])
        {
            int j;
            for (j = nSame; j < nLights; j++)
            {
                if (apLights[j] == pRenderLights[i])
                    break;
            }
            if (j == nLights)
            {
                lstFadingLights.Add(pRenderLights[i]);
                lstFadingAlphas.Add(pfRenderAlphas[i]);
            }
        }
    }
    for (i = nSame; i < nLights; i++)
    {
        int nOldLight = -1;
        for (int j = nSame; j < nOldLights; j++)
        {
            if (pRenderLights[j] == apLights[i])
            {
                nOldLight = j;
                break;
            }
        }
        if (nOldLight >= 0)
            afAlphas[i] = pfRenderAlphas[nOldLight];
        else
            afAlphas[i] = 0.0f;
    }
    for (i = 0; i < nLights; i++)
    {
        if (((MdlNodeLight*)apLights[i]->m_pNode)->m_bFadingLight)
        {
            float fAlpha = afAlphas[i] + fTimeStep * AUR_AMBIENT_FADE_RATE;
            afAlphas[i] = 1.0f < fAlpha ? 1.0f : fAlpha;
        }
        else
        {
            afAlphas[i] = 1.0f;
        }
    }
    for (i = 0; i < lstFadingLights.m_nCount; i++)
    {
        if (((MdlNodeLight*)lstFadingLights[i]->m_pNode)->m_bFadingLight)
            lstFadingAlphas[i] -= fTimeStep * AUR_AMBIENT_FADE_RATE;
        else
            lstFadingAlphas[i] = 0.0f;
    }
    for (i = 0; i < lstFadingLights.m_nCount && nLights < nMaxLights; i++)
    {
        if (lstFadingAlphas[i] > 0.0f)
        {
            apLights[nLights] = lstFadingLights[i];
            afAlphas[nLights] = lstFadingAlphas[i];
            nLights++;
        }
    }
    if (nLights > pContainer->m_nAllocatedLights)
    {
        for (i = 0; i < nOldLights; i++)
            pRenderLights[i] = 0;
        delete[] pRenderLights;
        delete[] pfRenderAlphas;
        pRenderLights = new SafePointer<PartLight>[nLights];
        pfRenderAlphas = new float[nLights];
        pContainer->m_pRenderLights = pRenderLights;
        pContainer->m_pfRenderAlphas = pfRenderAlphas;
        pContainer->m_nAllocatedLights = nLights;
        pContainer->m_nRenderLights = nLights;
    }
    else
    {
        for (i = nLights; i < nOldLights; i++)
            pRenderLights[i] = 0;
        pContainer->m_nRenderLights = nLights;
    }
    for (i = 0; i < nLights; i++)
    {
        pRenderLights[i] = apLights[i];
        pfRenderAlphas[i] = afAlphas[i];
    }
    PartLight* pCurrentShadowLight = pContainer->m_pShadowLight;
    PartLight* pShadowLight = 0;
    for (i = 0; i < nLights; i++)
    {
        if (apLights[i]->m_bShadow)
        {
            pShadowLight = apLights[i];
            break;
        }
    }
    FadeLightInOut(&pCurrentShadowLight, &pContainer->m_fShadowAlpha, pShadowLight, fTimeStep,
                   AUR_AMBIENT_FADE_RATE);
    pContainer->m_pShadowLight = pCurrentShadowLight;
}
// PC 0x0064DE70
void LightManager::SetupRenderLights(const Vector& vPosition, float fRadius, float fTimeStep,
                                     int nMaxLights, int bDynamicOnly,
                                     CAurObjectLightContainer* pContainer)
{
    SetupVolumeAffectingLights(vPosition, fRadius);
    SortAndPrioritizeLights(vPosition);
    if (pContainer)
    {
        FadeIlluminationLightsInOut(fTimeStep, nMaxLights, bDynamicOnly, pContainer);
        SetupRenderLights(pContainer->m_pRenderLights, pContainer->m_pfRenderAlphas,
                          pContainer->m_nRenderLights);
    }
    else
    {
        List<SafePointer<PartLight> > lstLights;
        int nLights = min(nMaxLights, m_lstIlluminationLights.m_nCount);
        lstLights.SetSize(nLights);
        for (int i = 0; i < nLights; i++)
            lstLights[i] = m_lstIlluminationLights[i];
        SetupRenderLights(lstLights.m_pList, 0, nLights);
    }
}
