#ifndef SVMACHINECOMMANDS_H
#define SVMACHINECOMMANDS_H

#include "../Shared/Math/Vector.h"
#include "../Shared/Script/scriptvm.h"
#include "../Shared/TlkString.h"

#define PI 3.14159f

#define VM_SUCCESS 0

enum
{
    VMCOMMAND_GETAREA = 223,
    VMCOMMAND_SETATTACKDURATION = 353,
    VMCOMMAND_SETAIMLOOPDURATION = 394,
    VMCOMMAND_GETATTACKTARGET = 522,
    VMCOMMAND_SETCREATURESGLOBALMAXTIMEBEFOREDECAY = 702
};

#define ENGINE_STRUCTURE_EVENT 0
#define ENGINE_STRUCTURE_LOCATION 1
#define ENGINE_STRUCTURE_COMMAND 2
#define ENGINE_STRUCTURE_EFFECT 3
#define ENGINE_STRUCTURE_ITEMPROPERTY 4
#define ENGINE_STRUCTURE_PLAYER 5

#define PLATFORM_UNKNOWN 0
#define PLATFORM_PC 1
#define PLATFORM_XBOX360 2
#define PLATFORM_PS3 4

class CVirtualMachineCommands : public CVirtualMachineCmdImplementer
{
public:
    typedef int (CVirtualMachineCommands::*CommandFunction)(int, int);

    virtual ~CVirtualMachineCommands();
    virtual void InitializeCommands();
    virtual int ExecuteCommand(int nCommandId, int nParameters);
    virtual void RunScriptCallback(ECBase::ECString* psScript);
    virtual void ReportError(ECBase::ECString& sError, int nError);
    virtual void* CreateGameDefinedStructure(int nType);
    virtual void DestroyGameDefinedStructure(int nType, void* pStructure);
    virtual int GetEqualGameDefinedStructure(int nType, void* pFirst, void* pSecond);
    virtual void* CopyGameDefinedStructure(int nType, void* pStructure);
    virtual BOOL SaveGameDefinedStructure(int nType, void* pStructure, void* pRes, void* pStruct);
    virtual BOOL LoadGameDefinedStructure(int nType, void** ppStructure, void* pRes, void* pStruct);
    virtual ECBase::ECString GetGameDefinedStructureName(int nType);
    virtual ECBase::ECString GetDebuggerLabelName(int nLabel);
    virtual void GetEngineStructureWatchView(int nType, void* pStructure, int* pnEntries, ECBase::ECString** ppNames,
                                             ECBase::ECString** ppValues);
    virtual void GetObjectWatchView(unsigned long oidObject, int* pnEntries, ECBase::ECString** ppNames,
                                    ECBase::ECString** ppValues);
    virtual int DebugGUIStart();
    virtual void DebugGUIStop();
    virtual void DebugGUISendMessageTo(char* pMessage, int nSize);
    virtual int DebugGUIGetMessageFrom(char** ppMessage, int* pnSize);
    virtual void DebugGUIUpdate();

    int ExecuteCommandPrintInteger(int nCommandId, int nParameters);
    int ExecuteCommandPrintString(int nCommandId, int nParameters);
    int ExecuteCommandPrintObject(int nCommandId, int nParameters);
    int ExecuteCommandPrintVector(int nCommandId, int nParameters);
    int ExecuteCommandPrintToLogAndFlush(int nCommandId, int nParameters);
    int ExecuteCommandGetLowResTimer(int nCommandId, int nParameters);
    int ExecuteCommandRandom(int nCommandId, int nParameters);
    int ExecuteCommandAbs(int nCommandId, int nParameters);
    int ExecuteCommandFabs(int nCommandId, int nParameters);
    int ExecuteCommandCos(int nCommandId, int nParameters);
    int ExecuteCommandSin(int nCommandId, int nParameters);
    int ExecuteCommandTan(int nCommandId, int nParameters);
    int ExecuteCommandAcos(int nCommandId, int nParameters);
    int ExecuteCommandAsin(int nCommandId, int nParameters);
    int ExecuteCommandAtan(int nCommandId, int nParameters);
    int ExecuteCommandLog(int nCommandId, int nParameters);
    int ExecuteCommandPow(int nCommandId, int nParameters);
    int ExecuteCommandSqrt(int nCommandId, int nParameters);
    int ExecuteCommandIsVectorEmpty(int nCommandId, int nParameters);
    int ExecuteCommandVector(int nCommandId, int nParameters);
    int ExecuteCommandGetVectorMagnitude(int nCommandId, int nParameters);
    int ExecuteCommandGetVectorNormalize(int nCommandId, int nParameters);
    int ExecuteCommandAngleToVector(int nCommandId, int nParameters);
    int ExecuteCommandVectorToAngle(int nCommandId, int nParameters);
    int ExecuteCommandIntToFloat(int nCommandId, int nParameters);
    int ExecuteCommandFloatToInt(int nCommandId, int nParameters);
    int ExecuteCommandFeetToMeters(int nCommandId, int nParameters);
    int ExecuteCommandYardsToMeters(int nCommandId, int nParameters);
    int ExecuteCommandIntToString(int nCommandId, int nParameters);
    int ExecuteCommandHexStringToInt(int nCommandId, int nParameters);
    int ExecuteCommandStringToFloat(int nCommandId, int nParameters);
    int ExecuteCommandObjectToString(int nCommandId, int nParameters);
    int ExecuteCommandVectorToString(int nCommandId, int nParameters);
    int ExecuteCommandStringToVector(int nCommandId, int nParameters);
    int ExecuteCommandIntToHexString(int nCommandId, int nParameters);
    int ExecuteCommandIntToChar(int nCommandId, int nParameters);
    int ExecuteCommandStringUpperCase(int nCommandId, int nParameters);
    int ExecuteCommandStringLowerCase(int nCommandId, int nParameters);
    int ExecuteCommandStringRight(int nCommandId, int nParameters);
    int ExecuteCommandStringLeft(int nCommandId, int nParameters);
    int ExecuteCommandInsertString(int nCommandId, int nParameters);
    int ExecuteCommandSubString(int nCommandId, int nParameters);
    int ExecuteCommandFindSubString(int nCommandId, int nParameters);
    int ExecuteCommandGetStringByStringId(int nCommandId, int nParameters);
    int ExecuteCommandPlayCutscene(int nCommandId, int nParameters);
    int ExecuteCommandGetParty(int nCommandId, int nParameters);
    int ExecuteCommandShowTutorial(int nCommandId, int nParameters);
    int ExecuteCommandGetPlatform(int nCommandId, int nParameters);
    int ExecuteCommandGetDebugHelpersEnabled(int nCommandId, int nParameters);
    int ExecuteCommandGetGameDifficulty(int nCommandId, int nParameters);
    int ExecuteCommandGetGraphicsDetailLevel(int nCommandId, int nParameters);
    int ExecuteCommandGetCurrentScriptName(int nCommandId, int nParameters);
    int ExecuteCommandGetEventInteger(int nCommandId, int nParameters);
    int ExecuteCommandSetEventInteger(int nCommandId, int nParameters);
    int ExecuteCommandGetEventFloat(int nCommandId, int nParameters);
    int ExecuteCommandSetEventFloat(int nCommandId, int nParameters);
    int ExecuteCommandGetEventObject(int nCommandId, int nParameters);
    int ExecuteCommandSetEventObject(int nCommandId, int nParameters);
    int ExecuteCommandIsEventValid(int nCommandId, int nParameters);
    int ExecuteCommandGetEventCreator(int nCommandId, int nParameters);
    int ExecuteCommandSetEventCreator(int nCommandId, int nParameters);
    int ExecuteCommandGetEventType(int nCommandId, int nParameters);
    int ExecuteCommandSetEventType(int nCommandId, int nParameters);
    int ExecuteCommandGetAreaFromLocation(int nCommandId, int nParameters);
    int ExecuteCommandSetLocationArea(int nCommandId, int nParameters);
    int ExecuteCommandGetAutoPauseCombatStatus(int nCommandId, int nParameters);
    int ExecuteCommandGetPCSpeaker(int nCommandId, int nParameters);
    int ExecuteCommandGetShowSpecialMoveFloaties(int nCommandId, int nParameters);
    int ExecuteCommandGetGamePlotAssist(int nCommandId, int nParameters);
    int ExecuteCommandIsHero(int nCommandId, int nParameters);
    int ExecuteCommandIsHumanoid(int nCommandId, int nParameters);
    int ExecuteCommandGetEventTarget(int nCommandId, int nParameters);
    int ExecuteCommandIsPlot(int nCommandId, int nParameters);
    int ExecuteCommandIsDead(int nCommandId, int nParameters);
    int ExecuteCommandIsControlled(int nCommandId, int nParameters);
    int ExecuteCommandGetFollowerApproval(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableAutoRemoveKey(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableKeyRequired(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceablePickLockLevel(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableTreasureRank(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableTreasureCategory(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableAction(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableBaseType(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableState(int nCommandId, int nParameters);
    int ExecuteCommandGetPackage(int nCommandId, int nParameters);
    int ExecuteCommandGetPackageAI(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureBodyBag(int nCommandId, int nParameters);
    int ExecuteCommandSetFollowPartyLeader(int nCommandId, int nParameters);
    int ExecuteCommandGetFollowPartyLeader(int nCommandId, int nParameters);
    int ExecuteCommandIsFollowerLocked(int nCommandId, int nParameters);
    int ExecuteCommandGetFollowerSubState(int nCommandId, int nParameters);
    int ExecuteCommandGetFollowerState(int nCommandId, int nParameters);
    int ExecuteCommandSetFollowerSubState(int nCommandId, int nParameters);
    int ExecuteCommandIsFollower(int nCommandId, int nParameters);
    int ExecuteCommandAddNonPartyFollower(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureRacialType(int nCommandId, int nParameters);
    int ExecuteCommandGetObjectType(int nCommandId, int nParameters);
    int ExecuteCommandSetPlot(int nCommandId, int nParameters);
    int ExecuteCommandSetPlotGiver(int nCommandId, int nParameters);
    int ExecuteCommandIsMoving(int nCommandId, int nParameters);
    int ExecuteCommandGetConversationEntryParameter(int nCommandId, int nParameters);
    int ExecuteCommandDebugSpawnScriptDebugger(int nCommandId, int nParameters);
    int ExecuteCommandDialogIsAmbient(int nCommandId, int nParameters);
    int ExecuteCommandGetPartyPickerGUIStatus(int nCommandId, int nParameters);
    int ExecuteCommandGetMaxLevel(int nCommandId, int nParameters);
    int ExecuteCommandGetAutoLevelFollowers(int nCommandId, int nParameters);
    int ExecuteCommandGetHero(int nCommandId, int nParameters);
    int ExecuteCommandGetModule(int nCommandId, int nParameters);
    int ExecuteCommandGetMainControlled(int nCommandId, int nParameters);
    int ExecuteCommandClearPerceptionList(int nCommandId, int nParameters);
    int ExecuteCommandGetPartyLeader(int nCommandId, int nParameters);
    int ExecuteCommandResetReaction(int nCommandId, int nParameters);
    int ExecuteCommandEndHeartbeat(int nCommandId, int nParameters);
    int ExecuteCommandSetPartyPickerGUIStatus(int nCommandId, int nParameters);
    int ExecuteCommandRemoveNonPartyFollower(int nCommandId, int nParameters);
    int ExecuteCommandSetPartyLeader(int nCommandId, int nParameters);
    int ExecuteCommandDEBUG_SetCursorPosition(int nCommandId, int nParameters);
    int ExecuteCommandGetItemHeraldry(int nCommandId, int nParameters);
    int ExecuteCommandGetGroupId(int nCommandId, int nParameters);
    int ExecuteCommandGetAILevel(int nCommandId, int nParameters);
    int ExecuteCommandSetRoamRadius(int nCommandId, int nParameters);
    int ExecuteCommandRestorePartyInventory(int nCommandId, int nParameters);
    int ExecuteCommandStorePartyInventory(int nCommandId, int nParameters);
    int ExecuteCommandSetCommandResult(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureTreasureCategory(int nCommandId, int nParameters);
    int ExecuteCommandIsDestroyable(int nCommandId, int nParameters);
    int ExecuteCommandGetMapPinState(int nCommandId, int nParameters);
    int ExecuteCommandSwitchWeaponSet(int nCommandId, int nParameters);
    int ExecuteCommandSetDestroyable(int nCommandId, int nParameters);
    int ExecuteCommandSetControllable(int nCommandId, int nParameters);
    int ExecuteCommandSetGroupId(int nCommandId, int nParameters);
    int ExecuteCommandDestroyObject(int nCommandId, int nParameters);
    int ExecuteCommandSetMaxHealth(int nCommandId, int nParameters);
    int ExecuteCommandSetPlaceableHealth(int nCommandId, int nParameters);
    int ExecuteCommandSetObjectAlwaysVisible(int nCommandId, int nParameters);
    int ExecuteCommandSetCombatState(int nCommandId, int nParameters);
    int ExecuteCommandDeprecated_GetMaxHealth(int nCommandId, int nParameters);
    int ExecuteCommandGetHealth(int nCommandId, int nParameters);
    int ExecuteCommandGetItemValue(int nCommandId, int nParameters);
    int ExecuteCommandIsItemIndestructible(int nCommandId, int nParameters);
    int ExecuteCommandIsItemIrremovable(int nCommandId, int nParameters);
    int ExecuteCommandGetNameStrref(int nCommandId, int nParameters);
    int ExecuteCommandGetCombatantType(int nCommandId, int nParameters);
    int ExecuteCommandIsImmortal(int nCommandId, int nParameters);
    int ExecuteCommandGetBaseItemType(int nCommandId, int nParameters);
    int ExecuteCommandGetTeamId(int nCommandId, int nParameters);
    int ExecuteCommandGetCombatState(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureRank(int nCommandId, int nParameters);
    int ExecuteCommandGetItemMaterialProgression(int nCommandId, int nParameters);
    int ExecuteCommandGetItemMaterialType(int nCommandId, int nParameters);
    int ExecuteCommandGetCanLevelUp(int nCommandId, int nParameters);
    int ExecuteCommandGetPartySize(int nCommandId, int nParameters);
    int ExecuteCommandSetFollowerApprovalEnabled(int nCommandId, int nParameters);
    int ExecuteCommandSetReactionOverride(int nCommandId, int nParameters);
    int ExecuteCommandGetM2DAColumns(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureGender(int nCommandId, int nParameters);
    int ExecuteCommandSetCanChangeEquipment(int nCommandId, int nParameters);
    int ExecuteCommandGetStoreMaxBuyPrice(int nCommandId, int nParameters);
    int ExecuteCommandGetStoreMoney(int nCommandId, int nParameters);
    int ExecuteCommandGetStoreMarkUp(int nCommandId, int nParameters);
    int ExecuteCommandSetStoreMaxBuyPrice(int nCommandId, int nParameters);
    int ExecuteCommandSetStoreMarkDown(int nCommandId, int nParameters);
    int ExecuteCommandSetStoreMarkUp(int nCommandId, int nParameters);
    int ExecuteCommandEnableWeaponTrail(int nCommandId, int nParameters);
    int ExecuteCommandSetCreatureRank(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureMoney(int nCommandId, int nParameters);
    int ExecuteCommandSetFollowerLocked(int nCommandId, int nParameters);
    int ExecuteCommandInitHeartbeat(int nCommandId, int nParameters);
    int ExecuteCommandShowAsAllyOnMap(int nCommandId, int nParameters);
    int ExecuteCommandSetPrimaryControlled(int nCommandId, int nParameters);
    int ExecuteCommandRestoreFollowerInventory(int nCommandId, int nParameters);
    int ExecuteCommandStoreFollowerInventory(int nCommandId, int nParameters);
    int ExecuteCommandSetTeamId(int nCommandId, int nParameters);
    int ExecuteCommandGetCanDiePermanently(int nCommandId, int nParameters);
    int ExecuteCommandSetAimLoopDuration(int nCommandId, int nParameters);
    int ExecuteCommandWarning(int nCommandId, int nParameters);
    int ExecuteCommandGetAttackTarget(int nCommandId, int nParameters);
    int ExecuteCommandGetPosition(int nCommandId, int nParameters);
    int ExecuteCommandGetOrientation(int nCommandId, int nParameters);
    int ExecuteCommandSetOrientation(int nCommandId, int nParameters);
    int ExecuteCommandSetLocationPosition(int nCommandId, int nParameters);
    int ExecuteCommandGetPositionFromLocation(int nCommandId, int nParameters);
    int ExecuteCommandGetOrientationFromLocation(int nCommandId, int nParameters);
    int ExecuteCommandSetLocationOrientation(int nCommandId, int nParameters);
    int ExecuteCommandIsObjectValid(int nCommandId, int nParameters);
    int ExecuteCommandGetAppearanceType(int nCommandId, int nParameters);
    int ExecuteCommandGetStringLength(int nCommandId, int nParameters);
    int ExecuteCommandIsStringEmpty(int nCommandId, int nParameters);
    int ExecuteCommandCharToInt(int nCommandId, int nParameters);
    int ExecuteCommandProbe(int nCommandId, int nParameters);
    int ExecuteCommandDEBUG_SendRawInputEvent(int nCommandId, int nParameters);
    int ExecuteCommandIsPRC(int nCommandId, int nParameters);
    int ExecuteCommandDEBUG_PrintToScreen(int nCommandId, int nParameters);
    int ExecuteCommandPrintToLogWindow(int nCommandId, int nParameters);
    int ExecuteCommandPrintResource(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceableKeyTag(int nCommandId, int nParameters);
    int ExecuteCommandGetPlaceablePopupText(int nCommandId, int nParameters);
    int ExecuteCommandSetLocName(int nCommandId, int nParameters);
    int ExecuteCommandSetFollowerApprovalDescription(int nCommandId, int nParameters);
    int ExecuteCommandResourceToString(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalInt(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalInt(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalFloat(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalFloat(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalString(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalString(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalObject(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalObject(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalLocation(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalLocation(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalPlayer(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalEvent(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalEvent(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalCommand(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalResource(int nCommandId, int nParameters);
    int ExecuteCommandSetLocalResource(int nCommandId, int nParameters);
    int ExecuteCommandGetLocalPlayer(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureMana(int nCommandId, int nParameters);
    int ExecuteCommandSetCreatureMana(int nCommandId, int nParameters);
    int ExecuteCommandGetCreatureMaxMana(int nCommandId, int nParameters);
    int ExecuteCommandSetCreatureMaxMana(int nCommandId, int nParameters);
    int ExecuteCommandGetHashedM2DAInt(int nCommandId, int nParameters);

    CommandFunction* m_pCommands;
};

#endif // SVMACHINECOMMANDS_H
