#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "aurlist.h"
#include "aurora.h"
#include "aurdraw.h"
#include "aurmodel.h"
#include "aurio.h"
#include "aurmaterial.h"
#include "aurtexman.h"
#include "aurrenderdx.h"
#include "aurdxpool.h"
#include "aurscene.h"
#pragma inline_recursion(on)
#pragma inline_depth(10)

MdlNode* FindMdlNode(MdlNode* pNode, char* sName);

// Splits an indexed triangle list into one strip; the strip's indices are allocated with new[].
unsigned int AurStripifyIndices(int nFaces, const unsigned short* pIndices, unsigned int* pnStripIndices,
                                unsigned short** ppStripIndices, int nFlags);

int animationfootprint = 0;
int countanimnodes = 0;
int countprunedanimnodes = 0;

// An AABB keeps its interleaved vertices for rendering as well as its CPU copy.
int aabbhaveinterleaveddata = 0;

// Post-processing orders faces for the vertex cache and tries a strip.
int pruneanimations = 1;
bool g_bTrimeshPerformancePostProcess = true;

// The vertex cache simulated when the faces of a mesh are ordered.
#define MDL_VERTEX_CACHE_SIZE 15

// A strip replaces the list of a mesh when it has fewer indices than this part of them.
const float MDL_STRIP_INDEX_RATIO = 0.95f;

// The radius of a model with an emitter does not fall below this.
#define MDL_EMITTER_MINIMUM_RADIUS 40.0f

// A vertex of a mesh and a vertex of its skin stump model closer than this on every axis share one normal.
#define MDL_SKIN_STUMP_SEAM_TOLERANCE 0.005f

// A weapon trail is drawn from four ascii vertices, numbered by the red channel of their colors.
#define WEAPONTRAIL_ASCII_VERTICES 4

extern const int gpushadows;

// An edge of a face, for pairing the faces that share it; either direction matches.
struct ShadowEdge
{
    int m_nVertex1;
    int m_nVertex2;
    int m_nFace;

    bool operator==(const ShadowEdge& other) const
    {
        return (m_nVertex1 == other.m_nVertex1 && m_nVertex2 == other.m_nVertex2) ||
               (m_nVertex1 == other.m_nVertex2 && m_nVertex2 == other.m_nVertex1);
    }
};
// How a simulated vertex cache replaces its entries.
enum CacheType
{
    CACHE_FIFO = 0,
    CACHE_LRU = 1
};

// PC 0x0061D660
void UpdateAnimFootprint(MdlNodeAnim* pNode, int nSign)
{
    animationfootprint += nSign * pNode->m_lControllerData.m_nCount * sizeof(float);
    animationfootprint += nSign * (sizeof(MdlNodeAnim) + pNode->m_lControllers.m_nCount * sizeof(GenericController));
    animationfootprint += nSign * pNode->m_lChildren.m_nCount * sizeof(MdlNode*);
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        UpdateAnimFootprint(pNode->m_lChildren[i]->AsMdlNodeAnim(), nSign);
    }
}

int __cdecl SiblingOrderCmp(const void* pFirst, const void* pSecond)
{
    MdlNodeTriMesh* pFirstMesh = (*(MdlNode**)pFirst)->AsMdlNodeTriMesh();
    MdlNodeTriMesh* pSecondMesh = (*(MdlNode**)pSecond)->AsMdlNodeTriMesh();
    if (pFirstMesh == NULL)
    {
        return pSecondMesh ? -1 : 0;
    }
    if (pSecondMesh == NULL)
    {
        return 1;
    }
    if (pFirstMesh->m_nTransparencyHint == pSecondMesh->m_nTransparencyHint)
    {
        return 0;
    }
    if (pFirstMesh->m_nTransparencyHint > pSecondMesh->m_nTransparencyHint)
    {
        return 1;
    }
    return -1;
}

void MdlNode::ReorderChildren()
{
    int i;
    for (i = 0; i < m_lChildren.m_nCount; i++)
    {
        if (m_lChildren[i]->AsMdlNodeTriMesh() != NULL &&
            m_lChildren[i]->AsMdlNodeTriMesh()->m_nTransparencyHint > 0)
        {
            qsort(m_lChildren.m_pList, m_lChildren.m_nCount, sizeof(MdlNode*), SiblingOrderCmp);
            break;
        }
    }
    for (i = 0; i < m_lChildren.m_nCount; i++)
    {
        m_lChildren[i]->ReorderChildren();
    }
}

static float Squared(float fValue)
{
    return fValue * fValue;
}

// PC 0x0061E960
int MdlNode::CreateSkinNodeList(List<MdlNodeTriMesh*>& lstNodes)
{
    int nSkinNodes = 0;
    for (int i = 0; i < m_lChildren.m_nCount; i++)
    {
        if (m_lChildren[i]->AsMdlNodeWeaponTrail() == NULL)
        {
            if (m_lChildren[i]->AsMdlNodeTriMesh() != NULL &&
                m_lChildren[i]->AsMdlNodeTriMesh()->IsMarkedRenderable())
            {
                lstNodes.Add(m_lChildren[i]->AsMdlNodeTriMesh());
                if (m_lChildren[i]->AsMdlNodeSkin() != NULL)
                {
                    nSkinNodes++;
                }
            }
            nSkinNodes += m_lChildren[i]->CreateSkinNodeList(lstNodes);
        }
    }
    return nSkinNodes;
}

// PC 0x006228A0
void MdlNode::ProcessSkinSeams()
{
    List<MdlNodeTriMesh*> lstNodes;
    if (CreateSkinNodeList(lstNodes) == 0)
    {
        return;
    }

    char sBuffer[256];
    char sModelName[64];
    unsigned char* pBuffer = 0;
    unsigned long nPool;
    List<RenderVertexN*> lstNormals;
    List<Vector> lstCenters;
    List<Vector> lstPositions;
    List<Quaternion> lstOrientations;
    List<int> lstNormalNodes;
    List<float*> lstAlphas;
    Vector vPosition;
    Vector vOtherPosition;
    Vector vLocalNormal;
    Vector vNormal;
    Vector vDifference;
    List<MdlNodeTriMesh*> lstStumpNodes;
    Vector vStumpPosition;
    Quaternion qStumpOrientation;
    Model* pStumpModel = 0;
    MdlNode* pStumpNode = 0;
    MdlNode* pAttachNode = 0;
    bool bStumpNode = false;
    bool bExternal = false;

    if (strlen(g_ModelParsingFlags.m_sSkinStumpModel) != 0)
    {
        strcpy(sModelName, g_ModelParsingFlags.m_sSkinStumpModel);
        pStumpModel = FindModel(sModelName);
        if (pStumpModel == NULL)
        {
            sprintf(sBuffer, "WARNING: Skinstump Model %s was not found!\n", g_ModelParsingFlags.m_sSkinStumpModel);
        }
        else
        {
            pStumpModel->AddRef((Model*)m_pModel);
            pStumpModel->m_pRootNode->CreateSkinNodeList(lstStumpNodes);
        }
    }
    MdlNode* pNode;
    if (strlen(g_ModelParsingFlags.m_sSkinStumpAttachNode) != 0 &&
        stricmp(g_ModelParsingFlags.m_sSkinStumpAttachNode, "NULL") != 0)
    {
        char sNodeName[64];
        strcpy(sNodeName, g_ModelParsingFlags.m_sSkinStumpAttachNode);
        pAttachNode = findnode(m_pModel->m_pRootNode, sNodeName);
        pNode = pAttachNode;
        if (pAttachNode == NULL)
        {
            sprintf(sBuffer, "WARNING: Node %s was not found on model %s!\n",
                    g_ModelParsingFlags.m_sSkinStumpAttachNode, m_pModel->m_sName);
        }
        else
        {
            while (pNode != NULL)
            {
                const Vector& vNodePosition = pNode->m_vPosition;
                vStumpPosition = pNode->m_qOrientation * vStumpPosition;
                vStumpPosition = vStumpPosition + vNodePosition;
                const Quaternion& qTotal = pNode->m_qOrientation * qStumpOrientation;
                qStumpOrientation = qTotal;
                pNode = pNode->m_pParentNode;
            }
        }
    }
    if (pStumpModel != NULL)
    {
        if (strlen(g_ModelParsingFlags.m_sSkinStumpNode) != 0 &&
            stricmp(g_ModelParsingFlags.m_sSkinStumpNode, "NULL") != 0)
        {
            char sNodeName[64];
            strcpy(sNodeName, g_ModelParsingFlags.m_sSkinStumpNode);
            pNode = findnode(pStumpModel->m_pRootNode, sNodeName);
            pStumpNode = pNode;
            if (pNode == NULL)
            {
                sprintf(sBuffer, "WARNING: Node %s was not found on model %s!\n",
                        g_ModelParsingFlags.m_sSkinStumpNode, m_pModel->m_sName);
            }
            else
            {
                bStumpNode = true;
                while (pNode != NULL)
                {
                    vStumpPosition = pNode->m_qOrientation * vStumpPosition;
                    vStumpPosition = pNode->m_vPosition + vStumpPosition;
                    qStumpOrientation = pNode->m_qOrientation * qStumpOrientation;
                    pNode = pNode->m_pParentNode;
                }
            }
        }
    }

    int nNode;
    for (nNode = 0; nNode < lstNodes.m_nCount; nNode++)
    {
        pNode = lstNodes[nNode];
        Vector vTranslation;
        Quaternion qOrientation;
        while (pNode != NULL)
        {
            const Vector& vNodePosition = pNode->m_vPosition;
            vTranslation = pNode->m_qOrientation * vTranslation;
            vTranslation = vTranslation + vNodePosition;
            qOrientation = pNode->m_qOrientation * qOrientation;
            pNode = pNode->m_pParentNode;
        }
        lstPositions.Add(vTranslation);
        lstOrientations.Add(qOrientation);
        Vector vCenter = lstPositions[nNode] + lstOrientations[nNode] * lstNodes[nNode]->m_vSphereCenter;
        lstCenters.Add(vCenter);
    }

    if (lstNodes.GetSize() >= 1)
    {
        nPool = lstNodes[0]->m_pModel->AsModel()->m_nVertexPool;
        pBuffer = (unsigned char*)D3DRender::LockPool(nPool, 0, 0,
                                                      D3DLOCK_DISCARD);
    }

    for (nNode = 0; nNode < lstNodes.m_nCount; nNode++)
    {
        for (int nVertex = 0; nVertex < lstNodes[nNode]->m_nVertexCount; nVertex++)
        {
            Vector* pPosition = (Vector*)(pBuffer + lstNodes[nNode]->m_nPositionOffset + lstNodes[nNode]->m_nVertexOffset +
                                          nVertex * lstNodes[nNode]->m_nVertexStride);
            vPosition.m_fX = pPosition->m_fX;
            vPosition.m_fY = pPosition->m_fY;
            vPosition.m_fZ = pPosition->m_fZ;
            vPosition = lstPositions[nNode] + lstOrientations[nNode] * vPosition;
            lstNormals.SetSize(0);
            lstNormalNodes.SetSize(0);
            lstAlphas.SetSize(0);
            RenderVertexN* pNormal = (RenderVertexN*)(pBuffer + lstNodes[nNode]->m_nVertexOffset +
                                                      lstNodes[nNode]->m_nNormalOffset +
                                                      nVertex * lstNodes[nNode]->m_nVertexStride);
            lstNormals.Add(pNormal);
            lstNormalNodes.Add(nNode);
            vLocalNormal.m_fX = pNormal->normal.m_fX;
            vLocalNormal.m_fY = pNormal->normal.m_fY;
            vLocalNormal.m_fZ = pNormal->normal.m_fZ;
            vNormal = lstOrientations[nNode] * vLocalNormal;

            if (lstNodes.m_nCount > 1)
            {
                for (int nOther = 0; nOther < lstNodes.m_nCount; nOther++)
                {
                    if (nNode != nOther)
                    {
                        float fRadius = magnitude(lstNodes[nOther]->m_vBMax - lstNodes[nOther]->m_vMinimum) * 0.5f;
                        float fDistance = magnitude(lstCenters[nOther] - vPosition);
                        if (fDistance > fRadius * 1.5f)
                        {
                            continue;
                        }

                        for (int nOtherVertex = 0; nOtherVertex < lstNodes[nOther]->m_nVertexCount; nOtherVertex++)
                        {
                            Vector* pOtherPosition = (Vector*)(pBuffer + lstNodes[nOther]->m_nPositionOffset +
                                                               lstNodes[nOther]->m_nVertexOffset +
                                                               nOtherVertex * lstNodes[nOther]->m_nVertexStride);
                            vOtherPosition.m_fX = pOtherPosition->m_fX;
                            vOtherPosition.m_fY = pOtherPosition->m_fY;
                            vOtherPosition.m_fZ = pOtherPosition->m_fZ;
                            vOtherPosition = lstPositions[nOther] + lstOrientations[nOther] * vOtherPosition;
                            vDifference = vOtherPosition - vPosition;
                            if (AbsoluteValue(vDifference.m_fX) < MDL_SKIN_SEAM_TOLERANCE &&
                                AbsoluteValue(vDifference.m_fY) < MDL_SKIN_SEAM_TOLERANCE &&
                                AbsoluteValue(vDifference.m_fZ) < MDL_SKIN_SEAM_TOLERANCE)
                            {
                                RenderVertexN* pOtherNormal = (RenderVertexN*)(pBuffer + lstNodes[nOther]->m_nNormalOffset +
                                                                               lstNodes[nOther]->m_nVertexOffset +
                                                                               nOtherVertex * lstNodes[nOther]->m_nVertexStride);
                                lstNormals.Add(pOtherNormal);
                                lstNormalNodes.Add(nOther);
                                vLocalNormal.m_fX = pOtherNormal->normal.m_fX;
                                vLocalNormal.m_fY = pOtherNormal->normal.m_fY;
                                vLocalNormal.m_fZ = pOtherNormal->normal.m_fZ;
                                vNormal += lstOrientations[nOther] * vLocalNormal;
                            }
                        }
                    }
                }
            }

            if (pStumpModel != NULL && (pStumpNode != NULL || pAttachNode != NULL))
            {
                if (ProcessExternalSkinSeams(lstStumpNodes, vStumpPosition, qStumpOrientation, vPosition, vNormal,
                                             bStumpNode))
                {
                    bExternal = true;
                    if (lstNodes[nNode]->m_nVertexFormat & VERTEX_FORMAT_ALPHA)
                    {
                        float* pAlpha = (float*)(pBuffer + lstNodes[nNode]->m_nAlphaOffset + lstNodes[nNode]->m_nVertexOffset +
                                          nVertex * lstNodes[nNode]->m_nVertexStride);
                        lstAlphas.Add(pAlpha);
                    }
                }
                else
                {
                    bExternal = false;
                }
            }
            if (!bExternal)
            {
                if (lstNormals.m_nCount == 1)
                {
                    continue;
                }
                vNormal = vNormal / (float)lstNormals.GetSize();
            }
            vNormal.Normalize();
            int i;
            for (i = 0; i < lstNormals.GetSize(); i++)
            {
                if (!bExternal)
                {
                    vLocalNormal = -lstOrientations[lstNormalNodes[i]] * vNormal;
                }
                else
                {
                    Quaternion& qNodeOrientation = lstOrientations[nNode];
                    vLocalNormal = -qNodeOrientation * vNormal;
                }
                lstNormals[i]->normal.m_fX = vLocalNormal.GetX();
                lstNormals[i]->normal.m_fY = vLocalNormal.m_fY;
                lstNormals[i]->normal.m_fZ = vLocalNormal.m_fZ;
            }
            for (i = 0; i < lstAlphas.m_nCount; i++)
            {
                *lstAlphas[i] = 1.0f;
            }
        }
    }

    if (lstNodes.GetSize() >= 1)
    {
        nPool = lstNodes[0]->m_pModel->AsModel()->m_nVertexPool;
        D3DRender::UnlockPool(nPool);
    }
    if (pStumpModel != NULL)
    {
        pStumpModel->DelRef((Model*)m_pModel);
    }
}

void Animation::Prune(MdlNodeAnim* pNode)
{
    countanimnodes++;
    for (int i = pNode->m_lChildren.m_nCount; i != 0;)
    {
        i--;
        Prune(pNode->m_lChildren[i]->AsMdlNodeAnim());
    }
    if (pNode != m_pRootNode && pNode->m_lChildren.m_nCount == 0 && pNode->m_lControllers.m_nCount == 0)
    {
        pNode->m_pParentNode->m_lChildren.Remove(pNode);
        delete pNode;
        countprunedanimnodes++;
    }
}

void Animation::PostProcess()
{
    if (strcmp(m_sAnimRoot, "") != 0 && stricmp(m_sAnimRoot, "NULL") != 0)
    {
        MdlNode* pNode = findnode(m_pRootNode, m_sAnimRoot);
        if (pNode != NULL)
        {
            while (pNode->m_pParentNode != NULL)
            {
                MdlNode* pParent = pNode->m_pParentNode;
                pParent->AsMdlNodeAnim()->m_lControllers.SetSize(0);
                for (int i = pParent->m_lChildren.m_nCount; i != 0;)
                {
                    i--;
                    MdlNode* pChild = pParent->m_lChildren[i];
                    if (pChild != pNode)
                    {
                        pParent->m_lChildren.DelIndex(i);
                        delete pChild;
                    }
                }
                pNode = pParent;
            }
            if (pruneanimations)
            {
                Prune(m_pRootNode->AsMdlNodeAnim());
            }
            if (m_fLength < 0.0f)
            {
                m_fLength = 0.0f;
            }
        }
    }
}

void SynchronizeNodes(MdlNode* pDestination, MdlNode* pSource, int& nNodeID)
{
    pDestination->m_nNodeID = (short)(pSource != NULL ? pSource->m_nNodeID : nNodeID++);
    for (int i = 0; i < pDestination->m_lChildren.m_nCount; i++)
    {
        MdlNode* pChild = pDestination->m_lChildren[i];
        MdlNode* pMatch = 0;
        if (pSource != NULL)
        {
            for (int j = 0; j < pSource->m_lChildren.m_nCount; j++)
            {
                MdlNode* pSourceChild = pSource->m_lChildren[j];
                if (stricmp(pChild->TranslateNodeName(), pSourceChild->TranslateNodeName()) == 0)
                {
                    pMatch = pSourceChild;
                    break;
                }
            }
        }
        SynchronizeNodes(pChild, pMatch, nNodeID);
    }
}

int GetMaxID(MdlNode* pNode, int nMaximumID)
{
    if (pNode->m_nNodeID > nMaximumID)
    {
        nMaximumID = pNode->m_nNodeID;
    }
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        nMaximumID = GetMaxID(pNode->m_lChildren[i], nMaximumID);
    }
    return nMaximumID;
}

void MaxTree::SynchronizeTree(MaxTree* pTree)
{
    if (pTree != NULL)
    {
        MdlNode* pNode = pTree->m_pRootNode;
        int nNodeID = GetMaxID(pNode, -1) + 1;

        SynchronizeNodes(m_pRootNode, pNode, nNodeID);

        if (AsAnimation() != NULL)
        {
            animationfootprint += 144;
            animationfootprint += AsAnimation()->m_lEvents.m_nCount * sizeof(EventKey);
            UpdateAnimFootprint(m_pRootNode->AsMdlNodeAnim(), 1);
        }
    }
}

// PC 0x0061DB00
float MdlNode::RecursiveGetMaxAnimDistance(Model* pSupermodel, MdlNode* pNode)
{
    if (pSupermodel != NULL)
    {
        MdlNode* pSuperNode = FindMdlNode(pSupermodel->m_pRootNode, pNode->TranslateNodeName());
        if (pSuperNode != NULL)
        {
            if (pSuperNode->m_fMaxAnimDistance != 1.0e10f)
            {
                return pSuperNode->m_fMaxAnimDistance;
            }
            return RecursiveGetMaxAnimDistance(((Model*)pSuperNode->m_pModel)->m_pSupermodel, pSuperNode);
        }
    }
    return pNode->m_fMaxAnimDistance;
}

// PC 0x0061DD40
void MdlNode::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    if (nPass == 1 && m_fMaxAnimDistance == 1.0e10f)
    {
        m_fMaxAnimDistance = RecursiveGetMaxAnimDistance(((Model*)m_pModel)->m_pSupermodel, this);
    }
}

// PC 0x0061ECD0
bool MdlNode::ProcessExternalSkinSeams(const List<MdlNodeTriMesh*>& lstNodes, const Vector& vPosition,
                                       const Quaternion& qOrientation, const Vector& vPoint, Vector& vNormal,
                                       bool bTransformPoint)
{
    if (lstNodes.m_nCount == 0)
    {
        return false;
    }

    List<Vector> lstCenters;
    List<Vector> lstPositions;
    List<Quaternion> lstOrientations;
    int nFound = 0;
    bool bFound = false;
    Vector vDifference;
    Vector vTarget;
    Vector vVertex;
    Vector vLocalNormal;
    unsigned char* pBuffer = 0;
    vTarget = vPoint;

    for (int nNode = 0; nNode < lstNodes.GetSize(); nNode++)
    {
        MdlNode* pNode = lstNodes[nNode];
        Vector vTranslation(0.0f, 0.0f, 0.0f);
        Quaternion qRotation;
        while (pNode != NULL)
        {
            vTranslation = pNode->m_qOrientation * vTranslation;
            vTranslation = vTranslation + pNode->m_vPosition;
            qRotation = pNode->m_qOrientation * qRotation;
            pNode = pNode->m_pParentNode;
        }
        if (!bTransformPoint)
        {
            vTranslation = qOrientation * vTranslation;
            vTranslation = vTranslation + vPosition;
            qRotation = qOrientation * qRotation;
        }
        else
        {
            vTarget = qOrientation * vTarget + vPosition;
        }
        lstPositions.Add(vTranslation);
        lstOrientations.Add(qRotation);
        Vector vCenter = lstOrientations[nNode] * lstNodes[nNode]->m_vSphereCenter + lstPositions[nNode];
        lstCenters.Add(vCenter);
    }

    if (lstNodes.m_nCount >= 1)
    {
        pBuffer = (unsigned char*)D3DRender::LockPool(lstNodes[0]->m_pModel->AsModel()->GetVertexPool(), 0, 0,
                                                      D3DLOCK_DISCARD);
    }

    Vector vSum;
    for (int nNode = 0; nNode < lstNodes.GetSize(); nNode++)
    {
        float fRadius = magnitude(lstNodes[nNode]->m_vBMax - lstNodes[nNode]->m_vMinimum) * 0.5f;
        float fDistance = magnitude(lstCenters[nNode] - vTarget);
        if (fDistance > fRadius * 1.5f)
        {
            continue;
        }

        Vector vNodeNormal;
        int nMatches = 0;
        for (int nVertex = 0; nVertex < lstNodes[nNode]->m_nVertexCount; nVertex++)
        {
            Vector* pPosition = (Vector*)(pBuffer + lstNodes[nNode]->m_nVertexOffset + lstNodes[nNode]->m_nPositionOffset +
                                          nVertex * lstNodes[nNode]->m_nVertexStride);
            vVertex.m_fX = pPosition->m_fX;
            vVertex.m_fY = pPosition->m_fY;
            vVertex.m_fZ = pPosition->m_fZ;
            vVertex = lstOrientations[nNode] * vVertex + lstPositions[nNode];
            vDifference = vVertex - vTarget;
            if (AbsoluteValue(vDifference.m_fX) < MDL_SKIN_STUMP_SEAM_TOLERANCE &&
                AbsoluteValue(vDifference.m_fY) < MDL_SKIN_STUMP_SEAM_TOLERANCE &&
                AbsoluteValue(vDifference.m_fZ) < MDL_SKIN_STUMP_SEAM_TOLERANCE)
            {
                RenderVertexN* pNormal = (RenderVertexN*)(pBuffer + lstNodes[nNode]->m_nNormalOffset +
                                                          lstNodes[nNode]->m_nVertexOffset +
                                                          nVertex * lstNodes[nNode]->m_nVertexStride);
                vLocalNormal.m_fX = pNormal->normal.m_fX;
                vLocalNormal.m_fY = pNormal->normal.m_fY;
                vLocalNormal.m_fZ = pNormal->normal.m_fZ;
                vNodeNormal += lstOrientations[nNode] * vLocalNormal;
                nMatches++;
            }
        }
        if (nMatches > 0)
        {
            vSum += vNodeNormal / (float)nMatches;
            nFound++;
        }
    }
    if (nFound > 0)
    {
        float fFound = (float)nFound;
        vNormal = vSum / fFound;
        if (bTransformPoint)
        {
            vNormal = -qOrientation * vNormal;
        }
        bFound = true;
    }

    if (lstNodes.GetSize() >= 1)
    {
        int nPool = lstNodes[0]->m_pModel->AsModel()->m_nVertexPool;
        D3DRender::UnlockPool(nPool);
    }
    return bFound;
}

// PC 0x0061DD70
void MdlNodeTriMesh::CalculatePlaneValues()
{
    for (int i = 0; i < m_lFaces.GetSize(); i++)
    {
        int nVertex1 = m_lFaces[i].m_anVertexIndices[0];
        int nVertex2 = m_lFaces[i].m_anVertexIndices[1];
        int nVertex3 = m_lFaces[i].m_anVertexIndices[2];
        m_lFaces[i].m_vNormal = NormalOf(m_pPostProcess->m_lstVertices[nVertex1]->m_vPosition,
                                         m_pPostProcess->m_lstVertices[nVertex2]->m_vPosition,
                                         m_pPostProcess->m_lstVertices[nVertex3]->m_vPosition);
        m_lFaces[i].m_fDistance = -(m_lFaces[i].m_vNormal * m_pPostProcess->m_lstVertices[nVertex1]->m_vPosition);
    }
}

static bool BoneNamesEqual(const char* sFirst, const char* sSecond)
{
    return stricmp(sFirst, sSecond) == 0;
}

bool PostProcessedVertexPositionsEqual(const Vector& vFirst, const Vector& vSecond)
{
    Vector vDelta = vFirst - vSecond;
    return Squared(vDelta.m_fX) + Squared(vDelta.m_fY) + Squared(vDelta.m_fZ) < 0.000001f;
}

bool PostProcessedColorsEqual(const Vector& vFirst, const Vector& vSecond)
{
    Vector vDelta = vFirst - vSecond;
    return Squared(vDelta.m_fX) + Squared(vDelta.m_fY) + Squared(vDelta.m_fZ) < 0.000001f;
}

static int FindFaceCorner(MaxFace_PostProcess& face, int nPosition)
{
    int nCorner;
    for (nCorner = 3; nCorner--;)
    {
        if (face.m_pVertexIndices[nCorner] == nPosition)
        {
            break;
        }
    }
    return nCorner;
}

bool PostProcessedTextureCoordinatesEqual(const Vector& vFirst, const Vector& vSecond)
{
    Vector vDelta = vFirst - vSecond;
    return Squared(vDelta.m_fX) + Squared(vDelta.m_fY) + Squared(vDelta.m_fZ) < 0.000001f;
}

// PC 0x0061D410
bool PostProcessedNormalsEqual(const Vector& vFirst, const Vector& vSecond)
{
    Vector vDelta = vFirst - vSecond;
    return Squared(vDelta.m_fX) + Squared(vDelta.m_fY) + Squared(vDelta.m_fZ) < 0.000001f;
}

// PC 0x0061D460
bool PostProcessedVertexAlphasEqual(const float& fFirst, const float& fSecond)
{
    float fDelta = fSecond - fFirst;
    return fDelta * fDelta < 0.000001f;
}

// PC 0x0061D490
bool PostProcessedSkinVertexWeightsEqual(const SkinVertexWeight& first, const SkinVertexWeight& second)
{
    if (first.m_nWeights != second.m_nWeights)
        return false;
    if (first.m_nWeights > 0 && (!BoneNamesEqual(first.m_apBones[0], second.m_apBones[0]) ||
                                 Squared(first.m_afWeights[0] - second.m_afWeights[0]) >= 0.0001f))
        return false;
    if (first.m_nWeights > 1 && (!BoneNamesEqual(first.m_apBones[1], second.m_apBones[1]) ||
                                 Squared(first.m_afWeights[1] - second.m_afWeights[1]) >= 0.0001f))
        return false;
    if (first.m_nWeights > 2 && (!BoneNamesEqual(first.m_apBones[2], second.m_apBones[2]) ||
                                 Squared(first.m_afWeights[2] - second.m_afWeights[2]) >= 0.0001f))
        return false;
    if (first.m_nWeights > 3 && (!BoneNamesEqual(first.m_apBones[3], second.m_apBones[3]) ||
                                 Squared(first.m_afWeights[3] - second.m_afWeights[3]) >= 0.0001f))
        return false;
    return true;
}

// PC 0x0061FF40
void MdlNodeTriMesh::InternalCreateProcessedVertices()
{
    int nFaces = m_pPostProcess->m_lFaces.GetSize();
    m_lFaces.SetSize(nFaces);
    int i;
    for (i = 0; i < m_pPostProcess->m_lFaces.m_nCount; i++)
    {
        m_lFaces[i].m_nSurfaceType = m_pPostProcess->m_lFaces[i].m_nSurfaceType;
    }
    for (i = 0; i < m_pPostProcess->m_lFaces.m_nCount; i++)
    {
        for (int nCorner = 0; nCorner < 3; nCorner++)
        {
            int nPosition = m_pPostProcess->m_lFaces[i].m_pVertexIndices[nCorner];
            Vector& vPosition = m_pPostProcess->m_lPositions[nPosition];
            Vector* pTexture0 = m_pPostProcess->HasTexIndices(0)
                ? &m_pPostProcess->m_lTextureCoordinates0[m_pPostProcess->m_lFaces[i].m_pTexIndices0[nCorner]] : NULL;
            Vector* pTexture1 = m_pPostProcess->HasTexIndices(1)
                ? &m_pPostProcess->m_lTextureCoordinates1[m_pPostProcess->m_lFaces[i].m_pTexIndices1[nCorner]] : NULL;
            Vector* pTexture2 = m_pPostProcess->HasTexIndices(2)
                ? &m_pPostProcess->m_lTextureCoordinates2[m_pPostProcess->m_lFaces[i].m_pTexIndices2[nCorner]] : NULL;
            Vector* pTexture3 = m_pPostProcess->HasTexIndices(3)
                ? &m_pPostProcess->m_lTextureCoordinates3[m_pPostProcess->m_lFaces[i].m_pTexIndices3[nCorner]] : NULL;
            Vector& vNormal = m_pPostProcess->m_lNormals[m_pPostProcess->m_lFaces[i].m_pNormalIndices[nCorner]];
            Vector* pColor = 0;
            if (m_pPostProcess->m_lColors.m_nCount > 0)
            {
                pColor = &m_pPostProcess->m_lColors[nPosition];
            }
            float* pfAlpha = 0;
            if (m_pPostProcess->m_lVertexAlphas.m_nCount > 0)
            {
                pfAlpha = &m_pPostProcess->m_lVertexAlphas[nPosition];
            }
            VertexData* pVertex = new VertexData(vPosition, vNormal, pTexture0, pTexture1, pTexture2, pTexture3,
                                                 pColor, pfAlpha);
            BOOL bFound = FALSE;
            for (int nVertex = 0; nVertex < m_pPostProcess->m_lstVertices.GetSize(); nVertex++)
            {
                VertexData* pExisting = m_pPostProcess->m_lstVertices[nVertex];
                if (*pExisting == *pVertex)
                {
                    delete pVertex;
                    m_lFaces[i].m_anVertexIndices[nCorner] = nVertex;
                    bFound = TRUE;
                    break;
                }
            }
            if (!bFound)
            {
                m_lFaces[i].m_anVertexIndices[nCorner] = m_pPostProcess->m_lstVertices.GetSize();
                m_pPostProcess->m_lstVertices.Add(pVertex);
            }
        }
    }
    m_nVertexCount = m_pPostProcess->m_lstVertices.GetSize();
    if (AsMdlNodeAABB() == NULL)
    {
        for (i = m_lFaces.GetSize(); i--;)
        {
            if (m_lFaces[i].m_anVertexIndices[0] == m_lFaces[i].m_anVertexIndices[1] ||
                m_lFaces[i].m_anVertexIndices[0] == m_lFaces[i].m_anVertexIndices[2] ||
                m_lFaces[i].m_anVertexIndices[1] == m_lFaces[i].m_anVertexIndices[2])
            {
                m_lFaces.DelIndex(i);
            }
        }
    }
}

// PC 0x006257D0
void MdlNodeTriMesh::MergeAsciiVertices()
{
    if (g_ModelParsingFlags.m_bMergeAsciiVertices && !g_ModelParsingFlags.m_pNode->IsMdlNodeWeaponTrail())
    {
        int nPositions = m_pPostProcess->m_lPositions.m_nCount;
        if (nPositions != 0)
        {
            int nMerged = 0;
            List<int> lstMerged;
            lstMerged.SetSize(nPositions);
            for (int i = 0; i < nPositions; i++)
            {
                float fClosest = 1000000.0f;
                int nClosest = -1;
                for (int j = 0; j < i; j++)
                {
                    if (AsciiPositionsEqualDispatch(i, j))
                    {
                        float fDistance = magnitudesqr(m_pPostProcess->m_lPositions[i] - m_pPostProcess->m_lPositions[j]);
                        if (fDistance < fClosest)
                        {
                            fClosest = fDistance;
                            nClosest = j;
                        }
                    }
                }
                if (nClosest < 0)
                {
                    lstMerged[i] = nMerged++;
                }
                else
                {
                    lstMerged[i] = lstMerged[nClosest];
                }
            }
            CreateMergedAsciiPositionsDispatch(lstMerged);
            UpdateIndicesForMergedAsciiPositionsDispatch(lstMerged);
        }
    }
}

// PC 0x00620310
bool MdlNodeTriMesh::AsciiPositionsEqualDispatch(int nFirst, int nSecond)
{
    if (m_nNodeType == MDLNODE_TRIMESH_ID)
    {
        return AsMdlNodeTriMesh()->InternalAsciiPositionsEqual(nFirst, nSecond);
    }
    else if (m_nNodeType == MDLNODE_SKIN_ID)
    {
        return AsMdlNodeSkin()->InternalAsciiPositionsEqual(nFirst, nSecond);
    }
    else if (m_nNodeType == MDLNODE_AABB_ID)
    {
        return AsMdlNodeAABB()->InternalAsciiPositionsEqual(nFirst, nSecond);
    }
    else if (m_nNodeType == MDLNODE_WEAPONTRAIL_ID)
    {
        return AsMdlNodeWeaponTrail()->InternalAsciiPositionsEqual(nFirst, nSecond);
    }
    else if (m_nNodeType == MDLNODE_CLOTH_ID)
    {
        return AsMdlNodeCloth()->InternalAsciiPositionsEqual(nFirst, nSecond);
    }
    return false;
}

// PC 0x0061DE30
bool MdlNodeTriMesh::InternalAsciiPositionsEqual(int nFirst, int nSecond)
{
    if (!PostProcessedVertexPositionsEqual(m_pPostProcess->m_lPositions[nFirst], m_pPostProcess->m_lPositions[nSecond]))
    {
        return false;
    }
    if (m_pPostProcess->m_lColors.m_nCount != 0 &&
        !PostProcessedColorsEqual(m_pPostProcess->m_lColors[nFirst], m_pPostProcess->m_lColors[nSecond]))
    {
        return false;
    }
    if (m_pPostProcess->m_lVertexAlphas.m_nCount != 0 &&
        !PostProcessedVertexAlphasEqual(m_pPostProcess->m_lVertexAlphas[nFirst], m_pPostProcess->m_lVertexAlphas[nSecond]))
    {
        return false;
    }
    return true;
}

//
// PC 0x00624710
void MdlNodeTriMesh::CreateMergedAsciiPositionsDispatch(const List<int>& lstMerged)
{
    if (m_nNodeType == MDLNODE_TRIMESH_ID)
    {
        AsMdlNodeTriMesh()->InternalCreateMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_SKIN_ID)
    {
        AsMdlNodeSkin()->InternalCreateMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_AABB_ID)
    {
        AsMdlNodeAABB()->InternalCreateMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_WEAPONTRAIL_ID)
    {
        AsMdlNodeWeaponTrail()->InternalCreateMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_CLOTH_ID)
    {
        AsMdlNodeCloth()->InternalCreateMergedAsciiPositions(lstMerged);
    }
}

// PC 0x006203C0
void MdlNodeTriMesh::UpdateIndicesForMergedAsciiPositionsDispatch(const List<int>& lstMerged)
{
    if (m_nNodeType == MDLNODE_TRIMESH_ID)
    {
        AsMdlNodeTriMesh()->InternalUpdateIndicesForMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_SKIN_ID)
    {
        AsMdlNodeSkin()->InternalUpdateIndicesForMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_AABB_ID)
    {
        AsMdlNodeAABB()->InternalUpdateIndicesForMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_WEAPONTRAIL_ID)
    {
        AsMdlNodeWeaponTrail()->InternalUpdateIndicesForMergedAsciiPositions(lstMerged);
    }
    else if (m_nNodeType == MDLNODE_CLOTH_ID)
    {
        AsMdlNodeCloth()->InternalUpdateIndicesForMergedAsciiPositions(lstMerged);
    }
}

// PC 0x00620450
void MdlNodeTriMesh::InternalCreateMergedAsciiPositions(const List<int>& lstMerged)
{
    int nLargest = -1;
    int i;
    for (i = 0; i < lstMerged.m_nCount; i++)
    {
        nLargest = max(nLargest, lstMerged[i]);
    }
    List<int> lstCounts;
    int nPositions = nLargest + 1;
    lstCounts.SetSize(nPositions);
    for (i = 0; i < nPositions; i++)
    {
        lstCounts[i] = 0;
    }
    for (i = 0; i < lstMerged.m_nCount; i++)
    {
        lstCounts[lstMerged[i]]++;
    }
    List<Vector> lstPositions;
    lstPositions.SetSize(nPositions);
    for (i = 0; i < nPositions; i++)
    {
        lstPositions[i].m_fX = 0.0f;
        lstPositions[i].m_fY = 0.0f;
        lstPositions[i].m_fZ = 0.0f;
        lstCounts[i] = 0;
    }
    for (i = 0; i < lstMerged.m_nCount; i++)
    {
        int nMerged = lstMerged[i];
        Vector& vPosition = m_pPostProcess->m_lPositions[i];
        lstPositions[nMerged] += vPosition;
        lstCounts[nMerged]++;
    }
    for (i = 0; i < nPositions; i++)
    {
        lstPositions[i] /= (float)lstCounts[i];
    }
    m_pPostProcess->m_lPositions = lstPositions;
    if (m_pPostProcess->m_lColors.m_nCount != 0)
    {
        List<Vector> lstColors;
        lstColors.SetSize(nPositions);
        for (i = 0; i < nPositions; i++)
        {
            lstColors[i].m_fX = 0.0f;
            lstColors[i].m_fY = 0.0f;
            lstColors[i].m_fZ = 0.0f;
        }
        for (i = 0; i < lstMerged.m_nCount; i++)
        {
            int nMerged = lstMerged[i];
            Vector& vColor = m_pPostProcess->m_lColors[i];
            lstColors[nMerged] += vColor;
        }
        for (i = 0; i < nPositions; i++)
        {
            lstColors[i] /= (float)lstCounts[i];
        }
        m_pPostProcess->m_lColors = lstColors;
    }
}

// PC 0x0061DF00
bool MdlNodeSkin::InternalAsciiPositionsEqual(int nFirst, int nSecond)
{
    return MdlNodeTriMesh::InternalAsciiPositionsEqual(nFirst, nSecond) &&
           PostProcessedSkinVertexWeightsEqual(m_lstSkinWeights[nFirst], m_lstSkinWeights[nSecond]);
}

// PC 0x00620770
void MdlNodeSkin::InternalCreateMergedAsciiPositions(const List<int>& lstMerged)
{
    MdlNodeTriMesh::InternalCreateMergedAsciiPositions(lstMerged);
    int nLargest = -1;
    int i;
    for (i = 0; i < lstMerged.m_nCount; i++)
    {
        nLargest = max(nLargest, lstMerged[i]);
    }

    List<SkinVertexWeight> lstWeights;
    List<int> lstCounts;
    int nPositions = nLargest + 1;
    lstWeights.SetSize(nPositions);
    lstCounts.SetSize(nPositions);
    for (i = 0; i < nPositions; i++)
    {
        lstCounts[i] = 0;
    }
    for (i = 0; i < lstMerged.m_nCount; i++)
    {
        int nMerged = lstMerged[i];
        if (lstCounts[nMerged] == 0)
        {
            lstWeights[nMerged] = m_lstSkinWeights[i];
        }
        else
        {
            lstWeights[nMerged].m_afWeights[0] += m_lstSkinWeights[i].m_afWeights[0];
            lstWeights[nMerged].m_afWeights[1] += m_lstSkinWeights[i].m_afWeights[1];
            lstWeights[nMerged].m_afWeights[2] += m_lstSkinWeights[i].m_afWeights[2];
            lstWeights[nMerged].m_afWeights[3] += m_lstSkinWeights[i].m_afWeights[3];
        }
        lstCounts[nMerged]++;
    }
    for (i = 0; i < nPositions; i++)
    {
        lstWeights[i].m_afWeights[0] /= (float)lstCounts[i];
        lstWeights[i].m_afWeights[1] /= (float)lstCounts[i];
        lstWeights[i].m_afWeights[2] /= (float)lstCounts[i];
        lstWeights[i].m_afWeights[3] /= (float)lstCounts[i];
    }
    m_lstSkinWeights = lstWeights;
}

// PC 0x0061DF60
void MdlNodeTriMesh::InternalUpdateIndicesForMergedAsciiPositions(const List<int>& lstMerged)
{
    int nFaces = m_pPostProcess->m_lFaces.GetSize();
    for (int i = 0; i < nFaces; i++)
    {
        MaxFace_PostProcess& face = m_pPostProcess->m_lFaces[i];
        face.m_pVertexIndices[0] = lstMerged[face.m_pVertexIndices[0]];
        face.m_pVertexIndices[1] = lstMerged[face.m_pVertexIndices[1]];
        face.m_pVertexIndices[2] = lstMerged[face.m_pVertexIndices[2]];
    }
}

// PC 0x006247A0
void MdlNodeTriMesh::CreateProcessedVerticesDispatch()
{
    if (m_nNodeType == MDLNODE_TRIMESH_ID)
    {
        AsMdlNodeTriMesh()->InternalCreateProcessedVertices();
    }
    else if (m_nNodeType == MDLNODE_SKIN_ID)
    {
        AsMdlNodeSkin()->InternalCreateProcessedVertices();
    }
    else if (m_nNodeType == MDLNODE_AABB_ID)
    {
        AsMdlNodeAABB()->InternalCreateProcessedVertices();
    }
    else if (m_nNodeType == MDLNODE_WEAPONTRAIL_ID)
    {
        AsMdlNodeWeaponTrail()->InternalCreateProcessedVertices();
    }
    else if (m_nNodeType == MDLNODE_CLOTH_ID)
    {
        AsMdlNodeCloth()->InternalCreateProcessedVertices();
    }
}

// PC 0x0061DFD0
void MdlNodeCloth::InternalUpdateIndicesForMergedAsciiPositions(const List<int>& lstMerged)
{
    MdlNodeTriMesh::InternalUpdateIndicesForMergedAsciiPositions(lstMerged);
    int i;
    for (i = 0; i < m_lMovableConstraints.m_nCount; i++)
    {
        ClothConstraint& constraint = m_lMovableConstraints[i];
        constraint.m_nVertex1 = lstMerged[constraint.m_nVertex1];
        constraint.m_nVertex2 = lstMerged[constraint.m_nVertex2];
    }
    for (i = 0; i < m_lFixedConstraints.m_nCount; i++)
    {
        ClothConstraint& constraint = m_lFixedConstraints[i];
        constraint.m_nVertex1 = lstMerged[constraint.m_nVertex1];
        constraint.m_nVertex2 = lstMerged[constraint.m_nVertex2];
    }
    for (i = 0; i < m_lAttachments.m_nCount; i++)
    {
        m_lAttachments[i].m_nVertex = lstMerged[m_lAttachments[i].m_nVertex];
    }
}

// PC 0x00624810
void MdlNodeTriMesh::RemoveTemporaryArraysDispatch()
{
    if (m_nNodeType == MDLNODE_TRIMESH_ID)
    {
        AsMdlNodeTriMesh()->InternalRemoveTemporaryArrays();
        if (m_nShadow == 0)
        {
            m_lFaces.SetSize(0);
        }
    }
    else if (m_nNodeType == MDLNODE_SKIN_ID)
    {
        AsMdlNodeSkin()->InternalRemoveTemporaryArrays();
        if (m_nShadow == 0)
        {
            m_lFaces.SetSize(0);
        }
    }
    else if (m_nNodeType == MDLNODE_AABB_ID)
    {
        AsMdlNodeAABB()->InternalRemoveTemporaryArrays();
    }
    else if (m_nNodeType == MDLNODE_WEAPONTRAIL_ID)
    {
        AsMdlNodeWeaponTrail()->InternalRemoveTemporaryArrays();
        m_lFaces.SetSize(0);
    }
    else if (m_nNodeType == MDLNODE_CLOTH_ID)
    {
        AsMdlNodeCloth()->InternalRemoveTemporaryArrays();
    }
}

// PC 0x00625960
void MdlNodeTriMesh::PostProcessAsciiVertices()
{
    int nFaces = m_pPostProcess->m_lFaces.GetSize();
    List<MaxFace_PostProcess>& lstFaces = m_pPostProcess->m_lFaces;
    m_pPostProcess->ConsolidateAsciiFaces();
    if (!m_pPostProcess->HasTexIndices(1) && IsLightMapped())
    {
        for (int i = 0; i < nFaces; i++)
        {
            lstFaces[i].SetTexIndices(1, lstFaces[i].m_pTexIndices0);
        }
        m_pPostProcess->SetHasTexIndices(1);
    }
    MergeAsciiVertices();

    int nFace;
    if (m_nShadow == 0 || IsMdlNodeSkin() || gpushadows == 0)
    {
        for (nFace = 0; nFace < m_pPostProcess->m_lFaces.GetSize(); nFace++)
        {
            int nSmoothingGroup = m_pPostProcess->m_lFaces[nFace].m_nSmoothingGroup;
            for (int nCorner = 0; nCorner < 3; nCorner++)
            {
                int nPosition = m_pPostProcess->m_lFaces[nFace].m_pVertexIndices[nCorner];
                int nEarlier;
                int nEarlierCorner;
                for (nEarlier = 0; nEarlier < nFace; nEarlier++)
                {
                    if (nSmoothingGroup & m_pPostProcess->m_lFaces[nEarlier].m_nSmoothingGroup)
                    {
                        nEarlierCorner = FindFaceCorner(m_pPostProcess->m_lFaces[nEarlier], nPosition);
                        if (nEarlierCorner >= 0)
                        {
                            break;
                        }
                    }
                }
                if (nEarlier < nFace)
                {
                    m_pPostProcess->m_lFaces[nFace].m_pNormalIndices[nCorner] =
                        m_pPostProcess->m_lFaces[nEarlier].m_pNormalIndices[nEarlierCorner];
                }
                else
                {
                    Vector vNormal;
                    for (int nOther = nFace; nOther < m_pPostProcess->m_lFaces.GetSize(); nOther++)
                    {
                        MaxFace_PostProcess& other = m_pPostProcess->m_lFaces[nOther];
                        if ((nSmoothingGroup & other.m_nSmoothingGroup) && FindFaceCorner(other, nPosition) >= 0)
                        {
                            Vector vFirst = m_pPostProcess->m_lPositions[other.m_pVertexIndices[0]];
                            Vector vSecond = m_pPostProcess->m_lPositions[other.m_pVertexIndices[1]];
                            Vector vThird = m_pPostProcess->m_lPositions[other.m_pVertexIndices[2]];
                            vNormal = vNormal + cross(vSecond - vFirst, vThird - vSecond);
                        }
                    }
                    if (0.0f != magnitude(vNormal))
                    {
                        vNormal.Normalize();
                    }
                    else
                    {
                        vNormal = xaxis;
                    }
                    m_pPostProcess->m_lFaces[nFace].m_pNormalIndices[nCorner] = m_pPostProcess->m_lNormals.m_nCount;
                    m_pPostProcess->m_lNormals.Add(vNormal);
                }
            }
        }
    }
    else
    {
        for (nFace = 0; nFace < nFaces; nFace++)
        {
            MaxFace_PostProcess& face = lstFaces[nFace];
            Vector vFirst = m_pPostProcess->m_lPositions[face.m_pVertexIndices[0]];
            Vector vSecond = m_pPostProcess->m_lPositions[face.m_pVertexIndices[1]];
            Vector vThird = m_pPostProcess->m_lPositions[face.m_pVertexIndices[2]];
            Vector vNormal = NormalOf(vFirst, vSecond, vThird);
            face.m_pNormalIndices[0] = m_pPostProcess->m_lNormals.m_nCount;
            face.m_pNormalIndices[1] = m_pPostProcess->m_lNormals.m_nCount;
            face.m_pNormalIndices[2] = m_pPostProcess->m_lNormals.m_nCount;
            m_pPostProcess->m_lNormals.Add(vNormal);
        }
    }
    if (m_nShadow != 0 && !IsMdlNodeSkin() && gpushadows != 0)
    {
        AddShadowFins();
    }

    Vector vSum;
    List<Vector>& lstPositions = m_pPostProcess->m_lPositions;
    if (lstPositions.m_nCount > 0)
    {
        m_vMinimum = lstPositions[0];
        m_vBMax = lstPositions[0];
    }
    int i;
    for (i = 0; i < m_pPostProcess->m_lPositions.m_nCount; i++)
    {
        Vector& vPosition = lstPositions[i];
        m_vMinimum.m_fX = m_vMinimum.m_fX < vPosition.m_fX ? m_vMinimum.m_fX : vPosition.m_fX;
        m_vMinimum.m_fY = m_vMinimum.m_fY < vPosition.m_fY ? m_vMinimum.m_fY : vPosition.m_fY;
        m_vMinimum.m_fZ = m_vMinimum.m_fZ < vPosition.m_fZ ? m_vMinimum.m_fZ : vPosition.m_fZ;
        m_vBMax.m_fX = m_vBMax.m_fX > vPosition.m_fX ? m_vBMax.m_fX : vPosition.m_fX;
        m_vBMax.m_fY = m_vBMax.m_fY > vPosition.m_fY ? m_vBMax.m_fY : vPosition.m_fY;
        m_vBMax.m_fZ = m_vBMax.m_fZ > vPosition.m_fZ ? m_vBMax.m_fZ : vPosition.m_fZ;
        vSum += vPosition;
    }
    m_vSphereCenter = vSum / (float)lstPositions.m_nCount;
    for (i = 0; i < m_pPostProcess->m_lPositions.m_nCount; i++)
    {
        Vector& vPosition = m_pPostProcess->m_lPositions[i];
        float fDistance = magnitude(vPosition - m_vSphereCenter);
        if (fDistance > m_fSphereRadius)
        {
            m_fSphereRadius = fDistance;
        }
    }
}

// PC 0x006248A0
int addFaceToSimulatedCache(const MaxFace& face, int nCacheSize, CacheType nType, List<int>& lstCache)
{
    int nMisses = 0;
    for (int i = 0; i < 3; i++)
    {
        int nVertex = face.m_anVertexIndices[i];
        int nIndex = lstCache.IndexOf(nVertex);
        if (nIndex == -1)
        {
            nMisses++;
        }
        if (nType != CACHE_FIFO)
        {
            if (nIndex != -1)
            {
                lstCache.DelIndex(nIndex);
            }
            lstCache.Insert(nVertex, 0);
            if (lstCache.m_nCount > nCacheSize)
            {
                lstCache.m_nCount--;
            }
        }
        else
        {
            if (nIndex != -1)
            {
                continue;
            }
            lstCache.Insert(nVertex, 0);
            if (lstCache.m_nCount > nCacheSize)
            {
                lstCache.m_nCount--;
            }
        }
    }
    return nMisses;
}

static void SetNormalCalc(MdlNodeCloth::NormalCalc& calc, int nVertex, int nFirst, int nSecond)
{
    calc.m_nVertex = nVertex;
    calc.m_nFirst = nFirst;
    calc.m_nSecond = nSecond;
}

// PC 0x00624970
int calculateVertexCacheMisses(const List<MaxFace>& lstFaces, int nCacheSize, CacheType nType)
{
    List<int> lstCache;
    int nMisses = 0;
    for (int i = 0; i < lstFaces.GetSize(); i++)
    {
        nMisses += addFaceToSimulatedCache(lstFaces[i], nCacheSize, nType, lstCache);
    }
    return nMisses;
}

// PC 0x00624A00
int calculateVertexCacheMisses(const unsigned short* pIndices, int nIndices, Aurora::AuroraPrimitiveTypes nPrimitive,
                               int nCacheSize, CacheType nType)
{
    List<MaxFace> lstFaces;
    int i;
    switch (nPrimitive)
    {
    case Aurora::PRIMITIVE_TRIANGLES:
        lstFaces.SetSize(nIndices / 3);
        for (i = 0; i < nIndices / 3; i++)
        {
            lstFaces[i].m_anVertexIndices[0] = pIndices[3 * i];
            lstFaces[i].m_anVertexIndices[1] = pIndices[3 * i + 1];
            lstFaces[i].m_anVertexIndices[2] = pIndices[3 * i + 2];
        }
        break;
    case Aurora::PRIMITIVE_TRIANGLE_STRIP:
        lstFaces.SetSize(nIndices - 2);
        for (i = 0; i < nIndices - 2; i++)
        {
            lstFaces[i].m_anVertexIndices[0] = pIndices[i];
            lstFaces[i].m_anVertexIndices[1] = pIndices[i + 1];
            lstFaces[i].m_anVertexIndices[2] = pIndices[i + 2];
        }
        break;
    }
    return calculateVertexCacheMisses(lstFaces, nCacheSize, nType);
}

// PC 0x0061E0A0
bool IsFaceInCache(const MaxFace& face, const List<int>& lstCache)
{
    for (int i = 0; i < 3; i++)
    {
        if (lstCache.IndexOf(face.m_anVertexIndices[i]) == -1)
        {
            return false;
        }
    }
    return true;
}

#include <list>

// PC 0x006266E0
void MdlNodeTriMesh::OptimizeFacesForTriLists()
{
    if (!IsMdlNodeAABB())
    {
        int nLargest = -1;
        int i;
        int nCorner;
        for (i = 0; i < m_lFaces.m_nCount; i++)
        {
            for (nCorner = 0; nCorner < 3; nCorner++)
            {
                nLargest = max(nLargest, m_lFaces[i].m_anVertexIndices[nCorner]);
            }
        }
        List<bool> lstUsed;
        lstUsed.SetSize(nLargest + 1);
        for (i = 0; i < nLargest + 1; i++)
        {
            lstUsed[i] = false;
        }
        for (i = 0; i < m_lFaces.m_nCount; i++)
        {
            for (nCorner = 0; nCorner < 3; nCorner++)
            {
                int nVertex = m_lFaces[i].m_anVertexIndices[nCorner];
                lstUsed[nVertex] = true;
            }
        }
        lstUsed.m_nCount = 0;
        lstUsed.allocate(lstUsed.m_nCount);

        List<int> lstOrder;
        std::list<int> lstRemaining;
        List<int> lstCache;
        List<int> lstTrial;
        lstCache.SetSize(16);
        lstTrial.SetSize(16);
        lstCache.m_nCount = 0;
        lstTrial.m_nCount = 0;
        lstOrder.SetSize(m_lFaces.GetSize());
        lstOrder.m_nCount = 0;
        for (i = 0; i < m_lFaces.GetSize(); i++)
        {
            lstRemaining.push_back(i);
        }
        while (lstRemaining.size() > 0)
        {
            std::list<int>::iterator best;
            int nBestMisses = 100;
            bool bSingleMiss = false;
            for (std::list<int>::iterator it = lstRemaining.begin(); it != lstRemaining.end();)
            {
                int nFace = *it;
                int nMisses;
                if (bSingleMiss)
                {
                    nMisses = !IsFaceInCache(m_lFaces[nFace], lstCache);
                }
                else
                {
                    memcpy(lstTrial.m_pList, lstCache.m_pList, lstCache.m_nCount * sizeof(int));
                    lstTrial.m_nCount = lstCache.m_nCount;
                    nMisses = addFaceToSimulatedCache(m_lFaces[nFace], MDL_VERTEX_CACHE_SIZE, CACHE_FIFO, lstTrial);
                }
                if (nMisses == 0)
                {
                    addFaceToSimulatedCache(m_lFaces[nFace], MDL_VERTEX_CACHE_SIZE, CACHE_FIFO, lstCache);
                    lstOrder.Add(nFace);
                    it = lstRemaining.erase(it);
                }
                else
                {
                    if (nMisses < nBestMisses)
                    {
                        nBestMisses = nMisses;
                        best = it;
                        if (nMisses == 1)
                        {
                            bSingleMiss = true;
                        }
                    }
                    ++it;
                }
            }
            if (lstRemaining.size() == 0)
            {
                break;
            }
            int nFace = *best;
            lstRemaining.erase(best);
            lstOrder.Add(nFace);
            addFaceToSimulatedCache(m_lFaces[nFace], MDL_VERTEX_CACHE_SIZE, CACHE_FIFO, lstCache);
        }

        List<MaxFace> lstFaces;
        List<float> lstPuddleFaces;
        lstFaces.SetSize(m_lFaces.GetSize());
        for (i = 0; i < m_lFaces.GetSize(); i++)
        {
            lstFaces[i] = m_lFaces[i];
        }
        for (i = 0; i < lstOrder.GetSize(); i++)
        {
            m_lFaces[i] = lstFaces[lstOrder[i]];
        }
        if (m_nNodeType == MDLNODE_AABB_ID)
        {
            MdlNodeAABB* pAABB = AsMdlNodeAABB();
            lstPuddleFaces.allocate(pAABB->m_lPuddleFaces.GetSize());
            for (i = 0; i < pAABB->m_lPuddleFaces.GetSize(); i++)
            {
                lstPuddleFaces[i] = pAABB->m_lPuddleFaces[i];
            }
            for (i = 0; i < lstOrder.GetSize(); i++)
            {
                pAABB->m_lPuddleFaces[i] = lstPuddleFaces[lstOrder[i]];
            }
        }
    }
}

// PC 0x006209B0
void MdlNodeTriMesh::AddShadowFins()
{
    char sBuffer[256];
    List<ShadowEdge> lstEdges;
    List<MaxFace_PostProcess> lstFins;
    lstEdges.m_nCount = 0;
    MaxFace_PostProcess first;
    MaxFace_PostProcess second;
    for (int nFace = 0; nFace < m_pPostProcess->m_lFaces.m_nCount; nFace++)
    {
        MaxFace_PostProcess& face = m_pPostProcess->m_lFaces[nFace];
        for (int nCorner = 0; nCorner < 3; nCorner++)
        {
            ShadowEdge edge;
            edge.m_nVertex1 = face.m_pVertexIndices[nCorner];
            edge.m_nVertex2 = face.m_pVertexIndices[(nCorner + 1) % 3];
            edge.m_nFace = nFace;
            int nEdge = lstEdges.IndexOfAny(edge);
            if (nEdge != -1)
            {
                MaxFace_PostProcess& other = m_pPostProcess->m_lFaces[lstEdges[nEdge].m_nFace];
                MaxFace_PostProcess& current = m_pPostProcess->m_lFaces[nFace];
                first.m_pVertexIndices[0] = edge.m_nVertex1;
                first.m_pVertexIndices[1] = edge.m_nVertex2;
                first.m_pVertexIndices[2] = edge.m_nVertex1;
                first.m_pNormalIndices[0] = other.m_pNormalIndices[0];
                first.m_pNormalIndices[1] = current.m_pNormalIndices[0];
                first.m_pNormalIndices[2] = current.m_pNormalIndices[0];
                second.m_pVertexIndices[0] = edge.m_nVertex2;
                second.m_pVertexIndices[1] = edge.m_nVertex1;
                second.m_pVertexIndices[2] = edge.m_nVertex2;
                second.m_pNormalIndices[0] = current.m_pNormalIndices[0];
                second.m_pNormalIndices[1] = other.m_pNormalIndices[0];
                second.m_pNormalIndices[2] = other.m_pNormalIndices[0];
                lstFins.Add(first);
                lstFins.Add(second);
                lstEdges.Remove(edge);
            }
            else
            {
                lstEdges.Add(edge);
            }
        }
    }
    if (lstEdges.m_nCount != 0)
    {
        sprintf(sBuffer, "Part %s in Model %s has %d non-manifold edges.", TranslateNodeName(),
                m_pModel->AsModel()->m_sName, lstEdges.m_nCount);
    }
    for (int i = 0; i < lstFins.GetSize(); i++)
    {
        m_pPostProcess->m_lFaces.Add(lstFins[i]);
    }
}

// PC 0x00626C70
void MdlNodeTriMesh::BuildIndexArrays()
{
    if (g_bTrimeshPerformancePostProcess)
    {
        OptimizeFacesForTriLists();
    }
    int nPrimitiveType = Aurora::PRIMITIVE_TRIANGLES;
    int nIndices = 3 * m_lFaces.GetSize();
    int nSize = nIndices * sizeof(unsigned short);
    unsigned short* pIndices = new unsigned short[nIndices];
    for (int nFace = 0; nFace < m_lFaces.GetSize(); nFace++)
    {
        for (int nCorner = 0; nCorner < 3; nCorner++)
        {
            pIndices[(unsigned short)(3 * nFace + nCorner)] = m_lFaces[nFace].m_anVertexIndices[nCorner];
        }
    }
    if (g_bTrimeshPerformancePostProcess)
    {
        unsigned int nStripIndices;
        unsigned short* pStripIndices;
        AurStripifyIndices(m_lFaces.GetSize(), pIndices, &nStripIndices, &pStripIndices, 0);
        int nListMisses = calculateVertexCacheMisses(pIndices, nIndices, Aurora::PRIMITIVE_TRIANGLES,
                                                     MDL_VERTEX_CACHE_SIZE, CACHE_FIFO);
        if (calculateVertexCacheMisses(pStripIndices, nStripIndices, Aurora::PRIMITIVE_TRIANGLE_STRIP,
                                       MDL_VERTEX_CACHE_SIZE, CACHE_FIFO) <= nListMisses + 3)
        {
            unsigned int nLimit = (unsigned int)(nIndices * MDL_STRIP_INDEX_RATIO);
            if (nStripIndices < nLimit)
            {
                nPrimitiveType = Aurora::PRIMITIVE_TRIANGLE_STRIP;
                delete[] pIndices;
                nIndices = nStripIndices;
                nSize = nStripIndices * sizeof(unsigned short);
                pIndices = new unsigned short[nStripIndices];
                memcpy(pIndices, pStripIndices, nStripIndices * sizeof(unsigned short));
            }
        }
        delete[] pStripIndices;
    }
    m_nIndexCount = nIndices;
    m_nIndexOffset = 0;
    m_nPrimitiveType = nPrimitiveType;
    D3DRender::RequestPool(Aurora::POOL_INDEX, nSize, AurDirectX::RequestPoolManager::POOL_DYNAMIC, 0, &m_nIndexPool);
    unsigned short* pPool = (unsigned short*)D3DRender::LockPool(GetIndexPool(), 0, 0, D3DLOCK_DISCARD);
    for (int i = 0; i < m_nIndexCount; i++)
    {
        pPool[i] = pIndices[i];
    }
    D3DRender::UnlockPool(GetIndexPool());
    delete[] pIndices;
}

// PC 0x00620DF0
void TriangleGradient(Vector* pGradient, Vector& vFirst, Vector& vSecond, float fFirst, float fSecond)
{
    *pGradient = Vector(1.0f, 0.0f, 0.0f);
    Vector vNormal = cross(vFirst, vSecond);
    if (0.0f == magnitude(vNormal))
    {
        return;
    }

    List<float*> lstRows;
    bool bSolved = false;
    float afSolution[3];
    float afMatrix[6];
    memcpy(&afMatrix[0], &vFirst, sizeof(Vector));
    memcpy(&afMatrix[3], &vSecond, sizeof(Vector));
    float afValues[2];
    afValues[0] = fFirst;
    afValues[1] = fSecond;
    GaussianElimination(&bSolved, afSolution, lstRows, afMatrix, afValues, 2, 3);
    if (!bSolved)
    {
        *pGradient = Vector(1.0f, 0.0f, 0.0f);
    }
    else if (lstRows.m_nCount > 1)
    {
        if (fFirst != 0.0f)
        {
            *pGradient = vFirst / fFirst;
        }
        else if (fSecond != 0.0f)
        {
            *pGradient = vSecond / fSecond;
        }
        else
        {
            *pGradient = Vector(1.0f, 0.0f, 0.0f);
        }
    }
    else
    {
        Vector vFree(lstRows[0][0], lstRows[0][1], lstRows[0][2]);
        Vector vSolution(afSolution[0], afSolution[1], afSolution[2]);
        float fScale = -(vSolution * vNormal);
        float fDenominator = vNormal * vFree;
        if (fDenominator != 0.0f)
        {
            fScale = fScale / fDenominator;
        }
        *pGradient = vFree * fScale + vSolution;
    }
    for (int i = 0; i < lstRows.m_nCount; i++)
    {
        delete[] lstRows[i];
    }
}

// PC 0x00621090
void MdlNodeTriMesh::CalculateTangentSpaceBasis()
{
    unsigned long nPool = m_pModel->AsModel()->m_nVertexPool;
    unsigned char* pVertexData = (unsigned char*)D3DRender::LockPool(nPool, 0, 0, D3DLOCK_DISCARD);
    Vector vS;
    Vector vT;
    Matrix matBasis;
    Vector vTangent;
    Vector vBinormal;
    Matrix* pFaceBases = new Matrix[m_lFaces.m_nCount];

    int nFace;
    for (nFace = 0; nFace < m_lFaces.m_nCount; nFace++)
    {
        Vector vPosition0;
        vPosition0 = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[0]]->m_vPosition;
        Vector vPosition1;
        vPosition1 = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[1]]->m_vPosition;
        Vector vPosition2;
        vPosition2 = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[2]]->m_vPosition;
        Vector vTexCoord0 = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[0]]->m_vTexture0;
        Vector vTexCoord1 = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[1]]->m_vTexture0;
        Vector vTexCoord2 = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[2]]->m_vTexture0;
        Vector vEdge1 = vPosition1 - vPosition0;
        Vector vEdge2 = vPosition2 - vPosition0;
        float fS1 = vTexCoord1.m_fX - vTexCoord0.m_fX;
        float fS2 = vTexCoord2.m_fX - vTexCoord0.m_fX;
        float fT1 = vTexCoord1.m_fY - vTexCoord0.m_fY;
        float fT2 = vTexCoord2.m_fY - vTexCoord0.m_fY;
        TriangleGradient(&vT, vEdge1, vEdge2, fS1, fS2);
        TriangleGradient(&vS, vEdge1, vEdge2, fT1, fT2);
        vTangent = normalize(vT);
        vBinormal = normalize(vS);
        Vector vNormal;
        vNormal = cross(vTangent, vBinormal);
        Vector vVertexNormal = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[0]]->m_vNormal;
        if (vNormal * vVertexNormal < 0.0f)
        {
            vBinormal = -vBinormal;
            vNormal = -vNormal;
        }
        matBasis.m_vFirst = vTangent;
        matBasis.m_vSecond = vBinormal;
        matBasis.m_vThird = vNormal;
        pFaceBases[nFace] = matBasis;
    }

    Vector vPosition;
    Vector vOtherPosition;
    for (nFace = 0; nFace < m_lFaces.m_nCount; nFace++)
    {
        for (int nCorner = 0; nCorner < 3; nCorner++)
        {
            vPosition = m_pPostProcess->m_lstVertices[m_lFaces[nFace].m_anVertexIndices[nCorner]]->m_vPosition;
            List<int> lstFaces;
            List<float> lstAngles;
            int nSmoothingGroup = m_pPostProcess->m_lFaces[nFace].m_nSmoothingGroup;
            for (int nOtherFace = 0; nOtherFace < m_lFaces.m_nCount; nOtherFace++)
            {
                for (int nOtherCorner = 0; nOtherCorner < 3; nOtherCorner++)
                {
                    if (nOtherFace != nFace || nOtherCorner == nCorner)
                    {
                        vOtherPosition = m_pPostProcess->m_lstVertices[m_lFaces[nOtherFace].m_anVertexIndices[nOtherCorner]]->m_vPosition;
                        if (equal(vPosition, vOtherPosition) &&
                            (nOtherFace == nFace ||
                             (nSmoothingGroup & m_pPostProcess->m_lFaces[nOtherFace].m_nSmoothingGroup) != 0))
                        {
                            Vector vCenter = vOtherPosition;
                            Vector vNext = m_pPostProcess->m_lstVertices[m_lFaces[nOtherFace].m_anVertexIndices[(nOtherCorner + 1) % 3]]->m_vPosition;
                            Vector vPrevious = m_pPostProcess->m_lstVertices[m_lFaces[nOtherFace].m_anVertexIndices[(nOtherCorner + 2) % 3]]->m_vPosition;
                            Vector vToNext;
                            vToNext = normalize(vNext - vCenter);
                            Vector vToPrevious;
                            vToPrevious = normalize(vPrevious - vCenter);
                            float fCosine = vToNext * vToPrevious;
                            if (fCosine < -1.0f)
                            {
                                fCosine = -1.0f;
                            }
                            else if (fCosine > 1.0f)
                            {
                                fCosine = 1.0f;
                            }
                            lstAngles.Add((float)acos(fCosine));
                            lstFaces.Add(nOtherFace);
                            break;
                        }
                    }
                }
            }
            Matrix matAverage(Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
            for (int i = 0; i < lstFaces.m_nCount; i++)
            {
                Matrix& mFace = pFaceBases[lstFaces[i]];
                float fAngle = lstAngles[i];
                matAverage.m_vFirst += mFace.m_vFirst * fAngle;
                matAverage.m_vSecond += mFace.m_vSecond * fAngle;
                matAverage.m_vThird += mFace.m_vThird * fAngle;
            }
            matAverage.m_vFirst.Normalize();
            matAverage.m_vSecond.Normalize();
            matAverage.m_vThird.Normalize();
            matAverage = Transpose(matAverage);
            int nVertex = m_lFaces[nFace].m_anVertexIndices[nCorner];
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride) = matAverage.m_vFirst.m_fX;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 4) = matAverage.m_vSecond.m_fX;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 8) = matAverage.m_vThird.m_fX;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 12) = matAverage.m_vFirst.m_fY;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 16) = matAverage.m_vSecond.m_fY;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 20) = matAverage.m_vThird.m_fY;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 24) = matAverage.m_vFirst.m_fZ;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 28) = matAverage.m_vSecond.m_fZ;
            *(float*)(pVertexData + m_TangentBases + m_nVertexOffset + nVertex * m_nVertexStride + 32) = matAverage.m_vThird.m_fZ;
        }
    }
    delete[] pFaceBases;
    nPool = m_pModel->AsModel()->m_nVertexPool;
    D3DRender::UnlockPool(nPool);
}

// PC 0x00626E60
void MdlNodeTriMesh::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    if (nPass == 1)
    {
        if (m_fMaxAnimDistance == 1.0e10f)
        {
            m_fMaxAnimDistance = RecursiveGetMaxAnimDistance(((Model*)m_pModel)->m_pSupermodel, this);
        }
    }
    else if (nPass == 0 && m_nVertexCount <= 0 &&
             (!IsMdlNodeAABB() || AsMdlNodeAABB()->m_lVertices.m_nCount <= 0))
    {
        if (VerifyValidTriMeshDataDispatch())
        {
            PostProcessAsciiVertices();
            CreateProcessedVerticesDispatch();
            BuildIndexArrays();
            CalculatePlaneValues();
            if (!IsMdlNodeAABB())
            {
                CreateInterleavedData();
            }
            else
            {
                AsMdlNodeAABB()->CreateCPUData();
                if (aabbhaveinterleaveddata)
                {
                    CreateInterleavedData();
                }
                else
                {
                    m_nVertexCount = 0;
                    m_nVertexStride = 0;
                }
            }
            if (m_pNodeMaterial != NULL && m_pNodeMaterial->HasBumpMap())
            {
                CalculateTangentSpaceBasis();
            }
            RemoveTemporaryArraysDispatch();
        }
        else
        {
            RemoveTemporaryArraysDispatch();
        }
    }
}

void MdlNodeTriMesh::ComputeLocalSurfaceArea(List<MaxFace>& lFaces, float& fArea)
{
    fArea = 0.0f;
    unsigned long nPool = m_pModel->AsModel()->m_nVertexPool;
    unsigned char* pData = (unsigned char*)D3DRender::LockPool(nPool, 0, 0, D3DLOCK_READONLY);
    unsigned int nOffset = m_nVertexOffset;
    for (int i = 0; i < lFaces.m_nCount; i++)
    {
        float* pVertex0 = (float*)(pData + nOffset + m_nVertexStride * lFaces[i].m_anVertexIndices[0]);
        Vector vVertex0(pVertex0[0], pVertex0[1], pVertex0[2]);
        float* pVertex1 = (float*)(pData + nOffset + m_nVertexStride * lFaces[i].m_anVertexIndices[1]);
        Vector vVertex1(pVertex1[0], pVertex1[1], pVertex1[2]);
        float* pVertex2 = (float*)(pData + nOffset + m_nVertexStride * lFaces[i].m_anVertexIndices[2]);
        Vector vVertex2(pVertex2[0], pVertex2[1], pVertex2[2]);
        Vector vEdge1 = vVertex1 - vVertex0;
        Vector vEdge2 = vVertex2 - vVertex0;
        Vector vNormal = cross(vEdge2, vEdge1);
        float fFaceArea = magnitude(vNormal);
        fFaceArea *= 0.5f;
        fArea += fFaceArea;
    }
    nPool = m_pModel->AsModel()->m_nVertexPool;
    D3DRender::UnlockPool(nPool);
}

// PC 0x0061E0F0
void MdlNodeTriMesh::CreateInterleavedData()
{
    VertexData* pVertex = m_pPostProcess->m_lstVertices[0];
    m_nVertexFormat |= VERTEX_FORMAT_POSITION | VERTEX_FORMAT_NORMAL;
    m_nPositionOffset = 0;
    m_nNormalOffset = sizeof(Vector);
    int nStride = 2 * sizeof(Vector);
    if (m_pPostProcess->m_lColors.m_nCount > 0)
    {
        m_nColorOffset = nStride;
        m_nVertexFormat |= VERTEX_FORMAT_COLOR;
        nStride += sizeof(unsigned long);
    }
    if (m_pPostProcess->m_lVertexAlphas.m_nCount > 0)
    {
        m_nVertexFormat |= VERTEX_FORMAT_ALPHA;
        m_nAlphaOffset = nStride;
        nStride += sizeof(float);
    }
    if (pVertex->HasTexture(1))
    {
        m_nTextureCount++;
        m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD0;
        m_nTexCoord0Offset = nStride;
        nStride += 2 * sizeof(float);
    }
    if (pVertex->HasTexture(2))
    {
        m_nTextureCount++;
        m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD1;
        m_nTexCoord1Offset = nStride;
        nStride += 2 * sizeof(float);
    }
    if (pVertex->HasTexture(4))
    {
        m_nTextureCount++;
        m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD2;
        m_nTexCoord2Offset = nStride;
        nStride += 2 * sizeof(float);
    }
    if (pVertex->HasTexture(8))
    {
        m_nTextureCount++;
        m_nVertexFormat |= VERTEX_FORMAT_TEXCOORD3;
        m_nTexCoord3Offset = nStride;
        nStride += 2 * sizeof(float);
    }
    if (m_pNodeMaterial != NULL && m_pNodeMaterial->HasBumpMap())
    {
        m_nVertexFormat |= VERTEX_FORMAT_TANGENT_SPACE;
        m_TangentBases = nStride;
        nStride += 3 * sizeof(Vector);
    }
    m_nVertexStride = nStride;
}

// PC 0x00621D60
void MdlNodeAABB::CreateCPUData()
{
    VertexData* pFirst = m_pPostProcess->m_lstVertices[0];
    m_lVertices.SetSize(m_nVertexCount);
    if (pFirst->HasTexture(2))
    {
        m_lTextureCoordinates.SetSize(m_nVertexCount);
    }
    for (int i = 0; i < m_nVertexCount; i++)
    {
        VertexData* pVertex = m_pPostProcess->m_lstVertices[i];
        m_lVertices[i] = pVertex->m_vPosition;
        if (pFirst->HasTexture(2))
        {
            RenderVertexT& cCoordinate = m_lTextureCoordinates[i];
            cCoordinate.u = pVertex->m_vTexture1.m_fX;
            cCoordinate.v = pVertex->m_vTexture1.m_fY;
        }
    }
}

// PC 0x00621E20
bool MdlNodeTriMesh::VerifyValidTriMeshDataDispatch()
{
    if (m_nNodeType == MDLNODE_TRIMESH_ID)
    {
        return AsMdlNodeTriMesh()->InternalVerifyValidTriMeshData();
    }
    else if (m_nNodeType == MDLNODE_SKIN_ID)
    {
        return AsMdlNodeSkin()->InternalVerifyValidTriMeshData();
    }
    else if (m_nNodeType == MDLNODE_AABB_ID)
    {
        return AsMdlNodeAABB()->InternalVerifyValidTriMeshData();
    }
    else if (m_nNodeType == MDLNODE_WEAPONTRAIL_ID)
    {
        return AsMdlNodeWeaponTrail()->InternalVerifyValidTriMeshData();
    }
    else if (m_nNodeType == MDLNODE_CLOTH_ID)
    {
        return AsMdlNodeCloth()->InternalVerifyValidTriMeshData() ? true : false;
    }
    return false;
}

// PC 0x0061E200
bool MdlNodeTriMesh::InternalVerifyValidTriMeshData()
{
    char sBuffer[256];
    if (m_pPostProcess != NULL && m_pPostProcess->m_lFaces.GetSize() != 0)
    {
        int nFaces = m_pPostProcess->m_lFaces.m_nCount;
        const char* sIndices = 0;
        if (m_pPostProcess->m_lTexIndices1.m_nCount != 0 && m_pPostProcess->m_lTexIndices1.m_nCount != nFaces)
        {
            sIndices = "texture1";
        }
        else if (m_pPostProcess->m_lTexIndices2.m_nCount != 0 && m_pPostProcess->m_lTexIndices2.m_nCount != nFaces)
        {
            sIndices = "texture2";
        }
        else if (m_pPostProcess->m_lTexIndices3.m_nCount != 0 && m_pPostProcess->m_lTexIndices3.m_nCount != nFaces)
        {
            sIndices = "texture3";
        }
        if (sIndices != NULL)
        {
            sprintf(sBuffer, "Trimesh %s on model %s does not have the same number of %s indices as the number of faces.",
                    TranslateNodeName(), m_pModel->m_sName, sIndices);
            return false;
        }
        if (!IsMdlNodeWeaponTrail() && m_pPostProcess->m_lColors.m_nCount != 0 &&
            m_pPostProcess->m_lColors.m_nCount != m_pPostProcess->m_lPositions.m_nCount)
        {
            sprintf(sBuffer, "Trimesh %s on model %s does not have the same number of colors as the number of verts.",
                    TranslateNodeName(), m_pModel->m_sName);
            return false;
        }
        return true;
    }
    sprintf(sBuffer, "Trimesh %s on model %s has no faces.", TranslateNodeName(), m_pModel->m_sName);
    return false;
}

// PC 0x0061E380
bool MdlNodeSkin::InternalVerifyValidTriMeshData()
{
    char sBuffer[256];
    if (!MdlNodeTriMesh::InternalVerifyValidTriMeshData())
    {
        return false;
    }
    if (m_lstSkinWeights.m_nCount != m_pPostProcess->m_lPositions.m_nCount)
    {
        sprintf(sBuffer, "Skin %s on model %s does not have the same number of weights as the number of verts.",
                TranslateNodeName(), m_pModel->m_sName);
        return false;
    }
    return true;
}

// PC 0x0061E400
bool MdlNodeWeaponTrail::InternalVerifyValidTriMeshData()
{
    char sBuffer[256];
    if (!MdlNodeTriMesh::InternalVerifyValidTriMeshData())
    {
        return false;
    }
    if (m_pPostProcess->m_lPositions.m_nCount < WEAPONTRAIL_ASCII_VERTICES)
    {
        sprintf(sBuffer, "Weaponblur %s on model %s does not have enough verts (need %d)",
                TranslateNodeName(), m_pModel->m_sName, WEAPONTRAIL_ASCII_VERTICES);
        return false;
    }
    if (m_pPostProcess->m_lPositions.m_nCount != m_pPostProcess->m_lColors.m_nCount)
    {
        sprintf(sBuffer, "Weaponblur %s on model %s has number of colors != number of verts.",
                TranslateNodeName(), m_pModel->m_sName);
        return false;
    }
    for (int nVertex = 0; nVertex < WEAPONTRAIL_ASCII_VERTICES; nVertex++)
    {
        int nColor;
        for (nColor = 0; nColor < m_pPostProcess->m_lColors.m_nCount; nColor++)
        {
            if ((int)(m_pPostProcess->m_lColors[nColor].m_fX * 255.0f + 0.5f) == nVertex)
            {
                break;
            }
        }
        if (nColor == m_pPostProcess->m_lColors.m_nCount)
        {
            sprintf(sBuffer, "Weaponblur %s on model %s does not have an ascii vertex for render vertex %d (%d should be in the red channel of one of the vertex colors, as a float).",
                    TranslateNodeName(), m_pModel->m_sName, nVertex, nVertex);
            return false;
        }
    }
    return true;
}

//
bool MdlNodeCloth::InternalVerifyValidTriMeshData()
{
    return MdlNodeTriMesh::InternalVerifyValidTriMeshData();
}

// PC 0x00626090
void MdlNodeWeaponTrail::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    if (nPass == 1)
    {
        if (m_fMaxAnimDistance == 1.0e10f)
        {
            m_fMaxAnimDistance = RecursiveGetMaxAnimDistance(((Model*)m_pModel)->m_pSupermodel, this);
        }
    }
    else if (nPass == 0 && m_nVertexCount <= 0)
    {
        if (!VerifyValidTriMeshDataDispatch())
        {
            RemoveTemporaryArraysDispatch();
            return;
        }
        PostProcessAsciiVertices();
        CreateProcessedVerticesDispatch();
        m_nVertexCount = WEAPONTRAIL_ASCII_VERTICES;
        m_pVertexPositions = (Vector*)new char[m_nVertexCount * sizeof(Vector)];
        m_pVertexNormals = (Vector*)new char[m_nVertexCount * sizeof(Vector)];
        m_pTextureCoordinates = new float[m_nVertexCount * 2];
        m_nTextureCount++;
        int nVertex;
        for (nVertex = 0; nVertex < WEAPONTRAIL_ASCII_VERTICES; nVertex++)
        {
            int nAscii = 0;
            while ((int)(m_pPostProcess->m_lColors[nAscii].m_fX * 255.0f + 0.5f) != nVertex)
            {
                nAscii++;
            }
            m_pTextureCoordinates[2 * nVertex] = m_pPostProcess->m_lTextureCoordinates0[nAscii].m_fX;
            m_pTextureCoordinates[2 * nVertex + 1] = m_pPostProcess->m_lTextureCoordinates0[nAscii].m_fY;
            m_pVertexPositions[nVertex].m_fX = m_pPostProcess->m_lPositions[nAscii].m_fX;
            m_pVertexPositions[nVertex].m_fY = m_pPostProcess->m_lPositions[nAscii].m_fY;
            m_pVertexPositions[nVertex].m_fZ = m_pPostProcess->m_lPositions[nAscii].m_fZ;
        }
        for (nVertex = 0; nVertex < WEAPONTRAIL_ASCII_VERTICES; nVertex++)
        {
            int nFirst = nVertex;
            if (nFirst / 2 == 1)
            {
                nFirst -= 2;
            }
            if (nFirst % 2 == 1)
            {
                nFirst -= 1;
            }
            Vector vNormal;
            int nSecond = nFirst + 1;
            int nThird = nFirst + 2;
            vNormal = NormalOf(m_pVertexPositions[nFirst], m_pVertexPositions[nThird], m_pVertexPositions[nSecond]);
            m_pVertexNormals[nVertex].m_fX = vNormal.m_fX;
            m_pVertexNormals[nVertex].m_fY = vNormal.m_fY;
            m_pVertexNormals[nVertex].m_fZ = vNormal.m_fZ;
        }
        m_nVertexStride = 0;
        RemoveTemporaryArraysDispatch();
    }
}

// PC 0x00626F60
void MdlNodeCloth::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    char sBuffer[1024];
    if (nPass == 1)
    {
        if (m_fMaxAnimDistance == 1.0e10f)
        {
            m_fMaxAnimDistance = RecursiveGetMaxAnimDistance(((Model*)m_pModel)->m_pSupermodel, this);
        }
    }
    else if (nPass == 0)
    {
        if (!VerifyValidTriMeshDataDispatch())
        {
            RemoveTemporaryArraysDispatch();
            return;
        }
        int nCenter = 0;
        Vector vCenter;
        MdlNodeTriMesh::InternalPostProcess(0, pRoot);
        Model* pModel = m_pModel->AsModel();
        unsigned char* pBuffer = (unsigned char*)D3DRender::LockPool(pModel->GetVertexPool(), 0, 0,
                                                                     D3DLOCK_DISCARD);
        int i;
        for (i = 0; i < m_nVertexCount; i++)
        {
            float fX = ((float*)(pBuffer + m_nPositionOffset + m_nVertexOffset + i * m_nVertexStride))[0];
            float fY = ((float*)(pBuffer + m_nPositionOffset + m_nVertexOffset + i * m_nVertexStride))[1];
            float fZ = ((float*)(pBuffer + m_nPositionOffset + m_nVertexOffset + i * m_nVertexStride))[2];
            vCenter.m_fX = fX;
            vCenter.m_fY = fY;
            vCenter.m_fZ = fZ;
        }
        vCenter = vCenter / (float)m_nVertexCount;
        float fClosest = 100000000.0f;
        float fFarthest = 0.0f;
        for (i = 0; i < m_nVertexCount; i++)
        {
            float* pPosition = (float*)(pBuffer + m_nPositionOffset + m_nVertexOffset + i * m_nVertexStride);
            Vector vPosition(pPosition[0], pPosition[1], pPosition[2]);
            float fDistance = magnitude(vPosition - vCenter);
            if (fDistance < fClosest)
            {
                fClosest = fDistance;
                nCenter = i;
            }
            if (fDistance > fFarthest)
            {
                fFarthest = fDistance;
            }
        }
        m_fSphereRadius = fFarthest + fClosest;
        m_nCenterVertex = nCenter;
        m_pVertexPositions = (Vector*)new char[m_nVertexCount * sizeof(Vector)];
        for (i = 0; i < m_nVertexCount; i++)
        {
            Vector* pPosition = (Vector*)(pBuffer + m_nPositionOffset + m_nVertexOffset + i * m_nVertexStride);
            m_pVertexPositions[i] = *pPosition;
        }
        int nPool = m_pModel->AsModel()->m_nVertexPool;
        D3DRender::UnlockPool(nPool);

        for (i = 0; i < m_lFaces.GetSize(); i++)
        {
            NormalCalc calc;
            SetNormalCalc(calc, m_lFaces[i].m_anVertexIndices[0], m_lFaces[i].m_anVertexIndices[1],
                          m_lFaces[i].m_anVertexIndices[2]);
            m_lNormalCalcs.AddUnique(calc);
            SetNormalCalc(calc, m_lFaces[i].m_anVertexIndices[1], m_lFaces[i].m_anVertexIndices[2],
                          m_lFaces[i].m_anVertexIndices[0]);
            m_lNormalCalcs.AddUnique(calc);
            SetNormalCalc(calc, m_lFaces[i].m_anVertexIndices[2], m_lFaces[i].m_anVertexIndices[0],
                          m_lFaces[i].m_anVertexIndices[1]);
            m_lNormalCalcs.AddUnique(calc);
        }
        m_lVertexFaces.SetSize(m_nVertexCount);
        for (i = 0; i < m_nVertexCount; i++)
        {
            for (int nFace = 0; nFace < m_lFaces.GetSize(); nFace++)
            {
                if (m_lFaces[nFace].m_anVertexIndices[0] == i || m_lFaces[nFace].m_anVertexIndices[1] == i ||
                    m_lFaces[nFace].m_anVertexIndices[2] == i)
                {
                    m_lVertexFaces[i].Add(nFace);
                }
            }
        }
        m_lPreviousPositions.SetSize(m_nVertexCount);
        m_lBoundsVertices.m_nCount = 0;
        float fHalfOverflow = cm_fBBoxOverflow * 0.5f;
        float fBoundsDistance = fHalfOverflow * fHalfOverflow;
        for (i = 0; i < m_nVertexCount; i++)
        {
            Vector& vVertex = *(Vector*)(pBuffer + m_nPositionOffset + m_nVertexOffset + i * m_nVertexStride);
            int nBound;
            for (nBound = 0; nBound < m_lBoundsVertices.m_nCount; nBound++)
            {
                int nOther = m_lBoundsVertices[nBound];
                Vector vDelta = *(Vector*)(pBuffer + m_nPositionOffset + m_nVertexOffset + nOther * m_nVertexStride) - vVertex;
                float fDistance = vDelta * vDelta;
                if (fDistance < fBoundsDistance)
                {
                    break;
                }
            }
            if (nBound == m_lBoundsVertices.m_nCount)
            {
                m_lBoundsVertices.Add(i);
            }
        }
        for (i = 0; i < m_lFixedConstraints.m_nCount; i++)
        {
            ClothConstraint& constraint = m_lFixedConstraints[i];
            if (constraint.m_fRestLength < 0.001f)
            {
                Vector vFirst = m_pVertexPositions[constraint.m_nVertex1];
                Vector vSecond = m_pVertexPositions[constraint.m_nVertex2];
                float fRestLength = 0.001f;
                sprintf(sBuffer, "Cloth node %s, fixed constraint between vertex at (%f,%f,%f) and vertex at (%f,%f,%f) has too small of a restdist (%f).  Setting to %f.",
                        TranslateNodeName(), vFirst.m_fX, vFirst.m_fY, vFirst.m_fZ, vSecond.m_fX, vSecond.m_fY,
                        vSecond.m_fZ, constraint.m_fRestLength, fRestLength);
                constraint.m_fRestLength = fRestLength;
            }
        }
        for (i = 0; i < m_lMovableConstraints.m_nCount; i++)
        {
            ClothConstraint& constraint = m_lMovableConstraints[i];
            if (constraint.m_fRestLength < 0.001f)
            {
                Vector vFirst = m_pVertexPositions[constraint.m_nVertex1];
                Vector vSecond = m_pVertexPositions[constraint.m_nVertex2];
                float fRestLength = 0.001f;
                sprintf(sBuffer, "Cloth node %s, movable constraint between vertex at (%f,%f,%f) and vertex at (%f,%f,%f) has too small of a restdist (%f).  Setting to %f.",
                        TranslateNodeName(), vFirst.m_fX, vFirst.m_fY, vFirst.m_fZ, vSecond.m_fX, vSecond.m_fY,
                        vSecond.m_fZ, constraint.m_fRestLength, fRestLength);
                constraint.m_fRestLength = fRestLength;
            }
        }
    }
}

// PC 0x00621E90
void MdlNodeCloth::InternalCreateProcessedVertices()
{
    List<int> lstAsciiVertices;
    List<int> lstRenderVertices;
    int nFaces = m_pPostProcess->m_lFaces.GetSize();
    m_lFaces.SetSize(nFaces);
    int i;
    for (i = 0; i < m_pPostProcess->m_lFaces.m_nCount; i++)
    {
        m_lFaces[i].m_nSurfaceType = m_pPostProcess->m_lFaces[i].m_nSurfaceType;
    }
    for (i = 0; i < m_pPostProcess->m_lFaces.m_nCount; i++)
    {
        for (int nCorner = 0; nCorner < 3; nCorner++)
        {
            int nPosition = m_pPostProcess->m_lFaces[i].m_pVertexIndices[nCorner];
            Vector& vPosition = m_pPostProcess->m_lPositions[nPosition];
            Vector* pTexture0 = m_pPostProcess->HasTexIndices(0)
                ? &m_pPostProcess->m_lTextureCoordinates0[m_pPostProcess->m_lFaces[i].m_pTexIndices0[nCorner]] : NULL;
            Vector* pTexture1 = m_pPostProcess->HasTexIndices(1)
                ? &m_pPostProcess->m_lTextureCoordinates1[m_pPostProcess->m_lFaces[i].m_pTexIndices1[nCorner]] : NULL;
            Vector* pTexture2 = m_pPostProcess->HasTexIndices(2)
                ? &m_pPostProcess->m_lTextureCoordinates2[m_pPostProcess->m_lFaces[i].m_pTexIndices2[nCorner]] : NULL;
            Vector* pTexture3 = m_pPostProcess->HasTexIndices(3)
                ? &m_pPostProcess->m_lTextureCoordinates3[m_pPostProcess->m_lFaces[i].m_pTexIndices3[nCorner]] : NULL;
            Vector& vNormal = m_pPostProcess->m_lNormals[m_pPostProcess->m_lFaces[i].m_pNormalIndices[nCorner]];
            Vector* pColor = 0;
            if (m_pPostProcess->m_lColors.m_nCount > 0)
            {
                pColor = &m_pPostProcess->m_lColors[nPosition];
            }
            float* pfAlpha = 0;
            if (m_pPostProcess->m_lVertexAlphas.m_nCount > 0)
            {
                pfAlpha = &m_pPostProcess->m_lVertexAlphas[nPosition];
            }
            VertexData* pVertex = new VertexData(vPosition, vNormal, pTexture0, pTexture1, pTexture2, pTexture3,
                                                 pColor, pfAlpha);
            int nVertex;
            bool bFound = false;
            for (nVertex = 0; nVertex < m_pPostProcess->m_lstVertices.m_nCount; nVertex++)
            {
                if (*m_pPostProcess->m_lstVertices[nVertex] == *pVertex)
                {
                    bFound = true;
                    break;
                }
            }
            if (bFound)
            {
                delete pVertex;
                lstAsciiVertices.Add(nPosition);
                m_lFaces[i].m_anVertexIndices[nCorner] = nVertex;
                lstRenderVertices.Add(nVertex);
            }
            else
            {
                m_lFaces[i].m_anVertexIndices[nCorner] = m_pPostProcess->m_lstVertices.m_nCount;
                m_pPostProcess->m_lstVertices.Add(pVertex);
                lstAsciiVertices.Add(nPosition);
                lstRenderVertices.Add(m_lFaces[i].m_anVertexIndices[nCorner]);
            }
        }
    }
    m_nVertexCount = m_pPostProcess->m_lstVertices.m_nCount;

    for (i = 0; i < m_lMovableConstraints.m_nCount; i++)
    {
        ClothConstraint& constraint = m_lMovableConstraints[i];
        int nVertex = constraint.m_nVertex1;
        constraint.m_nVertex1 = lstRenderVertices[lstAsciiVertices.IndexOf(nVertex)];
        nVertex = constraint.m_nVertex2;
        constraint.m_nVertex2 = lstRenderVertices[lstAsciiVertices.IndexOf(nVertex)];
    }
    for (i = 0; i < m_lFixedConstraints.m_nCount; i++)
    {
        ClothConstraint& constraint = m_lFixedConstraints[i];
        int nVertex = constraint.m_nVertex1;
        constraint.m_nVertex1 = lstRenderVertices[lstAsciiVertices.IndexOf(nVertex)];
        nVertex = constraint.m_nVertex2;
        constraint.m_nVertex2 = lstRenderVertices[lstAsciiVertices.IndexOf(nVertex)];
    }
    for (i = 0; i < m_lAttachments.m_nCount; i++)
    {
        tmpHardConstraint& attachment = m_lAttachments[i];
        attachment.m_nVertex = lstRenderVertices[lstAsciiVertices.IndexOf(attachment.m_nVertex)];
    }

    if (AsMdlNodeAABB() == NULL)
    {
        for (i = m_lFaces.GetSize(); i--;)
        {

            if (m_lFaces[i].m_anVertexIndices[0] == m_lFaces[i].m_anVertexIndices[1] ||
                m_lFaces[i].m_anVertexIndices[0] == m_lFaces[i].m_anVertexIndices[2] ||
                m_lFaces[i].m_anVertexIndices[1] == m_lFaces[i].m_anVertexIndices[2])
            {
                m_lFaces.DelIndex(i);
            }
        }
    }
    for (i = m_lMovableConstraints.m_nCount - 1; i >= 0; i--)
    {
        ClothConstraint& constraint = m_lMovableConstraints[i];
        if (constraint.m_nVertex1 == constraint.m_nVertex2)
        {
            m_lMovableConstraints.DelIndex(i);
        }
    }
    for (i = 0; i < m_lFixedConstraints.m_nCount; i++)
    {
        ClothConstraint& constraint = m_lFixedConstraints[i];
        if (constraint.m_nVertex1 == constraint.m_nVertex2)
        {
            m_lFixedConstraints.DelIndex(i);
        }
    }
}

// PC 0x006224F0
void MdlNodeLight::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    if (nPass == 1)
    {
        if (m_fMaxAnimDistance == 1.0e10f)
        {
            m_fMaxAnimDistance = RecursiveGetMaxAnimDistance(((Model*)m_pModel)->m_pSupermodel, this);
        }
    }
    else if (nPass == 0)
    {
        m_lstTextures.SetSize(m_lstTextureNames.m_nCount);
        for (int i = m_lstTextureNames.m_nCount; i--;)
        {
            m_lstTextures[i] = AurTextureGet(m_lstTextureNames[i]);
        }
    }
}

// PC 0x0061E5B0
void MdlNodeEmitter::InternalPostProcess(int nPass, MdlNode* pRoot)
{
    if (nPass == 1)
    {
        if (m_fMaxAnimDistance == 1.0e10f)
        {
            m_fMaxAnimDistance = RecursiveGetMaxAnimDistance(((Model*)m_pModel)->m_pSupermodel, this);
        }
    }
    else if (nPass == 0)
    {
        Model* pModel = m_pModel->AsModel();
        if (pModel && pModel->m_fRadius < MDL_EMITTER_MINIMUM_RADIUS)
        {
            pModel->m_fRadius = MDL_EMITTER_MINIMUM_RADIUS;
        }
    }
}

// PC 0x00622570
void MdlNodeTriMesh::InternalRemoveTemporaryArrays()
{
    if (m_pPostProcess)
    {
        for (int i = 0; i < m_pPostProcess->m_lstVertices.m_nCount; i++)
        {
            delete m_pPostProcess->m_lstVertices[i];
        }
        m_pPostProcess->m_lstVertices.SetSize(0);
    }
    delete m_pPostProcess;
    m_pPostProcess = NULL;
}

void MdlNodeSkin::InternalRemoveTemporaryArrays()
{
    MdlNodeTriMesh::InternalRemoveTemporaryArrays();
}

void MdlNodeCloth::InternalRemoveTemporaryArrays()
{
    MdlNodeTriMesh::InternalRemoveTemporaryArrays();
}

// PC 0x0061E610
void PostProcessModelRecursive(MdlNode* pNode, MdlNode* pRoot, Model* pModel, bool bRecurse)
{
    pNode->PostProcessDispatch(1, pRoot);
    if (pNode->IsMdlNodeTriMesh())
    {
        MdlNodeTriMesh* pMesh = (MdlNodeTriMesh*)pNode;
        if (pMesh->HasUVAnimInfo() && pMesh->m_nTexCoord0Offset != NO_VERTEX_ARRAY_OFFSET)
            pModel->m_bAnimatedUVs = 1;
    }
    if (bRecurse)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
        {
            PostProcessModelRecursive(pNode->m_lChildren[i], pRoot, pModel, true);
        }
    }
}

void VerifyModelValid(Model* pModel)
{
}

// PC 0x00624B60
void PostProcessModel(Model* pModel)
{
    if (!(pModel->m_nType & MaxTree::BINARY_TYPE_FLAG) && !disablepostprocessing)
    {
        if (pModel->m_pRootNode != NULL)
        {
            if (pModel->m_Classification.m_bAllRooms)
            {
                PostProcessModelRecursive(pModel->m_pRootNode, NULL, pModel, false);
                for (int i = 0; i < pModel->m_pRootNode->m_lChildren.m_nCount; i++)
                {
                    MdlNode* pChild = pModel->m_pRootNode->m_lChildren[i];
                    if (IsNonShadowedRoomGobName(pChild->TranslateNodeName(), pModel->m_sName) ||
                        IsShadowedRoomGobName(pChild->TranslateNodeName(), pModel->m_sName))
                    {
                        PostProcessModelRecursive(pChild, pChild, pModel, true);
                    }
                    else
                    {
                        PostProcessModelRecursive(pChild, NULL, pModel, true);
                    }
                }
            }
            else
            {
                PostProcessModelRecursive(pModel->m_pRootNode, NULL, pModel, true);
            }
            if (g_bTrimeshPerformancePostProcess)
            {
                pModel->m_pRootNode->ProcessSkinSeams();
            }

            for (int i = 0; i < g_ModelParsingFlags.m_lTransitionSnaps.GetSize(); i++)
            {
                TransitionSnap_PostProcess* pParsed = g_ModelParsingFlags.m_lTransitionSnaps[i];
                MdlNode* pFirst = findnode(pModel->m_pRootNode, pParsed->m_sFirstNode);
                MdlNode* pSecond = findnode(pModel->m_pRootNode, pParsed->m_sSecondNode);
                if (pFirst != NULL && pSecond != NULL)
                {
                    TransitionSnap snap;
                    snap.m_pFirstNode = pFirst;
                    snap.m_pSecondNode = pSecond;
                    snap.m_vPosition = pParsed->m_vPosition;
                    snap.m_qOrientation = pParsed->m_qOrientation;
                    pModel->m_lTransitionSnaps.Add(snap);
                }
                else
                {
                    char sBuffer[512];
                    sprintf(sBuffer, "Could not find transitionsnap node %s.",
                            !pFirst ? pParsed->m_sFirstNode : pParsed->m_sSecondNode);
                    // INFERRED: nothing reads the message, so a print that compiles out stood here. DEBT: which print, no build has it.
                    AurPrintf("%s", sBuffer);
                }
            }
            if (pModel->m_pSupermodel != NULL)
            {
                for (int i = 0; i < pModel->m_pSupermodel->m_lTransitionSnaps.m_nCount; i++)
                {
                    TransitionSnap& super = pModel->m_pSupermodel->m_lTransitionSnaps[i];
                    MdlNode* pFirst = findnode(pModel->m_pRootNode, super.m_pFirstNode->TranslateNodeName());
                    MdlNode* pSecond = findnode(pModel->m_pRootNode, super.m_pSecondNode->TranslateNodeName());
                    if (pFirst != NULL && pSecond != NULL)
                    {
                        TransitionSnap snap;
                        snap.m_pFirstNode = pFirst;
                        snap.m_pSecondNode = pSecond;
                        snap.m_vPosition = super.m_vPosition;
                        snap.m_qOrientation = super.m_qOrientation;
                        pModel->m_lTransitionSnaps.Add(snap);
                    }
                }
            }
            for (int i = pModel->m_lTransitionSnaps.m_nCount - 1; i >= 0; i--)
            {
                for (int j = 0; j < i; j++)
                {
                    if (pModel->m_lTransitionSnaps[j].m_pFirstNode == pModel->m_lTransitionSnaps[i].m_pFirstNode)
                    {
                        pModel->m_lTransitionSnaps.DelIndex(i);
                        break;
                    }
                }
            }
            for (int i = 0; i < pModel->m_lTransitionSnaps.m_nCount; i++)
            {
                TransitionSnap& snap = pModel->m_lTransitionSnaps[i];
                Vector vFirstPosition;
                Quaternion qFirstOrientation;
                Vector vSecondPosition;
                Quaternion qSecondOrientation;
                MdlNode* pNode;
                vFirstPosition = Vector(0.0f, 0.0f, 0.0f);
                qFirstOrientation = Quaternion();
                for (pNode = snap.m_pFirstNode; pNode != NULL; pNode = pNode->m_pParentNode)
                {
                    // INFERRED: vRotated and the order of the terms in the two walks. DEBT: found by search; the Mac body accepts
                    // them and does not single them out.
                    Vector vRotated = pNode->m_qOrientation * vFirstPosition;
                    vFirstPosition = vRotated + pNode->m_vPosition;
                    qFirstOrientation = pNode->m_qOrientation * qFirstOrientation;
                }
                vSecondPosition = Vector(0.0f, 0.0f, 0.0f);
                qSecondOrientation = Quaternion();
                for (pNode = snap.m_pSecondNode; pNode != NULL; pNode = pNode->m_pParentNode)
                {
                    vSecondPosition = pNode->m_vPosition + pNode->m_qOrientation * vSecondPosition;
                    qSecondOrientation = pNode->m_qOrientation * qSecondOrientation;
                }
                snap.m_vPosition = -qSecondOrientation * (vFirstPosition - vSecondPosition);
                snap.m_qOrientation = -qSecondOrientation * qFirstOrientation;
            }
        }
    }
}