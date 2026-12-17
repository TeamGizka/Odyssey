#ifndef M2DA_H
#define M2DA_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "GFFReader.h"

enum
{
    TWODA_PROPERTIES = 98,
    TWODA_SURVIVAL = 112,
    TWODA_ENGINEEVENTS = 114,
    TWODA_RANGES = 134,
    TWODA_EXPERIENCE = 164
};

const int TWODA_COLUMN_SCRIPT = -214696439;
const int TWODA_COLUMN_NAME_STRREF = 410244073;
const int TWODA_COLUMN_PRIMARY_RANGE = 0x45BD822C;
const int TWODA_COLUMN_RANGE = 0x81F2A384;
const int TWODA_COLUMN_DETECT_LEVEL = 0xAFE43727;
const int TWODA_COLUMN_HOSTILITY = 0x0E855E11;
const int TWODA_COLUMN_RACE = 0x79E65274;
const int TWODA_COLUMN_SUBTYPE = 0x59CC31ED;
const int TWODA_COLUMN_LEVEL = 0xA891EF11;
const int TWODA_COLUMN_STEALTH = 0x7D392386;
const int TWODA_COLUMN_MAX = 0x61D4DEBF;
const int TWODA_COLUMN_XP = 0xA0F02E99;

class G2DA;

class C2DASource
{
public:
    virtual ~C2DASource()
    {
    }
    virtual bool IsLoaded() const = 0;
    virtual bool Load() = 0;
    virtual bool Unload() = 0;
    virtual int GetColumnCount() const = 0;
    virtual int GetRowCount() const = 0;
    virtual int GetColumnIndex(unsigned int nColumn) = 0;
    virtual int GetRowIndex(int nRowId) = 0;
    virtual bool GetString(int nRowId, unsigned int nColumn, ECBase::ECString& sValue) = 0;
    virtual bool GetFloat(int nRowId, unsigned int nColumn, float& fValue) = 0;
    virtual bool GetInteger(int nRowId, unsigned int nColumn, int& nValue) = 0;
    virtual bool GetBool(int nRowId, unsigned int nColumn, bool& bValue) = 0;
    virtual bool GetStringIndex(int nRow, int nColumn, ECBase::ECString& sValue) = 0;
    virtual bool GetFloatIndex(int nRow, int nColumn, float& fValue) = 0;
    virtual bool GetIntegerIndex(int nRow, int nColumn, int& nValue) = 0;
    virtual bool GetBoolIndex(int nRow, int nColumn, bool& bValue) = 0;
    virtual bool GetStringByRowId(int nRow, unsigned int nColumn, ECBase::ECString& sValue) = 0;
    virtual bool GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue) = 0;
    virtual bool GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue) = 0;
    virtual bool GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue) = 0;
    virtual bool GetColumnType(int nRowId, unsigned int nColumn, int& nType) = 0;
    virtual bool GetColumnTypeIndex(int nRow, int nColumn, int& nType) = 0;
};

class M2DA : public C2DASource
{
public:
    virtual ~M2DA();
    virtual bool IsLoaded() const
    {
        return m_bLoaded;
    }
    virtual bool Load()
    {
        return false;
    }
    virtual bool Unload();
    virtual int GetColumnCount() const
    {
        return m_nColumnCount;
    }
    virtual int GetRowCount() const
    {
        return m_nRowCount;
    }
    virtual int GetColumnIndex(unsigned int nColumn);
    virtual int GetRowIndex(int nRowId);
    virtual bool GetString(int nRowId, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloat(int nRowId, unsigned int nColumn, float& fValue);
    virtual bool GetInteger(int nRowId, unsigned int nColumn, int& nValue);
    virtual bool GetBool(int nRowId, unsigned int nColumn, bool& bValue);
    virtual bool GetStringIndex(int nRow, int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatIndex(int nRow, int nColumn, float& fValue);
    virtual bool GetIntegerIndex(int nRow, int nColumn, int& nValue);
    virtual bool GetBoolIndex(int nRow, int nColumn, bool& bValue);
    virtual bool GetStringByRowId(int nRow, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue);
    virtual bool GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue);
    virtual bool GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue);
    virtual bool GetColumnType(int nRowId, unsigned int nColumn, int& nType);
    virtual bool GetColumnTypeIndex(int nRow, int nColumn, int& nType);

    bool GetIndices(int nRowId, unsigned int nColumn, int* pRow, int* pColumn);
    void Clear();

    ECBase::ECString                    m_sName;
    ECBase::ECDynArray<GFFStructReader> m_aRows;
    ECBase::ECDynArray<G2DA*>           m_aTables;
    int                                 m_nColumnCount;
    int                                 m_nRowCount;
    bool                                m_bLoaded;
};

class G2DA : public C2DASource
{
public:
    virtual ~G2DA();
    virtual bool IsLoaded() const;
    virtual bool Load();
    virtual bool Unload();
    virtual int GetColumnCount() const
    {
        return m_nColumnCount;
    }
    virtual int GetRowCount() const
    {
        return m_nRowCount;
    }
    virtual int GetColumnIndex(unsigned int nColumn);
    virtual int GetRowIndex(int nRowId);
    virtual bool GetString(int nRowId, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloat(int nRowId, unsigned int nColumn, float& fValue);
    virtual bool GetInteger(int nRowId, unsigned int nColumn, int& nValue);
    virtual bool GetBool(int nRowId, unsigned int nColumn, bool& bValue);
    virtual bool GetStringIndex(int nRow, int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatIndex(int nRow, int nColumn, float& fValue);
    virtual bool GetIntegerIndex(int nRow, int nColumn, int& nValue);
    virtual bool GetBoolIndex(int nRow, int nColumn, bool& bValue);
    virtual bool GetStringByRowId(int nRow, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue);
    virtual bool GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue);
    virtual bool GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue);
    virtual bool GetColumnType(int nRowId, unsigned int nColumn, int& nType);
    virtual bool GetColumnTypeIndex(int nRow, int nColumn, int& nType);

    bool GetIndices(int nRowId, unsigned int nColumn, int* pRow, int* pColumn);
    void Reset();
    void Release();

    bool             m_bLoaded;
    ECBase::ECString m_sName;
    void*            m_pResource;
    char*            m_pData;
    int              m_nColumnCount;
    int              m_nRowCount;
};

class CTwoDimArrays
{
public:
    C2DASource* Get2DA(int n2DA);
    C2DASource* Get2DA(const ECBase::ECString& sName);
};

class CRules
{
public:
    void*          m_pRulesData;
    CTwoDimArrays* m_p2DArrays;

    bool Get2DAFloat(int n2DA, int nRow, unsigned int nColumn, float& fValue);
};

extern CRules* g_pRules;
extern CTwoDimArrays* g_pTwoDimArrays;

#endif // M2DA_H
