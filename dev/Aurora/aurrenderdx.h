#ifndef AURRENDERDX_H
#define AURRENDERDX_H

#include <d3d9.h>
#include <d3dx9.h>
#include "Lti\Dx9_State.h"
#include "../Math3D/math3d.h"
#include "aurlist.h"
#include "aurvertexprog.h"
#include "aurtypes.h"

namespace Aurora
{
enum AuroraBufferRequestType { POOL_VERTEX = 0, POOL_INDEX = 1 };

enum AuroraPrimitiveTypes
{
    PRIMITIVE_POINTS = 0,
    PRIMITIVE_LINES = 1,
    PRIMITIVE_LINE_STRIP = 2,
    PRIMITIVE_TRIANGLES = 3,
    PRIMITIVE_TRIANGLE_STRIP = 4,
    PRIMITIVE_TRIANGLE_FAN = 5,
    PRIMITIVE_QUADS = 6,
    PRIMITIVE_QUAD_STRIP = 7,
    PRIMITIVE_POLYGON = 8,
    PRIMITIVE_LINE_LOOP = 9
};

enum AuroraStreamMode
{
    STREAM_POSITION = 0,
    STREAM_TEXCOORD = 1,
    STREAM_COLOR = 2,
    STREAM_NORMAL = 3, STREAM_TEXCOORD1 = 4, STREAM_TEXCOORD2 = 5, STREAM_TEXCOORD3 = 6
};

enum AuroraEnableEnums
{
    ENABLE_BLEND = 0,
    ENABLE_ALPHA_TEST = 1,
    ENABLE_FOG = 2,
    ENABLE_CULL_FACE = 3,
    ENABLE_TEXTURE_2D = 4,
    ENABLE_LIGHTING = 5,
    ENABLE_TEXTURE_GEN_S = 6,
    ENABLE_TEXTURE_GEN_T = 7,
    ENABLE_TEXTURE_GEN_R = 8,
    ENABLE_VERTEX_PROGRAM = 9,
    ENABLE_STENCIL_TEST = 10,
    ENABLE_DEPTH_TEST = 11,
    ENABLE_TEXTURE_CUBE_MAP = 12,
    ENABLE_NORMALIZE = 13,
    FOG_START = 14,
    FOG_END = 15,
    FOG_DENSITY = 16,
    FOG_COLOR = 17
};

enum AuroraFogModes
{
    FOG_LINEAR = 0,
    FOG_EXP = 1,
    FOG_EXP2 = 2
};

enum AuroraTexParamTargets
{
    TEXPARAM_TARGET_2D = 0,
    TEXPARAM_TARGET_CUBE_MAP = 1
};

enum AuroraTexParamModes
{
    TEXPARAM_WRAP_S = 0,
    TEXPARAM_WRAP_T = 1,
    TEXPARAM_MIN_FILTER = 2,
    TEXPARAM_MAG_FILTER = 3,
    TEXPARAM_WRAP_R = 4
};

enum AuroraTexParamValues
{
    TEXPARAM_NONE = 0,
    TEXPARAM_CLAMP = 1,
    TEXPARAM_CLAMP_TO_EDGE = 2,
    TEXPARAM_REPEAT = 3,
    TEXPARAM_NEAREST = 4,
    TEXPARAM_LINEAR = 5,
    TEXPARAM_LINEAR_MIPMAP_LINEAR = 6,
    TEXPARAM_LINEAR_MIPMAP_NEAREST = 7,
    TEXPARAM_LINEAR_MIPMAP_NONE = 8
};

enum AuroraFillModes
{
    FILL_LINE = 1,
    FILL_SOLID = 2
};

enum AuroraTransStates
{
    TRANSFORM_PERSPECTIVE = 0,
    TRANSFORM_PROJECTION = 1,
    TRANSFORM_MODELVIEW = 2,
    TRANSFORM_TEXTURE = 3
};

enum AuroraTextureFormats;

enum AuroraCompressionQueries
{
    COMPRESSION_QUERY_COMPRESSED = 0,
    COMPRESSION_QUERY_IMAGE_SIZE = 1
};

enum AuroraTrackMatrixModeEnum
{
    TRACK_MATRIX_NONE = 0
};

enum AuroraTrackMatrixMultiplyEnum
{
    TRACK_MATRIX_IDENTITY = 0
};

enum AuroraClientStates
{
    CLIENT_STATE_TEXTURE_COORD = 0,
    CLIENT_STATE_NORMAL = 1,
    CLIENT_STATE_COLOR = 2,
    CLIENT_STATE_VERTEX = 3,
    CLIENT_STATE_SKIN_WEIGHT = 4,
    CLIENT_STATE_SKIN_INDEX = 5,
    CLIENT_STATE_BONE_INDEX = 6,
    CLIENT_STATE_LIGHT_VECTOR = 7,
    CLIENT_STATE_TANGENT_BASIS0 = 8,
    CLIENT_STATE_TANGENT_BASIS1 = 9,
    CLIENT_STATE_TANGENT_BASIS2 = 10,
    CLIENT_STATE_BUMP_FOG = 11
};

enum AuroraTexCoordMappingModes
{
    TEXCOORD_MAPPING_REFLECTION = 0,
    TEXCOORD_MAPPING_SPHERE = 1
};

enum AuroraCompareFuncs
{
    CMP_NEVER = 0,
    CMP_LESS = 1,
    CMP_EQUAL = 2,
    CMP_LEQUAL = 3,
    CMP_GREATER = 4,
    CMP_NOTEQUAL = 5,
    CMP_GEQUAL = 6,
    CMP_ALWAYS = 7
};

enum AuroraStencilOps
{
    STENCIL_KEEP = 0,
    STENCIL_ZERO = 1,
    STENCIL_REPLACE = 2,
    STENCIL_INCREMENT = 3,
    STENCIL_DECREMENT = 4,
    STENCIL_INVERT = 5
};

enum AuroraBlendModes
{
    BLEND_SRC_ALPHA = 0,
    BLEND_ONE_MINUS_SRC_ALPHA = 1,
    BLEND_ONE = 2,
    BLEND_ZERO = 3,
    BLEND_DST_COLOR = 5,
    BLEND_ONE_MINUS_DST_ALPHA = 6
};
}

//
#define PIXEL_SHADER_GRASS 14
#define PIXEL_SHADER_DISABLE                    0
#define PIXEL_SHADER_TINTED_DECAL               1
#define PIXEL_SHADER_PASS_V0                    2
#define PIXEL_SHADER_FOG                        3
#define PIXEL_SHADER_RIMLIGHT                   4
#define PIXEL_SHADER_FABRIC                     5
#define PIXEL_SHADER_FABRIC_LIGHT               6
#define PIXEL_SHADER_FABRIC_COLOR               7
#define PIXEL_SHADER_ENV                        8
#define PIXEL_SHADER_ENV_FOG                    9
#define PIXEL_SHADER_BUMPY_SHINY                10
#define PIXEL_SHADER_BUMPY_SHINY_UNLIT          11
#define PIXEL_SHADER_BUMPY_SHINY_OCEAN          12
#define PIXEL_SHADER_LIGHTMAP                   13
#define PIXEL_SHADER_LIGHTMAP_ONLY              15
#define PIXEL_SHADER_COLOR_ONLY                 16
#define PIXEL_SHADER_DECAL_COLOR                17
#define PIXEL_SHADER_DECAL_RIMLIGHT             18
#define PIXEL_SHADER_BUMPY_SHINY_ENABLE         19
#define PIXEL_SHADER_BLUR                       20
#define PIXEL_SHADER_OVERLAY_LM                 21
#define PIXEL_SHADER_OVERLAY_COLOR              22
#define PIXEL_SHADER_IRRADIANCE_SPHEREMAP       23
#define PIXEL_SHADER_IRRADIANCE_VERTEX_ALPHA    24
#define PIXEL_SHADER_IRRADIANCE_SPHEREMAP_LIGHT 25
#define PIXEL_SHADER_IRRADIANCE_SPHEREMAP_COLOR 26
#define PIXEL_SHADER_GLAZE_DECAL_RIMLIGHT       27
#define PIXEL_SHADER_GLAZE_ENABLE               28
#define PIXEL_SHADER_GLAZE_LIGHTMAP_DECAL       29
#define PIXEL_SHADER_GLAZE_COLOR_DECAL          30
#define PIXEL_SHADER_FRESNEL_LIGHT              31
#define PIXEL_SHADER_FRESNEL_COLOR              32
#define PIXEL_SHADER_NONE                       33
#define PIXEL_SHADER_DECAL_RIMLIGHT_TINT_MASK   34
#define PIXEL_SHADER_BUMPED_DECAL               35
#define PIXEL_SHADER_BUMPED_IRRADIANCE          36
#define PIXEL_SHADER_BUMPED_DECAL_ONLY          37
#define PIXEL_SHADER_FULL_SCREEN_SHADOW         38

extern int rendervolumesassolids;
extern int g_nScreenWidth;
extern int g_nScreenHeight;

struct BINK;
class CAurTexture;
class CBaseMaterial;
class ImmRender;
class ImmRenderVT;
class ImmRenderVTC;
class ImmRenderVT2;
class ImmRenderVT3;
class ImmRenderVT4;
class MaxFace;
class MdlNodeTriMesh;

struct TextureInfo
{
    TextureInfo()
    {
        m_nComponents = 0;
        m_nType = 0;
        m_nTarget = 0;
        m_bVolume = FALSE;
        m_nWrapS = Aurora::TEXPARAM_REPEAT;
        m_nWrapT = Aurora::TEXPARAM_REPEAT;
        m_nWrapR = Aurora::TEXPARAM_REPEAT;
        m_nMipFilter = Aurora::TEXPARAM_LINEAR;
        m_nMinFilter = Aurora::TEXPARAM_LINEAR;
        m_nMagFilter = Aurora::TEXPARAM_LINEAR;
    }

    int m_nComponents;
    int m_nType;
    int m_nTarget;
    BOOL m_bVolume;
    int m_nWrapS;
    int m_nWrapT;
    int m_nWrapR;
    int m_nMipFilter;
    int m_nMinFilter;
    int m_nMagFilter;
};

extern int doframebuffer;
extern bool bCareAboutLum;
extern int enablerimlighting;
extern DWORD nDepthBias;
extern DWORD nScaledDepthBias;
extern bool bInD3dScene;
extern bool g_bDxScreenshot;
extern const D3DRENDERSTATETYPE enableTranslationTable[];
extern const DWORD fillTranslationTable[];
extern const DWORD cmpTranslationTable[];
extern const DWORD cullTranslationTable[];
extern const DWORD stencilOpTranslationTable[];
extern const D3DSAMPLERSTATETYPE texParamTranslationTable[];
extern const DWORD texParamTargetTranslationTable[];
extern const DWORD fogModeTranslationTable[];
extern const DWORD blendTranslationTable[];
extern const DWORD transformTranslationTable[];
extern const DWORD facingTranslationTable[];
extern const int multmatrix;
extern const int usearbvertexprograms;
extern const int renderaabb;

class AuroraShaderObject
{
public:
    AuroraShaderObject();
    ~AuroraShaderObject();

    IDirect3DVertexDeclaration9* m_pDeclaration;
    IDirect3DVertexShader9* m_pVertexShader;
};

struct PixelShaderLoad
{
    const char* m_sFileName;
    const char* m_sFileName1x;
    IDirect3DPixelShader9** m_ppShader;
};

#define NUM_PIXEL_SHADER_FILES 56

//
#define POOL_FORMAT_COLOR           0x0001
#define POOL_FORMAT_NORMAL          0x0002
#define POOL_FORMAT_SPECULAR        0x0008
#define POOL_FORMAT_POSITION        0x0010
#define POOL_FORMAT_TEX1            0x1000
#define POOL_FORMAT_TEX2            0x2000
#define POOL_FORMAT_TEX3            0x4000
#define POOL_FORMAT_VC              0x0011
#define POOL_FORMAT_VT              0x1010
#define POOL_FORMAT_VTC             0x1011
#define POOL_FORMAT_VT2             0x3010
#define POOL_FORMAT_VT3             0x7010
#define POOL_FORMAT_VT4             0xF010

//
#define CLEAR_COLOR                 1
#define CLEAR_DEPTH_STENCIL         2
#define CLEAR_STENCIL               4
#define STENCIL_WRITE_MASK          255
#define SHADOW_STENCIL_MASK         15
#define PARAM_RIMLIGHT_COLOR        6
#define PARAM_RIMLIGHT_POSITION     7
#define PARAM_MATERIAL_ILLUMINATION 93
#define PARAM_MATERIAL_DIFFUSE      94
#define PARAM_MATERIAL_AMBIENT      95

namespace AurDirectX
{
class RequestPoolManager;

//
class LocalDXBox
{
public:
    LocalDXBox(IDirect3DDevice9* pDevice);
    ~LocalDXBox()
    {
        m_pVertexBuffer->Release();
    }
    void Render(IDirect3DDevice9* pDevice, const Vector& vColor, float fAlpha);

    IDirect3DVertexBuffer9* m_pVertexBuffer;
};

//
class LocalDXSphere
{
public:
    LocalDXSphere(IDirect3DDevice9* pDevice, unsigned long nColor);
    ~LocalDXSphere();
    void Render(IDirect3DDevice9* pDevice);

    IDirect3DVertexBuffer9* m_pVertexBuffer;
};
}

class D3DRender
{
    friend class AurDirectX::LocalDXBox;
    friend class AurDirectX::LocalDXSphere;
    friend class AurDirectX::RequestPoolManager;
    friend class CAurFont;
    friend class CAurGUIBitfieldInternal;
    friend class CAurGUIStringInternal;
    friend class CAurInternalDX;
    friend class CAurTriangleBin;
    friend class CCacheFontManager;
    friend class CExoMoviePlayer;
    friend class PartSkin;
    friend class PartTriMesh;
    friend class Scene;
    friend class VertexProgram;
    friend class VertexProgramManager;
    friend void AurGUIViewport(int nX, int nY, int nWidth, int nHeight);
    friend void AurRenderStrings();
    friend void AurSaveGameSnapshot(char* sFileName, int nSize, bool bSquare);
    friend void AurSwapBuffers();
    friend void CreateMovieResources(int nMovieWidth, int nMovieHeight);
    friend void DrawMovieFrame(int nLeft, BINK* hBink, int nTop, int nFrameWidth, int nFrameHeight);
    friend void RenderBumpedIrradiance(PartTriMesh* pPart);
    friend void RenderSkinnedVP(PartSkin* pPart);
public:
    enum { INVALID_POOL = 0xFFFFFFFF };
    //
    enum { MIN_QUAD_INDEX_COUNT = 0x4000 };
    //
    enum { MAX_QUAD_VERTICES = 60000 };

    static void SetFilmNoiseTexture(CAurTexture* pTexture);
    static void SetShockDistortionTexture(CAurTexture* pTexture);
    static void SetAccumulationMaskTexture(CAurTexture* pTexture);
    enum
    {
        FRAMEBUFFER_OVERBRIGHTEN = 1,
        FRAMEBUFFER_CONVOLUTION = 2,
        FRAMEBUFFER_NOISE = 4,
        FRAMEBUFFER_SATURATION = 8,
        FRAMEBUFFER_SPEED_BLUR = 16,
        FRAMEBUFFER_FORCE_DISTORTION = 32,
        FRAMEBUFFER_FLASH = 128,
        FRAMEBUFFER_DEPTH_OF_FIELD = 256
    };
    static void BeginFrameBufferModifications();
    static void FrameBufferModifications(unsigned long nFlags);
    static bool cm_bEnableFlash;
    static void RenderSaturationAdjustment(IDirect3DTexture9* pTexture);
    static void RenderAccumulationBlur(IDirect3DTexture9* pFrame, IDirect3DTexture9* pAccumulation);
    static void RenderDepthOfField(IDirect3DTexture9* pTexture, const float* pView, const float* pProjection);
    static void RenderOverlayOverbrighten(IDirect3DTexture9* pTexture);
    static void RenderOverlayConvolution(IDirect3DTexture9* pTexture);
    static void EndFrameBufferModifications();
    static void ResetAntiAliasingFrameBuffer(int nMode);
    static void SetFogMode(Aurora::AuroraFogModes nMode);
    static void SetFogModef(Aurora::AuroraEnableEnums nMode, float fValue);
    static void SetFogModev(Aurora::AuroraEnableEnums nMode, const Vector& vValue);
    static void SetTextureParameteri(Aurora::AuroraTexParamTargets nTarget,
                                     Aurora::AuroraTexParamModes nMode, int nValue);
    static void SetVertexBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount);
    static void SetNormalBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount);
    static void SetColorBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount);
    static void SetTexCoordBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount);
    static void SetMipMapLODBias(int nStage, float fBias);
    static void SetCurrentStageTID(unsigned int nStage, unsigned int nTID);
    static void SetActiveTexture(unsigned int nStage) { cm_uiCurrentStage = nStage; }
    static unsigned int GetCurrentTID();
    static void SetFrontFace(int nWinding);
    static void SetPolygonRenderMode(int nFace, Aurora::AuroraFillModes nFillMode);
    static void SetRenderState(D3DRENDERSTATETYPE eState, DWORD nValue)
    {
        Dx9State::SetRenderState(eState, nValue);
    }
    static void SetStencilMask(unsigned int nMask);
    static void SetDepthFunc(Aurora::AuroraCompareFuncs nFunc);
    static void SetDepthMask(BOOL bWrite);
    static void SetColorMask(unsigned char bRed, unsigned char bGreen, unsigned char bBlue, unsigned char bAlpha);
    static void SetStencilOp(Aurora::AuroraStencilOps nFail, Aurora::AuroraStencilOps nZFail, Aurora::AuroraStencilOps nPass);
    static void SetStencilFunc(Aurora::AuroraCompareFuncs nFunc, int nReference, unsigned int nMask);
    static void SetAlphaFunc(Aurora::AuroraCompareFuncs nFunc, float fReference);
    static void RenderObjectsVC(Aurora::AuroraPrimitiveTypes nType, unsigned long nPool, int nCount);
    static void DrawCylinder(float fRadius, const Vector& vStart, const Vector& vEnd, const Vector& vColor,
                             Aurora::AuroraFillModes nFillMode);
    static void SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1);
    static void SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3);
    static void BeginImmediatePrimitive(Aurora::AuroraPrimitiveTypes nType);
    static void EndImmediatePrimitive(unsigned long nFlags = 0xFFFFFFFF);
    static void BeginScene();
    static void EndScene(BOOL bPresent);
    static void* BeginSoftwareSkinning();
    static void EndSoftwareSkinning();
    static void SetMultiSampleType(D3DMULTISAMPLE_TYPE nType);
    static void RenderObjectsVTCQuad(unsigned long nPool, int nVertices);
    static void RenderObjectsVTCQuadUP(RenderVertexVTC* pVertices, int nVertices);
    static void ShutdownPool();
    static void SetD3DDevice(IDirect3DDevice9* pDevice);
    static void InitRenderSystem();
    static void ShutdownForDevice();
    static void InitRenderSystemForDevice();
    static void EnableStandardVertexShader(int nPoolFormat);
    static bool GetFrameBufferTexturesLoaded();
    static void RenderFrameToTexture(IDirect3DTexture9* pSource, IDirect3DTexture9* pTarget);
    static void RenderOverlayHelper(int nPass, IDirect3DTexture9* pTarget, IDirect3DTexture9* pSource, int nWidth,
                                    int nHeight);
    static void CopyTextureToTextureMemory(const void* pImage, D3DLOCKED_RECT* pLock, int nWidth, int nHeight,
                                           Aurora::AuroraTextureFormats nFormat);
    static void SetUpMatrixConstantsForShaders();
    static void RestoreVertexBuffer(unsigned long nPool);
    static void BackUpGraphics();
    static void RestoreGraphics();
    static void RenderObjectsV(Aurora::AuroraPrimitiveTypes nType, unsigned long nPool, int nCount, int nStart);
    static IDirect3DVertexBuffer9* GetPool(unsigned long nPool);
    static void DeleteProgramsNV(unsigned int nCount, unsigned int* pnPrograms);
    static bool IsProgramNV(unsigned int nProgram);
    static HRESULT SetQuadIndexBuffer(int nQuads);
    static unsigned long m_nQuadIndexToken;
    static void BindVertexProgram(int nProgram);
    static void TrackMatrix(unsigned int nAddress, Aurora::AuroraTrackMatrixModeEnum nMode, Aurora::AuroraTrackMatrixMultiplyEnum nMultiply);
    static bool LoadByteCodeProgramNV(unsigned int nProgram, void* pData, int nSize,
                                      const D3DVERTEXELEMENT9* pDeclaration);
    static void GenProgramsNV(unsigned int nCount, unsigned int* pnPrograms);
    static void DrawLightmappedGrass(unsigned int nVertexPool, unsigned int nTexturePool, int nTextureStride,
                                     int nQuads);
    static void SetFrameBufferTexturesLoaded(bool bLoaded);
    static void AllocateClassTextures(bool bLowRes);
    static void DestroyClassTextures();
    static void InitBrightenCurves(bool bUseGamma);
    static void ShutdownBrightenCurves();
    static unsigned char* cm_pRedBrightenCurveOld;
    static unsigned char* cm_pGreenBrightenCurveOld;
    static unsigned char* cm_pBlueBrightenCurveOld;
    static unsigned char* cm_pInverseRedBrightenCurve;
    static unsigned char* cm_pInverseGreenBrightenCurve;
    static unsigned char* cm_pInverseBlueBrightenCurve;
    static int cm_nVisibilityMaximum;
    static IDirect3DTexture9* cm_pBrightenRedTexture;
    static IDirect3DTexture9* cm_pBrightenGreenTexture;
    static IDirect3DTexture9* cm_pBrightenBlueTexture;

private:
    static IDirect3D9* cm_lpd3d;
    static IDirect3DDevice9* cm_lpd3dDevice;
public:
    static D3DCOLOR cm_pfClearColor;
    static DWORD cm_dwClearStencil;
    static CAurTexture* m_pFilmNoiseTexture;
    static CAurTexture* m_pShockDistortionTexture;
    static CAurTexture* m_pHeatDistortionTexture;
    static CAurTexture* m_pAccumulationMaskTexture;
    static unsigned int m_pHeatDistortionVertexProg;
    static int cm_bEnablePausePlane;
    static int cm_nResetAliasingMode;
    static int cm_nAliasingMode;
    static IDirect3DTexture9* cm_FrameBufTargetTexture;
    static IDirect3DSurface9* cm_FrameBufMemory;
    static IDirect3DTexture9* cm_LowResFrameBufTargetTexture;
    static IDirect3DSurface9* cm_LowResFrameBufMemory;
    static IDirect3DSurface9* cm_TextureDepthBuffer;
    static unsigned int cm_uiCurrentStage;
    static bool cm_bEnabledVertexProgram;
    static int cm_bProgramLoaded;
    static VertexProgramManager cm_VertexProgramManager;
    static ImmRender* m_pImmRender;
    static IDirect3DVertexBuffer9* lpVbSkin;
    static IDirect3DVertexBuffer9* lpVbVTC;
    static IDirect3DVertexBuffer9* lpVbVT;
    static D3DMULTISAMPLE_TYPE cm_nMultiSampleType;
    static bool cm_bPixelFlareThreshholdDirty;
    static IDirect3DTexture9* cm_PFRedTextureF;
    static IDirect3DTexture9* cm_PFGreenTextureF;
    static IDirect3DTexture9* cm_PFBlueTextureF;
    static IDirect3DTexture9* cm_PFRenderTarget;
    static IDirect3DTexture9* cm_PFHalfTarget;
    static IDirect3DTexture9* cm_PFQuarterTarget1;
    static IDirect3DTexture9* cm_PFQuarterTarget2;

    static unsigned long RequestPool(Aurora::AuroraBufferRequestType nType, unsigned long nSize, int nUsage, int nFlags, unsigned long* pnPool);
    static void DeletePool(unsigned long nPool);
    static bool ResizePool(unsigned long nPool, unsigned long nSize);
    static void SetVertexShaderConstant(unsigned int nRegister, float fX, float fY, float fZ, float fW);
    static void SetPixelShaderConstant(unsigned int nRegister, const float* pfConstant, unsigned int nCount = 1);
    static void ResetTextureStages();
    static D3DXMATRIX* GetCurrentMatrix();
    static void SaveTextureToFile(CAurTexture* pTexture);
    static void SetInverseModelviewMatrix(int nRegister);
    static void* LockPool(unsigned long nPool, unsigned long nOffset, unsigned long nSize, unsigned long nFlags);
    static void UnlockPool(unsigned long nPool);
    static void SetInterleavedBuffer(unsigned int nStride, int nFormat, unsigned long nPool, int nCount,
                                     MdlNodeTriMesh* pNode, unsigned long nOffset, unsigned long nStream);
    static void DrawElements(Aurora::AuroraPrimitiveTypes nType, unsigned int nCount, unsigned int nStart,
                             unsigned long nIndexPool);
    static void SetMatrixMode(int nMode)
    {
        cm_dwCurrentTransformState = nMode;
    }
    static void PushCurrentMatrix();
    static void PopCurrentMatrix();
    static void LoadMatrixIdentity();
    static void Translate(float fX, float fY, float fZ);
    static void Rotate(float fAngle, float fX, float fY, float fZ);
    static void Scale(float fX, float fY, float fZ);
    static void MultMatrix(const float* pMatrix);
    static void LoadMatrix(const float* pMatrix);
    static void Transform(const Vector& vPosition, const Quaternion& qOrientation);
    static void TransformTextureMatrix(float fAngle);
    static void RestoreTextureMatrix(float fAngle)
    {
        if (fAngle != 0.0f)
        {
            int nMode = cm_dwCurrentTransformState;
            SetMatrixMode(Aurora::TRANSFORM_TEXTURE);
            PopCurrentMatrix();
            SetMatrixMode(nMode);
        }
    }
    static void SetOrthoTransform(double fLeft, double fRight, double fBottom, double fTop,
                                  double fNear, double fFar);
    static void SetPerspectiveTransform(double fFieldOfView, double fAspect, double fNearClip, double fFarClip);
    static void SetViewTransform(const Vector& vPosition, const Quaternion& qOrientation);
    static void DrawGuiElement(bool bVertexColor, void* pVertices, int nVertices, CBaseMaterial* pMaterial,
                               CAurTexture* pTexture, unsigned long nColor, IDirect3DTexture9* pD3DTexture);
    static void SetViewPort(int nX, int nY, int nWidth, int nHeight);
    static void Shutdown(BOOL bReleaseRenderer);
    static void GetViewPort(int* pViewport);
    static void ClearStencilValue(int nStencil) { cm_dwClearStencil = nStencil; }
    static void Clear(unsigned long nFlags);
    static void SetViewPortLight(int nX, int nY, int nWidth, int nHeight);
    static void DrawSphere(float fRadius, const Vector& vCenter, const Vector& vColor,
                           Aurora::AuroraFillModes nFillMode);
    static void InitExtensions();
    static BOOL LoadPixelShaders();
    static PixelShaderLoad PSLoad[NUM_PIXEL_SHADER_FILES];
    static void GetStencilBits(int* pnBits);
    static void DrawFromVerts(Aurora::AuroraPrimitiveTypes nMode, List<Vector>& lstVertices);
    static void SetColorv(float* pfColor);
    static void SetColor4f(float fRed, float fGreen, float fBlue, float fAlpha);
private:
    static D3DCOLORVALUE cm_matDiffuseColor;
public:
    static void PushAttrib(unsigned long nMask);
    static void PushAttribA();
    static void PopAttrib();
    static void SetBlendFunc(Aurora::AuroraBlendModes nSource, Aurora::AuroraBlendModes nDestination);
    static Aurora::AuroraBlendModes nCurrentSrcBlendMode;
    static Aurora::AuroraBlendModes nCurrentDstBlendMode;
    static DWORD cm_eStencilFailState;
    static DWORD cm_eStencilZFailState;
    static DWORD cm_eStencilPassState;
    static void Enable(Aurora::AuroraEnableEnums nCap);
    static void Disable(Aurora::AuroraEnableEnums nCap);
    static bool IsEnabled(Aurora::AuroraEnableEnums nCap);
    static const int EXT_BGRA_BIT;
    static const int ARB_MULTITEXTURE_BIT;
    static const int EXT_TEXTURE_ENV_COMBINE_BIT;
    static const int NV_REGISTER_COMBINERS_BIT;
    static const int EXT_TEXTURE_CUBE_MAP_BIT;
    static const int EXT_SECONDARY_COLOR_BIT;
    static const int NV_VERTEX_PROGRAMS_BIT;
    static const int EXT_TEXTURE_FILTER_ANISOTROPIC_BIT;
    static const int NV_PIXEL_SHADERS_BIT;
    static const int ARB_TEXTURE_COMPRESSION_BIT;
    static const int ATIX_PN_TRIANGLES_BIT;
    static const int EXT_TEXTURE_COMPRESSION_S3TC_BIT;
    static const unsigned short D3D_POSITION_ENABLED;
    static const unsigned short D3D_NORMAL_ENABLED;
    static const unsigned short D3D_COLOR_ENABLED;
    static const unsigned short D3D_TEX0_ENABLED;
    static const unsigned short D3D_TEX1_ENABLED;
    static const unsigned short D3D_TEX2_ENABLED;
    static const unsigned short D3D_TEX3_ENABLED;
    static const unsigned short D3D_SKINNED_ENABLED;
    static unsigned short cm_nRenderBits;
    static void EnableClientState(Aurora::AuroraClientStates nArray);
    static void DisableClientState(Aurora::AuroraClientStates nArray);
    static void EnablePixelShaders(int nShader, bool bEnable, CAurTexture* pTexture0, CAurTexture* pTexture1,
                                   CAurTexture* pTexture2, CAurTexture* pTexture3);

    static void EnableSpeedBlur();
    static void SetSaturationParams(const Vector& vColor, float fSaturation);
    static void GetSaturationParams(Vector* pColor, float* pfSaturation);
    static void SetSaturationParams(const Vector& vColor, float fSaturation,
                                    const Vector& vSecondColor, float fSecondSaturation);
    static void SetDepthOfField(float fFocusCenter, float fFocusWidth);
    static void SetDepthOfFieldFuzzyness(int nFuzzyness);
    static void SetPixelFlareThreshhold(float fRed, float fGreen, float fBlue, float fAlpha);
    static void GetPixelFlareThreshhold(float* pfRed, float* pfGreen, float* pfBlue, float* pfAlpha);
    static void SetGamma(float fGamma);
    static float GetGamma();
    static void SetBrightenCurves(const unsigned char* pRed, const unsigned char* pGreen,
                                  const unsigned char* pBlue, float fFade);
    static float cm_fGamma;
    static float cm_fBrightenFadeTime;
    static float cm_fBrightenFadeTimeLeft;
    static bool cm_bBrightenUseGamma;
private:
    static unsigned char cm_rgRedBrightenCurve[256];
    static unsigned char cm_rgGreenBrightenCurve[256];
    static unsigned char cm_rgBlueBrightenCurve[256];
public:
    static float cm_fPixelFlareThreshhold[4];
    static Vector m_vSaturation0Multiplier;
    static Vector m_vSaturation1Multiplier;
    static float m_fSaturation0;
    static float m_fSaturation1;
    static float cm_fDepthOfFieldFocusCenter;
    static float cm_fDepthOfFieldFocusWidth;
    static int cm_nDepthOfFieldFuzzyness;
    static void AddSquareToRender(unsigned long nPool);
    static void CalculateCanonicalZ(float* pZ, const Vector& vPosition, const float* pView, const float* pProjection);
    static void CalculateFocusDepths(const Vector& vPosition, const Vector& vDirection, float* pNearZ, float* pFarZ, const float* pView, const float* pProjection);
    static void ConvertHeightFieldAndLoadNormalMapTexture(unsigned char* pHeightField, int nWidth, int nHeight, int nRowWidth, int nRowCount, float fScale, int bUpdate, bool bNormalMap);
    static void CreateCompressedTexImage(Aurora::AuroraTexParamTargets nTarget, int bMipMaps, int nLevel, Aurora::AuroraTextureFormats nFormat, int nWidth, int nHeight, int nBorder, const void* pData);
    static void CreateMipMaps(Aurora::AuroraTexParamTargets nTarget, int nComponents, int nWidth, int nHeight, Aurora::AuroraTextureFormats nFormat, const void* pImage);
    static void CreateMipMapsWithCubeTexResource(IDirect3DCubeTexture9*, D3DCUBEMAP_FACES, unsigned char*);
    static void CreateTextureImageRaw(Aurora::AuroraTexParamTargets nTarget, int nLevel, int nComponents, int nWidth, int nHeight, int nBorder, Aurora::AuroraTextureFormats nFormat, const void* pImage);
    static void DirectCreateTexture(int nLevel, Aurora::AuroraTextureFormats nFormat, int nWidth, int nHeight, Aurora::AuroraTextureFormats nSourceFormat, void* pImage);
    static void DirectCreateSubTexture(int nLevel, Aurora::AuroraTextureFormats nFormat, int nWidth, int nHeight, Aurora::AuroraTextureFormats nSourceFormat, void* pImage, int nX, int nY);
    static void DrawAxisAlignedFrame(const Vector& vMinimum, const Vector& vMaximum, const Vector& vColor);
    static void DrawElements(void* pPushBuffer);
    static void DrawHex(float fRadius, const Vector& vCenter, const Vector& vColor, float fAngle);
    static void DrawPlaceHolder(float fScale, const Vector& vPosition, const Quaternion& qOrientation, const Vector& vColor);
    static void DrawSphereBound(float fRadius, const Vector& vCenter, const Vector& vColor, float fScale, bool bBillboard);
    static void DrawTriangles(unsigned int nFaces, List<MaxFace>& lFaces, unsigned long nVertexPool, int nVertexStride, int nPositionOffset, unsigned short nVertexCount, unsigned long nColorPool, int nPoolOffset);
    static void DrawXFontSurface(IDirect3DSurface9* pSurface, int nSourceX, int nSourceY, int nWidth, int nHeight, int nX, int nY, float fScale, const Vector& vCenter);
    static void EnableFlash();
    static void FillDeviceTextureMipMapLevel(Aurora::AuroraTexParamTargets nTarget, int nLevel, int nWidth, int nHeight, Aurora::AuroraTextureFormats nFormat, const void* pImage);
    static void FixDrawableSquare(unsigned long nPool, CAurTexture* pTexture);
    static int GetAvailableTextureMemory();
    static void GetBrightenCurves(unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue);
    static void GetDepthOfField(float* pfFocusCenter, float* pfFocusWidth);
    static int GetDepthOfFieldFuzzyness();
    static BYTE* GetImmediateVertexData();
    static float GetMaxDepth();
    static unsigned long GetPoolSize(unsigned long nPool);
    static void GetSaturationParams(Vector* pColor, float* pfSaturation, Vector* pSecondColor, float* pfSecondSaturation);
    static int GetTextureStagesInUse();
    static void GetViewPortWidthHeight(int* pnSize);
    static void GetXFontSpace(int* pnX, int* pnY, int nWidth, int nHeight);
    static IDirect3DSurface9* GetXFontSurface();
    static unsigned long InsertIndexBufferIntoPool(void* pBuffer, int nSize);
    static unsigned long InsertVertexBufferIntoPool(void* pBuffer, int nSize);
    static void LoadProgramNV(unsigned int nProgram, int nSize, const unsigned char* pText, const D3DVERTEXELEMENT9* pDeclaration);
    static void MakeLookUpTexture(float fGamma);

    static void ReadPixelsFromBuffer(int nX, int nY, int& nWidth, int& nHeight, Aurora::AuroraTextureFormats nFormat, void* pPixels);
    static void RemoveAllDrawableSquares();
    static void RemoveSquareToRender(unsigned long nPool);
    static void RenderCurrentViewportToSurface(IDirect3DSurface9* pSurface, RECT* pRect);
    static void RenderDrawableSquares();
    static void RenderObjectsVCUP(Aurora::AuroraPrimitiveTypes nType, RenderVertexVC* pVertices, int nCount);
    static void RenderObjectsVTC(Aurora::AuroraPrimitiveTypes nType, unsigned long nPool, int nCount);
    static void RenderObjectsVTCQuadOffset(unsigned long nPool, int nVertices, unsigned long nOffset);
    static void RenderObjectsVTCUP(Aurora::AuroraPrimitiveTypes nType, RenderVertexVTC* pVertices, int nCount);
    static void RenderOverlayFilmNoise(IDirect3DTexture9* pTexture);
    static void RenderPausePlane();
    static void RenderShockDistortion(IDirect3DTexture9* pTexture);
    static void RenderSquares(unsigned long nPool);
    static void SetCurrentTID(unsigned int nTID);
    static void SetDebugMarker(int nMarker);
    static void SetHeatDistortionTexture(CAurTexture* pTexture);
    static void SetUpMatrixConstantsForShadows();
    static void SetUpTextFormat();
    static void SetVertexColor(unsigned long nColor);
    static void SetVertexShaderScreenSpaceConstants();
    static void SetXFontSurfaceDirty();
    static IDirect3DTexture9* cm_XFontTexture;
    static int cm_nXFontNextFreeX;
    static int cm_nXFontNextFreeY;
    static int cm_nXFontBlockHeight;
    static int cm_nXFontTextureWidth;
    static int cm_nXFontTextureHeight;
    static int cm_nXFontBlockingHandle;
    static IDirect3DPixelShader9* cm_hPassv0PixelShader;
    static IDirect3DPixelShader9* cm_hPassv1PixelShader;
    static IDirect3DPixelShader9* cm_hPasst0PixelShader;
    static IDirect3DPixelShader9* cm_hPasst1PixelShader;
    static IDirect3DPixelShader9* cm_hPasst2PixelShader;
    static IDirect3DPixelShader9* cm_hPasst3PixelShader;
    static IDirect3DPixelShader9* cm_hPasst0coordPixelShader;
    static IDirect3DPixelShader9* cm_hPasst1coordPixelShader;
    static IDirect3DPixelShader9* cm_hPasst2coordPixelShader;
    static IDirect3DPixelShader9* cm_hPasst3coordPixelShader;
    static IDirect3DPixelShader9* cm_h4DecalAlphaPixelShader;
    static IDirect3DPixelShader9* cm_hDecalPixelShader;
    static IDirect3DPixelShader9* cm_hTintedDecalPixelShader;
    static IDirect3DPixelShader9* cm_hTintedDecalAlphaTexPixelShader;
    static IDirect3DPixelShader9* cm_hDecalRimLightTintMaskPixelShader;
    static IDirect3DPixelShader9* cm_h4DecalPixelShader;
    static IDirect3DPixelShader9* cm_h3DecalPixelShader;
    static IDirect3DPixelShader9* cm_hFogPixelShader;
    static IDirect3DPixelShader9* cm_hEnvPixelShader;
    static IDirect3DPixelShader9* cm_hLightMapPixelShader;
    static IDirect3DPixelShader9* cm_hDecalColorPixelShader;
    static IDirect3DPixelShader9* cm_hDecalRimLightPixelShader;
    static IDirect3DPixelShader9* cm_hLightMapOnlyPixelShader;
    static IDirect3DPixelShader9* cm_hColorOnlyPixelShader;
    static IDirect3DPixelShader9* cm_hBumpyShinyPixelShader;
    static IDirect3DPixelShader9* cm_hBumpyShinyUnlitPixelShader;
    static IDirect3DPixelShader9* cm_hBumpyShinyOceanPixelShader;
    static IDirect3DPixelShader9* cm_hPerPixelFlareShader;
    static IDirect3DPixelShader9* cm_hFilmNoiseShader;
    static IDirect3DPixelShader9* cm_hAccumulationShader;
    static IDirect3DPixelShader9* cm_hSaturationShader;
    static IDirect3DPixelShader9* cm_hSingleSaturationShader;
    static IDirect3DPixelShader9* cm_hOverbrightenShader;
    static IDirect3DPixelShader9* cm_hBlurShader;
    static IDirect3DPixelShader9* cm_hShockDistortionShader;
    static IDirect3DPixelShader9* cm_hOverlayLMPixelShader;
    static IDirect3DPixelShader9* cm_hOverlayColorPixelShader;
    static IDirect3DPixelShader9* cm_hRimLightOnlyPixelShader;
    static IDirect3DPixelShader9* cm_hFabricPixelShader;
    static IDirect3DPixelShader9* cm_hFabricLightPixelShader;
    static IDirect3DPixelShader9* cm_hFabricColorPixelShader;
    static IDirect3DPixelShader9* cm_hBumpedDecalShader;
    static IDirect3DPixelShader9* cm_hBumpedIrradianceShader;
    static IDirect3DPixelShader9* cm_hBumpedDecalOnlyShader;
    static IDirect3DPixelShader9* cm_hIrradianceSphereMapShader;
    static IDirect3DPixelShader9* cm_hIrradianceVertexAlphaShader;
    static IDirect3DPixelShader9* cm_hIrradianceSphereMapLightShader;
    static IDirect3DPixelShader9* cm_hIrradianceSphereMapColorShader;
    static IDirect3DPixelShader9* cm_hGlazeDecalRimlightShader;
    static IDirect3DPixelShader9* cm_hGlazeLightmapDecalShader;
    static IDirect3DPixelShader9* cm_hFresnelLightPixelShader;
    static IDirect3DPixelShader9* cm_hGlazeColorDecalShader;
    static IDirect3DPixelShader9* cm_hFresnelColorPixelShader;
    static IDirect3DPixelShader9* cm_hFullScreenShadowShader;
    static IDirect3DPixelShader9* cm_hDepthOfField64;
    static IDirect3DPixelShader9* cm_hDepthOfField256;
    static bool cm_bInitSpeedBlur;
    static float m_fAccumulationRatio;

    static bool m_bSpeedBlurEnabled;
    static bool m_bSaturationEnabled;
    static bool m_bScanNoiseEnabled;
    static int cm_nNoiseType;
    static bool cm_bDepthOfFieldEnabled;
    static DWORD cm_dwCurrentTransformState;
private:
    static D3DVIEWPORT9 cm_D3DViewPort;
    static List<D3DVIEWPORT9> cm_listViewPortStack;
    static List<unsigned long> cm_listSquaresToRender;
    static List<unsigned long> cm_D3DAttribStack;
public:
    static int cm_nLastUsedVertexBuffer;
private:
    static ID3DXMatrixStack* cm_pProjectionStack;
    static ID3DXMatrixStack* cm_pViewStack;
public:
    static ID3DXMatrixStack* cm_pWorldStack;
private:
    static ID3DXMatrixStack* cm_pTextureStack;
    static ImmRenderVT m_irVT;
    static ImmRenderVTC m_irVTC;
    static ImmRenderVT2 m_irVT2;
    static ImmRenderVT3 m_irVT3;
    static ImmRenderVT4 m_irVT4;
    static List<IDirect3DVertexBuffer9*> cm_listVertexBuffers;
    static List<AuroraShaderObject*> cm_listShaderObjects;
public:
    static void SetTransform(Aurora::AuroraTransStates nState);
    static void SwapBuffers(HDC hDC);
    static IDirect3DBaseTexture9* cm_pCurrentProcessingTexture;
    static TextureInfo* cm_pCurrentProcessingTextureInfo;
    static unsigned int cm_nCurrentProcessingTextureIndex;
private:
    static unsigned int cm_nD3DCurrentTID[4];
    static List<IDirect3DBaseTexture9*> cm_listTextureList;
    static List<TextureInfo*> cm_listTextureInfo;
public:
    static void BindTexture(Aurora::AuroraEnableEnums nTarget, unsigned int nTexture);
    static void DeleteTextures(unsigned int nCount, const unsigned int* pnTextures);
    static void GenTextures(unsigned int nCount, unsigned int* pnTextures);
    static void MakeNormalizationCubeMap(int nSize);
    static void CreateTexture(CAurTexture* pTexture, bool bSubImage, int nIndex, bool bLinear);
    static void CreateProcessedTexture(CAurTexture* pTexture, bool bSubImage, int nIndex, bool bLinear);
    static void CreateCubeTexture(CAurTexture* pTexture, bool bMipMaps, int nIndex);
    static void CreateProcessedCubeTexture(CAurTexture* pTexture, bool bSubImage, int nIndex);
    static void Create3DTexture(CAurTexture* pTexture, bool bMipMaps, int nIndex);
    static void CreateProcessed3DTexture(CAurTexture* pTexture, bool bSubImage, int nIndex);
    static void SetTextureCoordGenerationState(Aurora::AuroraTexCoordMappingModes nMode);
    static void GetTexLevelParameter(int nLevel, Aurora::AuroraCompressionQueries nQuery, int* pnValue);
    static void SetPixelShaderAmbientColor(Vector& vColor, float fAlpha);
    static void InitializeTextureInfo(TextureInfo* pInfo, const CAurTexture* pTexture, bool bClamp,
                                      Aurora::AuroraTexParamTargets nTarget);
    static float cm_fViewPortXShift;
    static float cm_fViewPortYShift;
    static void OnViewportChanged();
};

// PC 0x00559F10
inline void GetClearColor(float* pfColor)
{
    pfColor[0] = (D3DRender::cm_pfClearColor & 0xFF) / 255.0f;
    pfColor[1] = ((D3DRender::cm_pfClearColor >> 8) & 0xFF) / 255.0f;
    pfColor[2] = ((D3DRender::cm_pfClearColor >> 16) & 0xFF) / 255.0f;
    pfColor[3] = ((D3DRender::cm_pfClearColor >> 24) & 0xFF) / 255.0f;
}

//
#include "aurrenderdx.cpp"
extern int animationfootprint;
extern int g_nModelsRead;
extern int visualizepass6;
extern int initialized;
extern int enableshadows;
extern const D3DFORMAT textureFormatTranslationTable[];
extern const D3DPRIMITIVETYPE primTypeTranslationTable[];
int GetPrimitiveCount(Aurora::AuroraPrimitiveTypes nPrimitive, int nVertices);
extern bool g_LogRenderPaths;

#endif
