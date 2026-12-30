#ifndef _AURSCENEMANAGER_H_
#define _AURSCENEMANAGER_H_

#include "aurscene.h"

class CAurRoom;
class CAurTriangleBin;
class Gob;
class ISortedRenderable;
class Part;
class PartCloth;
class PartEmitter;
class PartLight;
class PartTriMesh;
class PartTrigger;
class Scene;
class SceneNode;

#define AUR_MAX_MESH_BUCKETS 5000
#define AUR_NUM_SORTED_RENDER_BUCKETS 5

class RoomSceneManager : public SceneManager
{
public:
    RoomSceneManager();
    virtual ~RoomSceneManager();
    virtual void SetScene(Scene* pScene);
    virtual void ClearAll();
    virtual void AddGob(Gob* pGob);
    virtual void RemoveGob(Gob* pGob);
    virtual void AddStaticPart(Part* pPart);
    virtual void RemoveStaticPart(Part* pPart);
    virtual void SetupLocalNodes(SceneNode* pNode);
    virtual void SetupLocalParts(List<Plane>& lstPlanes);
    virtual void SetupLocalStaticParts(List<Plane>& lstPlanes);
    virtual void SetupLocalDynamicParts(List<Plane>& lstPlanes);
    virtual void GetAllEmitters(List<PartEmitter*>& lstEmitters);
    virtual bool GetNodeCullingEnabled() { return m_bNodeCullingEnabled; }  // PC 0x00614AC0
    virtual void GetAllLights(List<PartLight*>& lstLights);
    virtual void SetNodeCullingEnabled(bool bEnabled) { m_bNodeCullingEnabled = bEnabled; }  // PC 0x00614AD0
    virtual void GetAllCloths(List<PartCloth*>& lstCloths);
    // PC 0x00614AE0
    virtual void GetDynamicEmitters(List<PartEmitter*>& lstEmitters)
    {
        lstEmitters = m_lstDynamicEmitters;
    }
    virtual int StaticGeometryHitCheck(Vector& vStart, Vector& vEnd, SceneNode** ppNode, Vector* pHit, CHitInfo& hitInfo);
    virtual void GetDynamicLights(List<PartLight*>& lstLights) { lstLights = m_lstDynamicLights; }  // PC 0x00614B30
    virtual void GetDynamicCloths(List<PartCloth*>& lstCloths) { lstCloths = m_lstDynamicCloths; }  // PC 0x00614B40

    void ClearBuckets(Scene* pScene);
    bool ClothInLocalRoom(PartCloth* pCloth);
    bool RoomGobInLocalRoom(Gob* pGob);
    bool GobInLocalRoom(Gob* pGob);
    bool PartInLocalRoom(Part* pPart);
    void AddSpecialDynamicPart(Part* pPart);
    void RemoveSpecialDynamicPart(Part* pPart);
    void ProcessLocalTriMesh(PartTriMesh* pTriMesh, List<Plane>& lstPlanes);
    void ProcessLocalEmitter(PartEmitter* pEmitter, List<Plane>& lstPlanes);
    void ProcessGlobalCloth(PartCloth* pCloth, List<Plane>& lstPlanes);
    void ProcessLocalTrigger(PartTrigger* pTrigger, List<Plane>& lstPlanes);
    void ProcessLocalBin(List<CAurTriangleBin*>& lstBins, List<Plane>& lstPlanes, Vector& vPosition, float fRadius);
    void ProcessLocalGob(Gob* pGob, int nList, List<Plane>& lstPlanes, Vector& vPosition);
    void ProcessNonLocalBin(List<CAurTriangleBin*>& lstBins);
    void ProcessLocalLight(PartLight* pLight, List<Plane>& lstPlanes);
    void SetRooms(List<CAurRoom*>& lstRooms);
    static List<CAurRoom*> cm_lstRoomsEmpty;
    Scene* m_pScene;
    SceneNode* m_pLocalNode;
    List<CAurRoom*>* m_plstRooms;
    List<CAurRoom*> m_lstLocalRooms;
    List<CAurRoom*> m_lstVisibleRooms;
    List<PartLight*> m_lstDynamicLights;
    List<PartEmitter*> m_lstDynamicEmitters;
    List<PartCloth*> m_lstDynamicCloths;
    bool m_bNodeCullingEnabled;
    int m_nLocalNodeFrames;
};

SceneManager* CreateSceneManager();
void AurForceLoadedRoomsUpdate();
int HitPartOnSceneNode(SceneNode* pNode, Vector vStart, Vector vEnd, Vector& vHit, CHitInfo& hitInfo);
int SphereOutside(const Vector& vCenter, float fRadius, const List<Plane>& lstPlanes);
int GobInViewVolume(Gob* pGob, List<Plane>& lstPlanes);

extern int nForceVGUpdate;
extern List<PartTriMesh*> g_backgroundbucket;
extern List<PartTriMesh*> g_meshbuckets[AUR_MAX_MESH_BUCKETS];
extern List<CAurTriangleBin*> g_binbucket;
extern List<PartEmitter*> g_emitterbucket;
extern List<PartLight*> g_lightbucket;
extern List<PartCloth*> g_clothbucket;
extern List<PartTrigger*> g_triggerbucket;
extern List<ISortedRenderable*> g_sortedrenderbuckets[AUR_NUM_SORTED_RENDER_BUCKETS];
extern List<Gob*> g_blurbucket;

#endif
