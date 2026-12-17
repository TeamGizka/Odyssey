#ifndef VERTCONV_H
#define VERTCONV_H

class MdlNodeTriMesh;

enum eModelStream
{
    MODEL_STREAM_MESH = 0,
    MODEL_STREAM_1 = 1,
    MODEL_STREAM_2 = 2,
    MODEL_STREAM_3 = 3,
    MODEL_STREAM_ALL = 4
};

#define MODEL_STREAM_COUNT 4
#define MODEL_STREAM_USAGES 3
#define VERT_COMPONENT_COUNT 15
#define VERT_COMPONENT_ORDER_COUNT 12

extern unsigned int g_modelVertexDataSize[MODEL_STREAM_COUNT][MODEL_STREAM_USAGES];
extern unsigned int g_modelVertexDataCopied[MODEL_STREAM_COUNT][MODEL_STREAM_USAGES];
extern unsigned char* g_modelVertexDataPtr[MODEL_STREAM_COUNT][MODEL_STREAM_USAGES];
extern int pcVertComponentSize[VERT_COMPONENT_COUNT];

int GetPcSize(MdlNodeTriMesh* pNode, eModelStream eStream);
int GetXbSize(MdlNodeTriMesh* pNode);
int GetStreamUsage(MdlNodeTriMesh* pNode, eModelStream eStream);
void InitVertexConv();
void nodeSetup(MdlNodeTriMesh* pNode, unsigned long nXbSize);
void GenericVertexConv(const unsigned char* pXbVertices, MdlNodeTriMesh* pNode);

#endif
