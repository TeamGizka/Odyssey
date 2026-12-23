#include "twodimarrays.h"
#include "twodimarray.h"
// PC 0x0060EB50 GOG 0x0060EB30 Xbox 0x000A9370
CTwoDimArrays::CTwoDimArrays()
{
    m_ppIPRPCostTables = NULL;
    m_nNumIPRPCostTables = 0;
    m_ppIPRPParamTables = NULL;
    m_nIPRPParamTableCount = 0;
    m_pAppearance = NULL;
    m_pGender = NULL;
    m_pSurfaceMaterial = NULL;
    m_pVisualEffect = NULL;
    m_pVisualEffectsPersistent = NULL;
    m_pCreatureSpeed = NULL;
    m_pDoorTypes = NULL;
    m_pGenericDoors = NULL;
    m_pPlaceables = NULL;
    m_pAreaTransition = NULL;
    m_pIPRPMelee = NULL;
    m_pItemPropDef = NULL;
    m_pPortrait = NULL;
    m_pIPRPDamage = NULL;
    m_pTraps = NULL;
    m_pLightColor = NULL;
    m_pCursor = NULL;
    m_pAmbientMusic = NULL;
    m_pAmbientSound = NULL;
    m_pFootstepSounds = NULL;
    m_pAppearanceSounds = NULL;
    m_pWeaponSounds = NULL;
    m_pAmmunitionTypes = NULL;
#ifndef _XBOX
    m_pKeymap = NULL;
    m_pBindableKey = NULL;
#endif
    m_pPlaceableSounds = NULL;
    m_pCameraStyle = NULL;
    m_pTutorial = NULL;
    m_pDifficultyOptions = NULL;
    m_pGamma = NULL;
    m_pStateScripts = NULL;
    m_pPoison = NULL;
    m_pDisease = NULL;
    m_pRepAdjustments = NULL;
    m_pFractionalCR = NULL;
    m_pEncounterDifficulty = NULL;
    m_pExcitedDuration = NULL;
    m_pRegeneration = NULL;
    m_pXpBase = NULL;
    m_pIPRPMonsterDamage = NULL;
    m_pIPRPBonusCost = NULL;
    m_pIPRPSRCost = NULL;
    m_pIPRPNeg5Cost = NULL;
    m_pRanges = NULL;
    m_pOnHit = NULL;
    m_pOnHitDuration = NULL;
    m_pDamageHitVisual = NULL;
    m_pAnimations = NULL;
    m_pBodyBag = NULL;
    m_pForcePointAdjust = NULL;
    m_pGameEffects = NULL;
    m_pRepute = NULL;
    m_pWeaponDischarge = NULL;
    m_pDroidDischarge = NULL;
    m_pPlotXP = NULL;
    m_pCombatAnimations = NULL;
    m_pDialogAnimations = NULL;
    m_pNPC = NULL;
    m_pSpells = NULL;
    m_pFeat = NULL;
    m_pFormations = NULL;
    m_pGrenadeSound = NULL;
    m_pJournal = NULL;
    m_pFeedBackText = NULL;
    m_pForceShields = NULL;
    m_pHeads = NULL;
    m_pItemValues = NULL;
    m_pVideoEffects = NULL;
    m_pMovies2DA = NULL;
    m_pEffectIcon = NULL;
    m_pRemoveFXOnDeath = NULL;
#ifndef _XBOX
    m_pTexPacks = NULL;
#endif
    m_pSubrace = NULL;
    m_pIPRPPC = NULL;
    m_pInfluence = NULL;
    m_pItemCreate = NULL;
    m_pChemicalCreate = NULL;
    m_pSwoopUpgrade = NULL;
    m_pMusic = NULL;
    m_pAlienVO = NULL;
    m_pEmotion = NULL;
    m_pAutoBalance = NULL;
#ifdef _XBOX
    m_pMinGlobalRim = NULL;
#endif
    m_pAIScripts = NULL;
    return;
}

CTwoDimArrays::~CTwoDimArrays()  // Xbox 0x000AD970
{
    UnLoad2DArrays();
}

int CTwoDimArrays::COL2DA_APPEARANCETABLE_ABORTONPARRY = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_BACKUPHEAD = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_CAMERAHEIGHTOFFSET = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_CAMERASPACE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_CREPERSPACE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_DISABLEINJUREDANIM = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEACCl = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEMAXSPEED = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEANIMWALK = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_DRIVEANIMRUN = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_ENVMAP = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_FOOTSTEPTYPE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_GROUNDTILT = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_HEAD_ARC_H = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_HEAD_ARC_V = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_HEADBONE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_HEADTRACK = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_HEIGHT = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_HITDIST = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_HITRADIUS = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_MODELTYPE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_NORMALHEAD = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_PERSPACE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_RACE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_RUNDIST = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_SIZECATEGORY = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_SOUNDAPPTYPE = -1;
int CTwoDimArrays::COL2DA_APPEARANCETABLE_WALKDIST = -1;
int CTwoDimArrays::COL2DA_APPEARANCESOUNDS_FALLDIRT = -1;
int CTwoDimArrays::COL2DA_APPEARANCESOUNDS_FALLMETAL = -1;
int CTwoDimArrays::COL2DA_APPEARANCESOUNDS_FALLHARD = -1;
int CTwoDimArrays::COL2DA_APPEARANCESOUNDS_FALLWATER = -1;
int CTwoDimArrays::COL2DA_APPEARANCESOUNDS_WEAPON = -1;
int CTwoDimArrays::COL2DA_APPEARANCESOUNDS_ARMORTYPE = -1;
int CTwoDimArrays::COL2DA_GENDER_GENDER = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_FIREFORGET = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_OVERLAY = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_LOOPING = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_STATIONARY = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_PAUSE = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_WALKING = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_RUNNING = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_DAMAGE = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_PARRY = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_DIALOG = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_NAME = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_DODGE = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_ATTACK = -1;
int CTwoDimArrays::COL2DA_ANIMATIONS_HIDEEQUIPPEDITEMS = -1;
int CTwoDimArrays::COL2DA_FORCEADJUST_GOODCOST = -1;
int CTwoDimArrays::COL2DA_FORCEADJUST_EVILCOST = -1;
int CTwoDimArrays::COL2DA_DIALOGANIMATIONS_FIREFORGET = -1;
int CTwoDimArrays::COL2DA_DIALOGANIMATIONS_DIALOG = -1;
int CTwoDimArrays::COL2DA_DIALOGANIMATIONS_LOOPING = -1;
int CTwoDimArrays::COL2DA_DIALOGANIMATIONS_OVERLAY = -1;
int CTwoDimArrays::COL2DA_FOOTSTEPSOUNDS_ROLLING = -1;
int CTwoDimArrays::COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET = -1;
int CTwoDimArrays::COL2DA_WEAPONSOUNDS_PITCHOFFSET = -1;
int CTwoDimArrays::COL2DA_SURFACEMATERIAL_NAME = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_HEADCON_NODE = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_IMPACT_NODE = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_M_NODE = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_S_NODE = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_L_NODE = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_IMP_ROOT_H_NODE = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_LOWQUALITY = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_ORIENTWITHGROUND = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_SHAKETYPE = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_SHAKEDURATION = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_SHAKEDELAY = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_SOUNDIMPACT = -1;
int CTwoDimArrays::COL2DA_VISUALEFFECT_SOUNDDURATION = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_DURATIONVFX = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_ORIENTWITHGROUND = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_SHAPE = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_RADIUS = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_WIDTH = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_LENGTH = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_MODELMIN01 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_MODEL01 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_MODELMIN02 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_MODEL02 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_MODELMIN03 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_MODEL03 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_NUMACT01 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_NUMACT02 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_NUMACT03 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_DURATION01 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_DURATION02 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_DURATION03 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT01 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT02 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT03 = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOT = -1;
int CTwoDimArrays::COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOTPERCENTAGE = -1;
int CTwoDimArrays::COL2DA_CREATURESPEED_RUNRATE = -1;
int CTwoDimArrays::COL2DA_CREATURESPEED_WALKRATE = -1;
int CTwoDimArrays::COL2DA_DOORTYPES_SOUNDAPPTYPE = -1;
int CTwoDimArrays::COL2DA_GENERICDOORS_SOUNDAPPTYPE = -1;
int CTwoDimArrays::COL2DA_PLACEABLES_SOUNDAPPTYPE = -1;
int CTwoDimArrays::COL2DA_PLACEABLES_STRREF = -1;
int CTwoDimArrays::COL2DA_PLACEABLES_IGNORESTATICHITCHECK = -1;
int CTwoDimArrays::COL2DA_PLACEABLESOUNDS_ARMORTYPE = -1;
int CTwoDimArrays::COL2DA_PLACEABLESOUNDS_LOCKED = -1;
int CTwoDimArrays::COL2DA_PLACEABLESOUNDS_OPENED = -1;
int CTwoDimArrays::COL2DA_PLACEABLESOUNDS_CLOSED = -1;
int CTwoDimArrays::COL2DA_PLACEABLESOUNDS_DESTROYED = -1;
BOOL CTwoDimArrays::Load2DArrays_Appearance()  // PC 0x0060ED00 GOG 0x00613680 Xbox 0x000AAD80
{
    m_pAppearance = new C2DA("Appearance", FALSE);
    if (m_pAppearance == NULL || !m_pAppearance->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_APPEARANCETABLE_ABORTONPARRY =
        m_pAppearance->GetColumnIndex("ABORTONPARRY");
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_ABORTONPARRY != -1);
    {
        CExoString sColumn("BACKUPHEAD");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_BACKUPHEAD = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_BACKUPHEAD != -1);
    {
        CExoString sColumn("CameraHeightOffset");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_CAMERAHEIGHTOFFSET = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_CAMERAHEIGHTOFFSET != -1);
    {
        CExoString sColumn("CAMERASPACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_CAMERASPACE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_CAMERASPACE != -1);
    {
        CExoString sColumn("CREPERSPACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_CREPERSPACE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_CREPERSPACE != -1);
    {
        CExoString sColumn("DisableInjuredAnim");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DISABLEINJUREDANIM = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_DISABLEINJUREDANIM != -1);
    {
        CExoString sColumn("DRIVEACCl");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEACCl = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_DRIVEACCl != -1);
    {
#ifdef _XBOX
        CExoString sColumn("DriveAnimRun_XBox");
#else
        CExoString sColumn("DriveAnimRun_PC");
#endif
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEANIMRUN = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_DRIVEANIMRUN != -1);
    {
        CExoString sColumn("DriveAnimWalk");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEANIMWALK = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_DRIVEANIMWALK != -1);
    {
        CExoString sColumn("DriveMaxSpeed");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEMAXSPEED = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_DRIVEMAXSPEED != -1);
    {
        CExoString sColumn("ENVMAP");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_ENVMAP = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_ENVMAP != -1);
    {
        CExoString sColumn("FootstepType");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_FOOTSTEPTYPE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_FOOTSTEPTYPE != -1);
    {
        CExoString sColumn("HEAD_ARC_H");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEAD_ARC_H = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_HEAD_ARC_H != -1);
    {
        CExoString sColumn("HEAD_ARC_V");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEAD_ARC_V = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_HEAD_ARC_V != -1);
    {
        CExoString sColumn("HEADBONE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEADBONE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_HEADBONE != -1);
    {
        CExoString sColumn("HEADTRACK");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEADTRACK = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_HEADTRACK != -1);
    {
        CExoString sColumn("HEIGHT");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEIGHT = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_HEIGHT != -1);
    {
        CExoString sColumn("HITRADIUS");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HITRADIUS = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_HITRADIUS != -1);
    {
        CExoString sColumn("hitdist");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HITDIST = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_HITDIST != -1);
    {
        CExoString sColumn("GROUNDTILT");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_GROUNDTILT = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_GROUNDTILT != -1);
    {
        CExoString sColumn("MODELTYPE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_MODELTYPE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_MODELTYPE != -1);
    {
        CExoString sColumn("NORMALHEAD");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_NORMALHEAD = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_NORMALHEAD != -1);
    {
        CExoString sColumn("PERSPACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_PERSPACE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_PERSPACE != -1);
    {
        CExoString sColumn("RACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_RACE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_RACE != -1);
    {
        CExoString sColumn("RUNDIST");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_RUNDIST = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_RUNDIST != -1);
    {
        CExoString sColumn("SIZECATEGORY");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_SIZECATEGORY = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_SIZECATEGORY != -1);
    {
        CExoString sColumn("SoundAppType");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_SOUNDAPPTYPE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_SOUNDAPPTYPE != -1);
    {
        CExoString sColumn("WALKDIST");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_WALKDIST = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCETABLE_WALKDIST != -1);
    return TRUE;
}
// PC 0x0060F380 GOG 0x0060ECE0 Xbox 0x000AB3E0
BOOL CTwoDimArrays::Load2DArrays_AppearanceSounds()
{
    m_pAppearanceSounds = new C2DA("AppearanceSndSet", FALSE);
    if (m_pAppearanceSounds == NULL || !m_pAppearanceSounds->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_APPEARANCESOUNDS_ARMORTYPE =
        m_pAppearanceSounds->GetColumnIndex("ArmorType");
    EXOXBOXASSERT(COL2DA_APPEARANCESOUNDS_ARMORTYPE != -1);
    {
        CExoString sColumn("FallDirt");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLDIRT = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCESOUNDS_FALLDIRT != -1);
    {
        CExoString sColumn("FallHard");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLHARD = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCESOUNDS_FALLHARD != -1);
    {
        CExoString sColumn("FallMetal");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLMETAL = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCESOUNDS_FALLMETAL != -1);
    {
        CExoString sColumn("FallWater");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLWATER = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCESOUNDS_FALLWATER != -1);
    {
        CExoString sColumn("Weapon");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_WEAPON = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_APPEARANCESOUNDS_WEAPON != -1);
    return TRUE;
}
// PC 0x0060F570 GOG 0x0060EED0 Xbox 0x000AB5E0
BOOL CTwoDimArrays::Load2DArrays_Gender()
{
    m_pGender = new C2DA("GENDER", FALSE);
    if (m_pGender == NULL || !m_pGender->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_GENDER_GENDER = m_pGender->GetColumnIndex("GENDER");
    EXOXBOXASSERT(COL2DA_GENDER_GENDER != -1);
    return TRUE;
}
// PC 0x0060F640 GOG 0x0060EFA0 Xbox 0x000AB670
BOOL CTwoDimArrays::Load2DArrays_SurfaceMaterial()
{
    m_pSurfaceMaterial = new C2DA("SURFACEMAT", FALSE);
    if (m_pSurfaceMaterial == NULL || !m_pSurfaceMaterial->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_SURFACEMATERIAL_NAME = m_pSurfaceMaterial->GetColumnIndex("Name");
    EXOXBOXASSERT(COL2DA_SURFACEMATERIAL_NAME != -1);
    return TRUE;
}
// PC 0x0060F710 GOG 0x0060F070 Xbox 0x000AB700
BOOL CTwoDimArrays::Load2DArrays_VisualEffect()
{
    m_pVisualEffect = new C2DA("visualeffects", FALSE);
    if (m_pVisualEffect == NULL || !m_pVisualEffect->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_VISUALEFFECT_IMP_HEADCON_NODE =
        m_pVisualEffect->GetColumnIndex("Imp_HeadCon_Node");
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_IMP_HEADCON_NODE != -1);
    {
        CExoString sColumn("Imp_Impact_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_IMPACT_NODE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_IMP_IMPACT_NODE != -1);
    {
        CExoString sColumn("Imp_Root_H_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_H_NODE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_IMP_ROOT_H_NODE != -1);
    {
        CExoString sColumn("Imp_Root_L_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_L_NODE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_IMP_ROOT_L_NODE != -1);
    {
        CExoString sColumn("Imp_Root_M_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_M_NODE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_IMP_ROOT_M_NODE != -1);
    {
        CExoString sColumn("Imp_Root_S_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_S_NODE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_IMP_ROOT_S_NODE != -1);
    {
        CExoString sColumn("LowQuality");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_LOWQUALITY = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_LOWQUALITY != -1);
    {
        CExoString sColumn("OrientWithGround");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_ORIENTWITHGROUND = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_ORIENTWITHGROUND != -1);
    {
        CExoString sColumn("ShakeDelay");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SHAKEDELAY = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_SHAKEDELAY != -1);
    {
        CExoString sColumn("ShakeDuration");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SHAKEDURATION = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_SHAKEDURATION != -1);
    {
        CExoString sColumn("ShakeType");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SHAKETYPE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_SHAKETYPE != -1);
    {
        CExoString sColumn("SoundDuration");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SOUNDDURATION = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_SOUNDDURATION != -1);
    {
        CExoString sColumn("SoundImpact");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SOUNDIMPACT = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_VISUALEFFECT_SOUNDIMPACT != -1);
    return TRUE;
}
// PC 0x0060FA70 GOG 0x0060F3D0 Xbox 0x000ABA30
BOOL CTwoDimArrays::Load2DArrays_PersistentVisualEffect()
{
    m_pVisualEffectsPersistent = new C2DA("VFX_Persistent", FALSE);
    if (m_pVisualEffectsPersistent == NULL ||
        !m_pVisualEffectsPersistent->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_PERSISTENTVISUALEFFECT_DURATIONVFX =
        m_pVisualEffectsPersistent->GetColumnIndex("DurationVFX");
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_DURATIONVFX != -1);
    {
        CExoString sColumn("OrientWithGround");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_ORIENTWITHGROUND = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_ORIENTWITHGROUND != -1);
    {
        CExoString sColumn("SHAPE");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_SHAPE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_SHAPE != -1);
    {
        CExoString sColumn("RADIUS");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_RADIUS = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_RADIUS != -1);
    {
        CExoString sColumn("WIDTH");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_WIDTH = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_WIDTH != -1);
    {
        CExoString sColumn("LENGTH");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_LENGTH = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_LENGTH != -1);
    {
        CExoString sColumn("MODELMIN01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODELMIN01 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_MODELMIN01 != -1);
    {
        CExoString sColumn("MODEL01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODEL01 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_MODEL01 != -1);
    {
        CExoString sColumn("MODELMIN02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODELMIN02 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_MODELMIN02 != -1);
    {
        CExoString sColumn("MODEL02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODEL02 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_MODEL02 != -1);
    {
        CExoString sColumn("MODELMIN03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODELMIN03 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_MODELMIN03 != -1);
    {
        CExoString sColumn("MODEL03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODEL03 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_MODEL03 != -1);
    {
        CExoString sColumn("NUMACT01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_NUMACT01 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_NUMACT01 != -1);
    {
        CExoString sColumn("NUMACT02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_NUMACT02 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_NUMACT02 != -1);
    {
        CExoString sColumn("NUMACT03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_NUMACT03 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_NUMACT03 != -1);
    {
        CExoString sColumn("DURATION01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_DURATION01 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_DURATION01 != -1);
    {
        CExoString sColumn("DURATION02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_DURATION02 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_DURATION02 != -1);
    {
        CExoString sColumn("DURATION03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_DURATION03 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_DURATION03 != -1);
    {
        CExoString sColumn("EDGEWGHT01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT01 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT01 != -1);
    {
        CExoString sColumn("EDGEWGHT02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT02 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT02 != -1);
    {
        CExoString sColumn("EDGEWGHT03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT03 = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT03 != -1);
    {
        CExoString sColumn("SoundOneShot");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOT = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOT != -1);
    {
        CExoString sColumn("SoundOneShotPercentage");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOTPERCENTAGE =
            p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOTPERCENTAGE != -1);
    return TRUE;
}
// PC 0x0060FFE0 GOG 0x0060F940 Xbox 0x000ABF80
BOOL CTwoDimArrays::Load2DArrays_CreatureSpeed()
{
    m_pCreatureSpeed = new C2DA("CreatureSpeed", FALSE);
    if (m_pCreatureSpeed == NULL || !m_pCreatureSpeed->Load2DArray())
    {
        return FALSE;
    }

#ifdef _XBOX
    COL2DA_CREATURESPEED_RUNRATE =
        GetCreatureSpeedTable()->GetColumnIndex("RUNRATE");
    EXOXBOXASSERT(COL2DA_CREATURESPEED_RUNRATE != -1);
    COL2DA_CREATURESPEED_WALKRATE =
        GetCreatureSpeedTable()->GetColumnIndex("WALKRATE");
    EXOXBOXASSERT(COL2DA_CREATURESPEED_WALKRATE != -1);
#else
    COL2DA_CREATURESPEED_RUNRATE = m_pCreatureSpeed->GetColumnIndex("RUNRATE");
    EXOXBOXASSERT(COL2DA_CREATURESPEED_RUNRATE != -1);
    {
        CExoString sColumn("WALKRATE");
        C2DA* p2DA = m_pCreatureSpeed;
        COL2DA_CREATURESPEED_WALKRATE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_CREATURESPEED_WALKRATE != -1);
#endif
    return TRUE;
}
// PC 0x006100F0 GOG 0x0060FA50 Xbox 0x000AC050
BOOL CTwoDimArrays::Load2DArrays_DoorTypes()
{
    m_pDoorTypes = new C2DA("DoorTypes", FALSE);
    if (m_pDoorTypes == NULL || !m_pDoorTypes->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_DOORTYPES_SOUNDAPPTYPE =
        m_pDoorTypes->GetColumnIndex("SoundAppType");
    EXOXBOXASSERT(COL2DA_DOORTYPES_SOUNDAPPTYPE != -1);
    return TRUE;
}
// PC 0x006101C0 GOG 0x0060FB20 Xbox 0x000AC0E0
BOOL CTwoDimArrays::Load2DArrays_GenericDoors()
{
    m_pGenericDoors = new C2DA("GenericDoors", FALSE);
    if (m_pGenericDoors == NULL || !m_pGenericDoors->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_GENERICDOORS_SOUNDAPPTYPE =
        m_pGenericDoors->GetColumnIndex("SoundAppType");
    EXOXBOXASSERT(COL2DA_GENERICDOORS_SOUNDAPPTYPE != -1);
    return TRUE;
}
// PC 0x00610290 GOG 0x0060FBF0 Xbox 0x000AC170
BOOL CTwoDimArrays::Load2DArrays_Placeables()
{
    m_pPlaceables = new C2DA("Placeables", FALSE);
    if (m_pPlaceables == NULL || !m_pPlaceables->Load2DArray())
    {
        return FALSE;
    }

    {
        CExoString sColumn("SoundAppType");
        C2DA* p2DA = m_pPlaceables;
        COL2DA_PLACEABLES_SOUNDAPPTYPE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PLACEABLES_SOUNDAPPTYPE != -1);
    {
        CExoString sColumn("StrRef");
        C2DA* p2DA = m_pPlaceables;
        COL2DA_PLACEABLES_STRREF = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PLACEABLES_STRREF != -1);
    {
        CExoString sColumn("IgnoreStaticHitcheck");
        C2DA* p2DA = m_pPlaceables;
        COL2DA_PLACEABLES_IGNORESTATICHITCHECK = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PLACEABLES_IGNORESTATICHITCHECK != -1);
    return TRUE;
}
// PC 0x006103E0 GOG 0x0060FD40 Xbox 0x000AC280
BOOL CTwoDimArrays::Load2DArrays_PlaceableSounds()
{
    m_pPlaceableSounds = new C2DA("placeableobjsnds", FALSE);
    if (m_pPlaceableSounds == NULL || !m_pPlaceableSounds->Load2DArray())
    {
        return FALSE;
    }

#ifdef _XBOX
    COL2DA_PLACEABLESOUNDS_ARMORTYPE =
        GetPlaceableSounds()->GetColumnIndex("ArmorType");
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_ARMORTYPE != -1);
    COL2DA_PLACEABLESOUNDS_LOCKED =
        GetPlaceableSounds()->GetColumnIndex("Locked");
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_LOCKED != -1);
    COL2DA_PLACEABLESOUNDS_OPENED =
        GetPlaceableSounds()->GetColumnIndex("Opened");
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_OPENED != -1);
    COL2DA_PLACEABLESOUNDS_CLOSED =
        GetPlaceableSounds()->GetColumnIndex("Closed");
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_CLOSED != -1);
    COL2DA_PLACEABLESOUNDS_DESTROYED =
        GetPlaceableSounds()->GetColumnIndex("Destroyed");
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_DESTROYED != -1);
#else
    COL2DA_PLACEABLESOUNDS_ARMORTYPE =
        m_pPlaceableSounds->GetColumnIndex("ArmorType");
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_ARMORTYPE != -1);
    {
        CExoString sColumn("Locked");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_LOCKED = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_LOCKED != -1);
    {
        CExoString sColumn("Opened");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_OPENED = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_OPENED != -1);
    {
        CExoString sColumn("Closed");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_CLOSED = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_CLOSED != -1);
    {
        CExoString sColumn("Destroyed");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_DESTROYED = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_PLACEABLESOUNDS_DESTROYED != -1);
#endif
    return TRUE;
}
// PC 0x006105A0 GOG 0x0060FF00 Xbox 0x000A9520
BOOL CTwoDimArrays::Load2DArrays_AreaTransition()
{
    m_pAreaTransition = new C2DA("Loadscreens", FALSE);
    return m_pAreaTransition != NULL && m_pAreaTransition->Load2DArray();
}
// PC 0x00610640 GOG 0x0060FFA0 Xbox 0x000A9570
BOOL CTwoDimArrays::Load2DArrays_IPRPMelee()
{
    m_pIPRPMelee = new C2DA("IPRP_MeleeCost", FALSE);
    return m_pIPRPMelee != NULL && m_pIPRPMelee->Load2DArray();
}
// PC 0x006106E0 GOG 0x00610040 Xbox 0x000A95C0
BOOL CTwoDimArrays::Load2DArrays_ItemPropDef()
{
    m_pItemPropDef = new C2DA("ItemPropDef", FALSE);
    return m_pItemPropDef != NULL && m_pItemPropDef->Load2DArray();
}
// PC 0x00610780 GOG 0x006100E0 Xbox 0x000A9610
BOOL CTwoDimArrays::Load2DArrays_Portrait()
{
    m_pPortrait = new C2DA("Portraits", FALSE);
    return m_pPortrait != NULL && m_pPortrait->Load2DArray();
}
// PC 0x00610820 GOG 0x00610180 Xbox 0x000A9660
BOOL CTwoDimArrays::Load2DArrays_IPRPDamage()
{
    m_pIPRPDamage = new C2DA("IPRP_DAMAGECOST", FALSE);
    return m_pIPRPDamage != NULL && m_pIPRPDamage->Load2DArray();
}
// PC 0x006108C0 GOG 0x00610220 Xbox 0x000A96B0
BOOL CTwoDimArrays::Load2DArrays_Traps()
{
    m_pTraps = new C2DA("Traps", FALSE);
    return m_pTraps != NULL && m_pTraps->Load2DArray();
}
// PC 0x00610960 GOG 0x006102C0 Xbox 0x000A9700
BOOL CTwoDimArrays::Load2DArrays_LightColor()
{
    m_pLightColor = new C2DA("LightColor", FALSE);
    return m_pLightColor != NULL && m_pLightColor->Load2DArray();
}
// PC 0x00610A00 GOG 0x00610360 Xbox 0x000A9750
BOOL CTwoDimArrays::Load2DArrays_Cursor()
{
    m_pCursor = new C2DA("cursors", FALSE);
    return m_pCursor != NULL && m_pCursor->Load2DArray();
}
// PC 0x00610AA0 GOG 0x00610400 Xbox 0x000A97A0
BOOL CTwoDimArrays::Load2DArrays_AmbientMusic()
{
    m_pAmbientMusic = new C2DA("AmbientMusic", FALSE);
    return m_pAmbientMusic != NULL && m_pAmbientMusic->Load2DArray();
}
// PC 0x00610B40 GOG 0x006104A0 Xbox 0x000A97F0
BOOL CTwoDimArrays::Load2DArrays_AmbientSound()
{
    m_pAmbientSound = new C2DA("AmbientSound", FALSE);
    return m_pAmbientSound != NULL && m_pAmbientSound->Load2DArray();
}
// PC 0x00610BE0 GOG 0x00610540 Xbox 0x000AC440
BOOL CTwoDimArrays::Load2DArrays_FootstepSounds()
{
    m_pFootstepSounds = new C2DA("FootstepSounds", FALSE);
    if (m_pFootstepSounds == NULL || !m_pFootstepSounds->Load2DArray())
    {
        return FALSE;
    }

#ifdef _XBOX
    COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET =
        GetFootstepSounds()->GetColumnIndex("PitchOffset");
    EXOXBOXASSERT(COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET != -1);
    COL2DA_FOOTSTEPSOUNDS_ROLLING =
        GetFootstepSounds()->GetColumnIndex("Rolling");
    EXOXBOXASSERT(COL2DA_FOOTSTEPSOUNDS_ROLLING != -1);
#else
    COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET =
        m_pFootstepSounds->GetColumnIndex("PitchOffset");
    EXOXBOXASSERT(COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET != -1);
    {
        CExoString sColumn("Rolling");
        C2DA* p2DA = m_pFootstepSounds;
        COL2DA_FOOTSTEPSOUNDS_ROLLING = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_FOOTSTEPSOUNDS_ROLLING != -1);
#endif
    return TRUE;
}
// PC 0x00610CF0 GOG 0x00610650 Xbox 0x000AC530
BOOL CTwoDimArrays::Load2DArrays_WeaponSounds()
{
    m_pWeaponSounds = new C2DA("WeaponSounds", FALSE);
    if (m_pWeaponSounds == NULL || !m_pWeaponSounds->Load2DArray())
    {
        return FALSE;
    }

#ifdef _XBOX
    COL2DA_WEAPONSOUNDS_PITCHOFFSET =
        GetWeaponSounds()->GetColumnIndex("PitchOffset");
    EXOXBOXASSERT(COL2DA_WEAPONSOUNDS_PITCHOFFSET != -1);
#else
    COL2DA_WEAPONSOUNDS_PITCHOFFSET =
        m_pWeaponSounds->GetColumnIndex("PitchOffset");
    EXOXBOXASSERT(COL2DA_WEAPONSOUNDS_PITCHOFFSET != -1);
#endif
    return TRUE;
}

BOOL CTwoDimArrays::Load2DArrays_AmmunitionTypes()  // Xbox 0x000A9840
{
    m_pAmmunitionTypes = new C2DA("AmmunitionTypes", FALSE);
    return m_pAmmunitionTypes != NULL && m_pAmmunitionTypes->Load2DArray();
}

#ifndef _XBOX
BOOL CTwoDimArrays::Load2DArrays_Keymap()  // PC 0x00610DC0 GOG 0x00610720
{
    m_pKeymap = new C2DA("keymap", FALSE);
    return m_pKeymap != NULL && m_pKeymap->Load2DArray();
}
// PC 0x00610F00 GOG 0x00610860
BOOL CTwoDimArrays::Load2DArrays_BindableKey()
{
    m_pBindableKey = new C2DA("BindableKeys", FALSE);
    return m_pBindableKey != NULL && m_pBindableKey->Load2DArray();
}
#endif
// PC 0x00610FA0 GOG 0x00610900 Xbox 0x000A9890
BOOL CTwoDimArrays::Load2DArrays_CameraStyle()
{
    m_pCameraStyle = new C2DA("CameraStyle", FALSE);
    return m_pCameraStyle != NULL && m_pCameraStyle->Load2DArray();
}
// PC 0x00611040 GOG 0x006109A0 Xbox 0x000A98E0
BOOL CTwoDimArrays::Load2DArrays_Tutorial()
{
    m_pTutorial = new C2DA("tutorial", FALSE);
    return m_pTutorial != NULL && m_pTutorial->Load2DArray();
}
// PC 0x006110E0 GOG 0x00610A40 Xbox 0x000A9930
BOOL CTwoDimArrays::Load2DArrays_DifficultyOptions()
{
    m_pDifficultyOptions = new C2DA("difficultyopt", FALSE);
    return m_pDifficultyOptions != NULL &&
           m_pDifficultyOptions->Load2DArray();
}
// PC 0x00611180 GOG 0x00610AE0 Xbox 0x000A9980
BOOL CTwoDimArrays::Load2DArrays_Gamma()
{
    m_pGamma = new C2DA("gamma", FALSE);
    return m_pGamma != NULL && m_pGamma->Load2DArray();
}
// PC 0x00611220 GOG 0x00610B80 Xbox 0x000A99D0
BOOL CTwoDimArrays::Load2DArrays_StateScripts()
{
    m_pStateScripts = new C2DA("StateScripts", FALSE);
    return m_pStateScripts != NULL && m_pStateScripts->Load2DArray();
}
// PC 0x006112C0 GOG 0x00610C20 Xbox 0x000A9A30
BOOL CTwoDimArrays::Load2DArrays_Poison()
{
    m_pPoison = new C2DA("poison", FALSE);
    return m_pPoison != NULL && m_pPoison->Load2DArray();
}
// PC 0x00611360 GOG 0x00610CC0 Xbox 0x000A9A90
BOOL CTwoDimArrays::Load2DArrays_Disease()
{
    m_pDisease = new C2DA("disease", FALSE);
    return m_pDisease != NULL && m_pDisease->Load2DArray();
}
// PC 0x00611400 GOG 0x00610D60 Xbox 0x000A9AF0
BOOL CTwoDimArrays::Load2DArrays_RepAdjustments()
{
    m_pRepAdjustments = new C2DA("RepAdjust", FALSE);
    return m_pRepAdjustments != NULL && m_pRepAdjustments->Load2DArray();
}
// PC 0x006114A0 GOG 0x00610E00 Xbox 0x000A9B50
BOOL CTwoDimArrays::Load2DArrays_FractionalCR()
{
    m_pFractionalCR = new C2DA("FractionalCR", FALSE);
    return m_pFractionalCR != NULL && m_pFractionalCR->Load2DArray();
}
// PC 0x00611540 GOG 0x00610EA0 Xbox 0x000A9BB0
BOOL CTwoDimArrays::Load2DArrays_EncounterDifficulty()
{
    m_pEncounterDifficulty = new C2DA("EncDifficulty", FALSE);
    return m_pEncounterDifficulty != NULL &&
           m_pEncounterDifficulty->Load2DArray();
}
// PC 0x006115E0 GOG 0x00610F40 Xbox 0x000A9C10
BOOL CTwoDimArrays::Load2DArrays_ExcitedDuration()
{
    m_pExcitedDuration = new C2DA("ExcitedDuration", FALSE);
    return m_pExcitedDuration != NULL && m_pExcitedDuration->Load2DArray();
}
// PC 0x00611680 GOG 0x00610FE0 Xbox 0x000A9C70
BOOL CTwoDimArrays::Load2DArrays_Regeneration()
{
    m_pRegeneration = new C2DA("Regeneration", FALSE);
    if (m_pRegeneration == NULL || !m_pRegeneration->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00611720 GOG 0x00611080 Xbox 0x000A9CD0
BOOL CTwoDimArrays::Load2DArrays_XpBase()
{
    m_pXpBase = new C2DA("XPTable", FALSE);
    return m_pXpBase != NULL && m_pXpBase->Load2DArray();
}
// PC 0x006117C0 GOG 0x00611120 Xbox 0x000A9D30
BOOL CTwoDimArrays::Load2DArrays_IPRPMonsterDamage()
{
    m_pIPRPMonsterDamage = new C2DA("IPRP_MONSTCOST", FALSE);
    return m_pIPRPMonsterDamage != NULL &&
           m_pIPRPMonsterDamage->Load2DArray();
}
// PC 0x00611860 GOG 0x006111C0 Xbox 0x000A9D90
BOOL CTwoDimArrays::Load2DArrays_IPRPBonusCost()
{
    m_pIPRPBonusCost = new C2DA("IPRP_BONUSCOST", FALSE);
    return m_pIPRPBonusCost != NULL && m_pIPRPBonusCost->Load2DArray();
}
// PC 0x00611900 GOG 0x00611260 Xbox 0x000A9DF0
BOOL CTwoDimArrays::Load2DArrays_IPRPSRCost()
{
    m_pIPRPSRCost = new C2DA("IPRP_SRCOST", FALSE);
    return m_pIPRPSRCost != NULL && m_pIPRPSRCost->Load2DArray();
}
// PC 0x006119A0 GOG 0x00611300 Xbox 0x000A9E50
BOOL CTwoDimArrays::Load2DArrays_IPRPNeg5Cost()
{
    m_pIPRPNeg5Cost = new C2DA("IPRP_NEG5COST", FALSE);
    return m_pIPRPNeg5Cost != NULL && m_pIPRPNeg5Cost->Load2DArray();
}
// PC 0x00611A40 GOG 0x006113A0 Xbox 0x000A9EB0
BOOL CTwoDimArrays::Load2DArrays_Ranges()
{
    m_pRanges = new C2DA("Ranges", FALSE);
    return m_pRanges != NULL && m_pRanges->Load2DArray();
}
// PC 0x00611AE0 GOG 0x00611440 Xbox 0x000A9F10
BOOL CTwoDimArrays::Load2DArrays_OnHit()
{
    m_pOnHit = new C2DA("IPRP_ONHIT", FALSE);
    return m_pOnHit != NULL && m_pOnHit->Load2DArray();
}
// PC 0x00611B80 GOG 0x006114E0 Xbox 0x000A9F70
BOOL CTwoDimArrays::Load2DArrays_OnHitDuration()
{
    m_pOnHitDuration = new C2DA("IPRP_ONHITDUR", FALSE);
    return m_pOnHitDuration != NULL && m_pOnHitDuration->Load2DArray();
}
// PC 0x00611C20 GOG 0x00611580 Xbox 0x000A9FD0
BOOL CTwoDimArrays::Load2DArrays_DamageHitVisual()
{
    m_pDamageHitVisual = new C2DA("DamageHitVisual", FALSE);
    return m_pDamageHitVisual != NULL && m_pDamageHitVisual->Load2DArray();
}
// PC 0x00611CC0 GOG 0x00611620 Xbox 0x000AC5D0
BOOL CTwoDimArrays::Load2DArrays_Animations()
{
    m_pAnimations = new C2DA("Animations", FALSE);
    if (m_pAnimations == NULL || !m_pAnimations->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_ANIMATIONS_ATTACK = m_pAnimations->GetColumnIndex("Attack");
    EXOXBOXASSERT(COL2DA_ANIMATIONS_ATTACK != -1);
    {
        CExoString sColumn("Damage");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_DAMAGE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_DAMAGE != -1);
    {
        CExoString sColumn("Dialog");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_DIALOG = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_DIALOG != -1);
    {
        CExoString sColumn("Dodge");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_DODGE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_DODGE != -1);
    {
        CExoString sColumn("FireForget");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_FIREFORGET = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_FIREFORGET != -1);
    {
        CExoString sColumn("HideEquippedItems");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_HIDEEQUIPPEDITEMS = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_HIDEEQUIPPEDITEMS != -1);
    {
        CExoString sColumn("Looping");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_LOOPING = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_LOOPING != -1);
    {
        CExoString sColumn("Name");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_NAME = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_NAME != -1);
    {
        CExoString sColumn("Overlay");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_OVERLAY = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_OVERLAY != -1);
    {
        CExoString sColumn("Parry");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_PARRY = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_PARRY != -1);
    {
        CExoString sColumn("Pause");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_PAUSE = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_PAUSE != -1);
    {
        CExoString sColumn("Running");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_RUNNING = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_RUNNING != -1);
    {
        CExoString sColumn("Stationary");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_STATIONARY = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_STATIONARY != -1);
    {
        CExoString sColumn("Walking");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_WALKING = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_ANIMATIONS_WALKING != -1);
    return TRUE;
}

BOOL CTwoDimArrays::Load2DArrays_BodyBag()  // Xbox 0x000AA030
{
    m_pBodyBag = new C2DA("bodybag", FALSE);
    return m_pBodyBag != NULL && m_pBodyBag->Load2DArray();
}
// PC 0x00612120 GOG 0x00611A80 Xbox 0x000AC960
BOOL CTwoDimArrays::Load2DArrays_ForceAdjust()
{
    m_pForcePointAdjust = new C2DA("ForceAdjust", FALSE);
    if (m_pForcePointAdjust == NULL || !m_pForcePointAdjust->Load2DArray())
    {
        return FALSE;
    }

#ifdef _XBOX
    COL2DA_FORCEADJUST_EVILCOST =
        GetForcePointAdjust()->GetColumnIndex("EvilCost");
    EXOXBOXASSERT(COL2DA_FORCEADJUST_EVILCOST != -1);
    COL2DA_FORCEADJUST_GOODCOST =
        GetForcePointAdjust()->GetColumnIndex("GoodCost");
    EXOXBOXASSERT(COL2DA_FORCEADJUST_GOODCOST != -1);
#else
    COL2DA_FORCEADJUST_EVILCOST = m_pForcePointAdjust->GetColumnIndex("EvilCost");
    EXOXBOXASSERT(COL2DA_FORCEADJUST_EVILCOST != -1);
    {
        CExoString sColumn("GoodCost");
        C2DA* p2DA = m_pForcePointAdjust;
        COL2DA_FORCEADJUST_GOODCOST = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_FORCEADJUST_GOODCOST != -1);
#endif
    return TRUE;
}
// PC 0x00612240 GOG 0x00611BA0 Xbox 0x000AA090
BOOL CTwoDimArrays::Load2DArrays_GameEffects()
{
    m_pGameEffects = new C2DA("GameEffects", FALSE);
    return m_pGameEffects != NULL && m_pGameEffects->Load2DArray();
}
// PC 0x006122E0 GOG 0x00611C40 Xbox 0x000AA0F0
BOOL CTwoDimArrays::Load2DArrays_Repute()
{
    m_pRepute = new C2DA("Repute", FALSE);
    return m_pRepute != NULL && m_pRepute->Load2DArray();
}
// PC 0x00612380 GOG 0x00611CE0 Xbox 0x000AA150
BOOL CTwoDimArrays::Load2DArrays_WeaponDischarge()
{
    m_pWeaponDischarge = new C2DA("WeaponDischarge", FALSE);
    return m_pWeaponDischarge != NULL && m_pWeaponDischarge->Load2DArray();
}
// PC 0x00612420 GOG 0x00611D80 Xbox 0x000AA1B0
BOOL CTwoDimArrays::Load2DArrays_DroidDischarge()
{
    m_pDroidDischarge = new C2DA("DroidDischarge", FALSE);
    return m_pDroidDischarge != NULL && m_pDroidDischarge->Load2DArray();
}
// PC 0x006124C0 GOG 0x00611E20 Xbox 0x000AA210
BOOL CTwoDimArrays::Load2DArrays_PlotXP()
{
    m_pPlotXP = new C2DA("Plot", FALSE);
    return m_pPlotXP != NULL && m_pPlotXP->Load2DArray();
}
// PC 0x00612560 GOG 0x00611EC0 Xbox 0x000AA270
BOOL CTwoDimArrays::Load2DArrays_CombatAnimations()
{
    m_pCombatAnimations = new C2DA("CombatAnimations", FALSE);
    return m_pCombatAnimations != NULL && m_pCombatAnimations->Load2DArray();
}
// PC 0x00612600 GOG 0x00611F60 Xbox 0x000ACA60
BOOL CTwoDimArrays::Load2DArrays_DialogAnimations()
{
    m_pDialogAnimations = new C2DA("DialogAnimations", FALSE);
    if (m_pDialogAnimations == NULL || !m_pDialogAnimations->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_DIALOGANIMATIONS_DIALOG =
        m_pDialogAnimations->GetColumnIndex("Dialog");
    EXOXBOXASSERT(COL2DA_DIALOGANIMATIONS_DIALOG != -1);
    {
        CExoString sColumn("FireForget");
        C2DA* p2DA = m_pDialogAnimations;
        COL2DA_DIALOGANIMATIONS_FIREFORGET = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_DIALOGANIMATIONS_FIREFORGET != -1);
    {
        CExoString sColumn("Looping");
        C2DA* p2DA = m_pDialogAnimations;
        COL2DA_DIALOGANIMATIONS_LOOPING = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_DIALOGANIMATIONS_LOOPING != -1);
    {
        CExoString sColumn("Overlay");
        C2DA* p2DA = m_pDialogAnimations;
        COL2DA_DIALOGANIMATIONS_OVERLAY = p2DA->GetColumnIndex(sColumn);
    }
    EXOXBOXASSERT(COL2DA_DIALOGANIMATIONS_OVERLAY != -1);
    return TRUE;
}

BOOL CTwoDimArrays::Load2DArrays_NPC()  // Xbox 0x000AA2D0
{
    m_pNPC = new C2DA("NPC", FALSE);
    return m_pNPC != NULL && m_pNPC->Load2DArray();
}
// PC 0x00612830 GOG 0x00612190 Xbox 0x000AA330
BOOL CTwoDimArrays::Load2DArrays_Spells()
{
    m_pSpells = new C2DA("Spells", FALSE);
    return m_pSpells != NULL && m_pSpells->Load2DArray();
}
// PC 0x006128D0 GOG 0x00612230 Xbox 0x000AA390
BOOL CTwoDimArrays::Load2DArrays_Feat()
{
    m_pFeat = new C2DA("Feat", FALSE);
    return m_pFeat != NULL && m_pFeat->Load2DArray();
}
// PC 0x00612970 GOG 0x006122D0 Xbox 0x000AA3F0
BOOL CTwoDimArrays::Load2DArrays_Formations()
{
    m_pFormations = new C2DA("Formations", FALSE);
    return m_pFormations != NULL && m_pFormations->Load2DArray();
}
// PC 0x00612A10 GOG 0x00612370 Xbox 0x000AA450
BOOL CTwoDimArrays::Load2DArrays_GrenadeSound()
{
    m_pGrenadeSound = new C2DA("GrenadeSND", FALSE);
    return m_pGrenadeSound != NULL && m_pGrenadeSound->Load2DArray();
}
// PC 0x00612AB0 GOG 0x00612410 Xbox 0x000AA4B0
BOOL CTwoDimArrays::Load2DArrays_Planetary()
{
    m_pJournal = new C2DA("Planetary", FALSE);
    return m_pJournal != NULL && m_pJournal->Load2DArray();
}
// PC 0x00612B50 GOG 0x006124B0 Xbox 0x000AA510
BOOL CTwoDimArrays::Load2DArrays_FeedBackText()
{
    m_pFeedBackText = new C2DA("FeedBackText", FALSE);
    return m_pFeedBackText != NULL && m_pFeedBackText->Load2DArray();
}
// PC 0x00612BF0 GOG 0x00612550 Xbox 0x000AA570
BOOL CTwoDimArrays::Load2DArrays_ForceShields()
{
    m_pForceShields = new C2DA("ForceShields", FALSE);
    return m_pForceShields != NULL && m_pForceShields->Load2DArray();
}
// PC 0x00612C90 GOG 0x006125F0 Xbox 0x000AA5D0
BOOL CTwoDimArrays::Load2DArrays_Heads()
{
    m_pHeads = new C2DA("Heads", FALSE);
    return m_pHeads != NULL && m_pHeads->Load2DArray();
}
// PC 0x00612D30 GOG 0x00612690 Xbox 0x000AA630
BOOL CTwoDimArrays::Load2DArrays_ItemValues()
{
    m_pItemValues = new C2DA("ItemValue", FALSE);
    return m_pItemValues != NULL && m_pItemValues->Load2DArray();
}
// PC 0x00612DD0 GOG 0x00612730 Xbox 0x000AA690
BOOL CTwoDimArrays::Load2DArrays_VideoEffects()
{
    m_pVideoEffects = new C2DA("VideoEffects", FALSE);
    return m_pVideoEffects != NULL && m_pVideoEffects->Load2DArray();
}
// PC 0x00612E70 GOG 0x006127D0 Xbox 0x000AA6F0
BOOL CTwoDimArrays::Load2DArrays_Movies()
{
    m_pMovies2DA = new C2DA("Movies", FALSE);
    return m_pMovies2DA != NULL && m_pMovies2DA->Load2DArray();
}
// PC 0x00612F10 GOG 0x00612870 Xbox 0x000AA750
BOOL CTwoDimArrays::Load2DArrays_EffectIcon()
{
    m_pEffectIcon = new C2DA("EffectIcon", FALSE);
    if (m_pEffectIcon == NULL)
    {
        return FALSE;
    }
    if (!m_pEffectIcon->Load2DArray())
    {
        delete m_pEffectIcon;
        m_pEffectIcon = NULL;
        return FALSE;
    }
    return TRUE;
}
// PC 0x00612FD0 GOG 0x00612930 Xbox 0x000AA7C0
BOOL CTwoDimArrays::Load2DArrays_RemoveFXOnDeath()
{
    m_pRemoveFXOnDeath = new C2DA("removefxondeath", FALSE);
    if (m_pRemoveFXOnDeath == NULL)
    {
        return FALSE;
    }
    if (!m_pRemoveFXOnDeath->Load2DArray())
    {
        delete m_pRemoveFXOnDeath;
        m_pRemoveFXOnDeath = NULL;
        return FALSE;
    }
    return TRUE;
}

#ifndef _XBOX
BOOL CTwoDimArrays::Load2DArrays_TexPacks()  // PC 0x00612FD0 GOG 0x00612930
{
    m_pTexPacks = new C2DA("TexPacks", FALSE);
    if (m_pTexPacks == NULL)
    {
        return FALSE;
    }
    if (!m_pTexPacks->Load2DArray())
    {
        delete m_pTexPacks;
        m_pTexPacks = NULL;
        return FALSE;
    }
    return TRUE;
}
#endif
// PC 0x00613150 GOG 0x00612AB0 Xbox 0x000AA830
BOOL CTwoDimArrays::Load2DArrays_Subrace()
{
    m_pSubrace = new C2DA("Subrace", FALSE);
    if (m_pSubrace == NULL || !m_pSubrace->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006131F0 GOG 0x00612B50 Xbox 0x000AA890
BOOL CTwoDimArrays::Load2DArrays_IPRPPC()
{
    m_pIPRPPC = new C2DA("IPRP_PC", FALSE);
    if (m_pIPRPPC == NULL || !m_pIPRPPC->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00613290 GOG 0x00612BF0 Xbox 0x000AA8F0
BOOL CTwoDimArrays::Load2DArrays_Influence()
{
    m_pInfluence = new C2DA("Influence", FALSE);
    if (m_pInfluence == NULL || !m_pInfluence->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00613330 GOG 0x00612C90 Xbox 0x000AA950
BOOL CTwoDimArrays::Load2DArrays_ItemCreate()
{
    m_pItemCreate = new C2DA("ItemCreate", FALSE);
    if (m_pItemCreate == NULL || !m_pItemCreate->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006133D0 GOG 0x00612D30 Xbox 0x000AA9B0
BOOL CTwoDimArrays::Load2DArrays_ChemicalCreate()
{
    m_pChemicalCreate = new C2DA("ChemicalCreate", FALSE);
    if (m_pChemicalCreate == NULL || !m_pChemicalCreate->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00613470 GOG 0x00612DD0 Xbox 0x000AAA10
BOOL CTwoDimArrays::Load2DArrays_SwoopUpgrade()
{
    m_pSwoopUpgrade = new C2DA("SwoopUpgrade", FALSE);
    if (m_pSwoopUpgrade == NULL || !m_pSwoopUpgrade->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00613510 GOG 0x00612E70 Xbox 0x000AAA70
BOOL CTwoDimArrays::Load2DArrays_Music()
{
    m_pMusic = new C2DA("MusicTable", FALSE);
    if (m_pMusic == NULL || !m_pMusic->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006135B0 GOG 0x00612F10 Xbox 0x000AAAD0
BOOL CTwoDimArrays::Load2DArrays_AlienVO()
{
    m_pAlienVO = new C2DA("AlienVO", FALSE);
    if (m_pAlienVO == NULL || !m_pAlienVO->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00613650 GOG 0x00612FB0 Xbox 0x000AAB30
BOOL CTwoDimArrays::Load2DArrays_Emotion()
{
    m_pEmotion = new C2DA("Emotion", FALSE);
    if (m_pEmotion == NULL || !m_pEmotion->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006136F0 GOG 0x00613050 Xbox 0x000AAB90
BOOL CTwoDimArrays::Load2DArrays_AutoBalance()
{
    m_pAutoBalance = new C2DA("AutoBalance", FALSE);
    if (m_pAutoBalance == NULL || !m_pAutoBalance->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00613790 GOG 0x006130F0 Xbox 0x000AABF0
BOOL CTwoDimArrays::Load2DArrays_AIScripts()
{
    m_pAIScripts = new C2DA("aiscripts", FALSE);
    if (m_pAIScripts == NULL || !m_pAIScripts->Load2DArray())
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x00613830 GOG 0x00613190 Xbox 0x000AD690
BOOL CTwoDimArrays::LoadIPRPCostTables()
{
    BOOL bClientLoad;
    C2DA* pTable = new C2DA("IPRP_COSTTABLE", FALSE);

    if (pTable != NULL && pTable->Load2DArray())
    {
        int nTableCount = pTable->m_nNumRows;
        m_nNumIPRPCostTables = nTableCount;

        CExoString sResRef;
        m_ppIPRPCostTables = new C2DA*[m_nNumIPRPCostTables];

        for (int i = 0; i < m_nNumIPRPCostTables; i++)
        {
            m_ppIPRPCostTables[i] = NULL;
            bClientLoad = TRUE;
            if (g_nClientServerMode == CLIENT_SERVER_MODE_CLIENT)
            {
                pTable->GetINTEntry(i, "ClientLoad", &bClientLoad);
                if (!bClientLoad)
                {
                    continue;
                }
            }
            {
                CExoString sColumn("Name");
                pTable->GetCExoStringEntry(i, sColumn, &sResRef);
            }

            m_ppIPRPCostTables[i] = new C2DA(sResRef.CStr(), FALSE);
            if (!m_ppIPRPCostTables[i]->Load2DArray())
            {
                delete pTable;
                return FALSE;
            }
        }

        delete pTable;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00613A40 GOG 0x006133A0 Xbox 0x000AAC50
BOOL CTwoDimArrays::UnLoadIPRPCostTables()
{
    if (m_ppIPRPCostTables != NULL)
    {
        for (int i = 0; i < m_nNumIPRPCostTables; i++)
        {
            if (m_ppIPRPCostTables[i] != NULL)
            {
                m_ppIPRPCostTables[i]->Unload2DArray();
                delete m_ppIPRPCostTables[i];
                m_ppIPRPCostTables[i] = NULL;
            }
        }
        delete[] m_ppIPRPCostTables;
        m_ppIPRPCostTables = NULL;
    }
    return TRUE;
}
// PC 0x00613AA0 GOG 0x00613400 Xbox 0x000AACB0
C2DA* CTwoDimArrays::GetIPRPCostTable(unsigned char nTable)
{
    C2DA* pResult = NULL;

    if (nTable < m_nNumIPRPCostTables)
    {
        if (m_ppIPRPCostTables != NULL)
        {
            pResult = m_ppIPRPCostTables[nTable];
#ifndef _XBOX
            EXOXBOXASSERT(pResult);
#endif
        }
    }
#ifdef _XBOX
    EXOXBOXASSERT(pResult);
#endif
    return pResult;
}
// PC 0x00613AC0 GOG 0x00613420 Xbox 0x000AD820
BOOL CTwoDimArrays::LoadIPRPParamTables()
{
    C2DA* pTable = new C2DA("IPRP_PARAMTABLE", FALSE);

    if (pTable != NULL && pTable->Load2DArray())
    {
        int nTableCount = pTable->m_nNumRows;
        m_nIPRPParamTableCount = nTableCount;

        CExoString sResRef;
        m_ppIPRPParamTables = new C2DA*[m_nIPRPParamTableCount];

        for (int i = 0; i < m_nIPRPParamTableCount; i++)
        {
            m_ppIPRPParamTables[i] = NULL;

            pTable->GetCExoStringEntry(i, "TableResRef", &sResRef);

            m_ppIPRPParamTables[i] = new C2DA(sResRef.CStr(), FALSE);
            if (!m_ppIPRPParamTables[i]->Load2DArray())
            {
                delete pTable;
                return FALSE;
            }
        }

        delete pTable;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00613C90 GOG 0x006135F0 Xbox 0x000AACE0
BOOL CTwoDimArrays::UnLoadIPRPParamTables()
{
    if (m_ppIPRPParamTables != NULL)
    {
        for (int i = 0; i < m_nIPRPParamTableCount; i++)
        {
            if (m_ppIPRPParamTables[i] != NULL)
            {
                m_ppIPRPParamTables[i]->Unload2DArray();
                delete m_ppIPRPParamTables[i];
                m_ppIPRPParamTables[i] = NULL;
            }
        }
        delete[] m_ppIPRPParamTables;
        m_ppIPRPParamTables = NULL;
    }
    return TRUE;
}
// PC 0x00613D00 GOG 0x00613660 Xbox 0x000AAD50
C2DA* CTwoDimArrays::GetIPRPParamTable(unsigned char nTable)
{
    C2DA* pResult = NULL;

    if (nTable < m_nIPRPParamTableCount)
    {
        if (m_ppIPRPParamTables != NULL)
        {
            pResult = m_ppIPRPParamTables[nTable];
#ifndef _XBOX
            EXOXBOXASSERT(pResult);
#endif
        }
    }
#ifdef _XBOX
    EXOXBOXASSERT(pResult);
#endif
    return pResult;
}
// PC 0x00613D20 GOG 0x00614830 Xbox 0x000AD980
BOOL CTwoDimArrays::Load2DArrays()
{
    LoadIPRPCostTables();
    LoadIPRPParamTables();
    if (!Load2DArrays_Appearance())
        return FALSE;
    if (!Load2DArrays_Gender())
        return FALSE;
    if (!Load2DArrays_SurfaceMaterial())
        return FALSE;
    if (!Load2DArrays_VisualEffect())
        return FALSE;
    if (!Load2DArrays_PersistentVisualEffect())
        return FALSE;
    if (!Load2DArrays_CreatureSpeed())
        return FALSE;
    if (!Load2DArrays_DoorTypes())
        return FALSE;
    if (!Load2DArrays_GenericDoors())
        return FALSE;
    if (!Load2DArrays_Placeables())
        return FALSE;
    if (Load2DArrays_AreaTransition() == 0)
        return FALSE;
    if (Load2DArrays_IPRPMelee() == 0)
        return FALSE;
    if (Load2DArrays_ItemPropDef() == 0)
        return FALSE;
    if (Load2DArrays_Portrait() == 0)
        return FALSE;
    if (Load2DArrays_IPRPDamage() == 0)
        return FALSE;
    if (Load2DArrays_Traps() == 0)
        return FALSE;
    if (Load2DArrays_LightColor() == 0)
        return FALSE;

    if (g_nClientServerMode != CLIENT_SERVER_MODE_SERVER)
    {
        if (Load2DArrays_Cursor() == 0)
            return FALSE;
        if (Load2DArrays_AmbientMusic() == 0)
            return FALSE;
        if (Load2DArrays_AmbientSound() == 0)
            return FALSE;
        if (!Load2DArrays_FootstepSounds())
            return FALSE;
        if (!Load2DArrays_AppearanceSounds())
            return FALSE;
        if (!Load2DArrays_WeaponSounds())
            return FALSE;
        if (Load2DArrays_AmmunitionTypes() == 0)
            return FALSE;
#ifndef _XBOX
        if (Load2DArrays_Keymap() == 0)
            return FALSE;
        if (Load2DArrays_BindableKey() == 0)
            return FALSE;
#endif
        if (!Load2DArrays_PlaceableSounds())
            return FALSE;
        if (Load2DArrays_CameraStyle() == 0)
            return FALSE;
        if (Load2DArrays_Tutorial() == 0)
            return FALSE;
        if (Load2DArrays_DifficultyOptions() == 0)
            return FALSE;
        if (Load2DArrays_Gamma() == 0)
            return FALSE;
        if (!Load2DArrays_AIScripts())
            return FALSE;
    }

    if (g_nClientServerMode != CLIENT_SERVER_MODE_CLIENT)
    {
        if (Load2DArrays_StateScripts() == 0)
            return FALSE;
        if (Load2DArrays_Poison() == 0)
            return FALSE;
        if (Load2DArrays_Disease() == 0)
            return FALSE;
        if (Load2DArrays_RepAdjustments() == 0)
            return FALSE;
        if (Load2DArrays_FractionalCR() == 0)
            return FALSE;
        if (Load2DArrays_EncounterDifficulty() == 0)
            return FALSE;
        if (Load2DArrays_ExcitedDuration() == 0)
            return FALSE;
        if (!Load2DArrays_Regeneration())
            return FALSE;
        if (Load2DArrays_XpBase() == 0)
            return FALSE;
        if (Load2DArrays_IPRPMonsterDamage() == 0)
            return FALSE;
        if (Load2DArrays_IPRPBonusCost() == 0)
            return FALSE;
        if (Load2DArrays_IPRPSRCost() == 0)
            return FALSE;
        if (Load2DArrays_IPRPNeg5Cost() == 0)
            return FALSE;
        if (Load2DArrays_Ranges() == 0)
            return FALSE;
        if (Load2DArrays_OnHit() == 0)
            return FALSE;
        if (Load2DArrays_OnHitDuration() == 0)
            return FALSE;
        if (Load2DArrays_DamageHitVisual() == 0)
            return FALSE;
        if (!Load2DArrays_Animations())
            return FALSE;
        if (Load2DArrays_BodyBag() == 0)
            return FALSE;
        if (!Load2DArrays_ForceAdjust())
            return FALSE;
        if (Load2DArrays_GameEffects() == 0)
            return FALSE;
        if (Load2DArrays_Repute() == 0)
            return FALSE;
        if (Load2DArrays_WeaponDischarge() == 0)
            return FALSE;
        if (Load2DArrays_DroidDischarge() == 0)
            return FALSE;
        if (Load2DArrays_PlotXP() == 0)
            return FALSE;
        if (Load2DArrays_CombatAnimations() == 0)
            return FALSE;
        if (!Load2DArrays_DialogAnimations())
            return FALSE;
        if (Load2DArrays_NPC() == 0)
            return FALSE;
        if (Load2DArrays_Spells() == 0)
            return FALSE;
        if (Load2DArrays_Feat() == 0)
            return FALSE;
        if (Load2DArrays_Formations() == 0)
            return FALSE;
        if (Load2DArrays_GrenadeSound() == 0)
            return FALSE;
        if (Load2DArrays_Planetary() == 0)
            return FALSE;
        if (Load2DArrays_FeedBackText() == 0)
            return FALSE;
        if (Load2DArrays_ForceShields() == 0)
            return FALSE;
        if (Load2DArrays_Heads() == 0)
            return FALSE;
        if (Load2DArrays_ItemValues() == 0)
            return FALSE;
        if (Load2DArrays_VideoEffects() == 0)
            return FALSE;
        if (Load2DArrays_Movies() == 0)
            return FALSE;
        if (!Load2DArrays_EffectIcon())
            return FALSE;
        if (!Load2DArrays_RemoveFXOnDeath())
            return FALSE;
#ifndef _XBOX
        if (!Load2DArrays_TexPacks())
            return FALSE;
#endif
        if (!Load2DArrays_Subrace())
            return FALSE;
        if (!Load2DArrays_IPRPPC())
            return FALSE;
        if (!Load2DArrays_Influence())
            return FALSE;
        if (!Load2DArrays_ItemCreate())
            return FALSE;
        if (!Load2DArrays_ChemicalCreate())
            return FALSE;
        if (!Load2DArrays_SwoopUpgrade())
            return FALSE;
        if (!Load2DArrays_Music())
            return FALSE;
        if (!Load2DArrays_AlienVO())
            return FALSE;
        if (!Load2DArrays_Emotion())
            return FALSE;
        if (!Load2DArrays_AutoBalance())
            return FALSE;
    }

    return TRUE;
}
// PC 0x00614210 GOG 0x00613D00 Xbox 0x000ACBB0
BOOL CTwoDimArrays::UnLoad2DArrays()
{
    UnLoadIPRPCostTables();
    UnLoadIPRPParamTables();
    if (m_pAppearance != NULL)
    {
        m_pAppearance->Unload2DArray();
        delete m_pAppearance;
        m_pAppearance = NULL;
    }
    if (m_pGender != NULL)
    {
        m_pGender->Unload2DArray();
        delete m_pGender;
        m_pGender = NULL;
    }
    if (m_pSurfaceMaterial != NULL)
    {
        m_pSurfaceMaterial->Unload2DArray();
        delete m_pSurfaceMaterial;
        m_pSurfaceMaterial = NULL;
    }
    if (m_pVisualEffect != NULL)
    {
        m_pVisualEffect->Unload2DArray();
        delete m_pVisualEffect;
        m_pVisualEffect = NULL;
    }
    if (m_pVisualEffectsPersistent != NULL)
    {
        m_pVisualEffectsPersistent->Unload2DArray();
        delete m_pVisualEffectsPersistent;
        m_pVisualEffectsPersistent = NULL;
    }
    if (m_pCreatureSpeed != NULL)
    {
        m_pCreatureSpeed->Unload2DArray();
        delete m_pCreatureSpeed;
        m_pCreatureSpeed = NULL;
    }
    if (m_pDoorTypes != NULL)
    {
        m_pDoorTypes->Unload2DArray();
        delete m_pDoorTypes;
        m_pDoorTypes = NULL;
    }
    if (m_pGenericDoors != NULL)
    {
        m_pGenericDoors->Unload2DArray();
        delete m_pGenericDoors;
        m_pGenericDoors = NULL;
    }
    if (m_pPlaceables != NULL)
    {
        m_pPlaceables->Unload2DArray();
        delete m_pPlaceables;
        m_pPlaceables = NULL;
    }
    if (m_pAreaTransition != NULL)
    {
        m_pAreaTransition->Unload2DArray();
        delete m_pAreaTransition;
        m_pAreaTransition = NULL;
    }
    if (m_pIPRPMelee != NULL)
    {
        m_pIPRPMelee->Unload2DArray();
        delete m_pIPRPMelee;
        m_pIPRPMelee = NULL;
    }
    if (m_pItemPropDef != NULL)
    {
        m_pItemPropDef->Unload2DArray();
        delete m_pItemPropDef;
        m_pItemPropDef = NULL;
    }
    if (m_pPortrait != NULL)
    {
        m_pPortrait->Unload2DArray();
        delete m_pPortrait;
        m_pPortrait = NULL;
    }
    if (m_pIPRPDamage != NULL)
    {
        m_pIPRPDamage->Unload2DArray();
        delete m_pIPRPDamage;
        m_pIPRPDamage = NULL;
    }
    if (m_pTraps != NULL)
    {
        m_pTraps->Unload2DArray();
        delete m_pTraps;
        m_pTraps = NULL;
    }
    if (m_pLightColor != NULL)
    {
        m_pLightColor->Unload2DArray();
        delete m_pLightColor;
        m_pLightColor = NULL;
    }
    if (m_pCursor != NULL)
    {
        m_pCursor->Unload2DArray();
        delete m_pCursor;
        m_pCursor = NULL;
    }
    if (m_pAmbientMusic != NULL)
    {
        m_pAmbientMusic->Unload2DArray();
        delete m_pAmbientMusic;
        m_pAmbientMusic = NULL;
    }
    if (m_pAmbientSound != NULL)
    {
        m_pAmbientSound->Unload2DArray();
        delete m_pAmbientSound;
        m_pAmbientSound = NULL;
    }
    if (m_pFootstepSounds != NULL)
    {
        m_pFootstepSounds->Unload2DArray();
        delete m_pFootstepSounds;
        m_pFootstepSounds = NULL;
    }
    if (m_pAppearanceSounds != NULL)
    {
        m_pAppearanceSounds->Unload2DArray();
        delete m_pAppearanceSounds;
        m_pAppearanceSounds = NULL;
    }
    if (m_pWeaponSounds != NULL)
    {
        m_pWeaponSounds->Unload2DArray();
        delete m_pWeaponSounds;
        m_pWeaponSounds = NULL;
    }
    if (m_pAmmunitionTypes != NULL)
    {
        m_pAmmunitionTypes->Unload2DArray();
        delete m_pAmmunitionTypes;
        m_pAmmunitionTypes = NULL;
    }
#ifndef _XBOX
    if (m_pKeymap != NULL)
    {
        m_pKeymap->Unload2DArray();
        delete m_pKeymap;
        m_pKeymap = NULL;
    }
    if (m_pBindableKey != NULL)
    {
        m_pBindableKey->Unload2DArray();
        delete m_pBindableKey;
        m_pBindableKey = NULL;
    }
#endif
    if (m_pPlaceableSounds != NULL)
    {
        m_pPlaceableSounds->Unload2DArray();
        delete m_pPlaceableSounds;
        m_pPlaceableSounds = NULL;
    }
    if (m_pCameraStyle != NULL)
    {
        m_pCameraStyle->Unload2DArray();
        delete m_pCameraStyle;
        m_pCameraStyle = NULL;
    }
    if (m_pTutorial != NULL)
    {
        m_pTutorial->Unload2DArray();
        delete m_pTutorial;
        m_pTutorial = NULL;
    }
    if (m_pDifficultyOptions != NULL)
    {
        m_pDifficultyOptions->Unload2DArray();
        delete m_pDifficultyOptions;
        m_pDifficultyOptions = NULL;
    }
    if (m_pGamma != NULL)
    {
        m_pGamma->Unload2DArray();
        delete m_pGamma;
        m_pGamma = NULL;
    }
    if (m_pStateScripts != NULL)
    {
        m_pStateScripts->Unload2DArray();
        delete m_pStateScripts;
        m_pStateScripts = NULL;
    }
    if (m_pPoison != NULL)
    {
        m_pPoison->Unload2DArray();
        delete m_pPoison;
        m_pPoison = NULL;
    }
    if (m_pDisease != NULL)
    {
        m_pDisease->Unload2DArray();
        delete m_pDisease;
        m_pDisease = NULL;
    }
    if (m_pRepAdjustments != NULL)
    {
        m_pRepAdjustments->Unload2DArray();
        delete m_pRepAdjustments;
        m_pRepAdjustments = NULL;
    }
    if (m_pFractionalCR != NULL)
    {
        m_pFractionalCR->Unload2DArray();
        delete m_pFractionalCR;
        m_pFractionalCR = NULL;
    }
    if (m_pEncounterDifficulty != NULL)
    {
        m_pEncounterDifficulty->Unload2DArray();
        delete m_pEncounterDifficulty;
        m_pEncounterDifficulty = NULL;
    }
    if (m_pExcitedDuration != NULL)
    {
        m_pExcitedDuration->Unload2DArray();
        delete m_pExcitedDuration;
        m_pExcitedDuration = NULL;
    }
    if (m_pRegeneration != NULL)
    {
        m_pRegeneration->Unload2DArray();
        delete m_pRegeneration;
        m_pRegeneration = NULL;
    }
    if (m_pXpBase != NULL)
    {
        m_pXpBase->Unload2DArray();
        delete m_pXpBase;
        m_pXpBase = NULL;
    }
    if (m_pIPRPMonsterDamage != NULL)
    {
        m_pIPRPMonsterDamage->Unload2DArray();
        delete m_pIPRPMonsterDamage;
        m_pIPRPMonsterDamage = NULL;
    }
    if (m_pIPRPBonusCost != NULL)
    {
        m_pIPRPBonusCost->Unload2DArray();
        delete m_pIPRPBonusCost;
        m_pIPRPBonusCost = NULL;
    }
    if (m_pIPRPSRCost != NULL)
    {
        m_pIPRPSRCost->Unload2DArray();
        delete m_pIPRPSRCost;
        m_pIPRPSRCost = NULL;
    }
    if (m_pIPRPNeg5Cost != NULL)
    {
        m_pIPRPNeg5Cost->Unload2DArray();
        delete m_pIPRPNeg5Cost;
        m_pIPRPNeg5Cost = NULL;
    }
    if (m_pRanges != NULL)
    {
        m_pRanges->Unload2DArray();
        delete m_pRanges;
        m_pRanges = NULL;
    }
    if (m_pOnHit != NULL)
    {
        m_pOnHit->Unload2DArray();
        delete m_pOnHit;
        m_pOnHit = NULL;
    }
    if (m_pOnHitDuration != NULL)
    {
        m_pOnHitDuration->Unload2DArray();
        delete m_pOnHitDuration;
        m_pOnHitDuration = NULL;
    }
    if (m_pDamageHitVisual != NULL)
    {
        m_pDamageHitVisual->Unload2DArray();
        delete m_pDamageHitVisual;
        m_pDamageHitVisual = NULL;
    }
    if (m_pAnimations != NULL)
    {
        m_pAnimations->Unload2DArray();
        delete m_pAnimations;
        m_pAnimations = NULL;
    }
    if (m_pBodyBag != NULL)
    {
        m_pBodyBag->Unload2DArray();
        delete m_pBodyBag;
        m_pBodyBag = NULL;
    }
    if (m_pForcePointAdjust != NULL)
    {
        m_pForcePointAdjust->Unload2DArray();
        delete m_pForcePointAdjust;
        m_pForcePointAdjust = NULL;
    }
    if (m_pGameEffects != NULL)
    {
        m_pGameEffects->Unload2DArray();
        delete m_pGameEffects;
        m_pGameEffects = NULL;
    }
    if (m_pRepute != NULL)
    {
        m_pRepute->Unload2DArray();
        delete m_pRepute;
        m_pRepute = NULL;
    }
    if (m_pWeaponDischarge != NULL)
    {
        m_pWeaponDischarge->Unload2DArray();
        delete m_pWeaponDischarge;
        m_pWeaponDischarge = NULL;
    }
    if (m_pDroidDischarge != NULL)
    {
        m_pDroidDischarge->Unload2DArray();
        delete m_pDroidDischarge;
        m_pDroidDischarge = NULL;
    }
    if (m_pPlotXP != NULL)
    {
        m_pPlotXP->Unload2DArray();
        delete m_pPlotXP;
        m_pPlotXP = NULL;
    }
    if (m_pCombatAnimations != NULL)
    {
        m_pCombatAnimations->Unload2DArray();
        delete m_pCombatAnimations;
        m_pCombatAnimations = NULL;
    }
    if (m_pDialogAnimations != NULL)
    {
        m_pDialogAnimations->Unload2DArray();
        delete m_pDialogAnimations;
        m_pDialogAnimations = NULL;
    }
    if (m_pNPC != NULL)
    {
        m_pNPC->Unload2DArray();
        delete m_pNPC;
        m_pNPC = NULL;
    }
    if (m_pSpells != NULL)
    {
        m_pSpells->Unload2DArray();
        delete m_pSpells;
        m_pSpells = NULL;
    }
    if (m_pFeat != NULL)
    {
        m_pFeat->Unload2DArray();
        delete m_pFeat;
        m_pFeat = NULL;
    }
    if (m_pFormations != NULL)
    {
        m_pFormations->Unload2DArray();
        delete m_pFormations;
        m_pFormations = NULL;
    }
    if (m_pGrenadeSound != NULL)
    {
        m_pGrenadeSound->Unload2DArray();
        delete m_pGrenadeSound;
        m_pGrenadeSound = NULL;
    }
    if (m_pJournal != NULL)
    {
        m_pJournal->Unload2DArray();
        delete m_pJournal;
        m_pJournal = NULL;
    }
    if (m_pFeedBackText != NULL)
    {
        m_pFeedBackText->Unload2DArray();
        delete m_pFeedBackText;
        m_pFeedBackText = NULL;
    }
    if (m_pForceShields != NULL)
    {
        m_pForceShields->Unload2DArray();
        delete m_pForceShields;
        m_pForceShields = NULL;
    }
    if (m_pHeads != NULL)
    {
        m_pHeads->Unload2DArray();
        delete m_pHeads;
        m_pHeads = NULL;
    }
    if (m_pItemValues != NULL)
    {
        m_pItemValues->Unload2DArray();
        delete m_pItemValues;
        m_pItemValues = NULL;
    }
    if (m_pVideoEffects != NULL)
    {
        m_pVideoEffects->Unload2DArray();
        delete m_pVideoEffects;
        m_pVideoEffects = NULL;
    }
    if (m_pMovies2DA != NULL)
    {
        m_pMovies2DA->Unload2DArray();
        delete m_pMovies2DA;
        m_pMovies2DA = NULL;
    }
    if (m_pEffectIcon != NULL)
    {
        m_pEffectIcon->Unload2DArray();
        delete m_pEffectIcon;
        m_pEffectIcon = NULL;
    }
    if (m_pRemoveFXOnDeath != NULL)
    {
        m_pRemoveFXOnDeath->Unload2DArray();
        delete m_pRemoveFXOnDeath;
        m_pRemoveFXOnDeath = NULL;
    }
#ifndef _XBOX
    if (m_pTexPacks != NULL)
    {
        m_pTexPacks->Unload2DArray();
        delete m_pTexPacks;
        m_pTexPacks = NULL;
    }
#endif
    if (m_pSubrace != NULL)
    {
        m_pSubrace->Unload2DArray();
        delete m_pSubrace;
        m_pSubrace = NULL;
    }
    if (m_pIPRPPC != NULL)
    {
        m_pIPRPPC->Unload2DArray();
        delete m_pIPRPPC;
        m_pIPRPPC = NULL;
    }
    if (m_pInfluence != NULL)
    {
        m_pInfluence->Unload2DArray();
        delete m_pInfluence;
        m_pInfluence = NULL;
    }
    if (m_pItemCreate != NULL)
    {
        m_pItemCreate->Unload2DArray();
        delete m_pItemCreate;
        m_pItemCreate = NULL;
    }
    if (m_pChemicalCreate != NULL)
    {
        m_pChemicalCreate->Unload2DArray();
        delete m_pChemicalCreate;
        m_pChemicalCreate = NULL;
    }
    if (m_pSwoopUpgrade != NULL)
    {
        m_pSwoopUpgrade->Unload2DArray();
        delete m_pSwoopUpgrade;
        m_pSwoopUpgrade = NULL;
    }
    if (m_pMusic != NULL)
    {
        m_pMusic->Unload2DArray();
        delete m_pMusic;
        m_pMusic = NULL;
    }
    if (m_pAlienVO != NULL)
    {
        m_pAlienVO->Unload2DArray();
        delete m_pAlienVO;
        m_pAlienVO = NULL;
    }
    if (m_pEmotion != NULL)
    {
        m_pEmotion->Unload2DArray();
        delete m_pEmotion;
        m_pEmotion = NULL;
    }
    if (m_pAutoBalance != NULL)
    {
        m_pAutoBalance->Unload2DArray();
        delete m_pAutoBalance;
        m_pAutoBalance = NULL;
    }
#ifdef _XBOX
    if (m_pMinGlobalRim != NULL)
    {
        m_pMinGlobalRim->Unload2DArray();
        delete m_pMinGlobalRim;
        m_pMinGlobalRim = NULL;
    }
#endif
    if (m_pAIScripts != NULL)
    {
        m_pAIScripts->Unload2DArray();
        delete m_pAIScripts;
        m_pAIScripts = NULL;
    }
    return TRUE;
}
