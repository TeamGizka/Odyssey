# clientcore: a project folder of the original build. The files are listed in the order of their objects in the executable;
# a file that has not been written yet is skipped. A file marked "inferred" has its name or folder from the
# engine build of the toolset, from its namespace or from its neighbours, not from a path that a build keeps.
da_library(clientcore
  cexoapp.cpp
  coptions.cpp
  AddInsManager.cpp
  cmodule.cpp    # inferred
  DragonAgeGUISystem.cpp
  LodManager.cpp
  GUIScenes/GUILogin.cpp
  LocaleUtil.cpp
  CPlayerCreatureStats.cpp
  cparty.cpp
  FloatyManager.cpp
  GameModeController.cpp
  PlayerGameData.cpp
  caimaster.cpp
  saimaster.cpp    # inferred
  svmachinecommands.cpp
  carea.cpp
  GameModeDialog.cpp
  TutorialControl.cpp    # inferred
  cobject.cpp
  sscriptevent.cpp    # inferred
  ccreature.cpp
  cgamecamera.cpp
  GameModeLoading.cpp
  LookatController.cpp
  cvirtualmachinecommands.cpp
  Journal.cpp
  sarealist.cpp
  cambientdialogmanager.cpp
  svartable.cpp
  ccreaturestats.cpp
  CObjectAI.cpp
  CAreaPathfind.cpp
  Inventory.cpp
  saicommand.cpp
  appearance.cpp
  cplaceable.cpp
  citem.cpp
  splotmanager.cpp
  CPartyFollowing.cpp
  ItemLocation.cpp
  cdrivecontroller.cpp    # inferred
  Floaty.cpp
  CreaturePropertiesList.cpp
  Equipment.cpp
  CreatureProperty.cpp    # inferred
  cvisualeffectsmanager.cpp
  SEffectHandler.cpp
  PartyTactics.cpp    # inferred
  include/GUIPaperdoll.cpp
  NodeAttachSystem.cpp
  CombatController.cpp    # inferred
  MinimapMask.cpp    # inferred
  InteractionRing.cpp
  ccutscene.cpp
  careaofeffectobject.cpp
  CProjectile.cpp
  cvisualeffect.cpp
  CConversation.cpp
  ConversationCutscene.cpp
  cportrait.cpp
  SlotItemLocation.cpp
  PartLookatController.cpp
  # not located in the executable yet
  ResGraph.cpp    # inferred
  ctimegraph.cpp    # inferred
  CConsoleFunctions.cpp    # inferred
  PoseOverlay.cpp    # inferred
  GameModeCutscene.cpp    # inferred
  InputMapper.cpp    # inferred
  ItemIterator.cpp)    # inferred

# Headers of this folder that the builds name:
#   include/cobject.h, include/CreaturePropertiesList.h, include/Inventory.h, include/ObjectIDLookupPolicies.h
