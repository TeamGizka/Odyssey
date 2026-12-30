#ifndef _CROOM_H_
#define _CROOM_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"
#include "croomsurfacemesh.h"
#include "cameraparameters.h"
class CAurRoom;
class CAurScene;
class CAurObject;
class CRoomSurfaceMeshHitInfo;
class CWalkHitInfo;
class CCameraParameters;
class CAurScene;
class CAurCamera;
class CPlayerCreature;

//
//
//
//
//
//
class IRoomSettingsReader
{
public:
    virtual ~IRoomSettingsReader() {}
    virtual CAurScene* RSRGetScene() = 0;
    virtual CAurCamera* RSRGetCamera() = 0;
    virtual CPlayerCreature* RSRGetPlayerCreature() = 0;
    virtual BOOL RSRAllowFadingSettings() = 0;
};

//
#define MAX_INTERSECTING_ROOMS 64

//
//
//
//
//
//
//

class CRoom
{
public:
    CRoom();
    virtual ~CRoom();

    void FakePreDestruct();
    CRoom** GetListOfIntersectingRooms(Vector& vMin, Vector& vMax);
    int IsBaseCamp(CExoString& sRoomName);
    CAurRoom* GetAuroraRoom() { return m_pAuroraRoom; }
    void PlayLoopingAnimations();
    void StopLoopingAnimations();
    int LoadWalkMesh();
    BOOL CheckAABBAll(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo);
    BOOL CheckAABBWalkable(Vector vStart, Vector vEnd, CRoomSurfaceMeshHitInfo& hitInfo,
                           BOOL bWalkable, BOOL bDrivable);
    BOOL NoNonWalkPolysOnRoom(const Vector& vStart, const Vector& vEnd,
                              const float& fMinHeight, const float& fMaxHeight,
                              const float& fRadius, CWalkHitInfo* pHitInfo);
    void TransformToWorld();
    BOOL IsLoaded();
    BOOL IsLoading();
    BOOL ClearLineOfSight(Vector vStart, Vector vEnd, Vector* pvHit);
    float ComputeHeight(Vector vPosition, BOOL bWalkable = FALSE, BOOL bDrivable = FALSE);
    void CalculateBoundingBox();
    void CalculateBoundingData();
    void OnRoomLoadStateChange(CAurRoom* pAuroraRoom);
    void SpawnRoom(const CResRef& cResRef, const Vector& vPosition, CAurScene* pScene);
    void CalculateRoomBorder();
    void ClearAmpSettings();
    BOOL ClippedLineSegmentWalkable(const Vector& vStart, const Vector& vEnd, Vector& vClippedStart, Vector& vClippedEnd, float& fStartT, float& fEndT, int& nFace);
    BOOL ComputeClippedLineSegment(Vector vStart, Vector vEnd, Vector& vClippedStart, Vector& vClippedEnd, int& nFace);
    void ComputeMeshNormals();
    int GetAdjacentRoom(int nEdge);
    BOOL IsUnloaded();
    void LoadAmpFile(const CResRef& cResRef, int nSettings);
    void PlayAnimation(unsigned short nAnimation);
    int SetRoomAdjacency(CRoom& other, int nEdge, int nOtherEdge);
    int WeldRoom(CRoom& other, float fTolerance);
    void SetRoomSettings(IRoomSettingsReader* pReader, const CRoom* pPreviousRoom,
                         BOOL bCamera, BOOL bFade) const;

    CAurObject* GetEnvironmentModel() const { return m_pEnvironmentModel; }
    BOOL GetOcean() const { return m_bOcean; }
    float GetOceanUVDirY() const { return m_fOceanUVDirY; }
    float GetOceanUVSpeed() const { return m_fOceanUVSpeed; }
    float GetOceanFresnel() const { return m_fOceanFresnel; }
    float GetOceanHeight() const { return m_fOceanHeight; }
    float GetOceanClipNear() const { return m_fOceanClipNear; }
    float GetOceanClipFar() const { return m_fOceanClipFar; }
    float GetOceanTiling() const { return m_fOceanTiling; }
    float GetFogNear() const { return m_fFogNear; }
    float GetFogFar() const { return m_fFogFar; }
    float GetFadeTime() const { return m_fFadeTime; }
    float GetWindMaximumDeviation() const { return m_fWindMaximumDeviation; }
    float GetWindVariation() const { return m_fWindVariation; }
    float GetWindUpdate() const { return m_fWindUpdate; }
    void SetPosition(const Vector& vPosition) { m_vPosition = vPosition; }
    void SetResRef(const CResRef& cResRef) { m_cResRef = cResRef; }
    void SetFog(BOOL bFog) { m_bFog = bFog != FALSE; }
    //
    //
    void SetFogColour(float fRed, float fGreen, float fBlue)
    {
        m_vFogColour.m_fX = fRed;
        m_vFogColour.m_fY = fGreen;
        m_vFogColour.m_fZ = fBlue;
    }
    void SetOcean(BOOL bOcean) { m_bOcean = bOcean != FALSE; }
    void SetAmpFile(CResRef cAmpFile) { m_cAmpFile = cAmpFile; }
    void SetCameraParameters(CCameraParameters* pParameters)
    {
        delete m_pCameraParameters;
        m_pCameraParameters = pParameters;
    }
    void SetRain(CResRef cModel) { m_cEnvironmentModel = cModel; }
    void SetWalkMeshRoom(CAurRoom* pRoom)
    {
        m_pWalkMeshRoom = pRoom;
        m_pWalkMesh->SetAurRoom(pRoom);
    }

    Vector m_vPosition;                     // +4
    Quaternion m_qOrientation;              // +16
    CResRef m_cResRef;                      // +32
    CAurRoom* m_pAuroraRoom;                // +48
    CRoomSurfaceMesh* GetWalkMesh() { return m_pWalkMesh; }
    CRoomSurfaceMesh* m_pWalkMesh;          // +52
    int m_anWalkMeshIndices[3];             // +56
    CAurRoom* m_pWalkMeshRoom;              // +68
    Vector m_vBoundingBoxMin;               // +72
    Vector m_vBoundingBoxMax;               // +84
    float m_fFogNear;                       // +96
    float m_fFogFar;                        // +100
    Vector m_vFogColour;                    // +104
    BOOL m_bFog;                            // +116
    Vector m_vWindDirection;                // +120
    float m_fPixelFlareThresholdAlpha;      // +132
    Vector m_vPixelFlareThreshold;          // +136
    BOOL m_bOcean;                          // +148
    float m_fOceanHeight;                   // +152
    float m_fOceanClipNear;                 // +156
    float m_fOceanClipFar;                  // +160
    CResRef m_cOceanCubeMap;                // +164
    CResRef m_cOceanBumpMap;                // +180
    Vector m_vOceanAmbient;                 // +196
    Vector m_vOceanDiffuse;                 // +208
    float m_fOceanTiling;                   // +220
    float m_fOceanFresnel;                  // +224
    float m_afOceanWaveDirX[4];             // +228
    float m_afOceanWaveDirY[4];             // +244
    float m_afOceanWaveFreq[4];             // +260
    float m_afOceanWaveHeight[4];           // +276
    float m_afOceanWaveOffset[4];           // +292
    float m_fOceanUVDirX;                   // +308
    float m_fOceanUVDirY;                   // +312
    float m_fOceanUVSpeed;                  // +316
    Vector m_vOceanMinimum;                 // +320
    Vector m_vOceanMaximum;                 // +332
    float m_fWindMaximumDeviation;          // +344
    float m_fWindVariation;                 // +348
    float m_fWindUpdate;                    // +352
    float m_fWindGustMax;                   // +356
    float m_fFadeTime;                      // +360
    CResRef m_cAmpFile;                     // +364
    CResRef m_cFootstepDust;                // +380
    CResRef m_cFootstepSplash;              // +396
    CCameraParameters* m_pCameraParameters; // +412
    CResRef m_cEnvironmentModel;            // +416
    mutable CAurObject* m_pEnvironmentModel;        // +432
};
void SetClearColor(float fRed, float fGreen, float fBlue, float fAlpha);
#endif
