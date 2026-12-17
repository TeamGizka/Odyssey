#ifndef AURGLEXT_H
#define AURGLEXT_H

// Device capability bits, filled in when the renderer starts.
extern int existingextensions;

extern unsigned int EXT_BGRA_BIT;
extern unsigned int ARB_MULTITEXTURE_BIT;
extern unsigned int EXT_TEXTURE_ENV_COMBINE_BIT;
extern unsigned int NV_REGISTER_COMBINERS_BIT;
extern unsigned int EXT_TEXTURE_CUBE_MAP_BIT;
extern unsigned int EXT_FOG_COORD_BIT;
extern unsigned int EXT_SECONDARY_COLOR_BIT;
extern unsigned int NV_VERTEX_PROGRAMS_BIT;
extern unsigned int EXT_TEXTURE_FILTER_ANISOTROPIC_BIT;
extern unsigned int EXT_IMAGING_SUBSET;
extern unsigned int NV_PIXEL_SHADERS_BIT;
extern unsigned int NV_VERTEX_ARRAY_RANGE_BIT;
extern unsigned int NV_VERTEX_ARRAY_RANGE2_BIT;
extern unsigned int NV_FENCE_BIT;
extern unsigned int ARB_TEXTURE_COMPRESSION_BIT;
extern unsigned int EXT_TEXTURE_COMPRESSION_S3TC_BIT;
extern unsigned int ATIX_PN_TRIANGLES_BIT;
extern unsigned int EXT_COMPILED_VERTEX_ARRAY_BIT;
extern unsigned int WGL_ARB_RENDER_TO_TEXTURE_BIT;
extern unsigned int EXT_SGIS_MIPMAP_BIT;
extern unsigned int ATI_FRAGMENT_SHADER_BIT;
extern unsigned int GL_ARB_VERTEX_PROGRAM_BIT;

int AurATIFragmentShaderAvailable();
int AurMultiTextureAvailable();
int AurVertexProgramsNVAvailable();
int AurVertexProgramsARBAvailable();
int AurVertexProgramsAvailable();
int AurCubeMapAvailable();
int AurGetAvailableStencilBits();
int AurBumpMapAvailable();
int AurOnePassEnvMapAvailable();
int AurPixelShadersAvailable();

#endif
