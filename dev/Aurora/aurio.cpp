#include <stdio.h>
#include <string.h>
#include <windows.h>
#include "aurlist.h"
#include "aurora.h"
#include "aurmodel.h"
#include "aurmaterial.h"
#include "aurtexman.h"
#include "aurrenderdx.h"
#include "aurconsole.h"
#include "vertconv.h"

void UpdateAnimFootprint(MdlNodeAnim* pNode, int nSign);
Model* FindModel(char* sName);
void InsertModel(Model* pModel);
void MaxTreeDestructor(void* pTree);
void MaxTreeParseField(void* pTree, char* szField);
void ModelDestructor(void* pModel);
void ModelParseField(void* pModel, char* szField);

extern int animationfootprint;
extern int g_nModelsRead;
extern Model* currentmodel;

// Binary models name their supermodel; 0 loads them without it.
int usesupermodels = 1;

// The binary model format this engine reads, and the platform byte of its header.
#define AURIO_BINARY_VERSION 7
#define AURIO_PLATFORM_PC 1

namespace
{

class Input
{
public:
    class InputBinary
    {
    public:
        MaxTree* Read(void* pModelResource, void* pVertexResource, bool bLite, const char* sName);
        MaxTree* Reset(unsigned char* pModelData, unsigned char* pVertexData, void* pResource);
        MaxTree* ResetLite(unsigned char* pModelData, unsigned char* pVertexData, void* pResource);
        void ResetAnimation(Animation* pAnimation, unsigned char* pModelData,
                            unsigned char* pVertexData);
        void ResetMdlNode(MdlNode* pNode, unsigned char* pModelData,
                          unsigned char* pVertexData);
        void ResetMdlNodeLite(MdlNode* pNode, unsigned char* pModelData,
                              unsigned char* pVertexData);
        void ResetMdlNodeParts(MdlNode* pNode, unsigned char* pModelData,
                               unsigned char* pVertexData);
        void ResetMdlNodePartsLite(MdlNode* pNode, unsigned char* pModelData,
                                   unsigned char* pVertexData);
        void ResetBaseLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetCameraLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetEmitterLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetReferenceLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetTriggerLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetGobLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetCollisionLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetCollisionSphereLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetCollisionCapsuleLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetCollisionLozengeLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetDanglyBoneLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetAnimLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData);
        void ResetTriMeshParts(MdlNodeTriMesh* pNode, unsigned char* pModelData,
                               unsigned char* pVertexData);
        void ResetTriMeshPartsLite(MdlNodeTriMesh* pNode, unsigned char* pModelData,
                                   unsigned char* pVertexData);
        void ResetAABB(MdlNodeAABB* pNode, unsigned char* pModelData,
                       unsigned char* pVertexData);
        void ResetAABBTree(AABB* pNode, unsigned char* pModelData,
                           unsigned char* pVertexData);
        void ResetLight(MdlNodeLight* pNode, unsigned char* pModelData,
                        unsigned char* pVertexData);
        void ResetLightLite(MdlNodeLight* pNode, unsigned char* pModelData,
                            unsigned char* pVertexData);
        void ResetEmitter(MdlNodeEmitter* pNode, unsigned char* pModelData,
                          unsigned char* pVertexData);
        void ResetSkin(MdlNodeSkin* pNode, unsigned char* pModelData,
                       unsigned char* pVertexData);
        void ResetWeaponTrail(MdlNodeWeaponTrail* pNode, unsigned char* pModelData,
                              unsigned char* pVertexData);
        void ResetCloth(MdlNodeCloth* pNode, unsigned char* pModelData,
                        unsigned char* pVertexData);
        void ResetDanglyBone(MdlNodeDanglyBone* pNode, unsigned char* pModelData,
                             unsigned char* pVertexData);
        void ResetAnim(MdlNodeAnim* pNode, unsigned char* pModelData,
                       unsigned char* pVertexData);

        unsigned int m_nModelDataSize;
        unsigned int m_nVertexDataSize;
        unsigned int m_nPushBufferDataSize;
        unsigned int m_nExtraDataSize;
    };

    MaxTree* Read(char* sFileName);
    MaxTree* Read(FILE* pModelFile, FILE* pVertexFile, FILE* pMaterialFile);

    InputBinary m_InputBinary;
    int m_nReserved10;
    void* m_pResource;
};

// PC 0x00627860
void Input::InputBinary::ResetDanglyBone(MdlNodeDanglyBone* pNode,
                                         unsigned char* pModelData,
                                         unsigned char* pVertexData)
{
    ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_lCollisionVolumes.m_nCount != 0)
    {
        pNode->m_lCollisionVolumes.m_pList =
            (tmpCollider*)(pModelData + (unsigned int)pNode->m_lCollisionVolumes.m_pList);
    }
    else
    {
        pNode->m_lCollisionVolumes.m_pList = 0;
    }
}
// PC 0x00627890
void Input::InputBinary::ResetEmitter(MdlNodeEmitter* pNode,
                                      unsigned char* pModelData,
                                      unsigned char* pVertexData)
{
    ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_lstBatchPositions.m_nCount != 0)
    {
        pNode->m_lstBatchPositions.m_pList =
            (Vector*)(pModelData + (unsigned int)pNode->m_lstBatchPositions.m_pList);
    }
    else
    {
        pNode->m_lstBatchPositions.m_pList = 0;
    }
}
// PC 0x006278D0
void Input::InputBinary::ResetAnim(MdlNodeAnim* pNode,
                                   unsigned char* pModelData,
                                   unsigned char* pVertexData)
{
    if (pNode->m_lControllers.m_nCount != 0)
    {
        pNode->m_lControllers.m_pList =
            (GenericController*)(pModelData + (unsigned int)pNode->m_lControllers.m_pList);
    }
    else
    {
        pNode->m_lControllers.m_pList = 0;
    }
    if (pNode->m_lControllerKeys.m_nCount != 0)
    {
        pNode->m_lControllerKeys.m_pList =
            (unsigned short*)(pModelData + (unsigned int)pNode->m_lControllerKeys.m_pList);
    }
    else
    {
        pNode->m_lControllerKeys.m_pList = 0;
    }
    if (pNode->m_lControllerData.m_nCount != 0)
    {
        pNode->m_lControllerData.m_pList =
            (float*)(pModelData + (unsigned int)pNode->m_lControllerData.m_pList);
    }
    else
    {
        pNode->m_lControllerData.m_pList = 0;
    }
    ResetMdlNodeParts(pNode, pModelData, pVertexData);
}
// PC 0x00627920
void Input::InputBinary::ResetMdlNodePartsLite(MdlNode* pNode,
                                               unsigned char* pModelData,
                                               unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}
// PC 0x00627970
void Input::InputBinary::ResetWeaponTrail(MdlNodeWeaponTrail* pNode,
                                          unsigned char* pModelData,
                                          unsigned char* pVertexData)
{
    ResetTriMeshParts(pNode, pModelData, pVertexData);
    pNode->m_pVertexPositions =
        (Vector*)(pModelData + (unsigned int)pNode->m_pVertexPositions);
    pNode->m_pTextureCoordinates =
        (float*)(pModelData + (unsigned int)pNode->m_pTextureCoordinates);
    pNode->m_pVertexNormals =
        (Vector*)(pModelData + (unsigned int)pNode->m_pVertexNormals);
}
// PC 0x006279A0
void Input::InputBinary::ResetSkin(MdlNodeSkin* pNode,
                                   unsigned char* pModelData,
                                   unsigned char* pVertexData)
{
    ResetTriMeshParts(pNode, pModelData, pVertexData);
    if (pNode->m_nBoneMap != 0)
    {
        pNode->m_pnBoneMap = (short*)(pModelData + (unsigned int)pNode->m_pnBoneMap);
    }
    else
    {
        pNode->m_pnBoneMap = 0;
    }
    if (pNode->m_lstQBoneRefInv.m_nCount != 0)
    {
        pNode->m_lstQBoneRefInv.m_pList =
            (Quaternion*)(pModelData + (unsigned int)pNode->m_lstQBoneRefInv.m_pList);
    }
    else
    {
        pNode->m_lstQBoneRefInv.m_pList = 0;
    }
    if (pNode->m_lstTBoneRefInv.m_nCount != 0)
    {
        pNode->m_lstTBoneRefInv.m_pList =
            (Vector*)(pModelData + (unsigned int)pNode->m_lstTBoneRefInv.m_pList);
    }
    else
    {
        pNode->m_lstTBoneRefInv.m_pList = 0;
    }
    if (pNode->m_lstBoneConstantIndices.m_nCount != 0)
    {
        pNode->m_lstBoneConstantIndices.m_pList =
            (int*)(pModelData + (unsigned int)pNode->m_lstBoneConstantIndices.m_pList);
    }
    else
    {
        pNode->m_lstBoneConstantIndices.m_pList = 0;
    }
}

// PC 0x00627A20
void extractIndicesFromPushBuffer(unsigned char* pIndices, const unsigned int* pPushBuffer, int nMaxIndices)
{
    unsigned int nEnd = *pPushBuffer;
    pPushBuffer += 2;
    unsigned int nCommand = *pPushBuffer;
    pPushBuffer++;
    int nIndices = 0;
    while (nCommand != nEnd)
    {
        unsigned int nDwords = (nCommand >> 16) & 0x1FFF;
        int nCount = nDwords >> 1;
        if ((int)(nCount + nIndices) > nMaxIndices)
        {
            nCount = nMaxIndices - nIndices;
        }
        if (nCount > 0)
        {
            memcpy(pIndices, pPushBuffer, nCount * sizeof(unsigned short));
            nIndices += nCount;
            pIndices += nCount * sizeof(unsigned short);
        }
        pPushBuffer += nDwords >> 2;
        nCommand = *pPushBuffer;
        pPushBuffer++;
    }
}
// PC 0x00627AC0
void Input::InputBinary::ResetAABBTree(AABB* pNode, unsigned char* pModelData,
                                       unsigned char* pVertexData)
{
    if (pNode->m_pLeftChild)
    {
        AABB* pLeft = (AABB*)(pModelData + (unsigned int)pNode->m_pLeftChild);
        pNode->m_pLeftChild = pLeft;
        if (pLeft->m_pLeftChild)
        {
            AABB* pLeftLeft =
                (AABB*)(pModelData + (unsigned int)pLeft->m_pLeftChild);
            pLeft->m_pLeftChild = pLeftLeft;
            if (pLeftLeft->m_pLeftChild)
            {
                AABB* pBranch =
                    (AABB*)(pModelData + (unsigned int)pLeftLeft->m_pLeftChild);
                pLeftLeft->m_pLeftChild = pBranch;
                if (pBranch->m_pLeftChild)
                {
                    pBranch->m_pLeftChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pLeftChild);
                    ResetAABBTree(pBranch->m_pLeftChild, pModelData,
                                  pVertexData);
                }
                if (pBranch->m_pRightChild)
                {
                    pBranch->m_pRightChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pRightChild);
                    ResetAABBTree(pBranch->m_pRightChild, pModelData,
                                  pVertexData);
                }
            }
            if (pLeftLeft->m_pRightChild)
            {
                AABB* pBranch = (AABB*)(pModelData +
                                        (unsigned int)pLeftLeft->m_pRightChild);
                pLeftLeft->m_pRightChild = pBranch;
                if (pBranch->m_pLeftChild)
                {
                    pBranch->m_pLeftChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pLeftChild);
                    ResetAABBTree(pBranch->m_pLeftChild, pModelData,
                                  pVertexData);
                }
                if (pBranch->m_pRightChild)
                {
                    pBranch->m_pRightChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pRightChild);
                    ResetAABBTree(pBranch->m_pRightChild, pModelData,
                                  pVertexData);
                }
            }
        }
        if (pLeft->m_pRightChild)
        {
            AABB* pBranch =
                (AABB*)(pModelData + (unsigned int)pLeft->m_pRightChild);
            pLeft->m_pRightChild = pBranch;
            if (pBranch->m_pLeftChild)
            {
                pBranch->m_pLeftChild =
                    (AABB*)(pModelData + (unsigned int)pBranch->m_pLeftChild);
                ResetAABBTree(pBranch->m_pLeftChild, pModelData, pVertexData);
            }
            if (pBranch->m_pRightChild)
            {
                pBranch->m_pRightChild =
                    (AABB*)(pModelData + (unsigned int)pBranch->m_pRightChild);
                ResetAABBTree(pBranch->m_pRightChild, pModelData, pVertexData);
            }
        }
    }
    if (pNode->m_pRightChild)
    {
        AABB* pRight = (AABB*)(pModelData + (unsigned int)pNode->m_pRightChild);
        pNode->m_pRightChild = pRight;
        if (pRight->m_pLeftChild)
        {
            AABB* pRightLeft =
                (AABB*)(pModelData + (unsigned int)pRight->m_pLeftChild);
            pRight->m_pLeftChild = pRightLeft;
            if (pRightLeft->m_pLeftChild)
            {
                AABB* pBranch = (AABB*)(pModelData +
                                        (unsigned int)pRightLeft->m_pLeftChild);
                pRightLeft->m_pLeftChild = pBranch;
                if (pBranch->m_pLeftChild)
                {
                    pBranch->m_pLeftChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pLeftChild);
                    ResetAABBTree(pBranch->m_pLeftChild, pModelData,
                                  pVertexData);
                }
                if (pBranch->m_pRightChild)
                {
                    pBranch->m_pRightChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pRightChild);
                    ResetAABBTree(pBranch->m_pRightChild, pModelData,
                                  pVertexData);
                }
            }
            if (pRightLeft->m_pRightChild)
            {
                AABB* pBranch =
                    (AABB*)(pModelData +
                            (unsigned int)pRightLeft->m_pRightChild);
                pRightLeft->m_pRightChild = pBranch;
                if (pBranch->m_pLeftChild)
                {
                    pBranch->m_pLeftChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pLeftChild);
                    ResetAABBTree(pBranch->m_pLeftChild, pModelData,
                                  pVertexData);
                }
                if (pBranch->m_pRightChild)
                {
                    pBranch->m_pRightChild =
                        (AABB*)(pModelData +
                                (unsigned int)pBranch->m_pRightChild);
                    ResetAABBTree(pBranch->m_pRightChild, pModelData,
                                  pVertexData);
                }
            }
        }
        if (pRight->m_pRightChild)
        {
            AABB* pBranch =
                (AABB*)(pModelData + (unsigned int)pRight->m_pRightChild);
            pRight->m_pRightChild = pBranch;
            if (pBranch->m_pLeftChild)
            {
                pBranch->m_pLeftChild =
                    (AABB*)(pModelData + (unsigned int)pBranch->m_pLeftChild);
                ResetAABBTree(pBranch->m_pLeftChild, pModelData, pVertexData);
            }
            if (pBranch->m_pRightChild)
            {
                pBranch->m_pRightChild =
                    (AABB*)(pModelData + (unsigned int)pBranch->m_pRightChild);
                ResetAABBTree(pBranch->m_pRightChild, pModelData, pVertexData);
            }
        }
    }
}

// PC 0x00627CC0
static void writePcModelVertexData(MdlNode* pNode, const unsigned char* pVertexData)
{
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        writePcModelVertexData(pNode->m_lChildren.m_pList[i], pVertexData);
    }
    MdlNodeTriMesh* pTriMesh = pNode->AsMdlNodeTriMesh();
    if (pTriMesh != 0 && pTriMesh->m_nVertexCount > 0 && pTriMesh->m_nVertexStride > 0)
    {
        GenericVertexConv(pVertexData + pTriMesh->m_nVertexOffset, pTriMesh);
    }
}
// PC 0x00627E50
void Input::InputBinary::ResetAABB(MdlNodeAABB* pNode,
                                   unsigned char* pModelData,
                                   unsigned char* pVertexData)
{
    if (pNode->m_lVertices.m_nCount != 0)
    {
        pNode->m_lVertices.m_pList = (Vector*)(pModelData + (unsigned int)pNode->m_lVertices.m_pList);
    }
    else
    {
        pNode->m_lVertices.m_pList = 0;
    }
    if (pNode->m_lTextureCoordinates.m_nCount != 0)
    {
        pNode->m_lTextureCoordinates.m_pList =
            (RenderVertexT*)(pModelData + (unsigned int)pNode->m_lTextureCoordinates.m_pList);
    }
    else
    {
        pNode->m_lTextureCoordinates.m_pList = 0;
    }
    if (pNode->m_lPuddleFaces.m_nCount != 0)
    {
        pNode->m_lPuddleFaces.m_pList =
            (float*)(pModelData + (unsigned int)pNode->m_lPuddleFaces.m_pList);
    }
    else
    {
        pNode->m_lPuddleFaces.m_pList = 0;
    }
    pNode->m_pAABBTree = (AABB*)(pModelData + (unsigned int)pNode->m_pAABBTree);
    ResetAABBTree(pNode->m_pAABBTree, pModelData, pVertexData);
    ResetTriMeshParts(pNode, pModelData, pVertexData);
}
// PC 0x00627ED0
void Input::InputBinary::ResetLight(MdlNodeLight* pNode,
                                    unsigned char* pModelData,
                                    unsigned char* pVertexData)
{
    ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_lstTextureNames.m_nCount != 0)
    {
        pNode->m_lstTextureNames.m_pList =
            (char**)(pModelData + (unsigned int)pNode->m_lstTextureNames.m_pList);
        for (int i = 0; i < pNode->m_lstTextureNames.m_nCount; ++i)
        {
            pNode->m_lstTextureNames.m_pList[i] =
                (char*)(pModelData + (unsigned int)pNode->m_lstTextureNames.m_pList[i]);
        }
    }
    else
    {
        pNode->m_lstTextureNames.m_pList = 0;
    }
    if (pNode->m_lstFlareSizes.m_nCount != 0)
    {
        pNode->m_lstFlareSizes.m_pList =
            (float*)(pModelData + (unsigned int)pNode->m_lstFlareSizes.m_pList);
    }
    else
    {
        pNode->m_lstFlareSizes.m_pList = 0;
    }
    if (pNode->m_lstFlarePositions.m_nCount != 0)
    {
        pNode->m_lstFlarePositions.m_pList =
            (float*)(pModelData + (unsigned int)pNode->m_lstFlarePositions.m_pList);
    }
    else
    {
        pNode->m_lstFlarePositions.m_pList = 0;
    }
    if (pNode->m_lstFlareColorShifts.m_nCount != 0)
    {
        pNode->m_lstFlareColorShifts.m_pList =
            (Vector*)(pModelData + (unsigned int)pNode->m_lstFlareColorShifts.m_pList);
    }
    else
    {
        pNode->m_lstFlareColorShifts.m_pList = 0;
    }
    if (pNode->m_lstTextures.m_nCount != 0)
    {
        pNode->m_lstTextures.m_pList =
            (CAurTexture**)(pModelData + (unsigned int)pNode->m_lstTextures.m_pList);
    }
    else
    {
        pNode->m_lstTextures.m_pList = 0;
    }
    int nTextures = pNode->m_lstTextureNames.m_nCount;
    while (nTextures != 0)
    {
        --nTextures;
        pNode->m_lstTextures[nTextures] = AurTextureGet(pNode->m_lstTextureNames.m_pList[nTextures]);
    }
    pNode->AddToFreeList(pNode);
}
// PC 0x00627F90
void Input::InputBinary::ResetLightLite(MdlNodeLight* pNode,
                                        unsigned char* pModelData,
                                        unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
    int nTextures = pNode->m_lstTextureNames.m_nCount;
    while (nTextures != 0)
    {
        --nTextures;
        pNode->m_lstTextures[nTextures] = AurTextureGet(pNode->m_lstTextureNames.m_pList[nTextures]);
    }
    pNode->AddToFreeList(pNode);
}
// PC 0x00628010
void Input::InputBinary::ResetCloth(MdlNodeCloth* pNode,
                                    unsigned char* pModelData,
                                    unsigned char* pVertexData)
{
    ResetTriMeshParts(pNode, pModelData, pVertexData);
    if (pNode->m_lMovableConstraints.m_nCount != 0)
    {
        pNode->m_lMovableConstraints.m_pList = (MdlNodeCloth::ClothConstraint*)(pModelData +
            (unsigned int)pNode->m_lMovableConstraints.m_pList);
    }
    else
    {
        pNode->m_lMovableConstraints.m_pList = 0;
    }
    if (pNode->m_lAttachments.m_nCount != 0)
    {
        pNode->m_lAttachments.m_pList = (MdlNodeCloth::tmpHardConstraint*)(pModelData +
            (unsigned int)pNode->m_lAttachments.m_pList);
    }
    else
    {
        pNode->m_lAttachments.m_pList = 0;
    }
    if (pNode->m_lFixedConstraints.m_nCount != 0)
    {
        pNode->m_lFixedConstraints.m_pList = (MdlNodeCloth::ClothConstraint*)(pModelData +
            (unsigned int)pNode->m_lFixedConstraints.m_pList);
    }
    else
    {
        pNode->m_lFixedConstraints.m_pList = 0;
    }
    if (pNode->m_lCollisionVolumes.m_nCount != 0)
    {
        pNode->m_lCollisionVolumes.m_pList =
            (tmpCollider*)(pModelData + (unsigned int)pNode->m_lCollisionVolumes.m_pList);
    }
    else
    {
        pNode->m_lCollisionVolumes.m_pList = 0;
    }
    if (pNode->m_lNormalCalcs.m_nCount != 0)
    {
        pNode->m_lNormalCalcs.m_pList =
            (MdlNodeCloth::NormalCalc*)(pModelData + (unsigned int)pNode->m_lNormalCalcs.m_pList);
    }
    else
    {
        pNode->m_lNormalCalcs.m_pList = 0;
    }
    if (pNode->m_lPreviousPositions.m_nCount != 0)
    {
        pNode->m_lPreviousPositions.m_pList = (Vector*)(pModelData + (unsigned int)pNode->m_lPreviousPositions.m_pList);
    }
    else
    {
        pNode->m_lPreviousPositions.m_pList = 0;
    }
    if (pNode->m_nVertexCount > 0)
    {
        pNode->m_pVertexPositions =
            (Vector*)(pModelData + (unsigned int)pNode->m_pVertexPositions);
    }
    if (pNode->m_lBoundsVertices.m_nCount != 0)
    {
        pNode->m_lBoundsVertices.m_pList =
            (int*)(pModelData + (unsigned int)pNode->m_lBoundsVertices.m_pList);
    }
    else
    {
        pNode->m_lBoundsVertices.m_pList = 0;
    }
    if (pNode->m_lVertexFaces.m_nCount != 0)
    {
        pNode->m_lVertexFaces.m_pList =
            (List<int>*)(pModelData + (unsigned int)pNode->m_lVertexFaces.m_pList);
    }
    else
    {
        pNode->m_lVertexFaces.m_pList = 0;
    }
    for (int i = 0; i < pNode->m_lVertexFaces.m_nCount; i++)
    {
        List<int>& lFaces = pNode->m_lVertexFaces.m_pList[i];
        if (lFaces.m_nCount != 0)
        {
            lFaces.m_pList = (int*)(pModelData + (unsigned int)lFaces.m_pList);
        }
        else
        {
            lFaces.m_pList = 0;
        }
    }
    pNode->m_bReserved1A0 = 0;
}

}

// PC 0x00628120
IODispatcher::~IODispatcher()
{
    for (int i = 0; i < m_lDispatchEntries.m_nCount; i++)
    {
        if (m_lDispatchEntries[i] != 0)
        {
            delete (Input*)m_lDispatchEntries[i];
            m_lDispatchEntries[i] = 0;
        }
    }
    m_lDispatchEntries.SetSize(0);
}

static IODispatcher* g_pIODispatcher = 0;

// PC 0x006281F0
IODispatcher* IODispatcher::GetRef()
{
    if (g_pIODispatcher == 0)
    {
        g_pIODispatcher = new IODispatcher;
    }
    return g_pIODispatcher;
}

namespace
{

// PC 0x00628260
void Input::InputBinary::ResetMdlNode(MdlNode* pNode,
                                      unsigned char* pModelData,
                                      unsigned char* pVertexData)
{
    if (pNode->m_nNodeType == MdlNode::MDLNODE_AABB_ID)
        return ResetAABB((MdlNodeAABB*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_BASE_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_CAMERA_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_EMITTER_ID)
        return ResetEmitter((MdlNodeEmitter*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_LIGHT_ID)
        return ResetLight((MdlNodeLight*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_REFERENCE_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_SKIN_ID)
        return ResetSkin((MdlNodeSkin*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_TRIGGER_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_WEAPONTRAIL_ID)
        return ResetWeaponTrail((MdlNodeWeaponTrail*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_TRIMESH_ID)
        return ResetTriMeshParts((MdlNodeTriMesh*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_GOB_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISION_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISIONLOZENGE_ID)
        return ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_DANGLYBONE_ID)
        return ResetDanglyBone((MdlNodeDanglyBone*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_CLOTH_ID)
        return ResetCloth((MdlNodeCloth*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_ANIM_ID)
        return ResetAnim((MdlNodeAnim*)pNode, pModelData, pVertexData);
}
// PC 0x00628370
void Input::InputBinary::ResetMdlNodeLite(MdlNode* pNode,
                                          unsigned char* pModelData,
                                          unsigned char* pVertexData)
{
    if (pNode->m_nNodeType == MdlNode::MDLNODE_AABB_ID)
        return ResetTriMeshPartsLite((MdlNodeTriMesh*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_BASE_ID)
        return ResetBaseLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_CAMERA_ID)
        return ResetCameraLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_EMITTER_ID)
        return ResetEmitterLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_LIGHT_ID)
        return ResetLightLite((MdlNodeLight*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_REFERENCE_ID)
        return ResetReferenceLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_SKIN_ID)
        return ResetTriMeshPartsLite((MdlNodeTriMesh*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_TRIGGER_ID)
        return ResetTriggerLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_WEAPONTRAIL_ID)
        return ResetTriMeshPartsLite((MdlNodeTriMesh*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_TRIMESH_ID)
        return ResetTriMeshPartsLite((MdlNodeTriMesh*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_GOB_ID)
        return ResetGobLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISION_ID)
        return ResetCollisionLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISIONSPHERE_ID)
        return ResetCollisionSphereLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISIONCAPSULE_ID)
        return ResetCollisionCapsuleLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_COLLISIONLOZENGE_ID)
        return ResetCollisionLozengeLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_DANGLYBONE_ID)
        return ResetDanglyBoneLite(pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_CLOTH_ID)
        return ResetTriMeshPartsLite((MdlNodeTriMesh*)pNode, pModelData, pVertexData);
    if (pNode->m_nNodeType == MdlNode::MDLNODE_ANIM_ID)
        return ResetAnimLite(pNode, pModelData, pVertexData);
}
void Input::InputBinary::ResetBaseLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetCameraLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetEmitterLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetReferenceLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetTriggerLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetGobLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetCollisionLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetCollisionSphereLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetCollisionCapsuleLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetCollisionLozengeLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetDanglyBoneLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

void Input::InputBinary::ResetAnimLite(MdlNode* pNode, unsigned char* pModelData, unsigned char* pVertexData)
{
    if (pNode->m_lChildren.m_nCount != 0)
    {
        for (int i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            ResetMdlNodeLite(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
}

// PC 0x00628490
void Input::InputBinary::ResetMdlNodeParts(MdlNode* pNode,
                                           unsigned char* pModelData,
                                           unsigned char* pVertexData)
{
    MdlNode* pParentNode = pNode->m_pParentNode;
    int i = 0;
    pNode->m_pModel = (MaxTree*)(pModelData + (unsigned int)pNode->m_pModel);
    if (pParentNode != 0)
    {
        pNode->m_pParentNode =
            (MdlNode*)((unsigned char*)pParentNode + (unsigned int)pModelData);
    }
    else
    {
        pNode->m_pParentNode = 0;
    }

    if (pNode->m_lChildren.m_nCount != 0)
    {
        pNode->m_lChildren.m_pList =
            (MdlNode**)(pModelData + (unsigned int)pNode->m_lChildren.m_pList);
        for (i = 0; i < pNode->m_lChildren.m_nCount; ++i)
        {
            pNode->m_lChildren.m_pList[i] =
                (MdlNode*)(pModelData + (unsigned int)pNode->m_lChildren.m_pList[i]);
            ResetMdlNode(pNode->m_lChildren.m_pList[i], pModelData, pVertexData);
        }
    }
    else
    {
        pNode->m_lChildren.m_pList = 0;
    }
}
// PC 0x00628510
void Input::InputBinary::ResetTriMeshParts(MdlNodeTriMesh* pNode,
                                           unsigned char* pModelData,
                                           unsigned char* pVertexData)
{
    ResetMdlNodeParts(pNode, pModelData, pVertexData);
    if (pNode->m_lFaces.m_nCount != 0)
    {
        pNode->m_lFaces.m_pList =
            (MaxFace*)(pModelData + (unsigned int)pNode->m_lFaces.m_pList);
    }
    else
    {
        pNode->m_lFaces.m_pList = 0;
    }
    if (pNode->m_nIndexCount > 0 && pNode->m_nIndexPool == D3DRender::INVALID_POOL)
    {
        if (pNode->m_nPushBufferSize > 0)
        {
            D3DRender::RequestPool(1, pNode->m_nIndexCount * sizeof(unsigned short), 64, 0,
                                   &pNode->m_nIndexPool);
            void* pIndices = D3DRender::LockPool(pNode->m_nIndexPool, 0, 0, 0);
            extractIndicesFromPushBuffer((unsigned char*)pIndices,
                                         (const unsigned int*)(pVertexData + pNode->m_nPushBufferOffset),
                                         pNode->m_nIndexCount);
            D3DRender::UnlockPool(pNode->m_nIndexPool);
            pNode->AddToFreeTokenList(pNode->m_nIndexPool);
        }
        else
        {
            OutputDebugString("!!!!! Invalid index token and NO push buffer either !!!!!\n");
        }
    }
    else if (pNode->m_nIndexPool != D3DRender::INVALID_POOL)
    {
        int nOffset = pNode->m_nIndexOffset;
        D3DRender::RequestPool(1, pNode->m_nIndexCount * sizeof(unsigned short), 64, 0,
                               &pNode->m_nIndexPool);
        void* pIndices = D3DRender::LockPool(pNode->m_nIndexPool, 0, 0, 0);
        memcpy(pIndices, pModelData + nOffset, pNode->m_nIndexCount * sizeof(unsigned short));
        D3DRender::UnlockPool(pNode->m_nIndexPool);
        pNode->AddToFreeTokenList(pNode->m_nIndexPool);
    }
    if (pNode->m_nMaterialID != 0xFFFFFFFF)
    {
        pNode->m_pNodeMaterial = g_pMaterialLibrary->AddByID(0, pNode->m_nMaterialID);
    }
    else
    {
        pNode->m_pNodeMaterial = 0;
    }
    pNode->m_pVertexData = 0;
    if (pNode->m_nVertexCount > 0 && pNode->m_nVertexStride > 0)
    {
        pNode->m_pVertexData = new VertexStreams;
        memset(pNode->m_pVertexData, 0, sizeof(VertexStreams));
        for (int i = 0; i < MODEL_STREAM_COUNT; i++)
        {
            int nUsage = GetStreamUsage(pNode, (eModelStream)i);
            unsigned int nSize = GetPcSize(pNode, (eModelStream)i);
            if (nSize != 0)
            {
                unsigned int& nStreamSize = g_modelVertexDataSize[i][nUsage];
                if (nStreamSize % nSize != 0)
                {
                    nStreamSize = nStreamSize + nSize - nStreamSize % nSize;
                }
                pNode->m_pVertexData->m_anStride[i] = nSize;
                pNode->m_pVertexData->m_anOffset[i] = nStreamSize;
                pNode->m_pVertexData->m_anSize[i] = nSize * pNode->m_nVertexCount;
                pNode->m_pVertexData->m_anPoolIndex[i] = nUsage;
                nStreamSize += nSize * pNode->m_nVertexCount;
                if (i == MODEL_STREAM_2 && nUsage == 1 && (pNode->m_nVertexCount & 1) != 0)
                {
                    g_modelVertexDataSize[MODEL_STREAM_2][1] = nStreamSize + nSize;
                }
            }
            else
            {
                pNode->m_pVertexData->m_anPoolIndex[i] = -1;
            }
        }
    }
}
// PC 0x00628750
void Input::InputBinary::ResetTriMeshPartsLite(MdlNodeTriMesh* pNode,
                                               unsigned char* pModelData,
                                               unsigned char* pVertexData)
{
    ResetMdlNodePartsLite(pNode, pModelData, pVertexData);
    if (pNode->m_nIndexCount > 0 && pNode->m_nIndexPool == D3DRender::INVALID_POOL)
    {
        if (pNode->m_nPushBufferSize > 0)
        {
            D3DRender::RequestPool(1, pNode->m_nIndexCount * sizeof(unsigned short), 64, 0,
                                   &pNode->m_nIndexPool);
            void* pIndices = D3DRender::LockPool(pNode->m_nIndexPool, 0, 0, 0x2000);
            extractIndicesFromPushBuffer((unsigned char*)pIndices,
                                         (const unsigned int*)(pVertexData + pNode->m_nPushBufferOffset),
                                         pNode->m_nIndexCount);
            pNode->AddToFreeTokenList(pNode->m_nIndexPool);
        }
        else
        {
            OutputDebugString("!!!!! Invalid index token and NO push buffer either !!!!!\n");
        }
    }
    else if (pNode->m_nIndexPool != D3DRender::INVALID_POOL)
    {
        int nOffset = pNode->m_nIndexOffset;
        D3DRender::RequestPool(1, pNode->m_nIndexCount * sizeof(unsigned short), 64, 0,
                               &pNode->m_nIndexPool);
        void* pIndices = D3DRender::LockPool(pNode->m_nIndexPool, 0, 0, 0);
        memcpy(pIndices, pModelData + nOffset, pNode->m_nIndexCount * sizeof(unsigned short));
        D3DRender::UnlockPool(pNode->m_nIndexPool);
        pNode->AddToFreeTokenList(pNode->m_nIndexPool);
    }
    if (pNode->m_nMaterialID != 0xFFFFFFFF)
    {
        pNode->m_pNodeMaterial = g_pMaterialLibrary->AddByID(0, pNode->m_nMaterialID);
    }
}

}

// PC 0x00628860
void IODispatcher::Clean()
{
    if (g_pIODispatcher != 0)
    {
        delete g_pIODispatcher;
        g_pIODispatcher = 0;
    }
}

namespace
{

// PC 0x00628890
void Input::InputBinary::ResetAnimation(Animation* pAnimation,
                                        unsigned char* pModelData,
                                        unsigned char* pVertexData)
{
    pAnimation->m_pBinaryData = pModelData;
    if (pAnimation->m_lEvents.m_nCount != 0)
    {
        pAnimation->m_lEvents.m_pList =
            (EventKey*)(pModelData + (unsigned int)pAnimation->m_lEvents.m_pList);
    }
    else
    {
        pAnimation->m_lEvents.m_pList = 0;
    }

    pAnimation->m_pRootNode =
        (MdlNode*)(pModelData + (unsigned int)pAnimation->m_pRootNode);
    ResetMdlNode(pAnimation->m_pRootNode, pModelData, pVertexData);
    UpdateAnimFootprint(pAnimation->m_pRootNode->AsMdlNodeAnim(), 1);
    animationfootprint += 144;
    animationfootprint += pAnimation->m_lEvents.m_nCount * sizeof(EventKey);
    pAnimation->m_pfnDestructor = MaxTreeDestructor;
    pAnimation->m_pfnParseField = MaxTreeParseField;
}
// PC 0x00628910
MaxTree* Input::InputBinary::Reset(unsigned char* pModelData,
                                   unsigned char* pVertexData, void* pResource)
{
    static const int anPoolUsage[MODEL_STREAM_USAGES] = { 64, 66, 128 };

    Model* pModel = (Model*)pModelData;
    pModel->m_pModelResource = pResource;
    pModel->m_nType = pModel->GetType() | MaxTree::BINARY_TYPE_FLAG;
    if (usesupermodels)
    {
        pModel->m_pSupermodel = FindModel(pModel->m_sSuperModel);
        if (pModel->m_pSupermodel)
        {
            pModel->m_pSupermodel->AddRef((Gob*)pModel);
        }
    }
    else
    {
        pModel->m_pSupermodel = 0;
    }
    pModel->ResetFreeLists();

    int i;
    int j;
    for (i = 0; i < MODEL_STREAM_COUNT; i++)
    {
        for (j = 0; j < MODEL_STREAM_USAGES; j++)
        {
            g_modelVertexDataSize[i][j] = 0;
            g_modelVertexDataCopied[i][j] = 0;
            g_modelVertexDataPtr[i][j] = 0;
        }
    }

    if (pModel->m_lNames.m_nCount != 0)
    {
        pModel->m_lNames.m_pList =
            (char**)(pModelData + (unsigned int)pModel->m_lNames.m_pList);
    }
    else
    {
        pModel->m_lNames.m_pList = 0;
    }
    for (i = 0; i < pModel->m_lNames.m_nCount; ++i)
    {
        pModel->m_lNames.m_pList[i] =
            (char*)(pModelData + (unsigned int)pModel->m_lNames.m_pList[i]);
    }

    if (pModel->m_lAnimations.m_nCount != 0)
    {
        pModel->m_lAnimations.m_pList =
            (Animation**)(pModelData + (unsigned int)pModel->m_lAnimations.m_pList);
    }
    else
    {
        pModel->m_lAnimations.m_pList = 0;
    }
    for (i = 0; i < pModel->m_lAnimations.m_nCount; ++i)
    {
        pModel->m_lAnimations.m_pList[i] =
            (Animation*)(pModelData + (unsigned int)pModel->m_lAnimations.m_pList[i]);
        ResetAnimation(pModel->m_lAnimations.m_pList[i], pModelData, pVertexData);
    }

    if (pModel->m_lTransitionSnaps.m_nCount != 0)
    {
        pModel->m_lTransitionSnaps.m_pList =
            (TransitionSnap*)(pModelData + (unsigned int)pModel->m_lTransitionSnaps.m_pList);
    }
    else
    {
        pModel->m_lTransitionSnaps.m_pList = 0;
    }
    for (i = 0; i < pModel->m_lTransitionSnaps.m_nCount; ++i)
    {
        pModel->m_lTransitionSnaps.m_pList[i].m_pFirstNode =
            (MdlNode*)((int)pModel->m_lTransitionSnaps.m_pList[i].m_pFirstNode + (int)pModelData);
        pModel->m_lTransitionSnaps.m_pList[i].m_pSecondNode =
            (MdlNode*)((int)pModel->m_lTransitionSnaps.m_pList[i].m_pSecondNode + (int)pModelData);
    }

    if (pModel->m_pBinaryData != 0)
    {
        pModel->m_pBinaryData = pModelData + (unsigned int)pModel->m_pBinaryData;
    }
    pModel->m_pRootNode =
        (MdlNode*)(pModelData + (unsigned int)pModel->m_pRootNode);
    ResetMdlNode(pModel->m_pRootNode, pModelData, pVertexData);
    pModel->m_pfnDestructor = ModelDestructor;
    pModel->m_pfnParseField = ModelParseField;

    pModel->m_pnVertexPools = new unsigned long[MODEL_STREAM_COUNT * MODEL_STREAM_USAGES];
    int nMeshUsage = 0;
    for (i = 0; i < MODEL_STREAM_COUNT; i++)
    {
        for (j = 0; j < MODEL_STREAM_USAGES; j++)
        {
            if (g_modelVertexDataSize[i][j] > 0)
            {
                if (i == MODEL_STREAM_MESH)
                {
                    nMeshUsage = j;
                }
                D3DRender::RequestPool(0, g_modelVertexDataSize[i][j], anPoolUsage[j], 0,
                                       &pModel->m_pnVertexPools[i * MODEL_STREAM_USAGES + j]);
                g_modelVertexDataPtr[i][j] = (unsigned char*)D3DRender::LockPool(
                    pModel->m_pnVertexPools[i * MODEL_STREAM_USAGES + j], 0, 0, 0);
            }
            else
            {
                pModel->m_pnVertexPools[i * MODEL_STREAM_USAGES + j] = D3DRender::INVALID_POOL;
                g_modelVertexDataPtr[i][j] = 0;
            }
        }
    }
    unsigned char* pVertices = pVertexData + pModel->m_nVertexPool;
    pModel->m_nVertexPool = pModel->m_pnVertexPools[nMeshUsage];
    writePcModelVertexData(pModel->m_pRootNode, pVertices);
    for (i = 0; i < MODEL_STREAM_COUNT; i++)
    {
        for (j = 0; j < MODEL_STREAM_USAGES; j++)
        {
            if (g_modelVertexDataSize[i][j] > 0)
            {
                D3DRender::UnlockPool(pModel->m_pnVertexPools[i * MODEL_STREAM_USAGES + j]);
                pModel->AddToFreeTokenList(pModel->m_pnVertexPools[i * MODEL_STREAM_USAGES + j]);
            }
        }
    }
    InsertModel(pModel);
    return pModel;
}
// PC 0x00628C60
MaxTree* Input::InputBinary::ResetLite(unsigned char* pModelData,
                                       unsigned char* pVertexData, void* pResource)
{
    Model* pModel = (Model*)pModelData;
    if (usesupermodels)
    {
        pModel->m_pSupermodel = FindModel(pModel->m_sSuperModel);
        if (pModel->m_pSupermodel)
        {
            pModel->m_pSupermodel->AddRef((Gob*)pModel);
        }
    }
    else
    {
        pModel->m_pSupermodel = 0;
    }
    pModel->ResetFreeLists();
    for (int i = 0; i < pModel->m_lAnimations.m_nCount; ++i)
    {
        Animation* pAnimation = pModel->m_lAnimations.m_pList[i];
        ResetMdlNodeLite(pAnimation->m_pRootNode, pModelData, pVertexData);
        UpdateAnimFootprint(pAnimation->m_pRootNode->AsMdlNodeAnim(), 1);
        animationfootprint += 144;
        animationfootprint += pAnimation->m_lEvents.m_nCount * sizeof(EventKey);
    }
    ResetMdlNodeLite(pModel->m_pRootNode, pModelData, pVertexData);
    InsertModel(pModel);
    return pModel;
}
// PC 0x00628D30
MaxTree* Input::InputBinary::Read(void* pModelResource, void* pVertexResource,
                                  bool bLite, const char* sName)
{
    unsigned char* pData = AurResGetDataBytes(sizeof(unsigned int), pModelResource);
    if (pData == 0)
    {
        return 0;
    }
    m_nModelDataSize = *(unsigned int*)pData;
    AurResFreeDataBytes(pModelResource, pData);
    pData = AurResGetDataBytes(sizeof(unsigned int), pModelResource);
    m_nVertexDataSize = *(unsigned int*)pData;
    AurResFreeDataBytes(pModelResource, pData);
    pData = AurResGetDataBytes(sizeof(unsigned int), pModelResource);
    m_nPushBufferDataSize = *(unsigned int*)pData;
    AurResFreeDataBytes(pModelResource, pData);
    pData = AurResGetDataBytes(sizeof(unsigned int), pModelResource);
    m_nExtraDataSize = *(unsigned int*)pData;
    AurResFreeDataBytes(pModelResource, pData);

    pData = AurResGetDataBytes(m_nModelDataSize, pModelResource);
    unsigned char* pModelData = new unsigned char[m_nModelDataSize];
    memcpy(pModelData, pData, m_nModelDataSize);
    AurResFreeDataBytes(pModelResource, pData);

    unsigned char* pVertexData = 0;
    if (m_nVertexDataSize + m_nPushBufferDataSize > 0 && pVertexResource == 0)
    {
        char sError[512];
        if (sName != 0)
        {
            safesprintf(sError, 512, "Missing resource %s.mdx.  (Note, the .mdl is present; it's the .mdx that's missing.)", sName);
        }
        else
        {
            safesprintf(sError, 512, "Missing a .mdx, but we don't have the filename.  Talk to a graphics programmer.");
        }
        delete[] pModelData;
        return 0;
    }
    if (m_nVertexDataSize + m_nPushBufferDataSize > 0)
    {
        pData = AurResGetDataBytes(m_nVertexDataSize + m_nPushBufferDataSize + m_nExtraDataSize, pVertexResource);
    }
    else
    {
        pData = 0;
    }
    if (m_nVertexDataSize + m_nPushBufferDataSize != 0)
    {
        pVertexData = new unsigned char[m_nVertexDataSize + m_nPushBufferDataSize + m_nExtraDataSize];
        memcpy(pVertexData, pData, m_nVertexDataSize + m_nPushBufferDataSize + m_nExtraDataSize);
    }
    AurResFreeDataBytes(pModelResource, pData);

    MaxTree* pTree;
    if (!bLite)
    {
        pTree = Reset(pModelData, pVertexData, pModelResource);
    }
    else
    {
        pTree = ResetLite(pModelData, pVertexData, pModelResource);
    }
    pTree->AsModel()->m_pVertexResource = pVertexResource;
    pTree->AsModel()->m_pModelResource = pModelResource;
    AurResFree(pModelResource, 0);
    AurResRemove(pVertexResource);
    delete[] pVertexData;
    return pTree;
}

}

// PC 0x00628F60
MaxTree* Input::Read(char* sFileName)
{
    ++g_nModelsRead;
    void* pModelResource = AurResGet(sFileName, ".mdl", 0, true);
    void* pVertexResource = AurResGet(sFileName, ".mdx", 0, true);
    if (pVertexResource == 0)
    {
        AurResGet(sFileName, ".mdx", 0, true);
    }
    if (pModelResource == 0)
    {
        return 0;
    }
    unsigned char* pData = AurResGetDataBytes(sizeof(unsigned int), pModelResource);
    if (pData == 0)
    {
        return 0;
    }
    if (*pData == 0)
    {
        int nVersion = (unsigned char)(pData[2] & 0x7F);
        unsigned char nPlatform = pData[2] >> 7;
        if (nVersion != AURIO_BINARY_VERSION)
        {
            char sError[512];
            safesprintf(sError, 512, "Bad aurora version in binary model.  Engine expects version %s models, but %s.mdl is version %s.",
                        AurGetVersionStringOfAurIOVersion(AURIO_BINARY_VERSION), sFileName,
                        AurGetVersionStringOfAurIOVersion(nVersion));
        }
        if (nPlatform != AURIO_PLATFORM_PC)
        {
            char sError[512];
            safesprintf(sError, 512, "Bad platform version in binary model.  Engine expects %s models, but %s.mdl is for %s.",
                        "xbox", sFileName, nPlatform ? "xbox" : "pc");
        }
        AurResFreeDataBytes(pModelResource, pData);
        MaxTree* pTree = m_InputBinary.Read(pModelResource, pVertexResource, false, sFileName);
        if (pTree == 0)
        {
            return 0;
        }
        Model* pModel = pTree->AsModel();
        char sAnimationModel[32];
        safesprintf(sAnimationModel, 32, "%s-a", sFileName);
        AurResRemove(pVertexResource);
        AurResRemove(pModelResource);
        return pModel;
    }
    if (pVertexResource != 0)
    {
        AurResFree(pVertexResource, 0);
    }
    AurResFreeDataBytes(pModelResource, pData);
    AurResFree(pModelResource, 0);
    g_pMaterialLibrary->AddASCIIList();
    char sPath[128];
    safesprintf(sPath, 128, "%s%s", sFileName, ".mat");
    // dofile(sPath);
    safesprintf(sPath, 128, "%s%s", sFileName, ".mdl");
    // dofile(sPath);
    Model* pModel = currentmodel;
    g_pMaterialLibrary->RemoveASCIIList();
    return pModel;
}
// PC 0x00629160
MaxTree* Input::Read(FILE* pModelFile, FILE* pVertexFile, FILE* pMaterialFile)
{
    void* pModelResource = AurResGet(pModelFile);
    if (pModelResource == 0)
    {
        return 0;
    }
    unsigned char* pData = AurResGetDataBytes(sizeof(unsigned int), pModelResource);
    if (pData == 0)
    {
        return 0;
    }
    if (*pData == 0)
    {
        AurResFreeDataBytes(pModelResource, pData);
        void* pVertexResource = AurResGet(pVertexFile);
        return m_InputBinary.Read(pModelResource, pVertexResource, false, 0);
    }
    g_pMaterialLibrary->AddASCIIList();
    char* pLine;
    if (pMaterialFile != 0)
    {
        void* pMaterialResource = AurResGet(pMaterialFile);
        for (pLine = AurResGetNextLine(); pLine != 0; pLine = AurResGetNextLine())
        {
            while (*pLine == ' ' || *pLine == '\t')
            {
                ++pLine;
            }
            if (*pLine != 0 && *pLine != '#')
            {
                for (char* pEnd = pLine + strlen(pLine) - 1; pEnd >= pLine; *pEnd-- = 0)
                {
                    char ch = *pEnd;
                    if (*pEnd != '\n' && ch != '\r' && ch != '\t' && ch != ' ')
                    {
                        break;
                    }
                }
                // FuncInterp(pLine);
            }
        }
        AurResFree(pMaterialResource, 0);
    }
    AurResFreeDataBytes(pModelResource, pData);
    for (pLine = AurResGetNextLine(); pLine != 0; pLine = AurResGetNextLine())
    {
        while (*pLine == ' ' || *pLine == '\t')
        {
            ++pLine;
        }
        if (*pLine != 0 && *pLine != '#')
        {
            for (char* pEnd = pLine + strlen(pLine) - 1; pEnd >= pLine; *pEnd-- = 0)
            {
                char ch = *pEnd;
                if (*pEnd != '\n' && ch != '\r' && ch != '\t' && ch != ' ')
                {
                    break;
                }
            }
            // FuncInterp(pLine);
        }
    }
    AurResFree(pModelResource, 0);
    g_pMaterialLibrary->RemoveASCIIList();
    return currentmodel;
}
// PC 0x006292F0
MaxTree* IODispatcher::ReadSync(char* sFileName)
{
    Input input;

    input.m_pResource = 0;
    return input.Read(sFileName);
}
// PC 0x00629310
MaxTree* IODispatcher::ReadSync(FILE* pModelFile, FILE* pVertexFile, FILE* pMaterialFile)
{
    Input input;

    input.m_pResource = 0;
    return input.Read(pModelFile, pVertexFile, pMaterialFile);
}
