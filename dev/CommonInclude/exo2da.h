#ifndef _EXO2DA_H_
#define _EXO2DA_H_

class CRes;
#include "exobase.h"
#include "exoresman.h"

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
    ~C2DA();

    int GetNumColumns() const;
    int GetNumRows() const { return m_nNumRows; }
    BOOL GetCExoStringEntry(int nRow, int nColumn, CExoString* pString) const;
    void GetColumnLabel(int nColumn, CExoString* pString) const;
    void GetRowLabel(int nRow, CExoString* pString) const;

    BOOL GetCExoStringEntry(const CExoString& sRowLabel, const CExoString& sColumnLabel,
                            CExoString* pString) const;
    BOOL GetCExoStringEntry(int nRow, const CExoString& sColumnLabel, CExoString* pString) const;
    BOOL GetCExoStringEntry(const CExoString& sRowLabel, int nColumn, CExoString* pString) const;
    BOOL GetFLOATEntry(int nRow, int nColumn, float* pFloat) const;
    BOOL GetFLOATEntry(int nRow, const CExoString& sColumnLabel, float* pFloat) const;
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
    BOOL Load2DArrayDataBytes(char* pData, unsigned int nSize, BOOL bPacked);
    void CopyAsFixed(const I2DAProducer* pProducer);
    void Unload2DArray();

    int GetColumnIndex(const CExoString& sColumnLabel) const;
    int GetRowIndex(const CExoString& sRowLabel) const;

protected:
    void Construct();
    void Destruct();
    BOOL AllocateMutableData();
    BOOL GetCExoStringEntryImpl(int nRow, int nColumn, CExoString* pString) const;
    const char* GetCharStarEntryImpl(int nRow, int nColumn) const;
    unsigned int GetNextLineLength(char* pBuffer, unsigned int nBufferSize);
    BOOL GetNextToken(char** pBuffer, unsigned int* pBufferSize, char* pToken,
                      unsigned int* pLeadingWhiteSpaceSize);
    BOOL SkipNewLines(char** pBuffer, unsigned int* pBufferSize);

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
