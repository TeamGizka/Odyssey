#include "swminigame.h"

#include "swminigame.h"
#include "nwcanimbase.h"
#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "aurmodel.h"
#include "auremitter.h"
#include "aurscene.h"
#include "aurlightmanager.h"

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define SWMGTRACKFOLLOWER_DEBUG 0

float fInertiaScale = 1.0f;

extern float fInertiaScale;
// Dead code: not in the PC executable
void CSWTrackFollower::AttachGuns()
{
    int nModels = m_lstModels.num;
    for (int i = 0; i < nModels; i++)
    {
        AttachGuns(m_lstModels[i].m_pModel);
    }
}
// PC 0x0066C6A0  Xbox 0x000A5D20
void SetInitialHook(CAurObject* pObject, char* sEvent, void* pUserData)
{
    Vector vPosition;
    Quaternion qOrientation;
    pObject
        ->GetPart("modelhook")
        ->GetWorld(vPosition, qOrientation);
    static_cast<CSWMiniPlayer*>(pUserData)->m_vInitialHook = vPosition;
}
// PC 0x0066C720  Xbox 0x000A5DA0
int EnumGunAttachPoints(CAurPart* pPart)
{
    return strnicmp(pPart->Name(), "gunbank", 7) == 0;
}
// PC 0x0066C740  Xbox 0x000A5DC0
void CSWTrackFollower::LoadScripts(CResGFF* pGFF, CResStruct* pStruct,
                                   CResStruct& structScripts)
{
    BOOL bSuccess;

    CSWMiniGameObject::LoadScripts(pGFF, pStruct, structScripts);
    {
        CResRef resDefault("");
        SetScriptName(5, pGFF->ReadFieldCResRef(&structScripts, "OnDamage",
                                                bSuccess, resDefault));
    }
    {
        CResRef resDefault("");
        SetScriptName(6, pGFF->ReadFieldCResRef(&structScripts, "OnDeath",
                                                bSuccess, resDefault));
    }
    {
        CResRef resDefault("");
        SetScriptName(7, pGFF->ReadFieldCResRef(&structScripts, "OnFire",
                                                bSuccess, resDefault));
    }
    {
        CResRef resDefault("");
        SetScriptName(8, pGFF->ReadFieldCResRef(&structScripts, "OnHitObstacle",
                                                bSuccess, resDefault));
    }
    {
        CResRef resDefault("");
        SetScriptName(9, pGFF->ReadFieldCResRef(&structScripts, "OnTrackLoop",
                                                bSuccess, resDefault));
    }
}
// PC 0x0066C870  Xbox 0x000A5EF0
float CSWTrackFollower::SetSpeed(float fSpeed)
{
    m_fTrackSpeed = fSpeed;
    if (m_pTrack != NULL && m_bTrackPlaying)
    {
        int nAnimationFlags;
        if (m_nNumLoops == 1)
        {
            nAnimationFlags = 17;
        }
        else
        {
            nAnimationFlags = 20;
        }
        m_pTrack->PlayAnimation("track", m_fTrackSpeed / 100.0f, nAnimationFlags, 0.0f);
    }
    return m_fTrackSpeed;
}
// PC 0x0066C8D0  Xbox 0x000A5F50
float CSWTrackFollower::SetSphereRadius(float fRadius)
{
    if (fRadius >= 0.0f)
    {
        m_fSphereRadius = fRadius;
    }
    return m_fSphereRadius;
}
// PC 0x0066C900  Xbox 0x000A5F70
int CSWTrackFollower::SetHitPoints(int nHitPoints)
{
    if (nHitPoints > 0)
    {
        m_nHitPoints = nHitPoints;
    }
    return m_nHitPoints;
}
// PC 0x0066C920  Xbox 0x000A5F90
float CSWTrackFollower::SetInvincibility(float fTime)
{
    if (fTime >= 0.0f)
    {
        m_fInvincePeriod = fTime;
    }
    return m_fInvincePeriod;
}
// PC 0x0066C950  Xbox 0x000A5FB0
int CSWTrackFollower::SetMaxHitPoints(int nHitPoints)
{
    if (nHitPoints > 0)
    {
        m_nMaxHPs = nHitPoints;
    }
    return m_nMaxHPs;
}
// PC 0x0066C970  Xbox 0x000A5FD0
CResRef CSWTrackFollower::GetScriptName(int nScript)
{
    if (nScript < 0 || nScript >= 10)
    {
        return CResRef();
    }
    return m_aScripts[nScript];
}
// PC 0x0066C9C0  Xbox 0x000A6020
void CSWTrackFollower::SetScriptName(int nScript, const CResRef& resRef)
{
    if (nScript < 0 || nScript >= 10)
    {
        return;
    }
    m_aScripts[nScript] = resRef;
}
// Dead code: not in the PC executable
CExoSoundSource* CSWTrackFollower::GetSound(int nSound)
{
    if (nSound < 0 || nSound >= NUM_SOUND_SOURCES)
    {
        return NULL;
    }
    return m_apSoundSources[nSound];
}
// Dead code: not in the PC executable
CResRef CSWTrackFollower::GetSoundName(int nSound)
{
    if (nSound < SOUND_DEATH || nSound >= SOUND_COUNT)
    {
        return CResRef();
    }
    return m_aOtherSoundNames[nSound - SOUND_DEATH];
}
// PC 0x0066C9F0  Xbox 0x000A6050
int CSWTrackFollower::GetSoundVolume(int nSound)
{
    if (nSound < 0 || nSound >= 2)
    {
        return 0;
    }
    return m_aSounds[nSound].m_nFrequency;
}
// PC 0x0066CA10  Xbox 0x000A6070
void CSWTrackFollower::SetSoundFrequency(int nSound, int nFrequency)
{
    if (nSound >= 0 && nSound < 2)
    {
        m_aSounds[nSound].m_nFrequency = nFrequency;
    }
}
// PC 0x0066CA30  Xbox 0x000A6090
BOOL CSWTrackFollower::GetSoundFrequencyIsRandom(int nSound)
{
    if (nSound < 0 || nSound >= 2)
    {
        return FALSE;
    }
    return m_aSounds[nSound].m_bFrequencyIsRandom;
}
// PC 0x0066CA50  Xbox 0x000A60B0
void CSWTrackFollower::SetSoundFrequencyIsRandom(int nSound, BOOL bRandom)
{
    if (nSound >= 0 && nSound < 2)
    {
        m_aSounds[nSound].m_bFrequencyIsRandom = bRandom;
    }
}
// PC 0x0066CA70  Xbox 0x000A60D0
int CSWTrackFollower::GetSoundFrequency(int nSound)
{
    if (nSound < 0 || nSound >= 2)
    {
        return 0;
    }
    return m_aSounds[nSound].m_nVolume;
}
// PC 0x0066CA90  Xbox 0x000A60F0
void CSWTrackFollower::SetSoundVolume(int nSound, int nVolume)
{
    if (nSound >= 0 && nSound < 2)
    {
        m_aSounds[nSound].m_nVolume = nVolume;
        if (nSound < 1)
        {
            m_apSoundSources[nSound]->SetVolume(nVolume);
        }
    }
}
// PC 0x0066CAD0  Xbox 0x000A6130
CExoString CSWTrackFollower::GetName()
{
    if (m_pTrack != NULL)
    {
        return CExoString(m_pTrack->GetModelName());
    }
    return CExoString("");
}
// PC 0x0066CB10  Xbox 0x000A6180
int CSWTrackFollower::GetLastObstacleHit()
{
    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
    int nResult;

    nResult = (int)pApp->GetMGOArray()->GetMiniGameObject(m_nLastObstacleHit, SWMG_OBJECT_OBSTACLE);
    if (nResult == 0)
    {
        m_nLastObstacleHit = 255;
    }
    return nResult;
}
// PC 0x0066CB40  Xbox 0x000A61B0
void CSWMiniPlayer::KeepInTunnel(Vector& vPosition)
{
    if (m_vTunnelInfinite.m_fX != 0.0f)
    {
        if (m_pMiniGame->m_nAttachType == CSWMiniGame::ATTACH_CAMERA_HOOK)
        {
            if (vPosition.m_fX < 0.0f)
            {
                vPosition.m_fX += 360.0f;
            }
            else if (vPosition.m_fX > 359.0f)
            {
                vPosition.m_fX -= 360.0f;
            }
        }
    }
    else if (m_vTunnelPos.m_fX + m_vOrigin.m_fX < vPosition.m_fX)
    {
        vPosition.m_fX = m_vTunnelPos.m_fX + m_vOrigin.m_fX;
    }
    else if (m_vTunnelNeg.m_fX + m_vOrigin.m_fX > vPosition.m_fX)
    {
        vPosition.m_fX = m_vTunnelNeg.m_fX + m_vOrigin.m_fX;
    }

    if (m_vTunnelInfinite.m_fY != 0.0f)
    {
        if (m_pMiniGame->m_nAttachType == CSWMiniGame::ATTACH_CAMERA_HOOK)
        {
            if (vPosition.m_fY < 0.0f)
            {
                vPosition.m_fY += 360.0f;
            }
            else if (vPosition.m_fY > 359.0f)
            {
                vPosition.m_fY -= 360.0f;
            }
        }
    }
    else if (m_vTunnelPos.m_fY + m_vOrigin.m_fY < vPosition.m_fY)
    {
        vPosition.m_fY = m_vTunnelPos.m_fY + m_vOrigin.m_fY;
    }
    else if (m_vTunnelNeg.m_fY + m_vOrigin.m_fY > vPosition.m_fY)
    {
        vPosition.m_fY = m_vTunnelNeg.m_fY + m_vOrigin.m_fY;
    }

    if (m_vTunnelInfinite.m_fZ != 0.0f)
    {
        if (m_pMiniGame->m_nAttachType == CSWMiniGame::ATTACH_CAMERA_HOOK)
        {
            if (vPosition.m_fZ < 0.0f)
            {
                vPosition.m_fZ += 360.0f;
            }
            else if (vPosition.m_fZ > 359.0f)
            {
                vPosition.m_fZ -= 360.0f;
            }
        }
    }
    else if (m_vTunnelPos.m_fZ + m_vOrigin.m_fZ < vPosition.m_fZ)
    {
        vPosition.m_fZ = m_vTunnelPos.m_fZ + m_vOrigin.m_fZ;
    }
    else if (m_vTunnelNeg.m_fZ + m_vOrigin.m_fZ > vPosition.m_fZ)
    {
        vPosition.m_fZ = m_vTunnelNeg.m_fZ + m_vOrigin.m_fZ;
    }
}
// PC 0x0066CCF0  Xbox 0x000A6330
Vector CSWMiniPlayer::SetOffset(const Vector& vOffset)
{
    m_vOffset = vOffset;
    KeepInTunnel(m_vOffset);
    return m_vOffset;
}
// PC 0x0066CD30  Xbox 0x000A6370
Vector CSWMiniPlayer::DoInertia(const Vector& vPrevious,
                               const Vector& vCurrent,
                               const Quaternion& qOrientation, float fTime)
{
    Vector vPlane = m_pMiniGame->BumpPlane(qOrientation);
    Vector vVelocity = (vCurrent - vPrevious) / fTime;
    Vector vChange = m_vInertia - vVelocity;
    vChange -= (vChange * vPlane) * vPlane;
    m_vInertia = vVelocity;
    float fScale = fInertiaScale;
    return fScale * (-qOrientation * vChange);
}
// PC 0x0066CE60  Xbox 0x000A6530
void CSWMiniPlayer::AdjustPosition(int nPosition, BOOL bRelative)
{
    if (bRelative)
    {
        m_nBankPosition += nPosition;
    }
    else
    {
        if (m_nBankPosition == nPosition)
        {
            return;
        }
        m_nBankPosition = nPosition;
    }

    if (m_nBankPosition < -10)
    {
        m_nBankPosition = -10;
    }
    else if (m_nBankPosition > 10)
    {
        m_nBankPosition = 10;
    }

    char szAnimation[12];
    if (m_nBankPosition != 0)
    {
        sprintf(szAnimation, "Bank%c_%02d", m_nBankPosition < 0 ? 'L' : 'R',
                abs(m_nBankPosition));
    }
    else
    {
        sprintf(szAnimation, "Ready_01");
    }
    PlayAnimation(szAnimation, 1.0f, 16);
}
// PC 0x0066CF20  Xbox 0x000A6600
int CSWMiniPlayer::SetLooping(int nLooping)
{
    int nResult = nLooping;
    if (nLooping >= -1 && nLooping != 0)
    {
        m_nNumLoops = nLooping;
    }
    return nResult;
}
// PC 0x0066CF40  Xbox 0x000A6620
float CSWMiniPlayer::SetMinSpeed(float fSpeed)
{
    if (fSpeed >= 0.0f)
    {
        m_fMinimumSpeed = fSpeed;
    }
    return m_fMinimumSpeed;
}
// PC 0x0066CF70  Xbox 0x000A6640
float CSWMiniPlayer::SetMaxSpeed(float fSpeed)
{
    if (fSpeed >= 0.0f)
    {
        m_fMaximumSpeed = fSpeed;
    }
    return m_fMaximumSpeed;
}
// PC 0x0066CFA0  Xbox 0x000A6660
float CSWMiniPlayer::SetAPS(float fAPS)
{
    if (fAPS >= 0.0f)
    {
        m_fAPS = fAPS;
    }
    return m_fAPS;
}
// PC 0x0066CFD0  Xbox 0x000A6680
Vector CSWMiniPlayer::SetOrigin(const Vector& vOrigin)
{
    m_vOrigin = vOrigin;
    if (!m_bTrackPlaying)
    {
        m_vOffset = vOrigin;
    }
    return m_vOrigin;
}
// PC 0x0066D030  Xbox 0x000A66E0
void CSWMiniPlayer::SetCameraHook(CAurObject* pCameraHook,
                                  unsigned char bAttached)
{
    int nAttachType;
    if (bAttached != 0)
    {
        nAttachType = m_pMiniGame->GetAttachType();
    }
    else
    {
        nAttachType = 0;
    }

    if (m_pCameraHook != NULL)
    {
        delete m_pCameraHook;
    }
    m_pCameraHook = pCameraHook;
    m_bCameraHookAttached = bAttached;

    if (m_pCameraHook != NULL && m_pTrack != NULL)
    {
        m_pCameraHook->AttachToObject(m_pTrack, "modelhook", nAttachType);
    }
}
// PC 0x0066D090  Xbox 0x000A6740
int CSWMiniEnemy::SetLooping(int nLooping)
{
    int nResult = abs(nLooping);
    if (nResult == 1)
    {
        m_nNumLoops = nLooping;
    }
    return nResult;
}
// PC 0x0066D0B0  Xbox 0x000A6760
int CSWMGObstacle::Load(CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct scripts;
    if (pGFF->GetStructFromStruct(&scripts, pStruct, "Scripts"))
    {
        LoadScripts(pGFF, pStruct, scripts);
    }
    OnCreate();
    return 1;
}
// PC 0x0066D100  Xbox 0x000A67B0
CResRef CSWMGObstacle::GetScriptName(int nScript)
{
    if (nScript < 0 || nScript >= 5)
    {
        return CResRef();
    }
    return m_aScripts[nScript];
}
// PC 0x0066D150  Xbox 0x000A6800
void CSWMGObstacle::SetScriptName(int nScript, const CResRef& resRef)
{
    if (nScript < 0 || nScript >= 5)
    {
        return;
    }
    m_aScripts[nScript] = resRef;
}
// PC 0x0066D180  Xbox 0x000A6830
void CSWMGObstacle::LoadScripts(CResGFF* pGFF, CResStruct* pStruct,
                                CResStruct& structScripts)
{
    CSWMiniGameObject::LoadScripts(pGFF, pStruct, structScripts);
}

BOOL bDoAcceleration = TRUE;
float fSpeed = 100.0f;
float fLastSpeedSet = 100.0f;
// PC 0x0066D240  Xbox 0x000A68F0
CSWMGTargettingGunBank* CSWTrackFollower::GetGunBank(int nGunBank)
{
    if (nGunBank < 0 || nGunBank >= m_lstGunBanks.num)
    {
        return NULL;
    }
    return (CSWMGTargettingGunBank*)m_lstGunBanks[nGunBank];
}
// PC 0x0066D260  Xbox 0x000A6910
CAurObject* CSWTrackFollower::GetModel(int nIndex)
{
    if (nIndex >= m_lstModels.num)
    {
        return NULL;
    }
    return m_lstModels[nIndex].m_pModel;
}
// PC 0x0066DD60  Xbox 0x000A7450
void OnReportKey(CAurObject* pObject, char* sEvent, void* pUserData)
{
    CSWMiniGame* pMiniGame = g_pAppManager->GetClientExoApp()->GetMiniGame();
    if (pMiniGame->m_bUseInertia)
    {
        SWMGReportKeyData* pData = (SWMGReportKeyData*)pUserData;
        CSWMiniPlayer* pPlayer = pMiniGame->GetPlayer();
        SWMGKeyInfo key;
        key.m_fTime = pData->m_fTime;
        key.m_bPosition = pData->m_pPosition != NULL;
        key.m_bOrientation = pData->m_pOrientation != NULL;
        if (pData->m_pOrientation != NULL)
        {
            key.m_qOrientation = *pData->m_pOrientation;
        }
        if (pData->m_pPosition != NULL)
        {
            key.m_vPosition = *pData->m_pPosition;
        }
        if (pData->m_bPositionKey)
        {
            pPlayer->m_lstPositionKeys.Add(key);
        }
        else
        {
            pPlayer->m_lstOrientationKeys.Add(key);
        }
    }
}
// Dead code: not in the PC executable
void CSWTrackFollower::UpdateGunBanks()
{
    if (m_bDying)
    {
        int nGunBanks = m_lstGunBanks.num;
        for (int i = 0; i < nGunBanks; i++)
        {
            m_lstGunBanks.element[i]->m_pFollower = NULL;
        }
    }
}
// PC 0x0066DE50  Xbox 0x000A7550
void TrackFollowerPartDie(CAurObject* pObject, char* sEvent, void* pUserData)
{
    CSWTrackFollower* pFollower = (CSWTrackFollower*)pUserData;
    if (pFollower == NULL)
    {
        if (pObject != NULL)
        {
            delete pObject;
        }
        return;
    }
    pFollower->RemoveModel(pObject);
    if (pObject != NULL)
    {
        delete pObject;
    }
    if (pFollower->m_lstModels.num == 0)
    {
        CSWMiniGame* pMiniGame = pFollower->GetMiniGame();
        pFollower->UpdateGunBanks();
        if (pMiniGame->GetPlayer() == pFollower)
        {
            pMiniGame->SetPlayer(NULL);
        }
        else
        {
            pMiniGame->RemoveEnemy((CSWMiniEnemy*)pFollower);
            delete pFollower;
        }
    }
}
// PC 0x0066D280  Xbox 0x000A6930
CAurObject* CSWTrackFollower::RemoveModel(CAurObject* pModel)
{
    for (int i = 0; i < m_lstModels.num; i++)
    {
        if (m_lstModels[i].m_pModel == pModel)
        {
            m_lstModels.DelIndex(i);
            pModel->AttachToObject(0, 0, Gob::ATTACH_NORMAL);
            return pModel;
        }
    }
    return NULL;
}
// PC 0x0066DEE0  Xbox 0x000A75E0
CSWTrackFollower::CSWTrackFollower(CSWMiniGame* pMiniGame, unsigned long nType)
    : CSWMiniGameObject(nType)
{
    m_pMiniGame = pMiniGame;
    m_pTrack = NULL;
    m_bTrackPlaying = 0;
    m_bDying = 0;
    m_fSphereRadius = 0.0f;
    m_nBumpDamage = 0;
    m_fInvincePeriod = 0.0f;
    m_fInvincibilityRemaining = 0.0f;
    m_nDamage = 0;
    m_fTrackSpeed = 100.0f;
    m_nNumLoops = 1;
    m_nHitPoints = 100;
    m_nLastObstacleHit = 255;
    for (int i = 0; i < NUM_SOUND_SOURCES; i++)
    {
        m_apSoundSources[i] = NULL;
    }
}
// PC 0x0066E000  Xbox 0x000A7700
CSWTrackFollower::~CSWTrackFollower()
{
    int nModels = m_lstModels.num;
    for (int i = 0; i < nModels; i++)
    {
        delete m_lstModels.element[i].m_pModel;
    }
    m_lstModels.SetSize(0);

    if (!m_bDying)
    {
        int nGunBanks = m_lstGunBanks.num;
        for (int i = nGunBanks - 1; i >= 0; i--)
        {
            delete m_lstGunBanks.element[i];
        }
    }

    if (m_apSoundSources[0] != 0)
    {
        m_apSoundSources[0]->Stop();
        delete m_apSoundSources[0];
    }

    delete m_pTrack;
}
// PC 0x0066E110  Xbox 0x000A7810
void CSWTrackFollower::RemoveGunBank(CSWMGGunBank* pGunBank)
{
    if (SWMGTRACKFOLLOWER_DEBUG)
    {
        EXOLOG("CSWTrackFollower::RemoveGunBank() position %f %f %f\n", GetPosition().m_fX, GetPosition().m_fY, GetPosition().m_fZ);
    }
    if (m_bDying)
    {
        m_lstGunBanks.Remove(pGunBank);
    }
}
// PC 0x0066E130  Xbox 0x000A7830
void CSWTrackFollower::Update(float fTime)
{
    if (SWMGTRACKFOLLOWER_DEBUG)
    {
        EXOLOG("CSWTrackFollower::Update() position %f %f %f\n", GetPosition().m_fX, GetPosition().m_fY, GetPosition().m_fZ);
    }
    CSWMiniGameObject::Update(fTime);
    if (m_fInvincibilityRemaining > 0.0f)
    {
        m_fInvincibilityRemaining =
            m_fInvincibilityRemaining - fTime > 0.0f
                ? m_fInvincibilityRemaining - fTime : 0.0f;
    }
    if (m_apSoundSources[0] != NULL)
    {
        Vector vPosition;
        if (m_lstModels.num != 0)
        {
            vPosition = m_lstModels[0].m_pModel->GetPosition();
        }
        Vector vSoundPosition = vPosition;
        m_apSoundSources[0]->SetPosition(vSoundPosition);
    }
}
// PC 0x0066E1F0  Xbox 0x000A78E0
int CSWTrackFollower::AddModel(CAurObject* pModel, unsigned char bAttach)
{
    if (pModel == NULL)
    {
        return 0;
    }

    int nModels = m_lstModels.num;
    for (int i = 0; i < nModels; i++)
    {
        if (m_lstModels[i].m_pModel == pModel)
        {
            return (int)pModel;
        }
    }

    SWMGFollowerModel model;
    model.m_pModel = pModel;
    model.m_bAttached = bAttach;
    m_lstModels.Add(model);
    if (m_pTrack != NULL)
    {
        model.m_pModel->AttachToObject(m_pTrack, "modelhook", Gob::ATTACH_NORMAL);
    }
    return (int)pModel;
}

// Dead code: not in the PC executable
int CSWTrackFollower::ClearModels()
{
    int nModels = m_lstModels.num;
    for (int i = 0; i < nModels; i++)
    {
        m_lstModels.element[i].m_pModel->AttachToObject(NULL, NULL, 0);
    }
    m_lstModels.RemoveAll();
    return nModels;
}
// PC 0x0066E280  Xbox 0x000A7970
int CSWTrackFollower::SetTrack(CAurObject* pTrack, int nAttachType)
{
    if (pTrack != m_pTrack)
    {
        return ForceSetTrack(pTrack, nAttachType);
    }
    return (int)m_pTrack;
}
// PC 0x0066D2F0  Xbox 0x000A69A0
int CSWTrackFollower::ForceSetTrack(CAurObject* pTrack, int nAttachType)
{
    if (m_pTrack != NULL && m_pTrack != pTrack)
    {
        delete m_pTrack;
    }
    m_pTrack = pTrack;
    m_bTrackPlaying = 0;

    if (pTrack != NULL)
    {
        Part* pHook = m_pTrack->GetPart("modelhook");
        Vector vPosition;
        Quaternion qOrientation;
        pHook->GetWorld(vPosition, qOrientation);

        if (AsPlayer() != NULL)
        {
            m_pTrack->RegisterCallBack(SetInitialHook, "starttrack", this,
                                       AUR_CALLBACK_LONG_DELAY, 0);
        }

        int nModels = m_lstModels.num;
        for (int i = 0; i < nModels; i++)
        {
            SWMGFollowerModel model = m_lstModels[i];
            CAurObject* pModel = model.m_pModel;
            if (model.m_bAttached)
            {
                pModel->AttachToObject(m_pTrack, "modelhook", nAttachType);
            }
            else
            {
                pModel->AttachToObject(m_pTrack, "modelhook", Gob::ATTACH_NORMAL);
            }
            pModel->SetPosition(vPosition);
        }

        if (AsPlayer() != NULL)
        {
            if (static_cast<CSWMiniPlayer*>(this)->m_pCameraHook != 0)
            {
                static_cast<CSWMiniPlayer*>(this)->m_pCameraHook->AttachToObject(
                    m_pTrack, "modelhook", nAttachType);
            }
        }
    }
    return (int)m_pTrack;
}
// PC 0x0066D440  Xbox 0x000A6AF0
void CSWTrackFollower::Stop()
{
    if (SWMGTRACKFOLLOWER_DEBUG)
    {
        EXOLOG("CSWTrackFollower::Stop() model %p\n", GetModel(0));
    }
    CAurObject* pTrack = m_pTrack;
    if (pTrack != NULL && m_bTrackPlaying)
    {
        int nAnimationFlags;
        if (m_nNumLoops == 1)
        {
            nAnimationFlags = 17;
        }
        else
        {
            nAnimationFlags = 20;
        }
        pTrack->PlayAnimation("track", 0.0f, nAnimationFlags, 0.0f);
        m_bTrackPlaying = 0;
        if (m_apSoundSources[0] != NULL)
        {
            m_apSoundSources[0]->Stop();
        }
    }
}

// Dead code: not in the PC executable
void CSWTrackFollower::Resume()
{
    if (!m_bTrackPlaying)
    {
        m_bTrackPlaying = 1;
        if (m_pTrack != NULL)
        {
            int nAnimationFlags;
            if (m_nNumLoops == 1)
            {
                nAnimationFlags = 17;
            }
            else
            {
                nAnimationFlags = 20;
            }
            m_pTrack->PlayAnimation("track", m_fTrackSpeed / 100.0f, nAnimationFlags, 0.0f);
        }
    }
}
// PC 0x0066D490  Xbox 0x000A6B40
void CSWTrackFollower::Hit()
{
    PlayAnimation("damage", 1.0f, 1);
    PlayAnimation("Ready_01", 1.0f, 32);
    int nGunBanks = m_lstGunBanks.num;
    for (int i = 0; i < nGunBanks; i++)
    {
        m_lstGunBanks[i]->Hit();
    }
}
// PC 0x0066D4E0  Xbox 0x000A6B90
BOOL CSWTrackFollower::DoBulletHitCheck(CAurObject* pBullet)
{
    CSWMGBehaviorBullet* pBehavior =
        (CSWMGBehaviorBullet*)pBullet->GetBehavior(AUR_BEHAVIOR_BULLET);
    if (pBehavior != NULL && pBehavior->m_pFollower == this)
    {
        return FALSE;
    }

    int nModels = m_lstModels.num;
    if (nModels <= 0)
    {
        return FALSE;
    }
    for (int i = 0; i < nModels; i++)
    {
        if (m_pMiniGame->HitCheckBullet(pBullet, m_lstModels[i].m_pModel,
                                        this))
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x0066D550  Xbox 0x000A6C00
void CSWTrackFollower::PlayAnimation(char* szAnimation, float fSpeed, int nFlags)
{
    int nModels = m_lstModels.num;
    for (int i = 0; i < nModels; i++)
    {
        m_lstModels[i].m_pModel->PlayAnimation(szAnimation, fSpeed,
                                                       nFlags, 0.0f);
    }

    if (AsPlayer() != NULL)
    {
        if (AsPlayer()->GetCameraHook() != NULL)
        {
            AsPlayer()->GetCameraHook()->PlayAnimation(
                szAnimation, fSpeed, nFlags, 0.0f);
        }
    }
}
// PC 0x0066E2A0  Xbox 0x000A7990
void CSWTrackFollower::OnDeath(BOOL bScript)
{
    if (!bScript)
    {
        CResRef resScript = GetScriptName(SCRIPT_DEATH);
        if (resScript.IsValid())
        {
            CExoString sScript;
            resScript.CopyToString(sScript);
            g_pVirtualMachine->RunScript(&sScript, m_nObjectId, TRUE);
            return;
        }
    }

    Stop();
    int nSound = SOUND_DEATH;
    CResRef resSound = m_aOtherSoundNames[nSound - SOUND_DEATH];
    if (resSound.IsValid())
    {
        unsigned char nPriority = AsPlayer() ? SOUND_PRIORITY_PLAYER : SOUND_PRIORITY_ENEMY;
        if (resSound == "mgs_accelpad")
        {
            g_pExoSound->PlayOneShotSound(resSound, nPriority, 0,
                                         CExoSound::CMAX_VOLUME, 0.0f, 0.0f);
        }
        else
        {
            g_pExoSound->PlayOneShotSound(resSound, nPriority, 0,
                                         DEATH_SOUND_VOLUME, 0.0f, 0.0f);
        }
    }

    for (int i = m_lstModels.num - 1; i >= 0; i--)
    {
        CAurObject* pModel = m_lstModels.element[i].m_pModel;
        pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f);
        if (pModel->PlayAnimation("die", 1.0f, 1, 0.0f))
        {
            pModel->RegisterCallBack(TrackFollowerPartDie, "donedie", this,
                                     9999.0f, 0);
        }
        else
        {
            RemoveModel(pModel);
            delete pModel;
        }
    }

    int nGunBanks = m_lstGunBanks.num;
    for (int j = 0; j < nGunBanks; j++)
    {
        m_lstGunBanks[j]->Die();
    }
    if (m_lstModels.num == 0)
    {
        if (GetMiniGame()->GetPlayer() == this)
        {
            GetMiniGame()->SetPlayer(NULL);
        }
        else
        {
            m_bCreated = 1;
        }
    }
    GetMiniGame()->RemoveEnemy((CSWMiniEnemy*)this);
}
// Dead code: not in the PC executable
void CSWTrackFollower::Die()
{
    if (!m_bDying)
    {
        m_bDying = 1;
        OnDeath(FALSE);
    }
}
// PC 0x0066E490  Xbox 0x000A7B80
int CSWTrackFollower::AttachGuns(CAurObject* pObject)
{
    if (SWMGTRACKFOLLOWER_DEBUG)
    {
        EXOLOG("CSWTrackFollower::AttachGuns() position %f %f %f\n", GetPosition().m_fX, GetPosition().m_fY, GetPosition().m_fZ);
    }
    List<CAurPart*> parts;

    pObject->EnumParts(EnumGunAttachPoints, &parts);
    int nAttached = 0;
    for (int i = 0; i < parts.m_nCount; i++)
    {
        int nBank;
        if (sscanf(parts[i]->Name(), "gunbank%d-", &nBank) != 1)
        {
            char szError[128];
            sprintf(szError,
                    "CSWTrackFollower: Could not find bank ID in attach part name %s.",
                    parts[i]->Name());
        }
        else if (nBank < 0)
        {
            char szError[128];
            sprintf(szError, "CSWTrackFollower: Bank ID %d < 0.", nBank);
        }
        else if (nBank < m_lstGunBanks.num)
        {
            m_lstGunBanks[nBank]->AddGun(pObject, parts[i]);
            nAttached++;
        }
        else
        {
            char szError[128];
            sprintf(szError,
                    "CSWTrackFollower: Trying to attach gun to a non-existent bank ID: %d",
                    nBank);
        }
    }
    return nAttached;
}
// PC 0x0066E5C0  Xbox 0x000A7CD0
void CSWTrackFollower::OnHitObstacle(BOOL bScript)
{
    int nModels;
    int i;
    if (!bScript)
    {
        CResRef resScript = GetScriptName(8);
        if (resScript.IsValid())
        {
            CExoString sScript;
            resScript.CopyToString(sScript);
            g_pVirtualMachine->RunScript(&sScript, m_nObjectId, TRUE);
            return;
        }
    }
    nModels = m_lstModels.num;
    for (i = 0; i < nModels; i++)
    {
        m_lstModels[i].m_pModel->SetBehavior(NULL);
    }
    if (!m_bDying)
    {
        m_bDying = 1;
        OnDeath(FALSE);
        return;
    }
}
// PC 0x0066E6B0  Xbox 0x000A7DC0
int CSWTrackFollower::DoObstacleHitCheck(CSWMGObstacle* pObstacle)
{
    CAurObject* pObstacleModel = (CAurObject*)pObstacle->m_pModel;
    if (pObstacleModel == NULL)
    {
        return 0;
    }

    Part* pHitBump = pObstacleModel->GetPart("hitbump");
    if (pHitBump == NULL)
    {
        return 0;
    }

    if (m_lstModels.num == 0)
    {
        return 0;
    }

    CAurObject* pModel = m_lstModels.element[0].m_pModel;
    Vector vStart = pModel->GetPreviousPosition();
    Vector vEnd = pModel->GetPosition();
    if (pObstacleModel->HitCheckPart(pHitBump, vStart, vEnd, NULL,
                                     &DefaultHitInfo))
    {
        m_nLastObstacleHit = pObstacle->m_nObjectId;
        OnHitObstacle(FALSE);
        pObstacle->m_nLastFollowerHit = m_nObjectId;
        pObstacle->OnHitFollower(FALSE);
        return 1;
    }
    return 0;
}
// PC 0x0066E7A0  Xbox 0x000A7EB0
void CSWTrackFollower::OnDamage(BOOL bScript)
{
    if (!bScript)
    {
        CResRef resScript = GetScriptName(5);
        if (resScript.IsValid())
        {
            CExoString sScript;
            resScript.CopyToString(sScript);
            g_pVirtualMachine->RunScript(&sScript, m_nObjectId, TRUE);
            return;
        }
    }
    {
        int nDamage = m_nDamage;
        m_nHitPoints += nDamage;
        if (nDamage < 0)
        {
            if (m_nHitPoints <= 0)
            {
                if (!m_bDying)
                {
                    m_bDying = 1;
                    OnDeath(FALSE);
                    return;
                }
            }
            else
            {
                PlayAnimation("damage", 1.0f, 1);
                PlayAnimation("Ready_01", 1.0f, 32);
                return;
            }
        }
        else
        {
            m_nHitPoints =
                m_nHitPoints < m_nMaxHPs ? m_nHitPoints : m_nMaxHPs;
        }
    }
}
// PC 0x0066E8E0  Xbox 0x000A7FD0
void CSWTrackFollower::AdjustHitPoints(int nHitPoints)
{
    m_nDamage = nHitPoints;
    return OnDamage(FALSE);
}
// PC 0x0066F7E0  Xbox 0x000A8E70
void CSWTrackFollower::LoadSounds(CResGFF* pGFF, CResStruct* pStruct,
                                  CResStruct& structSounds)
{
    BOOL bSuccess;

    {
        CResRef resDefault("");
        CExoSoundSource* pSource =
            SetSoundName(SOUND_ENGINE, pGFF->ReadFieldCResRef(&structSounds, "Engine",
                                                   bSuccess, resDefault));
        if (pSource != NULL)
        {
            pSource->SetLooping(TRUE);
        }
    }
    {
        CResRef resDefault("");
        SetSoundName(SOUND_DEATH, pGFF->ReadFieldCResRef(&structSounds, "Death", bSuccess,
                                               resDefault));
    }
}
// PC 0x0066E900  Xbox 0x000A7FF0
CExoSoundSource* CSWTrackFollower::SetSoundName(int nSound,
                                                const CResRef& resRef)
{
    if (nSound < 0)
    {
        return NULL;
    }
    if (nSound < SOUND_DEATH)
    {
        if (m_apSoundSources[nSound] != NULL)
        {
            BOOL bPlaying = m_apSoundSources[nSound]->IsHardwarePlayingSoundPleaseDontUseThis();
            if (bPlaying)
            {
                m_apSoundSources[nSound]->Stop();
            }
            if (resRef.IsValid())
            {
                m_apSoundSources[nSound]->SetResRef(resRef);
                m_apSoundSources[nSound]->Set3D(TRUE);
                m_apSoundSources[nSound]->SetPosition(GetPosition());
                m_apSoundSources[nSound]->SetVolume(m_aSounds[nSound].m_nVolume);
                if (AsPlayer())
                {
                    m_apSoundSources[nSound]->SetPriorityGroup(SOUND_PRIORITY_PLAYER);
                }
                else
                {
                    m_apSoundSources[nSound]->SetPriorityGroup(SOUND_PRIORITY_ENEMY);
                }
                if (bPlaying)
                {
                    m_apSoundSources[nSound]->Play();
                }
            }
            else
            {
                delete m_apSoundSources[nSound];
                m_apSoundSources[nSound] = NULL;
            }
        }
        else if (resRef.IsValid())
        {
            m_apSoundSources[nSound] = new CExoSoundSource(resRef);
            m_apSoundSources[nSound]->Set3D(TRUE);
            m_apSoundSources[nSound]->SetPosition(GetPosition());
            m_apSoundSources[nSound]->SetVolume(m_aSounds[nSound].m_nVolume);
            if (AsPlayer())
            {
                m_apSoundSources[nSound]->SetPriorityGroup(SOUND_PRIORITY_PLAYER);
            }
            else
            {
                m_apSoundSources[nSound]->SetPriorityGroup(SOUND_PRIORITY_ENEMY);
            }
        }
        return m_apSoundSources[nSound];
    }
    if (nSound < SOUND_COUNT)
    {
        m_aOtherSoundNames[nSound - SOUND_DEATH] = resRef;
    }
    return NULL;
}
// PC 0x0066D5D0  Xbox 0x000A6C80
Vector CSWTrackFollower::GetPosition()
{
    Vector vPosition;
    if (m_lstModels.num != 0)
    {
        vPosition = m_lstModels[0].m_pModel->GetPosition();
    }
    return vPosition;
}
// PC 0x0066D640  Xbox 0x000A6CE0
void CSWMiniPlayer::Control(float fTime, CSWMGPhysicsState& stateCurrent,
                           CSWMGPhysicsState& statePrevious)
{
    Vector vOffset = stateCurrent.m_vRate - statePrevious.m_vRate;

    if (!m_bSpeedOverride && bDoAcceleration &&
        m_fTrackSpeed != m_fMaximumSpeed)
    {
        if (m_fTrackSpeed < m_fMaximumSpeed)
            m_fTrackSpeed = min(m_fTrackSpeed + fTime * m_fAPS, m_fMaximumSpeed);
        else
            m_fTrackSpeed = max(m_fTrackSpeed - fTime * m_fAPS, m_fMaximumSpeed);
        SetSpeed(m_fTrackSpeed);
    }

    m_bSpeedOverride = 0;
    if (fSpeed != fLastSpeedSet)
    {
        SetSpeed(fSpeed);
        fLastSpeedSet = fSpeed;
    }

    if (m_pMiniGame->m_bUseInertia)
    {
        Vector vPrevious = m_vInitialHook;
        int nPositionKeys = m_lstPositionKeys.num;
        int nOrientationKeys = m_lstOrientationKeys.num;

        if (m_bTrackPlaying)
        {
            if (nPositionKeys || nOrientationKeys)
            {
                float fPositionBase = 0.0f;
                float fOrientationBase = 0.0f;
                float fPreviousTime = 0.0f;
                int nPosition = 0;
                int nOrientation = 0;
                int nMergedKeys = 0;
                Vector vTrackPosition = m_pTrack->GetPosition();
                Quaternion qTrackOrientation = m_pTrack->GetOrientation();
                nPositionKeys--;
                nOrientationKeys--;

                for (; nPosition < nPositionKeys &&
                       nOrientation < nOrientationKeys;)
                {
                    SWMGKeyInfo* pPosition = &m_lstPositionKeys[nPosition];
                    float fPositionTime = fPositionBase + pPosition->m_fTime;
                    SWMGKeyInfo* pOrientation = &m_lstOrientationKeys[nOrientation];
                    float fOrientationTime = fOrientationBase + pOrientation->m_fTime;

                    if (fPositionTime <= fOrientationTime)
                    {
                        if (fPositionTime == fPreviousTime && nMergedKeys)
                        {
                            m_lstKeyAddresses[nMergedKeys - 1] = pPosition;
                            fPositionBase = fPositionTime;
                        }
                        else
                        {
                            pPosition->m_fTime = fPositionTime - fPreviousTime;
                            m_lstKeyAddresses[nMergedKeys] = pPosition;
                            nMergedKeys++;
                            fPreviousTime = fPositionTime;
                        }
                        nPosition++;
                    }
                    else
                    {
                        if (fOrientationTime == fPreviousTime && nMergedKeys)
                        {
                            m_lstKeyAddresses[nMergedKeys - 1] = pOrientation;
                            fOrientationBase = fOrientationTime;
                        }
                        else
                        {
                            pOrientation->m_fTime = fOrientationTime - fPreviousTime;
                            m_lstKeyAddresses[nMergedKeys] = pOrientation;
                            nMergedKeys++;
                            fPreviousTime = fOrientationTime;
                        }
                        nOrientation++;
                    }
                }

                for (; nPosition < nPositionKeys; nPosition++)
                {
                    SWMGKeyInfo* pKey = &m_lstPositionKeys[nPosition];
                    float fKeyTime = fPositionBase + pKey->m_fTime;
                    if (fKeyTime == fPreviousTime && nMergedKeys)
                    {
                        fPositionBase = fKeyTime;
                        m_lstKeyAddresses[nMergedKeys - 1] = pKey;
                    }
                    else
                    {
                        pKey->m_fTime = fKeyTime - fPreviousTime;
                        m_lstKeyAddresses[nMergedKeys] = pKey;
                        nMergedKeys++;
                        fPreviousTime = fKeyTime;
                    }
                }

                for (; nOrientation < nOrientationKeys; nOrientation++)
                {
                    SWMGKeyInfo* pKey = &m_lstOrientationKeys[nOrientation];
                    float fKeyTime = fOrientationBase + pKey->m_fTime;
                    if (fKeyTime == fPreviousTime && nMergedKeys)
                    {
                        fOrientationBase = fKeyTime;
                        m_lstKeyAddresses[nMergedKeys - 1] = pKey;
                    }
                    else
                    {
                        pKey->m_fTime = fKeyTime - fPreviousTime;
                        m_lstKeyAddresses[nMergedKeys] = pKey;
                        nMergedKeys++;
                        fPreviousTime = fKeyTime;
                    }
                }

                for (int i = 0; i < nMergedKeys; i++)
                {
                    SWMGKeyInfo* pKey = m_lstKeyAddresses[i];
                    if (pKey->m_bOrientation)
                        m_qInitialHook = pKey->m_qOrientation * qTrackOrientation;
                    if (pKey->m_bPosition)
                        m_vInitialHook = vTrackPosition + qTrackOrientation * pKey->m_vPosition;
                    if (pKey->m_fTime != 0.0f)
                        stateCurrent.m_vValue += DoInertia(vPrevious, m_vInitialHook,
                                                          m_qInitialHook, pKey->m_fTime);
                    vPrevious = m_vInitialHook;
                }
            }

            m_pTrack->GetPart("modelhook")->GetWorld(m_vInitialHook, m_qInitialHook);
            if (nPositionKeys || nOrientationKeys)
                fTime = min(m_lstPositionKeys[nPositionKeys].m_fTime,
                            m_lstOrientationKeys[nOrientationKeys].m_fTime);
            stateCurrent.m_vValue += DoInertia(vPrevious, m_vInitialHook,
                                              m_qInitialHook, fTime);
        }
        m_lstPositionKeys.num = 0;
        m_lstOrientationKeys.num = 0;
    }

    m_vOffset += vOffset;
    KeepInTunnel(m_vOffset);
    int nModels = m_lstModels.num;
    for (int i = 0; i < nModels; i++)
    {
        SWMGFollowerModel model = m_lstModels[i];
        if (model.m_bAttached)
        {
            CAurBehavior* pBehavior = model.m_pModel->GetBehavior(-1);
            if (pBehavior)
            {
                switch (pBehavior->GetType())
                {
                case CAurBehavior::TYPE_ATTACH_TRANSLATE:
                    ((CAurBehaviorAttachTranslate*)pBehavior)->m_vTranslation = m_vOffset;
                    break;
                case CAurBehavior::TYPE_ATTACH_ROTATE:
                    ((CAurBehaviorAttachRotate*)pBehavior)->m_vRotation = m_vOffset;
                    break;
                }
            }
        }
    }

    if (m_pCameraHook)
    {
        CAurBehavior* pBehavior = m_pCameraHook->GetBehavior(-1);
        if (pBehavior && pBehavior->GetType() == CAurBehavior::TYPE_ATTACH_ROTATE)
            ((CAurBehaviorAttachRotate*)pBehavior)->m_vRotation = m_vOffset;
    }
}
// PC 0x0066DC50  Xbox 0x000A7340
void CSWMiniPlayer::Fire()
{
    int nGunBanks = m_lstGunBanks.num;
    for (int i = 0; i < nGunBanks; i++)
    {
        m_lstGunBanks[i]->Fire();
    }
}
// PC 0x0066DC80  Xbox 0x000A7370
CExoString CSWMGObstacle::GetName()
{
    if (m_pModel != 0)
    {
        return CExoString(((CAurObject*)m_pModel)->GetModelName());
    }
    return CExoString("");
}

#ifndef _XBOX
template <> void CExoArrayList<CSWMGGunBank*>::Remove(CSWMGGunBank* value)  // PC 0x0066DCC0  Xbox 0x000A73B0
{
    int nIndex;
    for (nIndex = 0; nIndex < num; nIndex++)
    {
        if ((*this)[nIndex] == value)
            break;
    }
    DelIndex(nIndex);
}
#endif
// PC 0x0066EB50  Xbox 0x000A8240
CSWMiniPlayer::CSWMiniPlayer(CSWMiniGame* pMiniGame)
    : CSWTrackFollower(pMiniGame, SWMG_OBJECT_PLAYER)
{
    m_nBankPosition = 0;
    m_fMinimumSpeed = 100.0f;
    m_fMaximumSpeed = 100.0f;
    m_fAPS = 0.0f;
    m_bSpeedOverride = 0;
    m_pCameraHook = NULL;

    m_lstPositionKeys.SetSize(4);
    m_lstOrientationKeys.SetSize(4);
    m_lstKeyAddresses.SetSize(8);
    m_lstPositionKeys.num = 0;
    m_lstOrientationKeys.num = 0;
}
// PC 0x0066ECF0  Xbox 0x000A8420
CSWMiniPlayer::~CSWMiniPlayer()
{
    if (m_pCameraHook != 0)
    {
        delete m_pCameraHook;
    }
}
// PC 0x0066EDA0  Xbox 0x000A84D0
int CSWMiniPlayer::DoFollowerHitCheck(CExoArrayList<unsigned long>& lstEnemyIds,
                                     BOOL bRunScripts)
{
    int nModels = m_lstModels.num;
    int nHits = 0;
    if (nModels != 0)
    {
        int nEnemies = lstEnemyIds.num;
        int nDamage = 0;
        CAurObject* pModel = m_lstModels.element[0].m_pModel;
        CSWMiniGameObjectArray* pObjects = g_pAppManager->GetClientExoApp()->GetMGOArray();
        Vector vPosition = pModel->GetPosition();
        Vector vPrevious = pModel->GetPreviousPosition();
        Vector vPlane = m_pMiniGame->BumpPlane(pModel->GetOrientation());
        Vector vPush;
        Vector vEnemyPosition;
        Vector vEnemyPrevious;
        Vector vRelativePosition;
        Vector vRelativePrevious;
        float fPlaneDistance = 0.0f - vPlane * vPosition;
        Vector vSphereCenter;

        for (int i = nEnemies - 1; i >= 0; i--)
        {
            CSWMiniEnemy* pEnemy = static_cast<CSWMiniEnemy*>(
                pObjects->GetMiniGameObject(lstEnemyIds.element[i], SWMG_OBJECT_ENEMY));
            if (pEnemy != NULL)
            {
                if (pEnemy->m_bTrigger || m_pMiniGame->m_bDoBumping)
                {
                    if (pEnemy->m_lstModels.num <= 0 || pEnemy->GetModel(0) == NULL)
                    {
                        break;
                    }
                    vEnemyPosition = pEnemy->GetModel(0)->GetPosition();
                    vEnemyPrevious = pEnemy->GetModel(0)->GetPreviousPosition();
                    float fEnemyRadius = pEnemy->m_fSphereRadius;
                    vRelativePosition = vPosition - vEnemyPosition;
                    vRelativePrevious = vPrevious - vEnemyPrevious;
                    if (SphereIntersect(vRelativePrevious, vRelativePosition, vSphereCenter,
                                        fEnemyRadius + m_fSphereRadius))
                    {
                        if (pEnemy->m_bTrigger)
                        {
                            if (bRunScripts)
                            {
                                m_nLastFollowerHit = pEnemy->m_nObjectId;
                                OnHitFollower(FALSE);
                                pEnemy->m_nLastFollowerHit = m_nObjectId;
                                pEnemy->OnHitFollower(FALSE);
                            }
                        }
                        else
                        {
                            vEnemyPosition = planeproject(vPlane, fPlaneDistance,
                                                          vEnemyPosition);
                            vPush += normalize(vPosition - vEnemyPosition)
                                     * (fEnemyRadius + m_fSphereRadius + 0.1f)
                                     + vEnemyPosition - vPosition;
                            if (bRunScripts)
                            {
                                if (!pEnemy->GetIsInvulnerable())
                                {
                                    pEnemy->Hit();
                                    pEnemy->AdjustHitPoints(-m_nBumpDamage);
                                    pEnemy->m_fInvincibilityRemaining = pEnemy->m_fInvincePeriod;
                                }
                                int nBumpDamage = pEnemy->m_nBumpDamage;
                                if (nDamage > nBumpDamage)
                                {
                                    nBumpDamage = nDamage;
                                }
                                nDamage = nBumpDamage;
                                m_nLastFollowerHit = pEnemy->m_nObjectId;
                                OnHitFollower(FALSE);
                                pEnemy->m_nLastFollowerHit = m_nObjectId;
                                pEnemy->OnHitFollower(FALSE);
                            }
                            nHits++;
                        }
                    }
                }
            }
            else
            {
                lstEnemyIds.DelIndex(i);
            }
        }

        if (nHits)
        {
            vPush /= (float)nHits;
            Vector vOffset;
            vOffset = vPush + m_vOffset;
            KeepInTunnel(vOffset);
            vPush = vOffset + vPosition - m_vOffset;
            m_vOffset = vOffset;
            for (int j = 0; j < nModels; j++)
            {
                m_lstModels[j].m_pModel->SetPosition(vPush);
            }
            if (m_fInvincibilityRemaining == 0.0f)
            {
                SetSpeed(m_fMinimumSpeed);
                m_fInvincibilityRemaining = m_fInvincePeriod;
                if (bRunScripts)
                {
                    Hit();
                    m_nDamage = -nDamage;
                    OnDamage(FALSE);
                    m_bSpeedOverride = 1;
                }
            }
        }
    }
    return nHits;
}
// PC 0x0066F890  Xbox 0x000A8F20
int CSWMiniPlayer::LoadGun(CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct structBullet;
    CResRef resBullet;
    CResRef resGun;
    CResRef resFireSound;
    CSWMGBullet bullet;

    int nBank = pGFF->ReadFieldDWORD(pStruct, "BankID", bSuccess,
                                    INVALID_GUN_BANK);
    if (nBank == INVALID_GUN_BANK)
    {
        return 0;
    }

    resGun = pGFF->ReadFieldCResRef(pStruct, "Gun_Model", bSuccess);
    if (!resGun.IsValid())
    {
        return 0;
    }

    bSuccess = pGFF->GetStructFromStruct(&structBullet, pStruct, "Bullet");
    if (!bSuccess)
    {
        return 0;
    }

    {
        CResRef resDefault("");
        resBullet = pGFF->ReadFieldCResRef(&structBullet, "Bullet_Model", bSuccess,
                                         resDefault);
    }
    if (!resBullet.IsValid())
    {
        return 0;
    }

    bullet.m_nDamage = pGFF->ReadFieldDWORD(&structBullet, "Damage", bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_fLifeSpan = pGFF->ReadFieldFLOAT(&structBullet, "Lifespan", bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_fRateOfFire = pGFF->ReadFieldFLOAT(&structBullet, "Rate_Of_Fire",
                                              bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_fSpeed = pGFF->ReadFieldFLOAT(&structBullet, "Speed", bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_nTargetType = pGFF->ReadFieldDWORD(&structBullet, "Target_Type",
                                              bSuccess);
    if (!bSuccess)
    {
        return 0;
    }

    {
        CResRef resDefault("");
        bullet.m_resCollisionSound = pGFF->ReadFieldCResRef(&structBullet,
            "Collision_Sound", bSuccess, resDefault);
    }
    {
        CResRef resDefault("");
        resFireSound = pGFF->ReadFieldCResRef(pStruct, "Fire_Sound", bSuccess,
                                            resDefault);
    }
    CreateGunBank(nBank, resBullet, resGun, bullet, resFireSound);
    return 1;
}
// PC 0x0066F440  Xbox 0x000A8AC0
CSWMGGunBank* CSWMiniPlayer::CreateGunBank(int nBank, const CResRef& sBank,
                                           const CResRef& sGun,
                                           const CSWMGBullet& bullet,
                                           const CResRef& sFireSound)
{
    CSWMGGunBank* pGunBank = NULL;

    if (nBank < 0)
    {
        return NULL;
    }

    if (nBank >= m_lstGunBanks.num)
    {
        for (int i = m_lstGunBanks.num; i < nBank; i++)
        {
            m_lstGunBanks.Add(NULL);
        }

        pGunBank = new CSWMGGunBank(this, sBank, sGun, bullet);
        pGunBank->m_resFireSound = sFireSound;
        m_lstGunBanks.Add(pGunBank);
    }
    else if (m_lstGunBanks[nBank] == NULL)
    {
        pGunBank = new CSWMGGunBank(this, sBank, sGun, bullet);
        pGunBank->m_resFireSound = sFireSound;
        m_lstGunBanks.Insert(pGunBank, nBank);
        m_lstGunBanks.DelIndex(nBank + 1);
    }
    else
    {
        char sBuffer[64];
        sprintf(sBuffer, "CSWMiniPlayer: Recreating gun bank %d", nBank);
        return NULL;
    }

    return pGunBank;
}
// PC 0x0066FB20  Xbox 0x000A91C0
int CSWMiniEnemy::LoadGun(CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct structBullet;
    CResRef resBullet;
    CResRef resGun;
    CResRef resFireSound;
    CSWMGBullet bullet;
    CSWMGTargettingParameters params;

    int nBank = pGFF->ReadFieldDWORD(pStruct, "BankID", bSuccess,
                                    INVALID_GUN_BANK);
    if (nBank == INVALID_GUN_BANK)
    {
        return 0;
    }

    resGun = pGFF->ReadFieldCResRef(pStruct, "Gun_Model", bSuccess);
    if (!resGun.IsValid())
    {
        return 0;
    }

    params.m_fSensingRadius = pGFF->ReadFieldFLOAT(pStruct, "Sensing_Radius",
                                                 bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    params.m_fHorizontalSpread = pGFF->ReadFieldFLOAT(pStruct, "Horiz_Spread",
                                                    bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    params.m_fVerticalSpread = pGFF->ReadFieldFLOAT(pStruct, "Vert_Spread",
                                                  bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    params.m_fInaccuracy = pGFF->ReadFieldFLOAT(pStruct, "Inaccuracy", bSuccess);

    bSuccess = pGFF->GetStructFromStruct(&structBullet, pStruct, "Bullet");
    if (!bSuccess)
    {
        return 0;
    }

    {
        CResRef resDefault("");
        resBullet = pGFF->ReadFieldCResRef(&structBullet, "Bullet_Model", bSuccess,
                                         resDefault);
    }
    if (!resBullet.IsValid())
    {
        return 0;
    }

    bullet.m_nDamage = pGFF->ReadFieldDWORD(&structBullet, "Damage", bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_fLifeSpan = pGFF->ReadFieldFLOAT(&structBullet, "Lifespan", bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_fRateOfFire = pGFF->ReadFieldFLOAT(&structBullet, "Rate_Of_Fire",
                                              bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_fSpeed = pGFF->ReadFieldFLOAT(&structBullet, "Speed", bSuccess);
    if (!bSuccess)
    {
        return 0;
    }
    bullet.m_nTargetType = pGFF->ReadFieldDWORD(&structBullet, "Target_Type",
                                              bSuccess);
    if (!bSuccess)
    {
        return 0;
    }

    {
        CResRef resDefault("");
        bullet.m_resCollisionSound = pGFF->ReadFieldCResRef(&structBullet,
            "Collision_Sound", bSuccess, resDefault);
    }
    {
        CResRef resDefault("");
        resFireSound = pGFF->ReadFieldCResRef(pStruct, "Fire_Sound", bSuccess,
                                            resDefault);
    }
    CreateGunBank(nBank, resBullet, resGun, bullet, params, resFireSound);
    return 1;
}
// PC 0x0066F5F0  Xbox 0x000A8C80
CSWMGGunBank* CSWMiniEnemy::CreateGunBank(int nBank, const CResRef& sBank,
                                      const CResRef& sGun,
                                      const CSWMGBullet& bullet,
                                      const CSWMGTargettingParameters& params,
                                      const CResRef& sFireSound)
{
    CSWMGGunBank* pGunBank = NULL;

    if (nBank < 0)
    {
        return NULL;
    }

    if (nBank >= m_lstGunBanks.num)
    {
        for (int i = m_lstGunBanks.num; i < nBank; i++)
        {
            m_lstGunBanks.Add(NULL);
        }

        pGunBank = new CSWMGTargettingGunBank(this, sBank, sGun, bullet,
                                             params, GetMiniGame()->GetPlayer());
        pGunBank->m_resFireSound = sFireSound;
        m_lstGunBanks.Add(pGunBank);
    }
    else if (m_lstGunBanks[nBank] == NULL)
    {
        pGunBank = new CSWMGTargettingGunBank(this, sBank, sGun, bullet,
                                             params, GetMiniGame()->GetPlayer());
        m_lstGunBanks.Insert(pGunBank, nBank);
        m_lstGunBanks.DelIndex(nBank + 1);
    }
    else
    {
        char sBuffer[64];
        sprintf(sBuffer, "CSWMiniEnemy: Recreating gun bank %d", nBank);
        return NULL;
    }

    return pGunBank;
}
// PC 0x0066FE50  Xbox 0x000A9500
void OnAnimKeyEvent(CAurObject* pObject, char* sEvent, void* pUserData)
{
    CSWMiniGameObject* pMiniGameObject = (CSWMiniGameObject*)pUserData;
    if (strnicmp(sEvent, "custom_", 7) == 0)
    {
        sEvent += 7;
        CResRef resScript = pMiniGameObject->GetScriptName(
            CSWMiniGameObject::SCRIPT_ANIM_EVENT);
        CExoString sCustomEvent(sEvent);
        pMiniGameObject->m_pModel = pObject;
        pMiniGameObject->m_sName = sCustomEvent;
        if (resScript.IsValid())
        {
            CExoString sScript;
            resScript.CopyToString(sScript);
            unsigned long nObjectId = pMiniGameObject->m_nObjectId;
            g_pVirtualMachine->RunScript(&sScript, nObjectId, TRUE);
        }
    }
    else if (strnicmp(sEvent, "loop", 4) == 0)
    {
        CSWTrackFollower* pFollower = pMiniGameObject->AsFollower();
        if (pFollower != NULL)
        {
            if (pFollower->m_nNumLoops != CSWTrackFollower::LOOP_FOREVER)
            {
                pFollower->SetLooping(pFollower->m_nNumLoops - 1);
                float fTrackSpeed = pFollower->m_fTrackSpeed;
                pFollower->SetSpeed(fTrackSpeed);
            }
            CResRef resScript = pFollower->GetScriptName(
                CSWTrackFollower::SCRIPT_TRACK_LOOP);
            if (resScript.IsValid())
            {
                CExoString sScript;
                resScript.CopyToString(sScript);
                unsigned long nObjectId = pFollower->m_nObjectId;
                g_pVirtualMachine->RunScript(&sScript, nObjectId, TRUE);
            }
        }
    }
}
// PC 0x0066FFF0  Xbox 0x000A96B0
BOOL CSWTrackFollower::Load(CResGFF* pGFF, CResStruct* pStruct)
{
    if (SWMGTRACKFOLLOWER_DEBUG)
    {
        SafePointer<CAurObject> pModel = m_pModel;
    }
    BOOL bSuccess;
    CResList listGunBanks;
    CResStruct structChild;

    SetHitPoints(pGFF->ReadFieldDWORD(pStruct, "Hit_Points", bSuccess));
    SetMaxHitPoints(pGFF->ReadFieldDWORD(pStruct, "Max_HPs", bSuccess));
    SetSphereRadius(pGFF->ReadFieldFLOAT(pStruct, "Sphere_Radius", bSuccess, -1.0f));
    SetLooping(pGFF->ReadFieldINT(pStruct, "Num_Loops", bSuccess, LOOP_UNSPECIFIED));
    m_nBumpDamage = pGFF->ReadFieldINT(pStruct, "Bump_Damage", bSuccess);
    SetInvincibility(pGFF->ReadFieldFLOAT(pStruct, "Invince_Period", bSuccess));

    bSuccess = pGFF->GetList(&listGunBanks, pStruct, "Gun_Banks");
    if (bSuccess)
    {
        int nGunBanks = pGFF->GetListCount(&listGunBanks);
        for (int i = 0; i < nGunBanks; i++)
        {
            bSuccess = pGFF->GetListElement(&structChild, &listGunBanks, i);
            if (bSuccess)
            {
                LoadGun(pGFF, &structChild);
            }
        }
        if (nGunBanks)
        {
            AttachGuns();
        }
    }
    if (pGFF->GetStructFromStruct(&structChild, pStruct, "Scripts"))
    {
        LoadScripts(pGFF, pStruct, structChild);
    }
    if (pGFF->GetStructFromStruct(&structChild, pStruct, "Sounds"))
    {
        LoadSounds(pGFF, pStruct, structChild);
    }
    OnCreate();
    return TRUE;
}
// PC 0x006701C0  Xbox 0x000A98A0
void CSWTrackFollower::Go()
{
    if (m_pTrack != NULL && !m_bTrackPlaying)
    {
        int nModels = m_lstModels.num;
        int nAnimationFlags = Gob::ANIMATION_FLAG_TRACK_PLAYBACK;
        if (m_nNumLoops == 1)
        {
            nAnimationFlags |= Gob::ANIMATION_FLAG_NO_LOOP;
        }
        for (int i = 0; i < nModels; i++)
        {
            CAurObject* pModel = m_lstModels.element[i].m_pModel;
            pModel->RegisterCallBack(OnAnimKeyEvent, "*", this,
                                    AUR_CALLBACK_LONG_DELAY, false);
            pModel->PlayAnimation("Ready_01", 1.0f, 0, 0.0f);
        }
        if (AsPlayer() != NULL)
        {
            m_pTrack->RegisterCallBack(OnReportKey, "ReportKey", NULL,
                                      AUR_CALLBACK_LONG_DELAY, false);
            nAnimationFlags |= Gob::ANIMATION_FLAG_REPORT_KEYS;
        }
        m_pTrack->RegisterCallBack(OnAnimKeyEvent, "*", this,
                                  AUR_CALLBACK_LONG_DELAY, false);
        m_pTrack->PlayAnimation("track", m_fTrackSpeed / 100.0f,
                                nAnimationFlags, 0.0f);
        m_bTrackPlaying = 1;
        for (int i = 0; i < NUM_SOUND_SOURCES; i++)
        {
            CExoSoundSource* pSound = m_apSoundSources[i];
            if (pSound != NULL && !pSound->IsHardwarePlayingSoundPleaseDontUseThis())
            {
                pSound->SetPosition(GetPosition());
                pSound->Play();
            }
        }
    }
}
// PC 0x006702F0  Xbox 0x000A99D0
BOOL CSWMiniPlayer::Load(CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess;

    if (!CSWTrackFollower::Load(pGFF, pStruct))
    {
        return FALSE;
    }

    float fMinimumSpeed = pGFF->ReadFieldFLOAT(pStruct, "Minimum_Speed",
                                               bSuccess, -1.0f);
    if (fMinimumSpeed >= 0.0f)
    {
        m_fMinimumSpeed = fMinimumSpeed;
    }
    float fMaximumSpeed = pGFF->ReadFieldFLOAT(pStruct, "Maximum_Speed",
                                               bSuccess, 100.0f);
    if (fMaximumSpeed >= 0.0f)
    {
        m_fMaximumSpeed = fMaximumSpeed;
    }
    float fAccelSecs = pGFF->ReadFieldFLOAT(pStruct, "Accel_Secs", bSuccess,
                                            -1.0f);
    if (fAccelSecs == 0.0f)
    {
        float fAPS = fMaximumSpeed - fMinimumSpeed;
        if (fAPS >= 0.0f)
        {
            m_fAPS = fAPS;
        }
    }
    else if (fAccelSecs > 0.0f)
    {
        float fAPS = (fMaximumSpeed - fMinimumSpeed) / fAccelSecs;
        if (fAPS >= 0.0f)
        {
            m_fAPS = fAPS;
        }
    }

    m_vTunnelPos = Vector(
        pGFF->ReadFieldFLOAT(pStruct, "TunnelXPos", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "TunnelYPos", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "TunnelZPos", bSuccess));
    m_vTunnelNeg = Vector(
        pGFF->ReadFieldFLOAT(pStruct, "TunnelXNeg", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "TunnelYNeg", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "TunnelZNeg", bSuccess));
    m_vTunnelInfinite = pGFF->ReadFieldVector(pStruct, "TunnelInfinite", bSuccess,
                                              Vector(0.0f, 0.0f, 0.0f));
    SetOrigin(Vector(
        pGFF->ReadFieldFLOAT(pStruct, "Start_Offset_X", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "Start_Offset_Y", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "Start_Offset_Z", bSuccess)));
    m_vTargetOffset = Vector(
        pGFF->ReadFieldFLOAT(pStruct, "Target_Offset_X", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "Target_Offset_Y", bSuccess),
        pGFF->ReadFieldFLOAT(pStruct, "Target_Offset_Z", bSuccess));
    return TRUE;
}
// PC 0x006705F0  Xbox 0x000A9CE0
BOOL CSWMiniEnemy::Load(CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess;

    if (!CSWTrackFollower::Load(pGFF, pStruct))
    {
        return FALSE;
    }

    m_bTrigger = pGFF->ReadFieldBYTE(pStruct, "Trigger", bSuccess);
    return TRUE;
}
// PC 0x00670640  Xbox 0x000A9D30
CSWMGObstacle::CSWMGObstacle(CSWMiniGame* pMiniGame, CAurObject* pModel)
    : CSWMiniGameObject(3)
{
    m_pModel = pModel;
}
// PC 0x006706E0  Xbox 0x000A9DD0
CSWMGObstacle::~CSWMGObstacle()
{
    if (m_pModel != 0)
    {
        delete m_pModel;
    }
}

#ifdef _XBOX
#include "aurconsole.h"
ConsoleFunc ConVfInertiaScale("fInertiaScale", &fInertiaScale);
ConsoleFunc ConVbDoAcceleration("bDoAcceleration", &bDoAcceleration);
ConsoleFunc ConVfSpeed("fSpeed", &fSpeed);
#endif
