#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include "aurmaterial.h"
#include "aurconsole.h"
#include "aurmodel.h"
#include "aurio.h"


CAurMaterialLibrary* CAurMaterialLibrary::MaterialLibraryInstance = NULL;

CAurMaterialLibrary* g_pMaterialLibrary = CAurMaterialLibrary::CreateCAurMaterialLibrary();

#define MATERIAL_COMPARE_TOLERANCE 0.0000000025f

// PC 0x005D7ED0
static bool FloatsDiffer(float fFirst, float fSecond)
{
    if ((fFirst < 0.0f) != (fSecond < 0.0f))
        return true;
    if (fFirst == 0.0f && fSecond == 0.0f)
        return false;
    float fDiff = fFirst - fSecond;
    float fSum = fFirst + fSecond;
    return fDiff * fDiff > fSum * fSum * MATERIAL_COMPARE_TOLERANCE;
}

// PC 0x005D7F70
static bool VectorsDiffer(const Vector& vFirst, const Vector& vSecond)
{
    return FloatsDiffer(vFirst.m_fX, vSecond.m_fX) || FloatsDiffer(vFirst.m_fY, vSecond.m_fY) ||
           FloatsDiffer(vFirst.m_fZ, vSecond.m_fZ);
}

// PC 0x005D7FC0
int DefaultCompareNodeMaterial(const CNodeMaterial* pFirst, const CNodeMaterial* pSecond)
{
    if (pFirst->m_nMaterialID != pSecond->m_nMaterialID && !g_pMaterialLibrary->m_bBinarize)
        return pFirst->m_nMaterialID - pSecond->m_nMaterialID;
    else if (pFirst->m_nRenderPathID != pSecond->m_nRenderPathID)
        return pFirst->m_nRenderPathID - pSecond->m_nRenderPathID;
    else if (pFirst->m_bBumpMapIsSpecular != pSecond->m_bBumpMapIsSpecular)
        return pFirst->m_bBumpMapIsSpecular ? 1 : -1;
    else if (FloatsDiffer(pFirst->m_fCubeMultiplier, pSecond->m_fCubeMultiplier))
    {
        if (pFirst->m_fCubeMultiplier - pSecond->m_fCubeMultiplier < 0.0f)
            return -1;
        return 1;
    }
    else if (FloatsDiffer(pFirst->m_fWaterAlpha, pSecond->m_fWaterAlpha))
    {
        if (pFirst->m_fWaterAlpha - pSecond->m_fWaterAlpha < 0.0f)
            return -1;
        return 1;
    }
    else if (FloatsDiffer(pFirst->m_fFalloff, pSecond->m_fFalloff))
    {
        if (pFirst->m_fFalloff - pSecond->m_fFalloff < 0.0f)
            return -1;
        return 1;
    }
    else if (pFirst->m_nOpacity1 != pSecond->m_nOpacity1)
        return (pFirst->m_nOpacity1 - pSecond->m_nOpacity1 < 0) ? -1 : 1;
    else if (pFirst->m_nOpacity2 != pSecond->m_nOpacity2)
        return (pFirst->m_nOpacity2 - pSecond->m_nOpacity2 < 0) ? -1 : 1;
    else if (FloatsDiffer(pFirst->m_fBumpCoordMultiplier, pSecond->m_fBumpCoordMultiplier))
    {
        if (pFirst->m_fBumpCoordMultiplier - pSecond->m_fBumpCoordMultiplier < 0.0f)
            return -1;
        return 1;
    }
    else if (VectorsDiffer(pFirst->m_vDecalMultiplier, pSecond->m_vDecalMultiplier))
    {
        if (pFirst->m_vDecalMultiplier * pFirst->m_vDecalMultiplier - pSecond->m_vDecalMultiplier * pSecond->m_vDecalMultiplier < 0.0f)
            return -1;
        return 1;
    }
    else if (VectorsDiffer(pFirst->m_vAmbient, pSecond->m_vAmbient))
    {
        if (pFirst->m_vAmbient * pFirst->m_vAmbient - pSecond->m_vAmbient * pSecond->m_vAmbient < 0.0f)
            return -1;
        return 1;
    }
    else if (pFirst->m_bDoublesided != pSecond->m_bDoublesided)
        return pFirst->m_bDoublesided ? 1 : -1;
    else if (FloatsDiffer(pFirst->m_fTerrainCoordMultiplier, pSecond->m_fTerrainCoordMultiplier))
    {
        if (pFirst->m_fTerrainCoordMultiplier - pSecond->m_fTerrainCoordMultiplier < 0.0f)
            return -1;
        return 1;
    }
    else
    {
        int nResult = stricmp(pFirst->m_asTextures[0], pSecond->m_asTextures[0]);
        if (nResult != 0)
            return nResult;
        nResult = stricmp(pFirst->m_asTextures[1], pSecond->m_asTextures[1]);
        if (nResult != 0)
            return nResult;
        nResult = stricmp(pFirst->m_asTextures[2], pSecond->m_asTextures[2]);
        if (nResult != 0)
            return nResult;
        nResult = stricmp(pFirst->m_asTextures[3], pSecond->m_asTextures[3]);
        if (nResult != 0)
            return nResult;
        nResult = stricmp(pFirst->m_asTextures[4], pSecond->m_asTextures[4]);
        if (nResult != 0)
            return nResult;
        return stricmp(pFirst->m_asTextures[5], pSecond->m_asTextures[5]);
    }
}

// PC 0x005D8230
int CompareNodeMaterialID(const CNodeMaterial* pFirst, const CNodeMaterial* pSecond)
{
    if (pFirst->m_nMaterialID == pSecond->m_nMaterialID && pFirst->m_nMaterialID == AUR_MATERIAL_ID_NONE)
        return 0;
    if (pFirst->m_nMaterialID == AUR_MATERIAL_ID_NONE)
        return -1;
    if (pSecond->m_nMaterialID == AUR_MATERIAL_ID_NONE)
        return 1;
    return pFirst->m_nMaterialID - pSecond->m_nMaterialID;
}

void GetMaterialIDDependancies(List<int>* plstMaterialIDs, MdlNode* pNode)
{
    MdlNodeTriMesh* pTriMesh = pNode->AsMdlNodeTriMesh();

    if (pTriMesh != NULL && pTriMesh->m_pNodeMaterial != NULL)
    {
        plstMaterialIDs->AddUnique(pTriMesh->m_pNodeMaterial->m_nMaterialID);
    }
    for (int i = 0; i < pNode->m_lChildren.m_nCount; i++)
    {
        GetMaterialIDDependancies(plstMaterialIDs, pNode->m_lChildren[i]);
    }
}

// PC 0x005D8990
CAurMaterialLibrary* CAurMaterialLibrary::CreateCAurMaterialLibrary()
{
    if (MaterialLibraryInstance == NULL)
    {
        MaterialLibraryInstance = new CAurMaterialLibrary;
    }
    return MaterialLibraryInstance;
}

CAurMaterialLibrary* NewCAurMaterialLibrary()
{
    if (CAurMaterialLibrary::MaterialLibraryInstance == NULL)
    {
        CAurMaterialLibrary::MaterialLibraryInstance = new CAurMaterialLibrary;
    }
    return CAurMaterialLibrary::MaterialLibraryInstance;
}

bool (*GetLocalBinarizeID)(unsigned int* pID, char* sMaterial);
#define REMOVE_MATERIAL(lstMaterials, pMaterial)              \
    do                                                        \
    {                                                         \
        int i = 0;                                            \
        bool bRemoved = false;                                \
        for (; !bRemoved && i < (lstMaterials).m_nCount; i++) \
        {                                                     \
            if ((lstMaterials)[i] == (pMaterial))             \
            {                                                 \
                (lstMaterials).DelIndex(i);                   \
                bRemoved = true;                              \
            }                                                 \
        }                                                     \
    } while (0)

// PC 0x005D8810
CAurMaterialLibrary::CAurMaterialLibrary()
{
    m_pfnCompare = NULL;
    m_bLoadingGlobalRepository = false;
    m_nBinarizedMaterials = 0;
    m_bBinarize = false;
    GetLocalBinarizeID = 0;
}

// PC 0x005D8390
int CAurMaterialLibrary::FindMaterial(CNodeMaterial* pMaterial, bool& bFound)
{
    int nLow = 0;
    int nHigh = m_lstMaterials.GetSize() - 1;
    int nMid = 0;
    while (nLow < nHigh)
    {
        nMid = (nLow + nHigh) >> 1;
        CNodeMaterial* pOther = m_lstMaterials[nMid];
        int nCompare = DefaultCompareNodeMaterial(pMaterial, pOther);
        if (nCompare < 0)
        {
            nHigh = nMid - 1;
        }
        else if (nCompare > 0)
        {
            nLow = nMid + 1;
        }
        else
        {
            bFound = true;
            return nMid;
        }
    }
    if (nLow == nHigh)
    {
        CNodeMaterial* pOther = m_lstMaterials[nLow];
        int nCompare = DefaultCompareNodeMaterial(pMaterial, pOther);
        if (nCompare < 0)
            return nLow;
        if (nCompare > 0)
            return nLow + 1;
        bFound = true;
    }
    return nLow;
}
// PC 0x005D8420
int CAurMaterialLibrary::FindMaterialByID(CNodeMaterial* pMaterial, bool& bFound, bool& bInMaterials)
{
    if (pMaterial == NULL)
        return 0;
    if (pMaterial->m_nMaterialID == AUR_MATERIAL_ID_NONE)
    {
        bInMaterials = true;
        return FindMaterial(pMaterial, bFound);
    }
    int nLow = 0;
    int nHigh = m_lstMaterialsByID.GetSize() - 1;
    int nMid = 0;
    bInMaterials = false;
    while (nLow < nHigh)
    {
        nMid = (nLow + nHigh) >> 1;
        int nCompare = CompareNodeMaterialID(pMaterial, m_lstMaterialsByID[nMid]);
        if (nCompare < 0)
        {
            nHigh = nMid - 1;
        }
        else if (nCompare > 0)
        {
            nLow = nMid + 1;
        }
        else
        {
            bFound = true;
            return nMid;
        }
    }
    if (nLow == nHigh)
    {
        int nCompare = CompareNodeMaterialID(pMaterial, m_lstMaterialsByID[nLow]);
        if (nCompare < 0)
            return nLow;
        if (nCompare > 0)
            return nLow + 1;
        bFound = true;
    }
    return nLow;
}

void CAurMaterialLibrary::Clear()
{
    while (m_lstMaterials.GetSize() > 0)
    {
        delete m_lstMaterials[m_lstMaterials.GetSize() - 1];
        m_lstMaterials.m_nCount--;
    }
    m_lstMaterialsByID.SetSize(0);
    m_lstCustomMaterials.SetSize(0);
}

// PC 0x005D8BC0
CNodeMaterial* CAurMaterialLibrary::Add(CNodeMaterial* pMaterial)
{
    int nIndex = 0;
    bool bFound = false;
    if (m_lstMaterials.m_nCount > 0)
    {
        nIndex = FindMaterial(pMaterial, bFound);
        if (bFound)
        {
            m_lstMaterials[nIndex]->m_nRefCount++;
            return m_lstMaterials[nIndex];
        }
    }
    CNodeMaterial* pNew = new CNodeMaterial;
    *pNew = *pMaterial;
    m_lstMaterials.Insert(pNew, nIndex);
    AddSortedByID(pNew);
    m_lstCustomMaterials.Add(pNew);
    pNew->m_nRefCount++;
    pNew->InitializeTextures();
    return pNew;
}
// PC 0x005D8CD0
CNodeMaterial* CAurMaterialLibrary::AddByID(CNodeMaterial* pMaterial, unsigned int nID)
{
    int nIndex = 0;
    bool bFound = false;
    bool bInMaterials = false;
    if (m_lstMaterialsByID.m_nCount > 0)
    {
        if (pMaterial == NULL)
        {
            CNodeMaterial* pSearch = new CNodeMaterial;
            pSearch->m_nMaterialID = nID;
            nIndex = FindMaterialByID(pSearch, bFound, bInMaterials);
            delete pSearch;
        }
        else
        {
            nIndex = FindMaterialByID(pMaterial, bFound, bInMaterials);
        }
    }
    if (bFound)
    {
        if (!bInMaterials)
        {
            m_lstMaterialsByID[nIndex]->m_nRefCount++;
            return m_lstMaterialsByID[nIndex];
        }
        m_lstMaterials[nIndex]->m_nRefCount++;
        return m_lstMaterials[nIndex];
    }
    else
    {
        CNodeMaterial* pNew;
        if (pMaterial != NULL)
        {
            pNew = new CNodeMaterial;
            *pNew = *pMaterial;
            pNew->m_nMaterialID = nID;
        }
        else
        {
            char sName[32];
            safesprintf(sName, sizeof(sName), "%d", nID);
            void* pResource = AurResGet(sName, ".mab", NULL, true);
            if (pResource == NULL)
                return NULL;
            unsigned char* pSize = AurResGetDataBytes(sizeof(unsigned int), pResource);
            if (pSize == NULL)
            {
                AurResFree(pResource, 0);
                return NULL;
            }
            unsigned long nSize = *(unsigned int*)pSize;
            AurResFreeDataBytes(pResource, pSize);
            unsigned char* pData = AurResGetDataBytes(nSize, pResource);
            if (pData == NULL)
            {
                AurResFree(pResource, 0);
                return NULL;
            }
            unsigned char* pBuffer = new unsigned char[nSize];
            memcpy(pBuffer, pData, nSize);
            AurResFreeDataBytes(pResource, pData);
            AurResFree(pResource, 0);
            if (nSize != sizeof(CNodeMaterial))
            {
                char sError[256];
                safesprintf(sError, sizeof(sError), "Bad binary material %s.mab.  Size is %d, but engine expects %d.",
                            sName, nSize, sizeof(CNodeMaterial));
                delete[] pBuffer;
                return NULL;
            }
            pNew = new CNodeMaterial;
            memcpy(pNew, pBuffer, sizeof(CNodeMaterial));
            delete[] pBuffer;
        }
        m_lstMaterialsByID.Insert(pNew, nIndex);
        AddSorted(pNew);
        m_lstCustomMaterials.Add(pNew);
        pNew->m_nRefCount = 1;
        pNew->InitializeTextures();
        return pNew;
    }
}

bool CAurMaterialLibrary::GetHighestUsedMaterialID(unsigned int& nID)
{
    int nCount = m_lstMaterialsByID.GetSize();
    if (nCount == 0)
        return false;
    nID = m_lstMaterialsByID[nCount - 1]->m_nMaterialID;
    return true;
}

// PC 0x005D8FF0
CNodeMaterial* CAurMaterialLibrary::AddNewMaterialToBinarize(CNodeMaterial* pMaterial)
{
    CNodeMaterial* pExisting = Exists(pMaterial);
    CNodeMaterial* pNew = 0;
    CNodeMaterial* pAdded = 0;
    if (pExisting == NULL)
    {
        pNew = new CNodeMaterial;
        *pNew = *pMaterial;
        if (GetLocalBinarizeID == 0)
        {
            unsigned int nID = m_lstMaterialsByID.GetSize();
            pNew->m_nMaterialID = nID;
            pAdded = AddByID(pNew, nID);
        }
        else
        {
            unsigned int nID = 0;
            char sMaterial[2048];
            sMaterial[0] = 0;
            pNew->Write(sMaterial);
            if (GetLocalBinarizeID(&nID, sMaterial))
            {
                pNew->m_nMaterialID = nID;
                pAdded = AddByID(pNew, nID);
            }
            else
            {
                delete pNew;
            }
        }
        delete pNew;
        pAdded->m_nRefCount = 2;
        pAdded->InitializeTextures();
        return pAdded;
    }
    pExisting->m_nRefCount++;
    return pExisting;
}

// PC 0x005D8880
void CAurMaterialLibrary::AddASCIIList()
{
    List<CNodeMaterial*>* pList = new List<CNodeMaterial*>;
    m_lstASCIILists.Add(pList);
}

// PC 0x005D8A00
void CAurMaterialLibrary::RemoveASCIIList()
{
    int nLast = m_lstASCIILists.GetSize();
    ClearTempASCIIMaterials();
    delete m_lstASCIILists[nLast - 1];
    m_lstASCIILists.DelIndex(nLast - 1);
}

// PC 0x005D8900
void CAurMaterialLibrary::ClearTempASCIIMaterials()
{
    List<CNodeMaterial*>* pList = m_lstASCIILists[m_lstASCIILists.GetSize() - 1];
    int i = pList->GetSize();
    while (i > 0)
    {
        delete (*pList)[--i];
    }
    pList->SetSize(0);
}

void CAurMaterialLibrary::AddTempASCIIMaterial(CNodeMaterial* pMaterial)
{
    if (pMaterial == NULL)
        return;
    CNodeMaterial* pNew = new CNodeMaterial;
    *pNew = *pMaterial;
    GetLocalMaterialList()->Add(pNew);
}

List<CNodeMaterial*>* CAurMaterialLibrary::GetLocalMaterialList()
{
    return m_lstASCIILists[m_lstASCIILists.GetSize() - 1];
}

// PC 0x005D8500
CNodeMaterial* CAurMaterialLibrary::Exists(CNodeMaterial* pMaterial)
{
    bool bFound = false;
    bool bInMaterials = false;
    if (m_lstMaterialsByID.GetSize() > 0 && pMaterial)
    {
        int nIndex = FindMaterialByID(pMaterial, bFound, bInMaterials);
        if (bFound)
            return !bInMaterials ? m_lstMaterialsByID[nIndex] : m_lstMaterials[nIndex];
    }
    return NULL;
}

// PC 0x005D9140
CNodeMaterial* CAurMaterialLibrary::GetLocalMaterial(unsigned int nID)
{
    List<CNodeMaterial*>* pList = m_lstASCIILists[m_lstASCIILists.GetSize() - 1];
    if (pList == NULL)
        return NULL;
    if ((unsigned int)pList->GetSize() <= nID)
    {
        char sError[512];
        safesprintf(sError, sizeof(sError), "Node %s references materialid %d, which was not found in the .mat file.",
                    g_ModelParsingFlags.m_sNodeName, nID);
        return NULL;
    }
    CNodeMaterial* pMaterial = (*pList)[nID];
    pMaterial->m_nMaterialID = AUR_MATERIAL_ID_NONE;
    if (!m_bBinarize)
        return Add(pMaterial);
    CNodeMaterial* pResult = AddNewMaterialToBinarize(pMaterial);
    m_lstBinarizeMaterials.AddUnique(pResult);
    return pResult;
}

// PC 0x005D8560
void CAurMaterialLibrary::Delete(CNodeMaterial* pMaterial)
{
    bool bFound = false;
    bool bInMaterials = false;
    if (pMaterial == NULL)
        return;
    int nIndex = FindMaterialByID(pMaterial, bFound, bInMaterials);
    if (!bFound)
        return;
    CNodeMaterial* pFound = !bInMaterials ? m_lstMaterialsByID[nIndex] : m_lstMaterials[nIndex];
    if (--pFound->m_nRefCount != 0)
        return;
    if (!bInMaterials)
    {
        m_lstMaterialsByID.DelIndex(nIndex);
        nIndex = FindMaterial(pFound, bFound);
        if (bFound)
            m_lstMaterials.DelIndex(nIndex);
    }
    else
    {
        m_lstMaterials.DelIndex(nIndex);
        REMOVE_MATERIAL(m_lstMaterialsByID, pFound);
    }
    REMOVE_MATERIAL(m_lstCustomMaterials, pFound);
    delete pFound;
}

void CAurMaterialLibrary::ResortCustomList()
{
    qsort(m_lstCustomMaterials.m_pList, m_lstCustomMaterials.GetSize(), sizeof(CNodeMaterial*),
          m_pfnCompare);
}

// PC 0x005D8A60
void CAurMaterialLibrary::AddSorted(CNodeMaterial* pMaterial)
{
    int nLow = 0;
    int nHigh = m_lstMaterials.GetSize() - 1;
    while (nLow < nHigh)
    {
        int nMid = (nLow + nHigh) >> 1;
        CNodeMaterial* pOther = m_lstMaterials[nMid];
        if (DefaultCompareNodeMaterial(pMaterial, pOther) < 0)
            nHigh = nMid - 1;
        else
            nLow = nMid + 1;
    }
    if (nLow == nHigh)
    {
        CNodeMaterial* pOther = m_lstMaterials[nLow];
        if (DefaultCompareNodeMaterial(pMaterial, pOther) < 0)
            m_lstMaterials.Insert(pMaterial, nLow);
        else
            m_lstMaterials.Insert(pMaterial, nLow + 1);
    }
    else
    {
        m_lstMaterials.Insert(pMaterial, nLow);
    }
}

// PC 0x005D8B00
void CAurMaterialLibrary::AddSortedByID(CNodeMaterial* pMaterial)
{
    int nLow = 0;
    int nHigh = m_lstMaterialsByID.GetSize() - 1;
    while (nLow < nHigh)
    {
        int nMid = (nLow + nHigh) >> 1;
        if (CompareNodeMaterialID(pMaterial, m_lstMaterialsByID[nMid]) < 0)
            nHigh = nMid - 1;
        else
            nLow = nMid + 1;
    }
    if (nLow == nHigh)
    {
        if (CompareNodeMaterialID(pMaterial, m_lstMaterialsByID[nLow]) < 0)
            m_lstMaterialsByID.Insert(pMaterial, nLow);
        else
            m_lstMaterialsByID.Insert(pMaterial, nLow + 1);
    }
    else
    {
        m_lstMaterialsByID.Insert(pMaterial, nLow);
    }
}

void CAurMaterialLibrary::OutputBinaryMaterials(const char* sDirectory, int nMaterial)
{
    switch (nMaterial)
    {
    case OUTPUT_NEW_MATERIALS:
        for (int i = m_nBinarizedMaterials; i < m_lstMaterialsByID.GetSize(); i++)
        {
            CNodeMaterial* pMaterial = m_lstMaterialsByID[i];
            char sFileName[256];
            safesprintf(sFileName, sizeof(sFileName), "%s%d.mab", sDirectory, pMaterial->m_nMaterialID);
            FILE* pFile = fopen(sFileName, "wb+");
            if (pFile != NULL)
            {
                pMaterial->ExportToBinary(pFile);
                fclose(pFile);
            }
        }
        break;
    case OUTPUT_CUSTOM_MATERIALS:
        for (int i = 0; i < m_lstCustomMaterials.GetSize(); i++)
        {
            CNodeMaterial* pMaterial = m_lstCustomMaterials[i];
            char sFileName[256];
            safesprintf(sFileName, sizeof(sFileName), "%s%d.mab", sDirectory, pMaterial->m_nMaterialID);
            FILE* pFile = fopen(sFileName, "wb+");
            if (pFile != NULL)
            {
                pMaterial->ExportToBinary(pFile);
                fclose(pFile);
            }
        }
        break;
    case OUTPUT_ALL_MATERIALS:
        for (int i = 0; i < m_lstMaterialsByID.GetSize(); i++)
        {
            CNodeMaterial* pMaterial = m_lstMaterialsByID[i];
            char sFileName[256];
            safesprintf(sFileName, sizeof(sFileName), "%s%d.mab", sDirectory, pMaterial->m_nMaterialID);
            FILE* pFile = fopen(sFileName, "wb+");
            if (pFile != NULL)
            {
                pMaterial->ExportToBinary(pFile);
                fclose(pFile);
            }
        }
        break;
    default:
    {
        CNodeMaterial* pMaterial = m_lstMaterialsByID[nMaterial];
        char sFileName[256];
        safesprintf(sFileName, sizeof(sFileName), "%s%d.mab", sDirectory, pMaterial->m_nMaterialID);
        FILE* pFile = fopen(sFileName, "wb+");
        if (pFile != NULL)
        {
            pMaterial->ExportToBinary(pFile);
            fclose(pFile);
        }
        break;
    }
    }
    m_nBinarizedMaterials = m_lstMaterialsByID.GetSize();
    m_lstCustomMaterials.SetSize(0);
}

void CAurMaterialLibrary::OutputGlobalRepositoryFile(const char* sFileName)
{
    TextDump(sFileName, 1);
}

bool CAurMaterialLibrary::TextDump(const char* sFileName, int nList)
{
    FILE* pFile = fopen(sFileName, "w");
    List<CNodeMaterial*>* pList;
    if (nList == 1)
        pList = &m_lstMaterialsByID;
    else if (nList == 2)
        pList = &m_lstCustomMaterials;
    else
        pList = &m_lstMaterials;
    if (pFile == NULL)
        return false;
    fprintf(pFile, "#MAXMAT  ASCII\n");
    fprintf(pFile, "beginmodelmat\n");
    for (int i = 0; i < pList->m_nCount; i++)
    {
        pList->m_pList[i]->Write(pFile);
    }
    fprintf(pFile, "donemodelmat\n");
    fclose(pFile);
    return true;
}

void CAurMaterialLibrary::LoadGlobalRepository(const char* sFileName)
{
    m_bLoadingGlobalRepository = true;
    Clear();
    m_bLoadingGlobalRepository = false;
    m_nBinarizedMaterials = m_lstMaterialsByID.GetSize();
}

void TestExport()
{
    g_pMaterialLibrary->OutputBinaryMaterials("c:\\test\\mat\\", OUTPUT_NEW_MATERIALS);
}

// PC 0x005D8690
CBaseMaterial* CAurMaterialLibrary::LoadLocalMaterial(char* sName)
{
    CNodeMaterial* pMaterial = 0;
    void* pResource = AurResGet(sName, ".mab", NULL, true);
    if (pResource == NULL)
        return LoadLocalASCIIMaterial(sName);
    unsigned char* pData = AurResGetDataBytes(sizeof(unsigned int), pResource);
    if (pData != NULL)
    {
        unsigned int nSize = *(unsigned int*)pData;
        AurResFreeDataBytes(pResource, pData);
        if (nSize != sizeof(CNodeMaterial))
        {
            char sError[256];
            safesprintf(sError, sizeof(sError), "Bad binary material %s.mab.  Size is %d, but engine expects size %d",
                        sName, nSize, sizeof(CNodeMaterial));
            AurResFree(pResource, 0);
            return NULL;
        }
        pData = AurResGetDataBytes(sizeof(CNodeMaterial), pResource);
    }
    if (pData == NULL)
    {
        AurResFree(pResource, 0);
        return NULL;
    }
    unsigned char* pBuffer = new unsigned char[sizeof(CNodeMaterial)];
    memcpy(pBuffer, pData, sizeof(CNodeMaterial));
    pMaterial = new CNodeMaterial;
    memcpy(pMaterial, pBuffer, sizeof(CNodeMaterial));
    delete[] pBuffer;
    AurResFreeDataBytes(pResource, pData);
    AurResFree(pResource, 0);
    pMaterial->InitializeTextures();
    return pMaterial;
}

// PC 0x005D8270
CNodeMaterial* CAurMaterialLibrary::LoadLocalASCIIMaterial(char* sName)
{
    void* pResource = AurResGet(sName, ".mat", NULL, true);
    if (pResource == NULL)
        return NULL;
    CNodeMaterial* pMaterial = new CNodeMaterial;
    for (;;)
    {
        char* pLine = AurResGetNextLine(pResource);
        if (pLine == NULL)
        {
            break;
        }
        while (*pLine == ' ' || *pLine == '\t')
        {
            ++pLine;
        }
        if (*pLine != 0 && *pLine != '#')
        {
            char* pEnd = pLine + strlen(pLine) - 1;
            for (; (ptrdiff_t)pEnd >= (ptrdiff_t)pLine; pEnd--)
            {
                if (*pEnd != '\n' && *pEnd != '\r' &&
                    *pEnd != '\t' && *pEnd != ' ')
                {
                    break;
                }
                *pEnd = 0;
            }
            pMaterial->ParseField(pLine);
        }
    }
    AurResFree(pResource, 0);
    pMaterial->InitializeTextures();
    return pMaterial;
}
