#include <windows.h>
#include <stdio.h>
#include <new>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
#include <time.h>
#include "aurora.h"
#include "aurinternal.h"
#include "aurmodel.h"
#include "aurgrass.h"
#include "aurrenderdx.h"
#include "aurtexman.h"
#include "aurcamera.h"
class CAurTexture;
void AurTextureRelease(CAurTexture* pTexture);
void AurTextureAddRef(CAurTexture* pTexture);
void AurTextureMakeCurrent();
void AurTextureUpdateCurrentFrame();
bool PostProcessedNormalsEqual(const Vector& vFirst, const Vector& vSecond);
bool PostProcessedVertexAlphasEqual(const float& fFirst, const float& fSecond);
char* GetToken(char** psLine);

Model* FindModel(char* sName);


char versionstring[32];
const float sleepseconds = 0.0f;
float memoryfree = 0.0f;
CAurTexture* g_pDebugSquareTexture = NULL;
extern const int debugsquareblend = 0;
extern const int debugsquareframe = -1;
bool disablepostprocessing = false;


bool* g_rgbFaceMaterialsTable = NULL;
int g_nFaceMaterialsNum = 0;
unsigned int g_rgbaPauseOverlayColor = 0x7f000000;
int AUR_FACEMATERIAL_TRIGGER = 0x40000000;
bool g_bAurGobLODEnabled = true;
enum { AUR_DELAY_FREE_FRAMES = 2 };
int g_nDelayFreeTexturesThisFrame = 0;
List<CAurTexture*> g_lstDelayFreeTextures[AUR_DELAY_FREE_FRAMES];

// PC 0x005D4A50
CAurInternal* NewCAurora()
{
    return CAurInternal::NewCAuroraInstance();
}

void DestroyCAurora()
{
    CAurInternal::DestroyCAuroraInstance();
}

void sleep(long nMilliseconds)
{
    clock_t nEndTime = clock() + nMilliseconds;
    while (nEndTime > clock())
        ;
}

// PC 0x005D4A60
void AurMakeCurrent()
{
    if (sleepseconds != 0.0f)
    {
        sleep((long)(sleepseconds * 1000.0f));
    }
    MEMORYSTATUS cStatus;
    GlobalMemoryStatus(&cStatus);
    memoryfree = cStatus.dwAvailPhys / 1024.0f;
    AurTextureMakeCurrent();
}

int AurAddDrawableSquare(float* pVertices, unsigned long nColor)
{
    unsigned long nPool;
    nPool = D3DRender::RequestPool(Aurora::POOL_VERTEX, 5 * sizeof(RenderVertexVTC), 0, POOL_FORMAT_VTC, &nPool);
    RenderVertexVTC* pSquare = (RenderVertexVTC*)D3DRender::LockPool(nPool, 0, 0, D3DLOCK_DISCARD);

    pSquare[0].SetTexCoord(0.0f, 0.0f);
    pSquare[1].SetTexCoord(1.0f, 0.0f);
    pSquare[2].SetTexCoord(1.0f, 1.0f);
    pSquare[3].SetTexCoord(0.0f, 1.0f);
    for (int i = 0; i < 4; i++)
    {
        pSquare[i].position[0] = pVertices[3 * i];
        pSquare[i].position[1] = pVertices[3 * i + 1];
        pSquare[i].position[2] = pVertices[3 * i + 2];
        pSquare[i].color = nColor;
    }
    pSquare[4] = pSquare[0];

    D3DRender::UnlockPool(nPool);
    D3DRender::AddSquareToRender(nPool);
    return nPool;
}

void AurRemoveDrawableSquare(unsigned long nSquare)
{
    if (nSquare != D3DRender::INVALID_POOL)
    {
        D3DRender::RemoveSquareToRender(nSquare);
    }
}

void AurRemoveAllDrawableSquares()
{
    D3DRender::RemoveAllDrawableSquares();
}

char* debugsquaretexture(char* sArguments)
{
    if (g_pDebugSquareTexture)
    {
        AurTextureRelease(g_pDebugSquareTexture);
        g_pDebugSquareTexture = NULL;
    }
    if (sArguments == NULL || *sArguments == 0)
    {
        return "Texture pointer == NULL";
    }
    g_pDebugSquareTexture = AurTextureGet(sArguments);
    AurTextureMakeCurrent();
    if (g_pDebugSquareTexture == NULL)
    {
        return "Texture pointer == NULL";
    }
    if (g_pDebugSquareTexture->IsNull())
    {
        return "Texture is null texture";
    }
    if (g_pDebugSquareTexture->IsInvalid())
    {
        return "Texture is null texture";
    }
    return "Texture pointer valid";
}

char* addsquaretorender(char* sArguments)
{
    static char sResult[12];
    float afVertices[12];
    int nValues = sscanf(sArguments, "%g %g %g  %g %g %g  %g %g %g  %g %g %g", &afVertices[0], &afVertices[1],
                         &afVertices[2], &afVertices[3], &afVertices[4], &afVertices[5], &afVertices[6],
                         &afVertices[7], &afVertices[8], &afVertices[9], &afVertices[10], &afVertices[11]);
    if (nValues < 6)
    {
        float fX = 0.0f;
        float fY = 0.0f;
        float fZ = 0.0f;
        if (nValues >= 3)
        {
            fX = afVertices[0];
            fY = afVertices[1];
            fZ = afVertices[2];
        }
        afVertices[0] = fX - 10.0f;
        afVertices[1] = fY - 10.0f;
        afVertices[2] = fZ;
        afVertices[3] = fX + 10.0f;
        afVertices[4] = fY - 10.0f;
        afVertices[5] = fZ;
        afVertices[6] = fX + 10.0f;
        afVertices[7] = fY + 10.0f;
        afVertices[8] = fZ;
        afVertices[9] = fX - 10.0f;
        afVertices[10] = fY + 10.0f;
        afVertices[11] = fZ;
    }
    unsigned long nSquare = AurAddDrawableSquare(afVertices, 0xffffffff);
    sprintf(sResult, "%u", nSquare);
    return sResult;
}

char* removesquaretorender(char* sArguments)
{
    AurRemoveDrawableSquare(atoi(GetToken(&sArguments)));
    return "SUCKS-EGGS";
}

char* removeallsquarestorender(char* sArguments)
{
    AurRemoveAllDrawableSquares();
    return "Success";
}

// PC 0x005D4AA0
CAurPathInfo::CAurPathInfo()
{
    m_pfCoordinates = NULL;
    m_nCoordinates = 0;
}
// PC 0x005D4AC0
void AurInitExtensions()
{
    D3DRender::InitExtensions();
}

char* AurGetVersionString(char* sArguments)
{
    sprintf(versionstring, "JE0031a");
    return versionstring;
}

// PC 0x005D4AD0
const char* AurGetVersionStringOfAurIOVersion(int nVersion)
{
    const char* sVersion;
    switch (nVersion)
    {
    case 3:
        sVersion = "JE0027";
        break;
    case 4:
        sVersion = "JE0028";
        break;
    case 5:
        sVersion = "JE0029";
        break;
    case 6:
        sVersion = "JE0030";
        break;
    case 7:
        sVersion = "JE0031";
        break;
    default:
        sVersion = "INVALID";
        break;
    }
    return sVersion;
}

bool QueryPointInFrustrum(Vector& vPoint, float fRadius)
{
    Camera* pCamera = (Camera*)FindGob("camera");
    for (int i = 0; i < pCamera->m_lstViewVolume.m_nCount; i++)
    {
        if (SphereAbovePlane(vPoint, fRadius, pCamera->m_lstViewVolume[i]) > 0.0f)
        {
            return false;
        }
    }
    return true;
}

void AurGetGLError()
{
}

void AurSetPauseOverlayColor(float fRed, float fGreen, float fBlue, float fAlpha)
{
    g_rgbaPauseOverlayColor = ((unsigned int)(fAlpha * 255.0f) << 24) |
                              ((unsigned int)(fRed * 255.0f) << 16) |
                              ((unsigned int)(fGreen * 255.0f) << 8) |
                              (unsigned int)(fBlue * 255.0f);
}

char* testsetpausecolor(char* sArguments)
{
    double fRed = atof(GetToken(&sArguments));
    double fGreen = atof(GetToken(&sArguments));
    double fBlue = atof(GetToken(&sArguments));
    double fAlpha = atof(GetToken(&sArguments));
    g_rgbaPauseOverlayColor = ((unsigned int)(fAlpha * 255.0) << 24) |
                              ((unsigned int)(fRed * 255.0) << 16) |
                              ((unsigned int)(fGreen * 255.0) << 8) |
                              (unsigned int)(fBlue * 255.0);
    return "SUCCESS";
}

// PC 0x005D4B20
void AurEnableSpeedBlur()
{
    D3DRender::EnableSpeedBlur();
}
// PC 0x005D4B30
void AurDisableSpeedBlur()
{
    D3DRender::m_bSpeedBlurEnabled = false;
}

char* startblur(char* sArguments)
{
    AurEnableSpeedBlur();
    return "blah";
}

char* endblur(char* sArguments)
{
    AurDisableSpeedBlur();
    return "blah";
}

// PC 0x005D4B40
void AurEnableSaturation()
{
    D3DRender::m_bSaturationEnabled = true;
}
// PC 0x005D4B50
void AurDisableSaturation()
{
    D3DRender::m_bSaturationEnabled = false;
}
// PC 0x005D4B60
void AurEnableScanNoise()
{
    D3DRender::m_bScanNoiseEnabled = true;
}
// PC 0x005D4B70
void AurDisableScanNoise()
{
    D3DRender::m_bScanNoiseEnabled = false;
}
// PC 0x005D4B80
void AurSetSaturationParams(const Vector& vColor, float fSaturation)
{
    D3DRender::SetSaturationParams(vColor, fSaturation);
}
// PC 0x005D4B90
void AurGetSaturationParams(Vector* pColor, float* pfSaturation)
{
    D3DRender::GetSaturationParams(pColor, pfSaturation);
}

void AurGetSaturationParams(Vector* pColor, float* pfSaturation, Vector* pSecondColor, float* pfSecondSaturation)
{
    D3DRender::GetSaturationParams(pColor, pfSaturation, pSecondColor, pfSecondSaturation);
}

// PC 0x005D4BA0
void AurSetSaturationParams(const Vector& vColor, float fSaturation,
                            const Vector& vSecondColor, float fSecondSaturation)
{
    D3DRender::SetSaturationParams(vColor, fSaturation, vSecondColor, fSecondSaturation);
}
// PC 0x005D4BB0
void AurEnableDepthOfField(bool bEnable)
{
    D3DRender::cm_bDepthOfFieldEnabled = bEnable;
}
// PC 0x005D4BC0
bool AurIsDepthOfFieldEnabled()
{
    return D3DRender::cm_bDepthOfFieldEnabled;
}
// PC 0x005D4BD0
void AurSetDepthOfField(float fNear, float fFar)
{
    D3DRender::SetDepthOfField(fNear, fFar);
}

void AurGetDepthOfField(float* pfNear, float* pfFar)
{
    D3DRender::GetDepthOfField(pfNear, pfFar);
}

// PC 0x005D4BE0
void AurSetDepthOfFieldFuzzyness(int nFuzzyness)
{
    D3DRender::SetDepthOfFieldFuzzyness(nFuzzyness);
}

int AurGetDepthOfFieldFuzzyness(int nFuzzyness)
{
    return D3DRender::GetDepthOfFieldFuzzyness();
}

void AurSetSpeedBlurRatio(float fRatio)
{
    D3DRender::m_fAccumulationRatio = fRatio;
}

void AurAddDependency(char* sFile, List<char*>& lstDependencies);
void AurAddNodeDependencies(MdlNode* pNode, List<char*>& lstDependencies);

int AurGetModelDependencies(char* sModel, List<char*>& lstDependencies)
{
    char sFile[32];

    disablepostprocessing = true;
    Model* pModel = FindModel(sModel);
    if (pModel == NULL)
    {
        disablepostprocessing = false;
        return 0;
    }

    pModel->AddRef((Gob*)NULL);
    sprintf(sFile, "%s.mdl", pModel->m_sName);
    AurAddDependency(sFile, lstDependencies);
    if (pModel->m_pRootNode)
    {
        AurAddNodeDependencies(pModel->m_pRootNode, lstDependencies);
    }
    Model* pSuperModel = pModel;
    while (pSuperModel->m_pSupermodel)
    {
        sprintf(sFile, "%s.mdl", pSuperModel->m_pSupermodel->m_sName);
        AurAddDependency(sFile, lstDependencies);
        pSuperModel = pSuperModel->m_pSupermodel;
    }
    disablepostprocessing = false;
    pModel->DelRef((Gob*)NULL);
    return 1;
}

void AurAddDependency(char* sFile, List<char*>& lstDependencies)
{
    bool bFound = false;
    for (int i = 0; i < lstDependencies.m_nCount; i++)
    {
        if (strcmp(sFile, lstDependencies[i]) == 0)
        {
            bFound = true;
        }
    }
    if (!bFound)
    {
        char* sDependency = new char[strlen(sFile) + 1];
        strcpy(sDependency, sFile);
        lstDependencies.Add(sDependency);
    }
}

void AurAddNodeDependencies(MdlNode* pNode, List<char*>& lstDependencies)
{
    char sFile[128];

    if (pNode->IsMdlNodeTriMesh())
    {
        MdlNodeTriMesh* pMesh = (MdlNodeTriMesh*)pNode;
        if (pMesh->m_sTexture1[0] != 0)
        {
            CAurTexture* pTexture = AurTextureGet(pMesh->m_sTexture1);
            if (pTexture)
            {
                if (!pTexture->IsNull() && pTexture->GetName()[0] != 0)
                {
                    sprintf(sFile, "%s.tga", pTexture->GetName());
                    AurAddDependency(sFile, lstDependencies);
                    sprintf(sFile, "%s.lmi", pTexture->GetName());
                    AurAddDependency(sFile, lstDependencies);
                }
                AurTextureRelease(pTexture);
            }
        }
        if (pMesh->m_pNodeMaterial)
        {
            Model* pModel = pMesh->m_pModel->AsModel();
            if (pModel)
            {
                sprintf(sFile, "%s.mat", pModel->m_sName);
                AurAddDependency(sFile, lstDependencies);
            }
            if (stricmp(pMesh->m_pNodeMaterial->m_asTextures[0], "NULL") != 0)
            {
                sprintf(sFile, "%s.tga", pMesh->m_pNodeMaterial->m_asTextures[0]);
                AurAddDependency(sFile, lstDependencies);
            }
            if (stricmp(pMesh->m_pNodeMaterial->m_asTextures[1], "NULL") != 0)
            {
                sprintf(sFile, "%s.tga", pMesh->m_pNodeMaterial->m_asTextures[1]);
                AurAddDependency(sFile, lstDependencies);
            }
            if (stricmp(pMesh->m_pNodeMaterial->m_asTextures[2], "NULL") != 0)
            {
                sprintf(sFile, "%s.tga", pMesh->m_pNodeMaterial->m_asTextures[2]);
                AurAddDependency(sFile, lstDependencies);
            }
            if (stricmp(pMesh->m_pNodeMaterial->m_asTextures[3], "NULL") != 0)
            {
                sprintf(sFile, "%s.tga", pMesh->m_pNodeMaterial->m_asTextures[3]);
                AurAddDependency(sFile, lstDependencies);
            }
            pMesh->m_pNodeMaterial->InitializeTextures();
            if (pMesh->m_pNodeMaterial->m_pTexture0 && pMesh->m_pNodeMaterial->m_pTexture0->IsTxiLoaded() != TXI_MISSING)
            {
                sprintf(sFile, "%s.txi", pMesh->m_pNodeMaterial->m_pTexture0->GetName());
                AurAddDependency(sFile, lstDependencies);
            }
            if (pMesh->m_pNodeMaterial->m_pTexture1 && pMesh->m_pNodeMaterial->m_pTexture1->IsTxiLoaded() != TXI_MISSING)
            {
                sprintf(sFile, "%s.txi", pMesh->m_pNodeMaterial->m_pTexture1->GetName());
                AurAddDependency(sFile, lstDependencies);
            }
            if (pMesh->m_pNodeMaterial->m_pTexture2 && pMesh->m_pNodeMaterial->m_pTexture2->IsTxiLoaded() != TXI_MISSING)
            {
                sprintf(sFile, "%s.txi", pMesh->m_pNodeMaterial->m_pTexture2->GetName());
                AurAddDependency(sFile, lstDependencies);
            }
            if (pMesh->m_pNodeMaterial->m_pTexture3 && pMesh->m_pNodeMaterial->m_pTexture3->IsTxiLoaded() != TXI_MISSING)
            {
                sprintf(sFile, "%s.txi", pMesh->m_pNodeMaterial->m_pTexture3->GetName());
                AurAddDependency(sFile, lstDependencies);
            }
            if (stricmp(pMesh->m_pNodeMaterial->m_asTextures[4], "NULL") != 0)
            {
                sprintf(sFile, "%s.tga", pMesh->m_pNodeMaterial->m_asTextures[4]);
                AurAddDependency(sFile, lstDependencies);
            }
            if (pMesh->m_pNodeMaterial->m_pBumpMap && pMesh->m_pNodeMaterial->m_pBumpMap->IsTxiLoaded() != TXI_MISSING)
            {
                sprintf(sFile, "%s.txi", pMesh->m_pNodeMaterial->m_pBumpMap->GetName());
                AurAddDependency(sFile, lstDependencies);
            }
            if (stricmp(pMesh->m_pNodeMaterial->m_asTextures[5], "NULL") != 0)
            {
                if (pMesh->m_pNodeMaterial->m_pEnvMap)
                {
                    int nFileRange = pMesh->m_pNodeMaterial->m_pEnvMap->GetFileRange();
                    if (nFileRange != 0)
                    {
                        for (int i = 0; i < nFileRange; i++)
                        {
                            sprintf(sFile, "%s%d.tga", pMesh->m_pNodeMaterial->m_pEnvMap->GetName(), i);
                            AurAddDependency(sFile, lstDependencies);
                        }
                    }
                    else
                    {
                        sprintf(sFile, "%s.tga", pMesh->m_pNodeMaterial->m_pEnvMap->GetName());
                        AurAddDependency(sFile, lstDependencies);
                    }
                    if (pMesh->m_pNodeMaterial->m_pEnvMap->IsTxiLoaded() != TXI_MISSING)
                    {
                        sprintf(sFile, "%s.txi", pMesh->m_pNodeMaterial->m_pEnvMap->GetName());
                        AurAddDependency(sFile, lstDependencies);
                    }
                }
                else
                {
                    sprintf(sFile, "%s_CouldBeSphereOrCube.tga", pMesh->m_pNodeMaterial->m_asTextures[5]);
                    AurAddDependency(sFile, lstDependencies);
                }
            }
        }
    }
    else if (pNode->IsMdlNodeEmitter())
    {
        MdlNodeEmitter* pEmitter = (MdlNodeEmitter*)pNode;
        if (pEmitter->m_sTexture[0] != 0 && stricmp(pEmitter->m_sTexture, "NULL") != 0)
        {
            sprintf(sFile, "%s.tga", pEmitter->m_sTexture);
            AurAddDependency(sFile, lstDependencies);
            CAurTexture* pTexture = AurTextureGet(pEmitter->m_sTexture);
            if (pTexture)
            {
                if (pTexture->IsTxiLoaded() != TXI_MISSING)
                {
                    sprintf(sFile, "%s.txi", pEmitter->m_sTexture);
                    AurAddDependency(sFile, lstDependencies);
                }
                AurTextureRelease(pTexture);
            }
        }
        if (pEmitter->m_sChunkName[0] != 0 && stricmp(sFile, "NULL") != 0)
        {
            sprintf(sFile, "%s.mdl", pEmitter->m_sChunkName);
            AurAddDependency(sFile, lstDependencies);
        }
    }

    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        AurAddNodeDependencies(pNode->m_lChildren[i], lstDependencies);
    }
}

void AurGetModelBinaryMaterialDependencies(char* sModel, List<char*>& lstDependencies)
{
    Model* pModel = FindModel(sModel);
    if (pModel && (pModel->m_nType & MaxTree::BINARY_TYPE_FLAG))
    {
        pModel->AddRef((Gob*)NULL);
        if (pModel->m_pRootNode)
        {
            List<MdlNode*> lstNodes;
            MakeInlineNodeList(pModel->m_pRootNode, lstNodes);
            for (int i = 0; i < lstNodes.m_nCount; i++)
            {
                MdlNodeTriMesh* pMesh = lstNodes[i]->AsMdlNodeTriMesh();
                if (pMesh && pMesh->m_nMaterialID != AUR_MATERIAL_ID_NONE)
                {
                    char sFile[256];
                    sprintf(sFile, "%u.mab", pMesh->m_nMaterialID);
                    AurAddDependency(sFile, lstDependencies);
                }
            }
        }
        pModel->DelRef((Gob*)NULL);
    }
}

void AurPersistDisplay()
{
}

void CAurRenderOptions::SetGrassNearClip(float fGrassNearClip)
{
    CAurTriangleBin::m_fNearRadiusSquared = fGrassNearClip * fGrassNearClip;
}
float CAurRenderOptions::GetGrassNearClip()
{
    return sqrtf(CAurTriangleBin::m_fNearRadiusSquared);
}
void CAurRenderOptions::SetGrassFarClip(float fGrassFarClip)
{
    CAurTriangleBin::m_fFarRadiusSquared = fGrassFarClip * fGrassFarClip;
}
float CAurRenderOptions::GetGrassFarClip()
{
    return sqrtf(CAurTriangleBin::m_fFarRadiusSquared);
}
void CAurRenderOptions::SetBrightenDefault(float fBrightenDefault)
{
    unsigned char rgCurve[256];
    for (int i = 0; i < 256; i++)
    {
        rgCurve[i] = i;
    }
    D3DRender::SetBrightenCurves(rgCurve, rgCurve, rgCurve, fBrightenDefault);
}
void CAurRenderOptions::SetBrightenCurves(const unsigned char* pRed, const unsigned char* pGreen, const unsigned char* pBlue, float fBrighten)
{
    D3DRender::SetBrightenCurves(pRed, pGreen, pBlue, fBrighten);
}
void CAurRenderOptions::GetBrightenCurves(unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue)
{
    D3DRender::GetBrightenCurves(pRed, pGreen, pBlue);
}

// PC 0x005D4BF0
void CAurRenderOptions::SetAccumulationRatio(float fRatio)
{
    D3DRender::m_fAccumulationRatio = fRatio;
}
// PC 0x005D4C00
float CAurRenderOptions::GetAccumulationRatio()
{
    return D3DRender::m_fAccumulationRatio;
}
// PC 0x005D4C10
void CAurRenderOptions::SetPixelFlareThreshhold(float fRed, float fGreen, float fBlue, float fAlpha)
{
    D3DRender::SetPixelFlareThreshhold(fRed, fGreen, fBlue, fAlpha);
}
// PC 0x005D4C20
void CAurRenderOptions::GetPixelFlareThreshhold(float* pfRed, float* pfGreen, float* pfBlue, float* pfAlpha)
{
    D3DRender::GetPixelFlareThreshhold(pfRed, pfGreen, pfBlue, pfAlpha);
}

char* CAurRoomGetName(CAurRoom* pRoom)
{
    return pRoom->m_sName;
}

void CAurRoomGetBBox(CAurRoom* pRoom, Vector* pMinimum, Vector* pMaximum)
{
    *pMinimum = pRoom->m_vMinimum;
    *pMaximum = pRoom->m_vMaximum;
}

// PC 0x005D4C30
VertexData::VertexData(const Vector& vPosition, const Vector& vNormal, const Vector* pTexture0,
                       const Vector* pTexture1, const Vector* pTexture2, const Vector* pTexture3,
                       const Vector* pColor, const float* pfAlpha)
{
    m_nTextureFlags = 0;
    m_vColor = Vector(1.0f, 1.0f, 1.0f);
    m_vPosition = vPosition;
    m_vNormal = vNormal;
    if (pTexture0 != NULL)
    {
        m_vTexture0 = *pTexture0;
        m_nTextureFlags = 1;
    }
    if (pTexture1 != NULL)
    {
        m_vTexture1 = *pTexture1;
        m_nTextureFlags |= 2;
    }
    if (pTexture2 != NULL)
    {
        m_vTexture2 = *pTexture2;
        m_nTextureFlags |= 4;
    }
    if (pTexture3 != NULL)
    {
        m_vTexture3 = *pTexture3;
        m_nTextureFlags |= 8;
    }
    if (pColor != NULL)
    {
        m_vColor = *pColor;
    }
    if (pfAlpha != NULL)
    {
        m_fAlpha = *pfAlpha;
    }
    else
    {
        m_fAlpha = 0.0f;
    }
}
// PC 0x005D4D80
bool VertexData::operator==(const VertexData& other)
{
    if (PostProcessedNormalsEqual(other.m_vPosition, m_vPosition) &&
           PostProcessedNormalsEqual(other.m_vTexture0, m_vTexture0) &&
           PostProcessedNormalsEqual(other.m_vTexture1, m_vTexture1) &&
           PostProcessedNormalsEqual(other.m_vTexture2, m_vTexture2) &&
           PostProcessedNormalsEqual(other.m_vTexture3, m_vTexture3) &&
           PostProcessedNormalsEqual(other.m_vNormal, m_vNormal) &&
           PostProcessedNormalsEqual(other.m_vColor, m_vColor) &&
           PostProcessedVertexAlphasEqual(other.m_fAlpha, m_fAlpha))
    {
        return true;
    }
    return false;
}

enum AuroraNoiseType
{
    AURORA_NOISE_WHITE = 0,
    AURORA_NOISE_HORZLINE = 1,
    AURORA_NOISE_VERTLINE = 2,
    AURORA_NOISE_TYPES = 3
};

void AurSetNoiseType(AuroraNoiseType nType)
{
    D3DRender::cm_nNoiseType = nType;
}

AuroraNoiseType AurGetNoiseType()
{
    return (AuroraNoiseType)D3DRender::cm_nNoiseType;
}

char* noisetype(char* sArguments)
{
    static char* asNoiseTypes[AURORA_NOISE_TYPES] = { "white", "horzline", "vertline" };
    char sType[256];

    if (sscanf(sArguments, "%s", sType) == 1)
    {
        if (stricmp(sType, "white") == 0)
        {
            AurSetNoiseType(AURORA_NOISE_WHITE);
        }
        else if (stricmp(sType, "horzline") == 0)
        {
            AurSetNoiseType(AURORA_NOISE_HORZLINE);
        }
        else if (stricmp(sType, "vertline") == 0)
        {
            AurSetNoiseType(AURORA_NOISE_VERTLINE);
        }
    }
    if ((unsigned int)AurGetNoiseType() < AURORA_NOISE_TYPES)
    {
        return asNoiseTypes[AurGetNoiseType()];
    }
    return "unknown";
}

// PC 0x005D4E40
void AurSetGamma(float fGamma)
{
    D3DRender::SetGamma(fGamma);
}
// PC 0x005D4E50
float AurGetGamma()
{
    return D3DRender::GetGamma();
}

char* alwaysrender(char* sArguments)
{
    char sName[256];
    int nEnable;

    if (sArguments == NULL || *sArguments == 0)
    {
        return "Whatever.";
    }
    int nArguments = sscanf(sArguments, "%s %d", sName, &nEnable);
    if (nArguments == 0)
    {
        return "Whatever.";
    }
    if (nArguments == 1)
    {
        nEnable = 1;
    }
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "Couldn't find gob.";
    }
    if (nEnable)
    {
        pGob->EnableAlwaysRender();
        return "alwaysrender on";
    }
    pGob->DisableAlwaysRender();
    return "alwaysrender off";
}

// PC 0x005D4E60
void AurSetFaceMaterials(int nCount, int nDefault, bool* pbWalkable, bool* pbHitCheck,
                         bool* pbCamera, bool* pbGrass, bool* pbFootsteps)
{
    delete[] g_rgbFaceMaterialsTable;
    g_rgbFaceMaterialsTable = new bool[nCount * AURORA_FACE_MATERIAL_PROPERTIES];
    g_nFaceMaterialsNum = nCount;
    for (int i = 0; i < nCount; i++)
    {
        bool bWalkable = pbWalkable ? pbWalkable[i] : true;
        bool bHitCheck = pbHitCheck ? pbHitCheck[i] : true;
        bool bCamera = pbCamera ? pbCamera[i] : true;
        bool bGrass = pbGrass ? pbGrass[i] : false;
        bool bFootsteps = pbFootsteps ? pbFootsteps[i] : false;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_WALKABLE] = bWalkable;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_HITCHECK] = bHitCheck;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_CAMERA] = bCamera;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_GRASS] = bGrass;
        g_rgbFaceMaterialsTable[i * AURORA_FACE_MATERIAL_PROPERTIES + AURORA_FACE_MATERIAL_FOOTSTEPS] = bFootsteps;
    }
    AUR_FACEMATERIAL_TRIGGER = nDefault;
}
// PC 0x005D4FB0
bool AurGetFaceMaterialFlag(int nMaterial, AuroraFaceMaterialProperty nProperty)
{
    if (g_rgbFaceMaterialsTable != NULL && nMaterial >= 0 && g_nFaceMaterialsNum > nMaterial)
    {
        return g_rgbFaceMaterialsTable[nMaterial * AURORA_FACE_MATERIAL_PROPERTIES + nProperty];
    }
    return false;
}
// PC 0x005D4FE0
void AurSetGobLODEnabled(bool bEnabled)
{
    g_bAurGobLODEnabled = bEnabled;
}
// PC 0x005D4FF0
bool AurGetGobLODEnabled()
{
    return g_bAurGobLODEnabled;
}

char* enablegoblod(char* sArguments)
{
    int nEnable;

    if (sscanf(sArguments, "%d", &nEnable))
    {
        AurSetGobLODEnabled(nEnable != 0);
    }
    if (AurGetGobLODEnabled())
    {
        return "1";
    }
    return "0";
}

// PC 0x005D5250
void AurIncrementGlobalFrameCounter()
{
    AurTextureUpdateCurrentFrame();
    AurUpdateDelayFreedTextures();
}

// PC 0x005D50D0
void AurAddTextureToDelayFree(CAurTexture* pTexture)
{
    AurTextureAddRef(pTexture);
    g_lstDelayFreeTextures[g_nDelayFreeTexturesThisFrame].Add(pTexture);
}
// PC 0x005D5120
void AurUpdateDelayFreedTextures()
{
    int nFrame = 1 - g_nDelayFreeTexturesThisFrame;
    int nCount = g_lstDelayFreeTextures[nFrame].GetSize();
    for (int i = 0; i < nCount; i++)
    {
        AurTextureRelease(g_lstDelayFreeTextures[nFrame][i]);
    }
    g_lstDelayFreeTextures[nFrame].SetSize(0);
    g_nDelayFreeTexturesThisFrame = nFrame;
}

// PC 0x005D5060
void AurDumpDelayFreedTexture(const char* sName)
{
    for (int nFrame = 0; nFrame < AUR_DELAY_FREE_FRAMES; nFrame++)
    {
        for (int i = g_lstDelayFreeTextures[nFrame].GetSize() - 1; i >= 0; i--)
        {
            if (stricmp(sName, g_lstDelayFreeTextures[nFrame][i]->GetName()) == 0)
            {
                AurTextureRelease(g_lstDelayFreeTextures[nFrame][i]);
                g_lstDelayFreeTextures[nFrame].DelIndex(i);
            }
        }
    }
}

// PC 0x005D51D0
void AurDumpAllDelayFreedTextures()
{
    for (int nFrame = 0; nFrame < AUR_DELAY_FREE_FRAMES; nFrame++)
    {
        List<CAurTexture*>& lstTextures = g_lstDelayFreeTextures[nFrame];
        int nCount = lstTextures.GetSize();
        for (int i = 0; i < nCount; i++)
        {
            AurTextureRelease(lstTextures[i]);
        }
        lstTextures.SetSize(0);
    }
}

// PC 0x005D5000
void safestrcpy(char* sDest, const char* sSource, int nSize)
{
    if (nSize > 0)
    {
        strncpy(sDest, sSource, nSize);
        sDest[nSize - 1] = 0;
    }
}
// PC 0x005D5030
void safesprintf(char* sDest, int nSize, const char* sFormat, ...)
{
    va_list args;
    va_start(args, sFormat);
    if (nSize > 0)
    {
        _vsnprintf(sDest, nSize, sFormat, args);
        sDest[nSize - 1] = 0;
    }
}

void safestrcat(char* sDest, const char* sSource, int nSize)
{
    int nLength = strlen(sDest);
    if (nLength < nSize - 1 && nSize - nLength > 0)
    {
        strncpy(sDest + nLength, sSource, nSize - nLength);
        sDest[nSize - 1] = 0;
    }
}
