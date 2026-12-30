#include <stdio.h>
#include <math.h>
#include <new>
#include <d3d9.h>
#include <d3dx9.h>
#include "../Math3D/math3d.h"
#include "aurrenderdx.h"
#include "aurtexman.h"
#include "aurdxpool.h"
#include "Lti/RenderSystem.h"
#include "Lti\Dx9_State.h"
#include "../Warriors/Lti/ImmRenderVertex.h"
#include "Lti/SettingsSerializer.h"
#include "aurmodel.h"
#include "aurio.h"
#include "aurglext.h"
#include "aurimage.h"
#include "aurscene.h"
#include "aurgui.h"
#include "aurmaterial.h"

void FCString_Clean();

extern const D3DFORMAT textureFormatTranslationTable[];
extern const D3DPRIMITIVETYPE primTypeTranslationTable[];
#define CUBE_FACE_ALIGNMENT 128
// The blurred picture of the depth of field: the offset of its texels and its colour, half transparent
#define DEPTH_OF_FIELD_TEXEL_OFFSET 0.0025f
#define DEPTH_OF_FIELD_COLOR 0x80FFFFFF
#define FRAMEBUFFER_FLASH_COLOR 0xFF00FFFF
#define DRAW_VERTS_POINT_SIZE 4.0f
#define BRIGHTEN_CURVE_SIZE 256
void FloatsFromColorValue(float* pColor, unsigned long nColor);
// Up to this many corners of a panel are transformed on the stack
#define GUI_STACK_VERTICES 24
// The cylinder and the sphere of the debug drawing, as lists of triangles
#define CYLINDER_PARTS 6
#define CYLINDER_VERTICES (CYLINDER_PARTS * CYLINDER_PARTS * 6)
#define SPHERE_PARTS 3
#define SPHERE_VERTICES (6 * SPHERE_PARTS * SPHERE_PARTS * 6)
#define PIXEL_FLARE_LOOKUP_SIZE 256
#define MAXIMUM_DEPTH 16777215.0f
// The arrow that marks a missing model: its triangles
#define PLACEHOLDER_VERTICES 114
// The cube and the circle of the debug drawing
#define LOCAL_BOX_VERTICES 36
#define LOCAL_SPHERE_VERTICES 9
// The hexagon of the debug drawing: a fan and its closed edge
#define HEX_FAN_VERTICES 8
#define HEX_EDGE_VERTICES 7
#define HEX_EDGE_COLOR 0xFF00FF00
// One corner of the blurred quad: four samples of the picture at once
struct ConvolutionVertex
{
    D3DXVECTOR3 position;
    D3DXVECTOR2 texcoord0;
    D3DXVECTOR2 texcoord1;
    D3DXVECTOR2 texcoord2;
    D3DXVECTOR2 texcoord3;
};
extern char returnvalue[1024];
extern char* g_sConsoleBuffer;
extern bool g_LogRenderPaths;
extern unsigned int g_rgbaPauseOverlayColor;
IDirect3D9* D3DRender::cm_lpd3d;
IDirect3DDevice9* D3DRender::cm_lpd3dDevice;
ID3DXMatrixStack* D3DRender::cm_pWorldStack;
ID3DXMatrixStack* D3DRender::cm_pViewStack;
ID3DXMatrixStack* D3DRender::cm_pProjectionStack;
ID3DXMatrixStack* D3DRender::cm_pTextureStack;
D3DVIEWPORT9 D3DRender::cm_D3DViewPort;
D3DCOLORVALUE D3DRender::cm_matDiffuseColor;
unsigned char D3DRender::cm_rgRedBrightenCurve[256];
unsigned char D3DRender::cm_rgGreenBrightenCurve[256];
unsigned char D3DRender::cm_rgBlueBrightenCurve[256];
unsigned int D3DRender::cm_nD3DCurrentTID[4];
int D3DRender::cm_nVisibilityMaximum = 0;
IDirect3DTexture9* D3DRender::cm_pBrightenRedTexture = NULL;
IDirect3DTexture9* D3DRender::cm_pBrightenGreenTexture = NULL;
IDirect3DTexture9* D3DRender::cm_pBrightenBlueTexture = NULL;
unsigned char* D3DRender::cm_pRedBrightenCurveOld = NULL;
unsigned char* D3DRender::cm_pGreenBrightenCurveOld = NULL;
unsigned char* D3DRender::cm_pBlueBrightenCurveOld = NULL;
unsigned char* D3DRender::cm_pInverseRedBrightenCurve = NULL;
unsigned char* D3DRender::cm_pInverseGreenBrightenCurve = NULL;
unsigned char* D3DRender::cm_pInverseBlueBrightenCurve = NULL;
float D3DRender::cm_fBrightenFadeTimeLeft = 0.0f;
ImmRender* D3DRender::m_pImmRender = NULL;
IDirect3DVertexBuffer9* D3DRender::lpVbSkin = NULL;
IDirect3DVertexBuffer9* D3DRender::lpVbVTC = NULL;
IDirect3DVertexBuffer9* D3DRender::lpVbVT = NULL;
bool g_bDxScreenshot = false;
unsigned char* g_pProcessedTexDataOveride = NULL;
// The inverse of the brighten curves in the gamma ramp: 0 never, 1 when the largest error allows it, 2 always
int g_nInverseBrightenMode = 0;
bool D3DRender::cm_bBrightenUseGamma = false;
CAurTexture* D3DRender::m_pFilmNoiseTexture = NULL;
CAurTexture* D3DRender::m_pShockDistortionTexture = NULL;
CAurTexture* D3DRender::m_pHeatDistortionTexture = NULL;
CAurTexture* D3DRender::m_pAccumulationMaskTexture = NULL;
unsigned int D3DRender::m_pHeatDistortionVertexProg = 0;
int D3DRender::cm_bEnablePausePlane = 0;
int lookUp = 0;
bool D3DRender::cm_bEnabledVertexProgram = false;
int D3DRender::cm_bProgramLoaded = 0;
IDirect3DPixelShader9* D3DRender::cm_hPassv0PixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPassv1PixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst0PixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst1PixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst2PixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst3PixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst0coordPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst1coordPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst2coordPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPasst3coordPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_h4DecalAlphaPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hDecalPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hTintedDecalPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hTintedDecalAlphaTexPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hDecalRimLightTintMaskPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_h4DecalPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_h3DecalPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFogPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hEnvPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hLightMapPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hDecalColorPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hDecalRimLightPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hLightMapOnlyPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hColorOnlyPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hBumpyShinyPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hBumpyShinyUnlitPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hBumpyShinyOceanPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hPerPixelFlareShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFilmNoiseShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hAccumulationShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hSaturationShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hSingleSaturationShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hOverbrightenShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hBlurShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hShockDistortionShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hOverlayLMPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hOverlayColorPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hRimLightOnlyPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFabricPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFabricLightPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFabricColorPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hBumpedDecalShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hBumpedIrradianceShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hBumpedDecalOnlyShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hIrradianceSphereMapShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hIrradianceVertexAlphaShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hIrradianceSphereMapLightShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hIrradianceSphereMapColorShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hGlazeDecalRimlightShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hGlazeLightmapDecalShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFresnelLightPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hGlazeColorDecalShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFresnelColorPixelShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hFullScreenShadowShader = NULL;
IDirect3DPixelShader9* D3DRender::cm_hDepthOfField64 = NULL;
IDirect3DPixelShader9* D3DRender::cm_hDepthOfField256 = NULL;
bool D3DRender::m_bSpeedBlurEnabled = false;
bool D3DRender::m_bSaturationEnabled = false;
bool D3DRender::m_bScanNoiseEnabled = false;
float D3DRender::m_fSaturation0 = 0.0f;
float D3DRender::m_fSaturation1 = 0.0f;
bool D3DRender::cm_bEnableFlash = false;
unsigned long D3DRender::cm_pfClearColor = 0;
unsigned long D3DRender::cm_dwClearStencil = 0;
IDirect3DBaseTexture9* D3DRender::cm_pCurrentProcessingTexture = NULL;
unsigned int D3DRender::cm_uiCurrentStage = 0;
TextureInfo* D3DRender::cm_pCurrentProcessingTextureInfo = NULL;
unsigned int D3DRender::cm_nCurrentProcessingTextureIndex = 0;
unsigned short D3DRender::cm_nRenderBits = 0;
int totalvertexpool = 0;
int totalvertexpool4k = 0;
int totalindexpool = 0;
int totalindexpool4 = 0;
D3DMULTISAMPLE_TYPE D3DRender::cm_nMultiSampleType = D3DMULTISAMPLE_NONE;
bool bWrapThatGui = false;
int depthInMatrixStack = 0;
bool hasShutdown = false;
int g_nBackUpGuard = 0;
IDirect3DTexture9* D3DRender::cm_PFRedTextureF = NULL;
IDirect3DTexture9* D3DRender::cm_PFGreenTextureF = NULL;
IDirect3DTexture9* D3DRender::cm_PFBlueTextureF = NULL;
IDirect3DTexture9* D3DRender::cm_PFRenderTarget = NULL;
IDirect3DTexture9* D3DRender::cm_PFHalfTarget = NULL;
IDirect3DTexture9* D3DRender::cm_PFQuarterTarget1 = NULL;
IDirect3DTexture9* D3DRender::cm_PFQuarterTarget2 = NULL;
int D3DRender::cm_nNoiseType = 0;
bool D3DRender::cm_bDepthOfFieldEnabled = false;
IDirect3DTexture9* D3DRender::cm_FrameBufTargetTexture = NULL;
IDirect3DSurface9* D3DRender::cm_FrameBufMemory = NULL;
IDirect3DTexture9* D3DRender::cm_LowResFrameBufTargetTexture = NULL;
IDirect3DSurface9* D3DRender::cm_LowResFrameBufMemory = NULL;
IDirect3DSurface9* D3DRender::cm_TextureDepthBuffer = NULL;
int D3DRender::cm_nAliasingMode = 0;
IDirect3DTexture9* D3DRender::cm_XFontTexture = NULL;
int D3DRender::cm_nXFontNextFreeX = 0;
int D3DRender::cm_nXFontNextFreeY = 0;
int D3DRender::cm_nXFontBlockHeight = 0;
bool bInD3dScene = false;
float D3DRender::cm_fGamma = 1.0f;
float D3DRender::cm_fBrightenFadeTime = 1.0f;
DWORD D3DRender::cm_eStencilFailState = D3DSTENCILOP_KEEP;
DWORD D3DRender::cm_eStencilZFailState = D3DSTENCILOP_KEEP;
DWORD D3DRender::cm_eStencilPassState = D3DSTENCILOP_KEEP;
int D3DRender::cm_nLastUsedVertexBuffer = -1;
unsigned long D3DRender::m_nQuadIndexToken = D3DRender::INVALID_POOL;
int brightenmaxerror = 2;
float D3DRender::cm_fViewPortXShift = 1.0f;
float D3DRender::cm_fViewPortYShift = 1.0f;
// The pixel shader files, each with the version for shader model 1.1 cards
PixelShaderLoad D3DRender::PSLoad[NUM_PIXEL_SHADER_FILES] =
{
    { "shaderpc\\Passv0.pso", "shaderpc\\Passv0.pso", &D3DRender::cm_hPassv0PixelShader },
    { "shaderpc\\Passv1.pso", "shaderpc\\Passv1.pso", &D3DRender::cm_hPassv1PixelShader },
    { "shaderpc\\Passt0.pso", "shaderpc\\Passt0.pso", &D3DRender::cm_hPasst0PixelShader },
    { "shaderpc\\Passt1.pso", "shaderpc\\Passt1.pso", &D3DRender::cm_hPasst1PixelShader },
    { "shaderpc\\Passt2.pso", "shaderpc\\Passt2.pso", &D3DRender::cm_hPasst2PixelShader },
    { "shaderpc\\Passt3.pso", "shaderpc\\Passt3.pso", &D3DRender::cm_hPasst3PixelShader },
    { "shaderpc\\Pass0coord.pso", "shaderpc\\Pass0coord.pso", &D3DRender::cm_hPasst0coordPixelShader },
    { "shaderpc\\Pass1coord.pso", "shaderpc\\Pass1coord.pso", &D3DRender::cm_hPasst1coordPixelShader },
    { "shaderpc\\Pass2coord.pso", "shaderpc\\Pass2coord.pso", &D3DRender::cm_hPasst2coordPixelShader },
    { "shaderpc\\Pass3coord.pso", "shaderpc\\Pass3coord.pso", &D3DRender::cm_hPasst3coordPixelShader },
    { "shaderpc\\Decal.pso", "shaderpc\\Decal.pso", &D3DRender::cm_hDecalPixelShader },
    { "shaderpc\\TintedDecal.pso", "shaderpc\\TintedDecal.pso", &D3DRender::cm_hTintedDecalPixelShader },
    { "shaderpc\\TintedDecalAlphaTex.pso", "shaderpc\\TintedDecalAlphaTex.pso", &D3DRender::cm_hTintedDecalAlphaTexPixelShader },
    { "shaderpc\\DecalRimLightTintMask.pso", "shaderpc\\DecalRimLightTintMask.pso", &D3DRender::cm_hDecalRimLightTintMaskPixelShader },
    { "shaderpc\\DecalAlpha4.pso", "shaderpc\\DecalAlpha4.pso", &D3DRender::cm_h4DecalAlphaPixelShader },
    { "shaderpc\\Decal4.pso", "shaderpc\\Decal4.pso", &D3DRender::cm_h4DecalPixelShader },
    { "shaderpc\\Decal3.pso", "shaderpc\\Decal3.pso", &D3DRender::cm_h3DecalPixelShader },
    { "shaderpc\\Fog.pso", "shaderpc\\Fog.pso", &D3DRender::cm_hFogPixelShader },
    { "shaderpc\\Env.pso", "shaderpc\\Env.pso", &D3DRender::cm_hEnvPixelShader },
    { "shaderpc\\BumpedDecal.pso", "shaderpc\\BumpedDecal1_1.pso", &D3DRender::cm_hBumpedDecalShader },
    { "shaderpc\\BumpedIrradiance.pso", "shaderpc\\BumpedIrradiance.pso", &D3DRender::cm_hBumpedIrradianceShader },
    { "shaderpc\\BumpedDecalOnly.pso", "shaderpc\\BumpedDecalOnly.pso", &D3DRender::cm_hBumpedDecalOnlyShader },
    { "shaderpc\\IrradianceSphereMap.pso", "shaderpc\\IrradianceSphereMap1_1.pso", &D3DRender::cm_hIrradianceSphereMapShader },
    { "shaderpc\\IrradianceVertexAlpha.pso", "shaderpc\\IrradianceVertexAlpha1_1.pso", &D3DRender::cm_hIrradianceVertexAlphaShader },
    { "shaderpc\\IrradianceSphereMapLight.pso", "shaderpc\\IrradianceSphereMapLight1_1.pso", &D3DRender::cm_hIrradianceSphereMapLightShader },
    { "shaderpc\\IrradianceSphereMapColor.pso", "shaderpc\\IrradianceSphereMapColor1_1.pso", &D3DRender::cm_hIrradianceSphereMapColorShader },
    { "shaderpc\\GlazeDecalRimLight.pso", "shaderpc\\GlazeDecalRimLight.pso", &D3DRender::cm_hGlazeDecalRimlightShader },
    { "shaderpc\\GlazeLightmapDecal.pso", "shaderpc\\GlazeLightmapDecal.pso", &D3DRender::cm_hGlazeLightmapDecalShader },
    { "shaderpc\\GlazeColorDecal.pso", "shaderpc\\GlazeColorDecal.pso", &D3DRender::cm_hGlazeColorDecalShader },
    { "shaderpc\\LightMap.pso", "shaderpc\\LightMap.pso", &D3DRender::cm_hLightMapPixelShader },
    { "shaderpc\\DecalColor.pso", "shaderpc\\DecalColor.pso", &D3DRender::cm_hDecalColorPixelShader },
    { "shaderpc\\DecalRimLight.pso", "shaderpc\\DecalRimLight.pso", &D3DRender::cm_hDecalRimLightPixelShader },
    { "shaderpc\\LightMapOnly.pso", "shaderpc\\LightMapOnly.pso", &D3DRender::cm_hLightMapOnlyPixelShader },
    { "shaderpc\\ColorOnly.pso", "shaderpc\\ColorOnly.pso", &D3DRender::cm_hColorOnlyPixelShader },
    { "shaderpc\\BumpyShiny.pso", "shaderpc\\BumpyShiny.pso", &D3DRender::cm_hBumpyShinyPixelShader },
    { "shaderpc\\BumpShinyUnlit.pso", "shaderpc\\BumpShinyUnlit.pso", &D3DRender::cm_hBumpyShinyUnlitPixelShader },
    { "shaderpc\\BumpyShinyOcean.pso", "shaderpc\\BumpyShinyOcean.pso", &D3DRender::cm_hBumpyShinyOceanPixelShader },
    { "shaderpc\\PerPixelFlare.pso", "shaderpc\\PerPixelFlare.pso", &D3DRender::cm_hPerPixelFlareShader },
    { "shaderpc\\FilmNoise.pso", "shaderpc\\FilmNoise.pso", &D3DRender::cm_hFilmNoiseShader },
    { "shaderpc\\Accumulation.pso", "shaderpc\\Accumulation.pso", &D3DRender::cm_hAccumulationShader },
    { "shaderpc\\ShockDistortion.pso", "shaderpc\\ShockDistortion.pso", &D3DRender::cm_hShockDistortionShader },
    { "shaderpc\\Saturation.pso", "shaderpc\\Saturation1_1.pso", &D3DRender::cm_hSaturationShader },
    { "shaderpc\\SingleSaturation.pso", "shaderpc\\SingleSaturation.pso", &D3DRender::cm_hSingleSaturationShader },
    { "shaderpc\\Overbrighten.pso", "shaderpc\\Overbrighten.pso", &D3DRender::cm_hOverbrightenShader },
    { "shaderpc\\Blur.pso", "shaderpc\\Blur.pso", &D3DRender::cm_hBlurShader },
    { "shaderpc\\OverlayLM.pso", "shaderpc\\OverlayLM.pso", &D3DRender::cm_hOverlayLMPixelShader },
    { "shaderpc\\OverlayColor.pso", "shaderpc\\OverlayColor.pso", &D3DRender::cm_hOverlayColorPixelShader },
    { "shaderpc\\RimLight.pso", "shaderpc\\RimLight.pso", &D3DRender::cm_hRimLightOnlyPixelShader },
    { "shaderpc\\Fabric.pso", "shaderpc\\Fabric.pso", &D3DRender::cm_hFabricPixelShader },
    { "shaderpc\\FabricLight.pso", "shaderpc\\FabricLight.pso", &D3DRender::cm_hFabricLightPixelShader },
    { "shaderpc\\FabricColor.pso", "shaderpc\\FabricColor.pso", &D3DRender::cm_hFabricColorPixelShader },
    { "shaderpc\\FresnelLight.pso", "shaderpc\\FresnelLight.pso", &D3DRender::cm_hFresnelLightPixelShader },
    { "shaderpc\\FresnelColor.pso", "shaderpc\\FresnelColor.pso", &D3DRender::cm_hFresnelColorPixelShader },
    { "shaderpc\\FullScreenShadow.pso", "shaderpc\\FullScreenShadow.pso", &D3DRender::cm_hFullScreenShadowShader },
    { "shaderpc\\DepthOfFieldShader64.pso", "shaderpc\\DepthOfFieldShader64.pso", &D3DRender::cm_hDepthOfField64 },
    { "shaderpc\\DepthOfFieldShader256.pso", "shaderpc\\DepthOfFieldShader256.pso", &D3DRender::cm_hDepthOfField256 }
};
//
bool D3DRender::cm_bInitSpeedBlur = true;
float D3DRender::m_fAccumulationRatio = 0.75f;
Aurora::AuroraBlendModes D3DRender::nCurrentSrcBlendMode = (Aurora::AuroraBlendModes)-1;
Aurora::AuroraBlendModes D3DRender::nCurrentDstBlendMode = (Aurora::AuroraBlendModes)-1;
DWORD D3DRender::cm_dwCurrentTransformState = Aurora::TRANSFORM_MODELVIEW;
char* PVR_ConvertTwiddledToBMP8(unsigned int nWidth, unsigned int nHeight, const char* pData, bool bMipMaps);
unsigned short* PVR_ConvertTwiddledToBMP16(unsigned int nWidth, unsigned int nHeight, const char* pData, bool bMipMaps);
unsigned int* PVR_ConvertTwiddledToBMP32(unsigned int nWidth, unsigned int nHeight, const char* pData, bool bMipMaps);







List<IDirect3DVertexBuffer9*> D3DRender::cm_listVertexBuffers;
ImmRenderVTC D3DRender::m_irVTC;
ImmRenderVT D3DRender::m_irVT;
ImmRenderVT2 D3DRender::m_irVT2;
ImmRenderVT3 D3DRender::m_irVT3;
ImmRenderVT4 D3DRender::m_irVT4;
List<D3DVIEWPORT9> D3DRender::cm_listViewPortStack;
List<unsigned long> D3DRender::cm_listSquaresToRender;
List<AuroraShaderObject*> D3DRender::cm_listShaderObjects;
List<unsigned long> D3DRender::cm_D3DAttribStack;
List<IDirect3DBaseTexture9*> D3DRender::cm_listTextureList;
List<TextureInfo*> D3DRender::cm_listTextureInfo;
const int D3DRender::EXT_BGRA_BIT = 1 << 0;
const int D3DRender::ARB_MULTITEXTURE_BIT = 1 << 1;
const int D3DRender::EXT_TEXTURE_ENV_COMBINE_BIT = 1 << 2;
const int D3DRender::NV_REGISTER_COMBINERS_BIT = 1 << 3;
const int D3DRender::EXT_TEXTURE_CUBE_MAP_BIT = 1 << 4;
const int D3DRender::EXT_SECONDARY_COLOR_BIT = 1 << 6;
const int D3DRender::NV_VERTEX_PROGRAMS_BIT = 1 << 7;
const int D3DRender::EXT_TEXTURE_FILTER_ANISOTROPIC_BIT = 1 << 8;
const int D3DRender::NV_PIXEL_SHADERS_BIT = 1 << 10;
const int D3DRender::ARB_TEXTURE_COMPRESSION_BIT = 1 << 14;
const int D3DRender::ATIX_PN_TRIANGLES_BIT = 1 << 16;
const int D3DRender::EXT_TEXTURE_COMPRESSION_S3TC_BIT = 1 << 15;
const unsigned short D3DRender::D3D_POSITION_ENABLED = 0x01;
const unsigned short D3DRender::D3D_NORMAL_ENABLED = 0x02;
const unsigned short D3DRender::D3D_COLOR_ENABLED = 0x04;
const unsigned short D3DRender::D3D_TEX0_ENABLED = 0x08;
const unsigned short D3DRender::D3D_TEX1_ENABLED = 0x10;
const unsigned short D3DRender::D3D_TEX2_ENABLED = 0x20;
const unsigned short D3DRender::D3D_TEX3_ENABLED = 0x40;
const unsigned short D3DRender::D3D_SKINNED_ENABLED = 0x80;
// The device state each of the renderer's own enumerations stands for
const D3DRENDERSTATETYPE enableTranslationTable[] =
{
    D3DRS_ALPHABLENDENABLE, D3DRS_ALPHATESTENABLE, D3DRS_FOGENABLE, D3DRS_FORCE_DWORD, D3DRS_FORCE_DWORD,
    D3DRS_LIGHTING, D3DRS_FORCE_DWORD, D3DRS_FORCE_DWORD, D3DRS_FORCE_DWORD, D3DRS_FORCE_DWORD,
    D3DRS_STENCILENABLE, D3DRS_ZENABLE, D3DRS_FORCE_DWORD, D3DRS_NORMALIZENORMALS, D3DRS_FOGSTART,
    D3DRS_FOGEND, D3DRS_FOGDENSITY, D3DRS_FOGCOLOR, D3DRS_FORCE_DWORD
};
extern const DWORD texParamTargetTranslationTable[] =
{
    D3DRTYPE_FORCE_DWORD, D3DRTYPE_FORCE_DWORD, D3DCUBEMAP_FACE_POSITIVE_X, D3DCUBEMAP_FACE_NEGATIVE_X, D3DCUBEMAP_FACE_POSITIVE_Y,
    D3DCUBEMAP_FACE_NEGATIVE_Y, D3DCUBEMAP_FACE_POSITIVE_Z, D3DCUBEMAP_FACE_NEGATIVE_Z
};
const DWORD blendTranslationTable[] =
{
    D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA, D3DBLEND_ONE, D3DBLEND_ZERO,
    D3DBLEND_SRCCOLOR, D3DBLEND_DESTCOLOR, D3DBLEND_INVDESTALPHA, D3DBLEND_DESTALPHA
};
extern const DWORD transformTranslationTable[] = { D3DTS_VIEW, D3DTS_PROJECTION, D3DTS_WORLD };
const DWORD cmpTranslationTable[] =
{
    D3DCMP_NEVER, D3DCMP_LESS, D3DCMP_EQUAL, D3DCMP_LESSEQUAL,
    D3DCMP_GREATER, D3DCMP_NOTEQUAL, D3DCMP_GREATEREQUAL, D3DCMP_ALWAYS
};
extern const DWORD fogModeTranslationTable[] = { D3DFOG_LINEAR, D3DFOG_EXP, D3DFOG_EXP2 };
const DWORD cullTranslationTable[] = { D3DCULL_CCW, D3DCULL_CW };
const DWORD stencilOpTranslationTable[] =
{
    D3DSTENCILOP_KEEP, D3DSTENCILOP_ZERO, D3DSTENCILOP_REPLACE, D3DSTENCILOP_INCRSAT, D3DSTENCILOP_DECRSAT,
    D3DSTENCILOP_INVERT
};
const DWORD fillTranslationTable[] = { D3DFILL_POINT, D3DFILL_WIREFRAME, D3DFILL_SOLID };
extern const DWORD facingTranslationTable[] = { D3DCULL_CW, D3DCULL_CCW, D3DCULL_NONE };
const D3DPRIMITIVETYPE primTypeTranslationTable[] =
{
    D3DPT_POINTLIST, D3DPT_LINELIST, D3DPT_LINESTRIP, D3DPT_TRIANGLELIST, D3DPT_TRIANGLESTRIP,
    D3DPT_TRIANGLEFAN, D3DPT_TRIANGLELIST, D3DPT_TRIANGLESTRIP, D3DPT_TRIANGLEFAN, D3DPT_LINESTRIP
};
const D3DSAMPLERSTATETYPE texParamTranslationTable[] =
{
    D3DSAMP_ADDRESSU, D3DSAMP_ADDRESSV, D3DSAMP_MAGFILTER, D3DSAMP_MINFILTER, D3DSAMP_ADDRESSW
};
const D3DFORMAT textureFormatTranslationTable[] =
{
    D3DFMT_A8R8G8B8, D3DFMT_X8R8G8B8, D3DFMT_A8L8, D3DFMT_A8B8G8R8, D3DFMT_A8B8G8R8,
    D3DFMT_L8, D3DFMT_A8L8, D3DFMT_DXT1, D3DFMT_DXT5, D3DFMT_A4R4G4B4
};
// How near the edges of the arrow for a missing model show, in units of its scale
const float PLACEHOLDER_EDGE_DISTANCE = 15.0f;
extern const int multmatrix = 1;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

//
//
//
//
//
//
//
//
//
// PC 0x005C7C40
unsigned long AurDirectX::D3DUsageConvert(unsigned long nUsage)
{
    unsigned long nD3DUsage = 0;
    if (nUsage & AurDirectX::RequestPoolManager::POOL_DYNAMIC)
        nD3DUsage = D3DUSAGE_DYNAMIC;
    if (nUsage & AurDirectX::RequestPoolManager::POOL_NPATCHES)
        nD3DUsage |= D3DUSAGE_NPATCHES;
    if (nUsage & AurDirectX::RequestPoolManager::POOL_COLOR)
        nD3DUsage |= D3DUSAGE_WRITEONLY;
    if (nUsage & AurDirectX::RequestPoolManager::POOL_NO_DEVICE_BUFFER)
        nD3DUsage |= D3DUSAGE_DYNAMIC;
    return nD3DUsage;
}

// Dead code: not in the PC executable
unsigned long AurDirectX::D3DFormatConvert(unsigned long nFormat)
{
    unsigned long nFVF = 0;
    if (nFormat & POOL_FORMAT_COLOR)
        nFVF |= D3DFVF_DIFFUSE;
    if (nFormat & POOL_FORMAT_NORMAL)
        nFVF |= D3DFVF_NORMAL;
    if (nFormat & POOL_FORMAT_SPECULAR)
        nFVF |= D3DFVF_SPECULAR;
    if (nFormat & POOL_FORMAT_POSITION)
        nFVF |= D3DFVF_XYZ;
    if (nFormat & POOL_FORMAT_TEX1)
        nFVF |= D3DFVF_TEX1;
    if (nFormat & POOL_FORMAT_TEX2)
        nFVF |= D3DFVF_TEX2;
    if (nFormat & POOL_FORMAT_TEX3)
        nFVF |= D3DFVF_TEX3;
    return nFVF;
}

// Dead code: not in the PC executable
unsigned long AurDirectX::D3DLockModeConvert(unsigned long nLockMode)
{
    unsigned long nFlags = 0;
    if (nLockMode & D3DLOCK_READONLY)
        nFlags |= D3DLOCK_READONLY;
    if (nLockMode & D3DLOCK_NOSYSLOCK)
        nFlags |= D3DLOCK_NOSYSLOCK;
    if (nLockMode & D3DLOCK_NOOVERWRITE)
        nFlags |= D3DLOCK_NOOVERWRITE;
    if (nLockMode & D3DLOCK_DISCARD)
        nFlags |= D3DLOCK_DISCARD;
    return nFlags;
}

static void ClampLong(long& nValue, long nMinimum, long nMaximum)
{
    if (nValue < nMinimum)
        nValue = nMinimum;
    else if (nValue > nMaximum)
        nValue = nMaximum;
}

extern int counttrans;

extern bool g_LogRenderPaths;
int GetPrimitiveCount(Aurora::AuroraPrimitiveTypes nPrimitive, int nVertices);

// PC 0x005C7C70
int GetPrimitiveCount(Aurora::AuroraPrimitiveTypes nPrimitive, int nVertices)
{
    switch (nPrimitive)
    {
    case Aurora::PRIMITIVE_TRIANGLE_STRIP:
    case Aurora::PRIMITIVE_TRIANGLE_FAN:
        if (nVertices >= 3)
            return nVertices - 2;
        break;
    case Aurora::PRIMITIVE_TRIANGLES:
        return nVertices / 3;
    case Aurora::PRIMITIVE_POINTS:
        return nVertices;
    case Aurora::PRIMITIVE_LINES:
        return nVertices / 2;
    case Aurora::PRIMITIVE_LINE_STRIP:
        if (nVertices >= 2)
            return nVertices - 1;
        break;
    case Aurora::PRIMITIVE_QUADS:
        return nVertices / 4;
    }
    return 0;
}

//
// Dead code: not in the PC executable
void AurDirectX::LocalDXBox::Render(IDirect3DDevice9* pDevice, const Vector& vColor, float fAlpha)
{
    if (g_LogRenderPaths)
        RenderSystem::Log("  LocalDXBox::Render()\n");
    Dx9State::SetStreamSource(0, m_pVertexBuffer, 0, sizeof(Vector));
    D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF]->Enable();
    D3DRender::SetUpMatrixConstantsForShaders();
    D3DRender::cm_VertexProgramManager.SetFFDiffuseColor(vColor.m_fX, vColor.m_fY, vColor.m_fZ, fAlpha);
    pDevice->SetPixelShader(NULL);
    HRESULT hResult = pDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, LOCAL_BOX_VERTICES / 3);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}

// Dead code: not in the PC executable
AurDirectX::LocalDXBox::LocalDXBox(IDirect3DDevice9* pDevice)
{
    if (FAILED(pDevice->CreateVertexBuffer(LOCAL_BOX_VERTICES * sizeof(Vector), D3DUSAGE_WRITEONLY, D3DFVF_XYZ,
                                           D3DPOOL_DEFAULT, &m_pVertexBuffer, NULL)))
        return;
    Vector* pVertices;
    if (FAILED(m_pVertexBuffer->Lock(0, LOCAL_BOX_VERTICES * sizeof(Vector), (void**)&pVertices, 0)))
        return;
    pVertices[0] = Vector(0.0f, 0.0f, 0.0f);
    pVertices[1] = Vector(1.0f, 0.0f, 0.0f);
    pVertices[2] = Vector(0.0f, 0.0f, 1.0f);
    pVertices[3] = Vector(0.0f, 0.0f, 1.0f);
    pVertices[4] = Vector(1.0f, 0.0f, 0.0f);
    pVertices[5] = Vector(1.0f, 0.0f, 1.0f);
    pVertices[6] = Vector(0.0f, 0.0f, 0.0f);
    pVertices[7] = Vector(0.0f, 0.0f, 1.0f);
    pVertices[8] = Vector(0.0f, 1.0f, 0.0f);
    pVertices[9] = Vector(0.0f, 1.0f, 0.0f);
    pVertices[10] = Vector(0.0f, 0.0f, 1.0f);
    pVertices[11] = Vector(0.0f, 1.0f, 1.0f);
    pVertices[12] = Vector(0.0f, 1.0f, 0.0f);
    pVertices[13] = Vector(0.0f, 1.0f, 1.0f);
    pVertices[14] = Vector(1.0f, 1.0f, 0.0f);
    pVertices[15] = Vector(1.0f, 1.0f, 0.0f);
    pVertices[16] = Vector(0.0f, 1.0f, 1.0f);
    pVertices[17] = Vector(1.0f, 1.0f, 1.0f);
    pVertices[18] = Vector(1.0f, 0.0f, 0.0f);
    pVertices[19] = Vector(1.0f, 1.0f, 0.0f);
    pVertices[20] = Vector(1.0f, 0.0f, 1.0f);
    pVertices[21] = Vector(1.0f, 0.0f, 1.0f);
    pVertices[22] = Vector(1.0f, 1.0f, 0.0f);
    pVertices[23] = Vector(1.0f, 1.0f, 1.0f);
    pVertices[24] = Vector(1.0f, 0.0f, 0.0f);
    pVertices[25] = Vector(0.0f, 0.0f, 0.0f);
    pVertices[26] = Vector(0.0f, 1.0f, 0.0f);
    pVertices[27] = Vector(1.0f, 0.0f, 0.0f);
    pVertices[28] = Vector(0.0f, 1.0f, 0.0f);
    pVertices[29] = Vector(1.0f, 1.0f, 0.0f);
    pVertices[30] = Vector(0.0f, 1.0f, 1.0f);
    pVertices[31] = Vector(0.0f, 0.0f, 1.0f);
    pVertices[32] = Vector(1.0f, 0.0f, 1.0f);
    pVertices[33] = Vector(0.0f, 1.0f, 1.0f);
    pVertices[34] = Vector(1.0f, 0.0f, 1.0f);
    pVertices[35] = Vector(1.0f, 1.0f, 1.0f);
    m_pVertexBuffer->Unlock();
}

// Dead code: not in the PC executable
AurDirectX::LocalDXSphere::~LocalDXSphere()
{
    m_pVertexBuffer->Release();
}

// Dead code: not in the PC executable
void AurDirectX::LocalDXSphere::Render(IDirect3DDevice9* pDevice)
{
    if (g_LogRenderPaths)
        RenderSystem::Log("  LocalDXSphere::Render()\n");
    Dx9State::SetStreamSource(0, m_pVertexBuffer, 0, sizeof(RenderVertexVC));
    D3DRender::cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]->Enable();
    D3DRender::SetUpMatrixConstantsForShaders();
    pDevice->SetPixelShader(NULL);
    pDevice->DrawPrimitive(D3DPT_LINESTRIP, 0, LOCAL_SPHERE_VERTICES - 1);
}

// Dead code: not in the PC executable
AurDirectX::LocalDXSphere::LocalDXSphere(IDirect3DDevice9* pDevice, unsigned long nColor)
{
    RenderVertexVC aVertices[LOCAL_SPHERE_VERTICES];
    for (int i = 0; i < LOCAL_SPHERE_VERTICES; i++)
    {
        float fAngle = (float)(i * 2) * (D3DX_PI / (float)(LOCAL_SPHERE_VERTICES - 1));
        aVertices[i].position[0] = sinf(fAngle);
        aVertices[i].position[1] = cosf(fAngle);
        aVertices[i].position[2] = 0.0f;
        aVertices[i].color = nColor;
    }
    if (FAILED(pDevice->CreateVertexBuffer(sizeof(aVertices), D3DUSAGE_WRITEONLY, D3DFVF_XYZ | D3DFVF_DIFFUSE,
                                           D3DPOOL_DEFAULT, &m_pVertexBuffer, NULL)))
        return;
    void* pData;
    if (FAILED(m_pVertexBuffer->Lock(0, sizeof(aVertices), &pData, 0)))
        return;
    memcpy(pData, aVertices, sizeof(aVertices));
    m_pVertexBuffer->Unlock();
}

// PC 0x005CEB90
void D3DRender::SetViewPort(int nX, int nY, int nWidth, int nHeight)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    if (cm_lpd3dDevice)
    {
        D3DVIEWPORT9 viewport;
        memset(&viewport, 0, sizeof(viewport));
        viewport.X = nX;
        viewport.Y = nY;
        viewport.Width = nWidth;
        viewport.Height = nHeight;
        viewport.MinZ = 0.0f;
        viewport.MaxZ = 1.0f;
        cm_D3DViewPort = viewport;
        cm_lpd3dDevice->SetViewport(&viewport);
        Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
        Dx9State::SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
        Dx9State::SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
        Dx9State::SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
        cm_listViewPortStack.SetSize(0);
        cm_listViewPortStack.Add(viewport);
    }
}

void D3DRender::OnViewportChanged()
{
}

// PC 0x005CA3C0
void D3DRender::SetMultiSampleType(D3DMULTISAMPLE_TYPE nType)
{
    if (cm_nMultiSampleType != nType)
    {
        cm_nMultiSampleType = nType;
        SetVertexShaderScreenSpaceConstants();
    }
}

// Dead code: not in the PC executable
void D3DRender::SetVertexShaderScreenSpaceConstants()
{
}

// Dead code: not in the PC executable
float D3DRender::GetMaxDepth()
{
    return MAXIMUM_DEPTH;
}

void ViewportTransform(float& fX, float& fY, int* pGuiViewport, int* pViewport)
{
    float fScreenX = fX * pGuiViewport[VIEWPORT_WIDTH] + pGuiViewport[VIEWPORT_X];
    fX = (fScreenX - pViewport[VIEWPORT_X]) / pViewport[VIEWPORT_WIDTH];
    float fScreenY = fY * pGuiViewport[VIEWPORT_HEIGHT] + pGuiViewport[VIEWPORT_Y];
    fY = (fScreenY - pViewport[VIEWPORT_Y]) / pViewport[VIEWPORT_HEIGHT];
}

// PC 0x005C7CF0
void D3DRender::SetColor4f(float fRed, float fGreen, float fBlue, float fAlpha)
{
    cm_matDiffuseColor.r = fRed;
    cm_matDiffuseColor.g = fGreen;
    cm_matDiffuseColor.b = fBlue;
    cm_matDiffuseColor.a = fAlpha;
}
// PC 0x005C7D20
void D3DRender::SetColorv(float* pfColor)
{
    SetColor4f(pfColor[0], pfColor[1], pfColor[2], pfColor[3]);
}

inline DWORD F2DW(float fValue)
{
    return *((DWORD*)&fValue);
}

static unsigned long TranslatePoolFormat(unsigned long nFormat)
{
    unsigned long nFVF = 0;
    if (nFormat & POOL_FORMAT_COLOR)
        nFVF = D3DFVF_DIFFUSE;
    if (nFormat & POOL_FORMAT_NORMAL)
        nFVF |= D3DFVF_NORMAL;
    if (nFormat & POOL_FORMAT_SPECULAR)
        nFVF |= D3DFVF_SPECULAR;
    if (nFormat & POOL_FORMAT_POSITION)
        nFVF |= D3DFVF_XYZ;
    if (nFormat & POOL_FORMAT_TEX1)
        nFVF |= D3DFVF_TEX1;
    if (nFormat & POOL_FORMAT_TEX2)
        nFVF |= D3DFVF_TEX2;
    if (nFormat & POOL_FORMAT_TEX3)
        nFVF |= D3DFVF_TEX3;
    return nFVF;
}

// PC 0x005C7D50
void FloatsFromColorValue(float* pColor, unsigned long nColor)
{
    pColor[0] = (float)((nColor >> 16) & 0xff) * (1.0f / 255.0f);
    pColor[1] = (float)((nColor >> 8) & 0xff) * (1.0f / 255.0f);
    pColor[2] = (float)(nColor & 0xff) * (1.0f / 255.0f);
    pColor[3] = (float)(nColor >> 24) * (1.0f / 255.0f);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CED70
void D3DRender::DrawGuiElement(bool bVertexColor, void* pVertices, int nVertices, CBaseMaterial* pMaterial,
                               CAurTexture* pTexture, unsigned long nColor, IDirect3DTexture9* pD3DTexture)
{
    int aGuiViewport[4];
    D3DVIEWPORT9 viewport;
    int aViewport[4];
    HRESULT hResult = cm_lpd3dDevice->GetViewport(&viewport);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    aViewport[VIEWPORT_X] = viewport.X;
    aViewport[VIEWPORT_Y] = viewport.Y;
    aViewport[VIEWPORT_WIDTH] = viewport.Width;
    aViewport[VIEWPORT_HEIGHT] = viewport.Height;
    int nScreenHeight = g_nScreenHeight;
    aViewport[VIEWPORT_Y] = nScreenHeight - aViewport[VIEWPORT_Y] - aViewport[VIEWPORT_HEIGHT];
    if (AurGUIGlobals::cm_nCurrentViewport >= 0)
    {
        short nViewport = AurGUIGlobals::cm_nCurrentViewport;
        short* pViewport = AurGUIGlobals::cm_nViewportStack[nViewport];
        aGuiViewport[VIEWPORT_X] = pViewport[VIEWPORT_X];
        aGuiViewport[VIEWPORT_Y] = pViewport[VIEWPORT_Y];
        aGuiViewport[VIEWPORT_WIDTH] = pViewport[VIEWPORT_WIDTH];
        aGuiViewport[VIEWPORT_HEIGHT] = pViewport[VIEWPORT_HEIGHT];
        aGuiViewport[VIEWPORT_Y] = viewport.Height - aGuiViewport[VIEWPORT_HEIGHT] - aGuiViewport[VIEWPORT_Y];
    }
    else
    {
        aGuiViewport[VIEWPORT_X] = aViewport[VIEWPORT_X];
        aGuiViewport[VIEWPORT_Y] = aViewport[VIEWPORT_Y];
        aGuiViewport[VIEWPORT_WIDTH] = aViewport[VIEWPORT_WIDTH];
        aGuiViewport[VIEWPORT_HEIGHT] = aViewport[VIEWPORT_HEIGHT];
    }
    D3DXMATRIX* pWorld = cm_pWorldStack->GetTop();
    PushCurrentMatrix();
    LoadMatrixIdentity();
    SetUpMatrixConstantsForShaders();
    if (cm_bBrightenUseGamma)
    {
        // The gamma ramp brightens the whole screen: draw into a texture and undo it with the inverse curves.
        if (!GetFrameBufferTexturesLoaded())
        {
            PopCurrentMatrix();
            return;
        }
        float afVertices[GUI_STACK_VERTICES * 3];
        float* pTransformed;
        float* pAllocated = NULL;
        if (nVertices <= GUI_STACK_VERTICES)
            pTransformed = afVertices;
        else
            pTransformed = pAllocated = new float[nVertices * sizeof(Vector) / sizeof(float)];
        int nStride = bVertexColor ? sizeof(RenderVertexVTC) : sizeof(RenderVertexVT);
        IDirect3DSurface9* pSurface;
        IDirect3DSurface9* pRenderTarget;
        IDirect3DSurface9* pDepthSurface;
        cm_FrameBufTargetTexture->GetSurfaceLevel(0, &pSurface);
//
//
//

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        hResult = cm_lpd3dDevice->GetRenderTarget(0, &pRenderTarget);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        hResult = cm_lpd3dDevice->GetDepthStencilSurface(&pDepthSurface);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        hResult = cm_lpd3dDevice->SetRenderTarget(0, pSurface);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        pSurface->Release();

//
//
//
//
//
//
        bool bPowerOfTwo = false;
        int nWidth;
        int nHeight;
        if (pTexture == NULL && pMaterial == NULL && pD3DTexture == NULL)
        {
            cm_lpd3dDevice->SetTexture(0, NULL);
            cm_nD3DCurrentTID[0] = 0;
        }
        else
        {
            if (pD3DTexture != NULL)
            {
                hResult = cm_lpd3dDevice->SetTexture(0, pD3DTexture);
                RenderSystem::LogError(hResult, __FILE__, __LINE__);
                cm_nD3DCurrentTID[0] = 0;
            }
            else if (pTexture != NULL)
            {
                nWidth = pTexture->GetWidth();
                nHeight = pTexture->GetHeight();
                bPowerOfTwo = ((nWidth - 1) & nWidth) == 0 && ((nHeight - 1) & nHeight) == 0;
                pTexture->Bind();
            }
            else
            {
                pMaterial->BindTexture0();
                nWidth = pMaterial->m_pTexture0->GetWidth();
                nHeight = pMaterial->m_pTexture0->GetHeight();
                bPowerOfTwo = ((nWidth - 1) & nWidth) == 0 && ((nHeight - 1) & nHeight) == 0;
            }
            if (bPowerOfTwo)
            {
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
            }
            else
            {
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
            }
        }
//
//
//
//
//

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        hResult = cm_lpd3dDevice->SetPixelShader(NULL);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        if (bVertexColor)
        {
            cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
        }
        else
        {
            cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
            float afColor[4];
            FloatsFromColorValue(afColor, nColor);
            cm_VertexProgramManager.SetFFDiffuseColor(afColor[0], afColor[1], afColor[2], afColor[3]);
        }
        Dx9State::SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
        SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
        char* pInput = (char*)pVertices;
        for (int nVertex = 0; nVertex < nVertices; nVertex++)
        {
            float* pIn = (float*)(pInput + nVertex * nStride);
            pTransformed[nVertex * 3] = pIn[0] * pWorld->m[0][0] + pIn[1] * pWorld->m[1][0] + pWorld->m[3][0];
            pTransformed[nVertex * 3 + 1] = pIn[0] * pWorld->m[0][1] + pIn[1] * pWorld->m[1][1] + pWorld->m[3][1];
            ViewportTransform(pTransformed[nVertex * 3], pTransformed[nVertex * 3 + 1], aGuiViewport, aViewport);
//
        }
        OutputDebugString("LTI: D3DRender::DRawGuiElement() 1\n");

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        hResult = cm_lpd3dDevice->SetRenderTarget(0, pRenderTarget);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        hResult = cm_lpd3dDevice->SetDepthStencilSurface(pDepthSurface);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        pRenderTarget->Release();
        if (pDepthSurface)
            pDepthSurface->Release();
        Dx9State::SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
        if (pMaterial != NULL)
            pMaterial->SetGUIBlendingMode();
        else
            SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
        cm_lpd3dDevice->SetTexture(0, cm_FrameBufTargetTexture);
        cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetTexture(1, cm_pBrightenRedTexture);
        cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetTexture(2, cm_pBrightenGreenTexture);
        cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetTexture(3, cm_pBrightenBlueTexture);
        cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        cm_lpd3dDevice->SetPixelShader(cm_hOverbrightenShader);
        if (bVertexColor)
            cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
        cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
        RECT rcScissor;
        rcScissor.left = aGuiViewport[VIEWPORT_X];
        rcScissor.top = g_nScreenHeight - aGuiViewport[VIEWPORT_HEIGHT] - aGuiViewport[VIEWPORT_Y];
        rcScissor.right = aGuiViewport[VIEWPORT_X] + aGuiViewport[VIEWPORT_WIDTH];
        rcScissor.bottom = g_nScreenHeight - aGuiViewport[VIEWPORT_Y];
        ClampLong(rcScissor.left, 0, g_nScreenWidth);
        ClampLong(rcScissor.right, rcScissor.left, g_nScreenWidth);
        ClampLong(rcScissor.top, 0, g_nScreenHeight);
        ClampLong(rcScissor.bottom, rcScissor.top, g_nScreenHeight);
        Dx9State::SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);
        cm_lpd3dDevice->SetScissorRect(&rcScissor);
        OutputDebugString("LTI: D3DRender::DrawGuiElement() 2\n");
        Dx9State::SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        cm_lpd3dDevice->SetPixelShader(NULL);
        for (int nStage = 0; nStage < 4; nStage++)
        {
            cm_lpd3dDevice->SetTexture(nStage, NULL);
            cm_nD3DCurrentTID[nStage] = 0;
        }
        if (pMaterial != NULL)
            pMaterial->UnSetGUIBlendingMode();
        delete[] pAllocated;
    }
    else
    {
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        bool bPowerOfTwo = false;
        if (pTexture != NULL || pMaterial != NULL || pD3DTexture != NULL)
        {
            if (pD3DTexture != NULL)
            {
                cm_lpd3dDevice->SetTexture(0, pD3DTexture);
                cm_nD3DCurrentTID[0] = 0;
            }
            else if (pTexture != NULL)
            {
                int nWidth = pTexture->GetWidth();
                int nHeight = pTexture->GetHeight();
                bPowerOfTwo = ((nWidth - 1) & nWidth) == 0 && ((nHeight - 1) & nHeight) == 0;
                pTexture->Bind();
            }
            else
            {
                pMaterial->BindTexture0();
                int nWidth = pMaterial->m_pTexture0->GetWidth();
                int nHeight = pMaterial->m_pTexture0->GetHeight();
                bPowerOfTwo = ((nWidth - 1) & nWidth) == 0 && ((nHeight - 1) & nHeight) == 0;
            }
            bPowerOfTwo = bPowerOfTwo && bWrapThatGui;
            if (bPowerOfTwo)
            {
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
            }
            else
            {
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
            }
        }
        else
        {

            hResult = cm_lpd3dDevice->SetTexture(0, NULL);
            RenderSystem::LogError(hResult, __FILE__, __LINE__);
            cm_nD3DCurrentTID[0] = 0;
        }
        if (pMaterial != NULL)
            pMaterial->SetGUIBlendingMode();
        else
            SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
        RECT rcScissor;
        rcScissor.left = aGuiViewport[VIEWPORT_X];
        rcScissor.top = g_nScreenHeight - aGuiViewport[VIEWPORT_HEIGHT] - aGuiViewport[VIEWPORT_Y];
        rcScissor.right = aGuiViewport[VIEWPORT_X] + aGuiViewport[VIEWPORT_WIDTH];
        rcScissor.bottom = g_nScreenHeight - aGuiViewport[VIEWPORT_Y];
        ClampLong(rcScissor.left, 0, g_nScreenWidth);
        ClampLong(rcScissor.right, rcScissor.left, g_nScreenWidth);
        ClampLong(rcScissor.top, 0, g_nScreenHeight);
        ClampLong(rcScissor.bottom, rcScissor.top, g_nScreenHeight);
        Dx9State::SetRenderState(D3DRS_SCISSORTESTENABLE, TRUE);

//
//
//
//
//
//
//
//
//
//
//
//
        hResult = cm_lpd3dDevice->SetScissorRect(&rcScissor);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        hResult = cm_lpd3dDevice->SetPixelShader(NULL);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);

        IDirect3DVertexBuffer9* pBuffer;
        int nStride;
        if (bVertexColor)
        {
            cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
            pBuffer = lpVbVTC;
            nStride = sizeof(RenderVertexVTC);
        }
        else
        {
            cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
            float afColor[4];
            FloatsFromColorValue(afColor, nColor);
            cm_VertexProgramManager.SetFFDiffuseColor(afColor[0], afColor[1], afColor[2], afColor[3]);
            pBuffer = lpVbVT;
            nStride = sizeof(RenderVertexVT);
        }
        char* pBits;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
        hResult = pBuffer->Lock(0, 0, (void**)&pBits, D3DLOCK_DISCARD);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        // Each quad becomes two triangles.
        char* pOut = pBits;
        int i;
        for (i = 0; i < nVertices; i += 4)
        {
            memcpy(pOut, (char*)pVertices + i * nStride, 3 * nStride);
            pOut += 3 * nStride;
            memcpy(pOut, (char*)pVertices + i * nStride, nStride);
            pOut += nStride;
            memcpy(pOut, (char*)pVertices + (i + 2) * nStride, 2 * nStride);
            pOut += 2 * nStride;
        }
        float* pPosition = (float*)pBits;
//
        for (i = 0; i < nVertices * 3 / 2; i++)
        {
            D3DXVECTOR2 vPosition = *(D3DXVECTOR2*)pPosition;
            pPosition[0] = vPosition.x * pWorld->m[0][0] + vPosition.y * pWorld->m[1][0] + pWorld->m[3][0];
            pPosition[1] = vPosition.x * pWorld->m[0][1] + vPosition.y * pWorld->m[1][1] + pWorld->m[3][1];
            ViewportTransform(pPosition[0], pPosition[1], aGuiViewport, aViewport);
//
//
            pPosition = (float*)((char*)pPosition + nStride);
        }
        pBuffer->Unlock();
        Dx9State::SetStreamSource(0, pBuffer, 0, nStride);

//
//
//
//
//
//
//
//
//
//
//
//
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, nVertices / 2);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        Dx9State::SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
        if (pMaterial != NULL)
            pMaterial->UnSetGUIBlendingMode();
    }
    PopCurrentMatrix();
}

// Dead code: not in the PC executable
void D3DRender::DrawSphereBound(float fRadius, const Vector& vCenter, const Vector& vColor, float fScale, bool bBillboard)
{
    DWORD nOldCullMode = Dx9State::RenderStates[D3DRS_CULLMODE];
    Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    AurDirectX::LocalDXSphere sphere(cm_lpd3dDevice, D3DCOLOR_XRGB((int)(vColor.m_fX * 255.0f), (int)(vColor.m_fY * 255.0f), (int)(vColor.m_fZ * 255.0f)));
    PushCurrentMatrix();
    LoadMatrixIdentity();
    Translate(vCenter.m_fX, vCenter.m_fY, vCenter.m_fZ);
    float fSize = fRadius * fScale;
    Scale(fSize, fSize, fSize);
    cm_lpd3dDevice->SetTexture(0, NULL);
    cm_nD3DCurrentTID[0] = 0;
    sphere.Render(cm_lpd3dDevice);
    PopCurrentMatrix();
    Dx9State::SetRenderState(D3DRS_CULLMODE, nOldCullMode);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
void D3DRender::DrawPlaceHolder(float fScale, const Vector& vPosition, const Quaternion& qOrientation,
                                const Vector& vColor)
{
    static unsigned long nPool = AUR_POOL_NONE;
    AurDirectX::RequestPoolManager* pPoolManager = AurDirectX::RequestPoolManager::GetRef();
    int i;
    if (nPool == AUR_POOL_NONE)
    {
        // An arrow that lies flat, with a shaft that is bent twice under it
        Vector avArrow[7];
        Vector avBottom[7];
        Vector avTop[7];
        Vector avShaft[12];
        Vector avVertices[PLACEHOLDER_VERTICES];
        avArrow[0] = Vector(-0.1f, -0.5f, 0.0f);
        avArrow[1] = Vector(0.1f, -0.5f, 0.0f);
        avArrow[2] = Vector(0.1f, 0.25f, 0.0f);
        avArrow[3] = Vector(0.25f, 0.25f, 0.0f);
        avArrow[4] = Vector(0.0f, 0.5f, 0.0f);
        avArrow[5] = Vector(-0.25f, 0.25f, 0.0f);
        avArrow[6] = Vector(-0.1f, 0.25f, 0.0f);
        for (i = 0; i < 7; i++)
        {
            avBottom[i] = avArrow[i] - Vector(0.0f, 0.0f, 0.1f);
            avTop[i] = avArrow[i] + Vector(0.0f, 0.0f, 0.1f);
        }
        avShaft[0] = Vector(-0.05f, -0.05f, 0.0f);
        avShaft[1] = Vector(0.05f, -0.05f, 0.0f);
        avShaft[2] = Vector(0.05f, 0.05f, 0.0f);
        avShaft[3] = Vector(-0.05f, 0.05f, 0.0f);
        avShaft[4] = avShaft[0] + normalize(Vector(0.0f, -1.0f, 1.0f)) * 0.2f;
        avShaft[5] = avShaft[1] + normalize(Vector(0.0f, -1.0f, 1.0f)) * 0.2f;
        avShaft[6] = avShaft[5] + Vector(0.0f, 0.0f, 0.05f);
        avShaft[7] = avShaft[4] + Vector(0.0f, 0.0f, 0.05f);
        avShaft[8] = avShaft[4] + Vector(0.0f, -0.1f, 0.0f);
        avShaft[9] = avShaft[5] + Vector(0.0f, -0.1f, 0.0f);
        avShaft[10] = avShaft[6] + Vector(0.0f, -0.1f, 0.0f);
        avShaft[11] = avShaft[7] + Vector(0.0f, -0.1f, 0.0f);
        for (i = 0; i < 12; i++)
        {
            avShaft[i] = avShaft[i] + Vector(0.0f, -0.35f, 0.1f);
        }
        avVertices[0] = avBottom[0];
        avVertices[1] = avBottom[6];
        avVertices[2] = avBottom[1];
        avVertices[3] = avBottom[6];
        avVertices[4] = avBottom[2];
        avVertices[5] = avBottom[1];
        avVertices[6] = avBottom[5];
        avVertices[7] = avBottom[4];
        avVertices[8] = avBottom[3];
        avVertices[9] = avTop[0];
        avVertices[10] = avTop[1];
        avVertices[11] = avTop[6];
        avVertices[12] = avTop[6];
        avVertices[13] = avTop[1];
        avVertices[14] = avTop[2];
        avVertices[15] = avTop[5];
        avVertices[16] = avTop[3];
        avVertices[17] = avTop[4];
        avVertices[18] = avBottom[0];
        avVertices[19] = avTop[0];
        avVertices[20] = avTop[6];
        avVertices[21] = avTop[6];
        avVertices[22] = avBottom[6];
        avVertices[23] = avBottom[0];
        avVertices[24] = avBottom[6];
        avVertices[25] = avTop[6];
        avVertices[26] = avTop[5];
        avVertices[27] = avTop[5];
        avVertices[28] = avBottom[5];
        avVertices[29] = avBottom[6];
        avVertices[30] = avBottom[5];
        avVertices[31] = avTop[5];
        avVertices[32] = avTop[4];
        avVertices[33] = avTop[4];
        avVertices[34] = avBottom[4];
        avVertices[35] = avBottom[5];
        avVertices[36] = avBottom[1];
        avVertices[37] = avTop[2];
        avVertices[38] = avTop[1];
        avVertices[39] = avTop[2];
        avVertices[40] = avBottom[1];
        avVertices[41] = avBottom[2];
        avVertices[42] = avBottom[2];
        avVertices[43] = avTop[3];
        avVertices[44] = avTop[2];
        avVertices[45] = avTop[3];
        avVertices[46] = avBottom[2];
        avVertices[47] = avBottom[3];
        avVertices[48] = avBottom[3];
        avVertices[49] = avTop[4];
        avVertices[50] = avTop[3];
        avVertices[51] = avTop[4];
        avVertices[52] = avBottom[3];
        avVertices[53] = avBottom[4];
        avVertices[54] = avBottom[0];
        avVertices[55] = avBottom[1];
        avVertices[56] = avTop[1];
        avVertices[57] = avTop[1];
        avVertices[58] = avTop[0];
        avVertices[59] = avBottom[0];
        avVertices[60] = avShaft[0];
        avVertices[61] = avShaft[1];
        avVertices[62] = avShaft[5];
        avVertices[63] = avShaft[5];
        avVertices[64] = avShaft[4];
        avVertices[65] = avShaft[0];
        avVertices[66] = avShaft[4];
        avVertices[67] = avShaft[5];
        avVertices[68] = avShaft[9];
        avVertices[69] = avShaft[9];
        avVertices[70] = avShaft[8];
        avVertices[71] = avShaft[4];
        avVertices[72] = avShaft[2];
        avVertices[73] = avShaft[3];
        avVertices[74] = avShaft[7];
        avVertices[75] = avShaft[7];
        avVertices[76] = avShaft[6];
        avVertices[77] = avShaft[2];
        avVertices[78] = avShaft[6];
        avVertices[79] = avShaft[7];
        avVertices[80] = avShaft[11];
        avVertices[81] = avShaft[11];
        avVertices[82] = avShaft[10];
        avVertices[83] = avShaft[6];
        avVertices[84] = avShaft[3];
        avVertices[85] = avShaft[0];
        avVertices[86] = avShaft[4];
        avVertices[87] = avShaft[4];
        avVertices[88] = avShaft[7];
        avVertices[89] = avShaft[3];
        avVertices[90] = avShaft[4];
        avVertices[91] = avShaft[8];
        avVertices[92] = avShaft[11];
        avVertices[93] = avShaft[11];
        avVertices[94] = avShaft[7];
        avVertices[95] = avShaft[4];
        avVertices[96] = avShaft[2];
        avVertices[97] = avShaft[5];
        avVertices[98] = avShaft[1];
        avVertices[99] = avShaft[5];
        avVertices[100] = avShaft[2];
        avVertices[101] = avShaft[6];
        avVertices[102] = avShaft[5];
        avVertices[103] = avShaft[10];
        avVertices[104] = avShaft[9];
        avVertices[105] = avShaft[10];
        avVertices[106] = avShaft[5];
        avVertices[107] = avShaft[6];
        avVertices[108] = avShaft[8];
        avVertices[109] = avShaft[9];
        avVertices[110] = avShaft[10];
        avVertices[111] = avShaft[10];
        avVertices[112] = avShaft[11];
        avVertices[113] = avShaft[8];
        pPoolManager->RequestVertexPool(sizeof(avVertices), D3DUSAGE_DYNAMIC, D3DFVF_XYZ, &nPool, cm_lpd3dDevice);
        if (nPool != AUR_POOL_NONE)
        {
            memcpy(pPoolManager->LockPool(nPool, 0, 0, 0), avVertices, sizeof(avVertices));
            pPoolManager->UnlockPool(nPool);
        }
    }
    if (nPool != AUR_POOL_NONE)
    {
        bool bBright = magnitude(vColor) > 0.5f;
        DWORD nOldFillMode;
        cm_lpd3dDevice->GetRenderState(D3DRS_FILLMODE, &nOldFillMode);
        DWORD nOldCullMode = Dx9State::RenderStates[D3DRS_CULLMODE];
        PushCurrentMatrix();
        SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
        Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
        Transform(vPosition, qOrientation);
        Scale(fScale, fScale, fScale);
        D3DXVECTOR4 vOrigin(0.0f, 0.0f, 0.0f, 1.0f);
        SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
        D3DXMATRIX* pView = cm_pViewStack->GetTop();
        SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
        D3DXVec4Transform(&vOrigin, &vOrigin, cm_pWorldStack->GetTop());
        D3DXVec4Transform(&vOrigin, &vOrigin, pView);
        float fDistance = fabs(vOrigin.z);
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF]->Enable();
        SetUpMatrixConstantsForShaders();
        cm_lpd3dDevice->SetPixelShader(NULL);
        AurTextureGetNULL()->Bind();
        unsigned int nVertices = pPoolManager->GetPoolSize(nPool) / sizeof(Vector);
        IDirect3DVertexBuffer9* pVertexBuffer = pPoolManager->GetPool(nPool);
        if (g_LogRenderPaths)
            RenderSystem::Log("  DrawPlaceHolder()\n");
        Dx9State::SetStreamSource(0, pVertexBuffer, 0, sizeof(Vector));
        cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
        cm_VertexProgramManager.SetFFDiffuseColor(vColor.m_fX, vColor.m_fY, vColor.m_fZ, 1.0f);
        HRESULT hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, nVertices / 3);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);

        // The edges are drawn over it from nearby.
        if (fScale * PLACEHOLDER_EDGE_DISTANCE > fDistance)
        {
            cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
            float fLines = 1.0f;
            if (bBright)
                fLines = 0.0f;

            cm_VertexProgramManager.SetFFDiffuseColor(fLines, fLines, fLines, 1.0f);
            hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, nVertices / 3);
            RenderSystem::LogError(hResult, __FILE__, __LINE__);
        }
        PopCurrentMatrix();
        Dx9State::SetRenderState(D3DRS_CULLMODE, nOldCullMode);
        cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, nOldFillMode);
    }
}

// Dead code: not in the PC executable
void D3DRender::DrawAxisAlignedFrame(const Vector& vMinimum, const Vector& vMaximum, const Vector& vColor)
{
    static AurDirectX::LocalDXBox box(cm_lpd3dDevice);
    cm_lpd3dDevice->SetTexture(0, NULL);
    cm_nD3DCurrentTID[0] = 0;
    SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    PushCurrentMatrix();
    Translate(vMinimum.m_fX, vMinimum.m_fY, vMinimum.m_fZ);
    Scale(vMaximum.m_fX - vMinimum.m_fX, vMaximum.m_fY - vMinimum.m_fY, vMaximum.m_fZ - vMinimum.m_fZ);
    box.Render(cm_lpd3dDevice, vColor, 1.0f);
    PopCurrentMatrix();
}

// Dead code: not in the PC executable
void D3DRender::DrawHex(float fRadius, const Vector& vCenter, const Vector& vColor, float fAngle)
{
    static bool bCreated = false;
    static unsigned long nFanToken = 0;
    static RenderVertexVC* pvcFan = NULL;
    static unsigned long nEdgeToken = 0;
    static RenderVertexVC* pvcEdge = NULL;
    int i;
    if (!bCreated)
    {
        nFanToken = RequestPool(Aurora::POOL_VERTEX, HEX_FAN_VERTICES * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nFanToken);
        pvcFan = (RenderVertexVC*)LockPool(nFanToken, 0, 0, D3DLOCK_DISCARD);
        nEdgeToken = RequestPool(Aurora::POOL_VERTEX, HEX_EDGE_VERTICES * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nEdgeToken);
        pvcEdge = (RenderVertexVC*)LockPool(nEdgeToken, 0, 0, D3DLOCK_DISCARD);
        pvcFan[0].position[0] = 0.0f;
        pvcFan[0].position[1] = 0.0f;
        pvcEdge[0].position[0] = pvcFan[1].position[0] = 0.0f;
        pvcEdge[0].position[1] = pvcFan[1].position[1] = 1.0f;
        pvcEdge[1].position[0] = pvcFan[2].position[0] = 0.8660254f;
        pvcEdge[1].position[1] = pvcFan[2].position[1] = 0.5f;
        pvcEdge[2].position[0] = pvcFan[3].position[0] = 0.8660254f;
        pvcEdge[2].position[1] = pvcFan[3].position[1] = -0.5f;
        pvcEdge[3].position[0] = pvcFan[4].position[0] = 0.0f;
        pvcEdge[3].position[1] = pvcFan[4].position[1] = -1.0f;
        pvcEdge[4].position[0] = pvcFan[5].position[0] = -0.8660254f;
        pvcEdge[4].position[1] = pvcFan[5].position[1] = -0.5f;
        pvcEdge[5].position[0] = pvcFan[6].position[0] = -0.8660254f;
        pvcEdge[5].position[1] = pvcFan[6].position[1] = 0.5f;
        pvcEdge[6].position[0] = pvcFan[7].position[0] = 0.0f;
        pvcEdge[6].position[1] = pvcFan[7].position[1] = 1.0f;
        for (i = 0; i < HEX_EDGE_VERTICES; i++)
        {
            pvcFan[i].position[2] = 0.0f;
            pvcEdge[i].position[2] = 0.0f;
            pvcEdge[i].color = HEX_EDGE_COLOR;
        }
        pvcFan[i].position[2] = 0.0f;
        UnlockPool(nFanToken);
        UnlockPool(nEdgeToken);
        bCreated = true;
    }

    pvcFan = (RenderVertexVC*)LockPool(nFanToken, 0, 0, D3DLOCK_DISCARD);
    for (i = 0; i < HEX_FAN_VERTICES; i++)
    {
        pvcFan[i].color = 0xFF000000 | ((DWORD)(vColor.m_fX * 255.0f) << 16) | ((DWORD)(vColor.m_fY * 255.0f) << 8) | (DWORD)(vColor.m_fZ * 255.0f);
    }
    cm_lpd3dDevice->SetPixelShader(NULL);
    UnlockPool(nFanToken);

    SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    PushCurrentMatrix();
    LoadMatrixIdentity();
    Translate(vCenter.m_fX, vCenter.m_fY, vCenter.m_fZ);
    Rotate(fAngle, 0.0f, 0.0f, 1.0f);
    Scale(fRadius, fRadius, fRadius);
    RenderObjectsVC(Aurora::PRIMITIVE_TRIANGLE_FAN, nFanToken, HEX_FAN_VERTICES);
    RenderObjectsVC(Aurora::PRIMITIVE_LINE_STRIP, nEdgeToken, HEX_EDGE_VERTICES);
    PopCurrentMatrix();
}

// PC 0x005C7DF0
void D3DRender::Transform(const Vector& vPosition, const Quaternion& qOrientation)
{
    ++counttrans;
    static D3DXMATRIX matMult;
    MakeMatrix4x4((float*)&matMult, vPosition, qOrientation);
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->MultMatrixLocal(&matMult);
        break;
    case Aurora::TRANSFORM_MODELVIEW:
        cm_pWorldStack->MultMatrixLocal(&matMult);
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->MultMatrixLocal(&matMult);
        break;
    }
}

// PC 0x005CFDA0
void D3DRender::DrawCylinder(float fRadius, const Vector& vStart, const Vector& vEnd, const Vector& vColor,
                             Aurora::AuroraFillModes nFillMode)
{
    static BOOL bCreated = FALSE;
    static unsigned long nCylinderVertexToken = 0;
    static RenderVertexVC* pvcCylinderRenderVerts = NULL;
    List<Vector> lstCircle;
    int i;
    if (!bCreated)
    {
        // The wall is made once: a circle of six parts, drawn at seven heights.
        RequestPool(Aurora::POOL_VERTEX, CYLINDER_VERTICES * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nCylinderVertexToken);
        pvcCylinderRenderVerts = (RenderVertexVC*)LockPool(nCylinderVertexToken, 0, 0, D3DLOCK_DISCARD);
        for (i = 0; i < CYLINDER_PARTS + 1; i++)
        {
            Matrix mTurn(Vector(cos(((float)i / (float)CYLINDER_PARTS) * TWO_PI), -sin(((float)i / (float)CYLINDER_PARTS) * TWO_PI), 0.0f), Vector(sin(((float)i / (float)CYLINDER_PARTS) * TWO_PI), cos(((float)i / (float)CYLINDER_PARTS) * TWO_PI), 0.0f),
                                 Vector(0.0f, 0.0f, 1.0f));
            lstCircle.Add(mTurn * Vector(0.0f, 1.0f, 0.0f));
        }
        int nVertex = 0;
        for (i = 0; i < CYLINDER_PARTS; i++)
        {
            int nSides = lstCircle.GetSize() - 1;
            for (int j = 0; j < nSides; j++)
            {
                pvcCylinderRenderVerts[nVertex].position[0] = lstCircle[j].m_fX;
                pvcCylinderRenderVerts[nVertex].position[1] = lstCircle[j].m_fY;
                pvcCylinderRenderVerts[nVertex].position[2] = (float)i / (float)CYLINDER_PARTS;
                nVertex++;
                pvcCylinderRenderVerts[nVertex].position[0] = lstCircle[j].m_fX;
                pvcCylinderRenderVerts[nVertex].position[1] = lstCircle[j].m_fY;
                pvcCylinderRenderVerts[nVertex].position[2] = (float)(i + 1) / (float)CYLINDER_PARTS;
                nVertex++;
                pvcCylinderRenderVerts[nVertex].position[0] = lstCircle[j + 1].m_fX;
                pvcCylinderRenderVerts[nVertex].position[1] = lstCircle[j + 1].m_fY;
                pvcCylinderRenderVerts[nVertex].position[2] = (float)i / (float)CYLINDER_PARTS;
                nVertex++;
                pvcCylinderRenderVerts[nVertex].position[0] = lstCircle[j + 1].m_fX;
                pvcCylinderRenderVerts[nVertex].position[1] = lstCircle[j + 1].m_fY;
                pvcCylinderRenderVerts[nVertex].position[2] = (float)i / (float)CYLINDER_PARTS;
                nVertex++;
                pvcCylinderRenderVerts[nVertex].position[0] = lstCircle[j].m_fX;
                pvcCylinderRenderVerts[nVertex].position[1] = lstCircle[j].m_fY;
                pvcCylinderRenderVerts[nVertex].position[2] = (float)(i + 1) / (float)CYLINDER_PARTS;
                nVertex++;
                pvcCylinderRenderVerts[nVertex].position[0] = lstCircle[j + 1].m_fX;
                pvcCylinderRenderVerts[nVertex].position[1] = lstCircle[j + 1].m_fY;
                pvcCylinderRenderVerts[nVertex].position[2] = (float)(i + 1) / (float)CYLINDER_PARTS;
                nVertex++;
            }
        }
        UnlockPool(nCylinderVertexToken);
        bCreated = TRUE;
    }

    DWORD nOldFillMode;
    cm_lpd3dDevice->GetRenderState(D3DRS_FILLMODE, &nOldFillMode);
    D3DRENDERSTATETYPE eState = D3DRS_CULLMODE;
    DWORD nOldCullMode = Dx9State::RenderStates[eState];
    if (nFillMode == Aurora::FILL_LINE)
        cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
    else
        cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    Dx9State::SetRenderState(eState, D3DCULL_NONE);
    cm_lpd3dDevice->SetPixelShader(NULL);
    AurTextureGetNULL()->Bind();
    SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    pvcCylinderRenderVerts = (RenderVertexVC*)LockPool(nCylinderVertexToken, 0, 0, D3DLOCK_DISCARD);
    for (i = 0; i < CYLINDER_VERTICES; i++)
    {
        int nColor = (((0xFFFFFF00 | (int)(vColor.m_fX * 255.0f)) << 8 | (int)(vColor.m_fY * 255.0f)) << 8) | (int)(vColor.m_fZ * 255.0f);
        pvcCylinderRenderVerts[i].color = nColor;
    }
    UnlockPool(nCylinderVertexToken);

    PushCurrentMatrix();
    LoadMatrixIdentity();
    Translate(vStart.m_fX, vStart.m_fY, vStart.m_fZ);
    Vector vDirection = vEnd - vStart;
    vDirection = normalize(vDirection);
    Vector vAxis = cross(Vector(0.0f, 0.0f, 1.0f), vDirection);
    float fCosine = vDirection * zaxis;
    if (fabs(1.0f - fCosine) > 0.00001f)
    {
        // Turn the axis into the direction, then turn the seam back to where it was.
        float fAngle = acos(fCosine);
        Rotate(fAngle, vAxis.m_fX, vAxis.m_fY, vAxis.m_fZ);
        Vector vSeam = Quaternion(vAxis, fAngle) * xaxis;
        float fSeam = atan2(vSeam.m_fY, vSeam.m_fX);
        Rotate(fSeam, 0.0f, 0.0f, 1.0f);
    }
    Scale(fRadius, fRadius, magnitude(vEnd - vStart));
    RenderObjectsVC(Aurora::PRIMITIVE_TRIANGLES, nCylinderVertexToken, CYLINDER_VERTICES);
    PopCurrentMatrix();
    cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, nOldFillMode);
    Dx9State::SetRenderState(eState, nOldCullMode);
}

// PC 0x005D05F0
void D3DRender::DrawSphere(float fRadius, const Vector& vCenter, const Vector& vColor, Aurora::AuroraFillModes nFillMode)
{
    static BOOL bCreated = FALSE;
    static unsigned long nSphereVertexToken = 0;
    static RenderVertexVC* pvcSphereRenderVerts = NULL;
    List<Vector> lstVertices;
    int i;
    if (!bCreated)
    {
        // A cube with three by three squares on each face, blown up to a sphere.
        RequestPool(Aurora::POOL_VERTEX, SPHERE_VERTICES * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nSphereVertexToken);
        pvcSphereRenderVerts = (RenderVertexVC*)LockPool(nSphereVertexToken, 0, 0, D3DLOCK_DISCARD);
        for (i = 0; i < SPHERE_PARTS; i++)
        {
            for (int j = 0; j < SPHERE_PARTS; j++)
            {
                Vector vCorner((float)j / (float)SPHERE_PARTS - 0.5f, (float)i / (float)SPHERE_PARTS - 0.5f, 0.0f);
                Vector vNext((float)(j + 1) / (float)SPHERE_PARTS - 0.5f, (float)i / (float)SPHERE_PARTS - 0.5f, 0.0f);
                Vector vAbove((float)j / (float)SPHERE_PARTS - 0.5f, (float)(i + 1) / (float)SPHERE_PARTS - 0.5f, 0.0f);
                Vector vOpposite((float)(j + 1) / (float)SPHERE_PARTS - 0.5f, (float)(i + 1) / (float)SPHERE_PARTS - 0.5f, 0.0f);
                Vector vPoint = vCorner;
                vPoint.m_fZ = 0.5f;
                lstVertices.Add(vPoint);
                vPoint = vAbove;
                vPoint.m_fZ = 0.5f;
                lstVertices.Add(vPoint);
                vPoint = vNext;
                vPoint.m_fZ = 0.5f;
                lstVertices.Add(vPoint);
                vPoint = vAbove;
                vPoint.m_fZ = 0.5f;
                lstVertices.Add(vPoint);
                vPoint = vNext;
                vPoint.m_fZ = 0.5f;
                lstVertices.Add(vPoint);
                vPoint = vOpposite;
                vPoint.m_fZ = 0.5f;
                lstVertices.Add(vPoint);
                vPoint = vCorner;
                vPoint.m_fZ = -0.5f;
                lstVertices.Add(vPoint);
                vPoint = vAbove;
                vPoint.m_fZ = -0.5f;
                lstVertices.Add(vPoint);
                vPoint = vNext;
                vPoint.m_fZ = -0.5f;
                lstVertices.Add(vPoint);
                vPoint = vAbove;
                vPoint.m_fZ = -0.5f;
                lstVertices.Add(vPoint);
                vPoint = vNext;
                vPoint.m_fZ = -0.5f;
                lstVertices.Add(vPoint);
                vPoint = vOpposite;
                vPoint.m_fZ = -0.5f;
                lstVertices.Add(vPoint);
                vPoint.m_fX = 0.5f;
                vPoint.m_fY = vCorner.m_fY;
                vPoint.m_fZ = vCorner.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = 0.5f;
                vPoint.m_fY = vAbove.m_fY;
                vPoint.m_fZ = vAbove.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = 0.5f;
                vPoint.m_fY = vNext.m_fY;
                vPoint.m_fZ = vNext.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = 0.5f;
                vPoint.m_fY = vAbove.m_fY;
                vPoint.m_fZ = vAbove.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = 0.5f;
                vPoint.m_fY = vNext.m_fY;
                vPoint.m_fZ = vNext.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = 0.5f;
                vPoint.m_fY = vOpposite.m_fY;
                vPoint.m_fZ = vOpposite.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = -0.5f;
                vPoint.m_fY = vCorner.m_fY;
                vPoint.m_fZ = vCorner.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = -0.5f;
                vPoint.m_fY = vAbove.m_fY;
                vPoint.m_fZ = vAbove.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = -0.5f;
                vPoint.m_fY = vNext.m_fY;
                vPoint.m_fZ = vNext.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = -0.5f;
                vPoint.m_fY = vAbove.m_fY;
                vPoint.m_fZ = vAbove.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = -0.5f;
                vPoint.m_fY = vNext.m_fY;
                vPoint.m_fZ = vNext.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = -0.5f;
                vPoint.m_fY = vOpposite.m_fY;
                vPoint.m_fZ = vOpposite.m_fX;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vCorner.m_fX;
                vPoint.m_fY = 0.5f;
                vPoint.m_fZ = vCorner.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vAbove.m_fX;
                vPoint.m_fY = 0.5f;
                vPoint.m_fZ = vAbove.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vNext.m_fX;
                vPoint.m_fY = 0.5f;
                vPoint.m_fZ = vNext.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vAbove.m_fX;
                vPoint.m_fY = 0.5f;
                vPoint.m_fZ = vAbove.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vNext.m_fX;
                vPoint.m_fY = 0.5f;
                vPoint.m_fZ = vNext.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vOpposite.m_fX;
                vPoint.m_fY = 0.5f;
                vPoint.m_fZ = vOpposite.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vCorner.m_fX;
                vPoint.m_fY = -0.5f;
                vPoint.m_fZ = vCorner.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vAbove.m_fX;
                vPoint.m_fY = -0.5f;
                vPoint.m_fZ = vAbove.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vNext.m_fX;
                vPoint.m_fY = -0.5f;
                vPoint.m_fZ = vNext.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vAbove.m_fX;
                vPoint.m_fY = -0.5f;
                vPoint.m_fZ = vAbove.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vNext.m_fX;
                vPoint.m_fY = -0.5f;
                vPoint.m_fZ = vNext.m_fY;
                lstVertices.Add(vPoint);
                vPoint.m_fX = vOpposite.m_fX;
                vPoint.m_fY = -0.5f;
                vPoint.m_fZ = vOpposite.m_fY;
                lstVertices.Add(vPoint);
            }
        }
        for (i = 0; i < lstVertices.GetSize(); i++)
        {
            lstVertices[i] = normalize(lstVertices[i]);
            pvcSphereRenderVerts[i].position[0] = lstVertices[i].m_fX;
            pvcSphereRenderVerts[i].position[1] = lstVertices[i].m_fY;
            pvcSphereRenderVerts[i].position[2] = lstVertices[i].m_fZ;
        }
        UnlockPool(nSphereVertexToken);
        bCreated = TRUE;
    }

    DWORD nOldFillMode;
    cm_lpd3dDevice->GetRenderState(D3DRS_FILLMODE, &nOldFillMode);
    DWORD nOldCullMode = Dx9State::RenderStates[D3DRS_CULLMODE];
    if (nFillMode == Aurora::FILL_LINE)
        cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
    else
        cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    Dx9State::SetRenderState(D3DRS_FILLMODE, fillTranslationTable[nFillMode]);
    cm_lpd3dDevice->SetPixelShader(NULL);
    AurTextureGetNULL()->Bind();
    SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    pvcSphereRenderVerts = (RenderVertexVC*)LockPool(nSphereVertexToken, 0, 0, D3DLOCK_DISCARD);
    for (i = 0; i < SPHERE_VERTICES; i++)
    {
        pvcSphereRenderVerts[i].color = (((0xFFFFFF00 | (int)(vColor.m_fX * 255.0f)) << 8 | (int)(vColor.m_fY * 255.0f)) << 8) | (int)(vColor.m_fZ * 255.0f);
    }
    UnlockPool(nSphereVertexToken);

    PushCurrentMatrix();
    LoadMatrixIdentity();
    Translate(vCenter.m_fX, vCenter.m_fY, vCenter.m_fZ);
    Scale(fRadius, fRadius, fRadius);
    RenderObjectsVC(Aurora::PRIMITIVE_TRIANGLES, nSphereVertexToken, SPHERE_VERTICES);
    PopCurrentMatrix();
    cm_lpd3dDevice->SetRenderState(D3DRS_FILLMODE, nOldFillMode);
    Dx9State::SetRenderState(D3DRS_CULLMODE, nOldCullMode);
}

//
VertexProgramManager D3DRender::cm_VertexProgramManager;

// PC 0x005C7E70
unsigned long D3DRender::RequestPool(Aurora::AuroraBufferRequestType nType, unsigned long nSize, int nUsage, int nFlags, unsigned long* pnPool)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    if (nType == Aurora::POOL_VERTEX)
    {
        manRef->RequestVertexPool(nSize, nUsage, TranslatePoolFormat(nFlags), pnPool,
                                  cm_lpd3dDevice);
    }
    else
    {
        manRef->RequestIndexPool(nSize, nUsage, D3DFMT_INDEX16, pnPool, cm_lpd3dDevice);
    }
    return *pnPool;
}
// PC 0x005C7F70
void* D3DRender::LockPool(unsigned long nPool, unsigned long nOffset, unsigned long nSize, unsigned long nFlags)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    return manRef->LockPool(nPool, nOffset, nSize, nFlags);
}

// Dead code: not in the PC executable
unsigned long D3DRender::InsertVertexBufferIntoPool(void* pBuffer, int nSize)
{
    return INVALID_POOL;
}

// Dead code: not in the PC executable
unsigned long D3DRender::InsertIndexBufferIntoPool(void* pBuffer, int nSize)
{
    return INVALID_POOL;
}

// PC 0x005C7FE0
IDirect3DVertexBuffer9* D3DRender::GetPool(unsigned long nPool)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    return manRef->GetPool(nPool);
}
// PC 0x005C8040
void D3DRender::UnlockPool(unsigned long nPool)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    manRef->UnlockPool(nPool);
}
// PC 0x005C80A0
void D3DRender::DeletePool(unsigned long nPool)
{
    if (nPool != INVALID_POOL)
    {
        static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
        manRef->DeletePool(nPool);
    }
}

// PC 0x005CA3E0
void D3DRender::ShutdownPool()
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    manRef->ShutdownPool();
    if (AurDirectX::RequestPoolManager::g_pRequestPoolManager != NULL)
    {
        delete AurDirectX::RequestPoolManager::g_pRequestPoolManager;
        AurDirectX::RequestPoolManager::g_pRequestPoolManager = NULL;
    }
}

// PC 0x005C8110
bool D3DRender::ResizePool(unsigned long nPool, unsigned long nSize)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    return manRef->ResizePool(nPool, nSize, cm_lpd3dDevice);
}
// PC 0x005C8180
HRESULT D3DRender::SetQuadIndexBuffer(int nQuads)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    int nCount = nQuads;
    if (nCount <= MIN_QUAD_INDEX_COUNT)
        nCount = MIN_QUAD_INDEX_COUNT;
    unsigned long nSize = nCount * 6 * sizeof(unsigned short);
    if (m_nQuadIndexToken == INVALID_POOL || manRef->GetPoolSize(m_nQuadIndexToken) < nSize)
    {
        if (m_nQuadIndexToken == INVALID_POOL)
        {
            manRef->RequestIndexPool(nSize, AurDirectX::RequestPoolManager::POOL_COLOR, D3DFMT_INDEX16,
                                     &m_nQuadIndexToken, cm_lpd3dDevice);
        }
        else
        {
            manRef->ResizePool(m_nQuadIndexToken, nSize, cm_lpd3dDevice);
        }
        unsigned short* pIndices = (unsigned short*)manRef->LockPool(m_nQuadIndexToken, 0, 0, 0);
        for (int i = 0; i < nCount; i++)
        {
            *pIndices++ = i * 4;
            *pIndices++ = i * 4 + 1;
            *pIndices++ = i * 4 + 2;
            *pIndices++ = i * 4;
            *pIndices++ = i * 4 + 2;
            *pIndices++ = i * 4 + 3;
        }
        manRef->UnlockPool(m_nQuadIndexToken);
    }
    IDirect3DIndexBuffer9* pIndexBuffer = (IDirect3DIndexBuffer9*)manRef->GetPool(m_nQuadIndexToken);
    return cm_lpd3dDevice->SetIndices(pIndexBuffer);
}

// Dead code: not in the PC executable
void D3DRender::RenderObjectsVTCUP(Aurora::AuroraPrimitiveTypes nType, RenderVertexVTC* pVertices, int nCount)
{
    if (nCount > MAX_QUAD_VERTICES)
        nCount = MAX_QUAD_VERTICES;
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
    SetUpMatrixConstantsForShaders();
    cm_lpd3dDevice->SetPixelShader(NULL);
    int nPrimitives = GetPrimitiveCount(nType, nCount);
    if (nPrimitives > 0)
    {
        if (g_LogRenderPaths)
            RenderSystem::Log("  RenderObjectsVTCUP()\n");
        cm_lpd3dDevice->DrawPrimitiveUP(primTypeTranslationTable[nType], nPrimitives, pVertices, sizeof(RenderVertexVTC));
    }
}

// Dead code: not in the PC executable
void D3DRender::RenderObjectsVTC(Aurora::AuroraPrimitiveTypes nType, unsigned long nPool, int nCount)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    if (nCount > MAX_QUAD_VERTICES)
        nCount = MAX_QUAD_VERTICES;
    manRef->UnlockPool(nPool);
    IDirect3DVertexBuffer9* pVertexBuffer = manRef->GetPool(nPool);
    if (g_LogRenderPaths)
        RenderSystem::Log("  RenderObjectsVTC()\n");
    Dx9State::SetStreamSource(0, pVertexBuffer, 0, sizeof(RenderVertexVTC));
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
    SetUpMatrixConstantsForShaders();
    int nPrimitives = GetPrimitiveCount(nType, nCount);
    if (nPrimitives > 0)
        cm_lpd3dDevice->DrawPrimitive(primTypeTranslationTable[nType], 0, nPrimitives);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
void D3DRender::RenderObjectsVTCQuadOffset(unsigned long nPool, int nVertices, unsigned long nOffset)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    if (nVertices != 0)
    {
        Dx9State::SetStreamSource(0, manRef->GetPool(nPool), nOffset, sizeof(RenderVertexVTC));
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
        SetUpMatrixConstantsForShaders();
        SetQuadIndexBuffer(nVertices / 4);
        HRESULT hResult = cm_lpd3dDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nVertices, 0, nVertices / 2);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CA470
void D3DRender::RenderObjectsVTCQuad(unsigned long nPool, int nVertices)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    if (nVertices != 0)
    {
        manRef->UnlockPool(nPool);
        Dx9State::SetStreamSource(0, manRef->GetPool(nPool), 0, sizeof(RenderVertexVTC));
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
        SetUpMatrixConstantsForShaders();
        if (nVertices > MAX_QUAD_VERTICES)
            nVertices = MAX_QUAD_VERTICES;
        if (g_LogRenderPaths)
            RenderSystem::Log("  RenderObjectsVTCQuad()\n");
        SetQuadIndexBuffer(nVertices / 4);
        HRESULT hResult = cm_lpd3dDevice->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 0, nVertices, 0, nVertices / 2);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }
}

//
//
//
//
//
//
//
//

// PC 0x005CA5A0
void D3DRender::RenderObjectsVTCQuadUP(RenderVertexVTC* pVertices, int nVertices)
{
    static unsigned short qInd[MAX_QUAD_VERTICES * 6 / 4];
    if (nVertices != 0)
    {
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
        SetUpMatrixConstantsForShaders();
        if (nVertices > MAX_QUAD_VERTICES)
            nVertices = MAX_QUAD_VERTICES;
        unsigned short nIndex = 0;
        for (unsigned short nVertex = 0; nVertex < (unsigned short)nVertices; nVertex += 4)
        {
            qInd[nIndex] = nVertex;
            qInd[nIndex + 1] = nVertex + 1;
            qInd[nIndex + 2] = nVertex + 2;
            qInd[nIndex + 3] = nVertex;
            qInd[nIndex + 4] = nVertex + 2;
            qInd[nIndex + 5] = nVertex + 3;
            nIndex += 6;
        }
        HRESULT hResult = cm_lpd3dDevice->DrawIndexedPrimitiveUP(D3DPT_TRIANGLELIST, 0, nVertices, nVertices / 2, qInd,
                                                                 D3DFMT_INDEX16, pVertices, sizeof(RenderVertexVTC));
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }
}

// Dead code: not in the PC executable
void D3DRender::CreateTextureImageRaw(Aurora::AuroraTexParamTargets nTarget, int nLevel, int nComponents, int nWidth,
                                      int nHeight, int nBorder, Aurora::AuroraTextureFormats nFormat,
                                      const void* pImage)
{
    IDirect3DTexture9* pTexture;
    cm_lpd3dDevice->CreateTexture(nWidth, nHeight, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &pTexture, NULL);
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pTexture;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_pCurrentProcessingTexture = pTexture;
    cm_pCurrentProcessingTextureInfo->m_nComponents = 4;
    IDirect3DSurface9* pSurface;
    pTexture->GetSurfaceLevel(0, &pSurface);
    D3DLOCKED_RECT lock;
    pSurface->LockRect(&lock, NULL, 0);
    CopyTextureToTextureMemory(pImage, &lock, nWidth, nHeight, nFormat);
    pSurface->UnlockRect();
    pSurface->Release();
}

// PC 0x005C82D0
void D3DRender::CopyTextureToTextureMemory(const void* pImage, D3DLOCKED_RECT* pLock, int nWidth, int nHeight,
                                           Aurora::AuroraTextureFormats nFormat)
{
    char szMessage[256];
    const unsigned char* pSource = (const unsigned char*)pImage;
    if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE)
    {
        int nBytes = 1;
        for (int y = 0; y < nHeight; y++)
        {
            memcpy((unsigned char*)pLock->pBits + y * pLock->Pitch, pSource + y * nWidth * nBytes, nWidth * nBytes);
        }
    }
    else if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA)
    {
        int nBytes = 2;
        for (int y = 0; y < nHeight; y++)
        {
            memcpy((unsigned char*)pLock->pBits + y * pLock->Pitch, pSource + y * nWidth * nBytes, nWidth * nBytes);
        }
    }
    else if (nFormat == Aurora::TEXTURE_FORMAT_RGBA)
    {
        int nBytes = 4;
        for (int y = 0; y < nHeight; y++)
        {
            memcpy((unsigned char*)pLock->pBits + y * pLock->Pitch, pSource + y * nWidth * nBytes, nWidth * nBytes);
        }
    }
    else if (nFormat == Aurora::TEXTURE_FORMAT_BGRA)
    {
        for (int y = 0; y < nHeight; y++)
        {
            for (int x = 0; x < nWidth; x++)
            {
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4] = pSource[(y * nWidth + x) * 4 + 2];
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4 + 1] = pSource[(y * nWidth + x) * 4 + 1];
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4 + 2] = pSource[(y * nWidth + x) * 4];
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4 + 3] = pSource[(y * nWidth + x) * 4 + 3];
            }
        }
    }
    else if (nFormat == Aurora::TEXTURE_FORMAT_RGB)
    {
        for (int y = 0; y < nHeight; y++)
        {
            for (int x = 0; x < nWidth; x++)
            {
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4] = pSource[(y * nWidth + x) * 3];
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4 + 1] = pSource[(y * nWidth + x) * 3 + 1];
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4 + 2] = pSource[(y * nWidth + x) * 3 + 2];
                ((unsigned char*)pLock->pBits)[y * pLock->Pitch + x * 4 + 3] = 0xFF;
            }
        }
    }
    else
    {
        safesprintf(szMessage, 256, "texture format: %d not implemented", nFormat);
    }
}

// Dead code: not in the PC executable
void D3DRender::FillDeviceTextureMipMapLevel(Aurora::AuroraTexParamTargets nTarget, int nLevel, int nWidth,
                                             int nHeight, Aurora::AuroraTextureFormats nFormat, const void* pImage)
{
    IDirect3DTexture9* pTexture = (IDirect3DTexture9*)cm_pCurrentProcessingTexture;
    IDirect3DSurface9* pSurface;
    pTexture->GetSurfaceLevel(nLevel, &pSurface);
    D3DLOCKED_RECT lock;
    pSurface->LockRect(&lock, NULL, 0);
    CopyTextureToTextureMemory(pImage, &lock, nWidth, nHeight, nFormat);
    pSurface->UnlockRect();
    pSurface->Release();
}

// Dead code: not in the PC executable
void D3DRender::CreateCompressedTexImage(Aurora::AuroraTexParamTargets nTarget, int bMipMaps, int nLevel,
                                         Aurora::AuroraTextureFormats nFormat, int nWidth, int nHeight, int nBorder,
                                         const void* pData)
{
    if (nLevel == 0)
    {
        IDirect3DTexture9* pTexture;
        IDirect3DSurface9* pSurface;
        D3DLOCKED_RECT lock;
        D3DSURFACE_DESC desc;
        cm_lpd3dDevice->CreateTexture(nWidth, nHeight, bMipMaps == 0, 0, textureFormatTranslationTable[nFormat],
                                      D3DPOOL_MANAGED, &pTexture, NULL);
        cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pTexture;
        cm_pCurrentProcessingTexture = pTexture;
        cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
        pTexture->GetSurfaceLevel(0, &pSurface);
        pSurface->LockRect(&lock, NULL, 0);
        pTexture->GetLevelDesc(0, &desc);
        memcpy(lock.pBits, pData, desc.Height * lock.Pitch);
        pSurface->UnlockRect();
        pSurface->Release();
    }
    else
    {
        IDirect3DTexture9* pTexture = (IDirect3DTexture9*)cm_pCurrentProcessingTexture;
        IDirect3DSurface9* pSurface;
        D3DLOCKED_RECT lock;
        D3DSURFACE_DESC desc;
        pTexture->GetSurfaceLevel(nLevel, &pSurface);
        pSurface->LockRect(&lock, NULL, 0);
        pTexture->GetLevelDesc(nLevel, &desc);
        memcpy(lock.pBits, pData, desc.Height * lock.Pitch);
        pSurface->UnlockRect();
        pSurface->Release();
    }
}

// Dead code: not in the PC executable
void D3DRender::CreateMipMaps(Aurora::AuroraTexParamTargets nTarget, int nComponents, int nWidth, int nHeight,
                              Aurora::AuroraTextureFormats nFormat, const void* pImage)
{
    IDirect3DTexture9* pTexture;
    cm_lpd3dDevice->CreateTexture(nWidth, nHeight, 0, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &pTexture, NULL);
    cm_pCurrentProcessingTexture = pTexture;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_pCurrentProcessingTextureInfo->m_nComponents = nComponents;
    IDirect3DBaseTexture9* pOldTexture = cm_listTextureList[cm_nCurrentProcessingTextureIndex];
    if (pOldTexture)
        pOldTexture->Release();
    cm_pCurrentProcessingTextureInfo->m_nType = 0;
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pTexture;
    pTexture->GetLevelCount();
    IDirect3DSurface9* pSurface;
    pTexture->GetSurfaceLevel(0, &pSurface);
    D3DLOCKED_RECT lock;
    pSurface->LockRect(&lock, NULL, 0);
    CopyTextureToTextureMemory(pImage, &lock, nWidth, nHeight, nFormat);
    pSurface->UnlockRect();
    pSurface->Release();
    D3DXFilterTexture(pTexture, NULL, 0, D3DX_FILTER_BOX);
}

// PC 0x005D1810
void D3DRender::Create3DTexture(CAurTexture* pTexture, bool bMipMaps, int nIndex)
{
    unsigned char* pImage = pTexture->GetImage();
    int nDepth = pTexture->GetFileRange();
    int nWidth = pTexture->GetWidth();
    int nHeight = pTexture->GetHeight();
    int nBPP = pTexture->GetBPP();
    int nNumX = pTexture->GetNumX();
    int nNumY = pTexture->GetNumY();
    unsigned char bMipMap = pTexture->GetMipMap();
    int nFilter = pTexture->GetFilter();
    int nFormat = pTexture->GetTextureFormat();
    if (nDepth == 0)
    {
        CreateTexture(pTexture, bMipMaps, nIndex, false);
        return;
    }
    IDirect3DVolumeTexture9* pVolumeTexture;
    cm_lpd3dDevice->CreateVolumeTexture(nWidth, nHeight, nDepth, 1, 0, textureFormatTranslationTable[nFormat],
                                        D3DPOOL_MANAGED, &pVolumeTexture, NULL);
    IDirect3DBaseTexture9* pOldTexture = cm_listTextureList[cm_nCurrentProcessingTextureIndex];
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pVolumeTexture;
    if (!bMipMaps)
    {
        if (cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] == NULL)
            delete cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] = new TextureInfo;
    }
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_bVolume = TRUE;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nType = 0;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_pCurrentProcessingTextureInfo->m_nWrapR = Aurora::TEXPARAM_CLAMP_TO_EDGE;
    if (nFilter == 1)
        cm_pCurrentProcessingTextureInfo->m_nMipFilter = Aurora::TEXPARAM_LINEAR;
    else
        cm_pCurrentProcessingTextureInfo->m_nMipFilter = nFilter ? Aurora::TEXPARAM_LINEAR_MIPMAP_NONE : Aurora::TEXPARAM_NEAREST;
    cm_pCurrentProcessingTextureInfo->m_nMinFilter = nFilter ? Aurora::TEXPARAM_LINEAR : Aurora::TEXPARAM_NEAREST;
    cm_pCurrentProcessingTextureInfo->m_nMagFilter = nFilter ? Aurora::TEXPARAM_LINEAR : Aurora::TEXPARAM_NEAREST;
    if (pOldTexture)
        pOldTexture->Release();
    cm_pCurrentProcessingTexture = pVolumeTexture;
    D3DVOLUME_DESC desc;
    pVolumeTexture->GetLevelDesc(0, &desc);
    D3DLOCKED_BOX lock;
    pVolumeTexture->LockBox(0, &lock, NULL, 0);
    unsigned char* pBuffer;
    if (nBPP == 3)
    {
        int nSize = nWidth * nHeight * nDepth * 4;
        pBuffer = new unsigned char[nSize];
        memset(pBuffer, 0, nSize);
        for (int y = 0; y < nHeight * nDepth; y++)
        {
            for (int x = 0; x < nWidth; x++)
            {
                pBuffer[(y * nWidth + x) * 4] = pImage[(y * nWidth + x) * 3];
                pBuffer[(y * nWidth + x) * 4 + 1] = pImage[(y * nWidth + x) * 3 + 1];
                pBuffer[(y * nWidth + x) * 4 + 2] = pImage[(y * nWidth + x) * 3 + 2];
            }
        }
    }
    else
    {
        pBuffer = new unsigned char[nWidth * nHeight * nDepth * nBPP];
        memcpy(pBuffer, pImage, nWidth * nHeight * nDepth * nBPP);
    }
    pVolumeTexture->UnlockBox(0);
    delete[] pBuffer;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005D1B00
void D3DRender::CreateProcessed3DTexture(CAurTexture* pTexture, bool bSubImage, int nIndex)
{
    unsigned char* pImage = pTexture->GetImage();
    int nDepth = pTexture->GetFileRange();
    int nWidth = pTexture->GetWidth();
    int nHeight = pTexture->GetHeight();
    int nBPP = pTexture->GetBPP();
    pTexture->GetNumX();
    pTexture->GetNumY();
    pTexture->GetMipMap();
    int nFilter = pTexture->GetFilter();
    Aurora::AuroraTextureFormats nFormat;
    if (pTexture->GetCompressedSize() > 0)
        nFormat = pTexture->GetCompressionFormat();
    else if (nBPP == 4)
        nFormat = Aurora::TEXTURE_FORMAT_RGBA;
    else if (nBPP == 3)
        nFormat = Aurora::TEXTURE_FORMAT_RGB;
    else if (nBPP == 2)
        nFormat = Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA;
    else
        nFormat = Aurora::TEXTURE_FORMAT_LUMINANCE;

    D3DFORMAT eFormat = textureFormatTranslationTable[nFormat];
    if (pTexture->IsAlphaMap())
        eFormat = D3DFMT_A8R8G8B8;
    int nBytes = nWidth * nHeight * nBPP;
    if (nFormat == Aurora::TEXTURE_FORMAT_DXT1)
        nBytes /= 6;
    else if (nFormat == Aurora::TEXTURE_FORMAT_DXT5)
        nBytes /= 4;

    IDirect3DVolumeTexture9* pVolumeTexture;
    if (FAILED(cm_lpd3dDevice->CreateVolumeTexture(nWidth, nHeight, nDepth, 1, 0, eFormat, D3DPOOL_MANAGED,
                                                   &pVolumeTexture, NULL)))
    {
        RenderSystem::Log("3D Texture Can't Be Created: %s [%i levels]\n", pTexture->GetName(), nDepth);
        // The slices lie one after the other: the first one serves as a plain texture.
        g_pProcessedTexDataOveride = pImage;
        CreateProcessedTexture(pTexture, false, nIndex, false);
        return;
    }
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pVolumeTexture;

    D3DLOCKED_BOX lock;
    HRESULT hResult = pVolumeTexture->LockBox(0, &lock, NULL, 0);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    unsigned char* pBits = (unsigned char*)lock.pBits;
    while (nDepth-- > 0)
    {
        if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE || nFormat == Aurora::TEXTURE_FORMAT_ALPHA)
        {
            char* pUntwiddled = PVR_ConvertTwiddledToBMP8(nWidth, nHeight, (const char*)pImage, false);
            for (int y = 0; y < nHeight; y++)
            {
                for (int x = 0; x < nWidth; x++)
                {
                    pBits[0] = pBits[1] = pBits[2] = pBits[3] = pUntwiddled[y * nWidth + x];
                    pBits += 4;
                }
            }
            delete[] pUntwiddled;
        }
        else if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA ||
                 nFormat == Aurora::TEXTURE_FORMAT_ALPHA_LUMINANCE || nFormat == Aurora::TEXTURE_FORMAT_RGBA4)
        {
            unsigned short* pUntwiddled = PVR_ConvertTwiddledToBMP16(nWidth, nHeight, (const char*)pImage, false);
            memcpy(pBits, pUntwiddled, nBytes);
            delete[] pUntwiddled;
        }
        else if (nFormat == Aurora::TEXTURE_FORMAT_RGB)
        {
            memcpy(pBits, pImage, nBytes);
        }
        else if (nFormat == Aurora::TEXTURE_FORMAT_RGBA || nFormat == Aurora::TEXTURE_FORMAT_BGRA)
        {
            unsigned int* pUntwiddled = PVR_ConvertTwiddledToBMP32(nWidth, nHeight, (const char*)pImage, false);
            memcpy(pBits, pUntwiddled, nBytes);
            delete[] pUntwiddled;
        }
        else
        {
            memcpy(pBits, pImage, nBytes);
        }
        pImage += nBytes;
        pBits += lock.SlicePitch;
    }
    pVolumeTexture->UnlockBox(0);
    if (cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] == NULL)
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] = new TextureInfo;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_bVolume = TRUE;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nType = 1;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nWrapR = Aurora::TEXPARAM_CLAMP_TO_EDGE;
    if (nFilter == 1)
        cm_pCurrentProcessingTextureInfo->m_nMipFilter = Aurora::TEXPARAM_LINEAR;
    else
        cm_pCurrentProcessingTextureInfo->m_nMipFilter = nFilter ? Aurora::TEXPARAM_LINEAR_MIPMAP_NONE : Aurora::TEXPARAM_NEAREST;
    cm_pCurrentProcessingTextureInfo->m_nMinFilter = nFilter ? Aurora::TEXPARAM_LINEAR : Aurora::TEXPARAM_NEAREST;
    cm_pCurrentProcessingTextureInfo->m_nMagFilter = nFilter ? Aurora::TEXPARAM_LINEAR : Aurora::TEXPARAM_NEAREST;
}

// PC 0x005C8650
void D3DRender::CreateCubeTexture(CAurTexture* pTexture, bool bMipMaps, int nIndex)
{
    OutputDebugString("CreateCubeTexture() Used!\n");
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CA660
void D3DRender::CreateProcessedCubeTexture(CAurTexture* pTexture, bool bSubImage, int nIndex)
{
    pTexture->GetHeight();
    unsigned char* pImage = pTexture->GetImage();
    int nWidth = pTexture->GetWidth();
    int nBPP = pTexture->GetBPP();
    pTexture->GetNumX();
    pTexture->GetNumY();
    int nMaxLevels = 0;
    while (nWidth >= (1 << nMaxLevels))
    {
        nMaxLevels++;
    }
    int nLevels = pTexture->GetMipMap() ? pTexture->GetNumMipMaps() : 1;
    int nFilter = pTexture->GetFilter();
    Aurora::AuroraTextureFormats nFormat;
    if (pTexture->GetCompressedSize() > 0)
        nFormat = pTexture->GetCompressionFormat();
    else if (nBPP == 4)
        nFormat = Aurora::TEXTURE_FORMAT_RGBA;
    else if (nBPP == 3)
        nFormat = Aurora::TEXTURE_FORMAT_RGB;
    else if (nBPP == 2)
        nFormat = Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA;
    else
        nFormat = Aurora::TEXTURE_FORMAT_LUMINANCE;

    IDirect3DBaseTexture9* pOldTexture = cm_listTextureList[cm_nCurrentProcessingTextureIndex];
    IDirect3DCubeTexture9* pCubeTexture;
    HRESULT hResult = D3DXCreateCubeTexture(cm_lpd3dDevice, nWidth, nLevels == 1, 0,
                                            textureFormatTranslationTable[nFormat], D3DPOOL_MANAGED, &pCubeTexture);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);

    for (int nFace = 0; nFace < 6; nFace++)
    {
        int nFaceSize = 0;
        for (int nLevel = 0; nLevel < nLevels; nLevel++)
        {
//
//
//
//
//
//
            int nSize = nWidth >> nLevel;
            int nBytes = nSize * nSize * nBPP;
            if (nFormat == Aurora::TEXTURE_FORMAT_DXT1)
                nBytes /= 6;
            else if (nFormat == Aurora::TEXTURE_FORMAT_DXT5)
                nBytes /= 4;

            if (nLevel < nLevels)
            {
                IDirect3DSurface9* pSurface;
                D3DLOCKED_RECT lock;
                hResult = pCubeTexture->GetCubeMapSurface((D3DCUBEMAP_FACES)nFace, nLevel, &pSurface);
                RenderSystem::LogError(hResult, __FILE__, __LINE__);

                hResult = pSurface->LockRect(&lock, NULL, 0);
                RenderSystem::LogError(hResult, __FILE__, __LINE__);
                unsigned char* pBits = (unsigned char*)lock.pBits;
                if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE || nFormat == Aurora::TEXTURE_FORMAT_ALPHA)
                {
                    char* pUntwiddled = PVR_ConvertTwiddledToBMP8(nSize, nSize, (const char*)pImage, false);
                    memcpy(pBits, pUntwiddled, nBytes);
                    delete[] pUntwiddled;
                }
                else if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA ||
                         nFormat == Aurora::TEXTURE_FORMAT_ALPHA_LUMINANCE || nFormat == Aurora::TEXTURE_FORMAT_RGBA4)
                {
                    unsigned short* pUntwiddled = PVR_ConvertTwiddledToBMP16(nSize, nSize, (const char*)pImage, false);
                    memcpy(pBits, pUntwiddled, nBytes);
                    delete[] pUntwiddled;
                }
                else if (nFormat == Aurora::TEXTURE_FORMAT_RGB)
                {
                    memcpy(pBits, pImage, nBytes);
                }
                else if (nFormat == Aurora::TEXTURE_FORMAT_RGBA || nFormat == Aurora::TEXTURE_FORMAT_BGRA)
                {
                    unsigned int* pUntwiddled = PVR_ConvertTwiddledToBMP32(nSize, nSize, (const char*)pImage, false);
                    memcpy(pBits, pUntwiddled, nBytes);
                    delete[] pUntwiddled;
                }
                else
                {
                    memcpy(pBits, pImage, nBytes);
                }
                pSurface->UnlockRect();
                pSurface->Release();
            }
            pImage += nBytes;
            nFaceSize += nBytes;
        }
        // Each face starts on a boundary of 128 bytes.
        int nRemainder = nFaceSize % CUBE_FACE_ALIGNMENT;
        if (nRemainder != 0)
            pImage += CUBE_FACE_ALIGNMENT - nRemainder;
    }
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pCubeTexture;
    if (cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] == NULL)
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] = new TextureInfo;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nTarget = Aurora::TEXPARAM_TARGET_CUBE_MAP;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nWrapS = Aurora::TEXPARAM_CLAMP;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nWrapT = Aurora::TEXPARAM_CLAMP;
    if (nFilter == 1)
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nMipFilter = Aurora::TEXPARAM_LINEAR;
    else if (nFilter == 0)
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nMipFilter = Aurora::TEXPARAM_NEAREST;
    else
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nMipFilter = Aurora::TEXPARAM_LINEAR_MIPMAP_NONE;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nMinFilter = nFilter ? Aurora::TEXPARAM_LINEAR : Aurora::TEXPARAM_NEAREST;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nMagFilter =
        nLevels != 1 ? (nFilter ? Aurora::TEXPARAM_LINEAR_MIPMAP_LINEAR : Aurora::TEXPARAM_LINEAR_MIPMAP_NEAREST)
                     : (nFilter ? Aurora::TEXPARAM_LINEAR : Aurora::TEXPARAM_NEAREST);
    if (pOldTexture)
        pOldTexture->Release();
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nType = 1;
    cm_pCurrentProcessingTexture = pCubeTexture;
}

// PC 0x005CAAA0
void D3DRender::InitializeTextureInfo(TextureInfo* pInfo, const CAurTexture* pTexture, bool bClamp,
                                      Aurora::AuroraTexParamTargets nTarget)
{
    int nClamp = pTexture->GetClamp();
    int nFilter = pTexture->GetFilter();
    unsigned char bMipMap = pTexture->GetMipMap();
    if (bClamp)
        pInfo->m_nWrapS = Aurora::TEXPARAM_CLAMP_TO_EDGE;
    else
        pInfo->m_nWrapS = (nClamp & 1) ? Aurora::TEXPARAM_CLAMP_TO_EDGE : Aurora::TEXPARAM_REPEAT;
    pInfo->m_nWrapT = pInfo->m_nWrapS;
    if (nFilter == 1)
        pInfo->m_nMipFilter = Aurora::TEXPARAM_LINEAR;
    else if (nFilter == 0)
        pInfo->m_nMipFilter = Aurora::TEXPARAM_NEAREST;
    else
        pInfo->m_nMipFilter = Aurora::TEXPARAM_LINEAR_MIPMAP_NONE;

    if (nFilter != 0)
    {
        pInfo->m_nMinFilter = Aurora::TEXPARAM_LINEAR;
        pInfo->m_nMagFilter = bMipMap ? Aurora::TEXPARAM_LINEAR_MIPMAP_LINEAR : Aurora::TEXPARAM_LINEAR;
    }
    else
    {
        pInfo->m_nMinFilter = Aurora::TEXPARAM_NEAREST;
        pInfo->m_nMagFilter = bMipMap ? Aurora::TEXPARAM_LINEAR_MIPMAP_NEAREST : Aurora::TEXPARAM_NEAREST;
    }

    SetTextureParameteri(nTarget, Aurora::TEXPARAM_WRAP_S, pInfo->m_nWrapS);
    SetTextureParameteri(nTarget, Aurora::TEXPARAM_WRAP_T, pInfo->m_nWrapT);
    SetTextureParameteri(nTarget, Aurora::TEXPARAM_MIN_FILTER, pInfo->m_nMinFilter);
    SetTextureParameteri(nTarget, Aurora::TEXPARAM_MAG_FILTER, pInfo->m_nMagFilter);
}

// PC 0x005CAB80
void D3DRender::CreateTexture(CAurTexture* pTexture, bool bSubImage, int nIndex, bool bLinear)
{
    unsigned char* pImage = pTexture->GetImage();
    int nWidth = pTexture->GetWidth();
    int nHeight = pTexture->GetHeight();
    int nBPP = pTexture->GetBPP();
    int nNumX = pTexture->GetNumX();
    int nNumY = pTexture->GetNumY();
    bool bBumpMap = pTexture->IsBumpMap() || pTexture->IsNormalMap();
    int nLevels = pTexture->GetMipMap() ? pTexture->GetNumMipMaps() : 1;
    bool bCompressed = pTexture->GetCompressedSize() > 0;
    int nSheetWidth = nWidth * nNumX;
    int nSheetHeight = nHeight * nNumY;

    if (bBumpMap && !AurBumpMapAvailable())
        return;

    int nMaxLevels = 0;
    while (nWidth >= (1 << nMaxLevels) && nHeight >= (1 << nMaxLevels))
    {
        nMaxLevels++;
    }
    nMaxLevels--;
    if (nLevels >= nMaxLevels)
        nLevels = nMaxLevels;

    IDirect3DTexture9* pD3DTexture = NULL;
    Aurora::AuroraTextureFormats nFormat;
    if (bBumpMap)
    {
        nFormat = Aurora::TEXTURE_FORMAT_RGBA;
    }
    else if (bCompressed)
    {
        nFormat = pTexture->GetCompressionFormat();
    }
    else
    {
        if ((nWidth & (nWidth - 1)) || (nHeight & (nHeight - 1)))
            bLinear = true;
        nFormat = (Aurora::AuroraTextureFormats)pTexture->GetTextureFormat();
    }
    if (bLinear)
        nLevels = 1;

    if (bSubImage)
    {
        pD3DTexture = (IDirect3DTexture9*)cm_listTextureList[cm_nCurrentProcessingTextureIndex];
    }
    else
    {
        unsigned int nTexture = cm_nCurrentProcessingTextureIndex;
        DeleteTextures(1, &nTexture);
        cm_lpd3dDevice->CreateTexture(nWidth, nHeight, nLevels == 1, 0, textureFormatTranslationTable[nFormat],
                                      D3DPOOL_MANAGED, &pD3DTexture, NULL);
        cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pD3DTexture;
        cm_pCurrentProcessingTexture = pD3DTexture;
    }

    unsigned char* pSubImage;
    if (nNumX == 1 && nNumY == 1)
        pSubImage = pImage;
    else
        pSubImage = ImageGetSubImage(pImage, nSheetWidth, nSheetHeight, nBPP, nWidth * (nIndex % nNumX),
                                     nHeight * (nIndex / nNumX), nWidth, nHeight);

    if (pTexture->IsBumpMap())
    {
        unsigned char* pNormalMap = (unsigned char*)convertHeightFieldToNormalMap(pSubImage, nWidth, nHeight, nWidth,
                                                                                  nHeight, pTexture->GetBumpMapScaling());
        if (pSubImage != pImage)
            delete[] pSubImage;
        pSubImage = pNormalMap;
    }

    if (!bBumpMap && bCompressed)
    {
        IDirect3DSurface9* pSurface;
        D3DLOCKED_RECT lock;
        D3DSURFACE_DESC desc;
        pD3DTexture->GetSurfaceLevel(0, &pSurface);
        pSurface->LockRect(&lock, NULL, 0);
        pD3DTexture->GetLevelDesc(0, &desc);
        memcpy(lock.pBits, pSubImage, desc.Height * lock.Pitch);
        pSurface->UnlockRect();
        pSurface->Release();
    }
    else
    {
        IDirect3DSurface9* pSurface;
        D3DLOCKED_RECT lock;
        pD3DTexture->GetSurfaceLevel(0, &pSurface);
        pSurface->LockRect(&lock, NULL, 0);
        CopyTextureToTextureMemory(pSubImage, &lock, nWidth, nHeight, nFormat);
        pSurface->UnlockRect();
        pSurface->Release();
    }
    if (bBumpMap)
    {
        int nLevel = 1;
        int nMipWidth = nWidth / 2;
        int nMipHeight = nHeight / 2;
        Normal* pNormals = (Normal*)new unsigned char[nWidth * nHeight * 4];
        memcpy(pNormals, pSubImage, nWidth * nHeight * 4);
        int nSourceWidth = nWidth;
        int nSourceHeight = nHeight;
        while ((nLevels == 0 || nLevel < nLevels) && (nMipWidth > 0 || nMipHeight > 0))
        {
            if (nMipWidth < 1)
                nMipWidth = 1;
            if (nMipHeight < 1)
                nMipHeight = 1;
            Normal* pMipNormals = downSampleNormalMap(pNormals, nSourceWidth, nSourceHeight, nMipWidth, nMipHeight);
            IDirect3DSurface9* pMipSurface;
            D3DLOCKED_RECT mipLock;
            pD3DTexture->GetSurfaceLevel(nLevel, &pMipSurface);
            pMipSurface->LockRect(&mipLock, NULL, 0);
            CopyTextureToTextureMemory(pMipNormals, &mipLock, nMipWidth, nMipHeight, nFormat);
            pMipSurface->UnlockRect();
            pMipSurface->Release();
            nLevel++;
            nSourceWidth = nMipWidth;
            nMipWidth /= 2;
            pNormals = pMipNormals;
            nSourceHeight = nMipHeight;
            nMipHeight /= 2;
        }
        delete[] pNormals;
    }
    else
        D3DXFilterTexture(pD3DTexture, NULL, 0, D3DX_FILTER_BOX);

    if (cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] == NULL)
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] = new TextureInfo;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    InitializeTextureInfo(cm_pCurrentProcessingTextureInfo, pTexture, bLinear, Aurora::TEXPARAM_TARGET_2D);
    if (pSubImage != pImage)
        delete[] pSubImage;
}

// PC 0x005C8660
int GetContactSheetOffset(int nIndex, int nWidth, int nHeight, int nBytesPerPixel, int nMipMaps, bool bCompressed)
{
    int nSize = 0;
    if (bCompressed)
    {
        nSize = AurTextureSizeofDXTXImage(nWidth, nHeight, nBytesPerPixel == 4 ? 16 : 8, nMipMaps, true);
    }
    else
    {
        if (nMipMaps == 0)
        {
            while (nWidth > 0 || nHeight > 0)
            {
                nWidth /= 2;
                nHeight /= 2;
                nMipMaps++;
            }
        }
        for (int i = 0; i < nMipMaps; i++)
        {
            nSize += nWidth * nHeight * nBytesPerPixel;
            nWidth /= 2;
            nHeight /= 2;
            if (nWidth < 1)
                nWidth = 1;
            if (nHeight < 1)
                nHeight = 1;
        }
        nSize += (128 - nSize % 128) % 128;
    }
    return nSize * nIndex;
}

// Dead code: not in the PC executable
int GetSwizzledContactSheetOffset(int nFrame, int nColumns, int nRows, int nTileSize, int nBPP, int nOffset)
{
    int nRow = nFrame / nColumns;
    int nColumn = nFrame % nColumns;
    int nHalfColumns = nColumns > 1 ? nColumns / 2 : 1;
    int nHalfRows = nRows > 1 ? nRows / 2 : 1;
    int nQuadrant = 0;

    if (nColumns > 1)
    {
        if (nRow >= nHalfRows)
        {
            nQuadrant = 2;
            nFrame -= nColumns * nHalfRows;
            nRow -= nHalfRows;
        }
        nFrame -= nHalfColumns * nRow;
        if (nColumn >= nHalfColumns)
        {
            nQuadrant |= 1;
            nFrame -= nHalfColumns;
        }
    }
    if (nColumns == 1 && nRows > 1)
    {
        nQuadrant = 1;
    }
    nOffset += nQuadrant * nHalfColumns * nHalfRows * nBPP * nTileSize * nTileSize;
    if (nHalfRows > 1 || nHalfColumns > 1)
    {
        return GetSwizzledContactSheetOffset(nFrame, nHalfColumns, nHalfRows, nTileSize, nBPP, nOffset);
    }
    return nOffset;
}

// Dead code: not in the PC executable
void D3DRender::CreateMipMapsWithCubeTexResource(IDirect3DCubeTexture9* pCubeTexture, D3DCUBEMAP_FACES nFace,
                                                 unsigned char* pImage)
{
    pCubeTexture->GetLevelCount();
    D3DSURFACE_DESC desc;
    pCubeTexture->GetLevelDesc(0, &desc);
    IDirect3DSurface9* pSurface;
    pCubeTexture->GetCubeMapSurface(nFace, 0, &pSurface);
    D3DLOCKED_RECT lock;
    pSurface->LockRect(&lock, NULL, 0);
    int nWidth = desc.Width;
    int nHeight = desc.Height;
    for (int y = 0; y < nHeight; y++)
    {
        memcpy((unsigned char*)lock.pBits + y * lock.Pitch, pImage + y * nWidth * 4, nWidth * 4);
    }
    pSurface->UnlockRect();
    pSurface->Release();
    D3DXFilterTexture(pCubeTexture, NULL, 0, D3DX_FILTER_LINEAR);
}

// Dead code: not in the PC executable
void D3DRender::MakeLookUpTexture(float fGamma)
{
    if (lookUp == 0 || cm_listTextureList[lookUp] == NULL)
    {
        unsigned char* pPixels = new unsigned char[256 * 256 * 2];
        unsigned char* pPixel = pPixels;
        for (int i = 0; i < 256; i++)
        {
            unsigned char nGamma = (unsigned char)(pow(i / 255.0f, fGamma) * 255.99);
            for (int j = 0; j < 256; j++)
            {
                double fValue = j * (1.0 / 255.0);
                *pPixel++ = (unsigned char)(fValue * 255.99);
                *pPixel++ = nGamma;
            }
        }
        GenTextures(1, (unsigned int*)&lookUp);
        BindTexture(Aurora::ENABLE_TEXTURE_2D, lookUp);
        CreateMipMaps(Aurora::TEXPARAM_TARGET_2D, 2, 256, 256, Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA, pPixels);
        TextureInfo* pInfo = cm_listTextureInfo[lookUp];
        pInfo->m_nWrapS = Aurora::TEXPARAM_CLAMP;
        pInfo->m_nWrapT = Aurora::TEXPARAM_CLAMP;
        pInfo->m_nMinFilter = Aurora::TEXPARAM_LINEAR;
        pInfo->m_nMagFilter = Aurora::TEXPARAM_LINEAR_MIPMAP_LINEAR;
        pInfo->m_nMipFilter = Aurora::TEXPARAM_LINEAR;
        delete[] pPixels;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CB090
void D3DRender::CreateProcessedTexture(CAurTexture* pTexture, bool bSubImage, int nIndex, bool bLinear)
{
    unsigned char* pImage = pTexture->GetImage();
    int nHeight = pTexture->GetHeight();
    int nWidth = pTexture->GetWidth();
    int nBPP = pTexture->GetBPP();
    int nNumX = pTexture->GetNumX();
    int nNumY = pTexture->GetNumY();
    unsigned char bMipMap = pTexture->GetMipMap();
    pTexture->GetClamp();
    pTexture->GetFilter();
    bool bBumpMap = pTexture->IsBumpMap() || pTexture->IsNormalMap();
    int nLevels = bMipMap ? pTexture->GetNumMipMaps() : 1;
    bool bCompressed = pTexture->GetCompressedSize() > 0;

    if (g_pProcessedTexDataOveride != NULL)
    {
        pImage = g_pProcessedTexDataOveride;
        g_pProcessedTexDataOveride = NULL;
    }

    int nMaxLevels = 0;
    while (nWidth >= (1 << nMaxLevels) && nHeight >= (1 << nMaxLevels))
    {
        nMaxLevels++;
    }
    nMaxLevels--;
    if (bCompressed)
    {
        // The two smallest levels are below the size of a block.
        nMaxLevels = max(1, nMaxLevels - 2);
    }
    int nImageLevels = nLevels;
    if (nImageLevels >= nMaxLevels)
        nImageLevels = nMaxLevels;

    if (bBumpMap && !AurBumpMapAvailable())
        return;

    {
        unsigned int nTexture = cm_nCurrentProcessingTextureIndex;
        DeleteTextures(1, &nTexture);
    }

    Aurora::AuroraTextureFormats nFormat;
    if (bBumpMap)
    {
        nFormat = Aurora::TEXTURE_FORMAT_RGBA;
    }
    else if (bCompressed)
    {
        nFormat = pTexture->GetCompressionFormat();
    }
    else
    {
        bLinear = bLinear || (nWidth & (nWidth - 1)) || (nHeight & (nHeight - 1));
        if (nBPP == 4)
            nFormat = Aurora::TEXTURE_FORMAT_RGBA;
        else if (nBPP == 3)
            nFormat = Aurora::TEXTURE_FORMAT_RGB;
        else if (nBPP == 2)
            nFormat = Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA;
        else
            nFormat = Aurora::TEXTURE_FORMAT_LUMINANCE;
    }
    if (bLinear)
        OutputDebugString("D3DRender::CreateProcessedTexture(): Linear texture format is used!\n");

    IDirect3DTexture9* pD3DTexture = NULL;
    unsigned char* pSubImage = pImage;
    pTexture->GetCompressedSize();
    if (nNumX != 1 || nNumY != 1)
        pSubImage = pImage + GetContactSheetOffset(nIndex, nWidth, nHeight, nBPP, nLevels, bCompressed);

    D3DFORMAT eFormat = textureFormatTranslationTable[nFormat];
    if (pTexture->IsAlphaMap())
    {
        eFormat = D3DFMT_A8R8G8B8;
        nImageLevels = nLevels;
    }
    HRESULT hResult = cm_lpd3dDevice->CreateTexture(nWidth, nHeight, nLevels == 1, 0, eFormat, D3DPOOL_MANAGED,
                                                    &pD3DTexture, NULL);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pD3DTexture;
    cm_pCurrentProcessingTexture = pD3DTexture;
    DWORD nMipFilter = D3DX_FILTER_BOX;

//
//
//
//
//
//
//
//
//
    for (int nLevel = 0; nLevel < nLevels; nLevel++)
    {
        int nMipWidth = nWidth >> nLevel;
        int nMipHeight = nHeight >> nLevel;
        IDirect3DSurface9* pSurface;
        hResult = pD3DTexture->GetSurfaceLevel(nLevel, &pSurface);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        if (nLevel < nImageLevels)
        {
            D3DLOCKED_RECT lock;
            hResult = pSurface->LockRect(&lock, NULL, 0);
            RenderSystem::LogError(hResult, __FILE__, __LINE__);
            unsigned char* pBits = (unsigned char*)lock.pBits;
            int nBytes = nMipWidth * nMipHeight * nBPP;
            if (nFormat == Aurora::TEXTURE_FORMAT_DXT1)
                nBytes /= 6;
            else if (nFormat == Aurora::TEXTURE_FORMAT_DXT5)
                nBytes /= 4;
            if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE || nFormat == Aurora::TEXTURE_FORMAT_ALPHA)
            {
                nMipFilter = D3DX_FILTER_POINT;
                char* pUntwiddled = PVR_ConvertTwiddledToBMP8(nMipWidth, nMipHeight, (const char*)pSubImage, false);
                for (int y = 0; y < nMipHeight; y++)
                {
                    for (int x = 0; x < nMipWidth; x++)
                    {
                        pBits[0] = pBits[1] = pBits[2] = pBits[3] = pUntwiddled[y * nMipWidth + x];
                        pBits += 4;
                    }
                }
                delete[] pUntwiddled;
            }
            else if (nFormat == Aurora::TEXTURE_FORMAT_LUMINANCE_ALPHA ||
                     nFormat == Aurora::TEXTURE_FORMAT_ALPHA_LUMINANCE || nFormat == Aurora::TEXTURE_FORMAT_RGBA4)
            {
                unsigned short* pUntwiddled = PVR_ConvertTwiddledToBMP16(nMipWidth, nMipHeight, (const char*)pSubImage, false);
                memcpy(pBits, pUntwiddled, nBytes);
                delete[] pUntwiddled;
            }
            else if (nFormat == Aurora::TEXTURE_FORMAT_RGB)
            {
                memcpy(pBits, pSubImage, nBytes);
            }
            else if (nFormat == Aurora::TEXTURE_FORMAT_RGBA || nFormat == Aurora::TEXTURE_FORMAT_BGRA)
            {
                unsigned int* pUntwiddled = PVR_ConvertTwiddledToBMP32(nMipWidth, nMipHeight, (const char*)pSubImage, false);
                memcpy(pBits, pUntwiddled, nBytes);
                delete[] pUntwiddled;
            }
            else
            {
                memcpy(pBits, pSubImage, nBytes);
            }
            pSubImage += nBytes;
            pSurface->UnlockRect();
        }
        pSurface->Release();
    }
    if (nLevels > nImageLevels)
        D3DXFilterTexture(pD3DTexture, NULL, nImageLevels - 1, nMipFilter);
    if (cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] == NULL)
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] = new TextureInfo;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nType = 1;
    cm_listTextureInfo[cm_nCurrentProcessingTextureIndex]->m_nComponents = 4;
    InitializeTextureInfo(cm_pCurrentProcessingTextureInfo, pTexture, bLinear, Aurora::TEXPARAM_TARGET_2D);
}

// Dead code: not in the PC executable
int D3DRender::GetAvailableTextureMemory()
{
    return 0;
}

// Dead code: not in the PC executable
void D3DRender::ReadPixelsFromBuffer(int nX, int nY, int& nWidth, int& nHeight, Aurora::AuroraTextureFormats nFormat,
                                     void* pPixels)
{
    OutputDebugString("-- ReadPixelsFromBuffer() called.\n");
    IDirect3DSurface9* pSurface;
    cm_lpd3dDevice->GetRenderTarget(0, &pSurface);
    unsigned char* pTarget = (unsigned char*)pPixels;
    if (nFormat == Aurora::TEXTURE_FORMAT_RGBA)
    {
        D3DSURFACE_DESC desc;
        pSurface->GetDesc(&desc);
        D3DLOCKED_RECT lock;
        pSurface->LockRect(&lock, NULL, D3DLOCK_READONLY);
        if (pTarget)
        {
            for (unsigned int y = 0; y < desc.Height && y < (unsigned int)nHeight; y++)
            {
                for (unsigned int x = 0; x < desc.Width && x < (unsigned int)nWidth; x++)
                {
                    pTarget[(desc.Width * y + x) * 4 + 0] = ((unsigned char*)lock.pBits)[lock.Pitch * y + x * 4 + 2];
                    pTarget[(desc.Width * y + x) * 4 + 1] = ((unsigned char*)lock.pBits)[lock.Pitch * y + x * 4 + 1];
                    pTarget[(desc.Width * y + x) * 4 + 2] = ((unsigned char*)lock.pBits)[lock.Pitch * y + x * 4 + 0];
                    pTarget[(desc.Width * y + x) * 4 + 3] = ((unsigned char*)lock.pBits)[lock.Pitch * y + x * 4 + 4];
                }
            }
        }
        else
        {
            nWidth = desc.Width;
            nHeight = desc.Height;
        }
        pSurface->UnlockRect();
    }
    else if (nFormat == Aurora::TEXTURE_FORMAT_RGB)
    {
        D3DSURFACE_DESC desc;
        pSurface->GetDesc(&desc);
        D3DLOCKED_RECT lock;
        pSurface->LockRect(&lock, NULL, D3DLOCK_READONLY);
        if (pTarget)
        {
            for (unsigned int y = 0; y < desc.Height && y < (unsigned int)nHeight; y++)
            {
                for (unsigned int x = 0; x < desc.Width && x < (unsigned int)nWidth; x++)
                {
                    pTarget[(desc.Width * y + x) * 3 + 0] = ((unsigned char*)lock.pBits)[lock.Pitch * y + x * 4 + 2];
                    pTarget[(desc.Width * y + x) * 3 + 1] = ((unsigned char*)lock.pBits)[lock.Pitch * y + x * 4 + 1];
                    pTarget[(desc.Width * y + x) * 3 + 2] = ((unsigned char*)lock.pBits)[lock.Pitch * y + x * 4 + 0];
                }
            }
        }
        else
        {
            nWidth = desc.Width;
            nHeight = desc.Height;
        }
        pSurface->UnlockRect();
    }
    pSurface->Release();
}

// Dead code: not in the PC executable
void D3DRender::DrawTriangles(unsigned int nFaces, List<MaxFace>& lFaces, unsigned long nVertexPool, int nVertexStride,
                              int nPositionOffset, unsigned short nVertexCount, unsigned long nColorPool,
                              int nPoolOffset)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    static unsigned long nPool = RequestPool(Aurora::POOL_VERTEX, lFaces.m_nCount * 3 * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nPool);
    static int nPoolVertices = lFaces.m_nCount * 3;
    if (lFaces.m_nCount * 3 > nPoolVertices)
    {
        if (ResizePool(nPool, lFaces.m_nCount * 3 * sizeof(RenderVertexVC)))
            nPoolVertices = lFaces.m_nCount * 3;
    }
    RenderVertexVC* pTriangles = (RenderVertexVC*)manRef->LockPool(nPool, 0, 0, D3DLOCK_DISCARD);
    unsigned long* pColors = (unsigned long*)manRef->LockPool(nColorPool, 0, 0, D3DLOCK_READONLY);
    char* pVertices = (char*)manRef->LockPool(nVertexPool, 0, 0, D3DLOCK_READONLY) + nPoolOffset;
    for (int i = 0; i < lFaces.m_nCount; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            RenderVertexVC* pVertex = &pTriangles[i * 3 + j];
            memcpy(pVertex->position, pVertices + lFaces[i].m_anVertexIndices[j] * nVertexStride + nPositionOffset, sizeof(Vector));
            pVertex->color = pColors[lFaces[i].m_nSurfaceType];
        }
    }
    manRef->UnlockPool(nColorPool);
    manRef->UnlockPool(nPool);
    manRef->UnlockPool(nVertexPool);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]->Enable();
    SetUpMatrixConstantsForShaders();
    cm_lpd3dDevice->SetPixelShader(NULL);
    manRef->UnlockPool(nPool);
    IDirect3DVertexBuffer9* pVertexBuffer = manRef->GetPool(nPool);
    if (g_LogRenderPaths)
        RenderSystem::Log("  DrawTriangles()\n");
    Dx9State::SetStreamSource(0, pVertexBuffer, 0, sizeof(RenderVertexVC));
    cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, lFaces.m_nCount);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005D1F10
void D3DRender::DrawFromVerts(Aurora::AuroraPrimitiveTypes nMode, List<Vector>& lstVertices)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    static unsigned long vertexToken;
    static int garbage = manRef->RequestVertexPool(lstVertices.m_nCount * sizeof(RenderVertexVC), D3DUSAGE_DYNAMIC,
                                                      D3DFVF_XYZ | D3DFVF_DIFFUSE, &vertexToken, cm_lpd3dDevice);
    static int currSize = lstVertices.GetSize();
    if (lstVertices.GetSize() == 0)
    {
        return;
    }

    D3DCOLOR nColor = D3DCOLOR_COLORVALUE(cm_matDiffuseColor.r, cm_matDiffuseColor.g, cm_matDiffuseColor.b,
                                          cm_matDiffuseColor.a);
    BindTexture(Aurora::ENABLE_TEXTURE_2D, 0);

    RenderVertexVC* pVertices;
    int i;
    if (nMode != Aurora::PRIMITIVE_LINE_LOOP)
    {
        if (currSize < lstVertices.GetSize())
        {
            if (!manRef->ResizePool(vertexToken, lstVertices.GetSize() * sizeof(RenderVertexVC), cm_lpd3dDevice))
            {
                return;
            }
            currSize = lstVertices.GetSize();
        }
        pVertices = (RenderVertexVC*)manRef->LockPool(vertexToken, 0, 0, D3DLOCK_DISCARD);
        for (i = 0; i < lstVertices.GetSize(); i++)
        {
            pVertices[i].position[0] = lstVertices[i].m_fX;
            pVertices[i].position[1] = lstVertices[i].m_fY;
            pVertices[i].position[2] = lstVertices[i].m_fZ;
            pVertices[i].color = nColor;
        }
        manRef->UnlockPool(vertexToken);
    }
    else
    {
        if (currSize < lstVertices.GetSize() + 1)
        {
            if (!manRef->ResizePool(vertexToken, (lstVertices.GetSize() + 1) * sizeof(RenderVertexVC), cm_lpd3dDevice))
            {
                return;
            }
            currSize = lstVertices.GetSize() + 1;
        }
        pVertices = (RenderVertexVC*)manRef->LockPool(vertexToken, 0, 0, D3DLOCK_DISCARD);
        for (i = 0; i < lstVertices.GetSize(); i++)
        {
            pVertices[i].position[0] = lstVertices[i].m_fX;
            pVertices[i].position[1] = lstVertices[i].m_fY;
            pVertices[i].position[2] = lstVertices[i].m_fZ;
            pVertices[i].color = nColor;
        }
        pVertices[lstVertices.GetSize()].position[0] = lstVertices[0].m_fX;
        pVertices[lstVertices.GetSize()].position[1] = lstVertices[0].m_fY;
        pVertices[lstVertices.GetSize()].position[2] = lstVertices[0].m_fZ;
        pVertices[lstVertices.GetSize()].color = nColor;
        manRef->UnlockPool(vertexToken);
    }
    manRef->UnlockPool(vertexToken);
    IDirect3DVertexBuffer9* pBuffer = manRef->GetPool(vertexToken);
    if (g_LogRenderPaths)
        RenderSystem::Log("  DrawFromVerts()\n");
    Dx9State::SetStreamSource(0, pBuffer, 0, sizeof(RenderVertexVC));
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]->Enable();
    SetUpMatrixConstantsForShaders();
    cm_lpd3dDevice->SetPixelShader(NULL);

    HRESULT hResult;
    if (nMode == Aurora::PRIMITIVE_TRIANGLE_STRIP)
    {
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, lstVertices.m_nCount - 2);
    }
    else if (nMode == Aurora::PRIMITIVE_QUADS)
    {
        for (i = 0; i < lstVertices.GetSize(); i += 4)
        {
            hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, 0, 2);
        }
    }
    else if (nMode == Aurora::PRIMITIVE_POLYGON)
    {
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, 0, lstVertices.m_nCount - 2);
    }
    else if (nMode == Aurora::PRIMITIVE_LINE_LOOP)
    {
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_LINESTRIP, 0, lstVertices.m_nCount);
    }
    else if (nMode == Aurora::PRIMITIVE_TRIANGLES)
    {
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, lstVertices.GetSize() / 3);
    }
    else if (nMode == Aurora::PRIMITIVE_POINTS)
    {
        cm_lpd3dDevice->SetRenderState(D3DRS_POINTSIZE, F2DW(DRAW_VERTS_POINT_SIZE));
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_POINTLIST, 0, lstVertices.m_nCount);
    }
    else if (nMode == Aurora::PRIMITIVE_LINES)
    {
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_LINELIST, 0, lstVertices.m_nCount / 2);
    }
    else if (nMode == Aurora::PRIMITIVE_LINE_STRIP)
    {
        hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_LINESTRIP, 0, lstVertices.m_nCount - 1);
    }
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CB5D0
void D3DRender::RenderObjectsVC(Aurora::AuroraPrimitiveTypes nType, unsigned long nPool, int nCount)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    int nPrimitives = GetPrimitiveCount(nType, nCount);
    manRef->UnlockPool(nPool);
    IDirect3DVertexBuffer9* pVertexBuffer = manRef->GetPool(nPool);
    if (g_LogRenderPaths)
        RenderSystem::Log("  RenderObjectsVC()\n");
    Dx9State::SetStreamSource(0, pVertexBuffer, 0, sizeof(RenderVertexVC));
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]->Enable();
    SetUpMatrixConstantsForShaders();
    HRESULT hResult = cm_lpd3dDevice->DrawPrimitive(primTypeTranslationTable[nType], 0, nPrimitives);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}

//
//
//
//

// Dead code: not in the PC executable
void D3DRender::RenderObjectsVCUP(Aurora::AuroraPrimitiveTypes nType, RenderVertexVC* pVertices, int nCount)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]->Enable();
    SetUpMatrixConstantsForShaders();
    if (g_LogRenderPaths)
        RenderSystem::Log("  RenderObjectsVCUP()\n");
    HRESULT hResult = cm_lpd3dDevice->DrawPrimitiveUP(primTypeTranslationTable[nType], GetPrimitiveCount(nType, nCount),
                                                      pVertices, sizeof(RenderVertexVC));
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}

// PC 0x005C8740
void D3DRender::EnableStandardVertexShader(int nPoolFormat)
{
    if (nPoolFormat == POOL_FORMAT_VT)
    {
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
        cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
        m_pImmRender = &m_irVT;
    }
    else if (nPoolFormat == POOL_FORMAT_VTC)
    {
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
        m_pImmRender = &m_irVTC;
    }
    else if (nPoolFormat == POOL_FORMAT_VT2)
    {
        m_pImmRender = &m_irVT2;
    }
    else if (nPoolFormat == POOL_FORMAT_VT4)
    {
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX4_PASS]->Enable();
        m_pImmRender = &m_irVT4;
    }
    else if (nPoolFormat == POOL_FORMAT_VT3)
    {
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX3]->Enable();
        m_pImmRender = &m_irVT3;
    }
}
// PC 0x005C87F0
void D3DRender::SetInterleavedBuffer(unsigned int nStride, int nFormat, unsigned long nPool, int nCount,
                                     MdlNodeTriMesh* pNode, unsigned long nOffset, unsigned long nStream)
{
    Dx9State::SetStreamSource(nStream, GetPool(nPool), nOffset, nStride);
}

// Dead code: not in the PC executable
unsigned long D3DRender::GetPoolSize(unsigned long nPool)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    return manRef->GetPoolSize(nPool);
}

// PC 0x005C8840
void D3DRender::EnableClientState(Aurora::AuroraClientStates nArray)
{
    switch (nArray)
    {
    case Aurora::CLIENT_STATE_TEXTURE_COORD:
        switch (cm_uiCurrentStage)
        {
        case 3:
            cm_nRenderBits |= D3D_TEX3_ENABLED;
            break;
        case 2:
            cm_nRenderBits |= D3D_TEX2_ENABLED;
            break;
        case 1:
            cm_nRenderBits |= D3D_TEX1_ENABLED;
            break;
        case 0:
            cm_nRenderBits |= D3D_TEX0_ENABLED;
            break;
        }
        break;
    case Aurora::CLIENT_STATE_VERTEX:
        cm_nRenderBits |= D3D_POSITION_ENABLED;
        break;
    case Aurora::CLIENT_STATE_COLOR:
        cm_nRenderBits |= D3D_COLOR_ENABLED;
        cm_lpd3dDevice->SetRenderState(D3DRS_COLORVERTEX, TRUE);
        cm_lpd3dDevice->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_COLOR1);
        break;
    case Aurora::CLIENT_STATE_NORMAL:
        cm_nRenderBits |= D3D_NORMAL_ENABLED;
        break;
    }
}
// PC 0x005C88F0
void D3DRender::DisableClientState(Aurora::AuroraClientStates nArray)
{
    switch (nArray)
    {
    case Aurora::CLIENT_STATE_TEXTURE_COORD:
        switch (cm_uiCurrentStage)
        {
        case 0:
            cm_nRenderBits &= ~D3D_TEX0_ENABLED;
            return;
        case 1:
            cm_nRenderBits &= ~D3D_TEX1_ENABLED;
            return;
        case 2:
            cm_nRenderBits &= ~D3D_TEX2_ENABLED;
            return;
        case 3:
            cm_nRenderBits &= ~D3D_TEX3_ENABLED;
            return;
        }
        return;
    case Aurora::CLIENT_STATE_VERTEX:
        cm_nRenderBits &= ~D3D_POSITION_ENABLED;
        return;
    case Aurora::CLIENT_STATE_COLOR:
        cm_nRenderBits &= ~D3D_COLOR_ENABLED;
        cm_lpd3dDevice->SetRenderState(D3DRS_COLORVERTEX, FALSE);
        cm_lpd3dDevice->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
        return;
    case Aurora::CLIENT_STATE_NORMAL:
        cm_nRenderBits &= ~D3D_NORMAL_ENABLED;
        return;
    }
}

// Dead code: not in the PC executable
int D3DRender::GetTextureStagesInUse()
{
    int nStages = 0;
    if (cm_nRenderBits & D3D_TEX0_ENABLED)
        nStages++;
    if (cm_nRenderBits & D3D_TEX1_ENABLED)
        nStages++;
    if (cm_nRenderBits & D3D_TEX2_ENABLED)
        nStages++;
    if (cm_nRenderBits & D3D_TEX3_ENABLED)
        nStages++;
    return nStages;
}

// Dead code: not in the PC executable
void D3DRender::DrawElements(void* pPushBuffer)
{
    SetUpMatrixConstantsForShaders();
    OutputDebugString("D3DRender::DrawElements(AURPUSHBUFFER*) is used!\n");
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CB6E0
void D3DRender::DrawElements(Aurora::AuroraPrimitiveTypes nType, unsigned int nCount, unsigned int nStart,
                             unsigned long nIndexPool)
{
    if (AurVertexProgramsAvailable())
    {
        static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
        if (cm_bEnabledVertexProgram && cm_bProgramLoaded)
        {
            SetUpMatrixConstantsForShaders();
            const int& nPrimitives = GetPrimitiveCount(nType, nCount);
            if (nIndexPool != INVALID_POOL)
            {
                IDirect3DIndexBuffer9* pIndexBuffer = (IDirect3DIndexBuffer9*)manRef->GetPool(nIndexPool);
                cm_lpd3dDevice->SetIndices(pIndexBuffer);
                unsigned int nNumVertices = manRef->m_pnNumVertices[nIndexPool];
                unsigned int nMinIndex = manRef->m_pnMinIndex[nIndexPool];
                HRESULT hResult = cm_lpd3dDevice->DrawIndexedPrimitive(primTypeTranslationTable[nType], 0,
                                                                       nMinIndex, nNumVertices, nStart, nPrimitives);
                RenderSystem::LogError(hResult, __FILE__, __LINE__);
            }
        }
    }
}

// PC 0x005D2430
void D3DRender::InitRenderSystem()
{
    if (SUCCEEDED(D3DXCreateMatrixStack(0, &cm_pWorldStack)) && SUCCEEDED(D3DXCreateMatrixStack(0, &cm_pViewStack)) &&
        SUCCEEDED(D3DXCreateMatrixStack(0, &cm_pProjectionStack)) &&
        SUCCEEDED(D3DXCreateMatrixStack(0, &cm_pTextureStack)))
    {
        cm_pWorldStack->LoadIdentity();
        cm_pViewStack->LoadIdentity();
        cm_pProjectionStack->LoadIdentity();
        cm_pTextureStack->LoadIdentity();
        cm_matDiffuseColor.r = 0.8f;
        cm_matDiffuseColor.g = 0.8f;
        cm_matDiffuseColor.b = 0.8f;
        cm_matDiffuseColor.a = 1.0f;
        cm_listTextureInfo.SetSize(0);
        cm_listTextureList.SetSize(0);
        cm_listShaderObjects.SetSize(0);
        // The first texture names and shader objects start out empty.
        for (int i = 0; i < 16; i++)
        {
            cm_listTextureList.Add(NULL);
            cm_listTextureInfo.Add(NULL);
            cm_listShaderObjects.Add(NULL);
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005D4890
void D3DRender::InitRenderSystemForDevice()
{
    AllocateClassTextures(true);
    LoadPixelShaders();
    m_irVT.Destroy();
    m_irVTC.Destroy();
    m_irVT2.Destroy();
    m_irVT3.Destroy();
    m_irVT4.Destroy();
    if (lpVbSkin)
    {
        lpVbSkin->Release();
        lpVbSkin = NULL;
    }
    if (lpVbVTC)
    {
        lpVbVTC->Release();
        lpVbVTC = NULL;
    }
    if (lpVbVT)
    {
        lpVbVT->Release();
        lpVbVT = NULL;
    }
    m_irVT.Init(-1);
    m_irVTC.Init(65536);
    m_irVT2.Init(4);
    m_irVT3.Init(4);
    m_irVT4.Init(24);
    HRESULT hResult = cm_lpd3dDevice->CreateVertexBuffer(49152, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &lpVbVTC, NULL);
    //
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    hResult = cm_lpd3dDevice->CreateVertexBuffer(40960, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &lpVbVT, NULL);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    hResult = cm_lpd3dDevice->CreateVertexBuffer(196608, D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, 0, D3DPOOL_DEFAULT, &lpVbSkin, NULL);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    if (g_bDeviceResetting)
        RestoreGraphics();
    cm_bPixelFlareThreshholdDirty = true;
    cm_VertexProgramManager.Initialize();
}

// PC 0x005D2690
void D3DRender::AllocateClassTextures(bool bLowRes)
{
    InitBrightenCurves(!g_bDeviceResetting);
    ResetAntiAliasingFrameBuffer(cm_nAliasingMode);
    cm_lpd3dDevice->CreateTexture(1, 256, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &cm_PFRedTextureF, NULL);
    cm_lpd3dDevice->CreateTexture(256, 1, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &cm_PFGreenTextureF, NULL);
    cm_lpd3dDevice->CreateTexture(1, 256, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &cm_PFBlueTextureF, NULL);
    cm_lpd3dDevice->CreateTexture(80, 60, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT,
                                  &cm_PFQuarterTarget2, NULL);
    cm_lpd3dDevice->CreateTexture(80, 60, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT,
                                  &cm_PFQuarterTarget1, NULL);
    cm_lpd3dDevice->CreateTexture(160, 120, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT,
                                  &cm_PFHalfTarget, NULL);
    cm_lpd3dDevice->CreateTexture(320, 240, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT,
                                  &cm_PFRenderTarget, NULL);
}
// PC 0x005D27A0
void D3DRender::ShutdownForDevice()
{
    if (cm_lpd3dDevice)
    {
        cm_lpd3dDevice->SetPixelShader(NULL);
        cm_lpd3dDevice->SetVertexShader(NULL);
        cm_lpd3dDevice->SetVertexDeclaration(NULL);
        Dx9State::SetStreamSource(0, NULL, 0, 0);
        Dx9State::SetStreamSource(1, NULL, 0, 0);
        cm_lpd3dDevice->SetIndices(NULL);
        cm_lpd3dDevice->SetTexture(0, NULL);
        cm_lpd3dDevice->SetTexture(1, NULL);
        cm_lpd3dDevice->SetTexture(2, NULL);
        cm_lpd3dDevice->SetTexture(3, NULL);
    }
    cm_VertexProgramManager.DestroyShaders();
    for (unsigned int i = 0; i < NUM_PIXEL_SHADER_FILES; i++)
    {
        IDirect3DPixelShader9* pShader = *PSLoad[i].m_ppShader;
        if (pShader)
            pShader->Release();
    }
    m_irVT.Destroy();
    m_irVTC.Destroy();
    m_irVT2.Destroy();
    m_irVT3.Destroy();
    m_irVT4.Destroy();
    if (lpVbSkin)
    {
        lpVbSkin->Release();
        lpVbSkin = NULL;
    }
    if (lpVbVTC)
    {
        lpVbVTC->Release();
        lpVbVTC = NULL;
    }
    if (lpVbVT)
    {
        lpVbVT->Release();
        lpVbVT = NULL;
    }
    FCString_Clean();
    if (g_bDeviceResetting)
    {
        BackUpGraphics();
    }
    else
    {
        cm_listTextureInfo.SetSize(0);
        cm_listTextureList.SetSize(0);
        cm_listShaderObjects.SetSize(0);
        cm_listViewPortStack.SetSize(0);
    }
    DestroyClassTextures();
}

// PC 0x005CB7E0
void D3DRender::DestroyClassTextures()
{
    if (cm_FrameBufTargetTexture != NULL)
    {
        cm_FrameBufTargetTexture->Release();
        cm_FrameBufTargetTexture = NULL;
    }
    if (cm_LowResFrameBufTargetTexture != NULL)
    {
        cm_LowResFrameBufTargetTexture->Release();
        cm_LowResFrameBufTargetTexture = NULL;
    }
    if (cm_TextureDepthBuffer != NULL)
    {
        cm_TextureDepthBuffer->Release();
        cm_TextureDepthBuffer = NULL;
    }
    ShutdownBrightenCurves();
    if (cm_PFRedTextureF != NULL)
    {
        cm_PFRedTextureF->Release();
        cm_PFRedTextureF = NULL;
        cm_PFGreenTextureF->Release();
        cm_PFGreenTextureF = NULL;
        cm_PFBlueTextureF->Release();
        cm_PFBlueTextureF = NULL;
        cm_PFQuarterTarget2->Release();
        cm_PFQuarterTarget2 = NULL;
        cm_PFQuarterTarget1->Release();
        cm_PFQuarterTarget1 = NULL;
        cm_PFHalfTarget->Release();
        cm_PFHalfTarget = NULL;
        cm_PFRenderTarget->Release();
        cm_PFRenderTarget = NULL;
    }
}

// PC 0x005D4A20
void D3DRender::SetD3DDevice(IDirect3DDevice9* pDevice)
{
    if (cm_lpd3dDevice != NULL)
        ShutdownForDevice();
    cm_lpd3dDevice = pDevice;
    if (pDevice != NULL)
        InitRenderSystemForDevice();
}

// PC 0x005C89A0
bool D3DRender::GetFrameBufferTexturesLoaded()
{
    return cm_FrameBufTargetTexture != NULL;
}

// PC 0x005D2AB0
void D3DRender::SetFrameBufferTexturesLoaded(bool bLoaded)
{
    if (bLoaded)
    {
        if (cm_FrameBufTargetTexture == NULL)
            AllocateClassTextures(false);
    }
    else if (cm_FrameBufTargetTexture != NULL)
    {
        DestroyClassTextures();
    }
    cm_bPixelFlareThreshholdDirty = true;
}

// Dead code: not in the PC executable
char* framebuffertexturesloaded(char* sArguments)
{
    int nLoaded;

    if (sscanf(sArguments, "%d", &nLoaded) == 1)
    {
        D3DRender::SetFrameBufferTexturesLoaded(nLoaded != 0);
    }
    if (D3DRender::GetFrameBufferTexturesLoaded())
    {
        return "1";
    }
    return "0";
}

// PC 0x005CB8B0
void D3DRender::InitBrightenCurves(bool bUseGamma)
{
    cm_bBrightenUseGamma = false;
    cm_fBrightenFadeTimeLeft = 0.0f;
    if (bUseGamma)
    {
        for (unsigned int i = 0; i < 256; i++)
        {
            cm_rgRedBrightenCurve[i] = i;
            cm_rgGreenBrightenCurve[i] = i;
            cm_rgBlueBrightenCurve[i] = i;
        }
    }
    if (cm_pBrightenRedTexture == NULL)
        cm_lpd3dDevice->CreateTexture(1, 256, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &cm_pBrightenRedTexture, NULL);
    if (cm_pBrightenGreenTexture == NULL)
        cm_lpd3dDevice->CreateTexture(256, 1, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &cm_pBrightenGreenTexture, NULL);
    if (cm_pBrightenBlueTexture == NULL)
        cm_lpd3dDevice->CreateTexture(1, 256, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &cm_pBrightenBlueTexture, NULL);
    SetBrightenCurves(cm_rgRedBrightenCurve, cm_rgGreenBrightenCurve, cm_rgBlueBrightenCurve, 0.0f);
}

// PC 0x005C89B0
void D3DRender::ShutdownBrightenCurves()
{
    if (!g_bDeviceResetting)
    {
        delete[] cm_pRedBrightenCurveOld;
        delete[] cm_pGreenBrightenCurveOld;
        delete[] cm_pBlueBrightenCurveOld;
        cm_pRedBrightenCurveOld = NULL;
        cm_pBlueBrightenCurveOld = NULL;
        cm_pGreenBrightenCurveOld = NULL;
        delete[] cm_pInverseRedBrightenCurve;
        delete[] cm_pInverseGreenBrightenCurve;
        delete[] cm_pInverseBlueBrightenCurve;
        cm_pInverseRedBrightenCurve = NULL;
        cm_pInverseGreenBrightenCurve = NULL;
        cm_pInverseBlueBrightenCurve = NULL;
    }
    if (cm_pBrightenRedTexture != NULL)
    {
        cm_pBrightenRedTexture->Release();
        cm_pBrightenRedTexture = NULL;
    }
    if (cm_pBrightenGreenTexture != NULL)
    {
        cm_pBrightenGreenTexture->Release();
        cm_pBrightenGreenTexture = NULL;
    }
    if (cm_pBrightenBlueTexture != NULL)
    {
        cm_pBrightenBlueTexture->Release();
        cm_pBrightenBlueTexture = NULL;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005C8A70
void D3DRender::DrawLightmappedGrass(unsigned int nVertexPool, unsigned int nTexturePool, int nTextureStride,
                                     int nQuads)
{
    IDirect3DVertexBuffer9* pVertexBuffer = GetPool(nVertexPool);
    IDirect3DVertexBuffer9* pTextureBuffer = GetPool(nTexturePool);
    if (g_LogRenderPaths)
        RenderSystem::Log("  DrawLightmappedGrass()\n");
    Dx9State::SetStreamSource(0, pVertexBuffer, 0, sizeof(Vector));
    Dx9State::SetStreamSource(1, pTextureBuffer, 0, nTextureStride);
    HRESULT hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLELIST, 0, nQuads * 2);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    cm_lpd3dDevice->SetStreamSource(0, NULL, 0, 0);
    cm_lpd3dDevice->SetStreamSource(1, NULL, 0, 0);
}

// PC 0x005C8B60
void D3DRender::PushAttrib(unsigned long nMask)
{
    OutputDebugString("D3DRender::PushAttrib() is used!\n");
}

// Dead code: not in the PC executable
void D3DRender::PushAttribA()
{
    OutputDebugString("D3DRender::PushAttribA() is used!\n");
}
// PC 0x005C8B70
void D3DRender::PopAttrib()
{
    OutputDebugString("D3DRender::PopAttrib() is used!\n");
}

// Dead code: not in the PC executable
void D3DRender::SetUpTextFormat()
{
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CB990
bool D3DRender::LoadByteCodeProgramNV(unsigned int nProgram, void* pData, int nSize,
                                      const D3DVERTEXELEMENT9* pDeclaration)
{
    AuroraShaderObject* pObject = cm_listShaderObjects[nProgram];
    if (pObject->m_pDeclaration != NULL)
    {
        pObject->m_pDeclaration->Release();
        pObject->m_pDeclaration = NULL;
    }
    if (pObject->m_pVertexShader != NULL)
    {
        pObject->m_pVertexShader->Release();
        pObject->m_pVertexShader = NULL;
    }
    HRESULT hResult = cm_lpd3dDevice->CreateVertexDeclaration(pDeclaration, &pObject->m_pDeclaration);
    if (RenderSystem::LogError(hResult, __FILE__, __LINE__))
    {
        return false;
    }
    hResult = cm_lpd3dDevice->CreateVertexShader((DWORD*)pData, &pObject->m_pVertexShader);
    return RenderSystem::LogError(hResult, __FILE__, __LINE__) ? false : true;
}

extern const int debugvertexshaders;

// Dead code: not in the PC executable
void D3DRender::LoadProgramNV(unsigned int nProgram, int nSize, const unsigned char* pText, const D3DVERTEXELEMENT9* pDeclaration)
{
    ID3DXBuffer* pErrors = NULL;
    ID3DXBuffer* pShader = NULL;
    D3DXAssembleShader((const char*)pText, nSize, NULL, NULL, debugvertexshaders ? D3DXSHADER_DEBUG | D3DXSHADER_SKIPVALIDATION : D3DXSHADER_SKIPVALIDATION, &pShader, &pErrors);
    if (pErrors)
    {
        pErrors->GetBufferPointer();
    }
    LoadByteCodeProgramNV(nProgram, pShader->GetBufferPointer(), pShader->GetBufferSize(), pDeclaration);
    if (pShader)
    {
        pShader->Release();
    }
    if (pErrors)
    {
        pErrors->Release();
    }
}

// PC 0x005CBA30
bool D3DRender::IsProgramNV(unsigned int nProgram)
{
    if ((int)nProgram < cm_listShaderObjects.GetSize() && cm_listShaderObjects[nProgram] != NULL)
        return true;
    return false;
}

// PC 0x005D2AF0
void D3DRender::DeleteProgramsNV(unsigned int nCount, unsigned int* pnPrograms)
{
    for (unsigned int i = 0; i < nCount; i++)
    {
        int nProgram = pnPrograms[i];
        if (nProgram >= 0 && nProgram < cm_listShaderObjects.GetSize() &&
            cm_listShaderObjects[nProgram] != NULL)
        {
            delete cm_listShaderObjects[nProgram];
            cm_listShaderObjects[nProgram] = NULL;
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CBA50
void D3DRender::BindVertexProgram(int nProgram)
{
    if (nProgram == 0)
    {
        cm_bProgramLoaded = FALSE;
        return;
    }
    cm_bProgramLoaded = TRUE;

    if (cm_listShaderObjects[nProgram]->m_pDeclaration != NULL)
    {
        UINT nElements = 256;

        D3DVERTEXELEMENT9 aElements[256];
        HRESULT hResult = cm_listShaderObjects[nProgram]->m_pDeclaration->GetDeclaration(aElements, &nElements);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);

        hResult = cm_lpd3dDevice->SetVertexDeclaration(cm_listShaderObjects[nProgram]->m_pDeclaration);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }
    HRESULT hResult = cm_lpd3dDevice->SetVertexShader(cm_listShaderObjects[nProgram]->m_pVertexShader);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}

// Dead code: not in the PC executable
void D3DRender::TrackMatrix(unsigned int nAddress, Aurora::AuroraTrackMatrixModeEnum nMode, Aurora::AuroraTrackMatrixMultiplyEnum nMultiply)
{
}

// Dead code: not in the PC executable
void D3DRender::SetUpMatrixConstantsForShadows()
{
    D3DXMATRIX matModelView;
    D3DXMATRIX matModelViewProjection;
    D3DXMATRIX matConstant;
    D3DXMatrixMultiply(&matModelView, cm_pWorldStack->GetTop(), cm_pViewStack->GetTop());
    D3DXMatrixMultiply(&matModelViewProjection, &matModelView, cm_pProjectionStack->GetTop());
    D3DXMatrixTranspose(&matConstant, &matModelViewProjection);
    cm_lpd3dDevice->SetVertexShaderConstantF(0, (float*)&matConstant, 4);
    D3DXMatrixTranspose(&matConstant, &matModelView);
    D3DXMatrixInverse(&matConstant, NULL, &matConstant);
    cm_lpd3dDevice->SetVertexShaderConstantF(4, (float*)&matConstant, 4);
}

// PC 0x005C8B80
void D3DRender::SetInverseModelviewMatrix(int nRegister)
{
    D3DXMATRIX matModelView;
    D3DXMatrixMultiply(&matModelView, cm_pWorldStack->GetTop(), cm_pViewStack->GetTop());
    D3DXMatrixInverse(&matModelView, NULL, &matModelView);
    D3DXMatrixTranspose(&matModelView, &matModelView);
    cm_lpd3dDevice->SetVertexShaderConstantF(nRegister, (float*)&matModelView, 4);
}

// PC 0x005C8BE0
void D3DRender::SetUpMatrixConstantsForShaders()
{
    D3DXMATRIX matModelViewProjection;
    D3DXMATRIX matModelView;
    D3DXMatrixMultiply(&matModelView, cm_pWorldStack->GetTop(), cm_pViewStack->GetTop());
    D3DXMatrixMultiply(&matModelViewProjection, &matModelView, cm_pProjectionStack->GetTop());
    D3DXMatrixTranspose(&matModelViewProjection, &matModelViewProjection);
    D3DXMatrixTranspose(&matModelView, &matModelView);
    cm_lpd3dDevice->SetVertexShaderConstantF(0, (float*)&matModelViewProjection, 4);
    cm_lpd3dDevice->SetVertexShaderConstantF(8, (float*)&matModelView, 4);
}

// PC 0x005D2B70
void D3DRender::EnablePixelShaders(int nShader, bool bEnable, CAurTexture* pTexture0, CAurTexture* pTexture1,
                                   CAurTexture* pTexture2, CAurTexture* pTexture3)
{
    switch (nShader)
    {
        case PIXEL_SHADER_DISABLE:
            if (bEnable)
            {
                cm_lpd3dDevice->SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                cm_lpd3dDevice->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
                cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetTexture(0, NULL);
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[0] = 0;
                cm_nD3DCurrentTID[1] = 0;
                cm_nD3DCurrentTID[2] = 0;
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                SetActiveTexture(3);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                BindTexture(Aurora::ENABLE_TEXTURE_2D, 0);
                SetActiveTexture(2);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                BindTexture(Aurora::ENABLE_TEXTURE_2D, 0);
                SetActiveTexture(1);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                BindTexture(Aurora::ENABLE_TEXTURE_2D, 0);
                SetActiveTexture(0);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                Enable(Aurora::ENABLE_ALPHA_TEST);
                Enable(Aurora::ENABLE_BLEND);
                Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
                Enable(Aurora::ENABLE_DEPTH_TEST);
                Enable(Aurora::ENABLE_LIGHTING);
                Disable(Aurora::ENABLE_STENCIL_TEST);
                EnableClientState(Aurora::CLIENT_STATE_VERTEX);
                EnableClientState(Aurora::CLIENT_STATE_NORMAL);
                DisableClientState(Aurora::CLIENT_STATE_COLOR);
            }
            break;
        case PIXEL_SHADER_NONE:
            if (bEnable)
            {
                if (pTexture0 != NULL)
                {
                    pTexture0->Bind();
                }
                else
                {
                    cm_lpd3dDevice->SetTexture(0, NULL);
                    cm_nD3DCurrentTID[0] = 0;
                }
                if (pTexture1 != NULL)
                    pTexture1->Bind();
                if (pTexture2 != NULL)
                    pTexture2->Bind();
                if (pTexture3 != NULL)
                    pTexture3->Bind();
                cm_lpd3dDevice->SetPixelShader(NULL);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_nD3DCurrentTID[2] = 0;
                cm_nD3DCurrentTID[3] = 0;
            }
            break;
        case PIXEL_SHADER_TINTED_DECAL:
            if (bEnable)
            {
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hTintedDecalPixelShader);
            }
            break;
        case PIXEL_SHADER_PASS_V0:
            if (bEnable)
            {
                cm_lpd3dDevice->SetPixelShader(cm_hPassv0PixelShader);
            }
            break;
        case PIXEL_SHADER_FOG:
            if (bEnable)
            {
                cm_lpd3dDevice->SetPixelShader(cm_hFogPixelShader);
                cm_lpd3dDevice->SetPixelShaderConstantF(0, Homogenize(currentscene->m_vFogColor, 0.0f), 1);
            }
            break;
        case PIXEL_SHADER_ENV:
            if (bEnable)
            {
                SetActiveTexture(1);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture1->Bind();
                SetActiveTexture(0);
                cm_lpd3dDevice->SetTexture(0, NULL);
                cm_nD3DCurrentTID[0] = 0;
                cm_lpd3dDevice->SetPixelShader(cm_hEnvPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                cm_lpd3dDevice->SetTextureStageState(1, D3DTSS_TEXCOORDINDEX, 1);
                SetActiveTexture(1);
                BindTexture(Aurora::ENABLE_TEXTURE_2D, 0);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_ENV_FOG:
            if (bEnable)
            {
                SetActiveTexture(1);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture1->Bind();
                SetActiveTexture(0);
                cm_lpd3dDevice->SetTexture(0, NULL);
                cm_nD3DCurrentTID[0] = 0;
                cm_lpd3dDevice->SetPixelShader(cm_hEnvPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                SetActiveTexture(1);
                BindTexture(Aurora::ENABLE_TEXTURE_2D, 0);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_DECAL_RIMLIGHT_TINT_MASK:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture3->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hDecalRimLightTintMaskPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                SetActiveTexture(3);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_GLAZE_DECAL_RIMLIGHT:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture3->Bind();
                SetActiveTexture(1);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hGlazeDecalRimlightShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                SetActiveTexture(3);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(1);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_GLAZE_LIGHTMAP_DECAL:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                pTexture3->Bind();
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
                SetActiveTexture(2);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture2->Bind();
                SetActiveTexture(1);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                if (pTexture1 != NULL)
                    pTexture1->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hGlazeLightmapDecalShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                SetActiveTexture(2);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(1);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_GLAZE_COLOR_DECAL:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                pTexture3->Bind();
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
                SetActiveTexture(2);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture2->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hGlazeColorDecalShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                SetActiveTexture(2);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_BUMPED_IRRADIANCE:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hBumpedIrradianceShader);
            }
            break;
        case PIXEL_SHADER_BUMPED_DECAL:
            if (bEnable)
            {
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hBumpedDecalShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
            }
            break;
        case PIXEL_SHADER_BUMPED_DECAL_ONLY:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hBumpedDecalOnlyShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
            }
            break;
        case PIXEL_SHADER_IRRADIANCE_SPHEREMAP:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(2);
                pTexture2->Bind();
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(0);
                if (pTexture0 != NULL)
                    pTexture0->Bind();
                else
                    AurTextureGetNULL()->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hIrradianceSphereMapShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
            }
            break;
        case PIXEL_SHADER_IRRADIANCE_VERTEX_ALPHA:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(2);
                pTexture2->Bind();
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hIrradianceVertexAlphaShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
            }
            break;
        case PIXEL_SHADER_IRRADIANCE_SPHEREMAP_LIGHT:
            if (bEnable)
            {
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(2);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                pTexture2->Bind();
                SetActiveTexture(1);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                if (pTexture1 != NULL)
                    pTexture1->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetPixelShader(cm_hIrradianceSphereMapLightShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                SetActiveTexture(1);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            }
            break;
        case PIXEL_SHADER_IRRADIANCE_SPHEREMAP_COLOR:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                pTexture3->Bind();
                SetActiveTexture(2);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                pTexture2->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hIrradianceSphereMapColorShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                SetActiveTexture(3);
                BindTexture(Aurora::ENABLE_TEXTURE_2D, 0);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_LIGHTMAP:
            if (bEnable)
            {
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hLightMapPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
            }
            break;
        case PIXEL_SHADER_GRASS:
            if (bEnable)
            {
                cm_lpd3dDevice->SetPixelShader(cm_hLightMapPixelShader);
            }
            break;
        case PIXEL_SHADER_DECAL_COLOR:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hDecalColorPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            }
            break;
        case PIXEL_SHADER_DECAL_RIMLIGHT:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(3);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture3->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hDecalRimLightPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                SetActiveTexture(3);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_LIGHTMAP_ONLY:
            if (bEnable)
            {
                SetActiveTexture(1);
                EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                pTexture1->Bind();
                SetActiveTexture(0);
                cm_lpd3dDevice->SetTexture(0, NULL);
                cm_nD3DCurrentTID[0] = 0;
                cm_lpd3dDevice->SetPixelShader(cm_hLightMapOnlyPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                SetActiveTexture(1);
                DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
                SetActiveTexture(0);
            }
            break;
        case PIXEL_SHADER_COLOR_ONLY:
            if (bEnable)
            {
                Dx9State::SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetTexture(0, NULL);
                cm_nD3DCurrentTID[0] = 0;
                cm_lpd3dDevice->SetPixelShader(cm_hColorOnlyPixelShader);
            }
            else
            {
                Dx9State::SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            }
            break;
        case PIXEL_SHADER_BUMPY_SHINY:
            if (bEnable)
            {
                cm_lpd3dDevice->SetPixelShader(cm_hBumpyShinyPixelShader);
            }
            break;
        case PIXEL_SHADER_BUMPY_SHINY_UNLIT:
            if (bEnable)
            {
                cm_lpd3dDevice->SetPixelShader(cm_hBumpyShinyUnlitPixelShader);
            }
            break;
        case PIXEL_SHADER_BUMPY_SHINY_OCEAN:
            if (bEnable)
            {
                cm_lpd3dDevice->SetPixelShader(cm_hBumpyShinyOceanPixelShader);
            }
            break;
        case PIXEL_SHADER_BUMPY_SHINY_ENABLE:
            if (bEnable)
            {
                SetMatrixMode(Aurora::TRANSFORM_TEXTURE);
                LoadMatrixIdentity();
                SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(0);
                Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
                pTexture0->Bind();
            }
            else
            {
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                Dx9State::SetTextureStageState(3, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                Dx9State::SetTextureStageState(3, D3DTSS_TEXCOORDINDEX, 3);
                Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP);
            }
            break;
        case PIXEL_SHADER_BLUR:
            if (bEnable)
            {
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hBlurShader);
            }
            break;
        case PIXEL_SHADER_OVERLAY_LM:
            if (bEnable)
            {
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(2);
                pTexture2->Bind();
                SetActiveTexture(3);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                pTexture3->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hOverlayLMPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
            }
            break;
        case PIXEL_SHADER_OVERLAY_COLOR:
            if (bEnable)
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                SetActiveTexture(2);
                pTexture2->Bind();
                SetActiveTexture(3);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                pTexture3->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hOverlayColorPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
            }
            break;
        case PIXEL_SHADER_RIMLIGHT:
            if (bEnable)
            {
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(0);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetPixelShader(cm_hRimLightOnlyPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
            }
            break;
        case PIXEL_SHADER_FABRIC:
            if (bEnable)
            {
                SetActiveTexture(2);
                pTexture2->Bind();
                cm_lpd3dDevice->SetPixelShader(cm_hFabricPixelShader);
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(0);
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                pTexture0->Bind();
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
            }
            break;
        case PIXEL_SHADER_FABRIC_LIGHT:
            if (bEnable)
            {
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(2);
                pTexture2->Bind();
                SetActiveTexture(3);
                pTexture3->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetPixelShader(cm_hFabricLightPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            }
            break;
        case PIXEL_SHADER_FABRIC_COLOR:
            if (bEnable)
            {
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(2);
                pTexture2->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetPixelShader(cm_hFabricColorPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            }
            break;
        case PIXEL_SHADER_FRESNEL_LIGHT:
            if (bEnable)
            {
                SetActiveTexture(3);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                pTexture3->Bind();
                SetActiveTexture(2);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP);
                pTexture2->Bind();
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetPixelShader(cm_hFresnelLightPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(3, NULL);
                cm_nD3DCurrentTID[3] = 0;
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTextureStageState(2, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            }
            break;
        case PIXEL_SHADER_FRESNEL_COLOR:
            if (bEnable)
            {
                SetActiveTexture(2);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP);
                pTexture2->Bind();
                SetActiveTexture(1);
                pTexture1->Bind();
                SetActiveTexture(0);
                pTexture0->Bind();
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, TRUE);
                cm_lpd3dDevice->SetPixelShader(cm_hFresnelColorPixelShader);
            }
            else
            {
                cm_lpd3dDevice->SetTexture(2, NULL);
                cm_nD3DCurrentTID[2] = 0;
                cm_lpd3dDevice->SetTexture(1, NULL);
                cm_nD3DCurrentTID[1] = 0;
                cm_lpd3dDevice->SetTextureStageState(2, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE);
                cm_lpd3dDevice->SetRenderState(D3DRS_SPECULARENABLE, FALSE);
            }
            break;
        case PIXEL_SHADER_FULL_SCREEN_SHADOW:
            if (bEnable)
            {
                cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
                cm_lpd3dDevice->SetPixelShader(cm_hFullScreenShadowShader);
            }
            break;
        case PIXEL_SHADER_GLAZE_ENABLE:
            break;
    }
}

// PC 0x005C8C80
void D3DRender::InitExtensions()
{
    // EXT_BGRA, ARB_MULTITEXTURE and EXT_TEXTURE_ENV_COMBINE are always there.
    existingextensions |= EXT_BGRA_BIT | ARB_MULTITEXTURE_BIT | EXT_TEXTURE_ENV_COMBINE_BIT;
    D3DCAPS9 caps;
    cm_lpd3dDevice->GetDeviceCaps(&caps);
    if (caps.PixelShaderVersion >= 1)
        existingextensions |= NV_REGISTER_COMBINERS_BIT;
    if (caps.TextureCaps & D3DPTEXTURECAPS_CUBEMAP)
        existingextensions |= EXT_TEXTURE_CUBE_MAP_BIT;
    existingextensions |= EXT_SECONDARY_COLOR_BIT;
    if (caps.VertexShaderVersion >= D3DVS_VERSION(1, 1))
        existingextensions |= NV_VERTEX_PROGRAMS_BIT;
    if (caps.TextureFilterCaps & D3DPTFILTERCAPS_MINFANISOTROPIC)
        existingextensions |= EXT_TEXTURE_FILTER_ANISOTROPIC_BIT;
    if (caps.PixelShaderVersion >= D3DPS_VERSION(1, 0))
        existingextensions |= NV_PIXEL_SHADERS_BIT;
    existingextensions |= ARB_TEXTURE_COMPRESSION_BIT | EXT_TEXTURE_COMPRESSION_S3TC_BIT;
}
//
// PC 0x005C8D00
BOOL D3DRender::LoadPixelShaders()
{
    bool bShaders2 = D3DSHADER_VERSION_MAJOR(RenderSystem::pCurDev->m_cCaps.PixelShaderVersion) >= 2;
    if (SettingsSerializer::GetSetting("Render", "ForceShader1", 0, false, true))
        bShaders2 = false;
    for (unsigned int i = 0; i < NUM_PIXEL_SHADER_FILES; i++)
    {
        const char* sFileName = bShaders2 ? PSLoad[i].m_sFileName : PSLoad[i].m_sFileName1x;
        FILE* pFile = fopen(sFileName, "rb");
        if (pFile == NULL)
        {
            OutputDebugString("LoadPixelShaders(): CAN'T OPEN A FILE: ");
            OutputDebugString(sFileName);
            OutputDebugString("\n");
        }
        else
        {
            fseek(pFile, 0, SEEK_END);
            int nSize = ftell(pFile);
            fseek(pFile, 0, SEEK_SET);
            unsigned char* pData = new unsigned char[nSize];
            fread(pData, nSize, 1, pFile);
            fclose(pFile);
            if (FAILED(cm_lpd3dDevice->CreatePixelShader((DWORD*)pData, PSLoad[i].m_ppShader)))
            {
                OutputDebugString("CreatePixelShader() fails: ");
                OutputDebugString(sFileName);
                OutputDebugString("\n");
            }
            delete[] pData;
        }
    }
    return TRUE;
}
// PC 0x005C8E30
void D3DRender::SetPerspectiveTransform(double fFieldOfView, double fAspect, double fNearClip, double fFarClip)
{
    if (cm_lpd3dDevice)
    {
        D3DXMATRIX mProjection;
        D3DXMatrixPerspectiveFovRH(&mProjection, DegToRad((float)fFieldOfView), (float)fAspect, (float)fNearClip,
                                   (float)fFarClip);
        cm_lpd3dDevice->SetTransform(D3DTS_PROJECTION, &mProjection);
        cm_pProjectionStack->LoadMatrix(&mProjection);
    }
}
// PC 0x005C8EA0
void D3DRender::SetViewTransform(const Vector& vPosition, const Quaternion& qOrientation)
{
    SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    LoadMatrixIdentity();
    if (multmatrix != 0)
    {
        Vector vOrigin;
        float fMatrix[16];
        MakeMatrix4x4(fMatrix, vOrigin, -qOrientation);
        MultMatrix(fMatrix);
        Translate(-vPosition.m_fX, -vPosition.m_fY, -vPosition.m_fZ);
    }
    else
    {
        Vector vAxis = qOrientation.axis();
        float fAngle = -qOrientation.angle();
        Rotate(fAngle, vAxis.m_fX, vAxis.m_fY, vAxis.m_fZ);
        Translate(-vPosition.m_fX, -vPosition.m_fY, -vPosition.m_fZ);
    }
}

// PC 0x005C8F20
void D3DRender::PushCurrentMatrix()
{
    depthInMatrixStack++;
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_MODELVIEW:
        cm_pWorldStack->Push();
        break;
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->Push();
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->Push();
        break;
    case Aurora::TRANSFORM_PERSPECTIVE:
        cm_pProjectionStack->Push();
        break;
    }
}

// PC 0x005C8F80
void D3DRender::SetCurrentStageTID(unsigned int nStage, unsigned int nTID)
{
    cm_nD3DCurrentTID[nStage] = nTID;
}

// PC 0x005CBB20
void D3DRender::PopCurrentMatrix()
{
    depthInMatrixStack--;
    switch (cm_dwCurrentTransformState)
    {
    case Aurora::TRANSFORM_MODELVIEW:
        cm_pWorldStack->Pop();
        break;
    case Aurora::TRANSFORM_PROJECTION:
        cm_pViewStack->Pop();
        break;
    case Aurora::TRANSFORM_PERSPECTIVE:
        cm_pProjectionStack->Pop();
        SetTransform(Aurora::TRANSFORM_PERSPECTIVE);
        break;
    case Aurora::TRANSFORM_TEXTURE:
        cm_pTextureStack->Pop();
        break;
    }
}

void AurGrassCleanInfo();

// PC 0x005D4740
void D3DRender::Shutdown(BOOL bReleaseRenderer)
{
    if (bReleaseRenderer && hasShutdown != true)
    {
        hasShutdown = true;
        AurGrassCleanInfo();
        IODispatcher::Clean();
        if (cm_lpd3dDevice)
            ShutdownForDevice();
        if (cm_pWorldStack != NULL)
        {
            cm_pWorldStack->Release();
            cm_pWorldStack = NULL;
        }
        if (cm_pViewStack != NULL)
        {
            cm_pViewStack->Release();
            cm_pViewStack = NULL;
        }
        if (cm_pProjectionStack != NULL)
        {
            cm_pProjectionStack->Release();
            cm_pProjectionStack = NULL;
        }
        if (cm_pTextureStack != NULL)
        {
            cm_pTextureStack->Release();
            cm_pTextureStack = NULL;
        }
        ShutdownPool();
        for (int i = 0; i < cm_listTextureList.GetSize(); i++)
        {
            if (cm_listTextureList[i] != NULL)
            {
                cm_listTextureList[i]->Release();
                cm_listTextureList[i] = NULL;
            }
            if (cm_listTextureInfo[i] != NULL)
            {
                delete cm_listTextureInfo[i];
                cm_listTextureInfo[i] = NULL;
            }
        }
        for (int j = 0; j < cm_listShaderObjects.GetSize(); j++)
        {
            if (cm_listShaderObjects[j] != NULL)
                delete cm_listShaderObjects[j];
            cm_listShaderObjects[j] = NULL;
        }
        RenderSystem::Shutdown();
    }
}

// Dead code: not in the PC executable
void D3DRender::SetCurrentTID(unsigned int nTID)
{
    cm_nD3DCurrentTID[cm_uiCurrentStage] = nTID;
}

// PC 0x005C8F90
unsigned int D3DRender::GetCurrentTID()
{
    return cm_nD3DCurrentTID[cm_uiCurrentStage];
}

// PC 0x005CBBC0
void D3DRender::MakeNormalizationCubeMap(int nSize)
{
    TextureInfo* pInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_pCurrentProcessingTextureInfo = pInfo;
    pInfo->m_nWrapS = Aurora::TEXPARAM_CLAMP_TO_EDGE;
    pInfo->m_nWrapT = Aurora::TEXPARAM_CLAMP_TO_EDGE;
    pInfo->m_nMinFilter = Aurora::TEXPARAM_LINEAR;
    pInfo->m_nMagFilter = Aurora::TEXPARAM_LINEAR;
    pInfo->m_nMipFilter = Aurora::TEXPARAM_LINEAR;
    pInfo->m_nTarget = Aurora::TEXPARAM_TARGET_CUBE_MAP;
    IDirect3DCubeTexture9* pCubeTexture;
    cm_lpd3dDevice->CreateCubeTexture(nSize, 1, 0, D3DFMT_X8R8G8B8, D3DPOOL_MANAGED, &pCubeTexture, NULL);
    IDirect3DBaseTexture9* pOldTexture = cm_listTextureList[cm_nCurrentProcessingTextureIndex];
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pCubeTexture;
    if (pOldTexture)
        pOldTexture->Release();
    cm_pCurrentProcessingTexture = pCubeTexture;

    DWORD* pSourceBits = new DWORD[nSize * nSize];
    for (DWORD i = 0; i < 6; i++)
    {
        IDirect3DSurface9* pCubeMapFace;
        pCubeTexture->GetCubeMapSurface((D3DCUBEMAP_FACES)i, 0, &pCubeMapFace);

        DWORD* pPixel = pSourceBits;
        D3DXVECTOR3 n;
        FLOAT w, h;
        for (DWORD y = 0; y < (DWORD)nSize; y++)
        {
            h = (FLOAT)y / (FLOAT)(nSize - 1);
            h = (h * 2.0f) - 1.0f;
            for (DWORD x = 0; x < (DWORD)nSize; x++)
            {
                w = (FLOAT)x / (FLOAT)(nSize - 1);
                w = (w * 2.0f) - 1.0f;
                switch (i)
                {
                case D3DCUBEMAP_FACE_POSITIVE_X:
                    n.x = +1.0f;
                    n.y = -h;
                    n.z = -w;
                    break;
                case D3DCUBEMAP_FACE_NEGATIVE_X:
                    n.x = -1.0f;
                    n.y = -h;
                    n.z = +w;
                    break;
                case D3DCUBEMAP_FACE_POSITIVE_Y:
                    n.x = +w;
                    n.y = +1.0f;
                    n.z = +h;
                    break;
                case D3DCUBEMAP_FACE_NEGATIVE_Y:
                    n.x = +w;
                    n.y = -1.0f;
                    n.z = -h;
                    break;
                case D3DCUBEMAP_FACE_POSITIVE_Z:
                    n.x = +w;
                    n.y = -h;
                    n.z = +1.0f;
                    break;
                case D3DCUBEMAP_FACE_NEGATIVE_Z:
                    n.x = -w;
                    n.y = -h;
                    n.z = -1.0f;
                    break;
                }
                D3DXVec3Normalize(&n, &n);
                DWORD r = (DWORD)((n.x + 1.0f) * 127.5);
                DWORD g = (DWORD)((n.y + 1.0f) * 127.5);
                DWORD b = (DWORD)((n.z + 1.0f) * 127.5);
                *pPixel++ = (((0x7f00 | r) << 8) | g) << 8 | b;
            }
        }
        D3DLOCKED_RECT lock;
        pCubeMapFace->LockRect(&lock, NULL, 0);
        memcpy(lock.pBits, pSourceBits, nSize * nSize * sizeof(DWORD));
        pCubeMapFace->UnlockRect();
        pCubeMapFace->Release();
    }
    delete[] pSourceBits;
}

// Dead code: not in the PC executable
void D3DRender::AddSquareToRender(unsigned long nPool)
{
    if (nPool != INVALID_POOL)
    {
        cm_listSquaresToRender.Add(nPool);
    }
}

// Dead code: not in the PC executable
void D3DRender::RemoveSquareToRender(unsigned long nPool)
{
    if (nPool != INVALID_POOL)
    {
        if (cm_listSquaresToRender.Contains(nPool))
        {
            cm_listSquaresToRender.Remove(nPool);
            DeletePool(nPool);
        }
    }
}

// Dead code: not in the PC executable
void D3DRender::RemoveAllDrawableSquares()
{
    int i = cm_listSquaresToRender.m_nCount;
    while (i != 0)
    {
        RemoveSquareToRender(cm_listSquaresToRender[--i]);
    }
}

// Dead code: not in the PC executable
void D3DRender::RenderSquares(unsigned long nPool)
{
    if (g_LogRenderPaths)
        RenderSystem::Log("  RenderSquares()\n");
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    Dx9State::SetStreamSource(0, manRef->GetPool(nPool), 0, sizeof(RenderVertexVTC));
    cm_lpd3dDevice->DrawPrimitive(D3DPT_LINESTRIP, 0, 4);
}

// Dead code: not in the PC executable
void D3DRender::FixDrawableSquare(unsigned long nPool, CAurTexture* pTexture)
{
    if (pTexture && !pTexture->IsInvalid())
    {
        static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
        IDirect3DVertexBuffer9* pVertexBuffer = manRef->GetPool(nPool);
        RenderVertexVTC* pVertices = NULL;
        pVertexBuffer->Lock(0, 5 * sizeof(RenderVertexVTC), (void**)&pVertices, 0);
        int nWidth = pTexture->GetWidth();
        int nHeight = pTexture->GetHeight();
        // A texture that is no power of two is addressed by its texels.
        float fWidth = 1.0f;
        float fHeight = 1.0f;
        if ((nWidth & (nWidth - 1)) || (nHeight & (nHeight - 1)))
        {
            fWidth = (float)nWidth;
            fHeight = (float)nHeight;
        }
        pVertices[0].SetTexCoord(0.0f, 0.0f);
        pVertices[1].SetTexCoord(fWidth, 0.0f);
        pVertices[2].SetTexCoord(fWidth, fHeight);
        pVertices[3].SetTexCoord(0.0f, fHeight);
        pVertices[4].SetTexCoord(0.0f, 0.0f);
        pVertexBuffer->Unlock();
    }
}

// Dead code: not in the PC executable
void D3DRender::RenderDrawableSquares()
{
    cm_lpd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]->Enable();
    for (int nStage = 0; nStage < 4; nStage++)
    {
        cm_lpd3dDevice->SetTexture(nStage, NULL);
        cm_nD3DCurrentTID[nStage] = 0;
    }
    SetUpMatrixConstantsForShaders();

    for (int i = 0; i < cm_listSquaresToRender.m_nCount; i++)
    {
        RenderSquares(cm_listSquaresToRender[i]);
    }

    cm_lpd3dDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
}

AuroraShaderObject::AuroraShaderObject()
{
    m_pDeclaration = NULL;
    m_pVertexShader = NULL;
}

AuroraShaderObject::~AuroraShaderObject()
{
    if (m_pDeclaration != 0)
    {
        m_pDeclaration->Release();
        m_pDeclaration = 0;
    }
    if (m_pVertexShader != 0)
    {
        m_pVertexShader->Release();
        m_pVertexShader = 0;
    }
}

// PC 0x005C8FA0
void D3DRender::SetOrthoTransform(double fLeft, double fRight, double fBottom, double fTop, double fNear,
                                  double fFar)
{
    if (cm_lpd3dDevice)
    {
        D3DXMATRIX mProjection;
        D3DXMatrixOrthoOffCenterRH(&mProjection, (float)fLeft, (float)fRight, (float)fBottom, (float)fTop,
                                   (float)fNear, (float)fFar);
        cm_lpd3dDevice->SetTransform(D3DTS_PROJECTION, &mProjection);
        cm_pProjectionStack->LoadMatrix(&mProjection);
    }
}

// Dead code: not in the PC executable
void D3DRender::GetViewPortWidthHeight(int* pnSize)
{
    pnSize[0] = cm_D3DViewPort.Width;
    pnSize[1] = cm_D3DViewPort.Height;
}

// PC 0x005C9010
void D3DRender::BackUpGraphics()
{
    if (g_nBackUpGuard++ == 0)
    {
        static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
        if (cm_lpd3dDevice)
            manRef->BackUpBuffers();
    }
}

// PC 0x005C9090
void D3DRender::RestoreGraphics()
{
    if (--g_nBackUpGuard == 0)
    {
        static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
        if (cm_lpd3dDevice)
            manRef->RestoreBuffers();
    }
}

// Dead code: not in the PC executable
void D3DRender::ConvertHeightFieldAndLoadNormalMapTexture(unsigned char* pHeightField, int nWidth, int nHeight,
                                                          int nRowWidth, int nRowCount, float fScale, int bUpdate,
                                                          bool bNormalMap)
{
    Normal* pNormalMap;
    if (bNormalMap)
    {
        pNormalMap = new Normal[nWidth * nHeight];
        memcpy(pNormalMap, pHeightField, nWidth * nHeight * 4);
    }
    else
    {
        pNormalMap = convertHeightFieldToNormalMap(pHeightField, nWidth, nHeight, nRowWidth, nRowCount, fScale);
    }

    int nLevel = 0;
    IDirect3DTexture9* pTexture;
    if (bUpdate && cm_pCurrentProcessingTexture)
    {
        pTexture = (IDirect3DTexture9*)cm_pCurrentProcessingTexture;
    }
    else
    {
        cm_lpd3dDevice->CreateTexture(nWidth, nHeight, 0, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &pTexture, NULL);
        cm_listTextureInfo[cm_nCurrentProcessingTextureIndex] = new TextureInfo;
    }
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pTexture;
    IDirect3DSurface9* pSurface;
    pTexture->GetSurfaceLevel(0, &pSurface);
    D3DLOCKED_RECT lock;
    pSurface->LockRect(&lock, NULL, 0);
    for (int y = 0; y < nHeight; y++)
    {
        memcpy((unsigned char*)lock.pBits + y * lock.Pitch, (unsigned char*)pNormalMap + y * nWidth * 4, nWidth * 4);
    }
    pSurface->UnlockRect();
    pSurface->Release();

    while (nWidth > 1 || nHeight > 1)
    {
        nLevel++;
        int nNewWidth = nWidth >> 1;
        int nNewHeight = nHeight >> 1;
        if (nNewWidth == 0)
            nNewWidth = 1;
        if (nNewHeight == 0)
            nNewHeight = 1;
        pNormalMap = downSampleNormalMap(pNormalMap, nWidth, nHeight, nNewWidth, nNewHeight);
        pTexture->GetSurfaceLevel(nLevel, &pSurface);
        pSurface->LockRect(&lock, NULL, 0);
        for (int y = 0; y < nNewHeight; y++)
        {
            memcpy((unsigned char*)lock.pBits + y * lock.Pitch, (unsigned char*)pNormalMap + y * nNewWidth * 4, nNewWidth * 4);
        }
        pSurface->UnlockRect();
        pSurface->Release();
        nWidth = nNewWidth;
        nHeight = nNewHeight;
    }
    delete[] pNormalMap;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
void D3DRender::RenderPausePlane()
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    static unsigned long nPool = RequestPool(Aurora::POOL_VERTEX, 4 * sizeof(RenderVertexVC), AurDirectX::RequestPoolManager::POOL_COLOR, POOL_FORMAT_VC, &nPool);
    D3DXMATRIX mProjection;
    D3DXMatrixOrthoOffCenterRH(&mProjection, -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    PushCurrentMatrix();
    LoadMatrix(mProjection);
    SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    PushCurrentMatrix();
    LoadMatrixIdentity();
    SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    PushCurrentMatrix();
    LoadMatrixIdentity();
    cm_lpd3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
    for (int nStage = 0; nStage < 4; nStage++)
    {
        cm_lpd3dDevice->SetTexture(nStage, NULL);
        cm_nD3DCurrentTID[nStage] = 0;
    }
    RenderVertexVC* pVertices = (RenderVertexVC*)LockPool(nPool, 0, 0, D3DLOCK_DISCARD);
    pVertices[0].color = g_rgbaPauseOverlayColor;
    pVertices[0].position[0] = -1.0f;
    pVertices[0].position[1] = 1.0f;
    pVertices[0].position[2] = 0.0f;
    pVertices[1].color = g_rgbaPauseOverlayColor;
    pVertices[1].position[0] = -1.0f;
    pVertices[1].position[1] = -1.0f;
    pVertices[1].position[2] = 0.0f;
    pVertices[2].color = g_rgbaPauseOverlayColor;
    pVertices[2].position[0] = 1.0f;
    pVertices[2].position[1] = -1.0f;
    pVertices[2].position[2] = 0.0f;
    pVertices[3].color = g_rgbaPauseOverlayColor;
    pVertices[3].position[0] = 1.0f;
    pVertices[3].position[1] = 1.0f;
    pVertices[3].position[2] = 0.0f;
    UnlockPool(nPool);
    manRef->UnlockPool(nPool);
    IDirect3DVertexBuffer9* pVertexBuffer = manRef->GetPool(nPool);
    if (g_LogRenderPaths)
        RenderSystem::Log("  RenderPausePlane()\n");
    Dx9State::SetStreamSource(0, pVertexBuffer, 0, sizeof(RenderVertexVC));
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]->Enable();
    SetUpMatrixConstantsForShaders();
    HRESULT hResult = cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLEFAN, 0, 2);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    cm_lpd3dDevice->SetRenderState(D3DRS_ZENABLE, TRUE);
    SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    PopCurrentMatrix();
    SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    PopCurrentMatrix();
    SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    PopCurrentMatrix();
}

//
//
//
//
//
//
//

// PC 0x005C9100
void D3DRender::RenderObjectsV(Aurora::AuroraPrimitiveTypes nType, unsigned long nPool, int nCount, int nStart)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    int nPrimitives = GetPrimitiveCount(nType, nCount);
    SetUpMatrixConstantsForShaders();
    IDirect3DVertexBuffer9* pVertexBuffer = manRef->GetPool(nPool);
    if (g_LogRenderPaths)
        RenderSystem::Log("  RenderObjectsV()\n");
    Dx9State::SetStreamSource(0, pVertexBuffer, 0, sizeof(Vector));
    HRESULT hResult = cm_lpd3dDevice->DrawPrimitive(primTypeTranslationTable[nType], nStart, nPrimitives);
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
}

// PC 0x005C9200
void D3DRender::RestoreVertexBuffer(unsigned long nPool)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    manRef->UnlockPool(nPool);
}

// Dead code: not in the PC executable
void D3DRender::DirectCreateTexture(int nLevel, Aurora::AuroraTextureFormats nFormat, int nWidth, int nHeight,
                                    Aurora::AuroraTextureFormats nSourceFormat, void* pImage)
{
    IDirect3DTexture9* pTexture;
    cm_lpd3dDevice->CreateTexture(nWidth, nHeight, 1, 0, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, &pTexture, NULL);
    cm_listTextureList[cm_nCurrentProcessingTextureIndex] = pTexture;
    cm_pCurrentProcessingTextureInfo = cm_listTextureInfo[cm_nCurrentProcessingTextureIndex];
    cm_pCurrentProcessingTexture = pTexture;
    cm_pCurrentProcessingTextureInfo->m_nComponents = 4;
    IDirect3DSurface9* pSurface;
    pTexture->GetSurfaceLevel(0, &pSurface);
    D3DLOCKED_RECT lock;
    pSurface->LockRect(&lock, NULL, 0);
    CopyTextureToTextureMemory(pImage, &lock, nWidth, nHeight, nFormat);
    pSurface->UnlockRect();
    pSurface->Release();
    cm_lpd3dDevice->SetTexture(0, cm_pCurrentProcessingTexture);
    IDirect3DSurface9* pCurrentSurface;
    ((IDirect3DTexture9*)cm_pCurrentProcessingTexture)->GetSurfaceLevel(0, &pCurrentSurface);
    cm_nD3DCurrentTID[0] = 0;
}

// Dead code: not in the PC executable
void D3DRender::DirectCreateSubTexture(int nLevel, Aurora::AuroraTextureFormats nFormat, int nWidth, int nHeight,
                                       Aurora::AuroraTextureFormats nSourceFormat, void* pImage, int nX, int nY)
{
    IDirect3DTexture9* pTexture = (IDirect3DTexture9*)cm_pCurrentProcessingTexture;
    IDirect3DSurface9* pSurface;
    pTexture->GetSurfaceLevel(nLevel, &pSurface);
    D3DLOCKED_RECT lock;
    pSurface->LockRect(&lock, NULL, 0);
    CopyTextureToTextureMemory(pImage, &lock, nWidth, nHeight, nFormat);
    pSurface->UnlockRect();
    pSurface->Release();
}

// PC 0x005CBEF0
void D3DRender::RenderOverlayHelper(int nPass, IDirect3DTexture9* pTarget, IDirect3DTexture9* pSource, int nWidth,
                                    int nHeight)
{
    static AurDirectX::RequestPoolManager* manRef = AurDirectX::RequestPoolManager::GetRef();
    IDirect3DSurface9* pSurface;
    pTarget->GetSurfaceLevel(0, &pSurface);
    cm_lpd3dDevice->SetRenderTarget(0, pSurface);
    pSurface->Release();
    cm_lpd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET, 0, 1.0f, 0);
    cm_lpd3dDevice->SetTexture(0, pSource);
    cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    cm_nD3DCurrentTID[0] = 0;
    // Half a texel, so that the corners of the quad meet the centres of the texels.
    float fOffsetU = 0.5f / (float)nWidth;
    float fOffsetV = 0.5f / (float)nHeight;
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
    cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
    m_pImmRender = &m_irVT;
    BeginImmediatePrimitive(Aurora::PRIMITIVE_QUADS);
    for (int i = 0; i < 4; i++)
    {
        SetVertexData2f(Aurora::STREAM_TEXCOORD, (i == 0 || i == 1 ? 0.0f : 1.0f) + fOffsetU,
                                      (i == 0 || i == 3 ? 0.0f : 1.0f) + fOffsetV);
        SetVertexData4f(Aurora::STREAM_POSITION, i == 0 || i == 1 ? -1.0f : 1.0f,
                                      i == 0 || i == 3 ? 1.0f : -1.0f, 0.0f, 1.0f);
    }
    EndImmediatePrimitive();
}

// Dead code: not in the PC executable
void D3DRender::EnableFlash()
{
    cm_bEnableFlash = true;
}

// PC 0x005C9260
void D3DRender::SetPixelFlareThreshhold(float fRed, float fGreen, float fBlue, float fAlpha)
{
    cm_fPixelFlareThreshhold[0] = fRed;
    cm_fPixelFlareThreshhold[1] = fGreen;
    cm_fPixelFlareThreshhold[2] = fBlue;
    if (1.0f > fAlpha)
        fAlpha = 1.0f;
    cm_fPixelFlareThreshhold[3] = fAlpha;
    cm_bPixelFlareThreshholdDirty = true;
}
// PC 0x005C92B0
void D3DRender::GetPixelFlareThreshhold(float* pfRed, float* pfGreen, float* pfBlue, float* pfAlpha)
{
    *pfRed = cm_fPixelFlareThreshhold[0];
    *pfGreen = cm_fPixelFlareThreshhold[1];
    *pfBlue = cm_fPixelFlareThreshhold[2];
    *pfAlpha = cm_fPixelFlareThreshhold[3];
}

// Dead code: not in the PC executable
char* pixelflarethreshhold(char* sArguments)
{
    float fRed;
    float fGreen;
    float fBlue;
    float fAlpha;

    if (sscanf(sArguments, "%f %f %f %f", &fRed, &fGreen, &fBlue, &fAlpha) == 4)
    {
        D3DRender::SetPixelFlareThreshhold(fRed, fGreen, fBlue, fAlpha);
    }
    D3DRender::GetPixelFlareThreshhold(&fRed, &fGreen, &fBlue, &fAlpha);
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "%f %f %f %f", fRed, fGreen, fBlue, fAlpha);
    return g_sConsoleBuffer;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CC100
void D3DRender::RenderOverlayConvolution(IDirect3DTexture9* pTexture)
{
    if (cm_bPixelFlareThreshholdDirty)
    {
        // One lookup texture per colour: black up to the threshold, then rising with the gain.
        D3DLOCKED_RECT lock;
        int nThreshold;
        int nValue;
        int i;
        float fGain = cm_fPixelFlareThreshhold[3] - 1.0f;
        cm_bPixelFlareThreshholdDirty = false;
        cm_PFRedTextureF->LockRect(0, &lock, NULL, 0);
        DWORD* pBits = (DWORD*)lock.pBits;
        roundToInt(nThreshold, cm_fPixelFlareThreshhold[0] * 255.0f);
        for (i = 0; i < PIXEL_FLARE_LOOKUP_SIZE; i++)
        {
            if (i <= nThreshold)
            {
                pBits[(lock.Pitch >> 2) * i] = 0;
            }
            else
            {
                roundToInt(nValue, (float)(i - nThreshold) * fGain);
                if (nValue > 255)
                    nValue = 255;
                pBits[(lock.Pitch >> 2) * i] = nValue << 16;
            }
        }
        cm_PFRedTextureF->UnlockRect(0);
        cm_PFGreenTextureF->LockRect(0, &lock, NULL, 0);
        pBits = (DWORD*)lock.pBits;
        roundToInt(nThreshold, cm_fPixelFlareThreshhold[1] * 255.0f);
        for (i = 0; i < PIXEL_FLARE_LOOKUP_SIZE; i++)
        {
            if (i <= nThreshold)
            {
                pBits[i] = 0;
            }
            else
            {
                roundToInt(nValue, (float)(i - nThreshold) * fGain);
                if (nValue > 255)
                    nValue = 255;
                pBits[i] = nValue << 8;
            }
        }
        cm_PFGreenTextureF->UnlockRect(0);
        cm_PFBlueTextureF->LockRect(0, &lock, NULL, 0);
        pBits = (DWORD*)lock.pBits;
        roundToInt(nThreshold, cm_fPixelFlareThreshhold[2] * 255.0f);
        for (i = 0; i < PIXEL_FLARE_LOOKUP_SIZE; i++)
        {
            if (i <= nThreshold)
            {
                pBits[(lock.Pitch >> 2) * i] = 0;
            }
            else
            {
                roundToInt(nValue, (float)(i - nThreshold) * fGain);
                if (nValue > 255)
                    nValue = 255;
                pBits[(lock.Pitch >> 2) * i] = nValue;
            }
        }
        cm_PFBlueTextureF->UnlockRect(0);
    }

    IDirect3DSurface9* pSurface;
    IDirect3DSurface9* pRenderTarget;
    IDirect3DSurface9* pDepthSurface;
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
    cm_lpd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    cm_lpd3dDevice->GetRenderTarget(0, &pRenderTarget);
    cm_lpd3dDevice->GetDepthStencilSurface(&pDepthSurface);
    cm_PFRenderTarget->GetSurfaceLevel(0, &pSurface);
    cm_lpd3dDevice->SetRenderTarget(0, pSurface);
    cm_lpd3dDevice->SetDepthStencilSurface(NULL);
    pSurface->Release();
    cm_lpd3dDevice->SetTexture(0, pTexture);
    cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetTexture(1, cm_PFRedTextureF);
    cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetTexture(2, cm_PFGreenTextureF);
    cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(2, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetTexture(3, cm_PFBlueTextureF);
    cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetSamplerState(3, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetPixelShader(cm_hPerPixelFlareShader);

    RenderVertexVT aQuad[4] =
    {
        { { -1.0f, 1.0f, 0.0f }, 0.0f, 0.0f },
        { { -1.0f, -1.0f, 0.0f }, 0.0f, 1.0f },
        { { 1.0f, -1.0f, 0.0f }, 1.0f, 1.0f },
        { { 1.0f, 1.0f, 0.0f }, 1.0f, 0.0f }
    };
    HRESULT hResult = cm_lpd3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, aQuad, sizeof(RenderVertexVT));
    RenderSystem::LogError(hResult, __FILE__, __LINE__);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    cm_PFHalfTarget->GetSurfaceLevel(0, &pSurface);
    cm_lpd3dDevice->SetRenderTarget(0, pSurface);
    pSurface->Release();
    cm_lpd3dDevice->SetTexture(0, cm_PFRenderTarget);
    cm_lpd3dDevice->SetTexture(1, NULL);
    cm_lpd3dDevice->SetTexture(2, NULL);
    cm_lpd3dDevice->SetTexture(3, NULL);
    cm_lpd3dDevice->SetPixelShader(cm_hDecalPixelShader);
    hResult = cm_lpd3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, aQuad, sizeof(RenderVertexVT));
    RenderSystem::LogError(hResult, __FILE__, __LINE__);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    cm_PFQuarterTarget1->GetSurfaceLevel(0, &pSurface);
    cm_lpd3dDevice->SetRenderTarget(0, pSurface);
    pSurface->Release();
    cm_lpd3dDevice->SetTexture(0, cm_PFHalfTarget);
    hResult = cm_lpd3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, aQuad, sizeof(RenderVertexVT));
    RenderSystem::LogError(hResult, __FILE__, __LINE__);

    cm_PFQuarterTarget2->GetSurfaceLevel(0, &pSurface);
    cm_lpd3dDevice->SetRenderTarget(0, pSurface);
    pSurface->Release();
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX4]->Enable();
    cm_lpd3dDevice->SetTexture(0, cm_PFQuarterTarget1);
    cm_lpd3dDevice->SetTexture(1, cm_PFQuarterTarget1);
    cm_lpd3dDevice->SetTexture(2, cm_PFQuarterTarget1);
    cm_lpd3dDevice->SetTexture(3, cm_PFQuarterTarget1);
    cm_lpd3dDevice->SetPixelShader(cm_h4DecalAlphaPixelShader);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    // The weights of the five by five blur, filled up to seven passes of four.
    static float filter[28] =
    {
        0.12f, 0.25f, 0.29f, 0.25f, 0.12f,
        0.25f, 0.49f, 0.58f, 0.49f, 0.25f,
        0.29f, 0.58f, 0.67f, 0.58f, 0.29f,
        0.25f, 0.49f, 0.58f, 0.49f, 0.25f,
        0.12f, 0.25f, 0.29f, 0.25f, 0.12f,
        0.0f, 0.0f, 0.0f
    };
    // The five by five blur: four samples of the picture in each pass.
    int nX = -2;
    int nY = -2;
    ConvolutionVertex aVertices[4];
    D3DXVECTOR4 vWeight;
    for (int nSample = 0; nSample < 25; nSample += 4)
    {
        if (nSample == 4)
        {
            cm_lpd3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
            SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ONE);
        }
        int i;
        for (i = 0; i < 4; i++)
        {
            vWeight.x = filter[nSample + i];
            vWeight.y = filter[nSample + i];
            vWeight.z = filter[nSample + i];
            vWeight.w = filter[nSample + i];
            cm_lpd3dDevice->SetPixelShaderConstantF(i, vWeight, 1);
        }
        int anOffsetX[4];
        int anOffsetY[4];
        for (i = 0; i < 4; i++)
        {
            anOffsetX[i] = nX;
            anOffsetY[i] = nY;
            nX++;
            if (nX == 3)
            {
                nY++;
                nX = -2;
            }
        }
        for (i = 0; i < 4; i++)
        {
            float fU = (i == 0 || i == 1 ? 0.0f : 80.0f) + 0.5f;
            float fV = (i == 0 || i == 3 ? 0.0f : 60.0f) + 0.5f;
            float fX = i == 0 || i == 1 ? -1.0f : 1.0f;
            float fY = i == 0 || i == 3 ? 1.0f : -1.0f;
            aVertices[i].position = D3DXVECTOR3(fX, fY, 0.0f);
            aVertices[i].texcoord0 = D3DXVECTOR2((fU + (float)anOffsetX[0]) * (1.0f / 80.0f),
                                                 (fV + (float)anOffsetY[0]) * (1.0f / 60.0f));
            aVertices[i].texcoord1 = D3DXVECTOR2((fU + (float)anOffsetX[1]) * (1.0f / 80.0f),
                                                 (fV + (float)anOffsetY[1]) * (1.0f / 60.0f));
            aVertices[i].texcoord2 = D3DXVECTOR2((fU + (float)anOffsetX[2]) * (1.0f / 80.0f),
                                                 (fV + (float)anOffsetY[2]) * (1.0f / 60.0f));
            aVertices[i].texcoord3 = D3DXVECTOR2((fU + (float)anOffsetX[3]) * (1.0f / 80.0f),
                                                 (fV + (float)anOffsetY[3]) * (1.0f / 60.0f));
        }
        hResult = cm_lpd3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, aVertices, sizeof(ConvolutionVertex));
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }

    cm_lpd3dDevice->SetRenderTarget(0, pRenderTarget);
    cm_lpd3dDevice->SetDepthStencilSurface(pDepthSurface);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
    cm_lpd3dDevice->SetTexture(0, cm_PFQuarterTarget2);
    cm_lpd3dDevice->SetTexture(1, NULL);
    cm_lpd3dDevice->SetTexture(2, NULL);
    cm_lpd3dDevice->SetTexture(3, NULL);
    cm_lpd3dDevice->SetPixelShader(cm_hDecalPixelShader);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    hResult = cm_lpd3dDevice->DrawPrimitiveUP(D3DPT_TRIANGLEFAN, 2, aQuad, sizeof(RenderVertexVT));
    RenderSystem::LogError(hResult, __FILE__, __LINE__);
    if (pDepthSurface)
        pDepthSurface->Release();
    pRenderTarget->Release();
    cm_lpd3dDevice->SetPixelShader(NULL);
    for (int nStage = 0; nStage < 4; nStage++)
    {
        cm_lpd3dDevice->SetTexture(nStage, NULL);
        cm_nD3DCurrentTID[nStage] = 0;
    }
    SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
}

// PC 0x005CCCD0
void D3DRender::SetGamma(float fGamma)
{
    cm_fGamma = max(0.0f, fGamma);
    SetBrightenCurves(cm_rgRedBrightenCurve, cm_rgGreenBrightenCurve, cm_rgBlueBrightenCurve, 1.0f);
    cm_fBrightenFadeTimeLeft = 0.0f;
}

// PC 0x005C92F0
float D3DRender::GetGamma()
{
    return cm_fGamma;
}

// Dead code: not in the PC executable
void D3DRender::GetBrightenCurves(unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue)
{
    memcpy(pRed, cm_rgRedBrightenCurve, BRIGHTEN_CURVE_SIZE);
    memcpy(pGreen, cm_rgGreenBrightenCurve, BRIGHTEN_CURVE_SIZE);
    memcpy(pBlue, cm_rgBlueBrightenCurve, BRIGHTEN_CURVE_SIZE);
}

// PC 0x005C9300
void D3DRender::SetBrightenCurves(const unsigned char* pRed, const unsigned char* pGreen, const unsigned char* pBlue,
                                  float fFade)
{
    if (cm_pRedBrightenCurveOld == NULL)
        cm_pRedBrightenCurveOld = new unsigned char[BRIGHTEN_CURVE_SIZE];
    if (cm_pGreenBrightenCurveOld == NULL)
        cm_pGreenBrightenCurveOld = new unsigned char[BRIGHTEN_CURVE_SIZE];
    if (cm_pBlueBrightenCurveOld == NULL)
        cm_pBlueBrightenCurveOld = new unsigned char[BRIGHTEN_CURVE_SIZE];
    memcpy(cm_pRedBrightenCurveOld, cm_rgRedBrightenCurve, BRIGHTEN_CURVE_SIZE);
    memcpy(cm_pGreenBrightenCurveOld, cm_rgGreenBrightenCurve, BRIGHTEN_CURVE_SIZE);
    memcpy(cm_pBlueBrightenCurveOld, cm_rgBlueBrightenCurve, BRIGHTEN_CURVE_SIZE);
    memcpy(cm_rgRedBrightenCurve, pRed, BRIGHTEN_CURVE_SIZE);
    memcpy(cm_rgGreenBrightenCurve, pGreen, BRIGHTEN_CURVE_SIZE);
    memcpy(cm_rgBlueBrightenCurve, pBlue, BRIGHTEN_CURVE_SIZE);
    cm_fBrightenFadeTime = __max(0.0f, fFade);
    cm_fBrightenFadeTimeLeft = fFade < 0.0f ? 0.0f : (fFade > cm_fBrightenFadeTime ? cm_fBrightenFadeTime : fFade);
    delete[] cm_pInverseRedBrightenCurve;
    delete[] cm_pInverseGreenBrightenCurve;
    delete[] cm_pInverseBlueBrightenCurve;
    cm_pInverseRedBrightenCurve = NULL;
    cm_pInverseGreenBrightenCurve = NULL;
    cm_pInverseBlueBrightenCurve = NULL;
    cm_bBrightenUseGamma = false;

    D3DGAMMARAMP ramp;
    for (int i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
    {
        int nValue = (int)(pow((float)i * (1.0f / 255.0f), cm_fGamma) * 255.0f) & 0xff;
        ramp.blue[i] = ramp.green[i] = ramp.red[i] = (unsigned short)((nValue << 8) | nValue);
    }
    if (cm_fGamma < 1.0f)
    {
        ramp.red[0] = ramp.red[1];
        ramp.green[0] = ramp.green[1];
        ramp.blue[0] = ramp.blue[1];
    }
    cm_lpd3dDevice->SetGammaRamp(0, D3DSGR_NO_CALIBRATION, &ramp);

    // The curves can go into the gamma ramp of the device when their inverse is close enough.
    if (g_nInverseBrightenMode != 0)
    {
        unsigned char rgInverseRed[BRIGHTEN_CURVE_SIZE];
        unsigned char rgInverseGreen[BRIGHTEN_CURVE_SIZE];
        unsigned char rgInverseBlue[BRIGHTEN_CURVE_SIZE];
        int nLargestError = 0;
        for (int nColor = 0; nColor < 3; nColor++)
        {
            const unsigned char* pCurve;
            unsigned char* pInverse;
            switch (nColor)
            {
                case 0:
                    pCurve = pRed;
                    pInverse = rgInverseRed;
                    break;
                case 1:
                    pCurve = pGreen;
                    pInverse = rgInverseGreen;
                    break;
                default:
                    pCurve = pBlue;
                    pInverse = rgInverseBlue;
                    break;
            }
            for (int i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
            {
                int nValue = (int)(pow((float)i * (1.0f / 255.0f), cm_fGamma) * 255.0f) & 0xff;
                int nBest = 0;
                int nError = (pCurve[0] - nValue) * (pCurve[0] - nValue);
                for (int j = 1; j < BRIGHTEN_CURVE_SIZE; j++)
                {
                    int nDifference = pCurve[j] - nValue;
                    int nSquare = nDifference * nDifference;
                    if (nSquare < nError)
                    {
                        nError = nSquare;
                        nBest = j;
                        if (nSquare == 0)
                            break;
                    }
                }
                pInverse[i] = nBest;
                nLargestError = __max(nLargestError, nError);
            }
        }
        if (g_nInverseBrightenMode != 1 || nLargestError <= brightenmaxerror)
        {
            cm_pInverseRedBrightenCurve = new unsigned char[BRIGHTEN_CURVE_SIZE];
            cm_pInverseGreenBrightenCurve = new unsigned char[BRIGHTEN_CURVE_SIZE];
            cm_pInverseBlueBrightenCurve = new unsigned char[BRIGHTEN_CURVE_SIZE];
            memcpy(cm_pInverseRedBrightenCurve, rgInverseRed, BRIGHTEN_CURVE_SIZE);
            memcpy(cm_pInverseGreenBrightenCurve, rgInverseGreen, BRIGHTEN_CURVE_SIZE);
            memcpy(cm_pInverseBlueBrightenCurve, rgInverseBlue, BRIGHTEN_CURVE_SIZE);
        }
    }
}

// PC 0x005CCD20
void D3DRender::RenderOverlayOverbrighten(IDirect3DTexture9* pTexture)
{
    if (cm_pRedBrightenCurveOld != NULL)
    {
        cm_fBrightenFadeTimeLeft -= DeltaT;
        float fFade;
        if (cm_fBrightenFadeTime > 0.0f)
        {
            fFade = cm_fBrightenFadeTimeLeft / cm_fBrightenFadeTime;
            if (fFade < 0.0f)
                fFade = 0.0f;
            else if (fFade > 1.0f)
                fFade = 1.0f;
        }
        else
        {
            fFade = 0.0f;
        }

        DWORD* pBits;
        unsigned int i;
        if (cm_pInverseRedBrightenCurve == NULL)
        {
            D3DLOCKED_RECT lock;
            cm_pBrightenRedTexture->LockRect(0, &lock, NULL, 0);
            pBits = (DWORD*)lock.pBits;
            for (i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
            {
                pBits[i * (lock.Pitch >> 2)] = (int)((float)cm_rgRedBrightenCurve[i] * (1.0f - fFade) + (float)cm_pRedBrightenCurveOld[i] * fFade) << 16;
            }
            memcpy(lock.pBits, pBits, BRIGHTEN_CURVE_SIZE * sizeof(DWORD));
            cm_pBrightenRedTexture->UnlockRect(0);
            cm_pBrightenGreenTexture->LockRect(0, &lock, NULL, 0);
            pBits = (DWORD*)lock.pBits;
            for (i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
            {
                pBits[i] = (int)((float)cm_rgGreenBrightenCurve[i] * (1.0f - fFade) + (float)cm_pGreenBrightenCurveOld[i] * fFade) << 8;
            }
            memcpy(lock.pBits, pBits, BRIGHTEN_CURVE_SIZE * sizeof(DWORD));
            cm_pBrightenGreenTexture->UnlockRect(0);
            cm_pBrightenBlueTexture->LockRect(0, &lock, NULL, 0);
            pBits = (DWORD*)lock.pBits;
            for (i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
            {
                pBits[i * (lock.Pitch >> 2)] = (DWORD)((float)cm_rgBlueBrightenCurve[i] * (1.0f - fFade) + (float)cm_pBlueBrightenCurveOld[i] * fFade);
            }
            memcpy(lock.pBits, pBits, BRIGHTEN_CURVE_SIZE * sizeof(DWORD));
            cm_pBrightenBlueTexture->UnlockRect(0);
        }
        else
        {
            // The new curves are reached: from here on the gamma ramp does the work.
            if (fFade <= 0.0f)
            {
                {
                    D3DLOCKED_RECT lock;
                    cm_pBrightenRedTexture->LockRect(0, &lock, NULL, 0);
                    pBits = (DWORD*)lock.pBits;
                    for (i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
                    {
                        pBits[i * (lock.Pitch >> 2)] = cm_pInverseRedBrightenCurve[i] << 16;
                    }
                    memcpy(lock.pBits, pBits, BRIGHTEN_CURVE_SIZE * sizeof(DWORD));
                    cm_pBrightenRedTexture->UnlockRect(0);
                    cm_pBrightenGreenTexture->LockRect(0, &lock, NULL, 0);
                    pBits = (DWORD*)lock.pBits;
                    for (i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
                    {
                        pBits[i] = cm_pInverseGreenBrightenCurve[i] << 8;
                    }
                    memcpy(lock.pBits, pBits, BRIGHTEN_CURVE_SIZE * sizeof(DWORD));
                    cm_pBrightenGreenTexture->UnlockRect(0);
                    cm_pBrightenBlueTexture->LockRect(0, &lock, NULL, 0);
                    pBits = (DWORD*)lock.pBits;
                    for (i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
                    {
                        pBits[i * (lock.Pitch >> 2)] = cm_pInverseBlueBrightenCurve[i];
                    }
                    memcpy(lock.pBits, pBits, BRIGHTEN_CURVE_SIZE * sizeof(DWORD));
                    cm_pBrightenBlueTexture->UnlockRect(0);
                }

                D3DGAMMARAMP ramp;
                for (i = 0; i < BRIGHTEN_CURVE_SIZE; i++)
                {
                    int nRed = (int)(pow((float)cm_rgRedBrightenCurve[i] * (1.0f / 255.0f), cm_fGamma) * 255.0f) & 0xff;
                    int nGreen = (int)(pow((float)cm_rgGreenBrightenCurve[i] * (1.0f / 255.0f), cm_fGamma) * 255.0f) & 0xff;
                    int nBlue = (int)(pow((float)cm_rgBlueBrightenCurve[i] * (1.0f / 255.0f), cm_fGamma) * 255.0f) & 0xff;
                    ramp.red[i] = (unsigned short)((nRed << 8) | nRed);
                    ramp.green[i] = (unsigned short)((nGreen << 8) | nGreen);
                    ramp.blue[i] = (unsigned short)((nBlue << 8) | nBlue);
                }
                if (cm_fGamma < 1.0f)
                {
                    ramp.red[0] = ramp.red[1];
                    ramp.green[0] = ramp.green[1];
                    ramp.blue[0] = ramp.blue[1];
                }
                cm_lpd3dDevice->SetGammaRamp(0, D3DSGR_NO_CALIBRATION, &ramp);
                delete[] cm_pInverseRedBrightenCurve;
                delete[] cm_pInverseGreenBrightenCurve;
                delete[] cm_pInverseBlueBrightenCurve;
                cm_pInverseRedBrightenCurve = NULL;
                cm_pInverseGreenBrightenCurve = NULL;
                cm_pInverseBlueBrightenCurve = NULL;
                cm_bBrightenUseGamma = true;
            }
        }
        if (fFade <= 0.0f)
        {
            delete[] cm_pRedBrightenCurveOld;
            delete[] cm_pGreenBrightenCurveOld;
            delete[] cm_pBlueBrightenCurveOld;
            cm_pRedBrightenCurveOld = NULL;
            cm_pGreenBrightenCurveOld = NULL;
            cm_pBlueBrightenCurveOld = NULL;
            cm_fBrightenFadeTimeLeft = 0.0f;
        }
    }

    if (!cm_bBrightenUseGamma)
    {
        SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
        cm_lpd3dDevice->SetTexture(0, pTexture);
        cm_nD3DCurrentTID[0] = 0;
        Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
        cm_lpd3dDevice->SetTexture(1, cm_pBrightenRedTexture);
        cm_nD3DCurrentTID[1] = 0;
        Dx9State::SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
        cm_lpd3dDevice->SetTexture(2, cm_pBrightenGreenTexture);
        cm_nD3DCurrentTID[2] = 0;
        Dx9State::SetSamplerState(2, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(2, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(2, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
        cm_lpd3dDevice->SetTexture(3, cm_pBrightenBlueTexture);
        cm_nD3DCurrentTID[3] = 0;
        Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(3, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(3, D3DSAMP_MIPFILTER, D3DTEXF_NONE);

        // Half a texel, so that the corners of the quad meet the centres of the texels.
        float fOffsetU = 0.5f / (float)g_nScreenWidth;
        float fOffsetV = 0.5f / (float)g_nScreenHeight;
        cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
        cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
        m_pImmRender = &m_irVT;
        cm_lpd3dDevice->SetPixelShader(cm_hOverbrightenShader);
        BeginImmediatePrimitive(Aurora::PRIMITIVE_QUADS);
        for (unsigned int nCorner = 0; nCorner < 4; nCorner++)
        {
            SetVertexData2f(Aurora::STREAM_TEXCOORD, (nCorner == 0 || nCorner == 1 ? 0.0f : 1.0f) + fOffsetU,
                                          (nCorner == 0 || nCorner == 3 ? 0.0f : 1.0f) + fOffsetV);
            SetVertexData4f(Aurora::STREAM_POSITION, nCorner == 0 || nCorner == 1 ? -1.0f : 1.0f,
                                          nCorner == 0 || nCorner == 3 ? 1.0f : -1.0f, 0.0f, 1.0f);
        }
        EndImmediatePrimitive();
        cm_lpd3dDevice->SetPixelShader(NULL);
        for (unsigned int nStage = 0; nStage < 4; nStage++)
        {
            cm_lpd3dDevice->SetTexture(nStage, NULL);
            cm_nD3DCurrentTID[nStage] = 0;
        }
    }
}

// Dead code: not in the PC executable
void D3DRender::RenderOverlayFilmNoise(IDirect3DTexture9* pTexture)
{
    OutputDebugString("D3DRender::RenderOverlayFilmNoise() is called!\n");
    SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
    cm_lpd3dDevice->SetTexture(0, pTexture);
    cm_nD3DCurrentTID[0] = 0;
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX2]->Enable();
    cm_lpd3dDevice->SetPixelShader(cm_hFilmNoiseShader);
    cm_uiCurrentStage = 1;
    m_pFilmNoiseTexture->Bind();
    cm_uiCurrentStage = 0;
    cm_lpd3dDevice->SetPixelShader(NULL);
}

// PC 0x005C9770
void D3DRender::SetSaturationParams(const Vector& vColor, float fSaturation)
{
    m_vSaturation0Multiplier = vColor;
    m_vSaturation1Multiplier = vColor;
    m_fSaturation0 = fSaturation;
    m_fSaturation1 = fSaturation;
}
// PC 0x005C97C0
void D3DRender::GetSaturationParams(Vector* pColor, float* pfSaturation)
{
    if (pColor != NULL)
        *pColor = m_vSaturation0Multiplier;
    if (pfSaturation != NULL)
        *pfSaturation = m_fSaturation0;
}
// PC 0x005C9800
void D3DRender::SetSaturationParams(const Vector& vColor, float fSaturation, const Vector& vSecondColor,
                                    float fSecondSaturation)
{
    m_vSaturation0Multiplier = vColor;
    m_vSaturation1Multiplier = vSecondColor;
    m_fSaturation0 = fSaturation;
    m_fSaturation1 = fSecondSaturation;
}

// Dead code: not in the PC executable
void D3DRender::GetSaturationParams(Vector* pColor, float* pfSaturation, Vector* pSecondColor,
                                    float* pfSecondSaturation)
{
    if (pColor != NULL)
        *pColor = m_vSaturation0Multiplier;
    if (pfSaturation != NULL)
        *pfSaturation = m_fSaturation0;
    if (pSecondColor != NULL)
        *pSecondColor = m_vSaturation1Multiplier;
    if (pfSecondSaturation != NULL)
        *pfSecondSaturation = m_fSaturation1;
}

// PC 0x005CD710
void D3DRender::RenderSaturationAdjustment(IDirect3DTexture9* pTexture)
{
    SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX2]->Enable();
    cm_lpd3dDevice->SetTexture(0, pTexture);
    cm_nD3DCurrentTID[0] = 0;
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

    float afLuminance[4] = { 0.3086f, 0.6094f, 0.0820f, 0.0f };
    float afSaturation0[4] = { m_vSaturation0Multiplier.m_fX, m_vSaturation0Multiplier.m_fY,
                               m_vSaturation0Multiplier.m_fZ, m_fSaturation0 };
    float afSaturation1[4] = { m_vSaturation1Multiplier.m_fX, m_vSaturation1Multiplier.m_fY,
                               m_vSaturation1Multiplier.m_fZ, m_fSaturation1 };
    float afDesaturation[4];
    afDesaturation[0] = afDesaturation[1] = 0.0f;
    afDesaturation[2] = 1.0f - m_fSaturation0;
    afDesaturation[3] = 1.0f - m_fSaturation1;

    if (equal(m_vSaturation0Multiplier, m_vSaturation1Multiplier) && m_fSaturation0 == m_fSaturation1)
    {
        cm_lpd3dDevice->SetPixelShader(cm_hSingleSaturationShader);
        cm_lpd3dDevice->SetPixelShaderConstantF(0, afLuminance, 1);
        cm_lpd3dDevice->SetPixelShaderConstantF(1, afSaturation0, 1);
    }
    else
    {
        SetActiveTexture(1);
        cm_nD3DCurrentTID[1] = 0;
        Dx9State::SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
        Dx9State::SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        m_pAccumulationMaskTexture->Bind();
        SetActiveTexture(0);
        cm_lpd3dDevice->SetPixelShader(cm_hSaturationShader);
        cm_lpd3dDevice->SetPixelShaderConstantF(0, afLuminance, 1);
        cm_lpd3dDevice->SetPixelShaderConstantF(1, afSaturation0, 1);
        cm_lpd3dDevice->SetPixelShaderConstantF(2, afSaturation1, 1);
    }
    // Half a texel, so that the corners of the quad meet the centres of the texels.
    float fOffsetU = 0.5f / (float)g_nScreenWidth;
    float fOffsetV = 0.5f / (float)g_nScreenHeight;
    cm_lpd3dDevice->SetPixelShaderConstantF(3, afDesaturation, 1);
    m_pImmRender = &m_irVT2;
    BeginImmediatePrimitive(Aurora::PRIMITIVE_QUADS);
    SetVertexData2f(Aurora::STREAM_TEXCOORD, fOffsetU, fOffsetV);
    SetVertexData2f(Aurora::STREAM_TEXCOORD1, 0.0f, 0.0f);
    SetVertexData4f(Aurora::STREAM_POSITION, -1.0f, 1.0f, 0.0f, 1.0f);
    SetVertexData2f(Aurora::STREAM_TEXCOORD, fOffsetU, 1.0f + fOffsetV);
    SetVertexData2f(Aurora::STREAM_TEXCOORD1, 0.0f, 1.0f);
    SetVertexData4f(Aurora::STREAM_POSITION, -1.0f, -1.0f, 0.0f, 1.0f);
    SetVertexData2f(Aurora::STREAM_TEXCOORD, 1.0f + fOffsetU, 1.0f + fOffsetV);
    SetVertexData2f(Aurora::STREAM_TEXCOORD1, 1.0f, 1.0f);
    SetVertexData4f(Aurora::STREAM_POSITION, 1.0f, -1.0f, 0.0f, 1.0f);
    SetVertexData2f(Aurora::STREAM_TEXCOORD, 1.0f + fOffsetU, fOffsetV);
    SetVertexData2f(Aurora::STREAM_TEXCOORD1, 1.0f, 0.0f);
    SetVertexData4f(Aurora::STREAM_POSITION, 1.0f, 1.0f, 0.0f, 1.0f);
    EndImmediatePrimitive();

    cm_lpd3dDevice->SetPixelShader(NULL);
    cm_lpd3dDevice->SetTexture(1, NULL);
    cm_nD3DCurrentTID[1] = 0;
}

// Dead code: not in the PC executable
void CalculateDepthofFieldFunction(float fNear, float fFar, float* pfHighStart, float* pfHighScale,
                                   float* pfLowStart, float* pfLowScale)
{
    int nNear = (int)(fNear * 16777216.0f) >> 8;
    int nFar = (int)(fFar * 16777216.0f) >> 8;

    nNear = nNear < 0 ? 0 : (nNear > 0xFFFF ? 0xFFFF : nNear);
    nFar = nFar < 0 ? 0 : (nFar > 0xFFFF ? 0xFFFF : nFar);

    int nStart = nFar < nNear ? nFar : nNear;
    int nEnd = nFar < nNear ? nNear : nFar;
    int nRange = nEnd - nStart > 0 ? nEnd - nStart : 1;

    if (0xFF00 / nRange > 256)
    {
        nStart = (nStart + nEnd) / 2 - 127;
        nRange = 255;
    }
    *pfHighStart = ((nStart >> 8) & 0xFF) / 255.0f;
    *pfLowStart = (nStart & 0xFF) / 255.0f;
    *pfHighScale = 65280.0f / nRange;
    *pfLowScale = 255.0f / nRange;
}

// Dead code: not in the PC executable
void D3DRender::CalculateCanonicalZ(float* pZ, const Vector& vPosition, const float* pView, const float* pProjection)
{
    D3DXVECTOR4 vPoint(vPosition.m_fX, vPosition.m_fY, vPosition.m_fZ, 1.0f);
    D3DXVec4Transform(&vPoint, &vPoint, (const D3DXMATRIX*)pView);
    D3DXVec4Transform(&vPoint, &vPoint, (const D3DXMATRIX*)pProjection);
    *pZ = vPoint.z / vPoint.w;
}

// Dead code: not in the PC executable
void D3DRender::CalculateFocusDepths(const Vector& vPosition, const Vector& vDirection, float* pNearZ, float* pFarZ, const float* pView, const float* pProjection)
{
    float fNear = cm_fDepthOfFieldFocusCenter - cm_fDepthOfFieldFocusWidth * 0.5f;
    float fFar = cm_fDepthOfFieldFocusCenter + cm_fDepthOfFieldFocusWidth * 0.5f;
    if (fNear < 0.0f)
        fNear = 0.0f;
    if (fFar < fNear)
        fFar = fNear;
    Vector vNear = vPosition + vDirection * fNear;
    Vector vFar = vPosition + vDirection * fFar;
    CalculateCanonicalZ(pNearZ, vNear, pView, pProjection);
    CalculateCanonicalZ(pFarZ, vFar, pView, pProjection);
}

// Dead code: not in the PC executable
char* depthoffield(char* sArguments)
{
    float fFocusCenter;
    float fFocusWidth;

    if (sArguments != NULL && sscanf(sArguments, "%f %f", &fFocusCenter, &fFocusWidth) == 2)
    {
        D3DRender::SetDepthOfField(fFocusCenter, fFocusWidth);
    }
    D3DRender::cm_bDepthOfFieldEnabled = true;
    D3DRender::GetDepthOfField(&fFocusCenter, &fFocusWidth);
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "center = %f, width = %f", fFocusCenter, fFocusWidth);
    return g_sConsoleBuffer;
}

// PC 0x005C9850
void D3DRender::SetDepthOfField(float fFocusCenter, float fFocusWidth)
{
    if (0.1f > fFocusCenter)
        fFocusCenter = 0.1f;
    if (0.0f > fFocusWidth)
        fFocusWidth = 0.0f;
    cm_fDepthOfFieldFocusWidth = fFocusWidth;
    cm_fDepthOfFieldFocusCenter = fFocusCenter;
}

// Dead code: not in the PC executable
void D3DRender::GetDepthOfField(float* pfFocusCenter, float* pfFocusWidth)
{
    *pfFocusCenter = cm_fDepthOfFieldFocusCenter;
    *pfFocusWidth = cm_fDepthOfFieldFocusWidth;
}

// PC 0x005C98A0
void D3DRender::SetDepthOfFieldFuzzyness(int nFuzzyness)
{
    cm_nDepthOfFieldFuzzyness = (nFuzzyness >= 3) ? 4 : 2;
}

// Dead code: not in the PC executable
int D3DRender::GetDepthOfFieldFuzzyness()
{
    return cm_nDepthOfFieldFuzzyness;
}

// Dead code: not in the PC executable
char* depthoffieldfuzzyness(char* sArguments)
{
    int nFuzzyness;

    if (sscanf(sArguments, "%d", &nFuzzyness) == 1)
    {
        D3DRender::SetDepthOfFieldFuzzyness(nFuzzyness);
    }
    safesprintf(g_sConsoleBuffer, sizeof(returnvalue), "%d", D3DRender::GetDepthOfFieldFuzzyness());
    return g_sConsoleBuffer;
}

// PC 0x005CDB30
void D3DRender::RenderDepthOfField(IDirect3DTexture9* pTexture, const float* pView, const float* pProjection)
{
    if (!SettingsSerializer::GetSetting("Render", "DepthOfField", 1, false, true))
        return;

    IDirect3DSurface9* pDepthSurface = NULL;
    IDirect3DSurface9* pRenderTarget = NULL;
    IDirect3DSurface9* pFrameSurface = NULL;
    IDirect3DSurface9* pLowResSurface = NULL;
    cm_lpd3dDevice->GetRenderTarget(0, &pRenderTarget);
    cm_lpd3dDevice->GetDepthStencilSurface(&pDepthSurface);
    pTexture->GetSurfaceLevel(0, &pFrameSurface);
    cm_LowResFrameBufTargetTexture->GetSurfaceLevel(0, &pLowResSurface);

    // The frame goes blurred into the small target.
    Dx9State::SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
    cm_lpd3dDevice->SetTexture(0, pTexture);
    cm_lpd3dDevice->SetRenderTarget(0, pLowResSurface);
    cm_lpd3dDevice->SetDepthStencilSurface(NULL);
    cm_lpd3dDevice->SetPixelShader(NULL);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
    Dx9State::SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    Dx9State::SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    float fOffset = 0.0f;
    float fX;
    float fY;
    m_irVT.Begin(Aurora::PRIMITIVE_QUADS);
    for (int i = 0; i < 4; i++)
    {
        float fU = (i == 0 || i == 1 ? 0.0f : 1.0f) + fOffset;
        float fV = (i == 0 || i == 3 ? 0.0f : 1.0f) + fOffset;
        fX = i == 0 || i == 1 ? -1.0f : 1.0f;
        fY = i == 0 || i == 3 ? 1.0f : -1.0f;
        m_irVT.SetVertexData2f(Aurora::STREAM_TEXCOORD, fU, fV);
        m_irVT.SetVertexData4f(Aurora::STREAM_POSITION, fX, fY, 0.0f, 1.0f);
    }
    m_irVT.End(-1);

    // The small target is blended over the frame.
    cm_lpd3dDevice->SetRenderTarget(0, pRenderTarget);
    cm_lpd3dDevice->SetDepthStencilSurface(pDepthSurface);
    cm_lpd3dDevice->SetPixelShader(cm_hDecalPixelShader);
    Dx9State::SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    SetActiveTexture(0);
    AurTextureBindTID(0, false);
    cm_nD3DCurrentTID[0] = 0;
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    cm_lpd3dDevice->SetTexture(0, cm_LowResFrameBufTargetTexture);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]->Enable();
    m_pImmRender = &m_irVTC;
    BeginImmediatePrimitive(Aurora::PRIMITIVE_QUADS);
    for (int i = 0; i < 4; i++)
    {
        float fU = (i == 0 || i == 1 ? 0.0f : 1.0f) + DEPTH_OF_FIELD_TEXEL_OFFSET;
        float fV = (i == 0 || i == 3 ? 0.0f : 1.0f) + DEPTH_OF_FIELD_TEXEL_OFFSET;
        fX = i == 0 || i == 1 ? -1.0f : 1.0f;
        fY = i == 0 || i == 3 ? 1.0f : -1.0f;
        m_pImmRender->SetVertexDataDW(Aurora::STREAM_COLOR, DEPTH_OF_FIELD_COLOR);
        SetVertexData2f(Aurora::STREAM_TEXCOORD, fU, fV);
        SetVertexData4f(Aurora::STREAM_POSITION, fX, fY, 0.0f, 1.0f);
    }
    EndImmediatePrimitive();

    cm_lpd3dDevice->SetTexture(0, NULL);
    cm_lpd3dDevice->SetTexture(1, NULL);
    cm_lpd3dDevice->SetPixelShader(NULL);
    pFrameSurface->Release();
    pRenderTarget->Release();
    pDepthSurface->Release();
    pLowResSurface->Release();
}

// Dead code: not in the PC executable
void D3DRender::SetVertexColor(unsigned long nColor)
{
    m_pImmRender->SetVertexDataDW(Aurora::STREAM_COLOR, nColor);
}

// PC 0x005CDFC0
void D3DRender::RenderFrameToTexture(IDirect3DTexture9* pSource, IDirect3DTexture9* pTarget)
{
    int nWidth = g_nScreenWidth;
    if (cm_nAliasingMode != 0)
        nWidth *= 2;
    RenderOverlayHelper(0, pTarget, pSource, nWidth, g_nScreenHeight);
    IDirect3DSurface9* pBackBuffer;
    cm_lpd3dDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBackBuffer);
    cm_lpd3dDevice->SetRenderTarget(0, pBackBuffer);
    pBackBuffer->Release();
}

// Dead code: not in the PC executable
void D3DRender::RenderCurrentViewportToSurface(IDirect3DSurface9* pSurface, RECT* pRect)
{
    OutputDebugString("RenderCurrentViewportToSurface() is called!\n");
}

// Dead code: not in the PC executable
void D3DRender::RenderShockDistortion(IDirect3DTexture9* pTexture)
{
}

// PC 0x005CE030
void D3DRender::RenderAccumulationBlur(IDirect3DTexture9* pFrame, IDirect3DTexture9* pAccumulation)
{
    SetBlendFunc(Aurora::BLEND_ONE, Aurora::BLEND_ZERO);
    Vector vRatio;
    vRatio.m_fZ = vRatio.m_fY = vRatio.m_fX = D3DRender::m_fAccumulationRatio;
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX3]->Enable();
    cm_lpd3dDevice->SetTexture(0, pAccumulation);
    cm_nD3DCurrentTID[0] = 0;
    Dx9State::SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    Dx9State::SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetTexture(1, pFrame);
    cm_nD3DCurrentTID[1] = 0;
    Dx9State::SetSamplerState(1, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    Dx9State::SetSamplerState(1, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    Dx9State::SetSamplerState(1, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(1, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    SetActiveTexture(2);
    m_pAccumulationMaskTexture->Bind();
    SetActiveTexture(0);
    cm_nD3DCurrentTID[2] = 0;
    Dx9State::SetSamplerState(2, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    Dx9State::SetSamplerState(2, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    cm_lpd3dDevice->SetTexture(3, NULL);
    cm_lpd3dDevice->SetPixelShader(cm_hAccumulationShader);
    cm_lpd3dDevice->SetPixelShaderConstantF(0, Homogenize(vRatio, 1.0f), 1);
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX3]->Enable();
    m_pImmRender = &m_irVT3;

    // Half a texel, so that the corners of the quad meet the centres of the texels.
    float fOffsetU = 0.5f / (float)g_nScreenWidth;
    float fOffsetV = 0.5f / (float)g_nScreenHeight;
    BeginImmediatePrimitive(Aurora::PRIMITIVE_QUADS);
    for (int i = 0; i < 4; i++)
    {
        SetVertexData2f(Aurora::STREAM_TEXCOORD, (i == 0 || i == 1 ? 0.0f : 1.0f) + fOffsetU,
                                      (i == 0 || i == 3 ? 0.0f : 1.0f) + fOffsetV);
        SetVertexData2f(Aurora::STREAM_TEXCOORD1, (i == 0 || i == 1 ? 0.0f : 1.0f) + fOffsetU,
                                      (i == 0 || i == 3 ? 0.0f : 1.0f) + fOffsetV);
        SetVertexData2f(Aurora::STREAM_TEXCOORD2, (i == 0 || i == 1 ? 0.0f : 1.0f) + fOffsetU,
                                      (i == 0 || i == 3 ? 0.0f : 1.0f) + fOffsetV);
        SetVertexData4f(Aurora::STREAM_POSITION, i == 0 || i == 1 ? -1.0f : 1.0f,
                                      i == 0 || i == 3 ? 1.0f : -1.0f, 0.0f, 1.0f);
    }
    EndImmediatePrimitive();

    cm_lpd3dDevice->SetPixelShader(NULL);
    for (int nStage = 0; nStage < 4; nStage++)
    {
        cm_lpd3dDevice->SetTexture(nStage, NULL);
        cm_nD3DCurrentTID[nStage] = 0;
    }
}

// PC 0x005C98C0
void D3DRender::SetFilmNoiseTexture(CAurTexture* pTexture)
{
    if (m_pFilmNoiseTexture != NULL)
        AurTextureRelease(m_pFilmNoiseTexture);
    m_pFilmNoiseTexture = pTexture;
    if (pTexture != NULL)
        AurTextureAddRef(pTexture);
}

// PC 0x005C98F0
void D3DRender::SetShockDistortionTexture(CAurTexture* pTexture)
{
    if (m_pShockDistortionTexture != NULL)
        AurTextureRelease(m_pShockDistortionTexture);
    m_pShockDistortionTexture = pTexture;
    if (pTexture != NULL)
        AurTextureAddRef(pTexture);
}

// Dead code: not in the PC executable
void D3DRender::SetHeatDistortionTexture(CAurTexture* pTexture)
{
    if (m_pHeatDistortionTexture != NULL)
        AurTextureRelease(m_pHeatDistortionTexture);
    m_pHeatDistortionTexture = pTexture;
    if (pTexture != NULL)
        AurTextureAddRef(pTexture);
}

// PC 0x005C9920
void D3DRender::SetAccumulationMaskTexture(CAurTexture* pTexture)
{
    if (m_pAccumulationMaskTexture != NULL)
        AurTextureRelease(m_pAccumulationMaskTexture);
    m_pAccumulationMaskTexture = pTexture;
    if (pTexture != NULL)
        AurTextureAddRef(pTexture);
}

// The pixel shaders of the first version of the PC renderer; the game loads the compiled files of shaderpc in their place.
char cPassv0PS[] =
    "ps_1_1\n"
    "mov r0, v0\n";

char cPassv1PS[] =
    "ps_1_1\n"
    "mov r0, v1\n";

char cPasst0PS[] =
    "ps_1_1\n"
    "tex t0\n"
    "mov r0, t0\n";

char cPasst1PS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "mov r0, t1\n";

char cPasst2PS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "mov r0, t2\n";

char cPasst3PS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "tex t3\n"
    "mov r0, t3\n";

char cPass0coordPS[] =
    "ps_1_1\n"
    "texcoord t0\n"
    "mov r0, t0\n";

char cPass1coordPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "texcoord t1\n"
    "mov r0, t1\n";

char cPass2coordPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "texcoord t2\n"
    "mov r0, t2\n";

char cPass3coordPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "texcoord t3\n"
    "mov r0, t3\n";

char cDecalPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "mul r0, t0, v0\n";

char cTintedDecalPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "mov r1, c0\n"
    "mad r0.a, c0.a, t0.a, 1-r1.a \n"
    "mad r0.rgb, t0, v0, r1_bx2 \n"
    "+mul r0.a, r0.a, c1.a \n";

char cTintedDecalRimLightPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t3 \n"
    "mul r0, 1-t0.a, t3 \n"
    "mul r0, v1, r0 \n"
    "mad r1, r0, t0, r0\n"
    "mad_sat r0.rgb, t0, v0, c0\n"
    "+mad r0.a, c0.a, t0.a, c0.a \n"
    "add r0.rgb, r0, r1 \n"
    "+mul r0.a, r0.a, c1.a \n";

char cDecalRimLightTintMaskPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t3\n"
    "mov r0, t0\n"
    "cnd r1, r0.a, c0, c1\n"
    "mad_sat r1.rgb, t0, v0, r1_bx2\n"
    "cnd_x2 r0, r0.a, r0_bias, r0\n"
    "mul r0.rgb, 1-r0.a, t3\n"
    "mul r0, r0, v1\n"
    "add r0, r0, r1\n";

char cDecalAlpha4PS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "tex t3\n"
    "mul r0, t0, c0\n"
    "mad r0, t1, c1, r0\n"
    "mad r0, t2, c2, r0\n"
    "mad r0, t3, c3, r0\n"
    "mul r0.rgb, r0, v0\n"
    "+mov r0.a, v0.a\n";

char cDecalModulatePS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "mul r0, t0, v0 \n";

char cDecal4PS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "tex t3\n"
    "mov r0, t0\n"
    "add r0, r0, t1\n"
    "add r0, r0, t2\n"
    "add r0, r0, t3\n";

char cDecal3PS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "mov r0, t0\n"
    "add r0, r0, t1\n"
    "add r0, r0, t2\n";

char cFogPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "mul r0, t0, v0 \n"
    "mul r1, r0, v1 \n"
    "mul r0, 1-v1, c0 \n"
    "add r0.rgb, r1, r0 \n"
    "mov     r0.a, t0.a \n";

char cDecalReplace4PS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mov r0, t0\n";

char cDecalReplace3PS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mov r0, t0\n";

char cEnvPS[] =
    "ps_1_1 \n"
    "tex t3 \n"
    "mad r0.rgba, t3, v1, v0 \n";

char cDecalOnly4PS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mov r0, t0\n";

char cGlazeEnv4PS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mad r0.rgb, v1.a, t2, 1-v1.a \n"
    "+mov r0.a, c1.a\n";

char cGlazeEnv3PS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "mad r0.rgb, v1.a, t2, 1-v1.a \n"
    "+mov r0.a, c0.a\n";

char cGlazeLightmapDecalPS[] =
    "ps_1_1 \n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "tex t3\n"
    "add r0.rgb, v0, t3 \n"
    "+mov r1.a, t0.a\n"
    "mad r0.rgb, r0, t0, c1\n"
    "+add_sat r0.a, v1.a, c0.b\n"
    "mad r1.a, 1-r1.a, r0.a, r1.a\n"
    "mul r1.rgb, t2, 1-r1.a\n"
    "mad r0.rgb, r0, r1.a, r1\n"
    "+mov r0.a, r1.a\n";

char cGlazeColorDecalPS[] =
    "ps_1_1 \n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "tex t3\n"
    "add_sat r0.rgb, t0, c1 \n"
    "+mad r1.a, 1-t0.a, c0.a, t0.a\n"
    "mul r1.rgb, r0, v0\n"
    "mad r0.rgb, r0, v1, r0\n"
    "+add_sat r0.a, v1.a, c0.b\n"
    "mad r1.a, 1-r1.a, r0.a, r1.a\n"
    "mul r1.rgb, t2, 1-r1.a\n"
    "mad r0.rgb, r0, r1.a, r1\n";

char cDecalRimLightPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "texcoord t1 \n"
    "tex t3 \n"
    "mul r0, v1, t3\n"
    "mul r1, t0, v0\n"
    "mad r0.rgb, r0, 1-t0.a, r1 \n"
    "+mul r0.a, r0.a, c0.a \n"
    "mov r1.rgb, c1\n"
    "add r0.rgb, r0, r1_bx2 \n";

char cBumpedDecalOnlyPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mul  r0, t0, v0\n"
    "mov  r1, c0\n"
    "add  r0.rgb, r0, r1_bx2 \n"
    "dp3 r1, t2_bx2, t3_bx2 \n"
    "mad  r0.a, r0.a, c0.a, r1.a \n";

char cBumpedDecalOnly4PS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mul  r0, t0, v0\n"
    "mov  r1, c0\n"
    "add  r0.rgb, r0, r1_bx2 \n"
    "dp3 r1, t2_bx2, t3_bx2 \n"
    "mad  r0.a, r0.a, c0.a, r1.a \n";

char cBumpedDecalPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "texcoord t2 \n"
    "tex t3 \n"
    "dp3_sat r0, t1_bx2, t2_bx2\n"
    "dp3_sat r1, t1_bx2, v0_bx2\n"
    "mul r0, c0, r0\n"
    "mad r1, c1, r1, r0\n"
    "dp3_sat r0, t1_bx2, v1_bx2 \n"
    "mad r1, r0, c2, r1 \n"
    "mad r1, r1, t0, r1 \n"
    "mad r0, r1, 1-t0.a, r0 \n";

char cBumpedEnvPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "texm3x3pad t1, t0_bx2 \n"
    "texm3x3pad t2, t0_bx2\n"
    "texm3x3vspec t3, t0_bx2\n"
    "mul r0, c0.a, t3 \n"
    "mul r0, r0, v0 \n";

char cBumpedIrradiancePS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "texcoord t2 \n"
    "tex t3 \n"
    "dp3_sat r0, t1_bx2, t2_bx2\n"
    "dp3_sat r1, t1_bx2, v0_bx2\n"
    "mul r0, c0, r0\n"
    "mad r1, c1, r1, r0\n"
    "dp3_sat r0, t1_bx2, v1_bx2 \n"
    "mad r1, r0, c2, r1 \n"
    "mad r1, r1, t0, r1 \n"
    "mad r0, r1, 1-t0.a, r0 \n";

char cIrradianceSphereMapLightPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mul r0.rgb, c1.a, v0\n"
    "mul r1.rgb, t1, c0\n"
    "mul r1.rgb, r0, r1\n"
    "mul r0.rgb, v1, t3\n"
    "mad_sat  r1.rgb, t0, v0, c1 \n"
    "+mul r0.a, c0.a, t2.b \n"
    "add  r0.rgb, r0, r1 \n";

char cIrradianceSphereMapColorPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mul r0.rgb, c1.a, v0\n"
    "mul r1.rgb, t1, c0\n"
    "mul r1.rgb, r0, r1\n"
    "mul r0.rgb, v1, t3\n"
    "mad_sat  r1.rgb, t0, v0, c1 \n"
    "+mul r0.a, c0.a, t2.b \n"
    "add  r0.rgb, r0, r1 \n";

char cFresnelLightPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mul  r0.rgb, c1.a, 1-t0.a\n"
    "mul  r1.rgb, t3, c0\n"
    "mul  r0.rgb, r0, r1 \n"
    "add  r0.rgb, r0, r1 \n"
    "+mul r0.a, c0.a, t2.b \n";

char cFresnelColorPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mul  r0.rgb, c1.a, 1-t0.a\n"
    "mul  r1.rgb, t3, c0\n"
    "mul  r0.rgb, r0, r1 \n"
    "add  r0.rgb, r0, r1 \n"
    "+mul r0.a, c0.a, t2.b \n";

char cOverlayLMPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "mul r0.rgb, t0, v0 \n"
    "+mov r0.a, v0.a\n"
    "mov r1.rgb, t1 \n"
    "+mov r1.a, v0.a\n"
    "mul r1, r1, 1-t0.a \n"
    "add r0, r0, r1 \n";

char cLightMapPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "mov r1, c0\n"
    "add r0.rgb, t1, v0 \n"
    "+mad r0.a, c0.a, t0.a, 1-r1.a \n"
    "mad r0.rgb, t0, r0, r1_bx2 \n"
    "+mul r0.a, r0.a, c1.a \n";

char cDecalColorPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "mov r1, c0\n"
    "add r0.rgb, v0, v1 \n"
    "+mad r0.a, c0.a, t0.a, 1-r1.a \n"
    "mad r0.rgb, r0, t0, r1_bx2 \n"
    "+mul r0.a, r0.a, c1.a \n";

char cLightMapOnlyPS[] =
    "ps_1_1 \n"
    "tex t1 \n"
    "add r0, t1, v0 \n";

char cColorOnlyPS[] =
    "ps_1_1 \n"
    "add r0, v0, v1 \n";

char cBumpyShinyPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "texm3x3pad t1, t0_bx2 \n"
    "texm3x3pad t2, t0_bx2\n"
    "texm3x3vspec t3, t0_bx2\n"
    "mul r0.rgb, t3, v0\n"
    "+mov r0.a, c0.a\n";

char cBumpShinyUnlitPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "texm3x3pad t1, t0_bx2 \n"
    "texm3x3pad t2, t0_bx2\n"
    "texm3x3vspec t3, t0_bx2\n"
    "mov r0, t3 \n";

char cBumpyShinyOceanPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "texm3x3pad t1, t0_bx2 \n"
    "texm3x3pad t2, t0_bx2\n"
    "texm3x3vspec t3, t0_bx2\n"
    "mov r0, t3 \n";

char cPerPixelFlarePS[] =
    "ps_1_1\n"
    "def c0, 1.f, 0., 0., 0.f\n"
    "def c1, 0.f, 1.f, 0.f, 0.f\n"
    "def c2, 0.f, 0.f, 1.f, 0.f\n"
    "tex t0\n"
    "texreg2ar t1, t0\n"
    "texreg2gb t2, t0\n"
    "texreg2gb t3, t0\n"
    "mul r0, t1, c0\n"
    "mad r0, t2, c1, r0\n"
    "mad r0, t3, c2, r0\n";

char cAccumulationPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "add r0, t0, t1\n";

char cShockDistortionPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "texm3x2pad t1, t0_bx2\n"
    "texm3x2tex t2, t0_bx2\n"
    "add r0, t2, c0\n";

char cSingleSaturationPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "dp3 r0, c0, t0\n";

char cOverbrightenPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "dp3 r0, c0, t0\n"
    "mul r0, r0, c1\n";

char cBlurPS[] =
    "ps_1_1\n"
    "tex t0\n"
    "tex t1\n"
    "tex t2\n"
    "mul r1.rgb, t2, c0\n"
    "mul r0.rgb, r1, t0\n"
    "mad r0.rgb, 1-r1, t1, r0\n"
    "+mov r0.a, c0.a\n";

char cSaturationPS[] =
    "ps_1_1\n"
    "def c0, 1.f, 0., 0., 0.f\n"
    "def c1, 0.f, 1.f, 0.f, 0.f\n"
    "def c2, 0.f, 0.f, 1.f, 0.f\n"
    "tex t0\n"
    "texreg2ar t1, t0\n"
    "texreg2gb t2, t0\n"
    "texreg2gb t3, t0\n"
    "mul r0.rgb, t1, c0\n"
    "mad r0.rgb, t2, c1, r0\n"
    "mad r0.rgb, t3, c2, r0\n"
    "+mul r0.a, v0.a, t0.a \n";

char cFullScreenShadowPS[] =
    "ps_1_1 \n"
    "tex t0 \n"
    "tex t1 \n"
    "tex t2 \n"
    "tex t3 \n"
    "mul r0.a, t0.a, c0.a\n"
    "mad r0.a, t1.a, c0.a, r0.a\n"
    "mul r1.a, t2.a, c0.a\n"
    "mad r1.a, t3.a, c0.a, r1.a\n"
    "mov r0.rgb, c1 \n"
    "+add r0.a, r0.a, r1.a \n";

char cDepthOfFieldShader64PS[] =
    "ps_1_1 \n"
    "def    c0, 0.5f, 0.5f, 0.f, 0.f\n"
    "def    c1, 1.f,  1.f,  0.f, 0.f\n"
    "def    c2, 1.f,  1.f,  0.f, 0.f\n"
    "def    c5, 0.f,  0.f,  0.f, 0.498039215\n"
    "tex    t0\n"
    "tex    t1\n"
    "sub    r1, t0, c0\n"
    "mul_x4 r0, c1, r1\n"
    "mad_x4 r1, c2, r1, r0\n"
    "mul_x4 r1.a, r1.a, 1-r1.a\n"
    "mov_x4 r1.a, r1.a\n";

char cDepthOfFieldShader256PS[] =
    "ps_1_1 \n"
    "def    c0, 0.5f, 0.5f, 0.f, 0.f\n"
    "def    c1, 1.f,  1.f,  0.f, 0.f\n"
    "def    c2, 1.f,  1.f,  0.f, 0.f\n"
    "def    c5, 0.f,  0.f,  0.f, 0.498039215\n"
    "tex    t0\n"
    "tex    t1\n"
    "sub    r1, t0, c0\n"
    "mul_x4 r0, c1, r1\n"
    "mov_x4 r0, r0\n"
    "mad_x4 r1, c2, r1, r0\n"
    "add_x4 r1.a, r1.a, r1.b\n"
    "mul_x4 r1.a, r1.a, 1-r1.a\n"
    "mov_x4 r1.a, r1.a\n";
float D3DRender::cm_fPixelFlareThreshhold[4] = { 0.92f, 0.85f, 0.85f, 2.0f };
bool D3DRender::cm_bPixelFlareThreshholdDirty = true;
Vector D3DRender::m_vSaturation0Multiplier(1.0f, 1.0f, 1.0f);
Vector D3DRender::m_vSaturation1Multiplier(1.0f, 1.0f, 1.0f);
float D3DRender::cm_fDepthOfFieldFocusCenter = 5.0f;
float D3DRender::cm_fDepthOfFieldFocusWidth = 1.0f;
int D3DRender::cm_nDepthOfFieldFuzzyness = 2;
int visualizepass6 = 1;
int doframebuffer = 1;
int D3DRender::cm_nResetAliasingMode = 1;
int D3DRender::cm_nXFontTextureWidth = 640;
int D3DRender::cm_nXFontTextureHeight = 80;
int D3DRender::cm_nXFontBlockingHandle = -1;
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

void D3DRender::BeginFrameBufferModifications()
{
}

// PC 0x005C9950
void D3DRender::EnableSpeedBlur()
{
    if (!m_bSpeedBlurEnabled)
        cm_bInitSpeedBlur = true;
    m_bSpeedBlurEnabled = true;
}

static Vector distortionadd(0.0f, 0.0f, 0.0f);
//

// PC 0x005CE480
void D3DRender::FrameBufferModifications(unsigned long nFlags)
{
    if (!doframebuffer || cm_FrameBufTargetTexture == NULL)
        return;

    IDirect3DSurface9* pBackBuffer;
    IDirect3DSurface9* pRenderTarget;
    IDirect3DSurface9* pFrameSurface;
    D3DVIEWPORT9 viewport;
    cm_lpd3dDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBackBuffer);
    cm_lpd3dDevice->GetRenderTarget(0, &pRenderTarget);
    cm_lpd3dDevice->GetViewport(&viewport);
    pRenderTarget->Release();
    cm_FrameBufTargetTexture->GetSurfaceLevel(0, &pFrameSurface);

    D3DXMATRIX mOrtho;
    D3DXMatrixOrthoOffCenterRH(&mOrtho, -1.0f, 1.0f, -1.0f, 1.0f, -1.0f, 1.0f);
    SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    const float* pProjection = (const float*)GetCurrentMatrix();
    PushCurrentMatrix();
    LoadMatrix((const float*)&mOrtho);
    SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    const float* pView = (const float*)GetCurrentMatrix();
    PushCurrentMatrix();
    LoadMatrixIdentity();
    SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    PushCurrentMatrix();
    LoadMatrixIdentity();
    SetUpMatrixConstantsForShaders();
    cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);

    Dx9State::SetRenderState(D3DRS_FOGENABLE, FALSE);
    Dx9State::SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    Dx9State::SetRenderState(D3DRS_ZENABLE, FALSE);
    Dx9State::SetRenderState(D3DRS_LIGHTING, FALSE);
    D3DRender::SetDepthMask(FALSE);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
    Dx9State::SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
    Dx9State::SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);

    if (visualizepass6 && m_bSpeedBlurEnabled && (nFlags & FRAMEBUFFER_SPEED_BLUR))
    {
        if (cm_nResetAliasingMode == 0 && !cm_bInitSpeedBlur)
        {
            cm_lpd3dDevice->StretchRect(pBackBuffer, NULL, pFrameSurface, NULL, D3DTEXF_NONE);
            RenderAccumulationBlur(cm_FrameBufTargetTexture, cm_LowResFrameBufTargetTexture);
        }
        cm_lpd3dDevice->StretchRect(pBackBuffer, NULL, pFrameSurface, NULL, D3DTEXF_NONE);
        Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        RenderFrameToTexture(cm_FrameBufTargetTexture, cm_LowResFrameBufTargetTexture);
        cm_bInitSpeedBlur = false;
    }
    if (nFlags & FRAMEBUFFER_OVERBRIGHTEN)
    {
        if (!cm_bBrightenUseGamma)
            cm_lpd3dDevice->StretchRect(pBackBuffer, NULL, pFrameSurface, NULL, D3DTEXF_NONE);
        RenderOverlayOverbrighten(cm_FrameBufTargetTexture);
    }
    if ((nFlags & FRAMEBUFFER_CONVOLUTION) && RenderSystem::r_settings.m_bBloomLighting)
    {
        cm_lpd3dDevice->StretchRect(pBackBuffer, NULL, pFrameSurface, NULL, D3DTEXF_NONE);
        RenderOverlayConvolution(cm_FrameBufTargetTexture);
    }
    if (nFlags & FRAMEBUFFER_FORCE_DISTORTION)
    {
        cm_lpd3dDevice->StretchRect(pBackBuffer, NULL, pFrameSurface, NULL, D3DTEXF_NONE);
    }
    if (cm_bDepthOfFieldEnabled && (nFlags & FRAMEBUFFER_DEPTH_OF_FIELD))
    {
        cm_lpd3dDevice->StretchRect(pBackBuffer, NULL, pFrameSurface, NULL, D3DTEXF_NONE);
        RenderDepthOfField(cm_FrameBufTargetTexture, pView, pProjection);
    }
    if (m_bSaturationEnabled && (nFlags & FRAMEBUFFER_SATURATION))
    {
        cm_lpd3dDevice->StretchRect(pBackBuffer, NULL, pFrameSurface, NULL, D3DTEXF_NONE);
        RenderSaturationAdjustment(cm_FrameBufTargetTexture);
    }
    if (cm_bEnableFlash && (nFlags & FRAMEBUFFER_FLASH))
    {
        cm_bEnableFlash = false;
        cm_lpd3dDevice->Clear(0, NULL, D3DCLEAR_TARGET, FRAMEBUFFER_FLASH_COLOR, 0.0f, 0);
    }
    pFrameSurface->Release();
    pBackBuffer->Release();

    SetBlendFunc(Aurora::BLEND_SRC_ALPHA, Aurora::BLEND_ONE_MINUS_SRC_ALPHA);
    Dx9State::SetRenderState(D3DRS_COLORVERTEX, FALSE);
    Dx9State::SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_MATERIAL);
    Dx9State::SetRenderState(D3DRS_ALPHATESTENABLE, TRUE);
    Dx9State::SetRenderState(D3DRS_ZENABLE, TRUE);
    Dx9State::SetRenderState(D3DRS_LIGHTING, TRUE);
    D3DRender::SetDepthMask(TRUE);
    SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
    PopCurrentMatrix();
    SetMatrixMode(Aurora::TRANSFORM_PROJECTION);
    PopCurrentMatrix();
    SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
    PopCurrentMatrix();
}

// PC 0x005C9970
void D3DRender::EndFrameBufferModifications()
{
    if (doframebuffer)
        cm_nResetAliasingMode = 0;
}

// Dead code: not in the PC executable
IDirect3DSurface9* D3DRender::GetXFontSurface()
{
    if (!cm_XFontTexture)
        cm_lpd3dDevice->CreateTexture(cm_nXFontTextureWidth, cm_nXFontTextureHeight, 1, 0, D3DFMT_A8R8G8B8,
                                      D3DPOOL_DEFAULT, &cm_XFontTexture, NULL);
    IDirect3DSurface9* pSurface;
    cm_XFontTexture->GetSurfaceLevel(0, &pSurface);
    return pSurface;
}

// Dead code: not in the PC executable
void D3DRender::GetXFontSpace(int* pnX, int* pnY, int nWidth, int nHeight)
{
    if (cm_nXFontNextFreeX + nWidth > cm_nXFontTextureWidth)
    {
        cm_nXFontNextFreeX = 0;
        cm_nXFontNextFreeY += cm_nXFontBlockHeight;
        cm_nXFontBlockHeight = 0;
    }
    cm_nXFontBlockHeight = max(cm_nXFontBlockHeight, nHeight);
    if (cm_nXFontNextFreeY + cm_nXFontBlockHeight > cm_nXFontTextureHeight)
    {
        cm_nXFontNextFreeX = 0;
        cm_nXFontNextFreeY = 0;
        cm_nXFontBlockHeight = nHeight;
    }
    RECT rcSpace;
    rcSpace.left = cm_nXFontNextFreeX;
    rcSpace.top = cm_nXFontNextFreeY;
    rcSpace.right = cm_nXFontNextFreeX + nWidth;
    rcSpace.bottom = cm_nXFontNextFreeY + nHeight;
    D3DLOCKED_RECT lock;
    cm_XFontTexture->LockRect(0, &lock, &rcSpace, D3DLOCK_NOOVERWRITE);
    unsigned char* pRow = (unsigned char*)lock.pBits;
    for (int i = 0; i < nHeight; i++)
    {
        memset(pRow, 0, nWidth * 4);
        pRow += lock.Pitch;
    }
    cm_XFontTexture->UnlockRect(0);
    *pnX = cm_nXFontNextFreeX;
    *pnY = cm_nXFontNextFreeY;
    cm_nXFontNextFreeX += nWidth;
}

// Dead code: not in the PC executable
void D3DRender::DrawXFontSurface(IDirect3DSurface9* pSurface, int nSourceX, int nSourceY, int nWidth, int nHeight,
                                 int nX, int nY, float fScale, const Vector& vCenter)
{
    cm_VertexProgramManager.m_apPrograms[VERTEX_PROGRAM_FF_TEX1]->Enable();
    SetUpMatrixConstantsForShaders();
    cm_VertexProgramManager.SetFFDiffuseColor(1.0f, 1.0f, 1.0f, 1.0f);
    cm_lpd3dDevice->SetPixelShader(NULL);
    cm_lpd3dDevice->SetTexture(0, cm_XFontTexture);
    cm_nD3DCurrentTID[0] = 0;
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
    int nViewportWidth;
    int nViewportHeight;
    if (AurGUIGlobals::cm_nCurrentViewport >= 0)
    {
        nViewportWidth = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_WIDTH];
        nViewportHeight = AurGUIGlobals::cm_nViewportStack[AurGUIGlobals::cm_nCurrentViewport][VIEWPORT_HEIGHT];
    }
    else
    {
        D3DVIEWPORT9 viewport;
        cm_lpd3dDevice->GetViewport(&viewport);
        nViewportWidth = viewport.Width;
        nViewportHeight = viewport.Height;
    }
    float fLeft = (float)nX / (float)nViewportWidth;
    float fRight = (float)(nX + nWidth) / (float)nViewportWidth;
    float fTop = 1.0f - (float)nY / (float)nViewportHeight;
    float fBottom = 1.0f - (float)(nY + nHeight) / (float)nViewportHeight;
    float fCenterX = vCenter.m_fX / (float)nViewportWidth;
    float fCenterY = vCenter.m_fY / (float)nViewportHeight;
    fLeft = (fLeft - fCenterX) * fScale + fCenterX;
    fRight = (fRight - fCenterX) * fScale + fCenterX;
    fTop = (fTop - fCenterY) * fScale + fCenterY;
    fBottom = (fBottom - fCenterY) * fScale + fCenterY;
    // Half a texel, so that the corners of the quad meet the centres of the texels.
    float fU = (float)nSourceX + 0.5f;
    float fV = (float)nSourceY + 0.5f;
    RenderVertexVT aVertices[4];
    aVertices[0].position[0] = fLeft;
    aVertices[0].position[1] = fTop;
    aVertices[0].position[2] = 0.0f;
    aVertices[0].u = fU;
    aVertices[0].v = fV;
    aVertices[1].position[0] = fLeft;
    aVertices[1].position[1] = fBottom;
    aVertices[1].position[2] = 0.0f;
    aVertices[1].u = fU;
    aVertices[1].v = fV + (float)nHeight;
    aVertices[2].position[0] = fRight;
    aVertices[2].position[1] = fBottom;
    aVertices[2].position[2] = 0.0f;
    aVertices[2].u = fU + (float)nWidth;
    aVertices[2].v = fV + (float)nHeight;
    aVertices[3].position[0] = fRight;
    aVertices[3].position[1] = fTop;
    aVertices[3].position[2] = 0.0f;
    aVertices[3].u = fU + (float)nWidth;
    aVertices[3].v = fV;
    DrawGuiElement(false, aVertices, 4, NULL, NULL, 0xFFFFFFFF, cm_XFontTexture);
}

// Dead code: not in the PC executable
void D3DRender::SetXFontSurfaceDirty()
{
    cm_nXFontNextFreeY = cm_nXFontTextureHeight;
}

// PC 0x005C9990
void D3DRender::ResetAntiAliasingFrameBuffer(int nMode)
{
    int nWidth;
    int nHeight;
    if (nMode == 0)
    {
        nWidth = g_nScreenWidth;
        nHeight = g_nScreenHeight;
    }
    else if (nMode == 2)
    {
        nWidth = g_nScreenWidth * 2;
        nHeight = g_nScreenHeight;
    }

    cm_nAliasingMode = nMode;
    cm_nResetAliasingMode = 1;
    if (cm_FrameBufTargetTexture)
        cm_FrameBufTargetTexture->Release();
    if (cm_LowResFrameBufTargetTexture)
        cm_LowResFrameBufTargetTexture->Release();
    cm_lpd3dDevice->CreateTexture(nWidth, nHeight, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8,
                                  D3DPOOL_DEFAULT, &cm_FrameBufTargetTexture, NULL);
    cm_lpd3dDevice->CreateTexture(200, 150, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8,
                                  D3DPOOL_DEFAULT, &cm_LowResFrameBufTargetTexture, NULL);
    cm_lpd3dDevice->CreateDepthStencilSurface(nWidth, nHeight, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0,
                                              FALSE, &cm_TextureDepthBuffer, NULL);
}

// PC 0x005C9A60
void D3DRender::GetStencilBits(int* pnBits)
{
    IDirect3DSurface9* pSurface;
    if (FAILED(cm_lpd3dDevice->GetDepthStencilSurface(&pSurface)))
    {
        *pnBits = 0;
        return;
    }
    D3DSURFACE_DESC desc;
    pSurface->GetDesc(&desc);
    if (desc.Format != D3DFMT_D24S8)
    {
        pSurface->Release();
        return;
    }
    *pnBits = 8;
    pSurface->Release();
}

// PC 0x005CE9F0
void D3DRender::BindTexture(Aurora::AuroraEnableEnums nTarget, unsigned int nTexture)
{
    if (nTexture == 0)
    {
        cm_lpd3dDevice->SetTexture(cm_uiCurrentStage, NULL);
        cm_nD3DCurrentTID[cm_uiCurrentStage] = 0;
        return;
    }
    cm_nCurrentProcessingTextureIndex = nTexture;
    IDirect3DBaseTexture9* pTexture = cm_listTextureList[nTexture];
    TextureInfo* pInfo = cm_listTextureInfo[nTexture];
    cm_pCurrentProcessingTexture = pTexture;
    if (pTexture == NULL)
        return;
    Aurora::AuroraTexParamTargets nParamTarget = pInfo->m_nTarget ? Aurora::TEXPARAM_TARGET_CUBE_MAP : Aurora::TEXPARAM_TARGET_2D;
    SetTextureParameteri(nParamTarget, Aurora::TEXPARAM_WRAP_S, pInfo->m_nWrapS);
    SetTextureParameteri(nParamTarget, Aurora::TEXPARAM_WRAP_T, pInfo->m_nWrapT);
    SetTextureParameteri(nParamTarget, Aurora::TEXPARAM_WRAP_R, pInfo->m_nWrapR);
    SetTextureParameteri(nParamTarget, Aurora::TEXPARAM_MAG_FILTER, pInfo->m_nMagFilter);
    SetTextureParameteri(nParamTarget, Aurora::TEXPARAM_MIN_FILTER, pInfo->m_nMinFilter);
    if (pInfo->m_nMipFilter == Aurora::TEXPARAM_NEAREST)
        Dx9State::SetSamplerState(cm_uiCurrentStage, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
    else if (pInfo->m_nMipFilter == Aurora::TEXPARAM_LINEAR)
        Dx9State::SetSamplerState(cm_uiCurrentStage, D3DSAMP_MIPFILTER, D3DTEXF_LINEAR);
    else
        Dx9State::SetSamplerState(cm_uiCurrentStage, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
    cm_lpd3dDevice->SetTexture(cm_uiCurrentStage, pTexture);
    cm_nD3DCurrentTID[cm_uiCurrentStage] = nTexture;
    if (pInfo->m_nTarget)
    {
        Dx9State::SetSamplerState(cm_uiCurrentStage, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(cm_uiCurrentStage, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);
        Dx9State::SetSamplerState(cm_uiCurrentStage, D3DSAMP_ADDRESSW, D3DTADDRESS_CLAMP);
    }
}

// PC 0x005C9AC0
void D3DRender::SetTransform(Aurora::AuroraTransStates nState)
{
    DWORD dwPreviousState = cm_dwCurrentTransformState;
    cm_dwCurrentTransformState = nState;
    switch (nState)
    {
    case Aurora::TRANSFORM_MODELVIEW:
        cm_lpd3dDevice->SetTransform(D3DTS_WORLD, cm_pWorldStack->GetTop());
        break;
    case Aurora::TRANSFORM_PROJECTION:
        cm_lpd3dDevice->SetTransform(D3DTS_VIEW, cm_pViewStack->GetTop());
        break;
    case Aurora::TRANSFORM_TEXTURE:
    {
        IDirect3DBaseTexture9* pTexture0 = 0;
        IDirect3DBaseTexture9* pTexture1 = 0;
        IDirect3DBaseTexture9* pTexture2 = 0;
        IDirect3DBaseTexture9* pTexture3 = 0;
        cm_lpd3dDevice->GetTexture(0, &pTexture0);
        cm_lpd3dDevice->GetTexture(1, &pTexture1);
        cm_lpd3dDevice->GetTexture(2, &pTexture2);
        cm_lpd3dDevice->GetTexture(3, &pTexture3);
        if (pTexture0)
        {
            cm_lpd3dDevice->SetTransform(D3DTS_TEXTURE0, cm_pTextureStack->GetTop());
            pTexture0->Release();
        }
        if (pTexture1)
        {
            cm_lpd3dDevice->SetTransform(D3DTS_TEXTURE1, cm_pTextureStack->GetTop());
            pTexture1->Release();
        }
        if (pTexture2)
        {
            cm_lpd3dDevice->SetTransform(D3DTS_TEXTURE2, cm_pTextureStack->GetTop());
            pTexture2->Release();
        }
        if (pTexture3)
        {
            cm_lpd3dDevice->SetTransform(D3DTS_TEXTURE3, cm_pTextureStack->GetTop());
            pTexture3->Release();
        }
        break;
    }
    case Aurora::TRANSFORM_PERSPECTIVE:
        cm_lpd3dDevice->SetTransform(D3DTS_PROJECTION, cm_pProjectionStack->GetTop());
        break;
    }
    cm_dwCurrentTransformState = dwPreviousState;
}
// PC 0x005C9CA0
void D3DRender::SetFogMode(Aurora::AuroraFogModes nMode)
{
    cm_lpd3dDevice->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
}
// PC 0x005C9CC0
void D3DRender::SetFogModef(Aurora::AuroraEnableEnums nMode, float fValue)
{
    cm_lpd3dDevice->SetRenderState(enableTranslationTable[nMode], F2DW(fValue));
}
// PC 0x005C9CF0
void D3DRender::SetFogModev(Aurora::AuroraEnableEnums nMode, const Vector& vValue)
{
    cm_lpd3dDevice->SetRenderState(enableTranslationTable[nMode],
                                   D3DCOLOR_ARGB(0, (int)(vValue.m_fX * 255.0f),
                                                 (int)(vValue.m_fY * 255.0f),
                                                 (int)(vValue.m_fZ * 255.0f)));
}
// PC 0x005C9DA0
void D3DRender::SetTextureParameteri(Aurora::AuroraTexParamTargets nTarget,
                                     Aurora::AuroraTexParamModes nMode, int nValue)
{
    DWORD nState;
    switch (nValue)
    {
    case Aurora::TEXPARAM_CLAMP:
    case Aurora::TEXPARAM_CLAMP_TO_EDGE:
        nState = D3DTADDRESS_CLAMP;
        break;
    case Aurora::TEXPARAM_REPEAT:
    case Aurora::TEXPARAM_NEAREST:
        nState = D3DTADDRESS_WRAP;
        break;
    case Aurora::TEXPARAM_LINEAR:
        nState = D3DTADDRESS_MIRROR;
        break;
    case Aurora::TEXPARAM_LINEAR_MIPMAP_LINEAR:
        nState = D3DTEXF_LINEAR;
        Dx9State::SetSamplerState(0, D3DSAMP_MIPFILTER, nState);
        break;
    case Aurora::TEXPARAM_LINEAR_MIPMAP_NEAREST:
        nState = D3DTEXF_POINT;
        Dx9State::SetSamplerState(0, D3DSAMP_MIPFILTER, nState);
        break;
    case Aurora::TEXPARAM_LINEAR_MIPMAP_NONE:
        nState = D3DTEXF_NONE;
        Dx9State::SetSamplerState(0, D3DSAMP_MIPFILTER, nState);
        break;
    default:
        nState = 0;
        break;
    }
    Dx9State::SetSamplerState(cm_uiCurrentStage, texParamTranslationTable[nMode], nState);
}

void D3DRender::SetTextureCoordGenerationState(Aurora::AuroraTexCoordMappingModes nMode)
{
}

// Dead code: not in the PC executable
void D3DRender::GetTexLevelParameter(int nLevel, Aurora::AuroraCompressionQueries nQuery, int* pnValue)
{
    D3DSURFACE_DESC cDesc;
    ((IDirect3DTexture9*)cm_pCurrentProcessingTexture)->GetLevelDesc(nLevel, &cDesc);
    switch (nQuery)
    {
    case Aurora::COMPRESSION_QUERY_COMPRESSED:
        if (cDesc.Format == D3DFMT_DXT1 || cDesc.Format == D3DFMT_DXT5)
            *pnValue = TRUE;
        else
            *pnValue = FALSE;
        break;
    case Aurora::COMPRESSION_QUERY_IMAGE_SIZE:
        OutputDebugString("Need to fix IMAGE_SIZE query for textures.\n");
        *pnValue = cDesc.Width * cDesc.Height;
        break;
    }
}

// PC 0x005C9E80
void D3DRender::SetVertexBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount)
{
    RestoreVertexBuffer(nPool);
    Dx9State::SetStreamSource(0, GetPool(nPool), 0, nStride);
}
// PC 0x005C9ED0
void D3DRender::SetNormalBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount)
{
    RestoreVertexBuffer(nPool);
    Dx9State::SetStreamSource(1, GetPool(nPool), 0, nStride);
}

// Dead code: not in the PC executable
void D3DRender::SetColorBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount)
{
    RestoreVertexBuffer(nPool);
    Dx9State::SetStreamSource(2, GetPool(nPool), 0, nStride);
}

// PC 0x005C9F20
void D3DRender::SetTexCoordBuffer(unsigned int nStride, unsigned int nOffset, unsigned long nPool, int nCount)
{
    RestoreVertexBuffer(nPool);
    Dx9State::SetStreamSource(cm_uiCurrentStage + 3, GetPool(nPool), 0, nStride);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005C9F80
void D3DRender::SwapBuffers(HDC hDC)
{
    HANDLE hFile = INVALID_HANDLE_VALUE;
    cm_nLastUsedVertexBuffer = -1;
    Dx9State::SetStreamSource(0, NULL, 0, 0);
    if (g_bDxScreenshot)
    {
        int nScreenShot = 1;
        IDirect3DSurface9* pBackBuffer;
        HRESULT hResult = cm_lpd3dDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pBackBuffer);
        if (pBackBuffer)
        {
            const char* sExtension = SettingsSerializer::GetSetting("Game", "ScreenShotJpg", 1, false, true) ? ".jpg" : ".bmp";
            D3DXIMAGE_FILEFORMAT nFormat = sExtension == ".jpg" ? D3DXIFF_JPG : D3DXIFF_BMP;
            char szFileName[32];
            do
            {
                if (hFile != INVALID_HANDLE_VALUE)
                    CloseHandle(hFile);
                sprintf(szFileName, "Screen%04i%s", nScreenShot, sExtension);
                nScreenShot++;
                hFile = CreateFile(szFileName, GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL,
                                   OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
            } while (hFile != INVALID_HANDLE_VALUE);
            if (FAILED(D3DXSaveSurfaceToFile(szFileName, nFormat, pBackBuffer, 0, 0)))
                RenderSystem::Log("ScreenShot: D3DXSaveSurfaceToFile() fails saving to file %s\n", szFileName);
            else
                RenderSystem::Log("ScreenShot: Saved to file %s\n", szFileName);
            pBackBuffer->Release();
        }
        else
        {
            RenderSystem::Log("ScreenShot: GetBackBuffer() call failed!\n    ");
            RenderSystem::LogError(hResult, __FILE__, __LINE__);
        }
        g_bDxScreenshot = false;
    }
    cm_lpd3dDevice->Present(NULL, NULL, NULL, NULL);
}

// Dead code: not in the PC executable
void D3DRender::SetDebugMarker(int nMarker)
{
}

// PC 0x005CA110
void D3DRender::SetMipMapLODBias(int nStage, float fBias)
{
    Dx9State::SetSamplerState(nStage, D3DSAMP_MIPMAPLODBIAS, *((DWORD*)&fBias));
}

// Dead code: not in the PC executable
BYTE* D3DRender::GetImmediateVertexData()
{
    return m_pImmRender->m_pVertex;
}

// PC 0x005CA160
void D3DRender::SetVertexData2f(Aurora::AuroraStreamMode nMode, float f0, float f1)
{
    m_pImmRender->SetVertexData2f(nMode, f0, f1);
}
// PC 0x005CA180
void D3DRender::SetVertexData4f(Aurora::AuroraStreamMode nMode, float f0, float f1, float f2, float f3)
{
    m_pImmRender->SetVertexData4f(nMode, f0, f1, f2, f3);
}

// PC 0x005CA1B0
void D3DRender::BeginImmediatePrimitive(Aurora::AuroraPrimitiveTypes nType)
{
    SetUpMatrixConstantsForShaders();
    m_pImmRender->Begin(nType);
}

// PC 0x005CA1D0
void D3DRender::EndImmediatePrimitive(unsigned long nFlags)
{
    m_pImmRender->End(nFlags);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CA1F0
void D3DRender::BeginScene()
{
    if (!bInD3dScene && cm_lpd3dDevice != NULL && RenderSystem::CheckDevice())
    {
        HRESULT hResult = cm_lpd3dDevice->BeginScene();
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        bInD3dScene = true;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005CA240
void D3DRender::EndScene(BOOL bPresent)
{
    if (bInD3dScene && cm_lpd3dDevice != NULL)
    {
        HRESULT hResult = cm_lpd3dDevice->EndScene();
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
        bInD3dScene = false;
    }
}

//
//
//
//
//
//
//

// PC 0x005CA280
void* D3DRender::BeginSoftwareSkinning()
{
    void* pData = 0;
    if (lpVbSkin != NULL)
    {
        HRESULT hResult = lpVbSkin->Lock(0, 0, &pData, D3DLOCK_DISCARD);
        if (RenderSystem::LogError(hResult, __FILE__, __LINE__))
            pData = NULL;
    }
    return pData;
}

// PC 0x005CA2D0
void D3DRender::EndSoftwareSkinning()
{
    lpVbSkin->Unlock();
    Dx9State::SetStreamSource(0, lpVbSkin, 0, 24);
}
