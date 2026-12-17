#include <windows.h>
#include "m2da.h"
#include "Logging.h"

using namespace ECBase;

// PC 0x004EBB60
void M2DA::Reset()
{
    m_nColumnCount = 0;
    m_nRowCount = 0;
    m_bLoaded = false;
}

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

// PC 0x004EC130
int M2DA::GetRowIndex(int nRowId)
{
    int nCount = m_aRows.GetSize();
    if (nCount == 0)
    {
        return -1;
    }
    int nLow = -1;
    int nHigh = nCount - 1;
    while (nHigh - nLow > 1)
    {
        int nMiddle = (nLow + nHigh) / 2;
        if (nRowId <= m_aRows[nMiddle].GetValueByLabel(G2DA_COLUMN_1, 0))
        {
            nHigh = nMiddle;
        }
        else
        {
            nLow = nMiddle;
        }
    }
    if (m_aRows[nHigh].GetValueByLabel(G2DA_COLUMN_1, 0) == nRowId)
    {
        return nHigh;
    }
    return -1;
}

// PC 0x004EC250
bool M2DA::GetStringIndex(int nRow, int nColumn, ECString& sValue)
{
    if (m_aRows.GetSize() == 0)
    {
        return false;
    }
    EC_ASSERT(nRow < (int)m_aRows.GetSize(), L"GetECStringEntry has row out of bounds");
    EC_ASSERT(nRow < (int)m_aRows.GetSize() && nColumn < (int)m_aRows[nRow].GetStructDefinition().GetFieldCount(), L"GetECStringEntry Row or Column out of bounds");
    if (nRow >= (int)m_aRows.GetSize() || nColumn >= (int)m_aRows[nRow].GetStructDefinition().GetFieldCount())
    {
        return false;
    }
    sValue = m_aRows[nRow].GetValueByLabel(G2DA_COLUMN_1 + nColumn, ECString());
    return true;
}

// PC 0x004EC370
bool M2DA::GetFloatIndex(int nRow, int nColumn, float& fValue)
{
    if (m_aRows.GetSize() == 0 || nRow >= (int)m_aRows.GetSize() || nColumn >= (int)m_aRows[nRow].GetStructDefinition().GetFieldCount())
    {
        return false;
    }
    fValue = m_aRows[nRow].GetValueByLabel(G2DA_COLUMN_1 + nColumn, 0.0f);
    return true;
}

// PC 0x004EC420
bool M2DA::GetIntegerIndex(int nRow, int nColumn, int& nValue)
{
    if (m_aRows.GetSize() == 0 || nRow >= (int)m_aRows.GetSize() || nColumn >= (int)m_aRows[nRow].GetStructDefinition().GetFieldCount())
    {
        return false;
    }
    nValue = m_aRows[nRow].GetValueByLabel(G2DA_COLUMN_1 + nColumn, 0);
    return true;
}

// PC 0x004EC4D0
bool M2DA::GetBoolIndex(int nRow, int nColumn, bool& bValue)
{
    if (m_aRows.GetSize() == 0 || nRow >= (int)m_aRows.GetSize() || nColumn >= (int)m_aRows[nRow].GetStructDefinition().GetFieldCount())
    {
        return false;
    }
    bValue = m_aRows[nRow].GetValueByLabel(G2DA_COLUMN_1 + nColumn, (unsigned char)0) != 0;
    return true;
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

// PC 0x004EC7A0
M2DA::M2DA(const wchar_t* szName)
{
    Reset();
    m_sName = szName;
}

// PC 0x004EC830
M2DA::M2DA(const ECString& sName)
{
    Reset();
    m_sName = sName;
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

// PC 0x004EC910
int M2DA::AddRow(int nRowId)
{
    int nCount = m_aRows.GetSize();
    if (nCount == 0)
    {
        m_aRows.Add(GFFStructReader());
        return 0;
    }
    int nLow = -1;
    int nHigh = nCount;
    while (nHigh - nLow > 1)
    {
        int nMiddle = (nLow + nHigh) / 2;
        int nMiddleId = m_aRows[nMiddle].GetValueByLabel(G2DA_COLUMN_1, 0);
        if (nRowId < nMiddleId)
        {
            nHigh = nMiddle;
        }
        else if (nRowId > nMiddleId)
        {
            nLow = nMiddle;
        }
        else
        {
            return -1;
        }
    }
    m_aRows.InsertAt(GFFStructReader(), nHigh);
    return nHigh;
}

// PC 0x004ECA10
bool M2DA::MergeTable(G2DA* pTable)
{
    if (pTable == NULL || pTable->GetColumnIndex(TWODA_COLUMN_ID) != 0)
    {
        return false;
    }
    for (int i = 0; i < pTable->GetRowCount(); ++i)
    {
        int nRowId;
        if (pTable->GetIntegerIndex(i, 0, nRowId) == true)
        {
            int nRow = AddRow(nRowId);
            if (nRow != -1)
            {
                pTable->GetRow(i, m_aRows[nRow]);
            }
        }
    }
    m_nRowCount = m_aRows.GetSize();
    if (m_nColumnCount == 0)
    {
        m_nColumnCount = pTable->GetColumnCount();
    }
    if (m_nColumnCount > 0 && m_nRowCount > 0)
    {
        m_bLoaded = true;
    }
    return true;
}

// PC 0x004ECAF0
M2DA::~M2DA()
{
    Clear();
}

// PC 0x004ECB60
bool M2DA::LoadTable(G2DA* pTable, bool bRenumber)
{
    if (pTable == NULL || !pTable->Load())
    {
        return false;
    }
    if (bRenumber)
    {
        pTable->RenumberRows(GetRowCount() + 1);
    }
    MergeTable(pTable);
    return true;
}

// PC 0x004ECBB0
bool M2DA::AddTable(const ECString& sName, bool bRenumber)
{
    if (sName.GetLength() != 0)
    {
        G2DA* pTable = new G2DA(sName);
        if (pTable != NULL)
        {
            if (LoadTable(pTable, bRenumber))
            {
                m_aTables.Add(pTable);
                return true;
            }
            delete pTable;
        }
    }
    return false;
}

// PC 0x004ECC90
int M2DA::AddTables(ECLinkedList<ECString>* pNames, bool bRenumber)
{
    int nCount = 0;
    if (pNames != NULL)
    {
        int nLength = m_sName.GetLength();
        if (nLength != 0)
        {
            ECLinkedList<ECString>::Position position;
            pNames->First(position);
            while (position.m_bValid)
            {
                ECString& sName = *position.m_It;
                if (sName.ComparePrefixNoCase(m_sName, nLength) == true && AddTable(sName, bRenumber))
                {
                    ++nCount;
                }
                pNames->Next(position);
            }
            return nCount;
        }
    }
    return -1;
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
