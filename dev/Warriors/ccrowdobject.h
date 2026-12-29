#ifndef _CCROWDOBJECT_H_
#define _CCROWDOBJECT_H_

#include "cgameobject.h"

class CAnimBaseHead;
class CCreatureAppearance;
class CResCrowdObject;
class CCrowdObject;

#define CROWD_MAX_POINTS            6
#define CROWD_MAX_GOALS             30
#define CROWD_MAX_VEHICLES          60
#define CROWDGOAL_NUM_ACTIONS       4

// What a goal is for (CCrowdGoal::m_nType)
#define CROWDGOAL_TYPE_NORMAL       1
#define CROWDGOAL_TYPE_SPAWN        2
#define CROWDGOAL_TYPE_KILL         3

///////////////////////////////////////////////////////////////////////////////
//  CCrowdAttribute
//
//  One kind of character of a crowd: its share, its row of the appearance
//  table and the colours it may wear.
///////////////////////////////////////////////////////////////////////////////

class CCrowdAttribute
{
public:
    float m_fMixRatio;                      // +0
    int m_nAppearance;                      // +4
    CExoArrayList<Vector> m_lPalette;       // +8
};

///////////////////////////////////////////////////////////////////////////////
//  CCrowdGoal
//
//  A place the members of a crowd walk to (28 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCrowdGoal
{
public:
    CCrowdGoal()
    {
        memset(this, 0, sizeof(CCrowdGoal));
    }

    Vector GetPosition() { return m_vPosition; }
    float GetRadius() { return m_fRadius; }
    void SetPosition(Vector vPosition);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadActionList(CResGFF* pRes, CResStruct* pStruct);
    void Clean();
    void CleanVisualize();
    void Init();
    void SetRadius(float fRadius);

    unsigned char m_nType;                  // +0, CROWDGOAL_TYPE_
    Vector m_vPosition;                     // +4
    float m_fRadius;                        // +16
    float m_fLoiter;                        // +20
    unsigned char m_nActions[CROWDGOAL_NUM_ACTIONS];    // +24
};

///////////////////////////////////////////////////////////////////////////////
//  CCrowdVehicle
//
//  A member of a crowd (116 bytes), steered by the sum of simple forces.
///////////////////////////////////////////////////////////////////////////////

class CCrowdVehicle
{
public:
    CCrowdVehicle();
    ~CCrowdVehicle() { Clean(); }

    Vector GetPosition() { return m_vPosition; }
    Vector GetOrientation() { return m_vOrientation; }
    Vector GetVelocity() { return m_vVelocity; }
    Vector GetSteer() { return m_vSteer; }
    CCrowdGoal* GetGoal() { return m_pGoal; }
    void SetGoal(CCrowdGoal* pGoal)
    {
        m_pGoal = pGoal;
        m_vGoalPosition = pGoal->m_vPosition;
    }

    void SetOrientation(Vector vOrientation);
    void SetPosition(Vector vPosition);
    void UnloadAppearance();
    void Clean();
    void LoadAppearance(const CCrowdAttribute& cAttribute);
    void UpdateModel(CResCrowdObject* pRes, BOOL bFlat);
    Vector SteerBoundary(Vector vCentre, float fRadius, CCrowdObject* pCrowd, BOOL bReverse);
    Vector SteerContainment(BOOL bReverse);
    Vector SteerSeperationPlayer(Vector vPlayer, Vector vFollower);
    Vector SteerSeperation(CCrowdVehicle* pVehicles, int nVehicles);
    Vector SteerStop(int nReason);
    Vector SteerSeek();
    Vector Steer(Vector vCentre, float fRadius, Vector vPlayer, CCrowdVehicle* pVehicles, int nVehicles, bool bThink,
                 CResCrowdObject* pRes, CCrowdObject* pCrowd, Vector vFollower);
    void CleanVisualize();
    void Init();
    Vector SteerConstrain(Vector);
    Vector SteerRandom(Vector);
    Vector SteerWander();

    // What a member of the crowd does (m_nState)
    static const unsigned char STATE_NONE;
    static const unsigned char STATE_SEEK;
    static const unsigned char STATE_WAIT;
    static const unsigned char STATE_ACTION;
    static const unsigned char STATE_DIE;
    static const unsigned char STATE_STOP;

    static float MASS;
    static float MAX_FORCE;
    static float MAX_SPEED;
    static float HEIGHT;
    static float RADIUS;
    static float MIN_SPEED_STAND;

    Vector m_vPosition;                     // +0
    Vector m_vGoalPosition;                 // +12
    Vector m_vVelocity;                     // +24
    Vector m_vSteer;                        // +36
    Vector m_vSide;                         // +48
    Vector m_vOrientation;                  // +60
    unsigned char m_nActivity;              // +72
    unsigned char m_nState;                 // +73, STATE_
    float m_fStateTime;                     // +76, the seconds left in the state
    BOOL m_bNearPlayer;                      // +80
    unsigned char m_nActivityLevel;         // +84
    int m_nAnimation;                       // +88
    CCrowdGoal* m_pGoal;                    // +92
    float m_fDistanceMoved;                 // +96, since the last height test
    CAnimBaseHead* m_pAnimBase;             // +100
    int m_nReserved104;                     // +104, not named yet
    int m_nReserved108;                     // +108, not named yet
    CCreatureAppearance* m_pAppearance;     // +112
};

///////////////////////////////////////////////////////////////////////////////
//  CCrowdObject
//
//  A crowd (8032 bytes): the area it stays in, its goals and its members.
///////////////////////////////////////////////////////////////////////////////

class CCrowdObject : public CGameObject
{
public:
    CCrowdObject();

    virtual void Clean();
    virtual void Init();
    virtual void Update();
    virtual CCrowdObject* AsCCrowdObject() { return this; }
    virtual BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    virtual BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    virtual void CreateStaticCResObject();
    virtual void EventHandler(unsigned long nEventId, CObjectId oidCaller, CAIVariantData cData, unsigned long nCalendarDay, unsigned long nTimeOfDay);
    virtual void Activate();
    virtual void Deactivate(BOOL bKeepActive);
    // PC 0x004D77A0
    virtual float GetPersonalSpace()
    {
        return m_fPersonalSpace;
    }

    int GetAppearanceType();
    void LoadAppearance();
    void UnloadAppearance();
    void SetRandomSpawnPoint();
    BOOL IsInCrowdPoly(const Vector& vPosition);
    void SpawnAndKill();
    void UpdateVehicles(bool bThink);
    void PrintSelectedVehicle();
    void AssignVehicleActivityLevels();
    void CleanVisualize();

    Vector m_vPolygon[CROWD_MAX_POINTS];    // +64
    Vector m_vCentre;                       // +136
    float m_fRadius;                        // +148
    int m_nPoints;                          // +152
    Vector m_vPlayerPosition;               // +156
    float m_fReserved168;                   // +168, not named yet
    CCrowdGoal m_cGoals[CROWD_MAX_GOALS];   // +172
    CCrowdVehicle m_cVehicles[CROWD_MAX_VEHICLES];  // +1012
    int m_nVehicles;                        // +7972
    int m_nSelectedVehicle;                 // +7976
    unsigned char m_nGoals;                 // +7980
    unsigned char m_nActivityLevel;         // +7981
    unsigned __int64 m_nLastThinkUpdate;    // +7984
    unsigned __int64 m_nThinkInterval;      // +7992
    int m_nFrameCount;                      // +8000
    float m_fPersonalSpace;                 // +8004
    float m_fMinX;                          // +8008
    float m_fMinY;                          // +8012
    float m_fMaxX;                          // +8016
    float m_fMaxY;                          // +8020
    BOOL m_bFlat;                            // +8024, on flat ground: no height tests

    static const __int64 DEFAULT_FREQUENCY;
    static const float DEFAULT_RADIUS;
};

#endif
