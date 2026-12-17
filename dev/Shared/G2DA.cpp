#include <windows.h>
#include "m2da.h"

using namespace ECBase;

// PC 0x004ECD50
bool G2DA::GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetIntegerIndex(nRow, nColumnIndex, nValue);
    }
    return false;
}

// PC 0x004ECD90
bool G2DA::GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetBoolIndex(nRow, nColumnIndex, bValue);
    }
    return false;
}

// PC 0x004ECDD0
void G2DA::Reset()
{
    m_bLoaded = false;
    if (m_pData != NULL)
    {
        delete m_pData;
    }
    m_pData = NULL;
    m_nRowCount = 0;
    m_nColumnCount = 0;
}

// PC 0x004ECE30
bool G2DA::GetIndices(int nRowId, unsigned int nColumn, int* pRow, int* pColumn)
{
    *pRow = GetRowIndex(nRowId);
    *pColumn = GetColumnIndex(nColumn);
    return *pRow != -1 && *pColumn != -1;
}

// PC 0x004ECE80
bool G2DA::GetColumnType(int nRowId, unsigned int nColumn, int& nType)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetColumnTypeIndex(nRow, nColumnIndex, nType);
    }
    return false;
}

// PC 0x004ECF60
bool G2DA::IsLoaded() const
{
    return m_bLoaded;
}

// PC 0x004ECFF0
bool G2DA::Unload()
{
    Release();
    return true;
}

// PC 0x004ED000
bool G2DA::GetString(int nRowId, unsigned int nColumn, ECString& sValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetStringIndex(nRow, nColumnIndex, sValue);
    }
    return false;
}

// PC 0x004ED050
bool G2DA::GetFloat(int nRowId, unsigned int nColumn, float& fValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetFloatIndex(nRow, nColumnIndex, fValue);
    }
    return false;
}

// PC 0x004ED0A0
bool G2DA::GetInteger(int nRowId, unsigned int nColumn, int& nValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetIntegerIndex(nRow, nColumnIndex, nValue);
    }
    return false;
}

// PC 0x004ED0F0
bool G2DA::GetBool(int nRowId, unsigned int nColumn, bool& bValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetBoolIndex(nRow, nColumnIndex, bValue);
    }
    return false;
}

bool G2DA::GetStringByRowId(int nRow, unsigned int nColumn, ECString& sValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetStringIndex(nRow, nColumnIndex, sValue);
    }
    return false;
}

bool G2DA::GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetFloatIndex(nRow, nColumnIndex, fValue);
    }
    return false;
}
