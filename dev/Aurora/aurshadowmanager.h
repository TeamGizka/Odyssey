#ifndef AURSHADOWMANAGER_H
#define AURSHADOWMANAGER_H

#include "aurlist.h"

class CAurObject;
class Gob;
class Model;
class Part;

class CShadowGraft
{
public:
    CShadowGraft(char* sName);
    ~CShadowGraft();

    Part* GetShadowPart(int nNodeID);
    void CreateInlineList();

    List<Part*> m_lstShadowParts;
    CAurObject* m_pObject;
    int m_nReferences;
};

class CAurShadowGraftManager
{
public:
    CAurShadowGraftManager() {}
    static CAurShadowGraftManager* CreateCAurShadowGraftManager();

    CShadowGraft* GetShadowGraft(Gob* pGob, char* sName);
    void DeleteReference(CShadowGraft* pGraft);
    int FindShadowGraft(char* sName);
    bool VerifyCommonSupermodel(Model* pFirst, Model* pSecond);

    List<CShadowGraft*> m_lstShadowGrafts;

    static CAurShadowGraftManager* ShadowGraftManagerInstance;
};
extern CAurShadowGraftManager* g_pShadowGraftManager;
#endif
