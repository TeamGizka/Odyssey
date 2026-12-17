# The game tree. Each folder below is one project of the original build, in the order of its first object in the
# executable; a project is built as soon as it holds a source file. include/ holds the headers the projects share.
# A source file outside these folders is built into the library "unplaced" until its project is known.
set(DA_PROJECTS
  Shared
  Main
  Graphics/Renderer
  OnlineFeatures
  Graphics/Material
  GUI
  Graphics/GraphicsStructures
  Audio/SoundEngine
  SmartData
  game/Shared
  game/clientcore
  Graphics/Animation
  Physics
  Graphics/Console
  Graphics/TextureManager
  FacialAnimation
  XMLParser2
  Graphics/D3DDriver
  Input
  MemoryMan
)
foreach(project ${DA_PROJECTS})
  add_subdirectory(${project})
endforeach()
da_unplaced_sources()

# Headers of include/ that the builds name:
#   animbase.h, animbasewield.h, ECRecycler.inl, GFFReader.h, GFFReader.inl, GFFWriter.h
#   GFFWriter.inl, IAreaLayout.h, IGraphicsInterface.h, m2da.h, Message.h, MovementAnimController.h
#   MutableGFF.h, SafePointer.h, SafePointerList.h, SynchSafePointer.inl, SynchSafePointerList.inl
