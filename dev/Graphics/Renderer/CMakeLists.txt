# Renderer: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset or from its neighbours, not from a path that a build keeps.
da_library(Renderer
  ShadowManager.cpp
  FrameBufferManager.cpp
  GraphicsSettings.cpp
  Renderer.cpp
  EclipseUmbraCommander.cpp
  FrameBufferEffect.cpp
  LightManagerDefault.cpp
  EclipseUmbraScene.cpp
  EclipseUmbraServices.cpp    # inferred
  FrameBufferEffectBuilder.cpp
  LightContainer.cpp
  SubmissionQueueProgram.cpp
  SubmissionSet.cpp
  SubmissionQueueProgramBuilderXML2.cpp
  ThreadedGraphicsDriver.cpp
  Culler.cpp
  PerspectiveCamera.cpp
  # not located in the executable yet
  OrthogonalCamera.cpp    # inferred
  MoviePlayer.cpp    # inferred
  EmitterManager.cpp)    # inferred

# Headers of this folder that the builds name:
#   RenderCommandList.inl
