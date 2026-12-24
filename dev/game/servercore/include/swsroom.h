#ifndef __SWSROOM_H__
#define __SWSROOM_H__

class CSWRoomSurfaceMesh;
class CSWRoomSurfaceMeshHitInfo;
class Vector;
#include "swroom.h"
#include "swroomsurfacemesh.h"

class CWalkHitInfo;

class CSWSRoom : public CSWRoom
{
public:
    CSWSRoom();
    virtual ~CSWSRoom();
    void DestroyWalkMesh();

    int GetAdjacentRoom(int nEdge);
    float ComputeHeight(Vector vPosition, BOOL bWalkable);
    float ComputeHeight(BOOL bWalkable, Vector vPosition);
    int LoadWalkMesh(int nType);
    BOOL CheckAABBWalkable(const Vector& vMin, const Vector& vMax,
                           CSWRoomSurfaceMeshHitInfo& hitInfo);
    BOOL CheckAABBAll(Vector vMin, Vector vMax,
                      CSWRoomSurfaceMeshHitInfo& hitInfo);
    BOOL ClippedLineSegmentWalkable(const Vector& vStart, const Vector& vEnd,
                                    Vector& vClippedStart, Vector& vClippedEnd,
                                    float& fStartT, float& fEndT, int& nFace);
    BOOL NoNonWalkPolysOnRoom(const Vector& vStart, const Vector& vEnd,
                              const float& fMinHeight, const float& fMaxHeight, const float& fRadius,
                              CWalkHitInfo* pHitInfo);
    void TransformToWorld();
    int WeldRoom(CSWSRoom& other, float fTolerance);
    void ComputeMeshNormals();
    int SetRoomAdjacency(CSWSRoom& other, int nEdge, int nOtherEdge);
    BOOL ClearLineOfSight(Vector vStart, Vector vEnd, Vector* pvHit,
                          unsigned long* pnFace);
    Vector GetNormalOfPoint(int nFace);

    CSWRoomSurfaceMesh* m_pWalkMesh;
    CSWRoomSurfaceMesh* GetWalkMesh();
    char m_aUnmapped40[0xC];
    BOOL ComputeClippedLineSegment(Vector, Vector, Vector&, Vector&, int&);
};

#endif
