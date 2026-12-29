#include <stdio.h>
#include <string.h>

#include "aurshadowmanager.h"
#include "aurmodel.h"

CAurObject* NewCAurObject(char* sName, char* sTexture, FILE* pModelFile,
                          FILE* pTextureFile, FILE* pAnimationFile);
Gob* FindGob(char* sName);

CAurShadowGraftManager* CAurShadowGraftManager::ShadowGraftManagerInstance = 0;

CAurShadowGraftManager* NewCAurShadowGraftManager()
{
    return CAurShadowGraftManager::CreateCAurShadowGraftManager();
}

// PC 0x0062F8E0
CShadowGraft::CShadowGraft(char* sName)
{
    m_pObject = NewCAurObject(sName, "", 0, 0, 0);
    m_lstShadowParts.m_nCount = 0;
    m_nReferences = 0;
    CreateInlineList();
}

// PC 0x0062F590
CShadowGraft::~CShadowGraft()
{
    delete m_pObject;
    m_pObject = NULL;
}
// PC 0x0062F5F0
Part* CShadowGraft::GetShadowPart(int nNodeID)
{
    if (nNodeID < m_lstShadowParts.GetSize())
    {
        return m_lstShadowParts[nNodeID];
    }
    return NULL;
}

// PC 0x0062F660
void CShadowGraft::CreateInlineList()
{
    List<Part*> lstParts;
    Gob* pGob = (Gob*)m_pObject;
    if (pGob != NULL)
    {
        lstParts.Add(pGob->m_pRootPart);
        int nParts = lstParts.GetSize();
        while (nParts != 0)
        {
            Part* pPart = lstParts[0];
            int nNodeID = pPart->m_pNode->m_nNodeID;
            int nCount = m_lstShadowParts.GetSize();
            if (nNodeID >= nCount)
            {
                m_lstShadowParts.SetSize(nNodeID + 8);
                for (int i = nCount; i < m_lstShadowParts.GetSize(); i++)
                {
                    m_lstShadowParts[i] = 0;
                }
            }
            m_lstShadowParts[nNodeID] = pPart;
            for (int nChild = 0; nChild < pPart->m_lstChildren.GetSize(); nChild++)
            {
                lstParts.Add(pPart->m_lstChildren[nChild]);
            }
            lstParts.DelIndex(0);
            nParts = lstParts.GetSize();
        }
    }
}
// PC 0x0062F7E0
CAurShadowGraftManager* CAurShadowGraftManager::CreateCAurShadowGraftManager()
{
    if (ShadowGraftManagerInstance == 0)
    {
        ShadowGraftManagerInstance = new CAurShadowGraftManager;
    }
    return ShadowGraftManagerInstance;
}

// PC 0x0062F950
CShadowGraft* CAurShadowGraftManager::GetShadowGraft(Gob* pGob, char* sName)
{
    CShadowGraft* pGraft;
    int nIndex = FindShadowGraft(sName);
    if (nIndex != -1)
    {
        pGraft = m_lstShadowGrafts[nIndex];
    }
    else
    {
        pGraft = new CShadowGraft(sName);
        if (pGraft == NULL)
        {
            return NULL;
        }
        if (pGraft->m_pObject != NULL)
        {
            m_lstShadowGrafts.Add(pGraft);
        }
        else
        {
            delete pGraft;
            return NULL;
        }
    }
    if (pGraft != NULL && pGraft->m_pObject != NULL)
    {
        if (!VerifyCommonSupermodel(pGob->m_pModel, ((Gob*)pGraft->m_pObject)->m_pModel))
        {
            pGraft = NULL;
        }
        else
        {
            pGraft->m_nReferences++;
        }
    }
    return pGraft;
}

CAurShadowGraftManager* g_pShadowGraftManager = CAurShadowGraftManager::CreateCAurShadowGraftManager();

// PC 0x0062F850
void CAurShadowGraftManager::DeleteReference(CShadowGraft* pGraft)
{
    if (pGraft != NULL)
    {
        if (--pGraft->m_nReferences == 0)
        {
            int i = m_lstShadowGrafts.GetSize();
            while (i > 0)
            {
                i--;
                if (pGraft == m_lstShadowGrafts[i])
                {
                    m_lstShadowGrafts.DelIndex(i);
                }
            }
            delete pGraft;
            if (m_lstShadowGrafts.GetSize() == 0)
            {
                m_lstShadowGrafts.SetSize(0);
            }
        }
    }
}

char* setshadowscale(char* sArguments)
{
    float fScale = 1.0f;
    char sName[64];
    if (sscanf(sArguments, "%s%f", sName, &fScale) < 2)
        return "Usage: setshadowscale <gobname> <scale>\n";
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
        return "Gob not found!!\n";
    pGob->SetShadowScale(fScale);
    return "SUCCESS!\n";
}

char* graftshadow(char* sArguments)
{
    char sName[64];
    char sShadowName[64];
    if (sscanf(sArguments, "%s%s", sName, sShadowName) < 2)
        return "Usage: graftshadow <gobname> <shadowgobname>\n";
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
        return "Gob not found!!\n";
    pGob->GraftShadowModel(sShadowName);
    return "SUCCESS!\n";
}

char* editshadowtechnique(char* sArguments)
{
    int nTechnique;
    char sName[64];
    if (sscanf(sArguments, "%s%d", sName, &nTechnique) < 2)
        return "Usage: editshadowtechnique <gobname> <technique>\n";
    Gob* pGob = FindGob(sName);
    if (pGob == NULL)
        return "Gob not found!!\n";
    pGob->m_nShadowMode = nTechnique;
    return "SUCCESS!\n";
}

// PC 0x0062F550
bool CAurShadowGraftManager::VerifyCommonSupermodel(Model* pFirst, Model* pSecond)
{
    bool bFound = false;
    Model* pFirstSuper = pFirst->m_pSupermodel;
    do
    {
        if (pFirstSuper == NULL)
        {
            break;
        }
        for (Model* pSecondSuper = pSecond->m_pSupermodel; !bFound && pSecondSuper != NULL;
             pSecondSuper = pSecondSuper->m_pSupermodel)
        {
            if (pSecondSuper == pFirstSuper)
            {
                bFound = true;
                break;
            }
        }
        pFirstSuper = pFirstSuper->m_pSupermodel;
    }
    while (!bFound);
    return bFound;
}

// PC 0x0062F610
int CAurShadowGraftManager::FindShadowGraft(char* sName)
{
    for (int i = 0; i < m_lstShadowGrafts.GetSize(); i++)
    {
        Gob* pGob = (Gob*)m_lstShadowGrafts[i]->m_pObject;
        if (pGob != NULL && stricmp(sName, pGob->m_pModel->m_sName) == 0)
        {
            return i;
        }
    }
    return -1;
}
