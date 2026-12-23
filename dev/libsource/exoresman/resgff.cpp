#include "resgff.h"
#include "math3d.h"
#include <stdio.h>
#include <string.h>

inline void ByteSwap(unsigned long* pValue)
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
// PC 0x00413F20 GOG 0x00413ED0 Xbox 0x0015B450
void CResGFF::Pack(unsigned char nFlag, unsigned long nSize)
{
    if (m_nDataLayoutFieldWasted == 0 && m_nDataLayoutListWasted == 0)
    {
        return;
    }

    if (m_pHeader == NULL || m_pDataLayoutField == NULL ||
        m_pDataLayoutList == NULL || m_pStruct == NULL || m_pField == NULL)
    {
        return;
    }

    if (m_nDataLayoutFieldWasted + m_nDataLayoutListWasted <= nSize)
    {
        return;
    }

    if (100 * (m_nDataLayoutFieldWasted + m_nDataLayoutListWasted) /
            GetTotalSize() <= nFlag)
    {
        return;
    }

    if (m_nDataLayoutFieldWasted > 0)
    {
        unsigned long nNewSize = m_pHeader->m_nDataLayoutFieldCount -
                                 m_nDataLayoutFieldWasted;
        if (nNewSize != 0)
        {
            unsigned char* pNew = new unsigned char[nNewSize];
            unsigned long nNewOffset = 0;
            for (unsigned long i = 0; i < m_pHeader->m_nStructCount; i++)
            {
                if (m_pStruct[i].m_nFieldCount > 1)
                {
                    unsigned long nOffset = m_pStruct[i].m_nDataOrDataOffset;
                    if (nOffset < m_pHeader->m_nDataLayoutFieldCount &&
                        m_pHeader->m_nDataLayoutFieldCount - nOffset >=
                            4 * m_pStruct[i].m_nFieldCount)
                    {
                        memcpy(pNew + nNewOffset, m_pDataLayoutField + nOffset,
                               4 * m_pStruct[i].m_nFieldCount);
                        m_pStruct[i].m_nDataOrDataOffset = nNewOffset;
                        nNewOffset += 4 * m_pStruct[i].m_nFieldCount;
                    }
                    else
                    {
                        m_pStruct[i].m_nDataOrDataOffset = -1;
                        m_pStruct[i].m_nFieldCount = 0;
                    }
                }
            }
            delete m_pDataLayoutField;
            m_pDataLayoutField = pNew;
            m_pHeader->m_nDataLayoutFieldCount = nNewOffset;
        }
        else
        {
            m_pHeader->m_nDataLayoutFieldCount = 0;
        }
        m_nDataLayoutFieldWasted = 0;
    }

    if (m_nDataLayoutListWasted > 0)
    {
        unsigned long nNewSize = m_pHeader->m_nDataLayoutListCount -
                                 m_nDataLayoutListWasted;
        if (nNewSize != 0)
        {
            unsigned char* pNew = new unsigned char[nNewSize];
            unsigned long nNewOffset = 0;
            for (unsigned long i = 0; i < m_pHeader->m_nFieldCount; i++)
            {
                if (m_pField[i].m_nType == GFF_FIELD_TYPE_LIST)
                {
                    unsigned long nOffset = m_pField[i].m_nDataOrDataOffset;
                    if (nOffset < m_pHeader->m_nDataLayoutListCount &&
                        m_pHeader->m_nDataLayoutListCount - nOffset >= 4)
                    {
                        unsigned long nListSize =
                            4 * *(unsigned long*)(m_pDataLayoutList + nOffset);
                        if (m_pHeader->m_nDataLayoutListCount - nOffset >=
                            nListSize + 4)
                        {
                            memcpy(pNew + nNewOffset, m_pDataLayoutList + nOffset,
                                   nListSize + 4);
                            m_pField[i].m_nDataOrDataOffset = nNewOffset;
                            nNewOffset += nListSize + 4;
                            continue;
                        }
                    }
                    m_pField[i].m_nDataOrDataOffset = -1;
                }
            }
            delete m_pDataLayoutList;
            m_pDataLayoutList = pNew;
            m_pHeader->m_nDataLayoutListCount = nNewOffset;
        }
        else
        {
            m_pHeader->m_nDataLayoutListCount = 0;
        }
        m_nDataLayoutListWasted = 0;
    }
}
// PC 0x00411710 GOG 0x004116C0 Xbox 0x00158D30
CResGFF::CResGFF()
{
    m_pHeader = NULL;
    m_pStruct = NULL;
    m_nStructAllocated = 0;
    m_pField = NULL;
    m_nFieldAllocated = 0;
    m_pLabel = NULL;
    m_nLabelAllocated = 0;
    m_pDataField = NULL;
    m_nDataFieldAllocated = 0;
    m_pDataLayoutField = NULL;
    m_nDataLayoutFieldAllocated = 0;
    m_nDataLayoutFieldWasted = 0;
    m_pDataLayoutList = NULL;
    m_nDataLayoutListAllocated = 0;
    m_nDataLayoutListWasted = 0;
    m_cFlags = 0;
    m_bLoaded = FALSE;
    m_bResourceLoaded = FALSE;
    m_bSelfDemanded = FALSE;
    m_nStructAllocInc = STRUCT_STARTSIZE;
    m_nFieldAllocInc = FIELD_STARTSIZE;
    m_nLabelAllocInc = LABEL_STARTSIZE;
    m_nDataFieldAllocInc = DATAFIELD_STARTSIZE;
    m_nDataLayoutFieldAllocInc = DATALAYOUTFIELD_STARTSIZE;
    m_nDataLayoutListAllocInc = DATALAYOUTLIST_STARTSIZE;
    memset(m_szFileType, 0, 4);
}
// PC 0x004117A0 GOG 0x00411750 Xbox 0x00158DC0
CResGFF::CResGFF(RESTYPE nResType, char* szFileType,
                 const CResRef& cResRef)
{
    m_nDataLayoutFieldAllocInc = DATALAYOUTFIELD_STARTSIZE;
    m_nDataLayoutListAllocInc = DATALAYOUTLIST_STARTSIZE;
    m_pHeader = NULL;
    m_pStruct = NULL;
    m_nStructAllocated = 0;
    m_pField = NULL;
    m_nFieldAllocated = 0;
    m_pLabel = NULL;
    m_nLabelAllocated = 0;
    m_pDataField = NULL;
    m_nDataFieldAllocated = 0;
    m_pDataLayoutField = NULL;
    m_nDataLayoutFieldAllocated = 0;
    m_nDataLayoutFieldWasted = 0;
    m_pDataLayoutList = NULL;
    m_nDataLayoutListAllocated = 0;
    m_nDataLayoutListWasted = 0;
    m_nStructAllocInc = STRUCT_STARTSIZE;
    m_nFieldAllocInc = FIELD_STARTSIZE;
    m_nLabelAllocInc = LABEL_STARTSIZE;
    m_nDataFieldAllocInc = DATAFIELD_STARTSIZE;
    m_cFlags = 0;
    m_bLoaded = FALSE;
    m_bResourceLoaded = FALSE;
    m_bSelfDemanded = FALSE;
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
        m_bSelfDemanded = TRUE;
    }
}
// PC 0x004118B0 GOG 0x00411860 Xbox 0x00158EA0
BOOL CResGFF::OnResourceServiced()
{
    if (m_pResource == NULL)
    {
        return FALSE;
    }

    if (m_pHeader != NULL && !m_bResourceLoaded)
    {
        delete m_pDataLayoutList;
        m_pDataLayoutList = NULL;
        delete m_pDataLayoutField;
        m_pDataLayoutField = NULL;
        delete m_pDataField;
        m_pDataField = NULL;
        delete m_pLabel;
        m_pLabel = NULL;
        delete m_pField;
        m_pField = NULL;
        delete m_pStruct;
        m_pStruct = NULL;
        delete m_pHeader;
        m_pHeader = NULL;
    }

    unsigned char* pData = (unsigned char*)m_pResource;
    m_pHeader = (CResGFFHeader*)pData;
    if (m_pHeader->m_nFileType != ((unsigned char)m_szFileType[0] |
             ((unsigned char)m_szFileType[1] << 8) |
             ((unsigned char)m_szFileType[2] << 16) |
             ((unsigned char)m_szFileType[3] << 24)))
    {
        m_pHeader = NULL;
        return FALSE;
    }
    if (m_pHeader->m_nFileVersion != ((unsigned char)VERSION[0] |
             ((unsigned char)VERSION[1] << 8) |
             ((unsigned char)VERSION[2] << 16) |
             ((unsigned char)VERSION[3] << 24)))
    {
        m_pHeader = NULL;
        return FALSE;
    }

    if (m_pHeader->m_nStructCount != 0)
    {
        m_pStruct = (CResGFFStruct*)(pData + m_pHeader->m_nStructOffset);
    }
    if (m_pHeader->m_nFieldCount != 0)
    {
        m_pField = (CResGFFField*)(pData + m_pHeader->m_nFieldOffset);
    }
    if (m_pHeader->m_nLabelCount != 0)
    {
        m_pLabel = (CResGFFLabel*)(pData + m_pHeader->m_nLabelOffset);
    }
    if (m_pHeader->m_nDataFieldCount != 0)
    {
        m_pDataField = pData + m_pHeader->m_nDataFieldOffset;
    }
    if (m_pHeader->m_nDataLayoutFieldCount != 0)
    {
        m_pDataLayoutField = pData + m_pHeader->m_nDataLayoutFieldOffset;
    }
    if (m_pHeader->m_nDataLayoutListCount != 0)
    {
        m_pDataLayoutList = pData + m_pHeader->m_nDataLayoutListOffset;
    }

    m_bResourceLoaded = TRUE;
    m_bLoaded = TRUE;
    return TRUE;
}
// PC 0x004119F0 GOG 0x004119A0 Xbox 0x00158FE0
BOOL CResGFF::OnResourceFreed()
{
    m_bLoaded = FALSE;
    if (m_bResourceLoaded)
    {
        m_pDataLayoutList = NULL;
        m_pDataLayoutField = NULL;
        m_pDataField = NULL;
        m_pLabel = NULL;
        m_pField = NULL;
        m_pStruct = NULL;
        m_pHeader = NULL;
        m_bResourceLoaded = FALSE;
    }
    return TRUE;
}
// PC 0x00411A30 GOG 0x004119E0 Xbox 0x00159020
void CResGFF::ReleaseResource()
{
    if (m_bResourceLoaded)
    {
        if (m_bSelfDemanded)
        {
            Release();
            g_pExoResMan->ReleaseResObject(this);
            m_bSelfDemanded = FALSE;
        }
        m_bResourceLoaded = FALSE;
    }

    m_pHeader = NULL;
    m_pStruct = NULL;
    m_nStructAllocated = 0;
    m_pField = NULL;
    m_nFieldAllocated = 0;
    m_pLabel = NULL;
    m_nLabelAllocated = 0;
    m_pDataField = NULL;
    m_nDataFieldAllocated = 0;
    m_pDataLayoutField = NULL;
    m_nDataLayoutFieldAllocated = 0;
    m_nDataLayoutFieldWasted = 0;
    m_pDataLayoutList = NULL;
    m_nDataLayoutListAllocated = 0;
    m_nDataLayoutListWasted = 0;
}

// Dead code: not in the PC executable
unsigned long CResGFF::ByteSwap(unsigned long nValue)  // Xbox 0x0031AA90
{
    ::ByteSwap(&nValue);
    return nValue;
}

// Dead code: not in the PC executable
unsigned __int64 CResGFF::ByteSwap64(unsigned __int64 nValue)
{
    ::ByteSwap(&nValue);
    return nValue;
}

// Dead code: not in the PC executable
unsigned long CResGFF::GetFieldCount(CResGFFStruct* pStruct)
{
    if (pStruct == NULL)
    {
        return 0xFFFFFFFF;
    }

    unsigned long nCount = pStruct->m_nFieldCount;
    ::ByteSwap(&nCount);
    return nCount;
}
// PC 0x00411AA0 GOG 0x00411A50 Xbox 0x00159090
inline CResGFFField* CResGFF::GetField(CResGFFStruct* pStruct, unsigned long nIndex)
{
    if (pStruct != NULL)
    {
        CResGFFField* pFields = m_pField;
        if (pFields != NULL)
        {
            if (nIndex < pStruct->m_nFieldCount)
            {
                if (pStruct->m_nFieldCount != 1)
                {
                    unsigned long nOffset =
                        pStruct->m_nDataOrDataOffset + 4 * nIndex;
                    unsigned char* pIndices = m_pDataLayoutField;
                    if (pIndices != NULL &&
                        nOffset + 4 <= m_pHeader->m_nDataLayoutFieldCount)
                    {
                        unsigned long* pEntry =
                            (unsigned long*)(pIndices + nOffset);
                        return pFields + *pEntry;
                    }
                }
                else
                {
                    if (pStruct->m_nDataOrDataOffset <
                        m_pHeader->m_nFieldCount)
                    {
                        return pFields + pStruct->m_nDataOrDataOffset;
                    }
                }
            }
        }
    }
    return NULL;
}

// Dead code: not in the PC executable
CResGFFStruct* CResGFF::GetStruct(CResStruct* pStructure)
{
    if (pStructure != NULL && m_pHeader != NULL && m_pStruct != NULL &&
        pStructure->m_nStructIndex < m_pHeader->m_nStructCount)
    {
        return &m_pStruct[pStructure->m_nStructIndex];
    }
    return NULL;
}
// PC 0x00411B00 GOG 0x00411AB0 Xbox 0x001590F0
CResGFFField* CResGFF::GetField(CResStruct* pStructure, unsigned long nIndex)
{
    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct != NULL)
    {
        CResGFFField* pFields = m_pField;
        if (pFields != NULL)
        {
            unsigned long nCount = pStruct->m_nFieldCount;
            if (nIndex < nCount)
            {
                if (nCount == 1)
                {
                    unsigned long nData = pStruct->m_nDataOrDataOffset;
                    if (nData < m_pHeader->m_nFieldCount)
                    {
                        return pFields + nData;
                    }
                }
                else
                {
                    if (m_pDataLayoutField != NULL &&
                        pStruct->m_nDataOrDataOffset + 4 * nIndex + 4 <=
                            m_pHeader->m_nDataLayoutFieldCount)
                    {
                        unsigned long* pEntry =
                            (unsigned long*)(m_pDataLayoutField + 4 * nIndex +
                                             pStruct->m_nDataOrDataOffset);
                        return pFields + *pEntry;
                    }
                }
            }
        }
    }
    return NULL;
}

// Dead code: not in the PC executable
CResGFFLabel* CResGFF::GetLabel(CResStruct* pStructure, unsigned long nIndex)
{
    CResGFFField* pField = GetField(pStructure, nIndex);
    if (pField == NULL || m_pLabel == NULL)
    {
        return NULL;
    }
    if (pField->m_nLabelIndex >= m_pHeader->m_nLabelCount)
    {
        return NULL;
    }
    return &m_pLabel[pField->m_nLabelIndex];
}
// PC 0x00411B90 GOG 0x00411B40 Xbox 0x00159180
unsigned char* CResGFF::GetDataField(CResGFFField* pField,
                                     unsigned long& nSize)
{
    if (pField == NULL)
    {
        return NULL;
    }
    if (m_pDataField == NULL)
    {
        return NULL;
    }

    unsigned long nOffset = pField->m_nDataOrDataOffset;
    unsigned long nCount = m_pHeader->m_nDataFieldCount;
    if (nOffset < nCount)
    {
        nSize = nCount - nOffset;
        return m_pDataField + pField->m_nDataOrDataOffset;
    }
    return NULL;
}

// Dead code: not in the PC executable
unsigned char* CResGFF::GetDataLayoutField(CResGFFField* pField, unsigned long& nSize)
{
    if (pField == NULL)
    {
        return NULL;
    }
    if (m_pDataLayoutField == NULL)
    {
        return NULL;
    }

    unsigned long nOffset = pField->m_nDataOrDataOffset;
    unsigned long nCount = m_pHeader->m_nDataLayoutFieldCount;
    if (nOffset < nCount)
    {
        nSize = nCount - nOffset;
        return m_pDataLayoutField + pField->m_nDataOrDataOffset;
    }
    return NULL;
}
// PC 0x00411BD0 GOG 0x00411B80 Xbox 0x001591C0
unsigned char* CResGFF::GetDataLayoutList(CResGFFField* pField,
                                          unsigned long& nSize)
{
    if (pField == NULL)
    {
        return NULL;
    }
    if (m_pDataLayoutList == NULL)
    {
        return NULL;
    }

    unsigned long nOffset = pField->m_nDataOrDataOffset;
    unsigned long nCount = m_pHeader->m_nDataLayoutListCount;
    if (nOffset < nCount)
    {
        nSize = nCount - nOffset;
        return m_pDataLayoutList + pField->m_nDataOrDataOffset;
    }
    return NULL;
}

// Dead code: not in the PC executable
BOOL CResGFF::IsDataInPlace(unsigned long nType)
{
    switch (nType)
    {
    case 6:
    case 7:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 15:
        return FALSE;
    }
    return TRUE;
}
// PC 0x00411C10 GOG 0x00411BC0 Xbox 0x00159200
int CResGFF::InitializeForWriting()
{
    CResGFFHeader* pHeader = (CResGFFHeader*)new char[sizeof(CResGFFHeader)];
    pHeader->m_nStructOffset = 0;
    pHeader->m_nFieldOffset = 0;
    pHeader->m_nLabelOffset = 0;
    pHeader->m_nDataFieldOffset = 0;
    pHeader->m_nDataLayoutFieldOffset = 0;
    pHeader->m_nDataLayoutListOffset = 0;

    if (m_pHeader != NULL)
    {
        pHeader->m_nFileType = m_pHeader->m_nFileType;
        pHeader->m_nFileVersion = m_pHeader->m_nFileVersion;
        pHeader->m_nStructCount = m_pHeader->m_nStructCount;
        m_nStructAllocated = m_nStructAllocInc + m_pHeader->m_nStructCount;
        pHeader->m_nFieldCount = m_pHeader->m_nFieldCount;
        m_nFieldAllocated = m_nFieldAllocInc + m_pHeader->m_nFieldCount;
        pHeader->m_nLabelCount = m_pHeader->m_nLabelCount;
        m_nLabelAllocated = m_nLabelAllocInc + m_pHeader->m_nLabelCount;
        pHeader->m_nDataFieldCount = m_pHeader->m_nDataFieldCount;
        m_nDataFieldAllocated = m_nDataFieldAllocInc + m_pHeader->m_nDataFieldCount;
        pHeader->m_nDataLayoutFieldCount = m_pHeader->m_nDataLayoutFieldCount;
        m_nDataLayoutFieldAllocated =
            m_nDataLayoutFieldAllocInc + m_pHeader->m_nDataLayoutFieldCount;
        pHeader->m_nDataLayoutListCount = m_pHeader->m_nDataLayoutListCount;
        m_nDataLayoutListAllocated =
            m_nDataLayoutListAllocInc + m_pHeader->m_nDataLayoutListCount;
    }
    else
    {
        pHeader->m_nFileType = 0;
        pHeader->m_nFileVersion = 0;
        pHeader->m_nStructCount = 0;
        m_nStructAllocated = STRUCT_STARTSIZE;
        pHeader->m_nFieldCount = 0;
        m_nFieldAllocated = FIELD_STARTSIZE;
        pHeader->m_nLabelCount = 0;
        m_nLabelAllocated = LABEL_STARTSIZE;
        pHeader->m_nDataFieldCount = 0;
        m_nDataFieldAllocated = DATAFIELD_STARTSIZE;
        pHeader->m_nDataLayoutFieldCount = 0;
        m_nDataLayoutFieldAllocated = DATALAYOUTFIELD_STARTSIZE;
        pHeader->m_nDataLayoutListCount = 0;
        m_nDataLayoutListAllocated = DATALAYOUTLIST_STARTSIZE;
    }

    CResGFFStruct* pStructs = (CResGFFStruct*)new char[12 * m_nStructAllocated];
    if (m_pStruct != NULL)
    {
        memcpy(pStructs, m_pStruct, 12 * m_pHeader->m_nStructCount);
    }

    CResGFFField* pFields = (CResGFFField*)new char[12 * m_nFieldAllocated];
    if (m_pField != NULL)
    {
        memcpy(pFields, m_pField, 12 * m_pHeader->m_nFieldCount);
    }

    CResGFFLabel* pLabels = (CResGFFLabel*)new char[16 * m_nLabelAllocated];
    if (m_pLabel != NULL)
    {
        memcpy(pLabels, m_pLabel, 16 * m_pHeader->m_nLabelCount);
    }

    unsigned char* pFieldData = new unsigned char[m_nDataFieldAllocated];
    if (m_pDataField != NULL)
    {
        memcpy(pFieldData, m_pDataField, m_pHeader->m_nDataFieldCount);
    }

    unsigned char* pFieldIndices = new unsigned char[m_nDataLayoutFieldAllocated];
    if (m_pDataLayoutField != NULL)
    {
        memcpy(pFieldIndices, m_pDataLayoutField, m_pHeader->m_nDataLayoutFieldCount);
    }

    unsigned char* pListIndices = new unsigned char[m_nDataLayoutListAllocated];
    if (m_pDataLayoutList != NULL)
    {
        memcpy(pListIndices, m_pDataLayoutList, m_pHeader->m_nDataLayoutListCount);
    }

    if (m_bResourceLoaded)
    {
        ReleaseResource();
    }
    else
    {
        delete m_pDataLayoutList;
        delete m_pDataLayoutField;
        delete m_pDataField;
        delete m_pLabel;
        delete m_pField;
        delete m_pStruct;
        delete m_pHeader;
    }

    m_pDataLayoutList = pListIndices;
    m_pDataLayoutField = pFieldIndices;
    m_pDataField = pFieldData;
    m_pHeader = pHeader;
    m_pLabel = pLabels;
    m_pField = pFields;
    m_pStruct = pStructs;
    return (int)pStructs;
}
// PC 0x00411ED0 GOG 0x00411E80 Xbox 0x001594C0
unsigned long CResGFF::AddStruct(unsigned long nStructType)
{
    if (m_pHeader != NULL && m_pStruct != NULL)
    {
        unsigned long nIndex = m_pHeader->m_nStructCount;
        if (nIndex >= m_nStructAllocated)
        {
            m_nStructAllocated = m_nStructAllocInc + nIndex;
            CResGFFStruct* pNew =
                (CResGFFStruct*)new char[12 * m_nStructAllocated];
            memcpy(pNew, m_pStruct, 12 * nIndex);
            delete m_pStruct;
            m_pStruct = pNew;
        }

        m_pHeader->m_nStructCount = nIndex + 1;
        m_pStruct[nIndex].m_nType = nStructType;
        m_pStruct[nIndex].m_nDataOrDataOffset = -1;
        m_pStruct[nIndex].m_nFieldCount = 0;
        return nIndex;
    }
    return -1;
}
// PC 0x00411F80 GOG 0x00411F30 Xbox 0x00159570
unsigned long CResGFF::AddLabel(char* szLabel)
{
    if (m_pHeader == NULL || m_pLabel == NULL)
    {
        return -1;
    }

    unsigned long nCount = m_pHeader->m_nLabelCount;
    CResGFFLabel label;
    memset(&label, 0, sizeof(label));
    strncpy((char*)label.m_anName, szLabel, RESGFF_LABEL_LENGTH);

    for (unsigned long i = nCount; i > 0; i--)
    {
        CResGFFLabel* pLabel = &m_pLabel[i - 1];
        if (label.m_anName[0] == pLabel->m_anName[0] &&
            label.m_anName[1] == pLabel->m_anName[1] &&
            label.m_anName[2] == pLabel->m_anName[2] &&
            label.m_anName[3] == pLabel->m_anName[3])
        {
            return i - 1;
        }
    }

    if (nCount >= m_nLabelAllocated)
    {
        m_nLabelAllocated = m_nLabelAllocInc + nCount;
        CResGFFLabel* pNew = (CResGFFLabel*)new char[16 * m_nLabelAllocated];
        memcpy(pNew, m_pLabel, 16 * nCount);
        delete m_pLabel;
        m_pLabel = pNew;
    }

    m_pHeader->m_nLabelCount = nCount + 1;
    m_pLabel[nCount] = label;
    return nCount;
}
// PC 0x004120B0 GOG 0x00412060 Xbox 0x00159690
unsigned char* CResGFF::AddDataField(unsigned long nOldOffset,
                                     unsigned long nOldSize,
                                     unsigned long nSize)
{
    if (m_pHeader != NULL && m_pDataField != NULL)
    {
        unsigned long nOffset = m_pHeader->m_nDataFieldCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }

        unsigned long nEnd = nSize + nOffset;
        if (nEnd >= m_nDataFieldAllocated)
        {
            m_nDataFieldAllocated = m_nDataFieldAllocInc + nOffset + nSize;
            unsigned char* pNew = new unsigned char[m_nDataFieldAllocated];
            memcpy(pNew, m_pDataField, m_pHeader->m_nDataFieldCount);
            delete m_pDataField;
            m_pDataField = pNew;
        }

        if (nOffset != nOldOffset)
        {
            memcpy(m_pDataField + nOffset, m_pDataField + nOldOffset,
                   nOldSize);
        }
        m_pHeader->m_nDataFieldCount = nEnd;
        return m_pDataField + nOffset;
    }
    return NULL;
}
// PC 0x00412180 GOG 0x00412130 Xbox 0x00159760
unsigned char* CResGFF::AddDataLayoutField(unsigned long nOldOffset,
                                           unsigned long nOldSize,
                                           unsigned long nSize)
{
    if (m_pHeader != NULL && m_pDataLayoutField != NULL)
    {
        unsigned long nOffset = m_pHeader->m_nDataLayoutFieldCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }

        unsigned long nEnd = nSize + nOffset;
        if (nEnd >= m_nDataLayoutFieldAllocated)
        {
            m_nDataLayoutFieldAllocated = m_nDataLayoutFieldAllocInc + nOffset + nSize;
            unsigned char* pNew = new unsigned char[m_nDataLayoutFieldAllocated];
            memcpy(pNew, m_pDataLayoutField, m_pHeader->m_nDataLayoutFieldCount);
            delete m_pDataLayoutField;
            m_pDataLayoutField = pNew;
        }

        if (nOffset != nOldOffset)
        {
            memcpy(m_pDataLayoutField + nOffset, m_pDataLayoutField + nOldOffset,
                   nOldSize);
            m_nDataLayoutFieldWasted += nOldSize;
        }
        m_pHeader->m_nDataLayoutFieldCount = nEnd;
        return m_pDataLayoutField + nOffset;
    }
    return NULL;
}
// PC 0x00412250 GOG 0x00412200 Xbox 0x00159830
unsigned char* CResGFF::AddDataLayoutList(unsigned long nOldOffset,
                                          unsigned long nOldSize,
                                          unsigned long nSize)
{
    if (m_pHeader != NULL && m_pDataLayoutList != NULL)
    {
        unsigned long nOffset = m_pHeader->m_nDataLayoutListCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }

        unsigned long nEnd = nSize + nOffset;
        if (nEnd >= m_nDataLayoutListAllocated)
        {
            m_nDataLayoutListAllocated = m_nDataLayoutListAllocInc + nOffset + nSize;
            unsigned char* pNew = new unsigned char[m_nDataLayoutListAllocated];
            memcpy(pNew, m_pDataLayoutList, m_pHeader->m_nDataLayoutListCount);
            delete m_pDataLayoutList;
            m_pDataLayoutList = pNew;
        }

        if (nOffset != nOldOffset)
        {
            memcpy(m_pDataLayoutList + nOffset, m_pDataLayoutList + nOldOffset,
                   nOldSize);
            m_nDataLayoutListWasted += nOldSize;
        }
        m_pHeader->m_nDataLayoutListCount = nEnd;
        return m_pDataLayoutList + nOffset;
    }
    return NULL;
}

// Dead code: not in the PC executable
BOOL CResGFF::GetFileData(char* szFileName)
{
    if (m_pHeader != NULL)
    {
        return FALSE;
    }

    FILE* pFile = fopen(szFileName, "rb");
    if (pFile == NULL)
    {
        return FALSE;
    }

    fseek(pFile, 0, SEEK_END);
    unsigned long nSize = ftell(pFile);
    unsigned char* pData = new unsigned char[nSize];
    fseek(pFile, 0, SEEK_SET);
    if (fread(pData, nSize, 1, pFile) != 1)
    {
        delete[] pData;
        return FALSE;
    }
    fclose(pFile);

    m_pHeader = (CResGFFHeader*)pData;
    if (m_pHeader->m_nFileVersion != ((unsigned char)VERSION[0] |
             ((unsigned char)VERSION[1] << 8) |
             ((unsigned char)VERSION[2] << 16) |
             ((unsigned char)VERSION[3] << 24)))
    {
        m_pHeader = NULL;
        delete[] pData;
        return FALSE;
    }

    if (m_pHeader->m_nStructCount != 0)
    {
        m_pStruct = (CResGFFStruct*)(pData + m_pHeader->m_nStructOffset);
    }
    if (m_pHeader->m_nFieldCount != 0)
    {
        m_pField = (CResGFFField*)(pData + m_pHeader->m_nFieldOffset);
    }
    if (m_pHeader->m_nLabelCount != 0)
    {
        m_pLabel = (CResGFFLabel*)(pData + m_pHeader->m_nLabelOffset);
    }
    if (m_pHeader->m_nDataFieldCount != 0)
    {
        m_pDataField = pData + m_pHeader->m_nDataFieldOffset;
    }
    if (m_pHeader->m_nDataLayoutFieldCount != 0)
    {
        m_pDataLayoutField = pData + m_pHeader->m_nDataLayoutFieldOffset;
    }
    if (m_pHeader->m_nDataLayoutListCount != 0)
    {
        m_pDataLayoutList = pData + m_pHeader->m_nDataLayoutListOffset;
    }

    m_bResourceLoaded = TRUE;
    InitializeForWriting();
    delete[] pData;
    return TRUE;
}

// Dead code: not in the PC executable
void CResGFF::GetGFFFileInfo(CExoString* psFileType, CExoString* psFileVersion)
{
    if (psFileVersion != NULL && psFileType != NULL && m_pHeader != NULL)
    {
        psFileType->Format("%.4s", &m_pHeader->m_nFileType);
        psFileVersion->Format("%.4s", &m_pHeader->m_nFileVersion);
    }
}
// PC 0x00412320 GOG 0x004122D0 Xbox 0x00159900
unsigned long CResGFF::GetElementType(CResStruct* pStructure)
{
    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct == NULL)
    {
        return -1;
    }
    return pStruct->m_nType;
}
// PC 0x00412360 GOG 0x00412310 Xbox 0x00159940
unsigned long CResGFF::GetFieldCount(CResStruct* pStructure)
{
    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct == NULL)
    {
        return -1;
    }
    return pStruct->m_nFieldCount;
}
// PC 0x004123A0 GOG 0x00412350 Xbox 0x00159980
BOOL CResGFF::GetTopLevelStruct(CResStruct* pStructure)
{
    if (pStructure == NULL)
    {
        return FALSE;
    }
    pStructure->m_nStructIndex = 0;
    return TRUE;
}
// PC 0x004123C0 GOG 0x00412370 Xbox 0x001599A0
BOOL CResGFF::CreateGFFFile(CResStruct* pStructure, const CExoString& sFileType,
                            const CExoString& sVersion)
{
    CExoString sGFFVersion(VERSION);

    if (pStructure != NULL && (unsigned long)sFileType.GetLength() >= 4 &&
        (unsigned long)sGFFVersion.GetLength() >= 4)
    {
        if (m_bResourceLoaded)
        {
            ReleaseResource();
        }
        InitializeForWriting();
        m_pHeader->m_nFileType =
            (unsigned char)sFileType[0] | ((unsigned char)sFileType[1] << 8) |
            ((unsigned char)sFileType[2] << 16) |
            ((unsigned char)sFileType[3] << 24);
        m_pHeader->m_nFileVersion = (unsigned char)sGFFVersion[0] |
                                ((unsigned char)sGFFVersion[1] << 8) |
                                ((unsigned char)sGFFVersion[2] << 16) |
                                ((unsigned char)sGFFVersion[3] << 24);
        pStructure->m_nStructIndex = AddStruct(-1);
        if (pStructure->m_nStructIndex == -1)
        {
            return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x00412550 GOG 0x00412500 Xbox 0x00159AF0
BOOL CResGFF::WriteGFFData(CExoFile& file, unsigned long& nSize)
{
    if (m_pHeader == NULL)
    {
        return FALSE;
    }

    nSize = sizeof(CResGFFHeader);
    m_pHeader->m_nStructOffset = nSize;
    nSize = 12 * m_pHeader->m_nStructCount + nSize;
    m_pHeader->m_nFieldOffset = nSize;
    nSize = 12 * m_pHeader->m_nFieldCount + nSize;
    m_pHeader->m_nLabelOffset = nSize;
    nSize = 16 * m_pHeader->m_nLabelCount + nSize;
    m_pHeader->m_nDataFieldOffset = nSize;
    nSize = m_pHeader->m_nDataFieldCount + nSize;
    m_pHeader->m_nDataLayoutFieldOffset = nSize;
    nSize = m_pHeader->m_nDataLayoutFieldCount + nSize;
    m_pHeader->m_nDataLayoutListOffset = nSize;
    nSize += m_pHeader->m_nDataLayoutListCount;

    if (file.Write(m_pHeader, sizeof(CResGFFHeader), 1) !=
        sizeof(CResGFFHeader))
    {
        return FALSE;
    }

    unsigned long nStructBytes = 12 * m_pHeader->m_nStructCount;
    if (file.Write(m_pStruct, nStructBytes, 1) != nStructBytes)
    {
        return FALSE;
    }

    unsigned long nFieldBytes = 12 * m_pHeader->m_nFieldCount;
    if (file.Write(m_pField, nFieldBytes, 1) != nFieldBytes)
    {
        return FALSE;
    }

    unsigned long nLabelBytes = 16 * m_pHeader->m_nLabelCount;
    if (file.Write(m_pLabel, nLabelBytes, 1) != nLabelBytes)
    {
        return FALSE;
    }

    unsigned long nFieldDataBytes = m_pHeader->m_nDataFieldCount;
    if (file.Write(m_pDataField, nFieldDataBytes, 1) != nFieldDataBytes)
    {
        return FALSE;
    }

    unsigned long nFieldIndicesBytes = m_pHeader->m_nDataLayoutFieldCount;
    if (file.Write(m_pDataLayoutField, nFieldIndicesBytes, 1) !=
        nFieldIndicesBytes)
    {
        return FALSE;
    }

    unsigned long nListIndicesBytes = m_pHeader->m_nDataLayoutListCount;
    return file.Write(m_pDataLayoutList, nListIndicesBytes, 1) ==
           nListIndicesBytes;
}

// Dead code: not in the PC executable
BOOL CResGFF::WriteGFFFile(char* szFileName)
{
    if (m_pHeader == NULL)
    {
        return FALSE;
    }

    FILE* pFile = fopen(szFileName, "wb");
    if (pFile == NULL)
    {
        return FALSE;
    }

    Pack();

    unsigned long nSize = sizeof(CResGFFHeader);
    m_pHeader->m_nStructOffset = nSize;
    nSize = 12 * m_pHeader->m_nStructCount + nSize;
    m_pHeader->m_nFieldOffset = nSize;
    nSize = 12 * m_pHeader->m_nFieldCount + nSize;
    m_pHeader->m_nLabelOffset = nSize;
    nSize = 16 * m_pHeader->m_nLabelCount + nSize;
    m_pHeader->m_nDataFieldOffset = nSize;
    nSize = m_pHeader->m_nDataFieldCount + nSize;
    m_pHeader->m_nDataLayoutFieldOffset = nSize;
    nSize = m_pHeader->m_nDataLayoutFieldCount + nSize;
    m_pHeader->m_nDataLayoutListOffset = nSize;

    if (fwrite(m_pHeader, sizeof(CResGFFHeader), 1, pFile) != 1)
    {
        return FALSE;
    }
    if (fwrite(m_pStruct, 12 * m_pHeader->m_nStructCount, 1, pFile) != 1)
    {
        return FALSE;
    }
    if (fwrite(m_pField, 12 * m_pHeader->m_nFieldCount, 1, pFile) != 1)
    {
        return FALSE;
    }
    if (fwrite(m_pLabel, 16 * m_pHeader->m_nLabelCount, 1, pFile) != 1)
    {
        return FALSE;
    }
    if (fwrite(m_pDataField, m_pHeader->m_nDataFieldCount, 1, pFile) != 1)
    {
        return FALSE;
    }
    if (fwrite(m_pDataLayoutField, m_pHeader->m_nDataLayoutFieldCount, 1, pFile) != 1)
    {
        return FALSE;
    }
    if (fwrite(m_pDataLayoutList, m_pHeader->m_nDataLayoutListCount, 1, pFile) != 1)
    {
        return FALSE;
    }

    fclose(pFile);
    return TRUE;
}
// PC 0x004126C0 GOG 0x00412670 Xbox 0x00159C60
unsigned long CResGFF::GetTotalSize()
{
    if (m_pHeader == NULL)
    {
        return 0;
    }
    return m_pHeader->m_nDataLayoutFieldCount + m_pHeader->m_nDataLayoutListCount +
           16 * m_pHeader->m_nLabelCount +
           12 * (m_pHeader->m_nStructCount + m_pHeader->m_nFieldCount) +
           m_pHeader->m_nDataFieldCount + sizeof(CResGFFHeader);
}

// Dead code: not in the PC executable
void CResGFF::SetFileType(char* szFileType)
{
    strncpy(m_szFileType, szFileType, 4);
}
// PC 0x004126F0 GOG 0x004126A0 Xbox 0x00159C90
CResGFF::~CResGFF()
{
    if (!m_bResourceLoaded)
    {
        delete m_pDataLayoutList;
        m_pDataLayoutList = NULL;
        delete m_pDataLayoutField;
        m_pDataLayoutField = NULL;
        delete m_pDataField;
        m_pDataField = NULL;
        delete m_pLabel;
        m_pLabel = NULL;
        delete m_pField;
        m_pField = NULL;
        delete m_pStruct;
        m_pStruct = NULL;
        delete m_pHeader;
        m_pHeader = NULL;
    }
    else
    {
        ReleaseResource();
    }
}
// PC 0x004127B0 GOG 0x00412760 Xbox 0x00159D20
unsigned long CResGFF::GetFieldByLabel(CResStruct* pStructure, char* szLabel)
{
    if (szLabel != NULL && m_pLabel != NULL)
    {
        CResGFFLabel label;
        memset(&label, 0, sizeof(label));
        strncpy((char*)label.m_anName, szLabel, 16);

        CResGFFStruct* pStruct = GetStruct(pStructure);
        unsigned long nCount;
        if (pStruct == NULL)
        {
            nCount = -1;
        }
        else
        {
            nCount = pStruct->m_nFieldCount;
        }

        for (unsigned long i = 0; i < nCount; i++)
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
            CResGFFLabel* pLabel = &m_pLabel[pField->m_nLabelIndex];
            if (label.m_anName[0] == pLabel->m_anName[0] &&
                label.m_anName[1] == pLabel->m_anName[1] &&
                label.m_anName[2] == pLabel->m_anName[2] &&
                label.m_anName[3] == pLabel->m_anName[3])
            {
                return i;
            }
        }
    }
    return -1;
}
// PC 0x004128B0 GOG 0x00412860 Xbox 0x00159E30
CResGFFField* CResGFF::AddField(CResStruct* pStructure, char* szLabel,
                                unsigned long nFieldType)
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

    unsigned long nField = m_pHeader->m_nFieldCount;
    if (nField >= m_nFieldAllocated)
    {
        m_nFieldAllocated = m_nFieldAllocInc + nField;
        CResGFFField* pNew = (CResGFFField*)new char[12 * m_nFieldAllocated];
        memcpy(pNew, m_pField, 12 * nField);
        delete m_pField;
        m_pField = pNew;
    }
    m_pHeader->m_nFieldCount = nField + 1;

    unsigned long nCount = pStruct->m_nFieldCount;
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
            unsigned long* pFirst = (unsigned long*)pIndices;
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
        unsigned long* pEntry = (unsigned long*)(pIndices + 4 * nCount);
        *pEntry = nField;
        pStruct->m_nDataOrDataOffset = pIndices - m_pDataLayoutField;
    }
    pStruct->m_nFieldCount = nCount + 1;

    m_pField[nField].m_nLabelIndex = AddLabel(szLabel);
    m_pField[nField].m_nType = nFieldType;
    m_pField[nField].m_nDataOrDataOffset = -1;
    return &m_pField[nField];
}
// PC 0x004129F0 GOG 0x004129A0 Xbox 0x00159F70
unsigned long CResGFF::GetFieldType(CResStruct* pStructure, char* szLabel,
                          unsigned long nIndex)
{
    unsigned long nField;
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

// Dead code: not in the PC executable
char* CResGFF::GetFieldLabel(CResStruct* pStructure, unsigned long nIndex)
{
    CResGFFField* pField = GetField(pStructure, nIndex);
    if (pField == NULL || m_pLabel == NULL)
    {
        return NULL;
    }
    if (pField->m_nLabelIndex >= m_pHeader->m_nLabelCount)
    {
        return NULL;
    }
    return (char*)m_pLabel[pField->m_nLabelIndex].m_anName;
}

// Dead code: not in the PC executable
char* CResGFF::GetFieldStringID(CResStruct* pStructure, unsigned long nIndex)
{
    char* szLabel = GetFieldLabel(pStructure, nIndex);
    if (szLabel == NULL)
    {
        return NULL;
    }
    memcpy(m_aLabelBuffer, szLabel, 16);
    return (char*)m_aLabelBuffer;
}

// Dead code: not in the PC executable
unsigned long CResGFF::GetFieldSize(CResStruct* pStructure, char* szLabel,
                                    unsigned long nIndex)
{
    unsigned long nField;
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
        return 0;
    }

    unsigned long nSize;
    unsigned char* pData;
    switch (pField->m_nType)
    {
    case GFF_FIELD_TYPE_BYTE:
    case 1:
        return 1;
    case GFF_FIELD_TYPE_WORD:
    case 3:
        return 2;
    case GFF_FIELD_TYPE_DWORD:
    case GFF_FIELD_TYPE_INT:
    case 8:
        return 4;
    case GFF_FIELD_TYPE_DWORD64:
    case GFF_FIELD_TYPE_INT64:
    case 9:
        return 8;
    case GFF_FIELD_TYPE_CEXOSTRING:
    case GFF_FIELD_TYPE_VOID:
        pData = GetDataField(pField, nSize);
        if (pData != NULL && nSize >= 4)
        {
            return *(unsigned long*)pData;
        }
        break;
    case GFF_FIELD_TYPE_CRESREF:
        pData = GetDataField(pField, nSize);
        if (pData != NULL && nSize >= 1)
        {
            return *pData;
        }
        break;
    }
    return 0;
}
// PC 0x00412A30 GOG 0x004129E0 Xbox 0x00159FB0
BOOL CResGFF::GetList(CResList* pList, CResStruct* pStructure, char* szLabel)
{
    if (pList == NULL || pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    unsigned long nField = GetFieldByLabel(pStructure, szLabel);
    CResGFFField* pField = GetField(pStructure, nField);
    unsigned long nSize;
    if (pField != NULL && pField->m_nType == 15 &&
        GetDataLayoutList(pField, nSize) != NULL && nSize >= 4)
    {
        pList->m_nStructIndex = pStructure->m_nStructIndex;
        strncpy(pList->m_szLabel, szLabel, 16);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00412AB0 GOG 0x00412A60 Xbox 0x0015A030
unsigned long CResGFF::GetListCount(CResList* pList)
{
    unsigned long nSize;
    if (pList != NULL)
    {
        unsigned long nField =
            GetFieldByLabel((CResStruct*)pList, pList->m_szLabel);
        CResGFFField* pField = GetField((CResStruct*)pList, nField);
        if (pField != NULL && pField->m_nType == 15)
        {
            unsigned long* pIndices =
                (unsigned long*)GetDataLayoutList(pField, nSize);
            if (pIndices != NULL && nSize >= 4)
            {
                return *pIndices;
            }
        }
    }
    return 0;
}
// PC 0x00412B00 GOG 0x00412AB0 Xbox 0x0015A080
BOOL CResGFF::GetListElement(CResStruct* pStructure, CResList* pList,
                             unsigned long nIndex)
{
    if (pStructure == NULL || pList == NULL)
    {
        return FALSE;
    }

    unsigned long nField =
        GetFieldByLabel((CResStruct*)pList, pList->m_szLabel);
    CResGFFField* pField = GetField((CResStruct*)pList, nField);
    if (pField == NULL)
    {
        return FALSE;
    }
    if (pField->m_nType != 15)
    {
        return FALSE;
    }

    unsigned long nSize;
    unsigned long* pIndices = (unsigned long*)GetDataLayoutList(pField, nSize);
    if (pIndices == NULL)
    {
        return FALSE;
    }
    if (nSize < 4 * nIndex + 8)
    {
        return FALSE;
    }

    unsigned long nStruct = pIndices[nIndex + 1];
    if (nIndex < *pIndices && nStruct < m_pHeader->m_nStructCount)
    {
        pStructure->m_nStructIndex = nStruct;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00412B80 GOG 0x00412B30 Xbox 0x0015A100
BOOL CResGFF::GetStructFromStruct(CResStruct* pNewStruct, CResStruct* pParent,
                                  char* szLabel)
{
    if (pNewStruct == NULL || pParent == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    unsigned long nField = GetFieldByLabel(pParent, szLabel);
    CResGFFField* pField = GetField(pParent, nField);
    if (pField != NULL && pField->m_nType == 14)
    {
        pNewStruct->m_nStructIndex = pField->m_nDataOrDataOffset;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00412BD0 GOG 0x00412B80 Xbox 0x0015A150
unsigned char CResGFF::ReadFieldBYTE(CResStruct* pStructure, char* szLabel,
                                     BOOL& bSuccess, unsigned char nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_BYTE)
        {
            bSuccess = TRUE;
            return pField->m_nByte;
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}
// PC 0x00412C40 GOG 0x00412BF0 Xbox 0x0015A1C0
char CResGFF::ReadFieldCHAR(CResStruct* pStructure, char* szLabel,
                            BOOL& bSuccess, char nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_CHAR)
        {
            bSuccess = TRUE;
            return pField->m_cChar;
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}
// PC 0x00412CB0 GOG 0x00412C60 Xbox 0x0015A230
unsigned short CResGFF::ReadFieldWORD(CResStruct* pStructure, char* szLabel,
                                      BOOL& bSuccess, unsigned short nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_WORD)
        {
            bSuccess = TRUE;
            return pField->m_nWord;
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}
// PC 0x00412D20 GOG 0x00412CD0 Xbox 0x0015A2A0
short CResGFF::ReadFieldSHORT(CResStruct* pStructure, char* szLabel,
                              BOOL& bSuccess, short nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_SHORT)
        {
            bSuccess = TRUE;
            return pField->m_nShort;
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}
// PC 0x00412D90 GOG 0x00412D40 Xbox 0x0015A310
unsigned long CResGFF::ReadFieldDWORD(CResStruct* pStructure, char* szLabel,
                                      BOOL& bSuccess, unsigned long nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_DWORD)
        {
            bSuccess = TRUE;
            return pField->m_nDataOrDataOffset;
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}
// PC 0x00412E00 GOG 0x00412DB0 Xbox 0x0015A380
int CResGFF::ReadFieldINT(CResStruct* pStructure, char* szLabel, BOOL& bSuccess,
                          int nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_INT)
        {
            bSuccess = TRUE;
            return pField->m_nDataOrDataOffset;
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}

// Dead code: not in the PC executable
int CResGFF::SetFieldINT(CResStruct* pStructure, char* szLabel, BOOL& bSuccess, int nValue)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == 5)
        {
            bSuccess = TRUE;
            pField->m_nDataOrDataOffset = nValue;
            return pField->m_nDataOrDataOffset;
        }
        else
        {
            bSuccess = FALSE;
            return nValue;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nValue;
    }
}
// PC 0x00412E70 GOG 0x00412E20 Xbox 0x0015A3F0
float CResGFF::ReadFieldFLOAT(CResStruct* pStructure, char* szLabel,
                              BOOL& bSuccess, float fDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == FIELD_FLOAT)
        {
            bSuccess = TRUE;
            union
            {
                unsigned long nValue;
                float fValue;
            } value;
            value.nValue = pField->m_nDataOrDataOffset;
            return value.fValue;
        }
        else
        {
            bSuccess = FALSE;
            return fDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return fDefault;
    }
}
// PC 0x00412EE0 GOG 0x00412E90 Xbox 0x0015A460
unsigned __int64 CResGFF::ReadFieldDWORD64(CResStruct* pStructure,
                                           char* szLabel, BOOL& bSuccess,
                                           unsigned __int64 nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_DWORD64)
        {
            unsigned long nSize;
            unsigned __int64* pData =
                (unsigned __int64*)GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 8)
            {
                bSuccess = TRUE;
                return *pData;
            }
            else
            {
                bSuccess = FALSE;
                return nDefault;
            }
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}

// Dead code: not in the PC executable
__int64 CResGFF::ReadFieldINT64(CResStruct* pStructure, char* szLabel,
                                BOOL& bSuccess, __int64 nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_INT64)
        {
            unsigned long nSize;
            __int64* pData = (__int64*)GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 8)
            {
                bSuccess = TRUE;
                return *pData;
            }
            else
            {
                bSuccess = FALSE;
                return nDefault;
            }
        }
        else
        {
            bSuccess = FALSE;
            return nDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return nDefault;
    }
}

// Dead code: not in the PC executable
double CResGFF::ReadFieldDOUBLE(CResStruct* pStructure, char* szLabel,
                                BOOL& bSuccess, double fDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_DOUBLE)
        {
            unsigned long nSize;
            double* pData = (double*)GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 8)
            {
                bSuccess = TRUE;
                return *pData;
            }
            else
            {
                bSuccess = FALSE;
                return fDefault;
            }
        }
        else
        {
            bSuccess = FALSE;
            return fDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return fDefault;
    }
}
// PC 0x00412F80 GOG 0x00412F30 Xbox 0x0015A500
CResRef CResGFF::ReadFieldCResRef(CResStruct* pStructure, char* szLabel,
                                  BOOL& bSuccess, const CResRef& cDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_CRESREF)
        {
            unsigned long nSize;
            unsigned char* pData = GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 1)
            {
                unsigned char nLength = *pData;
                if (nSize < (unsigned long)nLength + 1)
                {
                    bSuccess = FALSE;
                    return cDefault;
                }
                bSuccess = TRUE;
                return CResRef(pData + 1, nLength);
            }
        }
    }
    bSuccess = FALSE;
    return cDefault;
}
// PC 0x00413030 GOG 0x00412FE0 Xbox 0x0015A5B0
CExoString CResGFF::ReadFieldCExoString(CResStruct* pStructure, char* szLabel,
                                        BOOL& bSuccess,
                                        const CExoString& sDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_CEXOSTRING)
        {
            unsigned long nSize;
            unsigned long* pData =
                (unsigned long*)GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 4)
            {
                unsigned long nLength = *pData;
                if (nSize < nLength + 4)
                {
                    bSuccess = FALSE;
                    return sDefault;
                }
                bSuccess = TRUE;
                return CExoString((char*)(pData + 1), nLength);
            }
            else
            {
                bSuccess = FALSE;
                return sDefault;
            }
        }
        else
        {
            bSuccess = FALSE;
            return sDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return sDefault;
    }
}
// PC 0x00413140 GOG 0x004130F0 Xbox 0x0015A6B0
CExoLocString CResGFF::ReadFieldCExoLocString(CResStruct* pStructure,
                                              char* szLabel, BOOL& bSuccess,
                                              const CExoLocString& lsDefault)
{
    CExoLocString lsResult;

    if (pStructure == NULL || szLabel == NULL)
    {
        bSuccess = FALSE;
        return lsDefault;
    }

    unsigned long nField = GetFieldByLabel(pStructure, szLabel);
    CResGFFField* pField = GetField(pStructure, nField);
    if (pField == NULL || pField->m_nType != GFF_FIELD_TYPE_CEXOLOCSTRING)
    {
        bSuccess = FALSE;
        return lsDefault;
    }

    unsigned long nSize;
    unsigned long* pData = (unsigned long*)GetDataField(pField, nSize);
    if (pData == NULL || nSize < 4)
    {
        bSuccess = FALSE;
        return lsDefault;
    }

    unsigned long nRemaining = *pData;
    if (nSize < nRemaining + 4)
    {
        bSuccess = FALSE;
        return lsDefault;
    }
    pData++;
    lsResult.m_dwStringRef = *pData;
    pData++;
    unsigned long nStrings = *pData;
    pData++;
    nRemaining -= 8;

    for (unsigned long i = nStrings; i > 0; i--)
    {
        int nID = *pData;
        pData++;
        unsigned long nLength = *pData;
        pData++;
        nRemaining -= 8;
        lsResult.AddString(nID / 2, CExoString((char*)pData, nLength),
                           nID % 2);
        pData = (unsigned long*)((char*)pData + nLength);
        nRemaining -= nLength;
    }

    if (nRemaining != 0)
    {
        bSuccess = FALSE;
        return lsDefault;
    }
    bSuccess = TRUE;
    return lsResult;
}
// PC 0x00413320 GOG 0x004132D0 Xbox 0x0015A830
Quaternion CResGFF::ReadFieldQuaternion(CResStruct* pStructure, char* szLabel,
                                    BOOL& bSuccess, const Quaternion& qDefault)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        bSuccess = FALSE;
        return qDefault;
    }

    unsigned long nField = GetFieldByLabel(pStructure, szLabel);
    CResGFFField* pField = GetField(pStructure, nField);
    if (pField == NULL || pField->m_nType != 16)
    {
        bSuccess = FALSE;
        return qDefault;
    }

    unsigned long nSize;
    Quaternion* pData = (Quaternion*)GetDataField(pField, nSize);
    if (pData != NULL && nSize >= 16)
    {
        bSuccess = TRUE;
        return *pData;
    }
    else
    {
        bSuccess = FALSE;
        return qDefault;
    }
}
// PC 0x00413410 GOG 0x004133C0 Xbox 0x0015A920
Vector CResGFF::ReadFieldVector(CResStruct* pStructure, char* szLabel,
                            BOOL& bSuccess, const Vector& vDefault)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        bSuccess = FALSE;
        return vDefault;
    }

    unsigned long nField = GetFieldByLabel(pStructure, szLabel);
    CResGFFField* pField = GetField(pStructure, nField);
    if (pField == NULL || pField->m_nType != 17)
    {
        bSuccess = FALSE;
        return vDefault;
    }

    unsigned long nSize;
    Vector* pData = (Vector*)GetDataField(pField, nSize);
    if (pData != NULL && nSize >= 12)
    {
        bSuccess = TRUE;
        return *pData;
    }
    else
    {
        bSuccess = FALSE;
        return vDefault;
    }
}
// PC 0x004134F0 GOG 0x004134A0 Xbox 0x0015AA00
void* CResGFF::ReadFieldVOID(CResStruct* pStructure, void* pBuffer,
                             unsigned long nSize, char* szLabel, BOOL& bSuccess,
                             void* pDefault)
{
    if (pStructure != NULL && szLabel != NULL && pBuffer != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == GFF_FIELD_TYPE_VOID)
        {
            unsigned long nAvailable;
            unsigned long* pData =
                (unsigned long*)GetDataField(pField, nAvailable);
            if (pData != NULL && nAvailable >= 4)
            {
                unsigned long nLength = *pData;
                if (nAvailable < nLength + 4)
                {
                    bSuccess = FALSE;
                    return pDefault;
                }
                bSuccess = TRUE;
                if (nLength >= nSize)
                {
                    nLength = nSize;
                }
                memcpy(pBuffer, pData + 1, nLength);
                return pBuffer;
            }
            else
            {
                bSuccess = FALSE;
                return pDefault;
            }
        }
        bSuccess = FALSE;
        return pDefault;
    }
    bSuccess = FALSE;
    return pDefault;
}
// PC 0x004135C0 GOG 0x00413570 Xbox 0x0015AAD0
BOOL CResGFF::AddList(CResList* pList, CResStruct* pStructure, char* szLabel)
{
    if (pList == NULL || pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 15);
    if (pField == NULL)
    {
        return FALSE;
    }

    unsigned char* pIndices =
        AddDataLayoutList(pField->m_nDataOrDataOffset, 0, 4);
    if (pIndices != NULL)
    {
        pField->m_nDataOrDataOffset = pIndices - m_pDataLayoutList;
        unsigned long* pCount = (unsigned long*)pIndices;
        *pCount = 0;
        pList->m_nStructIndex = pStructure->m_nStructIndex;
        strncpy(pList->m_szLabel, szLabel, 16);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413650 GOG 0x00413600 Xbox 0x0015AB70
BOOL CResGFF::AddListElement(CResStruct* pStructure, CResList* pList,
                             unsigned long nStructType)
{
    if (pList == NULL || pStructure == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    unsigned long nField =
        GetFieldByLabel((CResStruct*)pList, pList->m_szLabel);
    CResGFFField* pField = GetField((CResStruct*)pList, nField);
    if (pField == NULL)
    {
        return FALSE;
    }
    if (pField->m_nType != 15)
    {
        return FALSE;
    }

    unsigned long nSize;
    unsigned long* pIndices = (unsigned long*)GetDataLayoutList(pField, nSize);
    if (pIndices == NULL)
    {
        return FALSE;
    }
    if (nSize < 4)
    {
        return FALSE;
    }

    unsigned long nCount = *pIndices;
    unsigned long nBytes = 4 * nCount + 4;
    if (nSize < nBytes)
    {
        return FALSE;
    }

    unsigned char* pNew = AddDataLayoutList(pField->m_nDataOrDataOffset,
                                            nBytes, 4 * nCount + 8);
    if (pNew == NULL)
    {
        return FALSE;
    }

    pField->m_nDataOrDataOffset = pNew - m_pDataLayoutList;
    pStructure->m_nStructIndex = AddStruct(nStructType);
    if (pStructure->m_nStructIndex != -1)
    {
        unsigned long* pListCount = (unsigned long*)pNew;
        unsigned long* pEntry = (unsigned long*)(pNew + 4 * nCount + 4);
        *pListCount = nCount + 1;
        *pEntry = pStructure->m_nStructIndex;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413720 GOG 0x004136D0 Xbox 0x0015AC60
BOOL CResGFF::AddStructToStruct(CResStruct* pNewStruct, CResStruct* pParent,
                                char* szLabel, unsigned long nStructType)
{
    if (pNewStruct == NULL || pParent == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pParent, szLabel, 14);
    if (pField == NULL)
    {
        return FALSE;
    }

    int nStruct = AddStruct(nStructType);
    if (nStruct != -1)
    {
        pField->m_nDataOrDataOffset = nStruct;
        pNewStruct->m_nStructIndex = nStruct;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413790 GOG 0x00413740 Xbox 0x0015ACD0
BOOL CResGFF::WriteFieldBYTE(CResStruct* pStructure, unsigned char nValue,
                             char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 0);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = nValue;
        return TRUE;
    }
    return FALSE;
}
// PC 0x004137E0 GOG 0x00413790 Xbox 0x0015AD20
BOOL CResGFF::WriteFieldCHAR(CResStruct* pStructure, char cValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 1);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = cValue;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413830 GOG 0x004137E0 Xbox 0x0015AD70
BOOL CResGFF::WriteFieldWORD(CResStruct* pStructure, unsigned short wValue,
                             char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 2);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = wValue;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413880 GOG 0x00413830 Xbox 0x0015ADC0
BOOL CResGFF::WriteFieldSHORT(CResStruct* pStructure, short nValue,
                              char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 3);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = nValue;
        return TRUE;
    }
    return FALSE;
}
// PC 0x004138D0 GOG 0x00413880 Xbox 0x0015AE10
BOOL CResGFF::WriteFieldDWORD(CResStruct* pStructure, unsigned long lValue,
                              char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 4);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = lValue;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413920 GOG 0x004138D0 Xbox 0x0015AE60
BOOL CResGFF::WriteFieldINT(CResStruct* pStructure, int nValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 5);
    if (pField != NULL)
    {
        pField->m_nDataOrDataOffset = nValue;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413970 GOG 0x00413920 Xbox 0x0015AEB0
BOOL CResGFF::WriteFieldDWORD64(CResStruct* pStructure, unsigned __int64 nValue,
                                char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, GFF_FIELD_TYPE_DWORD64);
    if (pField == NULL)
    {
        return FALSE;
    }

    unsigned __int64* pData = (unsigned __int64*)AddDataField(0xFFFFFFFF, 0, 8);
    if (pData == NULL)
    {
        return FALSE;
    }

    pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pDataField;
    *pData = nValue;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CResGFF::WriteFieldINT64(CResStruct* pStructure, __int64 nValue,
                              char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, GFF_FIELD_TYPE_INT64);
    if (pField == NULL)
    {
        return FALSE;
    }

    __int64* pData = (__int64*)AddDataField(0xFFFFFFFF, 0, 8);
    if (pData == NULL)
    {
        return FALSE;
    }

    pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pDataField;
    *pData = nValue;
    return TRUE;
}
// PC 0x004139E0 GOG 0x00413990 Xbox 0x0015AF20
BOOL CResGFF::WriteFieldFLOAT(CResStruct* pStructure, float fValue,
                              char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 8);
    if (pField != NULL)
    {
        pField->m_fFloat = fValue;
        return TRUE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CResGFF::WriteFieldDOUBLE(CResStruct* pStructure, double fValue,
                               char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, GFF_FIELD_TYPE_DOUBLE);
    if (pField == NULL)
    {
        return FALSE;
    }

    double* pData = (double*)AddDataField(0xFFFFFFFF, 0, 8);
    if (pData == NULL)
    {
        return FALSE;
    }

    pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pDataField;
    *pData = fValue;
    return TRUE;
}
// PC 0x00413A30 GOG 0x004139E0 Xbox 0x0015AF70
BOOL CResGFF::WriteFieldCResRef(CResStruct* pStructure, const CResRef& cValue,
                                char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, GFF_FIELD_TYPE_CRESREF);
    if (pField == NULL)
    {
        return FALSE;
    }

    unsigned char nLength = cValue.GetLength();
    unsigned long nRemaining = nLength;
    unsigned char* pData = AddDataField(-1, 0, nRemaining + 1);
    if (pData != NULL)
    {
        pField->m_nDataOrDataOffset = pData - m_pDataField;
        *pData = nLength;
        pData++;
        unsigned char* pSource = cValue.GetResRef();
        for (unsigned long i = 0; i < nRemaining; i++)
        {
            unsigned char c = pSource[i];
            if (c >= 'A' && c <= 'Z')
            {
                c += 32;
            }
            pData[i] = c;
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413AE0 GOG 0x00413A90 Xbox 0x0015B030
BOOL CResGFF::WriteFieldCExoString(CResStruct* pStructure,
                                   const CExoString& sValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 10);
    if (pField == NULL)
    {
        return FALSE;
    }

    unsigned long nLength = sValue.GetLength();
    unsigned long* pData = (unsigned long*)AddDataField(0xFFFFFFFF, 0,
                                                        nLength + 4);
    if (pData != NULL)
    {
        pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pDataField;
        *pData = nLength;
        memcpy(pData + 1, sValue.CStr(), nLength);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413BA0 GOG 0x00413B50 Xbox 0x0015B0F0
BOOL CResGFF::WriteFieldCExoLocString(CResStruct* pStructure,
                                      const CExoLocString& lsValue,
                                      char* szLabel)
{
    BOOL bResult = TRUE;
    CExoString sString;

    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 12);
    if (pField == NULL)
    {
        return FALSE;
    }

    int nSize = 8;
    for (unsigned long i = 0; i < lsValue.GetStringCount(); i++)
    {
        nSize += lsValue.GetStringLength(i) + 8;
    }

    int* pData = (int*)AddDataField(0xFFFFFFFF, 0, nSize + 4);
    if (pData == NULL)
    {
        return FALSE;
    }

    pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pDataField;
    *pData = nSize;
    pData++;
    *pData = lsValue.m_dwStringRef;
    pData++;
    *pData = lsValue.GetStringCount();
    pData++;

    unsigned long nIndex = 0;
    unsigned long nLength;
    int nID;
    unsigned char nGender;
    if (lsValue.GetStringCount() > 0)
    {
        while (1)
        {
            if (!lsValue.GetString(nIndex, &nID, &sString, &nGender))
            {
                bResult = FALSE;
                nLength = 0;
                nID = -1;
                nGender = 0;
            }
            else
            {
                nLength = sString.GetLength();
            }
            *pData = nGender + 2 * nID;
            pData++;
            *pData = nLength;
            pData++;
            memcpy(pData, sString.CStr(), nLength);
            pData = (int*)((char*)pData + nLength);
            nIndex++;
            if (nIndex >= lsValue.GetStringCount())
            {
                break;
            }
        }
    }
    return bResult;
}
// PC 0x00413D80 GOG 0x00413D30 Xbox 0x0015B2B0
BOOL CResGFF::WriteFieldVOID(CResStruct* pStructure, const void* pData,
                             unsigned long nSize, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 13);
    if (pField == NULL)
    {
        return FALSE;
    }

    unsigned long* pDest = (unsigned long*)AddDataField(0xFFFFFFFF, 0,
                                                        nSize + 4);
    if (pDest != NULL)
    {
        pField->m_nDataOrDataOffset = (unsigned char*)pDest - m_pDataField;
        *pDest = nSize;
        memcpy(pDest + 1, pData, nSize);
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413E10 GOG 0x00413DC0 Xbox 0x0015B340
BOOL CResGFF::WriteFieldQuaternion(CResStruct* pStructure,
                                   const Quaternion& qValue, char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 16);
    if (pField == NULL)
    {
        return FALSE;
    }

    Quaternion* pData = (Quaternion*)AddDataField(0xFFFFFFFF, 0, 16);
    if (pData != NULL)
    {
        Quaternion qTemp = qValue;
        pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pDataField;
        *pData = qTemp;
        return TRUE;
    }
    return FALSE;
}
// PC 0x00413EA0 GOG 0x00413E50 Xbox 0x0015B3D0
BOOL CResGFF::WriteFieldVector(CResStruct* pStructure, const Vector& vValue,
                               char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }

    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }

    CResGFFField* pField = AddField(pStructure, szLabel, 17);
    if (pField == NULL)
    {
        return FALSE;
    }

    Vector* pData = (Vector*)AddDataField(0xFFFFFFFF, 0, 12);
    if (pData != NULL)
    {
        Vector vTemp = vValue;
        pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pDataField;
        *pData = vTemp;
        return TRUE;
    }
    return FALSE;
}
// PC 0x004141A0 GOG 0x00414150 Xbox 0x0015B6B0
BOOL CResGFF::WriteGFFFile(const CExoString& sFileName, RESTYPE nResType)
{
    CExoFile file(sFileName, nResType, "wb");
    if (!file.FileOpened())
    {
        return FALSE;
    }

    Pack();
    return WriteGFFData(file, (unsigned long&)nResType);
}

