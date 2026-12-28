#include "exo2da.h"
#include "exoresman.h"
#include "cexcelreader.h"

#include <new>
#include <stdio.h>
#include <string.h>

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00658AA0
C2DA::C2DA(CResRef cResRef, BOOL bSetAutoRequest)
{
    Construct();
    SetResRef(cResRef, bSetAutoRequest);
}

// PC 0x00658B90
C2DA::C2DA()
{
    Construct();
}

// PC 0x006599A0
C2DA::~C2DA()
{
    Destruct();
}

// PC 0x00657F30
void C2DA::Construct()
{
    m_nNumRows = 0;
    m_nNumColumns = 0;
    m_sDefaultValue = "";
    m_bLoaded = FALSE;
    m_bPacked = FALSE;
    m_bDemanded = FALSE;
    m_pArrayData = NULL;
    m_pRowLabel = NULL;
    m_pColumnLabel = NULL;
    m_sLastRowLabel = "";
    m_sLastColumnLabel = "";
    m_pRowLabelStrings = NULL;
    m_pColumnLabelStrings = NULL;
    m_pEntryOffsets = NULL;
    m_pEntryData = NULL;
    m_pPackedData = NULL;
    m_nLastRowIndex = -1;
}

// PC 0x00658C50
void C2DA::Destruct()
{
    if (m_bLoaded)
    {
        if (!m_bPacked)
        {
            if (m_pArrayData != NULL)
            {
                delete[] m_pArrayData;
            }

            m_pArrayData = NULL;
            m_pRowLabel = NULL;
            m_pColumnLabel = NULL;
        }
        else
        {
            if (m_bOwnsPackedData)
            {
                delete[] m_pPackedData;
                m_pPackedData = NULL;
            }
            else
            {
                EXOASSERT(m_pPackedData == NULL);
                delete[] m_pRowLabelStrings;
                delete[] m_pColumnLabelStrings;
            }

            m_pRowLabelStrings = NULL;
            m_pColumnLabelStrings = NULL;
            m_pEntryOffsets = NULL;
            m_pEntryData = NULL;
        }
    }

    m_bLoaded = FALSE;
    m_sDefaultValue = "";
    m_nNumRows = 0;
    m_nNumColumns = 0;
    m_bPacked = FALSE;
    m_bOwnsPackedData = FALSE;
    m_sLastRowLabel = "";
    m_sLastColumnLabel = "";
    m_nLastRowIndex = -1;

    if (m_bDemanded)
    {
        m_pRes->Release();
        m_bDemanded = FALSE;
        m_cResRef = "";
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

// PC 0x00658D60
void C2DA::CopyAsFixed(const I2DAProducer* pProducer)
{
    Destruct();
    int nNumRows = pProducer->GetNumRows();
    int nNumColumns = pProducer->GetNumColumns();
    CExoString sEntry;
    int nLabelSize = 0;
    int nEntrySize = 0;
    int nRow;
    int nColumn;
    unsigned int nLength;

    for (nRow = 0; nRow < nNumRows; nRow++)
    {
        pProducer->GetRowLabel(nRow, &sEntry);
        nLabelSize += sEntry.GetLength() + 1;
    }

    for (nColumn = 0; nColumn < nNumColumns; nColumn++)
    {
        pProducer->GetColumnLabel(nColumn, &sEntry);
        nLabelSize += sEntry.GetLength() + 1;
    }

    for (nRow = 0; nRow < nNumRows; nRow++)
    {
        for (nColumn = 0; nColumn < nNumColumns; nColumn++)
        {
            pProducer->GetCExoStringEntry(nRow, nColumn, &sEntry);
            nEntrySize += sEntry.GetLength() + 1;
        }
    }

    int nPackedSize = nLabelSize + nEntrySize +
                      sizeof(unsigned short) * (nNumColumns * (nNumRows + 2) + 2 * nNumRows);
    m_pPackedData = new char[nPackedSize];
    if (m_pPackedData == NULL)
    {
        EXOASSERTMSG(FALSE, "Could not copy 2DA");
    }
    else
    {
        m_pRowLabelStrings = (char**)m_pPackedData;
        m_pColumnLabelStrings = (char**)(m_pPackedData + sizeof(char*) * nNumRows);
        m_bPacked = TRUE;
        m_bOwnsPackedData = TRUE;

        char* pLabels = (char*)(m_pColumnLabelStrings + nNumColumns);

        m_pEntryOffsets = (unsigned short*)(pLabels + nLabelSize);
        m_nNumRows = nNumRows;
        m_nNumColumns = nNumColumns;
        m_pEntryData = (char*)(m_pEntryOffsets + nNumRows * nNumColumns);

        int nOffset = 0;

        for (nRow = 0; nRow < nNumRows; nRow++)
        {
            pProducer->GetRowLabel(nRow, &sEntry);
            nLength = sEntry.GetLength();
            memcpy(pLabels + nOffset, sEntry.CStr(), nLength);
            pLabels[nOffset + nLength] = 0;
            m_pRowLabelStrings[nRow] = pLabels + nOffset;
            nOffset += nLength + 1;
        }

        for (nColumn = 0; nColumn < nNumColumns; nColumn++)
        {
            pProducer->GetColumnLabel(nColumn, &sEntry);
            nLength = sEntry.GetLength();
            memcpy(pLabels + nOffset, sEntry.CStr(), nLength);
            pLabels[nOffset + nLength] = 0;
            m_pColumnLabelStrings[nColumn] = pLabels + nOffset;
            nOffset += nLength + 1;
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
        EXOASSERT(nOffset == nLabelSize);

        unsigned short nEntryOffset = 0;

        for (nRow = 0; nRow < nNumRows; nRow++)
        {
            for (nColumn = 0; nColumn < nNumColumns; nColumn++)
            {
                pProducer->GetCExoStringEntry(nRow, nColumn, &sEntry);
                nLength = sEntry.GetLength();
                memcpy(m_pEntryData + nEntryOffset, sEntry.CStr(), nLength);
                m_pEntryData[nEntryOffset + nLength] = 0;
                m_pEntryOffsets[nRow * nNumColumns + nColumn] = nEntryOffset;
                nEntryOffset += nLength + 1;
            }
        }

        //
        //
        //
        EXOASSERT(nEntryOffset == nEntrySize);
    }
}

// PC 0x00657F90
int C2DA::GetRowIndex(const CExoString& sRowLabel) const
{
    if (_stricmp(m_sLastRowLabel.CStr(), sRowLabel.CStr()) == 0)
    {
        return m_nLastRowIndex;
    }

    int nRow = 0;

    if (m_bPacked)
    {
        for (nRow = 0; nRow < m_nNumRows; nRow++)
        {
            if (_stricmp(m_pRowLabelStrings[nRow], sRowLabel.CStr()) == 0)
            {
                break;
            }
        }
    }
    else
    {
        for (nRow = 0; nRow < m_nNumRows; nRow++)
        {
            if (m_pRowLabel[nRow].CompareNoCase(sRowLabel))
            {
                break;
            }
        }
    }

    if (nRow >= m_nNumRows)
    {
        nRow = -1;
    }

    m_sLastRowLabel = sRowLabel;
    m_nLastRowIndex = nRow;

    return nRow;
}

// PC 0x00658040
int C2DA::GetColumnIndex(const CExoString& sColumnLabel) const
{
    if (_stricmp(m_sLastColumnLabel.CStr(), sColumnLabel.CStr()) == 0)
    {
        return m_nLastColumnIndex;
    }

    int nColumn = 0;

    if (m_bPacked)
    {
        for (nColumn = 0; nColumn < m_nNumColumns; nColumn++)
        {
            if (_stricmp(m_pColumnLabelStrings[nColumn], sColumnLabel.CStr()) == 0)
            {
                break;
            }
        }
    }
    else
    {
        for (nColumn = 0; nColumn < m_nNumColumns; nColumn++)
        {
            if (m_pColumnLabel[nColumn].CompareNoCase(sColumnLabel))
            {
                break;
            }
        }
    }

    if (nColumn >= m_nNumColumns)
    {
        nColumn = -1;
    }

    m_sLastColumnLabel = sColumnLabel;
    m_nLastColumnIndex = nColumn;

    return nColumn;
}

// PC 0x006580F0
BOOL C2DA::AllocateMutableData()
{
    if (m_nNumRows > 0 && m_nNumColumns > 0)
    {
        m_pArrayData = new CExoString[m_nNumRows * m_nNumColumns + m_nNumRows + m_nNumColumns];

        if (m_pArrayData == NULL)
        {
            return FALSE;
        }

        m_pRowLabel = m_pArrayData + m_nNumRows * m_nNumColumns;
        m_pColumnLabel = m_pRowLabel + m_nNumRows;
    }

    return TRUE;
}

// PC 0x006581C0
void C2DA::GetColumnLabel(int nColumn, CExoString* pString) const
{
    if (m_bPacked)
    {
        *pString = m_pColumnLabelStrings[nColumn];
    }
    else
    {
        *pString = m_pColumnLabel[nColumn];
    }
}

// PC 0x00658200
void C2DA::GetRowLabel(int nRow, CExoString* pString) const
{
    if (m_bPacked)
    {
        *pString = m_pRowLabelStrings[nRow];
    }
    else
    {
        *pString = m_pRowLabel[nRow];
    }
}

// PC 0x00658240
BOOL C2DA::GetCExoStringEntryImpl(int nRow, int nColumn, CExoString* pString) const
{
    int nIndex = nColumn + nRow * m_nNumColumns;

    if (m_bPacked)
    {
        *pString = m_pEntryData + m_pEntryOffsets[nIndex];
    }
    else
    {
        *pString = m_pArrayData[nIndex];
    }

    return pString->GetLength() > 0;
}

// PC 0x006582B0
const char* C2DA::GetCharStarEntryImpl(int nRow, int nColumn) const
{
    int nIndex = nColumn + nRow * m_nNumColumns;

    if (m_bPacked)
    {
        return m_pEntryData + m_pEntryOffsets[nIndex];
    }

    return m_pArrayData[nIndex].CStr();
}

// PC 0x006582E0
BOOL C2DA::GetCExoStringEntry(int nRow, int nColumn, CExoString* pString) const
{
    if (nRow >= 0 && nRow < m_nNumRows && nColumn >= 0 && nColumn < m_nNumColumns)
    {
        return GetCExoStringEntryImpl(nRow, nColumn, pString);
    }

    *pString = m_sDefaultValue;
    return FALSE;
}

// PC 0x00658320
BOOL C2DA::GetCExoStringEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel,
                              CExoString* pString) const
{
    int nRow = GetRowIndex(sRowLabel);
    int nColumn = GetColumnIndex(sColumnLabel);

    if (nRow != -1 && nColumn != -1)
    {
        return GetCExoStringEntryImpl(nRow, nColumn, pString);
    }

    *pString = m_sDefaultValue;
    return FALSE;
}

// PC 0x00658370
BOOL C2DA::GetCExoStringEntry(int nRow, const CExoString& sColumnLabel, CExoString* pString) const
{
    int nColumn = GetColumnIndex(sColumnLabel);

    if (nRow >= 0 && nRow < m_nNumRows && nColumn != -1)
    {
        return GetCExoStringEntryImpl(nRow, nColumn, pString);
    }

    *pString = m_sDefaultValue;
    return FALSE;
}

// PC 0x006583C0
BOOL C2DA::GetCExoStringEntry(const CExoString& sRowLabel, int nColumn, CExoString* pString) const
{
    int nRow = GetRowIndex(sRowLabel);

    if (nRow != -1 && nColumn >= 0 && nColumn < m_nNumColumns)
    {
        return GetCExoStringEntryImpl(nRow, nColumn, pString);
    }

    *pString = m_sDefaultValue;
    return FALSE;
}

// PC 0x00658410
BOOL C2DA::GetFLOATEntry(int nRow, int nColumn, float* pFloat) const
{
    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        *pFloat = m_sDefaultValue.AsFLOAT();
        return FALSE;
    }

    const char* szEntry = GetCharStarEntryImpl(nRow, nColumn);

    if (*szEntry == 0)
    {
        *pFloat = 0.0f;
        return FALSE;
    }

    if (sscanf(szEntry, "%f", pFloat) != 1)
    {
        *pFloat = 0.0f;
    }

    return TRUE;
}

// PC 0x00658480
BOOL C2DA::GetFLOATEntry(int nRow, const CExoString& sColumnLabel, float* pFloat) const
{
    int nColumn = GetColumnIndex(sColumnLabel);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        *pFloat = m_sDefaultValue.AsFLOAT();
        return FALSE;
    }

    const char* szEntry = GetCharStarEntryImpl(nRow, nColumn);

    if (*szEntry == 0)
    {
        *pFloat = 0.0f;
        return FALSE;
    }

    if (sscanf(szEntry, "%f", pFloat) != 1)
    {
        *pFloat = 0.0f;
    }

    return TRUE;
}

// PC 0x00658500
BOOL C2DA::GetINTEntry(int nRow, int nColumn, int* pInt) const
{
    if (nRow < 0 || nRow >= m_nNumRows || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        *pInt = m_sDefaultValue.AsINT();
        return FALSE;
    }

    const char* szEntry = GetCharStarEntryImpl(nRow, nColumn);

    if (*szEntry == 0)
    {
        *pInt = 0;
        return FALSE;
    }

    if (sscanf(szEntry, "%i", pInt) != 1)
    {
        *pInt = 0;
    }

    return TRUE;
}

// PC 0x00658570
BOOL C2DA::GetINTEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, int* pInt) const
{
    int nRow = GetRowIndex(sRowLabel);
    int nColumn = GetColumnIndex(sColumnLabel);

    if (nRow == -1 || nColumn == -1)
    {
        *pInt = m_sDefaultValue.AsINT();
        return FALSE;
    }

    const char* szEntry;

    if (m_bPacked)
    {
        szEntry = m_pEntryData + m_pEntryOffsets[nColumn + nRow * m_nNumColumns];
    }
    else
    {
        szEntry = m_pArrayData[nColumn + nRow * m_nNumColumns].CStr();
    }

    if (*szEntry == 0)
    {
        *pInt = 0;
        return FALSE;
    }

    if (sscanf(szEntry, "%i", pInt) != 1)
    {
        *pInt = 0;
    }

    return TRUE;
}

// PC 0x00658620
BOOL C2DA::GetINTEntry(int nRow, const CExoString& sColumnLabel, int* pInt) const
{
    int nColumn = GetColumnIndex(sColumnLabel);

    if (nRow < 0 || nRow >= m_nNumRows || nColumn == -1)
    {
        *pInt = m_sDefaultValue.AsINT();
        return FALSE;
    }

    const char* szEntry = GetCharStarEntryImpl(nRow, nColumn);

    if (*szEntry == 0)
    {
        *pInt = 0;
        return FALSE;
    }

    if (sscanf(szEntry, "%i", pInt) != 1)
    {
        *pInt = 0;
    }

    return TRUE;
}

// PC 0x006586A0
BOOL C2DA::GetINTEntry(const CExoString& sRowLabel, int nColumn, int* pInt) const
{
    int nRow = GetRowIndex(sRowLabel);

    if (nRow == -1 || nColumn < 0 || nColumn >= m_nNumColumns)
    {
        *pInt = m_sDefaultValue.AsINT();
        return FALSE;
    }

    const char* szEntry = GetCharStarEntryImpl(nRow, nColumn);

    if (*szEntry == 0)
    {
        *pInt = 0;
        return FALSE;
    }

    if (sscanf(szEntry, "%i", pInt) != 1)
    {
        *pInt = 0;
    }

    return TRUE;
}

unsigned int C2DA::GetNextLineLength(char* pBuffer, unsigned int nBufferSize)
{
    unsigned int nLength;

    for (nLength = 0; nLength < nBufferSize; nLength++)
    {
        if (pBuffer[nLength] == '\n' || pBuffer[nLength] == '\r')
        {
            break;
        }
    }

    return nLength;
}

// PC 0x00658720
BOOL C2DA::GetNextToken(char** ppData, unsigned int* pnSize, char* szToken,
                        unsigned int* pnSkipped)
{
    if (*pnSize == 0)
    {
        *szToken = 0;
        return FALSE;
    }

    char* pData = *ppData;
    unsigned int nCount = 0;
    unsigned int nSkipped = 0;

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

// PC 0x006587F0
BOOL C2DA::Load2DArray(const CExoString& sFileName, const CExoString& sSheetName)
{
    CExoString sFile = CExoString("Override4:\\") + sFileName;
    CExoString sResolvedFile = g_pExoBase->GetExoAliasList()->ResolveFileName(sFile, RESTYPE_XLS, FALSE);
    CExcelReader* pReader = new CExcelReader(sResolvedFile.CStr());

    if (!pReader->FileIsOpen())
    {
        delete pReader;
        return FALSE;
    }

    pReader->ParseFile(sSheetName.CStr(), this);
    pReader->CloseFile();
    m_bLoaded = TRUE;
    delete pReader;
    return TRUE;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00659A70
BOOL C2DA::Load2DArray()
{
    Destruct();

    EXOASSERT(!m_bDemanded);
    if (m_pRes->Demand() == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, (CExoString("C2DA::Load2DArray: Failed to demand the 2DA ") + m_cResRef.GetResRefStr()).CStr());
        return FALSE;
    }

    m_bDemanded = TRUE;

    char* pData = (char*)m_pRes->Get2DADataPtr();
    unsigned int nSize = m_pRes->Get2DASize();
    BOOL bPacked = m_pRes->m_bPacked;
    BOOL bResult = Load2DArrayDataBytes(pData, nSize, bPacked);

    if (bResult)
    {
        if (!bPacked)
        {
            m_bDemanded = FALSE;
            m_pRes->Release();
        }
    }
    else
    {
        m_bDemanded = FALSE;
        m_pRes->Release();
    }

    return bResult;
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

// PC 0x00659180
BOOL C2DA::Load2DArrayDataBytes(char* pData, unsigned int nSize, BOOL bPacked)
{
    int nColumns = 0;
    CExoString sDefault("");
    char szToken[256];
    unsigned int nSkipped;
    char* pLine;
    unsigned int nLineSize;
    CExoString* pColumnLabels = NULL;

    SkipNewLines(&pData, &nSize);

    pLine = pData;
    unsigned int nLineLength = GetNextLineLength(pData, nSize);
    nLineSize = nLineLength;

    GetNextToken(&pLine, &nLineSize, szToken, &nSkipped);
    _strupr(szToken);

    if (strcmp(szToken, "DEFAULT:") == 0)
    {
        GetNextToken(&pLine, &nLineSize, szToken, &nSkipped);
        sDefault = szToken;
        pData = pLine;
        nSize -= nLineLength;
    }
    else if (strcmp(szToken, "DEFAULT") == 0)
    {
        GetNextToken(&pLine, &nLineSize, szToken, &nSkipped);

        if (szToken[0] == ':')
        {
            if (strlen(szToken + 1) < 1)
            {
                GetNextToken(&pLine, &nLineSize, szToken, &nSkipped);
                sDefault = szToken;
            }
            else
            {
                sDefault = szToken + 1;
            }
        }
        else
        {
            sDefault = szToken;
        }

        nSize -= nLineLength;
    }

    SkipNewLines(&pData, &nSize);

    pLine = pData;
    nLineSize = GetNextLineLength(pData, nSize);


    while (GetNextToken(&pLine, &nLineSize, szToken, &nSkipped))
    {
        nColumns++;
    }

    if (nColumns <= 0)
    {
        return FALSE;
    }

    m_nNumColumns = nColumns;
    m_sDefaultValue = sDefault;

    if (bPacked)
    {
        m_bPacked = TRUE;
        m_bOwnsPackedData = FALSE;
        m_pColumnLabelStrings = new char*[m_nNumColumns];

        unsigned short nOffset = 0;
        int nColumn;

        for (nColumn = 0; nColumn < m_nNumColumns; nColumn++)
        {
            m_pColumnLabelStrings[nColumn] = pData + nOffset;

            while (pData[nOffset] != '\t' && pData[nOffset] != 0)
            {
                nOffset++;
            }

            pData[nOffset++] = 0;
        }

        EXOASSERT(pData[nOffset] == 0);

        nOffset++;
        m_nNumRows = *(int*)(pData + nOffset);
        nOffset += sizeof(int);
        m_pRowLabelStrings = new char*[m_nNumRows];

        int nRow;

        for (nRow = 0; nRow < m_nNumRows; nRow++)
        {
            m_pRowLabelStrings[nRow] = pData + nOffset;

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
        m_bPacked = FALSE;
        pColumnLabels = new CExoString[m_nNumColumns];

        if (pColumnLabels == NULL)
        {
            m_nNumColumns = 0;
            m_sDefaultValue = "";
            return FALSE;
        }

        int nColumn = 0;

        while (GetNextToken(&pData, &nSize, szToken, &nSkipped))
        {
            pColumnLabels[nColumn] = szToken;
            _strlwr(pColumnLabels[nColumn].CStr());
            nColumn++;
        }

        SkipNewLines(&pData, &nSize);

        m_nNumRows = 0;

        char* pTableStart = pData;
        nLineSize = nSize;

        while (nSize != 0)
        {
            unsigned int nLength = GetNextLineLength(pData, nSize);
            nSize -= nLength;
            pData += nLength;
            SkipNewLines(&pData, &nSize);
            m_nNumRows++;
        }

        pData = pTableStart;
        nSize = nLineSize;

        if (m_nNumRows == 0)
        {
            delete[] pColumnLabels;
            m_nNumColumns = 0;
            m_sDefaultValue = "";
            return FALSE;
        }

        if (!AllocateMutableData())
        {
            delete[] pColumnLabels;
            m_nNumRows = 0;
            m_nNumColumns = 0;
            m_sDefaultValue = "";
            return FALSE;
        }

        for (nColumn = 0; nColumn < m_nNumColumns; nColumn++)
        {
            m_pColumnLabel[nColumn] = pColumnLabels[nColumn];
        }

        delete[] pColumnLabels;

        int nRow = 0;

        while (nSize != 0)
        {
            unsigned int nLength = GetNextLineLength(pData, nSize);

            nLineSize = nSize;
            pTableStart = pData;

            if (!GetNextToken(&pTableStart, &nLineSize, szToken, &nSkipped))
            {
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                //
                g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "C2DA::Load2DArray(): No row label.");
            }

            m_pRowLabel[nRow] = szToken;
            _strlwr(m_pRowLabel[nRow].CStr());

            for (int nEntry = 0; nEntry < m_nNumColumns; nEntry++)
            {
                if (GetNextToken(&pTableStart, &nLineSize, szToken, &nSkipped))
                {
                    if (strcmp(szToken, "****") == 0)
                    {
                        m_pArrayData[nRow * m_nNumColumns + nEntry] = "";
                    }
                    else
                    {
                        m_pArrayData[nRow * m_nNumColumns + nEntry] = szToken;
                    }
                }
                else
                {
                    //
                    //
                    //
                    //
                    //
                    //
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, (CExoString("C2DA::Load2DArray(): No row data, using default value in 2DA ") + m_cResRef.GetResRefStr()).CStr());
                    m_pArrayData[nRow * m_nNumColumns + nEntry] = m_sDefaultValue;
                }
            }

            pData += nLength;
            nSize -= nLength;
            SkipNewLines(&pData, &nSize);
            nRow++;
        }
    }

    m_bLoaded = TRUE;
    return TRUE;
}

// PC 0x00659990
void C2DA::Unload2DArray()
{
    Destruct();
}

// PC 0x00658950
BOOL C2DA::SkipNewLines(char** ppData, unsigned int* pnSize)
{
    unsigned int nSize = *pnSize;
    unsigned int nSkipped = 0;
    unsigned int nCount = 0;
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
