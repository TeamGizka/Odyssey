#ifndef M2DA_H
#define M2DA_H

#include "../Shared/BaseClasses/ECString.h"

enum
{
    TWODA_ENGINEEVENTS = 114
};

const int TWODA_COLUMN_SCRIPT = -214696439;

class C2DA
{
public:
    virtual ~C2DA();
    virtual void Load();
    virtual void Unload();
    virtual int GetRowCount() const;
    virtual int GetColumnCount() const;
    virtual bool GetInteger(int nRow, int nColumn, int& nValue);
    virtual bool GetFloat(int nRow, int nColumn, float& fValue);
    virtual bool GetBool(int nRow, int nColumn, bool& bValue);
    virtual bool GetString(int nRow, int nColumn, ECBase::ECString& sValue);
};

class CTwoDimArrays
{
public:
    C2DA* Get2DA(int n2DA);
};

extern CTwoDimArrays* g_pTwoDimArrays;

#endif // M2DA_H
