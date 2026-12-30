#ifndef _EXO2DA_H_
#define _EXO2DA_H_

class CRes;
#include "exobase.h"
#include "exoresman.h"
#include "res2da.h"

class CRes2DA;

// The read side of a two dimensional table: the 2DA itself and the Excel reader both serve it.
class I2DAProducer
{
public:
    virtual ~I2DAProducer() {}

    virtual int GetNumColumns() const = 0;
    virtual int GetNumRows() const = 0;
    virtual BOOL GetCExoStringEntry(int nRow, int nColumn, CExoString* pString) const = 0;
    virtual void GetColumnLabel(int nColumn, CExoString* pString) const = 0;
    virtual void GetRowLabel(int nRow, CExoString* pString) const = 0;
};

class C2DA : public CResHelper<CRes2DA, RESTYPE_2DA>, public I2DAProducer
{
public:
    C2DA(CResRef cResRef, BOOL bSetAutoRequest);
    C2DA();
    C2DA(const C2DA& c2DA);
    ~C2DA();

    BOOL GetCExoStringEntry(int nRow, int nColumn, CExoString* pString) const;
    int GetNumColumns() const { return m_nNumColumns; }  // PC 0x00658B70
    int GetNumRows() const { return m_nNumRows; }
    void GetColumnLabel(int nColumn, CExoString* pString) const;
    void GetRowLabel(int nRow, CExoString* pString) const;

    BOOL GetCExoStringEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel,
                            CExoString* pString) const;
    BOOL GetCExoStringEntry(int nRow, const CExoString& sColumnLabel, CExoString* pString) const;
    BOOL GetCExoStringEntry(const CExoString& sRowLabel, int nColumn, CExoString* pString) const;
    BOOL GetFLOATEntry(int nRow, int nColumn, float* pFloat) const;
    BOOL GetFLOATEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, float* pFloat) const;
    BOOL GetFLOATEntry(int nRow, const CExoString& sColumnLabel, float* pFloat) const;
    BOOL GetFLOATEntry(const CExoString& sRowLabel, int nColumn, float* pFloat) const;
    BOOL GetINTEntry(int nRow, int nColumn, int* pInt) const;
    BOOL GetINTEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, int* pInt) const;
    BOOL GetINTEntry(int nRow, const CExoString& sColumnLabel, int* pInt) const;
    BOOL GetINTEntry(const CExoString& sRowLabel, int nColumn, int* pInt) const;
    int GetINTEntry(int nRow, int nColumn) const
    {
        int nValue;
        if (!GetINTEntry(nRow, nColumn, &nValue)) return 0;
        return nValue;
    }
    float GetFLOATEntry(int nRow, int nColumn) const
    {
        float fValue;
        if (!GetFLOATEntry(nRow, nColumn, &fValue)) return 0.0f;
        return fValue;
    }

    BOOL Load2DArray();
    BOOL Load2DArray(const CExoString& sFileName, const CExoString& sSheetName);
    BOOL Load2DArrayDataBytes(char* pData, unsigned long nSize, BOOL bPacked);
    void CopyAsFixed(const I2DAProducer* pProducer);
    void Unload2DArray();
    void CopyAsMutable(const I2DAProducer*);
    BOOL GetVOIDEntry(int, int, void*, int) const;
    BOOL IsBinaryVersion() const;
    BOOL IsEqual(const C2DA&) const;
    BOOL Load2DArray(const char*);
    BOOL SaveBinary2da(char* sFileName);
    BOOL SetBlankEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel);
    BOOL SetBlankEntry(const CExoString& sRowLabel, int nColumn);
    BOOL SetBlankEntry(int nRow, const CExoString& sColumnLabel);
    BOOL SetBlankEntry(int nRow, int nColumn);
    BOOL SetCExoStringEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, const CExoString& sValue);
    BOOL SetCExoStringEntry(const CExoString& sRowLabel, int nColumn, const CExoString& sValue);
    BOOL SetCExoStringEntry(int nRow, const CExoString& sColumnLabel, const CExoString& sValue);
    BOOL SetCExoStringEntry(int nRow, int nColumn, const CExoString& sValue);
    BOOL SetCExoStringEntry(int nRow, int nColumn, const char* sValue);
    void SetCExoStringEntryImpl(int, int, const CExoString&);
    void SetCharStarEntryImpl(int, int, const char*);
    BOOL SetFLOATEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, float fValue);
    BOOL SetFLOATEntry(const CExoString& sRowLabel, int nColumn, float fValue);
    BOOL SetFLOATEntry(int nRow, const CExoString& sColumnLabel, float fValue);
    BOOL SetFLOATEntry(int nRow, int nColumn, float fValue);
    BOOL SetINTEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel, int nValue);
    BOOL SetINTEntry(const CExoString& sRowLabel, int nColumn, int nValue);
    BOOL SetINTEntry(int nRow, const CExoString& sColumnLabel, int nValue);
    BOOL SetINTEntry(int nRow, int nColumn, int nValue);

    int GetColumnIndex(const CExoString& sColumnLabel) const;
    int GetRowIndex(const CExoString& sRowLabel) const;

protected:
    void Construct();
    void Destruct();
    BOOL AllocateMutableData();
    BOOL GetCExoStringEntryImpl(int nRow, int nColumn, CExoString* pString) const;
    const char* GetCharStarEntryImpl(int nRow, int nColumn) const;
    unsigned long GetNextLineLength(char* pBuffer, unsigned long nBufferSize);
    BOOL GetNextToken(char** ppData, unsigned long* pnSize, char* szToken,
                      unsigned long* pnSkipped);
    BOOL SkipNewLines(char** ppData, unsigned long* pnSize);

public:
    CExoString m_sDefaultValue;
    int m_nNumRows;
    int m_nNumColumns;
    BOOL m_bLoaded;
    BOOL m_bDemanded;
    CExoString* m_pRowLabel;
    CExoString* m_pColumnLabel;
    CExoString* m_pArrayData;

    // Packed tables point into one block: label strings, then entry offsets, then entry text.
    BOOL m_bPacked;
    BOOL m_bOwnsPackedData;
    char** m_pRowLabelStrings;
    char** m_pColumnLabelStrings;
    unsigned short* m_pEntryOffsets;
    char* m_pEntryData;
    char* m_pPackedData;

    mutable CExoString m_sLastRowLabel;
    mutable CExoString m_sLastColumnLabel;
    mutable int m_nLastRowIndex;
    mutable int m_nLastColumnIndex;
};

#endif
