#include <stdio.h>
#include <string.h>
#include "aurmaterial.h"

#define AUR_MATERIAL_ID_NONE 0xFFFFFFFF

inline int CompareMaterialID(unsigned int nFirst, unsigned int nSecond)
{
    if (nFirst == nSecond && nFirst == AUR_MATERIAL_ID_NONE)
        return 0;
    if (nFirst == AUR_MATERIAL_ID_NONE)
        return -1;
    if (nSecond == AUR_MATERIAL_ID_NONE)
        return 1;
    return nFirst - nSecond;
}

// TODO 0x005D7FC0 DefaultCompareNodeMaterial
// TODO 0x005D8270 CAurMaterialLibrary::LoadLocalASCIIMaterial
// PC 0x005D8390
int CAurMaterialLibrary::FindMaterial(CNodeMaterial* pMaterial, bool& bFound)
{
    int nLow = 0;
    int nHigh = m_lstMaterials.m_nCount - 1;
    int nMid = 0;
    while (nLow < nHigh)
    {
        nMid = (nLow + nHigh) >> 1;
        int nCompare = DefaultCompareNodeMaterial(pMaterial, m_lstMaterials[nMid]);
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
    nMid = nLow;
    if (nMid == nHigh)
    {
        int nCompare = DefaultCompareNodeMaterial(pMaterial, m_lstMaterials[nMid]);
        if (nCompare >= 0)
        {
            if (nCompare <= 0)
                bFound = true;
            else
                nMid++;
        }
    }
    return nMid;
}
// PC 0x005D8420
int CAurMaterialLibrary::FindMaterialByID(CNodeMaterial* pMaterial, bool& bFound, bool& bInMaterials)
{
    if (pMaterial == 0)
        return 0;
    if (pMaterial->m_nMaterialID == AUR_MATERIAL_ID_NONE)
    {
        bInMaterials = true;
        return FindMaterial(pMaterial, bFound);
    }
    bInMaterials = false;
    int nLow = 0;
    int nHigh = m_lstMaterialsByID.m_nCount - 1;
    int nMid = 0;
    while (nLow < nHigh)
    {
        nMid = (nLow + nHigh) >> 1;
        unsigned int nID = m_lstMaterialsByID[nMid]->m_nMaterialID;
        int nCompare;
        if (pMaterial->m_nMaterialID == AUR_MATERIAL_ID_NONE)
            nCompare = nID != AUR_MATERIAL_ID_NONE ? -1 : 0;
        else if (nID == AUR_MATERIAL_ID_NONE)
            nCompare = 1;
        else
            nCompare = pMaterial->m_nMaterialID - nID;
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
    nMid = nLow;
    if (nMid == nHigh)
    {
        unsigned int nID = m_lstMaterialsByID[nMid]->m_nMaterialID;
        int nCompare;
        if (pMaterial->m_nMaterialID == AUR_MATERIAL_ID_NONE)
            nCompare = nID != AUR_MATERIAL_ID_NONE ? -1 : 0;
        else if (nID == AUR_MATERIAL_ID_NONE)
            nCompare = 1;
        else
            nCompare = pMaterial->m_nMaterialID - nID;
        if (nCompare >= 0)
        {
            if (nCompare <= 0)
                bFound = true;
            else
                nMid++;
        }
    }
    return nMid;
}
// PC 0x005D8500
CNodeMaterial* CAurMaterialLibrary::Exists(CNodeMaterial* pMaterial)
{
    bool bFound = false;
    bool bInMaterials = false;
    if (m_lstMaterialsByID.m_nCount > 0 && pMaterial)
    {
        int nIndex = FindMaterialByID(pMaterial, bFound, bInMaterials);
        if (bFound)
            return bInMaterials ? m_lstMaterials[nIndex] : m_lstMaterialsByID[nIndex];
    }
    return 0;
}
// PC 0x005D8560
void CAurMaterialLibrary::Delete(CNodeMaterial* pMaterial)
{
    bool bFound = false;
    bool bInMaterials = false;
    if (pMaterial == 0)
        return;
    int nIndex = FindMaterialByID(pMaterial, bFound, bInMaterials);
    if (!bFound)
        return;
    CNodeMaterial* pFound = bInMaterials ? m_lstMaterials[nIndex] : m_lstMaterialsByID[nIndex];
    if (pFound->m_nRefCount-- != 1)
        return;
    int i;
    bool bRemoved;
    if (bInMaterials)
    {
        m_lstMaterials.DelIndex(nIndex);
        bRemoved = false;
        for (i = 0; !bRemoved && i < m_lstMaterialsByID.m_nCount; i++)
        {
            if (m_lstMaterialsByID[i] == pFound)
            {
                m_lstMaterialsByID.DelIndex(i);
                bRemoved = true;
            }
        }
    }
    else
    {
        m_lstMaterialsByID.DelIndex(nIndex);
        nIndex = FindMaterial(pFound, bFound);
        if (bFound)
            m_lstMaterials.DelIndex(nIndex);
    }
    bRemoved = false;
    for (i = 0; !bRemoved && i < m_lstCustomMaterials.m_nCount; i++)
    {
        if (m_lstCustomMaterials[i] == pFound)
        {
            m_lstCustomMaterials.DelIndex(i);
            bRemoved = true;
        }
    }
    delete pFound;
}
// TODO 0x005D8690 CAurMaterialLibrary::LoadLocalMaterial
// PC 0x005D8880
void CAurMaterialLibrary::AddASCIIList()
{
    List<CNodeMaterial*>* pList = new List<CNodeMaterial*>;
    m_lstASCIILists.Add(pList);
}
// PC 0x005D8900
void CAurMaterialLibrary::ClearTempASCIIMaterials()
{
    List<CNodeMaterial*>* pList = m_lstASCIILists[m_lstASCIILists.m_nCount - 1];
    for (int i = pList->m_nCount - 1; i >= 0; i--)
    {
        delete (*pList)[i];
    }
    pList->SetSize(0);
}
// PC 0x005D8A00
void CAurMaterialLibrary::RemoveASCIIList()
{
    int nLast = m_lstASCIILists.m_nCount;
    ClearTempASCIIMaterials();
    delete m_lstASCIILists[nLast - 1];
    m_lstASCIILists.DelIndex(nLast - 1);
}
// PC 0x005D8A60
void CAurMaterialLibrary::AddSorted(CNodeMaterial* pMaterial)
{
    int nHigh = m_lstMaterials.m_nCount - 1;
    int nLow = 0;
    while (nLow < nHigh)
    {
        int nMid = (nHigh + nLow) >> 1;
        if (DefaultCompareNodeMaterial(pMaterial, m_lstMaterials[nMid]) < 0)
            nHigh = nMid - 1;
        else
            nLow = nMid + 1;
    }
    if (nLow == nHigh && DefaultCompareNodeMaterial(pMaterial, m_lstMaterials[nLow]) >= 0)
        m_lstMaterials.Insert(pMaterial, nLow + 1);
    else
        m_lstMaterials.Insert(pMaterial, nLow);
}
// PC 0x005D8B00
void CAurMaterialLibrary::AddSortedByID(CNodeMaterial* pMaterial)
{
    int nHigh = m_lstMaterialsByID.m_nCount - 1;
    int nLow = 0;
    while (nLow < nHigh)
    {
        int nMid = (nHigh + nLow) >> 1;
        if (CompareMaterialID(pMaterial->m_nMaterialID, m_lstMaterialsByID[nMid]->m_nMaterialID) < 0)
            nHigh = nMid - 1;
        else
            nLow = nMid + 1;
    }
    if (nLow == nHigh &&
        CompareMaterialID(pMaterial->m_nMaterialID, m_lstMaterialsByID[nLow]->m_nMaterialID) >= 0)
        m_lstMaterialsByID.Insert(pMaterial, nLow + 1);
    else
        m_lstMaterialsByID.Insert(pMaterial, nLow);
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
