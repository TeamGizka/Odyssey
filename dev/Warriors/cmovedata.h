#ifndef _CMOVEDATA_H_
#define _CMOVEDATA_H_
#include "exobase.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CArea;
class CPathInfo;
class CCreature;
class CGroundPile;
class CMoveDataCreature;

// How the movement system treats a move (CMoveData::m_nMoveFlags)
#define MOVE_FLAG_INSTANT_TURN      2
#define MOVE_FLAG_FORCED            4
#define MOVE_FLAG_NO_COLLISION      8
#define MOVE_FLAG_ALL               0x1F
inline void SetVector(Vector& vResult, const float& fX, const float& fY, const float& fZ)
{
    vResult.m_fX = fX;
    vResult.m_fY = fY;
    vResult.m_fZ = fZ;
}
// [INFERRED] The height alone, for a vector that is a member of the caller.
inline void SetVectorZ(Vector& vResult, float fZ)
{
    vResult.m_fZ = fZ;
}

///////////////////////////////////////////////////////////////////////////////
//  CMoveData
//
//  One step of an object for the movement system (144 bytes): where it is,
//  where it wants to go, and what it can walk on.
///////////////////////////////////////////////////////////////////////////////

class CMoveData
{
public:
    CMoveData(CArea* pArea);

    virtual BOOL CheckPositionOnly() { return TRUE; }
    virtual CMoveDataCreature* IsCMoveDataCreature() { return NULL; }
    virtual void SetDesiredVelocity(const Vector& vVelocity) { m_vDesiredVelocity = vVelocity; }
    virtual int GetBlockingMaterialMask() { return m_nBlockingMaterialMask; }
    // PC 0x0045BF00
    virtual int GetNonBlockingMaterialMask() { return m_nNonBlockingMaterialMask; }
    // PC 0x0045BF70
    virtual void ApplyNewValuesToObject(const Vector& vPosition, const Vector& vOrientation, const Vector& vVelocity) { SetPosition(vPosition); }
    virtual BOOL UseOwnRules() { return FALSE; }
    // PC 0x0045BF10
    virtual BOOL GetTestTriggers() { return m_bTestTriggers; }
    virtual void SetTestTriggers(BOOL bTestTriggers) { m_bTestTriggers = TRUE; }
    // PC 0x0045BF30
    virtual void SetBlockingMaterialMask(int nMask) { m_nBlockingMaterialMask = nMask; }
    virtual void SetNonBlockingMaterialMask(int nMask) { m_nNonBlockingMaterialMask = nMask; }
    virtual BOOL ShouldPreventJitter() const { return FALSE; }
    virtual Vector GetJitterPreviousMovement() const { return Vector(0.0f, 0.0f, 0.0f); }
    virtual Vector GetJitterPreviousDesiredMovement() const { return Vector(0.0f, 0.0f, 0.0f); }
    virtual int GetJitterFrameCount() const { return 0; }
    virtual void ClearJittering() {}
    virtual void SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount) {}

    BOOL ClearData();
    Vector GetOrientation() { return m_vOrientation; }
    Vector GetDesiredOrientation() { return m_vDesiredOrientation; }
    Vector GetPosition() { return m_vPosition; }
    void SetPosition(const Vector& vPosition) { m_vPosition = vPosition; }
    Vector GetDesiredPosition() { return m_vDesiredPosition; }
    Vector GetVelocity() { return m_vVelocity; }
    Vector GetDesiredVelocity() { return m_vDesiredVelocity; }
    CArea* GetArea() { return m_pArea; }
    CPathInfo* GetPathInfo() { return m_pPathInfo; }
    float GetPersonalSpace() { return m_fPersonalSpace; }
    float GetHeight() { return m_fHeight; }

    BOOL m_bValid;                           // +4
    CArea* m_pArea;                         // +8
    CPathInfo* m_pPathInfo;                 // +12
    unsigned long m_nMoveFlags;             // +16, MOVE_FLAG_
    BOOL m_bUseRungeKutta;                   // +20
    unsigned int m_nCombatState;            // +24
    CObjectId m_oidSelf;                    // +28
    float m_fMaxVelocity;                   // +32
    float m_fTime;                          // +36, the seconds of the step
    float m_fAcceleration;                  // +40
    float m_fSpinRate;                      // +44, degrees a second
    float m_fPersonalSpace;                 // +48
    float m_fHeight;                        // +52
    float m_fTimeFactor;                    // +56
    Vector m_vPosition;                     // +60
    Vector m_vDesiredPosition;              // +72
    Vector m_vVelocity;                     // +84
    Vector m_vDesiredVelocity;              // +96
    Vector m_vOrientation;                  // +108
    Vector m_vDesiredOrientation;           // +120
    int m_nBlockingMaterialMask;            // +132
    int m_nNonBlockingMaterialMask;         // +136
    BOOL m_bTestTriggers;                    // +140
};

///////////////////////////////////////////////////////////////////////////////
//  CMoveDataCreature
///////////////////////////////////////////////////////////////////////////////

class CMoveDataCreature : public CMoveData
{
public:
    CMoveDataCreature(CCreature* pCreature);

    virtual BOOL CheckPositionOnly() { return FALSE; }
    virtual CMoveDataCreature* IsCMoveDataCreature() { return this; }
    virtual void SetDesiredVelocity(const Vector& vVelocity);
    virtual int GetBlockingMaterialMask();
    virtual int GetNonBlockingMaterialMask();
    virtual void ApplyNewValuesToObject(const Vector& vPosition, const Vector& vOrientation, const Vector& vVelocity);
    virtual BOOL UseOwnRules();
    virtual void SetBlockingMaterialMask(int nMask) {}
    virtual BOOL ShouldPreventJitter() const;
    virtual Vector GetJitterPreviousMovement() const;
    virtual Vector GetJitterPreviousDesiredMovement() const;
    virtual int GetJitterFrameCount() const;
    virtual void ClearJittering();
    virtual void SetJittering(const Vector& vMovement, const Vector& vDesiredMovement, int nFrameCount);
    virtual void SetNonBlockingMaterialMask() {}

    void GetCombatMovementDirection(Vector vOrientation, Vector vMovement, float* pfAngle, int* pnDirection);
    BOOL UseTurnAnim();

    CCreature* m_pCreature;                 // +144
    Vector m_vInputDirection;               // +148
};

///////////////////////////////////////////////////////////////////////////////
//  CMoveDataGroundPile
///////////////////////////////////////////////////////////////////////////////

class CMoveDataGroundPile : public CMoveData
{
public:
    CMoveDataGroundPile(CGroundPile* pGroundPile);

    virtual BOOL CheckPositionOnly() { return FALSE; }
    virtual int GetBlockingMaterialMask();
    virtual int GetNonBlockingMaterialMask();
    virtual void ApplyNewValuesToObject(const Vector& vPosition, const Vector& vOrientation, const Vector& vVelocity);
    virtual void SetBlockingMaterialMask(int nMask) {}
    virtual void SetNonBlockingMaterialMask() {}

    CGroundPile* m_pGroundPile;             // +144
};
extern float g_fCombatRunDelay;
extern float g_fTimeInCombatDirectionForward;

#endif
