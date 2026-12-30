# Shared: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(Shared
  Synchronization/SingleThreadManager.cpp    # inferred
  BaseClasses/ECString.cpp
  ResMan/Resource.cpp
  Logging.cpp
  Utilities.cpp
  Synchronization/SingleLock.cpp
  Messages/Observable.cpp
  ResMan/ResourceManager.cpp
  BaseClasses/FileAccess.cpp
  BaseClasses/FileNameAliasing.cpp
  Synchronization/SynchSafePointerListManager.cpp
  Synchronization/CriticalSection.cpp
  Math/Vector.cpp
  ResMan/RIMSource.cpp
  ResMan/DirectorySource.cpp
  ResMan/ErfSource.cpp
  TlkString.cpp
  Messages/Message.cpp
  BaseClasses/ECStringStream.cpp    # inferred
  Math/MatrixSquare.cpp
  GFFReader.cpp
  WorldDatabase/ResourceProxy.cpp
  WorldDatabase/WorldDatabase.cpp
  Synchronization/TaskGroup.cpp
  MutableGFF.cpp
  twodimarrays.cpp
  ResMan/IniFile.cpp
  BaseClasses/JPGFileAccess.cpp
  Synchronization/Event.cpp
  Synchronization/Semaphore.cpp
  ResMan/ResourceSource.cpp
  BaseClasses/ECIndexedString.cpp    # inferred
  ResMan/FileAccessThread.cpp
  M2DA.cpp
  G2DA.cpp
  Math/MigratedMath3d.cpp    # inferred
  BaseRenderComponent.cpp
  ResMan/ResName.cpp
  GFFWriter.cpp
  CSoundEngineHelper.cpp
  rules.cpp    # inferred
  Script/scriptvmcore.cpp
  Script/scriptvmdebug.cpp
  resgff.cpp
  Math/NormalLUT.cpp
  # not located in the executable yet
  IChunkPolicy.cpp
  IGraphicsInterface.cpp    # inferred
  Synchronization/ThreadManager.cpp
  WorldDatabase/WorldDatabaseStatic.cpp
  Messages/MessageDispatcher.cpp
  WorldDatabase/WDObject.cpp    # inferred
  OverridePureVirtualFunctionHandler.cpp
  Script/scriptcompidentspec.cpp    # inferred
  Script/scriptcomplexical.cpp)    # inferred

# Headers of this folder that the builds name:
#   BaseClasses/ECAlignedDynArray.h, BaseClasses/ECArray.h, BaseClasses/ECClassFactory.h, BaseClasses/ECDynArray.h, BaseClasses/ECHashMap.h, BaseClasses/ECIndexedString.h
#   BaseClasses/ECLinkedList.h, BaseClasses/ECMap.h, BaseClasses/ECSortedList.h, Math/Vector.h, Messages/MessageDispatcher.h, Synchronization/TaskGroup.h
