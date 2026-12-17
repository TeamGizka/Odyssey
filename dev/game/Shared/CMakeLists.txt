# Shared: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(Shared
  animationgroups.cpp    # inferred
  IAreaLayout.cpp    # inferred
  PathStructure.cpp    # inferred
  RoomNavInfo.cpp    # inferred
  MapAbstractionLayer.cpp    # inferred
  MapAbstractionBuilder.cpp    # inferred
  gameobjectarray.cpp    # inferred
  animbase.cpp    # inferred
  pathfind.cpp    # inferred
  MovementController.cpp    # inferred
  ILodRecyler.cpp    # inferred
  EffectList.cpp    # inferred
  GobAnimator.cpp    # inferred
  animbasewield.cpp    # inferred
  animbasevfx.cpp    # inferred
  LodModelContainer.cpp    # inferred
  BlendCurveList.cpp    # inferred
  MovementAnimController.cpp    # inferred
  StreamingLodModel.cpp    # inferred
  # not located in the executable yet
  ExporterCore.cpp    # inferred
  ChunkManager.cpp    # inferred
  item.cpp)    # inferred

# No build keeps the name of this folder: "Shared" is inferred.
