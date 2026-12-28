#ifndef __AURGRASS_H__
#define __AURGRASS_H__

#include "aurlist.h"
#include "aurpointer.h"
#include "../Math3D/math3d.h"
#include "exobase.h"

class CAurTexture;
class CAurObject;
class CAurTriangleListElem;
class MaxFace;
class MdlNodeTriMesh;
class PartTriMesh;
class PartAABB;
class Scene;

#define AUR_GRASS_MAX_WIND_MAGNITUDE 5.0f
#define AUR_GRASS_WIND_MAX_TIMESTEP 0.1f

class CAurGrassInfo
{
public:

    enum { NUM_GRASS_PROBABILITIES = 4 };
    char m_szTextureName[32];
    float m_fDensity;
    float m_fQuadSize;
    Vector m_vAmbient;
    Vector m_vDiffuse;
    float m_afProbability[NUM_GRASS_PROBABILITIES];
    float m_fNearRadiusSquared;
    float m_fFarRadiusSquared;
    float m_fSizeVariation;
    float m_fClumpDensity;
    int m_nClumpSize;
    float m_fClumpRadius;
    bool m_bInUse;
    CAurGrassInfo();
};

extern List<CAurGrassInfo> g_GrassInfo;
void AurGrassClearInfo();
void AurGrassCleanInfo();
bool AurGrassMaterialInUse(int nMaterial);
void AurGrassAddInfo(int nMaterial, const CAurGrassInfo& info);

class CAurTriangleListElem
{
public:
    // PC 0x00611420
    CAurTriangleListElem()
    {
        m_pFace = 0;
        m_nBlades = 0;
    }
    CAurTriangleListElem(const float* pfVertices, const MaxFace* pFace, int nBlades)
    {
        memcpy(m_afVertices, pfVertices, sizeof(m_afVertices));
        m_pFace = pFace;
        m_nBlades = nBlades;
    }
    // PC 0x00611430
    ~CAurTriangleListElem()
    {
        m_pFace = 0;
        m_nBlades = 0;
    }

    float m_afVertices[9];
    const MaxFace* m_pFace;
    int m_nBlades;
};

class CAurTriangleBin
{
public:
    unsigned short m_nVertexSize;

    enum { HAS_VERTEX_DATA = 1, HAS_BOUNDING_BOX = 2, GRASS_POLYS_BUILT = 4,
           MULTI_TEXTURE = 8, FOUR_COMPONENTS = 16 };
    unsigned char m_nFlags;
    char m_bUnmapped03;
    float m_fMinDistanceSquared;
    float m_fRadius;
    int m_nTriangles;
    int m_nGrassInfo;
    Vector m_vBoundingBoxMinimum;
    Vector m_vBoundingBoxMaximum;
    Vector m_vCenter;
    PartAABB* m_pAABB;
    List<CAurTriangleListElem> m_lstTriangles;
    CAurTexture* m_pTexture;
    unsigned long m_nVertexPool;
    unsigned long m_nTexturePool;
    Vector* m_pVertices;

    unsigned char GetFlags() { return m_nFlags; }
    unsigned long GetVertexPool() { return m_nVertexPool; }
    unsigned long GetTexturePool() { return m_nTexturePool; }

    static float m_fNearRadiusSquared;
    static float m_fFarRadiusSquared;

    CAurTriangleBin(PartAABB* pAABB);
    ~CAurTriangleBin();
    void FinishGeometry();
    void DestroyGrassPolys();
    static void SetupGrassRender();
    static void UnSetupGrassRender();
    void SetMinDistanceSquared(float fDistanceSquared);
    void CreateArrays();
    void UpdateGrassForWind(Scene* pScene);
    void AddTriangle(const MaxFace& face, const Vector& vFirst, const Vector& vSecond, const Vector& vThird);
    void BuildGrassPolys();
    void RenderGrassPolys(const Vector& vPosition, Scene* pScene);
};

#endif
