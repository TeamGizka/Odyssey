#ifndef _CEXCELREADER_H_
#define _CEXCELREADER_H_

#include "exobase.h"
#include "exo2da.h"

// Reads a worksheet of an Excel workbook (an OLE compound file) into a 2DA.
class CExcelReader : public I2DAProducer
{
public:
    CExcelReader(char* szFileName);
    virtual ~CExcelReader();

    BOOL FileIsOpen();
    void CloseFile();
    void ParseFile(char* szSheetName, C2DA* p2DA);

    int GetNumColumns() const;
    int GetNumRows() const;
    BOOL GetCExoStringEntry(int nRow, int nColumn, CExoString* pString) const;
    void GetColumnLabel(int nColumn, CExoString* pString) const;
    void GetRowLabel(int nRow, CExoString* pString) const;

    BOOL m_bFileOpen;
    unsigned char m_pReaderState[0x499C - 8];
};

#endif
