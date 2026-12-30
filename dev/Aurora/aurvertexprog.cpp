#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "aurrenderdx.h"
#include "aurvertexprog.h"
#include "auremitter.h"
#include "aurlightmanager.h"
#include "aurmodel.h"
#include "aurscene.h"
#include "Lti/RenderSystem.h"
#include "Lti/SettingsSerializer.h"
extern const int debugvertexshaders = 0;
extern bool g_bUseVertexOpts;
int g_bVertexProgramCacheDirty = 0;    // INFERRED: one unread word of the executable. DEBT: the name
bool g_bScreenSpaceShaders = true;
bool VertexProgram::cm_bScreenSpaceShaders = true;
bool VertexProgram::cm_bAllowVertexProgramCaching = false;
VertexProgram* VertexProgram::cm_pLastProg = NULL;
// INFERRED: unread in the executable; the Xbox build loads these four into constant 17 of its fixed function
// declarations, the c[17] of the shader text. DEBT: the name.
static float cFFVPConstants[4] = { 0.0f, 1.0f, 0.5f, 2.0f };

D3DVERTEXELEMENT9 cStandardVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cStandardColorVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cStandardVP2Declaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cStandardColorVP2Declaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {3, 8, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cStandardVP3Declaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {3, 8, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 2},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cMotionBlurredVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

char cStandardVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r9, c[15].wwwz;\n"
    "mov   oD1, v5;\n"
    "mov   oT0, v7;\n"
    "mov   oT1, v8;\n"
    "mov   oT1.z, c[14].x;\n";

char cStandardVP3[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r9, c[15].wwwz;\n"
    "mov   oD1, v5;\n"
    "mov   oT0, v7;\n"
    "mov   oT1, v8;\n"
    "mov   oT1.z, c[14].z;\n"
    "mov   oT2, v9;\n"
    "mul   oT3, v7, c[16];\n";

char cMotionBlurredVP[] =
    "vs_1_1 \n"
    "dp4   r10.x, c[8],  v0;\n"
    "dp4   r10.y, c[9],  v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r4, c[50];\n"
    "dp3   r6.x, r4, r4;\n"
    "rsq   r6.y, r6.x;\n"
    "mul   r4.xyz, r4.xyz, r6.y;\n"
    "mov   r7.x, c[51].x;\n"
    "min   r2.y, r7.x, c[51].y;\n"
    "mul   r5.xyz, r4.xyz, r2.y;\n"
    "mov   r5.w, c[17].x;\n"
    "dp3   r3.w, r4, v3;\n"
    "slt   r2.w, r3.w, c[17].x;\n"
    "mov   r1, c[53].xyzw;\n"
    "mad   r6, r2.w, -r5, v0.xyzw;\n"
    "mul   r7.y, r2.y, c[13].x;\n"
    "rcp   r8.y, c[51].y;\n"
    "mul   r8.w, r2.y, r8.y;\n"
    "mul   r7.y, r7.y, r8.w;\n"
    "mul   r7.y, r7.y, c[52].w;\n"
    "mov   r3.w, c[17].x;\n"
    "mov   r3, c[52].xyz;\n"
    "dp3   r3.w, r3, r3;\n"
    "rsq   r5.w, r3.w;\n"
    "mul   r3, r3, r5.w;\n"
    "add   r5.xyz, r6, -r1;\n"
    "dp3   r5.w, r5, r3;\n"
    "slt   r5.x, r5.w, c[17].x;\n"
    "mov   r7.x, c[17].w;\n"
    "mad   r5.y, r5.x, -c[17].y, r7.x;\n"
    "mul   r5.z, r5.y, r7.y;\n"
    "mul   r5.z, r5.z, r2.w;\n"
    "mad   r6, r5.z, r3, r6;\n"
    "add   r2.x, -r2.w, c[17].w;\n"
    "mul   r1, v3, -c[51].z;\n"
    "mov   r1.w, c[17].x;\n"
    "mad   r5, r2.x, r1, r6;\n"
    "dp4   oPos.x, r5, c[0];\n"
    "dp4   oPos.y, r5, c[1];\n"
    "dp4   oPos.z, r5, c[2];\n"
    "dp4   oPos.w, r5, c[3];\n"
    "add   r2.w, c[17].w, -r2.w;\n"
    "mov r9.xyz, c[17].xxx;\n"
    "mul r9.w, c[17].z, r2.w;\n"
    "mov oD0, r9;\n"
    "mov   oT0, v7;\n";

D3DVERTEXELEMENT9 cBumpedOutVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

char cBumpedOutVP[] =
    "vs_1_1 \n"
    "mov r1, v0;\n"
    "mov r2, v3;\n"
    "mad r1, r2, c[12].x, r1;\n"
    "dp4   oPos.x, c[0], r1;\n"
    "dp4   oPos.y, c[1], r1;\n"
    "dp4   oPos.z, c[2], r1;\n"
    "dp4   oPos.w, c[3], r1;\n"
    "dp4   r10.x, c[8], r1;\n"
    "dp4   r10.y, c[9], r1;\n"
    "dp4   r10.z, c[10], r1;\n"
    "dp4   r10.w, c[11], r1;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r9, c[15].wwwz;\n"
    "mov   oT0, v7;\n"
    "mov   oT1, v8;\n"
    "mov oD0, c[12].wwww;\n";

D3DVERTEXELEMENT9 cDoubleSidedShadowVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    D3DDECL_END()
};

char cDoubleSidedShadowVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov oD0, c[16];\n"
    "mov oB0, c[17];\n";

D3DVERTEXELEMENT9 cOceanPlaneVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    D3DDECL_END()
};

char cOceanPlaneVP[] =
    "vs_1_1 \n"
    "mov   r1, c[20];\n"
    "mul   r0, v0, c[39].wzzz;\n"
    "mul   r0, r0, c[35].y;\n"
    "dp3   r2.x, r0, c[36];\n"
    "dp3   r2.y, r0, c[37];\n"
    "dp3   r2.z, r0, c[38];\n"
    "mov   r2.w, v0.w;\n"
    "dp3   r0.w, r2, r2;\n"
    "rsq   r0.w, r0.w;\n"
    "mul   r2, r2, r0.w;\n"
    "dp3   r7.x, r2, c[22];\n"
    "max\t r0.x, r7.x, -r7.x;\n"
    "mul\t r10, r0.x, c[35].w;\n"
    "rcp   r7.x, r7.x;\n"
    "dp3   r7.y, r1, c[22];\n"
    "add   r7.z, r7.y, c[22].w;\n"
    "mul   r7.w, r7.z, -r7.x;\n"
    "mad   r8, r2, r7.w, r1;\n"
    "mov   r8.w, c[15].x;\n"
    "mul   r7.xy, r8.xy, c[15].w;\n"
    "mul   r3.x, c[35].x, c[35].z;\n"
    "mad   oT0.xy, r3.x, c[39], r7;\n"
    "sge   r11.xy, r8.xy, c[40].xy;\n"
    "slt   r11.zw, r8.xyxy, c[40].zwzw;\n"
    "mul   r11.xy, r11.xz, r11.yw;\n"
    "mul   r11.x,  r11.x, r11.y;\n"
    "add   r11.x, c[15].x, -r11.x;\n"
    "add   oD0.w,  r10.x, r11.x;\n"
    "add   r10, r8, -r1;\n"
    "dp3   r10.w, r10, r10;\n"
    "rsq   r10.w, r10.w;\n"
    "rcp   r10.w, r10.w;\n"
    "mad   r10.w,r10.w,c[29].z,c[29].w;\n"
    "min   r10.w, r10.w, c[15].x;\n"
    "max   r10.w, r10.w, c[15].z;\n"
    "mul   r1, r8.xy, c[15].w;\n"
    "mul   r0, c[33], r1.x;\n"
    "mad   r0, c[34], r1.y, r0;\n"
    "mov   r1, c[35].x;\n"
    "mad   r0, r1, c[32], r0;\n"
    "add   r0, r0, c[31];\n"
    "frc   r0.xy, r0;\n"
    "frc   r1.xy, r0.zwzw;\n"
    "mov   r0.zw, r1.xyxy;\n"
    "mul   r0, r0, c[29].x;\n"
    "sub   r0, r0, c[25].y;\n"
    "mul   r0, r0, c[26].w;\n"
    "mul   r5, r0, r0;\n"
    "mul   r1, r5, r0;\n"
    "mul   r6, r1, r0;\n"
    "mul   r2, r6, r0;\n"
    "mul   r7, r2, r0;\n"
    "mul   r3, r7, r0;\n"
    "mul   r9, r3, r0;\n"
    "mad   r4, r1, c[27].y, r0;\n"
    "mad   r4, r2, c[27].z, r4;\n"
    "mad   r4, r3, c[27].w, r4;\n"
    "mov   r0, c[25].z;\n"
    "mad   r5, r5, c[28].x, r0;\n"
    "mad   r5, r6, c[28].y, r5;\n"
    "mad   r5, r7, c[28].z, r5;\n"
    "mad   r5, r9, c[28].w, r5;\n"
    "dp4   r0, r4, c[30];\n"
    "mad   r8.z, r0.x, r10.w, r8.z;\n"
    "dp4   oPos.x, c[0], r8;\n"
    "dp4   oPos.y, c[1], r8;\n"
    "dp4   oPos.z, c[2], r8;\n"
    "dp4   oPos.w, c[3], r8;\n"
    "mul   r1, r5, c[30];\n"
    "dp4   r9.x, -r1, c[33];\n"
    "dp4   r9.yzw, -r1, c[34];\n"
    "mul   r9, r9, r10.w;\n"
    "mov   r5, c[15].zzxx;\n"
    "mad   r5.xy, r9, c[29].y,r5;\n"
    "mov   r4, c[15].xzzx;\n"
    "mad   r4.z, -r9.x, c[29].y, r4.z;\n"
    "dp3   r5.w, r5, r5;\n"
    "rsq   r5.w, r5.w;\n"
    "mul   r5, r5, r5.w;\n"
    "dp3   r4.w, r4, r4;\n"
    "rsq   r4.w, r4.w;\n"
    "mul   r4, r4, r4.w;\n"
    "mul   r3, r4.yzxw, r5.zxyw;\n"
    "mad   r3, r4.zxyw, -r5.yzxw, r3;\n"
    "mov\t oT1, r4;\n"
    "mov\t oT2, r3;\n"
    "mov   oT3, r5;\n"
    "add   r8, -r8, c[20];\n"
    "dp4   r10.x, r8, c[8];\n"
    "dp4   r10.y, r8, c[9];\n"
    "dp4   r10.z, r8, c[10];\n"
    "dp4   r10.w, r8, c[11];\n"
    "mov   r2, c[22];\n"
    "mov   r2.w, c[15].x;\n"
    "dp4   r11.x, r2, c[8];\n"
    "dp4   r11.y, r2, c[9];\n"
    "dp4   r11.z, r2, c[10];\n"
    "dp4   r11.w, r2, c[11];\n"
    "mov   r9, c[15].xxxx;\n"
    "dp3   r1.w, r8, r8;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov   oT1.w, r8.x;\n"
    "mov   oT2.w, r8.y;\n"
    "mov   oT3.w, r8.z;\n"
    "mov   oD0.xyz, c[15].x;\n";

char cOceanPlane2PassVP[] =
    "vs_1_1 \n"
    "mov   r1, c[20];\n"
    "mul   r0, v0, c[39].wzzz;\n"
    "mul   r0, r0, c[35].y;\n"
    "dp3   r2.x, r0, c[36];\n"
    "dp3   r2.y, r0, c[37];\n"
    "dp3   r2.z, r0, c[38];\n"
    "mov   r2.w, v0.w;\n"
    "dp3   r0.w, r2, r2;\n"
    "rsq   r0.w, r0.w;\n"
    "mul   r2, r2, r0.w;\n"
    "dp3   r7.x, r2, c[22];\n"
    "max\t r0.x, r7.x, -r7.x;\n"
    "mul\t r10, r0.x, c[35].w;\n"
    "rcp   r7.x, r7.x;\n"
    "dp3   r7.y, r1, c[22];\n"
    "add   r7.z, r7.y, c[22].w;\n"
    "mul   r7.w, r7.z, -r7.x;\n"
    "mad   r8, r2, r7.w, r1;\n"
    "mov   r8.w, c[15].x;\n"
    "mul   r7.xy, r8.xy, c[15].w;\n"
    "mul   r3.x, c[35].x, c[35].z;\n"
    "mad   oT0.xy, r3.x, c[39], r7;\n"
    "sge   r11.xy, r8.xy, c[40].xy;\n"
    "slt   r11.zw, r8.xyxy, c[40].zwzw;\n"
    "mul   r11.xy, r11.xz, r11.yw;\n"
    "mul   r11.x,  r11.x, r11.y;\n"
    "add   r11.x, c[15].x, -r11.x;\n"
    "rsq r10.x, r10.x;\n"
    "rcp r10.x, r10.x;\n"
    "add   oD0.w,  r10.x, r11.x;\n"
    "add   r10, r8, -r1;\n"
    "dp3   r10.w, r10, r10;\n"
    "rsq   r10.w, r10.w;\n"
    "rcp   r10.w, r10.w;\n"
    "mad   r10.w,r10.w,c[29].z,c[29].w;\n"
    "min   r10.w, r10.w, c[15].x;\n"
    "max   r10.w, r10.w, c[15].z;\n"
    "mul   r1, r8.xy, c[15].w;\n"
    "mul   r0, c[33], r1.x;\n"
    "mad   r0, c[34], r1.y, r0;\n"
    "mov   r1, c[35].x;\n"
    "mad   r0, r1, c[32], r0;\n"
    "add   r0, r0, c[31];\n"
    "frc   r0.xy, r0;\n"
    "frc   r1.xy, r0.zwzw;\n"
    "mov   r0.zw, r1.xyxy;\n"
    "mul   r0, r0, c[29].x;\n"
    "sub   r0, r0, c[25].y;\n"
    "mul   r0, r0, c[26].w;\n"
    "mul   r5, r0, r0;\n"
    "mul   r1, r5, r0;\n"
    "mul   r6, r1, r0;\n"
    "mul   r2, r6, r0;\n"
    "mul   r7, r2, r0;\n"
    "mul   r3, r7, r0;\n"
    "mul   r9, r3, r0;\n"
    "mad   r4, r1, c[27].y, r0;\n"
    "mad   r4, r2, c[27].z, r4;\n"
    "mad   r4, r3, c[27].w, r4;\n"
    "mov   r0, c[25].z;\n"
    "mad   r5, r5, c[28].x, r0;\n"
    "mad   r5, r6, c[28].y, r5;\n"
    "mad   r5, r7, c[28].z, r5;\n"
    "mad   r5, r9, c[28].w, r5;\n"
    "dp4   r0, r4, c[30];\n"
    "mad   r8.z, r0.x, r10.w, r8.z;\n"
    "dp4   oPos.x, c[0], r8;\n"
    "dp4   oPos.y, c[1], r8;\n"
    "dp4   oPos.z, c[2], r8;\n"
    "dp4   oPos.w, c[3], r8;\n"
    "mul   r1, r5, c[30];\n"
    "dp4   r9.x, -r1, c[33];\n"
    "dp4   r9.yzw, -r1, c[34];\n"
    "mul   r9, r9, r10.w;\n"
    "mov   r5, c[15].zzxx;\n"
    "mad   r5.xy, r9, c[29].y,r5;\n"
    "mov   r4, c[15].xzzx;\n"
    "mad   r4.z, -r9.x, c[29].y, r4.z;\n"
    "dp3   r5.w, r5, r5;\n"
    "rsq   r5.w, r5.w;\n"
    "mul   r5, r5, r5.w;\n"
    "dp3   r4.w, r4, r4;\n"
    "rsq   r4.w, r4.w;\n"
    "mul   r4, r4, r4.w;\n"
    "mul   r3, r4.yzxw, r5.zxyw;\n"
    "mad   r3, r4.zxyw, -r5.yzxw, r3;\n"
    "mov\t oT1, r4;\n"
    "mov\t oT2, r3;\n"
    "mov   oT3, r5;\n"
    "add   r8, -r8, c[20];\n"
    "dp4   r10.x, r8, c[8];\n"
    "dp4   r10.y, r8, c[9];\n"
    "dp4   r10.z, r8, c[10];\n"
    "dp4   r10.w, r8, c[11];\n"
    "mov   r2, c[22];\n"
    "mov   r2.w, c[15].x;\n"
    "dp4   r11.x, r2, c[8];\n"
    "dp4   r11.y, r2, c[9];\n"
    "dp4   r11.z, r2, c[10];\n"
    "dp4   r11.w, r2, c[11];\n"
    "mov   r9, c[15].xxxx;\n"
    "dp3   r1.w, r8, r8;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov   oT1.w, r8.x;\n"
    "mov   oT2.w, r8.y;\n"
    "mov   oT3.w, r8.z;\n"
    "mov   oD0.xyz, c[15].x;\n";

D3DVERTEXELEMENT9 cFabricVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cFabricVertexAlphaVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cFabricVP[] =
    "vs_1_1 \n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp4   r3.x, c[92], r10;\n"
    "dp4   r3.y, c[91], r10;\n"
    "dp4   r3.z, c[90], r10;\n"
    "mov   r3.w, c[17].w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r11.w, c[17].w;\n"
    "dp3   r4.x, c[92], r11;\n"
    "dp3   r4.y, c[91], r11;\n"
    "dp3   r4.z, c[90], r11;\n"
    "mov   r4.w, c[17].w;\n"
    "dp3   r4.w, r4, r4;\n"
    "rsq   r4.w, r4.w;\n"
    "mul   r4, r4, r4.w;\n"
    "mul   r4.xyz, r4, c[13].w;\n"
    "add r0, -r3, c[88];\n"
    "dp3 r0.w, r0, r0;\n"
    "rsq r0.w, r0.w;\n"
    "mul r0, r0, r0.w;\n"
    "dp3 r1.x, r0, r4;\n"
    "add r1.x, r1.x, c[17].w;\n"
    "mul oT2.y, r1.x, c[17].z;\n"
    "add r1, -r3, c[87];\n"
    "dp3 r1.w, r1, r1;\n"
    "rsq r1.w, r1.w;\n"
    "mul r1, r1, r1.w;\n"
    "dp3 r2.x, r1, r4;\n"
    "add r2.x, r2.x, c[17].w;\n"
    "mul oT2.x, r2.x, c[17].z;\n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov\toT0, v7;\n"
    "mov    oT1, v7;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov   oFog.x, -r1.w;\n"
    "mov   r9, c[17].xxxw;\n";

char cClothFabricVP[] =
    "vs_1_1 \n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp4   r3.x, c[92], r10;\n"
    "dp4   r3.y, c[91], r10;\n"
    "dp4   r3.z, c[90], r10;\n"
    "mov   r3.w, c[17].w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r11.w, c[17].w;\n"
    "dp3   r4.x, c[92], r11;\n"
    "dp3   r4.y, c[91], r11;\n"
    "dp3   r4.z, c[90], r11;\n"
    "mov   r4.w, c[17].w;\n"
    "dp3   r4.w, r4, r4;\n"
    "rsq   r4.w, r4.w;\n"
    "mul   r4, r4, r4.w;\n"
    "add r0, -r3, c[88];\n"
    "dp3 r0.w, r0, r0;\n"
    "rsq r0.w, r0.w;\n"
    "mul r0, r0, r0.w;\n"
    "dp3 r1.x, r0, r4;\n"
    "sge r8.x, r1.x, c[17].x;\n"
    "slt r8.y, r1.x, c[17].x;\n"
    "add r8.w, r8.x, -r8.y;\n"
    "mul r1.x, r1.x, r8.w;\n"
    "mul r4.xyz, r4.xyz, r8.www;\n"
    "mul r11.xyz, r11.xyz, r8.www;\n"
    "add r1.x, r1.x, c[17].w;\n"
    "mul oT2.y, r1.x, c[17].z;\n"
    "add r1, -r3, c[87];\n"
    "dp3 r1.w, r1, r1;\n"
    "rsq r1.w, r1.w;\n"
    "mul r1, r1, r1.w;\n"
    "dp3 r2.x, r1, r4;\n"
    "add r2.x, r2.x, c[17].w;\n"
    "mul oT2.x, r2.x, c[17].z;\n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov\toT0, v7;\n"
    "mov    oT1, v7;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov   oFog.x, -r1.w;\n"
    "mov   r9, c[17].xxxw;\n";

D3DVERTEXELEMENT9 cFabricLightVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cFabricColorVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    D3DDECL_END()
};

char cFabricLightVP[] =
    "vs_1_1 \n"
    "dp4 r10.x, v0, c[8];\n"
    "dp4 r10.y, v0, c[9];\n"
    "dp4 r10.z, v0, c[10];\n"
    "dp4 r10.w, v0, c[11];\n"
    "dp3 r11.x, v3, c[8];\n"
    "dp3 r11.y, v3, c[9];\n"
    "dp3 r11.z, v3, c[10];\n"
    "mov r11.w, c[17].w;\n"
    "dp4 r0.x, r10, c[92];\n"
    "dp4 r0.y, r10, c[91];\n"
    "dp4 r0.z, r10, c[90];\n"
    "mov r0.w, r10.w;\n"
    "dp3 r1.x, r11, c[92];\n"
    "dp3 r1.y, r11, c[91];\n"
    "dp3 r1.z, r11, c[90];\n"
    "mov r1.w, c[17].w;\n"
    "mul r1, r1, c[13].w;\n"
    "dp3 r1.w, r1, r1;\n"
    "rsq r1.w, r1.w;\n"
    "mul r1, r1, r1.w;\n"
    "add r4, -r0, c[18];\n"
    "dp3 r4.w, r4, r4;\n"
    "rsq r4.w, r4.w;\n"
    "mul r4, r4, r4.w;\n"
    "dp3 r6.x, r4, r1;\n"
    "add r6.x, r6.x, c[17].w;\n"
    "mul r6.x, r6.x, c[17].z;\n"
    "add r2, -r0, c[88];\n"
    "dp3 r5.w, r2, r2;\n"
    "rsq r5.w, r5.w;\n"
    "mul r2, r2, r5.w;\n"
    "rcc r5.w, r5.w;\n"
    "dp3 r6.y, r2, r1;\n"
    "add r6.y, r6.y, c[17].w;\n"
    "mul r6.y, r6.y, c[17].z;\n"
    "mul oT2.xy, r6.xy, c[19].xx;\n"
    "mov oT0, v7;\n"
    "mov oT1, v7;\n"
    "mov oT3, v8;\n"
    "mov oT3.z, c[14].x;\n"
    "mov oFog.x, -r5.w;\n"
    "mov r9, c[17].xxxw;\n"
    "dp4 oPos.x, v0, c[0];\n"
    "dp4 oPos.y, v0, c[1];\n"
    "dp4 oPos.z, v0, c[2];\n"
    "dp4 oPos.w, v0, c[3];\n"
    "mov oD1.w, c[19].y;\n"
    "mov oD1.xyz, v5.xyz;\n";

D3DVERTEXELEMENT9 cFresnelLightVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cFresnelColorVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    D3DDECL_END()
};

char cFresnelLightVP[] =
    "vs_1_1\n"
    "dp4 r10.x, v0, c[8];\n"
    "dp4 r10.y, v0, c[9];\n"
    "dp4 r10.z, v0, c[10];\n"
    "dp4 r10.w, v0, c[11];\n"
    "dp3 r11.x, v3, c[8];\n"
    "dp3 r11.y, v3, c[9];\n"
    "dp3 r11.z, v3, c[10];\n"
    "mov r11.w, c[17].w;\n"
    "dp3 r0.w, r10, r10;\n"
    "rsq r0.w, r0.w;\n"
    "mul r1, -r10, r0.w\n"
    "rcc oFog.x, -r0.w;\n"
    "dp3 r2.w, r1, r11;\n"
    "mul r2.xyz, r2.w, r11.xyz;\n"
    "mad r2.xyz, r2.xyz, c[17].y, -r1.xyz;\n"
    "dp3 r3.x, r2, c[92];\n"
    "dp3 r3.y, r2, c[91];\n"
    "dp3 r3.z, r2, c[90];\n"
    "mov oT2.xyz, r3.xyz;\n"
    "dp3 oD1.w, r1, r11;\n"
    "mov oD1.xyz, v5.xyz;\n"
    "mov oT0, v7;\n"
    "mov oT1, v7;\n"
    "mov oT3, v8;\n"
    "mov oT3.z, c[14].x;\n"
    "mov r9.xyzw, c[17].xxxw;\n"
    "dp4 oPos.x, v0, c[0];\n"
    "dp4 oPos.y, v0, c[1];\n"
    "dp4 oPos.z, v0, c[2];\n"
    "dp4 oPos.w, v0, c[3];\n";

D3DVERTEXELEMENT9 cBumpyShinySkinVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

char cBumpyShinySkinVP[] =
    "vs_1_1\n"
    "mov a0.x, v2.x;\n"
    "dp4 r1.x, v0, c[a0.x];\n"
    "dp4 r1.y, v0, c[a0.x+1];\n"
    "dp4 r1.z, v0, c[a0.x+2];\n"
    "mov a0.x, v2.y;\n"
    "dp4 r2.x, v0, c[a0.x];\n"
    "dp4 r2.y, v0, c[a0.x+1];\n"
    "dp4 r2.z, v0, c[a0.x+2];\n"
    "mov a0.x, v2.z;\n"
    "dp4 r3.x, v0, c[a0.x];\n"
    "dp4 r3.y, v0, c[a0.x+1];\n"
    "dp4 r3.z, v0, c[a0.x+2];\n"
    "mov a0.x, v2.w;\n"
    "dp4 r4.x, v0, c[a0.x];\n"
    "dp4 r4.y, v0, c[a0.x+1];\n"
    "dp4 r4.z, v0, c[a0.x+2];\n"
    "mul r9, v1.x, r1.xyz;\n"
    "mad r9, r2.xyz, v1.y, r9;\n"
    "mad r9, r3.xyz, v1.z, r9;\n"
    "mad r9, r4.xyz, v1.w, r9;\n"
    "mov r9.w, c[16].w;\n"
    "dp4 oPos.x, c[0], r9;\n"
    "dp4 oPos.y, c[1], r9;\n"
    "dp4 oPos.z, c[2], r9;\n"
    "dp4 oPos.w, c[3], r9;\n"
    "dp4 r10.x, c[8], r9;\n"
    "dp4 r10.y, c[9], r9;\n"
    "dp4 r10.z, c[10], r9;\n"
    "dp4 r10.w, c[11], r9;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov r9, c[16].xxxw;\n"
    "dp3 r1.x, c[8], v11;\n"
    "dp3 r2.x, c[8], v12;\n"
    "dp3 r3.x, c[8], v13;\n"
    "dp3 r1.y, c[9], v11;\n"
    "dp3 r2.y, c[9], v12;\n"
    "dp3 r3.y, c[9], v13;\n"
    "dp3 r1.z, c[10], v11;\n"
    "dp3 r2.z, c[10], v12;\n"
    "dp3 r3.z, c[10], v13;\n"
    "dp3 oT1.x, c[92], r1;\n"
    "dp3 oT1.y, c[92], r2;\n"
    "dp3 oT1.z, c[92], r3;\n"
    "dp3 oT2.x, c[91], r1;\n"
    "dp3 oT2.y, c[91], r2;\n"
    "dp3 oT2.z, c[91], r3;\n"
    "dp3 oT3.x, c[90], r1;\n"
    "dp3 oT3.y, c[90], r2;\n"
    "dp3 oT3.z, c[90], r3;\n"
    "dp4 r4.x, v0, c[8];\n"
    "dp4 r4.y, v0, c[9];\n"
    "dp4 r4.z, v0, c[10];\n"
    "dp4 r4.w, v0, c[11];\n"
    "rcp r4.w, r4.w;\n"
    "mul r4.xyz, r4, -r4.w;\n"
    "mov oT0, v7;\n"
    "dp3 oT1.w, r4, c[92];\n"
    "dp3 oT2.w, r4, c[91];\n"
    "dp3 oT3.w, r4, c[90];\n"
    "mov oD0, c[15].x;\n";

D3DVERTEXELEMENT9 cSkinVP0TexDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cSkinVP1TexDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cSkinVP2TexDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cSkinVP[] =
    "vs_1_1 \n"
    "dcl_position v0\n"
    "dcl_normal v3\n"
    "dcl_texcoord0 v7\n"
    "dcl_texcoord1 v8\n"
    "dcl_blendweight v1\n"
    "dcl_blendindices v2\n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r9.x, v0, r1;\n"
    "dp4 r9.y, v0, r2;\n"
    "dp4 r9.z, v0, r3;\n"
    "mov r9.w, c[16].w;\n"
    "dp3 r10.x, v3, r1;\n"
    "dp3 r10.y, v3, r2;\n"
    "dp3 r10.z, v3, r3;\n"
    "dp4   oPos.x, c[0], r9;\n"
    "dp4   oPos.y, c[1], r9;\n"
    "dp4   oPos.z, c[2], r9;\n"
    "dp4   oPos.w, c[3], r9;\n"
    "dp3   r11.x, c[8], r10;\n"
    "dp3   r11.y, c[9], r10;\n"
    "dp3   r11.z, c[10], r10;\n"
    "mov   r11.w, c[16].w;\n"
    "dp3   r11.w, r11, r11;\n"
    "rsq   r11.w, r11.w;\n"
    "mul   r11, r11, r11.w;\n"
    "dp4   r10.x, c[8], r9;\n"
    "dp4   r10.y, c[9], r9;\n"
    "dp4   r10.z, c[10], r9;\n"
    "mov   r10.w, c[16].w;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov   r9, c[17];\n"
    "mov   oT0, v7;\n"
    "mov   oT1, v8;\n"
    "mov   oT1.z, c[14].x;\n";

D3DVERTEXELEMENT9 cSkinFabricVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cSkinFabricVertexAlphaVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cSkinFabricVP[] =
    "vs_1_1 \n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r9.x, v0, r1;\n"
    "dp4 r9.y, v0, r2;\n"
    "dp4 r9.z, v0, r3;\n"
    "mov r9.w, c[16].w;\n"
    "dp3 r8.x, v3, r1;\n"
    "dp3 r8.y, v3, r2;\n"
    "dp3 r8.z, v3, r3;\n"
    "dp4   oPos.x, c[0], r9;\n"
    "dp4   oPos.y, c[1], r9;\n"
    "dp4   oPos.z, c[2], r9;\n"
    "dp4   oPos.w, c[3], r9;\n"
    "dp4   r10.x, c[8], r9;\n"
    "dp4   r10.y, c[9], r9;\n"
    "dp4   r10.z, c[10], r9;\n"
    "dp4   r10.w, c[11], r9;\n"
    "dp4   r3.x, c[92], r10;\n"
    "dp4   r3.y, c[91], r10;\n"
    "dp4   r3.z, c[90], r10;\n"
    "mov   r3.w, c[17].w;\n"
    "dp3   r11.x, c[8], r8;\n"
    "dp3   r11.y, c[9], r8;\n"
    "dp3   r11.z, c[10], r8;\n"
    "mov   r11.w, c[17].w;\n"
    "dp3   r4.x, c[92], r11;\n"
    "dp3   r4.y, c[91], r11;\n"
    "dp3   r4.z, c[90], r11;\n"
    "mov   r4.w, c[17].w;\n"
    "add r0, -r3, c[88];\n"
    "dp3 r0.w, r0, r0;\n"
    "rsq r0.w, r0.w;\n"
    "mul r0, r0, r0.w;\n"
    "dp3 r1.x, r0, r4;\n"
    "add r1.x, r1.x, c[17].w;\n"
    "mul oT2.y, r1.x, c[17].z;\n"
    "add r1, -r3, c[87];\n"
    "dp3 r1.w, r1, r1;\n"
    "rsq r1.w, r1.w;\n"
    "mul r1, r1, r1.w;\n"
    "dp3 r2.x, r1, r4;\n"
    "add r2.x, r2.x, c[17].w;\n"
    "mul oT2.x, r2.x, c[17].z;\n"
    "mov\toT0, v7;\n"
    "mov    oT1, v7;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov   r9, c[17].xxxw;\n";

D3DVERTEXELEMENT9 cSkinBumpedOutVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

char cSkinBumpedOutVP[] =
    "vs_1_1 \n"
    "mov   a0.x, v2.x;\n"
    "dp4   r1.x, v0, c[a0.x];\n"
    "dp4   r1.y, v0, c[a0.x+1];\n"
    "dp4   r1.z, v0, c[a0.x+2];\n"
    "dp3   r5.x, v3, c[a0.x];\n"
    "dp3   r5.y, v3, c[a0.x+1];\n"
    "dp3   r5.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.y;\n"
    "dp4   r2.x, v0, c[a0.x];\n"
    "dp4   r2.y, v0, c[a0.x+1];\n"
    "dp4   r2.z, v0, c[a0.x+2];\n"
    "dp3   r6.x, v3, c[a0.x];\n"
    "dp3   r6.y, v3, c[a0.x+1];\n"
    "dp3   r6.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.z;\n"
    "dp4   r3.x, v0, c[a0.x];\n"
    "dp4   r3.y, v0, c[a0.x+1];\n"
    "dp4   r3.z, v0, c[a0.x+2];\n"
    "dp3   r7.x, v3, c[a0.x];\n"
    "dp3   r7.y, v3, c[a0.x+1];\n"
    "dp3   r7.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.w;\n"
    "dp4   r4.x, v0, c[a0.x];\n"
    "dp4   r4.y, v0, c[a0.x+1];\n"
    "dp4   r4.z, v0, c[a0.x+2];\n"
    "dp3   r8.x, v3, c[a0.x];\n"
    "dp3   r8.y, v3, c[a0.x+1];\n"
    "dp3   r8.z, v3, c[a0.x+2];\n"
    "mul   r9, v1.x, r1.xyz;\n"
    "mad   r9, r2.xyz, v1.y, r9;\n"
    "mad   r9, r3.xyz, v1.z, r9;\n"
    "mad   r9, r4.xyz, v1.w, r9;\n"
    "mov   r9.w, c[16].w;\n"
    "mul   r10, v1.xxx, r5.xyz;\n"
    "mad   r10, r6.xyz, v1.y, r10;\n"
    "mad   r10, r7.xyz, v1.z, r10;\n"
    "mad   r10, r8.xyz, v1.w, r10;\n"
    "mad   r9, r10, c[12].x, r9;\n"
    "dp4   oPos.x, c[0], r9;\n"
    "dp4   oPos.y, c[1], r9;\n"
    "dp4   oPos.z, c[2], r9;\n"
    "dp4   oPos.w, c[3], r9;\n"
    "dp3   r11.x, c[8], r10;\n"
    "dp3   r11.y, c[9], r10;\n"
    "dp3   r11.z, c[10], r10;\n"
    "mov   r11.w, c[16].w;\n"
    "dp3   r11.w, r11, r11;\n"
    "rsq   r11.w, r11.w;\n"
    "mul   r11, r11, r11.w;\n"
    "dp4   r10.x, c[8], r9;\n"
    "dp4   r10.y, c[9], r9;\n"
    "dp4   r10.z, c[10], r9;\n"
    "mov   r10.w, c[16].w;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov   r9, c[12].wwww;\n"
    "mov   oD0.xyzw, c[12].wwww;\n"
    "mov   oT0, v7;";

D3DVERTEXELEMENT9 cSkinMotionBlurVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

char cSkinMotionBlurVP[] =
    "vs_1_1 \n"
    "mov   a0.x, v2.x;\n"
    "dp4   r1.x, v0, c[a0.x];\n"
    "dp4   r1.y, v0, c[a0.x+1];\n"
    "dp4   r1.z, v0, c[a0.x+2];\n"
    "dp3   r5.x, v3, c[a0.x];\n"
    "dp3   r5.y, v3, c[a0.x+1];\n"
    "dp3   r5.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.y;\n"
    "dp4   r2.x, v0, c[a0.x];\n"
    "dp4   r2.y, v0, c[a0.x+1];\n"
    "dp4   r2.z, v0, c[a0.x+2];\n"
    "dp3   r6.x, v3, c[a0.x];\n"
    "dp3   r6.y, v3, c[a0.x+1];\n"
    "dp3   r6.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.z;\n"
    "dp4   r3.x, v0, c[a0.x];\n"
    "dp4   r3.y, v0, c[a0.x+1];\n"
    "dp4   r3.z, v0, c[a0.x+2];\n"
    "dp3   r7.x, v3, c[a0.x];\n"
    "dp3   r7.y, v3, c[a0.x+1];\n"
    "dp3   r7.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.w;\n"
    "dp4   r4.x, v0, c[a0.x];\n"
    "dp4   r4.y, v0, c[a0.x+1];\n"
    "dp4   r4.z, v0, c[a0.x+2];\n"
    "dp3   r8.x, v3, c[a0.x];\n"
    "dp3   r8.y, v3, c[a0.x+1];\n"
    "dp3   r8.z, v3, c[a0.x+2];\n"
    "mul   r9, v1.x, r1.xyz;\n"
    "mad   r9, r2.xyz, v1.y, r9;\n"
    "mad   r9, r3.xyz, v1.z, r9;\n"
    "mad   r9, r4.xyz, v1.w, r9;\n"
    "mov   r9.w, c[16].w;\n"
    "mul   r10, v1.xxx, r5.xyz;\n"
    "mad   r10, r6.xyz, v1.y, r10;\n"
    "mad   r10, r7.xyz, v1.z, r10;\n"
    "mad   r10, r8.xyz, v1.w, r10;\n"
    "dp3   r10.w, r10, r10;\n"
    "rsq   r10.w, r10.w;\n"
    "mul   r10, r10, r10.w;\n"
    "mov   r10.w, c[16].x;\n"
    "mov   r4, c[12];\n"
    "mov   r7.x, c[14].x;\n"
    "min   r2.y, r7.x, c[14].y;\n"
    "mul   r5.xyz, r4.xyz, r2.y;\n"
    "mov   r5.w, c[16].x;\n"
    "dp3   r3.w, r4, r10;\n"
    "slt   r2.w, r3.w, c[16].x;\n"
    "mov   r1, c[17].xyz;\n"
    "mov   r1.w, c[16].x;\n"
    "mad   r6, r2.w, -r5, r9.xyzw;\n"
    "mul r7.y, r2.y, c[13].x;\n"
    "rcp   r8.y, c[14].y;\n"
    "mul   r8.w, r2.y, r8.y;\n"
    "mul   r7.y, r7.y, r8.w;\n"
    "mul   r7.y, r7.y, c[17].w;\n"
    "mov   r3.w, c[16].x;\n"
    "mov   r3, c[69].xyz;\n"
    "dp3   r3.w, r3, r3;\n"
    "rsq   r5.w, r3.w;\n"
    "mul   r3, r3, r5.w;\n"
    "add   r5.xyz, r6, -r1;\n"
    "dp3   r5.w, r5, r3;\n"
    "slt   r5.x, r5.w, c[16].x;\n"
    "mov   r7.x, c[16].w;\n"
    "mad   r5.y, r5.x, -c[16].y, r7.x;\n"
    "mul   r5.z, r5.y, r7.y;\n"
    "mul   r5.z, r5.z, r2.w;\n"
    "mad   r6, r5.z, r3, r6;\n"
    "add   r2.x, -r2.w, c[16].w;\n"
    "mul   r1, r10, -c[14].z;\n"
    "mov   r1.w, c[16].x;\n"
    "mad   r5, r2.x, r1, r6;\n"
    "dp4   r1.x, r5, c[0];\n"
    "dp4   r1.y, r5, c[1];\n"
    "dp4   r1.z, r5, c[2];\n"
    "dp4   r1.w, r5, c[3];\n"
    "mov   oPos.xyzw, r1.xyzw;\n"
    "add   r2.w, c[16].w, -r2.w;\n"
    "mov   r9.xyz, c[16].xxx;\n"
    "mul   r9.w, c[69].w, r2.w;\n"
    "mov   oD0, r9;\n"
    "dp3   r11.x, c[8], r10;\n"
    "dp3   r11.y, c[9], r10;\n"
    "dp3   r11.z, c[10], r10;\n"
    "mov   r11.w, c[16].w;\n"
    "dp4   r10.x, c[8], r5;\n"
    "dp4   r10.y, c[9], r5;\n"
    "dp4   r10.z, c[10], r5;\n"
    "mov   r10.w, c[16].w;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov   oT0, v7;";

D3DVERTEXELEMENT9 cGlazeSkinVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

char cGlazeEnvSkinVP[] =
    "vs_1_1 \n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r4.x, v0, r1;\n"
    "dp4 r4.y, v0, r2;\n"
    "dp4 r4.z, v0, r3;\n"
    "mov r4.w, c[16].w;\n"
    "dp3 r11.x, v3, r1;\n"
    "dp3 r11.y, v3, r2;\n"
    "dp3 r11.z, v3, r3;\n"
    "dp3 r6.x, v11, r1;\n"
    "dp3 r6.y, v11, r2;\n"
    "dp3 r6.z, v11, r3;\n"
    "dp3 r7.x, v12, r1;\n"
    "dp3 r7.y, v12, r2;\n"
    "dp3 r7.z, v12, r3;\n"
    "dp3 r8.x, v13, r1;\n"
    "dp3 r8.y, v13, r2;\n"
    "dp3 r8.z, v13, r3;\n"
    "dp3  r11.w, r11, r11;\n"
    "dp4 oPos.x, c[0], r4;\n"
    "dp4 oPos.y, c[1], r4;\n"
    "dp4 oPos.z, c[2], r4;\n"
    "dp4 oPos.w, c[3], r4;\n"
    "+rsq  r1.w, r11.w;\n"
    "mul   r11, r11, r1.w;\n"
    "dp4 r10.x, c[8],  r4;\n"
    "dp4 r10.y, c[9],  r4;\n"
    "dp4 r10.z, c[10], r4;\n"
    "dp4 r10.w, c[11], r4;\n"
    "dp3   r1.w, r10, r10;\n"
    "mov r9, c[16].xxxw;\n"
    "+rsq  r1.w, r1.w;\n"
    "dp3 r1.x, c[8], r6;\n"
    "dp3 r2.x, c[8], r7;\n"
    "dp3 r3.x, c[8], r8;\n"
    "+rcp r1.w, r1.w;\n"
    "dp3 r1.y, c[9], r6;\n"
    "dp3 r2.y, c[9], r7;\n"
    "dp3 r3.y, c[9], r8;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3 r1.z, c[10], r6;\n"
    "dp3 r2.z, c[10], r7;\n"
    "dp3 r3.z, c[10], r8;\n"
    "dp3 oT1.x, c[92], r1;\n"
    "dp3 oT1.y, c[92], r2;\n"
    "dp3 oT1.z, c[92], r3;\n"
    "dp3 oT2.x, c[91], r1;\n"
    "dp3 oT2.y, c[91], r2;\n"
    "dp3 oT2.z, c[91], r3;\n"
    "dp3 oT3.x, c[90], r1;\n"
    "dp3 oT3.y, c[90], r2;\n"
    "dp3 oT3.z, c[90], r3;\n"
    "dp4 r4.x, v0, c[8];\n"
    "dp4 r4.y, v0, c[9];\n"
    "dp4 r4.z, v0, c[10];\n"
    "dp4 r4.w, v0, c[11];\n"
    "mov oT0, v7;\n"
    "+rcp r1.w, r4.w;\n"
    "mul r4.xyz, r4, -r1.w;\n"
    "dp3 oT1.w, r4, c[92];\n"
    "dp3 oT2.w, r4, c[91];\n"
    "dp3 oT3.w, r4, c[90];\n";

char cGlazeSkinVP[] =
    "vs_1_1\n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r4.x, v0, r1;\n"
    "dp4 r4.y, v0, r2;\n"
    "dp4 r4.z, v0, r3;\n"
    "mov r4.w, c[16].w;\n"
    "dp3 r5.x, v3, r1;\n"
    "dp3 r5.y, v3, r2;\n"
    "dp3 r5.z, v3, r3;\n"
    "dp3 r11.x, c[8],  r5;\n"
    "dp3 r11.y, c[9],  r5;\n"
    "dp3 r11.z, c[10], r5;\n"
    "mov r11.w, c[16].w;\n"
    "dp3 r11.w, r11, r11;\n"
    "rsq r11.w, r11.w;\n"
    "mul r11, r11, r11.w;\n"
    "dp4 oPos.x, c[0], r4;\n"
    "dp4 oPos.y, c[1], r4;\n"
    "dp4 oPos.z, c[2], r4;\n"
    "dp4 oPos.w, c[3], r4;\n"
    "dp4 r10.x, c[8], r4;\n"
    "dp4 r10.y, c[9], r4;\n"
    "dp4 r10.z, c[10], r4;\n"
    "dp4 r10.w, c[11], r4;\n"
    "dp3 r1.w, r10, r10;\n"
    "rsq r1.w, r1.w;\n"
    "mul r4, r10, r1.w;\n"
    "dp3 r4.w, r4, r11;\n"
    "max r4.z, r4.w, -r4.w;\n"
    "add oT1.w, c[14].w, r4.z;\n"
    "rcp r1.w, r1.w;\n"
    "mov oFog.x, -r1.w;\n"
    "mov r9, c[16].xxxw;\n"
    "mov oT0, v7; \n"
    "mov oD0, c[15].x;\n";

D3DVERTEXELEMENT9 cGlazeSkinLightVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {3, 8, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 20, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 32, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

char cGlazeSkinLightVP[] =
    "vs_1_1\n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r4.x, v0, r1;\n"
    "dp4 r4.y, v0, r2;\n"
    "dp4 r4.z, v0, r3;\n"
    "mov r4.w, c[16].w;\n"
    "dp3 r11.x, v3, r1;\n"
    "dp3 r11.y, v3, r2;\n"
    "dp3 r11.z, v3, r3;\n"
    "dp3 r6.x, v11, r1;\n"
    "dp3 r6.y, v11, r2;\n"
    "dp3 r6.z, v11, r3;\n"
    "dp3 r7.x, v12, r1;\n"
    "dp3 r7.y, v12, r2;\n"
    "dp3 r7.z, v12, r3;\n"
    "dp3 r8.x, v13, r1;\n"
    "dp3 r8.y, v13, r2;\n"
    "dp3 r8.z, v13, r3;\n"
    "dp4   oPos.x, c[0], r4;\n"
    "dp4   oPos.y, c[1], r4;\n"
    "dp4   oPos.z, c[2], r4;\n"
    "dp4   oPos.w, c[3], r4;\n"
    "dp4   r10.x, c[8],  r4;\n"
    "dp4   r10.y, c[9],  r4;\n"
    "dp4   r10.z, c[10], r4;\n"
    "dp4   r10.w, c[11], r4;\n"
    "dp3   r11.x, c[8],  r5;\n"
    "dp3   r11.y, c[9],  r5;\n"
    "dp3   r11.z, c[10], r5;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3 r7.x, c[4], -r10;\n"
    "dp3 r7.y, c[5], -r10;\n"
    "dp3 r7.z, c[6], -r10;\n"
    "dp3 oT3.x, r7, r6;\n"
    "dp3 oT3.y, r7, r7;\n"
    "dp3 oT3.z, r7, r8;\n"
    "mov r9, c[16].xxxw;\n"
    "mov oT0, v7; \n"
    "mov oT1, v8; \n"
    "mov oT1.z, c[14].z;\n"
    "mul oT2, v7, c[14].w;\n"
    "mov oT2.zw, c[16].w;\n";

D3DVERTEXELEMENT9 cGlazeVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

char cGlazeEnvVP[] =
    "vs_1_1\n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov r9, c[16].xxxw;\n"
    "dp3 r1.x, c[8], v11;\n"
    "dp3 r2.x, c[8], v12;\n"
    "dp3 r3.x, c[8], v13;\n"
    "dp3 r1.y, c[9], v11;\n"
    "dp3 r2.y, c[9], v12;\n"
    "dp3 r3.y, c[9], v13;\n"
    "dp3 r1.z, c[10], v11;\n"
    "dp3 r2.z, c[10], v12;\n"
    "dp3 r3.z, c[10], v13;\n"
    "mul   r1.xyz, r1, c[13].w;\n"
    "mul   r2.xyz, r2, c[13].w;\n"
    "mul   r3.xyz, r3, c[13].w;\n"
    "dp3 oT1.x, c[92], r1;\n"
    "dp3 oT1.y, c[92], r2;\n"
    "dp3 oT1.z, c[92], r3;\n"
    "dp3 oT2.x, c[91], r1;\n"
    "dp3 oT2.y, c[91], r2;\n"
    "dp3 oT2.z, c[91], r3;\n"
    "dp3 oT3.x, c[90], r1;\n"
    "dp3 oT3.y, c[90], r2;\n"
    "dp3 oT3.z, c[90], r3;\n"
    "dp4 r4.x, v0, c[8];\n"
    "dp4 r4.y, v0, c[9];\n"
    "dp4 r4.z, v0, c[10];\n"
    "dp4 r4.w, v0, c[11];\n"
    "rcp r4.w, r4.w;\n"
    "mul r4.xyz, r4, -r4.w;\n"
    "mul oT0, v7, c[14].x;\n"
    "mov oT0.zw, c[16].w;\n"
    "dp3 oT1.w, r4, c[92];\n"
    "dp3 oT2.w, r4, c[91];\n"
    "dp3 oT3.w, r4, c[90];\n";

char cGlazeVP[] =
    "vs_1_1\n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mul   r2.xyz, r11, c[13].w;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "mul r4, r10, r1.w;\n"
    "dp3 r4.w, r4, r2;\n"
    "max r4.z, r4.w, -r4.w;\n"
    "add oT1.w, c[14].w, r4.z;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov r9, c[16].xxxw;\n"
    "mov oT0, v7; \n";

D3DVERTEXELEMENT9 cGlazeLightVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {3, 8, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 20, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 32, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cGlazeColorVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    {3, 4, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 16, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 28, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

char cGlazeLightVP[] =
    "vs_1_1\n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3 r7.x, c[4], -r10;\n"
    "dp3 r7.y, c[5], -r10;\n"
    "dp3 r7.z, c[6], -r10;\n"
    "dp3 oT3.x, r7, v11;\n"
    "dp3 oT3.y, r7, v12;\n"
    "dp3 oT3.z, r7, v13;\n"
    "mov r9, c[16].xxxw;\n"
    "mov oD1, v5;\n"
    "mov oT0, v7; \n"
    "mov oT1, v8; \n"
    "mov oT1.z, c[14].z;\n"
    "mul oT2, v7, c[14].w;\n"
    "mov oT2.zw, c[16].w;\n";

D3DVERTEXELEMENT9 cBumpedIrradianceVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

char cBumpedDecalVP[] =
    "vs_1_1 \n"
    "dp3 r6.x, v11, c[8];\n"
    "dp3 r6.y, v11, c[9];\n"
    "dp3 r6.z, v11, c[10];\n"
    "dp3 r7.x, v12, c[8];\n"
    "dp3 r7.y, v12, c[9];\n"
    "dp3 r7.z, v12, c[10];\n"
    "dp3 r8.x, v13, c[8];\n"
    "dp3 r8.y, v13, c[9];\n"
    "dp3 r8.z, v13, c[10];\n"
    "dp4 oPos.x, v0, c[0];\n"
    "dp4 oPos.y, v0, c[1];\n"
    "dp4 oPos.z, v0, c[2];\n"
    "dp4 oPos.w, v0, c[3];\n"
    "mov oT0, v7;\n"
    "mul oT1, v7, c[14].x;\n"
    "mov oT1.zw, c[16].w;\n"
    "dp4 r10.x, v0, c[8];\n"
    "dp4 r10.y, v0, c[9];\n"
    "dp4 r10.z, v0, c[10];\n"
    "dp4 r10.w, v0, c[11];\n"
    "dp3 r11.x, v3, c[8];\n"
    "dp3 r11.y, v3, c[9];\n"
    "dp3 r11.z, v3, c[10];\n"
    "dp3 r0.x, r10, r10;\n"
    "rsq r0.x, r0.x;\n"
    "rcp oFog.x, -r0.x;\n"
    "add r0, c[87], -r10;\n"
    "dp3 r1.w, r0, r0;\n"
    "rsq r2.w, r1.w;\n"
    "mul r0, r0, r2.w;\n"
    "dst r3, r1.w, r2.w;\n"
    "dp3 r2.w, r3, c[83];\n"
    "rcp r1.w, r2.w;\n"
    "mul r5, r1.w, r0;\n"
    "dp3 r0.x, r5, r6;\n"
    "dp3 r0.y, r5, r7;\n"
    "dp3 r0.z, r5, r8;\n"
    "mad oT2, r0, c[17].w, c[17].w;\n"
    "add r0, c[82], -r10;\n"
    "dp3 r1.w, r0, r0;\n"
    "rsq r2.w, r1.w;\n"
    "mul r0, r0, r2.w;\n"
    "dst r3, r1.w, r2.w;\n"
    "dp3 r2.w, r3, c[78];\n"
    "rcp r1.w, r2.w;\n"
    "mul r5, r1.w, r0;\n"
    "dp3 r0.x, r5, r6;\n"
    "dp3 r0.y, r5, r7;\n"
    "dp3 r0.z, r5, r8;\n"
    "mad oD0, r0, c[17].w, c[17].w;\n"
    "add r0, c[77], -r10;\n"
    "dp3 r1.w, r0, r0;\n"
    "rsq r2.w, r1.w;\n"
    "mul r0, r0, r2.w;\n"
    "dst r3, r1.w, r2.w;\n"
    "dp3 r2.w, r3, c[73];\n"
    "rcp r1.w, r2.w;\n"
    "mul r5, r1.w, r0;\n"
    "dp3 r0.x, r5, r6;\n"
    "dp3 r0.y, r5, r7;\n"
    "dp3 r0.z, r5, r8;\n"
    "mad oD1, r0, c[17].w, c[17].w;\n"
    "add r0, -r10, c[7];\n"
    "mov r3, -r10;\n"
    "dp3 r0.w, r0, r0;\n"
    "dp3 r3.w, r3, r3;\n"
    "+rsq r1.w, r0.w;\n"
    "mul r2.xyzw, r0.xyzw, r1.wwww;\n"
    "+rsq r1.w, r3.w;\n"
    "mul r3, r3.xyzw, r1.wwww;\n"
    "dp3 r4.y, -r2, r11;\n"
    "sge r0.y, r4.y, c[16].x;\n"
    "mul r1.z, r4.y, r0.y;\n"
    "dp3 r1.x, r3, r11;\n"
    "max r1.w, -r1.x, r1.x;\n"
    "dp3 r0.w, r3, -r2;\n"
    "max oT3.x, r1.w, r1.z;\n"
    "add oT3.y, r0.w, c[16].w;\n";

char cBumpedIrradianceVP[] =
    "vs_1_1 \n"
    "dp4 oPos.x, v0, c[0];\n"
    "dp4 oPos.y, v0, c[1];\n"
    "dp4 oPos.z, v0, c[2];\n"
    "dp4 oPos.w, v0, c[3];\n"
    "dp4 r10.x, v0, c[8];\n"
    "dp4 r10.y, v0, c[9];\n"
    "dp4 r10.z, v0, c[10];\n"
    "dp4 r10.w, v0, c[11];\n"
    "dp3 r0.w, r10, r10;\n"
    "rsq r0.w, r0.w;\n"
    "rcp oFog.x, -r0.w;\n"
    "dp3 r11.x, v3, c[8];\n"
    "dp3 r11.y, v3, c[9];\n"
    "dp3 r11.z, v3, c[10];\n"
    "dp3 r1.x, c[8], v11;\n"
    "dp3 r1.y, c[9], v11;\n"
    "dp3 r1.z, c[10], v11;\n"
    "dp3 r2.x, c[8], v12;\n"
    "dp3 r2.y, c[9], v12;\n"
    "dp3 r2.z, c[10], v12;\n"
    "dp3 r3.x, c[8], v13;\n"
    "dp3 r3.y, c[9], v13;\n"
    "dp3 r3.z, c[10], v13;\n"
    "dp3 oT1.x, c[92], r1;\n"
    "dp3 oT2.x, c[91], r1;\n"
    "dp3 oT3.x, c[90], r1;\n"
    "dp3 oT1.y, c[92], r2;\n"
    "dp3 oT2.y, c[91], r2;\n"
    "dp3 oT3.y, c[90], r2;\n"
    "dp3 oT1.z, c[92], r3;\n"
    "dp3 oT2.z, c[91], r3;\n"
    "dp3 oT3.z, c[90], r3;\n"
    "dp3 oT1.w, c[92], -r10;\n"
    "dp3 oT2.w, c[91], -r10;\n"
    "dp3 oT3.w, c[90], -r10;\n"
    "mul oT0, v7, c[14].x;\n"
    "mov oT0.zw, c[16].w;\n"
    "mov r9, c[16].xxxw;\n";

D3DVERTEXELEMENT9 cIrradianceSphereMapVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cIrradianceVertexAlphaVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cIrradianceSphereMapVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mul   r2.xyz, r11, c[13].w;\n"
    "mov   r9, c[15].wwwz;\n"
    "dp3   r0.x, r10, r2;\n"
    "mul   r1, r0.x, r2.xyz;\n"
    "mad   r4, -r1, c[16].y, r10;\n"
    "add   r4.z, r4.z, c[16].w;\n"
    "dp3   r5.x, r4, r4;\n"
    "rsq   r5.y, r5.x;\n"
    "rcp   r5.z, c[16].y;\n"
    "mul   r5.x, r5.z, r5.y;\n"
    "mov   r6.xyzw, c[16].xxxw;\n"
    "mad   r6.x, r4.x, r5.x, c[17].w;\n"
    "mad   r6.y, r4.y, r5.x, c[17].w;\n"
    "mov\toT0, v7;\n"
    "mov\toT2, v7;\n"
    "mov\toT1, r6;\n"
    "mov  oD1.w, v4.x;\n";

D3DVERTEXELEMENT9 cIrradianceSphereMapLightVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cIrradianceSphereMapColorVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    D3DDECL_END()
};

char cIrradianceSphereMapLightVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r9, c[15].wwwz;\n"
    "dp3   r0.x, r10, r11;\n"
    "mul   r1, r0.x, r11.xyz;\n"
    "mad   r4, -r1, c[16].y, r10;\n"
    "add   r4.z, r4.z, c[16].w;\n"
    "dp3   r5.x, r4, r4;\n"
    "rsq   r5.y, r5.x;\n"
    "rcp   r5.z, c[16].y;\n"
    "mul   r5.x, r5.z, r5.y;\n"
    "mov   r6.xyzw, c[16].xxxw;\n"
    "mad   r6.x, r4.x, r5.x, c[17].w;\n"
    "mad   r6.y, r4.y, r5.x, c[17].w;\n"
    "mov\toT0, v7;\n"
    "mov  oT1, v8;\n"
    "mov  oT1.z, c[14].z;\n"
    "mov\toT2, v7;\n"
    "mov\toT3, r6;\n"
    "mov  oD1, v5;\n";

D3DVERTEXELEMENT9 cSkinBumpedIrradianceVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 0},
    {3, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 1},
    {3, 24, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TANGENT, 2},
    D3DDECL_END()
};

char cSkinBumpedDecalVP[] =
    "vs_1_1 \n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r4.x, v0, r1;\n"
    "dp4 r4.y, v0, r2;\n"
    "dp4 r4.z, v0, r3;\n"
    "mov r4.w, c[16].w;\n"
    "dp3 r9.x, v11, r1;\n"
    "dp3 r9.y, v11, r2;\n"
    "dp3 r9.z, v11, r3;\n"
    "dp3 r9.w, r9, r9;\n"
    "rsq r9.w, r9.w;\n"
    "mul r9, r9, r9.w;\n"
    "dp3 r6.x, r9, c[8];\n"
    "dp3 r6.y, r9, c[9];\n"
    "dp3 r6.z, r9, c[10];\n"
    "dp3 r9.x, v12, r1;\n"
    "dp3 r9.y, v12, r2;\n"
    "dp3 r9.z, v12, r3;\n"
    "dp3 r9.w, r9, r9;\n"
    "rsq r9.w, r9.w;\n"
    "mul r9, r9, r9.w;\n"
    "dp3 r7.x, r9, c[8];\n"
    "dp3 r7.y, r9, c[9];\n"
    "dp3 r7.z, r9, c[10];\n"
    "dp3 r9.x, v13, r1;\n"
    "dp3 r9.y, v13, r2;\n"
    "dp3 r9.z, v13, r3;\n"
    "dp3 r9.w, r9, r9;\n"
    "rsq r9.w, r9.w;\n"
    "mul r9, r9, r9.w;\n"
    "dp3 r8.x, r9, c[8];\n"
    "dp3 r8.y, r9, c[9];\n"
    "dp3 r8.z, r9, c[10];\n"
    "dp4   oPos.x, r4, c[0];\n"
    "dp4   oPos.y, r4, c[1];\n"
    "dp4   oPos.z, r4, c[2];\n"
    "dp4   oPos.w, r4, c[3];\n"
    "mov oT0, v7;\n"
    "mul oT1, v7, c[14].x;\n"
    "mov oT1.zw, c[16].w;\n"
    "dp4 r10.x, r4, c[8];\n"
    "dp4 r10.y, r4, c[9];\n"
    "dp4 r10.z, r4, c[10];\n"
    "dp4 r10.w, r4, c[11];\n"
    "dp3 r0.x, r10, r10;\n"
    "rsq r0.x, r0.x;\n"
    "rcp oFog.x, -r0.x;\n"
    "add r0, c[87], -r10;\n"
    "dp3 r1.w, r0, r0;\n"
    "rsq r2.w, r1.w;\n"
    "mul r0, r0, r2.w;\n"
    "dst r3, r1.w, r2.w;\n"
    "dp3 r2.w, r3, c[83];\n"
    "rcp r1.w, r2.w;\n"
    "mul r5, r1.w, r0;\n"
    "dp3 r0.x, r5, r6;\n"
    "dp3 r0.y, r5, r7;\n"
    "dp3 r0.z, r5, r8;\n"
    "mad oT2, r0, c[17].w, c[17].w;\n"
    "add r0, c[82], -r10;\n"
    "dp3 r1.w, r0, r0;\n"
    "rsq r2.w, r1.w;\n"
    "mul r0, r0, r2.w;\n"
    "dst r3, r1.w, r2.w;\n"
    "dp3 r2.w, r3, c[78];\n"
    "rcp r1.w, r2.w;\n"
    "mul r5, r1.w, r0;\n"
    "dp3 r0.x, r5, r6;\n"
    "dp3 r0.y, r5, r7;\n"
    "dp3 r0.z, r5, r8;\n"
    "mad oD0, r0, c[17].w, c[17].w;\n"
    "add r0, c[77], -r10;\n"
    "dp3 r1.w, r0, r0;\n"
    "rsq r2.w, r1.w;\n"
    "mul r0, r0, r2.w;\n"
    "dst r3, r1.w, r2.w;\n"
    "dp3 r2.w, r3, c[73];\n"
    "rcp r1.w, r2.w;\n"
    "mul r5, r1.w, r0;\n"
    "dp3 r0.x, r5, r6;\n"
    "dp3 r0.y, r5, r7;\n"
    "dp3 r0.z, r5, r8;\n"
    "mad oD1, r0, c[17].w, c[17].w;\n"
    "add r0, -r10, c[7];\n"
    "mov r3, -r10;\n"
    "dp3 r0.w, r0, r0;\n"
    "dp3 r3.w, r3, r3;\n"
    "+rsq r1.w, r0.w;\n"
    "mul r2.xyzw, r0.xyzw, r1.wwww;\n"
    "+rsq r1.w, r3.w;\n"
    "mul r3, r3.xyzw, r1.wwww;\n"
    "dp3 r4.y, -r2, r8;\n"
    "sge r0.y, r4.y, c[16].x;\n"
    "mul r1.z, r4.y, r0.y;\n"
    "dp3 r1.x, r3, r8;\n"
    "max r1.w, -r1.x, r1.x;\n"
    "dp3 r0.w, r3, -r2;\n"
    "max oT3.x, r1.w, r1.z;\n"
    "add oT3.y, r0.w, c[16].w;\n";

char cSkinBumpedIrradianceVP[] =
    "vs_1_1\n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r4.x, v0, r1;\n"
    "dp4 r4.y, v0, r2;\n"
    "dp4 r4.z, v0, r3;\n"
    "mov r4.w, c[16].w;\n"
    "dp3 r5.x, v3, r1;\n"
    "dp3 r5.y, v3, r2;\n"
    "dp3 r5.z, v3, r3;\n"
    "dp4 oPos.x, r4, c[0];\n"
    "dp4 oPos.y, r4, c[1];\n"
    "dp4 oPos.z, r4, c[2];\n"
    "dp4 oPos.w, r4, c[3];\n"
    "dp4 r10.x, r4, c[8];\n"
    "dp4 r10.y, r4, c[9];\n"
    "dp4 r10.z, r4, c[10];\n"
    "dp4 r10.w, r4, c[11];\n"
    "dp3 r11.x, r5, c[8];\n"
    "dp3 r11.y, r5, c[9];\n"
    "dp3 r11.z, r5, c[10];\n"
    "dp3 r0.x, r10, r10;\n"
    "rsq r0.x, r0.x;\n"
    "rcp oFog.x, -r0.x;\n"
    "dp3 r9.x, v11, r1;\n"
    "dp3 r9.y, v11, r2;\n"
    "dp3 r9.z, v11, r3;\n"
    "dp3 r9.w, r9, r9;\n"
    "rsq r9.w, r9.w;\n"
    "mul r9, r9, r9.w;\n"
    "dp3 r6.x, r9, c[8];\n"
    "dp3 r6.y, r9, c[9];\n"
    "dp3 r6.z, r9, c[10];\n"
    "dp3 r9.x, v12, r1;\n"
    "dp3 r9.y, v12, r2;\n"
    "dp3 r9.z, v12, r3;\n"
    "dp3 r9.w, r9, r9;\n"
    "rsq r9.w, r9.w;\n"
    "mul r9, r9, r9.w;\n"
    "dp3 r7.x, r9, c[8];\n"
    "dp3 r7.y, r9, c[9];\n"
    "dp3 r7.z, r9, c[10];\n"
    "dp3 r9.x, v13, r1;\n"
    "dp3 r9.y, v13, r2;\n"
    "dp3 r9.z, v13, r3;\n"
    "dp3 r9.w, r9, r9;\n"
    "rsq r9.w, r9.w;\n"
    "mul r9, r9, r9.w;\n"
    "dp3 r8.x, r9, c[8];\n"
    "dp3 r8.y, r9, c[9];\n"
    "dp3 r8.z, r9, c[10];\n"
    "dp3 oT1.x, c[92], r6;\n"
    "dp3 oT2.x, c[91], r6;\n"
    "dp3 oT3.x, c[90], r6;\n"
    "dp3 oT1.y, c[92], r7;\n"
    "dp3 oT2.y, c[91], r7;\n"
    "dp3 oT3.y, c[90], r7;\n"
    "dp3 oT1.z, c[92], r8;\n"
    "dp3 oT2.z, c[91], r8;\n"
    "dp3 oT3.z, c[90], r8;\n"
    "dp3 oT1.w, c[92], -r10;\n"
    "dp3 oT2.w, c[91], -r10;\n"
    "dp3 oT3.w, c[90], -r10;\n"
    "mul oT0, v7, c[14].x;\n"
    "mov oT0.zw, c[16].w;\n"
    "mov r9, c[16].xxxw;\n";

D3DVERTEXELEMENT9 cSkinSphereMapVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

D3DVERTEXELEMENT9 cSkinSphereMapVertexAlphaVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cSkinSphereMapVP[] =
    "vs_1_1 \n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r9.x, v0, r1;\n"
    "dp4 r9.y, v0, r2;\n"
    "dp4 r9.z, v0, r3;\n"
    "mov r9.w, c[16].w;\n"
    "dp3 r10.x, v3, r1;\n"
    "dp3 r10.y, v3, r2;\n"
    "dp3 r10.z, v3, r3;\n"
    "dp4   oPos.x, c[0], r9;\n"
    "dp4   oPos.y, c[1], r9;\n"
    "dp4   oPos.z, c[2], r9;\n"
    "dp4   oPos.w, c[3], r9;\n"
    "dp3   r11.x, c[8], r10;\n"
    "dp3   r11.y, c[9], r10;\n"
    "dp3   r11.z, c[10], r10;\n"
    "mov   r11.w, c[16].w;\n"
    "dp3   r11.w, r11, r11;\n"
    "dp4   r10.x, c[8], r9;\n"
    "+rsq  r1.w, r11.w;\n"
    "dp4   r10.y, c[9], r9;\n"
    "dp4   r10.z, c[10], r9;\n"
    "mov   r10.w, c[16].w;\n"
    "dp3   r4.w, r10, r10;\n"
    "mul   r11, r11, r1.w;\n"
    "+rsq   r1.w, r4.w;\n"
    "mov   r9, c[16].xxxw;\n"
    "+rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r0.x, r10, r11;\n"
    "mul   r1, r0.x, r11;\n"
    "mad   r4, -r1, c[16].y, r10;\n"
    "add   r4.z, r4.z, c[16].w;\n"
    "dp3   r5.x, r4, r4;\n"
    "rsq   r5.y, r5.x;\n"
    "rcp   r5.z, c[16].y;\n"
    "mul   r5.x, r5.z, r5.y;\n"
    "mov   r6.xyzw, c[16].xxxw;\n"
    "mad   r6.x, r4.x, r5.x, c[17].w;\n"
    "mad   r6.y, r4.y, r5.x, c[17].w;\n"
    "mov\toT0, v7;\n"
    "mov\toT2, v7;\n"
    "mov\toT1, r6;\n"
    "mov  oD1.w, v4.x;\n";

D3DVERTEXELEMENT9 cSkinSphereMapLightVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {3, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cSkinSphereMapLightVP[] =
    "vs_1_1 \n"
    "mov a0.x, v2.x;\n"
    "mul r1, c[a0.x],v1.x;\n"
    "mul r2, c[a0.x+1],v1.x;\n"
    "mul r3, c[a0.x+2],v1.x;\n"
    "mov a0.x, v2.y;\n"
    "mad r1, c[a0.x],v1.y,r1;\n"
    "mad r2, c[a0.x+1],v1.y,r2;\n"
    "mad r3, c[a0.x+2],v1.y,r3;\n"
    "mov a0.x, v2.z;\n"
    "mad r1, c[a0.x],v1.z,r1;\n"
    "mad r2, c[a0.x+1],v1.z,r2;\n"
    "mad r3, c[a0.x+2],v1.z,r3;\n"
    "dp4 r9.x, v0, r1;\n"
    "dp4 r9.y, v0, r2;\n"
    "dp4 r9.z, v0, r3;\n"
    "mov r9.w, c[16].w;\n"
    "dp3 r10.x, v3, r1;\n"
    "dp3 r10.y, v3, r2;\n"
    "dp3 r10.z, v3, r3;\n"
    "dp4   oPos.x, c[0], r9;\n"
    "dp4   oPos.y, c[1], r9;\n"
    "dp4   oPos.z, c[2], r9;\n"
    "dp4   oPos.w, c[3], r9;\n"
    "dp3   r11.x, c[8], r10;\n"
    "dp3   r11.y, c[9], r10;\n"
    "dp3   r11.z, c[10], r10;\n"
    "mov   r11.w, c[16].w;\n"
    "dp3   r11.w, r11, r11;\n"
    "dp4   r10.x, c[8], r9;\n"
    "+rsq  r1.w, r11.w;\n"
    "dp4   r10.y, c[9], r9;\n"
    "dp4   r10.z, c[10], r9;\n"
    "mov   r10.w, c[16].w;\n"
    "dp3   r4.w, r10, r10;\n"
    "mul   r11, r11, r1.w;\n"
    "+rsq   r1.w, r4.w;\n"
    "mov   r9, c[16].xxxw;\n"
    "+rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "dp3   r0.x, r10, r11;\n"
    "mul   r1, r0.x, r11;\n"
    "mad   r4, -r1, c[16].y, r10;\n"
    "add   r4.z, r4.z, c[16].w;\n"
    "dp3   r5.x, r4, r4;\n"
    "rsq   r5.y, r5.x;\n"
    "rcp   r5.z, c[16].y;\n"
    "mul   r5.x, r5.z, r5.y;\n"
    "mov   r6.xyzw, c[16].xxxw;\n"
    "mad   r6.x, r4.x, r5.x, c[17].w;\n"
    "mad   r6.y, r4.y, r5.x, c[17].w;\n"
    "mov\toT0, v7;\n"
    "mov    oT1, v8;\n"
    "mov    oT1.z, c[14].z;\n"
    "mov\toT2, v7;\n"
    "mov\toT3, r6;\n";

D3DVERTEXELEMENT9 cSkinCubeMapVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    {2, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

char cSkinCubeMapVP[] =
    "vs_1_1 \n"
    "mov   a0.x, v2.x;\n"
    "dp4   r1.x, v0, c[a0.x];\n"
    "dp4   r1.y, v0, c[a0.x+1];\n"
    "dp4   r1.z, v0, c[a0.x+2];\n"
    "dp3   r5.x, v3, c[a0.x];\n"
    "dp3   r5.y, v3, c[a0.x+1];\n"
    "dp3   r5.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.y;\n"
    "dp4   r2.x, v0, c[a0.x];\n"
    "dp4   r2.y, v0, c[a0.x+1];\n"
    "dp4   r2.z, v0, c[a0.x+2];\n"
    "dp3   r6.x, v3, c[a0.x];\n"
    "dp3   r6.y, v3, c[a0.x+1];\n"
    "dp3   r6.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.z;\n"
    "dp4   r3.x, v0, c[a0.x];\n"
    "dp4   r3.y, v0, c[a0.x+1];\n"
    "dp4   r3.z, v0, c[a0.x+2];\n"
    "dp3   r7.x, v3, c[a0.x];\n"
    "dp3   r7.y, v3, c[a0.x+1];\n"
    "dp3   r7.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.w;\n"
    "dp4   r4.x, v0, c[a0.x];\n"
    "dp4   r4.y, v0, c[a0.x+1];\n"
    "dp4   r4.z, v0, c[a0.x+2];\n"
    "dp3   r8.x, v3, c[a0.x];\n"
    "dp3   r8.y, v3, c[a0.x+1];\n"
    "dp3   r8.z, v3, c[a0.x+2];\n"
    "mul   r9, v1.x, r1.xyz;\n"
    "mad   r9, r2.xyz, v1.y, r9;\n"
    "mad   r9, r3.xyz, v1.z, r9;\n"
    "mad   r9, r4.xyz, v1.w, r9;\n"
    "mov   r9.w, c[16].w;\n"
    "mul   r10, v1.x, r5.xyz;\n"
    "mad   r10, r6.xyz, v1.y, r10;\n"
    "mad   r10, r7.xyz, v1.z, r10;\n"
    "mad   r10, r8.xyz, v1.w, r10;\n"
    "dp4   oPos.x, c[0], r9;\n"
    "dp4   oPos.y, c[1], r9;\n"
    "dp4   oPos.z, c[2], r9;\n"
    "dp4   oPos.w, c[3], r9;\n"
    "dp3   r11.x, c[8], r10;\n"
    "dp3   r11.y, c[9], r10;\n"
    "dp3   r11.z, c[10], r10;\n"
    "mov   r11.w, c[16].w;\n"
    "dp3   r11.w, r11, r11;\n"
    "rsq   r11.w, r11.w;\n"
    "mul   r11, r11, r11.w;\n"
    "dp4   r10.x, c[8], r9;\n"
    "dp4   r10.y, c[9], r9;\n"
    "dp4   r10.z, c[10], r9;\n"
    "mov   r10.w, c[16].w;\n"
    "dp3   r1.w, r10, r10;\n"
    "rsq   r1.w, r1.w;\n"
    "rcp   r1.w, r1.w;\n"
    "mov  oFog.x, -r1.w;\n"
    "mov   r9, c[16].xxxw;\n"
    "mov   oT0, v7;\n"
    "dp3   r0.x, -r10, r11;\n"
    "mul   r1, r0.x, r11;\n"
    "mul   r2, r1, c[16].y;\n"
    "add   r3, r10, r2;\n"
    "dp3   r3.w, r3, r3;\n"
    "rsq   r3.w, r3.w;\n"
    "mul   r3, r3, r3.w;\n"
    "dp3   r4.x, c[92], r3;\n"
    "dp3   r4.y, c[91], r3;\n"
    "dp3   r4.z, c[90], r3;\n"
    "mov   r4.w, c[16].w;\n"
    "mov   oT1, r4;";

D3DVERTEXELEMENT9 cDoubleSidedGPUShadowsVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    D3DDECL_END()
};

char cDoubleSidedGPUShadowsVP[] =
    "vs_1_1\n"
    "mov    r1, c[14];\n"
    "dp4    r0.x, c[4], r1;\n"
    "dp4    r0.y, c[5], r1;\n"
    "dp4    r0.z, c[6], r1;\n"
    "dp4    r0.w, c[7], r1;\n"
    "add    r1, v0, -r0;\n"
    "dp3    r0.w, r1, r1;\n"
    "rsq    r1.w, r0.w;\n"
    "mul    r2.xyz, r1.xyz, r1.w;\n"
    "mov    r2.w, c[13].y;\n"
    "dp3    r0.x, r2, v3;\n"
    "slt    r3.x, r0.x, c[13].y;\n"
    "rcp    r0.w, r1.w;\n"
    "add    r4.w, c[13].w, -r0.w;\n"
    "max    r5.w, c[13].y, r4.w;\n"
    "mul    r6, r2, r5.w;\n"
    "mad    r7, r6, r3.x, v0;\n"
    "dp4   oPos.x, c[0], r7;\n"
    "dp4   oPos.y, c[1], r7;\n"
    "dp4   oPos.z, c[2], r7;\n"
    "dp4   oPos.w, c[3], r7;\n"
    "mov oD0.xyzw, c[16];\n"
    "mov oB0.xyzw, c[17];\n";

D3DVERTEXELEMENT9 cSkinShadowXboxVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    {1, 0, D3DDECLTYPE_FLOAT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDWEIGHT, 0},
    {1, 16, D3DDECLTYPE_SHORT4, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_BLENDINDICES, 0},
    D3DDECL_END()
};

char cSkinShadowXboxVP[] =
    "vs_1_1 \n"
    "mov   a0.x, v2.x;\n"
    "dp4   r1.x, v0, c[a0.x];\n"
    "dp4   r1.y, v0, c[a0.x+1];\n"
    "dp4   r1.z, v0, c[a0.x+2];\n"
    "dp3   r5.x, v3, c[a0.x];\n"
    "dp3   r5.y, v3, c[a0.x+1];\n"
    "dp3   r5.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.y;\n"
    "dp4   r2.x, v0, c[a0.x];\n"
    "dp4   r2.y, v0, c[a0.x+1];\n"
    "dp4   r2.z, v0, c[a0.x+2];\n"
    "dp3   r6.x, v3, c[a0.x];\n"
    "dp3   r6.y, v3, c[a0.x+1];\n"
    "dp3   r6.z, v3, c[a0.x+2];\n"
    "mov   a0.x, v2.z;\n"
    "dp4   r3.x, v0, c[a0.x];\n"
    "dp4   r3.y, v0, c[a0.x+1];\n"
    "dp4   r3.z, v0, c[a0.x+2];\n"
    "dp3   r7.x, v3, c[a0.x];\n"
    "dp3   r7.y, v3, c[a0.x+1];\n"
    "dp3   r7.z, v3, c[a0.x+2];\n"
    "mul   r9, v1.x, r1.xyz;\n"
    "mad   r9, r2.xyz, v1.y, r9;\n"
    "mad   r9, r3.xyz, v1.z, r9;\n"
    "mov   r9.w, c[13].x;\n"
    "mul   r10, v1.xxx, r5.xyz;\n"
    "mad   r10, r6.xyz, v1.y, r10;\n"
    "mad   r10, r7.xyz, v1.z, r10;\n"
    "mov    r1, c[14];\n"
    "dp4    r0.x, c[4], r1;\n"
    "dp4    r0.y, c[5], r1;\n"
    "dp4    r0.z, c[6], r1;\n"
    "dp4    r0.w, c[7], r1;\n"
    "add    r1, r9, -r0;\n"
    "dp3    r0.w, r1, r1;\n"
    "rsq    r1.w, r0.w;\n"
    "mul    r2.xyz, r1.xyz, r1.w;\n"
    "mov    r2.w, c[13].y;\n"
    "dp3    r0.x, r2, r10;\n"
    "slt    r3.x, r0.x, c[13].y;\n"
    "rcp    r0.w, r1.w;\n"
    "add    r4.w, c[13].w, -r0.w;\n"
    "max    r5.w, c[13].y, r4.w;\n"
    "mul    r6, r2, r5.w;\n"
    "mad    r7, r6, r3.x, r9;\n"
    "dp4   oPos.x, c[0], r7;\n"
    "dp4   oPos.y, c[1], r7;\n"
    "dp4   oPos.z, c[2], r7;\n"
    "dp4   oPos.w, c[3], r7;\n"
    "mov oD0.xyzw, c[16];\n"
    "mov oB0.xyzw, c[17];\n";

D3DVERTEXELEMENT9 cLightmapGrassVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {1, 0, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {1, 8, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cLightmapGrassVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4 r10.x, v0, c[8];\n"
    "dp4 r10.y, v0, c[9];\n"
    "dp4 r10.z, v0, c[10];\n"
    "dp4 r10.w, v0, c[11];\n"
    "dp3 r0.x, r10, r10;\n"
    "rsq r0.x, r0.x;\n"
    "rcp oFog.x, -r0.x;\n"
    "mov   oD0, c[94];\n"
    "mov   oT0, v9;\n"
    "mov   oT1, v10;\n";

D3DVERTEXELEMENT9 cFFVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    D3DDECL_END()
};

char cFFVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, c[94];\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFTex1VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

char cFFTex1VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, c[94];\n"
    "mov   oT0, v9;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFTex2VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 20, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cFFTex2VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, c[94];\n"
    "mov   oT0, v9;\n"
    "mov   oT1, v10;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFTex3VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 20, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {0, 28, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 2},
    D3DDECL_END()
};

char cFFTex3VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, c[94];\n"
    "mov   oT0, v9;\n"
    "mov   oT1, v10;\n"
    "mov   oT2, v11;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFTex4VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 20, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {0, 28, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 2},
    {0, 36, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 3},
    D3DDECL_END()
};

char cFFTex4VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, c[94];\n"
    "mov   oT0, v9;\n"
    "mov   oT1, v10;\n"
    "mov   oT2, v11;\n"
    "mov   oT3, v12;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFDiffuseVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    D3DDECL_END()
};

char cFFDiffuseVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, v3;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFDiffuseTex1VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    D3DDECL_END()
};

char cFFDiffuseTex1VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, v3;\n"
    "mov   oT0, v9;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFDiffuseTex2VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

char cFFDiffuseTex2VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, v3;\n"
    "mov   oT0, v9;\n"
    "mov   oT1, v10;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFDiffuseTex3VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {0, 32, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 2},
    D3DDECL_END()
};

char cFFDiffuseTex3VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, v3;\n"
    "mov   oT0, v9;\n"
    "mov   oT1, v10;\n"
    "mov   oT2, v11;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFDiffuseTex4VPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0},
    {0, 16, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 24, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    {0, 32, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 2},
    {0, 40, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 3},
    D3DDECL_END()
};

char cFFDiffuseTex4VP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "mov   oD0, v3;\n"
    "mov   oT0, v9;\n"
    "mov   oT1, v10;\n"
    "mov   oT2, v11;\n"
    "mov   oT3, v12;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cFFLitVPDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0},
    D3DDECL_END()
};

char cFFLitVP[] =
    "vs_1_1 \n"
    "dp4   oPos.x, c[0], v0;\n"
    "dp4   oPos.y, c[1], v0;\n"
    "dp4   oPos.z, c[2], v0;\n"
    "dp4   oPos.w, c[3], v0;\n"
    "dp4   r10.x, c[8], v0;\n"
    "dp4   r10.y, c[9], v0;\n"
    "dp4   r10.z, c[10], v0;\n"
    "dp4   r10.w, c[11], v0;\n"
    "dp3   r11.x, c[8], v3;\n"
    "dp3   r11.y, c[9], v3;\n"
    "dp3   r11.z, c[10], v3;\n"
    "mov   r9, c[15].wwwz;\n"
    "mov   oFog.x, c[17].x;\n";

D3DVERTEXELEMENT9 cHeatDistortionDeclaration[] =
{
    {0, 0, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_POSITION, 0},
    {0, 12, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 0},
    {0, 20, D3DDECLTYPE_FLOAT2, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, 1},
    D3DDECL_END()
};

// PC 0x0063E920
void D3DRender::GenProgramsNV(unsigned int nCount, unsigned int* pnPrograms)
{
    for (unsigned int i = 0; i < nCount; i++)
    {
        int nProgram;
        for (nProgram = 1; nProgram < cm_listShaderObjects.m_nCount; nProgram++)
        {
            if (cm_listShaderObjects[nProgram] == NULL)
            {
                pnPrograms[i] = nProgram;
                cm_listShaderObjects[nProgram] = new AuroraShaderObject;
                break;
            }
        }
        if (nProgram == cm_listShaderObjects.m_nCount)
        {
            cm_listShaderObjects.Add(new AuroraShaderObject);
            pnPrograms[i] = nProgram;
        }
    }
}

// PC 0x0063E460
void TrackMatrices()
{
    D3DRender::BindVertexProgram(0);
}

// PC 0x0063E6A0
VertexProgram::VertexProgram(char* sProgram, D3DVERTEXELEMENT9* pDeclaration, const char* sName, bool bLighting,
                             bool bWorldSpaceLights, bool bFixedFunction)
{
    if (g_bUseVertexOpts)
    {
        unsigned short anOffsets[4];
        unsigned short anTypeSizes[17];
        anOffsets[0] = 0;
        anOffsets[1] = 0;
        anOffsets[2] = 0;
        anOffsets[3] = 0;
        anTypeSizes[D3DDECLTYPE_FLOAT1] = 4;
        anTypeSizes[D3DDECLTYPE_FLOAT2] = 8;
        anTypeSizes[D3DDECLTYPE_FLOAT3] = 12;
        anTypeSizes[D3DDECLTYPE_FLOAT4] = 16;
        anTypeSizes[D3DDECLTYPE_D3DCOLOR] = 4;
        anTypeSizes[D3DDECLTYPE_UBYTE4] = 4;
        anTypeSizes[D3DDECLTYPE_SHORT2] = 4;
        anTypeSizes[D3DDECLTYPE_SHORT4] = 8;
        anTypeSizes[D3DDECLTYPE_UBYTE4N] = 4;
        anTypeSizes[D3DDECLTYPE_SHORT2N] = 4;
        anTypeSizes[D3DDECLTYPE_SHORT4N] = 8;
        anTypeSizes[D3DDECLTYPE_USHORT2N] = 4;
        anTypeSizes[D3DDECLTYPE_USHORT4N] = 8;
        anTypeSizes[D3DDECLTYPE_UDEC3] = 4;
        anTypeSizes[D3DDECLTYPE_DEC3N] = 4;
        anTypeSizes[D3DDECLTYPE_FLOAT16_2] = 4;
        anTypeSizes[D3DDECLTYPE_FLOAT16_4] = 8;
        for (int i = 0; pDeclaration[i].Type != D3DDECLTYPE_UNUSED; i++)
        {
            if ((RenderSystem::pCurDev->m_cCaps.DeclTypes & (D3DDTCAPS_UBYTE4 | D3DDTCAPS_SHORT2N)) != 0 &&
                pDeclaration[i].Usage == D3DDECLUSAGE_BLENDINDICES)
            {
                pDeclaration[i].Type = D3DDECLTYPE_UBYTE4;
            }
            if ((RenderSystem::pCurDev->m_cCaps.DeclTypes & (D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT4N)) != 0 &&
                (pDeclaration[i].Usage == D3DDECLUSAGE_BLENDWEIGHT || pDeclaration[i].Usage == D3DDECLUSAGE_TANGENT))
            {
                pDeclaration[i].Type = D3DDECLTYPE_SHORT4N;
            }
            pDeclaration[i].Offset = anOffsets[pDeclaration[i].Stream];
            anOffsets[pDeclaration[i].Stream] += anTypeSizes[pDeclaration[i].Type];
        }
    }
    m_sProgram = sProgram;
    m_nProgram = 0;
    m_pDeclaration = pDeclaration;
    FindNumberOfAllowedLights(bFixedFunction);
    m_bLoaded = false;
    m_bLighting = bLighting;
    m_bWorldSpaceLights = bWorldSpaceLights;
    m_bFixedFunction = bFixedFunction;
    strncpy(m_sName, sName, sizeof(m_sName));
    m_sName[sizeof(m_sName) - 1] = 0;
}

VertexProgram::~VertexProgram()
{
    DestroyDeviceShader();
}

void VertexProgram::DestroyDeviceShader()
{
    if (m_bLoaded)
    {
        unsigned int nProgram = m_nProgram;
        if (D3DRender::IsProgramNV(nProgram))
        {
            D3DRender::DeleteProgramsNV(1, &m_nProgram);
        }
        m_nProgram = 0;
        m_bLoaded = false;
    }
}

// No code of its own in the executable: every call is expanded
void VertexProgram::FindNumberOfAllowedLights(bool bFixedFunction)
{
    m_nNumLights = 3;
}

// PC 0x0063E470
void VertexProgram::EnableCache(bool bEnable)
{
    cm_bAllowVertexProgramCaching = bEnable;
    cm_pLastProg = NULL;
}

// PC 0x0063E490
void VertexProgram::SetCacheDirty()
{
    cm_pLastProg = NULL;
}

// PC 0x0063E4A0
void VertexProgram::EnableNullShader()
{
    cm_pLastProg = NULL;
    D3DRender::BindVertexProgram(0);
}

void VertexProgram::CreateDeviceShaderFromAscii()
{
    if (!m_bLoaded && m_sProgram != NULL && *m_sProgram != 0)
    {
        D3DRender::GenProgramsNV(1, &m_nProgram);
        D3DRender::BindVertexProgram(m_nProgram);
        char* sProgram = new char[8192];
        strcpy(sProgram, m_sProgram);
        D3DRender::LoadProgramNV(m_nProgram, strlen(sProgram), (const unsigned char*)sProgram, m_pDeclaration);
        delete[] sProgram;
        m_bLoaded = true;
    }
}

char* VertexProgram::GetAsciiShader()
{
    char* sProgram = new char[8192];
    strcpy(sProgram, m_sProgram);
    return sProgram;
}

void VertexProgram::SetScreenSpaceTransformConstants(const float* pfScale, const float* pfOffset)
{
}

// PC 0x0063E4C0
int VertexProgram::GetMaxNumBonesPerSkin()
{
    if (cm_bScreenSpaceShaders)
    {
        return 48;
    }
    return 17;
}

// PC 0x0063E4D0
int VertexProgram::GetStartingConstantForBone(int nBone)
{
    int nLastBone = GetMaxNumBonesPerSkin() - 1;
    if (nBone < 0)
    {
        nBone = 0;
    }
    else if (nBone > nLastBone)
    {
        nBone = nLastBone;
    }
    return nBone * 3;
}

int VertexProgram::GetBoneNumberForStartingConstant(int nConstant)
{
    // The bones past the first 17 stand in the negative constants
    if (cm_bScreenSpaceShaders && nConstant >= -94 && nConstant <= -2)
    {
        return (nConstant + 94) / 3 + 17;
    }
    if (nConstant >= 18 && nConstant <= 69)
    {
        return (nConstant - 18) / 3;
    }
    return 0;
}

// PC 0x0063EA50
bool VertexProgram::CreateDeviceShaderFromAssembled(void* pData, int nSize)
{
    if (m_bLoaded)
    {
        return true;
    }
    unsigned int nProgram;
    D3DRender::GenProgramsNV(1, &nProgram);
    D3DRender::BindVertexProgram(nProgram);
    D3DVERTEXELEMENT9* pDeclaration = m_pDeclaration;
    bool bResult = D3DRender::LoadByteCodeProgramNV(nProgram, pData, nSize, pDeclaration);
    if (bResult)
    {
        m_nProgram = nProgram;
        m_bLoaded = true;
    }
    else
    {
        D3DRender::DeleteProgramsNV(1, &nProgram);
    }
    return bResult;
}

// PC 0x0063E500
void VertexProgram::Enable()
{
    if (m_bLighting)
    {
        float afConstant[4];
        afConstant[3] = currentscene->m_pLightManager->m_fFadeRate;
        afConstant[0] = 0.0f;
        afConstant[1] = 0.0f;
        afConstant[2] = 0.0f;
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(13, afConstant, 1);
    }
    if (!cm_bAllowVertexProgramCaching || cm_pLastProg != this ||
        (currentscene != NULL && currentscene->m_pLightManager->GetAndSetIsChanged()))
    {
        cm_pLastProg = this;
        if (m_bLighting)
        {
            currentscene->m_pLightManager->SetupVertexProgramLightShaderConstants(m_nNumLights, m_bWorldSpaceLights,
                                                                                  false);
        }
        D3DRender::BindVertexProgram(m_nProgram);
    }
}

VertexProgramManager::VertexProgramManager()
{
    m_bInitialized = false;
}

// PC 0x00640410
VertexProgramManager::~VertexProgramManager()
{
    DestroyShaders();
}

// PC 0x0063EAF0
void VertexProgramManager::DestroyShaders()
{
    if (m_bInitialized)
    {
        for (int i = 0; i < m_lPrograms.m_nCount; i++)
        {
            delete m_lPrograms[i];
        }
        m_lPrograms.SetSize(0);
        m_bInitialized = false;
    }
}

void VertexProgramManager::ResetShaders()
{
    DestroyShaders();
    Initialize();
}

// PC 0x0063EBD0
void VertexProgramManager::Initialize()
{
    if (!m_bInitialized)
    {
        bool bShaders2 = D3DSHADER_VERSION_MAJOR(RenderSystem::pCurDev->m_cCaps.VertexShaderVersion) >= 2;
        if (SettingsSerializer::GetSetting("Render", "ForceShader1", 0, false, true))
        {
            bShaders2 = false;
        }
        m_apPrograms[VERTEX_PROGRAM_SKIN_LIGHTMAPPED] = new VertexProgram(cSkinVP, cSkinVP2TexDeclaration, "SkinTexVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_LIGHTMAPPED]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_FABRIC] = new VertexProgram(cSkinFabricVP, cSkinFabricVPDeclaration, "SkinFabricVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_FABRIC]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_FABRIC_TANGENT] = new VertexProgram(cSkinFabricVP, cSkinFabricVertexAlphaVPDeclaration, "SkinFabricVertexAlphaVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_FABRIC_TANGENT]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE] = new VertexProgram(cGlazeSkinVP, cGlazeSkinVPDeclaration, "SkinGlazeVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_ENV] = new VertexProgram(cGlazeEnvSkinVP, cGlazeSkinVPDeclaration, "SkinGlazeEnvVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_ENV]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED] = new VertexProgram(cGlazeSkinLightVP, cGlazeSkinLightVPDeclaration, "SkinLightMapGlazeVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED_ENV] = new VertexProgram(cGlazeEnvSkinVP, cGlazeSkinLightVPDeclaration, "SkinLightMapGlazeEnvVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED_ENV]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_BUMPED_DECAL] = new VertexProgram(cSkinBumpedDecalVP, cSkinBumpedIrradianceVPDeclaration, "SkinBumpedDecalVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_BUMPED_DECAL]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_BUMPED_IRRADIANCE] = new VertexProgram(cSkinBumpedIrradianceVP, cSkinBumpedIrradianceVPDeclaration, "SkinBumpedIrradianceVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_BUMPED_IRRADIANCE]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_RIM_LIGHT] = new VertexProgram(cSkinVP, cSkinVP1TexDeclaration, "SkinRimLitVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_RIM_LIGHT]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE] = new VertexProgram(cSkinSphereMapVP, cSkinSphereMapVPDeclaration, "SkinIrradianceSphereVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE_TANGENT] = new VertexProgram(cSkinSphereMapVP, cSkinSphereMapVertexAlphaVPDeclaration, bShaders2 ? "SkinIrradianceVertexAlphaVP" : "SkinIrradianceVertexAlphaVP1_1", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE_TANGENT]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE_LIGHT] = new VertexProgram(cSkinSphereMapLightVP, cSkinSphereMapLightVPDeclaration, "SkinLightMapIrradianceSphereVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_IRRADIANCE_LIGHT]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_NON_TEXTURED] = new VertexProgram(cSkinVP, cSkinVP0TexDeclaration, "SkinFlatNonTexturedVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_NON_TEXTURED]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_DECAL] = new VertexProgram(cSkinVP, cSkinVP1TexDeclaration, "SkinFlatDecalVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_FLAT_DECAL]);
        m_apPrograms[VERTEX_PROGRAM_LIGHTMAPPED] = new VertexProgram(cStandardVP, cStandardVP2Declaration, "LightMappedVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_LIGHTMAPPED]);
        m_apPrograms[VERTEX_PROGRAM_LIGHTMAPPED_COLOR] = new VertexProgram(cStandardVP, cStandardColorVPDeclaration, "VertexColorVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_LIGHTMAPPED_COLOR]);
        m_apPrograms[VERTEX_PROGRAM_FABRIC_LIGHTMAPPED] = new VertexProgram(cFabricLightVP, cFabricLightVPDeclaration, "LightMapFabricVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FABRIC_LIGHTMAPPED]);
        m_apPrograms[VERTEX_PROGRAM_FABRIC_LIGHTMAPPED_COLOR] = new VertexProgram(cFabricLightVP, cFabricColorVPDeclaration, "VertexColorFabricVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FABRIC_LIGHTMAPPED_COLOR]);
        m_apPrograms[VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED] = new VertexProgram(cFresnelLightVP, cFresnelLightVPDeclaration, "LightMapFresnelVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED]);
        m_apPrograms[VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED_COLOR] = new VertexProgram(cFresnelLightVP, cFresnelColorVPDeclaration, "VertexColorFresnelVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED_COLOR]);
        m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV] = new VertexProgram(cGlazeEnvVP, cGlazeLightVPDeclaration, "LightMapGlazeEnvVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV]);
        m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV_COLOR] = new VertexProgram(cGlazeEnvVP, cGlazeColorVPDeclaration, "VertexColorGlazeEnvVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV_COLOR]);
        m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED] = new VertexProgram(cGlazeLightVP, cGlazeLightVPDeclaration, "LightMapGlazeVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED]);
        m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_COLOR] = new VertexProgram(cGlazeLightVP, cGlazeColorVPDeclaration, "VertexColorGlazeVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_COLOR]);
        m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_LIGHT] = new VertexProgram(cIrradianceSphereMapLightVP, cIrradianceSphereMapLightVPDeclaration, "LightMapIrradianceSphereVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_LIGHT]);
        m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_LIGHT_COLOR] = new VertexProgram(cIrradianceSphereMapLightVP, cIrradianceSphereMapColorVPDeclaration, "VertexColorIrradianceSphereVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_LIGHT_COLOR]);
        m_apPrograms[VERTEX_PROGRAM_OVERLAY_LIGHTMAPPED] = new VertexProgram(cStandardVP3, cStandardVP3Declaration, "LightMapOverlayVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_OVERLAY_LIGHTMAPPED]);
        m_apPrograms[VERTEX_PROGRAM_OVERLAY_COLOR_TEXCOORD2] = new VertexProgram(cStandardVP3, cStandardColorVP2Declaration, "VertexColorOverlayVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_OVERLAY_COLOR_TEXCOORD2]);
        m_apPrograms[VERTEX_PROGRAM_FABRIC] = new VertexProgram(cFabricVP, cFabricVPDeclaration, "FabricVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FABRIC]);
        m_apPrograms[VERTEX_PROGRAM_FABRIC_TANGENT] = new VertexProgram(cFabricVP, cFabricVertexAlphaVPDeclaration, "FabricVertexALphaVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FABRIC_TANGENT]);
        m_apPrograms[VERTEX_PROGRAM_FABRIC_CLOTH] = new VertexProgram(cClothFabricVP, cFabricVPDeclaration, "ClothFabricVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FABRIC_CLOTH]);
        m_apPrograms[VERTEX_PROGRAM_FABRIC_CLOTH_TANGENT] = new VertexProgram(cClothFabricVP, cFabricVertexAlphaVPDeclaration, "ClothFabricVertexAlphaVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FABRIC_CLOTH_TANGENT]);
        m_apPrograms[VERTEX_PROGRAM_GLAZE] = new VertexProgram(cGlazeVP, cGlazeVPDeclaration, "GlazeVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_GLAZE]);
        m_apPrograms[VERTEX_PROGRAM_GLAZE_ENV] = new VertexProgram(cGlazeEnvVP, cGlazeVPDeclaration, "GlazeEnvVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_GLAZE_ENV]);
        m_apPrograms[VERTEX_PROGRAM_BUMPED_DECAL] = new VertexProgram(cBumpedDecalVP, cBumpedIrradianceVPDeclaration, "BumpedDecalVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_BUMPED_DECAL]);
        m_apPrograms[VERTEX_PROGRAM_BUMPED_IRRADIANCE] = new VertexProgram(cBumpedIrradianceVP, cBumpedIrradianceVPDeclaration, "BumpedIrradianceVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_BUMPED_IRRADIANCE]);
        m_apPrograms[VERTEX_PROGRAM_FLAT_RIM_LIGHT] = new VertexProgram(cStandardVP, cStandardVPDeclaration, "RimLitVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FLAT_RIM_LIGHT]);
        m_apPrograms[VERTEX_PROGRAM_IRRADIANCE] = new VertexProgram(cIrradianceSphereMapVP, cIrradianceSphereMapVPDeclaration, "IrradianceSphereVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_IRRADIANCE]);
        m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_TANGENT] = new VertexProgram(cIrradianceSphereMapVP, cIrradianceVertexAlphaVPDeclaration, "IrradianceVertexAlphaVP", true, true, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_TANGENT]);
        m_apPrograms[VERTEX_PROGRAM_SHADOW] = new VertexProgram(cDoubleSidedShadowVP, cDoubleSidedShadowVPDeclaration, "ShadowVariantVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SHADOW]);
        m_apPrograms[VERTEX_PROGRAM_SHADOW_VOLUME] = new VertexProgram(cDoubleSidedGPUShadowsVP, cDoubleSidedGPUShadowsVPDeclaration, "ShadowGPUVariantVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SHADOW_VOLUME]);
        m_apPrograms[VERTEX_PROGRAM_SKIN_SHADOW] = new VertexProgram(cSkinShadowXboxVP, cSkinShadowXboxVPDeclaration, "ShadowSkinVariantVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_SKIN_SHADOW]);
        m_apPrograms[VERTEX_PROGRAM_OCEAN_PLANE] = new VertexProgram(cOceanPlaneVP, cOceanPlaneVPDeclaration, "OceanPlaneVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_OCEAN_PLANE]);
        m_apPrograms[VERTEX_PROGRAM_OCEAN_PLANE_2PASS] = new VertexProgram(cOceanPlane2PassVP, cOceanPlaneVPDeclaration, "OceanPlane2PassVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_OCEAN_PLANE_2PASS]);
        m_apPrograms[VERTEX_PROGRAM_LIGHTMAP_GRASS] = new VertexProgram(cLightmapGrassVP, cLightmapGrassVPDeclaration, "LightmapGrassVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_LIGHTMAP_GRASS]);
        m_apPrograms[VERTEX_PROGRAM_FF] = new VertexProgram(cFFVP, cFFVPDeclaration, "FFVP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF]);
        m_apPrograms[VERTEX_PROGRAM_FF_TEX1] = new VertexProgram(cFFTex1VP, cFFTex1VPDeclaration, "FFTex1VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_TEX1]);
        m_apPrograms[VERTEX_PROGRAM_FF_TEX2] = new VertexProgram(cFFTex2VP, cFFTex2VPDeclaration, "FFTex2VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_TEX2]);
        m_apPrograms[VERTEX_PROGRAM_FF_TEX3] = new VertexProgram(cFFTex3VP, cFFTex3VPDeclaration, "FFTex3VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_TEX3]);
        m_apPrograms[VERTEX_PROGRAM_FF_TEX4] = new VertexProgram(cFFTex4VP, cFFTex4VPDeclaration, "FFTex4VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_TEX4]);
        m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE] = new VertexProgram(cFFDiffuseVP, cFFDiffuseVPDeclaration, "FFDiffuseVP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE]);
        m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1] = new VertexProgram(cFFDiffuseTex1VP, cFFDiffuseTex1VPDeclaration, "FFDiffuseTex1VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1]);
        m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX2] = new VertexProgram(cFFDiffuseTex2VP, cFFDiffuseTex2VPDeclaration, "FFDiffuseTex2VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX2]);
        m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX3] = new VertexProgram(cFFDiffuseTex3VP, cFFDiffuseTex3VPDeclaration, "FFDiffuseTex3VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX3]);
        m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX4] = new VertexProgram(cFFDiffuseTex4VP, cFFDiffuseTex4VPDeclaration, "FFDiffuseTex4VP", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX4]);
        m_apPrograms[VERTEX_PROGRAM_FF_LIT] = new VertexProgram(cFFLitVP, cFFLitVPDeclaration, "FFLitVP", true, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_LIT]);
        m_apPrograms[VERTEX_PROGRAM_HEAT_DISTORTION] = new VertexProgram(NULL, cHeatDistortionDeclaration, "HeatDistortionVP", false, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_HEAT_DISTORTION]);
        m_apPrograms[VERTEX_PROGRAM_FF_TEX4_PASS] = new VertexProgram("", cFFTex4VPDeclaration, "FFTex4VPass", false, false, true);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FF_TEX4_PASS]);
        m_apPrograms[VERTEX_PROGRAM_FLAT_DECAL] = new VertexProgram("", cStandardVPDeclaration, "NonRimLitVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_FLAT_DECAL]);
        m_apPrograms[VERTEX_PROGRAM_OVERLAY_COLOR] = new VertexProgram("", cStandardColorVPDeclaration, "VertexColorOverlayTex1VP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_OVERLAY_COLOR]);
        m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_NO_TEXCOORD] = new VertexProgram("", cFFLitVPDeclaration, "IrradianceNoTexVP", true, false, false);
        m_lPrograms.Add(m_apPrograms[VERTEX_PROGRAM_IRRADIANCE_NO_TEXCOORD]);
        char sFileName[128];
        VertexProgram** ppPrograms = m_lPrograms.m_pList;
        for (int i = 0; i < m_lPrograms.m_nCount; i++)
        {
            sprintf(sFileName, "shaderpc\\%s.vso", ppPrograms[i]->m_sName);
            FILE* pFile = fopen(sFileName, "rb");
            if (pFile == NULL)
            {
                OutputDebugString("VertexProgramManager::Initialize(): Can't open shader file: ");
                OutputDebugString(sFileName);
                OutputDebugString("\n");
                continue;
            }
            fseek(pFile, 0, SEEK_END);
            int nSize = ftell(pFile);
            fseek(pFile, 0, SEEK_SET);
            void* pData = new char[nSize];
            if (pData == NULL)
            {
                OutputDebugString("Out of memory allocating buffer for shader: ");
                OutputDebugString(sFileName);
                OutputDebugString("\n");
                fclose(pFile);
                continue;
            }
            fread(pData, nSize, 1, pFile);
            fclose(pFile);
            ppPrograms[i]->CreateDeviceShaderFromAssembled(pData, nSize);
            delete[] (char*)pData;
        }
        m_bInitialized = true;
    }
}

// PC 0x0063E810
VertexProgram* VertexProgramManager::GetFixedFunctionShader(MdlNodeTriMesh* pNode)
{
    unsigned long& nFormat = pNode->m_nVertexFormat;
    bool bNormals = (nFormat & VERTEX_FORMAT_NORMAL) != 0;
    bool bColors = (nFormat & VERTEX_FORMAT_COLOR) != 0;
    int nTextures = ((nFormat & VERTEX_FORMAT_TEXCOORD3) != 0) + ((nFormat & VERTEX_FORMAT_TEXCOORD2) != 0) +
                    ((nFormat & VERTEX_FORMAT_TEXCOORD1) != 0) + ((nFormat & VERTEX_FORMAT_TEXCOORD0) != 0);
    if (nFormat & VERTEX_FORMAT_TANGENT_SPACE)
        return NULL;
    if (nFormat & 0x100)
        return NULL;
    if (nFormat & 0x200)
        return NULL;
    if (nFormat & 0x400)
        return NULL;
    if (nFormat & VERTEX_FORMAT_ALPHA)
        return NULL;
    unsigned long nFlags = 0;
    if (pNode->m_nVertexFormat & VERTEX_FORMAT_POSITION)
    {
        nFlags = FIXED_FUNCTION_POSITION;
    }
    if (bNormals)
    {
        nFlags |= FIXED_FUNCTION_LIT;
    }
    if (bColors)
    {
        nFlags |= FIXED_FUNCTION_DIFFUSE;
    }
    switch (nTextures)
    {
    case 1:
        nFlags |= FIXED_FUNCTION_TEX1;
        break;
    case 2:
        nFlags |= FIXED_FUNCTION_TEX2;
        break;
    case 3:
        nFlags |= FIXED_FUNCTION_TEX3;
        break;
    case 4:
        nFlags |= FIXED_FUNCTION_TEX4;
        break;
    default:
        nFlags |= FIXED_FUNCTION_TEX0;
        break;
    }
    return GetFixedFunctionShader(nFlags, true);
}

// PC 0x0063E5B0
VertexProgram* VertexProgramManager::GetFixedFunctionShader(unsigned long nFlags, bool bAllowLit)
{
    if (!(nFlags & FIXED_FUNCTION_POSITION))
    {
        return NULL;
    }
    if (nFlags & FIXED_FUNCTION_LIT)
    {
        if (bAllowLit && !(nFlags & FIXED_FUNCTION_DIFFUSE) && !(nFlags & FIXED_FUNCTION_TEXTURES))
        {
            return m_apPrograms[VERTEX_PROGRAM_FF_LIT];
        }
        return NULL;
    }
    if (nFlags & FIXED_FUNCTION_DIFFUSE)
    {
        if (nFlags & FIXED_FUNCTION_TEX1)
        {
            return m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX1];
        }
        else if (nFlags & FIXED_FUNCTION_TEX2)
        {
            return m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX2];
        }
        else if (nFlags & FIXED_FUNCTION_TEX3)
        {
            return m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX3];
        }
        else if (nFlags & FIXED_FUNCTION_TEX4)
        {
            return m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE_TEX4];
        }
        return m_apPrograms[VERTEX_PROGRAM_FF_DIFFUSE];
    }
    if (nFlags & FIXED_FUNCTION_TEX1)
    {
        return m_apPrograms[VERTEX_PROGRAM_FF_TEX1];
    }
    else if (nFlags & FIXED_FUNCTION_TEX2)
    {
        return m_apPrograms[VERTEX_PROGRAM_FF_TEX2];
    }
    else if (nFlags & FIXED_FUNCTION_TEX3)
    {
        return m_apPrograms[VERTEX_PROGRAM_FF_TEX3];
    }
    else if (nFlags & FIXED_FUNCTION_TEX4)
    {
        return m_apPrograms[VERTEX_PROGRAM_FF_TEX4];
    }
    else
    {
        return m_apPrograms[VERTEX_PROGRAM_FF];
    }
}

// PC 0x0063E660
void VertexProgramManager::SetFFDiffuseColor(float fRed, float fGreen, float fBlue, float fAlpha)
{
    float afColor[4];
    afColor[0] = fRed;
    afColor[1] = fGreen;
    afColor[2] = fBlue;
    afColor[3] = fAlpha;
    D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(94, afColor, 1);
}

bool VertexProgramManager::VersionNumberMatches(int nVersion)
{
    if ((nVersion & 0xFFFF) != GetVersionNumber())
    {
        return false;
    }
    return (nVersion & 0x30000) == 0;
}

int VertexProgramManager::GetVersionNumber()
{
    return 0;
}

void VertexProgramManager::CalculateChecksums(const char* sProgram, List<int>& lstChecksums)
{
    lstChecksums.SetSize(3);
    int nLength = strlen(sProgram);
    int nSum = 0;
    int nWeightedSum = 0;
    for (int i = 0; i < nLength; i++)
    {
        nSum = (nSum + sProgram[i]) & 0x3FFFFFFF;
        nWeightedSum = (nWeightedSum + i * sProgram[i]) & 0x3FFFFFFF;
    }
    lstChecksums[0] = nLength;
    lstChecksums[1] = nSum;
    lstChecksums[2] = nWeightedSum;
}

bool VertexProgramManager::ReadFileHeader(void* pFile, int nSize, TightList<FileShaderData>& lstShaders)
{
    if ((int)(sizeof(int) * 2 + m_lPrograms.m_nCount * sizeof(FileShaderData)) > nSize)
    {
        return false;
    }
    int* pHeader = (int*)pFile;
    if (!VersionNumberMatches(pHeader[0]))
    {
        return false;
    }
    int nShaders = pHeader[1];
    lstShaders.SetSize(nShaders);
    memcpy(lstShaders.m_pList, pHeader + 2, nShaders * sizeof(FileShaderData));
    for (int i = 0; i < nShaders; i++)
    {
        if (lstShaders[i].m_nOffset + lstShaders[i].m_nSize > nSize)
        {
            return false;
        }
    }
    return true;
}

void VertexProgramManager::WriteFileHeader(FILE* pFile, List<List<int> >& lstChecksums, List<int>& lstSizes)
{
    int nOffset = sizeof(int) * 2 + m_lPrograms.m_nCount * sizeof(FileShaderData);
    int nVersion = GetVersionNumber();
    fwrite(&nVersion, sizeof(int), 1, pFile);
    int nShaders = m_lPrograms.m_nCount;
    fwrite(&nShaders, sizeof(int), 1, pFile);
    if (nShaders > 0)
    {
        FileShaderData* pShaders = new FileShaderData[nShaders];
        for (int i = 0; i < nShaders; i++)
        {
            pShaders[i].m_nSize = lstSizes[i];
            pShaders[i].m_nOffset = nOffset;
            pShaders[i].m_nNumChecksums = lstChecksums[i].m_nCount;
            memcpy(pShaders[i].m_anChecksums, lstChecksums[i].m_pList, lstChecksums[i].m_nCount * sizeof(int));
            nOffset += lstSizes[i];
        }
        fwrite(pShaders, sizeof(FileShaderData), nShaders, pFile);
        delete[] pShaders;
    }
}

int VertexProgramManager::WriteShaders(const char* sFileName)
{
    return 0;
}

char* writeshaders(char* sArguments)
{
    if (sArguments == NULL || *sArguments == 0)
        return "writeshaders <filename>";
    if (D3DRender::cm_VertexProgramManager.WriteShaders(sArguments))
        return "Success";
    return "Failed";
}

char* fixshaders(char* sArguments)
{
    D3DRender::cm_VertexProgramManager.DestroyShaders();
    D3DRender::cm_VertexProgramManager.Initialize();
    return "Success";
}

