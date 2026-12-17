# GraphicsStructures: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(GraphicsStructures
  SpeedTree.cpp
  SceneInstance.cpp
  Texture.cpp
  Font.cpp    # inferred
  ObjectNodeLight.cpp
  ObjectNodeEmitterGroup.cpp    # inferred
  ObjectNodeEmitter.cpp
  Object.cpp
  ObjectNodeEmitterSprite.cpp
  PhysicsSpriteParticle.cpp
  TextureInternal.cpp
  Mesh.cpp
  Builders/PrimitiveBuilder.cpp
  ObjectNodeMesh.cpp
  GraphicsFont.cpp
  Builders/FontBuilderXML2.cpp
  ObjectNode.cpp
  ObjectNodeLightBlueprint.cpp
  ObjectNodeEmitterBlueprint.cpp
  VertexPool.cpp
  CrustMap.cpp
  ObjectNodeCloth.cpp
  ObjectBlueprint.cpp
  Dependency.cpp
  ObjectNodeBlueprint.cpp
  GraphicsStructuresManager.cpp
  ObjectNodeCrust.cpp
  ObjectNodeMeshBlueprint.cpp
  MeshChunk.cpp
  Builders/MeshBuilderGFF.cpp
  Builders/MeshBuilderXML2.cpp
  ObjectNodeEmitterMesh.cpp
  ObjectNodeEmitterSpriteLinked.cpp
  Builders/StreamDataBuilderXML.cpp
  Builders/MorphBuilderXML.cpp
  Builders/CollisionObjectBuilderGFF.cpp
  Builders/ObjectBlueprintBuilderGFF.cpp
  Builders/MMH_XMLBuilder.cpp
  Builders/PHYToXMLBuilder.cpp
  Builders/PHYToBlueprintBuilder.cpp
  ObjectNodeUsePointBlueprint.cpp
  ObjectNodeBoneBlueprint.cpp    # inferred
  ObjectNodeEmitterTargetBlueprint.cpp
  ObjectNodeWeapontrail.cpp
  ObjectNodeTerrain.cpp
  ObjectNodeCrustBlueprint.cpp
  ObjectNodeEmitterGroupBlueprint.cpp
  ObjectNodeClothBlueprint.cpp
  Builders/ProcessorCommon.cpp
  # not located in the executable yet
  SceneLightDebugHelper.cpp    # inferred
  ObjectNodeEmitterTarget.cpp)

# Headers of this folder that the builds name:
#   Builders/ProcessorCommon.h, Object.h, ObjectNodeEmitter.h
