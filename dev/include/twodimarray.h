





#ifndef _2DA_H
#define _2DA_H

class CRes;
#include "exobase.h"
#include "exoresman.h"



class CRes2DA;




























class C2DA : public CResHelper<CRes2DA, RESTYPE_2DA>
{
public:
    C2DA(CResRef cResRef, BOOL bRequest);
    virtual ~C2DA();

    int GetColumnIndex(const CExoString& sColumnLabel);
    int GetRowIndex(const CExoString& sRowLabel);
    BOOL GetCExoStringEntry(int nRow, int nColumn, CExoString* psEntry);
    BOOL GetCExoStringEntry(int nRow, const CExoString& sColumn,
                            CExoString* psEntry);
    BOOL GetCExoStringEntry(const CExoString& sRow, const CExoString& sColumn,
                            CExoString* psEntry);
    BOOL GetCExoStringEntry(const CExoString& sRow, int nColumn,
                            CExoString* psEntry);
    BOOL SetCExoStringEntry(int nRow, int nColumn, const CExoString& sValue);
    BOOL GetFLOATEntry(int nRow, int nColumn, float* pfEntry);
    BOOL GetFLOATEntry(int nRow, const CExoString& sColumn, float* pfEntry);
    BOOL GetFLOATEntry(const CExoString& sRow, const CExoString& sColumn,
                       float* pfEntry);
    BOOL GetFLOATEntry(const CExoString& sRow, int nColumn, float* pfEntry);
    BOOL GetINTEntry(int nRow, int nColumn, int* pnEntry);
    BOOL GetINTEntry(int nRow, const CExoString& sColumn, int* pnEntry);
    BOOL GetINTEntry(const CExoString& sRow, const CExoString& sColumn,
                     int* pnEntry);
    BOOL GetINTEntry(const CExoString& sRow, int nColumn, int* pnEntry);

    unsigned long GetNextLineLength(char* pData, unsigned long nSize);
    BOOL GetNextToken(char** ppData, unsigned long* pnSize, char* szToken,
                      unsigned long* pnSkipped);
    BOOL SkipNewLines(char** ppData, unsigned long* pnSize);
    BOOL Load2DArray();
    void Unload2DArray();

    BOOL SaveBinary2da(char* sFileName);

    BOOL SetINTEntry(int nRow, int nColumn, int nValue);
    BOOL SetINTEntry(int nRow, const CExoString& sColumn, int nValue);
    BOOL SetINTEntry(const CExoString& sRow, const CExoString& sColumn, int nValue);
    BOOL SetINTEntry(const CExoString& sRow, int nColumn, int nValue);
    BOOL SetFLOATEntry(int nRow, int nColumn, float fValue);
    BOOL SetFLOATEntry(int nRow, const CExoString& sColumn, float fValue);
    BOOL SetFLOATEntry(const CExoString& sRow, const CExoString& sColumn, float fValue);
    BOOL SetFLOATEntry(const CExoString& sRow, int nColumn, float fValue);


    int GetNumRows() { return m_nNumRows; }
    BOOL SetBlankEntry(const CExoString& sRow, const CExoString& sColumn);
    BOOL SetBlankEntry(const CExoString& sRow, int nColumn);
    BOOL SetBlankEntry(int nRow, const CExoString& sColumn);
    BOOL SetBlankEntry(int nRow, int nColumn);
    BOOL SetCExoStringEntry(const CExoString& sRow, const CExoString& sColumn, const CExoString& sValue);
    BOOL SetCExoStringEntry(const CExoString& sRow, int nColumn, const CExoString& sValue);
    BOOL SetCExoStringEntry(int nRow, const CExoString& sColumn, const CExoString& sValue);

    CExoString m_sDefaultValue;
    int m_nNumRows;
    int m_nNumColumns;
    BOOL m_bLoaded;
    CExoString* m_pRowLabel;
    CExoString* m_pColumnLabel;
    CExoString** m_pArrayData;
    BOOL m_bPacked;
    char* m_pEntryData;
    unsigned short* m_pEntryOffsets;
    char* m_pLabelData;
    unsigned short* m_pRowLabelOffsets;
    unsigned short* m_pColumnLabelOffsets;


    BOOL GetFLOATEntry(int nRow, CExoString* psColumn, float* pfValue);
};

#endif
