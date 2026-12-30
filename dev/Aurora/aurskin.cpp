#include "../Math3D/ssevector.h"
#include "aurora.h"
#include "aurtexman.h"
#include "aurmodel.h"

#include "aurscene.h"
#include "aurmaterial.h"
#include "aurdraw.h"
#include "aurglext.h"
#include "aurvertexprog.h"
#include "aurrenderdx.h"
#include "aurdxpool.h"
#include "aurskin.h"
#include <string.h>

#pragma inline_recursion(on)
#pragma inline_depth(10)



void RenderBase(PartTriMesh* pPart);
void RenderEnvironmentMapped(PartTriMesh* pPart, bool bFog);
void RenderLightMapped(PartTriMesh* pPart);
void RenderFabric(PartTriMesh* pPart);
void RenderGlazeEnv(PartTriMesh* pPart, bool bLightMapped);
void RenderGlaze(PartTriMesh* pPart, bool bLightMapped);
void RenderGlazeLightMappedEnvPass(PartTriMesh* pPart, bool bLightMapped);
void RenderGlazeLightMapped(PartTriMesh* pPart, bool bLightMapped);
void RenderBumpedIrradiance(PartTriMesh* pPart);
void RenderFlatRimLight(PartTriMesh* pPart);
void RenderFlatRimLightTintMask(PartTriMesh* pPart);
void RenderIrradianceSphereMapped(PartTriMesh* pPart, bool bLightMapped);
void RenderIrradianceSphereMappedLight(PartTriMesh* pPart, bool bLightMapped);
void RenderFlatNonTextured(PartTriMesh* pPart);
void RenderFlatDecal(PartTriMesh* pPart);
void RenderFabricLightMapped(PartTriMesh* pPart);

// Skin drawing switches.
extern const int cachelastrenderpath;
extern const int forcedoublesided;
extern const int enabledoublesided;
int usebumpdiffuse = 1;
int usebumpspecular = 1;

// PC 0x00629340
Part* MdlNodeSkin::InternalCreateInstance()
{
    Part* pPart = new PartSkin(this);
    pPart->ResetDefaultValues();
    return pPart;
}

static unsigned long RequestSkinPool(unsigned long nSize, unsigned long* pnPool)
{
    return D3DRender::RequestPool(Aurora::POOL_VERTEX, nSize, AurDirectX::RequestPoolManager::POOL_DYNAMIC | AurDirectX::RequestPoolManager::POOL_COLOR, 0, pnPool);
}

template <class T> static void Copy(TightList<T>& lstTo, const List<T>& lstFrom)
{
    lstTo.SetSize(lstFrom.m_nCount);
    for (int i = 0; i < lstFrom.m_nCount; i++)
    {
        lstTo.m_pList[i] = lstFrom.m_pList[i];
    }
}

// PC 0x00629DC0
void GatherBones(Part* pPart, List<Vector>& tbones, List<Quaternion>& qbones,
                 const Vector& vTranslation, const Quaternion& qRotation)
{
    int nIndex = tbones.m_nCount;
    tbones.Add(vTranslation + qRotation * pPart->m_vPosition);
    qbones.Add(qRotation * pPart->m_qOrientation);
    for (int i = 0; i < pPart->m_lstChildren.m_nCount; i++)
    {
        GatherBones(pPart->m_lstChildren[i], tbones, qbones, tbones[nIndex], qbones[nIndex]);
    }
}
// PC 0x0062AB60
void GatherBonesFromNode(MdlNode* pNode, List<Vector>& tbones, List<Quaternion>& qbones,
                         Vector vTranslation, Quaternion qRotation)
{
    vTranslation = vTranslation + qRotation * pNode->m_vPosition;
    qRotation = qRotation * pNode->m_qOrientation;
    tbones.Add(vTranslation);
    qbones.Add(qRotation);
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        GatherBonesFromNode(pNode->m_lChildren[i], tbones, qbones, vTranslation, qRotation);
    }
}

// PC 0x0062E0E0
template <class T> void Copy(List<T>& lstTo, const T* pFrom, int nCount)
{
    lstTo.SetSize(nCount);
    for (int i = 0; i < nCount; i++)
    {
        lstTo.m_pList[i] = pFrom[i];
    }
}

template <class T> void Copy(List<T>& lstTo, const TightList<T>& lstFrom)
{
    Copy(lstTo, lstFrom.m_pList, lstFrom.m_nCount);
}

int FindPartIndexDFS(Part* pPart, char* sPartName)
{
    List<Part*> lstParts;
    if (stricmp("root", sPartName) == 0)
    {
        return 0;
    }
    MakeInlinePartList(pPart, lstParts);
    for (int i = 0; i < lstParts.GetSize(); i++)
    {
        if (stricmp(lstParts[i]->Name(), sPartName) == 0)
        {
            return i;
        }
    }
    return -1;
}

// PC 0x0062C130
int FindNodeIndexDFS(MdlNode* pNode, const char* sNodeName)
{
    List<MdlNode*> lstNodes;
    int i;

    if (stricmp("root", sNodeName) == 0)
    {
        return 0;
    }

    MakeInlineNodeList(pNode, lstNodes);

    for (i = 0; i < lstNodes.GetSize(); i++)
    {
        if (stricmp(lstNodes[i]->TranslateNodeName(), sNodeName) == 0)
        {
            return i;
        }
    }

    return -1;
}

// PC 0x0062F3A0
void MdlNodeSkin::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    MdlNode::InternalPostProcess(nPass, pRoot);
    if (nPass == 0)
    {
        if (m_nVertexCount <= 0)
        {
            if (!VerifyValidTriMeshDataDispatch())
            {
                m_lstSkinWeights.SetSize(0);
                RemoveTemporaryArraysDispatch();
                return;
            }
            PostProcessAsciiVertices();
            CreateProcessedVerticesDispatch();
            BuildIndexArrays();
            CalculatePlaneValues();

            int bTangentSpace = 0;
            VertexData* pVertex = m_pPostProcess->m_lstVertices[0];
            m_nVertexFormat |= VERTEX_FORMAT_POSITION | VERTEX_FORMAT_NORMAL;
            m_nPositionOffset = 0;
            m_nNormalOffset = 12;
            int nOffset = 24;
            if (m_pPostProcess->m_lVertexAlphas.GetSize() > 0)
            {
                m_nVertexFormat |= VERTEX_FORMAT_ALPHA;
                m_nAlphaOffset = nOffset;
                nOffset += 4;
            }
            if (pVertex->HasTexture(1))
            {
                m_nTextureCount++;
                m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD0;
                m_nTexCoord0Offset = nOffset;
                nOffset += 8;
            }
            if (pVertex->HasTexture(2))
            {
                m_nTextureCount++;
                m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD1;
                m_nTexCoord1Offset = nOffset;
                nOffset += 8;
            }
            if (pVertex->HasTexture(4))
            {
                m_nTextureCount++;
                m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD2;
                m_nTexCoord2Offset = nOffset;
                nOffset += 8;
            }
            if (pVertex->HasTexture(8))
            {
                m_nTextureCount++;
                m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD3;
                m_nTexCoord3Offset = nOffset;
                nOffset += 8;
            }
            if (m_pNodeMaterial != NULL && m_pNodeMaterial->HasBumpMap())
            {
                m_nVertexFormat |= VERTEX_FORMAT_TANGENT_SPACE;
                m_TangentBases = nOffset;
                bTangentSpace = 1;
                nOffset += 36;
            }
            m_nSkinWeightOffset = nOffset;
            nOffset += 16;
            m_nBoneIndexOffset = nOffset;
            m_nVertexStride = nOffset + 8;
            if (bTangentSpace)
            {
                CalculateTangentSpaceBasis();
            }
            RemoveTemporaryArraysDispatch();
        }
    }
    else if (m_lstSkinWeights.GetSize() != 0)
    {
        PostProcessBones(pRoot);
    }
}

// PC 0x0062E120
void MdlNodeSkin::PostProcessBones(MdlNode* pAttachRoot)
{
    List<Quaternion> qbones;
    List<Vector> tbones;
    MdlNode* pRoot = m_pModel->m_pRootNode;
    List<MdlNode*> lstRootChildren;

    if (pAttachRoot != NULL)
    {
        Copy(lstRootChildren, pRoot->m_lChildren);
        pRoot->m_lChildren.m_pList = NULL;
        pRoot->m_lChildren.allocate(0);
        pRoot->m_lChildren.Add(pAttachRoot);
    }

    MdlNode* pNode = this;
    const Quaternion& qNode = m_qOrientation;
    Vector vTranslation = -qNode * -m_vPosition;
    Quaternion qRotation = -qNode;
    while (pNode->m_pParentNode != NULL)
    {
        pNode = pNode->m_pParentNode;
        Vector vRotated = qRotation * (-pNode->m_qOrientation * -pNode->m_vPosition);
        vTranslation = vTranslation + vRotated;
        qRotation = qRotation * -pNode->m_qOrientation;
    }
    GatherBonesFromNode(pNode, tbones, qbones, vTranslation, qRotation);

    int i;
    for (i = 0; i < tbones.m_nCount; i++)
    {
        m_lstTBoneRefInv.Add(-qbones[i] * -tbones[i]);
        m_lstQBoneRefInv.Add(-qbones[i]);
    }
    for (i = 0; i < m_lstSkinWeights.m_nCount; i++)
    {
        if (m_lstSkinWeights[i].m_anBoneIndices[0] == -1)
        {
            const char* sNodeName = m_lstSkinWeights[i].m_apBones[0];
            m_lstSkinWeights[i].m_anBoneIndices[0] = FindNodeIndexDFS(pNode, sNodeName);
            sNodeName = m_lstSkinWeights[i].m_apBones[1];
            m_lstSkinWeights[i].m_anBoneIndices[1] = FindNodeIndexDFS(pNode, sNodeName);
            sNodeName = m_lstSkinWeights[i].m_apBones[2];
            m_lstSkinWeights[i].m_anBoneIndices[2] = FindNodeIndexDFS(pNode, sNodeName);
            sNodeName = m_lstSkinWeights[i].m_apBones[3];
            m_lstSkinWeights[i].m_anBoneIndices[3] = FindNodeIndexDFS(pNode, sNodeName);
        }
    }
    List<MdlNode*> lstNodes;
    MakeInlineNodeList(pRoot, lstNodes);
    m_nBoneMap = lstNodes.m_nCount;
    m_pnBoneMap = new short[lstNodes.GetSize()];
    for (i = 0; i < lstNodes.m_nCount; i++)
    {
        m_pnBoneMap[i] = -1;
    }

    unsigned char* pPool = (unsigned char*)D3DRender::LockPool(m_pModel->AsModel()->GetVertexPool(), 0, 0, D3DLOCK_DISCARD);
    unsigned char* pVertices = pPool + m_nVertexOffset;
    int nBones = 0;
    for (int nVertex = 0; nVertex < m_nVertexCount; nVertex++)
    {
        unsigned char* pVertex = pVertices + nVertex * m_nVertexStride;
        SkinVertexWeight& weight = m_lstSkinWeights[nVertex];
        for (int k = 0; k < 4; k++)
        {
            float fWeight = weight.m_afWeights[k];
            int nBone = UNMAPPED_BONE;
            if (fWeight != 0.0f)
            {
                int nNode = weight.m_anBoneIndices[k];
                nBone = m_pnBoneMap[nNode];
                if (nBone == UNMAPPED_BONE)
                {
                    m_pnBoneMap[nNode] = nBones;
                    nBone = nBones++;
                    if (nBone >= VertexProgram::GetMaxNumBonesPerSkin())
                    {
                        nBone = 0;
                    }
                    else
                    {
                        m_anBoneRemap[nBone] = nNode;
                    }
                }
            }
            if (nBone == UNMAPPED_BONE)
            {
                ((unsigned short*)(pVertex + m_nBoneIndexOffset))[k] = VertexProgram::GetStartingConstantForBone(0);
                ((float*)(pVertex + m_nSkinWeightOffset))[k] = 0.0f;
            }
            else
            {
                ((unsigned short*)(pVertex + m_nBoneIndexOffset))[k] = VertexProgram::GetStartingConstantForBone(nBone);
                ((float*)(pVertex + m_nSkinWeightOffset))[k] = fWeight;
            }
        }
    }
    m_lstSkinWeights.SetSize(0);
    D3DRender::UnlockPool(m_pModel->AsModel()->GetVertexPool());

    if (pAttachRoot != NULL)
    {
        pRoot->m_lChildren.SetSize(0);
        Copy(pRoot->m_lChildren, lstRootChildren);
    }
}

// PC 0x0062EE80
void MdlNodeSkin::InternalCreateProcessedVertices()
{
    List<int> lstPositions;
    int i;

    m_lFaces.SetSize(m_pPostProcess->m_lFaces.m_nCount);
    for (i = 0; i < m_pPostProcess->m_lFaces.m_nCount; i++)
    {
        m_lFaces[i].m_nSurfaceType = m_pPostProcess->m_lFaces[i].m_nSurfaceType;
    }

    for (i = 0; i < m_pPostProcess->m_lFaces.m_nCount; i++)
    {
        for (int nCorner = 0; nCorner < 3; nCorner++)
        {
            int nPosition = m_pPostProcess->m_lFaces[i].m_pVertexIndices[nCorner];
            Vector* pPosition = &m_pPostProcess->m_lPositions[nPosition];
            Vector* pTexture0 = m_pPostProcess->HasTexIndices(0)
                ? &m_pPostProcess->m_lTextureCoordinates0[m_pPostProcess->m_lFaces[i].m_pTexIndices0[nCorner]] : NULL;
            Vector* pTexture1 = m_pPostProcess->HasTexIndices(1)
                ? &m_pPostProcess->m_lTextureCoordinates1[m_pPostProcess->m_lFaces[i].m_pTexIndices1[nCorner]] : NULL;
            Vector* pTexture2 = m_pPostProcess->HasTexIndices(2)
                ? &m_pPostProcess->m_lTextureCoordinates2[m_pPostProcess->m_lFaces[i].m_pTexIndices2[nCorner]] : NULL;
            Vector* pTexture3 = m_pPostProcess->HasTexIndices(3)
                ? &m_pPostProcess->m_lTextureCoordinates3[m_pPostProcess->m_lFaces[i].m_pTexIndices3[nCorner]] : NULL;
            Vector* pNormal = &m_pPostProcess->m_lNormals[m_pPostProcess->m_lFaces[i].m_pNormalIndices[nCorner]];
            float* pfAlpha = 0;
            if (m_pPostProcess->m_lVertexAlphas.m_nCount > 0)
            {
                pfAlpha = &m_pPostProcess->m_lVertexAlphas[nPosition];
            }

            VertexData* pVertex = new VertexData(*pPosition, *pNormal, pTexture0, pTexture1, pTexture2, pTexture3,
                                                 NULL, pfAlpha);
            int bFound = FALSE;
            for (int nVertex = 0; nVertex < m_pPostProcess->m_lstVertices.m_nCount; nVertex++)
            {
                if (*m_pPostProcess->m_lstVertices[nVertex] == *pVertex)
                {
                    delete pVertex;
                    m_lFaces[i].m_anVertexIndices[nCorner] = nVertex;
                    bFound = TRUE;
                    break;
                }
            }
            if (!bFound)
            {
                m_lFaces[i].m_anVertexIndices[nCorner] = m_pPostProcess->m_lstVertices.m_nCount;
                m_pPostProcess->m_lstVertices.Add(pVertex);
                lstPositions.Add(nPosition);
            }
        }
    }
    m_nVertexCount = m_pPostProcess->m_lstVertices.m_nCount;

    List<SkinVertexWeight> lstSkinWeights(m_lstSkinWeights);
    m_lstSkinWeights.m_nCount = 0;
    m_lstSkinWeights.SetSize(lstPositions.m_nCount);
    for (i = 0; i < lstPositions.m_nCount; i++)
    {
        m_lstSkinWeights[i] = lstSkinWeights[lstPositions[i]];
    }

    if (AsMdlNodeAABB() == NULL)
    {
        i = m_lFaces.m_nCount;
        while (i--)
        {
            MaxFace& face = m_lFaces[i];
            if (face.m_anVertexIndices[0] == face.m_anVertexIndices[1] ||
                face.m_anVertexIndices[0] == face.m_anVertexIndices[2] ||
                face.m_anVertexIndices[1] == face.m_anVertexIndices[2])
            {
                m_lFaces.DelIndex(i);
            }
        }
    }
}

void RenderSoftwareSkin(PartSkin* pPart)
{
}

// PC 0x006296C0
void ExecuteSkinTransforms(MdlNodeSkin* pNode, List<Vector>& tbones, List<Matrix>& rbones, PartSkin* pPart)
{
    static unsigned long currSizePoolCoords = pNode->m_nVertexCount;
    static unsigned long vertexToken = RequestSkinPool(currSizePoolCoords * sizeof(Vector), &vertexToken);
    static unsigned long normalToken = RequestSkinPool(currSizePoolCoords * sizeof(Vector), &normalToken);

    unsigned long nVertexCount = pNode->m_nVertexCount;
    if (nVertexCount > currSizePoolCoords)
    {
        currSizePoolCoords = nVertexCount;
        D3DRender::ResizePool(vertexToken, sizeof(Vector) * currSizePoolCoords);
        D3DRender::ResizePool(normalToken, sizeof(Vector) * currSizePoolCoords);
    }
    Vector* pCoords = (Vector*)D3DRender::LockPool(vertexToken, 0, 0, D3DLOCK_DISCARD);
    Vector* pNormals = (Vector*)D3DRender::LockPool(normalToken, 0, 0, D3DLOCK_DISCARD);
    unsigned long nPool = pNode->m_pModel->AsModel()->GetVertexPool();
    unsigned char* pVertices = (unsigned char*)D3DRender::LockPool(nPool, 0, 0, D3DLOCK_DISCARD);

    Vector coord;
    Vector normal;
    Vector newcoord;
    Vector newnormal;
    nPool = pNode->m_nIndexPool;
    unsigned short* pIndices = (unsigned short*)D3DRender::LockPool(nPool, 0, 0, D3DLOCK_READONLY);
    for (int i = 0; i < pNode->m_nIndexCount; i++)
    {
        unsigned short nVertex = pIndices[i];
        Vector* pPosition = (Vector*)(pVertices + pNode->m_nVertexOffset +
            nVertex * pNode->m_nVertexStride + pNode->m_nPositionOffset);
        Vector* pNormal = (Vector*)(pVertices + pNode->m_nVertexOffset +
            nVertex * pNode->m_nVertexStride + pNode->m_nNormalOffset);
        coord = *pPosition;
        normal = *pNormal;
        newcoord.m_fX = newcoord.m_fY = newcoord.m_fZ = 0.0f;
        newnormal.m_fX = newnormal.m_fY = newnormal.m_fZ = 0.0f;
        for (int k = 0; k < 4; k++)
        {
            float* pWeights = (float*)(pVertices + pNode->m_nVertexOffset +
                nVertex * pNode->m_nVertexStride + pNode->m_nSkinWeightOffset);
            float fWeight = pWeights[k];
            if (fWeight != 0.0f)
            {
                unsigned short* pBoneIndices = (unsigned short*)(pVertices + pNode->m_nVertexOffset +
                    nVertex * pNode->m_nVertexStride + pNode->m_nBoneIndexOffset);
                int nBone = pNode->m_anBoneRemap[pBoneIndices[k]];
                newcoord += fWeight * (tbones[nBone] + rbones[nBone] * coord);
                newnormal += fWeight * (rbones[nBone] * normal);
            }
        }
        pCoords[nVertex].m_fX = newcoord.m_fX;
        pCoords[nVertex].m_fY = newcoord.m_fY;
        pCoords[nVertex].m_fZ = newcoord.m_fZ;
        pNormals[nVertex].m_fX = newnormal.m_fX;
        pNormals[nVertex].m_fY = newnormal.m_fY;
        pNormals[nVertex].m_fZ = newnormal.m_fZ;
    }
    D3DRender::UnlockPool(pNode->m_nIndexPool);
    D3DRender::UnlockPool(vertexToken);
    D3DRender::UnlockPool(normalToken);
    nPool = pNode->m_pModel->AsModel()->m_nVertexPool;
    D3DRender::UnlockPool(nPool);

    if (pNode->m_nTextureCount > 0)
    {
        D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    }
    else
    {
        D3DRender::DisableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
    }
    int nCount;
    switch (pNode->m_nTextureCount)
    {
    case 4:
        D3DRender::SetActiveTexture(3);
        nCount = pNode->m_nVertexCount;
        nPool = pNode->m_pModel->AsModel()->m_nVertexPool;
        D3DRender::SetTexCoordBuffer(pNode->m_nVertexStride, pNode->m_nVertexOffset + pNode->m_nTexCoord3Offset,
                                     nPool, nCount);
    case 3:
        D3DRender::SetActiveTexture(2);
        nCount = pNode->m_nVertexCount;
        nPool = pNode->m_pModel->AsModel()->m_nVertexPool;
        D3DRender::SetTexCoordBuffer(pNode->m_nVertexStride, pNode->m_nVertexOffset + pNode->m_nTexCoord2Offset,
                                     nPool, nCount);
    case 2:
        D3DRender::SetActiveTexture(1);
        nCount = pNode->m_nVertexCount;
        nPool = pNode->m_pModel->AsModel()->m_nVertexPool;
        D3DRender::SetTexCoordBuffer(pNode->m_nVertexStride, pNode->m_nVertexOffset + pNode->m_nTexCoord1Offset,
                                     nPool, nCount);
    case 1:
        D3DRender::SetActiveTexture(0);
        nCount = pNode->m_nVertexCount;
        nPool = pNode->m_pModel->AsModel()->m_nVertexPool;
        D3DRender::SetTexCoordBuffer(pNode->m_nVertexStride, pNode->m_nVertexOffset + pNode->m_nTexCoord0Offset,
                                     nPool, nCount);
    }
    D3DRender::SetNormalBuffer(sizeof(Vector), 0, normalToken, pNode->m_nVertexCount);
    D3DRender::SetVertexBuffer(sizeof(Vector), 0, vertexToken, pNode->m_nVertexCount);

    CBaseMaterial* pMaterial;
    if (pPart->m_pLocalMaterial != NULL)
    {
        pMaterial = pPart->m_pLocalMaterial;
    }
    else
    {
        pMaterial = pNode->m_pNodeMaterial;
    }
    if ((pPart->m_pAurObject != NULL && pPart->m_pAurObject->m_pEnvironmentMap != NULL) || pMaterial->HasEnvMap())
    {
        RenderEnvironmentMapped(pPart, false);
    }
    else
    {
        RenderBase(pPart);
    }
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_TEXTURE_COORD);
}

// PC 0x0062C280
void RenderSkinned(PartSkin* pPart)
{
    MdlNodeSkin* pNode = (MdlNodeSkin*)pPart->m_pMdlNode;

    static List<Quaternion> qbones(0);
    static List<Matrix> rbones(0);
    static List<Vector> tbones(0);

    qbones.m_nCount = 0;
    rbones.m_nCount = 0;
    tbones.m_nCount = 0;

    Part* pRoot = pPart;
    Vector vTranslation = -pRoot->m_qOrientation * -pRoot->m_vPosition;
    Quaternion qRotation = -pRoot->m_qOrientation;
    while (pRoot->m_pParent != NULL)
    {
        pRoot = pRoot->m_pParent;
        vTranslation = vTranslation + qRotation * (-pRoot->m_qOrientation * -pRoot->m_vPosition);
        qRotation = qRotation * -pRoot->m_qOrientation;
    }

    GatherBones(pRoot, tbones, qbones, vTranslation, qRotation);
    for (int i = 0; i < tbones.m_nCount; i++)
    {
        tbones[i] = tbones[i] + qbones[i] * pNode->m_lstTBoneRefInv[i];
        qbones[i] = qbones[i] * pNode->m_lstQBoneRefInv[i];
        rbones.Add(qbones[i].getmatrix());
    }

    static Vector coord;
    static Vector normal;
    ExecuteSkinTransforms(pNode, tbones, rbones, pPart);
}

// INFERRED: from the K2 library's text; the Android library has the three (0x31f8e0, 0x31f920, 0x31f960)
char* usebumpdiffuseonly(char* sArguments)
{
    usebumpdiffuse = 1;
    usebumpspecular = 0;
    return "Displaying only diffuse highlights on bumpmapped objects.";
}

char* usebumpspecularonly(char* sArguments)
{
    usebumpdiffuse = 0;
    usebumpspecular = 1;
    return "Displaying only specular highlights on bumpmapped objects.";
}

char* usebumpspecularanddiffuse(char* sArguments)
{
    usebumpdiffuse = 1;
    usebumpspecular = 1;
    return "Displaying both specular and diffuse highlights on bumpmapped objects.";
}

// The bones of the skin being drawn, shared with the shadow projection.
List<Quaternion> g_qbones;
List<Vector> g_tbones;
SkinBoneRow g_vbones[SKIN_BONE_CONSTANT_COUNT];

// PC 0x0062CB90
void RenderSkinnedVP(PartSkin* pPart)
{
    MdlNodeSkin* pNode = (MdlNodeSkin*)pPart->m_pMdlNode;
    int bSoftwareSkinning = RenderSystem::r_settings.m_bSoftwareSkinning;
    D3DRender::Enable(Aurora::ENABLE_VERTEX_PROGRAM);

    {
        static List<Quaternion>& qbones = g_qbones;
        static List<Vector>& tbones = g_tbones;

        Matrix mBone;
        Part* pRoot = pPart;
        if (pPart->m_pAurObject->GetObjectFlags(GOB_FLAG_GATHER_BONES))
        {
            while (pRoot->m_pParent != NULL)
            {
                pRoot = pRoot->m_pParent;
            }
            qbones.m_nCount = 0;
            tbones.m_nCount = 0;
            GatherBones(pRoot, tbones, qbones, Vector(), Quaternion());
            pPart->m_pAurObject->ClearObjectFlags(GOB_FLAG_GATHER_BONES);
        }

        pRoot = pPart;
        const Quaternion& qPart = pRoot->m_qOrientation;
        Vector vTranslation = -qPart * -pRoot->m_vPosition;
        Quaternion qRotation = -qPart;
        while (pRoot->m_pParent != NULL)
        {
            pRoot = pRoot->m_pParent;
            const Vector& vRotated = qRotation * (-pRoot->m_qOrientation * -pRoot->m_vPosition);
            vTranslation += vRotated;
            qRotation = qRotation * -pRoot->m_qOrientation;
        }

        int i;
        for (i = 0; i < pNode->m_nBoneMap; i++)
        {
            int nBone = pNode->m_pnBoneMap[i];
            if (nBone != UNMAPPED_BONE)
            {
                Vector& vRefInv = pNode->m_lstTBoneRefInv[i];
                Vector vLocal = tbones[i] + qbones[i] * vRefInv;
                const Vector& vRotated = qRotation * vLocal;
                Vector vBone = vTranslation + vRotated;
                AurDrawLine(vBone, tbones[i]);

                const Quaternion& qBone = qbones[i];
                const Quaternion& qRefInv = pNode->m_lstQBoneRefInv[i];
                const Quaternion& qLocal = qBone * qRefInv;
                mBone = (qRotation * qLocal).getmatrix();
                nBone = VertexProgram::GetStartingConstantForBone(nBone);
                _mm_store_ps((float*)&g_vbones[nBone++].m_vRow, SSEVector4(mBone.m_vFirst.m_fX, mBone.m_vSecond.m_fX, mBone.m_vThird.m_fX, vBone.m_fX));
                _mm_store_ps((float*)&g_vbones[nBone++].m_vRow, SSEVector4(mBone.m_vFirst.m_fY, mBone.m_vSecond.m_fY, mBone.m_vThird.m_fY, vBone.m_fY));
                _mm_store_ps((float*)&g_vbones[nBone].m_vRow, SSEVector4(mBone.m_vFirst.m_fZ, mBone.m_vSecond.m_fZ, mBone.m_vThird.m_fZ, vBone.m_fZ));
            }
        }
    }
    if (!bSoftwareSkinning)
    {
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(SKIN_BONE_FIRST_REGISTER, (float*)g_vbones,
                                                            SKIN_BONE_FIRST_COUNT);
        D3DRender::cm_lpd3dDevice->SetVertexShaderConstantF(SKIN_BONE_SECOND_REGISTER,
                                                            (float*)&g_vbones[SKIN_BONE_FIRST_COUNT],
                                                            SKIN_BONE_CONSTANT_COUNT - SKIN_BONE_FIRST_COUNT);
    }
    else
    {
        unsigned long* pPools = pNode->m_pModel->AsModel()->m_pnVertexPools;
        VertexStreams* pStreams = pNode->m_pVertexData;
        int nWeightStride = pStreams->m_anStride[1];
        int nVertexOffset = pStreams->m_anOffset[0];
        int nVertexSize = pStreams->m_anStride[0] * pNode->m_nVertexCount;
        float* pVertices = (float*)D3DRender::LockPool(pPools[2], nVertexOffset, nVertexSize, D3DLOCK_READONLY);
        unsigned long nWeightPool = pPools[5];
        int nWeightOffset = pStreams->m_anOffset[1];
        int nWeightSize = nWeightStride * pNode->m_nVertexCount;
        float* pWeights = (float*)D3DRender::LockPool(nWeightPool, nWeightOffset, nWeightSize, D3DLOCK_READONLY);
        float* pSkinned = (float*)D3DRender::BeginSoftwareSkinning();
        for (int nVertex = 0; nVertex < pNode->m_nVertexCount; nVertex++)
        {
            short* pBones = (short*)(pWeights + 4);
            F32vec4 vWeight(pWeights[0]);
            F32vec4 vRow0 = g_vbones[pBones[0]].m_vRow * vWeight;
            F32vec4 vRow1 = g_vbones[pBones[0] + 1].m_vRow * vWeight;
            F32vec4 vRow2 = g_vbones[pBones[0] + 2].m_vRow * vWeight;
            for (int k = 1; k < 3; k++)
            {
                if (pWeights[k] != 0.0f)
                {
                    int nConstant = pBones[1];
                    F32vec4 vBoneWeight(pWeights[k]);
                    vRow0 = vRow0 + g_vbones[nConstant].m_vRow * vBoneWeight;
                    vRow1 = vRow1 + g_vbones[nConstant + 1].m_vRow * vBoneWeight;
                    vRow2 = vRow2 + g_vbones[nConstant + 2].m_vRow * vBoneWeight;
                }
                pBones++;
            }
            SSEVector4 vPosition(pVertices[0], pVertices[1], pVertices[2], 1.0f);
            SSEVector4 vNormal(pVertices[3], pVertices[4], pVertices[5], 0.0f);
            SSEVector4 vX = vPosition * vRow0;
            SSEVector4 vY = vPosition * vRow1;
            SSEVector4 vZ = vPosition * vRow2;
            SSEVector4 vNormalX = vNormal * vRow0;
            SSEVector4 vNormalY = vNormal * vRow1;
            SSEVector4 vNormalZ = vNormal * vRow2;
            pSkinned[0] = vX.Sum();
            pSkinned[1] = vY.Sum();
            pSkinned[2] = vZ.Sum();
            pSkinned[3] = vNormalX.Sum();
            pSkinned[4] = vNormalY.Sum();
            pSkinned[5] = vNormalZ.Sum();
            pSkinned += 6;
            pVertices += 6;
            pWeights += 8;
        }
        D3DRender::UnlockPool(pPools[2]);
        D3DRender::UnlockPool(pPools[5]);
        D3DRender::EndSoftwareSkinning();
    }

    CBaseMaterial* pMaterial;
    if (pPart->m_pLocalMaterial != NULL)
    {
        pMaterial = pPart->m_pLocalMaterial;
    }
    else
    {
        pMaterial = pNode->m_pNodeMaterial;
    }

    if (cachelastrenderpath == 0 || currentscene->m_nShadowGobCount != 2)
    {
        float afConstant[4];
        D3DRender::SetVertexShaderConstant(16, 0.0f, 2.0f, 3.0f, 1.0f);
        D3DRender::SetVertexShaderConstant(17, 0.0f, 0.0f, 0.0f, 0.5f);
    }
    if (enabledoublesided != 0 && ((pMaterial != NULL && pMaterial->m_bDoublesided) || forcedoublesided != 0))
    {
        D3DRender::Disable(Aurora::ENABLE_CULL_FACE);
    }

    int nRenderPath = RENDER_FLAT;
    if (pMaterial != NULL)
    {
        nRenderPath = pMaterial->m_nRenderPathID;
    }
    switch (nRenderPath)
    {
    case RENDER_IRRADIANCE_SPHEREMAPPED:
        RenderIrradianceSphereMapped(pPart, true);
        break;
    case RENDER_IRRADIANCE_SPHEREMAPPED_LIGHT:
    {
        int nRimLighting = enablerimlighting;
        enablerimlighting = 0;
        RenderIrradianceSphereMappedLight(pPart, true);
        enablerimlighting = nRimLighting;
        break;
    }
    case RENDER_FABRIC:
        RenderFabric(pPart);
        break;
    case RENDER_FABRIC_LIGHTMAPPED:
        RenderFabricLightMapped(pPart);
        break;
    case RENDER_FLAT_RIMLIGHT:
        RenderFlatRimLight(pPart);
        break;
    case RENDER_FLAT_RIMLIGHT_TINT_MASK:
        RenderFlatRimLightTintMask(pPart);
        break;
    case RENDER_GLAZE:
        D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
        RenderGlazeEnv(pPart, true);
        D3DRender::SetDepthMask(FALSE);
        D3DRender::SetStencilMask(0);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, nDepthBias);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, nScaledDepthBias);
        RenderGlaze(pPart, true);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
        D3DRender::SetDepthMask(TRUE);
        D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
        D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
        D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
        break;
    case RENDER_BUMPED_IRRADIANCE:
        RenderBumpedIrradiance(pPart);
        break;
    case RENDER_GLAZE_LIGHTMAPPED:
    {
        D3DRender::Disable(Aurora::ENABLE_ALPHA_TEST);
        int nRimLighting = enablerimlighting;
        enablerimlighting = 0;
        RenderGlazeLightMappedEnvPass(pPart, true);
        D3DRender::SetDepthMask(FALSE);
        D3DRender::SetStencilMask(0);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, nDepthBias);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, nScaledDepthBias);
        RenderGlazeLightMapped(pPart, true);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_DEPTHBIAS, 0);
        D3DRender::cm_lpd3dDevice->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
        D3DRender::SetDepthMask(TRUE);
        D3DRender::SetStencilMask(STENCIL_WRITE_MASK);
        D3DRender::Enable(Aurora::ENABLE_ALPHA_TEST);
        D3DRender::Disable(Aurora::ENABLE_VERTEX_PROGRAM);
        enablerimlighting = nRimLighting;
        break;
    }
    case RENDER_LIGHTMAPPED:
        RenderLightMapped(pPart);
        break;
    default:
        if (pMaterial != NULL)
        {
            RenderFlatDecal(pPart);
        }
        else
        {
            RenderFlatNonTextured(pPart);
        }
        break;
    }

    if (enabledoublesided != 0 && ((pMaterial != NULL && pMaterial->m_bDoublesided) || forcedoublesided != 0))
    {
        D3DRender::Enable(Aurora::ENABLE_CULL_FACE);
    }
}

void PartSkin::DrawNormals()
{
}

// PC 0x0062E080
void PartSkin::Draw(bool bRenderLast)
{
    if (!AurVertexProgramsAvailable() || currentscene == NULL)
    {
        RenderSkinned(this);
        return;
    }
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_SKIN_WEIGHT);
    D3DRender::EnableClientState(Aurora::CLIENT_STATE_SKIN_INDEX);
    if (!bRenderLast)
    {
        RenderSkinnedVP(this);
    }
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_SKIN_WEIGHT);
    D3DRender::DisableClientState(Aurora::CLIENT_STATE_SKIN_INDEX);
}

// PC 0x006293B0
SkinVertexWeight::SkinVertexWeight()
{
    m_apBones[0] = NULL;
    m_apBones[1] = NULL;
    m_apBones[2] = NULL;
    m_apBones[3] = NULL;
}
// PC 0x006293C0
SkinVertexWeight::~SkinVertexWeight()
{
    delete[] m_apBones[0];
    delete[] m_apBones[1];
    delete[] m_apBones[2];
    delete[] m_apBones[3];
}

// A bone name of the weights, copied; a missing name becomes an empty one.
#define COPY_BONE_NAME(sTo, sFrom) \
    { \
        char* sCopy; \
        if ((sFrom) != 0) \
        { \
            int nSize = strlen(sFrom) + 1; \
            sCopy = new char[nSize]; \
            memcpy(sCopy, (sFrom), nSize); \
        } \
        else \
        { \
            int nSize = strlen("") + 1; \
            sCopy = new char[nSize]; \
            memcpy(sCopy, "", nSize); \
        } \
        (sTo) = sCopy; \
    }

// PC 0x006293F0
void SkinVertexWeight::CopyStrings(const char* sBone0, const char* sBone1, const char* sBone2, const char* sBone3)
{
    delete[] m_apBones[0];
    delete[] m_apBones[1];
    delete[] m_apBones[2];
    delete[] m_apBones[3];
    COPY_BONE_NAME(m_apBones[0], sBone0);
    COPY_BONE_NAME(m_apBones[1], sBone1);
    COPY_BONE_NAME(m_apBones[2], sBone2);
    COPY_BONE_NAME(m_apBones[3], sBone3);
}

void SkinVertexWeight::CopyStrings(const SkinVertexWeight& other)
{
    CopyStrings(other.m_apBones[0], other.m_apBones[1], other.m_apBones[2], other.m_apBones[3]);
}
// PC 0x00629560
SkinVertexWeight& SkinVertexWeight::operator=(const SkinVertexWeight& other)
{
    delete[] m_apBones[0];
    delete[] m_apBones[1];
    delete[] m_apBones[2];
    delete[] m_apBones[3];
    memcpy(this, &other, sizeof(SkinVertexWeight));
    m_apBones[0] = 0;
    m_apBones[1] = 0;
    m_apBones[2] = 0;
    m_apBones[3] = 0;
    CopyStrings(other.m_apBones[0], other.m_apBones[1], other.m_apBones[2], other.m_apBones[3]);
    return *this;
}

extern const int renderskin = 1;
