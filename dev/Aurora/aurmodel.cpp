#include "aurora.h"
#include "aurtexman.h"
#include "aurmodel.h"

#include "aurscene.h"
#include "aurparse.h"
#include "aurconsole.h"
#include "aurbehavior.h"
#include "aurtrigger.h"
#include "aurrenderdx.h"
#include "partcollision.h"

#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <xmmintrin.h>

#define AURMODEL_DEBUG 0

int countmaxfaces = 0;
int countboxes = 0;
int countnode = 0;
int countmodelnodes = 0;
int countpart = 0;
int counttrimesh = 0;
int g_nCountOfGobs = 0;
int g_nSpawnedGobs = 0;
char* hitpartname = 0;
List<Model*> Models;
List<Gob*> gobs;

int aabbhitcheckcpu = 1;
int exportmembers = 1;
float characterfadenear = 16.0f;
float characterfadefar = 24.0f;
int rendercollisionvolumes = 0;
int enableselectors = 1;

static MdlNodeTriMesh* aabb_mesh;
static CHitInfo* aabb_hitinfo;
static int aabb_direction_heuristic = 0;

const char MaxTree::MAXTREE_BASE_ID = 1;
const char MaxTree::MAXTREE_MODEL_ID = 2;
const char MaxTree::MAXTREE_ANIMATION_ID = 5;

const int MdlNode::MDLNODE_BASE_ID = 0x00001;
const int MdlNode::MDLNODE_EMITTER_ID = 0x00005;
const int MdlNode::MDLNODE_LIGHT_ID = 0x00003;
const int MdlNode::MDLNODE_TRIMESH_ID = 0x00021;
const int MdlNode::MDLNODE_GOB_ID = 0x01001;
const int MdlNode::MDLNODE_SKIN_ID = 0x00061;
const int MdlNode::MDLNODE_AABB_ID = 0x00221;
const int MdlNode::MDLNODE_CAMERA_ID = 0x00009;
const int MdlNode::MDLNODE_REFERENCE_ID = 0x00011;
const int MdlNode::MDLNODE_TRIGGER_ID = 0x00401;
const int MdlNode::MDLNODE_WEAPONTRAIL_ID = 0x00821;
const int MdlNode::MDLNODE_COLLISION_ID = 0x02001;
const int MdlNode::MDLNODE_COLLISIONSPHERE_ID = 0x06001;
const int MdlNode::MDLNODE_COLLISIONCAPSULE_ID = 0x0a001;
const int MdlNode::MDLNODE_COLLISIONLOZENGE_ID = 0x22001;
const int MdlNode::MDLNODE_CLOTH_ID = 0x04021;
const int MdlNode::MDLNODE_DANGLYBONE_ID = 0x20001;
const int MdlNode::MDLNODE_ANIM_ID = 0x40001;

#pragma inline_recursion(on)
#pragma inline_depth(10)

Part* FindPart(Part* pPart, char* sName);
static int FindGobIdx(char* sName);
Gob* FindGob(char* sName);
void PartSetFog(Part* pPart, bool bFog);
int PartSetCanDownSample(Part* pPart, char bCanDownSample);
void AurSetWeaponStreakEnabled(CAurObject* pObject, bool bEnabled);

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
    pTexIndices[0] = pIndices[0];
    pTexIndices[1] = pIndices[1];
    pTexIndices[2] = pIndices[2];
}
// PC 0x0059CF20
MaxFace::MaxFace()
{
    ++countmaxfaces;
    m_nSurfaceType = 0;
}
// PC 0x0059CF40
MaxFace::~MaxFace()
{
    --countmaxfaces;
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
// PC 0x0059CFB0
int MaxTreeParseField(void* pTree, char* szField)
{
    return ((MaxTree*)pTree)->InternalParseField(szField);
}
// PC 0x0059CFE0
int MaxTree::GetType()
{
    return m_nType & TYPE_MASK;
}
// PC 0x0059CFF0
int ModelParseField(void* pModel, char* szField)
{
    return ((Model*)pModel)->InternalParseField(szField);
}
// PC 0x0059D000
int Model::AddRef(Gob* pGob)
{
    return ++m_nReferenceCount;
}
// PC 0x0059D010
MdlNodeAABB* MdlNode::AsMdlNodeAABB()
{
    if ((m_nNodeType & MDLNODE_AABB_ID) == MDLNODE_AABB_ID)
        return (MdlNodeAABB*)this;
    else
        return 0;
}
// PC 0x0059D030
MdlNodeGob* MdlNode::AsMdlNodeGob()
{
    if ((m_nNodeType & MDLNODE_GOB_ID) == MDLNODE_GOB_ID)
        return (MdlNodeGob*)this;
    else
        return 0;
}
// PC 0x0059D050
MdlNodeCollision* MdlNode::AsMdlNodeCollision()
{
    if ((m_nNodeType & MDLNODE_COLLISION_ID) == MDLNODE_COLLISION_ID)
        return (MdlNodeCollision*)this;
    else
        return 0;
}
// PC 0x0059D070
MdlNodeCollisionSphere* MdlNode::AsMdlNodeCollisionSphere()
{
    if ((m_nNodeType & MDLNODE_COLLISIONSPHERE_ID) == MDLNODE_COLLISIONSPHERE_ID)
        return (MdlNodeCollisionSphere*)this;
    else
        return 0;
}
// PC 0x0059D090
MdlNodeCollisionCapsule* MdlNode::AsMdlNodeCollisionCapsule()
{
    if ((m_nNodeType & MDLNODE_COLLISIONCAPSULE_ID) == MDLNODE_COLLISIONCAPSULE_ID)
        return (MdlNodeCollisionCapsule*)this;
    else
        return 0;
}
// PC 0x0059D0B0
MdlNodeCollisionLozenge* MdlNode::AsMdlNodeCollisionLozenge()
{
    if ((m_nNodeType & MDLNODE_COLLISIONLOZENGE_ID) == MDLNODE_COLLISIONLOZENGE_ID)
        return (MdlNodeCollisionLozenge*)this;
    else
        return 0;
}
// PC 0x0059D0D0
MdlNodeCamera* MdlNode::AsMdlNodeCamera()
{
    if ((m_nNodeType & MDLNODE_CAMERA_ID) == MDLNODE_CAMERA_ID)
        return (MdlNodeCamera*)this;
    else
        return 0;
}
// PC 0x0059D0E0
MdlNodeCloth* MdlNode::AsMdlNodeCloth()
{
    if ((m_nNodeType & MDLNODE_CLOTH_ID) == MDLNODE_CLOTH_ID)
        return (MdlNodeCloth*)this;
    else
        return 0;
}
// PC 0x0059D100
MdlNodeWeaponTrail* MdlNode::AsMdlNodeWeaponTrail()
{
    if ((m_nNodeType & MDLNODE_WEAPONTRAIL_ID) == MDLNODE_WEAPONTRAIL_ID)
        return (MdlNodeWeaponTrail*)this;
    else
        return 0;
}
// PC 0x0059D120
MdlNodeEmitter* MdlNode::AsMdlNodeEmitter()
{
    if ((m_nNodeType & MDLNODE_EMITTER_ID) == MDLNODE_EMITTER_ID)
        return (MdlNodeEmitter*)this;
    else
        return 0;
}
// PC 0x0059D130
MdlNodeLight* MdlNode::AsMdlNodeLight()
{
    if ((m_nNodeType & MDLNODE_LIGHT_ID) == MDLNODE_LIGHT_ID)
        return (MdlNodeLight*)this;
    else
        return 0;
}
// PC 0x0059D140
MdlNodeReference* MdlNode::AsMdlNodeReference()
{
    if ((m_nNodeType & MDLNODE_REFERENCE_ID) == MDLNODE_REFERENCE_ID)
        return (MdlNodeReference*)this;
    else
        return 0;
}
// PC 0x0059D150
MdlNodeSkin* MdlNode::AsMdlNodeSkin()
{
    if ((m_nNodeType & MDLNODE_SKIN_ID) == MDLNODE_SKIN_ID)
        return (MdlNodeSkin*)this;
    else
        return 0;
}
// PC 0x0059D160
MdlNodeTriMesh* MdlNode::AsMdlNodeTriMesh()
{
    if ((m_nNodeType & MDLNODE_TRIMESH_ID) == MDLNODE_TRIMESH_ID)
        return (MdlNodeTriMesh*)this;
    else
        return 0;
}
// PC 0x0059D170
MdlNodeDanglyBone* MdlNode::AsMdlNodeDanglyBone()
{
    if ((m_nNodeType & MDLNODE_DANGLYBONE_ID) == MDLNODE_DANGLYBONE_ID)
        return (MdlNodeDanglyBone*)this;
    else
        return 0;
}
// PC 0x0059D190
MdlNodeAnim* MdlNode::AsMdlNodeAnim()
{
    if ((m_nNodeType & MDLNODE_ANIM_ID) == MDLNODE_ANIM_ID)
        return (MdlNodeAnim*)this;
    else
        return 0;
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
// PC 0x0059D350
unsigned char MdlNodeTriMesh::HasTangentBases()
{
    return m_TangentBases != -1;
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
int MdlNodeWeaponTrail::IsAdditiveBlend()
{
    return m_nTrailFlags & WEAPONTRAIL_ADDITIVE_BLEND;
}
// PC 0x0059D3B0
int MdlNodeWeaponTrail::IsSplines()
{
    return (m_nTrailFlags & WEAPONTRAIL_SPLINES) != 0;
}
// PC 0x0059D3C0
void PartCloth::Move(Vector& vPosition, Quaternion& qOrientation)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pNode;
    for (int i = 0; i < pNode->m_nVertexCount; i++)
    {
        Vector vVertex = qOrientation * pNode->m_pVertexPositions[i] + vPosition;
        m_pPositions[i] = vVertex;
        m_pNormals[i] = Vector(0.0f, 0.0f, 1.0f);
        m_pOldPositions[i] = vVertex;
    }
}
// PC 0x0059D5D0
void PartCloth::Translate(Vector& vOffset)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pNode;
    for (int i = 0; i < pNode->m_nVertexCount; i++)
    {
        m_pPositions[i] += vOffset;
        m_pOldPositions[i] += vOffset;
    }
}
// PC 0x0059D650
void PartCloth::MoveToPartSpace(Vector& vPosition, Quaternion& qOrientation)
{
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pNode;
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
    MdlNodeCloth* pNode = (MdlNodeCloth*)m_pNode;
    for (int i = 0; i < pNode->m_nVertexCount; i++)
    {
        m_pPositions[i] = qOrientation * m_pPositions[i] + vPosition;
        m_pNormals[i] = qOrientation * m_pNormals[i];
        m_pOldPositions[i] = qOrientation * m_pOldPositions[i] + vPosition;
    }
}
// PC 0x0059DE20
void MdlNodeTriMesh_PostProcess::SetHasTexIndices(int nChannel)
{
    m_nTexIndexFlags |= 1 << nChannel;
}
// PC 0x0059DE40
int MdlNodeTriMesh_PostProcess::HasTexIndices(int nChannel) const
{
    return (m_nTexIndexFlags & (1 << nChannel)) != 0;
}
// PC 0x0059DE60
char MdlNodeTriMesh::HasUVAnimInfo()
{
    return m_bHasUVAnimInfo;
}
// PC 0x0059DE70
bool MdlNodeTriMesh::IsLightMapped()
{
    return m_bLightMapped;
}
// PC 0x0059DE80
bool MdlNodeTriMesh::IsBackgroundGeometry()
{
    return m_bBackground;
}
// PC 0x0059DE90
bool MdlNodeTriMesh::IsBeaming()
{
    return m_bBeaming;
}
// PC 0x0059DEA0
bool MdlNodeTriMesh::IsMarkedRenderable()
{
    return m_bRender;
}
// PC 0x0059DEB0
void MdlNodeTriMesh::SetHasUVAnimInfo(bool bSet)
{
    if (bSet)
        m_bHasUVAnimInfo = 1;
    else
        m_bHasUVAnimInfo = 0;
}
// PC 0x0059DED0
void MdlNodeTriMesh::SetIsLightMapped(bool bSet)
{
    if (bSet)
        m_bLightMapped = 1;
    else
        m_bLightMapped = 0;
}
// PC 0x0059DEF0
void MdlNodeTriMesh::SetIsBackgroundGeometry(bool bSet)
{
    if (bSet)
        m_bBackground = 1;
    else
        m_bBackground = 0;
}
// PC 0x0059DF10
void MdlNodeTriMesh::SetIsBeaming(bool bSet)
{
    if (bSet)
        m_bBeaming = 1;
    else
        m_bBeaming = 0;
}
// PC 0x0059DF30
void MdlNodeTriMesh::SetIsMarkedRenderable(bool bSet)
{
    if (bSet)
        m_bRender = 1;
    else
        m_bRender = 0;
}
// PC 0x0059DF50
void Part::ResetDefaultValues()
{
    m_vPosition = m_pNode->m_vPosition;
    m_qOrientation = m_pNode->m_qOrientation;
    m_fScale = m_pNode->m_fScale;
}
// PC 0x0059DF90
void PartLight::OnGobCreated()
{
    m_pAurObject->m_bHasLights = 1;
}
// PC 0x0059DFA0
void PartLight::ResetDefaultValues()
{
    MdlNodeLight* pNode = (MdlNodeLight*)m_pNode;
    m_nReserved54 = pNode->m_nReserved88;
    m_nReserved74 = pNode->m_nReserved84;
    m_nReserved70 = pNode->m_nReserved80;
    m_nReserved94 = pNode->m_nReserved94;
    m_vColor = pNode->m_vColor;
    m_vReserved5C = pNode->m_vReservedA4;
    m_vReservedA4 = pNode->m_vReservedB0;
    m_fReserved50 = pNode->m_fReservedBC;
    m_fReserved58 = pNode->m_fReservedC0;
    m_fReserved6C = pNode->m_fReservedC4;
    m_fReserved90 = pNode->m_fReservedC8;
    m_fReservedB0 = pNode->m_fReservedCC;
    m_fReservedB4 = pNode->m_fReservedD0;
    m_fReserved68 = pNode->m_fReservedD4;
    Part::ResetDefaultValues();
}
// PC 0x0059E0A0
void PartGob::ResetDefaultValues()
{
    MdlNodeGob* pNode = (MdlNodeGob*)m_pNode;
    m_fReserved44 = pNode->m_fReserved50;
    m_fReserved4C = pNode->m_fReserved4C;
    m_fReserved48 = pNode->m_fReserved54;
    Part::ResetDefaultValues();
}
// PC 0x0059E100
void PartTriMesh::ResetDefaultValues()
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pNode;
    m_fAlpha = pNode->m_fReserved10C;
    m_vReserved5C = pNode->m_vReserved100;
    m_fReserved74 = pNode->m_fReserved110;
    Part::ResetDefaultValues();
}
// PC 0x0059E170
void Part::GetWorld(Vector& vPosition, Quaternion& qOrientation)
{
    Part* pPart = this;
    vPosition = Vector(0.0f, 0.0f, 0.0f);
    qOrientation = Quaternion(1.0f, 0.0f, 0.0f, 0.0f);

    Gob* pGob = m_pAurObject;
    if (pGob == 0)
    {
        vPosition = m_vPosition;
        qOrientation = m_qOrientation;
        return;
    }

    do
    {
        _mm_prefetch((char*)&pPart->m_pParent->m_vPosition, _MM_HINT_T0);
        if ((pPart->m_pNode->m_nNodeType & MdlNode::MDLNODE_GOB_ID) != MdlNode::MDLNODE_GOB_ID)
        {
            vPosition = pPart->m_vPosition + pPart->m_qOrientation * (vPosition * pPart->m_fScale);
            qOrientation = pPart->m_qOrientation * qOrientation;
        }
        pPart = pPart->m_pParent;
    } while (pPart != 0);

    vPosition = pGob->m_vPosition + pGob->m_qOrientation * (vPosition * pGob->m_fScale);
    qOrientation = pGob->m_qOrientation * qOrientation;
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
// PC 0x0059EB50
void Gob::GetBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    vMinimum = m_vBoundingBoxMinimum;
    vMaximum = m_vBoundingBoxMaximum;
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
// PC 0x0059F320
bool PartTriMesh::SetLocalMaterial(CBaseMaterial* pMaterial)
{
    CBaseMaterial* pOldMaterial = m_pLocalMaterial;
    if (pOldMaterial)
    {
        pOldMaterial->m_nRefCount--;
        if (pOldMaterial->m_nRefCount == 0)
        {
            delete m_pLocalMaterial;
        }
    }
    m_pLocalMaterial = pMaterial;
    if (pMaterial)
    {
        pMaterial->m_nRefCount++;
    }
    return 1;
}
// PC 0x0059F370
void PartTriMesh::SetMaterialAmbient(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials,
                                     Vector& vAmbient)
{
    if (m_pLocalMaterial == 0 && !CreateLocalMaterial(lstMaterials, lstNodeMaterials))
    {
        return;
    }
    m_pLocalMaterial->m_vAmbient = vAmbient;
}
// PC 0x0059F3D0
void PartTriMesh::SetMaterialCubeMultiplier(List<CBaseMaterial*>& lstMaterials,
                                            List<CNodeMaterial*>& lstNodeMaterials,
                                            float fMultiplier)
{
    if (m_pLocalMaterial == 0 && !CreateLocalMaterial(lstMaterials, lstNodeMaterials))
    {
        return;
    }
    m_pLocalMaterial->SetCubeMultiplier(fMultiplier);
}
// PC 0x0059F450
void PartTriMesh::SetMaterialDecalMultiplier(List<CBaseMaterial*>& lstMaterials,
                                             List<CNodeMaterial*>& lstNodeMaterials,
                                             Vector& vMultiplier)
{
    if (m_pLocalMaterial == 0 && !CreateLocalMaterial(lstMaterials, lstNodeMaterials))
    {
        return;
    }
    m_pLocalMaterial->m_vDecalMultiplier = vMultiplier;
}
// PC 0x0059F4B0
void PartTriMesh::SetMaterialFresnel(List<CBaseMaterial*>& lstMaterials,
                                     List<CNodeMaterial*>& lstNodeMaterials,
                                     float fFresnel)
{
    if (m_pLocalMaterial == 0 && !CreateLocalMaterial(lstMaterials, lstNodeMaterials))
    {
        return;
    }
    m_pLocalMaterial->SetFalloff(fFresnel);
}
// PC 0x0059F520
void PartTriMesh::SetMaterialBumpCoordMultiplier(List<CBaseMaterial*>& lstMaterials,
                                                 List<CNodeMaterial*>& lstNodeMaterials,
                                                 float fMultiplier)
{
    if (m_pLocalMaterial == 0 && !CreateLocalMaterial(lstMaterials, lstNodeMaterials))
    {
        return;
    }
    m_pLocalMaterial->SetBumpCoordMultiplier(fMultiplier);
}
// PC 0x0059F590
void Gob::SetColorShifting(Vector vColor, float fAlpha, int nFlags)
{
    m_vColor = vColor;
    m_fAlpha = fAlpha;
    m_bColorShifting = magnitudesqr(m_vColor) > 0.0f || fAlpha != 0.0f;
    if (nFlags)
    {
        DoIDEvent(AURORA_EVENT_COLOR_SHIFTING, 0);
    }
}
// PC 0x0059F620
void Gob::SetIllumination(Vector vColor, int nFlags)
{
    m_vIllumination = vColor;
    m_bIllumination = 1;
    if (nFlags)
    {
        DoIDEvent(AURORA_EVENT_ILLUMINATION, 0);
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
// PC 0x0059F6F0
int Part::HitCheckGeom(const Vector& vStart, Vector& vEnd, Vector* pHit,
                       CHitInfo* pHitInfo, float fRadius)
{
    return 0;
}
// PC 0x0059F700
void Gob::GetMinimumBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    GetMinimumBoundingBox();
    vMinimum = m_vBoundingBoxMinimum;
    vMaximum = m_vBoundingBoxMaximum;
}
// PC 0x005A04B0
void Gob::GetLooseBoundingSphere(Vector& vPosition, float& fRadius)
{
    vPosition = m_vPosition + (m_vLooseBoundingBoxMinimum + m_vLooseBoundingBoxMaximum) / 2.0f;
    fRadius = magnitude(m_vLooseBoundingBoxMaximum - m_vLooseBoundingBoxMinimum);
}
// PC 0x005A05D0
int PartTriMesh::GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius,
                                   AuroraBoundsType nType)
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pNode;
    if (equal(pNode->m_vMinimum, pNode->m_vMaximum) || m_fAlpha < 0.001)
    {
        return 0;
    }
    vMinimum = pNode->m_vMinimum;
    vMaximum = pNode->m_vMaximum;
    return 2;
}
// PC 0x005A0640
int PartSkin::GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius,
                                AuroraBoundsType nType)
{
    MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pNode;
    if (equal(pNode->m_vMinimum, pNode->m_vMaximum) || m_fAlpha < 0.001)
    {
        return 0;
    }
    float fLength = magnitude(pNode->m_vMaximum - pNode->m_vMinimum);
    vMinimum = (pNode->m_vMinimum + pNode->m_vMaximum) / 2.0f;
    fRadius = fLength * 0.5f * 1.15f;
    return 3;
}
// PC 0x005A0720
int PartCloth::GetBoundsThisPart(Vector& vMinimum, Vector& vMaximum, float& fRadius,
                                 AuroraBoundsType nType)
{
    if (m_fAlpha < 0.001)
    {
        return 0;
    }
    if (equal(m_vMinimum, m_vMaximum))
    {
        MdlNodeTriMesh* pNode = (MdlNodeTriMesh*)m_pNode;
        Quaternion qOrientation;
        GetWorld(vMinimum, qOrientation);
        fRadius = pNode->m_fSphereRadius;
        return 3;
    }
    vMinimum = m_vMinimum;
    vMaximum = m_vMaximum;
    return 2;
}
// PC 0x005A07F0
int Gob::ReplaceTexture(char* sOld, char* sNew)
{
    return ReplaceAllTextures(sNew);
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
// PC 0x005A0870
CAurBehavior* Gob::GetBehavior(int nIndex)
{
    if (nIndex == -1 || (m_pBehavior && m_pBehavior->GetType() == nIndex))
    {
        return m_pBehavior;
    }
    return 0;
}
// PC 0x005A08B0
CAurObject* Gob::HitCheckHack(Vector vStart, Vector vEnd, Vector* pHit)
{
    return HitCheck(vStart, vEnd, pHit, 0);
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
        m_pBehavior = 0;
        m_bDeleteBehavior = 0;
    }
}
// PC 0x005A0960
CAurBehavior* Gob::AttachToObject(CAurObject* pObject, char* sPart, int nFlags, int nType)
{
    if (pObject)
    {
        CAurPart* pPart = ((Gob*)pObject)->GetPart(sPart);
        if (pPart)
        {
            return AttachToPart(pObject, pPart, nFlags, nType);
        }
    }
    SetBehavior(0, 1);
    return 0;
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
// PC 0x005A0D20
int Gob::SetPartPosition(char* sPart, Vector vPosition,
                         Quaternion qOrientation)
{
    Part* pPart = GetPart(sPart);
    if (pPart == 0)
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
    if (pPart == 0)
    {
        return 0;
    }

    Vector vPosition;
    Quaternion qOrientation;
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
    if (pPart == 0)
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
    if (pPart == 0)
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
// PC 0x005A11D0
void Gob::BehaviorMessage(char* sMessage)
{
    if (m_pBehavior)
    {
        m_pBehavior->Message(sMessage);
    }
}
// PC 0x005A11F0
void MdlNodeDanglyBone::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    MdlNode::InternalPostProcess(nPass, pRoot);
    if (nPass == 0)
    {
        m_fInversePeriod = m_fPeriod == 0.0f ? 0.0f : 1.0f / m_fPeriod;
        float fAngle = m_fAngle * 0.017453292f;
        m_fAngle = (float)cos(fAngle);
        m_fSinAngle = (float)sin(fAngle) * m_fDisplacement;
    }
}
// PC 0x005A1250
void Gob::SetModAlpha(float fAlpha)
{
    if (fAlpha < 0.0f || fAlpha > 1.0f)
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
        DoIDEvent(AURORA_EVENT_MOD_ALPHA, 0);
    }
}
// PC 0x005A1340
void Gob::SetLocalMaterial(unsigned int nMaterial)
{
    char sMaterial[32];
    safesprintf(sMaterial, 32, "%d/n", nMaterial);
    SetLocalMaterial(sMaterial);
}
// PC 0x005A1390
void Gob::SetPartLocalMaterial(char* sPart, unsigned int nMaterial)
{
    char sMaterial[32];
    safesprintf(sMaterial, 32, "%d\n", nMaterial);
    SetPartLocalMaterial(sPart, sMaterial);
}
// PC 0x005A13E0
void PartCloth::GetWorld(Vector& vPosition, Quaternion& qOrientation)
{
    vPosition = m_pPositions[((MdlNodeCloth*)m_pNode)->m_nCenterVertex];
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
    if (fNear < 0.0f)
    {
        fNear = 0.0f;
    }
    if (fNear + 0.0001f > fFar)
    {
        fFar = fNear + 0.0001f;
    }
    characterfadenear = fNear;
    characterfadefar = fFar * 2.0f;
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
void Gob::SetMotionTrail(int bEnable)
{
    if (bEnable && m_nMotionTrailFrame < 0)
    {
        m_vMotionTrailPosition = m_vPosition;
        m_nMotionTrailFrame = 0;
        m_qMotionTrailOrientation = m_qOrientation;
    }
    else
    {
        m_nMotionTrailFrame = -1;
    }
}
// PC 0x005A15C0
void Gob::SetShadowScale(float fScale)
{
    m_fShadowScale = fScale;
}
// PC 0x005A1810
bool Gob::IsSelector()
{
    return m_pModel && m_pModel->m_Classification.m_bSelector;
}
// PC 0x005A1830
int Gob::ISRShouldTestVisibility()
{
    return GetObjectFlags(GOB_FLAG_TEST_VISIBILITY) && !GetObjectFlags(GOB_FLAG_IN_CUTSCENE) &&
           !GetObjectFlags(GOB_FLAG_CUTSCENE_ACTOR) && !IsAlternateShadowCaster() && !IsAllRooms() &&
           m_pModel && !IsSelector();
}
// PC 0x005A18B0
void Gob::ISRGetBoundingBox(Vector& vMinimum, Vector& vMaximum)
{
    GetLooseBoundingBox(vMinimum, vMaximum);
}
// PC 0x005A19C0
int Gob::ISRIsEffect()
{
    return m_pModel && m_pModel->m_Classification.m_bEmitterBounds;
}
// PC 0x005A19E0
int Gob::ISRIsTransparent()
{
    return m_fLODAlpha * m_fModAlpha * m_fAlpha < 0.999f || GetObjectFlags(GOB_FLAG_TRANSPARENT);
}
// PC 0x005A1A20
float Gob::ISRGetDistance()
{
    return m_fDistance;
}
// PC 0x005A2660
MaxTree::~MaxTree()
{
}
// PC 0x005A2720
Model* MaxTree::AsModel()
{
    return (m_nType & TYPE_MASK) == MAXTREE_MODEL_ID ? (Model*)this : 0;
}
// PC 0x005A2730
Animation* MaxTree::AsAnimation()
{
    return (m_nType & TYPE_MASK) == MAXTREE_ANIMATION_ID ? (Animation*)this : 0;
}
// PC 0x005A2740
MdlNode::MdlNode(char* sName)
{
    m_pParentNode = 0;
    m_nNodeID = 0;
    m_nNodeType = MDL_NODE_HEADER;
    ++countnode;
    m_vPosition = Vector();
    m_qOrientation = Quaternion();
    m_fScale = 1.0f;
    m_fReserved38 = 1.0e10f;
    ++countmodelnodes;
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
// PC 0x005A2C40
void MdlNode::InternalDestructor()
{
    int i = m_lChildren.m_nCount;
    while (i != 0)
        m_lChildren[--i]->DestructorDispatch();
    --countnode;
}
// PC 0x005A2C70
void MdlNodeTriMesh::InternalDestructor()
{
    if (m_pVertexData)
    {
        delete m_pVertexData;
        m_pVertexData = 0;
    }
    g_pMaterialLibrary->Delete(m_pNodeMaterial);
    m_pNodeMaterial = 0;
    MdlNode::InternalDestructor();
}
// PC 0x005A2CE0
void MdlNodeLight::InternalDestructor()
{
    for (int i = 0; i < m_lstTextures.m_nCount; i++)
    {
        AurTextureRelease(m_lstTextures[i]);
        m_lstTextures[i] = 0;
    }
    MdlNode::InternalDestructor();
}
// PC 0x005A2E70
Part* FindPart(Part* pPart, char* sName)
{
    if (pPart == 0)
        return 0;
    if (sName == 0)
        return 0;
    if (stricmp(pPart->Name(), sName) == 0)
        return pPart;
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        Part* pChild = pPart->m_lstChildren[i];
        Part* pFound = FindPart(pChild, sName);
        if (pFound)
            return pFound;
    }
    return 0;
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
// PC 0x005A3220
Part::Part(MdlNode* pNode)
{
    m_pNode = pNode;
    m_fScale = 1.0f;
    m_bIncludeChildBounds = 0;
    m_pParent = 0;
    m_pAurObject = 0;
    m_nInstanceState = 0;
    m_pMaterial = 0;
    ++countpart;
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
    return 0;
}
// PC 0x005A3370
PartGob* Gob::FindPartGob(Part* pPart)
{
    PartGob* pPartGob = 0;
    if (pPart)
    {
        if (pPart->AsPartGob())
            return pPart->AsPartGob();
        for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
        {
            pPartGob = FindPartGob(pPart->m_lstChildren[i]);
            if (pPartGob)
                break;
        }
    }
    return pPartGob;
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
// PC 0x005A39B0
void Gob::EnableInViewVolume()
{
    bool bWasInViewVolume = GetObjectFlags(GOB_FLAG_IN_VIEW_VOLUME);
    SetObjectFlags(GOB_FLAG_IN_VIEW_VOLUME);
    if (!bWasInViewVolume)
    {
        DoIDEvent(AURORA_EVENT_VIEW_VOLUME, 0);
        if (m_pBehavior)
        {
            CAurBehaviorAttach* pAttach = m_pBehavior->AsBehaviorAttach();
            if (pAttach)
                ((Gob*)(CAurObject*)pAttach->m_pParent)->EnableInViewVolume();
        }
    }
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
    for (int i = 0; i < m_lstAttachments.m_nCount; ++i)
    {
        m_lstAttachments[i]->SetObjectScale(m_fScale, false);
    }
    return true;
}
// PC 0x005AA8F0
int Gob::GetSceneBucket()
{
    if (m_pScene == 0)
        return 0;
    for (int nBucket = 0; nBucket < Scene::NUM_OBJECT_LISTS; nBucket++)
    {
        if (m_pScene->m_alstObjects[nBucket].Contains(this))
            return nBucket;
    }
    return 0;
}
// PC 0x005AA940
bool Gob::SetPartLocalMaterial(char* sPart, char* sMaterial)
{
    PartTriMesh* pMesh = FindPart(m_pRootPart, sPart)->AsPartTriMesh();
    if (pMesh == 0)
        return false;
    CBaseMaterial* pMaterial = g_pMaterialLibrary->LoadLocalMaterial(sMaterial);
    pMesh->SetLocalMaterial(pMaterial);
    return true;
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
// PC 0x005AB0D0
Vector* PartAABB::GetVertex(int nIndex)
{
    return &((MdlNodeAABB*)m_pNode)->m_pVertices[nIndex];
}
// PC 0x005AB3C0
char* Part::Name()
{
    if (m_pNode && m_pNode->m_pModel && m_pNode->m_pModel->AsModel())
        return m_pNode->m_pModel->AsModel()->m_lNames[m_pNode->m_nIndex];
    return "";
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
inline void MdlNodeLight::BinaryInternalDestructor()
{
    for (int i = 0; i < m_lstTextures.m_nCount; i++)
    {
        AurTextureRelease(m_lstTextures[i]);
        m_lstTextures[i] = 0;
    }
}
// PC 0x005AB4E0
void MaxTree::FreeTheFreeList()
{
    for (int i = 0; i < m_lFreeNodes.m_nCount; ++i)
    {
        m_lFreeNodes[i]->AsMdlNodeLight()->BinaryInternalDestructor();
    }
    m_lFreeNodes.SetSize(0);

    for (int j = 0; j < m_lFreeTokens.m_nCount; ++j)
    {
        D3DRender::DeletePool(m_lFreeTokens[j]);
        m_lFreeTokens[j] = D3DRender::INVALID_POOL;
    }
    m_lFreeTokens.SetSize(0);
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
// PC 0x005AC800
float PartTriMesh::GetTextureAngle()
{
    return m_fTextureAngle;
}
// PC 0x005AC9B0
PartGob::PartGob(MdlNode* pNode)
    : Part(pNode)
{
    m_fReserved44 = 1.0f;
    m_fReserved4C = 1.0f;
    m_fReserved48 = 1.0f;
    m_bReserved50 = 1;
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
