#include <math.h>

#include "svmachinecommands.h"
#include "../Shared/Utilities.h"
#include "../Shared/Synchronization/CriticalSection.h"
#include "../Shared/BaseClasses/ECRandInternal.h"
#include "coptions.h"
#include "sscriptevent.h"
#include "ceffect.h"
#include "SEffectHandler.h"
#include "carea.h"
#include "cclientexoapp.h"
#include "ccreature.h"
#include "cobject.h"
#include "cparty.h"
#include "rules.h"
#include "gameobjectarray.h"
#include "m2da.h"
#include "Store.h"
#include "MapLocation.h"
#include "DragonAgeGUISystem.h"
#include "netlayer.h"
#include "../Shared/WorldTimer.h"
#include "GameModeController.h"

// PC 0x0064DD40
void CVirtualMachineCommands::SetCommand(int nCommandId, CommandFunction pCommand, const char* szCommandName)
{
    m_pCommands[nCommandId] = pCommand;
}

// PC 0x0064DD60
int CVirtualMachineCommands::ExecuteCommand(int nCommandId, int nParameters)
{
    if (nCommandId >= COMMAND_NUM_COMMANDS)
    {
        return VM_ERROR_INVALID_COMMAND;
    }
    if (m_pCommands[nCommandId] != NULL)
    {
        return (this->*m_pCommands[nCommandId])(nCommandId, nParameters);
    }
    return VM_ERROR_INVALID_COMMAND;
}

// PC 0x0064DDD0
ECBase::ECString CVirtualMachineCommands::GetGameDefinedStructureName(int nType)
{
    if (nType == ENGINE_STRUCTURE_EVENT)
    {
        return "event";
    }
    if (nType == ENGINE_STRUCTURE_LOCATION)
    {
        return "location";
    }
    if (nType == ENGINE_STRUCTURE_COMMAND)
    {
        return "command";
    }
    if (nType == ENGINE_STRUCTURE_EFFECT)
    {
        return "effect";
    }
    if (nType == ENGINE_STRUCTURE_ITEMPROPERTY)
    {
        return "itemproperty";
    }
    if (nType == ENGINE_STRUCTURE_PLAYER)
    {
        return "player";
    }
    return "";
}

#define SET_COMMAND(nCommandId, pCommand) SetCommand(nCommandId, pCommand, #nCommandId)

unsigned int CVirtualMachineCommands::s_nRandomFloatSeed = 0x83171015;

// PC 0x00675210
void CVirtualMachineCommands::InitializeCommands()
{
    m_pCommands = new CommandFunction[COMMAND_NUM_COMMANDS];
    for (int nCommand = 0; nCommand < COMMAND_NUM_COMMANDS; nCommand++)
    {
        m_pCommands[nCommand] = NULL;
    }

    SET_COMMAND(COMMAND_PRINTINTEGER, &CVirtualMachineCommands::ExecuteCommandPrintInteger);
    SET_COMMAND(COMMAND_PRINTFLOAT, &CVirtualMachineCommands::ExecuteCommandPrintFloat);
    SET_COMMAND(COMMAND_PRINTSTRING, &CVirtualMachineCommands::ExecuteCommandPrintString);
    SET_COMMAND(COMMAND_PRINTOBJECT, &CVirtualMachineCommands::ExecuteCommandPrintObject);
    SET_COMMAND(COMMAND_PRINTVECTOR, &CVirtualMachineCommands::ExecuteCommandPrintVector);
    SET_COMMAND(COMMAND_PRINTTOLOG, &CVirtualMachineCommands::ExecuteCommandPrintToLog);
    SET_COMMAND(COMMAND_LOGTRACE, &CVirtualMachineCommands::ExecuteCommandLogTrace);
    SET_COMMAND(COMMAND_PRINTTOLOGANDFLUSH, &CVirtualMachineCommands::ExecuteCommandPrintToLogAndFlush);
    SET_COMMAND(COMMAND_WARNING, &CVirtualMachineCommands::ExecuteCommandWarning);
    SET_COMMAND(COMMAND_PROBE, &CVirtualMachineCommands::ExecuteCommandProbe);
    SET_COMMAND(COMMAND_GETTIME, &CVirtualMachineCommands::ExecuteCommandGetTime);
    SET_COMMAND(COMMAND_GETLOWRESTIMER, &CVirtualMachineCommands::ExecuteCommandGetLowResTimer);
    SET_COMMAND(COMMAND_PRINTTOSCREEN, &CVirtualMachineCommands::ExecuteCommandDEBUG_PrintToScreen);
    SET_COMMAND(COMMAND_PRINTTOLOGWINDOW, &CVirtualMachineCommands::ExecuteCommandPrintToLogWindow);
    SET_COMMAND(COMMAND_PRINTRESOURCE, &CVirtualMachineCommands::ExecuteCommandPrintResource);
    SET_COMMAND(COMMAND_SENDTORUNDB, &CVirtualMachineCommands::ExecuteCommandWarning);
    SET_COMMAND(COMMAND_SENDGAMEEVENTTORUNDB, &CVirtualMachineCommands::ExecuteCommandSendGameEventRunDatabase);
    SET_COMMAND(COMMAND_TAKESCREENSHOT, &CVirtualMachineCommands::ExecuteCommandTakeScreenshot);
    SET_COMMAND(COMMAND_SCREENSHOT, &CVirtualMachineCommands::ExecuteCommandScreenshot);
    SET_COMMAND(COMMAND_GETDEBUGHELPERSENABLED, &CVirtualMachineCommands::ExecuteCommandGetDebugHelpersEnabled);
    SET_COMMAND(COMMAND_ASSIGNFUNCTION, &CVirtualMachineCommands::ExecuteCommandAssignFunction);
    SET_COMMAND(COMMAND_DELAYFUNCTION, &CVirtualMachineCommands::ExecuteCommandDelayFunction);
    SET_COMMAND(COMMAND_EXECUTESCRIPT, &CVirtualMachineCommands::ExecuteCommandDeprecated_ExecuteScript);
    SET_COMMAND(COMMAND_GETM2DASTRING, &CVirtualMachineCommands::ExecuteCommandGetM2DAString);
    SET_COMMAND(COMMAND_GETM2DARESOURCE, &CVirtualMachineCommands::ExecuteCommandGetM2DAResource);
    SET_COMMAND(COMMAND_GETM2DAINT, &CVirtualMachineCommands::ExecuteCommandGetM2DAInt);
    SET_COMMAND(COMMAND_GETM2DAFLOAT, &CVirtualMachineCommands::ExecuteCommandGetM2DAFloat);
    SET_COMMAND(COMMAND_GETM2DAROWS, &CVirtualMachineCommands::ExecuteCommandGetM2DARows);
    SET_COMMAND(COMMAND_GETM2DACOLUMNS, &CVirtualMachineCommands::ExecuteCommandGetM2DAColumns);
    SET_COMMAND(COMMAND_GETTLKTABLESTRING, &CVirtualMachineCommands::ExecuteCommandGetTlkTableString);
    SET_COMMAND(COMMAND_GETGAMEDIFFICULTY, &CVirtualMachineCommands::ExecuteCommandGetGameDifficulty);
    SET_COMMAND(COMMAND_GETGRAPHICSDETAILLEVEL, &CVirtualMachineCommands::ExecuteCommandGetGraphicsDetailLevel);
    SET_COMMAND(COMMAND_DEBUGSPAWNDEBUGGER, &CVirtualMachineCommands::ExecuteCommandDebugSpawnScriptDebugger);
    SET_COMMAND(COMMAND_CONSOLECOMMAND, &CVirtualMachineCommands::ExecuteCommandDEBUG_ConsoleCommand);
    SET_COMMAND(COMMAND_GETCURRENTSCRIPTNAME, &CVirtualMachineCommands::ExecuteCommandGetCurrentScriptName);
    SET_COMMAND(COMMAND_GETCURRENTSCRIPTRESOURCE, &CVirtualMachineCommands::ExecuteCommandGetCurrentScriptResource);
    SET_COMMAND(COMMAND_GETGAMEPLOTASSIST, &CVirtualMachineCommands::ExecuteCommandGetGamePlotAssist);
    SET_COMMAND(COMMAND_GETHASHEDM2DAINT, &CVirtualMachineCommands::ExecuteCommandGetHashedM2DAInt);
    SET_COMMAND(COMMAND_GETM2DAROWIDFROMROWINDEX, &CVirtualMachineCommands::ExecuteCommandGetM2DARowIdFromRowIndex);
    SET_COMMAND(COMMAND_GETFACING, &CVirtualMachineCommands::ExecuteCommandGetFacing);
    SET_COMMAND(COMMAND_SETFACING, &CVirtualMachineCommands::ExecuteCommandSetFacing);
    SET_COMMAND(COMMAND_GETORIENTATION, &CVirtualMachineCommands::ExecuteCommandGetOrientation);
    SET_COMMAND(COMMAND_SETORIENTATION, &CVirtualMachineCommands::ExecuteCommandSetOrientation);
    SET_COMMAND(COMMAND_GETPOSITION, &CVirtualMachineCommands::ExecuteCommandGetPosition);
    SET_COMMAND(COMMAND_SETPOSITION, &CVirtualMachineCommands::ExecuteCommandSetPosition);
    SET_COMMAND(COMMAND_SETFACINGPOSITION, &CVirtualMachineCommands::ExecuteCommandSetFacingPosition);
    SET_COMMAND(COMMAND_SETFACINGOBJECT, &CVirtualMachineCommands::ExecuteCommandSetFacingObject);
    SET_COMMAND(COMMAND_GETANGLEBETWEENOBJECTS, &CVirtualMachineCommands::ExecuteCommandGetAngleBetweenObjects);
    SET_COMMAND(COMMAND_RANDOM, &CVirtualMachineCommands::ExecuteCommandRandom);
    SET_COMMAND(COMMAND_RANDOMFLOAT, &CVirtualMachineCommands::ExecuteCommandRandomFloat);
    SET_COMMAND(COMMAND_ABS, &CVirtualMachineCommands::ExecuteCommandAbs);
    SET_COMMAND(COMMAND_FABS, &CVirtualMachineCommands::ExecuteCommandFabs);
    SET_COMMAND(COMMAND_COS, &CVirtualMachineCommands::ExecuteCommandCos);
    SET_COMMAND(COMMAND_SIN, &CVirtualMachineCommands::ExecuteCommandSin);
    SET_COMMAND(COMMAND_TAN, &CVirtualMachineCommands::ExecuteCommandTan);
    SET_COMMAND(COMMAND_ACOS, &CVirtualMachineCommands::ExecuteCommandAcos);
    SET_COMMAND(COMMAND_ASIN, &CVirtualMachineCommands::ExecuteCommandAsin);
    SET_COMMAND(COMMAND_ATAN, &CVirtualMachineCommands::ExecuteCommandAtan);
    SET_COMMAND(COMMAND_LOG, &CVirtualMachineCommands::ExecuteCommandLog);
    SET_COMMAND(COMMAND_POW, &CVirtualMachineCommands::ExecuteCommandPow);
    SET_COMMAND(COMMAND_SQRT, &CVirtualMachineCommands::ExecuteCommandSqrt);
    SET_COMMAND(COMMAND_GETDISTANCEBETWEENOBJECTS, &CVirtualMachineCommands::ExecuteCommandGetDistanceBetween);
    SET_COMMAND(COMMAND_GETDISTANCEBETWEENLOCATIONS, &CVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations);
    SET_COMMAND(COMMAND_INTRIGGER, &CVirtualMachineCommands::ExecuteCommandIsInTrigger);
    SET_COMMAND(COMMAND_ISVECTOREMPTY, &CVirtualMachineCommands::ExecuteCommandIsVectorEmpty);
    SET_COMMAND(COMMAND_VECTOR, &CVirtualMachineCommands::ExecuteCommandVector);
    SET_COMMAND(COMMAND_GETVECTORMAGNITUDE, &CVirtualMachineCommands::ExecuteCommandGetVectorMagnitude);
    SET_COMMAND(COMMAND_GETVECTORNORMALIZE, &CVirtualMachineCommands::ExecuteCommandGetVectorNormalize);
    SET_COMMAND(COMMAND_ANGLETOVECTOR, &CVirtualMachineCommands::ExecuteCommandAngleToVector);
    SET_COMMAND(COMMAND_VECTORTOANGLE, &CVirtualMachineCommands::ExecuteCommandVectorToAngle);
    SET_COMMAND(COMMAND_CHECKLINEOFSIGHTOBJECT, &CVirtualMachineCommands::ExecuteCommandCheckLineOfSightObject);
    SET_COMMAND(COMMAND_CHECKLINEOFSIGHTPOSITION, &CVirtualMachineCommands::ExecuteCommandCheckLineOfSightVector);
    SET_COMMAND(COMMAND_INTTOFLOAT, &CVirtualMachineCommands::ExecuteCommandIntToFloat);
    SET_COMMAND(COMMAND_FLOATTOINT, &CVirtualMachineCommands::ExecuteCommandFloatToInt);
    SET_COMMAND(COMMAND_INTTOSTRING, &CVirtualMachineCommands::ExecuteCommandIntToString);
    SET_COMMAND(COMMAND_TOSTRING, &CVirtualMachineCommands::ExecuteCommandToString);
    SET_COMMAND(COMMAND_STRINGTOINT, &CVirtualMachineCommands::ExecuteCommandHexStringToInt);
    SET_COMMAND(COMMAND_FLOATTOSTRING, &CVirtualMachineCommands::ExecuteCommandFloatToString);
    SET_COMMAND(COMMAND_STRINGTOFLOAT, &CVirtualMachineCommands::ExecuteCommandStringToFloat);
    SET_COMMAND(COMMAND_OBJECTTOSTRING, &CVirtualMachineCommands::ExecuteCommandObjectToString);
    SET_COMMAND(COMMAND_VECTORTOSTRING, &CVirtualMachineCommands::ExecuteCommandVectorToString);
    SET_COMMAND(COMMAND_STRINGTOVECTOR, &CVirtualMachineCommands::ExecuteCommandStringToVector);
    SET_COMMAND(COMMAND_INTTOHEXSTRING, &CVirtualMachineCommands::ExecuteCommandIntToHexString);
    SET_COMMAND(COMMAND_HEXSTRINGTOINT, &CVirtualMachineCommands::ExecuteCommandHexStringToInt);
    SET_COMMAND(COMMAND_CHARTOINT, &CVirtualMachineCommands::ExecuteCommandCharToInt);
    SET_COMMAND(COMMAND_INTTOCHAR, &CVirtualMachineCommands::ExecuteCommandIntToChar);
    SET_COMMAND(COMMAND_FEETTOMETERS, &CVirtualMachineCommands::ExecuteCommandFeetToMeters);
    SET_COMMAND(COMMAND_YARDSTOMETERS, &CVirtualMachineCommands::ExecuteCommandYardsToMeters);
    SET_COMMAND(COMMAND_RESOURCETOSTRING, &CVirtualMachineCommands::ExecuteCommandResourceToString);
    SET_COMMAND(COMMAND_SPLITSTRING, &CVirtualMachineCommands::ExecuteCommandECSplitString);
    SET_COMMAND(COMMAND_GETLOCALINT, &CVirtualMachineCommands::ExecuteCommandGetLocalInt);
    SET_COMMAND(COMMAND_SETLOCALINT, &CVirtualMachineCommands::ExecuteCommandSetLocalInt);
    SET_COMMAND(COMMAND_GETLOCALFLOAT, &CVirtualMachineCommands::ExecuteCommandGetLocalFloat);
    SET_COMMAND(COMMAND_SETLOCALFLOAT, &CVirtualMachineCommands::ExecuteCommandSetLocalFloat);
    SET_COMMAND(COMMAND_GETLOCALSTRING, &CVirtualMachineCommands::ExecuteCommandGetLocalString);
    SET_COMMAND(COMMAND_SETLOCALSTRING, &CVirtualMachineCommands::ExecuteCommandSetLocalString);
    SET_COMMAND(COMMAND_GETLOCALOBJECT, &CVirtualMachineCommands::ExecuteCommandGetLocalObject);
    SET_COMMAND(COMMAND_SETLOCALOBJECT, &CVirtualMachineCommands::ExecuteCommandSetLocalObject);
    SET_COMMAND(COMMAND_GETLOCALLOCATION, &CVirtualMachineCommands::ExecuteCommandGetLocalLocation);
    SET_COMMAND(COMMAND_SETLOCALLOCATION, &CVirtualMachineCommands::ExecuteCommandSetLocalLocation);
    SET_COMMAND(COMMAND_GETLOCALPLAYER, &CVirtualMachineCommands::ExecuteCommandGetLocalPlayer);
    SET_COMMAND(COMMAND_SETLOCALPLAYER, &CVirtualMachineCommands::ExecuteCommandSetLocalPlayer);
    SET_COMMAND(COMMAND_GETLOCALEVENT, &CVirtualMachineCommands::ExecuteCommandGetLocalEvent);
    SET_COMMAND(COMMAND_SETLOCALEVENT, &CVirtualMachineCommands::ExecuteCommandSetLocalEvent);
    SET_COMMAND(COMMAND_GETLOCALCOMMAND, &CVirtualMachineCommands::ExecuteCommandGetLocalCommand);
    SET_COMMAND(COMMAND_SETLOCALCOMMAND, &CVirtualMachineCommands::ExecuteCommandSetLocalCommand);
    SET_COMMAND(COMMAND_GETLOCALEFFECT, &CVirtualMachineCommands::ExecuteCommandGetLocalEffect);
    SET_COMMAND(COMMAND_SETLOCALEFFECT, &CVirtualMachineCommands::ExecuteCommandSetLocalEffect);
    SET_COMMAND(COMMAND_GETLOCALITEMPROPERTY, NULL);
    SET_COMMAND(COMMAND_SETLOCALITEMPROPERTY, NULL);
    SET_COMMAND(COMMAND_GETLOCALRESOURCE, &CVirtualMachineCommands::ExecuteCommandGetLocalResource);
    SET_COMMAND(COMMAND_SETLOCALRESOURCE, &CVirtualMachineCommands::ExecuteCommandSetLocalResource);
    SET_COMMAND(COMMAND_GETSTRINGLENGTH, &CVirtualMachineCommands::ExecuteCommandGetStringLength);
    SET_COMMAND(COMMAND_STRINGUPPERCASE, &CVirtualMachineCommands::ExecuteCommandStringUpperCase);
    SET_COMMAND(COMMAND_STRINGLOWERCASE, &CVirtualMachineCommands::ExecuteCommandStringLowerCase);
    SET_COMMAND(COMMAND_STRINGRIGHT, &CVirtualMachineCommands::ExecuteCommandStringRight);
    SET_COMMAND(COMMAND_STRINGLEFT, &CVirtualMachineCommands::ExecuteCommandStringLeft);
    SET_COMMAND(COMMAND_INSERTSTRING, &CVirtualMachineCommands::ExecuteCommandInsertString);
    SET_COMMAND(COMMAND_SUBSTRING, &CVirtualMachineCommands::ExecuteCommandSubString);
    SET_COMMAND(COMMAND_FINDSUBSTRING, &CVirtualMachineCommands::ExecuteCommandFindSubString);
    SET_COMMAND(COMMAND_ISSTRINGEMPTY, &CVirtualMachineCommands::ExecuteCommandIsStringEmpty);
    SET_COMMAND(COMMAND_GETSTRINGBYSTRID, &CVirtualMachineCommands::ExecuteCommandGetStringByStringId);
    SET_COMMAND(COMMAND_SIGNALEVENT, &CVirtualMachineCommands::ExecuteCommandSignalEvent);
    SET_COMMAND(COMMAND_EVENT, &CVirtualMachineCommands::ExecuteCommandEvent);
    SET_COMMAND(COMMAND_ISEVENTVALID, &CVirtualMachineCommands::ExecuteCommandIsEventValid);
    SET_COMMAND(COMMAND_GETCURRENTEVENT, &CVirtualMachineCommands::ExecuteCommandGetCurrentEvent);
    SET_COMMAND(COMMAND_GETEVENTCREATOR, &CVirtualMachineCommands::ExecuteCommandGetEventCreator);
    SET_COMMAND(COMMAND_SETEVENTCREATOR, &CVirtualMachineCommands::ExecuteCommandSetEventCreator);
    SET_COMMAND(COMMAND_GETEVENTTYPE, &CVirtualMachineCommands::ExecuteCommandGetEventType);
    SET_COMMAND(COMMAND_SETEVENTTYPE, &CVirtualMachineCommands::ExecuteCommandSetEventType);
    SET_COMMAND(COMMAND_GETEVENTINTEGER, &CVirtualMachineCommands::ExecuteCommandGetEventInteger);
    SET_COMMAND(COMMAND_SETEVENTINTEGER, &CVirtualMachineCommands::ExecuteCommandSetEventInteger);
    SET_COMMAND(COMMAND_GETEVENTFLOAT, &CVirtualMachineCommands::ExecuteCommandGetEventFloat);
    SET_COMMAND(COMMAND_SETEVENTFLOAT, &CVirtualMachineCommands::ExecuteCommandSetEventFloat);
    SET_COMMAND(COMMAND_GETEVENTOBJECT, &CVirtualMachineCommands::ExecuteCommandGetEventObject);
    SET_COMMAND(COMMAND_SETEVENTOBJECT, &CVirtualMachineCommands::ExecuteCommandSetEventObject);
    SET_COMMAND(COMMAND_GETEVENTSTRING, &CVirtualMachineCommands::ExecuteCommandGetEventString);
    SET_COMMAND(COMMAND_SETEVENTSTRING, &CVirtualMachineCommands::ExecuteCommandSetEventString);
    SET_COMMAND(COMMAND_GETEVENTLOCATION, &CVirtualMachineCommands::ExecuteCommandGetEventLocation);
    SET_COMMAND(COMMAND_SETEVENTLOCATION, &CVirtualMachineCommands::ExecuteCommandSetEventLocation);
    SET_COMMAND(COMMAND_GETEVENTRESOURCE, &CVirtualMachineCommands::ExecuteCommandGetEventResource);
    SET_COMMAND(COMMAND_SETEVENTRESOURCE, &CVirtualMachineCommands::ExecuteCommandSetEventResource);
    SET_COMMAND(COMMAND_HANDLEEVENT, &CVirtualMachineCommands::ExecuteCommandHandleEvent);
    SET_COMMAND(COMMAND_SETEVENTSCRIPT, &CVirtualMachineCommands::ExecuteCommandSetEventScript);
    SET_COMMAND(COMMAND_ENABLEEVENT, &CVirtualMachineCommands::ExecuteCommandEnablevEvent);
    SET_COMMAND(COMMAND_REGISTEREVENTLISTENER, &CVirtualMachineCommands::ExecuteCommandRegisterEventListener);
    SET_COMMAND(COMMAND_UNREGISTEREVENTLISTENER, &CVirtualMachineCommands::ExecuteCommandUnregisterEventListener);
    SET_COMMAND(COMMAND_GETEVENTTARGET, &CVirtualMachineCommands::ExecuteCommandGetEventTarget);
    SET_COMMAND(COMMAND_DELAYEVENT, &CVirtualMachineCommands::ExecuteCommandDelayEvent);
    SET_COMMAND(COMMAND_HANDLEEVENT_STRING, &CVirtualMachineCommands::ExecuteCommandHandleEvent_String);
    SET_COMMAND(COMMAND_ISOBJECTVALID, &CVirtualMachineCommands::ExecuteCommandIsObjectValid);
    SET_COMMAND(COMMAND_GETOBJECTTYPE, &CVirtualMachineCommands::ExecuteCommandGetObjectType);
    SET_COMMAND(COMMAND_GETRESREF, &CVirtualMachineCommands::ExecuteCommandGetResRef);
    SET_COMMAND(COMMAND_GETNAMESTRREF, &CVirtualMachineCommands::ExecuteCommandGetNameStrref);
    SET_COMMAND(COMMAND_GETTAG, &CVirtualMachineCommands::ExecuteCommandGetTag);
    SET_COMMAND(COMMAND_SETTAG, &CVirtualMachineCommands::ExecuteCommandSetTag);
    SET_COMMAND(COMMAND_CREATEOBJECT, &CVirtualMachineCommands::ExecuteCommandCreateObject);
    SET_COMMAND(COMMAND_GETOBJECTBYTAG, &CVirtualMachineCommands::ExecuteCommandGetObjectByTag);
    SET_COMMAND(COMMAND_CREATEITEMONOBJECT, &CVirtualMachineCommands::ExecuteCommandCreateItemOnObject);
    SET_COMMAND(COMMAND_CREATEPOOL, &CVirtualMachineCommands::ExecuteCommandCreatePool);
    SET_COMMAND(COMMAND_DESTROYOBJECT, &CVirtualMachineCommands::ExecuteCommandDestroyObject);
    SET_COMMAND(COMMAND_ISDESTROYABLE, &CVirtualMachineCommands::ExecuteCommandIsDestroyable);
    SET_COMMAND(COMMAND_SETDESTROYABLE, &CVirtualMachineCommands::ExecuteCommandSetDestroyable);
    SET_COMMAND(COMMAND_ISPLOT, &CVirtualMachineCommands::ExecuteCommandIsPlot);
    SET_COMMAND(COMMAND_SETPLOT, &CVirtualMachineCommands::ExecuteCommandSetPlot);
    SET_COMMAND(COMMAND_ISIMMORTAL, &CVirtualMachineCommands::ExecuteCommandIsImmortal);
    SET_COMMAND(COMMAND_SETIMMORTAL, &CVirtualMachineCommands::ExecuteCommandEngine_SetImmortal);
    SET_COMMAND(COMMAND_GETAILEVEL, &CVirtualMachineCommands::ExecuteCommandGetAILevel);
    SET_COMMAND(COMMAND_SETAILEVEL, &CVirtualMachineCommands::ExecuteCommandSetAILevel);
    SET_COMMAND(COMMAND_GETAREA, &CVirtualMachineCommands::ExecuteCommandGetAttackTarget);
    SET_COMMAND(COMMAND_GETMODULE, &CVirtualMachineCommands::ExecuteCommandGetModule);
    SET_COMMAND(COMMAND_ISITEMIDENTIFIED, &CVirtualMachineCommands::ExecuteCommandIsItemIdentified);
    SET_COMMAND(COMMAND_SETITEMIDENTIFIED, &CVirtualMachineCommands::ExecuteCommandIsItemIdentified);
    SET_COMMAND(COMMAND_GETITEMIDENTIFYLOREDIFFICULTY, &CVirtualMachineCommands::ExecuteCommandIsItemIdentified);
    SET_COMMAND(COMMAND_SETITEMIDENTIFYLOREDIFFICULTY, &CVirtualMachineCommands::ExecuteCommandIsItemIdentified);
    SET_COMMAND(COMMAND_RESTOREOBJECT, &CVirtualMachineCommands::ExecuteCommandIsItemIdentified);
    SET_COMMAND(COMMAND_GETCREATURESTEALTHMODE, &CVirtualMachineCommands::ExecuteCommandIsItemIdentified);
    SET_COMMAND(COMMAND_ISCREATURESKILLSUCCESSFUL, &CVirtualMachineCommands::ExecuteCommandIsItemIdentified);
    SET_COMMAND(COMMAND_ISCONJURING, &CVirtualMachineCommands::ExecuteCommandIsConjuring);
    SET_COMMAND(COMMAND_GETACTIVE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETACTIVE, &CVirtualMachineCommands::ExecuteCommandSetObjectActive);
    SET_COMMAND(COMMAND_SETAIMLOOPDURATION, &CVirtualMachineCommands::ExecuteCommandSetAimLoopDuration);
    SET_COMMAND(COMMAND_SETATTACKDURATION, &CVirtualMachineCommands::ExecuteCommandSetAimLoopDuration);
    SET_COMMAND(COMMAND_GETALLOBJECTSINSHAPE, &CVirtualMachineCommands::ExecuteCommandGetObjectsInShape);
    SET_COMMAND(COMMAND_FILTEROBJECTSINSHAPE, &CVirtualMachineCommands::ExecuteCommandGetObjectsInShape);
    SET_COMMAND(COMMAND_GETCREATURESINMELEERING, &CVirtualMachineCommands::ExecuteCommandGetCreaturesInMeleeRing);
    SET_COMMAND(COMMAND_GETMELEERINGPOSITION, &CVirtualMachineCommands::ExecuteCommandGetMeleeRingPosition);
    SET_COMMAND(COMMAND_PLAYOVERLAYANIMATION, &CVirtualMachineCommands::ExecuteCommandPlayAdditiveAnimation);
    SET_COMMAND(COMMAND_SETFORCEVISIBLE, &CVirtualMachineCommands::ExecuteCommandSetObjectAlwaysVisible);
    SET_COMMAND(COMMAND_FIREPROJECTILE, &CVirtualMachineCommands::ExecuteCommandFireProjectile);
    SET_COMMAND(COMMAND_FIREHOMINGPROJECTILE, &CVirtualMachineCommands::ExecuteCommandFireProjectile);
    SET_COMMAND(COMMAND_SETPROJECTILEIMPACTEVENT, &CVirtualMachineCommands::ExecuteCommandSetProjectileImpactEvent);
    SET_COMMAND(COMMAND_SETINTERACTIVE, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_GETINTERACTIVE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_GETISHUMANOID, &CVirtualMachineCommands::ExecuteCommandIsHumanoid);
    SET_COMMAND(COMMAND_SCALEEQUIPPEDITEMS, &CVirtualMachineCommands::ExecuteCommandScaleEquippedItems);
    SET_COMMAND(COMMAND_ISMOVING, &CVirtualMachineCommands::ExecuteCommandIsMoving);
    SET_COMMAND(COMMAND_UPDATETHREATTABLE, &CVirtualMachineCommands::ExecuteCommandUpdateThreatTable);
    SET_COMMAND(COMMAND_CLEARENEMYTHREAT, &CVirtualMachineCommands::ExecuteCommandClearEnemyThreat);
    SET_COMMAND(COMMAND_CLEARTHREATTABLE, &CVirtualMachineCommands::ExecuteCommandClearThreatTable);
    SET_COMMAND(COMMAND_GETTHREATTABLESIZE, &CVirtualMachineCommands::ExecuteCommandGetThreatTableSize);
    SET_COMMAND(COMMAND_GETTHREATENEMY, &CVirtualMachineCommands::ExecuteCommandGetThreatEnemy);
    SET_COMMAND(COMMAND_GETTHREATVALUEBYINDEX, &CVirtualMachineCommands::ExecuteCommandGetThreatValueByIndex);
    SET_COMMAND(COMMAND_GETTHREATVALUEBYOBJECTID, &CVirtualMachineCommands::ExecuteCommandGetThreatValueByObjectID);
    SET_COMMAND(COMMAND_GETHEALTH, &CVirtualMachineCommands::ExecuteCommandGetHealth);
    SET_COMMAND(COMMAND_SETHEALTH, &CVirtualMachineCommands::ExecuteCommandSetPlaceableHealth);
    SET_COMMAND(COMMAND_GETMAXHEALTH, &CVirtualMachineCommands::ExecuteCommandDeprecated_GetMaxHealth);
    SET_COMMAND(COMMAND_SETMAXHEALTH, &CVirtualMachineCommands::ExecuteCommandSetMaxHealth);
    SET_COMMAND(COMMAND_ISDEAD, &CVirtualMachineCommands::ExecuteCommandIsDead);
    SET_COMMAND(COMMAND_HASDEATHEFFECT, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_GETCREATURESTAMINA, &CVirtualMachineCommands::ExecuteCommandGetCreatureMana);
    SET_COMMAND(COMMAND_SETCREATURESTAMINA, &CVirtualMachineCommands::ExecuteCommandSetCreatureMana);
    SET_COMMAND(COMMAND_GETCREATUREMAXSTAMINA, &CVirtualMachineCommands::ExecuteCommandGetCreatureMaxMana);
    SET_COMMAND(COMMAND_SETCREATUREMAXSTAMINA, &CVirtualMachineCommands::ExecuteCommandSetCreatureMaxMana);
    SET_COMMAND(COMMAND_GETCREATUREMANA, &CVirtualMachineCommands::ExecuteCommandGetCreatureMana);
    SET_COMMAND(COMMAND_SETCREATUREMANA, &CVirtualMachineCommands::ExecuteCommandSetCreatureMana);
    SET_COMMAND(COMMAND_GETCREATUREMAXMANA, &CVirtualMachineCommands::ExecuteCommandGetCreatureMaxMana);
    SET_COMMAND(COMMAND_SETCREATUREMAXMANA, &CVirtualMachineCommands::ExecuteCommandSetCreatureMaxMana);
    SET_COMMAND(COMMAND_GETCREATUREATTRIBUTE, &CVirtualMachineCommands::ExecuteCommandGetCreatureAttribute);
    SET_COMMAND(COMMAND_GETCREATUREPROPERTY, &CVirtualMachineCommands::ExecuteCommandGetCreatureProperty);
    SET_COMMAND(COMMAND_GETCREATUREPROPERTYTYPE, &CVirtualMachineCommands::ExecuteCommandGetCreaturePropertyType);
    SET_COMMAND(COMMAND_SETCREATUREPROPERTY, &CVirtualMachineCommands::ExecuteCommandSetCreatureProperty);
    SET_COMMAND(COMMAND_UPDATECREATUREPROPERTY, &CVirtualMachineCommands::ExecuteCommandUpdateCreatureProperty);
    SET_COMMAND(COMMAND_HASSPELL, NULL);
    SET_COMMAND(COMMAND_ADDSPELL, NULL);
    SET_COMMAND(COMMAND_REMOVESPELL, NULL);
    SET_COMMAND(COMMAND_GETHASABILITY, &CVirtualMachineCommands::ExecuteCommandHasAbility);
    SET_COMMAND(COMMAND_ISABILITYAVAILABLE, &CVirtualMachineCommands::ExecuteCommandIsAbilityAvailable);
    SET_COMMAND(COMMAND_ADDABILITY, &CVirtualMachineCommands::ExecuteCommandHasAbility);
    SET_COMMAND(COMMAND_REMOVEABILITY, &CVirtualMachineCommands::ExecuteCommandHasAbility);
    SET_COMMAND(COMMAND_GETABILITYCOUNT, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_GETABILITYLIST, &CVirtualMachineCommands::ExecuteCommandGetAbilityList);
    SET_COMMAND(COMMAND_GETCREATURESKILLRANK, NULL);
    SET_COMMAND(COMMAND_SETCREATURESKILLRANK, NULL);
    SET_COMMAND(COMMAND_SETCREATUREXP, NULL);
    SET_COMMAND(COMMAND_GETCREATUREXP, NULL);
    SET_COMMAND(COMMAND_ADDCREATUREXP, NULL);
    SET_COMMAND(COMMAND_REMOVECREATUREXP, NULL);
    SET_COMMAND(COMMAND_GETCREATUREALIGNMENT, NULL);
    SET_COMMAND(COMMAND_SETCREATUREALIGNMENT, NULL);
    SET_COMMAND(COMMAND_GETCREATURERANK, &CVirtualMachineCommands::ExecuteCommandGetCreatureRank);
    SET_COMMAND(COMMAND_SETCREATURERANK, &CVirtualMachineCommands::ExecuteCommandSetCreatureRank);
    SET_COMMAND(COMMAND_GETCANDIEPERMANENTLY, &CVirtualMachineCommands::ExecuteCommandGetCanDiePermanently);
    SET_COMMAND(COMMAND_GETCOMBATANTTYPE, &CVirtualMachineCommands::ExecuteCommandGetCombatantType);
    SET_COMMAND(COMMAND_GETCREATURETREASURECATEGORY, &CVirtualMachineCommands::ExecuteCommandGetCreatureTreasureCategory);
    SET_COMMAND(COMMAND_SETCLASSRANK, &CVirtualMachineCommands::ExecuteCommandSetClassRank);
    SET_COMMAND(COMMAND_GETCLASSRANK, &CVirtualMachineCommands::ExecuteCommandGetClassRank);
    SET_COMMAND(COMMAND_SHOWASALLYONMAP, &CVirtualMachineCommands::ExecuteCommandShowAsAllyOnMap);
    SET_COMMAND(COMMAND_BACKGROUNDDEFAULTSINDEX, &CVirtualMachineCommands::ExecuteCommandGetBackgroundDefaultsIndex);
    SET_COMMAND(COMMAND_GETCREATUREGENDER, &CVirtualMachineCommands::ExecuteCommandGetCreatureGender);
    SET_COMMAND(COMMAND_SETCREATUREGENDER, &CVirtualMachineCommands::ExecuteCommandSetCreatureGender);
    SET_COMMAND(COMMAND_GETCREATURESIZE, NULL);
    SET_COMMAND(COMMAND_SETCREATURESIZE, NULL);
    SET_COMMAND(COMMAND_GETCREATURESPEED, NULL);
    SET_COMMAND(COMMAND_SETCREATURESPEED, NULL);
    SET_COMMAND(COMMAND_GETCREATURERACIALTYPE, &CVirtualMachineCommands::ExecuteCommandGetCreatureRacialType);
    SET_COMMAND(COMMAND_SETCREATURERACIALTYPE, &CVirtualMachineCommands::ExecuteCommandSetCreatureRacialType);
    SET_COMMAND(COMMAND_GETCREATUREAGE, NULL);
    SET_COMMAND(COMMAND_SETCREATUREAGE, NULL);
    SET_COMMAND(COMMAND_SETCREATUREAPPEARANCE, NULL);
    SET_COMMAND(COMMAND_GETNAME, &CVirtualMachineCommands::ExecuteCommandGetName);
    SET_COMMAND(COMMAND_SETNAME, &CVirtualMachineCommands::ExecuteCommandSetName);
    SET_COMMAND(COMMAND_SETLOCNAME, &CVirtualMachineCommands::ExecuteCommandSetLocName);
    SET_COMMAND(COMMAND_GETRANDOMNAME, NULL);
    SET_COMMAND(COMMAND_GETCREATUREGORELEVEL, &CVirtualMachineCommands::ExecuteCommandGetCreatureGoreLevel);
    SET_COMMAND(COMMAND_SETCREATUREGORELEVEL, &CVirtualMachineCommands::ExecuteCommandSetCreatureGoreLevel);
    SET_COMMAND(COMMAND_GETAPPEARANCETYPE, &CVirtualMachineCommands::ExecuteCommandGetAppearanceType);
    SET_COMMAND(COMMAND_SETAPPEARANCETYPE, &CVirtualMachineCommands::ExecuteCommandSetAppearanceType);
    SET_COMMAND(COMMAND_GETITEMHERALDRY, &CVirtualMachineCommands::ExecuteCommandGetItemHeraldry);
    SET_COMMAND(COMMAND_SETITEMHERALDRY, &CVirtualMachineCommands::ExecuteCommandSetItemHeraldry);
    SET_COMMAND(COMMAND_SETCREATUREISGHOST, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_SETCREATUREISSTATUE, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_SETCREATURES_TIME_BEFORE_DECAY, &CVirtualMachineCommands::ExecuteCommandSetCreaturesGlobalMaxTimeBeforeDecay);
    SET_COMMAND(COMMAND_SETBODYBAG_DECAY_DELAY, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_GETAREAPROPERTIES, NULL);
    SET_COMMAND(COMMAND_SETAREAPROPERTIES, NULL);
    SET_COMMAND(COMMAND_GETOBJECTSINAREA, &CVirtualMachineCommands::ExecuteCommandGetObjectsInArea);
    SET_COMMAND(COMMAND_DOAREATRANSITION, &CVirtualMachineCommands::ExecuteCommandDoAreaTransition);
    SET_COMMAND(COMMAND_LINKAREAMINIMAPS, &CVirtualMachineCommands::ExecuteCommandLinkAreaMiniMaps);
    SET_COMMAND(COMMAND_SETSHAREDCHARAREANAME, &CVirtualMachineCommands::ExecuteCommandSetPartyPickerStage);
    SET_COMMAND(COMMAND_GETAREAOFEFFECTCREATOR, NULL);
    SET_COMMAND(COMMAND_GETCLUSTERCENTER, &CVirtualMachineCommands::ExecuteCommandGetClusterCenter);
    SET_COMMAND(COMMAND_GETAOEFLAGS, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETAOEFLAGS, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_ISINAOE, &CVirtualMachineCommands::ExecuteCommandIsInAOE);
    SET_COMMAND(COMMAND_GETCREATURESINAOE, &CVirtualMachineCommands::ExecuteCommandGetObjectsInArea);
    SET_COMMAND(COMMAND_GETABILITIESDUETOAOES, &CVirtualMachineCommands::ExecuteCommandGetAbilitiesDueToAOEs);
    SET_COMMAND(COMMAND_SETINDIVIDUALIMPACTAOEEVENT, &CVirtualMachineCommands::ExecuteCommandSetIndividualImpactAOEEvent);
    SET_COMMAND(COMMAND_GETOPENSTATE, NULL);
    SET_COMMAND(COMMAND_ISUSEABLE, NULL);
    SET_COMMAND(COMMAND_SETUSEABLE, NULL);
    SET_COMMAND(COMMAND_ISCONTAINER, NULL);
    SET_COMMAND(COMMAND_SETCONTAINER, NULL);
    SET_COMMAND(COMMAND_GETPLACEABLESTATE, &CVirtualMachineCommands::ExecuteCommandGetPlaceableState);
    SET_COMMAND(COMMAND_SETPLACEABLESTATE, &CVirtualMachineCommands::ExecuteCommandSetPlaceableState);
    SET_COMMAND(COMMAND_GETTRANSITIONTARGET, NULL);
    SET_COMMAND(COMMAND_SETTRANSITIONTARGET, NULL);
    SET_COMMAND(COMMAND_ISDOORCOMMANDPOSSIBLE, NULL);
    SET_COMMAND(COMMAND_SETPLACEABLEACTIONRESULT, &CVirtualMachineCommands::ExecuteCommandSetPlaceableActionResult);
    SET_COMMAND(COMMAND_GETPLACEABLEACTION, &CVirtualMachineCommands::ExecuteCommandGetPlaceableAction);
    SET_COMMAND(COMMAND_GETPLACEABLEBASETYPE, &CVirtualMachineCommands::ExecuteCommandGetPlaceableBaseType);
    SET_COMMAND(COMMAND_GETPLACEABLEAUTOREMOVEKEY, &CVirtualMachineCommands::ExecuteCommandGetPlaceableAutoRemoveKey);
    SET_COMMAND(COMMAND_GETPLACEABLEKEYREQUIRED, &CVirtualMachineCommands::ExecuteCommandGetPlaceableKeyRequired);
    SET_COMMAND(COMMAND_GETPLACEABLEKEYTAG, &CVirtualMachineCommands::ExecuteCommandGetPlaceableKeyTag);
    SET_COMMAND(COMMAND_GETPLACEABLEPICKLOCKLEVEL, &CVirtualMachineCommands::ExecuteCommandGetPlaceablePickLockLevel);
    SET_COMMAND(COMMAND_GETPLACEABLETREASURERANK, &CVirtualMachineCommands::ExecuteCommandGetPlaceableTreasureRank);
    SET_COMMAND(COMMAND_GETPLACEABLETREASURECATEGORY, &CVirtualMachineCommands::ExecuteCommandGetPlaceableTreasureCategory);
    SET_COMMAND(COMMAND_GETPLACEABLEPOPUPTEXT, &CVirtualMachineCommands::ExecuteCommandGetPlaceablePopupText);
    SET_COMMAND(COMMAND_GETCREATUREBODYBAG, &CVirtualMachineCommands::ExecuteCommandGetCreatureBodyBag);
    SET_COMMAND(COMMAND_GETITEMVALUE, &CVirtualMachineCommands::ExecuteCommandGetItemValue);
    SET_COMMAND(COMMAND_GETITEMTYPE, NULL);
    SET_COMMAND(COMMAND_GETITEMDEFENSEVALUE, NULL);
    SET_COMMAND(COMMAND_ISWEAPONRANGED, NULL);
    SET_COMMAND(COMMAND_ISITEMDROPPABLE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETITEMDROPPABLE, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_ISITEMSTOLEN, NULL);
    SET_COMMAND(COMMAND_SETITEMSTOLEN, NULL);
    SET_COMMAND(COMMAND_GETMAXITEMSTACKSIZE, &CVirtualMachineCommands::ExecuteCommandGetMaxItemStackSize);
    SET_COMMAND(COMMAND_SETMAXITEMSTACKSIZE, NULL);
    SET_COMMAND(COMMAND_GETITEMSTACKSIZE, &CVirtualMachineCommands::ExecuteCommandGetMaxItemStackSize);
    SET_COMMAND(COMMAND_SETITEMSTACKSIZE, &CVirtualMachineCommands::ExecuteCommandSetItemStackSize);
    SET_COMMAND(COMMAND_HASITEMPROPERTY, NULL);
    SET_COMMAND(COMMAND_GETITEMATTACKRATING, &CVirtualMachineCommands::ExecuteCommandGetItemAttackRating);
    SET_COMMAND(COMMAND_GETBASEITEMTYPE, &CVirtualMachineCommands::ExecuteCommandGetBaseItemType);
    SET_COMMAND(COMMAND_GETITEMMATERIALTYPE, &CVirtualMachineCommands::ExecuteCommandGetItemMaterialType);
    SET_COMMAND(COMMAND_SETITEMMATERIALTYPE, &CVirtualMachineCommands::ExecuteCommandSetItemMaterialType);
    SET_COMMAND(COMMAND_GETITEMMATERIALPROGRESSION, &CVirtualMachineCommands::ExecuteCommandGetItemMaterialProgression);
    SET_COMMAND(COMMAND_GETITEMSININVENTORY, &CVirtualMachineCommands::ExecuteCommandGetItemsInInventory);
    SET_COMMAND(COMMAND_GETITEMABILITYID, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETITEMABILITYID, &CVirtualMachineCommands::ExecuteCommandSetItemAbilityId);
    SET_COMMAND(COMMAND_GETITEMSTAT, &CVirtualMachineCommands::ExecuteCommandGetItemStat);
    SET_COMMAND(COMMAND_CANUSEITEM, &CVirtualMachineCommands::ExecuteCommandCanUseItem);
    SET_COMMAND(COMMAND_SETCRREATURECANUSEITEM, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_SETITEMDAMAGED, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_GETITEMDAMAGED, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_ISITEMSTEALABLE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_GETITEMUNIQUE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_GETITEMSUBITEMS, &CVirtualMachineCommands::ExecuteCommandGetItemSubItems);
    SET_COMMAND(COMMAND_ADDITEMSUBITEM, &CVirtualMachineCommands::ExecuteCommandAddItemSubItem);
    SET_COMMAND(COMMAND_REMOVEITEMSUBITEM, &CVirtualMachineCommands::ExecuteCommandRemoveItemSubItem);
    SET_COMMAND(COMMAND_LOADITEMSFROMTEMPLATE, &CVirtualMachineCommands::ExecuteCommandLoadItemsFromTemplate);
    SET_COMMAND(COMMAND_GETITEMEQUIPSLOT, &CVirtualMachineCommands::ExecuteCommandGetItemEquipSlot);
    SET_COMMAND(COMMAND_SETITEMIRREMOVABLE, &CVirtualMachineCommands::ExecuteCommandSetItemIrremovable);
    SET_COMMAND(COMMAND_ISITEMIRREMOVABLE, &CVirtualMachineCommands::ExecuteCommandIsItemIrremovable);
    SET_COMMAND(COMMAND_SETITEMINDESTRUCTIBLE, &CVirtualMachineCommands::ExecuteCommandSetItemIndestructible);
    SET_COMMAND(COMMAND_ISITEMINDESTRUCTIBLE, &CVirtualMachineCommands::ExecuteCommandIsItemIndestructible);
    SET_COMMAND(COMMAND_ADDITEMPROPERTY, &CVirtualMachineCommands::ExecuteCommandAddItemProperty);
    SET_COMMAND(COMMAND_REMOVEITEMPROPERTY, &CVirtualMachineCommands::ExecuteCommandRemoveItemProperty);
    SET_COMMAND(COMMAND_GETITEMPROPERTIES, &CVirtualMachineCommands::ExecuteCommandGetItemProperties);
    SET_COMMAND(COMMAND_GETITEMPROPERTYPOWER, &CVirtualMachineCommands::ExecuteCommandGetItemPropertyPower);
    SET_COMMAND(COMMAND_GETPARTYPOOLLIST, &CVirtualMachineCommands::ExecuteCommandGetPartyPoolList);
    SET_COMMAND(COMMAND_ADDTOPARTY, &CVirtualMachineCommands::ExecuteCommandAddToParty);
    SET_COMMAND(COMMAND_REMOVEFROMPARTY, &CVirtualMachineCommands::ExecuteCommandRemoveFromParty);
    SET_COMMAND(COMMAND_GETPARTYSIZE, &CVirtualMachineCommands::ExecuteCommandGetPartySize);
    SET_COMMAND(COMMAND_GETPARTYLIST, &CVirtualMachineCommands::ExecuteCommandGetPartyList);
    SET_COMMAND(COMMAND_GETFOLLOWERSTATE, &CVirtualMachineCommands::ExecuteCommandGetFollowerState);
    SET_COMMAND(COMMAND_SETFOLLOWERSTATE, &CVirtualMachineCommands::ExecuteCommandSetFollowerState);
    SET_COMMAND(COMMAND_GETFOLLOWERSUBSTATE, &CVirtualMachineCommands::ExecuteCommandGetFollowerSubState);
    SET_COMMAND(COMMAND_SETFOLLOWERSUBSTATE, &CVirtualMachineCommands::ExecuteCommandSetFollowerSubState);
    SET_COMMAND(COMMAND_ISFOLLOWERLOCKED, &CVirtualMachineCommands::ExecuteCommandIsFollowerLocked);
    SET_COMMAND(COMMAND_SETFOLLOWERLOCKED, &CVirtualMachineCommands::ExecuteCommandSetFollowerLocked);
    SET_COMMAND(COMMAND_GETFOLLOWPARTYLEADER, &CVirtualMachineCommands::ExecuteCommandGetFollowPartyLeader);
    SET_COMMAND(COMMAND_SETFOLLOWPARTYLEADER, &CVirtualMachineCommands::ExecuteCommandSetFollowPartyLeader);
    SET_COMMAND(COMMAND_ISFOLLOWER, &CVirtualMachineCommands::ExecuteCommandIsFollower);
    SET_COMMAND(COMMAND_ISCONTROLLED, &CVirtualMachineCommands::ExecuteCommandIsControlled);
    SET_COMMAND(COMMAND_SHOWDEATHSCREEN, &CVirtualMachineCommands::ExecuteCommandShowDeathScreen);
    SET_COMMAND(COMMAND_SETDEATHHINT, &CVirtualMachineCommands::ExecuteCommandSetDeathHint);
    SET_COMMAND(COMMAND_SETLOADHINT, &CVirtualMachineCommands::ExecuteCommandSetLoadHint);
    SET_COMMAND(COMMAND_SETLOADIMAGE, &CVirtualMachineCommands::ExecuteCommandWarning);
    SET_COMMAND(COMMAND_SETCONTROLLABLE, &CVirtualMachineCommands::ExecuteCommandSetControllable);
    SET_COMMAND(COMMAND_SETPRIMARYCONTROLLED, &CVirtualMachineCommands::ExecuteCommandSetPrimaryControlled);
    SET_COMMAND(COMMAND_ADJUSTFOLLOWERAPPROVAL, &CVirtualMachineCommands::ExecuteCommandAdjustFollowerApproval);
    SET_COMMAND(COMMAND_GETFOLLOWERAPPROVAL, &CVirtualMachineCommands::ExecuteCommandGetFollowerApproval);
    SET_COMMAND(COMMAND_SETFOLLOWERAPPROVALENABLED, &CVirtualMachineCommands::ExecuteCommandSetFollowerApprovalEnabled);
    SET_COMMAND(COMMAND_SETFOLLOWERAPPROVALDESCRIPTION, &CVirtualMachineCommands::ExecuteCommandSetFollowerApprovalDescription);
    SET_COMMAND(COMMAND_GETPARTYLEADER, &CVirtualMachineCommands::ExecuteCommandGetPartyLeader);
    SET_COMMAND(COMMAND_SETPARTYLEADER, &CVirtualMachineCommands::ExecuteCommandSetPartyLeader);
    SET_COMMAND(COMMAND_ADDNONPARTYFOLLOWER, &CVirtualMachineCommands::ExecuteCommandAddNonPartyFollower);
    SET_COMMAND(COMMAND_REMOVENONPARTYFOLLOWER, &CVirtualMachineCommands::ExecuteCommandRemoveNonPartyFollower);
    SET_COMMAND(COMMAND_GETFOLLOWERWOULDBELOCATION, &CVirtualMachineCommands::ExecuteCommandGetFollowerWouldBeLocation);
    SET_COMMAND(COMMAND_SETCAMERAZOOM, &CVirtualMachineCommands::ExecuteCommandSetZoomLevel);
    SET_COMMAND(COMMAND_GETPACKAGE, &CVirtualMachineCommands::ExecuteCommandGetPackage);
    SET_COMMAND(COMMAND_GETPACKAGEAI, &CVirtualMachineCommands::ExecuteCommandGetPackageAI);
    SET_COMMAND(COMMAND_ISPARTYAIENABLED, &CVirtualMachineCommands::ExecuteCommandIsPartyAIEnabled);
    SET_COMMAND(COMMAND_GETNUMTACTICS, &CVirtualMachineCommands::ExecuteCommandGetNumTactics);
    SET_COMMAND(COMMAND_SETNUMTACTICS, &CVirtualMachineCommands::ExecuteCommandSetNumTactics);
    SET_COMMAND(COMMAND_ISTACTICENABLED, &CVirtualMachineCommands::ExecuteCommandIsTacticEnabled);
    SET_COMMAND(COMMAND_GETTACTICTARGETTYPE, &CVirtualMachineCommands::ExecuteCommandGetTacticTargetType);
    SET_COMMAND(COMMAND_GETTACTICTARGETOBJECT, &CVirtualMachineCommands::ExecuteCommandGetTacticTargetObject);
    SET_COMMAND(COMMAND_GETTACTICCONDITION, &CVirtualMachineCommands::ExecuteCommandGetTacticCondition);
    SET_COMMAND(COMMAND_GETTACTICCONDITIONOBJECT, &CVirtualMachineCommands::ExecuteCommandGetTacticConditionObject);
    SET_COMMAND(COMMAND_GETTACTICCOMMAND, &CVirtualMachineCommands::ExecuteCommandGetTacticCommand);
    SET_COMMAND(COMMAND_GETTACTICCOMMANDPARAM, &CVirtualMachineCommands::ExecuteCommandGetTacticCommandParam);
    SET_COMMAND(COMMAND_GETTACTICCOMMANDITEM, &CVirtualMachineCommands::ExecuteCommandGetTacticCommandItemTag);
    SET_COMMAND(COMMAND_SETTACTICENTRY, &CVirtualMachineCommands::ExecuteCommandSetTacticEntry);
    SET_COMMAND(COMMAND_GETTACTICPRESETID, &CVirtualMachineCommands::ExecuteCommandGetTacticPresetID);
    SET_COMMAND(COMMAND_SETTACTICPRESETID, &CVirtualMachineCommands::ExecuteCommandSetTacticPresetID);
    SET_COMMAND(COMMAND_ADDTACTICPRESETID, &CVirtualMachineCommands::ExecuteCommandAddTacticPresetID);
    SET_COMMAND(COMMAND_GETITEMINEQUIPSLOT, &CVirtualMachineCommands::ExecuteCommandGetItemInEquipSlot);
    SET_COMMAND(COMMAND_ADDITEMTOINVENTORY, NULL);
    SET_COMMAND(COMMAND_REMOVEITEMFROMINVENTORY, &CVirtualMachineCommands::ExecuteCommandRemoveItem);
    SET_COMMAND(COMMAND_REMOVEITEMSBYTAG, &CVirtualMachineCommands::ExecuteCommandRemoveItemsByTag);
    SET_COMMAND(COMMAND_COUNTITEMSBYTAG, &CVirtualMachineCommands::ExecuteCommandCountItemsByTag);
    SET_COMMAND(COMMAND_ADDGOLD, &CVirtualMachineCommands::ExecuteCommandAddCreatureMoney);
    SET_COMMAND(COMMAND_REMOVEGOLD, NULL);
    SET_COMMAND(COMMAND_GETGOLD, &CVirtualMachineCommands::ExecuteCommandGetCreatureMoney);
    SET_COMMAND(COMMAND_SETGOLD, &CVirtualMachineCommands::ExecuteCommandSetCreatureMoney);
    SET_COMMAND(COMMAND_OPENINVENTORY, &CVirtualMachineCommands::ExecuteCommandOpenInventory);
    SET_COMMAND(COMMAND_GETITEMPOSSESSEDBY, &CVirtualMachineCommands::ExecuteCommandGetItemPossessedBy);
    SET_COMMAND(COMMAND_SWITCHWEAPONSET, &CVirtualMachineCommands::ExecuteCommandSwitchWeaponSet);
    SET_COMMAND(COMMAND_GETACTIVEWEAPONSET, &CVirtualMachineCommands::ExecuteCommandGetActiveWeaponSet);
    SET_COMMAND(COMMAND_EQUIPITEM, &CVirtualMachineCommands::ExecuteCommandEquipItem);
    SET_COMMAND(COMMAND_UNEQUIPITEM, &CVirtualMachineCommands::ExecuteCommandEquipItem);
    SET_COMMAND(COMMAND_GETWEAPONSUNSHEATHEDSTATUS, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETCANCHANGEEQUIPMENT, &CVirtualMachineCommands::ExecuteCommandSetCanChangeEquipment);
    SET_COMMAND(COMMAND_GETMAXINVENTORYSIZE, &CVirtualMachineCommands::ExecuteCommandGetMaxInventorySize);
    SET_COMMAND(COMMAND_SETMAXINVENTORYSIZE, &CVirtualMachineCommands::ExecuteCommandSetMaxInventorySize);
    SET_COMMAND(COMMAND_STOREPARTYINVENTORY, &CVirtualMachineCommands::ExecuteCommandStorePartyInventory);
    SET_COMMAND(COMMAND_STOREFOLLOWERINVENTORY, &CVirtualMachineCommands::ExecuteCommandStoreFollowerInventory);
    SET_COMMAND(COMMAND_RESTOREPARTYINVENTORY, &CVirtualMachineCommands::ExecuteCommandRestorePartyInventory);
    SET_COMMAND(COMMAND_RESTOREFOLLOWERINVENTORY, &CVirtualMachineCommands::ExecuteCommandRestoreFollowerInventory);
    SET_COMMAND(COMMAND_MOVEITEM, &CVirtualMachineCommands::ExecuteCommandMoveItem);
    SET_COMMAND(COMMAND_MOVEALLITEMS, &CVirtualMachineCommands::ExecuteCommandMoveAllItems);
    SET_COMMAND(COMMAND_GETTRAPDETECTIONDIFFICULTY, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETTRAPDETECTIONDIFFICULTY, NULL);
    SET_COMMAND(COMMAND_GETTRAPDISARMDIFFICULTY, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETTRAPDISARMDIFFICULTY, NULL);
    SET_COMMAND(COMMAND_ISTRAPDETECTED, NULL);
    SET_COMMAND(COMMAND_SETTRAPDETECTED, &CVirtualMachineCommands::ExecuteCommandSetTrapDetected);
    SET_COMMAND(COMMAND_ISTRAPDISARMED, NULL);
    SET_COMMAND(COMMAND_SETTRAPDISARMED, NULL);
    SET_COMMAND(COMMAND_ISTRAPPED, NULL);
    SET_COMMAND(COMMAND_SETTRAPPED, NULL);
    SET_COMMAND(COMMAND_ISLOCKED, NULL);
    SET_COMMAND(COMMAND_SETLOCKED, NULL);
    SET_COMMAND(COMMAND_GETUNLOCKDIFFICULTY, NULL);
    SET_COMMAND(COMMAND_SETUNLOCKDIFFICULTY, NULL);
    SET_COMMAND(COMMAND_ISKEYREQUIRED, NULL);
    SET_COMMAND(COMMAND_SETKEYREQUIRED, NULL);
    SET_COMMAND(COMMAND_ISREMOVEKEYAFTERUSE, NULL);
    SET_COMMAND(COMMAND_SETREMOVEKEYAFTERUSE, NULL);
    SET_COMMAND(COMMAND_GETUNLOCKKEYTAG, NULL);
    SET_COMMAND(COMMAND_SETUNLOCKKEYTAG, NULL);
    SET_COMMAND(COMMAND_GETTRAPCREATOR, NULL);
    SET_COMMAND(COMMAND_SETTRAPCREATOR, NULL);
    SET_COMMAND(COMMAND_GETNEARESTOBJECT, &CVirtualMachineCommands::ExecuteCommandGetNearestObject);
    SET_COMMAND(COMMAND_GETNEARESTOBJECTTOLOCATION, &CVirtualMachineCommands::ExecuteCommandGetNearestObject);
    SET_COMMAND(COMMAND_GETNEARESTOBJECTBYTAG, &CVirtualMachineCommands::ExecuteCommandGetNearestObject);
    SET_COMMAND(COMMAND_GETNEARESTOBJECTBYGROUP, &CVirtualMachineCommands::ExecuteCommandGetNearestObject);
    SET_COMMAND(COMMAND_GETNEARESTOBJECTBYHOSTILITY, &CVirtualMachineCommands::ExecuteCommandGetNearestObject);
    SET_COMMAND(COMMAND_GETSINGLENEARESTOBJECTBYTAG, &CVirtualMachineCommands::ExecuteCommandUT_GetNearestObjectByTag);
    SET_COMMAND(COMMAND_ISPERCEIVINGHOSTILE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_ISPARTYPERCEIVINGHOSTILE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_TRIGGERPERCEPTION, &CVirtualMachineCommands::ExecuteCommandTriggerPerception);
    SET_COMMAND(COMMAND_GETPERCEIVEDCREATURELIST, &CVirtualMachineCommands::ExecuteCommandGetPerceivedCreatureList);
    SET_COMMAND(COMMAND_ISPERCEIVING, &CVirtualMachineCommands::ExecuteCommandIsInAOE);
    SET_COMMAND(COMMAND_CLEARPERCEPTIONLIST, &CVirtualMachineCommands::ExecuteCommandClearPerceptionList);
    SET_COMMAND(COMMAND_SPEAKONELINERCONVERSATION, NULL);
    SET_COMMAND(COMMAND_GETPCSPEAKER, &CVirtualMachineCommands::ExecuteCommandGetPCSpeaker);
    SET_COMMAND(COMMAND_GETLASTSPEAKER, NULL);
    SET_COMMAND(COMMAND_BEGINCONVERSATION, &CVirtualMachineCommands::ExecuteCommandBeginConversation);
    SET_COMMAND(COMMAND_SETCUSTOMTOKEN, NULL);
    SET_COMMAND(COMMAND_INCONVERSATION, NULL);
    SET_COMMAND(COMMAND_GETCONVERSATIONENTRYPARAMETER, &CVirtualMachineCommands::ExecuteCommandGetConversationEntryParameter);
    SET_COMMAND(COMMAND_HASCONVERSATION, &CVirtualMachineCommands::ExecuteCommandHasConversation);
    SET_COMMAND(COMMAND_DIALOGISAMBIENT, &CVirtualMachineCommands::ExecuteCommandDialogIsAmbient);
    SET_COMMAND(COMMAND_BEGINSLIDESHOW, &CVirtualMachineCommands::ExecuteCommandBeginSlideshow);
    SET_COMMAND(COMMAND_CLEARAMBIENTDIALOGS, &CVirtualMachineCommands::ExecuteCommandClearAmbientDialogs);
    SET_COMMAND(COMMAND_OPENSTORE, &CVirtualMachineCommands::ExecuteCommandOpenStore);
    SET_COMMAND(COMMAND_STOREGETMONEY, &CVirtualMachineCommands::ExecuteCommandGetStoreMoney);
    SET_COMMAND(COMMAND_STORESETMONEY, &CVirtualMachineCommands::ExecuteCommandGetStoreMoney);
    SET_COMMAND(COMMAND_STOREGETMAXBUYPRICE, &CVirtualMachineCommands::ExecuteCommandGetStoreMaxBuyPrice);
    SET_COMMAND(COMMAND_STORESETMAXBUYPRICE, &CVirtualMachineCommands::ExecuteCommandSetStoreMaxBuyPrice);
    SET_COMMAND(COMMAND_STOREGETMARKUP, &CVirtualMachineCommands::ExecuteCommandGetStoreMarkUp);
    SET_COMMAND(COMMAND_STORESETMARKUP, &CVirtualMachineCommands::ExecuteCommandSetStoreMarkUp);
    SET_COMMAND(COMMAND_STOREGETMARKDOWN, &CVirtualMachineCommands::ExecuteCommandGetStoreMarkUp);
    SET_COMMAND(COMMAND_STORESETMARKDOWN, &CVirtualMachineCommands::ExecuteCommandSetStoreMarkDown);
    SET_COMMAND(COMMAND_OPENITEMUPGRADEGUI, &CVirtualMachineCommands::ExecuteCommandOpenItemUpgradeGUI);
    SET_COMMAND(COMMAND_LOCATION, &CVirtualMachineCommands::ExecuteCommandLocation);
    SET_COMMAND(COMMAND_ISLOCATIONVALID, &CVirtualMachineCommands::ExecuteCommandIsLocationValid);
    SET_COMMAND(COMMAND_ISLOCATIONSAFE, &CVirtualMachineCommands::ExecuteCommandIsLocationSafe);
    SET_COMMAND(COMMAND_GETSAFELOCATION, &CVirtualMachineCommands::ExecuteCommandGetSafeLocation);
    SET_COMMAND(COMMAND_GETLOCATION, &CVirtualMachineCommands::ExecuteCommandGetLocation);
    SET_COMMAND(COMMAND_SETLOCATION, &CVirtualMachineCommands::ExecuteCommandSetLocation);
    SET_COMMAND(COMMAND_GETPOSITIONFROMLOCATION, &CVirtualMachineCommands::ExecuteCommandGetPositionFromLocation);
    SET_COMMAND(COMMAND_SETLOCATIONPOSITION, &CVirtualMachineCommands::ExecuteCommandSetLocationPosition);
    SET_COMMAND(COMMAND_GETAREAFROMLOCATION, &CVirtualMachineCommands::ExecuteCommandGetAreaFromLocation);
    SET_COMMAND(COMMAND_SETLOCATIONAREA, &CVirtualMachineCommands::ExecuteCommandSetLocationArea);
    SET_COMMAND(COMMAND_GETFACINGFROMLOCATION, &CVirtualMachineCommands::ExecuteCommandGetFacingFromLocation);
    SET_COMMAND(COMMAND_SETLOCATIONFACING, &CVirtualMachineCommands::ExecuteCommandSetLocationFacing);
    SET_COMMAND(COMMAND_GETORIENTATIONFROMLOCATION, &CVirtualMachineCommands::ExecuteCommandGetOrientationFromLocation);
    SET_COMMAND(COMMAND_SETLOCATIONORIENTATION, &CVirtualMachineCommands::ExecuteCommandSetLocationOrientation);
    SET_COMMAND(COMMAND_GETGROUPHOSTILITY, &CVirtualMachineCommands::ExecuteCommandGetGroupHostility);
    SET_COMMAND(COMMAND_SETGROUPHOSTILITY, &CVirtualMachineCommands::ExecuteCommandSetGroupHostility);
    SET_COMMAND(COMMAND_ISHOSTILE, &CVirtualMachineCommands::ExecuteCommandIsObjectHostile);
    SET_COMMAND(COMMAND_GETGROUPID, &CVirtualMachineCommands::ExecuteCommandGetGroupId);
    SET_COMMAND(COMMAND_SETGROUPID, &CVirtualMachineCommands::ExecuteCommandSetGroupId);
    SET_COMMAND(COMMAND_SETREACTIONOVERRIDE, &CVirtualMachineCommands::ExecuteCommandSetReactionOverride);
    SET_COMMAND(COMMAND_RESETREACTION, &CVirtualMachineCommands::ExecuteCommandResetReaction);
    SET_COMMAND(COMMAND_SETTEAMID, &CVirtualMachineCommands::ExecuteCommandSetTeamId);
    SET_COMMAND(COMMAND_GETTEAMID, &CVirtualMachineCommands::ExecuteCommandGetTeamId);
    SET_COMMAND(COMMAND_GETTEAM, &CVirtualMachineCommands::ExecuteCommandGetTeam);
    SET_COMMAND(COMMAND_SENDMESSAGETOPLAYER, NULL);
    SET_COMMAND(COMMAND_SENDMESSAGETOPLAYERBYSTRREF, NULL);
    SET_COMMAND(COMMAND_SENDMESSAGETOGM, NULL);
    SET_COMMAND(COMMAND_SENDFEEDBACKTOPLAYER, NULL);
    SET_COMMAND(COMMAND_SENDFEEDBACKTOPLAYERBYSTRREF, NULL);
    SET_COMMAND(COMMAND_PLAYSOUND, &CVirtualMachineCommands::ExecuteCommandPlaySound);
    SET_COMMAND(COMMAND_STOPSOUND, &CVirtualMachineCommands::ExecuteCommandStopSound);
    SET_COMMAND(COMMAND_PLAYSOUNDSET, &CVirtualMachineCommands::ExecuteCommandPlaySoundSet);
    SET_COMMAND(COMMAND_SOUNDOBJECTPLAY, &CVirtualMachineCommands::ExecuteCommandPlaySoundObject);
    SET_COMMAND(COMMAND_SOUNDOBJECTSTOP, &CVirtualMachineCommands::ExecuteCommandStopSoundObject);
    SET_COMMAND(COMMAND_SOUND_NOTUSED1, NULL);
    SET_COMMAND(COMMAND_SOUND_NOTUSED2, NULL);
    SET_COMMAND(COMMAND_PLAYMUSIC, &CVirtualMachineCommands::ExecuteCommandPlayMusic);
    SET_COMMAND(COMMAND_STOPMUSIC, &CVirtualMachineCommands::ExecuteCommandPlayMusic);
    SET_COMMAND(COMMAND_MUSIC_SETINTENSITY, &CVirtualMachineCommands::ExecuteCommandSetMusicIntensity);
    SET_COMMAND(COMMAND_ACTIVATE_SOUND_BY_TAG, &CVirtualMachineCommands::ExecuteCommandActivateSoundByTag);
    SET_COMMAND(COMMAND_SET_MUSIC_VOLUME_STATE_BY_TAG, &CVirtualMachineCommands::ExecuteCommandSetMusicVolumeStateByTag);
    SET_COMMAND(COMMAND_SOUND_NOTUSED5, NULL);
    SET_COMMAND(COMMAND_SOUND_NOTUSED6, NULL);
    SET_COMMAND(COMMAND_SOUND_NOTUSED7, NULL);
    SET_COMMAND(COMMAND_SOUND_NOTUSED8, NULL);
    SET_COMMAND(COMMAND_SOUND_NOTUSED9, NULL);
    SET_COMMAND(COMMAND_SOUND_NOTUSED10, NULL);
    SET_COMMAND(COMMAND_SETSOUNDSET, &CVirtualMachineCommands::ExecuteCommandSetSoundSet);
    SET_COMMAND(COMMAND_SETTIME, NULL);
    SET_COMMAND(COMMAND_GETTIMEHOUR, NULL);
    SET_COMMAND(COMMAND_GETTIMEMINUTE, NULL);
    SET_COMMAND(COMMAND_GETTIMESECOND, NULL);
    SET_COMMAND(COMMAND_GETTIMEMILLISECOND, NULL);
    SET_COMMAND(COMMAND_GETTIMEPLAYEDSECOND, &CVirtualMachineCommands::ExecuteCommandGetPlayTime);
    SET_COMMAND(COMMAND_ISHERO, &CVirtualMachineCommands::ExecuteCommandIsHero);
    SET_COMMAND(COMMAND_ISGM, NULL);
    SET_COMMAND(COMMAND_GETHERO, &CVirtualMachineCommands::ExecuteCommandGetHero);
    SET_COMMAND(COMMAND_GETCONTROLLED, &CVirtualMachineCommands::ExecuteCommandGetMainControlled);
    SET_COMMAND(COMMAND_ISPLAYERVALID, NULL);
    SET_COMMAND(COMMAND_GETPARTY, &CVirtualMachineCommands::ExecuteCommandGetParty);
    SET_COMMAND(COMMAND_GETPLAYERPUBLICCDKEY, NULL);
    SET_COMMAND(COMMAND_GETPLAYERIPADDRESS, NULL);
    SET_COMMAND(COMMAND_GETPLAYERNAME, NULL);
    SET_COMMAND(COMMAND_GETSTARTLOCATION, NULL);
    SET_COMMAND(COMMAND_KICKPLAYER, NULL);
    SET_COMMAND(COMMAND_BANPLAYER, NULL);
    SET_COMMAND(COMMAND_UNBANPLAYER, NULL);
    SET_COMMAND(COMMAND_ENDGAME, NULL);
    SET_COMMAND(COMMAND_AUTOSAVE, &CVirtualMachineCommands::ExecuteCommandDoAutoSave);
    SET_COMMAND(COMMAND_SAVEGAME, NULL);
    SET_COMMAND(COMMAND_EXPORTCHARACTER, NULL);
    SET_COMMAND(COMMAND_EXPORTALLCHARACTERS, NULL);
    SET_COMMAND(COMMAND_EXPLOREAREA, NULL);
    SET_COMMAND(COMMAND_UNEXPLOREAREA, NULL);
    SET_COMMAND(COMMAND_DISABLEMINIMAP, NULL);
    SET_COMMAND(COMMAND_EXPLOREOBJECTRADIUS, NULL);
    SET_COMMAND(COMMAND_UNEXPLOREOBJECTRADIUS, NULL);
    SET_COMMAND(COMMAND_SAVEGAMEPOSTCAMPAIGN, &CVirtualMachineCommands::ExecuteCommandSaveGamePostCampaign);
    SET_COMMAND(COMMAND_SETWORLDMAPGUISTATUS, &CVirtualMachineCommands::ExecuteCommandSetWorldMapGuiStatus);
    SET_COMMAND(COMMAND_SETWORLDMAPLOCATIONSTATUS, &CVirtualMachineCommands::ExecuteCommandSetWorldMapLocationStatus);
    SET_COMMAND(COMMAND_SETWORLDMAPPLAYERLOCATION, &CVirtualMachineCommands::ExecuteCommandSetWorldMapPlayerLocation);
    SET_COMMAND(COMMAND_SETWORLDMAPPRIMARY, &CVirtualMachineCommands::ExecuteCommandSetWorldMapPrimary);
    SET_COMMAND(COMMAND_SETWORLDMAPSECONDARY, &CVirtualMachineCommands::ExecuteCommandSetWorldMapSecondary);
    SET_COMMAND(COMMAND_OPENPRIMARYWORLDMAP, &CVirtualMachineCommands::ExecuteCommandOpenPrimaryWorldMap);
    SET_COMMAND(COMMAND_CLOSEPRIMARYWORLDMAP, &CVirtualMachineCommands::ExecuteCommandClosePrimaryWorldMap);
    SET_COMMAND(COMMAND_OPENFADEMAP, &CVirtualMachineCommands::ExecuteCommandOpenFadeMap);
    SET_COMMAND(COMMAND_REVEALCURRENTMAP, &CVirtualMachineCommands::ExecuteCommandRevealCurrentMap);
    SET_COMMAND(COMMAND_WORLDMAPSTARTTRAVELLING, &CVirtualMachineCommands::ExecuteCommandWorldMapStartTravelling);
    SET_COMMAND(COMMAND_WORLDMAPCOMPLETERANDOMENCOUNTER, &CVirtualMachineCommands::ExecuteCommandWorldMapCompleteRandomEncounter);
    SET_COMMAND(COMMAND_SETWORLDMAPLOCATIONLOCNAME, &CVirtualMachineCommands::ExecuteCommandSetWorldMapLocationLocName);
    SET_COMMAND(COMMAND_GETSPELLTARGETOBJECT, NULL);
    SET_COMMAND(COMMAND_GETSPELLTARGETLOCATION, NULL);
    SET_COMMAND(COMMAND_GETATTACKTARGET, &CVirtualMachineCommands::ExecuteCommandGetAttackTarget);
    SET_COMMAND(COMMAND_SETCOMBATSTATE, &CVirtualMachineCommands::ExecuteCommandSetCombatState);
    SET_COMMAND(COMMAND_GETCOMBATSTATE, &CVirtualMachineCommands::ExecuteCommandGetCombatState);
    SET_COMMAND(COMMAND_SETMODALABILITY, &CVirtualMachineCommands::ExecuteCommandEngine_SetModalAbilityGUI);
    SET_COMMAND(COMMAND_ISMODALABILITYACTIVE, &CVirtualMachineCommands::ExecuteCommandIsModalAbilityActive);
    SET_COMMAND(COMMAND_GETWEAPONATTACKRATING, &CVirtualMachineCommands::ExecuteCommandGetWeaponAttackRating);
    SET_COMMAND(COMMAND_GETWEAPONBASEDAMAGE, &CVirtualMachineCommands::ExecuteCommandGetWeaponAttackRating);
    SET_COMMAND(COMMAND_GETCREATURESTRENGTHMODIFIER, &CVirtualMachineCommands::ExecuteCommandGetWeaponAttackRating);
    SET_COMMAND(COMMAND_GETWEAPONSTRENGTHMODIFIER, &CVirtualMachineCommands::ExecuteCommandGetWeaponAttackRating);
    SET_COMMAND(COMMAND_GETWEAPONARMOURPENETRATION, &CVirtualMachineCommands::ExecuteCommandGetWeaponAttackRating);
    SET_COMMAND(COMMAND_SETATTACKRESULT, &CVirtualMachineCommands::ExecuteCommandSetAttackResult);
    SET_COMMAND(COMMAND_SETABILITYRESULT, &CVirtualMachineCommands::ExecuteCommandSetAbilityResult);
    SET_COMMAND(COMMAND_RETRIEVEATTACKIMPACTDAMAGEEFFECT, &CVirtualMachineCommands::ExecuteCommandGetAttackImpactDamageEffect);
    SET_COMMAND(COMMAND_SPAWNBODYBAG, &CVirtualMachineCommands::ExecuteCommandSpawnBodyBag);
    SET_COMMAND(COMMAND_ENABLEWEAPONTRAIL, &CVirtualMachineCommands::ExecuteCommandEnableWeaponTrail);
    SET_COMMAND(COMMAND_SETCOOLDOWN, &CVirtualMachineCommands::ExecuteCommandSetCooldown);
    SET_COMMAND(COMMAND_GETREMAININGCOOLDOWN, &CVirtualMachineCommands::ExecuteCommandGetRemainingCooldown);
    SET_COMMAND(COMMAND_GETCONDITIONEDABILITIES, &CVirtualMachineCommands::ExecuteCommandGetConditionedAbilities);
    SET_COMMAND(COMMAND_CANUSECONDITIONEDABILITY, &CVirtualMachineCommands::ExecuteCommandCanUseConditionedAbility);
    SET_COMMAND(COMMAND_CLEARABILITYLIST, &CVirtualMachineCommands::ExecuteCommandCharGen_ClearAbilityList);
    SET_COMMAND(COMMAND_GETWEAPONSTYLE, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_GETGAMEMODE, &CVirtualMachineCommands::ExecuteCommandGetGameMode);
    SET_COMMAND(COMMAND_SETGAMEMODE, &CVirtualMachineCommands::ExecuteCommandSetGameMode);
    SET_COMMAND(COMMAND_SHOWSTARTMENU, &CVirtualMachineCommands::ExecuteCommandShowStartMenu);
    SET_COMMAND(COMMAND_TOGGLEGAMEPAUSE, &CVirtualMachineCommands::ExecuteCommandToggleGamePause);
    SET_COMMAND(COMMAND_GETAUTOPAUSECOMBATSTATUS, &CVirtualMachineCommands::ExecuteCommandGetAutoPauseCombatStatus);
    SET_COMMAND(COMMAND_COMMAND, NULL);
    SET_COMMAND(COMMAND_ISCOMMANDVALID, NULL);
    SET_COMMAND(COMMAND_ADDCOMMAND, &CVirtualMachineCommands::ExecuteCommandAddCommand);
    SET_COMMAND(COMMAND_ISCOMMANDPLAYERISSUED, &CVirtualMachineCommands::ExecuteCommandGetCommandIsPlayerIssued);
    SET_COMMAND(COMMAND_REMOVECOMMANDBYINDEX, &CVirtualMachineCommands::ExecuteCommandRemoveCommandByIndex);
    SET_COMMAND(COMMAND_REMOVECOMMAND, &CVirtualMachineCommands::ExecuteCommandRemoveCommand);
    SET_COMMAND(COMMAND_INSERTCOMMAND, NULL);
    SET_COMMAND(COMMAND_CLEARALLCOMMANDS, &CVirtualMachineCommands::ExecuteCommandClearAllCommands);
    SET_COMMAND(COMMAND_GETPREVIOUSCOMMAND, &CVirtualMachineCommands::ExecuteCommandGetPreviousCommand);
    SET_COMMAND(COMMAND_GETCURRENTCOMMAND, &CVirtualMachineCommands::ExecuteCommandGetCurrentCommand);
    SET_COMMAND(COMMAND_CLEARCURRENTCOMMAND, &CVirtualMachineCommands::ExecuteCommandClearCurrentCommand);
    SET_COMMAND(COMMAND_GETCOMMANDBYINDEX, &CVirtualMachineCommands::ExecuteCommandGetCommandByIndex);
    SET_COMMAND(COMMAND_GETCOMMANDQUEUESIZE, &CVirtualMachineCommands::ExecuteCommandGetCommandQueueSize);
    SET_COMMAND(COMMAND_GETCOMMANDTYPE, &CVirtualMachineCommands::ExecuteCommandGetCommandType);
    SET_COMMAND(COMMAND_SETCOMMANDTYPE, NULL);
    SET_COMMAND(COMMAND_GETCOMMANDPRIORITY, &CVirtualMachineCommands::ExecuteCommandGetCommandPriority);
    SET_COMMAND(COMMAND_GETCOMMANDID, NULL);
    SET_COMMAND(COMMAND_GETCOMMANDINT, &CVirtualMachineCommands::ExecuteCommandGetCommandInt);
    SET_COMMAND(COMMAND_SETCOMMANDINT, &CVirtualMachineCommands::ExecuteCommandSetCommandInt);
    SET_COMMAND(COMMAND_GETCOMMANDFLOAT, &CVirtualMachineCommands::ExecuteCommandGetCommandFloat);
    SET_COMMAND(COMMAND_SETCOMMANDFLOAT, &CVirtualMachineCommands::ExecuteCommandSetCommandFloat);
    SET_COMMAND(COMMAND_GETCOMMANDBOOL, NULL);
    SET_COMMAND(COMMAND_SETCOMMANDBOOL, NULL);
    SET_COMMAND(COMMAND_GETCOMMANDOBJECT, &CVirtualMachineCommands::ExecuteCommandGetCommandObject);
    SET_COMMAND(COMMAND_SETCOMMANDOBJECT, &CVirtualMachineCommands::ExecuteCommandSetCommandObject);
    SET_COMMAND(COMMAND_GETCOMMANDSTRING, NULL);
    SET_COMMAND(COMMAND_SETCOMMANDSTRING, NULL);
    SET_COMMAND(COMMAND_GETCOMMANDVECTOR, NULL);
    SET_COMMAND(COMMAND_SETCOMMANDVECTOR, NULL);
    SET_COMMAND(COMMAND_COMMANDRANDOMWALK, NULL);
    SET_COMMAND(COMMAND_COMMANDMOVETOLOCATION, &CVirtualMachineCommands::ExecuteCommandCommandMoveToLocation);
    SET_COMMAND(COMMAND_COMMANDMOVETOMULTILOCATIONS, &CVirtualMachineCommands::ExecuteCommandCommandMoveToMultiLocations);
    SET_COMMAND(COMMAND_COMMANDMOVETOOBJECT, &CVirtualMachineCommands::ExecuteCommandCommandMoveToObject);
    SET_COMMAND(COMMAND_COMMANDMOVEAWAYFROMOBJECT, &CVirtualMachineCommands::ExecuteCommandCommandMoveAwayFromObject);
    SET_COMMAND(COMMAND_COMMANDFLY, &CVirtualMachineCommands::ExecuteCommandCommandFly);
    SET_COMMAND(COMMAND_COMMANDEQUIPITEM, &CVirtualMachineCommands::ExecuteCommandCommandEquipItem);
    SET_COMMAND(COMMAND_COMMANDUNEQUIPITEM, &CVirtualMachineCommands::ExecuteCommandCommandEquipItem);
    SET_COMMAND(COMMAND_COMMANDPICKUPITEM, NULL);
    SET_COMMAND(COMMAND_COMMANDPUTDOWNITEM, NULL);
    SET_COMMAND(COMMAND_COMMANDSHEATHEWEAPONS, &CVirtualMachineCommands::ExecuteCommandCommandSheatheWeapons);
    SET_COMMAND(COMMAND_COMMANDUNSHEATHEWEAPONS, &CVirtualMachineCommands::ExecuteCommandCommandSheatheWeapons);
    SET_COMMAND(COMMAND_COMMANDSWITCHWEAPONSET, &CVirtualMachineCommands::ExecuteCommandCommandSwitchWeaponSet);
    SET_COMMAND(COMMAND_COMMANDATTACK, &CVirtualMachineCommands::ExecuteCommandCommandAttack);
    SET_COMMAND(COMMAND_COMMANDSPEAKSTRING, NULL);
    SET_COMMAND(COMMAND_COMMANDSPEAKSTRINGBYSTRREF, NULL);
    SET_COMMAND(COMMAND_COMMANDPLAYANIMATION, &CVirtualMachineCommands::ExecuteCommandCommandPlayAnimation);
    SET_COMMAND(COMMAND_COMMANDOPENDOOR, NULL);
    SET_COMMAND(COMMAND_COMMANDCLOSEDOOR, NULL);
    SET_COMMAND(COMMAND_COMMANDUNLOCK, NULL);
    SET_COMMAND(COMMAND_COMMANDLOCK, NULL);
    SET_COMMAND(COMMAND_COMMANDCASTSPELLATOBJECT, NULL);
    SET_COMMAND(COMMAND_COMMANDCASTSPELLATLOCATION, NULL);
    SET_COMMAND(COMMAND_COMMANDGIVEITEM, NULL);
    SET_COMMAND(COMMAND_COMMANDTAKEITEM, NULL);
    SET_COMMAND(COMMAND_COMMANDWAIT, &CVirtualMachineCommands::ExecuteCommandCommandWait);
    SET_COMMAND(COMMAND_COMMANDSTARTCONVERSATION, &CVirtualMachineCommands::ExecuteCommandCommandStartConversation);
    SET_COMMAND(COMMAND_COMMANDJUMPTOOBJECT, &CVirtualMachineCommands::ExecuteCommandCommandJumpToObject);
    SET_COMMAND(COMMAND_COMMANDJUMPTOLOCATION, &CVirtualMachineCommands::ExecuteCommandCommandJumpToLocation);
    SET_COMMAND(COMMAND_COMMANDUSEABILITY, &CVirtualMachineCommands::ExecuteCommandCommandUseAbility);
    SET_COMMAND(COMMAND_COMMANDUSESKILL, NULL);
    SET_COMMAND(COMMAND_COMMANDUSEITEM, NULL);
    SET_COMMAND(COMMAND_COMMANDDOFUNCTION, &CVirtualMachineCommands::ExecuteCommandCommandDoFunction);
    SET_COMMAND(COMMAND_COMMANDUSEOBJECT, &CVirtualMachineCommands::ExecuteCommandCommandUseObject);
    SET_COMMAND(COMMAND_COMMANDMOVEAWAYFROMLOCATION, NULL);
    SET_COMMAND(COMMAND_COMMANDFORCEMOVETOLOCATION, NULL);
    SET_COMMAND(COMMAND_COMMANDFORCEMOVETOOBJECT, NULL);
    SET_COMMAND(COMMAND_COMMANDFORCEFOLLOWOBJECT, NULL);
    SET_COMMAND(COMMAND_COMMANDEXAMINE, NULL);
    SET_COMMAND(COMMAND_SETCOMMANDRESULT, &CVirtualMachineCommands::ExecuteCommandSetCommandResult);
    SET_COMMAND(COMMAND_COMMANDDOEVENT, &CVirtualMachineCommands::ExecuteCommandCommandDoEvent);
    SET_COMMAND(COMMAND_COMMANDDEATHBLOW, &CVirtualMachineCommands::ExecuteCommandCommandDeathBlow);
    SET_COMMAND(COMMAND_COMMANDTURN, &CVirtualMachineCommands::ExecuteCommandCommandTurn);
    SET_COMMAND(COMMAND_SETROAMLOCATION, &CVirtualMachineCommands::ExecuteCommandSetRoamLocation);
    SET_COMMAND(COMMAND_SETROAMRADIUS, &CVirtualMachineCommands::ExecuteCommandSetRoamRadius);
    SET_COMMAND(COMMAND_GETROAMLOCATION, &CVirtualMachineCommands::ExecuteCommandGetRoamLocation);
    SET_COMMAND(COMMAND_INTERACTWITHOBJECT, &CVirtualMachineCommands::ExecuteCommandInteractWithObject);
    SET_COMMAND(COMMAND_EFFECT, &CVirtualMachineCommands::ExecuteCommandEffect);
    SET_COMMAND(COMMAND_GETEFFECTVALID, &CVirtualMachineCommands::ExecuteCommandIsEffectValid);
    SET_COMMAND(COMMAND_APPLYEFFECTATLOCATION, &CVirtualMachineCommands::ExecuteCommandEngine_ApplyEffectAtLocation);
    SET_COMMAND(COMMAND_APPLYEFFECTONOBJECT, &CVirtualMachineCommands::ExecuteCommandEngine_ApplyEffectOnObject);
    SET_COMMAND(COMMAND_APPLYEFFECTONPARTY, &CVirtualMachineCommands::ExecuteCommandEngine_ApplyEffectOnParty);
    SET_COMMAND(COMMAND_REMOVEEFFECT, &CVirtualMachineCommands::ExecuteCommandRemoveEffect);
    SET_COMMAND(COMMAND_REMOVEEFFECTSBYPARAMETERS, &CVirtualMachineCommands::ExecuteCommandRemoveEffectsByParameters);
    SET_COMMAND(COMMAND_REMOVEALLEFFECTS, &CVirtualMachineCommands::ExecuteCommandRemoveAllEffects);
    SET_COMMAND(COMMAND_REMOVEEFFECTSBYCREATOR, &CVirtualMachineCommands::ExecuteCommandRemoveEffectsByCreator);
    SET_COMMAND(COMMAND_GETEFFECTTYPE, &CVirtualMachineCommands::ExecuteCommandGetEffectProperty);
    SET_COMMAND(COMMAND_GETEFFECTDURATIONTYPE, &CVirtualMachineCommands::ExecuteCommandGetEffectProperty);
    SET_COMMAND(COMMAND_GETEFFECTCREATOR, &CVirtualMachineCommands::ExecuteCommandGetEffectProperty);
    SET_COMMAND(COMMAND_SETEFFECTCREATOR, &CVirtualMachineCommands::ExecuteCommandSetEffectProperty);
    SET_COMMAND(COMMAND_GETEFFECTID, &CVirtualMachineCommands::ExecuteCommandGetEffectProperty);
    SET_COMMAND(COMMAND_GETEFFECTFLAGS, &CVirtualMachineCommands::ExecuteCommandGetEffectProperty);
    SET_COMMAND(COMMAND_GETEFFECTANIMATION, &CVirtualMachineCommands::ExecuteCommandGetEffectProperty);
    SET_COMMAND(COMMAND_GETEFFECTABILITYID, &CVirtualMachineCommands::ExecuteCommandGetEffectProperty);
    SET_COMMAND(COMMAND_SETEFFECTABILITYID, &CVirtualMachineCommands::ExecuteCommandSetEffectProperty);
    SET_COMMAND(COMMAND_SETEFFECTFLAGS, &CVirtualMachineCommands::ExecuteCommandSetEffectProperty);
    SET_COMMAND(COMMAND_SETEFFECTANIMATION, &CVirtualMachineCommands::ExecuteCommandSetEffectProperty);
    SET_COMMAND(COMMAND_GETCURRENTEFFECT, &CVirtualMachineCommands::ExecuteCommandGetCurrentEffect);
    SET_COMMAND(COMMAND_SETISCURRENTEFFECTVALID, &CVirtualMachineCommands::ExecuteCommandSetIsCurrentEffectValid);
    SET_COMMAND(COMMAND_GETEFFECTINTEGER, &CVirtualMachineCommands::ExecuteCommandGetEffectParameter);
    SET_COMMAND(COMMAND_GETEFFECTFLOAT, &CVirtualMachineCommands::ExecuteCommandGetEffectParameter);
    SET_COMMAND(COMMAND_GETEFFECTOBJECT, &CVirtualMachineCommands::ExecuteCommandGetEffectParameter);
    SET_COMMAND(COMMAND_GETEFFECTSTRING, &CVirtualMachineCommands::ExecuteCommandGetEffectParameter);
    SET_COMMAND(COMMAND_SETEFFECTINTEGER, &CVirtualMachineCommands::ExecuteCommandSetEffectParameter);
    SET_COMMAND(COMMAND_SETEFFECTFLOAT, &CVirtualMachineCommands::ExecuteCommandSetEffectParameter);
    SET_COMMAND(COMMAND_SETEFFECTOBJECT, &CVirtualMachineCommands::ExecuteCommandSetEffectParameter);
    SET_COMMAND(COMMAND_SETEFFECTSTRING, &CVirtualMachineCommands::ExecuteCommandSetEffectParameter);
    SET_COMMAND(COMMAND_GETEFFECTS, &CVirtualMachineCommands::ExecuteCommandGetEffects);
    SET_COMMAND(COMMAND_GETEFFECTSFLAGS, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_GETHASEFFECT, &CVirtualMachineCommands::ExecuteCommandGetEffects);
    SET_COMMAND(COMMAND_GETEFFECTSBYCREATOR, &CVirtualMachineCommands::ExecuteCommandGetEffectsByCreator);
    SET_COMMAND(COMMAND_GETVISUALEFFECTLOCATION, &CVirtualMachineCommands::ExecuteCommandGetVisualEffectLocation);
    SET_COMMAND(COMMAND_SETEFFECTENGINEFLOAT, &CVirtualMachineCommands::ExecuteCommandSetEffectEngineParameter);
    SET_COMMAND(COMMAND_SETEFFECTENGINEINTEGER, &CVirtualMachineCommands::ExecuteCommandSetEffectEngineParameter);
    SET_COMMAND(COMMAND_SETEFFECTENGINEOBJECT, &CVirtualMachineCommands::ExecuteCommandSetEffectEngineParameter);
    SET_COMMAND(COMMAND_SETEFFECTENGINEVECTOR, &CVirtualMachineCommands::ExecuteCommandSetEffectEngineParameter);
    SET_COMMAND(COMMAND_EFFECTAREAOFEFFECT, &CVirtualMachineCommands::ExecuteCommandEffectAreaOfEffect);
    SET_COMMAND(COMMAND_EFFECTVISUALEFFECT, &CVirtualMachineCommands::ExecuteCommandApplyEffectVisualEffect);
    SET_COMMAND(COMMAND_ADDITEMVFX, &CVirtualMachineCommands::ExecuteCommandAddItemVisualEffect);
    SET_COMMAND(COMMAND_GETITEMVFXS, &CVirtualMachineCommands::ExecuteCommandGetItemVisualEffectsIDs);
    SET_COMMAND(COMMAND_REMOVEITEMVFX, &CVirtualMachineCommands::ExecuteCommandRemoveItemVisualEffect);
    SET_COMMAND(COMMAND_REMOVEALLITEMVFXS, &CVirtualMachineCommands::ExecuteCommandRemoveAllItemVisualEffects);
    SET_COMMAND(COMMAND_EFFECTDAMAGE, &CVirtualMachineCommands::ExecuteCommandEffectDamage);
    SET_COMMAND(COMMAND_EFFECTIMPACT, &CVirtualMachineCommands::ExecuteCommandEffectImpact);
    SET_COMMAND(COMMAND_EFFECTMODIFYPROPERTY, &CVirtualMachineCommands::ExecuteCommandEffectModifyProperty);
    SET_COMMAND(COMMAND_SETPHYSICSCONTROLLER, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_EFFECTMODIFYPROPERTYHOSTILE, &CVirtualMachineCommands::ExecuteCommandEffectModifyProperty);
    SET_COMMAND(COMMAND_APPLYEFFECTMODIFYPROPERTY, &CVirtualMachineCommands::ExecuteCommandApplyEffectModifyProperty);
    SET_COMMAND(COMMAND_REMOVEEFFECTMODIFYPROPERTY, &CVirtualMachineCommands::ExecuteCommandApplyEffectModifyProperty);
    SET_COMMAND(COMMAND_LOADCUTSCENE, &CVirtualMachineCommands::ExecuteCommandLoadCutscene);
    SET_COMMAND(COMMAND_PLAYCUTSCENE, &CVirtualMachineCommands::ExecuteCommandPlayCutscene);
    SET_COMMAND(COMMAND_PLAYMOVIE, &CVirtualMachineCommands::ExecuteCommandPlayMovie);
    SET_COMMAND(COMMAND_SETMAPPINSTATE, &CVirtualMachineCommands::ExecuteCommandSetMapPinState);
    SET_COMMAND(COMMAND_GETMAPPINSTATE, &CVirtualMachineCommands::ExecuteCommandGetMapPinState);
    SET_COMMAND(COMMAND_GETPARTYPLOTFLAG, &CVirtualMachineCommands::ExecuteCommandGetPartyPlotFlag);
    SET_COMMAND(COMMAND_SETPARTYPLOTFLAG, &CVirtualMachineCommands::ExecuteCommandSetPartyPlotFlag);
    SET_COMMAND(COMMAND_GETPARTYPLOTVAR, &CVirtualMachineCommands::ExecuteCommandGetPartyPlotFlag);
    SET_COMMAND(COMMAND_SETPARTYPLOTVAR, &CVirtualMachineCommands::ExecuteCommandSetPartyPlotFlag);
    SET_COMMAND(COMMAND_GETPLOTRESREF, &CVirtualMachineCommands::ExecuteCommandGetPlotResRef);
    SET_COMMAND(COMMAND_GETPLOTGUID, &CVirtualMachineCommands::ExecuteCommandGetPlotGUID);
    SET_COMMAND(COMMAND_GETPLOTFLAGNAME, &CVirtualMachineCommands::ExecuteCommandGetPlotFlagName);
    SET_COMMAND(COMMAND_GETPLOTREWARDID, &CVirtualMachineCommands::ExecuteCommandGetPlotFlagRewardId);
    SET_COMMAND(COMMAND_SETSTORYPLOT, &CVirtualMachineCommands::ExecuteCommandSetStoryPlot);
    SET_COMMAND(COMMAND_SETPLOTGIVER, &CVirtualMachineCommands::ExecuteCommandSetPlotGiver);
    SET_COMMAND(COMMAND_GETPLOTSUMMARY, &CVirtualMachineCommands::ExecuteCommandGetPlotSummary);
    SET_COMMAND(COMMAND_GETPLOTENTRY2DA, NULL);
    SET_COMMAND(COMMAND_GETPLOTNAME, &CVirtualMachineCommands::ExecuteCommandGetPlotEntryName);
    SET_COMMAND(COMMAND_GETPLOTPRIORITY, NULL);
    SET_COMMAND(COMMAND_CLOSEQUESTGROUP, &CVirtualMachineCommands::ExecuteCommandCloseQuestGroup);
    SET_COMMAND(COMMAND_REMOVEQUEST, &CVirtualMachineCommands::ExecuteCommandRemoveQuest);
    SET_COMMAND(COMMAND_GETARRAYSIZE, &CVirtualMachineCommands::ExecuteCommandGetArraySize);
    SET_COMMAND(COMMAND_DISPLAYPORTRAITMESSAGE, &CVirtualMachineCommands::ExecuteCommandDisplayPortraitMessage);
    SET_COMMAND(COMMAND_DISPLAYFLOATYMESSAGE, &CVirtualMachineCommands::ExecuteCommandDisplayFloatyMessage);
    SET_COMMAND(COMMAND_SIGNALDAMAGE, &CVirtualMachineCommands::ExecuteCommandSignalDamage);
    SET_COMMAND(COMMAND_STARTCHARGEN, &CVirtualMachineCommands::ExecuteCommandStartCharGen);
    SET_COMMAND(COMMAND_PRELOADCHARGEN, &CVirtualMachineCommands::ExecuteCommandPreloadCharGen);
    SET_COMMAND(COMMAND_DISPLAYSTATUSMESSAGE, &CVirtualMachineCommands::ExecuteCommandDisplayStatusMessage);
    SET_COMMAND(COMMAND_SETQUICKSLOT, &CVirtualMachineCommands::ExecuteCommandSetQuickslot);
    SET_COMMAND(COMMAND_GETQUICKSLOT, &CVirtualMachineCommands::ExecuteCommandGetQuickslot);
    SET_COMMAND(COMMAND_SETQUICKSLOTBAR, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_LOCKQUICKSLOTBAR, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_SHOWFLOATYICON, &CVirtualMachineCommands::ExecuteCommandShowFloatyIcon);
    SET_COMMAND(COMMAND_SETCANLEVELUP, &CVirtualMachineCommands::ExecuteCommandSetCanLevelUp);
    SET_COMMAND(COMMAND_GETCANLEVELUP, &CVirtualMachineCommands::ExecuteCommandGetCanLevelUp);
    SET_COMMAND(COMMAND_SETAUTOLEVELUP, &CVirtualMachineCommands::ExecuteCommandSetAutoLevelUp);
    SET_COMMAND(COMMAND_GETAUTOLEVELUP, &CVirtualMachineCommands::ExecuteCommandGetAutoLevelUp);
    SET_COMMAND(COMMAND_GETMAXLEVEL, &CVirtualMachineCommands::ExecuteCommandGetMaxLevel);
    SET_COMMAND(COMMAND_CLEARPROPERTIES, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_OPENCHANTERSGUI, &CVirtualMachineCommands::ExecuteCommandShowChantersGUI);
    SET_COMMAND(COMMAND_SHOWGENERALSCOREBOARDGUI, &CVirtualMachineCommands::ExecuteCommandShowGeneralScoreboardGUI);
    SET_COMMAND(COMMAND_SHOWCHAMPIONSHIPSCOREBOARDGUI, &CVirtualMachineCommands::ExecuteCommandShowChampionshipScoreboardGUI);
    SET_COMMAND(COMMAND_SHOWTOURNAMENTSCOREBOARDGUI, &CVirtualMachineCommands::ExecuteCommandShowTournamentScoreboardGUI);
    SET_COMMAND(COMMAND_ADDGENERALSCOREBOARDENTRY, &CVirtualMachineCommands::ExecuteCommandAddGeneralScoreboardEntry);
    SET_COMMAND(COMMAND_SETCHAMPIONSHIPSCOREBOARDENTRY, &CVirtualMachineCommands::ExecuteCommandSetChampionshipScoreboardEntry);
    SET_COMMAND(COMMAND_SETTOURNAMENTSCOREBOARDENTRY, &CVirtualMachineCommands::ExecuteCommandSetTournamentScoreboardEntry);
    SET_COMMAND(COMMAND_SHOWPARTYPICKERGUI, &CVirtualMachineCommands::ExecuteCommandShowPartyPickerGUI);
    SET_COMMAND(COMMAND_SETPARTYPICKERGUISTATUS, &CVirtualMachineCommands::ExecuteCommandSetPartyPickerGUIStatus);
    SET_COMMAND(COMMAND_GETPARTYPICKERGUISTATUS, &CVirtualMachineCommands::ExecuteCommandGetPartyPickerGUIStatus);
    SET_COMMAND(COMMAND_SHOWTUTORIAL, &CVirtualMachineCommands::ExecuteCommandShowTutorial);
    SET_COMMAND(COMMAND_SETTRAININGMODE, &CVirtualMachineCommands::ExecuteCommandSetTrainingMode);
    SET_COMMAND(COMMAND_BEGINTRAININGSTEP, &CVirtualMachineCommands::ExecuteCommandBeginTrainingStep);
    SET_COMMAND(COMMAND_SHOWPOPUP, &CVirtualMachineCommands::ExecuteCommandShowPopup);
    SET_COMMAND(COMMAND_SHOWCRAFTINGGUI, &CVirtualMachineCommands::ExecuteCommandShowCraftingGUI);
    SET_COMMAND(COMMAND_SHOWSPECUNLOCKEDNOTIFICATION, &CVirtualMachineCommands::ExecuteCommandShowSpecUnlockedNotification);
    SET_COMMAND(COMMAND_SHOWAREAUNLOCKEDNOTIFICATION, &CVirtualMachineCommands::ExecuteCommandShowAreaUnlockedNotification);
    SET_COMMAND(COMMAND_SETGAMECOMPLETIONPERCENTAGE, &CVirtualMachineCommands::ExecuteCommandSetGameCompletionPercentage);
    SET_COMMAND(COMMAND_HIGHLIGHTGUIELEMENT, &CVirtualMachineCommands::ExecuteCommandHighlightGuiElement);
    SET_COMMAND(COMMAND_REQUESTTARGET, &CVirtualMachineCommands::ExecuteCommandRequestTarget);
    SET_COMMAND(COMMAND_SETATMOSPHERE, &CVirtualMachineCommands::ExecuteCommandSetAtmosphere);
    SET_COMMAND(COMMAND_SETATMOSPHERE_RGB, &CVirtualMachineCommands::ExecuteCommandSetAtmosphereRGB);
    SET_COMMAND(COMMAND_RESETATMOSPHERE, &CVirtualMachineCommands::ExecuteCommandResetAtmosphere);
    SET_COMMAND(COMMAND_FB_SETEFFECTRESOURCE, &CVirtualMachineCommands::ExecuteCommandFB_SetEffectResource);
    SET_COMMAND(COMMAND_FB_SETEFFECTENABLED, &CVirtualMachineCommands::ExecuteCommandFB_SetEffectEnabled);
    SET_COMMAND(COMMAND_SETLOOKATENABLED, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_SETSTEALTHENABLED, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_GETSTEALTHENABLED, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_READINIENTRY, &CVirtualMachineCommands::ExecuteCommandReadIniEntry);
    SET_COMMAND(COMMAND_GETPLATFORM, &CVirtualMachineCommands::ExecuteCommandGetPlatform);
    SET_COMMAND(COMMAND_SETCHEATUSEDFLAG, &CVirtualMachineCommands::ExecuteCommandSetCheatUsedFlag);
    SET_COMMAND(COMMAND_SHOWALLCODEXENTRIES, &CVirtualMachineCommands::ExecuteCommandShowAllCodexEntries);
    SET_COMMAND(COMMAND_ISPACKAGELOADED, &CVirtualMachineCommands::ExecuteCommandIsPackageLoaded);
    SET_COMMAND(COMMAND_SETCREATURECANBETRACKED, &CVirtualMachineCommands::ExecuteCommandSetObjectInteractive);
    SET_COMMAND(COMMAND_GETCREATURECANBETRACKED, &CVirtualMachineCommands::ExecuteCommandGetObjectActive);
    SET_COMMAND(COMMAND_SETPLOTACTIONSET, &CVirtualMachineCommands::ExecuteCommandSetPlotActionSet);
    SET_COMMAND(COMMAND_SETPLOTACTIONSENABLED, &CVirtualMachineCommands::ExecuteCommandSetPlotActionsEnabled);
    SET_COMMAND(COMMAND_SETPLOTACTIONSTATE, &CVirtualMachineCommands::ExecuteCommandSetPlotActionState);
    SET_COMMAND(COMMAND_GETPLOTACTIONSTATE, &CVirtualMachineCommands::ExecuteCommandGetPlotActionState);
    SET_COMMAND(COMMAND_SETPLOTACTIONCOUNT, &CVirtualMachineCommands::ExecuteCommandSetPlotActionCount);
    SET_COMMAND(COMMAND_GETPLOTACTIONCOUNT, &CVirtualMachineCommands::ExecuteCommandGetPlotActionCount);
    SET_COMMAND(COMMAND_SETPLOTACTIONCOOLDOWN, &CVirtualMachineCommands::ExecuteCommandSetPlotActionCooldown);
    SET_COMMAND(COMMAND_DEBUGSENDRAWINPUTEVENT, &CVirtualMachineCommands::ExecuteCommandDEBUG_SendRawInputEvent);
    SET_COMMAND(COMMAND_DEBUGSETCURSORPOSITION, &CVirtualMachineCommands::ExecuteCommandDEBUG_SetCursorPosition);
    SET_COMMAND(COMMAND_GETAUTOLEVELFOLLOWERS, &CVirtualMachineCommands::ExecuteCommandGetAutoLevelFollowers);
    SET_COMMAND(COMMAND_GETSHOWSPECIALMOVEFLOATIES, &CVirtualMachineCommands::ExecuteCommandGetShowSpecialMoveFloaties);
    SET_COMMAND(COMMAND_INITHEARTBEAT, &CVirtualMachineCommands::ExecuteCommandInitHeartbeat);
    SET_COMMAND(COMMAND_ENDHEARTBEAT, &CVirtualMachineCommands::ExecuteCommandEndHeartbeat);
    SET_COMMAND(COMMAND_UNLOCKACHIEVEMENT, &CVirtualMachineCommands::ExecuteCommandUnlockAchievement);
    SET_COMMAND(COMMAND_UNLOCKACHIEVEMENTBYID, &CVirtualMachineCommands::ExecuteCommandUnlockAchievement);
    SET_COMMAND(COMMAND_GETHASACHIEVEMENT, &CVirtualMachineCommands::ExecuteCommandGetHasAchievement);
    SET_COMMAND(COMMAND_GETHASACHIEVEMENTBYID, &CVirtualMachineCommands::ExecuteCommandGetHasAchievement);
    SET_COMMAND(COMMAND_GETACHIEVEMENTCOUNT, &CVirtualMachineCommands::ExecuteCommandGetAchievementCountByID);
    SET_COMMAND(COMMAND_INCREMENTACHIEVEMENTCOUNT, &CVirtualMachineCommands::ExecuteCommandIncrementAchievementCountByID);
    SET_COMMAND(COMMAND_UPDATESTAT, &CVirtualMachineCommands::ExecuteCommandUpdateOnlineStatistic);
    SET_COMMAND(COMMAND_GETSTAT, &CVirtualMachineCommands::ExecuteCommandGetOnlineStatistic);
    SET_COMMAND(COMMAND_SENDTELEMTRY, &CVirtualMachineCommands::ExecuteCommandSendOnlineTelemetry);
    SET_COMMAND(COMMAND_UPLOADSCREENSHOT, &CVirtualMachineCommands::ExecuteCommandSendOnlineScreenShot);
    SET_COMMAND(COMMAND_LOGSTORYEVENT, &CVirtualMachineCommands::ExecuteCommandLogStoryEvent);
    SET_COMMAND(COMMAND_GETPRCENABLED, &CVirtualMachineCommands::ExecuteCommandGetPRCEnabled);
    SET_COMMAND(COMMAND_BUYDOWNLOAD, &CVirtualMachineCommands::ExecuteCommandBuyDownload);
    SET_COMMAND(COMMAND_ISPRCAVAILABLE, &CVirtualMachineCommands::ExecuteCommandIsPRCAvailable);
    SET_COMMAND(COMMAND_OPENJOURNALPRCTAB, &CVirtualMachineCommands::ExecuteCommandOpenJournalPRCTab);
    SET_COMMAND(COMMAND_ISPRC, &CVirtualMachineCommands::ExecuteCommandIsPRC);
}

// PC 0x0064DF50
int CVirtualMachineCommands::ExecuteCommandPrintInteger(int nCommandId, int nParameters)
{
    int nValue;
    BOOL bPrintToLog;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E0F0
int CVirtualMachineCommands::ExecuteCommandPrintString(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    BOOL bPrintToLog;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E1A0
int CVirtualMachineCommands::ExecuteCommandPrintObject(int nCommandId, int nParameters)
{
    unsigned long oidValue;
    BOOL bPrintToLog;
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E1F0
int CVirtualMachineCommands::ExecuteCommandPrintVector(int nCommandId, int nParameters)
{
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    BOOL bPrintToLog;
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E960
int CVirtualMachineCommands::ExecuteCommandGetLowResTimer(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(ECBase::GetTickCount()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EAB0
int CVirtualMachineCommands::ExecuteCommandRandom(int nCommandId, int nParameters)
{
    int nMaxInteger;
    int nRandom = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nMaxInteger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nMaxInteger != 0)
    {
        nRandom = Utilities::GetRandom()->Rand() % nMaxInteger;
        if (nMaxInteger < 0)
        {
            nRandom = -nRandom;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nRandom))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EB80
int CVirtualMachineCommands::ExecuteCommandAbs(int nCommandId, int nParameters)
{
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(abs(nValue)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EBD0
int CVirtualMachineCommands::ExecuteCommandFabs(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = fabs(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EC30
int CVirtualMachineCommands::ExecuteCommandCos(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = cos(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EC90
int CVirtualMachineCommands::ExecuteCommandSin(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = sin(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064ECF0
int CVirtualMachineCommands::ExecuteCommandTan(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = tan(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064ED50
int CVirtualMachineCommands::ExecuteCommandAcos(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = acos(fValue);
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EDB0
int CVirtualMachineCommands::ExecuteCommandAsin(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = asin(fValue * (PI / 180.0f));
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EE20
int CVirtualMachineCommands::ExecuteCommandAtan(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = atan(fValue * (PI / 180.0f));
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EE90
int CVirtualMachineCommands::ExecuteCommandLog(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = 0.0f;
    if (fValue > 0.0f)
    {
        fResult = log(fValue);
    }
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064EFA0
int CVirtualMachineCommands::ExecuteCommandSqrt(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = fValue > 0.0f ? sqrt(fValue) : 0.0f;
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F010
int CVirtualMachineCommands::ExecuteCommandIsVectorEmpty(int nCommandId, int nParameters)
{
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bEmpty = FALSE;
    if (vValue.x == 0.0f && vValue.y == 0.0f && vValue.z == 0.0f)
    {
        bEmpty = TRUE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bEmpty))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F0A0
int CVirtualMachineCommands::ExecuteCommandVector(int nCommandId, int nParameters)
{
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopFloat(&vValue.x))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&vValue.y))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&vValue.z))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushVector(vValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F120
int CVirtualMachineCommands::ExecuteCommandGetVectorMagnitude(int nCommandId, int nParameters)
{
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fMagnitude = sqrtf(vValue.x * vValue.x + vValue.y * vValue.y + vValue.z * vValue.z);
    if (!g_pVirtualMachine->StackPushFloat(fMagnitude))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F3A0
int CVirtualMachineCommands::ExecuteCommandIntToFloat(int nCommandId, int nParameters)
{
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = (float)nValue;
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F3F0
int CVirtualMachineCommands::ExecuteCommandFloatToInt(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger((int)fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FD70
int CVirtualMachineCommands::ExecuteCommandFeetToMeters(int nCommandId, int nParameters)
{
    float fFeet;
    if (!g_pVirtualMachine->StackPopFloat(&fFeet))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushFloat(fFeet * 0.3048f))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FDD0
int CVirtualMachineCommands::ExecuteCommandYardsToMeters(int nCommandId, int nParameters)
{
    float fYards;
    if (!g_pVirtualMachine->StackPopFloat(&fYards))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushFloat(fYards * 0.9114f))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E250
int CVirtualMachineCommands::ExecuteCommandPrintToLogAndFlush(int nCommandId, int nParameters)
{
    ECBase::ECString* psMessage;
    if (!g_pVirtualMachine->StackPeekString(&psMessage, 0))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pVirtualMachine->StackPopElements(1);
    return VM_SUCCESS;
}

// PC 0x0064EF00
int CVirtualMachineCommands::ExecuteCommandPow(int nCommandId, int nParameters)
{
    float fBase;
    float fExponent;
    if (!g_pVirtualMachine->StackPopFloat(&fBase))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fExponent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fResult = fBase != 0.0f || fExponent >= 0.0f ? pow(fBase, fExponent) : 0.0f;
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F1B0
int CVirtualMachineCommands::ExecuteCommandGetVectorNormalize(int nCommandId, int nParameters)
{
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    Math::Vector3f vResult(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (vValue.x != 0.0f && vValue.y != 0.0f && vValue.z != 0.0f)
    {
        vResult = Math::Vector3f::Normalize(vValue);
    }
    if (!g_pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F260
int CVirtualMachineCommands::ExecuteCommandAngleToVector(int nCommandId, int nParameters)
{
    Math::Vector3f vResult(0.0f, 0.0f, 0.0f);
    float fAngle;
    if (!g_pVirtualMachine->StackPopFloat(&fAngle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fSin;
    float fCos;
    SinCos(-fAngle * (PI / 180.0f), &fSin, &fCos);
    vResult = Math::Vector3f(fSin, fCos, 0.0f);
    if (!g_pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F310
int CVirtualMachineCommands::ExecuteCommandVectorToAngle(int nCommandId, int nParameters)
{
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vValue = Math::Vector3f::Normalize(vValue);
    float fAngle = Math::Vector3f::GetFacing(vValue);
    if (!g_pVirtualMachine->StackPushFloat(fAngle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F440
int CVirtualMachineCommands::ExecuteCommandIntToString(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = nValue;
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F510
int CVirtualMachineCommands::ExecuteCommandHexStringToInt(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(sValue.AsINT()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F7C0
int CVirtualMachineCommands::ExecuteCommandStringToFloat(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = sValue.AsFLOAT();
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F890
int CVirtualMachineCommands::ExecuteCommandObjectToString(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    unsigned long oidValue;
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult.Format(L"%d", oidValue);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064F9D0
int CVirtualMachineCommands::ExecuteCommandVectorToString(int nCommandId, int nParameters)
{
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopVector(&vValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult.Format(L"%f %f %f", vValue.x, vValue.y, vValue.z);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FAD0
int CVirtualMachineCommands::ExecuteCommandStringToVector(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    Math::Vector3f vResult(0.0f, 0.0f, 0.0f);
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sValue.Format(L"%f %f %f", &vResult.x, &vResult.y, &vResult.z);
    if (!g_pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FBC0
int CVirtualMachineCommands::ExecuteCommandIntToHexString(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult.Format(L"0x%08x", nValue);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FCA0
int CVirtualMachineCommands::ExecuteCommandIntToChar(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    int nValue;
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = (char)nValue;
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FE30
int CVirtualMachineCommands::ExecuteCommandStringUpperCase(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sValue.UpperCase(sResult);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064FF30
int CVirtualMachineCommands::ExecuteCommandStringLowerCase(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sValue.LowerCase(sResult);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650030
int CVirtualMachineCommands::ExecuteCommandStringRight(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    int nCount;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sValue.Right(nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650170
int CVirtualMachineCommands::ExecuteCommandStringLeft(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    int nCount;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sValue.Left(nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006502B0
int CVirtualMachineCommands::ExecuteCommandInsertString(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    ECBase::ECString sDestination;
    int nPosition;
    if (!g_pVirtualMachine->StackPopString(&sDestination))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sDestination.Insert(sString, nPosition);
    if (!g_pVirtualMachine->StackPushString(sDestination))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006503F0
int CVirtualMachineCommands::ExecuteCommandSubString(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sResult;
    int nStart;
    int nCount;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStart))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sValue.SubString(nStart, nCount);
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650550
int CVirtualMachineCommands::ExecuteCommandFindSubString(int nCommandId, int nParameters)
{
    ECBase::ECString sValue;
    ECBase::ECString sSubString;
    int nStart;
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sSubString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStart))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(sValue.Find(sSubString, nStart)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650680
int CVirtualMachineCommands::ExecuteCommandGetStringByStringId(int nCommandId, int nParameters)
{
    int nStringId = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nStringId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    TlkString lsString(nStringId);
    if (!g_pVirtualMachine->StackPushString(lsString.GetString()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00652860
CVirtualMachineCommands::~CVirtualMachineCommands()
{
    if (m_pCommands != NULL)
    {
        delete m_pCommands;
        m_pCommands = NULL;
    }
}

// PC 0x00651240
int CVirtualMachineCommands::ExecuteCommandPlayCutscene(int nCommandId, int nParameters)
{
    unsigned long oidCutscene = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCutscene))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651610
int CVirtualMachineCommands::ExecuteCommandGetParty(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushObject(VM_OBJECT_INVALID))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651780
int CVirtualMachineCommands::ExecuteCommandShowTutorial(int nCommandId, int nParameters)
{
    int nTutorial = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nTutorial))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651AB0
int CVirtualMachineCommands::ExecuteCommandGetPlatform(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(PLATFORM_PC))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00653C30
int CVirtualMachineCommands::ExecuteCommandGetDebugHelpersEnabled(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(FALSE))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654CB0
int CVirtualMachineCommands::ExecuteCommandGetGameDifficulty(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrDifficultyLevel.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654CE0
int CVirtualMachineCommands::ExecuteCommandGetGraphicsDetailLevel(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrGraphicsDetailLevel.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654D40
int CVirtualMachineCommands::ExecuteCommandGetCurrentScriptName(int nCommandId, int nParameters)
{
    ECBase::ECString& sScriptName = g_pVirtualMachine->m_aScripts[g_pVirtualMachine->GetRecursionLevel()].m_sName;
    if (!g_pVirtualMachine->StackPushString(sScriptName))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00650740
int CVirtualMachineCommands::ExecuteCommandGetEventInteger(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nValue = -1;
    if (pEvent != NULL)
    {
        nValue = pEvent->GetInteger(nIndex);
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006507C0
int CVirtualMachineCommands::ExecuteCommandSetEventInteger(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    int nValue;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        pEvent->SetInteger(nIndex, nValue);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650860
int CVirtualMachineCommands::ExecuteCommandGetEventFloat(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = pEvent->GetFloat(nIndex);
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006508F0
int CVirtualMachineCommands::ExecuteCommandSetEventFloat(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    float fValue;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pEvent->SetFloat(nIndex, fValue);
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650990
int CVirtualMachineCommands::ExecuteCommandGetEventObject(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushObject(pEvent->GetObjectID(nIndex)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650A10
int CVirtualMachineCommands::ExecuteCommandSetEventObject(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nIndex;
    unsigned long oidValue;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pEvent->SetObjectID(nIndex, oidValue);
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006581B0
int CVirtualMachineCommands::ExecuteCommandIsEventValid(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bValid = FALSE;
    if (pEvent != NULL && pEvent->m_nEventType != 0)
    {
        bValid = TRUE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bValid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006582A0
int CVirtualMachineCommands::ExecuteCommandGetEventCreator(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent = NULL;
    unsigned long oidCreator = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        oidCreator = pEvent->m_nCaller;
    }
    if (!g_pVirtualMachine->StackPushObject(oidCreator))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00658310
int CVirtualMachineCommands::ExecuteCommandSetEventCreator(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    unsigned long oidCreator;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidCreator))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        pEvent->m_nCaller = oidCreator;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00658390
int CVirtualMachineCommands::ExecuteCommandGetEventType(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nEventType = 0;
    if (pEvent != NULL)
    {
        nEventType = pEvent->m_nEventType;
    }
    if (!g_pVirtualMachine->StackPushInteger(nEventType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x006583F0
int CVirtualMachineCommands::ExecuteCommandSetEventType(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    int nEventType;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nEventType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        pEvent->m_nEventType = nEventType;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00650F90
int CVirtualMachineCommands::ExecuteCommandGetAreaFromLocation(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidArea = pLocation->m_oidArea;
    if (!g_pVirtualMachine->StackPushObject(oidArea))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x00651000
int CVirtualMachineCommands::ExecuteCommandSetLocationArea(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation = NULL;
    unsigned long oidArea;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pLocation->m_oidArea = oidArea;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065E520
int CVirtualMachineCommands::ExecuteCommandGetAutoPauseCombatStatus(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrAutoPauseCombat.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661870
int CVirtualMachineCommands::ExecuteCommandGetPCSpeaker(int nCommandId, int nParameters)
{
    unsigned long oidSpeaker = VM_OBJECT_INVALID;
    if (m_bValidObject == TRUE)
    {
        oidSpeaker = g_pAppManager->GetPlayerCreatureId();
    }
    if (!g_pVirtualMachine->StackPushObject(oidSpeaker))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666340
int CVirtualMachineCommands::ExecuteCommandGetShowSpecialMoveFloaties(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrShowSpecialMoveFloaties.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666B10
int CVirtualMachineCommands::ExecuteCommandGetGamePlotAssist(int nCommandId, int nParameters)
{
    if (!g_pVirtualMachine->StackPushInteger(g_pClientOptions->m_attrPlotAssist.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660A20
int CVirtualMachineCommands::ExecuteCommandIsHero(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bHero = FALSE;
    CCObject* pObject = g_pAppManager->GetObjectById(oidCreature);
    if (pObject != NULL && pObject->AsCreature() != NULL && pObject->AsCreature()->m_bIsHero == TRUE)
    {
        bHero = TRUE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bHero))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666450
int CVirtualMachineCommands::ExecuteCommandIsHumanoid(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bool bHumanoid = false;
    CCObject* pObject = g_pAppManager->GetObjectById(oidCreature);
    if (pObject != NULL && pObject->AsCreature() != NULL && pObject->AsCreature()->IsHumanoid())
    {
        bHumanoid = true;
    }
    if (!g_pVirtualMachine->StackPushInteger(bHumanoid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00652890
void CVirtualMachineCommands::ReportError(ECBase::ECString& sError, int nError)
{
    ECBase::ECString sMessage;
    ECBase::ECString sTag;
    CCObject* pObject = g_pAppManager->GetObjectById(m_oidObject);
    if (pObject != NULL)
    {
        sTag = pObject->m_sTag;
    }
}

// PC 0x00659030
int CVirtualMachineCommands::ExecuteCommandGetEventTarget(int nCommandId, int nParameters)
{
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidTarget = pEvent->m_nTarget;
    if (!g_pVirtualMachine->StackPushObject(oidTarget))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00659B10
int CVirtualMachineCommands::ExecuteCommandIsPlot(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bool bPlot = false;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bPlot = pObject->m_bPlot;
    }
    if (!g_pVirtualMachine->StackPushInteger(bPlot))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A3A0
int CVirtualMachineCommands::ExecuteCommandIsDead(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bDead = FALSE;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bDead = pObject->IsDead();
    }
    if (!g_pVirtualMachine->StackPushInteger(bDead))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660C90
int CVirtualMachineCommands::ExecuteCommandIsControlled(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bControlled = g_pAppManager->GetParty()->IsMemberId(oidCreature);
    if (!g_pVirtualMachine->StackPushInteger(bControlled))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661190
int CVirtualMachineCommands::ExecuteCommandGetFollowerApproval(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    int nApproval = 0;
    if (pParty != NULL)
    {
        nApproval = pParty->GetApproval(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nApproval))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F020
int CVirtualMachineCommands::ExecuteCommandGetPlaceableAutoRemoveKey(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bAutoRemoveKey = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        bAutoRemoveKey = pPlaceable->m_bAutoRemoveKey;
    }
    if (!g_pVirtualMachine->StackPushInteger(bAutoRemoveKey))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F080
int CVirtualMachineCommands::ExecuteCommandGetPlaceableKeyRequired(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bKeyRequired = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        bKeyRequired = pPlaceable->m_bKeyRequired;
    }
    if (!g_pVirtualMachine->StackPushInteger(bKeyRequired))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F1C0
int CVirtualMachineCommands::ExecuteCommandGetPlaceablePickLockLevel(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nPickLockLevel = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nPickLockLevel = pPlaceable->m_nPickLockLevel;
    }
    if (!g_pVirtualMachine->StackPushInteger(nPickLockLevel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F220
int CVirtualMachineCommands::ExecuteCommandGetPlaceableTreasureRank(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nTreasureRank = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nTreasureRank = pPlaceable->m_nTreasureRank;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTreasureRank))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F280
int CVirtualMachineCommands::ExecuteCommandGetPlaceableTreasureCategory(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nTreasureCategory = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nTreasureCategory = pPlaceable->m_nTreasureCategory;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTreasureCategory))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EF60
int CVirtualMachineCommands::ExecuteCommandGetPlaceableAction(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nAction = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nAction = pPlaceable->m_nAction;
    }
    if (!g_pVirtualMachine->StackPushInteger(nAction))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EFC0
int CVirtualMachineCommands::ExecuteCommandGetPlaceableBaseType(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nBaseType = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nBaseType = pPlaceable->m_nBaseType;
    }
    if (!g_pVirtualMachine->StackPushInteger(nBaseType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F590
int CVirtualMachineCommands::ExecuteCommandGetPlaceableState(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nState = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidObject);
    if (pPlaceable != NULL)
    {
        nState = pPlaceable->m_nState;
    }
    if (!g_pVirtualMachine->StackPushInteger(nState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661430
int CVirtualMachineCommands::ExecuteCommandGetPackage(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nPackage = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        nPackage = pCreature->m_nPackage;
    }
    if (!g_pVirtualMachine->StackPushInteger(nPackage))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661490
int CVirtualMachineCommands::ExecuteCommandGetPackageAI(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nPackageAI = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        nPackageAI = pCreature->m_nPackageAI;
    }
    if (!g_pVirtualMachine->StackPushInteger(nPackageAI))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F3D0
int CVirtualMachineCommands::ExecuteCommandGetCreatureBodyBag(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    unsigned long oidBodyBag = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        oidBodyBag = pCreature->m_nLinkedPlaceableId;
    }
    if (!g_pVirtualMachine->StackPushObject(oidBodyBag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EC30
int CVirtualMachineCommands::ExecuteCommandSetFollowPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        pPlayer->m_pParty->SetFollowPartyLeader(oidFollower, nValue != 0);
    }
    return VM_SUCCESS;
}

// PC 0x0065EBC0
int CVirtualMachineCommands::ExecuteCommandGetFollowPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->GetFollowPartyLeader(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EAD0
int CVirtualMachineCommands::ExecuteCommandIsFollowerLocked(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->IsFollowerLocked(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E9E0
int CVirtualMachineCommands::ExecuteCommandGetFollowerSubState(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->GetFollowerSubState(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E670
int CVirtualMachineCommands::ExecuteCommandGetFollowerState(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nResult = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nResult = pPlayer->m_pParty->GetFollowerState(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EA50
int CVirtualMachineCommands::ExecuteCommandSetFollowerSubState(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        pPlayer->m_pParty->SetFollowerSubState(oidFollower, nValue);
    }
    return VM_SUCCESS;
}

// PC 0x00660CF0
int CVirtualMachineCommands::ExecuteCommandIsFollower(int nCommandId, int nParameters)
{
    BOOL bFollower = FALSE;
    unsigned long oidFollower;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        bFollower = pPlayer->m_pParty->IsMember(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(bFollower))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00661370
int CVirtualMachineCommands::ExecuteCommandAddNonPartyFollower(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    BOOL bAdded = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        bAdded = pParty->AddNonPartyMember(oidFollower);
    }
    if (!g_pVirtualMachine->StackPushInteger(bAdded))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A590
int CVirtualMachineCommands::ExecuteCommandGetCreatureRacialType(int nCommandId, int nParameters)
{
    int nRacialType = -1;
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidCreature);
    if (pObject != NULL)
    {
        CCCreature* pCreature = pObject->AsCreature();
        if (pCreature != NULL)
        {
            nRacialType = pCreature->GetRacialType();
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nRacialType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659470
int CVirtualMachineCommands::ExecuteCommandGetObjectType(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nObjectType = 0;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        nObjectType = 1 << (pObject->m_nObjectType - 1);
    }
    if (!g_pVirtualMachine->StackPushInteger(nObjectType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659B70
int CVirtualMachineCommands::ExecuteCommandSetPlot(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bPlot;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPlot))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetPlot(bPlot != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00663E90
int CVirtualMachineCommands::ExecuteCommandSetPlotGiver(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bPlotGiver;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPlotGiver))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetPlotGiver(bPlotGiver != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00666550
int CVirtualMachineCommands::ExecuteCommandIsMoving(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bMoving = FALSE;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        bMoving = pCreature->GetMovementController()->GetMovementMode() != MOVEMENT_MODE_NONE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bMoving))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065DBD0
int CVirtualMachineCommands::ExecuteCommandGetConversationEntryParameter(int nCommandId, int nParameters)
{
    int nParameter = g_pAppManager->m_nConversationEntryParameter;
    if (!g_pVirtualMachine->StackPushInteger(nParameter))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654D10
int CVirtualMachineCommands::ExecuteCommandDebugSpawnScriptDebugger(int nCommandId, int nParameters)
{
    CCModule* pModule = g_pAppManager->GetModule();
    if (pModule != NULL && pModule->m_bScriptDebuggerEnabled)
    {
        g_pVirtualMachine->SetDebugGUIFlag(TRUE);
    }
    return VM_SUCCESS;
}

// PC 0x0065DC00
int CVirtualMachineCommands::ExecuteCommandDialogIsAmbient(int nCommandId, int nParameters)
{
    bool bAmbient = g_pAppManager->m_bConversationAmbient;
    if (!g_pVirtualMachine->StackPushInteger(bAmbient != 0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006636B0
int CVirtualMachineCommands::ExecuteCommandGetPartyPickerGUIStatus(int nCommandId, int nParameters)
{
    CCParty* pParty = g_pAppManager->GetParty();
    if (!g_pVirtualMachine->StackPushInteger(pParty->m_attrPartyPickerGUIStatus.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00662F00
int CVirtualMachineCommands::ExecuteCommandGetMaxLevel(int nCommandId, int nParameters)
{
    int nMaxLevel = 0;
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        nMaxLevel = pParty->m_nMaxLevel;
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxLevel))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666300
int CVirtualMachineCommands::ExecuteCommandGetAutoLevelFollowers(int nCommandId, int nParameters)
{
    CCParty* pParty = g_pAppManager->GetParty();
    if (!g_pVirtualMachine->StackPushInteger(pParty->m_attrAutoLevelDefault.GetValue()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660AA0
int CVirtualMachineCommands::ExecuteCommandGetHero(int nCommandId, int nParameters)
{
    unsigned long oidHero = VM_OBJECT_INVALID;
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        oidHero = pParty->GetHero();
    }
    if (!g_pVirtualMachine->StackPushObject(oidHero))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00669850
int CVirtualMachineCommands::ExecuteCommandGetModule(int nCommandId, int nParameters)
{
    unsigned long oidModule = VM_OBJECT_INVALID;
    CCModule* pModule = g_pAppManager->GetModule();
    if (pModule != NULL)
    {
        oidModule = pModule->m_idSelf.GetValue();
    }
    if (!g_pVirtualMachine->StackPushObject(oidModule))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00660AE0
int CVirtualMachineCommands::ExecuteCommandGetMainControlled(int nCommandId, int nParameters)
{
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    unsigned long oidControlled = VM_OBJECT_INVALID;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        oidControlled = g_pAppManager->GetPlayerCreatureId();
    }
    if (!g_pVirtualMachine->StackPushObject(oidControlled))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A870
int CVirtualMachineCommands::ExecuteCommandClearPerceptionList(int nCommandId, int nParameters)
{
    unsigned long oidPerceiver;
    if (!g_pVirtualMachine->StackPopObject(&oidPerceiver))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidPerceiver);
    if (pCreature != NULL)
    {
        pCreature->ClearPerceptionList();
    }
    return VM_SUCCESS;
}

// PC 0x0066AC20
int CVirtualMachineCommands::ExecuteCommandGetPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidLeader = VM_OBJECT_INVALID;
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        oidLeader = pParty->m_attrLeader.GetValue();
    }
    if (!g_pVirtualMachine->StackPushObject(oidLeader))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065BBE0
int CVirtualMachineCommands::ExecuteCommandResetReaction(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bGroupOverridden = FALSE;
        pObject->m_bGroupForceHostile = FALSE;
    }
    return VM_SUCCESS;
}

// PC 0x00666400
int CVirtualMachineCommands::ExecuteCommandEndHeartbeat(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->EndHeartbeat();
    }
    return VM_SUCCESS;
}

// PC 0x00663660
int CVirtualMachineCommands::ExecuteCommandSetPartyPickerGUIStatus(int nCommandId, int nParameters)
{
    int nStatus = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nStatus))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    pParty->m_attrPartyPickerGUIStatus = nStatus;
    return VM_SUCCESS;
}

// PC 0x006613E0
int CVirtualMachineCommands::ExecuteCommandRemoveNonPartyFollower(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->RemoveNonPartyMember(oidFollower);
    }
    return VM_SUCCESS;
}

// PC 0x00661320
int CVirtualMachineCommands::ExecuteCommandSetPartyLeader(int nCommandId, int nParameters)
{
    unsigned long oidLeader = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidLeader))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->SetLeader(oidLeader);
    }
    return VM_SUCCESS;
}

// PC 0x00651B90
int CVirtualMachineCommands::ExecuteCommandDEBUG_SetCursorPosition(int nCommandId, int nParameters)
{
    int nX = 0;
    int nY = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065D770
int CVirtualMachineCommands::ExecuteCommandGetItemHeraldry(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nHeraldry = 0;
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nHeraldry = pItem->m_nHeraldry;
    }
    if (!g_pVirtualMachine->StackPushInteger(nHeraldry))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065BAA0
int CVirtualMachineCommands::ExecuteCommandGetGroupId(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nGroupId = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nGroupId = pObject->m_nGroupId;
    }
    if (!g_pVirtualMachine->StackPushInteger(nGroupId))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659DE0
int CVirtualMachineCommands::ExecuteCommandGetAILevel(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nAILevel = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nAILevel = pObject->m_nAILevel;
    }
    if (!g_pVirtualMachine->StackPushInteger(nAILevel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666AB0
int CVirtualMachineCommands::ExecuteCommandSetRoamRadius(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    float fRadius;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fRadius))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_fRoamRadius = fRadius;
    }
    return VM_SUCCESS;
}

// PC 0x00665DF0
int CVirtualMachineCommands::ExecuteCommandRestorePartyInventory(int nCommandId, int nParameters)
{
    unsigned long oidPlaceable = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pParty != NULL && pPlaceable != NULL)
    {
        pParty->RetrievePartyItems(pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x00665CF0
int CVirtualMachineCommands::ExecuteCommandStorePartyInventory(int nCommandId, int nParameters)
{
    unsigned long oidPlaceable = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pParty != NULL && pPlaceable != NULL)
    {
        pParty->StorePartyItems(pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x0065C0B0
int CVirtualMachineCommands::ExecuteCommandSetCommandResult(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nResult;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nResult))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_nCommandResult = nResult;
    }
    return VM_SUCCESS;
}

// PC 0x0065F430
int CVirtualMachineCommands::ExecuteCommandGetCreatureTreasureCategory(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nTreasureCategory = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nTreasureCategory = pCreature->m_nTreasureCategory;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTreasureCategory))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659A50
int CVirtualMachineCommands::ExecuteCommandIsDestroyable(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bool bDestroyable = false;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bDestroyable = pObject->m_bDestroyOnRemove;
    }
    if (!g_pVirtualMachine->StackPushInteger(bDestroyable))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EE00
int CVirtualMachineCommands::ExecuteCommandGetMapPinState(int nCommandId, int nParameters)
{
    unsigned long oidMapPin;
    int nState = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidMapPin))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCWayPoint* pWayPoint = g_pAppManager->GetWayPointById(oidMapPin);
    if (pWayPoint != NULL)
    {
        nState = pWayPoint->m_bMapNoteEnabled;
    }
    if (!g_pVirtualMachine->StackPushInteger(nState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065CCC0
int CVirtualMachineCommands::ExecuteCommandSwitchWeaponSet(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nWeaponSet;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nWeaponSet))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SwitchWeaponSet(nWeaponSet);
    }
    return VM_SUCCESS;
}

// PC 0x00659AB0
int CVirtualMachineCommands::ExecuteCommandSetDestroyable(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bDestroyable;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bDestroyable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bDestroyOnRemove = bDestroyable != 0;
    }
    return VM_SUCCESS;
}

// PC 0x00660FF0
int CVirtualMachineCommands::ExecuteCommandSetControllable(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    BOOL bControllable;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bControllable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
    if (pCreature != NULL)
    {
        pCreature->SetControllable(bControllable != 0);
    }
    return VM_SUCCESS;
}

// PC 0x0065BB00
int CVirtualMachineCommands::ExecuteCommandSetGroupId(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nGroupId;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nGroupId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetGroupId(nGroupId);
    }
    return VM_SUCCESS;
}

// PC 0x006599E0
int CVirtualMachineCommands::ExecuteCommandDestroyObject(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nDelay;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDelay))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->DestroyObject(nDelay);
    }
    return VM_SUCCESS;
}

// PC 0x0065A330
int CVirtualMachineCommands::ExecuteCommandSetMaxHealth(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nHealth;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nHealth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->ForceCurrentHealth((short)nHealth);
    }
    return VM_SUCCESS;
}

// PC 0x0065A250
int CVirtualMachineCommands::ExecuteCommandSetPlaceableHealth(int nCommandId, int nParameters)
{
    unsigned long oidPlaceable;
    int nHealth;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nHealth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidPlaceable);
    if (pObject != NULL)
    {
        pObject->SetCurrentHealth((short)nHealth, true);
    }
    return VM_SUCCESS;
}

// PC 0x00661C00
int CVirtualMachineCommands::ExecuteCommandSetObjectAlwaysVisible(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bAlwaysVisible = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bAlwaysVisible))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bForceVisible = bAlwaysVisible != 0;
    }
    return VM_SUCCESS;
}

// PC 0x0065DD60
int CVirtualMachineCommands::ExecuteCommandSetCombatState(int nCommandId, int nParameters)
{
    int nCombatState = 0;
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nCombatState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetCombatState(nCombatState);
    }
    return VM_SUCCESS;
}

// PC 0x0065A2C0
int CVirtualMachineCommands::ExecuteCommandDeprecated_GetMaxHealth(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxHealth = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nMaxHealth = pObject->GetMaxHealth();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxHealth))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A1E0
int CVirtualMachineCommands::ExecuteCommandGetHealth(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nHealth = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nHealth = pObject->GetCurrentHealth();
    }
    if (!g_pVirtualMachine->StackPushInteger(nHealth))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BD00
int CVirtualMachineCommands::ExecuteCommandGetItemValue(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nValue = pItem->m_attrCost.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BDE0
int CVirtualMachineCommands::ExecuteCommandIsItemIndestructible(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    BOOL bIndestructible = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        bIndestructible = pItem->m_attrIndestructible.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(bIndestructible))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BD70
int CVirtualMachineCommands::ExecuteCommandIsItemIrremovable(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    BOOL bIrremovable = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        bIrremovable = pItem->m_attrIrremovable.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(bIrremovable))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00669370
int CVirtualMachineCommands::ExecuteCommandGetNameStrref(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nStrRef = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nStrRef = pObject->m_attrName.Get().m_nStrRef;
    }
    if (!g_pVirtualMachine->StackPushInteger(nStrRef))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00664640
int CVirtualMachineCommands::ExecuteCommandGetCombatantType(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int nCombatant = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nCombatant = pCreature->m_nCombatant;
    }
    if (!g_pVirtualMachine->StackPushInteger(nCombatant))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659BE0
int CVirtualMachineCommands::ExecuteCommandIsImmortal(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bImmortal = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bImmortal = pObject->IsImmortal();
    }
    if (!g_pVirtualMachine->StackPushInteger(bImmortal))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E2C0
int CVirtualMachineCommands::ExecuteCommandGetBaseItemType(int nCommandId, int nParameters)
{
    unsigned long oidItem = VM_OBJECT_INVALID;
    int nBaseItem = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nBaseItem = pItem->m_nBaseItem;
    }
    if (!g_pVirtualMachine->StackPushInteger(nBaseItem))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065BCD0
int CVirtualMachineCommands::ExecuteCommandGetTeamId(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    int nTeamId = -1;
    if (pObject != NULL)
    {
        nTeamId = pObject->m_nTeamId;
    }
    if (!g_pVirtualMachine->StackPushInteger(nTeamId))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065DDD0
int CVirtualMachineCommands::ExecuteCommandGetCombatState(int nCommandId, int nParameters)
{
    int nCombatState = 0;
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nCombatState = pCreature->m_pCombatController->m_nCombatState;
    }
    if (!g_pVirtualMachine->StackPushInteger(nCombatState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066BB30
int CVirtualMachineCommands::ExecuteCommandGetCreatureRank(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int nRank = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nRank = pCreature->m_attrRank.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nRank))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066A060
int CVirtualMachineCommands::ExecuteCommandGetItemMaterialProgression(int nCommandId, int nParameters)
{
    unsigned long oidItem = VM_OBJECT_INVALID;
    int nMaterialProgression = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nMaterialProgression = pItem->m_attrMaterialProgression.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaterialProgression))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00669F20
int CVirtualMachineCommands::ExecuteCommandGetItemMaterialType(int nCommandId, int nParameters)
{
    unsigned long oidItem = VM_OBJECT_INVALID;
    int nMaterialType = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        nMaterialType = pItem->m_attrMaterialType.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaterialType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066B8A0
int CVirtualMachineCommands::ExecuteCommandGetCanLevelUp(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    BOOL bCanLevelUp = FALSE;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        bCanLevelUp = pCreature->m_attrCanLevelUp.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(bCanLevelUp))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E610
int CVirtualMachineCommands::ExecuteCommandGetPartySize(int nCommandId, int nParameters)
{
    unsigned long oidPlayer;
    int nPartySize = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlayer))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        nPartySize = pPlayer->m_pParty->GetPartySize();
    }
    if (!g_pVirtualMachine->StackPushInteger(nPartySize))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006611F0
int CVirtualMachineCommands::ExecuteCommandSetFollowerApprovalEnabled(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    BOOL bEnabled;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bEnabled))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->SetApprovalTracked(oidFollower, bEnabled != 0);
    }
    return VM_SUCCESS;
}

// PC 0x0065BB70
int CVirtualMachineCommands::ExecuteCommandSetReactionOverride(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    BOOL bHostile;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bHostile))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->m_bGroupOverridden = TRUE;
        pObject->m_bGroupForceHostile = bHostile;
    }
    return VM_SUCCESS;
}

// PC 0x00654AE0
int CVirtualMachineCommands::ExecuteCommandGetM2DAColumns(int nCommandId, int nParameters)
{
    int n2DA = -1;
    int nColumns = 0;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
    C2DASource* p2DA = p2DArrays->Get2DA(n2DA);
    if (p2DA != NULL)
    {
        nColumns = p2DA->GetColumnCount();
    }
    if (!g_pVirtualMachine->StackPushInteger(nColumns))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A400
int CVirtualMachineCommands::ExecuteCommandGetCreatureGender(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nGender = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidCreature);
    if (pObject != NULL)
    {
        CCCreature* pCreature = pObject->AsCreature();
        if (pCreature != NULL)
        {
            nGender = pCreature->m_pAppearance->m_nBodyType;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nGender))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00665C80
int CVirtualMachineCommands::ExecuteCommandSetCanChangeEquipment(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bCanChange = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&bCanChange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_attrCanChangeEquipment = bCanChange != 0;
    }
    return VM_SUCCESS;
}

// PC 0x0065A9F0
int CVirtualMachineCommands::ExecuteCommandGetStoreMaxBuyPrice(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxBuyPrice = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            nMaxBuyPrice = pStore->m_nMaxBuyPrice;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxBuyPrice))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A980
int CVirtualMachineCommands::ExecuteCommandGetStoreMoney(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMoney = -1;
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            nMoney = pStore->m_nStoreGold;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMoney))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065AB50
int CVirtualMachineCommands::ExecuteCommandGetStoreMarkUp(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMarkUp = 100;
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            nMarkUp = pStore->m_nMaxBuyPrice;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMarkUp))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065AA60
int CVirtualMachineCommands::ExecuteCommandSetStoreMaxBuyPrice(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxBuyPrice = -1;
    if (!g_pVirtualMachine->StackPopInteger(&nMaxBuyPrice))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            pStore->m_nMaxBuyPrice = nMaxBuyPrice;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065ABC0
int CVirtualMachineCommands::ExecuteCommandSetStoreMarkDown(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMarkDown = -1;
    if (!g_pVirtualMachine->StackPopInteger(&nMarkDown))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            pStore->m_attrMarkDown = nMarkDown;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065AAD0
int CVirtualMachineCommands::ExecuteCommandSetStoreMarkUp(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMarkUp = 100;
    if (!g_pVirtualMachine->StackPopInteger(&nMarkUp))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            pStore->m_attrMarkUp = nMarkUp;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065E420
int CVirtualMachineCommands::ExecuteCommandEnableWeaponTrail(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    BOOL bEnable = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->EnableWeaponTrail(bEnable != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00664520
int CVirtualMachineCommands::ExecuteCommandSetCreatureRank(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    int nRank = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRank))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_attrRank = nRank;
    }
    return VM_SUCCESS;
}

// PC 0x0066A980
int CVirtualMachineCommands::ExecuteCommandGetCreatureMoney(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nMoney = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nMoney = pCreature->m_attrInventory.GetValue()->m_attrMoney.GetValue()->m_attrTotal.GetValue();
    }
    if (!g_pVirtualMachine->StackPushInteger(nMoney))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065EB40
int CVirtualMachineCommands::ExecuteCommandSetFollowerLocked(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    BOOL bLocked = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bLocked))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
    if (pPlayer != NULL && pPlayer->m_pParty != NULL)
    {
        pPlayer->m_pParty->SetFollowerLocked(oidCreature, bLocked != 0);
    }
    return VM_SUCCESS;
}

// PC 0x00666380
int CVirtualMachineCommands::ExecuteCommandInitHeartbeat(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    float fInterval = 0.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fInterval))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pCreature->InitHeartbeat(fInterval);
    }
    return VM_SUCCESS;
}

// PC 0x006665C0
int CVirtualMachineCommands::ExecuteCommandShowAsAllyOnMap(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    BOOL bEnable = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCreature != NULL)
    {
        pCreature->m_attrShowAsAllyOnMap = bEnable != 0;
    }
    return VM_SUCCESS;
}

// PC 0x00661050
int CVirtualMachineCommands::ExecuteCommandSetPrimaryControlled(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
        pCreature->SetControllable(true);
        if (pCreature != NULL && pCreature->m_bSelectable && !pCreature->IsControlLocked())
        {
            pParty->SelectCharacter(oidFollower, false, true);
        }
    }
    return VM_SUCCESS;
}

// PC 0x00665E50
int CVirtualMachineCommands::ExecuteCommandRestoreFollowerInventory(int nCommandId, int nParameters)
{
    unsigned long oidFollower = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidPlaceable = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pParty != NULL && pCreature != NULL && pPlaceable != NULL)
    {
        pParty->RetrieveMemberEquipment(pCreature, pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x00665D50
int CVirtualMachineCommands::ExecuteCommandStoreFollowerInventory(int nCommandId, int nParameters)
{
    unsigned long oidFollower = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidTarget = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidFollower);
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidTarget);
    if (pParty != NULL && pCreature != NULL && pPlaceable != NULL)
    {
        pParty->StoreMemberEquipment(pCreature, pPlaceable);
    }
    return VM_SUCCESS;
}

// PC 0x0065BC30
int CVirtualMachineCommands::ExecuteCommandSetTeamId(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    int nTeamId;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nTeamId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        CCArea* pArea = pObject->GetArea();
        if (pArea != NULL)
        {
            pArea->RemoveObject(pObject, pObject->m_nTeamId);
            pArea->AddObject(pObject, nTeamId);
            pObject->m_nTeamId = nTeamId;
        }
    }
    return VM_SUCCESS;
}

// PC 0x006645A0
int CVirtualMachineCommands::ExecuteCommandGetCanDiePermanently(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    BOOL bCanDie = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        bCanDie = pCreature->m_bNoPermDeath == FALSE;
        if (bCanDie == TRUE)
        {
            CCPlayer* pPlayer = g_pAppManager->m_pPlayer;
            if (pPlayer != NULL && pPlayer->m_pParty != NULL)
            {
                bCanDie = pPlayer->m_pParty->IsPoolMember(oidCreature) == FALSE;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(bCanDie))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00659D30
int CVirtualMachineCommands::ExecuteCommandSetAimLoopDuration(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fDuration = 65505.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nDuration = (int)(fDuration * 1000.0f);
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        switch (nCommandId)
        {
        case COMMAND_SETAIMLOOPDURATION:
            pCreature->m_pCombatController->m_nAimLoopDuration = nDuration;
            break;
        case COMMAND_SETATTACKDURATION:
            pCreature->m_pCombatController->m_nAttackDuration = nDuration;
            break;
        }
    }
    return VM_SUCCESS;
}

// PC 0x0064E450
int CVirtualMachineCommands::ExecuteCommandWarning(int nCommandId, int nParameters)
{
    ECBase::ECString sWarning;
    if (!g_pVirtualMachine->StackPopString(&sWarning))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655000
int CVirtualMachineCommands::ExecuteCommandGetAttackTarget(int nCommandId, int nParameters)
{
    unsigned long oidResult = VM_OBJECT_INVALID;
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidCreature);
    if (pObject != NULL)
    {
        if (nCommandId == COMMAND_GETAREA)
        {
            oidResult = pObject->m_nAreaId;
        }
        CCCreature* pCreature = pObject->AsCreature();
        if (pCreature != NULL && nCommandId == COMMAND_GETATTACKTARGET)
        {
            CombatController* pCombat = pCreature->m_pCombatController;
            if (pCombat != NULL)
            {
                oidResult = pCombat->m_nAttackTarget;
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655400
int CVirtualMachineCommands::ExecuteCommandGetPosition(int nCommandId, int nParameters)
{
    Math::Vector3f vPosition(0.0f, 0.0f, 0.0f);
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidTarget);
    if (pGameObject != NULL && pGameObject->AsObject() != NULL)
    {
        CCObject* pObject = pGameObject->AsObject();
        if (pObject != NULL && pObject->AsObject() != NULL)
        {
            vPosition = pObject->m_vPosition;
        }
    }
    if (!g_pVirtualMachine->StackPushVector(vPosition))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655290
int CVirtualMachineCommands::ExecuteCommandGetOrientation(int nCommandId, int nParameters)
{
    Math::Vector3f vOrientation(0.0f, 0.0f, 0.0f);
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidTarget);
    if (pGameObject != NULL && pGameObject->AsObject() != NULL)
    {
        CCObject* pObject = pGameObject->AsObject();
        if (pObject != NULL && pObject->AsObject() != NULL)
        {
            vOrientation = pObject->m_vOrientation;
        }
    }
    if (!g_pVirtualMachine->StackPushVector(vOrientation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655340
int CVirtualMachineCommands::ExecuteCommandSetOrientation(int nCommandId, int nParameters)
{
    Math::Vector3f vOrientation(0.0f, 0.0f, 0.0f);
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vOrientation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidTarget);
    if (pGameObject != NULL && pGameObject->AsObject() != NULL)
    {
        CCObject* pObject = pGameObject->AsObject();
        if (pObject != NULL && pObject->AsObject() != NULL)
        {
            vOrientation = Math::Vector3f::Normalize(vOrientation);
            pObject->SetOrientation(vOrientation);
        }
    }
    return VM_SUCCESS;
}

// PC 0x0065B580
int CVirtualMachineCommands::ExecuteCommandSetLocationPosition(int nCommandId, int nParameters)
{
    Math::Vector3f vPosition(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pLocation->m_vPosition = vPosition;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065B4D0
int CVirtualMachineCommands::ExecuteCommandGetPositionFromLocation(int nCommandId, int nParameters)
{
    Math::Vector3f vPosition(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vPosition = Math::Vector3f(pLocation->m_vPosition.x, pLocation->m_vPosition.y, pLocation->m_vPosition.z);
    if (!g_pVirtualMachine->StackPushVector(vPosition))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065B7B0
int CVirtualMachineCommands::ExecuteCommandGetOrientationFromLocation(int nCommandId, int nParameters)
{
    Math::Vector3f vOrientation(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vOrientation = Math::Vector3f(pLocation->m_vOrientation.x, pLocation->m_vOrientation.y, pLocation->m_vOrientation.z);
    if (!g_pVirtualMachine->StackPushVector(vOrientation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065B860
int CVirtualMachineCommands::ExecuteCommandSetLocationOrientation(int nCommandId, int nParameters)
{
    Math::Vector3f vOrientation(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vOrientation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vOrientation = Math::Vector3f::Normalize(vOrientation);
    pLocation->m_vOrientation = vOrientation;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x006593C0
int CVirtualMachineCommands::ExecuteCommandIsObjectValid(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bValid = FALSE;
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pGameObject != NULL)
    {
        if (pGameObject->AsObject() != NULL)
        {
            bValid = pGameObject->AsObject() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            bValid = pGameObject->AsArea() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            bValid = pGameObject->AsModule() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_MAPOBJECT)
        {
            bValid = pGameObject->AsMapObject() != NULL;
        }
        else if (pGameObject->m_nObjectType == C_OBJECT_TYPE_MAPLOCATION)
        {
            bValid = pGameObject->AsMapLocation() != NULL;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(bValid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065D6D0
int CVirtualMachineCommands::ExecuteCommandGetAppearanceType(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nAppearanceType = -1;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pGameObject = g_pAppManager->GetGameObjectById(oidCreature);
    if (pGameObject != NULL)
    {
        int nObjectType = pGameObject->m_nObjectType;
        switch (nObjectType)
        {
        case C_OBJECT_TYPE_PLACEABLE:
            {
                CCPlaceable* pPlaceable = pGameObject->AsPlaceable();
                if (pPlaceable != NULL)
                {
                    nAppearanceType = pPlaceable->m_nAppearanceType;
                }
            }
            break;
        case C_OBJECT_TYPE_CREATURE:
            {
                CCCreature* pCreature = pGameObject->AsCreature();
                if (pCreature != NULL && pCreature->m_pAppearance != NULL)
                {
                    nAppearanceType = pCreature->m_pAppearance->m_nAppearanceType;
                }
            }
            break;
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nAppearanceType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657CC0
int CVirtualMachineCommands::ExecuteCommandGetStringLength(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(sString.GetLength()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657D80
int CVirtualMachineCommands::ExecuteCommandIsStringEmpty(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bEmpty = sString.GetLength() == 0;
    if (!g_pVirtualMachine->StackPushInteger(bEmpty))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006692A0
int CVirtualMachineCommands::ExecuteCommandCharToInt(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nChar = sString.CStr()[0];
    if (!g_pVirtualMachine->StackPushInteger(nChar))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E8B0
int CVirtualMachineCommands::ExecuteCommandProbe(int nCommandId, int nParameters)
{
    ECBase::ECString sOutput;
    float fValue;
    if (!g_pVirtualMachine->StackPopString(&sOutput))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00651AD0
int CVirtualMachineCommands::ExecuteCommandDEBUG_SendRawInputEvent(int nCommandId, int nParameters)
{
    int nFrameNumber = 0;
    ECBase::ECString sRawEventName;
    if (!g_pVirtualMachine->StackPopInteger(&nFrameNumber))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sRawEventName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00652260
int CVirtualMachineCommands::ExecuteCommandIsPRC(int nCommandId, int nParameters)
{
    ECBase::ECString sDeprecated;
    int nDeprecated = 0;
    if (!g_pVirtualMachine->StackPopString(&sDeprecated))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDeprecated))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(FALSE))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E290
int CVirtualMachineCommands::ExecuteCommandDEBUG_PrintToScreen(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    float fLife = 15.0f;
    int nPosFromTop = 12;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nPosFromTop))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fLife))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064E370
int CVirtualMachineCommands::ExecuteCommandPrintToLogWindow(int nCommandId, int nParameters)
{
    ECBase::ECString sString;
    if (!g_pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    ECBase::ECString sLogType;
    if (nParameters >= 2 && !g_pVirtualMachine->StackPopString(&sLogType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00653650
int CVirtualMachineCommands::ExecuteCommandPrintResource(int nCommandId, int nParameters)
{
    ECBase::ECString sResource;
    BOOL bPrepend;
    if (!g_pVirtualMachine->StackPopResource(&sResource))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bPrepend))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F0E0
int CVirtualMachineCommands::ExecuteCommandGetPlaceableKeyTag(int nCommandId, int nParameters)
{
    ECBase::ECString sKeyTag;
    unsigned long oidPlaceable;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pPlaceable != NULL)
    {
        sKeyTag = pPlaceable->m_sKeyTag;
    }
    if (!g_pVirtualMachine->StackPushString(sKeyTag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065F2E0
int CVirtualMachineCommands::ExecuteCommandGetPlaceablePopupText(int nCommandId, int nParameters)
{
    ECBase::ECString sPopupText;
    unsigned long oidPlaceable;
    if (!g_pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCPlaceable* pPlaceable = g_pAppManager->GetPlaceableById(oidPlaceable);
    if (pPlaceable != NULL)
    {
        sPopupText = pPlaceable->m_sPopupText.GetString();
    }
    if (!g_pVirtualMachine->StackPushString(sPopupText))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00664440
int CVirtualMachineCommands::ExecuteCommandSetLocName(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    int nStringIndex;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStringIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->SetName(TlkString(nStringIndex));
    }
    return VM_SUCCESS;
}

// PC 0x00661250
int CVirtualMachineCommands::ExecuteCommandSetFollowerApprovalDescription(int nCommandId, int nParameters)
{
    unsigned long oidFollower;
    int nDescStrRef;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDescStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCParty* pParty = g_pAppManager->GetParty();
    if (pParty != NULL)
    {
        pParty->SetApprovalDescription(oidFollower, TlkString(nDescStrRef));
    }
    return VM_SUCCESS;
}

// PC 0x00655E90
int CVirtualMachineCommands::ExecuteCommandResourceToString(int nCommandId, int nParameters)
{
    ECBase::ECString sResource;
    ECBase::ECString sResult;
    if (!g_pVirtualMachine->StackPopResource(&sResource))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sResource;
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655FA0
int CVirtualMachineCommands::ExecuteCommandGetLocalInt(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    int nValue = 0;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        nValue = pVarTable->GetInteger(sName);
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656120
int CVirtualMachineCommands::ExecuteCommandSetLocalInt(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    int nValue;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetInteger(sName, nValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656290
int CVirtualMachineCommands::ExecuteCommandGetLocalFloat(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    float fValue = 0.0f;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        fValue = pVarTable->GetFloat(sName);
    }
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656420
int CVirtualMachineCommands::ExecuteCommandSetLocalFloat(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    float fValue;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetFloat(sName, fValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656590
int CVirtualMachineCommands::ExecuteCommandGetLocalString(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        sValue = pVarTable->GetString(sName);
    }
    if (!g_pVirtualMachine->StackPushString(sValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656750
int CVirtualMachineCommands::ExecuteCommandSetLocalString(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetString(sName, sValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x006568D0
int CVirtualMachineCommands::ExecuteCommandGetLocalObject(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    unsigned long oidValue = VM_OBJECT_INVALID;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        oidValue = pVarTable->GetObject(sName);
    }
    if (!g_pVirtualMachine->StackPushObject(oidValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00656A50
int CVirtualMachineCommands::ExecuteCommandSetLocalObject(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    unsigned long oidValue;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetObject(sName, oidValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656BC0
int CVirtualMachineCommands::ExecuteCommandGetLocalLocation(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    CScriptLocation* pLocation = NULL;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pLocation = pVarTable->GetLocation(sName);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x00656D60
int CVirtualMachineCommands::ExecuteCommandSetLocalLocation(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    CScriptLocation* pLocation;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetLocation(sName, pLocation, false, true);
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x00657070
int CVirtualMachineCommands::ExecuteCommandSetLocalPlayer(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    unsigned long* pPlayer;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_PLAYER, (void**)&pPlayer))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetPlayer(sName, *pPlayer, false, true);
    }
    delete pPlayer;
    return VM_SUCCESS;
}

// PC 0x006571F0
int CVirtualMachineCommands::ExecuteCommandGetLocalEvent(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    CScriptEvent* pEvent = NULL;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pEvent = pVarTable->GetEvent(sName);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00657380
int CVirtualMachineCommands::ExecuteCommandSetLocalEvent(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetEvent(sName, pEvent, false, true);
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00657500
int CVirtualMachineCommands::ExecuteCommandGetLocalCommand(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    CSAICommand* pCommand = NULL;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pCommand = pVarTable->GetCommand(sName);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657980
int CVirtualMachineCommands::ExecuteCommandGetLocalResource(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        sValue = pVarTable->GetResource(sName);
    }
    if (!g_pVirtualMachine->StackPushResource(sValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00657B40
int CVirtualMachineCommands::ExecuteCommandSetLocalResource(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    ECBase::ECString sValue;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopResource(&sValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetResource(sName, sValue, false, true);
    }
    return VM_SUCCESS;
}

// PC 0x00656EF0
int CVirtualMachineCommands::ExecuteCommandGetLocalPlayer(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    unsigned long oidPlayer = VM_OBJECT_INVALID;
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        oidPlayer = pVarTable->GetPlayer(sName);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_PLAYER, (void*)oidPlayer))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066CC30
int CVirtualMachineCommands::ExecuteCommandGetCreatureMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMana = -1;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            nMana = (int)pCreature->m_attrStats.GetValue()->m_Properties.GetCurrentValue(PROPERTY_DEPLETABLE_MANA_STAMINA);
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMana))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066CD00
int CVirtualMachineCommands::ExecuteCommandSetCreatureMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nMana;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMana))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            float fMana = (float)nMana;
            pCreature->m_attrStats.GetValue()->m_Properties.SetCurrentValue(PROPERTY_DEPLETABLE_MANA_STAMINA, fMana);
        }
    }
    return VM_SUCCESS;
}

// PC 0x0066CDC0
int CVirtualMachineCommands::ExecuteCommandGetCreatureMaxMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMaxMana = -1;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            nMaxMana = (int)pCreature->m_attrStats.GetValue()->m_Properties.GetTotalValue(PROPERTY_DEPLETABLE_MANA_STAMINA);
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nMaxMana))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066CE90
int CVirtualMachineCommands::ExecuteCommandSetCreatureMaxMana(int nCommandId, int nParameters)
{
    unsigned long oidCreature;
    int nMaxMana;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMaxMana))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->m_attrStats.GetValue() != NULL)
        {
            float fMaxMana = (float)nMaxMana;
            pCreature->m_attrStats.GetValue()->m_Properties.SetBaseValue(PROPERTY_DEPLETABLE_MANA_STAMINA, fMaxMana);
        }
    }
    return VM_SUCCESS;
}

// PC 0x00654700
int CVirtualMachineCommands::ExecuteCommandGetHashedM2DAInt(int nCommandId, int nParameters)
{
    int n2DA = -1;
    int nColumnHash = 0;
    int nRow = 0;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nColumnHash))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (n2DA != -1)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DASource* p2DA = p2DArrays->Get2DA(n2DA);
        if (p2DA != NULL)
        {
            p2DA->GetInteger(nRow, nColumnHash, nValue);
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064DC50
Messages::MessageType* AutoLevelUpMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0064DC90
void AutoLevelUpMessage::RegisterType() const
{
    if (GetStaticType()->m_nId == -1)
    {
        Messages::GameMessage::RegisterType();
    }
}

// PC 0x00652650
Messages::Message* AutoLevelUpMessage::Clone() const
{
    return new AutoLevelUpMessage(*this);
}

// PC 0x006526C0
const ECBase::ECString& AutoLevelUpMessage::GetName() const
{
    static ECBase::ECString s_sName(L"AutoLevelUpMessage");
    return s_sName;
}

// PC 0x0064DCF0
Messages::MessageType* OpenStoreMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0064DD20
void OpenStoreMessage::RegisterType() const
{
    if (GetStaticType()->m_nId == -1)
    {
        Messages::Message::RegisterType();
    }
}

// PC 0x00652780
Messages::Message* OpenStoreMessage::Clone() const
{
    return new OpenStoreMessage(*this);
}

// PC 0x006527F0
const ECBase::ECString& OpenStoreMessage::GetName() const
{
    static ECBase::ECString s_sName(L"OpenStoreMessage");
    return s_sName;
}

// PC 0x0064DEA0
Messages::MessageType* ShowPartyPickerMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0064DEE0
void ShowPartyPickerMessage::RegisterType() const
{
    if (GetStaticType()->m_nId == -1)
    {
        Messages::GameMessage::RegisterType();
    }
}

// PC 0x006533D0
Messages::Message* ShowPartyPickerMessage::Clone() const
{
    return new ShowPartyPickerMessage(*this);
}

// PC 0x00653520
const ECBase::ECString& ShowPartyPickerMessage::GetName() const
{
    static ECBase::ECString s_sName(L"ShowPartyPickerMessage");
    return s_sName;
}

// PC 0x00650D60
Messages::MessageType* TakeScreenshotMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x00650DA0
void TakeScreenshotMessage::RegisterType() const
{
    if (GetStaticType()->m_nId == -1)
    {
        Messages::GameMessage::RegisterType();
    }
}

// PC 0x00650E00
void TakeScreenshotMessage::ReadDataFromStream(Messages::DataStream& a_Stream)
{
    a_Stream.ReadBool(m_bHideInterface);
    a_Stream.ReadString(m_sTitle);
    a_Stream.ReadString(m_sDescription);
    a_Stream.ReadString(m_sCategory);
    a_Stream.ReadString(m_sId);
}

// PC 0x00658C50
Messages::Message* TakeScreenshotMessage::Clone() const
{
    return new TakeScreenshotMessage(*this);
}

// PC 0x00658EB0
const ECBase::ECString& TakeScreenshotMessage::GetName() const
{
    static ECBase::ECString s_sName(L"TakeScreenshotMessage");
    return s_sName;
}

// PC 0x0064F650
Messages::MessageType* DisplayFloatyMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x0064F690
void DisplayFloatyMessage::RegisterType() const
{
    if (GetStaticType()->m_nId == -1)
    {
        Messages::GameMessage::RegisterType();
    }
}

// PC 0x0064F6F0
void DisplayFloatyMessage::ReadDataFromStream(Messages::DataStream& a_Stream)
{
    a_Stream.ReadUnsignedInt(m_nTargetId);
    a_Stream.ReadString(m_sText);
    a_Stream.ReadUnsignedInt(m_nFloatyType);
    a_Stream.ReadUnsignedInt(m_nColour);
    a_Stream.ReadFloat(m_fDuration);
}

// PC 0x00655D90
Messages::Message* DisplayFloatyMessage::Clone() const
{
    return new DisplayFloatyMessage(*this);
}

// PC 0x00655E00
const ECBase::ECString& DisplayFloatyMessage::GetName() const
{
    static ECBase::ECString s_sName(L"DisplayFloatyMessage");
    return s_sName;
}

// PC 0x0065A8B0
int CVirtualMachineCommands::ExecuteCommandOpenStore(int nCommandId, int nParameters)
{
    unsigned long oidStore;
    if (!g_pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidStore);
    if (pObject != NULL)
    {
        Store* pStore = pObject->AsStore();
        if (pStore != NULL)
        {
            Messages::Send(OpenStoreMessage(), pStore);
        }
    }
    return VM_SUCCESS;
}

// PC 0x006635E0
int CVirtualMachineCommands::ExecuteCommandShowPartyPickerGUI(int nCommandId, int nParameters)
{
    Messages::Send(ShowPartyPickerMessage(), g_pAppManager->m_pGameModeController->m_pModes[0]);
    return VM_SUCCESS;
}

// PC 0x006580D0
int CVirtualMachineCommands::ExecuteCommandEvent(int nCommandId, int nParameters)
{
    int nEventType;
    if (!g_pVirtualMachine->StackPopInteger(&nEventType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptEvent* pEvent = new CScriptEvent();
    pEvent->m_nEventType = nEventType;
    pEvent->m_nCaller = m_oidObject;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EVENT, pEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    delete pEvent;
    return VM_SUCCESS;
}

// PC 0x0066E3A0
void CVirtualMachineCommands::FreeCommand(CSAICommand*& pCommand)
{
    if (pCommand != NULL)
    {
        g_pAppManager->m_pServerAIMaster->m_pCommandHandler->m_Commands.Free(pCommand);
    }
}

// PC 0x0066EB20
int CVirtualMachineCommands::ExecuteCommandRemoveCommand(int nCommandId, int nParameters)
{
    CSAICommand* pCommand;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pObject->RemoveCommand(pCommand->m_nId);
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066EBA0
int CVirtualMachineCommands::ExecuteCommandGetCommandType(int nCommandId, int nParameters)
{
    unsigned char nCommandType = COMMAND_TYPE_INVALID;
    CSAICommand* pCommand = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommand != NULL)
    {
        nCommandType = pCommand->m_nCommandId;
    }
    if (!g_pVirtualMachine->StackPushInteger(nCommandType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066EC10
int CVirtualMachineCommands::ExecuteCommandGetCommandPriority(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066EC70
int CVirtualMachineCommands::ExecuteCommandGetCommandInt(int nCommandId, int nParameters)
{
    int nResult = 0;
    CSAICommand* pCommand = NULL;
    int nIndex = 0;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommand != NULL)
    {
        nResult = pCommand->m_pParameters->GetInteger(nIndex);
    }
    if (!g_pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066ED10
int CVirtualMachineCommands::ExecuteCommandSetCommandInt(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    int nIndex = 0;
    int nValue = 0;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommand != NULL)
    {
        pCommand->m_pParameters->SetInteger(nIndex, nValue);
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066EDB0
int CVirtualMachineCommands::ExecuteCommandGetCommandFloat(int nCommandId, int nParameters)
{
    float fResult = 0.0f;
    CSAICommand* pCommand = NULL;
    int nIndex = 0;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommand != NULL)
    {
        fResult = pCommand->m_pParameters->GetFloat(nIndex);
    }
    if (!g_pVirtualMachine->StackPushFloat(fResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066EE60
int CVirtualMachineCommands::ExecuteCommandSetCommandFloat(int nCommandId, int nParameters)
{
    float fValue = 0.0f;
    CSAICommand* pCommand = NULL;
    int nIndex = 0;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommand != NULL)
    {
        pCommand->m_pParameters->SetFloat(nIndex, fValue);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066EF20
int CVirtualMachineCommands::ExecuteCommandGetCommandObject(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    int nIndex = 0;
    unsigned long oidResult = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommand != NULL)
    {
        oidResult = pCommand->m_pParameters->GetObjectID(nIndex);
    }
    if (!g_pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066EFC0
int CVirtualMachineCommands::ExecuteCommandSetCommandObject(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    int nIndex = 0;
    unsigned long oidValue = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommand != NULL)
    {
        pCommand->m_pParameters->SetObjectID(nIndex, oidValue);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066E710
int CVirtualMachineCommands::ExecuteCommandCommandAttack(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nForcedResult = COMBAT_RESULT_INVALID;
    if (nParameters > 1 && !g_pVirtualMachine->StackPopInteger(&nForcedResult))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    if (pAIMaster->m_pCommandHandler != NULL)
    {
        pCommand = pAIMaster->m_pCommandHandler->NewCommand();
        if (pCommand != NULL)
        {
            CDataArrays* pParameters = new CDataArrays();
            pParameters->SetObjectID(0, oidTarget);
            pParameters->SetInteger(2, nForcedResult);
            pCommand->SetCommandId(COMMAND_TYPE_ATTACK);
            pCommand->m_pParameters = pParameters;
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066FDB0
int CVirtualMachineCommands::ExecuteCommandCommandWait(int nCommandId, int nParameters)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    float fSeconds;
    if (!g_pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        if (fSeconds <= 0.0f)
        {
            fSeconds = 0.0f;
        }
        pParameters->SetInteger(0, (int)(fSeconds * 1000.0f));
        pCommand->SetCommandId(COMMAND_TYPE_WAIT);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x00651150
bool CVirtualMachineCommands::PopEquipParameters(int* pnSlot, int* pnWeaponSet)
{
    if (!g_pVirtualMachine->StackPopInteger(pnSlot))
    {
        return false;
    }
    return g_pVirtualMachine->StackPopInteger(pnWeaponSet) ? true : false;
}

// PC 0x0066E3F0
int CVirtualMachineCommands::ExecuteCommandSetLocalCommand(int nCommandId, int nParameters)
{
    ECBase::ECString sVarName;
    unsigned long oidObject;
    CSAICommand* pCommand;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sVarName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = NULL;
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            pVarTable = &pObject->AsArea()->m_ScriptVars;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            pVarTable = &pObject->AsModule()->m_ScriptVars;
        }
        else if (pObject->AsObject() != NULL)
        {
            pVarTable = &pObject->AsObject()->m_ScriptVars;
        }
    }
    if (pVarTable != NULL)
    {
        ECBase::ECIndexedString sName(g_pVirtualMachine->GetIndexedStringTable(), sVarName, 1);
        pVarTable->SetCommand(sName, pCommand, false, true);
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066E860
int CVirtualMachineCommands::ExecuteCommandCommandDeathBlow(int nCommandId, int nParameters)
{
    int nDeathType = 0;
    unsigned long oidTarget = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDeathType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2 && !g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        if (pCommand != NULL)
        {
            CDataArrays* pParameters = new CDataArrays();
            pParameters->SetInteger(0, nDeathType);
            pParameters->SetObjectID(0, oidTarget);
            pCommand->m_pParameters = pParameters;
            pCommand->SetCommandId(COMMAND_TYPE_DEATHBLOW);
            pCommand->m_bStatic = TRUE;
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066F080
int CVirtualMachineCommands::ExecuteCommandCommandMoveToLocation(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    BOOL bRunToLocation = TRUE;
    BOOL bDeactivateAtEnd = FALSE;
    CScriptLocation* pLocation;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bRunToLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2 && !g_pVirtualMachine->StackPopInteger(&bDeactivateAtEnd))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    if (pAIMaster->m_pCommandHandler != NULL)
    {
        pCommand = pAIMaster->m_pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetBool(1, bRunToLocation);
        pParameters->SetBool(10, bDeactivateAtEnd);
        Math::Vector3f vPosition;
        vPosition.x = pLocation->m_vPosition.x;
        vPosition.y = pLocation->m_vPosition.y;
        vPosition.z = pLocation->m_vPosition.z;
        pParameters->SetVector(0, vPosition);
        Math::Vector3f vOrientation;
        vOrientation.x = pLocation->m_vOrientation.x;
        vOrientation.y = pLocation->m_vOrientation.y;
        vOrientation.z = pLocation->m_vOrientation.z;
        pParameters->SetVector(1, vOrientation);
        pCommand->SetCommandId(COMMAND_TYPE_MOVE_TO_LOCATION);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
        pLocation = NULL;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066F260
int CVirtualMachineCommands::ExecuteCommandCommandMoveToObject(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    unsigned long oidTarget;
    BOOL bRunToLocation;
    float fMinRange;
    BOOL bUseOriginalPosition;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bRunToLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fMinRange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bUseOriginalPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fMaxRange = 0.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fMaxRange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (fMaxRange < fMinRange)
    {
        fMaxRange = fMinRange;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    if (pAIMaster->m_pCommandHandler != NULL)
    {
        pCommand = pAIMaster->m_pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetObjectID(0, oidTarget);
        pParameters->SetBool(1, bRunToLocation);
        pParameters->SetFloat(0, fMaxRange);
        pParameters->SetFloat(1, fMinRange);
        pParameters->SetBool(5, bUseOriginalPosition);
        pCommand->SetCommandId(COMMAND_TYPE_MOVE_TO_OBJECT);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066F430
int CVirtualMachineCommands::ExecuteCommandCommandMoveAwayFromObject(int nCommandId, int nParameters)
{
    unsigned long oidTarget;
    BOOL bRunToLocation;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fAwayDistance = 0.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fAwayDistance))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&bRunToLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetObjectID(0, oidTarget);
        pParameters->SetBool(1, bRunToLocation);
        pParameters->SetFloat(0, 0.5f);
        pParameters->SetFloat(1, 0.0f);
        pParameters->SetFloat(4, fAwayDistance);
        pParameters->SetBool(5, TRUE);
        pCommand->SetCommandId(COMMAND_TYPE_MOVE_TO_OBJECT);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066F5C0
int CVirtualMachineCommands::ExecuteCommandCommandFly(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bIgnorePathing = FALSE;
    if (nParameters > 1 && !g_pVirtualMachine->StackPopInteger(&bIgnorePathing))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSAICommand* pCommand = pAIMaster->m_pCommandHandler->NewCommand();
    pCommand->SetCommandId(COMMAND_TYPE_FLY);
    pCommand->m_bStatic = TRUE;
    CDataArrays* pParameters = new CDataArrays();
    Math::Vector3f vPosition;
    vPosition.x = pLocation->m_vPosition.x;
    vPosition.y = pLocation->m_vPosition.y;
    vPosition.z = pLocation->m_vPosition.z;
    pParameters->SetVector(0, vPosition);
    Math::Vector3f vOrientation;
    vOrientation.x = pLocation->m_vOrientation.x;
    vOrientation.y = pLocation->m_vOrientation.y;
    vOrientation.z = pLocation->m_vOrientation.z;
    pParameters->SetVector(1, vOrientation);
    pParameters->SetBool(0, bIgnorePathing != FALSE);
    pCommand->m_pParameters = pParameters;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
        pLocation = NULL;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066F770
int CVirtualMachineCommands::ExecuteCommandCommandUseObject(int nCommandId, int nParameters)
{
    unsigned long oidTarget;
    int nAction;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAction))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetObjectID(0, oidTarget);
        pParameters->SetInteger(0, nAction);
        pCommand->SetCommandId(COMMAND_TYPE_USE_OBJECT);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066F8B0
int CVirtualMachineCommands::ExecuteCommandCommandEquipItem(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetObjectID(0, oidItem);
        if (nCommandId == COMMAND_COMMANDEQUIPITEM)
        {
            int nSlot = 0;
            int nWeaponSet = -1;
            if (!PopEquipParameters(&nSlot, &nWeaponSet))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            pParameters->SetInteger(0, nSlot);
            pParameters->SetInteger(1, nWeaponSet);
            pCommand->SetCommandId(COMMAND_TYPE_EQUIP_ITEM);
        }
        else
        {
            pCommand->SetCommandId(COMMAND_TYPE_UNEQUIP_ITEM);
        }
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066FA20
int CVirtualMachineCommands::ExecuteCommandCommandSwitchWeaponSet(int nCommandId, int nParameters)
{
    int nWeaponSet;
    if (!g_pVirtualMachine->StackPopInteger(&nWeaponSet))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = pCommandHandler->NewCommand();
    CDataArrays* pParameters = new CDataArrays();
    pParameters->SetInteger(0, nWeaponSet);
    pCommand->SetCommandId(COMMAND_TYPE_SWITCH_WEAPON_SETS);
    pCommand->m_pParameters = pParameters;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066FB30
int CVirtualMachineCommands::ExecuteCommandCommandSheatheWeapons(int nCommandId, int nParameters)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSAICommand* pCommand = pAIMaster->m_pCommandHandler->NewCommand();
    CDataArrays* pParameters = new CDataArrays();
    if (nCommandId == COMMAND_COMMANDSHEATHEWEAPONS)
    {
        pParameters->SetInteger(0, 0);
    }
    else
    {
        pParameters->SetInteger(0, 1);
    }
    pCommand->SetCommandId(COMMAND_TYPE_SHEATHING);
    pCommand->m_pParameters = pParameters;
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066FC20
int CVirtualMachineCommands::ExecuteCommandCommandPlayAnimation(int nCommandId, int nParameters)
{
    int nAnimation = 0;
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    if (!g_pVirtualMachine->StackPopInteger(&nAnimation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nLoops = 0;
    if (nParameters > 1 && !g_pVirtualMachine->StackPopInteger(&nLoops))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bPlayNext = FALSE;
    if (nParameters > 2 && !g_pVirtualMachine->StackPopInteger(&bPlayNext))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bBlendIn = TRUE;
    if (nParameters > 3 && !g_pVirtualMachine->StackPopInteger(&bBlendIn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        int nBlendMode = 0;
        if (bBlendIn == FALSE)
        {
            nBlendMode = 2;
        }
        pParameters->SetInteger(0, nAnimation);
        pParameters->SetInteger(2, nLoops);
        pParameters->SetInteger(7, nBlendMode);
        pParameters->SetBool(4, bPlayNext);
        pCommand->SetCommandId(COMMAND_TYPE_PLAY_ANIMATION);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066FEF0
int CVirtualMachineCommands::ExecuteCommandCommandJumpToObject(int nCommandId, int nParameters)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    unsigned long oidTarget;
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetObjectID(0, oidTarget);
        pCommand->SetCommandId(COMMAND_TYPE_JUMP_TO_OBJECT);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x00670010
int CVirtualMachineCommands::ExecuteCommandCommandJumpToLocation(int nCommandId, int nParameters)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    CScriptLocation* pLocation;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        Math::Vector3f vPosition;
        vPosition.x = pLocation->m_vPosition.x;
        vPosition.y = pLocation->m_vPosition.y;
        vPosition.z = pLocation->m_vPosition.z;
        pParameters->SetVector(0, vPosition);
        Math::Vector3f vOrientation;
        vOrientation.x = pLocation->m_vOrientation.x;
        vOrientation.y = pLocation->m_vOrientation.y;
        vOrientation.z = pLocation->m_vOrientation.z;
        pParameters->SetVector(1, vOrientation);
        pParameters->SetBool(0, TRUE);
        pParameters->SetObjectID(0, pLocation->m_oidArea);
        pCommand->SetCommandId(COMMAND_TYPE_JUMP_TO_LOCATION);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
        pLocation = NULL;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x006701B0
int CVirtualMachineCommands::ExecuteCommandCommandUseAbility(int nCommandId, int nParameters)
{
    Math::Vector3f vTarget(0.0f, 0.0f, 0.0f);
    int nAbilityId = 0;
    unsigned long oidTarget = VM_OBJECT_INVALID;
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    if (!g_pVirtualMachine->StackPopInteger(&nAbilityId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopVector(&vTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fConjureTime = -1.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fConjureTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    ECBase::ECString sAbilitySourceItemTag;
    if (!g_pVirtualMachine->StackPopString(&sAbilitySourceItemTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pParameters->SetInteger(0, nAbilityId);
        pParameters->SetObjectID(0, oidTarget);
        pParameters->SetVector(0, vTarget);
        pParameters->SetFloat(0, fConjureTime);
        pParameters->SetObjectID(1, VM_OBJECT_INVALID);
        pParameters->SetString(0, sAbilitySourceItemTag);
        pCommand->SetCommandId(COMMAND_TYPE_USE_ABILITY);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x006704D0
int CVirtualMachineCommands::ExecuteCommandCommandDoEvent(int nCommandId, int nParameters)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    CScriptEvent* pEvent;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEvent != NULL)
    {
        delete pEvent;
        pEvent = NULL;
    }
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pCommand->SetCommandId(COMMAND_TYPE_DO_EVENT);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x0066E9D0
int CVirtualMachineCommands::ExecuteCommandCommandTurn(int nCommandId, int nParameters)
{
    float fFacingDirection = 0.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fFacingDirection))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        if (pCommand != NULL)
        {
            CDataArrays* pParameters = new CDataArrays();
            Math::Vector3f vFacing = Math::AngleToVector(fFacingDirection);
            vFacing.y = vFacing.y * -1.0;
            pParameters->SetVector(0, vFacing);
            pCommand->m_pParameters = pParameters;
            pCommand->SetCommandId(COMMAND_TYPE_TURN);
            pCommand->m_bStatic = FALSE;
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x006703C0
int CVirtualMachineCommands::ExecuteCommandCommandDoFunction(int nCommandId, int nParameters)
{
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    CSCommandHandler* pCommandHandler = pAIMaster->m_pCommandHandler;
    CSAICommand* pCommand = NULL;
    CVirtualMachineScript* pScript;
    if (!g_pVirtualMachine->StackPopCommand_Internal(&pScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pCommandHandler != NULL)
    {
        pCommand = pCommandHandler->NewCommand();
        CDataArrays* pParameters = new CDataArrays();
        pCommand->SetCommandId(COMMAND_TYPE_DO_FUNCTION);
        pCommand->m_pParameters = pParameters;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pCommand != NULL)
    {
        FreeCommand(pCommand);
    }
    return VM_SUCCESS;
}

// PC 0x00673280
int CVirtualMachineCommands::ExecuteCommandCommandMoveToMultiLocations(int nCommandId, int nParameters)
{
    CDataArrays* pParameters = NULL;
    CVirtualMachineArray* pLocations = NULL;
    if (!g_pVirtualMachine->StackPopArray(&pLocations))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bRunToLocation;
    if (!g_pVirtualMachine->StackPopInteger(&bRunToLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nStartingWP;
    if (!g_pVirtualMachine->StackPopInteger(&nStartingWP))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bLoop = FALSE;
    if (!g_pVirtualMachine->StackPopInteger(&bLoop))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nLocations = pLocations->GetSize();
    CVirtualMachineEngineStructureArray* pStructures = pLocations->GetEngineStructureArray();
    CSAICommand* pCommand = NULL;
    CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
    if (pAIMaster->m_pCommandHandler != NULL)
    {
        pCommand = pAIMaster->m_pCommandHandler->NewCommand();
        pParameters = new CDataArrays();
        pCommand->SetCommandId(COMMAND_TYPE_RECOVER);
        pCommand->m_pParameters = pParameters;
        for (int nLocation = 0; nLocation < nLocations; nLocation++)
        {
            CScriptLocation* pLocation = (CScriptLocation*)pStructures->GetAt(nLocation);
            if (pLocation != NULL)
            {
                pParameters->SetVector(nLocation + 5, Math::Vector3f(pLocation->m_vPosition.x, pLocation->m_vPosition.y, pLocation->m_vPosition.z));
            }
        }
        pParameters->SetInteger(4, nLocations);
        if (nStartingWP >= nLocations)
        {
            nStartingWP = nLocations - 1;
        }
        pParameters->SetInteger(5, nStartingWP);
        pParameters->SetInteger(6, nStartingWP);
        pParameters->SetBool(1, bRunToLocation);
        pParameters->SetBool(15, bLoop);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_COMMAND, pCommand))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pStructures != NULL)
    {
        pStructures->DeleteAllPointers(false);
    }
    if (pLocations != NULL)
    {
        delete pLocations;
        pLocations = NULL;
    }
    FreeCommand(pCommand);
    return VM_SUCCESS;
}

// PC 0x00651270
int CVirtualMachineCommands::ExecuteCommandGetEffectParameter(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_GETEFFECTINTEGER)
    {
        int nValue = -1;
        if (pEffect != NULL)
        {
            nValue = pEffect->GetInteger(nIndex);
        }
        if (!g_pVirtualMachine->StackPushInteger(nValue))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommandId == COMMAND_GETEFFECTFLOAT)
    {
        float fValue = -1.0f;
        if (pEffect != NULL)
        {
            fValue = pEffect->GetFloat(nIndex);
        }
        if (!g_pVirtualMachine->StackPushFloat(fValue))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommandId == COMMAND_GETEFFECTOBJECT)
    {
        unsigned long oidValue = VM_OBJECT_INVALID;
        if (pEffect != NULL)
        {
            oidValue = pEffect->GetObjectID(nIndex);
        }
        if (!g_pVirtualMachine->StackPushObject(oidValue))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommandId == COMMAND_GETEFFECTSTRING)
    {
        ECBase::ECString sValue;
        if (pEffect != NULL)
        {
            sValue = pEffect->GetString(nIndex);
        }
        if (!g_pVirtualMachine->StackPushString(sValue))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x00651430
int CVirtualMachineCommands::ExecuteCommandSetEffectParameter(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_SETEFFECTINTEGER)
    {
        int nValue;
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (pEffect != NULL)
        {
            pEffect->SetInteger(nIndex, nValue);
        }
    }
    else if (nCommandId == COMMAND_SETEFFECTFLOAT)
    {
        float fValue;
        if (!g_pVirtualMachine->StackPopFloat(&fValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (pEffect != NULL)
        {
            pEffect->SetFloat(nIndex, fValue);
        }
    }
    else if (nCommandId == COMMAND_SETEFFECTOBJECT)
    {
        unsigned long oidValue;
        if (!g_pVirtualMachine->StackPopObject(&oidValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (pEffect != NULL)
        {
            pEffect->SetObjectID(nIndex, oidValue);
        }
    }
    else if (nCommandId == COMMAND_SETEFFECTSTRING)
    {
        ECBase::ECString sValue;
        if (!g_pVirtualMachine->StackPopString(&sValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (pEffect != NULL)
        {
            pEffect->SetString(nIndex, sValue);
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EFFECT, pEffect))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x0065C270
int CVirtualMachineCommands::ExecuteCommandGetEffectProperty(int nCommandId, int nParameters)
{
    CGameEffect* pEffect;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nValue = -1;
    if (pEffect != NULL)
    {
        switch (nCommandId)
        {
        case COMMAND_GETEFFECTTYPE:
            nValue = pEffect->m_nType;
            break;
        case COMMAND_GETEFFECTDURATIONTYPE:
            nValue = pEffect->m_nDurationType;
            break;
        case COMMAND_GETEFFECTID:
            nValue = pEffect->m_nId;
            break;
        case COMMAND_GETEFFECTABILITYID:
            nValue = pEffect->m_nAbilityId;
            break;
        case COMMAND_GETEFFECTFLAGS:
            nValue = pEffect->GetFlags();
            break;
        case COMMAND_GETEFFECTANIMATION:
            nValue = pEffect->GetAnimation();
            break;
        case COMMAND_GETEFFECTCREATOR:
            nValue = pEffect->m_oidCreator;
            break;
        }
    }
    if (nCommandId != COMMAND_GETEFFECTCREATOR)
    {
        if (!g_pVirtualMachine->StackPushInteger(nValue))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    else if (!g_pVirtualMachine->StackPushObject(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x0065C360
int CVirtualMachineCommands::ExecuteCommandSetEffectProperty(int nCommandId, int nParameters)
{
    CGameEffect* pEffect;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nValue;
    if (nCommandId != COMMAND_SETEFFECTCREATOR)
    {
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    else
    {
        unsigned long oidCreator;
        if (!g_pVirtualMachine->StackPopObject(&oidCreator))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        nValue = oidCreator;
    }
    if (pEffect != NULL)
    {
        switch (nCommandId)
        {
        case COMMAND_SETEFFECTFLAGS:
            pEffect->m_nFlags = nValue;
            break;
        case COMMAND_SETEFFECTANIMATION:
            pEffect->m_nAnimation = nValue;
            break;
        case COMMAND_SETEFFECTABILITYID:
            pEffect->m_nAbilityId = nValue;
            break;
        case COMMAND_SETEFFECTCREATOR:
            pEffect->SetCreator(nValue);
            break;
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EFFECT, pEffect))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x0065C460
int CVirtualMachineCommands::ExecuteCommandEffect(int nCommandId, int nParameters)
{
    int nType = EFFECT_TYPE_INVALID;
    if (!g_pVirtualMachine->StackPopInteger(&nType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = new CGameEffect(nType);
    CGameObject* pObject;
    GameObjectArray* pObjectArray = g_pAppManager->m_pObjectArray;
    if (pObjectArray->GetGameObject(m_oidObject, &pObject) == GameObjectArray::SUCCESS && pObject != NULL)
    {
        CSEffectHandler::SetEffectCreator(pEffect, m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EFFECT, pEffect))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x00660650
int CVirtualMachineCommands::ExecuteCommandSetEffectEngineParameter(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    int nIndex;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = 0.0f;
    Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
    int nValue = 0;
    unsigned long oidValue = VM_OBJECT_INVALID;
    switch (nCommandId)
    {
    case COMMAND_SETEFFECTENGINEINTEGER:
        if (!g_pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        break;
    case COMMAND_SETEFFECTENGINEFLOAT:
        if (!g_pVirtualMachine->StackPopFloat(&fValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        break;
    case COMMAND_SETEFFECTENGINEOBJECT:
        if (!g_pVirtualMachine->StackPopObject(&oidValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        break;
    case COMMAND_SETEFFECTENGINEVECTOR:
        if (!g_pVirtualMachine->StackPopVector(&vValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        break;
    }
    if (pEffect != NULL)
    {
        CDataArrays* pEngineParameters = &pEffect->m_EngineParameters;
        switch (nCommandId)
        {
        case COMMAND_SETEFFECTENGINEINTEGER:
            pEngineParameters->SetInteger(nIndex, nValue);
            break;
        case COMMAND_SETEFFECTENGINEFLOAT:
            pEngineParameters->SetFloat(nIndex, fValue);
            break;
        case COMMAND_SETEFFECTENGINEOBJECT:
            pEngineParameters->SetObjectID(nIndex, oidValue);
            break;
        case COMMAND_SETEFFECTENGINEVECTOR:
            pEngineParameters->SetVector(nIndex, vValue);
            break;
        }
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EFFECT, pEffect))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x00662870
int CVirtualMachineCommands::ExecuteCommandEffectDamage(int nCommandId, int nParameters)
{
    int nDamageType = 0;
    int nFlags = 0;
    int nImpactVFX = 0;
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nFlags))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nImpactVFX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = new CGameEffect(EFFECT_TYPE_DAMAGE);
    pEffect->SetFloat(0, fValue);
    pEffect->SetInteger(0, nDamageType);
    pEffect->SetInteger(1, nFlags);
    pEffect->SetInteger(2, nImpactVFX);
    CGameObject* pObject;
    GameObjectArray* pObjectArray = g_pAppManager->m_pObjectArray;
    if (pObjectArray->GetGameObject(m_oidObject, &pObject) == GameObjectArray::SUCCESS && pObject != NULL)
    {
        CSEffectHandler::SetEffectCreator(pEffect, m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EFFECT, pEffect))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x00662A00
int CVirtualMachineCommands::ExecuteCommandEffectImpact(int nCommandId, int nParameters)
{
    float fDamage;
    unsigned long oidWeapon;
    int nVfx;
    int nAbi;
    int nDamageType;
    if (!g_pVirtualMachine->StackPopFloat(&fDamage))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidWeapon))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nVfx))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAbi))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = new CGameEffect(EFFECT_TYPE_IMPACT);
    pEffect->SetFloat(0, fDamage);
    pEffect->SetObjectID(0, oidWeapon);
    pEffect->SetInteger(0, nVfx);
    pEffect->SetInteger(1, nAbi);
    pEffect->SetInteger(2, nDamageType);
    CGameObject* pObject;
    GameObjectArray* pObjectArray = g_pAppManager->m_pObjectArray;
    if (pObjectArray->GetGameObject(m_oidObject, &pObject) == GameObjectArray::SUCCESS && pObject != NULL)
    {
        CSEffectHandler::SetEffectCreator(pEffect, m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EFFECT, pEffect))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x00662BB0
int CVirtualMachineCommands::ExecuteCommandEffectModifyProperty(int nCommandId, int nParameters)
{
    int nProperty0;
    float fChange0;
    int nProperty1;
    float fChange1;
    int nProperty2;
    float fChange2;
    if (!g_pVirtualMachine->StackPopInteger(&nProperty0))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fChange0))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nProperty1))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fChange1))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nProperty2))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopFloat(&fChange2))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect;
    if (nCommandId == COMMAND_EFFECTMODIFYPROPERTYHOSTILE)
    {
        pEffect = new CGameEffect(EFFECT_TYPE_DECREASE_PROPERTY);
    }
    else
    {
        pEffect = new CGameEffect(EFFECT_TYPE_MODIFY_PROPERTY);
    }
    pEffect->SetInteger(0, nProperty0);
    pEffect->SetFloat(0, fChange0);
    if (nProperty1 > 0)
    {
        pEffect->SetInteger(1, nProperty1);
        pEffect->SetFloat(1, fChange1);
        if (nProperty2 > 0)
        {
            pEffect->SetInteger(2, nProperty2);
            pEffect->SetFloat(2, fChange2);
        }
    }
    CGameObject* pObject;
    GameObjectArray* pObjectArray = g_pAppManager->m_pObjectArray;
    if (pObjectArray->GetGameObject(m_oidObject, &pObject) == GameObjectArray::SUCCESS && pObject != NULL)
    {
        CSEffectHandler::SetEffectCreator(pEffect, m_oidObject);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_EFFECT, pEffect))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pEffect != NULL)
    {
        delete pEffect;
    }
    return VM_SUCCESS;
}

// PC 0x00653EF0
int CVirtualMachineCommands::ExecuteCommandGetM2DAString(int nCommandId, int nParameters)
{
    ECBase::ECString sColumn;
    ECBase::ECString sValue;
    int n2DA = -1;
    ECBase::ECString s2DA;
    int nRow;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sColumn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 3)
    {
        if (!g_pVirtualMachine->StackPopString(&s2DA))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (g_pRules != NULL)
    {
        C2DASource* p2DA;
        if (n2DA != -1)
        {
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            p2DA = p2DArrays->Get2DA(n2DA);
        }
        else
        {
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            p2DA = p2DArrays->Get2DA(s2DA);
        }
        if (p2DA != NULL)
        {
            p2DA->GetString(nRow, sColumn.Trim(L" \t").LowerCase().GetHash(), sValue);
        }
    }
    if (!g_pVirtualMachine->StackPushString(sValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654150
int CVirtualMachineCommands::ExecuteCommandGetM2DAResource(int nCommandId, int nParameters)
{
    ECBase::ECString sColumn;
    ECBase::ECString sValue;
    int n2DA = -1;
    ECBase::ECString s2DA;
    int nRow;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sColumn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 3)
    {
        if (!g_pVirtualMachine->StackPopString(&s2DA))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    C2DASource* p2DA;
    if (n2DA != -1)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(n2DA);
    }
    else
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(s2DA);
    }
    if (p2DA != NULL)
    {
        unsigned int nColumn = sColumn.Trim(L" \t").LowerCase().GetHash();
        p2DA->GetString(nRow, nColumn, sValue);
    }
    if (!g_pVirtualMachine->StackPushResource(sValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006543B0
int CVirtualMachineCommands::ExecuteCommandGetM2DARowIdFromRowIndex(int nCommandId, int nParameters)
{
    int n2DA = -1;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nRowIndex = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nRowIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    ECBase::ECString s2DA;
    if (nParameters > 2)
    {
        if (!g_pVirtualMachine->StackPopString(&s2DA))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    C2DASource* p2DA;
    if (n2DA != -1)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(n2DA);
    }
    else
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(s2DA);
    }
    int nRowId = -1;
    if (p2DA != NULL)
    {
        p2DA->GetIntegerByRowId(nRowIndex, TWODA_COLUMN_ID, nRowId);
    }
    if (!g_pVirtualMachine->StackPushInteger(nRowId))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006544F0
int CVirtualMachineCommands::ExecuteCommandGetM2DAInt(int nCommandId, int nParameters)
{
    int n2DA = -1;
    ECBase::ECString sColumn;
    int nRow = 0;
    int nValue = 0;
    ECBase::ECString s2DA;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sColumn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 3)
    {
        if (!g_pVirtualMachine->StackPopString(&s2DA))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    C2DASource* p2DA;
    if (n2DA != -1)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(n2DA);
    }
    else
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(s2DA);
    }
    if (p2DA != NULL)
    {
        p2DA->GetInteger(nRow, sColumn.Trim(L" \t").LowerCase().GetHash(), nValue);
    }
    if (!g_pVirtualMachine->StackPushInteger(nValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006547C0
int CVirtualMachineCommands::ExecuteCommandGetM2DAFloat(int nCommandId, int nParameters)
{
    int n2DA = -1;
    ECBase::ECString sColumn;
    int nRow = 0;
    float fValue = 0.0f;
    ECBase::ECString s2DA;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sColumn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nRow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 3)
    {
        if (!g_pVirtualMachine->StackPopString(&s2DA))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    C2DASource* p2DA;
    if (n2DA != -1)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(n2DA);
    }
    else
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(s2DA);
    }
    if (p2DA != NULL)
    {
        p2DA->GetFloat(nRow, sColumn.Trim(L" \t").LowerCase().GetHash(), fValue);
    }
    if (!g_pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006549D0
int CVirtualMachineCommands::ExecuteCommandGetM2DARows(int nCommandId, int nParameters)
{
    int n2DA = -1;
    int nRows = 0;
    ECBase::ECString s2DA;
    if (!g_pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1)
    {
        if (!g_pVirtualMachine->StackPopString(&s2DA))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    C2DASource* p2DA;
    if (n2DA != -1)
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(n2DA);
    }
    else
    {
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        p2DA = p2DArrays->Get2DA(s2DA);
    }
    if (p2DA != NULL)
    {
        nRows = p2DA->GetRowCount();
    }
    if (!g_pVirtualMachine->StackPushInteger(nRows))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006596A0
int CVirtualMachineCommands::ExecuteCommandGetTag(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    ECBase::ECString sTag;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppManager->GetGameObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->AsObject() != NULL)
        {
            sTag = pObject->AsObject()->m_sTag;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_AREA)
        {
            sTag = pObject->AsArea()->m_sTag;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MODULE)
        {
            sTag = pObject->AsModule()->m_sTag;
        }
        else if (pObject->m_nObjectType == C_OBJECT_TYPE_MAPLOCATION)
        {
            MapLocation* pMapLocation = pObject->AsMapLocation();
            sTag = pMapLocation->m_attrTag.Get();
        }
    }
    if (!g_pVirtualMachine->StackPushString(sTag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006651C0
int CVirtualMachineCommands::ExecuteCommandSetWorldMapLocationLocName(int nCommandId, int nParameters)
{
    unsigned long oidLocation;
    int nStringID;
    if (!g_pVirtualMachine->StackPopObject(&oidLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStringID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    MapLocation* pLocation = g_pAppManager->GetMapLocationById(oidLocation);
    if (pLocation != NULL)
    {
        TlkString sName(nStringID);
        pLocation->SetName(sName);
    }
    return VM_SUCCESS;
}

// PC 0x0066DC90
int CVirtualMachineCommands::ExecuteCommandSetWorldMapLocationStatus(int nCommandId, int nParameters)
{
    BOOL bSuppressActiveFlash;
    unsigned long oidLocation;
    int nStatus;
    if (!g_pVirtualMachine->StackPopObject(&oidLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nStatus))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bSuppressActiveFlash = FALSE;
    if (nParameters > 2)
    {
        if (!g_pVirtualMachine->StackPopInteger(&bSuppressActiveFlash))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    bool bSuppress = bSuppressActiveFlash != FALSE;
    MapLocation* pLocation = g_pAppManager->GetMapLocationById(oidLocation);
    if (pLocation != NULL)
    {
        pLocation->SetState(nStatus, bSuppress);
    }
    return VM_SUCCESS;
}

// PC 0x00659EE0
int CVirtualMachineCommands::ExecuteCommandUpdateThreatTable(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidEnemy = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidEnemy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fThreatChange = 0.0f;
    if (!g_pVirtualMachine->StackPopFloat(&fThreatChange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_pCombatController->m_ThreatTable.UpdateThreat(oidEnemy, fThreatChange);
    }
    return VM_SUCCESS;
}

// PC 0x00659F80
int CVirtualMachineCommands::ExecuteCommandClearEnemyThreat(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidEnemy = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidEnemy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_pCombatController->m_ThreatTable.ClearEnemy(oidEnemy);
    }
    return VM_SUCCESS;
}

// PC 0x0065A000
int CVirtualMachineCommands::ExecuteCommandGetThreatEnemy(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nIndex = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidEnemy = VM_OBJECT_INVALID;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        CombatController* pCombatController = pCreature->m_pCombatController;
        oidEnemy = pCombatController->m_ThreatTable.GetEnemy(nIndex);
    }
    if (!g_pVirtualMachine->StackPushObject(oidEnemy))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A0A0
int CVirtualMachineCommands::ExecuteCommandGetThreatValueByIndex(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nIndex = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fThreat = 0.0f;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        CombatController* pCombatController = pCreature->m_pCombatController;
        fThreat = pCombatController->m_ThreatTable.GetThreatValue(nIndex);
    }
    if (!g_pVirtualMachine->StackPushFloat(fThreat))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065A140
int CVirtualMachineCommands::ExecuteCommandGetThreatValueByObjectID(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidEnemy = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidEnemy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fThreat = 0.0f;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        CombatController* pCombatController = pCreature->m_pCombatController;
        fThreat = pCombatController->m_ThreatTable.GetThreatValueByObjectID(oidEnemy);
    }
    if (!g_pVirtualMachine->StackPushFloat(fThreat))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066CBA0
int CVirtualMachineCommands::ExecuteCommandGetThreatTableSize(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nSize = 0;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        nSize = pCreature->m_pCombatController->m_ThreatTable.size();
    }
    if (!g_pVirtualMachine->StackPushInteger(nSize))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066DA90
int CVirtualMachineCommands::ExecuteCommandIsInTrigger(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    unsigned long oidTrigger;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidTrigger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bInTrigger = FALSE;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidObject);
    if (pCreature != NULL)
    {
        ECBase::ECDynArray<unsigned int>* pTriggers = &pCreature->m_aTriggers;
        if (pTriggers != NULL)
        {
            bInTrigger = pTriggers->Contains(oidTrigger);
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(bInTrigger))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00673030
int CVirtualMachineCommands::ExecuteCommandClearThreatTable(int nCommandId, int nParameters)
{
    unsigned long oidCreature = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_pCombatController->m_ThreatTable.SetSize(0);
    }
    return VM_SUCCESS;
}

// PC 0x0065DB60
int CVirtualMachineCommands::ExecuteCommandHasConversation(int nCommandId, int nParameters)
{
    BOOL bHasConversation = FALSE;
    unsigned long oidObject = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        bHasConversation = pObject->m_resConversation.IsValid() != FALSE;
    }
    if (!g_pVirtualMachine->StackPushInteger(bHasConversation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0065E230
int CVirtualMachineCommands::ExecuteCommandGetItemAttackRating(int nCommandId, int nParameters)
{
    float fAttackRating = 0.0f;
    unsigned long oidItem = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        g_pRules->Get2DAFloat(TWODA_BASEITEMS, pItem->m_nBaseItem, TWODA_COLUMN_COMBAT_RATING, fAttackRating);
    }
    if (!g_pVirtualMachine->StackPushFloat(fAttackRating))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006668D0
int CVirtualMachineCommands::ExecuteCommandGetRoamLocation(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation = new CScriptLocation();
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pLocation->m_oidArea = pCreature->m_nAreaId;
        pLocation->m_vPosition = Math::Vector3f(pCreature->m_vRoamLocation.x, pCreature->m_vRoamLocation.y, pCreature->m_vRoamLocation.z);
        pLocation->m_vOrientation = Math::Vector3f(0.0f, 0.0f, 0.0f);
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x00666A10
int CVirtualMachineCommands::ExecuteCommandSetRoamLocation(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation;
    unsigned long oidCreature;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_vRoamLocation = Math::Vector3f(pLocation->m_vPosition.x, pLocation->m_vPosition.y, pLocation->m_vPosition.z);
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x00651090
int CVirtualMachineCommands::ExecuteCommandGetCommandIsPlayerIssued(int nCommandId, int nParameters)
{
    CSAICommand* pCommand = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_COMMAND, (void**)&pCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bPlayerIssued = FALSE;
    if (pCommand != NULL)
    {
        bPlayerIssued = pCommand->m_bPlayerIssued;
    }
    if (!g_pVirtualMachine->StackPushInteger(bPlayerIssued))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00669F90
int CVirtualMachineCommands::ExecuteCommandSetItemMaterialType(int nCommandId, int nParameters)
{
    unsigned int nSlot = 0;
    unsigned long oidItem = VM_OBJECT_INVALID;
    int nMaterialType = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nMaterialType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        ECBase::ECDynArray<unsigned int>& aRuneSlots = pItem->m_attrRuneSlots.Get();
        unsigned int nSlots = aRuneSlots.size();
        for (; nSlot < nSlots; nSlot++)
        {
            if (aRuneSlots[nSlot] != INVALID_OBJECT_ID)
            {
                return VM_SUCCESS;
            }
        }
        pItem->SetMaterialType(nMaterialType);
    }
    return VM_SUCCESS;
}

// PC 0x0066D1C0
int CVirtualMachineCommands::ExecuteCommandGetCommandQueueSize(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    int nSize = 0;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        nSize = pObject->m_lstCommands.GetCount();
    }
    if (!g_pVirtualMachine->StackPushInteger(nSize))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0066DD80
int CVirtualMachineCommands::ExecuteCommandIsModalAbilityActive(int nCommandId, int nParameters)
{
    int nAbility = 0x80000000;
    unsigned long oidCreature = VM_OBJECT_INVALID;
    BOOL bActive = FALSE;
    if (!g_pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nAbility))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(oidCreature);
    if (pCreature != NULL)
    {
        CCCreatureStats* pStats = pCreature->m_attrStats.GetValue();
        bActive = pStats->m_aActiveModalAbilities.Contains(nAbility) == true;
    }
    if (!g_pVirtualMachine->StackPushInteger(bActive))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00655B70
int CVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations(int nCommandId, int nParameters)
{
    CScriptLocation* pLocationA;
    CScriptLocation* pLocationB;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocationA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocationB))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fDistance = -1.0f;
    if (pLocationA->m_oidArea == pLocationB->m_oidArea)
    {
        Math::Vector3f vDelta = Math::Vector3f(pLocationB->m_vPosition.x, pLocationB->m_vPosition.y, pLocationB->m_vPosition.z) -
                         Math::Vector3f(pLocationA->m_vPosition.x, pLocationA->m_vPosition.y, pLocationA->m_vPosition.z);
        fDistance = sqrtf(vDelta.x * vDelta.x + vDelta.y * vDelta.y + vDelta.z * vDelta.z);
    }
    if (!g_pVirtualMachine->StackPushFloat(fDistance))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    delete pLocationA;
    delete pLocationB;
    return VM_SUCCESS;
}

// PC 0x0065B2A0
int CVirtualMachineCommands::ExecuteCommandGetLocation(int nCommandId, int nParameters)
{
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptLocation* pLocation = new CScriptLocation();
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        pLocation->m_oidArea = pObject->m_nAreaId;
        pLocation->m_vPosition = pObject->m_vPosition;
        pLocation->m_vOrientation = pObject->m_vOrientation;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065B3B0
int CVirtualMachineCommands::ExecuteCommandSetLocation(int nCommandId, int nParameters)
{
    CScriptLocation* pLocation = NULL;
    unsigned long oidObject;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_nAreaId != pLocation->m_oidArea)
        {
            CCArea* pArea = g_pAppManager->GetAreaById(pLocation->m_oidArea);
            if (pArea != NULL)
            {
                Math::Vector3f vPosition;
                vPosition.x = pLocation->m_vPosition.x;
                vPosition.y = pLocation->m_vPosition.y;
                vPosition.z = pLocation->m_vPosition.z;
                pObject->AddToArea(pArea, vPosition, 0);
            }
        }
        Math::Vector3f vPosition;
        vPosition.x = pLocation->m_vPosition.x;
        vPosition.y = pLocation->m_vPosition.y;
        vPosition.z = pLocation->m_vPosition.z;
        pObject->SetPos(vPosition, false);
        Math::Vector3f vOrientation;
        vOrientation.x = pLocation->m_vOrientation.x;
        vOrientation.y = pLocation->m_vOrientation.y;
        vOrientation.z = pLocation->m_vOrientation.z;
        pObject->SetOrientation(vOrientation);
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x0065CBA0
int CVirtualMachineCommands::ExecuteCommandGetItemPossessedBy(int nCommandId, int nParameters)
{
    unsigned long oidPossessor = VM_OBJECT_INVALID;
    ECBase::ECString sTag;
    if (!g_pVirtualMachine->StackPopObject(&oidPossessor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long oidItem = VM_OBJECT_INVALID;
    if (m_bValidObject == TRUE)
    {
        ItemPossessor* pPossessor = g_pAppManager->GetItemPossessorById(oidPossessor);
        if (pPossessor != NULL)
        {
            CCItem* pItem = pPossessor->FindItemWithTag(sTag);
            if (pItem != NULL)
            {
                oidItem = pItem->GetId();
            }
        }
    }
    if (!g_pVirtualMachine->StackPushObject(oidItem))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666210
int CVirtualMachineCommands::ExecuteCommandCountItemsByTag(int nCommandId, int nParameters)
{
    unsigned long oidPossessor;
    if (!g_pVirtualMachine->StackPopObject(&oidPossessor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    ECBase::ECString sTag;
    unsigned int nCount = 0;
    if (!g_pVirtualMachine->StackPopString(&sTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    ItemPossessor* pPossessor = g_pAppManager->GetItemPossessorById(oidPossessor);
    if (pPossessor != NULL)
    {
        nCount = pPossessor->CountItemsByTag(sTag);
    }
    if (!g_pVirtualMachine->StackPushInteger(nCount))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00653C50
int CVirtualMachineCommands::ExecuteCommandGetTime(int nCommandId, int nParameters)
{
    int nTime = 0;
    if (g_pAppManager != NULL)
    {
        EC::WorldTimer* pWorldTimer = g_pAppManager->m_pWorldTimer;
        if (pWorldTimer != NULL)
        {
            nTime = (int)pWorldTimer->GetTotalTime();
        }
    }
    if (!g_pVirtualMachine->StackPushInteger(nTime))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00665630
int CVirtualMachineCommands::ExecuteCommandSetCreaturesGlobalMaxTimeBeforeDecay(int nCommandId, int nParameters)
{
    int nMilliseconds = 0;
    if (!g_pVirtualMachine->StackPopInteger(&nMilliseconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_SETCREATURES_TIME_BEFORE_DECAY)
    {
        CCCreature::s_nGlobalMaxTimeBeforeDecay = nMilliseconds;
    }
    return VM_SUCCESS;
}

// PC 0x0064EB20
int CVirtualMachineCommands::ExecuteCommandRandomFloat(int nCommandId, int nParameters)
{
    s_nRandomFloatSeed = s_nRandomFloatSeed * RANDOM_FLOAT_MULTIPLIER + RANDOM_FLOAT_INCREMENT;
    int nRandom = (s_nRandomFloatSeed >> 16) & RANDOM_FLOAT_MAX;
    double dScale = 1.0f / RANDOM_FLOAT_MAX;
    float fRandom = (float)(nRandom * dScale);
    if (!g_pVirtualMachine->StackPushFloat(fRandom))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x006608F0
int CVirtualMachineCommands::ExecuteCommandGetArraySize(int nCommandId, int nParameters)
{
    int nSize = 0;
    CVirtualMachineStackElement cElement;
    if (!g_pVirtualMachine->StackPopElement(&cElement))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if ((cElement.m_nType == VM_STACK_INTEGER_ARRAY || cElement.m_nType == VM_STACK_FLOAT_ARRAY ||
         cElement.m_nType == VM_STACK_STRING_ARRAY || cElement.m_nType == VM_STACK_OBJECT_ARRAY ||
         cElement.m_nType == VM_STACK_RESOURCE_ARRAY || cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST ||
         cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 1 || cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 2 ||
         cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 3 || cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 4 ||
         cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 5 || cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 6 ||
         cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 7 || cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 8 ||
         cElement.m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_LAST) &&
        cElement.m_cValue.m_pArray != NULL)
    {
        nSize = cElement.m_cValue.m_pArray->GetSize();
    }
    if (!g_pVirtualMachine->StackPushInteger(nSize))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x0064DFA0
int CVirtualMachineCommands::ExecuteCommandPrintFloat(int nCommandId, int nParameters)
{
    float fValue;
    if (!g_pVirtualMachine->StackPopFloat(&fValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nWidth;
    if (!g_pVirtualMachine->StackPopInteger(&nWidth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nWidth < 18)
    {
        if (nWidth < 0)
        {
            nWidth = 0;
        }
    }
    else
    {
        nWidth = 18;
    }
    int nDecimals;
    if (!g_pVirtualMachine->StackPopInteger(&nDecimals))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nDecimals < 9)
    {
        if (nDecimals < 0)
        {
            nDecimals = 0;
        }
    }
    else
    {
        nDecimals = 9;
    }
    BOOL bPrintToLog;
    if (!g_pVirtualMachine->StackPopInteger(&bPrintToLog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    ECBase::ECString sFormat;
    if (bPrintToLog == FALSE)
    {
        if (nWidth >= 10)
        {
            sFormat.Format(L"<PL> %%%2d.%02df\n", nWidth, nDecimals);
        }
        else
        {
            sFormat.Format(L"<PL> %%%1d.%02df\n", nWidth, nDecimals);
        }
    }
    else
    {
        if (nWidth >= 10)
        {
            sFormat.Format(L"<PL> PRINTFLOAT: %%%2d.%02df\n", nWidth, nDecimals);
        }
        else
        {
            sFormat.Format(L"<PL> PRINTFLOAT: %%%1d.%02df\n", nWidth, nDecimals);
        }
    }
    return VM_SUCCESS;
}

// PC 0x0066BA00
int CVirtualMachineCommands::ExecuteCommandSetName(int nCommandId, int nParameters)
{
    unsigned long oidObject = VM_OBJECT_INVALID;
    ECBase::ECString sName;
    if (!g_pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCObject* pObject = g_pAppManager->GetObjectById(oidObject);
    if (pObject != NULL)
    {
        if (pObject->m_sTag == L"gen00fl_dog")
        {
            CCParty* pParty = g_pAppManager->GetParty();
            if (pParty != NULL)
            {
                pParty->m_sDogName = sName;
            }
        }
        pObject->m_attrName.Get().SetString(sName);
        pObject->m_attrName.Notify();
    }
    return VM_SUCCESS;
}

// PC 0x00654D70
int CVirtualMachineCommands::ExecuteCommandGetCurrentScriptResource(int nCommandId, int nParameters)
{
    ECBase::ECString sScript(ECBase::ECString(g_pVirtualMachine->m_aScripts[g_pVirtualMachine->GetRecursionLevel()].m_sName + L".ncs"));
    if (!g_pVirtualMachine->StackPushResource(sScript))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00654E40
int CVirtualMachineCommands::ExecuteCommandAdditemsubitem(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    int nSlot;
    unsigned long oidRune;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopObject(&oidRune))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSlot))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        AttachRuneToItemMessage cMessage;
        cMessage.m_nSlot = nSlot;
        cMessage.m_nRuneId = oidRune;
        pItem->HandleMessage(cMessage);
    }
    return VM_SUCCESS;
}

// PC 0x00654F30
int CVirtualMachineCommands::ExecuteCommandRemoveitemsubitem(int nCommandId, int nParameters)
{
    unsigned long oidItem;
    int nSlot;
    if (!g_pVirtualMachine->StackPopObject(&oidItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopInteger(&nSlot))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCItem* pItem = g_pAppManager->GetItemById(oidItem);
    if (pItem != NULL)
    {
        DetachRuneFromItemMessage cMessage;
        cMessage.m_nSlot = nSlot;
        pItem->HandleMessage(cMessage);
    }
    return VM_SUCCESS;
}

// PC 0x00661E50
int CVirtualMachineCommands::ExecuteCommandSetProjectileImpactEvent(int nCommandId, int nParameters)
{
    unsigned long oidProjectile = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidProjectile))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptEvent* pEvent = NULL;
    if (!g_pVirtualMachine->StackPopEngineStructure(ENGINE_STRUCTURE_EVENT, (void**)&pEvent))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCProjectile* pProjectile = g_pAppManager->GetProjectileById(oidProjectile);
    if (pProjectile != NULL)
    {
        if (pEvent != NULL)
        {
            pProjectile->m_pImpactEvent = new CScriptEvent(*pEvent);
        }
    }
    if (pEvent != NULL)
    {
        delete pEvent;
    }
    return VM_SUCCESS;
}

// PC 0x00663AB0
int CVirtualMachineCommands::ExecuteCommandShowCraftingGUI(int nCommandId, int nParameters)
{
    if (nCommandId == COMMAND_SHOWCRAFTINGGUI)
    {
        int nCraftingType = 0;
        if (!g_pVirtualMachine->StackPopInteger(&nCraftingType))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (nCraftingType != 0)
        {
            Messages::Send(ShowCraftingGUIMessage(nCraftingType), g_pAppManager->m_pGUISystem);
        }
    }
    return VM_SUCCESS;
}

// PC 0x0064E7B0
int CVirtualMachineCommands::ExecuteCommandScreenshot(int nCommandId, int nParameters)
{
    ECBase::ECString sFileName;
    ECBase::ECString sPath;
    BOOL bHideConsole = FALSE;
    if (!g_pVirtualMachine->StackPopString(&sFileName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pVirtualMachine->StackPopString(&sPath))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2 && !g_pVirtualMachine->StackPopInteger(&bHideConsole))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return VM_SUCCESS;
}

// PC 0x00666650
int CVirtualMachineCommands::ExecuteCommandGetFollowerWouldBeLocation(int nCommandId, int nParameters)
{
    unsigned long oidFollower = VM_OBJECT_INVALID;
    if (!g_pVirtualMachine->StackPopObject(&oidFollower))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    Math::Vector3f vPosition(0.0f, 0.0f, 0.0f);
    bool bFound = g_pAppManager->GetParty()->GetPlayerFormationPosition(oidFollower, vPosition);
    CScriptLocation* pLocation = new CScriptLocation();
    if (bFound)
    {
        CCCreature* pPlayer = g_pAppManager->GetPlayerCreature();
        pLocation->m_oidArea = pPlayer->m_nAreaId;
        pLocation->m_vPosition = vPosition;
        pLocation->m_vOrientation = pPlayer->m_vOrientation;
    }
    if (!g_pVirtualMachine->StackPushEngineStructure(ENGINE_STRUCTURE_LOCATION, pLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    if (pLocation != NULL)
    {
        delete pLocation;
    }
    return VM_SUCCESS;
}

// PC 0x006535C0
void CVirtualMachineCommands::DebugGUISendMessageTo(char* pMessage, int nSize)
{
    g_pAppManager->m_pNetLayer->SendMessageToStandardConnection(0, pMessage, nSize);
}

// PC 0x006535F0
int CVirtualMachineCommands::DebugGUIGetMessageFrom(char** ppMessage, int* pnSize)
{
    int nConnectionFrom = 0;
    int nResult = g_pAppManager->m_pNetLayer->GetMessageFromStandardConnection(&nConnectionFrom, ppMessage, pnSize);
    if (nResult != 0 && nResult != 1)
    {
        *pnSize = 4;
        (*ppMessage)[0] = 'D';
        (*ppMessage)[1] = '0';
        (*ppMessage)[2] = 'X';
        (*ppMessage)[3] = 'e';
        return 1;
    }
    return nResult;
}

// PC 0x00668F30
int CVirtualMachineCommands::ExecuteCommandToString(int nCommandId, int nParameters)
{
    ECBase::ECString sResult;
    ECBase::ECString sValue;
    CVirtualMachineStackElement cElement;
    if (!g_pVirtualMachine->StackPopElement(&cElement))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (cElement.m_nType == VM_STACK_INTEGER)
    {
        sResult = cElement.m_cValue.m_nInteger;
    }
    else if (cElement.m_nType == VM_STACK_FLOAT)
    {
        sResult = cElement.m_cValue.m_fFloat;
    }
    else if (cElement.m_nType == VM_STACK_OBJECT)
    {
        CGameObject* pObject = g_pAppManager->GetGameObjectById(cElement.m_cValue.m_oidObject);
        if (pObject != NULL)
        {
            if (pObject->AsObject() != NULL)
            {
                sResult = pObject->AsObject()->m_sTag.CStr();
            }
            else
            {
                sResult = L"OBJECT_INVALID";
            }
        }
    }
    else
    {
        sResult = L"(can not cast variable to string)";
    }
    if (!g_pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return VM_SUCCESS;
}
