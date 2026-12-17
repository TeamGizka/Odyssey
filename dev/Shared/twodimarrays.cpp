#include "../include/m2da.h"
#include "Logging.h"
#include "ResMan/ResourceManager.h"
#include <windows.h>

using namespace ECBase;

// The engine build of the toolset logs a 2DA access from a thread other than the main one;
// the check is compiled out of the shipped build.
#define TWODA_CHECK_THREAD()

// Tables with an ID in this range are read from their own file alone; the others are merged
// from every file whose name starts with the table name.
enum
{
    TWODA_SINGLE_FILE_ID_FIRST = 10001,
    TWODA_SINGLE_FILE_ID_LAST = 10999
};

// PC 0x004DF4F0
bool CTwoDimArrays::GetTableId(int nIndex, int& nId)
{
    if (m_pTableList == NULL)
    {
        return false;
    }
    int nColumn = m_pTableList->GetColumnIndex(TWODA_COLUMN_ID);
    return m_pTableList->GetIntegerIndex(nIndex, nColumn, nId);
}

// PC 0x004DF530
bool CTwoDimArrays::GetTableName(int nIndex, ECString& sName)
{
    if (m_pTableList == NULL)
    {
        return false;
    }
    int nColumn = m_pTableList->GetColumnIndex(TWODA_COLUMN_NAME);
    return m_pTableList->GetStringIndex(nIndex, nColumn, sName);
}

// PC 0x004DF580
C2DASource* CTwoDimArrays::Get2DA(int n2DA)
{
    TWODA_CHECK_THREAD();
    int nIndex = m_pTableList->GetRowIndex(n2DA);
    if (nIndex == -1)
    {
        EC_LOG(EC::LogType_Error, L"CTwoDimArrays::Get2DA, ID %d does not exist!", n2DA);
        return NULL;
    }
    if (nIndex < 0 || m_ppTables[nIndex] == NULL)
    {
        ECString sFileName;
        ECString sName;
        if (!GetTableName(nIndex, sName))
        {
            EC_LOG(EC::LogType_Error, L"Error! %s 2da was not found at index %d", sName.c_str(), nIndex);
            return NULL;
        }
    }
    return m_ppTables[nIndex];
}

// PC 0x004DF870
int CTwoDimArrays::UnloadG2DAs()
{
    ECMap<unsigned int, C2DASource*>::Position position = m_G2DAs.GetHeadPosition();
    while (position.m_bValid)
    {
        C2DASource* pTable = m_G2DAs.GetValue(position);
        if (pTable != NULL)
        {
            pTable->Unload();
            delete pTable;
        }
        m_G2DAs.GetNext(position);
    }
    m_G2DAs.clear();
    return 1;
}

// PC 0x004DF940
void CTwoDimArrays::UnloadM2DAs()
{
    for (int i = 0; i < m_nTableCount; ++i)
    {
        if (m_ppTables[i] != NULL)
        {
            delete m_ppTables[i];
            m_ppTables[i] = NULL;
        }
    }
    m_M2DAs.clear();
}

// PC 0x004E0590
C2DASource* CTwoDimArrays::Get2DA(const ECString& sName)
{
    TWODA_CHECK_THREAD();
    if (!sName.IsEmpty())
    {
        unsigned int nHash = sName.Trim(L" \t").LowerCase().GetHash();
        if (m_M2DAs.find(nHash) != m_M2DAs.end())
        {
            return m_M2DAs[nHash];
        }
        if (m_G2DAs.Exists(nHash))
        {
            return m_G2DAs[nHash];
        }
        EC_LOG(EC::LogType_Error, L"Could not find 2DA resource: %ls", sName.c_str());
    }
    return NULL;
}

// PC 0x004E0690
void CTwoDimArrays::AddM2DA(int nIndex, const ECString& sName, ECLinkedList<ECString>* pFiles)
{
    M2DA* pTable = new M2DA(sName);
    if (pTable->AddTables(pFiles, false) < 0)
    {
        EC_LOG(EC::LogType_Error, L"Can't load '%s' which was listed in the 2DA list.", sName.c_str());
        delete pTable;
    }
    else
    {
        unsigned int nHash = sName.Trim(L" \t").LowerCase().GetHash();
        m_ppTables[nIndex] = pTable;
        m_M2DAs[nHash] = pTable;
    }
}

// PC 0x004E0A90
CTwoDimArrays::CTwoDimArrays()
{
    m_nTableCount = 0;
    m_ppTables = NULL;
}

// PC 0x004E0B30
CTwoDimArrays::~CTwoDimArrays()
{
    UnloadG2DAs();
    UnloadM2DAs();
}

// PC 0x004E0BF0
void CTwoDimArrays::LoadM2DAs()
{
    TWODA_CHECK_THREAD();
    Sleep(100);
    UnloadM2DAs();
    ECLinkedList<ECString> lFiles((ECString()));
    ResourceManager::GetInstance()->EnumerateResources(&lFiles, L"", L"GDA");
    if (!lFiles.m_List.empty())
    {
        m_pTableList = new M2DA(L"M2DA_");
        if (m_pTableList != NULL)
        {
            m_pTableList->AddTables(&lFiles, false);
            m_nTableCount = m_pTableList->GetRowCount();
            m_ppTables = new C2DASource*[m_nTableCount];
            ECString sName;
            ECLinkedList<ECString> lFile((ECString()));
            for (int i = 0; i < m_nTableCount; ++i)
            {
                m_ppTables[i] = NULL;
                int nId;
                if (GetTableName(i, sName) == true && sName.length() > 0 && GetTableId(i, nId) == true)
                {
                    if (nId >= TWODA_SINGLE_FILE_ID_FIRST && nId <= TWODA_SINGLE_FILE_ID_LAST)
                    {
                        lFile.RemoveAll();
                        lFile.AddHead(sName + L".gda");
                        AddM2DA(i, sName, &lFile);
                    }
                    else
                    {
                        AddM2DA(i, sName, &lFiles);
                    }
                }
            }
        }
    }
}

// PC 0x004E0EA0
int CTwoDimArrays::LoadG2DAs()
{
    TWODA_CHECK_THREAD();
    Sleep(100);
    ECLinkedList<ECString> lFiles((ECString()));
    ResourceManager::GetInstance()->EnumerateResources(&lFiles, L"", L"GDA", 0, L"ENV:");
    lFiles.Sort();
    ECLinkedList<ECString>::Position position;
    lFiles.First(position);
    while (position.m_bValid)
    {
        ECString& sFile = *position.m_It;
        if (sFile.length() != 0)
        {
            ECString sName = sFile.SubString(0, sFile.length() - 4);
            unsigned int nHash = sName.Trim(L" \t").LowerCase().GetHash();
            G2DA* pTable = new G2DA(sFile);
            if (pTable->Load())
            {
                m_G2DAs[nHash] = pTable;
            }
            else
            {
                delete pTable;
            }
        }
        lFiles.Next(position);
    }
    return 1;
}
