#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "aurmodel.h"
#include "aurrendergl.h"
#include "aurinternal.h"
#include "aurgui.h"
#include "aurconsole.h"
#ifndef _XBOX
#include <GL/gl.h>
#include <GL/glu.h>
#endif
#include "swmain.h"
#include "aurscene.h"
#include "aurscenemanager.h"
#include "aurcamera.h"
#include "aurpathinfoinl.h"

float g_fGlobalAlpha = 1.0f;
unsigned int g_rgbaPauseOverlayColor = 0x7f000000u;
bool g_bVertexBufferObjectsWriteOnly = true;

char versionstring[32];
float CAurGUIDraw::cm_fViewportAlpha[10];

float sleepseconds = 0.0f;
float memoryfree = 0.0f;
int g_nCurrentAnisotropy = 0;
int g_Letterbox_top = 0;
int g_Letterbox_bottom = 0;
bool g_bLetterBoxMode = 0;
char disablepostprocessing = 0;
bool g_bDisableVertexBufferObjects = false;

extern int enabletexturecontrollers;
extern int enableemitters;
Gob* FindGob(char* sName);
// PC 0x00462E30 GOG 0x00462F40
CAurInternalGL* NewCAurora()
{
    return CAurInternal::NewCAuroraInstance();
}
// PC 0x00462E40 GOG 0x00462F50 Xbox 0x002CF4C0
void DestroyCAurora()
{
    CAurInternal::DestroyCAuroraInstance();
}
// Dead code: not in the PC executable
void sleep(long nMilliseconds)
{
    clock_t nEndTime = clock() + nMilliseconds;
    while (nEndTime > clock())
        ;
}
// PC 0x00462E50 GOG 0x00462F60 Xbox 0x002CF4D0
int AurMakeCurrent()
{
    if (sleepseconds != 0.0f)
    {
        int nSleepTime = (int)(sleepseconds * 1000.0f);
        clock_t nEndTime = nSleepTime + clock();
        while (nEndTime > clock())
            ;
    }

    MEMORYSTATUS msStatus;

    GlobalMemoryStatus(&msStatus);
    memoryfree =
        (float)msStatus.dwAvailPhys * 0.0009765625f;
    return AurTextureMakeCurrent();
}

// PC 0x00462EC0 GOG 0x00462FD0 Xbox 0x002CF540
CAurPathInfo::CAurPathInfo()
{
    m_pfCoordinates = NULL;
    m_nCoordinates = 0;
}

// Dead code: not in the PC executable
bool AurQueryShadowsEnabled()
{
    return enableshadows != 0;
}
// PC 0x00462EF0 GOG 0x00463000
void AurEnableShadows()
{
    enableshadows = 1;
}
// PC 0x00462EE0 GOG 0x00462FF0
void AurDisableGrass()
{
    enablegrass = 1;
}
// PC 0x00463190 GOG 0x004632A0 Xbox 0x002E94C0
void AurEnableGrass()
{
    enablegrass = 0;
}
// PC 0x00462F10 GOG 0x00463020
int AurEnableSoftShadows()
{
    enablesoftshadows = 1;
    enableshadows = 1;
    return 1;
}
// PC 0x00462F20 GOG 0x00463030 Xbox 0x002E94C0
void AurDisableSoftShadows()
{
    enablesoftshadows = 0;
}

// Dead code: not in the PC executable
bool AurQueryTexControllersEnabled()
{
    return enabletexturecontrollers != 0;
}

// Dead code: not in the PC executable
void AurEnableTexControllers()
{
    enabletexturecontrollers = 1;
}

// Dead code: not in the PC executable
void AurDisableTexControllers()
{
    enabletexturecontrollers = 0;
}

// Dead code: not in the PC executable
bool AurQueryGrassEnabled()
{
    return enablegrass != 0;
}

// Dead code: not in the PC executable
bool AurQuerySoftShadowsEnabled()
{
    return enableshadows != 0 && enablesoftshadows != 0;
}

// Dead code: not in the PC executable
bool AurQueryFrameBufferEffectsEnabled()
{
    return doframebuffer != 0;
}
// PC 0x00462F30 GOG 0x00463040
void AurEnableFrameBufferEffects()
{
    doframebuffer = 1;
}
// PC 0x00462F40 GOG 0x00463050 Xbox 0x002E94C0
void AurDisableFrameBufferEffects()
{
    doframebuffer = 0;
}

// Dead code: not in the PC executable
bool AurQueryEmittersEnabled()
{
    return enableemitters != 0;
}

// Dead code: not in the PC executable
void AurEnableEmitters()
{
    enableemitters = 1;
}

// Dead code: not in the PC executable
void AurDisableEmitters()
{
    enableemitters = 0;
}

// Dead code: not in the PC executable
int AurQueryCurrentAnisotropy()
{
    return g_nCurrentAnisotropy;
}

#ifndef _XBOX
// PC 0x00462F50 GOG 0x00463060
void AurSetVSyncState(bool bEnabled)
{
    if (AuroraUseARBShaders())
    {
        wglSwapIntervalEXT(bEnabled != 0);
        GLRender::cm_bVSync = bEnabled;
    }
}
#endif
// Dead code: not in the PC executable
const char* AurGetVersionString()
{
    sprintf(versionstring, "SWPC 0027");
    return versionstring;
}

// Dead code: not in the PC executable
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

// Dead code: not in the PC executable
void AurSetGlobalAlpha(float fAlpha)
{
    g_fGlobalAlpha = fAlpha;
}

#ifndef _XBOX
void AurGetGLError()  // PC 0x00462F80 GOG 0x00463090
{
    int nError = glGetError();
    if (nError != 0)
    {
        gluErrorString(nError);
    }
}
#endif
// PC 0x00462FA0 GOG 0x004630B0
void AurSetPauseOverlayColor(float fRed, float fGreen, float fBlue,
                             float fAlpha)
{
    g_rgbaPauseOverlayColor = (unsigned int)(fRed * 255.0f) |
                              ((unsigned int)(fGreen * 255.0f) << 8) |
                              ((unsigned int)(fBlue * 255.0f) << 16) |
                              ((unsigned int)(fAlpha * 255.0f) << 24);
}
// Dead code: not in the PC executable
char* testsetpausecolor(char* sArguments)
{
    double afColor[4];
    afColor[0] = atof(GetToken(&sArguments));
    afColor[1] = atof(GetToken(&sArguments));
    afColor[2] = atof(GetToken(&sArguments));
    afColor[3] = atof(GetToken(&sArguments));
    g_rgbaPauseOverlayColor = ((((int)(afColor[3] * 255.0) << 8 | (int)(afColor[0] * 255.0)) << 8 |
                                (int)(afColor[1] * 255.0)) << 8) | (int)(afColor[2] * 255.0);
    return "SUCCESS";
}
// PC 0x00463000 GOG 0x00463110 Xbox 0x002CF5F0
void AurEnableForceSight()
{
    g_ForceSight = true;
    if (!AurFrameBufferModificationsAvailable() &&
        !AurATIFrameBufferModificationsAvailable())
        g_ForceSight = false;
}
// PC 0x00463020 GOG 0x00463130 Xbox 0x002CF600
void AurDisableForceSight()
{
    g_ForceSight = false;
}
#ifndef _XBOX
// Dead code: not in the PC executable
void AurSetImageSpaceSoftShadowState(bool bEnabled)
{
    GLRender::cm_bSetUpImageSpaceShadows = bEnabled;
}
// Dead code: not in the PC executable
void AurFrameBufferSetUpState(bool bEnabled)
{
    GLRender::cm_bSetUpFrameBuffer = bEnabled;
}
#endif
// PC 0x00463030 GOG 0x00463140
void AurDisableVertexBufferObjects()
{
    g_bDisableVertexBufferObjects = true;
}
// PC 0x00463040 GOG 0x00463150
void AurDisableVertexBufferObjectsWriteOnly()
{
    g_bVertexBufferObjectsWriteOnly = false;
}
// PC 0x00463050 GOG 0x00463160
void AurEnableVertexBufferObjectsWriteOnly()
{
    g_bVertexBufferObjectsWriteOnly = true;
}

#ifndef _XBOX
void AurATIUnlockSoftShadowsForHotFix()  // PC 0x00463060 GOG 0x00463170
{
    g_nUnlockATISoftShadowsForHotFix = 1;
    enablesoftshadows = 0;
}
#endif

#ifdef _XBOX

void AurReportError(int nLine, const char* sFile, const char* sMessage)  // Xbox 0x002CF560
{
    char sReport[1024];
    if (sMessage == NULL)
    {
        sprintf(sReport, "A warning has occured:\n File: %s  Line #: %d\n\n", sFile, nLine);
    }
    else
    {
        sprintf(sReport, "A warning has occured:\n File: %s  Line #: %d \n Programmer says: %s\n\n", sFile, nLine,
                sMessage);
    }
    FILE* pFile = fopen("d:\\_warnings.txt", "at");
    if (pFile != NULL)
    {
        fwrite(sReport, strlen(sReport), 1, pFile);
        fclose(pFile);
    }
}
#endif
// PC 0x00463080 GOG 0x00463190 Xbox 0x002CF610
int (AurAddDrawableSquare)(float* pVertices, unsigned long nColor,
                           const char* sFile, int nLine)
{
    unsigned long nPool;
    char sMessage[256];
    sprintf(sMessage, "BOWTIE [%s line %d] (%.2f, %.2f, %.2f)\n", sFile, nLine,
            pVertices[3], pVertices[4], pVertices[5]);
#ifdef _XBOX

    unsigned char nRed = ((unsigned char*)&nColor)[0];
    unsigned char nBlue = ((unsigned char*)&nColor)[2];
    ((unsigned char*)&nColor)[0] = nBlue;
    ((unsigned char*)&nColor)[2] = nRed;
#endif
    nPool = GLRender::RequestPool(Aurora::POOL_VERTEX, 80, 0, 17, &nPool);

    float* pSquare = (float*)GLRender::LockPool(nPool, 0, 0, RequestPoolManager::POOL_LOCK_WRITE);

    float* pSource = pVertices;
    float* pDestination = pSquare;
    for (int i = 0; i < 4; i++)
    {
        pDestination[0] = pSource[0];
        pDestination[1] = pSource[1];
        pDestination[2] = pSource[2];
        ((unsigned long*)pDestination)[3] = nColor;
        pSource += 3;
        pDestination += 4;
    }

    pSquare[16] = pVertices[0];
    pSquare[17] = pVertices[1];
    pSquare[18] = pVertices[2];
    ((unsigned long*)pSquare)[19] = nColor;
    GLRender::UnlockPool(nPool);
    GLRender::AddSquareToRender(nPool);
    return nPool;
}
// PC 0x00463160 GOG 0x00463270 Xbox 0x002CF730
void AurRemoveDrawableSquare(unsigned long nSquare)
{
    if (nSquare != (unsigned int)-1)
    {
        GLRender::RemoveSquareToRender(nSquare);
    }
}

// Dead code: not in the PC executable
void AurRemoveAllDrawableSquares()
{
    GLRender::RemoveAllDrawableSquares();
}

// Dead code: not in the PC executable
char* addsquaretorender(char* sArguments)
{
    float fVertices[12];
    for (int i = 0; i < 12; i++)
    {
        fVertices[i] = (float)atof(GetToken(&sArguments));
    }
    unsigned long nSquare = AurAddDrawableSquare(fVertices, 0xffffffff);
    sprintf(returnvalue, "%u", nSquare);
    return returnvalue;
}

// Dead code: not in the PC executable
char* removesquaretorender(char* sArguments)
{
#ifdef _XBOX

    AurRemoveDrawableSquare(atoi(GetToken(&sArguments)));
    return "SUCKS-EGGS";
#else
    unsigned long nSquare = atoi(GetToken(&sArguments));
    AurRemoveDrawableSquare(nSquare);
    return _itoa(nSquare, returnvalue, 10);
#endif
}
// PC 0x00463180 GOG 0x00463290 Xbox 0x002CF750
void AurInitExtensions()
{
    GLRender::InitExtensions();
}
// PC 0x00462F00 GOG 0x00463010
int AurDisableShadows()
{
    enableshadows = 0;
    enablesoftshadows = 0;
    return 0;
}

#ifndef _XBOX
int AurQueryMaximumAnisotropy()  // PC 0x004631A0 GOG 0x004632B0
{
    return (int)largest_supported_anisotropy;
}

// Dead code: not in the PC executable
float QueryMaxAnisotropicFilter()
{
    return largest_supported_anisotropy;
}
#endif
// PC 0x004631B0 GOG 0x004632C0 Xbox 0x002CF760
bool AurIsSpeedBlurEnabled()
{
    return GLRender::m_bSpeedBlurEnabled;
}
// PC 0x004631C0 GOG 0x004632D0 Xbox 0x002CF770
void AurEnableSpeedBlur()
{
    GLRender::m_bSpeedBlurEnabled = true;
}
// PC 0x004631D0 GOG 0x004632E0 Xbox 0x002CF780
void AurDisableSpeedBlur()
{
    GLRender::m_bSpeedBlurEnabled = false;
}

// Dead code: not in the PC executable
char* startblur(char* sArguments)
{
    AurEnableSpeedBlur();
    return "blah";
}

// Dead code: not in the PC executable
char* endblur(char* sArguments)
{
    AurDisableSpeedBlur();
    return "blah";
}
// PC 0x004631E0 GOG 0x004632F0 Xbox 0x002CF790
void AurEnableSaturation()
{
    GLRender::m_bSaturationEnabled = true;
}
// PC 0x004631F0 GOG 0x00463300 Xbox 0x002CF7A0
void AurDisableSaturation()
{
    GLRender::m_bSaturationEnabled = false;
}
// PC 0x00463200 GOG 0x00463310 Xbox 0x002CF7B0
void AurEnableScanNoise()
{
    GLRender::m_bScanNoiseEnabled = true;
}
// PC 0x00463210 GOG 0x00463320 Xbox 0x002CF7C0
void AurDisableScanNoise()
{
    GLRender::m_bScanNoiseEnabled = false;
}
#ifndef _XBOX
// Dead code: not in the PC executable
void AurEnableFilmNoise()
{
    GLRender::m_bFilmNoiseEnabled = true;
}
// Dead code: not in the PC executable
void AurDisableFilmNoise()
{
    GLRender::m_bFilmNoiseEnabled = false;
}
#endif
// PC 0x00463220 GOG 0x00463330 Xbox 0x002CF7D0
void AurEnableClairvoyance(bool bLetterbox)
{
    GLRender::EnableDreamDistortion(bLetterbox);
}
// PC 0x00463230 GOG 0x00463340 Xbox 0x002CF7E0
void AurDisableClairvoyance()
{
    GLRender::DisableDreamDistortion();
}
// PC 0x00463240 GOG 0x00463350 Xbox 0x002CF7F0
void AurEnableForceFury(short nLevel)
{
    GLRender::EnableFury(nLevel);
}
// PC 0x00463250 GOG 0x00463360 Xbox 0x002CF800
void AurSetSaturationParams(Vector vColor, float fSaturation)
{
    GLRender::m_vSaturationMultiplier = vColor;
    GLRender::m_fSaturation = fSaturation;
}
// PC 0x00463280 GOG 0x00463390 Xbox 0x002CF830
void AurSetSpeedBlurRatio(float fRatio)
{
    GLRender::m_fAccumulationRatio = fRatio;
}

void AurAddDependency(char* sFile, List<char*>& lstDependencies);
void AurAddNodeDependencies(MdlNode& node, List<char*>& lstDependencies);

// Dead code: not in the PC executable
int AurGetModelDependencies(char* sModel, List<char*>& lstDependencies)
{
    disablepostprocessing = 1;
    Model* pModel = FindModel(sModel);
    if (pModel == 0)
    {
        disablepostprocessing = 0;
        return 0;
    }

    pModel->AddRef(pModel);
    char* sFile = new char[32];
    strcpy(sFile, pModel->m_sName);
    strcat(sFile, ".mdl");
    AurAddDependency(sFile, lstDependencies);
    Model* pSuperModel = pModel;
    while (pSuperModel->m_pSuperModel != 0)
    {
        sFile = new char[32];
        strcpy(sFile, pSuperModel->m_pSuperModel->m_sName);
        strcat(sFile, ".mdl");
        AurAddDependency(sFile, lstDependencies);
        pSuperModel = pSuperModel->m_pSuperModel;
    }
    if (pSuperModel->m_pRootNode != 0)
    {
        AurAddNodeDependencies(*pSuperModel->m_pRootNode, lstDependencies);
    }
    disablepostprocessing = 0;
    pModel->DelRef(pSuperModel);
    return 1;
}

// Dead code: not in the PC executable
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
        lstDependencies.Add(sFile);
    }
}

// Dead code: not in the PC executable
void AurAddNodeDependencies(MdlNode& node, List<char*>& lstDependencies)
{
    if (node.IsMdlNodeTriMesh())
    {
        MdlNodeTriMesh* pMesh = (MdlNodeTriMesh*)&node;
        char* sFile = new char[32];
        strcpy(sFile, pMesh->m_sTexture0);
        strcat(sFile, ".tga");
        AurAddDependency(sFile, lstDependencies);
        if (pMesh->m_sTexture1[0] != 0)
        {
            sFile = new char[32];
            strcpy(sFile, pMesh->m_sTexture1);
            strcat(sFile, ".tga");
            AurAddDependency(sFile, lstDependencies);
            sFile = new char[32];
            strcpy(sFile, pMesh->m_sTexture1);
            strcat(sFile, ".txi");
            AurAddDependency(sFile, lstDependencies);
        }
        Material material;
        material.InitializeTextures(pMesh->m_sTexture0, NULL, NULL, NULL);
        if (material.m_pTexture0->IsTxiLoaded())
        {
            sFile = new char[32];
            strcpy(sFile, pMesh->m_sTexture0);
            strcat(sFile, ".txi");
            AurAddDependency(sFile, lstDependencies);
        }
        if (material.m_pBumpMap)
        {
            sFile = new char[32];
            strcpy(sFile, material.m_pBumpMap->GetName());
            strcat(sFile, ".tga");
            AurAddDependency(sFile, lstDependencies);
            sFile = new char[32];
            strcpy(sFile, material.m_pBumpMap->GetName());
            strcat(sFile, ".txi");
            AurAddDependency(sFile, lstDependencies);
        }
        if (material.m_pEnvMap)
        {
            int nFileRange = material.m_pEnvMap->GetFileRange();
            if (nFileRange != 0)
            {
                char sNumber[32];
                for (int i = 0; i < nFileRange; i++)
                {
                    itoa(i, sNumber, 10);
                    sFile = new char[32];
                    strcpy(sFile, material.m_pEnvMap->GetName());
                    strcat(sFile, sNumber);
                    strcat(sFile, ".tga");
                    AurAddDependency(sFile, lstDependencies);
                }
            }
            else
            {
                sFile = new char[32];
                strcpy(sFile, material.m_pEnvMap->GetName());
                strcat(sFile, ".tga");
                AurAddDependency(sFile, lstDependencies);
            }
            sFile = new char[32];
            strcpy(sFile, material.m_pEnvMap->GetName());
            strcat(sFile, ".txi");
            AurAddDependency(sFile, lstDependencies);
        }
    }
    else if (node.IsMdlNodeEmitter())
    {
        MdlNodeEmitter* pEmitter = (MdlNodeEmitter*)&node;
        if (pEmitter->m_sTexture[0] != 0)
        {
            char* sFile = new char[32];
            strcpy(sFile, pEmitter->m_sTexture);
            strcat(sFile, ".tga");
            AurAddDependency(sFile, lstDependencies);
            Material material;
            material.InitializeTextures(pEmitter->m_sTexture, NULL, NULL, NULL);
            if (material.m_pTexture0->IsTxiLoaded())
            {
                sFile = new char[32];
                strcpy(sFile, pEmitter->m_sTexture);
                strcat(sFile, ".txi");
                AurAddDependency(sFile, lstDependencies);
            }
        }
        if (pEmitter->m_sDepthTextureName[0] != 0)
        {
            char* sFile = new char[32];
            strcpy(sFile, pEmitter->m_sDepthTextureName);
            strcat(sFile, ".tga");
            AurAddDependency(sFile, lstDependencies);
        }
    }

    for (int i = 0; i < node.m_lChildren.m_nCount; i++)
    {
        AurAddNodeDependencies(*node.m_lChildren[i], lstDependencies);
    }
}

#ifndef _XBOX
int AurQueryAntiAliasingMode(int nMode)  // PC 0x00463290 GOG 0x004633A0
{
    if (nMode >= 0)
    {
        if (nMode == 0)
            return 1;
        if (AurIsAAliasingAvailable() != 0)
        {
            int nPixelFormat;
            int nSamples;
            int nSampleAttribute;
            unsigned int nNumFormats;
            float fFloatAttributes[2];
            int nPixelFormatAttributes[30];

            nPixelFormatAttributes[0] = WGL_DRAW_TO_WINDOW_ARB;
            nPixelFormatAttributes[1] = 1;
            nPixelFormatAttributes[2] = WGL_ACCELERATION_ARB;
            nPixelFormatAttributes[3] = WGL_FULL_ACCELERATION_ARB;
            nPixelFormatAttributes[4] = WGL_COLOR_BITS_ARB;
            HDC hDC = GetDC(g_hRenderWnd);
            nPixelFormatAttributes[5] = CAurInternal::m_nColorDepth;
            nPixelFormatAttributes[6] = WGL_ALPHA_BITS_ARB;
            nPixelFormatAttributes[7] = 8;
            nPixelFormatAttributes[8] = WGL_DEPTH_BITS_ARB;
            nPixelFormatAttributes[9] = CAurInternal::m_nDepthBits;
            nPixelFormatAttributes[10] = WGL_STENCIL_BITS_ARB;
            nPixelFormatAttributes[11] = 8;
            nPixelFormatAttributes[12] = WGL_DOUBLE_BUFFER_ARB;
            nPixelFormatAttributes[13] = 1;
            nPixelFormatAttributes[14] = WGL_SAMPLE_BUFFERS_ARB;
            nPixelFormatAttributes[15] = 1;
            nPixelFormatAttributes[16] = WGL_SAMPLES_ARB;
            nPixelFormatAttributes[17] = nMode;
            nPixelFormatAttributes[18] = 0;
            nPixelFormatAttributes[19] = 0;
            fFloatAttributes[0] = 0.0f;
            fFloatAttributes[1] = 0.0f;

            if (wglChoosePixelFormatARB(hDC, nPixelFormatAttributes,
                                       fFloatAttributes, 1, &nPixelFormat,
                                       &nNumFormats) != 0 && nNumFormats > 0)
            {
                nSampleAttribute = WGL_SAMPLES_ARB;
                wglGetPixelFormatAttribivARB(hDC, nPixelFormat, 0, 1,
                                            &nSampleAttribute, &nSamples);
                ReleaseDC(g_hRenderWnd, hDC);
                return nSamples == nMode;
            }
            ReleaseDC(g_hRenderWnd, hDC);
        }
    }
    return 0;
}
#endif
// PC 0x00463410 GOG 0x00463520 Xbox 0x002CF860
void AurSetClearColor(float fRed, float fGreen, float fBlue, float fAlpha)
{
    GLRender_SetClearColor(fRed, fGreen, fBlue, fAlpha);
}
// PC 0x00463430 GOG 0x00463540 Xbox 0x002CF870
void AurGetClearColor(float* pColor)
{
#ifdef _XBOX
    pColor[0] = (float)(GLRender::cm_pfClearColor & 0xff) / 255.0f;
    pColor[1] = (float)((GLRender::cm_pfClearColor >> 8) & 0xff) / 255.0f;
    pColor[2] = (float)((GLRender::cm_pfClearColor >> 16) & 0xff) / 255.0f;
    pColor[3] = (float)((GLRender::cm_pfClearColor >> 24) & 0xff) / 255.0f;
#else
    glGetFloatv(GL_COLOR_CLEAR_VALUE, pColor);
#endif
}
#ifndef _XBOX

// Dead code: not in the PC executable
void GLRender::GetClearColor(float* pfColor)
{
    glGetFloatv(GL_COLOR_CLEAR_VALUE, pfColor);
}
// PC 0x00463450 GOG 0x00463560
int SetAnisotropicFilter(int nLevel)
{
    if (AurAnisotropicFilterAvailable() != 0 &&
        (float)nLevel <= largest_supported_anisotropy)
    {
        GLRender::cm_nAnisotropy = nLevel;
        g_nCurrentAnisotropy = nLevel;
        return nLevel;
    }

    return g_nCurrentAnisotropy;
}

// Dead code: not in the PC executable
int AurSetAnisotropy(int nLevel)
{
    SetAnisotropicFilter(nLevel);
    return g_nCurrentAnisotropy;
}

// Dead code: not in the PC executable
char* setanisotropy(char* sArguments)
{
    int nLevel = atoi(sArguments);
    if (AurAnisotropicFilterAvailable() == 0 ||
        (float)nLevel > largest_supported_anisotropy)
    {
        return "FAILURE";
    }
    GLRender::cm_nAnisotropy = nLevel;
    g_nCurrentAnisotropy = nLevel;
    return "SUCCESS";
}
// PC 0x00463480 GOG 0x00463590
extern "C" int AurSetAntiAliasingMode(int nMode)
{
    int nResult = AurQueryAntiAliasingMode(nMode);
    if (nResult == 0)
    {
        return nResult;
    }

    g_nOldAliasingMode = g_nAliasingMode;
    g_nAliasingMode = nMode;
    return 1;
}

// Dead code: not in the PC executable
char* setaliasing(char* sArguments)
{
    int nMode = atoi(sArguments);
    if (nMode < 0)
    {
        return "FAILURE";
    }
    if (nMode != 0 && (nMode > 7 || AurIsAAliasingAvailable() == 0))
    {
        return "FAILURE";
    }
    g_nOldAliasingMode = g_nAliasingMode;
    g_nAliasingMode = nMode;
    return "SUCCESS";
}
#else

void AurPersistDisplay()  // Xbox 0x002CF840
{
    g_pD3DDevice->PersistDisplay();
}

void AurReleaseFrameTexture()  // Xbox 0x002CF850
{
    GLRender::ReleaseFrameTexture();
}
#endif

Scene* FindScene(char* sName);

// Dead code: not in the PC executable
static int NodeHasTileData(BSPNode* pNode, void* pData)
{
    return pNode->m_pData->m_pTileData != 0;
}

// Dead code: not in the PC executable
void AuroraSetTileFoggedByWar(Vector& vPosition, bool bFogged)
{
    Scene* pScene = FindScene("mainscene");
    BSPNode* pNode = BSPSearch(pScene->m_pBSPRoot, vPosition, NodeHasTileData, 0);
    nodedata* pData = pNode->m_pData;
    pData->m_pTileData->m_bFade = bFogged;
    if (bFogged)
    {
        pData->m_pTileData->m_fFadeAlpha = 0.0f;
        pScene->m_lstPendingObjects.Add(pNode);
    }
    else
    {
        pScene->m_lstPendingObjects.Remove(pNode);
    }
}

// Dead code: not in the PC executable
char* setfogofwar(char* sArguments)
{
    float pfPosition[3];
    pfPosition[0] = (float)atof(GetToken(&sArguments));
    pfPosition[1] = (float)atof(GetToken(&sArguments));
    pfPosition[2] = (float)atof(GetToken(&sArguments));
    int nFogged = atoi(GetToken(&sArguments));
    AuroraSetTileFoggedByWar(*(Vector*)pfPosition, nFogged == 1);
    return "FOGGED";
}
