#include <math.h>
#include "nwcmodule.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "exoresman.h"
#include "nwcarea.h"
#include "nwcambientsound.h"
#include "clientexoappinternal.h"
#include "guiingame.h"
#include "nwmessage.h"
#include "swgui.h"
#include "aurcamera.h"
#include "gameobjectarray.h"
#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif
#include "worldtimer.h"
#include "swbehaviorcamera.h"
#include "swbehaviorcameracombat.h"
#include "swbehaviorcameradialog.h"
#include "swminigame.h"
#include "swparty.h"

#include "nwccreature.h"
#include "nwcanimbase.h"
#include "swmain.h"

#define NWCMODULE_DEBUG 0

const int CCameraSettings::CAMERA_ON_STICK = 0;
const int CCameraSettings::CAMERA_FREE_LOOK = 1;

BOOL lockcamera(char* szValue);

char modulereturnvalue[256];
float camerafollowmovedist = 0.0f;
int useclearlineofsight = 0;
float g_fMinDist = 5.0f;
float g_fMaxDist = 20.0f;
float g_fMinPitch = 1.0f;
float g_fMaxPitch = 50.0f;
float camerafollowangle = 30.0f;
float camerafollowspeedfactor = 1.0f;
int enablecameracollision = 1;
float fShakePeriod = 30.0f;
float fShakeMag = 20.0f;
// PC 0x0069AD60 GOG 0x0069AB10 Xbox 0x00066150
CSWCModule::CSWCModule()
    : CGameObject(CGameObject::OBJECT_TYPE_MODULE, OBJECT_INVALID)
{
    m_vPlayerPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vCameraPosition = Vector(0.0f, 0.0f, 0.0f);
    m_pModuleCamera = NULL;
    m_nModuleCameraId = 0;
    m_pArea = NULL;
    m_nCameraType = CAMERA_UNINITIALIZED;
    m_bCameraMoved = FALSE;
    m_bCameraFollowTurning = FALSE;
    m_bCameraFollowPaused = FALSE;
    m_vViewFollowOffset = Vector(0.0f, 0.0f, 1.0f);
    m_oidCameraTarget = CGameObjectArray::INVALIDOBJID;
    m_fCameraDistance = 0.0f;
    m_fCameraYaw = 0.0f;
    m_fCameraPitch = 0.0f;
    m_nCameraTurnPreference = 0;
    m_bCameraCollisionChanged = FALSE;
    m_fCameraTilt = 0.0f;
    m_fCameraTurn = 0.0f;
    m_fCameraZoom = 0.0f;
    m_sModuleTitle = "";
    m_nTimeYear = CWorldTimer::DEFAULT_YEAR;
    m_nTimeMonth = 1;
    m_nTimeDay = 1;
    m_nMinutesPerHour = 5;
    m_nTimeHour = 0;
    m_nTimeOfDayState = TIME_DEFAULT;
    m_fTimeOfDay = 0.0f;
    m_fTimeOfDayHours = 0.0f;
    m_nCameraMode = 0;
    m_nCameraModeTime = 0;
    m_nCameraModeDelay = 0;
    m_bCameraModePending = FALSE;
    m_bCameraModeChanged = FALSE;
    m_nCameraShakeTime = 0;
    m_nCameraShakeAmount = 0;
    m_nCameraShakeDelay = 0;
    m_bCameraShakeChanged = TRUE;
    m_nCameraBumpTime = 0;
    m_nCameraBumpDelay = 0;
    m_bCameraBumpChanged = TRUE;
    m_bPlayerWasIdle = TRUE;
    m_bCameraTurnChanged = FALSE;
    m_bCameraZoomChanged = FALSE;
    m_bCameraTiltChanged = FALSE;
    m_cameraSettings.m_bValid = FALSE;
    m_pAnimatedCamera = NULL;
    m_nLastCameraMode = CAMERA_UNINITIALIZED;
}
// PC 0x006963F0 GOG 0x006961A0 Xbox 0x00061950
inline BOOL CSWCObject::IsModelLoaded()
{
    if (m_pAnimBase != NULL &&
        m_pAnimBase->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN) != NULL)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x00696410 GOG 0x006961C0 Xbox 0x00061970
inline Vector CSWCameraOnAStick::GetPosition()
{
    if (m_pCamera != NULL)
    {
        return m_pCamera->GetPosition();
    }
    return Vector();
}
// PC 0x00696440 GOG 0x006961F0 Xbox 0x000619B0
void CSWCameraOnAStick::SetPosition(Vector vPosition)
{
    if (m_pCamera != NULL)
    {
        m_pCamera->SetPosition(vPosition);
    }
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CSWCModule::UnloadModule()
{
}

// Dead code: not in the PC executable
BOOL CSWCModule::CanUpdate()
{
    if (m_pArea != NULL && m_pModuleCamera != NULL)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x00696470 GOG 0x00696220 Xbox 0x000619F0
int CSWCModule::LoadModule()
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();

    m_pArea = new CSWCArea;
    if (m_pArea != NULL)
    {
        if (m_pModuleCamera == NULL)
        {
            m_pModuleCamera = NewCAurCamera("camera");
        }
        if (m_pModuleCamera == NULL)
        {
            delete m_pArea;
            m_pArea = NULL;
            return 0;
        }

        m_pModuleCamera->SetClipDist(0.1f, 10000.0f);
        g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(
            CClientOptions::CAMERA_MODE_ON_A_STICK);

        m_sModuleName = pMessage->ReadCExoString();
        m_sModuleTitle = pMessage->ReadCExoLocStringClient(CResRef(), NULL);
        m_nMinutesPerHour = pMessage->ReadBYTE(8);
        m_resHak = pMessage->ReadCResRef();
        m_resStartMovie = pMessage->ReadCResRef();
        g_pAppManager->GetClientExoApp()->GetWorldTimer()->SetMinutesPerHour(
            m_nMinutesPerHour);

        if (m_resHak != "")
        {
            CExoString sHakFile;
            sHakFile = "HAK:";
            sHakFile = sHakFile + CExoString((char*)m_resHak.GetResRef(), 16);
            if (!g_pExoResMan->AddEncapsulatedResourceFile(
                    sHakFile, CExoResMan::PRIORITY_MODULE))
            {
                delete m_pModuleCamera;
                m_pModuleCamera = NULL;
                delete m_pArea;
                m_pArea = NULL;
                return 0;
            }
        }

        if (!pMessage->MessageReadOverflow(1) &&
            !pMessage->MessageReadUnderflow(1))
        {
            g_pAppManager->GetClientExoApp()->SetLoadScreenByModuleName(m_sModuleName);
            g_pAppManager->GetClientExoApp()->ShowLoadScreen(TRUE, TRUE, FALSE);
            g_pAppManager->GetClientExoApp()->SetLoadBarProgress(
                g_pAppManager->GetClientExoApp()->GetLoadStep(1) +
                g_pAppManager->GetClientExoApp()->GetLoadStep(0), TRUE);
            UpdateScreen(0.033333335f, FALSE, FALSE);
            return 1;
        }

        delete m_pModuleCamera;
        m_pModuleCamera = NULL;
        delete m_pArea;
        m_pArea = NULL;
    }
    return 0;
}
// PC 0x006967E0 GOG 0x00696590 Xbox 0x00061CC0
void CSWCModule::SetCameraFollow(OBJECT_ID oidTarget, BOOL bSnap)
{
    CSWCCreature* pCreature;
    CSWCameraOnAStick* pOnAStick;
    CSWCObject* pObject;
    CSWCObject* pFollowed;
    CAurObject* pModel;
    OBJECT_ID oidPrevious;

    if (g_pAppManager->m_pClientExoApp->GetCombatMode() == 0)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();

        if (m_nCameraType == 3)
        {
            pCreature = pApp->GetCreatureByGameObjectID(oidTarget);
            if (pCreature != NULL)
            {
                pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
                    m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
                if (pOnAStick == NULL)
                {
                    pOnAStick =
                        new CSWCameraOnAStick(m_pModuleCamera->AsCAurObject(),
                                              pCreature->GetCameraFollowPart());
                    m_pModuleCamera->SetBehavior(pOnAStick);
                }
                Vector vPosition = pOnAStick->GetPosition();
                pOnAStick->m_nHeightMode = pCreature->GetFollowingBody();
                pOnAStick->m_fPitch =
                    pCreature->GetHeadHeightOffset() + pCreature->GetCameraOffset();
                pOnAStick->ChangeTarget(pCreature->GetCameraFollowPart(),
                                        bSnap);
                m_oidCameraTarget = oidTarget;
                if (!bSnap)
                {
                    pOnAStick->SetPosition(vPosition);
                    Vector vLast = vPosition;
                    pOnAStick->m_vLastPosition = vLast;
                }
            }
        }
        else
        {
            pObject = pApp->GetGameObject(oidTarget);
            if (pObject != NULL)
            {
                pFollowed = pObject->AsSWCObject();
                if (pFollowed != NULL)
                {
                    pModel = pFollowed->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
                    if (pModel != NULL)
                    {
                        oidPrevious = m_oidCameraTarget;
                        m_oidCameraTarget = oidTarget;
                        m_bCameraCollisionChanged = bSnap;
                        if (m_pModuleCamera != NULL)
                        {
                            m_pModuleCamera->SetFollow(pModel);
                            m_vCameraPosition = pModel->GetPosition();
                            CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
                            if (pBehavior != NULL)
                            {
                                CAurBehaviorCameraFollow* pFollow =
                                    pBehavior->AsBehaviorCameraFollow();
                                if (pFollow != NULL)
                                {
                                    pFollow->m_fPitch = g_fMaxPitch;
                                    pFollow->m_fSpring = 750.0f;
                                    if (lockcamera(NULL))
                                    {
                                        pFollow->m_fClampPitch = 1.0f;
                                        pFollow->m_fClampDistance = 1.0f;
                                    }
                                    pFollow->m_fMinPitch = g_fMinPitch;
                                    pFollow->m_fMaxPitch = g_fMaxPitch;
                                    pFollow->m_fMinDistance =
                                        g_fMinDist;
                                    pFollow->m_fMaxDistance =
                                        g_fMaxDist;
                                    if (m_fCameraDistance != 0.0f)
                                    {
                                        pFollow->m_fDistance =
                                            m_fCameraDistance;
                                        pFollow->m_fYaw = m_fCameraYaw;
                                        pFollow->m_fPitch = m_fCameraPitch;
                                    }
                                    pFollow->m_vOffset = m_vViewFollowOffset;
                                }
                            }
                            pApp = g_pAppManager->GetClientExoApp();
                            pCreature =
                                pApp->GetCreatureByGameObjectID(oidPrevious);
                            if (pCreature != NULL)
                            {
                                pCreature->UpdateShadowBlob();
                            }
                            if (pFollowed->AsSWCCreature() != NULL)
                            {
                                pFollowed->AsSWCCreature()->UpdateShadowBlob();
                            }
                        }
                    }
                }
            }
        }
    }
}
// PC 0x00696AD0 GOG 0x00696880 Xbox 0x00061FB0
void CSWCModule::TiltCamera(float fTilt)
{
    CAurBehavior* pResult;
    CAurBehavior* pBehavior;
    CAurBehaviorCameraFollow* pFollow;

    if (m_nCameraType == 3)
    {
        pResult = m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK);
        if (pResult != NULL)
        {
            reinterpret_cast<CSWCameraOnAStick*>(pResult)->m_fTilt = fTilt;
        }
    }
    else if (m_nCameraType == 5)
    {
        pResult = m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_FREELOOK);
        if (pResult != NULL)
        {
            reinterpret_cast<CSWCameraFreeLook*>(pResult)->m_fTiltInput = fTilt;
        }
    }
#ifndef _XBOX
    else if (m_nCameraType == 7)
    {
        pResult = m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_NAVIGATE);
        if (pResult != NULL)
        {
            reinterpret_cast<CSWCameraNavigate*>(pResult)->m_fTilt =
                fTilt * -60.0f;
        }
    }
#endif
    else
    {
        if (m_pModuleCamera != NULL)
        {
            pBehavior = m_pModuleCamera->GetBehavior(-1);
            if (pBehavior != NULL)
            {
                pFollow = pBehavior->AsBehaviorCameraFollow();
                if (pFollow != NULL)
                {
                    pFollow->m_fTilt += fTilt;
                    m_fCameraTilt = pFollow->m_fTilt;
                }
            }
        }
        BOOL bChanged;
        if (fTilt != 0.0f)
        {
            bChanged = TRUE;
        }
        else
        {
            bChanged = FALSE;
        }
        m_bCameraMoved |= bChanged;
    }
}

#ifndef _XBOX
void CSWCModule::AcclTiltCamera(float fTilt)  // PC 0x00696BC0 GOG 0x00696970
{
    int nCameraType;
    CAurBehavior* pBehavior;

    nCameraType = m_nCameraType;
    if (nCameraType == 3)
    {
        pBehavior = m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK);
        if (pBehavior != NULL)
        {
            reinterpret_cast<CSWCameraOnAStick*>(pBehavior)->m_fTilt = fTilt;
        }
    }
    else if (nCameraType == 5)
    {
        pBehavior = m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_FREELOOK);
        if (pBehavior != NULL)
        {
            reinterpret_cast<CSWCameraFreeLook*>(pBehavior)->m_fTiltAcceleration =
                -fTilt;
        }
    }
    else if (nCameraType == 7)
    {
        m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_NAVIGATE);
    }
}

#endif
// PC 0x00696C30 GOG 0x006969E0 Xbox 0x00062080
void CSWCModule::TurnCamera(float fTurn, float fTimeStep)
{
    if (g_pAppManager->GetClientExoApp()->GetCombatMode() != 0)
    {
        CSWBehaviorCameraCombat* pCombat =
            reinterpret_cast<CSWBehaviorCameraCombat*>(
                m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_COMBAT));
        if (pCombat != NULL)
        {
#ifdef _XBOX
            pCombat->m_fTurn = fTurn;
#else
            pCombat->m_fTurnAcceleration = 0.0f;
            pCombat->SetTurn(-fTurn);
#endif
        }
    }
    else if (m_nCameraType == CAMERA_ON_A_STICK)
    {
        CSWCameraOnAStick* pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
        if (pOnAStick != NULL)
        {
#ifdef _XBOX
            pOnAStick->m_fTurn = fTurn;
#else
            pOnAStick->m_fTurn = fTurn;
            pOnAStick->m_fTurnAcceleration = 0.0f;
#endif
        }
    }
    else if (m_nCameraType == CAMERA_FREE_LOOK)
    {
        CSWCameraFreeLook* pFreeLook = reinterpret_cast<CSWCameraFreeLook*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_FREELOOK));
        if (pFreeLook != NULL)
        {
#ifdef _XBOX

            float fSpeed = pFreeLook->m_fRotateSpeed;
            fSpeed *= fTimeStep;
            fTurn = fSpeed * fTurn;
#else
            float fTurnRate = max(-30.0f, min(30.0f, fTurn * 0.5f));
            float fSpeed = pFreeLook->m_fRotateSpeed;
            fSpeed *= fTimeStep;
            fTurn = -(fSpeed * fTurnRate);
#endif
            CSWCCreature* pCreature =
                g_pAppManager->GetClientExoApp()->GetPlayerCreature();
            if (pCreature != NULL)
            {
#ifdef _XBOX
                Quaternion qOrientation = pointto(pCreature->m_vOrientation);
                qOrientation = YawPitchRoll(Yaw(qOrientation) + fTurn,
                                            Pitch(qOrientation),
                                            Roll(qOrientation));
#else
                pCreature->m_fFreeLookTurn = 0.0f;
                Quaternion qOrientation = pointto(pCreature->m_vOrientation);
                qOrientation = YawPitchRoll(Yaw(qOrientation) + fTurn,
                                            Pitch(qOrientation),
                                            Roll(qOrientation));
#endif
                pCreature->SetOrientation(qOrientation.zdir());
                if (pCreature->GetServerCreature() != NULL)
                {
                    pCreature->GetServerCreature()->SetOrientation(
                        qOrientation.zdir());
                }
            }
        }
    }
#ifndef _XBOX
    else if (m_nCameraType == CAMERA_NAVIGATE)
    {
        CSWCameraNavigate* pNavigate = reinterpret_cast<CSWCameraNavigate*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_NAVIGATE));
        if (pNavigate != NULL)
        {
            pNavigate->m_fTurn = fTurn * -60.0f;
        }
    }
#endif
    else
    {
        if (m_pModuleCamera != NULL)
        {
            CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
            if (pBehavior != NULL)
            {
                CAurBehaviorCameraFollow* pFollow =
                    pBehavior->AsBehaviorCameraFollow();
                if (pFollow != NULL)
                {
                    pFollow->m_fTurn += fTurn;
                    m_fCameraTurn = pFollow->m_fTurn;
                }
            }
        }
        if (fTurn != 0.0f)
        {
            BOOL bChanged = TRUE;
            m_bCameraTurnChanged = bChanged;
            m_bCameraMoved |= bChanged;
        }
    }
}
// PC 0x00696EB0 GOG 0x00696C60
void CSWCModule::AcclTurnCamera(float fTurn, float fTimeStep)
{
    CSWBehaviorCameraCombat* pCombat;
    CSWCCreature* pCreature;
    CAurBehaviorCameraFollow* pFollow;
    CAurBehavior* pBehavior;

    if (g_pAppManager->GetClientExoApp()->GetCombatMode() != 0)
    {
        pCombat = reinterpret_cast<CSWBehaviorCameraCombat*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_COMBAT));
        if (pCombat != NULL)
        {
#ifndef _XBOX
            pCombat->SetTurn(0.0f);
            pCombat->m_fTurnAcceleration = -fTurn;
#endif
        }
    }
    else if (m_nCameraType == 3)
    {
        CSWCameraOnAStick* pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
        if (pOnAStick != NULL)
        {
#ifndef _XBOX
            pOnAStick->m_fTurn = 0;
            pOnAStick->m_fTurnAcceleration = fTurn;
#endif
        }
    }
    else if (m_nCameraType == 5)
    {
        CSWCameraFreeLook* pFreeLook = reinterpret_cast<CSWCameraFreeLook*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_FREELOOK));
        if (pFreeLook != NULL)
        {
            pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
            if (pCreature != NULL)
            {
#ifndef _XBOX
                pCreature->m_fFreeLookTurn = -fTurn;
#endif
            }
        }
    }
    else if (m_nCameraType == 7)
    {
        CSWCameraNavigate* pNavigate = reinterpret_cast<CSWCameraNavigate*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_NAVIGATE));
        if (pNavigate != NULL)
        {
            pNavigate->m_fTurn = fTurn * -60.0f;
        }
    }
    else
    {
        if (m_pModuleCamera != NULL)
        {
            pBehavior = m_pModuleCamera->GetBehavior(-1);
            if (pBehavior != NULL)
            {
                pFollow = pBehavior->AsBehaviorCameraFollow();
                if (pFollow != NULL)
                {
                    pFollow->m_fTurn += fTurn;
                    m_fCameraTurn = pFollow->m_fTurn;
                }
            }
        }
        if (fTurn != 0.0f)
        {
            BOOL bChanged = TRUE;
            m_bCameraTurnChanged = bChanged;
            m_bCameraMoved |= bChanged;
        }
    }
}
// PC 0x00696FF0 GOG 0x00696DA0 Xbox 0x00062360
void CSWCModule::ZoomCamera(float fZoom)
{

    if (m_pModuleCamera != NULL)
    {
        CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
        if (pBehavior != NULL)
        {
            CAurBehaviorCameraFollow* pFollow = pBehavior->AsBehaviorCameraFollow();
            if (pFollow != NULL)
            {
                pFollow->m_fSpeed += fZoom;
                m_fCameraZoom = pFollow->m_fSpeed;
            }
        }
    }
    if (fZoom != 0.0f)
    {
        BOOL bChanged = TRUE;
        m_bCameraZoomChanged = bChanged;
        m_bCameraMoved |= bChanged;
    }
}

// Dead code: not in the PC executable
void CSWCModule::AdjustCameraClipRange(float fNearAdjust, float fFarAdjust)
{
    if (m_pArea != NULL && m_pArea->m_pScene != NULL)
    {
        float fNear;
        float fFar;
        m_pModuleCamera->GetClipDist(fNear, fFar);
        m_pModuleCamera->SetClipDist(fNear, fFar + fFarAdjust);
        m_pArea->m_pScene->GetFogRange(fNear, fFar);
        m_pArea->m_pScene->SetFogRange(fNear, fFar + fFarAdjust);
        m_bCameraMoved = TRUE;
    }
}
// PC 0x00697060 GOG 0x00696E10 Xbox 0x000623D0
void CSWCModule::ScrollCamera(Vector vScroll)
{
    Vector vPosition;

    if (!(vScroll * vScroll <= 0.00001f))
    {
        vPosition = m_pModuleCamera->GetPosition();
        vPosition += vScroll;
        m_pModuleCamera->SetPosition(vPosition);
        m_bCameraMoved = TRUE;
    }
}
// PC 0x00697110 GOG 0x00696EC0 Xbox 0x000624B0
int CSWCModule::GetNextCameraPosition(float fTimeStep, Vector* pPosition)
{
    Quaternion qTarget;

    if (m_pModuleCamera == NULL)
    {
        return 0;
    }
    CSWCObject* pObject =
        g_pAppManager->GetClientExoApp()->GetGameObject(m_oidCameraTarget);
    if (pObject == NULL)
    {
        return 0;
    }
    CSWCObject* pFollowed = pObject->AsSWCObject();
    if (pFollowed == NULL)
    {
        return 0;
    }
    CAurObject* pModel = pFollowed->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
    if (pModel == NULL)
    {
        return 0;
    }

    float fYaw = m_pModuleCamera->GetYaw() + fTimeStep * m_fCameraTurn;
    float fPitch = m_pModuleCamera->GetPitch() + fTimeStep * m_fCameraTilt;
    float fDistance = m_pModuleCamera->GetDist() *
                      powf(2.0f, fTimeStep * m_fCameraZoom * -0.5f);
    fPitch = max(g_fMinPitch, min(fPitch, g_fMaxPitch));
    fDistance =
        max(g_fMinDist, min(fDistance, g_fMaxDist));

    float fSpring = 1.0f - powf(0.5f, fTimeStep * 750.0f);
    Vector vPosition;
    vPosition = (1.0f - fSpring) * m_vCameraPosition +
                fSpring * (m_vViewFollowOffset + pModel->GetPosition());
    qTarget = YawPitchRoll(fYaw, fPitch, 0.0f);
    Quaternion qOrientation;
    qOrientation = normalize(
        slerp(m_pModuleCamera->GetOrientation(), qTarget, fSpring));
    Vector vOffset = qOrientation.zdir() * fDistance;
    m_vCameraPosition = vPosition;
    *pPosition = vPosition + vOffset;
    return 1;
}
// PC 0x00697460 GOG 0x00697210 Xbox 0x000628A0
void CSWCModule::SetTimeOfDayState(unsigned char nState, unsigned long nTime)
{
    CSWCArea* pArea;
    CSWCArea* pCurrentArea;
    int nMinutesPerHour;

    pArea = m_pArea;
    if (pArea != NULL)
    {
        switch (nState)
        {
        case 1:
            pArea->SetAsDay();
            break;
        case 2:
            pArea->SetAsNight();
            break;
        case 3:
            pArea->SetAsNight();
            m_pArea->SetAsDawn();
            break;
        case 4:
            pArea->SetAsDay();
            m_pArea->SetAsDusk();
            break;
        }
    }
    if (m_nTimeOfDayState != nState)
    {
        pCurrentArea = m_pArea;
        m_nTimeOfDayState = nState;
        if (pCurrentArea != NULL)
        {
            pCurrentArea->UpdateSoundObjectsTimeOfDay();
            m_pArea->m_pAmbientSound->UpdateTimeOfDay();
        }
    }
    nMinutesPerHour = m_nMinutesPerHour;
    m_fTimeOfDay = nTime * 0.001f;
    m_fTimeOfDayHours = nMinutesPerHour * 60.0f;
}

// Dead code: not in the PC executable
void CSWCModule::UpdateCameraModeNormal()  // Xbox 0x00062CF0
{
    CAurBehavior* pBehavior;
    CAurBehaviorCameraFollow* pFollow;
    float fNear;
    float fFar;

    if (m_bCameraModeChanged)
    {
        pBehavior = m_pModuleCamera->GetBehavior(-1);
        if (pBehavior != NULL)
        {
            pFollow = pBehavior->AsBehaviorCameraFollow();
            if (pFollow != NULL)
            {
                pFollow->m_fMinDistance = 5.0f;
                pFollow->m_fMaxDistance = 20.0f;
                pFollow->m_fMinPitch = 1.0f;
                pFollow->m_fMaxPitch = 50.0f;
                g_fMinDist = 5.0f;
                g_fMaxDist = 20.0f;
                g_fMinPitch = 1.0f;
                g_fMaxPitch = 50.0f;
                m_vViewFollowOffset = Vector(0.0f, 0.0f, 1.0f);
                pFollow->m_vOffset = m_vViewFollowOffset;
                m_pModuleCamera->GetClipDist(fNear, fFar);
                m_pModuleCamera->SetClipDist(fNear, 45.0f);
                pFollow->m_fDistance = 20.0f;
                pFollow->m_fPitch = 50.0f;
                m_bCameraModeChanged = FALSE;
            }
        }
    }
}

// Dead code: not in the PC executable
void CSWCModule::UpdateCameraModeSW(float fTimeStep)
{
    CAurScene* pScene = NULL;
    if (m_pArea != NULL)
    {
        pScene = m_pArea->m_pScene;
    }
    CSWCCreature* pPlayer =
        g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pScene != NULL && pPlayer != NULL)
    {
        CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
        CAurBehaviorCameraFollow* pFollow;
        if (pBehavior != NULL)
        {
            pFollow = pBehavior->AsBehaviorCameraFollow();
        }
        else
        {
            pFollow = NULL;
        }
        if (m_bCameraModeChanged && pFollow != NULL)
        {
            pFollow->m_fMinDistance = 6.5f;
            pFollow->m_fMaxDistance = 6.5f;
            pFollow->m_fMinPitch = 1.0f;
            pFollow->m_fMaxPitch = 62.0f;
            g_fMinDist = 6.5f;
            g_fMaxDist = 6.5f;
            g_fMinPitch = 1.0f;
            g_fMaxPitch = 62.0f;
            m_vViewFollowOffset = Vector(0.0f, 0.0f, 1.0f);
            pFollow->m_vOffset = m_vViewFollowOffset;
            float fNear;
            float fFar;
            m_pModuleCamera->GetClipDist(fNear, fFar);
            m_pModuleCamera->SetClipDist(fNear, 45.0f);
            pFollow->m_fDistance = 6.5f;
            pFollow->m_fPitch = 62.0f;
            m_bCameraModeChanged = FALSE;
        }
        if (pPlayer->GetCurrentAnimation() == 10002 ||
            pPlayer->GetCurrentAnimation() == 10003 ||
            pPlayer->GetCurrentAnimation() == 10004 ||
            pPlayer->GetCurrentAnimation() == 10078 ||
            pPlayer->GetCurrentAnimation() == 10079 ||
            pPlayer->GetCurrentAnimation() == 10084 ||
            pPlayer->GetCurrentAnimation() == 10085 ||
            pPlayer->GetCurrentAnimation() == 10086 ||
            pPlayer->GetCurrentAnimation() == 10087)
        {
            if (m_bCameraMoved)
            {
                m_bCameraFollowPaused = TRUE;
            }
            else
            {
                m_bCameraFollowPaused = FALSE;
            }
            if (!m_bCameraFollowPaused && !m_bCameraMoved)
            {
                Vector vOldDirection = m_vPlayerPosition - m_pModuleCamera->GetPosition();
                Vector vNewDirection = pPlayer->m_vPosition - m_pModuleCamera->GetPosition();
                if (vOldDirection * vOldDirection > 0.00001f)
                {
                    vOldDirection = normalize(vOldDirection);
                }
                else
                {
                    vOldDirection = Vector(0.0f, 1.0f, 0.0f);
                }
                if (vNewDirection * vNewDirection > 0.00001f)
                {
                    vNewDirection = normalize(vNewDirection);
                }
                else
                {
                    vNewDirection = Vector(1.0f, 0.0f, 0.0f);
                }
                float fOldYaw = Yaw(vOldDirection);
                float fNewYaw = Yaw(vNewDirection);
                float fDelta = fNewYaw - fOldYaw;
                while (fDelta < -180.0f)
                {
                    fDelta += 360.0f;
                }
                while (fDelta > 180.0f)
                {
                    fDelta -= 360.0f;
                }
                float fTurn = fDelta < 0.0f ? -90.0f : 90.0f;
                float fRemainingDelta = fNewYaw - (fTimeStep * fTurn + fOldYaw);
                while (fRemainingDelta < -180.0f)
                {
                    fRemainingDelta += 360.0f;
                }
                while (fRemainingDelta > 180.0f)
                {
                    fRemainingDelta -= 360.0f;
                }
                if (fTurn > 0.0001f && fRemainingDelta < 0.0001f ||
                    fTurn < 0.0001f && fRemainingDelta > 0.0001f)
                {
                    fTurn = (fNewYaw - fOldYaw) / fTimeStep;
                }
                if (pFollow != NULL)
                {
                    pFollow->m_fTurn = fTurn;
                }
                m_bCameraMoved = TRUE;
                m_bCameraFollowTurning = TRUE;
            }
            m_vPlayerPosition = pPlayer->m_vPosition;
        }
        else
        {
            m_vPlayerPosition = pPlayer->m_vPosition;
            if (m_bCameraMoved)
            {
                m_bCameraFollowPaused = TRUE;
                m_bCameraFollowTurning = FALSE;
            }
        }
    }
}

// PC 0x00697520 GOG 0x006972D0 Xbox 0x00062960
void CSWCModule::UpdateCameraModeChaseCam()
{
    CAurBehavior* pBehavior;
    CAurBehaviorCameraFollow* pFollow;
    float fCameraYaw;
    float fDelta;

    pBehavior = m_pModuleCamera->GetBehavior(-1);
    if (pBehavior != NULL)
    {
        pFollow = pBehavior->AsBehaviorCameraFollow();
    }
    else
    {
        pFollow = NULL;
    }
    CAurScene* pScene = NULL;
    if (m_pArea != NULL)
    {
        pScene = m_pArea->m_pScene;
    }
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pScene != NULL && pPlayer != NULL)
    {
        if (m_bCameraModeChanged)
        {
            pBehavior = m_pModuleCamera->GetBehavior(-1);
            if (pBehavior != NULL)
            {
                CAurBehaviorCameraFollow* pFollowMode = pBehavior->AsBehaviorCameraFollow();
                if (pFollowMode != NULL)
                {
                    pFollowMode->m_fMinDistance = 5.0f;
                    pFollowMode->m_fMaxDistance = 20.0f;
                    pFollowMode->m_fMinPitch = 1.0f;
                    pFollowMode->m_fMaxPitch = 50.0f;
                    g_fMinDist = 5.0f;
                    g_fMaxDist = 20.0f;
                    g_fMinPitch = 1.0f;
                    g_fMaxPitch = 50.0f;
                    m_vViewFollowOffset = Vector(0.0f, 0.0f, 1.0f);
                    pFollowMode->m_vOffset = m_vViewFollowOffset;
                    float fNear;
                    float fFar;
                    m_pModuleCamera->GetClipDist(fNear, fFar);
                    m_pModuleCamera->SetClipDist(fNear, 45.0f);
                    pFollowMode->m_fDistance = 20.0f;
                    pFollowMode->m_fPitch = 50.0f;
                    m_bCameraModeChanged = FALSE;
                }
            }
        }
        if (pPlayer->GetCurrentAnimation() == 10002 ||
            pPlayer->GetCurrentAnimation() == 10003 ||
            pPlayer->GetCurrentAnimation() == 10004 ||
            pPlayer->GetCurrentAnimation() == 10078 ||
            pPlayer->GetCurrentAnimation() == 10079 ||
            pPlayer->GetCurrentAnimation() == 10084 ||
            pPlayer->GetCurrentAnimation() == 10085 ||
            pPlayer->GetCurrentAnimation() == 10086 ||
            pPlayer->GetCurrentAnimation() == 10087)
        {
            if (m_bPlayerWasIdle)
            {
                m_bCameraFollowPaused = FALSE;
                m_bPlayerWasIdle = FALSE;
            }
        }
        else
        {
            m_vPlayerPosition = pPlayer->m_vPosition;
            m_bPlayerWasIdle = TRUE;
        }
        if (m_bCameraMoved)
        {
            m_bCameraFollowPaused = TRUE;
            m_bCameraFollowTurning = FALSE;
        }
        if (!m_bCameraFollowPaused && !m_bCameraMoved)
        {
            fCameraYaw = Yaw(m_pModuleCamera->GetOrientation());
            fDelta = Yaw(pPlayer->m_vOrientation) - fCameraYaw;
            while (fDelta < -180.0f)
            {
                fDelta += 360.0f;
            }
            while (fDelta > 180.0f)
            {
                fDelta -= 360.0f;
            }
            if (pPlayer->m_nCombatState == 0)
            {
                if (fDelta > 90.0f && m_nCameraTurnPreference == CAMERA_TURN_PREFER_NEGATIVE)
                {
                    fDelta = -90.0f;
                }
                else if (fDelta < -90.0f && m_nCameraTurnPreference == CAMERA_TURN_PREFER_POSITIVE)
                {
                    fDelta = 90.0f;
                }
            }
            if (fabs(fDelta) > 1.0f)
            {
                if (fabs(fDelta) > camerafollowangle &&
                        !m_bCameraFollowTurning ||
                    m_bCameraFollowTurning)
                {
                    if (fDelta > 90.0f)
                    {
                        fDelta = 90.0f;
                    }
                    else if (fDelta < -90.0f)
                    {
                        fDelta = -90.0f;
                    }
                    if (pFollow != NULL)
                    {
                        pFollow->m_fTurn = camerafollowspeedfactor * fDelta;
                    }
                    m_bCameraMoved = TRUE;
                    m_bCameraFollowTurning = TRUE;
                }
            }
            else
            {
                m_bCameraFollowTurning = FALSE;
            }
        }
    }
}
// PC 0x006978A0 GOG 0x00697650 Xbox 0x00062CF0
void CSWCModule::UpdateCameraModeBG()
{
    CAurBehavior* pBehavior;
    CAurBehaviorCameraFollow* pFollow;
    float fNear;
    float fFar;

    if (m_bCameraModeChanged)
    {
        pBehavior = m_pModuleCamera->GetBehavior(-1);
        if (pBehavior != NULL)
        {
            pFollow = pBehavior->AsBehaviorCameraFollow();
            if (pFollow != NULL)
            {
                pFollow->m_fMinDistance = 5.0f;
                pFollow->m_fMaxDistance = 20.0f;
                pFollow->m_fMinPitch = 1.0f;
                pFollow->m_fMaxPitch = 50.0f;
                g_fMinDist = 5.0f;
                g_fMaxDist = 20.0f;
                g_fMinPitch = 1.0f;
                g_fMaxPitch = 50.0f;
                m_vViewFollowOffset = Vector(0.0f, 0.0f, 1.0f);
                pFollow->m_vOffset = m_vViewFollowOffset;
                m_pModuleCamera->GetClipDist(fNear, fFar);
                m_pModuleCamera->SetClipDist(fNear, 45.0f);
                pFollow->m_fDistance = 20.0f;
                pFollow->m_fPitch = 50.0f;
                m_bCameraModeChanged = FALSE;
            }
        }
    }
}
// PC 0x006979B0 GOG 0x00697760 Xbox 0x00062E10
void CSWCModule::UpdateCameraModeEQ(float fTimeStep)
{
    CAurScene* pScene = NULL;
    if (m_pArea != NULL)
    {
        pScene = m_pArea->m_pScene;
    }
    CSWCCreature* pPlayer =
        g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pScene != NULL && pPlayer != NULL)
    {
        CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
        CAurBehaviorCameraFollow* pFollow;
        if (pBehavior != NULL)
        {
            pFollow = pBehavior->AsBehaviorCameraFollow();
        }
        else
        {
            pFollow = NULL;
        }
        if (m_bCameraModeChanged && pFollow != NULL)
        {
            pFollow->m_fMinDistance = 6.0f;
            pFollow->m_fMaxDistance = 6.0f;
            pFollow->m_fMinPitch = 1.0f;
            pFollow->m_fMaxPitch = 62.0f;
            g_fMinDist = 6.0f;
            g_fMaxDist = 6.0f;
            g_fMinPitch = 1.0f;
            g_fMaxPitch = 62.0f;
            m_vViewFollowOffset = Vector(0.0f, 0.0f, 2.0f);
            pFollow->m_vOffset = m_vViewFollowOffset;
            float fNear;
            float fFar;
            m_pModuleCamera->GetClipDist(fNear, fFar);
            m_pModuleCamera->SetClipDist(fNear, 45.0f);
            pFollow->m_fDistance = 6.0f;
            pFollow->m_fPitch = 62.0f;
            m_bCameraModeChanged = FALSE;
        }
        if (pPlayer->GetCurrentAnimation() == 10002 ||
            pPlayer->GetCurrentAnimation() == 10003 ||
            pPlayer->GetCurrentAnimation() == 10004 ||
            pPlayer->GetCurrentAnimation() == 10078 ||
            pPlayer->GetCurrentAnimation() == 10079 ||
            pPlayer->GetCurrentAnimation() == 10084 ||
            pPlayer->GetCurrentAnimation() == 10085 ||
            pPlayer->GetCurrentAnimation() == 10086 ||
            pPlayer->GetCurrentAnimation() == 10087)
        {
            if (m_bPlayerWasIdle)
            {
                m_bCameraFollowPaused = FALSE;
                m_bPlayerWasIdle = FALSE;
            }
        }
        else
        {
            m_vPlayerPosition = pPlayer->m_vPosition;
            m_bPlayerWasIdle = TRUE;
        }
        if (m_bCameraMoved)
        {
            m_bCameraFollowPaused = TRUE;
            m_bCameraFollowTurning = FALSE;
        }
        if (!m_bCameraFollowPaused && !m_bCameraMoved)
        {
            float fCameraYaw = m_pModuleCamera->GetYaw();
            float fPlayerYaw = Yaw(pPlayer->m_vOrientation);
            float fDelta = fPlayerYaw - fCameraYaw;
            while (fDelta < -180.0f)
            {
                fDelta += 360.0f;
            }
            while (fDelta > 180.0f)
            {
                fDelta -= 360.0f;
            }
            if (pPlayer->m_nCombatState == 0)
            {
                if (fDelta > 90.0f &&
                    m_nCameraTurnPreference == CAMERA_TURN_PREFER_NEGATIVE)
                {
                    fDelta = -90.0f;
                }
                else if (fDelta < -90.0f &&
                         m_nCameraTurnPreference == CAMERA_TURN_PREFER_POSITIVE)
                {
                    fDelta = 90.0f;
                }
            }
            if (fabs(fDelta) > 1.0f)
            {
                float fTurn = fDelta * 5.0f;
                if (fTurn > 180.0f)
                {
                    fTurn = 180.0f;
                }
                else if (fTurn < -180.0f)
                {
                    fTurn = -180.0f;
                }
                float fRemainingDelta =
                    fPlayerYaw - (fTimeStep * fTurn + fCameraYaw);
                while (fRemainingDelta < -180.0f)
                {
                    fRemainingDelta += 360.0f;
                }
                while (fRemainingDelta > 180.0f)
                {
                    fRemainingDelta -= 360.0f;
                }
                if (fTurn > 0.0001f && fRemainingDelta < 0.0001f ||
                    fTurn < 0.0001f && fRemainingDelta > 0.0001f)
                {
                    fTurn = (fPlayerYaw - fCameraYaw) / fTimeStep;
                }
                if (pFollow != NULL)
                {
                    pFollow->m_fTurn = camerafollowspeedfactor * fTurn;
                }
                m_bCameraMoved = TRUE;
                m_bCameraFollowTurning = TRUE;
            }
            else
            {
                m_bCameraFollowTurning = FALSE;
            }
        }
    }
}
// PC 0x00697D90 GOG 0x00697B40 Xbox 0x000631B0
void CSWCModule::LoadAnimatedCamera(const CResRef& cAnimatedCamera)
{
    if (m_pAnimatedCamera == NULL)
    {
        if (cAnimatedCamera != "")
        {
            CExoString sModel;

            cAnimatedCamera.CopyToString(sModel);
            m_pAnimatedCamera =
                NewCAurObject((char*)sModel.CStr(), "", 0, 0);
            EXOXBOXASSERT(m_pAnimatedCamera);
        }
    }
}

// Dead code: not in the PC executable
void CSWCModule::UnloadAnimatedCamera()
{
    if (m_pAnimatedCamera != NULL)
    {
        delete m_pAnimatedCamera;
        m_pAnimatedCamera = NULL;
    }
}
// PC 0x00697E30 GOG 0x00697BE0 Xbox 0x00063230
float CSWCModule::SetAnimatedCamera(unsigned short nAnimation,
                                    float fFieldOfView, OBJECT_ID oidTarget)
{
    unsigned char nCameraMode;
    CAurCamera* pCamera;
    CAurScene* pScene;
    CClientExoApp* pApp;
    CSWCameraOnAStick* pOnAStick;
    CSWCObject* pObject;
    CSWCObject* pTarget;
    CGuiInGame* pGuiInGame;
    float fTime;
    float fLength;

    if (oidTarget != OBJECT_INVALID && m_pAnimatedCamera != NULL)
    {
        nCameraMode =
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode;
        if (nCameraMode == 3)
        {
            pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
                m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
            if (pOnAStick != NULL)
            {
                pOnAStick->SaveCameraSettings(m_cameraSettings);
            }
        }
        pCamera = m_pModuleCamera;
        pCamera->SetClipDist(0.1f, 10000.0f);
        pScene = m_pArea->m_pScene;
        m_pAnimatedCamera->AttachToScene((Scene*)pScene);
        pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidTarget);
        if (pObject != NULL)
        {
            if (pObject->AsSWCObject() != NULL)
            {
                pTarget = pObject->AsSWCObject();
                Vector vPosition;
                Quaternion qOrientation;
                m_pAnimatedCamera->SetPosition(vPosition);
                m_pAnimatedCamera->SetOrientation(qOrientation);
                pCamera->AttachToObject(m_pAnimatedCamera, "camerahook", Gob::ATTACH_NORMAL);
                pGuiInGame = g_pAppManager->GetClientExoApp()->GetInGameGui();
                m_sAnimatedCamera =
                    pGuiInGame->GetCameraAnimationName(nAnimation);
                m_pAnimatedCamera->EnableAlwaysRender();
                m_pAnimatedCamera->EnableInCutscene();
                m_pAnimatedCamera->GetAnimation(m_sAnimatedCamera.CStr(),
                                                &fTime, &fLength);
                if (fLength <= 0.0f)
                {
                    fLength = 0.0f;
                }
                if (pGuiInGame->IsLoopingDialogStuntAnimation(nAnimation))
                {
                    m_pAnimatedCamera->PlayAnimation(m_sAnimatedCamera.CStr(),
                                                     1.0f, 2, 0.0f);
                }
                else
                {
                    m_pAnimatedCamera->PlayAnimation(m_sAnimatedCamera.CStr(),
                                                     1.0f, 3, 0.0f);
                }
                if (fFieldOfView > 0.0f)
                {
                    pApp = g_pAppManager->GetClientExoApp();
                    pApp->GetInGameGui()
                        ->SetDeferredFOVCallForAnimatedCutscenes(fFieldOfView);
                }
                return fLength;
            }
        }
    }
    return 0.0f;
}
// PC 0x006980D0 GOG 0x00697E80 Xbox 0x000634A0
BOOL CSWCModule::IsCameraAnimated()
{
    if (m_pAnimatedCamera != NULL)
    {
        return m_pAnimatedCamera->GetAnimation(m_sAnimatedCamera.CStr(),
                                               NULL, NULL) != NULL;
    }
    return FALSE;
}
// PC 0x00698110 GOG 0x00697EC0 Xbox 0x000634E0
void CSWCModule::SetDialogCamera(BOOL bOldHitCheck)
{
    unsigned char nCameraMode;
    CSWCameraOnAStick* pOnAStick;
    CSWBehaviorCameraDialog* pDialog;

    nCameraMode =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode;
    if (nCameraMode == 3)
    {
        pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
        if (pOnAStick != NULL)
        {
            pOnAStick->SaveCameraSettings(m_cameraSettings);
        }
    }
    pDialog = new CSWBehaviorCameraDialog(m_pModuleCamera->AsCAurObject(),
                                          bOldHitCheck);
    g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(CClientOptions::CAMERA_MODE_DIALOG);
    m_pModuleCamera->SetBehavior(pDialog);
}
// PC 0x006981E0 GOG 0x00697F90 Xbox 0x00063570
BOOL CSWCModule::SetFreeLookCamera(OBJECT_ID oidTarget)
{
    CSWCObject* pObject;
    CSWCCreature* pCreature;
    CSWCameraOnAStick* pOnAStick;
    CSWCameraFreeLook* pFreeLook;
    CClientExoApp* pClientExoApp;

    pClientExoApp = g_pAppManager->GetClientExoApp();
    pObject = pClientExoApp->GetGameObject(oidTarget);
    if (pObject == NULL)
    {
        return FALSE;
    }
    pCreature = pObject->AsSWCCreature();
    if (pCreature == NULL)
    {
        return FALSE;
    }
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode == CClientOptions::CAMERA_MODE_ON_A_STICK)
    {
        pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
        if (pOnAStick != NULL)
        {
            pOnAStick->SaveCameraSettings(m_cameraSettings);
            Vector vDirection =
                pCreature->m_vPosition - pOnAStick->GetPosition();
            vDirection.m_fZ = 0.0f;
            pCreature->SetOrientation(
                normalize(vDirection));
        }
    }
    pFreeLook = new CSWCameraFreeLook(m_pModuleCamera->AsCAurObject(),
                                      pCreature->GetCameraFollowPart(),
                                      pCreature->GetFreeLookVideoEffect());
    g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(5);
    m_pModuleCamera->SetBehavior(pFreeLook);
    m_nCameraType = 5;
    return TRUE;
}
// PC 0x00698360 GOG 0x00698110 Xbox 0x000636B0
int CSWCModule::SetCombatCamera()
{
    unsigned char nCameraMode;
    CSWCameraOnAStick* pOnAStick;
    CSWBehaviorCameraCombat* pCombat;

    nCameraMode =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode;
    if (nCameraMode == 3)
    {
        pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
        if (pOnAStick != NULL)
        {
            pOnAStick->SaveCameraSettings(m_cameraSettings);
        }
    }
    pCombat = new CSWBehaviorCameraCombat(m_pModuleCamera->AsCAurObject());
    g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(CClientOptions::CAMERA_MODE_COMBAT_FACING);
    m_pModuleCamera->SetBehavior(pCombat);
    return 1;
}
// PC 0x00698430 GOG 0x006981E0 Xbox 0x00063740
BOOL CSWCModule::SetNavigateCamera()
{
    unsigned char nCameraMode;
    CSWCameraOnAStick* pOnAStick;
    CSWCameraNavigate* pNavigate;

    nCameraMode =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode;
    if (nCameraMode == 3)
    {
        pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
            m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
        if (pOnAStick != NULL)
        {
            pOnAStick->SaveCameraSettings(m_cameraSettings);
        }
        else
        {
            return FALSE;
        }
    }
    pNavigate = new CSWCameraNavigate(m_pModuleCamera->AsCAurObject());
    g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(CClientOptions::CAMERA_MODE_NAVIGATE);
    m_pModuleCamera->SetBehavior(pNavigate);
    return TRUE;
}
// PC 0x00698510 GOG 0x006982C0 Xbox 0x000637D0
int CSWCModule::ShakeCamera(unsigned long nDelay, unsigned long nDuration)
{
    int nResult;

    nResult = nDuration;
    if (nDuration != 0 && (int)nDuration >= m_nCameraShakeTime)
    {
        m_nCameraShakeTime = nDuration;
        m_nCameraShakeLength = nDuration;
        m_nCameraShakeDelay = nDelay;
        m_nCameraShakeAmount = 70;
        m_bCameraShakeChanged = TRUE;
        return nDelay;
    }
    return nResult;
}
// PC 0x00698550 GOG 0x00698300 Xbox 0x00063810
int CSWCModule::BumpCamera(unsigned long nDelay)
{
    int nResult;

    nResult = m_nCameraBumpTime;
    if (nResult == 0)
    {
        m_nCameraBumpTime = 50;
        m_nCameraBumpDelay = nDelay;
        m_bCameraBumpChanged = TRUE;
        return nDelay;
    }
    return nResult;
}
// PC 0x00698580 GOG 0x00698330 Xbox 0x00063840
void CSWCModule::UpdateCameraBumpAndShake(float fTimeDelta)
{
    CSWCameraOnAStick* pOnAStick;
    CSWBehaviorCameraDialog* pDialog;
    int nRemaining;
    float fYaw;
    float fPitch;
    float fShake;

    pOnAStick = reinterpret_cast<CSWCameraOnAStick*>(
        m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_ONASTICK));
    pDialog = reinterpret_cast<CSWBehaviorCameraDialog*>(
        m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_DIALOG));
    CSWCameraFreeLook* pFreeLook = reinterpret_cast<CSWCameraFreeLook*>(
        m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_FREELOOK));
    CSWBehaviorCameraCombat* pCombat = reinterpret_cast<CSWBehaviorCameraCombat*>(
        m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_COMBAT));
    if (pOnAStick != NULL || pDialog != NULL || pFreeLook != NULL ||
        pCombat != NULL)
    {
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()
                ->m_bCameraShake == 0)
        {
            if (m_nCameraBumpTime > 0)
            {
                m_nCameraBumpTime = 0;
                m_nCameraBumpDelay = 0;
                m_bCameraBumpChanged = TRUE;
            }
            else if (m_nCameraShakeTime > 0)
            {
                m_nCameraShakeTime = 0;
                m_nCameraShakeDelay = 0;
                m_nCameraShakeAmount = 0;
                m_bCameraShakeChanged = TRUE;
            }
        }
        int nElapsed = (int)(fTimeDelta * 1000.0f);
        nRemaining = m_nCameraShakeTime;
        if (nRemaining > 0)
        {
            if (m_nCameraShakeDelay > 0)
            {
                if (m_nCameraShakeDelay <= nElapsed)
                {
                    nElapsed -= m_nCameraShakeDelay;
                    m_nCameraShakeDelay = 0;
                }
                else
                {
                    m_nCameraShakeDelay -= nElapsed;
                }
            }
            if (m_nCameraShakeDelay == 0)
            {
                if (nRemaining <= nElapsed)
                {
                    fPitch = 0.0f;
                    m_nCameraShakeTime = 0;
                    fYaw = 0.0f;
                }
                else
                {
                    float fCosine = (float)cos(nRemaining * 6.2831852 /
                                               m_nCameraShakeLength) +
                                    1.0f;
                    float fSine = (float)sin(nRemaining * 6.2831852 /
                                             fShakePeriod);
                    fShake = fCosine * fSine * fShakeMag *
                             DEG_TO_RAD;
                    fYaw = ((rand() + 1) % 2 - 1) * fShake;
                    fPitch = ((rand() + 1) % 2 - 1) * fShake;
                }
                if (pOnAStick != NULL)
                {
                    pOnAStick->m_fShakePitch = fPitch;
                    pOnAStick->m_fShakeYaw = fYaw;
                }
                else if (pCombat != NULL)
                {
                    pCombat->m_fPitchOffset = fPitch;
                    pCombat->m_fYawOffset = fYaw;
                }
                else if (pDialog != NULL)
                {
                    pDialog->m_fPitchOffset = fPitch;
                    pDialog->m_fYawOffset = fYaw;
                }
                else if (pFreeLook != NULL)
                {
                    pFreeLook->m_fPitchOffset = fPitch;
                    pFreeLook->m_fYawOffset = fYaw;
                }
                m_nCameraShakeTime -= nElapsed;
            }
        }
    }
}

// Dead code: not in the PC executable
BOOL CSWCModule::ReAttachHAKFile()
{
    if (m_resHak == "")
    {
        return TRUE;
    }
    CExoString sHak;
    sHak = "HAK:";
    sHak = sHak + CExoString((char*)m_resHak.GetResRef(), 16);
    if (g_pExoResMan->RemoveEncapsulatedResourceFile(sHak))
    {
        if (g_pExoResMan->AddEncapsulatedResourceFile(sHak, 2))
        {
            return TRUE;
        }
        g_pExoResMan->RemoveEncapsulatedResourceFile(sHak);
    }
    return FALSE;
}

// PC 0x006987A0 GOG 0x00698550 Xbox 0x00063A60
CSWMiniGame* CSWCModule::GetMiniGame()
{
    CSWCArea* pArea;

    pArea = m_pArea;
    if (pArea != NULL)
    {
        return pArea->m_pMiniGame;
    }
    return NULL;
}

// Dead code: not in the PC executable
void DialogCameraCallBack(CAurObject* pObject, char* sEvent, void* pUserData)
{
    CGuiInGame* pGuiInGame = (CGuiInGame*)pUserData;
    CExoString sDone;
    sDone.Format("done%s", pGuiInGame->GetCameraAnimationName(
                               pGuiInGame->m_nDialogCameraAnimation).CStr());
    if (sDone.CompareNoCase(sEvent))
    {
        pGuiInGame->m_nDialogCameraAnimation = CREATURE_ANIMATION_NO_IDLE_FALLBACK;
    }
}
// PC 0x006987C0 GOG 0x00698570 Xbox 0x00063A80
void CSWCModule::UpdateCameraFollow(float fTimeDelta)
{
    int nCameraMode =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode;
    if (nCameraMode == CClientOptions::CAMERA_MODE_DIALOG ||
        m_bCameraCollisionChanged || m_pModuleCamera == NULL)
    {
        return;
    }

    if (nCameraMode != m_nCameraType)
    {
        CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
        CSWCObject* pObject = pApp->GetGameObject(m_oidCameraTarget);
        if (pObject == NULL)
        {
            return;
        }
        CSWCObject* pFollowed = pObject->AsSWCObject();
        if (pFollowed == NULL)
        {
            return;
        }
        CAurObject* pModel = pFollowed->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, TRUE);
        if (pModel == NULL)
        {
            return;
        }

        if (m_nCameraType == CAMERA_ON_A_STICK)
        {
            m_pModuleCamera->SetBehavior(NULL);
        }
        switch (nCameraMode)
        {
        case CAMERA_ON_A_STICK:
        {
            CSWCCreature* pCreature = pObject->AsSWCCreature();
            CSWCameraOnAStick* pOnAStick =
                new CSWCameraOnAStick(m_pModuleCamera->AsCAurObject(),
                                     pCreature->GetCameraFollowPart());
            pOnAStick->m_nHeightMode = pCreature->GetFollowingBody();
            pOnAStick->m_fPitch =
                pCreature->GetHeadHeightOffset() + pCreature->GetCameraOffset();
            m_pModuleCamera->SetBehavior(pOnAStick);
            break;
        }
        case CAMERA_FREE_LOOK:
        {
            CSWCCreature* pCreature = pObject->AsSWCCreature();
            CSWCameraFreeLook* pFreeLook =
                new CSWCameraFreeLook(m_pModuleCamera->AsCAurObject(),
                                     pCreature->GetCameraFollowPart(),
                                     pCreature->GetFreeLookVideoEffect());
            m_pModuleCamera->SetBehavior(pFreeLook);
            break;
        }
        case CAMERA_NAVIGATE:
        {
            CSWCameraNavigate* pNavigate =
                new CSWCameraNavigate(m_pModuleCamera->AsCAurObject());
            m_pModuleCamera->SetBehavior(pNavigate);
            break;
        }
        default:
            m_pModuleCamera->SetFollow(pModel);
            break;
        }
        m_nCameraType = nCameraMode;
    }

    if (m_nLastCameraMode !=
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode)
    {
        m_bCameraModeChanged = TRUE;
    }
    switch (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode)
    {
    case CClientOptions::CAMERA_MODE_CHASE:
        UpdateCameraModeChaseCam();
        break;
    case CClientOptions::CAMERA_MODE_BG:
        UpdateCameraModeBG();
        break;
    case CClientOptions::CAMERA_MODE_EQ:
        UpdateCameraModeEQ(fTimeDelta);
        break;
    case CAMERA_ON_A_STICK:
    case CClientOptions::CAMERA_MODE_DIALOG:
        return;
    }

    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode ==
            CClientOptions::CAMERA_MODE_CHASE ||
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode ==
            CClientOptions::CAMERA_MODE_BG)
    {
        CAurBehavior* pBehavior = reinterpret_cast<CAurBehavior*>(
            m_pModuleCamera->GetBehavior(-1));
        if (pBehavior != NULL)
        {
            pBehavior->AsBehaviorCameraFollow();
        }
    }
    m_fCameraDistance = m_pModuleCamera->GetDist();
    m_fCameraYaw = m_pModuleCamera->GetYaw();
    m_fCameraPitch = m_pModuleCamera->GetPitch();
    m_nLastCameraMode =
        g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode;
}
// PC 0x00698AF0 GOG 0x006988A0 Xbox 0x00063DA0
CSWCModule::~CSWCModule()
{
    m_sModuleTitle = "";
    if (m_pArea != NULL)
    {
        m_pArea->UnloadArea();
        delete m_pArea;
        m_pArea = NULL;
    }
    if (m_pModuleCamera != NULL)
    {
        delete m_pModuleCamera;
        m_pModuleCamera = NULL;
    }
    if (m_pAnimatedCamera != NULL)
    {
        delete m_pAnimatedCamera;
        m_pAnimatedCamera = NULL;
    }
}
// PC 0x00698BE0 GOG 0x00698990 Xbox 0x00063E50
BOOL CSWCModule::RestoreCamera()
{
    if (g_pAppManager->GetClientExoApp()->GetCombatMode())
    {
        SetCombatCamera();
        CSWBehaviorCameraCombat* pCombat =
            reinterpret_cast<CSWBehaviorCameraCombat*>(
                m_pModuleCamera->GetBehavior(AUR_BEHAVIOR_CAMERA_COMBAT));
        if (pCombat != NULL)
        {
            pCombat->PutAtDesiredLocation();
        }
        return TRUE;
    }
    if (!m_cameraSettings.m_bValid)
    {
        g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(
            CAMERA_ON_A_STICK);
        return FALSE;
    }

    Vector vPosition;
    Quaternion qOrientation;
    if (m_pModuleCamera->GetBehavior(-1) != NULL)
    {
        vPosition =
            m_pModuleCamera->GetBehavior(-1)->m_pObject->GetPosition();
        qOrientation =
            m_pModuleCamera->GetBehavior(-1)->m_pObject->GetOrientation();
    }
    BOOL bResetOrientation = FALSE;
    BOOL bRestorePosition = FALSE;
    if (m_pModuleCamera->GetBehavior(-1) != NULL &&
        m_pModuleCamera->GetBehavior(-1)->GetType() == AUR_BEHAVIOR_CAMERA_DIALOG)
    {
        bResetOrientation = TRUE;
    }
    if (m_pModuleCamera->GetBehavior(-1) != NULL &&
        m_pModuleCamera->GetBehavior(-1)->GetType() == AUR_BEHAVIOR_CAMERA_FREELOOK)
    {
        bResetOrientation = TRUE;
    }
    if (m_pModuleCamera->GetBehavior(-1) != NULL &&
        m_pModuleCamera->GetBehavior(-1)->GetType() == AUR_BEHAVIOR_CAMERA_COMBAT)
    {
        bRestorePosition = TRUE;
    }

    if ((m_nCameraType == CAMERA_ON_A_STICK ||
         m_nCameraType == CAMERA_FREE_LOOK ||
         m_nCameraType == CAMERA_NAVIGATE) && m_cameraSettings.m_bValid)
    {
        if (m_cameraSettings.m_pTarget == NULL)
        {
            CSWCCreature* pCreature =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
            if (pCreature != NULL)
            {
                switch (m_cameraSettings.m_nCameraType)
                {
                case CCameraSettings::SAVED_ON_A_STICK:
                    {
                        CSWCameraOnAStick* pCamera = new CSWCameraOnAStick(
                            m_pModuleCamera->AsCAurObject(),
                            pCreature->GetCameraFollowPart());
                        pCamera->m_nHeightMode = pCreature->GetFollowingBody();
                        pCamera->m_fPitch = pCreature->GetCameraOffset() +
                            pCreature->GetHeadHeightOffset();
                        if (bRestorePosition)
                        {
                            pCamera->ResetLastPosition(vPosition, qOrientation);
                        }
                        pCamera->m_bResetToTargetOrientation = bResetOrientation;
                        m_pModuleCamera->SetBehavior(pCamera);
                    }
                    break;
                case CCameraSettings::SAVED_FREE_LOOK:
                    m_pModuleCamera->SetBehavior(new CSWCameraFreeLook(
                        m_pModuleCamera->AsCAurObject(),
                        pCreature->GetCameraFollowPart(),
                        pCreature->GetFreeLookVideoEffect()));
                    break;
                }
            }
        }
        else
        {
            switch (m_cameraSettings.m_nCameraType)
            {
            case CCameraSettings::SAVED_ON_A_STICK:
                {
                    CSWCCreature* pCreature =
                        g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
                    if (pCreature != NULL)
                    {
                        m_cameraSettings.m_pTarget = pCreature->GetCameraFollowPart();
                        m_cameraSettings.m_nHeightMode = pCreature->GetFollowingBody();
                        m_cameraSettings.m_fPitch = pCreature->GetCameraOffset() +
                            pCreature->GetHeadHeightOffset();
                    }
                    CSWCameraOnAStick* pCamera = new CSWCameraOnAStick(m_cameraSettings);
                    if (bRestorePosition)
                    {
                        pCamera->ResetLastPosition(vPosition, qOrientation);
                    }
                    pCamera->m_bResetToTargetOrientation = bResetOrientation;
                    m_pModuleCamera->SetBehavior(pCamera);
                    m_nCameraType = CAMERA_ON_A_STICK;
                }
                break;
            case CCameraSettings::SAVED_FREE_LOOK:
                m_pModuleCamera->SetBehavior(new CSWCameraFreeLook(m_cameraSettings));
                m_nCameraType = CAMERA_FREE_LOOK;
                break;
            }
        }
        if (m_pAnimatedCamera != NULL)
        {
            delete m_pAnimatedCamera;
            m_pAnimatedCamera = NULL;
        }
        g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(
            m_nCameraType);
        return TRUE;
    }
    EXOXBOXASSERT(0);
    return FALSE;
}

// Dead code: not in the PC executable
int CSWCModule::InterpolateDist(float fTarget, float fRate, float fTime)
{
    if (m_pModuleCamera == NULL)
    {
        return TRUE;
    }
    CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
    if (pBehavior == NULL)
    {
        return TRUE;
    }
    CAurBehaviorCameraFollow* pFollow = pBehavior->AsBehaviorCameraFollow();
    if (pFollow == NULL)
    {
        return TRUE;
    }
    float fCurrent = m_pModuleCamera->GetDist();
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode == CClientOptions::CAMERA_MODE_EQ)
    {
        return TRUE;
    }
    float fSpeed = 0.0f;
    if (fTarget > fCurrent)
    {
        fSpeed = -fRate;
    }
    else if (fTarget < fCurrent)
    {
        fSpeed = fRate;
    }
    float fNext = m_pModuleCamera->GetDist() * (float)pow(2.0f, -fSpeed * fTime * 0.5f);
    int nResult = TRUE;
    if ((fCurrent > fTarget && fTarget > fNext) || (fCurrent < fTarget && fTarget < fNext))
    {
        pFollow->m_fDistance = fTarget;
    }
    else if (fCurrent != fTarget)
    {
        pFollow->m_fSpeed = fSpeed;
        nResult = FALSE;
    }
    return nResult;
}

// Dead code: not in the PC executable
int CSWCModule::InterpolateYaw(float fTarget, float fRate, float fTime)
{
    if (m_pModuleCamera == NULL)
    {
        return TRUE;
    }
    CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
    if (pBehavior == NULL)
    {
        return TRUE;
    }
    CAurBehaviorCameraFollow* pFollow = pBehavior->AsBehaviorCameraFollow();
    if (pFollow == NULL)
    {
        return TRUE;
    }
    while (fTarget < -180.0f)
    {
        fTarget += 360.0f;
    }
    while (fTarget > 180.0f)
    {
        fTarget -= 360.0f;
    }
    float fCurrent = m_pModuleCamera->GetYaw();
    while (fCurrent < -180.0f)
    {
        fCurrent += 360.0f;
    }
    while (fCurrent > 180.0f)
    {
        fCurrent -= 360.0f;
    }
    float fDelta = fTarget - fCurrent;
    while (fDelta < -180.0f)
    {
        fDelta += 360.0f;
    }
    while (fDelta > 180.0f)
    {
        fDelta -= 360.0f;
    }
    float fSpeed = 0.0f;
    if (fDelta < 0.0f)
    {
        fSpeed = -fRate;
    }
    else if (fDelta > 0.0f)
    {
        fSpeed = fRate;
    }
    int nResult = TRUE;
    float fNext = fCurrent + fSpeed * fTime;
    if ((fCurrent > fTarget && fTarget > fNext) || (fCurrent < fTarget && fTarget < fNext))
    {
        pFollow->m_fYaw = fTarget;
    }
    else if (fCurrent != fTarget)
    {
        pFollow->m_fTurn = fSpeed;
        nResult = FALSE;
    }
    return nResult;
}
// PC 0x00699100 GOG 0x00698EB0 Xbox 0x00064300
float CSWCModule::UpdateNormalCameraCollision(float fTimeDelta, float fZoom)
{
    CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
    CAurBehaviorCameraFollow* pFollow;
    if (pBehavior != NULL)
    {
        pFollow = pBehavior->AsBehaviorCameraFollow();
    }
    else
    {
        pFollow = NULL;
    }
    if (pFollow == NULL)
    {
        return 0.0f;
    }

    CAurScene* pScene = NULL;
    if (m_pArea != NULL)
    {
        pScene = m_pArea->m_pScene;
    }
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (enablecameracollision && m_pModuleCamera != NULL &&
        pScene != NULL && pCreature != NULL &&
        pCreature->IsModelLoaded())
    {
        Vector vInitialCamera;
        vInitialCamera = m_pModuleCamera->GetPosition();
        Vector vTarget;
        vTarget = pCreature->m_vPosition;
        vTarget = vTarget + m_vViewFollowOffset;
        Vector vDifference;
        vDifference = vTarget - vInitialCamera;
        if (vDifference * vDifference > 0.0f)
        {
            CHitInfo hitInfo(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
            float fNewZoom = fZoom;
            Vector vHit;
            Vector vReverseHit;
            BOOL bReverseMiss = FALSE;
            BOOL bClampDistance = TRUE;
            float fCollisionDistance = 0.0f;
            BOOL bReturning = FALSE;
            Vector vDirection;
            vDirection = normalize(vTarget - vInitialCamera);
            Vector vMaxPosition;
            vMaxPosition = vTarget - vDirection * g_fMaxDist;

            static float fOldDist = 0.0f;
            static Vector vLastPos;
            Quaternion qDesired;
            if (vLastPos.m_fX == 0.0f && vLastPos.m_fY == 0.0f &&
                vLastPos.m_fZ == 0.0f)
            {
                vLastPos = pCreature->m_vPosition;
            }
            float fYaw = m_pModuleCamera->GetYaw() + fTimeDelta * m_fCameraTurn;
            float fPitch = m_pModuleCamera->GetPitch() + fTimeDelta * m_fCameraTilt;
            float fDistance = m_pModuleCamera->GetDist() *
                              powf(2.0f, fTimeDelta * fZoom * -0.5f);
            fPitch = max(g_fMinPitch, min(fPitch, g_fMaxPitch));
            fDistance = max(g_fMinDist, min(fDistance, g_fMaxDist));
            float fSpring = 1.0f - powf(0.5f, fTimeDelta * 750.0f);
            Vector vCamera;
            vCamera = pCreature->m_vPosition + Vector(0.0f, 0.0f, 1.0f);
            vCamera = vLastPos * (1.0f - fSpring) + vCamera * fSpring;
            qDesired = YawPitchRoll(fYaw, fPitch, 0.0f);
            Quaternion qOrientation;
            qOrientation = normalize(slerp(m_pModuleCamera->GetOrientation(), qDesired, fSpring));
            Vector vNext;
            vNext = vCamera + qOrientation.zdir() * fDistance;
            vLastPos = vCamera;

            do
            {
                if (fZoom < 0.0f)
                {
                    hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                    BOOL bHit;
                    if (useclearlineofsight)
                        bHit = !m_pArea->ClearLineOfSightOneWay(vNext, vMaxPosition, &vHit);
                    else
                        bHit = pScene->HitCheck(vNext, vMaxPosition, &vHit, &hitInfo);
                    if (bHit)
                    {
                        vHit = vHit + vDirection * CAMERA_COLLISION_RAY_EPSILON;
                        hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                        hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                        if (useclearlineofsight)
                            bHit = !m_pArea->ClearLineOfSightOneWay(vHit, vNext, &vReverseHit);
                        else
                            bHit = pScene->HitCheck(vHit, vNext, &vReverseHit, &hitInfo);
                    }
                    else
                    {
                        hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                        hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                        if (useclearlineofsight)
                            bHit = !m_pArea->ClearLineOfSightOneWay(vMaxPosition, vNext, &vReverseHit);
                        else
                            bHit = pScene->HitCheck(vMaxPosition, vNext, &vReverseHit, &hitInfo);
                    }
                    if (bHit)
                    {
                        vReverseHit = vReverseHit - vDirection * CAMERA_COLLISION_RAY_EPSILON;
                        fCollisionDistance = magnitude(vReverseHit - vTarget);
                        fOldDist = 0.0f;
                        break;
                    }
                    bReverseMiss = TRUE;
                }
                BOOL bCanReturn = FALSE;
                if (!(fZoom > 0.0f))
                    bCanReturn = TRUE;
                hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                BOOL bHit;
                if (useclearlineofsight)
                    bHit = !m_pArea->ClearLineOfSightOneWay(vNext, vTarget, &vHit);
                else
                    bHit = pScene->HitCheck(vNext, vTarget, &vHit, &hitInfo);
                if (bHit)
                {
                    vHit = vHit - vDirection * CAMERA_COLLISION_RAY_EPSILON;
                    hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                    if (useclearlineofsight)
                        bHit = !m_pArea->ClearLineOfSightOneWay(vHit, vNext, &vReverseHit);
                    else
                        bHit = pScene->HitCheck(vHit, vNext, &vReverseHit, &hitInfo);
                }
                else
                {
                    hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                    if (useclearlineofsight)
                        bHit = !m_pArea->ClearLineOfSightOneWay(vTarget, vNext, &vReverseHit);
                    else
                        bHit = pScene->HitCheck(vTarget, vNext, &vReverseHit, &hitInfo);
                }
                if (bHit)
                {
                    if (fOldDist == 0.0f)
                        fOldDist = m_pModuleCamera->GetDist();
                    if (bReverseMiss)
                        fNewZoom = 0.0f;
                    vReverseHit = vReverseHit + vDirection * CAMERA_COLLISION_RAY_EPSILON;
                    fCollisionDistance = magnitude(vReverseHit - vTarget);
                }
                else if (fOldDist > 0.0f)
                {
                    Vector vLimit;
                    vLimit = vTarget - vDirection * fOldDist;
                    hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                    if (m_pModuleCamera->GetDist() < fOldDist)
                    {
                        if (useclearlineofsight)
                            bHit = !m_pArea->ClearLineOfSightOneWay(vNext, vLimit, &vHit);
                        else
                            bHit = pScene->HitCheck(vNext, vLimit, &vHit, &hitInfo);
                    }
                    else
                    {
                        if (useclearlineofsight)
                            bHit = !m_pArea->ClearLineOfSightOneWay(vLimit, vNext, &vHit);
                        else
                            bHit = pScene->HitCheck(vLimit, vNext, &vHit, &hitInfo);
                    }
                    if (bHit)
                    {
                        vHit = vHit + vDirection * CAMERA_COLLISION_RAY_EPSILON;
                        fCollisionDistance = m_pModuleCamera->GetDist() +
                            (fOldDist - m_pModuleCamera->GetDist()) * fTimeDelta * 3.5f;
                        Vector vHitDifference = vHit - vTarget;
                        float fLengthSquared = vHitDifference * vHitDifference;
                        if (fCollisionDistance * fCollisionDistance >= fLengthSquared)
                            fCollisionDistance = sqrtf(fLengthSquared);
                    }
                    else
                    {
                        fCollisionDistance = m_pModuleCamera->GetDist() +
                            (fOldDist - m_pModuleCamera->GetDist()) * fTimeDelta * 3.5f;
                        bReturning = TRUE;
                        if (fCollisionDistance - fOldDist >= -CAMERA_COLLISION_DISTANCE_TOLERANCE)
                        {
                            fCollisionDistance = fOldDist;
                            fOldDist = 0.0f;
                        }
                    }
                }
                if (!bCanReturn)
                    fOldDist = 0.0f;
                if ((fCollisionDistance == 0.0f && m_pModuleCamera->GetDist() < g_fMinDist) ||
                    (fCollisionDistance > 0.0f && g_fMinDist - fCollisionDistance >= CAMERA_COLLISION_DISTANCE_TOLERANCE))
                {
                    bClampDistance = FALSE;
                    if (fOldDist < g_fMinDist)
                        fOldDist = g_fMinDist;
                    fNewZoom = 0.0f;
                }
            } while (0);
            if (lockcamera(NULL))
            {
                if (bClampDistance)
                    pFollow->m_fClampDistance = 1.0f;
                else
                    pFollow->m_fClampDistance = 0.0f;
                if (fCollisionDistance > 0.0f)
                {
                    pFollow->m_fDistance = fCollisionDistance;
                    if (!bReturning)
                        fNewZoom = 0.0f;
                    m_bCameraMoved = TRUE;
                }
                if (m_pModuleCamera->GetDist() <= g_fMinDist && fNewZoom > 0.0f)
                    fNewZoom = 0.0f;
                if (m_pModuleCamera->GetDist() >= g_fMaxDist && fNewZoom < 0.0f)
                    fNewZoom = 0.0f;
                fZoom = fNewZoom;
            }
        }
    }
    return fZoom;
}
// PC 0x0069AF90 GOG 0x0069AD40 Xbox 0x000663B0
float CSWCModule::UpdateCameraCollision(float fTimeDelta, float fZoom)
{
    if (m_bCameraCollisionChanged)
    {
        return fZoom;
    }
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nCameraMode == CClientOptions::CAMERA_MODE_EQ)
    {
        return UpdatePushCameraCollision(fTimeDelta, fZoom);
    }
    return UpdateNormalCameraCollision(fTimeDelta, fZoom);
}
// PC 0x0069A1D0 GOG 0x00699F80 Xbox 0x00065500
float CSWCModule::UpdatePushCameraCollision(float fTimeDelta, float fZoom)
{
    CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
    CAurBehaviorCameraFollow* pFollow;
    if (pBehavior != NULL)
    {
        pFollow = pBehavior->AsBehaviorCameraFollow();
    }
    else
    {
        pFollow = NULL;
    }
    if (pFollow == NULL)
    {
        return 0.0f;
    }

    CAurScene* pScene = NULL;
    if (m_pArea != NULL)
    {
        pScene = m_pArea->m_pScene;
    }
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (enablecameracollision && m_pModuleCamera != NULL &&
        pScene != NULL && pCreature != NULL &&
        pCreature->IsModelLoaded())
    {
        Vector vInitialCamera;
        vInitialCamera = m_pModuleCamera->GetPosition();
        Vector vTarget;
        vTarget = pCreature->m_vPosition;
        vTarget = vTarget + m_vViewFollowOffset;
        Vector vDifference;
        vDifference = vTarget - vInitialCamera;
        if (vDifference * vDifference > 0.0f)
        {
            CHitInfo hitInfo(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
            float fNewZoom = fZoom;
            Vector vHit;
            BOOL bClampDistance = TRUE;
            float fCollisionDistance = 0.0f;
            BOOL bReturning = FALSE;
            Vector vDirection;
            vDirection = normalize(vTarget - vInitialCamera);

            static float fOldDist = 0.0f;
            static Vector vLastPos;
            Quaternion qDesired;
            if (vLastPos.m_fX == 0.0f && vLastPos.m_fY == 0.0f &&
                vLastPos.m_fZ == 0.0f)
            {
                vLastPos = pCreature->m_vPosition;
            }
            float fYaw = m_pModuleCamera->GetYaw() + fTimeDelta * m_fCameraTurn;
            float fPitch = m_pModuleCamera->GetPitch() + fTimeDelta * m_fCameraTilt;
            float fDistance = m_pModuleCamera->GetDist() *
                              powf(2.0f, fTimeDelta * fZoom * -0.5f);
            fPitch = max(g_fMinPitch, min(fPitch, g_fMaxPitch));
            fDistance = max(g_fMinDist, min(fDistance, g_fMaxDist));
            float fSpring = 1.0f - powf(0.5f, fTimeDelta * 750.0f);
            Vector vCamera;
            vCamera = pCreature->m_vPosition + Vector(0.0f, 0.0f, 1.0f);
            vCamera = vLastPos * (1.0f - fSpring) + vCamera * fSpring;
            qDesired = YawPitchRoll(fYaw, fPitch, 0.0f);
            Quaternion qOrientation;
            qOrientation = normalize(slerp(m_pModuleCamera->GetOrientation(), qDesired, fSpring));
            Vector vNext;
            vNext = vCamera + qOrientation.zdir() * fDistance;
            vLastPos = vCamera;

            BOOL bCanReturn = FALSE;
            if (!(fZoom > 0.0f))
                bCanReturn = TRUE;
            hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
            hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
            BOOL bHit;
            if (useclearlineofsight)
                bHit = !m_pArea->ClearLineOfSightOneWay(vTarget, vNext, &vHit);
            else
                bHit = pScene->HitCheck(vTarget, vNext, &vHit, &hitInfo);
            if (bHit)
            {
                vHit = vHit + vDirection * CAMERA_COLLISION_RAY_EPSILON;
                fCollisionDistance = magnitude(vHit - vTarget);
                if (fOldDist == 0.0f)
                    fOldDist = m_pModuleCamera->GetDist();
            }
            else if (fOldDist > 0.0f)
            {
                Vector vLimit;
                vLimit = vTarget - vDirection * fOldDist;
                hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
                hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
                if (m_pModuleCamera->GetDist() < fOldDist)
                {
                    if (useclearlineofsight)
                        bHit = !m_pArea->ClearLineOfSightOneWay(vNext, vLimit, &vHit);
                    else
                        bHit = pScene->HitCheck(vNext, vLimit, &vHit, &hitInfo);
                }
                else
                {
                    if (useclearlineofsight)
                        bHit = !m_pArea->ClearLineOfSightOneWay(vLimit, vNext, &vHit);
                    else
                        bHit = pScene->HitCheck(vLimit, vNext, &vHit, &hitInfo);
                }
                if (bHit)
                {
                    vHit = vHit + vDirection * CAMERA_COLLISION_RAY_EPSILON;
                    fCollisionDistance = m_pModuleCamera->GetDist() +
                        (fOldDist - m_pModuleCamera->GetDist()) * fTimeDelta * 3.5f;
                    Vector vHitDifference = vHit - vTarget;
                    float fLengthSquared = vHitDifference * vHitDifference;
                    if (fCollisionDistance * fCollisionDistance >= fLengthSquared)
                        fCollisionDistance = sqrtf(fLengthSquared);
                }
                else
                {
                    fCollisionDistance = m_pModuleCamera->GetDist() +
                        (fOldDist - m_pModuleCamera->GetDist()) * fTimeDelta * 3.5f;
                    bReturning = TRUE;
                    if (fCollisionDistance >= fOldDist)
                    {
                        fCollisionDistance = fOldDist;
                        fOldDist = 0.0f;
                    }
                }
            }
            if (!bCanReturn)
                fOldDist = 0.0f;
            if ((fCollisionDistance == 0.0f && m_pModuleCamera->GetDist() < g_fMinDist) ||
                (fCollisionDistance > 0.0f && g_fMinDist - fCollisionDistance >= CAMERA_COLLISION_DISTANCE_TOLERANCE))
            {
                bClampDistance = FALSE;
                if (fOldDist < g_fMinDist)
                    fOldDist = g_fMinDist;
                fNewZoom = 0.0f;
            }
            if (lockcamera(NULL))
            {
                if (bClampDistance)
                    pFollow->m_fClampDistance = 1.0f;
                else
                    pFollow->m_fClampDistance = 0.0f;
                if (fCollisionDistance > 0.0f)
                {
                    pFollow->m_fDistance = fCollisionDistance;
                    if (!bReturning)
                        fNewZoom = 0.0f;
                    m_bCameraMoved = TRUE;
                }
                if (m_pModuleCamera->GetDist() <= g_fMinDist && fNewZoom > 0.0f)
                    fNewZoom = 0.0f;
                if (m_pModuleCamera->GetDist() >= g_fMaxDist && fNewZoom < 0.0f)
                    fNewZoom = 0.0f;
                fZoom = fNewZoom;
            }
        }
    }
    return fZoom;
}
// PC 0x0069B470 GOG 0x0069B220 Xbox 0x00066870
void CSWCModule::Update(float fTimeDelta)
{
    float fYaw;
    float fPitch;

    if (m_pArea != NULL)
    {
        if (m_pModuleCamera != NULL)
        {
            if (m_bCameraCollisionChanged)
            {
                if (FindClearView(fTimeDelta, &fYaw, &fPitch))
                {
                    CAurBehavior* pBehavior = m_pModuleCamera->GetBehavior(-1);
                    if (pBehavior != NULL)
                    {
                        CAurBehaviorCameraFollow* pFollow = pBehavior->AsBehaviorCameraFollow();
                        if (pFollow != NULL)
                        {
                            pFollow->m_fYaw = fYaw;
                            pFollow->m_fPitch = fPitch;
                        }
                    }
                }
                m_bCameraCollisionChanged = FALSE;
            }
            if (!g_pAppManager->m_pClientExoApp->m_pcExoAppInternal->GetActivePauseState())
            {
                m_fTimeOfDay = fTimeDelta + m_fTimeOfDay;
            }
            m_pArea->Update(fTimeDelta);
            if (g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nBackgroundPanels <= 0)
            {
                m_pModuleCamera->RenderScene();
            }
        }
    }
}

// PC 0x0069AFF0 GOG 0x0069ADA0 Xbox 0x00066410
BOOL CSWCModule::FindClearView(float fTimeDelta, float* pfYaw, float* pfPitch)
{
    if (NWCMODULE_DEBUG)
    {
        EXOLOG("CSWCModule::FindClearView() camera collision %f\n", UpdateCameraCollision(fTimeDelta, 0.0f));
    }
    CHitInfo hitInfo(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
    Vector vHit;
    Vector vPosition;
    Vector vTarget;
    Vector vDirection;
    CAurBehavior* pBehavior;
    CAurBehaviorCameraFollow* pFollow;
    CSWCObject* pTarget;
    float fYaw;
    float fTemp;

    pBehavior = m_pModuleCamera->GetBehavior(-1);
    if (pBehavior != NULL)
    {
        pFollow = pBehavior->AsBehaviorCameraFollow();
    }
    else
    {
        pFollow = NULL;
    }
    m_bCameraFollowPaused = TRUE;
    m_bCameraFollowTurning = FALSE;
    if (m_pArea == NULL)
    {
        return FALSE;
    }
    CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
    CSWCObject* pObject = pApp->GetGameObject(m_oidCameraTarget);
    if (pObject == NULL)
    {
        return FALSE;
    }
    pTarget = pObject->AsSWCObject();
    if (pTarget == NULL)
    {
        return FALSE;
    }
    if (pTarget->AsSWCCreature() != NULL)
    {
        fYaw = Yaw(pTarget->AsSWCCreature()->m_vDesiredOrientation);
    }
    else
    {
        fYaw = Yaw(pTarget->m_vOrientation);
    }
    if (pFollow != NULL)
    {
        pFollow->m_fYaw = fYaw;
    }
    if (GetNextCameraPosition(fTimeDelta, &vPosition) == 0)
    {
        return FALSE;
    }
    CAurScene* pScene = m_pArea->m_pScene;
    if (pScene == NULL)
    {
        return FALSE;
    }
    vTarget = pTarget->m_vPosition + m_vViewFollowOffset;
    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
    if (pScene->HitCheck(vPosition, vTarget, &vHit, &hitInfo) == 0)
    {
        return FALSE;
    }
    vDirection = vPosition - vTarget;
    vDirection.m_fX = -vDirection.m_fX;
    vDirection.m_fY = -vDirection.m_fY;
    hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
    if (pScene->HitCheck(vTarget + vDirection, vTarget, &vHit,
                         &hitInfo) == 0)
    {
        *pfYaw = m_pModuleCamera->GetYaw() + 180.0f;
        *pfPitch = m_pModuleCamera->GetPitch();
        return TRUE;
    }
    fTemp = vDirection.m_fX;
    vDirection.m_fX = vDirection.m_fY;
    vDirection.m_fY = -fTemp;
    hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
    if (pScene->HitCheck(vTarget + vDirection, vTarget, &vHit,
                         &hitInfo) == 0)
    {
        *pfYaw = m_pModuleCamera->GetYaw() - 90.0f;
        *pfPitch = m_pModuleCamera->GetPitch();
        return TRUE;
    }
    hitInfo.Reset(0, CHitInfo::HIT_ALL_NON_TRIGGER, 0);
    hitInfo.m_nType = CHitInfo::HIT_TYPE_VISUAL_EFFECT_GROUND;
    if (pScene->HitCheck(vPosition, vTarget, &vHit, &hitInfo) == 0)
    {
        *pfYaw = m_pModuleCamera->GetYaw() + 90.0f;
        *pfPitch = m_pModuleCamera->GetPitch();
        return TRUE;
    }
    return FALSE;
}

#if !defined(_XBOX) || defined(_DEBUG)

#include "aurconsole.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


// Dead code: not in the PC executable
char* viewmindist(char* szArgs)
{
    char szCommand[256];
    if (strlen(szArgs) < 1)
    {
        sprintf(modulereturnvalue, "%f", g_fMinDist);
        return modulereturnvalue;
    }
    sprintf(szCommand, "mindist %s", szArgs);
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->BehaviorMessage(szCommand);
        g_fMinDist = atof(szArgs);
        return "Success";
    }
    return "Failure";
}
#ifdef _XBOX
ConsoleFunc ConFviewmindist("viewmindist", viewmindist);
#endif

// Dead code: not in the PC executable
char* viewmaxdist(char* szArgs)
{
    char szCommand[256];
    if (strlen(szArgs) < 1)
    {
        sprintf(modulereturnvalue, "%f", g_fMaxDist);
        return modulereturnvalue;
    }
    sprintf(szCommand, "maxdist %s", szArgs);
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->BehaviorMessage(szCommand);
        g_fMaxDist = atof(szArgs);
        return "Success";
    }
    return "Failure";
}
#ifdef _XBOX
ConsoleFunc ConFviewmaxdist("viewmaxdist", viewmaxdist);
#endif

// Dead code: not in the PC executable
char* viewminpitch(char* szArgs)
{
    char szCommand[256];
    if (strlen(szArgs) < 1)
    {
        sprintf(modulereturnvalue, "%f", g_fMinPitch);
        return modulereturnvalue;
    }
    sprintf(szCommand, "minpitch %s", szArgs);
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->BehaviorMessage(szCommand);
        g_fMinPitch = atof(szArgs);
        return "Success";
    }
    return "Failure";
}
#ifdef _XBOX
ConsoleFunc ConFviewminpitch("viewminpitch", viewminpitch);
#endif

// Dead code: not in the PC executable
char* viewmaxpitch(char* szArgs)
{
    char szCommand[256];
    if (strlen(szArgs) < 1)
    {
        sprintf(modulereturnvalue, "%f", g_fMaxPitch);
        return modulereturnvalue;
    }
    sprintf(szCommand, "maxpitch %s", szArgs);
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->BehaviorMessage(szCommand);
        g_fMaxPitch = atof(szArgs);
        return "Success";
    }
    return "Failure";
}
#ifdef _XBOX
ConsoleFunc ConFviewmaxpitch("viewmaxpitch", viewmaxpitch);
#endif
#endif

#if defined(_XBOX) && defined(_DEBUG)
char* viewfollowoffset(char* szArgs)
{
    Vector vOffset(0.0f, 0.0f, 0.0f);
    char szCommand[64];
    sscanf(szArgs, "%f %f %f", &vOffset.m_fX, &vOffset.m_fY, &vOffset.m_fZ);
    sprintf(szCommand, "offset %f %f %f", vOffset.m_fX, vOffset.m_fY, vOffset.m_fZ);
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetModule()->SetCameraOffset(vOffset);
        g_pAppManager->GetClientExoApp()->GetModule()->GetCamera()->BehaviorMessage(szCommand);
        return "Success";
    }
    return "Failure";
}
ConsoleFunc ConFviewfollowoffset("viewfollowoffset", viewfollowoffset);

#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* setcameramode(char* szArgs)
{
    int nMode;
    sscanf(szArgs, "%i", &nMode);
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetClientOptions() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetClientOptions()->SetCameraMode(nMode);
        return "Success";
    }
    return "Failure";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFsetcameramode("setcameramode", setcameramode);
#endif
