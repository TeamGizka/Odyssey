///////////////////////////////////////////////////////////////////////////////
//  cplayercontrol.cpp
//  Moves the player relative to the camera while he explores.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "../Math3D/math3d.h"
#include "../Aurora/aurcamera.h"
#include "cplayercontrol.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "ccombatanimation.h"
#include "ccombatstyles.h"
#include "CCreature.h"
#include "ccreatureappearance.h"
#include "cplayercreature.h"
#include "cstatuslist.h"
#include "cmovedata.h"
#include "cmovementsystem.h"
#include "cbehaviourcamera.h"

// The speeds of a control without a player
#define DEFAULT_MAX_SPEED               6.0f
#define DEFAULT_MAX_ACCELERATION        25.0f

// In combat the player runs this much faster than the style walks
#define COMBAT_RUN_SPEED_FACTOR         1.333f
#define PLAYER_TURN_SPEED               540.0f

const int CPlayerControl::WARDRIVE_FORWARD = 0x0001;
const int CPlayerControl::WARDRIVE_BACKWARD = 0x0002;
const int CPlayerControl::WARDRIVE_STRAFELEFT = 0x0010;
const int CPlayerControl::WARDRIVE_STRAFERIGHT = 0x0020;
const int CPlayerControl::WARDRIVE_TURN = 0x0100;
const int CPlayerControl::WARDRIVE_UP = 0x1000;
const int CPlayerControl::WARDRIVE_DOWN = 0x2000;

// Within this angle, in degrees, a run is one towards the combat target
const float COMBAT_FORWARD_ANGLE = 60.0f;
extern const float COMBAT_FACING_ANGLE = 15.0f;    // nothing in the program reads it any more

static BOOL playerIsEvading = FALSE;
#define INPUT_CLASS_EXPLORE             5
#define SAME_INPUT_COSINE               0.985f
#define STAND_STILL_SPEED               0.25

// The directions of a move in combat
#define COMBAT_DIRECTION_BACK                1
#define COMBAT_DIRECTION_LEFT                2
#define COMBAT_DIRECTION_RIGHT               3
#define COMBAT_DIRECTION_FORWARD_LEFT        4
#define COMBAT_DIRECTION_FORWARD_RIGHT       5
#define COMBAT_DIRECTION_BACK_LEFT           6
#define COMBAT_DIRECTION_BACK_RIGHT          7

#define WALK_SPEED_FACTOR               0.25f
#define INPUT_OPTION_RESERVED6          6
#define AREA_INDEX_TURNED_CAMERA        81  // the area with the camera above the player

extern float g_fCombatRunDelay;
extern float g_fTimeInCombatDirectionForward;
float g_fLJoystickScale = 1.0f;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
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
void CPlayerControl::Initialize()
{
    m_pPlayer = NULL;
    m_pCamera = NULL;
    m_bEnabled = FALSE;
}

// Dead code: not in the PC executable
CPlayerControl::CPlayerControl(CCreature* pPlayer, CAurCamera* pCamera)
{
    m_bEnabled = FALSE;
    m_pPlayer = pPlayer;
    m_pCamera = pCamera;
}

// Dead code: not in the PC executable
void CPlayerControl::SetCamera(CAurCamera* pCamera)
{
    m_pCamera = pCamera;
}

// PC 0x006767D0
void CPlayerControl::SetEnabled(BOOL bEnabled)
{
    m_bEnabled = bEnabled;
}

void CPlayerControl::SetPlayer(CCreature* pPlayer)
{
    m_pPlayer = pPlayer;
}

// PC 0x00462F50
CPlayerMoveState::CPlayerMoveState(Vector vVelocity, Vector vPosition)
{
    m_vVelocity = vVelocity;
    m_vPosition = vPosition;
}

// PC 0x00462FA0
CPlayerMoveState operator+(const CPlayerMoveState& cLeft, const CPlayerMoveState& cRight)
{
    return CPlayerMoveState(cLeft.m_vVelocity + cRight.m_vVelocity, cLeft.m_vPosition + cRight.m_vPosition);
}

// PC 0x00463030
CPlayerMoveState operator*(const CPlayerMoveState& cState, float fScale)
{
    return CPlayerMoveState(cState.m_vVelocity * fScale, cState.m_vPosition * fScale);
}

// PC 0x004630C0
CPlayerMoveState operator/(const CPlayerMoveState& cState, float fScale)
{
    if (fScale != 0.0f)
    {
        return CPlayerMoveState(cState.m_vVelocity / fScale, cState.m_vPosition / fScale);
    }
    return CPlayerMoveState(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
}

// PC 0x004631C0
CPlayerMoveState GetDerivative(const CPlayerMoveState& cState, Vector vAcceleration)
{
    return CPlayerMoveState(vAcceleration, cState.m_vVelocity);
}

static float QuaternionAngle(const Quaternion& qDelta)
{
    float fW = qDelta.m_fW;
    Vector vAxis(qDelta.m_fX, qDelta.m_fY, qDelta.m_fZ);
    return 2.0f * (float)atan2(sqrt(vAxis * vAxis), fW);
}

// Dead code: not in the PC executable
CPlayerControlCamRelative::CPlayerControlCamRelative()
    : m_cState(Vector(), Vector()),
      m_cLastState(Vector(), Vector())
{
    Init();
}

// PC 0x004633B0
CPlayerControlCamRelative::CPlayerControlCamRelative(const CObjectId& oidPlayer, CAurCamera* pCamera)
    : m_cState(Vector(), Vector()),
      m_cLastState(Vector(), Vector())
{
    Init();
    m_pCamera = pCamera;
    m_oidPlayer = oidPlayer;
}

// PC 0x00464AA0
BOOL CPlayerControlCamRelative::Control(float fTime)
{
    if (g_pAppBase->m_nInputClass == INPUT_CLASS_EXPLORE)
    {
        return ControlExplore(fTime);
    }
    if (g_pAppBase->m_nInputClass == 0)
    {
        return ControlExplore(fTime);
    }

    Vector vFacing(0.0f, 0.0f, 0.0f);
    m_pPlayer = (CCreature*)g_pAppBase->GetCampaign()->GetGameObject(m_oidPlayer);
    if (m_pPlayer && m_pCamera && !m_pPlayer->GetDead())
    {
        if (g_pAppBase->m_nInputClass != INPUT_CLASS_EXPLORE && g_pAppBase->m_nInputClass != 0)
        {
            m_fLeftRight = 0.0f;
            m_fUpDown = 0.0f;
        }
        Vector vLastPosition = m_pPlayer->m_cPositional.GetPosition();
        Vector vInput(-m_fLeftRight, m_fUpDown, 0.0f);
        if (vInput.m_fX != 0.0f && vInput.m_fY != 0.0f)
        {
            vInput.Normalize();
        }

        // after a cut the stick keeps its meaning until it is moved
        if (!m_bKeepFacing && !m_bCameraTransition)
        {
            vFacing = m_pCamera->GetOrientation().zdir();
            m_vLastFacing = vFacing;
            m_vLastInput = vInput;
        }
        else
        {
            float fSame = vInput * m_vLastInput;
            m_vLastInput = vInput;
            if (m_bCameraTransition && fSame < SAME_INPUT_COSINE)
            {
                vFacing = m_pCamera->GetOrientation().zdir();
                m_vLastFacing = vFacing;
                m_bCameraTransition = FALSE;
            }
            else
            {
                vFacing = m_vLastFacing;
            }
        }
        vFacing.m_fZ = 0.0f;
        if (vFacing.m_fX != 0.0f && vFacing.m_fY != 0.0f)
        {
            vFacing.Normalize();
        }
        Quaternion qFacing = YawPitchRoll(Yaw(vFacing), 0.0f, 0.0f);
        unsigned char bIdle = vInput.IsZero();

        // the player turns towards the stick
        if (m_bEnabled && !bIdle)
        {
            Vector vWorld = qFacing * vInput;
            float fWorldYaw = Yaw(vWorld);
            float fYaw = Yaw(m_pPlayer->m_cPositional.GetOrientation());
            if (fYaw < 0.0f)
            {
                fYaw += 360.0f;
            }
            float fDesiredYaw = (fWorldYaw < 0.0f) ? (fWorldYaw + 360.0f) : fWorldYaw;
            float fDelta;
            if (fDesiredYaw > fYaw)
            {
                fDelta = fDesiredYaw - fYaw;
                if (fDelta <= 180.0f)
                {
                    m_fTurnDirection = 1.0f;
                }
                else
                {
                    m_fTurnDirection = -1.0f;
                }
            }
            else
            {
                fDelta = fYaw - fDesiredYaw;
                if (fDelta <= 180.0f)
                {
                    m_fTurnDirection = -1.0f;
                }
                else
                {
                    m_fTurnDirection = 1.0f;
                }
            }
            if (fDelta > 180.0f)
            {
                fDelta = 360.0f - fDelta;
            }
            if (fabsf(fDelta) > 0.1f)
            {
                float fTurn = m_fTurnSpeed * m_fTurnDirection * fTime;
                if (fTurn > fDelta)
                {
                    fTurn = fDelta;
                }
                else if (fTurn < -fDelta)
                {
                    fTurn = -fDelta;
                }
                BOOL bTurn = TRUE;
                if (m_pPlayer->GetCombatState())
                {
                    if (((CPlayerCreature*)m_pPlayer)->GetCamTransitionManager()->GetCombatCamera() == (CCameraCombat*)g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1))
                    {
                        bTurn = FALSE;
                    }
                }
                if (bTurn)
                {
                    Quaternion qTurn;
                    qTurn = YawPitchRoll(fTurn, 0.0f, 0.0f);
                    vWorld = normalize(qTurn * m_pPlayer->m_cPositional.GetOrientation());
                    m_pPlayer->SetOrientation(vWorld, TRUE, FALSE, 360.0f);
                    m_vDirection = vWorld;
                }
            }
        }

        // a slow player without input stands still
        BOOL bMove = TRUE;
        if (bIdle && (m_cLastState.m_vVelocity.m_fX != 0.0f || m_cLastState.m_vVelocity.m_fY != 0.0f) && fabs(m_cLastState.m_vVelocity.m_fX) < STAND_STILL_SPEED && fabs(m_cLastState.m_vVelocity.m_fY) < STAND_STILL_SPEED)
        {
            m_cLastState.m_vVelocity = Vector(0.0f, 0.0f, 0.0f);
            m_cState = m_cLastState;
            bMove = FALSE;
        }
        BOOL bCombatMove;
        if (m_pPlayer->GetCombatState() && m_pPlayer->GetCombatAnimation()->IsMovementAllowed())
        {
            bCombatMove = TRUE;
        }
        else
        {
            bCombatMove = FALSE;
        }
        int nAnimation = 0;
        if (bMove)
        {
            if (vInput.m_fX == 0.0f && vInput.m_fY != 0.0f)
            {
                m_cLastState.m_vVelocity.m_fX = 0.0f;
            }
            if (vInput.m_fY == 0.0f && vInput.m_fX != 0.0f)
            {
                m_cLastState.m_vVelocity.m_fY = 0.0f;
            }

            // the state after the frame, with four steps of Runge and Kutta
            CPlayerMoveState cStep(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
            CPlayerMoveState cFirst(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
            CPlayerMoveState cSecond(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
            CPlayerMoveState cThird(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
            CPlayerMoveState cFourth(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
            Vector vMiddleInput = (vInput + m_vLastMoveInput) * 0.5f;
            cFirst = GetDerivative(m_cLastState, GetAcceleration(m_cLastState.m_vVelocity, m_vLastMoveInput)) * fTime;
            cStep = m_cLastState + cFirst * 0.5f;
            cSecond = GetDerivative(cStep, GetAcceleration(cStep.m_vVelocity, vMiddleInput)) * fTime;
            cStep = m_cLastState + cSecond * 0.5f;
            cThird = GetDerivative(cStep, GetAcceleration(cStep.m_vVelocity, vMiddleInput)) * fTime;
            cStep = m_cLastState + cThird;
            cFourth = GetDerivative(cStep, GetAcceleration(cStep.m_vVelocity, vInput)) * fTime;
            m_cState = m_cLastState + cFirst / 6.0f + cSecond / 3.0f + cThird / 3.0f + cFourth / 6.0f;
            m_vLastMoveInput = vInput;

            Vector vOffset = m_cState.m_vPosition - m_cLastState.m_vPosition;
            if (!vOffset.IsZero() && (!m_pPlayer->GetCombatState() || m_pPlayer->GetCombatAnimation()->IsMovementAllowed()))
            {
                vOffset = qFacing * vOffset;
                Vector vPosition = m_pPlayer->m_cPositional.GetPosition() + vOffset * m_pPlayer->GetTimeFactor();
                float fAnimationSpeed = magnitude(m_cState.m_vVelocity);
                if (bCombatMove)
                {
                    // in combat the player moves in one of eight directions
                    float fSnapped = 0.0f;
                    float fYaw = Yaw(m_pPlayer->m_cPositional.GetOrientation());
                    float fAngle = Yaw(vPosition - vLastPosition) - fYaw;
                    if (fAngle < -180.0f)
                    {
                        fAngle += 360.0f;
                    }
                    else if (fAngle > 180.0f)
                    {
                        fAngle -= 360.0f;
                    }
                    if (fAngle < -22.5f)
                    {
                        if (fAngle < -112.5f)
                        {
                            if (fAngle < -157.5f)
                            {
                                fSnapped = -180.0f;
                                nAnimation = COMBAT_DIRECTION_BACK;
                            }
                            else
                            {
                                fSnapped = -135.0f;
                                nAnimation = COMBAT_DIRECTION_BACK_RIGHT;
                            }
                        }
                        else if (fAngle < -67.5f)
                        {
                            fSnapped = -90.0f;
                            nAnimation = COMBAT_DIRECTION_RIGHT;
                        }
                        else
                        {
                            fSnapped = -45.0f;
                            nAnimation = COMBAT_DIRECTION_FORWARD_RIGHT;
                        }
                    }
                    else if (fAngle > 22.5f)
                    {
                        if (fAngle > 112.5f)
                        {
                            if (fAngle > 157.5f)
                            {
                                fSnapped = 180.0f;
                                nAnimation = COMBAT_DIRECTION_BACK;
                            }
                            else
                            {
                                fSnapped = 135.0f;
                                nAnimation = COMBAT_DIRECTION_BACK_LEFT;
                            }
                        }
                        else if (fAngle > 67.5f)
                        {
                            fSnapped = 90.0f;
                            nAnimation = COMBAT_DIRECTION_LEFT;
                        }
                        else
                        {
                            fSnapped = 45.0f;
                            nAnimation = COMBAT_DIRECTION_FORWARD_LEFT;
                        }
                    }
                    vOffset = YawPitchRoll(fSnapped - fAngle, 0.0f, 0.0f) * vOffset;
                    vPosition = m_pPlayer->m_cPositional.GetPosition() + vOffset * m_pPlayer->GetTimeFactor();
                }
                if (m_pPlayer->SetPrecalculatedPosition(vPosition, NULL) != TRUE)
                {
                    m_vDirection = Vector(0.0f, 0.0f, 0.0f);
                }
            }
            m_cLastState = m_cState;
        }

        float fSpeed;
        if (m_pPlayer->GetCombatState())
        {
            if (m_pPlayer->GetCombatAnimation()->IsMovementAllowed())
            {
                fSpeed = magnitude(m_pPlayer->m_cPositional.GetPosition() - vLastPosition) / fTime;
                m_pPlayer->SetAnimationSpeed(fSpeed, 0.0f);
                m_pPlayer->AsCPlayerCreature()->m_nRepeatedMoves = 0;
                m_pPlayer->PlayAnimationBySpeed(nAnimation, FALSE);
            }
        }
        else
        {
            float fTimeFactor = m_pPlayer->GetTimeFactor();
            fSpeed = fastmag(m_pPlayer->m_cPositional.GetPosition() - vLastPosition) * (1.0f / fTime / fTimeFactor);
            m_pPlayer->SetAnimationSpeed(fSpeed, 0.0f);
            m_pPlayer->PlayAnimationBySpeed(0, FALSE);
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x004634B0
Vector CPlayerControlCamRelative::GetAcceleration(const Vector& vVelocity, const Vector& vDirection)
{
    Vector vDrag = vVelocity * (GetMaxAcceleration() / GetMaxSpeed());
    return vDirection * GetMaxAcceleration() - vDrag;
}

// PC 0x00463210
void CPlayerControlCamRelative::Init()
{
    m_fUpDown = 0;
    m_fLeftRight = 0;
    m_vDirection = Vector(0.0f, 0.0f, 0.0f);
    m_vLastInput = Vector(0.0f, 0.0f, 0.0f);
    m_fTurnSpeed = PLAYER_TURN_SPEED;
    m_vLastFacing = Vector(0.0f, 0.0f, 0.0f);
    m_bKeepFacing = FALSE;
    m_bCameraTransition = FALSE;
    m_fNormalLeftRight = 0.0f;
    m_fReversedLeftRight = 0.0f;
}

// PC 0x00463570
BOOL CPlayerControlCamRelative::ControlExplore(float fTime)
{
    m_pPlayer = (CCreature*)g_pAppBase->GetCampaign()->GetGameObject(m_oidPlayer);
    EXOASSERT(m_pPlayer);
    CPlayerCreature* pPlayerCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();

    // the input is turned from the view of the player into the world
    Vector vFacing(0.0f, 0.0f, 0.0f);
    vFacing = m_pPlayer->m_cPositional.m_vOrientation;
    vFacing.m_fZ = 0.0f;
    if (!vFacing.IsZero())
    {
        vFacing.Normalize();
    }
    Vector vInput(m_fLeftRight, -m_fUpDown, 0.0f);
    Quaternion qFacing = YawPitchRoll(Yaw(vFacing), 0.0f, 0.0f);
    if (m_fLeftRight != 0.0f || m_fUpDown != 0.0f)
    {
        vInput.Normalize();
    }
    if (!g_pAppBase->GetXbInput()->m_aGamepads[0].m_cInputSettings.m_anOptions[INPUT_OPTION_RESERVED6] && !m_pPlayer->GetCombatState() && vInput.m_fY < 0.0f)
    {
        vInput.m_fX = 0.0f;
    }
    {
        CMoveDataCreature cMoveData(m_pPlayer);
        cMoveData.m_fTime = fTime;
        float fScale = g_fLJoystickScale;
        float fAmount = (fabsf(m_fLeftRight) + fabsf(m_fUpDown)) * fScale;
        if (1.0f < fAmount)
        {
            fAmount = 1.0f;
        }
        if (m_pPlayer->GetStatus(STATUS_NO_COMBAT_WALK))
        {
            fAmount = 1.0f;
        }
        Vector vOrientation(0.0f, 0.0f, 0.0f);
        Vector vVelocity(0.0f, 0.0f, 0.0f);
        if (m_pPlayer->GetMainCombatTarget() != CObjectId::INVALID_OID)
        {
            // the player looks at the one he fights
            CCreature* pTarget = (CCreature*)g_pAppBase->GetCampaign()->GetGameObject(m_pPlayer->GetMainCombatTarget());
            vOrientation = pTarget->m_cPositional.m_vPosition - m_pPlayer->m_cPositional.m_vPosition;
            if (m_pPlayer->GetStatus(STATUS_FORWARD_RUN))
            {
                Vector vHeading;
                vHeading = qFacing * vInput;
                float fAngle = QuaternionAngle(RotationArc(vHeading, vOrientation));
                float fDifference = fabsf(fAngle);
                if (fDifference < COMBAT_FORWARD_ANGLE * DEG_TO_RAD)
                {
                    vOrientation = vHeading;
                }
                else
                {
                    float fDelay = g_fCombatRunDelay;
                    g_fTimeInCombatDirectionForward = fDelay;
                }
            }
            vOrientation.m_fZ = 0.0f;
            vOrientation.Normalize();
            if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA)
            {
                int nArea = g_pAppBase->GetCampaign()->GetActiveAreaIndex();
                if (nArea == AREA_INDEX_TURNED_CAMERA)
                {
                    // the input keeps its sense while the player passes under the camera
                    float fYaw = Yaw(vOrientation);
                    float fLimit = 90.0f;
                    if (fYaw >= -fLimit && fYaw <= fLimit)
                    {
                        m_bReversed = TRUE;
                        m_fReversedLeftRight = m_fLeftRight;
                        if (!(m_fNormalLeftRight < 0.0f && m_fLeftRight < 0.0f) && !(m_fNormalLeftRight > 0.0f && m_fLeftRight > 0.0f))
                        {
                            m_fNormalLeftRight = 0.0f;
                            vInput = -vInput;
                        }
                    }
                    else
                    {
                        m_fNormalLeftRight = m_fLeftRight;
                        m_bReversed = FALSE;
                        if ((m_fReversedLeftRight < 0.0f && m_fLeftRight < 0.0f) || (m_fReversedLeftRight > 0.0f && m_fLeftRight > 0.0f))
                        {
                            vInput = -vInput;
                        }
                        else
                        {
                            m_fReversedLeftRight = 0.0f;
                        }
                    }
                }
            }
            vVelocity = (qFacing * vInput) * (cMoveData.m_fMaxVelocity * fAmount);
        }
        else
        {
            Vector vForward(0.0f, 1.0f, 0.0f);
            vOrientation = vFacing;
            if (pPlayerCreature && m_bEnabled)
            {
                // the camera input turns the player
                float fAverage = (pPlayerCreature->m_fPreviousTurnInput + pPlayerCreature->m_fTurnInput) * 0.5f;
                float fTurn = fAverage * 0.5f;
                float fMaxTurn = 89.5f;
                if (fTurn < -fMaxTurn)
                {
                    fTurn = -fMaxTurn;
                }
                else if (fTurn > fMaxTurn)
                {
                    fTurn = fMaxTurn;
                }
                Vector vCurrent;
                vCurrent = cMoveData.m_vOrientation;
                float fCurrent = Yaw(vCurrent);
                float fYaw = fCurrent - fTurn;
                Quaternion qTurn;
                qTurn = YawPitchRoll(fYaw, 0.0f, 0.0f);
                vForward = qTurn * vForward;
                vOrientation = vForward;
            }
            Quaternion qOrientation = YawPitchRoll(Yaw(vOrientation), 0.0f, 0.0f);
            if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA)
            {
                int nArea = g_pAppBase->GetCampaign()->GetActiveAreaIndex();
                if (nArea == AREA_INDEX_TURNED_CAMERA)
                {
                    float fYaw = Yaw(vOrientation);
                    Quaternion qRoll = YawPitchRoll(0.0f, 0.0f, fYaw);
                    vInput = qRoll * vInput;
                    vInput.m_fX = -vInput.m_fX;
                    float fLimit = 90.0f;
                    if (fYaw >= -fLimit && fYaw <= fLimit)
                    {
                        m_bReversed = TRUE;
                        vInput.m_fY = -vInput.m_fY;
                    }
                    else
                    {
                        m_bReversed = FALSE;
                    }
                }
            }
            Vector vWorld = qOrientation * vInput;
            vWorld.Normalize();
            BOOL bWalking = pPlayerCreature->m_bWalking;
            cMoveData.m_vInputDirection = vInput;
            if (bWalking && !pPlayerCreature->GetCombatState())
            {
                vVelocity = vWorld * (cMoveData.m_fMaxVelocity * fAmount * WALK_SPEED_FACTOR);
            }
            else
            {
                vVelocity = vWorld * (cMoveData.m_fMaxVelocity * fAmount);
            }
            if (g_pAppBase->GetCampaign()->GetCamera()->GetBehavior(-1)->GetType() == BEHAVIOUR_TYPE_CUTSCENE_CAMERA)
            {
                int nArea = g_pAppBase->GetCampaign()->GetActiveAreaIndex();
                if (nArea == AREA_INDEX_TURNED_CAMERA)
                {
                    float fYaw = Yaw(vOrientation);
                    float fTurned = fabsf(fYaw);
                    Vector vAlong(m_fLeftRight, -m_fUpDown, 0.0f);
                    Vector vAcross(-m_fUpDown, m_fLeftRight, 0.0f);
                    Quaternion qYaw;
                    qYaw = YawPitchRoll(fYaw, 0.0f, 0.0f);
                    float fFront = 45.0f;
                    float fBack = 135.0f;
                    if (!(fTurned <= fFront || fTurned >= fBack))
                    {
                        if (fYaw > 0.0f)
                        {
                            vAcross.m_fY = -vAcross.m_fY;
                            vAcross = -vAcross;
                        }
                        else
                        {
                            vAcross.m_fY = -vAcross.m_fY;
                        }
                        vVelocity = qYaw * vAcross;
                    }
                    else if (fTurned <= fFront)
                    {
                        vVelocity = qYaw * -vAlong;
                    }
                    else
                    {
                        vVelocity = qYaw * vAlong;
                    }
                    vVelocity.Normalize();
                    vVelocity = vVelocity * (cMoveData.m_fMaxVelocity * fAmount);
                }
            }
        }
        if (IsNan(vVelocity))
        {
            SetVector(vVelocity, 0.0f, 0.0f, 0.0f);
        }

        // the first frame of an evasion
        // pushes the player off
        if (pPlayerCreature->GetStatus(STATUS_EVASION))
        {
            if (!playerIsEvading)
            {
                playerIsEvading = TRUE;
                vVelocity.m_fY += 1.0f;
            }
        }
        else
        {
            playerIsEvading = FALSE;
        }
        cMoveData.m_vDesiredOrientation = vOrientation;
        cMoveData.SetDesiredVelocity(vVelocity);
        cMoveData.SetTestTriggers(TRUE);
        BOOL bValid = cMoveData.m_bValid;
        if (bValid)
        {
            int nMoved = CMovementSystem().Move(cMoveData);
            BOOL bStuck = nMoved == 0;
            if (m_pPlayer->AsCPlayerCreature())
            {
                CPlayerCreature* pMoved = m_pPlayer->AsCPlayerCreature();
                pMoved->SetStuckThisFrame(bStuck);
            }
        }
    }
    if (m_fLeftRight == 0.0f && m_fUpDown == 0.0f)
    {
        m_pPlayer->SetAnimationSpeed(0.0f, 0.0f);
        m_pPlayer->PlayAnimationBySpeed(0, FALSE);
    }
    return TRUE;
}

// PC 0x00463290
float CPlayerControlCamRelative::GetMaxSpeed()
{
    if (GetPlayer())
    {
        if (m_pPlayer->m_nCombatState && m_pPlayer->m_pCombatAnimation->IsMovementAllowed())
        {
            return g_pAppBase->GetCombat()->m_pCombatStyles->GetStyleTree()->GetStyleGroup(m_pPlayer->GetCurrentStyle())->m_fCombatWalkSpeed * COMBAT_RUN_SPEED_FACTOR;
        }
        CCreature* pPlayer = GetPlayer();
        float fMaxSpeed = pPlayer->m_pAppearance->m_fRunSpeed;
        if (GetPlayer()->AsCPlayerCreature()->GetStatus(STATUS_FOCUS_MODE))
        {
            fMaxSpeed += fMaxSpeed;
        }
        return fMaxSpeed;
    }
    return DEFAULT_MAX_SPEED;
}

// PC 0x00463350
void CPlayerControlCamRelative::SetMaxSpeed(float fMaxSpeed)
{
    if (GetPlayer())
    {
        GetPlayer()->m_pAppearance->m_fRunSpeed = fMaxSpeed;
    }
}

float CPlayerControlCamRelative::GetAcceleration()
{
    if (GetPlayer())
    {
        return GetPlayer()->m_pAppearance->m_fDriveAcceleration;
    }
    return DEFAULT_MAX_ACCELERATION;
}

void CPlayerControlCamRelative::SetAcceleration(float fAcceleration)
{
    if (GetPlayer())
    {
        GetPlayer()->m_pAppearance->m_fDriveAcceleration = fAcceleration;
    }
}

void CPlayerControlCamRelative::ResestInput()
{
    m_fLeftRight = 0;
    m_fUpDown = 0;
    m_fNormalLeftRight = 0.0f;
    m_fReversedLeftRight = 0.0f;
}

float CPlayerControlCamRelative::GetMaxAcceleration()
{
    return GetPlayer() ? GetPlayer()->m_pAppearance->m_fDriveAcceleration : DEFAULT_MAX_ACCELERATION;
}
