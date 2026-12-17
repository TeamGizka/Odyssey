#include "aurora.h"
#include "aurmodel.h"
#include "Lti/RenderSystem.h"
#include "vertconv.h"

#define VERT_FORMAT_COMPONENT_MASK 0x0FFF
#define VERT_FORMAT_SKIN_WEIGHTS 0x3000
#define VERT_FORMAT_SKIN_DYNAMIC 0x4000
#define VERT_COMPONENT_COMPRESSED_NORMAL 7
#define VERT_COMPONENT_BONE_WEIGHTS 12
#define VERT_COMPONENT_BONE_INDICES 13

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

// PC 0x00618A10
int GetPcSize(MdlNodeTriMesh* pNode, eModelStream eStream)
{
    int nSize = 0;
    MdlNodeSkin* pSkin = pNode->AsMdlNodeSkin();
    unsigned long nFormat = (pNode->m_nVertexFormat & VERT_FORMAT_COMPONENT_MASK) |
                            (pSkin != NULL ? VERT_FORMAT_SKIN_WEIGHTS : 0);
    if (pSkin != NULL && RenderSystem::r_settings.m_bMotionTrails)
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
    unsigned long nFormat = (pNode->m_nVertexFormat & VERT_FORMAT_COMPONENT_MASK) |
                            (pNode->AsMdlNodeSkin() != NULL ? VERT_FORMAT_SKIN_WEIGHTS : 0);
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
    if (pNode->AsMdlNodeSkin() != NULL && RenderSystem::r_settings.m_bMotionTrails &&
        (eStream == MODEL_STREAM_MESH || eStream == MODEL_STREAM_1))
    {
        return 2;
    }
    return (pNode->AsMdlNodeCloth() != NULL && eStream == MODEL_STREAM_MESH) ||
           (pNode->HasUVAnimInfo() && eStream == MODEL_STREAM_2);
}

// PC 0x00618C60
void InitVertexConv()
{
    if (g_bUseVertexOpts)
    {
        if ((RenderSystem::pCurDev->m_dwDeclTypes & (D3DDTCAPS_UBYTE4 | D3DDTCAPS_SHORT2N)) != 0)
        {
            pcVertComponentSize[VERT_COMPONENT_BONE_INDICES] = 4;
        }
        if ((RenderSystem::pCurDev->m_dwDeclTypes & (D3DDTCAPS_UBYTE4N | D3DDTCAPS_SHORT4N)) != 0)
        {
            pcVertComponentSize[VERT_COMPONENT_BONE_WEIGHTS] = 8;
            pcVertComponentSize[VERT_COMPONENT_COMPRESSED_NORMAL] = 24;
        }
    }
}

// PC 0x00618CA0
void nodeSetup(MdlNodeTriMesh* pNode, unsigned long nXbSize)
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
                g_modelVertexDataCopied[i][nUsage] = nPad + nCopied;
            }
        }
    }
    pNode->m_nVertexOffset = pNode->m_pVertexData->m_anOffset[0];
}

// TODO 0x00618D60 GenericVertexConv (1724 bytes): Xbox packed normals (11:11:10 at 1/1023 and 1/511) and
// bone weights to the PC streams; the Mac text pseudo/mac/Z17GenericVertexConvPKhP14MdlNodeTriMesh.c
