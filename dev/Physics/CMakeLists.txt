# Physics: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset or from its neighbours, not from a path that a build keeps.
da_library(Physics
  PhysicsManager.cpp
  PhysicsParticleActor.cpp
  PhysicsActor.cpp
  PhysicsScene.cpp
  MemoryStream.cpp
  PhysicsWorld.cpp
  PhysicsController.cpp
  PhysicsObject.cpp
  MemoryReadStream.cpp
  # not located in the executable yet
  PhysicsConversion.cpp    # inferred
  PhysicsCloth.cpp
  JointPrototype.cpp)    # inferred

# Headers of this folder that the builds name:
#   ErrorStream.inl, MemoryReadStream.h, MemoryWriteStream.h
