#ifndef AURIO_H
#define AURIO_H

#include <stdio.h>
#include "aurlist.h"

class Animation;
class MaxTree;
class MdlNode;
class Model;
class TransitionSnap_PostProcess;

class IODispatcher
{
public:
    IODispatcher();
    ~IODispatcher();
    static IODispatcher* GetRef();
    static void Clean();
    MaxTree* ReadSync(char* sFileName);
    MaxTree* ReadSync(FILE* pModelFile, FILE* pVertexFile, FILE* pMaterialFile);
    void* PreSpawnAsync(char* sFileName);
    MaxTree* RetreiveAsync(void* pRequest);
    bool Write(MaxTree* pTree, char* sFileName);
    bool Write(MaxTree* pTree, FILE* pModelFile, FILE* pVertexFile);

    List<void*> m_lDispatchEntries;
};

class ModelParsingFlags
{
public:
    // PC 0x005B9730
    ModelParsingFlags()
    {
        Clear();
    }
    ModelParsingFlags(const ModelParsingFlags& other);
    ModelParsingFlags& operator=(const ModelParsingFlags& other);
    // PC 0x005B9780
    ~ModelParsingFlags()
    {
        Clear();
    }
    void Clear();
    void Copy(const ModelParsingFlags& other);

    Model* m_pModel;
    MdlNode* m_pNode;
    char m_sNodeName[64];
    char m_sSkinStumpModel[64];
    char m_sSkinStumpNode[64];
    char m_sSkinStumpAttachNode[64];
    Animation* m_pAnimation;
    char m_bMergeAsciiVertices;
    int m_nSensitive;
    List<TransitionSnap_PostProcess*> m_lTransitionSnaps;
};

extern ModelParsingFlags g_ModelParsingFlags;

#endif
