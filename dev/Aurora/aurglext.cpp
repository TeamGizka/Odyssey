#include "aurglext.h"
#include "../Math3D/math3d.h"

class D3DRender
{
public:
    static void GetStencilBits(int* pnBits);
};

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
