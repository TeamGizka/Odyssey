#include "twodimarray.h"
#include "exoresman.h"

#include <stdio.h>
#include <string.h>
// PC 0x00413100  Xbox 0x00144340
int C2DA::GetColumnIndex(const CExoString& sColumnLabel)
{
    int i;

    if (m_bPacked)
    {
        for (i = 0; i < m_nNumColumns; i++)
        {
            if (stricmp(&m_pLabelData[m_pColumnLabelOffsets[i]],
                         sColumnLabel.CStr()) == 0)
            {
                return i;
            }
        }
    }
    else
    {
        for (i = 0; i < m_nNumColumns; i++)
        {
            if (m_pColumnLabels[i].CompareNoCase(sColumnLabel))
            {
                return i;
            }
        }
    }

    return -1;
}
// PC 0x00413190  Xbox 0x001443D0
BOOL C2DA::GetCExoStringEntry(int nRow, int nColumn, CExoString* psEntry)
{
    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 ||
        nColumn >= m_nNumColumns)
    {
        *psEntry = m_sDefault;
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        return (*psEntry = m_pEntryData + nOffset)[0] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *psEntry = "";
        return FALSE;
    }

    *psEntry = m_ppEntries[nRow][nColumn];
    return psEntry->GetLength() > 0;
}
// PC 0x00413270  Xbox 0x001444B0
BOOL C2DA::GetCExoStringEntry(int nRow, const CExoString& sColumn,
                              CExoString* psEntry)
{
    int nColumn = GetColumnIndex(sColumn);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        *psEntry = m_sDefault;
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        return (*psEntry = m_pEntryData + nOffset)[0] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *psEntry = "";
        return FALSE;
    }

    *psEntry = m_ppEntries[nRow][nColumn];
    return psEntry->GetLength() > 0;
}
// PC 0x00413350  Xbox 0x00144590
BOOL C2DA::GetFLOATEntry(int nRow, int nColumn, float* pfEntry)
{
    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 ||
        nColumn >= m_nNumColumns)
    {
        *pfEntry = m_sDefault.AsFLOAT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pfEntry = 0.0f;
        sscanf(m_pEntryData + nOffset, "%f", pfEntry);
        return m_pEntryData[nOffset] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *pfEntry = 0.0f;
        return FALSE;
    }

    *pfEntry = m_ppEntries[nRow][nColumn].AsFLOAT();
    return TRUE;
}
// PC 0x00413430  Xbox 0x00144670
BOOL C2DA::GetFLOATEntry(int nRow, const CExoString& sColumn, float* pfEntry)
{
    int nColumn = GetColumnIndex(sColumn);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        *pfEntry = m_sDefault.AsFLOAT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pfEntry = 0.0f;
        sscanf(m_pEntryData + nOffset, "%f", pfEntry);
        return m_pEntryData[nOffset] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *pfEntry = 0.0f;
        return FALSE;
    }

    *pfEntry = m_ppEntries[nRow][nColumn].AsFLOAT();
    return TRUE;
}
// PC 0x00413510  Xbox 0x00144750
BOOL C2DA::GetINTEntry(int nRow, int nColumn, int* pnEntry)
{
    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 ||
        nColumn >= m_nNumColumns)
    {
        *pnEntry = m_sDefault.AsINT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pnEntry = 0;
        sscanf(m_pEntryData + nOffset, "%i", pnEntry);
        return m_pEntryData[nOffset] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *pnEntry = 0;
        return FALSE;
    }

    if (m_ppEntries[nRow][nColumn].GetLength() > 2 &&
        m_ppEntries[nRow][nColumn].CStr()[0] == '0' &&
        (m_ppEntries[nRow][nColumn].CStr()[1] == 'x' ||
         m_ppEntries[nRow][nColumn].CStr()[1] == 'X'))
    {
        sscanf(m_ppEntries[nRow][nColumn].CStr(), "%x", pnEntry);
        return TRUE;
    }

    *pnEntry = m_ppEntries[nRow][nColumn].AsINT();
    return TRUE;
}
// PC 0x00413660  Xbox 0x001448A0
BOOL C2DA::GetINTEntry(int nRow, const CExoString& sColumn, int* pnEntry)
{
    int nColumn = GetColumnIndex(sColumn);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        *pnEntry = m_sDefault.AsINT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pnEntry = 0;
        sscanf(m_pEntryData + nOffset, "%i", pnEntry);
        return m_pEntryData[nOffset] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *pnEntry = 0;
        return FALSE;
    }

    if (m_ppEntries[nRow][nColumn].GetLength() > 2 &&
        m_ppEntries[nRow][nColumn].CStr()[0] == '0' &&
        (m_ppEntries[nRow][nColumn].CStr()[1] == 'x' ||
         m_ppEntries[nRow][nColumn].CStr()[1] == 'X'))
    {
        sscanf(m_ppEntries[nRow][nColumn].CStr(), "%x", pnEntry);
        return TRUE;
    }

    *pnEntry = m_ppEntries[nRow][nColumn].AsINT();
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetBlankEntry(int nRow, int nColumn)
{
    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = "";
    return TRUE;
}
// PC 0x004137B0  Xbox 0x001449F0
unsigned long C2DA::GetNextLineLength(char* pData, unsigned long nSize)
{
    unsigned long nLength;

    for (nLength = 0; nLength < nSize; nLength++)
    {
        if (*pData == '\n' || *pData == '\r')
        {
            break;
        }

        pData++;
    }

    return nLength;
}
// PC 0x004137E0  Xbox 0x00144A20
BOOL C2DA::GetNextToken(char** ppData, unsigned long* pnSize, char* szToken,
                        unsigned long* pnSkipped)
{
    if (*pnSize == 0)
    {
        *szToken = 0;
        return FALSE;
    }

    char* pData = *ppData;
    unsigned long nCount = 0;
    unsigned long nSkipped = 0;

    if (*pData == 0)
    {
        pData++;
    }

    while (nSkipped < *pnSize && *pData == ' ' || *pData == '\t')
    {
        pData++;
        nSkipped++;
    }

    *pnSkipped = nSkipped;
    *pnSize -= nSkipped;

    if (*pData == '"')
    {
        pData++;

        while (nCount < *pnSize)
        {
            if (*pData == 0 || *pData == '"')
            {
                break;
            }

            *szToken++ = *pData++;
            nCount++;
        }

        if (*pData == '"')
        {
            pData++;
            nCount++;
        }
    }
    else
    {
        while (nCount < *pnSize)
        {
            if (*pData == 0 || *pData == ' ' || *pData == '\t' ||
                *pData == '\n' || *pData == '\r')
            {
                break;
            }

            *szToken++ = *pData++;
            nCount++;
        }
    }

    *ppData = pData;
    *pnSize -= nCount;
    *szToken = 0;

    return nCount > 0;
}
// PC 0x00413CC0  Xbox 0x00145340
C2DA::C2DA(CResRef cResRef, BOOL bRequest)
{
    m_ppEntries = NULL;
    m_pRowLabels = NULL;
    m_pColumnLabels = NULL;
    m_nNumRows = 0;
    m_nNumColumns = 0;
    m_sDefault = "";
    m_bLoaded = FALSE;
    m_bPacked = FALSE;
    m_pEntryData = NULL;
    m_pEntryOffsets = NULL;
    m_pRowLabelOffsets = NULL;
    m_pColumnLabelOffsets = NULL;
    m_pLabelData = NULL;
    SetResRef(cResRef, bRequest);
}
// PC 0x00413D80  Xbox 0x00145400
C2DA::~C2DA()
{
    Unload2DArray();
}
// PC 0x00413DE0  Xbox 0x00145460
BOOL C2DA::GetCExoStringEntry(const CExoString& sRow, const CExoString& sColumn,
                              CExoString* psEntry)
{
    int nRow = GetRowIndex(sRow);
    int nColumn = GetColumnIndex(sColumn);

    if (nRow == -1 || nColumn == -1)
    {
        *psEntry = m_sDefault;
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        return (*psEntry = m_pEntryData + nOffset)[0] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *psEntry = "";
        return FALSE;
    }

    *psEntry = m_ppEntries[nRow][nColumn];
    return psEntry->GetLength() > 0;
}
// PC 0x00413EC0
BOOL C2DA::GetCExoStringEntry(const CExoString& sRow, int nColumn,
                              CExoString* psEntry)
{
    int nRow = GetRowIndex(sRow);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        *psEntry = m_sDefault;
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        return (*psEntry = m_pEntryData + nOffset)[0] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *psEntry = "";
        return FALSE;
    }

    *psEntry = m_ppEntries[nRow][nColumn];
    return psEntry->GetLength() > 0;
}
// PC 0x00413FA0  Xbox 0x00145540
BOOL C2DA::GetFLOATEntry(const CExoString& sRow, const CExoString& sColumn,
                         float* pfEntry)
{
    int nRow = GetRowIndex(sRow);
    int nColumn = GetColumnIndex(sColumn);

    if (nRow == -1 || nColumn == -1)
    {
        *pfEntry = m_sDefault.AsFLOAT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pfEntry = 0.0f;
        sscanf(m_pEntryData + nOffset, "%f", pfEntry);
        return m_pEntryData[nOffset] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *pfEntry = 0.0f;
        return FALSE;
    }

    *pfEntry = m_ppEntries[nRow][nColumn].AsFLOAT();
    return TRUE;
}
// PC 0x00414080
BOOL C2DA::GetFLOATEntry(const CExoString& sRow, int nColumn, float* pfEntry)
{
    int nRow = GetRowIndex(sRow);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        *pfEntry = m_sDefault.AsFLOAT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pfEntry = 0.0f;
        sscanf(m_pEntryData + nOffset, "%f", pfEntry);
    }
    else
    {
        *pfEntry = m_ppEntries[nRow][nColumn].AsFLOAT();
    }

    return TRUE;
}
// PC 0x00414110  Xbox 0x00145620
BOOL C2DA::GetINTEntry(const CExoString& sRow, const CExoString& sColumn,
                       int* pnEntry)
{
    int nRow = GetRowIndex(sRow);
    int nColumn = GetColumnIndex(sColumn);

    if (nRow == -1 || nColumn == -1)
    {
        *pnEntry = m_sDefault.AsINT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pnEntry = 0;
        sscanf(m_pEntryData + nOffset, "%i", pnEntry);
        return m_pEntryData[nOffset] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *pnEntry = 0;
        return FALSE;
    }

    if (m_ppEntries[nRow][nColumn].GetLength() > 2 &&
        m_ppEntries[nRow][nColumn].CStr()[0] == '0' &&
        (m_ppEntries[nRow][nColumn].CStr()[1] == 'x' ||
         m_ppEntries[nRow][nColumn].CStr()[1] == 'X'))
    {
        sscanf(m_ppEntries[nRow][nColumn].CStr(), "%x", pnEntry);
        return TRUE;
    }

    *pnEntry = m_ppEntries[nRow][nColumn].AsINT();
    return TRUE;
}
// PC 0x00414260  Xbox 0x00145770
BOOL C2DA::GetINTEntry(const CExoString& sRow, int nColumn, int* pnEntry)
{
    int nRow = GetRowIndex(sRow);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        *pnEntry = m_sDefault.AsINT();
        return FALSE;
    }

    if (m_bPacked)
    {
        int nOffset = m_pEntryOffsets[nColumn + nRow * m_nNumColumns];

        *pnEntry = 0;
        sscanf(m_pEntryData + nOffset, "%i", pnEntry);
        return m_pEntryData[nOffset] != 0;
    }

    if (m_ppEntries[nRow][nColumn] == "")
    {
        *pnEntry = 0;
        return FALSE;
    }

    if (m_ppEntries[nRow][nColumn].GetLength() > 2 &&
        m_ppEntries[nRow][nColumn].CStr()[0] == '0' &&
        (m_ppEntries[nRow][nColumn].CStr()[1] == 'x' ||
         m_ppEntries[nRow][nColumn].CStr()[1] == 'X'))
    {
        sscanf(m_ppEntries[nRow][nColumn].CStr(), "%x", pnEntry);
        return TRUE;
    }

    *pnEntry = m_ppEntries[nRow][nColumn].AsINT();
    return TRUE;
}
// PC 0x004143B0  Xbox 0x001458C0
BOOL C2DA::Load2DArray()
{
    unsigned long nSize;
    char* pData;
    char* pLine;
    unsigned long nLine;
    unsigned long nSkipped;
    unsigned long nOffset;
    char* pRow;
    unsigned long nRowSize;
    int nColumn;
    char szToken[256];
    int i;

    Unload2DArray();

    if (!m_pRes->Demand())
    {
        return FALSE;
    }

    pData = (char*)m_pRes->Get2DADataPtr();
    nSize = m_pRes->Get2DASize();
    BOOL bPacked = m_pRes->m_bPacked;
    m_bPacked = bPacked;

    SkipNewLines(&pData, &nSize);

    pLine = pData;

    nRowSize = GetNextLineLength(pData, nSize);
    nLine = nRowSize;

    GetNextToken(&pLine, &nLine, szToken, &nSkipped);
    strupr(szToken);

    if (strcmp(szToken, "DEFAULT:") == 0)
    {
        GetNextToken(&pLine, &nLine, szToken, &nSkipped);
        m_sDefault = szToken;
        pData = pLine;
        nSize -= nRowSize;
    }
    else if (strcmp(szToken, "DEFAULT") == 0)
    {
        GetNextToken(&pLine, &nLine, szToken, &nSkipped);

        if (szToken[0] == ':')
        {
            if (strlen(szToken + 1) < 1)
            {
                GetNextToken(&pLine, &nLine, szToken, &nSkipped);
                m_sDefault = szToken;
            }
            else
            {
                m_sDefault = szToken + 1;
            }
        }
        else
        {
            m_sDefault = szToken;
        }

        nSize -= nRowSize;
    }

    SkipNewLines(&pData, &nSize);

    m_nNumColumns = 0;
    pLine = pData;
    nLine = GetNextLineLength(pData, nSize);

    while (GetNextToken(&pLine, &nLine, szToken, &nSkipped))
    {
        m_nNumColumns++;
    }

    if (m_nNumColumns <= 0)
    {
        m_bLoaded = TRUE;
        Unload2DArray();
        return FALSE;
    }

    if (m_bPacked)
    {
        m_pLabelData = pData;
        m_pColumnLabelOffsets = new unsigned short[m_nNumColumns];

        nOffset = 0;

        for (i = 0; i < m_nNumColumns; i++)
        {
            m_pColumnLabelOffsets[i] = (unsigned short)nOffset;

            while (pData[nOffset] != '\t' && pData[nOffset] != 0)
            {
                nOffset++;
            }

            pData[nOffset++] = 0;
        }

        nOffset++;
        m_nNumRows = *(int*)(pData + nOffset);
        nOffset += 4;
        m_pRowLabelOffsets = new unsigned short[m_nNumRows];

        for (i = 0; i < m_nNumRows; i++)
        {
            m_pRowLabelOffsets[i] = (unsigned short)nOffset;

            while (pData[nOffset] != '\t' && pData[nOffset] != 0)
            {
                nOffset++;
            }

            pData[nOffset++] = 0;
        }

        pData += nOffset;
        m_pEntryOffsets = (unsigned short*)pData;
        pData += (m_nNumRows * m_nNumColumns + 1) * sizeof(unsigned short);
        m_pEntryData = pData;
    }
    else
    {
        m_pColumnLabels = new CExoString[m_nNumColumns];

        if (m_pColumnLabels == NULL)
        {
            m_bLoaded = TRUE;
            Unload2DArray();
            return FALSE;
        }

        i = 0;

        while (GetNextToken(&pData, &nSize, szToken, &nSkipped))
        {
            m_pColumnLabels[i] = strlwr(szToken);
            i++;
        }

        SkipNewLines(&pData, &nSize);

        m_nNumRows = 0;
        pRow = pData;
        nRowSize = nSize;

        if (nSize != 0)
        {
            do
            {
                nLine = GetNextLineLength(pData, nSize);
                pData += nLine;
                nSize -= nLine;
                SkipNewLines(&pData, &nSize);
                m_nNumRows++;
            } while (nSize != 0);
        }

        pData = pRow;
        nSize = nRowSize;

        if (m_nNumRows == 0)
        {
            m_bLoaded = TRUE;
            m_pRes->Release();
            return TRUE;
        }

        m_pRowLabels = new CExoString[m_nNumRows];

        if (m_pRowLabels == NULL)
        {
            m_bLoaded = TRUE;
            Unload2DArray();
            return FALSE;
        }

        m_ppEntries = new CExoString*[m_nNumRows];

        if (m_pRowLabels == NULL)
        {
            m_bLoaded = TRUE;
            Unload2DArray();
            return FALSE;
        }

        for (i = 0; i < m_nNumRows; i++)
        {
            m_ppEntries[i] = new CExoString[m_nNumColumns];

            if (m_ppEntries[i] == NULL)
            {
                m_bLoaded = TRUE;
                Unload2DArray();
                return FALSE;
            }
        }

        if (nSize != 0)
        {
            i = 0;

            do
            {
                nLine = GetNextLineLength(pData, nSize);
                pRow = pData;
                nRowSize = nSize;
                GetNextToken(&pRow, &nRowSize, szToken, &nSkipped);
                m_pRowLabels[i] = strlwr(szToken);

                for (nColumn = 0; nColumn < m_nNumColumns;)
                {
                    if (GetNextToken(&pRow, &nRowSize, szToken, &nSkipped))
                    {
                        if (strcmp(szToken, "****") == 0)
                        {
                            m_ppEntries[i][nColumn++] = "";
                        }
                        else
                        {
                            m_ppEntries[i][nColumn++] = szToken;
                        }
                    }
                    else
                    {
                        m_ppEntries[i][nColumn++] = m_sDefault;
                    }
                }

                pData += nLine;
                nSize -= nLine;
                SkipNewLines(&pData, &nSize);
                i++;
            } while (nSize != 0);
        }

        m_pRes->Release();
    }

    m_bLoaded = TRUE;
    return TRUE;
}
// PC 0x004138B0  Xbox 0x00144AF0
int C2DA::GetRowIndex(const CExoString& sRowLabel)
{
    int i;

    if (m_bPacked)
    {
        for (i = 0; i < m_nNumRows; i++)
        {
            if (stricmp(&m_pLabelData[m_pRowLabelOffsets[i]],
                         sRowLabel.CStr()) == 0)
            {
                return i;
            }
        }
    }
    else
    {
        for (i = 0; i < m_nNumRows; i++)
        {
            if (m_pRowLabels[i].CompareNoCase(sRowLabel))
            {
                return i;
            }
        }
    }

    return -1;
}
// PC 0x00413940  Xbox 0x00144B80
BOOL C2DA::SkipNewLines(char** ppData, unsigned long* pnSize)
{
    unsigned long nSize = *pnSize;
    unsigned long nSkipped = 0;
    unsigned long nCount = 0;
    char* pData = *ppData;

    while (nSkipped < *pnSize)
    {
        if (*pData != '\n' && *pData != '\r' && *pData != ' ' && *pData != '\t')
        {
            break;
        }

        nSkipped = nCount;

        while (nSkipped < *pnSize && (*pData == '\n' || *pData == '\r'))
        {
            pData++;
            nSkipped++;
        }

        nCount = nSkipped;

        while (nCount < *pnSize && (*pData == ' ' || *pData == '\t'))
        {
            pData++;
            nCount++;
        }

        if (nCount == nSize)
        {
            nSkipped = nCount;
            break;
        }
    }

    *ppData += nSkipped;
    *pnSize -= nSkipped;

    return nSkipped > 0;
}

static unsigned long GetLineLength(char* pData, unsigned long nSize)
{
    unsigned long nLength;

    for (nLength = 0; nLength < nSize; nLength++)
    {
        if (*pData == '\n' || *pData == '\r')
        {
            break;
        }

        pData++;
    }

    return nLength;
}
// PC 0x004139E0  Xbox 0x00144C20
void C2DA::Unload2DArray()
{
    int i;

    if (m_bLoaded)
    {
        if (m_ppEntries)
        {
            for (i = 0; i < m_nNumRows; i++)
            {
                delete[] m_ppEntries[i];
            }

            delete[] m_ppEntries;
            m_ppEntries = NULL;
        }

        if (m_pColumnLabels)
        {
            delete[] m_pColumnLabels;
            m_pColumnLabels = NULL;
        }

        if (m_pRowLabels)
        {
            delete[] m_pRowLabels;
            m_pRowLabels = NULL;
        }

        m_nNumRows = 0;
        m_nNumColumns = 0;
        m_sDefault = "";
        m_pRes->Release();
        m_bLoaded = FALSE;
        m_bPacked = FALSE;
        m_pEntryData = NULL;
        m_pEntryOffsets = NULL;
        delete[] m_pRowLabelOffsets;
        m_pRowLabelOffsets = NULL;
        delete[] m_pColumnLabelOffsets;
        m_pColumnLabelOffsets = NULL;
        m_pLabelData = NULL;
    }
}
// Dead code: not in the PC executable
// Xbox 0x00144D20
BOOL C2DA::SaveBinary2da(char* sFileName)
{
    int nRow;
    int nColumn;
    int nEntry;
    int nNumEntries;
    int nNumStrings;
    int* pStringIndices;
    int* pStringOffsets;
    int nDataSize;
    CExoString* pStrings;
    FILE* pFile;

    if (!m_bLoaded)
    {
        return FALSE;
    }

    nNumEntries = m_nNumRows * m_nNumColumns;
    pStrings = new CExoString[nNumEntries];
    nNumStrings = 0;
    pStringIndices = new int[m_nNumRows * m_nNumColumns];
    pStringOffsets = new int[m_nNumRows * m_nNumColumns];

    for (nRow = 0; nRow < m_nNumRows; nRow++)
    {
        for (nColumn = 0; nColumn < m_nNumColumns; nColumn++)
        {
            for (nEntry = 0; nEntry < nNumStrings; nEntry++)
            {
                if (pStrings[nEntry] == m_ppEntries[nRow][nColumn])
                {
                    break;
                }
            }

            if (nEntry == nNumStrings)
            {
                pStrings[nNumStrings++] = m_ppEntries[nRow][nColumn];
            }

            pStringIndices[nRow * m_nNumColumns + nColumn] = nEntry;
        }
    }

    nDataSize = 0;
    for (nEntry = 0; nEntry < nNumStrings; nEntry++)
    {
        pStringOffsets[nEntry] = nDataSize;
        nDataSize += strlen(pStrings[nEntry].CStr()) + 1;
    }

    if (nDataSize >= 0x10000)
    {
        delete[] pStrings;
        delete[] pStringIndices;
        delete[] pStringOffsets;
        return FALSE;
    }

    pFile = fopen(sFileName, "wb");
    if (!pFile)
    {
        delete[] pStrings;
        delete[] pStringIndices;
        delete[] pStringOffsets;
        return FALSE;
    }

    fprintf(pFile, "2DA ");
    fprintf(pFile, "V2.b");
    fprintf(pFile, "\n");
    if (m_sDefault[0])
    {
        fprintf(pFile, "DEFAULT: %s\n", m_sDefault.CStr());
    }

    for (nColumn = 0; nColumn < m_nNumColumns; nColumn++)
    {
        fprintf(pFile, "%s\t", m_pColumnLabels[nColumn].CStr());
    }
    fprintf(pFile, "%c", 0);

    fwrite(&m_nNumRows, 4, 1, pFile);
    for (nRow = 0; nRow < m_nNumRows; nRow++)
    {
        fprintf(pFile, "%s\t", m_pRowLabels[nRow].CStr());
    }

    for (nRow = 0; nRow < m_nNumRows; nRow++)
    {
        for (nColumn = 0; nColumn < m_nNumColumns; nColumn++)
        {
            fwrite(&pStringOffsets[pStringIndices[nRow * m_nNumColumns + nColumn]],
                   2, 1, pFile);
        }
    }
    fwrite(&nDataSize, 2, 1, pFile);

    for (nEntry = 0; nEntry < nNumStrings; nEntry++)
    {
        if (pStrings[nEntry][0])
        {
            fprintf(pFile, "%s", pStrings[nEntry].CStr());
        }
        fprintf(pFile, "%c", 0);
    }

    fclose(pFile);
    delete[] pStrings;
    delete[] pStringIndices;
    delete[] pStringOffsets;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetCExoStringEntry(int nRow, int nColumn, const CExoString& sValue)
{
    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = sValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetCExoStringEntry(const CExoString& sRow, const CExoString& sColumn, const CExoString& sValue)
{
    int nRow = GetRowIndex(sRow);
    int nColumn = GetColumnIndex(sColumn);

    if (nRow == -1 || nColumn == -1)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = sValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetCExoStringEntry(int nRow, const CExoString& sColumn, const CExoString& sValue)
{
    int nColumn = GetColumnIndex(sColumn);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = sValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetCExoStringEntry(const CExoString& sRow, int nColumn, const CExoString& sValue)
{
    int nRow = GetRowIndex(sRow);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = sValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetFLOATEntry(int nRow, int nColumn, float fValue)
{
    char szValue[32];

    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    sprintf(szValue, "%f", fValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetFLOATEntry(const CExoString& sRow, const CExoString& sColumn, float fValue)
{
    char szValue[32];
    int nRow = GetRowIndex(sRow);
    int nColumn = GetColumnIndex(sColumn);

    if (nRow == -1 || nColumn == -1)
    {
        return FALSE;
    }

    sprintf(szValue, "%f", fValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetFLOATEntry(int nRow, const CExoString& sColumn, float fValue)
{
    char szValue[32];
    int nColumn = GetColumnIndex(sColumn);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        return FALSE;
    }

    sprintf(szValue, "%f", fValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetFLOATEntry(const CExoString& sRow, int nColumn, float fValue)
{
    char szValue[32];
    int nRow = GetRowIndex(sRow);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    sprintf(szValue, "%f", fValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetINTEntry(const CExoString& sRow, const CExoString& sColumn, int nValue)
{
    char szValue[32];
    int nRow = GetRowIndex(sRow);
    int nColumn = GetColumnIndex(sColumn);

    if (nRow == -1 || nColumn == -1)
    {
        return FALSE;
    }

    sprintf(szValue, "%i", nValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetINTEntry(const CExoString& sRow, int nColumn, int nValue)
{
    char szValue[32];
    int nRow = GetRowIndex(sRow);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    sprintf(szValue, "%i", nValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetINTEntry(int nRow, int nColumn, int nValue)
{
    char szValue[32];

    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    sprintf(szValue, "%i", nValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetINTEntry(int nRow, const CExoString& sColumn, int nValue)
{
    char szValue[32];
    int nColumn = GetColumnIndex(sColumn);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        return FALSE;
    }

    sprintf(szValue, "%i", nValue);
    m_ppEntries[nRow][nColumn] = szValue;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetBlankEntry(const CExoString& sRow, const CExoString& sColumn)
{
    int nRow = GetRowIndex(sRow);
    int nColumn = GetColumnIndex(sColumn);

    if (nRow == -1 || nColumn == -1)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = "";
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetBlankEntry(int nRow, const CExoString& sColumn)
{
    int nColumn = GetColumnIndex(sColumn);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = "";
    return TRUE;
}
// Dead code: not in the PC executable
BOOL C2DA::SetBlankEntry(const CExoString& sRow, int nColumn)
{
    int nRow = GetRowIndex(sRow);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        return FALSE;
    }

    m_ppEntries[nRow][nColumn] = "";
    return TRUE;
}
