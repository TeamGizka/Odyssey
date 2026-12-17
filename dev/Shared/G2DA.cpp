#include <windows.h>
#include "m2da.h"
#include "Logging.h"
#include "WorldDatabase/WorldDatabase.h"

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
    if (m_pReader != NULL)
    {
        delete m_pReader;
    }
    m_pReader = NULL;
    m_nRowCount = 0;
    m_nColumnCount = 0;
}

// PC 0x004ECE00
void G2DA::Release()
{
    if (m_pReader != NULL)
    {
        delete m_pReader;
        m_pReader = NULL;
    }
    m_Resource.Release();
    m_bLoaded = false;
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

// PC 0x004ECED0
G2DA::G2DA(const ECString& sName)
{
    m_pReader = NULL;
    Reset();
    m_sName = sName;
}

// PC 0x004ECF60
bool G2DA::IsLoaded() const
{
    return m_bLoaded;
}

// PC 0x004ECF70
int G2DA::GetColumnCount() const
{
    return m_nColumnCount;
}

// PC 0x004ECF80
G2DA::~G2DA()
{
    Release();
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

// PC 0x004ED160
int G2DA::GetColumnIndex(unsigned int nColumn)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructListReader columns = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_LIST));
    unsigned int nCount = columns.GetElementCount();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        GFFStructReader column = columns.GetElement(i);
        const GFFField* pField = column.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_HASH);
        if (column.GetValue(pField, 0u) == nColumn)
        {
            return i;
        }
    }
    return -1;
}

// PC 0x004ED250
int G2DA::GetRowIndex(int nRowId)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructListReader rows = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST));
    unsigned int nCount = rows.GetElementCount();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        GFFStructReader row = rows.GetElement(i);
        const GFFField* pField = row.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_1);
        if (row.GetValue(pField, 0) == nRowId)
        {
            return i;
        }
    }
    return -1;
}

// PC 0x004ED340
bool G2DA::Load()
{
    if (m_bLoaded == true)
    {
        return true;
    }
    if (m_Resource.m_pResource == NULL)
    {
        m_Resource = WorldDatabase::DemandResource(m_sName);
        if (m_Resource.m_pResource == NULL)
        {
            EC_LOG(EC::LogType_Error, L"Failed to load %ls", m_sName.c_str());
            return false;
        }
    }
    m_pReader = new GFFReader((const char*)m_Resource.GetData(), m_Resource.GetSize());
    if (m_pReader == NULL || !m_pReader->IsValid())
    {
        m_Resource.Release();
        return false;
    }
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructListReader rows = root.GetListByLabel(G2DA_ROW_LIST);
    GFFStructListReader columns = root.GetListByLabel(G2DA_COLUMN_LIST);
    m_nRowCount = rows.GetElementCount();
    m_nColumnCount = columns.GetElementCount();
    m_bLoaded = true;
    return true;
}

// PC 0x004ED4E0
bool G2DA::GetStringIndex(int nRow, int nColumn, ECString& sValue)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructReader row = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST)).GetElement(nRow);
    sValue = row.GetValueByLabel(G2DA_COLUMN_1 + nColumn, ECString());
    return true;
}

// PC 0x004ED620
bool G2DA::GetFloatIndex(int nRow, int nColumn, float& fValue)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructReader row = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST)).GetElement(nRow);
    float fDefault = 0.0f;
    const GFFField* pField = row.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_1 + nColumn);
    fValue = row.GetValue(pField, fDefault);
    return true;
}

// PC 0x004ED6F0
bool G2DA::GetIntegerIndex(int nRow, int nColumn, int& nValue)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructReader row = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST)).GetElement(nRow);
    int nDefault = 0;
    const GFFField* pField = row.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_1 + nColumn);
    nValue = row.GetValue(pField, nDefault);
    return true;
}

// PC 0x004ED7C0
bool G2DA::GetBoolIndex(int nRow, int nColumn, bool& bValue)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructReader row = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST)).GetElement(nRow);
    unsigned char nDefault = 0;
    const GFFField* pField = row.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_1 + nColumn);
    bValue = row.GetValue(pField, nDefault) != 0;
    return true;
}

// PC 0x004ED8A0
bool G2DA::GetRow(int nRow, GFFStructReader& row)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructListReader rows = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST));
    if ((int)rows.GetElementCount() > nRow)
    {
        row = rows.GetElement(nRow);
        return true;
    }
    return false;
}

// PC 0x004ED970
bool G2DA::GetColumnTypeIndex(int nRow, int nColumn, int& nType)
{
    EC_ASSERT(m_pReader, NULL);
    EC_ASSERT(m_Resource.m_pResource, NULL);
    GFFStructReader root = m_pReader->GetRootStruct();
    if (((const GFFHeader*)m_pReader->m_pBuffer)->m_nFileVersion == G2DA_VERSION_0_2)
    {
        GFFStructListReader columns = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_LIST));
        GFFStructReader column = columns.GetElement(nColumn);
        unsigned char nDefault = 0;
        const GFFField* pField = column.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_TYPE);
        nType = column.GetValue(pField, nDefault);
        return true;
    }
    else
    {
        bool bResult = false;
        GFFStructReader row = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST)).GetElement(nRow);
        if (row.m_pData != NULL)
        {
            const GFFField* pField = row.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_1 + nColumn);
            if (pField != NULL)
            {
                switch (pField->m_Type.m_nType)
                {
                case GFF_TYPE_UINT8:
                    nType = TWODA_TYPE_BOOL;
                    bResult = true;
                    break;
                case GFF_TYPE_INT32:
                    nType = TWODA_TYPE_INT;
                    bResult = true;
                    break;
                case GFF_TYPE_FLOAT32:
                    nType = TWODA_TYPE_FLOAT;
                    bResult = true;
                    break;
                case GFF_TYPE_ECSTRING:
                    nType = TWODA_TYPE_STRING;
                    bResult = true;
                    break;
                default:
                    EC_ASSERT(false, NULL);
                    break;
                }
            }
        }
        return bResult;
    }
}

// PC 0x004EDBA0
bool G2DA::RenumberRows(int nFirstRowId)
{
    GFFStructReader root = m_pReader->GetRootStruct();
    GFFStructListReader rows = root.GetList(root.GetStructDefinition().GetFieldByLabel(G2DA_ROW_LIST));
    unsigned int nCount = rows.GetElementCount();
    int nRowId = nFirstRowId;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        GFFStructReader row = rows.GetElement(i);
        const GFFField* pField = row.GetStructDefinition().GetFieldByLabel(G2DA_COLUMN_1);
        if (pField != NULL)
        {
            int* pRowId = (int*)(row.m_pData + pField->m_nOffset);
            if (pRowId != NULL)
            {
                *pRowId = nRowId++;
            }
        }
    }
    return true;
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
