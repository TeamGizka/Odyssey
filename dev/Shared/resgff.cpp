#include "../include/resgff.h"
#include "Utilities.h"
#include "Logging.h"
#include "BaseClasses/FileNameAliasing.h"
#include "WorldDatabase/WorldDatabase.h"
#include <string.h>

// A file type or version of four characters read as the first word of a GFF header.
#define RESGFF_FOURCC(a_szType) \
    ((unsigned char)(a_szType)[0] | (((unsigned char)(a_szType)[1] | (((unsigned char)(a_szType)[2] | ((unsigned char)(a_szType)[3] << 8)) << 8)) << 8))

enum
{
    RESGFF_BLANK_FILE_TYPE = 0x20202020
};

using namespace ECBase;

const int CResGFF::STRUCT_STARTSIZE = 110;
const int CResGFF::FIELD_STARTSIZE = 646;
const int CResGFF::LABEL_STARTSIZE = 98;
const int CResGFF::DATAFIELD_STARTSIZE = 1836;
const int CResGFF::DATALAYOUTFIELD_STARTSIZE = 4052;
const int CResGFF::DATALAYOUTLIST_STARTSIZE = 4052;

// PC 0x00A36130
CResGFF::~CResGFF()
{
    if (m_pHeader != NULL && !m_bResourceLoaded)
    {
        delete m_pListIndices;
        delete m_pFieldIndices;
        delete m_pFieldData;
        delete m_pLabels;
        delete m_pFields;
        delete m_pStructs;
        delete m_pHeader;
    }
    m_pListIndices = NULL;
    m_pFieldIndices = NULL;
    m_pFieldData = NULL;
    m_pLabels = NULL;
    m_pFields = NULL;
    m_pStructs = NULL;
    m_pHeader = NULL;
}

// PC 0x00A361B0
BOOL CResGFF::GetTopLevelStruct(CResStruct* pStructure)
{
    if (pStructure == NULL)
    {
        return FALSE;
    }
    pStructure->m_nStructIndex = 0;
    return TRUE;
}

// PC 0x00A361D0
CResGFFStruct* CResGFF::GetStruct(CResStruct* pStructure)
{
    if (pStructure != NULL && m_pHeader != NULL && m_pStructs != NULL && pStructure->m_nStructIndex < m_pHeader->m_nStructCount)
    {
        return &m_pStructs[pStructure->m_nStructIndex];
    }
    return NULL;
}

// PC 0x00A36200
unsigned char* CResGFF::GetDataField(CResGFFField* pField, unsigned long& nSize)
{
    if (pField == NULL)
    {
        return NULL;
    }
    if (m_pFieldData == NULL)
    {
        return NULL;
    }
    unsigned long nOffset = pField->m_nDataOrDataOffset;
    unsigned long nCount = m_pHeader->m_nFieldDataCount;
    if (nOffset < nCount)
    {
        nSize = nCount - nOffset;
        return m_pFieldData + pField->m_nDataOrDataOffset;
    }
    return NULL;
}

// PC 0x00A36240
unsigned char* CResGFF::GetDataLayoutList(CResGFFField* pField, unsigned long& nSize)
{
    if (pField == NULL)
    {
        return NULL;
    }
    if (m_pListIndices == NULL)
    {
        return NULL;
    }
    unsigned long nOffset = pField->m_nDataOrDataOffset;
    unsigned long nCount = m_pHeader->m_nListIndicesCount;
    if (nOffset < nCount)
    {
        nSize = nCount - nOffset;
        return m_pListIndices + pField->m_nDataOrDataOffset;
    }
    return NULL;
}

// PC 0x00A36280
void CResGFF::InitializeForWriting()
{
    CResGFFHeader* pHeader = new CResGFFHeader;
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
        m_nFieldIndicesAlloc = m_nFieldIndicesAllocInc + m_pHeader->m_nFieldIndicesCount;
        pHeader->m_nListIndicesCount = m_pHeader->m_nListIndicesCount;
        m_nListIndicesAlloc = m_nListIndicesAllocInc + m_pHeader->m_nListIndicesCount;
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
    CResGFFStruct* pStructs = new CResGFFStruct[m_nStructsAlloc];
    if (m_pStructs != NULL)
    {
        memcpy(pStructs, m_pStructs, sizeof(CResGFFStruct) * m_pHeader->m_nStructCount);
    }
    CResGFFField* pFields = new CResGFFField[m_nFieldsAlloc];
    if (m_pFields != NULL)
    {
        memcpy(pFields, m_pFields, sizeof(CResGFFField) * m_pHeader->m_nFieldCount);
    }
    CResGFFLabel* pLabels = new CResGFFLabel[m_nLabelsAlloc];
    if (m_pLabels != NULL)
    {
        memcpy(pLabels, m_pLabels, sizeof(CResGFFLabel) * m_pHeader->m_nLabelCount);
    }
    unsigned char* pFieldData = new unsigned char[m_nFieldDataAlloc];
    if (m_pFieldData != NULL)
    {
        memcpy(pFieldData, m_pFieldData, m_pHeader->m_nFieldDataCount);
    }
    unsigned char* pFieldIndices = new unsigned char[m_nFieldIndicesAlloc];
    if (m_pFieldIndices != NULL)
    {
        memcpy(pFieldIndices, m_pFieldIndices, m_pHeader->m_nFieldIndicesCount);
    }
    unsigned char* pListIndices = new unsigned char[m_nListIndicesAlloc];
    if (m_pListIndices != NULL)
    {
        memcpy(pListIndices, m_pListIndices, m_pHeader->m_nListIndicesCount);
    }
    if (!m_bResourceLoaded)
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
}

// PC 0x00A36520
int CResGFF::AddStruct(unsigned long nStructType)
{
    if (m_pHeader == NULL || m_pStructs == NULL)
    {
        return -1;
    }
    unsigned long nIndex = m_pHeader->m_nStructCount;
    if (nIndex >= m_nStructsAlloc)
    {
        m_nStructsAlloc = m_nStructAllocInc + nIndex;
        m_nStructAllocInc *= 2;
        CResGFFStruct* pNew = new CResGFFStruct[m_nStructsAlloc];
        memcpy(pNew, m_pStructs, sizeof(CResGFFStruct) * nIndex);
        delete m_pStructs;
        m_pStructs = pNew;
    }
    m_pHeader->m_nStructCount = nIndex + 1;
    m_pStructs[nIndex].m_nType = nStructType;
    m_pStructs[nIndex].m_nDataOrDataOffset = 0xFFFFFFFF;
    m_pStructs[nIndex].m_nFieldCount = 0;
    return nIndex;
}

// PC 0x00A365D0
int CResGFF::AddLabel(const char* szLabel)
{
    if (m_pHeader == NULL || m_pLabels == NULL)
    {
        return -1;
    }
    unsigned long nCount = m_pHeader->m_nLabelCount;
    char szName[16];
    memset(szName, 0, sizeof(szName));
    strncpy(szName, szLabel, sizeof(szName));
    CResGFFLabel& label = *(CResGFFLabel*)szName;
    for (unsigned long i = nCount; i > 0; i--)
    {
        CResGFFLabel* pLabel = &m_pLabels[i - 1];
        if (label.m_anName[0] == pLabel->m_anName[0] && label.m_anName[1] == pLabel->m_anName[1] &&
            label.m_anName[2] == pLabel->m_anName[2] && label.m_anName[3] == pLabel->m_anName[3])
        {
            return i - 1;
        }
    }
    if (nCount >= m_nLabelsAlloc)
    {
        m_nLabelsAlloc = m_nLabelAllocInc + nCount;
        m_nLabelAllocInc *= 2;
        CResGFFLabel* pNew = new CResGFFLabel[m_nLabelsAlloc];
        memcpy(pNew, m_pLabels, sizeof(CResGFFLabel) * nCount);
        delete m_pLabels;
        m_pLabels = pNew;
    }
    m_pHeader->m_nLabelCount = nCount + 1;
    m_pLabels[nCount] = label;
    return nCount;
}

// PC 0x00A36730
unsigned char* CResGFF::AddDataField(unsigned long nOldOffset, unsigned long nOldSize, unsigned long nSize)
{
    if (m_pHeader != NULL && m_pFieldData != NULL)
    {
        unsigned long nOffset = m_pHeader->m_nFieldDataCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }
        unsigned long nEnd = nSize + nOffset;
        if (nEnd >= m_nFieldDataAlloc)
        {
            m_nFieldDataAlloc = m_nFieldDataAllocInc + nOffset + nSize;
            m_nFieldDataAllocInc *= 2;
            unsigned char* pNew = new unsigned char[m_nFieldDataAlloc];
            memcpy(pNew, m_pFieldData, m_pHeader->m_nFieldDataCount);
            delete m_pFieldData;
            m_pFieldData = pNew;
        }
        if (nOffset != nOldOffset)
        {
            memcpy(m_pFieldData + nOffset, m_pFieldData + nOldOffset, nOldSize);
        }
        m_pHeader->m_nFieldDataCount = nEnd;
        return m_pFieldData + nOffset;
    }
    return NULL;
}

// PC 0x00A367E0
unsigned char* CResGFF::AddDataLayoutField(unsigned long nOldOffset, unsigned long nOldSize, unsigned long nSize)
{
    if (m_pHeader != NULL && m_pFieldIndices != NULL)
    {
        unsigned long nOffset = m_pHeader->m_nFieldIndicesCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }
        unsigned long nEnd = nSize + nOffset;
        if (nEnd >= m_nFieldIndicesAlloc)
        {
            m_nFieldIndicesAlloc = m_nFieldIndicesAllocInc + nOffset + nSize;
            m_nFieldIndicesAllocInc *= 2;
            unsigned char* pNew = new unsigned char[m_nFieldIndicesAlloc];
            memcpy(pNew, m_pFieldIndices, m_pHeader->m_nFieldIndicesCount);
            delete m_pFieldIndices;
            m_pFieldIndices = pNew;
        }
        if (nOffset != nOldOffset)
        {
            memcpy(m_pFieldIndices + nOffset, m_pFieldIndices + nOldOffset, nOldSize);
            m_nFieldIndicesLost += nOldSize;
        }
        m_pHeader->m_nFieldIndicesCount = nEnd;
        return m_pFieldIndices + nOffset;
    }
    return NULL;
}

// PC 0x00A368A0
unsigned char* CResGFF::AddDataLayoutList(unsigned long nOldOffset, unsigned long nOldSize, unsigned long nSize)
{
    if (m_pHeader != NULL && m_pListIndices != NULL)
    {
        unsigned long nOffset = m_pHeader->m_nListIndicesCount;
        if (nOffset == nOldOffset + nOldSize)
        {
            nOffset = nOldOffset;
        }
        unsigned long nEnd = nSize + nOffset;
        if (nEnd >= m_nListIndicesAlloc)
        {
            m_nListIndicesAlloc = m_nListIndicesAllocInc + nOffset + nSize;
            m_nListIndicesAllocInc *= 2;
            unsigned char* pNew = new unsigned char[m_nListIndicesAlloc];
            memcpy(pNew, m_pListIndices, m_pHeader->m_nListIndicesCount);
            delete m_pListIndices;
            m_pListIndices = pNew;
        }
        if (nOffset != nOldOffset)
        {
            memcpy(m_pListIndices + nOffset, m_pListIndices + nOldOffset, nOldSize);
            m_nListIndicesLost += nOldSize;
        }
        m_pHeader->m_nListIndicesCount = nEnd;
        return m_pListIndices + nOffset;
    }
    return NULL;
}

// PC 0x00A36960
int CResGFF::GetElementType(CResStruct* pStructure)
{
    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct == NULL)
    {
        return -1;
    }
    return pStruct->m_nType;
}

// PC 0x00A36980
unsigned long CResGFF::GetFieldCount(CResGFFStruct* pStruct)
{
    if (pStruct == NULL)
    {
        return 0xFFFFFFFF;
    }
    return pStruct->m_nFieldCount;
}

// PC 0x00A369A0
CResGFFField* CResGFF::GetField(CResGFFStruct* pStruct, unsigned long nIndex)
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
                    unsigned long nOffset = pStruct->m_nDataOrDataOffset + 4 * nIndex;
                    unsigned char* pIndices = m_pFieldIndices;
                    if (pIndices != NULL && nOffset + 4 <= m_pHeader->m_nFieldIndicesCount)
                    {
                        unsigned long nEntry = *(unsigned long*)(pIndices + nOffset);
                        if (m_pHeader != NULL && nEntry < m_pHeader->m_nFieldCount)
                        {
                            return pFields + nEntry;
                        }
                    }
                }
                else
                {
                    if (pStruct->m_nDataOrDataOffset < m_pHeader->m_nFieldCount)
                    {
                        return pFields + pStruct->m_nDataOrDataOffset;
                    }
                }
            }
        }
    }
    return NULL;
}

// PC 0x00A36A10
CResGFFField* CResGFF::GetField(CResStruct* pStructure, unsigned long nIndex)
{
    CResGFFStruct* pStruct = GetStruct(pStructure);
    if (pStruct != NULL)
    {
        CResGFFField* pFields = m_pFields;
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
                    if (m_pFieldIndices != NULL && pStruct->m_nDataOrDataOffset + 4 * nIndex + 4 <= m_pHeader->m_nFieldIndicesCount)
                    {
                        unsigned long nEntry = *(unsigned long*)(m_pFieldIndices + 4 * nIndex + pStruct->m_nDataOrDataOffset);
                        if (m_pHeader != NULL && nEntry < m_pHeader->m_nFieldCount)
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

// PC 0x00A36A90
unsigned long CResGFF::GetFieldByLabel(CResStruct* pStructure, const char* szLabel)
{
    if (szLabel == NULL || m_pLabels == NULL)
    {
        return 0xFFFFFFFF;
    }
    char szName[16];
    memset(szName, 0, sizeof(szName));
    strncpy(szName, szLabel, sizeof(szName));
    CResGFFLabel& label = *(CResGFFLabel*)szName;
    CResGFFStruct* pStruct = GetStruct(pStructure);
    unsigned long nCount = GetFieldCount(pStruct);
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
        CResGFFLabel* pLabel = &m_pLabels[pField->m_nLabelIndex];
        if (label.m_anName[0] == pLabel->m_anName[0] && label.m_anName[1] == pLabel->m_anName[1] &&
            label.m_anName[2] == pLabel->m_anName[2] && label.m_anName[3] == pLabel->m_anName[3])
        {
            return i;
        }
    }
    return 0xFFFFFFFF;
}

// PC 0x00A36B90
CResGFFField* CResGFF::AddField(CResStruct* pStructure, const char* szLabel, unsigned long nFieldType)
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
    if (nField >= m_nFieldsAlloc)
    {
        m_nFieldsAlloc = m_nFieldAllocInc + nField;
        m_nFieldAllocInc *= 2;
        CResGFFField* pNew = new CResGFFField[m_nFieldsAlloc];
        memcpy(pNew, m_pFields, sizeof(CResGFFField) * nField);
        delete m_pFields;
        m_pFields = pNew;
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
            pIndices = AddDataLayoutField(pStruct->m_nDataOrDataOffset, 4 * nCount, 4 * nCount + 4);
            if (pIndices == NULL)
            {
                return NULL;
            }
        }
        unsigned long* pEntry = (unsigned long*)(pIndices + 4 * nCount);
        *pEntry = nField;
        pStruct->m_nDataOrDataOffset = pIndices - m_pFieldIndices;
    }
    pStruct->m_nFieldCount = nCount + 1;
    m_pFields[nField].m_nLabelIndex = AddLabel(szLabel);
    m_pFields[nField].m_nType = nFieldType;
    m_pFields[nField].m_nDataOrDataOffset = 0xFFFFFFFF;
    return &m_pFields[nField];
}

// PC 0x00A36CB0
int CResGFF::GetFieldType(CResStruct* pStructure, const char* szLabel, unsigned long nIndex)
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

// PC 0x00A36CF0
BOOL CResGFF::GetList(CResList* pList, CResStruct* pStructure, const char* szLabel)
{
    if (pList == NULL || pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    unsigned long nField = GetFieldByLabel(pStructure, szLabel);
    CResGFFField* pField = GetField(pStructure, nField);
    unsigned long nSize;
    if (pField != NULL && pField->m_nType == RESGFF_FIELD_LIST && GetDataLayoutList(pField, nSize) != NULL && nSize >= 4)
    {
        pList->m_nStructIndex = pStructure->m_nStructIndex;
        strncpy(pList->m_szLabel, szLabel, sizeof(pList->m_szLabel));
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A36D70
unsigned long CResGFF::GetListCount(CResList* pList)
{
    unsigned long nSize;
    if (pList != NULL)
    {
        unsigned long nField = GetFieldByLabel((CResStruct*)pList, pList->m_szLabel);
        CResGFFField* pField = GetField((CResStruct*)pList, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_LIST)
        {
            unsigned long* pIndices = (unsigned long*)GetDataLayoutList(pField, nSize);
            if (pIndices != NULL && nSize >= 4)
            {
                return *pIndices;
            }
        }
    }
    return 0;
}

// PC 0x00A36DC0
BOOL CResGFF::GetListElement(CResStruct* pStructure, CResList* pList, unsigned long nIndex)
{
    if (pStructure == NULL || pList == NULL)
    {
        return FALSE;
    }
    unsigned long nField = GetFieldByLabel((CResStruct*)pList, pList->m_szLabel);
    CResGFFField* pField = GetField((CResStruct*)pList, nField);
    if (pField == NULL)
    {
        return FALSE;
    }
    if (pField->m_nType != RESGFF_FIELD_LIST)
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

// PC 0x00A36E40
BOOL CResGFF::GetStructFromStruct(CResStruct* pNewStruct, CResStruct* pParent, const char* szLabel)
{
    if (pNewStruct == NULL || pParent == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    unsigned long nField = GetFieldByLabel(pParent, szLabel);
    CResGFFField* pField = GetField(pParent, nField);
    if (pField != NULL && pField->m_nType == RESGFF_FIELD_STRUCT)
    {
        pNewStruct->m_nStructIndex = pField->m_nDataOrDataOffset;
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A36E90
unsigned char CResGFF::ReadFieldBYTE(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, unsigned char nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_BYTE)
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

// PC 0x00A36F00
unsigned short CResGFF::ReadFieldWORD(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, unsigned short nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_WORD)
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

// PC 0x00A36F70
short CResGFF::ReadFieldSHORT(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, short nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_SHORT)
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

// PC 0x00A36FE0
unsigned int CResGFF::ReadFieldDWORD(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, unsigned int nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_DWORD)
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

// PC 0x00A37050
int CResGFF::ReadFieldINT(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, int nDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_INT)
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

// PC 0x00A370C0
float CResGFF::ReadFieldFLOAT(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, float fDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_FLOAT)
        {
            bSuccess = TRUE;
            unsigned long nValue = pField->m_nDataOrDataOffset;
            return *(float*)&nValue;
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

// PC 0x00A37130
CResRef CResGFF::ReadFieldCResRef(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, const CResRef& cDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_CRESREF)
        {
            unsigned long nSize;
            unsigned char* pData = GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 1)
            {
                unsigned char nLength = *pData;
                if (nSize >= (unsigned long)nLength + 1)
                {
                    bSuccess = TRUE;
                    return CResRef(pData + 1, nLength);
                }
            }
            else
            {
                bSuccess = FALSE;
                return cDefault;
            }
        }
        else
        {
            bSuccess = FALSE;
            return cDefault;
        }
    }
    bSuccess = FALSE;
    return cDefault;
}

// PC 0x00A371F0
ECString CResGFF::ReadFieldCExoString(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, const ECString& sDefault)
{
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_CEXOSTRING)
        {
            unsigned long nSize;
            unsigned long* pData = (unsigned long*)GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 4)
            {
                unsigned long nLength = *pData;
                if (nSize < nLength + 4)
                {
                    bSuccess = FALSE;
                    return sDefault;
                }
                bSuccess = TRUE;
                return ECString((const char*)(pData + 1), nLength);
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

// PC 0x00A37300
TlkString CResGFF::ReadFieldCExoLocString(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, const TlkString& lsDefault)
{
    TlkString lsResult;
    if (pStructure != NULL && szLabel != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_CEXOLOCSTRING)
        {
            unsigned long nSize;
            unsigned long* pData = (unsigned long*)GetDataField(pField, nSize);
            if (pData != NULL && nSize >= 4)
            {
                unsigned long nRemaining = *pData;
                if (nSize < nRemaining + 4)
                {
                    bSuccess = FALSE;
                    return lsDefault;
                }
                pData++;
                lsResult.m_nStrRef = *pData;
                pData++;
                unsigned long nStrings = *pData;
                pData++;
                if (nStrings > 0)
                {
                    pData++;
                    unsigned long nLength = *pData;
                    pData++;
                    lsResult.SetString(ECString((const char*)pData, nLength));
                }
                bSuccess = TRUE;
                return lsResult;
            }
            else
            {
                bSuccess = FALSE;
                return lsDefault;
            }
        }
        else
        {
            bSuccess = FALSE;
            return lsDefault;
        }
    }
    else
    {
        bSuccess = FALSE;
        return lsDefault;
    }
}

// PC 0x00A374F0
void* CResGFF::ReadFieldVOID(CResStruct* pStructure, void* pBuffer, unsigned long nSize, const char* szLabel, BOOL& bSuccess, void* pDefault)
{
    if (pStructure != NULL && szLabel != NULL && pBuffer != NULL)
    {
        unsigned long nField = GetFieldByLabel(pStructure, szLabel);
        CResGFFField* pField = GetField(pStructure, nField);
        if (pField != NULL && pField->m_nType == RESGFF_FIELD_VOID)
        {
            unsigned long nAvailable;
            unsigned long* pData = (unsigned long*)GetDataField(pField, nAvailable);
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

// PC 0x00A375C0
BOOL CResGFF::AddList(CResList* pList, CResStruct* pStructure, const char* szLabel)
{
    if (pList == NULL || pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = AddField(pStructure, szLabel, RESGFF_FIELD_LIST);
    if (pField == NULL)
    {
        return FALSE;
    }
    unsigned char* pIndices = AddDataLayoutList(pField->m_nDataOrDataOffset, 0, 4);
    if (pIndices == NULL)
    {
        return FALSE;
    }
    pField->m_nDataOrDataOffset = pIndices - m_pListIndices;
    unsigned long* pCount = (unsigned long*)pIndices;
    *pCount = 0;
    pList->m_nStructIndex = pStructure->m_nStructIndex;
    strncpy(pList->m_szLabel, szLabel, sizeof(pList->m_szLabel));
    return TRUE;
}

// PC 0x00A37650
BOOL CResGFF::AddListElement(CResStruct* pStructure, CResList* pList, unsigned long nStructType)
{
    if (pList == NULL || pStructure == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    unsigned long nField = GetFieldByLabel((CResStruct*)pList, pList->m_szLabel);
    CResGFFField* pField = GetField((CResStruct*)pList, nField);
    if (pField == NULL || pField->m_nType != RESGFF_FIELD_LIST)
    {
        return FALSE;
    }
    unsigned long nSize;
    unsigned long* pIndices = (unsigned long*)GetDataLayoutList(pField, nSize);
    if (pIndices == NULL || nSize < 4)
    {
        return FALSE;
    }
    unsigned long nCount = *pIndices;
    if (nSize < 4 * nCount + 4)
    {
        return FALSE;
    }
    pIndices = (unsigned long*)AddDataLayoutList(pField->m_nDataOrDataOffset, 4 * nCount + 4, 4 * nCount + 8);
    if (pIndices == NULL)
    {
        return FALSE;
    }
    pField->m_nDataOrDataOffset = (unsigned char*)pIndices - m_pListIndices;
    int nStruct = AddStruct(nStructType);
    pStructure->m_nStructIndex = nStruct;
    if (nStruct == -1)
    {
        return FALSE;
    }
    *pIndices = nCount + 1;
    pIndices[nCount + 1] = pStructure->m_nStructIndex;
    return TRUE;
}

// PC 0x00A37730
BOOL CResGFF::AddStructToStruct(CResStruct* pNewStruct, CResStruct* pParent, const char* szLabel, unsigned long nStructType)
{
    if (pNewStruct == NULL || pParent == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = AddField(pParent, szLabel, RESGFF_FIELD_STRUCT);
    if (pField == NULL)
    {
        return FALSE;
    }
    int nStruct = AddStruct(nStructType);
    if (nStruct == -1)
    {
        return FALSE;
    }
    pField->m_nDataOrDataOffset = nStruct;
    pNewStruct->m_nStructIndex = nStruct;
    return TRUE;
}

// PC 0x00A377A0
BOOL CResGFF::WriteFieldBYTE(CResStruct* pStructure, unsigned char nValue, const char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = NULL;
    if (m_bReplaceExistingFields)
    {
        pField = GetField(pStructure, GetFieldByLabel(pStructure, szLabel));
    }
    if (pField == NULL)
    {
        pField = AddField(pStructure, szLabel, RESGFF_FIELD_BYTE);
        if (pField == NULL)
        {
            return FALSE;
        }
    }
    pField->m_nDataOrDataOffset = nValue;
    return TRUE;
}

// PC 0x00A37810
BOOL CResGFF::WriteFieldWORD(CResStruct* pStructure, unsigned short nValue, const char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = NULL;
    if (m_bReplaceExistingFields)
    {
        pField = GetField(pStructure, GetFieldByLabel(pStructure, szLabel));
    }
    if (pField == NULL)
    {
        pField = AddField(pStructure, szLabel, RESGFF_FIELD_WORD);
        if (pField == NULL)
        {
            return FALSE;
        }
    }
    pField->m_nDataOrDataOffset = nValue;
    return TRUE;
}

// PC 0x00A37880
BOOL CResGFF::WriteFieldDWORD(CResStruct* pStructure, unsigned long nValue, const char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = NULL;
    if (m_bReplaceExistingFields)
    {
        pField = GetField(pStructure, GetFieldByLabel(pStructure, szLabel));
    }
    if (pField == NULL)
    {
        pField = AddField(pStructure, szLabel, RESGFF_FIELD_DWORD);
        if (pField == NULL)
        {
            return FALSE;
        }
    }
    pField->m_nDataOrDataOffset = nValue;
    return TRUE;
}

// PC 0x00A378F0
BOOL CResGFF::WriteFieldINT(CResStruct* pStructure, int nValue, const char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = NULL;
    if (m_bReplaceExistingFields)
    {
        pField = GetField(pStructure, GetFieldByLabel(pStructure, szLabel));
    }
    if (pField == NULL)
    {
        pField = AddField(pStructure, szLabel, RESGFF_FIELD_INT);
        if (pField == NULL)
        {
            return FALSE;
        }
    }
    pField->m_nDataOrDataOffset = nValue;
    return TRUE;
}

// PC 0x00A37960
BOOL CResGFF::WriteFieldFLOAT(CResStruct* pStructure, float fValue, const char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = NULL;
    if (m_bReplaceExistingFields)
    {
        pField = GetField(pStructure, GetFieldByLabel(pStructure, szLabel));
    }
    if (pField == NULL)
    {
        pField = AddField(pStructure, szLabel, RESGFF_FIELD_FLOAT);
        if (pField == NULL)
        {
            return FALSE;
        }
    }
    pField->m_nDataOrDataOffset = *(unsigned long*)&fValue;
    return TRUE;
}

// PC 0x00A379D0
BOOL CResGFF::WriteFieldCExoString(CResStruct* pStructure, const ECString& sValue, const char* szLabel)
{
    if (pStructure == NULL || szLabel == NULL)
    {
        return FALSE;
    }
    if (m_bResourceLoaded)
    {
        InitializeForWriting();
    }
    CResGFFField* pField = NULL;
    if (m_bReplaceExistingFields)
    {
        pField = GetField(pStructure, GetFieldByLabel(pStructure, szLabel));
    }
    if (pField == NULL)
    {
        pField = AddField(pStructure, szLabel, RESGFF_FIELD_CEXOSTRING);
        if (pField == NULL)
        {
            return FALSE;
        }
    }
    unsigned long nLength = sValue.GetLength();
    unsigned long* pData = (unsigned long*)AddDataField(0xFFFFFFFF, 0, nLength + 4);
    if (pData == NULL)
    {
        return FALSE;
    }
    pField->m_nDataOrDataOffset = (unsigned char*)pData - m_pFieldData;
    *pData = nLength;
    memcpy(pData + 1, sValue.ToAnsi().c_str(), nLength);
    return TRUE;
}

// PC 0x00A37AB0
CResGFF::CResGFF(unsigned short nResType, const ECString& sFileType, const CResRef& cResRef)
{
    if (Utilities::GetUtilities() != NULL)
    {
        Utilities::GetLog()->DisableLogType(EC::LogType_FW_GFF);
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
    m_nStructAllocInc = STRUCT_STARTSIZE;
    m_nFieldAllocInc = FIELD_STARTSIZE;
    m_nLabelAllocInc = LABEL_STARTSIZE;
    m_nFieldDataAllocInc = DATAFIELD_STARTSIZE;
    m_nFieldIndicesAllocInc = DATALAYOUTFIELD_STARTSIZE;
    m_nListIndicesAllocInc = DATALAYOUTLIST_STARTSIZE;
    m_bLoaded = FALSE;
    m_bResourceLoaded = FALSE;
    m_bSelfDemanded = FALSE;
    m_bReplaceExistingFields = FALSE;
    *(unsigned long*)m_szFileType = RESGFF_BLANK_FILE_TYPE;
    strncpy(m_szFileType, sFileType.ToAnsi().c_str(), 3);
    m_cResRef = cResRef;
    ECString sName(cResRef.GetResRefStr());
    if (Utilities::GetFileNameAliasing()->HasExtension(sName) == false)
    {
        sName.append(1, L'.');
        sName += Utilities::GetFileNameAliasing()->GetResourceExtension(nResType);
    }
    m_Resource = WorldDatabase::DemandResource(sName);
    if (m_Resource.m_pResource != NULL)
    {
        m_pHeader = (CResGFFHeader*)m_Resource.GetData();
        if (m_pHeader->m_nFileType != RESGFF_FOURCC(m_szFileType) || m_pHeader->m_nVersion != RESGFF_FOURCC(VERSION))
        {
            m_pHeader = NULL;
        }
        else
        {
            if (m_pHeader->m_nStructCount != 0)
            {
                m_pStructs = (CResGFFStruct*)(m_pHeader->m_nStructOffset + (unsigned char*)m_Resource.GetData());
            }
            if (m_pHeader->m_nFieldCount != 0)
            {
                m_pFields = (CResGFFField*)(m_pHeader->m_nFieldOffset + (unsigned char*)m_Resource.GetData());
            }
            if (m_pHeader->m_nLabelCount != 0)
            {
                m_pLabels = (CResGFFLabel*)(m_pHeader->m_nLabelOffset + (unsigned char*)m_Resource.GetData());
            }
            if (m_pHeader->m_nFieldDataCount != 0)
            {
                m_pFieldData = m_pHeader->m_nFieldDataOffset + (unsigned char*)m_Resource.GetData();
            }
            if (m_pHeader->m_nFieldIndicesCount != 0)
            {
                m_pFieldIndices = m_pHeader->m_nFieldIndicesOffset + (unsigned char*)m_Resource.GetData();
            }
            if (m_pHeader->m_nListIndicesCount != 0)
            {
                m_pListIndices = m_pHeader->m_nListIndicesOffset + (unsigned char*)m_Resource.GetData();
            }
            m_bResourceLoaded = TRUE;
            m_bLoaded = TRUE;
            m_bSelfDemanded = TRUE;
        }
    }
}
