#include "resgff.h"
#include "../Math3D/math3d.h"
#include <stdio.h>
#include <string.h>
#include <errno.h>

class RenderSystem
{
public:
    static void Log(const char* szFormat, ...);
};

inline void ByteSwap(unsigned int* pValue)
{
}

inline void ByteSwap(unsigned __int64* pValue)
{
}

char* CResGFF::VERSION = "V3.2";

const int CResGFF::STRUCT_STARTSIZE = 110;
const int CResGFF::FIELD_STARTSIZE = 646;
const int CResGFF::LABEL_STARTSIZE = 98;
const int CResGFF::DATAFIELD_STARTSIZE = 1836;
const int CResGFF::DATALAYOUTFIELD_STARTSIZE = 4052;
const int CResGFF::DATALAYOUTLIST_STARTSIZE = 4052;


// PC 0x00650120
CResGFF::CResGFF()
{
    m_pHeader = NULL;
    m_pStructs = NULL;
    m_nStructsAlloc = 0;
    m_pFields = NULL;
    m_nFieldsAlloc = 0;
    m_pLabels = NULL;
    m_nLabelsAlloc = 0;
    m_pFieldData = NULL;
    m_nFieldDataAlloc = 0;
    m_pFieldIndices = NULL;
    m_nFieldIndicesAlloc = 0;
    m_nFieldIndicesLost = 0;
    m_pListIndices = NULL;
    m_nListIndicesAlloc = 0;
    m_nListIndicesLost = 0;
    m_cFlags = 0;
    m_bLoaded = 0;
    m_bInResource = 0;
    m_bDemanded = 0;
    m_nStructAllocInc = STRUCT_STARTSIZE;
    m_nFieldAllocInc = FIELD_STARTSIZE;
    m_nLabelAllocInc = LABEL_STARTSIZE;
    m_nFieldDataAllocInc = DATAFIELD_STARTSIZE;
    m_nFieldIndicesAllocInc = DATALAYOUTFIELD_STARTSIZE;
    m_nListIndicesAllocInc = DATALAYOUTLIST_STARTSIZE;
    memset(m_szFileType, 0, 4);
}

// PC 0x006501B0
CResGFF::CResGFF(unsigned short nResType, char* szFileType,
                 const CResRef& cResRef)
{
    m_nFieldIndicesAllocInc = DATALAYOUTFIELD_STARTSIZE;
    m_nListIndicesAllocInc = DATALAYOUTLIST_STARTSIZE;
    m_pHeader = NULL;
    m_pStructs = NULL;
    m_nStructsAlloc = 0;
    m_pFields = NULL;
    m_nFieldsAlloc = 0;
    m_pLabels = NULL;
    m_nLabelsAlloc = 0;
    m_pFieldData = NULL;
    m_nFieldDataAlloc = 0;
    m_pFieldIndices = NULL;
    m_nFieldIndicesAlloc = 0;
    m_nFieldIndicesLost = 0;
    m_pListIndices = NULL;
    m_nListIndicesAlloc = 0;
    m_nListIndicesLost = 0;
    m_nStructAllocInc = STRUCT_STARTSIZE;
    m_nFieldAllocInc = FIELD_STARTSIZE;
    m_nLabelAllocInc = LABEL_STARTSIZE;
    m_nFieldDataAllocInc = DATAFIELD_STARTSIZE;
    m_cFlags = 0;
    m_bLoaded = 0;
    m_bInResource = 0;
    m_bDemanded = 0;
    memset(m_szFileType, 0, 4);
    strncpy(m_szFileType, szFileType, 4);

    g_pExoResMan->SetResObject(cResRef, nResType, this);
    Demand();
    if (m_pResource == NULL)
    {
        g_pExoResMan->ReleaseResObject(this);
    }
    else
    {
        m_bDemanded = 1;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006502D0
int CResGFF::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return 0;
    }

    if (m_pHeader != NULL && !m_bInResource)
    {
        delete m_pListIndices;
        m_pListIndices = NULL;
        delete m_pFieldIndices;
        m_pFieldIndices = NULL;
        delete m_pFieldData;
        m_pFieldData = NULL;
        delete m_pLabels;
        m_pLabels = NULL;
        delete m_pFields;
        m_pFields = NULL;
        delete m_pStructs;
        m_pStructs = NULL;
        delete m_pHeader;
        m_pHeader = NULL;
    }

    unsigned char* pData = (unsigned char*)m_pResource;
    m_pHeader = (CResGFFHeader*)pData;
    if (m_pHeader->m_nFileType != ((((((unsigned char)m_szFileType[3] << 8) | (unsigned char)m_szFileType[2]) << 8 |
             (unsigned char)m_szFileType[1]) << 8) | (unsigned char)m_szFileType[0]))
    {
        m_pHeader = NULL;
        EXOWARNING(m_szFileType[0] != 0, "CResGFF::OnResourceServiced() File type not set before demanding GFF");
        EXOWARNING(m_szFileType[0] == 0, "CResGFF::OnResourceServiced() File type does not match");
        return 0;
    }
    if (m_pHeader->m_nVersion != ((((((unsigned char)VERSION[3] << 8) | (unsigned char)VERSION[2]) << 8 |
             (unsigned char)VERSION[1]) << 8) | (unsigned char)VERSION[0]))
    {
        m_pHeader = NULL;
        EXOWARNING(FALSE, "CResGFF::OnResourceServiced() GFF is invalid version");
        return 0;
    }

    if (m_pHeader->m_nStructCount != 0)
    {
        m_pStructs = (CResGFFStruct*)(pData + m_pHeader->m_nStructOffset);
    }
    if (m_pHeader->m_nFieldCount != 0)
    {
        m_pFields = (CResGFFField*)(pData + m_pHeader->m_nFieldOffset);
    }
    if (m_pHeader->m_nLabelCount != 0)
    {
        m_pLabels = (CResGFFLabel*)(pData + m_pHeader->m_nLabelOffset);
    }
    if (m_pHeader->m_nFieldDataCount != 0)
    {
        m_pFieldData = pData + m_pHeader->m_nFieldDataOffset;
    }
    if (m_pHeader->m_nFieldIndicesCount != 0)
    {
        m_pFieldIndices = pData + m_pHeader->m_nFieldIndicesOffset;
    }
    if (m_pHeader->m_nListIndicesCount != 0)
    {
        m_pListIndices = pData + m_pHeader->m_nListIndicesOffset;
    }

    m_bInResource = 1;
    m_bLoaded = 1;
    return 1;
}

// PC 0x00650480
int CResGFF::OnResourceFreed()
{
    m_bLoaded = 0;
    if (m_bInResource)
    {
        m_pListIndices = NULL;
        m_pFieldIndices = NULL;
        m_pFieldData = NULL;
        m_pLabels = NULL;
        m_pFields = NULL;
        m_pStructs = NULL;
        m_pHeader = NULL;
        m_bInResource = 0;
    }
    return 1;
}

// PC 0x006504C0
void CResGFF::ReleaseResource()
{
    if (m_bInResource)
    {
        if (m_bDemanded)
        {
            Release();
            g_pExoResMan->ReleaseResObject(this);
            m_bDemanded = 0;
        }
        m_bInResource = 0;
    }

    m_pHeader = NULL;
    m_pStructs = NULL;
    m_nStructsAlloc = 0;
    m_pFields = NULL;
    m_nFieldsAlloc = 0;
    m_pLabels = NULL;
    m_nLabelsAlloc = 0;
    m_pFieldData = NULL;
    m_nFieldDataAlloc = 0;
    m_pFieldIndices = NULL;
    m_nFieldIndicesAlloc = 0;
    m_nFieldIndicesLost = 0;
    m_pListIndices = NULL;
    m_nListIndicesAlloc = 0;
    m_nListIndicesLost = 0;
}

// PC 0x00650530
inline CResGFFField* CResGFF::GetField(CResGFFStruct* pStruct, unsigned int nIndex)
{
    if (pStruct != NULL)
    {
        CResGFFField* pFields = m_pFields;
        if (pFields != NULL)
        {
            if (nIndex < pStruct->m_nFieldCount)
            {
                if (pStruct->m_nFieldCount != 1)
                {
                    unsigned int nOffset =
                        pStruct->m_nDataOrDataOffset + 4 * nIndex;
                    unsigned char* pIndices = m_pFieldIndices;
                    if (pIndices != NULL &&
                        nOffset + 4 <= m_pHeader->m_nFieldIndicesCount)
                    {
                        unsigned int nCount = m_pHeader != NULL ? m_pHeader->m_nFieldCount : 0;
                        unsigned int nField = *(unsigned int*)(pIndices + nOffset);
                        if (nField < nCount)
                        {
                            return pFields + nField;
                        }
                    }
                    return NULL;
                }
                if (pStruct->m_nDataOrDataOffset <
                    m_pHeader->m_nFieldCount)
                {
                    return pFields + pStruct->m_nDataOrDataOffset;
                }
            }
        }
    }
    return NULL;
}

// PC 0x006505A0
CResGFFField* CResGFF::GetField(CResStruct* pStructure, unsigned int nIndex)
{
    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct != NULL)
    {
        CResGFFField* pFields = m_pFields;
        if (pFields != NULL)
        {
            unsigned int nCount = pStruct->m_nFieldCount;
            if (nIndex < nCount)
            {
                if (nCount == 1)
                {
                    unsigned int nData = pStruct->m_nDataOrDataOffset;
                    if (nData < m_pHeader->m_nFieldCount)
                    {
                        return pFields + nData;
                    }
                }
                else
                {
                    if (m_pFieldIndices != NULL &&
                        pStruct->m_nDataOrDataOffset + 4 * nIndex + 4 <=
                            m_pHeader->m_nFieldIndicesCount)
                    {
                        unsigned int nEntry = *
                            (unsigned int*)(m_pFieldIndices + 4 * nIndex +
                                             pStruct->m_nDataOrDataOffset);
                        if (nEntry < m_pHeader->m_nFieldCount)
                        {
                            return pFields + nEntry;
                        }
                    }
                }
            }
        }
    }
    return NULL;
}

// PC 0x00650630
unsigned char* CResGFF::GetDataField(CResGFFField* pField,
                                     unsigned int& nSize)
{
    if (pField == NULL)
    {
        return NULL;
    }
    if (m_pFieldData == NULL)
    {
        return NULL;
    }

    unsigned int nOffset = pField->m_nDataOrDataOffset;
    unsigned int nCount = m_pHeader->m_nFieldDataCount;
    if (nOffset < nCount)
    {
        nSize = nCount - nOffset;
        return m_pFieldData + pField->m_nDataOrDataOffset;
    }
    return NULL;
}

// PC 0x00650670
unsigned char* CResGFF::GetDataLayoutList(CResGFFField* pField,
                                          unsigned int& nSize)
{
    if (pField == NULL)
    {
        return NULL;
    }
    if (m_pListIndices == NULL)
    {
        return NULL;
    }

    unsigned int nOffset = pField->m_nDataOrDataOffset;
    unsigned int nCount = m_pHeader->m_nListIndicesCount;
    if (nOffset < nCount)
    {
        nSize = nCount - nOffset;
        return m_pListIndices + pField->m_nDataOrDataOffset;
    }
    return NULL;
}

// PC 0x006506B0
int CResGFF::InitializeForWriting()
{
    CResGFFHeader* pHeader = (CResGFFHeader*)new char[sizeof(CResGFFHeader)];
    pHeader->m_nStructOffset = 0;
    pHeader->m_nFieldOffset = 0;
    pHeader->m_nLabelOffset = 0;
    pHeader->m_nFieldDataOffset = 0;
    pHeader->m_nFieldIndicesOffset = 0;
    pHeader->m_nListIndicesOffset = 0;

    if (m_pHeader != NULL)
    {
        pHeader->m_nFileType = m_pHeader->m_nFileType;
        pHeader->m_nVersion = m_pHeader->m_nVersion;
        pHeader->m_nStructCount = m_pHeader->m_nStructCount;
        m_nStructsAlloc = m_nStructAllocInc + m_pHeader->m_nStructCount;
        pHeader->m_nFieldCount = m_pHeader->m_nFieldCount;
        m_nFieldsAlloc = m_nFieldAllocInc + m_pHeader->m_nFieldCount;
        pHeader->m_nLabelCount = m_pHeader->m_nLabelCount;
        m_nLabelsAlloc = m_nLabelAllocInc + m_pHeader->m_nLabelCount;
        pHeader->m_nFieldDataCount = m_pHeader->m_nFieldDataCount;
        m_nFieldDataAlloc = m_nFieldDataAllocInc + m_pHeader->m_nFieldDataCount;
        pHeader->m_nFieldIndicesCount = m_pHeader->m_nFieldIndicesCount;
        m_nFieldIndicesAlloc =
            m_nFieldIndicesAllocInc + m_pHeader->m_nFieldIndicesCount;
        pHeader->m_nListIndicesCount = m_pHeader->m_nListIndicesCount;
        m_nListIndicesAlloc =
            m_nListIndicesAllocInc + m_pHeader->m_nListIndicesCount;
    }
    else
    {
        pHeader->m_nFileType = 0;
        pHeader->m_nVersion = 0;
        pHeader->m_nStructCount = 0;
        m_nStructsAlloc = STRUCT_STARTSIZE;
        pHeader->m_nFieldCount = 0;
        m_nFieldsAlloc = FIELD_STARTSIZE;
        pHeader->m_nLabelCount = 0;
        m_nLabelsAlloc = LABEL_STARTSIZE;
        pHeader->m_nFieldDataCount = 0;
        m_nFieldDataAlloc = DATAFIELD_STARTSIZE;
        pHeader->m_nFieldIndicesCount = 0;
        m_nFieldIndicesAlloc = DATALAYOUTFIELD_STARTSIZE;
        pHeader->m_nListIndicesCount = 0;
        m_nListIndicesAlloc = DATALAYOUTLIST_STARTSIZE;
    }

    CResGFFStruct* pStructs = (CResGFFStruct*)new char[12 * m_nStructsAlloc];
    if (m_pStructs != NULL)
    {
        memcpy(pStructs, m_pStructs, 12 * pHeader->m_nStructCount); }

    CResGFFField* pFields = (CResGFFField*)new char[12 * m_nFieldsAlloc];
    if (m_pFields != NULL)
    {
        memcpy(pFields, m_pFields, 12 * pHeader->m_nFieldCount); }

    CResGFFLabel* pLabels = (CResGFFLabel*)new char[16 * m_nLabelsAlloc];
    if (m_pLabels != NULL)
    {
        memcpy(pLabels, m_pLabels, 16 * pHeader->m_nLabelCount); }

    unsigned char* pFieldData = new unsigned char[m_nFieldDataAlloc];
    if (m_pFieldData != NULL)
    {
        memcpy(pFieldData, m_pFieldData, pHeader->m_nFieldDataCount); }

    unsigned char* pFieldIndices = new unsigned char[m_nFieldIndicesAlloc];
    if (m_pFieldIndices != NULL)
    {
        memcpy(pFieldIndices, m_pFieldIndices, pHeader->m_nFieldIndicesCount); }

    unsigned char* pListIndices = new unsigned char[m_nListIndicesAlloc];
    if (m_pListIndices != NULL)
    {
        memcpy(pListIndices, m_pListIndices, pHeader->m_nListIndicesCount); }

    if (m_bInResource)
    {
        ReleaseResource();
    }
    else
    {
        delete m_pListIndices;
        delete m_pFieldIndices;
        delete m_pFieldData;
        delete m_pLabels;
        delete m_pFields;
        delete m_pStructs;
        delete m_pHeader;
    }

    m_pListIndices = pListIndices;
    m_pFieldIndices = pFieldIndices;
    m_pFieldData = pFieldData;
    m_pHeader = pHeader;
    m_pLabels = pLabels;
    m_pFields = pFields;
    m_pStructs = pStructs;
    return (int)pStructs;
}

//
//
//
// PC 0x00650960
int CResGFF::AddStruct(unsigned int nStructType)
{
    if (m_pHeader != NULL && m_pStructs != NULL)
    {
        unsigned int nIndex = m_pHeader->m_nStructCount;
        if (nIndex >= m_nStructsAlloc)
        {
            m_nStructsAlloc = m_nStructAllocInc + nIndex;
            m_nStructAllocInc = 2 * m_nStructAllocInc;
            CResGFFStruct* pNew =
                (CResGFFStruct*)new char[12 * m_nStructsAlloc];
            memcpy(pNew, m_pStructs, 12 * nIndex);
            delete m_pStructs;
            m_pStructs = pNew;
        }

        m_pHeader->m_nStructCount = nIndex + 1;
        m_pStructs[nIndex].m_nType = nStructType;
        m_pStructs[nIndex].m_nDataOrDataOffset = -1;
        m_pStructs[nIndex].m_nFieldCount = 0;
        return nIndex;
    }
    return -1;
}

// PC 0x00650A20
int CResGFF::AddLabel(char* szLabel)
{
    if (m_pHeader == NULL || m_pLabels == NULL)
    {
        return -1;
    }

    unsigned int nCount = m_pHeader->m_nLabelCount;
    char szName[16];
    memset(szName, 0, sizeof(szName));
    strncpy(szName, szLabel, 16);
    CResGFFLabel& label = *(CResGFFLabel*)szName;

    for (unsigned int i = nCount; i > 0; i--)
    {
        CResGFFLabel* pLabel = &m_pLabels[i - 1];
        if (label.m_anName[0] == pLabel->m_anName[0] &&
            label.m_anName[1] == pLabel->m_anName[1] &&
            label.m_anName[2] == pLabel->m_anName[2] &&
            label.m_anName[3] == pLabel->m_anName[3])
        {
            return i - 1;
        }
    }

    if (nCount >= m_nLabelsAlloc)
    {
        m_nLabelsAlloc = m_nLabelAllocInc + nCount;
        m_nLabelAllocInc = 2 * m_nLabelAllocInc;
        CResGFFLabel* pNew = (CResGFFLabel*)new char[16 * m_nLabelsAlloc];
        memcpy(pNew, m_pLabels, 16 * nCount);
        delete m_pLabels;
        m_pLabels = pNew;
    }

    m_pHeader->m_nLabelCount = nCount + 1;
    m_pLabels[nCount] = label;
    return nCount;
}

// PC 0x00650B80
unsigned char* CResGFF::AddDataField(unsigned int nOldOffset,
                                     unsigned int nOldSize,
                                     unsigned int nSize)
{
    if (m_pHeader != NULL && m_pFieldData != NULL)
    {
        unsigned int nOffset = m_pHeader->m_nFieldDataCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }

        unsigned int nEnd = nSize + nOffset;
        if (nEnd >= m_nFieldDataAlloc)
        {
            m_nFieldDataAlloc = m_nFieldDataAllocInc + nOffset + nSize;
            m_nFieldDataAllocInc = 2 * m_nFieldDataAllocInc;
            unsigned char* pNew = new unsigned char[m_nFieldDataAlloc];
            memcpy(pNew, m_pFieldData, m_pHeader->m_nFieldDataCount);
            delete m_pFieldData;
            m_pFieldData = pNew;
        }

        if (nOffset != nOldOffset)
        {
            memcpy(m_pFieldData + nOffset, m_pFieldData + nOldOffset,
                   nOldSize);
        }
        m_pHeader->m_nFieldDataCount = nEnd;
        return m_pFieldData + nOffset;
    }
    return NULL;
}

// PC 0x00650C50
unsigned char* CResGFF::AddDataLayoutField(unsigned int nOldOffset,
                                           unsigned int nOldSize,
                                           unsigned int nSize)
{
    if (m_pHeader != NULL && m_pFieldIndices != NULL)
    {
        unsigned int nOffset = m_pHeader->m_nFieldIndicesCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }

        unsigned int nEnd = nSize + nOffset;
        if (nEnd >= m_nFieldIndicesAlloc)
        {
            m_nFieldIndicesAlloc = m_nFieldIndicesAllocInc + nOffset + nSize;
            m_nFieldIndicesAllocInc = 2 * m_nFieldIndicesAllocInc;
            unsigned char* pNew = new unsigned char[m_nFieldIndicesAlloc];
            memcpy(pNew, m_pFieldIndices, m_pHeader->m_nFieldIndicesCount);
            delete m_pFieldIndices;
            m_pFieldIndices = pNew;
        }

        if (nOffset != nOldOffset)
        {
            memcpy(m_pFieldIndices + nOffset, m_pFieldIndices + nOldOffset,
                   nOldSize);
            m_nFieldIndicesLost += nOldSize;
        }
        m_pHeader->m_nFieldIndicesCount = nEnd;
        return m_pFieldIndices + nOffset;
    }
    return NULL;
}

// PC 0x00650D20
unsigned char* CResGFF::AddDataLayoutList(unsigned int nOldOffset,
                                          unsigned int nOldSize,
                                          unsigned int nSize)
{
    if (m_pHeader != NULL && m_pListIndices != NULL)
    {
        unsigned int nOffset = m_pHeader->m_nListIndicesCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }

        unsigned int nEnd = nSize + nOffset;
        if (nEnd >= m_nListIndicesAlloc)
        {
            m_nListIndicesAlloc = m_nListIndicesAllocInc + nOffset + nSize;
            m_nListIndicesAllocInc = 2 * m_nListIndicesAllocInc;
            unsigned char* pNew = new unsigned char[m_nListIndicesAlloc];
            memcpy(pNew, m_pListIndices, m_pHeader->m_nListIndicesCount);
            delete m_pListIndices;
            m_pListIndices = pNew;
        }

        if (nOffset != nOldOffset)
        {
            memcpy(m_pListIndices + nOffset, m_pListIndices + nOldOffset,
                   nOldSize);
            m_nListIndicesLost += nOldSize;
        }
        m_pHeader->m_nListIndicesCount = nEnd;
        return m_pListIndices + nOffset;
    }
    return NULL;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00650DF0
int CResGFF::GetFileData(char* szFileName)
{
    if (m_pHeader != NULL)
    {
        RenderSystem::Log("Scratch (%s) file header is bad\n", szFileName);
        return 4;
    }

    FILE* pFile = fopen(szFileName, "rb");
    if (pFile == NULL)
    {
        RenderSystem::Log("Scratch (%s) file is not opened(%i)\n", szFileName, errno);
        return 1;
    }

    fseek(pFile, 0, SEEK_END);
    int nSize = ftell(pFile);
    if (nSize == -1)
    {
        RenderSystem::Log("Scratch Save.sav file size is -1(%i)\n", errno);
        fclose(pFile);
        fopen(szFileName, "r+b");
        fseek(pFile, 0, SEEK_END);
        nSize = ftell(pFile);
        if (nSize == -1)
        {
            RenderSystem::Log("Scratch Save.sav file size is -1(%i) - 2\n", errno);
            return 1;
        }
    }

    unsigned char* pData = new unsigned char[nSize];
    fseek(pFile, 0, SEEK_SET);
    if (fread(pData, nSize, 1, pFile) != 1)
    {
        delete[] pData;
        fclose(pFile);
        return 2;
    }
    fclose(pFile);

    m_pHeader = (CResGFFHeader*)pData;
    if (m_pHeader->m_nVersion != ((unsigned char)VERSION[0] |
             ((unsigned char)VERSION[1] << 8) |
             ((unsigned char)VERSION[2] << 16) |
             ((unsigned char)VERSION[3] << 24)))
    {
        m_pHeader = NULL;
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CResGFF::GetFileData() GFF is invalid version");
        delete[] pData;
        return 4;
    }

    if (m_pHeader->m_nStructCount != 0)
    {
        m_pStructs = (CResGFFStruct*)(pData + m_pHeader->m_nStructOffset);
    }
    if (m_pHeader->m_nFieldCount != 0)
    {
        m_pFields = (CResGFFField*)(pData + m_pHeader->m_nFieldOffset);
    }
    if (m_pHeader->m_nLabelCount != 0)
    {
        m_pLabels = (CResGFFLabel*)(pData + m_pHeader->m_nLabelOffset);
    }
    if (m_pHeader->m_nFieldDataCount != 0)
    {
        m_pFieldData = pData + m_pHeader->m_nFieldDataOffset;
    }
    if (m_pHeader->m_nFieldIndicesCount != 0)
    {
        m_pFieldIndices = pData + m_pHeader->m_nFieldIndicesOffset;
    }
    if (m_pHeader->m_nListIndicesCount != 0)
    {
        m_pListIndices = pData + m_pHeader->m_nListIndicesOffset;
    }

    m_bInResource = 1;
    InitializeForWriting();
    delete[] pData;
    return 0;
}

// PC 0x00650FF0
unsigned int CResGFF::GetFieldCount(CResStruct* pStructure)
{
    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct == NULL)
    {
        return -1;
    }
    return pStruct->m_nFieldCount;
}

// PC 0x00651120
int CResGFF::GetTopLevelStruct(CResStruct* pStructure)
{
    if (pStructure == NULL)
    {
        return 0;
    }
    pStructure->m_nStructIndex = 0;
    return 1;
}

// PC 0x00651550
CResGFF::~CResGFF()
{
    if (!m_bInResource)
    {
        delete m_pListIndices;
        m_pListIndices = NULL;
        delete m_pFieldIndices;
        m_pFieldIndices = NULL;
        delete m_pFieldData;
        m_pFieldData = NULL;
        delete m_pLabels;
        m_pLabels = NULL;
        delete m_pFields;
        m_pFields = NULL;
        delete m_pStructs;
        m_pStructs = NULL;
        delete m_pHeader;
        m_pHeader = NULL;
    }
    else
    {
        ReleaseResource();
    }
}

// PC 0x00651610
unsigned int CResGFF::GetFieldByLabel(CResStruct* pStructure, char* szLabel)
{
    if (szLabel == NULL || m_pLabels == NULL)
    {
        return -1;
    }
    char szName[16];
    memset(szName, 0, sizeof(szName));
    strncpy(szName, szLabel, 16);
    CResGFFLabel& label = *(CResGFFLabel*)szName;

    CResGFFStruct* pStruct = GetStruct(pStructure);
    unsigned int nCount;
    if (pStruct == NULL)
    {
        nCount = -1;
    }
    else
    {
        nCount = pStruct->m_nFieldCount;
    }

    unsigned int i = 0;
    if (nCount > 0)
    {
        do
        {
            CResGFFField* pField = GetField(pStruct, i);
            if (pField == NULL)
            {
                break;
            }
            if (pField->m_nLabelIndex >= m_pHeader->m_nLabelCount)
            {
                break;
            }
            CResGFFLabel* pLabel = &m_pLabels[pField->m_nLabelIndex];
            if (label.m_anName[0] == pLabel->m_anName[0] &&
                label.m_anName[1] == pLabel->m_anName[1] &&
                label.m_anName[2] == pLabel->m_anName[2] &&
                label.m_anName[3] == pLabel->m_anName[3])
            {
                return i;
            }
            i++;
        } while (i < nCount);
    }
    return -1;
}

// PC 0x00651720
CResGFFField* CResGFF::AddField(CResStruct* pStructure, char* szLabel,
                                unsigned int nFieldType)
{
    if (szLabel == NULL)
    {
        return NULL;
    }

    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct == NULL)
    {
        return NULL;
    }

    unsigned int nField = m_pHeader->m_nFieldCount;
    if (nField >= m_nFieldsAlloc)
    {
        m_nFieldsAlloc = m_nFieldAllocInc + nField;
        m_nFieldAllocInc = 2 * m_nFieldAllocInc;
        CResGFFField* pNew = (CResGFFField*)new char[12 * m_nFieldsAlloc];
        memcpy(pNew, m_pFields, 12 * nField);
        delete m_pFields;
        m_pFields = pNew;
    }
    m_pHeader->m_nFieldCount = nField + 1;

    unsigned int nCount = pStruct->m_nFieldCount;
    if (nCount == 0)
    {
        pStruct->m_nDataOrDataOffset = nField;
    }
    else
    {
        unsigned char* pIndices;
        if (nCount == 1)
        {
            pIndices = AddDataLayoutField(0xFFFFFFFF, 0, 8);
            if (pIndices == NULL)
            {
                return NULL;
            }
            unsigned int* pFirst = (unsigned int*)pIndices;
            *pFirst = pStruct->m_nDataOrDataOffset;
        }
        else
        {
            pIndices = AddDataLayoutField(pStruct->m_nDataOrDataOffset,
                                          4 * nCount, 4 * nCount + 4);
            if (pIndices == NULL)
            {
                return NULL;
            }
        }
        unsigned int* pEntry = (unsigned int*)(pIndices + 4 * nCount);
        *pEntry = nField;
        pStruct->m_nDataOrDataOffset = pIndices - m_pFieldIndices;
    }
    pStruct->m_nFieldCount = nCount + 1;

    m_pFields[nField].m_nLabelIndex = AddLabel(szLabel);
    m_pFields[nField].m_nType = nFieldType;
    m_pFields[nField].m_nDataOrDataOffset = -1;
    return &m_pFields[nField];
}

// PC 0x00651870
int CResGFF::GetFieldType(CResStruct* pStructure, char* szLabel,
                          unsigned int nIndex)
{
    unsigned int nField;
    if (szLabel != NULL)
    {
        nField = GetFieldByLabel(pStructure, szLabel);
    }
    else
    {
        nField = nIndex;
    }

    CResGFFField* pField = GetField(pStructure, nField);
    if (pField == NULL)
    {
        return -1;
    }
    return pField->m_nType;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006518B0
int CResGFF::GetList(CResList* pList, CResStruct* pStructure, char* szLabel)
{
    if (pList == NULL)
    {
        return 0;
    }

    pList->m_nStructIndex = 0xFFFFFFFF;
    pList->m_nFieldIndex = 0xFFFFFFFF;
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    unsigned int nField = GetFieldByLabel(pStructure, szLabel);
    CResGFFField* pField = GetField(pStructure, nField);
    if (pField != NULL)
    {
        if (pField->m_nType == 15)
        {
            unsigned int nSize;
            if (GetDataLayoutList(pField, nSize) != NULL && nSize >= 4)
            {
                pList->m_nStructIndex = pStructure->m_nStructIndex;
                pList->m_nFieldIndex = nField;
                return 1;
            }
        }
        else
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00651030
unsigned int CResGFF::GetListCount(CResList* pList)
{
    unsigned int nSize;
    if (pList != NULL)
    {
        CResGFFField* pField = GetField((CResStruct*)pList, pList->m_nFieldIndex);
        if (pField != NULL)
        {
            if (pField->m_nType == 15)
            {
                unsigned int* pIndices =
                    (unsigned int*)GetDataLayoutList(pField, nSize);
                if (pIndices != NULL && nSize >= 4)
                {
                    return *pIndices;
                }
            }
            else
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
            }
        }
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
// PC 0x00651090
int CResGFF::GetListElement(CResStruct* pStructure, CResList* pList,
                            unsigned int nIndex)
{
    if (pStructure != NULL)
    {
        pStructure->m_nStructIndex = 0xFFFFFFFF;
        if (pList != NULL)
        {
            CResGFFField* pField = GetField((CResStruct*)pList, pList->m_nFieldIndex);
            if (pField != NULL)
            {
                if (pField->m_nType == 15)
                {
                    unsigned int nSize;
                    unsigned int* pIndices = (unsigned int*)GetDataLayoutList(pField, nSize);
                    if (pIndices != NULL && nSize >= 4 * nIndex + 8)
                    {
                        unsigned int nStruct = pIndices[nIndex + 1];
                        if (nIndex < *pIndices && nStruct < m_pHeader->m_nStructCount)
                        {
                            pStructure->m_nStructIndex = nStruct;
                            return 1;
                        }
                    }
                }
                else
                {
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
                }
            }
        }
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00651960
int CResGFF::GetStructFromStruct(CResStruct* pNewStruct, CResStruct* pParent,
                                 char* szLabel)
{
    if (pNewStruct == NULL)
    {
        return 0;
    }

    pNewStruct->m_nStructIndex = 0xFFFFFFFF;
    if (pParent != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pParent, szLabel);
        CResGFFField* pField = GetField(pParent, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 14)
            {
                pNewStruct->m_nStructIndex = pField->m_nDataOrDataOffset;
                return 1;
            }
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006519E0
unsigned char CResGFF::ReadFieldBYTE(CResStruct* pStructure, char* szLabel,
                                     int& bSuccess, unsigned char nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 0)
            {
                bSuccess = 1;
                return pField->m_nByte;
            }
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
        bSuccess = 0;
        return nDefault;
    }
    else
    {
        bSuccess = 0;
        return nDefault;
    }
}

//
//
//
//
//
//
//
//
// PC 0x00651A60
char CResGFF::ReadFieldCHAR(CResStruct* pStructure, char* szLabel,
                            int& bSuccess, char nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 1)
            {
                bSuccess = 1;
                return pField->m_cChar;
            }
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
        bSuccess = 0;
        return nDefault;
    }
    else
    {
        bSuccess = 0;
        return nDefault;
    }
}

//
//
//
//
//
//
//
//
// PC 0x00651AE0
unsigned short CResGFF::ReadFieldWORD(CResStruct* pStructure, char* szLabel,
                                      int& bSuccess, unsigned short nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 2)
            {
                bSuccess = 1;
                return pField->m_nWord;
            }
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
        bSuccess = 0;
        return nDefault;
    }
    else
    {
        bSuccess = 0;
        return nDefault;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00651B70
unsigned int CResGFF::ReadFieldDWORD(CResStruct* pStructure, char* szLabel,
                                      int& bSuccess, unsigned int nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 4)
            {
                bSuccess = 1;
                return pField->m_nDataOrDataOffset;
            }
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
        bSuccess = 0;
        return nDefault;
    }
    else
    {
        bSuccess = 0;
        return nDefault;
    }
}

//
//
//
//
//
//
//
//
// PC 0x00651BF0
int CResGFF::ReadFieldINT(CResStruct* pStructure, char* szLabel, int& bSuccess,
                          int nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 5)
            {
                bSuccess = 1;
                return pField->m_nDataOrDataOffset;
            }
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
        bSuccess = 0;
        return nDefault;
    }
    else
    {
        bSuccess = 0;
        return nDefault;
    }
}

//
//
//
// PC 0x00651C70
float CResGFF::ReadFieldFLOAT(CResStruct* pStructure, char* szLabel,
                              int& bSuccess, float fDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 8)
            {
                bSuccess = 1;
                union
                {
                    unsigned int nValue;
                    float fValue;
                } value;
                value.nValue = pField->m_nDataOrDataOffset;
                return value.fValue;
            }
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
        }
        bSuccess = 0;
        return fDefault;
    }
    else
    {
        bSuccess = 0;
        return fDefault;
    }
}

// PC 0x00651D00
unsigned __int64 CResGFF::ReadFieldDWORD64(CResStruct* pStructure,
                                           char* szLabel, int& bSuccess,
                                           unsigned __int64 nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 6)
            {
                unsigned int nSize;
                unsigned __int64* pData =
                    (unsigned __int64*)GetDataField(pField, nSize);
                if (pData != NULL && nSize >= 8)
                {
                    bSuccess = 1;
                    return *pData;
                }
                bSuccess = 0;
                return nDefault;
            }
            else
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL); } } bSuccess = 0; return nDefault; }
                        bSuccess = 0;
    return nDefault;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00651DB0
CResRef CResGFF::ReadFieldCResRef(CResStruct* pStructure, char* szLabel,
                                  int& bSuccess, const CResRef& cDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 11)
            {
                unsigned int nSize;
                unsigned char* pData = GetDataField(pField, nSize);
                if (pData != NULL && nSize >= 1)
                {
                    unsigned char nLength = *pData;
                    if (nSize < (unsigned int)nLength + 1)
                    {
                        bSuccess = 0;
                        return cDefault;
                    }
                    bSuccess = 1;
                    return CResRef(pData + 1, nLength);
                }
            }
            else
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL); } } bSuccess = 0; return cDefault; }
                        bSuccess = 0;
    return cDefault;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00651E90
CExoString CResGFF::ReadFieldCExoString(CResStruct* pStructure, char* szLabel,
                                        int& bSuccess,
                                        const CExoString& sDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 10)
            {
                unsigned int nSize;
                unsigned int* pData = (unsigned int*)GetDataField(pField, nSize);
                if (pData != NULL && nSize >= 4)
                {
                    unsigned int nLength = *pData;
                    if (nSize >= nLength + 4)
                    {
                        bSuccess = 1;
                        pData++;
                        return CExoString((char*)pData, nLength);
                    }
                    bSuccess = 0;
                    return sDefault;
                }
            }
            else
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL); } } bSuccess = 0; return sDefault; }
                        bSuccess = 0;
    return sDefault;
}

//
// PC 0x00651F80
CExoLocString CResGFF::ReadFieldCExoLocString(CResStruct* pStructure,
                                              char* szLabel, int& bSuccess,
                                              const CExoLocString& lsDefault)
{
    CExoLocString lsValue;

    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 18)
            {
                unsigned int nSize;
                unsigned int* pData = (unsigned int*)GetDataField(pField, nSize);
                if (pData != NULL && nSize >= 4)
                {
                    unsigned int nRemaining = *pData;
                    if (nSize >= nRemaining + 4)
                    {
                        pData++;
                        lsValue.m_dwStringRef = *pData;
                        pData++;
                        nRemaining -= 4;
                        if (lsValue.m_dwStringRef == 0xFFFFFFFF)
                        {
                            unsigned int nLength = *pData;
                            pData++;
                            nRemaining -= 4;
                            lsValue.m_sString = CExoString((char*)pData, nLength);
                            nRemaining -= nLength;
                        }
                        if (nRemaining != 0)
                        {
                            bSuccess = 0;
                            return lsDefault;
                        }
                        bSuccess = 1;
                        return lsValue;
                    }
                }
            }
            else
            {
                g_pExoBase->m_pExoDebug->Warning(__LINE__, __FILE__, NULL); } } bSuccess = 0; return lsDefault; }
                        bSuccess = 0;
    return lsDefault;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00652120
Quaternion CResGFF::ReadFieldQuaternion(CResStruct* pStructure, char* szLabel,
                                        int& bSuccess, const Quaternion& qDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 16)
            {
                unsigned int nSize;
                Quaternion* pData = (Quaternion*)GetDataField(pField, nSize);
                if (pData != NULL && nSize >= 16)
                {
                    bSuccess = 1;
                    return *pData;
                }
                bSuccess = 0;
                return qDefault;
            }
            else
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
            }
        }
        bSuccess = 0;
        return qDefault;
    }
    else
    {
        bSuccess = 0;
        return qDefault;
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00652220
Vector CResGFF::ReadFieldVector(CResStruct* pStructure, char* szLabel,
                                int& bSuccess, const Vector& vDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 17)
            {
                unsigned int nSize;
                Vector* pData = (Vector*)GetDataField(pField, nSize);
                if (pData != NULL && nSize >= 12)
                {
                    bSuccess = 1;
                    return *pData;
                }
                bSuccess = 0;
                return vDefault;
            }
            else
            {
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
            }
        }
        bSuccess = 0;
        return vDefault;
    }
    else
    {
        bSuccess = 0;
        return vDefault;
    }
}

//
//
//
//
// PC 0x00652300
void* CResGFF::ReadFieldVOID(CResStruct* pStructure, void* pBuffer,
                             unsigned int nSize, char* szLabel, int& bSuccess,
                             void* pDefault)
{
    if (pStructure != NULL && szLabel != NULL && pBuffer != NULL)
    {
        unsigned int nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL)
        {
            if (pField->m_nType == 13)
            {

        unsigned int nDataSize;
        unsigned int* pData = (unsigned int*)GetDataField(pField, nDataSize);
        if (pData != NULL && nDataSize >= 4)
        {
            unsigned int nLength = *pData;
            if (nDataSize < nLength + 4)
            {
                bSuccess = 0;
                return pDefault;
            }
            bSuccess = 1;
            if (nLength >= nSize)
            {
                nLength = nSize;
            }
            memcpy(pBuffer, pData + 1, nLength);
            return pBuffer;
        }
        bSuccess = 0;
        return pDefault;
    }
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, NULL);
}
bSuccess = 0;
return pDefault;
}
    bSuccess = 0;
    return pDefault;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x006523F0
int CResGFF::AddList(CResList* pList, CResStruct* pStructure, char* szLabel)
{
    if (pList == NULL)
    {
        return 0;
    }

    pList->m_nStructIndex = 0xFFFFFFFF;
    pList->m_nFieldIndex = 0xFFFFFFFF;
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 15);
    if (pField == NULL)
    {
        return 0;
    }

    unsigned char* pIndices =
        AddDataLayoutList(pField->m_nDataOrDataOffset, 0, 4);
    if (pIndices == NULL)
    {
        return 0;
    }

    pField->m_nDataOrDataOffset = pIndices - m_pListIndices;
    unsigned int* pCount = (unsigned int*)pIndices;
    *pCount = 0;
    pList->m_nStructIndex = pStructure->m_nStructIndex;
    pList->m_nFieldIndex = GetFieldByLabel(pStructure, szLabel);
    return 1;
}

// PC 0x00651140
int CResGFF::AddListElement(CResStruct* pStructure, CResList* pList,
                            unsigned int nStructType)
{
    if (pStructure == NULL)
    {
        return 0;
    }

    pStructure->m_nStructIndex = 0xFFFFFFFF;
    if (pList == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = GetField((CResStruct*)pList, pList->m_nFieldIndex);
    unsigned int nSize;
    unsigned int* pIndices;
    if (pField == NULL || pField->m_nType != 15 ||
        (pIndices = (unsigned int*)GetDataLayoutList(pField, nSize)) == NULL ||
        nSize < 4)
    {
        return 0;
    }

    unsigned int nCount = *pIndices;
    unsigned int nBytes = 4 * nCount + 4;
    if (nSize < nBytes)
    {
        return 0;
    }

    unsigned char* pNew = AddDataLayoutList(pField->m_nDataOrDataOffset,
                                            nBytes, 4 * nCount + 8);
    if (pNew == NULL)
    {
        return 0;
    }

    pField->m_nDataOrDataOffset = pNew - m_pListIndices;
    pStructure->m_nStructIndex = AddStruct(nStructType);
    if (pStructure->m_nStructIndex == -1)
    {
        return 0;
    }
    unsigned int* pListCount = (unsigned int*)pNew;
    *pListCount = nCount + 1;
    pListCount[nCount + 1] = pStructure->m_nStructIndex;
    return 1;
}

// PC 0x00652490
int CResGFF::AddStructToStruct(CResStruct* pNewStruct, CResStruct* pParent,
                               char* szLabel, unsigned int nStructType)
{
    if (pNewStruct == NULL)
    {
        return 0;
    }

    pNewStruct->m_nStructIndex = 0xFFFFFFFF;
    if (pParent == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pParent, szLabel, 14);
    if (pField == NULL)
    {
        return 0;
    }

    unsigned int nStruct = AddStruct(nStructType);
    if (nStruct == -1)
    {
        return 0;
    }
    pField->m_nDataOrDataOffset = nStruct;
    pNewStruct->m_nStructIndex = nStruct;
    return 1;
}

// PC 0x00651220
int CResGFF::CreateGFFFile(CResStruct* pStructure, const CExoString& sFileType)
{
    CExoString sGFFVersion(VERSION);

    if (pStructure == NULL)
    {
        return 0;
    }
    pStructure->m_nStructIndex = 0xFFFFFFFF;
    if ((unsigned int)sFileType.GetLength() >= 4 &&
        (unsigned int)sGFFVersion.GetLength() >= 4)
    {
        if (m_bInResource)
        {
            ReleaseResource();
        }
        InitializeForWriting();
        m_pHeader->m_nFileType =
            (unsigned char)sFileType[0] | ((unsigned char)sFileType[1] << 8) |
            ((unsigned char)sFileType[2] << 16) |
            ((unsigned char)sFileType[3] << 24);
        m_pHeader->m_nVersion = (unsigned char)sGFFVersion[0] |
                                ((unsigned char)sGFFVersion[1] << 8) |
                                ((unsigned char)sGFFVersion[2] << 16) |
                                ((unsigned char)sGFFVersion[3] << 24);
        pStructure->m_nStructIndex = AddStruct(-1);
        if (pStructure->m_nStructIndex == -1)
        {
            return 0;
        }
        return 1;
    }
    return 0;
}

// PC 0x006513B0
int CResGFF::WriteGFFData(CExoFile& file, unsigned int& nSize)
{
    if (m_pHeader == NULL)
    {
        return 0;
    }

    nSize = sizeof(CResGFFHeader);
    m_pHeader->m_nStructOffset = nSize;
    nSize = 12 * m_pHeader->m_nStructCount + nSize;
    m_pHeader->m_nFieldOffset = nSize;
    nSize = 12 * m_pHeader->m_nFieldCount + nSize;
    m_pHeader->m_nLabelOffset = nSize;
    nSize = 16 * m_pHeader->m_nLabelCount + nSize;
    m_pHeader->m_nFieldDataOffset = nSize;
    nSize = m_pHeader->m_nFieldDataCount + nSize;
    m_pHeader->m_nFieldIndicesOffset = nSize;
    nSize = m_pHeader->m_nFieldIndicesCount + nSize;
    m_pHeader->m_nListIndicesOffset = nSize;
    nSize += m_pHeader->m_nListIndicesCount;

    if (file.Write(m_pHeader, sizeof(CResGFFHeader), 1) !=
        sizeof(CResGFFHeader))
    {
        return 0;
    }

    unsigned int nStructBytes = 12 * m_pHeader->m_nStructCount;
    if (file.Write(m_pStructs, nStructBytes, 1) != nStructBytes)
    {
        return 0;
    }

    unsigned int nFieldBytes = 12 * m_pHeader->m_nFieldCount;
    if (file.Write(m_pFields, nFieldBytes, 1) != nFieldBytes)
    {
        return 0;
    }

    unsigned int nLabelBytes = 16 * m_pHeader->m_nLabelCount;
    if (file.Write(m_pLabels, nLabelBytes, 1) != nLabelBytes)
    {
        return 0;
    }

    unsigned int nFieldDataBytes = m_pHeader->m_nFieldDataCount;
    if (file.Write(m_pFieldData, nFieldDataBytes, 1) != nFieldDataBytes)
    {
        return 0;
    }

    unsigned int nFieldIndicesBytes = m_pHeader->m_nFieldIndicesCount;
    if (file.Write(m_pFieldIndices, nFieldIndicesBytes, 1) !=
        nFieldIndicesBytes)
    {
        return 0;
    }

    unsigned int nListIndicesBytes = m_pHeader->m_nListIndicesCount;
    return file.Write(m_pListIndices, nListIndicesBytes, 1) ==
           nListIndicesBytes;
}

// PC 0x00651520
int CResGFF::GetTotalSize()
{
    if (m_pHeader == NULL)
    {
        return 0;
    }
    return m_pHeader->m_nFieldIndicesCount + m_pHeader->m_nListIndicesCount +
           16 * m_pHeader->m_nLabelCount +
           12 * (m_pHeader->m_nStructCount + m_pHeader->m_nFieldCount) +
           m_pHeader->m_nFieldDataCount + sizeof(CResGFFHeader);
}

// PC 0x00652510
BOOL CResGFF::WriteFieldBYTE(CResStruct* pStructure, unsigned char nValue,
                             char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 0);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = nValue;
        return 1;
    }
    return 0;
}

// PC 0x00652560
BOOL CResGFF::WriteFieldCHAR(CResStruct* pStructure, char cValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 1);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = cValue;
        return 1;
    }
    return 0;
}

// PC 0x006525B0
BOOL CResGFF::WriteFieldWORD(CResStruct* pStructure, unsigned short wValue,
                             char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 2);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = wValue;
        return 1;
    }
    return 0;
}

// PC 0x00652600
BOOL CResGFF::WriteFieldDWORD(CResStruct* pStructure, unsigned int lValue,
                              char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 4);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = lValue;
        return 1;
    }
    return 0;
}

// PC 0x00652650
BOOL CResGFF::WriteFieldINT(CResStruct* pStructure, int nValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 5);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = nValue;
        return 1;
    }
    return 0;
}

// PC 0x006526A0
BOOL CResGFF::WriteFieldDWORD64(CResStruct* pStructure, unsigned __int64 nValue,
                                char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 6);
    if (pField == NULL)
    {
        return 0;
    }

    unsigned __int64* pData = (unsigned __int64*)AddDataField(0xFFFFFFFF, 0, 8);
    if (pData == NULL)
    {
        return 0;
    }

    pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pFieldData;
    *pData = nValue;
    return 1;
}

// PC 0x00652710
BOOL CResGFF::WriteFieldFLOAT(CResStruct* pStructure, float fValue,
                              char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 8);
    if (pField != NULL)
    {
        pField->m_fFloat = fValue;
        return 1;
    }
    return 0;
}

// PC 0x00652760
BOOL CResGFF::WriteFieldCResRef(CResStruct* pStructure, const CResRef& cValue,
                                char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 11);
    if (pField == NULL)
    {
        return 0;
    }

    unsigned char nLength = cValue.GetLength();
    unsigned int nRemaining = nLength;
    unsigned char* pData = AddDataField(-1, 0, nRemaining + 1);
    if (pData == NULL)
    {
        return 0;
    }
    pField->m_nDataOrDataOffset = pData - m_pFieldData;
    *pData = nLength;
    pData++;
    unsigned char* pSource = cValue.GetResRef();
    for (unsigned int i = 0; i < nRemaining; i++)
    {
        unsigned char c = pSource[i];
        if (c >= 'A' && c <= 'Z')
        {
            c += 32;
        }
        pData[i] = c;
    }
    return 1;
    return 0;
}

// PC 0x00652820
BOOL CResGFF::WriteFieldCExoString(CResStruct* pStructure,
                                   const CExoString& sValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 10);
    if (pField == NULL)
    {
        return 0;
    }

    unsigned int nLength = sValue.GetLength();
    unsigned int* pData = (unsigned int*)AddDataField(0xFFFFFFFF, 0,
                                                        nLength + 4);
    if (pData != NULL)
    {
        pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pFieldData;
        *pData = nLength;
        memcpy(pData + 1, sValue.CStr(), nLength);
        return 1;
    }
    return 0;
}

// PC 0x006528C0
BOOL CResGFF::WriteFieldCExoLocString(CResStruct* pStructure,
                                      const CExoLocString& lsValue,
                                      char* szLabel)
{
    int nLength = 0;
    CExoString sString;

    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bInResource)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = AddField(pStructure, szLabel, 18);
    if (pField == NULL)
    {
        return FALSE;
    }

    unsigned int nSize = 4;
    unsigned int dwStringRef = lsValue.m_dwStringRef;
    if (dwStringRef == 0xFFFFFFFF) { sString = lsValue.m_sString;
        nLength = sString.GetLength();
        nSize = nLength + 8;
    }
    unsigned int* pData = (unsigned int*)AddDataField(0xFFFFFFFF, 0, nSize + 4);
    if (pData == NULL)
    {
        return FALSE;
    }
    pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pFieldData;
    *pData = nSize;
    pData++;
    *pData = lsValue.m_dwStringRef;
    pData++;
    if (lsValue.m_dwStringRef == 0xFFFFFFFF)
    {
        *pData = nLength;
        pData++;
        memcpy(pData, sString.CStr(), nLength);
    }
    return TRUE;
}

//
// PC 0x00652B20
BOOL CResGFF::WriteFieldVOID(CResStruct* pStructure, const void* pData,
                             unsigned int nSize, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 13);
    if (pField == NULL)
    {
        return 0;
    }

    unsigned int* pDest = (unsigned int*)AddDataField(0xFFFFFFFF, 0,
                                                        nSize + 4);
    if (pDest != NULL)
    {
        pField->m_nDataOrDataOffset = (unsigned char*)pDest - m_pFieldData;
        *pDest = nSize;
        memcpy(pDest + 1, pData, nSize);
        return 1;
    }
    return 0;
}

// PC 0x00652A10
BOOL CResGFF::WriteFieldQuaternion(CResStruct* pStructure,
                                   const Quaternion& qValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 16);
    if (pField == NULL)
    {
        return 0;
    }

    Quaternion* pData = (Quaternion*)AddDataField(0xFFFFFFFF, 0, 16);
    if (pData != NULL)
    {
        Quaternion qTemp = qValue;
        pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pFieldData;
        *pData = qTemp;
        return 1;
    }
    return 0;
}

// PC 0x00652AA0
BOOL CResGFF::WriteFieldVector(CResStruct* pStructure, const Vector& vValue,
                               char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return 0;
    }

    if (m_bInResource)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 17);
    if (pField == NULL)
    {
        return 0;
    }

    Vector* pData = (Vector*)AddDataField(0xFFFFFFFF, 0, 12);
    if (pData != NULL)
    {
        Vector vTemp = vValue;
        pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pFieldData;
        *pData = vTemp;
        return 1;
    }
    return 0;
}

// PC 0x00652E70
int CResGFF::WriteGFFFile(const CExoString& sFileName, unsigned short nResType)
{
    CExoFile file(sFileName, nResType, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
    if (!file.FileOpened())
    {
        return 0;
    }

    Pack(0, 0);
    return WriteGFFData(file, (unsigned int&)nResType);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00652F20
int CResGFF::WriteGFFToPointer(void** ppData, int& nSize)
{
    if (m_pHeader == NULL)
    {
        return 0;
    }

    Pack(0, 0);

    nSize = sizeof(CResGFFHeader);
    m_pHeader->m_nStructOffset = sizeof(CResGFFHeader);
    nSize += 12 * m_pHeader->m_nStructCount;
    m_pHeader->m_nFieldOffset = nSize;
    nSize += 12 * m_pHeader->m_nFieldCount;
    m_pHeader->m_nLabelOffset = nSize;
    nSize += 16 * m_pHeader->m_nLabelCount;
    m_pHeader->m_nFieldDataOffset = nSize;
    nSize += m_pHeader->m_nFieldDataCount;
    m_pHeader->m_nFieldIndicesOffset = nSize;
    nSize += m_pHeader->m_nFieldIndicesCount;
    m_pHeader->m_nListIndicesOffset = nSize;
    nSize += m_pHeader->m_nListIndicesCount;

    unsigned char* pData = new unsigned char[nSize];
    if (pData == NULL)
    {
        return 0;
    }
    *ppData = pData;

    unsigned int nOffset = 0;
    unsigned int nBytes = sizeof(CResGFFHeader);
    memcpy(pData + nOffset, m_pHeader, nBytes);
    nOffset += nBytes;

    nBytes = 12 * m_pHeader->m_nStructCount;
    memcpy(pData + nOffset, m_pStructs, nBytes);
    nOffset += nBytes;

    nBytes = 12 * m_pHeader->m_nFieldCount;
    memcpy(pData + nOffset, m_pFields, nBytes);
    nOffset += nBytes;

    nBytes = 16 * m_pHeader->m_nLabelCount;
    memcpy(pData + nOffset, m_pLabels, nBytes);
    nOffset += nBytes;

    nBytes = m_pHeader->m_nFieldDataCount;
    memcpy(pData + nOffset, m_pFieldData, nBytes);
    nOffset += nBytes;

    nBytes = m_pHeader->m_nFieldIndicesCount;
    memcpy(pData + nOffset, m_pFieldIndices, nBytes);
    nOffset += nBytes;

    nBytes = m_pHeader->m_nListIndicesCount;
    memcpy(pData + nOffset, m_pListIndices, nBytes);
    nOffset += nBytes;

    EXOASSERT(nOffset == nSize);
    return 1;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00652BA0
void CResGFF::Pack(unsigned char nFlag, unsigned int nSize)
{
    if (m_nFieldIndicesLost == 0 && m_nListIndicesLost == 0)
    {
        return;
    }

    if (m_pHeader == NULL || m_pFieldIndices == NULL ||
        m_pListIndices == NULL || m_pStructs == NULL || m_pFields == NULL)
    {
        return;
    }

    if (m_nFieldIndicesLost + m_nListIndicesLost <= nSize)
    {
        return;
    }

    if (100 * (m_nFieldIndicesLost + m_nListIndicesLost) /
            (unsigned int)GetTotalSize() <= nFlag)
    {
        return;
    }

    if (m_nFieldIndicesLost > 0)
    {
        unsigned int nNewSize = m_pHeader->m_nFieldIndicesCount -
                                 m_nFieldIndicesLost;
        if (nNewSize != 0)
        {
            unsigned char* pNew = new unsigned char[nNewSize];
            unsigned int nNewOffset = 0;
            for (unsigned int i = 0; i < m_pHeader->m_nStructCount; i++)
            {
                if (m_pStructs[i].m_nFieldCount > 1)
                {
                    unsigned int nOffset = m_pStructs[i].m_nDataOrDataOffset;
                    if (nOffset < m_pHeader->m_nFieldIndicesCount &&
                        m_pHeader->m_nFieldIndicesCount - nOffset >=
                            4 * m_pStructs[i].m_nFieldCount)
                    {
                        memcpy(pNew + nNewOffset, m_pFieldIndices + nOffset,
                               4 * m_pStructs[i].m_nFieldCount);
                        m_pStructs[i].m_nDataOrDataOffset = nNewOffset;
                        nNewOffset += 4 * m_pStructs[i].m_nFieldCount;
                    }
                    else
                    {
                        m_pStructs[i].m_nDataOrDataOffset = -1;
                        m_pStructs[i].m_nFieldCount = 0;
                    }
                }
            }
            EXOWARNING(nNewOffset == m_pHeader->m_nFieldIndicesCount - m_nFieldIndicesLost, NULL);
            delete m_pFieldIndices;
            m_nFieldIndicesAlloc = m_pHeader->m_nFieldIndicesCount - m_nFieldIndicesLost;
            m_pFieldIndices = pNew;
            m_pHeader->m_nFieldIndicesCount = nNewOffset;
        }
        else
        {
            m_pHeader->m_nFieldIndicesCount = 0;
        }
        m_nFieldIndicesLost = 0;
    }

    if (m_nListIndicesLost > 0)
    {
        unsigned int nNewSize = m_pHeader->m_nListIndicesCount - m_nListIndicesLost;
        if (nNewSize != 0)
        {
            unsigned char* pNew = new unsigned char[nNewSize];
            unsigned int nNewOffset = 0;
            for (unsigned int i = 0; i < m_pHeader->m_nFieldCount; i++)
            {
                if (m_pFields[i].m_nType == 15)
                {
                    unsigned int nOffset = m_pFields[i].m_nDataOrDataOffset;
                    if (nOffset < m_pHeader->m_nListIndicesCount &&
                        m_pHeader->m_nListIndicesCount - nOffset >= 4)
                    {
                        unsigned int nListSize =
                            4 * *(unsigned int*)(m_pListIndices + nOffset);
                        if (m_pHeader->m_nListIndicesCount - nOffset >=
                            nListSize + 4)
                        {
                            memcpy(pNew + nNewOffset, m_pListIndices + nOffset,
                                   nListSize + 4);
                            m_pFields[i].m_nDataOrDataOffset = nNewOffset;
                            nNewOffset += nListSize + 4;
                            continue;
                        }
                    }
                    m_pFields[i].m_nDataOrDataOffset = -1;
                }
            }
            EXOWARNING(nNewOffset == m_pHeader->m_nListIndicesCount - m_nListIndicesLost, NULL);
            delete m_pListIndices;
            m_nListIndicesAlloc = m_pHeader->m_nListIndicesCount - m_nListIndicesLost;
            m_pListIndices = pNew;
            m_pHeader->m_nListIndicesCount = nNewOffset;
        }
        else
        {
            m_pHeader->m_nListIndicesCount = 0;
        }
        m_nListIndicesLost = 0;
    }
}
