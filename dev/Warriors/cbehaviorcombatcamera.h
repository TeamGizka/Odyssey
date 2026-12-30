#ifndef _CBEHAVIORCOMBATCAMERA_H_
#define _CBEHAVIORCOMBATCAMERA_H_

#include "exobase.h"
#include "cbehaviourcamera.h"
#include "cobjectid.h"

class CActionTrigger;
class CCameraCombat;
class CCreature;
class CGameObject;
class CPlayerCreature;
class CWalkHitInfo;

#define COMBAT_CAMERA_RECTANGLE_POINTS  4
#define COMBAT_CAMERA_BEHAVIOR_DEFAULT      0
#define COMBAT_CAMERA_BEHAVIOR_FOCUS        1
#define COMBAT_CAMERA_BEHAVIOR_TRANSFORMATION 5
#define COMBAT_CAMERA_BEHAVIOR_NOTARGET     6
#define COMBAT_CAMERA_BEHAVIOR_ROTATION     7
#define COMBAT_CAMERA_BEHAVIOR_DEFAULTCLOSE 9
#define COMBAT_CAMERA_BEHAVIOR_DEFAULTFAR   10
///////////////////////////////////////////////////////////////////////////////
//  CCombatMoveCamera
//
//  The rectangle around the two fighters the combat camera moves on (136
//  bytes).
///////////////////////////////////////////////////////////////////////////////

class CCombatMoveCamera
{
public:
    CCombatMoveCamera(CAurObject* pCamera);
    virtual ~CCombatMoveCamera();

    BOOL GetInStairs();
    void GetRectangleUpdateSpeed(Vector* pRectangle, float& fSpeed, float& fHeightSpeed);
    Vector GetCameraHookPosition(CGameObject* pObject, BOOL bGroundHeight);
    void RepositionEdge();
    int GetBehavior() { return m_nBehavior; }
    BOOL IsFreeBehavior() { return m_nBehavior == COMBAT_CAMERA_BEHAVIOR_DEFAULT || m_nBehavior == COMBAT_CAMERA_BEHAVIOR_DEFAULTCLOSE || m_nBehavior == COMBAT_CAMERA_BEHAVIOR_DEFAULTFAR; }
    Vector GetEdge(int nEdge) { return m_vEdges[nEdge]; }
    void SetDefaultEdgesPosition(CGameObject* pTarget1, CGameObject* pTarget2);
    Vector* TwoTargetRect();
    Vector* OneTargetRectFollowPlayer(CObjectId oidTarget);
    Vector* OneTargetRect(CObjectId oidTarget);
    Vector* GetCameraRectangle(CObjectId oidTarget1, CObjectId oidTarget2);

    CAurObject* m_pCamera;                  // +4
    CCameraCombat* m_pCombatCamera;         // +8
    int m_nBehavior;                        // +12
    CObjectId m_oidTarget1;                 // +16
    CObjectId m_oidTarget2;                 // +20
    CGameObject* m_pTarget1;                // +24
    CGameObject* m_pTarget2;                // +28
    Vector m_vEdges[2];                     // +32, one behind each target
    Vector m_vRectangle[COMBAT_CAMERA_RECTANGLE_POINTS]; // +56
    float m_fHeight;                        // +104, of the shorter target
    BOOL m_bPositiveAngle;                  // +108
    BOOL m_bFollowPlayer;                    // +112
    Vector m_vLastOpponentPosition;         // +116
    BOOL m_bResetEdges;                      // +128
    int m_nResetEdgesFrames;                // +132
};

///////////////////////////////////////////////////////////////////////////////
//  CCameraCombat
//
//  The camera of the combat mode (272 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCameraCombat : public CBehaviourCamera
{
public:
    CCameraCombat(CAurObject* pCamera, const CObjectId& oidTarget1, const CObjectId& oidTarget2);
    virtual ~CCameraCombat();

    virtual int Control(float fTimeStep);
    // PC 0x004124F0
    virtual int GetType()
    {
        return BEHAVIOUR_TYPE_COMBAT_CAMERA;
    }
    // PC 0x00417770
    virtual void ResetPosition()
    {
        Activate(TRUE);
    }

    BOOL IsOrbiting();
    BOOL IsPlayerDoingCombatMove(CPlayerCreature* pPlayer);
    float FindNewAngle(Vector vFirst, Vector vSecond, int nMethod, BOOL bLimit);
    void AdjustCameraFocusFactors(CPlayerCreature* pPlayer);
    float CheckHeight(Vector vPosition);
    Vector Rotate2D(Vector& vDirection, float fDegrees);
    int FindTarget1Orientation(Vector& vDirection, Vector& vTarget1, Vector& vTarget2, BOOL bSideOnly);
    void CleanPlaceableTransparencyFlag();
    BOOL SetPlaceableTransparency();
    BOOL CreatureHitCheck(Vector vPosition);
    void ResetAlpha();
    void SetCameraOrientation(Vector vPosition, Vector vTarget, float fTimeStep, CPlayerCreature* pPlayer);
    void SetMemberVariables(CPlayerCreature* pPlayer);
    float ConstraintAngle(BOOL bInstant);
    void SetBehaviorParameters(BOOL bInstant);
    void SetCombatCameraBehavior(int nBehavior, BOOL bInstant = FALSE);
    int PlaceableHitCheck(Vector vPosition, CWalkHitInfo* pHitInfo);
    int CameraHitCheck(Vector& vStart, Vector& vEnd, CWalkHitInfo* pHitInfo);
    void UpdateAngle(int nMethod, BOOL bInstant, BOOL bLimit = FALSE);
    Vector ClipCamera(Vector& vStart, Vector& vEnd);
    BOOL AdjustCameraAngle(float fDistance);
    int AdjustOrbitAngle(const CActionTrigger* pTrigger);
    void SetTargets(const CObjectId& oidTarget1, const CObjectId& oidTarget2, BOOL bInstant = TRUE);
    void Activate(BOOL bInstant);
    void GetCameraPosition(Vector& vPosition, Vector& vTarget);
    BOOL SetCameraPosition(float fTimeStep);
    void AdjustDistance(const CActionTrigger*);
    void AdjustViewAngle(Vector&, Vector&, float);
    BOOL IsBetween(CGameObject*, CGameObject*, CGameObject*);
    BOOL LineIntersect2D(Vector vStart1, Vector vDirection1, Vector vStart2, Vector vDirection2, Vector& vIntersection);
    void SetOrbitAngle(float fOrbitAngle);
    float GetAngle() { return m_fAngle; }

    CObjectId m_oidTarget1;                 // +56
    CObjectId m_oidTarget2;                 // +60
    CGameObject* m_pTarget1;                // +64
    CGameObject* m_pTarget2;                // +68
    float m_fMinHeight;                     // +72
    float m_fOrbitReleaseTime;              // +76
    float m_fHeightOffset;                  // +80
    float m_fMaxHeight;                     // +84, above the ground
    float m_fFocusSpeed;                    // +88
    float m_fAngleSpeed;                    // +92
    float m_fDefaultAngle;                  // +96
    int m_nAngleFrames;                     // +100
    int m_nLastBehavior;                    // +104
    Vector m_vLookAtPosition;               // +108
    BOOL m_bFirstUpdate;                    // +120
    BOOL m_bEdgesMoved;                     // +124
    float m_fWidth;                         // +128
    int m_nOrbitInput;                      // +132
    Vector m_vClippedPosition;              // +136
    int m_nOrbitAngle;                      // +148
    float m_fDesiredFocus[3];               // +152
    float m_fAngle;                         // +164
    float m_fFocus[3];                      // +168
    float m_fMaxAngle;                      // +180
    float m_fFreeDistanceFactor;             // +184
    float m_fFreeHeightFactor;               // +188
    float m_fAngleStep;                      // +192
    CCombatMoveCamera* m_pMoveCamera;       // +196
    BOOL m_bOrbiting;                       // +200
    BOOL m_bKeepFocus;                       // +204
    BOOL m_bKeepAngle;                      // +208
    BOOL m_bIgnoreMinDistance;              // +212
    float m_fTargetRadius;                  // +216, the room the two targets need
    float m_fPlayerDistance;                // +220, from the camera to the player
    float m_fOrbitSpeed;                     // +224
    float m_fOrbitRadius;                   // +228
    Vector m_vSmoothedTarget;               // +232
    BOOL m_bHoldOrbitPosition;              // +244
    BOOL m_bAngleUpdatePending;             // +248
    float m_fViewAngle;                     // +252
    BOOL m_bOrbitRecovery;                  // +256
    int m_nOrbitRecoveryFrames;             // +260
    int m_nDefaultBehavior;                 // +264
    int m_nPreviousBehavior;                // +268
};

#endif
