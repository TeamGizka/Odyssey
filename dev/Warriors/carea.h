#ifndef _CAREA_H_
#define _CAREA_H_

#include "cgameobject.h"
#include "croom.h"

class CAurScene;
class CAurRoom;

// The shapes of GetFirstObjectInShape (nwscript SHAPE_*)
#define SHAPE_SPELLCYLINDER             0
#define SHAPE_CONE                      1
#define SHAPE_CUBE                      2
#define SHAPE_SPELLCONE                 3
#define SHAPE_SPHERE                    4

#define SHAPE_CYLINDER_RADIUS           1.5f
#define SHAPE_DIRECTION_EPSILON_SQUARED 1.0e-8f
#define SHAPE_SPELLCONE_COSINE          0.866f

///////////////////////////////////////////////////////////////////////////////
//  CArea
//
//  An area of the campaign (600 bytes): the declaration the script commands
//  need.  The second base class (IRoomSettingsReader at +80) is not declared
//  yet.
///////////////////////////////////////////////////////////////////////////////

class C2DA;

class CArea : public CGameObject
{
public:
    CArea();

    virtual void CreateStaticCResObject();

    void SetAllFOWExplored();
    void ShowAllGroundPiles(int bShow);
    int UnloadRoom(CResRef& cRoom);
    void ClearFOWCellWorldSpace(Vector& vPosition);
    void SetFOWCellWorldSpace(Vector& vPosition);
    BOOL SaveVisibilityGraph();
    BOOL RestoreVisibilityGraph();
    void EnableHalfShadowsAllCreatures();
    void OverrideMainAreaMusic(unsigned short nState);
    void SetFogColour(Vector vColour);
    CAurScene* GetScene() { return m_pScene; }
    int GetAllInRange(const Vector& vPosition, unsigned long nObjectType, float fRange, CObjectId** ppList, int bSelectable);
    CObjectId GetNearest(const Vector& vPosition, unsigned long nObjectType, float fRange, unsigned char nNth);
    CGameObject* GetFirstObject(unsigned long nObjectFilter, unsigned long& nIterator);
    CGameObject* GetNextObject(unsigned long nObjectFilter, unsigned long& nIterator);
    BOOL ClearLineOfSight(const Vector& vStart, const Vector& vEnd, Vector* pvHit);
    BOOL InSubAreas(Vector vPosition, CExoArrayList<CObjectId>* plSubAreas, int bAll);
    BOOL ResolveSubAreaTransitions(const Vector& vPosition, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered);
    BOOL ResolveSubAreaTransitionsIntersect(const Vector& vFrom, const Vector& vTo, CExoArrayList<CObjectId>* plExited, CExoArrayList<CObjectId>* plEntered);
    Vector ComputeAwayVector(Vector vStart, Vector vAwayFrom, float fRange, float fPersonalSpace, unsigned long oidMover);

    int GetRoomIndex(const Vector& vPosition);
    float ComputeHeight(Vector vPosition, int bWalkable, int bDrivable);
    int PreloadRoom(CResRef& cRoom);
    void HandleHenchmenRims(int nBaseCamp, int nState, CAurRoom* pAuroraRoom);
    CRoom* GetRoom(int nRoom)
    {
        if (nRoom >= 0 && nRoom < m_nRooms)
        {
            return &m_pRooms[nRoom];
        }
        return NULL;
    }

    unsigned char m_pReserved64[388];       // +64, not named yet
    CRoom* m_pRooms;                        // +452
    CAurScene* m_pScene;                    // +456
    unsigned char m_pReserved460[4];        // +460, not named yet
    Vector m_vFogColour;                    // +464
    unsigned char m_pReserved476[48];       // +476, not named yet
    int m_nRooms;                           // +524
    unsigned char m_pReserved528[8];        // +528, not named yet
    int m_bOceanOverride;                   // +536
    unsigned char m_pReserved540[44];       // +540, not named yet
    C2DA* m_pRewardsTable;                  // +584
    C2DA* m_pTreasureTable;                 // +588
    unsigned char m_pReserved592[8];        // +592, not named yet
};

#endif
