#ifndef _CEXCELREADER_H_
#define _CEXCELREADER_H_

#include "exobase.h"
#include "exo2da.h"
#include "colereader.h"
#include "fastmemman.h"
#include "../Aurora/aurlist.h"

#define EXCEL_MAX_RECORD_SIZE 18000
#define EXCEL_SHEET_NAME_SIZE 32
#define EXCEL_NUMBER_SIZE     128

// The records of a workbook stream that the reader understands.
#define EXCEL_RECORD_NUMBER2      0x0003
#define EXCEL_RECORD_FORMULA      0x0006
#define EXCEL_RECORD_EOF          0x000A
#define EXCEL_RECORD_CONTINUE     0x003C
#define EXCEL_RECORD_XF2          0x0043
#define EXCEL_RECORD_BOUNDSHEET   0x0085
#define EXCEL_RECORD_MULRK        0x00BD
#define EXCEL_RECORD_MULBLANK     0x00BE
#define EXCEL_RECORD_XF           0x00E0
#define EXCEL_RECORD_SST          0x00FC
#define EXCEL_RECORD_LABELSST     0x00FD
#define EXCEL_RECORD_NUMBER_FMT2  0x0103
#define EXCEL_RECORD_BLANK        0x0201
#define EXCEL_RECORD_INTEGER      0x0202
#define EXCEL_RECORD_NUMBER       0x0203
#define EXCEL_RECORD_LABEL        0x0204
#define EXCEL_RECORD_STRING       0x0207
#define EXCEL_RECORD_RK           0x027E
#define EXCEL_RECORD_NUMBER_FMT3  0x0303
#define EXCEL_RECORD_BOF          0x0809

#define EXCEL_BOF_WORKSHEET       0x0010
#define EXCEL_BIFF7               7
#define EXCEL_BIFF8               8

// A floating point number of the file and its bytes.
union UExcelDouble
{
    double fValue;
    unsigned char aBytes[8];
};

// Reads a worksheet of an Excel workbook (an OLE compound file) into a 2DA.
class CExcelReader : public I2DAProducer
{
public:
    CExcelReader(char* szFileName);
    virtual ~CExcelReader();

    BOOL FileIsOpen();
    FILE* GetFile();
    void CloseFile();
    void ParseFile(char* szSheetName, C2DA* p2DA);
    void Read(int, int, COleRecord*, unsigned char*);
    BOOL ResolveBIFFVersion();
    int UnicodeStringSize(const unsigned char*);
    int UnicodeStrlen(const unsigned char*);

    int GetNumColumns() const;
    int GetNumRows() const;
    BOOL GetCExoStringEntry(int nRow, int nColumn, CExoString* pString) const;
    void GetColumnLabel(int nColumn, CExoString* pString) const;
    void GetRowLabel(int nRow, CExoString* pString) const;

protected:
    void Initialize();
    void OpenFile(char* szFileName);
    void FreeSheet();
    void FreeSST();
    void ParseTable(COleRecord* pRecord, char* szSheetName, C2DA* p2DA);
    BOOL CheckReadingCurrentSheet(BOOL bExact);
    void InitializeSheet();
    BOOL BooleanRead(int nSize, int nCount, COleRecord* pRecord, unsigned char* pBuffer = NULL);
    int GetShort(int nOffset, const unsigned char* pBuffer = NULL) const;
    BOOL EndOfFile(COleRecord* pRecord);
    BOOL GetRecord(COleRecord* pRecord, int& nType, int& nSize);
    void ParseGlobalRecord(int nType, int nSize);
    char* GetCurrentSheetName();
    void ParseSST();
    char* ResolveUnicodeString(const unsigned char* pData);
    void ResolveSheetTo2DA();
    void ParseSheetRecord(int nType, int nSize);
    void AllocateSpace(int nRow, int nColumn);
    char** GetCellPointer(int nRow, int nColumn);
    char* FormatDouble(int nOffset, int nFormat);
    char* ResolveNumberToString(double fValue, int nFormat);
    char* ResolveRK(int nOffset, int nFormat);
    int GetLong(int nOffset, const unsigned char* pBuffer = NULL) const;
    void ParseUnicodeString(char* szOutput, int* pLength, int* pSize, const unsigned char* pData);
    char* ConvertCharacter(int nCharacter);
    unsigned int GetULong(int nOffset, const unsigned char* pBuffer = NULL) const;

    FILE* m_pFile;
    COleReader m_cOleReader;
    C2DA* m_p2DA;
    int m_nVersion;
    List<char*> m_lSheetNames;
    int m_nCurrentSheet;
    char m_szSheetName[EXCEL_SHEET_NAME_SIZE];
    BOOL m_bReadingSheet;
    BOOL m_bWorksheet;
    int m_nHeaderSize;
    unsigned char m_aRecord[EXCEL_MAX_RECORD_SIZE];
    List<char> m_lBuffer;
    char m_szCharacter[2];
    char m_szNumber[EXCEL_NUMBER_SIZE];
    int m_nSSTSize;
    unsigned char* m_pSST;
    char* m_pSSTText;
    List<char*> m_lSST;
    List<List<char*> > m_lRows;
    int m_nLastRecord;
    char** m_pFormulaCell;
    List<int> m_lFormats;
    CFastMemoryManager m_cMemory;
};

#endif
