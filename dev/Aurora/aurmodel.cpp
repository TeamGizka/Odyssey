#include "aurora.h"
#include "aurtexman.h"
#include "aurtexcontrol.h"
#include "aurmodel.h"
#include "aurio.h"

#include "aurscene.h"
#include "aurparse.h"
#include "aurconsole.h"
#include "aurbehavior.h"
#include "aurtrigger.h"
#include "aurrenderdx.h"
#include "aurdxpool.h"
#include "partcollision.h"
#include "aurcamera.h"
#include "aurlightmanager.h"
#include "aurshadowmanager.h"
#include "aurdraw.h"

#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>
bool TreeHasTransparency(Part* pPart);
bool PartHasTransparency(Part* pPart, char* sReason, int nReasonSize);


#define AURMODEL_DEBUG 0

int countmaxfaces = 0;
static int aabb_direction_heuristic = 0;
int countboxes = 0;
int countnode = 0;
int countmodelnodes = 0;
int countpart = 0;
int counttrimesh = 0;
int g_nCountOfGobs = 0;
int g_nSpawnedGobs = 0;
char* hitpartname = NULL;
char lastspawnedobject[64];
List<Model*> Models;
List<Gob*> gobs;
extern char* g_sConsoleBuffer;

int aabbhitcheckcpu = 1;
int exportmembers = 1;
float characterfadenear = 16.0f;
float characterfadefar = 24.0f;
Vector defaultdiffuse(0.8f, 0.8f, 0.8f);
Vector defaultambient(0.2f, 0.2f, 0.2f);
Vector defaultspecular;

static MdlNodeAABB* aabb_mesh;
static CHitInfo* aabb_hitinfo;
Vector g_HitCheckBoxExpansion;

const char MaxTree::MAXTREE_BASE_ID = 1;
const char MaxTree::MAXTREE_MODEL_ID = 2;
const char MaxTree::MAXTREE_ANIMATION_ID = 5;
const char Model::SCALABLE_MODEL = 1;
const char Model::NON_SCALABLE_MODEL = 0;

const int MdlNode::MDLNODE_BASE_ID = 0x00001;
const int MdlNode::MDLNODE_LIGHT_ID = 0x00003;
const int MdlNode::MDLNODE_EMITTER_ID = 0x00005;
const int MdlNode::MDLNODE_CAMERA_ID = 0x00009;
const int MdlNode::MDLNODE_REFERENCE_ID = 0x00011;
const int MdlNode::MDLNODE_TRIMESH_ID = 0x00021;
const int MdlNode::MDLNODE_SKIN_ID = 0x00061;
const int MdlNode::MDLNODE_AABB_ID = 0x00221;
const int MdlNode::MDLNODE_TRIGGER_ID = 0x00401;
const int MdlNode::MDLNODE_WEAPONTRAIL_ID = 0x00821;
const int MdlNode::MDLNODE_GOB_ID = 0x01001;
const int MdlNode::MDLNODE_COLLISION_ID = 0x02001;
const int MdlNode::MDLNODE_COLLISIONSPHERE_ID = 0x06001;
const int MdlNode::MDLNODE_COLLISIONCAPSULE_ID = 0x0a001;
const int MdlNode::MDLNODE_COLLISIONLOZENGE_ID = 0x22001;
const int MdlNode::MDLNODE_CLOTH_ID = 0x04021;

const int MdlNode::MDLNODE_DANGLYBONE_ID = 0x20001;
const int MdlNode::MDLNODE_ANIM_ID = 0x40001;
const float MdlNodeCloth::cm_fBBoxOverflow = 0.2f;
const int MdlNodeTriMesh::BASE_CAP = 2;
const int MdlNodeTriMesh::NEIGHBOR_CAP = 4;
const int MdlNodeTriMesh::FADEABLE = 1;
const int MdlNodeTriMesh::DEFAULT_PROPERTIES = 0;
const float HITCHECK_FADED_ALPHA = 0.25f;
extern const int rendercollisionvolumes = 0;
const float LOOSE_BOX_MIN_SIZE_SQUARED = 0.04f;
// INFERRED: the executable keeps an unread 2.0 here. DEBT: the name, and which 2.0 it is.
const float SPAWN_AT_CAMERA_DISTANCE = 2.0f;
extern const int enableselectors = 1;

#pragma inline_recursion(on)
#pragma inline_depth(10)

// Dead code: not in the PC executable
bool CanCreatePushBuffer(MdlNodeTriMesh* pTriMesh)
{
    if (pTriMesh->IsMdlNodeCloth() || pTriMesh->IsMdlNodeAABB() || pTriMesh->IsMdlNodeTrigger())
        return false;
    return pTriMesh->m_nIndexCount >= 500;
}

// Dead code: not in the PC executable
void RecordPushBuffer(MdlNodeTriMesh* pTriMesh)
{
}

// PC 0x0059CE30
MaxFace_PostProcess::MaxFace_PostProcess()
{
    int* pIndices = new int[INDEX_COUNT];
    m_pVertexIndices = pIndices;
    m_pNormalIndices = pIndices + 3;
    m_pTexIndices0 = pIndices + 6;
    m_pTexIndices1 = pIndices + 9;
    m_pTexIndices2 = pIndices + 12;
    m_pTexIndices3 = pIndices + 15;
    memset(m_pVertexIndices, 0, INDEX_COUNT * sizeof(int));
    m_nSmoothingGroup = 0;
    m_nSurfaceType = 0;
}

MaxFace_PostProcess::MaxFace_PostProcess(const MaxFace_PostProcess& other)
{
    int* pIndices = new int[INDEX_COUNT];
    m_pVertexIndices = pIndices;
    m_pNormalIndices = pIndices + 3;
    m_pTexIndices0 = pIndices + 6;
    m_pTexIndices1 = pIndices + 9;
    m_pTexIndices2 = pIndices + 12;
    m_pTexIndices3 = pIndices + 15;
    memcpy(m_pVertexIndices, other.m_pVertexIndices, INDEX_COUNT * sizeof(int));
    m_nSmoothingGroup = other.m_nSmoothingGroup;
    m_nSurfaceType = other.m_nSurfaceType;
}

// PC 0x0059CE80
MaxFace_PostProcess::~MaxFace_PostProcess()
{
    if (m_pVertexIndices)
    {
        delete[] m_pVertexIndices;
    }
    m_pVertexIndices = 0;
    m_pNormalIndices = 0;
    m_pTexIndices0 = 0;
    m_pTexIndices1 = 0;
    m_pTexIndices2 = 0;
    m_pTexIndices3 = 0;
    m_nSmoothingGroup = 0;
    m_nSurfaceType = 0;
}

// PC 0x0059CEB0
MaxFace_PostProcess& MaxFace_PostProcess::operator=(const MaxFace_PostProcess& other)
{
    memcpy(m_pVertexIndices, other.m_pVertexIndices, INDEX_COUNT * sizeof(int));
    m_nSmoothingGroup = other.m_nSmoothingGroup;
    m_nSurfaceType = other.m_nSurfaceType;
    return *this;
}

void MaxFace_PostProcess::SetTexIndices(int nChannel, const Vector& vIndices)
{
    int anIndices[3];
    anIndices[0] = (int)vIndices.m_fX;
    anIndices[1] = (int)vIndices.m_fY;
    anIndices[2] = (int)vIndices.m_fZ;
    SetTexIndices(nChannel, anIndices);
}

// PC 0x0059CEE0
void MaxFace_PostProcess::SetTexIndices(int nChannel, const int* pIndices)
{
    int* pTexIndices;
    switch (nChannel)
    {
    case 1:
        pTexIndices = m_pTexIndices1;
        break;
    case 2:
        pTexIndices = m_pTexIndices2;
        break;
    case 3:
        pTexIndices = m_pTexIndices3;
        break;
    default:
        pTexIndices = m_pTexIndices0;
        break;
    }
    memcpy(pTexIndices, pIndices, 3 * sizeof(int));
}

// PC 0x0059CF20
MaxFace::MaxFace()
{
    countmaxfaces++;
    m_nSurfaceType = 0;
}

// PC 0x0059CF40
MaxFace::~MaxFace()
{
    --countmaxfaces;
}
CAurObject* VoidToCAurObject(void* pObject)
{
    return (CAurObject*)pObject;
}

void CAurObject::DieWithoutParent()
{
    Gob* pGob = (Gob*)this;
    if (pGob->m_pBehavior)
    {
        pGob->m_pBehavior->Message("diewithoutparent 1");
    }
}

// PC 0x0059CF50
void Gob::AnimateExternal(float fTimeStep)
{
    Scene* pScene = m_pScene;
    if (pScene)
    {
        Scene* pOldScene = currentscene;
        currentscene = pScene;
        int nOldFrame = m_nAnimationFrame;
        m_nAnimationFrame = pScene->m_nFrameCount - 1;
        Animate(fTimeStep);
        m_nAnimationFrame = nOldFrame;
        currentscene = pOldScene;
    }
    else
    {
        Animate(fTimeStep);
    }
}

Part* FindPart(Part* pPart, char* sName);
static int FindGobIdx(char* sName);

void PartSetFog(Part* pPart, bool bFog);
int PartSetCanDownSample(Part* pPart, char bCanDownSample);
bool AurIsBlendModePunchThrough(Aurora::AuroraBlendModes nSourceBlend, Aurora::AuroraBlendModes nDestBlend);

enum
{
    ATTACH_NORMAL = 0,
    ATTACH_TRANSLATE = 1,
    ATTACH_ROTATE = 2,
    ATTACH_NO_ORIENTATION = 3
};
void AurSetWeaponStreakEnabled(CAurObject* pObject, bool bEnabled);
Model* FindModel(char* sName);
void ChangePartTexturePrefix(Part* pPart, void* pData);
bool TreeHasGeometry(Part* pPart);
char TreeSetGeometryFlags(Part* pPart);


char* message(char* sCommand)
{
    char sName[64];
    int nLength;

    sName[0] = 0;
    nLength = 0;
    sscanf(sCommand, "%s%n", sName, &nLength);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "no object by that name";
    }

    char* sMessage = skipspace(sCommand + nLength);
    if (pGob->m_pBehavior == NULL)
    {
        return "object doesn't even have a behavior associated with it";
    }
    pGob->m_pBehavior->Message(sMessage);
    return "OK";
}

CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);
Model* LoadModel(FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);
void InsertModel(Model* pModel);
void RemoveModel(Model* pModel);
void UpdateAnimFootprint(MdlNodeAnim* pNode, int nSign);

void PostProcessGob(Gob* pGob);
void PostProcessPartTree(Part* pPart, Gob* pGob, bool bStatic);
Part* CreateInstanceTreeR(MdlNode* pNode);






// PC 0x005B36D0
void MaxTreeDestructor(void* pTree)
{
    ((MaxTree*)pTree)->InternalDestructor();
}

void MaxTreeParseField(void* pTree, char* szField);

// PC 0x0059CFB0
void MaxTreeParseField(void* pTree, char* szField)
{
    ((MaxTree*)pTree)->InternalParseField(szField);
}

// PC 0x005B36F0
MaxTree::MaxTree(char* sName)
{
    safestrcpy(m_sName, sName, 32);
    m_pRootNode = NULL;
    m_nType = MAXTREE_BASE_ID;
    m_pModelResource = NULL;
    m_nNodeCount = 0;
    m_lFreeTokens.SetSize(0);
    m_lFreeNodes.SetSize(0);
    m_pfnDestructor = MaxTreeDestructor;
    m_pfnParseField = MaxTreeParseField;
}

// PC 0x005A2660
MaxTree::~MaxTree()
{
}

void MaxTree::AddToFreeList(MdlNode* pNode)
{
    m_lFreeNodes.Add(pNode);
}

// PC 0x005AB410
void MaxTree::AddToFreeTokenList(unsigned long nPool)
{
    m_lFreeTokens.Add(nPool);
}
// PC 0x005AB450
void MaxTree::ResetFreeLists()
{
    m_lFreeNodes.SetSize(0);
    m_lFreeTokens.SetSize(0);
}

// PC 0x005B4F70
void MaxTree::operator delete(void* pMemory)
{
    MaxTree* pTree = (MaxTree*)pMemory;
    if (pTree == 0)
        return;

    if (pTree->m_nType & BINARY_TYPE_FLAG)
    {
        pTree->FreeTheFreeList();
        pTree->m_pfnDestructor(pTree);
        if (pTree->AsModel()->m_pVertexResource)
            AurResFree(pTree->AsModel()->m_pVertexResource, 0);
        delete[] (unsigned char*)pTree;
    }
    else if (pTree->m_nType)
    {
        pTree->m_pfnDestructor(pTree);
        MdlNode* pNode = pTree->m_pRootNode;
        if (pNode)
        {
            if (pNode->IsMdlNodeLight())
                delete pTree->m_pRootNode->AsMdlNodeLight();
            else if (pNode->IsMdlNodeCamera())
                delete pTree->m_pRootNode->AsMdlNodeCamera();
            else if (pNode->IsMdlNodeEmitter())
                delete pTree->m_pRootNode->AsMdlNodeEmitter();
            else if (pNode->IsMdlNodeReference())
                delete pTree->m_pRootNode->AsMdlNodeReference();
            else if (pNode->IsMdlNodeAABB())
                delete pTree->m_pRootNode->AsMdlNodeAABB();
            else if (pNode->IsMdlNodeSkin())
                delete pTree->m_pRootNode->AsMdlNodeSkin();
            else if (pNode->AsMdlNodeTrigger())
                delete pTree->m_pRootNode->AsMdlNodeTrigger();
            else if (pNode->IsMdlNodeWeaponTrail())
                delete pTree->m_pRootNode->AsMdlNodeWeaponTrail();
            else if (pNode->IsMdlNodeTriMesh())
                delete pTree->m_pRootNode->AsMdlNodeTriMesh();
            else if (pNode->IsMdlNodeGob())
                delete pTree->m_pRootNode->AsMdlNodeGob();
            else if (pNode->IsMdlNodeCollisionSphere())
                delete pTree->m_pRootNode->AsMdlNodeCollisionSphere();
            else if (pNode->IsMdlNodeCollisionCapsule())
                delete pTree->m_pRootNode->AsMdlNodeCollisionCapsule();
            else if (pNode->IsMdlNodeCollisionLozenge())
                delete pTree->m_pRootNode->AsMdlNodeCollisionLozenge();
            else if (pNode->IsMdlNodeAnim())
                delete pTree->m_pRootNode->AsMdlNodeAnim();
            else
                delete pNode;
        }
        if (pTree->AsModel())
            ::delete pTree->AsModel();
        else if (pTree->AsAnimation())
            ::delete pTree->AsAnimation();
    }
}

// PC 0x0059CFD0
void* MaxTree::operator new(size_t nSize)
{
    return ::operator new(nSize);
}

// PC 0x005AB4E0
void MaxTree::FreeTheFreeList()
{
    for (int i = 0; i < m_lFreeNodes.m_nCount; i++)
    {
        m_lFreeNodes[i]->AsMdlNodeLight()->BinaryInternalDestructor();
    }
    m_lFreeNodes.SetSize(0);

    for (int j = 0; j < m_lFreeTokens.m_nCount; j++)
    {
        D3DRender::DeletePool(m_lFreeTokens[j]);
        m_lFreeTokens[j] = D3DRender::INVALID_POOL;
    }
    m_lFreeTokens.SetSize(0);
}

// Dead code: not in the PC executable
void MaxTree::InternalDestructor()
{
    if (m_pRootNode != NULL)
    {
        m_pRootNode->DestructorDispatch();
    }
}

// PC 0x005A2720
Model* MaxTree::AsModel()
{
    return GetType() == MAXTREE_MODEL_ID ? (Model*)this : NULL;
}

// PC 0x005A2730
Animation* MaxTree::AsAnimation()
{
    return GetType() == MAXTREE_ANIMATION_ID ? (Animation*)this : NULL;
}

// PC 0x0059CFE0
int MaxTree::GetType()
{
    return m_nType & TYPE_MASK;
}

void ModelDestructor(void* pModel);

// PC 0x005B6440
void ModelDestructor(void* pModel)
{
    ((Model*)pModel)->InternalDestructor();
}

void ModelParseField(void* pModel, char* szField);

// PC 0x0059CFF0
void ModelParseField(void* pModel, char* szField)
{
    ((Model*)pModel)->InternalParseField(szField);
}

// PC 0x005B6450
Model::Model(char* sName)
    : MaxTree(sName)
{
    m_nType = MAXTREE_MODEL_ID;
    m_pSupermodel = NULL;
    Classification classification = { 0 };
    m_Classification = classification;
    m_bModelOptionEnabled = 1;
    m_fRadius = 7.0f;
    m_nReferenceCount = 0;
    m_fAnimationScale = 1.0f;
    m_vBoundingMin = Vector(-5.0f, -5.0f, -1.0f);
    m_vBoundingMax = Vector(5.0f, 5.0f, 10.0f);
    m_nShadowMode = Gob::GOB_SHADOWS_FULL;
    InsertModel(this);
    m_sSuperModel[0] = 0;
    m_pfnDestructor = ModelDestructor;
    m_pfnParseField = ModelParseField;
    m_nVertexPool = D3DRender::INVALID_POOL;
    m_nVertexPool = D3DRender::RequestPool(Aurora::POOL_VERTEX, 1, AurDirectX::RequestPoolManager::POOL_DYNAMIC, 0, &m_nVertexPool);
    m_pnVertexPools = NULL;
    m_nVertexDataSize = 0;
    m_pVertexResource = NULL;
    m_lNames.m_nCount = 0;
    m_bAnimatedUVs = 0;
}

// PC 0x005AB610
Model::~Model()
{
    if (m_nType)
    {
        m_nType = 0;
        int i = m_lAnimations.m_nCount;
        while (i)
        {
            operator delete(m_lAnimations[--i]);
            m_lAnimations.m_nCount = i;
        }
        m_nVertexPool = D3DRender::INVALID_POOL;
        for (int j = 0; j < m_lNames.m_nCount; ++j)
        {
            delete[] m_lNames[j];
        }
        m_lNames.SetSize(0);
        m_lTransitionSnaps.SetSize(0);
    }
}

extern int animationfootprint;

// PC 0x005B6330
void Model::InternalDestructor()
{
    RemoveModel(this);

    if (m_pSupermodel)
    {
        m_pSupermodel->DelRef((Model*)0);
        m_pSupermodel = NULL;
    }

    int i = m_lAnimations.m_nCount;
    animationfootprint -= m_lAnimations.m_nCount * sizeof(Animation*);
    animationfootprint -= m_lAnimations.m_nCount * sizeof(Animation);
    while (i--)
    {
        animationfootprint -= m_lAnimations[i]->m_lEvents.m_nCount * sizeof(EventKey);
        UpdateAnimFootprint(m_lAnimations[i]->m_pRootNode->AsMdlNodeAnim(), -1);
        m_lAnimations[i]->m_pfnDestructor(m_lAnimations[i]);
    }

    if (m_pnVertexPools)
    {
        delete[] m_pnVertexPools;
        m_pnVertexPools = NULL;
    }

    if (m_pRootNode)
        m_pRootNode->DestructorDispatch();
}

int Model::DelRef(Model* pModel)
{
    int nReferenceCount = --m_nReferenceCount;
    if (m_nReferenceCount == 0)
        operator delete(this);
    return nReferenceCount;
}

// PC 0x005B5250
int Model::DelRef(Gob* pGob)
{
    int nReferenceCount = --m_nReferenceCount;
    if (m_nReferenceCount == 0)
        operator delete(this);
    return nReferenceCount;
}

// PC 0x0059D000
int Model::AddRef(Gob* pGob)
{
    return ++m_nReferenceCount;
}

int Model::AddRef(Model* pModel)
{
    return ++m_nReferenceCount;
}

///////////////////////////////////////////////////////////////////////////////
//  AurMemUse
//  The memory a model takes, by kind, and the sum of the kinds.
///////////////////////////////////////////////////////////////////////////////

struct AurMemUse
{
    AurMemUse();
    AurMemUse& operator+=(const AurMemUse& cOther);
    void SumElements() const;
    int GetVolatileMem();
    int GetNonVolatileMem();
    void Clear();

    mutable int m_nTotal;                   // +0
    int m_nReserved4;                       // +4, not named yet
    int m_nReserved8;                       // +8, not named yet
    int m_nReserved12;                      // +12, not named yet
    int m_nVolatile16;                      // +16, one of the two kinds that count as volatile
    int m_nReserved20;                      // +20, not named yet
    int m_nReserved24;                      // +24, not named yet
    int m_nVolatile28;                      // +28, the other
};

AurMemUse::AurMemUse()
{
    Clear();
}

AurMemUse& AurMemUse::operator+=(const AurMemUse& cOther)
{
    m_nTotal += cOther.m_nTotal;
    m_nReserved4 += cOther.m_nReserved4;
    m_nReserved8 += cOther.m_nReserved8;
    m_nReserved12 += cOther.m_nReserved12;
    m_nVolatile16 += cOther.m_nVolatile16;
    m_nReserved20 += cOther.m_nReserved20;
    m_nReserved24 += cOther.m_nReserved24;
    m_nVolatile28 += cOther.m_nVolatile28;
    return *this;
}

void AurMemUse::SumElements() const
{
    m_nTotal = m_nReserved4 + m_nReserved8 + m_nReserved12 + m_nVolatile16 + m_nReserved20 + m_nReserved24 + m_nVolatile28;
}

int AurMemUse::GetVolatileMem()
{
    return m_nVolatile16 + m_nVolatile28;
}

int AurMemUse::GetNonVolatileMem()
{
    return m_nTotal - m_nVolatile16 - m_nVolatile28;
}

void AurMemUse::Clear()
{
    m_nTotal = 0;
    m_nReserved4 = 0;
    m_nReserved8 = 0;
    m_nReserved12 = 0;
    m_nVolatile16 = 0;
    m_nReserved20 = 0;
    m_nReserved24 = 0;
    m_nVolatile28 = 0;
}

extern bool g_bKeepHistory;
static const int cullwithLOD = 0;
// A part still to be measured by GetLooseBoundingBox, with its place in the world.
struct PartTransform
{
    Quaternion m_qOrientation;
    Vector m_vPosition;
    Part* m_pPart;
};

// PC 0x005A2740
MdlNode::MdlNode(char* sName)
{
    m_pParentNode = NULL;
    m_nNodeType = MDL_NODE_HEADER;
    m_nNodeID = 0;
    countnode++;
    m_vPosition = Vector();
    m_qOrientation = Quaternion();
    m_fScale = 1.0f;
    m_fMaxAnimDistance = 1.0e10f;
    countmodelnodes++;
}

char* purgemodels(char* sArguments)
{
    int nDeleted = 0;

    for (int i = Models.m_nCount; i != 0;)
    {
        i--;
        if (i < Models.m_nCount)
        {
            if (Models[i]->m_nReferenceCount == 0)
            {
                delete Models[i];
                nDeleted++;
            }
        }
    }
    safesprintf(g_sConsoleBuffer, 1024, "deleted %d models", nDeleted);
    return g_sConsoleBuffer;
}

// PC 0x005AB7B0
void MdlNode::AddToFreeList(MdlNode* pNode)
{
    m_pModel->m_lFreeNodes.Add(pNode);
}
// PC 0x005AB7F0
void MdlNode::AddToFreeTokenList(unsigned long nPool)
{
    m_pModel->m_lFreeTokens.Add(nPool);
}

// The folded twin of MdlNode::InternalDestructor above
void MdlNodeAnim::InternalDestructor()
{
    MdlNode::InternalDestructor();
}

// PC 0x005B3800
MdlNode::~MdlNode()
{
    if (m_nNodeType != 0)
        DestructorDispatch();
    m_nNodeType = 0;
    for (int i = m_lChildren.m_nCount; i != 0; )
    {
        MdlNode* pChild = m_lChildren[--i];
        if (pChild->AsMdlNodeLight())
            delete m_lChildren[i]->AsMdlNodeLight();
        else if (pChild->AsMdlNodeCamera())
            delete m_lChildren[i]->AsMdlNodeCamera();
        else if (pChild->AsMdlNodeEmitter())
            delete m_lChildren[i]->AsMdlNodeEmitter();
        else if (pChild->AsMdlNodeReference())
            delete m_lChildren[i]->AsMdlNodeReference();
        else if (pChild->AsMdlNodeAABB())
            delete m_lChildren[i]->AsMdlNodeAABB();
        else if (pChild->AsMdlNodeSkin())
            delete m_lChildren[i]->AsMdlNodeSkin();
        else if (pChild->AsMdlNodeTrigger())
            delete m_lChildren[i]->AsMdlNodeTrigger();
        else if (pChild->AsMdlNodeWeaponTrail())
            delete m_lChildren[i]->AsMdlNodeWeaponTrail();
        else if (pChild->AsMdlNodeTriMesh())
            delete m_lChildren[i]->AsMdlNodeTriMesh();
        else if (pChild->AsMdlNodeGob())
            delete m_lChildren[i]->AsMdlNodeGob();
        else if (pChild->AsMdlNodeCollisionSphere())
            delete m_lChildren[i]->AsMdlNodeCollisionSphere();
        else if (pChild->AsMdlNodeCollisionCapsule())
            delete m_lChildren[i]->AsMdlNodeCollisionCapsule();
        else if (pChild->AsMdlNodeCollisionLozenge())
            delete m_lChildren[i]->AsMdlNodeCollisionLozenge();
        else if (pChild->AsMdlNodeAnim())
            delete m_lChildren[i]->AsMdlNodeAnim();
        else
            delete m_lChildren[i];
    }
    m_lChildren.SetSize(0);
    countmodelnodes--;
}

// PC 0x005AB830
void MdlNode::DestructorDispatch()
{
    switch (m_nNodeType)
    {
    case MDLNODE_LIGHT_ID:
        AsMdlNodeLight()->InternalDestructor();
        break;
    case MDLNODE_EMITTER_ID:
        AsMdlNodeEmitter()->InternalDestructor();
        break;
    case MDLNODE_CAMERA_ID:
        AsMdlNodeCamera()->InternalDestructor();
        break;
    case MDLNODE_REFERENCE_ID:
        AsMdlNodeReference()->InternalDestructor();
        break;
    case MDLNODE_TRIMESH_ID:
        AsMdlNodeTriMesh()->InternalDestructor();
        break;
    case MDLNODE_SKIN_ID:
        AsMdlNodeSkin()->InternalDestructor();
        break;
    case MDLNODE_AABB_ID:
        AsMdlNodeAABB()->InternalDestructor();
        break;
    case MDLNODE_TRIGGER_ID:
        AsMdlNodeTrigger()->InternalDestructor();
        break;
    case MDLNODE_WEAPONTRAIL_ID:
        AsMdlNodeWeaponTrail()->InternalDestructor();
        break;
    case MDLNODE_GOB_ID:
        AsMdlNodeGob()->InternalDestructor();
        break;
    case MDLNODE_COLLISION_ID:
        AsMdlNodeCollision()->InternalDestructor();
        break;
    case MDLNODE_CLOTH_ID:
        AsMdlNodeCloth()->InternalDestructor();
        break;
    case MDLNODE_COLLISIONSPHERE_ID:
        AsMdlNodeCollisionSphere()->InternalDestructor();
        break;
    case MDLNODE_COLLISIONCAPSULE_ID:
        AsMdlNodeCollisionCapsule()->InternalDestructor();
        break;
    case MDLNODE_DANGLYBONE_ID:
        AsMdlNodeDanglyBone()->InternalDestructor();
        break;
    case MDLNODE_COLLISIONLOZENGE_ID:
        AsMdlNodeCollisionLozenge()->InternalDestructor();
        break;
    case MDLNODE_ANIM_ID:
        AsMdlNodeAnim()->InternalDestructor();
        break;
    case MDLNODE_BASE_ID:
        InternalDestructor();
        break;
    }
}

MdlNodeBinarySize MdlNode::GetBinarySizeDispatch()
{
    switch (m_nNodeType)
    {
    case MDLNODE_BASE_ID:
        return InternalGetBinarySize();
    case MDLNODE_LIGHT_ID:
        return AsMdlNodeLight()->InternalGetBinarySize();
    case MDLNODE_EMITTER_ID:
        return AsMdlNodeEmitter()->InternalGetBinarySize();
    case MDLNODE_CAMERA_ID:
        return AsMdlNodeCamera()->InternalGetBinarySize();
    case MDLNODE_REFERENCE_ID:
        return AsMdlNodeReference()->InternalGetBinarySize();
    case MDLNODE_TRIMESH_ID:
        return AsMdlNodeTriMesh()->InternalGetBinarySize();
    case MDLNODE_SKIN_ID:
        return AsMdlNodeSkin()->InternalGetBinarySize();
    case MDLNODE_AABB_ID:
        return AsMdlNodeAABB()->InternalGetBinarySize();
    case MDLNODE_TRIGGER_ID:
        return AsMdlNodeTrigger()->InternalGetBinarySize();
    case MDLNODE_WEAPONTRAIL_ID:
        return AsMdlNodeWeaponTrail()->InternalGetBinarySize();
    case MDLNODE_GOB_ID:
        return AsMdlNodeGob()->InternalGetBinarySize();
    case MDLNODE_COLLISION_ID:
        return AsMdlNodeCollision()->InternalGetBinarySize();
    case MDLNODE_CLOTH_ID:
        return AsMdlNodeCloth()->InternalGetBinarySize();
    case MDLNODE_COLLISIONSPHERE_ID:
        return AsMdlNodeCollisionSphere()->InternalGetBinarySize();
    case MDLNODE_COLLISIONCAPSULE_ID:
        return AsMdlNodeCollisionCapsule()->InternalGetBinarySize();
    case MDLNODE_DANGLYBONE_ID:
        return AsMdlNodeDanglyBone()->InternalGetBinarySize();
    case MDLNODE_COLLISIONLOZENGE_ID:
        return AsMdlNodeCollisionLozenge()->InternalGetBinarySize();
    case MDLNODE_ANIM_ID:
        return AsMdlNodeAnim()->InternalGetBinarySize();
    }
    return MdlNodeBinarySize();
}

MdlNodeBinarySize MdlNode::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNode);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeLight::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeLight);
    cSize.m_nLists = m_lstTextureNames.m_nCount * sizeof(char*);
    for (int i = 0; i < m_lstTextureNames.m_nCount; i++)
    {
        cSize.m_nStrings += strlen(m_lstTextureNames[i]) + 1;
    }
    cSize.m_nLists += m_lstTextures.m_nCount * sizeof(CAurTexture*);
    cSize.m_nLists += m_lstFlareSizes.m_nCount * sizeof(float);
    cSize.m_nLists += m_lstFlarePositions.m_nCount * sizeof(float);
    cSize.m_nLists += m_lstFlareColorShifts.m_nCount * sizeof(Vector);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeEmitter::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeEmitter);
    cSize.m_nLists += m_lstBatchPositions.m_nCount * sizeof(Vector);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeCamera::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeCamera);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeReference::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeReference);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeTriMesh::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeTriMesh);
    cSize += SizeTriMeshParts();
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeSkin::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeSkin);
    cSize.m_nLists += m_nBoneMap * sizeof(short);
    cSize.m_nLists += m_lstQBoneRefInv.m_nCount * sizeof(Quaternion);
    cSize.m_nLists += m_lstTBoneRefInv.m_nCount * sizeof(Vector);
    cSize.m_nLists += m_lstBoneConstantIndices.m_nCount * sizeof(int);
    cSize += SizeTriMeshParts();
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeAABB::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeAABB);
    List<AABB*> lstNodes;
    List<AABB*> lstChildren;
    List<AABB*>* pNodes = &lstNodes;
    List<AABB*>* pChildren = &lstChildren;
    int nNodes = 0;
    pNodes->Add(m_pAABBTree);
    while (pNodes->m_nCount > 0)
    {
        for (int i = 0; i < pNodes->m_nCount; i++)
        {
            if ((*pNodes)[i]->m_pLeftChild)
            {
                pChildren->Add((*pNodes)[i]->m_pLeftChild);
            }
            if ((*pNodes)[i]->m_pRightChild)
            {
                pChildren->Add((*pNodes)[i]->m_pRightChild);
            }
            nNodes++;
        }
        pNodes->m_nCount = 0;
        List<AABB*>* pSwap = pNodes;
        pNodes = pChildren;
        pChildren = pSwap;
    }
    cSize.m_nLists += nNodes * sizeof(AABB);
    cSize.m_nArrays += m_lVertices.m_nCount * sizeof(Vector);
    cSize.m_nArrays += m_lTextureCoordinates.m_nCount * sizeof(RenderVertexT);
    cSize.m_nArrays += m_lPuddleFaces.m_nCount * sizeof(float);
    cSize += SizeTriMeshParts();
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeTrigger::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeTrigger);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeWeaponTrail::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeWeaponTrail);
    cSize.m_nArrays += m_nVertexCount * sizeof(Vector);
    cSize.m_nArrays += m_nVertexCount * 2 * sizeof(float);
    cSize.m_nArrays += m_nVertexCount * sizeof(Vector);
    cSize += SizeTriMeshParts();
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeGob::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeGob);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeCollision::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeCollision);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeCollisionSphere::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeCollisionSphere);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeCollisionCapsule::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeCollisionCapsule);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeCollisionLozenge::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeCollisionLozenge);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeCloth::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeCloth);
    cSize.m_nLists += m_lMovableConstraints.m_nCount * sizeof(ClothConstraint);
    cSize.m_nLists += m_lAttachments.m_nCount * sizeof(tmpHardConstraint);
    cSize.m_nLists += m_lFixedConstraints.m_nCount * sizeof(ClothConstraint);
    cSize.m_nLists += m_lCollisionVolumes.m_nCount * sizeof(tmpCollider);
    cSize.m_nLists += m_lNormalCalcs.m_nCount * sizeof(NormalCalc);
    cSize.m_nLists += m_lPreviousPositions.m_nCount * sizeof(Vector);
    cSize.m_nLists += m_lVertexFaces.m_nCount * sizeof(List<int>);
    for (int i = 0; i < m_lVertexFaces.m_nCount; i++)
    {
        cSize.m_nLists += m_lVertexFaces[i].m_nCount * sizeof(int);
    }
    cSize.m_nArrays += AsMdlNodeTriMesh()->m_nVertexCount * sizeof(Vector);
    cSize.m_nArrays += m_lBoundsVertices.m_nCount * sizeof(int);
    cSize += SizeTriMeshParts();
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeDanglyBone::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeDanglyBone);
    cSize.m_nLists += m_lCollisionVolumes.m_nCount * sizeof(tmpCollider);
    cSize.Sum();
    return cSize;
}

MdlNodeBinarySize MdlNodeAnim::InternalGetBinarySize()
{
    MdlNodeBinarySize cSize;
    cSize.m_nNode = sizeof(MdlNodeAnim);
    cSize.m_nLists += m_lControllers.m_nCount * sizeof(GenericController);
    cSize.m_nLists += m_lControllerKeys.m_nCount * sizeof(unsigned short);
    cSize.m_nLists += m_lControllerData.m_nCount * sizeof(float);
    cSize.Sum();
    return cSize;
}

// PC 0x005A27E0
void MdlNode::ParseFieldDispatch(char* szField)
{
    switch (m_nNodeType)
    {
    case MDLNODE_BASE_ID:
        InternalParseField(szField);
        break;
    case MDLNODE_LIGHT_ID:
        AsMdlNodeLight()->InternalParseField(szField);
        break;
    case MDLNODE_EMITTER_ID:
        AsMdlNodeEmitter()->InternalParseField(szField);
        break;
    case MDLNODE_CAMERA_ID:
        AsMdlNodeCamera()->InternalParseField(szField);
        break;
    case MDLNODE_REFERENCE_ID:
        AsMdlNodeReference()->InternalParseField(szField);
        break;
    case MDLNODE_TRIMESH_ID:
        AsMdlNodeTriMesh()->InternalParseField(szField);
        break;
    case MDLNODE_SKIN_ID:
        AsMdlNodeSkin()->InternalParseField(szField);
        break;
    case MDLNODE_AABB_ID:
        AsMdlNodeAABB()->InternalParseField(szField);
        break;
    case MDLNODE_TRIGGER_ID:
        AsMdlNodeTrigger()->InternalParseField(szField);
        break;
    case MDLNODE_WEAPONTRAIL_ID:
        AsMdlNodeWeaponTrail()->InternalParseField(szField);
        break;
    case MDLNODE_GOB_ID:
        AsMdlNodeGob()->InternalParseField(szField);
        break;
    case MDLNODE_COLLISION_ID:
        AsMdlNodeCollision()->InternalParseField(szField);
        break;
    case MDLNODE_CLOTH_ID:
        AsMdlNodeCloth()->InternalParseField(szField);
        break;
    case MDLNODE_COLLISIONSPHERE_ID:
        AsMdlNodeCollisionSphere()->InternalParseField(szField);
        break;
    case MDLNODE_COLLISIONCAPSULE_ID:
        AsMdlNodeCollisionCapsule()->InternalParseField(szField);
        break;
    case MDLNODE_DANGLYBONE_ID:
        AsMdlNodeDanglyBone()->InternalParseField(szField);
        break;
    case MDLNODE_COLLISIONLOZENGE_ID:
        AsMdlNodeCollisionLozenge()->InternalParseField(szField);
        break;
    case MDLNODE_ANIM_ID:
        AsMdlNodeAnim()->InternalParseField(szField);
        break;
    }
}
// PC 0x005A2A00
void MdlNode::PostProcessDispatch(int nPass, MdlNode* pRoot)
{
    switch (m_nNodeType)
    {
    case MDLNODE_LIGHT_ID:
        AsMdlNodeLight()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_EMITTER_ID:
        AsMdlNodeEmitter()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_CAMERA_ID:
        AsMdlNodeCamera()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_REFERENCE_ID:
        AsMdlNodeReference()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_TRIMESH_ID:
        AsMdlNodeTriMesh()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_SKIN_ID:
        AsMdlNodeSkin()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_AABB_ID:
        AsMdlNodeAABB()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_TRIGGER_ID:
        AsMdlNodeTrigger()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_WEAPONTRAIL_ID:
        AsMdlNodeWeaponTrail()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_GOB_ID:
        AsMdlNodeGob()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_COLLISION_ID:
        AsMdlNodeCollision()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_CLOTH_ID:
        AsMdlNodeCloth()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_COLLISIONSPHERE_ID:
        AsMdlNodeCollisionSphere()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_COLLISIONCAPSULE_ID:
        AsMdlNodeCollisionCapsule()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_DANGLYBONE_ID:
        AsMdlNodeDanglyBone()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_COLLISIONLOZENGE_ID:
        AsMdlNodeCollisionLozenge()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_ANIM_ID:
        AsMdlNodeAnim()->InternalPostProcess(nPass, pRoot);
        break;
    case MDLNODE_BASE_ID:
        InternalPostProcess(nPass, pRoot);
        break;
    }
}

// PC 0x005B5270
Part* MdlNode::CreateInstanceDispatch()
{
    switch (m_nNodeType)
    {
    case MDL_NODE_HEADER:
        return InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_LIGHT:
        return AsMdlNodeLight()->InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_EMITTER:
        return AsMdlNodeEmitter()->InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_CAMERA:
        return AsMdlNodeCamera()->InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_REFERENCE:
        return AsMdlNodeReference()->InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_TRIMESH:
        return AsMdlNodeTriMesh()->InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_TRIMESH | MDL_NODE_SKIN:
        return AsMdlNodeSkin()->InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_TRIMESH | MDL_NODE_AABB:
        return AsMdlNodeAABB()->InternalCreateInstance();
    case MDL_NODE_HEADER | MDL_NODE_TRIGGER:
        return AsMdlNodeTrigger()->InternalCreateInstance();
    case MDLNODE_WEAPONTRAIL_ID:
        return AsMdlNodeWeaponTrail()->InternalCreateInstance();
    case MDLNODE_GOB_ID:
        return AsMdlNodeGob()->InternalCreateInstance();
    case MDLNODE_CLOTH_ID:
        return AsMdlNodeCloth()->InternalCreateInstance();
    case MDLNODE_COLLISION_ID:
        return NULL;
    case MDLNODE_COLLISIONSPHERE_ID:
        return AsMdlNodeCollisionSphere()->InternalCreateInstance();
    case MDLNODE_COLLISIONCAPSULE_ID:
        return AsMdlNodeCollisionCapsule()->InternalCreateInstance();
    case MDLNODE_DANGLYBONE_ID:
        return AsMdlNodeDanglyBone()->InternalCreateInstance();
    case MDLNODE_COLLISIONLOZENGE_ID:
        return AsMdlNodeCollisionLozenge()->InternalCreateInstance();
    case MDLNODE_ANIM_ID:
        return AsMdlNodeAnim()->InternalCreateInstance();
    default:
        return NULL;
    }
}

// PC 0x0059D010
MdlNodeAABB* MdlNode::AsMdlNodeAABB()
{
    if ((m_nNodeType & MDLNODE_AABB_ID) == MDLNODE_AABB_ID)
        return (MdlNodeAABB*)this;
    else
        return NULL;
}

// PC 0x0059D030
MdlNodeGob* MdlNode::AsMdlNodeGob()
{
    if ((m_nNodeType & MDLNODE_GOB_ID) == MDLNODE_GOB_ID)
        return (MdlNodeGob*)this;
    else
        return NULL;
}

// PC 0x0059D050
MdlNodeCollision* MdlNode::AsMdlNodeCollision()
{
    if ((m_nNodeType & MDLNODE_COLLISION_ID) == MDLNODE_COLLISION_ID)
        return (MdlNodeCollision*)this;
    else
        return NULL;
}

// PC 0x0059D070
MdlNodeCollisionSphere* MdlNode::AsMdlNodeCollisionSphere()
{
    if ((m_nNodeType & MDLNODE_COLLISIONSPHERE_ID) == MDLNODE_COLLISIONSPHERE_ID)
        return (MdlNodeCollisionSphere*)this;
    else
        return NULL;
}

// PC 0x0059D090
MdlNodeCollisionCapsule* MdlNode::AsMdlNodeCollisionCapsule()
{
    if ((m_nNodeType & MDLNODE_COLLISIONCAPSULE_ID) == MDLNODE_COLLISIONCAPSULE_ID)
        return (MdlNodeCollisionCapsule*)this;
    else
        return NULL;
}

// PC 0x0059D0B0
MdlNodeCollisionLozenge* MdlNode::AsMdlNodeCollisionLozenge()
{
    if ((m_nNodeType & MDLNODE_COLLISIONLOZENGE_ID) == MDLNODE_COLLISIONLOZENGE_ID)
        return (MdlNodeCollisionLozenge*)this;
    else
        return NULL;
}

// PC 0x0059D0D0
MdlNodeCamera* MdlNode::AsMdlNodeCamera()
{
    if ((m_nNodeType & MDLNODE_CAMERA_ID) == MDLNODE_CAMERA_ID)
        return (MdlNodeCamera*)this;
    else
        return NULL;
}

// PC 0x0059D0E0
MdlNodeCloth* MdlNode::AsMdlNodeCloth()
{
    if ((m_nNodeType & MDLNODE_CLOTH_ID) == MDLNODE_CLOTH_ID)
        return (MdlNodeCloth*)this;
    else
        return NULL;
}

// PC 0x0059D100
MdlNodeWeaponTrail* MdlNode::AsMdlNodeWeaponTrail()
{
    if ((m_nNodeType & MDLNODE_WEAPONTRAIL_ID) == MDLNODE_WEAPONTRAIL_ID)
        return (MdlNodeWeaponTrail*)this;
    else
        return NULL;
}

// PC 0x0059D120
MdlNodeEmitter* MdlNode::AsMdlNodeEmitter()
{
    if ((m_nNodeType & MDLNODE_EMITTER_ID) == MDLNODE_EMITTER_ID)
        return (MdlNodeEmitter*)this;
    else
        return NULL;
}

// PC 0x0059D130
MdlNodeLight* MdlNode::AsMdlNodeLight()
{
    if ((m_nNodeType & MDLNODE_LIGHT_ID) == MDLNODE_LIGHT_ID)
        return (MdlNodeLight*)this;
    else
        return NULL;
}

// PC 0x0059D140
MdlNodeReference* MdlNode::AsMdlNodeReference()
{
    if ((m_nNodeType & MDLNODE_REFERENCE_ID) == MDLNODE_REFERENCE_ID)
        return (MdlNodeReference*)this;
    else
        return NULL;
}

// PC 0x0059D150
MdlNodeSkin* MdlNode::AsMdlNodeSkin()
{
    if ((m_nNodeType & MDLNODE_SKIN_ID) == MDLNODE_SKIN_ID)
        return (MdlNodeSkin*)this;
    else
        return NULL;
}

MdlNodeTrigger* MdlNode::AsMdlNodeTrigger()
{
    if ((m_nNodeType & (MDL_NODE_HEADER | MDL_NODE_TRIGGER)) ==
        (MDL_NODE_HEADER | MDL_NODE_TRIGGER))
        return (MdlNodeTrigger*)this;
    return NULL;
}

// PC 0x0059D160
MdlNodeTriMesh* MdlNode::AsMdlNodeTriMesh()
{
    if ((m_nNodeType & MDLNODE_TRIMESH_ID) == MDLNODE_TRIMESH_ID)
        return (MdlNodeTriMesh*)this;
    else
        return NULL;
}

// PC 0x0059D170
MdlNodeDanglyBone* MdlNode::AsMdlNodeDanglyBone()
{
    if ((m_nNodeType & MDLNODE_DANGLYBONE_ID) == MDLNODE_DANGLYBONE_ID)
        return (MdlNodeDanglyBone*)this;
    else
        return NULL;
}

void MdlNodeDanglyBone::InternalDestructor()
{
}

// PC 0x0059D190
MdlNodeAnim* MdlNode::AsMdlNodeAnim()
{
    if ((m_nNodeType & MDLNODE_ANIM_ID) == MDLNODE_ANIM_ID)
        return (MdlNodeAnim*)this;
    else
        return NULL;
}

// PC 0x0059D1B0
bool MdlNode::IsMdlNodeGob()
{
    return (m_nNodeType & MDLNODE_GOB_ID) == MDLNODE_GOB_ID;
}

// PC 0x0059D1D0
bool MdlNode::IsMdlNodeCollision()
{
    return (m_nNodeType & MDLNODE_COLLISION_ID) == MDLNODE_COLLISION_ID;
}

// PC 0x0059D1F0
bool MdlNode::IsMdlNodeCollisionSphere()
{
    return (m_nNodeType & MDLNODE_COLLISIONSPHERE_ID) == MDLNODE_COLLISIONSPHERE_ID;
}

// PC 0x0059D210
bool MdlNode::IsMdlNodeCollisionCapsule()
{
    return (m_nNodeType & MDLNODE_COLLISIONCAPSULE_ID) == MDLNODE_COLLISIONCAPSULE_ID;
}

// PC 0x0059D230
bool MdlNode::IsMdlNodeCollisionLozenge()
{
    return (m_nNodeType & MDLNODE_COLLISIONLOZENGE_ID) == MDLNODE_COLLISIONLOZENGE_ID;
}

// PC 0x0059D250
bool MdlNode::IsMdlNodeAABB()
{
    return (m_nNodeType & MDLNODE_AABB_ID) == MDLNODE_AABB_ID;
}

// PC 0x0059D270
bool MdlNode::IsMdlNodeCamera()
{
    return (m_nNodeType & MDLNODE_CAMERA_ID) == MDLNODE_CAMERA_ID;
}

// PC 0x0059D280
bool MdlNode::IsMdlNodeCloth()
{
    return (m_nNodeType & MDLNODE_CLOTH_ID) == MDLNODE_CLOTH_ID;
}

// PC 0x0059D2A0
bool MdlNode::IsMdlNodeEmitter()
{
    return (m_nNodeType & MDLNODE_EMITTER_ID) == MDLNODE_EMITTER_ID;
}

// PC 0x0059D2B0
bool MdlNode::IsMdlNodeLight()
{
    return (m_nNodeType & MDLNODE_LIGHT_ID) == MDLNODE_LIGHT_ID;
}

// PC 0x0059D2C0
bool MdlNode::IsMdlNodeReference()
{
    return (m_nNodeType & MDLNODE_REFERENCE_ID) == MDLNODE_REFERENCE_ID;
}

bool MdlNode::IsMdlNodeTrigger()
{
    return (m_nNodeType & MDLNODE_TRIGGER_ID) == MDLNODE_TRIGGER_ID;
}

// PC 0x0059D2D0
bool MdlNode::IsMdlNodeSkin()
{
    return (m_nNodeType & MDLNODE_SKIN_ID) == MDLNODE_SKIN_ID;
}

// PC 0x0059D2E0
bool MdlNode::IsMdlNodeWeaponTrail()
{
    return (m_nNodeType & MDLNODE_WEAPONTRAIL_ID) == MDLNODE_WEAPONTRAIL_ID;
}

// PC 0x0059D300
bool MdlNode::IsMdlNodeTriMesh()
{
    return (m_nNodeType & MDLNODE_TRIMESH_ID) == MDLNODE_TRIMESH_ID;
}

// PC 0x0059D310
bool MdlNode::IsMdlNodeDanglyBone()
{
    return (m_nNodeType & MDLNODE_DANGLYBONE_ID) == MDLNODE_DANGLYBONE_ID;
}

// PC 0x0059D330
bool MdlNode::IsMdlNodeAnim()
{
    return (m_nNodeType & MDLNODE_ANIM_ID) == MDLNODE_ANIM_ID;
}

// PC 0x005A2C40
void MdlNode::InternalDestructor()
{
    int i = m_lChildren.m_nCount;
    while (i != 0)
        m_lChildren[--i]->DestructorDispatch();
    countnode--;
}

// PC 0x005ABA50
MdlNodeTriMesh_PostProcess::~MdlNodeTriMesh_PostProcess()
{
    m_lPositions.SetSize(0);
    m_lNormals.SetSize(0);
    m_lTextureCoordinates0.SetSize(0);
    m_lTextureCoordinates1.SetSize(0);
    m_lTextureCoordinates2.SetSize(0);
    m_lTextureCoordinates3.SetSize(0);
    m_lColors.SetSize(0);
    m_lFaces.SetSize(0);
    m_lVertexAlphas.SetSize(0);

    for (int i = 0; i < m_lstVertices.m_nCount; i++)
    {
        delete m_lstVertices[i];
    }
    m_lstVertices.SetSize(0);
}

// PC 0x005B1F10
MdlNodeTriMesh::~MdlNodeTriMesh()
{
    if (m_nNodeType)
    {
        DestructorDispatch();
    }
    m_nNodeType = 0;
    delete m_pPostProcess;
    if (m_nIndexPool != D3DRender::INVALID_POOL)
    {
        D3DRender::DeletePool(m_nIndexPool);
        m_nIndexPool = D3DRender::INVALID_POOL;
    }
    g_pMaterialLibrary->Delete(m_pNodeMaterial);
}

// PC 0x005A2C70
void MdlNodeTriMesh::InternalDestructor()
{
    if (m_pVertexData)
    {
        delete m_pVertexData;
        m_pVertexData = NULL;
    }
    g_pMaterialLibrary->Delete(m_pNodeMaterial);
    m_pNodeMaterial = NULL;
    MdlNode::InternalDestructor();
}

// PC 0x0059D350
unsigned char MdlNodeTriMesh::HasTangentBases()
{
    return m_TangentBases != -1;
}

// PC 0x005B3AA0
MdlNodeGob::MdlNodeGob(char* sName)
    : MdlNode(sName)
{
    m_bMoveGob = false;
    m_bBillBoardGob = false;
    m_vBillBoardAxis = Vector(0.0f, 0.0f, 0.0f);
    m_fAccuracyMultiplier = 1.0f;
    m_fFrictionMultiplier = 1.0f;
    m_fGravityMultiplier = 1.0f;
    m_nNodeType = MDLNODE_GOB_ID;
}
// PC 0x005B3B00
MdlNodeAnim::MdlNodeAnim(char* sName)
    : MdlNode(sName)
{
    m_nNodeType = MDLNODE_ANIM_ID;
    m_nAnimatedNodeType = MDLNODE_BASE_ID;
    m_nVisemeIndex = 6;
}
MdlNodeCollision::MdlNodeCollision(char* sName)
    : MdlNode(sName)
{
    m_bCollideWithRoomsOnly = false;
    m_bBlockLensFlares = true;
}

// PC 0x005B3B80
MdlNodeCollisionSphere::MdlNodeCollisionSphere(char* sName)
    : MdlNodeCollision(sName)
{
    m_nNodeType = MDLNODE_COLLISIONSPHERE_ID;
}
// PC 0x005B3BB0
MdlNodeCollisionCapsule::MdlNodeCollisionCapsule(char* sName)
    : MdlNodeCollision(sName)
{
    m_nNodeType = MDLNODE_COLLISIONCAPSULE_ID;
}
// PC 0x005B3BF0
MdlNodeCollisionLozenge::MdlNodeCollisionLozenge(char* sName)
    : MdlNodeCollision(sName)
{
    m_nNodeType = MDLNODE_COLLISIONLOZENGE_ID;
}

// PC 0x005B3C30
MdlNodeCamera::MdlNodeCamera(char* sName)
    : MdlNode(sName)
{
    m_nNodeType = MDLNODE_CAMERA_ID;
}

// PC 0x005B5490
MdlNodeSkin::MdlNodeSkin(char* sName)
    : MdlNodeTriMesh(sName)
{
    m_nBoneMap = 0;
    m_pnBoneMap = NULL;
    m_nSkinWeightOffset = -1;
    m_nBoneIndexOffset = -1;
    m_nNodeType = MDLNODE_SKIN_ID;
}

// PC 0x005B1FE0
MdlNodeSkin::~MdlNodeSkin()
{
    if (m_nNodeType)
    {
        DestructorDispatch();
    }
    m_nNodeType = 0;
    if (m_pnBoneMap != 0)
    {
        delete[] m_pnBoneMap;
        m_pnBoneMap = 0;
    }
    m_lstTBoneRefInv.SetSize(0);
    m_lstQBoneRefInv.SetSize(0);
}

// PC 0x005B3C50
MdlNodeEmitter::MdlNodeEmitter(char* sName)
    : MdlNode(sName)
{
    m_nNodeType = MDLNODE_EMITTER_ID;
    m_nLoop = 0;
    memset(m_sChunkName, 0, sizeof(m_sChunkName));
    m_nSpawnType = 0;
    m_fDeadSpace = 0.0f;
    m_nTwoSidedTex = 0;
    m_fBlastRadius = 0.0f;
    m_fBlastLength = 0.0f;
    m_bFrameBlending = false;
    m_nNumBranches = 0;
    EmitterFlags flags = { 0 };
    m_EmitterFlags = flags;
    m_nRenderOrder = 0;
    m_nControlPointSmoothing = 0;
    m_nXGrid = 0;
    m_nYGrid = 0;
    m_sUpdate[0] = 0;
    m_sRender[0] = 0;
    m_sBlend[0] = 0;
    m_sTexture[0] = 0;
    m_sChunkName[0] = 0;
    m_fInitialRandomRotation = 0.0f;
    m_nDetonateCode = -1;
    m_fAlphaStart = 0.0f;
    m_fAlphaMid = 0.0f;
    m_fAlphaEnd = 0.0f;
    m_fXSizeStart = 0.0f;
    m_fXSizeMid = 0.0f;
    m_fXSizeEnd = 0.0f;
    m_fYSizeStart = 0.0f;
    m_fYSizeMid = 0.0f;
    m_fYSizeEnd = 0.0f;
    m_fPercentStart = 255.0f;
    m_fPercentMid = 255.0f;
    m_fPercentEnd = 255.0f;
    m_fFrameStart = 0.0f;
    m_fFrameEnd = 0.0f;
    m_fBirthRate = 0.0f;
    m_fBounceCoefficient = 0.0f;
    m_fCombineTime = 0.0f;
    m_fDrag = 0.0f;
    m_fFramesPerSecond = 0.0f;
    m_fMass = 0.0f;
    m_fGravity = 0.0f;
    m_fLifeTime = 0.0f;
    m_fPointToPointBezier2 = 0.0f;
    m_fPointToPointBezier3 = 0.0f;
    m_fParticleRotation = 0.0f;
    m_fVelocityRandom = 0.0f;
    m_fSpread = 0.0f;
    m_fThreshold = 0.0f;
    m_fVelocity = 0.0f;
    m_fXSize = 0.0f;
    m_fYSize = 0.0f;
    m_fBlurLength = 1.0f;
    m_fLightningDelay = 0.0f;
    m_fLightningRadius = 0.0f;
    m_fLightningScale = 0.0f;
    m_fLightningSubDivisions = 0.0f;
    m_fLightningZigZag = 0.0f;
    m_fBirthRateRandom = 0.0f;
    m_fTargetSize = 0.0f;
    m_fNumControlPoints = 1.0f;
    m_fControlPointRadius = 0.0f;
    m_fControlPointDelay = 0.0f;
    m_fTangentSpread = 0.0f;
    m_fTangentLength = 0.0f;
    m_bDetonate = false;
}
// PC 0x005B3E70
MdlNodeLight::MdlNodeLight(char* sName)
    : MdlNode(sName)
{
    m_bAmbientOnly = FALSE;
    m_fFlareRadius = 0.0f;
    m_bSceneAmbientOnly = FALSE;
    m_fRadius = 0.0f;
    m_fVerticalDisplacement = 0.0f;
    m_fMultiplier = 1.0f;
    m_fShadowFadeEnd = 1.0f;
    m_bShadow = TRUE;
    m_bFlareHitCheck = TRUE;
    m_bFadingLight = TRUE;
    m_nNodeType = MDLNODE_LIGHT_ID;
    m_nAffectType = 2;
    m_nPriority = DEFAULT_LIGHT_PRIORITY;
    m_fShadowRadius = -1.0f;
    m_fShadowFadeStart = 0.3f;
    m_fShadowAlpha = 0.65f;
}

// PC 0x005ABCC0
MdlNodeLight::~MdlNodeLight()
{
    if (m_nNodeType)
    {
        DestructorDispatch();
    }
    m_nNodeType = 0;
    for (int i = 0; i < m_lstTextureNames.m_nCount; i++)
    {
        delete[] m_lstTextureNames[i];
    }
    m_lstTextureNames.m_nCount = 0;
}

// PC 0x005A2CE0
void MdlNodeLight::InternalDestructor()
{
    for (int i = 0; i < m_lstTextures.m_nCount; i++)
    {
        AurTextureRelease(m_lstTextures[i]);
        m_lstTextures[i] = NULL;
    }
    MdlNode::InternalDestructor();
}

// PC 0x005B3FC0
MdlNodeReference::MdlNodeReference(char* sName)
    : MdlNode(sName)
{
    m_nNodeType = MDLNODE_REFERENCE_ID;
    safestrcpy(m_sStartAnimation, "default", 32);
    m_fRandomSpeed = 0.0f;
    m_fRandomStartTime = 0.0f;
    m_fScale = 1.0f;
    m_sLightmapPrefix[0] = 0;
    safestrcpy(m_sRefModel, "", 32);
}

// PC 0x0059D360
void MdlNodeWeaponTrail::EnableAdditiveBlend(bool bEnable)
{
    if (bEnable)
        m_nTrailFlags |= WEAPONTRAIL_ADDITIVE_BLEND;
    else
        m_nTrailFlags &= ~WEAPONTRAIL_ADDITIVE_BLEND;
}
// PC 0x0059D380
void MdlNodeWeaponTrail::EnableSplines(bool bEnable)
{
    if (bEnable)
        m_nTrailFlags |= WEAPONTRAIL_SPLINES;
    else
        m_nTrailFlags &= ~WEAPONTRAIL_SPLINES;
}
// PC 0x0059D3A0
bool MdlNodeWeaponTrail::IsAdditiveBlend()
{
    return m_nTrailFlags & WEAPONTRAIL_ADDITIVE_BLEND;
}
// PC 0x0059D3B0
bool MdlNodeWeaponTrail::IsSplines()
{
    return (m_nTrailFlags & WEAPONTRAIL_SPLINES) != 0;
}

// PC 0x005B5550
MdlNodeWeaponTrail::MdlNodeWeaponTrail(char* sName)
    : MdlNodeTriMesh(sName)
{
    m_nNodeType = MDLNODE_WEAPONTRAIL_ID;
    m_nTrailFlags = WEAPONTRAIL_SPLINES;
    m_fTaper = 0.4f;
    m_fSegmentInterval = 0.007f;
    m_fSegmentLife = 0.2f;
    m_fMinDeltaT = 0.01f;
}

// PC 0x005B20E0
MdlNodeWeaponTrail::~MdlNodeWeaponTrail()
{
    if (m_nNodeType)
    {
        DestructorDispatch();
    }
    m_nNodeType = 0;
}

// PC 0x005B4050
Part* MdlNodeWeaponTrail::InternalCreateInstance()
{
    Part* pPart = new PartWeaponTrail(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005B2140
PartWeaponTrail::PartWeaponTrail(MdlNode* pNode)
    : PartTriMesh(pNode)
{
    m_nSegments = 0;
    m_nFirstSegment = 0;
    m_nNextSegment = 0;
}
// PC 0x005B21E0
PartWeaponTrail::~PartWeaponTrail()
{
    m_nSegments = 0;
    m_nFirstSegment = 0;
    m_nNextSegment = 0;
}

// The folded twin of MdlNodeTriMesh::InternalDestructor above
void MdlNodeAABB::InternalDestructor()
{
    if (m_pVertexData)
    {
        delete m_pVertexData;
        m_pVertexData = NULL;
    }
    g_pMaterialLibrary->Delete(m_pNodeMaterial);
    m_pNodeMaterial = NULL;
    MdlNode::InternalDestructor();
}

// PC 0x005B55A0
MdlNodeCloth::MdlNodeCloth(char* sName)
    : MdlNodeTriMesh(sName)
{
    m_nReserved1A4 = 0;
    m_bReserved1A0 = 0;
    m_nNodeType = MDLNODE_CLOTH_ID;
    m_fWindMultiplier = 1.0f;
}

// PC 0x005B2210
MdlNodeCloth::~MdlNodeCloth()
{
    if (m_nNodeType)
    {
        DestructorDispatch();
    }
    m_nNodeType = 0;
    delete[] m_pVertexPositions;
}

// PC 0x005B2350
PartCloth::PartCloth(MdlNode* pNode)
    : PartTriMesh(pNode)
{
    MdlNodeCloth* pCloth = (MdlNodeCloth*)pNode;
    m_pPositions = new Vector[pCloth->m_nVertexCount];
    m_pNormals = new Vector[pCloth->m_nVertexCount];
    m_pOldPositions = new Vector[pCloth->m_nVertexCount];
    for (int i = 0; i < pCloth->m_nVertexCount; i++)
    {
        m_pPositions[i] = pCloth->m_pVertexPositions[i];
        m_pNormals[i] = Vector(0.0f, 0.0f, 1.0f);
        m_pOldPositions[i] = pCloth->m_pVertexPositions[i];
    }
    pCloth->GetVertexBuffer(&m_nVertexPool, &m_nVertexOffset);
    m_nReservedC0 = 0;
    m_bWorldSpace = 1;
}
// PC 0x005B2570
PartCloth::~PartCloth()
{
    delete[] m_pPositions;
    delete[] m_pNormals;
    delete[] m_pOldPositions;
    ((MdlNodeCloth*)m_pMdlNode)->ReleaseVertexBuffer(m_nVertexPool);
}

// PC 0x0059D3C0
void PartCloth::Move(Vector& vPosition, Quaternion& qOrientation)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    Vector vVertex;
    for (int i = 0; i < pNode->m_nVertexCount; i++)
    {
        vVertex.m_fX = pNode->m_pVertexPositions[i].m_fX;
        vVertex.m_fY = pNode->m_pVertexPositions[i].m_fY;
        vVertex.m_fZ = pNode->m_pVertexPositions[i].m_fZ;
        vVertex = qOrientation * vVertex + vPosition;
        m_pPositions[i] = vVertex;
        m_pNormals[i] = Vector(0.0f, 0.0f, 1.0f);
        m_pOldPositions[i] = vVertex;
    }
}
// PC 0x0059D5D0
void PartCloth::Translate(Vector& vOffset)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    for (int i = 0; i < pNode->m_nVertexCount; i++)
    {
        m_pPositions[i] += vOffset;
        m_pOldPositions[i] += vOffset;
    }
}
// PC 0x0059D650
void PartCloth::MoveToPartSpace(Vector& vPosition, Quaternion& qOrientation)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    for (int i = 0; i < pNode->m_nVertexCount; i++)
    {
        m_pPositions[i] = -qOrientation * (m_pPositions[i] - vPosition);
        m_pNormals[i] = -qOrientation * m_pNormals[i];
        m_pOldPositions[i] = -qOrientation * (m_pOldPositions[i] - vPosition);
    }
}
// PC 0x0059DA60
void PartCloth::MoveToWorldSpace(Vector& vPosition, Quaternion& qOrientation)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    for (int i = 0; i < pNode->m_nVertexCount; i++)
    {
        m_pPositions[i] = qOrientation * m_pPositions[i] + vPosition;
        m_pNormals[i] = qOrientation * m_pNormals[i];
        m_pOldPositions[i] = qOrientation * m_pOldPositions[i] + vPosition;
    }
}

void Bone::SetData(Part* pPart, int nIndex)
{
    m_pPart = pPart;
    m_nIndex = nIndex;
}

// PC 0x005B2650
PartSkin::~PartSkin()
{
}

// PC 0x005ABDB0
MdlNodeTriMesh_PostProcess::MdlNodeTriMesh_PostProcess()
{
    m_nTexIndexFlags = 0;
}

// PC 0x0059DE20
void MdlNodeTriMesh_PostProcess::SetHasTexIndices(int nChannel)
{
    m_nTexIndexFlags |= 1 << nChannel;
}

// PC 0x005ABF00
void MdlNodeTriMesh_PostProcess::ConsolidateAsciiFaces()
{
    int nFaces = m_lFaces.m_nCount;
    if (m_lTextureCoordinates0.m_nCount)
    {
        SetHasTexIndices(0);
    }
    if (m_lTexIndices1.m_nCount)
    {
        for (int i = 0; i < nFaces; i++)
        {
            Vector& vIndices = m_lTexIndices1[i];
            MaxFace_PostProcess& face = m_lFaces[i];
            int anIndices[3] = { (int)vIndices.m_fX, (int)vIndices.m_fY, (int)vIndices.m_fZ };
            face.SetTexIndices(1, anIndices);
        }
        SetHasTexIndices(1);
    }
    if (m_lTexIndices2.m_nCount)
    {
        for (int i = 0; i < nFaces; i++)
        {
            Vector& vIndices = m_lTexIndices2[i];
            MaxFace_PostProcess& face = m_lFaces[i];
            int anIndices[3] = { (int)vIndices.m_fX, (int)vIndices.m_fY, (int)vIndices.m_fZ };
            face.SetTexIndices(2, anIndices);
        }
        SetHasTexIndices(2);
    }
    if (m_lTexIndices3.m_nCount)
    {
        for (int i = 0; i < nFaces; i++)
        {
            Vector& vIndices = m_lTexIndices3[i];
            MaxFace_PostProcess& face = m_lFaces[i];
            int anIndices[3] = { (int)vIndices.m_fX, (int)vIndices.m_fY, (int)vIndices.m_fZ };
            face.SetTexIndices(3, anIndices);
        }
        SetHasTexIndices(3);
    }
    m_lTexIndices1.SetSize(0);
    m_lTexIndices2.SetSize(0);
    m_lTexIndices3.SetSize(0);
}

// PC 0x0059DE40
bool MdlNodeTriMesh_PostProcess::HasTexIndices(int nChannel) const
{
    return (m_nTexIndexFlags & (1 << nChannel)) != 0;
}

// PC 0x005B4100
MdlNodeTriMesh::MdlNodeTriMesh(char* sName)
    : MdlNode(sName), m_lFaces(0)
{
    m_nVertexStride = -1;
    m_nPositionOffset = -1;
    m_nNormalOffset = -1;
    m_nColorOffset = -1;
    m_nTexCoord0Offset = NO_VERTEX_ARRAY_OFFSET;
    m_nTexCoord1Offset = -1;
    m_nTexCoord2Offset = -1;
    m_nTexCoord3Offset = -1;
    m_TangentBases = -1;
    m_nReservedDC = -1;
    m_nReservedE0 = -1;
    m_nReservedE4 = -1;
    m_nAlphaOffset = -1;
    m_nIndexPool = D3DRender::INVALID_POOL;
    m_nMaterialID = AUR_MATERIAL_ID_NONE;
    m_nVertexFormat = 0;
    m_nTransparencyHint = 0;
    m_nShadow = 0;
    m_sTexture1[0] = 0;
    m_nVertexCount = 0;
    m_nTextureCount = 0;
    m_fSphereRadius = 0.0f;
    m_nIndexCount = 0;
    m_nIndexOffset = 0;
    m_pPostProcess = NULL;
    m_nVertexOffset = 0;
    m_pNodeMaterial = NULL;
    m_fTextureWCoord = 0.0f;
    m_nMaterialGroupID = 0;
    m_pVertexData = NULL;
    m_nPushBufferOffset = 0;
    m_nPushBufferSize = 0;
    m_nNodeType = MDLNODE_TRIMESH_ID;
    m_nPrimitiveType = 3;
    m_fAlpha = 1.0f;
    m_nFlags = 0;
    SetIsMarkedRenderable(true);
}

// PC 0x0059DE60
char MdlNodeTriMesh::HasUVAnimInfo()
{
    return (m_nFlags & MDLNODE_TRIMESH_HAS_UV_ANIM_INFO) ? true : false;
}
// PC 0x0059DE70
bool MdlNodeTriMesh::IsLightMapped()
{
    return (m_nFlags & MDLNODE_TRIMESH_LIGHTMAPPED) ? true : false;
}
// PC 0x0059DE80
bool MdlNodeTriMesh::IsBackgroundGeometry()
{
    return (m_nFlags & MDLNODE_TRIMESH_BACKGROUND_GEOMETRY) ? true : false;
}
// PC 0x0059DE90
bool MdlNodeTriMesh::IsBeaming()
{
    return (m_nFlags & MDLNODE_TRIMESH_BEAMING) ? true : false;
}
// PC 0x0059DEA0
bool MdlNodeTriMesh::IsMarkedRenderable()
{
    return (m_nFlags & MDLNODE_TRIMESH_MARKED_RENDERABLE) ? true : false;
}
// PC 0x0059DEB0
void MdlNodeTriMesh::SetHasUVAnimInfo(bool bSet)
{
    if (bSet)
        m_nFlags |= MDLNODE_TRIMESH_HAS_UV_ANIM_INFO;
    else
        m_nFlags &= ~MDLNODE_TRIMESH_HAS_UV_ANIM_INFO;
}

// The folded twin of MdlNodeTriMesh::InternalDestructor above
void MdlNodeWeaponTrail::InternalDestructor()
{
    if (m_pVertexData)
    {
        delete m_pVertexData;
        m_pVertexData = NULL;
    }
    g_pMaterialLibrary->Delete(m_pNodeMaterial);
    m_pNodeMaterial = NULL;
    MdlNode::InternalDestructor();
}

// PC 0x0059DED0
void MdlNodeTriMesh::SetIsLightMapped(bool bSet)
{
    if (bSet)
        m_nFlags |= MDLNODE_TRIMESH_LIGHTMAPPED;
    else
        m_nFlags &= ~MDLNODE_TRIMESH_LIGHTMAPPED;
}
// PC 0x0059DEF0
void MdlNodeTriMesh::SetIsBackgroundGeometry(bool bSet)
{
    if (bSet)
        m_nFlags |= MDLNODE_TRIMESH_BACKGROUND_GEOMETRY;
    else
        m_nFlags &= ~MDLNODE_TRIMESH_BACKGROUND_GEOMETRY;
}

// PC 0x0059DF10
void MdlNodeTriMesh::SetIsBeaming(bool bSet)
{
    if (bSet)
        m_nFlags |= MDLNODE_TRIMESH_BEAMING;
    else
        m_nFlags &= ~MDLNODE_TRIMESH_BEAMING;
}

// PC 0x0059DF30
void MdlNodeTriMesh::SetIsMarkedRenderable(bool bSet)
{
    if (bSet)
        m_nFlags |= MDLNODE_TRIMESH_MARKED_RENDERABLE;
    else
        m_nFlags &= ~MDLNODE_TRIMESH_MARKED_RENDERABLE;
}

// PC 0x005B4260
MdlNodeAABB::MdlNodeAABB(char* sName)
    : MdlNodeTriMesh(sName)
{
    SetIsMarkedRenderable(false);
    m_pAABBTree = NULL;
    m_nShadow = 0;
    m_nNodeType = MDLNODE_AABB_ID;
}

// PC 0x005B2660
MdlNodeAABB::~MdlNodeAABB()
{
    if (m_nNodeType)
    {
        DestructorDispatch();
    }
    m_nNodeType = 0;
    delete m_pAABBTree;
}

// PC 0x005B2730
Part* MdlNodeLight::InternalCreateInstance()
{
    Part* pPart = new PartLight(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005B27A0
Part* MdlNodeCamera::InternalCreateInstance()
{
    Part* pPart = new PartCamera(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005B27E0
Part* MdlNodeGob::InternalCreateInstance()
{
    Part* pPart = new PartGob(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005B2820
Part* MdlNodeReference::InternalCreateInstance()
{
    Part* pPart = new PartReference(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005B2860
PartTriMesh* MdlNodeTriMesh::InternalCreateInstance()
{
    PartTriMesh* pPart = new PartTriMesh(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005B28D0
Part* MdlNodeAABB::InternalCreateInstance()
{
    Part* pPart = new PartAABB(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005A2D40
void MdlNodeCloth::GetVertexBuffer(unsigned long* pnBuffer, int* pnOffset)
{
    if (m_bReserved1A0)
    {
        unsigned long nBuffer;
        int nSize = m_nVertexCount * m_pVertexData->m_anStride[0];
        nBuffer = D3DRender::RequestPool(Aurora::POOL_VERTEX, nSize, AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, 0, &nBuffer);
        int nSourceOffset = m_pVertexData->m_anOffset[0];
        int nSourceSize = m_nVertexCount * m_pVertexData->m_anStride[0];
        unsigned long nSourcePool = m_pModel->AsModel()->m_pnVertexPools[1];
        void* pSource = D3DRender::LockPool(nSourcePool, nSourceOffset, nSourceSize, D3DLOCK_READONLY);
        void* pDest = D3DRender::LockPool(nBuffer, 0, 0, 0);
        memcpy(pDest, pSource, m_nVertexCount * m_pVertexData->m_anStride[0]);
        D3DRender::UnlockPool(m_pModel->AsModel()->m_pnVertexPools[1]);
        D3DRender::UnlockPool(nBuffer);
        *pnBuffer = nBuffer;
        *pnOffset = 0;
    }
    else
    {
        m_bReserved1A0 = 1;
        *pnBuffer = m_pModel->AsModel()->m_pnVertexPools[1];
        *pnOffset = m_pVertexData->m_anOffset[0];
    }
}

void MdlNodeCloth::ReleaseVertexBuffer(unsigned long nBuffer)
{
    if (nBuffer == m_pModel->AsModel()->m_pnVertexPools[1])
    {
        m_bReserved1A0 = 0;
    }
    else
    {
        D3DRender::DeletePool(nBuffer);
    }
}

// PC 0x005B2940
Part* MdlNodeCloth::InternalCreateInstance()
{
    Part* pPart = new PartCloth(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x005AC160
int MdlNodeAABB::GetTrianglesInCapsule(AABB* pNode, const Vector& vStart, const Vector& vEnd, const Vector& vDirection,
                                       float fRadius, List<int>& lstTriangles)
{
    if (pNode == NULL)
    {
        return 1;
    }
    if (!CapsuleBoxIntersect(vStart, vEnd, vDirection, fRadius, pNode->m_vMinimum, pNode->m_vMaximum))
    {
        return 0;
    }
    if (pNode->m_nFaceIndex != AABB::INTERNAL_NODE)
    {
        int nFace = pNode->m_nFaceIndex;
        lstTriangles.Add(nFace);
    }
    if (aabb_direction_heuristic & pNode->m_nSplitMask)
    {
        return GetTrianglesInCapsule(pNode->m_pLeftChild, vStart, vEnd, vDirection, fRadius, lstTriangles) +
               GetTrianglesInCapsule(pNode->m_pRightChild, vStart, vEnd, vDirection, fRadius, lstTriangles);
    }
    else
    {
        return GetTrianglesInCapsule(pNode->m_pRightChild, vStart, vEnd, vDirection, fRadius, lstTriangles) +
               GetTrianglesInCapsule(pNode->m_pLeftChild, vStart, vEnd, vDirection, fRadius, lstTriangles);
    }
}
// PC 0x005AC530
MdlNodeAnim::~MdlNodeAnim()
{
    if (m_nNodeType)
    {
        DestructorDispatch();
    }
    m_nNodeType = 0;
}

// PC 0x005AC5C0
Part* MdlNode::InternalCreateInstance()
{
    Part* pPart = new Part(this);
    pPart->ResetDefaultValues();
    return pPart;
}

// PC 0x0059DF50
void Part::ResetDefaultValues()
{
    m_vPosition = m_pMdlNode->m_vPosition;
    m_qOrientation = m_pMdlNode->m_qOrientation;
    m_fScale = m_pMdlNode->m_fScale;
}
// PC 0x0059DF90
void PartLight::OnGobCreated()
{
    m_pAurObject->m_bHasLights = TRUE;
}
// PC 0x0059DFA0
void PartLight::ResetDefaultValues()
{
    MdlNodeLight* pNode = (MdlNodeLight*)m_pMdlNode;
    m_bShadow = pNode->m_bShadow;
    m_nAffectType = pNode->m_nAffectType;
    m_bAmbientOnly = pNode->m_bAmbientOnly;
    m_bSceneAmbientOnly = pNode->m_bSceneAmbientOnly;
    m_vColor = pNode->m_vColor;
    m_vShadowColor = pNode->m_vShadowColor;
    m_vRimLightColor = pNode->m_vRimLightColor;
    m_fRadius = pNode->m_fRadius;
    m_fShadowRadius = pNode->m_fShadowRadius;
    m_fVerticalDisplacement = pNode->m_fVerticalDisplacement;
    m_fMultiplier = pNode->m_fMultiplier;
    m_fShadowFadeStart = pNode->m_fShadowFadeStart;
    m_fShadowFadeEnd = pNode->m_fShadowFadeEnd;
    m_fShadowAlpha = pNode->m_fShadowAlpha;
    Part::ResetDefaultValues();
}

// PC 0x0059E0A0
void PartGob::ResetDefaultValues()
{
    MdlNodeGob* pNode = (MdlNodeGob*)m_pMdlNode;
    m_fAccuracyMultiplier = pNode->m_fAccuracyMultiplier;
    m_fFrictionMultiplier = pNode->m_fFrictionMultiplier;
    m_fGravityMultiplier = pNode->m_fGravityMultiplier;
    Part::ResetDefaultValues();
}

// The folded twin of MdlNodeTriMesh::InternalDestructor above
void MdlNodeSkin::InternalDestructor()
{
    if (m_pVertexData)
    {
        delete m_pVertexData;
        m_pVertexData = NULL;
    }
    g_pMaterialLibrary->Delete(m_pNodeMaterial);
    m_pNodeMaterial = NULL;
    MdlNode::InternalDestructor();
}

// PC 0x0059E100
void PartTriMesh::ResetDefaultValues()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    m_fAlpha = pNode->m_fAlpha;
    m_vReserved5C = pNode->m_vSelfIllumColor;
    m_fTextureWCoord = pNode->m_fTextureWCoord;
    Part::ResetDefaultValues();
}

// PC 0x005A2E70
Part* FindPart(Part* pPart, char* sName)
{
    if (pPart == NULL)
        return NULL;
    if (sName == NULL)
        return NULL;
    if (stricmp(pPart->Name(), sName) == 0)
    {
        return pPart;
    }
    else
    {
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            Part* pFound = FindPart(pPart->m_lstChildren[i], sName);
            if (pFound)
                return pFound;
        }
    }
    return NULL;
}
// PC 0x005A3180
void Part::PostProcess(Part* pPart)
{
    for (int i = 0; i < m_lstChildren.m_nCount; i++)
    {
        m_lstChildren[i]->PostProcess(pPart);
    }
}
// PC 0x005A31B0
void PartCloth::PostProcess(Part* pPart)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    Part::GetWorld(vPosition, qOrientation);
    Move(vPosition, qOrientation);
}

// PC 0x005B56C0
Part* CreateInstanceTreeR(MdlNode* pNode)
{
    if (!pNode)
        return NULL;

    Part* pPart = pNode->CreateInstanceDispatch();
    pPart->m_lstChildren.SetSize(pNode->m_lChildren.m_nCount);
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        pPart->m_lstChildren[i] = CreateInstanceTreeR(pNode->m_lChildren[i]);
        pPart->m_lstChildren[i]->m_pParent = pPart;
    }
    return pPart;
}

// PC 0x005B5820
Part* CreateInstanceTree(MdlNode* pNode)
{
    Part* pPart = CreateInstanceTreeR(pNode);
    pPart->PostProcess(pPart);
    return pPart;
}

// PC 0x005A3220
Part::Part(MdlNode* pNode)
{
    m_pMdlNode = pNode;
    m_fScale = 1.0f;
    m_bIncludeChildBounds = 0;
    m_pParent = NULL;
    m_pAurObject = NULL;
    m_nInstanceState = 0;
    m_pShadowPart = NULL;
    ++countpart;
}

// PC 0x005AC640
Part::~Part()
{
    for (int i = 0; i < m_lstChildren.m_nCount; i++)
    {
        delete m_lstChildren[i];
    }
    m_lstChildren.Clear();
    --countpart;
}
// PC 0x005AC700
PartTriMesh::PartTriMesh(MdlNode* pNode)
    : Part(pNode)
{
    m_fAlpha = 1.0f;
    m_fTextureAngle = 0.0f;
    m_pLocalMaterial = NULL;
    m_bFog = 1;
    m_fTextureWCoord = 0.0f;
    Model* pModel = pNode->m_pModel->AsModel();
    if (pModel)
        m_bFog = pModel->m_bModelOptionEnabled;
    counttrimesh++;

    MdlNodeTriMesh* pMesh = pNode->AsMdlNodeTriMesh();
    if (pMesh->m_sTexture1[0])
        m_pTexture1 = AurTextureGet(pMesh->m_sTexture1);
    else
        m_pTexture1 = NULL;
}
// PC 0x005AC810
PartTriMesh::~PartTriMesh()
{
    if (m_pLocalMaterial)
    {
        m_pLocalMaterial->m_nRefCount--;
        if (m_pLocalMaterial->m_nRefCount == 0)
        {
            delete m_pLocalMaterial;
        }
    }
    counttrimesh--;
    if (m_pTexture1)
    {
        AurTextureRelease(m_pTexture1);
        m_pTexture1 = 0;
    }
}

// PC 0x0059E170
void Part::GetWorld(Vector& vPosition, Quaternion& qOrientation)
{
    float fW;
    float fX;
    float fY;
    float fZ;
    float fScaledX;
    float fScaledY;
    float fScaledZ;
    float fOffsetX;
    float fOffsetY;
    float fOffsetZ;
    float fOW;
    float fOX;
    float fOY;
    float fOZ;
    Part* pPart = this;
    vPosition = Vector(0.0f, 0.0f, 0.0f);
    qOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);

    Gob* pGob = m_pAurObject;
    if (pGob == NULL)
    {
        vPosition = m_vPosition;
        qOrientation = m_qOrientation;
        return;
    }

    do
    {
        _mm_prefetch((char*)&pPart->m_pParent->m_vPosition, _MM_HINT_T0);
        if (!pPart->m_pMdlNode->AsMdlNodeGob())
        {
            fW = pPart->m_qOrientation.m_fW;
            fX = pPart->m_qOrientation.m_fX;
            fY = pPart->m_qOrientation.m_fY;
            fZ = pPart->m_qOrientation.m_fZ;
            fScaledX = pPart->m_fScale * vPosition.m_fX;
            fScaledY = pPart->m_fScale * vPosition.m_fY;
            fScaledZ = pPart->m_fScale * vPosition.m_fZ;
            fOffsetX = pPart->m_vPosition.m_fX;
            fOffsetY = pPart->m_vPosition.m_fY;
            fOffsetZ = pPart->m_vPosition.m_fZ;
            if (fW == 1.0f || fW == -1.0f)
            {
                vPosition.m_fX = fOffsetX + fScaledX;
                vPosition.m_fY = fOffsetY + fScaledY;
                vPosition.m_fZ = fOffsetZ + fScaledZ;
            }
            else
            {
                vPosition.m_fX = fOffsetX + fScaledX + 2.0f * ((fW * fY + fX * fZ) * fScaledZ - (fY * fY + fZ * fZ) * fScaledX + (fX * fY - fW * fZ) * fScaledY);
                vPosition.m_fY = fOffsetY + fScaledY + 2.0f * ((fX * fY + fW * fZ) * fScaledX - (fX * fX + fZ * fZ) * fScaledY + (fY * fZ - fW * fX) * fScaledZ);
                vPosition.m_fZ = fOffsetZ + fScaledZ + 2.0f * ((fY * fZ + fW * fX) * fScaledY + (fX * fZ - fW * fY) * fScaledX - (fX * fX + fY * fY) * fScaledZ);
            }
            fOW = qOrientation.m_fW;
            fOX = qOrientation.m_fX;
            fOY = qOrientation.m_fY;
            fOZ = qOrientation.m_fZ;
            qOrientation.m_fW = fW * fOW - fX * fOX - fY * fOY - fZ * fOZ;
            qOrientation.m_fX = fW * fOX + fX * fOW + fY * fOZ - fZ * fOY;
            qOrientation.m_fY = fW * fOY - fX * fOZ + fY * fOW + fZ * fOX;
            qOrientation.m_fZ = fW * fOZ + fX * fOY - fY * fOX + fZ * fOW;
        }
        pPart = pPart->m_pParent;
    } while (pPart != NULL);

    fW = pGob->m_qOrientation.m_fW;
    fX = pGob->m_qOrientation.m_fX;
    fY = pGob->m_qOrientation.m_fY;
    fZ = pGob->m_qOrientation.m_fZ;
    fScaledX = pGob->m_fScale * vPosition.m_fX;
    fScaledY = pGob->m_fScale * vPosition.m_fY;
    fScaledZ = pGob->m_fScale * vPosition.m_fZ;
    fOffsetX = pGob->m_vPosition.m_fX;
    fOffsetY = pGob->m_vPosition.m_fY;
    fOffsetZ = pGob->m_vPosition.m_fZ;
    if (fW == 1.0f || fW == -1.0f)
    {
        vPosition.m_fX = fOffsetX + fScaledX;
        vPosition.m_fY = fOffsetY + fScaledY;
        vPosition.m_fZ = fOffsetZ + fScaledZ;
    }
    else
    {
        vPosition.m_fX = fOffsetX + fScaledX + 2.0f * ((fW * fY + fX * fZ) * fScaledZ - (fY * fY + fZ * fZ) * fScaledX + (fX * fY - fW * fZ) * fScaledY);
        vPosition.m_fY = fOffsetY + fScaledY + 2.0f * ((fX * fY + fW * fZ) * fScaledX - (fX * fX + fZ * fZ) * fScaledY + (fY * fZ - fW * fX) * fScaledZ);
        vPosition.m_fZ = fOffsetZ + fScaledZ + 2.0f * ((fY * fZ + fW * fX) * fScaledY + (fX * fZ - fW * fY) * fScaledX - (fX * fX + fY * fY) * fScaledZ);
    }
    fOW = qOrientation.m_fW;
    fOX = qOrientation.m_fX;
    fOY = qOrientation.m_fY;
    fOZ = qOrientation.m_fZ;
    qOrientation.m_fW = fW * fOW - fX * fOX - fY * fOY - fZ * fOZ;
    qOrientation.m_fX = fW * fOX + fX * fOW + fY * fOZ - fZ * fOY;
    qOrientation.m_fY = fW * fOY - fX * fOZ + fY * fOW + fZ * fOX;
    qOrientation.m_fZ = fW * fOZ + fX * fOY - fY * fOX + fZ * fOW;
}
// PC 0x0059E670
void Part::GetLocal(Vector& vPosition, Quaternion& qOrientation)
{
    float fScale = 1.0f;
    if (m_pParent)
    {
        m_pParent->GetLocal(vPosition, qOrientation);
        fScale = m_pParent->m_fScale;
    }
    else if (m_pAurObject)
    {
        qOrientation = -m_pAurObject->m_qOrientation * qOrientation;
        vPosition = -m_pAurObject->m_qOrientation * (vPosition - m_pAurObject->m_vPosition);
        fScale = m_pAurObject->m_fScale;
    }

    qOrientation = -m_qOrientation * qOrientation;
    vPosition = -m_qOrientation * (vPosition - m_vPosition);
    vPosition *= 1.0f / fScale;
}

// PC 0x005AC8B0
void Part::ForEachDescendant(void (*pFunction)(Part*, void*), void* pData)
{
    List<Part*> lstStack;
    lstStack.Add(this);
    while (lstStack.GetSize())
    {
        Part* pPart = lstStack[--lstStack.m_nCount];
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            pFunction(pPart->m_lstChildren[i], pData);
            Part*& pChild = pPart->m_lstChildren[i];
            lstStack.Add(pChild);
        }
    }
}

// PC 0x005A32A0
Part* Gob::GetPart(char* sName)
{
    if (stricmp("root", sName) != 0)
    {
        return FindPart(m_pRootPart, sName);
    }
    return m_pRootPart;
}

// PC 0x005AC9B0
PartGob::PartGob(MdlNode* pNode)
    : Part(pNode)
{
    m_fAccuracyMultiplier = 1.0f;
    m_fFrictionMultiplier = 1.0f;
    m_fGravityMultiplier = 1.0f;
    m_bMoveGob = 1;
}

// PC 0x005ACA20
PartLight::PartLight(MdlNode* pNode)
    : Part(pNode)
{
    m_bShadow = FALSE;
    m_bAmbientOnly = FALSE;
    m_nAffectType = 0;
    m_fRadius = 0.0f;
    m_nReserved80 = 0;
    m_fPriorityValue = 0.0f;
    m_fPlaneDistance = 0.0f;
    m_nReserved8C = 0;
    m_nPriority = 0;
    m_bSceneAmbientOnly = FALSE;
    m_fVerticalDisplacement = 0.0f;
    m_fFadeAlpha = 1.0f;
    m_fMultiplier = 1.0f;
    m_fShadowRadius = -1.0f;
    m_fShadowAlpha = 1.0f;
}

// PC 0x005B29F0
PartLight::~PartLight()
{
    for (int i = m_lstSafePointers.m_nCount - 1; i >= 0; i--)
    {
        *m_lstSafePointers[i] = 0;
    }
    m_lstSafePointers.SetSize(0);
}

// PC 0x005A32D0
static int FindGobIdx(char* sName)
{
    int nLow = 0;
    int nHigh = gobs.m_nCount - 1;
    while (nLow <= nHigh)
    {
        int nMiddle = (nLow + nHigh) >> 1;
        int nCompare = stricmp(gobs[nMiddle]->m_sName, sName);
        if (nCompare > 0)
            nHigh = nMiddle - 1;
        else if (nCompare < 0)
            nLow = nMiddle + 1;
        else
            return nMiddle;
    }
    return nLow;
}

// PC 0x005A3320
Gob* FindGob(char* sName)
{
    int nIndex = FindGobIdx(sName);
    if (nIndex < gobs.m_nCount &&
        stricmp(gobs.m_pList[nIndex]->m_sName, sName) == 0)
    {
        return gobs.m_pList[nIndex];
    }
    return NULL;
}

CAurObject* AurGetObjectByName(char* sName)
{
    return FindGob(sName);
}

void CleanGobs()
{
}

// PC 0x005B4320
Gob::Gob(char* sName)
{
    m_nObjectFlags = GOB_FLAG_LOD_FADING | GOB_FLAG_IN_VIEW_VOLUME | GOB_FLAG_ANIMATE_ALWAYS | GOB_FLAG_LOOSE_BOUNDING_BOX;
    g_nCountOfGobs++;
    g_nSpawnedGobs++;
    m_sName[0] = 0;
    if (sName)
    {
        char sBuffer[64];
        int i = 0;
        if (strlen(sName) >= sizeof(sBuffer) - 10)
        {
            safestrcpy(sBuffer, sName, sizeof(sBuffer));
        }
        else
        {
            safesprintf(sBuffer, sizeof(sBuffer), "%s", sName);
            while (FindScene(sBuffer) || FindGob(sBuffer))
            {
                safesprintf(sBuffer, sizeof(sBuffer), "%s%d", sName, ++i);
            }
        }
        safestrcpy(m_sName, sBuffer, sizeof(m_sName));
    }
    m_fDistance = 0.0f;
    m_pRootPart = NULL;
    m_pRootPartX = NULL;
    m_pRootPartZ = NULL;
    m_pScene = NULL;
    m_pBehavior = NULL;
    m_bDeleteBehavior = 0;
    m_pEnvironmentMap = NULL;
    m_bHasLights = FALSE;
    m_bCanDownSample = 1;
    m_nAnimationFrame = -1;
    m_pModel = NULL;
    m_pModelX = NULL;
    m_pModelZ = NULL;
    m_bColorShifting = 0;
    m_bIllumination = 0;
    m_vColor = Vector(1.0f, 1.0f, 1.0f);
    m_fAlpha = 1.0f;
    m_fModAlpha = 1.0f;
    m_fLODAlpha = 1.0f;
    m_fOverrideAnimScale = 0.0f;
    m_fPersonalSpaceRadius = 0.0f;
    m_fCreatureRadius = 0.0f;
    m_fWindX = 0.0f;
    m_fWindY = 0.0f;
    m_fWindZ = 0.0f;
    m_vBoundingBoxMinimum = Vector(0.0f, 0.0f, 0.0f);
    m_vBoundingBoxMaximum = Vector(1.0f, 1.0f, 1.0f);
    m_qLooseBoundingBoxOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
    m_vLooseBoundingBoxMinimum = Vector(-1e10f, -1e10f, -1e10f);
    m_vLooseBoundingBoxMaximum = Vector(1e10f, 1e10f, 1e10f);
    m_fReserved1E8 = 1.0f;
    m_vMinimumBoundingSphere = Vector(0.0f, 0.0f, 0.0f);
    m_vRimLightColor = Vector(0.0f, 0.0f, 0.0f);
    m_vRimLightPosition = Vector(0.0f, 0.0f, 0.0f);
    m_pExternalData = NULL;
    m_nExternalDataType = 0;
    m_pLookAtAnimation = NULL;
    m_nImposters = 0;
    m_fScale = 1.0f;
    m_fBaseScale = 1.0f;
    m_nImposterType = 0;
    m_pLightContainer = new CAurObjectLightContainer;
    m_fAnimationSpeed = 1.0f;
    m_fBaseAnimationSpeed = 1.0f;
    m_fLODDistance = 0.0f;
    m_pPartGob = NULL;
    m_pShadowGraft = NULL;
    m_fShadowScale = 1.0f;
    m_nEmotionalState = 0;
    m_nPreviousEmotionalState = 0;
    m_pHeadPart = NULL;
    m_pLeftEyePart = NULL;
    m_pRightEyePart = NULL;
    m_nMotionTrailFrame = -1;
    gobs.Insert(this, FindGobIdx(m_sName));
}

// PC 0x0059EAB0
void Gob::SetUpImposters(int nImposterType, float* pfImposterValues)
{
    m_nImposterType = nImposterType;
    m_nImposters = 0;
}
// PC 0x0059EAD0
void Gob::EnableAlwaysRender()
{
    SetObjectFlags(GOB_FLAG_ALWAYS_RENDER);
}

// The folded twin of MdlNodeTriMesh::InternalDestructor above
void MdlNodeCloth::InternalDestructor()
{
    if (m_pVertexData)
    {
        delete m_pVertexData;
        m_pVertexData = NULL;
    }
    g_pMaterialLibrary->Delete(m_pNodeMaterial);
    m_pNodeMaterial = NULL;
    MdlNode::InternalDestructor();
}

// PC 0x0059EAE0
void Gob::DisableAlwaysRender()
{
    ClearObjectFlags(GOB_FLAG_ALWAYS_RENDER);
}

// PC 0x0059EAF0
void Gob::EnableInCutscene()
{
    SetObjectFlags(GOB_FLAG_IN_CUTSCENE);
}
// PC 0x0059EB00
void Gob::DisableInCutscene()
{
    ClearObjectFlags(GOB_FLAG_IN_CUTSCENE);
}
// PC 0x0059EB10
bool Gob::IsInCutscene()
{
    return GetObjectFlags(GOB_FLAG_IN_CUTSCENE) || GetObjectFlags(GOB_FLAG_CUTSCENE_ACTOR);
}
// PC 0x0059EB40
bool Gob::IsAlwaysRendering()
{
    return GetObjectFlags(GOB_FLAG_ALWAYS_RENDER);
}

// PC 0x005ACB30
void Gob::ResetPartGob()
{
    PartGob* pPartGob = FindPartGob(m_pRootPart);
    if (pPartGob)
    {
        pPartGob->m_vPosition = Vector();
        pPartGob->m_qOrientation = Quaternion();
    }
}

// PC 0x005A3370
PartGob* Gob::FindPartGob(Part* pPart)
{
    PartGob* pPartGob = 0;
    if (!pPart)
    {
        return NULL;
    }
    if (pPart->AsPartGob())
        return pPart->AsPartGob();
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        pPartGob = FindPartGob(pPart->m_lstChildren[i]);
        if (pPartGob)
            return pPartGob;
    }
    return NULL;
}
// PC 0x005A3680
void PartSetFog(Part* pPart, bool bFog)
{
    PartTriMesh* pMesh = pPart->AsPartTriMesh();
    if (pMesh)
        pMesh->m_bFog = bFog;
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        PartSetFog(pPart->m_lstChildren[i], bFog);
}
// PC 0x005A3990
void Gob::DisableFog()
{
    PartSetFog(m_pRootPart, false);
}
// PC 0x005A39A0
void Gob::EnableFog()
{
    PartSetFog(m_pRootPart, true);
}

// PC 0x0059EB50
void Gob::GetBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    vMinimum = m_vBoundingBoxMinimum;
    vMaximum = m_vBoundingBoxMaximum;
}

// PC 0x005A39B0
void Gob::EnableInViewVolume()
{
    bool bWasInViewVolume = GetObjectFlags(GOB_FLAG_IN_VIEW_VOLUME);
    SetObjectFlags(GOB_FLAG_IN_VIEW_VOLUME);
    if (!bWasInViewVolume)
    {
        DoIDEvent(AURORA_EVENT_VIEW_VOLUME, NULL);
        if (m_pBehavior)
        {
            CAurBehaviorAttach* pAttach = m_pBehavior->AsBehaviorAttach();
            if (pAttach)
                ((Gob*)(CAurObject*)pAttach->m_pParent)->EnableInViewVolume();
        }
    }
}

// PC 0x0059EB90
bool Gob::CheckPositionInView(const Vector& vPosition, CAurCamera* pCamera)
{
    Vector vMinimum;
    Vector vMaximum;
    Camera* pView = (Camera*)pCamera;
    GetLooseBoundingBox(vMinimum, vMaximum);
    Vector vOffset;
    vOffset = vPosition - m_vPosition;
    vMinimum += vOffset;
    vMaximum += vOffset;
    for (int i = 0; i < pView->m_lstViewVolume.m_nCount; i++)
    {
        if (BoxAbovePlane(vMinimum, vMaximum, pView->m_lstViewVolume.m_pList[i]) > 0.0f)
        {
            return false;
        }
    }
    return true;
}
// PC 0x0059ECC0
void Gob::EnableInConservativeViewVolume()
{
    SetObjectFlags(GOB_FLAG_IN_CONSERVATIVE_VIEW_VOLUME);
}
// PC 0x0059ECD0
void Gob::DisableInViewVolume()
{
    ClearObjectFlags(GOB_FLAG_IN_VIEW_VOLUME);
}
// PC 0x0059ECE0
void Gob::DisableInConservativeViewVolume()
{
    ClearObjectFlags(GOB_FLAG_IN_CONSERVATIVE_VIEW_VOLUME);
}

char* gobdisablefog(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);

    if (pGob == NULL)
    {
        return "Cannot find gob.";
    }
    pGob->DisableFog();
    return "Success.";
}

char* gobenablefog(char* sArguments)
{
    Gob* pGob = FindGob(sArguments);

    if (pGob == NULL)
    {
        return "Cannot find gob.";
    }
    pGob->EnableFog();
    return "Success.";
}

// PC 0x005B5840
Gob::~Gob()
{
    --g_nCountOfGobs;
    DoIDEvent(AURORA_EVENT_DYING, 0);
    PlayAnimation(0, 1.0f, 0, 0.0f, -1.0f, 0);
    SetScene(0, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    SetBehavior(0, true);
    if (m_pRootPart)
    {
        delete m_pRootPart;
        m_pRootPart = 0;
    }
    for (int i = 0; i < m_lstAppendModels.m_nCount; i++)
    {
        m_lstAppendModels[i]->DelRef(this);
    }
    m_lstAppendModels.SetSize(0);
    m_lstAppendParts.SetSize(0);
    if (m_pModel)
        m_pModel->DelRef(this);
    if (m_pModelX)
        m_pModelX->DelRef(this);
    if (m_pModelZ)
        m_pModelZ->DelRef(this);
    for (int j = 0; j < m_lStringCallBacks.m_nCount; j++)
    {
        delete m_lStringCallBacks[j];
        m_lStringCallBacks[j] = 0;
    }
    m_lStringCallBacks.SetSize(0);
    for (int k = 0; k < m_lIDCallBacks.m_nCount; k++)
    {
        delete m_lIDCallBacks[k];
        m_lIDCallBacks[k] = 0;
    }
    m_lIDCallBacks.SetSize(0);
    if (m_pEnvironmentMap)
    {
        AurTextureRelease(m_pEnvironmentMap);
        m_pEnvironmentMap = 0;
    }
    gobs.Remove(this);
    if (gobs.m_nCount == 0)
    {
        gobs.SetSize(0);
    }
    if (m_pShadowGraft)
    {
        g_pShadowGraftManager->DeleteReference(m_pShadowGraft);
        m_pShadowGraft = 0;
    }
    if (m_pLookAtAnimation)
    {
        delete m_pLookAtAnimation;
        m_pLookAtAnimation = 0;
    }
    if (m_pLightContainer)
    {
        delete m_pLightContainer;
        m_pLightContainer = 0;
    }
    for (int n = 0; n < m_lstAddInAnimations.m_nCount; n++)
    {
        m_lstAddInAnimations[n].m_pModel->DelRef(this);
    }
    m_lstAddInAnimations.SetSize(0);
}

// PC 0x0059ECF0
CAurObject* Gob::HitCheckPart(CAurPart* pPart, Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pInfo)
{
    if (!pInfo)
    {
        pInfo = &DefaultHitInfo;
        pInfo->Reset(0, 0);
    }
    if (!m_pModel)
    {
        return NULL;
    }
    if (IsAllRooms())
    {
        return NULL;
    }
    if ((pInfo->m_bUseIgnoreHitCheck && GetObjectFlags(GOB_FLAG_IGNORE_HIT_CHECK)))
    {
        return NULL;
    }
    if ((pInfo->m_bIgnoreFaded && m_fAlpha <= HITCHECK_FADED_ALPHA))
    {
        return NULL;
    }

    int nHit = 0;
    vStart = -m_qOrientation * (vStart - m_vPosition);
    AurDrawLine(vStart, vEnd - vStart);
    vEnd = -m_qOrientation * (vEnd - m_vPosition);
    AurDrawLine(vStart, vEnd);
    const Vector& vCenter = m_vMinimumBoundingSphere;
    if (!SphereIntersect(vStart, vEnd, vCenter, m_fReserved1E8))
    {
        return NULL;
    }
    if (pPart && pPart->HitCheck(vStart, vEnd, &vEnd, pInfo, 1.0f))
    {
        AurDrawLine(vEnd, Vector(0.0f, 0.0f, 1.0f));
        nHit = 1;
        vEnd = m_vPosition + m_qOrientation * vEnd;
        pInfo->m_vOutputPosition = vEnd;
        pInfo->m_vOutputNormal = m_qOrientation * pInfo->m_vOutputNormal;
        if (pHit)
        {
            *pHit = vEnd;
        }
    }
    return nHit ? this : NULL;
}

// PC 0x005ACBB0
CAurObject* Gob::HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pInfo)
{
    if (!pInfo)
    {
        pInfo = &DefaultHitInfo;
        pInfo->Reset(0, 0);
    }
    if (!m_pModel)
    {
        return NULL;
    }
    if (IsAllRooms())
    {
        return NULL;
    }
    if ((pInfo->m_bUseIgnoreHitCheck && GetObjectFlags(GOB_FLAG_IGNORE_HIT_CHECK)))
    {
        return NULL;
    }
    if ((pInfo->m_bIgnoreFaded && m_fAlpha <= HITCHECK_FADED_ALPHA))
    {
        return NULL;
    }

    int bHit = 0;
    static Vector v0_final;
    static Vector v1_final;
    v0_final = -m_qOrientation * (vStart - m_vPosition);
    v1_final = -m_qOrientation * (vEnd - m_vPosition);
    Vector vCenter;
    GetLooseBoundingSphere(vCenter, m_fReserved1E8);
    vCenter = -m_qOrientation * (vCenter - m_vPosition);
    if (!SphereIntersect(v0_final, v1_final, vCenter, m_fReserved1E8))
    {
        return NULL;
    }

    if (pInfo->m_bReservedA9)
    {
        if (HitCheckCollisions(vStart, vEnd, &vEnd, true, pInfo))
        {
            v1_final = vEnd;
            bHit = 1;
        }
    }
    else if (m_pRootPart && m_pRootPart->HitCheck(v0_final, v1_final, &v1_final, pInfo, m_fScale))
    {
        bHit = 1;
    }
    if (bHit)
    {
        if (!pInfo->m_bReservedA9)
        {
            v1_final = m_vPosition + m_qOrientation * v1_final;
        }
        pInfo->SetOutputPosition(v1_final);
        pInfo->m_vOutputNormal = m_qOrientation * pInfo->m_vOutputNormal;
        if (pHit)
        {
            *pHit = v1_final;
        }
    }
    return bHit ? this : NULL;
}

// PC 0x005A3A10
bool Gob::HitCheckCollisions(Vector vStart, Vector vEnd, Vector* pHit, bool bLensFlare, CHitInfo* pInfo)
{
    bool bHit = false;
    for (int i = 0; !bHit && i < m_lstCollisions.m_nCount; i++)
    {
        PartCollision* pCollision = m_lstCollisions[i];
        if (pCollision && (!bLensFlare || pCollision->m_pMdlNode->AsMdlNodeCollision()->m_bBlockLensFlares) &&
            pCollision->CollideSegment(vStart, vEnd, *pHit, true))
        {
            pInfo->m_sOutputPartName = m_lstCollisions[i]->Name();
            pInfo->m_vOutputPosition = *pHit;
            bHit = true;
        }
    }
    return bHit;
}

// PC 0x0059F2D0
void Gob::SetWind(bool bWind, float fWindY, float fWindX, float fWindZ)
{
    if (bWind)
        SetObjectFlags(GOB_FLAG_WIND);
    else
        ClearObjectFlags(GOB_FLAG_WIND);
    m_fWindY = fWindY;
    m_fWindX = fWindX;
    m_fWindZ = fWindZ;
}
// PC 0x0059F310
void Gob::EnableRenderGobBBox(const Vector& vBoundingBox)
{
}

void Gob::DisableRenderGobBBox()
{
}

// PC 0x005AD430
static void findalllightparts(Part* pPart, List<PartLight*>& lLights)
{
    PartLight* pLight = pPart->AsPartLight();
    if (pLight)
        lLights.Add(pLight);
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        findalllightparts(pPart->m_lstChildren[i], lLights);
}
int PartHasMaterial(CAurPart* pPart)
{
    PartTriMesh* pTriMesh = ((Part*)pPart)->AsPartTriMesh();

    if (pTriMesh == NULL)
    {
        return FALSE;
    }

    CBaseMaterial* pMaterial = NULL;
    MdlNode* pNode = pTriMesh->m_pMdlNode;
    if (pNode != NULL && pNode->IsMdlNodeTriMesh())
    {
        pMaterial = pTriMesh->m_pLocalMaterial;
        if (pMaterial == NULL)
        {
            pMaterial = ((MdlNodeTriMesh*)pNode)->m_pNodeMaterial;
        }
    }
    return pMaterial != NULL;
}

// PC 0x005AD7C0
bool PartTriMesh::CreateLocalMaterial(List<CBaseMaterial*>& lstMaterials,
                                      List<CNodeMaterial*>& lstNodeMaterials)
{
    CNodeMaterial* pNodeMaterial = m_pMdlNode->AsMdlNodeTriMesh()->m_pNodeMaterial;
    bool bFound = false;
    if (pNodeMaterial)
    {
        for (int i = 0; i < lstNodeMaterials.m_nCount && !bFound; i++)
        {
            if (pNodeMaterial->m_nMaterialID == lstNodeMaterials[i]->m_nMaterialID)
            {
                m_pLocalMaterial = lstMaterials[i];
                m_pLocalMaterial->m_nRefCount++;
                bFound = true;
            }
        }
        if (!bFound)
        {
            m_pLocalMaterial = new CBaseMaterial;
            m_pLocalMaterial->m_nRefCount++;
            m_pLocalMaterial->Copy(pNodeMaterial);
            lstMaterials.Add(m_pLocalMaterial);
            lstNodeMaterials.Add(pNodeMaterial);
        }
        bFound = true;
    }
    return bFound;
}

// PC 0x0059F320
bool PartTriMesh::SetLocalMaterial(CBaseMaterial* pMaterial)
{
    if (m_pLocalMaterial)
    {
        m_pLocalMaterial->m_nRefCount--;
        if (m_pLocalMaterial->m_nRefCount == 0)
        {
            delete m_pLocalMaterial;
        }
    }
    m_pLocalMaterial = pMaterial;
    if (pMaterial)
    {
        pMaterial->m_nRefCount++;
    }
    return true;
}
// PC 0x0059F370
void PartTriMesh::SetMaterialAmbient(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials,
                                     Vector& vAmbient)
{
    if (m_pLocalMaterial == NULL)
    {
        if (CreateLocalMaterial(lstMaterials, lstNodeMaterials))
        {
            m_pLocalMaterial->m_vAmbient = vAmbient;
        }
    }
    else
    {
        m_pLocalMaterial->m_vAmbient = vAmbient;
    }
}
// PC 0x0059F3D0
void PartTriMesh::SetMaterialCubeMultiplier(List<CBaseMaterial*>& lstMaterials,
                                            List<CNodeMaterial*>& lstNodeMaterials,
                                            float fMultiplier)
{
    if (m_pLocalMaterial == NULL)
    {
        if (CreateLocalMaterial(lstMaterials, lstNodeMaterials))
        {
            if (fMultiplier >= 0.0f && fMultiplier <= 1.0f)
                m_pLocalMaterial->m_fCubeMultiplier = fMultiplier;
        }
    }
    else
    {
        if (fMultiplier >= 0.0f && fMultiplier <= 1.0f)
            m_pLocalMaterial->m_fCubeMultiplier = fMultiplier;
    }
}
// PC 0x0059F450
void PartTriMesh::SetMaterialDecalMultiplier(List<CBaseMaterial*>& lstMaterials,
                                             List<CNodeMaterial*>& lstNodeMaterials,
                                             Vector& vMultiplier)
{
    if (m_pLocalMaterial == NULL)
    {
        if (CreateLocalMaterial(lstMaterials, lstNodeMaterials))
        {
            m_pLocalMaterial->m_vDecalMultiplier = vMultiplier;
        }
    }
    else
    {
        m_pLocalMaterial->m_vDecalMultiplier = vMultiplier;
    }
}
// PC 0x0059F4B0
void PartTriMesh::SetMaterialFresnel(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials,
                                     float fFresnel)
{
    if (m_pLocalMaterial == NULL)
    {
        if (CreateLocalMaterial(lstMaterials, lstNodeMaterials))
        {
            if (fFresnel * fFresnel <= 1.0f)
                m_pLocalMaterial->m_fFalloff = fFresnel;
        }
    }
    else
    {
        if (fFresnel * fFresnel <= 1.0f)
            m_pLocalMaterial->m_fFalloff = fFresnel;
    }
}
// PC 0x0059F520
void PartTriMesh::SetMaterialBumpCoordMultiplier(List<CBaseMaterial*>& lstMaterials,
                                                 List<CNodeMaterial*>& lstNodeMaterials,
                                                 float fMultiplier)
{
    if (m_pLocalMaterial == NULL)
    {
        if (CreateLocalMaterial(lstMaterials, lstNodeMaterials))
        {
            if (fMultiplier >= 0.0f)
                m_pLocalMaterial->m_fBumpCoordMultiplier = fMultiplier;
        }
    }
    else
    {
        if (fMultiplier >= 0.0f)
            m_pLocalMaterial->m_fBumpCoordMultiplier = fMultiplier;
    }
}

char* DeleteGobLocalMaterial(char* sArguments)
{
    char sName[64];

    if (sscanf(sArguments, "%s", sName) <= 0)
    {
        return "incorrect parameterrs  usage: DeleteGobLocalMaterial GobName PartName\n";
    }
    Gob* pGob = FindGob(sName);
    if (pGob != NULL)
    {
        pGob->DeleteLocalMaterial();
    }
    return "SUCCESS!!\n";
}

char* SetGobLocalMaterial(char* sArguments)
{
    char sName[64];
    int nProperty;
    float fValue1;
    float fValue2;
    float fValue3;

    int nCount = sscanf(sArguments, "%s%d%f%f%f", sName, &nProperty, &fValue1, &fValue2, &fValue3);
    if (nCount < 3)
    {
        return "incorrect parameters  usage: SetGobLocalMaterial GobName PropertyType Value\n";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Object not found.\n";
    }
    if (nCount >= 4)
    {
        Vector vValue(fValue1, fValue2, fValue3);
        pGob->SetLocalMaterialProperty(nProperty, vValue);
    }
    else
    {
        pGob->SetLocalMaterialProperty(nProperty, fValue1);
    }
    return "SUCCESS!!\n";
}

// PC 0x005AD910
void Gob::SetLocalMaterialProperty(int nProperty, float fValue)
{
    List<Part*> lstParts(36);
    List<CBaseMaterial*> lstMaterials;
    List<CNodeMaterial*> lstNodeMaterials;
    lstParts.Add(m_pRootPart);
    while (lstParts.m_nCount)
    {
        Part* pPart = lstParts[0];
        lstParts.DelIndex(0);
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            lstParts.Add(pPart->m_lstChildren[i]);
        }
        switch (nProperty)
        {
        case AURORA_MATERIAL_PROPERTY_CUBE_MULTIPLIER:
            pPart->SetMaterialCubeMultiplier(lstMaterials, lstNodeMaterials, fValue);
            break;
        case AURORA_MATERIAL_PROPERTY_BUMP_COORD_MULTIPLIER:
            pPart->SetMaterialBumpCoordMultiplier(lstMaterials, lstNodeMaterials, fValue);
            break;
        case AURORA_MATERIAL_PROPERTY_FRESNEL:
            pPart->SetMaterialFresnel(lstMaterials, lstNodeMaterials, fValue);
            break;
        }
    }
}
// PC 0x005ADAE0
void Gob::SetLocalMaterialProperty(int nProperty, Vector& vValue)
{
    List<Part*> lstParts(36);
    List<CBaseMaterial*> lstMaterials;
    List<CNodeMaterial*> lstNodeMaterials;
    lstParts.Add(m_pRootPart);
    while (lstParts.m_nCount)
    {
        Part* pPart = lstParts[0];
        lstParts.DelIndex(0);
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            lstParts.Add(pPart->m_lstChildren[i]);
        }
        switch (nProperty)
        {
        case AURORA_MATERIAL_PROPERTY_AMBIENT:
            pPart->SetMaterialAmbient(lstMaterials, lstNodeMaterials, vValue);
            break;
        case AURORA_MATERIAL_PROPERTY_DECAL_MULTIPLIER:
            pPart->SetMaterialDecalMultiplier(lstMaterials, lstNodeMaterials, vValue);
            break;
        }
    }
}
// PC 0x005ADC90
void Gob::DeleteLocalMaterial()
{
    List<Part*> lstParts(36);
    List<CBaseMaterial*> lstMaterials;
    lstParts.Add(m_pRootPart);
    while (lstParts.m_nCount)
    {
        Part* pPart = lstParts[0];
        lstParts.DelIndex(0);
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            lstParts.Add(pPart->m_lstChildren[i]);
        }
        PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
        if (pTriMesh && pTriMesh->m_pLocalMaterial)
        {
            lstMaterials.AddUnique(pTriMesh->m_pLocalMaterial);
            pTriMesh->m_pLocalMaterial = NULL;
        }
    }
    for (int i = 0; i < lstMaterials.m_nCount; i++)
    {
        delete lstMaterials[i];
    }
}

void Gob::EnableRenderBumpedOut(char* sTexture, float fHeight)
{
}

void Gob::DisableRenderBumpedOut()
{
}
// PC 0x005ADE30
void Gob::SetLightPriority(int nPriority)
{
    List<PartLight*> lLights;
    findalllightparts(m_pRootPart, lLights);
    for (int i = 0; i < lLights.m_nCount; i++)
    {
        lLights[i]->m_nPriority = nPriority;
    }
}

// PC 0x005B2B40
float Gob::GetMaximumLightRadius()
{
    float fMaximumRadius = 0.0f;
    List<PartLight*> lstLights;
    CollectLights(lstLights);
    for (int i = 0; i < lstLights.m_nCount; i++)
    {
        if (lstLights[i]->m_fRadius > fMaximumRadius)
            fMaximumRadius = lstLights[i]->m_fRadius;
    }
    return fMaximumRadius;
}

char* getmaximumlightradius(char* sArguments)
{
    char sName[64];
    if (sscanf(sArguments, "%s", sName) != 1)
    {
        return "Failure: getmaximumlightradius requires a gob name";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "That gob cannot be found!";
    }
    float fRadius = pGob->GetMaximumLightRadius();
    safesprintf(g_sConsoleBuffer, 1024, "Maximum light radius for %s is %.2f", sName, fRadius);
    return g_sConsoleBuffer;
}

// PC 0x0059F590
void Gob::SetColorShifting(Vector vColor, float fAlpha, BOOL bPropagate)
{
    m_vColor = vColor;
    m_fAlpha = fAlpha;
    if (m_vColor * m_vColor > 0.0f || fAlpha != 0.0f)
    {
        m_bColorShifting = 1;
    }
    else
    {
        m_bColorShifting = 0;
    }
    if (bPropagate)
    {
        DoIDEvent(AURORA_EVENT_COLOR_SHIFTING, NULL);
    }
}
// PC 0x0059F620
void Gob::SetIllumination(Vector vColor, BOOL bPropagate)
{
    m_bIllumination = 1;
    m_vIllumination = vColor;
    if (bPropagate)
    {
        DoIDEvent(AURORA_EVENT_ILLUMINATION, NULL);
    }
}

// PC 0x005A3AC0
void Part::GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum, float fScale)
{
    PartTriMesh* pPart = AsPartTriMesh();
    if (pPart)
    {
        if (pPart->m_pMdlNode->AsMdlNodeWeaponTrail() || pPart->m_pMdlNode->AsMdlNodeCloth())
        {
            pPart = NULL;
        }
        else if (!pPart->m_pMdlNode->IsMdlNodeAABB() && pPart->m_pMdlNode->AsMdlNodeTriMesh()->m_nVertexCount == 0)
        {
            pPart = NULL;
        }
        else if (pPart->m_pMdlNode->IsMdlNodeAABB() && pPart->m_pMdlNode->AsMdlNodeAABB()->m_lVertices.m_nCount == 0)
        {
            pPart = NULL;
        }
    }

    float fLocalScale = fScale * m_fScale;
    if (pPart)
    {
        Vector vPosition;
        Quaternion qOrientation;
        pPart->GetWorld(vPosition, qOrientation);
        MdlNodeTriMesh* pNode = pPart->m_pMdlNode->AsMdlNodeTriMesh();
        int nVertexPool = pNode->m_pModel->AsModel()->GetVertexPool();
        int nBuffer = (int)D3DRender::LockPool(nVertexPool, 0, 0, D3DLOCK_READONLY);
        for (int i = 0; i < pNode->m_lFaces.m_nCount; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                int nVertex = pNode->m_lFaces[i].m_anVertexIndices[j];
                Vector vVertex;
                float* pVertex = (float*)(nBuffer + pNode->m_nVertexOffset + pNode->m_nVertexStride * nVertex);
                vVertex.m_fX = pVertex[0];
                vVertex.m_fY = pVertex[1];
                vVertex.m_fZ = pVertex[2];
                vVertex = vVertex * fLocalScale;
                vVertex = vPosition + qOrientation * vVertex;
                vVertex = -pPart->m_pAurObject->m_qOrientation * (vVertex - pPart->m_pAurObject->m_vPosition);
                vMinimum = VectorMin(vMinimum, vVertex);
                vMaximum = VectorMax(vMaximum, vVertex);
            }
        }
        D3DRender::UnlockPool(pNode->m_pModel->AsModel()->GetVertexPool());
    }
    for (int i = 0; i < m_lstChildren.m_nCount; i++)
    {
        m_lstChildren[i]->GetMinimumBoundingBox(vMinimum, vMaximum, fLocalScale);
    }
}

// PC 0x0059F660
void Gob::GetMinimumBoundingBox()
{
    m_vBoundingBoxMinimum = Vector(10000.0f, 10000.0f, 10000.0f);
    m_vBoundingBoxMaximum = Vector(-10000.0f, -10000.0f, -10000.0f);
    m_pRootPart->GetMinimumBoundingBox(m_vBoundingBoxMinimum,
                                       m_vBoundingBoxMaximum, m_fScale);
}
char* setcolorshifting(char* sArguments)
{
    char sName[64];
    float fRed = 0.0f;
    float fGreen = 0.0f;
    float fBlue = 0.0f;
    float fAlpha = 1.0f;
    int nPropagate = 1;

    sName[0] = 0;
    int nCount = sscanf(sArguments, "%s%f%f%f%f%d", sName, &fRed, &fGreen, &fBlue, &fAlpha, &nPropagate);
    if (nCount != 4 && nCount != 5 && nCount != 6)
    {
        return "Usage:  setcolorshifting <gobname> <red> <green> <blue> <optional alpha> <optional propagate>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Error:  No gob by that name";
    }
    pGob->SetColorShifting(Vector(fRed, fGreen, fBlue), fAlpha, nPropagate);
    return "Success";
}

char* setillumination(char* sArguments)
{
    char sName[64];
    float fRed = 0.0f;
    float fGreen = 0.0f;
    float fBlue = 0.0f;

    sName[0] = 0;
    int nCount = sscanf(sArguments, "%s%f%f%f", sName, &fRed, &fGreen, &fBlue);
    if (nCount != 4 && nCount != 5)
    {
        return "Usage:  setillumination <gobname> <red> <green> <blue> <optional alpha>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Error:  No gob by that name";
    }
    pGob->SetIllumination(Vector(fRed, fGreen, fBlue), 1);
    return "Success";
}

char* lasthitpart(char* sArguments)
{
    if (hitpartname != NULL)
    {
        return hitpartname;
    }
    return "NULL";
}

// PC 0x0059F6F0
int Part::HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit,
                       CHitInfo* pHitInfo, float fRadius)
{
    return 0;
}

int PartSkin::HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit, CHitInfo* pHitInfo, float fRadius)
{
    return 0;
}

// PC 0x005A4040
int PartTriMesh::HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit, CHitInfo* pInfo, float fScale)
{
    MdlNodeTriMesh* pMesh = m_pMdlNode->AsMdlNodeTriMesh();
    if (!pInfo->m_bReservedA7 || pMesh->AsMdlNodeWeaponTrail() || pMesh->m_nVertexCount == 0)
    {
        return 0;
    }

    int nHit = 0;
    if (pInfo->m_nFlags)
    {
        static Vector old;
        old = vEnd;
        if (fScale == 1.0f)
        {
            nHit = BoxIntersect(vStart, vEnd, pMesh->m_vMinimum - g_HitCheckBoxExpansion,
                                pMesh->m_vBMax + g_HitCheckBoxExpansion, pHit);
        }
        else
        {
            nHit = BoxIntersect(vStart, vEnd, pMesh->m_vMinimum * fScale - g_HitCheckBoxExpansion,
                                pMesh->m_vBMax * fScale + g_HitCheckBoxExpansion, pHit);
        }
        if (nHit)
        {
            if (nHit != HIT_GEOM_EXCLUDED)
            {
                pInfo->ClearOutput();
                ((float*)&pInfo->m_vOutputNormal)[(nHit - 1) / 2] = (nHit - 1) % 2 ? 1.0f : -1.0f;
            }
            else if (pInfo->m_nResult)
            {
                vEnd = old;
            }
            else
            {
                pInfo->ClearOutput();
            }
            pInfo->m_vOutputPosition = *pHit;
        }
        return nHit;
    }

    if (fScale == 1.0f)
    {
        if (!BoxIntersect(vStart, vEnd, pMesh->m_vMinimum, pMesh->m_vBMax))
        {
            return 0;
        }
    }
    else
    {
        if (!BoxIntersect(vStart, vEnd, pMesh->m_vMinimum * fScale, pMesh->m_vBMax * fScale))
        {
            return 0;
        }
    }

    unsigned char* pVertices = (unsigned char*)D3DRender::LockPool(pMesh->m_pModel->AsModel()->GetVertexPool(), 0, 0, D3DLOCK_READONLY);
    unsigned short* pIndices = (unsigned short*)D3DRender::LockPool(pMesh->GetIndexPool(), 0, 0, D3DLOCK_DISCARD);
    int nTriangles;
    switch (pMesh->m_nPrimitiveType)
    {
    case Aurora::PRIMITIVE_TRIANGLE_STRIP:
        nTriangles = pMesh->m_nIndexCount - 2;
        break;
    case Aurora::PRIMITIVE_TRIANGLES:
        nTriangles = pMesh->m_nIndexCount / 3;
        break;
    default:
        nTriangles = 0;
        break;
    }

    Vector vHitNormal;
    Vector vNormal;
    Vector vTriangle[3];
    int anVertexIndices[3];
    for (int i = 0; i < nTriangles; i++)
    {
        switch (pMesh->m_nPrimitiveType)
        {
        case Aurora::PRIMITIVE_TRIANGLE_STRIP:
            {
                anVertexIndices[0] = pIndices[i];
                int nOdd = i & 1;
                anVertexIndices[1] = pIndices[i + 2] * nOdd + pIndices[i + 1] * (1 - nOdd);
                anVertexIndices[2] = pIndices[i + 1] * nOdd + pIndices[i + 2] * (1 - nOdd);
            }
            break;
        case Aurora::PRIMITIVE_TRIANGLES:
            anVertexIndices[0] = pIndices[i * 3];
            anVertexIndices[1] = pIndices[i * 3 + 1];
            anVertexIndices[2] = pIndices[i * 3 + 2];
            break;
        }
        Vector& vVertex0 = *(Vector*)(pVertices + pMesh->m_nVertexOffset + pMesh->m_nVertexStride * anVertexIndices[0]);
        vTriangle[0].m_fX = fScale * vVertex0.m_fX;
        vTriangle[0].m_fY = fScale * vVertex0.m_fY;
        vTriangle[0].m_fZ = fScale * vVertex0.m_fZ;
        Vector& vVertex1 = *(Vector*)(pVertices + pMesh->m_nVertexOffset + pMesh->m_nVertexStride * anVertexIndices[1]);
        vTriangle[1].m_fX = fScale * vVertex1.m_fX;
        vTriangle[1].m_fY = fScale * vVertex1.m_fY;
        vTriangle[1].m_fZ = fScale * vVertex1.m_fZ;
        Vector& vVertex2 = *(Vector*)(pVertices + pMesh->m_nVertexOffset + pMesh->m_nVertexStride * anVertexIndices[2]);
        vTriangle[2].m_fX = fScale * vVertex2.m_fX;
        vTriangle[2].m_fY = fScale * vVertex2.m_fY;
        vTriangle[2].m_fZ = fScale * vVertex2.m_fZ;
        vNormal = NormalOf(vTriangle[0], vTriangle[1], vTriangle[2]);
        float fDistance = -(vNormal * vTriangle[0]);
        int nResult = polyhit(vTriangle, 3, vNormal, fDistance, vStart, vEnd, &vEnd);
        if (nResult)
        {
            vHitNormal = vNormal;
            nHit |= nResult;
        }
    }
    if (nHit && pHit)
    {
        pInfo->ClearOutput();
        pInfo->m_vOutputNormal = vHitNormal;
        pInfo->m_vOutputPosition = vEnd;
        pInfo->m_vOutputVector = vEnd;
        *pHit = vEnd;
    }
    D3DRender::UnlockPool(pMesh->m_pModel->AsModel()->m_nVertexPool);
    D3DRender::UnlockPool(pMesh->m_nIndexPool);
    return nHit;
}

// PC 0x005A4670
int HitCheckAABBnode(AABB* pNode, const Vector& vStart, Vector& vEnd, float fScale)
{
    if (!aabbhitcheckcpu)
    {
        countboxes++;
        if (fScale == 1.0f)
        {
            if (!BoxIntersect(vStart, vEnd, pNode->m_vMinimum, pNode->m_vMaximum))
            {
                return 0;
            }
        }
        else
        {
            if (!BoxIntersect(vStart, vEnd, pNode->m_vMinimum * fScale, pNode->m_vMaximum * fScale))
            {
                return 0;
            }
        }

        if (pNode->m_nFaceIndex >= aabb_mesh->m_lFaces.m_nCount)
        {
            return 0;
        }
        if (pNode->m_nFaceIndex != AABB::INTERNAL_NODE)
        {
            int nFace = pNode->m_nFaceIndex;
            int nHit = 0;
            MaxFace& face = aabb_mesh->m_lFaces[nFace];
            if (!aabb_hitinfo->MatchesMaterialRequirements(face.m_nSurfaceType))
            {
                return 0;
            }

            Vector vTriangle[3];
            int nVertexPool = aabb_mesh->m_pModel->AsModel()->m_nVertexPool;
            unsigned char* pVertices = (unsigned char*)D3DRender::LockPool(nVertexPool, 0, 0, D3DLOCK_READONLY);
            if (fScale == 1.0f)
            {
                Vector& vVertex0 = *(Vector*)(pVertices + face.m_anVertexIndices[0] * aabb_mesh->m_nVertexStride + aabb_mesh->m_nVertexOffset);
                vTriangle[0].m_fX = vVertex0.m_fX;
                vTriangle[0].m_fY = vVertex0.m_fY;
                vTriangle[0].m_fZ = vVertex0.m_fZ;
                Vector& vVertex1 = *(Vector*)(pVertices + face.m_anVertexIndices[1] * aabb_mesh->m_nVertexStride + aabb_mesh->m_nVertexOffset);
                vTriangle[1].m_fX = vVertex1.m_fX;
                vTriangle[1].m_fY = vVertex1.m_fY;
                vTriangle[1].m_fZ = vVertex1.m_fZ;
                Vector& vVertex2 = *(Vector*)(pVertices + face.m_anVertexIndices[2] * aabb_mesh->m_nVertexStride + aabb_mesh->m_nVertexOffset);
                vTriangle[2].m_fX = vVertex2.m_fX;
                vTriangle[2].m_fY = vVertex2.m_fY;
                vTriangle[2].m_fZ = vVertex2.m_fZ;
            }
            else
            {
                Vector& vVertex0 = *(Vector*)(pVertices + face.m_anVertexIndices[0] * aabb_mesh->m_nVertexStride + aabb_mesh->m_nVertexOffset);
                vTriangle[0].m_fX = fScale * vVertex0.m_fX;
                vTriangle[0].m_fY = fScale * vVertex0.m_fY;
                vTriangle[0].m_fZ = fScale * vVertex0.m_fZ;
                Vector& vVertex1 = *(Vector*)(pVertices + face.m_anVertexIndices[1] * aabb_mesh->m_nVertexStride + aabb_mesh->m_nVertexOffset);
                vTriangle[1].m_fX = fScale * vVertex1.m_fX;
                vTriangle[1].m_fY = fScale * vVertex1.m_fY;
                vTriangle[1].m_fZ = fScale * vVertex1.m_fZ;
                Vector& vVertex2 = *(Vector*)(pVertices + face.m_anVertexIndices[2] * aabb_mesh->m_nVertexStride + aabb_mesh->m_nVertexOffset);
                vTriangle[2].m_fX = fScale * vVertex2.m_fX;
                vTriangle[2].m_fY = fScale * vVertex2.m_fY;
                vTriangle[2].m_fZ = fScale * vVertex2.m_fZ;
            }
            D3DRender::UnlockPool(aabb_mesh->m_pModel->AsModel()->m_nVertexPool);
            if (polyhit(vTriangle, 3, face.m_vNormal, face.m_fDistance, vStart, vEnd, &vEnd))
            {
                nHit = 1;
                aabb_hitinfo->ClearOutput();
                aabb_hitinfo->m_vOutputNormal = face.m_vNormal;
                aabb_hitinfo->m_nOutputMaterial = face.m_nSurfaceType;
                aabb_hitinfo->m_nOutputType = nFace;
                aabb_hitinfo->m_vOutputVector = vEnd;
                aabb_hitinfo->m_vOutputPosition = vEnd;
            }
            return nHit;
        }

        if (aabb_direction_heuristic & pNode->m_nSplitMask)
        {
            return HitCheckAABBnode(pNode->m_pLeftChild, vStart, vEnd, fScale) +
                   HitCheckAABBnode(pNode->m_pRightChild, vStart, vEnd, fScale);
        }
        else
        {
            return HitCheckAABBnode(pNode->m_pRightChild, vStart, vEnd, fScale) +
                   HitCheckAABBnode(pNode->m_pLeftChild, vStart, vEnd, fScale);
        }
    }
    else
    {
        countboxes++;
        if (fScale == 1.0f)
        {
            if (!BoxIntersect(vStart, vEnd, pNode->m_vMinimum, pNode->m_vMaximum))
            {
                return 0;
            }
        }
        else
        {
            if (!BoxIntersect(vStart, vEnd, pNode->m_vMinimum * fScale, pNode->m_vMaximum * fScale))
            {
                return 0;
            }
        }

        if (pNode->m_nFaceIndex >= aabb_mesh->m_lFaces.m_nCount)
        {
            return 0;
        }
        if (pNode->m_nFaceIndex != AABB::INTERNAL_NODE)
        {
            int nFace = pNode->m_nFaceIndex;
            int nHit = 0;
            MaxFace& face = aabb_mesh->m_lFaces[nFace];
            if (!aabb_hitinfo->MatchesMaterialRequirements(face.m_nSurfaceType))
            {
                return 0;
            }

            Vector vTriangle[3];
            if (fScale == 1.0f)
            {
                int nVertex0 = face.m_anVertexIndices[0];
                vTriangle[0] = aabb_mesh->m_lVertices[nVertex0];
                int nVertex1 = face.m_anVertexIndices[1];
                vTriangle[1] = aabb_mesh->m_lVertices[nVertex1];
                int nVertex2 = face.m_anVertexIndices[2];
                vTriangle[2] = aabb_mesh->m_lVertices[nVertex2];
            }
            else
            {
                int nVertex0 = face.m_anVertexIndices[0];
                vTriangle[0] = fScale * aabb_mesh->m_lVertices[nVertex0];
                int nVertex1 = face.m_anVertexIndices[1];
                vTriangle[1] = fScale * aabb_mesh->m_lVertices[nVertex1];
                int nVertex2 = face.m_anVertexIndices[2];
                vTriangle[2] = fScale * aabb_mesh->m_lVertices[nVertex2];
            }
            if (polyhit(vTriangle, 3, face.m_vNormal, face.m_fDistance, vStart, vEnd, &vEnd))
            {
                nHit = 1;
                aabb_hitinfo->ClearOutput();
                aabb_hitinfo->m_vOutputNormal = face.m_vNormal;
                aabb_hitinfo->m_nOutputMaterial = face.m_nSurfaceType;
                aabb_hitinfo->m_nOutputType = nFace;
                aabb_hitinfo->m_vOutputVector = vEnd;
                aabb_hitinfo->m_vOutputPosition = vEnd;
            }
            return nHit;
        }

        if (aabb_direction_heuristic & pNode->m_nSplitMask)
        {
            return HitCheckAABBnode(pNode->m_pLeftChild, vStart, vEnd, fScale) +
                   HitCheckAABBnode(pNode->m_pRightChild, vStart, vEnd, fScale);
        }
        else
        {
            return HitCheckAABBnode(pNode->m_pRightChild, vStart, vEnd, fScale) +
                   HitCheckAABBnode(pNode->m_pLeftChild, vStart, vEnd, fScale);
        }
    }
}

// PC 0x005A7D50
int PartAABB::HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit, CHitInfo* pInfo, float fScale)
{
    if (!pInfo->m_bHitEmitterBounds)
    {
        return 0;
    }

    aabb_direction_heuristic = 0;
    aabb_mesh = m_pMdlNode->AsMdlNodeAABB();
    aabb_hitinfo = pInfo;
    aabb_direction_heuristic |= (1 << (vStart.m_fX < vEnd.m_fX ? AABB::POSITIVE_X : AABB::NEGATIVE_X));
    aabb_direction_heuristic |= (1 << (vStart.m_fY < vEnd.m_fY ? AABB::POSITIVE_Y : AABB::NEGATIVE_Y));
    aabb_direction_heuristic |= (1 << (vStart.m_fZ < vEnd.m_fZ ? AABB::POSITIVE_Z : AABB::NEGATIVE_Z));
    int nHit = HitCheckAABBnode(m_pMdlNode->AsMdlNodeAABB()->m_pAABBTree, vStart, vEnd, fScale);
    if (nHit && pHit)
    {
        *pHit = vEnd;
    }
    return nHit;
}

// PC 0x005ADEC0
void PartAABB::GetTrianglesInCapsule(const Vector& vStart, const Vector& vEnd, float fRadius, List<int>& lstTriangles)
{
    aabb_direction_heuristic = 0;
    aabb_mesh = m_pMdlNode->AsMdlNodeAABB();
    aabb_direction_heuristic |= (1 << (vStart.m_fX < vEnd.m_fX ? AABB::POSITIVE_X : AABB::NEGATIVE_X));
    aabb_direction_heuristic |= (1 << (vStart.m_fY < vEnd.m_fY ? AABB::POSITIVE_Y : AABB::NEGATIVE_Y));
    aabb_direction_heuristic |= (1 << (vStart.m_fZ < vEnd.m_fZ ? AABB::POSITIVE_Z : AABB::NEGATIVE_Z));
    Vector vDirection = fastnormalize(vEnd - vStart);
    aabb_mesh->GetTrianglesInCapsule(aabb_mesh->m_pAABBTree, vStart, vEnd, vDirection, fRadius, lstTriangles);
}

// PC 0x005A7E40
CAurPart* Part::HitCheck(Vector vStart, Vector vEnd, Vector* pHit, CHitInfo* pInfo, float fScale)
{
    CAurPart* pHitPart = 0;
    fScale *= m_fScale;
    static Vector vTemp;
    float fXX, fYY, fZZ, fXY, fXZ, fWX, fYZ, fWY, fWZ;
    float fStartX = vStart.m_fX - fScale * m_vPosition.m_fX;
    float fStartY = vStart.m_fY - fScale * m_vPosition.m_fY;
    float fStartZ = vStart.m_fZ - fScale * m_vPosition.m_fZ;
    float fEndX = vEnd.m_fX - fScale * m_vPosition.m_fX;
    float fEndY = vEnd.m_fY - fScale * m_vPosition.m_fY;
    float fEndZ = vEnd.m_fZ - fScale * m_vPosition.m_fZ;
    const Quaternion& qOrientation = m_qOrientation;
    if (qOrientation.m_fW != 1.0f && qOrientation.m_fW != -1.0f)
    {
        fXX = qOrientation.m_fX * qOrientation.m_fX;
        fYY = qOrientation.m_fY * qOrientation.m_fY;
        fZZ = qOrientation.m_fZ * qOrientation.m_fZ;
        fXY = qOrientation.m_fX * qOrientation.m_fY;
        fXZ = qOrientation.m_fX * qOrientation.m_fZ;
        fWX = qOrientation.m_fW * qOrientation.m_fX;
        fYZ = qOrientation.m_fY * qOrientation.m_fZ;
        fWY = qOrientation.m_fW * qOrientation.m_fY;
        fWZ = qOrientation.m_fW * qOrientation.m_fZ;
        vStart.m_fX = fStartX + 2.0f * ((fXZ - fWY) * fStartZ - (fZZ + fYY) * fStartX + (fWZ + fXY) * fStartY);
        vEnd.m_fX = fEndX + 2.0f * ((fXZ - fWY) * fEndZ - (fZZ + fYY) * fEndX + (fWZ + fXY) * fEndY);
        vStart.m_fY = fStartY + 2.0f * ((fXY - fWZ) * fStartX - (fZZ + fXX) * fStartY + (fYZ + fWX) * fStartZ);
        vEnd.m_fY = fEndY + 2.0f * ((fXY - fWZ) * fEndX - (fZZ + fXX) * fEndY + (fYZ + fWX) * fEndZ);
        vStart.m_fZ = fStartZ + 2.0f * ((fWY + fXZ) * fStartX + (fYZ - fWX) * fStartY - (fYY + fXX) * fStartZ);
        vEnd.m_fZ = fEndZ + 2.0f * ((fWY + fXZ) * fEndX + (fYZ - fWX) * fEndY - (fYY + fXX) * fEndZ);
    }
    else
    {
        vStart.m_fX = fStartX;
        vStart.m_fY = fStartY;
        vStart.m_fZ = fStartZ;
        vEnd.m_fX = fEndX;
        vEnd.m_fY = fEndY;
        vEnd.m_fZ = fEndZ;
    }

    int nHit = HitCheckGeom(vStart, vEnd, &vEnd, pInfo, fScale);
    if (nHit && (!pInfo->m_nResult || nHit != HIT_GEOM_EXCLUDED))
    {
        pHitPart = this;
        if (m_pMdlNode->m_pModel)
        {
            hitpartname = Name();
            pInfo->m_sOutputPartName = Name();
        }
        else
        {
            hitpartname = "";
            pInfo->m_sOutputPartName = "";
        }
    }

    CAurPart* pChildHit;
    if (m_lstChildren.m_nCount > 1)
    {
        _mm_prefetch((const char*)&m_lstChildren[1]->m_vPosition, _MM_HINT_T0);
    }
    if (m_lstChildren.m_nCount > 2)
    {
        for (int i = 0; i < m_lstChildren.m_nCount - 2; i++)
        {
            _mm_prefetch((const char*)&m_lstChildren[i + 2]->m_vPosition, _MM_HINT_T0);
            pChildHit = m_lstChildren[i]->HitCheck(vStart, vEnd, &vEnd, pInfo, fScale);
            if (pChildHit)
            {
                pHitPart = pChildHit;
            }
        }
        pChildHit = m_lstChildren[m_lstChildren.m_nCount - 2]->HitCheck(vStart, vEnd, &vEnd, pInfo, fScale);
        if (pChildHit)
        {
            pHitPart = pChildHit;
        }
        pChildHit = m_lstChildren[m_lstChildren.m_nCount - 1]->HitCheck(vStart, vEnd, &vEnd, pInfo, fScale);
        if (pChildHit)
        {
            pHitPart = pChildHit;
        }
    }
    else
    {
        for (int i = 0; i < m_lstChildren.m_nCount; i++)
        {
            pChildHit = m_lstChildren[i]->HitCheck(vStart, vEnd, &vEnd, pInfo, fScale);
            if (pChildHit)
            {
                pHitPart = pChildHit;
            }
        }
    }

    if (pHitPart)
    {
        if (qOrientation.m_fW != 1.0f && qOrientation.m_fW != -1.0f)
        {
            vTemp.m_fX = 2.0f * ((fXY - fWZ) * vEnd.m_fY - (fZZ + fYY) * vEnd.m_fX + (fWY + fXZ) * vEnd.m_fZ) + fScale * m_vPosition.m_fX + vEnd.m_fX;
            vTemp.m_fY = 2.0f * ((fWZ + fXY) * vEnd.m_fX - (fZZ + fXX) * vEnd.m_fY + (fYZ - fWX) * vEnd.m_fZ) + fScale * m_vPosition.m_fY + vEnd.m_fY;
            vTemp.m_fZ = 2.0f * ((fYZ + fWX) * vEnd.m_fY + (fXZ - fWY) * vEnd.m_fX - (fYY + fXX) * vEnd.m_fZ) + fScale * m_vPosition.m_fZ + vEnd.m_fZ;
            if (pInfo)
            {
                float fNormalX = pInfo->m_vOutputNormal.m_fX;
                float fNormalY = pInfo->m_vOutputNormal.m_fY;
                float fNormalZ = pInfo->m_vOutputNormal.m_fZ;
                pInfo->m_vOutputNormal.m_fX = fNormalX + 2.0f * ((fXY - fWZ) * fNormalY - (fZZ + fYY) * fNormalX + (fWY + fXZ) * fNormalZ);
                pInfo->m_vOutputNormal.m_fY = fNormalY + 2.0f * ((fWZ + fXY) * fNormalX - (fZZ + fXX) * fNormalY + (fYZ - fWX) * fNormalZ);
                pInfo->m_vOutputNormal.m_fZ = fNormalZ + 2.0f * ((fYZ + fWX) * fNormalY + (fXZ - fWY) * fNormalX - (fYY + fXX) * fNormalZ);
                pInfo->m_vOutputPosition = vTemp;
            }
        }
        else
        {
            vTemp.m_fX = fScale * m_vPosition.m_fX + vEnd.m_fX;
            vTemp.m_fY = fScale * m_vPosition.m_fY + vEnd.m_fY;
            vTemp.m_fZ = fScale * m_vPosition.m_fZ + vEnd.m_fZ;
            if (pInfo)
            {
                pInfo->m_vOutputPosition = vTemp;
            }
        }
        if (pHit)
        {
            *pHit = vTemp;
        }
    }
    return pHitPart;
}

// PC 0x0059F700
void Gob::GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    GetMinimumBoundingBox();
    vMinimum = m_vBoundingBoxMinimum;
    vMaximum = m_vBoundingBoxMaximum;
}

// PC 0x005A84F0
void Part::GetMinimumSphere(Vector& vPosition, float& fRadius)
{
    Vector vCenter(0.0f, 0.0f, 0.0f);
    float fSphereRadius = 0.0f;
    PartEmitter* pEmitter = AsPartEmitter();
    if (pEmitter && m_pAurObject->m_pModel->m_Classification.m_bEmitterBounds)
    {
        fSphereRadius = pEmitter->m_fRadius;
    }

    if (m_bIncludeChildBounds)
    {
        for (int i = 0; i < m_lstChildren.m_nCount; i++)
        {
            Vector vChildCenter(0.0f, 0.0f, 0.0f);
            float fChildRadius = 0.0f;
            m_lstChildren[i]->GetMinimumSphere(vChildCenter, fChildRadius);
            vChildCenter = m_lstChildren[i]->m_qOrientation * vChildCenter + m_lstChildren[i]->m_vPosition;

            float fLargeRadius = fSphereRadius < fChildRadius ? fChildRadius : fSphereRadius;
            float fSmallRadius = fSphereRadius < fChildRadius ? fSphereRadius : fChildRadius;
            Vector& vLargeCenter = fSphereRadius < fChildRadius ? vChildCenter : vCenter;
            float fDistance = magnitude(vCenter - vChildCenter);
            if (fDistance + fSmallRadius <= fLargeRadius || fDistance == 0.0f)
            {
                fSphereRadius = fLargeRadius;
                vCenter = vLargeCenter;
            }
            else
            {
                float fRadiusRatio = fSphereRadius / fDistance;
                float fChildRatio = -fChildRadius / fDistance;
                float fBlend = (fChildRatio + fRadiusRatio + 1.0f) * 0.5f;
                fSphereRadius = (fRadiusRatio + 1.0f - fBlend) * fDistance;
                vCenter = (vCenter - vChildCenter) * fBlend + vChildCenter;
            }
        }
    }
    vPosition = vCenter;
    fRadius = fSphereRadius;
}
// PC 0x005A8880
void PartTriMesh::GetMinimumSphere(Vector& vPosition, float& fRadius)
{
    Part::GetMinimumSphere(vPosition, fRadius);

    MdlNodeTriMesh* pNode = m_pMdlNode->AsMdlNodeTriMesh();
    float fMeshRadius = pNode->m_fSphereRadius;
    Vector vMeshCenter = pNode->m_vSphereCenter;
    float fLargeRadius = fMeshRadius < fRadius ? fRadius : fMeshRadius;
    float fSmallRadius = fMeshRadius < fRadius ? fMeshRadius : fRadius;
    Vector& vLargeCenter = fMeshRadius < fRadius ? vPosition : vMeshCenter;
    float fDistance = magnitude(vMeshCenter - vPosition);
    if (fDistance + fSmallRadius <= fLargeRadius || fDistance == 0.0f)
    {
        fRadius = fLargeRadius;
        vPosition = vLargeCenter;
    }
    else
    {
        float fMeshRatio = fMeshRadius / fDistance;
        float fRadiusRatio = -fRadius / fDistance;
        float fBlend = (fRadiusRatio + fMeshRatio + 1.0f) * 0.5f;
        fRadius = (fMeshRatio + 1.0f - fBlend) * fDistance;
        vPosition = (vMeshCenter - vPosition) * fBlend + vPosition;
    }
}

#define BOUNDING_BOX_STACK_SIZE 50
#define BOUNDING_BOX_STACK_ALIGNMENT 64

// What Part::GetBoundsThisPart returns.
#define PART_BOUNDS_BOX 2
#define PART_BOUNDS_SPHERE 3

// PC 0x0059F750
void Gob::GetLooseBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    if (m_pRootPart == NULL)
    {
        vMinimum = Vector(0.0f, 0.0f, 0.0f);
        vMaximum = vMinimum;
        return;
    }

    if (GetObjectFlags(GOB_FLAG_LOOSE_BOUNDING_BOX) || m_qLooseBoundingBoxOrientation != m_qOrientation)
    {
        Part* pRoot = m_pRootPart;
        Vector vPartMinimum;
        Vector vPartMaximum;
        Vector vLocalMinimum;
        Vector vLocalMaximum;
        Quaternion qOrientation;
        Vector vPosition;
        Matrix matrix;
        char acStack[(BOUNDING_BOX_STACK_SIZE + 2) * sizeof(PartTransform)];
        int nStackSize = BOUNDING_BOX_STACK_SIZE;
        char* pAllocated = 0;
        PartTransform* pStack = (PartTransform*)(((unsigned long)acStack + BOUNDING_BOX_STACK_ALIGNMENT) & ~(BOUNDING_BOX_STACK_ALIGNMENT - 1));
        int nParts;
        MdlNode* pNode = pRoot->m_pMdlNode;
        if (pNode->IsMdlNodeGob())
        {
            nParts = 1;
            pStack[0].m_qOrientation = m_qOrientation;
            pStack[0].m_vPosition = m_vPosition;
        }
        else
        {
            nParts = 1;
            Vector vPosition = m_qOrientation * pRoot->m_vPosition + m_vPosition;
            const Quaternion& qRootOrientation = pRoot->m_qOrientation;
            pStack[0].m_qOrientation = m_qOrientation * qRootOrientation;
            pStack[0].m_vPosition = vPosition;
        }
        pStack[0].m_pPart = pRoot;
        vMinimum = Vector(1e20f, 1e20f, 1e20f);
        vMaximum = Vector(-1e20f, -1e20f, -1e20f);
        do
        {
            --nParts;
            Part* pPart = pStack[nParts].m_pPart;
            if (!pPart->m_bIncludeChildBounds)
            {
                pPart->AsPartCollision();
                continue;
            }

            vPosition = pStack[nParts].m_vPosition;
            qOrientation = pStack[nParts].m_qOrientation;
            matrix = qOrientation.getmatrix();
            float fRadius;
            int nBounds = pPart->GetBoundsThisPart(vPartMinimum, vPartMaximum, fRadius, AURORA_BOUNDS_RENDERABLE);
            if (nBounds != 0)
            {
                if (pPart->GetBoundsReferenceFrame() == 0)
                {
                    switch (nBounds)
                    {
                    case PART_BOUNDS_BOX:
                    {
                        float fX = vPartMaximum.m_fX - vPartMinimum.m_fX;
                        float fY = vPartMaximum.m_fY - vPartMinimum.m_fY;
                        float fZ = vPartMaximum.m_fZ - vPartMinimum.m_fZ;
                        Vector vSize(fX, fY, fZ);
                        float fSizeSquared = vSize.m_fX * vSize.m_fX + vSize.m_fZ * vSize.m_fZ + vSize.m_fY * vSize.m_fY;
                        if (fSizeSquared > LOOSE_BOX_MIN_SIZE_SQUARED)
                        {
                            GetRotatedAABB(matrix, vPartMinimum, vPartMaximum, vLocalMinimum, vLocalMaximum);
                        }
                        else
                        {
                            float fSize = sqrtf(fSizeSquared);
                            fRadius = fSize * 0.5f;
                            vLocalMinimum = (vPartMinimum + vPartMaximum) / 2.0f - Vector(fRadius, fRadius, fRadius);
                            vLocalMaximum = vLocalMinimum + Vector(fSize, fSize, fSize);
                        }
                        vLocalMinimum += vPosition;
                        vLocalMaximum += vPosition;
                        vMinimum = VectorMin(vMinimum, vLocalMinimum);
                        vMaximum = VectorMax(vMaximum, vLocalMaximum);
                        break;
                    }
                    case PART_BOUNDS_SPHERE:
                        vPartMinimum = vPosition + matrix * vPartMinimum;
                        vLocalMinimum = vPartMinimum - Vector(fRadius, fRadius, fRadius);
                        vLocalMaximum = vPartMinimum + Vector(fRadius, fRadius, fRadius);
                        vMinimum = VectorMin(vMinimum, vLocalMinimum);
                        vMaximum = VectorMax(vMaximum, vLocalMaximum);
                        break;
                    }
                }
                else
                {
                    switch (nBounds)
                    {
                    case PART_BOUNDS_BOX:
                        vMinimum = VectorMin(vMinimum, vPartMinimum);
                        vMaximum = VectorMax(vMaximum, vPartMaximum);
                        break;
                    case PART_BOUNDS_SPHERE:
                        vLocalMinimum = vPartMinimum - Vector(fRadius, fRadius, fRadius);
                        vLocalMaximum = vPartMinimum + Vector(fRadius, fRadius, fRadius);
                        vMinimum = VectorMin(vMinimum, vLocalMinimum);
                        vMaximum = VectorMax(vMaximum, vLocalMaximum);
                        break;
                    }
                }
            }

            if (pPart->m_lstChildren.m_nCount + nParts > nStackSize)
            {
                nStackSize = 2 * (pPart->m_lstChildren.m_nCount + nParts);
                char* pMemory = new char[(nStackSize + 2) * sizeof(PartTransform)];
                PartTransform* pNewStack = (PartTransform*)(((unsigned long)pMemory + BOUNDING_BOX_STACK_ALIGNMENT) & ~(BOUNDING_BOX_STACK_ALIGNMENT - 1));
                memcpy(pNewStack, pStack, nParts * sizeof(PartTransform));
                delete pAllocated;
                pAllocated = pMemory;
                pStack = pNewStack;
            }
            for (int nChild = 0; nChild < pPart->m_lstChildren.m_nCount; ++nChild)
            {
                Part* pChild = pPart->m_lstChildren.m_pList[nChild];
                PartTransform* pTransform = &pStack[nParts++];
                Vector vChildPosition;
                vChildPosition = vPosition + matrix * pChild->m_vPosition;
                const Quaternion& qChildOrientation = pChild->m_qOrientation;
                pTransform->m_qOrientation = qOrientation * qChildOrientation;
                pTransform->m_vPosition = vChildPosition;
                pTransform->m_pPart = pChild;
            }
        } while (nParts != 0);

        if (vMaximum.m_fX < vMinimum.m_fX)
        {
            vMinimum = m_vPosition;
            vMaximum = vMinimum;
        }
        m_vLooseBoundingBoxMinimum = vMinimum - m_vPosition;
        m_vLooseBoundingBoxMaximum = vMaximum - m_vPosition;
        m_vLooseBoundingBoxMinimum *= m_fScale;
        m_vLooseBoundingBoxMaximum *= m_fScale;
        m_qLooseBoundingBoxOrientation = m_qOrientation;
        ClearObjectFlags(GOB_FLAG_LOOSE_BOUNDING_BOX);
        delete pAllocated;
    }
    vMinimum = Vector(m_vLooseBoundingBoxMinimum.m_fX + m_vPosition.m_fX, m_vLooseBoundingBoxMinimum.m_fY + m_vPosition.m_fY, m_vLooseBoundingBoxMinimum.m_fZ + m_vPosition.m_fZ);
    vMaximum = Vector(m_vLooseBoundingBoxMaximum.m_fX + m_vPosition.m_fX, m_vLooseBoundingBoxMaximum.m_fY + m_vPosition.m_fY, m_vLooseBoundingBoxMaximum.m_fZ + m_vPosition.m_fZ);
}

// PC 0x005A04B0
void Gob::GetLooseBoundingSphere(Vector& vPosition, float& fRadius)
{
    vPosition = m_vPosition + (m_vLooseBoundingBoxMinimum + m_vLooseBoundingBoxMaximum) / 2.0f;
    fRadius = magnitude(m_vLooseBoundingBoxMaximum - m_vLooseBoundingBoxMinimum);
}

// PC 0x005A0580
int PartEmitter::GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius,
                                   AuroraBoundsType nType)
{
    vMinimum = Vector(0.0f, 0.0f, 0.0f);
    fRadius = m_fRadius;
    return 3;
}
// PC 0x005A05D0
int PartTriMesh::GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius,
                                   AuroraBoundsType nType)
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    if (equal(pNode->m_vMinimum, pNode->m_vBMax) || m_fAlpha < 0.001)
    {
        return 0;
    }
    vMinimum = pNode->m_vMinimum;
    vMaximum = pNode->m_vBMax;
    return 2;
}
// PC 0x005A0640
int PartSkin::GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius,
                                AuroraBoundsType nType)
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    if (equal(pNode->m_vMinimum, pNode->m_vBMax) || m_fAlpha < 0.001)
    {
        return 0;
    }
    float fLength = magnitude(pNode->m_vBMax - pNode->m_vMinimum);
    vMinimum = (pNode->m_vMinimum + pNode->m_vBMax) / 2.0f;
    fLength *= 0.5f;
    fRadius = fLength * 1.15f;
    return 3;
}

int PartCloth::GetBoundsReferenceFrame()
{
    return 1;
}
extern const int clothdynamicbbox;
// PC 0x005A0720
int PartCloth::GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius,
                                 AuroraBoundsType nType)
{
    if (m_fAlpha < 0.001)
    {
        return 0;
    }
    if (clothdynamicbbox && !equal(m_vMinimum, m_vMaximum))
    {
        vMinimum = m_vMinimum;
        vMaximum = m_vMaximum;
        return 2;
    }
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pMdlNode;
    Quaternion qOrientation;
    GetWorld(vMinimum, qOrientation);
    fRadius = pNode->m_fSphereRadius;
    return 3;
}

int PartCollision::GetBoundsReferenceFrame()
{
    return 0;
}
// PC 0x005A07F0
int Gob::ReplaceTexture(char* sOld, char* sNew)
{
    return ReplaceAllTextures(sNew);
}

// PC 0x005ADFB0
static void findallmaterials(Part* pPart, List<CBaseMaterial*>& lMaterials)
{
    CBaseMaterial* pNodeMaterial = 0;
    PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
    if (pTriMesh)
    {
        CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial;
        if (pTriMesh->m_pMdlNode->IsMdlNodeTriMesh())
            pNodeMaterial = ((MdlNodeTriMesh*)pTriMesh->m_pMdlNode)->m_pNodeMaterial;
        if (pMaterial)
        {
            lMaterials.AddUnique(pMaterial);
        }
        else if (pNodeMaterial)
        {
            pMaterial = new CBaseMaterial();
            pMaterial->Copy(pNodeMaterial);
            pTriMesh->m_pLocalMaterial = pMaterial;
            pMaterial->m_nRefCount++;
            lMaterials.AddUnique(pMaterial);
        }
    }
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        findallmaterials(pPart->m_lstChildren[i], lMaterials);
}
// PC 0x005AE3A0
static void findalldanglybones(Part* pPart, List<PartDanglyBone*>& lDanglyBones, bool bAll)
{
    PartDanglyBone* pDanglyBone = pPart->AsPartDanglyBone();
    if (pDanglyBone != NULL)
    {
        if (bAll || pDanglyBone->m_pParent == NULL || pDanglyBone->m_pParent->AsPartDanglyBone() == NULL)
        {
            lDanglyBones.Add(pDanglyBone);
        }
    }
    for (int i = 0; i < pPart->m_lstChildren.GetSize(); i++)
    {
        Part* pChild = pPart->m_lstChildren[i];
        findalldanglybones(pChild, lDanglyBones, bAll);
    }
}

// PC 0x005AE710
static void findallclothparts(Part* pPart, List<PartCloth*>& lCloths)
{
    PartCloth* pCloth = pPart->AsPartCloth();
    if (pCloth)
        lCloths.Add(pCloth);
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        findallclothparts(pPart->m_lstChildren[i], lCloths);
}

// PC 0x005AEAA0
static void findallcollisionparts(Part* pPart, List<PartCollision*>& lCollisions)
{
    PartCollision* pCollision = pPart->AsPartCollision();
    if (pCollision)
        lCollisions.Add(pCollision);
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        findallcollisionparts(pPart->m_lstChildren[i], lCollisions);
}

// PC 0x005AEE30
static void findalltrimeshparts(Part* pPart, List<PartTriMesh*>& lParts)
{
    PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
    if (pTriMesh)
        lParts.Add(pTriMesh);
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        findalltrimeshparts(pPart->m_lstChildren[i], lParts);
}

// PC 0x005AF1C0
int Gob::ReplaceAllTextures(char* sNew)
{
    List<CBaseMaterial*> lMaterials;
    findallmaterials(m_pRootPart, lMaterials);
    for (int i = 0; i < lMaterials.m_nCount; i++)
    {
        lMaterials[i]->ReplaceTexture0(sNew);
    }
    return 0;
}

// PC 0x005AF260
int Gob::RestoreTexture()
{
    List<PartTriMesh*> lParts;
    findalltrimeshparts(m_pRootPart, lParts);
    for (int i = 0; i < lParts.m_nCount; i++)
    {
        PartTriMesh* pPart = lParts[i];
        MdlNodeTriMesh* pNode = pPart->m_pMdlNode->AsMdlNodeTriMesh();
        if (pPart->m_pLocalMaterial)
        {
            pPart->m_pLocalMaterial->ReplaceTexture0(pNode->m_pNodeMaterial->m_asTextures[0]);
        }
    }
    return 1;
}

void MdlNodeLight::BinaryInternalDestructor()
{
    for (int i = 0; i < m_lstTextures.m_nCount; i++)
    {
        AurTextureRelease(m_lstTextures[i]);
        m_lstTextures[i] = NULL;
    }
}

// PC 0x005A8A10
int PartSetCanDownSample(Part* pPart, char bCanDownSample)
{
    int nChanged = 0;
    PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
    MdlNodeTriMesh* pMesh = pPart->m_pMdlNode->AsMdlNodeTriMesh();
    if (pTriMesh != NULL && pMesh != NULL)
    {
        CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial ? pTriMesh->m_pLocalMaterial : pMesh->m_pNodeMaterial;
        if (pMaterial != NULL && pMaterial->m_pTexture0 != NULL && !pMaterial->m_pTexture0->IsNull())
        {
            pMaterial->SetDownSampling(bCanDownSample, 0);
            nChanged = 1;
        }
    }
    int i = 0;
    while (i < pPart->m_lstChildren.m_nCount)
    {
        nChanged += PartSetCanDownSample(pPart->m_lstChildren[i], bCanDownSample);
        i++;
    }
    return nChanged;
}
char* rt(char* sArguments)
{
    char sName[32];
    char sTexture[32];

    sscanf(sArguments, "%s %s", sName, sTexture);
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "No gob by that name!";
    }
    pGob->ReplaceAllTextures(sTexture);
    return "Replaced the texture";
}

// PC 0x005A8E80
int Gob::SetCanDownSample(char bCanDownSample)
{
    if (m_bCanDownSample == bCanDownSample)
    {
        return 0;
    }
    m_bCanDownSample = bCanDownSample;
    return PartSetCanDownSample(m_pRootPart, bCanDownSample);
}

// PC 0x005B2BE0
void GetAllNamedTextures(Part* pPart, List<CAurTexture*>& lTextures, char* sName)
{
    PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
    if (pTriMesh)
    {
        MdlNodeTriMesh* pNode = pTriMesh->m_pMdlNode->AsMdlNodeTriMesh();
        CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial ? pTriMesh->m_pLocalMaterial : pNode->m_pNodeMaterial;
        if (pMaterial)
        {
            if (!pMaterial->m_pTexture0->IsNull())
            {
                if (stricmp(pMaterial->m_pTexture0->GetName(), sName) == 0)
                    lTextures.AddUnique(pMaterial->m_pTexture0);
            }
        }
    }
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        GetAllNamedTextures(pPart->m_lstChildren[i], lTextures, sName);
}
// PC 0x005B2F60
int Gob::SetTextureAttributes(char* sTexture, char* sAttributes)
{
    List<CAurTexture*> lTextures;
    GetAllNamedTextures(m_pRootPart, lTextures, sTexture);
    if (lTextures.m_nCount > 0)
    {
        for (int i = 0; i < lTextures.m_nCount; i++)
        {
            AurTextureSetAttributes(lTextures[i], sAttributes);
        }
        return 1;
    }
    return 0;
}

// PC 0x005AF310
int Gob::SetEnvironmentMap(char* sName)
{
    bool bClear = false;
    if (!sName || !sName[0] || stricmp(sName, "NULL"))
        bClear = true;
    CAurTexture* pTexture = 0;
    if (!bClear)
    {
        pTexture = AurTextureGet(sName);
        if (!pTexture)
            return 0;
        if (pTexture->IsInvalid())
        {
            AurTextureRelease(pTexture);
            return 0;
        }
    }

    if (m_pEnvironmentMap)
    {
        AurTextureRelease(m_pEnvironmentMap);
        m_pEnvironmentMap = NULL;
    }
    m_pEnvironmentMap = pTexture;
    if (pTexture)
    {
        List<CBaseMaterial*> lMaterials;
        findallmaterials(m_pRootPart, lMaterials);
        for (int i = 0; i < lMaterials.m_nCount; i++)
            lMaterials[i]->m_pTexture0->SetIsEnvironmentMapped(true);
    }
    return 1;
}

// PC 0x005A0800
Vector Gob::SetPosition(Vector vPosition)
{
    m_vPosition = vPosition;
    return vPosition;
}
// PC 0x005A0830
Quaternion Gob::SetOrientation(Quaternion qOrientation)
{
    m_qOrientation = qOrientation;
    return qOrientation;
}

// PC 0x005A8EB0
Vector Gob::SetPositionFar(Vector vPosition)
{
    Vector vOffset;
    vOffset = vPosition - m_vPosition;
    for (int i = 0; i < m_lstCloths.m_nCount; i++)
    {
        if (m_lstCloths[i]->m_bWorldSpace)
        {
            m_lstCloths[i]->Translate(vOffset);
        }
    }
    for (int j = 0; j < m_lstWeaponTrails.m_nCount; j++)
    {
        PartWeaponTrail* pTrail = m_lstWeaponTrails[j]->AsPartWeaponTrail();
        if (pTrail)
        {
            pTrail->ClearPoses();
        }
    }
    m_vPosition = vPosition;
    m_vPreviousPosition = vPosition;
    return vPosition;
}
// PC 0x005A8F90
Quaternion Gob::SetOrientationFar(Quaternion qOrientation)
{
    Vector vPosition;
    Quaternion qWorld;
    for (int i = 0; i < m_lstCloths.m_nCount; i++)
    {
        if (m_lstCloths[i]->m_bWorldSpace)
        {
            m_lstCloths[i]->Part::GetWorld(vPosition, qWorld);
            m_lstCloths[i]->MoveToPartSpace(vPosition, qWorld);
        }
    }
    m_qOrientation = qOrientation;
    for (int j = 0; j < m_lstCloths.m_nCount; j++)
    {
        if (m_lstCloths[j]->m_bWorldSpace)
        {
            m_lstCloths[j]->Part::GetWorld(vPosition, qWorld);
            m_lstCloths[j]->MoveToWorldSpace(vPosition, qWorld);
        }
    }
    return m_qOrientation;
}

// PC 0x005A0870
CAurBehavior* Gob::GetBehavior(int nIndex)
{
    if (nIndex == -1 || (m_pBehavior && m_pBehavior->GetType() == nIndex))
    {
        return m_pBehavior;
    }
    return NULL;
}
// PC 0x005A08B0
CAurObject* Gob::HitCheckHack(Vector vStart, Vector vEnd, Vector* pHit)
{
    return HitCheck(vStart, vEnd, pHit, NULL);
}
// PC 0x005A0900
char* Gob::GetModelName()
{
    if (m_pModel == NULL)
        return NULL;
    return m_pModel->m_sName;
}
// PC 0x005A0910
void Gob::SetBehavior(CAurBehavior* pBehavior, bool bDelete)
{
    if (m_bDeleteBehavior)
    {
        if (m_pBehavior)
        {
            delete m_pBehavior;
        }
    }
    if (pBehavior)
    {
        m_pBehavior = pBehavior;
        m_bDeleteBehavior = bDelete;
    }
    else
    {
        m_pBehavior = NULL;
        m_bDeleteBehavior = 0;
    }
}
// PC 0x005A0960
CAurBehavior* Gob::AttachToObject(CAurObject* pObject, char* sPart, int nFlags, int nType)
{
    CAurPart* pPart;
    CAurBehavior* pBehavior = 0;
    if (pObject && (pPart = ((Gob*)pObject)->GetPart(sPart)))
    {
        pBehavior = AttachToPart(pObject, pPart, nFlags, nType);
    }
    else
    {
        SetBehavior(NULL, true);
    }
    return pBehavior;
}

// PC 0x005AF430
CAurBehavior* Gob::AttachToPart(CAurObject* pObject, CAurPart* pPart, int nFlags, int nPropagateFlags)
{
    Vector vPosition(0.0f, 0.0f, 0.0f);
    Quaternion qOrientation;
    pPart->GetWorld(vPosition, qOrientation);
    SetOrientationFar(qOrientation);
    SetPositionFar(vPosition);

    CAurBehavior* pBehavior;
    switch (nFlags)
    {
    case ATTACH_NORMAL:
        pBehavior = new CAurBehaviorAttach(this, pObject, pPart, nPropagateFlags);
        break;
    case ATTACH_TRANSLATE:
        pBehavior = new CAurBehaviorAttachTranslate(this, pObject, pPart, nPropagateFlags);
        break;
    case ATTACH_ROTATE:
        pBehavior = new CAurBehaviorAttachRotate(this, pObject, pPart, nPropagateFlags);
        break;
    case ATTACH_NO_ORIENTATION:
        pBehavior = new CAurBehaviorAttachNoOrientation(this, pObject, pPart, nPropagateFlags);
        break;
    default:
        return NULL;
    }

    SetBehavior(pBehavior, true);
    SetScene(((Gob*)pObject)->m_pScene, ((Gob*)pObject)->GetSceneBucket(), nPropagateFlags);
    if (nPropagateFlags & CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED)
    {
        SetAnimationSpeed(pObject->GetAnimationSpeed());
        SetBaseAnimationSpeed(pObject->GetBaseAnimationSpeed(), true);
    }
    if (nPropagateFlags & CAurBehaviorAttach::PROPAGATE_MOD_ALPHA)
    {
        SetModAlpha(pObject->GetModAlpha());
    }
    return pBehavior;
}
char* EditCloth(char* sArguments)
{
    char sObject[64];
    char sPart[64];
    char sProperty[64];
    char sValue1[64];
    char sValue2[64];
    char sValue3[64];
    Part* pPart = NULL;
    float fX;
    float fY;
    float fZ;
    int nAccuracy;

    if (sscanf(sArguments, "%s%s%s%s%s%s", sObject, sPart, sProperty, sValue1, sValue2, sValue3) < 4)
    {
        return "incorrect parameters  usage: EditCloth GobName PartName PropertyName Value\n";
    }
    Gob* pGob = FindGob(sObject);
    if (pGob != NULL)
    {
        pPart = pGob->GetPart(sPart);
        if (pPart == NULL)
        {
            return "Part not found on object.\n";
        }
    }
    else
    {
        Scene* pScene = FindScene("mainscene");
        if (pScene == NULL)
        {
            pScene = FindScene("scene");
        }
        CAurRoom* pRoom = pScene->FindRoom(sObject);
        if (pRoom == NULL)
        {
            return "Object not found.\n";
        }
        bool bFound = false;
        for (int i = 0; i < pRoom->m_lstTriMeshes.m_nCount && !bFound; i++)
        {
            pPart = pRoom->m_lstTriMeshes[i];
            if (stricmp(sPart, pPart->Name()) == 0)
            {
                bFound = true;
            }
        }
        if (!bFound)
        {
            return "Part not found in room.\n";
        }
    }

    PartCloth* pCloth = pPart->AsPartCloth();
    if (pCloth == NULL)
    {
        return "Part is not a cloth.\n";
    }
    MdlNodeCloth* pNode = pCloth->m_pMdlNode->AsMdlNodeCloth();

    if (stricmp(sProperty, "friction") == 0)
    {
        if (sscanf(sValue1, "%f", &fX) == 0)
        {
            return "Invalid parameter for property 'friction'.\n";
        }
        pNode->m_fFriction = fX;
    }
    else if (stricmp(sProperty, "accuracy") == 0)
    {
        if (sscanf(sValue1, "%d", &nAccuracy) == 0)
        {
            return "Invalid parameter for property 'accuracy'.\n";
        }
        pNode->m_nAccuracy = nAccuracy;
    }
    else if (stricmp(sProperty, "gravity") == 0)
    {
        if (sscanf(sValue1, "%f", &fX) == 0)
        {
            return "Invalid parameter for property 'gravity' (x).\n";
        }
        if (sscanf(sValue2, "%f", &fY) == 0)
        {
            return "Invalid parameter for property 'gravity' (y).\n";
        }
        if (sscanf(sValue3, "%f", &fZ) == 0)
        {
            return "Invalid parameter for property 'gravity' (z).\n";
        }
        pNode->m_vGravity = Vector(fX, fY, fZ);
    }
    return "SUCCESS\n";
}

// PC 0x005AF6A0
void Gob::ProcessClothHookups()
{
    for (int i = 0; i < m_lstCloths.m_nCount; i++)
    {
        PartCloth* pCloth = m_lstCloths[i];
        MdlNodeCloth* pNode = pCloth->m_pMdlNode->AsMdlNodeCloth();
        if (!pNode)
            return;
        int j;
        for (j = 0; j < pNode->m_lCollisionVolumes.m_nCount; j++)
        {
            char* sName = pNode->m_lCollisionVolumes[j].m_sName;
            Part* pPart = FindPart(m_pRootPart, sName);
            PartCollision* pCollision = 0;
            if (pPart)
                pCollision = pPart->AsPartCollision();
            if (!pCollision)
            {
                char sBuffer[256];
                safesprintf(sBuffer, 256, "Couldn't find PartCollision %s, referenced by cloth %s.", sName, pNode->TranslateNodeName());
            }
            else
            {
                pCloth->m_lColliders.Add(pCollision);
            }
        }
        for (j = 0; j < pNode->m_lAttachments.m_nCount; j++)
        {
            MdlNodeCloth::tmpHardConstraint& attachment = pNode->m_lAttachments[j];
            Part* pPart = FindPart(m_pRootPart, attachment.m_sPart);
            if (!pPart)
            {
                char sBuffer[256];
                safesprintf(sBuffer, 256, "Couldn't find PartCollision %s, referenced by cloth %s.", attachment.m_sPart, pNode->TranslateNodeName());
            }
            PartCloth::HardConstraint constraint;
            constraint.m_pPart = pPart;
            constraint.m_nVertex = attachment.m_nVertex;
            constraint.m_vPosition = attachment.m_vPosition;
            pCloth->m_lHardConstraints.Add(constraint);
        }
    }
}
// PC 0x005AF970
void Gob::ProcessDanglyBones()
{
    List<PartDanglyBone*> lDanglyBones;
    if (m_pRootPart)
        findalldanglybones(m_pRootPart, lDanglyBones, true);
    for (int i = 0; i < lDanglyBones.m_nCount; i++)
    {
        PartDanglyBone* pDanglyBone = lDanglyBones[i];
        MdlNodeDanglyBone* pNode = pDanglyBone->m_pMdlNode->AsMdlNodeDanglyBone();
        if (!pNode)
            return;
        for (int j = 0; j < pNode->m_lCollisionVolumes.m_nCount; j++)
        {
            char* sName = pNode->m_lCollisionVolumes[j].m_sName;
            Part* pPart = FindPart(m_pRootPart, sName);
            PartCollision* pCollision = 0;
            if (!pPart || (pCollision = pPart->AsPartCollision()) == 0)
            {
                char sBuffer[256];
                safesprintf(sBuffer, 256, "Couldn't find PartCollision %s, referenced by cloth %s.", sName, pNode->TranslateNodeName());
            }
            pDanglyBone->m_lColliders.Add(pCollision);
        }
    }
}

// PC 0x005A09C0
void Gob::SetScene(Scene* pScene, int nBucket, int nFlags)
{
    if (m_pScene != pScene)
    {
        if (m_pScene)
        {
            m_pScene->ChildRemove(this);
        }

        m_pScene = pScene;
        if (pScene)
        {
            pScene->ChildAdd(this, nBucket, nFlags);
        }

        DoIDEvent(AURORA_EVENT_UPDATE_SCENE, &nFlags);
    }
}
// PC 0x005A0A10
void Gob::InheritExternal(CAurObject* pSource)
{
    Gob* pGob = (Gob*)pSource;

    m_pExternalData = pGob->m_pExternalData;
    m_nExternalDataType = pGob->m_nExternalDataType;
}
// PC 0x005A0A30
bool PartHasTransparency(Part* pPart, char* sReason, int nReasonSize)
{
    PartTriMesh* pMesh = pPart->AsPartTriMesh();
    if (!pPart->m_pAurObject)
    {
        return false;
    }
    if (pMesh)
    {
        if (pMesh->m_fAlpha < 1.0f)
        {
            if (sReason)
            {
                safesprintf(sReason, nReasonSize, "partalpha = %f", pMesh->m_fAlpha);
            }
            return true;
        }

        CBaseMaterial* pMaterial = pMesh->m_pLocalMaterial;
        if (pMaterial == NULL)
        {
            MdlNodeTriMesh* pNode = pMesh->m_pMdlNode->AsMdlNodeTriMesh();
            if (pNode)
            {
                pMaterial = pNode->m_pNodeMaterial;
            }
        }
        bool bBlended = false;
        if (pMaterial)
        {
            bBlended = !AurIsBlendModePunchThrough((Aurora::AuroraBlendModes)pMaterial->m_nSourceBlend,
                                                   (Aurora::AuroraBlendModes)pMaterial->m_nDestBlend);
        }
        if (bBlended)
        {
            switch (pMaterial->m_nRenderPathID)
            {
            case RENDER_FLAT:
            case RENDER_LIGHTMAPPED:
            case RENDER_FLAT_RIMLIGHT:
                if (pMaterial->m_nOpacity1 == 1 && pMaterial->m_pTexture0 && pMaterial->m_pTexture0->GetAlphaMean() < 1.0f)
                {
                    if (sReason)
                    {
                        safesprintf(sReason, nReasonSize, "material type is %d, blendmode is not punchthrough, useopacity flag is on, and decalalpha average value is %f", pMaterial->m_nRenderPathID, pMaterial->m_pTexture0->GetAlphaMean());
                    }
                    return true;
                }
                break;
            case RENDER_FABRIC:
            case RENDER_FABRIC_LIGHTMAPPED:
            case RENDER_FRESNEL_LIGHTMAPPED:
                if (pMaterial->m_pTexture1 && pMaterial->m_pTexture1->GetByteMean() < 1.0f)
                {
                    if (sReason)
                    {
                        safesprintf(sReason, nReasonSize, "material type is %d, blendmode is not punchthrough, and opacitymask averagevalue is %f", pMaterial->m_nRenderPathID, pMaterial->m_pTexture1->GetByteMean());
                    }
                    return true;
                }
                break;
            case RENDER_IRRADIANCE_SPHEREMAPPED:
            case RENDER_IRRADIANCE_SPHEREMAPPED_LIGHT:
                if (pMaterial->m_pTexture2 && pMaterial->m_pTexture2->GetByteMean() < 1.0f)
                {
                    if (sReason)
                    {
                        safesprintf(sReason, nReasonSize, "material type is %d, blendmode is not punchthrough, and opacitymask averagevalue is %f", pMaterial->m_nRenderPathID, pMaterial->m_pTexture2->GetByteMean());
                    }
                    return true;
                }
                break;
            case RENDER_OVERLAY_LIGHTMAPPED:
            case RENDER_GLAZE:
            case RENDER_GLAZE_LIGHTMAPPED:
                break;
            default:
                if (pMaterial->m_pTexture0 && pMaterial->m_pTexture0->GetAlphaMean() < 1.0f)
                {
                    if (sReason)
                    {
                        safesprintf(sReason, nReasonSize, "material type is %d, blendmode is not punchthrough, and decalalphamean is %f", pMaterial->m_nRenderPathID, pMaterial->m_pTexture0->GetAlphaMean());
                    }
                    return true;
                }
                break;
            }
        }
    }
    return false;
}

// PC 0x005A90D0
bool TreeHasTransparency(Part* pPart)
{
    if (PartHasTransparency(pPart, NULL, 0))
    {
        return true;
    }

    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        bool bTransparent = TreeHasTransparency(pPart->m_lstChildren[i]);
        if (bTransparent)
        {
            return true;
        }
    }
    return false;
}
// PC 0x005A93F0
bool TreeHasGeometry(Part* pPart)
{
    PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
    if (!pPart->m_pAurObject)
        return false;
    if (pTriMesh)
        return true;
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        bool bGeometry = TreeHasGeometry(pPart->m_lstChildren[i]);
        if (bGeometry)
            return true;
    }
    return false;
}
// PC 0x005A96D0
char TreeSetGeometryFlags(Part* pPart)
{
    pPart->m_bIncludeChildBounds = 0;
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        if (TreeSetGeometryFlags(pPart->m_lstChildren[i]))
            pPart->m_bIncludeChildBounds = 1;
    }
    if (pPart->AsPartTriMesh())
        pPart->m_bIncludeChildBounds = 1;
    if (pPart->AsPartEmitter())
        pPart->m_bIncludeChildBounds = 1;
    return pPart->m_bIncludeChildBounds;
}

// Mac 0x1001CC7A8 (expanded in its only PC caller)
void Gob::ProcessGob()
{
    if (TreeHasTransparency(m_pRootPart))
    {
        SetObjectFlags(GOB_FLAG_TRANSPARENT);
    }
    else
    {
        ClearObjectFlags(GOB_FLAG_TRANSPARENT);
    }
    ClearObjectFlags(GOB_FLAG_PROCESS);
}

void Gob::SetProcessFlag()
{
    SetObjectFlags(GOB_FLAG_PROCESS);
}

// PC 0x005A0C70
void ChangePartTexturePrefix(Part* pPart, void* pData)
{
    PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
    if (pTriMesh)
    {
        char sTexture[32];
        safestrcpy(sTexture, pTriMesh->m_pMdlNode->AsMdlNodeTriMesh()->m_sTexture1, 32);
        memcpy(sTexture, pData, strlen((char*)pData));
        if (pTriMesh->m_pTexture1)
        {
            AurTextureRelease(pTriMesh->m_pTexture1);
            pTriMesh->m_pTexture1 = NULL;
        }
        pTriMesh->m_pTexture1 = AurTextureGet(sTexture);
    }
}

// PC 0x005AFB50
Gob* MdlNodeReference::CreateReferenceObject(MdlNode* pNode)
{
    MdlNodeReference* pReference = pNode->AsMdlNodeReference();
    Gob* pGob = (Gob*)NewCAurObject(pReference->m_sRefModel, NULL, NULL, NULL, NULL);
    if (pGob)
    {
        float fSpeed = 2.0f * (((float)rand() / RAND_MAX - 0.5f) * pReference->m_fRandomSpeed) + 1.0f;
        float fStart = ((float)rand() / 32768.0f) * pReference->m_fRandomStartTime;
        char* sAnimation = pReference->m_sStartAnimation[0] ? pReference->m_sStartAnimation : "default";
        float fLength = 1.0f;
        pGob->GetAnimationInfo(sAnimation, &fLength, NULL);
        pGob->PlayAnimation(sAnimation, fSpeed, 0, fLength * fStart, -1.0f, NULL);
        pGob->SetObjectScale(pGob->m_fBaseScale * pReference->m_fScale, true);
        if (pReference->m_sLightmapPrefix[0])
        {
            ChangePartTexturePrefix(pGob->m_pRootPart, pReference->m_sLightmapPrefix);
            pGob->m_pRootPart->ForEachDescendant(ChangePartTexturePrefix, pReference->m_sLightmapPrefix);
        }
    }
    return pGob;
}
// PC 0x005AFC70
void CreateReferenceObjects(Gob* pGob, Part* pPart)
{
    PartReference* pReference = pPart->AsPartReference();
    if (pReference)
    {
        pReference->m_pReferenceObject = MdlNodeReference::CreateReferenceObject(pReference->m_pMdlNode);
        if (pReference->m_pReferenceObject)
            pReference->m_pReferenceObject->AttachToObject(pGob, pReference->Name(), ATTACH_NORMAL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    }
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        CreateReferenceObjects(pGob, pPart->m_lstChildren[i]);
}

// PC 0x005B5DB0
int Gob::Append(char* sModel, char* sPart)
{
    Part* pParent = FindPart(m_pRootPart, sPart);
    if (pParent == NULL)
        return 0;
    Model* pModel = FindModel(sModel);
    if (pModel == NULL)
        return 0;
    pModel->AddRef(this);
    Part* pPart = CreateInstanceTree(pModel->m_pRootNode);
    pPart->m_vPosition = Vector(0.0f, 0.0f, 0.0f);
    pPart->m_qOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
    m_lstAppendModels.Add(pModel);
    m_lstAppendParts.Add(pPart);
    pParent->m_lstChildren.Add(pPart);
    pPart->m_pParent = pParent;
    SetObjectFlags(GOB_FLAG_PROCESS);
    PostProcessPartTree(pPart, this, false);
    return 1;
}
char* append(char* sArguments)
{
    char sName[64];
    char sModel[64];
    char sPart[64];

    sPart[0] = 0;
    sModel[0] = 0;
    sName[0] = 0;
    sscanf(sArguments, "%s%s%s", sName, sPart, sModel);
    if (sName[0] == 0 || sPart[0] == 0 || sModel[0] == 0)
    {
        return "Usage:  append <gobname> <partname> <modelname>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Error:  No gob by that name";
    }
    if (FindPart(pGob->m_pRootPart, sPart) == NULL)
    {
        return "Error:  Object does not have part with that name";
    }
    pGob->Append(sModel, sPart);
    return "OK";
}

// PC 0x005B5F30
int Gob::Amputate(char* sPart)
{
    Part* pPart = FindPart(m_pRootPart, sPart);
    if (pPart == NULL)
        return 0;

    List<Part*> lParts;
    lParts.Add(pPart);
    while (lParts.m_nCount)
    {
        Part* pCurrent = lParts[lParts.m_nCount - 1];
        lParts.m_nCount--;
        for (int i = 0; i < pCurrent->m_lstChildren.m_nCount; i++)
            lParts.Add(pCurrent->m_lstChildren[i]);

        if (m_lstAppendParts.Contains(pCurrent))
        {
            int nIndex = m_lstAppendParts.IndexOf(pCurrent);
            m_lstAppendModels[nIndex]->DelRef(this);
            m_lstAppendParts.DelIndex(nIndex);
            m_lstAppendModels.DelIndex(nIndex);
        }
    }

    pPart->m_pParent->m_lstChildren.Remove(pPart);
    pPart->m_pParent = NULL;
    delete pPart;
    SetObjectFlags(GOB_FLAG_PROCESS);
    return 1;
}

char* amputate(char* sArguments)
{
    char sName[64];
    char sPart[64];

    sPart[0] = 0;
    sName[0] = 0;
    sscanf(sArguments, "%s%s", sName, sPart);
    if (sName[0] == 0 || sPart[0] == 0)
    {
        return "Usage:  ampuatate <gobname> <partname>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Error:  No gob by that name";
    }
    if (FindPart(pGob->m_pRootPart, sPart) == NULL)
    {
        return "Error:  Object does not have part with that name";
    }
    pGob->Amputate(sPart);
    return "Amputation Sucessful";
}

// PC 0x005B3030
void PostProcessPartTree(Part* pPart, Gob* pGob, bool bRoot)
{
    if (pPart)
    {
        List<Part*> lstParts;
        MakeInlinePartList(pPart, lstParts);
        int i;
        for (i = 0; i < lstParts.m_nCount; i++)
            lstParts[i]->m_pAurObject = pGob;
        for (i = 0; i < lstParts.m_nCount; i++)
            lstParts[i]->OnGobCreated();
        if (bRoot)
        {
            for (i = 0; i < lstParts.m_nCount; i++)
            {
                Part* pTrail = lstParts[i];
                if (pTrail->AsPartWeaponTrail())
                    pGob->m_lstWeaponTrails.Add(pTrail);
            }
            List<Part*>& lstTrails = pGob->m_lstWeaponTrails;
            lstTrails.allocate(lstTrails.m_nCount);
            findallclothparts(pPart, pGob->m_lstCloths);
            findalldanglybones(pPart, pGob->m_lstDanglyBones, false);
            findallcollisionparts(pPart, pGob->m_lstCollisions);
        }
        CreateReferenceObjects(pGob, pPart);
        pGob->DoIDEvent(AURORA_EVENT_EMITTER_TARGET, NULL);
    }
}
// PC 0x005B31A0
void PostProcessGob(Gob* pGob)
{
    PostProcessPartTree(pGob->m_pRootPart, pGob, true);
    if (pGob->m_pRootPartX)
        PostProcessPartTree(pGob->m_pRootPartX, pGob, false);
    if (pGob->m_pRootPartZ)
        PostProcessPartTree(pGob->m_pRootPartZ, pGob, false);
    pGob->m_pPartGob = pGob->FindPartGob(pGob->m_pRootPart);
    if (pGob->m_pModel)
        pGob->m_nShadowMode = pGob->m_pModel->m_nShadowMode;
    if (pGob->m_lstCollisions.m_nCount > 0)
        pGob->SetObjectFlags(Gob::GOB_FLAG_HAS_COLLISIONS);
    else
        pGob->ClearObjectFlags(Gob::GOB_FLAG_HAS_COLLISIONS);
    pGob->ProcessClothHookups();
    pGob->ProcessDanglyBones();

    List<Part*> lstParts;
    for (int i = 0; i < pGob->m_lstDanglyBones.m_nCount; i++)
    {
        lstParts.m_nCount = 0;
        MakeInlinePartList(pGob->m_lstDanglyBones[i], lstParts);
        for (int j = 0; j < lstParts.m_nCount; j++)
        {
            if (lstParts[j]->AsPartDanglyBone())
                lstParts[j]->AsPartDanglyBone()->Initialize();
        }
    }

    if (pGob->m_pRootPart && TreeHasGeometry(pGob->m_pRootPart))
        pGob->SetObjectFlags(Gob::GOB_FLAG_TEST_VISIBILITY);
    else
        pGob->ClearObjectFlags(Gob::GOB_FLAG_TEST_VISIBILITY);
    if (pGob->m_pRootPart)
        TreeSetGeometryFlags(pGob->m_pRootPart);

    Vector vMinimum;
    Vector vMaximum;
    pGob->GetLooseBoundingBox(vMinimum, vMaximum);
    pGob->m_vBoundingBoxMinimum = pGob->m_vLooseBoundingBoxMinimum;
    pGob->m_vBoundingBoxMaximum = pGob->m_vLooseBoundingBoxMaximum;
    pGob->SetObjectFlags(Gob::GOB_FLAG_PROCESS);
    pGob->SetPositionFar(pGob->m_vPosition);
    pGob->Animate(0.0f);
    Vector vPosition;
    Quaternion qOrientation;
    for (int k = 0; k < pGob->m_lstCloths.m_nCount; k++)
    {
        pGob->m_lstCloths[k]->Part::GetWorld(vPosition, qOrientation);
        pGob->m_lstCloths[k]->Move(vPosition, qOrientation);
    }
}

// PC 0x005B61B0
CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile)
{
    bool bKeepHistory = g_bKeepHistory;
    g_bKeepHistory = false;
    Model* pModel;
    Model* pModelX = 0;
    Model* pModelZ = 0;
    if (!pModelFile)
    {
        pModel = FindModel(sModel);
        if (cullwithLOD)
        {
            char sVariant[64];
            strcpy(sVariant, sModel);
            int nLength = strlen(sModel);
            sVariant[nLength] = '_';
            sVariant[nLength + 1] = 'x';
            sVariant[nLength + 2] = 0;
            pModelX = FindModel(sVariant);
            strcpy(sVariant, sModel);
            nLength = strlen(sModel);
            sVariant[nLength] = '_';
            sVariant[nLength + 1] = 'z';
            sVariant[nLength + 2] = 0;
            pModelZ = FindModel(sVariant);
        }
    }
    else
        pModel = LoadModel(pModelFile, pVertexFile, pDataFile);
    if (!pModel)
    {
        g_bKeepHistory = bKeepHistory;
        return NULL;
    }
    if (!sName || !sName[0])
        sName = pModel->m_sName;
    Gob* pGob = new Gob(sName);
    pGob->m_pModel = pModel;
    pModel->AddRef(pGob);
    pGob->m_pModelX = pModelX;
    if (pModelX)
        pModelX->AddRef(pGob);
    pGob->m_pModelZ = pModelZ;
    if (pModelZ)
        pModelZ->AddRef(pGob);
    if (pModel->m_pRootNode)
        pGob->m_pRootPart = CreateInstanceTree(pModel->m_pRootNode);
    if (pGob->m_pModelX && pGob->m_pModelX->m_pRootNode)
        pGob->m_pRootPartX = CreateInstanceTree(pGob->m_pModelX->m_pRootNode);
    if (pGob->m_pModelZ && pGob->m_pModelZ->m_pRootNode)
        pGob->m_pRootPartZ = CreateInstanceTree(pGob->m_pModelZ->m_pRootNode);
    PostProcessGob(pGob);
    g_bKeepHistory = bKeepHistory;
    return pGob;
}

// PC 0x005A0D20
int Gob::SetPartPosition(char* sPart, Vector vPosition,
                         Quaternion qOrientation)
{
    Part* pPart = GetPart(sPart);
    if (pPart == NULL)
    {
        return 0;
    }

    pPart->m_vPosition = Vector(0.0f, 0.0f, 0.0f);
    pPart->m_qOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);

    Vector vWorldPosition;
    Quaternion qWorldOrientation;
    pPart->GetWorld(vWorldPosition, qWorldOrientation);

    pPart->m_vPosition = -qWorldOrientation * (vPosition - vWorldPosition);
    pPart->m_qOrientation = normalize(-qWorldOrientation * qOrientation);
    pPart->m_nInstanceState = 1;
    return 1;
}
// PC 0x005A1060
int Gob::GetPartPosition(char* sPart, Vector* pPosition,
                         Quaternion* pOrientation)
{
    Part* pPart = GetPart(sPart);
    if (pPart == NULL)
    {
        return 0;
    }

    Vector vPosition = pPart->m_vPosition;
    Quaternion qOrientation = pPart->m_qOrientation;
    pPart->GetWorld(vPosition, qOrientation);

    if (pPosition)
    {
        *pPosition = vPosition;
    }
    if (pOrientation)
    {
        *pOrientation = qOrientation;
    }
    return 1;
}
// PC 0x005A1110
int Gob::SetPartLocalPosition(char* sPart, Vector vPosition,
                              Quaternion qOrientation)
{
    Part* pPart = GetPart(sPart);
    if (pPart == NULL)
    {
        return 0;
    }
    pPart->m_vPosition = vPosition;
    pPart->m_qOrientation = qOrientation;
    pPart->m_nInstanceState = 1;
    return 1;
}
// PC 0x005A1170
int Gob::GetPartLocalPosition(char* sPart, Vector* pPosition,
                              Quaternion* pOrientation)
{
    Part* pPart = GetPart(sPart);
    if (pPart == NULL)
    {
        return 0;
    }
    if (pPosition)
    {
        *pPosition = pPart->m_vPosition;
    }
    if (pOrientation)
    {
        *pOrientation = pPart->m_qOrientation;
    }
    return 1;
}

// PC 0x005B0030
void Gob::ReattachReference(CAurObject* pObject, char* sPart)
{
    List<Part*> lstParts;
    lstParts.Add(m_pRootPart);
    while (lstParts.m_nCount)
    {
        Part* pPart = lstParts[0];
        PartReference* pReference = pPart->AsPartReference();
        if (pReference)
        {
            MdlNodeReference* pNode = pReference->m_pMdlNode->AsMdlNodeReference();
            if (pNode && pNode->m_bReattachable && pReference->m_pReferenceObject)
            {
                if (pObject)
                {
                    pReference->m_pReferenceObject->AttachToObject(pObject, sPart, ATTACH_NORMAL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
                }
                else
                {
                    pReference->m_pReferenceObject->AttachToObject(this, pReference->Name(), ATTACH_NORMAL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
                }
                m_qOrientation = RotationArc(m_qOrientation.zdir(), pReference->m_pReferenceObject->GetPosition() - m_vPosition) * m_qOrientation;
            }
        }
        lstParts.DelIndex(0);
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            lstParts.Add(pPart->m_lstChildren[i]);
        }
    }
}

// PC 0x005B0380
void Gob::CollectLights(List<PartLight*>& lstLights)
{
    List<Part*> lstParts;
    lstLights.m_nCount = 0;
    lstParts.Add(m_pRootPart);
    for (int i = 0; i < lstParts.m_nCount; i++)
    {
        Part* pPart = lstParts[i];
        PartLight* pLight = pPart->AsPartLight();
        if (pLight)
        {
            lstLights.Add(pLight);
        }
        for (int j = 0; j < pPart->m_lstChildren.m_nCount; j++)
        {
            lstParts.Add(pPart->m_lstChildren[j]);
        }
    }
}
// PC 0x005B04C0
void Gob::AddAttachment(Gob* pAttachment)
{
    if (!m_lstAttachments.Contains(pAttachment))
    {
        m_lstAttachments.Add(pAttachment);
    }
}
// PC 0x005B0530
void Gob::RemoveAttachment(Gob* pAttachment)
{
    if (m_lstAttachments.Contains(pAttachment))
    {
        m_lstAttachments.Remove(pAttachment);
    }
}

// PC 0x005A9AC0
bool Gob::SetObjectScale(float fScale, bool bBaseScale)
{
    if (!m_pModel)
    {
        return false;
    }
    if (bBaseScale)
    {
        m_fScale /= m_fBaseScale;
        m_fBaseScale = fScale;
        m_fScale = fScale * m_fScale;
    }
    else
    {
        m_fScale = fScale * m_fBaseScale;
    }
    for (int i = 0; i < m_lstAttachments.m_nCount; i++)
    {
        m_lstAttachments[i]->SetObjectScale(m_fScale, false);
    }
    return true;
}
// PC 0x005A9B50
void Gob::SetOverrideAnimScale(float fScale)
{
    m_fOverrideAnimScale = fScale;
    if (fScale < 0.000001f)
    {
        for (int i = 0; i < m_lstAnimRuns.m_nCount; i++)
        {
            AnimRun* pRun = m_lstAnimRuns[i];
            Model* pAnimationModel;
            Animation* pAnimation = FindAnimation(this, pRun->m_pAnimation->m_sName, &pAnimationModel);
            pRun->m_fScale = FindAnimScale(this, m_pModel, pAnimation, pAnimationModel);
        }
    }
    else
    {
        for (int i = 0; i < m_lstAnimRuns.m_nCount; i++)
        {
            m_lstAnimRuns[i]->m_fScale = fScale;
        }
    }
}

bool Gob::ShouldWeCheckVisibilityHACK()
{
    return !GetObjectFlags(GOB_FLAG_IN_CUTSCENE) && !GetObjectFlags(GOB_FLAG_CUTSCENE_ACTOR) &&
           !IsAlternateShadowCaster() && !IsAllRooms();
}

// PC 0x005B0580
bool Gob::EnableControllingFrom(char* sPart, bool bEnable)
{
    Part* pPart = FindPart(m_pRootPart, sPart);
    if (pPart)
    {
        List<Part*> lstParts;
        int i;
        for (i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            lstParts.Add(pPart->m_lstChildren[i]);
        }
        while (lstParts.m_nCount > 0)
        {
            Part* pChild = lstParts[0];
            if (!bEnable)
            {
                pChild->m_nInstanceState = pChild->m_nInstanceState + 1 < 2 ? pChild->m_nInstanceState + 1 : 2;
            }
            else
            {
                pChild->m_nInstanceState = pChild->m_nInstanceState - 1 > 0 ? pChild->m_nInstanceState - 1 : 0;
            }
            lstParts.DelIndex(0);
            for (i = 0; i < pChild->m_lstChildren.m_nCount; i++)
            {
                lstParts.Add(pChild->m_lstChildren[i]);
            }
        }
        return true;
    }
    return false;
}

char* enablecontrolmode(char* sArguments)
{
    char sName[64];
    char sPart[64];
    int nEnable;

    if (sscanf(sArguments, "%s %s %d", sName, sPart, &nEnable) != 3)
    {
        return "Usage: EnableControlMode <sGobName> <sPartName> <nEnable>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        safesprintf(g_sConsoleBuffer, 1024, "Gob %s not found!\n", sName);
        return g_sConsoleBuffer;
    }
    if (!pGob->EnableControllingFrom(sPart, nEnable != 0))
    {
        safesprintf(g_sConsoleBuffer, 1024, "Part %s not found on Gob %s!\n", sPart, sName);
        return g_sConsoleBuffer;
    }
    return "Success!\n";
}

char* behaviormessage(char* sArguments)
{
    char sName[64];
    int nLength;

    int nArguments = sscanf(sArguments, "%s%n", sName, &nLength);
    char* sMessage = sArguments + nLength;
    if (*sMessage)
    {
        sMessage++;
    }
    if (nArguments < 1 || sName[0] == 0 || *sMessage == 0)
    {
        return "usage behaviormesage gob message";
    }

    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "no object by that name";
    }
    pGob->BehaviorMessage(sMessage);
    return "OK";
}

// PC 0x005A11D0
void Gob::BehaviorMessage(char* sMessage)
{
    if (m_pBehavior)
    {
        m_pBehavior->Message(sMessage);
    }
}

// PC 0x005B0700
void Gob::EnumParts(Part* pPart, int (*pFilter)(CAurPart*), List<CAurPart*>* pParts)
{
    if (pPart)
    {
        if (pFilter == 0)
            pParts->Add(pPart);
        else if (pFilter(pPart))
            pParts->Add(pPart);

        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
            EnumParts(pPart->m_lstChildren[i], pFilter, pParts);
    }
}
// PC 0x005B09D0
void Gob::EnumParts(int (*pFilter)(CAurPart*), List<CAurPart*>* pParts)
{
    EnumParts(m_pRootPart, pFilter, pParts);
}

// PC 0x005B4D40
MdlNodeDanglyBone::MdlNodeDanglyBone(char* sName)
    : MdlNode(sName)
{
    m_fLength = 1.0f;
    m_fMass = 1.0f;
    m_fInverseMass = 1.0f;
    m_fRadius = 1.0f;
    m_fDampening = 0.0f;
    m_fDampeningVariance = 0.0f;
    m_fConstraintRadius = 0.0f;
    m_bLocalCollisions = false;
    m_nNodeType = MDLNODE_DANGLYBONE_ID;
    m_fConstraintAngle = 180.0f;
}

// PC 0x005A11F0
void MdlNodeDanglyBone::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    MdlNode::InternalPostProcess(nPass, pRoot);
    if (nPass == 0)
    {
        float fMass = m_fMass;
        m_fInverseMass = fMass == 0.0f ? 0.0f : 1.0f / fMass;
        float fAngle = m_fConstraintAngle * 0.017453292f;
        m_fConstraintAngle = (float)cos(fAngle);
        m_fConstraintRadius = (float)sin(fAngle) * m_fLength;
    }
}

// PC 0x005B4DD0
MdlNodeDanglyBone::~MdlNodeDanglyBone()
{
}

// PC 0x005B3460
Part* MdlNodeDanglyBone::InternalCreateInstance()
{
    Part* pPart = new PartDanglyBone(this);
    pPart->ResetDefaultValues();
    return pPart;
}

char* controlpart(char* sArguments)
{
    char sGob[64];
    char sPart[64];
    int nLength;

    sPart[0] = 0;
    sGob[0] = 0;
    if (sscanf(sArguments, "%s%s%n", sGob, sPart, &nLength) < 2 || sGob[0] == 0 || sPart[0] == 0)
    {
        return "usage:  setcolor objectname partname r g b";
    }

    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "no object by that name";
    }
    Part* pPart = pGob->GetPart(sPart);
    if (pPart == NULL)
    {
        return "no part by that name";
    }

    MdlNodeAnim* pNode = new MdlNodeAnim(NULL);
    pNode->m_nAnimatedNodeType = pPart->m_pMdlNode->m_nNodeType;
    bool bReportKeys = pGob->m_lstAnimRuns.m_nCount ? pGob->m_lstAnimRuns[0]->m_pAnimation->m_bGobAnimation : false;
    pNode->ParseFieldDispatch(skipspace(sArguments + nLength));
    pNode->Control(pPart, bReportKeys, 0.0f, 0.0f, 1.0f);
    delete pNode;
    return "OK";
}

bool AurControlPart(char* sCommand)
{
    char sGob[64];
    char sPart[64];
    int nLength;

    sPart[0] = 0;
    sGob[0] = 0;
    if (sscanf(sCommand, "%s%s%n", sGob, sPart, &nLength) < 2 || sGob[0] == 0 || sPart[0] == 0)
    {
        return false;
    }

    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return false;
    }
    Part* pPart = pGob->GetPart(sPart);
    if (pPart == NULL)
    {
        return false;
    }

    MdlNodeAnim* pNode = new MdlNodeAnim(NULL);
    pNode->m_nAnimatedNodeType = pPart->m_pMdlNode->m_nNodeType;
    bool bReportKeys = pGob->m_lstAnimRuns.m_nCount ? pGob->m_lstAnimRuns[0]->m_pAnimation->m_bGobAnimation : false;
    pNode->ParseFieldDispatch(skipspace(sCommand + nLength));
    pNode->Control(pPart, bReportKeys, 0.0f, 0.0f, 1.0f);
    delete pNode;
    return true;
}

char* attach(char* sArguments)
{
    char sObject[64];
    char sTarget[64];
    char sPart[64];

    sPart[0] = 0;
    int nArguments = sscanf(sArguments, "%s%s%s", sObject, sTarget, sPart);
    if (nArguments != 2 && nArguments != 3)
    {
        return "incorrect parameters  usage: attach thing object [part]";
    }

    Gob* pGob = FindGob(sObject);
    if (pGob == NULL)
    {
        safesprintf(returnvalue, sizeof(returnvalue), "Object '%s' not found.", sObject);
        return returnvalue;
    }

    if (stricmp(sTarget, "null") == 0)
    {
        pGob->SetBehavior(NULL, true);
        pGob->SetScene(NULL, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
        return "unattached object from everything";
    }

    Scene* pScene = FindScene(sTarget);
    if (pScene != NULL)
    {
        pGob->SetScene(pScene, 1, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
        return "Success.  Attached to scene.";
    }

    Gob* pTarget = FindGob(sTarget);
    if (pTarget == NULL)
    {
        safesprintf(returnvalue, sizeof(returnvalue), "Object '%s' not found.", sTarget);
        return returnvalue;
    }
    if (pGob->AttachToObject(pTarget, sPart, ATTACH_NORMAL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA) == NULL)
    {
        safesprintf(returnvalue, sizeof(returnvalue), "Invalid target for attachment: '%s %s'.", sTarget, sPart);
        return returnvalue;
    }
    return "Success.  Attached to object.";
}

char* lastspawned(char* sArguments)
{
    return lastspawnedobject;
}

char* spawnatcamera(char* sArguments)
{
    char sModel[128];
    char sName[128];

    sModel[0] = 0;
    sName[0] = 0;
    sscanf(sArguments, "%s %s", sModel, sName);
    CAurObject* pObject = NewCAurObject(sModel, sName, NULL, NULL, NULL);
    if (pObject == NULL)
    {
        return "Could not create object.";
    }
    safestrcpy(lastspawnedobject, pObject->GetName(), sizeof(lastspawnedobject));

    bool bFailed = false;
    char* sScene = "mainscene";
    if (FindScene(sScene) == NULL)
    {
        sScene = "scene";
        if (FindScene(sScene) == NULL)
        {
            bFailed = true;
        }
    }
    if (!bFailed)
    {
        char sCommand[196];
        safesprintf(sCommand, sizeof(sCommand), "%s %s", lastspawnedobject, sScene);
        bFailed = strnicmp(attach(sCommand), "success", 7) != 0;
    }

    Camera* pCamera = (Camera*)FindGob("camera");
    Vector vPosition = pCamera->GetPosition() - pCamera->GetOrientation().zdir() * SPAWN_AT_CAMERA_DISTANCE;
    pObject->SetPositionFar(vPosition);
    if (bFailed)
    {
        return "Object created and positioned, but could not be attached to the scene.";
    }
    return "Success.";
}

char* setorientationfar(char* sArguments)
{
    char sName[64];
    float fYaw;
    float fPitch;
    float fRoll;

    fYaw = fPitch = fRoll = 0.0f;
    sName[0] = 0;
    if (sscanf(sArguments, "%s%f%f%f", sName, &fYaw, &fPitch, &fRoll) != 4)
    {
        return "Usage:  setorientationfar <gobname> <x> <y> <z>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Error:  No gob by that name";
    }
    pGob->SetOrientationFar(YawPitchRoll(fYaw, fPitch, fRoll));
    return "Success";
}

char* setpositionfar(char* sArguments)
{
    char sName[64];
    float fX;
    float fY;
    float fZ;

    fX = fY = fZ = 0.0f;
    sName[0] = 0;
    if (sscanf(sArguments, "%s%f%f%f", sName, &fX, &fY, &fZ) != 4)
    {
        return "Usage:  setorientationfar <gobname> <x> <y> <z>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Error:  No gob by that name";
    }
    pGob->SetPositionFar(Vector(fX, fY, fZ));
    return "Success";
}

char* spawn(char* sArguments)
{
    char sModel[128];
    char sName[128];
    float fX;
    float fY;
    float fZ;

    sModel[0] = 0;
    sName[0] = 0;
    int nArguments = sscanf(sArguments, "%s %s %f %f %f", sModel, sName, &fX, &fY, &fZ);
    if (nArguments <= 0)
    {
        return "Bad arguments";
    }

    CAurObject* pObject = NewCAurObject(sModel, sName, NULL, NULL, NULL);
    if (pObject == NULL)
    {
        return "Could not create object.";
    }
    if (nArguments >= 5)
    {
        pObject->SetPosition(Vector(fX, fY, fZ));
    }
    safestrcpy(lastspawnedobject, pObject->GetName(), sizeof(lastspawnedobject));

    char* sScene = "mainscene";
    if (FindScene(sScene) == NULL)
    {
        sScene = "scene";
        if (FindScene(sScene) == NULL)
        {
            return "Object created, but could not be attached to the scene.";
        }
    }

    char sCommand[196];
    safesprintf(sCommand, sizeof(sCommand), "%s %s", lastspawnedobject, sScene);
    if (strnicmp(attach(sCommand), "success", 7) == 0)
    {
        return "Success.";
    }
    return "Object created, but could not be attached to the scene.";
}

char* bload(char* sArguments);

char* spawnbload(char* sArguments)
{
    char sModel[128];
    char sName[128];

    sModel[0] = 0;
    sName[0] = 0;
    sscanf(sArguments, "%s %s", sModel, sName);
    if (stricmp(bload(sModel), "FAILURE") == 0)
    {
        return "FAILURE";
    }

    CAurObject* pObject = NewCAurObject(sModel, sName, NULL, NULL, NULL);
    safestrcpy(lastspawnedobject, pObject ? pObject->GetName() : "NULL", sizeof(lastspawnedobject));
    if (pObject == NULL)
    {
        return "failure";
    }
    return "success";
}

char* bload(char* sArguments)
{
    if (IODispatcher::GetRef()->ReadSync(sArguments) == NULL)
    {
        return "FAILURE";
    }
    return "SUCCESS";
}

char* setprimarygob(char* sArguments)
{
    char sName[64];
    int nPriority = 0;

    if (sscanf(sArguments, "%s%d", sName, &nPriority) != 2)
    {
        return "Failure: setprimarygob requires a gob name and a light priority";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "That gob cannot be found!";
    }
    pGob->SetLightPriority(nPriority);
    return "Success, set the primary gob";
}

char* setbboxongob(char* sArguments)
{
    char sName[64];
    int nOn = 0;
    Vector vColor(0.0f, 0.0f, 0.0f);

    int nArguments = sscanf(sArguments, "%s %d %f %f %f", sName, &nOn, &vColor.m_fX, &vColor.m_fY, &vColor.m_fZ);
    if (nArguments != 2 && nArguments != 5)
    {
        return "USAGE: setbboxongob <gobname> <1/0 (on/off)> <color>";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "That gob cannot be found!";
    }
    if (nOn)
    {
        pGob->EnableRenderGobBBox(vColor);
    }
    else
    {
        pGob->DisableRenderGobBBox();
    }
    return "Success.";
}

char* setgobwind(char* sArguments)
{
    char sName[64];
    float fIntensity;

    if (sscanf(sArguments, "%s %f", sName, &fIntensity) != 2)
    {
        return "Usage: setgobwind gobname intensity";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "That gob cannot be found!";
    }
    pGob->SetWind(true, fIntensity, 0.0f, 0.0f);
    return "Success.";
}

MdlNodeBinarySize MdlNodeTriMesh::SizeTriMeshParts()
{
    MdlNodeBinarySize cSize;
    cSize.m_nFaces += m_lFaces.m_nCount * sizeof(MaxFace);
    if (m_nIndexPool != D3DRender::INVALID_POOL)
    {
        cSize.m_nFaces += D3DRender::GetPoolSize(m_nIndexPool);
    }
    cSize.m_nVertices += m_nVertexStride * m_nVertexCount;
    return cSize;
}

// PC 0x005B09F0
PartDanglyBone::PartDanglyBone(MdlNode* pNode)
    : Part(pNode)
{
    m_vPosition = m_pMdlNode->m_vPosition;
    m_qOrientation = m_pMdlNode->m_qOrientation;
    float fDampening = m_pMdlNode->AsMdlNodeDanglyBone()->m_fDampening;
    float fVariance = m_pMdlNode->AsMdlNodeDanglyBone()->m_fDampeningVariance;
    float fRandom = (float)rand() / RAND_MAX;
    float fOffset = 2.0f * (fRandom - 0.5f) * fVariance;
    m_fDampening = fDampening + fOffset;
    m_vBoneDirection = m_pMdlNode->m_qOrientation.xdir();
    m_vAngularAxis = Vector(1.0f, 0.0f, 0.0f);
    m_fAngularSpeed = 0.0f;
    m_vPreviousPosition = Vector(0.0f, 0.0f, 0.0f);
    m_vLastPosition = Vector(0.0f, 0.0f, 0.0f);
    m_qLastOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
    m_fTimeStep = 0.05f;
    m_nState = DANGLY_BONE_STATE_PHYSICAL;
}

// PC 0x005B0C50
PartDanglyBone::~PartDanglyBone()
{
}

// PC 0x005B0CB0
void PartDanglyBone::Initialize()
{
    Vector vPosition;
    Quaternion qOrientation;
    if (m_pParent)
    {
        m_pParent->GetWorld(vPosition, qOrientation);
    }
    else
    {
        vPosition = Vector(0.0f, 0.0f, 0.0f);
        qOrientation = Quaternion();
    }
    SetToDefaultPosition(vPosition, qOrientation);
}

// PC 0x005B0DB0
void MakeInlinePartList(Part* pPart, List<Part*>& lstParts)
{
    lstParts.Add(pPart);
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        MakeInlinePartList(pPart->m_lstChildren[i], lstParts);
    }
}

// PC 0x005A9BF0
void PartDanglyBone::SetToDefaultPosition(const Vector& vPosition, const Quaternion& qOrientation)
{
    MdlNodeDanglyBone* pNode = (MdlNodeDanglyBone*)m_pMdlNode;
    m_vBoneDirection = (qOrientation * pNode->m_qOrientation).xdir();
    m_qOrientation = pNode->m_qOrientation;
    SetupAnimationState(DANGLY_BONE_STATE_PHYSICAL, vPosition, qOrientation, false);
    Vector vEnd = vPosition + qOrientation * pNode->m_vPosition + m_vBoneDirection * pNode->GetLength();
    Quaternion qWorld = qOrientation * pNode->m_qOrientation;
    for (int nChild = 0; nChild < m_lstChildren.m_nCount; ++nChild)
    {
        PartDanglyBone* pChild = m_lstChildren[nChild]->AsPartDanglyBone();
        if (pChild != NULL)
        {
            pChild->SetToDefaultPosition(vEnd, qWorld);
        }
    }
}

char* DB_Mass(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "NULL";
    }

    char sGob[128];
    char sPart[128];
    float fValue = 0.0f;

    sPart[0] = 0;
    sGob[0] = 0;
    int nArguments = sscanf(sArguments, "%s %s %f", sGob, sPart, &fValue);
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "No Gob By That Name";
    }
    Part* pPart = FindPart(pGob->m_pRootPart, sPart);
    if (pPart == NULL)
    {
        return "No Part By That Name.";
    }

    if (nArguments == 3)
    {
        MdlNodeDanglyBone* pNode = pPart->m_pMdlNode->AsMdlNodeDanglyBone();
        pNode->m_fMass = fValue;
        pNode->m_fInverseMass = fValue != 0.0f ? 1.0f / fValue : 0.0f;
    }
    safesprintf(g_sConsoleBuffer, 1024, "Mass is: %f", pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_fMass);
    return g_sConsoleBuffer;
}

char* DB_Length(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "NULL";
    }

    char sGob[128];
    char sPart[128];
    float fValue = 0.0f;

    sPart[0] = 0;
    sGob[0] = 0;
    int nArguments = sscanf(sArguments, "%s %s %f", sGob, sPart, &fValue);
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "No Gob By That Name";
    }
    Part* pPart = FindPart(pGob->m_pRootPart, sPart);
    if (pPart == NULL)
    {
        return "No Part By That Name.";
    }

    if (nArguments == 3)
    {
        pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_fLength = fValue;
    }
    safesprintf(g_sConsoleBuffer, 1024, "Length is: %f", pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_fLength);
    return g_sConsoleBuffer;
}

char* DB_Damp(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "NULL";
    }

    char sGob[128];
    char sPart[128];
    float fValue = 0.0f;

    sPart[0] = 0;
    sGob[0] = 0;
    int nArguments = sscanf(sArguments, "%s %s %f", sGob, sPart, &fValue);
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "No Gob By That Name";
    }
    PartDanglyBone* pBone = (PartDanglyBone*)FindPart(pGob->m_pRootPart, sPart);
    if (pBone == NULL)
    {
        return "No Part By That Name.";
    }

    if (nArguments == 3)
    {
        pBone->m_fDampening = fValue;
    }
    safesprintf(g_sConsoleBuffer, 1024, "Dampening is: %f", pBone->m_fDampening);
    return g_sConsoleBuffer;
}

char* DB_Radius(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "NULL";
    }

    char sGob[128];
    char sPart[128];
    float fValue = 0.0f;

    sPart[0] = 0;
    sGob[0] = 0;
    int nArguments = sscanf(sArguments, "%s %s %f", sGob, sPart, &fValue);
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "No Gob By That Name";
    }
    Part* pPart = FindPart(pGob->m_pRootPart, sPart);
    if (pPart == NULL)
    {
        return "No Part By That Name.";
    }

    if (nArguments == 3)
    {
        pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_fRadius = fValue;
    }
    safesprintf(g_sConsoleBuffer, 1024, "Radius is: %f", pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_fRadius);
    return g_sConsoleBuffer;
}

char* DB_LocalGravity(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "NULL";
    }

    char sGob[128];
    char sPart[128];
    Vector vGravity(0.0f, 0.0f, 0.0f);

    sPart[0] = 0;
    sGob[0] = 0;
    int nArguments = sscanf(sArguments, "%s %s %f %f %f", sGob, sPart, &vGravity.m_fX, &vGravity.m_fY, &vGravity.m_fZ);
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "No Gob By That Name";
    }
    Part* pPart = FindPart(pGob->m_pRootPart, sPart);
    if (pPart == NULL)
    {
        return "No Part By That Name.";
    }

    if (nArguments == 5)
    {
        pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_vLocalGravity = vGravity;
    }
    vGravity = pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_vLocalGravity;
    safesprintf(g_sConsoleBuffer, 1024, "Local Gravity is: (%f, %f, %f)", vGravity.m_fX, vGravity.m_fY, vGravity.m_fZ);
    return g_sConsoleBuffer;
}

char* DB_GlobalGravity(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "NULL";
    }

    char sGob[128];
    char sPart[128];
    Vector vGravity(0.0f, 0.0f, 0.0f);

    sPart[0] = 0;
    sGob[0] = 0;
    int nArguments = sscanf(sArguments, "%s %s %f %f %f", sGob, sPart, &vGravity.m_fX, &vGravity.m_fY, &vGravity.m_fZ);
    Gob* pGob = FindGob(sGob);
    if (pGob == NULL)
    {
        return "No Gob By That Name";
    }
    Part* pPart = FindPart(pGob->m_pRootPart, sPart);
    if (pPart == NULL)
    {
        return "No Part By That Name.";
    }

    if (nArguments == 5)
    {
        pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_vGlobalGravity = vGravity;
    }
    vGravity = pPart->m_pMdlNode->AsMdlNodeDanglyBone()->m_vGlobalGravity;
    safesprintf(g_sConsoleBuffer, 1024, "Global Gravity is: (%f, %f, %f)", vGravity.m_fX, vGravity.m_fY, vGravity.m_fZ);
    return g_sConsoleBuffer;
}

// PC 0x005A1250
void Gob::SetModAlpha(float fAlpha)
{
    if (!(0.0f <= fAlpha && fAlpha <= 1.0f))
    {
        char sBuffer[256];
        safesprintf(sBuffer, 256, "Gameside is setting modalpha to invalid value %f.", fAlpha);
        if (fAlpha < 0.0f)
        {
            fAlpha = 0.0f;
        }
        else if (fAlpha > 1.0f)
        {
            fAlpha = 1.0f;
        }
    }
    if (m_fModAlpha != fAlpha)
    {
        m_fModAlpha = fAlpha;
        DoIDEvent(AURORA_EVENT_MOD_ALPHA, NULL);
    }
}

// PC 0x005B10E0
void MakeInlineNodeList(MdlNode* pNode, List<MdlNode*>& lstNodes)
{
    lstNodes.Add(pNode);
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        MakeInlineNodeList(pNode->m_lChildren[i], lstNodes);
    }
}

// PC 0x005B34F0
CAurObjectLightContainer::CAurObjectLightContainer()
{
    m_pfRenderAlphas = NULL;
    m_pRenderLights = NULL;
    m_nRenderLights = 0;
    m_nAllocatedLights = 0;
    m_pShadowLight = 0;
    m_fShadowAlpha = 0.0f;
}

// PC 0x005B4E30
CAurObjectLightContainer::~CAurObjectLightContainer()
{
    for (int i = 0; i < m_nRenderLights; i++)
    {
        m_pRenderLights[i] = 0;
    }
    delete[] m_pRenderLights;
    delete[] m_pfRenderAlphas;
}

// PC 0x005AA8F0
int Gob::GetSceneBucket()
{
    if (m_pScene == NULL)
        return 0;
    for (int nBucket = 0; nBucket < Scene::NUM_OBJECT_LISTS; nBucket++)
    {
        if (m_pScene->m_alstObjects[nBucket].Contains(this))
            return nBucket;
    }
    return 0;
}

// PC 0x005B1410
void Gob::SetLocalMaterials(List<unsigned int>& lstParts, List<char*>& lstMaterials)
{
    List<Part*> lstAllParts;
    List<CBaseMaterial*> lstLoaded;
    MakeInlinePartList(m_pRootPart, lstAllParts);
    lstLoaded.SetSize(lstMaterials.m_nCount);
    int i;
    for (i = 0; i < lstMaterials.m_nCount; i++)
    {
        lstLoaded[i] = NULL;
    }
    for (i = 0; i < lstAllParts.m_nCount; i++)
    {
        PartTriMesh* pMesh = lstAllParts[i]->AsPartTriMesh();
        if (pMesh == NULL)
        {
            continue;
        }
        MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pMesh->m_pMdlNode;
        CNodeMaterial* pNodeMaterial = pNode->m_pNodeMaterial;
        if (pNodeMaterial == NULL)
        {
            continue;
        }
        int nIndex = lstParts.IndexOf(pNodeMaterial->m_nMaterialID);
        if (nIndex != -1 && nIndex < lstMaterials.m_nCount)
        {
            if (lstLoaded[nIndex])
            {
                pMesh->SetLocalMaterial(lstLoaded[nIndex]);
            }
            else if (lstMaterials[nIndex])
            {
                lstLoaded[nIndex] = g_pMaterialLibrary->LoadLocalMaterial(lstMaterials[nIndex]);
                pMesh->SetLocalMaterial(lstLoaded[nIndex]);
            }
        }
    }
}
// PC 0x005B1580
bool Gob::SetOverrideMaterials(List<unsigned int>& lstParts, List<char*>& lstMaterials)
{
    bool bResult = true;
    if (lstParts.m_nCount)
    {
        List<Part*> lstAllParts;
        List<CBaseMaterial*> lstLoaded;
        MakeInlinePartList(m_pRootPart, lstAllParts);
        int i;
        for (i = 0; i < lstMaterials.m_nCount; i++)
        {
            if (lstMaterials[i])
            {
                CBaseMaterial* pMaterial = g_pMaterialLibrary->LoadLocalMaterial(lstMaterials[i]);
                if (pMaterial == NULL)
                {
                    bResult = false;
                }
                lstLoaded.Add(pMaterial);
            }
            else
            {
                lstLoaded.Add(0);
            }
        }
        for (i = 0; i < lstAllParts.m_nCount; i++)
        {
            PartTriMesh* pMesh = lstAllParts[i]->AsPartTriMesh();
            if (pMesh == NULL)
            {
                continue;
            }
            MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)pMesh->m_pMdlNode;
            int nIndex = -1;
            for (int j = 0; j < lstParts.m_nCount; j++)
            {
                if (pNode->m_nMaterialGroupID == lstParts[j])
                {
                    nIndex = j;
                }
            }
            if (nIndex != -1)
            {
                if (pMesh->m_pLocalMaterial)
                {
                    pMesh->m_pLocalMaterial->m_nRefCount--;
                    if (pMesh->m_pLocalMaterial->m_nRefCount == 0)
                    {
                        delete pMesh->m_pLocalMaterial;
                    }
                }
                CBaseMaterial* pMaterial = lstLoaded[nIndex];
                pMesh->m_pLocalMaterial = pMaterial;
                if (pMaterial)
                {
                    pMaterial->m_nRefCount++;
                }
            }
        }
    }
    return bResult;
}

// PC 0x005B3560
void Gob::GetMaterialsList(List<unsigned int>& lstMaterials)
{
    List<MdlNode*> lstNodes;
    MakeInlineNodeList(m_pModel->m_pRootNode, lstNodes);
    lstMaterials.SetSize(0);
    for (int i = 0; i < lstNodes.m_nCount; i++)
    {
        MdlNodeTriMesh* pTriMesh = lstNodes[i]->AsMdlNodeTriMesh();
        if (pTriMesh && pTriMesh->m_pNodeMaterial)
        {
            lstMaterials.AddUnique(pTriMesh->m_pNodeMaterial->m_nMaterialID);
        }
    }
}

// PC 0x005A1340
void Gob::SetLocalMaterial(unsigned int nMaterial)
{
    char sMaterial[32];
    safesprintf(sMaterial, 32, "%d/n", nMaterial);
    SetLocalMaterial(sMaterial);
}

// PC 0x005B1770
bool Gob::SetLocalMaterial(char* sMaterial)
{
    DeleteLocalMaterial();
    CBaseMaterial* pMaterial = g_pMaterialLibrary->LoadLocalMaterial(sMaterial);
    if (pMaterial == NULL)
    {
        return false;
    }
    List<Part*> lstParts(36);
    lstParts.Add(m_pRootPart);
    while (lstParts.m_nCount)
    {
        Part* pPart = lstParts[0];
        lstParts.DelIndex(0);
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            lstParts.Add(pPart->m_lstChildren[i]);
        }
        pPart->SetLocalMaterial(pMaterial);
    }
    return true;
}

// PC 0x005A1390
void Gob::SetPartLocalMaterial(char* sPart, unsigned int nMaterial)
{
    char sMaterial[32];
    safesprintf(sMaterial, 32, "%d\n", nMaterial);
    SetPartLocalMaterial(sPart, sMaterial);
}

// PC 0x005AA940
bool Gob::SetPartLocalMaterial(char* sPart, char* sMaterial)
{
    PartTriMesh* pMesh = FindPart(m_pRootPart, sPart)->AsPartTriMesh();
    if (pMesh == NULL)
        return false;
    CBaseMaterial* pMaterial = g_pMaterialLibrary->LoadLocalMaterial(sMaterial);
    pMesh->SetLocalMaterial(pMaterial);
    return true;
}

int Gob::MaterialInUse(Part* pExclude, CBaseMaterial* pMaterial)
{
    List<Part*> lstParts;
    lstParts.Add(m_pRootPart);
    while (lstParts.m_nCount)
    {
        Part* pPart = lstParts[0];
        lstParts.DelIndex(0);
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            lstParts.Add(pPart->m_lstChildren[i]);
        }
        PartTriMesh* pMesh = pPart->AsPartTriMesh();
        if (pMesh && pPart != pExclude && pMesh->m_pLocalMaterial == pMaterial)
        {
            return true;
        }
    }
    return false;
}

char* gobsetlocalasciimaterial(char* sArguments)
{
    char sName[64];
    char sValue[64];

    if (sscanf(sArguments, "%s%s", sName, sValue) < 2)
    {
        return "incorrect parameters  usage: gobsetlocalasciimaterial GobName Value\n";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Object not found.\n";
    }
    pGob->SetLocalMaterial(sValue);
    return "Success!\n";
}

char* gobsetlocalbinarymaterial(char* sArguments)
{
    char sName[64];
    char sValue[16];

    if (sscanf(sArguments, "%s%s", sName, sValue) < 2)
    {
        return "incorrect parameters  usage: gobsetlocalbinarymaterial GobName Value\n";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Object not found.\n";
    }
    pGob->SetLocalMaterial(sValue);
    return "Success!\n";
}

char* gobsetpartlocalbinarymaterial(char* sArguments)
{
    char sName[64];
    char sPart[64];
    char sValue[16];

    if (sscanf(sArguments, "%s%s%s", sName, sPart, sValue) < 3)
    {
        return "incorrect parameters  usage: gobsetlocalbinarymaterial GobName Value\n";
    }
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
    {
        return "Object not found.\n";
    }
    pGob->SetPartLocalMaterial(sPart, sValue);
    return "Success!\n";
}

// PC 0x005A13E0
void PartCloth::GetWorld(Vector& vPosition, Quaternion& qOrientation)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pMdlNode;
    vPosition = m_pPositions[pNode->m_nCenterVertex];
    qOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);
}
// PC 0x005A1450
void CAurRenderOptions::GetCharacterFadeDistanceDefault(float* pfNear, float* pfFar)
{
    *pfNear = 16.0f;
    *pfFar = 24.0f;
}
// PC 0x005A1470
void CAurRenderOptions::GetCharacterFadeDistance(float* pfNear, float* pfFar)
{
    *pfNear = characterfadenear;
    *pfFar = characterfadefar;
}
// PC 0x005A1490
void CAurRenderOptions::SetCharacterFadeDistance(float fNear, float fFar)
{
    fNear = max(0.0f, fNear);
    if (fNear + 0.0001f > fFar)
    {
        fFar = fNear + 0.0001f;
    }
    characterfadenear = fNear;
    characterfadefar = fFar * 2.0f;
}

// PC 0x005AA990
void Gob::CalculateDistance(Camera* pCamera)
{
    Vector vMinimum;
    Vector vMaximum;
    const Quaternion& qCamera = pCamera->m_qOrientation;
    Matrix matrix = (-qCamera * m_qOrientation).getmatrix();
    GetRotatedAABB(matrix, m_vLooseBoundingBoxMinimum, m_vLooseBoundingBoxMaximum, vMinimum, vMaximum);
    Vector vOffset = m_vPosition - pCamera->m_vPosition;
    vOffset = -qCamera * vOffset;
    vMinimum += vOffset;
    vMaximum += vOffset;
    if ((vMinimum.m_fZ < 0.0f && vMaximum.m_fZ > 0.0f) || (vMinimum.m_fZ > 0.0f && vMaximum.m_fZ < 0.0f))
    {
        m_fDistance = 0.0f;
    }
    else
    {
        float fNear = (float)fabs(vMinimum.m_fZ);
        float fFar = (float)fabs(vMaximum.m_fZ);
        m_fDistance = fNear < fFar ? fNear : fFar;
    }
    if (m_pBehavior && m_pBehavior->AsBehaviorAttach())
    {
        CAurBehaviorAttach* pAttach = m_pBehavior->AsBehaviorAttach();
        ((Gob*)(CAurObject*)pAttach->m_pParent)->CalculateDistance(pCamera);
    }
}
// PC 0x005AACF0
void Gob::CalculateLOD()
{
    if (!AurGetGobLODEnabled())
    {
        m_fLODDistance = 0.0f;
        m_fLODAlpha = 1.0f;
        return;
    }
    if (m_pBehavior && m_pBehavior->AsBehaviorAttach())
    {
        CAurBehaviorAttach* pAttach = m_pBehavior->AsBehaviorAttach();
        Gob* pParent = (Gob*)(CAurObject*)pAttach->m_pParent;
        pParent->CalculateLOD();
        m_fLODDistance = pParent->m_fLODDistance;
        m_fLODAlpha = pParent->m_fLODAlpha;
        return;
    }
    float fDistance;
    fDistance = m_fLODDistance = m_fDistance;
    float fSize = magnitude(m_vLooseBoundingBoxMaximum - m_vLooseBoundingBoxMinimum);
    if (fSize > 3.52f)
    {
        m_fLODDistance /= fSize / 3.52f;
    }
    if (!(IsCharacter() || IsAlternateShadowCaster()) ||
        !GetLODFadingEnabled() || fDistance < characterfadenear)
    {
        m_fLODAlpha = 1.0f;
    }
    else if (fDistance > characterfadefar)
    {
        m_fLODAlpha = 0.0f;
    }
    else
    {
        m_fLODAlpha = (characterfadefar - fDistance) / (characterfadefar - characterfadenear);
    }
}

// PC 0x005A14F0
void Gob::SetLODFadingEnabled(bool bEnabled)
{
    if (bEnabled)
        SetObjectFlags(GOB_FLAG_LOD_FADING);
    else
        ClearObjectFlags(GOB_FLAG_LOD_FADING);
}
// PC 0x005A1510
bool Gob::GetLODFadingEnabled() const
{
    return GetObjectFlags(GOB_FLAG_LOD_FADING);
}
// PC 0x005A1520
float Gob::GetLODDistance()
{
    return m_fLODDistance;
}
// PC 0x005A1530
float Gob::GetTotalAlpha()
{
    return m_fLODAlpha * m_fModAlpha * m_fAlpha;
}
// PC 0x005A1550
void Gob::SetMotionTrail(BOOL bEnable)
{
    if (bEnable && m_nMotionTrailFrame < 0)
    {
        m_vMotionTrailPosition[0] = m_vPosition;
        m_nMotionTrailFrame = 0;
        m_qMotionTrailOrientation[0] = m_qOrientation;
    }
    else
    {
        m_nMotionTrailFrame = -1;
    }
}

// PC 0x005B18E0
void Gob::GraftShadowModel(char* sModel)
{
    List<Part*> lstParts;
    MakeInlinePartList(m_pRootPart, lstParts);
    if (m_pShadowGraft)
    {
        g_pShadowGraftManager->DeleteReference(m_pShadowGraft);
    }
    if (sModel && stricmp(sModel, "NULL") && strlen(sModel))
    {
        m_pShadowGraft = g_pShadowGraftManager->GetShadowGraft(this, sModel);
        if (m_pShadowGraft)
        {
            for (int i = 0; i < lstParts.m_nCount; i++)
            {
                Part* pPart = lstParts[i];
                pPart->m_pShadowPart = m_pShadowGraft->GetShadowPart(pPart->m_pMdlNode->m_nNodeID);
                if (pPart->m_pShadowPart &&
                    stricmp(pPart->m_pMdlNode->TranslateNodeName(), pPart->m_pShadowPart->m_pMdlNode->TranslateNodeName()))
                {
                    pPart->m_pShadowPart = NULL;
                }
            }
        }
    }
    else
    {
        m_pShadowGraft = NULL;
        for (int i = 0; i < lstParts.m_nCount; i++)
        {
            lstParts[i]->m_pShadowPart = NULL;
        }
    }
}

// PC 0x005A15C0
void Gob::SetShadowScale(float fScale)
{
    m_fShadowScale = fScale;
}

char* findgobname(char* sArguments)
{
    if (sArguments == NULL || sArguments[0] == 0)
    {
        return "findgobname <modelname>";
    }

    bool bFound = false;
    char* sBuffer = g_sConsoleBuffer;
    for (int i = 0; i < gobs.m_nCount; i++)
    {
        Gob* pGob = gobs[i];
        if (pGob->m_pModel != NULL && stricmp(pGob->m_pModel->m_sName, sArguments) == 0)
        {
            int nLength = strlen(pGob->m_sName);
            if (sBuffer + nLength + 10 - g_sConsoleBuffer < 1024)
            {
                if (bFound)
                {
                    *sBuffer++ = ' ';
                }
                memcpy(sBuffer, pGob->m_sName, nLength);
                sBuffer += nLength;
                *sBuffer = 0;
                bFound = true;
            }
        }
    }
    if (!bFound)
    {
        return "No gob with given model name";
    }
    return g_sConsoleBuffer;
}

char* getgobfrommodel(char* sArguments)
{
    for (int i = 0; i < gobs.m_nCount; i++)
    {
        Gob* pGob = gobs[i];
        if (pGob->m_pModel != NULL && stricmp(pGob->m_pModel->m_sName, sArguments) == 0)
        {
            return pGob->m_sName;
        }
    }
    return "NULL";
}

char* getmodelname(char* sArguments)
{
    if (sArguments == NULL)
    {
        return "getmodelname <gobname>";
    }
    Gob* pGob = FindGob(sArguments);
    if (pGob == NULL)
    {
        return "Could not find gob.";
    }
    if (pGob->m_pModel == NULL)
    {
        return "Gob has no model";
    }
    return pGob->m_pModel->m_sName;
}

// PC 0x005B1A40
void Gob::SetupShadowGraftBones()
{
    if (m_pShadowGraft)
    {
        List<Part*> lstParts;
        MakeInlinePartList(m_pRootPart, lstParts);
        for (int i = 0; i < lstParts.m_nCount; i++)
        {
            Part* pPart = lstParts[i];
            if (pPart->m_pShadowPart)
            {
                pPart->m_pShadowPart->m_vPosition = pPart->m_vPosition;
                pPart->m_pShadowPart->m_qOrientation = pPart->m_qOrientation;
            }
        }
    }
}

// PC 0x005A15D0
void Gob::BillBoard(Camera* pCamera)
{
    MdlNodeGob* pNode = m_pPartGob->m_pMdlNode->AsMdlNodeGob();
    Vector vCamera = cmul(pCamera->m_vPosition - m_vPosition, pNode->m_vBillBoardAxis);
    float fRoll = Roll(m_qOrientation);
    m_qOrientation = YawPitchRoll(Yaw(m_qOrientation), Pitch(m_qOrientation), 0.0f);
    Quaternion qRotation = RotationArc(m_qOrientation.ydir(), vCamera);
    m_qOrientation = qRotation * m_qOrientation;
    m_qOrientation = YawPitchRoll(Yaw(m_qOrientation), Pitch(m_qOrientation), fRoll);
}

void Gob::OnAddedToRenderBucket()
{
}
// PC 0x005A1810
bool Gob::IsSelector()
{
    if (m_pModel)
    {
        char bSelector = m_pModel->m_Classification.m_bSelector;
        if (bSelector)
        {
            return true;
        }
    }
    return false;
}

// PC 0x005AAE70
void Gob::ISRDoPreRendering(Scene* pScene, float fDistance)
{
    if (GetObjectFlags(GOB_FLAG_PROCESS))
    {
        ProcessGob();
    }
    if (m_pPartGob != NULL && m_pPartGob->m_pMdlNode->AsMdlNodeGob()->m_bBillBoardGob)
    {
        BillBoard(CurrentCamera);
    }
    int nAffectType;
    if ((m_pModel != NULL && (char)m_pModel->m_Classification.m_bNoSceneAmbient) || IsShadowedRoomGob())
    {
        nAffectType = 1;
    }
    else
    {
        nAffectType = 2;
    }
    pScene->m_pLightManager->SetupVolumeAffectingLights(m_vPosition, m_fReserved1E8);
    pScene->m_pLightManager->SortAndPrioritizeLights(m_vPosition);
    pScene->m_pLightManager->FadeIlluminationLightsInOut(fDistance, 3, nAffectType, m_pLightContainer);
    SetupRimLighting(pScene->m_pLightManager);
}

// PC 0x005A1830
bool Gob::ISRShouldTestVisibility()
{
    return GetObjectFlags(GOB_FLAG_TEST_VISIBILITY) && ShouldWeCheckVisibilityHACK() && m_pModel && !IsSelector();
}
// PC 0x005A18B0
void Gob::ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    GetLooseBoundingBox(vMinimum, vMaximum);
}
// PC 0x005A18C0
void Gob::ISRRender(Scene* pScene)
{
    pScene->m_pLightManager->SetupRenderLights(m_pLightContainer);
    if (m_pModel && IsSelector())
    {
        D3DRender::Disable(Aurora::ENABLE_DEPTH_TEST);
    }
    Render();
    if (m_pModel && IsSelector())
    {
        D3DRender::Enable(Aurora::ENABLE_DEPTH_TEST);
    }
    m_vPreviousPosition = m_vPosition;
}

void Gob::ISRDoPostRendering()
{
}
// PC 0x005A19C0
bool Gob::ISRIsEffect()
{
    return m_pModel && m_pModel->m_Classification.m_bEmitterBounds;
}
// PC 0x005A19E0
bool Gob::ISRIsTransparent()
{
    return m_fLODAlpha * m_fModAlpha * m_fAlpha < 0.999f || GetObjectFlags(GOB_FLAG_TRANSPARENT);
}
// PC 0x005A1A20
float Gob::ISRGetDistance()
{
    return m_fDistance;
}

// PC 0x005AAF80
bool Gob::GetAnimatedGobPositionOffset(Vector* pOffset)
{
    bool bResult = false;
    PartGob* pPartGob = FindPartGob(m_pRootPart);
    if (pPartGob && pOffset)
    {
        *pOffset = pPartGob->m_vPosition;
        bResult = true;
    }
    return bResult;
}
// PC 0x005AAFC0
bool Gob::SetAnimatedGobPositionOffset(const Vector& vOffset)
{
    bool bResult = false;
    PartGob* pPartGob = FindPartGob(m_pRootPart);
    if (pPartGob)
    {
        pPartGob->m_vPosition = vOffset;
        bResult = true;
    }
    return bResult;
}
// PC 0x005AB000
bool Gob::GetAnimatedGobOrientationOffset(Quaternion* pOffset)
{
    bool bResult = false;
    PartGob* pPartGob = FindPartGob(m_pRootPart);
    if (pPartGob && pOffset)
    {
        *pOffset = pPartGob->m_qOrientation;
        bResult = true;
    }
    return bResult;
}
// PC 0x005AB040
bool Gob::SetAnimatedGobOrientationOffset(const Quaternion& qOffset)
{
    bool bResult = false;
    PartGob* pPartGob = FindPartGob(m_pRootPart);
    if (pPartGob)
    {
        pPartGob->m_qOrientation = qOffset;
        bResult = true;
    }
    return bResult;
}
// PC 0x005AB080
void AurSetWeaponStreakEnabled(CAurObject* pObject, bool bEnabled)
{
    Gob* pGob = (Gob*)pObject;
    float fScale = bEnabled ? 1.0f : 0.0f;
    for (int i = 0; i < pGob->m_lstWeaponTrails.m_nCount; i++)
    {
        PartWeaponTrail* pTrail = pGob->m_lstWeaponTrails[i]->AsPartWeaponTrail();
        if (pTrail)
            pTrail->m_fScale = fScale;
    }
}

PartAABB* GetFirstAABBRecursive(Part* pPart)
{
    PartAABB* pAABB = pPart->AsPartAABB();
    if (pAABB != NULL)
    {
        return pAABB;
    }
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        pAABB = GetFirstAABBRecursive(pPart->m_lstChildren[i]);
        if (pAABB != NULL)
        {
            return pAABB;
        }
    }
    return NULL;
}

PartAABB* GetFirstAABB(CAurObject* pObject)
{
    Gob* pGob = (Gob*)pObject;
    if (pGob->m_pRootPart == NULL)
    {
        return NULL;
    }
    return GetFirstAABBRecursive(pGob->m_pRootPart);
}

PartAABB::PartAABB(MdlNode* pNode) : PartTriMesh(pNode)
{
}

void PartAABB::BeginVertexAccess()
{
}

void PartAABB::EndVertexAccess()
{
}
// PC 0x005AB0D0
Vector* PartAABB::GetVertex(int nIndex)
{
    return &((MdlNodeAABB*)m_pMdlNode)->m_lVertices[nIndex];
}

char* outputmodel(char* sArguments)
{
    char* sName = GetToken(&sArguments);
    Model* pModel = FindModel(sName);
    if (pModel == NULL)
    {
        return "FAILURE";
    }

    char sModelFile[64];
    char sVertexFile[64];
    safesprintf(sModelFile, sizeof(sModelFile), "%s%s", sName, ".mdl");
    safesprintf(sVertexFile, sizeof(sVertexFile), "%s%s", sName, ".mdx");
    FILE* pModelFile = fopen(sModelFile, "wb");
    FILE* pVertexFile = fopen(sVertexFile, "wb");
    bool bWritten = IODispatcher::GetRef()->Write(pModel, pModelFile, pVertexFile);
    fclose(pModelFile);
    fclose(pVertexFile);
    if (!bWritten)
    {
        return "FAILURE";
    }
    return "SUCCESS";
}

char* converttobinary(char* sArguments)
{
    char sModelName[MAX_PATH];
    char sCurrentDirectory[MAX_PATH];
    WIN32_FIND_DATA cFindData;
    char* sPattern = GetToken(&sArguments);
    char* sDirectory = GetToken(&sArguments);

    g_pMaterialLibrary->m_bBinarize = true;
    GetCurrentDirectory(MAX_PATH, sCurrentDirectory);
    if (sPattern[0] == 0)
    {
        return "FAILURE";
    }
    if (sDirectory[0] == 0)
    {
        return "FAILURE";
    }

    memset(&cFindData, 0, sizeof(cFindData));
    HANDLE hFind = FindFirstFile(sPattern, &cFindData);
    char* sResult = "Finished";
    if (hFind != INVALID_HANDLE_VALUE)
    {
        do
        {
            safestrcpy(sModelName, cFindData.cFileName, sizeof(sModelName));
            sModelName[strlen(sModelName) - 4] = 0;
            spawn(sModelName);

            int i;
            for (i = strlen(sModelName - 5); i > -1; i--)
            {
                if (sModelName[i] == '\\' || sModelName[i] == '/')
                {
                    break;
                }
            }

            if (!SetCurrentDirectory(sDirectory))
            {
                FindClose(hFind);
                return "FAILURE";
            }
            outputmodel(&sModelName[i + 1]);
            g_pMaterialLibrary->OutputBinaryMaterials(sDirectory, OUTPUT_CUSTOM_MATERIALS);
            SetCurrentDirectory(sCurrentDirectory);
        } while (FindNextFile(hFind, &cFindData));
        if (GetLastError() != ERROR_NO_MORE_FILES)
        {
            sResult = "FAILURE";
        }
    }
    FindClose(hFind);
    return sResult;
}

