///////////////////////////////////////////////////////////////////////////////
//  ccreature.cpp
//  The creatures of the game world.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "exoresman.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "creplayanimstate.h"
#include "cgameobject.h"
#include "ccombat.h"
#include "ctrigger.h"

// how far from the camera a creature still turns its head, and how long the turn takes
#define LOOKAT_CAMERA_DISTANCE_SQUARED  100.0f
#define LOOKAT_BLEND_TIME               0.25f

// what a boss shows when an effect is replaced by its boss effect
#define CRUST_BOSS_RESIST               185
#define CRUST_BOSS_RESIST_LARGE         192
#define FLOATY_TYPE_BOSS_RESIST         17
#define STRREF_WEAPON_GAINED            41777
#define STRREF_BOSS_RESIST              116743

// the longest a temporary effect lasts when it is applied again
#define MAX_EFFECT_DURATION_PLAYER      5.0f
#define MAX_EFFECT_DURATION             20.0f

// the turns of SetOrientation
#define MAX_TURN_PER_FRAME              10.0f
#define EFFECT_2DA_DECAPITATION         2
#define DEATH_REGULAR                   1
#define DEATH_STONE_SHATTER             4
#define MATERIAL_MASK_PLAYER            4
#define MATERIAL_MASK_NONBLOCKING_PLAYER 3
#define ITEMS_COLUMN_TYPE               1
#define ITEMS_COLUMN_ID                 2
#define ITEMS_COLUMN_SCRIPT             8
#define OVERMATERIALS_COLUMN_MAT        1
#define STYLESUPERLIST_COLUMN_STYLEDATA 4
#define TURN_NEAREST                    0
#define TURN_RIGHT                      2
#define TURN_ANIMATION_NONE             (unsigned short)-1
#define ANIMATION_TURN_LEFT             38
#define ANIMATION_TURN_RIGHT            39
#define ANIMATION_COMBAT_TURN_LEFT      314
#define ANIMATION_COMBAT_TURN_RIGHT     315

#define AMBIENT_SOUND_CLAP      0
#define AMBIENT_SOUND_MUSKET    1
#define AMBIENT_SOUND_DOG       2

#define STATUS_SLAMMING         15
#define STATUS_SLAM_RECOVERY    28
#define STATUS_FACE_PLAYER      53
#define STATUS_FOCUS_START      19
#define STATUS_FOCUS_LOOP       20
#define STATUS_FOCUS_END        21
#define STATUS_FLAG_SCRIPTED_DEATH 888

#define EFFECT_2DA_DEATH_REACTION 33
#define EFFECT_2DA_SLAM         112
#define SLAM_EFFECT_DURATION    0.25f
#define STYLELEVELUP_COLUMN_CHOICES 2
#define STYLEADVANCE_COLUMN_EFFECT1         3
#define STYLEADVANCE_COLUMN_PARAM1          4
#define STYLEADVANCE_COLUMN_PARAM12         5
#define STYLEADVANCE_COLUMN_EFFECT2         6
#define STYLEADVANCE_COLUMN_PARAM2          7
#define STYLEADVANCE_COLUMN_PARAM22         8
#define STYLEADVANCE_COLUMN_EFFECT3         9
#define STYLEADVANCE_COLUMN_PARAM3          10
#define STYLEADVANCE_COLUMN_PARAM32         11
#define STYLEADVANCE_COLUMN_CHOICEMASK      12
#define STYLEADVANCE_COLUMN_WEAPON          13
#define STYLEADVANCE_COLUMN_NAMEOVERRIDE    14
#define STYLEADVANCE_COLUMN_DESCOVERRIDE    15

#define COMBATAI_STATE_IDLE     5

#define CHI_MODE_CHARGE         0
#define CHI_MODE_FOCUS          1
#define CHI_MODE_STRIKE         2

#define CREATURE_STAT_HEALTH    0
#define CREATURE_STAT_CHI       1
#define CREATURE_STAT_FOCUS     2
#define CREATURE_STAT_DRUNK     3

#define FACTION_HOSTILE         5
#define FACTION_LAST            8
#define FACTION_SURRENDERED     50
#include "ccombatdamage.h"
#include "CCreature.h"
#include "cgameeffect.h"
#include "canimbase.h"
#include "ccreatureappearance.h"
#include "ccombatai_npc.h"
#include "Lti/RenderSystem.h"
#include "../Aurora/auremitter.h"
#include "ccombatanimation.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cprojectile.h"
#include "crules.h"
#include "cfloatymanager.h"
#include "cguimanager.h"
#include "worldtimer.h"
#include "cplayercreature.h"
#include "cbehaviourcamera.h"
#include "cgameoptions.h"
#include "cstyledescriptor.h"
#include "ccrusteffect.h"
#include "scriptevent.h"
#include "ccombataiqueue.h"
#include "ccutscenemoves.h"
#include "cpanelcombathealth.h"
#include "ceffectlisthandler.h"
#include "../CommonInclude/exotlktable.h"
#include "lip.h"
#include "artplaceable.h"
#include "cdfighter.h"
#include "canimbasehead.h"
#include "ccombatstyles.h"
#include "cstylestorage.h"
#include "../Aurora/partcollision.h"
#include "ccombatinput.h"
#include "cmovedata.h"
#include "cmovementsystem.h"
#include "cforcedaction.h"
#include "cgroundpile.h"
#include "cpanelimprovweapon.h"
#include "cpanelcombatstyleselector.h"
#include "croomsurfacemesh.h"
#include "carea.h"
#include "cplayercontrol.h"
#include "ccutscenestuntmodel.h"
#include "croom.h"
#include "canimationsystem.h"
#include "../Aurora/aurcamera.h"
#include "../exosound/exosound.h"
extern bool g_EndingCombat;
#define SOUND_LIMITER_LANDING           3
#define LANDING_EFFECT_DURATION         1200
#define SAFE_POINT_TOLERANCE            0.2f
#define TEXTURE_REPLACE_DURATION        100000.0f
#define TLK_STRREF_GEM_ACQUIRED         41775
#define MAX_OVERRIDE_MATERIAL           5
#define SAFE_LOCATION_RANGE             1000.0f
#define HEIGHT_INVALID                  -9.0f
// The parts of a creature model with a material of their own
#define LOCAL_MATERIAL_BODY             0
#define LOCAL_MATERIAL_HEAD             1
#define LOCAL_MATERIAL_CLOTH            2

// The icon above a creature: what it shows (bits) and its image
#define FLOATY_ICON_SELECTED            0x1
#define FLOATY_ICON_PLOT                0x2
#define FLOATY_ICON_IN_RANGE            0x4
#define FLOATY_ICON_IMAGE_SELECT            0
#define FLOATY_ICON_IMAGE_SELECT_PLOT       1
#define FLOATY_ICON_IMAGE_SELECT_IN_RANGE   2

#define CRUST_PLOT_GIVER                124
#define CRUST_TRAVEL_GIVER              179

void AurSetWeaponStreakEnabled(CAurObject* pObject, bool bEnabled);
extern float g_fCombatRunDelay;
extern float g_fTimeInCombatDirectionForward;
float CCREATURE_SUPERRUN_MULTIPLIER = 1.5f;
// The style whose moves 200 to 202 keep the direction of the creature
#define STYLE_WITHOUT_REORIENT  5
void SwingSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004BF730
void LandingEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CCreature*)pUserData)->HandleLandingEvent();
}

// PC 0x004BF740
void FootstepEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    if (pEventData == NULL)
    {
        ((CCreature*)pUserData)->HandleFootsteps(CREATURE_FOOTSTEP_LEFT, pObject);
    }
    else
    {
        ((CCreature*)pUserData)->HandleFootsteps(CREATURE_FOOTSTEP_RIGHT, pObject);
    }
}

// PC 0x004B95C0
void SetFootstepL(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CCreature*)pUserData)->SetAnimModBit(ANIMMOD_FLAG_RUN_TRANSITION, TRUE);
}

// PC 0x004B95D0
void SetFootstepR(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CCreature*)pUserData)->SetAnimModBit(ANIMMOD_FLAG_RUN_TRANSITION, FALSE);
}

void CCreature::SetAnimModBit(int nBit, BOOL bSet)
{
    if (bSet)
    {
        m_nAnimModFlags |= nBit;
    }
    else
    {
        m_nAnimModFlags &= ~nBit;
    }
}

// The values of the functions below
#define STATUS_WOUNDED          50

// the evasive moves of a creature in combat (style moves) and in exploration (animations)
#define MOVE_BLOCK_HOLD                 15
#define MOVE_EVADE_OVER                 87
#define MOVE_EVADE_BACKWARD             89
#define MOVE_EVADE_RIGHT                90
#define MOVE_EVADE_LEFT                 91
#define MOVE_EVADE_FORWARD              183
#define ANIMATION_EVADE_FORWARD         244
#define ANIMATION_EVADE_BACKWARD        245
#define ANIMATION_EVADE_RIGHT           246
#define ANIMATION_EVADE_LEFT            247
#define ANIMATION_EXPLORE_EVADE         269
#define ANIMATION_EXPLORE_EVADE_FOCUS   271
#define EVADE_DIRECTION_COSINE          0.7071067811865001
#define EVADE_OVER_RANGE_SQUARED        20.25f
#define COMBAT_ANIM_TYPE_EVASION        11
// the sizes a creature is saved with, and the scale each stands for
#define CREATURE_SIZE_SMALL             1
#define CREATURE_SIZE_LARGE             2
#define CREATURE_SIZE_CUSTOM            3
#define CREATURE_SCALE_SMALL            0.95f
#define CREATURE_SCALE_LARGE            1.05f
// the turning of a creature, frame by frame
#define MAX_TARGET_YAW                  90.0f
#define ORIENTATION_REACHED_COSINE      0.99999f
#define MAX_TURN_ANIMATION_SPEED        0.6f
// the death of a creature (death.2da)
#define EFFECT_2DA_STAT_TRANSFER        42
#define CRUST_HENCHMAN_SUPPORT          10
#define ANIMATION_DIE                   300
#define ANIMATION_DIE_E3                98
#define SOUNDSET_ENTRY_DYING            3
#define SOUNDSET_ENTRY_PLAYER_DYING     24

void AnimEventDoDeath(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData);

// PC 0x004CB0F0
void AnimEventDoDeath(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    if (strnicmp(szEvent, "done", 4) == 0 && strcmp(szEvent + 4, "diebck2") == 0)
    {
        CCreature* pCreature = (CCreature*)pUserData;
        pCreature->DoDeath();
        pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->DeregisterStringCallback(pCreature->m_pDeathCallBack);
    }
}

// Dead code: not in the PC executable
BOOL CCreature::IsDyingAnimationName(char* sName)
{
    return strcmp(sName, "diebck2") == 0;
}

// the walk along a path, frame by frame
#define WALK_MAX_FRAME_TIME             0.1f
#define WALK_TURN_SPEED                 15.0f

// The values of the functions from here on
// the swing sounds: a cue by the number of the event, from the appearance for three of them
#define SWING_SOUND_NUM                 29
#define SWING_SOUND_APPEARANCE_1        23
#define SWING_SOUND_APPEARANCE_2        24
#define SWING_SOUND_APPEARANCE_3        25
#define SOUND_LIMITER_SWING             2

// PC 0x004B95E0
void SwingSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    if (g_pExoSound->m_cSoundLimiter.UnderLimit_WithCreatureCheck(SOUND_LIMITER_SWING, (CCreature*)pUserData))
    {
        char asSwingCues[SWING_SOUND_NUM][32] =
        {
            "cb_sw_unarmed1",
            "cb_sw_unarmed2",
            "cb_sw_unarmed3",
            "cb_sw_unarmed4",
            "cb_sw_unarmed5",
            "cb_sw_smallsword1",
            "cb_sw_smallsword2",
            "cb_sw_smallsword3",
            "cb_sw_largesword1",
            "cb_sw_largesword2",
            "cb_sw_largesword3",
            "cb_sw_pole1",
            "cb_sw_pole2",
            "cb_sw_pole3",
            "cb_sw_smallblunt1",
            "cb_sw_smallblunt2",
            "cb_sw_smallblunt3",
            "cb_sw_largeblunt1",
            "cb_sw_largeblunt2",
            "cb_sw_largeblunt3",
            "cb_sw_smallblunt1",
            "cb_sw_smallblunt1",
            "cb_sw_smallblunt1",
            "cb_sw_largeblunt1",
            "cb_sw_largeblunt1",
            "cb_sw_largeblunt1",
            "cb_sw_golemjade1",
            "cb_sw_golemjade2",
            "cb_sw_golemjade3"
        };

        int nSwing = (int)pEventData;
        if (nSwing < SWING_SOUND_NUM)
        {
            if (nSwing < SWING_SOUND_APPEARANCE_1 || nSwing > SWING_SOUND_APPEARANCE_3)
            {
                ((CCreature*)pUserData)->m_cSoundSource.PlayOneShotCue(CExoString(asSwingCues[nSwing]), -1);
                g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_SWING);
            }
            else
            {
                CExoString sCue;
                g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(((CCreature*)pUserData)->GetAppearanceType(), "SwingSound", &sCue);
                sCue = sCue + CExoString(nSwing - (SWING_SOUND_APPEARANCE_1 - 1));
                ((CCreature*)pUserData)->m_cSoundSource.PlayOneShotCue(sCue, -1);
                g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_SWING);
            }
        }
    }
}

// PC 0x004B6200
void WeaponHitGroundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CCreature*)pUserData)->m_cSoundSource.PlayOneShotCue("SND_wpn_gnd", -1);
}

// PC 0x004BA1D0
void AttackSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    if (g_pExoSound->m_cSoundLimiter.UnderLimit_WithCreatureCheck(SOUND_LIMITER_ATTACK, (CCreature*)pUserData))
    {
        ((CCreature*)pUserData)->PlayAttackSound();
        g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_ATTACK);
    }
}

// PC 0x004B6270
void SoundSetEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CGameObject* pGameObject = (CGameObject*)pUserData;

    int nEvent = (int)pEventData;
    if (nEvent == 0)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_BATTLECRY);
    }
    else if (nEvent == 1)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_FIRE);
    }
    else if (nEvent == 2)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_VICTORY);
    }
    else if (nEvent == 3)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_EVADE);
    }
}

// PC 0x004B62F0
void AmbientSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;

    int nSound = (int)pEventData;
    if (nSound == AMBIENT_SOUND_CLAP)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("amb_clap", -1);
    }
    else if (nSound == AMBIENT_SOUND_MUSKET)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("pl_musket_fire", -1);
    }
    else if (nSound == AMBIENT_SOUND_DOG)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("dog", -1);
    }
}

// PC 0x004B63C0
void JumpSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CGameObject*)pUserData)->SoundSource_PlayOneShotCue("genconcutscene", -1);
}

// PC 0x004B6460
void CCreature::SetId(const CObjectId& oidSelf)
{
    CGameObject::SetId(oidSelf);

    m_cFocus.SetOwner(oidSelf);
}

// PC 0x004C5E20
CCreature::CCreature()
    : m_bHealingEffect(0),
      m_bChiModeEffect(FALSE),
      m_vLastHitPosition(0.0f, 0.0f, 0.0f)
{
    m_pReplayModelAnimState = NULL;
    m_cFocus.SetOwner(GetId());

    m_vIlluminationColor = Vector(0.0f, 0.0f, 0.0f);
    m_pHeadModelPartIllumination = NULL;
    m_pBodyModelPartIllumination = NULL;
    m_fIlluminationDuration = 0.0f;

    SetParents();

    m_pCdFighter = NULL;
    m_pAnimBase = NULL;
    m_pCombatAnimationCallBack = NULL;
    m_pCombatSpellAnimationCallBack = NULL;
    m_pCombatCollisionActivationCallBack = NULL;
    m_pCombatCollisionDeactivationCallBack = NULL;
    m_pEvasionCallBack = NULL;
    m_bUseAreaTransitions = TRUE;

    m_cAnimationController.Init(this);
    m_cTargetingSystem.Init(this);
    m_cPathInfo.m_pCreature = this;

    m_nIconFloaty = -1;
    m_nFloatyIcon = -1;
    m_bHilited = FALSE;
    m_bDisableCombatAI = FALSE;
    m_bDisableCombatAIFromScripting = FALSE;
    m_pTriggerList = new CTriggerList();

    m_nLastHealSoundTime = 0;
    m_nAttackSoundDelay = 2 * (rand() % 5) + 15;
    m_eEmotion = 0;
    m_bEmotionHeld = FALSE;
    m_nSpawnAnimation = 0xFFFF;
    m_nDespawnAnimation = 0xFFFF;
    m_pCombatAnimation = NULL;
    m_fDespawnTime = 0.0f;
    m_pDeathCallBack = NULL;
    m_bFadeBody = 0;
    m_bScriptFade = 0;
    m_nFadeStartTime = 0;
    m_nFadeEndTime = 0;
    m_fSizeScale = 1.0f;

    SetAILevel(AI_LEVEL_HIGH);

    m_nOverrideBody = 0;
    m_nOverrideHead = 0;
    m_nLastHitStyle = -1;
    m_nNeutralBehavior = 0;
    m_nTurnAnimation = 0xFFFF;
    m_nFavoredMove = 0;
    m_nCutsceneMove = -1;
    m_nTemporaryStyleDuration = 0;
    m_nEmotionTime = 0;
    m_bUseDefaultDeath = TRUE;
    m_bPlotGiver = FALSE;
    m_bTravelGiver = FALSE;
    m_bFirstUpdate = 1;
    m_fStateTimer = 0.0f;
    m_fStateTime = 0.0f;
    m_bCombatAITargetted = FALSE;
    m_cRandomRewards.m_bActive = FALSE;
    m_cRandomRewards.m_nWeight = 1;
    m_bIsHenchman = FALSE;
    m_bSelectedHenchman = FALSE;
    m_nHenchmanState = 0;
    m_pPlotGiverEffect = NULL;
    m_pTravelGiverEffect = NULL;
    m_bHexGridValid = TRUE;
    m_fTurnAngle = 60.0f;
    m_nAlignment = 127;
    m_oidLastCombatTarget = CObjectId::INVALID_OID;
    m_nCastVFXCrust = -1;
    m_nHarmonicComboStyle = -1;
    m_bEnableOrientationChange = TRUE;
    m_bHealthOverride = FALSE;
    m_nHealthOverride = 0;
    m_bChiOverride = FALSE;
    m_nChiOverride = 0;
    m_bFocusOverride = FALSE;
    m_nFocusOverride = 0;
    m_bDrunkOverride = FALSE;
    m_nDrunkOverride = 0;
    m_nVoiceOverAttempts = 0;
    m_pLoopingSoundCue = NULL;
    m_bStyleRIMLoaded = FALSE;
    m_fDestAlpha = 1.0f;
}

// PC 0x004CB150
CCreature::~CCreature()
{
    Clean();
    if (m_pHeadModelPartIllumination)
    {
        free(m_pHeadModelPartIllumination);
        m_pHeadModelPartIllumination = NULL;
    }
    if (m_pBodyModelPartIllumination)
    {
        free(m_pBodyModelPartIllumination);
        m_pBodyModelPartIllumination = NULL;
    }
    delete m_pTriggerList;
    m_pTriggerList = NULL;
    delete m_pLoopingSoundCue;
}

// PC 0x004C6890
void CCreature::Clean()
{
    CGameObject::Clean();
    CCrustEffect::DestroyAllEffects(m_oidSelf);
    if (m_pHeadModelPartIllumination)
    {
        free(m_pHeadModelPartIllumination);
        m_pHeadModelPartIllumination = NULL;
    }
    if (m_pBodyModelPartIllumination)
    {
        free(m_pBodyModelPartIllumination);
        m_pBodyModelPartIllumination = NULL;
    }
    m_fIlluminationDuration = 0.0f;
    m_vIlluminationColor = Vector(0.0f, 0.0f, 0.0f);
    delete m_pAppearance;
    m_pAppearance = NULL;
    DeleteReplayModelAnimState();
    m_fTimeFactor = 1.0f;
    m_fChiCharge = 0.0f;
    m_fHealth = 0.0f;
    m_nAlignment = 127;
    m_bTemporaryStyle = 0;
    if (m_pCombatAI)
    {
        delete m_pCombatAI;
        m_pCombatAI = NULL;
    }
    if (m_pKnockbackInfo)
    {
        delete m_pKnockbackInfo;
        m_pKnockbackInfo = NULL;
    }
    if (m_pRingOutInfo)
    {
        delete m_pRingOutInfo;
        m_pRingOutInfo = NULL;
    }
    m_cStatusList.ClearAllStatuses(FALSE);
    m_bCombatRemoved = FALSE;
    m_nCombatModeState = 0;
    m_nCombatModeTarget = 0;
    m_nCombatModeTimer = 0;
    m_nCombatModeRound = 0;
    m_nCombatRound = 0;
    m_nCombatState = 0;
    m_bAlwaysPacking = 0;
    m_nPowerUpCount = 0;
    m_bDisableCombatAI = FALSE;
    m_bDisableCombatAIFromScripting = FALSE;
    m_cTargetingSystem.Init(this);
    for (int i = 0; i < m_lStyles.num; i++)
    {
        delete m_lStyles[i];
    }
    m_lStyles.SetSize(0);
    m_bUseDefaultDeath = TRUE;
    m_bPlotGiver = FALSE;
    SetOverrideBodyMaterial(0);
    SetOverrideHeadMaterial(0);
    m_fStateTimer = 0.0f;
    m_fStateTime = 0.0f;
    m_bCombatAITargetted = FALSE;
    m_bIsHenchman = FALSE;
    m_bSelectedHenchman = FALSE;
    m_nHenchmanState = 0;
    m_bMaterialOverride = FALSE;
    m_oidLastCombatTarget = CObjectId::INVALID_OID;
    m_nCastVFXCrust = -1;
    m_nHarmonicComboStyle = -1;
}

// PC 0x004B6490
void CCreature::DeleteReplayModelAnimState()
{
    if (m_pReplayModelAnimState)
    {
        delete[] m_pReplayModelAnimState->m_cBase.m_pAnims;
        delete[] m_pReplayModelAnimState->m_cHead.m_pAnims;
        delete[] m_pReplayModelAnimState->m_cWeapon.m_pAnims;
        delete m_pReplayModelAnimState;
        m_pReplayModelAnimState = NULL;
    }
}

#define HENCHMAN_SELECTED               1
#define HENCHMAN_LEAVING                2
#define HENCHMAN_GONE                   3
#define ANIMATION_RUN_COMBAT            6
#define CORPSE_DEACTIVATE_DELAY         3000
#define MIN_CREATURE_ALPHA              0.4f
const float CCreature::CREATURE_MAX_PERSONAL_SPACE = 3.0f;
const float CCreature::STOP_TO_FULL_WALK_MILLISECONDS = 1000.0f;
const float PLAYER_WIND_FACTOR = 0.15f;
const float IDLE_BLEND_TIME = 0.2f;
const float IDLE_MINIMUM_TIME = 2.0f;
const float IDLE_MINIMUM_TIME_PLAYER = 0.4f;
const float CREATURE_PERSONAL_SPACE = 0.5f;

// PC 0x004B64E0
void CCreature::Init()
{
    CGameObject::Init();

    m_pHeadModelPartIllumination = NULL;
    m_pBodyModelPartIllumination = NULL;
    m_fIlluminationDuration = 0.0f;
    m_vIlluminationColor = Vector(0.0f, 0.0f, 0.0f);

    SetMinimumHealth(0);

    m_nAppearance = -1;
    m_nHeadType = -1;
    ClearBit(GAMEOBJECT_BIT_UNTARGETABLE);

    m_nCombatModeState = 0;
    m_nCombatModeTarget = 0;
    m_nCombatModeTimer = 0;
    m_nCombatModeRound = 0;
    m_fChiCharge = 0.0f;
    m_nChiPulse = 1;
    m_bTemporaryStyle = 0;

    m_pAnimBase = NULL;
    m_pAppearance = NULL;
    m_nAnimModFlags = 0;
    m_nAnimGroupsToggled = 0;
    m_nPauseType = 1;
    m_fAnimModTimer = 1000000.0f;
    m_fAnimModTime = 0.0f;

    m_fAnimationSpeed = 0.0f;
    m_fAnimationSpeedRate = 0.0f;
    m_fAnimationStrafe = 0.0f;
    m_bResistanceOverridden = 0;
    m_fDamageScale = 1.0f;
    m_nAlignment = 127;
    m_nRoom = GAMEOBJECT_ROOM_UNKNOWN;
    m_fTimeFactor = 1.0f;

    m_pCombatAI = new CCombatAI();
    m_pKnockbackInfo = new CKnockbackInfo(this);
    m_pRingOutInfo = new CRingOutInfo(this);

    m_nCurrentStyleIndex = -1;
    m_nBlockAnimation = 0;
    m_bCombatCallbacks = FALSE;
    m_nCombatState = 0;
    m_nCombatRound = 0;
    m_fPersonalSpace = CREATURE_PERSONAL_SPACE;
    m_nPowerUpCount = 0;
    m_bCombatRemoved = FALSE;

    m_cTargetingSystem.Init(this);

    ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
    m_bLipSyncing = FALSE;
    m_pCombatAnimation = NULL;
    m_fStateTimer = 0.0f;
    m_fStateTime = 0.0f;
    m_bCombatAITargetted = FALSE;
    m_bIsHenchman = FALSE;
    m_bSelectedHenchman = FALSE;
    m_nHenchmanState = 0;
    m_nPreviousAppearance = 0;
    m_bHexGridValid = TRUE;
    m_oidLastCombatTarget = CObjectId::INVALID_OID;
}

// PC 0x004C6B10
void CCreature::SetPositionFar(const Vector& vPosition, BOOL bHeightCheck)
{
    Vector vOldPosition = m_cPositional.m_vPosition;
    if (bHeightCheck)
    {
        m_cPositional.SetPositionWithHeightCheck(vPosition, GetArea());
    }
    else
    {
        m_cPositional.SetPosition(vPosition);
    }
    if (m_pAnimBase)
    {
        Vector vNewPosition = m_cPositional.m_vPosition;
        m_pAnimBase->SetPositionFar(vNewPosition);
    }
    m_vFarPosition = vPosition;
    UpdateSubareasOnMoveTo(vOldPosition, m_cPositional.m_vPosition, TRUE);
}

// PC 0x004B6730
void CCreature::SetOrientationFar(const Vector& vOrientation)
{
    Vector vOrient = normalize(vOrientation);
    m_cPositional.SetOrientation(vOrient);

    if (m_pAnimBase)
    {
        m_pAnimBase->SetOrientationFar(vOrient);
    }

    m_vDesiredOrientation = m_cPositional.m_vOrientation;
    m_vTargetOrientation = m_cPositional.m_vOrientation;
}

// PC 0x004C6BE0
BOOL CCreature::SetPosition(const Vector& vPosition, BOOL bHeightCheck)
{
    BOOL bMoved = FALSE;
    if (!AsCPlayerCreature() && (GetStatus(STATUS_DAMAGE_REACTION_LARGE) || GetStatus(STATUS_KNOCKED_BACK)) && !GetStatus(STATUS_NO_POSITION_CHECK))
    {
        CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(m_cPositional.m_vPosition, NULL, NULL);
        if (pRoom && pRoom->GetWalkMesh()->GetSurfaceMaterial(vPosition) == SURFACE_MATERIAL_RING_OUT)
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_RINGOUT, 2);
            ApplyEffect(pEffect, FALSE, FALSE);
            return TRUE;
        }
    }

    if (GetStatus(STATUS_NO_POSITION_CHECK))
    {
        m_cPositional.SetPosition(vPosition);
        if (m_pAnimBase)
        {
            m_pAnimBase->SetPosition(m_cPositional.m_vPosition, TRUE);
            bMoved = TRUE;
        }
    }
    else if (UpdateSubareasOnMoveTo(m_cPositional.m_vPosition, vPosition, FALSE) && (!GetStatus(STATUS_HELPLESS) || GetStatus(STATUS_DAMAGE_REACTION_LARGE)))
    {
        if (bHeightCheck)
        {
            m_cPositional.SetPositionWithHeightCheck(vPosition, GetArea());
        }
        else
        {
            m_cPositional.SetPosition(vPosition);
        }
        if (m_pAnimBase)
        {
            m_pAnimBase->SetPosition(m_cPositional.m_vPosition, FALSE);
            bMoved = TRUE;
        }
    }
    return bMoved;
}

// PC 0x004BF770
BOOL CCreature::SetOrientation(Vector vOrient, BOOL bInstant, int nTurnDirection, float fSpeed)
{
    if (!m_bEnableOrientationChange || GetIsStunnedOrKnockedDown())
    {
        OutputDebugStringA("m_bEnableOrientationChanges is false, or youre dying :(\n");
        return TRUE;
    }
    if (IsNan(vOrient))
    {
        EXOASSERTMSG(FALSE, "vOrient == Nan passed into CCreature::SetOrientation");
        SetVector(vOrient, 0.0f, 1.0f, 0.0f);
        //
    }
    m_fTurnAngle = fSpeed;
    vOrient.m_fZ = 0.0f;
    vOrient.Normalize();
    m_vDesiredOrientation = vOrient;
    if (!GetStatus(STATUS_EVASION))
    {
        SetStatus(STATUS_SCRIPTED_MOVE_HOLD, TRUE, (unsigned int)-1, 2.0f);
    }
    if (!bInstant && GetAppearance())
    {
        Vector vCurrent = m_cPositional.m_vOrientation;
        vCurrent.m_fZ = 0.0f;
        vCurrent.Normalize();
        float fDot = vCurrent * vOrient;
        float fAngle = min(1.0f, max(-1.0f, fDot));
        float fTurn = (float)acos(fAngle);
        fAngle = min(m_pAppearance->m_nSpinRate * g_pAppBase->GetFrameTime(), MAX_TURN_PER_FRAME) * (m_fTimeFactor * (float)DEGREES_TO_RADIANS);
        if (!(fTurn > fAngle) && nTurnDirection == TURN_NEAREST)
        {
            m_vTargetOrientation = vOrient;
            if (m_nTurnAnimation != TURN_ANIMATION_NONE && GetAnimBase()->IsAnimationPlaying(m_nTurnAnimation))
            {
                SetPauseAnimation(FALSE);
            }
            m_nTurnAnimation = TURN_ANIMATION_NONE;
        }
        else
        {
            if (nTurnDirection == TURN_NEAREST && cross(vCurrent, vOrient).m_fZ < 0.0f)
            {
                fAngle = -fAngle;
            }
            else if (nTurnDirection == TURN_RIGHT)
            {
                fAngle = -fAngle;
            }
            m_vTargetOrientation = Quaternion(zaxis, fAngle) * vCurrent;
            m_vTargetOrientation.m_fZ = 0.0f;
            m_vTargetOrientation.Normalize();
            if (fAngle < 0.0f)
            {
                if (m_nCombatState)
                {
                    m_nTurnAnimation = ANIMATION_COMBAT_TURN_RIGHT;
                }
                else
                {
                    m_nTurnAnimation = ANIMATION_TURN_RIGHT;
                }
            }
            else
            {
                if (m_nCombatState)
                {
                    m_nTurnAnimation = ANIMATION_COMBAT_TURN_LEFT;
                }
                else
                {
                    m_nTurnAnimation = ANIMATION_TURN_LEFT;
                }
            }
        }
        return m_nTurnAnimation == TURN_ANIMATION_NONE;
    }
    m_vTargetOrientation = vOrient;
    if (m_nTurnAnimation != TURN_ANIMATION_NONE && GetAnimBase() && GetAnimBase()->IsAnimationPlaying(m_nTurnAnimation))
    {
        SetPauseAnimation(FALSE);
    }
    m_nTurnAnimation = TURN_ANIMATION_NONE;
    return TRUE;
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

// PC 0x004C6DD0
void CCreature::UpdateOrientation()
{
    BOOL bReoriented = FALSE;
    if (AsCPlayerCreature() && AsCPlayerCreature()->GetCombatState() && !(g_pAppBase->GetCampaign()->m_nHexGridSize > 0) &&
        GetMainCombatTarget() != CObjectId::INVALID_OID)
    {
        CCreature* pTarget = (CCreature*)g_pAppBase->GetCampaign()->GetGameObject(GetMainCombatTarget());
        Vector vToTarget = pTarget->m_cPositional.m_vPosition - m_cPositional.m_vPosition;
        float fTargetYaw = Yaw(vToTarget);
        if ((float)fabs(Yaw(m_cPositional.m_vOrientation) - fTargetYaw) > MAX_TARGET_YAW)
        {
            ReorientToCombatTarget(NULL, TRUE, TRUE);
            bReoriented = TRUE;
        }
    }

    if (GetStatus(STATUS_SCRIPTED_MOVE_HOLD) && !GetStatus(STATUS_HELPLESS) &&
        !GetStatus(STATUS_POISON_HELPLESS) && !GetIsStunnedOrKnockedDown())
    {
        Vector vCurrent = m_cPositional.m_vOrientation;
        vCurrent.m_fZ = 0.0f;
        vCurrent.Normalize();
        if (vCurrent * m_vDesiredOrientation > ORIENTATION_REACHED_COSINE)
        {
            m_nTurnAnimation = TURN_ANIMATION_NONE;
            SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, (unsigned int)-1, 2.0f);
            m_pCombatAI->m_nTurnFrames = 0;
            return;
        }

        float fAngle;
        float fDot = vCurrent * m_vDesiredOrientation;
        if (fDot < -1.0f)
        {
            fAngle = -1.0f;
        }
        else if (fDot > 1.0f)
        {
            fAngle = 1.0f;
        }
        else
        {
            fAngle = fDot;
        }
        fAngle = (float)acos(fAngle) * RAD_TO_DEG;
        EXOASSERT(fAngle >= 0.0f);
        if (fAngle < 90.0f &&
            ((cross(vCurrent, m_vDesiredOrientation).m_fZ > 0.0f && cross(m_vTargetOrientation, m_vDesiredOrientation).m_fZ < 0.0f) ||
             (cross(vCurrent, m_vDesiredOrientation).m_fZ < 0.0f && cross(m_vTargetOrientation, m_vDesiredOrientation).m_fZ > 0.0f)))
        {
            m_vTargetOrientation = m_vDesiredOrientation;
            m_fTurnAngle = 90.0f;
        }

        if (!(fAngle < m_fTurnAngle) && m_nTurnAnimation != TURN_ANIMATION_NONE)
        {
            fAngle = fAngle * (1.0f / 60.0f);
            if (MAX_TURN_ANIMATION_SPEED < fAngle)
            {
                fAngle = MAX_TURN_ANIMATION_SPEED;
            }
            if (m_nCombatState)
            {
                CCombatAnimationElement cElement;
                cElement.m_nType = COMBAT_ANIM_TYPE_TRANSITION;
                cElement.m_nAnimation = 3;
                cElement.m_nMove = m_nTurnAnimation;
                cElement.m_fSpeed = fAngle;
                m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
            }
            else
            {
                unsigned short nCurrentAnimation = m_cAnimationController.m_nCurrentAnimation;
                if (!m_cAnimationController.SetAnimation(m_nTurnAnimation, fAngle, FALSE, 0.0f, NULL))
                {
                    CAnimation* pAnimation = g_pAppBase->m_pAnimationSystem->GetCurrentAnimation(this);
                    if (!pAnimation || g_pRules->m_cAnimations.GetLooping(pAnimation->m_nAnimation, NULL))
                    {
                        m_cPositional.SetOrientation(m_vTargetOrientation);
                        if (m_pAnimBase)
                        {
                            m_pAnimBase->SetOrientation(m_cPositional.m_vOrientation);
                        }
                    }
                }
                else if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0)
                {
                    if (nCurrentAnimation != ANIMATION_TURN_LEFT && nCurrentAnimation != ANIMATION_TURN_RIGHT)
                    {
                        m_nResumeAnimation = nCurrentAnimation;
                    }
                }
                else
                {
                    m_nResumeAnimation = TURN_ANIMATION_NONE;
                }
            }
        }
        else
        {
            m_cPositional.SetOrientation(m_vTargetOrientation);
            if (m_pAnimBase &&
                (!AsCPlayerCreature() ||
                 (AsCPlayerCreature() && AsCPlayerCreature()->m_nCombatState &&
                  AsCPlayerCreature()->m_pCamTransitionManager->m_nCameraType != BEHAVIOUR_TYPE_EXPLORE_CAMERA) ||
                 (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0)))
            {
                m_pAnimBase->SetOrientation(m_cPositional.m_vOrientation);
            }
            if (m_nTurnAnimation != TURN_ANIMATION_NONE && GetAnimBase()->IsAnimationPlaying(m_nTurnAnimation))
            {
                if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0 && m_nResumeAnimation != TURN_ANIMATION_NONE)
                {
                    m_cAnimationController.SetAnimation(m_nResumeAnimation, 1.0f, FALSE, 0.0f, NULL);
                    m_nResumeAnimation = TURN_ANIMATION_NONE;
                }
                else
                {
                    SetPauseAnimation(FALSE);
                }
            }
        }

        vCurrent = m_cPositional.m_vOrientation;
        if (vCurrent != m_vDesiredOrientation)
        {
            fDot = vCurrent * m_vDesiredOrientation;
            float fCosAngle = min(1.0f, max(-1.0f, fDot));
            float fTurn = (float)acos(fCosAngle);
            float fDegrees = min(m_pAppearance->m_nSpinRate * g_pAppBase->GetFrameTime(), MAX_TURN_PER_FRAME);
            fAngle = fDegrees * (m_fTimeFactor * (float)DEGREES_TO_RADIANS);
            if (fTurn > fAngle)
            {
                if (m_nTurnAnimation == ANIMATION_TURN_RIGHT || m_nTurnAnimation == ANIMATION_COMBAT_TURN_RIGHT)
                {
                    fAngle = -fAngle;
                }
                m_vTargetOrientation = Quaternion(zaxis, fAngle) * vCurrent;
                m_vTargetOrientation.m_fZ = 0.0f;
                m_vTargetOrientation.Normalize();
                if (bReoriented && AsCPlayerCreature() && !(g_pAppBase->GetCampaign()->m_nHexGridSize > 0) && AsCPlayerCreature()->m_nCombatState)
                {
                    SetOrientation(m_vTargetOrientation, TRUE, TURN_NEAREST, 360.0f);
                    if (m_pAnimBase)
                    {
                        m_pAnimBase->SetOrientation(m_vTargetOrientation);
                    }
                }
            }
            else
            {
                m_vTargetOrientation = m_vDesiredOrientation;
            }
        }
        if (m_nCombatState)
        {
            m_pCombatAI->m_nTurnFrames++;
        }
        return;
    }

    m_nTurnAnimation = TURN_ANIMATION_NONE;
    SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, (unsigned int)-1, 2.0f);
    m_pCombatAI->m_nTurnFrames = 0;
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

// PC 0x004D07B0
void CCreature::Transform(int nAppearance, int nHeadType)
{
    if (nAppearance < 0 || !GetAnimBase() || !GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        return;
    }

    m_nPreviousAppearance = GetAppearanceType();
    float fTimeFactor = m_fTimeFactor;
    float fBodySpeed = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetBaseAnimationSpeed();
    float fHeadSpeed = fBodySpeed;
    if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
    {
        fHeadSpeed = GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->GetBaseAnimationSpeed();
    }

    m_nAppearance = nAppearance;
    m_nHeadType = nHeadType;
    LoadAnimBase("", ANIMBASE_MODEL_HEAD);
    GetAppearance()->CreateBodyAppearance(GetAppearanceType());
    GetAppearance()->CreateHeadAppearance(GetHeadType(), FALSE);
    GetAppearance()->m_pAnimBase->CAnimBase::SetDecalTint(GetDecalTint());
    GetAppearance()->m_pAnimBase->SetDecalTint(GetDecalTint());
    GetAppearance()->InitShadowSets(GetAppearanceType());
    if (!GetAnimBase()) { g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CCreature::Transform(): No AnimBase for a creature! Crashy crashy!"); }
    if (!GetArea()) { g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CCreature::Transform(): No area to attach to! Crashy crashy!"); }
    CAnimBase* pAnimBase = GetAnimBase();
    CAurScene* pScene = GetArea()->m_pScene;
    pAnimBase->AttachToScene(pScene);

    if (m_pCdFighter)
    {
        delete m_pCdFighter;
    }
    m_pCdFighter = new CCdFighter(this, GetAppearance()->GetSkeletonType());

    m_lWeaponHooks.SetSize(0);
    m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->EnumParts(EnumWeapHooks, &m_lWeaponHooks);
    qsort(m_lWeaponHooks.m_pList, m_lWeaponHooks.m_nCount, sizeof(CAurPart*), CompAurPart);

    C2DA* pAppearances = g_pRules->Get2DArrays()->GetAppearanceTable();
    pAppearances->GetINTEntry(GetAppearance()->GetAppearance(), "AlwaysPacking", &m_bAlwaysPacking);
    if (m_bAlwaysPacking)
    {
        EquipWeapons(FALSE);
    }
    pAppearances->GetFLOATEntry(m_pAppearance->GetAppearance(), "PERSPACE", &m_fPersonalSpace);
    if (pAppearances->GetINTEntry(GetAppearance()->GetAppearance(), "HEADTRACK", &m_bLookAtAllowed))
    {
        m_bLookAtAllowed = FALSE;
        m_fLookAtYawRange = 0.0f;
        m_fLookAtPitchRange = 0.0f;
        m_sLookAtNode = "";
    }
    else
    {
        pAppearances->GetFLOATEntry(m_pAppearance->GetAppearance(), "HEAD_ARC_H", &m_fLookAtYawRange);
        pAppearances->GetFLOATEntry(GetAppearance()->GetAppearance(), "HEAD_ARC_V", &m_fLookAtPitchRange);
        m_sLookAtNode = "hturn_g";
    }

    SetPositionFar(m_cPositional.m_vPosition, TRUE);
    SetOrientationFar(m_cPositional.m_vOrientation);
    RegisterSoundCallbacks();
    if (!m_pEvasionCallBack)
    {
        m_pEvasionCallBack = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->RegisterStringCallBack(EvasionCallBack, "*", this, 10.0f, true);
    }
    if (!m_pEyeGlowCallBack)
    {
        m_pEyeGlowCallBack = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->RegisterStringCallBack(EyeGlowCallBack, "*", this, 10.0f, true);
    }
    if (m_nCombatState)
    {
        RegisterCombatCallbacks();
        m_pCombatAnimation->PlayReadyAnimation(0.0f);
    }

    // The new model runs at the speed of the old one
    SetTimeFactor(fTimeFactor);
    GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetBaseAnimationSpeed(fBodySpeed, true);
    if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
    {
        GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetBaseAnimationSpeed(fHeadSpeed, true);
    }

    LoadSharedCombatStuntmodel();
    AttachAreaStuntModel();
    EndBlockEffects(TRUE);
    SetStatus(STATUS_HEALING, FALSE, -1, 2.0f);
    switch (m_nChiMode)
    {
    case CHI_MODE_CHARGE:
        SetStatus(STATUS_CHARGING, FALSE, -1, 2.0f);
        break;
    case CHI_MODE_FOCUS:
        SetStatus(STATUS_FOCUS_START, FALSE, -1, 2.0f);
        SetStatus(STATUS_FOCUS_LOOP, FALSE, -1, 2.0f);
        SetStatus(STATUS_FOCUS_END, FALSE, -1, 2.0f);
        break;
    case CHI_MODE_STRIKE:
        SetStatus(STATUS_CHI_MODE, FALSE, -1, 2.0f);
        break;
    }
    GetAppearance()->CreateSpawnCrust(GetAppearanceType());

    // Put the models into the pose of the new skeleton at once
    Gob* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    if (pModel)
    {
        pModel->PlayAnimation("pause", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f, -1.0f, NULL);
        pModel->AnimateExternal(0.001f);
        pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
    }
    pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD);
    if (pModel)
    {
        pModel->PlayAnimation("pause", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f, -1.0f, NULL);
        pModel->AnimateExternal(0.001f);
        pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
    }
}

// PC 0x004CF410
void CCreature::RegisterCombatCallbacks()
{
    DeregisterCombatCallbacks();

    Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);

    m_pCombatAnimationCallBack = pModel->RegisterStringCallBack(CCreature::CombatAnimationCallBack, "*", this, 10.0f, true);
    m_bCombatCallbacks = TRUE;
    m_pCombatSpellAnimationCallBack = pModel->RegisterStringCallBack(CCreature::CombatSpellAnimationCallBack, "Cast", this, 10.0f, true);
    m_pCombatCollisionActivationCallBack = pModel->RegisterStringCallBack(CCreature::CombatCollisionActivationCallBack, "HitOn", this, 10.0f, true);
    m_pCombatCollisionDeactivationCallBack = pModel->RegisterStringCallBack(CCreature::CombatCollisionDeactivationCallBack, "HitOff", this, 10.0f, true);
    m_pSlamCallBack = pModel->RegisterStringCallBack(CCreature::SlamCallBack, "slam", this, 10.0f, true);
    m_pSlamVFXCallBack = pModel->RegisterStringCallBack(CCreature::SlamVFXCallBack, "slamfx", this, 10.0f, true);
}

// PC 0x004B67C0
void CCreature::DeregisterCombatCallbacks()
{
    Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);

    if (m_pCombatAnimationCallBack && m_bCombatCallbacks)
    {
        pModel->DeregisterStringCallback(m_pCombatAnimationCallBack);
    }
    m_bCombatCallbacks = FALSE;
    if (m_pCombatSpellAnimationCallBack)
    {
        pModel->DeregisterStringCallback(m_pCombatSpellAnimationCallBack);
    }
    if (m_pCombatCollisionActivationCallBack)
    {
        pModel->DeregisterStringCallback(m_pCombatCollisionActivationCallBack);
    }
    if (m_pCombatCollisionDeactivationCallBack)
    {
        pModel->DeregisterStringCallback(m_pCombatCollisionDeactivationCallBack);
    }
    if (m_pSlamCallBack)
    {
        pModel->DeregisterStringCallback(m_pSlamCallBack);
    }
    if (m_pSlamVFXCallBack)
    {
        pModel->DeregisterStringCallback(m_pSlamVFXCallBack);
    }
}

// PC 0x004BFC70
void CCreature::RegisterSoundCallbacks()
{
    Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    if (pModel)
    {
        pModel->RegisterStringCallBack(LandingEvent, "Land", this, 10.0f, true);
        pModel->RegisterStringCallBack(JumpSoundEvent, "snd_jump", this, 10.0f, true);
        pModel->RegisterStringCallBack(FootstepEvent, "Footstep", this, 10.0f, true);
        pModel->RegisterStringCallBack(AttackSoundEvent, "snd_attack", this, 10.0f, true);
        pModel->RegisterStringCallBack(SwingSoundEvent, "snd_swing", this, 10.0f, true);
        pModel->RegisterStringCallBack(SoundSetEvent, "snd_soundset", this, 10.0f, true);
        pModel->RegisterStringCallBack(WeaponHitGroundEvent, "snd_wpn_gnd", this, 10.0f, true);
        pModel->RegisterStringCallBack(AmbientSoundEvent, "snd_ambient", this, 10.0f, true);
        pModel->RegisterStringCallBack(SetFootstepL, "runtranl", this, 10.0f, true);
        pModel->RegisterStringCallBack(SetFootstepR, "runtranr", this, 10.0f, true);
    }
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

// PC 0x004CF500
void CCreature::Activate()
{
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    EXOASSERTMSG(pArea, "CCreature::Activate() : Trying to activate a creating in a non-existant area!\n");
    CGameObject::Activate();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        int nHenchman = pPlayer->GetHenchmanIndex(this);
        if (nHenchman != -1 && m_bSelectedHenchman == FALSE)
        {
            pPlayer->LoadHenchmanLevelData(nHenchman, this, FALSE);
            m_bIsHenchman = TRUE;
            if (pPlayer->m_aHenchmen[nHenchman].m_nAppearance != -1)
            {
                m_nAppearance = pPlayer->m_aHenchmen[nHenchman].m_nAppearance;
            }
        }
    }
    if (m_bIsHenchman && m_bSelectedHenchman == FALSE)
    {
        m_bSelectedHenchman = HENCHMAN_SELECTED;
        BOOL bOtherRoom = FALSE;
        DetermineRoom();
        if (pPlayer && pPlayer->m_nRoom == -1)
        {
            pPlayer->DetermineRoom();
            bOtherRoom = pPlayer->GetRoom() != GetRoom();
        }
        if (!(g_pAppBase->GetCampaign()->m_nHexGridSize > 0) && m_nRoom < 0 && bOtherRoom)
        {
            return;
        }
    }

    m_pPlotGiverEffect = NULL;
    CheckStyleList();
    GetTriggerList()->m_oidOwner.m_nId = m_oidSelf.m_nId;
    m_pCombatAnimation = new CCombatAnimation(this);
    LoadAnimBase("", ANIMBASE_MODEL_HEAD);
    GetAppearance()->CreateBodyAppearance(GetAppearanceType());
    GetAppearance()->CreateHeadAppearance(GetHeadType(), FALSE);
    const Vector& vBodyTint = GetDecalTint();
    GetAppearance()->m_pAnimBase->CAnimBase::SetDecalTint(vBodyTint);
    const Vector& vHeadTint = GetDecalTint();
    GetAppearance()->m_pAnimBase->SetDecalTint(vHeadTint);
    GetAppearance()->InitShadowSets(GetAppearanceType());
    GetAppearance()->CreateSpawnCrust(GetAppearanceType());
    SetOverrideBodyMaterial(m_nOverrideBody);
    SetOverrideHeadMaterial(m_nOverrideHead);
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
    if (!GetAnimBase()) { g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CCreature::ActivateInArea(): No AnimBase for a creature! Crashy crashy!"); }
    GetAnimBase()->AttachToScene(pArea->GetScene());
    m_pCdFighter = new CCdFighter(this, GetAppearance()->GetSkeletonType());
    ApplyPauseType();

    m_lWeaponHooks.SetSize(0);
    m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->EnumParts(EnumWeapHooks, &m_lWeaponHooks);
    qsort(m_lWeaponHooks.m_pList, m_lWeaponHooks.m_nCount, sizeof(CAurPart*), CompAurPart);
    g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(m_pAppearance->GetAppearance(), "AlwaysPacking", &m_bAlwaysPacking);
    if (m_bAlwaysPacking)
    {
        EquipWeapons(FALSE);
    }

    CWalkHitInfo cHitInfo;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_WALKABLE;
    Vector vSafe(0.0f, 0.0f, 0.0f);
    if (pArea->ComputeSafeLocation(m_cPositional.m_vPosition, 1.0f, &m_cPathInfo, FALSE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE) == TRUE)
    {
        SetPositionFar(vSafe, TRUE);
    }
    else
    {
        SetPositionFar(m_cPositional.m_vPosition, TRUE);
    }
    m_nRoom = -1;
    DetermineRoom();
    SetOrientationFar(m_cPositional.m_vOrientation);
    m_fAnimationStrafe = 0.0f;
    m_fAnimationSpeed = 0.0f;
    m_fAnimationSpeedScale = 0.0f;
    Gob* pBody = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    AttachAreaStuntModel();
    RegisterSoundCallbacks();
    LoadSharedCombatStuntmodel();

    Gob* pModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
    if (pModel)
    {
        pModel->PlayAnimation("pause", 1.0f, 0, 0.0f, 0.0f, NULL);
        CAurScene* pScene = pModel->GetScene();
        bool bAnimating = true;
        if (pScene)
        {
            bAnimating = pModel->GetScene()->IsAnimating();
            pModel->GetScene()->EnableAnimations();
        }
        pModel->AnimateExternal(0.01f);
        pModel->PlayAnimation("pause", 1.0f, Gob::ANIMATION_FLAG_STOP, 0.0f, -1.0f, NULL);
        if (pScene && !bAnimating)
        {
            pModel->GetScene()->DisableAnimations();
        }
    }
    if (m_pReplayModelAnimState)
    {
        m_pAnimBase->LoadModelAnimState(m_pReplayModelAnimState);
        DeleteReplayModelAnimState();
    }

    m_oidLookAtTarget.m_nId = CObjectId::INVALID_OID.m_nId;
    if (!g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(m_pAppearance->GetAppearance(), "HEADTRACK", &m_bLookAtAllowed))
    {
        m_bLookAtAllowed = FALSE;
        m_fLookAtYawRange = 0.0f;
        m_fLookAtPitchRange = 0.0f;
        m_sLookAtNode = "";
    }
    else
    {
        g_pRules->Get2DArrays()->GetAppearanceTable()->GetFLOATEntry(m_pAppearance->GetAppearance(), "HEAD_ARC_H", &m_fLookAtYawRange);
        g_pRules->Get2DArrays()->GetAppearanceTable()->GetFLOATEntry(m_pAppearance->GetAppearance(), "HEAD_ARC_V", &m_fLookAtPitchRange);
        m_sLookAtNode = "hturn_g";
    }
    if (!g_pRules->Get2DArrays()->GetAppearanceTable()->GetFLOATEntry(m_pAppearance->GetAppearance(), "PERSPACE", &m_fPersonalSpace))
    {
        m_fPersonalSpace = CREATURE_PERSONAL_SPACE;
    }
    CCreatureAppearance* pAppearance = GetAppearance();
    float fPersonalSpace = m_fPersonalSpace;
    pAppearance->GetAnimBase()->m_pModel->SetPersonalSpace(fPersonalSpace);

    if (PlayAnimationBySpeed(0, 2))
    {
        if (pModel)
        {
            pModel->PlayAnimation(NULL, 1.0f, Gob::ANIMATION_FLAG_REMOVE_QUEUED, 0.0f, -1.0f, NULL);
        }
    }
    else if (m_cAnimationController.m_nCurrentAnimation == ANIMATION_PAUSE)
    {
        m_cAnimationController.m_nCurrentAnimation = -1;
        if (!PlayAnimationBySpeed(0, 2))
        {
            m_cAnimationController.m_nCurrentAnimation = ANIMATION_PAUSE;
        }
    }

    if (GetMaterialOverride() >= 0 && GetMaterialOverride())
    {
        CExoString sMaterial;
        g_pRules->Get2DArrays()->GetOverrideMaterialsTable()->GetCExoStringEntry(GetMaterialOverride(), OVERMATERIALS_COLUMN_MAT, &sMaterial);
        sMaterial = sMaterial;
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetLocalMaterial(sMaterial.CStr());
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetLocalMaterial(sMaterial.CStr());
        }
    }
    if (GetCGameObject_Effects())
    {
        GetCGameObject_Effects()->Activate();
    }
    if (m_fChiCharge > 0.0f)
    {
        CGameEffect* pEffect = new CGameEffect(TRUE);
        pEffect->SetDurationType(CGameEffect::DURATION_TYPE_INSTANTANEOUS);
        pEffect->m_nType = CEffectListHandler::EFFECT_CHICHARGED;
        pEffect->SetFloat(1, m_fChiCharge);
        ApplyEffect(pEffect, TRUE, FALSE);
        m_bChiModeEffect = TRUE;
    }
    m_bUseAreaTransitions = TRUE;
    m_bCombatCallbacks = FALSE;
    m_pEvasionCallBack = pBody->RegisterStringCallBack(EvasionCallBack, "*", this, 10.0f, true);
    m_pEyeGlowCallBack = pBody->RegisterStringCallBack(EyeGlowCallBack, "*", this, 10.0f, true);

    CExoString sSoundCue;
    if (g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(m_pAppearance->GetAppearance(), "DefaultSoundCue", &sSoundCue))
    {
        m_pLoopingSoundCue = new CSoundCue;
        PlayLoopingSound(m_pLoopingSoundCue, sSoundCue, (unsigned long)-1);
    }
    m_vFarPosition = m_cPositional.m_vPosition;
    SetChiMode(CHI_MODE_STRIKE);
    if (m_nSpawnAnimation != 0xFFFF)
    {
        SetAnimation(m_nSpawnAnimation, 1.0f, 2050, 0.0f, NULL);
    }

    float fBodyScale = GetArea()->m_pScene->GetObjectScale(GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY));
    GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetObjectScale(fBodyScale * m_fSizeScale, true);
    if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
    {
        float fHeadScale = GetArea()->m_pScene->GetObjectScale(GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD));
        GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetObjectScale(fHeadScale * m_fSizeScale, true);
    }
    if (m_fIlluminationDuration > 0.0f)
    {
        IlluminationSet(m_vIlluminationColor, m_fIlluminationDuration);
    }
    GetCombatAI()->SetCreature(m_oidSelf.m_nId, this);
    m_cRandomRewards.Load(this);
    UpdateIsAllowedToFade(m_bPlotGiver == FALSE);
    if (m_fDestAlpha != 1.0)
    {
        GetAnimBase()->FadeAlpha(m_fDestAlpha, 0.0f);
    }

    if (m_bIsHenchman && m_bSelectedHenchman == HENCHMAN_SELECTED)
    {
        m_bSelectedHenchman = HENCHMAN_LEAVING;
        if (m_nHenchmanState)
        {
            GetCGameObject_VisualEffects()->Create(VFX_HENCHMAN_APPEAR, TRUE, EFFECT_LOD_HIGH, 0, 0, (unsigned long)-1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
            if (GetAnimBase())
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
                if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
                }
                GetAnimBase()->FadeAlpha(1.0f, 0.5f);
            }
            m_nHenchmanState = 0;
        }
    }
}

// PC 0x004C7680
void CCreature::Deactivate(BOOL bKeepActive)
{
    if (m_nDespawnAnimation != 0xFFFF)
    {
        if (m_bEnableOrientationChange)
        {
            m_aBitArray[0] &= ~(1 << GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
            m_cAnimationController.SetAnimation(m_nDespawnAnimation, 1.0f, FALSE, 0, NULL);
        }
        m_fDespawnTime = m_pAnimBase->GetAnimationLength(m_nDespawnAnimation);
        if (m_fDespawnTime == 0.0f)
        {
            m_fDespawnTime = 1.0f;
        }
        m_fDespawnTime *= 0.001f;
        return;
    }
    if (m_pPlotGiverEffect)
    {
        CCrustEffect::Finish(m_pPlotGiverEffect, FALSE);
        m_pPlotGiverEffect = NULL;
    }
    if (m_pTravelGiverEffect)
    {
        CCrustEffect::Finish(m_pTravelGiverEffect, FALSE);
        m_pTravelGiverEffect = NULL;
    }
    CCrustEffect::FinishAllEffects(m_oidSelf);
    if (m_nIconFloaty != -1)
    {
        CFloatyManager().KillElementManaged(m_nIconFloaty, CObjectId::INVALID_OID);
        m_nIconFloaty = -1;
    }
    m_nFloatyIcon = -1;
    m_cAnimationController.m_nCurrentAnimation = -1;
    GetTriggerList()->RemoveFromCombatAreas(FALSE);
    if (m_bIsHenchman)
    {
        if (m_bSelectedHenchman != HENCHMAN_GONE)
        {
            CGameObject::Deactivate(bKeepActive);
        }
    }
    else
    {
        CGameObject::Deactivate(bKeepActive);
    }
    if (m_lStyles.num > 0)
    {
        RemoveStyleRIM(GetCurrentStyle());
    }
    if (GetAnimBase())
    {
        if (m_aBitArray[0] & (1 << GAMEOBJECT_BIT_ANIMATION_LOCKED))
        {
            g_pAppBase->GetCampaign()->m_pStuntModelManager->Clean(this);
        }
        GetAnimBase()->UnloadModel(ANIMBASE_MODEL_BODY);
    }
    if (m_pAnimBase)
    {
        DeleteAnimBaseSafe();
        m_pAnimBase = NULL;
    }
    if (m_pAppearance)
    {
        delete m_pAppearance;
        m_pAppearance = NULL;
    }
    if (m_pCdFighter)
    {
        delete m_pCdFighter;
        m_pCdFighter = NULL;
    }
    if (m_pCombatAnimation)
    {
        delete m_pCombatAnimation;
        m_pCombatAnimation = NULL;
    }
    if (m_bIsHenchman)
    {
        m_bSelectedHenchman = m_bSelectedHenchman == HENCHMAN_GONE;
    }
}

// PC 0x004B6860
void CCreature::SetAnimationSpeed(float fSpeed, float fStrafe)
{
    ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
    m_fAnimationStrafe = fStrafe;
    m_fAnimationSpeed = fSpeed;
}

// PC 0x004C7910
BOOL CCreature::SetPrecalculatedPosition(const Vector& vPosition, Vector* pvResult)
{
    if (!GetArea())
    {
        return FALSE;
    }

    CMoveData cMoveData(GetArea());
    cMoveData.m_nBlockingMaterialMask = MATERIAL_MASK_PLAYER;
    cMoveData.m_nNonBlockingMaterialMask = MATERIAL_MASK_NONBLOCKING_PLAYER;
    cMoveData.m_pPathInfo = &m_cPathInfo;
    cMoveData.m_fPersonalSpace = GetPersonalSpace();
    cMoveData.m_fHeight = 0.5f;
    cMoveData.m_oidSelf = CObjectId(GetId());
    cMoveData.m_vPosition = m_cPositional.m_vPosition;
    cMoveData.m_vDesiredPosition = vPosition;
    if (AsCPlayerCreature())
    {
        cMoveData.m_bTestTriggers = TRUE;
    }

    if (CMovementSystem().Move(cMoveData))
    {
        if (pvResult)
        {
            *pvResult = cMoveData.m_vPosition;
            return TRUE;
        }
        SetPosition(cMoveData.GetPosition(), FALSE);
        return TRUE;
    }
    return FALSE;
}

// PC 0x004BFD90
CCreatureAppearance* CCreature::LoadAnimBase(const CResRef& cResRef, unsigned char nAppearanceType)
{
    DeleteAnimBaseSafe();
    delete m_pAppearance;
    m_pAppearance = NULL;

    m_pAnimBase = new CAnimBaseHead();
    m_pAnimBase->m_oidOwner = CObjectId(GetId());
    if (cResRef.IsValid())
    {
        m_pAnimBase->LoadModel(cResRef, nAppearanceType);
        SetPauseAnimation(FALSE);
    }

    m_pAppearance = new CCreatureAppearance((CAnimBaseHead*)m_pAnimBase);
    return m_pAppearance;
}

// PC 0x004BA210
BOOL CCreature::PlayAnimationBySpeed(int nAnimation, int nPlayFlags)
{
    if (GetIsStunnedOrKnockedDown() ||
        GetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED) ||
        (m_nCombatState && !m_pCombatAnimation->IsMovementAllowed()))
    {
        return FALSE;
    }

    if (GetCGameObject_AI()->GetCurrentActionId() == ACTION_PLAYANIMATION)
    {
        return FALSE;
    }
    if (m_nTurnAnimation != 0xFFFF)
    {
        return FALSE;
    }
    if (GetCGameObject_AI()->GetCurrentActionId() == ACTION_MOVETOPOINT)
    {
        return FALSE;
    }

    if (GetCGameObject_AI()->m_oidConversationOwner != CObjectId::INVALID_OID.m_nId)
    {

        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(GetCGameObject_AI()->m_oidConversationOwner));
        if (pOwner && pOwner->GetCGameObject_AI() && pOwner->GetCGameObject_AI()->m_pConversation)
        {
            if (!(pOwner->GetCGameObject_AI()->m_bInConversation > 0))
            {
                return FALSE;
            }
        }
        else
        {
            GetCGameObject_AI()->SetConversationOwner((unsigned long)-1);
        }
    }

    if (m_aBitArray[0] & (1 << GAMEOBJECT_BIT_SCRIPTED_ANIMATION))
    {
        return FALSE;
    }

    return m_cAnimationController.PlayAnimationBySpeed(nAnimation, nPlayFlags);
}

// PC 0x004BA340
unsigned long CCreature::GetAnimModFlags()
{
    unsigned long nFlags = m_pAppearance->m_nAnimModFlags | m_nAnimModFlags;

    if (IsBadlyInjured())
    {
        nFlags |= ANIMMOD_FLAG_INJURED;
    }
    if (GetStatus(STATUS_DRUNK))
    {
        nFlags |= ANIMMOD_FLAG_DRUNK;
    }
    if (m_fAnimModTimer < IDLE_BLEND_TIME && (m_fAnimModTime > IDLE_MINIMUM_TIME || (m_fAnimModTime > IDLE_MINIMUM_TIME_PLAYER && AsCPlayerCreature())))
    {
        nFlags |= ANIMMOD_FLAG_IDLE;
    }

    return nFlags;
}

// PC 0x004B6880
unsigned long CCreature::GetAnimGroupsBlocked()
{
    return m_nAnimGroupsToggled ^ m_pAppearance->m_nAnimGroupsBlocked;
}

// PC 0x004C7AC0
BOOL CCreature::Load(CResGFF* pRes, CResStruct* pStruct)
{
    if (!CGameObject::Load(pRes, pStruct))
    {
        return FALSE;
    }
    m_vDesiredOrientation = m_cPositional.m_vOrientation;
    m_vTargetOrientation = m_cPositional.m_vOrientation;
    CResStruct cMovement;
    CResStruct cStats;
    CResStruct cOther;
    CResStruct cCombatProb;
    BOOL bSuccess;

    m_bEnableOrientationChange = pRes->ReadFieldINT(pStruct, "EnOrientChange", bSuccess, TRUE);
    m_bMaterialOverride = pRes->ReadFieldINT(pStruct, "MatOver", bSuccess, 0);
    m_bUseDefaultDeath = pRes->ReadFieldINT(pStruct, "UseDefaultDeath", bSuccess, TRUE);
    m_bPlotGiver = pRes->ReadFieldBYTE(pStruct, "PlotGiver", bSuccess, 0);
    m_bTravelGiver = pRes->ReadFieldBYTE(pStruct, "TravelGiver", bSuccess, 0);
    m_nPauseType = pRes->ReadFieldINT(pStruct, "PauseType", bSuccess, 1);
    if (pRes->GetStructFromStruct(&cMovement, pStruct, "Movement"))
    {
        m_fAnimationSpeed = pRes->ReadFieldFLOAT(&cMovement, "Speed", bSuccess, 0.0f);
        m_fAnimationStrafe = pRes->ReadFieldFLOAT(&cMovement, "Strafe", bSuccess, 0.0f);
    }

    if (!pRes->GetStructFromStruct(&cOther, pStruct, "Other"))
    {
        return FALSE;
    }
    m_fIlluminationDuration = pRes->ReadFieldFLOAT(&cOther, "IlluminationDuration", bSuccess, 0.0f);
    if (m_fIlluminationDuration > 0.0f)
    {
        m_vIlluminationColor.m_fX = pRes->ReadFieldFLOAT(&cOther, "IlluminationR", bSuccess, 0.0f);
        m_vIlluminationColor.m_fY = pRes->ReadFieldFLOAT(&cOther, "IlluminationG", bSuccess, 0.0f);
        m_vIlluminationColor.m_fZ = pRes->ReadFieldFLOAT(&cOther, "IlluminationB", bSuccess, 0.0f);
    }
    else
    {
        m_vIlluminationColor = Vector(0.0f, 0.0f, 0.0f);
    }
    SetAggressivenessValue(pRes->ReadFieldWORD(&cOther, "Aggressiveness", bSuccess, 0));
    m_bUseDefaultStyleAI = pRes->ReadFieldBYTE(&cOther, "UseDefaultStyleAI", bSuccess, 0);
    m_nCombatTemplate = pRes->ReadFieldWORD(&cOther, "CombatTemplate", bSuccess, 0);
    m_nCombatTeam = pRes->ReadFieldWORD(&cOther, "CombatTeam", bSuccess, 0);
    m_nRecoveryTime = pRes->ReadFieldWORD(&cOther, "RecoveryTime", bSuccess, 0);
    m_nFavoredMove = pRes->ReadFieldWORD(&cOther, "FavoredMove", bSuccess, 0);
    m_bObtainPowerUp = pRes->ReadFieldBYTE(&cOther, "ObtainPowerUp", bSuccess, 0);
    m_nNeutralBehavior = pRes->ReadFieldINT(&cOther, "NeutralBehavior", bSuccess, 0);
    m_fDestAlpha = pRes->ReadFieldFLOAT(&cOther, "DestAlpha", bSuccess, 1.0f);
    m_bDisableCombatAIFromScripting = pRes->ReadFieldBYTE(&cOther, "DisableCombatAI", bSuccess, 0);
    m_pCombatAI->SetAttackPattern(pRes->ReadFieldINT(&cOther, "AttackPattern", bSuccess, 0));
    m_nOverrideBody = pRes->ReadFieldINT(pStruct, "OverrideBody", bSuccess, 0);
    m_nOverrideHead = pRes->ReadFieldINT(pStruct, "OverrideHead", bSuccess, 0);

    if (!pRes->GetStructFromStruct(&cCombatProb, &cOther, "CombatProb"))
    {
        m_pCombatProbabilities[COMBAT_PROBABILITY_ATTACK] = 0.4f;
        m_pCombatProbabilities[COMBAT_PROBABILITY_BLOCK] = 0.15f;
        m_pCombatProbabilities[COMBAT_PROBABILITY_HEAL] = 0.15f;
        m_pCombatProbabilities[COMBAT_PROBABILITY_MOVE] = 0.2f;
        m_pCombatProbabilities[COMBAT_PROBABILITY_SWITCH] = 0.05f;
        m_pCombatProbabilities[COMBAT_PROBABILITY_IDLE] = 0.05f;
    }
    else
    {
        m_pCombatProbabilities[COMBAT_PROBABILITY_ATTACK] = pRes->ReadFieldFLOAT(&cCombatProb, "Attack", bSuccess, 0.4f);
        m_pCombatProbabilities[COMBAT_PROBABILITY_BLOCK] = pRes->ReadFieldFLOAT(&cCombatProb, "Block", bSuccess, 0.15f);
        m_pCombatProbabilities[COMBAT_PROBABILITY_HEAL] = pRes->ReadFieldFLOAT(&cCombatProb, "Heal", bSuccess, 0.15f);
        m_pCombatProbabilities[COMBAT_PROBABILITY_MOVE] = pRes->ReadFieldFLOAT(&cCombatProb, "Move", bSuccess, 0.2f);
        m_pCombatProbabilities[COMBAT_PROBABILITY_SWITCH] = pRes->ReadFieldFLOAT(&cCombatProb, "SwitchStyle", bSuccess, 0.05f);
        m_pCombatProbabilities[COMBAT_PROBABILITY_IDLE] = pRes->ReadFieldFLOAT(&cCombatProb, "Idle", bSuccess, 0.05f);
    }

    unsigned char nSize = pRes->ReadFieldBYTE(&cOther, "Size", bSuccess, 0);
    unsigned int nSeed = 0;
    switch (nSize)
    {
    case CREATURE_SIZE_SMALL:
        m_fSizeScale = CREATURE_SCALE_SMALL;
        break;
    case CREATURE_SIZE_LARGE:
        m_fSizeScale = CREATURE_SCALE_LARGE;
        break;
    case CREATURE_SIZE_CUSTOM:
    {
        for (int i = 0; i < m_sTag.GetLength(); i++)
        {
            int nChar = m_sTag[i];
            nSeed += (_Pow_int(10, i) + 1) * nChar;
        }
        m_fSizeScale = (nSeed % 10) * 0.01f + CREATURE_SCALE_SMALL;
        break;
    }
    default:
        m_fSizeScale = 1.0f;
        break;
    }

    if (!pRes->GetStructFromStruct(&cStats, pStruct, "Stats"))
    {
        return FALSE;
    }
    if (!AsCPlayerCreature() || g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_JADEMASTER)
    {
        m_nAlignment = pRes->ReadFieldINT(&cStats, "Alignment", bSuccess, 127);
    }
    if (!AsCPlayerCreature() || g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        m_fChi = pRes->GetFieldType(&cStats, "Chi", 0) == CResGFF::FIELD_INT ? pRes->ReadFieldINT(&cStats, "Chi", bSuccess, 10) : pRes->ReadFieldFLOAT(&cStats, "Chi", bSuccess, 10.0f);
        m_fHealth = pRes->GetFieldType(&cStats, "Health", 0) == CResGFF::FIELD_INT ? pRes->ReadFieldINT(&cStats, "Health", bSuccess, 10) : pRes->ReadFieldFLOAT(&cStats, "Health", bSuccess, 10.0f);
        int nFieldType = pRes->GetFieldType(&cStats, "Focus", 0);
        if (nFieldType == CResGFF::FIELD_FLOAT)
        {
            float fFocus = pRes->ReadFieldFLOAT(&cStats, "Focus", bSuccess, 0.0f);
            m_cFocus.SetStat(fFocus, TRUE);
        }
        else if (nFieldType == CResGFF::FIELD_STRUCT)
        {
            CResStruct cFocus;
            pRes->GetStructFromStruct(&cFocus, &cStats, "Focus");
            m_cFocus.Load(pRes, &cFocus);
        }
        m_fDrunk = 0.0f;
        m_nCharm = pRes->ReadFieldINT(&cStats, "Charm", bSuccess, 0);
        m_nIntimidate = pRes->ReadFieldINT(&cStats, "Intimidate", bSuccess, 0);
        m_nIntuition = pRes->ReadFieldINT(&cStats, "Intuition", bSuccess, 0);
        m_nMinimumHealth = pRes->ReadFieldINT(&cStats, "MinimumHealth", bSuccess, 0);
        m_nAppearance = pRes->ReadFieldINT(&cStats, "Appearance", bSuccess, -1);
        m_nHeadType = pRes->ReadFieldINT(&cStats, "HeadType", bSuccess, -1);
        LoadStyles(pRes, &cStats);
    }

    int nAnimation = pRes->ReadFieldDWORD(pStruct, "AnimCurrent", bSuccess, (unsigned int)-1);
    if (nAnimation >= 0)
    {
        m_cAnimationController.m_nCurrentAnimation = nAnimation;
        CAnimationSystem* pAnimationSystem = g_pAppBase->m_pAnimationSystem;
        CAnimation cAnimation(nAnimation, m_oidSelf, ANIMATION_MODE_CONVERSATION);
        cAnimation.m_nFlags |= ANIMATION_FLAG_NO_CLEANUP;
        pAnimationSystem->StoreAnimation(cAnimation);
    }
    LoadModelAnimState(pRes, pStruct);
    if (!AsCPlayerCreature() || g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        m_cRandomRewards.m_nXP = pRes->ReadFieldINT(&cStats, "RRewardXP", bSuccess, 0);
        m_cRandomRewards.m_nSilver = pRes->ReadFieldINT(&cStats, "RRewardSilver", bSuccess, 0);
        m_cRandomRewards.m_nTreasure = pRes->ReadFieldINT(&cStats, "RRewardTreasure", bSuccess, 0);
        m_cRandomRewards.m_nPowerUpChance = pRes->ReadFieldINT(&cStats, "RRewardPUpChance", bSuccess, 0);
        m_cRandomRewards.m_sPowerUpClass = pRes->ReadFieldCExoString(&cStats, "RRewardPUpClass", bSuccess, "");
        m_cRandomRewards.m_nWeight = pRes->ReadFieldINT(&cStats, "RRewardWeight", bSuccess, 1);
        m_cRandomRewards.m_nRefresh = pRes->ReadFieldINT(&cStats, "RRewardRefresh", bSuccess, 1);
        m_cRandomRewards.m_nVictoryAnimation = pRes->ReadFieldINT(&cStats, "RRewardVictoryAnimation", bSuccess, -2);
        m_cRandomRewards.m_nVictoryMusic = pRes->ReadFieldINT(&cStats, "RRewardVictoryMusic", bSuccess, -2);
        m_cRandomRewards.m_bWeightOverride = pRes->ReadFieldINT(&cStats, "RRewardWOver", bSuccess, 0);
        m_cRandomRewards.m_bActive = pRes->ReadFieldINT(&cStats, "RRewardActive", bSuccess, 0);
        m_bHealthOverride = pRes->ReadFieldDWORD(pStruct, "BHealthOver", bSuccess, 0);
        m_nHealthOverride = pRes->ReadFieldDWORD(pStruct, "NHealthOver", bSuccess, 0);
        m_bChiOverride = pRes->ReadFieldDWORD(pStruct, "BChiOver", bSuccess, 0);
        m_nChiOverride = pRes->ReadFieldDWORD(pStruct, "NChiOver", bSuccess, 0);
        m_bFocusOverride = pRes->ReadFieldDWORD(pStruct, "BFocusOver", bSuccess, 0);
        m_nFocusOverride = pRes->ReadFieldDWORD(pStruct, "NFocusOver", bSuccess, 0);
        m_bDrunkOverride = pRes->ReadFieldDWORD(pStruct, "BDrunkOver", bSuccess, 0);
        m_nDrunkOverride = pRes->ReadFieldDWORD(pStruct, "NDrunkOver", bSuccess, 0);
    }
    return TRUE;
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

// PC 0x004BFEB0
void CCreature::EquipWeapons(BOOL bForce)
{
    if (AsCPlayerCreature() && g_EndingCombat)
    {
        return;
    }
    if (GetStatus(STATUS_TEMPORARY_STYLE_EXPIRED))
    {
        SetStatus(STATUS_TEMPORARY_STYLE_EXPIRED, FALSE, -1, 2.0f);
        return;
    }
    if (m_nCurrentStyleIndex == -1 || !m_lStyles[m_nCurrentStyleIndex]->IsValid())
    {
        return;
    }
    if ((GetTriggerList()->GetCombatAreaCount(TRUE) <= 0 || !m_nCombatState) && !bForce)
    {
        return;
    }

    m_lStyles[m_nCurrentStyleIndex]->LoadWeapon();
    //
    for (int nHook = 0; nHook < m_lStyles[m_nCurrentStyleIndex]->m_cWeapon.m_nCount; nHook++)
    {
        EXOASSERTMSG(m_lStyles[m_nCurrentStyleIndex]->m_pWeapons, "A creature's style has weapons but the animbases are NULL. See Ernesto.");
        CAnimBase* pWeapon = &m_lStyles[m_nCurrentStyleIndex]->m_pWeapons[nHook];
        CAurScene* pScene = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene();
        pWeapon->AttachToScene(pScene);
        if (pWeapon->GetModel(ANIMBASE_MODEL_BODY) && GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) && m_lWeaponHooks.m_nCount)
        {
            CAnimBase* pAnimBase = GetAnimBase();
            Gob* pModel = pWeapon->GetModel(ANIMBASE_MODEL_BODY);
            pModel->AttachToPart(pAnimBase->GetModel(ANIMBASE_MODEL_BODY), m_lWeaponHooks[nHook], 0, 3);
        }
    }

    // The hooks left over take the weapon of the other hand
    int nWeapon = 0;
    while (nHook < m_lWeaponHooks.m_nCount && nWeapon < m_lStyles[m_nCurrentStyleIndex]->m_cSecondaryWeapon.m_nCount)
    {
        CAnimBase* pWeapon = &m_lStyles[m_nCurrentStyleIndex]->m_pSecondaryWeapons[nWeapon];
        CAurScene* pScene = g_pAppBase->GetCampaign()->GetActiveArea()->GetScene();
        pWeapon->AttachToScene(pScene);
        if (pWeapon->GetModel(ANIMBASE_MODEL_BODY) && GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            CAnimBase* pAnimBase = GetAnimBase();
            Gob* pModel = pWeapon->GetModel(ANIMBASE_MODEL_BODY);
            pModel->AttachToPart(pAnimBase->GetModel(ANIMBASE_MODEL_BODY), m_lWeaponHooks[nHook], 0, 3);
        }
        nWeapon++, nHook++;
    }

    if (m_pCdFighter)
    {
        m_pCdFighter->AttachWeapons(m_lStyles[m_nCurrentStyleIndex]->GetWeaponTrees(), m_lStyles[m_nCurrentStyleIndex]->GetWeaponCount(), m_lStyles[m_nCurrentStyleIndex]->GetSecondaryWeaponTrees(), m_lStyles[m_nCurrentStyleIndex]->GetSecondaryWeaponCount());
        m_lStyles[m_nCurrentStyleIndex]->AddRef();
        m_pCdFighter->m_pnWeaponReferences = m_lStyles[m_nCurrentStyleIndex]->m_pnRefCount;
        m_pCdFighter->m_pWeaponTrees = m_lStyles[m_nCurrentStyleIndex]->GetWeaponTrees();
        m_pCdFighter->m_pWeaponModels = m_lStyles[m_nCurrentStyleIndex]->GetWeapons();
    }
}

//
// PC 0x004BA3D0
void CCreature::UnEquipWeapons()
{
    if (m_nCurrentStyleIndex != -1 && m_lStyles[m_nCurrentStyleIndex]->IsValid())
    {
        for (int nWeapon = 0; nWeapon < m_lStyles[m_nCurrentStyleIndex]->m_cWeapon.m_nCount; nWeapon++)
        {
            if (m_lStyles[m_nCurrentStyleIndex]->m_pWeapons)
            {
                CAnimBase* pWeapon = &m_lStyles[m_nCurrentStyleIndex]->m_pWeapons[nWeapon];
                pWeapon->AttachToScene(NULL);
                pWeapon->GetModel(ANIMBASE_MODEL_BODY)->AttachToObject(NULL, NULL, 0, 3);
            }
        }
        for (int nSecondary = 0; nSecondary < m_lStyles[m_nCurrentStyleIndex]->m_cSecondaryWeapon.m_nCount; nSecondary++)
        {
            if (m_lStyles[m_nCurrentStyleIndex]->m_pSecondaryWeapons)
            {
                CAnimBase* pWeapon = &m_lStyles[m_nCurrentStyleIndex]->m_pSecondaryWeapons[nSecondary];
                pWeapon->AttachToScene(NULL);
                pWeapon->GetModel(ANIMBASE_MODEL_BODY)->AttachToObject(NULL, NULL, 0, 3);
            }
        }
        if (m_bAlwaysPacking == 0)
        {
            m_lStyles[m_nCurrentStyleIndex]->FreeWeapon();
            if (m_pCdFighter)
            {
                m_pCdFighter->AttachWeapons(NULL, 0, NULL, 0);
            }
        }
    }
}

// PC 0x004BA670
void CCreature::ToggleWeaponStreak(BOOL bEnabled)
{
    if (m_nCurrentStyleIndex != -1 && m_lStyles[m_nCurrentStyleIndex]->IsValid())
    {
        for (int nWeapon = 0; nWeapon < m_lStyles[m_nCurrentStyleIndex]->m_cWeapon.m_nCount; nWeapon++)
        {
            if (m_lStyles[m_nCurrentStyleIndex]->m_pWeapons)
            {
                CAnimBase* pWeapon = &m_lStyles[m_nCurrentStyleIndex]->m_pWeapons[nWeapon];
                if (pWeapon->GetModel(ANIMBASE_MODEL_BODY) && GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
                {
                    if (bEnabled)
                    {
                        pWeapon->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("open", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f, -1.0f, NULL);
                    }
                    else
                    {
                        pWeapon->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("closed", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP | Gob::ANIMATION_FLAG_OUT_OF_PLACE, 0.0f, -1.0f, NULL);
                    }
                    AurSetWeaponStreakEnabled(pWeapon->GetModel(ANIMBASE_MODEL_BODY), bEnabled != FALSE);
                }
            }
        }
        for (int nSecondary = 0; nSecondary < m_lStyles[m_nCurrentStyleIndex]->m_cSecondaryWeapon.m_nCount; nSecondary++)
        {
            if (m_lStyles[m_nCurrentStyleIndex]->m_pSecondaryWeapons)
            {
                CAnimBase* pWeapon = &m_lStyles[m_nCurrentStyleIndex]->m_pSecondaryWeapons[nSecondary];
                if (pWeapon->GetModel(ANIMBASE_MODEL_BODY) && GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
                {
                    AurSetWeaponStreakEnabled(pWeapon->GetModel(ANIMBASE_MODEL_BODY), bEnabled != FALSE);
                }
            }
        }
    }
}

// PC 0x004C0340
BOOL CCreature::LoadStyles(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess = TRUE;
    BOOL bFound = TRUE;
    CResList cStyles;
    CResStruct cStyle;
    int nCurrentStyle = pRes->ReadFieldDWORD(pStruct, "CurrentStyleId", bSuccess, (unsigned int)-1);
    if (bSuccess)
    {
        if (pRes->GetList(&cStyles, pStruct, "Styles"))
        {
            unsigned int nCount = pRes->GetListCount(&cStyles);
            if (nCount > 0)
            {
                m_lStyles.SetSize(nCount);
            }
            for (unsigned int i = 0; i < nCount; i++)
            {
                if (pRes->GetListElement(&cStyle, &cStyles, i))
                {
                    m_lStyles[i] = new CStyleDescriptor;
                    m_lStyles[i]->Load(pRes, &cStyle);
                    if (m_lStyles[i]->m_nStyle == nCurrentStyle)
                    {
                        m_nCurrentStyleIndex = i;
                    }
                }
                else
                {
                    bSuccess = FALSE;
                }
            }
            if (nCount > 0 && nCurrentStyle == -1)
            {
                m_nCurrentStyleIndex = 0;
            }
        }
        else
        {
            bSuccess = FALSE;
        }
    }

    m_nPreviousStyle = pRes->ReadFieldDWORD(pStruct, "PreviousStyleId", bFound, nCurrentStyle);
    if (m_nPreviousStyle >= 0)
    {
        int nStyleCost = 0;
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(m_nPreviousStyle, "StyleCost", &nStyleCost);
        if (nStyleCost > 0 && m_lStyles.num > 0)
        {
            m_nPreviousStyle = m_lStyles[0]->m_nStyle;
        }
    }
    return bSuccess;
}

// PC 0x004BA960
void CCreature::ModifyStyleResistanceBasedOnApperance()
{
    for (int i = 0; i < m_lStyles.num; i++)
    {
        CStyleDescriptor* pStyle = m_lStyles[i];
        if (pStyle)
        {
            pStyle->ModifyResistanceBasedOnAppearance(GetAppearanceType());
        }
    }
}

// PC 0x004CB340
BOOL CCreature::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if ((GetIsStunnedOrKnockedDown()) && m_bFadeBody)
    {
        Deactivate(FALSE);
    }
    ClearBit(GAMEOBJECT_BIT_ANIMATION_LOCKED);
    if (!CGameObject::Save(pRes, pStruct))
    {
        return FALSE;
    }

    CResStruct cMovement;
    CResStruct cStats;
    CResStruct cOther;
    CResStruct cCombatProb;

    pRes->WriteFieldINT(pStruct, m_bEnableOrientationChange, "EnOrientChange", TRUE);
    pRes->WriteFieldINT(pStruct, m_bMaterialOverride, "MatOver", 0);
    pRes->WriteFieldINT(pStruct, m_bUseDefaultDeath, "UseDefaultDeath", TRUE);
    pRes->WriteFieldBYTE(pStruct, m_bPlotGiver, "PlotGiver", 0);
    pRes->WriteFieldBYTE(pStruct, m_bTravelGiver, "TravelGiver", 0);
    pRes->WriteFieldINT(pStruct, m_nPauseType, "PauseType", 1);
    pRes->WriteFieldINT(pStruct, m_nOverrideBody, "OverrideBody", 0);
    pRes->WriteFieldINT(pStruct, m_nOverrideHead, "OverrideHead", 0);

    if (!pRes->AddStructToStruct(&cMovement, pStruct, "Movement", 0))
    {
        return FALSE;
    }
    pRes->WriteFieldFLOAT(&cMovement, m_fAnimationSpeed, "Speed", 0.0f);
    pRes->WriteFieldFLOAT(&cMovement, m_fAnimationStrafe, "Strafe", 0.0f);

    if (!pRes->AddStructToStruct(&cStats, pStruct, "Stats", 0))
    {
        return FALSE;
    }
    pRes->WriteFieldFLOAT(&cStats, m_fChi, "Chi", 10.0f);
    pRes->WriteFieldFLOAT(&cStats, m_fHealth, "Health", 10.0f);
    pRes->WriteFieldINT(&cStats, m_nCharm, "Charm", 0);
    pRes->WriteFieldINT(&cStats, m_nIntimidate, "Intimidate", 0);
    pRes->WriteFieldINT(&cStats, m_nIntuition, "Intuition", 0);
    pRes->WriteFieldINT(&cStats, m_nMinimumHealth, "MinimumHealth", 0);
    pRes->WriteFieldINT(&cStats, m_nAlignment, "Alignment", 127);
    CResStruct cFocus;
    pRes->AddStructToStruct(&cFocus, &cStats, "Focus", 0);
    m_cFocus.Save(pRes, &cFocus);
    if (m_nAppearance >= 0)
    {
        pRes->WriteFieldINT(&cStats, m_nAppearance, "Appearance", -1);
    }
    if (m_nHeadType >= 0)
    {
        pRes->WriteFieldINT(&cStats, m_nHeadType, "HeadType", -1);
    }
    SaveStyles(pRes, &cStats);

    if (!pRes->AddStructToStruct(&cOther, pStruct, "Other", 0))
    {
        return FALSE;
    }
    pRes->WriteFieldBYTE(&cOther, m_bUseDefaultStyleAI, "UseDefaultStyleAI", 0);
    pRes->WriteFieldWORD(&cOther, m_nCombatTemplate, "CombatTemplate", 0);
    pRes->WriteFieldWORD(&cOther, m_nAggressiveness, "Aggressiveness", 0);
    pRes->WriteFieldWORD(&cOther, m_nCombatTeam, "CombatTeam", 0);
    pRes->WriteFieldWORD(&cOther, m_nRecoveryTime, "RecoveryTime", 0);
    pRes->WriteFieldWORD(&cOther, m_nFavoredMove, "FavoredMove", 0);
    pRes->WriteFieldBYTE(&cOther, m_bObtainPowerUp, "ObtainPowerUp", 0);
    pRes->WriteFieldINT(&cOther, m_nNeutralBehavior, "NeutralBehavior", 0);
    pRes->WriteFieldFLOAT(&cOther, m_fDestAlpha, "DestAlpha", 1.0f);
    pRes->WriteFieldBYTE(&cOther, m_bDisableCombatAIFromScripting, "DisableCombatAI", 0);
    if (m_fIlluminationDuration > 0.0f)
    {
        pRes->WriteFieldFLOAT(&cOther, m_fIlluminationDuration, "IlluminationDuration", 0.0f);
        pRes->WriteFieldFLOAT(&cOther, m_vIlluminationColor.m_fX, "IlluminationR", 0.0f);
        pRes->WriteFieldFLOAT(&cOther, m_vIlluminationColor.m_fY, "IlluminationG", 0.0f);
        pRes->WriteFieldFLOAT(&cOther, m_vIlluminationColor.m_fZ, "IlluminationB", 0.0f);
    }
    pRes->WriteFieldINT(&cOther, GetCombatAI()->m_nAttackPattern, "AttackPattern", 0);
    if (m_fSizeScale != 1.0f)
    {
        int nSize;
        if (m_fSizeScale == CREATURE_SCALE_LARGE)
        {
            nSize = CREATURE_SIZE_LARGE;
        }
        else if (m_fSizeScale == CREATURE_SCALE_SMALL)
        {
            nSize = CREATURE_SIZE_SMALL;
        }
        else
        {
            nSize = CREATURE_SIZE_CUSTOM;
        }
        pRes->WriteFieldBYTE(&cOther, nSize, "Size");
    }

    if (!pRes->AddStructToStruct(&cCombatProb, &cOther, "CombatProb", 0))
    {
        return FALSE;
    }
    pRes->WriteFieldFLOAT(&cCombatProb, m_pCombatProbabilities[COMBAT_PROBABILITY_ATTACK], "Attack", 0.4f);
    pRes->WriteFieldFLOAT(&cCombatProb, m_pCombatProbabilities[COMBAT_PROBABILITY_BLOCK], "Block", 0.15f);
    pRes->WriteFieldFLOAT(&cCombatProb, m_pCombatProbabilities[COMBAT_PROBABILITY_HEAL], "Heal", 0.15f);
    pRes->WriteFieldFLOAT(&cCombatProb, m_pCombatProbabilities[COMBAT_PROBABILITY_MOVE], "Move", 0.2f);
    pRes->WriteFieldFLOAT(&cCombatProb, m_pCombatProbabilities[COMBAT_PROBABILITY_SWITCH], "SwitchStyle", 0.05f);
    pRes->WriteFieldFLOAT(&cCombatProb, m_pCombatProbabilities[COMBAT_PROBABILITY_IDLE], "Idle", 0.05f);

    pRes->WriteFieldDWORD(pStruct, m_cAnimationController.GetCurrentAnimation(), "AnimCurrent", (unsigned int)-1);
    if (m_pAnimBase)
    {
        m_pAnimBase->SaveModelAnimState(pRes, pStruct);
    }

    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nXP, "RRewardXP", 0);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nSilver, "RRewardSilver", 0);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nTreasure, "RRewardTreasure", 0);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nPowerUpChance, "RRewardPUpChance", 0);
    pRes->WriteFieldCExoString(pStruct, m_cRandomRewards.m_sPowerUpClass, "RRewardPUpClass", "");
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nWeight, "RRewardWeight", 1);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nRefresh, "RRewardRefresh", 1);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_bWeightOverride, "RRewardWOver", 0);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_bActive, "RRewardActive", 0);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nVictoryAnimation, "RRewardVictoryAnimation", -2);
    pRes->WriteFieldINT(pStruct, m_cRandomRewards.m_nVictoryMusic, "RRewardVictoryMusic", -2);

    pRes->WriteFieldDWORD(pStruct, m_bHealthOverride, "BHealthOver", 0);
    pRes->WriteFieldDWORD(pStruct, m_nHealthOverride, "NHealthOver", 0);
    pRes->WriteFieldDWORD(pStruct, m_bChiOverride, "BChiOver", 0);
    pRes->WriteFieldDWORD(pStruct, m_nChiOverride, "NChiOver", 0);
    pRes->WriteFieldDWORD(pStruct, m_bFocusOverride, "BFocusOver", 0);
    pRes->WriteFieldDWORD(pStruct, m_nFocusOverride, "NFocusOver", 0);
    pRes->WriteFieldDWORD(pStruct, m_bDrunkOverride, "BDrunkOver", 0);
    pRes->WriteFieldDWORD(pStruct, m_nDrunkOverride, "NDrunkOver", 0);
    return TRUE;
}

// PC 0x004C8750
BOOL CCreature::SaveStyles(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cStyles;
    CResStruct cStyle;
    CleanTemporaryStyle(FALSE);

    pRes->WriteFieldDWORD(pStruct, m_nPreviousStyle, "PreviousStyleId");
    BOOL bResult;
    if (m_nCurrentStyleIndex != -1)
    {
        bResult = pRes->WriteFieldDWORD(pStruct, m_lStyles[m_nCurrentStyleIndex]->m_nStyle, "CurrentStyleId");
    }
    else
    {
        bResult = pRes->WriteFieldDWORD(pStruct, STYLE_FLAG_INVALID, "CurrentStyleId");
    }
    if (!bResult || !pRes->AddList(&cStyles, pStruct, "Styles"))
    {
        return FALSE;
    }
    for (int i = 0; i < m_lStyles.num; i++)
    {
        if (m_lStyles[i]->IsValid())
        {
            if (pRes->AddListElement(&cStyle, &cStyles, 0))
            {
                m_lStyles[i]->Save(pRes, &cStyle);
            }
            else
            {
                bResult = FALSE;
            }
        }
    }
    return bResult;
}

// PC 0x004B6890
void CCreature::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_CRE);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResCreature();
        strncpy(((CResCreature*)m_pStaticCResObject)->m_szFileType, "CRE ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_CRE, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004BA9F0
void CCreature::LoadModelAnimState(CResGFF* pRes, CResStruct* pStruct)
{
    CExoString sAnimation;
    CResStruct cAnimState;
    CResStruct cAnim;
    CResList cList;
    CResList cHeadList;
    BOOL bSuccess;
    int i;

    DeleteReplayModelAnimState();
    if (!pRes->GetStructFromStruct(&cAnimState, pStruct, "AnimState"))
    {
        return;
    }
    m_pReplayModelAnimState = new CReplayAnimState;
    if (pRes->GetList(&cList, &cAnimState, "Base"))
    {
        m_pReplayModelAnimState->m_cBase.m_vPosition = pRes->ReadFieldVector(&cAnimState, "BasePos", bSuccess, Vector(0.0f, 0.0f, 0.0f));
        m_pReplayModelAnimState->m_cBase.m_qOrientation = pRes->ReadFieldQuaternion(&cAnimState, "BaseOrient", bSuccess, Quaternion());
        m_pReplayModelAnimState->m_cBase.m_nNumAnims = pRes->GetListCount(&cList);
        m_pReplayModelAnimState->m_cBase.m_pAnims = new CReplayAnim[m_pReplayModelAnimState->m_cBase.m_nNumAnims];
        for (i = 0; i < m_pReplayModelAnimState->m_cBase.m_nNumAnims; i++)
        {
            if (pRes->GetListElement(&cAnim, &cList, i))
            {
                m_pReplayModelAnimState->m_cBase.m_pAnims[i].m_cName = pRes->ReadFieldCResRef(&cAnim, "Name", bSuccess, "");
                m_pReplayModelAnimState->m_cBase.m_pAnims[i].m_fTime = pRes->ReadFieldFLOAT(&cAnim, "Time", bSuccess, 0.0f);
                m_pReplayModelAnimState->m_cBase.m_pAnims[i].m_fSpeed = pRes->ReadFieldFLOAT(&cAnim, "Speed", bSuccess, 0.0f);
                m_pReplayModelAnimState->m_cBase.m_pAnims[i].m_nFlags = pRes->ReadFieldINT(&cAnim, "Flags", bSuccess, 0);
            }
        }
    }
    if (pRes->GetList(&cList, &cAnimState, "Head"))
    {
        m_pReplayModelAnimState->m_cHead.m_vPosition = pRes->ReadFieldVector(&cAnimState, "HeadPos", bSuccess, Vector(0.0f, 0.0f, 0.0f));
        m_pReplayModelAnimState->m_cHead.m_qOrientation = pRes->ReadFieldQuaternion(&cAnimState, "HeadOrient", bSuccess, Quaternion());
        m_pReplayModelAnimState->m_cHead.m_nNumAnims = pRes->GetListCount(&cList);
        m_pReplayModelAnimState->m_cHead.m_pAnims = new CReplayAnim[m_pReplayModelAnimState->m_cHead.m_nNumAnims];
        for (i = 0; i < m_pReplayModelAnimState->m_cHead.m_nNumAnims; i++)
        {
            if (pRes->GetListElement(&cAnim, &cList, i))
            {
                m_pReplayModelAnimState->m_cHead.m_pAnims[i].m_cName = pRes->ReadFieldCResRef(&cAnim, "Name", bSuccess, "");
                m_pReplayModelAnimState->m_cHead.m_pAnims[i].m_fTime = pRes->ReadFieldFLOAT(&cAnim, "Time", bSuccess, 0.0f);
                m_pReplayModelAnimState->m_cHead.m_pAnims[i].m_fSpeed = pRes->ReadFieldFLOAT(&cAnim, "Speed", bSuccess, 0.0f);
                m_pReplayModelAnimState->m_cHead.m_pAnims[i].m_nFlags = pRes->ReadFieldINT(&cAnim, "Flags", bSuccess, 0);
            }
        }
    }
    if (pRes->GetList(&cList, &cAnimState, "Weapon"))
    {
        m_pReplayModelAnimState->m_cWeapon.m_vPosition = pRes->ReadFieldVector(&cAnimState, "WeaponPos", bSuccess, Vector(0.0f, 0.0f, 0.0f));
        m_pReplayModelAnimState->m_cWeapon.m_qOrientation = pRes->ReadFieldQuaternion(&cAnimState, "WeaponOrient", bSuccess, Quaternion());
        m_pReplayModelAnimState->m_cWeapon.m_nNumAnims = pRes->GetListCount(&cList);
        m_pReplayModelAnimState->m_cWeapon.m_pAnims = new CReplayAnim[m_pReplayModelAnimState->m_cWeapon.m_nNumAnims];
        for (i = 0; i < m_pReplayModelAnimState->m_cWeapon.m_nNumAnims; i++)
        {
            if (pRes->GetListElement(&cAnim, &cList, i))
            {
                m_pReplayModelAnimState->m_cWeapon.m_pAnims[i].m_cName = pRes->ReadFieldCResRef(&cAnim, "Name", bSuccess, "");
                m_pReplayModelAnimState->m_cWeapon.m_pAnims[i].m_fTime = pRes->ReadFieldFLOAT(&cAnim, "Time", bSuccess, 0.0f);
                m_pReplayModelAnimState->m_cWeapon.m_pAnims[i].m_fSpeed = pRes->ReadFieldFLOAT(&cAnim, "Speed", bSuccess, 0.0f);
                m_pReplayModelAnimState->m_cWeapon.m_pAnims[i].m_nFlags = pRes->ReadFieldINT(&cAnim, "Flags", bSuccess, 0);
            }
        }
    }
}

// PC 0x004B6950
Vector CCreature::GetFootPosition(ECreatureFootstep eFootstep)
{
    int nPart;
    if (eFootstep == CREATURE_FOOTSTEP_LEFT)
    {
        nPart = CDTREE_PART_FOOT_LEFT;
    }
    else if (eFootstep == CREATURE_FOOTSTEP_RIGHT)
    {
        nPart = CDTREE_PART_FOOT_RIGHT;
    }
    else
    {
        nPart = 0;
    }

    if (nPart != 0 && m_pCdFighter && m_pCdFighter->m_ppParts)
    {
        Part* pPart = m_pCdFighter->m_ppParts[nPart];
        if (pPart)
        {
            PartCollisionCapsule* pCapsule = pPart->AsPartCollisionCapsule();
            if (pCapsule)
            {
                return *pCapsule->GetEnd2();
            }
        }
    }

    return m_cPositional.m_vPosition + m_cPositional.m_vOrientation * 0.5f;
}

// PC 0x004BB140
void CCreature::HandleLandingEvent()
{
    Vector vPosition = m_cPositional.m_vPosition;
    CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(vPosition, NULL, NULL);
    CExoString sMaterial;
    int nBodyFallType = 0;
    CExoString sCue;
    if (pRoom)
    {
        int nTriangle = pRoom->GetWalkMesh()->FindTriangle(vPosition, TRUE, FALSE, Vector(1.0f, 1.0f, 0.0f), NULL, REQUIREMENT_LIST_ANY);
        if (nTriangle != -1)
        {
            unsigned int nMaterial = (unsigned int)pRoom->GetWalkMesh()->GetTriangleMaterial(nTriangle) >> 4;
            if (g_pExoSound->m_cSoundLimiter.UnderLimit_WithCreatureCheck(SOUND_LIMITER_LANDING, this))
            {
                g_pRules->Get2DArrays()->GetSurfaceMaterialTable()->GetCExoStringEntry(nMaterial, "Name", &sMaterial);
                g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(m_pAppearance->GetAppearance(), "BodyFallType", &nBodyFallType);
                C2DA* pBodyFallSounds = g_pRules->Get2DArrays()->Get2DA(TWODA_BODYFALLSOUNDS);
                if (pBodyFallSounds->GetCExoStringEntry(nBodyFallType, sMaterial, &sCue))
                {
                    m_cSoundSource.PlayOneShotCue(sCue, (unsigned long)-1);
                    g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_LANDING);
                }
            }
            CExoString sFootstep;
            g_pRules->Get2DArrays()->GetSurfaceMaterialTable()->GetCExoStringEntry(nMaterial, "Footstep", &sFootstep);
            CResRef cFootstep(sFootstep);
            if (cFootstep.IsValid())
            {
                float fWaterHeight = pRoom->GetWalkMesh()->GetWaterPlaneHeight(nTriangle);
                if (fWaterHeight != -1.0f)
                {
                    vPosition.m_fZ = fWaterHeight + 0.01f;
                }
                CCrustEffect::CreateFireAndForget(cFootstep, vPosition, EFFECT_LOD_ALWAYS, LANDING_EFFECT_DURATION, Vector(0.0f, 0.0f, 0.0f));
            }
        }
    }
}

// The sound cues a creature keeps, by index in m_aSoundCues
char* g_pCreatureSounds[] = { "Heal" };

const float PERCENT_FACTOR = 0.01f;
extern const int infinitehealth = 0;
extern const int infinitechi = 0;
const float COMBAT_RUN_SPEED_FACTOR = 1.3f;
unsigned __int64 s_nFocusCreatureTime = 0;

#include "../script/script.h"
#define LOOKAT_OBJECT_RANGE             4.0f
#define LOOKAT_OBJECT_DISTANCE_SQUARED  16.0f
#define ANIMATION_MAKE_WAY              353
#define SOUND_LIMITER_FOOTSTEP          0
#define DUSTPUFF_RANGE_SQUARED          225.0f
#define DUSTPUFF_DURATION               1200
#define TWODA_FOOTSTEPSOUNDS            1

// PC 0x004BB480
void CCreature::HandleFootsteps(ECreatureFootstep eFootstep, CAurObject* pObject)
{
    if (pObject != m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
    {
        return;
    }

    int nFootstepType = 0;
    BOOL bRolling = FALSE;
    CExoString sSound;
    CExoString sMaterial;
    Vector vPosition = m_cPositional.m_vPosition;
    CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(vPosition, NULL, NULL);
    if (!pRoom)
    {
        return;
    }

    int nTriangle = pRoom->GetWalkMesh()->FindTriangle(vPosition, TRUE, FALSE, Vector(1.0f, 1.0f, 0.0f), NULL, (RequirementListCombinationType)0);
    unsigned int nMaterial = (unsigned int)pRoom->m_pWalkMesh->GetTriangleMaterial(nTriangle) >> 4;
    g_pRules->Get2DArrays()->GetSurfaceMaterialTable()->GetCExoStringEntry(nMaterial, "Name", &sMaterial);
    g_pAppBase->GetCampaign()->GetPlayerCreature();

    g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(m_pAppearance->GetAppearance(), "FootstepType", &nFootstepType);

    if (g_pExoSound->m_cSoundLimiter.UnderLimit_WithCreatureCheck(SOUND_LIMITER_FOOTSTEP, this))
    {
        C2DA* pFootsteps = g_pRules->Get2DArrays()->Get2DA(TWODA_FOOTSTEPSOUNDS);
        pFootsteps->GetINTEntry(nFootstepType, "Rolling", &bRolling);
        if (!bRolling && pFootsteps->GetCExoStringEntry(nFootstepType, sMaterial, &sSound))
        {
            m_cSoundSource.PlayOneShotCue(sSound, 0xFFFFFFFF);
            g_pExoSound->m_cSoundLimiter.Increment(SOUND_LIMITER_FOOTSTEP);
        }
    }

    if (!CEffectLodManager::AllowDustpuffs() || !CEffectLodManager::AllowDustpuffs())
    {
        return;
    }
    CResRef cEffect;
    Vector vCamera = g_pAppBase->GetCampaign()->GetCamera()->GetPosition() - vPosition;
    if (vCamera * vCamera > DUSTPUFF_RANGE_SQUARED)
    {
        return;
    }
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->m_nCombatState)
    {
        return;
    }
    cEffect = pRoom->m_pWalkMesh->GetTriangleFootstepVisualEffect(nTriangle);
    if (!cEffect.IsValid())
    {
        return;
    }
    vPosition = GetFootPosition(eFootstep);
    float fWater = pRoom->m_pWalkMesh->GetWaterPlaneHeight(nTriangle);
    if (fWater != -1.0f)
    {
        vPosition.m_fZ = fWater + 0.01f;
    }
    CCrustEffect::CreateFireAndForget(cEffect, vPosition, EFFECT_LOD_ALWAYS, DUSTPUFF_DURATION, m_cPositional.m_vOrientation);
}

//
//
//
//

// PC 0x004B6A00
void CCreature::Hilite()
{
    m_bHilited = TRUE;

    if (!GetCGameObject_VisualEffects()->HasVisualEffectApplied(VFX_SELECTED_AIOPPONENT))
    {
        GetCGameObject_VisualEffects()->Create(VFX_SELECTED_AIOPPONENT, FALSE, EFFECT_LOD_NEVER, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 1.0f));
    }
}

// PC 0x004B6AE0
void CCreature::Unhilite()
{
    m_bHilited = FALSE;
    GetCGameObject_VisualEffects()->Destroy(VFX_SELECTED_AIOPPONENT);
}

// PC 0x004C8980
void CCreature::AnimateGob()
{
    if (!m_pAnimBase || (m_aBitArray[0] & (1 << GAMEOBJECT_BIT_ANIMATION_LOCKED)))
    {
        return;
    }
    if (m_pAnimBase->GetPosition() != m_cPositional.m_vPosition)
    {
        Vector vPrevious = m_cPositional.m_vPosition;
        Vector vAllowed;
        CAnimation* pAnimation = g_pAppBase->m_pAnimationSystem->GetCurrentAnimation(this);
        Vector* pAllowed;
        if (pAnimation)
        {
            pAllowed = g_pRules->m_cAnimations.GetIgnoreWalkmesh(pAnimation->m_nAnimation, NULL) ? &vAllowed : NULL;
        }
        else
        {
            pAllowed = NULL;
        }
        if (!SetPrecalculatedPosition(m_pAnimBase->GetPosition(), pAllowed) || m_pAnimBase->GetPosition() != m_cPositional.m_vPosition)
        {
            if (AsCPlayerCreature())
            {
                Vector vPosition = m_cPositional.m_vPosition;
                Vector vSafe = m_cPositional.m_vPosition;
                CWalkHitInfo cHitInfo;
                cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_DRIVABLE;
                GetArea()->ComputeSafeLocation(vPosition, SAFE_LOCATION_RANGE, &m_cPathInfo, FALSE, &vSafe, &cHitInfo, FALSE, TRUE, FALSE);
                if (vSafe.m_fX != vPosition.m_fX || vSafe.m_fY != vPosition.m_fY)
                {
                    SetPosition(vSafe, TRUE);
                }
            }
            m_pAnimBase->SetPosition(m_cPositional.m_vPosition, TRUE);
        }
        if (GetArea() && GetArea()->ComputeHeight(m_cPositional.m_vPosition, TRUE, FALSE) == HEIGHT_INVALID)
        {
            SetPosition(vPrevious, TRUE);
            m_pAnimBase->SetPosition(vPrevious, TRUE);
        }
    }
    if (!AsCPlayerCreature() ||
        (AsCPlayerCreature() && AsCPlayerCreature()->m_nCombatState && AsCPlayerCreature()->m_pCamTransitionManager->m_nCameraType != BEHAVIOUR_TYPE_EXPLORE_CAMERA) ||
        (AsCPlayerCreature() && g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
    {
        const Vector& vOrientation = m_cPositional.m_vOrientation;
        Vector vDifference = m_pAnimBase->GetOrientation() - vOrientation;
        if (fabs(vDifference.m_fX) > 0.01 || fabs(vDifference.m_fY) > 0.01)
        {
            m_cPositional.SetOrientation(normalize(m_pAnimBase->GetOrientation()));
            if (!((cross(vOrientation, m_vDesiredOrientation).m_fZ > 0.0f && cross(m_vTargetOrientation, m_vDesiredOrientation).m_fZ < 0.0f) ||
                  (cross(vOrientation, m_vDesiredOrientation).m_fZ < 0.0f && cross(m_vTargetOrientation, m_vDesiredOrientation).m_fZ > 0.0f)))
            {
                m_vTargetOrientation = m_cPositional.m_vOrientation;
            }
        }
    }
}

// PC 0x004CD9C0
void CCreature::Update()
{
    CGameObject::DefaultUpdate();
    if (m_bFirstUpdate)
    {
        if (m_fHealth <= 0.0f || GetIsStunnedOrKnockedDown())
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DEATH_REACTION, 0);
            pEffect->SetCreator(m_oidSelf);
            ApplyEffect(pEffect, TRUE, FALSE);
        }
        m_bFirstUpdate = 0;
    }

    if (m_bIsHenchman)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (m_bSelectedHenchman == HENCHMAN_SELECTED)
        {
            if (m_nRoom >= 0)
            {
                Activate();
            }
        }
        else if (m_bSelectedHenchman == HENCHMAN_LEAVING)
        {
            if (m_nRoom < 0 && pPlayer->GetCurrentHenchmenObjectId() != m_oidSelf && !(g_pAppBase->GetCampaign()->m_nHexGridSize > 0) &&
                !(m_aBitArray[0] & (1 << GAMEOBJECT_BIT_ANIMATION_LOCKED)) && !GetIsStunnedOrKnockedDown())
            {
                m_bSelectedHenchman = HENCHMAN_GONE;
                Deactivate(FALSE);
            }
        }
    }

    if (!IsActive())
    {
        return;
    }
    if (m_fIlluminationDuration > 0.0f)
    {
        m_fIlluminationDuration -= g_pAppBase->GetFrameTime();
        if (m_fIlluminationDuration <= 0.0f)
        {
            m_fIlluminationDuration = 0.0f;
            IlluminationRestore();
        }
    }
    if (GetStatus(STATUS_NO_POSITION_CHECK))
    {
        m_pRingOutInfo->ControlRingOut();
    }
    UpdateFloatyIcons();
    if (m_nRoom < 0)
    {
        return;
    }

    if (m_nCombatState)
    {
        m_cTargetingSystem.VerifyTarget();
        CheckScriptedAnimation();
        DoCombatAI();
        if (m_nCombatRound > 0)
        {
            m_nCombatRound--;
        }
        CheckPowerUps();
        if (g_pAppBase->GetFocusCreature() == CObjectId::INVALID_ID)
        {
            s_nFocusCreatureTime = 0;
        }
        else if (g_pAppBase->GetFocusCreature() == m_oidSelf)
        {
            if (m_cFocus.m_fStatCur <= 0.0)
            {
                g_pAppBase->DeactivateFocusMode(TRUE, TRUE);
            }
            else
            {
                m_cFocus.LowerTimeRemaining(g_pAppBase->GetFrameTime(), TRUE);
            }
        }
    }

    if (!AsCPlayerCreature() || (AsCPlayerCreature() && AsCPlayerCreature()->m_pCamTransitionManager->GetCameraType() != BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA))
    {
        AnimateGob();
    }
    if (GetAnimBase() && IsActive() && AsCPlayerCreature())
    {
        Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
        Vector vMoved = m_cPositional.m_vPosition - m_vFarPosition;
        float fSpeed = fastmag(vMoved) / g_pAppBase->GetFrameTime();
        if (fSpeed > 0.0f)
        {
            pModel->SetWind(true, fSpeed * PLAYER_WIND_FACTOR, 0.0f, 0.0f);
        }
        else
        {
            pModel->SetWind(false, 0.0f, 0.0f, 0.0f);
        }
    }
    if (!GetCombatState())
    {
        Vector vToCamera = g_pAppBase->GetCampaign()->GetCamera()->GetPosition() - m_cPositional.m_vPosition;
        if (magnitudesqr(vToCamera) < LOOKAT_CAMERA_DISTANCE_SQUARED)
        {
            if (GetLockOnTarget() != (unsigned long)-1)
            {
                if (!LookAt(GetLockOnTarget(), 1000.0f, FALSE))
                {
                    SetLockOrientationToObject(GetLockOnTarget());
                }
            }
            else
            {
                LookAtNearestObject();
            }
        }
        else
        {
            EndLookAt();
        }
    }
    UpdateOrientation();

    if (GetStatus(STATUS_CHARGING) == TRUE)
    {
        m_nChiChargeFrames++;
        int nCharge = GetChiBase() / 100;
        int nFrames = 1;
        if (nCharge <= 0)
        {
            nCharge = 1;
            nFrames = 100 / GetChiBase();
        }
        if (m_nChiChargeFrames % nFrames == 0 && m_fChiCharge < m_fChi)
        {
            m_fChiCharge = min(m_fChiCharge + nCharge, m_fChi);
        }
    }
    m_nChiPulse -= GetChiCharge();
    if (m_nChiPulse <= 0)
    {
        m_nChiPulse += 100;
        if (!m_bChiModeEffect)
        {
            CCrustEffect::Create(GetChiModeCrustEffect(), m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
            m_bChiModeEffect = TRUE;
        }
    }

    if (m_nCombatState && GetStatus(STATUS_BLOCKING) && !GetStatus(STATUS_NO_SLAM_EFFECT))
    {
        ResolveBlockEffects();
    }
    if (m_nCombatState && GetStatus(STATUS_TRANSFORMED))
    {
    }
    if (m_nCombatState)
    {
        if (GetStatus(STATUS_CHI_MODE))
        {
            if (!m_bChiModeEffect)
            {
                CCrustEffect::Create(GetChiModeCrustEffect(), m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                m_bChiModeEffect = TRUE;
            }
            else if (GetChi() <= 0)
            {
                SetChiMode(m_nChiMode);
            }
        }
        else
        {
            if (!m_bChiModeEffect && GetChiCharge() > 0)
            {
                CCrustEffect::Create(GetChiModeCrustEffect(), m_oidSelf, EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                m_bChiModeEffect = TRUE;
            }
            if (GetChiCharge() <= 0 && m_bChiModeEffect)
            {
                CCrustEffect::Finish(m_oidSelf, GetChiModeCrustEffect(), FALSE);
                m_bChiModeEffect = FALSE;
            }
        }

        int nReadyVFX = g_pAppBase->GetCombat()->GetStyleGroup(GetCurrentStyle())->m_nReadyVFX;
        if (nReadyVFX > 0)
        {
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimation("ready", NULL, NULL))
            {
                if (!CCrustEffect::IsEffectActive(m_oidSelf, nReadyVFX, TRUE) && m_bStyleRIMLoaded)
                {
                    CCrustEffect::Create(nReadyVFX, m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                }
            }
            else
            {
                CCrustEffect::Finish(m_oidSelf, nReadyVFX, FALSE);
            }
        }
        int nMoveVFX = g_pAppBase->GetCombat()->GetStyleGroup(GetCurrentStyle())->m_nMoveVFX;
        if (nMoveVFX > 0)
        {
            if (!m_pCombatAnimation->IsAnimationPlaying())
            {
                if (!CCrustEffect::IsEffectActive(m_oidSelf, nMoveVFX, TRUE) && m_bStyleRIMLoaded)
                {
                    CCrustEffect::Create(nMoveVFX, m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                }
            }
            else
            {
                CCrustEffect::Finish(m_oidSelf, nMoveVFX, FALSE);
            }
        }
    }
    else if (m_bChiModeEffect)
    {
        CCrustEffect::Finish(m_oidSelf, GetChiModeCrustEffect(), FALSE);
        m_bChiModeEffect = FALSE;
    }

    m_fAnimModTimer += g_pAppBase->GetFrameTime();
    int nAnimation = m_cAnimationController.m_nCurrentAnimation;
    if (nAnimation != ANIMATION_RUN && nAnimation != ANIMATION_SUPERRUN && nAnimation != ANIMATION_EXPLORE_EVADE && nAnimation != ANIMATION_RUN_COMBAT)
    {
        if (m_fAnimModTime != 0.0f && m_fAnimModTimer > IDLE_BLEND_TIME)
        {
            m_fAnimModTime = 0.0f;
            if (AsCPlayerCreature() && m_nCombatState)
            {
                SetStatus(STATUS_FORWARD_RUN, FALSE, (unsigned int)-1, 2.0f);
                ReorientToCombatTarget(NULL, TRUE, FALSE);
            }
        }
    }
    else
    {
        m_fAnimModTimer = 0.0f;
        m_fAnimModTime += nAnimation == ANIMATION_SUPERRUN ? g_pAppBase->GetFrameTime() * 4.0f : g_pAppBase->GetFrameTime();
    }

    if (m_pCombatAnimation && IsActive())
    {
        m_pCombatAnimation->Update();
    }
    UpdateState();
    if (m_bUseAreaTransitions && m_nRoom >= 0 && !GetDead())
    {
        UpdateSubareasOnMoveTo(m_cPositional.m_vPosition, m_cPositional.m_vPosition, FALSE);
        GetTriggerList()->AddToCombatAreas(FALSE);
        m_bUseAreaTransitions = FALSE;
    }
    m_vFarPosition = m_cPositional.m_vPosition;
    if (m_nCombatState && GetStatus(STATUS_SLAM_RECOVERY))
    {
        StartStyleSwitch(m_bCombatRemoved, FALSE, TRUE);
    }
    m_cDurationStatusList.Update();
    if (m_nCombatState && GetStatus(STATUS_SCRIPTED_MOVE_HOLD))
    {
        ReorientToCombatTarget(NULL, TRUE, FALSE);
    }

    if (m_fDespawnTime > 0.0f)
    {
        m_fDespawnTime = m_fDespawnTime - g_pAppBase->GetFrameTime();
        if (m_fDespawnTime < 0.0f)
        {
            m_nDespawnAnimation = 0xFFFF;
            m_fDespawnTime = 0.0f;
            Deactivate(FALSE);
        }
    }

    if ((GetIsStunnedOrKnockedDown()) && m_bFadeBody &&
        m_oidSelf.m_nId != g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf.m_nId)
    {
        unsigned long nTime = (unsigned long)(g_pAppBase->GetWorldTimer()->GetSnapshotTime() / 1000);
        if (nTime > m_nFadeEndTime)
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
            }
            if (nTime > m_nFadeEndTime + CORPSE_DEACTIVATE_DELAY)
            {
                m_bFadeBody = 0;
                Deactivate(FALSE);
            }
        }
        else if (nTime > m_nFadeStartTime)
        {
            float fAlpha = (float)(m_nFadeEndTime - nTime) / (float)(m_nFadeEndTime - m_nFadeStartTime);
            if (fAlpha < 0.0f)
            {
                fAlpha = 0.0f;
            }
            else if (fAlpha > 1.0f)
            {
                fAlpha = 1.0f;
            }
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(fAlpha);
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(fAlpha);
            }
        }
    }

    if (m_nEmotionTime && m_nEmotionTime < g_pAppBase->GetWorldTimer()->GetSnapshotTime())
    {
        SetEmotion((ECreatureEmotions)m_eEmotion, m_bEmotionHeld, 0.0f);
        m_nEmotionTime = 0;
    }
    if (GetIsHenchman())
    {
        ControlCreatureAlpha();
    }
}

// PC 0x004C8D30
void CCreature::CheckScriptedAnimation()
{
    if (m_nCombatModeRound == 1)
    {
        m_nCombatModeRound = 0;
        m_pCombatAnimation->Reset(FALSE, FALSE);
    }
    else if (m_nCombatModeRound > 1)
    {
        int nAnimation = m_cScriptedAnimation.m_nAnimation;
        if (m_pCombatAnimation->GetCurrentAnimationIndex() != nAnimation)
        {
            m_pCombatAnimation->QueueCombatAnimation(m_cScriptedAnimation, FALSE);
        }
        ReorientToCombatTarget(NULL, TRUE, FALSE);
        m_nCombatModeRound--;
    }
}

// PC 0x004CE5C0
void CCreature::ModifyStatBase(int nStat, int nAmount, BOOL bForce)
{
    switch (nStat)
    {
    case CREATURE_STAT_HEALTH:
        SetHealthBase(GetHealthBase() + nAmount);
        break;
    case CREATURE_STAT_CHI:
        SetChiBase(GetChiBase() + nAmount);
        break;
    case CREATURE_STAT_FOCUS:
        m_cFocus.SetStatMax(m_cFocus.m_fStatMax + nAmount);
        break;
    case CREATURE_STAT_DRUNK:
        SetDrunkBase(GetDrunkBase() + nAmount);
        break;
    }
    if (bForce && nStat != CREATURE_STAT_FOCUS)
    {
        ModifyStat(nStat, (float)nAmount);
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))
    {
        ((CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))->UpdateStats();
    }
}

// PC 0x004B6B00
int CCreature::GetStatBase(int nStat)
{
    int nValue = 0;

    switch (nStat)
    {
        case STAT_HEALTH:
            nValue = GetHealthBase();
            break;
        case STAT_CHI:
            nValue = GetChiBase();
            break;
        case STAT_FOCUS:
            nValue = GetFocusBase();
            break;
        case STAT_DRUNK:
            nValue = GetDrunkBase();
            break;
    }

    return nValue;
}

// PC 0x004CBBE0
void CCreature::ModifyStat(int nStat, float fAmount)
{
    switch (nStat)
    {
    case STAT_HEALTH:
        if (fAmount < 0.0f)
        {
            if (GetStatus(STATUS_STAT_SHIELD))
            {
                int nShield = GetStatusFlag(STATUS_STAT_SHIELD) + (int)fAmount;
                if (nShield > 0)
                {
                    SetStatus(STATUS_STAT_SHIELD, FALSE, (unsigned long)-1, 2.0f);
                    SetStatus(STATUS_STAT_SHIELD, TRUE, nShield, 2.0f);
                    return;
                }
                fAmount = (float)nShield;
                CGameEffect* pEffect = GetCGameObject_Effects()->FindEffect(EFFECT_TYPE_STATSHIELD, 1);
                if (pEffect)
                {
                    GetCGameObject_Effects()->RemoveEffect(pEffect);
                }
            }
            else if (GetStatus(STATUS_NO_PAIN_SOUND))
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DEATH, DEATH_STONE_SHATTER);
                pEffect->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
                ApplyEffect(pEffect, FALSE, FALSE);
                return;
            }
            else if (GetStatus(STATUS_STAT_BATTERY))
            {
                CGameEffect* pEffect = GetCGameObject_Effects()->FindEffect(EFFECT_TYPE_STATBATTERY, -1);
                if (pEffect)
                {
                    GetCGameObject_Effects()->RemoveEffect(pEffect);
                }
                return;
            }
        }
        SetHealth(fAmount + m_fHealth, FALSE);
        break;
    case STAT_CHI:
        SetChi(fAmount + m_fChi, FALSE);
        break;
    case STAT_FOCUS:
        m_cFocus.SetStatCur(fAmount + m_cFocus.m_fStatCur);
        break;
    case STAT_DRUNK:
        SetDrunk(fAmount + m_fDrunk);
        break;
    }
}

// PC 0x004B6B50
int CCreature::GetStat(int nStat)
{
    int nValue = 0;
    switch (nStat)
    {
    case STAT_HEALTH:
        nValue = (int)m_fHealth;
        break;
    case STAT_CHI:
        nValue = (int)m_fChi;
        break;
    case STAT_FOCUS:
        nValue = (int)m_cFocus.m_fStatCur;
        break;
    case STAT_DRUNK:
        nValue = (int)m_fDrunk;
        break;
    }
    return nValue;
}

// Dead code: not in the PC executable
float CCreature::GetStat_Real(int nStat)
{
    float fValue = 0.0f;
    switch (nStat)
    {
    case STAT_HEALTH:
        fValue = m_fHealth;
        break;
    case STAT_CHI:
        fValue = m_fChi;
        break;
    case STAT_FOCUS:
        fValue = m_cFocus.GetStatCur();
        break;
    case STAT_DRUNK:
        fValue = m_fDrunk;
        break;
    }
    return fValue;
}

// PC 0x004C8DA0
void CCreature::SetHealth(float fHealth, BOOL bForce)
{
    if (!IsInvulnerable(FALSE) || bForce)
    {
        BOOL bInjured = IsBadlyInjured();
        if (fHealth < m_nMinimumHealth)
        {
            m_fHealth = m_nMinimumHealth;
        }
        else
        {
            m_fHealth = fHealth;
        }
        if (AsCPlayerCreature() && g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP) && m_fHealth < 1.0f)
        {
            m_fHealth = 1.0f;
        }
        if (AsCPlayerCreature() && g_bInHenchmanPolymorph && m_fHealth < 1.0f)
        {
            m_fHealth = 1.0f;
        }
        if (GetHealthBase() < m_fHealth)
        {
            m_fHealth = GetHealthBase();
        }
        CPlayerCreature* pPlayer = AsCPlayerCreature();
        if (!bInjured && IsBadlyInjured())
        {
            CCreature* pHenchman;
            if (pPlayer && (pHenchman = pPlayer->GetHenchmanObject(pPlayer->m_nCurrentHenchman)) != NULL && !pHenchman->GetIsStunnedOrKnockedDown() && pHenchman->IsActive() && rand() % 2)
            {
                pPlayer->PlaySoundSetOnHenchman(SOUNDSET_ENTRY_FOLLOWER_CONCERNED);
            }
            else
            {
                SoundSource_PlaySoundSet(SOUNDSET_ENTRY_LOWHP);
            }
        }
        if (pPlayer)
        {
            pPlayer->UpdateHeartbeatFeedback();
        }
    }
    if (m_fHealth < 1.0f && !GetIsStunnedOrKnockedDown())
    {
        int nStyle = m_nLastHitStyle;
        int nDeathEffect;
        int nDeathParameter = DEATH_REGULAR;
        if (nStyle != -1 && (nDeathEffect = g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.m_pStyleGroups[nStyle].m_nDeathEffect) > 0)
        {
            nDeathParameter = g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.m_pStyleGroups[nStyle].m_nDeathEffectParameter;
        }
        else
        {
            nDeathEffect = EFFECT_2DA_DEATH;
        }
        if (nDeathEffect == EFFECT_2DA_DECAPITATION && !GetStatus(STATUS_DEATH_EFFECT))
        {
            nDeathEffect = EFFECT_2DA_DEATH;
            nDeathParameter = DEATH_REGULAR;
            SetStatus(STATUS_DEATH_EFFECT, FALSE, (unsigned long)-1, 2.0f);
        }
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nDeathEffect, nDeathParameter);
        pEffect->m_nSubType |= CGameEffect::SUBTYPE_MAGICAL;
        pEffect->m_nSpellId = nStyle;
        pEffect->SetCreator(CObjectId(m_oidLastTarget.m_nId));
        pEffect->SetObjectID(1, CObjectId(m_oidLastTarget.m_nId));
        ApplyEffect(pEffect, FALSE, FALSE);
    }
}

// PC 0x004BB8D0
BOOL CCreature::IsInvulnerable(BOOL bCheckMinimumHealth)
{
    BOOL bInvulnerable = FALSE;

    if (GetTriggerList()->IsInCombatAreaCutsceneMode(TRUE) ||
        m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_INVULNERABLE) ||
        GetBit(GAMEOBJECT_BIT_PLOT) ||
        (bCheckMinimumHealth && m_nMinimumHealth >= GetHealth()))
    {
        bInvulnerable = TRUE;
    }
    else if (AsCPlayerCreature() || (GetIsSelectedHenchman() && GetHealth() > 0))
    {
        if (g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pCamTransitionManager && g_pAppBase->GetCampaign()->GetPlayerCreature()->m_pCamTransitionManager->m_bInvulnerable)
        {
            bInvulnerable = TRUE;
        }
        return bInvulnerable;
    }

    return bInvulnerable;
}

// PC 0x004BB980
void CCreature::SetChi(float fChi, BOOL bForce)
{
    if ((bForce || (bForce = IsStatChangeAllowed())) && !GetStatus(STATUS_CHI_LOCKED))
    {
        if (fChi < 0.0f)
        {
            m_fChi = 0.0f;
        }
        else if (GetChiBase() < fChi)
        {
            m_fChi = (float)GetChiBase();
        }
        else
        {
            m_fChi = fChi;
        }

        if (m_fChiCharge > m_fChi)
        {
            m_fChiCharge = m_fChi;
        }

        if (m_fChi == 0.0f)
        {
            CScriptEvent* pScriptEvent = new CScriptEvent();
            pScriptEvent->m_nType = SCRIPTEVENT_TYPE_COMBAT;
            pScriptEvent->SetInteger(0, SCRIPTEVENT_COMBAT_CHI_EMPTY);
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, GetId(), GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        }
    }
}

// PC 0x004BBB00
void CCreature::SetFocus(float fFocus)
{
    if (IsStatChangeAllowed())
    {
        m_cFocus.SetStat(fFocus, TRUE);
    }
}

// PC 0x004BBB30
void CCreature::SetDrunk(float fDrunk)
{
    if (IsStatChangeAllowed())
    {
        m_fDrunk = fDrunk;
        if (m_pStaticCResObject && m_fDrunk > GetDrunkBase())
        {
            m_fDrunk = (float)GetDrunkBase();
        }
    }
}

// PC 0x004B6C20
BOOL CCreature::IsStatChangeAllowed()
{
    return !GetTriggerList()->IsInCombatAreaCutsceneMode(TRUE);
}

// PC 0x004BBBB0
void CCreature::CheckPowerUps()
{
    BOOL bWaiting = FALSE;
    if (m_bObtainPowerUp || AsCPlayerCreature())
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        for (int i = 0; i < pArea->m_lGroundPiles.num; i++)
        {
            if (pArea->m_lGroundPiles[i]->m_bActive == TRUE)
            {
                BOOL bUseableByNPC = pArea->m_lGroundPiles[i]->m_bUseableByNPC;
                if (AsCPlayerCreature() || bUseableByNPC)
                {
                    if (magnitude(m_cPositional.m_vPosition - pArea->m_lGroundPiles[i]->m_cPositional.m_vPosition) < POWERUP_PICKUP_RANGE)
                    {
                        pArea->m_lGroundPiles[i]->PickUp(this);
                    }
                    else if (!AsCPlayerCreature() && bUseableByNPC == TRUE)
                    {
                        bWaiting = TRUE;
                        if (m_nPowerUpCount == 0 && !m_bPowerUpWanted)
                        {
                            m_nPowerUpCount = POWERUP_WAIT_FRAMES;
                        }
                        else if (m_nPowerUpCount > 0)
                        {
                            m_nPowerUpCount--;
                        }
                        if (m_nPowerUpCount == 0)
                        {
                            m_bPowerUpWanted = TRUE;
                        }
                    }
                }
            }
        }
    }
    if (!bWaiting)
    {
        m_bPowerUpWanted = FALSE;
    }
}

#define TWODA_HARMONICCOMBOS            57
#define EFFECT_2DA_HARMONIC_SETUP       110
#define STRREF_OUT_OF_CHI               113474

// PC 0x004CBDB0
void CCreature::UpdateState()
{
    if (GetStatus(STATUS_HEALING))
    {
        float fHealSpeed = GetCurrentStyleDescriptor()->m_fHealSpeed;
        float fRate = GetHealthBase() * (fHealSpeed * PERCENT_FACTOR);
        float fHeal = g_pAppBase->GetFrameTime() * fRate;
        float fChiHealCost = GetCurrentStyleDescriptor()->m_fChiHealCost;
        float fCost = fChiHealCost * fHeal;
        if (GetChi() > 0 && GetHealth() < GetHealthBase() && !GetIsStunnedOrKnockedDown() && GetHealth() >= 1.0f)
        {
            float fTotal = fHeal + m_fStateTimer;
            m_fStateTimer = fTotal;
            m_fStateTime += fCost;
            if (fTotal >= 1.0f && m_fStateTime >= 1.0f)
            {
                // Heal in whole points and keep the rest
                float fAmount = floor(fTotal);
                float fChiCost = floor(m_fStateTime);
                if (GetChi() < fChiCost)
                {
                    float fChi = (float)GetChi();
                    fAmount = floor((fChi * fAmount) / fChiCost);
                    fChiCost = fChi;
                }
                SetHealth(GetHealth() + fAmount, FALSE);
                SetChi(GetChi() - fChiCost, FALSE);
                UpdateHenchmanHealth(fAmount);
                m_fStateTimer -= fAmount;
                m_fStateTime -= fChiCost;
            }
            if (!m_bHealingEffect)
            {
                CCrustEffect::Create(CRUST_EFFECT_HEALING_DURATION, m_oidSelf, EFFECT_LOD_HIGH, 0xFFFF, TRUE, FALSE, TRUE);
                m_bHealingEffect = TRUE;
            }
        }
        else
        {
            SetStatus(STATUS_HEALING, FALSE, -1, 2.0f);
            UpdateHenchmanHealth(0.0f);
            if (GetChi() <= 0 && m_nCombatState)
            {
                CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_CHI, STRREF_OUT_OF_CHI);
                if (!CCrustEffect::IsEffectActive(m_oidSelf, CRUST_EFFECT_NO_CHI, TRUE))
                {
                    CCrustEffect::Create(CRUST_EFFECT_NO_CHI, m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                }
            }
        }
        if (!m_aSoundCues[0].m_bPlaying)
        {
            PlayLoopingSound(&m_aSoundCues[0], g_pCreatureSounds[0], 0xFFFFFFFF);
        }
    }
    else if (m_bHealingEffect)
    {
        CCrustEffect::Finish(m_oidSelf, CRUST_EFFECT_HEALING_DURATION, FALSE);
        m_bHealingEffect = FALSE;
    }
}

// PC 0x004C9040
void CCreature::UpdateHenchmanHealth(float fHealth)
{
    CPlayerCreature* pPlayer = AsCPlayerCreature();
    if (pPlayer)
    {
        CCreature* pHenchman = pPlayer->GetHenchmanObject(pPlayer->m_nCurrentHenchman);
        if (pHenchman && !pHenchman->GetStatus(STATUS_STUNNED) && !pHenchman->GetStatus(STATUS_KNOCKED_DOWN) && (float)(int)m_fHealth >= 1.0f)
        {
            if (fHealth > 0.0f && pHenchman->GetHealth() < (int)pHenchman->GetHealthBase())
            {
                pHenchman->SetStatus(STATUS_HEALING, FALSE, (unsigned int)-1, 2.0f);
                pHenchman->SetHealth(pHenchman->GetHealth() + fHealth, TRUE);
                if (!CCrustEffect::IsEffectActive(pHenchman->GetId(), CRUST_EFFECT_HEALING_DURATION, TRUE))
                {
                    CCrustEffect::Create(CRUST_EFFECT_HEALING_DURATION, pHenchman->GetId(), EFFECT_LOD_HIGH, 0xFFFF, TRUE, FALSE, TRUE);
                }
            }
            else if (CCrustEffect::IsEffectActive(pHenchman->GetId(), CRUST_EFFECT_HEALING_DURATION, TRUE))
            {
                CCrustEffect::Finish(pHenchman->GetId(), CRUST_EFFECT_HEALING_DURATION, FALSE);
            }
        }
    }
}

// PC 0x004B6C40
void CCreature::CombatAnimationCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;

    if (pCreature->GetCombatAnimation() &&
        strncmp(szEvent, "done", 4) == 0 &&
        strncmp(szEvent + 4, "dead", 4) != 0 &&
        strncmp(szEvent + strlen(szEvent) - 5, "ready", 5) != 0 &&
        strncmp(szEvent + strlen(szEvent) - 5, "pause", 5) != 0)
    {
        if (strncmp(szEvent + strlen(szEvent) - 4, "tran", 4) == 0)
        {
            pCreature->GetCombatAnimation()->NotifyAnimationDone(szEvent, TRUE);
        }
        else
        {
            pCreature->GetCombatAnimation()->NotifyAnimationDone(szEvent, FALSE);
        }
    }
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

// PC 0x004C05C0
void CCreature::SetAlignment(int nAlignment)
{
    if (nAlignment != m_nAlignment)
    {
        if (nAlignment > m_nAlignment)
        {
            if (AsCPlayerCreature())
            {
                SetStatus(STATUS_ALIGNMENT_RAISED, TRUE, (unsigned long)-1, 2.0f);
            }
        }
        else
        {
            if (AsCPlayerCreature())
            {
                SetStatus(STATUS_ALIGNMENT_LOWERED, TRUE, (unsigned long)-1, 2.0f);
            }
        }

        SetStatus(STATUS_ALIGNMENT_CHANGED, TRUE, (unsigned long)-1, 2.0f);

        if (nAlignment < 0)
        {
            nAlignment = 0;
        }
        else if (nAlignment > 255)
        {
            nAlignment = 255;
        }

        m_nAlignment = nAlignment;
    }
}

// PC 0x004CC1B0
void CCreature::DoDying(BOOL bScripted, int nDeathType, BOOL bUnused)
{
    if (AsCPlayerCreature())
    {
        AsCPlayerCreature()->OverrideAllCombatAreas();
        if (m_nCombatState)
        {
            AsCPlayerCreature()->PlaySoundSetOnHenchman(SOUNDSET_ENTRY_PLAYER_DYING);
        }
    }

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && pPlayer->GetCurrentHenchmenObjectId() == m_oidSelf)
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->CleanHenchmenCombatMode(m_oidSelf.m_nId, FALSE);
    }

    if (m_bChiModeEffect)
    {
        CCrustEffect::Finish(m_oidSelf, GetChiModeCrustEffect(), FALSE);
        m_bChiModeEffect = FALSE;
    }
    ClearAllEffects();
    m_cDurationStatusList.ClearAllStatuses(FALSE);
    if (bScripted)
    {
        SetStatus(STATUS_KNOCKED_DOWN, TRUE, STATUS_FLAG_SCRIPTED_DEATH, 2.0f);
    }
    else
    {
        SetStatus(STATUS_KNOCKED_DOWN, TRUE, (unsigned int)-1, 2.0f);
    }
    SetHealth(0.0f, FALSE);

    if (AsCPlayerCreature())
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl()->UpDown(0.0f);
        g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPlayerControl()->LeftRight(0.0f);
        g_pAppBase->GetCampaign()->StartCutscene(CObjectId::INVALID_OID, TRUE, FALSE, -1.0f, -1.0f, FALSE);
    }
    else
    {
        pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        CObjectId oidTarget = pPlayer->GetMainCombatTarget();
        if (m_oidSelf == oidTarget)
        {
            CFloatyManager().KillElementManaged(pPlayer->GetTargetFloaty(), CObjectId::INVALID_OID);
        }
    }

    if (GetAnimBase())
    {
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(true);
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(true);
        }
    }
    GetCGameObject_SoundSource()->PlaySoundSet(SOUNDSET_ENTRY_DYING);

    CScriptEvent* pEvent = new CScriptEvent();
    pEvent->m_nType = SCRIPTEVENT_TYPE_DESTROY;
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidLastTarget.m_nId, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);

    C2DA* pDeath2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_DEATH);
    int nDeactivate = 0;
    pDeath2DA->GetINTEntry(nDeathType, "Deactivate", &nDeactivate);
    int nStatTransfer = 0;
    pDeath2DA->GetINTEntry(nDeathType, "StatTransfer", &nStatTransfer);
    if (nStatTransfer > 0)
    {
        CGameEffect* pTransfer = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_STAT_TRANSFER, nStatTransfer);
        ApplyEffect(pTransfer, FALSE, FALSE);
    }

    if (GetCombatState())
    {
        CStatus* pStatus;
        if ((m_pKnockbackInfo->UseShortKnockback() && !(g_pAppBase->GetCampaign()->m_nHexGridSize > 0)) ||
            (m_pCombatAnimation->GetCurrentAnimationType() != COMBAT_ANIM_TYPE_KNOCKDOWN && m_pCombatAnimation->GetCurrentAnimationType() != COMBAT_ANIM_TYPE_GET_UP) ||
            ((pStatus = m_cStatusList.GetStatus(STATUS_DAMAGE_REACTION_LARGE)) != NULL && (pStatus->m_nFlag == 16 || pStatus->m_nFlag == 1)))
        {
            int nAnimation = 0;
            pDeath2DA->GetINTEntry(nDeathType, "Animation", &nAnimation);
            m_pCombatAnimation->PlayDeathAnimation(nAnimation);
        }
    }
    else if (!E3)
    {
        m_cAnimationController.SetAnimation(ANIMATION_DIE, 1.0f, FALSE, 0.0f, NULL);
        Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
        if (nDeactivate <= 0 && pModel)
        {
            m_pDeathCallBack = pModel->RegisterStringCallBack(AnimEventDoDeath, "*", this, 10.0f, true);
        }
        else
        {
            DoDeath();
        }
    }
    else
    {
        m_cAnimationController.SetAnimation(ANIMATION_DIE_E3, 1.0f, FALSE, 0.0f, NULL);
    }

    int nAreaVisualEffect = 0;
    pDeath2DA->GetINTEntry(nDeathType, "AreaVisualEffect", &nAreaVisualEffect);
    if (nAreaVisualEffect > 0)
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        if (pArea)
        {
            pArea->VisualEffect_CreateInArea(nAreaVisualEffect, TRUE, EFFECT_LOD_NEVER, m_cPositional.m_vPosition, 0, FALSE);
        }
    }

    if (nDeactivate > 0)
    {
        VisualEffect_DestroyAll();
        CCrustEffect::DestroyAllEffects(m_oidSelf);
    }
    else
    {
        CCrustEffect::FinishAllEffects(m_oidSelf);
    }

    int nCrustEffect = 0;
    pDeath2DA->GetINTEntry(nDeathType, "CrustEffect", &nCrustEffect);
    if (nCrustEffect > 0)
    {
        BOOL bPlayEndOnly = FALSE;
        pDeath2DA->GetINTEntry(nDeathType, "PlayEndOnly", &bPlayEndOnly);
        if (bPlayEndOnly)
        {
            CCrustEffect::Finish(m_oidSelf, nCrustEffect, FALSE);
        }
        else
        {
            CCrustEffect::Create(nCrustEffect, m_oidSelf, EFFECT_LOD_HIGH, CRUST_DURATION_ANIMATION, FALSE, FALSE, TRUE);
        }
    }

    BOOL bInvisible = FALSE;
    pDeath2DA->GetINTEntry(nDeathType, "Invisible", &bInvisible);
    if (bInvisible > 0 && GetAnimBase())
    {
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->TurnOffShadows();
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->TurnOffShadows();
        }
        SetStatus(STATUS_SILENT, TRUE, (unsigned int)-1, 2.0f);
    }

    if (m_bUseDefaultDeath)
    {
        pDeath2DA->GetINTEntry(nDeathType, "UseDefaultDeathType", &m_bUseDefaultDeath);
    }

    int nEffect = 0;
    pDeath2DA->GetINTEntry(nDeathType, "Effect", &nEffect);
    if (nEffect > 0)
    {
        int nEffectParam = 0;
        pDeath2DA->GetINTEntry(nDeathType, "EffectParam", &nEffectParam);
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, nEffectParam);
        pEffect->SetObjectID(1, g_pAppBase->GetCampaign()->GetPlayerCreature()->m_oidSelf);
        ApplyEffect(pEffect, FALSE, FALSE);
    }

    m_cRandomRewards.DoRewardPass(this, 1, 0);

    if (GetStatus(STATUS_HENCHMAN_SUPPORT))
    {
        if (GetIsSelectedHenchman())
        {
            CPlayerCreature* pSupported = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pSupported)
            {
                pSupported->GetCGameObject_Effects()->RemoveEffectByCreator(m_oidSelf.GetId());
                CCrustEffect::Finish(m_oidSelf, CRUST_HENCHMAN_SUPPORT, TRUE);
            }
        }
    }
}

//
//
//
// Dead code: not in the PC executable
void CCreature::ClearAllStatusesWithReason(unsigned short nReason)
{
}

// PC 0x004C91C0
void CCreature::DoDeath()
{
    SetStatus(STATUS_KNOCKED_DOWN, FALSE, (unsigned int)-1, 2.0f);
    SetStatus(STATUS_STUNNED, TRUE, (unsigned int)-1, 2.0f);
    if (IsActive())
    {
        BOOL bScripted = FALSE;
        if (GetStatus(STATUS_KNOCKED_DOWN, STATUS_FLAG_SCRIPTED_DEATH))
        {
            bScripted = TRUE;
        }
        UnEquipWeapons();
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_DEATH_REACTION, 0);
        pEffect->m_bScripted = bScripted;
        ApplyEffect(pEffect, FALSE, FALSE);
    }
}

// PC 0x004B6D20
void CCreature::RemoveDyingEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DYING, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004B6D40
void CCreature::RemoveDeathEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DEATH, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004CF250
void CCreature::CombatSpellAnimationCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    if (strcmp(szEvent, "Cast") == 0)
    {
        CCreature* pCreature = (CCreature*)pUserData;
        if (pCreature)
        {
            AurPostString("Cast Event Fired", 6, 5, 1.0f);
            int nStyle = pCreature->GetCurrentStyle();
            int nAnimation = pCreature->GetCurrentAnimation();
            if (nAnimation != -1)
            {
                int nSpellId = g_pAppBase->GetCombat()->GetMoveSpellId(nAnimation, nStyle);
                if (nSpellId > 0)
                {
                    pCreature->CastSpell(nSpellId, pCreature->GetMainCombatTarget(), nStyle, nAnimation, pCreature->GetCurrentStyleDescriptor()->m_fRangeMod);
                }
            }
        }
    }
}

// PC 0x004BBD90
void CCreature::CombatCollisionActivationCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;
    if (pCreature)
    {
        CObjectId oidCreature(pCreature->GetId());
        if (!pCreature->GetStatus(STATUS_NO_COLLISION))
        {
            CCombatCDElement* pElements;
            int nEntries;
            if (oidCreature == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId())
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
                if (pElements[i].m_oidAttacker == oidCreature)
                {
                    pElements[i].m_bActive = TRUE;
                    pElements[i].m_bEnabled = TRUE;
                }
            }
        }
    }
}

// PC 0x004BBE30
void CCreature::CombatCollisionDeactivationCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;
    if (pCreature)
    {
        CObjectId oidCreature(pCreature->GetId());
        if (!pCreature->GetStatus(STATUS_NO_COLLISION))
        {
            CCombatCDElement* pElements;
            int nEntries;
            if (oidCreature == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId())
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
                if (pElements[i].m_oidAttacker == oidCreature)
                {
                    pElements[i].m_bActive = FALSE;
                    pElements[i].m_bEnabled = FALSE;
                }
            }

            if (pCreature->GetCurrentAnimation() >= 0)
            {
                int nAnimation = pCreature->GetCurrentAnimation();
                int nEffect = g_pAppBase->GetCombat()->GetMoveVisualEffectId(nAnimation, pCreature->GetCurrentStyle());
                CCrustEffect::Finish(oidCreature, nEffect, FALSE);
            }
        }
    }
}

// PC 0x004C9250
void CCreature::EvasionCallBack(CAurObject* pObject, char* szEvent, void* pData, void* pParam)
{
    CCreature* pCreature = (CCreature*)pData;
    if (pCreature)
    {
        if (!pCreature->m_nCombatState && pCreature->GetStatus(STATUS_EVASION) &&
            strncmp(szEvent, "done", 4) == 0 &&
            (strncmp(szEvent + strlen(szEvent) - 6, "cddg", 4) == 0 || strncmp(szEvent + strlen(szEvent) - 7, "cddg", 4) == 0))
        {
            if (!pCreature->m_nCombatState && pCreature->GetStatus(STATUS_EVASION))
            {
                pCreature->SetStatus(STATUS_EVASION, FALSE, (unsigned long)-1, 2.0f);
                if (pCreature->AsCPlayerCreature())
                {
                    pCreature->SetStatus(STATUS_NO_PLAYER_MOVE, FALSE, (unsigned long)-1, 2.0f);
                    Vector vSafe(0.0f, 0.0f, 0.0f);
                    if (!g_pAppBase->GetCampaign()->GetActiveArea()->ComputeSafeLocation(pCreature->m_cPositional.m_vPosition, 5.0f, &pCreature->m_cPathInfo, FALSE, &vSafe, NULL, TRUE, TRUE, FALSE))
                    {
                        pCreature->SetPosition(vSafe, TRUE);
                    }
                }
            }
        }
        if (strncmp(szEvent, "Evade", 5) == 0)
        {
            pCreature->SetStatus(STATUS_EVASION, TRUE, 2, 2.0f);
            if (pCreature->GetCombatAnimation()->m_bCameraBehaviorChanged)
            {
                if (pCreature->AsCPlayerCreature())
                {
                    pCreature->AsCPlayerCreature()->SetCombatCameraBehavior(0);
                }
                pCreature->GetCombatAnimation()->m_bCameraBehaviorChanged = 0;
            }
        }
    }
}

// PC 0x004B6D60
void CCreature::EyeGlowCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;
    if (pCreature == NULL || pCreature->m_sTag.Find("wflower") == -1)
    {
        return;
    }
    if (strncmp(szEvent, "Talk_ChaiKaON", 13) == 0 &&
        !CCrustEffect::IsEffectActive(pCreature->GetId(), CRUST_EFFECT_WFLOWER_CHAI_DIALOG, TRUE))
    {
        CCrustEffect::Create(CRUST_EFFECT_WFLOWER_CHAI_DIALOG, pCreature->GetId(), EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
    }
    else if (strncmp(szEvent, "Talk_ChaiKaOFF", 14) == 0 ||
             (strncmp(szEvent, "done", 4) == 0 && strncmp(&szEvent[strlen(szEvent) - 13], "E_Talk_ChaiKa", 13) == 0) ||
             (strncmp(szEvent, "done", 4) == 0 && strncmp(&szEvent[strlen(szEvent) - 10], "faceslutty", 10) == 0))
    {
        CCrustEffect::Finish(pCreature->GetId(), CRUST_EFFECT_WFLOWER_CHAI_DIALOG, FALSE);
    }
    else if (strncmp(szEvent, "Talk_YaZehnON", 13) == 0 &&
             !CCrustEffect::IsEffectActive(pCreature->GetId(), CRUST_EFFECT_WFLOWER_YAHZ_DIALOG, TRUE))
    {
        CCrustEffect::Create(CRUST_EFFECT_WFLOWER_YAHZ_DIALOG, pCreature->GetId(), EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
    }
    else if (strncmp(szEvent, "Talk_YaZehnOFF", 14) == 0 ||
             (strncmp(szEvent, "done", 4) == 0 && strncmp(&szEvent[strlen(szEvent) - 13], "E_Talk_YaZhen", 13) == 0) ||
             (strncmp(szEvent, "done", 4) == 0 && strncmp(&szEvent[strlen(szEvent) - 9], "faceangry", 9) == 0))
    {
        CCrustEffect::Finish(pCreature->GetId(), CRUST_EFFECT_WFLOWER_YAHZ_DIALOG, FALSE);
    }
}

//
//
// PC 0x004C9430
void CCreature::SlamCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;
    if (pCreature)
    {
        pCreature->RemoveSlamVisualEffect();
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_SLAM, 0);
        pEffect->SetCreator(pCreature->GetId());
        pEffect->m_fDuration = SLAM_EFFECT_DURATION;
        pEffect->m_bShowFloaties = FALSE;
        pEffect->SetInteger(0, 1);
        pEffect->m_bScripted = TRUE;
        pCreature->ApplyEffect(pEffect, FALSE, FALSE);
    }
}

// PC 0x004BBF20
void CCreature::RemoveSlamVisualEffect()
{
    int nEffect = CRUST_EFFECT_SLAM;
    if (IsLarge())
    {
        nEffect = CRUST_EFFECT_SLAM_LARGE;
    }

    if (CCrustEffect::IsEffectActive(GetId(), nEffect, TRUE))
    {
        CCrustEffect::Finish(GetId(), nEffect, FALSE);
    }
}

// PC 0x004BBF70
void CCreature::SlamVFXCallBack(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;

    if (!pCreature->GetStatus(STATUS_NO_SLAM_EFFECT))
    {
        int nEffect = CRUST_EFFECT_SLAM;
        if (pCreature->IsLarge())
        {
            nEffect = CRUST_EFFECT_SLAM_LARGE;
        }

        CCrustEffect::Create(nEffect, pCreature->GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
    }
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

// PC 0x004C94A0
int CCreature::WalkUpdateLocation()
{
    float fSpeed = 0.0f;
    Vector vNewPosition(0.0f, 0.0f, 0.0f);
    Vector vToDestination(0.0f, 0.0f, 0.0f);
    Vector vAhead(0.0f, 0.0f, 0.0f);
    CGrid* pGrid = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid();
    Vector vDirection;
    int nResult;
    BOOL bTurned;

    if (m_cPathInfo.m_fMoveSpeed != 0.0f)
    {
        fSpeed = m_cPathInfo.m_fMoveSpeed;
    }
    else
    {
        CCreatureAppearance* pAppearance = m_pAppearance;
        if (pAppearance)
        {
            switch (g_pRules->m_cAnimations.GetPriorityType(m_cAnimationController.GetCurrentAnimation(), NULL))
            {
            case ANIMATION_PRIORITY_MOVEMENT_RUN:
            case ANIMATION_PRIORITY_COMBATMOVE_RUN:
                fSpeed = pAppearance->m_fDriveAnimRun;
                break;
            case ANIMATION_PRIORITY_MOVEMENT_JOG:
            case ANIMATION_PRIORITY_COMBATMOVE_JOG:
                fSpeed = pAppearance->m_fDriveAnimJog;
                break;
            case ANIMATION_PRIORITY_MOVEMENT_SNEAK:
            case ANIMATION_PRIORITY_COMBATMOVE_SNEAK:
                fSpeed = pAppearance->m_fDriveAnimSneak;
                break;
            default:
                fSpeed = pAppearance->m_fDriveAnimWalk;
                break;
            }
        }
        fSpeed = g_pRules->m_cAnimations.GetMoveSpeedFactor(m_cAnimationController.GetCurrentAnimation(), NULL) * fSpeed;
    }
    m_fAnimationSpeedRate = fSpeed;
    float fFrameTime = g_pAppBase->GetFrameTime();
    if (fFrameTime >= WALK_MAX_FRAME_TIME)
    {
        fFrameTime = 1.0f / 30.0f;
    }
    float fStep = fFrameTime * m_fTimeFactor * fSpeed;
    vAhead = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetPosition();
    unsigned long nCell = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->GetCellAtPoint(vAhead.m_fX, vAhead.m_fY, TRUE);
    unsigned char nPlayerCost = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->m_pCosts[nCell];
    unsigned char nCost;
    CPathNode* pNode = m_cPathInfo.m_pPath->m_pHead;
    if (pNode)
    {
        Vector vCenter;
        vCenter = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->GetCenterOfCell(pNode->m_nCell);
        float fHeight = g_pAppBase->GetCampaign()->GetActiveArea()->ComputeHeight(vCenter, FALSE, FALSE);
        if (fHeight == HEIGHT_INVALID)
        {
            if (m_cPositional.m_vPosition.m_fZ != HEIGHT_INVALID)
            {
                fHeight = m_cPositional.m_vPosition.m_fZ;
            }
            else
            {
                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                fHeight = pPlayer->GetPosition().m_fZ;
            }
        }
        vCenter.m_fZ = fHeight;
        vDirection = normalize(vCenter - m_cPositional.m_vPosition);
        vNewPosition = m_cPositional.m_vPosition + vDirection * fStep;
        vDirection.m_fZ = 0.0f;
        nCell = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->GetCellAtPoint(vNewPosition.m_fX, vNewPosition.m_fY, TRUE);
        CGrid* pCostGrid = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid();
        nCost = pCostGrid->m_pCosts[nCell];
        if (CheckHexGrid() && (nCost == PATH_COST_INVALID || nCost == PATH_COST_BLOCKED))
        {
            vAhead = vNewPosition + vDirection * pCostGrid->m_fCellSize;
            nCell = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->GetCellAtPoint(vAhead.m_fX, vAhead.m_fY, TRUE);
            nCost = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->m_pCosts[nCell];
        }
        if (CheckHexGrid() && nPlayerCost != PATH_COST_INVALID && nPlayerCost != PATH_COST_BLOCKED &&
            (nCost == PATH_COST_INVALID || nCost == PATH_COST_BLOCKED || !SafePoint(vNewPosition, TRUE, (unsigned long)-1)))
        {
            SetPauseAnimation(FALSE);
            nResult = ACTION_FAILED;
        }
        else
        {
            bTurned = TRUE;
            if (!m_cPathInfo.m_bKeepOrientation)
            {
                if (GetCGameObject_AI()->GetLockOnTarget() != (unsigned long)-1)
                {
                    GetCGameObject_AI()->SetLockOrientationToObject((unsigned long)-1);
                }
                bTurned = SetOrientation(vDirection, FALSE, TURN_NEAREST, WALK_TURN_SPEED);
            }
            if (bTurned)
            {
                BOOL bCellReached = pGrid->CellContainsPoint(pNode->m_nCell, m_cPositional.m_vPosition.m_fX, m_cPositional.m_vPosition.m_fY);
                BOOL bStaysInCell = pGrid->CellContainsPoint(pNode->m_nCell, vNewPosition.m_fX, vNewPosition.m_fY);
                if (bCellReached && !bStaysInCell)
                {
                    vNewPosition = pGrid->GetCenterOfCell(pNode->m_nCell);
                }
                if (SetPosition(vNewPosition, TRUE))
                {
                    if (bCellReached)
                    {
                        CPathNode* pReached = m_cPathInfo.m_pPath->PopNode();
                    g_pAppBase->GetCampaign()->GetPathEngine()->m_pNodePool->ReturnNode(pReached);
                        pNode = m_cPathInfo.m_pPath->m_pHead;
                        if (pNode)
                        {
                            vAhead = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->GetCenterOfCell(pNode->m_nCell);
                            if (!AsCPlayerCreature())
                            {
                                CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                                int nAction = pPlayer->GetCGameObject_AI()->GetCurrentActionId();
                                if (nAction != ACTION_MOVETOPOINT && nAction != ACTION_JUMPTOOBJECT)
                                {
                                    Vector vToPlayer = vAhead - pPlayer->GetPosition();
                                    EXOWARNING(!(vToPlayer * vToPlayer <= pPlayer->GetPersonalSpace() * pPlayer->GetPersonalSpace()), "Pivot point on NPC path is within stationary PC's personal space");
                                }
                            }
                            if (!(m_aBitArray[0] & (1 << GAMEOBJECT_BIT_NO_COLLIDE)))
                            {
                                g_pAppBase->GetCampaign()->GetActiveArea()->ClearCreaturesFromPath(this, vNewPosition, vAhead, GetPersonalSpace());
                            }
                        }
                    }
                    return ACTION_IN_PROGRESS;
                }
                SetPauseAnimation(FALSE);
                nResult = ACTION_FAILED;
            }
            else
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->ForceSingleFrameAnimate();
                return ACTION_IN_PROGRESS;
            }
        }
    }
    else
    {
        Vector vDestination = m_cPathInfo.m_vDestination;
        vToDestination = vDestination - m_cPositional.m_vPosition;
        if (vToDestination * vToDestination > m_cPathInfo.m_fArriveDistanceSquared)
        {
            vDirection = normalize(vToDestination);
            vNewPosition = m_cPositional.m_vPosition + vDirection * (magnitude(vToDestination) > fStep ? fStep : magnitude(vToDestination));
            vDirection.m_fZ = 0.0f;
            nCell = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->GetCellAtPoint(vNewPosition.m_fX, vNewPosition.m_fY, TRUE);
            CGrid* pCostGrid = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid();
            nCost = pCostGrid->m_pCosts[nCell];
            if (CheckHexGrid() && (nCost == PATH_COST_INVALID || nCost == PATH_COST_BLOCKED))
            {
                vAhead = vNewPosition + vDirection * pCostGrid->m_fCellSize;
                nCell = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->GetCellAtPoint(vAhead.m_fX, vAhead.m_fY, TRUE);
                nCost = g_pAppBase->GetCampaign()->GetPathEngine()->GetGrid()->m_pCosts[nCell];
            }
            if (CheckHexGrid() && nPlayerCost != PATH_COST_INVALID && nPlayerCost != PATH_COST_BLOCKED &&
                (nCost == PATH_COST_INVALID || nCost == PATH_COST_BLOCKED || !SafePoint(vNewPosition, TRUE, (unsigned long)-1)))
            {
                SetPauseAnimation(FALSE);
                nResult = ACTION_FAILED;
            }
            else
            {
                bTurned = TRUE;
                if (!m_cPathInfo.m_bKeepOrientation)
                {
                    if (GetCGameObject_AI()->GetLockOnTarget() != (unsigned long)-1)
                    {
                        GetCGameObject_AI()->SetLockOrientationToObject((unsigned long)-1);
                    }
                    bTurned = SetOrientation(vDirection, FALSE, TURN_NEAREST, WALK_TURN_SPEED);
                }
                nResult = ACTION_IN_PROGRESS;
                if (bTurned)
                {
                    if (!SetPosition(vNewPosition, TRUE))
                    {
                        nResult = ACTION_COMPLETE;
                    }
                }
                else
                {
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->ForceSingleFrameAnimate();
                }
            }
        }
        else
        {
            if (!GetStatus(STATUS_DAMAGE_REACTION_LARGE))
            {
                SetPauseAnimation(FALSE);
            }
            nResult = ACTION_COMPLETE;
        }
    }

    if (nResult != ACTION_IN_PROGRESS)
    {
        g_pAppBase->GetCampaign()->GetPathEngine()->ResetCreatureCosts();
        g_pAppBase->GetCampaign()->GetPathEngine()->ClearPathInfo(&m_cPathInfo);
    }
    return nResult;
}

// PC 0x004BBFC0
BOOL CCreature::SafePoint(const Vector& vPoint, BOOL bIgnoreActions, unsigned long oidIgnore)
{
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    int nRoom = 0;
    unsigned long nArea = pCampaign->GetActiveAreaIndex();
    unsigned long nIterator;
    CGameObject* pObject = pCampaign->GetFirst(nArea, OBJECT_TYPE_CREATURE, nIterator);
    BOOL bSafe = TRUE;
    Vector vDistance;
    CArea* pArea = g_pAppBase->GetCampaign()->GetArea(nArea);
    if (pArea)
    {
        nRoom = pArea->GetRoomIndex(vPoint);
        if (nRoom == -1)
        {
            return FALSE;
        }
    }
    while (pObject && bSafe)
    {
        if (pObject != this && pObject->IsActive() && !pObject->AsCCreature()->GetDead() && pObject->GetId() != oidIgnore && (!pArea || pObject->AsCCreature()->GetRoom() == nRoom))
        {
            if ((bIgnoreActions && !(pObject->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_NO_COLLIDE))) ||
                (pObject->AsCCreature()->GetCGameObject_AI()->GetCurrentActionId() != ACTION_MOVETOPOINT &&
                 pObject->AsCCreature()->GetCGameObject_AI()->GetCurrentActionId() != ACTION_JUMPTOPOINT &&
                 !(pObject->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_NO_COLLIDE))))
            {
                vDistance = pObject->AsCCreature()->m_cPositional.m_vPosition - vPoint;
                float fRange = pObject->AsCCreature()->GetPersonalSpace() + m_fPersonalSpace;
                bSafe = vDistance * vDistance > fRange * fRange - SAFE_POINT_TOLERANCE;
            }
        }
        pObject = pCampaign->GetNext(nArea, OBJECT_TYPE_CREATURE, nIterator);
    }
    if (bSafe && !AsCPlayerCreature())
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer->IsActive() && !pPlayer->AsCCreature()->GetDead() && pPlayer->GetId() != oidIgnore)
        {
            if ((bIgnoreActions && !(pPlayer->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_NO_COLLIDE))) ||
                (pPlayer->AsCCreature()->GetCGameObject_AI()->GetCurrentActionId() != ACTION_MOVETOPOINT &&
                 pPlayer->AsCCreature()->GetCGameObject_AI()->GetCurrentActionId() != ACTION_JUMPTOPOINT &&
                 !(pPlayer->m_aBitArray[0] & (1 << GAMEOBJECT_BIT_NO_COLLIDE))))
            {
                CCreature* pPlayerCreature = pPlayer->AsCCreature();
                vDistance = pPlayerCreature->m_cPositional.m_vPosition - vPoint;
                float fRange = pPlayer->AsCCreature()->GetPersonalSpace() + m_fPersonalSpace;
                bSafe = vDistance * vDistance > fRange * fRange - SAFE_POINT_TOLERANCE;
            }
        }
    }
    return bSafe;
}

// PC 0x004BC330
BOOL CCreature::GetIsInUseRange(unsigned long oidObject, float fRange, BOOL bIgnoreTransparentDoors, BOOL bNoLineOfSight)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidObject));
    Vector vUsePosition;
    float fUseRange = 0.0f;
    if (pObject && pObject->GetArea())
    {
        if (GetArea()->GetId() == pObject->GetArea()->GetId())
        {
            fRange += 0.1f;
            if (pObject->AsCTrigger() && pObject->AsCTrigger()->GetIsAreaTransition())
            {
                return pObject->AsCTrigger()->InTrigger(m_cPositional.m_vPosition);
            }
            GetUseRange(oidObject, vUsePosition, fUseRange);
            Vector vStart = m_cPositional.m_vPosition;
            Vector vHit;
            Vector vEnd = vUsePosition;
            vStart.m_fZ += 1.0f;
            vEnd.m_fZ += 1.0f;
            if (bNoLineOfSight || pObject->GetArea()->ClearLineOfSight(vStart, vEnd, &vHit))
            {
                vEnd.m_fZ = 0.0f;
                vStart.m_fZ = 0.0f;
                Vector vDelta = vEnd - vStart;
                fRange += fUseRange;
                fRange *= fRange;
                float fDistance = vDelta * vDelta;
                if (pObject->AsCCreature())
                {
                    if (fRange * 5.0f + 0.5f >= fDistance)
                    {
                        return TRUE;
                    }
                }
                else if (fRange * 10.0f + 0.5f >= fDistance)
                {
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

// PC 0x004B7050
BOOL CCreature::GetUseRange(unsigned long oidObject, Vector& vUsePosition, float& fUseRange)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    fUseRange = GetPersonalSpace();
    if (pObject && pObject->GetArea())
    {
        switch (pObject->GetId().GetObjectType())
        {
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_PLAYERCREATURE:
            fUseRange = CREATURE_USE_RANGE;
            vUsePosition = pObject->GetPosition();
            fUseRange += CREATURE_USE_RANGE_EXTRA;
            return TRUE;
        case OBJECT_TYPE_PLACEABLE:
        {
            CWalkToPoint* pWalkTo = pObject->AsCArtPlaceable()->GetNearestWalkTo(GetPosition());
            if (pWalkTo)
            {
                CArtPlaceable* pPlaceable = pObject->AsCArtPlaceable();
                vUsePosition = pWalkTo->GetWorldPosition(pPlaceable->m_cPositional.m_vPosition, pObject->AsCArtPlaceable()->GetAuroraOrientation());
            }
            else
            {
                vUsePosition = pObject->AsCArtPlaceable()->m_cPositional.m_vPosition;
            }
            return TRUE;
        }
        case OBJECT_TYPE_TRIGGER:
        {
            CTrigger* pTrigger = pObject->AsCTrigger();
            if (pTrigger->GetIsAreaTransition())
            {
                vUsePosition = pTrigger->GetPosition();
            }
            else
            {
                pTrigger->CalculateNearestPoint(GetPosition(), &vUsePosition);
                fUseRange += TRIGGER_USE_RANGE_EXTRA;
            }
            return TRUE;
        }
        default:
            vUsePosition = pObject->GetPosition();
            return TRUE;
        }
    }
    return FALSE;
}

// PC 0x004B72A0
BOOL CCreature::SetAnimation(unsigned short nAnimation, float fSpeed, int nPlayFlags, float fBlend, CAnimation* pAnimation)
{
    if (!m_bEnableOrientationChange)
    {
        return TRUE;
    }

    ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
    return m_cAnimationController.SetAnimation(nAnimation, fSpeed, nPlayFlags, fBlend, pAnimation);
}

// PC 0x004C0640
BOOL CCreature::UpdateSubareasOnJumpPosition(Vector vPosition, CObjectId oidArea)
{
    CExoArrayList<CObjectId> lSubAreas;
    CGameObject* pObject;
    CArea* pArea;
    BOOL bChanged;
    BOOL bInTriggers;
    BOOL bInSubAreas;
    if (oidArea.m_nId != OBJECT_INVALID)
    {
        g_pAppBase->GetCampaign()->GetGameObject(oidArea, &pObject);
        pArea = pObject->AsCArea();
    }
    else
    {
        pArea = NULL;
    }

    bChanged = FALSE;
    bInTriggers = GetTriggerList()->m_lTriggers.GetSize() > 0;
    if (pArea != NULL)
    {
        bInSubAreas = pArea->InSubAreas(vPosition, &lSubAreas, TRUE);
    }
    else
    {
        bInSubAreas = FALSE;
    }

    if (bInTriggers || bInSubAreas)
    {
        if (GetTriggerList()->HandleSubAreaStateChanges(&lSubAreas, NULL) == TRUE)
        {
            GetTriggerList()->SetTriggers(lSubAreas);
            bChanged = TRUE;
        }
    }

    return bChanged;
}

// PC 0x004C0750
BOOL CCreature::UpdateSubareasOnMoveTo(Vector vFrom, Vector vTo, BOOL bNoIntersect)
{
    BOOL bResult = FALSE;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea != NULL)
    {
        CExoArrayList<CObjectId> lEntered;
        CExoArrayList<CObjectId> lExited;
        lExited = GetTriggerList()->m_lTriggers;

        BOOL bAllowed = TRUE;
        BOOL bTransition = pArea->ResolveSubAreaTransitions(vTo, &lExited, &lEntered);
        if ((!bNoIntersect && pArea->ResolveSubAreaTransitionsIntersect(vFrom, vTo, &lExited, &lEntered)) || bTransition)
        {
            int i;
            for (i = 0; i < lExited.num; i++)
            {
                if (g_pAppBase->GetCampaign()->GetGameObject(lExited[i]))
                {
                    CTrigger* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(lExited[i])->AsCTrigger();
                    if (!pTrigger->IsExitable(GetId()))
                    {
                        bAllowed = FALSE;
                    }
                }
            }
            for (i = 0; i < lEntered.num; i++)
            {
                CTrigger* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(lEntered[i])->AsCTrigger();
                if (!pTrigger->IsEnterable(GetId()))
                {
                    bAllowed = FALSE;
                }
            }
            if (bAllowed)
            {
                GetTriggerList()->HandleSubAreaStateChanges(&lEntered, &lExited);
            }
        }
        bResult = bAllowed;
    }

    return bResult;
}

// The values of the event handler
#define SCRIPT_CREATURE_ON_USER_DEFINED         3
#define SCRIPT_CREATURE_ON_DAMAGED              4
#define SCRIPT_CREATURE_ON_DEATH                5
#define SCRIPT_CREATURE_ON_CLICKED              7
#define SCRIPT_CREATURE_ON_CONVERSATION         13
#define SCRIPT_CREATURE_ON_PERCEPTION           15
#define SCRIPT_CREATURE_ON_SPAWN                20
#define SCRIPT_CREATURE_ON_BLOCKED              22
#define SCRIPT_CREATURE_ON_PERCEPTION_VANISHED  24
#define SCRIPT_CREATURE_ON_DEAD                 26
#define SCRIPTEVENT_TYPE_PERCEPTION             1
#define SCRIPTEVENT_TYPE_PERCEPTION_VANISHED    2
#define SCRIPTEVENT_TYPE_BLOCKED                31
#define SCRIPTEVENT_TYPE_RUNSCRIPT              38
#define SCRIPTEVENT_TYPE_DEAD                   39
#define MAX_VOICEOVER_ATTEMPTS                  300
#define BODY_BAG_DELAY                          6000
#define ANIMATION_BODY_BAG                      220
#define STATUS_DEAD                             57
#define HEAD_TYPE_HEADLESS                      7

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004C09B0
void CCreature::EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay)
{
    if (GetArea()->GetId() == g_pAppBase->GetCampaign()->GetActiveArea()->GetId())
    {
        if (nEventId == CAIMaster::EVENT_TIMED_EVENT)
        {
            CVirtualMachineScript* pTimedScript = cData.GetAsCVirtualMachineScript();
            if (pTimedScript)
            {
                g_pAppBase->GetVirtualMachine()->RunScriptSituation(pTimedScript, m_oidSelf.GetId(), TRUE);
                cData.SetNull();
            }
        }
        else if (nEventId == CAIMaster::EVENT_DESTROY_OBJECT)
        {
            if (AsCPlayerCreature())
            {
                g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Creature: %x Tag: %s Received Destroy Event but cannot be destroyed, 'cuz it's a PC!", m_oidSelf.m_nId, m_sTag.CStr());
            }
            else
            {
                Deactivate(FALSE);
                g_pAppBase->GetCampaign()->DeleteGameObject(m_oidSelf);
            }
        }
        else if (nEventId == CAIMaster::EVENT_FORCED_ACTION)
        {
            CForcedAction* pForcedAction = cData.ReleaseAsCForcedAction();
            EXOASSERTMSG(pForcedAction, "CCreature::EventHandler processing an event without a CForcedAction when one is expected.");
            unsigned short nGroupId = pForcedAction->m_nGroupId;
            if (GetCGameObject_AI() && GetCGameObject_AI()->CancelAction(nGroupId))
            {
                g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("Force Action: %s\n", m_sTag.CStr());
                if (pForcedAction->m_nActionId == ACTION_MOVETOPOINT)
                {
                    ForceMoveToPoint(pForcedAction);
                }
            }
            delete pForcedAction;
        }
        else if (nEventId == CAIMaster::EVENT_SPAWN_BODY_BAG)
        {
            // The body goes, the model of the body bag takes its place
            CResRef* pModel = cData.ReleaseAsCResRef();
            if (pModel && pModel->IsValid())
            {
                DeleteAnimBaseSafe();
                m_pAnimBase = new CAnimBaseHead();
                m_pAnimBase->LoadModel(*pModel, ANIMBASE_MODEL_BODY);
                if (m_bEnableOrientationChange)
                {
                    m_aBitArray[0] &= ~(1 << GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
                    m_cAnimationController.SetAnimation(ANIMATION_BODY_BAG, 1.0f, FALSE, 0.0f, NULL);
                }
                GetAnimBase()->AttachToScene(GetArea()->GetScene());
                GetTriggerList()->RemoveFromCombatAreas(FALSE);
                if (m_pCdFighter)
                {
                    delete m_pCdFighter;
                    m_pCdFighter = NULL;
                }
            }
            delete pModel;
        }
                //
                //
                //
        else if (nEventId == CAIMaster::EVENT_SIGNAL_EVENT)
        {
            CExoString sScript;
            CVirtualMachine* pVirtualMachine = g_pAppBase->GetVirtualMachine();
            CScriptEvent* pEvent = cData.ReleaseAsCScriptEvent();
            EXOASSERTMSG(pEvent, "CCreature::EventHandler processing an event without a CScriptEvent when one is expected.");
            CResRef* pScript;
            //
            switch (pEvent->m_nType)
            {
            case SCRIPTEVENT_TYPE_SPAWN:
                if (!AsCPlayerCreature())
                {
                    pScript = GetScript(SCRIPT_CREATURE_ON_SPAWN);
                    if (pScript)
                    {
                        pScript->CopyToString(sScript);
                        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                    }
                }
                GetCGameObject_AI()->m_nPriorActivation = TRUE;
                break;
            case SCRIPTEVENT_TYPE_PERCEPTION:
                if (!AsCPlayerCreature())
                {
                    pScript = GetScript(SCRIPT_CREATURE_ON_PERCEPTION);
                    if (pScript)
                    {
                        pScript->CopyToString(sScript);
                        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                    }
                }
                break;
            case SCRIPTEVENT_TYPE_PERCEPTION_VANISHED:
                if (!AsCPlayerCreature())
                {
                    pScript = GetScript(SCRIPT_CREATURE_ON_PERCEPTION_VANISHED);
                    if (pScript)
                    {
                        pScript->CopyToString(sScript);
                        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                    }
                }
                break;
            case SCRIPTEVENT_TYPE_CLICKED:
                if (!AsCPlayerCreature())
                {
                    pScript = GetScript(SCRIPT_CREATURE_ON_CLICKED);
                    CGameObject* pCaller = g_pAppBase->GetCampaign()->GetGameObject(oidCaller);
                    if (pCaller && pCaller->AsCPlayerCreature() && pCaller->AsCPlayerCreature()->GetIsInUseRange(m_oidSelf.GetId(), 0.0f, FALSE, FALSE) && pScript)
                    {
                        pScript->CopyToString(sScript);
                        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                    }
                }
                break;
            case SCRIPTEVENT_TYPE_BLOCKED:
                if (!AsCPlayerCreature())
                {
                    m_oidBlockingDoor = oidCaller.m_nId;
                    pScript = GetScript(SCRIPT_CREATURE_ON_BLOCKED);
                    if (pScript)
                    {
                        pScript->CopyToString(sScript);
                        g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                    }
                }
                break;
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
            case SCRIPTEVENT_TYPE_CONVERSATION:
                {
                    // Wait for the voice of whoever speaks first
                    CGameObject* pCaller = g_pAppBase->GetCampaign()->GetGameObject(oidCaller);
                    if (!pEvent->GetInteger(0))
                    {
                        if (GetVOSoundBank() && !GetVOSoundBank()->IsPrepared())
                        {
                            if (m_nVoiceOverAttempts < MAX_VOICEOVER_ATTEMPTS)
                            {
                                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                                m_nVoiceOverAttempts++;
                                return;
                            }
                            EXOASSERTMSG(FALSE, (CExoString("Get DonY, if not available then just hit continue, Sound bank still NOT primed after ") + MAX_VOICEOVER_ATTEMPTS + " attempts, continuing without VO.").CStr());
                        }
                    }
                //
                //
                //
                //
                //
                //
                //
                //
                    else if (pCaller)
                    {
                        if (pCaller->GetVOSoundBank() && !pCaller->GetVOSoundBank()->IsPrepared())
                        {
                            if (m_nVoiceOverAttempts < MAX_VOICEOVER_ATTEMPTS)
                            {
                                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                                m_nVoiceOverAttempts++;
                                return;
                            }
                            EXOASSERTMSG(FALSE, (CExoString("Get DonY, if not available then just hit continue, Sound bank still NOT primed after ") + MAX_VOICEOVER_ATTEMPTS + " attempts, continuing without VO.").CStr());
                        }
                    }
                    m_nVoiceOverAttempts = 0;
                    SetHasDelayedConversation(FALSE);
                    if (pCaller)
                    {
                        pCaller->SetHasDelayedConversation(FALSE);
                    }
                    GetCGameObject_AI()->m_oidDelayedConversation = oidCaller.GetId();
                    GetCGameObject_AI()->SetConversation(pEvent->GetString(0));
                    GetCGameObject_AI()->m_bConversationOneLiner = pEvent->GetInteger(1);
                    pScript = GetScript(SCRIPT_CREATURE_ON_CONVERSATION);
                    CExoString sDialogueScript;
                    if (pScript)
                    {
                        sDialogueScript = pScript->GetResRefStr();
                    }
                    if (sDialogueScript.IsEmpty())
                    {
                        sDialogueScript = "W_G0_Conversat";
                    }
                    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("%x: Conversation Event Received, running script %s\n", m_oidSelf.m_nId, sDialogueScript.CStr());
                    pVirtualMachine->RunScript(&sDialogueScript, m_oidSelf.GetId(), TRUE);
                }
                break;
            case SCRIPTEVENT_TYPE_ONELINER:
                if (GetVOSoundBank() && !GetVOSoundBank()->IsPrepared())
                {
                    if (m_nVoiceOverAttempts < MAX_VOICEOVER_ATTEMPTS)
                    {
                        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 1, oidCaller, m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pEvent);
                        m_nVoiceOverAttempts++;
                        return;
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
                    EXOASSERTMSG(FALSE, (CExoString("Get DonY, if not available then just hit continue, Sound bank still NOT primed after ") + MAX_VOICEOVER_ATTEMPTS + " attempts, continuing without VO.").CStr());
                }
                m_nVoiceOverAttempts = 0;
                SetHasDelayedConversation(FALSE);
                RunConversationOneLiner(pEvent->GetString(0), g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetId(), pEvent->GetInteger(0));
                break;
            case SCRIPTEVENT_TYPE_DAMAGED:
                m_oidLastTarget = oidCaller;
                pScript = GetScript(SCRIPT_CREATURE_ON_DAMAGED);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                }
                break;
            case SCRIPTEVENT_TYPE_DESTROY:
                m_oidLastAttacker = oidCaller.GetId();
                if (!AsCPlayerCreature() && GetCGameObject_Inventory()->m_lSlots.num > 0)
                {
                    CGroundPile* pGroundPile = new CGroundPile();
                    pGroundPile->Init(GetCGameObject_Inventory(), m_cPositional.m_vPosition, m_cPositional.m_vOrientation);
                    pGroundPile->Activate();
                }
                pScript = GetScript(SCRIPT_CREATURE_ON_DEATH);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                }
                if (m_bUseDefaultDeath)
                {
                    CExoString sBodyBagModel;
                    int nDeathType = 0;
                    if (g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(GetAppearanceType(), "DeathType", &nDeathType))
                    {
                        CDeathType* pDeathType = g_pAppBase->m_cDyingEffects.GetDeathType(nDeathType);
                        if (!pDeathType->m_bKeepBody && pDeathType->m_nOnDie)
                        {
                            m_bFadeBody = TRUE;
                            m_nFadeStartTime = pDeathType->m_nFadeStart + (unsigned long)(g_pAppBase->GetWorldTimer()->GetSnapshotTime() / 1000);
                            m_nFadeEndTime = pDeathType->m_nFadeTime + m_nFadeStartTime;
                        }
                    }
                }
                break;
            case SCRIPTEVENT_TYPE_DEAD:
                if (m_bUseDefaultDeath && !GetStatus(STATUS_DEAD))
                {
                    CExoString sBodyBagModel;
                    int nDeathType = 0;
                    if (g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(GetAppearanceType(), "DeathType", &nDeathType))
                    {
                        CDeathType* pDeathType = g_pAppBase->m_cDyingEffects.GetDeathType(nDeathType);
                        if (!pDeathType->m_bKeepBody && !pDeathType->m_nOnDie)
                        {
                            m_bFadeBody = TRUE;
                            m_nFadeStartTime = pDeathType->m_nFadeStart + (unsigned long)(g_pAppBase->GetWorldTimer()->GetSnapshotTime() / 1000);
                            m_nFadeEndTime = pDeathType->m_nFadeTime + m_nFadeStartTime;
                        }
                    }
                    if (!m_bFadeBody && g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(GetAppearanceType(), "BodyBagModel", &sBodyBagModel))
                    {
                        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, BODY_BAG_DELAY, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SPAWN_BODY_BAG, new CResRef(sBodyBagModel.CStr()));
                    }
                }
                else
                {
                    SetStatus(STATUS_DEAD, FALSE, 0xFFFFFFFF, 2.0f);
                    if (!m_bUseDefaultDeath && m_nHeadType == HEAD_TYPE_HEADLESS)
                    {
                        RenderSystem::Log("ON_DEAD: Fading out Headless bodies!\n");
                        CExoString sBodyBagModel;
                        int nDeathType = 0;
                        if (g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(GetAppearanceType(), "DeathType", &nDeathType))
                        {
                            CDeathType* pDeathType = g_pAppBase->m_cDyingEffects.GetDeathType(nDeathType);
                            if (!pDeathType->m_bKeepBody && !pDeathType->m_nOnDie)
                            {
                                m_bFadeBody = TRUE;
                                m_nFadeStartTime = pDeathType->m_nFadeStart + (unsigned long)(g_pAppBase->GetWorldTimer()->GetSnapshotTime() / 1000);
                                m_nFadeEndTime = pDeathType->m_nFadeTime + m_nFadeStartTime;
                            }
                        }
                        if (!m_bFadeBody && g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(GetAppearanceType(), "BodyBagModel", &sBodyBagModel))
                        {
                            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, BODY_BAG_DELAY, m_oidSelf, m_oidSelf, CAIMaster::EVENT_SPAWN_BODY_BAG, new CResRef(sBodyBagModel.CStr()));
                        }
                    }
                }
                pScript = GetScript(SCRIPT_CREATURE_ON_DEAD);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                }
                break;
            case SCRIPTEVENT_TYPE_USERDEFINED:
                GetCGameObject_AI()->m_nUserDefinedEventNumber = pEvent->GetInteger(0);
                pScript = GetScript(SCRIPT_CREATURE_ON_USER_DEFINED);
                if (pScript)
                {
                    pScript->CopyToString(sScript);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                }
                break;
            case SCRIPTEVENT_TYPE_POWERUP:
                sScript = pEvent->GetString(0);
                m_bItemAcquired = pEvent->GetInteger(0);
                if (sScript != "")
                {
                    g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
                }
                break;
            case SCRIPTEVENT_TYPE_RUNSCRIPT:
                {
                    CExoString sEventScript = pEvent->GetString(0);
                    g_pAppBase->GetVirtualMachine()->RunScript(&sEventScript, m_oidSelf.GetId(), TRUE);
                }
                break;
            }
            delete pEvent;
        }
    }
    cData.Free();
}

// PC 0x004B72C0
BOOL CCreature::ForceMoveToPoint(CForcedAction* pForcedAction)
{
    if (!GetCGameObject_AI())
    {
        return FALSE;
    }

    CAIActionNode* pNode = new CAIActionNode;
    BOOL bWalkStraightLineToPoint = TRUE;
    float fTimeout = 20.0f;
    unsigned long oidTarget;
    pNode->m_bInterruptable = TRUE;
    if (pForcedAction->m_oidTargetObject == (unsigned long)-1)
    {
        pNode->m_nActionId = ACTION_JUMPTOPOINT;
        pNode->m_nGroupActionId = pForcedAction->m_nGroupId;
        oidTarget = pForcedAction->m_oidTargetArea;
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 0, ACTION_PARAMETER_TYPE_FLOAT, &(&pForcedAction->GetTargetLocation())->m_fX);
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 1, ACTION_PARAMETER_TYPE_FLOAT, &(&pForcedAction->GetTargetLocation())->m_fY);
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 2, ACTION_PARAMETER_TYPE_FLOAT, &(&pForcedAction->GetTargetLocation())->m_fZ);
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 3, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 4, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint);
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 5, ACTION_PARAMETER_TYPE_FLOAT, &fTimeout);
        AIActionJumpToPoint(pNode);
    }
    else
    {
        pNode->m_nActionId = ACTION_JUMPTOOBJECT;
        pNode->m_nGroupActionId = pForcedAction->m_nGroupId;
        oidTarget = pForcedAction->m_oidTargetObject;
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 0, ACTION_PARAMETER_TYPE_DWORD, &oidTarget);
        GetCGameObject_AI()->AddActionNodeParameter(pNode, 1, ACTION_PARAMETER_TYPE_INT, &bWalkStraightLineToPoint);
        AIActionJumpToObject(pNode);
    }
    return TRUE;
}

#define SCRIPTEVENT_TYPE_SPECIALMOVE    38

// Dead code: not in the PC executable
char* FireSpecialMove(char* sArguments)
{
    CScriptEvent* pScriptEvent = new CScriptEvent();
    pScriptEvent->m_nType = SCRIPTEVENT_TYPE_SPECIALMOVE;
    pScriptEvent->SetString(0, "crap");
    g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId(), g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    return "ok";
}

// PC 0x004D0430
void CCreature::StartCombatMode()
{
    if (GetCombatState())
    {
        return;
    }
    m_nCombatModeState = 0;
    m_nCombatModeTarget = 0;
    m_nCombatModeTimer = 0;
    m_nCombatModeRound = 0;
    m_nCombatRound = 0;
    if (IsUpdateable() != TRUE || GetIsStunnedOrKnockedDown())
    {
        return;
    }
    SetStatus(STATUS_TEMPORARY_STYLE_EXPIRED, FALSE, 0xFFFFFFFF, 2.0f);
    m_nStyleStartTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
    SetCombatState(TRUE);
    LookAt(CObjectId::INVALID_ID, 0.0f, FALSE);
    GetCGameObject_AI()->ClearAllActions();
    if (GetAnimBase())
    {
        CAnimBase* pAnimBase = GetAnimBase();
        RegisterCombatCallbacks();
        Gob* pBody = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
        if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !IsLarge())
        {
            pBody->EnableControllingFrom("headbone", false);
        }
        pBody->SetForceAnimate(true);
        if (pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
        {
            pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(true);
            if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !IsLarge())
            {
                pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->EnableControllingFrom("headbone", false);
            }
        }
        m_pCombatAnimation->Reset(FALSE, FALSE);
        GetCombatAnimation()->m_bKeepStuntModel = 1;
        m_pCombatAnimation->PlayReadyAnimation(-1.0f);
    }
    CCombatAnimation* pCombatAnimation;
    BOOL bFound = FALSE;
    if (GetCurrentStyleDescriptor()->IsValid())
    {
        pCombatAnimation = m_pCombatAnimation;
        pCombatAnimation->StartStyleSwitchAnimations(m_lStyles[m_nCurrentStyleIndex]->m_nStyle, m_lStyles[m_nCurrentStyleIndex]->m_nLevel, m_nCurrentStyleIndex, TRUE);
    }
    else
    {
        if (m_nCurrentStyleIndex < 0)
        {
            m_nCurrentStyleIndex = 0;
            if (m_lStyles.num != 0 && m_lStyles[m_nCurrentStyleIndex]->IsValid())
            {
                pCombatAnimation = m_pCombatAnimation;
                pCombatAnimation->StartStyleSwitchAnimations(m_lStyles[m_nCurrentStyleIndex]->m_nStyle, m_lStyles[m_nCurrentStyleIndex]->m_nLevel, m_nCurrentStyleIndex, TRUE);
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            for (int i = 0; i < m_lStyles.num; i++)
            {
                if (m_lStyles[i]->IsValid())
                {
                    m_nCurrentStyleIndex = i;
                    pCombatAnimation = m_pCombatAnimation;
                    pCombatAnimation->StartStyleSwitchAnimations(m_lStyles[m_nCurrentStyleIndex]->m_nStyle, m_lStyles[m_nCurrentStyleIndex]->m_nLevel, m_nCurrentStyleIndex, TRUE);
                    break;
                }
            }
        }
    }
    if (!AsCPlayerCreature())
    {
        m_pCombatAI->Initialize(m_oidSelf);
    }
    else
    {
        m_pCombatAI->SetCreatureVariables(m_oidSelf, GetMainCombatTarget(), FALSE);
        m_pCombatAI->SetDamageRanges();
        m_pCombatAI->CleanMovementVariables();
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && pPlayer->IsCurrentlySelectedHenchman(this))
    {
        pPlayer->ActivateHenchmenCombatMode(pPlayer->m_nCurrentHenchman);
    }
    ActivateNeutralBehavior();
}

// PC 0x004CCB70
void CCreature::EndCombatMode(BOOL bKeepEffects)
{
    if (GetCombatState())
    {
        CExoString sPath("HDO:\\Data\\");
        CExoString sFile;
        if (IsActive())
        {
            if (AsCPlayerCreature() && &AsCPlayerCreature()->GetAmulet())
            {
                AsCPlayerCreature()->GetAmulet().ResolveCombatGems(FALSE);
            }
            if (AsCPlayerCreature() && g_pAppBase->GetGuiManager()->GetPanel((ePanelTypes)101))
            {
                g_pAppBase->GetGuiManager()->DeletePanel((ePanelTypes)101);
            }
            if (!bKeepEffects || !GetIsStunnedOrKnockedDown())
            {
                ClearAllEffects();
            }
            VisualEffect_DestroyAll();
            SetStatus(STATUS_TRANSFORMATION_DONE, FALSE, (unsigned int)-1, 2.0f);
            if (m_nCurrentStyleIndex >= 0 && m_lStyles[m_nCurrentStyleIndex]->IsValid())
            {
                float fUsage = (g_pAppBase->GetWorldTimer()->GetSnapshotTime() - m_nStyleStartTime) * 0.000001f;
                m_lStyles[m_nCurrentStyleIndex]->m_fUsage += fUsage;
            }
            if (AsCPlayerCreature())
            {
                SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
            }
            m_cTargetingSystem.Init(this);
            CAnimBase* pAnimBase = GetAnimBase();
            if (pAnimBase && m_pCombatSpellAnimationCallBack)
            {
                Gob* pBody = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
                pBody->DeregisterStringCallback(m_pCombatSpellAnimationCallBack);
                m_pCombatSpellAnimationCallBack = NULL;
                pBody->EnableControllingFrom("headbone", TRUE);
                if (!GetIsStunnedOrKnockedDown())
                {
                    pBody->SetForceAnimate(FALSE);
                    if (pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
                    {
                        pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(FALSE);
                        pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->EnableControllingFrom("headbone", TRUE);
                    }
                }
            }
            m_fChiCharge = 0.0f;
            m_nChiChargeFrames = 0;
            if (m_nCurrentStyleIndex != -1 && !m_bAlwaysPacking && m_nCurrentStyleIndex != m_lStyles.num && m_lStyles[m_nCurrentStyleIndex]->IsValid())
            {
                UnEquipWeapons();
            }
            CleanTemporaryStyle(FALSE);
            m_pCombatAI->SetCreatureVariables(m_oidSelf, CObjectId(0UL), FALSE);
            m_pCombatAI->Reset();
            RemoveCombatStatus();
            int nReadyVFX = g_pAppBase->GetCombat()->GetStyleGroup(GetCurrentStyle())->m_nReadyVFX;
            if (nReadyVFX > 0)
            {
                CCrustEffect::Finish(m_oidSelf, nReadyVFX, FALSE);
            }
            int nMoveVFX = g_pAppBase->GetCombat()->GetStyleGroup(GetCurrentStyle())->m_nMoveVFX;
            if (nMoveVFX > 0)
            {
                CCrustEffect::Finish(m_oidSelf, nMoveVFX, FALSE);
            }
            int nStyleVFX = g_pAppBase->GetCombat()->GetStyleGroup(GetCurrentStyle())->m_nStyleVFXCrust;
            if (nStyleVFX > 0)
            {
                CCrustEffect::Finish(m_oidSelf, nStyleVFX, FALSE);
            }
            if (m_nCastVFXCrust > 0)
            {
                CCrustEffect::Finish(m_oidSelf, m_nCastVFXCrust, FALSE);
            }
            RemoveSlamVisualEffect();
            DeactivateNeutralBehavior();
            m_nCutsceneMove = -1;
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer && pPlayer->IsCurrentlySelectedHenchman(this) && !GetIsStunnedOrKnockedDown())
            {
                pPlayer->CleanHenchmenCombatMode(pPlayer->GetCurrentHenchman(), FALSE);
            }
            SetCombatState(FALSE);
        }
    }
}

// Dead code: not in the PC executable
void CCreature::ResetChiCharge()
{
    m_fChiCharge = 0.0f;
    m_nChiChargeFrames = 0;
}

// PC 0x004C9EE0
void CCreature::RemoveCombatStatus()
{
    if (!GetDead())
    {
        if (m_pCombatAnimation)
        {
            m_nCombatModeState = 0;
            m_pCombatAnimation->RemoveAllOfType(COMBAT_ANIM_TYPE_BLOCK, TRUE);
            EndBlockEffects(TRUE);
            RemoveSlamVisualEffect();
        }
        SetStatus(STATUS_HEALING, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_DAMAGE_REACTION_LARGE, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_SLAMMING, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_SLAM_RECOVERY, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_EVASION, FALSE, (unsigned int)-1, 2.0f);
        m_bCombatRemoved = FALSE;
        switch (m_nChiMode)
        {
        case CHI_MODE_CHARGE:
            SetStatus(STATUS_CHARGING, FALSE, (unsigned int)-1, 2.0f);
            break;
        case CHI_MODE_FOCUS:
            SetStatus(STATUS_FOCUS_START, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_FOCUS_LOOP, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_FOCUS_END, FALSE, (unsigned int)-1, 2.0f);
            break;
        case CHI_MODE_STRIKE:
            SetStatus(STATUS_CHI_MODE, FALSE, (unsigned int)-1, 2.0f);
            break;
        }
        m_pCombatAI->m_nTurnFrames = 0;
    }
}

// Dead code: not in the PC executable
BOOL CCreature::HasConversation()
{
    return &GetConversation() != NULL;
}

// Dead code: not in the PC executable
void CCreature::CastSpell(char* sSpell, CObjectId oidTarget)
{
    C2DA* pSpells = g_pRules->Get2DArrays()->GetSpellsTable();
    if (sSpell && pSpells)
    {
        CExoString sName(sSpell);
        CExoString sEntry;
        for (int nSpell = 0; nSpell < pSpells->GetNumRows(); nSpell++)
        {
            if (pSpells->GetCExoStringEntry(nSpell, "Name", &sEntry))
            {
                if (sEntry == sName)
                {
                    CastSpell(nSpell, oidTarget, -1, -1, 1.0f);
                    break;
                }
            }
        }
    }
}

// PC 0x004CE6A0
void CCreature::CastSpell(int nSpell, CObjectId oidTarget, int nMove, int nStyle, float fRangeMod)
{
    int nProjectile = 0;
    g_pRules->Get2DArrays()->GetSpellsTable()->GetINTEntry(nSpell, "Projectile", &nProjectile);
    if (nProjectile)
    {
        CProjectile* pProjectile = g_pAppBase->GetCampaign()->CreateDynamicProjectile();
        if (pProjectile)
        {
            CObjectId oidOwner = m_oidSelf;
            BOOL bSwap = FALSE;
            g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetINTEntry(nSpell, "SwapSourceAndTarget", &bSwap);
            if (bSwap > 0)
            {
                CObjectId oidSource = oidOwner;
                oidOwner = oidTarget;
                oidTarget = oidSource;
                CCreature* pSource = g_pAppBase->GetCampaign()->GetCreature(oidOwner);
                if (pSource && pSource->GetStatus(STATUS_BLOCKING) && (g_pAppBase->GetCombat()->GetMoveUnblockable(nStyle, nMove) || GetStatus(STATUS_UNBLOCKABLE)))
                {
                    pSource->BreakBlock();
                }
            }
            pProjectile->m_oidCreator = oidOwner;
            pProjectile->m_oidTarget = oidTarget;
            pProjectile->m_nStyle = nMove;
            pProjectile->m_nMove = nStyle;
            pProjectile->m_nSpellId = nSpell;
            float fSpeed = 0.0f;
            float fRange = 0.0f;
            g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetFLOATEntry(nSpell, "Speed", &fSpeed);
            g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetFLOATEntry(nSpell, "Range", &fRange);
            fRange *= fRangeMod;
            if (pProjectile->ResolveBehaviors(nProjectile, oidOwner, oidTarget, fSpeed, fRange))
            {
                pProjectile->Activate();
            }
            else
            {
                g_pAppBase->GetCampaign()->DeleteGameObject(pProjectile->m_oidSelf);
            }
        }
    }
    else
    {
        CExoString sScript;
        g_pRules->Get2DArrays()->GetSpellsTable()->GetCExoStringEntry(nSpell, "ImpactScript", &sScript);
        if (!sScript.IsEmpty())
        {
            g_pAppBase->GetVirtualMachine()->RunScript(&sScript, m_oidSelf.GetId(), TRUE);
        }
        ResolveCastSpellEffects(nSpell, oidTarget, nStyle, nMove);
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->m_nSpellId = nSpell;
        }
        unsigned long oidSpellTarget = oidTarget.m_nId;
        if (GetCGameObject_AI())
        {
            GetCGameObject_AI()->m_oidSpellTarget = oidSpellTarget;
        }
    }

    int nCrust = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetINTEntry(nSpell, "CastVFXCrust", &nCrust);
    if (nCrust > 0)
    {
        CCrustEffect::Create(nCrust, m_oidSelf, EFFECT_LOD_LOW, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
        m_nCastVFXCrust = nCrust;
    }
    if (m_bTemporaryStyle == TRUE)
    {
        DecrementTemporaryStyleDuration();
    }
}

//
// PC 0x004CD0E0
void CCreature::ResolveCastSpellEffects(int nSpell, CObjectId oidTarget, int nAnimation, int nStyle)
{
    if (nAnimation != -1 && nStyle != -1)
    {
        int nTargetType = 0;
        g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetINTEntry(nSpell, "TargetType", &nTargetType);
        if (nTargetType == 0)
        {
            if (oidTarget == CObjectId::INVALID_OID)
            {
                BOOL bSelectTarget = FALSE;
                g_pRules->Get2DArrays()->Get2DA(TWODA_SPELLS)->GetINTEntry(nSpell, "SelectTarget", &bSelectTarget);
                if (bSelectTarget)
                {
                    oidTarget = GetClosestTarget();
                }
            }
            CCombatCD::ApplyAllDamageEffectsWork(m_oidSelf, oidTarget, nAnimation, nStyle, -1, TRUE, Vector(0.0f, 0.0f, 0.0f), FALSE, 0, 0, 0, TRUE);
        }
        else if (nTargetType == 1)
        {
            if (!ExecuteScriptedMoveEffect())
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffectByAnimation(nAnimation, nStyle);
                if (pEffect)
                {
                    pEffect->SetCreator(m_oidSelf);
                    pEffect->m_nSpellId = nStyle;
                    pEffect->SetUnblockable(g_pAppBase->GetCombat()->GetMoveUnblockable(nAnimation, nStyle) || GetStatus(STATUS_UNBLOCKABLE));
                    pEffect->SetObjectID(0, oidTarget);
                    pEffect->SetObjectID(1, m_oidSelf);
                    ApplyEffect(pEffect, FALSE, FALSE);
                    ResolveHarmonicCombos(oidTarget, nAnimation, nStyle);
                }
            }
        }
    }
}

// PC 0x004C1BA0
CObjectId CCreature::GetClosestTarget()
{
    float fClosest = FLT_MAX;
    CObjectId oidClosest = CObjectId::INVALID_OID;

    for (int i = 0; i < GetTriggerList()->m_lTriggers.num; i++)
    {
        CTrigger* pArea = GetTriggerList()->GetCombatArea(i, TRUE);
        if (pArea && pArea->m_pCombatAreaInfo)
        {
            for (int j = 0; j < pArea->m_pCombatAreaInfo->m_lParticipants.num; j++)
            {
                CCampaign* pCampaign = g_pAppBase->m_pCampaign;
                CCreature* pCreature = pCampaign->GetCreature(pArea->m_pCombatAreaInfo->GetParticipant(j));
                if (pCreature && pCreature->GetId() != GetId() && IsValidCombatTarget(pCreature))
                {
                    float fDistance = fastmag(m_cPositional.m_vPosition - pCreature->m_cPositional.m_vPosition);
                    if (fDistance < fClosest)
                    {
                        fClosest = fDistance;
                        oidClosest = pCreature->GetId();
                    }
                }
            }
        }
    }

    return oidClosest;
}

// PC 0x004CA000
BOOL CCreature::ExecuteScriptedMoveEffect()
{
    BOOL bExecuted = FALSE;
    if (m_nCutsceneMove != -1)
    {
        CCutsceneStyleMove* pMove = g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(m_nCutsceneMove);
        if (pMove && pMove->m_nEffect >= 0 && pMove->m_pTarget)
        {
            int nEffect = pMove->m_nEffect;
            int nEffectParam = pMove->m_nEffectParam;
            bExecuted = TRUE;
            if (nEffect > 0)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, nEffectParam);
                if (pEffect->m_nSubType & CGameEffect::DURATION_MASK)
                {
                    pEffect->m_fDuration = pMove->m_fEffectDuration / (g_pAppBase->GetFrameTime() * 1000.0f);
                }
                pEffect->m_bScripted = TRUE;
                pEffect->SetCreator(GetId());
                pMove->m_pTarget->ApplyEffect(pEffect, FALSE, FALSE);
            }
        }
    }
    return bExecuted;
}

// PC 0x004CA0B0
BOOL CCreature::ResolveHarmonicCombos(CObjectId const& oidTarget, int nAnimation, int nStyle)
{
    CGameEffect* pEffect;
    BOOL bCombo = FALSE;
    if (AsCPlayerCreature())
    {
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
        if (pTarget && !pTarget->GetPlotFlag() && !pTarget->IsBossCreature() && !pTarget->m_pCombatAI->m_bBossEffects && pTarget->m_bUseDefaultDeath)
        {
            unsigned short nSetup = (unsigned short)g_pAppBase->m_pCombat->GetMoveSynergyStart(nAnimation, nStyle);
            if (nSetup > 0)
            {
                pTarget->m_nHarmonicComboStyle = nStyle;
                float fDuration = g_pAppBase->GetCombat()->m_pCombatStyles->GetMoveSynergyDuration(nAnimation, nStyle);
                pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_HARMONIC_SETUP, nSetup);
                pEffect->m_fDelay = fDuration;
                pEffect->m_nSpellId = nStyle;
                pTarget->ApplyEffect(pEffect, FALSE, FALSE);
            }
        }

        if ((unsigned short)g_pAppBase->m_pCombat->GetMoveSynergyPrestate(nAnimation, nStyle) > 0)
        {
            CDurationStatusList* pStatuses = &pTarget->m_cDurationStatusList;
            if (pStatuses->m_lStatuses.num > 0)
            {
                int nCombo = pStatuses->m_lStatuses[0]->m_nStatus;
                if (nCombo > 0)
                {
                    C2DA* pCombos = g_pRules->Get2DArrays()->Get2DA(TWODA_HARMONICCOMBOS);
                    int nChiCost = 0;
                    pCombos->GetINTEntry(nCombo, "ChiCost", &nChiCost);
                    if ((int)m_fChi >= nChiCost)
                    {
                        int nEffect = 0;
                        int nParameter = 0;
                        pCombos->GetINTEntry(nCombo, "Effect", &nEffect);
                        pCombos->GetINTEntry(nCombo, "Parameter", &nParameter);
                        if (nEffect > 0)
                        {
                            pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, nParameter);
                            if (pEffect)
                            {
                                if (pTarget->GetStatus(STATUS_BLOCKING))
                                {
                                    pTarget->BreakBlock();
                                }
                                pTarget->SetStatus(STATUS_HARMONIC_COMBO, TRUE, pTarget->m_nHarmonicComboStyle, 2.0f);
                                pEffect->SetUnblockable(TRUE);
                                pEffect->SetCreator(pTarget->m_oidSelf);
                                pTarget->ApplyEffect(pEffect, FALSE, FALSE);
                                bCombo = TRUE;
                            }
                        }
                        pStatuses->ClearAllStatuses(FALSE);
                        pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_MODIFYCHI, 0);
                        pEffect->SetCreator(m_oidSelf);
                        pEffect->SetInteger(0, -nChiCost);
                        ApplyEffect(pEffect, FALSE, FALSE);
                    }

                    int nShake = 0;
                    pCombos->GetINTEntry(nCombo, "ScreenShake", &nShake);
                    if (nShake > 0)
                    {
                        AsCPlayerCreature()->VisualEffect_Create(nShake, TRUE, EFFECT_LOD_NEVER, 0, 0, 0xFFFFFFFF, "Root", "Root", Vector(0.0f, 0.0f, 0.0f));
                    }
                    if (m_pCombatAI->ThrowCoin(0.25f))
                    {
                        AsCPlayerCreature()->PlaySoundSetOnHenchman(SOUNDSET_ENTRY_FOLLOWER_PLAYERSPECIALMOVE);
                    }
                    else
                    {
                        SoundSource_PlaySoundSet(SOUNDSET_ENTRY_CRITICALHIT);
                    }
                }
            }
        }
    }
    return bCombo;
}

// Dead code: not in the PC executable
int CCreature::GetChiEffectID()
{
    if (AsCPlayerCreature())
    {
        return CRUST_EFFECT_CHI_MODE;
    }
    return CRUST_EFFECT_CHI_MODE;
}

// PC 0x004C1CD0
void CCreature::ResolveBlockEffects()
{
    CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
    CStyleStorage* pStorage = pStyleTree->GetStyleStorage(GetCurrentStyle());
    if (pStorage)
    {
        pStorage->GetMove(0);
        ResolveBlockVisualEffects();
    }
}

// Dead code: not in the PC executable
void CCreature::ResolveTransformationEffects()
{
}

// Dead code: not in the PC executable
void CCreature::ResetChiMode()
{
    SetChiMode(m_nChiMode);
}

// PC 0x004BC540
void CCreature::ResolveBlockVisualEffects()
{
    int nEffect = CRUST_EFFECT_BLOCK;
    if (IsLarge())
    {
        nEffect = CRUST_EFFECT_BLOCK_LARGE;
    }

    if (!CCrustEffect::IsEffectActive(GetId(), nEffect, TRUE))
    {
        CCrustEffect::Create(nEffect, GetId(), EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
    }
}

// PC 0x004C1D30
void CCreature::BreakBlock()
{
    UpdateBlockVisualEffects();
    GetCombatAnimation()->ResetExcludingMeta(TRUE, FALSE);
    SetStatus(STATUS_BLOCKING, FALSE, (unsigned int)-1, 2.0f);

    if (g_pAppBase->GetCombat()->m_bSignalBlockBroken)
    {
        CScriptEvent* pScriptEvent = new CScriptEvent();
        pScriptEvent->m_nType = SCRIPTEVENT_TYPE_COMBAT;
        pScriptEvent->SetInteger(0, SCRIPTEVENT_COMBAT_BLOCK_BROKEN);
        g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, GetId(), GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
    }
}

// PC 0x004BC5A0
void CCreature::UpdateBlockVisualEffects()
{
    if (GetStatus(STATUS_BLOCKING))
    {
        int nEffect = CRUST_EFFECT_BLOCK;
        if (IsLarge())
        {
            nEffect = CRUST_EFFECT_BLOCK_LARGE;
        }

        if (CCrustEffect::IsEffectActive(GetId(), nEffect, TRUE))
        {
            CExoString sAnimation("shatter");
            CCrustEffect::FinishWithAnimation(GetId(), nEffect, sAnimation, FALSE);
        }
    }
}

// PC 0x004BC660
void CCreature::ResolveBlockHitVisualEffect()
{
    int nEffect = CRUST_EFFECT_BLOCK_HIT;
    if (IsLarge())
    {
        nEffect = CRUST_EFFECT_BLOCK_HIT_LARGE;
    }

    if (!CCrustEffect::IsEffectActive(GetId(), nEffect, TRUE))
    {
        CCrustEffect::Create(nEffect, GetId(), EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
    }
}

// PC 0x004C1E70
void CCreature::EndBlockEffects(BOOL bClearStatus)
{
    if (bClearStatus)
    {
        SetStatus(STATUS_BLOCKING, FALSE, (unsigned long)-1, 2.0f);
    }

    int nEffect = CRUST_EFFECT_BLOCK;
    if (IsLarge())
    {
        nEffect = CRUST_EFFECT_BLOCK_LARGE;
    }

    if (CCrustEffect::IsEffectActive(GetId(), nEffect, TRUE))
    {
        CCrustEffect::Finish(GetId(), nEffect, FALSE);
    }
}

// PC 0x004B74B0
BOOL CCreature::IsLarge()
{
    BOOL bLarge = FALSE;

    g_pRules->Get2DArrays()->Get2DA(TWODA_APPEARANCE)->GetINTEntry(GetAppearanceType(), "LargeCreature", &bLarge);
    return bLarge;
}

// PC 0x004BC6C0
void CCreature::ResolveSound(int nSound)
{
    int nEntry = SOUNDSET_ENTRY_INVALID;

    if (!GetStatus(STATUS_SILENT))
    {
        switch (nSound)
        {
        case SOUNDSET_ENTRY_KNOCKBACK:
            if (!GetStatus(STATUS_NO_PAIN_SOUND))
                nEntry = SOUNDSET_ENTRY_KNOCKBACK;
            break;
        case SOUNDSET_ENTRY_HIT:
            if (!GetStatus(STATUS_NO_PAIN_SOUND))
                nEntry = SOUNDSET_ENTRY_HIT;
            break;
        }
    }

    SoundSource_PlaySoundSet(nEntry);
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

// PC 0x004C1EE0
BOOL CCreature::ResolveTextureReplace(int nTexture)
{
    BOOL bReplaced = FALSE;
    CAnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase && pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
    {
        if (nTexture > 0)
        {
            CExoString sTexture;
            C2DA* pTextures = g_pRules->Get2DArrays()->Get2DA(TWODA_TEXTUREREPLACE);
            EXOASSERT(pTextures);
            Vector vColor(0.0f, 0.0f, 0.0f);
            pTextures->GetCExoStringEntry(nTexture, "Texture", &sTexture);
            bReplaced = pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->SetLocalMaterial(sTexture.CStr());
            if (bReplaced && pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
            {
                bReplaced = pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->SetLocalMaterial(sTexture.CStr());
            }
            if (bReplaced && pTextures->GetFLOATEntry(nTexture, "R", &vColor.m_fX) && pTextures->GetFLOATEntry(nTexture, "G", &vColor.m_fY) && pTextures->GetFLOATEntry(nTexture, "B", &vColor.m_fZ))
            {
                IlluminationSet(vColor, TEXTURE_REPLACE_DURATION);
            }
        }
        else
        {
            pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->DeleteLocalMaterial();
            if (pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
            {
                pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->DeleteLocalMaterial();
            }
            IlluminationRestore();
        }
    }
    return bReplaced;
}

// PC 0x004B7570
void CCreature::SetTimeFactorOverall(float fFactor)
{
    m_fTimeFactor = fFactor * m_fTimeFactor;
    float fTimeFactor = m_fTimeFactor;
    m_cAI.m_fTimeFactor = fTimeFactor;
    if (!GetAnimBase())
    {
        return;
    }
    float fBaseSpeed = 1.0f;
    Gob* pBody = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    Gob* pHead = GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);
    if (pBody)
    {
        fBaseSpeed = pBody->GetBaseAnimationSpeed();
    }
    else if (pHead)
    {
        fBaseSpeed = pHead->GetBaseAnimationSpeed();
    }
    float fSpeed;
    if (fBaseSpeed > 0.0f)
    {
        fSpeed = fTimeFactor / fBaseSpeed;
    }
    else
    {
        fSpeed = fTimeFactor;
    }
    if (pBody)
    {
        pBody->SetAnimationSpeed(fSpeed);
    }
    if (pHead)
    {
        pHead->SetAnimationSpeed(fSpeed);
    }
}

// PC 0x004B7650
void CCreature::SetTimeFactorProjectiles(float fFactor)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    int nProjectiles = pCampaign->m_lProjectiles.m_nDynamicList;

    for (int i = 0; i < nProjectiles; i++)
    {
        CGameObject* pObject = pCampaign->m_lProjectiles.GetElementAt(i);
        if (pObject && pObject->AsCProjectile())
        {
            CProjectile* pProjectile = pObject->AsCProjectile();
            if (pProjectile->m_oidCreator == GetId())
            {
                float fTimeFactor = fFactor * pProjectile->m_fTimeFactor;
                pProjectile->m_fTimeFactor = fTimeFactor;

                if (pProjectile->m_pAnimBase)
                {
                    Gob* pModel = pProjectile->m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
                    if (pModel)
                    {
                        pModel->SetAnimationSpeed(fTimeFactor);
                    }
                }
            }
        }
    }
}

// PC 0x004BC760
BOOL CCreature::IsValidCombatTarget(CCreature* pTarget)
{
    BOOL bValid = TRUE;

    if (!IsActive() || !pTarget->IsActive() ||
        GetIsStunnedOrKnockedDown() ||
        pTarget->GetIsStunnedOrKnockedDown() ||
        !m_nCombatState || !pTarget->m_nCombatState)
    {
        bValid = FALSE;
    }

    if (m_cTargetingSystem.GetCombatTargetValidity(pTarget, TRUE) != TARGET_VALIDITY_VALID)
    {
        bValid = FALSE;
    }
    return bValid;
}

// PC 0x004BC7F0
void CCreature::LookAtNearestObject()
{
    CObjectId oidNearest;
    CObjectId oidObject;
    Vector vPosition;
    Vector vDelta;
    float fDistance;

    if (GetDead())
    {
        LookAt(CObjectId::INVALID_OID.m_nId, 0.0f, FALSE);
        return;
    }

    float fNearest = LOOKAT_OBJECT_DISTANCE_SQUARED;
    vPosition = m_cPositional.m_vPosition;
    if (m_nCombatState)
    {
        if (GetMainCombatTarget() != CObjectId::INVALID_OID || GetBackgroundCombatTarget() != CObjectId::INVALID_OID)
        {
            return;
        }
    }

    if (GetId() != g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId())
    {
        oidObject = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId();
        CGameObject* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer)
        {
            vDelta = vPosition - pPlayer->GetCGameObject_Positional()->m_vPosition;
            fDistance = vDelta * vDelta;
            if (fDistance < LOOKAT_OBJECT_DISTANCE_SQUARED && IsTargetInYawRange(pPlayer, FALSE))
            {
                fNearest = fDistance;
                oidNearest = oidObject;
            }
        }
    }

    if (GetId() == g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId())
    {
        oidObject = g_pAppBase->GetCampaign()->GetActiveArea()->GetNearest(vPosition, OBJECT_TYPE_CREATURE, LOOKAT_OBJECT_RANGE, 0);
    }
    else
    {
        // The nearest creature to anyone else is the creature itself
        oidObject = g_pAppBase->GetCampaign()->GetActiveArea()->GetNearest(vPosition, OBJECT_TYPE_CREATURE, LOOKAT_OBJECT_RANGE, 1);
    }
    CGameObject* pCreature = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pCreature && !pCreature->AsCCreature()->GetDead())
    {
        vDelta = vPosition - pCreature->GetCGameObject_Positional()->m_vPosition;
        fDistance = vDelta * vDelta;
        if (fDistance < fNearest && IsTargetInYawRange(pCreature, FALSE))
        {
            fNearest = fDistance;
            oidNearest = oidObject;
        }
    }

    oidObject = g_pAppBase->GetCampaign()->GetActiveArea()->GetNearest(vPosition, OBJECT_TYPE_PLACEABLE, LOOKAT_OBJECT_RANGE, 0);
    CGameObject* pPlaceable = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pPlaceable)
    {
        vDelta = vPosition - pPlaceable->GetCGameObject_Positional()->m_vPosition;
        fDistance = vDelta * vDelta;
        if (fDistance < fNearest && IsTargetInYawRange(pPlaceable, FALSE))
        {
            oidNearest = oidObject;
        }
    }

    if (oidNearest != CObjectId::INVALID_OID)
    {
        LookAt(oidNearest.m_nId, LOOKAT_OBJECT_RANGE, FALSE);
        return;
    }
    CAnimation* pAnimation = g_pAppBase->m_pAnimationSystem->GetCurrentAnimation(this);
    int nAnimation = pAnimation ? pAnimation->m_nAnimation : m_cAnimationController.m_nCurrentAnimation;
    if (nAnimation >= 0 && g_pRules->m_cAnimations.GetNoLookAt(nAnimation, NULL))
    {
        LookAt(CObjectId::INVALID_OID.m_nId, 0.0f, FALSE);
    }
}

// PC 0x004B7700
BOOL CCreature::IsTargetInYawRange(CGameObject* pTarget, BOOL bHalfRange)
{
    Vector vToTarget = pTarget->GetCGameObject_Positional()->GetPosition() - m_cPositional.m_vPosition;
    Vector vFacing = m_cPositional.m_vOrientation;

    vToTarget.m_fZ = 0.0f;
    vFacing.m_fZ = 0.0f;
    vToTarget.FastNormalize();
    vFacing.FastNormalize();

    float fDot = vFacing * vToTarget;
    float fRange = bHalfRange ? (GetLookAtYawRange() + 5.0f) * 0.5f : GetLookAtYawRange() + 5.0f;

    if (fDot < cos(fRange * DEG_TO_RAD))
    {
        return FALSE;
    }

    return TRUE;
}

// PC 0x004B77C0
void CCreature::EndLookAt()
{
    Gob* pHead = GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);
    Gob* pBody = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);

    if (pHead)
    {
        pHead->EndLookAtAnimate();
    }
    if (pBody)
    {
        pBody->EndLookAtAnimate();
    }
}

// PC 0x004B7820
BOOL CCreature::LookAt(unsigned long oidTarget, float fRange, BOOL bHalfRange)
{
    CExoString sNode;
    if (!GetAnimBase() || GetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED))
    {
        return FALSE;
    }
    Gob* pHead = GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);
    Gob* pBody = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    if (!pHead && !pBody)
    {
        return FALSE;
    }
    if (oidTarget == m_oidSelf.m_nId || oidTarget == (unsigned long)-1)
    {
        EndLookAt();
        m_oidLookAtTarget = oidTarget;
        return FALSE;
    }
    if (m_oidLookAtTarget == m_oidSelf)
    {
        return FALSE;
    }
    Vector vToCamera = g_pAppBase->GetCampaign()->GetCamera()->GetPosition() - m_cPositional.m_vPosition;
    if (vToCamera.m_fX * vToCamera.m_fX + vToCamera.m_fY * vToCamera.m_fY + vToCamera.m_fZ * vToCamera.m_fZ > LOOKAT_CAMERA_DISTANCE_SQUARED)
    {
        EndLookAt();
        return FALSE;
    }
    if (oidTarget != CObjectId::INVALID_OID.m_nId)
    {
        CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidTarget));
        if (!pTarget || !IsTargetInYawRange(pTarget, bHalfRange))
        {
            EndLookAt();
            return FALSE;
        }
    }
    if (!m_pAppearance || !m_bLookAtAllowed || oidTarget == CObjectId::INVALID_OID.m_nId)
    {
        EndLookAt();
        return FALSE;
    }
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(CObjectId(oidTarget));
    if (!pObject) { EndLookAt(); return FALSE; } if (!pObject->GetPositional())
    {
        EndLookAt();
        return FALSE;
    }
    Vector vToTarget = pObject->GetCGameObject_Positional()->GetPosition() - m_cPositional.m_vPosition;
    if (vToTarget.m_fX * vToTarget.m_fX + vToTarget.m_fY * vToTarget.m_fY + vToTarget.m_fZ * vToTarget.m_fZ > fRange * fRange)
    {
        EndLookAt();
        return FALSE;
    }
    CAnimBase* pTargetAnimBase = NULL;
    switch (pObject->m_oidSelf.GetObjectType())
    {
        case OBJECT_TYPE_CREATURE:
        case OBJECT_TYPE_PLAYERCREATURE:
            pTargetAnimBase = pObject->AsCCreature()->GetAnimBase();
            sNode = m_sLookAtNode;
            break;
        case OBJECT_TYPE_PLACEABLE:
            pTargetAnimBase = pObject->AsCArtPlaceable()->GetAnimBase();
            if (!pTargetAnimBase->GetModel(ANIMBASE_MODEL_BODY))
            {
                return FALSE;
            }
            break;
    }
    if (!pTargetAnimBase)
    {
        EndLookAt();
        return FALSE;
    }
    CAnimation* pAnimation = g_pAppBase->m_pAnimationSystem->GetCurrentAnimation(this);
    int nAnimation = pAnimation ? pAnimation->m_nAnimation : m_cAnimationController.m_nCurrentAnimation;
    if (nAnimation >= 0 && g_pRules->m_cAnimations.GetNoLookAt(nAnimation, NULL))
    {
        EndLookAt();
        return TRUE;
    }
    m_oidLookAtTarget = oidTarget;
    if (pHead)
    {
        pHead->BeginLookAtAnimate(pTargetAnimBase->GetModel(ANIMBASE_MODEL_BODY), sNode.CStr(), m_sLookAtNode.CStr(), m_fLookAtYawRange + 5.0f, m_fLookAtPitchRange, LOOKAT_BLEND_TIME, fRange);
    }
    if (pBody)
    {
        pBody->BeginLookAtAnimate(pTargetAnimBase->GetModel(ANIMBASE_MODEL_BODY), sNode.CStr(), m_sLookAtNode.CStr(), m_fLookAtYawRange + 5.0f, m_fLookAtPitchRange, LOOKAT_BLEND_TIME, fRange);
    }
    return TRUE;
}

// PC 0x004BCC00
int CCreature::ModifyDamageHealthGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fHealthDamageModifier);

    if (GetStatus(STATUS_DAMAGE_BONUS))
    {
        int nBonus = -1;
        CStatus* pStatus = m_cStatusList.GetStatus(STATUS_DAMAGE_BONUS);
        if (pStatus)
        {
            nBonus = pStatus->m_nFlag;
        }
        nModified += nBonus;
    }

    if (g_pAppBase->GetFocusCreature() == GetId())
    {
        nModified = (int)(nModified * m_cFocus.m_fDamage);
    }

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->GetGameOptions();
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (AsCPlayerCreature()->m_nBonusStyleType != -1)
        {
            CCombat* pCombat = g_pAppBase->GetCombat();
            CStyleGroup* pGroup = pCombat->m_pCombatStyles->m_cStyleTree.GetStyleGroup(GetCurrentStyle());
            if (pGroup)
            {
                int nType = pGroup->m_nType;
                if (nType == AsCPlayerCreature()->m_nBonusStyleType)
                {
                    nModified = (int)(nModified * AsCPlayerCreature()->m_fBonusStyleDamageModifier);
                }
            }
        }
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7C50
int CCreature::ModifyDamageChiGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fChiDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->GetGameOptions();
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7CE0
int CCreature::ModifyDamageFocusGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fFocusDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->GetGameOptions();
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7D70
int CCreature::ModifyDamageDrunkGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fDrunkDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->GetGameOptions();
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7E00
int CCreature::ModifyDamageEffectGiven(int nDamage)
{
    int nModified = (int)(nDamage * GetCurrentStyleDescriptor()->m_fEffectDamageModifier);

    if (AsCPlayerCreature() && nModified > 0)
    {
        CGameOptions* pOptions = g_pAppBase->GetGameOptions();
        nModified = (int)(nModified * pOptions->m_afDamageGivenModifier[pOptions->m_nCombatDifficulty]);
        if (nModified <= 1)
        {
            nModified = 1;
        }
    }

    return nModified;
}

// PC 0x004B7E90
int CCreature::GetCurrentAnimation()
{
    return m_pCombatAnimation->GetCurrentAnimationIndex();
}

// PC 0x004BCD90
float CCreature::ModifyDamageTaken(int nDamageType, float fDamage, unsigned long nEffectType, CObjectId oidCreator, BOOL bResist, BOOL bIgnoreBlock, BOOL& bBlocked)
{
    int nBlocked = 0;
    if (bResist && !m_bResistanceOverridden)
    {
        CStyleDescriptor* pStyle = m_lStyles[m_nCurrentStyleIndex];
        int nResistance = pStyle ? pStyle->GetResistances(nEffectType, oidCreator) : 0;
        fDamage = fDamage - nResistance * fDamage * PERCENT_FACTOR;
    }
    if (GetStatus(STATUS_BLOCKING))
    {
        if (AsCPlayerCreature())
        {
            g_pAppBase->GetCombat()->m_pCombatInput->FireMonitoredButtonEvent(COMBATINPUT_EVENT_BLOCK, COMBATINPUT_MOVE_BLOCK_HIT);
        }
        if (!bIgnoreBlock)
        {
            // What the block of the style takes off
            CStyleTreeStorage* pStyleTree = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree();
            int nAnimation = pStyleTree->GetStyleStorage(GetCurrentStyle())->GetMove(0)->m_nAnimation;
            if (nAnimation != -1)
            {
                CStyleTreeStorage* pStyleTree = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree();
                if (pStyleTree->GetStyleStorage(GetCurrentStyle())->m_bUseDefault)
                {
                    nAnimation += g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->m_pSharedAnimStorage->m_nNumMoves;
                }
            }
            int nReduction = 0;
            float fBlock;
            switch (nDamageType)
            {
            case CREATURE_STAT_HEALTH:
                fBlock = (float)g_pAppBase->GetCombat()->GetMoveHealthDamage(nAnimation, GetCurrentStyle());
                nReduction = (int)(fBlock * GetCurrentStyleDescriptor()->m_fHealthBlockModifier);
                break;
            case CREATURE_STAT_CHI:
                fBlock = (float)g_pAppBase->GetCombat()->GetMoveChiDamage(nAnimation, GetCurrentStyle());
                nReduction = (int)(fBlock * GetCurrentStyleDescriptor()->m_fChiBlockModifier);
                break;
            case CREATURE_STAT_FOCUS:
                fBlock = (float)g_pAppBase->GetCombat()->GetMoveFocusDamage(nAnimation, GetCurrentStyle());
                nReduction = (int)(fBlock * GetCurrentStyleDescriptor()->m_fFocusBlockModifier);
                break;
            case CREATURE_STAT_DRUNK:
                fBlock = (float)g_pAppBase->GetCombat()->GetMoveDrunkDamage(nAnimation, GetCurrentStyle());
                nReduction = (int)(fBlock * GetCurrentStyleDescriptor()->m_fDrunkBlockModifier);
                break;
            }
            nBlocked = nReduction;
        }
    }
    float fTaken;
    if (nBlocked < fDamage)
    {
        fTaken = fDamage;
        switch (nDamageType)
        {
        case CREATURE_STAT_DRUNK:
            if (m_fDrunk - fDamage < 0.0f)
            {
                fTaken = m_fDrunk;
            }
            break;
        case CREATURE_STAT_CHI:
            if (m_fChi - fDamage < 0.0f)
            {
                fTaken = m_fChi;
            }
            break;
        }
    }
    else
    {
        bBlocked = TRUE;
        fTaken = 0.0f;
    }
    if (fTaken > 0.0f && AsCPlayerCreature())
    {
        fTaken = AsCPlayerCreature()->GetAmulet().AdjustDamage(fTaken, nDamageType);
        fTaken *= g_pAppBase->GetGameOptions()->m_afDamageTakenModifier[g_pAppBase->GetGameOptions()->m_nCombatDifficulty];
        fTaken = max(fTaken, 1.0f);
    }
    return fTaken;
}

// Dead code: not in the PC executable
float CCreature::ModifyHealthUsed(int nAmount)
{
    return nAmount * GetCurrentStyleDescriptor()->m_fHealthMod;
}

// Dead code: not in the PC executable
float CCreature::ModifyChiUsed(int nAmount)
{
    return nAmount * GetCurrentStyleDescriptor()->m_fChiMod;
}

// Dead code: not in the PC executable
float CCreature::ModifyFocusUsed(int nAmount)
{
    return nAmount * GetCurrentStyleDescriptor()->m_fFocusMod;
}

// Dead code: not in the PC executable
float CCreature::ModifyDrunkUsed(int nAmount)
{
    return nAmount * GetCurrentStyleDescriptor()->m_fDrunkMod;
}

// PC 0x004CEB00
void CCreature::SurrenderToEnemies()
{
    CancelCombat(FALSE);
    ClearAllEffects();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && m_oidSelf != pPlayer->m_oidSelf && g_pRules)
    {
        int nPlayerFaction = pPlayer->GetCGameObject_AI()->GetFaction();
        int nFaction = GetCGameObject_AI()->GetFaction();
        if (g_pRules->m_cFactions.GetReputation(nFaction, nPlayerFaction) <= REPUTATION_NEUTRAL)
        {
            pPlayer->CancelCombat(FALSE);
            pPlayer->ClearAllEffects();
        }
    }
    if (GetCGameObject_AI())
    {
        GetCGameObject_AI()->SetFaction(FACTION_SURRENDERED);
    }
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

// PC 0x004BD1C0
int CCreature::GetCurrentStyle()
{
    if (m_nCurrentStyleIndex < 0)
    {
        m_nCurrentStyleIndex = 0;
    }

    EXOASSERTMSG(m_lStyles.num > 0, "This creature knows no styles.");
    return m_lStyles[m_nCurrentStyleIndex]->m_nStyle;
}

// Dead code: not in the PC executable
int CCreature::GetCurrentStyleAnimation()
{
    return m_pCombatAnimation->GetCurrentAnimationIndex() + 1 - g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetSharedAnimStorage()->GetNumMoves();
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

// PC 0x004BD240
unsigned char CCreature::GetCurrentStyleLevel()
{
    if (m_nCurrentStyleIndex < 0)
    {
        m_nCurrentStyleIndex = 0;
    }

    EXOASSERTMSG(m_lStyles.num > 0, "This creature knows no styles.");
    return m_lStyles[m_nCurrentStyleIndex]->m_nLevel;
}

// PC 0x004BD2C0
BOOL CCreature::GetHasStyle(int nStyle)
{
    for (int i = 0; i < m_lStyles.num; i++)
    {
        if (m_lStyles[i]->IsValid() && m_lStyles[i]->m_nStyle == nStyle)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// PC 0x004CD300
void CCreature::CancelCombat(BOOL bForce)
{
    g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("AMF: %x CANCELLING COMBAT\n", m_oidSelf.m_nId);
    ClearAllActions();
    if (GetCombatState())
    {
        if (AsCPlayerCreature())
        {
            g_pAppBase->DeactivateCombatMode(CObjectId::INVALID_ID);
        }
        else
        {
            EndCombatMode(FALSE);
        }
    }
    SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
}

// PC 0x004BD360
int CCreature::GetStyleIndex(int nStyle)
{
    for (int i = 0; i < m_lStyles.num; i++)
    {
        if (m_lStyles[i]->IsValid() && m_lStyles[i]->m_nStyle == nStyle)
        {
            return i;
        }
    }

    return -1;
}

// PC 0x004BD400
int CCreature::GetStyle(int nIndex)
{
    if (nIndex < m_lStyles.num && m_lStyles[nIndex]->IsValid())
    {
        return m_lStyles[nIndex]->m_nStyle;
    }

    return -1;
}

// PC 0x004C21E0
int CCreature::ResolveTransformation(int nStyle, BOOL bStyleOnly)
{
    int nTransformation = 0;
    int nResult = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "Transformation", &nTransformation);
    if (bStyleOnly)
    {
        return nTransformation;
    }

    if (GetStatus(STATUS_TRANSFORMED) && nTransformation == 0 &&
        m_cTransformations.GetCurrentTransformation())
    {
        CTransformation* pTransformation = m_cTransformations.GetCurrentTransformation()->AsCTransformation();
        if (pTransformation)
        {
            nTransformation = pTransformation->m_nTransformation;
            if (!GetStatus(STATUS_TRANSFORMING))
            {
                SetStatus(STATUS_TRANSFORMING, TRUE, 2, 2.0f);
            }
        }
    }

    if (nTransformation > 0 && !GetStatus(STATUS_NO_TRANSFORMATION))
    {
        nResult = nTransformation;
    }
    return nResult;
}

// PC 0x004BD490
BOOL CCreature::CanAffordStyleSwitch(int nStyle, BOOL bForce)
{
    BOOL bAffordable = TRUE;
    int nCost = 0;
    int nRequired = GetRequirementForStyle(nStyle, TRUE, &nCost);
    nCost = (int)m_fChi;
    if (nCost < nRequired)
    {
        bAffordable = FALSE;
    }
    return bAffordable;
}

// PC 0x004B7EA0
int CCreature::GetRequirementForStyle(int nStyle, int nStat, int* pNoStat)
{
    int nCondition = 0;
    int nStyleCost = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "StyleCost", &nStyleCost);
    if (nStyleCost > 0)
    {
        C2DA* pStyleCost = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLECOST);
        nStyle = 0;
        pStyleCost->GetINTEntry(nStyleCost, "Stat", &nStyle);
        if (nStyle == nStat)
        {
            pStyleCost->GetINTEntry(nStyleCost, "Condition", &nCondition);
            if (pNoStat)
            {
                pStyleCost->GetINTEntry(nStyleCost, "NoStat", pNoStat);
            }
        }
    }

    return nCondition;
}

// Dead code: not in the PC executable
void CCreature::AcquireSpirit(int nItem, int nCount, BOOL bSilent)
{
}

void CCreature::AcquirePlotItem(int nItem, int nCount, BOOL bSilent)
{
    GetCGameObject_Inventory()->AddItem(nItem, nCount, FALSE);
}

// Dead code: not in the PC executable
void CCreature::AcquireJade(int nItem, int nCount, BOOL bSilent)
{
}

// PC 0x004BD4F0
BOOL CCreature::StartStyleSwitch(unsigned long nStyle, BOOL bInstant, BOOL bForce)
{
    if (AsCPlayerCreature())
    {
        AurPostString("StartStyleSwitch", 10, 5, 3.0f);
    }
    if ((GetStatus(STATUS_NO_TRANSFORMATION) && !bInstant) || GetStatus(STATUS_STAY_TRANSFORMED))
    {
        return TRUE;
    }

    int nIndex = 0;
    while (nIndex < m_lStyles.num)
    {
        if (m_lStyles[nIndex]->m_nStyle == nStyle)
        {
            break;
        }
        nIndex++;
    }

    if (nIndex == m_nCurrentStyleIndex)
    {
        if (g_pAppBase->GetGamePaused())
        {
            m_pCombatAnimation->CancelPendingStyleSwitches();
        }
        if (m_nCombatState && m_nTemporaryStyleDuration > 0)
        {
            int nAdded = m_lStyles[m_nCurrentStyleIndex]->m_nDuration - m_nTemporaryStyleDuration;
            m_nTemporaryStyleDuration = m_lStyles[m_nCurrentStyleIndex]->m_nDuration;
            if (nAdded > 0 && g_pAppBase->GetGuiManager()->GetPanel(PANEL_IMPROV_WEAPON))
            {
                ((CPanelImprovWeapon*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IMPROV_WEAPON))->ModValue(nAdded);
            }
        }
        return FALSE;
    }
    if (nIndex != m_lStyles.num)
    {
        if (m_nCombatState)
        {
            CCombatAnimationElement cElement;
            cElement.m_nType = COMBAT_ANIMATION_TYPE_STYLE_SWITCH;
            cElement.m_nAnimation = 2;
            cElement.m_nStyle = m_lStyles[nIndex]->m_nStyle;
            cElement.m_nStyleLevel = m_lStyles[nIndex]->m_nLevel;
            cElement.m_nMove = nIndex;
            m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
        }
        else
        {
            if (m_lStyles[nIndex]->m_nDuration > 0)
            {
                m_lStyles[nIndex]->Invalidate();
                return FALSE;
            }
            m_nPreviousStyle = m_lStyles[m_nCurrentStyleIndex]->m_nStyle;
            m_nCurrentStyleIndex = nIndex;
        }
        m_bForceStyleSwitch = bForce;
        return TRUE;
    }
    return FALSE;
}

//
// PC 0x004CA550
void CCreature::StyleSwitchProgression(int nIndex, unsigned long nStyle, BOOL bForce)
{
    if (nIndex != m_nCurrentStyleIndex)
    {
        if (nIndex != m_nCurrentStyleIndex && m_nTemporaryStyleDuration == 0)
        {
            m_nPreviousStyle = m_lStyles[m_nCurrentStyleIndex]->m_nStyle;
        }
        if (m_nCurrentStyleIndex >= 0 && m_lStyles[m_nCurrentStyleIndex]->IsValid())
        {
            float fUsage = (g_pAppBase->GetWorldTimer()->GetSnapshotTime() - m_nStyleStartTime) * 0.000001f;
            m_lStyles[m_nCurrentStyleIndex]->m_fUsage += fUsage;
        }
    }
    if (m_nTemporaryStyleDuration != 0)
    {
        RemoveTemporaryStyle(m_nCurrentStyleIndex);
    }
    m_nStyleStartTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();

    CTemporaryStyle* pTransformation = m_cTransformations.GetCurrentTransformation();
    if (pTransformation && !GetStatus(STATUS_TRANSFORMING))
    {
        GetCGameObject_Effects()->RemoveEffectById(pTransformation->GetEffectId(), FALSE);
    }

    int nTransformation = ResolveTransformation(nStyle, FALSE);
    if (nTransformation > 0)
    {
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_TRANSFORMATION, nTransformation);
        pEffect->SetInteger(1, nStyle);
        pEffect->SetInteger(2, GetCurrentStyle());
        ApplyEffect(pEffect, FALSE, FALSE);
    }
    m_nTemporaryStyleDuration = m_lStyles[nIndex]->m_nDuration;
    m_bTemporaryStyle = m_nTemporaryStyleDuration != 0;
}

// PC 0x004BD720
BOOL CCreature::FinishStyleSwitch(unsigned long nStyle)
{
    int nIndex;
    for (nIndex = 0; nIndex < m_lStyles.GetSize(); nIndex++)
    {
        if (m_lStyles[nIndex]->m_nStyle == nStyle)
        {
            break;
        }
    }

    if (AsCPlayerCreature() && g_pAppBase->GetGuiManager()->GetCombatStyleSelector())
    {
        CObjectStorage* pStorage = g_pAppBase->GetCampaign();
        unsigned long nArea = g_pAppBase->GetCampaign()->GetActiveArea()->GetId().GetIndex();
        int nCreature = 0;
        g_pAppBase->GetGuiManager()->GetCombatStyleSelector()->SetToStyleId(m_lStyles[nIndex]->m_nStyle, TRUE);
        CCreature* pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, 0);
        while (pCreature)
        {
            if (pCreature != this && IsValidCombatTarget(pCreature))
            {
                GetCombatAI()->m_bStatusChanged = TRUE;
            }
            nCreature++;
            pCreature = (CCreature*)pStorage->GetElementAt(nArea, OBJECT_TYPE_CREATURE, nCreature);
        }
        if (m_nCombatState)
        {
            m_pCombatAI->SetCreatureVariables(GetId(), GetMainCombatTarget(), TRUE);
            m_pCombatAI->SetDamageRanges();
        }
        return TRUE;
    }

    m_pCombatAI->Initialize(GetId());
    return FALSE;
}

// PC 0x004C2340
BOOL CCreature::IsStuntModelValid(const CExoString& sStuntModel, CAurObject* pObject, BOOL bReport)
{
    Model* pModel = FindModel(sStuntModel.CStr());
    BOOL bValid = FALSE;
    if (pModel)
    {
        Model* pSupermodel = pModel->m_pSupermodel;
        Model* pObjectSupermodel = ((Gob*)pObject)->m_pModel->m_pSupermodel;
        while (pObjectSupermodel)
        {
            if (pSupermodel == pObjectSupermodel)
            {
                bValid = TRUE;
                break;
            }
            pObjectSupermodel = pObjectSupermodel->m_pSupermodel;
        }

        if (!bValid)
        {
            if (!GetStatus(STATUS_NO_TRANSFORMATION))
            {
                SetStatus(STATUS_STUNT_MODEL_LOADED, FALSE, -1, 2.0f);
            }

            if (bReport)
            {
                AurPostString("**********************************************************************", 3, 4, 10.0f);
                AurPostString("**********************************************************************", 3, 5, 10.0f);
                CExoString sMessage;
                sMessage.Format("HEAD %s loading stunt model %s. Supermodels don't match", m_sTag.CStr(), sStuntModel.CStr());
                AurPostString(sMessage.CStr(), 3, 6, 10.0f);
                g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat(sMessage.CStr());
                AurPostString("**********************************************************************", 3, 7, 10.0f);
                AurPostString("**********************************************************************", 3, 8, 10.0f);
            }
        }

        return bValid;
    }
    return FALSE;
}

// PC 0x004C24D0
void CCreature::AddStyle(int nStyle, unsigned char nLevel)
{
    for (int i = 0; i < m_lStyles.GetSize(); i++)
    {
        if ((m_lStyles[i]->IsValid() ? m_lStyles[i]->m_nStyle : m_lStyles[i]->m_nStyle & ~STYLE_FLAG_INVALID) == nStyle)
        {
            if (!m_lStyles[i]->IsValid())
            {
                m_lStyles[i]->Init(nStyle, nLevel, 0, GetAppearanceType());
            }
            return;
        }
    }
    m_lStyles.Add(new CStyleDescriptor);
    m_lStyles[m_lStyles.num - 1]->Init(nStyle, nLevel, 0, GetAppearanceType());
}

// PC 0x004BD8E0
void CCreature::RemoveStyle(int nStyle)
{
    for (int i = 0; i < m_lStyles.num; i++)
    {
        if (m_lStyles[i]->m_nStyle == nStyle)
        {
            if (m_nCurrentStyleIndex == i)
            {
                int nPrevious = GetStyleIndex(m_nPreviousStyle);
                if (nPrevious != m_nCurrentStyleIndex && nPrevious != -1 && m_lStyles[nPrevious]->IsValid())
                {
                    m_nCurrentStyleIndex = nPrevious;
                }
                else
                {
                    m_nCurrentStyleIndex = 0;
                }
            }
            m_lStyles[i]->Invalidate();
        }
    }

    if (AsCPlayerCreature())
    {
        CPlayerCreature* pPlayer = AsCPlayerCreature();
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            if (pPlayer->m_cStyleMapping.m_anStyle[nSlot] == nStyle)
            {
                pPlayer->m_cStyleMapping.m_anStyle[nSlot] = -1;
            }
        }
        if (g_pAppBase->GetGuiManager()->GetCombatStyleSelector())
        {
            g_pAppBase->GetGuiManager()->GetCombatStyleSelector()->SetupIcons(TRUE);
        }
    }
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

// PC 0x004BDAC0
void CCreature::SetCurrentStyleLevel(unsigned char nLevel)
{
    if (m_nCurrentStyleIndex < 0)
    {
        m_nCurrentStyleIndex = 0;
    }

    EXOASSERTMSG(m_lStyles.num > 0, "This creature knows no styles.");
    m_lStyles[m_nCurrentStyleIndex]->m_nLevel = nLevel;

    if (!AsCPlayerCreature() && m_nCombatState)
    {
        m_pCombatAI->Initialize(GetId());
    }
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

// PC 0x004C6820
inline CStyleDescriptor* CCreature::GetCurrentStyleDescriptor()
{
    EXOASSERTMSG(m_lStyles.num > 0, "This creature knows no styles.");
    return m_lStyles[m_nCurrentStyleIndex];
}

// PC 0x004BDB70
void CCreature::SetCurrentStyle(int nStyle)
{
    for (int i = 0; i < m_lStyles.num; i++)
    {
        if (m_lStyles[i]->m_nStyle == nStyle)
        {
            m_nCurrentStyleIndex = i;
            return;
        }
    }
}

// PC 0x004BDBE0
int CCreature::GetNumValidStyles()
{
    int nNumStyles = m_lStyles.num;
    int nValid = 0;

    for (int i = 0; i < nNumStyles; i++)
    {
        if (m_lStyles[i]->IsValid())
        {
            nValid++;
        }
    }

    return nValid;
}

// PC 0x004B8030
void CCreature::DisableCreatureCombatAI(BOOL bDisable)
{
    m_bDisableCombatAI = bDisable;

    if (m_nCombatState && bDisable)
    {
        m_pCombatAI->StopBlocking();
        m_pCombatAI->Reset();
        m_pCombatAnimation->PlayReadyAnimation(-1.0f);
    }
    else if (m_nCombatState && !bDisable)
    {
        m_pCombatAI->Initialize(GetId());
    }
}

// PC 0x004B80A0
void CCreature::DisableCreatureCombatAIFromScripting(BOOL bDisable)
{
    m_bDisableCombatAIFromScripting = bDisable;

    if (m_nCombatState && bDisable)
    {
        m_pCombatAI->StopBlocking();
        m_pCombatAI->Reset();
        m_pCombatAnimation->PlayReadyAnimation(-1.0f);
    }
    else if (m_nCombatState && !bDisable)
    {
        m_pCombatAI->Initialize(GetId());
    }
}

// PC 0x004CD3A0
void CCreature::DoCombatAI()
{
    if (!m_pAppearance || GetIsStunnedOrKnockedDown())
    {
        return;
    }
    int nCutsceneMove = m_nCutsceneMove;
    if (nCutsceneMove != -1)
    {
        CCutsceneStyleMove* pMove = g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->GetCutsceneMove(nCutsceneMove);
        if (pMove && pMove->m_bWaiting)
        {
            if (!m_pCombatAnimation->IsAnimationPlaying() && GetCGameObject_AI()->GetCurrentActionId() == 0 && !GetStatus(STATUS_DAMAGE_REACTION_LARGE) && !m_bCombatAITargetted)
            {
                pMove->m_bWaiting = FALSE;
                g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->ExecuteNextCutsceneMove(nCutsceneMove, TRUE);
            }
        }
        else if (!GetCombatAnimation()->IsAnimationPlaying())
        {
            g_pAppBase->GetCombat()->GetCutsceneMoveSystem()->RemoveCutsceneMove(nCutsceneMove, TRUE, TRUE);
        }
        return;
    }
    if (!m_bDisableCombatAI && !m_bDisableCombatAIFromScripting && GetAIActive() && m_nCombatModeRound < 1 && !AsCPlayerCreature() && !GetStatus(STATUS_POISON_HELPLESS))
    {
        if (GetIsSelectedHenchman())
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            if (pPlayer->GetHenchmanFollowPlayer(pPlayer->m_nCurrentHenchman))
            {
                return;
            }
        }
        CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(GetMainCombatTarget());
        CCreature* pBackground = g_pAppBase->GetCampaign()->GetCreature(GetBackgroundCombatTarget());
        if (SetCombatForceAnimate(pTarget, pBackground))
        {
            if (pTarget)
            {
                if (pTarget->GetIsStunnedOrKnockedDown())
                {
                    m_pCombatAnimation->PlayReadyAnimation(-1.0f);
                }
                else
                {
                    DoTargettedCombatAI(pTarget);
                }
            }
            else if (pBackground)
            {
                if (pBackground->GetIsStunnedOrKnockedDown())
                {
                    m_pCombatAnimation->PlayReadyAnimation(-1.0f);
                }
                else
                {
                    DoBackgroundCombatAI(pBackground);
                }
            }
            else
            {
                DoNonTargetAI();
            }
        }
    }
    else if (m_bDisableCombatAI || m_bDisableCombatAIFromScripting)
    {
        if (m_pCombatAnimation->m_nNeutralAnimation != -1 && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
        {
            m_pCombatAnimation->PlayReadyAnimation(-1.0f);
        }
    }
}

// PC 0x004CA760
void CCreature::DoTargettedCombatAI(CCreature* pTarget)
{
    if (pTarget)
    {
        m_pCombatAI->SetCreatureVariables(GetId(), pTarget->GetId(), TRUE);
        m_pCombatAI->HandleReflexiveTargetCombat();
        if (m_nCombatModeState == 1 || (GetStatus(STATUS_BLOCKING) == TRUE && m_nCombatModeState == 0))
        {
            m_pCombatAI->StopBlocking();
        }
        if (m_nCombatModeTarget == 1 || (GetStatus(STATUS_HEALING) && m_nCombatModeTarget == 0))
        {
            m_nCombatModeTarget = 0;
            SetStatus(STATUS_HEALING, FALSE, (unsigned int)-1, 2.0f);
        }
        if (m_nCombatModeTimer == 1 || (m_pCombatAI->m_nCombatAIState == COMBATAI_STATE_IDLE && m_nCombatModeTimer == 0))
        {
            m_nCombatModeTimer = 0;
            if (!m_pCombatAI->IAmBeingDamaged())
            {
                m_pCombatAnimation->Reset(FALSE, FALSE);
            }
        }
        if (m_nCombatModeState > 1 && GetStatus(STATUS_BLOCKING))
        {
            ReorientToCombatTarget(pTarget, TRUE, FALSE);
            m_nCombatModeState--;
        }
        if (m_nCombatModeTarget > 1 && GetStatus(STATUS_HEALING))
        {
            m_nCombatModeTarget--;
        }
        if (m_nCombatModeTimer > 1 && m_pCombatAI->m_nCombatAIState == COMBATAI_STATE_IDLE)
        {
            ReorientToCombatTarget(pTarget, TRUE, FALSE);
            m_nCombatModeTimer--;
        }
        m_pCombatAI->m_pCombatQueue->SendNextElementToCombatAnimationSystem(this);
    }
}

// PC 0x004CA8F0
void CCreature::DoBackgroundCombatAI(CCreature* pTarget)
{
    if (pTarget)
    {
        m_pCombatAI->SetCreatureVariables(GetId(), pTarget->GetId(), FALSE);
        m_pCombatAI->HandleReflexiveBGCombat();
        if (m_nCombatModeState == 1 || (GetStatus(STATUS_BLOCKING) == TRUE && m_nCombatModeState == 0))
        {
            m_pCombatAI->StopBlocking();
        }
        if (m_nCombatModeTimer == 1 || (m_pCombatAI->m_nCombatAIState == COMBATAI_STATE_IDLE && m_nCombatModeTimer == 0))
        {
            m_nCombatModeTimer = 0;
            m_pCombatAnimation->Reset(FALSE, FALSE);
        }
        if (m_nCombatModeState > 1 && GetStatus(STATUS_BLOCKING))
        {
            ReorientToCombatTarget(pTarget, FALSE, FALSE);
            m_nCombatModeState--;
        }
        if (m_nCombatModeTimer > 1 && m_pCombatAI->m_nCombatAIState == COMBATAI_STATE_IDLE)
        {
            ReorientToCombatTarget(pTarget, TRUE, FALSE);
            m_nCombatModeTimer--;
        }
    }
}

// PC 0x004CAA00
void CCreature::DoNonTargetAI()
{
    m_pCombatAI->SetCreatureVariables(GetId(), CObjectId::INVALID_OID, FALSE);
    m_pCombatAI->HandleReflexiveNonTargetCombat();
    if (!m_pCombatAI->GetIsMoving(TRUE))
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer)
        {
            if (GetStatus(STATUS_FACE_PLAYER))
            {
                ReorientToCombatTarget(pPlayer, TRUE, TRUE);
                m_pCombatAnimation->PlayReadyAnimation(-1.0f);
                return;
            }
            CObjectId oidTarget = pPlayer->m_cTargetingSystem.GetMainCombatTarget();
            CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
            if (pTarget)
            {
                ReorientToCombatTarget(pTarget, TRUE, FALSE);
            }
        }
    }
}

// PC 0x004BDC40
BOOL CCreature::UpdateCombatPosition(float fDeltaTime)
{
    if (AsCPlayerCreature() && !m_bCombatAITargetted)
    {
        return FALSE;
    }

    if (GetIsStunnedOrKnockedDown() || !m_pAppearance)
    {
        return FALSE;
    }

    if ((m_bDisableCombatAI || m_bDisableCombatAIFromScripting || !GetCGameObject_AI() || !GetCGameObject_AI()->m_bAIActive) && !m_bCombatAITargetted)
    {
        return FALSE;
    }

    m_pCombatAI->UpdateCombatPosition(fDeltaTime);
    return TRUE;
}

// PC 0x004BDCE0
BOOL CCreature::SameCombatArea(CCreature* pCreature)
{
    if (pCreature != NULL)
    {
        for (int i = 0; i < GetTriggerList()->m_lTriggers.GetSize(); i++)
        {
            for (int j = 0; j < pCreature->m_pTriggerList->m_lTriggers.GetSize(); j++)
            {
                CObjectId oidTrigger = GetTriggerList()->GetTriggerAtIndex(i);
                CObjectId oidOther = pCreature->m_pTriggerList->GetTriggerAtIndex(j);
                if (oidTrigger == oidOther)
                {
                    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidOther);
                    if (pObject && pObject->AsCTrigger() && pObject->AsCTrigger()->GetCombatAreaInfo() &&
                        pObject->AsCTrigger()->GetCombatAreaInfo()->m_bActive)
                    {
                        return TRUE;
                    }
                }
            }
        }
    }

    return FALSE;
}

// PC 0x004BDDE0
BOOL CCreature::SameCombatArea(CObjectId oidObject)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject == NULL)
    {
        return FALSE;
    }

    if (pObject->AsCCreature())
    {
        return SameCombatArea(pObject->AsCCreature());
    }

    if (pObject->AsCArtPlaceable())
    {
        for (int i = 0; i < GetTriggerList()->m_lTriggers.num; i++)
        {
            for (int j = 0; j < ((CArtPlaceable*)pObject)->m_pTriggerList->m_lTriggers.num; j++)
            {
                CTriggerList* pTriggerList = m_pTriggerList;
                CTriggerList* pOtherList = ((CArtPlaceable*)pObject)->m_pTriggerList;
                if (pTriggerList->GetTriggerAtIndex(i) == pOtherList->GetTriggerAtIndex(j))
                {
                    return TRUE;
                }
            }
        }
    }

    return FALSE;
}

// PC 0x004B8110
float CCreature::GetCombatProbabilities(int nProbability)
{
    float fProbability = 0.0f;
    if (nProbability >= 0 && nProbability < COMBAT_PROBABILITY_NUM)
    {
        fProbability = m_pCombatProbabilities[nProbability];
    }
    return fProbability;
}

// PC 0x004B8130
void CCreature::SetCombatProbabilities(float* pProbabilities)
{
    m_pCombatProbabilities[COMBAT_PROBABILITY_ATTACK] = pProbabilities[COMBAT_PROBABILITY_ATTACK];
    m_pCombatProbabilities[COMBAT_PROBABILITY_BLOCK] = pProbabilities[COMBAT_PROBABILITY_BLOCK];
    m_pCombatProbabilities[COMBAT_PROBABILITY_HEAL] = pProbabilities[COMBAT_PROBABILITY_HEAL];
    m_pCombatProbabilities[COMBAT_PROBABILITY_MOVE] = pProbabilities[COMBAT_PROBABILITY_MOVE];
    m_pCombatProbabilities[COMBAT_PROBABILITY_SWITCH] = pProbabilities[COMBAT_PROBABILITY_SWITCH];
    m_pCombatProbabilities[COMBAT_PROBABILITY_IDLE] = pProbabilities[COMBAT_PROBABILITY_IDLE];
}

// PC 0x004B8170
int CCreature::CompAurPart(const void* pFirst, const void* pSecond)
{
    CAurPart* pPart1 = *(CAurPart**)pFirst;
    CAurPart* pPart2 = *(CAurPart**)pSecond;

    char* szName1 = pPart1->Name();
    char* szName2 = pPart2->Name();

    int nIndex1 = atoi(szName1 + 8);
    int nIndex2 = atoi(szName2 + 8);

    return nIndex1 - nIndex2;
}

// PC 0x004C2720
void CCreature::ReorientToCombatTarget(CGameObject* pTarget, BOOL bSetOrientation, BOOL bInstant)
{
    int nStyle = GetCurrentStyle();
    int nAnimation = m_pCombatAnimation->GetCurrentAnimationIndex();
    if (nStyle == STYLE_WITHOUT_REORIENT && (nAnimation == 200 || nAnimation == 201 || nAnimation == 202))
    {
        return;
    }
    if (GetDead() || GetStatus(STATUS_HELPLESS) || GetStatus(STATUS_POISON_HELPLESS) || GetStatus(STATUS_DAMAGE_REACTION_LARGE) || GetStatus(STATUS_EVASION))
    {
        return;
    }
    int nAction = GetCGameObject_AI()->GetCurrentActionId();
    if (nAction == ACTION_PUSHBACKTOPOINT || nAction == ACTION_MOVETOPOINT)
    {
        return;
    }
    if (AsCPlayerCreature())
    {
        if (GetStatus(STATUS_FORWARD_RUN))
        {
            return;
        }
        g_fTimeInCombatDirectionForward = g_fCombatRunDelay;
    }
    if (!pTarget)
    {
        if (GetMainCombatTarget() != CObjectId::INVALID_OID)
        {
            pTarget = g_pAppBase->GetCampaign()->GetGameObject(GetMainCombatTarget());
        }
        else
        {
            if (GetBackgroundCombatTarget() == CObjectId::INVALID_OID)
            {
                return;
            }
            pTarget = g_pAppBase->GetCampaign()->GetGameObject(GetBackgroundCombatTarget());
        }
    }
    m_pCombatAnimation->IsAnimationPlaying();
    Vector vDirection;
    vDirection = pTarget->GetPosition() - m_cPositional.m_vPosition;
    CPlayerCreature* pPlayer;
    float fChance;
    if (!AsCPlayerCreature() && pTarget->GetId() == (pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature())->GetId() &&
        m_pCombatAI->m_bInitial && pPlayer->GetStatus(STATUS_EVASION, 1) &&
        !GetCombatAI()->ThrowCoin(fChance = (int)g_pAppBase->GetGameOptions()->m_nCombatDifficulty * 20.0f + 30.0f))
    {
        OutputDebugStringA("Reorientation prevented\n");
    }
    else if (bSetOrientation)
    {
        SetOrientation(vDirection, bInstant, FALSE, 360.0f);
    }
}

// PC 0x004BDED0
BOOL CCreature::LipSync(CLIP** ppLip, CBIP** ppBip)
{
    if (!*ppLip && !*ppBip)
    {
        return FALSE;
    }
    int nVisemes = *ppLip ? (*ppLip)->GetNumVisemes() : (*ppBip)->GetNumVisemes();
    float fVisemes = (float)(unsigned int)nVisemes;
    float fLength = fVisemes * LIPSYNC_VISEME_TIME;
    float* pfWeights = new float[nVisemes];
    float* pfTimes = new float[nVisemes];
    BOOL bResult = FALSE;
    for (int i = 0; i < nVisemes; i++)
    {
        pfWeights[i] = (float)((double)i / fVisemes);
    }
    pfWeights[nVisemes - 1] = 1.0f;
    StopLipSync();
    if (GetAnimBase())
    {
        float* pfHeadMoves = *ppLip ? (*ppLip)->m_pHeadMoves : (*ppBip)->m_pHeadMoves;
        unsigned char* pnVisemes = *ppLip ? (*ppLip)->m_pVisemes : (*ppBip)->m_pVisemes;
        bResult = GetAnimBase()->SetAnimationVisemes(pfWeights, pnVisemes, pfHeadMoves, nVisemes, fLength, GetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED));
    }
    if (pfWeights)
    {
        delete[] pfWeights;
    }
    if (pfTimes)
    {
        delete[] pfTimes;
    }
    return bResult;
}

// PC 0x004B81B0
BOOL CCreature::StopLipSync()
{
    if (GetAnimBase())
    {
        return GetAnimBase()->SetAnimationVisemes(NULL, NULL, NULL, 0, 0.0f, FALSE);
    }

    return FALSE;
}

// PC 0x004B81F0
BOOL CCreature::GetStatus(unsigned short nStatus)
{
    return m_cStatusList.HasStatus(nStatus);
}

// PC 0x004B8200
BOOL CCreature::GetStatus(unsigned short nStatus, unsigned long nReason)
{
    return m_cStatusList.HasStatus(nStatus, nReason);
}

// PC 0x004B8210
int CCreature::GetStatusFlag(unsigned short nStatus)
{
    int nFlag = -1;

    CStatus* pStatus = m_cStatusList.GetStatus(nStatus);
    if (pStatus)
    {
        nFlag = pStatus->m_nFlag;
    }

    return nFlag;
}

// PC 0x004B8240
void CCreature::SetAggressivenessValue(unsigned short nAggressiveness)
{
    if (nAggressiveness > 9)
    {
        m_nAggressiveness = 9;
    }
    else
    {
        m_nAggressiveness = nAggressiveness;
    }

    m_pCombatAI->m_nAggressiveness = m_nAggressiveness;
}

// PC 0x004C2970
void CCreature::StartCharging()
{
    if (GetStatus(STATUS_CHARGING) != TRUE)
    {
        m_fChiCharge = 0.0f;
        m_nChiChargeFrames = 0;
        SetStatus(STATUS_CHARGING, TRUE, (unsigned int)-1, 2.0f);
    }

    SoundSource_PlayOneShotCue("CHIPowerUp", (unsigned long)-1);
}

// PC 0x004C2A60
void CCreature::StopCharging()
{
    SetStatus(STATUS_CHARGING, FALSE, (unsigned long)-1, 2.0f);
}

// PC 0x004C2A80
int CCreature::GetEffectResistance(unsigned long nEffectType, int bIgnoreBlock, unsigned long oidCreator, int& bBlocked)
{
    int nResistances = 0;
    bBlocked = FALSE;
    if (m_nCurrentStyleIndex >= 0)
    {
        nResistances = m_lStyles[m_nCurrentStyleIndex]->GetResistances(nEffectType, oidCreator);
    }

    if (GetStatus(STATUS_BLOCKING) && !bIgnoreBlock)
    {
        if (AsCPlayerCreature())
        {
            g_pAppBase->GetCombat()->m_pCombatInput->FireMonitoredButtonEvent(COMBATINPUT_EVENT_BLOCK, COMBATINPUT_MOVE_BLOCK_HIT);
        }
        int nAnimation = GetCombatAnimation()->GetCurrentAnimationIndex();
        float fModifier = GetCurrentStyleDescriptor()->m_fEffectBlockModifier;
        CCombat* pCombat = g_pAppBase->GetCombat();
        int nBlock = pCombat->GetMoveEnergyDamage(nAnimation, GetCurrentStyle());
        nResistances += (int)(nBlock * fModifier);

        int nDamageType;
        int nDamageAnimation;
        ResolveDamageAnimation(0, 0, FALSE, 0, &nDamageType, &nDamageAnimation);
        m_pCombatAnimation->PlayDamageAnimation(nDamageAnimation, nDamageType, FALSE, FALSE);
        bBlocked = TRUE;
    }

    return nResistances;
}

// PC 0x004BE030
void CCreature::SetStatus(unsigned short nStatus, BOOL bSet, unsigned long nFlag, float fDuration)
{
    unsigned int nFloatyElement = (unsigned int)-1;
    BOOL bFlag = FALSE;
    if (nFlag != (unsigned int)-1)
    {
        bFlag = TRUE;
    }

    if (bSet)
    {
        if (!GetStatus(nStatus) || (bFlag && !GetStatus(nStatus, nFlag)))
        {
            STRREF nStrRef = 0;
            if (nStatus == STATUS_HEALING)
            {
                nStrRef = TLK_STRREF_HEALING;
            }
            if (nStrRef != 0)
            {
                STR_RES strRes;
                g_pExoBase->GetTlkTable()->Fetch(nStrRef, strRes, 0, FALSE, TRUE);
                CExoString sText = strRes.m_sString;
                if (m_bDisplayStatusFloaties)
                {
                    nFloatyElement = CFloatyManager().CreateFloatyTextManaged(this, FLOATY_TYPE_STATUS, nStrRef);
                }
            }

            m_cStatusList.AddStatus(nStatus, nFloatyElement, nFlag, FALSE);
            if (nStatus != STATUS_DAMAGE_REACTION && nStatus != STATUS_SCRIPTED_MOVE_HOLD && nStatus != STATUS_BLOCKING && nStatus != STATUS_KNOCKED_BACK)
            {
                GetCombatAI()->m_bStatusChanged = TRUE;
            }
        }
    }
    else
    {
        if (m_cStatusList.GetStatus(nStatus))
        {
            unsigned long nElement = m_cStatusList.GetStatus(nStatus)->m_nFloatyElement;
            if (nElement != (unsigned int)-1)
            {
                CFloatyManager().KillElementManaged(nElement, CObjectId::INVALID_OID);
            }
        }

        if (bFlag)
        {
            m_cStatusList.RemoveStatus(nStatus, nFlag, FALSE, FALSE);
        }
        else
        {
            m_cStatusList.RemoveStatus(nStatus, FALSE, TRUE);
        }
    }
    if (nStatus == STATUS_FOCUS_MODE)
    {
        if (bSet)
        {
            if (g_pAppBase->GetCampaign()->m_nChapter <= 1)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_FOCUS_MODE, 0);
            }
            g_pExoSound->ActivateSlowMode(1.0f, TRUE, FALSE);
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetMotionTrail(TRUE);
            }
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetMotionTrail(TRUE);
            }
        }
        else
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FOCUS_MODE);
            g_pExoSound->DeactivateSlowMode(TRUE, FALSE);
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetMotionTrail(FALSE);
            }
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetMotionTrail(FALSE);
            }
        }
        g_pAppBase->UpdateGlobalSaturationSetting();
    }
}

// Dead code: not in the PC executable
BOOL CCreature::UpdateStatusOnEffectRemoval(CGameEffect* pEffect, unsigned short nStatus)
{
    BOOL bFound = FALSE;
    if (pEffect)
    {
        CExoArrayList<CGameEffect*>& lEffects = GetCGameObject_Effects()->m_lEffects;
        int nEffects = lEffects.num;
        for (int i = 0; i < nEffects; i++)
        {
            if (lEffects[i]->GetID() != pEffect->GetID() && lEffects[i]->GetType() == pEffect->GetType())
            {
                bFound = TRUE;
            }
        }
        SetStatus(nStatus, bFound, (unsigned long)-1, 2.0f);
    }
    return bFound;
}

// PC 0x004BE360
void CCreature::ClearEffect(int nEffectType)
{
    CExoArrayList<CGameEffect*>& lEffects = m_cEffects.m_lEffects;
    for (int i = 0; i < lEffects.num; i++)
    {
        CGameEffect* pEffect = lEffects[i];
        if (pEffect->GetType() == nEffectType)
        {
            m_cEffects.RemoveEffect(pEffect);
            i--;
        }
    }
}

//
//
//
//

//
//
//
//

// PC 0x004B8280
void CCreature::SetWalkAnimation()
{
    if (m_bEnableOrientationChange)
    {
        ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
        m_cAnimationController.SetAnimation(0, 1.0f, FALSE, 0.0f, NULL);
    }
}

// Dead code: not in the PC executable
void CCreature::SetJogAnimation()
{
    if (m_bEnableOrientationChange)
    {
        ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
        m_cAnimationController.SetAnimation(ANIMATION_SLOW_RUN, 1.0f, FALSE, 0.0f, NULL);
    }
}

// PC 0x004BE3D0
void CCreature::SetPauseAnimation(int bCheckAnimation)
{
    if (!GetIsStunnedOrKnockedDown())
    {
        if (m_nCombatState)
        {
            m_pCombatAnimation->PlayReadyAnimation(-1.0f);
        }
        else
        {
            int nFlags = 0;
            if (bCheckAnimation)
            {
                Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
                if (pModel->GetNumberAnimations() > 0)
                {
                    char* sName;
                    float fTime;
                    float fLength;
                    float fWeight;
                    pModel->GetAnimationState(0, &sName, &fTime, &fLength, &bCheckAnimation, &fWeight);
                    if (bCheckAnimation & 1)
                    {
                        nFlags = 32;
                        pModel->PlayAnimation(NULL, 1.0f, Gob::ANIMATION_FLAG_REMOVE_QUEUED, 0.0f, -1.0f, NULL);
                    }
                }
            }

            if (m_bEnableOrientationChange)
            {
                ClearBit(GAMEOBJECT_BIT_SCRIPTED_ANIMATION);
                m_cAnimationController.SetAnimation(ANIMATION_PAUSE, 1.0f, nFlags, 0.0f, NULL);
            }
        }
    }
}

// PC 0x004CD630
void CCreature::AcquireItem(int nItem, int nCount, BOOL bSilent)
{
    CExoString sType;
    CExoString sScript;
    BOOL bFeedback = !bSilent && AsCPlayerCreature();
    int nSubItem;
    g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(nItem, ITEMS_COLUMN_TYPE, &sType);
    g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ID, &nSubItem);
    C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
    if (pItems->GetCExoStringEntry(nItem, ITEMS_COLUMN_SCRIPT, &sScript) == TRUE)
    {
        for (int i = 0; i < nCount; i++)
        {
            CScriptEvent* pScriptEvent = new CScriptEvent();
            pScriptEvent->m_nType = SCRIPTEVENT_TYPE_POWERUP;
            pScriptEvent->SetObjectID(0, GetId().GetId());
            pScriptEvent->SetInteger(0, nItem);
            pScriptEvent->SetString(0, sScript);
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, GetId(), GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
        }
    }
    if (sType == "gems")
    {
        if (bFeedback)
        {
            AsCPlayerCreature()->AddAcquiredItem(nItem);
        }
        AcquireGem(nItem, nCount, TRUE);
    }
    else if (sType == "weapons")
    {
        AcquireWeapon(nItem, nCount, bSilent);
    }
    else if (sType == "spirits")
    {
        AcquireSpirit(nItem, nCount, bSilent);
    }
    else if (sType == "plot_items")
    {
        AcquirePlotItem(nItem, nCount, bSilent);
    }
    else if (sType == "jades")
    {
        AcquireJade(nItem, nCount, bSilent);
    }
    else if (sType == "powerups")
    {
        AcquirePowerUp(nItem, nCount);
    }
    else if (sType == "mgweapons")
    {
        AcquireMGWeapon(nItem, nCount, bSilent);
    }
    else if (sType == "improve")
    {
        AcquireImprovement(nItem, nCount, bSilent);
    }
}

// PC 0x004C2BE0
void CCreature::AcquireGem(int nItem, int nCount, BOOL bSilent)
{
    if (AsCPlayerCreature())
    {
        CExoArrayList<CGem*>* pRepository = AsCPlayerCreature()->GetGemRepository();
        CExoString sName;
        STR_RES cStrRes;
        int nGem;
        g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ID, &nGem);
        for (int i = 0; i < nCount; i++)
        {
            CGem* pGem = new CGem(nGem);
            if (pGem->GetIsPermanent() == TRUE)
            {
                AsCPlayerCreature()->GetAmulet().AddPermanentGem(pGem);
                break;
            }
            pRepository->Add(pGem);
        }
        if (!bSilent)
        {
            CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_ACQUIRE, TLK_STRREF_GEM_ACQUIRED);
            CExoLocString lsText;

            lsText.SetStringRef(g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, 6));
            g_pAppBase->GetCampaign()->AddConversationString(CExoLocString(), lsText, CResRef());
        }
    }
    else
    {
        GetCGameObject_Inventory()->AddItem(nItem, nCount, FALSE);
    }
}

// PC 0x004B82B0
void CCreature::AcquireWeapon(int nWeapon, int nCount, BOOL bSilent)
{
    if (AsCPlayerCreature() && !bSilent)
    {
        CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_ACQUIRE, STRREF_WEAPON_GAINED);
    }
    GetCGameObject_Inventory()->AddItem(nWeapon, nCount, FALSE);
}

// PC 0x004BE4D0
void CCreature::AcquireMGWeapon(int nItem, int nCount, BOOL bSilent)
{
    if (AsCPlayerCreature())
    {
        int nWeapon;
        g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ID, &nWeapon);
        g_pAppBase->GetGameOptions()->AddMGWeapon(nWeapon);
        GetCGameObject_Inventory()->AddItem(nItem, nCount, bSilent);
    }
}

// PC 0x004BE560
void CCreature::AcquirePowerUp(int nItem, int nCount)
{
    CExoString sScript;
    CExoString sSoundCue;
    STR_RES cStrRes;
    if (AsCPlayerCreature())
    {
        C2DA* pPowerUps = g_pRules->Get2DArrays()->GetPowerUpTable();
        int nPowerUp;
        float fDuration;
        g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ID, &nPowerUp);
        if (pPowerUps->GetCExoStringEntry(nPowerUp, "script", &sScript) == TRUE)
        {
            for (int i = 0; i < nCount; i++)
            {
                CScriptEvent* pScriptEvent = new CScriptEvent();
                pScriptEvent->m_nType = SCRIPTEVENT_TYPE_POWERUP;
                pScriptEvent->SetObjectID(0, GetId().GetId());
                pScriptEvent->SetInteger(0, nItem);
                pScriptEvent->SetString(0, sScript);
                g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, GetId(), GetId(), CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
                CExoString sIcon;
                if (pPowerUps->GetCExoStringEntry(nPowerUp, "GuiIcon", &sIcon))
                {
                    fDuration = 0.0f;
                    pPowerUps->GetFLOATEntry(nPowerUp, "Duration", &fDuration);
                }
                if (pPowerUps->GetCExoStringEntry(nPowerUp, "SoundCue", &sSoundCue) == TRUE)
                {
                    if (sSoundCue != "")
                    {
                        g_pExoSound->Play2DOneShotCue(sSoundCue, (unsigned long)-1);
                    }
                }
            }
        }
    }
    else
    {
        GetCGameObject_Inventory()->AddItem(nItem, nCount, FALSE);
    }
}

// PC 0x004BE8A0
void CCreature::SetChiMode(int nChiMode)
{
    m_nChiMode = nChiMode;
    if (m_bChiModeEffect)
    {
        CCrustEffect::Finish(GetId(), GetChiModeCrustEffect(), FALSE);
        m_bChiModeEffect = FALSE;
    }

    m_fChiCharge = 0.0f;
    m_nChiChargeFrames = 0;

    if (GetStatus(STATUS_CHI_MODE))
    {
        SetStatus(STATUS_CHI_MODE, FALSE, (unsigned long)-1, 2.0f);
    }
    else if (GetStatus(STATUS_CHARGING))
    {
        SetStatus(STATUS_CHARGING, FALSE, (unsigned long)-1, 2.0f);
    }
}

// PC 0x004B8340
int CCreature::GetFocusTimeMax()
{
    return (int)(m_cFocus.GetPacketsMax() * 5.0f);
}

// PC 0x004BE950
float CCreature::GetFocusTimeRemaining()
{
    return GetFocusPacketsRemaining() * 5.0f;
}

// PC 0x004B83A0
float CCreature::GetFocusPacketsRemaining()
{
    float fFraction = m_cFocus.m_fStatCur / m_cFocus.m_fStatMax;
    float fPackets = m_cFocus.GetPacketsMax();
    return fFraction * fPackets;
}

// PC 0x004B83F0
void CCreature::HealFocusToFull()
{
    m_cFocus.SetStatCur(m_cFocus.m_fStatMax);
}

static void NormalizeDirection(Vector& vDirection)
{
    if (vDirection.m_fX != 0.0f && vDirection.m_fY != 0.0f)
    {
        vDirection.Normalize();
    }
}

// PC 0x004CAAD0
void CCreature::AcquireImprovement(int nItem, int nCount, BOOL bSilent)
{
    CExoString sName;
    CExoString sDescription;
    STR_RES strRes;
    if (AsCPlayerCreature())
    {
        int nImprovement;
        g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ID, &nImprovement);
        C2DA* pImprovements = g_pRules->Get2DArrays()->Get2DA(TWODA_IMPROVEMENTS);
        int nFirstEffect = pImprovements->GetINTEntry(nImprovement, 1);
        int nFirstParameter = pImprovements->GetINTEntry(nImprovement, 2);
        int nSecondEffect = pImprovements->GetINTEntry(nImprovement, 3);
        int nSecondParameter = pImprovements->GetINTEntry(nImprovement, 4);
        if (nFirstEffect > 0)
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nFirstEffect, nFirstParameter);
            pEffect->SetCreator(m_oidSelf);
            pEffect->SetDurationType(CGameEffect::DURATION_TYPE_INSTANTANEOUS);
            ApplyEffect(pEffect, FALSE, FALSE);
        }
        if (nSecondEffect > 0)
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nSecondEffect, nSecondParameter);
            pEffect->SetCreator(m_oidSelf);
            pEffect->SetDurationType(CGameEffect::DURATION_TYPE_INSTANTANEOUS);
            ApplyEffect(pEffect, FALSE, FALSE);
        }
    }
    GetCGameObject_Inventory()->AddItem(nItem, nCount, bSilent);
}

// Dead code: not in the PC executable
void CCreature::DestroyItem(int nItem, int nCount)
{
    CExoString sType;
    g_pRules->Get2DArrays()->GetItemsTable()->GetCExoStringEntry(nItem, ITEMS_COLUMN_TYPE, &sType);
    if (sType == "gems")
    {
        if (AsCPlayerCreature() && GetCGameObject_Inventory()->FindItem(nItem, NULL))
        {
            AsCPlayerCreature()->m_cRewardFeedback.AddLostItem(nItem);
        }
        DestroyGem(nItem, nCount);
    }
    else if (sType == "weapons")
    {
        DestroyWeapon(nItem, nCount);
    }
    else if (sType == "spirits")
    {
        DestroySpirit(nItem, nCount);
    }
    else if (sType == "plot_items")
    {
        if (AsCPlayerCreature() && GetCGameObject_Inventory()->FindItem(nItem, NULL))
        {
            AsCPlayerCreature()->m_cRewardFeedback.AddLostItem(nItem);
        }
        DestroyPlotItem(nItem, nCount);
    }
    else if (sType == "jades")
    {
        DestroyJade(nItem, nCount);
    }
    else if (sType == "powerups")
    {
        DestroyPowerUp(nItem, nCount);
    }
}

// Dead code: not in the PC executable
void CCreature::DestroyGem(int nItem, int nCount)
{
    int nGem;
    g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_ID, &nGem);
    if (AsCPlayerCreature())
    {
        CExoArrayList<CGem*>* pRepository = AsCPlayerCreature()->GetGemRepository();
        for (int i = 0; i < nCount; i++)
        {
            for (int j = 0; j < pRepository->num; j++)
            {
                CGem* pGem = (*pRepository)[i];
                if (pGem->m_nGemId == nGem)
                {
                    delete pGem;
                    pRepository->DelIndex(j);
                }
            }
        }
    }
    else
    {
        GetCGameObject_Inventory()->RemoveItem(nItem, nCount);
    }
}

// Dead code: not in the PC executable
void CCreature::DestroyWeapon(int nItem, int nCount)
{
    GetCGameObject_Inventory()->RemoveItem(nItem, nCount);
}

// Dead code: not in the PC executable
void CCreature::DestroySpirit(int nItem, int nCount)
{
    GetCGameObject_Inventory()->RemoveItem(nItem, nCount);
}

// Dead code: not in the PC executable
void CCreature::DestroyPlotItem(int nItem, int nCount)
{
    GetCGameObject_Inventory()->RemoveItem(nItem, nCount);
}

// Dead code: not in the PC executable
void CCreature::DestroyJade(int nItem, int nCount)
{
    GetCGameObject_Inventory()->RemoveItem(nItem, nCount);
}

// Dead code: not in the PC executable
void CCreature::DestroyPowerUp(int nItem, int nCount)
{
    GetCGameObject_Inventory()->RemoveItem(nItem, nCount);
}

// Dead code: not in the PC executable
BOOL CCreature::CreateKnockbackEffect(int nRow, const CObjectId& oidSource, int nDirection)
{
    return m_pKnockbackInfo->CreateKnockbackEffect(nRow, oidSource, nDirection);
}

// Dead code: not in the PC executable
void CCreature::ApplyKnockbackInRadius(float fRadius, int nDamage, BOOL bAllies)
{
    m_pKnockbackInfo->ApplyKnockbackInRadius(fRadius, nDamage, bAllies);
}

// Dead code: not in the PC executable
float CCreature::GetFocusPacketsMax()
{
    return m_cFocus.GetPacketsMax();
}

// PC 0x004C2EE0
float CCreature::GetMaxMovementSpeed(BOOL bRunning)
{
    float fSpeed;
    if (GetStatus(STATUS_TRANSFORMED) || GetUseCombatWalk())
    {
        CStyleTreeStorage* pStyleTree = &g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree;
        float fWalkSpeed = pStyleTree->GetStyleGroup(GetCurrentStyle())->m_fCombatWalkSpeed;
        fSpeed = fWalkSpeed * COMBAT_RUN_SPEED_FACTOR;
        if (AsCPlayerCreature())
        {
            float fFactor = AsCPlayerCreature()->GetCombatForwardRunOverrideFactor();
            BOOL bForwardRun = GetStatus(STATUS_FORWARD_RUN);
            BOOL bNewForwardRun = fFactor > 0.0f;
            SetStatus(STATUS_FORWARD_RUN, bNewForwardRun, -1, 2.0f);
            if (bForwardRun && !bNewForwardRun)
            {
                ReorientToCombatTarget(NULL, TRUE, FALSE);
            }
            float fRunSpeed = (m_pAppearance->m_fRunSpeed - fWalkSpeed) * fFactor + fWalkSpeed;
            if (fSpeed < fRunSpeed)
            {
                fSpeed = fRunSpeed;
            }
        }
    }
    else
    {
        fSpeed = m_pAppearance->m_fRunSpeed;
        if (bRunning)
        {
            if (GetStatus(STATUS_FOCUS_MODE))
            {
                fSpeed = CCREATURE_SUPERRUN_MULTIPLIER * fSpeed;
            }
            else if (IsBadlyInjured())
            {
                fSpeed = m_pAppearance->m_fDriveAnimJog;
            }
        }
    }
    return fSpeed * m_fTimeFactor;
}

// PC 0x004BE9A0
void CCreature::ResolveDamageAnimation(int nDamage, int nDirection, BOOL bAlternate, int nDamageReaction, int* pnType, int* pnAnimation)
{
    if (IsBlocking() && !nDamage)
    {
        BOOL bLarge = m_nBlockAnimation == 74;
        if (g_pAppBase->m_oidFocusCreature == CObjectId::INVALID_ID || GetId() == g_pAppBase->GetFocusCreature())
        {
            *pnAnimation = bLarge ? DAMAGE_ANIMATION_BLOCK_LARGE : DAMAGE_ANIMATION_BLOCK;
            *pnType = DAMAGE_ANIMATION_TYPE_BLOCK;
        }
        else
        {
            *pnAnimation = bLarge ? DAMAGE_ANIMATION_BLOCK_LARGE_FOCUS : DAMAGE_ANIMATION_BLOCK_FOCUS;
            *pnType = DAMAGE_ANIMATION_TYPE_BLOCK;
        }
    }
    else
    {
        BOOL bHeavy = FALSE;
        if (nDamage / GetHealthBase() >= 0.2)
        {
            bHeavy = TRUE;
        }
        *pnType = DAMAGE_ANIMATION_TYPE_HIT;
        switch (nDirection)
        {
        case 0:
            *pnAnimation = bHeavy ? DAMAGE_ANIMATION_FRONT + DAMAGE_ANIMATION_HEAVY : DAMAGE_ANIMATION_FRONT;
            break;
        case 2:
            *pnAnimation = bHeavy ? DAMAGE_ANIMATION_LEFT + DAMAGE_ANIMATION_HEAVY : DAMAGE_ANIMATION_LEFT;
            break;
        case 9:
            if (bAlternate == TRUE)
            {
                *pnAnimation = bHeavy ? DAMAGE_ANIMATION_HEAVY : 0;
            }
            else
            {
                *pnAnimation = DAMAGE_ANIMATION_RECOIL;
            }
            break;
        case 10:
            if (bAlternate)
            {
                *pnAnimation = bHeavy ? DAMAGE_ANIMATION_HEAVY : 0;
            }
            else
            {
                *pnAnimation = DAMAGE_ANIMATION_FLINCH;
            }
            break;
        case 1:
            *pnAnimation = bHeavy ? DAMAGE_ANIMATION_BACK + DAMAGE_ANIMATION_HEAVY : DAMAGE_ANIMATION_BACK;
            break;
        case 3:
            *pnAnimation = bHeavy ? DAMAGE_ANIMATION_RIGHT + DAMAGE_ANIMATION_HEAVY : DAMAGE_ANIMATION_RIGHT;
            break;
        case 4:
            *pnAnimation = DAMAGE_ANIMATION_KNOCKDOWN;
            break;
        case 6:
            *pnAnimation = DAMAGE_ANIMATION_KNOCKDOWN;
            break;
        case 8:
            if (bAlternate)
            {
                *pnAnimation = bHeavy ? DAMAGE_ANIMATION_STAGGER + DAMAGE_ANIMATION_HEAVY : DAMAGE_ANIMATION_STAGGER;
            }
            else
            {
                *pnAnimation = DAMAGE_ANIMATION_RECOIL;
            }
            break;
        case 5:
            *pnAnimation = DAMAGE_ANIMATION_KNOCKDOWN;
            *pnType = 0;
            m_pKnockbackInfo->m_nDirection = KNOCKBACK_DIRECTION_BACK;
            break;
        case 7:
            *pnAnimation = DAMAGE_ANIMATION_KNOCKDOWN_BACK;
            *pnType = 0;
            m_pKnockbackInfo->m_nDirection = KNOCKBACK_DIRECTION_BACK;
            break;
        default:
            *pnAnimation = 0;
            break;
        }
    }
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
// Dead code: not in the PC executable
void CCreature::PlayLoopingSound(unsigned long nSound, BOOL bPlay)
{
    EXOASSERT(nSound < sizeof(m_aSoundCues) / sizeof(m_aSoundCues[0]));
    if (bPlay)
    {
        if (!m_aSoundCues[nSound].m_bPlaying)
        {
            PlayLoopingSound(&m_aSoundCues[nSound], g_pCreatureSounds[nSound], 0xFFFFFFFF);
        }
    }
    else
    {
        m_aSoundCues[nSound].Stop(TRUE);
    }
}

// Dead code: not in the PC executable
int CCreature::GetFocusDeathPayoff()
{
    int nFocus = GetFocusBase();
    return (int)(nFocus * 0.2);
}

// Dead code: not in the PC executable
int CCreature::GetChiDeathPayoff()
{
    int nChi = GetChiBase();
    return (int)(nChi * 0.2);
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

// PC 0x004C3070
BOOL CCreature::DoEvasion(float fX, float fY, int nInput)
{
    if (GetStatus(STATUS_WOUNDED) || GetStatus(STATUS_NO_EVADE))
    {
        return FALSE;
    }

    Vector vDirection(-fX, -fY, 0.0f);
    Vector vPlayer(0.0f, 0.0f, 0.0f);
    Vector vEvade(0.0f, 0.0f, 0.0f);
    Vector vFacing = GetAnimBase()->GetOrientation();
    CCombatAnimationElement cElement;
    float fDot;

    switch (GetCombatState() != FALSE)
    {
    case FALSE:
        SetStatus(STATUS_EVASION, TRUE, 1, 2.0f);
        if (GetStatus(STATUS_FOCUS_MODE))
        {
            m_cAnimationController.SetAnimation(ANIMATION_EXPLORE_EVADE_FOCUS, 1.0f, ANIMATION_PLAY_RESTART | ANIMATION_PLAY_ONCE, 0.0f, NULL);
            return TRUE;
        }
        CAnimation cAnimation(0, 0, ANIMATION_MODE_CONVERSATION);
        cAnimation.m_nDefaultAnimation = 4;
        m_cAnimationController.SetAnimation(ANIMATION_EXPLORE_EVADE, 1.0f, ANIMATION_PLAY_RESTART | ANIMATION_PLAY_ONCE, 0.0f, &cAnimation);
        return TRUE;
    }

    //
    //
    if (GetStatus(STATUS_EVASION))
    {
        return FALSE;
    }

    ReorientToCombatTarget(NULL, TRUE, TRUE);
    g_pAppBase->GetCombat()->m_pCombatStyles->DeactivateBlocking(MOVE_BLOCK_HOLD, this, TRUE);
    cElement.m_bInputBased = TRUE;
    cElement.m_nInput = nInput;
    cElement.m_nType = COMBAT_ANIM_TYPE_EVASION;
    SetStatus(STATUS_SCRIPTED_MOVE_HOLD, FALSE, (unsigned int)-1, 2.0f);
    NormalizeDirection(vDirection);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    vPlayer = Vector(-pPlayer->m_cPositional.m_vOrientation.m_fX, -pPlayer->m_cPositional.m_vOrientation.m_fY, -pPlayer->m_cPositional.m_vOrientation.m_fZ);
    vPlayer.m_fZ = 0.0f;
    if (vPlayer.m_fX != 0.0f && vPlayer.m_fY != 0.0f)
    {
        vPlayer.Normalize();
    }
    Quaternion qTurn = YawPitchRoll(Yaw(vPlayer), 0.0f, 0.0f);
    vEvade = qTurn * vDirection;
    vEvade.Normalize();
    vFacing.m_fZ = 0.0f;
    vFacing.Normalize();
    fDot = vEvade * vFacing;
    if (fDot > 1.0f)
    {
        fDot = 1.0f;
    }
    else if (fDot < -1.0f)
    {
        fDot = -1.0f;
    }
    if (fDot <= 1.0f && fDot >= EVADE_DIRECTION_COSINE)
    {
        SetStatus(STATUS_EVASION, TRUE, 1, 2.0f);
        if (!GetCombatState())
        {
            m_cAnimationController.SetAnimation(ANIMATION_EVADE_FORWARD, 1.0f, ANIMATION_PLAY_RESTART | ANIMATION_PLAY_ONCE, 0.0f, NULL);
            return TRUE;
        }
        cElement.m_nAnimation = MOVE_EVADE_FORWARD;
        if (GetMainCombatTarget() != CObjectId::INVALID_OID)
        {
            Vector vTarget = g_pAppBase->GetCampaign()->GetGameObject(GetMainCombatTarget())->GetPosition();
            if ((vTarget - m_cPositional.m_vPosition) * (vTarget - m_cPositional.m_vPosition) <= EVADE_OVER_RANGE_SQUARED)
            {
                cElement.m_nAnimation = MOVE_EVADE_OVER;
            }
        }
    }
    else if (fDot >= -1.0f && fDot <= -EVADE_DIRECTION_COSINE)
    {
        SetStatus(STATUS_EVASION, TRUE, 1, 2.0f);
        if (!GetCombatState())
        {
            m_cAnimationController.SetAnimation(ANIMATION_EVADE_BACKWARD, 1.0f, ANIMATION_PLAY_RESTART | ANIMATION_PLAY_ONCE, 0.0f, NULL);
            return TRUE;
        }
        cElement.m_nAnimation = MOVE_EVADE_BACKWARD;
    }
    else
    {
        if (!GetCombatState())
        {
            return FALSE;
        }
        SetStatus(STATUS_EVASION, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_EVASION, TRUE, 0, 2.0f);
        vFacing.m_fX = m_cPositional.m_vOrientation.m_fY * -1.0f;
        vFacing.m_fY = m_cPositional.m_vOrientation.m_fX;
        vFacing.m_fZ = 0.0f;
        vFacing.Normalize();
        fDot = vEvade * vFacing;
        if (fDot > 1.0f)
        {
            fDot = 1.0f;
        }
        else if (fDot < -1.0f)
        {
            fDot = -1.0f;
        }
        if (fDot <= 1.0f && fDot >= EVADE_DIRECTION_COSINE)
        {
            if (!GetCombatState())
            {
                m_cAnimationController.SetAnimation(ANIMATION_EVADE_LEFT, 1.0f, ANIMATION_PLAY_RESTART | ANIMATION_PLAY_ONCE, 0.0f, NULL);
                return TRUE;
            }
            cElement.m_nAnimation = MOVE_EVADE_LEFT;
        }
        else if (fDot >= -1.0f && fDot <= -EVADE_DIRECTION_COSINE)
        {
            if (!GetCombatState())
            {
                m_cAnimationController.SetAnimation(ANIMATION_EVADE_RIGHT, 1.0f, ANIMATION_PLAY_RESTART | ANIMATION_PLAY_ONCE, 0.0f, NULL);
                return TRUE;
            }
            cElement.m_nAnimation = MOVE_EVADE_RIGHT;
        }
        else
        {
            m_cAnimationController.SetAnimation(ANIMATION_EVADE_FORWARD, 1.0f, ANIMATION_PLAY_RESTART | ANIMATION_PLAY_ONCE, 0.0f, NULL);
            SetStatus(STATUS_EVASION, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_EVASION, TRUE, 1, 2.0f);
            EXOWARNING(FALSE, "CCreature::DoEvade: We've likely encountered a floating point error. Playing forward evade.");
            return TRUE;
        }
    }
    m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
    return TRUE;
}

// PC 0x004B8410
void CCreature::PlayHealSound()
{
    unsigned long nTime = (unsigned long)(g_pAppBase->GetWorldTimer()->GetSnapshotTime() / 1000000);

    if (nTime - m_nLastHealSoundTime >= 5)
    {
        SoundSource_PlaySoundSet(SOUNDSET_ENTRY_HEAL);
        m_nLastHealSoundTime = nTime;
    }
    else
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_HEAL_DENIED);
    }
}

// PC 0x004B84A0
void CCreature::PlayAttackSound()
{
    if (m_nAttackSoundDelay > 0)
    {
        m_nAttackSoundDelay--;
        SoundSource_PlaySoundSet(SOUNDSET_ENTRY_ATTACK);
    }
    else
    {
        m_nAttackSoundDelay = (rand() % 5) * 2 + 15;
        SoundSource_PlaySoundSet(SOUNDSET_ENTRY_BATTLECRY);
    }
}

// PC 0x004B8550
void CCreature::SetEmotion(ECreatureEmotions eEmotion, BOOL bHeld, float fDelay)
{
    static char* rgsAnimNames[] = { "facenrm", "faceangry", "facehappy", "facesad", "facescared", "faceslutty" };

    if (m_sTag == "j00h_wflower" && m_eEmotion == eEmotion)
    {
        return;
    }
    m_eEmotion = eEmotion;
    m_bEmotionHeld = bHeld;
    if (fDelay > 0.0f)
    {
        m_nEmotionTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime() + (__int64)(fDelay * 1000000.0f);
        return;
    }
    if (GetAnimBase())
    {
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetEmotionalState(m_eEmotion);
        Gob* pBody = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
        Gob* pHead = m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD);
        int i;
        if (eEmotion == CREATURE_EMOTION_RESET)
        {
            for (i = 0; i < 6; i++)
            {
                pBody->PlayAnimation(rgsAnimNames[i], 1.0f, Gob::ANIMATION_FLAG_STOP, 0.0f, -1.0f, NULL);
            }
            if (pHead)
            {
                for (i = 0; i < 6; i++)
                {
                    pHead->PlayAnimation(rgsAnimNames[i], 1.0f, Gob::ANIMATION_FLAG_STOP, 0.0f, -1.0f, NULL);
                }
            }
        }
        else
        {
            int nAnimation;
            switch (m_eEmotion)
            {
            case CREATURE_EMOTION_ANGRY:
                nAnimation = 1;
                break;
            case CREATURE_EMOTION_HAPPY:
                nAnimation = 2;
                break;
            case CREATURE_EMOTION_SAD:
                nAnimation = 3;
                break;
            case CREATURE_EMOTION_SCARED:
                nAnimation = 4;
                break;
            case CREATURE_EMOTION_SLUTTY:
                nAnimation = 5;
                break;
            default:
                nAnimation = 0;
                break;
            }
            for (i = 0; i < 6; i++)
            {
                pBody->SetAnimationFlag(rgsAnimNames[i], Gob::ANIMATION_FLAG_SETTABLE, true);
            }
            if (pHead)
            {
                for (i = 0; i < 6; i++)
                {
                    pHead->SetAnimationFlag(rgsAnimNames[i], Gob::ANIMATION_FLAG_SETTABLE, true);
                }
            }
            pBody->PlayAnimation(rgsAnimNames[nAnimation], 1.0f, 0x48, 0.0f, -1.0f, NULL);
            if (pHead)
            {
                pHead->PlayAnimation(rgsAnimNames[nAnimation], 1.0f, 0x48, 0.0f, -1.0f, NULL);
            }
        }
    }
}

// PC 0x004C38C0
void CCreature::AddStyleFrom2DA(int nRow, C2DA* pStyles)
{
    BOOL bLoaded = FALSE;
    int nStyle;
    int nValue;
    float fValue;

    if (pStyles == NULL)
    {
        pStyles = new C2DA("henchstyles", FALSE);
        pStyles->Load2DArray();
        bLoaded = TRUE;
    }
    pStyles->GetINTEntry(nRow, "ID", &nStyle);
    int nIndex = m_lStyles.num;
    int nFound = -1;
    for (int i = 0; i < nIndex; i++)
    {
        if ((m_lStyles[i]->IsValid() ? m_lStyles[i]->m_nStyle : m_lStyles[i]->m_nStyle & ~STYLE_FLAG_INVALID) == nStyle && m_lStyles[i]->IsValid())
        {
            nFound = i;
            break;
        }
    }
    if (nFound >= 0)
    {
        return;
    }
    m_lStyles.SetSize(nIndex + 1);
    m_lStyles[nIndex] = new CStyleDescriptor;
    if (pStyles->GetINTEntry(nRow, "ID", &nValue))
    {
        m_lStyles[nIndex]->m_nStyle = nValue;
    }
    if (pStyles->GetINTEntry(nRow, "LEVEL", &nValue))
    {
        m_lStyles[nIndex]->m_nLevel = nValue;
    }
    if (pStyles->GetINTEntry(nRow, "SCHOOL", &nValue))
    {
        m_lStyles[nIndex]->m_nType = nValue;
    }
    m_lStyles[nIndex]->Init(m_lStyles[nIndex]->m_nStyle, m_lStyles[nIndex]->m_nLevel, m_lStyles[nIndex]->m_nType, GetAppearanceType());
    if (pStyles->GetINTEntry(nRow, "ADVANCEINFO", &nValue))
    {
        m_lStyles[nIndex]->m_cAdvanceInfo.SetMovesLearned(nValue);
    }
    if (pStyles->GetFLOATEntry(nRow, "HEALTHMOD", &fValue))
    {
        m_lStyles[nIndex]->m_fHealthMod = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "CHIMOD", &fValue))
    {
        m_lStyles[nIndex]->m_fChiMod = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "FOCUSMOD", &fValue))
    {
        m_lStyles[nIndex]->m_fFocusMod = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "DRUNKMOD", &fValue))
    {
        m_lStyles[nIndex]->m_fDrunkMod = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "HEALTHOPP", &fValue))
    {
        m_lStyles[nIndex]->m_fHealthDamageModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "CHIOPP", &fValue))
    {
        m_lStyles[nIndex]->m_fChiDamageModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "FOCUSOPP", &fValue))
    {
        m_lStyles[nIndex]->m_fFocusDamageModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "DRUNKOPP", &fValue))
    {
        m_lStyles[nIndex]->m_fDrunkDamageModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "EFFECTOPP", &fValue))
    {
        m_lStyles[nIndex]->m_fEffectDamageModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "HEALTHBLK", &fValue))
    {
        m_lStyles[nIndex]->m_fHealthBlockModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "CHIBLK", &fValue))
    {
        m_lStyles[nIndex]->m_fChiBlockModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "FOCUSBLK", &fValue))
    {
        m_lStyles[nIndex]->m_fFocusBlockModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "DRUNKBLK", &fValue))
    {
        m_lStyles[nIndex]->m_fDrunkBlockModifier = fValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "EFFECTBLK", &fValue))
    {
        m_lStyles[nIndex]->m_fEffectBlockModifier = fValue;
    }
    if (pStyles->GetINTEntry(nRow, "VISUALEFFECT", &nValue))
    {
        m_lStyles[nIndex]->m_nVisualEffect = nValue;
    }
    if (pStyles->GetINTEntry(nRow, "HEALSPEED", &nValue))
    {
        m_lStyles[nIndex]->m_fHealSpeed = nValue;
    }
    if (pStyles->GetINTEntry(nRow, "CHIHEALCOST", &nValue))
    {
        m_lStyles[nIndex]->m_fChiHealCost = nValue;
    }
    if (pStyles->GetFLOATEntry(nRow, "SPEEDMULT", &fValue))
    {
        m_lStyles[nIndex]->m_fSpeedMod = fValue;
    }
    m_nCurrentStyleIndex = nIndex;
    if (bLoaded == TRUE)
    {
        pStyles->Unload2DArray();
        delete pStyles;
    }
}

// PC 0x004BEC00
void CCreature::RemoveNon2daStyles(int nRow, C2DA* p2DA)
{
    int i = 0;
    if (p2DA)
    {
        int nID = 0;
        p2DA->GetINTEntry(nRow, "ID", &nID);

        for (; i < m_lStyles.num; i++)
        {
            if (GetStyle(i) != nID)
            {
                RemoveStyle(GetStyle(i));
            }
        }
    }
}

// PC 0x004C4600
BOOL CCreature::IsPointInActiveCombatAreas(Vector vPoint)
{
    BOOL bResult = FALSE;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea)
    {
        CExoArrayList<CObjectId> lEntered;
        CExoArrayList<CObjectId> lExited;
        lExited = GetTriggerList()->m_lTriggers;
        BOOL bInside = TRUE;
        BOOL bTransition = pArea->ResolveSubAreaTransitions(vPoint, &lExited, &lEntered);
        if (bTransition)
        {
            int i;
            for (i = 0; i < lExited.num; i++)
            {
                CTrigger* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(lExited[i])->AsCTrigger();
                if (!pTrigger->IsExitable(GetId()))
                {
                    bInside = FALSE;
                    break;
                }
            }
            for (i = 0; i < lEntered.num; i++)
            {
                CTrigger* pTrigger = g_pAppBase->GetCampaign()->GetGameObject(lEntered[i])->AsCTrigger();
                if (!pTrigger->IsEnterable(GetId()))
                {
                    bInside = FALSE;
                    break;
                }
            }
        }
        bResult = bInside;
    }
    return bResult;
}

// PC 0x004B8790
void CCreature::DeleteAnimBaseSafe()
{
    if (m_pAnimBase)
    {
        delete m_pAnimBase;
    }
    m_pCombatAnimationCallBack = NULL;
    m_pCombatSpellAnimationCallBack = NULL;
    m_pCombatCollisionActivationCallBack = NULL;
    m_pCombatCollisionDeactivationCallBack = NULL;
    m_pEvasionCallBack = NULL;
    m_pEyeGlowCallBack = NULL;
    m_pSlamCallBack = NULL;
    m_pSlamVFXCallBack = NULL;
    m_bCombatCallbacks = FALSE;
}

// PC 0x004B87E0
void CCreature::ResetAppearanceType()
{
    m_nAppearance = ((CResCreature*)m_pStaticCResObject)->m_nAppearance;
}

// PC 0x004B87F0
void CCreature::SetCombatTemplate(unsigned short nTemplate)
{
    if (m_nCombatTemplate != nTemplate)
    {
        m_nCombatTemplate = nTemplate;
        m_pCombatAI->SetCreatureVariables(GetId(), 0, FALSE);
        m_pCombatAI->SetInitialProbabilities();
    }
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

// PC 0x004CEBA0
void CCreature::ApplyStyleLevelUp(CStyleDescriptorSimple* pStyle, CStyleDescriptorSimple* pNewStyle, C2DA* pLevelUp, int nLevel)
{
    int nLevelsGained = 0;
    unsigned __int64 nChoices;
    for (int i = 0; i < STYLE_MAX_LEVELS; i++)
    {
        for (int j = 0; j < STYLE_CHOICES_PER_LEVEL; j++)
        {
            if ((pNewStyle->m_cLevelInfo.GetChoices(i + 1) & (1i64 << j)) && !(pStyle->m_cLevelInfo.GetChoices(i + 1) & (1i64 << j)))
            {
                ApplyStyleLevelUpChoice(pStyle, i, j, pLevelUp);
                nLevelsGained++;
            }
            else
            {
                // [INFERRED] The image stores the choices of the level here and never reads them: the store stays only
                // when the address of the local goes to a call that is compiled out. The text of the line is not recoverable.
                pNewStyle->m_cLevelInfo.GetChoices(i + 1, &nChoices);
                EXOLOG("ApplyStyleLevelUp: style %d level %d choice %d is not new (%p)\n", pStyle->m_nStyle, i + 1, j, &nChoices);
            }
        }
    }
    pStyle->m_nLevel += nLevelsGained;
    pStyle->m_cLevelInfo = pNewStyle->m_cLevelInfo;
}

void CCreature::ApplyStyleLevelUpChoice(CStyleDescriptorSimple* pStyle, int nLevel, int nChoice, C2DA* pLevelUp)
{
    int nRow;
    pLevelUp->GetINTEntry(nLevel, nChoice + STYLELEVELUP_COLUMN_CHOICES, &nRow);
    ApplyStyleLevelUpRow(pStyle, nRow);
}

// Dead code: not in the PC executable
char* BodyOverMat(char* sArguments)
{
    int nMaterial = atoi(sArguments);
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->SetOverrideBodyMaterial(nMaterial))
    {
        return "Yay!";
    }
    return "Neg.";
}

// Dead code: not in the PC executable
char* HeadOverMat(char* sArguments)
{
    int nMaterial = atoi(sArguments);
    if (g_pAppBase->GetCampaign()->GetPlayerCreature()->SetOverrideHeadMaterial(nMaterial))
    {
        return "Yay!";
    }
    return "Neg.";
}

// PC 0x004B8840
BOOL CCreature::GetIsNeutral()
{
    BOOL bNeutral = FALSE;
    int nFaction = GetCGameObject_AI()->GetFaction();
    if (nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST)
    {
        bNeutral = TRUE;
    }
    return bNeutral;
}

// PC 0x004B8870
void CCreature::DeactivateNeutralBehavior()
{
    int nFaction = GetCGameObject_AI()->GetFaction();
    if (nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST)
    {
        if (m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_BEHAVIOR))
        {
            unsigned long nEffectId = m_pCombatAI->GetNeutralStatusFlag(NEUTRAL_STATUS_BEHAVIOR);
            m_cEffects.RemoveEffectById(nEffectId, FALSE);
        }
        m_pCombatAI->ClearNeutralStatus();
        m_pCombatAnimation->m_nNeutralAnimation = -1;
    }
}

// PC 0x004CD940
void CCreature::SetCombatNeutralBehavior(int nBehavior)
{
    if (m_nCombatState)
    {
        int nFaction = GetCGameObject_AI()->GetFaction();
        if (nFaction == FACTION_HOSTILE || nFaction < 0 || nFaction > FACTION_LAST)
        {
            DeactivateNeutralBehavior();
        }
    }
    m_nNeutralBehavior = nBehavior;
    if (m_nCombatState)
    {
        int nFaction = GetCGameObject_AI()->GetFaction();
        if (nFaction == FACTION_HOSTILE || nFaction < 0 || nFaction > FACTION_LAST)
        {
            ActivateNeutralBehavior();
        }
    }
}

// PC 0x004B88E0
BOOL CCreature::GetNeutralCombatWalk()
{
    BOOL bCombatWalk = TRUE;
    int nFaction = GetCGameObject_AI()->GetFaction();
    if ((nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST) &&
        m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_COMBAT_WALK))
    {
        bCombatWalk = FALSE;
    }
    return bCombatWalk;
}

// PC 0x004B8920
BOOL CCreature::GetIsSelectedHenchman()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();

    BOOL bSelected = FALSE;
    if (pPlayer && pPlayer->GetCurrentHenchmenObjectId() == GetId())
    {
        bSelected = TRUE;
    }

    return bSelected;
}

// PC 0x004B8960
BOOL CCreature::GetIsHenchman()
{
    return m_bIsHenchman;
}

// PC 0x004B8970
BOOL CCreature::CheckHexGrid()
{
    BOOL bValid = TRUE;

    if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
    {
        return bValid;
    }
    bValid = m_bHexGridValid;
    return bValid;
}

// PC 0x004C47D0
BOOL CCreature::SetOverrideBodyMaterial(int nMaterial)
{
    if (!GetAnimBase())
    {
        return FALSE;
    }
    m_nOverrideBody = nMaterial < MAX_OVERRIDE_MATERIAL ? (nMaterial < 0 ? 0 : nMaterial) : MAX_OVERRIDE_MATERIAL;
    if (m_nOverrideBody == 0)
    {
        return TRUE;
    }
    C2DA* pBodyMaterials = g_pRules->Get2DArrays()->Get2DA(TWODA_BODYMATERIALS);
    if (pBodyMaterials)
    {
        Gob* pModel = GetAnimBase() ? GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) : NULL;
        if (pModel)
        {
            CExoString sBody;
            CExoString sCloth;
            List<char*> lstMaterials;
            List<unsigned int> lstParts;
            CExoString sColumn("Body");
            sColumn = sColumn + m_nOverrideBody;
            pBodyMaterials->GetCExoStringEntry(GetAppearanceType(), sColumn, &sBody);
            if (!sBody.IsEmpty())
            {
                lstParts.Add(LOCAL_MATERIAL_BODY);
                lstMaterials.Add(sBody.CStr());
            }
            sColumn = "Cloth_Misc";
            sColumn = sColumn + m_nOverrideBody;
            pBodyMaterials->GetCExoStringEntry(GetAppearanceType(), sColumn, &sCloth);
            if (!sCloth.IsEmpty())
            {
                lstParts.Add(LOCAL_MATERIAL_CLOTH);
                lstMaterials.Add(sCloth.CStr());
            }
            if (lstParts.m_nCount > 0)
            {
                return pModel->SetOverrideMaterials(lstParts, lstMaterials);
            }
        }
    }
    return FALSE;
}

// PC 0x004C4B40
BOOL CCreature::SetOverrideHeadMaterial(int nMaterial)
{
    CExoString sMaterial;
    C2DA* pBodyMaterials = g_pRules->Get2DArrays()->Get2DA(TWODA_BODYMATERIALS);
    C2DA* pHeadMaterials = g_pRules->Get2DArrays()->Get2DA(TWODA_HEADMATERIALS);
    if (!GetAnimBase() || !pBodyMaterials || !pHeadMaterials)
    {
        return FALSE;
    }
    Gob* pModel = GetAnimBase() ? GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) : NULL;
    BOOL bHeadModel = FALSE;
    CExoString sColumn("Head");
    if (!pModel)
    {
        if (m_nOverrideBody == 0)
        {
            return TRUE;
        }
        sColumn = sColumn + m_nOverrideBody;
        pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
        pBodyMaterials->GetCExoStringEntry(GetAppearanceType(), sColumn, &sMaterial);
    }
    else
    {
        bHeadModel = TRUE;
        m_nOverrideHead = nMaterial < MAX_OVERRIDE_MATERIAL ? (nMaterial < 0 ? 0 : nMaterial) : MAX_OVERRIDE_MATERIAL;
        if (m_nOverrideHead == 0)
        {
            return TRUE;
        }
        sColumn = sColumn + m_nOverrideHead;
        pHeadMaterials->GetCExoStringEntry(GetHeadType(), sColumn, &sMaterial);
    }
    if (pModel && !sMaterial.IsEmpty())
    {
        List<char*> lstMaterials;
        List<unsigned int> lstParts;
        if (bHeadModel)
        {
            lstParts.Add(LOCAL_MATERIAL_BODY);
            lstMaterials.Add(sMaterial.CStr());
        }
        lstParts.Add(LOCAL_MATERIAL_HEAD);
        lstMaterials.Add(sMaterial.CStr());
        return pModel->SetOverrideMaterials(lstParts, lstMaterials);
    }
    return FALSE;
}

// PC 0x004CACF0
void CCreature::ApplyStyleLevelUpRow(CStyleDescriptorSimple* pStyle, int nRow)
{
    int nLevelUp;
    int nNameStrRef;
    int nDescriptionStrRef;
    int nEffect;
    float fAmount;
    int nRowIndex;
    C2DA* pLevelUp = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLE_LEVEL_UP);
    pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_CHOICEMASK, &nLevelUp);
    pStyle->m_cAdvanceInfo.m_nMovesLearned |= nLevelUp;
    CExoString sWeapon;
    if (pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_NAMEOVERRIDE, &nNameStrRef))
    {
        pStyle->m_nNameStrRef = nNameStrRef;
    }
    if (pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_DESCOVERRIDE, &nDescriptionStrRef))
    {
        pStyle->m_nDescriptionStrRef = nDescriptionStrRef;
    }
    if (pLevelUp->GetCExoStringEntry(nRow, STYLEADVANCE_COLUMN_WEAPON, &sWeapon))
    {
        pStyle->m_sWeapon = sWeapon;
    }
    pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_EFFECT1, &nEffect);
    pLevelUp->GetFLOATEntry(nRow, STYLEADVANCE_COLUMN_PARAM1, &fAmount);
    BOOL bHasRowIndex = pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_PARAM12, &nRowIndex);
    if (nEffect > 0)
    {
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, 0);
        pEffect->SetInteger(0, pStyle->m_nStyle);
        pEffect->SetFloat(0, fAmount);
        if (bHasRowIndex)
        {
            pEffect->m_nRowIndex = nRowIndex;
        }
        ApplyEffect(pEffect, FALSE, FALSE);
    }
    pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_EFFECT2, &nEffect);
    pLevelUp->GetFLOATEntry(nRow, STYLEADVANCE_COLUMN_PARAM2, &fAmount);
    bHasRowIndex = pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_PARAM22, &nRowIndex);
    if (nEffect > 0)
    {
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, 0);
        pEffect->SetInteger(0, pStyle->m_nStyle);
        pEffect->SetFloat(0, fAmount);
        if (bHasRowIndex)
        {
            pEffect->m_nRowIndex = nRowIndex;
        }
        ApplyEffect(pEffect, FALSE, FALSE);
    }
    pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_EFFECT3, &nEffect);
    pLevelUp->GetFLOATEntry(nRow, STYLEADVANCE_COLUMN_PARAM3, &fAmount);
    bHasRowIndex = pLevelUp->GetINTEntry(nRow, STYLEADVANCE_COLUMN_PARAM32, &nRowIndex);
    if (nEffect > 0)
    {
        CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, 0);
        pEffect->SetInteger(0, pStyle->m_nStyle);
        pEffect->SetFloat(0, fAmount);
        if (bHasRowIndex)
        {
            pEffect->m_nRowIndex = nRowIndex;
        }
        ApplyEffect(pEffect, FALSE, FALSE);
    }
}

// PC 0x004CAF70
void CCreature::ActivateNeutralBehavior()
{
    int nFaction = GetCGameObject_AI()->GetFaction();
    if (nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST)
    {
        C2DA* pNeutral2DA = g_pRules->Get2DArrays()->Get2DA(TWODA_COMBATNEUTRALS);
        int nRow = m_nNeutralBehavior;
        int nValue;
        pNeutral2DA->GetINTEntry(nRow, COMBATNEUTRALS_COLUMN_WALK, &nValue);
        if (nValue == 0)
        {
            int nAnimation = 0;
            pNeutral2DA->GetINTEntry(nRow, COMBATNEUTRALS_COLUMN_ANIMATION, &nAnimation);
            if (nAnimation <= 0)
            {
                nAnimation = NEUTRAL_ANIMATION_DEFAULT;
            }
            m_pCombatAnimation->m_nNeutralAnimation = nAnimation;
            m_pCombatAI->SetNeutralStatus(NEUTRAL_STATUS_COMBAT_WALK, TRUE, nAnimation);
        }
        pNeutral2DA->GetINTEntry(nRow, COMBATNEUTRALS_COLUMN_VULNERABLE, &nValue);
        if (nValue == 0)
        {
            m_pCombatAI->SetNeutralStatus(NEUTRAL_STATUS_INVULNERABLE, TRUE, -1);
        }
        pNeutral2DA->GetINTEntry(nRow, COMBATNEUTRALS_COLUMN_READY, &nValue);
        if (nValue == 0)
        {
            m_pCombatAI->SetNeutralStatus(NEUTRAL_STATUS_NO_READY, TRUE, -1);
        }
        int nEffect = -1;
        int nEffectIndex = 0;
        pNeutral2DA->GetINTEntry(nRow, COMBATNEUTRALS_COLUMN_EFFECT, &nEffect);
        pNeutral2DA->GetINTEntry(nRow, COMBATNEUTRALS_COLUMN_EFFECT_INDEX, &nEffectIndex);
        if (nEffect > 0)
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nEffect, nEffectIndex);
            if (pEffect)
            {
                unsigned long nEffectId = pEffect->m_nID;
                if (ApplyEffect(pEffect, FALSE, FALSE))
                {
                    m_pCombatAI->SetNeutralStatus(NEUTRAL_STATUS_BEHAVIOR, TRUE, nEffectId);
                }
            }
        }
        pNeutral2DA->GetINTEntry(nRow, COMBATNEUTRALS_COLUMN_ORIENT, &nValue);
        if (nValue == 0)
        {
            m_pCombatAI->SetNeutralStatus(NEUTRAL_STATUS_NO_ORIENT, TRUE, -1);
        }
    }
}

// PC 0x004C4EB0
BOOL CCreature::ApplyEffect(CGameEffect* pEffect, BOOL bLoadingGame, BOOL bInitialApplication)
{
    if (pEffect == NULL)
    {
        return FALSE;
    }
    if (m_pCombatAI->GetNeutralStatus(NEUTRAL_STATUS_NO_ORIENT))
    {
        delete pEffect;
        return FALSE;
    }
    else
    {
        if (pEffect->m_n2DAEffect > 0)
        {
            if (GetCombatAI()->m_bBossEffects)
            {
                int nBossEffect = 0;
                C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(pEffect->m_n2DAEffect);
                if (pTable)
                {
                    pTable->GetINTEntry(pEffect->GetRowIndex(), "BossEffect", &nBossEffect);
                }
                if (nBossEffect > 0)
                {
                    int nParameter = 0;
                    pTable->GetINTEntry(pEffect->GetRowIndex(), "BossEffectParam", &nParameter);
                    float fDuration = 0.0f;
                    pTable->GetFLOATEntry(pEffect->GetRowIndex(), "BossEffectDuration", &fDuration);
                    BOOL bFeedback = FALSE;
                    pTable->GetINTEntry(pEffect->GetRowIndex(), "BossEffectFeedback", &bFeedback);
                    if (bFeedback && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !GetIsStunnedOrKnockedDown())
                    {
                        int nCrust = CRUST_BOSS_RESIST;
                        if (IsLarge())
                        {
                            nCrust = CRUST_BOSS_RESIST_LARGE;
                        }
                        CCrustEffect::Create(nCrust, m_oidSelf, EFFECT_LOD_HIGH, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                        CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_BOSS_RESIST, STRREF_BOSS_RESIST);
                    }
                    CGameEffect* pBossEffect = g_pAppBase->GetCampaign()->Create2DAEffect(nBossEffect, nParameter);
                    pBossEffect->SetCreator(pEffect->GetCreator());
                    pBossEffect->m_nSpellId = pEffect->GetSpellId();
                    pBossEffect->m_fDuration = fDuration;
                    pBossEffect->SetObjectID(1, pEffect->GetObjectID(1));
                    delete pEffect;
                    return ApplyEffect(pBossEffect, bLoadingGame, bInitialApplication);
                }
                else if (nBossEffect == -1)
                {
                    delete pEffect;
                    return FALSE;
                }
            }
            if (pEffect->IsTemporaryDuration())
            {
                int nType = pEffect->m_nType;
                int nRowIndex = pEffect->GetRowIndex();
                BOOL bShortDuration = AsCPlayerCreature() || GetCombatAI()->m_bBossEffects;
                CGameEffect* pExisting = m_cEffects.FindEffect(nType, nRowIndex);
                if (pExisting && pExisting->m_fDuration > 0.0f)
                {
                    pExisting->AddToExpiryTime(pEffect->m_fDuration, bShortDuration);
                    BOOL bBlocked = FALSE;
                    BOOL bUnblockable = (pEffect->m_nSubType & CGameEffect::SUBTYPE_MAGICAL) || pEffect->m_bScripted;
                    BOOL bResisted = (unsigned int)pEffect->m_nEffectiveDamage < (unsigned int)GetEffectResistance(pEffect->GetSpellId(), bUnblockable, pEffect->m_oidCreator.GetId(), bBlocked);
                    if (bUnblockable && !bResisted && GetStatus(STATUS_BLOCKING))
                    {
                        BreakBlock();
                    }
                    delete pEffect;
                    return TRUE;
                }
                if (bShortDuration && pEffect->m_fDuration > MAX_EFFECT_DURATION_PLAYER)
                {
                    pEffect->m_fDuration = MAX_EFFECT_DURATION_PLAYER;
                }
                else if (pEffect->m_fDuration > MAX_EFFECT_DURATION)
                {
                    pEffect->m_fDuration = MAX_EFFECT_DURATION;
                }
            }
        }
        return m_cEffects.ApplyEffect(pEffect, bLoadingGame, bInitialApplication);
    }
}

// PC 0x004B8990
int CCreature::GetChiModeCrustEffect()
{
    if (AsCPlayerCreature())
    {
        int nAlignment = m_nAlignment - 127;
        if (m_nAlignment < 127)
        {
            nAlignment--;
        }

        switch (nAlignment / 16)
        {
            case -8:
                return CRUST_EFFECT_CHI_MODE;
            case -7:
                return CRUST_EFFECT_CHI_MODE;
            case -6:
                return CRUST_EFFECT_CHI_MODE;
            case -5:
                return CRUST_EFFECT_CHI_MODE;
            case -4:
                return CRUST_EFFECT_CHI_MODE;
            case -3:
                return CRUST_EFFECT_CHI_MODE;
            case -2:
                return CRUST_EFFECT_CHI_MODE;
            case -1:
                return CRUST_EFFECT_CHI_MODE;
            case 0:
                return CRUST_EFFECT_CHI_MODE;
            case 1:
                return CRUST_EFFECT_CHI_MODE;
            case 2:
                return CRUST_EFFECT_CHI_MODE;
            case 3:
                return CRUST_EFFECT_CHI_MODE;
            case 4:
                return CRUST_EFFECT_CHI_MODE;
            case 5:
                return CRUST_EFFECT_CHI_MODE;
            case 6:
                return CRUST_EFFECT_CHI_MODE;
            case 7:
                return CRUST_EFFECT_CHI_MODE;
            case 8:
                return CRUST_EFFECT_CHI_MODE;
        }
    }

    return CRUST_EFFECT_CHI_MODE;
}

//
//
//
//
//
//
// PC 0x004C52D0
void CCreature::DecrementTemporaryStyleDuration()
{
    m_nTemporaryStyleDuration--;
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IMPROV_WEAPON))
    {
        ((CPanelImprovWeapon*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IMPROV_WEAPON))->ModValue(-1);
    }

    if (m_nTemporaryStyleDuration <= 0)
    {
        m_nTemporaryStyleDuration = TEMPORARY_STYLE_EXPIRED;
        SwitchToPreviousStyle();
    }
}

// PC 0x004BECB0
void CCreature::RemoveTemporaryStyle(int nIndex)
{
    if (m_nTemporaryStyleDuration > 0 || m_nTemporaryStyleDuration == TEMPORARY_STYLE_EXPIRED)
    {
        m_nTemporaryStyleDuration = 0;
        if (g_pAppBase->m_pGuiManager)
        {
            g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IMPROV_WEAPON);
        }

        m_lStyles[nIndex]->Invalidate();
        m_bTemporaryStyle = 0;
    }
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

// PC 0x004C5330
void CCreature::LoadSharedCombatStuntmodel()
{
    EXOASSERTMSG(GetAnimBase(), "Animbase doesn't exist. We're in trouble.");
    if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
    {
        if (IsStuntModelValid("S_Combat_", GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD), FALSE))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->LoadAddInAnimations("S_Combat_", 0);
        }
    }
    if (GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        if (IsStuntModelValid("S_Combat_", GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY), FALSE))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->LoadAddInAnimations("S_Combat_", 0);
        }
    }
}

// PC 0x004BED30
BOOL CCreature::SetCombatForceAnimate(CCreature* pAttacker, CCreature* pTarget)
{
    bool bForceAnimate = true;
    CCreature* pOther = pAttacker;
    if (!pOther)
    {
        pOther = pTarget;
    }

    if (!GetIsStunnedOrKnockedDown())
    {
        if (GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            if (!pModel->IsInViewVolume() || pModel->GetLODAlpha() == 0.0f)
            {
                if (GetIsSelectedHenchman())
                {
                    bForceAnimate = true;
                }
                else if (!pOther)
                {
                    bForceAnimate = false;
                }
                else if (pOther->AsCPlayerCreature() || pOther->GetIsSelectedHenchman() || pOther->GetIsStunnedOrKnockedDown())
                {
                    bForceAnimate = true;
                }
                else
                {
                    bForceAnimate = false;
                }
            }
        }

        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(bForceAnimate);
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetForceAnimate(bForceAnimate);
        }
    }

    return bForceAnimate;
}

// PC 0x004C54B0
void CCreature::CleanTemporaryStyle(BOOL bForce)
{
    if (m_nTemporaryStyleDuration > 0)
    {
        if (!m_nCombatState || bForce)
        {
            RemoveTemporaryStyle(m_nCurrentStyleIndex);

            int i = 0;
            while (i < m_lStyles.num)
            {
                if (m_lStyles[i]->m_nStyle == m_nPreviousStyle)
                {
                    break;
                }
                i++;
            }

            if (i == m_lStyles.num || !m_lStyles[i]->IsValid())
            {
                m_nCurrentStyleIndex = 0;
            }
            else
            {
                m_nCurrentStyleIndex = i;
            }
        }
        else
        {
            SetStatus(STATUS_TEMPORARY_STYLE_EXPIRED, TRUE, (unsigned long)-1, 2.0f);
            SwitchToPreviousStyle();
        }
    }
}

//
// PC 0x004CF2F0
void CCreature::CheckStyleList()
{
    if (m_nCurrentStyleIndex == -1)
    {
        C2DA* pAppearance = g_pRules->Get2DArrays()->GetAppearanceTable();
        int nStyle = 0;
        if (pAppearance && pAppearance->GetINTEntry(GetAppearanceType(), "StyleSuper", &nStyle))
        {
            AddStyle(nStyle, 1);
            m_nPreviousStyle = -1;
            m_nCurrentStyleIndex = GetStyleIndex(nStyle);
        }
        else
        {
            AddStyle(0, 1);
            m_nPreviousStyle = -1;
            m_nCurrentStyleIndex = GetStyleIndex(nStyle);
        }
    }
    CheckForStyleInitialization();
}

// PC 0x004CED10
void CCreature::CheckForStyleInitialization()
{
    CStyleDescriptorSimple cPrevious;
    for (int i = 0; i < m_lStyles.num; i++)
    {
        if (m_lStyles[i]->IsValid() && m_lStyles[i]->m_bFillByChoices)
        {
            m_lStyles[i]->Init(m_lStyles[i]->m_nStyle, m_lStyles[i]->m_nLevel, m_lStyles[i]->m_nType, GetAppearanceType());

            C2DA* pSuperList = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST);
            int nRow;
            pSuperList->GetINTEntry(m_lStyles[i]->m_nStyle, STYLESUPERLIST_COLUMN_STYLEDATA, &nRow);
            C2DA* pStyles = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEDATA);
            BOOL bUseExcel = FALSE;
            pStyles->GetINTEntry(nRow, "UseExcel", &bUseExcel);
            C2DA* pLevelUp = new C2DA;
            BOOL bFailed = TRUE;
            if (g_pRules->Get2DArrays()->m_bUseExcel && bUseExcel)
            {
                CExoString sWorkbook;
                CExoString sWorksheet;
                pStyles->GetCExoStringEntry(nRow, "Workbook", &sWorkbook);
                pStyles->GetCExoStringEntry(nRow, "LevelUpWorksheet", &sWorksheet);
                bFailed = !pLevelUp->Load2DArray(sWorkbook, sWorksheet);
            }
            if (bFailed)
            {
                CExoString s2DA;
                pStyles->GetCExoStringEntry(nRow, "LevelUp2DA", &s2DA);
                pLevelUp->SetResRef(s2DA, FALSE);
                pLevelUp->Load2DArray();
            }

            // Build the levels of the style again from its first one
            cPrevious = *m_lStyles[i];
            m_lStyles[i]->m_cLevelInfo.Clear();
            ApplyStyleLevelUp(m_lStyles[i], &cPrevious, pLevelUp, 0);
            m_lStyles[i]->m_bFillByChoices = FALSE;
            delete pLevelUp;
        }
    }
}

// PC 0x004B8B70
BOOL CCreature::RemoveStyleRIM(int nStyle)
{
    if (GetAnimBase() != NULL)
    {
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) == NULL && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) == NULL)
        {
            return FALSE;
        }

        CExoString sModelRims(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cModelRims.GetResRefStr());
        CExoString sStuntModel(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cStuntModel.GetResRefStr());
        CExoString sFile("HD0:\\Data\\");

        if (sModelRims != "")
        {
            sFile = sFile + sModelRims;
            g_pExoResMan->RemoveResourceImageFile(sFile);
            m_bStyleRIMLoaded = FALSE;
        }

        if (sStuntModel != "")
        {
            sModelRims = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cVFXRims.GetResRefStr();
            if (sModelRims != "")
            {
                sFile = "HD0:\\Data\\";
                sFile = sFile + sModelRims;
                g_pExoResMan->RemoveResourceImageFile(sFile);
            }
            return TRUE;
        }
    }

    return FALSE;
}

// PC 0x004B8DD0
void CCreature::SetPlotGiver(BOOL bPlotGiver)
{
    m_bPlotGiver = bPlotGiver;
    UpdateIsAllowedToFade(!bPlotGiver);
}

// PC 0x004C5580
void CCreature::UpdateFloatyIcons()
{
    int nIcon = 0;
    if (m_bPlotGiver && !m_nCombatState && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
    {
        nIcon = FLOATY_ICON_PLOT;
    }
    if (m_bHilited)
    {
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetIsInUseRange(m_oidSelf.GetId(), 0.0f, FALSE, FALSE))
        {
            nIcon |= FLOATY_ICON_SELECTED | FLOATY_ICON_IN_RANGE;
        }
        else
        {
            nIcon |= FLOATY_ICON_SELECTED;
        }
    }
    int nPrevious = 0;
    if (m_pPlotGiverEffect)
    {
        nPrevious = FLOATY_ICON_PLOT;
    }
    else if (m_nFloatyIcon == FLOATY_ICON_IMAGE_SELECT)
    {
        nPrevious = FLOATY_ICON_SELECTED;
    }
    else if (m_nFloatyIcon == FLOATY_ICON_IMAGE_SELECT_PLOT)
    {
        nPrevious = FLOATY_ICON_SELECTED | FLOATY_ICON_PLOT;
    }
    else if (m_nFloatyIcon == FLOATY_ICON_IMAGE_SELECT_IN_RANGE)
    {
        nPrevious = FLOATY_ICON_SELECTED | FLOATY_ICON_IN_RANGE;
    }
    if (nIcon != nPrevious)
    {
        if (m_pPlotGiverEffect)
        {
            CCrustEffect::Finish(m_pPlotGiverEffect, FALSE);
            m_pPlotGiverEffect = NULL;
        }
        if (m_nIconFloaty != -1)
        {
            CFloatyManager().KillElementManaged(m_nIconFloaty, CObjectId::INVALID_OID);
            m_nIconFloaty = -1;
        }
        m_nFloatyIcon = -1;
        if (nIcon != 1 && nIcon != 3 && nIcon != 5 && nIcon != 7)
        {
            if (nIcon == FLOATY_ICON_PLOT)
            {
                m_pPlotGiverEffect = CCrustEffect::Create(CRUST_PLOT_GIVER, m_oidSelf, EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
            }
        }
        else
        {
            CFloatyImage cFloaty;
            CResRef cImage;
            if (nIcon == FLOATY_ICON_SELECTED)
            {
                cImage = CResRef("ui_select_a");
                m_nFloatyIcon = FLOATY_ICON_IMAGE_SELECT;
            }
            else if (nIcon == (FLOATY_ICON_SELECTED | FLOATY_ICON_IN_RANGE))
            {
                cImage = CResRef("ui_select_ad");
                m_nFloatyIcon = FLOATY_ICON_IMAGE_SELECT_IN_RANGE;
            }
            else
            {
                cImage = CResRef("ui_select_a1");
                m_nFloatyIcon = FLOATY_ICON_IMAGE_SELECT_PLOT;
            }
            cFloaty.m_cImage = cImage;
            cFloaty.m_fStartHeight = 0.5f;
            cFloaty.m_fEndHeight = 0.5f;
            cFloaty.m_pObject = this;
            cFloaty.m_nHeight = 32;
            cFloaty.m_nWidth = 32;
            m_nIconFloaty = CFloatyManager().AddElementManaged(cFloaty);
        }
    }
    if (m_bTravelGiver && g_pAppBase->GetCampaign()->m_nHexGridSize <= 0)
    {
        if (!m_pTravelGiverEffect)
        {
            m_pTravelGiverEffect = CCrustEffect::Create(CRUST_TRAVEL_GIVER, m_oidSelf, EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
        }
    }
    else if (m_pTravelGiverEffect)
    {
        CCrustEffect::Finish(m_pTravelGiverEffect, FALSE);
        m_pTravelGiverEffect = NULL;
    }
}

// Dead code: not in the PC executable
int CCreature::DetermineRelativePlacement(const CObjectId& oidObject)
{
    CCreature* pCreature = g_pAppBase->GetCampaign()->GetGameObject(oidObject)->AsCCreature();
    if (pCreature)
    {
        Vector vDirection = normalize(pCreature->m_cPositional.m_vPosition - m_cPositional.m_vPosition);
        float fDot = min(1.0f, max(-1.0f, vDirection * m_cPositional.m_vOrientation));
        if (fDot >= 0.0f && fDot < 0.7071067811865)
        {
            return 1;
        }
        if (fDot >= -1.0f && fDot < -0.7071067811865)
        {
            return 2;
        }
        Vector vLeft(-m_cPositional.m_vOrientation.m_fY, m_cPositional.m_vOrientation.m_fX, 0.0f);
        vLeft.Normalize();
        fDot = min(1.0f, max(-1.0f, vDirection * vLeft));
        if (fDot >= 0.0f && fDot < 0.7071067811865)
        {
            return 3;
        }
        if (fDot >= -1.0f && fDot < -0.7071067811865)
        {
            return 4;
        }
    }
    return 0;
}

// Dead code: not in the PC executable
BOOL CCreature::IsObjectInRange(const CObjectId& oidObject, float fRange)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    Vector vDelta = pObject->GetPosition() - m_cPositional.m_vPosition;
    return vDelta * vDelta <= fRange * fRange;
}

// PC 0x004B8DF0
void CCreature::UpdateIsAllowedToFade(bool bAllowed)
{
    if (m_pAnimBase)
    {
        if (m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY))
        {
            m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->SetLODFadingEnabled(bAllowed);
        }
        if (m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD))
        {
            m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD)->SetLODFadingEnabled(bAllowed);
        }
    }
}

// PC 0x004B8E70
void CCreature::SetTravelGiver(BOOL bTravelGiver)
{
    m_bTravelGiver = bTravelGiver;
}

// PC 0x004BEE90
BOOL CCreature::SwitchToPreviousStyle()
{
    if (m_nPreviousStyle == -1)
    {
        m_nPreviousStyle = m_lStyles[0]->m_nStyle;
    }

    int i;
    for (i = 0; i < m_lStyles.num; i++)
    {
        if (m_lStyles[i]->m_nStyle == m_nPreviousStyle)
        {
            break;
        }
    }

    if (i >= m_lStyles.num || !m_lStyles[i]->IsValid())
    {
        m_nPreviousStyle = m_lStyles[0]->m_nStyle;
    }

    return StartStyleSwitch(m_nPreviousStyle, FALSE, TRUE);
}

// PC 0x004C58D0
int CCreature::VerifyDyingIndex(CGameEffect* pEffect)
{
    int nIndex = pEffect->m_nRowIndex;
    if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 || nIndex == 0 || nIndex == 1 || (!AsCPlayerCreature() && GetIsHenchman() != TRUE))
    {
        if (AsCPlayerCreature() || GetIsHenchman() == TRUE)
        {
            nIndex = 9;
            pEffect->m_nRowIndex = 9;
        }
        else if (!g_pAppBase->GetGameOptions()->m_bGore)
        {
            int nLowGoreEffect = 0;
            g_pRules->Get2DArrays()->Get2DA(TWODA_DEATH)->GetINTEntry(nIndex, "LowGoreEffect", &nLowGoreEffect);
            if (nLowGoreEffect > 0)
            {
                nIndex = nLowGoreEffect;
                pEffect->m_nRowIndex = nLowGoreEffect;
            }
        }
        else
        {
            if (!pEffect->m_bScripted && m_bUseDefaultDeath)
            {
                int nDeathType = 0;
                if (g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(GetAppearanceType(), "DeathType", &nDeathType))
                {
                    CDeathType* pDeathType = g_pAppBase->m_cDyingEffects.GetDeathType(nDeathType);
                    if (pDeathType->m_nEffect >= 0)
                    {
                        if (pDeathType->m_nEffect == EFFECT_TYPE_DEATH_ANIMATION || pDeathType->m_nEffect == EFFECT_TYPE_DEATH_ANIMATION_LOOP)
                        {
                            nIndex = pDeathType->m_nEffectParameter;
                            pEffect->m_nRowIndex = nIndex;
                        }
                        else
                        {
                            SetStatus(STATUS_KNOCKED_DOWN, TRUE, -1, 0.0f);
                            CGameEffect* pDeathEffect = g_pAppBase->GetCampaign()->Create2DAEffect(pDeathType->m_nEffect, pDeathType->m_nEffectParameter);
                            pDeathEffect->SetCreator(GetId());
                            ApplyEffect(pDeathEffect, FALSE, FALSE);
                        }
                    }
                }
            }
        }
    }

    return nIndex;
}

// PC 0x004BEFC0
int CCreature::IlluminationCountR(Part* pPart)
{
    int nCount = 0;
    if (!pPart)
    {
        return 0;
    }

    if (pPart->AsPartTriMesh())
    {
        nCount = 1;
    }

    for (int i = 0; i < pPart->m_lstChildren.GetSize(); i++)
    {
        nCount += IlluminationCountR(pPart->m_lstChildren[i]);
    }

    return nCount;
}

// PC 0x004BF020
void CCreature::IlluminationRestoreR(Part* pPart, Vector* pColors, unsigned long& nIndex)
{
    if (pPart)
    {
        if (pPart->AsPartTriMesh())
        {
            ((PartTriMesh*)pPart)->m_vSelfIllumColor = pColors[nIndex];
            nIndex++;
        }

        for (int i = 0; i < pPart->m_lstChildren.GetSize(); i++)
        {
            IlluminationRestoreR(pPart->m_lstChildren[i], pColors, nIndex);
        }
    }
}

// PC 0x004BF0A0
void CCreature::IlluminationSetR(Part* pPart, Vector* pColor, Vector* pSaved, unsigned long& nIndex)
{
    if (pPart)
    {
        if (pPart->AsPartTriMesh())
        {
            pSaved[nIndex] = ((PartTriMesh*)pPart)->m_vSelfIllumColor;
            nIndex++;
            ((PartTriMesh*)pPart)->m_vSelfIllumColor = *pColor;
        }

        for (int i = 0; i < pPart->m_lstChildren.GetSize(); i++)
        {
            IlluminationSetR(pPart->m_lstChildren[i], pColor, pSaved, nIndex);
        }
    }
}

// PC 0x004BF130
void CCreature::IlluminationRestore()
{
    if (m_pAnimBase)
    {
        Gob* pHeadModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD);
        Gob* pBodyModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);

        if (pHeadModel && m_pHeadModelPartIllumination)
        {
            unsigned long nIndex = 0;
            IlluminationRestoreR(pHeadModel->m_pRootPart, m_pHeadModelPartIllumination, nIndex);
            free(m_pHeadModelPartIllumination);
            m_pHeadModelPartIllumination = NULL;
        }

        if (pBodyModel && m_pBodyModelPartIllumination)
        {
            unsigned long nIndex = 0;
            IlluminationRestoreR(pBodyModel->m_pRootPart, m_pBodyModelPartIllumination, nIndex);
            free(m_pBodyModelPartIllumination);
            m_pBodyModelPartIllumination = NULL;
        }
    }

    m_fIlluminationDuration = 0.0f;
    m_vIlluminationColor = Vector(0.0f, 0.0f, 0.0f);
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

// PC 0x004BF220
void CCreature::IlluminationSet(Vector vColor, float fDuration)
{
    IlluminationRestore();

    if (fDuration <= 0.0f)
    {
        m_fIlluminationDuration = 0.0f;
        vColor.m_fX = 0.0f;
        vColor.m_fY = 0.0f;
        vColor.m_fZ = 0.0f;
    }
    else
    {
        if (m_pAnimBase)
        {
            Gob* pHeadModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_HEAD);
            Gob* pBodyModel = m_pAnimBase->GetModel(ANIMBASE_MODEL_BODY);

            if (pHeadModel)
            {
                unsigned int nParts = IlluminationCountR(pHeadModel->m_pRootPart);

                if (nParts > 0)
                {
                    m_pHeadModelPartIllumination = (Vector*)malloc(nParts * sizeof(Vector));
                    EXOASSERTMSG(m_pHeadModelPartIllumination, "CCreature::IlluminationSet : failed to allocate memory for m_pHeadModelPartIllumination");
                    unsigned long nIndex = 0;
                    IlluminationSetR(pHeadModel->m_pRootPart, &vColor, m_pHeadModelPartIllumination, nIndex);
                }
            }

            if (pBodyModel)
            {
                unsigned int nParts = IlluminationCountR(pBodyModel->m_pRootPart);

                if (nParts > 0)
                {
                    m_pBodyModelPartIllumination = (Vector*)malloc(nParts * sizeof(Vector));
                    EXOASSERTMSG(m_pBodyModelPartIllumination, "CCreature::IlluminationSet : failed to allocate memory for m_pBodyModelPartIllumination");
                    unsigned long nIndex = 0;
                    IlluminationSetR(pBodyModel->m_pRootPart, &vColor, m_pBodyModelPartIllumination, nIndex);
                }
            }
        }

        m_fIlluminationDuration = fDuration;
    }

    m_vIlluminationColor = vColor;
}

// PC 0x004C5B00
BOOL CCreature::AttachAreaStuntModel()
{
    BOOL bAttached = FALSE;
    CExoString sStuntModel;
    if (!GetAnimBase())
    {
        return FALSE;
    }
    Gob* pBody = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
    Gob* pHead = GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD);
    if (!pBody)
    {
        return FALSE;
    }
    sStuntModel = g_pAppBase->GetCampaign()->GetActiveArea()->GetResRef().GetResRefStr();
    if (IsStuntModelValid(sStuntModel, pBody, FALSE))
    {
        bAttached = pBody->LoadAddInAnimations(sStuntModel.CStr(), 0) != 0;
        if (pHead && IsStuntModelValid(sStuntModel, pHead, FALSE))
        {
            bAttached = pHead->LoadAddInAnimations(sStuntModel.CStr(), 0) || bAttached;
        }
    }
    BOOL bSupress = CExoResMan::m_sbSupressMissingResources;
    CExoResMan::m_sbSupressMissingResources = TRUE;
    sStuntModel = "S_Area_";
    if (FindModel(sStuntModel.CStr()) && IsStuntModelValid(sStuntModel, pBody, FALSE))
    {
        bAttached = pBody->LoadAddInAnimations(sStuntModel.CStr(), 0) || bAttached;
        if (pHead && IsStuntModelValid(sStuntModel, pHead, FALSE))
        {
            bAttached = pHead->LoadAddInAnimations(sStuntModel.CStr(), 0) || bAttached;
        }
    }
    CExoResMan::m_sbSupressMissingResources = bSupress;
    if (g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(GetAppearanceType(), "AreaStuntModel", &sStuntModel) && IsStuntModelValid(sStuntModel, pBody, FALSE))
    {
        bAttached = pBody->LoadAddInAnimations(sStuntModel.CStr(), 1) && bAttached;
        if (pHead && IsStuntModelValid(sStuntModel, pHead, FALSE))
        {
            bAttached = pHead->LoadAddInAnimations(sStuntModel.CStr(), 1) || bAttached;
        }
    }
    return bAttached;
}

// PC 0x004B8E80
BOOL CCreature::IsBossCreature()
{
    return m_pCombatAI->m_bBoss;
}

// PC 0x004B8E90
void CCreature::ApplyPauseType()
{
    C2DA* pPauseTypes = g_pRules->Get2DArrays()->Get2DA(TWODA_PAUSETYPES);
    if (pPauseTypes)
    {
        int nValue = 0;

        pPauseTypes->GetINTEntry(m_nPauseType, "MoreModFlags", &nValue);
        m_nAnimModFlags |= nValue;

        m_nAnimGroupsToggled = 0;
        unsigned long nBlocked = GetAppearance()->m_nAnimGroupsBlocked;

        pPauseTypes->GetINTEntry(m_nPauseType, "MoreGroupsBlocked", &nValue);
        m_nAnimGroupsToggled ^= nValue & ~nBlocked;

        pPauseTypes->GetINTEntry(m_nPauseType, "LessGroupsBlocked", &nValue);
        m_nAnimGroupsToggled ^= nValue & nBlocked;
    }
}

// PC 0x004B8FD0
BOOL CCreature::IsMoving()
{
    BOOL bMoving = TRUE;
    if (equal(m_cPositional.m_vPosition - m_vFarPosition, Vector(0.0f, 0.0f, 0.0f)))
    {
        bMoving = FALSE;
    }
    return bMoving;
}

// PC 0x004B9040
void CCreature::ControlCreatureAlpha()
{
    if (!g_pAppBase->GetCampaign()->GetCamera() || !g_pAppBase->GetCampaign()->GetPlayerCreature() || !GetAnimBase() || !GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        return;
    }

    if (m_bScriptFade)
    {
        // A script asked for the change; wait until the model has reached it
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha() == m_fDestAlpha)
        {
            m_bScriptFade = 0;
        }
        return;
    }

    if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0)
    {
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha() < m_fDestAlpha)
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(m_fDestAlpha);
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(m_fDestAlpha);
            }
        }
        return;
    }

    Vector vCamera = g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
    Vector vPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition;
    Vector vTop = m_cPositional.m_vPosition;
    vTop.m_fZ += m_pAppearance->GetHeight();
    float fDistance = DistSegSeg(vCamera, vPlayer, m_cPositional.m_vPosition, vTop, NULL, NULL);
    float fRadius = GetPersonalSpace();
    fRadius *= GetPersonalSpace();
    if (fDistance < fRadius)
    {
        // The creature stands between the camera and the player
        if (m_fDestAlpha > MIN_CREATURE_ALPHA)
        {
            float fAlpha = (m_fDestAlpha - MIN_CREATURE_ALPHA) / fRadius * fDistance + MIN_CREATURE_ALPHA;
            GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(fAlpha);
            if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(fAlpha);
            }
            float fPlayerDistance = magnitude(m_cPositional.m_vPosition - g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.m_vPosition);
            if (GetPersonalSpace() > fPlayerDistance && GetCGameObject_AI()->GetCurrentActionId() != ACTION_PLAYANIMATION)
            {
                float fSpeed = 1.0f;
                float fTime = 1.0f;
                int nAnimation = ANIMATION_MAKE_WAY;
                BOOL bBlend = TRUE;
                AddActionToFront(ACTION_PLAYANIMATION, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_INT, &nAnimation, ACTION_PARAMETER_TYPE_FLOAT, &fSpeed, ACTION_PARAMETER_TYPE_FLOAT, &fTime, ACTION_PARAMETER_TYPE_INT, &bBlend);
            }
        }
    }
    else if (GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetModAlpha() < m_fDestAlpha)
    {
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(m_fDestAlpha);
        if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(m_fDestAlpha);
        }
    }
}

// PC 0x004BF3A0
void CCreature::NormalizeHeight(float fHeight)
{
    float fScale = 1.0f;
    C2DA* pAppearance = g_pRules->Get2DArrays()->GetAppearanceTable();
    if (pAppearance)
    {
        if (!pAppearance->GetFLOATEntry(GetAppearanceType(), "CharacterScale", &fScale))
        {
            fScale = 1.0f;
        }

        if (fScale > fHeight)
        {
            if (GetAnimBase())
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetObjectScale(fHeight - (fScale - fHeight), true);
                if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetObjectScale(fHeight - (fScale - fHeight), true);
                }
            }
        }
        else
        {
            if (GetAnimBase())
            {
                GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetObjectScale(fHeight - fScale + fHeight, true);
                if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetObjectScale(fHeight - fScale + fHeight, true);
                }
            }
        }
    }
}

// PC 0x004B9460
void CCreature::ResetHeight()
{
    if (GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetObjectScale(1.0f, true);

        if (GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
        {
            GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetObjectScale(1.0f, true);
        }
    }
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

// Dead code: not in the PC executable
char* SetCreatureIllumination(char* sArguments)
{
    static char sResult[256];
    unsigned long oidCreature;
    Vector vColor(0.0f, 0.0f, 0.0f);
    float fTime;
    if (sscanf(sArguments, "%d (%f,%f,%f) %f", &oidCreature, &vColor.m_fX, &vColor.m_fY, &vColor.m_fZ, &fTime) != 5)
    {
        strcpy(sResult, "SetCreatureIllumination : invalid arguments\n");
        return sResult;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    EXOASSERTMSG(pCampaign, "SetCreatureIllumination : g_pAppBase->GetCampaign() returns NULL");
    CCreature* pCreature = pCampaign->GetCreature(CObjectId(oidCreature));
    if (!pCreature && pCampaign->GetPlayerCreature()->GetId() == oidCreature)
    {
        pCreature = pCampaign->GetPlayerCreature();
    }
    if (!pCreature)
    {
        strcpy(sResult, "SetCreatureIllumination : invalid CreatureID\n");
        return sResult;
    }
    pCreature->IlluminationSet(vColor, fTime);
    strcpy(sResult, "SetCreatureIllumination : success\n");
    return sResult;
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

// Dead code: not in the PC executable
char* RestoreCreatureIllumination(char* sArguments)
{
    static char sResult[256];
    unsigned long oidCreature;
    if (sscanf(sArguments, "%d", &oidCreature) != 1)
    {
        strcpy(sResult, "RestoreCreatureIllumination : invalid argument\n");
        return sResult;
    }
    CCampaign* pCampaign = g_pAppBase->GetCampaign();
    EXOASSERTMSG(pCampaign, "RestoreCreatureIllumination : g_pAppBase->GetCampaign() returns NULL");
    CCreature* pCreature = pCampaign->GetCreature(CObjectId(oidCreature));
    if (!pCreature && pCampaign->GetPlayerCreature()->GetId() == oidCreature)
    {
        pCreature = pCampaign->GetPlayerCreature();
    }
    if (!pCreature)
    {
        strcpy(sResult, "ResetCreatureIllumination : invalid CreatureID\n");
        return sResult;
    }
    pCreature->IlluminationRestore();
    strcpy(sResult, "RestoreCreatureIllumination : success\n");
    return sResult;
}

char* SetPlotGiver(char* sArguments)
{
    BOOL bPlotGiver = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_bPlotGiver;
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetPlotGiver(1 - bPlotGiver);
    if (bPlotGiver)
    {
        return "off";
    }
    return "on";
}
