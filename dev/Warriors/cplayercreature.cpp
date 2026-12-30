///////////////////////////////////////////////////////////////////////////////
//  cplayercreature.cpp
//
//  The creature of the player.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "exoresman.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "aimaster.h"
#include "scriptevent.h"
#include "crules.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "cpanelplayerstatus.h"
#include "cpanelcombathealth.h"
#include "cfloatymanager.h"
#include "ccombatlog.h"
#include "cstore.h"
#include "canimbase.h"
#include "cbehaviorcombatcamera.h"
#include "cinputtypemanager.h"
#include "ctargetingsystem.h"
#include "cstatuslist.h"
#include "ctrigger.h"
#include "camulet.h"
#include "cprojectile.h"
#include "canimationcontroller.h"
#include "cgameeffect.h"
#include "cplayercreature.h"
#include "exotlktable.h"
#include "artplaceable.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "ccombatinput.h"
#include "ccrusteffect.h"
#include "cgameobject_inventory.h"
#include "cpanelingameloop.h"
#include "controllerrumble.h"
#include "carea.h"
#include "cwaypoint.h"
#include "cpanelcurrenthenchman.h"
#include "croom.h"
#include "cameraparameters.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurbehavior.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurscenemanager.h"
#include "cbehaviorcutscenecamera.h"
#include "cbehaviourcamera.h"
#include "ccreatureappearance.h"
#include "../exosound/exosound.h"
#include "../script/script.h"
#include "ccombatanimation.h"
#include "cguifade.h"
#include "cpanelcurrenthenchman.h"
#include "cpanelimprovweapon.h"
#include "ccombatai_npc.h"
#include "worldtimer.h"
#include "cpanelreward.h"
#include "cplayercontrol.h"
#include "Lti/RenderSystem.h"
#include "crebootinfo.h"
#include "cpanelload.h"
#include "cpanelloadingscreen.h"
#include "cpreventgamefromdrawing.h"
#include "cpanelcombatstyleselector.h"
#include "cgameoptions.h"
#include "careamap.h"
#define PLAYER_MAX_JITTER_FRAMES 30

// how the henchman follows the breadcrumbs of the player, out of combat and in it
#define HENCHMAN_UPDATE_INTERVAL        30
#define HENCHMAN_UPDATE_INTERVAL_COMBAT 10
#define HENCHMAN_FOLLOW_DISTANCE        2.0f
#define HENCHMAN_FOLLOW_DISTANCE_COMBAT 1.0f
#define HENCHMAN_RUN_DISTANCE           4.0f

// how the selection follows the objects near the player
#define PASSIVE_SELECTION_TRIGGER_RANGE 9.0f
#define PASSIVE_SELECTION_RANGE         6.0f
#define PASSIVE_SELECTION_HENCHMAN_FACING 0.94f

// what a henchman starts with when the data of a level is loaded
#define HENCHMAN_TAG_PREFIX_LENGTH      5
#define HENCHMAN_FACTION                7
#define HENCHMAN_NEUTRAL_BEHAVIOR       4
#define HENCHMAN_COMBAT_TEMPLATE        13

// the rewards: the texts, the sound and the columns of items.2da they need
#define STATUS_REWARDS_SILENT           81
#define GUISOUND_EXPERIENCE             1
#define FLOATY_TYPE_EXPERIENCE          4
#define TLK_STRREF_FLOATY_EXPERIENCE    59187
#define TLK_STRREF_MONEY_EARNED         85262
#define TLK_STRREF_EXPERIENCE_EARNED    72314
#define ITEMS_COLUMN_ID                 2
#define ITEMS_COLUMN_NAME               6
#define ITEMS_COLUMN_SOUND              9

// how the player fades as the camera comes close
#define PLAYER_EXPLORE_ALPHA            0.4f
#define PLAYER_EXPLORE_FADE_DISTANCE    0.5f
#define PLAYER_COMBAT_ALPHA             0.6f
#define PLAYER_COMBAT_FADE_DISTANCE     0.65f
#define PLAYER_ALPHA_STEP               0.05f

// the animations from the combat stance to the pause, by the highest stat
#define COMBAT_ANIMATION_PAUSE_BODY     188
#define COMBAT_ANIMATION_PAUSE_MIND     189
#define COMBAT_ANIMATION_PAUSE_SPIRIT   190
#define ANIMATION_READY_TO_PAUSE_SPIRIT 278
#define ANIMATION_READY_TO_PAUSE_MIND   279
#define ANIMATION_READY_TO_PAUSE_BODY   280
#define ANIMATION_PLAY_LOOPING          0x2000
#define ANIMATION_PLAY_TRANSITION       1
#define READY_TO_PAUSE_MAX_SPEED        1.8f

// the henchman who may always be chosen
#define HENCHMAN_ZIN_BU                 12

// the column of combatmodes.2da with the status of a mode
#define COMBATMODES_COLUMN_TYPE         8
#define COMBATMODES_COLUMN_STATUS       6
#define COMBATMODES_COLUMN_TEMPLATE     1
#define COMBATMODES_COLUMN_TARGETCLASS  2
#define COMBATMODES_COLUMN_FAVOREDMOVE  3
#define COMBATMODES_COLUMN_FACTION      4
#define COMBATMODES_COLUMN_AVOIDSTATE   5

// where a henchman is placed beside the object he joins
#define HENCHMAN_PLACE_DISTANCE         2.0f
#define HENCHMAN_PLACE_DISTANCE_CLOSE   0.5f
#define HENCHMAN_SAFE_RANGE             20.0f
#define HENCHMAN_YA_ZHEN_RESREF         "j00h_yazhen0"
#define VFX_HENCHMAN_ACTIVATED          8020

// the columns of henchmen.2da with the combat mode a henchman starts with
#define HENCHMEN_COLUMN_BASERESREF      1
#define HENCHMEN_COLUMN_COMBATMODE      2
#define HENCHMEN_COLUMN_COMBATMODETYPE  9
static int GetHenchmenINT(int nHenchman, int nColumn);
// the status that keeps the explore button from using the selection
#define STATUS_EXPLORE_DISABLED 68

// the row of the money sound in the gui sounds table
#define GUISOUND_MONEY 10
#define GUISOUND_LEVEL_UP 4

// the text over a creature that gains a level
#define TLK_STRREF_LEVEL_UP 6173

// the status of the creatures of a combat area while the camera moves to or from the fight
#define STATUS_CAMERA_TRANSITION 63

// the rows of the alignment table
#define ALIGNMENT_COLUMN_START          1
#define ALIGNMENT_COLUMN_END            2
#define ALIGNMENT_COLUMN_IDLEVFX        3
#define ALIGNMENT_COLUMN_GUIVFX         4
#define ALIGNMENT_COLUMN_GUIROOM        5
#define ALIGNMENT_COLUMN_IDLEANIM       6
#define REWARD_COLUMN_REWARDSOUND       4
#define STYLEPOINTS_COLUMN_STYLEPOINTSPERLEVEL 0
#define STYLETYPES_COLUMN_LEVELUP       1
#define STYLESUPERLIST_COLUMN_STYLEDATA 4
#define STYLELEVELUP_COLUMN_NUMCHOICES  0
#define STYLELEVELUP_COLUMN_CHOICES     2
#define STYLEADVANCE_COLUMN_COSTTOLEVELUP 2
#define HENCHMAN_PORTRAITTYPE_GOOD      1
#define HENCHMAN_PORTRAITTYPE_EVIL      2
#define PIXELFLARE_TRANSFORMATION_CLEAR 2
#define ALIGNMENT_NUM_LEVELS 7

// what a new level gives the player
#define PLAYER_LEVEL_STAT_BONUS     10
#define PLAYER_LEVEL_STYLE_POINTS   3

// the stat that stops a style switch, when none does
#define STYLE_SWITCH_STAT_NONE 4

// the texts over the player who lacks the chi or the focus for a style
// The seconds without input after which the camera begins to turn around the player
#define PLAYER_IDLE_TIME                7.0f

#define FLOATY_TYPE_NO_CHI              14
#define FLOATY_TYPE_NO_FOCUS            15
#define TLK_STRREF_NOT_ENOUGH_CHI       113474
#define TLK_STRREF_NOT_ENOUGH_FOCUS     75430

// the actions of the player outside of the combat (CXbInput::GetPCInput)
#define PCACTION_EXPLORE             0
#define PCACTION_RESERVED_4          4
#define PCACTION_PAUSED_PANEL        5
#define PCACTION_FIRST_PERSON        6
#define PCACTION_HEAL                7
#define PCACTION_RESERVED_8          8
#define PCACTION_TAUNT               9
#define PCACTION_MOVE_X              10
#define PCACTION_PAUSE               11
#define PCACTION_BLOCK               13
#define PCACTION_SELECT_NEXT         14
#define PCACTION_SELECT_PREVIOUS     15
#define PCACTION_MENU                16
#define PCACTION_MOVE_Y              17
#define PCACTION_FOCUS               18
#define PCACTION_MAP_MODE            19
#define PCACTION_STYLE_DOWN          20
#define PCACTION_STYLE_LEFT          21
#define PCACTION_STYLE_RIGHT         22
#define PCACTION_STYLE_UP            23
#define PCACTION_STYLE_1             24
#define PCACTION_WALK                34
#define PCACTION_AMULET              35
#define PCACTION_HENCHMEN            36
#define PCACTION_JOURNAL             37
#define PCACTION_MAP_MODE_KEY        38
#define PCACTION_QUICK_LOAD          39
#define PCACTION_QUICK_SAVE          40
#define TLK_STRREF_QUICK_SAVE       130592
#define TLK_STRREF_NO_CHI           113474
#define ANIMATION_TAUNT             218
#define INPUT_CLASS_EXPLORE         5

BOOL g_ltiQuickSave = FALSE;
int g_DIKF6WASUP = 1;
// how far from the start the player may be placed
#define PLAYER_SAFE_RANGE               1000.0f

extern BOOL g_bOverrideStartPosition;
extern const int focusmodefuzzyness;
// the range of the henchman triggers searched around the player
#define HENCHMAN_TRIGGER_RANGE      100.0f
// how far behind the start of a combat its save puts the player
#define COMBAT_RETRY_DISTANCE       1.0f
#define FACTION_PLAYER              0
// the martial styles an old player can start with
#define STYLE_THOUSAND_CUTS         21
#define STYLE_LEAPING_TIGER         23
#define STYLE_WHITE_DEMON           24
#define STYLE_RESERVED25            25  // tested in the place of the white demon
#define STYLE_LEGENDARY_STRIKE      52
#define STATUS_RESERVED30               30
#define CRUST_EFFECT_FOCUS_EMPTY        181
// the updates the camera waits for the end of a combat
#define COMBAT_END_TIMEOUT              300
#define STATUS_RESERVED81               81
extern Vector g_vPlayerStartPosition;

// the special weapons of the inventory, and the one the player always has
#define PLAYER_MAX_SPECIAL_WEAPONS      10
#define INVENTORY_TYPE_SPECIAL_WEAPON   7
#define SPECIAL_WEAPON_DEFAULT          12

// the text over the player when a henchman joins or leaves
#define FLOATY_TYPE_HENCHMAN_STATE          11
#define TLK_STRREF_HENCHMAN_STATE_CHANGED   19880


// the row of effects.2da that raises a fallen henchman
#define EFFECT_2DA_RESURRECTION             35

extern const BOOL EnableDebugMenu = FALSE;
const float CPlayerCreature::IDLE_EFFECT_DELAY = 15.0f;
const float CPlayerCreature::COMBAT_RUN_OVERRIDE_MAX_DISTANCE = 2.5f;
const float CPlayerCreature::COMBAT_RUN_OVERRIDE_MIN_DISTANCE = 2.0f;
const float CPlayerCreature::COMBAT_RUN_OVERRIDE_TIME = 0.25f;
// Set while the player leaves combat
bool g_EndingCombat = false;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004E9700
C2DA* CTwoDimArrays::GetHenchStatesTable()
{
    return m_l2DAs[TWODA_HENCHSTATES];
}

// PC 0x004E9740
void CRewardFeedback::GetAcquiredItem(int nIndex, unsigned short& nItem, int& nCount)
{
    nItem = m_lAcquiredItems[nIndex];
    nCount = 1;
}

// PC 0x004E9790
int CRewardFeedback::GetNewStyle(int nIndex)
{
    return m_lNewStyles[nIndex];
}

// PC 0x004F0390
CPlayerCreature::CPlayerCreature() : m_nTargetFloaty((unsigned int)-1), m_nRepeatedMoves(0), m_nLastInput(0)
{
    SetParents();
    m_pPlayerControl = NULL;
    m_pJournal = NULL;
    m_nExploreCombatState = 0;
    m_sMiniGameAreaTag = "";
    m_sMiniGameWaypoint = "";
    m_oidSelectedObject = CObjectId::INVALID_OID;
    m_nSelectionNth = 0;
    m_bSelectHostile = FALSE;
    m_bSelectionCycled = FALSE;
    m_bFocusModeBlur = 0;
    m_vFarPosition = Vector();
    m_bCameraTransition = 0;
    m_bTargetLock = TRUE;
    m_nMoney = 0;
    m_fRewardDelay = 0.0f;
    m_pCamTransitionManager = NULL;
    m_nIdleEffect = -1;
    m_nIdleAnimation = ANIMATION_PAUSE;
    m_bRestoreCameraPending = FALSE;
    m_bInDialog = FALSE;
    m_bLevelUpFeedback = FALSE;
    m_bLevelUpPending = FALSE;
    m_bCombatRetry = FALSE;
    m_nLastBreadcrumbUpdate = 0;
    m_nLastHenchmanUpdate = 0;
    m_nCombatModeStartTime = 0;
    InitHenchmen();
    SetAILevel(AI_LEVEL_VERY_HIGH);
    m_nBonusStyleType = -1;
    m_bPlaceableInUseRange = FALSE;
    m_bPolymorphed = FALSE;
    m_fBonusStyleDamageModifier = -1.0f;
    m_nCurrentHenchman = HENCHMAN_NONE;
    m_nPreviousHenchman = HENCHMAN_NONE;
    Vector& vPreviousMovement = m_vJitterPreviousMovement;
    vPreviousMovement.m_fX = 0.0f;
    vPreviousMovement.m_fY = 0.0f;
    vPreviousMovement.m_fZ = 0.0f;
    Vector& vPreviousDesiredMovement = m_vJitterPreviousDesiredMovement;
    vPreviousDesiredMovement.m_fX = 0.0f;
    vPreviousDesiredMovement.m_fY = 0.0f;
    vPreviousDesiredMovement.m_fZ = 0.0f;
    m_nJitterFrameCount = 0;
    m_bPreventJitter = FALSE;
    m_bSelectionChanged = FALSE;
    m_nStuckFrames = 0;
    m_bStuckWarped = FALSE;
    m_bIgnoreCreatures = 0;
    m_bReadyToPause = 0;
    m_bIgnoreCombatEndTransition = FALSE;
    m_bWalking = 0;
    m_fPreviousLookInput = 0.0f;
    m_fPreviousTurnInput = 0.0f;
    m_fLookInput = 0.0f;
    m_fTurnInput = 0.0f;
    m_nHeartbeatRumble = -1;
    m_fFocusTimeFactor = -1.0f;
}

// PC 0x004ED840
CPlayerCreature::~CPlayerCreature()
{
    if (m_pCamTransitionManager)
    {
        delete m_pCamTransitionManager;
        m_pCamTransitionManager = NULL;
    }
    while (m_lBreadcrumbs.GetHeadPos())
    {
        delete (Vector*)m_lBreadcrumbs.GetHead();
        m_lBreadcrumbs.RemoveHead();
    }
    m_cPlayerStats.Clean();
    while (m_lGemRepository.GetSize() > 0)
    {
        CGem* pGem = m_lGemRepository[0];
        m_lGemRepository.DelIndex(0);
        if (pGem)
        {
            delete pGem;
        }
    }
    m_lGemRepository.SetSize(0);
}

// PC 0x004E6170
void CPlayerCreature::Clean()
{
    CCreature::Clean();
    delete m_pPlayerControl;
    m_pPlayerControl = NULL;
    delete m_pJournal;
    m_pJournal = NULL;
    m_nExploreCombatState = 0;
    m_nTargetFloaty = (unsigned int)-1;
    m_bCameraTransition = 0;
    m_bReadyToPause = 0;
    m_bIgnoreCombatEndTransition = FALSE;
    m_nIdleEffect = -1;
    m_nIdleAnimation = ANIMATION_PAUSE;
}

// PC 0x004E61F0
void CPlayerCreature::Init()
{
    CCreature::Init();
    m_oidPlayer = CObjectId::INVALID_ID;
    if (m_pJournal == NULL)
    {
        m_pJournal = new CJournal(this);
    }
    m_nDriveState = 0;
    m_bCameraTransition = 0;
    m_bWalking = 0;
    m_fPreviousLookInput = 0.0f;
    m_fPreviousTurnInput = 0.0f;
    m_fLookInput = 0.0f;
    m_fTurnInput = 0.0f;
    SetBonusStyle(-1, -1.0f);
    m_nIdleEffect = -1;
    m_nIdleAnimation = ANIMATION_PAUSE;
}

// PC 0x004EDCF0
BOOL CPlayerCreature::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    BOOL bQuestFound;
    CResList cJournalList;
    CResList cGemList;
    CResList cRecipeList;
    CResList cFeedbackList;
    CResStruct cQuestStruct;
    CResStruct cGemStruct;
    CResStruct cRecipeStruct;
    CResStruct cAmuletStruct;
    CResStruct cProgressStruct;
    CResStruct cHenchmenStruct;
    CResStruct cHenchStoreStruct;
    CResStruct cFeedbackStruct;
    CResRef cQuest;
    int i;
    if (!CCreature::Load(pRes, pStruct))
    {
        return FALSE;
    }
    m_nAppearance = pRes->ReadFieldINT(pStruct, "PlayerOrigApp", bSuccess, 0);
    if (!bSuccess)
    {
        m_nAppearance = CCreature::m_nAppearance;
    }
    GetCGameObject_AI()->SetFaction(FACTION_PLAYER);
    if (m_nCurrentStyleIndex == -1)
    {
        m_nCurrentStyleIndex = 0;
    }

    // a new game with an old player starts with a martial style
    if (g_pAppBase->GetCampaign()->m_nLoadType == CAMPAIGN_LOAD_JADEMASTER)
    {
        for (m_nCurrentStyleIndex = 0; m_nCurrentStyleIndex < m_lStyles.GetSize(); m_nCurrentStyleIndex++)
        {
            if (!m_lStyles[m_nCurrentStyleIndex]->IsValid())
            {
                continue;
            }
            if (m_lStyles[m_nCurrentStyleIndex]->m_nStyle == STYLE_THOUSAND_CUTS || m_lStyles[m_nCurrentStyleIndex]->m_nStyle == STYLE_LEAPING_TIGER ||
                m_lStyles[m_nCurrentStyleIndex]->m_nStyle == STYLE_RESERVED25 || m_lStyles[m_nCurrentStyleIndex]->m_nStyle == STYLE_LEGENDARY_STRIKE)
            {
                break;
            }
        }
        if (m_nCurrentStyleIndex == m_lStyles.GetSize())
        {
            RenderSystem::Log("JADE MASTER LOAD: Player knows no martial styles?!?\n");
            m_nCurrentStyleIndex = 0;
        }
        else
        {
            RenderSystem::Log("JADE MASTER LOAD: Forcing Start Style: ");
            switch (m_lStyles[m_nCurrentStyleIndex]->m_nStyle)
            {
                case STYLE_THOUSAND_CUTS:
                    RenderSystem::Log("Thousand Cuts\n");
                    break;
                case STYLE_LEAPING_TIGER:
                    RenderSystem::Log("Leaping Tiger\n");
                    break;
                case STYLE_WHITE_DEMON:
                    RenderSystem::Log("White Demon\n");
                    break;
                case STYLE_LEGENDARY_STRIKE:
                    RenderSystem::Log("Legendary Strike\n");
                    break;
            }
        }
    }
    unsigned long nArea = pRes->ReadFieldDWORD(pStruct, "CurrentArea", bSuccess, 0);
    if (Kiosk || CoverMount)
    {
        nArea = g_pAppBase->GetCampaign()->GetAreaNumberByTag("jdk_01");
    }
    m_oidSelf.SetArea(nArea);
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        SetFullName(pRes->ReadFieldCExoString(pStruct, "FirstName", bSuccess, ""));
        m_nClass = pRes->ReadFieldBYTE(pStruct, "Class", bSuccess, 0);
        m_nSkinColor = pRes->ReadFieldBYTE(pStruct, "SkinColor", bSuccess, 0);
        m_nHairColor = pRes->ReadFieldBYTE(pStruct, "HairColor", bSuccess, 0);
        m_nTatoo1Color = pRes->ReadFieldBYTE(pStruct, "Tatoo1Color", bSuccess, 0);
        m_nTatoo2Color = pRes->ReadFieldBYTE(pStruct, "Tatoo2Color", bSuccess, 0);
        m_sSoundSet = pRes->ReadFieldCExoString(pStruct, "SoundSet", bSuccess, "");
    }
    m_nExperience = pRes->ReadFieldDWORD(pStruct, "CurrentXP", bSuccess, 0);
    m_nLevel = pRes->ReadFieldBYTE(pStruct, "Level", bSuccess, 0);
    m_bPolymorphed = pRes->ReadFieldINT(pStruct, "Polymorphed", bSuccess, 0);
    m_bLockCurrentHenchman = pRes->ReadFieldINT(pStruct, "HenchLock", bSuccess, 0);
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW)
    {
        CResStruct cMapStruct;
        if (pRes->GetStructFromStruct(&cMapStruct, pStruct, "Map"))
        {
            for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
            {
                CExoString sLabel("Map");
                sLabel += CExoString(nSlot + 1);
                m_cStyleMapping.m_anStyle[nSlot] = pRes->ReadFieldDWORD(&cMapStruct, sLabel.CStr(), bSuccess, (unsigned int)-1);
                if (!bSuccess && nSlot <= 3)
                {
                    // the first four slots had names of their own once
                    switch (nSlot)
                    {
                        case 0:
                            m_cStyleMapping.m_anStyle[nSlot] = pRes->ReadFieldDWORD(&cMapStruct, "MapUp", bSuccess, (unsigned int)-1);
                            break;
                        case 1:
                            m_cStyleMapping.m_anStyle[nSlot] = pRes->ReadFieldDWORD(&cMapStruct, "MapDown", bSuccess, (unsigned int)-1);
                            break;
                        case 2:
                            m_cStyleMapping.m_anStyle[nSlot] = pRes->ReadFieldDWORD(&cMapStruct, "MapLeft", bSuccess, (unsigned int)-1);
                            break;
                        case 3:
                            m_cStyleMapping.m_anStyle[nSlot] = pRes->ReadFieldDWORD(&cMapStruct, "MapRight", bSuccess, (unsigned int)-1);
                            break;
                    }
                }
            }
            m_cStyleMapping.m_nCurrentSlot = pRes->ReadFieldDWORD(&cMapStruct, "MapCurrent", bSuccess, 0);
            m_cStyleMapping.m_nCombatStylePoints = pRes->ReadFieldDWORD(&cMapStruct, "MapAvailablePoints", bSuccess, 0);
        }
        CResStruct cStatsStruct;
        if (!pRes->GetStructFromStruct(&cStatsStruct, pStruct, "Stats"))
        {
            return FALSE;
        }
        m_nBody = pRes->ReadFieldDWORD(&cStatsStruct, "Body", bSuccess, 0);
        m_nMind = pRes->ReadFieldDWORD(&cStatsStruct, "Mind", bSuccess, 0);
        m_nSpirit = pRes->ReadFieldDWORD(&cStatsStruct, "Spirit", bSuccess, 0);
        m_nHealthBase = pRes->ReadFieldDWORD(&cStatsStruct, "HealthBase", bSuccess, 0);
        m_nChiBase = pRes->ReadFieldDWORD(&cStatsStruct, "ChiBase", bSuccess, 0);
        m_nDrunkBase = pRes->ReadFieldDWORD(&cStatsStruct, "DrunkBase", bSuccess, 0);
        m_nUnspentStylePoints = pRes->ReadFieldDWORD(&cStatsStruct, "UnassignedPts", bSuccess, 0);
        m_nMoney = pRes->ReadFieldDWORD(&cStatsStruct, "Gold", bSuccess, 0);
        CResStruct cLooksStruct;
        if (!pRes->GetStructFromStruct(&cLooksStruct, pStruct, "Looks"))
        {
            return FALSE;
        }
        m_nGender = pRes->ReadFieldBYTE(&cLooksStruct, "Gender", bSuccess, 0);
    }
    if (!m_pJournal)
    {
        m_pJournal = new CJournal(this);
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_JADEMASTER && pRes->GetList(&cJournalList, pStruct, "Journal"))
    {
        int nQuests = pRes->GetListCount(&cJournalList);
        for (i = 0; i < nQuests; i++)
        {
            pRes->GetListElement(&cQuestStruct, &cJournalList, i);
            cQuest = pRes->ReadFieldCResRef(&cQuestStruct, "Quest", bQuestFound, "");
            if (bQuestFound)
            {
                m_pJournal->AddQuest(cQuest);
            }
            else
            {
                m_pJournal->AddQuest(&cQuestStruct, pRes);
            }
        }
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_JADEMASTER && pRes->GetList(&cGemList, pStruct, "Gems"))
    {
        int nGems = pRes->GetListCount(&cGemList);
        for (i = 0; i < nGems; i++)
        {
            CGem* pGem = new CGem();
            pRes->GetListElement(&cGemStruct, &cGemList, i);
            pGem->Load(pRes, &cGemStruct);
            m_lGemRepository.Add(pGem);
        }
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_JADEMASTER && pRes->GetStructFromStruct(&cAmuletStruct, pStruct, "Amulet"))
    {
        m_cAmulet.m_pPlayer = this;
        m_cAmulet.Load(pRes, &cAmuletStruct);
    }
    if (pRes->GetList(&cRecipeList, pStruct, "Recipes"))
    {
        int nRecipes = pRes->GetListCount(&cRecipeList);
        m_lKnownRecipes.SetSize(0);
        for (i = 0; i < nRecipes; i++)
        {
            pRes->GetListElement(&cRecipeStruct, &cRecipeList, i);
            m_lKnownRecipes.Add(pRes->ReadFieldINT(&cRecipeStruct, "Recipe", bSuccess, 0));
        }
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_NEW && pRes->GetStructFromStruct(&cProgressStruct, pStruct, "Progress"))
    {
        m_cPlayerStats.Load(pRes, &cProgressStruct);
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_JADEMASTER)
    {
        if (pRes->GetStructFromStruct(&cHenchmenStruct, pStruct, "Henchmen"))
        {
            LoadHenchmanData(pRes, &cHenchmenStruct);
        }
        if (pRes->GetStructFromStruct(&cHenchStoreStruct, pStruct, "HenchStore"))
        {
            LoadHenchmanStore(pRes, &cHenchStoreStruct);
        }
    }
    if (g_pAppBase->GetCampaign()->m_nLoadType != CAMPAIGN_LOAD_JADEMASTER)
    {
        m_cRewardFeedback.Clear();
        if (pRes->GetList(&cFeedbackList, pStruct, "FeedbackItemList"))
        {
            int nItems = pRes->GetListCount(&cFeedbackList);
            for (i = 0; i < nItems; i++)
            {
                pRes->GetListElement(&cFeedbackStruct, &cFeedbackList, i);
                unsigned short nItem = pRes->ReadFieldWORD(&cFeedbackStruct, "FBPlotItemID", bSuccess, 0);
                if (nItem && pRes->ReadFieldINT(&cFeedbackStruct, "FBPlotItemCount", bSuccess, 0) > 0)
                {
                    AddAcquiredItem(nItem);
                }
            }
        }
        int nExperience = pRes->ReadFieldINT(pStruct, "FeedbackXP", bSuccess, 0);
        if (m_cRewardFeedback.m_cExperienceEarned.m_nAmount >= 0)
        {
            nExperience += m_cRewardFeedback.m_cExperienceEarned.m_nAmount;
        }
        m_cRewardFeedback.m_cExperienceEarned.m_nAmount = nExperience;
        m_cRewardFeedback.m_nMoneyEarned += pRes->ReadFieldINT(pStruct, "FeedbackSilver", bSuccess, 0);
    }
    return TRUE;
}

// PC 0x004E98D0
BOOL CPlayerCreature::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cJournalList;
    CResList cGemList;
    CResList cRecipeList;
    CResList cFeedbackList;
    CResStruct cQuestStruct;
    CResStruct cGemStruct;
    CResStruct cRecipeStruct;
    CResStruct cAmuletStruct;
    CResStruct cProgressStruct;
    CResStruct cHenchmenStruct;
    CResStruct cHenchStoreStruct;
    CResStruct cFeedbackStruct;
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Vector vOrientation(0.0f, 0.0f, 0.0f);
    CAmulet* pAmulet = &m_cAmulet;
    if (pAmulet && m_cAmulet.GetState())
    {
        pAmulet->SubtractGemEffects();
    }

    // a save made for another try at a combat stands outside of the combat area
    if (m_bCombatRetry)
    {
        vPosition = m_cPositional.m_vPosition;
        vOrientation = m_cPositional.m_vOrientation;
        Vector vDirection = normalize(m_vCombatRetryOrientation) * -1.0f;
        vDirection *= COMBAT_RETRY_DISTANCE;
        CWalkHitInfo cHitInfo;
        cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_DRIVABLE;
        Vector vSafe(0.0f, 0.0f, 0.0f);
        if (g_pAppBase->GetCampaign()->GetActiveArea()->ComputeSafeLocationInDirection(m_vCombatRetryPosition + vDirection, vDirection, COMBAT_RETRY_DISTANCE, &m_cPathInfo, TRUE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE))
        {
            SetPositionFar(m_vCombatRetryPosition + vDirection, TRUE);
        }
        else
        {
            SetPositionFar(vSafe, TRUE);
        }
    }
    if (!CCreature::Save(pRes, pStruct))
    {
        return FALSE;
    }
    if (m_bCombatRetry)
    {
        SetPositionFar(vPosition, TRUE);
        SetOrientationFar(vOrientation);
        m_bCombatRetry = FALSE;
    }
    BOOL bSuccess;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    pRes->WriteFieldDWORD(pStruct, g_pAppBase->GetCampaign()->GetAreaNumberByTag(pArea->m_sTag), "CurrentArea", 0);
    pRes->WriteFieldINT(pStruct, m_nAppearance, "PlayerOrigApp");
    if (m_sMiniGameAreaTag != "")
    {
        pRes->WriteFieldCExoString(pStruct, m_sMiniGameAreaTag, "PendingArea");
        pRes->WriteFieldCExoString(pStruct, m_sMiniGameWaypoint, "PendingWP", "");
        pRes->WriteFieldCExoString(pStruct, GetArea()->GetTag(), "PendingAreaFrom", "");
    }
    pRes->WriteFieldCExoString(pStruct, m_lsFullName.GetString(0), "FirstName", "");
    pRes->WriteFieldDWORD(pStruct, m_nExperience, "CurrentXP", 0);
    pRes->WriteFieldBYTE(pStruct, m_nLevel, "Level", 0);
    pRes->WriteFieldBYTE(pStruct, m_nClass, "Class", 0);
    pRes->WriteFieldBYTE(pStruct, m_nSkinColor, "SkinColor", 0);
    pRes->WriteFieldBYTE(pStruct, m_nHairColor, "HairColor", 0);
    pRes->WriteFieldBYTE(pStruct, m_nTatoo1Color, "Tatoo1Color", 0);
    pRes->WriteFieldBYTE(pStruct, m_nTatoo2Color, "Tatoo2Color", 0);
    pRes->WriteFieldCExoString(pStruct, m_sSoundSet, "SoundSet", "");
    pRes->WriteFieldINT(pStruct, m_bPolymorphed, "Polymorphed", 0);
    pRes->WriteFieldINT(pStruct, m_bLockCurrentHenchman, "HenchLock", 0);
    CResStruct cMapStruct;
    if (pRes->AddStructToStruct(&cMapStruct, pStruct, "Map", 0))
    {
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            CExoString sLabel("Map");
            sLabel += CExoString(nSlot + 1);
            pRes->WriteFieldDWORD(&cMapStruct, m_cStyleMapping.m_anStyle[nSlot], sLabel.CStr());
        }
        pRes->WriteFieldDWORD(&cMapStruct, m_cStyleMapping.m_nCurrentSlot, "MapCurrent", 0);
        pRes->WriteFieldDWORD(&cMapStruct, m_cStyleMapping.m_nCombatStylePoints, "MapAvailablePoints", 0);
    }
    CResStruct cStatsStruct;
    if (!pRes->GetStructFromStruct(&cStatsStruct, pStruct, "Stats") && !pRes->AddStructToStruct(&cStatsStruct, pStruct, "Stats", 0))
    {
        return FALSE;
    }
    pRes->WriteFieldDWORD(&cStatsStruct, m_nBody, "Body", 0);
    pRes->WriteFieldDWORD(&cStatsStruct, m_nMind, "Mind", 0);
    pRes->WriteFieldDWORD(&cStatsStruct, m_nSpirit, "Spirit", 0);
    pRes->WriteFieldDWORD(&cStatsStruct, m_nHealthBase, "HealthBase", 0);
    pRes->WriteFieldDWORD(&cStatsStruct, m_nChiBase, "ChiBase", 0);
    pRes->WriteFieldDWORD(&cStatsStruct, m_nDrunkBase, "DrunkBase", 0);
    pRes->WriteFieldDWORD(&cStatsStruct, m_nUnspentStylePoints, "UnassignedPts", 0);
    pRes->WriteFieldDWORD(&cStatsStruct, m_nMoney, "Gold", 0);
    CResStruct cLooksStruct;
    if (!pRes->AddStructToStruct(&cLooksStruct, pStruct, "Looks", 0))
    {
        return FALSE;
    }
    bSuccess = pRes->WriteFieldBYTE(&cLooksStruct, m_nGender, "Gender", 0);
    int nQuests = m_pJournal == NULL ? 0 : m_pJournal->m_lstQuests.GetSize();
    if (!pRes->AddList(&cJournalList, pStruct, "Journal"))
    {
        return FALSE;
    }
    int i;
    for (i = 0; i < nQuests; i++)
    {
        pRes->AddListElement(&cQuestStruct, &cJournalList, 0);
        m_pJournal->SaveQuest(&cQuestStruct, pRes, i);
    }
    if (m_lGemRepository.GetSize() > 0)
    {
        if (!pRes->AddList(&cGemList, pStruct, "Gems"))
        {
            return FALSE;
        }
        for (i = 0; i < m_lGemRepository.GetSize(); i++)
        {
            pRes->AddListElement(&cGemStruct, &cGemList, 0);
            CGem* pGem = m_lGemRepository[i];
            if (pGem->m_nItemId)
            {
                pGem->Save(pRes, &cGemStruct);
            }
        }
    }
    if (pAmulet && pRes->AddStructToStruct(&cAmuletStruct, pStruct, "Amulet", 0))
    {
        pAmulet->Save(pRes, &cAmuletStruct);
    }
    if (m_lKnownRecipes.GetSize() && pRes->AddList(&cRecipeList, pStruct, "Recipes"))
    {
        for (i = 0; i < m_lKnownRecipes.GetSize(); i++)
        {
            pRes->AddListElement(&cRecipeStruct, &cRecipeList, 0);
            pRes->WriteFieldINT(&cRecipeStruct, m_lKnownRecipes[i], "Recipe", 0);
        }
    }
    if (pRes->AddStructToStruct(&cProgressStruct, pStruct, "Progress", 0))
    {
        m_cPlayerStats.Save(pRes, &cProgressStruct);
    }
    if (pRes->AddStructToStruct(&cHenchmenStruct, pStruct, "Henchmen", 0))
    {
        SaveHenchmanData(pRes, &cHenchmenStruct);
    }
    if (g_pAppBase->GetCampaign()->FindObjectInTagLookup(HENCHMAN_STORE_COPY_TAG, 0, 0) != CObjectId::INVALID_OID.GetId())
    {
        if (pRes->AddStructToStruct(&cHenchStoreStruct, pStruct, "HenchStore", 0))
        {
            SaveHenchmanStore(pRes, &cHenchStoreStruct);
        }
    }

    // the rewards that were not shown yet
    if (m_cRewardFeedback.m_lAcquiredItems.GetSize() > 0)
    {
        if (!pRes->AddList(&cFeedbackList, pStruct, "FeedbackItemList"))
        {
            return FALSE;
        }
        for (i = 0; i < m_cRewardFeedback.m_lAcquiredItems.GetSize(); i++)
        {
            pRes->AddListElement(&cFeedbackStruct, &cFeedbackList, 0);
            unsigned short nItem = m_cRewardFeedback.m_lAcquiredItems[i];
            if (nItem)
            {
                pRes->WriteFieldWORD(&cFeedbackStruct, nItem, "FBPlotItemID");
                pRes->WriteFieldINT(&cFeedbackStruct, 1, "FBPlotItemCount");
            }
        }
    }
    if (m_cRewardFeedback.m_cExperienceEarned.m_nAmount > 0)
    {
        bSuccess = pRes->WriteFieldINT(pStruct, m_cRewardFeedback.m_cExperienceEarned.m_nAmount, "FeedbackXP", 0);
    }
    if (m_cRewardFeedback.m_nMoneyEarned > 0)
    {
        bSuccess = pRes->WriteFieldINT(pStruct, m_cRewardFeedback.m_nMoneyEarned, "FeedbackSilver", 0);
    }
    return bSuccess;
}

// PC 0x004F4F80
void CPlayerCreature::Transform(int nAppearance, int nHeadType)
{
    CCreature::Transform(nAppearance, nHeadType);
    if (AsCPlayerCreature())
    {
        CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
        CAurScene* pScene = GetArea()->GetScene();
        pCamera->AttachToScene(pScene, 3);
        g_pAppBase->AttachPlayerCreatureToArea(pCamera);
        m_pCamTransitionManager->ReAttachPlayer();
        CPanelCombatHealth* pPanel = (CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH);
        if (pPanel)
        {
            pPanel->UpdateStats();
        }
        if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
        {
            SetCameraBehavior(BEHAVIOUR_TYPE_EXPLORE_CAMERA, NULL);
        }
        else if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_COMBAT_CAMERA)
        {
            m_pCamTransitionManager->m_pCombatCamera->SetCombatCameraBehavior(COMBAT_CAMERA_BEHAVIOR_TRANSFORMATION, FALSE);
        }
        CObjectId oidTarget = m_cTargetingSystem.GetMainCombatTarget();
        m_pCamTransitionManager->m_pCombatCamera->SetTargets(m_oidSelf, oidTarget, TRUE);
    }
}

// PC 0x004F20D0
void CPlayerCreature::Activate(CExoString const& sWaypoint)
{
    Vector vSafe(0.0f, 0.0f, 0.0f);
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    if (pArea->m_oidSelf != GetArea()->GetId())
    {
        m_oidSelf.SetArea(pArea->m_oidSelf.GetArea());
    }
    m_cPathInfo.m_pCreature = this;
    CExoString sModel;
    C2DA* pPlayers;
    if (Kiosk)
    {
        pPlayers = new C2DA("jdk_players", FALSE);
    }
    else
    {
        pPlayers = new C2DA("players", FALSE);
    }
    pPlayers->Load2DArray();
    pPlayers->GetCExoStringEntry(GetAppearanceType(), "Model", &sModel);
    pPlayers->Unload2DArray();
    delete pPlayers;
    if (!sModel.IsEmpty())
    {
        CExoString sFile = CExoString("HD0:\\Data\\") + sModel;
        g_pExoResMan->AddResourceImageFile(sFile, FALSE, FALSE, TRUE);
    }
    m_nSelectionFloaty = (unsigned int)-1;
    m_bSelectionFloaty = FALSE;
    if (!sWaypoint.IsEmpty())
    {
        CObjectId oidWaypoint = g_pAppBase->GetCampaign()->FindObjectInTagLookup(sWaypoint, 0, 0);
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidWaypoint);
        if (pObject && pObject->GetArea() == pArea)
        {
            CWaypoint* pWaypoint = pObject->AsCWaypoint();
            if (pWaypoint)
            {
                GetCGameObject_Positional()->SetPosition(pWaypoint->m_cPositional.m_vPosition);
                SetOrientationFar(pWaypoint->m_cPositional.m_vOrientation);
            }
        }
    }
    CCreature::Activate();
    Vector vPosition;
    if (g_bOverrideStartPosition == TRUE)
    {
        vPosition = g_vPlayerStartPosition;
    }
    else
    {
        vPosition = GetPosition();
    }
    CWalkHitInfo cHitInfo;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_DRIVABLE;
    if (pArea->ComputeSafeLocation(vPosition, PLAYER_SAFE_RANGE, &m_cPathInfo, FALSE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE) == TRUE)
    {
        SetPositionFar(vSafe, TRUE);
    }
    EXOWARNING(GetAnimBase(), "CArea::ActivateArea(): No AnimBase for PLAYER! Crashy crashy!");
    CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
    pCamera->AttachToScene(pArea->GetScene(), 3);
    g_pAppBase->AttachPlayerCreatureToArea(pCamera);
    CPanelCombatHealth* pHealth = (CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH);
    if (pHealth)
    {
        pHealth->UpdateStats();
    }

    // the camera follows the player from the start of the area
    if (m_pCamTransitionManager == NULL)
    {
        m_pCamTransitionManager = new CCamTransitionManager(this);
    }
    GetCamTransitionManager()->m_bInstant = true;
    GetCamTransitionManager()->m_bSetPosition = true;
    SetCameraBehavior(BEHAVIOUR_TYPE_EXPLORE_CAMERA, NULL);

    // the rooms are drawn by the visibility list of the layout, if it has one


    BOOL bVisibility = FALSE;
    m_nRoom = -1;
    if (pArea->m_nRooms > 0)
    {
        CAurScene* pScene = pArea->m_pScene;
        bVisibility = pScene->LoadVisibility(pArea->GetLayout()->GetResRefStr());
    }
    if (bVisibility)
    {
        m_nRoom = pArea->GetRoomIndex(pCamera->GetPosition());
        if (m_nRoom < 0)
        {
            m_nRoom = pArea->GetRoomIndex(m_cPositional.m_vPosition);
        }
        EXOASSERTMSG(m_nRoom >= 0, "Neither player nor camera is in a room.");
        pArea->m_pScene->SetCurrentRoom(m_nRoom);
        pArea->OnEnterNewRoom(NULL, pArea->GetRoom(m_nRoom), TRUE);
    }
    else
    {
        pArea->m_pScene->SetCurrentRoom(-1);
    }

    g_pExoSound->StartMusic();
    m_nLastBreadcrumbUpdate = 0;
    m_nLastHenchmanUpdate = 0;
    m_nCombatModeStartTime = 0;
    if (m_nCurrentHenchman != HENCHMAN_NONE && m_aHenchmen[m_nCurrentHenchman].m_pStates[m_aHenchmen[m_nCurrentHenchman].m_nSubtype])
    {
        Vector vHenchmanPosition = m_cPositional.m_vPosition;
        Vector vHenchmanOrientation = m_cPositional.m_vOrientation;
        ActivateHenchman(m_nCurrentHenchman, m_aHenchmen[m_nCurrentHenchman].m_nSubtype, vHenchmanPosition, vHenchmanOrientation, TRUE, m_oidSelf, TRUE, TRUE);
    }
    UpdateHeartbeatFeedback();
    CExoString sSoundSet;
    g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(GetAppearanceType(), "DefaultSoundSet", &sSoundSet);
    SoundSource_SetSoundSet(sSoundSet);
}

char* SetPlayerTrail(char* sArguments)
{
    BOOL bEnable = atoi(sArguments) != 0;
    if (!g_pAppBase->GetCampaign())
    {
        return "No Campaign!";
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (!pPlayer)
    {
        return "No Player!";
    }
    if (pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
    {
        pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetMotionTrail(bEnable);
    }
    if (pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
    {
        pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetMotionTrail(bEnable);
    }
    return "Success!";
}

// PC 0x004EA470
void CPlayerCreature::Deactivate(BOOL bKeepActive)
{
    StopHeartbeatFeedback();
    ClearPassiveSelection(TRUE);
    GetArea()->m_pCurrentRoom = NULL;
    CCreature::Deactivate(bKeepActive);
    if (m_pAnimBase)
    {
        m_pAnimBase->UnloadModel(ANIMBASE_MODEL_HEAD);
    }
    delete m_pAnimBase;
    m_pAnimBase = NULL;
    if (m_pCamTransitionManager)
    {
        delete m_pCamTransitionManager;
        m_pCamTransitionManager = NULL;
    }
}

// PC 0x004EA530
void CPlayerCreature::DoPassiveSelection()
{
    static BOOL bUpdate = TRUE;
    CObjectId oidSelection;
    bUpdate = !bUpdate;
    CGameObject* pTrigger = NULL;
    if (!g_pAppBase->IsPlayerInCombatState())
    {
        CCampaign* pCampaign = g_pAppBase->GetCampaign();
        if (pCampaign->m_nHexGridSize <= 0)
        {
            if (bUpdate != TRUE)
            {
                return;
            }
            CArea* pArea = pCampaign->GetActiveArea();
            CGameObject* pSelected = g_pAppBase->GetCampaign()->GetGameObject(m_oidSelectedObject);
            CObjectId oidTrigger = g_pAppBase->GetCampaign()->m_lTriggers.GetNearest(m_cPositional.m_vPosition, PASSIVE_SELECTION_TRIGGER_RANGE, 0, FALSE);
            pTrigger = g_pAppBase->GetCampaign()->GetGameObject(oidTrigger);
            if (pTrigger && pTrigger->AsCTrigger()->GetTransitionText().GetString(0) != "")
            {
                pTrigger->Hilite();
            }
            else if (!(pSelected && pSelected->AsCArtPlaceable() && pSelected->AsCArtPlaceable()->IsAreaTransition()))
            {
                if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))
                {
                    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_AREA_TRANSITION);
                }
            }
            m_bPlaceableInUseRange = TRUE;
            oidSelection = pArea->GetNearestSelectable(m_cPositional.m_vPosition, PASSIVE_SELECTION_RANGE, m_nSelectionNth, GetAppearance()->GetHeadHeightOffset(), m_oidSelf, m_bSelectHostile);
            m_bPlaceableInUseRange = FALSE;
            if (oidSelection != m_oidSelectedObject && !m_bSelectionCycled)
            {
                CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidSelection);
                BOOL bHenchman = pObject && pObject->AsCCreature() && IsCurrentlySelectedHenchman(pObject->AsCCreature());
                if (pSelected && !bHenchman)
                {
                    pSelected->Unhilite();
                    if (pSelected->AsCArtPlaceable())
                    {
                        pSelected->AsCArtPlaceable()->m_bInUseRange = FALSE;
                    }
                }
                else if (bHenchman)
                {
                    if (pSelected)
                    {
                        m_nSelectionNth++;
                        oidSelection = pArea->GetNearestSelectable(m_cPositional.m_vPosition, PASSIVE_SELECTION_RANGE, m_nSelectionNth, m_pAppearance->GetHeadHeightOffset(), m_oidSelf, FALSE);
                    }
                    else
                    {
                        CCreature* pCreature = pObject->AsCCreature();
                        Vector vToHenchman = pCreature->m_cPositional.m_vPosition - m_cPositional.m_vPosition;
                        vToHenchman.FastNormalize();
                        if (vToHenchman * m_cPositional.m_vOrientation < PASSIVE_SELECTION_HENCHMAN_FACING)
                        {
                            oidSelection = CObjectId::INVALID_OID;
                        }
                    }
                }
            }
            CGameObject* pNewSelected;
            if (oidSelection != CObjectId::INVALID_OID)
            {
                pNewSelected = g_pAppBase->GetCampaign()->GetGameObject(oidSelection);
            }
            else
            {
                pNewSelected = NULL;
            }
            if (pSelected && pSelected != pNewSelected)
            {
                pSelected->Unhilite();
                if (pSelected->AsCArtPlaceable())
                {
                    pSelected->AsCArtPlaceable()->m_bInUseRange = FALSE;
                }
            }
            if (pNewSelected)
            {
                if (pNewSelected->IsActive())
                {
                    pNewSelected->Hilite();
                    if (pNewSelected->AsCArtPlaceable())
                    {
                        pNewSelected->AsCArtPlaceable()->m_bInUseRange = TRUE;
                    }
                    ((CPanelCurrentSelectedObject*)g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject)->SetCurrentSelectedObject(pNewSelected);
                }
                m_oidSelectedObject = oidSelection;
            }
            else
            {
                m_nSelectionNth = 0;
                ClearPassiveSelection(TRUE);
            }
            m_bSelectionCycled = FALSE;
            m_bSelectHostile = FALSE;
            return;
        }
    }
    m_bSelectionCycled = FALSE;
    m_bSelectHostile = FALSE;
}

// PC 0x004E62B0
void CPlayerCreature::ClearPassiveSelection(BOOL bUpdatePanel)
{
    if (m_oidSelectedObject != CObjectId::INVALID_OID)
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidSelectedObject);
        if (pObject && bUpdatePanel)
        {
            pObject->Unhilite();
            ((CPanelCurrentSelectedObject*)g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject)->SetCurrentSelectedObject(NULL);
        }
        m_oidSelectedObject = CObjectId::INVALID_OID;
    }
    else
    {
        if (bUpdatePanel)
        {
            CPanelCurrentSelectedObject* pPanel = (CPanelCurrentSelectedObject*)g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject;
            pPanel->SetCurrentSelectedObject(NULL);
        }
        m_oidSelectedObject = CObjectId::INVALID_OID;
        if (m_nSelectionFloaty != (unsigned int)-1)
        {
            CFloatyManager().KillElementManaged(m_nSelectionFloaty, CObjectId::INVALID_OID);
            m_bSelectionFloaty = FALSE;
            m_nSelectionFloaty = (unsigned int)-1;
        }
    }
    m_bSelectionChanged = TRUE;
}

// PC 0x004E63C0
CObjectId CPlayerCreature::GetSelectedObjectId()
{
    return m_oidSelectedObject;
}

// PC 0x004E63E0
void CPlayerCreature::OnExploreButtonAction()
{
    if (m_oidSelectedObject != CObjectId::INVALID_OID && !GetStatus(STATUS_EXPLORE_DISABLED))
    {
        CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidSelectedObject);
        if (pObject)
        {
            CScriptEvent* pScriptEvent = new CScriptEvent;
            pScriptEvent->m_nType = SCRIPTEVENT_TYPE_CLICKED;
            pScriptEvent->SetObjectID(0, m_oidSelf.m_nId);
            g_pAppBase->GetAIMaster()->AddEventDeltaTime(0, 0, m_oidSelf, pObject->m_oidSelf, CAIMaster::EVENT_SIGNAL_EVENT, pScriptEvent);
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

// PC 0x004F2880
void CPlayerCreature::Update()
{
    if (m_bFirstUpdate && m_nUnspentStylePoints && !m_bPolymorphed)
    {
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
        {
            ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_LEVEL_UP, 0.0f, 0, NULL, -1);
        }
        CFloatyText cFloaty;
        cFloaty.m_pObject = this;
        cFloaty.m_fDuration = 4.0f;
        cFloaty.m_fStartHeight = 0.0f;
        cFloaty.m_fEndHeight = 0.0f;
        cFloaty.SetText(TLK_STRREF_LEVEL_UP);
        cFloaty.m_bFade = 1;
        CFloatyManager().AddElementFireAndForget(cFloaty);
        m_bLevelUpFeedback = FALSE;
        CPanelInGameLoop::SetCurrentTab(0);
    }
    CCreature::Update();
    m_cExperienceFeedback.ProcessFeedback(this);
    if (m_pCamTransitionManager)
    {
        m_pCamTransitionManager->UpdateCameraPointers();
        if (m_bCameraTransition && !m_pCamTransitionManager->GetOrbitCamera()->m_bActive)
        {
            m_pCamTransitionManager->EndTransition();
            m_bCameraTransition = FALSE;
        }
        m_pCamTransitionManager->CheckPlayerIdle();
        ControlPlayerAlpha();
    }
    if (GetPlayerControl())
    {
        if (!IsBadlyInjured()) // a badly injured player only walks
        {
            float fSpeed = GetAppearance()->m_fDriveMaxSpeed;
            ((CPlayerControlCamRelative*)GetPlayerControl())->SetMaxSpeed(fSpeed);
        }
        else
        {
            CPlayerControlCamRelative* pControl = (CPlayerControlCamRelative*)GetPlayerControl();
            float fCombatRunSpeed = m_pAppearance->m_fDriveAnimRun;
            float fSpeed = m_pAppearance->m_fDriveMaxSpeed;
            float fBase = m_pAppearance->m_fBaseDriveMaxSpeed;
            pControl->SetMaxSpeed(fSpeed / fBase * fCombatRunSpeed);
        }
    }
    if (GetStatus(STATUS_FOCUS_MODE) && !GetStatus(STATUS_NO_COMBAT_WALK))
    {
        float fFrameTime = g_pAppBase->GetFrameTime();
        m_cFocus.LowerTimeRemaining(fFrameTime, FALSE);
        if (m_cFocus.GetStatCur() <= 0.0f)
        {
            SetStatus(STATUS_FOCUS_MODE, FALSE, (unsigned int)-1, 2.0f);
            if (!CCrustEffect::IsEffectActive(m_oidSelf, CRUST_EFFECT_FOCUS_EMPTY, FALSE))
            {
                CCrustEffect::Create(CRUST_EFFECT_FOCUS_EMPTY, m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
            }
        }
    }
    if (GetStatus(STATUS_FOCUS_MODE) && !m_bFocusModeBlur)
    {
        m_bFocusModeBlur = TRUE;
        AurSetDepthOfFieldFuzzyness(focusmodefuzzyness);
        AurEnableDepthOfField(true);
        g_pAppBase->SetDepthOfFieldCenter(m_oidSelf);
    }
    else if (!GetStatus(STATUS_FOCUS_MODE) && m_bFocusModeBlur)
    {
        m_bFocusModeBlur = FALSE;
        AurEnableDepthOfField(false);
        g_pAppBase->SetDepthOfFieldCenter(CObjectId::INVALID_OID);
    }
    if (fastmag(m_cPositional.m_vPosition - m_vFarPosition) > 0.001f)
    {
        m_nSelectionNth = 0;
    }
    m_vFarPosition = m_cPositional.m_vPosition;
    g_pAppBase->GetCampaign()->GetActiveArea()->SetFOWCellWorldSpace(m_vFarPosition);
    DoPassiveSelection();
    if (m_nCombatState && GetDead() != TRUE)
    {
        g_pAppBase->GetCombat()->CombatCameraUpdate();
        if (m_pCamTransitionManager->m_bInvulnerable)
        {
            if (!m_bReadyToPause && !m_pCombatAnimation->IsAnimationPlaying())
            {
                PlayReadyToPauseAnimation();
                m_bReadyToPause = TRUE;
                g_EndingCombat = true;
            }
            if (g_pAppBase->m_oidFocusCreature.m_nId != CObjectId::INVALID_ID)
            {
                g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
            }
            int nWaited = m_pCamTransitionManager->m_nCombatEndUpdates;
            if (nWaited > COMBAT_END_TIMEOUT)
            {
                EXOWARNING(FALSE, "Timed out waiting for combat to end.  Ending camera transition.  Please find out how to end combat, and include in bug report for Aaryn Flynn.");
                m_pCamTransitionManager->CleanTransitionInput();
                m_pCamTransitionManager->m_bInvulnerable = FALSE;
            }
            else
            {
                m_pCamTransitionManager->m_nCombatEndUpdates = nWaited + 1;
            }
        }
    }
    if (m_cRewardFeedback.m_cExperienceEarned.m_nAmount > 0 || m_cRewardFeedback.m_nMoneyEarned != 0 ||
        m_cRewardFeedback.m_lAcquiredItems.num > 0 || m_cRewardFeedback.m_lNewStyles.num > 0 || m_cRewardFeedback.m_lLostItems.num > 0 ||
        GetStatus(STATUS_ALIGNMENT_LOWERED) || GetStatus(STATUS_ALIGNMENT_RAISED))
    {
        DisplayRewards();
    }
    if (m_cRewardFeedback.m_cExperienceEarned.m_nAmount <= 0 && m_cRewardFeedback.m_nMoneyEarned == 0 &&
        m_cRewardFeedback.m_lAcquiredItems.num <= 0 && m_cRewardFeedback.m_lNewStyles.num <= 0 && m_cRewardFeedback.m_lLostItems.num <= 0 &&
        GetStatus(STATUS_RESERVED81) && GetStatus(STATUS_ALIGNMENT_CHANGED))
    {
        SetStatus(STATUS_RESERVED81, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_ALIGNMENT_CHANGED, FALSE, (unsigned int)-1, 2.0f);
    }
    UpdateBreadcrumbs();
    UpdateHenchman();
    DoIdleEffect(m_cAnimationController.m_nCurrentAnimation);

    // the player is animated even when he is not on the screen
    CAnimBase* pAnimBase = GetAnimBase();
    if (pAnimBase)
    {
        pAnimBase->GetModel(ANIMBASE_MODEL_BODY)->SetForceAnimate(true);
        CAurObject* pHead = pAnimBase->GetModel(ANIMBASE_MODEL_HEAD);
        if (pHead)
        {
            pHead->SetForceAnimate(true);
        }
    }
    if (!m_nCombatState && !m_bPolymorphed && !GetIsStunnedOrKnockedDown() &&
        !m_pTriggerList->GetCombatActiveAreaCount(CObjectId::INVALID_ID))
    {
        // out of combat the player takes his own form again
        int nAppearance = m_nAppearance;
        if (GetAppearanceType() != nAppearance)
        {
            Transform(m_nAppearance, -1);
            m_cTransformations.ClearAllTransformations(FALSE);
            SetStatus(STATUS_NO_TRANSFORMATION, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_RESERVED30, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_TRANSFORM_START, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_TRANSFORMED, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_TRANSFORMING, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_TRANSFORMATION, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_TRANSFORMATION_PENDING, FALSE, (unsigned int)-1, 2.0f);
            SetStatus(STATUS_TRANSFORMATION_DONE, FALSE, (unsigned int)-1, 2.0f);
            GetCGameObject_Effects()->m_lDelayedEffects.num = 0;
            StartStyleSwitch(m_lStyles[0]->m_nStyle, FALSE, TRUE);
            SetOverrideBodyMaterial(m_nOverrideBody);
            SetOverrideHeadMaterial(m_nOverrideHead);
            GetCGameObject_VisualEffects()->CreatePixelFlare(PIXELFLARE_TRANSFORMATION_CLEAR);
            if (GetStatus(STATUS_TIME_STOPPED))
            {
                m_pTriggerList->TimeStopAllCombatAreas(FALSE);
            }
        }
    }
}

#define FLOATY_TYPE_EXPERIENCE              4
#define TLK_STRREF_EXPERIENCE_GAINED        59187
#define ANIMATION_HENCHMAN_SUPPORT_ENTER    191
#define ANIMATION_HENCHMAN_SUPPORT_EXIT     192
// the combat movement state kept by cmovedata_creature.cpp
extern float g_fTimeInCombatDirectionForward;
extern int g_nLastCombatMoveDirection;

// the update counter of the main loop (WinMain.cpp)
extern unsigned __int64 g_nCurrentUpdate;

// PC 0x004F0760
void CPlayerCreature::UpdateHenchman()
{
    CCreature* pHenchman = GetHenchmanObject(m_nCurrentHenchman);
    if (m_nCurrentHenchman == HENCHMAN_NONE ||
        !m_aHenchmen[m_nCurrentHenchman].m_pStates[m_aHenchmen[m_nCurrentHenchman].m_nSubtype] ||
        pHenchman == NULL || !pHenchman->IsActive())
    {
        return;
    }
    if (HandleHenchmanResurrection(pHenchman))
    {
        return;
    }
    if (pHenchman->m_nCombatState && !m_aHenchmen[m_nCurrentHenchman].m_bFollowPlayer)
    {
        return;
    }
    int nInterval = HENCHMAN_UPDATE_INTERVAL;
    float fFollowDistance = HENCHMAN_FOLLOW_DISTANCE;
    if (m_nCombatState && !m_pCamTransitionManager->m_bInvulnerable)
    {
        nInterval = HENCHMAN_UPDATE_INTERVAL_COMBAT;
        fFollowDistance = HENCHMAN_FOLLOW_DISTANCE_COMBAT;
    }
    if (m_nLastHenchmanUpdate + nInterval >= g_nCurrentUpdate || m_lBreadcrumbs.GetHeadPos() == NULL)
    {
        return;
    }
    Vector* pBreadcrumb = (Vector*)m_lBreadcrumbs.GetHead();
    float fBreadcrumbDistance = fastmag(*pBreadcrumb - m_cPositional.m_vPosition);
    float fHenchmanDistance = fastmag(pHenchman->m_cPositional.m_vPosition - m_cPositional.m_vPosition);
    if (fHenchmanDistance > fFollowDistance && (fBreadcrumbDistance > fFollowDistance || m_nCombatState))
    {
        if (fBreadcrumbDistance < fHenchmanDistance)
        {
            BOOL bRun = FALSE;
            if (fHenchmanDistance > HENCHMAN_RUN_DISTANCE)
            {
                bRun = TRUE;
            }
            if (pHenchman->GetAnimBase() &&
                (pHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->IsInViewVolume() ||
                 pHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->CheckPositionInView(*pBreadcrumb, g_pAppBase->GetCampaign()->GetCamera())))
            {
                if (m_nCombatState && !m_pCamTransitionManager->m_bInvulnerable)
                {
                    if (pHenchman->GetCGameObject_AI()->GetCurrentActionId() == 0)
                    {
                        pHenchman->ClearAllActions();
                        pHenchman->AddMoveToPointActionToFront(ACTION_GROUP_NEW, *pBreadcrumb, m_oidSelf.GetId(), bRun, pHenchman->GetPersonalSpace(), 2.5f, -1, -1);
                    }
                }
                else
                {
                    pHenchman->ClearAllActions();
                    pHenchman->AddMoveToPointAction(ACTION_GROUP_NEW, *pBreadcrumb, CObjectId::INVALID_OID.m_nId, bRun, 0.0f, 5.0f, -1, -1);
                }
            }
            else
            {
                BOOL bNoEffect = FALSE;
                int nFacing = 0;
                BOOL bInstant = TRUE;
                pHenchman->ClearAllActions();
                CArea* pArea = GetArea();
                pHenchman->AddAction(ACTION_JUMPTOPOINT, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_FLOAT, &pBreadcrumb->m_fX, ACTION_PARAMETER_TYPE_FLOAT, &pBreadcrumb->m_fY, ACTION_PARAMETER_TYPE_FLOAT, &pBreadcrumb->m_fZ, ACTION_PARAMETER_TYPE_DWORD, &pArea->m_oidSelf, ACTION_PARAMETER_TYPE_INT, &bNoEffect);
                pHenchman->AddAction(ACTION_SETFACING, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &m_oidSelf, ACTION_PARAMETER_TYPE_INT, &nFacing, ACTION_PARAMETER_TYPE_INT, &bInstant);
            }
        }
        delete pBreadcrumb;
        m_lBreadcrumbs.RemoveHead();
    }
    else
    {
        int nFacing = 0;
        BOOL bInstant = TRUE;
        pHenchman->AddAction(ACTION_SETFACING, ACTION_GROUP_NEW, ACTION_PARAMETER_TYPE_DWORD, &m_oidSelf, ACTION_PARAMETER_TYPE_INT, &nFacing, ACTION_PARAMETER_TYPE_INT, &bInstant);
    }
    m_nLastHenchmanUpdate = g_nCurrentUpdate;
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

// PC 0x004EEAE0
BOOL CPlayerCreature::HandleHenchmanResurrection(CCreature* pHenchman)
{
    BOOL bResult = FALSE;

    if ((!m_nCombatState || m_pCamTransitionManager->m_bInvulnerable) &&
        !GetIsStunnedOrKnockedDown())
    {
        if (m_nCurrentHenchman == HENCHMAN_NONE)
        {
            EXOASSERTMSG(FALSE, "Bad henchman index in HandleHenchmanResurrection");
        }
        else if (m_aHenchmen[m_nCurrentHenchman].m_bDead || pHenchman->GetStatus(STATUS_STUNNED))
        {
            if (pHenchman->m_nCombatState)
            {
                pHenchman->EndCombatMode(FALSE);
            }
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_RESURRECTION, 0);
            pEffect->SetInteger(0, 1);
            pHenchman->ApplyEffect(pEffect, FALSE, FALSE);
            RestoreHenchmanStats(m_nCurrentHenchman);
            m_aHenchmen[m_nCurrentHenchman].m_bDead = FALSE;
            bResult = TRUE;
        }
        else if (pHenchman->GetHealth() < (int)pHenchman->GetHealthBase() && !pHenchman->GetIsStunnedOrKnockedDown())
        {
            RestoreHenchmanStats(m_nCurrentHenchman);
            bResult = TRUE;
        }
    }
    return bResult;
}

// PC 0x004E64C0
void CPlayerCreature::RemoveBreadcrumbs()
{
    while (m_lBreadcrumbs.GetHeadPos())
    {
        delete (Vector*)m_lBreadcrumbs.GetHead();
        m_lBreadcrumbs.RemoveHead();
    }
}

// the updates between two breadcrumbs, and the distance a new one must lie from the last
#define BREADCRUMB_INTERVAL             30
#define BREADCRUMB_INTERVAL_COMBAT      10
#define BREADCRUMB_MAX                  4
#define BREADCRUMB_MIN_DISTANCE         1.0f

// PC 0x004EA980
void CPlayerCreature::UpdateBreadcrumbs()
{
    CCreature* pHenchman = GetHenchmanObject(m_nCurrentHenchman);
    if (m_nCurrentHenchman == HENCHMAN_NONE ||
        !m_aHenchmen[m_nCurrentHenchman].m_pStates[m_aHenchmen[m_nCurrentHenchman].m_nSubtype] ||
        pHenchman == NULL || !pHenchman->IsActive())
    {
        return;
    }
    if (pHenchman->m_nCombatState && !m_aHenchmen[m_nCurrentHenchman].m_bFollowPlayer)
    {
        RemoveBreadcrumbs();
        return;
    }
    if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0)
    {
        return;
    }
    int nInterval = BREADCRUMB_INTERVAL;
    if (m_nCombatState)
    {
        nInterval = BREADCRUMB_INTERVAL_COMBAT;
    }
    if (m_nLastBreadcrumbUpdate + nInterval >= g_nCurrentUpdate)
    {
        return;
    }
    if (m_lBreadcrumbs.Count() > BREADCRUMB_MAX)
    {
        delete (Vector*)m_lBreadcrumbs.GetHead();
        m_lBreadcrumbs.RemoveHead();
    }
    Vector* pBreadcrumb = new Vector;
    *pBreadcrumb = m_cPositional.m_vPosition;
    if (m_lBreadcrumbs.GetHeadPos() == NULL)
    {
        m_lBreadcrumbs.AddTail(pBreadcrumb);
    }
    else if (fastmag(*(Vector*)m_lBreadcrumbs.GetTail() - m_cPositional.m_vPosition) > BREADCRUMB_MIN_DISTANCE)
    {
        m_lBreadcrumbs.AddTail(pBreadcrumb);
    }
    else
    {
        delete pBreadcrumb;
    }
    m_nLastBreadcrumbUpdate = g_nCurrentUpdate;
}

// PC 0x004E64F0
void CPlayerCreature::ResetPhysicalStates()
{
    Gob* pHead = GetAnimBase() ? GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD) : NULL;
    Gob* pBody = GetAnimBase() ? GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) : NULL;
    if (pBody)
    {
        pBody->ResetPhysicalStates();
    }
    if (pHead)
    {
        pHead->ResetPhysicalStates();
    }
}

// PC 0x004F2F70
void CPlayerCreature::SetCombatState(int nCombatState)
{
    m_nCombatState = nCombatState;
    SetMainCombatTarget(CObjectId::INVALID_OID, FALSE);
    if (nCombatState && g_pAppBase->GetCampaign()->m_nHexGridSize > 0)
    {
        g_pAppBase->EnableCombatInput(FALSE);
    }
    else
    {
        g_pAppBase->EnableCombatInput(nCombatState);
    }
    if (nCombatState)
    {
        g_EndingCombat = false;
        GetArea()->GetScene()->SetNeedRoomType(ROOM_ADJACENCY_WALKABLE_VISIBLE, false);
        AurForceLoadedRoomsUpdate();
        GetArea()->GetScene()->AllowRoomLoading(false);
        g_pAppBase->GetCombatLog()->LogMessage(1, "Player Combat Mode Activated", "", "", "");
        SetStatus(STATUS_FOCUS_MODE, FALSE, (unsigned int)-1, 2.0f);
        g_pAppBase->UpdateGlobalSaturationSetting();
        g_pAppBase->ActivateCombatGUI();
        SetStatus(STATUS_ALIGNMENT_CHANGED, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_RESERVED81, FALSE, (unsigned int)-1, 2.0f);
        SetTargetLock(TRUE);
        g_pAppBase->m_pCombat->ResetCombatSystem();
        m_cAmulet.ResolveCombatGems(TRUE);
        ClearPassiveSelection(TRUE);

        // a style that cannot be paid for any more is not kept
        int nStyle = GetCurrentStyle();
        int nStyleCost = 0;
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(nStyle, "StyleCost", &nStyleCost);
        if (nStyleCost > 0 && !CanAffordStyleSwitch(nStyle, TRUE))
        {
            m_nCurrentStyleIndex = GetStyleIndexOfStyleID(GetPreviousStyle());
        }
        g_pAppBase->GetCampaign()->GetActiveArea()->StopAllRoomAnimations();
        if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT))
        {
            ((CPanelFloatingText*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT))->ResizeForCurrentText();
        }
        UpdateHeartbeatFeedback();
        for (int i = 0; i < m_pTriggerList->m_lTriggers.num; i++)
        {
            CTrigger* pTrigger = m_pTriggerList->GetCombatArea(i, TRUE);
            if (pTrigger && pTrigger->m_pCombatAreaInfo && pTrigger->m_pCombatAreaInfo->m_bActive)
            {
                unsigned short nMusicState = 0;
                int nAreaMusicState = pTrigger->m_pCombatAreaInfo->m_nCombatMusicState;
                if (nAreaMusicState)
                {
                    nMusicState = nAreaMusicState;
                }
                else
                {
                    CSoundEnvironment* pEnvironment = g_pAppBase->GetCampaign()->GetActiveArea()->GetSoundEnvironment(0);
                    if (pEnvironment)
                    {
                        nMusicState = pEnvironment->m_nCombatMusicState;
                    }
                }
                g_pExoSound->SetCombatMusicState(nMusicState);
                g_pExoSound->StartCombatMusic();
                g_pExoSound->PauseAmbient_Combat();
                PlaySoundSetOnHenchman(SOUNDSET_ENTRY_FOLLOWER_STARTOFBATTLE);
            }
        }
    }
    else
    {
        CTemporaryStyle* pChange = m_cTransformations.GetCurrentTransformation();
        if (pChange && pChange->AsCTransformation())
        {
            SetStatus(STATUS_TRANSFORMING, TRUE, 1, 2.0f);
            if (GetCGameObject_Effects()->FindEffect(EFFECT_TYPE_TRANSFORMED, -1))
            {
                GetCGameObject_Effects()->RemoveEffectById(pChange->GetEffectId(), FALSE);
            }
            else
            {
                StartStyleSwitch(pChange->m_nStyle, FALSE, TRUE);
                SetStatus(STATUS_TRANSFORMING, FALSE, (unsigned int)-1, 2.0f);
            }
        }
        GetArea()->GetScene()->SetNeedRoomType(ROOM_ADJACENCY_WALKABLE_VISIBLE, true);
        AurForceLoadedRoomsUpdate();
        GetArea()->GetScene()->AllowRoomLoading(true);
        int nVictoryAnimation = -2;
        int nVictoryMusic = -2;
        if (!(g_pAppBase->GetCampaign()->m_nHexGridSize > 0))
        {
            RestoreDefRoomCameraBehavior();
        }
        g_pAppBase->DeactivateCombatGUI();
        StopHeartbeatFeedback();
        if (g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT))
        {
            ((CPanelFloatingText*)g_pAppBase->m_pGuiManager->GetPanel(PANEL_FLOATING_TEXT))->ResizeForCurrentText();
        }

        // the best rewards of the areas that were won decide the victory
        for (int i = 0; i < m_pTriggerList->m_lTriggers.num; i++)
        {
            CTrigger* pTrigger = m_pTriggerList->GetCombatArea(i, FALSE);
            if (pTrigger && !pTrigger->m_pCombatAreaInfo->IsHostileInCombatArea(FALSE))
            {
                if (nVictoryAnimation < 0 && pTrigger->GetRandomRewards()->m_nVictoryAnimation > nVictoryAnimation)
                {
                    nVictoryAnimation = pTrigger->GetRandomRewards()->m_nVictoryAnimation;
                    m_cAnimationController.SetAnimation(nVictoryAnimation, 1.0f, FALSE, 0.0f, NULL);
                }
                if (nVictoryMusic < 0 && pTrigger->GetRandomRewards()->m_nVictoryMusic > nVictoryMusic)
                {
                    nVictoryMusic = pTrigger->GetRandomRewards()->m_nVictoryMusic;
                }
            }
        }
        if (g_pAppBase->m_oidFocusCreature.m_nId != CObjectId::INVALID_ID)
        {
            g_pAppBase->DeactivateFocusMode(TRUE, FALSE);
        }
        SetStatus(STATUS_ALIGNMENT_CHANGED, TRUE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_RESERVED81, TRUE, (unsigned int)-1, 2.0f);
        g_pExoSound->StopCombatMusic(FALSE);
        g_pExoSound->ResumeAmbient_Combat();
        g_pAppBase->SetPlaceablesNonTransparent();
        CleanHenchmenCombatMode(m_nCurrentHenchman, FALSE);
        g_pAppBase->GetCampaign()->GetActiveArea()->StartAllRoomAnimations();
        m_bReadyToPause = 0;
        m_pCamTransitionManager->CleanCombatCameraShake();
        m_pCamTransitionManager->m_bKeepInput = 0;
        DeactivateProjectiles();
        if (m_pCamTransitionManager->m_bInvulnerable)
        {
            m_pCamTransitionManager->CleanTransitionInput();
            m_pCamTransitionManager->m_bInvulnerable = FALSE;
        }
    }
}

void CCamTransitionManager::CleanCombatCameraShake()
{
    if (GetCombatCamera())
    {
        GetCombatCamera()->Shake(0, 0, 0);
    }
}

// PC 0x004EAB50
void CPlayerCreature::DeactivateProjectiles()
{
    unsigned int nIndex = 0;
    unsigned long nArea = g_pAppBase->GetCampaign()->m_oidActiveArea.GetIndex();
    CGameObject* pObject;
    for (pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_PROJECTILE, 0, TRUE); pObject;
         pObject = g_pAppBase->GetCampaign()->GetGameObject(nArea, OBJECT_TYPE_PROJECTILE, ++nIndex, TRUE))
    {
        if (pObject->IsActive())
        {
            ((CProjectile*)pObject)->EndCurrentBehavior();
            pObject->Deactivate(FALSE);
        }
    }
}

void CPlayerCreature::SetExploreCombatState(int nCombatState)
{
    static CInputTypeManager* pInput = NULL;
    m_nExploreCombatState = nCombatState;
    if (nCombatState == TRUE)
    {
        g_pAppBase->ActivateCombatGUI();
        if (pInput == NULL)
        {
            pInput = new CInputTypeManager(INPUT_TYPE_PC);
        }
    }
    else
    {
        g_pAppBase->DeactivateCombatGUI();
        delete pInput;
        pInput = NULL;
    }
}

// PC 0x004F3600
void CPlayerCreature::MovePlayer(float fMoveX, float fMoveY, CActionTrigger const* pTrigger, BOOL bResetCamera)
{
    CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
    if (!GetPlayerControl())
    {
        return;
    }
    if (pCamera->GetBehavior(-1))
    {
        float fTurn = pTrigger[2].m_fValue;
        float fLook = pTrigger[3].m_fValue;
        m_fPreviousTurnInput = m_fTurnInput;
        m_fPreviousLookInput = m_fLookInput;
        m_fTurnInput = fTurn;
        m_fLookInput = fLook;
        pCamera->GetBehavior(-1)->GetType();
        if (m_bRestoreCameraPending && !m_pCamTransitionManager->m_pFirstPersonCamera->m_bActive)
        {
            // the view of the room is looked through first person
            CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(m_cPositional.m_vPosition, NULL, NULL);
            if (pRoom)
            {
                CCameraParameters* pParameters = pRoom->m_pCameraParameters;
                if (pParameters)
                {
                    BOOL bAllowed = TRUE;
                    if (pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA)
                    {
                        bAllowed = pParameters->m_bAllowFirstPerson;
                    }
                    if (!m_pCamTransitionManager->m_bLockCamera && bAllowed && !g_pAppBase->GetPauseRequested())
                    {
                        SetCameraBehavior(BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA, pParameters);
                    }
                    else
                    {
                        m_bRestoreCameraPending = FALSE;
                    }
                }
            }
        }
        else if (!m_bRestoreCameraPending && m_pCamTransitionManager->m_pFirstPersonCamera->m_bActive)
        {
            m_pCamTransitionManager->m_bInstant = true;
            m_pCamTransitionManager->m_pFirstPersonCamera->Deactivate();
        }
        else if (pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
        {
            CCameraKingdom* pKingdom = (CCameraKingdom*)pCamera->GetBehavior(-1);
            pKingdom->HandleInput(fMoveX, fMoveY, pTrigger, g_pAppBase->GetFrameTime());
            if (bResetCamera && !m_bRestoreCameraPending)
            {
                m_pCamTransitionManager->m_bInstant = true;
                SetCameraBehavior(BEHAVIOUR_TYPE_EXPLORE_CAMERA, NULL);
            }
            GetPlayerControl()->SetEnabled(TRUE);
        }
        else if (pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA)
        {
            CCameraTrackFollower* pTrackFollower = (CCameraTrackFollower*)pCamera->GetBehavior(-1);
            pTrackFollower->HandleInput(fMoveX, fMoveY, pTrigger, g_pAppBase->GetFrameTime());
            GetPlayerControl()->SetEnabled(TRUE);
        }
        else if (pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
        {
            if (m_pCamTransitionManager->m_pFirstPersonCamera->m_bActive)
            {
                CCameraFirstPerson* pFirstPerson = (CCameraFirstPerson*)pCamera->GetBehavior(-1);
                pFirstPerson->HandleInput(fMoveX, fMoveY, pTrigger[2].m_fValue, pTrigger[3].m_fValue, g_pAppBase->GetFrameTime());
            }
            else
            {
                m_bCameraTransition = TRUE;
                m_pCamTransitionManager->InitiateTransition(BEHAVIOUR_TYPE_EXPLORE_CAMERA, NULL);
                GetPlayerControl()->SetEnabled(TRUE);
            }
        }
        else if (pCamera->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_FIXED_CAMERA)
        {
            CFlyCamera* pFixed = (CFlyCamera*)pCamera->GetBehavior(-1);
            pFixed->HandleInput(fMoveX, fMoveY, pTrigger[2].m_fValue, pTrigger[3].m_fValue, g_pAppBase->GetFrameTime());
            GetPlayerControl()->SetEnabled(FALSE);
        }
    }
    if (GetPlayerControl()->m_bEnabled)
    {
        if (fMoveX == 0.0f && fMoveY == 0.0f)
        {
            if (m_nDriveState == 1)
            {
                ClearAllActions();
            }
            m_nDriveState = 0;
            if (GetStatus(STATUS_EVASION))
            {
                return;
            }
            if (GetStatus(STATUS_NO_PLAYER_MOVE))
            {
                if (g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BLOCK_BUTTON ||
                    g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BOTH)
                {
                    DoEvasion(fMoveY, -fMoveX, FALSE);
                }
                GetPlayerControl()->UpDown(0.0f);
                GetPlayerControl()->LeftRight(0.0f);
                if (!m_nCombatState)
                {
                    g_pAppBase->GetAIMaster()->SetOnClickDeadTime(1000);
                }
                return;
            }
            GetPlayerControl()->UpDown(fMoveX);
            GetPlayerControl()->LeftRight(fMoveY);
            return;
        }
        else
        {
            m_nSelectionNth = 0;
            if (m_nDriveState != 1)
            {
                if (m_nDriveState == 0)
                {
                    ClearAllActions();
                    if (GetAIActive())
                    {
                        AddAction(ACTION_DRIVE, ACTION_GROUP_NEW);
                    }
                }
                GetPlayerControl()->UpDown(0.0f);
                GetPlayerControl()->LeftRight(0.0f);
                return;
            }
            if (GetStatus(STATUS_EVASION))
            {
                return;
            }
            if (GetStatus(STATUS_NO_PLAYER_MOVE))
            {
                if (g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BLOCK_BUTTON ||
                    g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BOTH)
                {
                    DoEvasion(fMoveY, -fMoveX, FALSE);
                }
                GetPlayerControl()->UpDown(0.0f);
                GetPlayerControl()->LeftRight(0.0f);
                if (!m_nCombatState)
                {
                    g_pAppBase->GetAIMaster()->SetOnClickDeadTime(1000);
                }
                return;
            }
            GetPlayerControl()->UpDown(fMoveX);
            GetPlayerControl()->LeftRight(fMoveY);
            return;
        }
    }
    GetPlayerControl()->UpDown(0.0f);
    GetPlayerControl()->LeftRight(0.0f);
}

// PC 0x004EABF0
void CPlayerCreature::DisplayRewards()
{
    BOOL bShowPanel = FALSE;
    CPanelReward* pPanel = NULL;
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))
    {
        return;
    }
    if (GetCombatState() || g_pAppBase->GetCampaign()->GetHexGridSize() > 0)
    {
        SetStatus(STATUS_ALIGNMENT_CHANGED, FALSE, (unsigned int)-1, 2.0f);
        SetStatus(STATUS_REWARDS_SILENT, FALSE, (unsigned int)-1, 2.0f);
        return;
    }
    if (m_cRewardFeedback.m_lAcquiredItems.GetSize() > 0 || m_cRewardFeedback.m_lNewStyles.GetSize() > 0 || m_cRewardFeedback.m_lLostItems.GetSize() > 0)
    {
        if (GetRewardDelay() < 0.0f)
        {
            m_fRewardDelay += g_pAppBase->GetFrameTime();
            return;
        }
        bShowPanel = TRUE;
    }
    m_fRewardDelay = 0.0f;
    if (bShowPanel)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_REWARD, 0);
        pPanel = (CPanelReward*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_REWARD);
    }
    if (!GetStatus(STATUS_REWARDS_SILENT))
    {
        if (m_cRewardFeedback.GetExperienceEarned() > 0)
        {
            CExoString sSound;
            if (g_pRules->Get2DArrays()->Get2DA(TWODA_GUISOUNDS)->GetCExoStringEntry(GUISOUND_EXPERIENCE, REWARD_COLUMN_REWARDSOUND, &sSound))
            {
                g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
            }
            STR_RES strRes;
            CExoString sExperience(m_cRewardFeedback.GetExperienceEarned());
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sExperience);
            g_pExoBase->GetTlkTable()->Fetch(TLK_STRREF_FLOATY_EXPERIENCE, strRes, 0, TRUE, TRUE);
            CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_EXPERIENCE, strRes.m_sString);
        }
        if (m_cRewardFeedback.GetMoneyEarned() && g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
        {
            ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_MONEY, 10.0f, 1, NULL, m_cRewardFeedback.GetMoneyEarned());
        }
    }
    if (GetStatus(STATUS_ALIGNMENT_LOWERED))
    {
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
        {
            ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_EVIL, 10.0f, 1, NULL, -1);
        }
        SetStatus(STATUS_ALIGNMENT_LOWERED, FALSE, (unsigned int)-1, 2.0f);
    }
    else if (GetStatus(STATUS_ALIGNMENT_RAISED))
    {
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
        {
            ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_GOOD, 10.0f, 1, NULL, -1);
        }
        SetStatus(STATUS_ALIGNMENT_RAISED, FALSE, (unsigned int)-1, 2.0f);
    }
    if (bShowPanel && pPanel)
    {
        if (m_cRewardFeedback.m_lAcquiredItems.GetSize() > 0)
        {
            C2DA* pItems = g_pRules->Get2DArrays()->GetItemsTable();
            for (int i = 0; i < m_cRewardFeedback.m_lAcquiredItems.GetSize(); i++)
            {
                unsigned short nItem;
                int nCount;
                m_cRewardFeedback.GetAcquiredItem(i, nItem, nCount);
                pPanel->AddRewardItem(nItem);
                int nSound;
                if (pItems->GetINTEntry(i, ITEMS_COLUMN_SOUND, &nSound))
                {
                    CExoString sSound;
                    if (g_pRules->Get2DArrays()->Get2DA(TWODA_GUISOUNDS)->GetCExoStringEntry(nSound, REWARD_COLUMN_REWARDSOUND, &sSound))
                    {
                        g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
                    }
                }
            }
        }
        if (m_cRewardFeedback.m_lNewStyles.GetSize() > 0)
        {
            for (int i = 0; i < m_cRewardFeedback.m_lNewStyles.GetSize(); i++)
            {
                pPanel->AddRewardStyle(m_cRewardFeedback.GetNewStyle(i));
            }
        }
        if (m_cRewardFeedback.m_lLostItems.GetSize() > 0)
        {
            for (int i = 0; i < m_cRewardFeedback.m_lLostItems.GetSize(); i++)
            {
                pPanel->RemoveItem(m_cRewardFeedback.GetLostItem(i));
            }
        }
    }
    CExoString sText;
    STR_RES strRes;
    CExoLocString lsText;
    if (m_cRewardFeedback.GetMoneyEarned() > 0)
    {
        g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(m_cRewardFeedback.GetMoneyEarned()));
        g_pExoBase->GetTlkTable()->Fetch(TLK_STRREF_MONEY_EARNED, strRes, 0, TRUE, TRUE);
        sText = strRes.m_sString;
    }
    if (m_cRewardFeedback.GetExperienceEarned() > 0)
    {
        g_pExoBase->GetTlkTable()->SetCustomToken(0, CExoString(m_cRewardFeedback.GetExperienceEarned()));
        g_pExoBase->GetTlkTable()->Fetch(TLK_STRREF_EXPERIENCE_EARNED, strRes, 0, TRUE, TRUE);
        if (!sText.IsEmpty())
        {
            sText = sText + ", ";
        }
        sText = sText + strRes.m_sString;
    }
    for (int i = 0; i < m_cRewardFeedback.m_lAcquiredItems.GetSize(); i++)
    {
        unsigned short nItem;
        int nCount;
        m_cRewardFeedback.GetAcquiredItem(i, nItem, nCount);
        int nStrRef = g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItem, ITEMS_COLUMN_NAME);
        if (!sText.IsEmpty())
        {
            sText = sText + ", ";
        }
        sText = sText + g_pExoBase->GetTlkTable()->GetSimpleString(nStrRef, TRUE, 0);
    }
    lsText.SetString(sText);
    g_pAppBase->GetCampaign()->AddConversationString(CExoLocString(), lsText, CResRef());
    m_cRewardFeedback.Clear();
    m_cExperienceFeedback.m_nAmount = 0;
    SetStatus(STATUS_ALIGNMENT_CHANGED, FALSE, (unsigned int)-1, 2.0f);
    SetStatus(STATUS_REWARDS_SILENT, FALSE, (unsigned int)-1, 2.0f);
}

void CPlayerCreature::UpdateCheckArea()
{
}

// PC 0x004F3B30
void CPlayerCreature::HandleInputEvent(CActionTrigger* pTrigger)
{
    BOOL bCanOpenPanel = TRUE;
    for (int nAction = 0; nAction < NUM_PC_ACTIONS; nAction++)
    {
        int nState = pTrigger[nAction].m_nState;
        if (nState)
        {
        switch (nAction)
        {
            case PCACTION_RESERVED_4:
            case PCACTION_RESERVED_8:
                continue;
            case PCACTION_EXPLORE:
                if (nState == 1)
                {
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT) && g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT)->GetVisible())
                    {
                        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
                        break;
                    }
                }
                else if (nState <= 0)
                {
                    break;
                }
                if (!GetStatus(STATUS_EVASION) && !g_pAppBase->GetGamePaused())
                {
                    OnExploreButtonAction();
                }
                break;
            case PCACTION_MENU:
                if (nState == 1)
                {
                    g_pAppBase->GetCampaign()->GetSavedGameImage(TRUE, FALSE);
                    g_pAppBase->m_bInGameMenuRequested = TRUE;
                }
                break;
            case PCACTION_TAUNT:
                if (nState > 0)
                {
                    m_cAnimationController.SetAnimation(ANIMATION_TAUNT, 1.0f, FALSE, 0.0f, NULL);
                }
                break;
            case PCACTION_MAP_MODE:
                if (nState > 0)
                {
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED))
                    {
                        if (nState == 1)
                        {
                            ((CPanelPaused*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED))->ShowController();
                        }
                    }
                    else if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))
                    {
                        ((CPanelAreaMiniMap*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))->CycleMode();
                    }
                }
                break;
            case PCACTION_HENCHMEN:
                if (bCanOpenPanel && !m_pCamTransitionManager->m_pFirstPersonCamera->m_bActive)
                {
                    g_pAppBase->GetCampaign()->GetSavedGameImage(TRUE, FALSE);
                    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONTROL_DISPLAY) && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
                    {
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_IN_GAME_LOOP, 0);
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
                        {
                            ((CPanelInGameLoop*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))->SetActivePage(PANEL_HENCHMEN);
                        }
                    }
                }
                break;
            case PCACTION_JOURNAL:
                if (bCanOpenPanel && !m_pCamTransitionManager->m_pFirstPersonCamera->m_bActive)
                {
                    g_pAppBase->GetCampaign()->GetSavedGameImage(TRUE, FALSE);
                    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONTROL_DISPLAY) && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
                    {
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_IN_GAME_LOOP, 0);
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
                        {
                            ((CPanelInGameLoop*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))->SetActivePage(PANEL_JOURNAL);
                        }
                    }
                }
                break;
            case PCACTION_MAP_MODE_KEY:
                if (nState > 0)
                {
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED))
                    {
                        if (nState == 1)
                        {
                            ((CPanelPaused*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED))->ShowController();
                        }
                    }
                    else if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))
                    {
                        ((CPanelAreaMiniMap*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))->CycleMode();
                    }
                }
                break;
            case PCACTION_QUICK_LOAD:
            {
                STR_RES cSaveName;
                g_pExoBase->GetTlkTable()->Fetch(TLK_STRREF_QUICK_SAVE, cSaveName, 0, FALSE, TRUE);
                CExoString sImage;
                CExoString sDirectory(cSaveName.m_sString.CStr());
                sImage.Format("SAVE:%s\\SaveImage", sDirectory.CStr());
                sImage = g_pExoBase->GetExoAliasList()->ResolveFileName(sImage, RESTYPE_TGA, FALSE);
                if (CPanelSave::ValidateFile(sImage, FALSE) == 0 && CCampaign::CopyToInProgress(sDirectory, FALSE) == 0)
                {
                    g_pAppBase->GetGameOptions()->SaveToDisk();
                    g_pExoSound->SetMusicState(0, FALSE, TRUE);
                    g_pExoSound->ActivateUpdateThread();
                    BOOL bPresent = CPreventGameFromDrawing::m_nReferences == 0;
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(30);
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(-1, TRUE);
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) != NULL)
                    {
                        UpdateScreen(FALSE, bPresent);
                    }
                    CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame;
                    pRebootInfo->SetSaveName(sDirectory);
                    pRebootInfo->m_nBuildType = E3;
                    pRebootInfo->SetGamepad(g_pAppBase->m_cXbInput.m_cGUIInput.m_aActions[GUIACTION_GAMEPAD].m_nState);
                    pRebootInfo->m_nLoadMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
                    pRebootInfo->SetScreenIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->GetScreenIndex());
                    pRebootInfo->SetMovieIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex);
                    g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
                    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(1);
                    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN) != NULL)
                    {
                        UpdateScreen(FALSE, bPresent);
                    }
                }
                else
                {
                    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_LOADING_SCREEN);
                }
                g_pExoSound->DeactivateUpdateThread();
                break;
            }
            case PCACTION_QUICK_SAVE:
                g_ltiQuickSave = TRUE;
                break;
            case PCACTION_AMULET:
                if (bCanOpenPanel && !m_pCamTransitionManager->m_pFirstPersonCamera->m_bActive)
                {
                    g_pAppBase->GetCampaign()->GetSavedGameImage(TRUE, FALSE);
                    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONTROL_DISPLAY) && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
                    {
                        g_pAppBase->GetGuiManager()->NewPanel(PANEL_IN_GAME_LOOP, 0);
                        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))
                        {
                            ((CPanelInGameLoop*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_IN_GAME_LOOP))->SetActivePage(PANEL_AMULET);
                        }
                    }
                }
                break;
            case PCACTION_WALK:
                if (nState == 1 && g_pAppBase->m_nInputClass == INPUT_CLASS_EXPLORE && E3 != 1)
                {
                    if (!GetStatus(STATUS_EVASION) && !g_pAppBase->GetGamePaused())
                    {
                        m_bWalking = !m_bWalking;
                    }
                }
                break;
            case PCACTION_FIRST_PERSON:
                if (g_pAppBase->m_nInputClass == INPUT_CLASS_EXPLORE && E3 != 1 && !GetStatus(STATUS_EVASION) && !g_pAppBase->GetGamePaused())
                {
                    int nCameraType = g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType();
                    if (nState == 1)
                    {
                        if (nCameraType == BEHAVIOUR_TYPE_EXPLORE_CAMERA || nCameraType == BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA || nCameraType == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
                        {
                            m_bRestoreCameraPending = !m_bRestoreCameraPending;
                            m_bInDialog = m_bRestoreCameraPending;
                        }
                        bCanOpenPanel = FALSE;
                    }
                }
                break;
            case PCACTION_FOCUS:
                if (m_bRestoreCameraPending && !GetStatus(STATUS_FOCUS_MODE))
                {
                    break;
                }
                if (!g_pAppBase->GetGamePaused() && !m_bPolymorphed && !GetStatus(STATUS_NO_PLAYER_MOVE) && nState == 1)
                {
                    if (m_cFocus.GetStatCur() > 0.0f)
                    {
                        if (GetStatus(STATUS_FOCUS_MODE))
                        {
                            SetStatus(STATUS_FOCUS_MODE, FALSE, (unsigned int)-1, 2.0f);
                        }
                        else
                        {
                            SetStatus(STATUS_FOCUS_MODE, TRUE, (unsigned int)-1, 2.0f);
                        }
                        g_pAppBase->UpdateGlobalSaturationSetting();
                    }
                    else
                    {
                        SetStatus(STATUS_FOCUS_MODE, FALSE, (unsigned int)-1, 2.0f);
                        if (!CCrustEffect::IsEffectActive(m_oidSelf, CRUST_EFFECT_FOCUS_EMPTY, FALSE))
                        {
                            CCrustEffect::Create(CRUST_EFFECT_FOCUS_EMPTY, m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
                        }
                        g_pAppBase->UpdateGlobalSaturationSetting();
                    }
                }
                break;
            case PCACTION_BLOCK:
                if (nState == 1)
                {
                    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT) && g_pAppBase->GetGuiManager()->GetPanel(PANEL_FLOATING_TEXT)->GetVisible())
                    {
                        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FLOATING_TEXT);
                        break;
                    }
                }
                if (nState == 1 && !g_pAppBase->GetGamePaused() && !GetStatus(STATUS_FOCUS_MODE) && GetAIActive())
                {
                    if (g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BLOCK_BUTTON ||
                        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BOTH)
                    {
                        SetStatus(STATUS_NO_PLAYER_MOVE, TRUE, (unsigned int)-1, 2.0f);
                    }
                }
                else
                {
                    SetStatus(STATUS_NO_PLAYER_MOVE, FALSE, (unsigned int)-1, 2.0f);
                }
                m_bRestoreCameraPending = FALSE;
                m_bInDialog = FALSE;
                break;
            case PCACTION_HEAL:
                if (!m_bRestoreCameraPending && (nState == 1 || nState == 3))
                {
                    if (GetChi() > 0 && GetHealth() < GetHealthBase())
                    {
                        SetStatus(STATUS_HEALING, TRUE, (unsigned int)-1, 2.0f);
                    }
                    else if (GetHealth() >= GetHealthBase())
                    {
                        if (nState == 1)
                        {
                            PlayHealSound();
                        }
                        ((CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))->PulseHealth(0.5f);
                    }
                    else if (GetChi() <= 0)
                    {
                        if (!CCrustEffect::IsEffectActive(m_oidSelf, CRUST_EFFECT_NO_CHI, FALSE))
                        {
                            CCrustEffect::Create(CRUST_EFFECT_NO_CHI, m_oidSelf, EFFECT_LOD_ALWAYS, 1000, TRUE, FALSE, TRUE);
                            CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_NO_CHI, TLK_STRREF_NO_CHI);
                        }
                    }
                }
                else
                {
                    SetStatus(STATUS_HEALING, FALSE, (unsigned int)-1, 2.0f);
                }
                break;
            case PCACTION_PAUSED_PANEL:
                if (nState == 1 && E3 != 1)
                {
                    g_pAppBase->GetGuiManager()->GetPanel(PANEL_PAUSED);
                }
                break;
            case PCACTION_PAUSE:
                if (bCanOpenPanel && !m_pCamTransitionManager->m_pFirstPersonCamera->m_bActive && nState == 1)
                {
                    if (g_pAppBase->GetGamePaused())
                    {
                        if (m_pCamTransitionManager->m_nCameraType == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
                        {
                            m_pCamTransitionManager->GetExploreCamera()->Reset();
                            m_pCamTransitionManager->GetExploreCamera()->ResetPosition();
                        }
                    }
                    else
                    {
                        m_pCamTransitionManager->GetExploreCamera()->m_fOrbitDirection = Yaw(m_cPositional.m_vOrientation);
                    }
                    g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_BACK_BUTTON);
                    CAppBase* pAppBase = g_pAppBase;
                    pAppBase->m_bPauseRequested = !pAppBase->m_bGamePaused;
                    pAppBase->m_bUnpauseRequested = TRUE;
                }
                break;
            case PCACTION_SELECT_NEXT:
                if (nState == 1 && !g_pAppBase->GetGamePaused() && !m_bSelectionCycled)
                {
                    m_nSelectionNth++;
                    m_bSelectionCycled = TRUE;
                    m_bSelectHostile = FALSE;
                    m_bSelectionChanged = FALSE;
                    EnableCamAutoOrbit(TRUE);
                }
                break;
            case PCACTION_SELECT_PREVIOUS:
                if (nState == 1 && !g_pAppBase->GetGamePaused() && !m_bSelectionCycled)
                {
                    m_nSelectionNth--;
                    m_bSelectionCycled = TRUE;
                    m_bSelectHostile = TRUE;
                    m_bSelectionChanged = FALSE;
                    EnableCamAutoOrbit(TRUE);
                }
                break;
            case PCACTION_STYLE_DOWN:
            case PCACTION_STYLE_LEFT:
            case PCACTION_STYLE_RIGHT:
            case PCACTION_STYLE_UP:
            case PCACTION_STYLE_1:
            case PCACTION_STYLE_1 + 1:
            case PCACTION_STYLE_1 + 2:
            case PCACTION_STYLE_1 + 3:
            case PCACTION_STYLE_1 + 4:
            case PCACTION_STYLE_1 + 5:
            case PCACTION_STYLE_1 + 6:
            case PCACTION_STYLE_1 + 7:
            case PCACTION_STYLE_1 + 8:
            case PCACTION_STYLE_1 + 9:
            {
                CPanelCombatStyleSelector1* pSelector = g_pAppBase->GetGuiManager()->GetCombatStyleSelector();
                if (!pSelector)
                {
                    break;
                }
                static BOOL bShowCross = TRUE;
                int nStyleKey = nAction - PCACTION_STYLE_1;
                if (pSelector->m_fAlpha == 0.0f)
                {
                    bShowCross = TRUE;
                }
                if (nState == 1 || nState == -1)
                {
                    // the panel is shown, and fades again when nothing follows
                    if (pSelector->m_fAlpha < 1.0f || !pSelector->GetVisible())
                    {
                        pSelector->SetVisible(TRUE);
                        pSelector->m_cEventScheduler.AddEventFade(1.0f, pSelector->m_fAlpha, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
                        pSelector->m_cEventScheduler.AddEventFade(pSelector->m_fAlpha, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
                        pSelector->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, GUI_EVENT_TYPE_APPEND);
                    }
                    else if (pSelector->m_fAlpha >= 1.0f)
                    {
                        pSelector->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 5.0f, GUI_EVENT_TYPE_REPLACE);
                    }
                    switch (nAction)
                    {
                        case PCACTION_STYLE_DOWN:
                            pSelector->OnDown(NULL, -1);
                            pSelector->OnDown(NULL, -2);
                            break;
                        case PCACTION_STYLE_LEFT:
                            pSelector->OnLeft(NULL, -1);
                            pSelector->OnLeft(NULL, -2);
                            break;
                        case PCACTION_STYLE_RIGHT:
                            pSelector->OnRight(NULL, 1);
                            pSelector->OnRight(NULL, 2);
                            break;
                        case PCACTION_STYLE_UP:
                            pSelector->OnUp(NULL, 1);
                            pSelector->OnUp(NULL, 2);
                            break;
                        default:
                            pSelector->OnStyleKey((CGuiControl*)nStyleKey, 1);
                            pSelector->OnStyleKey((CGuiControl*)nStyleKey, 2);
                            break;
                    }
                }
                else if (nState == 3 || nState == -3)
                {
                    if (!m_nCombatState)
                    {
                        switch (nAction)
                        {
                            case PCACTION_STYLE_DOWN:
                                pSelector->OnDown(NULL, -nState);
                                break;
                            case PCACTION_STYLE_LEFT:
                                pSelector->OnLeft(NULL, -nState);
                                break;
                            case PCACTION_STYLE_RIGHT:
                                pSelector->OnRight(NULL, nState);
                                break;
                            case PCACTION_STYLE_UP:
                                pSelector->OnUp(NULL, nState);
                                break;
                            default:
                                pSelector->OnStyleKey((CGuiControl*)nStyleKey, nState);
                                break;
                        }
                    }
                }
                else if (nState == 2 || nState == -2)
                {
                    bShowCross = FALSE;
                    pSelector->DoTimer(nState);
                }
                break;
            }
        }
        }
    }

    // two taps of a direction evade
    if (g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_DOUBLE_TAP ||
        g_pAppBase->m_cXbInput.m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_EVADE_METHOD] == EVADE_METHOD_BOTH)
    {
        if (pTrigger[PCACTION_MOVE_X].m_nNumTaps >= 1)
        {
            if (!g_pAppBase->GetGamePaused() && GetCGameObject_AI() && GetCGameObject_AI()->m_bAIActive && !GetStatus(STATUS_FOCUS_MODE))
            {
                DoEvasion(pTrigger[PCACTION_MOVE_Y].m_fValue, -pTrigger[PCACTION_MOVE_X].m_fValue, FALSE);
                pTrigger[PCACTION_MOVE_X].m_nNumTaps = 0;
                GetPlayerControl()->UpDown(0.0f);
                GetPlayerControl()->LeftRight(0.0f);
                if (!m_nCombatState)
                {
                    g_pAppBase->GetAIMaster()->SetOnClickDeadTime(1000);
                }
            }
        }
        else if (pTrigger[PCACTION_MOVE_Y].m_nNumTaps >= 1)
        {
            if (!g_pAppBase->GetGamePaused() && GetCGameObject_AI() && GetCGameObject_AI()->m_bAIActive && !GetStatus(STATUS_FOCUS_MODE))
            {
                DoEvasion(pTrigger[PCACTION_MOVE_Y].m_fValue, -pTrigger[PCACTION_MOVE_X].m_fValue, FALSE);
                pTrigger[PCACTION_MOVE_Y].m_nNumTaps = 0;
                GetPlayerControl()->UpDown(0.0f);
                GetPlayerControl()->LeftRight(0.0f);
                if (!m_nCombatState)
                {
                    g_pAppBase->GetAIMaster()->SetOnClickDeadTime(1000);
                }
            }
        }
    }
    if (g_pAppBase->m_bRunning && g_pAppBase->m_nInputClass != 1)
    {
        MovePlayer(-pTrigger[PCACTION_MOVE_X].m_fValue, pTrigger[PCACTION_MOVE_Y].m_fValue, pTrigger, FALSE);
    }
    else if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_FIXED_CAMERA ||
             g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
    {
        MovePlayer(-pTrigger[PCACTION_MOVE_X].m_fValue, pTrigger[PCACTION_MOVE_Y].m_fValue, pTrigger, FALSE);
    }
}

// PC 0x004F0B80
void CPlayerCreature::AddCurrentExperience(unsigned long nExperience, int nLogType)
{
    if (m_nExperience >= 0xFFFFFFFF - nExperience)
    {
        m_nExperience = 0xFFFFFFFF;
    }
    else
    {
        m_nExperience += nExperience;
    }
    if (nExperience)
    {
        if (m_cExperienceFeedback.m_nAmount < 0)
        {
            m_cExperienceFeedback.m_nAmount = nExperience;
        }
        else
        {
            m_cExperienceFeedback.m_nAmount += nExperience;
        }
        if (m_cRewardFeedback.m_cExperienceEarned.m_nAmount < 0)
        {
            m_cRewardFeedback.m_cExperienceEarned.m_nAmount = nExperience;
        }
        else
        {
            m_cRewardFeedback.m_cExperienceEarned.m_nAmount += nExperience;
        }
        SetStatus(STATUS_ALIGNMENT_CHANGED, TRUE, (unsigned int)-1, 2.0f);
    }
    CExoString sMessage;
    sMessage.Format("Add Experience %d", nExperience);
    g_pAppBase->GetCombatLog()->LogMessage(nLogType, sMessage, "", "", "");
    CheckLevelUp();
}

// PC 0x004F0CF0
void CPlayerCreature::SetCurrentExperience(unsigned long nExperience)
{
    LogPlayerStat("Experience", nExperience);
    m_nExperience = nExperience;
    CheckLevelUp();
}

// PC 0x004E6570
int CPlayerCreature::GetStatBase(int nStat)
{
    int nBase = CCreature::GetStatBase(nStat);
    switch (nStat)
    {
    case STAT_BODY:
        return GetBody();
    case STAT_MIND:
        return GetMind();
    case STAT_SPIRIT:
        return GetSpirit();
    }
    return nBase;
}

// PC 0x004E65C0
void CPlayerCreature::ModifyStatBase(int nStat, int nAmount, BOOL bForce)
{
    BOOL bScaleAmount = TRUE;
    switch (nStat)
    {
    case STAT_SPIRIT:
        nStat = STAT_CHI;
        m_nSpirit += nAmount;
        break;
    case STAT_MIND:
        m_nMind += nAmount;
        nStat = STAT_FOCUS;
        break;
    case STAT_BODY:
        m_nBody += nAmount;
        nStat = STAT_HEALTH;
        break;
    default:
        bScaleAmount = FALSE;
        break;
    }
    if (bScaleAmount)
    {
        nAmount *= PLAYER_STAT_POINTS;
    }
    CCreature::ModifyStatBase(nStat, nAmount, bForce);
}

// PC 0x004E6640
unsigned long CPlayerCreature::GetMoney()
{
    return m_nMoney;
}

// PC 0x004E6650
void CPlayerCreature::SetMoney(unsigned long nMoney, BOOL bFeedback)
{
    int nDelta = nMoney - m_nMoney;
    if (nDelta == 0)
    {
        return;
    }
    m_nMoney = nMoney;
    CExoString sMessage;
    if (nDelta > 0)
    {
        CExoString sSound;
        if (g_pRules->Get2DArrays()->Get2DA(TWODA_GUISOUNDS)->GetCExoStringEntry(GUISOUND_MONEY, REWARD_COLUMN_REWARDSOUND, &sSound))
        {
            g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
        }
        sMessage.Format("Set Money - Add %d", nDelta);
    }
    else
    {
        if (nDelta < 0)
        {
            CExoString sSound;
            if (g_pRules->Get2DArrays()->Get2DA(TWODA_GUISOUNDS)->GetCExoStringEntry(GUISOUND_MONEY, REWARD_COLUMN_REWARDSOUND, &sSound))
            {
                g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
            }
        }
        sMessage.Format("Set Money - Subtract %d", nDelta);
    }
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_STORE))
    {
        m_cRewardFeedback.m_nMoneyEarned += nDelta;
    }
    if (m_nCombatState)
    {
        if (bFeedback && g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
        {
            ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_MONEY, 10.0f, 1, NULL, nDelta);
        }
    }
    else if (bFeedback)
    {
        SetStatus(STATUS_ALIGNMENT_CHANGED, TRUE, (unsigned int)-1, 2.0f);
    }
    g_pAppBase->GetCombatLog()->LogMessage(COMBATLOG_MESSAGE_MONEY, sMessage, "", "", "");
}

// PC 0x004E68A0
void CPlayerCreature::AddMoney(unsigned long nMoney, BOOL bFeedback)
{
    SetMoney(m_nMoney + nMoney, bFeedback);
}

// PC 0x004E68C0
void CPlayerCreature::SubtractMoney(unsigned long nMoney)
{
    SetMoney(m_nMoney - nMoney, FALSE);
}

// PC 0x004E68E0
BOOL CPlayerCreature::IsLevelUpPending()
{
    return m_nExperience >= g_pRules->GetXpNeededForLevel(m_nLevel + 1);
}

// PC 0x004EEC40
BOOL CPlayerCreature::AdvanceLevelIfPossible()
{
    if (g_pRules->GetXpNeededForLevel(m_nLevel + 1) > m_nExperience)
    {
        return FALSE;
    }
    m_nLevel++;
    m_nBody++;
    m_nMind++;
    m_nSpirit++;
    SetHealthBase(GetHealthBase() + PLAYER_LEVEL_STAT_BONUS);
    SetHealth((int)m_fHealth + PLAYER_LEVEL_STAT_BONUS, FALSE);
    SetChiBase(GetChiBase() + PLAYER_LEVEL_STAT_BONUS);
    SetChi((int)m_fChi + PLAYER_LEVEL_STAT_BONUS, FALSE);
    m_cFocus.SetStat(m_cFocus.m_fStatMax + 10.0f, TRUE);
    m_nUnspentStylePoints += PLAYER_LEVEL_STYLE_POINTS;
    int nLevel = m_nLevel;
    if (nLevel >= g_pRules->Get2DArrays()->GetLevelUpStylePointsTable()->GetNumRows() - 1)
    {
        nLevel = g_pRules->Get2DArrays()->GetLevelUpStylePointsTable()->GetNumRows() - 1;
    }
    int nPoints;
    g_pRules->Get2DArrays()->GetLevelUpStylePointsTable()->GetINTEntry(nLevel, STYLEPOINTS_COLUMN_STYLEPOINTSPERLEVEL, &nPoints);
    m_cStyleMapping.m_nCombatStylePoints += nPoints;
    for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
    {
        SetHenchmanLevel(nHenchman, m_nLevel, TRUE);
    }
    return TRUE;
}

// PC 0x004E6910
CExoString CPlayerCreature::GetHenchmanBaseResref(int nHenchman)
{
    CExoString sResRef;
    g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN)->GetCExoStringEntry(nHenchman, HENCHMEN_COLUMN_BASERESREF, &sResRef);
    return sResRef;
}

CStyleDescriptor* CPlayerCreature::GetValidStyleDescriptor(int nValid)
{
    if (nValid < m_lStyles.num)
    {
        int nCount = 0;
        for (int nIndex = 0; nIndex < m_lStyles.num; nIndex++)
        {
            if (m_lStyles[nIndex]->IsValid())
            {
                if (nCount == nValid)
                {
                    return m_lStyles[nIndex];
                }
                nCount++;
            }
        }
    }
    return NULL;
}

// PC 0x004EB4F0
CStyleDescriptor* CPlayerCreature::GetMostPopularStyleDescriptor(int nType)
{
    CStyleDescriptor* pMostPopular = NULL;
    for (int nIndex = 0; nIndex < m_lStyles.num; nIndex++)
    {
        if (m_lStyles[nIndex]->IsValid())
        {
            CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetCombatStyles()->m_cStyleTree.GetStyleGroup(m_lStyles[nIndex]->m_nStyle);
            int nStyleType = -1;
            if (pGroup)
            {
                nStyleType = pGroup->m_nType;
            }
            if (nType == -1 || nType == nStyleType)
            {
                if (pMostPopular == NULL || m_lStyles[nIndex]->m_fUsage > pMostPopular->m_fUsage)
                {
                    if (m_lStyles[nIndex]->m_fUsage > 0.0f)
                    {
                        pMostPopular = m_lStyles[nIndex];
                    }
                }
            }
        }
    }
    return pMostPopular;
}

// PC 0x004EB690
int CPlayerCreature::GetStyleIndexOfStyleID(unsigned long nStyleID)
{
    int nCount = m_lStyles.num;
    int nResult = -1;
    for (int nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (m_lStyles[nIndex]->m_nStyle == nStyleID)
        {
            nResult = nIndex;
            break;
        }
    }
    return nResult;
}

// PC 0x004EB700
int CPlayerCreature::CountGemsOfType(int nType)
{
    int nCount = 0;
    for (int nIndex = 0; nIndex < m_lGemRepository.num; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nGemId == nType)
        {
            nCount++;
        }
    }
    return nCount;
}

// PC 0x004EB760
int CPlayerCreature::GetGemIdFromItemId(int nItemId)
{
    int nCount = m_lGemRepository.num;
    int nGemId = -1;
    for (int nIndex = 0; nIndex < nCount; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nItemId == nItemId)
        {
            nGemId = m_lGemRepository[nIndex]->m_nGemId;
            break;
        }
    }
    return nGemId;
}

// PC 0x004EB800
CGem* CPlayerCreature::RemoveGemFromRepository(int nIndex)
{
    CGem* pGem = m_lGemRepository[nIndex];
    m_lGemRepository.DelIndex(nIndex);
    return pGem;
}

// PC 0x004EB850
CGem* CPlayerCreature::GetGemFromRepository(int nGemId)
{
    for (int nIndex = 0; nIndex < m_lGemRepository.num; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nGemId == nGemId)
        {
            return m_lGemRepository[nIndex];
        }
    }
    return NULL;
}

// PC 0x004EB8E0
int CPlayerCreature::GetIndexOfFirstGemFromRepository(int nGemId)
{
    for (int nIndex = 0; nIndex < m_lGemRepository.num; nIndex++)
    {
        if (m_lGemRepository[nIndex]->m_nGemId == nGemId)
        {
            return nIndex;
        }
    }
    return -1;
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

// PC 0x004F0D50
void CPlayerCreature::SortGemRepositoryByPrice()
{
    int nCount = m_lGemRepository.GetSize();
    CExoArrayList<CGem*> lGems(m_lGemRepository);
    m_lGemRepository.num = 0;
    CTlkTable* pTlkTable = g_pExoBase->GetTlkTable();
    while (lGems.GetSize())
    {
        int nCheapest = 0;
        for (int nIndex = 1; nIndex < lGems.GetSize(); nIndex++)
        {
            if (lGems[nIndex]->GetPrice() < lGems[nCheapest]->GetPrice() ||
                (lGems[nIndex]->GetPrice() == lGems[nCheapest]->GetPrice() &&
                 pTlkTable->GetSimpleString(lGems[nIndex]->GetNameStrRef(), TRUE, 0) > pTlkTable->GetSimpleString(lGems[nCheapest]->GetNameStrRef(), TRUE, 0)))
            {
                nCheapest = nIndex;
            }
        }
        m_lGemRepository.Add(lGems[nCheapest]);
        lGems.DelIndex(nCheapest);
    }
    EXOASSERT(nCount == m_lGemRepository.GetSize());
    EXOASSERT(IsGemRepositorySortedByPrice());
}

// PC 0x004EB950
BOOL CPlayerCreature::IsGemRepositorySortedByPrice()
{
    for (int nIndex = 0; nIndex < m_lGemRepository.GetSize() - 1; nIndex++)
    {
        if (m_lGemRepository[nIndex]->GetPrice() > m_lGemRepository[nIndex + 1]->GetPrice() ||
            (m_lGemRepository[nIndex]->GetPrice() == m_lGemRepository[nIndex + 1]->GetPrice() &&
             g_pExoBase->GetTlkTable()->GetSimpleString(m_lGemRepository[nIndex]->GetNameStrRef(), TRUE, 0) < g_pExoBase->GetTlkTable()->GetSimpleString(m_lGemRepository[nIndex + 1]->GetNameStrRef(), TRUE, 0)))
        {
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x004EBBA0
BOOL CPlayerCreature::CanEquipGem(int nGemId)
{
    BOOL bCanEquip = FALSE;
    CGem* pGem = GetGemFromRepository(nGemId);
    if (pGem && m_nAlignment >= pGem->m_nMinAlignment && m_nAlignment <= pGem->m_nMaxAlignment)
    {
        bCanEquip = TRUE;
    }
    return bCanEquip;
}

// PC 0x004EBBD0
STRREF CPlayerCreature::GetGemAlignmentStrRef(int nGemId)
{
    int nStrRef = 0;
    CGem* pGem = GetGemFromRepository(nGemId);
    if (pGem)
    {
        nStrRef = pGem->m_nAlignmentStrRef;
    }
    return nStrRef;
}

// PC 0x004F1090
BOOL CPlayerCreature::MoveGemFromInventoryToAmulet(int nIndex, int nSlot)
{
    CGem* pGem = RemoveGemFromRepository(nIndex);
    if (pGem == NULL)
    {
        return FALSE;
    }
    if (MoveGemFromAmuletToInventory(nSlot))
    {
        if (!pGem->IsCombatOnly() || m_nCombatState)
        {
            pGem->OnEquip(this, nSlot);
        }
        m_cAmulet.SetGem(pGem, nSlot);
        return TRUE;
    }
    m_lGemRepository.Add(pGem);
    return FALSE;
}

// PC 0x004EEE50
BOOL CPlayerCreature::MoveGemFromAmuletToInventory(int nSlot)
{
    CExoArrayList<CGem*>* pRepository = &m_lGemRepository;
    CGem* pGem = m_cAmulet.m_pGems[nSlot];
    if (pGem)
    {
        bool bEquipped = !pGem->IsCombatOnly() || m_nCombatState;
        if (pGem->CheckIsUsed() == TRUE)
        {
            if (bEquipped)
            {
                pGem->OnUnequip(this, nSlot);
            }
            delete pGem;
        }
        else
        {
            if (bEquipped)
            {
                pGem->OnUnequip(this, -1);
            }
            pRepository->Add(pGem);
        }
        m_cAmulet.SetGem(NULL, nSlot);
    }
    return TRUE;
}

// PC 0x004EBBF0
void CPlayerCreature::InitHenchmen()
{
    C2DA* pHenchmen = g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN);
    CExoString sPortrait;
    int nAvailable;
    g_pRules->Get2DArrays()->GetHenchStatesTable()->GetINTEntry(0, "AVAILABLE", &nAvailable);
    for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
    {
        m_aHenchmen[nHenchman].m_pAvailable[0] = nAvailable;
        m_aHenchmen[nHenchman].m_pAvailable[1] = nAvailable;
        m_aHenchmen[nHenchman].m_nLevel = 0;
        m_aHenchmen[nHenchman].m_pStates[0] = 0;
        m_aHenchmen[nHenchman].m_pStates[1] = 0;
        m_aHenchmen[nHenchman].m_sCombatScript = "";
        m_aHenchmen[nHenchman].m_sTag = GetHenchmanBaseResref(nHenchman);
        m_aHenchmen[nHenchman].m_fCombatTime = 0.0f;
        m_aHenchmen[nHenchman].m_nCombatMode = GetHenchmenINT(nHenchman, HENCHMEN_COLUMN_COMBATMODE);
        m_aHenchmen[nHenchman].m_nCombatModeType = GetHenchmenINT(nHenchman, HENCHMEN_COLUMN_COMBATMODETYPE);
        m_aHenchmen[nHenchman].m_nSupportEffect = 0;
        m_aHenchmen[nHenchman].m_nSupportEffectParam = 0;
        m_aHenchmen[nHenchman].m_fStatMax = 0.0f;
        m_aHenchmen[nHenchman].m_oidHenchman = CObjectId::INVALID_OID;
        m_aHenchmen[nHenchman].m_nPortraitType = 0;
        m_aHenchmen[nHenchman].m_nSubtype = 0;
        m_aHenchmen[nHenchman].m_nAppearance = -1;
        pHenchmen->GetCExoStringEntry(nHenchman, "Portrait", &sPortrait);
        m_aHenchmen[nHenchman].m_cPortrait = sPortrait;
        int nDescription;
        pHenchmen->GetINTEntry(nHenchman, "DescStrRef", &nDescription);
        m_aHenchmen[nHenchman].m_nDescription = nDescription;
        m_aHenchmen[nHenchman].m_nLockStrRef = (unsigned long)-1;
        m_aHenchmen[nHenchman].m_bLevelDataPending = FALSE;
        CExoString sName;
        pHenchmen->GetCExoStringEntry(nHenchman, "Henchman", &sName);
        m_aHenchmen[nHenchman].m_sConversation.Format("sel_%s", sName.LowerCase());
        int nStrRef;
        pHenchmen->GetINTEntry(nHenchman, "LeftPartyStrRef", &nStrRef);
        m_aHenchmen[nHenchman].m_nLeftPartyStrRef = nStrRef;
        pHenchmen->GetINTEntry(nHenchman, "KidnapedStrRef", &nStrRef);
        m_aHenchmen[nHenchman].m_nKidnappedStrRef = nStrRef;
        pHenchmen->GetINTEntry(nHenchman, "DefeatedStrRef", &nStrRef);
        m_aHenchmen[nHenchman].m_nDefeatedStrRef = nStrRef;
        m_aHenchmen[nHenchman].m_bDead = FALSE;
        m_aHenchmen[nHenchman].m_bFollowPlayer = FALSE;
    }
    m_nCurrentHenchman = HENCHMAN_NONE;
    m_bLockCurrentHenchman = FALSE;
}

// PC 0x004EEEE0
void CPlayerCreature::FeedbackLostItem(unsigned short nItem, unsigned char nCount)
{
    m_cRewardFeedback.AddLostItem(nItem);
}

int CPlayerCreature::GetHenchmanDefaultCombatMode(int nHenchman)
{
    int nCombatMode = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN)->GetINTEntry(nHenchman, HENCHMEN_COLUMN_COMBATMODE, &nCombatMode);
    return nCombatMode;
}

int CPlayerCreature::GetHenchmanDefaultCombatModeType(int nHenchman)
{
    int nCombatModeType = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN)->GetINTEntry(nHenchman, HENCHMEN_COLUMN_COMBATMODETYPE, &nCombatModeType);
    return nCombatModeType;
}

// PC 0x004EBFD0
void CPlayerCreature::LoadHenchmanLevelData(int nHenchman, CCreature* pHenchman, BOOL bAdvanceStyle)
{
    CExoString sTable;
    CExoString sEntry;
    pHenchman->m_sTag = m_aHenchmen[nHenchman].m_sTag;
    m_aHenchmen[nHenchman].m_oidHenchman = pHenchman->m_oidSelf;
    pHenchman->ResetAppearanceType();
    // the table of the henchman has the name of the template without its prefix
    sTable = m_aHenchmen[nHenchman].m_sTag;
    sTable = sTable.Right(sTable.GetLength() - HENCHMAN_TAG_PREFIX_LENGTH);
    unsigned char nLevel = m_aHenchmen[nHenchman].m_nLevel;
    C2DA* pLevels = new C2DA(sTable, FALSE);
    pLevels->Load2DArray();
    C2DA* pStyles = new C2DA("henchstyles", FALSE);
    pStyles->Load2DArray();
    int nStyleRow;
    pLevels->GetINTEntry(nLevel, "STYLE0", &nStyleRow);
    if (nStyleRow != -1)
    {
        pHenchman->RemoveNon2daStyles(nStyleRow, pStyles);
        pHenchman->AddStyleFrom2DA(nStyleRow, pStyles);
        if (bAdvanceStyle)
        {
            int nAdvance = -1;
            pLevels->GetINTEntry(nLevel, "AdvanceInfo", &nAdvance);
            if (nAdvance > 0)
            {
                CStyleDescriptor* pStyle = m_lStyles[pHenchman->GetCurrentStyleIndex()];
                pHenchman->ApplyStyleLevelUpRow(pStyle, nAdvance);
                pStyle->LoadWeaponDefinition();
                if (pHenchman->IsActive())
                {
                    pStyle->LoadWeapon();
                }
            }
        }
    }
    float fValue;
    pLevels->GetFLOATEntry(nLevel, "HEALTH", &fValue);
    pHenchman->SetHealthBase((int)fValue);
    pHenchman->SetHealth(fValue, FALSE);
    pLevels->GetFLOATEntry(nLevel, "CHI", &fValue);
    pHenchman->SetChiBase((int)fValue);
    pHenchman->SetChi(fValue, FALSE);
    pLevels->GetFLOATEntry(nLevel, "FOCUS", &fValue);
    pHenchman->SetFocusBase((int)fValue);
    pHenchman->SetFocus(fValue);
    pLevels->GetFLOATEntry(nLevel, "STATMAX", &fValue);
    m_aHenchmen[nHenchman].m_fStatMax = fValue;
    int nValue;
    pLevels->GetINTEntry(nLevel, "SupportEffect", &nValue);
    m_aHenchmen[nHenchman].m_nSupportEffect = nValue;
    pLevels->GetINTEntry(nLevel, "SupportEffectParam", &nValue);
    m_aHenchmen[nHenchman].m_nSupportEffectParam = nValue;
    pStyles->Unload2DArray();
    delete pStyles;
    g_pAppBase->GetCampaign()->AddObjectToTagLookup(pHenchman->m_sTag, pHenchman->m_oidSelf.GetId(), 1);
    pLevels->Unload2DArray();
    delete pLevels;
    pHenchman->GetCGameObject_AI()->SetFaction(HENCHMAN_FACTION);
    pHenchman->SetCombatNeutralBehavior(HENCHMAN_NEUTRAL_BEHAVIOR);
    pHenchman->SetUseDefaultStyleAI(FALSE);
    pHenchman->SetCombatTemplate(HENCHMAN_COMBAT_TEMPLATE);
}

CExoString CPlayerCreature::GetHenchmanRimName(int nHenchman)
{
    CExoString sRimName("HD0:\\Data\\");
    sRimName = sRimName + "h_";
    CExoString sResRef;
    g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN)->GetCExoStringEntry(nHenchman, HENCHMEN_COLUMN_BASERESREF, &sResRef);
    int nPosition = sResRef.Find('_');
    if (nPosition < 0)
    {
        return CExoString();
    }
    sRimName = sRimName + sResRef.SubString(nPosition + 1, -1);
    sRimName = sRimName + "-a";
    return sRimName;
}

// PC 0x004E69A0
CExoString CPlayerCreature::GetHenchmanResref(int nHenchman)
{
    CExoString sResRef = GetHenchmanBaseResref(nHenchman);
    sResRef = sResRef + "0";
    return sResRef;
}

// PC 0x004E6A70
BOOL CPlayerCreature::GetHenchmanAvailable(int nHenchman, int nType)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return FALSE;
    }
    return m_aHenchmen[nHenchman].m_pAvailable[nType];
}

// the message of a locked henchman without one of his own
#define TLK_STRREF_HENCHMAN_LOCKED      41440

STRREF CPlayerCreature::GetHenchmanLockStrRef(int nHenchman)
{
    int nStrRef = TLK_STRREF_HENCHMAN_LOCKED;
    if (m_aHenchmen[nHenchman].m_nLockStrRef != -1)
    {
        nStrRef = m_aHenchmen[nHenchman].m_nLockStrRef;
    }
    else
    {
        g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN)->GetINTEntry(nHenchman, "LockStrRef", &nStrRef);
    }
    return nStrRef;
}

// PC 0x004E6AA0
void CPlayerCreature::SetHenchmanLockStrRef(int nHenchman, STRREF nStrRef)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    m_aHenchmen[nHenchman].m_nLockStrRef = nStrRef;
}

// PC 0x004E6AD0
unsigned char CPlayerCreature::GetHenchmanState(int nHenchman, int nType)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return 0;
    }
    return m_aHenchmen[nHenchman].m_pStates[nType];
}

// PC 0x004F4CC0
void CPlayerCreature::SetHenchmanState(int nHenchman, int nType, int nState)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN || nType < 0 || nType >= HENCHMAN_NUM_STATE_TYPES)
    {
        return;
    }
    C2DA* pStates = g_pRules->Get2DArrays()->GetHenchStatesTable();
    if (nState < 0 && nState >= pStates->GetNumRows())
    {
        return;
    }
    int nAvailable;
    pStates->GetINTEntry(nState, "AVAILABLE", &nAvailable);
    m_aHenchmen[nHenchman].m_pAvailable[nType] = nAvailable;
    if (nHenchman == HENCHMAN_WILD_FLOWER)
    {
        if (nType == 0)
        {
            m_aHenchmen[HENCHMAN_WILD_FLOWER_QUOTE].m_pAvailable[0] = nAvailable;
        }
        else if (nType == 1)
        {
            m_aHenchmen[HENCHMAN_WILD_FLOWER_ALTERNATE_QUOTE].m_pAvailable[0] = nAvailable;
        }
    }
    if (!m_aHenchmen[nHenchman].m_pAvailable[nType] && m_nCurrentHenchman == nHenchman)
    {
        SetCurrentlySelectedHenchman(HENCHMAN_NONE, 0, CObjectId::INVALID_ID, CObjectId::INVALID_ID, FALSE);
    }
    if (!m_aHenchmen[nHenchman].m_pStates[nType] && nState)
    {
        CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_HENCHMAN_STATE, TLK_STRREF_HENCHMAN_STATE_CHANGED);
    }
    m_aHenchmen[nHenchman].m_pStates[nType] = nState;
    if (nHenchman == HENCHMAN_WILD_FLOWER)
    {
        if (nType == 0)
        {
            m_aHenchmen[HENCHMAN_WILD_FLOWER_QUOTE].m_pStates[0] = nState;
        }
        else if (nType == 1)
        {
            m_aHenchmen[HENCHMAN_WILD_FLOWER_ALTERNATE_QUOTE].m_pStates[0] = nState;
        }
    }
}

float CPlayerCreature::GetHenchmanStatMax(int nHenchman)
{
    float fStatMax = -1.0f;
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        unsigned char nSubtype = m_aHenchmen[nHenchman].m_nSubtype;
        if (m_aHenchmen[nHenchman].m_pAvailable[nSubtype] && m_aHenchmen[nHenchman].m_pStates[nSubtype] == HENCHMAN_STATE_AVAILABLE)
        {
            fStatMax = m_aHenchmen[nHenchman].m_fStatMax;
        }
    }
    return fStatMax;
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

// PC 0x004E6B00
CExoString& CPlayerCreature::GetHenchmanQuote(int nHenchman, BOOL bAlternate)
{
    EXOASSERTMSG(nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN, "CPlayerCreature::GetHenchmanQuote(): Invalid henchman index.");
    if (nHenchman == HENCHMAN_WILD_FLOWER)
    {
        nHenchman = bAlternate ? HENCHMAN_WILD_FLOWER_ALTERNATE_QUOTE : HENCHMAN_WILD_FLOWER_QUOTE;
    }
    return m_aHenchmen[nHenchman].m_sConversation;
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

// PC 0x004EEF00
BOOL CPlayerCreature::ActivateHenchman(int nHenchman, int nSubtype, Vector& vPosition, Vector& vOrientation, BOOL bCheckLine, CObjectId oidTarget, BOOL bNoEffect, BOOL bIgnoreLock)
{
    CExoString sResRef;
    Vector vSafe(0.0f, 0.0f, 0.0f);
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN ||
        (IsCurrentHenchmanLocked() && !bIgnoreLock) ||
        !m_aHenchmen[nHenchman].m_pAvailable[nSubtype])
    {
        return FALSE;
    }
    sResRef = GetHenchmanResref(nHenchman);
    CCreature* pHenchman;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(g_pAppBase->GetCampaign()->FindObjectInTagLookup(m_aHenchmen[nHenchman].m_sTag.CStr(), 0, 0));
    if (pObject)
    {
        if (pObject->m_oidSelf.GetPersistant())
        {
            EXOWARNING(FALSE, "GetHenchmanObject: Trying to use a static creature with reserved henchman tag! Henchman should only be dynamic!");
            return FALSE;
        }
        pHenchman = pObject->AsCCreature();
        if (pHenchman->m_oidSelf.GetDeleted())
        {
            pHenchman->m_oidSelf.SetDeleted(FALSE);
        }
    }
    else
    {
        pObject = g_pAppBase->GetCampaign()->CreateDynamicGameObject(sResRef.CStr(), OBJECT_TYPE_CREATURE);
        pObject->SetTag(m_aHenchmen[nHenchman].m_sTag.CStr());
        if (!pObject)
        {
            return FALSE;
        }
        pHenchman = pObject->AsCCreature();
    }
    if (!pHenchman)
    {
        return FALSE;
    }
    CGameObject* pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidTarget);
    if (pTarget && pTarget->GetCGameObject_Positional())
    {
        if (pTarget->AsCPlayerCreature())
        {
            Vector vOffset = normalize(-g_pAppBase->GetCampaign()->GetCamera()->GetPosition()) * HENCHMAN_PLACE_DISTANCE;
            vPosition = g_pAppBase->GetCampaign()->GetCamera()->GetPosition() + vOffset;
            CGameObject_Positional* pPositional = pTarget->GetCGameObject_Positional();
            vOrientation = pPositional->m_vPosition - vPosition;
            vOrientation.m_fZ = 0.0f;
        }
        else if (pTarget->AsCCreature())
        {
            Vector vOffset = normalize(-pTarget->GetCGameObject_Positional()->GetOrientation()) * HENCHMAN_PLACE_DISTANCE;
            CGameObject_Positional* pPositional = pTarget->GetCGameObject_Positional();
            vPosition = pPositional->m_vPosition + vOffset;
            vOrientation = pTarget->GetCGameObject_Positional()->GetPosition() - vPosition;
        }
        else
        {
            vPosition = pTarget->GetCGameObject_Positional()->m_vPosition;
            vOrientation = pTarget->GetCGameObject_Positional()->m_vOrientation;
        }
    }
    if (bCheckLine && pTarget->AsCPlayerCreature())
    {
        float fWidth = GetPersonalSpace();
        if (GetArea()->TestDirectLine(pTarget->GetCGameObject_Positional()->GetPosition(), vPosition, fWidth, 0.5f, NULL, CObjectId::INVALID_OID, FALSE) <= 0)
        {
            Vector vOffset = normalize(-pTarget->GetCGameObject_Positional()->GetOrientation()) * HENCHMAN_PLACE_DISTANCE_CLOSE;
            vPosition = g_pAppBase->GetCampaign()->GetCamera()->GetPosition() + vOffset;
            CGameObject_Positional* pPositional = pTarget->GetCGameObject_Positional();
            vOrientation = pPositional->m_vPosition - vPosition;
            vOrientation.m_fZ = 0.0f;
        }
    }
    CWalkHitInfo cHitInfo;
    cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_DRIVABLE;
    if (g_pAppBase->GetCampaign()->GetActiveArea()->ComputeSafeLocation(vPosition, HENCHMAN_SAFE_RANGE, &m_cPathInfo, FALSE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE))
    {
        pHenchman->m_cStatusList.ClearAllStatuses(FALSE);
        if (!pHenchman->IsActive())
        {
            g_pAppBase->GetAIMaster()->ClearTimedEvents(pHenchman->m_oidSelf);
            pHenchman->GetCGameObject_AI()->ClearAllActions();
            pHenchman->Activate();
            if (sResRef == HENCHMAN_YA_ZHEN_RESREF)
            {
                pHenchman->SetOverrideBodyMaterial(1);
            }
        }
        pHenchman->SetPositionFar(vSafe, FALSE);
        pHenchman->SetOrientationFar(vOrientation);
        pHenchman->SetPauseAnimation(FALSE);
        if (m_nCurrentHenchman == nHenchman)
        {
            pHenchman->SetBit(GAMEOBJECT_BIT_NO_COLLIDE);
        }
        else
        {
            pHenchman->ClearBit(GAMEOBJECT_BIT_NO_COLLIDE);
        }
        if (!bNoEffect)
        {
            pHenchman->GetCGameObject_VisualEffects()->Create(VFX_HENCHMAN_ACTIVATED, TRUE, EFFECT_LOD_HIGH, 10, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
        }
    }
    m_aHenchmen[nHenchman].m_oidHenchman = pHenchman->m_oidSelf;
    m_aHenchmen[nHenchman].m_nSubtype = nSubtype;
    SetHenchmanLevel(nHenchman, GetLevel(), FALSE);
    RemoveBreadcrumbs();
    int nAppearance = m_aHenchmen[nHenchman].m_nAppearance;
    if (nAppearance != -1)
    {
        pHenchman->Transform(nAppearance, -1);
        if (pHenchman->GetAnimBase())
        {
            pHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->PlayAnimation("pause", 1.0f, Gob::ANIMATION_FLAG_NO_LOOP, 0.0f, -1.0f, NULL);
        }
    }
    return TRUE;
}

// PC 0x004F1140
BOOL CPlayerCreature::DeactivateHenchman(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return FALSE;
    }
    CCreature* pHenchman = GetHenchmanObject(nHenchman);
    if (pHenchman)
    {
        CleanHenchmenCombatMode(nHenchman, FALSE);
        m_aHenchmen[nHenchman].m_oidHenchman = CObjectId::INVALID_OID;
        pHenchman->Deactivate(FALSE);
    }
    return TRUE;
}

// PC 0x004F11A0
void CPlayerCreature::DeactivateAllHenchmen()
{
    for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
    {
        DeactivateHenchman(nHenchman);
    }
}

// PC 0x004E6B60
int CPlayerCreature::GetHenchmanLevel(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return -1;
    }
    return m_aHenchmen[nHenchman].m_nLevel;
}

// PC 0x004E6B90
BOOL CPlayerCreature::IsValidCombatMode(int nHenchman, int nCombatMode)
{
    BOOL bValid = FALSE;
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return FALSE;
    }
    C2DA* pModeTypes = g_pRules->Get2DArrays()->Get2DA(TWODA_COMBATMODETYPES);
    C2DA* pModes = g_pRules->Get2DArrays()->Get2DA(TWODA_COMBATMODES);
    int nModeGroup = 0;
    pModes->GetINTEntry(nCombatMode, COMBATMODES_COLUMN_TYPE, &nModeGroup);
    for (int nColumn = 1; nColumn <= 3; nColumn++)
    {
        int nGroup = 0;
        pModeTypes->GetINTEntry(m_aHenchmen[nHenchman].m_nCombatModeType, nColumn, &nGroup);
        if (nGroup > 0 && nGroup == nModeGroup)
        {
            bValid = TRUE;
            break;
        }
    }
    return bValid;
}

// PC 0x004E6C60
int CPlayerCreature::GetHenchmanCombatModeType(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return -1;
    }
    return m_aHenchmen[nHenchman].m_nCombatModeType;
}

// PC 0x004E6C90
int CPlayerCreature::GetHenchmanCombatMode(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return -1;
    }
    return m_aHenchmen[nHenchman].m_nCombatMode;
}

// PC 0x004F4E80
void CPlayerCreature::SetHenchmanCombatMode(int nHenchman, int nCombatMode)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    if (m_aHenchmen[nHenchman].m_nCombatMode != (unsigned short)nCombatMode)
    {
        CleanHenchmenCombatMode(nHenchman, TRUE);
        m_aHenchmen[nHenchman].m_nCombatMode = (unsigned short)nCombatMode;
        ActivateHenchmenCombatMode(nHenchman);
    }
}

// PC 0x004E6CC0
void CPlayerCreature::SetHenchmanFollowPlayer(int nHenchman, BOOL bFollow)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    m_aHenchmen[nHenchman].m_bFollowPlayer = bFollow;
}

// PC 0x004E6CF0
BOOL CPlayerCreature::GetHenchmanFollowPlayer(int nHenchman)
{
    int nResult = 0;
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        nResult = m_aHenchmen[nHenchman].m_bFollowPlayer;
    }
    return nResult;
}

// PC 0x004F1200
void CPlayerCreature::ActivateHenchmenCombatMode(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    int nCombatMode = m_aHenchmen[nHenchman].m_nCombatMode;
    CCreature* pHenchman = GetHenchmanObject(nHenchman);
    if (!m_aHenchmen[nHenchman].m_pAvailable[m_aHenchmen[nHenchman].m_nSubtype] ||
        m_aHenchmen[nHenchman].m_pStates[m_aHenchmen[nHenchman].m_nSubtype] != HENCHMAN_STATE_AVAILABLE ||
        !pHenchman || !pHenchman->m_nCombatState)
    {
        return;
    }
    if (nHenchman == m_nCurrentHenchman && m_nPreviousHenchman == HENCHMAN_NONE)
    {
        // in some modes another henchman takes the place of this one
        int nNewHenchman;
        C2DA* pHenchmen = g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN);
        if (m_aHenchmen[m_nCurrentHenchman].m_nSubtype == 0)
        {
            pHenchmen->GetINTEntry(m_nCurrentHenchman, "CombatSubType0", &nNewHenchman);
        }
        else
        {
            pHenchmen->GetINTEntry(m_nCurrentHenchman, "CombatSubType1", &nNewHenchman);
        }
        if (nNewHenchman != m_nCurrentHenchman && nNewHenchman != -1)
        {
            Vector vPosition = pHenchman->m_cPositional.m_vPosition;
            Vector vOrientation = pHenchman->m_cPositional.m_vOrientation;
            int nSubtype = m_aHenchmen[m_nCurrentHenchman].m_nSubtype;
            m_nPreviousHenchmanSubtype = nSubtype;
            pHenchman->SetStatus(STATUS_COMBAT_HOLD, TRUE, (unsigned int)-1, 2.0f);
            pHenchman->SetDespawnAnimation((unsigned short)-1);
            DeactivateHenchman(m_nCurrentHenchman);
            pHenchman->SetStatus(STATUS_COMBAT_HOLD, FALSE, (unsigned int)-1, 2.0f);
            m_nPreviousHenchman = m_nCurrentHenchman;
            ActivateHenchman(nNewHenchman, 0, vPosition, vOrientation, FALSE, CObjectId::INVALID_OID, TRUE, TRUE);
            pHenchman = GetHenchmanObject(nNewHenchman);
            if (pHenchman)
            {
                if (!pHenchman->IsActive())
                {
                    pHenchman->Activate();
                }
                pHenchman->m_nRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoomIndex(pHenchman->m_cPositional.m_vPosition);
                if (pHenchman->GetDead())
                {
                    CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_RESURRECTION, 0);
                    pEffect->SetInteger(0, 1);
                    pHenchman->ApplyEffect(pEffect, FALSE, FALSE);
                    RestoreHenchmanStats(nNewHenchman);
                    m_aHenchmen[nNewHenchman].m_bDead = FALSE;
                }
                if (pHenchman->GetAnimBase())
                {
                    pHenchman->GetCGameObject_VisualEffects()->Create(VFX_HENCHMAN_APPEAR, TRUE, EFFECT_LOD_HIGH, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
                    pHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
                    if (pHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                    {
                        pHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
                    }
                    pHenchman->GetAnimBase()->FadeAlpha(1.0f, 0.5f);
                }
                else
                {
                    pHenchman->m_nHenchmanState = 1;
                }
                m_nCurrentHenchman = nNewHenchman;
            }
            else
            {
                ActivateHenchman(m_nCurrentHenchman, nSubtype, vPosition, vOrientation, FALSE, CObjectId::INVALID_OID, TRUE, TRUE);
            }
            pHenchman = GetHenchmanObject(m_nCurrentHenchman);
        }
        else
        {
            m_nPreviousHenchman = HENCHMAN_NONE;
        }
    }
    int nTemplate;
    int nTargetClass;
    int nFavoredMove;
    int nFaction;
    int nAvoidState;
    int nStatus;
    C2DA* pCombatModes = g_pRules->Get2DArrays()->Get2DA(TWODA_COMBATMODES);
    pCombatModes->GetINTEntry(nCombatMode, COMBATMODES_COLUMN_TEMPLATE, &nTemplate);
    pCombatModes->GetINTEntry(nCombatMode, COMBATMODES_COLUMN_TARGETCLASS, &nTargetClass);
    pCombatModes->GetINTEntry(nCombatMode, COMBATMODES_COLUMN_FAVOREDMOVE, &nFavoredMove);
    pCombatModes->GetINTEntry(nCombatMode, COMBATMODES_COLUMN_FACTION, &nFaction);
    pCombatModes->GetINTEntry(nCombatMode, COMBATMODES_COLUMN_AVOIDSTATE, &nAvoidState);
    pCombatModes->GetINTEntry(nCombatMode, COMBATMODES_COLUMN_STATUS, &nStatus);
    if (pHenchman)
    {
        pHenchman->GetCGameObject_AI()->SetFaction(nFaction);
        pHenchman->SetCombatTemplate(nTemplate);
        pHenchman->m_cTargetingSystem.SetFavoredTargetClass(nTargetClass);
        pHenchman->SetFavoredMove(nFavoredMove);
        pHenchman->m_pCombatAI->CleanAvoidStates();
        pHenchman->m_pCombatAI->SetAvoidState(nAvoidState, TRUE);
        if (nStatus != -1)
        {
            pHenchman->SetStatus(nStatus, TRUE, (unsigned int)-1, 2.0f);
            if (nStatus == STATUS_HENCHMAN_SUPPORT)
            {
                CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(m_aHenchmen[nHenchman].m_nSupportEffect, m_aHenchmen[nHenchman].m_nSupportEffectParam);
                if (pEffect)
                {
                    pEffect->SetCreator(pHenchman->m_oidSelf);
                    pEffect->SetUnblockable(TRUE);
                    pEffect->m_bKeepBlockEffect = TRUE;
                    ApplyEffect(pEffect, FALSE, FALSE);
                    if (pHenchman->GetStatus(STATUS_BLOCKING))
                    {
                        pHenchman->m_pCombatAI->StopBlocking();
                    }
                    pHenchman->ReorientToCombatTarget(this, TRUE, TRUE);
                    pHenchman->m_pCombatAI->StopBlocking();
                    pHenchman->ActivateNeutralBehavior();
                    PlayHenchmanSupportTransitionAnimation(TRUE, pHenchman);
                    CCrustEffect::Create(CRUST_EFFECT_HEALING_DURATION, pHenchman->m_oidSelf, EFFECT_LOD_HIGH, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
                }
                pHenchman->UnEquipWeapons();
            }
        }
        else
        {
            pHenchman->EquipWeapons(FALSE);
        }
        m_nCombatModeStartTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
        pHenchman->SetMinimumHealth(0);
        pHenchman->ClearBit(GAMEOBJECT_BIT_NO_COLLIDE);
    }
}

// PC 0x004EF6F0
void CPlayerCreature::CleanHenchmenCombatMode(int nHenchman, BOOL bPlayTransition)
{
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        CCreature* pHenchman = GetHenchmanObject(nHenchman);
        if (pHenchman)
        {
            pHenchman->m_pCombatAI->CleanAvoidStates();
            if (pHenchman->GetStatus(STATUS_HENCHMAN_SUPPORT) && bPlayTransition)
            {
                PlayHenchmanSupportTransitionAnimation(FALSE, pHenchman);
            }
            GetCGameObject_Effects()->RemoveEffectByCreator(pHenchman->m_oidSelf.GetId());
            CCrustEffect::Finish(pHenchman->m_oidSelf, CRUST_EFFECT_HEALING_DURATION, TRUE);
            int nStatus = -1;
            C2DA* pCombatModes = g_pRules->m_p2DArrays->Get2DA(TWODA_COMBATMODES);
            pCombatModes->GetINTEntry(m_aHenchmen[nHenchman].m_nCombatMode, COMBATMODES_COLUMN_STATUS, &nStatus);
            if (nStatus != -1)
            {
                pHenchman->SetStatus(nStatus, FALSE, (unsigned int)-1, 2.0f);
            }
            if (m_nPreviousHenchman != HENCHMAN_NONE && !bPlayTransition)
            {
                CCreature* pCurrent = GetHenchmanObject(m_nCurrentHenchman);
                if (pCurrent && pCurrent == pHenchman)
                {
                    Vector vPosition = pCurrent->m_cPositional.m_vPosition;
                    Vector vOrientation = pCurrent->m_cPositional.m_vOrientation;
                    RestoreHenchmanStats(nHenchman);
                    pCurrent->SetDespawnAnimation((unsigned short)-1);
                    pCurrent->Deactivate(FALSE);
                    ActivateHenchman(m_nPreviousHenchman, m_nPreviousHenchmanSubtype, vPosition, vOrientation, FALSE, CObjectId::INVALID_OID, TRUE, TRUE);
                    CCreature* pPrevious = GetHenchmanObject(GetPreviousHenchman());
                    if (pPrevious)
                    {
                        if (!pPrevious->IsActive() && !GetIsStunnedOrKnockedDown())
                        {
                            pPrevious->Activate();
                        }
                        if (pPrevious->GetAnimBase())
                        {
                            pPrevious->GetCGameObject_VisualEffects()->Create(VFX_HENCHMAN_APPEAR, TRUE, EFFECT_LOD_HIGH, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
                            pPrevious->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
                            if (pPrevious->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                            {
                                pPrevious->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
                            }
                            pPrevious->GetAnimBase()->FadeAlpha(1.0f, 0.5f);
                        }
                        else
                        {
                            pPrevious->m_nHenchmanState = 1;
                        }
                        pPrevious->SetPauseAnimation(FALSE);
                        m_nCurrentHenchman = GetPreviousHenchman();
                        m_nPreviousHenchman = HENCHMAN_NONE;
                        nHenchman = m_nCurrentHenchman;
                        pHenchman = pPrevious;
                    }
                }
            }
            unsigned __int64 nSnapshotTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
            m_aHenchmen[nHenchman].m_fCombatTime += (nSnapshotTime - m_nCombatModeStartTime) * 0.000001f;
            if (pHenchman)
            {
                pHenchman->SetBit(GAMEOBJECT_BIT_NO_COLLIDE);
                if (pHenchman->m_pCombatAnimation)
                {
                    pHenchman->m_pCombatAnimation->m_nNeutralAnimation = -1;
                }
            }
        }
    }
}

// PC 0x004E6D20
void CPlayerCreature::PlayHenchmanSupportTransitionAnimation(BOOL bEnter, CCreature* pHenchman)
{
    if (!pHenchman->GetIsStunnedOrKnockedDown())
    {
        CCombatAnimationElement cElement;
        int nAnimation = ANIMATION_HENCHMAN_SUPPORT_ENTER;
        if (!bEnter)
        {
            nAnimation = ANIMATION_HENCHMAN_SUPPORT_EXIT;
        }
        float fSpeed = 1.5f;
        if (!bEnter)
        {
            fSpeed = 2.5f;
        }
        cElement.m_nAnimation = nAnimation;
        cElement.m_nStyle = pHenchman->GetCurrentStyle();
        cElement.m_nStyleLevel = pHenchman->GetCurrentStyleLevel();
        cElement.m_nType = 0;
        cElement.m_fSpeed = fSpeed;
        if (bEnter)
        {
            pHenchman->m_pCombatAnimation->Reset(FALSE, FALSE);
        }
        else
        {
            pHenchman->m_pCombatAnimation->m_nNeutralAnimation = NEUTRAL_ANIMATION_DEFAULT;
        }
        pHenchman->m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
    }
}

// PC 0x004F1890
void CPlayerCreature::TransformHenchman(int nHenchman, int nNewHenchman)
{
    CCreature* pHenchman = GetHenchmanObject(nHenchman);
    if (pHenchman && nHenchman != m_nCurrentHenchman && nNewHenchman != m_nCurrentHenchman &&
        nNewHenchman != nHenchman && nNewHenchman != -1)
    {
        if (pHenchman->GetDead())
        {
            CGameEffect* pEffect = g_pAppBase->GetCampaign()->Create2DAEffect(EFFECT_2DA_RESURRECTION, 0);
            pEffect->SetInteger(0, 1);
            pHenchman->ApplyEffect(pEffect, FALSE, FALSE);
        }
        RestoreHenchmanStats(nHenchman);
        Vector vPosition = pHenchman->m_cPositional.m_vPosition;
        Vector vOrientation = pHenchman->m_cPositional.m_vOrientation;
        pHenchman->SetDespawnAnimation((unsigned short)-1);
        DeactivateHenchman(nHenchman);
        ActivateHenchman(nNewHenchman, 0, vPosition, vOrientation, FALSE, CObjectId::INVALID_OID, TRUE, TRUE);
        CCreature* pNewHenchman = GetHenchmanObject(nNewHenchman);
        if (pNewHenchman)
        {
            pNewHenchman->GetCGameObject_VisualEffects()->Create(VFX_HENCHMAN_APPEAR, TRUE, EFFECT_LOD_HIGH, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 0.0f));
            if (pNewHenchman->GetAnimBase())
            {
                pNewHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->SetModAlpha(0.0f);
                if (pNewHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    pNewHenchman->GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(0.0f);
                }
                pNewHenchman->GetAnimBase()->FadeAlpha(1.0f, 0.5f);
            }
        }
        else
        {
            ActivateHenchman(nHenchman, m_aHenchmen[nHenchman].m_nSubtype, vPosition, vOrientation, FALSE, CObjectId::INVALID_OID, TRUE, TRUE);
        }
    }
}

void CPlayerCreature::SetHenchmanPortrait(int nHenchman, CResRef cPortrait)
{
    if (nHenchman > 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        m_aHenchmen[nHenchman].m_cPortrait = cPortrait;
    }
}

// PC 0x004E6E20
CResRef CPlayerCreature::GetHenchmanPortrait(int nHenchman, int nSubtype)
{
    CResRef cPortrait;
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        cPortrait = m_aHenchmen[nHenchman].m_cPortrait;
        if (nHenchman == HENCHMAN_WILD_FLOWER)
        {
            if (nSubtype == 0)
            {
                cPortrait = m_aHenchmen[HENCHMAN_WILD_FLOWER_QUOTE].m_cPortrait;
            }
            else
            {
                cPortrait = m_aHenchmen[HENCHMAN_WILD_FLOWER_ALTERNATE_QUOTE].m_cPortrait;
            }
        }
        if (m_nCurrentHenchman != HENCHMAN_NONE && m_bLockCurrentHenchman && nHenchman != m_nCurrentHenchman &&
            m_aHenchmen[nHenchman].m_pStates[nSubtype] == HENCHMAN_STATE_AVAILABLE && nHenchman != HENCHMAN_ZIN_BU)
        {
            cPortrait += "q";
        }
        else
        {
            switch (m_aHenchmen[nHenchman].m_pStates[nSubtype])
            {
            case HENCHMAN_STATE_AVAILABLE:
                if (nHenchman != m_nCurrentHenchman && g_pAppBase->IsPlayerInCombatState())
                {
                    cPortrait += "q";
                }
                else
                {
                    switch (m_aHenchmen[nHenchman].m_nPortraitType)
                    {
                    case HENCHMAN_PORTRAITTYPE_GOOD:
                        cPortrait += "g";
                        break;
                    case HENCHMAN_PORTRAITTYPE_EVIL:
                        cPortrait += "e";
                        break;
                    }
                }
                break;
            case HENCHMAN_STATE_UNAVAILABLE:
                cPortrait += "d";
                break;
            case HENCHMAN_STATE_KIDNAPPED:
                cPortrait += "q";
                break;
            case HENCHMAN_STATE_WAITING_OUTSIDE:
                cPortrait += "q";
                break;
            case HENCHMAN_STATE_LEFTPARTY:
                cPortrait += "q";
                break;
            case HENCHMAN_STATE_DEFEATED:
                cPortrait += "q";
                break;
            default:
                cPortrait += "q";
                break;
            }
        }
    }
    return cPortrait;
}

// PC 0x004E7210
int CPlayerCreature::GetHenchmanDecription(int nHenchman)
{
    int nResult = 0;
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        nResult = m_aHenchmen[nHenchman].m_nDescription;
    }
    return nResult;
}

int CPlayerCreature::GetHenchmanUnavailableMessage(int nHenchman)
{
    int nStrRef = 0;
    if (nHenchman >= 0 && nHenchman < PLAYER_NUM_HENCHMEN)
    {
        unsigned char nSubtype = m_aHenchmen[nHenchman].m_nSubtype;
        if (!m_aHenchmen[nHenchman].m_pAvailable[nSubtype])
        {
            switch (m_aHenchmen[nHenchman].m_pStates[nSubtype])
            {
            case HENCHMAN_STATE_LEFTPARTY:
                nStrRef = m_aHenchmen[nHenchman].m_nLeftPartyStrRef;
                break;
            case HENCHMAN_STATE_KIDNAPPED:
                nStrRef = m_aHenchmen[nHenchman].m_nKidnappedStrRef;
                break;
            case HENCHMAN_STATE_DEFEATED:
                nStrRef = m_aHenchmen[nHenchman].m_nDefeatedStrRef;
                break;
            }
        }
    }
    return nStrRef;
}

// PC 0x004E7240
CObjectId CPlayerCreature::GetCurrentHenchmenObjectId()
{
    CObjectId oidHenchman = CObjectId::INVALID_OID;
    if (m_nCurrentHenchman < PLAYER_NUM_HENCHMEN)
    {
        oidHenchman = m_aHenchmen[m_nCurrentHenchman].m_oidHenchman;
    }
    return oidHenchman;
}

// PC 0x004E7280
void CPlayerCreature::SetHenchmanPortraitType(int nHenchman, int nType)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return;
    }
    m_aHenchmen[nHenchman].m_nPortraitType = nType;
}

int CPlayerCreature::GetNumFollowersAttained()
{
    int nFollowers = 0;
    for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
    {
        if (nHenchman == HENCHMAN_WILD_FLOWER_QUOTE || nHenchman == HENCHMAN_WILD_FLOWER_ALTERNATE_QUOTE)
        {
            continue;
        }
        if (nHenchman == HENCHMAN_WILD_FLOWER)
        {
            if (m_aHenchmen[nHenchman].m_pStates[0] == HENCHMAN_STATE_AVAILABLE)
            {
                nFollowers++;
            }
            if (m_aHenchmen[nHenchman].m_pStates[1] == HENCHMAN_STATE_AVAILABLE)
            {
                nFollowers++;
            }
        }
        else if (m_aHenchmen[nHenchman].m_pStates[0] == HENCHMAN_STATE_AVAILABLE)
        {
            nFollowers++;
        }
    }
    return nFollowers;
}

// PC 0x004E72B0
BOOL CPlayerCreature::AcquireHenchmanStore()
{
    BOOL bResult = FALSE;
    CObjectId oidStore = g_pAppBase->GetCampaign()->FindObjectInTagLookup(HENCHMAN_STORE_TAG, 0, 0);
    CGameObject* pStore = g_pAppBase->GetCampaign()->GetGameObject(oidStore);
    if (pStore)
    {
        CGameObject* pCopy = g_pAppBase->GetCampaign()->CreateDynamicGameObject(pStore->m_cResRef, OBJECT_TYPE_STORE);
        if (pCopy)
        {
            pCopy->Activate();
            pCopy->AsCStore()->CopyStore((CStore*)pStore);
            pCopy->SetTag(HENCHMAN_STORE_COPY_TAG);
            g_pAppBase->GetCampaign()->AddObjectToTagLookup(pCopy->m_sTag, pCopy->m_oidSelf.m_nId, 1);
        }
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x004E73F0
BOOL CPlayerCreature::SaveHenchmanStore(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bResult = FALSE;
    CObjectId oidStore = g_pAppBase->GetCampaign()->FindObjectInTagLookup(HENCHMAN_STORE_COPY_TAG, 0, 0);
    CGameObject* pStore = g_pAppBase->GetCampaign()->GetGameObject(oidStore);
    if (pStore)
    {
        pStore->Save(pRes, pStruct);
        bResult = TRUE;
    }
    return bResult;
}
// PC 0x004E74A0
BOOL CPlayerCreature::LoadHenchmanStore(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bResult = FALSE;
    unsigned long nIterator;
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetFirst(0, OBJECT_TYPE_STORE, nIterator);
    while (pObject)
    {
        if (pObject->m_sTag == HENCHMAN_STORE_COPY_TAG)
        {
            g_pAppBase->GetCampaign()->DeleteGameObject(pObject->m_oidSelf);
        }
        pObject = g_pAppBase->GetCampaign()->GetNext(0, OBJECT_TYPE_STORE, nIterator);
    }
    CGameObject* pStore = g_pAppBase->GetCampaign()->CreateDynamicGameObject("", OBJECT_TYPE_STORE);
    if (pStore)
    {
        pStore->Load(pRes, pStruct);
        g_pAppBase->GetCampaign()->AddObjectToTagLookup(pStore->m_sTag, pStore->m_oidSelf.m_nId, 1);
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x004E7570
BOOL CPlayerCreature::CanAffordStyleSwitch(int nStyle, BOOL bFeedback)
{
    BOOL bAfford = TRUE;
    if (GetStatus(STATUS_STAY_TRANSFORMED))
    {
        return FALSE;
    }
    struct
    {
        int nCrustEffect;
        int nShortStat;
    } cCost;
    cCost.nCrustEffect = 0;
    cCost.nShortStat = STYLE_SWITCH_STAT_NONE;
    int nRequired = GetRequirementForStyle(nStyle, STAT_CHI, &cCost.nCrustEffect);
    if (GetStat(STAT_CHI) < nRequired && !GetStatus(STATUS_TRANSFORMED))
    {
        bAfford = FALSE;
        cCost.nShortStat = STAT_CHI;
    }
    else
    {
        nRequired = GetRequirementForStyle(nStyle, STAT_FOCUS, &cCost.nCrustEffect);
        if (GetStat(STAT_FOCUS) < nRequired)
        {
            bAfford = FALSE;
            cCost.nShortStat = STAT_FOCUS;
        }
        else
        {
            nRequired = GetRequirementForStyle(nStyle, STAT_HEALTH, &cCost.nCrustEffect);
            if (GetStat(STAT_HEALTH) < nRequired)
            {
                bAfford = FALSE;
                cCost.nShortStat = STAT_HEALTH;
            }
        }
    }
    if (bFeedback && !bAfford)
    {
        CCrustEffect::Create(cCost.nCrustEffect, m_oidSelf, EFFECT_LOD_HIGH, CRUST_DURATION_ANIMATION, TRUE, FALSE, TRUE);
        if (AsCPlayerCreature())
        {
            switch (cCost.nShortStat)
            {
            case STAT_FOCUS:
                CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_NO_FOCUS, TLK_STRREF_NOT_ENOUGH_FOCUS);
                break;
            case STAT_CHI:
                CFloatyManager().CreateFloatyTextFireAndForget(this, FLOATY_TYPE_NO_CHI, TLK_STRREF_NOT_ENOUGH_CHI);
                break;
            }
        }
    }
    return bAfford;
}

float CPlayerCreature::GetCurrentCombatAreaCameraAngle()
{
    float fAngle = 1.0f;
    CTrigger* pArea = NULL;
    for (int nArea = 0; nArea < m_pTriggerList->m_lTriggers.num; nArea++)
    {
        CTrigger* pTrigger = m_pTriggerList->GetCombatArea(nArea, FALSE);
        if (pTrigger)
        {
            pArea = pTrigger;
            if (pArea->m_pCombatAreaInfo->m_bActive)
            {
                break;
            }
        }
    }
    if (pArea)
    {
        fAngle = pArea->m_pCombatAreaInfo->m_fInitialCameraAngle;
    }
    return fAngle;
}

// PC 0x004E7700
BOOL CPlayerCreature::SetCombatCameraBehavior(int nBehavior)
{
    if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_COMBAT_CAMERA)
    {
        m_pCamTransitionManager->m_pCombatCamera->SetCombatCameraBehavior(nBehavior, FALSE);
        return TRUE;
    }
    return FALSE;
}

int CPlayerCreature::RestorePrevCameraBehavior(CCameraParameters* pParameters)
{
    return SetCameraBehavior(m_pCamTransitionManager->m_nPreviousCameraType, pParameters);
}

void CPlayerCreature::RecommendedLevelUp(int nPoints)
{
    if ((unsigned int)m_nBody >= (unsigned int)m_nMind && (unsigned int)m_nBody >= (unsigned int)m_nSpirit)
    {
        m_nBody += nPoints;
        SetHealthBase(GetHealthBase() + (int)(nPoints * PLAYER_STAT_POINTS));
        SetHealth((int)m_fHealth + nPoints * PLAYER_STAT_POINTS, FALSE);
    }
    else if ((unsigned int)m_nMind >= (unsigned int)m_nBody && (unsigned int)m_nMind >= (unsigned int)m_nSpirit)
    {
        m_nMind += nPoints;
        SetFocus(m_cFocus.m_fStatMax + nPoints);
        HealFocusToFull();
    }
    else
    {
        m_nSpirit += nPoints;
        SetChiBase(GetChiBase() + (int)(nPoints * PLAYER_STAT_POINTS));
        SetChi((int)m_fChi + nPoints * PLAYER_STAT_POINTS, FALSE);
    }

    BOOL bDone;
    do
    {
        bDone = TRUE;
        CStyleDescriptor* pBestStyle = NULL;
        BOOL bLevelUp;
        for (int nSlot = 0; nSlot < STYLEMAPPING_NUM_SLOTS; nSlot++)
        {
            int nStyle = m_cStyleMapping.m_anStyle[nSlot];
            if (nStyle == -1)
            {
                continue;
            }
            CStyleDescriptor* pStyle = m_lStyles[GetStyleIndexOfStyleID(nStyle)];
            CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(pStyle->m_nStyle);
            int nType = pGroup ? pGroup->m_nType : 0;
            if (g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES)->GetINTEntry(nType, STYLETYPES_COLUMN_LEVELUP, &bLevelUp) && bLevelUp)
            {
                if (pBestStyle == NULL || pBestStyle->GetNumOpenPips() < pStyle->GetNumOpenPips())
                {
                    pBestStyle = pStyle;
                }
            }
        }
        if (pBestStyle == NULL)
        {
            for (unsigned int nIndex = 0; nIndex < m_lStyles.num; nIndex++)
            {
                CStyleDescriptor* pStyle = m_lStyles[nIndex];
                CStyleGroup* pGroup = g_pAppBase->GetCombat()->GetStyleGroup(pStyle->m_nStyle);
                int nType = pGroup ? pGroup->m_nType : 0;
                if (g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES)->GetINTEntry(nType, STYLETYPES_COLUMN_LEVELUP, &bLevelUp) && bLevelUp)
                {
                    if (pBestStyle == NULL || pBestStyle->GetNumOpenPips() < pStyle->GetNumOpenPips())
                    {
                        pBestStyle = pStyle;
                    }
                }
            }
        }
        if (pBestStyle == NULL)
        {
            break;
        }

        int nStyleDataRow;
        g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST)->GetINTEntry(pBestStyle->m_nStyle, STYLESUPERLIST_COLUMN_STYLEDATA, &nStyleDataRow);
        C2DA* pStyleData = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEDATA);
        BOOL bUseExcel = FALSE;
        pStyleData->GetINTEntry(nStyleDataRow, "UseExcel", &bUseExcel);
        C2DA* pLevelUp = new C2DA;
        BOOL bLoad2DA = TRUE;
        if (g_pRules->Get2DArrays()->GetUseExcel() && bUseExcel)
        {
            CExoString sWorkbook;
            CExoString sWorksheet;
            pStyleData->GetCExoStringEntry(nStyleDataRow, "Workbook", &sWorkbook);
            pStyleData->GetCExoStringEntry(nStyleDataRow, "LevelUpWorksheet", &sWorksheet);
            bLoad2DA = !pLevelUp->Load2DArray(sWorkbook, sWorksheet);
        }
        if (bLoad2DA)
        {
            CExoString s2DA;
            pStyleData->GetCExoStringEntry(nStyleDataRow, "LevelUp2DA", &s2DA);
            pLevelUp->SetResRef(s2DA, FALSE);
            pLevelUp->Load2DArray();
        }

        C2DA* pLevelUpRows = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLE_LEVEL_UP);
        for (int nLevel = 0; nLevel < pLevelUp->GetNumRows() && bDone; nLevel++)
        {
            int nNumChoices;
            pLevelUp->GetINTEntry(nLevel, STYLELEVELUP_COLUMN_NUMCHOICES, &nNumChoices);
            for (int nChoice = 0; nChoice < nNumChoices; nChoice++)
            {
                if (!(pBestStyle->m_cLevelInfo.GetChoices(nLevel + 1) & (1i64 << nChoice)))
                {
                    int nRow;
                    int nCost;
                    pLevelUp->GetINTEntry(nLevel, nChoice + STYLELEVELUP_COLUMN_CHOICES, &nRow);
                    pLevelUpRows->GetINTEntry(nRow, STYLEADVANCE_COLUMN_COSTTOLEVELUP, &nCost);
                    if (nCost <= (int)m_cStyleMapping.m_nCombatStylePoints)
                    {
                        ApplyStyleLevelUpChoice(pBestStyle, nLevel, nChoice, pLevelUp);
                        m_cStyleMapping.m_nCombatStylePoints -= nCost;
                        bDone = FALSE;
                        break;
                    }
                }
            }
        }
    } while (!bDone);
}

// PC 0x004F1B40
int CPlayerCreature::SetCameraBehavior(int nType, CCameraParameters* pParameters)
{
    if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 || nType == BEHAVIOUR_TYPE_CUTSCENE_CAMERA || nType == BEHAVIOUR_TYPE_DIALOG_CAMERA)
    {
        m_bCameraTransition = TRUE;
        m_pCamTransitionManager->InitiateTransition(nType, pParameters);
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

// PC 0x004F1B90
int CPlayerCreature::RestoreDefRoomCameraBehavior()
{
    m_bCameraTransition = TRUE;
    CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(m_cPositional.m_vPosition, NULL, NULL);
    if (pRoom == NULL)
    {
        EXOWARNING(FALSE, "RestoreDefRoomCameraBehavior: No room found when trying to restore default camera behavior");
        return 0;
    }

    CCameraParameters* pParameters = pRoom->m_pCameraParameters;
    if (pParameters != NULL && pParameters->m_pBezierTrack != NULL)
    {
        m_pCamTransitionManager->InitiateTransition(BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA, pParameters);
        return 0;
    }
    if (m_bInDialog)
    {
        m_bRestoreCameraPending = TRUE;
    }
    else
    {
        m_pCamTransitionManager->InitiateTransition(BEHAVIOUR_TYPE_EXPLORE_CAMERA, pParameters);
    }
    return 0;
}

// PC 0x004E7750
void CPlayerCreature::SaveHenchmanData(CResGFF* pRes, CResStruct* pStruct)
{
    CResList cHenchList;
    CResStruct cHenchStruct;
    if (pRes->AddList(&cHenchList, pStruct, "HenchList"))
    {
        for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
        {
            pRes->AddListElement(&cHenchStruct, &cHenchList, 0);
            pRes->WriteFieldCExoString(&cHenchStruct, m_aHenchmen[nHenchman].m_sTag, "BaseResref");
            unsigned char nState = m_aHenchmen[nHenchman].m_pStates[0];
            if (nState)
            {
                pRes->WriteFieldBYTE(&cHenchStruct, nState, "State");
            }
            unsigned char nState2 = m_aHenchmen[nHenchman].m_pStates[1];
            if (nState2)
            {
                pRes->WriteFieldBYTE(&cHenchStruct, nState2, "State2");
            }
            if (m_aHenchmen[nHenchman].m_pAvailable[0])
            {
                pRes->WriteFieldINT(&cHenchStruct, m_aHenchmen[nHenchman].m_pAvailable[0], "Available");
            }
            if (m_aHenchmen[nHenchman].m_pAvailable[1])
            {
                pRes->WriteFieldINT(&cHenchStruct, m_aHenchmen[nHenchman].m_pAvailable[1], "Available2");
            }
            unsigned char nLevel = m_aHenchmen[nHenchman].m_nLevel;
            if (nLevel)
            {
                pRes->WriteFieldBYTE(&cHenchStruct, nLevel, "Level");
            }
            {
                CExoString sEmpty("");
                if (!(m_aHenchmen[nHenchman].m_sCombatScript == sEmpty))
                {
                    pRes->WriteFieldCExoString(&cHenchStruct, m_aHenchmen[nHenchman].m_sCombatScript, "CombatScript");
                }
            }
            float fCombatTime = m_aHenchmen[nHenchman].m_fCombatTime;
            if (fCombatTime != 0.0f)
            {
                pRes->WriteFieldFLOAT(&cHenchStruct, fCombatTime, "CombatTime");
            }
            pRes->WriteFieldDWORD(&cHenchStruct, m_aHenchmen[nHenchman].m_nCombatMode, "CombatMode");
            pRes->WriteFieldDWORD(&cHenchStruct, m_aHenchmen[nHenchman].m_nCombatModeType, "CombatModeType");
            if (m_aHenchmen[nHenchman].m_nPortraitType)
            {
                pRes->WriteFieldINT(&cHenchStruct, m_aHenchmen[nHenchman].m_nPortraitType, "HmPortType");
            }
            int nSubtype = m_aHenchmen[nHenchman].m_nSubtype;
            if (nSubtype)
            {
                pRes->WriteFieldINT(&cHenchStruct, nSubtype, "CurSubtype");
            }
            if (m_aHenchmen[nHenchman].m_bFollowPlayer)
            {
                pRes->WriteFieldINT(&cHenchStruct, m_aHenchmen[nHenchman].m_bFollowPlayer, "FollowPlayer");
            }
            if (m_aHenchmen[nHenchman].m_nAppearance != -1)
            {
                pRes->WriteFieldINT(&cHenchStruct, m_aHenchmen[nHenchman].m_nAppearance, "CurrAppearance");
            }
        }
    }
    unsigned char nSelected = m_nCurrentHenchman;
    if (nSelected)
    {
        pRes->WriteFieldBYTE(pStruct, nSelected, "Selected");
    }
}

// a henchman's value in a column of henchmen.2da, 0 where the table has none
static int GetHenchmenINT(int nHenchman, int nColumn)
{
    int nValue = 0;
    C2DA* pHenchmen = g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN);
    pHenchmen->GetINTEntry(nHenchman, nColumn, &nValue);
    return nValue;
}

// the health ratio under which the heartbeat plays, and the rumble patterns it runs through
#define HEARTBEAT_HEALTH_RATIO          0.3f
#define HEARTBEAT_RUMBLE_PATTERN_LAST   27
// the columns of henchmen.2da with the default combat mode and its type
#define HENCHMEN_COLUMN_COMBAT_MODE         2
#define HENCHMEN_COLUMN_COMBAT_MODE_TYPE    9

// PC 0x004E79D0
void CPlayerCreature::LoadHenchmanData(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResList cHenchList;
    CResStruct cHenchStruct;
    if (pRes->GetList(&cHenchList, pStruct, "HenchList"))
    {
        for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
        {
            pRes->GetListElement(&cHenchStruct, &cHenchList, nHenchman);
            m_aHenchmen[nHenchman].m_sTag = pRes->ReadFieldCExoString(&cHenchStruct, "BaseResref", bSuccess, GetHenchmanBaseResref(nHenchman));
            m_aHenchmen[nHenchman].m_pStates[0] = pRes->ReadFieldBYTE(&cHenchStruct, "State", bSuccess, 0);
            m_aHenchmen[nHenchman].m_pStates[1] = pRes->ReadFieldBYTE(&cHenchStruct, "State2", bSuccess, 0);
            m_aHenchmen[nHenchman].m_pAvailable[0] = pRes->ReadFieldINT(&cHenchStruct, "Available", bSuccess, 0);
            m_aHenchmen[nHenchman].m_pAvailable[1] = pRes->ReadFieldINT(&cHenchStruct, "Available2", bSuccess, 0);
            m_aHenchmen[nHenchman].m_nLevel = pRes->ReadFieldBYTE(&cHenchStruct, "Level", bSuccess, 0);
            m_aHenchmen[nHenchman].m_sCombatScript = pRes->ReadFieldCExoString(&cHenchStruct, "CombatScript", bSuccess, "");
            m_aHenchmen[nHenchman].m_nSubtype = (unsigned char)pRes->ReadFieldINT(&cHenchStruct, "CurSubtype", bSuccess, 0);
            if (pRes->GetFieldType(&cHenchStruct, "CombatTime", 0) == CResGFF::FIELD_DWORD)
            {
                m_aHenchmen[nHenchman].m_fCombatTime = (float)pRes->ReadFieldDWORD(&cHenchStruct, "CombatTime", bSuccess, 0);
            }
            else
            {
                m_aHenchmen[nHenchman].m_fCombatTime = pRes->ReadFieldFLOAT(&cHenchStruct, "CombatTime", bSuccess, 0.0f);
            }
            m_aHenchmen[nHenchman].m_nCombatMode = pRes->ReadFieldDWORD(&cHenchStruct, "CombatMode", bSuccess, GetHenchmenINT(nHenchman, HENCHMEN_COLUMN_COMBAT_MODE));
            if (!IsValidCombatMode(nHenchman, m_aHenchmen[nHenchman].m_nCombatMode))
            {
                m_aHenchmen[nHenchman].m_nCombatMode = GetHenchmenINT(nHenchman, HENCHMEN_COLUMN_COMBAT_MODE);
            }
            m_aHenchmen[nHenchman].m_nCombatModeType = pRes->ReadFieldDWORD(&cHenchStruct, "CombatModeType", bSuccess, GetHenchmenINT(nHenchman, HENCHMEN_COLUMN_COMBAT_MODE_TYPE));
            m_aHenchmen[nHenchman].m_nPortraitType = pRes->ReadFieldINT(&cHenchStruct, "HmPortType", bSuccess, 0);
            m_aHenchmen[nHenchman].m_bFollowPlayer = pRes->ReadFieldINT(&cHenchStruct, "FollowPlayer", bSuccess, 0);
            m_aHenchmen[nHenchman].m_nAppearance = pRes->ReadFieldINT(&cHenchStruct, "CurrAppearance", bSuccess, -1);
        }
    }
    m_nCurrentHenchman = pRes->ReadFieldBYTE(pStruct, "Selected", bSuccess, 0);
    if (m_nCurrentHenchman != HENCHMAN_NONE)
    {
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CURRENT_SELECTED_HENCHMAN, 0);
        }
        CPanelCurrentSelectedHenchman* pPanel = (CPanelCurrentSelectedHenchman*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN);
        pPanel->SetCurrentSelectedHenchman(m_nCurrentHenchman, m_aHenchmen[m_nCurrentHenchman].m_nSubtype);
    }
}

// PC 0x004E7DB0
BOOL CPlayerCreature::IsCurrentlySelectedHenchman(CCreature* pCreature)
{
    BOOL bSelected = FALSE;
    if (pCreature)
    {
        for (int nHenchman = 0; nHenchman < PLAYER_NUM_HENCHMEN; nHenchman++)
        {
            if (m_aHenchmen[nHenchman].m_oidHenchman == pCreature->m_oidSelf)
            {
                if (m_nCurrentHenchman == nHenchman)
                {
                    bSelected = TRUE;
                }
                break;
            }
        }
    }
    return bSelected;
}

// [INFERRED] The body is compiled out: the exception map of SetCurrentExperience keeps its eight nested strings
// (four conversions, four sums), the words are not known. The Android build has the member, empty, at this place.
void CPlayerCreature::LogPlayerStat(const CExoString& sStat, int nValue)
{
    if (FALSE)
    {
        g_pExoBase->GetExoDebug()->WriteToLogFile(CExoString("Player ") + sStat + " = " + CExoString(nValue) + "\n", CExoDebug::LOG_LOG);
    }
}

// PC 0x004E7E00
int CPlayerCreature::GetHenchmanIndex(CCreature* pCreature)
{
    int nResult = -1;
    CExoString sTemplate((char*)pCreature->m_cResRef.GetResRef());
    CExoString sResRef;
    CExoString sBase;
    if (pCreature)
    {
        for (int nIndex = 0; nIndex < PLAYER_NUM_HENCHMEN; nIndex++)
        {
            sResRef = GetHenchmanResref(nIndex);
            sBase = sResRef.SubString(0, sResRef.GetLength() - 1);
            if (sResRef.CompareNoCase(sTemplate) && pCreature->m_sTag == sBase)
            {
                nResult = nIndex;
                break;
            }
        }
    }
    return nResult;
}

// PC 0x004E7F50
int CPlayerCreature::GetHenchmanIndex(CExoString& sResRef)
{
    CExoString sEntry;
    int nRow = 0;
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_HENCHMEN);
    if (pTable)
    {
        int nColumn = pTable->GetColumnIndex("BaseResRef");
        int nRows = pTable->GetNumRows();
        for (nRow = 0; nRow < nRows; nRow++)
        {
            if (pTable->GetCExoStringEntry(nRow, nColumn, &sEntry) && sResRef.CompareNoCase(sEntry))
            {
                return nRow;
            }
        }
    }
    return -1;
}

// PC 0x004E8050
BOOL CPlayerCreature::GetUseCombatWalk()
{
    return m_nCombatState &&
           m_bTargetLock &&
           (GetMainCombatTarget() != CObjectId::INVALID_OID ||
            GetBackgroundCombatTarget() != CObjectId::INVALID_OID ||
            m_bCombatAITargetted) &&
           !GetStatus(STATUS_NO_COMBAT_WALK);
}

// PC 0x004E80D0
float CPlayerCreature::GetCombatForwardRunOverrideFactor()
{
    float fFactor = 1.0f;
    if (GetStatus(STATUS_TRANSFORMED) || g_fTimeInCombatDirectionForward > 0.0f || g_nLastCombatMoveDirection != 0)
    {
        return 0.0f;
    }
    if (g_fTimeInCombatDirectionForward > -COMBAT_RUN_OVERRIDE_TIME)
    {
        fFactor = -(g_fTimeInCombatDirectionForward * 4.0f);
    }
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(pPlayer->GetMainCombatTarget());
    if (pObject == NULL)
    {
        return fFactor;
    }
    CCreature* pTarget = pObject->AsCCreature();
    if (pTarget == NULL)
    {
        return fFactor;
    }
    Vector vTarget = pTarget->m_cPositional.m_vPosition;
    Vector vDifference = vTarget - m_cPositional.m_vPosition;
    float fDistance = fastmag(vDifference);
    if (fDistance < COMBAT_RUN_OVERRIDE_MIN_DISTANCE)
    {
        return 0.0f;
    }
    if (fDistance < COMBAT_RUN_OVERRIDE_MAX_DISTANCE)
    {
        float fRamp = (fDistance - COMBAT_RUN_OVERRIDE_MIN_DISTANCE) * 2.0f;
        if (fFactor > fRamp)
        {
            fFactor = fRamp;
        }
    }
    return fFactor;
}

// PC 0x004EC500
void CPlayerCreature::SetHenchmanLevel(int nHenchman, int nLevel, BOOL bFeedback)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN || m_aHenchmen[nHenchman].m_nLevel == (unsigned char)nLevel)
    {
        return;
    }
    m_aHenchmen[nHenchman].m_nLevel = nLevel;
    CCreature* pHenchman = GetHenchmanObject(nHenchman);
    if (pHenchman)
    {
        if (!pHenchman->GetCombatState())
        {
            LoadHenchmanLevelData(nHenchman, pHenchman, bFeedback);
            SetHenchmanLevelDataPending(nHenchman, FALSE);
        }
        else
        {
            SetHenchmanLevelDataPending(nHenchman, TRUE);
        }
        CFloatyText cFloaty;
        cFloaty.m_pObject = pHenchman;
        cFloaty.m_fDuration = 2.0f;
        cFloaty.m_fStartHeight = 0.0f;
        cFloaty.m_fEndHeight = 1.5f;
        cFloaty.SetText(TLK_STRREF_LEVEL_UP);
        cFloaty.m_bFade = 1;
        CFloatyManager().AddElementFireAndForget(cFloaty);
    }
}

// PC 0x004EC620
void CPlayerCreature::RestoreHenchmanStats(int nHenchman)
{
    CCreature* pHenchman = GetHenchmanObject(nHenchman);
    if (pHenchman)
    {
        unsigned long nHealth = pHenchman->GetHealthBase();
        pHenchman->SetHealth((float)nHealth, FALSE);
        unsigned long nChi = pHenchman->GetChiBase();
        pHenchman->SetChi((float)nChi, FALSE);
        pHenchman->SetFocus((float)pHenchman->GetFocusBase());
    }
}

// PC 0x004EC6B0
void CPlayerCreature::SetHenchmanLocationOnConversation(CObjectId oidSpeaker)
{
    if (m_nCurrentHenchman == HENCHMAN_NONE)
    {
        return;
    }
    CObjectId oidTrigger;
    CTrigger* pTrigger = NULL;
    unsigned char nNth = 0;
    oidTrigger = g_pAppBase->GetCampaign()->GetActiveArea()->GetNearest(m_cPositional.m_vPosition, OBJECT_TYPE_TRIGGER, HENCHMAN_TRIGGER_RANGE, nNth);
    if (oidTrigger == CObjectId::INVALID_OID)
    {
        return;
    }
    while (TRUE)
    {
        pTrigger = g_pAppBase->GetCampaign()->GetGameObject(oidTrigger)->AsCTrigger();
        if (pTrigger && pTrigger->GetIsHenchmanData() && pTrigger->InTrigger(m_cPositional.m_vPosition))
        {
            break;
        }
        oidTrigger = g_pAppBase->GetCampaign()->GetActiveArea()->GetNearest(m_cPositional.m_vPosition, OBJECT_TYPE_TRIGGER, HENCHMAN_TRIGGER_RANGE, ++nNth);
        if (oidTrigger == CObjectId::INVALID_OID)
        {
            return;
        }
    }
    Vector vLocation;
    vLocation = pTrigger->GetHenchmanTriggerLocation(oidSpeaker);
    Vector vDirection = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker)->GetCGameObject_Positional()->m_vPosition - vLocation;
    CCreature* pHenchman = GetHenchmanObject(m_nCurrentHenchman);
    if (pHenchman)
    {
        pHenchman->SetPosition(vLocation, TRUE);
        pHenchman->SetOrientation(vDirection, TRUE, FALSE, 360.0f);
    }
    RemoveBreadcrumbs();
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

// PC 0x004E8220
CCreature* CPlayerCreature::GetHenchmanObject(int nHenchman)
{
    if (nHenchman < 0 || nHenchman >= PLAYER_NUM_HENCHMEN)
    {
        return NULL;
    }
    CCreature* pHenchman = g_pAppBase->GetCampaign()->GetCreature(m_aHenchmen[nHenchman].m_oidHenchman);
    if (pHenchman && pHenchman->m_oidSelf.GetPersistant())
    {
        EXOWARNING(FALSE, "GetHenchmanObject: Trying to use a static creature with reserved henchman tag! Henchman should only be dynamic!");
        return NULL;
    }
    return pHenchman;
}

// PC 0x004F1C30
void CPlayerCreature::SetCurrentlySelectedHenchman(unsigned char nHenchman, unsigned char nSubtype, CObjectId oidWaypoint, CObjectId oidArea, BOOL bActivate)
{
    if (m_bLockCurrentHenchman)
    {
        CCreature* pHenchman = GetHenchmanObject(m_nCurrentHenchman);
        if (pHenchman)
        {
            CExoLocString sText;
            float fDuration;
            sText.SetStringRef(m_aHenchmen[m_nCurrentHenchman].m_nLockStrRef);
            sText.m_nTlkFlags = 0;
            pHenchman->DisplayFloatingText(sText, m_oidSelf.GetId(), GetGender(), "", FALSE, fDuration, TRUE, TRUE, TRUE, TRUE, FALSE);
        }
    }
    else if (nHenchman < PLAYER_NUM_HENCHMEN)
    {
        if (m_aHenchmen[nHenchman].m_pAvailable[nSubtype] && m_aHenchmen[nHenchman].m_pStates[nSubtype])
        {
            int nPrevious = m_nCurrentHenchman;
            CCreature* pPrevious = GetHenchmanObject(nPrevious);
            int nPreviousSubtype = pPrevious ? m_aHenchmen[m_nCurrentHenchman].m_nSubtype : 0;
            m_aHenchmen[nHenchman].m_nSubtype = nSubtype;
            m_nCurrentHenchman = nHenchman;
            if (nPrevious != nHenchman || nPreviousSubtype != nSubtype)
            {
                if (bActivate && pPrevious)
                {
                    DeactivateHenchman(nPrevious);
                }
                if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CURRENT_SELECTED_HENCHMAN, 0);
                }
                CPanelCurrentSelectedHenchman* pPanel = (CPanelCurrentSelectedHenchman*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN);
                pPanel->SetCurrentSelectedHenchman(m_nCurrentHenchman, nSubtype);
                CWaypoint* pTarget;
                if (oidWaypoint != CObjectId::INVALID_ID && (pTarget = g_pAppBase->GetCampaign()->GetGameObject(oidWaypoint)->AsCWaypoint()) != NULL &&
                    pTarget->IsActive())
                {
                    CWaypoint* pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(oidWaypoint)->AsCWaypoint();
                    Vector vPosition = pWaypoint->m_cPositional.m_vPosition;
                    Vector vOrientation = pWaypoint->m_cPositional.m_vOrientation;
                    ActivateHenchman(m_nCurrentHenchman, nSubtype, vPosition, vOrientation, FALSE, oidArea, TRUE, TRUE);
                }
                else
                {
                    Vector vPosition = m_cPositional.m_vPosition;
                    Vector vOrientation = m_cPositional.m_vOrientation;
                    ActivateHenchman(m_nCurrentHenchman, nSubtype, vPosition, vOrientation, FALSE, oidArea, TRUE, TRUE);
                }
            }
        }
    }
    else
    {
        CCreature* pHenchman = GetHenchmanObject(m_nCurrentHenchman);
        if (bActivate && pHenchman)
        {
            DeactivateHenchman(m_nCurrentHenchman);
        }
        if (oidWaypoint != CObjectId::INVALID_ID)
        {
            CWaypoint* pWaypoint = g_pAppBase->GetCampaign()->GetGameObject(oidWaypoint)->AsCWaypoint();
            if (pWaypoint && pHenchman)
            {
                pHenchman->GetCGameObject_AI()->ClearAllActions();
                pHenchman->SetPositionFar(pWaypoint->m_cPositional.m_vPosition, FALSE);
                pHenchman->SetOrientationFar(pWaypoint->m_cPositional.m_vOrientation);
            }
        }
        if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CURRENT_SELECTED_HENCHMAN, 0);
        }
        ((CPanelCurrentSelectedHenchman*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))->SetCurrentSelectedHenchman(nHenchman, nSubtype);
        m_nCurrentHenchman = HENCHMAN_NONE;
    }
}

// PC 0x004E8290
void CPlayerCreature::ControlPlayerAlpha()
{
    if (g_pAppBase->GetCampaign()->GetCamera() && g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1))
    {
        int nType = g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType();
        if ((nType == BEHAVIOUR_TYPE_EXPLORE_CAMERA || nType == BEHAVIOUR_TYPE_COMBAT_CAMERA) &&
            GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
        {
            float fMinimumAlpha = PLAYER_EXPLORE_ALPHA;
            float fDistance = PLAYER_EXPLORE_FADE_DISTANCE;
            if (nType == BEHAVIOUR_TYPE_COMBAT_CAMERA)
            {
                fMinimumAlpha = PLAYER_COMBAT_ALPHA;
                fDistance = PLAYER_COMBAT_FADE_DISTANCE;
            }
            Gob* pModel = GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
            Vector vToPlayer = m_cPositional.m_vPosition - g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
            vToPlayer.m_fZ = 0.0f;
            float fCameraDistance = fastmag(vToPlayer) - GetPersonalSpace();
            if (fCameraDistance <= fDistance || m_pCamTransitionManager->GetPlayerAlpha() != pModel->GetModAlpha())
            {
                BOOL bLargeTarget = FALSE;
                if (nType == BEHAVIOUR_TYPE_COMBAT_CAMERA)
                {
                    CObjectId oidTarget = m_cTargetingSystem.GetMainCombatTarget();
                    CCreature* pTarget = g_pAppBase->GetCampaign()->GetCreature(oidTarget);
                    if (pTarget && pTarget->m_pCombatAI->m_fTargetDistance < fDistance && pTarget->GetPersonalSpace() > 1.0f)
                    {
                        bLargeTarget = TRUE;
                    }
                }
                float fAlpha;
                if (fCameraDistance > fDistance ||
                    GetCombatAnimation()->GetCurrentAnimationType() == COMBAT_ANIM_TYPE_KNOCKDOWN ||
                    m_pCombatAnimation->GetCurrentAnimationType() == COMBAT_ANIM_TYPE_GET_UP ||
                    m_pCombatAnimation->GetCurrentAnimationType() == COMBAT_ANIM_TYPE_EVADE ||
                    GetStatus(STATUS_DAMAGE_REACTION_LARGE) ||
                    GetStatus(STATUS_DAMAGE_REACTION) ||
                    GetStatus(STATUS_EVASION) ||
                    bLargeTarget)
                {
                    fAlpha = pModel->GetModAlpha() + PLAYER_ALPHA_STEP;
                }
                else
                {
                    fAlpha = pModel->GetModAlpha() - PLAYER_ALPHA_STEP;
                }
                fAlpha = min(fAlpha, m_pCamTransitionManager->GetPlayerAlpha());
                fAlpha = max(fAlpha, fMinimumAlpha);
                pModel->SetModAlpha(fAlpha);
                if (GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD))
                {
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_HEAD)->SetModAlpha(fAlpha);
                }
            }
        }
    }
}

// PC 0x004EC8C0
void CPlayerCreature::OverrideAllCombatAreas()
{
    for (int nArea = 0; nArea < m_pTriggerList->m_lTriggers.GetSize(); nArea++)
    {
        CTrigger* pArea = m_pTriggerList->GetCombatArea(nArea, TRUE);
        if (pArea)
        {
            pArea->m_pCombatAreaInfo->SetCombatOverride(TRUE);
        }
    }
}

// PC 0x004EC900
int CPlayerCreature::GetNumberOfHostilesInCombatArea()
{
    int nHostiles = 0;
    for (int nArea = 0; nArea < m_pTriggerList->m_lTriggers.GetSize(); nArea++)
    {
        CTrigger* pArea = m_pTriggerList->GetCombatArea(nArea, TRUE);
        if (pArea && pArea->m_pCombatAreaInfo)
        {
            for (int nParticipant = 0; nParticipant < pArea->m_pCombatAreaInfo->m_lParticipants.GetSize(); nParticipant++)
            {
                CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(pArea->m_pCombatAreaInfo->GetParticipant(nParticipant));
                if (pCreature && IsValidCombatTarget(pCreature))
                {
                    nHostiles++;
                }
            }
        }
    }
    return nHostiles;
}

// PC 0x004EC9A0
BOOL CPlayerCreature::IsInCombatOverrideArea()
{
    BOOL bOverride = FALSE;
    for (int nArea = 0; nArea < m_pTriggerList->m_lTriggers.GetSize(); nArea++)
    {
        CTrigger* pArea = m_pTriggerList->GetCombatArea(nArea, TRUE);
        if (pArea && pArea->m_pCombatAreaInfo && pArea->m_pCombatAreaInfo->m_bCombatOverride)
        {
            bOverride = TRUE;
        }
    }
    return bOverride;
}

// PC 0x004EC9F0
float CPlayerCreature::GetMaxDyingAnimLength()
{
    float fMaxLength = -1.0f;
    for (int nArea = 0; nArea < m_pTriggerList->m_lTriggers.GetSize(); nArea++)
    {
        CTrigger* pCombatArea = m_pTriggerList->GetCombatArea(nArea, TRUE);
        if (pCombatArea && pCombatArea->m_pCombatAreaInfo)
        {
            for (int nIndex = 0; nIndex < pCombatArea->m_pCombatAreaInfo->m_lParticipants.GetSize(); nIndex++)
            {
                CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(pCombatArea->m_pCombatAreaInfo->GetParticipant(nIndex));
                if (pCreature && pCreature->GetStatus(STATUS_KNOCKED_DOWN))
                {
                    float fLength = 0.0f;
                    int nAnimation = pCreature->m_pCombatAnimation->GetCurrentAnimationIndex();
                    int nStyle = pCreature->GetCurrentStyle();
                    char* szAnimation = (char*)(g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle) ? g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.GetStyleStorage(nStyle)->GetAnimStorage()->GetMoveByIndex(nAnimation)->m_sAnim.CStr() : NULL);
                    if (pCreature->GetAnimBase() && pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY))
                    {
                        Gob* pModel = pCreature->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY);
                        float fTime;
                        float fTotal;
                        int nFlags;
                        float fSpeed;
                        if (pModel->GetCurrentAnimationState(&szAnimation, &fTime, &fTotal, &nFlags, &fSpeed))
                        {
                            if (fSpeed > 0.0f)
                            {
                                fLength = (fTotal - fTime) / fSpeed;
                            }
                            else
                            {
                                fLength = 0.0f;
                            }
                            nAnimation = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nAnimation, nStyle);
                            if (nAnimation != -1)
                            {
                                while (nAnimation != -1)
                                {
                                    szAnimation = (char*)g_pAppBase->GetCombat()->GetMoveName(nAnimation, nStyle);
                                    pModel->GetAnimationInfo(szAnimation, &fTotal, NULL);
                                    fLength += fTotal;
                                    nAnimation = g_pAppBase->GetCombat()->m_pCombatStyles->GetContinuingAnimation(nAnimation, nStyle);
                                }
                            }
                        }
                    }
                    fMaxLength = max(fMaxLength, fLength);
                }
            }
        }
    }
    return fMaxLength;
}

// PC 0x004ECC70
BOOL CPlayerCreature::ShouldPlayCombatEndTransition()
{
    BOOL bPlay = FALSE;
    if (m_pTriggerList && m_pTriggerList->GetCombatAreaCount(TRUE) > 0 && !GetNumberOfHostilesInCombatArea() && !IsInCombatOverrideArea())
    {
        bPlay = TRUE;
    }
    return bPlay;
}

// PC 0x004ECCB0
int CPlayerCreature::GetUnlockedSpecialWeapons(int* pWeapons)
{
    int nCount = 0;
    int nFound = 0;
    CInventorySlot* pSlot = GetCGameObject_Inventory()->GetFirst();
    while (pSlot && nCount < PLAYER_MAX_SPECIAL_WEAPONS)
    {
        if (pSlot->GetType() == INVENTORY_TYPE_SPECIAL_WEAPON)
        {
            unsigned short nItemId = pSlot->m_nItemId;
            int nWeapon;
            g_pRules->Get2DArrays()->GetItemsTable()->GetINTEntry(nItemId, ITEMS_COLUMN_ID, &nWeapon);
            pWeapons[nCount++] = nWeapon;
            nFound++;
        }
        pSlot = GetCGameObject_Inventory()->GetNext();
    }
    while (nCount < PLAYER_MAX_SPECIAL_WEAPONS)
    {
        pWeapons[nCount++] = -1;
    }
    if (pWeapons[0] == -1)
    {
        pWeapons[0] = SPECIAL_WEAPON_DEFAULT;
    }
    return nFound;
}

// PC 0x004ECD90
void CPlayerCreature::StartCombatCameraTransition()
{
    for (int nArea = 0; nArea < m_pTriggerList->m_lTriggers.GetSize(); nArea++)
    {
        CTrigger* pArea = m_pTriggerList->GetCombatArea(nArea, TRUE);
        if (pArea && pArea->m_pCombatAreaInfo)
        {
            for (int nParticipant = 0; nParticipant < pArea->m_pCombatAreaInfo->m_lParticipants.GetSize(); nParticipant++)
            {
                CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(pArea->m_pCombatAreaInfo->GetParticipant(nParticipant));
                if (pCreature)
                {
                    pCreature->SetStatus(STATUS_CAMERA_TRANSITION, TRUE, (unsigned int)-1, 2.0f);
                }
            }
        }
    }
}

// PC 0x004ECE30
void CPlayerCreature::EndCombatCameraTransition()
{
    for (int nArea = 0; nArea < m_pTriggerList->m_lTriggers.GetSize(); nArea++)
    {
        CTrigger* pArea = m_pTriggerList->GetCombatArea(nArea, TRUE);
        if (pArea && pArea->m_pCombatAreaInfo)
        {
            for (int nParticipant = 0; nParticipant < pArea->m_pCombatAreaInfo->m_lParticipants.GetSize(); nParticipant++)
            {
                CCreature* pCreature = g_pAppBase->GetCampaign()->GetCreature(pArea->m_pCombatAreaInfo->GetParticipant(nParticipant));
                if (pCreature)
                {
                    pCreature->SetStatus(STATUS_CAMERA_TRANSITION, FALSE, (unsigned int)-1, 2.0f);
                }
            }
        }
    }
}

// PC 0x004E8570
int CPlayerCreature::GetAlignmentIdleEffect(int nAlignment)
{
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_ALIGNMENT);
    if (pTable == NULL)
    {
        return 0;
    }
    for (int nRow = 0; nRow < ALIGNMENT_NUM_LEVELS; nRow++)
    {
        int nMinValue;
        int nMaxValue;
        int nMin = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_START, &nMinValue) ? nMinValue : 0;
        int nMax = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_END, &nMaxValue) ? nMaxValue : 0;
        if (nAlignment >= nMin && nAlignment <= nMax)
        {
            return pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_IDLEVFX, &nMinValue) ? nMinValue : 0;
        }
    }
    return 0;
}

int CPlayerCreature::GetAlignmentGuiEffect(int nAlignment)
{
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_ALIGNMENT);
    if (pTable == NULL)
    {
        return 0;
    }
    for (int nRow = 0; nRow < ALIGNMENT_NUM_LEVELS; nRow++)
    {
        int nMinValue;
        int nMaxValue;
        int nMin = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_START, &nMinValue) ? nMinValue : 0;
        int nMax = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_END, &nMaxValue) ? nMaxValue : 0;
        if (nAlignment >= nMin && nAlignment <= nMax)
        {
            return pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_GUIVFX, &nMinValue) ? nMinValue : 0;
        }
    }
    return 0;
}

// PC 0x004E8600
CResRef CPlayerCreature::GetAlignmentGuiRoom(int nAlignment)
{
    CResRef cRoom;
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_ALIGNMENT);
    if (pTable == NULL)
    {
        return cRoom;
    }
    CExoString sRoom;
    for (int nRow = 0; nRow < ALIGNMENT_NUM_LEVELS; nRow++)
    {
        int nMinValue;
        int nMaxValue;
        int nMin = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_START, &nMinValue) ? nMinValue : 0;
        int nMax = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_END, &nMaxValue) ? nMaxValue : 0;
        if (nAlignment >= nMin && nAlignment <= nMax)
        {
            pTable->GetCExoStringEntry(nRow, ALIGNMENT_COLUMN_GUIROOM, &sRoom);
            cRoom = sRoom;
            return cRoom;
        }
    }
    return cRoom;
}

// PC 0x004E8740
int CPlayerCreature::GetAlignmentAnimation(int nAlignment)
{
    C2DA* pTable = g_pRules->Get2DArrays()->Get2DA(TWODA_ALIGNMENT);
    if (pTable == NULL)
    {
        return 0;
    }
    for (int nRow = 0; nRow < ALIGNMENT_NUM_LEVELS; nRow++)
    {
        int nMinValue;
        int nMaxValue;
        int nMin = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_START, &nMinValue) ? nMinValue : 0;
        int nMax = pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_END, &nMaxValue) ? nMaxValue : 0;
        if (nAlignment >= nMin && nAlignment <= nMax)
        {
            return pTable->GetINTEntry(nRow, ALIGNMENT_COLUMN_IDLEANIM, &nMinValue) ? nMinValue : 0;
        }
    }
    return 0;
}

void CPlayerCreature::DoGUIEffect(int nAnimation)
{
    int nGuiEffect = GetAlignmentGuiEffect(GetAlignment());
    if (nGuiEffect <= 0)
    {
        return;
    }
    BOOL bActive = CCrustEffect::IsEffectActive(m_oidSelf, GetIdleEffect(), TRUE) != NULL;
    if (nGuiEffect != GetIdleEffect() && bActive)
    {
        CCrustEffect::Finish(m_oidSelf, GetIdleEffect(), FALSE);
        bActive = FALSE;
    }
    m_nIdleEffect = nGuiEffect;
    if (!bActive)
    {
        CCrustEffect::Create(nGuiEffect, m_oidSelf, EFFECT_LOD_NEVER, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
    }
}

// PC 0x004ECED0
void CPlayerCreature::PlayReadyToPauseAnimation()
{
    if (g_pAppBase->GetCampaign()->m_nHexGridSize <= 0 && !m_bIgnoreCombatEndTransition)
    {
        if (m_nCombatState)
        {
            int nAnimation = COMBAT_ANIMATION_PAUSE_SPIRIT;
            if (GetBody() >= GetMind() && GetBody() >= GetSpirit())
            {
                nAnimation = COMBAT_ANIMATION_PAUSE_BODY;
            }
            if (GetMind() >= GetBody() && GetMind() >= GetSpirit())
            {
                nAnimation = COMBAT_ANIMATION_PAUSE_MIND;
            }
            UnEquipWeapons();
            RemoveSlamVisualEffect();
            CCombatAnimationElement cElement;
            cElement.m_nAnimation = nAnimation;
            cElement.m_nStyle = GetCurrentStyle();
            cElement.m_nStyleLevel = GetCurrentStyleLevel();
            cElement.m_nType = COMBAT_ANIM_TYPE_PAUSE;
            cElement.m_fBlendTime = 1.5f;
            float fDyingLength = GetMaxDyingAnimLength();
            float fSpeed = READY_TO_PAUSE_MAX_SPEED;
            if (fDyingLength > 0.0f)
            {
                const char* szAnimation = g_pAppBase->GetCombat()->GetMoveName(nAnimation, GetCurrentStyle());
                float fLength;
                if (GetAnimBase() && GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY) &&
                    GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetAnimationInfo((char*)szAnimation, &fLength, NULL))
                {
                    fSpeed = min(READY_TO_PAUSE_MAX_SPEED, fLength / fDyingLength);
                }
            }
            cElement.m_fSpeed = fSpeed;
            m_pCombatAnimation->QueueCombatAnimation(cElement, FALSE);
            g_pExoSound->StopCombatMusic(TRUE);
            g_pExoSound->ResumeAmbient_Combat();
            CCreature* pHenchman = GetHenchmanObject(m_nCurrentHenchman);
            if (pHenchman && pHenchman->GetStatus(STATUS_HENCHMAN_SUPPORT))
            {
                PlayHenchmanSupportTransitionAnimation(FALSE, pHenchman);
            }
        }
        else if (GetCurrentAnimation() < 0)
        {
            if (GetMind() > GetBody() && GetMind() > GetSpirit())
            {
                SetAnimation(ANIMATION_READY_TO_PAUSE_MIND, 0.0f, ANIMATION_PLAY_TRANSITION, 0.0f, NULL);
                SetAnimation(ANIMATION_PAUSE, 1.0f, ANIMATION_PLAY_LOOPING, 0.0f, NULL);
            }
            else if (GetSpirit() > GetBody() && GetSpirit() > GetMind())
            {
                SetAnimation(ANIMATION_READY_TO_PAUSE_SPIRIT, 0.0f, ANIMATION_PLAY_TRANSITION, 0.0f, NULL);
                SetAnimation(ANIMATION_PAUSE, 1.0f, ANIMATION_PLAY_LOOPING, 0.0f, NULL);
            }
            else
            {
                SetAnimation(ANIMATION_READY_TO_PAUSE_BODY, 0.0f, ANIMATION_PLAY_TRANSITION, 0.0f, NULL);
                SetAnimation(ANIMATION_PAUSE, 1.0f, ANIMATION_PLAY_LOOPING, 0.0f, NULL);
            }
        }
    }
}

// PC 0x004E87D0
void CPlayerCreature::DoIdleEffect(int nAnimation)
{
    if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0 || m_nCombatState)
    {
        CCrustEffect::Finish(m_oidSelf, GetIdleEffect(), FALSE);
        return;
    }
    int nIdleEffect = GetAlignmentIdleEffect(GetAlignment());
    static float fTimeout = IDLE_EFFECT_DELAY;
    if (nIdleEffect <= 0)
    {
        return;
    }
    BOOL bActive = CCrustEffect::IsEffectActive(m_oidSelf, GetIdleEffect(), TRUE) != NULL;
    if (nIdleEffect != GetIdleEffect() && bActive)
    {
        CCrustEffect::Finish(m_oidSelf, GetIdleEffect(), FALSE);
        bActive = FALSE;
    }
    m_nIdleEffect = nIdleEffect;
    if (nAnimation == ANIMATION_PAUSE && !bActive)
    {
        float fFrameTime = g_pAppBase->GetFrameTime();
        fTimeout -= fFrameTime;
        if (fTimeout <= 0.0f)
        {
            fTimeout = 0.0f;
            CCrustEffect::Create(nIdleEffect, m_oidSelf, EFFECT_LOD_ALWAYS, CRUST_DURATION_PERMANENT, TRUE, FALSE, TRUE);
            int nIdleAnimation = GetAlignmentAnimation(GetAlignment());
            if (nIdleAnimation >= 0)
            {
                m_nIdleAnimation = nIdleAnimation;
                SetAnimation(nIdleAnimation, 1.0f, 0, 0.0f, NULL);
            }
        }
    }
    else if (nAnimation != m_nIdleAnimation)
    {
        fTimeout = IDLE_EFFECT_DELAY;
        if (bActive)
        {
            CCrustEffect::Finish(m_oidSelf, nIdleEffect, FALSE);
        }
        m_nIdleAnimation = ANIMATION_PAUSE;
    }
}

// PC 0x004E8980
void CPlayerCreature::SetTargetLock(BOOL bLock)
{
    if (GetStatus(STATUS_TRANSFORMED))
    {
        return;
    }
    m_bTargetLock = bLock;
    if (!bLock && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_FREE_TARGET_MODE))
    {
        if (g_pAppBase->GetCampaign()->m_nChapter <= 1)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_FREE_TARGET_MODE, 0);
        }
        if (g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject)
        {
            g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject->SetVisible(FALSE);
        }
    }
    else if (m_bTargetLock && g_pAppBase->GetGuiManager()->GetPanel(PANEL_FREE_TARGET_MODE))
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_FREE_TARGET_MODE);
        if (g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject)
        {
            g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject->SetVisible(TRUE);
        }
    }
}

char* PlayerLocation(char* sArguments)
{
    static char sResult[256];
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    sprintf(sResult, "P: %f %f %f  O: %f %f %f ", pPlayer->m_cPositional.m_vPosition.m_fX, pPlayer->m_cPositional.m_vPosition.m_fY, pPlayer->m_cPositional.m_vPosition.m_fZ, pPlayer->m_cPositional.m_vOrientation.m_fX, pPlayer->m_cPositional.m_vOrientation.m_fY, pPlayer->m_cPositional.m_vOrientation.m_fZ);
    return sResult;
}

// PC 0x004ED1E0
CCamTransitionManager::CCamTransitionManager(CPlayerCreature* pPlayer)
{
    if (pPlayer)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_CUTSCENE_CAMERA);
        NewCameraPointer(BEHAVIOUR_TYPE_EXPLORE_CAMERA);
        NewCameraPointer(BEHAVIOUR_TYPE_COMBAT_CAMERA);
        NewCameraPointer(BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA);
        NewCameraPointer(BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA);
        NewCameraPointer(BEHAVIOUR_TYPE_FIXED_CAMERA);
        NewCameraPointer(BEHAVIOUR_TYPE_ORBIT_CAMERA);
        if (pPlayer->m_pAppearance->GetCameraFollowPart())
        {
            m_fPlayerAlpha = pPlayer->m_pAppearance->GetCameraFollowPart()->GetModAlpha();
        }
        m_pTransitionInput = NULL;
        m_bInstant = false;
        m_bSetPosition = false;
        m_bRestorePosition = 1;
        m_nCameraType = 0;
        m_bInvulnerable = FALSE;
        m_bLockCamera = FALSE;
        m_bKeepInput = 0;
    }
}

// The distances of the explore camera from the player
#define EXPLORE_CAMERA_DISTANCE         4.0f
#define EXPLORE_CAMERA_HEIGHT           2.0f

// Deletes a camera of the transition manager, which has to be its owner
#define DELETE_CAMERA(p) if (p) { EXOASSERT(p->m_pTransitionManager == this); if (p) { delete p; p = NULL; } }

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004E8A50
CCamTransitionManager::~CCamTransitionManager()
{
    if (g_pAppBase && g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetCamera())
    {
        CAurBehavior* pBehavior = g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1);
        if (pBehavior == m_pCombatCamera ||
            pBehavior == m_pExploreCamera ||
            pBehavior == m_pTrackFollowerCamera ||
            pBehavior == m_pOrbitCamera ||
            pBehavior == m_pDialogCamera ||
            pBehavior == m_pFirstPersonCamera ||
            pBehavior == m_pFixedCamera)
        {
            g_pAppBase->GetCampaign()->GetCamera()->SetBehavior(NULL, TRUE);
        }
    }

    DELETE_CAMERA(m_pCombatCamera);
    DELETE_CAMERA(m_pExploreCamera);
    DELETE_CAMERA(m_pTrackFollowerCamera);
    DELETE_CAMERA(m_pOrbitCamera);
    DELETE_CAMERA(m_pDialogCamera);
    DELETE_CAMERA(m_pFixedCamera);
    DELETE_CAMERA(m_pFirstPersonCamera);
    if (m_pTransitionInput)
    {
        delete m_pTransitionInput;
        m_pTransitionInput = NULL;
    }
}

// PC 0x004EFAC0
void CPlayerCreature::CheckLevelUp()
{
    if (GetPolymorphed() || g_pRules->GetXpNeededForLevel(m_nLevel + 1) > m_nExperience)
    {
        return;
    }
    while (AdvanceLevelIfPossible())
    {
    }
    m_bLevelUpFeedback = TRUE;
    m_bLevelUpPending = TRUE;
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
    {
        ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))->AddStatus(PLAYER_STATUS_LEVEL_UP, 0.0f, 0, NULL, -1);
    }
    CExoString sSound;
    if (g_pRules->Get2DArrays()->Get2DA(TWODA_GUISOUNDS)->GetCExoStringEntry(GUISOUND_LEVEL_UP, REWARD_COLUMN_REWARDSOUND, &sSound))
    {
        g_pExoSound->Play2DOneShotCue(sSound, (unsigned long)-1);
    }
    if (!m_nCombatState && !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY) &&
        !g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY) && m_bLevelUpFeedback)
    {
        CFloatyText cFloaty;
        cFloaty.m_pObject = g_pAppBase->GetCampaign()->GetPlayerCreature();
        cFloaty.m_fDuration = 2.0f;
        cFloaty.m_fStartHeight = 0.0f;
        cFloaty.m_fEndHeight = 1.5f;
        cFloaty.SetText(TLK_STRREF_LEVEL_UP);
        cFloaty.m_bFade = 1;
        CFloatyManager().AddElementFireAndForget(cFloaty);
        m_bLevelUpFeedback = FALSE;
        CPanelInGameLoop::SetCurrentTab(0);
    }
}

// PC 0x004EFCC0
void CCamTransitionManager::InitiateTransition(int nType, CCameraParameters* pParameters)
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (m_bLockCamera)
    {
        return;
    }
    nType = CheckCombatCamera(nType, pPlayer);
    if (nType < 0)
    {
        return;
    }
    BOOL bTransition = TRUE;
    BOOL bInterrupted = FALSE;
    m_nPreviousCameraType = m_nCameraType;
    m_nCameraType = nType;
    m_pParameters = pParameters;
    CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
    Vector vTarget = pPlayer->m_cPositional.m_vPosition;
    Vector vPosition = pCamera->GetPosition();
    if (m_pParameters == NULL)
    {
        CRoom* pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(vTarget, NULL, NULL);
        if (pRoom)
        {
            m_pParameters = pRoom->m_pCameraParameters;
        }
        else
        {
            pRoom = g_pAppBase->GetCampaign()->GetActiveArea()->GetRoom(vPosition, NULL, NULL);
            if (pRoom == NULL)
            {
                return;
            }
            m_pParameters = pRoom->m_pCameraParameters;
        }
    }
    if (m_pOrbitCamera->m_bActive)
    {
        m_pOrbitCamera->Deactivate();
        CleanTransitionInput();
        bInterrupted = TRUE;
    }
    if (m_nPreviousCameraType == BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA && m_pFirstPersonCamera->m_bActive)
    {
        m_bInstant = true;
        m_pFirstPersonCamera->Deactivate();
        pPlayer->m_bRestoreCameraPending = FALSE;
    }
    if (m_nPreviousCameraType == BEHAVIOUR_TYPE_COMBAT_CAMERA && m_nCameraType != BEHAVIOUR_TYPE_COMBAT_CAMERA)
    {
        m_pCombatCamera->ResetAlpha();
    }
    if (m_bInvulnerable)
    {
        CleanTransitionInput();
        m_bInvulnerable = FALSE;
    }
    CAurBehavior* pBehavior = NULL;
    switch (m_nCameraType)
    {
    case BEHAVIOUR_TYPE_FIXED_CAMERA:
        g_pAppBase->GetCombat()->m_pCombatInput->m_bFlyCamInput = 0;
        pBehavior = m_pFixedCamera;
        bTransition = FALSE;
        break;
    case BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA:
        {
            m_pTransitionInput = new CInputTypeManager(INPUT_TYPE_NONE);

            float fFrameTime = g_pAppBase->GetFrameTime();
            vPosition = m_pFirstPersonCamera->GetPosition(fFrameTime);
            m_pOrbitCamera->SetTransitionToHeadCam(TRUE);
        }
        break;
    case BEHAVIOUR_TYPE_DIALOG_CAMERA:
    case BEHAVIOUR_TYPE_CUTSCENE_CAMERA:
        {
            if (m_nPreviousCameraType == BEHAVIOUR_TYPE_EXPLORE_CAMERA)
            {
                if (bInterrupted)
                {
                    m_vPreviousCameraPosition = m_pOrbitCamera->GetPosition();
                }
                else
                {
                    m_vPreviousCameraPosition = g_pAppBase->GetCampaign()->GetCamera()->GetPosition();
                }
                m_vPreviousPlayerPosition = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cPositional.GetPosition();
            }
            CObjectId oidOwner = CObjectId::INVALID_OID;
            CGameObject* pOwner = g_pAppBase->GetCampaign()->m_pConversationObject;
            if (pOwner)
            {
                CGameObject* pObject = pOwner;
                oidOwner = pObject->m_oidSelf;
            }
            m_pDialogCamera->Reset(pCamera->AsCAurObject(), oidOwner);
            pBehavior = m_pDialogCamera;
            bTransition = FALSE;
        }
        break;
    case BEHAVIOUR_TYPE_COMBAT_CAMERA:
        if (m_pParameters)
        {
            pPlayer->m_bRestoreCameraPending = FALSE;
            if (!m_bKeepInput && m_nPreviousCameraType != BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA)
            {
                m_pTransitionInput = new CInputTypeManager(INPUT_TYPE_NONE);
            }
            m_bKeepInput = 0;
            pPlayer->StartCombatCameraTransition();
            m_pCombatCamera->Activate(FALSE);
            m_pCombatCamera->m_fMaxHeight = m_pParameters->m_fMaxHeight;
            m_pCombatCamera->GetCameraPosition(vPosition, vTarget);
        }
        break;
    case BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA:
        if (m_pParameters)
        {
            CAurObject* pFollowPart = pPlayer->GetAppearance()->GetCameraFollowPart();
            vPosition = m_pTrackFollowerCamera->Activate(m_pParameters, pCamera->AsCAurObject(), pFollowPart);
            if (m_pParameters->m_fViewAngle > 0.0f)
            {
                pCamera->SetViewAngle(m_pParameters->m_fViewAngle);
            }
        }
        break;
    default:
        if (m_pParameters)
        {
            if (m_nPreviousCameraType == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && !pPlayer->m_nCombatState && m_bRestorePosition == 1)
            {
                SetPreviousPosition();
                bTransition = FALSE;
            }
            else if (m_nPreviousCameraType == BEHAVIOUR_TYPE_COMBAT_CAMERA && pPlayer->ShouldPlayCombatEndTransition())
            {
                StartCombatEndTransition(pPlayer);
            }
            else if (!pPlayer->m_bTargetLock)
            {
                m_bKeepInput = 1;
            }
            m_pExploreCamera->Activate(m_pParameters, pCamera->AsCAurObject(), pPlayer->GetAppearance()->GetCameraFollowPart(), TRUE);
            if (m_pParameters->m_fViewAngle > 0.0f)
            {
                pCamera->SetViewAngle(m_pParameters->m_fViewAngle);
            }
            vPosition = m_pExploreCamera->GetCameraPosition(pCamera->GetPosition(), m_bInstant);
        }
        break;
    }
    if (bTransition && !m_pOrbitCamera->m_bActive)
    {
        if (m_bSetPosition)
        {
            pCamera->SetPosition(vPosition);
        }
        pCamera->SetBehavior(m_pOrbitCamera, false);
        if (m_nCameraType != BEHAVIOUR_TYPE_COMBAT_CAMERA)
        {
            m_pOrbitCamera->Activate(vPosition, m_pParameters, vTarget, pCamera->AsCAurObject(), pPlayer->GetAppearance()->GetCameraFollowPart());
        }
        else
        {
            m_pOrbitCamera->Activate(vPosition, m_pParameters, vTarget, pCamera->AsCAurObject(), NULL);
        }
        if (pPlayer->GetPlayerControl())
        {
            ((CPlayerControlCamRelative*)pPlayer->GetPlayerControl())->m_bCameraTransition = TRUE;
        }
    }
    else if (pBehavior)
    {
        pCamera->SetBehavior(pBehavior, false);
    }
    if (pPlayer->GetAppearance()->GetCameraFollowPart()->GetModAlpha() != m_fPlayerAlpha)
    {
        pPlayer->GetAppearance()->GetCameraFollowPart()->SetModAlpha(m_fPlayerAlpha);
    }
    m_bInstant = false;
    m_bSetPosition = false;
    m_bRestorePosition = 1;
}

// PC 0x004ED2B0
void CCamTransitionManager::EndTransition()
{
    CAurBehavior* pCamera;
    CPlayerCreature* pPlayer;
    CAurCamera* pSceneCamera = g_pAppBase->GetCampaign()->GetCamera();
    switch (m_nCameraType)
    {
    case BEHAVIOUR_TYPE_COMBAT_CAMERA:
        pCamera = m_pCombatCamera;
        pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer)
        {
            pPlayer->EndCombatCameraTransition();
        }
        break;
    case BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA:
    {
        pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        float fYaw = Yaw(pPlayer->GetOrientation());
        float fPitch = Pitch(pPlayer->GetOrientation());
        m_pFirstPersonCamera->Activate(fYaw, fPitch);
        pCamera = m_pFirstPersonCamera;
        break;
    }
    case BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA:
        pCamera = m_pTrackFollowerCamera;
        m_pTrackFollowerCamera->Activate(m_pParameters, NULL, NULL);
        break;
    case BEHAVIOUR_TYPE_DIALOG_CAMERA:
    case BEHAVIOUR_TYPE_CUTSCENE_CAMERA:
    case BEHAVIOUR_TYPE_FIXED_CAMERA:
        pCamera = NULL;
        break;
    default:
        pCamera = m_pExploreCamera;
        break;
    }
    if (pCamera)
    {
        pSceneCamera->SetBehavior(pCamera, false);
    }
    if (m_pTransitionInput && !m_bInvulnerable)
    {
        delete m_pTransitionInput;
        m_pTransitionInput = NULL;
    }
}

// PC 0x004ED3C0
void CCamTransitionManager::StartCombatEndTransition(CPlayerCreature* pPlayer)
{
    m_bInvulnerable = TRUE;
    m_nCombatEndUpdates = 0;
    pPlayer->CleanTemporaryStyle(FALSE);
    pPlayer->DeactivateProjectiles();
    if (pPlayer->m_bIgnoreCombatEndTransition)
    {
        g_pAppBase->GetCombat()->DeactivatePlayerCombatAreas(TRUE);
    }
    else
    {
        g_pAppBase->GetCombat()->m_pCombatInput->Reset();
        m_pTransitionInput = new CInputTypeManager(INPUT_TYPE_NONE);
    }
}

// PC 0x004E8C50
void CCamTransitionManager::CleanTransitionInput()
{
    if (m_pTransitionInput)
    {
        delete m_pTransitionInput;
        m_pTransitionInput = NULL;
    }
}

// PC 0x004E8C80
void CCamTransitionManager::CleanCameraPointer(int nType)
{
    switch (nType)
    {
    case BEHAVIOUR_TYPE_FIXED_CAMERA:
        m_pFixedCamera = NULL;
        break;
    case BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA:
        m_pFirstPersonCamera = NULL;
        break;
    case BEHAVIOUR_TYPE_DIALOG_CAMERA:
    case BEHAVIOUR_TYPE_CUTSCENE_CAMERA:
        m_pDialogCamera = NULL;
        break;
    case BEHAVIOUR_TYPE_COMBAT_CAMERA:
        m_pCombatCamera = NULL;
        break;
    case BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA:
        m_pTrackFollowerCamera = NULL;
        break;
    case BEHAVIOUR_TYPE_EXPLORE_CAMERA:
        m_pExploreCamera = NULL;
        break;
    case BEHAVIOUR_TYPE_ORBIT_CAMERA:
        m_pOrbitCamera = NULL;
        break;
    }
}

float CCamTransitionManager::GetPreviousCameraYaw()
{
    float fYaw = 0.0f;
    switch (m_nPreviousCameraType)
    {
    case BEHAVIOUR_TYPE_DIALOG_CAMERA:
    case BEHAVIOUR_TYPE_COMBAT_CAMERA:
    case BEHAVIOUR_TYPE_CUTSCENE_CAMERA:
    case BEHAVIOUR_TYPE_FIXED_CAMERA:
        fYaw = Yaw(g_pAppBase->GetCampaign()->GetCamera()->GetOrientation());
        break;
    case BEHAVIOUR_TYPE_EXPLORE_CAMERA:
        fYaw = m_pExploreCamera->m_fYaw;
        break;
    case BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA:
        fYaw = m_pTrackFollowerCamera->m_fYaw;
        break;
    case BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA:
        fYaw = m_pFirstPersonCamera->m_fYaw;
        break;
    }
    return fYaw;
}

float CCamTransitionManager::GetPreviousCameraPitch()
{
    float fPitch = 0.0f;
    switch (m_nPreviousCameraType)
    {
    case BEHAVIOUR_TYPE_DIALOG_CAMERA:
    case BEHAVIOUR_TYPE_COMBAT_CAMERA:
    case BEHAVIOUR_TYPE_CUTSCENE_CAMERA:
    case BEHAVIOUR_TYPE_FIXED_CAMERA:
        fPitch = Pitch(g_pAppBase->GetCampaign()->GetCamera()->GetOrientation());
        break;
    case BEHAVIOUR_TYPE_EXPLORE_CAMERA:
        fPitch = m_pExploreCamera->m_fPitch;
        break;
    case BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA:
        fPitch = m_pTrackFollowerCamera->m_fPitch;
        break;
    case BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA:
        fPitch = m_pFirstPersonCamera->m_fPitch;
        break;
    }
    return fPitch;
}

// PC 0x004ED480
int CCamTransitionManager::CheckCombatCamera(int nType, CPlayerCreature* pPlayer)
{
    int nNewType = nType;
    if (pPlayer && pPlayer->m_nCombatState && nType == BEHAVIOUR_TYPE_EXPLORE_CAMERA && pPlayer->m_bTargetLock)
    {
        if (m_nCameraType == BEHAVIOUR_TYPE_CUTSCENE_CAMERA && pPlayer->GetMainCombatTarget() == CObjectId::INVALID_OID && !pPlayer->GetNumberOfHostilesInCombatArea())
        {
            return nNewType;
        }
        if (pPlayer->GetMainCombatTarget() != CObjectId::INVALID_OID || (m_nCameraType != BEHAVIOUR_TYPE_COMBAT_CAMERA && m_nCameraType != BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA && m_nCameraType != BEHAVIOUR_TYPE_FIXED_CAMERA))
        {
            nNewType = m_nCameraType <= 0 ? BEHAVIOUR_TYPE_COMBAT_CAMERA : -1;
        }
    }
    return nNewType;
}

// PC 0x004E8D00
void CCamTransitionManager::NewCameraPointer(int nType)
{
    CAurCamera* pCamera = g_pAppBase->GetCampaign()->GetCamera();
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    switch (nType)
    {
    case BEHAVIOUR_TYPE_FIXED_CAMERA:
        m_pFixedCamera = new CFlyCamera(pCamera->AsCAurObject(), pPlayer->m_pAppearance->GetCameraFollowPart());
        m_pFixedCamera->m_pTransitionManager = this;
        break;
    case BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA:
        m_pFirstPersonCamera = new CCameraFirstPerson(pCamera->AsCAurObject(), pPlayer->m_pAppearance->GetCameraFollowPart());
        m_pFirstPersonCamera->m_pTransitionManager = this;
        break;
    case BEHAVIOUR_TYPE_DIALOG_CAMERA:
    case BEHAVIOUR_TYPE_CUTSCENE_CAMERA:
        {
            CObjectId oidOwner = CObjectId::INVALID_OID;
            CGameObject* pOwner = g_pAppBase->GetCampaign()->m_pConversationObject;
            if (pOwner != NULL)
            {
                CGameObject* pObject = g_pAppBase->GetCampaign()->m_pConversationObject;
                oidOwner = pObject->m_oidSelf;
            }
            m_pDialogCamera = new CCutsceneCamera(pCamera->AsCAurObject(), oidOwner);
            m_pDialogCamera->m_pTransitionManager = this;
        }
        break;
    case BEHAVIOUR_TYPE_COMBAT_CAMERA:
        m_pCombatCamera = new CCameraCombat(pCamera->AsCAurObject(), pPlayer->m_oidSelf, 0);
        m_pCombatCamera->m_pTransitionManager = this;
        break;
    case BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA:
        m_pTrackFollowerCamera = new CCameraTrackFollower(pCamera->AsCAurObject(), pPlayer->m_pAppearance->GetCameraFollowPart(), NULL);
        m_pTrackFollowerCamera->m_pTransitionManager = this;
        break;
    case BEHAVIOUR_TYPE_EXPLORE_CAMERA:
        m_pExploreCamera = new CCameraKingdom(pCamera->AsCAurObject(), pPlayer->m_pAppearance->GetCameraFollowPart(), EXPLORE_CAMERA_DISTANCE, EXPLORE_CAMERA_HEIGHT);
        m_pExploreCamera->m_pTransitionManager = this;
        break;
    case BEHAVIOUR_TYPE_ORBIT_CAMERA:
        m_pOrbitCamera = new CCameraTransition(pCamera->AsCAurObject(), pPlayer->m_pAppearance->GetCameraFollowPart());
        m_pOrbitCamera->m_pTransitionManager = this;
        break;
    }
}

// PC 0x004E8FB0
void CCamTransitionManager::UpdateCameraPointers()
{
    if (m_pFixedCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_FIXED_CAMERA);
    }
    if (m_pDialogCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_CUTSCENE_CAMERA);
    }
    if (m_pCombatCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_COMBAT_CAMERA);
    }
    if (m_pTrackFollowerCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_TRACK_FOLLOWER_CAMERA);
    }
    if (m_pExploreCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_EXPLORE_CAMERA);
    }
    if (m_pFirstPersonCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_FIRST_PERSON_CAMERA);
    }
    if (m_pOrbitCamera == NULL)
    {
        NewCameraPointer(BEHAVIOUR_TYPE_ORBIT_CAMERA);
    }
}

// PC 0x004E9040
void CCamTransitionManager::SetPreviousPosition()
{
    if (!equal(m_vPreviousCameraPosition, Vector(0.0f, 0.0f, 0.0f)))
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        Vector vMoved = pPlayer->m_cPositional.m_vPosition - m_vPreviousPlayerPosition;
        g_pAppBase->GetCampaign()->GetCamera()->SetPosition(m_vPreviousCameraPosition + vMoved);
    }
    m_vPreviousCameraPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vPreviousPlayerPosition = Vector(0.0f, 0.0f, 0.0f);
}

// PC 0x004F4ED0
void CCamTransitionManager::ReAttachPlayer()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer && pPlayer->m_pAppearance && pPlayer->m_pAppearance->GetCameraFollowPart())
    {
        m_pCombatCamera->SetTargets(pPlayer->m_oidSelf, CObjectId::INVALID_OID, TRUE);
        m_pExploreCamera->SetTarget(pPlayer->m_pAppearance->GetCameraFollowPart());
        m_pTrackFollowerCamera->SetTarget(pPlayer->m_pAppearance->GetCameraFollowPart());
        m_pFirstPersonCamera->SetTarget(pPlayer->m_pAppearance->GetCameraFollowPart());
        m_pFixedCamera->SetTarget(pPlayer->m_pAppearance->GetCameraFollowPart());
        m_pOrbitCamera->SetTarget(pPlayer->m_pAppearance->GetCameraFollowPart());
    }
}

// PC 0x004E9150
void CCamTransitionManager::CheckPlayerIdle()
{
    if (g_pAppBase->m_nInputClass == INPUT_CLASS_NONE)
    {
        unsigned __int64 nIdleStart = g_pAppBase->m_nFadeEndTime;
        float fTimeout = (float)(g_pExoBase->GetExoTimers()->GetHighResolutionTimer() - nIdleStart) / 1000000.0f;
        if (fTimeout > PLAYER_IDLE_TIME)
        {
            if (m_nCameraType == BEHAVIOUR_TYPE_EXPLORE_CAMERA && !m_pExploreCamera->m_bPlayerIdle)
            {
                m_pExploreCamera->m_bPlayerIdle = TRUE;
            }
        }
        else if (m_pExploreCamera->m_bPlayerIdle)
        {
            m_pExploreCamera->m_bPlayerIdle = FALSE;
        }
    }
}

// PC 0x004E9200
void CFeedbackAccumulator::ProcessFeedback(CCreature* pCreature)
{
    if (m_nAmount > 0 && pCreature->m_nCombatState)
    {
        STR_RES strRes;
        CExoString sAmount(m_nAmount);
        g_pExoBase->GetTlkTable()->SetCustomToken(0, sAmount);
        g_pExoBase->GetTlkTable()->Fetch(TLK_STRREF_EXPERIENCE_GAINED, strRes, 0, TRUE, TRUE);
        CFloatyManager().CreateFloatyTextFireAndForget(pCreature, FLOATY_TYPE_EXPERIENCE, strRes.m_sString);
        m_nAmount = 0;
    }
}

// PC 0x004E92F0
BOOL CPlayerCreature::ShouldPreventJitter() const
{
    return m_bPreventJitter;
}

// PC 0x004E9300
Vector CPlayerCreature::GetJitterPreviousMovement() const
{
    return m_vJitterPreviousMovement;
}

// PC 0x004E9330
Vector CPlayerCreature::GetJitterPreviousDesiredMovement() const
{
    return m_vJitterPreviousDesiredMovement;
}

// PC 0x004E9360
int CPlayerCreature::GetJitterFrameCount() const
{
    return m_nJitterFrameCount;
}

// PC 0x004E9370
void CPlayerCreature::ClearJittering()
{
    m_bPreventJitter = FALSE;
}

// PC 0x004E9380
void CPlayerCreature::SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount)
{
    if (nFrameCount < PLAYER_MAX_JITTER_FRAMES)
    {
        m_nJitterFrameCount = nFrameCount;
        m_bPreventJitter = TRUE;
        m_vJitterPreviousMovement = vMovement;
        m_vJitterPreviousDesiredMovement = vDesiredMovement;
    }
    else
    {
        m_bPreventJitter = FALSE;
    }
}

// PC 0x004ED540
void CPlayerCreature::SetStuckThisFrame(BOOL bStuck)
{
    if (bStuck)
    {
        float fRadius = 0.0f;
        if (!m_bStuckWarped)
        {
            if (m_nStuckFrames >= 30)
            {
                if (m_nStuckFrames < 60)
                {
                    fRadius = GetPersonalSpace();
                }
                else if (m_nStuckFrames < 120)
                {
                    fRadius = GetPersonalSpace() * 2.0f;
                }
                else if (m_nStuckFrames < 240)
                {
                    fRadius = GetPersonalSpace() * 5.0f;
                }
                else
                {
                    m_bStuckWarped = TRUE;
                    fRadius = 1000.0f;
                }
            }
        }
        else if (m_nStuckFrames % 60 != 0)
        {
            fRadius = 1000.0f;
        }
        if (fRadius > 0.0f)
        {
            fRadius = fRadius > 1.0f ? fRadius : 1.0f;
            CWalkHitInfo cHitInfo;
            cHitInfo.m_nCheckType = CWalkHitInfo::CHECK_DRIVABLE;
            Vector vSafe(0.0f, 0.0f, 0.0f);
            if (GetArea()->ComputeSafeLocation(m_cPositional.m_vPosition, fRadius, &m_cPathInfo, FALSE, &vSafe, &cHitInfo, TRUE, TRUE, TRUE))
            {
                SetPosition(vSafe, TRUE);
                bStuck = FALSE;
            }
        }
    }
    if (bStuck)
    {
        m_nStuckFrames++;
    }
    else
    {
        m_nStuckFrames = 0;
        m_bStuckWarped = FALSE;
    }
}

// PC 0x004E93E0
void CPlayerCreature::EnableCamAutoOrbit(int nOrbitTarget)
{
    if (g_pAppBase->GetCampaign()->GetCamera())
    {
        CCameraKingdom* pCamera = (CCameraKingdom*)g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1);
        if (pCamera)
        {
            pCamera->m_nOrbitTarget = nOrbitTarget;
        }
    }
}

// PC 0x004ED6D0
void CPlayerCreature::PlaySoundSetOnHenchman(int nEntry)
{
    CCreature* pHenchman = GetCurrentHenchmanObject();
    if (pHenchman && !pHenchman->GetIsStunnedOrKnockedDown() && pHenchman->IsActive())
    {
        pHenchman->GetCGameObject_SoundSource()->PlaySoundSet(nEntry);
    }
}

// PC 0x004E9410
void CPlayerCreature::UpdateHeartbeatFeedback()
{
    if (g_pAppBase->GetCampaign()->m_nHexGridSize > 0 || !m_nCombatState)
    {
        return;
    }
    CGuiFade* pFade = g_pAppBase->GetGuiManager()->GetFade();
    if (pFade && !pFade->m_bFadeIn)
    {
        return;
    }
    float fRatio = (float)GetHealth() / GetHealthBase();
    if (fRatio < HEARTBEAT_HEALTH_RATIO)
    {
        if (!m_cHeartbeatCue.m_bPlaying)
        {
            g_pExoSound->Play2DCue(&m_cHeartbeatCue, "gui_heartbeat", 0xFFFFFFFF, FALSE, FALSE);
        }
        g_pExoSound->SetParameter(&m_cHeartbeatCue, "health", fRatio, 0);
        if (m_nHeartbeatRumble >= 0)
        {
            g_pAppBase->GetControllerRumble()->StopRumblePattern(m_nHeartbeatRumble);
        }
        m_nHeartbeatRumble = HEARTBEAT_RUMBLE_PATTERN_LAST - (int)(fRatio * -10.0f);
        g_pAppBase->GetControllerRumble()->PlayRumblePattern(m_nHeartbeatRumble, FALSE, TRUE);
    }
    else
    {
        m_cHeartbeatCue.Stop(TRUE);
        if (m_nHeartbeatRumble >= 0)
        {
            g_pAppBase->GetControllerRumble()->StopRumblePattern(m_nHeartbeatRumble);
            m_nHeartbeatRumble = -1;
        }
    }
}

// PC 0x004E9610
void CPlayerCreature::StopHeartbeatFeedback()
{
    m_cHeartbeatCue.Stop(TRUE);
    if (m_nHeartbeatRumble >= 0)
    {
        g_pAppBase->GetControllerRumble()->StopRumblePattern(m_nHeartbeatRumble);
        m_nHeartbeatRumble = -1;
    }
}

// PC 0x004E9650
void CPlayerCreature::SetHealthBase(unsigned long nHealth)
{
    m_nHealthBase = nHealth;
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))
    {
        ((CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))->m_bStatsChanged = TRUE;
    }
}

// PC 0x004E96A0
void CPlayerCreature::SetChiBase(unsigned long nChi)
{
    m_nChiBase = nChi;
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))
    {
        ((CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))->m_bStatsChanged = TRUE;
    }
}

// PC 0x004E96F0
void CPlayerCreature::LockCurrentHenchman(BOOL bLock)
{
    m_bLockCurrentHenchman = bLock;
}

// PC 0x004ED730
void CPlayerCreature::StyleSwitchProgression(int nStep, unsigned long nStyle, BOOL bForce)
{
    CCreature::StyleSwitchProgression(nStep, nStyle, bForce);
    if (m_bTemporaryStyle)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_IMPROV_WEAPON, 0);
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IMPROV_WEAPON))
        {

            g_pAppBase->GetGuiManager()->GetImprovWeapon()->InitWeapon(m_lStyles[nStep]->m_sIcon.CStr(), m_lStyles[nStep]->m_nNameStrRef, m_nTemporaryStyleDuration);
        }

    }

}
