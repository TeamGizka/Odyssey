#include "twodimarrays.h"
#include "twodimarray.h"
// PC 0x005BFB60  Xbox 0x0011A1A0
CTwoDimArrays::CTwoDimArrays()
{
    m_pAppearance = NULL;
    m_pGender = NULL;
    m_pSurfaceMaterial = NULL;
    m_pStateScripts = NULL;
    m_pVisualEffect = NULL;
    m_pAreaTransition = NULL;
    m_pTraps = NULL;
    m_pVisualEffectsPersistent = NULL;
    m_pCreatureSpeed = NULL;
    m_pPoison = NULL;
    m_pDisease = NULL;
    m_pLightColor = NULL;
    m_pRepAdjustments = NULL;
    m_pFractionalCR = NULL;
    m_pEncounterDifficulty = NULL;
    m_pDoorTypes = NULL;
    m_pGenericDoors = NULL;
    m_pPlaceables = NULL;
    m_pExcitedDuration = NULL;
    m_pRegeneration = NULL;
    m_pCursor = NULL;
    m_pIPRPMelee = NULL;
    m_pIPRPMonsterDamage = NULL;
    m_pIPRPDamage = NULL;
    m_pIPRPBonusCost = NULL;
    m_pIPRPSRCost = NULL;
    m_pIPRPNeg5Cost = NULL;
    m_pXpBase = NULL;
    m_pRanges = NULL;
    m_pItemPropDef = NULL;
    m_ppIPRPCostTables = NULL;
    m_nNumIPRPCostTables = 0;
    m_ppIPRPParamTables = NULL;
    m_nIPRPParamTableCount = 0;
    m_pAmbientMusic = NULL;
    m_pAmbientSound = NULL;
    m_pFootstepSounds = NULL;
    m_pAppearanceSounds = NULL;
    m_pWeaponSounds = NULL;
    m_pAmmunitionTypes = NULL;
#ifndef _XBOX
    m_pKeymap = NULL;
#endif
    m_pOnHit = NULL;
    m_pOnHitDuration = NULL;
    m_pDamageHitVisual = NULL;
    m_pPlaceableSounds = NULL;
    m_pBodyBag = NULL;
    m_pPortrait = NULL;
    m_pCameraStyle = NULL;
    m_pRepute = NULL;
    m_pWeaponDischarge = NULL;
    m_pDroidDischarge = NULL;
    m_pPlotXP = NULL;
    m_pAnimations = NULL;
    m_pCombatAnimations = NULL;
    m_pDialogAnimations = NULL;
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
    m_pDifficultyOptions = NULL;
    m_pGamma = NULL;
    m_pTutorial = NULL;
    m_pMovies2DA = NULL;
    m_pEffectIcon = NULL;
    m_pRemoveFXOnDeath = NULL;
#ifdef _XBOX
    m_pMinGlobalRim = NULL;
#else
    m_pTexPacks = NULL;
#endif
    return;
}
// PC 0x005BFCC0  Xbox 0x0011A2F0
CTwoDimArrays::~CTwoDimArrays()
{
    if (m_pRemoveFXOnDeath != 0)
    {
        delete m_pRemoveFXOnDeath;
    }
    m_pRemoveFXOnDeath = 0;
    if (m_pEffectIcon != 0)
    {
        delete m_pEffectIcon;
    }
    m_pEffectIcon = 0;
    if (m_pAppearance != 0)
    {
        delete m_pAppearance;
    }
    m_pAppearance = 0;
    if (m_pGender != 0)
    {
        delete m_pGender;
    }
    m_pGender = 0;
    if (m_pSurfaceMaterial != 0)
    {
        delete m_pSurfaceMaterial;
    }
    m_pSurfaceMaterial = 0;
    if (m_pStateScripts != 0)
    {
        delete m_pStateScripts;
    }
    m_pStateScripts = 0;
    if (m_pVisualEffect != 0)
    {
        delete m_pVisualEffect;
    }
    m_pVisualEffect = 0;
    if (m_pAreaTransition != 0)
    {
        delete m_pAreaTransition;
    }
    m_pAreaTransition = 0;
    if (m_pTraps != 0)
    {
        delete m_pTraps;
    }
    m_pTraps = 0;
    if (m_pVisualEffectsPersistent != 0)
    {
        delete m_pVisualEffectsPersistent;
    }
    m_pVisualEffectsPersistent = 0;
    if (m_pCreatureSpeed != 0)
    {
        delete m_pCreatureSpeed;
    }
    m_pCreatureSpeed = 0;
    if (m_pDoorTypes != 0)
    {
        delete m_pDoorTypes;
    }
    m_pDoorTypes = 0;
    if (m_pPlaceables != 0)
    {
        delete m_pPlaceables;
    }
    m_pPlaceables = 0;
    if (m_pGenericDoors != 0)
    {
        delete m_pGenericDoors;
    }
    m_pGenericDoors = 0;
    if (m_pPoison != 0)
    {
        delete m_pPoison;
    }
    m_pPoison = 0;
    if (m_pDisease != 0)
    {
        delete m_pDisease;
    }
    m_pDisease = 0;
    if (m_pRepAdjustments != 0)
    {
        delete m_pRepAdjustments;
    }
    m_pRepAdjustments = 0;
    if (m_pFractionalCR != 0)
    {
        delete m_pFractionalCR;
    }
    m_pFractionalCR = 0;
    if (m_pEncounterDifficulty != 0)
    {
        delete m_pEncounterDifficulty;
    }
    m_pEncounterDifficulty = 0;
    if (m_pExcitedDuration != 0)
    {
        delete m_pExcitedDuration;
    }
    m_pExcitedDuration = 0;
    if (m_pRegeneration != 0)
    {
        delete m_pRegeneration;
    }
    m_pRegeneration = 0;
    if (m_pLightColor != 0)
    {
        delete m_pLightColor;
    }
    m_pLightColor = 0;
    if (m_pIPRPMelee != 0)
    {
        delete m_pIPRPMelee;
    }
    m_pIPRPMelee = 0;
    if (m_pXpBase != 0)
    {
        delete m_pXpBase;
    }
    m_pXpBase = 0;
    if (m_pCursor != 0)
    {
        delete m_pCursor;
    }
    m_pCursor = 0;
    if (m_pIPRPMonsterDamage != 0)
    {
        delete m_pIPRPMonsterDamage;
    }
    m_pIPRPMonsterDamage = 0;
    if (m_pIPRPDamage != 0)
    {
        delete m_pIPRPDamage;
    }
    m_pIPRPDamage = 0;
    if (m_pIPRPBonusCost != 0)
    {
        delete m_pIPRPBonusCost;
    }
    m_pIPRPBonusCost = 0;
    if (m_pIPRPSRCost != 0)
    {
        delete m_pIPRPSRCost;
    }
    m_pIPRPSRCost = 0;
    if (m_pIPRPNeg5Cost != 0)
    {
        delete m_pIPRPNeg5Cost;
    }
    m_pIPRPNeg5Cost = 0;
    if (m_pRanges != 0)
    {
        delete m_pRanges;
    }
    m_pRanges = 0;
    if (m_pItemPropDef != 0)
    {
        delete m_pItemPropDef;
    }
    m_pItemPropDef = 0;
    delete[] m_ppIPRPCostTables;
    m_ppIPRPCostTables = 0;
    m_nNumIPRPCostTables = 0;
    delete[] m_ppIPRPParamTables;
    m_ppIPRPParamTables = 0;
    m_nIPRPParamTableCount = 0;
    if (m_pAmbientMusic != 0)
    {
        delete m_pAmbientMusic;
    }
    m_pAmbientMusic = 0;
    if (m_pAmbientSound != 0)
    {
        delete m_pAmbientSound;
    }
    m_pAmbientSound = 0;
    if (m_pFootstepSounds != 0)
    {
        delete m_pFootstepSounds;
    }
    m_pFootstepSounds = 0;
    if (m_pAppearanceSounds != 0)
    {
        delete m_pAppearanceSounds;
    }
    m_pAppearanceSounds = 0;
    if (m_pWeaponSounds != 0)
    {
        delete m_pWeaponSounds;
    }
    m_pWeaponSounds = 0;
    if (m_pAmmunitionTypes != 0)
    {
        delete m_pAmmunitionTypes;
    }
    m_pAmmunitionTypes = 0;
#ifndef _XBOX
    if (m_pKeymap != 0)
    {
        delete m_pKeymap;
    }
    m_pKeymap = 0;
    if (m_pBindableKey != 0)
    {
        delete m_pBindableKey;
    }
    m_pBindableKey = 0;
#endif
    if (m_pOnHit != 0)
    {
        delete m_pOnHit;
    }
    m_pOnHit = 0;
    if (m_pOnHitDuration != 0)
    {
        delete m_pOnHitDuration;
    }
    m_pOnHitDuration = 0;
    if (m_pDamageHitVisual != 0)
    {
        delete m_pDamageHitVisual;
    }
    m_pDamageHitVisual = 0;
    if (m_pPlaceableSounds != 0)
    {
        delete m_pPlaceableSounds;
    }
    m_pPlaceableSounds = 0;
    if (m_pBodyBag != 0)
    {
        delete m_pBodyBag;
    }
    m_pBodyBag = 0;
    if (m_pPortrait != 0)
    {
        delete m_pPortrait;
    }
    m_pPortrait = 0;
    if (m_pForcePointAdjust != 0)
    {
        delete m_pForcePointAdjust;
    }
    m_pForcePointAdjust = 0;
    if (m_pGameEffects != 0)
    {
        delete m_pGameEffects;
    }
    m_pGameEffects = 0;
    if (m_pCameraStyle != 0)
    {
        delete m_pCameraStyle;
    }
    m_pCameraStyle = 0;
    if (m_pRepute != 0)
    {
        delete m_pRepute;
    }
    m_pRepute = 0;
    if (m_pWeaponDischarge != 0)
    {
        delete m_pWeaponDischarge;
    }
    m_pWeaponDischarge = 0;
    if (m_pDroidDischarge != 0)
    {
        delete m_pDroidDischarge;
    }
    m_pDroidDischarge = 0;
    if (m_pPlotXP != 0)
    {
        delete m_pPlotXP;
    }
    m_pPlotXP = 0;
    if (m_pAnimations != 0)
    {
        delete m_pAnimations;
    }
    m_pAnimations = 0;
    if (m_pCombatAnimations != 0)
    {
        delete m_pCombatAnimations;
    }
    m_pCombatAnimations = 0;
    if (m_pDialogAnimations != 0)
    {
        delete m_pDialogAnimations;
    }
    m_pDialogAnimations = 0;
    if (m_pNPC != 0)
    {
        delete m_pNPC;
    }
    m_pNPC = 0;
    if (m_pSpells != 0)
    {
        delete m_pSpells;
    }
    m_pSpells = 0;
    if (m_pFeat != 0)
    {
        delete m_pFeat;
    }
    m_pFeat = 0;
    if (m_pFormations != 0)
    {
        delete m_pFormations;
    }
    m_pFormations = 0;
    if (m_pGrenadeSound != 0)
    {
        delete m_pGrenadeSound;
    }
    m_pGrenadeSound = 0;
    if (m_pJournal != 0)
    {
        delete m_pJournal;
    }
    m_pJournal = 0;
    if (m_pFeedBackText != 0)
    {
        delete m_pFeedBackText;
    }
    m_pFeedBackText = 0;
    if (m_pForceShields != 0)
    {
        delete m_pForceShields;
    }
    m_pForceShields = 0;
    if (m_pHeads != 0)
    {
        delete m_pHeads;
    }
    m_pHeads = 0;
    if (m_pItemValues != 0)
    {
        delete m_pItemValues;
    }
    m_pItemValues = 0;
    if (m_pVideoEffects != 0)
    {
        delete m_pVideoEffects;
    }
    m_pVideoEffects = 0;
    if (m_pTutorial != 0)
    {
        delete m_pTutorial;
    }
    m_pTutorial = 0;
#ifndef _XBOX
    if (m_pDifficultyOptions != 0)
    {
        delete m_pDifficultyOptions;
    }
    m_pDifficultyOptions = 0;
    if (m_pGamma != 0)
    {
        delete m_pGamma;
    }
    m_pGamma = 0;
#endif
    if (m_pMovies2DA != 0)
    {
        delete m_pMovies2DA;
    }
    m_pMovies2DA = 0;
#ifndef _XBOX
    if (m_pTexPacks != 0)
    {
        delete m_pTexPacks;
    }
    m_pTexPacks = 0;
#else
    if (m_pMinGlobalRim != 0)
    {
        delete m_pMinGlobalRim;
    }
    m_pMinGlobalRim = 0;
#endif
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
int CTwoDimArrays::COL2DA_REGENERATION_HEALTHREGEN = -1;
int CTwoDimArrays::COL2DA_REGENERATION_FORCEREGEN = -1;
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
BOOL CTwoDimArrays::Load2DArrays_Appearance()  // PC 0x005C0270
{
    m_pAppearance = new C2DA("Appearance", FALSE);
    if (m_pAppearance == NULL || !m_pAppearance->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_APPEARANCETABLE_ABORTONPARRY =
        m_pAppearance->GetColumnIndex("ABORTONPARRY");
    {
        CExoString sColumn("BACKUPHEAD");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_BACKUPHEAD = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("CameraHeightOffset");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_CAMERAHEIGHTOFFSET = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("CAMERASPACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_CAMERASPACE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("CREPERSPACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_CREPERSPACE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DisableInjuredAnim");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DISABLEINJUREDANIM = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DRIVEACCl");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEACCl = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DriveAnimRun");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEANIMRUN = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DriveAnimWalk");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEANIMWALK = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DriveMaxSpeed");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_DRIVEMAXSPEED = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("ENVMAP");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_ENVMAP = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("FootstepType");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_FOOTSTEPTYPE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("HEAD_ARC_H");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEAD_ARC_H = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("HEAD_ARC_V");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEAD_ARC_V = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("HEADBONE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEADBONE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("HEADTRACK");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEADTRACK = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("HEIGHT");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HEIGHT = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("HITRADIUS");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HITRADIUS = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("hitdist");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_HITDIST = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("GROUNDTILT");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_GROUNDTILT = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("MODELTYPE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_MODELTYPE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("NORMALHEAD");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_NORMALHEAD = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("PERSPACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_PERSPACE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("RACE");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_RACE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("RUNDIST");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_RUNDIST = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("SIZECATEGORY");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_SIZECATEGORY = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("SoundAppType");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_SOUNDAPPTYPE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("WALKDIST");
        C2DA* p2DA = m_pAppearance;
        COL2DA_APPEARANCETABLE_WALKDIST = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C08F0
BOOL CTwoDimArrays::Load2DArrays_AppearanceSounds()
{
    m_pAppearanceSounds = new C2DA("AppearanceSndSet", FALSE);
    if (m_pAppearanceSounds == NULL || !m_pAppearanceSounds->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_APPEARANCESOUNDS_ARMORTYPE =
        m_pAppearanceSounds->GetColumnIndex("ArmorType");
    {
        CExoString sColumn("FallDirt");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLDIRT = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("FallHard");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLHARD = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("FallMetal");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLMETAL = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("FallWater");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_FALLWATER = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Weapon");
        C2DA* p2DA = m_pAppearanceSounds;
        COL2DA_APPEARANCESOUNDS_WEAPON = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C0AE0
BOOL CTwoDimArrays::Load2DArrays_Gender()
{
    m_pGender = new C2DA("GENDER", FALSE);
    if (m_pGender == NULL || !m_pGender->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_GENDER_GENDER = m_pGender->GetColumnIndex("GENDER");
    return TRUE;
}
// PC 0x005C0BB0
BOOL CTwoDimArrays::Load2DArrays_SurfaceMaterial()
{
    m_pSurfaceMaterial = new C2DA("SURFACEMAT", FALSE);
    if (m_pSurfaceMaterial == NULL || !m_pSurfaceMaterial->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_SURFACEMATERIAL_NAME = m_pSurfaceMaterial->GetColumnIndex("Name");
    return TRUE;
}
// PC 0x005C0C80
BOOL CTwoDimArrays::Load2DArrays_VisualEffect()
{
    m_pVisualEffect = new C2DA("visualeffects", FALSE);
    if (m_pVisualEffect == NULL || !m_pVisualEffect->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_VISUALEFFECT_IMP_HEADCON_NODE =
        m_pVisualEffect->GetColumnIndex("Imp_HeadCon_Node");
    {
        CExoString sColumn("Imp_Impact_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_IMPACT_NODE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Imp_Root_H_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_H_NODE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Imp_Root_L_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_L_NODE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Imp_Root_M_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_M_NODE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Imp_Root_S_Node");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_IMP_ROOT_S_NODE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("LowQuality");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_LOWQUALITY = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("OrientWithGround");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_ORIENTWITHGROUND = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("ShakeDelay");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SHAKEDELAY = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("ShakeDuration");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SHAKEDURATION = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("ShakeType");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SHAKETYPE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("SoundDuration");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SOUNDDURATION = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("SoundImpact");
        C2DA* p2DA = m_pVisualEffect;
        COL2DA_VISUALEFFECT_SOUNDIMPACT = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C1010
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
    {
        CExoString sColumn("OrientWithGround");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_ORIENTWITHGROUND = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("SHAPE");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_SHAPE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("RADIUS");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_RADIUS = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("WIDTH");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_WIDTH = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("LENGTH");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_LENGTH = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("MODELMIN01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODELMIN01 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("MODEL01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODEL01 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("MODELMIN02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODELMIN02 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("MODEL02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODEL02 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("MODELMIN03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODELMIN03 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("MODEL03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_MODEL03 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("NUMACT01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_NUMACT01 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("NUMACT02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_NUMACT02 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("NUMACT03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_NUMACT03 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DURATION01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_DURATION01 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DURATION02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_DURATION02 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("DURATION03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_DURATION03 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("EDGEWGHT01");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT01 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("EDGEWGHT02");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT02 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("EDGEWGHT03");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_EDGEWGHT03 = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("SoundOneShot");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOT = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("SoundOneShotPercentage");
        C2DA* p2DA = m_pVisualEffectsPersistent;
        COL2DA_PERSISTENTVISUALEFFECT_SOUNDONESHOTPERCENTAGE =
            p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C1580
BOOL CTwoDimArrays::Load2DArrays_CreatureSpeed()
{
    m_pCreatureSpeed = new C2DA("CreatureSpeed", FALSE);
    if (m_pCreatureSpeed == NULL || !m_pCreatureSpeed->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_CREATURESPEED_RUNRATE = m_pCreatureSpeed->GetColumnIndex("RUNRATE");
    {
        CExoString sColumn("WALKRATE");
        C2DA* p2DA = m_pCreatureSpeed;
        COL2DA_CREATURESPEED_WALKRATE = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C1690
BOOL CTwoDimArrays::Load2DArrays_DoorTypes()
{
    m_pDoorTypes = new C2DA("DoorTypes", FALSE);
    if (m_pDoorTypes == NULL || !m_pDoorTypes->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_DOORTYPES_SOUNDAPPTYPE =
        m_pDoorTypes->GetColumnIndex("SoundAppType");
    return TRUE;
}
// PC 0x005C1760
BOOL CTwoDimArrays::Load2DArrays_GenericDoors()
{
    m_pGenericDoors = new C2DA("GenericDoors", FALSE);
    if (m_pGenericDoors == NULL || !m_pGenericDoors->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_GENERICDOORS_SOUNDAPPTYPE =
        m_pGenericDoors->GetColumnIndex("SoundAppType");
    return TRUE;
}
// PC 0x005C1830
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
    {
        CExoString sColumn("StrRef");
        C2DA* p2DA = m_pPlaceables;
        COL2DA_PLACEABLES_STRREF = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("IgnoreStaticHitcheck");
        C2DA* p2DA = m_pPlaceables;
        COL2DA_PLACEABLES_IGNORESTATICHITCHECK = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C1980
BOOL CTwoDimArrays::Load2DArrays_PlaceableSounds()
{
    m_pPlaceableSounds = new C2DA("placeableobjsnds", FALSE);
    if (m_pPlaceableSounds == NULL || !m_pPlaceableSounds->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_PLACEABLESOUNDS_ARMORTYPE =
        m_pPlaceableSounds->GetColumnIndex("ArmorType");
    {
        CExoString sColumn("Locked");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_LOCKED = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Opened");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_OPENED = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Closed");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_CLOSED = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Destroyed");
        C2DA* p2DA = m_pPlaceableSounds;
        COL2DA_PLACEABLESOUNDS_DESTROYED = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C1B40
BOOL CTwoDimArrays::Load2DArrays_AreaTransition()
{
    m_pAreaTransition = new C2DA("Loadscreens", FALSE);
    return m_pAreaTransition != NULL && m_pAreaTransition->Load2DArray();
}
// PC 0x005C1BE0
BOOL CTwoDimArrays::Load2DArrays_IPRPMelee()
{
    m_pIPRPMelee = new C2DA("IPRP_MeleeCost", FALSE);
    return m_pIPRPMelee != NULL && m_pIPRPMelee->Load2DArray();
}
// PC 0x005C1C80
BOOL CTwoDimArrays::Load2DArrays_ItemPropDef()
{
    m_pItemPropDef = new C2DA("ItemPropDef", FALSE);
    return m_pItemPropDef != NULL && m_pItemPropDef->Load2DArray();
}
// PC 0x005C1D20
BOOL CTwoDimArrays::Load2DArrays_Portrait()
{
    m_pPortrait = new C2DA("Portraits", FALSE);
    return m_pPortrait != NULL && m_pPortrait->Load2DArray();
}
// PC 0x005C1DC0
BOOL CTwoDimArrays::Load2DArrays_IPRPDamage()
{
    m_pIPRPDamage = new C2DA("IPRP_DAMAGECOST", FALSE);
    return m_pIPRPDamage != NULL && m_pIPRPDamage->Load2DArray();
}
// PC 0x005C1E60
BOOL CTwoDimArrays::Load2DArrays_Traps()
{
    m_pTraps = new C2DA("Traps", FALSE);
    return m_pTraps != NULL && m_pTraps->Load2DArray();
}
// PC 0x005C1F00
BOOL CTwoDimArrays::Load2DArrays_LightColor()
{
    m_pLightColor = new C2DA("LightColor", FALSE);
    return m_pLightColor != NULL && m_pLightColor->Load2DArray();
}
// PC 0x005C1FA0
BOOL CTwoDimArrays::Load2DArrays_Cursor()
{
    m_pCursor = new C2DA("cursors", FALSE);
    return m_pCursor != NULL && m_pCursor->Load2DArray();
}
// PC 0x005C2040
BOOL CTwoDimArrays::Load2DArrays_AmbientMusic()
{
    m_pAmbientMusic = new C2DA("AmbientMusic", FALSE);
    return m_pAmbientMusic != NULL && m_pAmbientMusic->Load2DArray();
}
// PC 0x005C20E0
BOOL CTwoDimArrays::Load2DArrays_AmbientSound()
{
    m_pAmbientSound = new C2DA("AmbientSound", FALSE);
    return m_pAmbientSound != NULL && m_pAmbientSound->Load2DArray();
}
// PC 0x005C2180
BOOL CTwoDimArrays::Load2DArrays_FootstepSounds()
{
    m_pFootstepSounds = new C2DA("FootstepSounds", FALSE);
    if (m_pFootstepSounds == NULL || !m_pFootstepSounds->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_FOOTSTEPSOUNDS_PITCHOFFSET =
        m_pFootstepSounds->GetColumnIndex("PitchOffset");
    {
        CExoString sColumn("Rolling");
        C2DA* p2DA = m_pFootstepSounds;
        COL2DA_FOOTSTEPSOUNDS_ROLLING = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C2290
BOOL CTwoDimArrays::Load2DArrays_WeaponSounds()
{
    m_pWeaponSounds = new C2DA("WeaponSounds", FALSE);
    if (m_pWeaponSounds == NULL || !m_pWeaponSounds->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_WEAPONSOUNDS_PITCHOFFSET =
        m_pWeaponSounds->GetColumnIndex("PitchOffset");
    return TRUE;
}
// PC 0x005C2360
BOOL CTwoDimArrays::Load2DArrays_AmmunitionTypes()
{
    m_pAmmunitionTypes = new C2DA("AmmunitionTypes", FALSE);
    return m_pAmmunitionTypes != NULL && m_pAmmunitionTypes->Load2DArray();
}

#ifndef _XBOX
BOOL CTwoDimArrays::Load2DArrays_Keymap()  // PC 0x005C2400
{
    m_pKeymap = new C2DA("keymap", FALSE);
    return m_pKeymap != NULL && m_pKeymap->Load2DArray();
}
// PC 0x005C24A0
BOOL CTwoDimArrays::Load2DArrays_BindableKey()
{
    m_pBindableKey = new C2DA("BindableKeys", FALSE);
    return m_pBindableKey != NULL && m_pBindableKey->Load2DArray();
}
#endif
// PC 0x005C2540
BOOL CTwoDimArrays::Load2DArrays_CameraStyle()
{
    m_pCameraStyle = new C2DA("CameraStyle", FALSE);
    return m_pCameraStyle != NULL && m_pCameraStyle->Load2DArray();
}
// PC 0x005C25E0
BOOL CTwoDimArrays::Load2DArrays_Tutorial()
{
    m_pTutorial = new C2DA("tutorial", FALSE);
    return m_pTutorial != NULL && m_pTutorial->Load2DArray();
}
// PC 0x005C2680
BOOL CTwoDimArrays::Load2DArrays_DifficultyOptions()
{
    m_pDifficultyOptions = new C2DA("difficultyopt", FALSE);
    return m_pDifficultyOptions != NULL &&
           m_pDifficultyOptions->Load2DArray();
}
// PC 0x005C2720
BOOL CTwoDimArrays::Load2DArrays_Gamma()
{
    m_pGamma = new C2DA("gamma", FALSE);
    return m_pGamma != NULL && m_pGamma->Load2DArray();
}
// PC 0x005C27C0
BOOL CTwoDimArrays::Load2DArrays_StateScripts()
{
    m_pStateScripts = new C2DA("StateScripts", FALSE);
    return m_pStateScripts != NULL && m_pStateScripts->Load2DArray();
}
// PC 0x005C2860
BOOL CTwoDimArrays::Load2DArrays_Poison()
{
    m_pPoison = new C2DA("poison", FALSE);
    return m_pPoison != NULL && m_pPoison->Load2DArray();
}
// PC 0x005C2900
BOOL CTwoDimArrays::Load2DArrays_Disease()
{
    m_pDisease = new C2DA("disease", FALSE);
    return m_pDisease != NULL && m_pDisease->Load2DArray();
}
// PC 0x005C29A0
BOOL CTwoDimArrays::Load2DArrays_RepAdjustments()
{
    m_pRepAdjustments = new C2DA("RepAdjust", FALSE);
    return m_pRepAdjustments != NULL && m_pRepAdjustments->Load2DArray();
}
// PC 0x005C2A40
BOOL CTwoDimArrays::Load2DArrays_FractionalCR()
{
    m_pFractionalCR = new C2DA("FractionalCR", FALSE);
    return m_pFractionalCR != NULL && m_pFractionalCR->Load2DArray();
}
// PC 0x005C2AE0
BOOL CTwoDimArrays::Load2DArrays_EncounterDifficulty()
{
    m_pEncounterDifficulty = new C2DA("EncDifficulty", FALSE);
    return m_pEncounterDifficulty != NULL &&
           m_pEncounterDifficulty->Load2DArray();
}
// PC 0x005C2B80
BOOL CTwoDimArrays::Load2DArrays_ExcitedDuration()
{
    m_pExcitedDuration = new C2DA("ExcitedDuration", FALSE);
    return m_pExcitedDuration != NULL && m_pExcitedDuration->Load2DArray();
}
// PC 0x005C2C20
BOOL CTwoDimArrays::Load2DArrays_Regeneration()
{
    m_pRegeneration = new C2DA("Regeneration", FALSE);
    if (m_pRegeneration == NULL || !m_pRegeneration->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_REGENERATION_FORCEREGEN =
        m_pRegeneration->GetColumnIndex("ForceRegen");
    {
        CExoString sColumn("HealthRegen");
        C2DA* p2DA = m_pRegeneration;
        COL2DA_REGENERATION_HEALTHREGEN = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C2D40
BOOL CTwoDimArrays::Load2DArrays_XpBase()
{
    m_pXpBase = new C2DA("XPTable", FALSE);
    return m_pXpBase != NULL && m_pXpBase->Load2DArray();
}
// PC 0x005C2DE0
BOOL CTwoDimArrays::Load2DArrays_IPRPMonsterDamage()
{
    m_pIPRPMonsterDamage = new C2DA("IPRP_MONSTCOST", FALSE);
    return m_pIPRPMonsterDamage != NULL &&
           m_pIPRPMonsterDamage->Load2DArray();
}
// PC 0x005C2E80
BOOL CTwoDimArrays::Load2DArrays_IPRPBonusCost()
{
    m_pIPRPBonusCost = new C2DA("IPRP_BONUSCOST", FALSE);
    return m_pIPRPBonusCost != NULL && m_pIPRPBonusCost->Load2DArray();
}
// PC 0x005C2F20
BOOL CTwoDimArrays::Load2DArrays_IPRPSRCost()
{
    m_pIPRPSRCost = new C2DA("IPRP_SRCOST", FALSE);
    return m_pIPRPSRCost != NULL && m_pIPRPSRCost->Load2DArray();
}
// PC 0x005C2FC0
BOOL CTwoDimArrays::Load2DArrays_IPRPNeg5Cost()
{
    m_pIPRPNeg5Cost = new C2DA("IPRP_NEG5COST", FALSE);
    return m_pIPRPNeg5Cost != NULL && m_pIPRPNeg5Cost->Load2DArray();
}
// PC 0x005C3060
BOOL CTwoDimArrays::Load2DArrays_Ranges()
{
    m_pRanges = new C2DA("Ranges", FALSE);
    return m_pRanges != NULL && m_pRanges->Load2DArray();
}
// PC 0x005C3100
BOOL CTwoDimArrays::Load2DArrays_OnHit()
{
    m_pOnHit = new C2DA("IPRP_ONHIT", FALSE);
    return m_pOnHit != NULL && m_pOnHit->Load2DArray();
}
// PC 0x005C31A0
BOOL CTwoDimArrays::Load2DArrays_OnHitDuration()
{
    m_pOnHitDuration = new C2DA("IPRP_ONHITDUR", FALSE);
    return m_pOnHitDuration != NULL && m_pOnHitDuration->Load2DArray();
}
// PC 0x005C3240
BOOL CTwoDimArrays::Load2DArrays_DamageHitVisual()
{
    m_pDamageHitVisual = new C2DA("DamageHitVisual", FALSE);
    return m_pDamageHitVisual != NULL && m_pDamageHitVisual->Load2DArray();
}
// PC 0x005C32E0
BOOL CTwoDimArrays::Load2DArrays_Animations()
{
    m_pAnimations = new C2DA("Animations", FALSE);
    if (m_pAnimations == NULL || !m_pAnimations->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_ANIMATIONS_ATTACK = m_pAnimations->GetColumnIndex("Attack");
    {
        CExoString sColumn("Damage");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_DAMAGE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Dialog");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_DIALOG = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Dodge");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_DODGE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("FireForget");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_FIREFORGET = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("HideEquippedItems");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_HIDEEQUIPPEDITEMS = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Looping");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_LOOPING = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Name");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_NAME = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Overlay");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_OVERLAY = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Parry");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_PARRY = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Pause");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_PAUSE = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Running");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_RUNNING = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Stationary");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_STATIONARY = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Walking");
        C2DA* p2DA = m_pAnimations;
        COL2DA_ANIMATIONS_WALKING = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C3670
BOOL CTwoDimArrays::Load2DArrays_BodyBag()
{
    m_pBodyBag = new C2DA("bodybag", FALSE);
    return m_pBodyBag != NULL && m_pBodyBag->Load2DArray();
}
// PC 0x005C3710
BOOL CTwoDimArrays::Load2DArrays_ForceAdjust()
{
    m_pForcePointAdjust = new C2DA("ForceAdjust", FALSE);
    if (m_pForcePointAdjust == NULL || !m_pForcePointAdjust->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_FORCEADJUST_EVILCOST = m_pForcePointAdjust->GetColumnIndex("EvilCost");
    {
        CExoString sColumn("GoodCost");
        C2DA* p2DA = m_pForcePointAdjust;
        COL2DA_FORCEADJUST_GOODCOST = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C3830
BOOL CTwoDimArrays::Load2DArrays_GameEffects()
{
    m_pGameEffects = new C2DA("GameEffects", FALSE);
    return m_pGameEffects != NULL && m_pGameEffects->Load2DArray();
}
// PC 0x005C38D0
BOOL CTwoDimArrays::Load2DArrays_Repute()
{
    m_pRepute = new C2DA("Repute", FALSE);
    return m_pRepute != NULL && m_pRepute->Load2DArray();
}
// PC 0x005C3970
BOOL CTwoDimArrays::Load2DArrays_WeaponDischarge()
{
    m_pWeaponDischarge = new C2DA("WeaponDischarge", FALSE);
    return m_pWeaponDischarge != NULL && m_pWeaponDischarge->Load2DArray();
}
// PC 0x005C3A10
BOOL CTwoDimArrays::Load2DArrays_DroidDischarge()
{
    m_pDroidDischarge = new C2DA("DroidDischarge", FALSE);
    return m_pDroidDischarge != NULL && m_pDroidDischarge->Load2DArray();
}
// PC 0x005C3AB0
BOOL CTwoDimArrays::Load2DArrays_PlotXP()
{
    m_pPlotXP = new C2DA("Plot", FALSE);
    return m_pPlotXP != NULL && m_pPlotXP->Load2DArray();
}
// PC 0x005C3B50
BOOL CTwoDimArrays::Load2DArrays_CombatAnimations()
{
    m_pCombatAnimations = new C2DA("CombatAnimations", FALSE);
    return m_pCombatAnimations != NULL && m_pCombatAnimations->Load2DArray();
}
// PC 0x005C3BF0
BOOL CTwoDimArrays::Load2DArrays_DialogAnimations()
{
    m_pDialogAnimations = new C2DA("DialogAnimations", FALSE);
    if (m_pDialogAnimations == NULL || !m_pDialogAnimations->Load2DArray())
    {
        return FALSE;
    }

    COL2DA_DIALOGANIMATIONS_DIALOG =
        m_pDialogAnimations->GetColumnIndex("Dialog");
    {
        CExoString sColumn("FireForget");
        C2DA* p2DA = m_pDialogAnimations;
        COL2DA_DIALOGANIMATIONS_FIREFORGET = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Looping");
        C2DA* p2DA = m_pDialogAnimations;
        COL2DA_DIALOGANIMATIONS_LOOPING = p2DA->GetColumnIndex(sColumn);
    }
    {
        CExoString sColumn("Overlay");
        C2DA* p2DA = m_pDialogAnimations;
        COL2DA_DIALOGANIMATIONS_OVERLAY = p2DA->GetColumnIndex(sColumn);
    }
    return TRUE;
}
// PC 0x005C3D70
BOOL CTwoDimArrays::Load2DArrays_NPC()
{
    m_pNPC = new C2DA("NPC", FALSE);
    return m_pNPC != NULL && m_pNPC->Load2DArray();
}
// PC 0x005C3E10
BOOL CTwoDimArrays::Load2DArrays_Spells()
{
    m_pSpells = new C2DA("Spells", FALSE);
    return m_pSpells != NULL && m_pSpells->Load2DArray();
}
// PC 0x005C3EB0
BOOL CTwoDimArrays::Load2DArrays_Feat()
{
    m_pFeat = new C2DA("Feat", FALSE);
    return m_pFeat != NULL && m_pFeat->Load2DArray();
}
// PC 0x005C3F50
BOOL CTwoDimArrays::Load2DArrays_Formations()
{
    m_pFormations = new C2DA("Formations", FALSE);
    return m_pFormations != NULL && m_pFormations->Load2DArray();
}
// PC 0x005C3FF0
BOOL CTwoDimArrays::Load2DArrays_GrenadeSound()
{
    m_pGrenadeSound = new C2DA("GrenadeSND", FALSE);
    return m_pGrenadeSound != NULL && m_pGrenadeSound->Load2DArray();
}
// PC 0x005C4090
BOOL CTwoDimArrays::Load2DArrays_Planetary()
{
    m_pJournal = new C2DA("Planetary", FALSE);
    return m_pJournal != NULL && m_pJournal->Load2DArray();
}
// PC 0x005C4130
BOOL CTwoDimArrays::Load2DArrays_FeedBackText()
{
    m_pFeedBackText = new C2DA("FeedBackText", FALSE);
    return m_pFeedBackText != NULL && m_pFeedBackText->Load2DArray();
}
// PC 0x005C41D0
BOOL CTwoDimArrays::Load2DArrays_ForceShields()
{
    m_pForceShields = new C2DA("ForceShields", FALSE);
    return m_pForceShields != NULL && m_pForceShields->Load2DArray();
}
// PC 0x005C4270
BOOL CTwoDimArrays::Load2DArrays_Heads()
{
    m_pHeads = new C2DA("Heads", FALSE);
    return m_pHeads != NULL && m_pHeads->Load2DArray();
}
// PC 0x005C4310
BOOL CTwoDimArrays::Load2DArrays_ItemValues()
{
    m_pItemValues = new C2DA("ItemValue", FALSE);
    return m_pItemValues != NULL && m_pItemValues->Load2DArray();
}
// PC 0x005C43B0
BOOL CTwoDimArrays::Load2DArrays_VideoEffects()
{
    m_pVideoEffects = new C2DA("VideoEffects", FALSE);
    return m_pVideoEffects != NULL && m_pVideoEffects->Load2DArray();
}
// PC 0x005C4450
BOOL CTwoDimArrays::Load2DArrays_Movies()
{
    m_pMovies2DA = new C2DA("Movies", FALSE);
    return m_pMovies2DA != NULL && m_pMovies2DA->Load2DArray();
}
// PC 0x005C44F0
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
// PC 0x005C45B0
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
BOOL CTwoDimArrays::Load2DArrays_TexPacks()  // PC 0x005C4670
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
// PC 0x005C4730  Xbox 0x0011ACD0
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
// PC 0x005C4940  Xbox 0x0011A850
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
// PC 0x005C49A0  Xbox 0x0011A8B0
C2DA* CTwoDimArrays::GetIPRPCostTable(unsigned char nTable)
{
    C2DA* pResult = NULL;

    if (nTable < m_nNumIPRPCostTables)
    {
        if (m_ppIPRPCostTables != NULL)
        {
            pResult = m_ppIPRPCostTables[nTable];
        EXOXBOXASSERT(pResult);
        }
    }
    return pResult;
}
// PC 0x005C49C0  Xbox 0x0011AEE0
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
// PC 0x005C4B90  Xbox 0x0011A8E0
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
// PC 0x005C4C00  Xbox 0x0011A950
C2DA* CTwoDimArrays::GetIPRPParamTable(unsigned char nTable)
{
    C2DA* pResult = NULL;

    if (nTable < m_nIPRPParamTableCount)
    {
        if (m_ppIPRPParamTables != NULL)
        {
            pResult = m_ppIPRPParamTables[nTable];
        EXOXBOXASSERT(pResult);
        }
    }
    return pResult;
}
// PC 0x005C4C20  Xbox 0x0011B0B0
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
    }

    return TRUE;
}
// PC 0x005C5070  Xbox 0x0011A980
BOOL CTwoDimArrays::UnLoad2DArrays()
{
    UnLoadIPRPCostTables();
    UnLoadIPRPParamTables();
#ifdef _XBOX
    if (m_pMinGlobalRim != NULL)
        m_pMinGlobalRim->Unload2DArray();
#endif
    if (m_pRemoveFXOnDeath != NULL)
        m_pRemoveFXOnDeath->Unload2DArray();
    if (m_pEffectIcon != NULL)
        m_pEffectIcon->Unload2DArray();
    if (m_pAppearance != NULL)
        m_pAppearance->Unload2DArray();
    if (m_pGender != NULL)
        m_pGender->Unload2DArray();
    if (m_pSurfaceMaterial != NULL)
        m_pSurfaceMaterial->Unload2DArray();
    if (m_pStateScripts != NULL)
        m_pStateScripts->Unload2DArray();
    if (m_pVisualEffect != NULL)
        m_pVisualEffect->Unload2DArray();
    if (m_pAreaTransition != NULL)
        m_pAreaTransition->Unload2DArray();
    if (m_pTraps != NULL)
        m_pTraps->Unload2DArray();
    if (m_pVisualEffectsPersistent != NULL)
        m_pVisualEffectsPersistent->Unload2DArray();
    if (m_pCreatureSpeed != NULL)
        m_pCreatureSpeed->Unload2DArray();
    if (m_pDoorTypes != NULL)
        m_pDoorTypes->Unload2DArray();
    if (m_pPlaceables != NULL)
        m_pPlaceables->Unload2DArray();
    if (m_pGenericDoors != NULL)
        m_pGenericDoors->Unload2DArray();
    if (m_pPoison != NULL)
        m_pPoison->Unload2DArray();
    if (m_pDisease != NULL)
        m_pDisease->Unload2DArray();
    if (m_pRepAdjustments != NULL)
        m_pRepAdjustments->Unload2DArray();
    if (m_pFractionalCR != NULL)
        m_pFractionalCR->Unload2DArray();
    if (m_pEncounterDifficulty != NULL)
        m_pEncounterDifficulty->Unload2DArray();
    if (m_pExcitedDuration != NULL)
        m_pExcitedDuration->Unload2DArray();
    if (m_pRegeneration != NULL)
        m_pRegeneration->Unload2DArray();
    if (m_pLightColor != NULL)
        m_pLightColor->Unload2DArray();
    if (m_pIPRPMelee != NULL)
        m_pIPRPMelee->Unload2DArray();
    if (m_pItemPropDef != NULL)
        m_pItemPropDef->Unload2DArray();
    if (m_pXpBase != NULL)
        m_pXpBase->Unload2DArray();
    if (m_pCursor != NULL)
        m_pCursor->Unload2DArray();
    if (m_pIPRPMonsterDamage != NULL)
        m_pIPRPMonsterDamage->Unload2DArray();
    if (m_pIPRPDamage != NULL)
        m_pIPRPDamage->Unload2DArray();
    if (m_pIPRPBonusCost != NULL)
        m_pIPRPBonusCost->Unload2DArray();
    if (m_pIPRPSRCost != NULL)
        m_pIPRPSRCost->Unload2DArray();
    if (m_pIPRPNeg5Cost != NULL)
        m_pIPRPNeg5Cost->Unload2DArray();
    if (m_pAmbientMusic != NULL)
        m_pAmbientMusic->Unload2DArray();
    if (m_pAmbientSound != NULL)
        m_pAmbientMusic->Unload2DArray();
    if (m_pFootstepSounds != NULL)
        m_pFootstepSounds->Unload2DArray();
    if (m_pAppearanceSounds != NULL)
        m_pAppearanceSounds->Unload2DArray();
    if (m_pWeaponSounds != NULL)
        m_pWeaponSounds->Unload2DArray();
    if (m_pAmmunitionTypes != NULL)
        m_pAmmunitionTypes->Unload2DArray();
#ifndef _XBOX
    if (m_pKeymap != NULL)
        m_pKeymap->Unload2DArray();
    if (m_pBindableKey != NULL)
        m_pBindableKey->Unload2DArray();
#endif
    if (m_pOnHit != NULL)
        m_pOnHit->Unload2DArray();
    if (m_pOnHitDuration != NULL)
        m_pOnHitDuration->Unload2DArray();
    if (m_pDamageHitVisual != NULL)
        m_pDamageHitVisual->Unload2DArray();
    if (m_pPlaceableSounds != NULL)
        m_pPlaceableSounds->Unload2DArray();
    if (m_pBodyBag != NULL)
        m_pBodyBag->Unload2DArray();
    if (m_pPortrait != NULL)
        m_pPortrait->Unload2DArray();
    if (m_pCameraStyle != NULL)
        m_pCameraStyle->Unload2DArray();
    if (m_pRepute != NULL)
        m_pRepute->Unload2DArray();
    if (m_pPlotXP != NULL)
        m_pPlotXP->Unload2DArray();
    if (m_pNPC != NULL)
        m_pNPC->Unload2DArray();
    if (m_pSpells != NULL)
        m_pSpells->Unload2DArray();
    if (m_pFeat != NULL)
        m_pFeat->Unload2DArray();
    if (m_pFormations != NULL)
        m_pFormations->Unload2DArray();
    if (m_pGrenadeSound != NULL)
        m_pGrenadeSound->Unload2DArray();
    if (m_pJournal != NULL)
        m_pJournal->Unload2DArray();
    if (m_pFeedBackText != NULL)
        m_pFeedBackText->Unload2DArray();
    if (m_pItemValues != NULL)
        m_pItemValues->Unload2DArray();
    if (m_pVideoEffects != NULL)
        m_pVideoEffects->Unload2DArray();
    if (m_pTutorial != NULL)
        m_pTutorial->Unload2DArray();
    if (m_pDifficultyOptions != NULL)
        m_pDifficultyOptions->Unload2DArray();
    if (m_pGamma != NULL)
        m_pGamma->Unload2DArray();
#ifndef _XBOX
    if (m_pTexPacks != NULL)
        m_pTexPacks->Unload2DArray();
#endif
    return TRUE;
}
