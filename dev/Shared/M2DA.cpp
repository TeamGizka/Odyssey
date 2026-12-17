#include <windows.h>
#include "m2da.h"

using namespace ECBase;

// PC 0x004EBB70
bool M2DA::GetStringByRowId(int nRow, unsigned int nColumn, ECString& sValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetStringIndex(nRow, nColumnIndex, sValue);
    }
    return false;
}

// PC 0x004EBBB0
bool M2DA::GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetFloatIndex(nRow, nColumnIndex, fValue);
    }
    return false;
}

// PC 0x004EBBF0
bool M2DA::GetIndices(int nRowId, unsigned int nColumn, int* pRow, int* pColumn)
{
    if (pRow == NULL || pColumn == NULL)
    {
        return false;
    }
    *pRow = GetRowIndex(nRowId);
    *pColumn = GetColumnIndex(nColumn);
    return *pRow != -1 && *pColumn != -1;
}

// PC 0x004EBC50
bool M2DA::GetColumnType(int nRowId, unsigned int nColumn, int& nType)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetColumnTypeIndex(nRow, nColumnIndex, nType);
    }
    return false;
}

// PC 0x004EBD80
bool M2DA::GetString(int nRowId, unsigned int nColumn, ECString& sValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetStringIndex(nRow, nColumnIndex, sValue);
    }
    return false;
}

// PC 0x004EBDD0
bool M2DA::GetFloat(int nRowId, unsigned int nColumn, float& fValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetFloatIndex(nRow, nColumnIndex, fValue);
    }
    return false;
}

// PC 0x004EBE20
bool M2DA::GetInteger(int nRowId, unsigned int nColumn, int& nValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetIntegerIndex(nRow, nColumnIndex, nValue);
    }
    return false;
}

// PC 0x004EBE70
bool M2DA::GetBool(int nRowId, unsigned int nColumn, bool& bValue)
{
    int nRow;
    int nColumnIndex;
    if (GetIndices(nRowId, nColumn, &nRow, &nColumnIndex))
    {
        return GetBoolIndex(nRow, nColumnIndex, bValue);
    }
    return false;
}

// PC 0x004EC0E0
int M2DA::GetColumnIndex(unsigned int nColumn)
{
    if (m_aTables.GetSize() != 0)
    {
        return m_aTables[0]->GetColumnIndex(nColumn);
    }
    return -1;
}

// PC 0x004EC580
bool M2DA::GetColumnTypeIndex(int nRow, int nColumn, int& nType)
{
    for (unsigned int i = 0; i < m_aTables.GetSize() && m_aTables[i] != NULL; ++i)
    {
        int nTableType = -1;
        if (m_aTables[i]->GetColumnTypeIndex(nRow, nColumn, nTableType))
        {
            nType = nTableType;
            return true;
        }
    }
    nType = -1;
    return false;
}

// PC 0x004EC8C0
void M2DA::Clear()
{
    m_nColumnCount = 0;
    m_nRowCount = 0;
    m_bLoaded = false;
    m_sName = L"";
    m_aRows.DeleteAll(true);
    m_aTables.DeleteAll(true);
}

// PC 0x004EC900
bool M2DA::Unload()
{
    Clear();
    return true;
}

// PC 0x004ECAF0
M2DA::~M2DA()
{
    Clear();
}

bool M2DA::GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetIntegerIndex(nRow, nColumnIndex, nValue);
    }
    return false;
}

bool M2DA::GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue)
{
    int nColumnIndex = GetColumnIndex(nColumn);
    if (nColumnIndex != -1)
    {
        return GetBoolIndex(nRow, nColumnIndex, bValue);
    }
    return false;
}
