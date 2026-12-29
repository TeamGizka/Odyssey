#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <GL/gl.h>
#include "aurglext.h"
#include "../Math3D/math3d.h"

class D3DRender
{
public:
    static void GetStencilBits(int* pnBits);
};

DECLARE_HANDLE(HPBUFFERARB);

extern "C"
{
    // WGL_ARB_extensions_string
    const unsigned char*(WINAPI* wglGetExtensionsStringARB)(HDC hDC);

    // GL_ARB_multitexture
    void (WINAPI* glMultiTexCoord2iARB)(GLenum target, GLint s, GLint t);
    void (WINAPI* glMultiTexCoord3fARB)(GLenum target, GLfloat s, GLfloat t, GLfloat r);
    void (WINAPI* glMultiTexCoord2fvARB)(GLenum target, const GLfloat* v);
    void (WINAPI* glMultiTexCoord3fvARB)(GLenum target, const GLfloat* v);
    void (WINAPI* glMultiTexCoord4fvARB)(GLenum target, const GLfloat* v);
    void (WINAPI* glActiveTextureARB)(unsigned int nTexture);
    void (WINAPI* glClientActiveTextureARB)(unsigned int nTexture);

    // GL_ARB_vertex_program
    void (WINAPI* glVertexAttrib1sARB)(GLuint index, GLshort x);
    void (WINAPI* glVertexAttrib1fARB)(GLuint index, GLfloat x);
    void (WINAPI* glVertexAttrib1dARB)(GLuint index, GLdouble x);
    void (WINAPI* glVertexAttrib2sARB)(GLuint index, GLshort x, GLshort y);
    void (WINAPI* glVertexAttrib2fARB)(GLuint index, GLfloat x, GLfloat y);
    void (WINAPI* glVertexAttrib2dARB)(GLuint index, GLdouble x, GLdouble y);
    void (WINAPI* glVertexAttrib3sARB)(GLuint index, GLshort x, GLshort y, GLshort z);
    void (WINAPI* glVertexAttrib3fARB)(GLuint index, GLfloat x, GLfloat y, GLfloat z);
    void (WINAPI* glVertexAttrib3dARB)(GLuint index, GLdouble x, GLdouble y, GLdouble z);
    void (WINAPI* glVertexAttrib4sARB)(GLuint index, GLshort x, GLshort y, GLshort z,
        GLshort w);
    void (WINAPI* glVertexAttrib4fARB)(GLuint index, GLfloat x, GLfloat y, GLfloat z,
        GLfloat w);
    void (WINAPI* glVertexAttrib4dARB)(GLuint index, GLdouble x, GLdouble y, GLdouble z,
        GLdouble w);
    void (WINAPI* glVertexAttrib4NubARB)(GLuint index, GLubyte x, GLubyte y, GLubyte z,
        GLubyte w);
    void (WINAPI* glVertexAttrib1svARB)(GLuint index, const GLshort* v);
    void (WINAPI* glVertexAttrib1fvARB)(GLuint index, const GLfloat* v);
    void (WINAPI* glVertexAttrib1dvARB)(GLuint index, const GLdouble* v);
    void (WINAPI* glVertexAttrib2svARB)(GLuint index, const GLshort* v);
    void (WINAPI* glVertexAttrib2fvARB)(GLuint index, const GLfloat* v);
    void (WINAPI* glVertexAttrib2dvARB)(GLuint index, const GLdouble* v);
    void (WINAPI* glVertexAttrib3svARB)(GLuint index, const GLshort* v);
    void (WINAPI* glVertexAttrib3fvARB)(GLuint index, const GLfloat* v);
    void (WINAPI* glVertexAttrib3dvARB)(GLuint index, const GLdouble* v);
    void (WINAPI* glVertexAttrib4bvARB)(GLuint index, const GLbyte* v);
    void (WINAPI* glVertexAttrib4svARB)(GLuint index, const GLshort* v);
    void (WINAPI* glVertexAttrib4ivARB)(GLuint index, const GLint* v);
    void (WINAPI* glVertexAttrib4ubvARB)(GLuint index, const GLubyte* v);
    void (WINAPI* glVertexAttrib4usvARB)(GLuint index, const GLushort* v);
    void (WINAPI* glVertexAttrib4uivARB)(GLuint index, const GLuint* v);
    void (WINAPI* glVertexAttrib4fvARB)(GLuint index, const GLfloat* v);
    void (WINAPI* glVertexAttrib4dvARB)(GLuint index, const GLdouble* v);
    void (WINAPI* glVertexAttrib4NbvARB)(GLuint index, const GLbyte* v);
    void (WINAPI* glVertexAttrib4NsvARB)(GLuint index, const GLshort* v);
    void (WINAPI* glVertexAttrib4NivARB)(GLuint index, const GLint* v);
    void (WINAPI* glVertexAttrib4NubvARB)(GLuint index, const GLubyte* v);
    void (WINAPI* glVertexAttrib4NusvARB)(GLuint index, const GLushort* v);
    void (WINAPI* glVertexAttrib4NuivARB)(GLuint index, const GLuint* v);
    void (WINAPI* glVertexAttribPointerARB)(unsigned int, int, unsigned int, unsigned char,
        int, const void*);
    void (WINAPI* glEnableVertexAttribArrayARB)(unsigned int);
    void (WINAPI* glDisableVertexAttribArrayARB)(unsigned int);
    void (WINAPI* glProgramStringARB)(unsigned int, unsigned int, int, const void*);
    void (WINAPI* glBindProgramARB)(unsigned int nTarget, unsigned int nProgram);
    void (WINAPI* glDeleteProgramsARB)(int, const unsigned int*);
    void (WINAPI* glGenProgramsARB)(int, unsigned int*);
    void (WINAPI* glProgramEnvParameter4dARB)(GLenum target, GLuint index, GLdouble x,
        GLdouble y, GLdouble z, GLdouble w);
    void (WINAPI* glProgramEnvParameter4dvARB)(GLenum target, GLuint index,
        const GLdouble* params);
    void (WINAPI* glProgramEnvParameter4fARB)(unsigned int nTarget, unsigned int nIndex,
        float x, float y, float z, float w);
    void (WINAPI* glProgramEnvParameter4fvARB)(GLenum target, GLuint index,
        const GLfloat* params);
    void (WINAPI* glProgramLocalParameter4dARB)(GLenum target, GLuint index, GLdouble x,
        GLdouble y, GLdouble z, GLdouble w);
    void (WINAPI* glProgramLocalParameter4dvARB)(GLenum target, GLuint index,
        const GLdouble* params);
    void (WINAPI* glProgramLocalParameter4fARB)(GLenum target, GLuint index, GLfloat x,
        GLfloat y, GLfloat z, GLfloat w);
    void (WINAPI* glProgramLocalParameter4fvARB)(GLenum target, GLuint index,
        const GLfloat* params);
    void (WINAPI* glGetProgramEnvParameterdvARB)(GLenum target, GLuint index,
        GLdouble* params);
    void (WINAPI* glGetProgramEnvParameterfvARB)(GLenum target, GLuint index,
        GLfloat* params);
    void (WINAPI* glGetProgramLocalParameterdvARB)(GLenum target, GLuint index,
        GLdouble* params);
    void (WINAPI* glGetProgramLocalParameterfvARB)(GLenum target, GLuint index,
        GLfloat* params);
    void (WINAPI* glGetProgramivARB)(GLenum target, GLenum pname, GLint* params);
    void (WINAPI* glGetProgramStringARB)(GLenum target, GLenum pname, GLvoid* string);
    void (WINAPI* glGetVertexAttribdvARB)(GLuint index, GLenum pname, GLdouble* params);
    void (WINAPI* glGetVertexAttribfvARB)(GLuint index, GLenum pname, GLfloat* params);
    void (WINAPI* glGetVertexAttribivARB)(GLuint index, GLenum pname, GLint* params);
    void (WINAPI* glGetVertexAttribPointervARB)(GLuint index, GLenum pname,
        GLvoid** pointer);
    unsigned char (WINAPI* glIsProgramARB)(unsigned int);

    // GL_NV_register_combiners
    void (WINAPI* glCombinerParameterfvNV)(unsigned int nPName, float const* pfParams);
    void (WINAPI* glCombinerParameterivNV)(GLenum pname, const GLint* params);
    void (WINAPI* glCombinerParameterfNV)(GLenum pname, GLfloat param);
    void (WINAPI* glCombinerParameteriNV)(unsigned int, int);
    void (WINAPI* glCombinerInputNV)(unsigned int, unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int);
    void (WINAPI* glCombinerOutputNV)(unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int, unsigned char,
        unsigned char, unsigned char);
    void (WINAPI* glFinalCombinerInputNV)(unsigned int, unsigned int, unsigned int,
        unsigned int);
    void (WINAPI* glGetCombinerInputParameterfvNV)(GLenum stage, GLenum portion,
        GLenum variable, GLenum pname, GLfloat* params);
    void (WINAPI* glGetCombinerInputParameterivNV)(GLenum stage, GLenum portion,
        GLenum variable, GLenum pname, GLint* params);
    void (WINAPI* glGetCombinerOutputParameterfvNV)(GLenum stage, GLenum portion,
        GLenum pname, GLfloat* params);
    void (WINAPI* glGetCombinerOutputParameterivNV)(GLenum stage, GLenum portion,
        GLenum pname, GLint* params);
    void (WINAPI* glGetFinalCombinerInputParameterfvNV)(GLenum variable, GLenum pname,
        GLfloat* params);
    void (WINAPI* glGetFinalCombinerInputParameterivNV)(GLenum variable, GLenum pname,
        GLint* params);

    // GL_EXT_fog_coord
    void (WINAPI* glFogCoordPointerEXT)(GLenum type, GLsizei stride, const GLvoid* pointer);
    void (WINAPI* glFogCoordfEXT)(GLfloat coord);

    // GL_EXT_compiled_vertex_array
    void (WINAPI* glLockArraysEXT)(GLint first, GLsizei count);
    void (WINAPI* glUnlockArraysEXT)(void);

    // GL_EXT_secondary_color
    void (WINAPI* glSecondaryColor3fvEXT)(const GLfloat* v);

    // GL_NV_vertex_program
    void (WINAPI* glGenProgramsNV)(int, unsigned int*);
    void (WINAPI* glDeleteProgramsNV)(int, const unsigned int*);
    void (WINAPI* glLoadProgramNV)(unsigned int, unsigned int, int, const unsigned char*);
    void (WINAPI* glBindProgramNV)(unsigned int nTarget, unsigned int nProgram);
    void (WINAPI* glTrackMatrixNV)(unsigned int, unsigned int, unsigned int, unsigned int);
    void (WINAPI* glProgramParameter4fNV)(unsigned int nTarget, unsigned int nIndex,
        float x, float y, float z, float w);
    void (WINAPI* glExecuteProgramNV)(GLenum target, GLuint id, const GLfloat* params);
    void (WINAPI* glGetProgramParameterfvNV)(GLenum target, GLuint index, GLenum pname,
        GLfloat* params);
    void (WINAPI* glVertexAttribPointerNV)(unsigned int, int, unsigned int, int,
        const void*);
    unsigned char (WINAPI* glIsProgramNV)(unsigned int);
    void (WINAPI* glVertexAttrib1fvNV)(GLuint index, const GLfloat* v);
    void (WINAPI* glVertexAttrib2fvNV)(GLuint index, const GLfloat* v);
    void (WINAPI* glVertexAttrib3fvNV)(GLuint index, const GLfloat* v);
    void (WINAPI* glVertexAttrib4fvNV)(GLuint index, const GLfloat* v);

    // GL_NV_vertex_array_range
    void*(WINAPI* wglAllocateMemoryNV)(int, float, float, float);
    void (WINAPI* wglFreeMemoryNV)(void*);
    void (WINAPI* glVertexArrayRangeNV)(GLsizei length, const GLvoid* pointer);

    // GL_NV_fence
    void (WINAPI* glDeleteFencesNV)(GLsizei n, const GLuint* fences);
    void (WINAPI* glGenFencesNV)(GLsizei n, GLuint* fences);
    GLboolean (WINAPI* glIsFenceNV)(GLuint fence);
    GLboolean (WINAPI* glTestFenceNV)(GLuint fence);
    void (WINAPI* glGetFenceivNV)(GLuint fence, GLenum pname, GLint* params);
    void (WINAPI* glFinishFenceNV)(GLuint fence);
    void (WINAPI* glSetFenceNV)(GLuint fence, GLenum condition);

    // GL_ARB_texture_compression
    void (WINAPI* glGetCompressedTexImageARB)(GLenum target, GLint level, GLvoid* img);
    void (WINAPI* glCompressedTexImage2DARB)(unsigned int nTarget, int nLevel,
        unsigned int nInternalFormat, int nWidth, int nHeight, int nBorder, int nImageSize,
        const void* pData);

    // GL_ATI_pn_triangles
    void (WINAPI* glPNTrianglesiATI)(GLenum pname, GLint param);
    void (WINAPI* glPNTrianglesfATI)(GLenum pname, GLfloat param);

    // WGL_ARB_render_texture and pixel buffers
    int (WINAPI* wglChoosePixelFormatARB)(HDC hDC, const int* pnAttributes,
        const float* pfAttributes, unsigned int nMaxFormats, int* pnPixelFormat,
        unsigned int* pnNumFormats);
    HPBUFFERARB (WINAPI* wglCreatePBufferARB)(HDC hDC, int nPixelFormat, int nWidth,
        int nHeight, const int* pnAttributes);
    HDC (WINAPI* wglGetPBufferDCARB)(HPBUFFERARB pBuffer);
    int (WINAPI* wglReleasePBufferDCARB)(HPBUFFERARB, HDC);
    int (WINAPI* wglDestroyPBufferARB)(HPBUFFERARB);
    int (WINAPI* wglGetPixelFormatAttribivARB)(HDC hDC, int nPixelFormat, int nLayerPlane,
        unsigned int nAttributes, const int* pnAttributes, int* pnValues);
    BOOL (WINAPI* wglQueryPBufferARB)(HPBUFFERARB, int, int*);

    // GL_ATI_fragment_shader
    unsigned int (WINAPI* glGenFragmentShadersATI)(unsigned int);
    void (WINAPI* glBindFragmentShaderATI)(unsigned int nShader);
    void (WINAPI* glDeleteFragmentShaderATI)(unsigned int);
    void (WINAPI* glBeginFragmentShaderATI)();
    void (WINAPI* glEndFragmentShaderATI)();
    void (WINAPI* glPassTexCoordATI)(unsigned int, unsigned int, unsigned int);
    void (WINAPI* glSampleMapATI)(unsigned int, unsigned int, unsigned int);
    void (WINAPI* glColorFragmentOp1ATI)(unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int);
    void (WINAPI* glColorFragmentOp2ATI)(unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int,
        unsigned int);
    void (WINAPI* glColorFragmentOp3ATI)(unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int);
    void (WINAPI* glAlphaFragmentOp1ATI)(unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int);
    void (WINAPI* glAlphaFragmentOp2ATI)(unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void (WINAPI* glAlphaFragmentOp3ATI)(unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int,
        unsigned int, unsigned int, unsigned int);
    void (WINAPI* glSetFragmentShaderConstantATI)(unsigned int nConstant,
        const float* pfValue);

    // GL_EXT_vertex_shader
    void (WINAPI* glBeginVertexShaderEXT)(void);
    void (WINAPI* glEndVertexShaderEXT)(void);
    void (WINAPI* glBindVertexShaderEXT)(GLuint id);
    GLuint (WINAPI* glGenVertexShadersEXT)(GLuint range);
    void (WINAPI* glDeleteVertexShadersEXT)(GLuint id);
    void (WINAPI* glShaderOp1EXT)(GLenum op, GLuint res, GLuint arg1);
    void (WINAPI* glShaderOp2EXT)(GLenum op, GLuint res, GLuint arg1, GLuint arg2);
    void (WINAPI* glShaderOp3EXT)(GLenum op, GLuint res, GLuint arg1, GLuint arg2,
        GLuint arg3);
    void (WINAPI* glSwizzleEXT)(GLuint res, GLuint in, GLenum outX, GLenum outY,
        GLenum outZ, GLenum outW);
    void (WINAPI* glWriteMaskEXT)(GLuint res, GLuint in, GLenum outX, GLenum outY,
        GLenum outZ, GLenum outW);
    void (WINAPI* glInsertComponentEXT)(GLuint res, GLuint src, GLuint num);
    void (WINAPI* glExtractComponentEXT)(GLuint res, GLuint src, GLuint num);
    GLuint (WINAPI* glGenSymbolsEXT)(GLenum datatype, GLenum storagetype, GLenum range,
        GLuint components);
    void (WINAPI* glSetInvariantEXT)(GLuint id, GLenum type, const GLvoid* addr);
    void (WINAPI* glSetLocalConstantEXT)(GLuint id, GLenum type, const GLvoid* addr);
    void (WINAPI* glVariantbvEXT)(GLuint id, const GLbyte* addr);
    void (WINAPI* glVariantsvEXT)(GLuint id, const GLshort* addr);
    void (WINAPI* glVariantivEXT)(GLuint id, const GLint* addr);
    void (WINAPI* glVariantfvEXT)(GLuint id, const GLfloat* addr);
    void (WINAPI* glVariantdvEXT)(GLuint id, const GLdouble* addr);
    void (WINAPI* glVariantubEXT)(GLuint id, const GLubyte* addr);
    void (WINAPI* glVariantusEXT)(GLuint id, const GLushort* addr);
    void (WINAPI* glVariantuiEXT)(GLuint id, const GLuint* addr);
    void (WINAPI* glVariantPointerEXT)(GLuint id, GLenum type, GLuint stride,
        const GLvoid* addr);
    void (WINAPI* glEnableVariantClientStateEXT)(GLuint id);
    void (WINAPI* glDisableVariantClientStateEXT)(GLuint id);
    GLuint (WINAPI* glBindLightParameterEXT)(GLenum light, GLenum value);
    GLuint (WINAPI* glBindMaterialParameterEXT)(GLenum face, GLenum value);
    GLuint (WINAPI* glBindTexGenParameterEXT)(GLenum unit, GLenum coord, GLenum value);
    GLuint (WINAPI* glBindTextureUnitParameterEXT)(GLenum unit, GLenum value);
    GLuint (WINAPI* glBindParameterEXT)(GLenum value);
    GLboolean (WINAPI* glIsVariantEnabledEXT)(GLuint id, GLenum cap);
    void (WINAPI* glGetVariantBooleanvEXT)(GLuint id, GLenum value, GLboolean* data);
    void (WINAPI* glGetVariantIntegervEXT)(GLuint id, GLenum value, GLint* data);
    void (WINAPI* glGetVariantFloatvEXT)(GLuint id, GLenum value, GLfloat* data);
    void (WINAPI* glGetVariantPointervEXT)(GLuint id, GLenum value, GLvoid** data);
    void (WINAPI* glGetInvariantBooleanvEXT)(GLuint id, GLenum value, GLboolean* data);
    void (WINAPI* glGetInvariantIntegervEXT)(GLuint id, GLenum value, GLint* data);
    void (WINAPI* glGetInvariantFloatvEXT)(GLuint id, GLenum value, GLfloat* data);
    void (WINAPI* glGetLocalConstantBooleanvEXT)(GLuint id, GLenum value, GLboolean* data);
    void (WINAPI* glGetLocalConstantIntegervEXT)(GLuint id, GLenum value, GLint* data);
    void (WINAPI* glGetLocalConstantFloatvEXT)(GLuint id, GLenum value, GLfloat* data);
}

int hasRequiredBumpMapExts = 0;

int existingextensions = 0;
unsigned int lookup = 0;
int lookupsize = 0;

unsigned int EXT_BGRA_BIT = (1u << 0);
unsigned int ARB_MULTITEXTURE_BIT = (1u << 1);
unsigned int EXT_TEXTURE_ENV_COMBINE_BIT = (1u << 2);
unsigned int NV_REGISTER_COMBINERS_BIT = (1u << 3);
unsigned int EXT_TEXTURE_CUBE_MAP_BIT = (1u << 4);
unsigned int EXT_FOG_COORD_BIT = (1u << 5);
unsigned int EXT_SECONDARY_COLOR_BIT = (1u << 6);
unsigned int NV_VERTEX_PROGRAMS_BIT = (1u << 7);
unsigned int EXT_TEXTURE_FILTER_ANISOTROPIC_BIT = (1u << 8);
unsigned int EXT_IMAGING_SUBSET = (1u << 9);
unsigned int NV_PIXEL_SHADERS_BIT = (1u << 10);
unsigned int NV_VERTEX_ARRAY_RANGE_BIT = (1u << 11);
unsigned int NV_VERTEX_ARRAY_RANGE2_BIT = (1u << 12);
unsigned int NV_FENCE_BIT = (1u << 13);
unsigned int ARB_TEXTURE_COMPRESSION_BIT = (1u << 14);
unsigned int EXT_TEXTURE_COMPRESSION_S3TC_BIT = (1u << 15);
unsigned int ATIX_PN_TRIANGLES_BIT = (1u << 16);
unsigned int EXT_COMPILED_VERTEX_ARRAY_BIT = (1u << 17);
unsigned int WGL_ARB_RENDER_TO_TEXTURE_BIT = (1u << 18);
unsigned int EXT_SGIS_MIPMAP_BIT = (1u << 19);
unsigned int ATI_FRAGMENT_SHADER_BIT = (1u << 20);
unsigned int GL_ARB_VERTEX_PROGRAM_BIT = (1u << 21);

// PC 0x0061D270
int AurATIFragmentShaderAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        returnval = (ATI_FRAGMENT_SHADER_BIT & existingextensions) ==
                    ATI_FRAGMENT_SHADER_BIT;
    }

    return returnval;
}

// PC 0x0061D350
int AurBumpMapAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        unsigned int nBits = EXT_BGRA_BIT | ARB_MULTITEXTURE_BIT |
                             NV_REGISTER_COMBINERS_BIT | EXT_TEXTURE_CUBE_MAP_BIT |
                             NV_VERTEX_PROGRAMS_BIT;

        returnval = (nBits & existingextensions) == nBits;

        if (returnval == 0)
        {
            if (AurVertexProgramsARBAvailable())
            {
                returnval = 1;
            }
            else if (AurATIFragmentShaderAvailable())
            {
                returnval = 0;
            }
            else
            {
                returnval = 0;
            }
        }
    }

    return returnval;
}

// PC 0x0061D3D0
int AurOnePassEnvMapAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        returnval = AurMultiTextureAvailable() & AurPixelShadersAvailable();
    }

    return returnval;
}

int AurMultiTextureAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        returnval = (ARB_MULTITEXTURE_BIT & existingextensions) ==
                    ARB_MULTITEXTURE_BIT;
    }

    return returnval;
}

int AurVertexProgramsNVAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        unsigned int nBits = NV_VERTEX_PROGRAMS_BIT;
        returnval = (nBits & existingextensions) == nBits;
    }

    return returnval;
}

int AurVertexProgramsARBAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        unsigned int nBits = GL_ARB_VERTEX_PROGRAM_BIT;
        returnval = (nBits & existingextensions) == nBits;
    }

    return returnval;
}

// PC 0x0061D2A0
int AurVertexProgramsAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        returnval = AurVertexProgramsARBAvailable() | AurVertexProgramsNVAvailable();
    }

    return returnval;
}

// PC 0x0061D300
int AurCubeMapAvailable()
{
    static int returnval = -1;

    if (returnval == -1)
    {
        unsigned int nBits = EXT_TEXTURE_CUBE_MAP_BIT | ARB_MULTITEXTURE_BIT;

        returnval = (nBits & existingextensions) == nBits;
    }

    return returnval;
}

bool CheckExtension(char* sExtension, unsigned char const* sExtensions)
{
    unsigned char const* pExtension = sExtensions;
    unsigned int nExtensionLength = strlen(sExtension);
    unsigned char const* pEnd = sExtensions + strlen((char const*)sExtensions);

    while (pExtension < pEnd)
    {
        int nTokenLength = strcspn((char const*)pExtension, " ");

        if (nExtensionLength == nTokenLength &&
            strncmp(sExtension, (char const*)pExtension, nTokenLength) == 0)
        {
            return true;
        }

        pExtension += nTokenLength + 1;
    }

    return false;
}

// PC 0x0061D330
int AurGetAvailableStencilBits()
{
    static int stencilbits = -1;

    if (stencilbits == -1)
    {
        D3DRender::GetStencilBits(&stencilbits);
    }

    return stencilbits;
}
