# Material: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(Material
  MaterialObjectInstance.cpp
  MaterialSemantic.cpp
  MaterialObjectManager.cpp
  MaterialManager.cpp
  MaterialParamAutoUpdater.cpp
  MaterialState.cpp
  MaterialStateManager.cpp
  MaterialPixelShader.cpp
  MaterialVertexShader.cpp
  MaterialShaderManager.cpp
  MaterialObject.cpp
  Material.cpp
  MaterialPass.cpp
  MaterialSharedString.cpp
  MaterialTechnique.cpp
  MaterialLogicBlock.cpp
  MaterialObjectBuilderXML2.cpp
  MaterialBuilderXML2.cpp
  MaterialStateBuilderXML2.cpp
  MaterialArtParameter.cpp
  MaterialParam.cpp)

# Headers of this folder that the builds name:
#   MaterialPass.h
