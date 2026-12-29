#ifndef AURVERTEXPROG_H
#define AURVERTEXPROG_H

#include <d3d9.h>
#include "aurlist.h"

void TrackMatrices();

class VertexProgram
{
public:
    VertexProgram(char* sProgram, D3DVERTEXELEMENT9* pDeclaration, const char* sName, bool bLighting,
                  bool bWorldSpaceLights, bool bFixedFunction);
    ~VertexProgram()
    {
        DestroyDeviceShader();
    }

    static void SetCacheDirty();
    static void EnableCache(bool bEnable);
    static void EnableNullShader();
    static int GetMaxNumBonesPerSkin();
    static int GetStartingConstantForBone(int nBone);
    void Enable();
    bool CreateDeviceShaderFromAssembled(void* pData, int nSize);
    void DestroyDeviceShader();
    void CreateDeviceShaderFromAscii();
    char* GetAsciiShader();
    void FindNumberOfAllowedLights(bool);
    static int GetBoneNumberForStartingConstant(int);
    void SetScreenSpaceTransformConstants(const float*, const float*);

    static bool cm_bScreenSpaceShaders;
    static bool cm_bAllowVertexProgramCaching;
    static VertexProgram* cm_pLastProg;

    char* m_sProgram;
    D3DVERTEXELEMENT9* m_pDeclaration;
    int m_nReserved08;
    int m_nReserved0C;
    unsigned int m_nProgram;
    int m_nNumLights;
    bool m_bLighting;
    bool m_bWorldSpaceLights;
    bool m_bLoaded;
    bool m_bFixedFunction;
    char m_sName[64];
};

// The renderer's vertex programs, one slot per render path.
enum
{
    VERTEX_PROGRAM_SKIN_LIGHTMAPPED = 0,
    VERTEX_PROGRAM_SKIN_FABRIC = 1,
    VERTEX_PROGRAM_SKIN_GLAZE = 2,
    VERTEX_PROGRAM_SKIN_GLAZE_ENV = 3,
    VERTEX_PROGRAM_SKIN_BUMPED_DECAL = 4,
    VERTEX_PROGRAM_SKIN_BUMPED_IRRADIANCE = 5,
    VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED = 6,
    VERTEX_PROGRAM_SKIN_GLAZE_LIGHTMAPPED_ENV = 7,
    VERTEX_PROGRAM_SKIN_FLAT_RIM_LIGHT = 8,
    VERTEX_PROGRAM_SKIN_IRRADIANCE = 9,
    VERTEX_PROGRAM_SKIN_IRRADIANCE_LIGHT = 10,
    VERTEX_PROGRAM_SKIN_FLAT_NON_TEXTURED = 11,
    VERTEX_PROGRAM_SKIN_FLAT_DECAL = 12,
    VERTEX_PROGRAM_SKIN_IRRADIANCE_TANGENT = 13,
    VERTEX_PROGRAM_SKIN_FABRIC_TANGENT = 14,
    VERTEX_PROGRAM_LIGHTMAPPED = 15,
    VERTEX_PROGRAM_LIGHTMAPPED_COLOR = 16,
    VERTEX_PROGRAM_FABRIC_LIGHTMAPPED = 17,
    VERTEX_PROGRAM_FABRIC_LIGHTMAPPED_COLOR = 18,
    VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED = 19,
    VERTEX_PROGRAM_FRESNEL_LIGHTMAPPED_COLOR = 20,
    VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV = 21,
    VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_ENV_COLOR = 22,
    VERTEX_PROGRAM_GLAZE_LIGHTMAPPED = 23,
    VERTEX_PROGRAM_GLAZE_LIGHTMAPPED_COLOR = 24,
    VERTEX_PROGRAM_IRRADIANCE_LIGHT = 25,
    VERTEX_PROGRAM_IRRADIANCE_LIGHT_COLOR = 26,
    VERTEX_PROGRAM_OVERLAY_LIGHTMAPPED = 27,
    VERTEX_PROGRAM_OVERLAY_COLOR_TEXCOORD2 = 28,
    VERTEX_PROGRAM_FABRIC = 29,
    VERTEX_PROGRAM_FABRIC_CLOTH = 30,
    VERTEX_PROGRAM_GLAZE = 31,
    VERTEX_PROGRAM_GLAZE_ENV = 32,
    VERTEX_PROGRAM_BUMPED_DECAL = 33,
    VERTEX_PROGRAM_BUMPED_IRRADIANCE = 34,
    VERTEX_PROGRAM_FLAT_RIM_LIGHT = 35,
    VERTEX_PROGRAM_IRRADIANCE = 36,
    VERTEX_PROGRAM_IRRADIANCE_TANGENT = 37,
    VERTEX_PROGRAM_FABRIC_TANGENT = 38,
    VERTEX_PROGRAM_FABRIC_CLOTH_TANGENT = 39,
    VERTEX_PROGRAM_SHADOW = 40,
    VERTEX_PROGRAM_SHADOW_VOLUME = 41,
    VERTEX_PROGRAM_SKIN_SHADOW = 42,
    VERTEX_PROGRAM_OCEAN_PLANE = 43,
    VERTEX_PROGRAM_OCEAN_PLANE_2PASS = 44,
    VERTEX_PROGRAM_LIGHTMAP_GRASS = 45,
    VERTEX_PROGRAM_FF = 46,
    VERTEX_PROGRAM_FF_TEX1 = 47,
    VERTEX_PROGRAM_FF_TEX2 = 48,
    VERTEX_PROGRAM_FF_TEX3 = 49,
    VERTEX_PROGRAM_FF_TEX4 = 50,
    VERTEX_PROGRAM_FF_DIFFUSE = 51,
    VERTEX_PROGRAM_FF_DIFFUSE_TEX1 = 52,
    VERTEX_PROGRAM_FF_DIFFUSE_TEX2 = 53,
    VERTEX_PROGRAM_FF_DIFFUSE_TEX3 = 54,
    VERTEX_PROGRAM_FF_DIFFUSE_TEX4 = 55,
    VERTEX_PROGRAM_FF_LIT = 56,
    VERTEX_PROGRAM_HEAT_DISTORTION = 57,
    VERTEX_PROGRAM_FF_TEX4_PASS = 58,
    VERTEX_PROGRAM_FLAT_DECAL = 59,
    VERTEX_PROGRAM_OVERLAY_COLOR = 60,
    VERTEX_PROGRAM_IRRADIANCE_NO_TEXCOORD = 61,
    NUM_VERTEX_PROGRAMS = 62
};

// What a fixed-function stand-in program has to supply.
enum
{
    FIXED_FUNCTION_DIFFUSE = 0x0001,
    FIXED_FUNCTION_LIT = 0x0002,
    FIXED_FUNCTION_POSITION = 0x0010,
    FIXED_FUNCTION_TEX0 = 0x0800,
    FIXED_FUNCTION_TEX1 = 0x1000,
    FIXED_FUNCTION_TEX2 = 0x2000,
    FIXED_FUNCTION_TEX3 = 0x4000,
    FIXED_FUNCTION_TEX4 = 0x8000,
    FIXED_FUNCTION_TEXTURES = FIXED_FUNCTION_TEX1 | FIXED_FUNCTION_TEX2 | FIXED_FUNCTION_TEX3 | FIXED_FUNCTION_TEX4
};

class MdlNodeTriMesh;

class VertexProgramManager
{
public:
    // One shader in a file of assembled shaders; the header of the file is a list of them.
    struct FileShaderData
    {
        int m_nSize;
        int m_nOffset;
        int m_anChecksums[10];
        int m_nNumChecksums;
    };

    VertexProgramManager();
    ~VertexProgramManager();

    VertexProgram* GetFixedFunctionShader(unsigned long nFlags, bool bAllowLit);
    void SetFFDiffuseColor(float fRed, float fGreen, float fBlue, float fAlpha);
    VertexProgram* GetFixedFunctionShader(MdlNodeTriMesh* pNode);
    void DestroyShaders();
    void Initialize();
    void CalculateChecksums(const char*, List<int>&);
    static int GetVersionNumber();
    void ResetShaders();
    static bool VersionNumberMatches(int);
    bool ReadFileHeader(void* pFile, int nSize, TightList<FileShaderData>& lstShaders);
    void WriteFileHeader(FILE* pFile, List<List<int> >& lstChecksums, List<int>& lstSizes);
    int WriteShaders(const char*);

    VertexProgram* m_apPrograms[NUM_VERTEX_PROGRAMS];
    bool m_bInitialized;
    List<VertexProgram*> m_lPrograms;
};

#endif
