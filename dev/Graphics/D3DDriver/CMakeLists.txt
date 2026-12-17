# D3DDriver: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(D3DDriver
  D3DGraphicsDriverManager.cpp
  D3DGraphicsDriver.cpp
  D3DGraphicsCapabilities.cpp
  D3DStateManager.cpp
  D3DRenderStream.cpp
  D3DPixelShader.cpp
  D3DRenderFX.cpp
  D3DVertexShader.cpp
  D3DTexture.cpp
  D3DRenderTarget.cpp
  D3DUmbraRenderer.cpp
  D3DSwapChain.cpp
  # not located in the executable yet
  D3DShaderParamInfo.cpp)

# Headers of this folder that the builds name:
#   D3DShaderParamInfo.h
