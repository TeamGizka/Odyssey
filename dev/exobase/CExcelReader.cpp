#include "cexcelreader.h"
#include <stdio.h>
#include <string.h>
#include <new>

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00663F80
CExcelReader::CExcelReader(char* szFileName)
{
    Initialize();
    OpenFile(szFileName);
}

// PC 0x00663A70
CExcelReader::~CExcelReader()
{
    FreeSheet();
    FreeSST();
    if (m_pFile != NULL)
        m_pFile = NULL;
    for (int i = 0; i < m_lSheetNames.m_nCount; i++)
        delete[] m_lSheetNames[i];
}

//
//
//
//
//
//
//
// PC 0x006633B0
void CExcelReader::Initialize()
{
    m_pFile = NULL;
    m_nVersion = 0;
    m_nCurrentSheet = 0;
    EXOASSERT(m_lSheetNames.m_nCount == 0);

    // The sheet that is read.
    m_p2DA = NULL;

    // The records.
    m_nLastRecord = -1;

    EXOASSERT(m_lRows.m_nCount == 0);

    m_nSSTSize = 0;
    m_pSST = NULL;
    m_pSSTText = NULL;
    EXOASSERT(m_lSST.m_nCount == 0);

    EXOASSERT(m_lFormats.m_nCount == 0);
    m_pFormulaCell = NULL;
}

void CExcelReader::OpenFile(char* szFileName)
{
    if (m_cOleReader.OpenFile(szFileName))
    {
        m_cOleReader.Initialize();
        m_pFile = m_cOleReader.GetFile();
    }
}

// PC 0x00663470
BOOL CExcelReader::FileIsOpen()
{
    return m_pFile != NULL;
}

FILE* CExcelReader::GetFile()
{
    return m_pFile;
}
// PC 0x00663480
void CExcelReader::CloseFile()
{
    if (m_pFile != NULL)
    {
        m_cOleReader.CloseFile();
        m_pFile = NULL;
    }
}
// PC 0x00664D00
void CExcelReader::ParseFile(char* szSheetName, C2DA* p2DA)
{
    if (m_pFile != NULL)
    {
        COleRecord* pRecord = m_cOleReader.ReadDirectory();

        while (pRecord != NULL)
        {
            if (m_cOleReader.OpenSubFile(pRecord) >= 0 && strcmp(pRecord->m_szName, "Workbook") == 0)
                ParseTable(pRecord, szSheetName, p2DA);
            m_cOleReader.CloseSubFile(pRecord);
            pRecord = m_cOleReader.ReadDirectory();
        }
    }
}

void CExcelReader::FreeSheet()
{
    m_lRows.m_nCount = 0;
    m_lFormats.m_nCount = 0;
    m_cMemory.Clear();
}

// PC 0x006634A0
void CExcelReader::FreeSST()
{
    m_lSST.m_nCount = 0;
    if (m_pSST != NULL)
    {
        delete[] m_pSST;
        m_pSST = NULL;
    }
    m_nSSTSize = 0;
    if (m_pSSTText != NULL)
    {
        delete[] m_pSSTText;
        m_pSSTText = NULL;
    }
}
// PC 0x00664B70
void CExcelReader::ParseTable(COleRecord* pRecord, char* szSheetName, C2DA* p2DA)
{
    int nType;
    int nSize;

    strcpy(m_szSheetName, szSheetName);
    m_p2DA = p2DA;
    m_nCurrentSheet = 0;
    m_bReadingSheet = CheckReadingCurrentSheet(FALSE);
    if (m_bReadingSheet)
        m_pFormulaCell = NULL;
    m_bWorksheet = FALSE;

    while (BooleanRead(2, 2, pRecord))
    {
        m_nVersion = GetShort(0);
        m_nHeaderSize = GetShort(2);
        if (m_nVersion == EXCEL_RECORD_BOF && m_nHeaderSize == EXCEL_BOF_WORKSHEET)
        {
            int nRead;

            if (!BooleanRead(2, 2, pRecord))
                return;
            nRead = 4;
            if (GetShort(2) > 5)
            {
                if (!BooleanRead(8, 1, pRecord))
                    return;
                m_nVersion = EXCEL_BIFF8;
                nRead = 12;
            }
            else
            {
                m_nVersion = EXCEL_BIFF7;
            }
            nRead = m_nHeaderSize - nRead;
            if (!BooleanRead(nRead, 1, pRecord) || EndOfFile(pRecord))
                return;
            while (GetRecord(pRecord, nType, nSize))
                ParseGlobalRecord(nType, nSize);
            ParseGlobalRecord(EXCEL_RECORD_EOF, 0);
            return;
        }
    }
}
// PC 0x00663BE0
BOOL CExcelReader::CheckReadingCurrentSheet(BOOL bExact)
{
    char* szName = GetCurrentSheetName();

    if (szName == NULL)
        return !bExact;
    return stricmp(szName, m_szSheetName) == 0;
}

void CExcelReader::InitializeSheet()
{
    m_bReadingSheet = CheckReadingCurrentSheet(FALSE);
    if (m_bReadingSheet)
        m_pFormulaCell = NULL;
    m_bWorksheet = FALSE;
}
BOOL CExcelReader::BooleanRead(int nSize, int nCount, COleRecord* pRecord, unsigned char* pBuffer)
{
    if (pBuffer == NULL)
        pBuffer = m_aRecord;
    return m_cOleReader.Read(pBuffer, nSize, nCount, pRecord) == nSize * nCount;
}
int CExcelReader::GetShort(int nOffset, const unsigned char* pBuffer) const
{
    if (pBuffer == NULL)
        pBuffer = m_aRecord;
    return (pBuffer[nOffset + 1] << 8) | pBuffer[nOffset];
}
// PC 0x00663510
BOOL CExcelReader::GetRecord(COleRecord* pRecord, int& nType, int& nSize)
{
    unsigned char aHeader[4];
    nType = 0;
    nSize = 0;
    if (BooleanRead(2, 2, pRecord, aHeader) && !EndOfFile(pRecord))
    {
        nType = GetShort(0, aHeader);
        nSize = GetShort(2, aHeader);
        if (nSize < 0)
            nType = -1;
        else if (nSize >= EXCEL_MAX_RECORD_SIZE)
            nType = -1;
        else
        {
            m_aRecord[nSize] = 0;
            if (nSize != 0 && !BooleanRead(1, nSize, pRecord))
                return FALSE;
        }
        return TRUE;
    }
    return FALSE;
}

BOOL CExcelReader::EndOfFile(COleRecord* pRecord)
{
    return m_cOleReader.EndOfSubFile(pRecord);
}


// PC 0x00664840
void CExcelReader::ParseGlobalRecord(int nType, int nSize)
{
    if (nType != EXCEL_RECORD_CONTINUE && m_nLastRecord == EXCEL_RECORD_SST)
    {
        ParseSST();
    }
    BOOL bHandled = FALSE;
    switch (nType)
    {
    case EXCEL_RECORD_CONTINUE:
        if (m_nLastRecord == EXCEL_RECORD_SST)
        {
            unsigned char* pSST = new unsigned char[m_nSSTSize + nSize];
            if (pSST != NULL)
            {
                memcpy(pSST, m_pSST, m_nSSTSize);
                memcpy(pSST + m_nSSTSize, m_aRecord, nSize);
                delete[] m_pSST;
                m_pSST = pSST;
                m_nSSTSize += nSize;
            }
        }
        break;
    case EXCEL_RECORD_EOF:
        if (m_bWorksheet)
        {
            if (m_bReadingSheet && CheckReadingCurrentSheet(TRUE))
            {
                ResolveSheetTo2DA();
            }
        }
        if (m_bWorksheet)
        {
            FreeSheet();
            m_nCurrentSheet++;
            m_bReadingSheet = CheckReadingCurrentSheet(FALSE);
            if (m_bReadingSheet)
            {
                m_pFormulaCell = NULL;
            }
            m_bWorksheet = FALSE;
        }
        bHandled = TRUE;
        break;
    case EXCEL_RECORD_BOUNDSHEET:
    {
        const char* szName = ResolveUnicodeString(&m_aRecord[6]);
        int nLength = strlen(szName) + 1;
        char* szSheetName = new char[nLength];

        EXOASSERT(szSheetName != NULL);
        memcpy(szSheetName, szName, nLength);
        m_lSheetNames.Add(szSheetName);
        m_bReadingSheet = CheckReadingCurrentSheet(FALSE);
        if (!m_bReadingSheet)
        {
            FreeSheet();
        }
        break;
    }

    case EXCEL_RECORD_BOF:
        if (GetShort(2) == EXCEL_BOF_WORKSHEET)
        {
            m_bWorksheet = TRUE;
        }
        bHandled = TRUE;
        break;

    case EXCEL_RECORD_SST:
        FreeSST();
        m_nSSTSize = nSize;
        m_pSST = new unsigned char[nSize];
        if (m_pSST != NULL)
        {
            memcpy(m_pSST, m_aRecord, m_nSSTSize);
        }
        break;
    }

    if (nType != EXCEL_RECORD_CONTINUE)
    {
        m_nLastRecord = nType;
    }
    if (!bHandled && m_bReadingSheet)
    {
        ParseSheetRecord(nType, nSize);
    }
}

char* CExcelReader::GetCurrentSheetName()
{
    if (m_nCurrentSheet >= 0 && m_lSheetNames.m_nCount > m_nCurrentSheet)
    {
        return m_lSheetNames[m_nCurrentSheet];
    }
    return NULL;
}

// PC 0x00664180
void CExcelReader::ParseSheetRecord(int nType, int nSize)
{
    int nRow;
    int nColumn;
    const unsigned char* pData;

    switch (nType)
    {
    case EXCEL_RECORD_MULBLANK:
        if ((unsigned int)nSize >= 4)
        {
            nRow = GetShort(0);
            nColumn = GetShort(nSize - 2);
            AllocateSpace(nRow, nColumn);
        }
        break;

    case EXCEL_RECORD_LABELSST:
    {
        m_pFormulaCell = NULL;
        nRow = GetShort(0);
        nColumn = GetShort(2);

        int nString = GetShort(6);

        if (nString >= 0 && nString < m_lSST.m_nCount)
        {
            AllocateSpace(nRow, nColumn);
            *GetCellPointer(nRow, nColumn) = m_cMemory.Strdup(m_lSST[nString]);
        }
        break;
    }

    case EXCEL_RECORD_FORMULA:
    {
        m_pFormulaCell = NULL;
        nRow = GetShort(0);
        nColumn = GetShort(2);
        AllocateSpace(nRow, nColumn);

        char** pCell = GetCellPointer(nRow, nColumn);

        if (m_aRecord[12] == 0xFF && m_aRecord[13] == 0xFF)
        {
            if (m_aRecord[6] == 0)
            {
                m_pFormulaCell = pCell;
            }
            else if (m_aRecord[6] == 1)
            {
                char* szBoolean = "0";

                szBoolean[0] = m_aRecord[9] + '0';
                *pCell = m_cMemory.Strdup(szBoolean);
            }
            else if (m_aRecord[6] == 2)
            {
                *pCell = m_cMemory.Strdup("ERROR");
            }
        }
        else
        {
            int nFormat = GetShort(4);
            *pCell = m_cMemory.Strdup(FormatDouble(6, nFormat));
        }
        break;
    }

    case EXCEL_RECORD_MULRK:
    {
        m_pFormulaCell = NULL;

        nRow = GetShort(0);
        nColumn = GetShort(2);
        int nLastColumn = GetShort(nSize - 2);
        int nOffset = 4;
        for (int i = nColumn; i <= nLastColumn; i++)
        {
            AllocateSpace(nRow, i);
            char** pCell = GetCellPointer(nRow, i);
            int nFormat = GetShort(nOffset);
            *pCell = m_cMemory.Strdup(ResolveRK(nOffset + 2, nFormat));
            nOffset += 6;
        }
        break;
    }

    case EXCEL_RECORD_XF2:
    case EXCEL_RECORD_XF:
        m_lFormats.Add(GetShort(2));
        break;

    case EXCEL_RECORD_BLANK:
        if ((unsigned int)nSize >= 4)
        {
            nRow = GetShort(0);
            nColumn = GetShort(2);
            AllocateSpace(nRow, nColumn);
        }
        break;

    case EXCEL_RECORD_LABEL:
        m_pFormulaCell = NULL;
        pData = &m_aRecord[6];
        nRow = GetShort(0);
        nColumn = GetShort(2);
        AllocateSpace(nRow, nColumn);
        *GetCellPointer(nRow, nColumn) = m_cMemory.Strdup(ResolveUnicodeString(pData));
        break;

    case EXCEL_RECORD_INTEGER:
        nRow = GetShort(0);
        nColumn = GetShort(2);
        AllocateSpace(nRow, nColumn);
        break;

    case EXCEL_RECORD_STRING:
        pData = m_aRecord;
        if (m_pFormulaCell != NULL)
        {
            if (*m_pFormulaCell != NULL)
            {
                m_cMemory.Free(*m_pFormulaCell);
            }
            *m_pFormulaCell = m_cMemory.Strdup(ResolveUnicodeString(pData));
        }
        break;

    case EXCEL_RECORD_RK:
    {
        m_pFormulaCell = NULL;
        nRow = GetShort(0);
        nColumn = GetShort(2);
        AllocateSpace(nRow, nColumn);
        char** pCell = GetCellPointer(nRow, nColumn);
        int nFormat = GetShort(4);
        *pCell = m_cMemory.Strdup(ResolveRK(6, nFormat));
        break;
    }

    case EXCEL_RECORD_NUMBER2:
    case EXCEL_RECORD_NUMBER_FMT2:
    case EXCEL_RECORD_NUMBER:
    case EXCEL_RECORD_NUMBER_FMT3:
    {
        nRow = GetShort(0);
        nColumn = GetShort(2);
        AllocateSpace(nRow, nColumn);
        char** pCell = GetCellPointer(nRow, nColumn);
        int nFormat = GetShort(4);
        *pCell = m_cMemory.Strdup(FormatDouble(6, nFormat));
        break;
    }
    }
}

// PC 0x00663C30
void CExcelReader::ParseSST()
{
    int i;
    const unsigned char* pSST = m_pSST;
    int nStrings = GetLong(0, pSST + 4);
    const unsigned char* pData = pSST + 8;
    int nOffset = 0;
    int nTextSize = 0;

    for (i = 0; i < nStrings; i++)
    {
        int nLength;
        int nSize;

        ParseUnicodeString(NULL, &nLength, &nSize, pData + nOffset);
        nOffset += nSize;
        nTextSize += nLength + 1;
        if (nOffset > m_nSSTSize - 8)
        {
            break;
        }
    }

    if (m_pSSTText != NULL)
    {
        delete[] m_pSSTText;
        m_pSSTText = NULL;
    }
    m_pSSTText = new char[nTextSize];
    m_lSST.SetSize(nStrings);

    int nText = 0;

    nOffset = 0;
    for (i = 0; i < nStrings;)
    {
        int nLength;
        int nSize;

        m_lSST[i] = m_pSSTText + nText;
        ParseUnicodeString(m_pSSTText + nText, &nLength, &nSize, pData + nOffset);
        nOffset += nSize;
        nText += nLength + 1;
        i++;
        if (nOffset > m_nSSTSize - 8)
        {
            for (; i < nStrings; i++)
            {
                m_lSST[i] = "";
            }
            break;
        }
    }
}

// PC 0x00663DA0
char* CExcelReader::ResolveUnicodeString(const unsigned char* pData)
{
    int nLength;

    ParseUnicodeString(NULL, &nLength, NULL, pData);
    if (m_lBuffer.m_nCount < 32)
    {
        m_lBuffer.SetSize(32);
    }

    int nSize = m_lBuffer.m_nCount;

    if (nSize < nLength + 1)
    {
        while (nSize < nLength + 1)
        {
            nSize *= 2;
        }
        m_lBuffer.SetSize(nSize);
    }
    ParseUnicodeString(m_lBuffer.m_pList, NULL, NULL, pData);
    return m_lBuffer.m_pList;
}

// PC 0x006635E0
char* CExcelReader::ResolveRK(int nOffset, int nFormat)
{
    double fValue;
    const unsigned char* pData = &m_aRecord[nOffset];

    if (pData[0] & 0x02)
    {
        fValue = GetULong(0) >> 2;
    }
    else
    {
        UExcelDouble uNumber;

        memset(uNumber.aBytes, 0, sizeof(uNumber.aBytes));
        for (int i = 0; i < 4; i++)
        {
            uNumber.aBytes[i + 4] = pData[i];
        }
        uNumber.aBytes[4] &= 0xFC;
        fValue = uNumber.fValue;
    }
    if (pData[0] & 0x01)
    {
        fValue *= 0.01;
    }
    return ResolveNumberToString(fValue, nFormat);
}

// PC 0x006636A0
char* CExcelReader::FormatDouble(int nOffset, int nFormat)
{
    UExcelDouble uNumber;
    const unsigned char* pData = &m_aRecord[nOffset];

    for (int i = 0; i < 8; i++)
    {
        uNumber.aBytes[i] = pData[i];
    }
    return ResolveNumberToString(uNumber.fValue, nFormat);
}

int CExcelReader::GetLong(int nOffset, const unsigned char* pBuffer) const
{
    return (int)GetULong(nOffset, pBuffer);
}

// PC 0x006636F0
void CExcelReader::ParseUnicodeString(char* szOutput, int* pLength, int* pSize, const unsigned char* pData)
{
    int nCount;
    int nOffset;
    int nRunSize;
    int nFlags = pData[2];
    int nLength = 0;

    if (nFlags < 0x10 && (nFlags & 0x02) == 0)
    {
        nCount = (unsigned short)((pData[1] << 8) | pData[0]);
        nOffset = 1;
    }
    else
    {
        nCount = pData[0];
        nFlags = pData[1];
        nOffset = 0;
    }

    int nCharSize = (nFlags & 0x01) ? 2 : 1;

    int nStart;

    if ((nFlags & 0x12) != 0x08)
    {
        nRunSize = 0;
        nStart = nOffset + 2;
    }
    else
    {
        nRunSize = (unsigned short)((pData[nOffset + 3] << 8) | pData[nOffset + 2]) * 4;
        nStart = nOffset + 4;
    }

    const unsigned char* pSource = pData + nStart;
    int nOutput = 0;

    for (int i = 0; i < nCount; i++)
    {
        unsigned char aCharacter[2];

        aCharacter[0] = pSource[0];
        if (nCharSize == 2)
        {
            aCharacter[1] = pSource[1];
        }
        pSource += nCharSize;

        if ((nCharSize == 1 && (aCharacter[0] == 0 || aCharacter[0] == 1)) || (nCharSize == 2 && (aCharacter[0] == 0 || aCharacter[0] == 1) && aCharacter[1] != 4))
        {
            nCharSize = (aCharacter[0] & 0x01) ? 2 : 1;
            i--;
        }
        else if (nCharSize != 2)
        {
            char* szCharacter = ConvertCharacter(aCharacter[0]);

            if (szCharacter != NULL)
            {
                int nCharacters = strlen(szCharacter);

                nLength += nCharacters;
                if (szOutput != NULL)
                {
                    for (int j = 0; j < nCharacters; j++)
                    {
                        szOutput[nOutput++] = szCharacter[j];
                    }
                }
            }
        }
    }

    if (pSize != NULL)
    {
        *pSize = pSource - pData + nRunSize;
    }
    if (pLength != NULL)
    {
        *pLength = nLength;
    }
    if (szOutput != NULL)
    {
        szOutput[nOutput] = 0;
    }
}

char* CExcelReader::ResolveNumberToString(double fValue, int nFormat)
{
    sprintf(m_szNumber, "%.10g", fValue);
    return m_szNumber;
}

int CExcelReader::UnicodeStrlen(const unsigned char* pData)
{
    int nLength;

    ParseUnicodeString(NULL, &nLength, NULL, pData);
    return nLength;
}

int CExcelReader::UnicodeStringSize(const unsigned char* pData)
{
    int nSize;

    ParseUnicodeString(NULL, &nSize, NULL, pData);
    return nSize;
}

char* CExcelReader::ConvertCharacter(int nCharacter)
{
    m_szCharacter[0] = (char)nCharacter;
    m_szCharacter[1] = 0;
    return m_szCharacter;
}

// PC 0x00663880
void CExcelReader::ResolveSheetTo2DA()
{
    while (m_lRows.m_nCount > 0 && m_lRows[m_lRows.m_nCount - 1].m_nCount == 0)
    {
        m_lRows.m_nCount--;
    }

    int nRows = GetNumRows();
    int nColumns = GetNumColumns();

    if (nRows > 0 && nColumns > 0)
    {
        m_p2DA->CopyAsFixed(this);
    }
}

// PC 0x006638E0
int CExcelReader::GetNumColumns() const
{
    int nColumns = 0;

    if (m_lRows.m_nCount > 0)
    {
        nColumns = m_lRows[0].m_nCount - 1;
        nColumns = nColumns < 0 ? 0 : nColumns;
    }
    return nColumns;
}

// PC 0x006634F0
int CExcelReader::GetNumRows() const
{
    int nRows = m_lRows.m_nCount - 1;

    return nRows < 0 ? 0 : nRows;
}

// PC 0x00663910
BOOL CExcelReader::GetCExoStringEntry(int nRow, int nColumn, CExoString* pString) const
{
    nRow++;
    nColumn++;
    if (nRow >= 1 && nRow < m_lRows.m_nCount && nColumn >= 1 && nColumn < m_lRows[nRow].m_nCount && m_lRows[nRow][nColumn] != NULL)
    {
        *pString = m_lRows[nRow][nColumn];
        if (strcmp(pString->CStr(), "****") == 0)
        {
            *pString = "";
        }
        return TRUE;
    }
    *pString = "";
    return FALSE;
}

// PC 0x006639A0
void CExcelReader::GetColumnLabel(int nColumn, CExoString* pString) const
{
    nColumn++;
    if (m_lRows.m_nCount > 0 && nColumn >= 1 && nColumn < m_lRows[0].m_nCount && m_lRows[0][nColumn] != NULL)
    {
        *pString = m_lRows[0][nColumn];
    }
    else
    {
        *pString = "";
    }
}

// PC 0x00664070
void CExcelReader::AllocateSpace(int nRow, int nColumn)
{
    while (nRow >= m_lRows.m_nCount)
    {
        m_lRows.Add(List<char*>());
    }
    while (nColumn >= m_lRows[nRow].m_nCount)
    {
        m_lRows[nRow].Add(NULL);
    }
}

char** CExcelReader::GetCellPointer(int nRow, int nColumn)
{
    return &m_lRows[nRow][nColumn];
}

// PC 0x006639F0
void CExcelReader::GetRowLabel(int nRow, CExoString* pString) const
{
    nRow++;
    if (nRow >= 1 && nRow < m_lRows.m_nCount && m_lRows[nRow].m_nCount > 0 && m_lRows[nRow][0] != NULL)
    {
        *pString = m_lRows[nRow][0];
    }
    else
    {
        *pString = "";
    }
}

void CExcelReader::Read(int nSize, int nCount, COleRecord* pRecord, unsigned char* pBuffer)
{
    m_cOleReader.Read(pBuffer != NULL ? pBuffer : m_aRecord, nSize, nCount, pRecord);
}

BOOL CExcelReader::ResolveBIFFVersion()
{
    return TRUE;
}

unsigned int CExcelReader::GetULong(int nOffset, const unsigned char* pBuffer) const
{
    if (pBuffer == NULL)
    {
        pBuffer = m_aRecord;
    }
    return (pBuffer[nOffset + 3] << 24) | (pBuffer[nOffset + 2] << 16) | (pBuffer[nOffset + 1] << 8) | pBuffer[nOffset];
}
