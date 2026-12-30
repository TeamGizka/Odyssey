#include <string.h>
#include "aurora.h"
#include "aurmodel.h"
#include "Lti/RenderSystem.h"
#include "vertconv.h"

#define VERT_FORMAT_COMPONENT_MASK 0x0FFF
#define VERT_FORMAT_SKIN_WEIGHTS 0x3000
#define VERT_FORMAT_SKIN_DYNAMIC 0x4000
#define VERT_COMPONENT_NORMAL 5
#define VERT_COMPONENT_TANGENT_BASIS 7
#define VERT_COMPONENT_BONE_WEIGHTS 12
#define VERT_COMPONENT_BONE_INDICES 13
#define VERT_COMPONENT_PACKED_BONES 14

// The node's stride field after conversion: the PC streams keep their own strides.
#define VERT_STRIDE_CONVERTED -22222

// Xbox normals pack 11:11:10 signed bits.
#define VERT_NORMAL_XY_SCALE (1.0f / 1023.0f)
#define VERT_NORMAL_Z_SCALE (1.0f / 511.0f)

// Xbox bone indices name vertex shader registers; a negative index wraps past the second block.
#define VERT_BONE_INDEX_WRAP 190
#define VERT_BONE_INDEX_DYNAMIC_OFFSET 45
#define VERT_BONE_INDEX_DYNAMIC_BASE 18

extern bool g_bUseVertexOpts;

// The Xbox vertex layout and the PC streams: component i of a vertex is xbVertComponentSize[i] bytes in the
// Xbox data, pcVertComponentSize[i] bytes in the PC stream vertModelStream[i].
static const int xbVertComponentSize[VERT_COMPONENT_COUNT] = {
    12, 8, 8, 8, 8, 4, 4, 12, 4, 4, 4, 4, 16, 8, 0
};
static const int vertModelStream[VERT_COMPONENT_COUNT] = {
    0, 2, 3, 3, 3, 0, 3, 3, 3, 3, 3, 3, 1, 1, 1
};
static const int vertComponentOrder[VERT_COMPONENT_ORDER_COUNT][2] = {
    { 0, 0 }, { 5, 5 }, { 6, 12 }, { 11, 13 }, { 1, 1 }, { 2, 2 },
    { 3, 3 }, { 4, 4 }, { 7, 6 }, { 12, 11 }, { 13, 7 }, { 14, 14 }
};
int pcVertComponentSize[VERT_COMPONENT_COUNT] = {
    12, 8, 8, 8, 8, 12, 4, 36, 12, 12, 4, 4, 16, 8, 8
};

// PC 0x006188B0
unsigned __int64 copyBoneData(const short* pnXbIndices, const float* pfXbWeights, short* pnPcIndices,
                              float* pfPcWeights, int bDynamic)
{
    unsigned __int64 nPacked = 0;
    bool bByteIndices = g_bUseVertexOpts &&
                        (RenderSystem::pCurDev->m_cCaps.DeclTypes & (D3DDTCAPS_UBYTE4 | D3DDTCAPS_SHORT2N)) != 0 &&
                        !bDynamic;
    bool bShortWeights = g_bUseVertexOpts &&
                         (RenderSystem::pCurDev->m_cCaps.DeclTypes & (D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT4N)) != 0;
    unsigned char* pnPcByteIndices = (unsigned char*)pnPcIndices;
    short* pnPcShortWeights = (short*)pfPcWeights;
    for (int i = 0; i < 4; i++)
    {
        if (bShortWeights)
        {
            pnPcShortWeights[i] = (short)(pfXbWeights[i] * 32767.0f);
        }
        else
        {
            pfPcWeights[i] = pfXbWeights[i];
        }
        if (pnXbIndices[i] >= 0)
        {
            if (bByteIndices)
            {
                pnPcByteIndices[i] = (unsigned char)pnXbIndices[i];
            }
            else
            {
                pnPcIndices[i] = pnXbIndices[i];
            }
            if (bDynamic)
            {
                pnPcIndices[i] -= VERT_BONE_INDEX_DYNAMIC_BASE;
            }
        }
        else
        {
            short nIndex = pnXbIndices[i];
            nIndex += VERT_BONE_INDEX_WRAP;
            if (bDynamic)
            {
                pnPcIndices[i] = nIndex - VERT_BONE_INDEX_DYNAMIC_OFFSET;
            }
            else if (bByteIndices)
            {
                pnPcByteIndices[i] = (unsigned char)nIndex;
            }
            else
            {
                pnPcIndices[i] = nIndex;
            }
        }
        nPacked |= (unsigned __int64)(unsigned char)(pfXbWeights[i] * 255.0f) << (i * 8 + 32);
        if (bByteIndices)
        {
            nPacked |= (unsigned __int64)pnPcByteIndices[i] << (i * 8);
        }
        else
        {
            nPacked |= (unsigned __int64)(unsigned char)pnPcIndices[i] << (i * 8);
        }
    }
    return nPacked;
}

// PC 0x00618CA0
void nodeSetup(MdlNodeTriMesh* pNode, unsigned int nXbSize)
{
    for (int i = 0; i < MODEL_STREAM_COUNT; i++)
    {
        int nUsage = GetStreamUsage(pNode, (eModelStream)i);
        unsigned int nPcSize = GetPcSize(pNode, (eModelStream)i);
        if (nPcSize != 0)
        {
            unsigned int nCopied = g_modelVertexDataCopied[i][nUsage];
            if (nCopied % nPcSize != 0)
            {
                unsigned int nPad = nPcSize - nCopied % nPcSize;
                g_modelVertexDataPtr[i][nUsage] += nPad;
                g_modelVertexDataCopied[i][nUsage] += nPad;
            }
        }
    }
    pNode->m_nVertexOffset = pNode->m_pVertexData->m_anOffset[0];
}

// PC 0x00618A10
int GetPcSize(MdlNodeTriMesh* pNode, eModelStream eStream)
{
    int nSize = 0;
    MdlNodeSkin* pSkin = pNode->AsMdlNodeSkin();
    unsigned long nFormat = (pNode->m_nVertexFormat & VERT_FORMAT_COMPONENT_MASK) |
                            (pSkin != NULL ? VERT_FORMAT_SKIN_WEIGHTS : 0);
    if (pSkin != NULL && RenderSystem::r_settings.m_bSoftwareSkinning)
    {
        nFormat |= VERT_FORMAT_SKIN_DYNAMIC;
    }
    for (int i = 0; i < VERT_COMPONENT_ORDER_COUNT; i++)
    {
        int nComponent = vertComponentOrder[i][1];
        if (((1 << nComponent) & nFormat) != 0 &&
            (vertModelStream[nComponent] == eStream || eStream == MODEL_STREAM_ALL))
        {
            nSize += pcVertComponentSize[nComponent];
        }
    }
    return nSize;
}

// PC 0x00618B40
int GetXbSize(MdlNodeTriMesh* pNode)
{
    int nSize = 0;
    MdlNodeSkin* pSkin = pNode->AsMdlNodeSkin();
    unsigned long nFormat = (pNode->m_nVertexFormat & VERT_FORMAT_COMPONENT_MASK) |
                            (pSkin != NULL ? VERT_FORMAT_SKIN_WEIGHTS : 0);
    for (int i = 0; i < VERT_COMPONENT_ORDER_COUNT; i++)
    {
        int nComponent = vertComponentOrder[i][0];
        if (((1 << nComponent) & nFormat) != 0)
        {
            nSize += xbVertComponentSize[nComponent];
        }
    }
    return nSize;
}

// PC 0x00618C00
int GetStreamUsage(MdlNodeTriMesh* pNode, eModelStream eStream)
{
    if (pNode->AsMdlNodeSkin() != NULL && RenderSystem::r_settings.m_bSoftwareSkinning &&
        (eStream == MODEL_STREAM_MESH || eStream == MODEL_STREAM_1))
    {
        return 2;
    }
    if (pNode->AsMdlNodeCloth() != NULL && eStream == MODEL_STREAM_MESH)
    {
        return 1;
    }
    return pNode->HasUVAnimInfo() && eStream == MODEL_STREAM_2;
}

// PC 0x00618D60
void GenericVertexConv(const unsigned char* pXbVertices, MdlNodeTriMesh* pNode)
{
    int nXbStride = 0;
    MdlNodeSkin* pSkin = pNode->AsMdlNodeSkin();
    unsigned long nFormat = (pNode->m_nVertexFormat & VERT_FORMAT_COMPONENT_MASK) |
                            (pSkin != NULL ? VERT_FORMAT_SKIN_WEIGHTS : 0);
    BOOL bDynamicSkin = pSkin != NULL && RenderSystem::r_settings.m_bSoftwareSkinning;
    if (bDynamicSkin)
    {
        nFormat |= VERT_FORMAT_SKIN_DYNAMIC;
    }
    nodeSetup(pNode, GetXbSize(pNode));

    int anPcOffset[VERT_COMPONENT_COUNT];
    int anXbOffset[VERT_COMPONENT_COUNT];
    int anStride[MODEL_STREAM_COUNT];
    memset(anPcOffset, 0, sizeof(anPcOffset));
    memset(anXbOffset, 0, sizeof(anXbOffset));
    anStride[MODEL_STREAM_3] = 0;
    anStride[MODEL_STREAM_MESH] = 0;
    anStride[MODEL_STREAM_1] = 0;
    anStride[MODEL_STREAM_2] = 0;

    int i;
    for (i = 0; i < VERT_COMPONENT_ORDER_COUNT; i++)
    {
        int nXbComponent = vertComponentOrder[i][0];
        if (((1 << nXbComponent) & nFormat) != 0)
        {
            anXbOffset[nXbComponent] = nXbStride;
            nXbStride += xbVertComponentSize[nXbComponent];
        }
        int nPcComponent = vertComponentOrder[i][1];
        int nStream = vertModelStream[nPcComponent];
        if (((1 << nPcComponent) & nFormat) != 0)
        {
            anPcOffset[nPcComponent] = anStride[nStream];
            anStride[nStream] += pcVertComponentSize[nPcComponent];
        }
    }

    const unsigned char* pXbWeights;
    unsigned char* pPcWeights;
    for (int nVertex = 0; nVertex < pNode->m_nVertexCount; nVertex++)
    {
        for (i = 0; i < VERT_COMPONENT_ORDER_COUNT - 1; i++)
        {
            int nComponent = vertComponentOrder[i][0];
            int nStream = vertModelStream[nComponent];
            int nUsage = pNode->m_pVertexData->m_anPoolIndex[nStream];
            if (((1 << nComponent) & nFormat) != 0)
            {
                const int* pnSource = (const int*)(pXbVertices + nVertex * nXbStride + anXbOffset[nComponent]);
                float* pfDest = (float*)(g_modelVertexDataPtr[nStream][nUsage] + nVertex * anStride[nStream] +
                                         anPcOffset[nComponent]);
                if (nComponent == VERT_COMPONENT_NORMAL)
                {
                    pfDest[0] = ((float)((pnSource[0] << 21) >> 21)) * VERT_NORMAL_XY_SCALE;
                    pfDest[1] = ((float)((pnSource[0] << 10) >> 21)) * VERT_NORMAL_XY_SCALE;
                    pfDest[2] = ((float)(pnSource[0] >> 22)) * VERT_NORMAL_Z_SCALE;
                }
                else if (nComponent == VERT_COMPONENT_TANGENT_BASIS)
                {
                    if (g_bUseVertexOpts)
                    {
                        short* pnDest = (short*)pfDest;
                        for (int j = 0; j < 3; j++)
                        {
                            int nPacked = pnSource[j];
                            Vector4 vNormal;
                            vNormal.m_fX = ((float)((nPacked << 21) >> 21)) * VERT_NORMAL_XY_SCALE;
                            vNormal.m_fY = ((float)((nPacked << 10) >> 21)) * VERT_NORMAL_XY_SCALE;
                            vNormal.m_fZ = ((float)(nPacked >> 22)) * VERT_NORMAL_Z_SCALE;
                            pnDest[j * 4 + 0] = (short)(vNormal.m_fX * 32767.0f);
                            pnDest[j * 4 + 1] = (short)(vNormal.m_fY * 32767.0f);
                            pnDest[j * 4 + 2] = (short)(vNormal.m_fZ * 32767.0f);
                            pnDest[j * 4 + 3] = 0;
                        }
                    }
                    else
                    {
                        pfDest[0] = ((float)((pnSource[0] << 21) >> 21)) * VERT_NORMAL_XY_SCALE;
                        pfDest[1] = ((float)((pnSource[0] << 10) >> 21)) * VERT_NORMAL_XY_SCALE;
                        pfDest[2] = ((float)(pnSource[0] >> 22)) * VERT_NORMAL_Z_SCALE;
                        pfDest[3] = ((float)((pnSource[1] << 21) >> 21)) * VERT_NORMAL_XY_SCALE;
                        pfDest[4] = ((float)((pnSource[1] << 10) >> 21)) * VERT_NORMAL_XY_SCALE;
                        pfDest[5] = ((float)(pnSource[1] >> 22)) * VERT_NORMAL_Z_SCALE;
                        pfDest[6] = ((float)((pnSource[2] << 21) >> 21)) * VERT_NORMAL_XY_SCALE;
                        pfDest[7] = ((float)((pnSource[2] << 10) >> 21)) * VERT_NORMAL_XY_SCALE;
                        pfDest[8] = ((float)(pnSource[2] >> 22)) * VERT_NORMAL_Z_SCALE;
                    }
                }
                else if (nComponent == VERT_COMPONENT_BONE_WEIGHTS)
                {
                    pXbWeights = (const unsigned char*)pnSource;
                    pPcWeights = (unsigned char*)pfDest;
                }
                else if (nComponent == VERT_COMPONENT_BONE_INDICES)
                {
                    unsigned __int64 nPacked = copyBoneData((const short*)pnSource, (const float*)pXbWeights,
                                                            (short*)pfDest, (float*)pPcWeights, bDynamicSkin);
                    if (bDynamicSkin)
                    {
                        *(unsigned __int64*)(g_modelVertexDataPtr[MODEL_STREAM_1][nUsage] +
                                             nVertex * anStride[MODEL_STREAM_1] +
                                             anPcOffset[VERT_COMPONENT_PACKED_BONES]) = nPacked;
                    }
                }
                else
                {
                    memcpy(pfDest, pnSource, xbVertComponentSize[nComponent]);
                }
            }
        }
    }

    pNode->m_nPositionOffset = anPcOffset[0];
    pNode->m_nNormalOffset = anPcOffset[5];
    pNode->m_nColorOffset = anPcOffset[6];
    pNode->m_nTexCoord0Offset = anPcOffset[1];
    pNode->m_nTexCoord1Offset = anPcOffset[2];
    pNode->m_nTexCoord2Offset = anPcOffset[3];
    pNode->m_nTexCoord3Offset = anPcOffset[4];
    pNode->m_TangentBases = anPcOffset[7];
    pNode->m_TangentBases1 = anPcOffset[8];
    pNode->m_TangentBases2 = anPcOffset[9];
    pNode->m_TangentBases3 = anPcOffset[10];
    pNode->m_nAlphaOffset = anPcOffset[11];
    pNode->m_nVertexStride = VERT_STRIDE_CONVERTED;
    if (pSkin != NULL)
    {
        pSkin->m_nSkinWeightOffset = anPcOffset[12];
        pSkin->m_nBoneIndexOffset = anPcOffset[13];
    }
    for (i = 0; i < MODEL_STREAM_COUNT; i++)
    {
        int nUsage = pNode->m_pVertexData->m_anPoolIndex[i];
        g_modelVertexDataPtr[i][nUsage] += anStride[i] * pNode->m_nVertexCount;
        g_modelVertexDataCopied[i][nUsage] += anStride[i] * pNode->m_nVertexCount;
        if (i == MODEL_STREAM_2 && nUsage == 1 && (pNode->m_nVertexCount & 1) != 0)
        {
            g_modelVertexDataPtr[MODEL_STREAM_2][1] += anStride[i];
            g_modelVertexDataCopied[MODEL_STREAM_2][1] += anStride[i];
        }
    }
}

// PC 0x00618C60
void InitVertexConv()
{
    if (g_bUseVertexOpts)
    {
        if ((RenderSystem::pCurDev->m_cCaps.DeclTypes & (D3DDTCAPS_UBYTE4 | D3DDTCAPS_SHORT2N)) != 0)
        {
            pcVertComponentSize[VERT_COMPONENT_BONE_INDICES] = 4;
        }
        if ((RenderSystem::pCurDev->m_cCaps.DeclTypes & (D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT4N)) != 0)
        {
            pcVertComponentSize[VERT_COMPONENT_BONE_WEIGHTS] = 8;
            pcVertComponentSize[VERT_COMPONENT_TANGENT_BASIS] = 24;
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//  TokenMemoryManager
//
//  The console's memory of push buffer tokens: here the lists come from the
//  heap and there are no tokens.
///////////////////////////////////////////////////////////////////////////////

class TokenMemoryManager
{
public:
    void* TokenListMalloc(unsigned int nSize);
    void TokenListFree(void* pList);
    void* TokenMalloc(unsigned int nSize);
    void TokenFree(void* pToken);

    unsigned int m_nListSize;               // +0
};

void* TokenMemoryManager::TokenListMalloc(unsigned int nSize)
{
    m_nListSize = nSize;
    return malloc(nSize);
}

void TokenMemoryManager::TokenListFree(void* pList)
{
}

void* TokenMemoryManager::TokenMalloc(unsigned int nSize)
{
    return NULL;
}

void TokenMemoryManager::TokenFree(void* pToken)
{
}
