#include <windows.h>
#include "exobase.h"
#include "exoinput.h"
#include "aurora.h"
#include "swgui.h"
#include "swminigame.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "guiingame.h"
#include "nwcobject.h"
#include "nwccreature.h"
#include "nwccreaturestats.h"
#include "nwcitem.h"
#include "nwcarea.h"
#include "nwcmodule.h"
#include "nwcsoundobject.h"
#include "swcroom.h"
#include "swparty.h"
#include "swbehaviorcamera.h"
#include "swmain.h"

const int CExoSound::CEXOSOUND_MODE_GENERIC = 0;
const int CExoSound::CEXOSOUND_MODE_PAUSE_ALL = 3;
float DriveWalkThreshold = 0.6f;
BOOL g_bDisableSound = TRUE;
BOOL g_bEnableAurPostString = FALSE;
BOOL g_bLeftMouseDown = FALSE;
BOOL g_bLogConversations = FALSE;
BOOL g_bMouseCameraRotateToggle = FALSE;
BOOL g_bShiftActionState = FALSE;
BOOL g_bShowIndicator = FALSE;
int g_nJournalSortType = 0;
int g_nSetMovieFrameRate = 0;
OBJECT_ID LockRenderDev = 0;

void CClientExoApp::AddFloatyText(OBJECT_ID, unsigned char, int)
{
}

BOOL CClientExoApp::AddMoveToModuleMovie(CExoString const&)
{
    return FALSE;
}

BOOL CClientExoApp::AddMovieToMovieQueue(CExoString const&, int)
{
    return FALSE;
}

void CClientExoApp::AttachPlayerGameObjectToArea()
{
}

void CClientExoApp::BarkString(OBJECT_ID, CExoString const&, CResRef const&, BOOL)
{
}

void CClientExoApp::ChangeCharacter(int, BOOL)
{
}

BOOL CClientExoApp::ChangeCharacterToNextLivingPartyMember(BOOL, BOOL, unsigned char)
{
    return FALSE;
}

void CClientExoApp::ClearEnemySighted()
{
}

void CClientExoApp::DisableInput()
{
}

void CClientExoApp::DisableVideoEffect()
{
}

void CClientExoApp::EnableVideoEffect(int)
{
}

CSWCArea* CClientExoApp::GetAreaByGameObjectID(OBJECT_ID)
{
    return NULL;
}

int CClientExoApp::GetAreaNotReadyToDisplay()
{
    return 0;
}

BOOL CClientExoApp::GetAutoPaused()
{
    return FALSE;
}

BOOL CClientExoApp::GetCanSendDialog(OBJECT_ID, OBJECT_ID, CSWSDialog*)
{
    return FALSE;
}

int CClientExoApp::GetClientLanguage()
{
    return 0;
}

int CClientExoApp::GetClientMeleeAnimation(OBJECT_ID, OBJECT_ID, unsigned short, int, BOOL, int)
{
    return 0;
}

CClientOptions* CClientExoApp::GetClientOptions()
{
    static char s_null[sizeof(CClientOptions)];
    return (CClientOptions*)s_null;
}

int CClientExoApp::GetClientRangedAnimation(OBJECT_ID, int, BOOL, int)
{
    return 0;
}

CSWCCreature* CClientExoApp::GetCreatureByGameObjectID(OBJECT_ID)
{
    return NULL;
}

BOOL CClientExoApp::GetCreditSequenceInProgress()
{
    return FALSE;
}

CExoString CClientExoApp::GetGUIString(unsigned long)
{
    return CExoString();
}

CSWCObject* CClientExoApp::GetGameObject(OBJECT_ID)
{
    return NULL;
}

CGameObjectArray* CClientExoApp::GetGameObjectArray()
{
    return NULL;
}

int CClientExoApp::GetGameOver()
{
    return 0;
}

unsigned char CClientExoApp::GetGamePlayHint()
{
    return 0;
}

CGuiInGame* CClientExoApp::GetInGameGui()
{
    static char s_null[sizeof(CGuiInGame)];
    return (CGuiInGame*)s_null;
}

CSWCItem* CClientExoApp::GetItemByGameObjectID(OBJECT_ID)
{
    return NULL;
}

int CClientExoApp::GetLastTarget()
{
    return 0;
}

CExoString& CClientExoApp::GetLiveContentName(int)
{
    static CExoString s_null;
    return s_null;
}

CExoString CClientExoApp::GetLoadMusicByModuleName(CExoString const&)
{
    return CExoString();
}

unsigned char CClientExoApp::GetLoadStep(int)
{
    return 0;
}

int CClientExoApp::GetLoadingSaveGame()
{
    return 0;
}

CSWMiniGameObjectArray* CClientExoApp::GetMGOArray()
{
    return NULL;
}

CSWMiniGame* CClientExoApp::GetMiniGame()
{
    return NULL;
}

CSWCModule* CClientExoApp::GetModule()
{
    return NULL;
}

BOOL CClientExoApp::GetModuleResourceLoaded(unsigned char)
{
    return FALSE;
}

CExoArrayList<CExoString>* CClientExoApp::GetMoveToModuleMovies()
{
    return NULL;
}

int CClientExoApp::GetNextLoadScreenHintSTRREF(CExoString const&, unsigned char)
{
    return 0;
}

BOOL CClientExoApp::GetPausedByCombat()
{
    return FALSE;
}

int CClientExoApp::GetPazaakResults(int*, int*)
{
    return 0;
}

OBJECT_ID CClientExoApp::GetPlayerCreatureId()
{
    return 0;
}

CSWGuiManager* CClientExoApp::GetSWGuiManager()
{
    return NULL;
}

CSWParty* CClientExoApp::GetSWParty()
{
    static char s_null[sizeof(CSWParty)];
    return (CSWParty*)s_null;
}

CSWCSoundObject* CClientExoApp::GetSoundObjectByGameObjectID(OBJECT_ID)
{
    return NULL;
}

int CClientExoApp::GetSoundPausedByCombat()
{
    return 0;
}

unsigned char CClientExoApp::GetStoryHint()
{
    return 0;
}

CWorldTimer* CClientExoApp::GetWorldTimer()
{
    return NULL;
}

void CClientExoApp::HideLoadScreen(BOOL, BOOL)
{
}

BOOL CClientExoApp::IsMoviePlaying()
{
    return FALSE;
}

BOOL CClientExoApp::IsSoundPlayingInDialog()
{
    return FALSE;
}

BOOL CClientExoApp::PlayLoadModuleMovies()
{
    return FALSE;
}

int CClientExoApp::PlayMovie(CExoString const&, int&, BOOL, BOOL)
{
    return 0;
}

int CClientExoApp::PlayMovieQueue(int)
{
    return 0;
}

BOOL CClientExoApp::PlayRumblePattern(int)
{
    return FALSE;
}

void CClientExoApp::ResetDriveAcceleration()
{
}

void CClientExoApp::ResetModuleResourcesLoaded()
{
}

void CClientExoApp::RunDeathSequence()
{
}

OBJECT_ID CClientExoApp::ServerToClientObjectId(OBJECT_ID)
{
    return 0;
}

void CClientExoApp::SetAutoPaused(BOOL, unsigned char)
{
}

void CClientExoApp::SetCanSendDialog(BOOL)
{
}

void CClientExoApp::SetDialogModelsSent(BOOL)
{
}

void CClientExoApp::SetDialogSent(BOOL)
{
}

void CClientExoApp::SetEndGamePending(BOOL, float, BOOL)
{
}

BOOL CClientExoApp::SetGameOver(BOOL)
{
    return FALSE;
}

void CClientExoApp::SetInputActive(BOOL, BOOL)
{
}

void CClientExoApp::SetInputClass(int, BOOL)
{
}

void CClientExoApp::SetLastPartyMemberTempKilled(OBJECT_ID)
{
}

void CClientExoApp::SetLastTarget(OBJECT_ID, BOOL)
{
}

void CClientExoApp::SetLoadBarProgress(int, BOOL)
{
}

void CClientExoApp::SetLoadScreenByModuleName(CExoString const&)
{
}

void CClientExoApp::SetLoadScreenHint(unsigned long)
{
}

void CClientExoApp::SetLoadScreenHintUpdateTimer(unsigned long)
{
}

void CClientExoApp::SetLoadStep(int, unsigned char)
{
}

void CClientExoApp::SetModuleResourceLoaded(unsigned char)
{
}

void CClientExoApp::SetPauseState(unsigned char, BOOL, CExoLinkedList<OBJECT_ID>*)
{
}

void CClientExoApp::SetPausedByCombat(BOOL, unsigned char, BOOL)
{
}

int CClientExoApp::SetPlayerCreature(OBJECT_ID)
{
    return 0;
}

void CClientExoApp::ShowLoadScreen(BOOL, BOOL, BOOL)
{
}

BOOL CClientExoApp::ShowTutorialWindow(unsigned char, OBJECT_ID, OBJECT_ID, unsigned long)
{
    return FALSE;
}

void CClientExoApp::StartCreditSequence(Vector const&, CExoString const&)
{
}

void CClientExoApp::StartPazaakGame(int, CExoString const&, int, BOOL, OBJECT_ID)
{
}

int CClientExoApp::StopRumblePattern(int)
{
    return 0;
}

void CClientExoApp::StopSoundPlayingInDialog()
{
}

void CClientExoAppInternal::UpdateRumble(float)
{
}

void CExoInput::ClearEvents()
{
}

void CExoInput::EndAttemptedBind()
{
}

void CExoInput::PauseRumble()
{
}

void CExoInput::SetActive(BOOL)
{
}

void CExoInput::UnpauseRumble()
{
}

int CExoSound::Play3DOneShotSound(CResRef const&, Vector, float, unsigned char, unsigned long, unsigned char, float, float)
{
    return 0;
}

int CExoSound::PlayOneShotSound(CResRef const&, unsigned char, unsigned long, unsigned char, float, float)
{
    return 0;
}

void CExoSound::SetMusicVolume(float, BOOL)
{
}

void CExoSound::SetSoundMode(int)
{
}

void CExoSound::StopAllOneShots()
{
}

void CGuiInGame::AddToDialogNonDependantList(CExoString const&)
{
}

void CGuiInGame::AppendToDialogBuffer(CExoString const&, CExoString const&)
{
}

void CGuiInGame::AppendToMsgBuffer(CExoString const&, unsigned long, unsigned char)
{
}

BOOL CGuiInGame::CloseDialog()
{
    return FALSE;
}

int CGuiInGame::GetCurrentEquipScreenNPC()
{
    return 0;
}

SFeedbackMessage* CGuiInGame::GetMessageBuffer()
{
    return NULL;
}

int CGuiInGame::GetMessageBufferSize()
{
    return 0;
}

BOOL CGuiInGame::GetPartyAccessPanelUp(BOOL)
{
    return FALSE;
}

CPlaceableCamera* CGuiInGame::GetPlaceableCamera(int)
{
    return NULL;
}

void CGuiInGame::GetStatusSummary(CStatusSummary&)
{
}

BOOL CGuiInGame::HandleDialogEntry(unsigned long, OBJECT_ID, OBJECT_ID, OBJECT_ID, OBJECT_ID, unsigned char, CExoString const&, unsigned long, OBJECT_ID*, unsigned short*, unsigned long, int, float, float, unsigned long, unsigned short, float, int, unsigned char, Vector const&, float, float, BOOL)
{
    return FALSE;
}

BOOL CGuiInGame::HandleDialogModels(unsigned long, unsigned long, OBJECT_ID*, CResRef*, CResRef const&, CResRef const&)
{
    return FALSE;
}

BOOL CGuiInGame::HandleDialogReplies(unsigned long, OBJECT_ID, unsigned char, CExoString*, unsigned long*, OBJECT_ID*, unsigned long*, int*, float*, float*, unsigned long*, unsigned short*, float*, int*, unsigned char*, Vector*, float*, float*, unsigned long, unsigned long, unsigned long, unsigned long*, OBJECT_ID**, unsigned short**, BOOL)
{
    return FALSE;
}

BOOL CGuiInGame::HandleDialogReplyChosen(unsigned long, unsigned long, unsigned long, CExoString const&, OBJECT_ID, unsigned char, BOOL)
{
    return FALSE;
}

BOOL CGuiInGame::HandleDialogSound(OBJECT_ID, CResRef const&)
{
    return FALSE;
}

void CGuiInGame::HideContainerGui()
{
}

BOOL CGuiInGame::InitializePlaceableCameras(int)
{
    return FALSE;
}

BOOL CGuiInGame::IsAnimationPlayingInDialog()
{
    return FALSE;
}

BOOL CGuiInGame::IsCameraDialog()
{
    return FALSE;
}

BOOL CGuiInGame::IsFadingInDialog()
{
    return FALSE;
}

BOOL CGuiInGame::IsGlobalFading()
{
    return FALSE;
}

BOOL CGuiInGame::IsOnDialogNonDependantList(CExoString const&)
{
    return FALSE;
}

void CGuiInGame::MarkNoClickEvent(unsigned long)
{
}

void CGuiInGame::RemoveGUIPopUps()
{
}

void CGuiInGame::SetCombatMessage(unsigned long)
{
}

void CGuiInGame::SetConversationType(unsigned long, unsigned char)
{
}

void CGuiInGame::SetGlobalDialogState(int)
{
}

int CGuiInGame::SetGlobalUnpauseableState(BOOL)
{
    return 0;
}

void CGuiInGame::SetLockHeadFollowInDialog(OBJECT_ID, BOOL)
{
}

void CGuiInGame::SetLockObjectOrientationInDialog(OBJECT_ID, BOOL)
{
}

void CGuiInGame::SetPlaceableCamera(int, int, Vector const&, Quaternion const&, float, float, float, float)
{
}

void CGuiInGame::SetShotFromScript(int, int)
{
}

void CGuiInGame::ShowBarkBubble(OBJECT_ID, CExoString const&, CResRef const&, BOOL)
{
}

void CGuiInGame::ShowDialogMessage()
{
}

void CGuiInGame::ShowGalaxyMapGui(int)
{
}

BOOL CGuiInGame::ShowLevelUpGUI(BOOL)
{
    return FALSE;
}

void CGuiInGame::ShowPartySelection(CExoString const&, BOOL, int, int)
{
}

void CGuiInGame::ShowStoreGui(OBJECT_ID, OBJECT_ID)
{
}

void CGuiInGame::ShowUpgradeScreen(OBJECT_ID)
{
}

void CGuiInGame::StartGlobalFade(BOOL, float, float, Vector const&)
{
}

void CGuiInGame::StopGlobalFade()
{
}

void CGuiInGame::SuppressStatusSummary(int)
{
}

void CGuiInGame::UpdateDialogLipSync()
{
}

void CGuiInGame::UpdateStatus(unsigned char, int)
{
}

void CSWCArea::AttachmentFromServerArea(CSWSArea*)
{
}

void CSWCArea::DetachFromServerArea()
{
}

CSWCRoom* CSWCArea::GetRoom(CExoString const&)
{
    return NULL;
}

BOOL CSWCArea::SetFogColor(Vector const&)
{
    return FALSE;
}

void CSWCArea::StartSounds()
{
}

int CSWCCreature::GetForceShield()
{
    return 0;
}

float CSWCCreature::GetHeadTurnHorizontal()
{
    return 0;
}

int CSWCCreature::GetPauseReadyAnimation()
{
    return 0;
}

CSWSCreature* CSWCCreature::GetServerCreature()
{
    return NULL;
}

void CSWCCreature::HideEquippedHeadItem()
{
}

void CSWCCreature::HideEquippedItems(CResRef const&, CResRef const&)
{
}

BOOL CSWCCreature::LookAt(OBJECT_ID, float)
{
    return FALSE;
}

void CSWCCreature::PlaySoundSetSound(unsigned short, BOOL)
{
}

void CSWCCreature::ResetCameraToFollow()
{
}

void CSWCCreature::SetCombatMode(BOOL)
{
}

void CSWCCreature::SetCombatState(BOOL)
{
}

int CSWCCreature::SetInParty(BOOL)
{
    return 0;
}

void CSWCCreature::SetLockOrientationToObject(OBJECT_ID, BOOL)
{
}

void CSWCCreature::SetOverrideLightsaberState(BOOL, BOOL, BOOL)
{
}

void CSWCCreature::ShowEquippedHeadItem()
{
}

void CSWCCreature::ShowEquippedItems()
{
}

CExoString CSWCCreatureStats::GetFullName()
{
    return CExoString();
}

void CSWCItem::PowerItem(BOOL, BOOL, BOOL, BOOL)
{
}

BOOL CSWCModule::IsCameraAnimated()
{
    return FALSE;
}

BOOL CSWCModule::RestoreCamera()
{
    return FALSE;
}

BOOL CSWCObject::AnimationFireAndForget(unsigned short)
{
    return FALSE;
}

void CSWCObject::AttachmentFromServerObject(CSWSObject*)
{
}

void CSWCObject::ClearAllActions()
{
}

void CSWCObject::DetachFromServerObject()
{
}

float CSWCObject::GetAnimationLength(unsigned short)
{
    return 0;
}

void CSWCObject::SetDesiredFadeState(unsigned char, BOOL, unsigned long, unsigned long)
{
}

void CSWCObject::SetFadeState(unsigned char)
{
}

void CSWCObject::SetFeedbackInfo(CExoString const&)
{
}

void CSWCRoom::PlayAnimation(unsigned short)
{
}

void CSWCSoundObject::ChangeFixedVariance(float)
{
}

void CSWCSoundObject::ChangePitchVariation(float)
{
}

void CSWCSoundObject::ChangeVolume(int)
{
}

void CSWCSoundObject::FadeAndStop(unsigned long)
{
}

void CSWCameraOnAStick::SetCameraForScreenShot()
{
}

void CSWGuiInterfaceAction::Clear()
{
}

void CSWGuiManager::Draw(float)
{
}

float CSWMGGunBank::SetBulletLifeSpan(float)
{
    return 0;
}

float CSWMGGunBank::SetBulletSpeed(float)
{
    return 0;
}

int CSWMGGunBank::SetBulletTargetType(int)
{
    return 0;
}

void CSWMGGunBank::SetGunModel(CResRef const&)
{
}

float CSWMGGunBank::SetRateOfFire(float)
{
    return 0;
}

float CSWMGTargettingGunBank::SetHorizontalSpread(float)
{
    return 0;
}

float CSWMGTargettingGunBank::SetInaccuracy(float)
{
    return 0;
}

float CSWMGTargettingGunBank::SetSensingRadius(float)
{
    return 0;
}

float CSWMGTargettingGunBank::SetVerticalSpread(float)
{
    return 0;
}

void CSWMiniGame::GetClipDist(float*, float*)
{
}

int CSWMiniGame::GetEnemy(int)
{
    return 0;
}

CSWMGObstacle* CSWMiniGame::GetObstacle(int)
{
    return NULL;
}

void CSWMiniGame::SetClipDist(float, float)
{
}

void* CSWMiniGameObject::GetLastBulletHitShooter()
{
    return NULL;
}

void* CSWMiniGameObject::GetLastFollowerHit()
{
    return NULL;
}

void CSWMiniGameObject::OnHitBullet(BOOL)
{
}

void* CSWMiniGameObjectArray::GetMiniGameObject(unsigned long, unsigned char)
{
    return NULL;
}

CSWMiniGameObject* CSWMiniGameObjectArray::GetMiniGameObjectByName(CExoString const&)
{
    return NULL;
}

float CSWMiniPlayer::SetAPS(float)
{
    return 0;
}

float CSWMiniPlayer::SetMaxSpeed(float)
{
    return 0;
}

float CSWMiniPlayer::SetMinSpeed(float)
{
    return 0;
}

Vector CSWMiniPlayer::SetOffset(Vector const&)
{
    return Vector();
}

Vector CSWMiniPlayer::SetOrigin(Vector const&)
{
    return Vector();
}

void CSWParty::ClearParty()
{
}

void CSWParty::FollowStateChanged()
{
}

CSWCCreature* CSWParty::GetCharacter(int)
{
    return NULL;
}

float CSWParty::GetFollowRange()
{
    return 0;
}

int CSWParty::GetIndex(OBJECT_ID)
{
    return 0;
}

CSWCCreature* CSWParty::GetPlayerCharacter()
{
    return NULL;
}

BOOL CSWParty::IsPartyMember(OBJECT_ID)
{
    return FALSE;
}

BOOL CSWParty::IsPartyTogether()
{
    return FALSE;
}

void CSWParty::RecaulateFollowPoint()
{
}

int CSWParty::RemoveCharacter(OBJECT_ID)
{
    return 0;
}

void CSWParty::ResetAllFollowData(Vector const&, float, BOOL)
{
}

void CSWParty::SetLeader(int)
{
}

float CSWPartyFollowDataArray::AdvancePointOnPath(float, int, Vector const&, int, Vector const&, int, Vector&, int&)
{
    return 0;
}

CSWPartyFollowData* CSWPartyFollowDataArray::GetPathData(int)
{
    return NULL;
}

BOOL CSWPartyFollowDataArray::GetPointBackFromStart(float, Vector&, int&, int)
{
    return FALSE;
}

void CSWPartyFollowDataArray::ProcessPoint(Vector const&, float, float)
{
}

void CSWPartyMemberData::SetCombatMessage(unsigned long)
{
}

void CSWTrackFollower::AdjustHitPoints(int)
{
}

CSWMGTargettingGunBank* CSWTrackFollower::GetGunBank(int)
{
    return NULL;
}

int CSWTrackFollower::GetLastObstacleHit()
{
    return 0;
}

Vector CSWTrackFollower::GetPosition()
{
    return Vector();
}

int CSWTrackFollower::GetSoundFrequency(int)
{
    return 0;
}

BOOL CSWTrackFollower::GetSoundFrequencyIsRandom(int)
{
    return FALSE;
}

int CSWTrackFollower::GetSoundVolume(int)
{
    return 0;
}

void CSWTrackFollower::OnDamage(BOOL)
{
}

void CSWTrackFollower::OnDeath(BOOL)
{
}

void CSWTrackFollower::OnHitObstacle(BOOL)
{
}

int CSWTrackFollower::SetHitPoints(int)
{
    return 0;
}

float CSWTrackFollower::SetInvincibility(float)
{
    return 0;
}

int CSWTrackFollower::SetMaxHitPoints(int)
{
    return 0;
}

void CSWTrackFollower::SetSoundFrequency(int, int)
{
}

void CSWTrackFollower::SetSoundFrequencyIsRandom(int, BOOL)
{
}

void CSWTrackFollower::SetSoundVolume(int, int)
{
}

float CSWTrackFollower::SetSpeed(float)
{
    return 0;
}

float CSWTrackFollower::SetSphereRadius(float)
{
    return 0;
}

int AurAddDrawableSquare(float*, unsigned long)
{
    return 0;
}

void AurDisableSpeedBlur()
{
}

void AurEnableSpeedBlur()
{
}

void AurRemoveDrawableSquare(unsigned long)
{
}

void AurSetSpeedBlurRatio(float)
{
}

char* SetFramesPerSecond(char*)
{
    return NULL;
}
