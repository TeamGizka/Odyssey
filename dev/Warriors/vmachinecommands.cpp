//
//
//
//
//
//
//
//

#include "exoresman.h"
#include "vmachinecommands.h"
#include "exobase.h"
#include "resgff.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "scriptclasses.h"
#include "cgameobject_ai.h"
#include "cgameeffect.h"
#include "cgameobject.h"
#include "carea.h"
#include "ctrigger.h"
#include "CCreature.h"
#include "cbehaviorcutscenecamera.h"
#include "cplayercreature.h"
#include "scriptevent.h"
#include "ccombatanimation.h"
#include "canimbase.h"
#include "cgameobject_inventory.h"
#include "cgroundpile.h"
#include "ampeffect.h"
#include "ccrusteffect.h"
#include "aimaster.h"
#include "worldtimer.h"
#include "ccombat.h"
#include "cguimanager.h"
#include "cpanelstore.h"
#include "cjournal.h"
#include "crules.h"
#include "ccombatai_npc.h"
#include "ccreatureappearance.h"
#include "resartplaceable.h"
#include "cfloatymanager.h"
#include "cgameobject_soundsource.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "../exosound/exosound.h"
#include "exotlktable.h"
#include "cpanelcombathealth.h"
#include "cconversation.h"
#include "cgameoptions.h"
#include "ccombatstyles.h"
#include "../Aurora/aurscene.h"
#include "cengineanimation.h"
#include "ceffectlisthandler.h"
#include "exomovieplayer.h"
#include "cbehaviorcombatcamera.h"
#include "cstore.h"
#include "ccheckarea.h"
#include "cpanelcombatstyleselector.h"
#include "../Aurora/aurmaterial.h"
#include "cnamegen.h"
#include "../Aurora/aurcamera.h"
#include "ccombatinput.h"
#include "ccombataiqueue.h"
#include "ccombatcd.h"
#include "cwaypoint.h"
#include "cpanelplayerstatus.h"
#include "cguimessagebox.h"
#include "cpanelingameloop.h"
#include "cguiareatransition.h"
#include "csoundobject.h"
#include "canimationsystem.h"
#include "ccamerawaypoint.h"
#include "chint.h"
#include "ccombatlog.h"
#include "ccutscenemoves.h"
#include "cpanelreward.h"
#include "careamap.h"
#include "cpanelmgspecialselect.h"
#include "fafinterp.h"
#include "cpanelscoreboard.h"
#include "cpanelsplashscreens.h"
#include "artplaceable.h"
#include "cpanelloadingscreen.h"
#include "crebootinfo.h"
#include "ctutorial.h"

#include <limits.h>

//
const Vector vSepiaColor(0.753f, 0.465f, 0.262f);
const float fSepiaDesaturation = 0.18f;

//
//
#define GLOBALS_COLUMN_ID               0
#define GLOBALS_COLUMN_TYPE             1
#define SCOREBOARD_COLUMN_SCOREFILE     1
#define SCRIPTEDPROGRESS_COLUMN_STRREF  0
#define CUTSCENEFLAGS_COLUMN_MOVETOTARGET 1
#define CUTSCENEFLAGS_COLUMN_TARGETREORIENTS 2
#define MG_SCORE                        0
#define MG_DEATHS                       1
#define MG_ENEMY_KILLS                  2
#define MG_FRIENDLY_KILLS               3
#define SCRIPTVAR_GLOBAL_OBJECT         0x80000000
#define SCRIPTVAR_BOOLEANS_PER_INT      32
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0047A480
CVirtualMachineCommands::~CVirtualMachineCommands()
{
    delete[] m_pCommands;
    m_pCommands = NULL;
}

// PC 0x004A0E50
void CVirtualMachineCommands::InitializeCommands()
{
    m_pCommands = new CommandFunction[COMMAND_COUNT];
    for (int nCommand = 0; nCommand < COMMAND_COUNT; nCommand++)
    {
        m_pCommands[nCommand] = NULL;
    }

    m_pCommands[COMMAND_ABS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ACOS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ACQUIRE_HENCHMAN_STORE] = &CVirtualMachineCommands::ExecuteCommandAcquireHenchmanStore;
    m_pCommands[COMMAND_ACTION_CAST_SPELL] = &CVirtualMachineCommands::ExecuteCommandActionCastSpell;
    m_pCommands[COMMAND_ACTION_CLOSE_DOOR] = &CVirtualMachineCommands::ExecuteCommandActionCloseDoor;
    m_pCommands[COMMAND_ACTION_DO_COMMAND] = &CVirtualMachineCommands::ExecuteCommandActionDoCommand;
    m_pCommands[COMMAND_ACTION_FOLLOW_CREATURE] = &CVirtualMachineCommands::ExecuteCommandActionFollowCreature;
    m_pCommands[COMMAND_ACTION_FORCE_MOVE_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionMoveToPoint;
    m_pCommands[COMMAND_ACTION_FORCE_MOVE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionMoveToObject;
    m_pCommands[COMMAND_ACTION_GIVE_ITEM] = &CVirtualMachineCommands::ExecuteCommandActionExchangeItem;
    m_pCommands[COMMAND_ACTION_JUMP_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionJumpToPoint;
    m_pCommands[COMMAND_ACTION_JUMP_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionJumpToObject;
    m_pCommands[COMMAND_ACTION_LOCK_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionLockActions;
    m_pCommands[COMMAND_ACTION_MOVE_AWAY_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation;
    m_pCommands[COMMAND_ACTION_MOVE_AWAY_FROM_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromObject;
    m_pCommands[COMMAND_ACTION_MOVE_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionMoveToPoint;
    m_pCommands[COMMAND_ACTION_MOVE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionMoveToObject;
    m_pCommands[COMMAND_ACTION_OPEN_DOOR] = &CVirtualMachineCommands::ExecuteCommandActionOpenDoor;
    m_pCommands[COMMAND_ACTION_PAUSE_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionPauseConversation;
    m_pCommands[COMMAND_ACTION_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandActionPlayAnimation;
    m_pCommands[COMMAND_ACTION_PLAYER_COMBAT] = &CVirtualMachineCommands::ExecuteCommandActionPlayerCombat;
    m_pCommands[COMMAND_ACTION_PLAY_SOUND_2D] = &CVirtualMachineCommands::ExecuteCommandActionPlaySound2D;
    m_pCommands[COMMAND_ACTION_PLAY_SOUND_3D] = &CVirtualMachineCommands::ExecuteCommandActionPlaySound3D;
    m_pCommands[COMMAND_ACTION_PLAY_SOUND_AT_POSITION] = &CVirtualMachineCommands::ExecuteCommandActionPlaySoundAtPosition;
    m_pCommands[COMMAND_ACTION_RANDOM_WALK] = &CVirtualMachineCommands::ExecuteCommandActionRandomWalk;
    m_pCommands[COMMAND_ACTION_RESUME_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionResumeConversation;
    m_pCommands[COMMAND_ACTION_SET_FACING] = &CVirtualMachineCommands::ExecuteCommandActionSetFacing;
    m_pCommands[COMMAND_ACTION_SPEAK_STRING_BY_STR_REF] = &CVirtualMachineCommands::ExecuteCommandActionSpeakStrRef;
    m_pCommands[COMMAND_ACTION_START_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionStartConversation;
    m_pCommands[COMMAND_ACTION_TAKE_ITEM] = &CVirtualMachineCommands::ExecuteCommandActionExchangeItem;
    m_pCommands[COMMAND_ACTION_UNLOCK_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionLockActions;
    m_pCommands[COMMAND_ACTION_WAIT] = &CVirtualMachineCommands::ExecuteCommandActionWait;
    m_pCommands[COMMAND_ACTIVATE_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandActivateHenchman;
    m_pCommands[COMMAND_ADD_COMBAT_STYLE] = &CVirtualMachineCommands::ExecuteCommandAddCombatStyle;
    m_pCommands[COMMAND_ADD_COMBAT_AREA_PARTICIPANT] = &CVirtualMachineCommands::ExecuteCommandAddCombatAreaParticipant;
    m_pCommands[COMMAND_ADD_COMBAT_AREA_TEAM] = &CVirtualMachineCommands::ExecuteCommandAddCombatAreaTeam;
    m_pCommands[COMMAND_ADD_COMBAT_STYLE_POINTS] = &CVirtualMachineCommands::ExecuteCommandAddCombatStylePoints;
    m_pCommands[COMMAND_ADD_KNOWN_RECIPE] = &CVirtualMachineCommands::ExecuteCommandAddKnownRecipe;
    m_pCommands[COMMAND_ALLOW_QUICK_TRAVEL] = &CVirtualMachineCommands::ExecuteCommandAllowQuickTravel;
    m_pCommands[COMMAND_ANGLE_TO_VECTOR] = &CVirtualMachineCommands::ExecuteCommandVectorConversions;
    m_pCommands[COMMAND_ANIMATE_ACCUMULATION_RATIO] = &CVirtualMachineCommands::ExecuteCommandAnimateAccumulationRatio;
    m_pCommands[COMMAND_ANIMATE_BRIGHTENING] = &CVirtualMachineCommands::ExecuteCommandAnimateBrightening;
    m_pCommands[COMMAND_ANIMATE_FOG_COLOUR] = &CVirtualMachineCommands::ExecuteCommandAnimateFogColour;
    m_pCommands[COMMAND_ANIMATE_FOG_NEAR] = &CVirtualMachineCommands::ExecuteCommandAnimateFogNear;
    m_pCommands[COMMAND_ANIMATE_FOG_FAR] = &CVirtualMachineCommands::ExecuteCommandAnimateFogFar;
    m_pCommands[COMMAND_ANIMATE_FORCE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandAnimateForceDistortion;
    m_pCommands[COMMAND_ANIMATE_NOISE] = &CVirtualMachineCommands::ExecuteCommandAnimateNoise;
    m_pCommands[COMMAND_ANIMATE_OCEAN_FRESNEL] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanFresnel;
    m_pCommands[COMMAND_ANIMATE_OCEAN_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanHeight;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_CLIP] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveClip;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_HEIGHTS] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveHeight;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_OFFSETS] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveOffset;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_FREQS] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveFreq;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_DIR_X] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveDirX;
    m_pCommands[COMMAND_ANIMATE_OCEAN_WAVE_DIR_Y] = &CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveDirY;
    m_pCommands[COMMAND_ANIMATE_PIXEL_FLARE_THRESHOLD] = &CVirtualMachineCommands::ExecuteCommandAnimatePixelFlareThreshold;
    m_pCommands[COMMAND_ANIMATE_RESTORE_ROOM_DEFAULTS] = &CVirtualMachineCommands::ExecuteCommandAnimateRestoreRoomDefaults;
    m_pCommands[COMMAND_ANIMATE_SATURATION] = &CVirtualMachineCommands::ExecuteCommandAnimateSaturation;
    m_pCommands[COMMAND_ANIMATE_WIND_DIRECTION] = &CVirtualMachineCommands::ExecuteCommandAnimateWindDirection;
    m_pCommands[COMMAND_ANIMATE_WIND_VARIATION] = &CVirtualMachineCommands::ExecuteCommandAnimateWindVariation;
    m_pCommands[COMMAND_APPLY_EFFECT_IN_RADIUS] = &CVirtualMachineCommands::ExecuteCommandApplyEffectInRadius;
    m_pCommands[COMMAND_APPLY_EFFECT_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandApplyEffectToObject;
    m_pCommands[COMMAND_APPLY_STYLE_ADVANCE_LINE] = &CVirtualMachineCommands::ExecuteCommandApplyStyleAdvanceLine;
    m_pCommands[COMMAND_APPLY_VISUAL_EFFECT_AT_LOCATION] = &CVirtualMachineCommands::ExecuteCommandApplyVisualEffectAtPoint;
    m_pCommands[COMMAND_APPLY_VISUAL_EFFECT_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandApplyVisualEffectToObject;
    m_pCommands[COMMAND_ASIN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_ASSIGN_COMMAND] = &CVirtualMachineCommands::ExecuteCommandAssignCommand;
    m_pCommands[COMMAND_ATTACH_OBJECT_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandAttachObjectToObject;
    m_pCommands[COMMAND_ATAN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_AUR_POST_STRING] = &CVirtualMachineCommands::ExecuteCommandAurPostString;
    m_pCommands[COMMAND_BARK_STRING] = &CVirtualMachineCommands::ExecuteCommandBarkString;
    m_pCommands[COMMAND_BARK_STRING_PLAYING] = &CVirtualMachineCommands::ExecuteCommandBarkStringPlaying;
    m_pCommands[COMMAND_BEGIN_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandBeginConversation;
    m_pCommands[COMMAND_CAN_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableCanUse;
    m_pCommands[COMMAND_CHANGE_COMBAT_BUTTON_STATE] = &CVirtualMachineCommands::ExecuteCommandChangeCombatButtonState;
    m_pCommands[COMMAND_CHANGE_FACTION] = &CVirtualMachineCommands::ExecuteCommandChangeFaction;
    m_pCommands[COMMAND_CHANGE_TO_STANDARD_FACTION] = &CVirtualMachineCommands::ExecuteCommandChangeFaction;
    m_pCommands[COMMAND_CLEAN_CUTSCENE_MOVE_QUEUE] = &CVirtualMachineCommands::ExecuteCommandCleanCutsceneMoveQueue;
    m_pCommands[COMMAND_CLEAR_ALL_ACTIONS] = &CVirtualMachineCommands::ExecuteCommandClearAllActions;
    m_pCommands[COMMAND_CLEAR_ALL_EFFECTS] = &CVirtualMachineCommands::ExecuteCommandClearAllEffects;
    m_pCommands[COMMAND_CLEAR_COMBAT_ANIMATIONS] = &CVirtualMachineCommands::ExecuteCommandClearCombatAnimations;
    m_pCommands[COMMAND_CLEAR_SCORE_BOARD] = &CVirtualMachineCommands::ExecuteCommandClearScoreBoard;
    m_pCommands[COMMAND_CLEAR_AMP_SETTINGS] = &CVirtualMachineCommands::ExecuteCommandClearAMPSettings;
    m_pCommands[COMMAND_CLEAR_DELAY_COMMANDS] = &CVirtualMachineCommands::ExecuteCommandClearDelayCommands;
    m_pCommands[COMMAND_COMBAT_MOVE_CREATURE] = &CVirtualMachineCommands::ExecuteCommandCombatMoveCreature;
    m_pCommands[COMMAND_CONSOLE_COMMAND] = &CVirtualMachineCommands::ExecuteCommandConsoleCommand;
    m_pCommands[COMMAND_CREATE_2DA_EFFECT] = &CVirtualMachineCommands::ExecuteCommandCreate2DAEffect;
    m_pCommands[COMMAND_CREATE_2DA_EFFECT_BY_LABEL] = &CVirtualMachineCommands::ExecuteCommandCreate2DAEffectByLabel;
    m_pCommands[COMMAND_CREATE_CRUST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandCreateCrustEffect;
    m_pCommands[COMMAND_CREATE_GROUND_PILE] = &CVirtualMachineCommands::ExecuteCommandCreateGroundPile;
    m_pCommands[COMMAND_CREATE_ITEM] = &CVirtualMachineCommands::ExecuteCommandCreateDestroyItem;
    m_pCommands[COMMAND_CREATE_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCreateObject;
    m_pCommands[COMMAND_CREATE_RANDOM_REWARD] = &CVirtualMachineCommands::ExecuteCommandCreateRandomReward;
    m_pCommands[COMMAND_CREATE_RANDOM_REWARD_TAG] = &CVirtualMachineCommands::ExecuteCommandCreateRandomReward;
    m_pCommands[COMMAND_DESTROY_ITEM] = &CVirtualMachineCommands::ExecuteCommandCreateDestroyItem;
    m_pCommands[COMMAND_TRANSFER_ITEM] = &CVirtualMachineCommands::ExecuteCommandTransferItem;
    m_pCommands[COMMAND_ZZ_CUT_COMPLETE_QUEST] = &CVirtualMachineCommands::ExecuteCommandCompleteQuest;
    m_pCommands[COMMAND_COS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_CUTSCENE_SET_ANIM_SCALE] = &CVirtualMachineCommands::ExecuteCommandCutsceneAnimScale;
    m_pCommands[COMMAND_CUTSCENE_BOOM] = &CVirtualMachineCommands::ExecuteCommandCutsceneBoom;
    m_pCommands[COMMAND_CUTSCENE_CLEAR_TARGET] = &CVirtualMachineCommands::ExecuteCommandCutsceneClearTarget;
    m_pCommands[COMMAND_CUTSCENE_CAMERA_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneCameraAnimation;
    m_pCommands[COMMAND_CUTSCENE_DOLLY] = &CVirtualMachineCommands::ExecuteCommandCutsceneDolly;
    m_pCommands[COMMAND_CUTSCENE_ENABLE_ALL_TRIGGERS] = &CVirtualMachineCommands::ExecuteCommandCutsceneEnableAllTriggers;
    m_pCommands[COMMAND_CUTSCENE_FORCE_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneForceAnimation;
    m_pCommands[COMMAND_CUTSCENE_GET_DIALOG_SIDE] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetDialogSide;
    m_pCommands[COMMAND_CUTSCENE_GET_LISTENER] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetSpeakerListener;
    m_pCommands[COMMAND_CUTSCENE_GET_OBJECT_ANIM] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectAnim;
    m_pCommands[COMMAND_CUTSCENE_GET_OBJECT_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectHeight;
    m_pCommands[COMMAND_CUTSCENE_GET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetPositionOrientation;
    m_pCommands[COMMAND_CUTSCENE_GET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetPositionOrientation;
    m_pCommands[COMMAND_CUTSCENE_GET_SPEAKER] = &CVirtualMachineCommands::ExecuteCommandCutsceneGetSpeakerListener;
    m_pCommands[COMMAND_CUTSCENE_LOAD_CAMERA] = &CVirtualMachineCommands::ExecuteCommandCutsceneLoadWaypoint;
    m_pCommands[COMMAND_CUTSCENE_LOAD_RIM] = &CVirtualMachineCommands::ExecuteCommandCutsceneLoadRim;
    m_pCommands[COMMAND_CUTSCENE_UNLOAD_RIM] = &CVirtualMachineCommands::ExecuteCommandCutsceneUnloadRim;
    m_pCommands[COMMAND_CUTSCENE_MOVE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCutsceneMoveToObject;
    m_pCommands[COMMAND_CUTSCENE_MOVE_TO_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneMoveToPosition;
    m_pCommands[COMMAND_CUTSCENE_ORBIT_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCutsceneOrbitObject;
    m_pCommands[COMMAND_CUTSCENE_ORBIT_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneOrbitPosition;
    m_pCommands[COMMAND_CUTSCENE_PAN] = &CVirtualMachineCommands::ExecuteCommandCutscenePan;
    m_pCommands[COMMAND_CUTSCENE_WAIT_ON_SOUND_READY] = &CVirtualMachineCommands::ExecuteCommandCutsceneWaitOnSoundReady;
    m_pCommands[COMMAND_CUTSCENE_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutscenePlayAnimation;
    m_pCommands[COMMAND_CUTSCENE_PROP_ATTACH] = &CVirtualMachineCommands::ExecuteCommandCutscenePropAttach;
    m_pCommands[COMMAND_CUTSCENE_PROP_DETACH] = &CVirtualMachineCommands::ExecuteCommandCutscenePropDetach;
    m_pCommands[COMMAND_CUTSCENE_PROP_LOAD] = &CVirtualMachineCommands::ExecuteCommandCutscenePropLoad;
    m_pCommands[COMMAND_CUTSCENE_PROP_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutscenePropPlayAnimation;
    m_pCommands[COMMAND_CUTSCENE_PROP_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutscenePropSetPosition;
    m_pCommands[COMMAND_CUTSCENE_PROP_SET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutscenePropSetOrientation;
    m_pCommands[COMMAND_CUTSCENE_PROP_UNLOAD] = &CVirtualMachineCommands::ExecuteCommandCutscenePropUnload;
    m_pCommands[COMMAND_ZZ_CUT_GET_AREA_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneResetZoomOnConversation;
    m_pCommands[COMMAND_CUTSCENE_ROLL] = &CVirtualMachineCommands::ExecuteCommandCutsceneRoll;
    m_pCommands[COMMAND_CUTSCENE_SET_ZOOM] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetZoom;
    m_pCommands[COMMAND_CUTSCENE_SET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetOrientation;
    m_pCommands[COMMAND_CUTSCENE_STOP_ORBIT] = &CVirtualMachineCommands::ExecuteCommandCutsceneStopOrbit;
    m_pCommands[COMMAND_CUTSCENE_STOP] = &CVirtualMachineCommands::ExecuteCommandCutsceneStop;
    m_pCommands[COMMAND_CUTSCENE_STUNT_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneStuntAnimation;
    m_pCommands[COMMAND_CUTSCENE_STUNT_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetStuntPosition;
    m_pCommands[COMMAND_CUTSCENE_STUNT_SET_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneSetStuntOrientation;
    m_pCommands[COMMAND_CUTSCENE_DIALOG_SHOT] = &CVirtualMachineCommands::ExecuteCommandCutsceneDialogShot;
    m_pCommands[COMMAND_CUTSCENE_DIALOG_SHOT_VERIFIED] = &CVirtualMachineCommands::ExecuteCommandCutsceneDialogShot;
    m_pCommands[COMMAND_CUTSCENE_TARGET_MIDPOINT] = &CVirtualMachineCommands::ExecuteCommandCutsceneTargetMidpoint;
    m_pCommands[COMMAND_CUTSCENE_TARGET_POSITION] = &CVirtualMachineCommands::ExecuteCommandCutsceneTargetPosition;
    m_pCommands[COMMAND_CUTSCENE_TARGET_OBJECT] = &CVirtualMachineCommands::ExecuteCommandCutsceneTargetObject;
    m_pCommands[COMMAND_CUTSCENE_TILT] = &CVirtualMachineCommands::ExecuteCommandCutsceneTilt;
    m_pCommands[COMMAND_CUTSCENE_TRUCK] = &CVirtualMachineCommands::ExecuteCommandCutsceneTruck;
    m_pCommands[COMMAND_CUTSCENE_GET_WAYPOINT_ORIENTATION] = &CVirtualMachineCommands::ExecuteCommandCutsceneWaypointOrientation;
    m_pCommands[COMMAND_CUTSCENE_ZOOM] = &CVirtualMachineCommands::ExecuteCommandCutsceneZoom;
    m_pCommands[COMMAND_D_10] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_100] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_12] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_2] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_20] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_3] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_4] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_6] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_D_8] = &CVirtualMachineCommands::ExecuteCommandRollDice;
    m_pCommands[COMMAND_DEACTIVATE_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandDeactivateHenchman;
    m_pCommands[COMMAND_DELAY_COMMAND] = &CVirtualMachineCommands::ExecuteCommandDelayCommand;
    m_pCommands[COMMAND_DELETE_LOCAL_INT] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_STRING] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DELETE_LOCAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandDeleteVarLocal;
    m_pCommands[COMMAND_DESIGNER_ASSERT] = &CVirtualMachineCommands::ExecuteCommandDesignerAssert;
    m_pCommands[COMMAND_DESTROY_CRUST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandDestroyCrustEffect;
    m_pCommands[COMMAND_DESTROY_OBJECT] = &CVirtualMachineCommands::ExecuteCommandDestroyObject;
    m_pCommands[COMMAND_DETACH_OBJECT] = &CVirtualMachineCommands::ExecuteCommandDetachObject;
    m_pCommands[COMMAND_SHOW_DIALOG_BOX] = &CVirtualMachineCommands::ExecuteCommandDialogBox;
    m_pCommands[COMMAND_DISABLE_ALL_COMBAT_BUTTONS] = &CVirtualMachineCommands::ExecuteCommandDisableAllCombatButtons;
    m_pCommands[COMMAND_SET_DISABLE_COMBAT_AI] = &CVirtualMachineCommands::ExecuteCommandDisableCombatAI;
    m_pCommands[COMMAND_DISABLE_EVADE] = &CVirtualMachineCommands::ExecuteCommandDisableEvade;
    m_pCommands[COMMAND_SET_DISABLE_CREATURE_COMBAT_AI] = &CVirtualMachineCommands::ExecuteCommandDisableCreatureCombatAI;
    m_pCommands[COMMAND_DISABLE_HEXGRID] = &CVirtualMachineCommands::ExecuteCommandDisableHexgrid;
    m_pCommands[COMMAND_DISABLE_MUSIC_STATE_CHANGES] = &CVirtualMachineCommands::ExecuteCommandDisableMusicStateChanges;
    m_pCommands[COMMAND_DISABLE_SOUND_SET] = &CVirtualMachineCommands::ExecuteCommandDisableSoundSet;
    m_pCommands[COMMAND_DISPLAY_FLOATY_FEEDBACK] = &CVirtualMachineCommands::ExecuteCommandDisplayFloatyFeedback;
    m_pCommands[COMMAND_DO_DOOR_ACTION] = &CVirtualMachineCommands::ExecuteCommandDoDoorAction;
    m_pCommands[COMMAND_DO_AUTO_SAVE_PLOT_POINT] = &CVirtualMachineCommands::ExecuteCommandDoAutoSavePlotPoint;
    m_pCommands[COMMAND_DO_AUTO_SAVE] = &CVirtualMachineCommands::ExecuteCommandDoAutoSavePlotPoint;
    m_pCommands[COMMAND_DO_PLACEABLE_OBJECT_ACTION] = &CVirtualMachineCommands::ExecuteCommandDoDoorAction;
    m_pCommands[COMMAND_EFFECT_ABILITY_INCREASE] = &CVirtualMachineCommands::ExecuteCommandEffectAbilityIncrease;
    m_pCommands[COMMAND_EFFECT_ABILITY_DECREASE] = &CVirtualMachineCommands::ExecuteCommandEffectAbilityDecrease;
    m_pCommands[COMMAND_EFFECT_LINK_EFFECTS] = &CVirtualMachineCommands::ExecuteCommandEffectLinkEffects;
    m_pCommands[COMMAND_EFFECT_DAMAGE_CHI] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAMAGE_DRUNK] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAMAGE_FOCUS] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAMAGE_HEALTH] = &CVirtualMachineCommands::ExecuteCommandEffectDamage;
    m_pCommands[COMMAND_EFFECT_DAZED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureStatus;
    m_pCommands[COMMAND_EFFECT_DEATH] = &CVirtualMachineCommands::ExecuteCommandEffectDeath;
    m_pCommands[COMMAND_EFFECT_EVADE] = &CVirtualMachineCommands::ExecuteCommandEffectEvade;
    m_pCommands[COMMAND_EFFECT_MODIFY_CHI] = &CVirtualMachineCommands::ExecuteCommandEffectModChi;
    m_pCommands[COMMAND_EFFECT_MODIFY_CHI_BASE] = &CVirtualMachineCommands::ExecuteCommandEffectModChiBase;
    m_pCommands[COMMAND_EFFECT_MODIFY_HEALTH] = &CVirtualMachineCommands::ExecuteCommandEffectModHealth;
    m_pCommands[COMMAND_EFFECT_MODIFY_HEALTH_BASE] = &CVirtualMachineCommands::ExecuteCommandEffectModHealthBase;
    m_pCommands[COMMAND_EFFECT_MODIFY_FOCUS] = &CVirtualMachineCommands::ExecuteCommandEffectModSecondSight;
    m_pCommands[COMMAND_EFFECT_MODIFY_FOCUS_BASE] = &CVirtualMachineCommands::ExecuteCommandEffectModSecondSightBase;
    m_pCommands[COMMAND_EFFECT_PARALYZED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureStatus;
    m_pCommands[COMMAND_EFFECT_RESURRECTION] = &CVirtualMachineCommands::ExecuteCommandEffectResurrection;
    m_pCommands[COMMAND_EFFECT_SLOWED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureStatus;
    m_pCommands[COMMAND_EFFECT_MOVEMENT_SPEED_INCREASE] = &CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedIncrease;
    m_pCommands[COMMAND_EFFECT_MOVEMENT_SPEED_DECREASE] = &CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedDecrease;
    m_pCommands[COMMAND_EFFECT_POISON] = &CVirtualMachineCommands::ExecuteCommandEffectPoison;
    m_pCommands[COMMAND_ENABLE_ALL_COMBAT_BUTTONS] = &CVirtualMachineCommands::ExecuteCommandEnableAllCombatButtons;
    m_pCommands[COMMAND_ENABLE_DEPTH_OF_FIELD] = &CVirtualMachineCommands::ExecuteCommandEnableDepthOfField;
    m_pCommands[COMMAND_ENABLE_ORIENTATION_CHANGES] = &CVirtualMachineCommands::ExecuteCommandEnableOrientationChanges;
    m_pCommands[COMMAND_CUTSCENE_END] = &CVirtualMachineCommands::ExecuteCommandEndCutscene;
    m_pCommands[COMMAND_END_GAME] = &CVirtualMachineCommands::ExecuteCommandEndGame;
    m_pCommands[COMMAND_END_SPEED_BLUR] = &CVirtualMachineCommands::ExecuteCommandSpeedBlur;
    m_pCommands[COMMAND_EVENT_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandEventConversation;
    m_pCommands[COMMAND_EVENT_SPELL_CAST_AT] = &CVirtualMachineCommands::ExecuteCommandEventSpellCastAt;
    m_pCommands[COMMAND_EVENT_USER_DEFINED] = &CVirtualMachineCommands::ExecuteCommandEventUserDefined;
    m_pCommands[COMMAND_EXECUTE_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandExecuteScript;
    m_pCommands[COMMAND_ZZ_CUT_GET_ALIGNMENT_GOOD_EVIL] = &CVirtualMachineCommands::ExecuteCommandExitPlaceableInput;
    m_pCommands[COMMAND_EXPLORE_AREA] = &CVirtualMachineCommands::ExecuteCommandExploreArea;
    m_pCommands[COMMAND_FABS] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_FADE_OBJECT_ALPHA] = &CVirtualMachineCommands::ExecuteCommandFadeObjectAlpha;
    m_pCommands[COMMAND_FADE_SCREEN] = &CVirtualMachineCommands::ExecuteCommandFadeScreen;
    m_pCommands[COMMAND_FAIL_QUEST] = &CVirtualMachineCommands::ExecuteCommandFailQuest;
    m_pCommands[COMMAND_FEET_TO_METERS] = &CVirtualMachineCommands::ExecuteCommandDistanceConversions;
    m_pCommands[COMMAND_FIND_SUB_STRING] = &CVirtualMachineCommands::ExecuteCommandFindSubString;
    m_pCommands[COMMAND_FINISH_CRUST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandFinishCrustEffect;
    m_pCommands[COMMAND_FLOAT_TO_INT] = &CVirtualMachineCommands::ExecuteCommandFloatToInt;
    m_pCommands[COMMAND_FLOAT_TO_STRING] = &CVirtualMachineCommands::ExecuteCommandFloatToString;
    m_pCommands[COMMAND_GET_2DA_ENTRY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntry;
    m_pCommands[COMMAND_GET_2DA_ENTRY_FLOAT] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntry;
    m_pCommands[COMMAND_GET_2DA_ENTRY_INT] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntry;
    m_pCommands[COMMAND_GET_2DA_ENTRY_INT_BY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString;
    m_pCommands[COMMAND_GET_2DA_ENTRY_FLOAT_BY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString;
    m_pCommands[COMMAND_GET_2DA_ENTRY_STRING_BY_STRING] = &CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString;
    m_pCommands[COMMAND_GET_2DA_NUM_ROWS] = &CVirtualMachineCommands::ExecuteCommandGet2DASize;
    m_pCommands[COMMAND_GET_2DA_NUM_COLUMN] = &CVirtualMachineCommands::ExecuteCommandGet2DASize;
    m_pCommands[COMMAND_GET_E3_NUM] = &CVirtualMachineCommands::ExecuteCommandGetE3Num;
    m_pCommands[COMMAND_GET_ABILITY_SCORE] = &CVirtualMachineCommands::ExecuteCommandGetAbilityScore;
    m_pCommands[COMMAND_GET_ACCUMULATION_RATIO] = &CVirtualMachineCommands::ExecuteCommandGetAccumulationRatio;
    m_pCommands[COMMAND_GET_AGGRESSIVENESS_VALUE] = &CVirtualMachineCommands::ExecuteCommandGetAggressivenessValue;
    m_pCommands[COMMAND_GET_AI_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetAILevel;
    m_pCommands[COMMAND_GET_APPEARANCE] = &CVirtualMachineCommands::ExecuteCommandGetAppearance;
    m_pCommands[COMMAND_GET_AREA] = &CVirtualMachineCommands::ExecuteCommandGetArea;
    m_pCommands[COMMAND_GET_AREA_STATE] = &CVirtualMachineCommands::ExecuteCommandGetAreaState;
    m_pCommands[COMMAND_GET_ART_PLACEABLE_TRANSPARENT] = &CVirtualMachineCommands::ExecuteCommandGetArtPlaceableTransparent;
    m_pCommands[COMMAND_GET_ATTACK_PATTERN] = &CVirtualMachineCommands::ExecuteCommandGetAttackPattern;
    m_pCommands[COMMAND_GET_AUTO_BALANCE] = &CVirtualMachineCommands::ExecuteCommandGetAutoBalance;
    m_pCommands[COMMAND_GET_AVOID_COMBAT_STATE] = &CVirtualMachineCommands::ExecuteCommandGetAvoidCombatState;
    m_pCommands[COMMAND_GET_BLOCKING_DOOR] = &CVirtualMachineCommands::ExecuteCommandGetBlockingDoor;
    m_pCommands[COMMAND_GET_BUILD_NUMBER] = &CVirtualMachineCommands::ExecuteCommandGetBuildNumber;
    m_pCommands[COMMAND_GET_BUILD_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetBuildType;
    m_pCommands[COMMAND_GET_CAMERA_TAG_ENTRY] = &CVirtualMachineCommands::ExecuteCommandGetCameraTag;
    m_pCommands[COMMAND_GET_CAMERA_TAG_REPLIES] = &CVirtualMachineCommands::ExecuteCommandGetCameraTag;
    m_pCommands[COMMAND_GET_CHAPTER] = &CVirtualMachineCommands::ExecuteCommandGetChapter;
    m_pCommands[COMMAND_GET_CHARM] = &CVirtualMachineCommands::ExecuteCommandGetCharm;
    m_pCommands[COMMAND_GET_CHI] = &CVirtualMachineCommands::ExecuteCommandGetChi;
    m_pCommands[COMMAND_GET_CLASS] = &CVirtualMachineCommands::ExecuteCommandGetClassInformation;
    m_pCommands[COMMAND_GET_COMBAT_AREA_PARTICIPANT_BY_INDEX] = &CVirtualMachineCommands::ExecuteCommandGetCombatAreaParticipantByIndex;
    m_pCommands[COMMAND_GET_COMBAT_AREA_PARTICIPANT_BY_TAG] = &CVirtualMachineCommands::ExecuteCommandGetCombatAreaParticipantByTag;
    m_pCommands[COMMAND_GET_COMBAT_AREA_TOTAL_PARTICIPANTS] = &CVirtualMachineCommands::ExecuteCommandGetCombatAreaTotalParticipants;
    m_pCommands[COMMAND_GET_COMBAT_COUNTER] = &CVirtualMachineCommands::ExecuteCommandGetCombatCounter;
    m_pCommands[COMMAND_GET_COMBAT_NEUTRAL_BEHAVIOR] = &CVirtualMachineCommands::ExecuteCommandGetCombatNeutralBehavior;
    m_pCommands[COMMAND_GET_COMBAT_PROB_ATTACK] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_BLOCK] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_HEAL] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_MOVE] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_SWITCH_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_PROB_IDLE] = &CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities;
    m_pCommands[COMMAND_GET_COMBAT_STYLE_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetCombatStyleLevel;
    m_pCommands[COMMAND_GET_COMBAT_TEAM] = &CVirtualMachineCommands::ExecuteCommandGetCombatTeam;
    m_pCommands[COMMAND_GET_COMBAT_TEMPLATE] = &CVirtualMachineCommands::ExecuteCommandGetCombatTemplate;
    m_pCommands[COMMAND_GET_COMBAT_TIMER_CURRENT] = &CVirtualMachineCommands::ExecuteCommandGetCombatTimerCurrent;
    m_pCommands[COMMAND_GET_COMBAT_TIMER_ON] = &CVirtualMachineCommands::ExecuteCommandGetCombatTimerOn;
    m_pCommands[COMMAND_GET_COMMANDABLE] = &CVirtualMachineCommands::ExecuteCommandGetCommandable;
    m_pCommands[COMMAND_GET_CONVERSATION_NUMBER] = &CVirtualMachineCommands::ExecuteCommandGetConversationNumber;
    m_pCommands[COMMAND_GET_CONVERSATION_OWNER_FOR_CAMERA] = &CVirtualMachineCommands::ExecuteCommandGetConversationOwnerForCamera;
    m_pCommands[COMMAND_GET_CONVERSATION_RESREF] = &CVirtualMachineCommands::ExecuteCommandGetConversationResref;
    m_pCommands[COMMAND_GET_CREATURE_RANK] = &CVirtualMachineCommands::ExecuteCommandGetCreatureRank;
    m_pCommands[COMMAND_GET_CREATURE_SIZE] = &CVirtualMachineCommands::ExecuteCommandGetCreatureSize;
    m_pCommands[COMMAND_GET_CURRENT_ACTION] = &CVirtualMachineCommands::ExecuteCommandGetCurrentAction;
    m_pCommands[COMMAND_GET_CURRENT_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetCurrentStyle;
    m_pCommands[COMMAND_GET_CURRENT_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandGetCurrentCombatArea;
    m_pCommands[COMMAND_GET_CUTSCENE_FROM_SCRIPT_COMMAND] = &CVirtualMachineCommands::ExecuteCommandGetCutsceneFromScriptCommand;
    m_pCommands[COMMAND_GET_DAMAGE_DEALT_BY_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetDamageDealtByType;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN] = &CVirtualMachineCommands::ExecuteCommandGetDistanceBetween;
    m_pCommands[COMMAND_GET_DISTANCE_BETWEEN_LOCATIONS] = &CVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations;
    m_pCommands[COMMAND_GET_DISTANCE_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetDistanceToObject;
    m_pCommands[COMMAND_GET_CREATURE_EMOTIONAL_STATE] = &CVirtualMachineCommands::ExecuteCommandGetSetCreatureEmotionalState;
    m_pCommands[COMMAND_GET_EFFECT_CREATOR] = &CVirtualMachineCommands::ExecuteCommandGetEffectCreator;
    m_pCommands[COMMAND_GET_EFFECT_DURATION_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetEffectDurationType;
    m_pCommands[COMMAND_GET_EFFECT_SPELL_ID] = &CVirtualMachineCommands::ExecuteCommandGetEffectSpellId;
    m_pCommands[COMMAND_GET_EFFECT_SUB_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetEffectSubType;
    m_pCommands[COMMAND_GET_EFFECT_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetEffectType;
    m_pCommands[COMMAND_GET_ENTERING_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetEnteringObject;
    m_pCommands[COMMAND_GET_EXITING_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetExitingObject;
    m_pCommands[COMMAND_GET_FACING_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandLocationAccess;
    m_pCommands[COMMAND_GET_FACING] = &CVirtualMachineCommands::ExecuteCommandGetFacing;
    m_pCommands[COMMAND_GET_FACTION] = &CVirtualMachineCommands::ExecuteCommandGetFaction;
    m_pCommands[COMMAND_GET_FAVORED_MOVE] = &CVirtualMachineCommands::ExecuteCommandGetFavoredMove;
    m_pCommands[COMMAND_GET_FILE_EXISTS] = &CVirtualMachineCommands::ExecuteCommandGetFileExists;
    m_pCommands[COMMAND_GET_FIRST_EFFECT] = &CVirtualMachineCommands::ExecuteCommandGetEffect;
    m_pCommands[COMMAND_GET_FIRST_IN_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetInObject;
    m_pCommands[COMMAND_GET_FIRST_ITEM_IN_INVENTORY] = &CVirtualMachineCommands::ExecuteCommandGetItem;
    m_pCommands[COMMAND_GET_FIRST_OBJECT_IN_SHAPE] = &CVirtualMachineCommands::ExecuteCommandGetObjectInShape;
    m_pCommands[COMMAND_GET_FIRST_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetUse;
    m_pCommands[COMMAND_GET_FOCUS] = &CVirtualMachineCommands::ExecuteCommandGetFocus;
    m_pCommands[COMMAND_GET_FOCUS_TIME] = &CVirtualMachineCommands::ExecuteCommandGetFocusTime;
    m_pCommands[COMMAND_GET_FOCUS_PACKETS] = &CVirtualMachineCommands::ExecuteCommandGetFocusPackets;
    m_pCommands[COMMAND_GET_FOG_COLOUR] = &CVirtualMachineCommands::ExecuteCommandGetFogColour;
    m_pCommands[COMMAND_GET_FOG_FAR] = &CVirtualMachineCommands::ExecuteCommandGetFogFar;
    m_pCommands[COMMAND_GET_FOG_NEAR] = &CVirtualMachineCommands::ExecuteCommandGetFogNear;
    m_pCommands[COMMAND_GET_FORCE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandGetForceDistortion;
    m_pCommands[COMMAND_GET_GAME_DIFFICULTY] = &CVirtualMachineCommands::ExecuteCommandGetGameDifficulty;
    m_pCommands[COMMAND_GET_GEM_IN_AMULET] = &CVirtualMachineCommands::ExecuteCommandGetGemInAmulet;
    m_pCommands[COMMAND_GET_GENDER] = &CVirtualMachineCommands::ExecuteCommandGetGender;
    m_pCommands[COMMAND_GET_GLOBAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GLOBAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GLOBAL_INT] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_GLOBAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GLOBAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_GLOBAL_STRING] = &CVirtualMachineCommands::ExecuteCommandGetVar;
    m_pCommands[COMMAND_GET_GOLD] = &CVirtualMachineCommands::ExecuteCommandGetGold;
    m_pCommands[COMMAND_GET_GOOD_EVIL_VALUE] = &CVirtualMachineCommands::ExecuteCommandGetGoodEvilValue;
    m_pCommands[COMMAND_GET_GORE_SETTING] = &CVirtualMachineCommands::ExecuteCommandGetGoreSetting;
    m_pCommands[COMMAND_GET_HAS_SPELL_EFFECT] = &CVirtualMachineCommands::ExecuteCommandGetHasSpellEffect;
    m_pCommands[COMMAND_GET_HAS_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetHasStyle;
    m_pCommands[COMMAND_GET_HEAD_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetHeadType;
    m_pCommands[COMMAND_GET_HEALTH] = &CVirtualMachineCommands::ExecuteCommandGetHealth;
    m_pCommands[COMMAND_GET_HENCHMAN_AVAILABLE] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanAvailable;
    m_pCommands[COMMAND_GET_HENCHMAN_COMBAT_MODE] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanCombatMode;
    m_pCommands[COMMAND_GET_HENCHMAN_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanLevel;
    m_pCommands[COMMAND_GET_HENCHMAN_STATE] = &CVirtualMachineCommands::ExecuteCommandGetHenchmanState;
    m_pCommands[COMMAND_GET_IN_CUTSCENE_MODE] = &CVirtualMachineCommands::ExecuteCommandGetInCutsceneMode;
    m_pCommands[COMMAND_GET_INITIAL_COMBAT_CAMERA_ANGLE] = &CVirtualMachineCommands::ExecuteCommandGetInitialCombatCameraAngle;
    m_pCommands[COMMAND_GET_INTIMIDATE] = &CVirtualMachineCommands::ExecuteCommandGetIntimidate;
    m_pCommands[COMMAND_GET_INTUITION] = &CVirtualMachineCommands::ExecuteCommandGetIntuition;
    m_pCommands[COMMAND_GET_COMBAT_AREA_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetIsCombatAreaActive;
    m_pCommands[COMMAND_GET_IS_DEAD] = &CVirtualMachineCommands::ExecuteCommandGetIsDead;
    m_pCommands[COMMAND_GET_IS_DOOR_ACTION_POSSIBLE] = &CVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible;
    m_pCommands[COMMAND_GET_IS_ENEMY] = &CVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_DAY] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_DAWN] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_DUSK] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_ENCOUNTER_CREATURE] = &CVirtualMachineCommands::ExecuteCommandGetIsEncounterCreature;
    m_pCommands[COMMAND_GET_IS_FRIEND] = &CVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_IN_COMBAT] = &CVirtualMachineCommands::ExecuteCommandGetIsInCombat;
    m_pCommands[COMMAND_GET_IS_IN_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandGetIsInConversation;
    m_pCommands[COMMAND_GET_IS_LAST_PARTICIPANT_IN_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandGetIsLastParticipantInCombatArea;
    m_pCommands[COMMAND_GET_IS_LIVE_CONTENT_AVAILABLE] = &CVirtualMachineCommands::ExecuteCommandGetIsLiveContentAvailable;
    m_pCommands[COMMAND_GET_IS_NEUTRAL] = &CVirtualMachineCommands::ExecuteCommandGetEmotions;
    m_pCommands[COMMAND_GET_IS_NIGHT] = &CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay;
    m_pCommands[COMMAND_GET_IS_OBJECT_IN_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandGetIsObjectInCombatArea;
    m_pCommands[COMMAND_GET_IS_OBJECT_IN_COMBAT_MODE] = &CVirtualMachineCommands::ExecuteCommandGetIsObjectInCombatMode;
    m_pCommands[COMMAND_GET_IS_OBJECT_VALID] = &CVirtualMachineCommands::ExecuteCommandGetObjectValid;
    m_pCommands[COMMAND_GET_IS_OPEN] = &CVirtualMachineCommands::ExecuteCommandGetIsOpen;
    m_pCommands[COMMAND_GET_IS_PLACEABLE_OBJECT_ACTION_POSSIBLE] = &CVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible;
    m_pCommands[COMMAND_GET_IS_PC] = &CVirtualMachineCommands::ExecuteCommandGetIsPC;
    m_pCommands[COMMAND_GET_IS_SPEED_LOAD_MODE] = &CVirtualMachineCommands::ExecuteCommandGetIsSpeedLoadMode;
    m_pCommands[COMMAND_GET_ITEM_COUNT] = &CVirtualMachineCommands::ExecuteCommandGetItemCount;
    m_pCommands[COMMAND_GET_ITEM_BUY_PRICE] = &CVirtualMachineCommands::ExecuteCommandGetItemPrice;
    m_pCommands[COMMAND_GET_ITEM_SELL_PRICE] = &CVirtualMachineCommands::ExecuteCommandGetItemPrice;
    m_pCommands[COMMAND_GET_JOURNAL_QUEST_EXPERIENCE] = &CVirtualMachineCommands::ExecuteCommandGetJournalQuestExperience;
    m_pCommands[COMMAND_GET_LAST_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandGetLastConversation;
    m_pCommands[COMMAND_GET_LAST_DAMAGER] = &CVirtualMachineCommands::ExecuteCommandGetLastDamager;
    m_pCommands[COMMAND_GET_LAST_DAMAGER_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetLastDamagerStyle;
    m_pCommands[COMMAND_GET_LAST_DISARMED] = &CVirtualMachineCommands::ExecuteCommandGetLastDisarmed;
    m_pCommands[COMMAND_GET_LAST_HOSTILE_ATTACKER] = &CVirtualMachineCommands::ExecuteCommandGetLastHostileAttacker;
    m_pCommands[COMMAND_GET_LAST_KILLER] = &CVirtualMachineCommands::ExecuteCommandGetLastKiller;
    m_pCommands[COMMAND_GET_LAST_LOCKED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastLockedBy;
    m_pCommands[COMMAND_GET_LAST_OPENED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastOpenedBy;
    m_pCommands[COMMAND_GET_ITEM_AQUIRED] = &CVirtualMachineCommands::ExecuteCommandGetItemAquired;
    m_pCommands[COMMAND_GET_LAST_SPEAKER] = &CVirtualMachineCommands::ExecuteCommandGetLastSpeaker;
    m_pCommands[COMMAND_GET_LAST_UNLOCKED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastUnLockedBy;
    m_pCommands[COMMAND_GET_LAST_USED_BY] = &CVirtualMachineCommands::ExecuteCommandGetLastUsedBy;
    m_pCommands[COMMAND_GET_LAST_WORLD_MAP_DESTINATION] = &CVirtualMachineCommands::ExecuteCommandGetLastWorldMapDestination;
    m_pCommands[COMMAND_GET_LEVEL] = &CVirtualMachineCommands::ExecuteCommandGetClassInformation;
    m_pCommands[COMMAND_GET_LOADED_FROM_AREA_TRANSITION] = &CVirtualMachineCommands::ExecuteCommandGetLoadedFromAreaTransition;
    m_pCommands[COMMAND_GET_LOCAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCAL_INT] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_LOCAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_GET_LOCAL_STRING] = &CVirtualMachineCommands::ExecuteCommandGetVarLocal;
    m_pCommands[COMMAND_GET_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetLocation;
    m_pCommands[COMMAND_GET_LOCKED] = &CVirtualMachineCommands::ExecuteCommandGetLocked;
    m_pCommands[COMMAND_GET_LOCK_KEY_REQUIRED] = &CVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_LOCK_KEY_ITEM] = &CVirtualMachineCommands::ExecuteCommandGetLockInfo;
    m_pCommands[COMMAND_GET_MAX_CHI] = &CVirtualMachineCommands::ExecuteCommandGetMaxChi;
    m_pCommands[COMMAND_GET_MAX_FOCUS] = &CVirtualMachineCommands::ExecuteCommandGetMaxFocus;
    m_pCommands[COMMAND_GET_MAX_FOCUS_TIME] = &CVirtualMachineCommands::ExecuteCommandGetMaxFocusTime;
    m_pCommands[COMMAND_GET_MAX_FOCUS_PACKETS] = &CVirtualMachineCommands::ExecuteCommandGetMaxFocusPackets;
    m_pCommands[COMMAND_GET_MAX_HEALTH] = &CVirtualMachineCommands::ExecuteCommandGetMaxHealth;
    m_pCommands[COMMAND_GET_MG_STATS] = &CVirtualMachineCommands::ExecuteCommandGetMGStats;
    m_pCommands[COMMAND_GET_MINIMUM_HEALTH] = &CVirtualMachineCommands::ExecuteCommandGetMinHealth;
    m_pCommands[COMMAND_GET_MOVEMENT_RATE] = &CVirtualMachineCommands::ExecuteCommandGetMovementRate;
    m_pCommands[COMMAND_GET_MUSIC_STATE] = &CVirtualMachineCommands::ExecuteCommandGetMusicState;
    m_pCommands[COMMAND_GET_NEAREST_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEAREST_OBJECT_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetNearestObject;
    m_pCommands[COMMAND_GET_NEXT_EFFECT] = &CVirtualMachineCommands::ExecuteCommandGetEffect;
    m_pCommands[COMMAND_GET_NEXT_IN_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetInObject;
    m_pCommands[COMMAND_GET_NEXT_ITEM_IN_INVENTORY] = &CVirtualMachineCommands::ExecuteCommandGetItem;
    m_pCommands[COMMAND_GET_NEXT_OBJECT_IN_SHAPE] = &CVirtualMachineCommands::ExecuteCommandGetObjectInShape;
    m_pCommands[COMMAND_GET_NEXT_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetUse;
    m_pCommands[COMMAND_GET_NOISE] = &CVirtualMachineCommands::ExecuteCommandGetNoise;
    m_pCommands[COMMAND_GET_NUMBER_OF_STYLES] = &CVirtualMachineCommands::ExecuteCommandGetNumberOfStyles;
    m_pCommands[COMMAND_GET_OBJECT_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetObjectActive;
    m_pCommands[COMMAND_GET_OBJECT_BY_TAG] = &CVirtualMachineCommands::ExecuteCommandGetObjectByTag;
    m_pCommands[COMMAND_GET_OBJECT_CONVERSATION_RESREF] = &CVirtualMachineCommands::ExecuteCommandGetObjectConversationResref;
    m_pCommands[COMMAND_GET_OBJECT_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandGetObjectScript;
    m_pCommands[COMMAND_GET_OBJECT_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetObjectType;
    m_pCommands[COMMAND_GET_OBTAIN_POWER_UP] = &CVirtualMachineCommands::ExecuteCommandGetObtainPowerUp;
    m_pCommands[COMMAND_GET_OCEAN_FRESNEL] = &CVirtualMachineCommands::ExecuteCommandGetOceanFresnel;
    m_pCommands[COMMAND_GET_OCEAN_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandGetOceanHeight;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_CLIP] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveClip;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_DIR_X] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveDirX;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_DIR_Y] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveDirY;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_FREQ] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveFreq;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveHeight;
    m_pCommands[COMMAND_GET_OCEAN_WAVE_OFFSET] = &CVirtualMachineCommands::ExecuteCommandGetOceanWaveOffset;
    m_pCommands[COMMAND_GET_ONE_LINER_SPEAKER] = &CVirtualMachineCommands::ExecuteCommandGetOneLinerSpeaker;
    m_pCommands[COMMAND_GET_OVERRIDE_COMBAT_STANCE] = &CVirtualMachineCommands::ExecuteCommandGetOverrideCombatStance;
    m_pCommands[COMMAND_GET_OWNER] = &CVirtualMachineCommands::ExecuteCommandGetOwner;
    m_pCommands[COMMAND_ZZ_GET_PLAYER_CREATURE_ALIGNMENT] = &CVirtualMachineCommands::ExecuteCommandGetPCAlignment;
    m_pCommands[COMMAND_GET_PIXEL_FLARE_THRESHOLD_COLOUR] = &CVirtualMachineCommands::ExecuteCommandGetPixelFlareThresholdColour;
    m_pCommands[COMMAND_GET_PIXEL_FLARE_THRESHOLD_MAX_SCALE] = &CVirtualMachineCommands::ExecuteCommandGetPixelFlareThresholdMaxScale;
    m_pCommands[COMMAND_GET_PLACEABLE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandGetPlaceableIllumination;
    m_pCommands[COMMAND_GET_PLAYER] = &CVirtualMachineCommands::ExecuteCommandGetPlayer;
    m_pCommands[COMMAND_GET_PLAYER_CONVERSATION_OWNER] = &CVirtualMachineCommands::ExecuteCommandGetPlayerConversationOwner;
    m_pCommands[COMMAND_GET_PLAYER_CREATURE_COMBAT_TARGET] = &CVirtualMachineCommands::ExecuteCommandGetPlayerCreatureCombatTarget;
    m_pCommands[COMMAND_GET_PLAYER_SEEN_BY_OBJECT] = &CVirtualMachineCommands::ExecuteCommandGetPlayerSeenByObject;
    m_pCommands[COMMAND_GET_PLOT_FLAG] = &CVirtualMachineCommands::ExecuteCommandGetPlotFlag;
    m_pCommands[COMMAND_GET_PLOT_GIVER] = &CVirtualMachineCommands::ExecuteCommandGetPlotGiver;
    m_pCommands[COMMAND_GET_POSITION_FROM_LOCATION] = &CVirtualMachineCommands::ExecuteCommandLocationAccess;
    m_pCommands[COMMAND_GET_POSITION] = &CVirtualMachineCommands::ExecuteCommandGetPosition;
    m_pCommands[COMMAND_GET_PRIOR_ACTIVATION] = &CVirtualMachineCommands::ExecuteCommandGetPriorActivation;
    m_pCommands[COMMAND_GET_QUEST_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetQuestActive;
    m_pCommands[COMMAND_GET_QUEST_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandGetQuestComplete;
    m_pCommands[COMMAND_GET_QUEST_FAILED] = &CVirtualMachineCommands::ExecuteCommandGetQuestFailed;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_XP] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_SILVER] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_TREASURE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_MAX_ITEM] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_POWER_UP_CLASS] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_POWER_UP_CHANCE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_WEIGHT] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_REFRESH_ON_ACTIVATE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_WEIGHT_OVERLOAD] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RANDOM_REWARD_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetRandomReward;
    m_pCommands[COMMAND_GET_RECOVERY_TIME] = &CVirtualMachineCommands::ExecuteCommandGetRecoveryTime;
    m_pCommands[COMMAND_GET_ROOM] = &CVirtualMachineCommands::ExecuteCommandGetRoom;
    m_pCommands[COMMAND_GET_RUNNING_REGISTERED_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandGetRunningRegisteredScript;
    m_pCommands[COMMAND_GET_RUN_SCRIPT_VAR] = &CVirtualMachineCommands::ExecuteCommandGetRunScriptVar;
    m_pCommands[COMMAND_GET_SATURATION] = &CVirtualMachineCommands::ExecuteCommandGetSaturation;
    m_pCommands[COMMAND_GET_SCORE_BOARD_POSITION] = &CVirtualMachineCommands::ExecuteCommandGetScoreBoardPosition;
    m_pCommands[COMMAND_GET_SELECTED_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandGetSelectedHenchman;
    m_pCommands[COMMAND_GET_SELECTED_HENCHMAN_SUBTYPE] = &CVirtualMachineCommands::ExecuteCommandGetSelectedHenchmanSubtype;
    m_pCommands[COMMAND_GET_SPELL_ID] = &CVirtualMachineCommands::ExecuteCommandGetSpellId;
    m_pCommands[COMMAND_GET_SPELL_TARGET_LOCATION] = &CVirtualMachineCommands::ExecuteCommandGetSpellTargetLoc;
    m_pCommands[COMMAND_GET_STANDARD_FACTION] = &CVirtualMachineCommands::ExecuteCommandGetFaction;
    m_pCommands[COMMAND_GET_STATE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetState;
    m_pCommands[COMMAND_ART_PLACEABLE_GET_PREVIOUS_STATE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableGetPreviousState;
    m_pCommands[COMMAND_GET_STRING_BY_STR_REF] = &CVirtualMachineCommands::ExecuteCommandGetStrByStrRef;
    m_pCommands[COMMAND_GET_STRING_LEFT] = &CVirtualMachineCommands::ExecuteCommandGetStringLeft;
    m_pCommands[COMMAND_GET_STRING_LENGTH] = &CVirtualMachineCommands::ExecuteCommandGetStringLength;
    m_pCommands[COMMAND_GET_STRING_LOWER_CASE] = &CVirtualMachineCommands::ExecuteCommandGetStringLowerCase;
    m_pCommands[COMMAND_GET_STRING_RIGHT] = &CVirtualMachineCommands::ExecuteCommandGetStringRight;
    m_pCommands[COMMAND_GET_STRING_UPPER_CASE] = &CVirtualMachineCommands::ExecuteCommandGetStringUpperCase;
    m_pCommands[COMMAND_GET_STYLE] = &CVirtualMachineCommands::ExecuteCommandGetStyle;
    m_pCommands[COMMAND_GET_STYLE_OF_HARMONIC_COMBO] = &CVirtualMachineCommands::ExecuteCommandGetStyleOfHarmonicCombo;
    m_pCommands[COMMAND_GET_STYLE_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetStyleType;
    m_pCommands[COMMAND_GET_SUB_STRING] = &CVirtualMachineCommands::ExecuteCommandGetSubString;
    m_pCommands[COMMAND_GET_SYSTEM_TIME] = &CVirtualMachineCommands::ExecuteCommandGetSystemTime;
    m_pCommands[COMMAND_GET_TAG] = &CVirtualMachineCommands::ExecuteCommandGetTag;
    m_pCommands[COMMAND_GET_TAG_OF_AREA_FROM] = &CVirtualMachineCommands::ExecuteCommandGetTagOfAreaFrom;
    m_pCommands[COMMAND_GET_TASK_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandGetTaskComplete;
    m_pCommands[COMMAND_GET_TASK_GROUP_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandGetTaskGroupActive;
    m_pCommands[COMMAND_GET_TASK_GROUP_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandGetTaskGroupComplete;
    m_pCommands[COMMAND_GET_TIME_HOUR] = &CVirtualMachineCommands::ExecuteCommandGetTimeHour;
    m_pCommands[COMMAND_GET_TIME_MILLISECOND] = &CVirtualMachineCommands::ExecuteCommandGetTimeMillisecond;
    m_pCommands[COMMAND_GET_TIME_MINUTE] = &CVirtualMachineCommands::ExecuteCommandGetTimeMinute;
    m_pCommands[COMMAND_GET_TIME_PLAYED] = &CVirtualMachineCommands::ExecuteCommandGetTimePlayed;
    m_pCommands[COMMAND_GET_TIME_SECOND] = &CVirtualMachineCommands::ExecuteCommandGetTimeSecond;
    m_pCommands[COMMAND_GET_TOTAL_DAMAGE_DEALT] = &CVirtualMachineCommands::ExecuteCommandGetTotalDamageDealt;
    m_pCommands[COMMAND_GET_TRANSITION_TARGET] = &CVirtualMachineCommands::ExecuteCommandGetWaypointByTrigger;
    m_pCommands[COMMAND_GET_TUTORIAL_MODE] = &CVirtualMachineCommands::ExecuteCommandGetTutorialMode;
    m_pCommands[COMMAND_GET_UNSPENT_STYLE_POINTS] = &CVirtualMachineCommands::ExecuteCommandGetUnspentPoints;
    m_pCommands[COMMAND_GET_UNSPENT_ATTRIBUTE_POINTS] = &CVirtualMachineCommands::ExecuteCommandGetUnspentPoints;
    m_pCommands[COMMAND_GET_USE_DEFAULT_DEATH_TYPE] = &CVirtualMachineCommands::ExecuteCommandGetUseDefaultDeathType;
    m_pCommands[COMMAND_GET_USE_DEFAULT_STYLE_AI] = &CVirtualMachineCommands::ExecuteCommandGetUseDefaultStyleAI;
    m_pCommands[COMMAND_GET_USER_DEFINED_EVENT_NUMBER] = &CVirtualMachineCommands::ExecuteCommandGetUserDefinedEventNumber;
    m_pCommands[COMMAND_GET_WAYPOINT_BY_TAG] = &CVirtualMachineCommands::ExecuteCommandGetWaypointByTag;
    m_pCommands[COMMAND_GET_WIND_DIRECTION] = &CVirtualMachineCommands::ExecuteCommandGetWindDirection;
    m_pCommands[COMMAND_GET_WIND_VARIATION] = &CVirtualMachineCommands::ExecuteCommandGetWindVariation;
    m_pCommands[COMMAND_GET_XP] = &CVirtualMachineCommands::ExecuteCommandGetXP;
    m_pCommands[COMMAND_GIVE_GOLD_TO_PLAYER] = &CVirtualMachineCommands::ExecuteCommandGiveGoldToPlayer;
    m_pCommands[COMMAND_GIVE_XP_TO_PLAYER] = &CVirtualMachineCommands::ExecuteCommandGiveXPToPlayer;
    m_pCommands[COMMAND_GET_IS_IN_FOCUS] = &CVirtualMachineCommands::ExecuteCommandGetIsInFocus;
    m_pCommands[COMMAND_HAVE_SAVE_GAMES] = &CVirtualMachineCommands::ExecuteCommandHaveSaveGames;
    m_pCommands[COMMAND_SHOW_HINT] = &CVirtualMachineCommands::ExecuteCommandHint;
    m_pCommands[COMMAND_HOURS_TO_SECONDS] = &CVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_INSERT_STRING] = &CVirtualMachineCommands::ExecuteCommandInsertString;
    m_pCommands[COMMAND_INT_TO_FLOAT] = &CVirtualMachineCommands::ExecuteCommandIntToFloat;
    m_pCommands[COMMAND_INT_TO_HEX_STRING] = &CVirtualMachineCommands::ExecuteCommandIntToHexString;
    m_pCommands[COMMAND_INT_TO_STRING] = &CVirtualMachineCommands::ExecuteCommandIntToString;
    m_pCommands[COMMAND_GET_IS_EFFECT_VALID] = &CVirtualMachineCommands::ExecuteCommandIsEffectValid;
    m_pCommands[COMMAND_GET_IS_ITEM_POSSESSED_BY] = &CVirtualMachineCommands::ExecuteCommandIsItemPossessedBy;
    m_pCommands[COMMAND_IS_CREATURE_IN_VIEW_VOLUME] = &CVirtualMachineCommands::ExecuteCommandIsCreatureInViewVolume;
    m_pCommands[COMMAND_JUMP_TO_LOCATION] = &CVirtualMachineCommands::ExecuteCommandActionJumpToPoint;
    m_pCommands[COMMAND_JUMP_TO_OBJECT] = &CVirtualMachineCommands::ExecuteCommandActionJumpToObject;
    m_pCommands[COMMAND_LOAD_AMP_FILE] = &CVirtualMachineCommands::ExecuteCommandLoadAMPFile;
    m_pCommands[COMMAND_LOAD_TASK_GROUP] = &CVirtualMachineCommands::ExecuteCommandLoadTaskGroup;
    m_pCommands[COMMAND_LOCATION] = &CVirtualMachineCommands::ExecuteCommandLocation;
    m_pCommands[COMMAND_LOCK_COMBAT_TARGET] = &CVirtualMachineCommands::ExecuteCommandLockCombatTarget;
    m_pCommands[COMMAND_LOCK_CURRENT_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandLockCurrentHenchman;
    m_pCommands[COMMAND_LOCK_CURRENT_STYLE] = &CVirtualMachineCommands::ExecuteCommandLockCurrentStyle;
    m_pCommands[COMMAND_LOG] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_LOG_MEMORY] = &CVirtualMachineCommands::ExecuteCommandLogMemory;
    m_pCommands[COMMAND_MAP_STYLE_TO_QUICK_SLOT] = &CVirtualMachineCommands::ExecuteCommandMapStyleToQuickBar;
    m_pCommands[COMMAND_PAUSE_MOVIE] = &CVirtualMachineCommands::ExecuteCommandMoviePause;
    m_pCommands[COMMAND_PLAY_MOVIE] = &CVirtualMachineCommands::ExecuteCommandMoviePlay;
    m_pCommands[COMMAND_PLAY_MOVIE_BLOCKING] = &CVirtualMachineCommands::ExecuteCommandMoviePlayBlocking;
    m_pCommands[COMMAND_STOP_MOVIE] = &CVirtualMachineCommands::ExecuteCommandMovieStop;
    m_pCommands[COMMAND_OBJECT_TO_STRING] = &CVirtualMachineCommands::ExecuteCommandObjectToString;
    m_pCommands[COMMAND_OCEAN_ENABLE] = &CVirtualMachineCommands::ExecuteCommandOceanEnable;
    m_pCommands[COMMAND_OPEN_STORE] = &CVirtualMachineCommands::ExecuteCommandOpenStore;
    m_pCommands[COMMAND_OVERRIDE_BODY_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandOverrideBodyMaterial;
    m_pCommands[COMMAND_OVERRIDE_HEAD_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandOverrideHeadMaterial;
    m_pCommands[COMMAND_PAUSE_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandActionPauseConversation;
    m_pCommands[COMMAND_PAUSE_SOUND] = &CVirtualMachineCommands::ExecuteCommandPauseSound;
    m_pCommands[COMMAND_PERFORM_STYLE_MOVE] = &CVirtualMachineCommands::ExecuteCommandPerformStyleMove;
    m_pCommands[COMMAND_PERFORM_STYLE_MOVE_NO_QUEUE] = &CVirtualMachineCommands::ExecuteCommandPerformStyleMoveNoQueue;
    m_pCommands[COMMAND_PLACEABLE_CAST_SPELL] = &CVirtualMachineCommands::ExecuteCommandPlaceableCastProjectile;
    m_pCommands[COMMAND_PLAY_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandActionPlayAnimation;
    m_pCommands[COMMAND_PLAY_ANIMATION_ADVANCED] = &CVirtualMachineCommands::ExecuteCommandActionPlayAnimation;
    m_pCommands[COMMAND_PLAY_COMBAT_ANIMATION] = &CVirtualMachineCommands::ExecuteCommandPlayCombatAnimation;
    m_pCommands[COMMAND_PLAY_SOUND_2D] = &CVirtualMachineCommands::ExecuteCommandPlaySound2D;
    m_pCommands[COMMAND_PLAY_SOUND_3D] = &CVirtualMachineCommands::ExecuteCommandPlaySound3D;
    m_pCommands[COMMAND_PLAY_SOUND_AT_POSITION] = &CVirtualMachineCommands::ExecuteCommandPlaySoundAtPosition;
    m_pCommands[COMMAND_PLAY_SOUND_SET] = &CVirtualMachineCommands::ExecuteCommandPlaySoundSet;
    m_pCommands[COMMAND_POLYMORPH_PLAYER_TO_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandPolymorphPlayerToHenchman;
    m_pCommands[COMMAND_POW] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_PRELOAD_ROOM] = &CVirtualMachineCommands::ExecuteCommandPreloadRoom;
    m_pCommands[COMMAND_PRINT_FLOAT] = &CVirtualMachineCommands::ExecuteCommandPrintFloat;
    m_pCommands[COMMAND_PRINT_INTEGER] = &CVirtualMachineCommands::ExecuteCommandPrintInteger;
    m_pCommands[COMMAND_WRITE_TIMESTAMPED_LOG_ENTRY] = &CVirtualMachineCommands::ExecuteCommandPrintLogEntry;
    m_pCommands[COMMAND_PRINT_OBJECT] = &CVirtualMachineCommands::ExecuteCommandPrintObject;
    m_pCommands[COMMAND_PRINT_STRING] = &CVirtualMachineCommands::ExecuteCommandPrintString;
    m_pCommands[COMMAND_PRINT_VECTOR] = &CVirtualMachineCommands::ExecuteCommandPrintVector;
    m_pCommands[COMMAND_RANDOM] = &CVirtualMachineCommands::ExecuteCommandRandom;
    m_pCommands[COMMAND_RANDOM_NAME] = &CVirtualMachineCommands::ExecuteCommandRandomName;
    m_pCommands[COMMAND_REMOVE_COMBAT_AREA_PARTICIPANT] = &CVirtualMachineCommands::ExecuteCommandRemoveCombatAreaParticipant;
    m_pCommands[COMMAND_REMOVE_COMBAT_AREA_TEAM] = &CVirtualMachineCommands::ExecuteCommandRemoveCombatAreaTeam;
    m_pCommands[COMMAND_REMOVE_COMBAT_STYLE] = &CVirtualMachineCommands::ExecuteCommandRemoveCombatStyle;
    m_pCommands[COMMAND_REMOVE_EFFECT] = &CVirtualMachineCommands::ExecuteCommandRemoveEffect;
    m_pCommands[COMMAND_REMOVE_FOG_OF_WAR_FROM_CURRENT_AREA] = &CVirtualMachineCommands::ExecuteCommandRemoveFogOfWarFromArea;
    m_pCommands[COMMAND_REMOVE_FROM_ALL_COMBAT_AREAS] = &CVirtualMachineCommands::ExecuteCommandRemoveFromAllCombatAreas;
    m_pCommands[COMMAND_REMOVE_QUEST] = &CVirtualMachineCommands::ExecuteCommandRemoveQuest;
    m_pCommands[COMMAND_REMOVE_SCRIPTED_PROGRESS_STRING] = &CVirtualMachineCommands::ExecuteCommandRemoveScriptedProgressEntry;
    m_pCommands[COMMAND_RESET_CAMERA] = &CVirtualMachineCommands::ExecuteCommandResetCamera;
    m_pCommands[COMMAND_RESET_COMBAT_INPUT] = &CVirtualMachineCommands::ExecuteCommandResetCombatInput;
    m_pCommands[COMMAND_RESET_TASK_GROUP] = &CVirtualMachineCommands::ExecuteCommandLoadTaskGroup;
    m_pCommands[COMMAND_RESTORE_CREATURE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandRestoreCreatureIllumination;
    m_pCommands[COMMAND_RESTORE_CREATURE_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandRestoreCreatureMaterial;
    m_pCommands[COMMAND_RESTORE_FX_STATES] = &CVirtualMachineCommands::ExecuteCommandRestoreFXStates;
    m_pCommands[COMMAND_RESTORE_VISIBILTY_GRAPH] = &CVirtualMachineCommands::ExecuteCommandRestoreVisibilityGraph;
    m_pCommands[COMMAND_ROUNDS_TO_SECONDS] = &CVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_SAVE_COMBAT_RETRY] = &CVirtualMachineCommands::ExecuteCommandSaveCombatRetry;
    m_pCommands[COMMAND_SAVE_VISIBILITY_GRAPH] = &CVirtualMachineCommands::ExecuteCommandSaveVisibilityGraph;
    m_pCommands[COMMAND_SET_ACCUMULATION_RATIO] = &CVirtualMachineCommands::ExecuteCommandSetAccumulationRatio;
    m_pCommands[COMMAND_SET_AGGRESSIVENESS_VALUE] = &CVirtualMachineCommands::ExecuteCommandSetAggressivenessValue;
    m_pCommands[COMMAND_SET_AI_LEVEL] = &CVirtualMachineCommands::ExecuteCommandSetAILevel;
    m_pCommands[COMMAND_SET_ALL_CREATURES_HALF_SHADOW] = &CVirtualMachineCommands::ExecuteCommandSetAllCreaturesHalfShadow;
    m_pCommands[COMMAND_SET_AMULET_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAmuletState;
    m_pCommands[COMMAND_SET_APPEARANCE] = &CVirtualMachineCommands::ExecuteCommandSetAppearance;
    m_pCommands[COMMAND_SET_AREA_FOG_COLOR] = &CVirtualMachineCommands::ExecuteCommandSetAreaFogColor;
    m_pCommands[COMMAND_SET_AREA_MUSIC_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAreaMusicState;
    m_pCommands[COMMAND_SET_AREA_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAreaState;
    m_pCommands[COMMAND_SET_AREA_TRANSITION_MOVIE] = &CVirtualMachineCommands::ExecuteCommandSetAreaTransitionMovie;
    m_pCommands[COMMAND_SET_ART_PLACEABLE_TRANSPARENT] = &CVirtualMachineCommands::ExecuteCommandSetArtPlaceableTransparent;
    m_pCommands[COMMAND_SET_ATTACK_PATTERN] = &CVirtualMachineCommands::ExecuteCommandSetAttackPattern;
    m_pCommands[COMMAND_SET_AVOID_COMBAT_STATE] = &CVirtualMachineCommands::ExecuteCommandSetAvoidCombatState;
    m_pCommands[COMMAND_SET_CALENDAR] = &CVirtualMachineCommands::ExecuteCommandSetCalendar;
    m_pCommands[COMMAND_SET_CAMERA_FACING] = &CVirtualMachineCommands::ExecuteCommandSetCameraLocation;
    m_pCommands[COMMAND_SET_CHAPTER] = &CVirtualMachineCommands::ExecuteCommandSetChapter;
    m_pCommands[COMMAND_SET_CHARM] = &CVirtualMachineCommands::ExecuteCommandSetCharm;
    m_pCommands[COMMAND_SET_CHI] = &CVirtualMachineCommands::ExecuteCommandSetChi;
    m_pCommands[COMMAND_SET_COMBAT_COUNTER] = &CVirtualMachineCommands::ExecuteCommandSetCombatCounter;
    m_pCommands[COMMAND_SET_COMBAT_AREA_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaActive;
    m_pCommands[COMMAND_SET_COMBAT_AREA_COMBAT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaCombatOverride;
    m_pCommands[COMMAND_SET_COMBAT_AREA_CUTSCENE_MODE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaCutsceneMode;
    m_pCommands[COMMAND_SET_COMBAT_AREA_ENTERABLE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaEnterable;
    m_pCommands[COMMAND_SET_COMBAT_AREA_EXITABLE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaExitable;
    m_pCommands[COMMAND_SET_COMBAT_AREA_INVULNERABLE] = &CVirtualMachineCommands::ExecuteCommandSetCombatAreaInvulnerable;
    m_pCommands[COMMAND_SET_COMBAT_COLLISION] = &CVirtualMachineCommands::ExecuteCommandSetCombatCollision;
    m_pCommands[COMMAND_SET_COMBAT_COUNTER_ON] = &CVirtualMachineCommands::ExecuteCommandSetCombatCounterOn;
    m_pCommands[COMMAND_SET_COMBAT_PROBABILITIES] = &CVirtualMachineCommands::ExecuteCommandSetCombatProbabilities;
    m_pCommands[COMMAND_SET_COMBAT_TEAM] = &CVirtualMachineCommands::ExecuteCommandSetCombatTeam;
    m_pCommands[COMMAND_SET_COMBAT_TEMPLATE] = &CVirtualMachineCommands::ExecuteCommandSetCombatTemplate;
    m_pCommands[COMMAND_SET_COMBAT_TIMER_CURRENT] = &CVirtualMachineCommands::ExecuteCommandSetCombatTimerCurrent;
    m_pCommands[COMMAND_SET_COMBAT_TIMER_FINISH] = &CVirtualMachineCommands::ExecuteCommandSetCombatTimerFinish;
    m_pCommands[COMMAND_SET_COMBAT_TIMER_ON] = &CVirtualMachineCommands::ExecuteCommandSetCombatTimerOn;
    m_pCommands[COMMAND_SET_COMBAT_VFX_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetCombatVFXOverride;
    m_pCommands[COMMAND_SET_COMMANDABLE] = &CVirtualMachineCommands::ExecuteCommandSetCommandable;
    m_pCommands[COMMAND_SET_CONVERSATION_AUTO_FACE] = &CVirtualMachineCommands::ExecuteCommandSetConversationAutoFace;
    m_pCommands[COMMAND_SET_CONVERSATION_OWNER_FOR_CAMERA] = &CVirtualMachineCommands::ExecuteCommandSetConversationOwnerForCamera;
    m_pCommands[COMMAND_SET_CREATURE_FULL_SHADOW] = &CVirtualMachineCommands::ExecuteCommandSetCreatureFullShadow;
    m_pCommands[COMMAND_SET_CREATURE_HALF_SHADOW] = &CVirtualMachineCommands::ExecuteCommandSetCreatureHalfShadow;
    m_pCommands[COMMAND_SET_CREATURE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandSetCreatureIllumination;
    m_pCommands[COMMAND_SET_CREATURE_SPEED] = &CVirtualMachineCommands::ExecuteCommandSetCreatureSpeed;
    m_pCommands[COMMAND_SET_CURRENT_STYLE] = &CVirtualMachineCommands::ExecuteCommandSetCurrentStyle;
    m_pCommands[COMMAND_SET_CUT_SCENE_CAMERA_MODE] = &CVirtualMachineCommands::ExecuteCommandSetCutSceneCameraMode;
    m_pCommands[COMMAND_SET_CUSTOM_TOKEN] = &CVirtualMachineCommands::ExecuteCommandSetCustomToken;
    m_pCommands[COMMAND_SET_DECAL_TINT] = &CVirtualMachineCommands::ExecuteCommandSetDecalTint;
    m_pCommands[COMMAND_SET_DEPTH_OF_FIELD] = &CVirtualMachineCommands::ExecuteCommandSetDepthOfField;
    m_pCommands[COMMAND_SET_DO_NOT_ENTER_COMBAT_AREA] = &CVirtualMachineCommands::ExecuteCommandSetDoNotEnterCombatAreas;
    m_pCommands[COMMAND_CUTSCENE_SET_DIALOG_SHOT_CONSTRAINT] = &CVirtualMachineCommands::ExecuteCommandSetDialogShotConstraint;
    m_pCommands[COMMAND_SET_CREATURE_EMOTIONAL_STATE] = &CVirtualMachineCommands::ExecuteCommandGetSetCreatureEmotionalState;
    m_pCommands[COMMAND_SET_FACING] = &CVirtualMachineCommands::ExecuteCommandSetFacing;
    m_pCommands[COMMAND_SET_FACING_POINT] = &CVirtualMachineCommands::ExecuteCommandSetFacing;
    m_pCommands[COMMAND_SET_FACTION_REPUTATION] = &CVirtualMachineCommands::ExecuteCommandSetFactionReputation;
    m_pCommands[COMMAND_SET_FAVORED_MOVE] = &CVirtualMachineCommands::ExecuteCommandSetFavoredMove;
    m_pCommands[COMMAND_SET_FLOATING_TEXT_ALPHA] = &CVirtualMachineCommands::ExecuteCommandSetFloatingTextAlpha;
    m_pCommands[COMMAND_SET_FOG_COLOUR] = &CVirtualMachineCommands::ExecuteCommandSetFogColour;
    m_pCommands[COMMAND_SET_FOG_FAR] = &CVirtualMachineCommands::ExecuteCommandSetFogFar;
    m_pCommands[COMMAND_SET_FOG_NEAR] = &CVirtualMachineCommands::ExecuteCommandSetFogNear;
    m_pCommands[COMMAND_SET_FOG_OF_WAR_EXPLORED] = &CVirtualMachineCommands::ExecuteCommandSetFogOfWarExplored;
    m_pCommands[COMMAND_SET_FORCE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandSetForceDistortion;
    m_pCommands[COMMAND_SET_GAME_SPEED] = &CVirtualMachineCommands::ExecuteCommandSetGameSpeed;
    m_pCommands[COMMAND_SET_GLOBAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GLOBAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GLOBAL_INT] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_GLOBAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GLOBAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_GLOBAL_STRING] = &CVirtualMachineCommands::ExecuteCommandSetVar;
    m_pCommands[COMMAND_SET_GOOD_EVIL_VALUE] = &CVirtualMachineCommands::ExecuteCommandSetGoodEvilValue;
    m_pCommands[COMMAND_SET_HEALTH] = &CVirtualMachineCommands::ExecuteCommandSetHealth;
    m_pCommands[COMMAND_SET_HENCHMAN_APPEARANCE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanAppearance;
    m_pCommands[COMMAND_SET_HENCHMAN_COMBAT_MODE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanCombatMode;
    m_pCommands[COMMAND_SET_HENCHMAN_FOLLOW_PLAYER_IN_COMBAT] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanFollowPlayer;
    m_pCommands[COMMAND_SET_HENCHMAN_LEVEL] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanLevel;
    m_pCommands[COMMAND_SET_HENCHMAN_LOCK_STR_REF] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanLockStrRef;
    m_pCommands[COMMAND_SET_HENCHMAN_PORTRAIT_TYPE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanPortraitType;
    m_pCommands[COMMAND_SET_HENCHMAN_STATE] = &CVirtualMachineCommands::ExecuteCommandSetHenchmanState;
    m_pCommands[COMMAND_IGNORE_COMBAT_END_TRANSITION] = &CVirtualMachineCommands::ExecuteCommandSetIgnoreCombatEndTransition;
    m_pCommands[COMMAND_SET_INITIAL_COMBAT_CAMERA_ANGLE] = &CVirtualMachineCommands::ExecuteCommandSetInitialCombatCameraAngle;
    m_pCommands[COMMAND_SET_INTIMIDATE] = &CVirtualMachineCommands::ExecuteCommandSetIntimidate;
    m_pCommands[COMMAND_SET_INTUITION] = &CVirtualMachineCommands::ExecuteCommandSetIntuition;
    m_pCommands[COMMAND_SET_INVULNERABLE] = &CVirtualMachineCommands::ExecuteCommandSetInvulnerable;
    m_pCommands[COMMAND_SET_IS_IN_POP_BATTLE_2] = &CVirtualMachineCommands::ExecuteCommandSetIsInPOPBattle2;
    m_pCommands[COMMAND_SET_ITEM_BUY_PRICE] = &CVirtualMachineCommands::ExecuteCommandSetItemPrice;
    m_pCommands[COMMAND_SET_ITEM_SELL_PRICE] = &CVirtualMachineCommands::ExecuteCommandSetItemPrice;
    m_pCommands[COMMAND_SET_LOAD_HINT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetLoadHintOverride;
    m_pCommands[COMMAND_SET_LOOK_AT_OBJECT] = &CVirtualMachineCommands::ExecuteCommandSetLookAtObject;
    m_pCommands[COMMAND_SET_DEATH_HINT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetDeathHintOverride;
    m_pCommands[COMMAND_SET_LOCAL_BOOLEAN] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCAL_FLOAT] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCAL_INT] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_LOCAL_LOCATION] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCAL_OBJECT] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_ZZ_HIDDEN_SET_LOCAL_STRING] = &CVirtualMachineCommands::ExecuteCommandSetVarLocal;
    m_pCommands[COMMAND_SET_LOCK_CAMERA] = &CVirtualMachineCommands::ExecuteCommandSetLockCamera;
    m_pCommands[COMMAND_SET_LOCKED] = &CVirtualMachineCommands::ExecuteCommandSetLocked;
    m_pCommands[COMMAND_SET_MAP_PIN_ENABLED] = &CVirtualMachineCommands::ExecuteCommandSetMapPinEnabled;
    m_pCommands[COMMAND_SET_MINIMUM_HEALTH] = &CVirtualMachineCommands::ExecuteCommandSetMinHealth;
    m_pCommands[COMMAND_SET_MINI_MAP_MODE] = &CVirtualMachineCommands::ExecuteCommandSetMiniMapMode;
    m_pCommands[COMMAND_SET_MONITORED_BUTTON] = &CVirtualMachineCommands::ExecuteCommandSetMonitoredButton;
    m_pCommands[COMMAND_SET_MUSIC_STATE] = &CVirtualMachineCommands::ExecuteCommandSetMusicState;
    m_pCommands[COMMAND_SET_NOISE] = &CVirtualMachineCommands::ExecuteCommandSetNoise;
    m_pCommands[COMMAND_SET_NOISE_TEXTURE] = &CVirtualMachineCommands::ExecuteCommandSetNoiseTexture;
    m_pCommands[COMMAND_SET_NO_REACTION_ANIMATIONS] = &CVirtualMachineCommands::ExecuteCommandSetNoReactionAnimations;
    m_pCommands[COMMAND_SET_OBJECT_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetObjectActive;
    m_pCommands[COMMAND_SET_CREATURE_MATERIAL] = &CVirtualMachineCommands::ExecuteCommandSetCreatureMaterial;
    m_pCommands[COMMAND_SET_OBJECT_UNTARGETTABLE] = &CVirtualMachineCommands::ExecuteCommandSetObjectUntargetable;
    m_pCommands[COMMAND_SET_OBJECT_NO_COLLIDE] = &CVirtualMachineCommands::ExecuteCommandSetObjectNoCollide;
    m_pCommands[COMMAND_SET_OBTAIN_POWER_UP] = &CVirtualMachineCommands::ExecuteCommandSetObtainPowerUp;
    m_pCommands[COMMAND_SET_OCEAN_FRESNEL] = &CVirtualMachineCommands::ExecuteCommandSetOceanFresnel;
    m_pCommands[COMMAND_SET_OCEAN_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandSetOceanHeight;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_CLIP] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveClip;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_DIR_X] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveDirX;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_DIR_Y] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveDirY;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_FREQ] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveFreq;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_HEIGHT] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveHeight;
    m_pCommands[COMMAND_SET_OCEAN_WAVE_OFFSET] = &CVirtualMachineCommands::ExecuteCommandSetOceanWaveOffset;
    m_pCommands[COMMAND_SET_ON_CLICKED_DEAD_TIME] = &CVirtualMachineCommands::ExecuteCommandSetOnClickedDeadTime;
    m_pCommands[COMMAND_SET_OVERRIDE_COMBAT_STANCE] = &CVirtualMachineCommands::ExecuteCommandSetOverrideCombatStance;
    m_pCommands[COMMAND_SET_OVERRIDE_EFFECT_DURATION] = &CVirtualMachineCommands::ExecuteCommandSetOverrideEffectDuration;
    m_pCommands[COMMAND_ZZ_SET_PLAYER_CREATURE_ALIGNMENT] = &CVirtualMachineCommands::ExecuteCommandSetPCAlignment;
    m_pCommands[COMMAND_SET_PIXEL_FLARE_THRESHOLD_COLOUR] = &CVirtualMachineCommands::ExecuteCommandSetPixelFlareThresholdColour;
    m_pCommands[COMMAND_SET_PIXEL_FLARE_THRESHOLD_MAX_SCALE] = &CVirtualMachineCommands::ExecuteCommandSetPixelFlareThresholdMaxScale;
    m_pCommands[COMMAND_SET_PLACEABLE_ILLUMINATION] = &CVirtualMachineCommands::ExecuteCommandSetPlaceableIllumination;
    m_pCommands[COMMAND_SET_PLOT_FLAG] = &CVirtualMachineCommands::ExecuteCommandSetPlotFlag;
    m_pCommands[COMMAND_SET_PLOT_GIVER] = &CVirtualMachineCommands::ExecuteCommandSetPlotGiver;
    m_pCommands[COMMAND_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandSetPosition;
    m_pCommands[COMMAND_SET_QUEST_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetQuestActive;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_XP] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_SILVER] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_TREASURE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_MAX_ITEM] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_POWER_UP_CLASS] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_POWER_UP_CHANCE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_WEIGHT] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_REFRESH_ON_ACTIVATE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_WEIGHT_OVERLOAD] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RANDOM_REWARD_ACTIVE] = &CVirtualMachineCommands::ExecuteCommandSetRandomReward;
    m_pCommands[COMMAND_SET_RESISTANCE_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetResistanceOverride;
    m_pCommands[COMMAND_SET_RECOVERY_TIME] = &CVirtualMachineCommands::ExecuteCommandSetRecoveryTime;
    m_pCommands[COMMAND_SET_REGISTERED_SCRIPT] = &CVirtualMachineCommands::ExecuteCommandSetRegisteredScript;
    m_pCommands[COMMAND_SET_ROMANCE_INDEX] = &CVirtualMachineCommands::ExecuteCommandSetRomanceIndex;
    m_pCommands[COMMAND_SET_SATURATION] = &CVirtualMachineCommands::ExecuteCommandSetSaturation;
    m_pCommands[COMMAND_SET_SELECTED_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandSetSelectedHenchman;
    m_pCommands[COMMAND_SET_SEPIA_EFFECT] = &CVirtualMachineCommands::ExecuteCommandSetSepiaEffect;
    m_pCommands[COMMAND_SET_STAY_TRANSFORMED] = &CVirtualMachineCommands::ExecuteCommandSetStayTransformed;
    m_pCommands[COMMAND_SET_COMBAT_NEUTRAL_BEHAVIOR] = &CVirtualMachineCommands::ExecuteCommandSetCombatNeutralBehavior;
    m_pCommands[COMMAND_SET_COMBAT_STYLE_SHOUT_OVERRIDE] = &CVirtualMachineCommands::ExecuteCommandSetCombatStyleShoutOverride;
    m_pCommands[COMMAND_SET_TASK_COMPLETE] = &CVirtualMachineCommands::ExecuteCommandSetTaskComplete;
    m_pCommands[COMMAND_SET_TIME] = &CVirtualMachineCommands::ExecuteCommandSetTime;
    m_pCommands[COMMAND_SET_TRAVEL_GIVER] = &CVirtualMachineCommands::ExecuteCommandSetTravelGiver;
    m_pCommands[COMMAND_SET_TUTORIAL_MODE] = &CVirtualMachineCommands::ExecuteCommandSetTutorialMode;
    m_pCommands[COMMAND_SET_UNSELECTABLE] = &CVirtualMachineCommands::ExecuteCommandSetUnselectable;
    m_pCommands[COMMAND_SET_USE_DEFAULT_DEATH_TYPE] = &CVirtualMachineCommands::ExecuteCommandSetUseDefaultDeathType;
    m_pCommands[COMMAND_SET_USE_DEFAULT_STYLE_AI] = &CVirtualMachineCommands::ExecuteCommandSetUseDefaultStyleAI;
    m_pCommands[COMMAND_SET_USER_DEFINED_EVENT_NUMBER] = &CVirtualMachineCommands::ExecuteCommandSetUserDefinedEventNumber;
    m_pCommands[COMMAND_SET_WIND_DIRECTION] = &CVirtualMachineCommands::ExecuteCommandSetWindDirection;
    m_pCommands[COMMAND_SET_WIND_VARIATION] = &CVirtualMachineCommands::ExecuteCommandSetWindVariation;
    m_pCommands[COMMAND_SET_XP] = &CVirtualMachineCommands::ExecuteCommandSetXP;
    m_pCommands[COMMAND_SHOW_AMULET_GUI] = &CVirtualMachineCommands::ExecuteCommandShowAmuletGui;
    m_pCommands[COMMAND_SHOW_AREA_TRANS_GUI] = &CVirtualMachineCommands::ExecuteCommandShowAreaTransGui;
    m_pCommands[COMMAND_SHOW_CHAPTER_SCREEN] = &CVirtualMachineCommands::ExecuteCommandShowChapterScreen;
    m_pCommands[COMMAND_SHOW_FLOATIES] = &CVirtualMachineCommands::ExecuteCommandShowFloaties;
    m_pCommands[COMMAND_SHOW_GUI_RING] = &CVirtualMachineCommands::ExecuteCommandShowGuiRing;
    m_pCommands[COMMAND_SHOW_GROUND_PILES] = &CVirtualMachineCommands::ExecuteCommandShowGroundPiles;
    m_pCommands[COMMAND_SHOW_REWARD_SCREEN] = &CVirtualMachineCommands::ExecuteCommandShowRewardScreen;
    m_pCommands[COMMAND_SHOW_SCORE_BOARD] = &CVirtualMachineCommands::ExecuteCommandShowScoreBoard;
    m_pCommands[COMMAND_SHOW_TUTORIAL] = &CVirtualMachineCommands::ExecuteCommandShowTutorial;
    m_pCommands[COMMAND_SHOW_WORLD_MAP] = &CVirtualMachineCommands::ExecuteCommandShowWorldMap;
    m_pCommands[COMMAND_SIGNAL_EVENT] = &CVirtualMachineCommands::ExecuteCommandSignalEvent;
    m_pCommands[COMMAND_SIGNAL_WAIT] = &CVirtualMachineCommands::ExecuteCommandSignalWait;
    m_pCommands[COMMAND_SIN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_SOUND_OBJECT_PLAY] = &CVirtualMachineCommands::ExecuteCommandSoundObjectPlay;
    m_pCommands[COMMAND_SOUND_OBJECT_STOP] = &CVirtualMachineCommands::ExecuteCommandSoundObjectStop;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_POSITION] = &CVirtualMachineCommands::ExecuteCommandSoundObjectSetPosition;
    m_pCommands[COMMAND_SOUND_OBJECT_SET_VOLUME] = &CVirtualMachineCommands::ExecuteCommandSoundObjectSetVolume;
    m_pCommands[COMMAND_SPEAK_ONE_LINER_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandSpeakOneLinerConversation;
    m_pCommands[COMMAND_SPLASH_SCREENS] = &CVirtualMachineCommands::ExecuteCommandSplashScreens;
    m_pCommands[COMMAND_SQRT] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_START_NEW_AREA] = &CVirtualMachineCommands::ExecuteCommandStartNewArea;
    m_pCommands[COMMAND_STORE_FX_STATES] = &CVirtualMachineCommands::ExecuteCommandStoreFXStates;
    m_pCommands[COMMAND_STRING_TO_FLOAT] = &CVirtualMachineCommands::ExecuteCommandStringConversions;
    m_pCommands[COMMAND_STRING_TO_INT] = &CVirtualMachineCommands::ExecuteCommandStringConversions;
    m_pCommands[COMMAND_CUTSCENE_START] = &CVirtualMachineCommands::ExecuteCommandStartCutscene;
    m_pCommands[COMMAND_START_CUTSCENE_AUDIO] = &CVirtualMachineCommands::ExecuteCommandStartCutsceneAudio;
    m_pCommands[COMMAND_START_SPEED_BLUR] = &CVirtualMachineCommands::ExecuteCommandSpeedBlur;
    m_pCommands[COMMAND_START_MINIGAME] = &CVirtualMachineCommands::ExecuteCommandStartMinigame;
    m_pCommands[COMMAND_STOP_CONVERSATION] = &CVirtualMachineCommands::ExecuteCommandStopConversation;
    m_pCommands[COMMAND_COMBAT_AREA_SUB_COMBAT_END] = &CVirtualMachineCommands::ExecuteCommandSubCombatEnd;
    m_pCommands[COMMAND_SURRENDER_TO_ENEMIES] = &CVirtualMachineCommands::ExecuteCommandSurrenderToEnemies;
    m_pCommands[COMMAND_TAKE_GOLD_FROM_PLAYER] = &CVirtualMachineCommands::ExecuteCommandTakeGoldFromPlayer;
    m_pCommands[COMMAND_TAN] = &CVirtualMachineCommands::ExecuteCommandMath;
    m_pCommands[COMMAND_TOGGLE_DISTORTION] = &CVirtualMachineCommands::ExecuteCommandToggleDistortion;
    m_pCommands[COMMAND_TOGGLE_HEX_GRID_PATCH] = &CVirtualMachineCommands::ExecuteCommandToggleHexGridPatch;
    m_pCommands[COMMAND_TOGGLE_NOISE] = &CVirtualMachineCommands::ExecuteCommandToggleNoise;
    m_pCommands[COMMAND_TRANSFORM_HENCHMAN] = &CVirtualMachineCommands::ExecuteCommandTransformHenchman;
    m_pCommands[COMMAND_TURNS_TO_SECONDS] = &CVirtualMachineCommands::ExecuteCommandTimeConversions;
    m_pCommands[COMMAND_UNLOAD_ROOM] = &CVirtualMachineCommands::ExecuteCommandUnloadRoom;
    m_pCommands[COMMAND_UNLOCK_COMBAT_TARGET] = &CVirtualMachineCommands::ExecuteCommandUnlockCombatTarget;
    m_pCommands[COMMAND_UPDATE_SCRIPTED_PROGRESS_STRING] = &CVirtualMachineCommands::ExecuteCommandUpdateScriptedProgressEntry;
    m_pCommands[COMMAND_USE] = &CVirtualMachineCommands::ExecuteCommandArtPlaceableUse;
    m_pCommands[COMMAND_UNLOCK_MG_GROUP] = &CVirtualMachineCommands::ExecuteCommandUnlockMGGroup;
    m_pCommands[COMMAND_VECTOR] = &CVirtualMachineCommands::ExecuteCommandVector;
    m_pCommands[COMMAND_VECTOR_MAGNITUDE] = &CVirtualMachineCommands::ExecuteCommandVectorMagnitude;
    m_pCommands[COMMAND_VECTOR_NORMALIZE] = &CVirtualMachineCommands::ExecuteCommandVectorNormalize;
    m_pCommands[COMMAND_VECTOR_TO_ANGLE] = &CVirtualMachineCommands::ExecuteCommandVectorConversions;
    m_pCommands[COMMAND_WRITE_TO_SCORE_BOARD] = &CVirtualMachineCommands::ExecuteCommandWriteToScoreBoard;
    m_pCommands[COMMAND_YARDS_TO_METERS] = &CVirtualMachineCommands::ExecuteCommandDistanceConversions;
    m_pCommands[COMMAND_MG_CONFIRMATION] = &CVirtualMachineCommands::ExecuteCommandMGConfirmation;
    m_pCommands[COMMAND_CREATE_JADE_MASTER_SAVE] = &CVirtualMachineCommands::ExecuteCommandCreateJadeMasterSave;
}

// PC 0x0047A4E0
int CVirtualMachineCommands::ExecuteCommand(int nCommandId, int nParameters)
{
    if (nCommandId >= 0 && nCommandId < COMMAND_COUNT)
    {
        EXOWARNING(m_pCommands[nCommandId] != NULL, (CExoString("This nwscript command is not mapped to a function #") + CExoString(nCommandId)).CStr());
        if (m_pCommands[nCommandId] != NULL)
        {
            return (this->*m_pCommands[nCommandId])(nCommandId, nParameters);
        }
    }
    return VM_ERROR_INVALID_COMMAND;
}

// PC 0x0047A5F0
void* CVirtualMachineCommands::CopyGameDefinedStructure(int nEngineStructure, void* pStructure)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        CGameEffect* pEffect = new CGameEffect(FALSE);
        pEffect->CopyEffect((CGameEffect*)pStructure);
        return pEffect;
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        CScriptLocation* pLocation = new CScriptLocation;
        pLocation->CopyScriptLocation((CScriptLocation*)pStructure);
        return pLocation;
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->CopyScriptEvent((CScriptEvent*)pStructure);
        return pEvent;
    }
    return NULL;
}

// PC 0x0047A720
BOOL CVirtualMachineCommands::SaveGameDefinedStructure(int nEngineStructure, void* pStructure, CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cStruct;
    pRes->AddStructToStruct(&cStruct, pStruct, "GameDefinedStrct", nEngineStructure);
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        ((CGameEffect*)pStructure)->SaveGameEffect(pRes, &cStruct);
        return TRUE;
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        return ((CScriptLocation*)pStructure)->SaveLocation(pRes, &cStruct);
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        return ((CScriptEvent*)pStructure)->SaveEvent(pRes, &cStruct);
    }
    return FALSE;
}

int CVirtualMachineCommands::ExecuteCommandSetNoise(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x0047A7B0
BOOL CVirtualMachineCommands::LoadGameDefinedStructure(int nEngineStructure, void** ppStructure, CResGFF* pRes, CResStruct* pStruct)
{
    CResStruct cStruct;
    pRes->GetStructFromStruct(&cStruct, pStruct, "GameDefinedStrct");
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        CGameEffect* pEffect = new CGameEffect();
        *ppStructure = pEffect;
        pEffect->LoadGameEffect(pRes, &cStruct);
        return TRUE;
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        CScriptLocation* pLocation = new CScriptLocation;
        *ppStructure = pLocation;
        return pLocation->LoadLocation(pRes, &cStruct);
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        CScriptEvent* pEvent = new CScriptEvent;
        *ppStructure = pEvent;
        return pEvent->LoadEvent(pRes, &cStruct);
    }
    return FALSE;
}

// PC 0x0047A910
BOOL CVirtualMachineCommands::GetEqualGameDefinedStructure(int nEngineStructure, void* pFirst, void* pSecond)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        if (((CGameEffect*)pFirst)->m_nID == ((CGameEffect*)pSecond)->m_nID)
        {
            return TRUE;
        }
    }
    else
    {
        if (nEngineStructure == STRUCTURE_LOCATION)
        {
            return ((CScriptLocation*)pFirst)->Equals((CScriptLocation*)pSecond);
        }
        if (nEngineStructure == STRUCTURE_EVENT)
        {
            return *(CScriptEvent*)pFirst == *(CScriptEvent*)pSecond;
        }
    }
    return FALSE;
}

// PC 0x0047A970
CExoString CVirtualMachineCommands::GetGameDefinedStructureName(int nEngineStructure)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        return "effect";
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        return "event";
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        return "location";
    }
    return "";
}

// PC 0x0049C980
void CVirtualMachineCommands::DestroyGameDefinedStructure(int nEngineStructure, void* pStructure)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        delete (CGameEffect*)pStructure;
    }
    else if (nEngineStructure == STRUCTURE_LOCATION)
    {
        delete (CScriptLocation*)pStructure;
    }
    else if (nEngineStructure == STRUCTURE_EVENT)
    {
        delete (CScriptEvent*)pStructure;
    }
}

// PC 0x0047A9F0
void* CVirtualMachineCommands::CreateGameDefinedStructure(int nEngineStructure)
{
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        return new CGameEffect(FALSE);
    }
    if (nEngineStructure == STRUCTURE_LOCATION)
    {
        return new CScriptLocation;
    }
    if (nEngineStructure == STRUCTURE_EVENT)
    {
        return new CScriptEvent;
    }
    return NULL;
}

void CVirtualMachineCommands::ReportError(CExoString& sFileName, int nError)
{
#ifdef _XBOX
    if (-nError != STRREF_CSCRIPTCOMPILER_ERROR_REPORTED)
    {
        CExoString sMessage("Error Running Script ");
        sMessage = sMessage + sFileName;
        sMessage = sMessage + ", ";
        sMessage = sMessage + g_pExoBase->GetTlkTable()->GetSimpleString(nError);
        sMessage = sMessage + "\n";
        EXOASSERTMSG(FALSE, sMessage.CStr());
    }
#endif
}

void CVirtualMachineCommands::RunScriptCallback(CExoString& sScript)
{
}

// PC 0x0049C9F0
CExoString CVirtualMachineCommands::GetDebuggerLabelName(int nDebuggerLabel)
{
    if (nDebuggerLabel == 0)
    {
        return "Call Stack";
    }
    else if (nDebuggerLabel == 1)
    {
        return "Watch Window";
    }
    else if (nDebuggerLabel == 2)
    {
        return "Name";
    }
    else if (nDebuggerLabel == 3)
    {
        return "Value";
    }
    else if (nDebuggerLabel == 4)
    {
        return "Quit";
    }
    else if (nDebuggerLabel == 5)
    {
        return "Step Over";
    }
    else if (nDebuggerLabel == 6)
    {
        return "Step Into";
    }
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(STRREF_INVALID, strRes, CTlkTable::GENDER_MALE, FALSE);
    CExoString sLabel = strRes.m_sString;
    return sLabel;
}

// PC 0x0047AAD0
void CVirtualMachineCommands::GetEngineStructureWatchView(int nEngineStructure, void* pStructure, int* pnEntries, CExoString** ppNames, CExoString** ppValues)
{
    if (pStructure == NULL)
    {
        *pnEntries = 0;
        return;
    }
    if (nEngineStructure == STRUCTURE_EFFECT)
    {
        *pnEntries = 1;
        CExoString* pName = new CExoString;
        CExoString* pValue = new CExoString;
        pName->Format("Game Effect!");
        pValue->Format("To Be Defined");
        ppNames[0] = pName;
        ppValues[0] = pValue;
    }
    else if (nEngineStructure == STRUCTURE_EVENT)
    {
        *pnEntries = 1;
        CExoString* pName = new CExoString;
        CExoString* pValue = new CExoString;
        pName->Format("Script Event!");
        pValue->Format("To Be Defined");
        ppNames[0] = pName;
        ppValues[0] = pValue;
    }
    else if (nEngineStructure == STRUCTURE_LOCATION)
    {
        CScriptLocation* pLocation = (CScriptLocation*)pStructure;
        *pnEntries = 2;
        CExoString* pAreaName = new CExoString;
        CExoString* pAreaValue = new CExoString;
        pAreaName->Format("Area");
        pAreaValue->Format("%x", pLocation->m_oidArea);
        ppNames[0] = pAreaName;
        ppValues[0] = pAreaValue;
        CExoString* pPositionName = new CExoString;
        CExoString* pPositionValue = new CExoString;
        pPositionName->Format("Position");
        pPositionValue->Format("{%f,%f,%f}", pLocation->m_vPosition.m_fX, pLocation->m_vPosition.m_fY, pLocation->m_vPosition.m_fZ);
        ppNames[1] = pPositionName;
        ppValues[1] = pPositionValue;
    }
}

// PC 0x0047AD90
void CVirtualMachineCommands::GetObjectWatchView(OBJECT_ID oidObject, int* pnEntries, CExoString** ppNames, CExoString** ppValues)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL)
    {
        *pnEntries = 0;
        return;
    }
    CExoString* pTypeName = new CExoString;
    CExoString* pTypeValue = new CExoString;
    CExoString* pTagName = new CExoString;
    CExoString* pTagValue = new CExoString;
    *pTypeName = "Type";
    *pTagName = "Tag";
    *pTagValue = pObject->GetTag();
    *pnEntries = 2;
    if (pObject->AsCArea() != NULL)
    {
        *pTypeValue = "Area";
    }
    else if (pObject->AsCCreature() != NULL)
    {
        *pTypeValue = "Creature";
    }
    else if (pObject->AsCWaypoint() != NULL)
    {
        *pTypeValue = "Waypoint";
    }
    else if (pObject->AsCTrigger() != NULL)
    {
        *pTypeValue = "Trigger";
    }
    else if (pObject->AsCArtPlaceable() != NULL)
    {
        *pTypeValue = "Placeable";
    }
    else if (pObject->AsCDoor() != NULL)
    {
        *pTypeValue = "Door";
    }
    else if (pObject->AsCSoundObject() != NULL)
    {
        *pTypeValue = "SoundObject";
    }
    else
    {
        *pTypeValue = "Invalid";
    }
    ppNames[0] = pTypeName;
    ppValues[0] = pTypeValue;
    ppNames[1] = pTagName;
    ppValues[1] = pTagValue;
}

int CVirtualMachineCommands::DebugGUIStart()
{
    return 0;
}

void CVirtualMachineCommands::DebugGUIStop()
{
}

void CVirtualMachineCommands::DebugGUISendMessageTo(char* pMessage, int nSize)
{
}

// PC 0x0047AF80
int CVirtualMachineCommands::ExecuteCommandAcquireHenchmanStore(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->GetPlayerCreature()->AcquireHenchmanStore();
    return 0;
}

// PC 0x0047AFA0
int CVirtualMachineCommands::ExecuteCommandActionCastSpell(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    int nSpell;
    int nProjectilePathType;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nProjectilePathType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    switch (nProjectilePathType)
    {
        case 0:
            nProjectilePathType = 0;
            break;
        case 1:
            nProjectilePathType = 1;
            break;
        case 2:
            nProjectilePathType = 2;
            break;
        case 3:
            nProjectilePathType = 3;
            break;
        case 4:
            nProjectilePathType = 5;
            break;
        default:
            return 0;
    }

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (m_bValidObjectRunScript == TRUE && pObject != NULL)
    {
        if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget) == NULL)
        {
            EXOLOG("CastSpell has a bad target object.");
            return 0;
        }
        CCreature* pCreature = pObject->AsCCreature();
        if (pCreature != NULL)
        {
            if (!pCreature->GetAIActive())
            {
                return 0;
            }
            pCreature->AddCastSpellActions(nSpell, oidTarget, (unsigned char)nProjectilePathType);
            EXOLOG("CastSpell successful.");
        }
    }
    EXOLOG("CastSpell failed.");
    return 0;
}

// PC 0x0047B120
int CVirtualMachineCommands::ExecuteCommandActionCloseDoor(int nCommandId, int nParameters)
{
    OBJECT_ID oidDoor;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidDoor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->GetArea() != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_CLOSEDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidDoor);
        }
    }
    return 0;
}

// PC 0x0047B1F0
int CVirtualMachineCommands::ExecuteCommandActionDoCommand(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    void* pScript = NULL;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        if (!pVirtualMachine->StackPopCommand(&pScript))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pObject->GetAIActive())
        {
            pVirtualMachine->DeleteScriptSituation(pScript);
            return 0;
        }
        pObject->AddAction(ACTION_DOCOMMAND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_SCRIPT, pScript);
        return 0;
    }
    delete pScript;
    return 0;
}

// PC 0x0047B2F0
int CVirtualMachineCommands::ExecuteCommandActionFollowCreature(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidFollow;
    BOOL bRun = TRUE;
    float fFollowDistance = 0.0f;
    int nMoveAnimation = 0;

    if (!pVirtualMachine->StackPopObject(&oidFollow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopFloat(&fFollowDistance))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (nParameters > 2 && !pVirtualMachine->StackPopInteger(&nMoveAnimation))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript)->AsCCreature();
    if (pCreature != NULL && pCreature->GetAIActive())
    {
        pCreature->AddAction(ACTION_FOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidFollow, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fFollowDistance, ACTION_PARAMETER_TYPE_INT, &nMoveAnimation);
        pCreature->AddAction(ACTION_CHECKFOLLOWCREATURE, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidFollow, ACTION_PARAMETER_TYPE_INT, &bRun, ACTION_PARAMETER_TYPE_FLOAT, &fFollowDistance, ACTION_PARAMETER_TYPE_INT, &nMoveAnimation);
    }
    return 0;
}

// PC 0x0047B470
int CVirtualMachineCommands::ExecuteCommandActionExchangeItem(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    CExoString sItem;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetAIActive())
    {
        if (nCommandId == COMMAND_ACTION_GIVE_ITEM)
        {
            pObject->AddAction(ACTION_GIVEITEM, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sItem, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        }
        else
        {
            pObject->AddAction(ACTION_TAKEITEM, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sItem, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        }
    }
    return 0;
}

// Dead code: not in the PC executable
int CVirtualMachineCommands::ExecuteCommandActionInteractObject(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetAIActive())
    {
        pObject->AddAction(ACTION_INTERACTOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
    }
    return 0;
}

// PC 0x0047B5C0
int CVirtualMachineCommands::ExecuteCommandActionJumpToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidJumpTo;
    BOOL bWalkStraightLineToPoint = TRUE;

    if (!pVirtualMachine->StackPopObject(&oidJumpTo))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bWalkStraightLineToPoint))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAIActive())
    {
        if (nCommandId == COMMAND_ACTION_JUMP_TO_OBJECT)
        {
            pObject->AsCCreature()->AddAction(ACTION_JUMPTOOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidJumpTo, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint);
        }
        else
        {
            pObject->AsCCreature()->AddActionToFront(ACTION_JUMPTOOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidJumpTo, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint);
        }
    }
    return 0;
}

// PC 0x0047B6C0
int CVirtualMachineCommands::ExecuteCommandActionJumpToPoint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vPosition(-1.0f, -1.0f, -1.0f);
    OBJECT_ID oidArea;
    BOOL bWalkStraightLineToPoint = FALSE;
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    CScriptLocation* pLocation;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vPosition = pLocation->m_vPosition;
    oidArea = pLocation->m_oidArea;
    vOrientation = pLocation->m_vOrientation;
    delete pLocation;
    if (!pVirtualMachine->StackPopInteger(&bWalkStraightLineToPoint))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAIActive())
        {
            CGameObject* pArea;
            if (g_pAppBase->GetCampaign()->GetGameObject(oidArea, &pArea) != CObjectStorage::RC_SUCCESS)
            {
                pArea = pObject->GetArea();
            }
            if (pArea != NULL && pArea->GetId().GetObjectType() == OBJECT_TYPE_AREA)
            {
                float fTimeout = 20.0f;
                if (nCommandId == COMMAND_ACTION_JUMP_TO_LOCATION)
                {
                    pObject->AddAction(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint, ACTION_PARAMETER_TYPE_FLOAT, &fTimeout, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fY);
                    return 0;
                }
                pObject->AddActionToFront(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint, ACTION_PARAMETER_TYPE_FLOAT, &fTimeout, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vOrientation.m_fY);
            }
        }
    }
    return 0;
}

// PC 0x0047B910
int CVirtualMachineCommands::ExecuteCommandActionLockActions(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bLock = TRUE;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetAIActive())
    {
        if (nCommandId == COMMAND_ACTION_UNLOCK_OBJECT)
        {
            pObject->AddAction(ACTION_OPENLOCK, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bLock);
            return 0;
        }
        if (nCommandId == COMMAND_ACTION_LOCK_OBJECT)
        {
            pObject->AddAction(ACTION_LOCK, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bLock);
        }
    }
    return 0;
}

// PC 0x0047BA40
int CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromLocation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pLocation;
    int nRunType = 0;
    float fMoveAwayRange;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nRunType))
    {
        delete pLocation;
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fMoveAwayRange))
    {
        delete pLocation;
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 3)
    {
        if (!pVirtualMachine->StackPopInteger(&nMoveAnim))
        {
            delete pLocation;
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->AsCCreature() != NULL && pObject->GetAIActive() == TRUE)
        {
            Vector vMoveAwayFrom = pLocation->m_vPosition;
            CGameObject* pArea = g_pAppBase->GetCampaign()->GetGameObject(pLocation->m_oidArea);
            CResRef cResRef;
            if (pArea != NULL && pArea->AsCArea() != NULL && pArea == pObject->GetArea())
            {
                if (magnitude(pObject->GetPosition() - vMoveAwayFrom) <= fMoveAwayRange)
                {
                    Vector vDestination = ((CArea*)pArea)->ComputeAwayVector(pObject->GetPosition(), vMoveAwayFrom, fMoveAwayRange, pObject->AsCCreature()->GetPersonalSpace(), m_oidObjectRunScript);
                    if (vDestination != pObject->GetPosition())
                    {
                        pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, vDestination, OBJECT_INVALID, nRunType, 0.0f, 0.0f, nMoveAnim, -1);
                    }
                    int nTimeout = 10;
                    pObject->AddAction(ACTION_CHECKMOVEAWAYFROMLOCATION, ACTION_GROUP_LAST, ACTION_PARAMETER_TYPE_FLOAT, &pLocation->m_vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &pLocation->m_vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &pLocation->m_vPosition.m_fZ, ACTION_PARAMETER_TYPE_INT, &nRunType, ACTION_PARAMETER_TYPE_FLOAT, &fMoveAwayRange, ACTION_PARAMETER_TYPE_INT, &nTimeout, ACTION_PARAMETER_TYPE_INT, &nMoveAnim);
                }
            }
        }
    }
    delete pLocation;
    return 0;
}

// PC 0x0047BD30
int CVirtualMachineCommands::ExecuteCommandActionMoveAwayFromObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidFleeFrom;
    int nRunType = 0;
    float fMoveAwayRange;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopObject(&oidFleeFrom))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nRunType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fMoveAwayRange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 3 && !pVirtualMachine->StackPopInteger(&nMoveAnim))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOLOG("ActionMoveAwayFromObject %x", oidFleeFrom);
    CGameObject* pObject;
    CGameObject* pFleeFrom;
    if (m_bValidObjectRunScript == TRUE &&
        g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
        pObject->AsCCreature() != NULL)
    {
        if (!pObject->GetAIActive())
        {
            EXOLOG("ActionMoveAwayFromObject failed.\n");
            return 0;
        }
        if (g_pAppBase->GetCampaign()->GetGameObject(oidFleeFrom, &pFleeFrom) == CObjectStorage::RC_SUCCESS)
        {
            int nTimeout = 10;
            pObject->AddAction(ACTION_CHECKMOVEAWAYFROMOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidFleeFrom, ACTION_PARAMETER_TYPE_INT, &nRunType, ACTION_PARAMETER_TYPE_FLOAT, &fMoveAwayRange, ACTION_PARAMETER_TYPE_INT, &nTimeout, ACTION_PARAMETER_TYPE_INT, &nMoveAnim);
            EXOLOG("ActionMoveAwayFromObject successful.\n");
            return 0;
        }
    }
    EXOLOG("ActionMoveAwayFromObject failed.\n");
    return 0;
}

// PC 0x0047BF00
int CVirtualMachineCommands::ExecuteCommandActionMoveToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidMoveTo;
    int nRunType = 0;
    float fUseRange = 0.5f;
    float fRange = 1.0f;
    float fTimeout = 0.0f;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopObject(&oidMoveTo))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nRunType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fRange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_OBJECT && !pVirtualMachine->StackPopFloat(&fTimeout))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_OBJECT) + 3 && !pVirtualMachine->StackPopInteger(&nMoveAnim))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        unsigned char nResult = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject);
        if (nResult == CObjectStorage::RC_SUCCESS)
        {
            CGameObject* pMoveTo;
            if (g_pAppBase->GetCampaign()->GetGameObject(oidMoveTo, &pMoveTo) == CObjectStorage::RC_SUCCESS &&
                pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAIActive())
            {
                Vector vUsePoint;
                pObject->AsCCreature()->GetUseRange(oidMoveTo, vUsePoint, fUseRange);
                fRange = max(fRange, fUseRange);
                Vector vPosition = pMoveTo->GetPosition();
                CArea* pArea = pMoveTo->GetArea();
                CResRef cResRef;
                if (pArea != NULL)
                {
                    pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, vPosition, oidMoveTo, nRunType, fRange, fTimeout, nMoveAnim, -1);
                    if (nCommandId != COMMAND_ACTION_FORCE_MOVE_TO_OBJECT)
                    {
                        BOOL bRecheck = TRUE;
                        int nZero = 0;
                        int nTimeout = 5;
                        if (pObject->AsCPlayerCreature() == NULL ||
                            (pObject->AsCPlayerCreature() != NULL && g_pAppBase->GetCampaign()->GetHexGridSize() > 0))
                        {
                            pObject->AddAction(ACTION_CHECKMOVETOOBJECTRADIUS, ACTION_GROUP_LAST, ACTION_PARAMETER_TYPE_DWORD, &oidMoveTo, ACTION_PARAMETER_TYPE_INT, &nRunType, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_FLOAT, &fRange, ACTION_PARAMETER_TYPE_INT, &bRecheck, ACTION_PARAMETER_TYPE_INT, &nZero, ACTION_PARAMETER_TYPE_INT, &nTimeout, ACTION_PARAMETER_TYPE_INT, &nMoveAnim);
                        }
                    }
                }
            }
        }
    }
    return 0;
}

// PC 0x0047C1E0
int CVirtualMachineCommands::ExecuteCommandActionMoveToPoint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pLocation;
    int nRunType = 0;
    float fTimeout = 30.0f;
    int nMoveAnim = -1;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nRunType))
    {
        delete pLocation;
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION)
    {
        if (!pVirtualMachine->StackPopFloat(&fTimeout))
        {
            delete pLocation;
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nParameters > (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION) + 2)
    {
        if (!pVirtualMachine->StackPopInteger(&nMoveAnim))
        {
            delete pLocation;
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    CGameObject* pObject;
    CGameObject* pArea;
    if (m_bValidObjectRunScript == TRUE)
    {
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->AsCCreature() != NULL)
        {
            EXOLOG("Script Command: MoveToPoint %s (%f,%f,%f)\n", pObject->GetTag().CStr(), pLocation->m_vPosition.m_fX, pLocation->m_vPosition.m_fY, pLocation->m_vPosition.m_fZ);
            if (g_pAppBase->GetCampaign()->GetGameObject(pLocation->m_oidArea, &pArea) != CObjectStorage::RC_SUCCESS)
            {
                pArea = pObject->GetArea();
            }
            if (pArea != NULL && pObject->GetId().GetObjectType() == OBJECT_TYPE_CREATURE)
            {
                CObjectId oidTarget = CObjectId::INVALID_OID;
                if (nCommandId == COMMAND_ACTION_MOVE_TO_LOCATION)
                {
                    pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, pLocation->m_vPosition, oidTarget.GetId(), nRunType, 0.0f, 0.0f, nMoveAnim, -1);
                }
                else if (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION)
                {
                    pObject->AsCCreature()->AddMoveToPointAction(ACTION_GROUP_NEW, pLocation->m_vPosition, oidTarget.GetId(), nRunType, 0.0f, fTimeout, nMoveAnim, -1);
                }
                delete pLocation;
                return 0;
            }
        }
    }
    delete pLocation;
    if (nCommandId == COMMAND_ACTION_MOVE_TO_LOCATION)
    {
        EXOLOG("ActionMoveToLocation failed.\n");
    }
    else if (nCommandId == COMMAND_ACTION_FORCE_MOVE_TO_LOCATION)
    {
        EXOLOG("ActionForceMoveToLocation failed.\n");
    }
    return 0;
}

// PC 0x0047C470
int CVirtualMachineCommands::ExecuteCommandActionOpenDoor(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bOpen = TRUE;
    OBJECT_ID oidDoor;

    if (!pVirtualMachine->StackPopObject(&oidDoor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->GetArea() != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_OPENDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidDoor, ACTION_PARAMETER_TYPE_INT, &bOpen);
        }
    }
    return 0;
}

// PC 0x0047C540
int CVirtualMachineCommands::ExecuteCommandActionPauseConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidOwner = m_oidObjectRunScript;
    int nResumeCountRequired;

    if (!pVirtualMachine->StackPopInteger(&nResumeCountRequired))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopObject(&oidOwner))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (oidOwner == OBJECT_INVALID)
        {
            oidOwner = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetConversationOwner();
        }
    }
    if (oidOwner == OBJECT_INVALID)
    {
        return 0;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    if (pObject != NULL)
    {
        if (nCommandId == COMMAND_PAUSE_CONVERSATION)
        {
            pObject->SetConversationResumeCount(nResumeCountRequired);
            return 0;
        }
        if (pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_PAUSECONVERSATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nResumeCountRequired);
        }
    }
    return 0;
}

// PC 0x0047C650
int CVirtualMachineCommands::ExecuteCommandPauseSound(int nCommandId, int nParameters)
{
    BOOL bPause;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bPause))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (bPause)
    {
        g_pExoSound->Pause(TRUE);
    }
    else
    {
        g_pExoSound->Resume();
    }
    return 0;
}

// PC 0x0049CBC0
int CVirtualMachineCommands::ExecuteCommandPerformStyleMove(int nCommandId, int nParameters)
{
    OBJECT_ID oidPerformer;
    OBJECT_ID oidTarget;
    int nMove;
    int nReactionAnim;
    int nEffect;
    int nEffectParam;
    float fEffectDuration;
    int nMoveFlags;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidPerformer))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nMove))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nReactionAnim))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nEffectParam))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fEffectDuration))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pVirtualMachine->StackPopInteger(&nMoveFlags))
    {
        CCreature* pPerformer = g_pAppBase->GetCampaign()->GetCreature(oidPerformer);
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pPerformer != NULL && !pPerformer->GetIsStunnedOrKnockedDown())
        {
            BOOL bMoveToTarget = TRUE;
            BOOL bTargetReorients = TRUE;
            g_pRules->Get2DArrays()->Get2DA(TWODA_CUTSCENEFLAGS)->GetINTEntry(nMoveFlags, CUTSCENEFLAGS_COLUMN_MOVETOTARGET, &bMoveToTarget);
            g_pRules->Get2DArrays()->Get2DA(TWODA_CUTSCENEFLAGS)->GetINTEntry(nMoveFlags, CUTSCENEFLAGS_COLUMN_TARGETREORIENTS, &bTargetReorients);
            g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->AddNewCutsceneMove(pPerformer, pTarget, nMove, nReactionAnim, nEffect, nEffectParam, fEffectDuration, bMoveToTarget, bTargetReorients);
            if (g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->m_lMoves.GetSize() == 1)
            {
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->CleanCreatures();
                unsigned __int64 nStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(0)->m_nStartTime = nStartTime;
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->ExecuteNextCutsceneMove(0, TRUE);
            }
        }
        if (!pVirtualMachine->StackPushInteger(0))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}
// PC 0x0049CDE0
int CVirtualMachineCommands::ExecuteCommandPerformStyleMoveNoQueue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidPerformer;
    OBJECT_ID oidTarget;
    int nMove;
    int nReactionAnim;
    int nEffect;
    int nEffectParam;
    float fEffectDuration;
    int nMoveFlags;
    if (!pVirtualMachine->StackPopObject(&oidPerformer) ||
        !pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopInteger(&nMove) ||
        !pVirtualMachine->StackPopInteger(&nReactionAnim) ||
        !pVirtualMachine->StackPopInteger(&nEffect) ||
        !pVirtualMachine->StackPopInteger(&nEffectParam) ||
        !pVirtualMachine->StackPopFloat(&fEffectDuration) ||
        !pVirtualMachine->StackPopInteger(&nMoveFlags))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pPerformer = g_pAppBase->GetCampaign()->GetCreature(oidPerformer);
    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pPerformer != NULL && !pPerformer->GetIsStunnedOrKnockedDown())
    {
        int nCurrentMove = pPerformer->m_nCutsceneMove;
        pPerformer->GetCombatAI()->StopBlocking();
        if (nCurrentMove != -1)
        {
            pPerformer->GetCombatAnimation()->SoftReset();
            pPerformer->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
            g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->RemoveCutsceneMove(nCurrentMove, TRUE, FALSE);
        }
        else if (pPerformer->GetCombatAnimation()->IsAnimationPlaying())
        {
            pPerformer->GetCombatAnimation()->SoftReset();
            pPerformer->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
        }
        BOOL bMoveToTarget = TRUE;
        BOOL bTargetReorients = TRUE;
        g_pRules->Get2DArrays()->Get2DA(TWODA_CUTSCENEFLAGS)->GetINTEntry(nMoveFlags, CUTSCENEFLAGS_COLUMN_MOVETOTARGET, &bMoveToTarget);
        g_pRules->Get2DArrays()->Get2DA(TWODA_CUTSCENEFLAGS)->GetINTEntry(nMoveFlags, CUTSCENEFLAGS_COLUMN_TARGETREORIENTS, &bTargetReorients);
        g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->AddNewCutsceneMove(pPerformer, pTarget, nMove, nReactionAnim, nEffect, nEffectParam, fEffectDuration, bMoveToTarget, bTargetReorients);
        unsigned __int64 nStartTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(0)->m_nStartTime = nStartTime;
        int nLastMove = g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->m_lMoves.GetSize() - 1;
        if (nCurrentMove != -1)
        {
            g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->PostMessage(2, g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(nLastMove));
        }
        g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->ExecuteNextCutsceneMove(nLastMove, TRUE);
    }
    if (!pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0047C6A0
int CVirtualMachineCommands::ExecuteCommandPlaceableCastProjectile(int nCommandId, int nParameters)
{
    Vector vSourcePosition;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidPlaceable;
    OBJECT_ID oidTarget;
    int nSpellId;
    int nEffect;
    int nEffectParameter;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable) ||
        !pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopVector(&vSourcePosition) ||
        !pVirtualMachine->StackPopInteger(&nSpellId) ||
        !pVirtualMachine->StackPopInteger(&nEffect) ||
        !pVirtualMachine->StackPopInteger(&nEffectParameter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        pObject->AsCArtPlaceable()->CastSpell(nSpellId, vSourcePosition, oidTarget, nEffect, nEffectParameter);
    }
    if (!pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0047C7E0
int CVirtualMachineCommands::ExecuteCommandActionPlayAnimation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nFlagsType = 0;
    int nStartTimeType = 0;
    float* pStartTime = NULL;
    float fStartTime = 0.0f;
    int* pFlags = NULL;
    int nFlags = 0;
    int nAnimation;
    float fSpeed;
    float fDurationSeconds;
    BOOL bScripted;

    if (!pVirtualMachine->StackPopInteger(&nAnimation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fSpeed))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fDurationSeconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_PLAY_ANIMATION_ADVANCED)
    {
        if (!pVirtualMachine->StackPopFloat(&fStartTime))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        nStartTimeType = ACTION_PARAMETER_TYPE_FLOAT;
        pStartTime = &fStartTime;
        if (nParameters >= 5)
        {
            if (!pVirtualMachine->StackPopInteger(&nFlags))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            nFlagsType = ACTION_PARAMETER_TYPE_INT;
            pFlags = &nFlags;
        }
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive() && !pObject->GetDead())
        {
            if (pObject->AsCCreature() == NULL || !pObject->AsCCreature()->GetIsStunnedOrKnockedDown())
            {
                bScripted = TRUE;
                if (nCommandId != COMMAND_PLAY_ANIMATION && nCommandId != COMMAND_PLAY_ANIMATION_ADVANCED)
                {
                    pObject->AddAction(ACTION_PLAYANIMATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fDurationSeconds, ACTION_PARAMETER_TYPE_INT, &bScripted, nStartTimeType, pStartTime, nFlagsType, pFlags);
                    return 0;
                }
                pObject->AddActionToFront(ACTION_PLAYANIMATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fDurationSeconds, ACTION_PARAMETER_TYPE_INT, &bScripted, nStartTimeType, pStartTime, nFlagsType, pFlags);
            }
        }
    }
    return 0;
}

// PC 0x0047C9E0
int CVirtualMachineCommands::ExecuteCommandActionPlayerCombat(int nCommandId, int nParameters)
{
    CGameObject* pObject;
    if (m_bValidObjectRunScript != TRUE || g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) != CObjectStorage::RC_SUCCESS)
    {
        return 0;
    }
    if (!pObject->GetAIActive())
    {
        return 0;
    }
    pObject->AddAction(ACTION_PLAYERCOMBAT, ACTION_GROUP_NEW);
    return 0;
}

// PC 0x0047CAA0
int CVirtualMachineCommands::ExecuteCommandActionPlaySound2D(int nCommandId, int nParameters)
{
    CExoString sSoundCue;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetSoundSource() && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_PLAYSOUND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sSoundCue);
        }
    }
    return 0;
}

// PC 0x0047CBC0
int CVirtualMachineCommands::ExecuteCommandActionPlaySound3D(int nCommandId, int nParameters)
{
    CExoString sSoundCue;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject == NULL || !pObject->GetSoundSource() || !pObject->GetAIActive())
        {
            return 0;
        }
        pObject->AddAction(ACTION_PLAYSOUND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sSoundCue, ACTION_PARAMETER_TYPE_INT, &m_oidObjectRunScript);
    }
    return 0;
}

// PC 0x0047CCE0
int CVirtualMachineCommands::ExecuteCommandActionPlaySoundAtPosition(int nCommandId, int nParameters)
{
    CExoString sSoundCue;
    Vector vPosition;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetSoundSource() && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_PLAYSOUND, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_STRING, &sSoundCue, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ);
        }
    }
    return 0;
}

// PC 0x0047CE30
int CVirtualMachineCommands::ExecuteCommandActionRandomWalk(int nCommandId, int nParameters)
{
    EXOLOG("ActionRandomWalk");
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nRange = 7;
    if (nParameters > 0 && !pVirtualMachine->StackPopInteger(&nRange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
        {
            Vector vPosition = pObject->GetPosition();
            CArea* pArea = pObject->GetArea();
            CResRef cResRef;
            if (pArea != NULL)
            {
                if (!pObject->GetAIActive())
                {
                    return 0;
                }
                OBJECT_ID oidArea = pArea->GetId().GetId();
                pObject->AddAction(ACTION_RANDOMWALK, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fX, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fY, ACTION_PARAMETER_TYPE_FLOAT, &vPosition.m_fZ, ACTION_PARAMETER_TYPE_DWORD, &oidArea, ACTION_PARAMETER_TYPE_INT, &nRange);
            }
            EXOLOG("ActionRandomWalk successful.");
            return 0;
        }
    }
    EXOLOG("ActionRandomWalk failed.");
    return 0;
}

// PC 0x0047CFD0
int CVirtualMachineCommands::ExecuteCommandActionResumeConversation(int nCommandId, int nParameters)
{
    int nResumeCount;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nResumeCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_RESUMECONVERSATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nResumeCount);
        }
    }
    return 0;
}

// PC 0x0047D090
int CVirtualMachineCommands::ExecuteCommandActionSetFacing(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bInstant = TRUE;
    OBJECT_ID oidTarget;
    int nDirection;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nDirection))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_SETFACING, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &nDirection, ACTION_PARAMETER_TYPE_INT, &bInstant);
        }
    }
    return 0;
}

// PC 0x0047D160
int CVirtualMachineCommands::ExecuteCommandActionSpeakStrRef(int nCommandId, int nParameters)
{
    int nStrRef;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_SPEAKSTRREF, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nStrRef);
        }
    }
    return 0;
}

// PC 0x0047D220
int CVirtualMachineCommands::ExecuteCommandActionStartConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sDialogResRef("");
    int nConversationDelay = 0;
    int nIgnoreLineOfSight = 0;
    BOOL bWidescreen = FALSE;
    int nResetZoom = 0;
    int nFlags = 1;
    OBJECT_ID oidConverseWith;
    int nRange;

    if (!pVirtualMachine->StackPopObject(&oidConverseWith))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sDialogResRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nRange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nConversationDelay))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nIgnoreLineOfSight))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bWidescreen))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bWidescreen = !bWidescreen;
    if (!pVirtualMachine->StackPopInteger(&nResetZoom))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 7 && !pVirtualMachine->StackPopInteger(&nFlags))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nRange < 0)
    {
        nRange = 0;
    }
    if (nConversationDelay < 0)
    {
        nConversationDelay = 0;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetAIActive())
        {
            if (pObject->GetAILevel() == 0)
            {
                g_pAppBase->GetAIMaster()->SetAILevel(pObject, AI_LEVEL_LOW);
            }
            pObject->AddAction(ACTION_STARTCONVERSATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidConverseWith, ACTION_PARAMETER_TYPE_STRING, &sDialogResRef, ACTION_PARAMETER_TYPE_INT, &nRange, ACTION_PARAMETER_TYPE_INT, &nConversationDelay, ACTION_PARAMETER_TYPE_INT, &nIgnoreLineOfSight, ACTION_PARAMETER_TYPE_INT, &bWidescreen, ACTION_PARAMETER_TYPE_INT, &nResetZoom, ACTION_PARAMETER_TYPE_INT, &nFlags);
        }
    }
    return 0;
}

// PC 0x0047D420
int CVirtualMachineCommands::ExecuteCommandActionWait(int nCommandId, int nParameters)
{
    float fSeconds;
    CGameObject* pObject;
    int nSemaphoreCount = INT_MAX;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopInteger(&nSemaphoreCount))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (nSemaphoreCount <= 0)
        {
            nSemaphoreCount = INT_MAX;
        }
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->GetAIActive())
        {
            pObject->AddAction(ACTION_WAIT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &fSeconds, ACTION_PARAMETER_TYPE_INT, &nSemaphoreCount);
        }
    }
    return 0;
}

// PC 0x004A0A70
int CVirtualMachineCommands::ExecuteCommandAddCombatStyle(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget = OBJECT_INVALID;
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    int nStyleIndex = -1;
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nStyleIndex))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    int nLevel = 1;
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nLevel))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    int nMapping = STYLEMAP_NONE;
    if (nParameters > 3 && !g_pAppBase->GetVirtualMachine()->StackPopInteger(&nMapping))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bDisplayFeedback = TRUE;
    if (nParameters > 4)
    {
        if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bDisplayFeedback))
        {
            nResult = VM_ERROR_STACK_UNDERFLOW;
        }
        bDisplayFeedback = bDisplayFeedback != FALSE;
    }
    if (oidTarget != OBJECT_INVALID)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pCreature != NULL && nStyleIndex >= 0)
        {
            pCreature->AddStyle(nStyleIndex, (unsigned char)nLevel);
            if (pCreature->AsCPlayerCreature() != NULL)
            {
                if (!Kiosk && bDisplayFeedback && !g_pAppBase->GetCombat()->GetStyleDuration(nStyleIndex))
                {
                    CPlayerCreature* pPlayer = pCreature->AsCPlayerCreature();
                    pPlayer->m_cRewardFeedback.AddNewStyle(nStyleIndex);
                }
                if (nMapping != STYLEMAP_NONE)
                {
                    int nDefaultSlot = 0;
                    if (nMapping == STYLEMAP_AUTO)
                    {
                        if (pCreature->AsCPlayerCreature()->m_cStyleMapping.m_anStyle[0] == -1)
                        {
                            nDefaultSlot = 0;
                        }
                        else if (pCreature->AsCPlayerCreature()->m_cStyleMapping.m_anStyle[1] == -1)
                        {
                            nDefaultSlot = 1;
                        }
                        else if (pCreature->AsCPlayerCreature()->m_cStyleMapping.m_anStyle[2] == -1)
                        {
                            nDefaultSlot = 2;
                        }
                        else if (pCreature->AsCPlayerCreature()->m_cStyleMapping.m_anStyle[3] == -1)
                        {
                            nDefaultSlot = 3;
                        }
                    }
                    else
                    {
                        nDefaultSlot = nMapping - STYLEMAP_1;
                    }
                    int nStartSlot = 0;
                    if (nMapping != STYLEMAP_AUTO)
                    {
                        nStartSlot = nMapping - STYLEMAP_1;
                    }
                    int nSlot;
                    int nTries = 0;
                    while (nTries <= STYLEMAPPING_NUM_SLOTS)
                    {
                        nSlot = (nTries + nStartSlot) % STYLEMAPPING_NUM_SLOTS;
                        if (pCreature->AsCPlayerCreature()->m_cStyleMapping.m_anStyle[nSlot] == -1)
                        {
                            break;
                        }
                        nTries++;
                        if (nTries > STYLEMAPPING_NUM_SLOTS)
                        {
                            nSlot = nDefaultSlot;
                        }
                    }
                    pCreature->AsCPlayerCreature()->m_cStyleMapping.m_anStyle[nSlot] = nStyleIndex;
                    if (g_pAppBase->GetGuiManager()->GetCombatStyleSelector() != NULL)
                    {
                        g_pAppBase->GetGuiManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
                    }
                }
            }
        }
    }
    return nResult;
}

// PC 0x0047D520
int CVirtualMachineCommands::ExecuteCommandAddCombatStylePoints(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget = OBJECT_INVALID;
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    int nPoints = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nPoints))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (oidTarget != OBJECT_INVALID)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
        {
            pObject->AsCPlayerCreature()->m_cStyleMapping.m_nCombatStylePoints += nPoints;
        }
    }
    return nResult;
}

// PC 0x0049FFA0
int CVirtualMachineCommands::ExecuteCommandAddKnownRecipe(int nCommandId, int nParameters)
{
    int nRecipeIndex;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nRecipeIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nRecipeIndex >= 0)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (!pPlayer->m_lKnownRecipes.Contains(nRecipeIndex))
        {
            pPlayer->m_lKnownRecipes.Add(nRecipeIndex);
        }
    }
    return 0;
}

// PC 0x0047D5D0
int CVirtualMachineCommands::ExecuteCommandApplyEffectInRadius(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pCenter;
    int nDurationType;
    void* pStructure;
    float fDuration;
    float fRadius;
    BOOL bIgnoreCreator;
    int nObject;

    if (pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pCenter) &&
        pVirtualMachine->StackPopInteger(&nDurationType) &&
        pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, &pStructure) &&
        pVirtualMachine->StackPopFloat(&fDuration) &&
        pVirtualMachine->StackPopFloat(&fRadius) &&
        pVirtualMachine->StackPopInteger(&bIgnoreCreator))
    {
        CGameEffect* pEffect = (CGameEffect*)pStructure;
        pEffect->SetDurationType((unsigned short)nDurationType);
        pEffect->m_fDuration = fDuration;
        CObjectId oidTarget;
        CObjectId* pTargets = NULL;
        int nTargets = g_pAppBase->GetCampaign()->GetActiveArea()->GetAllInRange(pCenter->m_vPosition, OBJECT_TYPE_CREATURE, fRadius, &pTargets);
        for (nObject = 0; nObject < nTargets; nObject++)
        {
            oidTarget = pTargets[nObject];
            CGameObject* pTarget;
            if ((!bIgnoreCreator || oidTarget.GetId() != m_oidObjectRunScript) && (pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget)) != NULL)
            {
                CGameEffect* pCopy = new CGameEffect(pEffect, TRUE);
                if (pEffect->GetType() == CEffectListHandler::EFFECT_LINK)
                {
                    pTarget->Effects_SetUpdatingEffects(TRUE);
                }
                pTarget->Effects_ApplyEffect(pEffect, FALSE, TRUE);
                pTarget->Effects_SetUpdatingEffects(FALSE);
            }
        }
        delete pEffect;
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x0047D7C0
int CVirtualMachineCommands::ExecuteCommandApplyEffectToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    int nDurationType;
    void* pStructure;
    float fDuration;

    if (!pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopInteger(&nDurationType) ||
        !pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, &pStructure) ||
        !pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = (CGameEffect*)pStructure;
    if (pEffect->GetType() != EFFECT_TYPE_DYING && pEffect->GetType() != EFFECT_TYPE_DEATH)
    {
        pEffect->SetDurationType((unsigned short)nDurationType);
    }
    pEffect->m_fDuration = fDuration;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pCreature != NULL)
    {
        pCreature->ApplyEffect(pEffect);
    }
    else
    {
        delete pEffect;
    }
    return 0;
}

// PC 0x0049D090
int CVirtualMachineCommands::ExecuteCommandApplyStyleAdvanceLine(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nStyle;
    int nRow;
    if (pVirtualMachine->StackPopObject(&oidObject) &&
        pVirtualMachine->StackPopInteger(&nStyle) &&
        pVirtualMachine->StackPopInteger(&nRow))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
        if (pObject != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            if (pCreature != NULL)
            {
                for (int nIndex = 0; nIndex < pCreature->GetStyleList().num; nIndex++)
                {
                    CStyleDescriptor* pStyle = pCreature->GetStyleList()[nIndex];
                    if (pStyle->m_nStyle == nStyle)
                    {
                        pCreature->ApplyStyleLevelUpRow(pStyle, nRow);
                        pStyle->LoadWeaponDefinition();
                        if (pCreature->IsActive() && pCreature->GetCombatState() != 0)
                        {
                            pCreature->EquipWeapons(FALSE);
                        }
                    }
                }
            }
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x0047D8B0
int CVirtualMachineCommands::ExecuteCommandApplyVisualEffectAtPoint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHeading = 0;
    void* pStructure;
    int nVisualEffectId;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, &pStructure))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nVisualEffectId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters == 3 && !pVirtualMachine->StackPopInteger(&nHeading))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptLocation* pLocation = (CScriptLocation*)pStructure;
    CGameObject* pArea = g_pAppBase->GetCampaign()->GetGameObject(pLocation->m_oidArea);
    if (pArea != NULL && pArea->AsCArea() != NULL)
    {
        pArea->VisualEffect_CreateInArea((unsigned short)nVisualEffectId, TRUE, EFFECT_LOD_NEVER, pLocation->m_vPosition, 0, nHeading);
    }
    delete pLocation;
    return 0;
}

// PC 0x0047D980
int CVirtualMachineCommands::ExecuteCommandApplyVisualEffectToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHeading = 0;
    OBJECT_ID oidTarget;
    int nVisualEffectId;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nVisualEffectId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters == 3 && !pVirtualMachine->StackPopInteger(&nHeading))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->GetCGameObject_VisualEffects() != NULL)
    {
        pObject->VisualEffect_Create((unsigned short)nVisualEffectId, TRUE, EFFECT_LOD_NEVER, 0, nHeading, OBJECT_INVALID, "Root", "Root", Vector(0.0f, 0.0f, 0.0f));
    }
    return 0;
}

// PC 0x0047DAD0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableCanUse(int nCommandId, int nParameters)
{
    CExoString sUse;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidPlaceable;
    int nResult;
    if (pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) == CObjectStorage::RC_SUCCESS && pObject->AsCArtPlaceable() != NULL)
        {
            if (pVirtualMachine->StackPopString(&sUse))
            {
                nResult = pVirtualMachine->StackPushInteger(pObject->AsCArtPlaceable()->CanUse(sUse.CStr())) ? 0 : VM_ERROR_STACK_OVERFLOW;
            }
            else
            {
                nResult = VM_ERROR_STACK_UNDERFLOW;
            }
        }
        else
        {
            nResult = 0;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0047DBC0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableGetState(int nCommandId, int nParameters)
{
    OBJECT_ID oidPlaceable;
    CExoString sState;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult = 0;

    if (pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) != CObjectStorage::RC_SUCCESS || pObject->AsCArtPlaceable() == NULL)
        {
            if (!pVirtualMachine->StackPushString(CExoString()))
            {
                nResult = VM_ERROR_STACK_OVERFLOW;
            }
        }
        else
        {
            nResult = pVirtualMachine->StackPushString(pObject->AsCArtPlaceable()->GetState()) ? 0 : VM_ERROR_STACK_OVERFLOW;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0047DCD0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableGetPreviousState(int nCommandId, int nParameters)
{
    OBJECT_ID oidPlaceable;
    CExoString sState;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult;

    if (pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) == CObjectStorage::RC_SUCCESS && pObject->AsCArtPlaceable() != NULL)
        {
            nResult = pVirtualMachine->StackPushString(pObject->AsCArtPlaceable()->GetPreviousState()) ? 0 : VM_ERROR_STACK_OVERFLOW;
        }
        else
        {
            nResult = 0;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0047DDA0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableGetUse(int nCommandId, int nParameters)
{
    CExoString sUse;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidPlaceable;
    int nResult;
    if (pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) == CObjectStorage::RC_SUCCESS && pObject->AsCArtPlaceable() != NULL)
        {
            switch (nCommandId)
            {
            default:
                sUse = "";
                break;
            case COMMAND_GET_NEXT_USE:
                sUse = pObject->AsCArtPlaceable()->GetUse(FALSE);
                break;
            case COMMAND_GET_FIRST_USE:
                sUse = pObject->AsCArtPlaceable()->GetUse(TRUE);
                break;
            }
            nResult = pVirtualMachine->StackPushString(sUse) ? 0 : VM_ERROR_STACK_OVERFLOW;
        }
        else
        {
            nResult = 0;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0047DEB0
int CVirtualMachineCommands::ExecuteCommandArtPlaceableUse(int nCommandId, int nParameters)
{
    CExoString sUse;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidPlaceable;
    int nResult;

    if (pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        CGameObject* pObject;
        OBJECT_ID oidUser;
        if (g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable, &pObject) == CObjectStorage::RC_SUCCESS && pObject->AsCArtPlaceable() != NULL)
        {
            if (pVirtualMachine->StackPopString(&sUse))
            {
                oidUser = CObjectId::INVALID_OID.GetId();
                if (nParameters >= 3)
                {
                    pVirtualMachine->StackPopObject(&oidUser);
                }
                BOOL bUsed = pObject->AsCArtPlaceable()->Use(sUse.CStr(), oidUser);
                nResult = pVirtualMachine->StackPushInteger(bUsed == TRUE) ? 0 : VM_ERROR_STACK_OVERFLOW;
            }
            else
            {
                nResult = VM_ERROR_STACK_UNDERFLOW;
            }
        }
        else
        {
            if (!pVirtualMachine->StackPopString(&sUse) || !pVirtualMachine->StackPopObject(&oidUser))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (!pVirtualMachine->StackPushInteger(0))
            {
                return VM_ERROR_STACK_OVERFLOW;
            }
            nResult = 0;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0047E060
int CVirtualMachineCommands::ExecuteCommandAurPostString(int nCommandId, int nParameters)
{
    CExoString sString;
    int nX;
    int nY;
    float fLife;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPopFloat(&fLife))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    AurPostString(sString.CStr(), nX, nY, fLife);
    return 0;
}

// PC 0x004A0020
int CVirtualMachineCommands::ExecuteCommandAssignCommand(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CObjectId oidSubject = CObjectId::INVALID_ID;
    OBJECT_ID oidActionSubject;
    if (!pVirtualMachine->StackPopObject(&oidActionSubject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    oidSubject = oidActionSubject;
    CVirtualMachineScript* pScript = NULL;
    if (!pVirtualMachine->StackPopCommand_Internal(&pScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidSubject, &pObject) == CObjectStorage::RC_SUCCESS)
    {
        EXOLOG("AssignCommand to %s\n", pObject->GetTag().CStr());
        CObjectId oidCaller = CObjectId::INVALID_OID;
        if (m_bValidObjectRunScript == TRUE)
        {
            oidCaller = m_oidObjectRunScript;
        }
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, oidCaller, oidSubject, CAIMaster::EVENT_TIMED_EVENT, pScript);
        return 0;
    }
    if (pScript != NULL)
    {
        delete pScript;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0047E160
int CVirtualMachineCommands::ExecuteCommandAttachObjectToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sPartName;
    OBJECT_ID oidObjectA;
    OBJECT_ID oidObjectB;
    BOOL bAttached = FALSE;

    if (pVirtualMachine->StackPopObject(&oidObjectA) &&
        pVirtualMachine->StackPopObject(&oidObjectB) &&
        pVirtualMachine->StackPopString(&sPartName))
    {
        CGameObject* pObjectA = g_pAppBase->GetCampaign()->GetGameObject(oidObjectA);
        CGameObject* pObjectB = g_pAppBase->GetCampaign()->GetGameObject(oidObjectB);
        if (pObjectA != NULL && pObjectA->GetAnimBase() != NULL && pObjectB != NULL && pObjectB->GetAnimBase() != NULL)
        {
            Gob* pModelA = pObjectA->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY);
            Gob* pModelB = pObjectB->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY);
            Part* pPart = pModelB->GetPart(sPartName.CStr());
            EXOWARNING(pPart != NULL, "Not a valid partname!");
            if (pModelA != NULL && pPart != NULL)
            {
                pModelA->AttachToPart(pModelB, pPart, 0, 3);
                bAttached = TRUE;
            }
        }
        if (!pVirtualMachine->StackPushInteger(bAttached))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x0047E350
int CVirtualMachineCommands::ExecuteCommandBarkString(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoLocString sText;
    OBJECT_ID oidCreature;
    int nStrRef;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sText.SetStringRef(nStrRef);
    sText.SetTlkFlags(0);
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject == NULL)
    {
        pObject = g_pAppBase->GetCampaign()->GetActiveArea();
    }
    else if (pObject->GetCGameObject_AI() == NULL)
    {
        pObject = pObject->GetArea();
    }
    if (pObject == NULL)
    {
        return 0;
    }
    float fDuration;
    OBJECT_ID oidPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetId();
    unsigned char nGender = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender();
    pObject->DisplayFloatingText(sText, oidPlayer, nGender, "", FALSE, fDuration, TRUE, TRUE, TRUE, TRUE, FALSE);
    return 0;
}

// PC 0x0047E530
int CVirtualMachineCommands::ExecuteCommandBarkStringPlaying(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPlaying = TRUE;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        bPlaying = pObject->GetCGameObject_AI()->m_cVoiceCue.m_bPlaying;
    }
    if (!pVirtualMachine->StackPushInteger(bPlaying))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0047E5C0
int CVirtualMachineCommands::ExecuteCommandBeginConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObjectToDialog = OBJECT_INVALID;
    BOOL bStarted = FALSE;
    CExoString sResRef;
    CResRef cDialog;
    CGameObject* pTarget = NULL;

    if (!pVirtualMachine->StackPopObject(&oidObjectToDialog))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sResRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOASSERTMSG(sResRef.IsEmpty(), "You can no longer pass a nonblank resref in the script command BeginConversation()");
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL)
        {
            if (pObject->AsCPlayerCreature() == NULL || !pObject->AsCPlayerCreature()->GetIsStunnedOrKnockedDown())
            {
                if (oidObjectToDialog == OBJECT_INVALID)
                {
                    oidObjectToDialog = pObject->GetDelayedConversation();
                }
                pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidObjectToDialog);
                if (pTarget != NULL &&
                    (pTarget->AsCPlayerCreature() == NULL || !pTarget->AsCPlayerCreature()->GetIsStunnedOrKnockedDown()))
                {
                    pObject->ClearAllActions();
                    pTarget->ClearAllActions();
                    if (g_pAppBase->IsPlayerInCombatState())
                    {
                        g_pAppBase->DeactivatePlayerCombatAreas();
                        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                        pPlayer->GetCombatAnimation()->ResetExcludingMeta();
                    }
                    cDialog = sResRef;
                    if (!cDialog.IsValid())
                    {
                        cDialog = pObject->GetConversationResRef();
                    }
                    if (pTarget->AsCPlayerCreature() != NULL)
                    {
                        if (pObject->StartConversation(oidObjectToDialog, cDialog, FALSE, pObject->GetConversationOneLiner()))
                        {
                            bStarted = TRUE;
                        }
                    }
                    else if (pObject->AsCPlayerCreature() != NULL)
                    {
                        if (pTarget->StartConversation(m_oidObjectRunScript, cDialog, FALSE, pObject->GetConversationOneLiner()))
                        {
                            bStarted = TRUE;
                        }
                    }
                    else
                    {
                        if (pTarget->StartConversation(m_oidObjectRunScript, cDialog, FALSE, pObject->GetConversationOneLiner()))
                        {
                            bStarted = TRUE;
                        }
                    }
                }
            }
            if (!bStarted)
            {
                pObject->SetLockOrientationToObject(OBJECT_INVALID);
                if (pTarget != NULL)
                {
                    pTarget->SetLockOrientationToObject(OBJECT_INVALID);
                }
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bStarted))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0047E880
int CVirtualMachineCommands::ExecuteCommandChangeFaction(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObjectToChangeFaction;
    int nFaction = 0;
    OBJECT_ID oidMemberOfFactionToJoin;
    int nStandardFaction;
    CGameObject* pObject;

    if (!pVirtualMachine->StackPopObject(&oidObjectToChangeFaction))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_CHANGE_FACTION)
    {
        if (!pVirtualMachine->StackPopObject(&oidMemberOfFactionToJoin))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (g_pAppBase->GetCampaign()->GetGameObject(oidMemberOfFactionToJoin, &pObject) != CObjectStorage::RC_SUCCESS || pObject->GetCGameObject_AI() == NULL)
        {
            return 0;
        }
        CGameObject_AI* pAI = pObject->GetCGameObject_AI();
        nFaction = pAI->GetFaction();
    }
    else if (nCommandId == COMMAND_CHANGE_TO_STANDARD_FACTION)
    {
        if (!pVirtualMachine->StackPopInteger(&nStandardFaction))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (nStandardFaction <= 0 || nStandardFaction > STANDARD_FACTION_LAST)
        {
            return 0;
        }
        nFaction = (unsigned short)nStandardFaction;
    }
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObjectToChangeFaction, &pObject) == CObjectStorage::RC_SUCCESS &&
        pObject->AsCPlayerCreature() == NULL &&
        pObject->GetCGameObject_AI() != NULL)
    {
        pObject->GetCGameObject_AI()->SetFaction(nFaction);
    }
    return 0;
}

// PC 0x0047E9B0
int CVirtualMachineCommands::ExecuteCommandCreateDestroyItem(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidOwner;
    int nItemType;
    int nCount;

    if (pVirtualMachine->StackPopObject(&oidOwner) &&
        pVirtualMachine->StackPopInteger(&nItemType) &&
        pVirtualMachine->StackPopInteger(&nCount))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
        if (pObject == NULL || pObject->GetCGameObject_Inventory() == NULL)
        {
            return 0;
        }
        if (nCommandId == COMMAND_CREATE_ITEM)
        {
            if (pObject->AsCCreature() != NULL)
            {
                pObject->AsCCreature()->AcquireItem((unsigned short)nItemType, (unsigned char)nCount, FALSE);
            }
            else
            {
                pObject->GetCGameObject_Inventory()->AddItem(nItemType, nCount);
            }
        }
        else if (nCommandId == COMMAND_DESTROY_ITEM)
        {
            pObject->GetCGameObject_Inventory()->RemoveItem(nItemType, nCount);
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x0047EAC0
int CVirtualMachineCommands::ExecuteCommandCreateGroundPile(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nItem;
    CScriptLocation* pLocation;

    if (!pVirtualMachine->StackPopInteger(&nItem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGroundPile* pGroundPile = new CGroundPile();
    pGroundPile->Init(nItem, 1, pLocation->m_vPosition, pLocation->m_vOrientation, 0);
    pGroundPile->Activate();
    delete pLocation;
    return 0;
}

// PC 0x0047EBA0
int CVirtualMachineCommands::ExecuteCommandTransferItem(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidFrom;
    OBJECT_ID oidTo;
    int nItemType;
    int nCount;

    if (!pVirtualMachine->StackPopObject(&oidFrom) ||
        !pVirtualMachine->StackPopObject(&oidTo) ||
        !pVirtualMachine->StackPopInteger(&nItemType) ||
        pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pFrom = g_pAppBase->GetCampaign()->GetGameObject(oidFrom);
    CGameObject* pTo = g_pAppBase->GetCampaign()->GetGameObject(oidTo);
    if (pFrom != NULL && pFrom->GetCGameObject_Inventory() != NULL && pTo != NULL && pTo->GetCGameObject_Inventory() != NULL)
    {
        pFrom->GetCGameObject_Inventory()->MoveItemTo(pTo->GetCGameObject_Inventory(), nItemType, nCount);
    }
    return 0;
}

// PC 0x0049D190
int CVirtualMachineCommands::ExecuteCommandCleanCutsceneMoveQueue(int nCommandId, int nParameters)
{
    g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->CleanCreatures();
    g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->m_lMoves.RemoveAll(FALSE);
    return 0;
}

// PC 0x0047ECA0
int CVirtualMachineCommands::ExecuteCommandClearAllActions(int nCommandId, int nParameters)
{
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
        {
            pObject->ClearAllActions();
            pObject->SetLockOrientationToObject(CObjectId::INVALID_OID.GetId());
        }
    }
    return 0;
}

// PC 0x0047ED30
int CVirtualMachineCommands::ExecuteCommandClearAMPSettings(int nCommandId, int nParameters)
{
    CAmpEffect::RemoveTop();
    return 0;
}

// PC 0x0047ED40
int CVirtualMachineCommands::ExecuteCommandEffectDamage(int nCommandId, int nParameters)
{
    int nModifyBy = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int n2DAEffect = 0;
    switch (nCommandId)
    {
    case COMMAND_EFFECT_DAMAGE_HEALTH:
        n2DAEffect = EFFECT_2DA_DAMAGE_HEALTH;
        break;
    case COMMAND_EFFECT_DAMAGE_CHI:
        n2DAEffect = EFFECT_2DA_DAMAGE_CHI;
        break;
    case COMMAND_EFFECT_DAMAGE_FOCUS:
        n2DAEffect = EFFECT_2DA_DAMAGE_FOCUS;
        break;
    case COMMAND_EFFECT_DAMAGE_DRUNK:
        n2DAEffect = EFFECT_2DA_DAMAGE_DRUNK;
        break;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(n2DAEffect, 0);
    pEffect->SetCreator(m_oidObjectRunScript);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0049D1C0
int CVirtualMachineCommands::ExecuteCommandDelayCommand(int nCommandId, int nParameters)
{
    CVirtualMachineScript* pScript = NULL;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fSeconds;

    if (!pVirtualMachine->StackPopFloat(&fSeconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopCommand_Internal(&pScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOLOG("DelayCommand to future time: %f\n", fSeconds);
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
        {
            CObjectId oidCaller = CObjectId::INVALID_OID;
            if (m_bValidObjectRunScript == TRUE)
            {
                oidCaller = m_oidObjectRunScript;
            }
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, (unsigned long)(fSeconds * 1000.0f), oidCaller, m_oidObjectRunScript, CAIMaster::EVENT_TIMED_EVENT, pScript);
            EXOLOG("DelayCommand successful.\n");
            return 0;
        }
        EXOLOG("DelayCommand failed.  Object doesn't exist.\n");
        if (pScript != NULL)
        {
            delete pScript;
            pScript = NULL;
        }
        EXOLOG("AtTime Denied.  Object doesn't exist.\n");
        return 0;
    }
    EXOLOG("DelayCommand failed.  Not run from object.\n");
    if (pScript != NULL)
    {
        delete pScript;
        pScript = NULL;
    }
    EXOLOG("AtTime Denied.  Not run from object.\n");
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandDeleteVar(int nCommandId, int nParameters)
{
    CExoString sName;
    CExoString sValue;
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nVarNum = 0;
    if (!g_pRules->Get2DArrays()->GetGlobalsTable()->GetINTEntry(sName, GLOBALS_COLUMN_ID, &nVarNum))
    {
        EXOWARNING(FALSE, (CExoString("Global variable ") + sName + " not found, used in " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName).CStr());
        return GLOBALS_ERROR_NOT_FOUND;
    }
    switch (nCommandId)
    {
    case COMMAND_DELETE_LOCAL_INT:
        pVarTable->DestroyInt(nVarNum, 0);
        break;
    case COMMAND_DELETE_LOCAL_FLOAT:
        pVarTable->DestroyFloat(nVarNum, 0);
        break;
    case COMMAND_DELETE_LOCAL_STRING:
        pVarTable->DestroyString(nVarNum, 0);
        break;
    case COMMAND_DELETE_LOCAL_OBJECT:
        pVarTable->DestroyObject(nVarNum, 0);
        break;
    case COMMAND_DELETE_LOCAL_LOCATION:
        pVarTable->DestroyLocation(nVarNum, 0);
        break;
    }
    return 0;
}

// PC 0x0047EE20
int CVirtualMachineCommands::ExecuteCommandDeleteVarLocal(int nCommandId, int nParameters)
{
    CExoString sValue;
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nVarNum;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nVarNum))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nCommandId)
    {
    case COMMAND_DELETE_LOCAL_INT:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyInt(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_FLOAT:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyFloat(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_STRING:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyString(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_OBJECT:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyObject(oidObject, nVarNum);
        }
        break;
    case COMMAND_DELETE_LOCAL_LOCATION:
        if (pVarTable != NULL)
        {
            pVarTable->DestroyLocation(oidObject, nVarNum);
        }
        break;
    }
    return 0;
}

// PC 0x0047EF70
int CVirtualMachineCommands::ExecuteCommandDestroyCrustEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nEffectID;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nEffectID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCrustEffect::Finish(oidCreature, nEffectID, TRUE);
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandSetForceDistortion(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x0047EFD0
int CVirtualMachineCommands::ExecuteCommandDestroyObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidDestroy;
    float fDelay;

    if (!pVirtualMachine->StackPopObject(&oidDestroy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fDelay))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    unsigned long nCalendarDay = g_pAppBase->GetWorldTimer()->GetCalendarDayFromSeconds(fDelay);
    unsigned long nTimeOfDay = g_pAppBase->GetWorldTimer()->GetTimeOfDayFromSeconds(fDelay);
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(nCalendarDay, nTimeOfDay, m_oidObjectRunScript, oidDestroy, CAIMaster::EVENT_DESTROY_OBJECT, CAIVariantData());
    return 0;
}

// PC 0x0047F0D0
int CVirtualMachineCommands::ExecuteCommandDetachObject(int nCommandId, int nParameters)
{
    OBJECT_ID oidObject;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetAnimBase() != NULL)
    {
        Gob* pModel = pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY);
        if (pModel != NULL)
        {
            pModel->AttachToObject(NULL, NULL, 0, 3);
        }
    }
    return 0;
}

// PC 0x0047F160
int CVirtualMachineCommands::ExecuteCommandDisableCombatAI(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bDisable = FALSE;

    if (!pVirtualMachine->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCombat()->DisableCombatAI(bDisable);
    return 0;
}

// PC 0x0047F1B0
int CVirtualMachineCommands::ExecuteCommandDisableCreatureCombatAI(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bDisable = FALSE;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CCreature* pCreature = pCampaign->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->DisableCreatureCombatAIFromScripting(bDisable);
    }
    return 0;
}

// PC 0x0047F230
int CVirtualMachineCommands::ExecuteCommandDisableHexgrid(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    BOOL bDisable;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CCreature* pCreature = pCampaign->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->m_bHexGridValid = !bDisable;
    }
    return 0;
}

// PC 0x0047F2B0
int CVirtualMachineCommands::ExecuteCommandDisableMusicStateChanges(int nCommandId, int nParameters)
{
    BOOL bDisable;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bDisable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pExoSound->m_bDisableMusicStateChanges = bDisable;
    return 0;
}

// PC 0x0047F2F0
int CVirtualMachineCommands::ExecuteCommandDisableSoundSet(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMask;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopInteger(&nMask))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (oidCreature != OBJECT_INVALID)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL)
        {
            pCreature->GetCGameObject_SoundSource()->DisableSoundSet(nMask);
        }
        return 0;
    }
    for (unsigned long nCreature = 0;
         nCreature < g_pAppBase->GetCampaign()->GetTotalCreatureCount();
         nCreature++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetTotalCreature(nCreature);
        if (pCreature != NULL)
        {
            pCreature->GetCGameObject_SoundSource()->DisableSoundSet(nMask);
        }
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_SoundSource()->DisableSoundSet(nMask);
    return 0;
}

// PC 0x0047F470
int CVirtualMachineCommands::ExecuteCommandDisplayFloatyFeedback(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    STR_RES strRes;
    CExoString sString;
    CGameObject* pObject;
    OBJECT_ID oidObject;
    int nStrRef;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nResult = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject);
    if (nResult == CObjectStorage::RC_SUCCESS)
    {
        CFloatyManager().CreateFloatyTextFireAndForget(pObject, FLOATY_TYPE_ACQUIRE, nStrRef);
    }
    return 0;
}

// PC 0x0047F5A0
int CVirtualMachineCommands::ExecuteCommandDistanceConversions(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fMeters = 0.0f;
    float fDistance;

    if (!pVirtualMachine->StackPopFloat(&fDistance))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nCommandId)
    {
    case COMMAND_FEET_TO_METERS:
        fMeters = fDistance * 0.3048f;
        break;
    case COMMAND_YARDS_TO_METERS:
        fMeters = fDistance * 0.9144f;
        break;
    }
    if (!pVirtualMachine->StackPushFloat(fMeters))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0047F620
int CVirtualMachineCommands::ExecuteCommandDoDoorAction(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bOpen = TRUE;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    OBJECT_ID oidTarget;
    int nAction;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nAction))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CArtPlaceable* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget)->AsCArtPlaceable();
    if (pObject != NULL && pTarget != NULL && nAction == 0)
    {
        if (nCommandId == COMMAND_DO_DOOR_ACTION)
        {
            pObject->AddActionToFront(ACTION_OPENDOOR, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget, ACTION_PARAMETER_TYPE_INT, &bOpen);
        }
        else
        {
            pObject->AddActionToFront(ACTION_INTERACTOBJECT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        }
    }
    return 0;
}

// PC 0x0047F730
int CVirtualMachineCommands::ExecuteCommandDoAutoSavePlotPoint(int nCommandId, int nParameters)
{
    CExoString sPlotPointName;
    CExoString sImage;
    CExoLocString lsName;
    int nStrRef;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (nCommandId == COMMAND_DO_AUTO_SAVE_PLOT_POINT)
    {
        do
        {
            if (nParameters == 3)
            {
                if (!pVirtualMachine->StackPopString(&sPlotPointName))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (!pVirtualMachine->StackPopString(&sImage))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (!pVirtualMachine->StackPopInteger(&nStrRef))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                lsName.SetStringRef(nStrRef);
                break;
            }

            if (!pVirtualMachine->StackPopString(&sImage))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (nParameters > 2)
            {
                if (!pVirtualMachine->StackPopInteger(&nStrRef))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                lsName.SetStringRef(nStrRef);
                break;
            }
            lsName.SetString(sPlotPointName);
        } while (0);
        g_pAppBase->GetCampaign()->m_bAutoSavePlotPoint = TRUE;
        g_pAppBase->GetCampaign()->m_lsAutoSavePlotPointName = lsName;
        g_pAppBase->GetCampaign()->m_cAutoSaveImage = sImage;
    }
    else
    {
        g_pAppBase->GetCampaign()->m_bAutoSave = TRUE;
    }
    return 0;
}

// PC 0x0047F910
int CVirtualMachineCommands::ExecuteCommandEffectAbilityDecrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAbility;
    int nModifyBy;

    if (!pVirtualMachine->StackPopInteger(&nAbility))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = new CGameEffect();
    pEffect->m_nType = CEffectListHandler::EFFECT_ABILITY_DECREASE;
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nAbility);
    pEffect->SetInteger(1, nModifyBy);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(m_oidObjectRunScript);
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FA40
int CVirtualMachineCommands::ExecuteCommandEffectAbilityIncrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAbilityToIncrease;
    int nModifyBy;

    if (!pVirtualMachine->StackPopInteger(&nAbilityToIncrease))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = new CGameEffect();
    pEffect->m_nType = CEffectListHandler::EFFECT_ABILITY_INCREASE;
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nAbilityToIncrease);
    pEffect->SetInteger(1, nModifyBy);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(m_oidObjectRunScript);
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FB70
int CVirtualMachineCommands::ExecuteCommandEffectLinkEffects(int nCommandId, int nParameters)
{
    CGameEffect* pChildEffect;
    CGameEffect* pParentEffect;

    CGameEffect* pEffect = new CGameEffect();
    pEffect->m_nType = CEffectListHandler::EFFECT_LINK;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pChildEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pParentEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    pEffect->SetLinked(pChildEffect, pParentEffect);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetCreator(m_oidObjectRunScript);
    pEffect->UpdateLinked();
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FC80
int CVirtualMachineCommands::ExecuteCommandEffectModChi(int nCommandId, int nParameters)
{
    int nModifyBy = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_CHI, 0);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetCreator(m_oidObjectRunScript);
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FD30
int CVirtualMachineCommands::ExecuteCommandEffectModChiBase(int nCommandId, int nParameters)
{
    int nModifyBy = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_CHI_BASE, nModifyBy);
    pEffect->SetCreator(m_oidObjectRunScript);
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FDD0
int CVirtualMachineCommands::ExecuteCommandEffectModHealth(int nCommandId, int nParameters)
{
    int nModifyBy = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_HEALTH, 0);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FE60
int CVirtualMachineCommands::ExecuteCommandEffectModHealthBase(int nCommandId, int nParameters)
{
    int nModifyBy = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_HEALTH_BASE, nModifyBy);
    pEffect->SetCreator(m_oidObjectRunScript);
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FF00
int CVirtualMachineCommands::ExecuteCommandEffectModSecondSight(int nCommandId, int nParameters)
{
    int nModifyBy = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_FOCUS, 0);
    pEffect->SetCreator(m_oidObjectRunScript);
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nModifyBy);
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x0047FFB0
int CVirtualMachineCommands::ExecuteCommandEffectModSecondSightBase(int nCommandId, int nParameters)
{
    int nModifyBy = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nModifyBy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFY_FOCUS_BASE, nModifyBy);
    pEffect->SetCreator(m_oidObjectRunScript);
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x00480050
int CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedIncrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nPercentChange;

    if (nParameters != 1)
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nPercentChange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = new CGameEffect();
    pEffect->m_nType = CEffectListHandler::EFFECT_MOVEMENT_SPEED_INCREASE;
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nPercentChange);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(m_oidObjectRunScript);
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x00480170
int CVirtualMachineCommands::ExecuteCommandEffectMovementSpeedDecrease(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nPercentChange;

    if (nParameters != 1)
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nPercentChange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = new CGameEffect();
    pEffect->m_nType = CEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE;
    pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
    pEffect->SetInteger(0, nPercentChange);
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript) != NULL)
    {
        pEffect->SetCreator(m_oidObjectRunScript);
    }
    int nResult = 0;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x00480290
int CVirtualMachineCommands::ExecuteCommandEffectResurrection(int nCommandId, int nParameters)
{
    int nAddToCombatAreas = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nAddToCombatAreas))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_RESURRECTION, 0);
    pEffect->SetCreator(m_oidObjectRunScript);
    pEffect->SetInteger(0, nAddToCombatAreas);
    int nResult = 0;
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00480340
int CVirtualMachineCommands::ExecuteCommandEventConversation(int nCommandId, int nParameters)
{
    CScriptEvent cEvent;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    EXOASSERTMSG(FALSE, "Who are you and what you using EventConversation() for?  Tell DanM");
    EXOLOG("AMF: EXECUTING COMMAND FOR CONVERSATION\n");
    cEvent.m_nType = SCRIPTEVENT_TYPE_CONVERSATION;
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, &cEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00480410
int CVirtualMachineCommands::ExecuteCommandEventSpellCastAt(int nCommandId, int nParameters)
{
    BOOL bHarmful = TRUE;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nSpell;
    OBJECT_ID oidCaster;

    if (!pVirtualMachine->StackPopObject(&oidCaster))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2 && !pVirtualMachine->StackPopInteger(&bHarmful))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptEvent cEvent;
    cEvent.m_nType = SCRIPTEVENT_TYPE_SPELLCASTAT;
    cEvent.SetInteger(0, nSpell);
    cEvent.SetInteger(1, bHarmful);
    cEvent.SetObjectID(0, oidCaster);
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, &cEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00480530
int CVirtualMachineCommands::ExecuteCommandEventUserDefined(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nUserDefinedEventNumber;

    if (!pVirtualMachine->StackPopInteger(&nUserDefinedEventNumber))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptEvent cEvent;
    cEvent.m_nType = SCRIPTEVENT_TYPE_USERDEFINED;
    cEvent.SetInteger(0, nUserDefinedEventNumber);
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EVENT, &cEvent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00480600
int CVirtualMachineCommands::ExecuteCommandExecuteScript(int nCommandId, int nParameters)
{
    CExoString sScript;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        pVirtualMachine->RunScript(&sScript, oidTarget, TRUE);
    }
    else
    {
        pVirtualMachine->RunScript(&sScript, OBJECT_INVALID, FALSE);
    }
    return 0;
}

// PC 0x004806D0
int CVirtualMachineCommands::ExecuteCommandExploreArea(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->GetActiveArea()->SetAllFOWExplored();
    return 0;
}

// PC 0x004806F0
int CVirtualMachineCommands::ExecuteCommandExitPlaceableInput(int nCommandId, int nParameters)
{
    CArtPlaceable::RelinquishInput();
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00480700
int CVirtualMachineCommands::ExecuteCommandFadeObjectAlpha(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    float fAlpha;
    float fTime;

    if (!pVirtualMachine->StackPopObject(&oidObject) ||
        !pVirtualMachine->StackPopFloat(&fAlpha) ||
        !pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (!(0.0f <= fAlpha && fAlpha <= 1.0f))
        {
            float fClamped;
            if (fAlpha < 0.0f)
            {
                fClamped = 0.0f;
            }
            else if (fAlpha > 1.0f)
            {
                fClamped = 1.0f;
            }
            else
            {
                fClamped = fAlpha;
            }
            char szBuffer[256];
            sprintf(szBuffer, "Script %s is trying to fade alpha on creature %s to invalid value %f.  Clamping value to %f.",
                    pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName.CStr(), pObject->GetTag().CStr(), fAlpha, fClamped);
            fAlpha = fClamped;
            EXOWARNING(FALSE, szBuffer);
        }
        if (pObject->AsCArtPlaceable() != NULL)
        {
            if (pObject->AsCArtPlaceable()->GetAnimBase() != NULL)
            {
                pObject->AsCArtPlaceable()->GetAnimBase()->FadeAlpha(fAlpha, fTime);
            }
        }
        else if (pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetAnimBase() != NULL)
        {
            pObject->AsCCreature()->m_bScriptFade = TRUE;
            pObject->AsCCreature()->GetAnimBase()->FadeAlpha(fAlpha, fTime);
            pObject->AsCCreature()->SetDestAlpha(fAlpha);
        }
    }
    if (!pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00480950
int CVirtualMachineCommands::ExecuteCommandFadeScreen(int nCommandId, int nParameters)
{
    Vector vFadeColor;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bFadeIn;
    float fFadeDelay;
    float fFadeLength;

    if (!pVirtualMachine->StackPopInteger(&bFadeIn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fFadeDelay))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fFadeLength))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopVector(&vFadeColor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager() != NULL)
    {
        g_pAppBase->GetGuiManager()->SetFade(bFadeIn, fFadeDelay, fFadeLength, vFadeColor);
        return 0;
    }
    return -1;
}

// PC 0x00480A20
int CVirtualMachineCommands::ExecuteCommandFailQuest(int nCommandId, int nParameters)
{
    CExoString sQuest;
    CResRef cQuest;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuest;
    if (g_pAppBase->GetCampaign() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CQuest* pQuest = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetQuestByResRef(cQuest);
        if (pQuest != NULL)
        {
            pQuest->FailQuest();
        }
    }
    return 0;
}

// PC 0x00480B10
int CVirtualMachineCommands::ExecuteCommandFindSubString(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sSubString;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sSubString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(sString.Find(sSubString)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00480C30
int CVirtualMachineCommands::ExecuteCommandFinishCrustEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nEffectID;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nEffectID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCrustEffect::Finish(oidCreature, nEffectID);
    return 0;
}

// PC 0x00480C90
int CVirtualMachineCommands::ExecuteCommandFloatToInt(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fFloat;

    if (!pVirtualMachine->StackPopFloat(&fFloat))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nResult = (int)fFloat;
    if (!pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00480D00
int CVirtualMachineCommands::ExecuteCommandFloatToString(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fFloat;
    int nWidth;
    int nDecimals;

    if (!pVirtualMachine->StackPopFloat(&fFloat))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nWidth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nWidth >= 18)
    {
        nWidth = 18;
    }
    else if (nWidth < 0)
    {
        nWidth = 0;
    }
    if (!pVirtualMachine->StackPopInteger(&nDecimals))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nDecimals >= 10)
    {
        nDecimals = 9;
    }
    else if (nDecimals < 0)
    {
        nDecimals = 0;
    }
    CExoString sFormat;
    if (nWidth >= 10)
    {
        sFormat.Format("%%%2d.%02df", nWidth, nDecimals);
    }
    else
    {
        sFormat.Format("%%%1d.%02df", nWidth, nDecimals);
    }
    CExoString sResult;
    sResult.Format(sFormat.CStr(), fFloat);
    if (!pVirtualMachine->StackPushString(sResult.CStr()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00480EB0
int CVirtualMachineCommands::ExecuteCommandGet2DAEntry(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int n2DA = 0;
    int nRow = 0;
    int nColumn = 0;
    if (!pVirtualMachine->StackPopInteger(&n2DA) ||
        !pVirtualMachine->StackPopInteger(&nRow) ||
        !pVirtualMachine->StackPopInteger(&nColumn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nResult = 0;
    C2DA* pScriptList = g_pRules->Get2DArrays()->Get2DA(TWODA_SCRIPTLIST);
    if (pScriptList != NULL)
    {
        int nTable = 0;
        pScriptList->GetINTEntry(n2DA, "2DA", &nTable);
        C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(nTable);
        if (nCommandId == COMMAND_GET_2DA_ENTRY_STRING)
        {
            CExoString sEntry;
            if (p2DA != NULL)
            {
                p2DA->GetCExoStringEntry(nRow, nColumn, &sEntry);
            }
            if (!pVirtualMachine->StackPushString(sEntry))
            {
                nResult = VM_ERROR_STACK_OVERFLOW;
            }
        }
        else if (nCommandId == COMMAND_GET_2DA_ENTRY_FLOAT)
        {
            float fEntry = 0.0f;
            if (p2DA != NULL)
            {
                p2DA->GetFLOATEntry(nRow, nColumn, &fEntry);
            }
            if (!pVirtualMachine->StackPushFloat(fEntry))
            {
                nResult = VM_ERROR_STACK_OVERFLOW;
            }
        }
        else if (nCommandId == COMMAND_GET_2DA_ENTRY_INT)
        {
            int nEntry = 0;
            if (p2DA != NULL)
            {
                p2DA->GetINTEntry(nRow, nColumn, &nEntry);
            }
            if (!pVirtualMachine->StackPushInteger(nEntry))
            {
                nResult = VM_ERROR_STACK_OVERFLOW;
            }
        }
    }
    else
    {
        EXOWARNING(FALSE, "Missing scriptlist.2da");
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    return nResult;
}

// PC 0x00481110
int CVirtualMachineCommands::ExecuteCommandGet2DASize(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult = 0;
    int n2DA = 0;

    if (!pVirtualMachine->StackPopInteger(&n2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    C2DA* pScriptList = g_pRules->Get2DArrays()->Get2DA(TWODA_SCRIPTLIST);
    if (pScriptList != NULL)
    {
        int nTable = 0;
        pScriptList->GetINTEntry(n2DA, "2DA", &nTable);
        C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(nTable);
        int nSize = 0;
        if (p2DA != NULL)
        {
            if (nCommandId == COMMAND_GET_2DA_NUM_ROWS)
            {
                nSize = p2DA->GetNumRows();
            }
            else if (nCommandId == COMMAND_GET_2DA_NUM_COLUMN)
            {
                nSize = p2DA->GetNumColumns();
            }
        }
        if (!pVirtualMachine->StackPushInteger(nSize))
        {
            nResult = VM_ERROR_STACK_OVERFLOW;
        }
    }
    return nResult;
}

// PC 0x00481230
int CVirtualMachineCommands::ExecuteCommandGet2DAEntryByString(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int n2DA = 0;
    int nRow = 0;
    CExoString sColumn;

    if (pVirtualMachine->StackPopInteger(&n2DA) &&
        pVirtualMachine->StackPopInteger(&nRow) &&
        pVirtualMachine->StackPopString(&sColumn))
    {
        int nResult = 0;
        C2DA* pScriptList = g_pRules->Get2DArrays()->Get2DA(TWODA_SCRIPTLIST);
        if (pScriptList != NULL)
        {
            int nTable = 0;
            pScriptList->GetINTEntry(n2DA, "2DA", &nTable);
            C2DA* p2DA = g_pRules->Get2DArrays()->Get2DA(nTable);
            if (nCommandId == COMMAND_GET_2DA_ENTRY_STRING_BY_STRING)
            {
                CExoString sEntry;
                if (p2DA != NULL)
                {
                    p2DA->GetCExoStringEntry(nRow, sColumn, &sEntry);
                }
                if (!pVirtualMachine->StackPushString(sEntry))
                {
                    nResult = VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (nCommandId == COMMAND_GET_2DA_ENTRY_FLOAT_BY_STRING)
            {
                float fEntry = 0.0f;
                if (p2DA != NULL)
                {
                    p2DA->GetFLOATEntry(nRow, sColumn, &fEntry);
                }
                if (!pVirtualMachine->StackPushFloat(fEntry))
                {
                    nResult = VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (nCommandId == COMMAND_GET_2DA_ENTRY_INT_BY_STRING)
            {
                int nEntry = 0;
                if (p2DA != NULL)
                {
                    p2DA->GetINTEntry(nRow, sColumn, &nEntry);
                }
                if (!pVirtualMachine->StackPushInteger(nEntry))
                {
                    nResult = VM_ERROR_STACK_OVERFLOW;
                }
            }
        }
        return nResult;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x00481430
int CVirtualMachineCommands::ExecuteCommandGetE3Num(int nCommandId, int nParameters)
{
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(E3))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481460
int CVirtualMachineCommands::ExecuteCommandGetAbilityScore(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAbilityScore = 0;
    OBJECT_ID oidCreature;
    int nAbilityType;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nAbilityType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
    {
        if (nAbilityType == ABILITY_BODY)
        {
            nAbilityScore = pObject->AsCPlayerCreature()->GetBody();
        }
        else if (nAbilityType == ABILITY_MIND)
        {
            nAbilityScore = pObject->AsCPlayerCreature()->GetMind();
        }
        else if (nAbilityType == ABILITY_SPIRIT)
        {
            nAbilityScore = pObject->AsCPlayerCreature()->GetSpirit();
        }
    }
    if (!pVirtualMachine->StackPushInteger(nAbilityScore))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481530
int CVirtualMachineCommands::ExecuteCommandGetAggressivenessValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAggressiveness = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nAggressiveness = pObject->AsCCreature()->m_nAggressiveness;
    }
    if (!pVirtualMachine->StackPushInteger(nAggressiveness))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004815C0
int CVirtualMachineCommands::ExecuteCommandGetAILevel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAILevel = -1;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        nAILevel = pObject->GetAILevel();
    }
    if (!pVirtualMachine->StackPushInteger(nAILevel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481650
int CVirtualMachineCommands::ExecuteCommandGetAppearance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAppearance = -1;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            nAppearance = pObject->AsCCreature()->GetAppearanceType();
        }
        else if (pObject->AsCArtPlaceable() != NULL)
        {
            nAppearance = ((CResArtPlaceable*)pObject->AsCArtPlaceable()->m_pStaticCResObject)->m_nAppearance;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nAppearance))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481700
int CVirtualMachineCommands::ExecuteCommandGetAreaState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sAreaTag;

    if (!pVirtualMachine->StackPopString(&sAreaTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(g_pAppBase->GetCampaign()->GetAreaStateByTag(sAreaTag)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004817E0
int CVirtualMachineCommands::ExecuteCommandGetArea(int nCommandId, int nParameters)
{
    CExoString sTag;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidArea = OBJECT_INVALID;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL)
    {
        if (pObject->GetIsObjectValid() == TRUE)
        {
            CArea* pArea = pObject->GetArea();
            if (pArea != NULL)
            {
                oidArea = pArea->GetId().GetId();
            }
        }
        else if (pObject->AsCArea() != NULL)
        {
            oidArea = pObject->GetId().GetId();
        }
    }
    if (!pVirtualMachine->StackPushObject(oidArea))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481910
int CVirtualMachineCommands::ExecuteCommandGetArtPlaceableTransparent(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bTransparent = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        bTransparent = pObject->AsCArtPlaceable()->m_bTransparent;
    }
    if (!pVirtualMachine->StackPushInteger(bTransparent))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004819A0
int CVirtualMachineCommands::ExecuteCommandGetAttackPattern(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAttackPattern = -1;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        nAttackPattern = pCreature->GetCombatAI()->m_nAttackPattern;
    }
    if (!pVirtualMachine->StackPushInteger(nAttackPattern))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481A20
int CVirtualMachineCommands::ExecuteCommandGetAutoBalance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAutoBalance = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidObject);
    if (pCreature != NULL)
    {
        nAutoBalance = pCreature->GetAutoBalance();
    }
    if (!pVirtualMachine->StackPushInteger(nAutoBalance))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481AA0
int CVirtualMachineCommands::ExecuteCommandGetAvoidCombatState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bAvoid = FALSE;
    OBJECT_ID oidCreature;
    int nState;

    if (pVirtualMachine->StackPopObject(&oidCreature) && pVirtualMachine->StackPopInteger(&nState))
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL)
        {
            CCombatAI* pCombatAI = pCreature->GetCombatAI();
            bAvoid = pCombatAI->GetAvoidCombatState(nState);
        }
        if (!pVirtualMachine->StackPushInteger(bAvoid))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x00481B30
int CVirtualMachineCommands::ExecuteCommandGetBlockingDoor(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidDoor = OBJECT_INVALID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        oidDoor = pObject->AsCCreature()->m_oidBlockingDoor;
    }
    if (!pVirtualMachine->StackPushObject(oidDoor))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481BA0
int CVirtualMachineCommands::ExecuteCommandGetBuildNumber(int nCommandId, int nParameters)
{
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(g_pAppBase->m_nBuildNumber))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481BC0
int CVirtualMachineCommands::ExecuteCommandGetBuildType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nBuildType = 0;
    if (Preorder)
    {
        nBuildType = BUILDTYPE_PREORDER;
    }
    else if (CoverMount)
    {
        nBuildType = BUILDTYPE_COVERMOUNT;
    }
    else if (Kiosk)
    {
        nBuildType = BUILDTYPE_KIOSK;
    }
    else if (E3)
    {
        nBuildType = 1;
    }
    if (!pVirtualMachine->StackPushInteger(nBuildType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481C50
int CVirtualMachineCommands::ExecuteCommandGetCameraTag(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sTag("");

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        if (nCommandId == COMMAND_GET_CAMERA_TAG_ENTRY)
        {
            sTag = pObject->GetCameraTagEntry();
        }
        else if (nCommandId == COMMAND_GET_CAMERA_TAG_REPLIES)
        {
            sTag = pObject->GetCameraTagReplies();
        }
    }
    if (!pVirtualMachine->StackPushString(sTag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481D50
int CVirtualMachineCommands::ExecuteCommandGetCharm(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nCharm = 0;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nCharm = pObject->AsCCreature()->GetCharm();
    }
    if (!pVirtualMachine->StackPushInteger(nCharm))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481DE0
int CVirtualMachineCommands::ExecuteCommandGetChapter(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushInteger(g_pAppBase->GetCampaign()->GetChapter()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481E10
int CVirtualMachineCommands::ExecuteCommandSetCharm(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    int nValue;

    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetCharm(nValue);
    }
    return 0;
}

// PC 0x00481EA0
int CVirtualMachineCommands::ExecuteCommandSetChapter(int nCommandId, int nParameters)
{
    int nChapter;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nChapter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->m_nChapter = nChapter;
    return 0;
}

// PC 0x00481EE0
int CVirtualMachineCommands::ExecuteCommandGetIntimidate(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nIntimidate = 0;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nIntimidate = pObject->AsCCreature()->GetIntimidate();
    }
    if (!pVirtualMachine->StackPushInteger(nIntimidate))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00481F70
int CVirtualMachineCommands::ExecuteCommandSetInitialCombatCameraAngle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fCameraAngle = -45.0f;
    BOOL bSet = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fCameraAngle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCTrigger() != NULL)
    {
        CTrigger* pTrigger = pObject->AsCTrigger();
        pTrigger->GetCombatAreaInfo()->m_fInitialCameraAngle = fCameraAngle;
        bSet = TRUE;
    }
    if (!pVirtualMachine->StackPushInteger(bSet))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482020
int CVirtualMachineCommands::ExecuteCommandSetIntimidate(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    int nValue;

    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetIntimidate(nValue);
    }
    return 0;
}

// PC 0x004820B0
int CVirtualMachineCommands::ExecuteCommandGetIntuition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nIntuition = 0;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nIntuition = pObject->AsCCreature()->GetIntuition();
    }
    if (!pVirtualMachine->StackPushInteger(nIntuition))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482140
int CVirtualMachineCommands::ExecuteCommandSetIntuition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    int nValue;

    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopInteger(&nValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetIntuition(nValue);
    }
    return 0;
}

// PC 0x004821D0
int CVirtualMachineCommands::ExecuteCommandGetClassInformation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult = -1;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
    {
        if (nCommandId == COMMAND_GET_CLASS)
        {
            nResult = pObject->AsCPlayerCreature()->m_nClass;
        }
        else if (nCommandId == COMMAND_GET_LEVEL)
        {
            nResult = pObject->AsCPlayerCreature()->GetLevel();
        }
    }
    if (!pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482280
int CVirtualMachineCommands::ExecuteCommandGetSetCreatureEmotionalState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nState = -1;
    int nEmotion = 0;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_SET_CREATURE_EMOTIONAL_STATE && !pVirtualMachine->StackPopInteger(&nEmotion))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        if (nCommandId == COMMAND_GET_CREATURE_EMOTIONAL_STATE)
        {
            CCreature* pCreature = pObject->AsCCreature();
            nState = pCreature->m_eEmotion;
        }
        else if (nCommandId == COMMAND_SET_CREATURE_EMOTIONAL_STATE)
        {
            pObject->AsCCreature()->SetEmotion((ECreatureEmotions)nEmotion, TRUE);
            return 0;
        }
    }
    if (nCommandId == COMMAND_GET_CREATURE_EMOTIONAL_STATE && !pVirtualMachine->StackPushInteger(nState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482380
int CVirtualMachineCommands::ExecuteCommandSetDialogShotConstraint(int nCommandId, int nParameters)
{
    int nConstraint;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nConstraint))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->m_nDialogShotConstraint = nConstraint;
    return 0;
}

// PC 0x004823C0
int CVirtualMachineCommands::ExecuteCommandGetCombatCounter(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
    int nCounter;

    if (pManager->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        nCounter = g_pAppBase->GetGuiManager()->GetCombatHealth()->m_nCombatCounter;
    }
    else
    {
        nCounter = -1;
    }
    if (!pVirtualMachine->StackPushInteger(nCounter))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482420
int CVirtualMachineCommands::ExecuteCommandGetCombatProbabilities(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fProbability = 0.0f;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        switch (nCommandId)
        {
        case COMMAND_GET_COMBAT_PROB_ATTACK:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_ATTACK);
            break;
        case COMMAND_GET_COMBAT_PROB_BLOCK:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_BLOCK);
            break;
        case COMMAND_GET_COMBAT_PROB_HEAL:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_HEAL);
            break;
        case COMMAND_GET_COMBAT_PROB_MOVE:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_MOVE);
            break;
        case COMMAND_GET_COMBAT_PROB_SWITCH_STYLE:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_SWITCH);
            break;
        case COMMAND_GET_COMBAT_PROB_IDLE:
            fProbability = pObject->AsCCreature()->GetCombatProbabilities(COMBAT_PROBABILITY_IDLE);
            break;
        }
    }
    if (!pVirtualMachine->StackPushFloat(fProbability))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049D3B0
int CVirtualMachineCommands::ExecuteCommandGetCombatStyleLevel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nLevel = 0;
    OBJECT_ID oidCreature;
    int nStyleId;
    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nStyleId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        int nStyleIndex = pObject->AsCCreature()->GetStyleIndex(nStyleId);
        if (nStyleIndex != -1)
        {
            CCreature* pCreature = pObject->AsCCreature();
        nLevel = pCreature->GetStyleList()[nStyleIndex]->m_nLevel;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nLevel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482510
int CVirtualMachineCommands::ExecuteCommandGetCombatTeam(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nCombatTeam = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nCombatTeam = pObject->AsCCreature()->GetCombatTeam();
    }
    if (!pVirtualMachine->StackPushInteger(nCombatTeam))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandGetForceDistortion(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x004825A0
int CVirtualMachineCommands::ExecuteCommandGetCombatTemplate(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nCombatTemplate = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nCombatTemplate = pObject->AsCCreature()->GetCombatTemplate();
    }
    if (!pVirtualMachine->StackPushInteger(nCombatTemplate))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482630
int CVirtualMachineCommands::ExecuteCommandGetCombatTimerCurrent(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
    int nSeconds;

    if (pManager->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        CPanelCombatHealth* pPanel = g_pAppBase->GetGuiManager()->GetCombatHealth();
        nSeconds = pPanel->m_nTimerMinutes * CWorldTimer::SECONDS_IN_MINUTE + (int)pPanel->m_fTimerSeconds;
    }
    else
    {
        nSeconds = -1;
    }
    if (!pVirtualMachine->StackPushInteger(nSeconds))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004826C0
int CVirtualMachineCommands::ExecuteCommandGetCombatTimerOn(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
    BOOL bOn;

    if (pManager->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        bOn = g_pAppBase->GetGuiManager()->GetCombatHealth()->m_nTimerState != COMBAT_TIMER_OFF;
    }
    else
    {
        bOn = FALSE;
    }
    if (!pVirtualMachine->StackPushInteger(bOn))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482720
int CVirtualMachineCommands::ExecuteCommandGetCommandable(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget = m_oidObjectRunScript;
    BOOL bCommandable = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS)
    {
        bCommandable = pObject->GetAIActive();
    }
    if (!pVirtualMachine->StackPushInteger(bCommandable))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004827C0
int CVirtualMachineCommands::ExecuteCommandGetConversationNumber(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nNumber = 0;
    OBJECT_ID oidOwner;

    if (!pVirtualMachine->StackPopObject(&oidOwner))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    oidOwner = m_oidObjectRunScript;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        CConversation* pConversation = pObject->GetCGameObject_AI()->m_pConversation;
        if (pConversation != NULL)
        {
            nNumber = pConversation->m_nConversationNumber;
        }
        else
        {
            nNumber = 0;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nNumber))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482860
int CVirtualMachineCommands::ExecuteCommandGetPlayerConversationOwner(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushObject(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetConversationOwner()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004828B0
int CVirtualMachineCommands::ExecuteCommandGetConversationOwnerForCamera(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidOwner = OBJECT_INVALID;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        if (pObject->GetCGameObject_AI() != NULL)
        {
            CGameObject_AI* pAI = pObject->GetCGameObject_AI();
            if (pAI->m_pConversation != NULL)
            {
                oidOwner = pAI->m_pConversation->m_oidOwnerForCamera;
            }
            else
            {
                oidOwner = pAI->m_oidOwnerForCamera;
            }
            if (oidOwner == OBJECT_INVALID)
            {
                oidOwner = m_oidObjectRunScript;
            }
        }
        else
        {
            oidOwner = m_oidObjectRunScript;
        }
    }
    if (!pVirtualMachine->StackPushObject(oidOwner))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482930
int CVirtualMachineCommands::ExecuteCommandGetConversationResref(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sResRef;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (oidObject == OBJECT_INVALID)
    {
        oidObject = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_AI()->m_oidConversationOwner;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        sResRef = pObject->GetCGameObject_AI()->GetCurrentConversationResRef().GetResRefStr();
    }
    if (!pVirtualMachine->StackPushString(sResRef))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482A70
int CVirtualMachineCommands::ExecuteCommandGetCreatureRank(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nRank = 0;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nRank = pObject->AsCCreature()->GetRank();
    }
    if (!pVirtualMachine->StackPushInteger(nRank))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482B00
int CVirtualMachineCommands::ExecuteCommandGetCreatureSize(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fHeight = 0.0f;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        fHeight = pObject->AsCCreature()->GetAppearance()->GetHeight();
    }
    if (!pVirtualMachine->StackPushFloat(fHeight))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482BA0
int CVirtualMachineCommands::ExecuteCommandGetCurrentAction(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAction = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        CExoLinkedList* pActions = &pObject->GetCGameObject_AI()->m_lActionQueue;
        if (pActions != NULL)
        {
            CAIActionNode* pAction = (CAIActionNode*)pActions->GetHead();
            CExoLinkedListNode* pPosition = pActions->GetHeadPos();
            if (pAction != NULL)
            {
                unsigned short nGroupId = pAction->m_nGroupActionId;
                while (pAction != NULL && pAction->m_nGroupActionId == nGroupId)
                {
                    nAction = pAction->m_nActionId;
                    pAction = (CAIActionNode*)pActions->GetNext(pPosition);
                }
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(nAction))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482C60
int CVirtualMachineCommands::ExecuteCommandGetCurrentStyle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStyle = 0;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nStyle = pObject->AsCCreature()->GetCurrentStyle();
    }
    if (!pVirtualMachine->StackPushInteger(nStyle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482CF0
int CVirtualMachineCommands::ExecuteCommandGetCurrentCombatArea(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nIndex = 0;
    BOOL bActiveOnly = TRUE;
    OBJECT_ID oidCombatArea = OBJECT_INVALID;

    if (!pVirtualMachine->StackPopObject(&oidCreature) ||
        !pVirtualMachine->StackPopInteger(&nIndex) ||
        !pVirtualMachine->StackPopInteger(&bActiveOnly))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        CTriggerList* pTriggerList = pCreature->GetTriggerList();
        CTrigger* pCombatArea = pTriggerList->GetCombatArea(nIndex, bActiveOnly);
        if (pCombatArea != NULL)
        {
            oidCombatArea = pCombatArea->GetId().GetId();
        }
    }
    if (!pVirtualMachine->StackPushObject(oidCombatArea))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482DB0
int CVirtualMachineCommands::ExecuteCommandGetCutsceneFromScriptCommand(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bCutscene = g_pAppBase->GetCampaign()->m_nScriptCutscenes > 0;
    if (!pVirtualMachine->StackPushInteger(bCutscene))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482DF0
int CVirtualMachineCommands::ExecuteCommandGetDamageDealtByType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAmount = 0;
    int nDamageType;

    if (!pVirtualMachine->StackPopInteger(&nDamageType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && nDamageType >= 0 && nDamageType < GAMEOBJECT_NUM_DAMAGE_TYPES)
    {
        unsigned long nObjectType = pObject->GetId().GetObjectType();
        if (nObjectType == OBJECT_TYPE_CREATURE || nObjectType == OBJECT_TYPE_PLACEABLE)
        {
            nAmount = pObject->GetLastDamageAmountByType(nDamageType);
        }
    }
    if (!pVirtualMachine->StackPushInteger(nAmount))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482E90
int CVirtualMachineCommands::ExecuteCommandGetDistanceBetween(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fDistance = 0.0f;
    OBJECT_ID oidObjectA;
    OBJECT_ID oidObjectB;

    if (!pVirtualMachine->StackPopObject(&oidObjectA) || !pVirtualMachine->StackPopObject(&oidObjectB))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObjectA;
    CGameObject* pObjectB;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObjectA, &pObjectA) == CObjectStorage::RC_SUCCESS &&
        g_pAppBase->GetCampaign()->GetGameObject(oidObjectB, &pObjectB) == CObjectStorage::RC_SUCCESS)
    {
        if (pObjectA->GetPositional() && pObjectB->GetPositional())
        {
            fDistance = magnitude(pObjectA->GetPosition() - pObjectB->GetPosition());
        }
        else
        {
            fDistance = 0.0f;
        }
    }
    if (!pVirtualMachine->StackPushFloat(fDistance))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00482FA0
int CVirtualMachineCommands::ExecuteCommandGetDistanceBetweenLocations(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pLocationA;
    CScriptLocation* pLocationB;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocationA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocationB))
    {
        delete pLocationA;
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fDistance = magnitude(pLocationA->m_vPosition - pLocationB->m_vPosition);
    delete pLocationA;
    delete pLocationB;
    if (!pVirtualMachine->StackPushFloat(fDistance))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483090
int CVirtualMachineCommands::ExecuteCommandGetDistanceToObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fDistance = -1.0f;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pSource;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pSource) == CObjectStorage::RC_SUCCESS && pSource->GetPositional())
        {
            Vector vCallerPosition = pSource->GetPosition();
            CArea* pCallerArea = pSource->GetArea();
            CGameObject* pTarget;
            if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pTarget) == CObjectStorage::RC_SUCCESS && pTarget != NULL && pTarget->GetPositional())
            {
                Vector vTargetPosition = pTarget->GetPosition();
                if (pTarget->GetArea() == pCallerArea)
                {
                    fDistance = magnitude(vTargetPosition - vCallerPosition);
                }
            }
        }
    }
    if (!pVirtualMachine->StackPushFloat(fDistance))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049D470
int CVirtualMachineCommands::ExecuteCommandGetEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    BOOL bFound = FALSE;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pObject) == CObjectStorage::RC_SUCCESS &&
        pObject != NULL && pObject->GetEffects())
    {
        BOOL bAppliedEffect = TRUE;
        if (pObject != NULL)
        {
            bFound = TRUE;
            unsigned short nEffect;
            if (nCommandId == COMMAND_GET_FIRST_EFFECT)
            {
                pObject->GetCGameObject_Effects()->m_nEffectListPosition = 0;
                nEffect = 0;
            }
            else
            {
                nEffect = pObject->GetCGameObject_Effects()->m_nEffectListPosition;
            }
            CExoArrayList<CGameEffect*>* plEffects = pObject->GetCGameObject_Effects()->GetEffectList();
            while (nEffect < plEffects->GetSize())
            {
                if ((*plEffects)[nEffect]->m_bExpose && (*plEffects)[nEffect]->GetType() != CEffectListHandler::EFFECT_EFFECT_ICON)
                {
                    if ((*plEffects)[nEffect]->GetDurationType() == CGameEffect::DURATION_TYPE_PERMANENT ||
                        (*plEffects)[nEffect]->IsTemporaryDuration())
                    {
                        break;
                    }
                }
                nEffect++;
            }
            CGameEffect* pEffect;
            if (nEffect >= plEffects->GetSize())
            {
                pObject->GetCGameObject_Effects()->m_nEffectListPosition = 0;
                pEffect = new CGameEffect();
                pEffect->m_nType = CEffectListHandler::EFFECT_INVALIDEFFECT;
                bAppliedEffect = FALSE;
            }
            else
            {
                pEffect = (*plEffects)[nEffect];
                pObject->GetCGameObject_Effects()->m_nEffectListPosition = nEffect + 1;
            }
            int nResult = 0;
            if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
            {
                nResult = VM_ERROR_STACK_OVERFLOW;
            }
            if (!bAppliedEffect)
            {
                delete pEffect;
            }
            if (nResult)
            {
                return nResult;
            }
        }
    }
    if (!bFound)
    {
        CGameEffect cEffect;
        cEffect.m_nType = CEffectListHandler::EFFECT_INVALIDEFFECT;
        if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, &cEffect))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    return 0;
}

// PC 0x004831F0
int CVirtualMachineCommands::ExecuteCommandGetEffectCreator(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreator = OBJECT_INVALID;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEffect != NULL)
    {
        oidCreator = pEffect->GetCreator().GetId();
    }
    delete pEffect;
    if (!pVirtualMachine->StackPushObject(oidCreator))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483260
int CVirtualMachineCommands::ExecuteCommandGetEffectDurationType(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(pEffect->GetDurationType()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}

// PC 0x004832D0
int CVirtualMachineCommands::ExecuteCommandGetEffectSpellId(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(pEffect->GetSpellId()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}

// PC 0x00483340
int CVirtualMachineCommands::ExecuteCommandGetEffectSubType(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(pEffect->GetSubType()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}

// PC 0x004833B0
int CVirtualMachineCommands::ExecuteCommandGetEffectType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CGameEffect* pEffect = NULL;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(pEffect->GetType()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}

// PC 0x00483420
int CVirtualMachineCommands::ExecuteCommandGetEmotions(int nCommandId, int nParameters)
{
    OBJECT_ID oidSource = OBJECT_INVALID;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    CGameObject* pObject;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1 && !pVirtualMachine->StackPopObject(&oidSource))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nTargetFaction;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS && pObject->GetCGameObject_AI() != NULL)
    {
        nTargetFaction = pObject->GetCGameObject_AI()->GetFaction();
    }
    else
    {
        nTargetFaction = 0;
    }
    int nSourceFaction;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidSource, &pObject) == CObjectStorage::RC_SUCCESS && pObject->GetCGameObject_AI() != NULL)
    {
        nSourceFaction = pObject->GetCGameObject_AI()->GetFaction();
    }
    else
    {
        nSourceFaction = nTargetFaction;
    }
    if (!pVirtualMachine->StackPushInteger(g_pRules->m_cFactions.GetReputation(nSourceFaction, nTargetFaction)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483530
int CVirtualMachineCommands::ExecuteCommandGetEnteringObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidEntering = OBJECT_INVALID;

    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL)
        {
            switch (pObject->GetId().GetObjectType())
            {
                case OBJECT_TYPE_TRIGGER:
                {
                    CTrigger* pTrigger = pObject->AsCTrigger();
                    if (pTrigger != NULL)
                    {
                        oidEntering = pTrigger->GetLastEntered().GetId();
                    }
                    break;
                }
                case OBJECT_TYPE_PLACEABLE:
                {
                    CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
                    if (pPlaceable != NULL)
                    {
                        oidEntering = pPlaceable->GetLastUsedBy().GetId();
                    }
                    break;
                }
            }
        }
    }
    if (!pVirtualMachine->StackPushObject(oidEntering))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004835E0
int CVirtualMachineCommands::ExecuteCommandGetExitingObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidExiting = OBJECT_INVALID;

    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetId().GetObjectType() == OBJECT_TYPE_TRIGGER)
        {
            CTrigger* pTrigger = pObject->AsCTrigger();
            if (pTrigger != NULL)
            {
                oidExiting = pTrigger->GetLastExited().GetId();
            }
        }
    }
    if (!pVirtualMachine->StackPushObject(oidExiting))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483670
int CVirtualMachineCommands::ExecuteCommandGetFacing(int nCommandId, int nParameters)
{
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fFacing = -1.0f;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL && pObject->GetPositional())
    {
        vOrientation = pObject->GetOrientation();
        vOrientation.m_fZ = 0.0f;
        normalize(vOrientation);
        fFacing = (float)atan2(vOrientation.m_fY, vOrientation.m_fX) * RAD_TO_DEG;
        if (fFacing < 0.0f)
        {
            fFacing += 360.0f;
        }
    }
    if (!pVirtualMachine->StackPushFloat(fFacing))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483780
int CVirtualMachineCommands::ExecuteCommandGetFaction(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    int nFaction;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pObject) == CObjectStorage::RC_SUCCESS && pObject->GetCGameObject_AI() != NULL)
    {
        nFaction = pObject->GetCGameObject_AI()->GetFaction();
    }
    else
    {
        nFaction = 0;
    }
    if (nCommandId == COMMAND_GET_STANDARD_FACTION && (nFaction < 0 || nFaction > STANDARD_FACTION_LAST))
    {
        nFaction = -1;
    }
    if (!pVirtualMachine->StackPushInteger(nFaction))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483830
int CVirtualMachineCommands::ExecuteCommandGetFavoredMove(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nFavoredMove = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nFavoredMove = pObject->AsCCreature()->m_nFavoredMove;
    }
    if (!pVirtualMachine->StackPushInteger(nFavoredMove))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004838C0
int CVirtualMachineCommands::ExecuteCommandGetFileExists(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sResRef;
    int nResType;

    if (!pVirtualMachine->StackPopString(&sResRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nResType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(g_pExoResMan->Exists(sResRef, (unsigned short)nResType, (unsigned long*)NULL)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004839B0
int CVirtualMachineCommands::ExecuteCommandGetIsDead(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bDead = TRUE;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            bDead = pCreature->GetStatus(STATUS_STUNNED) || pCreature->GetStatus(STATUS_KNOCKED_DOWN);
        }
        else
        {
            bDead = pObject->GetDead();
        }
    }
    if (!pVirtualMachine->StackPushInteger(bDead))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483A70
int CVirtualMachineCommands::ExecuteCommandGetIsDoorActionPossible(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    int nDoorAction;
    BOOL bPossible;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nDoorAction))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pTarget != NULL && pTarget->AsCArtPlaceable() != NULL)
    {
        CArtPlaceable* pPlaceable = pTarget->AsCArtPlaceable();
        switch (nDoorAction)
        {
            case DOOR_ACTION_OPEN:
                if (pPlaceable->m_bLocked)
                {
                    if (pObject->GetInventory() && pObject->GetCGameObject_Inventory()->FindItem(pPlaceable->GetKeyItemId(), NULL))
                    {
                        bPossible = pPlaceable->CanUse(nDoorAction);
                    }
                    else
                    {
                        bPossible = FALSE;
                    }
                }
                else
                {
                    bPossible = pPlaceable->CanUse(DOOR_ACTION_OPEN);
                }
                break;
            case DOOR_ACTION_BASH:
                if (pPlaceable->GetPlotFlag())
                {
                    bPossible = FALSE;
                }
                else
                {
                    bPossible = pPlaceable->CanUse(DOOR_ACTION_BASH);
                }
                break;
            default:
                bPossible = pPlaceable->CanUse(nDoorAction);
                break;
        }
    }
    else
    {
        bPossible = FALSE;
    }
    if (!pVirtualMachine->StackPushInteger(bPossible))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandGetNoise(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x00483BB0
int CVirtualMachineCommands::ExecuteCommandGetIsInCombat(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushInteger(g_pAppBase->IsPlayerInCombatState() != FALSE))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483BE0
int CVirtualMachineCommands::ExecuteCommandGetIsInConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bInConversation = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        OBJECT_ID oidOwner = pObject->GetConversationOwner();
        if (oidOwner == oidObject)
        {
            bInConversation = TRUE;
        }
        else
        {
            CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
            if (pOwner != NULL && pOwner->GetConversationOwner() == oidOwner)
            {
                bInConversation = TRUE;
            }
        }
    }
    return pVirtualMachine->StackPushInteger(bInConversation) ? 0 : VM_ERROR_STACK_OVERFLOW;
}

int CVirtualMachineCommands::ExecuteCommandAnimateForceDistortion(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x00483CA0
int CVirtualMachineCommands::ExecuteCommandGetIsLastParticipantInCombatArea(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bLast = FALSE;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL && pCreature->AsCPlayerCreature() == NULL)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL && pPlayer->GetNumberOfHostilesInCombatArea() <= 0)
        {
            int nPlayerFaction = pPlayer->GetCGameObject_AI()->GetFaction();
            int nCreatureFaction = pCreature->GetCGameObject_AI()->GetFaction();
            if (g_pRules->m_cFactions.GetReputation(nCreatureFaction, nPlayerFaction) == 0 &&
                pCreature->SameCombatArea(pPlayer))
            {
                bLast = TRUE;
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bLast))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483D90
int CVirtualMachineCommands::ExecuteCommandGetIsLiveContentAvailable(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sAlias;
    int nPackage;

    if (!pVirtualMachine->StackPopInteger(&nPackage))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bAvailable;
    if (nPackage < 1 || nPackage > 6)
    {
        bAvailable = FALSE;
    }
    else
    {
        sAlias.Format("LIVE%d", nPackage);
        CExoAliasList* pAliasList = g_pExoBase->m_pcExoAliasList;
        bAvailable = pAliasList->GetAliasPath(sAlias).GetLength() != 0;
    }
    if (!pVirtualMachine->StackPushInteger(bAvailable))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483E90
int CVirtualMachineCommands::ExecuteCommandGetIsOpen(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject = OBJECT_INVALID;
    BOOL bIsOpen = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        bIsOpen = pObject->AsCArtPlaceable()->GetIsOpen();
    }
    if (!pVirtualMachine->StackPushInteger(bIsOpen))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483F30
int CVirtualMachineCommands::ExecuteCommandGetIsPC(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPC = FALSE;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidCreature, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL)
    {
        bPC = pObject->AsCPlayerCreature() != NULL;
    }
    if (!pVirtualMachine->StackPushInteger(bPC))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483FC0
int CVirtualMachineCommands::ExecuteCommandGetIsSpeedLoadMode(int nCommandId, int nParameters)
{
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(FALSE))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00483FE0
int CVirtualMachineCommands::ExecuteCommandGetGameDifficulty(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nDifficultyType;
    int nDifficulty;

    if (!pVirtualMachine->StackPopInteger(&nDifficultyType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nDifficultyType)
    {
        case GAME_DIFFICULTY_TYPE_INC:
            nDifficulty = g_pAppBase->GetGameOptions()->m_nIncDifficulty;
            break;
        case GAME_DIFFICULTY_TYPE_MINIGAME:
            nDifficulty = g_pAppBase->GetGameOptions()->m_nMinigameDifficulty;
            if (nDifficulty > GAME_DIFFICULTY_HARD)
            {
                nDifficulty = GAME_DIFFICULTY_HARD;
            }
            break;
        default:
            nDifficulty = g_pAppBase->GetGameOptions()->GetCombatDifficulty();
            break;
    }
    if (!pVirtualMachine->StackPushInteger(nDifficulty))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484070
int CVirtualMachineCommands::ExecuteCommandGetGemInAmulet(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nGem;

    if (!pVirtualMachine->StackPopInteger(&nGem))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!pVirtualMachine->StackPushInteger(pPlayer->GetAmulet().GetGemCount(nGem)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004840D0
int CVirtualMachineCommands::ExecuteCommandGetGender(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nGender = -1;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && nCommandId == COMMAND_GET_GENDER)
    {
        nGender = pObject->GetGender();
    }
    if (!pVirtualMachine->StackPushInteger(nGender))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484160
int CVirtualMachineCommands::ExecuteCommandGetGold(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nGold = 0;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL)
    {
        if (pObject->AsCPlayerCreature() != NULL)
        {
            nGold = pObject->AsCPlayerCreature()->GetMoney();
        }
        else if (pObject->AsCArtPlaceable() != NULL)
        {
            nGold = pObject->AsCArtPlaceable()->m_nGold;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nGold))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484200
int CVirtualMachineCommands::ExecuteCommandGetGoodEvilValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nAlignment = -1;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
    {
        nAlignment = pObject->AsCPlayerCreature()->GetAlignment();
    }
    if (!pVirtualMachine->StackPushInteger(nAlignment))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484290
int CVirtualMachineCommands::ExecuteCommandSetGoodEvilValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nAlignment;

    if (!pVirtualMachine->StackPopObject(&oidCreature) || !pVirtualMachine->StackPopInteger(&nAlignment))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCPlayerCreature() != NULL)
    {
        pObject->AsCPlayerCreature()->SetAlignment(nAlignment);
    }
    return 0;
}

// PC 0x00484320
int CVirtualMachineCommands::ExecuteCommandGetGoreSetting(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bGore = g_pAppBase->GetGameOptions()->m_bGore;
    if (!pVirtualMachine->StackPushInteger(bGore))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484350
int CVirtualMachineCommands::ExecuteCommandGetHasSpellEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = FALSE;
    int nSpell;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopInteger(&nSpell))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        bResult = pObject->GetCGameObject_Effects()->HasSpellEffectApplied(nSpell);
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004843F0
int CVirtualMachineCommands::ExecuteCommandGetHasStyle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bHasStyle = FALSE;
    OBJECT_ID oidCreature;
    int nStyle;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nStyle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        bHasStyle = pObject->AsCCreature()->GetHasStyle(nStyle);
    }
    if (!pVirtualMachine->StackPushInteger(bHasStyle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484490
int CVirtualMachineCommands::ExecuteCommandGetHeadType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHeadType = -1;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nHeadType = pObject->AsCCreature()->GetHeadType();
    }
    if (!pVirtualMachine->StackPushInteger(nHeadType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484520
int CVirtualMachineCommands::ExecuteCommandGetHenchmanAvailable(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nHenchmanId;
    BOOL bIgnoreInWorld;
    int nHenchmanSubtype = 0;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bIgnoreInWorld))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters == 3 && !pVirtualMachine->StackPopInteger(&nHenchmanSubtype))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(pPlayer->GetHenchmanAvailable(nHenchmanId, nHenchmanSubtype)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004845C0
int CVirtualMachineCommands::ExecuteCommandGetHenchmanCombatMode(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nHenchmanId;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(pPlayer->GetHenchmanCombatMode(nHenchmanId)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484620
int CVirtualMachineCommands::ExecuteCommandGetSelectedHenchman(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchman = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCurrentHenchman();
    if (nHenchman == HENCHMAN_NONE)
    {
        nHenchman = -1;
    }
    if (!pVirtualMachine->StackPushInteger(nHenchman))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484660
int CVirtualMachineCommands::ExecuteCommandGetSelectedHenchmanSubtype(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nHenchmanSubtype = pPlayer->GetCurrentHenchmanSubtype();
//
    if (nHenchmanSubtype == 0xFF)
    {
        nHenchmanSubtype = -1;
    }
    if (!pVirtualMachine->StackPushInteger(nHenchmanSubtype))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004846C0
int CVirtualMachineCommands::ExecuteCommandSetSelectedHenchman(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    int nHenchmanId;
    OBJECT_ID oidDeactivateTargetWaypoint = CObjectId::INVALID_ID;
    OBJECT_ID oidActivatedTargetObject = CObjectId::INVALID_ID;
    int nHenchmanSubtype = 0;
    BOOL bDeactivatePrevious = FALSE;

    if (nParameters == 4)
    {
        if (!pVirtualMachine->StackPopInteger(&nHenchmanId) ||
            !pVirtualMachine->StackPopObject(&oidDeactivateTargetWaypoint) ||
            !pVirtualMachine->StackPopObject(&oidActivatedTargetObject) ||
            !pVirtualMachine->StackPopInteger(&bDeactivatePrevious))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else if (nParameters == 5)
    {
        if (!pVirtualMachine->StackPopInteger(&nHenchmanId) ||
            !pVirtualMachine->StackPopObject(&oidDeactivateTargetWaypoint) ||
            !pVirtualMachine->StackPopObject(&oidActivatedTargetObject) ||
            !pVirtualMachine->StackPopInteger(&bDeactivatePrevious) ||
            !pVirtualMachine->StackPopInteger(&nHenchmanSubtype))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (pPlayer != NULL)
    {
        pPlayer->SetCurrentlySelectedHenchman((unsigned char)nHenchmanId, (unsigned char)nHenchmanSubtype, oidDeactivateTargetWaypoint, oidActivatedTargetObject, bDeactivatePrevious);
    }
    return 0;
}

// PC 0x00484800
int CVirtualMachineCommands::ExecuteCommandSetSepiaEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bEnable = FALSE;
    BOOL bBlur = FALSE;

    if (!pVirtualMachine->StackPopInteger(&bEnable) || !pVirtualMachine->StackPopInteger(&bBlur))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (bEnable)
    {
        if (bBlur)
        {
            AurEnableSpeedBlur();
        }
        else
        {
            AurDisableSpeedBlur();
        }
        g_pAppBase->m_bSepiaEffect = TRUE;
        g_pAppBase->UpdateGlobalSaturationSetting();
    }
    else
    {
        AurDisableSpeedBlur();
        g_pAppBase->m_bSepiaEffect = FALSE;
        g_pAppBase->UpdateGlobalSaturationSetting();
    }
    return 0;
}

// PC 0x004848E0
int CVirtualMachineCommands::ExecuteCommandSetStayTransformed(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;
    BOOL bStayTransformed = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature) || !g_pAppBase->GetVirtualMachine()->StackPopInteger(&bStayTransformed))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetStatus(STATUS_STAY_TRANSFORMED, bStayTransformed);
    }
    return 0;
}

// PC 0x00484970
int CVirtualMachineCommands::ExecuteCommandGetInCutsceneMode(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bCutscene = g_pAppBase->GetCampaign()->m_nHexGridSize > 0;
    if (!pVirtualMachine->StackPushInteger(bCutscene))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004849A0
int CVirtualMachineCommands::ExecuteCommandGetInitialCombatCameraAngle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fAngle = 45.0f;
    OBJECT_ID oidCombatArea;

    if (!pVirtualMachine->StackPopObject(&oidCombatArea))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
    if (pObject != NULL && pObject->AsCTrigger() != NULL)
    {
        fAngle = pObject->AsCTrigger()->GetCombatAreaInfo()->m_fInitialCameraAngle;
    }
    if (!pVirtualMachine->StackPushFloat(fAngle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484A40
int CVirtualMachineCommands::ExecuteCommandGetChi(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nChi = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            nChi = (int)pObject->AsCCreature()->m_fChi;
        }
        else
        {
            nChi = 0;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nChi))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484AF0
int CVirtualMachineCommands::ExecuteCommandGetFocus(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nFocus = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            nFocus = (int)pObject->AsCCreature()->m_cFocus.m_fStatCur;
        }
        else
        {
            nFocus = 0;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nFocus))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484BA0
int CVirtualMachineCommands::ExecuteCommandGetIsInFocus(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bInFocus = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            bInFocus = g_pAppBase->m_oidFocusCreature.IsValid();
        }
        else
        {
            bInFocus = FALSE;
        }
    }
    if (!pVirtualMachine->StackPushInteger(bInFocus))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484C40
int CVirtualMachineCommands::ExecuteCommandGetFocusPackets(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fPackets = 0.0f;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            fPackets = pObject->AsCCreature()->GetFocusPacketsRemaining();
        }
        else
        {
            fPackets = 0.0f;
        }
    }
    if (!pVirtualMachine->StackPushFloat(fPackets))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484CE0
int CVirtualMachineCommands::ExecuteCommandGetFocusTime(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fTime = 0.0f;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (pObject->AsCCreature() != NULL)
        {
            fTime = pObject->AsCCreature()->GetFocusTimeRemaining();
        }
        else
        {
            fTime = 0.0f;
        }
    }
    if (!pVirtualMachine->StackPushFloat(fTime))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484D80
int CVirtualMachineCommands::ExecuteCommandGetHealth(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHealth = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && nCommandId == COMMAND_GET_HEALTH)
    {
        if (pObject->AsCCreature() != NULL)
        {
            nHealth = pObject->AsCCreature()->GetHealth();
        }
        else
        {
            nHealth = 0;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nHealth))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484E20
int CVirtualMachineCommands::ExecuteCommandGetInObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTrigger = OBJECT_INVALID;
    OBJECT_ID oidResult = OBJECT_INVALID;
    int nObjectFilter;
    BOOL bIncludeDead = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidTrigger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nObjectFilter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2 && !pVirtualMachine->StackPopInteger(&bIncludeDead))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(oidTrigger);
    if (pTrigger != NULL)
    {
        CArea* pArea = pTrigger->GetArea();
        CGameObject* pObject;
        if (nCommandId == COMMAND_GET_FIRST_IN_OBJECT)
        {
            pObject = pArea->GetFirstObject(nObjectFilter, m_nObjectIterator);
        }
        else
        {
            pObject = pArea->GetNextObject(nObjectFilter, m_nObjectIterator);
        }
        while (pObject != NULL)
        {
            if ((bIncludeDead || !pObject->GetDead()) && pTrigger->AsCTrigger() != NULL &&
                pTrigger->AsCTrigger()->InTrigger(pObject->GetPosition()))
            {
                oidResult = pObject->GetId().GetId();
                break;
            }
            pObject = pArea->GetNextObject(nObjectFilter, m_nObjectIterator);
        }
    }
    if (!pVirtualMachine->StackPushObject(oidResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0049D710
int CVirtualMachineCommands::ExecuteCommandGetJournalQuestExperience(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sPlotID;
    int nXP = 0;

    if (!pVirtualMachine->StackPopString(&sPlotID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    C2DA* pQuestXPTable = g_pRules->Get2DArrays()->GetQuestXPTable();
    if (pQuestXPTable != NULL)
    {
        pQuestXPTable->GetINTEntry(sPlotID, "XP", &nXP);
    }
    else
    {
        EXOWARNING(FALSE, "No QuestXP.2DA file.");
    }
    if (!pVirtualMachine->StackPushInteger(nXP))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00484FD0
int CVirtualMachineCommands::ExecuteCommandGetLastConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sConversation;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        CGameObject_AI* pAI = pObject->GetCGameObject_AI();
        sConversation = pAI->m_cConversation.GetResRefStr();
    }
    if (pVirtualMachine->StackPushString(sConversation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004850A0
int CVirtualMachineCommands::ExecuteCommandGetLastDamager(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidDamager = CObjectId::INVALID_ID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        oidDamager = pObject->m_oidLastTarget.GetId();
    }
    if (!pVirtualMachine->StackPushObject(oidDamager))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004850F0
int CVirtualMachineCommands::ExecuteCommandGetLastDisarmed(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidDisarmed = OBJECT_INVALID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        unsigned long nObjectType = pObject->GetId().GetObjectType();
        if (nObjectType == OBJECT_TYPE_TRIGGER)
        {
            oidDisarmed = pObject->AsCTrigger()->GetLastDisarmed().GetId();
        }
        else if (nObjectType == OBJECT_TYPE_PLACEABLE)
        {
            oidDisarmed = pObject->AsCArtPlaceable()->GetLastDisarmed().GetId();
        }
    }
    if (!pVirtualMachine->StackPushObject(oidDisarmed))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485190
int CVirtualMachineCommands::ExecuteCommandGetLastHostileAttacker(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidAttacker = CObjectId::INVALID_ID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        oidAttacker = pObject->AsCCreature()->m_oidLastCombatTarget.m_nId;
    }
    if (!pVirtualMachine->StackPushObject(oidAttacker))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485200
int CVirtualMachineCommands::ExecuteCommandGetLastKiller(int nCommandId, int nParameters)
{
    OBJECT_ID oidKiller = CObjectId::INVALID_ID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        oidKiller = pObject->m_oidLastAttacker.GetId();
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushObject(oidKiller))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485250
int CVirtualMachineCommands::ExecuteCommandGetLastLockedBy(int nCommandId, int nParameters)
{
    OBJECT_ID oidLocker = OBJECT_INVALID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetId().GetObjectType() == OBJECT_TYPE_PLACEABLE)
    {
        oidLocker = pObject->AsCArtPlaceable()->GetLastLockedBy().GetId();
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushObject(oidLocker))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004852D0
int CVirtualMachineCommands::ExecuteCommandGetLastOpenedBy(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidOpener = OBJECT_INVALID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        oidOpener = pObject->AsCArtPlaceable()->GetLastUsedBy().GetId();
    }
    if (!pVirtualMachine->StackPushObject(oidOpener))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485350
int CVirtualMachineCommands::ExecuteCommandGetItemAquired(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bAcquired = FALSE;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        bAcquired = pObject->AsCCreature()->m_bItemAcquired;
    }
    if (!pVirtualMachine->StackPushInteger(bAcquired))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004853C0
int CVirtualMachineCommands::ExecuteCommandGetLastSpeaker(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidSpeaker = OBJECT_INVALID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        oidSpeaker = pObject->GetCGameObject_AI() ? pObject->GetCGameObject_AI()->m_oidDelayedConversation : OBJECT_INVALID;
    }
    if (!pVirtualMachine->StackPushObject(oidSpeaker))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485430
int CVirtualMachineCommands::ExecuteCommandGetLastUnLockedBy(int nCommandId, int nParameters)
{
    OBJECT_ID oidUnlocker = OBJECT_INVALID;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetId().GetObjectType() == OBJECT_TYPE_PLACEABLE)
    {
        oidUnlocker = pObject->AsCArtPlaceable()->GetLastUnlockedBy().GetId();
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushObject(oidUnlocker))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004854B0
int CVirtualMachineCommands::ExecuteCommandGetLastUsedBy(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    OBJECT_ID oidUser = OBJECT_INVALID;
    if (pObject->AsCArtPlaceable() != NULL)
    {
        oidUser = pObject->AsCArtPlaceable()->GetLastUsedBy().GetId();
    }
    if (!pVirtualMachine->StackPushObject(oidUser))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485520
int CVirtualMachineCommands::ExecuteCommandGetLastWorldMapDestination(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sDestination;

    sDestination = g_pAppBase->GetLastWorldMapDestination();
    if (!pVirtualMachine->StackPushString(sDestination))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004855C0
int CVirtualMachineCommands::ExecuteCommandGetLocation(int nCommandId, int nParameters)
{
    CScriptLocation lLocation;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL && pObject->GetPositional())
    {
        lLocation = pObject->GetScriptLocation();
    }
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION, &lLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004856F0
int CVirtualMachineCommands::ExecuteCommandGetLocked(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bLocked = FALSE;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        bLocked = pObject->AsCArtPlaceable()->m_bLocked;
    }
    if (!pVirtualMachine->StackPushInteger(bLocked))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00485780
int CVirtualMachineCommands::ExecuteCommandGetLockInfo(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidTarget;


    EXOWARNING(nCommandId == COMMAND_GET_LOCK_KEY_REQUIRED || nCommandId == COMMAND_GET_LOCK_KEY_ITEM, "Gack! Unknown CommandId!");
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (nCommandId == COMMAND_GET_LOCK_KEY_REQUIRED)
    {
        nResult = FALSE;
        if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
        {
            CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
            nResult = pPlaceable->GetKeyItemId();
        }
    }
    else if (nCommandId == COMMAND_GET_LOCK_KEY_ITEM)
    {
        nResult = FALSE;
        if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
        {
            CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
            nResult = pPlaceable->GetKeyItemId();
        }
    }
    if (!pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485850
int CVirtualMachineCommands::ExecuteCommandGetLoadedFromAreaTransition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushInteger(g_pAppBase->GetCampaign()->m_bLoadedFromAreaTransition))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485880
int CVirtualMachineCommands::ExecuteCommandSetLookAtObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidLooker;
    OBJECT_ID oidLookAt;

    if (!pVirtualMachine->StackPopObject(&oidLooker) || !pVirtualMachine->StackPopObject(&oidLookAt))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidLooker);
    if (oidLookAt == OBJECT_INVALID)
    {
        pObject->AsCCreature()->LookAt(OBJECT_INVALID, 1000.0f);
    }
    pObject->SetLockOrientationToObject(oidLookAt);
    return 0;
}

// PC 0x00485930
int CVirtualMachineCommands::ExecuteCommandGetMaxChi(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMaxChi = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        nMaxChi = pObject->AsCCreature() ? pObject->AsCCreature()->GetChiBase() : 0;
    }
    if (!pVirtualMachine->StackPushInteger(nMaxChi))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004859C0
int CVirtualMachineCommands::ExecuteCommandGetMaxFocus(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMaxFocus = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        nMaxFocus = pObject->AsCCreature() ? (int)pObject->AsCCreature()->m_cFocus.m_fStatMax : 0;
    }
    if (!pVirtualMachine->StackPushInteger(nMaxFocus))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485A70
int CVirtualMachineCommands::ExecuteCommandGetMaxFocusTime(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMaxFocusTime = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        nMaxFocusTime = pObject->AsCCreature() ? pObject->AsCCreature()->GetFocusTimeMax() : 0;
    }
    if (!pVirtualMachine->StackPushInteger(nMaxFocusTime))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485B00
int CVirtualMachineCommands::ExecuteCommandGetMaxFocusPackets(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fMaxPackets = 0.0f;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        fMaxPackets = pObject->AsCCreature() ? (float)(int)pObject->AsCCreature()->m_cFocus.m_fPacketsMax : 0.0f;
    }
    if (!pVirtualMachine->StackPushFloat(fMaxPackets))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485BD0
int CVirtualMachineCommands::ExecuteCommandGetMaxHealth(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMaxHealth = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && nCommandId == COMMAND_GET_MAX_HEALTH)
    {
        nMaxHealth = pObject->AsCCreature() ? pObject->AsCCreature()->GetHealthBase() : 0;
    }
    if (!pVirtualMachine->StackPushInteger(nMaxHealth))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00485C70
int CVirtualMachineCommands::ExecuteCommandGetMGStats(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStatId;
    int nStat;

    if (pVirtualMachine->StackPopInteger(&nStatId))
    {
        switch (nStatId)
        {
        case MG_SCORE:
            nStat = g_pAppBase->m_cMiniGameStats.m_nScore;
            break;
        case MG_DEATHS:
            nStat = g_pAppBase->m_cMiniGameStats.m_nNumDeaths;
            break;
        case MG_ENEMY_KILLS:
            nStat = g_pAppBase->m_cMiniGameStats.m_nNumEnemiesKilled;
            break;
        case MG_FRIENDLY_KILLS:
            nStat = g_pAppBase->m_cMiniGameStats.m_nNumFriendliesKilled;
            break;
        default:
            nStat = -1;
            EXOWARNING(FALSE, "CVirtualMachineCommands::ExecuteCommandGetMGStats(): Unknown stats constant");
            break;
        }
        if (!pVirtualMachine->StackPushInteger(nStat))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x00485D30
int CVirtualMachineCommands::ExecuteCommandGetMinHealth(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nMinHealth = 0;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        nMinHealth = pCreature->m_nMinimumHealth;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(nMinHealth))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// Dead code: not in the PC executable
int CVirtualMachineCommands::ExecuteCommandGetModule(int nCommandId, int nParameters)
{
    if (!g_pAppBase->GetVirtualMachine()->StackPushObject(OBJECT_INVALID))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485DB0
int CVirtualMachineCommands::ExecuteCommandGetMovementRate(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL)
    {
        pObject->AsCCreature();
    }
    if (!pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00485E20
int CVirtualMachineCommands::ExecuteCommandGetMusicState(int nCommandId, int nParameters)
{
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(g_pExoSound->m_nMusicState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandGetIsEncounterCreature(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL)
    {
        pObject->AsCCreature();
    }
    if (!pVirtualMachine->StackPushInteger(0))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00485E50
int CVirtualMachineCommands::ExecuteCommandGetNearestObject(int nCommandId, int nParameters)
{
    OBJECT_ID oidNearest = OBJECT_INVALID;
    CArea* pArea = NULL;
    CGameObject* pTarget = NULL;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget = OBJECT_INVALID;
    CScriptLocation* pLoc = NULL;
    Vector vPosition(0.0f, 0.0f, 0.0f);
    int nObjectType;
    int nNth;

    if (nCommandId == COMMAND_GET_NEAREST_OBJECT)
    {
        if (!pVirtualMachine->StackPopObject(&oidTarget))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else if (nCommandId == COMMAND_GET_NEAREST_OBJECT_TO_LOCATION)
    {
        if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLoc))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (!pVirtualMachine->StackPopInteger(&nObjectType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nNth))
    {
        delete pLoc;
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_GET_NEAREST_OBJECT)
    {
        pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pTarget != NULL)
        {
            vPosition = pTarget->GetPosition();
            pArea = pTarget->GetArea();
        }
    }
    else
    {
        EXOWARNING(pLoc != NULL, "CVirtualMachineCommands::ExecuteCommandGetNearestObject() Local CScriptLocation *pLoc is NULL!\n");
        if (pLoc != NULL)
        {
            vPosition = pLoc->m_vPosition;
            CGameObject* pAreaObject = g_pAppBase->GetCampaign()->GetGameObject(pLoc->m_oidArea);
            if (pAreaObject != NULL)
            {
                pArea = pAreaObject->AsCArea();
            }
        }
    }
    delete pLoc;
    if (pArea != NULL)
    {
        if (pTarget != NULL && pTarget->GetId().GetObjectType() == (unsigned long)nObjectType)
        {
            oidNearest = pArea->GetNearest(vPosition, nObjectType, 1.0e10f, (unsigned char)(nNth + 1)).GetId();
        }
        else
        {
            oidNearest = pArea->GetNearest(vPosition, nObjectType, 1.0e10f, (unsigned char)nNth).GetId();
        }
    }
    if (!pVirtualMachine->StackPushObject(oidNearest))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00486050
int CVirtualMachineCommands::ExecuteCommandGetNumberOfStyles(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStyles = 0;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nStyles = pObject->AsCCreature()->GetNumValidStyles();
    }
    if (!pVirtualMachine->StackPushInteger(nStyles))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049D870
int CVirtualMachineCommands::ExecuteCommandGetItemCount(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nCount = 0;
    OBJECT_ID oidObject;
    int nItemId;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nItemId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        int nIndex;
        if (pObject->GetCGameObject_Inventory()->FindItem((unsigned short)nItemId, &nIndex))
        {
            nCount = pObject->GetCGameObject_Inventory()->GetSlot(nIndex)->GetCount();
        }
        else
        {
            nCount = -1;
        }
        if (pObject->AsCPlayerCreature() != NULL)
        {
            nCount += pObject->AsCPlayerCreature()->CountGemsOfType(nItemId);
        }
    }
    if (!pVirtualMachine->StackPushInteger(nCount))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0049D950
int CVirtualMachineCommands::ExecuteCommandGetItem(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    static int nItemIndex = 0;
    static OBJECT_ID oidTarget = 0;
    int nItemId = 0;
    if (nCommandId == COMMAND_GET_FIRST_ITEM_IN_INVENTORY)
    {
        if (!pVirtualMachine->StackPopObject(&oidTarget))
        {
            oidTarget = CObjectId::INVALID_ID;
            return VM_ERROR_STACK_UNDERFLOW;
        }
        nItemIndex = 0;
    }
    else
    {
        nItemIndex++;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL)
    {
        const CInventorySlot* pSlot;
        if (pObject->GetCGameObject_Inventory() != NULL &&
            (pSlot = pObject->GetCGameObject_Inventory()->GetSlot(nItemIndex)) != NULL &&
            pSlot->GetCount() != 0)
        {
            nItemId = pSlot->GetItemId();
        }
        else
        {
            nItemId = -1;
        }
    }
    if (!pVirtualMachine->StackPushInteger(nItemId))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004860E0
int CVirtualMachineCommands::ExecuteCommandGetObjectActive(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bActive = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        bActive = pObject->IsActive() != FALSE;
    }
    if (!pVirtualMachine->StackPushInteger(bActive))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00486160
int CVirtualMachineCommands::ExecuteCommandGetObjectByTag(int nCommandId, int nParameters)
{
    CExoString sTag;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nNth;

    if (!pVirtualMachine->StackPopString(&sTag) || !pVirtualMachine->StackPopInteger(&nNth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    OBJECT_ID oidObject = g_pAppBase->GetCampaign()->FindObjectInTagLookup(sTag.LowerCase(), nNth);
    if (!pVirtualMachine->StackPushObject(oidObject))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00486270
int CVirtualMachineCommands::ExecuteCommandGetObjectConversationResref(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sResRef;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (oidObject == OBJECT_INVALID)
    {
        oidObject = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCGameObject_AI()->m_oidConversationOwner;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        sResRef = pObject->GetCGameObject_AI()->GetConversationResref().GetResRefStr();
    }
    if (!pVirtualMachine->StackPushString(sResRef))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004863B0
int CVirtualMachineCommands::ExecuteCommandGetObjectInShape(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vTarget;
    Vector vOrigin;
    Vector vObject;
    Vector vProjection;
    BOOL bInShape = FALSE;
    CScriptLocation* pLocation = NULL;
    int nShape;
    float fSize;
    BOOL bLineOfSight;
    int nObjectFilter;

    if (pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation) &&
        pVirtualMachine->StackPopInteger(&nShape) &&
        pVirtualMachine->StackPopFloat(&fSize) &&
        pVirtualMachine->StackPopInteger(&bLineOfSight) &&
        pVirtualMachine->StackPopInteger(&nObjectFilter) &&
        pVirtualMachine->StackPopVector(&vOrigin))
    {
        CGameObject* pAreaObject = g_pAppBase->GetCampaign()->GetGameObject(pLocation->m_oidArea);
        if (pAreaObject == NULL || pAreaObject->AsCArea() == NULL)
        {
            delete pLocation;
            if (!pVirtualMachine->StackPushObject(OBJECT_INVALID))
            {
                return VM_ERROR_STACK_OVERFLOW;
            }
            return 0;
        }
        CArea* pArea = pAreaObject->AsCArea();
        vTarget = pLocation->m_vPosition;
        delete pLocation;
        if (nShape == SHAPE_SPELLCONE)
        {
            CGameObject* pCaster = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
            if (pCaster != NULL)
            {
                vOrigin = pCaster->GetPosition();
            }
        }
        float fMinX;
        float fMaxX;
        switch (nShape)
        {
        case SHAPE_CONE:
        case SHAPE_SPELLCONE:
            fMinX = (vTarget.m_fX < vOrigin.m_fX ? vTarget.m_fX : vOrigin.m_fX) - fSize;
            fMaxX = (vTarget.m_fX > vOrigin.m_fX ? vTarget.m_fX : vOrigin.m_fX) + fSize;
            break;
        default:
            fMinX = vTarget.m_fX - fSize;
            fMaxX = vTarget.m_fX + fSize;
            break;
        }
        if (nShape == SHAPE_SPELLCYLINDER)
        {
            Vector vCorners[4];
            Vector vDirection;
            vDirection = normalize(vTarget - vOrigin);
            if (vDirection * vDirection <= SHAPE_DIRECTION_EPSILON_SQUARED)
            {
                EXOWARNING(FALSE, "CVirtualMachineCommands::ExecuteCommandGetObjectInShape(): Start and end point of cylinder are the same...");
                vDirection = Vector(0.0f, 1.0f, 0.0f);
            }
            vTarget = vOrigin + vDirection * fSize;
            float fX = vDirection.m_fX;
            vDirection.m_fX = -vDirection.m_fY;
            vDirection.m_fY = fX;
            vDirection = vDirection * SHAPE_CYLINDER_RADIUS;
            vCorners[0] = vOrigin + vDirection;
            vCorners[1] = vOrigin - vDirection;
            vCorners[2] = vTarget + vDirection;
            vCorners[3] = vTarget - vDirection;
            fMinX = vCorners[0].m_fX;
            fMaxX = vCorners[0].m_fX;
            for (int nCorner = 1; nCorner < 4; nCorner++)
            {
                if (vCorners[nCorner].m_fX < fMinX)
                {
                    fMinX = vCorners[nCorner].m_fX;
                }
                if (vCorners[nCorner].m_fX > fMaxX)
                {
                    fMaxX = vCorners[nCorner].m_fX;
                }
            }
        }
        CGameObject* pObject;
        if (nCommandId == COMMAND_GET_FIRST_OBJECT_IN_SHAPE)
        {
            pObject = pArea->GetFirstObject(nObjectFilter, m_nObjectIterator);
        }
        else
        {
            pObject = pArea->GetNextObject(nObjectFilter, m_nObjectIterator);
        }
        float fSizeSquared = fSize * fSize;
        while (pObject != NULL)
        {
            if (pObject->IsActive())
            {
                vObject = pObject->GetPosition();
                switch (nShape)
                {
                case SHAPE_SPELLCYLINDER:
                    if (magnitude(vObject - vOrigin) <= fSize && normalize(vTarget - vOrigin) * normalize(vObject - vOrigin) >= 0.0f)
                    {
                        vProjection = lineproject(vOrigin, vTarget, vObject);
                        if (magnitude(vObject - vProjection) <= SHAPE_CYLINDER_RADIUS)
                        {
                            bInShape = TRUE;
                        }
                    }
                    break;
                case SHAPE_CONE:
                    vProjection = lineproject(vOrigin, vTarget, vObject);
                    if (normalize(vTarget - vOrigin) * normalize(vObject - vOrigin) > 0.0f)
                    {
                        if (magnitude(vObject - vProjection) <= magnitude(vProjection) * (fSize / magnitude(vTarget - vOrigin)))
                        {
                            bInShape = TRUE;
                        }
                    }
                    break;
                case SHAPE_CUBE:
                    if (vTarget.m_fX + fSize >= vObject.m_fX &&
                        vTarget.m_fX - fSize <= vObject.m_fX &&
                        vTarget.m_fY + fSize >= vObject.m_fY &&
                        vTarget.m_fY - fSize <= vObject.m_fY &&
                        vTarget.m_fZ + fSize >= vObject.m_fZ &&
                        vTarget.m_fZ - fSize <= vObject.m_fZ)
                    {
                        bInShape = TRUE;
                    }
                    break;
                case SHAPE_SPELLCONE:
                    if (normalize(vTarget - vOrigin) * normalize(vObject - vOrigin) >= SHAPE_SPELLCONE_COSINE &&
                        magnitude(lineproject(vOrigin, vTarget, vObject) - vOrigin) <= fSize)
                    {
                        bInShape = TRUE;
                    }
                    break;
                default:
                    {
                        Vector vDistance;
                        vDistance = vObject - vTarget;
                        if (vDistance * vDistance <= fSizeSquared)
                        {
                            bInShape = TRUE;
                        }
                    }
                    break;
                }
                if (bInShape)
                {
                    if (!bLineOfSight || pArea->ClearLineOfSight(vOrigin, vObject, NULL))
                    {
                        OBJECT_ID oidObject = pObject->GetId().GetId();
                        if (!pVirtualMachine->StackPushObject(oidObject))
                        {
                            return VM_ERROR_STACK_OVERFLOW;
                        }
                        return 0;
                    }
                }
            }
            pObject = pArea->GetNextObject(nObjectFilter, m_nObjectIterator);
        }
        if (!pVirtualMachine->StackPushObject(OBJECT_INVALID))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    delete pLocation;
    return VM_ERROR_STACK_UNDERFLOW;
}

//
// PC 0x00486E20
int CVirtualMachineCommands::ExecuteCommandGetObjectScript(int nCommandId, int nParameters)
{
    CExoString sScript;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nScript;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && nScript >= 0 && nScript < GAMEOBJECT_NUM_SCRIPTS)
    {
        CResRef* pScript = pObject->GetScript(nScript);
        if (pScript != NULL)
        {
            sScript = pScript->GetResRefStr();
        }
    }
    if (!pVirtualMachine->StackPushString(sScript))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00486F40
int CVirtualMachineCommands::ExecuteCommandGetObjectType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nObjectType = -1;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL)
    {
        unsigned long nType = pObject->GetId().GetObjectType();
        if (nType == 0)
        {
            nObjectType = -1;
        }
        else
        {
            nObjectType = 1 << (nType - 1);
        }
    }
    if (!pVirtualMachine->StackPushInteger(nObjectType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00486FE0
int CVirtualMachineCommands::ExecuteCommandGetObjectValid(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bValid = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL)
    {
        bValid = TRUE;
    }
    if (!pVirtualMachine->StackPushInteger(bValid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487060
int CVirtualMachineCommands::ExecuteCommandGetIsObjectInCombatMode(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bCombatMode = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidObject);
    if (pCreature != NULL && pCreature->GetCombatState())
    {
        bCombatMode = TRUE;
    }
    if (!pVirtualMachine->StackPushInteger(bCombatMode))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004870E0
int CVirtualMachineCommands::ExecuteCommandGetObtainPowerUp(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bObtainPowerUp = FALSE;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        bObtainPowerUp = pObject->AsCCreature()->m_bObtainPowerUp;
    }
    if (!pVirtualMachine->StackPushInteger(bObtainPowerUp))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487170
int CVirtualMachineCommands::ExecuteCommandGetOneLinerSpeaker(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidSpeaker = CObjectId::INVALID_ID;

    if (m_oidObjectRunScript != OBJECT_INVALID)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
        {
            CConversation* pConversation = pObject->GetCGameObject_AI()->m_pConversation;
            oidSpeaker = pConversation ? pConversation->m_oidSpeaker : OBJECT_INVALID;
        }
    }
    if (!pVirtualMachine->StackPushObject(oidSpeaker))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004871F0
int CVirtualMachineCommands::ExecuteCommandGetOverrideCombatStance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStance = 0;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetCombatAnimation() != NULL)
    {
        nStance = pObject->AsCCreature()->GetCombatAnimation()->GetNeutralAnimation();
    }
    if (!pVirtualMachine->StackPushInteger(nStance))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487290
int CVirtualMachineCommands::ExecuteCommandGetPlaceableIllumination(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidPlaceable;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        pObject->AsCArtPlaceable();
    }
    if (!pVirtualMachine->StackPushInteger(FALSE))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487310
int CVirtualMachineCommands::ExecuteCommandGetPlayer(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushObject(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetId()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandAddCombatAreaTeam(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x00487340
int CVirtualMachineCommands::ExecuteCommandGetPlayerCreatureCombatTarget(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CObjectId oidTarget = pPlayer->GetTargetingSystem()->GetMainCombatTarget();
    if (!pVirtualMachine->StackPushObject(oidTarget.GetId()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487390
int CVirtualMachineCommands::ExecuteCommandGetPlayerSeenByObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bSeen = FALSE;
    OBJECT_ID oidSource;

    if (!pVirtualMachine->StackPopObject(&oidSource))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidSource, &pObject) == CObjectStorage::RC_SUCCESS && pObject->AsCCreature() != NULL)
    {
        bSeen = pObject->AsCCreature()->m_cAI.m_bPlayerVisible;
    }
    if (!pVirtualMachine->StackPushInteger(bSeen))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487420
int CVirtualMachineCommands::ExecuteCommandGetPlotFlag(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPlot = FALSE;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL && pObject->GetBit(GAMEOBJECT_BIT_PLOT))
    {
        bPlot = TRUE;
    }
    if (!pVirtualMachine->StackPushInteger(bPlot))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004874B0
int CVirtualMachineCommands::ExecuteCommandGetPlotGiver(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPlotGiver = FALSE;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCCreature()->m_bPlotGiver)
    {
        bPlotGiver = TRUE;
    }
    if (!pVirtualMachine->StackPushInteger(bPlotGiver))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487540
int CVirtualMachineCommands::ExecuteCommandGetPosition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vPosition(0.0f, 0.0f, 0.0f);
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL && pObject->GetPositional())
    {
        vPosition = pObject->GetPosition();
    }
    if (!pVirtualMachine->StackPushVector(vPosition))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487610
int CVirtualMachineCommands::ExecuteCommandGetPriorActivation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nPriorActivation = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        nPriorActivation = pObject->GetCGameObject_AI()->m_nPriorActivation;
    }
    if (!pVirtualMachine->StackPushInteger(nPriorActivation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004876A0
int CVirtualMachineCommands::ExecuteCommandGetQuestActive(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sQuestName;
    BOOL bActive = FALSE;
    CResRef cQuest;

    if (!pVirtualMachine->StackPopString(&sQuestName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuestName;
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CQuest* pQuest = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetQuestByResRef(cQuest);
        if (pQuest != NULL)
        {
            bActive = pQuest->IsActive() == TRUE;
        }
    }
    if (!pVirtualMachine->StackPushInteger(bActive))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004877C0
int CVirtualMachineCommands::ExecuteCommandGetQuestComplete(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sQuestName;
    CResRef cQuest;
    BOOL bComplete = FALSE;

    if (!pVirtualMachine->StackPopString(&sQuestName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuestName;
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CJournal* pJournal = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetJournal();
        if (pJournal != NULL)
        {
            CQuest* pQuest = pJournal->GetQuestByResRef(cQuest);
            if (pQuest != NULL)
            {
                bComplete = pQuest->m_bComplete == TRUE;
            }
            else
            {
                CExoString sError;
                sError.Format("ExecuteCommandGetQuestComplete(): Quest \"%s\" Not Found!\n", sQuestName.CStr());
                EXOWARNING(FALSE, sError.CStr());
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bComplete))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//

// PC 0x00487950
int CVirtualMachineCommands::ExecuteCommandGetQuestFailed(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sQuestName;
    CResRef cQuest;
    BOOL bFailed = FALSE;

    if (!pVirtualMachine->StackPopString(&sQuestName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuestName;
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CJournal* pJournal = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetJournal();
        if (pJournal != NULL)
        {
            CQuest* pQuest = pJournal->GetQuestByResRef(cQuest);
            if (pQuest != NULL)
            {
                bFailed = pQuest->m_bFailed == TRUE;
            }
            else
            {
                CExoString sError;
                sError.Format("ExecuteCommandGetQuestFailed(): Quest \"%s\" Not Found!\n", sQuestName.CStr());
                EXOWARNING(FALSE, sError.CStr());
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bFailed))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487AE0
int CVirtualMachineCommands::ExecuteCommandGetRandomReward(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPushed = TRUE;
    OBJECT_ID oidTrigger;

    if (!pVirtualMachine->StackPopObject(&oidTrigger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTrigger);
    if (pObject == NULL || pObject->AsCTrigger() == NULL)
    {
        return 0;
    }
    CRandomRewards* pRewards = &pObject->AsCTrigger()->GetCombatAreaInfo()->m_cRandomRewards;
    switch (nCommandId)
    {
    case COMMAND_GET_RANDOM_REWARD_XP:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_nXP);
        break;
    case COMMAND_GET_RANDOM_REWARD_SILVER:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_nSilver);
        break;
    case COMMAND_GET_RANDOM_REWARD_TREASURE:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_nTreasure);
        break;
    case COMMAND_GET_RANDOM_REWARD_MAX_ITEM:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_nMaxItem);
        break;
    case COMMAND_GET_RANDOM_REWARD_POWER_UP_CLASS:
        bPushed = pVirtualMachine->StackPushString(pRewards->m_sPowerUpClass);
        break;
    case COMMAND_GET_RANDOM_REWARD_POWER_UP_CHANCE:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_nPowerUpChance);
        break;
    case COMMAND_GET_RANDOM_REWARD_WEIGHT:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_nWeight);
        break;
    case COMMAND_GET_RANDOM_REWARD_REFRESH_ON_ACTIVATE:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_nRefresh);
        break;
    case COMMAND_GET_RANDOM_REWARD_WEIGHT_OVERLOAD:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_bWeightOverride);
        break;
    case COMMAND_GET_RANDOM_REWARD_ACTIVE:
        bPushed = pVirtualMachine->StackPushInteger(pRewards->m_bActive);
        break;
    }
    if (!bPushed)
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487BF0
int CVirtualMachineCommands::ExecuteCommandSetRandomReward(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTrigger;
    BOOL bResult = TRUE;

    if (!pVirtualMachine->StackPopObject(&oidTrigger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTrigger);
    CTrigger* pTrigger = pObject != NULL ? pObject->AsCTrigger() : NULL;
    if (pTrigger != NULL)
    {
        CExoString sPowerUpClass;
        CCombatAreaInfo* pCombatAreaInfo = pObject->AsCTrigger()->GetCombatAreaInfo();
        switch (nCommandId)
        {
        case COMMAND_SET_RANDOM_REWARD_XP:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_nXP);
            break;
        case COMMAND_SET_RANDOM_REWARD_SILVER:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_nSilver);
            break;
        case COMMAND_SET_RANDOM_REWARD_TREASURE:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_nTreasure);
            break;
        case COMMAND_SET_RANDOM_REWARD_MAX_ITEM:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_nMaxItem);
            break;
        case COMMAND_SET_RANDOM_REWARD_POWER_UP_CLASS:
            bResult = pVirtualMachine->StackPopString(&sPowerUpClass);
            if (bResult)
            {
                pCombatAreaInfo->m_cRandomRewards.m_sPowerUpClass = sPowerUpClass;
            }
            break;
        case COMMAND_SET_RANDOM_REWARD_POWER_UP_CHANCE:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_nPowerUpChance);
            break;
        case COMMAND_SET_RANDOM_REWARD_WEIGHT:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_nWeight);
            break;
        case COMMAND_SET_RANDOM_REWARD_REFRESH_ON_ACTIVATE:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_nRefresh);
            break;
        case COMMAND_SET_RANDOM_REWARD_WEIGHT_OVERLOAD:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_bWeightOverride);
            break;
        case COMMAND_SET_RANDOM_REWARD_ACTIVE:
            bResult = pVirtualMachine->StackPopInteger(&pCombatAreaInfo->m_cRandomRewards.m_bActive);
            break;
        }
    }
    if (!bResult)
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

// PC 0x00487D80
int CVirtualMachineCommands::ExecuteCommandGetRecoveryTime(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nRecoveryTime = 0;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nRecoveryTime = pObject->AsCCreature()->GetRecoveryTime();
    }
    if (!pVirtualMachine->StackPushInteger(nRecoveryTime))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487E10
int CVirtualMachineCommands::ExecuteCommandGetRoom(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nRoom = -1;
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        nRoom = pObject->GetRoom();
    }
    if (!pVirtualMachine->StackPushInteger(nRoom))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487E80
int CVirtualMachineCommands::ExecuteCommandGetRunningRegisteredScript(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushInteger(g_pAppBase->GetCampaign()->m_bRunningRegisteredScript))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int g_nRunScriptVar = 0;

// PC 0x00487EB0
int CVirtualMachineCommands::ExecuteCommandGetRunScriptVar(int nCommandId, int nParameters)
{
    return g_pAppBase->GetVirtualMachine()->StackPushInteger(g_nRunScriptVar) ? 0 : VM_ERROR_STACK_OVERFLOW;
}

// PC 0x004A0CE0
int CVirtualMachineCommands::ExecuteCommandGetScoreBoardPosition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nBoard;
    int nScore;

    if (!pVirtualMachine->StackPopInteger(&nBoard))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nScore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sFile;
    g_pRules->Get2DArrays()->GetScoreBoardsTable()->GetCExoStringEntry(nBoard, SCOREBOARD_COLUMN_SCOREFILE, &sFile);
    CScoreList cScoreList;
    cScoreList.Load(sFile, TRUE);
    if (!pVirtualMachine->StackPushInteger(cScoreList.GetPosition(nScore)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004A0140
int CVirtualMachineCommands::ExecuteCommandClearScoreBoard(int nCommandId, int nParameters)
{
    int nBoard;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nBoard))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sFile;
    g_pRules->Get2DArrays()->GetScoreBoardsTable()->GetCExoStringEntry(nBoard, SCOREBOARD_COLUMN_SCOREFILE, &sFile);
    CScoreList cScoreList;
    cScoreList.Load(sFile, TRUE);
    cScoreList.Clear();
    cScoreList.Save(sFile);
    return 0;
}

// PC 0x00487EE0
int CVirtualMachineCommands::ExecuteCommandGetSpellId(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nSpellId = -1;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetAI())
    {
        nSpellId = pObject->GetCGameObject_AI() ? pObject->GetCGameObject_AI()->m_nSpellId : -1;
    }
    if (!pVirtualMachine->StackPushInteger(nSpellId))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00487F50
int CVirtualMachineCommands::ExecuteCommandGetSpellTargetLoc(int nCommandId, int nParameters)
{
    CScriptLocation lTarget;
    CObjectId oidTarget = CObjectId::INVALID_OID;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
        if (pObject != NULL && pObject->AsCCreature() != NULL)
        {
            oidTarget = pObject->GetCGameObject_AI() ? pObject->GetCGameObject_AI()->m_oidSpellTarget : CObjectId::INVALID_ID;
            CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
            if (pTarget != NULL)
            {
                if (pTarget->GetArea() != NULL)
                {
                    lTarget.m_oidArea = pTarget->GetArea()->GetId().GetId();
                }
            }
            else if (pObject->GetArea() != NULL)
            {
                lTarget.m_oidArea = pObject->GetArea()->GetId().GetId();
            }
            lTarget.m_vPosition = pObject->GetSpellTargetPosition();
            lTarget.m_vOrientation = pObject->GetOrientation();
        }
    }
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION, &lTarget))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004880D0
int CVirtualMachineCommands::ExecuteCommandGetStrByStrRef(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStrRef;

    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    STR_RES strRes;
    g_pExoBase->GetTlkTable()->Fetch(nStrRef, strRes, CTlkTable::GENDER_MALE, FALSE);
    CExoString sString = strRes.m_sString;
    if (!pVirtualMachine->StackPushString(sString))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004881D0
int CVirtualMachineCommands::ExecuteCommandGetStringLeft(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sResult;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nCount;

    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.Left(nCount);
    if (!pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488310
int CVirtualMachineCommands::ExecuteCommandGetStringLength(int nCommandId, int nParameters)
{
    CExoString sString;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(sString.GetLength()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004883D0
int CVirtualMachineCommands::ExecuteCommandGetStringLowerCase(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sResult;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.LowerCase();
    if (!pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488500
int CVirtualMachineCommands::ExecuteCommandGetStringRight(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sResult;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nCount;

    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.Right(nCount);
    if (!pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488640
int CVirtualMachineCommands::ExecuteCommandGetStringUpperCase(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sResult;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.UpperCase();
    if (!pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488770
int CVirtualMachineCommands::ExecuteCommandGetStyle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStyle = -1;
    OBJECT_ID oidCreature;
    int nIndex;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        nStyle = pObject->AsCCreature()->GetStyle(nIndex);
    }
    if (!pVirtualMachine->StackPushInteger(nStyle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488810
int CVirtualMachineCommands::ExecuteCommandGetStyleOfHarmonicCombo(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStyle = -1;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL && pCreature->GetStatus(STATUS_HARMONIC_COMBO))
    {
        nStyle = pCreature->GetStatusFlag(STATUS_HARMONIC_COMBO);
    }
    if (!pVirtualMachine->StackPushInteger(nStyle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004888A0
int CVirtualMachineCommands::ExecuteCommandGetStyleType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nType = -1;
    int nStyle;

    if (!pVirtualMachine->StackPopInteger(&nStyle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CStyleGroup* pStyleGroup = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetStyleGroup(nStyle);
    if (pStyleGroup != NULL)
    {
        nType = pStyleGroup->GetType();
    }
    if (!pVirtualMachine->StackPushInteger(nType))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488920
int CVirtualMachineCommands::ExecuteCommandGetSubString(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sResult;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStart;
    int nCount;

    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nStart))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sResult = sString.SubString(nStart, nCount);
    if (!pVirtualMachine->StackPushString(sResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488A70
int CVirtualMachineCommands::ExecuteCommandGetSystemTime(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    SYSTEMTIME stSystemTime;
    FILETIME ftFileTime;

    GetSystemTime(&stSystemTime);
    SystemTimeToFileTime(&stSystemTime, &ftFileTime);
    if (!pVirtualMachine->StackPushInteger(ftFileTime.dwLowDateTime))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488AC0
int CVirtualMachineCommands::ExecuteCommandGetTimeHour(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHour = g_pAppBase->GetWorldTimer()->GetWorldTimeHour();
    EXOLOG("GetTimeHour returns %d", nHour);
    if (!pVirtualMachine->StackPushInteger(nHour))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488B10
int CVirtualMachineCommands::ExecuteCommandGetTimeMillisecond(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMillisecond = g_pAppBase->GetWorldTimer()->GetWorldTimeMillisecond();
    EXOLOG("GetTimeMillisecond returns %d", nMillisecond);
    if (!pVirtualMachine->StackPushInteger(nMillisecond))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488B60
int CVirtualMachineCommands::ExecuteCommandGetTimeMinute(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMinute = g_pAppBase->GetWorldTimer()->GetWorldTimeMinute();
    EXOLOG("GetTimeMinute returns %d", nMinute);
    if (!pVirtualMachine->StackPushInteger(nMinute))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488BB0
int CVirtualMachineCommands::ExecuteCommandGetTimePlayed(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushInteger((int)(g_pAppBase->GetCampaign()->GetPlayedTime() / 1000000 / CWorldTimer::SECONDS_IN_MINUTE)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488C00
int CVirtualMachineCommands::ExecuteCommandGetTimeSecond(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nSecond = g_pAppBase->GetWorldTimer()->GetWorldTimeSecond();
    EXOLOG("GetTimeSecond returns %d", nSecond);
    if (!pVirtualMachine->StackPushInteger(nSecond))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488C50
int CVirtualMachineCommands::ExecuteCommandGetTotalDamageDealt(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult = 0;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        for (int nDamageType = 0; nDamageType < GAMEOBJECT_NUM_DAMAGE_TYPES; nDamageType++)
        {
            if (pObject->GetLastDamageAmountByType(nDamageType) > 0)
            {
                nResult += pObject->GetLastDamageAmountByType(nDamageType);
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488CC0
int CVirtualMachineCommands::ExecuteCommandGetTag(int nCommandId, int nParameters)
{
    CExoString sTag;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pObject) == CObjectStorage::RC_SUCCESS && pObject != NULL)
    {
        sTag = pObject->GetTag();
    }
    if (!pVirtualMachine->StackPushString(sTag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488DC0
int CVirtualMachineCommands::ExecuteCommandGetTagOfAreaFrom(int nCommandId, int nParameters)
{
    CExoString sTag;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    sTag = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_sAreaFromTag;
    if (!pVirtualMachine->StackPushString(sTag))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488E60
int CVirtualMachineCommands::ExecuteCommandGetTaskComplete(int nCommandId, int nParameters)
{
    CExoString sQuest;
    CResRef cQuest;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nTaskGroup;
    int nTaskIdentifier;
    BOOL bComplete = TRUE;

    if (!pVirtualMachine->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTaskGroup))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTaskIdentifier))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuest;
    if (g_pAppBase->GetCampaign() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CQuest* pQuest = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetQuestByResRef(cQuest);
        if (pQuest != NULL)
        {
            CTask* pTask = pQuest->GetTaskFromTaskGroupByIdentifier(nTaskGroup, nTaskIdentifier);
            if (pTask != NULL)
            {
                bComplete = pTask->m_bComplete;
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bComplete))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00488FB0
int CVirtualMachineCommands::ExecuteCommandGetTaskGroupActive(int nCommandId, int nParameters)
{
    CExoString sQuest;
    BOOL bActive = FALSE;
    CResRef cQuest;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nTaskGroup;

    if (!pVirtualMachine->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTaskGroup))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuest;
    if (g_pAppBase->GetCampaign() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CQuest* pQuest = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetQuestByResRef(cQuest);
        if (pQuest != NULL)
        {
            CTaskGroup* pTaskGroup = pQuest->GetTaskGroupByIdentifier(nTaskGroup);
            if (pTaskGroup != NULL)
            {
                bActive = pTaskGroup->m_bActive;
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bActive))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004890F0
int CVirtualMachineCommands::ExecuteCommandGetTaskGroupComplete(int nCommandId, int nParameters)
{
    CExoString sQuest;
    BOOL bComplete = FALSE;
    CResRef cQuest;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nTaskGroup;

    if (!pVirtualMachine->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTaskGroup))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuest;
    if (g_pAppBase->GetCampaign() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CQuest* pQuest = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetQuestByResRef(cQuest);
        if (pQuest != NULL)
        {
            CTaskGroup* pTaskGroup = pQuest->GetTaskGroupByIdentifier(nTaskGroup);
            if (pTaskGroup != NULL)
            {
                bComplete = pTaskGroup->IsComplete();
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bComplete))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00489230
int CVirtualMachineCommands::ExecuteCommandGetUnspentPoints(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nPoints;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (nCommandId == COMMAND_GET_UNSPENT_STYLE_POINTS)
    {
        nPoints = pPlayer->m_nUnspentStylePoints;
    }
    else
    {
        nPoints = pPlayer->m_cStyleMapping.m_nCombatStylePoints;
    }
    if (!pVirtualMachine->StackPushInteger(nPoints))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00489280
int CVirtualMachineCommands::ExecuteCommandGetUseDefaultDeathType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    BOOL bUseDefault = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        bUseDefault = pObject->AsCCreature()->m_bUseDefaultDeath;
    }
    if (!pVirtualMachine->StackPushInteger(bUseDefault))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00489310
int CVirtualMachineCommands::ExecuteCommandGetUseDefaultStyleAI(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    BOOL bUseDefault = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        bUseDefault = pObject->AsCCreature()->GetUseDefaultStyleAI();
    }
    if (!pVirtualMachine->StackPushInteger(bUseDefault))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004893A0
int CVirtualMachineCommands::ExecuteCommandSetUserDefinedEventNumber(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nEventNumber;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nEventNumber))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        pObject->GetCGameObject_AI()->SetUserDefinedEventNumber(nEventNumber);
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0049DA10
int CVirtualMachineCommands::ExecuteCommandGetVar(int nCommandId, int nParameters)
{
    float fValue = 0.0f;
    CExoString sName;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sValue;
    BOOL bPushed = TRUE;

    if (!pVirtualMachine->StackPopString(&sName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nIndex = 0;
    if (!g_pRules->Get2DArrays()->GetGlobalsTable()->GetINTEntry(sName, GLOBALS_COLUMN_ID, &nIndex))
    {
        EXOWARNING(FALSE, (CExoString("Global variable ") + sName + " not found, used in " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName).CStr());
        return GLOBALS_ERROR_NOT_FOUND;
    }
    CExoString sType;
    g_pRules->Get2DArrays()->GetGlobalsTable()->GetCExoStringEntry(sName, GLOBALS_COLUMN_TYPE, &sType);
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    switch (nCommandId)
    {
    case COMMAND_GET_GLOBAL_INT:
        {
            int nValue = pVarTable != NULL ? pVarTable->GetInt(nIndex, 0) : 0;
            bPushed = pVirtualMachine->StackPushInteger(nValue);
            EXOLOG((CExoString("GetGlobalInt called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + nValue).CStr());
        }
        break;
    case COMMAND_GET_GLOBAL_BOOLEAN:
        {
            int nBit = nIndex % SCRIPTVAR_BOOLEANS_PER_INT;
            nIndex = (nIndex / SCRIPTVAR_BOOLEANS_PER_INT) | SCRIPTVAR_GLOBAL_OBJECT;
            BOOL bValue = pVarTable != NULL ? (pVarTable->GetInt(nIndex, 0) & (1 << nBit)) != 0 : FALSE;
            bPushed = pVirtualMachine->StackPushInteger(bValue);
            EXOLOG((CExoString("GetGlobalBoolean called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + bValue).CStr());
        }
        break;
    case COMMAND_GET_GLOBAL_FLOAT:
        fValue = pVarTable != NULL ? pVarTable->GetFloat(nIndex, 0) : 0.0f;
        bPushed = pVirtualMachine->StackPushFloat(fValue);
        sValue.Format("%f", fValue);
        EXOLOG((CExoString("GetGlobalFloat called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
        break;
    case COMMAND_ZZ_HIDDEN_GET_GLOBAL_STRING:
        sValue = pVarTable != NULL ? pVarTable->GetString(nIndex, 0) : CExoString("");
        bPushed = pVirtualMachine->StackPushString(sValue);
        EXOLOG((CExoString("GetGlobalString called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
        break;
    case COMMAND_GET_GLOBAL_OBJECT:
        {
            OBJECT_ID oidValue = (pVarTable != NULL ? pVarTable->GetObjectA(nIndex, 0) : CObjectId(OBJECT_INVALID)).GetId();
            bPushed = pVirtualMachine->StackPushObject(oidValue);
            EXOLOG((CExoString("GetGlobalObject called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + oidValue).CStr());
        }
        break;
    case COMMAND_ZZ_HIDDEN_GET_GLOBAL_LOCATION:
        {
            CScriptLocation cLocation;
            if (pVarTable != NULL)
            {
                cLocation = pVarTable->GetLocation(nIndex, 0);
            }
            bPushed = pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION, &cLocation);
            EXOLOG((CExoString("GetGlobalLocation called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value complex").CStr());
        }
        break;
    }
    if (!bPushed)
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00489430
int CVirtualMachineCommands::ExecuteCommandGetVarLocal(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sValue;
    OBJECT_ID oidObject;
    int nVarNum;
    BOOL bPushed;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CObjectId oidVarObject(oidObject);
    if (oidVarObject.GetObjectType() == OBJECT_TYPE_PLAYERCREATURE)
    {
        oidVarObject.SetArea(0);
    }
    else if (oidVarObject.GetObjectType() == OBJECT_TYPE_AREA)
    {
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
        {
            oidVarObject.SetArea(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetArea());
        }
        else if (g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
        {
            oidVarObject.SetArea(g_pAppBase->GetCampaign()->GetAreaNumberByTag(g_pAppBase->GetCampaign()->GetActiveArea()->GetTag()));
        }
    }
    if (!pVirtualMachine->StackPopInteger(&nVarNum))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    switch (nCommandId)
    {
    case COMMAND_GET_LOCAL_INT:
        bPushed = pVirtualMachine->StackPushInteger(pVarTable != NULL ? pVarTable->GetInt(oidVarObject.GetId(), nVarNum) : 0);
        break;
    case COMMAND_GET_LOCAL_FLOAT:
        {
            float fValue = pVarTable != NULL ? pVarTable->GetFloat(oidVarObject.GetId(), nVarNum) : 0.0f;
            bPushed = pVirtualMachine->StackPushFloat(fValue);
            sValue.Format("%f", fValue);
            EXOLOG((CExoString("GetLocalFloat called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
        }
        break;
    case COMMAND_ZZ_HIDDEN_GET_LOCAL_STRING:
        sValue = pVarTable != NULL ? pVarTable->GetString(oidVarObject.GetId(), nVarNum) : CExoString("");
        bPushed = pVirtualMachine->StackPushString(sValue);
        EXOLOG((CExoString("GetLocalString called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
        break;
    case COMMAND_GET_LOCAL_OBJECT:
        {
            OBJECT_ID oidValue = (pVarTable != NULL ? pVarTable->GetObject(oidVarObject.GetId(), nVarNum) : CObjectId(OBJECT_INVALID)).GetId();
            bPushed = pVirtualMachine->StackPushObject(oidValue);
            EXOLOG((CExoString("GetLocalObject called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + oidValue).CStr());
        }
        break;
    case COMMAND_ZZ_HIDDEN_GET_LOCAL_LOCATION:
        {
            CScriptLocation cLocation;
            if (pVarTable != NULL)
            {
                cLocation = pVarTable->GetLocation(oidVarObject.GetId(), nVarNum);
            }
            bPushed = pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION, &cLocation);
            EXOLOG((CExoString("GetLocalLocation called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value complex").CStr());
        }
        break;
    case COMMAND_GET_LOCAL_BOOLEAN:
        {
            int nBit = nVarNum % 16;
            nVarNum = (nVarNum / 16) | 0x8000;
            bPushed = pVirtualMachine->StackPushInteger(pVarTable != NULL ? (pVarTable->GetInt(oidVarObject.GetId(), nVarNum) & (1 << nBit)) != 0 : 0);
        }
        break;
    default:
        return 0;
    }
    if (!bPushed)
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A260
int CVirtualMachineCommands::ExecuteCommandGetWaypointByTag(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sWaypointTag;

    if (!pVirtualMachine->StackPopString(&sWaypointTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    OBJECT_ID oidWaypoint = g_pAppBase->GetCampaign()->FindObjectInTagLookup(sWaypointTag.LowerCase(), 0, OBJECT_TYPE_WAYPOINT);
    if (!pVirtualMachine->StackPushObject(oidWaypoint))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A360
int CVirtualMachineCommands::ExecuteCommandGetWaypointByTrigger(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTrigger;

    if (!pVirtualMachine->StackPopObject(&oidTrigger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTrigger);
    if (pObject != NULL && pObject->AsCTrigger() != NULL)
    {
        pObject->AsCTrigger();
    }
    return pVirtualMachine->StackPushObject(OBJECT_INVALID) ? 0 : VM_ERROR_STACK_OVERFLOW;
}

// PC 0x0048A3E0
int CVirtualMachineCommands::ExecuteCommandGetXP(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushInteger(g_pAppBase->GetCampaign()->GetPlayerCreature()->m_nExperience))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A420
int CVirtualMachineCommands::ExecuteCommandGetAccumulationRatio(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fRatio = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetAccumulationRatio();
    if (!pVirtualMachine->StackPushFloat(fRatio))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A470
int CVirtualMachineCommands::ExecuteCommandSaveCombatRetry(int nCommandId, int nParameters)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    pPlayer->m_vCombatRetryPosition = pPlayer->m_cPositional.GetPosition();
    pPlayer->m_bCombatRetry = TRUE;
    pPlayer->m_vCombatRetryOrientation = pPlayer->m_cPositional.GetOrientation();
    CExoString sSaveName("FOO");
    g_pAppBase->GetCampaign()->Save(sSaveName, SAVETYPE_COMBAT_RETRY);
    return 0;
}

// PC 0x0048A530
int CVirtualMachineCommands::ExecuteCommandSaveVisibilityGraph(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bSaved = FALSE;
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
    {
        bSaved = g_pAppBase->GetCampaign()->GetActiveArea()->SaveVisibilityGraph();
    }
    if (!pVirtualMachine->StackPushInteger(bSaved))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A590
int CVirtualMachineCommands::ExecuteCommandSetAccumulationRatio(int nCommandId, int nParameters)
{
    float fRatio;

    if (!g_pAppBase->GetVirtualMachine()->StackPopFloat(&fRatio))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetAccumulationRatio(fRatio);
    return 0;
}

// PC 0x0048A5E0
int CVirtualMachineCommands::ExecuteCommandSetAmuletState(int nCommandId, int nParameters)
{
    int nState;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nState > 4)
    {
        nState = 4;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    pPlayer->GetAmulet().SetState(nState);
    return 0;
}

// PC 0x0048A640
int CVirtualMachineCommands::ExecuteCommandSetAppearance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    int nAppearance;
    int nHeadType;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nAppearance))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nHeadType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nAppearance >= 0)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pCreature != NULL)
        {
            if (pCreature->AsCPlayerCreature() != NULL)
            {
                pCreature->AsCPlayerCreature()->SetAppearance(nAppearance);
            }
            pCreature->Transform(nAppearance, nHeadType);
            pCreature->m_cAnimationController.SetAnimation(ANIMATION_PAUSE, 1.0f, FALSE);
            pCreature->ModifyStyleResistanceBasedOnApperance();
        }
    }
    return 0;
}

// PC 0x0048A710
int CVirtualMachineCommands::ExecuteCommandGetFogColour(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushVector(g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogColor()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A770
int CVirtualMachineCommands::ExecuteCommandSetFogColour(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vColour(0.0f, 0.0f, 0.0f);

    if (!pVirtualMachine->StackPopVector(&vColour))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFogColor(vColour);
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandRemoveCombatAreaTeam(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x0048A7E0
int CVirtualMachineCommands::ExecuteCommandGetFogNear(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNear;
    float fFar;
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fNear, fFar);
    if (!pVirtualMachine->StackPushFloat(fNear))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A830
int CVirtualMachineCommands::ExecuteCommandSetFogNear(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNear;
    float fFar;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fNear, fFar);
    if (!pVirtualMachine->StackPopFloat(&fNear))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFogRange(fNear, fFar);
    return 0;
}

// PC 0x0048A8B0
int CVirtualMachineCommands::ExecuteCommandSetFogOfWarExplored(int nCommandId, int nParameters)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    BOOL bExplored;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopVector(&vPosition) || !pVirtualMachine->StackPopInteger(&bExplored))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea != NULL)
    {
        if (bExplored)
        {
            pArea->SetFOWCellWorldSpace(vPosition);
            return 0;
        }
        pArea->ClearFOWCellWorldSpace(vPosition);
    }
    return 0;
}

// PC 0x0048A950
int CVirtualMachineCommands::ExecuteCommandGetFogFar(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNear;
    float fFar;
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fNear, fFar);
    if (!pVirtualMachine->StackPushFloat(fFar))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048A9A0
int CVirtualMachineCommands::ExecuteCommandSetFogFar(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNear;
    float fFar;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fNear, fFar);
    if (!pVirtualMachine->StackPopFloat(&fFar))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetFogRange(fNear, fFar);
    return 0;
}

int CVirtualMachineCommands::DebugGUIGetMessageFrom(char** ppMessage, int* pnSize)
{
    return 0;
}

void CVirtualMachineCommands::DebugGUIUpdate()
{
}

// PC 0x0048AA30
int CVirtualMachineCommands::ExecuteCommandSetMusicState(int nCommandId, int nParameters)
{
    int nState;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pExoSound->SetMusicState((unsigned short)nState, FALSE, FALSE);
    return 0;
}

// PC 0x0048AA70
int CVirtualMachineCommands::ExecuteCommandSetNoReactionAnimations(int nCommandId, int nParameters)
{
    OBJECT_ID oidObject = OBJECT_INVALID;
    BOOL bNoAnimations = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject) || !g_pAppBase->GetVirtualMachine()->StackPopInteger(&bNoAnimations))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidObject);
    if (pCreature != NULL)
    {
        pCreature->SetStatus(STATUS_NO_REACTION_ANIMATIONS, bNoAnimations);
    }
    return 0;
}

// PC 0x0048AB00
int CVirtualMachineCommands::ExecuteCommandSetNoiseTexture(int nCommandId, int nParameters)
{
    CExoString sTexture;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sTexture))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetFilmNoiseTexture(sTexture.CStr());
    return 0;
}

// PC 0x0048ABC0
int CVirtualMachineCommands::ExecuteCommandGetOceanFresnel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fFresnel = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanFresnel();
    if (!pVirtualMachine->StackPushFloat(fFresnel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048AC10
int CVirtualMachineCommands::ExecuteCommandSetOceanFresnel(int nCommandId, int nParameters)
{
    float fFresnel;

    if (!g_pAppBase->GetVirtualMachine()->StackPopFloat(&fFresnel))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanFresnel(fFresnel);
    return 0;
}

// PC 0x0048AC60
int CVirtualMachineCommands::ExecuteCommandGetOceanHeight(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fHeight = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanPlaneHeight();
    if (!pVirtualMachine->StackPushFloat(fHeight))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048ACB0
int CVirtualMachineCommands::ExecuteCommandSetOceanHeight(int nCommandId, int nParameters)
{
    float fHeight;

    if (!g_pAppBase->GetVirtualMachine()->StackPopFloat(&fHeight))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanPlaneHeight(fHeight);
    return 0;
}

// PC 0x0048AD00
int CVirtualMachineCommands::ExecuteCommandGetOceanWaveClip(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vClip(0.0f, 0.0f, 0.0f);
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanClip(vClip.m_fX, vClip.m_fY);
    if (!pVirtualMachine->StackPushVector(vClip))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048AD80
int CVirtualMachineCommands::ExecuteCommandSetOceanWaveClip(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNear;
    float fFar;

    if (!pVirtualMachine->StackPopFloat(&fNear))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fFar))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanClip(fNear, fFar);
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0048ADF0
int CVirtualMachineCommands::ExecuteCommandGetOceanWaveHeight(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;
    float fValue;

    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fWave1, fWave2, fWave3, fWave4);
    switch (nWave)
    {
        case 0:
            fValue = fWave1;
            break;
        case 1:
            fValue = fWave2;
            break;
        case 2:
            fValue = fWave3;
            break;
        case 3:
            fValue = fWave4;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to GetOceanWaveHeight scripting command");
            fValue = 0.0f;
            break;
    }
    if (!pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//

// PC 0x0048AEE0
int CVirtualMachineCommands::ExecuteCommandSetOceanWaveHeight(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fHeight;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fWave1, fWave2, fWave3, fWave4);
    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fHeight))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nWave)
    {
        case 0:
            fWave1 = fHeight;
            break;
        case 1:
            fWave2 = fHeight;
            break;
        case 2:
            fWave3 = fHeight;
            break;
        case 3:
            fWave4 = fHeight;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to SetOceanWaveHeight scripting command");
            break;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveHeights(fWave1, fWave2, fWave3, fWave4);
    return 0;
}

//
//
//
//
//

// PC 0x0048AFF0
int CVirtualMachineCommands::ExecuteCommandGetOceanWaveOffset(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;
    float fValue;

    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fWave1, fWave2, fWave3, fWave4);
    switch (nWave)
    {
        case 0:
            fValue = fWave1;
            break;
        case 1:
            fValue = fWave2;
            break;
        case 2:
            fValue = fWave3;
            break;
        case 3:
            fValue = fWave4;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to GetOceanWaveOffsets scripting command");
            fValue = 0.0f;
            break;
    }
    if (!pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//

// PC 0x0048B0E0
int CVirtualMachineCommands::ExecuteCommandSetOceanWaveOffset(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fOffset;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fWave1, fWave2, fWave3, fWave4);
    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fOffset))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nWave)
    {
        case 0:
            fWave1 = fOffset;
            break;
        case 1:
            fWave2 = fOffset;
            break;
        case 2:
            fWave3 = fOffset;
            break;
        case 3:
            fWave4 = fOffset;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to SetOceanWaveOffset scripting command");
            break;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveOffsets(fWave1, fWave2, fWave3, fWave4);
    return 0;
}

// PC 0x0048B1F0
int CVirtualMachineCommands::ExecuteCommandSetOnClickedDeadTime(int nCommandId, int nParameters)
{
    int nMilliseconds;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nMilliseconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetAIMaster()->SetOnClickDeadTime(nMilliseconds);
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0048B230
int CVirtualMachineCommands::ExecuteCommandGetOceanWaveFreq(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;
    float fValue;

    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fWave1, fWave2, fWave3, fWave4);
    switch (nWave)
    {
        case 0:
            fValue = fWave1;
            break;
        case 1:
            fValue = fWave2;
            break;
        case 2:
            fValue = fWave3;
            break;
        case 3:
            fValue = fWave4;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to GetOceanWaveFreqs scripting command");
            fValue = 0.0f;
            break;
    }
    if (!pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//

// PC 0x0048B320
int CVirtualMachineCommands::ExecuteCommandSetOceanWaveFreq(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fFreq;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fWave1, fWave2, fWave3, fWave4);
    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fFreq))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nWave)
    {
        case 0:
            fWave1 = fFreq;
            break;
        case 1:
            fWave2 = fFreq;
            break;
        case 2:
            fWave3 = fFreq;
            break;
        case 3:
            fWave4 = fFreq;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to SetOceanWaveFreq scripting command");
            break;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveFreqs(fWave1, fWave2, fWave3, fWave4);
    return 0;
}

//
//
//
//
//

// PC 0x0048B430
int CVirtualMachineCommands::ExecuteCommandGetOceanWaveDirX(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;
    float fValue;

    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fWave1, fWave2, fWave3, fWave4);
    switch (nWave)
    {
        case 0:
            fValue = fWave1;
            break;
        case 1:
            fValue = fWave2;
            break;
        case 2:
            fValue = fWave3;
            break;
        case 3:
            fValue = fWave4;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to GetOceanWaveDirX scripting command");
            fValue = 0.0f;
            break;
    }
    if (!pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//

// PC 0x0048B520
int CVirtualMachineCommands::ExecuteCommandSetOceanWaveDirX(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fDirX;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirX(fWave1, fWave2, fWave3, fWave4);
    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fDirX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nWave)
    {
        case 0:
            fWave1 = fDirX;
            break;
        case 1:
            fWave2 = fDirX;
            break;
        case 2:
            fWave3 = fDirX;
            break;
        case 3:
            fWave4 = fDirX;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to SetOceanWaveDirX scripting command");
            break;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirX(fWave1, fWave2, fWave3, fWave4);
    return 0;
}

//
//
//
//
//

// PC 0x0048B630
int CVirtualMachineCommands::ExecuteCommandGetOceanWaveDirY(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;
    float fValue;

    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fWave1, fWave2, fWave3, fWave4);
    switch (nWave)
    {
        case 0:
            fValue = fWave1;
            break;
        case 1:
            fValue = fWave2;
            break;
        case 2:
            fValue = fWave3;
            break;
        case 3:
            fValue = fWave4;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to GetOceanWaveDirY scripting command");
            fValue = 0.0f;
            break;
    }
    if (!pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//

// PC 0x0048B720
int CVirtualMachineCommands::ExecuteCommandSetOceanWaveDirY(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWave;
    float fDirY;
    float fWave1;
    float fWave2;
    float fWave3;
    float fWave4;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fWave1, fWave2, fWave3, fWave4);
    if (!pVirtualMachine->StackPopInteger(&nWave))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fDirY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nWave)
    {
        case 0:
            fWave1 = fDirY;
            break;
        case 1:
            fWave2 = fDirY;
            break;
        case 2:
            fWave3 = fDirY;
            break;
        case 3:
            fWave4 = fDirY;
            break;
        default:
            EXOWARNING(nWave < 4, "Invalid wave passed in to SetOceanWaveDirY scripting command");
            break;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->SetOceanWaveDirY(fWave1, fWave2, fWave3, fWave4);
    return 0;
}

// PC 0x0048B830
int CVirtualMachineCommands::ExecuteCommandGetPixelFlareThresholdColour(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fRed;
    float fGreen;
    float fBlue;
    float fMaxScale;
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&fRed, &fGreen, &fBlue, &fMaxScale);
    Vector vColour(fRed, fGreen, fBlue);
    if (!pVirtualMachine->StackPushVector(vColour))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048B8C0
int CVirtualMachineCommands::ExecuteCommandSetPixelFlareThresholdColour(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vColour(0.0f, 0.0f, 0.0f);
    float fMaxScale;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&vColour.m_fX, &vColour.m_fY, &vColour.m_fZ, &fMaxScale);
    if (!pVirtualMachine->StackPopVector(&vColour))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetPixelFlareThreshhold(vColour.m_fX, vColour.m_fY, vColour.m_fZ, fMaxScale);
    return 0;
}

// PC 0x0048B980
int CVirtualMachineCommands::ExecuteCommandGetPixelFlareThresholdMaxScale(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fRed;
    float fGreen;
    float fBlue;
    float fMaxScale;
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&fRed, &fGreen, &fBlue, &fMaxScale);
    if (!pVirtualMachine->StackPushFloat(fMaxScale))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048B9E0
int CVirtualMachineCommands::ExecuteCommandSetPixelFlareThresholdMaxScale(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vColour(0.0f, 0.0f, 0.0f);
    float fMaxScale;

    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&vColour.m_fX, &vColour.m_fY, &vColour.m_fZ, &fMaxScale);
    if (!pVirtualMachine->StackPopFloat(&fMaxScale))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->SetPixelFlareThreshhold(vColour.m_fX, vColour.m_fY, vColour.m_fZ, fMaxScale);
    return 0;
}

// PC 0x0048BAA0
int CVirtualMachineCommands::ExecuteCommandSetSaturation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vColor(0.0f, 0.0f, 0.0f);
    float fSaturation;

    if (!pVirtualMachine->StackPopVector(&vColor) || !pVirtualMachine->StackPopFloat(&fSaturation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->SetGlobalSaturation(vColor, fSaturation);
    return 0;
}

// PC 0x0048BB20
int CVirtualMachineCommands::ExecuteCommandGetWindDirection(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushVector(AurGetGlobalWind()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048BB70
int CVirtualMachineCommands::ExecuteCommandSetWindDirection(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vDirection(0.0f, 0.0f, 0.0f);

    if (!pVirtualMachine->StackPopVector(&vDirection))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    AurSetGlobalWind(vDirection);
    return 0;
}

// PC 0x0048BBE0
int CVirtualMachineCommands::ExecuteCommandGetWindVariation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPushVector(AurGetGlobalWindVariation()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048BC30
int CVirtualMachineCommands::ExecuteCommandSetWindVariation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fPitch;
    float fYaw;

    if (!pVirtualMachine->StackPopFloat(&fPitch))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fYaw))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    AurSetGlobalWindVariation(fYaw, fPitch);
    return 0;
}

// PC 0x0048BC90
int CVirtualMachineCommands::ExecuteCommandAnimateAccumulationRatio(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_ACCUMULATION_RATIO, fNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048BD60
int CVirtualMachineCommands::ExecuteCommandAnimateBrightening(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sAmpFile;
    float fTime;

    if (!pVirtualMachine->StackPopString(&sAmpFile) || !pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fBlendTime = fTime;
    CResRef cAmpFile(sAmpFile);
    if (!pVirtualMachine->StackPushInteger(CAmpEffect::Create(cAmpFile, fBlendTime)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048BE50
int CVirtualMachineCommands::ExecuteCommandAnimateFogColour(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fZ))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_FOG_COLOUR, vNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048BF50
int CVirtualMachineCommands::ExecuteCommandAnimateFogNear(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_FOG_NEAR, fNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048C020
int CVirtualMachineCommands::ExecuteCommandAnimateFogFar(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_FOG_FAR, fNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048C0F0
int CVirtualMachineCommands::ExecuteCommandAnimateOceanFresnel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_FRESNEL, fNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048C1C0
int CVirtualMachineCommands::ExecuteCommandAnimateOceanHeight(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_HEIGHT, fNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048C290
int CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveClip(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    vNewValue.m_fZ = 0.0f;
    CEngineAnimation* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_OCEAN_WAVE_CLIP, vNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048C390
int CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveHeight(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewWave1;
    float fNewWave2;
    float fNewWave3;
    float fNewWave4;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewWave1))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave2))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave3))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave4))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pWave1 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_1, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave2 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_2, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave3 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_3, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave4 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_4, fNewWave1, fTime, nBlendType);
    pWave1->AddToCurrentArea();
    pWave2->AddToCurrentArea();
    pWave3->AddToCurrentArea();
    pWave4->AddToCurrentArea();
    return 0;
}

// PC 0x0048C560
int CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveOffset(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewWave1;
    float fNewWave2;
    float fNewWave3;
    float fNewWave4;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewWave1))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave2))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave3))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave4))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pWave1 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_1, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave2 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_2, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave3 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_3, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave4 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_4, fNewWave1, fTime, nBlendType);
    pWave1->AddToCurrentArea();
    pWave2->AddToCurrentArea();
    pWave3->AddToCurrentArea();
    pWave4->AddToCurrentArea();
    return 0;
}

// PC 0x0048C730
int CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveFreq(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewWave1;
    float fNewWave2;
    float fNewWave3;
    float fNewWave4;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewWave1))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave2))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave3))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave4))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pWave1 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_1, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave2 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_2, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave3 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_3, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave4 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_4, fNewWave1, fTime, nBlendType);
    pWave1->AddToCurrentArea();
    pWave2->AddToCurrentArea();
    pWave3->AddToCurrentArea();
    pWave4->AddToCurrentArea();
    return 0;
}

// PC 0x0048C900
int CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveDirX(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewWave1;
    float fNewWave2;
    float fNewWave3;
    float fNewWave4;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewWave1))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave2))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave3))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave4))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pWave1 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_1, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave2 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_2, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave3 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_3, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave4 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_4, fNewWave1, fTime, nBlendType);
    pWave1->AddToCurrentArea();
    pWave2->AddToCurrentArea();
    pWave3->AddToCurrentArea();
    pWave4->AddToCurrentArea();
    return 0;
}

// PC 0x0048CAD0
int CVirtualMachineCommands::ExecuteCommandAnimateOceanWaveDirY(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fNewWave1;
    float fNewWave2;
    float fNewWave3;
    float fNewWave4;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fNewWave1))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave2))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave3))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fNewWave4))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pWave1 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_1, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave2 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_2, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave3 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_3, fNewWave1, fTime, nBlendType);
    CEngineAnimation* pWave4 = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_4, fNewWave1, fTime, nBlendType);
    pWave1->AddToCurrentArea();
    pWave2->AddToCurrentArea();
    pWave3->AddToCurrentArea();
    pWave4->AddToCurrentArea();
    return 0;
}

// PC 0x0048CCA0
int CVirtualMachineCommands::ExecuteCommandAnimatePixelFlareThreshold(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vThreshold;
    float fMaxScale;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&vThreshold.m_fX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vThreshold.m_fY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vThreshold.m_fZ))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fMaxScale))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pThreshold = new CAnimateVector(ENGINEANIMATION_TYPE_PIXEL_FLARE_THRESHOLD, vThreshold, fTime, nBlendType);
    CEngineAnimation* pMaxScale = new CAnimateFloat(ENGINEANIMATION_TYPE_PIXEL_FLARE_MAX_SCALE, fMaxScale, fTime, nBlendType);
    pThreshold->AddToCurrentArea();
    pMaxScale->AddToCurrentArea();
    return 0;
}

// PC 0x0048CE00
int CVirtualMachineCommands::ExecuteCommandAnimateRestoreRoomDefaults(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fTime;
    int nBlendType;
    Vector vCurrent;
    Vector vValue;
    float fValue;
    float fCurrent1;
    float fCurrent2;
    float fCurrent3;
    float fCurrent4;

    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoomIndex(CCheckArea::m_vCurrentCheckPosition);
    if (nRoom != -1)
    {
        CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(nRoom);

        vValue = pRoom->m_vFogColour;
        vCurrent = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogColor();
        if (!equal(vValue, vCurrent))
        {
            CAnimateVector* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_FOG_COLOUR, vValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        fValue = pRoom->GetFogNear();
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetFogRange(fCurrent1, fCurrent2);
        if (fValue != fCurrent1)
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_FOG_NEAR, fValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        fValue = pRoom->GetFogFar();
        if (fValue != fCurrent2)
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_FOG_FAR, fValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        fValue = pRoom->GetOceanFresnel();
        fCurrent1 = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanFresnel();
        if (fValue != fCurrent1)
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_FRESNEL, fValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        fValue = pRoom->GetOceanHeight();
        fCurrent1 = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanPlaneHeight();
        if (fValue != fCurrent1)
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_HEIGHT, fValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        vValue.m_fX = pRoom->GetOceanClipNear();
        vValue.m_fY = pRoom->GetOceanClipFar();
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanClip(vCurrent.m_fX, vCurrent.m_fY);
        if (vValue.m_fX != vCurrent.m_fX || vValue.m_fY != vCurrent.m_fY)
        {
            CAnimateVector* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_OCEAN_WAVE_CLIP, vValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveHeights(fCurrent1, fCurrent2, fCurrent3, fCurrent4);
        if (fCurrent1 != pRoom->m_afOceanWaveHeight[0])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_1, pRoom->m_afOceanWaveHeight[0], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent2 != pRoom->m_afOceanWaveHeight[1])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_2, pRoom->m_afOceanWaveHeight[1], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent3 != pRoom->m_afOceanWaveHeight[2])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_3, pRoom->m_afOceanWaveHeight[2], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent4 != pRoom->m_afOceanWaveHeight[3])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_HEIGHT_4, pRoom->m_afOceanWaveHeight[3], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveOffsets(fCurrent1, fCurrent2, fCurrent3, fCurrent4);
        if (fCurrent1 != pRoom->m_afOceanWaveOffset[0])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_1, pRoom->m_afOceanWaveOffset[0], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent2 != pRoom->m_afOceanWaveOffset[1])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_2, pRoom->m_afOceanWaveOffset[1], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent3 != pRoom->m_afOceanWaveOffset[2])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_3, pRoom->m_afOceanWaveOffset[2], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent4 != pRoom->m_afOceanWaveOffset[3])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_OFFSET_4, pRoom->m_afOceanWaveOffset[3], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveFreqs(fCurrent1, fCurrent2, fCurrent3, fCurrent4);
        if (fCurrent1 != pRoom->m_afOceanWaveFreq[0])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_1, pRoom->m_afOceanWaveFreq[0], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent2 != pRoom->m_afOceanWaveFreq[1])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_2, pRoom->m_afOceanWaveFreq[1], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent3 != pRoom->m_afOceanWaveFreq[2])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_3, pRoom->m_afOceanWaveFreq[2], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent4 != pRoom->m_afOceanWaveFreq[3])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_FREQ_4, pRoom->m_afOceanWaveFreq[3], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fCurrent1, fCurrent2, fCurrent3, fCurrent4);
        if (fCurrent1 != pRoom->m_afOceanWaveDirX[0])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_1, pRoom->m_afOceanWaveDirX[0], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent2 != pRoom->m_afOceanWaveDirX[1])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_2, pRoom->m_afOceanWaveDirX[1], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent3 != pRoom->m_afOceanWaveDirX[2])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_3, pRoom->m_afOceanWaveDirX[2], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent4 != pRoom->m_afOceanWaveDirX[3])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_X_4, pRoom->m_afOceanWaveDirX[3], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetOceanWaveDirY(fCurrent1, fCurrent2, fCurrent3, fCurrent4);
        if (fCurrent1 != pRoom->m_afOceanWaveDirY[0])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_1, pRoom->m_afOceanWaveDirY[0], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent2 != pRoom->m_afOceanWaveDirY[1])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_2, pRoom->m_afOceanWaveDirY[1], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent3 != pRoom->m_afOceanWaveDirY[2])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_3, pRoom->m_afOceanWaveDirY[2], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fCurrent4 != pRoom->m_afOceanWaveDirY[3])
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_OCEAN_WAVE_DIR_Y_4, pRoom->m_afOceanWaveDirY[3], fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        vValue = pRoom->m_vPixelFlareThreshold;
        fValue = pRoom->m_fPixelFlareThresholdAlpha;
        g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->GetRenderOptions()->GetPixelFlareThreshhold(&vCurrent.m_fX, &vCurrent.m_fY, &vCurrent.m_fZ, &fCurrent1);
        if (!equal(vValue, vCurrent))
        {
            CAnimateVector* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_PIXEL_FLARE_THRESHOLD, vValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
        if (fValue != fCurrent1)
        {
            CAnimateFloat* pAnimation = new CAnimateFloat(ENGINEANIMATION_TYPE_PIXEL_FLARE_MAX_SCALE, fValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        vValue = pRoom->m_vWindDirection;
        vCurrent = AurGetGlobalWind();
        if (!equal(vValue, vCurrent))
        {
            CAnimateVector* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_WIND_DIRECTION, vValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }

        fValue = pRoom->GetWindVariation();
        float fMaximumDeviation = pRoom->GetWindMaximumDeviation();
        vCurrent = AurGetGlobalWindVariation();
        if (fValue != vCurrent.m_fX || fMaximumDeviation != vCurrent.m_fY)
        {
            CAnimateVector* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_WIND_VARIATION, vValue, fTime, nBlendType);
            pAnimation->AddToCurrentArea();
        }
    }
    return 0;
}

// PC 0x0049EA30
int CVirtualMachineCommands::ExecuteCommandAnimateSaturation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fSaturation;
    float fTime;

    if (!pVirtualMachine->StackPopFloat(&fSaturation) ||
        !pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    Vector vColor(0.0f, 0.0f, 0.0f);
    float fCurrentSaturation;
    AurGetSaturationParams(&vColor, &fCurrentSaturation);
    g_pAppBase->m_cInterpManager.AddOrReplace(new CInterpNode<float, void>(fCurrentSaturation, fSaturation, fTime, FadeSaturation, NULL, NULL));
    return 0;
}

// PC 0x0048DBD0
int CVirtualMachineCommands::ExecuteCommandAnimateWindDirection(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fZ))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_WIND_DIRECTION, vNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048DCD0
int CVirtualMachineCommands::ExecuteCommandAnimateWindVariation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vNewValue;
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vNewValue.m_fY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CEngineAnimation* pAnimation = new CAnimateVector(ENGINEANIMATION_TYPE_WIND_VARIATION, vNewValue, fTime, nBlendType);
    pAnimation->AddToCurrentArea();
    return 0;
}

// PC 0x0048DDC0
int CVirtualMachineCommands::ExecuteCommandGiveGoldToPlayer(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nGold;
    BOOL bShowFloaty = FALSE;

    if (!pVirtualMachine->StackPopInteger(&nGold))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1 && !pVirtualMachine->StackPopInteger(&bShowFloaty))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nGold > 0)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            pPlayer->AddMoney(nGold, bShowFloaty);
        }
    }
    return 0;
}

// PC 0x0048DE40
int CVirtualMachineCommands::ExecuteCommandActivateHenchman(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchman;
    OBJECT_ID oidSpawnAt;
    BOOL bLineOfSight;
    int nHenchmanSubtype = 0;
    Vector vPosition;
    Vector vOrientation;

    if (!pVirtualMachine->StackPopInteger(&nHenchman))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopObject(&oidSpawnAt))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bLineOfSight))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters == 4 && !pVirtualMachine->StackPopInteger(&nHenchmanSubtype))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->ActivateHenchman(nHenchman, nHenchmanSubtype, vPosition, vOrientation, bLineOfSight, oidSpawnAt);
    return 0;
}

// PC 0x0048DF20
int CVirtualMachineCommands::ExecuteCommandDeactivateHenchman(int nCommandId, int nParameters)
{
    int nHenchmanId;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->DeactivateHenchman(nHenchmanId);
    return 0;
}

// Dead code: not in the PC executable
void runscript(char* sArguments)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        CExoString sScript;
        char szScript[256];
        if (sscanf(sArguments, "%255s %d", szScript, &g_nRunScriptVar) > 0)
        {
            sScript = szScript;
            g_pAppBase->GetVirtualMachine()->RunScript(&sScript, pPlayer->GetId().GetId(), TRUE);
        }
    }
}

// Dead code: not in the PC executable
int CVirtualMachineCommands::ExecuteCommandDeactivateAllHenchmen(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->GetPlayerCreature()->DeactivateAllHenchmen();
    return 0;
}

// PC 0x0048DF70
int CVirtualMachineCommands::ExecuteCommandGetHenchmanState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nState = 0;
    int nHenchmanId;
    int nHenchmanSubtype = 0;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters == 2 && !pVirtualMachine->StackPopInteger(&nHenchmanSubtype))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        nState = pPlayer->GetHenchmanState(nHenchmanId, nHenchmanSubtype);
    }
    if (!pVirtualMachine->StackPushInteger(nState))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048E000
int CVirtualMachineCommands::ExecuteCommandSetHenchmanState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchmanId;
    int nState;
    int nHenchmanSubtype = 0;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters == 3 && !pVirtualMachine->StackPopInteger(&nHenchmanSubtype))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->SetHenchmanState(nHenchmanId, nHenchmanSubtype, nState);
    }
    return 0;
}

// PC 0x0048E090
int CVirtualMachineCommands::ExecuteCommandSetHenchmanLevel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchmanId;
    int nLevel;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nLevel))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->SetHenchmanLevel(nHenchmanId, nLevel, TRUE);
    }
    return 0;
}

// PC 0x0048E100
int CVirtualMachineCommands::ExecuteCommandGetHenchmanLevel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nLevel = -1;
    int nHenchmanId;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        nLevel = pPlayer->GetHenchmanLevel(nHenchmanId);
    }
    if (!pVirtualMachine->StackPushInteger(nLevel))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048E170
int CVirtualMachineCommands::ExecuteCommandSetHealth(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nHealth;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nHealth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetHealthBase(nHealth);
        pCreature->SetHealth(nHealth, TRUE);
    }
    return 0;
}

// PC 0x0048E200
int CVirtualMachineCommands::ExecuteCommandSetChi(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nChi;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nChi))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetChiBase(nChi);
        pCreature->SetChi(nChi, TRUE);
    }
    return 0;
}

// PC 0x0048E290
int CVirtualMachineCommands::ExecuteCommandSetHenchmanAppearance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nAppearance;
    int nHenchmanId;

    if (!pVirtualMachine->StackPopInteger(&nAppearance))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        nHenchmanId = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetCurrentHenchman();
    }
    CCreature* pHenchman = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetHenchmanObject(nHenchmanId);
    if (pHenchman != NULL && pHenchman->IsActive())
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetHenchmanAppearance(nHenchmanId, nAppearance);
        if (pHenchman->IsActive())
        {
            pHenchman->Transform(nAppearance, -1);
            pHenchman->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->PlayAnimation("pause", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f);
        }
    }
    return 0;
}

// PC 0x0048E3B0
int CVirtualMachineCommands::ExecuteCommandSetHenchmanCombatMode(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchmanId;
    int nCombatMode;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nCombatMode))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->SetHenchmanCombatMode(nHenchmanId, nCombatMode);
    }
    return 0;
}

// PC 0x0048E420
int CVirtualMachineCommands::ExecuteCommandSetHenchmanFollowPlayer(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchman;
    BOOL bFollow;

    if (!pVirtualMachine->StackPopInteger(&nHenchman))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bFollow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->SetHenchmanFollowPlayer(nHenchman, bFollow);
    }
    return 0;
}

// PC 0x0048E490
int CVirtualMachineCommands::ExecuteCommandSetHenchmanPortraitType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchmanId;
    int nType;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->SetHenchmanPortraitType(nHenchmanId, nType);
    }
    return 0;
}

// PC 0x0048E500
int CVirtualMachineCommands::ExecuteCommandSetIgnoreCombatEndTransition(int nCommandId, int nParameters)
{
    BOOL bIgnore;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bIgnore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->m_bIgnoreCombatEndTransition = bIgnore;
    }
    return 0;
}

// PC 0x0048E550
int CVirtualMachineCommands::ExecuteCommandGiveXPToPlayer(int nCommandId, int nParameters)
{
    int nXPAmount;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nXPAmount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nXPAmount > 0)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            pPlayer->AddCurrentExperience(nXPAmount, COMBATLOG_MESSAGE_SCRIPT_EXPERIENCE);
        }
    }
    return 0;
}

// PC 0x0048E5A0
int CVirtualMachineCommands::ExecuteCommandInsertString(int nCommandId, int nParameters)
{
    CExoString sString;
    CExoString sDestination;
    int nPosition;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sDestination))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sDestination.Insert(sString, nPosition);
    if (!pVirtualMachine->StackPushString(sDestination))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048E6D0
int CVirtualMachineCommands::ExecuteCommandIntToFloat(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nInteger;

    if (!pVirtualMachine->StackPopInteger(&nInteger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fValue = (float)nInteger;
    if (!pVirtualMachine->StackPushFloat(fValue))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048E720
int CVirtualMachineCommands::ExecuteCommandIntToHexString(int nCommandId, int nParameters)
{
    CExoString sHexString;
    int nInteger;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopInteger(&nInteger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sHexString.Format("0x%08x", nInteger);
    if (!pVirtualMachine->StackPushString(sHexString))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048E800
int CVirtualMachineCommands::ExecuteCommandIntToString(int nCommandId, int nParameters)
{
    CExoString sString;
    int nInteger;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopInteger(&nInteger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    sString = nInteger;
    if (!pVirtualMachine->StackPushString(sString))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048E8F0
int CVirtualMachineCommands::ExecuteCommandIsCreatureInViewVolume(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pLocation;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    BOOL bInView;
    if (pCreature != NULL && pCreature->GetAnimBase() != NULL && pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY) != NULL)
    {
        bInView = pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->CheckPositionInView(pLocation->m_vPosition, g_pAppBase->GetCampaign()->GetCamera());
    }
    else
    {
        bInView = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->CheckPositionInView(pLocation->m_vPosition, g_pAppBase->GetCampaign()->GetCamera());
    }
    if (!pVirtualMachine->StackPushInteger(bInView))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048E9F0
int CVirtualMachineCommands::ExecuteCommandIsEffectValid(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bValid = TRUE;
    if (pEffect == NULL || pEffect->GetType() == CEffectListHandler::EFFECT_INVALIDEFFECT || !pEffect->m_bExpose)
    {
        bValid = FALSE;
    }
    if ((pEffect->m_nSubType & CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_INSTANTANEOUS &&
        (pEffect->m_nSubType & CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_PERMANENT &&
        (pEffect->m_nSubType & CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_EQUIPPED &&
        (pEffect->m_nSubType & CGameEffect::DURATION_MASK) != CGameEffect::DURATION_TYPE_INNATE &&
        !pEffect->IsTemporaryDuration())
    {
        bValid = FALSE;
    }
    if (!pVirtualMachine->StackPushInteger(bValid))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return 0;
}

// PC 0x0048EAC0
int CVirtualMachineCommands::ExecuteCommandIsItemPossessedBy(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPossessed = FALSE;
    OBJECT_ID oidCreature;
    int nItemID;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nItemID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL)
    {
        bPossessed = pObject->GetCGameObject_Inventory()->FindItem(nItemID, NULL) != FALSE;
    }
    if (!pVirtualMachine->StackPushInteger(bPossessed))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048EB60
int CVirtualMachineCommands::ExecuteCommandLoadAMPFile(int nCommandId, int nParameters)
{
    CExoString sFile;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sFile))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CResRef cResRef(sFile);
    if (!pVirtualMachine->StackPushInteger(CAmpEffect::Create(cResRef, 0.0f)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004A0270
int CVirtualMachineCommands::ExecuteCommandLoadTaskGroup(int nCommandId, int nParameters)
{
    CExoString sQuest;
    BOOL bAdded = FALSE;
    CResRef cQuest;
    BOOL bResult = FALSE;
    BOOL bNewQuest = FALSE;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nTaskGroup;

    if (!pVirtualMachine->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTaskGroup))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bReset = FALSE;
    if (nCommandId == COMMAND_RESET_TASK_GROUP)
    {
        bReset = TRUE;
    }
    cQuest = sQuest;
    if (g_pAppBase->GetCampaign() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CJournal* pJournal = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetJournal();
        if (pJournal != NULL)
        {
            CQuest* pQuest = pJournal->GetQuestByResRef(cQuest);
            BOOL bFailed = FALSE;
            if (pQuest == NULL)
            {
                pQuest = pJournal->AddQuest(cQuest);
                if (pQuest == NULL)
                {
                    CExoString sError;
                    sError.Format("ExecuteCommandLoadTaskGroup(): Failed to add quest '%s'\n", sQuest.CStr());
                    EXOWARNING(FALSE, sError.CStr());
                    bFailed = TRUE;
                }
                else
                {
                    pQuest->m_bActive = TRUE;
                    bAdded = TRUE;
                    bNewQuest = TRUE;
                    CFloatyText cFloaty;
                    cFloaty.m_pObject = g_pAppBase->GetCampaign()->GetPlayerCreature();
                    cFloaty.m_fDuration = 2.0f;
                    cFloaty.m_fStartHeight = 1.8f;
                    cFloaty.m_fEndHeight = 1.8f;
                    cFloaty.SetText(TLK_STRREF_JOURNAL_UPDATED);
                    CFloatyManager().AddElementFireAndForget(cFloaty);
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS) != NULL)
                    {
                        g_pAppBase->GetGuiManager()->GetPlayerStatus()->AddStatus(PLAYER_STATUS_JOURNAL_UPDATED, 0.0f, 0);
                    }
                }
            }
            if (!bFailed)
            {
                if (bReset)
                {
                    for (int nGroup = 0; nGroup < pQuest->m_lstTaskGroups.num; nGroup++)
                    {
                        CTaskGroup* pGroup = pQuest->GetTaskGroup(nGroup);
                        if (pGroup != NULL)
                        {
                            pGroup->SetActive(FALSE);
                        }
                    }
                    if (!bAdded)
                    {
                        pQuest->m_bActive = TRUE;
                        CFloatyText cFloaty;
                        cFloaty.m_pObject = g_pAppBase->GetCampaign()->GetPlayerCreature();
                        cFloaty.m_fDuration = 2.0f;
                        cFloaty.m_fStartHeight = 1.8f;
                        cFloaty.m_fEndHeight = 1.8f;
                        cFloaty.SetText(TLK_STRREF_JOURNAL_UPDATED);
                        CFloatyManager().AddElementFireAndForget(cFloaty);
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS) != NULL)
                        {
                            g_pAppBase->GetGuiManager()->GetPlayerStatus()->AddStatus(PLAYER_STATUS_JOURNAL_UPDATED, 0.0f, 0);
                        }
                    }
                }
                BOOL bGroupActive = FALSE;
                if (!bNewQuest)
                {
                    for (int nGroup = 0; !bGroupActive && nGroup < pQuest->m_lstTaskGroups.num; nGroup++)
                    {
                        CTaskGroup* pGroup = pQuest->GetTaskGroup(nGroup);
                        bGroupActive = bGroupActive || (pGroup != NULL && pGroup->m_bActive);
                    }
                }
                CTaskGroup* pTaskGroup;
                if (!bGroupActive && (pTaskGroup = pQuest->GetTaskGroupByIdentifier(nTaskGroup)) != NULL)
                {
                    pTaskGroup->SetActive(TRUE);
                    bResult = TRUE;
                }
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048EC30
int CVirtualMachineCommands::ExecuteCommandLocation(int nCommandId, int nParameters)
{
    Vector vPosition;
    CScriptLocation cLocation;
    OBJECT_ID oidArea;
    float fOrientation;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidArea) || !pVirtualMachine->StackPopVector(&vPosition) || !pVirtualMachine->StackPopFloat(&fOrientation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cLocation.m_oidArea = oidArea;
    cLocation.m_vPosition = vPosition;
    cLocation.m_vOrientation = normalize(Vector((float)cos(fOrientation * DEGREES_TO_RADIANS), (float)sin(fOrientation * DEGREES_TO_RADIANS), 0.0f));
    if (!pVirtualMachine->StackPushEngineStructure(STRUCTURE_LOCATION, &cLocation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048EDA0
int CVirtualMachineCommands::ExecuteCommandLocationAccess(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptLocation* pLocation;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bSuccess = TRUE;
    switch (nCommandId)
    {
    case COMMAND_GET_POSITION_FROM_LOCATION:
        bSuccess = pVirtualMachine->StackPushVector(pLocation->m_vPosition);
        break;
    case COMMAND_GET_FACING_FROM_LOCATION:
        {
            float fFacing = (float)atan2(pLocation->m_vOrientation.m_fY, pLocation->m_vOrientation.m_fX) * RAD_TO_DEG;
            bSuccess = pVirtualMachine->StackPushFloat(fFacing);
        }
        break;
    }
    delete pLocation;
    return bSuccess ? 0 : VM_ERROR_STACK_OVERFLOW;
}

// PC 0x0048EE50
int CVirtualMachineCommands::ExecuteCommandLockCombatTarget(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = FALSE;
    OBJECT_ID oidCreature;
    OBJECT_ID oidTarget;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        if (pCreature->AsCPlayerCreature() != NULL)
        {
            CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
            if (pTarget != NULL && pCreature->GetMainCombatTarget() != oidTarget && pCreature->IsValidCombatTarget(pTarget))
            {
                pCreature->SetMainCombatTarget(oidTarget, TRUE);
                if (pCreature->AsCPlayerCreature()->GetCamTransitionManager()->GetCombatCamera() != NULL)
                {
                    CObjectId oidTarget2(oidTarget);
                    CObjectId oidTarget1(oidCreature);
                    CPlayerCreature* pPlayer = pCreature->AsCPlayerCreature();
                    pPlayer->GetCamTransitionManager()->GetCombatCamera()->SetTargets(oidTarget1, oidTarget2);
                }
                bResult = TRUE;
            }
            else
            {
                CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
                if (pObject != NULL && pObject->AsCArtPlaceable() != NULL && !pObject->AsCArtPlaceable()->GetUntargetable())
                {
                    pCreature->SetMainCombatTarget(oidTarget, TRUE);
                    if (pCreature->AsCPlayerCreature()->GetCamTransitionManager()->GetCombatCamera() != NULL)
                    {
                        CObjectId oidTarget2(oidTarget);
                        CObjectId oidTarget1(oidCreature);
                        CPlayerCreature* pPlayer = pCreature->AsCPlayerCreature();
                        pPlayer->GetCamTransitionManager()->GetCombatCamera()->SetTargets(oidTarget1, oidTarget2);
                    }
                    bResult = TRUE;
                }
                else
                {
                    bResult = FALSE;
                }
            }
        }
        else
        {
            bResult = pCreature->GetTargetingSystem()->LockTarget(oidTarget);
        }
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048F050
int CVirtualMachineCommands::ExecuteCommandLockCurrentHenchman(int nCommandId, int nParameters)
{
    BOOL bLock = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bLock))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->LockCurrentHenchman(bLock);
    return 0;
}

// PC 0x0048F0A0
int CVirtualMachineCommands::ExecuteCommandMapStyleToQuickBar(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStyle;
    int nSlot;

    if (!pVirtualMachine->StackPopInteger(&nStyle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSlot))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nSlot < STYLEMAPPING_NUM_SLOTS && nSlot >= 0)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer->GetHasStyle(nStyle))
        {
            pPlayer->m_cStyleMapping.m_anStyle[nSlot] = nStyle;
            if (g_pAppBase->GetGuiManager()->GetCombatStyleSelector() != NULL)
            {
                g_pAppBase->GetGuiManager()->AsWarriorsManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
            }
        }
    }
    return 0;
}

// PC 0x0048F150
int CVirtualMachineCommands::ExecuteCommandMath(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (nCommandId == COMMAND_ABS)
    {
        int nValue;
        if (!pVirtualMachine->StackPopInteger(&nValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pVirtualMachine->StackPushInteger(abs(nValue)))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    else
    {
        float fValue;
        float fExponent;
        float fResult = 0.0f;
        if (!pVirtualMachine->StackPopFloat(&fValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        switch (nCommandId)
        {
        case COMMAND_FABS:
            fResult = (float)fabs(fValue);
            break;
        case COMMAND_COS:
            fResult = (float)cos(fValue * DEGREES_TO_RADIANS);
            break;
        case COMMAND_SIN:
            fResult = (float)sin(fValue * DEGREES_TO_RADIANS);
            break;
        case COMMAND_TAN:
            fResult = (float)tan(fValue * DEGREES_TO_RADIANS);
            break;
        case COMMAND_ACOS:
            fResult = fabs(fValue) <= 1.0 ? (float)acos(fValue) * RAD_TO_DEG : 0.0f;
            break;
        case COMMAND_ASIN:
            fResult = fabs(fValue) <= 1.0 ? (float)asin(fValue) * RAD_TO_DEG : 0.0f;
            break;
        case COMMAND_ATAN:
            fResult = (float)atan(fValue) * RAD_TO_DEG;
            break;
        case COMMAND_LOG:
            fResult = fValue > 0.0f ? (float)log(fValue) : 0.0f;
            break;
        case COMMAND_POW:
            if (!pVirtualMachine->StackPopFloat(&fExponent))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            fResult = fValue != 0.0 || fExponent >= 0.0f ? (float)pow(fValue, fExponent) : 0.0f;
            break;
        case COMMAND_SQRT:
            fResult = fValue > 0.0f ? (float)sqrt(fValue) : 0.0f;
            break;
        }
        if (!pVirtualMachine->StackPushFloat(fResult))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    return 0;
}

// PC 0x0048F390
int CVirtualMachineCommands::ExecuteCommandMoviePause(int nCommandId, int nParameters)
{
    g_pAppBase->GetMoviePlayer()->PauseMovie();
    return 0;
}

// PC 0x0048F3B0
int CVirtualMachineCommands::ExecuteCommandMoviePlay(int nCommandId, int nParameters)
{
    CExoString sMovie;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sMovie))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sSecondMovie;
    if (nParameters > 1 && !g_pAppBase->GetVirtualMachine()->StackPopString(&sSecondMovie))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->PlayBlockingMovie(sMovie, sSecondMovie);
    return 0;
}

// PC 0x0048F4A0
int CVirtualMachineCommands::ExecuteCommandMovieStop(int nCommandId, int nParameters)
{
    g_pAppBase->GetMoviePlayer()->StopMovie();
    return 0;
}

// PC 0x0048F4C0
int CVirtualMachineCommands::ExecuteCommandObjectToString(int nCommandId, int nParameters)
{
    OBJECT_ID oidObject;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sObject;
    sObject.Format("%x", oidObject);
    if (!g_pAppBase->GetVirtualMachine()->StackPushString(sObject.CStr()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048F5C0
int CVirtualMachineCommands::ExecuteCommandOceanEnable(int nCommandId, int nParameters)
{
    int nState = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
    {
        Scene* pScene = (Scene*)g_pAppBase->GetCampaign()->GetActiveArea()->GetScene();
        bool bEnabled = (nState == 1);
        pScene->m_bOceanEnabled = bEnabled;
        if (nState == 1)
        {
            char cNoTexture = '\0';
            char cNoBumpMap = '\0';
            char cNoCubeMap = '\0';
            CBaseMaterial* pMaterial = new CBaseMaterial();
            int nRoom = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetRoom();
            CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(nRoom);
            pScene->SetOceanFresnel(pRoom->GetOceanFresnel());
            pScene->SetOceanPlaneHeight(pRoom->GetOceanHeight());
            pScene->SetOceanClip(pRoom->GetOceanClipNear(), pRoom->GetOceanClipFar());
            pScene->SetOceanTiling(pRoom->GetOceanTiling());

            pMaterial->SetTexture(0, &cNoTexture);
            char* sBumpMap = pRoom->m_cOceanBumpMap.GetResRefStr();
            if (sBumpMap != NULL && strstr(sBumpMap, "NULL") == NULL)
            {
                pMaterial->SetBumpMap(sBumpMap);
            }
            else
            {
                pMaterial->SetBumpMap(&cNoBumpMap);
            }
            char* sCubeMap = pRoom->m_cOceanCubeMap.GetResRefStr();
            if (sCubeMap != NULL && strstr(sCubeMap, "NULL") == NULL)
            {
                pMaterial->SetEnvMap(sCubeMap);
            }
            else
            {
                pMaterial->SetEnvMap(&cNoCubeMap);
            }
            pMaterial->m_vDecalMultiplier = pRoom->m_vOceanDiffuse;
            pMaterial->m_vAmbient = pRoom->m_vOceanAmbient;

            pScene->SetOceanWaveDirX(pRoom->m_afOceanWaveDirX[0], pRoom->m_afOceanWaveDirX[1], pRoom->m_afOceanWaveDirX[2], pRoom->m_afOceanWaveDirX[3]);
            pScene->SetOceanWaveDirY(pRoom->m_afOceanWaveDirY[0], pRoom->m_afOceanWaveDirY[1], pRoom->m_afOceanWaveDirY[2], pRoom->m_afOceanWaveDirY[3]);
            pScene->SetOceanWaveHeights(pRoom->m_afOceanWaveHeight[0], pRoom->m_afOceanWaveHeight[1], pRoom->m_afOceanWaveHeight[2], pRoom->m_afOceanWaveHeight[3]);
            pScene->SetOceanWaveFreqs(pRoom->m_afOceanWaveFreq[0], pRoom->m_afOceanWaveFreq[1], pRoom->m_afOceanWaveFreq[2], pRoom->m_afOceanWaveFreq[3]);
            pScene->SetOceanWaveOffsets(pRoom->m_afOceanWaveOffset[0], pRoom->m_afOceanWaveOffset[1], pRoom->m_afOceanWaveOffset[2], pRoom->m_afOceanWaveOffset[3]);
            pScene->SetOceanMaterial(pMaterial);
            pScene->SetOceanUVDir(pRoom->GetOceanUVDirY(),
                                  pRoom->m_fOceanUVDirX);
            pScene->m_fOceanUVSpeed = pRoom->GetOceanUVSpeed();
            pScene->SetOceanBounds(pRoom->m_vOceanMinimum, pRoom->m_vOceanMaximum);
        }
        g_pAppBase->GetCampaign()->GetActiveArea()->m_bOceanOverride = TRUE;
    }
    return 0;
}

// PC 0x0048F900
int CVirtualMachineCommands::ExecuteCommandOpenStore(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nBuyModifier = 100;
    int nSellModifier = 100;
    OBJECT_ID oidStore;

    if (!pVirtualMachine->StackPopObject(&oidStore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters == 3)
    {
        if (!pVirtualMachine->StackPopInteger(&nBuyModifier) || !pVirtualMachine->StackPopInteger(&nSellModifier))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidStore);
    if (pObject != NULL && pObject->AsCStore() != NULL)
    {
        if (nBuyModifier > 0)
        {
            pObject->AsCStore()->m_fMarkUp = nBuyModifier * 0.01f;
        }
        if (nSellModifier > 0)
        {
            pObject->AsCStore()->m_fMarkDown = nSellModifier * 0.01f;
        }
        pObject->AsCStore()->OpenStore();
    }
    return 0;
}

// PC 0x0048F9F0
int CVirtualMachineCommands::ExecuteCommandOverrideBodyMaterial(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nMaterialID;

    if (!pVirtualMachine->StackPopObject(&oidCreature) || !pVirtualMachine->StackPopInteger(&nMaterialID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nResult = 0;
    if (g_pAppBase->GetCampaign() != NULL)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL)
        {
            nResult = pCreature->SetOverrideBodyMaterial(nMaterialID);
        }
    }
    if (!pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048FA80
int CVirtualMachineCommands::ExecuteCommandOverrideHeadMaterial(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nMaterialID;

    if (!pVirtualMachine->StackPopObject(&oidCreature) || !pVirtualMachine->StackPopInteger(&nMaterialID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nResult = 0;
    if (g_pAppBase->GetCampaign() != NULL)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL)
        {
            nResult = pCreature->SetOverrideHeadMaterial(nMaterialID);
        }
    }
    if (!pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandMoviePlayBlocking(int nCommandId, int nParameters)
{
    CExoString sMovie;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sMovie))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sSecondMovie;
    if (nParameters > 1 && !g_pAppBase->GetVirtualMachine()->StackPopString(&sSecondMovie))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->PlayBlockingMovie(sMovie, sSecondMovie);
    return 0;
}

// PC 0x0048FB10
int CVirtualMachineCommands::ExecuteCommandSetIsInPOPBattle2(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bInBattle;

    if (!pVirtualMachine->StackPopInteger(&bInBattle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    BOOL bResult;
    if (g_pAppBase != NULL)
    {
        g_pAppBase->m_bIsInPOPBattle2 = bInBattle;
        bResult = TRUE;
    }
    else
    {
        bResult = FALSE;
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0048FB70
int CVirtualMachineCommands::ExecuteCommandSetItemPrice(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidStore;
    int nItemID;
    int nPrice;

    if (pVirtualMachine->StackPopObject(&oidStore) &&
        pVirtualMachine->StackPopInteger(&nItemID) &&
        pVirtualMachine->StackPopInteger(&nPrice))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidStore);
        if (pObject != NULL && pObject->AsCStore() != NULL)
        {
            int nIndex;
            if (pObject->AsCStore()->GetCGameObject_Inventory()->FindItem(nItemID, &nIndex) && nCommandId == COMMAND_SET_ITEM_BUY_PRICE)
            {
                ((CPanelStore*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))->SetStoreItems();
            }
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x0048FC50
int CVirtualMachineCommands::ExecuteCommandSetLoadHintOverride(int nCommandId, int nParameters)
{
    int nHint;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nHint))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->m_nLoadHintOverride = nHint;
    return 0;
}

// PC 0x0048FC90
int CVirtualMachineCommands::ExecuteCommandSetDeathHintOverride(int nCommandId, int nParameters)
{
    int nHint;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nHint))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nHint < 0)
    {
        nHint = -1;
    }
    g_pAppBase->GetCampaign()->m_nDeathHintOverride = nHint;
    return 0;
}

// PC 0x0048FCE0
int CVirtualMachineCommands::ExecuteCommandSetDoNotEnterCombatAreas(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;
    BOOL bDoNotEnter = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature) || !g_pAppBase->GetVirtualMachine()->StackPopInteger(&bDoNotEnter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetStatus(STATUS_DO_NOT_ENTER_COMBAT_AREAS, bDoNotEnter);
    }
    return 0;
}

// PC 0x0048FD70
int CVirtualMachineCommands::ExecuteCommandSplashScreens(int nCommandId, int nParameters)
{
    CExoString s2DA;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&s2DA))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetGuiManager()->ShowSplashScreens(s2DA);
    return 0;
}

// PC 0x0048FE20
int CVirtualMachineCommands::ExecuteCommandGetItemPrice(int nCommandId, int nParameters)
{
    int nPrice = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidStore;
    int nItemID;

    if (pVirtualMachine->StackPopObject(&oidStore) && pVirtualMachine->StackPopInteger(&nItemID))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidStore);
        if (pObject != NULL && pObject->AsCStore() != NULL)
        {
            int nIndex;
            if (pObject->AsCStore()->GetCGameObject_Inventory()->FindItem(nItemID, &nIndex))
            {
                if (nCommandId == COMMAND_GET_ITEM_BUY_PRICE)
                {
                    pObject->AsCStore()->GetBuyCost(nIndex, &nPrice);
                }
                else
                {
                    pObject->AsCStore()->GetSellCost(nIndex, &nPrice);
                }
            }
            else
            {
                nPrice = -1;
            }
        }
        if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(nPrice))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x0048FF20
int CVirtualMachineCommands::ExecuteCommandPlayCombatAnimation(int nCommandId, int nParameters)
{
    int nAnimIndex = 0;
    int nStyleSpecific = 0;
    BOOL bQueue = FALSE;
    int nNumberOfFrames = -1;
    OBJECT_ID oidCreature;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = FALSE;
    if (!pVirtualMachine->StackPopObject(&oidCreature) ||
        !pVirtualMachine->StackPopInteger(&nStyleSpecific) ||
        !pVirtualMachine->StackPopInteger(&nAnimIndex) ||
        !pVirtualMachine->StackPopInteger(&bQueue) ||
        !pVirtualMachine->StackPopInteger(&nNumberOfFrames))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL && pCreature->GetCombatState() != 0 && pCreature->GetCombatAnimation() != NULL)
    {
        if (!bQueue)
        {
            pCreature->m_nCombatModeRound = 0;
            pCreature->GetCombatAnimation()->Reset();
        }
        bResult = TRUE;
        if (nStyleSpecific)
        {
            g_pAppBase->GetCombat()->GetCombatStyles()->ExecuteMoveByLineNumber(nAnimIndex, pCreature);
        }
        else
        {
            CCombatAnimationElement cElement;
            int nStyle = pCreature->GetCurrentStyle();
            int nType;
            switch (g_pAppBase->GetCombat()->GetMoveAIMoveType(nAnimIndex, nStyle))
            {
            case 4:
                nType = 2;
                break;
            case 0:
                nType = 4;
                break;
            case 1:
            case 2:
            case 3:
                nType = 1;
                break;
            case 14:
                nType = 6;
                break;
            case 15:
                nType = 10;
                break;
            case 16:
                nType = 11;
                break;
            case 6:
                nType = 3;
                break;
            case 11:
            case 12:
            case 13:
            case 17:
                nType = 0;
                break;
            default:
                nType = 0;
                break;
            }
            cElement.m_nAnimation = nAnimIndex;
            cElement.m_nStyle = nStyle;
            cElement.m_nStyleLevel = pCreature->GetCurrentStyleLevel();
            cElement.m_nType = nType;
            cElement.m_fSpeed = 1.0f;
            if (nNumberOfFrames == -1)
            {
                pCreature->m_nCombatModeRound = nNumberOfFrames;
                cElement.m_bHold = TRUE;
            }
            else if (nNumberOfFrames > 0)
            {
                pCreature->m_nCombatModeRound = nNumberOfFrames;
                cElement.m_bHold = TRUE;
            }
            else
            {
                pCreature->m_nCombatModeRound = 0;
            }
            pCreature->m_cScriptedAnimation = cElement;
            pCreature->GetCombatAnimation()->QueueCombatAnimation(cElement);
        }
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00490190
int CVirtualMachineCommands::ExecuteCommandPlaySound2D(int nCommandId, int nParameters)
{
    CExoString sSoundCue;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pExoSound->Play2DOneShotCue(sSoundCue);
    return 0;
}

// PC 0x00490230
int CVirtualMachineCommands::ExecuteCommandPlaySound3D(int nCommandId, int nParameters)
{
    CExoString sSoundCue;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject->GetSoundSource())
    {
        pObject->SoundSource_PlayOneShotCue(sSoundCue);
    }
    return 0;
}

// PC 0x00490300
int CVirtualMachineCommands::ExecuteCommandPlaySoundAtPosition(int nCommandId, int nParameters)
{
    CExoString sSoundCue;
    Vector vPosition;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pExoSound->Play3DOneShotCue(sSoundCue, vPosition, SOUND_CUE_DEFAULT_FLAGS);
    return 0;
}

// PC 0x004903F0
int CVirtualMachineCommands::ExecuteCommandPolymorphPlayerToHenchman(int nCommandId, int nParameters)
{
    int nHenchmanId;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nHenchmanId))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_bInHenchmanPolymorph = TRUE;
    g_pAppBase->GetCampaign()->PolymorphPlayerToHenchman(nHenchmanId);
    g_bInHenchmanPolymorph = FALSE;
    return 0;
}

// PC 0x00490450
int CVirtualMachineCommands::ExecuteCommandPlaySoundSet(int nCommandId, int nParameters)
{
    CExoString sSoundSet;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundSet))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject->GetSoundSource())
    {
        pObject->SoundSource_PlaySoundSetEntry(sSoundSet);
    }
    return 0;
}

// PC 0x00490520
int CVirtualMachineCommands::ExecuteCommandPreloadRoom(int nCommandId, int nParameters)
{
    BOOL bResult = FALSE;
    CExoString sRoomName;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sRoomName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
    {
        CResRef cRoom(sRoomName);
        bResult = g_pAppBase->GetCampaign()->GetActiveArea()->PreloadRoom(cRoom);
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00490620
int CVirtualMachineCommands::ExecuteCommandPrintFloat(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fFloat;
    int nWidth;
    int nDecimals;
    BOOL bPrepend;

    if (!pVirtualMachine->StackPopFloat(&fFloat))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nWidth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nWidth >= 18)
    {
        nWidth = 18;
    }
    else if (nWidth < 0)
    {
        nWidth = 0;
    }
    if (!pVirtualMachine->StackPopInteger(&nDecimals))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nDecimals >= 10)
    {
        nDecimals = 9;
    }
    else if (nDecimals < 0)
    {
        nDecimals = 0;
    }
    if (!pVirtualMachine->StackPopInteger(&bPrepend))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    CExoString sFormat;
    if (!bPrepend)
    {
        if (nWidth >= 10)
        {
            sFormat.Format("%%%2d.%02df\n", nWidth, nDecimals);
        }
        else
        {
            sFormat.Format("%%%1d.%02df\n", nWidth, nDecimals);
        }
    }
    else
    {
        if (nWidth >= 10)
        {
            sFormat.Format("PRINTFLOAT: %%%2d.%02df\n", nWidth, nDecimals);
        }
        else
        {
            sFormat.Format("PRINTFLOAT: %%%1d.%02df\n", nWidth, nDecimals);
        }
    }
    //
    EXOLOG(sFormat.CStr(), fFloat);
    g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
    g_pExoBase->GetExoDebug()->FlushLogFile();
    return 0;
}

// PC 0x004907C0
int CVirtualMachineCommands::ExecuteCommandPrintInteger(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nInteger;
    BOOL bPrepend;

    if (!pVirtualMachine->StackPopInteger(&nInteger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bPrepend))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (bPrepend == TRUE)
    {
        EXOLOG("PRINTINTEGER: %d\n", nInteger);
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    else
    {
        EXOLOG("%d\n", nInteger);
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    return 0;
}

// PC 0x004908A0
int CVirtualMachineCommands::ExecuteCommandPrintLogEntry(int nCommandId, int nParameters)
{
    CExoString sLogEntry;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sLogEntry))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sTimeStamp = g_pExoBase->GetExoDebug()->GetCurrentTimeStamp(": ");
    //
    EXOLOG("%s %s\n", sTimeStamp.CStr(), sLogEntry.CStr());
    g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
    g_pExoBase->GetExoDebug()->FlushLogFile();
    return 0;
}

// PC 0x004909D0
int CVirtualMachineCommands::ExecuteCommandPrintObject(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    BOOL bPrepend;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bPrepend))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (bPrepend == TRUE)
    {
        EXOLOG("PRINTOBJECT: %x\n", oidObject);
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    else
    {
        EXOLOG("%x\n", oidObject);
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    return 0;
}

// PC 0x00490AB0
int CVirtualMachineCommands::ExecuteCommandPrintString(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sString;
    BOOL bPrepend;
    if (!pVirtualMachine->StackPopString(&sString))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bPrepend))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    AurPostString(sString.CStr(), 5, 24, 1.0f);
    if (bPrepend == TRUE)
    {
        EXOLOG("PRINTSTRING: %s\n", sString.CStr());
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    else
    {
        EXOLOG("%s\n", sString.CStr());
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    return 0;
}

// PC 0x00490BF0
int CVirtualMachineCommands::ExecuteCommandPrintVector(int nCommandId, int nParameters)
{
    Vector vVector;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPrepend;

    if (!pVirtualMachine->StackPopVector(&vVector))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bPrepend))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (bPrepend == TRUE)
    {
        EXOLOG("PRINTVECTOR: %.3f, %.3f, %.3f\n", vVector.m_fX, vVector.m_fY, vVector.m_fZ);
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    else
    {
        EXOLOG("%.3f, %.3f, %.3f\n", vVector.m_fX, vVector.m_fY, vVector.m_fZ);
        g_pExoBase->GetExoDebug()->WriteToLogFile(g_pExoBase->GetExoDebug()->m_sLogString);
        g_pExoBase->GetExoDebug()->FlushLogFile();
    }
    return 0;
}

// PC 0x00490CC0
int CVirtualMachineCommands::ExecuteCommandRandom(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nMaxInteger;

    if (!pVirtualMachine->StackPopInteger(&nMaxInteger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nMaxInteger == 0)
    {
        nMaxInteger = 1;
    }
    if (!pVirtualMachine->StackPushInteger(g_pExoBase->GetExoRand()->Rand() % nMaxInteger))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00490D30
int CVirtualMachineCommands::ExecuteCommandRandomName(int nCommandId, int nParameters)
{
    CNameGen cNameGen;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    CExoString sName = cNameGen.GetRandomName(NAMEGEN_RACE_CHINA, NAMEGEN_GENDER_LAST);
    if (!pVirtualMachine->StackPushString(sName))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00490DF0
int CVirtualMachineCommands::ExecuteCommandRemoveEffect(int nCommandId, int nParameters)
{
    CGameEffect* pEffect = NULL;
    int nEffectID = -1;
    CExoString sParameter;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2)
    {
        if (!pVirtualMachine->StackPopInteger(&nEffectID))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pVirtualMachine->StackPopString(&sParameter))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->GetEffects())
    {
        if (nEffectID > 0)
        {
            int nType = -1;
            C2DA* pEffects = g_pRules->Get2DArrays()->Get2DA(TWODA_EFFECTS);
            pEffects->GetINTEntry(nEffectID, "EffectID", &nType);
            nParameters = 0;
            pEffects->GetINTEntry(nEffectID, "Row", &nParameters);
            int nStart = sParameter.AsINT();
            if (nParameters > 0)
            {
                nStart = nParameters;
            }
            pEffect = pObject->GetCGameObject_Effects()->FindEffect(nType, nStart);
            if (pEffect != NULL)
            {
                pObject->GetCGameObject_Effects()->RemoveEffect(pEffect);
            }
        }
        else if (pEffect != NULL)
        {
            pObject->GetCGameObject_Effects()->RemoveEffect(pEffect);
        }
    }
    return 0;
}

// PC 0x00490FF0
int CVirtualMachineCommands::ExecuteCommandRemoveFogOfWarFromArea(int nCommandId, int nParameters)
{
    if (g_pAppBase->GetCampaign() != NULL)
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        if (pArea != NULL)
        {
            pArea->SetAllFOWExplored();
        }
    }
    return 0;
}

// PC 0x0049EAF0
int CVirtualMachineCommands::ExecuteCommandRemoveFromAllCombatAreas(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidObject = OBJECT_INVALID;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject))
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidObject);
        if (pCreature != NULL)
        {
            for (int nArea = 0; nArea < pCreature->GetTriggerList()->m_lTriggers.GetSize(); nArea++)
            {
                CTrigger* pCombatArea = pCreature->GetTriggerList()->GetCombatArea(nArea, FALSE);
                if (pCombatArea != NULL)
                {
                    pCombatArea->GetCombatAreaInfo()->RemoveParticipant(oidObject);
                }
            }
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x00491020
int CVirtualMachineCommands::ExecuteCommandRemoveQuest(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sQuest;
    BOOL bResult = FALSE;

    if (!pVirtualMachine->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CJournal* pJournal = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetJournal();
        if (pJournal != NULL)
        {
            CResRef cQuest(sQuest);
            bResult = pJournal->RemoveQuest(cQuest);
        }
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00491120
int CVirtualMachineCommands::ExecuteCommandRemoveScriptedProgressEntry(int nCommandId, int nParameters)
{
    int nResult = 0;
    int nEntry;
    int nStrRef;

    if (g_pAppBase->GetVirtualMachine()->StackPopInteger(&nEntry))
    {
        int nIndex = nEntry;
        C2DA* pScriptedProgress = g_pRules->Get2DArrays()->Get2DA(TWODA_SCRIPTEDPROGRESS);
        unsigned long nStat = pScriptedProgress->GetINTEntry(nIndex, SCRIPTEDPROGRESS_COLUMN_STRREF, &nStrRef) ? nStrRef : 0;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
        {
            g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerStats()->RemoveEntry(nStat);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x004911C0
int CVirtualMachineCommands::ExecuteCommandUnlockMGGroup(int nCommandId, int nParameters)
{
    int nGroup = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopInteger(&nGroup))
    {
        g_pAppBase->GetGameOptions()->SetMGLastMission(nGroup);
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x00491210
int CVirtualMachineCommands::ExecuteCommandUpdateScriptedProgressEntry(int nCommandId, int nParameters)
{
    int nResult = 0;
    int nEntry;
    int nStrRef;
    int nData;

    if (g_pAppBase->GetVirtualMachine()->StackPopInteger(&nEntry) && g_pAppBase->GetVirtualMachine()->StackPopInteger(&nData))
    {
        int nIndex = nEntry;
        C2DA* pScriptedProgress = g_pRules->Get2DArrays()->Get2DA(TWODA_SCRIPTEDPROGRESS);
        unsigned long nStat = pScriptedProgress->GetINTEntry(nIndex, SCRIPTEDPROGRESS_COLUMN_STRREF, &nStrRef) ? nStrRef : 0;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
        {
            g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerStats()->AddEntry(nStat, nData);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x004912D0
int CVirtualMachineCommands::ExecuteCommandSetRomanceIndex(int nCommandId, int nParameters)
{
    int nResult = 0;
    int nNum = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopInteger(&nNum))
    {
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
        {
            g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerStats()->m_nRomance = nNum;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x00491340
int CVirtualMachineCommands::ExecuteCommandResetCamera(int nCommandId, int nParameters)
{
    ((CBehaviourCamera*)g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1))->ResetPosition();
    return 0;
}

// PC 0x00491370
int CVirtualMachineCommands::ExecuteCommandResetCombatInput(int nCommandId, int nParameters)
{
    if (g_pAppBase->GetCombat() != NULL)
    {
        g_pAppBase->GetCombat()->m_pCombatInput->Reset();
    }
    return 0;
}

// PC 0x00491390
int CVirtualMachineCommands::ExecuteCommandRestoreCreatureIllumination(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CObjectId oidTarget = oidCreature;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CCreature* pCreature = pCampaign->GetCreature(oidTarget);
    if (pCreature == NULL && pCampaign->GetPlayerCreature()->GetId().GetId() == oidCreature)
    {
        pCreature = pCampaign->GetPlayerCreature();
    }
    if (pCreature != NULL)
    {
        pCreature->IlluminationRestore();
    }
    return 0;
}

// PC 0x00491410
int CVirtualMachineCommands::ExecuteCommandRestoreCreatureMaterial(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    CCreature* pCreature;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature))
    {
        if (g_pAppBase->GetCampaign()->GetGameObject(oidCreature, &pObject) != CObjectStorage::RC_SUCCESS ||
            (pCreature = pObject->AsCCreature()) == NULL)
        {
            return 0;
        }
        pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->DeleteLocalMaterial();
        if (pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD) != NULL)
        {
            pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD)->DeleteLocalMaterial();
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x004914E0
int CVirtualMachineCommands::ExecuteCommandRestoreFXStates(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fTime;
    int nBlendType;

    if (!pVirtualMachine->StackPopFloat(&fTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nBlendType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->RestoreFXStates(fTime, nBlendType);
    return 0;
}

// PC 0x00491540
int CVirtualMachineCommands::ExecuteCommandRestoreVisibilityGraph(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = FALSE;

    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
    {
        bResult = g_pAppBase->GetCampaign()->GetActiveArea()->RestoreVisibilityGraph();
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandEffectPoison(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x004915A0
int CVirtualMachineCommands::ExecuteCommandSetCreatureMaterial(int nCommandId, int nParameters)
{
    CExoString sMaterial;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    CGameObject* pObject;
    CCreature* pCreature;

    int nReturn;
    if (pVirtualMachine->StackPopObject(&oidCreature))
    {
        if (g_pAppBase->GetCampaign()->GetGameObject(oidCreature, &pObject) != CObjectStorage::RC_SUCCESS ||
            (pCreature = pObject->AsCCreature()) == NULL)
        {
            nReturn = 0;
        }
        else if (pVirtualMachine->StackPopString(&sMaterial))
        {
            BOOL bResult;
            Gob* pModel = pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY);
            if (sMaterial.IsEmpty())
            {
                bool bFound = pCreature->GetMaterialOverride() && g_pRules->Get2DArrays()->Get2DA(TWODA_OVERMATERIALS)->GetCExoStringEntry(pCreature->GetMaterialOverride(), "Mat", &sMaterial);
                if (!bFound)
                {
                    bResult = pModel->SetLocalMaterial((char*)NULL);
                    if (bResult && pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD) != NULL)
                    {
                        bResult = pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD)->SetLocalMaterial((char*)NULL);
                    }
                }
                else
                {
                    bResult = pModel->SetLocalMaterial(sMaterial.CStr());
                    if (bResult && pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD) != NULL)
                    {
                        bResult = pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD)->SetLocalMaterial(sMaterial.CStr());
                    }
                }
            }
            else
            {
                bResult = pModel->SetLocalMaterial(sMaterial.CStr());
                if (bResult && pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD) != NULL)
                {
                    bResult = pCreature->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD)->SetLocalMaterial(sMaterial.CStr());
                }
            }
            nReturn = pVirtualMachine->StackPushInteger(bResult) ? 0 : VM_ERROR_STACK_OVERFLOW;
        }
        else
        {
            nReturn = VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        nReturn = VM_ERROR_STACK_UNDERFLOW;
    }
    return nReturn;
}

// PC 0x004917F0
int CVirtualMachineCommands::ExecuteCommandClearAllEffects(int nCommandId, int nParameters)
{
    CGameObject* pObject;

    EXOLOG("ClearAllEffects\n");
    if (m_bValidObjectRunScript == TRUE &&
        g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS)
    {
        pObject->ClearAllEffects();
        EXOLOG("RemoveAllEffects successful.\n");
        return 0;
    }
    EXOLOG("ClearAllEffects failed.\n");
    return 0;
}

// PC 0x00491890
int CVirtualMachineCommands::ExecuteCommandClearCombatAnimations(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pCreature != NULL && pCreature->GetCombatAnimation() != NULL)
    {
        pCreature->GetCombatAnimation()->ResetExcludingMeta();
    }
    return 0;
}

// PC 0x00491900
int CVirtualMachineCommands::ExecuteCommandClearDelayCommands(int nCommandId, int nParameters)
{
    OBJECT_ID oidObject;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetAIMaster()->ClearTimedEvents(oidObject);
    return 0;
}

// PC 0x00491950
int CVirtualMachineCommands::ExecuteCommandCombatMoveCreature(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    OBJECT_ID oidTarget;
    int nDirection;
    float fDistance;
    int nSpeed = -1;
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Vector vOrientation(0.0f, 0.0f, 0.0f);

    if (!pVirtualMachine->StackPopObject(&oidCreature) ||
        !pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopInteger(&nDirection) ||
        !pVirtualMachine->StackPopFloat(&fDistance) ||
        (nParameters > 4 && (!pVirtualMachine->StackPopInteger(&nSpeed) ||
        (nParameters > 5 && !pVirtualMachine->StackPopVector(&vPosition)))))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL && pCreature->GetCombatState() != 0 &&
        (pCreature->GetCombatAIDisabled() || pCreature->AsCPlayerCreature() != NULL))
    {
        pCreature->GetCombatAI()->SetCreatureVariables(oidCreature, oidTarget);
        if (pCreature->GetCombatAI()->GetIsMoving())
        {
            pCreature->GetCombatAI()->CleanMovementVariables();
        }
        if (pCreature->GetCombatAnimation()->IsAnimationPlaying())
        {
            pCreature->GetCombatAnimation()->Reset();
        }
        if (vPosition != Vector(0.0f, 0.0f, 0.0f))
        {
            Vector vCreaturePosition = pCreature->m_cPositional.GetPosition();
            if (nDirection < 0)
            {
                nDirection = pCreature->GetCombatAI()->FindTargetOrientation(vPosition, pCreature->m_cPositional.GetOrientation(), FALSE);
            }
            Vector vDirection(vPosition.m_fX - vCreaturePosition.m_fX, vPosition.m_fY - vCreaturePosition.m_fY, 0.0f);
            vDirection.Normalize();
            switch (nDirection)
            {
            case COMBAT_DIRECTION_FORWARD:
                vOrientation = vPosition - vCreaturePosition;
                break;
            case COMBAT_DIRECTION_BACK:
                vOrientation = vCreaturePosition - vPosition;
                break;
            case COMBAT_DIRECTION_LEFT:
                vOrientation = cross(zaxis, vDirection) * -1.0f;
                break;
            case COMBAT_DIRECTION_RIGHT:
                vOrientation = cross(zaxis, vDirection);
                break;
            }
            vOrientation.m_fZ = 0.0f;
            vOrientation.Normalize();
            pCreature->SetOrientation(vOrientation, TRUE, FALSE, 360.0f);
            pCreature->SetOrientationFar(vOrientation);
            pCreature->GetCombatAI()->m_bScriptedMove = TRUE;
            vPosition.m_fZ = 0.0f;
            fDistance = fastmag(Vector(vCreaturePosition.m_fX - vPosition.m_fX, vCreaturePosition.m_fY - vPosition.m_fY, 0.0f));
        }
        else
        {
            if (nDirection < 0 || nDirection > COMBAT_DIRECTION_RIGHT)
            {
                nDirection = COMBAT_DIRECTION_FORWARD;
            }
            CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
            if (pTarget != NULL)
            {
                pCreature->ReorientToCombatTarget(pTarget, TRUE, FALSE);
            }
        }
        pCreature->GetCombatAI()->GetCombatQueue()->CleanCombatQueue();
        switch (nDirection)
        {
        default:
            pCreature->GetCombatAI()->Rotate(fDistance, FALSE);
            break;
        case COMBAT_DIRECTION_LEFT:
            pCreature->GetCombatAI()->Rotate(fDistance, TRUE);
            break;
        case COMBAT_DIRECTION_BACK:
            pCreature->GetCombatAI()->MoveAway(fDistance);
            break;
        case COMBAT_DIRECTION_FORWARD:
            pCreature->GetCombatAI()->MoveCloser(fDistance);
            break;
        }
        pCreature->m_bCombatAITargetted = TRUE;
        pCreature->GetCombatAI()->m_nCombatSpeed = nSpeed;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00491DD0
int CVirtualMachineCommands::ExecuteCommandCreate2DAEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bForced = FALSE;
    int nEffectID = 0;

    if (!pVirtualMachine->StackPopInteger(&nEffectID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sParameter;
    if (!pVirtualMachine->StackPopString(&sParameter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2 && !pVirtualMachine->StackPopInteger(&bForced))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffectID, sParameter.AsINT());
    EXOWARNING(pEffect != NULL, "ExecuteCommandCreate2DAEffect():: Could not create effect!");
    EXOASSERT(pEffect != NULL);
    if (bForced)
    {
        pEffect->m_bScripted = TRUE;
    }
    int nResult = pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect) ? 0 : VM_ERROR_STACK_OVERFLOW;
    delete pEffect;
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00491F40
int CVirtualMachineCommands::ExecuteCommandCreate2DAEffectByLabel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sParameter;
    CExoString sName;

    if (!pVirtualMachine->StackPopString(&sName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sParameter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect* pEffect = NULL;
    EXOWARNING(pEffect != NULL, "ExecuteCommandCreate2DAEffectByLabel():: Could not create effect!");
    EXOASSERT(pEffect != NULL);
    return pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect) ? 0 : VM_ERROR_STACK_OVERFLOW;
}

// PC 0x00492060
int CVirtualMachineCommands::ExecuteCommandCreateCrustEffect(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nEffectID;
    int nLifetime;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nEffectID))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nLifetime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCrustEffect::Create(nEffectID, oidCreature, EFFECT_LOD_NEVER, nLifetime);
    return 0;
}

// PC 0x004920E0
int CVirtualMachineCommands::ExecuteCommandEffectDeath(int nCommandId, int nParameters)
{
    int nResult = 0;
    int nDeathType = 0;
    CGameEffect* pEffect = NULL;

    if (g_pAppBase->GetVirtualMachine()->StackPopInteger(&nDeathType))
    {
        pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DYING, nDeathType);
        pEffect->m_nSubType |= CGameEffect::SUBTYPE_EXTRAORDINARY;
        pEffect->m_bScripted = TRUE;
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

// PC 0x00492170
int CVirtualMachineCommands::ExecuteCommandEffectEvade(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidEvadeToward = OBJECT_INVALID;
    int nAnimation = 0;
    CGameEffect* pEffect = NULL;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidEvadeToward) && g_pAppBase->GetVirtualMachine()->StackPopInteger(&nAnimation))
    {
        pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_EVADE, nAnimation);
        pEffect->SetObjectID(0, oidEvadeToward);
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushEngineStructure(STRUCTURE_EFFECT, pEffect))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    delete pEffect;
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00492230
int CVirtualMachineCommands::ExecuteCommandCompleteQuest(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sQuest;

    if (!pVirtualMachine->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOWARNING(FALSE, "ExecuteCommandCompleteQuest(): This Command is now gone. Use SetTaskComplete() Instead.");
    return 0;
}

// PC 0x004922E0
int CVirtualMachineCommands::ExecuteCommandCreateObject(int nCommandId, int nParameters)
{
    CExoString sTemplate;
    OBJECT_ID oidCreated = CObjectId::INVALID_ID;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nObjectType;
    CScriptLocation* pLocation;

    if (!pVirtualMachine->StackPopInteger(&nObjectType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sTemplate))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->CreateDynamicGameObject(sTemplate.CStr(), nObjectType);
    if (pObject != NULL)
    {
        CGameObject_Positional* pPositional = pObject->GetCGameObject_Positional();
        if (pPositional != NULL)
        {
            pPositional->SetPosition(pLocation->m_vPosition);
            pPositional->SetOrientation(pLocation->m_vOrientation);
            pObject->Activate();
            oidCreated = pObject->GetId().GetId();
        }
    }
    if (pLocation != NULL)
    {
        delete pLocation;
        pLocation = NULL;
    }
    if (!pVirtualMachine->StackPushObject(oidCreated))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00492460
int CVirtualMachineCommands::ExecuteCommandCreateRandomReward(int nCommandId, int nParameters)
{
    CExoString sTag;
    OBJECT_ID oidObject = CObjectId::INVALID_ID;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nWeight;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nWeight))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (nCommandId == COMMAND_CREATE_RANDOM_REWARD_TAG)
    {
        if (!pVirtualMachine->StackPopString(&sTag))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else if (pObject != NULL)
    {
        sTag = pObject->GetTag();
    }
    if (pObject != NULL)
    {
        if (nCommandId != COMMAND_CREATE_RANDOM_REWARD_TAG)
        {
            if (pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
            {
                pObject->AsCTrigger()->GetRandomRewards()->DoRewardPass(pObject, nWeight, TRUE);
            }
        }
        else
        {
            CRandomRewards cRewards;
            C2DA* pRewardsTable = pObject->GetArea()->GetRewardsTable();
            cRewards.Load(pRewardsTable, sTag);
            cRewards.DoRewardPass(pObject, nWeight, TRUE);
        }
    }
    return 0;
}

// PC 0x00492620
int CVirtualMachineCommands::ExecuteCommandRollDice(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nNumDice = 1;
    int nDie = 1;

    switch (nCommandId)
    {
    case COMMAND_D_2:
        nDie = 2;
        break;
    case COMMAND_D_3:
        nDie = 3;
        break;
    case COMMAND_D_4:
        nDie = 4;
        break;
    case COMMAND_D_6:
        nDie = 6;
        break;
    case COMMAND_D_8:
        nDie = 8;
        break;
    case COMMAND_D_10:
        nDie = 10;
        break;
    case COMMAND_D_12:
        nDie = 12;
        break;
    case COMMAND_D_20:
        nDie = 20;
        break;
    case COMMAND_D_100:
        nDie = 100;
        break;
    }
    if (!pVirtualMachine->StackPopInteger(&nNumDice))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    nNumDice = max(nNumDice, 1);
    if (!pVirtualMachine->StackPushInteger(g_pRules->RollDice(nNumDice, nDie)))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00492710
int CVirtualMachineCommands::ExecuteCommandSetAggressivenessValue(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nAggressivenessValue = 0;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nAggressivenessValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCPlayerCreature() == NULL)
    {
        pObject->AsCCreature()->SetAggressivenessValue(nAggressivenessValue);
        pObject->AsCCreature()->GetCombatAI()->SetCreatureVariables(oidObject, 0);
        pObject->AsCCreature()->GetCombatAI()->SetInitialProbabilities();
    }
    return 0;
}

// PC 0x004927F0
int CVirtualMachineCommands::ExecuteCommandSetAILevel(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nAILevel;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nAILevel))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        pObject->SetAILevel(nAILevel);
    }
    return 0;
}

// PC 0x00492880
int CVirtualMachineCommands::ExecuteCommandSetAllCreaturesHalfShadow(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->GetActiveArea()->EnableHalfShadowsAllCreatures();
    return 0;
}

// PC 0x004928A0
int CVirtualMachineCommands::ExecuteCommandSetAreaTransitionMovie(int nCommandId, int nParameters)
{
    int nPredefinedAreaTransition;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nPredefinedAreaTransition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->m_nAreaTransitionMovie = nPredefinedAreaTransition;
    return 0;
}

// PC 0x004928E0
int CVirtualMachineCommands::ExecuteCommandSetAreaState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sAreaTag;
    int nState;

    if (!pVirtualMachine->StackPopString(&sAreaTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->SetAreaStateByTag(sAreaTag, nState);
    return 0;
}

// PC 0x004929A0
int CVirtualMachineCommands::ExecuteCommandSetAreaFogColor(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidArea;
    Vector vColour;

    if (!pVirtualMachine->StackPopObject(&oidArea))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vColour.m_fX))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vColour.m_fY))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&vColour.m_fZ))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidArea);
    if (pObject != NULL && pObject->AsCArea() != NULL)
    {
        CArea* pArea = pObject->AsCArea();
        pArea->SetFogColour(vColour);
    }
    return 0;
}

// PC 0x00492A80
int CVirtualMachineCommands::ExecuteCommandSetArtPlaceableTransparent(int nCommandId, int nParameters)
{
    BOOL bTransparent = FALSE;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = FALSE;
    OBJECT_ID oidPlaceable;

    if (pVirtualMachine->StackPopObject(&oidPlaceable) && pVirtualMachine->StackPopInteger(&bTransparent))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable);
        if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
        {
            pObject->AsCArtPlaceable()->SetTransparent(bTransparent);
            bResult = TRUE;
        }
        if (!pVirtualMachine->StackPushInteger(bResult))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x00492B30
int CVirtualMachineCommands::ExecuteCommandSetAreaMusicState(int nCommandId, int nParameters)
{
    int nState;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea != NULL)
    {
        pArea->OverrideMainAreaMusic(nState);
    }
    return 0;
}

// PC 0x00492B80
int CVirtualMachineCommands::ExecuteCommandSetAttackPattern(int nCommandId, int nParameters)
{
    int nPattern = -1;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = FALSE;
    OBJECT_ID oidCreature;

    if (pVirtualMachine->StackPopObject(&oidCreature) && pVirtualMachine->StackPopInteger(&nPattern))
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL)
        {
            CCombatAI* pCombatAI = pCreature->GetCombatAI();
            bResult = pCombatAI->SetAttackPattern(nPattern);
        }
        if (!pVirtualMachine->StackPushInteger(bResult))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x00492C20
int CVirtualMachineCommands::ExecuteCommandSetAvoidCombatState(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bResult = FALSE;
    OBJECT_ID oidCreature;
    int nState;
    BOOL bAvoid;

    if (pVirtualMachine->StackPopObject(&oidCreature) &&
        pVirtualMachine->StackPopInteger(&nState) &&
        pVirtualMachine->StackPopInteger(&bAvoid))
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL)
        {
            CCombatAI* pCombatAI = pCreature->GetCombatAI();
            bResult = pCombatAI->SetAvoidState(nState, bAvoid);
        }
        if (!pVirtualMachine->StackPushInteger(bResult))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x00492CD0
int CVirtualMachineCommands::ExecuteCommandSetCalendar(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nYear;
    int nMonth;
    int nDay;

    if (!pVirtualMachine->StackPopInteger(&nYear))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nMonth))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nDay))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOLOG("SetCalendar %d/%d/%d", nDay, nMonth, nYear);
    if (nYear < 0 || nMonth < 0 || nDay < 0)
    {
        return 0;
    }
    nMonth += nDay / (CWorldTimer::MAX_DAY + 1);
    nDay = nDay % (int)(CWorldTimer::MAX_DAY + 1);
    nYear += nMonth / (CWorldTimer::MAX_MONTH + 1);
    nMonth = nMonth % (int)(CWorldTimer::MAX_MONTH + 1);
    if ((unsigned long)nYear > CWorldTimer::MAX_YEAR)
    {
        return 0;
    }
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    g_pAppBase->GetWorldTimer()->GetWorldTime(&nCalendarDay, &nTimeOfDay);
    unsigned long nNewCalendarDay = g_pAppBase->GetWorldTimer()->ConvertToCalendarDay(nYear, nMonth, nDay);
    if (g_pAppBase->GetWorldTimer()->CompareWorldTimes(nCalendarDay, nTimeOfDay, nNewCalendarDay, nTimeOfDay) == 1)
    {
        return 0;
    }
    unsigned __int64 nSnapshotTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
    g_pAppBase->GetWorldTimer()->SetWorldTime(g_pAppBase->GetWorldTimer()->ConvertToCalendarDay(nYear, nMonth, nDay), nTimeOfDay);
    unsigned __int64 nTimeChange = g_pAppBase->GetWorldTimer()->GetSnapshotTime() - nSnapshotTime;
    UpdateGameWorldTimerForChangeInGameTimer(nTimeChange, FALSE);
    return 0;
}

// PC 0x00492E80
int CVirtualMachineCommands::ExecuteCommandSetCameraLocation(int nCommandId, int nParameters)
{
    float fYaw = -1.0f;
    float fDistance = -1.0f;
    float fPitch = -1.0f;
    int nTransitionType = -1;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopFloat(&fYaw))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopFloat(&fDistance))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pVirtualMachine->StackPopFloat(&fPitch))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nParameters > 3 && !pVirtualMachine->StackPopInteger(&nTransitionType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    fYaw *= DEG_TO_RAD;
    if (m_bValidObjectRunScript == TRUE)
    {
        CExoString sMessage;
        CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
        if (pCamera != NULL)
        {
            if (fYaw != -1.0f)
            {
                fYaw = 75.0f;
                sMessage.Format("yaw %f", (fYaw - HALF_PI) * RAD_TO_DEG);
                pCamera->BehaviorMessage(sMessage.CStr());
            }
            if (fDistance != -1.0f)
            {
                sMessage.Format("dist %f", fDistance);
                pCamera->BehaviorMessage(sMessage.CStr());
            }
            if (fPitch != -1.0f)
            {
                sMessage.Format("pitch %f", fPitch);
                pCamera->BehaviorMessage(sMessage.CStr());
            }
        }
    }
    return 0;
}

// PC 0x00493080
int CVirtualMachineCommands::ExecuteCommandSetCutSceneCameraMode(int nCommandId, int nParameters)
{
    int nMode;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nMode))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
    if (pCamera != NULL && pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA)
    {
        ((CCutsceneCamera*)pCamera->GetBehavior(-1))->m_nCameraMode = nMode;
    }
    return 0;
}

// PC 0x004930F0
int CVirtualMachineCommands::ExecuteCommandSetCreatureSpeed(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    float fTimeFactor;
    BOOL bResetAnimSpeed;

    if (pVirtualMachine->StackPopObject(&oidCreature) && pVirtualMachine->StackPopFloat(&fTimeFactor))
    {
        bResetAnimSpeed = TRUE;
        if (nParameters > 2 && !pVirtualMachine->StackPopInteger(&bResetAnimSpeed))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
        if (pCreature != NULL && fTimeFactor >= 0.0f)
        {
            pCreature->SetTimeFactorOverall(fTimeFactor);
        }
        return 0;
    }
    return VM_ERROR_STACK_UNDERFLOW;
}

// PC 0x004931A0
int CVirtualMachineCommands::ExecuteCommandSetCurrentStyle(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nStyle = 0;
    BOOL bForce = TRUE;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nStyle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2 && !pVirtualMachine->StackPopInteger(&bForce))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->StartStyleSwitch((unsigned short)nStyle, FALSE, bForce);
    }
    return 0;
}

// PC 0x00493260
int CVirtualMachineCommands::ExecuteCommandSetCombatCounter(int nCommandId, int nParameters)
{
    int nCounter;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nCounter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        g_pAppBase->GetGuiManager()->GetCombatHealth()->m_lblCount.SetVisible(TRUE);
        g_pAppBase->GetGuiManager()->GetCombatHealth()->m_nCombatCounter = nCounter;
    }
    return 0;
}

// PC 0x004932E0
int CVirtualMachineCommands::ExecuteCommandSetCombatCollision(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    BOOL bCollision;

    if (!pVirtualMachine->StackPopObject(&oidCreature) || !pVirtualMachine->StackPopInteger(&bCollision))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature == NULL)
    {
        return 0;
    }
    CCombatCDElement* pElements;
    int nEntries;
    if (bCollision)
    {
        pCreature->SetStatus(STATUS_NO_COLLISION, FALSE);
        if (oidCreature == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetId())
        {
            pElements = g_pAppBase->GetCombat()->m_pCombatCD->m_aPlayerElements;
            nEntries = COMBATCD_PLAYER_ENTRIES;
        }
        else
        {
            pElements = g_pAppBase->GetCombat()->m_pCombatCD->m_aOtherElements;
            nEntries = COMBATCD_OTHER_ENTRIES;
        }
        for (int i = 0; i < nEntries; i++)
        {
            if (pElements[i].m_oidAttacker.GetId() == oidCreature)
            {
                pElements[i].m_bActive = TRUE;
                pElements[i].m_bEnabled = TRUE;
            }
        }
    }
    else
    {
        pCreature->SetStatus(STATUS_NO_COLLISION, TRUE);
        if (oidCreature == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetId())
        {
            pElements = g_pAppBase->GetCombat()->m_pCombatCD->m_aPlayerElements;
            nEntries = COMBATCD_PLAYER_ENTRIES;
        }
        else
        {
            pElements = g_pAppBase->GetCombat()->m_pCombatCD->m_aOtherElements;
            nEntries = COMBATCD_OTHER_ENTRIES;
        }
        for (int i = 0; i < nEntries; i++)
        {
            if (pElements[i].m_oidAttacker.GetId() == oidCreature)
            {
                pElements[i].m_bActive = FALSE;
                pElements[i].m_bEnabled = FALSE;
            }
        }
    }
    return 0;
}

// PC 0x00493460
int CVirtualMachineCommands::ExecuteCommandSetCombatCounterOn(int nCommandId, int nParameters)
{
    BOOL bOn;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bOn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        CPanelCombatHealth* pPanel = g_pAppBase->GetGuiManager()->GetCombatHealth();
        pPanel->m_lblCount.SetVisible(bOn);
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandGetSaturation(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x004934D0
int CVirtualMachineCommands::ExecuteCommandSetCombatProbabilities(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    float fProbAttack = 0.0f;
    float fProbBlock = 0.0f;
    float fProbHeal = 0.0f;
    float fProbMove = 0.0f;
    float fProbSwitch = 0.0f;
    float fProbIdle = 0.0f;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fProbAttack))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fProbBlock))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fProbHeal))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fProbMove))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fProbSwitch))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fProbIdle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject == NULL || pObject->AsCCreature() == NULL || pObject->AsCPlayerCreature() != NULL)
    {
        return 0;
    }
    float fProbabilities[COMBAT_PROBABILITY_NUM] = { fProbAttack, fProbBlock, fProbHeal, fProbMove, fProbSwitch, fProbIdle };
    pObject->AsCCreature()->SetCombatProbabilities(fProbabilities);
    pObject->AsCCreature()->GetCombatAI()->SetCreatureVariables(oidCreature, 0);
    pObject->AsCCreature()->GetCombatAI()->SetInitialProbabilities();
    return 0;
}

// PC 0x00493650
int CVirtualMachineCommands::ExecuteCommandSetCombatTeam(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nTeam = 0;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTeam))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCPlayerCreature() == NULL)
    {
        pObject->AsCCreature()->SetCombatTeam(nTeam);
    }
    return 0;
}

// PC 0x004936F0
int CVirtualMachineCommands::ExecuteCommandSetCombatTemplate(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nTemplate = 0;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTemplate))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCPlayerCreature() == NULL)
    {
        pObject->AsCCreature()->SetCombatTemplate(nTemplate);
    }
    return 0;
}

// PC 0x00493790
int CVirtualMachineCommands::ExecuteCommandSetCombatTimerCurrent(int nCommandId, int nParameters)
{
    unsigned int nSeconds;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger((int*)&nSeconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        unsigned int nMinutes = nSeconds / CWorldTimer::SECONDS_IN_MINUTE;
        int nRemainder = nSeconds % CWorldTimer::SECONDS_IN_MINUTE;
        CPanelCombatHealth* pPanel = g_pAppBase->GetGuiManager()->GetCombatHealth();
        pPanel->m_nTimerMinutes = nMinutes;
        pPanel->m_fTimerSeconds = nRemainder;
    }
    return 0;
}

// PC 0x00493810
int CVirtualMachineCommands::ExecuteCommandSetCombatTimerFinish(int nCommandId, int nParameters)
{
    unsigned int nSeconds;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger((int*)&nSeconds))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        unsigned int nMinutes = nSeconds / CWorldTimer::SECONDS_IN_MINUTE;
        int nRemainder = nSeconds % CWorldTimer::SECONDS_IN_MINUTE;
        CPanelCombatHealth* pPanel = g_pAppBase->GetGuiManager()->GetCombatHealth();
        pPanel->m_nTimerFinishMinutes = nMinutes;
        pPanel->m_fTimerFinishSeconds = nRemainder;
    }
    return 0;
}

// PC 0x00493890
int CVirtualMachineCommands::ExecuteCommandSetCombatTimerOn(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bOn;
    CExoString sTimerDoneScript;

    if (!pVirtualMachine->StackPopInteger(&bOn))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1 && !pVirtualMachine->StackPopString(&sTimerDoneScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH) != NULL)
    {
        CPanelCombatHealth* pPanel;
        if (bOn)
        {
            g_pAppBase->GetGuiManager()->GetCombatHealth()->m_nTimerState = COMBAT_TIMER_START;
            pPanel = g_pAppBase->GetGuiManager()->GetCombatHealth();
            pPanel->m_cTimerScript = sTimerDoneScript;
        }
        else
        {
            sTimerDoneScript = "";
            g_pAppBase->GetGuiManager()->GetCombatHealth()->m_nTimerState = COMBAT_TIMER_OFF;
            pPanel = g_pAppBase->GetGuiManager()->GetCombatHealth();
            pPanel->m_cTimerScript = sTimerDoneScript;
        }
    }
    return 0;
}

// PC 0x004939F0
int CVirtualMachineCommands::ExecuteCommandSetCommandable(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget = m_oidObjectRunScript;
    BOOL bCommandable;
    CGameObject* pObject;

    if (!pVirtualMachine->StackPopInteger(&bCommandable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetGameObject(oidTarget, &pObject) == CObjectStorage::RC_SUCCESS)
    {
        pObject->SetAIActive(bCommandable != FALSE);
    }
    return 0;
}

// PC 0x00493A90
int CVirtualMachineCommands::ExecuteCommandSetConversationAutoFace(int nCommandId, int nParameters)
{
    BOOL bAutoFace;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bAutoFace))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        pObject->SetConversationAutoFace(bAutoFace != FALSE);
    }
    return 0;
}

// PC 0x00493B20
int CVirtualMachineCommands::ExecuteCommandSetConversationOwnerForCamera(int nCommandId, int nParameters)
{
    OBJECT_ID oidOwner;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidOwner))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL)
    {
        pObject->SetConversationOwnerForCamera(oidOwner);
    }
    return 0;
}

// PC 0x00493BB0
int CVirtualMachineCommands::ExecuteCommandSetCustomToken(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sTokenValue;
    int nCustomTokenNumber;

    if (!pVirtualMachine->StackPopInteger(&nCustomTokenNumber))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sTokenValue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
    pTlkTable->SetCustomToken(nCustomTokenNumber, sTokenValue);
    return 0;
}

// PC 0x00493C70
int CVirtualMachineCommands::ExecuteCommandSetDecalTint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    Vector vColor;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopVector(&vColor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->GetAnimBase() != NULL)
    {
        Gob* pModel = pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY);
        if (pModel != NULL)
        {
            pModel->SetLocalMaterialProperty(MATERIAL_PROPERTY_TINT, vColor);
        }
    }
    return 0;
}

// PC 0x00493D30
int CVirtualMachineCommands::ExecuteCommandSetDepthOfField(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fCenter;
    float fWidth;
    OBJECT_ID oidCenter;

    if (!pVirtualMachine->StackPopFloat(&fCenter) || !pVirtualMachine->StackPopFloat(&fWidth) || !pVirtualMachine->StackPopObject(&oidCenter))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (oidCenter != CObjectId::INVALID_OID.GetId())
    {
        g_pAppBase->m_oidDepthOfFieldCenter = oidCenter;
        g_pAppBase->m_fDepthOfFieldWidth = fWidth;
    }
    else
    {
        AurSetDepthOfField(fCenter, fWidth);
    }
    return 0;
}

// PC 0x00493DD0
int CVirtualMachineCommands::ExecuteCommandSetHenchmanLockStrRef(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHenchmanId;
    int nStrRef;

    if (!pVirtualMachine->StackPopInteger(&nHenchmanId) || !pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetHenchmanLockStrRef(nHenchmanId, nStrRef);
    return 0;
}

// PC 0x00493E40
int CVirtualMachineCommands::ExecuteCommandSetFacing(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bAnimate = FALSE;
    int nDirection = 0;
    bool bSetOrientation = false;
    Vector vOrientation;
    OBJECT_ID oidObject = m_oidObjectRunScript;
    Vector vTarget;

    if (nCommandId == COMMAND_SET_FACING)
    {
        float fDirection;
        if (!pVirtualMachine->StackPopFloat(&fDirection))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        EXOLOG("SetFacing %f", fDirection);
        fDirection *= (float)DEGREES_TO_RADIANS;
        vOrientation = Vector((float)cos(fDirection), (float)sin(fDirection), 0.0f);
        bSetOrientation = true;
    }
    else if (nCommandId == COMMAND_SET_FACING_POINT)
    {
        if (!pVirtualMachine->StackPopVector(&vTarget))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }

    if ((nParameters > 1 && !pVirtualMachine->StackPopInteger(&bAnimate)) ||
        (nParameters > 2 && !pVirtualMachine->StackPopObject(&oidObject)) ||
        (nParameters > 3 && !pVirtualMachine->StackPopInteger(&nDirection)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pObject) != CObjectStorage::RC_SUCCESS)
    {
        EXOLOG("SetFacing failed. (invalid oidObjectRunScript)");
        return 0;
    }
    if (!pObject->GetPositional())
    {
        EXOLOG("SetFacing failed. (object isn't a Positional Object)");
        return 0;
    }

    if (nCommandId == COMMAND_SET_FACING_POINT)
    {
        Vector vDirection = vTarget - pObject->GetPosition();
        if (vDirection.m_fX != 0.0f || vDirection.m_fY != 0.0f)
        {
            vDirection.m_fZ = 0.0f;
            vOrientation = normalize(vDirection);
            bSetOrientation = true;
        }
    }

    if (m_bValidObjectRunScript == TRUE && bSetOrientation)
    {
        vOrientation = normalize(vOrientation);
        if (pObject->AsCCreature() != NULL)
        {
            pObject->AsCCreature()->SetOrientation(vOrientation, !bAnimate, nDirection, 15.0f);
            pObject->AsCCreature()->SetLockOrientationToObject(CObjectId::INVALID_ID);
        }
        else
        {
            pObject->SetOrientation(vOrientation);
        }
        EXOLOG("SetFacing successful.");
        return 0;
    }
    EXOLOG("SetFacing failed.");
    return 0;
}

// PC 0x004941A0
int CVirtualMachineCommands::ExecuteCommandSetFactionReputation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nFactionChecking;
    int nFactionCheckingAgainst;
    int nNewReputation;

    if (!pVirtualMachine->StackPopInteger(&nFactionChecking))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nFactionCheckingAgainst))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nNewReputation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pRules->m_cFactions.SetReputation(nFactionChecking, nFactionCheckingAgainst, nNewReputation);
    return 0;
}

// PC 0x00494220
int CVirtualMachineCommands::ExecuteCommandSetFavoredMove(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nFavoredMove = 0;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nFavoredMove))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCPlayerCreature() == NULL)
    {
        if (nFavoredMove >= 0 && nFavoredMove < FAVORED_MOVE_COUNT)
        {
            pObject->AsCCreature()->SetFavoredMove((unsigned short)nFavoredMove);
        }
    }
    return 0;
}

// PC 0x004942D0
int CVirtualMachineCommands::ExecuteCommandSetFloatingTextAlpha(int nCommandId, int nParameters)
{
    float fAlpha;

    if (!g_pAppBase->GetVirtualMachine()->StackPopFloat(&fAlpha))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT) != NULL)
    {
        CGuiPanel* pPanel = g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT);
        pPanel->m_cEventScheduler.AddEventFade(fAlpha, fAlpha, 0.05f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    }
    return 0;
}

// PC 0x00494340
int CVirtualMachineCommands::ExecuteCommandSetInvulnerable(int nCommandId, int nParameters)
{
    OBJECT_ID oidObject = OBJECT_INVALID;
    BOOL bInvulnerable;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    bInvulnerable = FALSE;
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bInvulnerable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetPlotFlag(bInvulnerable);
    }
    return 0;
}

// PC 0x004943F0
int CVirtualMachineCommands::ExecuteCommandSetLocked(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    BOOL bLocked = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bLocked))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL)
    {
        if (pObject->AsCArtPlaceable() != NULL)
        {
            pObject->AsCArtPlaceable()->SetLocked(bLocked);
        }
        CScriptEvent* pEvent = new CScriptEvent;
        pEvent->m_nType = bLocked ? SCRIPTEVENT_TYPE_LOCKED : SCRIPTEVENT_TYPE_UNLOCKED;
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidObjectRunScript, pObject->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    return 0;
}

// PC 0x00494530
int CVirtualMachineCommands::ExecuteCommandSetLockCamera(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bLockCamera = FALSE;

    if (!pVirtualMachine->StackPopInteger(&bLockCamera))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->GetCamTransitionManager()->m_bLockCamera = bLockCamera;
    }
    return 0;
}

// PC 0x00494580
int CVirtualMachineCommands::ExecuteCommandSetMinHealth(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;
    int nMinHealth = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature) || !g_pAppBase->GetVirtualMachine()->StackPopInteger(&nMinHealth))
    {
        return 0;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetMinimumHealth(nMinHealth);
        return 0;
    }
    return 0;
}

// PC 0x00494630
int CVirtualMachineCommands::ExecuteCommandSetMapPinEnabled(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidMapPin;
    BOOL bEnabled;

    if (!pVirtualMachine->StackPopObject(&oidMapPin))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bEnabled))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidMapPin);
    if (pObject != NULL && pObject->AsCWaypoint() != NULL && pObject->AsCWaypoint()->GetMapNoteEnabled())
    {
        pObject->AsCWaypoint()->SetMapNoteDisplay(bEnabled);
    }
    return 0;
}

// PC 0x004946C0
int CVirtualMachineCommands::ExecuteCommandSetObjectActive(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    BOOL bActive;
    int nSpawnAnimation = CREATURE_SPAWN_ANIMATION_DEFAULT;
    int nDespawnAnimation = CREATURE_SPAWN_ANIMATION_DEFAULT;
    int nCrustEffect = -1;
    int nDurationInMilliseconds = -1;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bActive))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters >= 4)
    {
        if (!pVirtualMachine->StackPopInteger(&nSpawnAnimation) || !pVirtualMachine->StackPopInteger(&nDespawnAnimation))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nParameters == 6)
    {
        if (!pVirtualMachine->StackPopInteger(&nCrustEffect) || !pVirtualMachine->StackPopInteger(&nDurationInMilliseconds))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL || pObject->AsCPlayerCreature() != NULL)
    {
        return 0;
    }
    if (bActive)
    {
        if (!pObject->IsActive())
        {
            if (pObject->AsCCreature() != NULL)
            {
                if (nSpawnAnimation > 0)
                {
                    pObject->AsCCreature()->SetSpawnAnimation((unsigned short)nSpawnAnimation);
                }
                if (nDespawnAnimation > 0)
                {
                    pObject->AsCCreature()->SetDespawnAnimation((unsigned short)nDespawnAnimation);
                }
            }
            pObject->Activate();
            if (nCrustEffect > 0)
            {
                CCrustEffect::Create(nCrustEffect, pObject->GetId(), EFFECT_LOD_NEVER, nDurationInMilliseconds);
            }
        }
    }
    else
    {
        if (pObject->IsUpdateable())
        {
            if (pObject->AsCCreature() != NULL)
            {
                if (nDespawnAnimation > 0)
                {
                    pObject->AsCCreature()->SetDespawnAnimation((unsigned short)nDespawnAnimation);
                }
            }
            pObject->Deactivate(FALSE);
        }
    }
    return 0;
}

// PC 0x00494880
int CVirtualMachineCommands::ExecuteCommandSetObtainPowerUp(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    BOOL bObtainPowerUp = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bObtainPowerUp))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCPlayerCreature() == NULL)
    {
        pObject->AsCCreature()->SetObtainPowerUp((unsigned char)bObtainPowerUp);
    }
    return 0;
}

// PC 0x00494920
int CVirtualMachineCommands::ExecuteCommandSetOverrideCombatStance(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    int nAnimation = 0;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nAnimation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCCreature()->GetCombatAnimation() != NULL)
    {
        int nOldAnimation = pObject->AsCCreature()->GetCombatAnimation()->GetNeutralAnimation();
        pObject->AsCCreature()->GetCombatAnimation()->m_nNeutralAnimation = nAnimation;
        if (nOldAnimation != nAnimation && nAnimation >= 0)
        {
            pObject->AsCCreature()->GetCombatAnimation()->PlayReadyAnimation(-1.0f);
        }
    }
    return 0;
}

// PC 0x00494A00
int CVirtualMachineCommands::ExecuteCommandSetOverrideEffectDuration(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CGameEffect* pEffect;
    float fDuration;

    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EFFECT, (void**)&pEffect) || !pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (pEffect != NULL)
    {
        pEffect->m_fOverrideDuration = fDuration;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00494A60
int CVirtualMachineCommands::ExecuteCommandSetPCAlignment(int nCommandId, int nParameters)
{
    int nAlignment;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nAlignment))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOWARNING(FALSE, "SetPCAlignment Command has been removed! Use SetGoodEvilValue");
    return 0;
}

// PC 0x00494AB0
int CVirtualMachineCommands::ExecuteCommandSetPlaceableIllumination(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidPlaceable;
    BOOL bIlluminate;

    if (!pVirtualMachine->StackPopObject(&oidPlaceable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bIlluminate))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidPlaceable);
    if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
    {
        pObject->AsCArtPlaceable()->SetIlluminated(bIlluminate);
    }
    return 0;
}

// PC 0x00494B30
int CVirtualMachineCommands::ExecuteCommandSetPlotFlag(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    BOOL bPlotFlag;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bPlotFlag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        pObject->SetPlotFlag(bPlotFlag);
    }
    return 0;
}

// PC 0x00494BC0
int CVirtualMachineCommands::ExecuteCommandSetPlotGiver(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    BOOL bPlotGiver;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bPlotGiver))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetPlotGiver(bPlotGiver);
    }
    return 0;
}

// PC 0x00494C50
int CVirtualMachineCommands::ExecuteCommandSetTravelGiver(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidTarget;
    BOOL bEnable;

    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetTravelGiver(bEnable);
    }
    return 0;
}

// PC 0x00494CE0
int CVirtualMachineCommands::ExecuteCommandSetPosition(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    Vector vNewPosition;

    if (!pVirtualMachine->StackPopObject(&oidObject) || !pVirtualMachine->StackPopVector(&vNewPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL)
    {
        pVirtualMachine->StackPushInteger(FALSE);
        return 0;
    }
    pObject->SetPositionFar(vNewPosition, TRUE);
    pVirtualMachine->StackPushInteger(TRUE);
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00494D90
int CVirtualMachineCommands::ExecuteCommandSetQuestActive(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sQuestName;
    CResRef cQuest;
    int nActiveState;

    if (!pVirtualMachine->StackPopString(&sQuestName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nActiveState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuestName;
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CJournal* pJournal = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetJournal();
        if (pJournal != NULL)
        {
            CQuest* pQuest = pJournal->GetQuestByResRef(cQuest);
            if (pQuest != NULL)
            {
                BOOL bActive = nActiveState == 1;
                pQuest->m_bActive = bActive;
            }
            else
            {
                CExoString sError;
                sError.Format("ExecuteCommandSetQuestActive(): Quest \"%s\" Not Found!\n", sQuestName.CStr());
                EXOWARNING(FALSE, sError.CStr());
            }
        }
    }
    return 0;
}

// PC 0x00494F20
int CVirtualMachineCommands::ExecuteCommandSetRecoveryTime(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nRecoveryTime = 0;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nRecoveryTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetRecoveryTime((unsigned short)nRecoveryTime);
        pObject->AsCCreature()->GetCombatAI()->SetCreatureVariables(oidObject, 0);
        pObject->AsCCreature()->GetCombatAI()->SetInitialProbabilities();
    }
    return 0;
}

// PC 0x00494FF0
int CVirtualMachineCommands::ExecuteCommandSetRegisteredScript(int nCommandId, int nParameters)
{
    CExoString sScript;
    CExoString sCutscene;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopString(&sScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1 && !pVirtualMachine->StackPopString(&sCutscene))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (sCutscene.IsEmpty() || g_pAppBase->TestAndSetCutscene(sCutscene))
    {
        g_pAppBase->GetCampaign()->SetRegisteredScript(sScript);
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandHaveSaveGames(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x00495120
int CVirtualMachineCommands::ExecuteCommandSetTaskComplete(int nCommandId, int nParameters)
{
    CExoString sQuest;
    CResRef cQuest;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nTaskGroup;
    int nTaskIdentifier;

    if (!pVirtualMachine->StackPopString(&sQuest))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTaskGroup))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nTaskIdentifier))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    cQuest = sQuest;
    if (g_pAppBase->GetCampaign() != NULL &&
        g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
    {
        CJournal* pJournal = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetJournal();
        if (pJournal != NULL)
        {
            CQuest* pQuest = pJournal->GetQuestByResRef(cQuest);
            if (pQuest != NULL)
            {
                CTask* pTask = pQuest->GetTaskFromTaskGroupByIdentifier(nTaskGroup, nTaskIdentifier);
                if (pTask != NULL)
                {
                    pTask->SetComplete(TRUE);
                }
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS) != NULL)
                {
                    if (pQuest->m_bComplete)
                    {
                        g_pAppBase->GetGuiManager()->GetPlayerStatus()->AddStatus(PLAYER_STATUS_QUEST_COMPLETE, 0.0f, 0);
                    }
                    else
                    {
                        g_pAppBase->GetGuiManager()->GetPlayerStatus()->AddStatus(PLAYER_STATUS_JOURNAL_UPDATED, 0.0f, 0);
                    }
                }
            }
        }
    }
    return 0;
}

// PC 0x004952B0
int CVirtualMachineCommands::ExecuteCommandSetTime(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nHour;
    int nMinute;
    int nSecond;
    int nMillisecond;

    if (!pVirtualMachine->StackPopInteger(&nHour))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nMinute))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSecond))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nMillisecond))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOLOG("SetTime %02d:%02d:%02d.%03d", nHour, nMinute, nSecond, nMillisecond);
    unsigned __int64 nOldTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
    g_pAppBase->GetWorldTimer()->AdvanceToTime(nHour, nMinute, nSecond, nMillisecond);
    unsigned __int64 nTimeChange = g_pAppBase->GetWorldTimer()->GetSnapshotTime() - nOldTime;
    UpdateGameWorldTimerForChangeInGameTimer(nTimeChange, FALSE);
    return 0;
}

// PC 0x004953A0
int CVirtualMachineCommands::ExecuteCommandSetUnselectable(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    BOOL bUnselectable;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bUnselectable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        if (bUnselectable)
        {
            pObject->SetBit(GAMEOBJECT_BIT_UNSELECTABLE);
        }
        else
        {
            pObject->ClearBit(GAMEOBJECT_BIT_UNSELECTABLE);
        }
    }
    return 0;
}

// PC 0x00495420
int CVirtualMachineCommands::ExecuteCommandSetUseDefaultDeathType(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    BOOL bUseDefault = TRUE;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bUseDefault))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->SetUseDefaultDeath(bUseDefault);
    }
    return 0;
}

// PC 0x004954B0
int CVirtualMachineCommands::ExecuteCommandSetUseDefaultStyleAI(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    BOOL bUseDefaultStyleAI = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bUseDefaultStyleAI))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->AsCCreature() != NULL && pObject->AsCPlayerCreature() == NULL)
    {
        pObject->AsCCreature()->SetUseDefaultStyleAI((unsigned char)bUseDefaultStyleAI);
        pObject->AsCCreature()->GetCombatAI()->SetCreatureVariables(oidObject, 0);
        pObject->AsCCreature()->GetCombatAI()->SetInitialProbabilities();
    }
    return 0;
}

// PC 0x00495590
int CVirtualMachineCommands::ExecuteCommandGetUserDefinedEventNumber(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nEventNumber = -1;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        nEventNumber = pObject->GetCGameObject_AI()->m_nUserDefinedEventNumber;
    }
    if (!pVirtualMachine->StackPushInteger(nEventNumber))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0049EBA0
int CVirtualMachineCommands::ExecuteCommandSetVar(int nCommandId, int nParameters)
{
    CExoString sName;
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sValue;

    if (!pVirtualMachine->StackPopString(&sName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nIndex = 0;
    if (!g_pRules->Get2DArrays()->GetGlobalsTable()->GetINTEntry(sName, GLOBALS_COLUMN_ID, &nIndex))
    {
        EXOWARNING(FALSE, (CExoString("Global variable ") + sName + " not found, used in " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName).CStr());
        return GLOBALS_ERROR_NOT_FOUND;
    }
    CExoString sType;
    g_pRules->Get2DArrays()->GetGlobalsTable()->GetCExoStringEntry(sName, GLOBALS_COLUMN_TYPE, &sType);
    switch (nCommandId)
    {
    case COMMAND_SET_GLOBAL_INT:
        {
            int nValue;
            if (!pVirtualMachine->StackPopInteger(&nValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetInt(nIndex, 0, nValue);
                EXOLOG((CExoString("SetGlobalInt called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + nValue).CStr());
            }
        }
        break;
    case COMMAND_SET_GLOBAL_BOOLEAN:
        {
            BOOL bValue;
            if (!pVirtualMachine->StackPopInteger(&bValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                int nBit = nIndex % SCRIPTVAR_BOOLEANS_PER_INT;
                nIndex = (nIndex / SCRIPTVAR_BOOLEANS_PER_INT) | SCRIPTVAR_GLOBAL_OBJECT;
                int nValue = pVarTable->GetInt(nIndex, 0);
                if (bValue)
                {
                    nValue |= (1 << nBit);
                }
                else
                {
                    nValue &= ~(1 << nBit);
                }
                pVarTable->SetInt(nIndex, 0, nValue);
                EXOLOG((CExoString("SetGlobalBoolean called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + bValue).CStr());
            }
        }
        break;
    case COMMAND_SET_GLOBAL_FLOAT:
        {
            float fValue;
            if (!pVirtualMachine->StackPopFloat(&fValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetFloat(nIndex, 0, fValue);
                sValue.Format("%f", fValue);
                EXOLOG((CExoString("SetGlobalFloat called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
            }
        }
        break;
    case COMMAND_ZZ_HIDDEN_SET_GLOBAL_STRING:
        if (!pVirtualMachine->StackPopString(&sValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (pVarTable != NULL)
        {
            pVarTable->SetString(nIndex, 0, sValue);
            EXOLOG((CExoString("SetGlobalString called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
        }
        break;
    case COMMAND_SET_GLOBAL_OBJECT:
        {
            OBJECT_ID oidValue;
            if (!pVirtualMachine->StackPopObject(&oidValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetObject(nIndex, 0, oidValue);
                EXOLOG((CExoString("SetGlobalObject called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + oidValue).CStr());
            }
        }
        break;
    case COMMAND_ZZ_HIDDEN_SET_GLOBAL_LOCATION:
        {
            CScriptLocation* pLocation;
            if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetLocation(nIndex, 0, *pLocation);
                EXOLOG((CExoString("SetGlobalLocation called on ") + sName + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value complex").CStr());
            }
            delete pLocation;
        }
        break;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00495600
int CVirtualMachineCommands::ExecuteCommandSetVarLocal(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CScriptVarTable* pVarTable = g_pAppBase->GetCampaign()->GetVarTable();
    CExoString sValue;
    OBJECT_ID oidObject;
    int nVarNum;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CObjectId oidVarObject(oidObject);
    if (oidVarObject.GetObjectType() == OBJECT_TYPE_PLAYERCREATURE)
    {
        oidVarObject.SetArea(0);
    }
    else if (oidVarObject.GetObjectType() == OBJECT_TYPE_AREA)
    {
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() != NULL)
        {
            oidVarObject.SetArea(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetArea());
        }
        else if (g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
        {
            oidVarObject.SetArea(g_pAppBase->GetCampaign()->GetAreaNumberByTag(g_pAppBase->GetCampaign()->GetActiveArea()->GetTag()));
        }
    }
    EXOASSERTMSG(oidVarObject.GetObjectType() != OBJECT_TYPE_CREATURE || oidVarObject.GetPersistant(), "Error: Calling SetLocalXXX on dynamic object (ie. henchman)");
    if (!pVirtualMachine->StackPopInteger(&nVarNum))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nCommandId)
    {
    case COMMAND_SET_LOCAL_INT:
        {
            int nValue;
            if (!pVirtualMachine->StackPopInteger(&nValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetInt(oidVarObject.GetId(), nVarNum, nValue);
                EXOLOG((CExoString("SetLocalInt called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + nValue).CStr());
            }
        }
        break;
    case COMMAND_SET_LOCAL_BOOLEAN:
        {
            BOOL bValue;
            if (!pVirtualMachine->StackPopInteger(&bValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                int nBit = nVarNum % 16;
                nVarNum = (nVarNum / 16) | 0x8000;
                int nValue = pVarTable->GetInt(oidVarObject.GetId(), nVarNum);
                if (bValue)
                {
                    nValue |= (1 << nBit);
                }
                else
                {
                    nValue &= ~(1 << nBit);
                }
                pVarTable->SetInt(oidVarObject.GetId(), nVarNum, nValue);
                EXOLOG((CExoString("SetLocalBoolean called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + bValue).CStr());
            }
        }
        break;
    case COMMAND_SET_LOCAL_FLOAT:
        {
            float fValue;
            if (!pVirtualMachine->StackPopFloat(&fValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetFloat(oidVarObject.GetId(), nVarNum, fValue);
                sValue.Format("%f", fValue);
                EXOLOG((CExoString("SetLocalFloat called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
            }
        }
        break;
    case COMMAND_ZZ_HIDDEN_SET_LOCAL_STRING:
        if (!pVirtualMachine->StackPopString(&sValue))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (pVarTable != NULL)
        {
            pVarTable->SetString(oidVarObject.GetId(), nVarNum, sValue);
            EXOLOG((CExoString("SetLocalString called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + sValue).CStr());
        }
        break;
    case COMMAND_SET_LOCAL_OBJECT:
        {
            OBJECT_ID oidValue;
            if (!pVirtualMachine->StackPopObject(&oidValue))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetObject(oidVarObject.GetId(), nVarNum, oidValue);
                EXOLOG((CExoString("SetLocalObject called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value " + oidValue).CStr());
            }
        }
        break;
    case COMMAND_ZZ_HIDDEN_SET_LOCAL_LOCATION:
        {
            CScriptLocation* pLocation;
            if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_LOCATION, (void**)&pLocation))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            if (pVarTable != NULL)
            {
                pVarTable->SetLocation(oidVarObject.GetId(), nVarNum, *pLocation);
                EXOLOG((CExoString("SetLocalLocation called on object ") + oidObject + " variable " + nVarNum + " from " + pVirtualMachine->m_aScripts[pVirtualMachine->GetCurrentScript()].m_sName + " value complex").CStr());
            }
            delete pLocation;
        }
        break;
    }
    return 0;
}

// PC 0x00496940
int CVirtualMachineCommands::ExecuteCommandSetXP(int nCommandId, int nParameters)
{
    int nXpAmount;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nXpAmount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nXpAmount >= 0)
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->SetCurrentExperience(nXpAmount);
    }
    return 0;
}

// PC 0x0049FB30
int CVirtualMachineCommands::ExecuteCommandShowAmuletGui(int nCommandId, int nParameters)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->m_cRewardFeedback.Clear();
    }
    CExoString sOnExitScript;

    if (nParameters > 0 && !g_pAppBase->GetVirtualMachine()->StackPopString(&sOnExitScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP) == NULL)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_IN_GAME_LOOP);
    }
    CPanelInGameLoop* pRing = (CPanelInGameLoop*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP);
    pRing->SetActivePage(PANEL_AMULET);
    pRing->SetExitScript(sOnExitScript);
    pRing->LockCurrentPage(TRUE);
    return 0;
}
//
//
//
//

// PC 0x00496990
int CVirtualMachineCommands::ExecuteCommandShowAreaTransGui(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStrRef;
    BOOL bDestroy = FALSE;
    CExoLocString lsText;

    if (!pVirtualMachine->StackPopInteger(&nStrRef) || !pVirtualMachine->StackPopInteger(&bDestroy))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (bDestroy)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AREA_TRANSITION);
    }
    lsText.SetStringRef(nStrRef);
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION) == NULL)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_TRANSITION);
        ((CGuiAreaTransition*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))->SetAreaTransitionText(lsText);
    }
    return 0;
}

// PC 0x00496AD0
int CVirtualMachineCommands::ExecuteCommandShowChapterScreen(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sSound;
    CExoString sBackground;
    Vector vTitleColor;
    Vector vTextColor;
    int nTitle;
    int nText;
    float fScrollSpeed;
    int nSkippable;
    BOOL bOverrideTitleColor = FALSE;
    BOOL bOverrideTextColor = FALSE;
    CExoString sGuiOverride("");
    BOOL bOverrideGUI = FALSE;

    if (!pVirtualMachine->StackPopInteger(&nTitle))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nText))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sSound))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fScrollSpeed))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSkippable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sBackground))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 6)
    {
        if (!pVirtualMachine->StackPopInteger(&bOverrideTitleColor))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pVirtualMachine->StackPopVector(&vTitleColor))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pVirtualMachine->StackPopInteger(&bOverrideTextColor))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pVirtualMachine->StackPopVector(&vTextColor))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (nParameters > 10)
    {
        if (!pVirtualMachine->StackPopInteger(&bOverrideGUI))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (!pVirtualMachine->StackPopString(&sGuiOverride))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (bOverrideGUI)
    {
        g_pAppBase->GetGuiManager()->ShowChapterScreen(nTitle, nText, sSound, fScrollSpeed, nSkippable, sBackground, bOverrideTitleColor, vTitleColor, bOverrideTextColor, vTextColor, FALSE, sGuiOverride);
    }
    else
    {
        g_pAppBase->GetGuiManager()->ShowChapterScreen(nTitle, nText, sSound, fScrollSpeed, nSkippable, sBackground, bOverrideTitleColor, vTitleColor, bOverrideTextColor, vTextColor, FALSE, "chapscreen");
    }
    return 0;
}

// PC 0x00496D40
int CVirtualMachineCommands::ExecuteCommandShowScoreBoard(int nCommandId, int nParameters)
{
    int nBoard;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nBoard))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetGuiManager()->ShowScoreBoard(nBoard);
    return 0;
}

// PC 0x00496D80
int CVirtualMachineCommands::ExecuteCommandShowWorldMap(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sArea;

    if (!pVirtualMachine->StackPopString(&sArea))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetGuiManager()->ShowWorldMap(sArea);
    return 0;
}

// PC 0x00496E40
int CVirtualMachineCommands::ExecuteCommandSignalEvent(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    void* pStructure;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopEngineStructure(STRUCTURE_EVENT, &pStructure))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CScriptEvent* pEvent = (CScriptEvent*)pStructure;
    OBJECT_ID oidCaller = OBJECT_INVALID;
    CGameObject* pCaller;
    if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pCaller) == CObjectStorage::RC_SUCCESS)
    {
        oidCaller = m_oidObjectRunScript;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetGameObject(oidObject, &pObject) == CObjectStorage::RC_SUCCESS)
    {
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, oidCaller, oidObject, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
    }
    return 0;
}

// PC 0x00496F30
int CVirtualMachineCommands::ExecuteCommandSignalWait(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nSemaphoreCount;

    if (!pVirtualMachine->StackPopObject(&oidObject))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSemaphoreCount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        pObject->GetCGameObject_AI()->SignalWait(nSemaphoreCount);
    }
    return 0;
}

// PC 0x00496FC0
int CVirtualMachineCommands::ExecuteCommandSoundObjectPlay(int nCommandId, int nParameters)
{
    OBJECT_ID oidSound;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidSound))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidSound);
    if (pObject != NULL && pObject->AsCSoundObject() != NULL)
    {
        pObject->AsCSoundObject()->Activate();
    }
    return 0;
}

// PC 0x00497030
int CVirtualMachineCommands::ExecuteCommandSoundObjectStop(int nCommandId, int nParameters)
{
    OBJECT_ID oidSound;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidSound))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidSound);
    if (pObject != NULL && pObject->AsCSoundObject() != NULL)
    {
        pObject->AsCSoundObject()->Stop();
    }
    return 0;
}

// PC 0x004970A0
int CVirtualMachineCommands::ExecuteCommandSoundObjectSetPosition(int nCommandId, int nParameters)
{
    Vector vPosition;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidSound;

    if (!pVirtualMachine->StackPopObject(&oidSound))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidSound);
    if (pObject != NULL && pObject->AsCSoundObject() != NULL)
    {
        pObject->AsCSoundObject()->SetPosition(vPosition);
    }
    return 0;
}

// PC 0x00497140
int CVirtualMachineCommands::ExecuteCommandDesignerAssert(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sErrorMessage;
    int nSeverity;
    BOOL bSpawnScriptDebugger;

    if (!pVirtualMachine->StackPopString(&sErrorMessage))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSeverity))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bSpawnScriptDebugger))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

// PC 0x00497200
int CVirtualMachineCommands::ExecuteCommandSpeakOneLinerConversation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sDialogResRef("");
    BOOL bShowText = TRUE;

    if (!pVirtualMachine->StackPopString(&sDialogResRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1)
    {
        if (!pVirtualMachine->StackPopInteger(&bShowText))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        bShowText = (bShowText != FALSE);
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL && !pObject->GetHasDelayedConversation())
    {
        OBJECT_ID oidSelf = pObject->GetId().GetId();
        if (pObject->GetConversationOwner() != oidSelf)
        {
            if (sDialogResRef == "")
            {
                sDialogResRef = pObject->GetCGameObject_AI()->GetConversationResref().GetResRefStr();
            }
            if (!sDialogResRef.IsEmpty())
            {
                pObject->SetHasDelayedConversation(TRUE);
                pObject->GetCGameObject_AI()->AcquireVOSoundBank(sDialogResRef);
                CScriptEvent* pScriptEvent = new CScriptEvent;
                pScriptEvent->m_nType = SCRIPTEVENT_TYPE_ONELINER;
                pScriptEvent->SetString(0, sDialogResRef);
                pScriptEvent->SetInteger(0, bShowText);
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidObjectRunScript, m_oidObjectRunScript, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
            }
        }
    }
    return 0;
}

// PC 0x00497420
int CVirtualMachineCommands::ExecuteCommandStartNewArea(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sAreaTag;

    if (!pVirtualMachine->StackPopString(&sAreaTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sWayPoint;
    if (!pVirtualMachine->StackPopString(&sWayPoint))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->SetPendingNewArea(sAreaTag.LowerCase(), sWayPoint.LowerCase());
    return 0;
}

// PC 0x00497540
int CVirtualMachineCommands::ExecuteCommandStoreFXStates(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->StoreFXStates();
    return 0;
}

// PC 0x00497560
int CVirtualMachineCommands::ExecuteCommandStringConversions(int nCommandId, int nParameters)
{
    CExoString sNumber;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bSuccess;

    if (!pVirtualMachine->StackPopString(&sNumber))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nCommandId == COMMAND_STRING_TO_INT)
    {
        bSuccess = pVirtualMachine->StackPushInteger(atoi(sNumber.CStr()));
    }
    else
    {
        bSuccess = pVirtualMachine->StackPushFloat((float)atof(sNumber.CStr()));
    }
    if (!bSuccess)
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandAnimateNoise(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x00497650
int CVirtualMachineCommands::ExecuteCommandStopConversation(int nCommandId, int nParameters)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript);
    if (pObject != NULL && pObject->GetCGameObject_AI() != NULL)
    {
        pObject->GetCGameObject_AI()->StopConversation();
    }
    return 0;
}

// PC 0x004976A0
int CVirtualMachineCommands::ExecuteCommandSubCombatEnd(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            pObject->AsCTrigger()->GetCombatAreaInfo()->StopSubCombat();
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x00497730
int CVirtualMachineCommands::ExecuteCommandSurrenderToEnemies(int nCommandId, int nParameters)
{
    if (m_bValidObjectRunScript == TRUE)
    {
        CGameObject* pObject;
        if (g_pAppBase->GetCampaign()->GetGameObject(m_oidObjectRunScript, &pObject) == CObjectStorage::RC_SUCCESS &&
            pObject->AsCCreature() != NULL &&
            pObject->AsCPlayerCreature() == NULL &&
            pObject->AsCCreature() != NULL)
        {
            pObject->AsCCreature()->SurrenderToEnemies();
        }
        g_pAppBase->DeactivateCombatMode(CObjectId::INVALID_ID);
    }
    return 0;
}

// PC 0x004977C0
int CVirtualMachineCommands::ExecuteCommandTakeGoldFromPlayer(int nCommandId, int nParameters)
{
    int nAmount;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nAmount))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nAmount > 0)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            pPlayer->SubtractMoney(nAmount);
        }
    }
    return 0;
}

// PC 0x00497810
int CVirtualMachineCommands::ExecuteCommandTimeConversions(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    float fSeconds = 0.0f;
    int nTime;

    if (!pVirtualMachine->StackPopInteger(&nTime))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    switch (nCommandId)
    {
    case COMMAND_ROUNDS_TO_SECONDS:
        fSeconds = nTime * 6.0f;
        break;
    case COMMAND_HOURS_TO_SECONDS:
        fSeconds = (float)g_pAppBase->GetWorldTimer()->m_nMinutesPerHour * nTime * 60.0f;
        break;
    case COMMAND_TURNS_TO_SECONDS:
        fSeconds = nTime * 60.0f;
        break;
    }
    if (!pVirtualMachine->StackPushFloat(fSeconds))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004978C0
int CVirtualMachineCommands::ExecuteCommandToggleDistortion(int nCommandId, int nParameters)
{
    BOOL bEnable;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    EXOWARNING(FALSE, "ToggleDistortion incomplete. Bug Dan Hein");
    return 0;
}

// PC 0x00497910
int CVirtualMachineCommands::ExecuteCommandToggleHexGridPatch(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidObject;
    int nToggle;
    int nResult = 0;
    BOOL bToggled = FALSE;

    BOOL bPoppedObject = pVirtualMachine->StackPopObject(&oidObject);
    BOOL bPoppedToggle = pVirtualMachine->StackPopInteger(&nToggle);
    if (bPoppedObject && bPoppedToggle)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
        if (pObject != NULL && pObject->AsCArtPlaceable() != NULL)
        {
            bToggled = pObject->AsCArtPlaceable()->ToggleHexGridPatch(nToggle);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushInteger(bToggled))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return nResult;
}

// PC 0x004979B0
int CVirtualMachineCommands::ExecuteCommandToggleNoise(int nCommandId, int nParameters)
{
    BOOL bOnOff;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bOnOff))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (bOnOff)
    {
        AurEnableScanNoise();
    }
    else
    {
        AurDisableScanNoise();
    }
    return 0;
}

// PC 0x004979F0
int CVirtualMachineCommands::ExecuteCommandTransformHenchman(int nCommandId, int nParameters)
{
    int nHenchIndex = 0;
    int nNewHenchIndex = 0;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nHenchIndex) || !pVirtualMachine->StackPopInteger(&nNewHenchIndex))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        pPlayer->TransformHenchman(nHenchIndex, nNewHenchIndex);
    }
    return 0;
}

// PC 0x00497A70
int CVirtualMachineCommands::ExecuteCommandUnloadRoom(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bUnloaded = FALSE;
    CExoString sRoomname;

    if (!pVirtualMachine->StackPopString(&sRoomname))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign() != NULL && g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
    {
        CResRef cRoom(sRoomname);
        bUnloaded = g_pAppBase->GetCampaign()->GetActiveArea()->UnloadRoom(cRoom);
    }
    if (!pVirtualMachine->StackPushInteger(bUnloaded))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00497B70
int CVirtualMachineCommands::ExecuteCommandUnlockCombatTarget(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bUnlocked = FALSE;
    OBJECT_ID oidCreature;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->GetTargetingSystem()->UnlockTarget();
        bUnlocked = TRUE;
    }
    if (!pVirtualMachine->StackPushInteger(bUnlocked))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00497BF0
int CVirtualMachineCommands::ExecuteCommandVector(int nCommandId, int nParameters)
{
    Vector vVector;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopFloat(&vVector.m_fX) || !pVirtualMachine->StackPopFloat(&vVector.m_fY) || !pVirtualMachine->StackPopFloat(&vVector.m_fZ))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPushVector(vVector))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00497C90
int CVirtualMachineCommands::ExecuteCommandVectorConversions(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (nCommandId == COMMAND_VECTOR_TO_ANGLE)
    {
        Vector vVector;
        float fAngle;

        if (!pVirtualMachine->StackPopVector(&vVector))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        vVector = normalize(vVector);
        fAngle = (float)acos(vVector.m_fX);
        if (vVector.m_fY < 0.0f)
        {
            fAngle = 360.0f - fAngle;
        }
        if (!pVirtualMachine->StackPushFloat(fAngle))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    else if (nCommandId == COMMAND_ANGLE_TO_VECTOR)
    {
        Vector vVector;
        float fAngle;

        if (!pVirtualMachine->StackPopFloat(&fAngle))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        vVector.m_fX = (float)cos(fAngle * (float)DEGREES_TO_RADIANS);
        vVector.m_fY = (float)sin(fAngle * (float)DEGREES_TO_RADIANS);
        vVector.m_fZ = 0.0f;
        if (!pVirtualMachine->StackPushVector(vVector))
        {
            return VM_ERROR_STACK_OVERFLOW;
        }
    }
    return 0;
}

// PC 0x00497DF0
int CVirtualMachineCommands::ExecuteCommandVectorMagnitude(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vVector;

    if (!pVirtualMachine->StackPopVector(&vVector))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    float fMagnitude = magnitude(vVector);
    if (!pVirtualMachine->StackPushFloat(fMagnitude))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00497E70
int CVirtualMachineCommands::ExecuteCommandVectorNormalize(int nCommandId, int nParameters)
{
    Vector vVector;
    Vector vResult;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopVector(&vVector))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!equal(vVector, Vector()))
    {
        vResult = normalize(vVector);
    }
    if (!pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004A0690
int CVirtualMachineCommands::ExecuteCommandWriteToScoreBoard(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sName;
    int nBoard;
    int nScore;

    if (!pVirtualMachine->StackPopInteger(&nBoard))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sName))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nScore))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CExoString sFile;
    g_pRules->Get2DArrays()->GetScoreBoardsTable()->GetCExoStringEntry(nBoard, SCOREBOARD_COLUMN_SCOREFILE, &sFile);
    CScoreList cScoreList;
    cScoreList.Load(sFile, TRUE);
    CScoreEntry* pEntry = new CScoreEntry;
    pEntry->m_nScore = nScore;
    pEntry->m_sName.SetString(sName);
    cScoreList.m_lEntries.Add(pEntry);
    cScoreList.Save(sFile);
    return 0;
}

// PC 0x00497F70
int CVirtualMachineCommands::ExecuteCommandSpeedBlur(int nCommandId, int nParameters)
{
    if (nCommandId == COMMAND_START_SPEED_BLUR)
    {
        AurEnableSpeedBlur();
    }
    else
    {
        AurDisableSpeedBlur();
    }
    return 0;
}

// PC 0x00497F90
int CVirtualMachineCommands::ExecuteCommandStartCutscene(int nCommandId, int nParameters)
{
    BOOL bWideScreen = TRUE;
    BOOL bEnableInput = FALSE;
    OBJECT_ID oidConversationOwner;
    float fSnapAngle;
    float fSnapRange;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidConversationOwner))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 1 && !pVirtualMachine->StackPopInteger(&bWideScreen))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    fSnapAngle = -1.0f;
    fSnapRange = -1.0f;
    if (nParameters > 2 && (!pVirtualMachine->StackPopFloat(&fSnapAngle) || !pVirtualMachine->StackPopFloat(&fSnapRange)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 4 && !pVirtualMachine->StackPopInteger(&bEnableInput))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->StartCutscene(oidConversationOwner, bWideScreen, TRUE, fSnapAngle, fSnapRange, bEnableInput);
    return 0;
}

// PC 0x00498070
int CVirtualMachineCommands::ExecuteCommandStartCutsceneAudio(int nCommandId, int nParameters)
{
    CExoString sSoundCue;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sSoundCue))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pExoSound->PlayCutsceneAudio(sSoundCue);
    return 0;
}

// PC 0x00498110
int CVirtualMachineCommands::ExecuteCommandEndCutscene(int nCommandId, int nParameters)
{
    BOOL bWideScreen = TRUE;
    BOOL bResetCamPos = TRUE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (nParameters > 0 && (!pVirtualMachine->StackPopInteger(&bWideScreen) ||
        (nParameters > 1 && !pVirtualMachine->StackPopInteger(&bResetCamPos))))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->EndCutscene(bWideScreen, TRUE, bResetCamPos);
    return 0;
}

// PC 0x004A0850
int CVirtualMachineCommands::ExecuteCommandEndGame(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sEndMovie;
    if (!pVirtualMachine->StackPopString(&sEndMovie))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }

    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN);
    CPanelLoadingScreen* pLoadingScreen = g_pAppBase->GetGuiManager()->GetLoadingScreen();
    pLoadingScreen->SetMovieName(sEndMovie);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetSteps(1);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetCurrentStep(0);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
    g_pAppBase->GetGuiManager()->GetLoadingScreen()->UpdateLabel(STRREF_INVALID, TRUE);
    int nScreenIndex = g_pAppBase->GetGuiManager()->GetLoadingScreen()->GetScreenIndex();
    int nMovieIndex = g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_nMovieIndex;
    UpdateScreen(FALSE, TRUE);
    CRebootInfo* pRebootInfo = new CRebootInfoEndGame;
    pRebootInfo->SetScreenIndex(nScreenIndex);
    pRebootInfo->SetMovieIndex(nMovieIndex);
    g_pAppBase->SetRebootInfo(pRebootInfo);
    return 0;
}

//

// PC 0x004981A0
int CVirtualMachineCommands::ExecuteCommandCutsceneTargetPosition(int nCommandId, int nParameters)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    float fTime;
    BOOL bPauseConversation = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopVector(&vPosition) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->TargetPosition(vPosition, fTime, bPauseConversation != FALSE);
    }
    return 0;
}

// PC 0x00498260
int CVirtualMachineCommands::ExecuteCommandCutsceneTargetMidpoint(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;
    OBJECT_ID oidTarget2;
    float fTime;
    BOOL bPauseConversation = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopObject(&oidTarget2) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->TargetMidpoint(oidTarget, oidTarget2, fTime, bPauseConversation != FALSE);
    }
    return 0;
}

// PC 0x00498320
int CVirtualMachineCommands::ExecuteCommandCutsceneTargetObject(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;
    float fTime;
    float fOffset = 0.0f;
    BOOL bPauseConversation = FALSE;
    int nTrackStyle = 0;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (nParameters == 3)
    {
        if (!pVirtualMachine->StackPopObject(&oidTarget) ||
            !pVirtualMachine->StackPopFloat(&fTime) ||
            !pVirtualMachine->StackPopInteger(&bPauseConversation))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else if (!pVirtualMachine->StackPopObject(&oidTarget) ||
             !pVirtualMachine->StackPopFloat(&fTime) ||
             !pVirtualMachine->StackPopFloat(&fOffset) ||
             !pVirtualMachine->StackPopInteger(&nTrackStyle) ||
             !pVirtualMachine->StackPopInteger(&bPauseConversation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->TargetObject(oidTarget, fTime, fOffset, nTrackStyle, bPauseConversation != FALSE);
    }
    return 0;
}

// PC 0x00498430
int CVirtualMachineCommands::ExecuteCommandCutsceneMoveToPosition(int nCommandId, int nParameters)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    float fOffset;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopVector(&vPosition) ||
        !pVirtualMachine->StackPopFloat(&fOffset) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 5 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->MoveToPosition(vPosition, fOffset, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x00498540
int CVirtualMachineCommands::ExecuteCommandCutsceneMoveToObject(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;
    float fOffset;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopFloat(&fOffset) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 5 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->MoveToObject(oidTarget, fOffset, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x00498630
int CVirtualMachineCommands::ExecuteCommandCutsceneOrbitPosition(int nCommandId, int nParameters)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    float fSpeed;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopVector(&vPosition) || !pVirtualMachine->StackPopFloat(&fSpeed))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->OrbitPosition(vPosition, fSpeed);
    }
    return 0;
}

// PC 0x004986D0
int CVirtualMachineCommands::ExecuteCommandCutsceneOrbitObject(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;
    float fSpeed;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopFloat(&fSpeed))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->OrbitObject(oidTarget, fSpeed);
    }
    return 0;
}

// PC 0x00498750
int CVirtualMachineCommands::ExecuteCommandCutsceneWaitOnSoundReady(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    BOOL bPause = FALSE;

    if (!pVirtualMachine->StackPopInteger(&bPause))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutsceneWaitOnSoundReady(bPause != FALSE);
    }
    return 0;
}

// PC 0x004987B0
int CVirtualMachineCommands::ExecuteCommandCutscenePlayAnimation(int nCommandId, int nParameters)
{
    CExoString sModel;
    CExoString sAnimation;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sModel) || !pVirtualMachine->StackPopString(&sAnimation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

// PC 0x00498880
int CVirtualMachineCommands::ExecuteCommandCutscenePropAttach(int nCommandId, int nParameters)
{
    CExoString sPropTag;
    CExoString sAttachTarget;
    CExoString sPart;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sPropTag) ||
        !pVirtualMachine->StackPopString(&sAttachTarget) ||
        !pVirtualMachine->StackPopString(&sPart))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutscenePropAttach(sPropTag, sAttachTarget, sPart);
    }
    return 0;
}

// PC 0x004989C0
int CVirtualMachineCommands::ExecuteCommandCutscenePropDetach(int nCommandId, int nParameters)
{
    CExoString sPropTag;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sPropTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutscenePropDetach(sPropTag);
    }
    return 0;
}

// PC 0x00498A70
int CVirtualMachineCommands::ExecuteCommandCutscenePropLoad(int nCommandId, int nParameters)
{
    CExoString sResRef;
    CExoString sPropTag;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sResRef) || !pVirtualMachine->StackPopString(&sPropTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        CResRef cResRef(sResRef.CStr());
        g_pAppBase->GetCampaign()->CutscenePropLoad(cResRef, sPropTag);
    }
    return 0;
}

// PC 0x00498B80
int CVirtualMachineCommands::ExecuteCommandCutscenePropPlayAnimation(int nCommandId, int nParameters)
{
    CExoString sPropTag;
    CExoString sAnimation;
    BOOL bLooping = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sPropTag) ||
        !pVirtualMachine->StackPopString(&sAnimation) ||
        !pVirtualMachine->StackPopInteger(&bLooping))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutscenePropPlayAnimation(sPropTag, sAnimation, bLooping != FALSE);
    }
    return 0;
}

// PC 0x00498C90
int CVirtualMachineCommands::ExecuteCommandCutscenePropSetPosition(int nCommandId, int nParameters)
{
    CExoString sPropTag;
    Vector vPosition(0.0f, 0.0f, 0.0f);

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sPropTag) || !pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutscenePropSetPosition(sPropTag, vPosition);
    }
    return 0;
}

// PC 0x00498D90
int CVirtualMachineCommands::ExecuteCommandCutscenePropSetOrientation(int nCommandId, int nParameters)
{
    CExoString sPropTag;
    Vector vOrientation(0.0f, 0.0f, 0.0f);

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sPropTag) || !pVirtualMachine->StackPopVector(&vOrientation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        Quaternion qOrientation = YawPitchRoll(vOrientation.m_fX, vOrientation.m_fY, vOrientation.m_fZ);
        g_pAppBase->GetCampaign()->CutscenePropSetOrientation(sPropTag, qOrientation);
    }
    return 0;
}

// PC 0x00498EA0
int CVirtualMachineCommands::ExecuteCommandCutscenePropUnload(int nCommandId, int nParameters)
{
    CExoString sPropTag;

    if (!g_pAppBase->GetVirtualMachine()->StackPopString(&sPropTag))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutscenePropUnload(sPropTag);
    }
    return 0;
}

// PC 0x00498F50
int CVirtualMachineCommands::ExecuteCommandCutsceneTruck(int nCommandId, int nParameters)
{
    float fDistance;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fDistance) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Truck(fDistance, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x00499010
int CVirtualMachineCommands::ExecuteCommandCutsceneDolly(int nCommandId, int nParameters)
{
    float fDistance;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fDistance) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Dolly(fDistance, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x004990D0
int CVirtualMachineCommands::ExecuteCommandCutsceneEnableAllTriggers(int nCommandId, int nParameters)
{
    BOOL bEnable;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->CutsceneEnableAllTriggers(bEnable);
    return 0;
}

// PC 0x00499110
int CVirtualMachineCommands::ExecuteCommandCutsceneForceAnimation(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget;
    BOOL bForce;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget) || !pVirtualMachine->StackPopInteger(&bForce))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            if (bForce)
            {
                if (pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY) != NULL)
                {
                    pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->EnableInCutscene();
                }
                if (pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD) != NULL)
                {
                    pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD)->EnableInCutscene();
                }
            }
            else
            {
                if (pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY) != NULL)
                {
                    pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->DisableInCutscene();
                }
                if (pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD) != NULL)
                {
                    pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_HEAD)->DisableInCutscene();
                }
            }
        }
    }
    return 0;
}

// PC 0x00499290
int CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectHeight(int nCommandId, int nParameters)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    OBJECT_ID oidTarget;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pObject != NULL && pObject->GetAnimBase() != NULL)
        {
            if (pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY) != NULL)
            {
                pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->GetPartPosition("camerahook", &vPosition, &qOrientation);
                if (pObject->GetCGameObject_Positional() != NULL)
                {
                    vPosition.m_fZ -= pObject->GetCGameObject_Positional()->GetPosition().m_fZ;
                }
            }
        }
    }
    if (!pVirtualMachine->StackPushFloat(vPosition.m_fZ))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004993C0
int CVirtualMachineCommands::ExecuteCommandCutsceneGetDialogSide(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nSide = 0;

    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        nSide = g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->m_nDialogSide;
    }
    if (!pVirtualMachine->StackPushInteger(nSide))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00499400
int CVirtualMachineCommands::ExecuteCommandCutsceneGetPositionOrientation(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    Vector vResult(0.0f, 0.0f, 0.0f);

    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        if (nCommandId == COMMAND_CUTSCENE_GET_POSITION)
        {
            CCutsceneCamera* pCutsceneCameraBehavior = g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior();
            Vector vPosition = pCutsceneCameraBehavior->m_pCamera->GetPosition();
            vResult = vPosition;
        }
        else
        {
            vResult = g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->GetYawPitchRoll();
        }
    }
    if (!pVirtualMachine->StackPushVector(vResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004994B0
int CVirtualMachineCommands::ExecuteCommandCutsceneGetSpeakerListener(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CObjectId oidResult;

    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        if (nCommandId == COMMAND_CUTSCENE_GET_SPEAKER)
        {
            oidResult = g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->GetSpeaker();
        }
        else
        {
            oidResult = g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->GetListener();
        }
    }
    if (!pVirtualMachine->StackPushObject(oidResult.GetId()))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00499520
int CVirtualMachineCommands::ExecuteCommandCutsceneGetObjectAnim(int nCommandId, int nParameters)
{
    int nAnimation = 0;
    OBJECT_ID oidTarget;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            CAnimationSystem* pAnimationSystem = g_pAppBase->m_pAnimationSystem;
            EXOASSERT(pAnimationSystem);
            CAnimation* pAnimation = pAnimationSystem->GetCurrentAnimation(pObject);
            if (pAnimation != NULL)
            {
                nAnimation = pAnimation->m_nAnimation;
            }
        }
    }
    if (!pVirtualMachine->StackPushInteger(nAnimation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x004995E0
int CVirtualMachineCommands::ExecuteCommandCutsceneBoom(int nCommandId, int nParameters)
{
    float fDistance;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fDistance) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Boom(fDistance, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x004996A0
int CVirtualMachineCommands::ExecuteCommandCutscenePan(int nCommandId, int nParameters)
{
    float fDegrees;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fDegrees) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Pan(fDegrees, fTime, bPauseConversation != FALSE, FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x00499760
int CVirtualMachineCommands::ExecuteCommandCutsceneTilt(int nCommandId, int nParameters)
{
    float fDegrees;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fDegrees) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Tilt(fDegrees, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x00499820
int CVirtualMachineCommands::ExecuteCommandCutsceneRoll(int nCommandId, int nParameters)
{
    float fDegrees;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fDegrees) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Bank(fDegrees, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x004998E0
int CVirtualMachineCommands::ExecuteCommandCutsceneResetZoomOnConversation(int nCommandId, int nParameters)
{
    BOOL bReset = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bReset))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

// PC 0x00499910
int CVirtualMachineCommands::ExecuteCommandCutsceneZoom(int nCommandId, int nParameters)
{
    float fAmount;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fAmount) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Zoom(fAmount, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x004999D0
int CVirtualMachineCommands::ExecuteCommandCutsceneWaypointOrientation(int nCommandId, int nParameters)
{
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    OBJECT_ID oidCameraWaypoint;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidCameraWaypoint))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject;
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0 &&
        (pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCameraWaypoint)) != NULL &&
        pObject->AsCCameraWaypoint() != NULL)
    {
        vOrientation = ((CCameraWaypoint*)pObject)->m_cPositional.GetOrientation();
    }
    if (!pVirtualMachine->StackPushVector(vOrientation))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x00499A90
int CVirtualMachineCommands::ExecuteCommandCutsceneClearTarget(int nCommandId, int nParameters)
{
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->ClearTarget(FALSE);
    }
    return 0;
}

// PC 0x00499AC0
int CVirtualMachineCommands::ExecuteCommandCutsceneStopOrbit(int nCommandId, int nParameters)
{
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->StopOrbit();
    }
    return 0;
}

// PC 0x00499AF0
int CVirtualMachineCommands::ExecuteCommandCutsceneStop(int nCommandId, int nParameters)
{
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->Stop();
    }
    return 0;
}

// PC 0x00499B20
int CVirtualMachineCommands::ExecuteCommandCutsceneSetZoom(int nCommandId, int nParameters)
{
    float fValue;
    float fTime;
    BOOL bPauseConversation = FALSE;
    BOOL bSmooth = FALSE;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopFloat(&fValue) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation) ||
        (nParameters == 4 && !pVirtualMachine->StackPopInteger(&bSmooth)))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->SetZoom(fValue, fTime, bPauseConversation != FALSE, bSmooth != FALSE);
    }
    return 0;
}

// PC 0x00499BE0
int CVirtualMachineCommands::ExecuteCommandCutsceneLoadWaypoint(int nCommandId, int nParameters)
{
    float fTime = 0.0f;
    BOOL bQueued = FALSE;
    BOOL bSmooth = FALSE;
    OBJECT_ID oidCameraWaypoint;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (nParameters == 2)
    {
        if (!pVirtualMachine->StackPopObject(&oidCameraWaypoint) || !pVirtualMachine->StackPopFloat(&fTime))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        bQueued = FALSE;
    }
    else if (nParameters == 3)
    {
        if (!pVirtualMachine->StackPopObject(&oidCameraWaypoint) ||
            !pVirtualMachine->StackPopFloat(&fTime) ||
            !pVirtualMachine->StackPopInteger(&bQueued))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    else
    {
        if (!pVirtualMachine->StackPopObject(&oidCameraWaypoint) ||
            !pVirtualMachine->StackPopFloat(&fTime) ||
            !pVirtualMachine->StackPopInteger(&bQueued) ||
            !pVirtualMachine->StackPopInteger(&bSmooth))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0 && oidCameraWaypoint != CObjectId::INVALID_ID)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->LoadCameraWaypoint(oidCameraWaypoint, fTime, bQueued, bSmooth);
    }
    return 0;
}

// PC 0x00499D10
int CVirtualMachineCommands::ExecuteCommandConsoleCommand(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sCommand;

    if (!pVirtualMachine->StackPopString(&sCommand))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandCutsceneLoadRim(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sRim;

    if (!pVirtualMachine->StackPopString(&sRim))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandCutsceneUnloadRim(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sRim;

    if (!pVirtualMachine->StackPopString(&sRim))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

// PC 0x00499DA0
int CVirtualMachineCommands::ExecuteCommandCutsceneSetOrientation(int nCommandId, int nParameters)
{
    Vector vYawPitchRoll(0.0f, 0.0f, 0.0f);
    float fTime;
    BOOL bPauseConversation;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopVector(&vYawPitchRoll) ||
        !pVirtualMachine->StackPopFloat(&fTime) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->SetOrientation(CAurCamera::GetLookAtOrientation(vYawPitchRoll, zaxis), fTime, FALSE);
    }
    return 0;
}

// PC 0x00499E70
int CVirtualMachineCommands::ExecuteCommandCutsceneCameraAnimation(int nCommandId, int nParameters)
{
    CExoString sModel;
    CExoString sAnimation;
    float fFOV;
    BOOL bLoopingAnimation;
    BOOL bPauseConversation;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopString(&sModel) ||
        !pVirtualMachine->StackPopString(&sAnimation) ||
        !pVirtualMachine->StackPopFloat(&fFOV) ||
        !pVirtualMachine->StackPopInteger(&bLoopingAnimation) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutsceneCameraAnimation(sModel, sAnimation, fFOV, bLoopingAnimation, bPauseConversation);
    }
    return 0;
}

// PC 0x00499FC0
int CVirtualMachineCommands::ExecuteCommandCutsceneStuntAnimation(int nCommandId, int nParameters)
{
    CObjectId oidTarget;
    CExoString sModel;
    CExoString sAnimation;
    BOOL bLoopingAnimation;
    BOOL bMoveToOrigin;
    BOOL bPauseConversation;
    float fTargetScale = 1.0f;
    float fUnused = 1.0f;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget.m_nId) ||
        !pVirtualMachine->StackPopString(&sModel) ||
        !pVirtualMachine->StackPopString(&sAnimation) ||
        !pVirtualMachine->StackPopInteger(&bLoopingAnimation) ||
        !pVirtualMachine->StackPopInteger(&bMoveToOrigin) ||
        !pVirtualMachine->StackPopInteger(&bPauseConversation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 6)
    {
        if (!pVirtualMachine->StackPopFloat(&fTargetScale))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
        if (nParameters > 7 && !pVirtualMachine->StackPopFloat(&fUnused))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        g_pAppBase->GetCampaign()->CutsceneStuntModelAnimation(oidTarget, sModel, sAnimation, bLoopingAnimation, bMoveToOrigin, bPauseConversation, fTargetScale);
    }
    return 0;
}

// PC 0x0049A1B0
int CVirtualMachineCommands::ExecuteCommandCutsceneSetStuntPosition(int nCommandId, int nParameters)
{
    CObjectId oidTarget;
    Vector vPosition(0.0f, 0.0f, 0.0f);

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget.m_nId) || !pVirtualMachine->StackPopVector(&vPosition))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            pObject->SetPositionFar(vPosition, FALSE);
        }
    }
    return 0;
}

// PC 0x0049A250
int CVirtualMachineCommands::ExecuteCommandCutsceneAnimScale(int nCommandId, int nParameters)
{
    CObjectId oidTarget;
    float fScale = 0.0f;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget.m_nId) || !pVirtualMachine->StackPopFloat(&fScale))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            pObject->GetAnimBase()->GetModel(CANIMBASE_CREATURE_BODY)->SetOverrideAnimScale(fScale);
        }
    }
    return 0;
}

// PC 0x0049A2F0
int CVirtualMachineCommands::ExecuteCommandCutsceneSetStuntOrientation(int nCommandId, int nParameters)
{
    CObjectId oidTarget;
    Vector vOrientation(0.0f, 0.0f, 0.0f);

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidTarget.m_nId) || !pVirtualMachine->StackPopVector(&vOrientation))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            if (pObject->AsCCreature() != NULL)
            {
                ((CCreature*)pObject)->SetOrientation(vOrientation, TRUE, FALSE, 360.0f);
            }
            else if (pObject->GetCGameObject_Positional() != NULL)
            {
                pObject->GetCGameObject_Positional()->SetOrientation(vOrientation);
            }
        }
    }
    return 0;
}

// PC 0x0049A3E0
int CVirtualMachineCommands::ExecuteCommandCutsceneDialogShot(int nCommandId, int nParameters)
{
    int nShotType;
    int nShotLength;
    int nEmphasis;
    float fHeight;
    BOOL bReactive;
    OBJECT_ID oidSpeaker = CObjectId::INVALID_ID;
    OBJECT_ID oidListener = CObjectId::INVALID_ID;
    int nMode;
    int nSide;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopInteger(&nShotType) ||
        !pVirtualMachine->StackPopInteger(&nShotLength) ||
        !pVirtualMachine->StackPopInteger(&nEmphasis) ||
        !pVirtualMachine->StackPopFloat(&fHeight) ||
        !pVirtualMachine->StackPopInteger(&bReactive) ||
        (nParameters >= 7 && (!pVirtualMachine->StackPopObject(&oidSpeaker) || !pVirtualMachine->StackPopObject(&oidListener))))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    nMode = 0;
    if (nParameters >= 8 && !pVirtualMachine->StackPopInteger(&nMode))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    nSide = 0;
    if (nParameters == 9 && !pVirtualMachine->StackPopInteger(&nSide))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nResult = 0;
    if (g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        nResult = g_pAppBase->GetCampaign()->GetCutsceneCameraBehavior()->DialogShotCamera(nShotType, nShotLength, nEmphasis, fHeight, bReactive != FALSE, oidSpeaker, oidListener, nMode, nSide);
    }
    if (nCommandId == COMMAND_CUTSCENE_DIALOG_SHOT_VERIFIED && !pVirtualMachine->StackPushInteger(nResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049A580
int CVirtualMachineCommands::ExecuteCommandGetOwner(int nCommandId, int nParameters)
{
    OBJECT_ID oidObjectToCheck;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (!pVirtualMachine->StackPopObject(&oidObjectToCheck))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObjectToCheck);
    OBJECT_ID oidOwner = (pObject != NULL && pObject->AsCArtPlaceable() != NULL) ? pObject->AsCArtPlaceable()->GetOwner().GetId() : CObjectId::INVALID_OID.GetId();
    if (!pVirtualMachine->StackPushObject(oidOwner))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0049A620
int CVirtualMachineCommands::ExecuteCommandGetPCAlignment(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    EXOWARNING(FALSE, "GetPCAlignment command should not be used! Use GetGoodEvilValue instead.");
    if (!pVirtualMachine->StackPushInteger(ALIGNMENT_NEUTRAL))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0049A660
int CVirtualMachineCommands::ExecuteCommandGetIsTimeOfDay(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CWorldTimer* pWorldTimer = g_pAppBase->GetWorldTimer();
    BOOL bResult = FALSE;

    if (pWorldTimer != NULL)
    {
        switch (nCommandId)
        {
        case COMMAND_GET_IS_DAY:
            if (pWorldTimer->IsDay())
            {
                bResult = TRUE;
            }
            break;
        case COMMAND_GET_IS_NIGHT:
            if (pWorldTimer->IsNight())
            {
                bResult = TRUE;
            }
            break;
        case COMMAND_GET_IS_DAWN:
            if (pWorldTimer->IsDawn())
            {
                bResult = TRUE;
            }
            break;
        case COMMAND_GET_IS_DUSK:
            if (pWorldTimer->IsDusk())
            {
                bResult = TRUE;
            }
            break;
        default:
            EXOWARNING(FALSE, "Invalid command");
            break;
        }
    }
    if (!pVirtualMachine->StackPushInteger(bResult))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049A720
int CVirtualMachineCommands::ExecuteCommandSetCreatureFullShadow(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL && pCreature->GetAppearance() != NULL)
    {
        pCreature->GetAppearance()->EnableFullShadows();
    }
    return 0;
}

// PC 0x0049A780
int CVirtualMachineCommands::ExecuteCommandSetCreatureHalfShadow(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL && pCreature->GetAppearance() != NULL)
    {
        pCreature->GetAppearance()->EnableHalfShadows();
    }
    return 0;
}

// PC 0x0049A7E0
int CVirtualMachineCommands::ExecuteCommandSetCreatureIllumination(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    float fDuration;
    Vector vColor(0.0f, 0.0f, 0.0f);

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopVector(&vColor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CObjectId oidTarget = oidCreature;
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    CCreature* pCreature = pCampaign->GetCreature(oidTarget);
    if (pCreature == NULL && pCampaign->GetPlayerCreature()->GetId().GetId() == oidCreature)
    {
        pCreature = pCampaign->GetPlayerCreature();
    }
    if (pCreature != NULL)
    {
        pCreature->IlluminationSet(vColor, fDuration);
    }
    return 0;
}

// PC 0x0049A8B0
int CVirtualMachineCommands::ExecuteCommandSetCreatureStatus(int nCommandId, int nParameters)
{
    int nPercentToChange;

    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    if (nCommandId == COMMAND_EFFECT_SLOWED && !pVirtualMachine->StackPopInteger(&nPercentToChange))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameEffect cEffect;
    return pVirtualMachine->StackPushEngineStructure(STRUCTURE_EFFECT, &cEffect) ? 0 : VM_ERROR_STACK_OVERFLOW;
}

// PC 0x0049A970
int CVirtualMachineCommands::ExecuteCommandSetCombatAreaActive(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    int nActive = 0;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) && g_pAppBase->GetVirtualMachine()->StackPopInteger(&nActive))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            CTrigger* pTrigger = pObject->AsCTrigger();
            pTrigger->GetCombatAreaInfo()->SetActive(nActive);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049AA20
int CVirtualMachineCommands::ExecuteCommandSetCombatAreaEnterable(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    BOOL bEnterable = FALSE;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) && g_pAppBase->GetVirtualMachine()->StackPopInteger(&bEnterable))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            pObject->AsCTrigger()->GetCombatAreaInfo()->m_bEnterable = bEnterable;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0048AA20
int CVirtualMachineCommands::ExecuteCommandSoundObjectSetVolume(int nCommandId, int nParameters)
{
    return 0;
}

// PC 0x0049AAD0
int CVirtualMachineCommands::ExecuteCommandSetCombatAreaExitable(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    BOOL bExitable = FALSE;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) && g_pAppBase->GetVirtualMachine()->StackPopInteger(&bExitable))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            CTrigger* pTrigger = pObject->AsCTrigger();
            pTrigger->GetCombatAreaInfo()->SetExitable(bExitable);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049AB80
int CVirtualMachineCommands::ExecuteCommandAddCombatAreaParticipant(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    OBJECT_ID oidParticipant = OBJECT_INVALID;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) && g_pAppBase->GetVirtualMachine()->StackPopObject(&oidParticipant))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            if (g_pAppBase->GetCampaign()->GetGameObject(oidParticipant) != NULL)
            {
                CObjectId oidObject(oidParticipant);
                CTrigger* pTrigger = pObject->AsCTrigger();
                pTrigger->GetCombatAreaInfo()->AddParticipant(oidObject);
            }
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049AC60
int CVirtualMachineCommands::ExecuteCommandRemoveCombatAreaParticipant(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    OBJECT_ID oidParticipant = OBJECT_INVALID;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) && g_pAppBase->GetVirtualMachine()->StackPopObject(&oidParticipant))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            CObjectId oidObject(oidParticipant);
            CTrigger* pTrigger = pObject->AsCTrigger();
            pTrigger->GetCombatAreaInfo()->RemoveParticipant(oidObject);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0049AD20
int CVirtualMachineCommands::ExecuteCommandRemoveCombatStyle(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget = OBJECT_INVALID;
    int nResult = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    int nStyleIndex = -1;
    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nStyleIndex))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (oidTarget != OBJECT_INVALID)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pCreature != NULL)
        {
            EXOWARNING(!pCreature->GetCombatState(), "Can not remove temporary style from a creature while it is in combat");
            if (!pCreature->GetCombatState())
            {
                if (nStyleIndex >= 0)
                {
                    pCreature->RemoveStyle(nStyleIndex);
                }
            }
        }
    }
    return nResult;
}

// PC 0x0049ADE0
int CVirtualMachineCommands::ExecuteCommandSetCombatAreaInvulnerable(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    BOOL bInvulnerable = FALSE;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) && g_pAppBase->GetVirtualMachine()->StackPopInteger(&bInvulnerable))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            pObject->AsCTrigger()->GetCombatAreaInfo()->m_bInvulnerable = bInvulnerable;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049AE90
int CVirtualMachineCommands::ExecuteCommandSetCombatAreaCutsceneMode(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    BOOL bCutsceneMode = FALSE;
    int nResult = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) && g_pAppBase->GetVirtualMachine()->StackPopInteger(&bCutsceneMode))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            pObject->AsCTrigger()->GetCombatAreaInfo()->m_bCutsceneMode = bCutsceneMode;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049AF40
int CVirtualMachineCommands::ExecuteCommandGetIsObjectInCombatArea(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget = OBJECT_INVALID;
    int nResult = 0;
    BOOL bInCombatArea = FALSE;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidTarget))
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pCreature != NULL)
        {
            CTriggerList* pTriggerList = pCreature->GetTriggerList();
            bInCombatArea = pTriggerList->IsInCombatArea(FALSE);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(bInCombatArea))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return nResult;
}

// PC 0x0049AFD0
int CVirtualMachineCommands::ExecuteCommandGetIsCombatAreaActive(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    int nResult = 0;
    BOOL bActive = FALSE;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            bActive = pObject->AsCTrigger()->GetCombatAreaInfo()->m_bActive;
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(bActive))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    return nResult;
}

// PC 0x0049FC70
int CVirtualMachineCommands::ExecuteCommandGetCombatAreaTotalParticipants(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    int nResult = 0;
    int nParticipants = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            nParticipants = pObject->AsCTrigger()->GetCombatAreaInfo()->m_lParticipants.GetSize();
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(nParticipants))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    return nResult;
}

// PC 0x0049B080
int CVirtualMachineCommands::ExecuteCommandGetCombatAreaParticipantByTag(int nCommandId, int nParameters)
{
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    CExoString sTag;
    int nResult = 0;
    OBJECT_ID oidParticipant = OBJECT_INVALID;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) &&
        g_pAppBase->GetVirtualMachine()->StackPopString(&sTag))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetCampaign()->FindObjectInTagLookup(sTag));
        if (pObject != NULL && pObject->AsCCreature() != NULL)
        {
            CCreature* pCreature = pObject->AsCCreature();
            if (pCreature->GetTriggerList()->IsInCombatArea(oidCombatArea))
            {
                oidParticipant = pCreature->GetId().GetId();
            }
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushObject(oidParticipant))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    return nResult;
}

// PC 0x0049B1A0
int CVirtualMachineCommands::ExecuteCommandGetCombatAreaParticipantByIndex(int nCommandId, int nParameters)
{
    OBJECT_ID oidParticipant = OBJECT_INVALID;
    int nResult = 0;
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    int nIndex = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) &&
        g_pAppBase->GetVirtualMachine()->StackPopInteger(&nIndex))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            CCombatAreaInfo* pCombatAreaInfo = pObject->AsCTrigger()->GetCombatAreaInfo();
            oidParticipant = pCombatAreaInfo->GetParticipant(nIndex).GetId();
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushObject(oidParticipant))
    {
        nResult = VM_ERROR_STACK_OVERFLOW;
    }
    return nResult;
}

// PC 0x0049B270
int CVirtualMachineCommands::ExecuteCommandSetCombatAreaCombatOverride(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidCombatArea = OBJECT_INVALID;
    int nOverride = 0;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCombatArea) &&
        g_pAppBase->GetVirtualMachine()->StackPopInteger(&nOverride))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCombatArea);
        if (pObject != NULL && pObject->AsCTrigger() != NULL && pObject->AsCTrigger()->GetCombatAreaInfo() != NULL)
        {
            CTrigger* pTrigger = pObject->AsCTrigger();
            pTrigger->GetCombatAreaInfo()->SetCombatOverride(nOverride);
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049B320
int CVirtualMachineCommands::ExecuteCommandSetObjectUntargetable(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidObject = OBJECT_INVALID;
    BOOL bUntargetable = FALSE;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject) &&
        g_pAppBase->GetVirtualMachine()->StackPopInteger(&bUntargetable))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
        if (pObject != NULL)
        {
            if (bUntargetable)
            {
                pObject->SetBit(GAMEOBJECT_BIT_UNTARGETABLE);
            }
            else
            {
                pObject->ClearBit(GAMEOBJECT_BIT_UNTARGETABLE);
            }
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049B3C0
int CVirtualMachineCommands::ExecuteCommandSetObjectNoCollide(int nCommandId, int nParameters)
{
    int nResult = 0;
    OBJECT_ID oidObject = OBJECT_INVALID;
    BOOL bNoCollide = FALSE;

    if (g_pAppBase->GetVirtualMachine()->StackPopObject(&oidObject) &&
        g_pAppBase->GetVirtualMachine()->StackPopInteger(&bNoCollide))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
        if (pObject != NULL)
        {
            if (bNoCollide)
            {
                pObject->SetBit(GAMEOBJECT_BIT_NO_COLLIDE);
            }
            else
            {
                pObject->ClearBit(GAMEOBJECT_BIT_NO_COLLIDE);
            }
        }
    }
    else
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    return nResult;
}

// PC 0x0049B460
int CVirtualMachineCommands::ExecuteCommandSetGameSpeed(int nCommandId, int nParameters)
{
    float fTimeFactor;

    if (!g_pAppBase->GetVirtualMachine()->StackPopFloat(&fTimeFactor))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!(fTimeFactor > 0.00001f))
    {
        fTimeFactor = 0.00001f;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    unsigned long nArea = pCampaign->m_oidActiveArea.GetArea();
    int nCreatures = pCampaign->GetListSize(nArea, OBJECT_TYPE_CREATURE, TRUE) + pCampaign->GetListSize(nArea, OBJECT_TYPE_CREATURE, FALSE);
    for (int nCreature = 0; nCreature < nCreatures; nCreature++)
    {
        CCreature* pCreature = g_pAppBase->GetCampaign()->GetTotalCreature(nCreature);
        pCreature->m_cAI.m_fTimeFactor = pCreature->m_fTimeFactor = fTimeFactor * pCreature->GetTimeFactor();
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetTimeFactor(fTimeFactor * g_pAppBase->GetCampaign()->GetPlayerCreature()->GetTimeFactor());
    //
    //
    //
    g_pAppBase->GetCampaign()->GetActiveArea()->GetScene()->MultiplySceneSpeed(fTimeFactor, Scene::SCENE_SPEED_OBJECTS | Scene::SCENE_SPEED_ENVIRONMENT, true);
    float fCurrentTimeFactor = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetTimeFactor();
    if (fCurrentTimeFactor < 1.0f)
    {
        g_pExoSound->ActivateSlowMode(fCurrentTimeFactor, FALSE, FALSE);
    }
    else if (fCurrentTimeFactor == 1.0f)
    {
        g_pExoSound->DeactivateSlowMode(FALSE, FALSE);
    }
    return 0;
}

// PC 0x0049B5F0
int CVirtualMachineCommands::ExecuteCommandShowFloaties(int nCommandId, int nParameters)
{
    BOOL bShow;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bShow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CFloatyManager cFloatyManager;
    cFloatyManager.ShowAllElements(bShow, bShow ? -1 : 8);
    return 0;
}

// PC 0x0049B680
int CVirtualMachineCommands::ExecuteCommandDialogBox(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sOkScript;
    CExoString sCancelScript;
    int nMessageStrRef;
    int nShowCancel;

    if (!pVirtualMachine->StackPopInteger(&nMessageStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nShowCancel))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sOkScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sCancelScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}

// PC 0x0049B770
int CVirtualMachineCommands::ExecuteCommandHint(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nStrRef;
    float fDuration;

    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopFloat(&fDuration))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CHint* pHint = new CHint;
    pHint->m_nStrRef = nStrRef;
    pHint->Post(fDuration);
    return 0;
}

// PC 0x0049FD20
int CVirtualMachineCommands::ExecuteCommandShowTutorial(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sConversation;
    int nType;
    int nStrRef;
    if (!pVirtualMachine->StackPopInteger(&nType))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (nParameters > 2)
    {
        if (!pVirtualMachine->StackPopString(&sConversation))
        {
            return VM_ERROR_STACK_UNDERFLOW;
        }
    }
    CTutorial cTutorial;
    eTutorial nTutorial;
    switch (nType)
    {
    case 0:
        nTutorial = TUTORIAL_MOVE;
        break;
    case 1:
        nTutorial = TUTORIAL_FOCUS;
        break;
    case 2:
        nTutorial = TUTORIAL_TARGET_SWITCH;
        break;
    case 3:
        nTutorial = TUTORIAL_EVADE;
        break;
    case 4:
        nTutorial = TUTORIAL_STYLE_SWITCH;
        break;
    case 5:
        nTutorial = TUTORIAL_STYLE_DEMON;
        break;
    case 6:
        nTutorial = TUTORIAL_GENERAL_TEXT;
        break;
    case 7:
        nTutorial = TUTORIAL_BUTTON_A;
        break;
    case 8:
        nTutorial = TUTORIAL_BUTTON_B;
        break;
    case 9:
        nTutorial = TUTORIAL_BUTTON_X;
        break;
    case 10:
        nTutorial = TUTORIAL_BUTTON_Y;
        break;
    case 11:
        nTutorial = TUTORIAL_BUTTON_AB;
        break;
    case 12:
        nTutorial = TUTORIAL_BUTTON_AX;
        break;
    case 13:
        nTutorial = TUTORIAL_BUTTON_DPAD;
        break;
    case 14:
        nTutorial = TUTORIAL_BUTTON_BLACK;
        break;
    case 15:
        nTutorial = TUTORIAL_BUTTON_WHITE;
        break;
    case 16:
        nTutorial = TUTORIAL_BUTTON_BACK;
        break;
    case 17:
        nTutorial = TUTORIAL_BUTTON_START;
        break;
    case 18:
        nTutorial = TUTORIAL_TEXT;
        break;
    default:
        nTutorial = TUTORIAL_NONE;
        break;
    }
    cTutorial.ShowTutorial(nTutorial, nStrRef, sConversation, m_oidObjectRunScript);
    return 0;
}

// PC 0x0049B820
int CVirtualMachineCommands::ExecuteCommandShowRewardScreen(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    CExoString sScript;
    int nStrRef;
    int nXP;
    int nSilver;

    if (!pVirtualMachine->StackPopInteger(&nStrRef))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nXP))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&nSilver))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_REWARD);
    if (nXP > 0)
    {
        CPanelReward* pPanel = g_pAppBase->GetGuiManager()->GetReward();
        pPanel->AddRewardXP(nXP);
    }
    if (nSilver > 0)
    {
        CPanelReward* pPanel = g_pAppBase->GetGuiManager()->GetReward();
        pPanel->AddRewardSilver(nSilver);
    }
    if (nStrRef > 0)
    {
        g_pAppBase->GetGuiManager()->GetReward()->AddText(nStrRef, "");
    }
    if (sScript.GetLength() > 0)
    {
        g_pAppBase->GetGuiManager()->GetReward()->SetScript(sScript);
    }
    return 0;
}

// PC 0x0049B9D0
int CVirtualMachineCommands::ExecuteCommandShowGroundPiles(int nCommandId, int nParameters)
{
    BOOL bShow;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bShow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetActiveArea()->ShowAllGroundPiles(bShow);
    return 0;
}

// PC 0x0049BA20
int CVirtualMachineCommands::ExecuteCommandSetCombatStyleShoutOverride(int nCommandId, int nParameters)
{
    BOOL bShoutsOff = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bShoutsOff))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->m_bCombatStyleShoutOverride = bShoutsOff;
    return 0;
}

// PC 0x0049BA70
int CVirtualMachineCommands::ExecuteCommandSetCombatNeutralBehavior(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;
    int nBehavior = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature) ||
        !g_pAppBase->GetVirtualMachine()->StackPopInteger(&nBehavior))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetCombatNeutralBehavior(nBehavior);
    }
    return 0;
}

// PC 0x0049BB00
int CVirtualMachineCommands::ExecuteCommandGetCombatNeutralBehavior(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nBehavior = 0;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        nBehavior = pCreature->m_nNeutralBehavior;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(nBehavior))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049BB80
int CVirtualMachineCommands::ExecuteCommandGetLastDamagerStyle(int nCommandId, int nParameters)
{
    OBJECT_ID oidCreature = OBJECT_INVALID;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    int nStyle = 0;
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        nStyle = pCreature->m_nLastHitStyle;
    }
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(nStyle))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049BC00
int CVirtualMachineCommands::ExecuteCommandDisableAllCombatButtons(int nCommandId, int nParameters)
{
    g_pAppBase->GetCombat()->m_pCombatInput->ChangeAllButtonStates(FALSE);
    return 0;
}

// PC 0x0049BC30
int CVirtualMachineCommands::ExecuteCommandEnableAllCombatButtons(int nCommandId, int nParameters)
{
    g_pAppBase->GetCombat()->m_pCombatInput->ChangeAllButtonStates(TRUE);
    return 0;
}

// PC 0x0049BC60
int CVirtualMachineCommands::ExecuteCommandEnableDepthOfField(int nCommandId, int nParameters)
{
    int nEnable = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    AurEnableDepthOfField(nEnable != 0);
    if (nEnable)
    {
        if (nEnable >= 4)
        {
            AurSetDepthOfFieldFuzzyness(4);
        }
        else
        {
            AurSetDepthOfFieldFuzzyness(2);
        }
    }
    return 0;
}

// PC 0x0049BCD0
int CVirtualMachineCommands::ExecuteCommandEnableOrientationChanges(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature;
    BOOL bEnable;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopInteger(&bEnable))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidCreature);
    if (pObject != NULL && pObject->AsCCreature() != NULL)
    {
        pObject->AsCCreature()->m_bEnableOrientationChanges = (bEnable != FALSE);
    }
    return 0;
}

// PC 0x0049BD60
int CVirtualMachineCommands::ExecuteCommandChangeCombatButtonState(int nCommandId, int nParameters)
{
    int nButton = 0;
    BOOL bState = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nButton) ||
        !g_pAppBase->GetVirtualMachine()->StackPopInteger(&bState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCombat()->m_pCombatInput->SetButtonActiveState(nButton, bState);
    return 0;
}

// PC 0x0049BDD0
int CVirtualMachineCommands::ExecuteCommandSetTutorialMode(int nCommandId, int nParameters)
{
    BOOL bState = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCombat()->m_bSignalBlockBroken = bState;
    return 0;
}

// PC 0x0049BE10
int CVirtualMachineCommands::ExecuteCommandSetMonitoredButton(int nCommandId, int nParameters)
{
    int nButton = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nButton))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCombat()->m_nMonitoredButton = nButton;
    return 0;
}

// PC 0x0049BE50
int CVirtualMachineCommands::ExecuteCommandGetTutorialMode(int nCommandId, int nParameters)
{
    BOOL bTutorialMode = g_pAppBase->GetCombat()->GetSignalBlockBroken();
    if (!g_pAppBase->GetVirtualMachine()->StackPushInteger(bTutorialMode))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}

// PC 0x0049BE80
int CVirtualMachineCommands::ExecuteCommandStartMinigame(int nCommandId, int nParameters)
{
    int nMissionGroup = 0;
    CExoString sAreaTag;
    CExoString sWaypoint;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nResult;

    if (!pVirtualMachine->StackPopInteger(&nMissionGroup) ||
        !pVirtualMachine->StackPopString(&sAreaTag) ||
        !pVirtualMachine->StackPopString(&sWaypoint))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        g_pAppBase->RequestPause();
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL)
        {
            if (g_pAppBase->GetGuiManager()->GetFade() != NULL)
            {
                g_pAppBase->GetGuiManager()->EndFade();
            }
            int nWeapons[10];
            if (pPlayer->GetUnlockedSpecialWeapons(nWeapons) > 3)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_MG_SPECIAL_SELECT);
                CPanelMGSpecialSelect* pPanel = (CPanelMGSpecialSelect*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_MG_SPECIAL_SELECT);
                pPanel->SetMGData(nMissionGroup, sAreaTag, sWaypoint, false, -1, false);
            }
            else
            {
                g_pAppBase->GetCampaign()->ActivateMiniGame(nMissionGroup, sAreaTag, sWaypoint, false, -1, false, nWeapons[0], nWeapons[1], nWeapons[2]);
            }
        }
        else
        {
            g_pAppBase->GetCampaign()->ActivateMiniGame(nMissionGroup, sAreaTag, sWaypoint, false, -1, false, -1, -1, -1);
        }
        nResult = 0;
    }
    return nResult;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0049C020
int CVirtualMachineCommands::ExecuteCommandMGConfirmation(int nCommandId, int nParameters)
{
    int nMessage = 0;
    CExoString sArea;
    CExoString sWaypoint;
    CExoString sNoScript;
    CExoString sImage;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    int nGroupId;
    int nResult;

    if (!pVirtualMachine->StackPopInteger(&nGroupId) ||
        !pVirtualMachine->StackPopString(&sArea) ||
        !pVirtualMachine->StackPopString(&sWaypoint) ||
        !pVirtualMachine->StackPopString(&sNoScript))
    {
        nResult = VM_ERROR_STACK_UNDERFLOW;
    }
    else
    {
        C2DA* p2DA = new C2DA("mggroupdata", FALSE);
        if (p2DA != NULL && p2DA->Load2DArray())
        {
            if (!p2DA->GetINTEntry(nGroupId, "Message", &nMessage) ||
                !p2DA->GetCExoStringEntry(nGroupId, "Image", &sImage))
            {
                EXOWARNING(FALSE, "CVirtualMachineCommands::ExecuteCommandMGConfirmation(): Could not read STRREF of image ResRef from mggroupdata.2da");
            }

        }
        else
        {
            EXOWARNING(FALSE, "CVirtualMachineCommands::ExecuteCommandMGConfirmation(): Could not open and load mggroupdata.2da");
        }
        delete p2DA;

        if (g_pAppBase->GetGuiManager()->GetFade() != NULL)
        {
            g_pAppBase->GetGuiManager()->EndFade();
        }
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_STATIC);
        CGuiPanel* pPanel = g_pAppBase->GetGuiManager()->GetPanel(PANEL_STATIC);
        pPanel->SetBackground(sImage);
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION);
        CPanelConfirmation* pConfirmation = g_pAppBase->GetGuiManager()->GetConfirmation();
        pConfirmation->SetTextLabel(nMessage);
        pConfirmation->m_btnYes.m_cText.SetStrRef(TLK_STRREF_MG_CONFIRMATION_YES);
        pConfirmation->m_btnNo.m_cText.m_cParams.SetStrRef(TLK_STRREF_MG_CONFIRMATION_NO);
        pConfirmation->SetNoScript(sNoScript);
        pConfirmation->SetMGData(nGroupId, sArea, sWaypoint);
        nResult = 0;
    }
    return nResult;
}

// PC 0x0049C370
int CVirtualMachineCommands::ExecuteCommandLockCurrentStyle(int nCommandId, int nParameters)
{
    BOOL bState = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetStatus(STATUS_STYLE_LOCKED, bState);
    return 0;
}
// PC 0x0049C3D0
int CVirtualMachineCommands::ExecuteCommandSetMiniMapMode(int nCommandId, int nParameters)
{
    int nMode = 0;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&nMode))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CPanelAreaMiniMap* pMiniMap = g_pAppBase->GetGuiManager()->GetAreaMiniMap();
    if (pMiniMap == NULL)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_MINI_MAP);
        pMiniMap = g_pAppBase->GetGuiManager()->GetAreaMiniMap();
    }
    pMiniMap->SetMapMode((CPanelAreaMiniMap::eMapMode)nMode);
    return 0;
}
// PC 0x0049C450
int CVirtualMachineCommands::ExecuteCommandSetResistanceOverride(int nCommandId, int nParameters)
{
    OBJECT_ID oidTarget = OBJECT_INVALID;
    BOOL bResistanceOverridden = FALSE;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopObject(&oidTarget) ||
        !pVirtualMachine->StackPopInteger(&bResistanceOverridden))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
    if (pCreature != NULL)
    {
        pCreature->m_bResistanceOverridden = bResistanceOverridden;
    }
    return 0;
}

int CVirtualMachineCommands::ExecuteCommandGetResistanceOverride(int nCommandId, int nParameters)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
    OBJECT_ID oidCreature = OBJECT_INVALID;
    BOOL bResistanceOverridden = FALSE;

    if (!pVirtualMachine->StackPopObject(&oidCreature))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        bResistanceOverridden = pCreature->m_bResistanceOverridden;
    }
    if (!pVirtualMachine->StackPushInteger(bResistanceOverridden))
    {
        return VM_ERROR_STACK_OVERFLOW;
    }
    return 0;
}
// PC 0x0049C4D0
int CVirtualMachineCommands::ExecuteCommandLogMemory(int nCommandId, int nParameters)
{
    g_pAppBase->GetCombatLog()->LogMemory();
    return 0;
}
// PC 0x0049C4F0
int CVirtualMachineCommands::ExecuteCommandShowGuiRing(int nCommandId, int nParameters)
{
    int nPanel = 0;
    CExoString sExitScript;
    CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();

    if (!pVirtualMachine->StackPopInteger(&nPanel))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (!pVirtualMachine->StackPopString(&sExitScript))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP) == NULL)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_IN_GAME_LOOP);
    }
    CPanelInGameLoop* pRing = (CPanelInGameLoop*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP);
    switch (nPanel)
    {
    case 0:
        pRing->SetActivePage(PANEL_CHARACTER_RECORD);
        break;
    case 1:
        pRing->SetActivePage(PANEL_JOURNAL);
        break;
    case 2:
        pRing->SetActivePage(PANEL_STYLE);
        break;
    case 3:
        pRing->SetActivePage(PANEL_HENCHMEN);
        break;
    case 4:
        pRing->SetActivePage(PANEL_AMULET);
        break;
    case 5:
        pRing->SetActivePage(PANEL_WORLD_MAP);
        break;
    case 6:
        pRing->SetActivePage(PANEL_SAVE);
        break;
    case 7:
        pRing->SetActivePage(PANEL_LOAD);
        break;
    case 8:
        pRing->SetActivePage(PANEL_OPTIONS);
        break;
    }
    pRing->SetExitScript(sExitScript);
    pRing->LockCurrentPage(TRUE);
    return 0;
}
// PC 0x0049C660
int CVirtualMachineCommands::ExecuteCommandAllowQuickTravel(int nCommandId, int nParameters)
{
    BOOL bAllow;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bAllow))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    return 0;
}
// PC 0x0049C690
int CVirtualMachineCommands::ExecuteCommandSetCombatVFXOverride(int nCommandId, int nParameters)
{
    BOOL bState = FALSE;
    OBJECT_ID oidCreature = OBJECT_INVALID;

    if (!g_pAppBase->GetVirtualMachine()->StackPopObject(&oidCreature) ||
        !g_pAppBase->GetVirtualMachine()->StackPopInteger(&bState))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(oidCreature);
    if (pCreature != NULL)
    {
        pCreature->SetStatus(STATUS_NO_SLAM_EFFECT, bState);
    }
    return 0;
}
// PC 0x0049C720
int CVirtualMachineCommands::ExecuteCommandDisableEvade(int nCommandId, int nParameters)
{
    BOOL bDisableEvade = FALSE;

    if (!g_pAppBase->GetVirtualMachine()->StackPopInteger(&bDisableEvade))
    {
        return VM_ERROR_STACK_UNDERFLOW;
    }
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetStatus(STATUS_NO_EVADE, bDisableEvade);
    return 0;
}
// PC 0x0049C780
int CVirtualMachineCommands::ExecuteCommandCreateJadeMasterSave(int nCommandId, int nParameters)
{
    g_pAppBase->GetCampaign()->SaveJadeMaster();
    return 0;
}

//
#define OBJECT_PLAYERCREATURE           0x28020000

char* script(char* sArguments)
{
    CExoString sScript;
    sScript.Format(sArguments);
    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, OBJECT_PLAYERCREATURE, TRUE);
    return "Ok";
}
