#ifndef AURRENDERDX_H
#define AURRENDERDX_H

typedef unsigned int GLenum;
typedef unsigned char GLboolean;
typedef unsigned int GLbitfield;
typedef int GLint;
typedef unsigned int GLuint;
typedef float GLfloat;
typedef float GLclampf;
#define GL_FALSE 0
#define GL_TRUE 1
#define GL_LINE_STRIP 0x0003
#define GL_TRIANGLES 0x0004
#define GL_LIGHTING_BIT 0x00000040
#define GL_TEXTURE_BIT 0x00040000

enum AuroraModelShader
{

    MODEL_SHADER_BUMP_RESET = 11,
    MODEL_SHADER_EMLM = 19,
    MODEL_SHADER_EMLM_DISABLE = 33,

    MODEL_SHADER_NV1X_LIGHTMAP = 22,

    MODEL_SHADER_NV1X_DISABLE = 28,

    MODEL_SHADER_DISABLE = 0,
    MODEL_SHADER_TEXTURE_FOG = 1,
    MODEL_SHADER_FOG = 2,

    MODEL_SHADER_ATTENUATED_NORMAL = 3,
    MODEL_SHADER_DIFFUSE_BUMP = 4,
    MODEL_SHADER_BUMP = 5,

    MODEL_SHADER_BUMP_LIGHTMAP = 6,
    MODEL_SHADER_NORMAL_LIGHTMAP = 7,
    MODEL_SHADER_BUMP_ENVIRONMENT = 8,
    MODEL_SHADER_BUMP_ENVIRONMENT_LIGHTMAP = 9,
    MODEL_SHADER_BUMP_DISABLE = 11,
    MODEL_SHADER_DIFFUSE_BUMP_FOG = 12,
    MODEL_SHADER_DIFFUSE_BUMP_FOG_ALPHA = 13,
    MODEL_SHADER_SPECULAR = 14,
    MODEL_SHADER_SPECULAR_SQUARED = 15,
    MODEL_SHADER_SPECULAR_FOG = 16,
    MODEL_SHADER_ENVIRONMENT_FOG = 17,

    MODEL_SHADER_ENVIRONMENT_ONLY = 20,
    MODEL_SHADER_BUMP_MODULATE = 21,
    MODEL_SHADER_LIGHTMAP_ONLY = 23,
    MODEL_SHADER_TEXTURE_SHADER_DISABLE = 24,
    MODEL_SHADER_TEXTURE_SHADER_BUMP = 25,
    MODEL_SHADER_TEXTURE_SHADER_LOOKUP = 26,
    MODEL_SHADER_PRIMARY_COLOR = 27,
    MODEL_SHADER_TEXTURE_COLOR_FOG = 30,

    MODEL_SHADER_SKIN_BLUR = 30,

    MODEL_SHADER_ENVIRONMENT = 17,
    MODEL_SHADER_ATI_ENVIRONMENT_FOG = 18,

    MODEL_SHADER_BUMPY_SHINY_ENABLE = 20,
    MODEL_SHADER_BUMPY_SHINY_DISABLE = 24,
    MODEL_SHADER_BUMPY_SHINY = 25,

    MODEL_SHADER_BUMP_DIFFUSE = 13,

    MODEL_SHADER_BUMP_SPECULAR = 16,

    MODEL_SHADER_BUMP_MAPPED = 5,

    MODEL_SHADER_LIGHTMAPPED_BUMP_DIFFUSE = 6,

    MODEL_SHADER_LIGHTMAPPED_BUMP_SPECULAR1 = 7,
    MODEL_SHADER_LIGHTMAPPED_BUMP_SPECULAR2 = 8,
    MODEL_SHADER_LIGHTMAPPED_BUMP_SPECULAR4 = 9,
    MODEL_SHADER_LIGHTMAPPED_BUMP_SPECULAR8 = 10,

    MODEL_SHADER_NOISE_SUBTRACT = 34,
    MODEL_SHADER_NOISE_ADD = 35,
    MODEL_SHADER_NOISE_MODULATE = 36,
    MODEL_SHADER_NOISE_EM_SUBTRACT = 37,
    MODEL_SHADER_NOISE_EM_ADD = 38,
    MODEL_SHADER_NOISE_EM_MODULATE = 39,
    MODEL_SHADER_NOISE_LM_SUBTRACT = 40,
    MODEL_SHADER_NOISE_LM_ADD = 41,
    MODEL_SHADER_NOISE_LM_MODULATE = 42,
    MODEL_SHADER_NOISE_EMLM_SUBTRACT = 43,
    MODEL_SHADER_NOISE_EMLM_ADD = 44,
    MODEL_SHADER_NOISE_EMLM_MODULATE = 45,
    MODEL_SHADER_FGLOW = 46,
    MODEL_SHADER_FGLOW_LM = 47,
    MODEL_SHADER_FGLOW_EM = 48,
    MODEL_SHADER_FGLOW_EM_TEXGEN = 49,
    MODEL_SHADER_FGLOW_EMLM = 50,
    MODEL_SHADER_FGLOW_BUMPMAP = 52,
    MODEL_SHADER_FGLOW_BUMPY_SHINY = 53,
    MODEL_SHADER_DESAT = 54,
    MODEL_SHADER_DESAT_LM = 55,
    MODEL_SHADER_DESAT_EM = 56,
    MODEL_SHADER_DESAT_EM_TEXGEN = 57,
    MODEL_SHADER_DESAT_EMLM = 58,
    MODEL_SHADER_DESAT_BUMPMAP = 60,
    MODEL_SHADER_DESAT_BUMPY_SHINY = 61,
    MODEL_SHADER_DESAT_NOISE_SUB = 62,
    MODEL_SHADER_DESAT_NOISE_ADD = 63,
    MODEL_SHADER_DESAT_NOISE_MOD = 64,
    MODEL_SHADER_DESAT_NOISE_SUB_EM = 65,
    MODEL_SHADER_DESAT_NOISE_ADD_EM = 66,
    MODEL_SHADER_DESAT_NOISE_MOD_EM = 67,
    MODEL_SHADER_DESAT_NOISE_SUB_LM = 68,
    MODEL_SHADER_DESAT_NOISE_ADD_LM = 69,
    MODEL_SHADER_DESAT_NOISE_MOD_LM = 70,
    MODEL_SHADER_DESAT_NOISE_SUB_EMLM = 71,
    MODEL_SHADER_DESAT_NOISE_ADD_EMLM = 72,
    MODEL_SHADER_DESAT_NOISE_MOD_EMLM = 73,
    MODEL_SHADER_NOISE_DISABLE = 74,
    MODEL_SHADER_HOLO = 75,
    MODEL_SHADER_HOLO_DESAT = 76,
    MODEL_SHADER_HOLO_DISABLE = 77,
    MODEL_SHADER_ILLUM = 78,
    MODEL_SHADER_ILLUM_ENV = 79,
    MODEL_SHADER_ILLUM_ENV_TEXGEN = 80,
    MODEL_SHADER_ILLUM_NOISE_SUBTRACT = 81,
    MODEL_SHADER_ILLUM_NOISE_ADD = 82,
    MODEL_SHADER_ILLUM_NOISE_MODULATE = 83,
    MODEL_SHADER_ILLUM_NOISE_EM_SUBTRACT = 84,
    MODEL_SHADER_ILLUM_NOISE_EM_ADD = 85,
    MODEL_SHADER_ILLUM_NOISE_EM_MODULATE = 86,
    MODEL_SHADER_ILLUM_NOISE_LM_SUBTRACT = 87,
    MODEL_SHADER_ILLUM_NOISE_LM_ADD = 88,
    MODEL_SHADER_ILLUM_NOISE_LM_MODULATE = 89,
    MODEL_SHADER_ILLUM_NOISE_EMLM_SUBTRACT = 90,
    MODEL_SHADER_ILLUM_NOISE_EMLM_ADD = 91,
    MODEL_SHADER_ILLUM_NOISE_EMLM_MODULATE = 92,
    MODEL_SHADER_ILLUM_DESAT = 93,
    MODEL_SHADER_ILLUM_DESAT_LM = 94,
    MODEL_SHADER_ILLUM_DESAT_EM = 95,
    MODEL_SHADER_ILLUM_DESAT_EMLM = 97,
    MODEL_SHADER_ILLUM_DESAT_BUMPMAP = 99,
    MODEL_SHADER_ILLUM_DESAT_BUMPY_SHINY = 100,
    MODEL_SHADER_ILLUM_DESAT_NOISE_SUB = 101,
    MODEL_SHADER_ILLUM_DESAT_NOISE_ADD = 102,
    MODEL_SHADER_ILLUM_DESAT_NOISE_MOD = 103,
    MODEL_SHADER_ILLUM_DESAT_NOISE_SUB_EM = 104,
    MODEL_SHADER_ILLUM_DESAT_NOISE_ADD_EM = 105,
    MODEL_SHADER_ILLUM_DESAT_NOISE_MOD_EM = 106,
    MODEL_SHADER_ILLUM_DESAT_NOISE_SUB_LM = 107,
    MODEL_SHADER_ILLUM_DESAT_NOISE_ADD_LM = 108,
    MODEL_SHADER_ILLUM_DESAT_NOISE_MOD_LM = 109,
    MODEL_SHADER_ILLUM_DESAT_NOISE_SUB_EMLM = 110,
    MODEL_SHADER_ILLUM_DESAT_NOISE_ADD_EMLM = 111,
    MODEL_SHADER_ILLUM_DESAT_NOISE_MOD_EMLM = 112
};

extern const unsigned int enableTranslationTable[];

extern unsigned long dwBumpyShinyVPVertexShader[];
extern unsigned long dwBumpMapVPVertexShader[];
extern unsigned long dwStandardVPVertexShader[];
extern unsigned long dwStandardLitVPVertexShader[];
extern unsigned long dwStandardDirtyVPVertexShader[];
extern unsigned long dwStandardDirtyEMVPVertexShader[];
extern unsigned long dwStandardDirtyEMLitVPVertexShader[];
extern unsigned long dwStandardDirtyEMLMVPVertexShader[];
extern unsigned long dwStandardDirtyEMLMLitVPVertexShader[];
extern unsigned long dwStandardDirtyLitVPVertexShader[];
extern unsigned long dwStandardDirtyLMVPVertexShader[];
extern unsigned long dwStandardDirtyLMLitVPVertexShader[];
extern unsigned long dwStandardDirtyLSVPVertexShader[];
extern unsigned long dwStandardDirtyLSEMVPVertexShader[];
extern unsigned long dwStandardDirtyLSEMLitVPVertexShader[];
extern unsigned long dwStandardDirtyLSEMLMVPVertexShader[];
extern unsigned long dwStandardDirtyLSEMLMLitVPVertexShader[];
extern unsigned long dwStandardDirtyLSLitVPVertexShader[];
extern unsigned long dwStandardDirtyLSLMVPVertexShader[];
extern unsigned long dwStandardDirtyLSLMLitVPVertexShader[];
extern unsigned long dwEmitterVPVertexShader[];
extern unsigned long dwMotionBlurredVPVertexShader[];
extern unsigned long dwMotionBlurredLitVPVertexShader[];
extern unsigned long dwBumpedOutVPVertexShader[];
extern unsigned long dwBumpedOutLitVPVertexShader[];
extern unsigned long dwFogTestVPVertexShader[];
extern unsigned long dwHeatDistortionVPVertexShader[];
extern unsigned long dwDreamDistortionVPVertexShader[];
extern unsigned long dwLightProjectionVPVertexShader[];
extern unsigned long dwHoloVPVertexShader[];
extern unsigned long dwHoloLitVPVertexShader[];
extern unsigned long dwHoloSkinVPVertexShader[];
extern unsigned long dwHoloSkinLitVPVertexShader[];
extern unsigned long dwFogOutputVPVertexShader[];
extern unsigned long dwBumpyShinySkinVPVertexShader[];
extern unsigned long dwSkinVPVertexShader[];
extern unsigned long dwSkinLitVPVertexShader[];
extern unsigned long dwSkinBumpedOutVPVertexShader[];
extern unsigned long dwSkinBumpedOutLitVPVertexShader[];
extern unsigned long dwSkinMotionBlurVPVertexShader[];
extern unsigned long dwSkinMotionBlurLitVPVertexShader[];
extern unsigned long dwSkin3BoneVPVertexShader[];
extern unsigned long dwSkin3BoneLitVPVertexShader[];
extern unsigned long dwSkinBumpyVPVertexShader[];
extern unsigned long dwSkinBumpyLitVPVertexShader[];
extern unsigned long dwNewSkinBumpyVPVertexShader[];
extern unsigned long dwSkinSphereMapVPVertexShader[];
extern unsigned long dwSkinSphereMapLitVPVertexShader[];
extern unsigned long dwSkinCubeMapVPVertexShader[];
extern unsigned long dwSkinCubeMapLitVPVertexShader[];
extern unsigned long dwBumpMapOnePassVPVertexShader[];
extern unsigned long dwBumpMapOnePassLitVPVertexShader[];
extern unsigned long dwBumpMapDiffuseVPVertexShader[];
extern unsigned long dwBumpMapDiffuseLitVPVertexShader[];
extern unsigned long dwBumpMapSpecularVPVertexShader[];
extern unsigned long dwBumpMapSpecularLitVPVertexShader[];
extern unsigned long dwBlurVPVertexShader[];
extern unsigned long dwPhongVPVertexShader[];
extern unsigned long dwShadowTriMeshVPVertexShader[];
extern unsigned long dwShadowTriMeshVariantVPVertexShader[];
extern unsigned long dwSkinShadowVariantVPVertexShader[];

extern unsigned long cBumpyShinyLightMappedVPDeclaration[];
extern unsigned long cBumpyShinyRegularVPDeclaration[];
extern unsigned long cBumpMapVPDeclaration[];
extern unsigned long cStandardVPDeclaration[];
extern unsigned long cStandardVP2Declaration[];
extern unsigned long cEmitterVPDeclaration[];
extern unsigned long cMotionBlurredVPDeclaration[];
extern unsigned long cBumpedOutVPDeclaration[];
extern unsigned long cFogTestVPDeclaration[];
extern unsigned long cLightProjectionVPDeclaration[];
extern unsigned long cFogOutputVPDeclaration[];
extern unsigned long cBumpyShinySkinVPDeclaration[];
extern unsigned long cSkinVPDeclaration[];
extern unsigned long cSkinBumpedOutVPDeclaration[];
extern unsigned long cSkinMotionBlurVPDeclaration[];
extern unsigned long cSkin3BoneVPDeclaration[];
extern unsigned long cSkinBumpyVPDeclaration[];
extern unsigned long cSkinSphereMapVPDeclaration[];
extern unsigned long cSkinCubeMapVPDeclaration[];
extern unsigned long cBumpMapOnePassVPDeclaration[];
extern unsigned long cBumpMapDiffuseVPDeclaration[];
extern unsigned long cBumpMapSpecularVPDeclaration[];
extern unsigned long cSkinFogOutputVPDeclaration[];
extern unsigned long cBlurVPDeclaration[];
extern unsigned long cShadowTriMeshVariantVPDeclaration[];
extern unsigned long cSkinShadowVPDeclaration[];
extern char cEmitterVP[];
extern char cShadowTriMeshVP[];

extern LPDIRECT3DDEVICE8 g_pD3DDevice;

extern int g_nMatrixStackDepth;

struct AuroraShaderObject
{
    AuroraShaderObject()
    {
        m_pFunction = NULL;
        m_pDeclaration = NULL;
        m_hShader = 0;
    }
    ~AuroraShaderObject()
    {
        if (m_hShader)
        {
            g_pD3DDevice->DeleteVertexShader(m_hShader);
        }
    }
    const DWORD* m_pFunction;
    const DWORD* m_pDeclaration;
    DWORD m_hShader;
};

struct TextureInfo
{
    TextureInfo()  // Xbox 0x00296CF0
    {
        m_nComponents = 0;
        m_nType = 0;
        m_nWrapR = 0;
        m_nWrapS = 3;
        m_nWrapT = 3;
        m_nMagFilter = 5;
        m_nMinFilter = 5;
        m_nMipFilter = 5;
    }
    int m_nComponents;
    int m_nType;
    int m_nWrapR;
    int m_nWrapS;
    int m_nWrapT;
    int m_nMagFilter;
    int m_nMinFilter;
    int m_nMipFilter;
};
extern DWORD g_hGrassVertexShader;
extern int g_bConvolutionSetUp;
extern DWORD g_hConvolutionVertexShader;
extern float multiplier;
extern float g_afConvolutionWeights[25];

extern int totalvertexpool;
extern int totalvertexpool4k;
extern int totalindexpool;
extern int totalindexpool4;

unsigned long D3DUsageConvert(unsigned long nUsage);
unsigned long D3DFormatConvert(unsigned long nFormat);
unsigned long D3DLockModeConvert(unsigned long nFlags);

extern const unsigned int streamTranslationTable[];

class GLRender
{

    friend class ImposterManager;
    friend class CAurTextureBasic;
    friend class CAurTriangleBin;
    friend void EndImposterRender(unsigned long nRecord);
    friend void RenderBumpMapped(VertexPrimitiveFlat* pPrimitive);
    friend void RenderDiffuseBumpMappedPass(VertexPrimitiveFlat* pPrimitive);
    friend void RenderEMBM(VertexPrimitiveFlat* pPrimitive);
    friend void RenderEMLM(VertexPrimitiveFlat* pPrimitive);
    friend void RenderEnvironmentMapped(VertexPrimitiveFlat* pPrimitive, bool, bool);
    friend void RenderFlatDecal(VertexPrimitiveFlat* pPrimitive);
    friend void RenderLightMapped(VertexPrimitiveFlat* pPrimitive);
    friend void RenderLightMappedBumpDiffuse(VertexPrimitiveFlat* pPrimitive);
    friend void RenderLightMappedBumpSpecular(VertexPrimitiveFlat* pPrimitive);
    friend void RenderNV1xEMLM(VertexPrimitiveFlat* pPrimitive);
    friend void RenderNoiseMapped(VertexPrimitiveFlat* pPrimitive, int nTexture, int nCoordSpace);
    friend void RenderNormalMapped(VertexPrimitiveFlat* pPrimitive);
    friend void RenderSpecularBumpMappedPass(VertexPrimitiveFlat* pPrimitive);
    friend void ExecuteSkinTransforms(MdlNodeSkin* pNode, List<Vector>& tbones,
                                      List<Matrix>& rbones,
                                      VertexPrimitiveSkinned* pPrimitive,
                                      bool bBumpedOut);
    friend void RenderSkinnedVP(VertexPrimitiveSkinned* pPrimitive);
    friend void RenderSkinnedVPBlur(VertexPrimitiveSkinned* pPrimitive);
public:

    static void SetFogf(Aurora::AuroraEnableEnums nMode, float fValue);

    static void SetFogfv(Aurora::AuroraEnableEnums nMode, Vector& vValue);

    static void Clear(unsigned long nFlags);

    static void SetVertexData2f(Aurora::AuroraStreamMode nStream,
                                float fX, float fY)
    {

        g_pD3DDevice->SetVertexData2f(streamTranslationTable[nStream], fX, fY);
    }

    static void SetVertexData4f(Aurora::AuroraStreamMode nStream, float fX, float fY, float fZ, float fW)
    {
        g_pD3DDevice->SetVertexData4f(streamTranslationTable[nStream], fX, fY, fZ, fW);
    }

    static void ApplyMatrix(int nMode);

    enum { MAX_SHADOW_VERTICES = 4096 };
    static unsigned short m_UsedVertices[];
    static float* cm_pUserShadowData;

    enum { SHADOW_VERTEX_USED = 1 };
    static int BuildShadowArray(const Vector& vLight, const float& fRadius,
                                const Plane& plane, const Vector& vNearCap,
                                const Vector& vFarCap, int nVertices,
                                RenderVertexV* pVertices);
    static void RenderShadowArray(int nVertices, int nEdges, int nPool);
    static void InitExtensions();
    static int InitializeAntiAliasing();
    static void Shutdown(int bReleaseRenderer);
    static void DrawFromVerts(Aurora::AuroraPrimitiveTypes nPrimitive, List<Vector>& lstVertices);
    static void DrawTriangles(List<MaxFace>& lFaces, RenderVertexV* pVertices,
                              RenderVertexC* pColors);
    static void RenderObjectsVTQuadUP(RenderVertexVT* pVertices, int nVertices);
    static void RenderObjectsVCUP(Aurora::AuroraPrimitiveTypes nPrimitive,
                                  RenderVertexVC* pVertices, int nVertices);
    static void RenderObjectsVTCQuadUP(RenderVertexVTC* pVertices, int nVertices);
    static void RenderObjectsVTCQuad(unsigned long nPool, int nVertices);
    static void RenderObjectsVTC(Aurora::AuroraPrimitiveTypes nPrimitive,
                                 unsigned long nPool, int nVertices);

    static void DrawSphereBound(float fRadius, Vector& vCenter,
                                const Vector& vColor, float fScale,
                                bool bBillboard);
    static void InitializeATIFragmentShaders();
    static void EnableFragmentShaders(int nShader, CAurTexture* pTexture0,
        CAurTexture* pTexture1, CAurTexture* pTexture2, CAurTexture* pTexture3);
    static void LoadProgramNV(unsigned int nProgram, const DWORD* pFunction,
                              const DWORD* pDeclaration);

    static void DrawAxisAlignedFrame(const Vector& vMinimum,
                                     const Vector& vMaximum,
                                     const Vector& vColor);

    static void TransformTextureMatrix(float fAngle)
    {

        if (fAngle != 0.0f)
        {
            int nMode = cm_dwCurrentTransformState;
            SetMatrixMode(3);
            PushCurrentMatrix();
            LoadMatrixIdentity();
            Rotate(fAngle, 0.0f, 0.0f, 1.0f);
            SetMatrixMode(nMode);
        }
    }
    static void RestoreTextureMatrix(float fAngle)
    {
        if (fAngle != 0.0f)
        {
            int nMode = cm_dwCurrentTransformState;
            SetMatrixMode(3);
            PopCurrentMatrix();
            SetMatrixMode(nMode);
        }
    }
    static void Transform(const Vector& vPosition,
                          const Quaternion& qOrientation, int nForce);

    static void Scale(float fX, float fY, float fZ);
    static void SetViewPort(double fFieldOfView, double fAspect,
                            double fNearClip, double fFarClip);
    static void SetViewPort(int nX, int nY, int nWidth, int nHeight);

    static int cm_bEnablePausePlane;
    static int cm_nAnisotropy;
    static unsigned int cm_uiCurrentStage;
private:
    static unsigned int cm_nGLCurrentTID[4];
public:
    static void SetActiveTexture(unsigned long nStage);
    static void SetTextureCoordGenerationState(
        Aurora::AuroraTexCoordMappingModes nMode);
    static void SetCurrentTID(unsigned int nTID);
    static int SetCurrentStageTID(unsigned int nStage, unsigned int nTID);
    static bool cm_bVSync;
    static float m_ForceSightColor[4];
    static float m_PerInstanceIllumination[4];
    static bool m_bSpeedBlurEnabled;
    static bool m_bSaturationEnabled;
    static bool m_bScanNoiseEnabled;

    static bool m_bFilmNoiseEnabled;
    static bool cm_bFirstFrameBufferFrame;
    static float m_fSaturation;

    static Vector m_vSaturationMultiplier;
    static float m_fAccumulationRatio;
    static HDC m_hDC;
    static HGLRC m_hGLRC;
    static HDC cm_hAccumulationHDC;

    static unsigned int cm_nAccumulationBlur;

    static PBUFFERARB* cm_hAccumulationPBuffer;

    static HGLRC cm_hAccumulationHGLRC;
    static CAurTexture* cm_pFilmNoiseTexture;
    static CAurTexture* cm_pForceDistortionTexture;
    static unsigned int cm_pHeatDistortionVertexProg;
    static unsigned int cm_pDreamDistortionVertexProg;
    static unsigned int cm_nBufferRegionTexture;
    static unsigned int cm_tidAttenuationTexture;

    static void BindTexture(Aurora::AuroraEnableEnums nTarget,
                            unsigned long nTexture);
    static unsigned long RequestPool(Aurora::AuroraBufferRequestType nType,
                            unsigned long nSize, unsigned long nUsage,
                            unsigned long nPoolFlags, unsigned long* pnPool);
    static void* LockPool(unsigned long nPool, unsigned long nOffset,
                          unsigned long nSize, unsigned long nCount);
    static void UnlockPool(unsigned long nPool);
    static void DeletePool(unsigned long nPool);
    static void ResizePool(unsigned long nPool, unsigned long nSize);

    static unsigned long AddVertexPool(D3DVertexBuffer* pBuffer, unsigned long nSize);
    static unsigned long AddIndexPool(D3DIndexBuffer* pBuffer, unsigned long nSize);
    static D3DResource* GetPool(unsigned long nPool);
    static void ShutdownPool();

    enum { SHADOW_CONSTANT_LIGHT_CLIP = 14, SHADOW_CONSTANT_LIGHT_VIEW = 16 };
    static void SetShadowLightConstants();

    static void GenTextures(unsigned int nCount, unsigned int* pnTextures);

    static void RenderObjectsVTCQuadUPVP(RenderVertexVTC* pVertices, int nVertices);

    enum { MAX_QUAD_VERTICES = 60000 };

    static void RenderObjectsVC(Aurora::AuroraPrimitiveTypes nPrimitive, unsigned long nPool, int nVertices);

    static void SetPoolBufferHeaders(unsigned long nPool, D3DVertexBuffer* pBuffer,
                                     D3DVertexBuffer* pOffsetBuffer, unsigned long nOffset);
    static void SetCombinerConstant0(Vector& vColor, float fAlpha);
    static void SetCombinerConstant1(Vector& vColor, float fAlpha);
    static void SetFragmentShaderConstant0(Vector& vColor, float fAlpha);
    static void SetFragmentShaderConstant1(Vector& vColor, float fAlpha);
private:
    static void (*pfuncSetPixelShaderAmbientColor)(Vector& vColor, float fAlpha);
    static void (*pfuncSetBumpLightColor)(Vector& vColor, float fAlpha);
    static void (*pfuncEnablePixelShaders)(int nShader, CAurTexture* pTexture0,
                                          CAurTexture* pTexture1,
                                          CAurTexture* pTexture2,
                                          CAurTexture* pTexture3);
public:
    static void DisableCombiners(CAurTexture* pTexture);

    static void EnablePixelShaders(int nShader, CAurTexture* pTexture0,
                               CAurTexture* pTexture1, CAurTexture* pTexture2,
                               CAurTexture* pTexture3);
    static PBUFFERARB* CreatePBuffer(int nWidth, int nHeight);

    static void MipmapFilter(HDC hDC, HGLRC hContext, float fWidth,
                             float fHeight, PBUFFERARB* pBuffer,
                             unsigned int nTexture, float fSourceSize);

    static void MipmapFilterATI(HDC hDC, HGLRC hContext, float fWidth,
                                float fHeight, PBUFFERARB* pBuffer,
                                unsigned int nTexture, float fSourceSize);
    static void InitAttenuationTexture();

    static void RenderOverlayFilmNoise(unsigned int nTexture, bool bScanLines);

    static void RenderOverlayFilmNoiseATI(unsigned int nTexture, bool bScanLines);

    static unsigned int cm_nFilmNoiseShaderATI;
    static void RenderOverlayOverbrighten(unsigned int nTexture);

    static void RenderForceDistortion(unsigned int nTexture);

    static void RenderForceDistortionATI(unsigned int nTexture);

    static unsigned int cm_nForceDistortionShaderATI;

    enum { DISTORTION_ENV_PARAMETER = 15 };

    static void RenderOverlayOverbrightenATI(unsigned int nTexture);
    static unsigned int cm_nOverbrightenRed;
    static unsigned int cm_nOverbrightenGreen;
    static unsigned int cm_nOverbrightenBlue;
    static void FrameBufferModificationPixelShaders(unsigned long nMode,
                                                    unsigned long nTexture0,
                                                    unsigned long nTexture1,
                                                    unsigned long nTexture2,
                                                    unsigned long nTexture3);

    enum
    {

        FRAMEBUFFER_SHADER_CONVOLUTION = 1,
        FRAMEBUFFER_SHADER_DISABLE = 2,
        FRAMEBUFFER_SHADER_COPY = 4,

        FRAMEBUFFER_SHADER_FOUR_DECALS = 8,
        FRAMEBUFFER_SHADER_SOFT_SHADOW = 0x256,

        FRAMEBUFFER_SHADER_SATURATION = 0x16,

        FRAMEBUFFER_SHADER_OVERBRIGHTEN = 0x512,

        FRAMEBUFFER_SHADER_FILM_NOISE = 0x32,

        FRAMEBUFFER_SHADER_ACCUMULATION_BLUR = 0x128,

        FRAMEBUFFER_SHADER_FORCE_DISTORTION = 0x64
    };
    static void FrameBufferModificationPixelShadersATI(unsigned int nMode,
                                                       unsigned int nTexture0,
                                                       unsigned int nTexture1,
                                                       unsigned int nTexture2,
                                                       unsigned int nTexture3);
    static void RenderFrameToTextureATI(unsigned int nTexture);

    static void RenderFrameToTexture(unsigned int nTexture);

    static void RenderAccumulationBlur(unsigned int nTexture);

    static void RenderAccumulationBlurATI(unsigned int nTexture);

    static unsigned int cm_nAccumulationBlurShaderATI;
    static void FrameBufferModificationsATI2(unsigned long nFlags);
    static void FrameBufferModifications2(unsigned long nFlags);

    static void FrameBufferModifications(unsigned long nFlags);
    static void FrameBufferModificationsATI(unsigned long nFlags);

    static void RenderOverlayConvolution(D3DTexture* pTexture);

    static void RenderOverlayConvolutionATI(unsigned int nTexture);

    static void BloomFilter(HDC hDC, HGLRC hContext, float fWidth,
                            float fHeight, PBUFFERARB* pBuffer,
                            unsigned int nTexture, float fSourceSize,
                            int bSoftShadows);

    static void BloomFilterATI(HDC hDC, HGLRC hContext, float fWidth,
                               float fHeight, PBUFFERARB* pBuffer,
                               unsigned int nTexture, float fSourceSize,
                               int bSoftShadows);

    static void BloomFilterFromTexture(HDC hDC, HGLRC hContext, float fWidth,
                                       float fHeight, unsigned int nTexture,
                                       float fSourceWidth, float fSourceHeight);
    static void RenderSaturationAdjustment(unsigned int nTexture);

    static bool cm_bPBuffersAllocated;
    static bool cm_bSetUpFrameBuffer;
    static void RenderSaturationAdjustmentATI(unsigned int nTexture);
    static unsigned int cm_nTargetTexture;

    static void InitializeFrameBufferModifications();
    static void InitializeFrameBufferModificationFragmentShadersATI();

    enum { CONVOLUTION_BUFFER_COUNT = 6 };
private:
    static unsigned int cm_nConvolutionRenderTexture[CONVOLUTION_BUFFER_COUNT];
    static HDC cm_hConvolutionHDC[CONVOLUTION_BUFFER_COUNT];
    static HGLRC cm_hConvolutionHGLRC[CONVOLUTION_BUFFER_COUNT];
    static PBUFFERARB* cm_hConvolutionPBuffer[CONVOLUTION_BUFFER_COUNT];
public:
    static unsigned int cm_nRedTexture;
    static unsigned int cm_nGreenTexture;
    static unsigned int cm_nBlueTexture;
    static unsigned int cm_nOverbrightenShaderATI;
    static unsigned int cm_nSaturationShaderATI;
    static unsigned int cm_nPerPixelFlareShaderATI;
    static unsigned int cm_nDecalShaderATI;
    static unsigned int cm_n4DecalShaderATI;

    enum
    {
        FRAMEBUFFER_LOOKUP_SIZE = 256,
        FRAMEBUFFER_RED_THRESHOLD = 234,
        FRAMEBUFFER_GREEN_THRESHOLD = 216,
        FRAMEBUFFER_BLUE_THRESHOLD = 216,
        FRAMEBUFFER_GREEN_SHIFT = 8,
        FRAMEBUFFER_BLUE_SHIFT = 16
    };

    enum
    {
        FRAMEBUFFER_OVERBRIGHTEN = 1,
        FRAMEBUFFER_CONVOLUTION = 2,
        FRAMEBUFFER_NOISE = 4,
        FRAMEBUFFER_SATURATION = 8,
        FRAMEBUFFER_SPEED_BLUR = 16,
        FRAMEBUFFER_FORCE_DISTORTION = 32
    };
    static void MakeLookUpTexture(float fGamma);

    static int GetAvailableTextureMemory();

    static int SetSpecularMode(int bSeparateSpecular);
    static void SetVertexBuffer(unsigned int nStride, unsigned int nOffset,
                                unsigned long nPool, int nUsage);

    static void SetInterleavedBuffer(unsigned int nStride, int nFlags,
                                    unsigned long nPool, int nVertexCount,
                                    MdlNodeTriMesh* pMesh, unsigned long nOffset);

    enum VertexAttributeIndex
    {
        VERTEX_ATTRIBUTE_SKIN_WEIGHT = 1,
        VERTEX_ATTRIBUTE_BONE_INDEX = 4,
        VERTEX_ATTRIBUTE_TANGENT_BASIS0 = 12,
        VERTEX_ATTRIBUTE_TANGENT_BASIS1 = 13,
        VERTEX_ATTRIBUTE_TANGENT_BASIS2 = 14
    };
    static void SetColorBuffer(unsigned int nStride, unsigned int nOffset,
                               unsigned long nPool, int nUsage);
    static void SetNormalBuffer(unsigned int nStride, unsigned int nOffset,
                                unsigned long nPool, int nUsage);
    static void SetTexCoordBuffer(unsigned int nStride, unsigned int nOffset,
                                  unsigned long nPool, int nUsage);

    static void SetLightmapTexCoordToStage0(unsigned int nStride, int nFlags,
                                            unsigned long nPool,
                                            int nVertexCount,
                                            MdlNodeTriMesh* pMesh,
                                            unsigned long nOffset);
    static void SetDecalTexCoordToStage0(unsigned int nStride, int nFlags,
                                         unsigned long nPool, int nVertexCount,
                                         MdlNodeTriMesh* pMesh,
                                         unsigned long nOffset);
    static void DrawElements(Aurora::AuroraPrimitiveTypes nPrimitive,
                             unsigned int nCount, unsigned int nOffset,
                             unsigned long nPool);
    static void RenderSquares(unsigned long nPool);
    static void RenderDrawableSquares();

    static void RenderBox(const Vector& vMinimum, const Vector& vMaximum, const Vector& vColor);

    static void ActivateTextureStage(unsigned long nStage)
    {
        GLRender::cm_uiCurrentStage = nStage;
    }

    static void DrawLightmappedGrass(void* pVertices, int nVertexStride,
                                     void* pIndices, int nStride, int nFirst,
                                     int nQuads);

    static void RenderPausePlane();
    static List<unsigned long> cm_listSquaresToRender;
    static void AddSquareToRender(unsigned long nPool);
    static void RemoveSquareToRender(unsigned long nPool);
    static void MakeNormalizationCubeMap(int nSize);
    static void CreateCubeTexture(CAurTexture* pTexture, bool bMipMaps,
                                  int nIndex);
    static void CreateProcessedCubeTexture(CAurTexture* pTexture, bool bMipMaps,
                                           int nIndex);

    static void CreateTexture(CAurTexture* pTexture, bool bMipMaps, int nIndex, bool bLinear);
    static void CreateProcessedTexture(CAurTexture* pTexture, bool bMipMaps,
                                       int nIndex, bool bLinear);
    static void ConvertHeightFieldAndLoadNormalMapTexture(
        unsigned char* pHeightField, int nWidth, int nHeight, int nRowWidth,
        int nRowCount, float fScale, int bUpdate, bool bNormalMap);
    static int SetUpImposters(int nType, float* pfValues);
    static void SetFilmNoiseTexture(CAurTexture* pTexture);
    static void SetDirtyTexture(int nIndex, CAurTexture* pTexture);
    static void EnableDreamDistortion(bool bLetterbox);
    static void DisableDreamDistortion();
    static void EnableFury(short nLevel);
    static void RenderDreamDistortion(D3DTexture* pFrame, D3DTexture* pTarget);
    static void RenderFury(D3DTexture* pTarget);
    static CAurTexture* m_pDreamDistortTexture;
    static bool m_bDreamDistortEnabled;
    static bool m_bDreamDistortLetterbox;
    static CAurTexture* m_pHologramFilterTexture;
    static short m_FuryLevel;
    static CAurTexture* m_pFuryTexture;
private:
    static CAurTexture* m_pDirtyTexture[3];
public:
    static void InitRenderSystem();
    static int GetFogArraysInfoRef();
    static void SetViewTransform(Vector& vPosition, Quaternion& qOrientation);
    static void SetUpSoftShadowsARB();
    static void SetUpSoftShadowsATI();
    static void InitializeImageSpaceSoftShadows();

    static PBUFFERARB* cm_hSoftShadowPBuffer;
    static PBUFFERARB* cm_hSoftShadowTargetPBuffer;
    static unsigned int cm_nSoftShadowRenderTexture;
    static unsigned int cm_nSoftShadowTargetRenderTexture;
    static unsigned int cm_nSoftShadowShaderATI;

    static unsigned int cm_nPerPixelFlareShader;

    static unsigned long cm_nScreenWidthPow2;
    static unsigned long cm_nScreenHeightPow2;

    static HDC cm_hSoftShadowHDC;
    static HDC cm_hSoftShadowTargetHDC;
    static HGLRC cm_hSoftShadowHGLRC;
    static HGLRC cm_hSoftShadowTargetHGLRC;
    static void SetUpSoftShadows();
    static void FinishSoftShadows();
    static void FinishSoftShadowsATI();

    static bool cm_bSetUpImageSpaceShadows;

    enum { STENCIL_WRITE_MASK = 0xFF, SHADOW_STENCIL_MASK = 0xF };

    enum { DISTORTION_STENCIL_MASK = 1 };
    static void SetUpTextFormat();
    static void PrintStringAtScreenPos(char* szString, float fX, float fY);

    static void PushAttrib(unsigned long nMask)
    {
    }
    static void PopAttrib()
    {
    }

    static void BeginImmediatePrimitive(Aurora::AuroraPrimitiveTypes nType);
    static void EndImmediatePrimitive()
    {
        g_pD3DDevice->End();
    }

    static void Enable(Aurora::AuroraEnableEnums nCap);
    static void Disable(Aurora::AuroraEnableEnums nCap);
    static void SetBlendFunc(Aurora::AuroraBlendModes nSource, Aurora::AuroraBlendModes nDestination);


    static D3DBaseTexture* cm_pCurrentTexture[4];

    static void PopCurrentMatrix();

    static void EnableClientState(int nArray);
    static void DisableClientState(int nArray);

    static void SetPixelShaderAmbientColor(Vector& vColor, float fAlpha);
    static void SetBumpLightColor(Vector& vColor);

    static void LoadMatrixIdentity();
    static void MultMatrix(const float* pMatrix);
    static void Translate(float fX, float fY, float fZ);
    static void Rotate(float fAngle, float fX, float fY, float fZ);

    static bool IsProgramNV(int nProgram);

    static void BindVertexProgram(int nProgram);

    static void SetUpMatrixConstantsForShaders();

    static void CopyTextureToTextureMemory(void* pImage, D3DLOCKED_RECT* pLock, int nWidth, int nHeight, int nFormat);
    static void CopyVolumeToTextureMemory(void* pImage, D3DLOCKED_BOX* pLock, int nWidth, int nHeight, int nDepth,
                                          int nFormat);

    static void ReadPixelsFromBuffer(int nX, int nY, int nWidth, int nHeight, int nFormat, unsigned char* pPixels);

    static D3DTexture* cm_pRedTexture;
    static D3DTexture* cm_pGreenTexture;
    static D3DTexture* cm_pBlueTexture;
    static D3DTexture* cm_pConvolutionTextureSmall;
    static D3DTexture* cm_pConvolutionTextureMedium;
    static D3DTexture* cm_pConvolutionTextureLarge;

    static void SetMatrixMode(int nMode)
    {
        cm_dwCurrentTransformState = nMode;
    }

    static void PushCurrentMatrix();

    static void LoadViewIdentity();

    static void SetPolygonRenderMode(int nFace, int nFill)
    {
        g_pD3DDevice->SetRenderState(D3DRS_FILLMODE, fillTranslationTable[nFill]);
    }

    static void GetViewPort(int* pViewport);

    static void SetPerspectiveTransform(double fFieldOfView, double fAspect, double fNearClip, double fFarClip);

    static void SetOrthoTransform(double fLeft, double fRight, double fBottom, double fTop, double fNear, double fFar);

    static void DeleteTextures(unsigned int nCount, const unsigned int* pnTextures);

    static void SetClearColor(float fRed, float fGreen, float fBlue, float fAlpha);

    static void SetTextureParameteri(int nTarget, int nParam, int nValue);

    static void SetColor4f(float fRed, float fGreen, float fBlue, float fAlpha);

    static void SetAlphaFunc(int nFunc, float fReference);
    static void SetStencilOp(int nFail, int nZFail, int nPass);
    static void SetStencilMask(unsigned int nMask);
    static void SetStencilFunc(int nFunc, int nReference, unsigned int nMask);
    static void SetColorMask(unsigned char bRed, unsigned char bGreen, unsigned char bBlue, unsigned char bAlpha);

    static bool IsEnabled(Aurora::AuroraEnableEnums nCap)  // Xbox 0x002C3240
    {
        if (enableTranslationTable[nCap] == 0x7fffffff)
        {
            return true;
        }
        DWORD nValue;
        g_pD3DDevice->GetRenderState((D3DRENDERSTATETYPE)enableTranslationTable[nCap], &nValue);

        return nValue ? true : false;
    }

    static void SetDepthMask(unsigned char bWrite)
    {
        D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, bWrite);
    }
    static void SetFrontFace(int nWinding)
    {
        D3DDevice_SetRenderState(D3DRS_CULLMODE, cullTranslationTable[nWinding]);
    }

    static void GenProgramsNV(int nCount, unsigned int* pnPrograms);
    static void DeleteProgramsNV(int nCount, unsigned int* pnPrograms);

    static void RestoreVertexBuffer(unsigned long nPool);

    static void BackUpGraphics();
    static void RestoreGraphics();
    static void RenderOverlayHelper(int nUnused, D3DTexture* pTarget, D3DBaseTexture* pSource, int nWidth,
                                    int nHeight, int nTargetWidth, int nTargetHeight);
    static void RenderFrameToTexture(D3DBaseTexture* pSource, D3DTexture* pTarget);

    static void ResetViewPort(int nX, int nY, int nWidth, int nHeight);
    static void RemoveAllDrawableSquares();

    static void DrawTriangles(int nFaces, List<MaxFace>& lFaces, unsigned long nVertexPool, int nVertexStride,
                              int nPositionOffset, short nVertexCount, unsigned long nColorPool,
                              int nPoolOffset);
    static int BuildShadowArray(const Vector& vLight, const float& fRadius, const Plane& plane,
                                const Vector& vNearCap, const Vector& vFarCap, int nVertices,
                                unsigned long nPool, int nOffset, int nStride);

    static D3DTexture* cm_pAttenuationTexture;
    static D3DTexture* cm_pBrightenRedTexture;
    static D3DTexture* cm_pBrightenGreenTexture;
    static D3DTexture* cm_pBrightenBlueTexture;
    static int cm_nAliasingMode;
    static List<AuroraShaderObject*> cm_listShaderObjects;
    static D3DVIEWPORT8 cm_D3DViewPort;
    static LPD3DXMATRIXSTACK cm_pProjectionStack;
    static LPD3DXMATRIXSTACK cm_pViewStack;
    static LPD3DXMATRIXSTACK cm_pWorldStack;
    static LPD3DXMATRIXSTACK cm_pTextureStack;
    static List<D3DVIEWPORT8> cm_listViewPortStack;
    static List<D3DBaseTexture*> cm_listTextureList;
    static List<TextureInfo*> cm_listTextureInfo;
    static D3DBaseTexture* cm_pCurrentProcessingTexture;
    static TextureInfo* cm_pCurrentProcessingTextureInfo;
    static int cm_nCurrentProcessingTextureIndex;
    static int cm_dwCurrentTransformState;
    static int cm_eStencilFailState;
    static int cm_eStencilZFailState;
    static int cm_eStencilPassState;
    static int cm_dwClearStencil;
    static D3DCOLOR cm_pfClearColor;
    static bool cm_bEnabledVertexProgram;
    static int cm_bProgramLoaded;
    static D3DTexture* cm_FrameBufTargetTexture;

    static void RenderOverlayConvolutionPyramid(D3DTexture* pTexture);
    static void RenderAccumulationBlur(D3DTexture* pFrame, D3DTexture* pAccumulation);

    static void RestoreVertexPrograms();
    static int InitializeVertexShaders();
    static int InitializePixelShaders(D3DDevice* pDevice);
    static void EnableLight(unsigned long nLight);

    static void SetLightModel(const float* pfColor);

    static void SetColorv(const float* pColor);
    static DWORD CreateClientStateVertexShader();

    static DWORD GetVertexShader(int bSeparateStreams);
    static unsigned int GetCurrentTID();
    static void SetForceDistortionTexture(CAurTexture* pTexture);
    static void ReleaseFrameTexture();
    static void SetFrameBufferMode(int nMode);
    static void SetShadowLightPosition(const Vector& vPosition);

    static void CreateTextureImageRaw(int nTarget, int nLevel, int nComponents, int nWidth, int nHeight, int nBorder,
                           int nFormat, void* pImage);

    static void CreateTextureImageRaw3D(int nTarget, int nLevel, int nComponents, int nWidth, int nHeight,
                                        int nDepth, int nBorder, int nFormat, void* pImage);

    static void CreateTexSubImage(int nTarget, int nLevel, int nWidth, int nHeight, int nFormat,
                              void* pImage);

    static void CreateCompressedTexImage(int nTarget, int bMipMaps, int nLevel, int nFormat, int nWidth,
                                     int nHeight, int nBorder, int nSize, void* pData);

    static void CreateMipMaps(int nTarget, int nComponents, int nWidth, int nHeight, int nFormat,
                               void* pImage);

    static void ClearStencilValue(int nStencil);

    static void EnableColorMaterial();
    static void DisableColorMaterial();
    static void SetColorMaterial(int nFace, int nMode);
    static void SetMaterialv(int nFace, int nMaterial, const float* pfParams);

    static void SetLightProperties(unsigned long nLight, int nParameter, const float* pfParams);

    static void DisableLight(unsigned long nLight);

    static void SetFogMode(int nFogMode);
    static void SetDepthFunc(int nFunc);
};

extern bool g_bColorMaterial;
extern int g_nColorMaterialMode;
extern unsigned short g_nClientState;
extern int g_bCustomVertexShader;
extern float g_fBrightness;
extern float aquadraticterm;
extern bool g_bFrameTextureReleased;
extern int g_bFrameBufferModeChanged;
extern int g_bFrameBufferChanged;
extern D3DXVECTOR4 g_vShadowLightClip;
extern D3DXVECTOR4 g_vShadowLightView;
extern DWORD g_hGrassVertexShader;

int GetPrimitiveCount(int nPrimitive, int nVertices);

class LocalDXBox
{
public:
    LocalDXBox(D3DDevice* pDevice);
    ~LocalDXBox()
    {
        m_pVertexBuffer->Release();
    }
    void Render(D3DDevice* pDevice);
    D3DVertexBuffer* m_pVertexBuffer;
};
class DXCircle
{
public:
    DXCircle(D3DDevice* pDevice);
    ~DXCircle();
    void Render(D3DDevice* pDevice);
    D3DVertexBuffer* m_pVertexBuffer;
};

enum DXPixelShader
{
    PIXEL_SHADER_BLEND = 0,
    PIXEL_SHADER_TEXTURE_MODULATE = 1,
    PIXEL_SHADER_NORMAL_MAP_MODULATE = 2,
    PIXEL_SHADER_BUMP_DIFFUSE = 3,
    PIXEL_SHADER_BUMP_SPECULAR_POWER = 4,
    PIXEL_SHADER_BUMP_SPECULAR = 5,
    PIXEL_SHADER_BUMP_SELF_SHADOW = 6,
    PIXEL_SHADER_NORMAL_MAP_LIGHT = 7,
    PIXEL_SHADER_BUMP_ENVIRONMENT = 8,
    PIXEL_SHADER_THREE_TEXTURE_ADD = 9,
    PIXEL_SHADER_FOUR_TEXTURE_ADD = 10,
    PIXEL_SHADER_TEXTURE = 11,
    PIXEL_SHADER_FOUR_TEXTURE_WEIGHTED = 12,
    PIXEL_SHADER_DEPTH_SPRITE = 13,
    PIXEL_SHADER_DESAT_BUMPMAP = 14,
    PIXEL_SHADER_DESAT_BUMPY_SHINY = 15,
    PIXEL_SHADER_DESAT = 16,
    PIXEL_SHADER_DESAT_EMLM = 17,
    PIXEL_SHADER_DESAT_EM = 18,
    PIXEL_SHADER_FGLOW_BUMPY_SHINY = 19,
    PIXEL_SHADER_DESAT_NOISE_SUB = 20,
    PIXEL_SHADER_DESAT_NOISE_ADD = 21,
    PIXEL_SHADER_DESAT_NOISE_ADD_EM = 22,
    PIXEL_SHADER_DESAT_NOISE_ADD_EMLM = 23,
    PIXEL_SHADER_DESAT_NOISE_ADD_LM = 24,
    PIXEL_SHADER_DESAT_NOISE_SUB_EM = 25,
    PIXEL_SHADER_DESAT_NOISE_SUB_EMLM = 26,
    PIXEL_SHADER_DESAT_NOISE_SUB_LM = 27,
    PIXEL_SHADER_DESAT_NOISE_MOD = 28,
    PIXEL_SHADER_DESAT_NOISE_MOD_EM = 29,
    PIXEL_SHADER_DESAT_NOISE_MOD_EMLM = 30,
    PIXEL_SHADER_DESAT_NOISE_MOD_LM = 31,
    PIXEL_SHADER_FGLOW_BUMPMAP = 32,
    PIXEL_SHADER_DEPENDENT_LOOKUP = 33,
    PIXEL_SHADER_DISTORTION_DEPTH_TEST = 34,
    PIXEL_SHADER_ENVIRONMENT = 35,
    PIXEL_SHADER_ENVIRONMENT_LIGHT_MAP = 36,
    PIXEL_SHADER_FGLOW_EM = 37,
    PIXEL_SHADER_FGLOW_EMLM = 38,
    PIXEL_SHADER_NOISE_EMLM_ADD = 39,
    PIXEL_SHADER_FGLOW = 40,
    PIXEL_SHADER_NOISE_EMLM_SUBTRACT = 41,
    PIXEL_SHADER_ADD = 42,
    PIXEL_SHADER_AVERAGE = 43,
    PIXEL_SHADER_FOG = 44,
    PIXEL_SHADER_DISTORTION = 45,
    PIXEL_SHADER_NOISE_LM_MODULATE = 46,
    PIXEL_SHADER_DISTORTION_DEPTH_TEST_BIAS = 47,
    PIXEL_SHADER_HOLO = 48,
    PIXEL_SHADER_HOLO_DESAT = 49,
    PIXEL_SHADER_ILLUM = 50,
    PIXEL_SHADER_ILLUM_DESAT_NOISE = 51,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_ADD = 52,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_MOD = 53,
    PIXEL_SHADER_ILLUM_DESAT_EMLM = 54,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_SUB = 55,
    PIXEL_SHADER_ILLUM_ENV = 56,
    PIXEL_SHADER_ILLUM_NOISE_ADD = 57,
    PIXEL_SHADER_ILLUM_NOISE_LM_MODULATE = 58,
    PIXEL_SHADER_ILLUM_NOISE_EM_MODULATE = 59,
    PIXEL_SHADER_ILLUM_NOISE_EM_ADD = 60,
    PIXEL_SHADER_ILLUM_NOISE_EMLM_SUBTRACT = 61,
    PIXEL_SHADER_ILLUM_NOISE_LM_SUBTRACT = 62,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_SUB_EM = 63,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_ADD_EM = 64,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_ADD_LM = 65,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_SUB_LM = 66,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_MOD_EM = 67,
    PIXEL_SHADER_ILLUM_DESAT_NOISE_MOD_LM = 68,
    PIXEL_SHADER_LIGHT_MAP = 69,
    PIXEL_SHADER_LIGHT_MAP_ONLY = 70,
    PIXEL_SHADER_TEXTURE_COLOR_FOG = 71,
    PIXEL_SHADER_LIGHT_MAP_ADD = 72,
    PIXEL_SHADER_NOISE_SUBTRACT = 73,
    PIXEL_SHADER_NOISE_LM_SUBTRACT = 74,
    PIXEL_SHADER_NOISE_EM_SUBTRACT = 75,
    PIXEL_SHADER_ENVIRONMENT_SUBTRACT = 76,
    PIXEL_SHADER_NOISE_EM_MODULATE = 77,
    PIXEL_SHADER_NOISE_MODULATE = 78,
    PIXEL_SHADER_TEXTURE_MODULATE_ALPHA = 79,
    PIXEL_SHADER_NOISE_ADD = 80,
    PIXEL_SHADER_NOISE_LM_ADD = 81,
    PIXEL_SHADER_NOISE_EM_ADD = 82,
    PIXEL_SHADER_COLOR_LOOKUP_ALPHA = 83,
    PIXEL_SHADER_COLOR_LOOKUP = 84,
    PIXEL_SHADER_BUMP_LIGHT_MAP = 85,
    PIXEL_SHADER_COLOR_MATRIX = 86,
    PIXEL_SHADER_WHITE = 87,
    NUM_PIXEL_SHADERS = 88
};
extern unsigned long g_ahPixelShader[];
extern bool g_bRendererShutDown;
extern int g_nGraphicsBackUpDepth;
extern List<D3DLIGHT8> g_lstLightBackUp;
extern List<unsigned long> g_lstVisibilityTests;
extern int g_nStreamBufferIndex;
extern __int64 g_nRenderStartTime;
extern List<unsigned long> g_lstLights;
extern int g_bInitializeLights;
extern float g_fFrameBufferTime;

extern int visualizeregular;
extern int dooldflares;
extern Vector distortionadd;
extern List<char*> g_lstShaderSources;
extern List<char*> g_lstShaderBuffers;
extern LPDIRECT3D8 g_pD3D;

#define AUR_ENABLE_SPECIAL 0x7fffffff

extern int g_nTexturingDisabled;
extern int g_nCurrentBlendSource;
extern int g_nCurrentBlendDestination;

inline void GLRender::Enable(Aurora::AuroraEnableEnums nCap)  // Xbox 0x00011520
{
    unsigned long nState = enableTranslationTable[nCap];
    if (nState == AUR_ENABLE_SPECIAL)
    {
        if (nCap == Aurora::ENABLE_VERTEX_PROGRAM)
        {
            cm_bEnabledVertexProgram = true;
        }
        else if (nCap == Aurora::ENABLE_TEXTURE_2D)
        {
            g_nTexturingDisabled = 0;
            for (int i = 0; i < 4; i++)
            {
                g_pD3DDevice->SetTexture(i, cm_pCurrentTexture[i]);
                SetCurrentStageTID(i, 0);
            }
        }
        else if (nCap == Aurora::ENABLE_CULL_FACE)
        {
            g_pD3DDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
        }
    }
    else
    {
        g_pD3DDevice->SetRenderState((D3DRENDERSTATETYPE)nState, TRUE);
    }
}

inline void GLRender::Disable(Aurora::AuroraEnableEnums nCap)  // Xbox 0x00296D20
{
    unsigned long nState = enableTranslationTable[nCap];
    if (nState == AUR_ENABLE_SPECIAL)
    {
        if (nCap == Aurora::ENABLE_VERTEX_PROGRAM)
        {
            cm_bEnabledVertexProgram = false;
        }
        else if (nCap == Aurora::ENABLE_TEXTURE_2D)
        {
            g_pD3DDevice->SetTexture(cm_uiCurrentStage, NULL);
            SetCurrentStageTID(cm_uiCurrentStage, 0);
            cm_pCurrentTexture[cm_uiCurrentStage] = NULL;
        }
        else if (nCap == Aurora::ENABLE_CULL_FACE)
        {
            g_pD3DDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
        }
    }
    else
    {
        g_pD3DDevice->SetRenderState((D3DRENDERSTATETYPE)nState, FALSE);
    }
}

inline void GLRender::SetCurrentTID(unsigned int nTID)
{
    cm_nGLCurrentTID[cm_uiCurrentStage] = nTID;
}

inline void GLRender::SetBlendFunc(Aurora::AuroraBlendModes nSource, Aurora::AuroraBlendModes nDestination)  // Xbox 0x00011890
{
    if (nSource != g_nCurrentBlendSource || nDestination != g_nCurrentBlendDestination)
    {
        g_nCurrentBlendSource = nSource;
        g_nCurrentBlendDestination = nDestination;
        g_pD3DDevice->SetRenderState(D3DRS_SRCBLEND, blendTranslationTable[nSource]);
        g_pD3DDevice->SetRenderState(D3DRS_DESTBLEND, blendTranslationTable[nDestination]);
    }
}

extern int enablecolor;

inline void GLRender::SetAlphaFunc(int nFunc, float fReference)  // Xbox 0x002C3270
{
    unsigned long nReference = (unsigned long)(fReference * 255.0f);
    g_pD3DDevice->SetRenderState(D3DRS_ALPHAFUNC, cmpTranslationTable[nFunc]);
    g_pD3DDevice->SetRenderState(D3DRS_ALPHAREF, nReference);
}

inline void GLRender::SetStencilMask(unsigned int nMask)
{
    g_pD3DDevice->SetRenderState(D3DRS_STENCILWRITEMASK, nMask);
}

inline void GLRender::SetStencilFunc(int nFunc, int nReference, unsigned int nMask)  // Xbox 0x0029C270
{
    g_pD3DDevice->SetRenderState(D3DRS_STENCILFUNC, cmpTranslationTable[nFunc]);
    g_pD3DDevice->SetRenderState(D3DRS_STENCILREF, nReference);
    g_pD3DDevice->SetRenderState(D3DRS_STENCILMASK, nMask);
}

inline void AurSetVertexProgramParameter4f(unsigned int nIndex, float x, float y, float z, float w)  // Xbox 0x0029C220
{
    float fParameter[4];
    fParameter[0] = x;
    fParameter[1] = y;
    fParameter[2] = z;
    fParameter[3] = w;
    g_pD3DDevice->SetVertexShaderConstantFast(nIndex, fParameter, 1);
}

// Xbox 0x0029C2C0
inline void AurSetPixelShaderConstant(unsigned int nIndex, const void* pData, unsigned int nCount)
{
    g_pD3DDevice->SetPixelShaderConstant(nIndex, pData, nCount);
}

inline void GLRender::SetColorMask(unsigned char bRed, unsigned char bGreen, unsigned char bBlue,
                                   unsigned char bAlpha)
{
    if (!enablecolor)
    {
        g_pD3DDevice->SetRenderState(D3DRS_COLORWRITEENABLE,
                                     (bRed ? D3DCOLORWRITEENABLE_RED : 0) |
                                     (bGreen ? D3DCOLORWRITEENABLE_GREEN : 0) |
                                     (bBlue ? D3DCOLORWRITEENABLE_BLUE : 0) |
                                     (bAlpha ? D3DCOLORWRITEENABLE_ALPHA : 0));
    }
}

inline void GLRender::SetFogf(Aurora::AuroraEnableEnums nMode, float fValue)  // Xbox 0x002C2C50
{
    fValue = 0.0f - fValue;
    g_pD3DDevice->SetRenderState((D3DRENDERSTATETYPE)enableTranslationTable[nMode], *(unsigned long*)&fValue);
}

inline void GLRender::SetFogfv(Aurora::AuroraEnableEnums nMode, Vector& vValue)  // Xbox 0x002C2F10
{
    g_pD3DDevice->SetRenderState((D3DRENDERSTATETYPE)enableTranslationTable[nMode],
                                 D3DCOLOR_ARGB(0, (int)(vValue.m_fX * 255.0f), (int)(vValue.m_fY * 255.0f),
                                               (int)(vValue.m_fZ * 255.0f)));
}

inline void GLRender::SetLightModel(const float* pfColor)  // Xbox 0x002C31C0
{
    g_pD3DDevice->SetRenderState(D3DRS_AMBIENT,
                                 D3DCOLOR_ARGB((int)(pfColor[3] * 255.0f), (int)(pfColor[0] * 255.0f),
                                               (int)(pfColor[1] * 255.0f), (int)(pfColor[2] * 255.0f)));
}


extern D3DMATERIAL8 g_Material;
extern int g_bMaterialDirty;
extern bool g_bColorMaterial;
extern int g_nColorMaterialMode;

inline void GLRender::ClearStencilValue(int nStencil)
{
    cm_dwClearStencil = nStencil;
}

inline void GLRender::EnableColorMaterial()
{
    g_bColorMaterial = true;
}

inline void GLRender::DisableColorMaterial()
{
    g_bColorMaterial = false;
}

inline void GLRender::SetColorMaterial(int nFace, int nMode)
{
    g_nColorMaterialMode = nMode;
}

inline void GLRender::SetMaterialv(int nFace, int nMaterial, const float* pfParams)
{
    g_bMaterialDirty = 1;
    switch (nMaterial)
    {
    case MATERIAL_AMBIENT:
        g_Material.Ambient.r = pfParams[0];
        g_Material.Ambient.g = pfParams[1];
        g_Material.Ambient.b = pfParams[2];
        g_Material.Ambient.a = pfParams[3];
        break;
    case MATERIAL_DIFFUSE:
        g_Material.Diffuse.r = pfParams[0];
        g_Material.Diffuse.g = pfParams[1];
        g_Material.Diffuse.b = pfParams[2];
        g_Material.Diffuse.a = pfParams[3];
        break;
    case MATERIAL_EMISSION:
        g_Material.Emissive.r = pfParams[0];
        g_Material.Emissive.g = pfParams[1];
        g_Material.Emissive.b = pfParams[2];
        g_Material.Emissive.a = pfParams[3];
        break;
    }
}

inline void GLRender::SetLightProperties(unsigned long nLight, int nParameter, const float* pfParams)  // Xbox 0x003295F0
{
    D3DLIGHT8 light;
    if (!g_lstLights.Contains(nLight))
    {
        g_lstLights.Add(nLight);
        memset(&light, 0, sizeof(light));
        light.Type = D3DLIGHT_POINT;
        light.Range = 100000.0f;
        light.Attenuation0 = 1.0f;
        light.Direction = D3DXVECTOR3(0.0f, 0.0f, 0.0f);
        D3DXCOLOR color;
        if (nLight == 0)
        {
            color.a = 1.0f;
            color.r = 1.0f;
            color.g = 1.0f;
            color.b = 1.0f;
        }
        else
        {
            color.a = 1.0f;
            color.r = 0.0f;
            color.g = 0.0f;
            color.b = 0.0f;
        }
        light.Diffuse = color;
        light.Ambient = D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f);
        g_pD3DDevice->SetLight(nLight, &light);
    }
    else
    {
        g_pD3DDevice->GetLight(nLight, &light);
    }
    switch (nParameter)
    {
    case LIGHT_AMBIENT:
        light.Ambient = D3DXCOLOR(pfParams[0], pfParams[1], pfParams[2], pfParams[3]);
        break;
    case LIGHT_DIFFUSE:
        light.Diffuse = D3DXCOLOR(pfParams[0], pfParams[1], pfParams[2], pfParams[3]);
        break;
    case LIGHT_SPECULAR:
        light.Specular = D3DXCOLOR(pfParams[0], pfParams[1], pfParams[2], pfParams[3]);
        break;
    case LIGHT_POSITION:
        light.Position = D3DXVECTOR3(pfParams[0], pfParams[1], pfParams[2]);
        break;
    case LIGHT_QUADRATIC_ATTENUATION:
        light.Attenuation2 = *pfParams;
        break;
    }
    g_pD3DDevice->SetLight(nLight, &light);
}

inline void GLRender::DisableLight(unsigned long nLight)
{
    g_pD3DDevice->LightEnable(nLight, FALSE);
}

inline void GLRender::SetFogMode(int nFogMode)
{
    g_pD3DDevice->SetRenderState(D3DRS_FOGENABLE, TRUE);
    g_pD3DDevice->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
}

inline void GLRender::SetDepthFunc(int nFunc)
{
    g_pD3DDevice->SetRenderState(D3DRS_ZFUNC, cmpTranslationTable[nFunc]);
}

inline void SetMaterialParameter(int nFace, int nMaterial, float* pfParams)
{
    GLRender::SetMaterialv(nFace, nMaterial, pfParams);
}

inline int AurGetAvailableStencilBits()
{
    return 8;
}

inline int AurGetStencilClearValue()
{
    return (1 << (AurGetAvailableStencilBits() - 1)) - 1;
}

inline bool AurNV2xLevelShadersAvailable()
{
    return true;
}

inline int AurSoftShadowsAvailable()
{
    return 0;
}

inline int AurATISoftShadowsAvailable()
{
    return 0;
}

inline int AurBumpMapAvailable()
{
    return 1;
}

inline unsigned char AurBumpMapCardValidate()
{
    return 1;
}

inline unsigned char AurNonRadeon8500Validate()
{
    return 1;
}

inline int AurBumpyShinyAvailable()
{
    return 1;
}

inline bool AurNV1xLevelShadersAvailable()
{
    return true;
}

inline int AurFrameBufferModificationsAvailable()
{
    return 1;
}

inline int AurATIFrameBufferModificationsAvailable()
{
    return 0;
}

inline int AurATIFragmentShaderAvailable()
{
    return 0;
}

inline void GLRender::Clear(unsigned long nFlags)
{
    g_pD3DDevice->Clear(0, NULL,
                        ((nFlags & 1) ? D3DCLEAR_TARGET : 0) |
                        ((nFlags & 2) ? D3DCLEAR_ZBUFFER | D3DCLEAR_STENCIL : 0) |
                        ((nFlags & 4) ? D3DCLEAR_STENCIL : 0),
                        cm_pfClearColor, 1.0f, cm_dwClearStencil);
}

extern int g_nScreenWidth;
extern int g_nScreenHeight;
extern float g_fViewPortScaleX;
extern float g_fViewPortScaleY;

inline void GLRender::SetViewPort(int nX, int nY, int nWidth, int nHeight)  // Xbox 0x00307710
{
    if (g_pD3DDevice)
    {
        D3DVIEWPORT8 viewport;
        memset(&viewport, 0, sizeof(viewport));
        viewport.MinZ = 0.0f;
        viewport.MaxZ = 1.0f;
        if (nY + nHeight > g_nScreenHeight)
        {
            g_fViewPortScaleY = (float)nHeight / (float)(g_nScreenHeight - nY);
        }
        else
        {
            g_fViewPortScaleY = 1.0f;
        }
        if (nX + nWidth > g_nScreenWidth)
        {
            g_fViewPortScaleX = (float)nWidth / (float)(g_nScreenWidth - nX);
        }
        else
        {
            g_fViewPortScaleX = 1.0f;
        }
        int nOffsetX = 0;
        int nOffsetY = 0;
        if (nX != 0 || nY != 0)
        {
            nOffsetY = cm_listViewPortStack[cm_listViewPortStack.m_nCount - 1].Y;
            nOffsetX = cm_listViewPortStack[cm_listViewPortStack.m_nCount - 1].X;
        }
        int nVisibleHeight;
        if (nOffsetY + nY + nHeight > g_nScreenHeight)
        {
            nVisibleHeight = g_nScreenHeight - nOffsetY - nY;
        }
        else
        {
            nVisibleHeight = nHeight;
        }
        int nVisibleWidth;
        if (nOffsetX + nX + nWidth > g_nScreenWidth)
        {
            nVisibleWidth = g_nScreenWidth - nOffsetX - nX;
        }
        else
        {
            nVisibleWidth = nWidth;
        }
        viewport.X = nOffsetX + nX;
        viewport.Y = g_nScreenHeight - nVisibleHeight - nOffsetY - nY;
        viewport.Width = nVisibleWidth;
        viewport.Height = nVisibleHeight;
        if (nX == 0 && nY == 0)
        {

            cm_listViewPortStack.SetSize(nX);
            cm_listViewPortStack.Add(viewport);
        }
        else
        {
            cm_listViewPortStack.Add(viewport);
        }
        g_pD3DDevice->SetViewport(&viewport);
    }
}

inline void GLRender::GetViewPort(int* pViewport)
{
    D3DVIEWPORT8 viewport;
    g_pD3DDevice->GetViewport(&viewport);
    int nHeight = viewport.Height;
    int nY = (&g_nScreenWidth)[1] - viewport.Y - nHeight;
    pViewport[0] = viewport.X;
    pViewport[1] = nY;
    pViewport[2] = viewport.Width;
    pViewport[3] = nHeight;
}

inline void GLRender::LoadMatrixIdentity()  // Xbox 0x000117D0
{
    switch (cm_dwCurrentTransformState)
    {
    case 2:
        cm_pWorldStack->LoadIdentity();
        break;
    case 1:
        cm_pViewStack->LoadIdentity();
        if (g_fViewPortScaleX != 1.0f || g_fViewPortScaleY != 1.0f)
        {
            D3DXMATRIX mScale;
            D3DXMatrixScaling(&mScale, g_fViewPortScaleX, g_fViewPortScaleY, 1.0f);
            cm_pViewStack->MultMatrixLocal(&mScale);
        }
        break;
    case 3:
        cm_pTextureStack->LoadIdentity();
        break;
    case 0:
        cm_pProjectionStack->LoadIdentity();
        break;
    }
}

inline void GLRender::LoadViewIdentity()  // Xbox 0x00011DF0
{
    cm_dwCurrentTransformState = 1;
    LoadMatrixIdentity();
    cm_dwCurrentTransformState = 1;
    g_pD3DDevice->SetTransform(D3DTS_VIEW, cm_pViewStack->GetTop());
    cm_dwCurrentTransformState = 2;
}

inline int AurCubeMapAvailable()
{
    return 1;
}

extern int g_bHighResolutionTimer;
extern int g_bTimerScaled;
extern float g_fTimerScale;
inline __int64 AurGetHighResolutionTime()  // Xbox 0x000118F0
{
    if (g_bHighResolutionTimer == 1)
    {
        LARGE_INTEGER nCounter;
        QueryPerformanceCounter(&nCounter);
        if (g_bTimerScaled == 1)
        {
            return (__int64)((double)g_fTimerScale * nCounter.QuadPart);
        }
        return (__int64)((double)g_fTimerScale * nCounter.QuadPart);
    }
    return (unsigned __int64)GetTickCount() * 1000;
}

inline void GLRender::SetClearColor(float fRed, float fGreen, float fBlue, float fAlpha)  // Xbox 0x000114B0
{
    cm_pfClearColor = D3DCOLOR_ARGB((int)(fAlpha * 255.0f), (int)(fRed * 255.0f), (int)(fGreen * 255.0f),
                                    (int)(fBlue * 255.0f));
}

inline void GLRender::ApplyMatrix(int nMode)
{
    cm_dwCurrentTransformState = nMode;
    switch (nMode)
    {
    case 1:
        g_pD3DDevice->SetTransform(D3DTS_VIEW, cm_pViewStack->GetTop());
        break;
    case 2:
        g_pD3DDevice->SetTransform(D3DTS_WORLD, cm_pWorldStack->GetTop());
        break;
    case 3:
        if (cm_pCurrentTexture[0])
        {
            g_pD3DDevice->SetTransform(D3DTS_TEXTURE0, cm_pTextureStack->GetTop());
        }
        if (cm_pCurrentTexture[1])
        {
            g_pD3DDevice->SetTransform(D3DTS_TEXTURE1, cm_pTextureStack->GetTop());
        }
        if (cm_pCurrentTexture[2])
        {
            g_pD3DDevice->SetTransform(D3DTS_TEXTURE2, cm_pTextureStack->GetTop());
        }
        if (cm_pCurrentTexture[3])
        {
            g_pD3DDevice->SetTransform(D3DTS_TEXTURE3, cm_pTextureStack->GetTop());
        }
        break;
    }
}

inline void GLRender::BeginImmediatePrimitive(Aurora::AuroraPrimitiveTypes nType)  // Xbox 0x002DA850
{
    int nMode = cm_dwCurrentTransformState;
    ApplyMatrix(1);
    ApplyMatrix(2);
    SetMatrixMode(nMode);
    g_pD3DDevice->Begin((D3DPRIMITIVETYPE)primTypeTranslationTable[nType]);
}

inline void GLRender::SetLightmapTexCoordToStage0(unsigned int nStride, int nFlags,
                                                  unsigned long nPool, int nVertexCount,
                                                  MdlNodeTriMesh* pMesh, unsigned long nOffset)
{
}

inline void GLRender::SetDecalTexCoordToStage0(unsigned int nStride, int nFlags,
                                               unsigned long nPool, int nVertexCount,
                                               MdlNodeTriMesh* pMesh, unsigned long nOffset)
{
}

inline void GLRender::SetTextureCoordGenerationState(
    Aurora::AuroraTexCoordMappingModes nMode)
{

    if (nMode == Aurora::TEXCOORD_MAPPING_REFLECTION)
    {
        g_pD3DDevice->SetTextureStageState(cm_uiCurrentStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT3);
        g_pD3DDevice->SetTextureStageState(cm_uiCurrentStage, D3DTSS_TEXCOORDINDEX,
            cm_uiCurrentStage | D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR);
        Enable(ENABLE_TEXTURE_GEN_S);
        Enable(ENABLE_TEXTURE_GEN_T);
        Enable(ENABLE_TEXTURE_GEN_R);
    }
    else if (nMode == Aurora::TEXCOORD_MAPPING_SPHERE)
    {
        g_pD3DDevice->SetTextureStageState(cm_uiCurrentStage, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
        g_pD3DDevice->SetTextureStageState(cm_uiCurrentStage, D3DTSS_TEXCOORDINDEX,
            cm_uiCurrentStage | D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR);
        Enable(ENABLE_TEXTURE_GEN_S);
        Enable(ENABLE_TEXTURE_GEN_T);
    }
}

inline void GLRender::SetPixelShaderAmbientColor(Vector& vColor, float fAlpha)  // Xbox 0x002CFA10
{
    float fW = fAlpha;
    g_pD3DDevice->SetPixelShaderConstant(0, Homogenize(vColor, fW), 1);
}

inline void GLRender::SetBumpLightColor(Vector& vColor)  // Xbox 0x002CFA40
{
    g_pD3DDevice->SetPixelShaderConstant(1, Homogenize(vColor, 1.0f), 1);
}

inline void GLRender::SetVertexBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool,
                                      int nUsage)
{
    RestoreVertexBuffer(nPool);
    g_pD3DDevice->SetStreamSource(0, (D3DVertexBuffer*)GetPool(nPool), nStride);
}

inline void GLRender::SetNormalBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nUsage)
{
    RestoreVertexBuffer(nPool);
    g_pD3DDevice->SetStreamSource(1, (D3DVertexBuffer*)GetPool(nPool), nStride);
}

inline void GLRender::SetColorBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool,
                                     int nUsage)
{
    RestoreVertexBuffer(nPool);
    g_pD3DDevice->SetStreamSource(2, (D3DVertexBuffer*)GetPool(nPool), nStride);
}

inline void GLRender::SetTexCoordBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool,
                                        int nUsage)
{
    RestoreVertexBuffer(nPool);
    g_pD3DDevice->SetStreamSource(cm_uiCurrentStage + 3, (D3DVertexBuffer*)GetPool(nPool), nStride);
}

#define GLRender_Enable GLRender::Enable
#define GLRender_Disable GLRender::Disable
#define GLRender_IsEnabled GLRender::IsEnabled

#define GLRender_SetBlendFunc(nSource, nDestination)     GLRender::SetBlendFunc((Aurora::AuroraBlendModes)(nSource), (Aurora::AuroraBlendModes)(nDestination))
#define GLRender_EnableClientState GLRender::EnableClientState
#define GLRender_DisableClientState GLRender::DisableClientState
#define GLRender_PushCurrentMatrix GLRender::PushCurrentMatrix
#define GLRender_PopCurrentMatrix GLRender::PopCurrentMatrix
#define GLRender_EnablePixelShaders GLRender::EnablePixelShaders
#define GLRender_SetPixelShaderAmbientColor GLRender::SetPixelShaderAmbientColor
#define GLRender_SetBumpLightColor(vColor, fAlpha) GLRender::SetBumpLightColor(vColor)
#define GLRender_SetDepthMask(bWrite) D3DDevice_SetRenderState(D3DRS_ZWRITEENABLE, bWrite)
#define GLRender_SetFrontFace GLRender::SetFrontFace

#define GLRender_QueryIntegerv(nName, pnValue) g_pD3DDevice->GetRenderState((D3DRENDERSTATETYPE)(nName), (DWORD*)(pnValue))
#define GLRender_BeginImmediatePrimitive GLRender::BeginImmediatePrimitive
#define GLRender_EndImmediatePrimitive GLRender::EndImmediatePrimitive

#define GLRender_SetMatrixMode(nMode) GLRender::SetMatrixMode(nMode)
#define GLRender_LoadMatrixIdentity() GLRender::LoadMatrixIdentity()
#define GLRender_SetPolygonRenderMode(nFace, nFill) GLRender::SetPolygonRenderMode(nFace, nFill)
#define GLRender_GetViewPort(pViewport) GLRender::GetViewPort(pViewport)
#define GLRender_SetPerspectiveTransform GLRender::SetPerspectiveTransform
#define GLRender_SetOrthoTransform GLRender::SetOrthoTransform
#define GLRender_SetViewPort GLRender::SetViewPort

#define GLRender_DeleteTextures GLRender::DeleteTextures
#define GLRender_GenTextures GLRender::GenTextures
#define GLRender_SetClearColor GLRender::SetClearColor
#define GLRender_Rotate GLRender::Rotate

#define GLRender_SetFogf GLRender::SetFogf

#define GLRender_SetColor4f GLRender::SetColor4f
#define GLRender_SetAlphaFunc GLRender::SetAlphaFunc
#define GLRender_SetStencilOp GLRender::SetStencilOp
#define GLRender_SetStencilMask GLRender::SetStencilMask
#define GLRender_SetStencilFunc GLRender::SetStencilFunc
#define GLRender_SetColorMask GLRender::SetColorMask
#define GLRender_ClearStencilValue GLRender::ClearStencilValue
#define GLRender_Clear GLRender::Clear
#define GLRender_EnableColorMaterial GLRender::EnableColorMaterial
#define GLRender_DisableColorMaterial GLRender::DisableColorMaterial
#define GLRender_SetColorMaterial GLRender::SetColorMaterial
#define GLRender_SetMaterialv GLRender::SetMaterialv
#define GLRender_SetLightModel GLRender::SetLightModel
#define GLRender_PushAttrib GLRender::PushAttrib
#define GLRender_PopAttrib GLRender::PopAttrib
#define GLRender_SetLightProperties GLRender::SetLightProperties
#define GLRender_EnableLight GLRender::EnableLight
#define GLRender_DisableLight GLRender::DisableLight
#define GLRender_SetFogMode GLRender::SetFogMode
#define GLRender_SetFogfv GLRender::SetFogfv
#define GLRender_SetDepthFunc GLRender::SetDepthFunc
#define GLRender_SetColorv GLRender::SetColorv
#define GLRender_SetVertexProgramParameter4f AurSetVertexProgramParameter4f
#define GLRender_Translate GLRender::Translate
#define GLRender_MultMatrix GLRender::MultMatrix

#endif
