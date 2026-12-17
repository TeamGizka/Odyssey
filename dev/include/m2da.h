#ifndef M2DA_H
#define M2DA_H

#include "../Shared/BaseClasses/ECString.h"

enum
{
    TWODA_ENGINEEVENTS = 114
};

const int TWODA_COLUMN_SCRIPT = -214696439;
const int TWODA_COLUMN_NAME_STRREF = 410244073;

class C2DA
{
public:
    virtual ~C2DA();
    virtual bool Load();
    virtual bool Unload();
    virtual bool IsLoaded() const;
    virtual int GetColumnCount() const;
    virtual int GetRowCount() const;
    virtual int GetColumnIndex(unsigned int nColumn) const;
    virtual int GetRowIndex(int nRowId) const;
    virtual bool GetString(int nRow, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloat(int nRow, unsigned int nColumn, float& fValue);
    virtual bool GetInteger(int nRow, unsigned int nColumn, int& nValue);
    virtual bool GetBool(int nRow, unsigned int nColumn, bool& bValue);
    virtual bool GetStringIndex(int nRow, int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatIndex(int nRow, int nColumn, float& fValue);
    virtual bool GetIntegerIndex(int nRow, int nColumn, int& nValue);
    virtual bool GetBoolIndex(int nRow, int nColumn, bool& bValue);
    virtual bool GetStringByRowId(int nRowId, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatByRowId(int nRowId, unsigned int nColumn, float& fValue);
    virtual bool GetIntegerByRowId(int nRowId, unsigned int nColumn, int& nValue);
    virtual bool GetBoolByRowId(int nRowId, unsigned int nColumn, bool& bValue);
};

class CTwoDimArrays
{
public:
    C2DA* Get2DA(int n2DA);
    C2DA* Get2DA(const ECBase::ECString& sName);
};

class CRules
{
public:
    void*          m_pRulesData;
    CTwoDimArrays* m_p2DArrays;
};

extern CRules* g_pRules;
extern CTwoDimArrays* g_pTwoDimArrays;

#endif // M2DA_H
