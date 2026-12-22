#define EXORESFILE_KEYTABLE
#include "exoresman.h"
#include "exobase.h"
#include <ctype.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>

static inline int GetListCount(const CExoArrayList<CExoString>* pList);

#define EXORESFILE_DEBUG 0

unsigned long CExoKeyTable::m_nCRC32[256];
// PC 0x0040E420 GOG 0x0040DEE0 Xbox 0x0015DFB0
int CExoResFile::CloseAsyncFile()
{
    if (m_bAsyncFileOpened)
    {
        if (m_pAsyncFile)
        {
            delete m_pAsyncFile;
            m_pAsyncFile = NULL;
        }

        m_bAsyncFileOpened = FALSE;
    }

    return 1;
}
// PC 0x0040F5F0 GOG 0x0040F5A0 Xbox 0x0015F4D0
CExoStringList* CExoKeyTable::GetKeysOfType(unsigned short nType)
{
    if (nType == RESTYPE_INVALID)
    {
        return NULL;
    }

    if (m_nTableSize == 0)
    {
        return NULL;
    }

    unsigned long i = 0;
    CExoStringList* pList = new CExoStringList(0, 1, 5);
    EXOXBOXASSERT(pList);

    for (; i < m_nTableSize; i++)
    {
        if (m_pKeyTable[i].m_nType == nType)
        {
            char szResRef[17];

            m_pKeyTable[i].m_resRef.CopyToString(szResRef);
            pList->Add(new CExoString(szResRef));
        }
    }

    if (pList->GetCount() <= 0)
    {
        delete pList;
        pList = NULL;
    }

    return pList;
}

// Dead code: not in the PC executable
CRes* CExoKeyTable::GetRes(const CResRef& resRef, unsigned short nType)
{
    CKeyTableEntry* pEntry = FindKey(resRef, nType);

    if (pEntry != NULL)
    {
        return pEntry->m_pRes;
    }

    return NULL;
}

// Dead code: not in the PC executable
unsigned long CExoKeyTable::GetResID(const CResRef& resRef,
                                     unsigned short nType)
{
    CKeyTableEntry* pEntry = FindKey(resRef, nType);

    if (pEntry != NULL)
    {
        return pEntry->m_nResId;
    }

    return 0xFFFFFFFF;
}

// Dead code: not in the PC executable
BOOL CExoKeyTable::GetTableEntry(unsigned long nIndex, CResRef& resRef,
                                 unsigned short& nType)
{
    if (m_pKeyTable != NULL && nIndex < m_nTableSize)
    {
        CKeyTableEntry* pEntry = &m_pKeyTable[nIndex];
        if (pEntry != NULL)
        {
            resRef = pEntry->m_resRef;
            nType = pEntry->m_nType;
            return TRUE;
        }
    }

    return FALSE;
}
// PC 0x0040D8F0 GOG 0x0040D8B0 Xbox 0x0015DB60
CExoKeyTable::CExoKeyTable()
{
    m_nUnknown00 = 0;
    m_nPriority = 0;
    m_bDestroying = FALSE;
    m_nTableSize = 0;
    m_pKeyTable = NULL;
    m_nCollisions = 0;
    m_nUnknown18 = 0xFFFFFFFF;
    m_nTableType = 0;
    m_sResourceName = "";
    m_nPackedFileCount = 0;
    m_pPackedFiles = NULL;

    for (unsigned long i = 0; i <= 0xFF; i++)
    {
        unsigned long nValue = i;
        for (int j = 8; j != 0; j--)
        {
            if (nValue & 1)
            {
                nValue = (nValue >> 1) ^ 0xEDB88320;
            }
            else
            {
                nValue >>= 1;
            }
        }
        m_nCRC32[i] = nValue;
    }
}

static inline void DeleteKeyTable(CKeyTableEntry* pKeyTable)
{
    delete[] pKeyTable;
}

inline CKeyTableEntry::CKeyTableEntry()
{
    m_pRes = NULL;
    m_nResId = 0;
    m_sDirectory = "";
}
// PC 0x0040DA00 GOG 0x0040D9B0 Xbox 0x0015F330
CKeyTableEntry* CExoKeyTable::AllocateTable(unsigned long nSize)
{
    CKeyTableEntry* pTable = new CKeyTableEntry[nSize];
    for (unsigned long i = 0; i < nSize; i++)
    {
        CKeyTableEntry* pEntry = &pTable[i];
        if (pEntry != NULL)
        {
            pEntry->m_resRef = "";
            pEntry->m_pRes = NULL;
            pEntry->m_nResId = 0xFFFFFFFF;
            pEntry->m_nReserved = 0;
            pEntry->m_nType = 0xFFFF;
            pEntry->m_sDirectory = "";
        }
    }

    return pTable;
}
// PC 0x0040DAD0 GOG 0x0040DA80 Xbox 0x0015DBD0
int CExoKeyTable::GetEntryCount(BOOL bCountAll)
{
    int nCount = 0;

    for (unsigned long i = 0; i < m_nTableSize; i++)
    {
        CKeyTableEntry* pEntry = &m_pKeyTable[i];

        if (pEntry != NULL)
        {
            if (pEntry->m_nType != RESTYPE_INVALID &&
                (bCountAll || !g_pExoResMan->GetIsStaticType(pEntry->m_nType)))
            {
                nCount++;
            }
        }
    }

    return nCount;
}
// PC 0x0040DB30 GOG 0x0040DAE0 Xbox 0x0015DC30
BOOL CExoKeyTable::LocateBifFile(const CExoString& sFileName)
{
    CExoFile* pFile = new CExoFile(sFileName, RESTYPE_BIF, "rb");

    if (pFile == NULL)
    {
        return FALSE;
    }

    if (!pFile->FileOpened())
    {
        delete pFile;
        return FALSE;
    }

    delete pFile;
    return TRUE;
}
// PC 0x0040DC10 GOG 0x0040DBC0 Xbox 0x0015DCD0
void CExoKeyTable::DestroyTable()
{
    CExoKeyTable* pKeyTable = NULL;
    CKeyTableEntry* pKeyEntry = NULL;

    m_bDestroying = TRUE;

    for (unsigned long i = 0; i < m_nTableSize; i++)
    {
        if (m_pKeyTable[i].m_pRes != NULL)
        {
            if ((m_pKeyTable[i].m_nResId & 0xC0000000) != 0x40000000)
            {
                g_pExoResMan->GetKeyEntry(m_pKeyTable[i].m_resRef,
                                          m_pKeyTable[i].m_nType, &pKeyTable,
                                          &pKeyEntry);
            }
            else
            {
                pKeyEntry = NULL;
                pKeyTable = NULL;
            }

            if (pKeyEntry == NULL)
            {
                if (m_pKeyTable[i].m_pRes->m_nDemandCount > 0)
                {
                    CExoString sResRef;
                    char sMessage[256];

                    m_pKeyTable[i].m_resRef.CopyToString(sResRef);
                    sprintf(sMessage,
                            "CExoKeyTable::DestroyTable: Resource %s still in "
                            "demand during table deletion",
                            sResRef.CStr());
                    m_pKeyTable[i].m_pRes->m_nFlags |= 0x200;
                }
                else
                {
                    m_pKeyTable[i].m_pRes->Dump(0);
                    m_pKeyTable[i].m_pRes->m_pKeyEntry = NULL;
                    m_pKeyTable[i].m_pRes->m_nResId = 0xFFFFFFFF;
                }
            }
            else
            {
                pKeyEntry->m_pRes = m_pKeyTable[i].m_pRes;
                pKeyEntry->m_pRes->m_nResId = pKeyEntry->m_nResId;
                m_pKeyTable[i].m_pRes->m_pKeyEntry = pKeyEntry;
                m_pKeyTable[i].m_pRes = NULL;

                if (pKeyEntry->m_pRes->m_nDemandCount > 0)
                {
                    pKeyEntry->m_pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
                }
                else
                {
                    pKeyEntry->m_pRes->Dump(0);
                }
            }
        }
    }
}
// PC 0x0040DDC0 GOG 0x0040DD70 Xbox 0x0015DE40
unsigned long CExoKeyTable::GetTableIndex(unsigned long& nIndex,
                                          const CResRef& resRef,
                                          unsigned short nType)
{
    if (m_pKeyTable == 0)
    {
        return 0;
    }

    for (unsigned long i = 0; i < m_nTableSize; i++)
    {
        if (m_pKeyTable[i].m_nType == nType &&
            m_pKeyTable[i].m_resRef == resRef)
        {
            nIndex = i;
            return 1;
        }
    }

    return 0;
}
// PC 0x0040DE30 GOG 0x0040DDE0 Xbox 0x0015DEB0
unsigned long CExoKeyTable::Hash(const CResRef& resRef, unsigned short nType)
{
    unsigned long nHash = 0;
    unsigned long i = 0;
    while (i < RESREF_LENGTH && resRef.m_resRef[i] != 0)
    {
        unsigned long nIndex = (nHash ^ (tolower(resRef.m_resRef[i++]) + nType)) & 0xFF;
        unsigned long nCRC = m_nCRC32[nIndex];
        nHash = (nHash >> 8) ^ nCRC;
    }

    return nHash % m_nTableSize;
}
// PC 0x00410D70 GOG 0x00410D20 Xbox 0x00160880
BOOL CExoKeyTable::AddDirectoryContents(BOOL bFlag)
{
    CExoString sFile;
    CExoArrayList<CExoString> lstFiles;
    CExoArrayList<CExoString> lstSubDirectories;
    CExoArrayList<CExoArrayList<CExoString> > lstSubDirectoryFiles;
    int nSubDirectories = 0;
    int nSubDirectoryFiles = 0;
    int i;
    int j;
    CResRef resRef;

    CExoString sOverride("OVERRIDE");
    if (m_sResourceName.ComparePrefixNoCase(sOverride, sOverride.GetLength()))
    {
        g_pExoBase->GetDirectoryList(&lstSubDirectories, m_sResourceName,
                                     RESTYPE_INVALID, 1, 0);
        nSubDirectories = GetListCount(&lstSubDirectories);
    }

    CExoString sDirectory;
    int n;
    for (n = 0; n < nSubDirectories; n++)
    {
        sDirectory = CExoString("OVERRIDE:") + lstSubDirectories[n];

        CExoArrayList<CExoString> lstSubFiles;
        g_pExoBase->GetDirectoryList(&lstSubFiles, sDirectory, RESTYPE_INVALID,
                                     0, 0);
        lstSubDirectoryFiles.Add(lstSubFiles);
        nSubDirectoryFiles += GetListCount(&lstSubDirectoryFiles[n]);
    }

    g_pExoBase->GetDirectoryList(&lstFiles, m_sResourceName, RESTYPE_INVALID, 0, 0);

    int nFiles = lstFiles.num;

    EXOXBOXASSERT(m_pKeyTable == NULL);
    m_nTableSize = 2 * (nFiles + nSubDirectoryFiles) + 1;
    m_pKeyTable = AllocateTable(m_nTableSize);

    if (m_pKeyTable == NULL)
    {
        return FALSE;
    }

    for (i = 0; i < nFiles; i++)
    {
        sFile = lstFiles[i];

        unsigned short nType = g_pExoResMan->GetResTypeFromFile(sFile);

        if (nType != RESTYPE_INVALID)
        {
            g_pExoResMan->GetResRefFromFile(resRef, sFile);

            if (resRef != "")
            {
                unsigned long nResId = (m_nId | 0xFFFFFC00) << 20;

                AddKey(resRef, nType, nResId, bFlag, CExoString(""));
            }
        }
    }

    for (n = 0; n < nSubDirectories; n++)
    {
        sDirectory = lstSubDirectories[n];

        for (j = 0; j < GetListCount(&lstSubDirectoryFiles[n]); j++)
        {
            sFile = lstSubDirectoryFiles[n][j];

            unsigned short nType = g_pExoResMan->GetResTypeFromFile(sFile);

            if (nType != 0xFFFF)
            {
                g_pExoResMan->GetResRefFromFile(resRef, sFile);

                if (resRef != "")
                {
                    unsigned long nResId = (m_nId | 0xFFFFFC00) << 20;

                    AddKey(resRef, nType, nResId, bFlag, sDirectory);
                }
            }
        }
    }

    return TRUE;
}
// PC 0x0040DE90 GOG 0x0040DE40
CExoPackedFile::~CExoPackedFile()
{
}
// PC 0x0040DEA0 GOG 0x0040DE50 Xbox 0x0015DF10
CExoFile* CExoPackedFile::GetFile()
{
    return m_pFile;
}
// PC 0x00406600 GOG 0x004065D0 Xbox 0x0015DF20
CExoFile* CExoPackedFile::GetAsyncFile()
{
    return m_pAsyncFile;
}
// PC 0x0040F030 GOG 0x0040DE60 Xbox 0x0015DF30
void CExoResFile::AddRefCount()
{
    if (m_nRefCount <= 0)
    {
        m_nRefCount = 0;
        OpenFile();
    }

    m_nRefCount++;
}
// PC 0x0040F030 GOG 0x0040DE60 Xbox 0x0015DF30
void CExoResourceImageFile::AddRefCount()
{
    if (m_nRefCount <= 0)
    {
        m_nRefCount = 0;
        OpenFile();
    }

    m_nRefCount++;
}
// PC 0x0040E3C0 GOG 0x0040DE80 Xbox 0x0015DF50
void CExoResFile::AddAsyncRefCount()
{
    if (m_nAsyncRefCount <= 0)
    {
        m_nAsyncRefCount = 0;
        OpenAsyncFile();
    }

    m_nAsyncRefCount++;
}
// PC 0x0040DEB0 GOG 0x0040DEA0 Xbox 0x0015DF70
BOOL CExoResFile::CloseFile()
{
    if (m_bFileOpened)
    {
        m_sFileName.CStr();
        if (m_pFile)
        {
            delete m_pFile;
            m_pFile = NULL;
        }
        m_bFileOpened = FALSE;
    }

    return TRUE;
}
// PC 0x0040DEF0 GOG 0x0040DF20 Xbox 0x0015DFF0
BOOL CExoResFile::UnloadHeader()
{
    if (m_bHeaderLoaded)
    {
        if (m_pResourceTable)
        {
            delete m_pResourceTable;
            m_pResourceTable = NULL;
        }

        if (m_pHeader)
        {
            delete m_pHeader;
            m_pHeader = NULL;
        }

        m_bHeaderLoaded = FALSE;
        DeleteRefCount();
    }

    return TRUE;
}
// PC 0x0040E4B0 GOG 0x0040DF70 Xbox 0x0015E040
void CExoResFile::DeleteRefCount()
{
    int nRefCount = m_nRefCount;

    if (nRefCount <= 1)
    {
        m_nRefCount = 0;
        CloseFile();
    }
    else
    {
        nRefCount--;
        m_nRefCount = nRefCount;
    }
}
// PC 0x0040E4D0 GOG 0x0040DF90 Xbox 0x0015E060
void CExoResFile::DeleteAsyncRefCount()
{
    int nRefCount = m_nAsyncRefCount;

    if (nRefCount <= 1)
    {
        m_nAsyncRefCount = 0;
        CloseAsyncFile();
    }
    else
    {
        nRefCount--;
        m_nAsyncRefCount = nRefCount;
    }
}
// PC 0x0040DF40 GOG 0x0040DFB0 Xbox 0x0015E080
unsigned long CExoResFile::GetResourceSize(unsigned long nId)
{
    return m_pResourceTable[nId & 0x3FFF].nSize;
}
// PC 0x0040DF60 GOG 0x0040DFD0 Xbox 0x0015E0A0
BOOL CExoResFile::Initialize()
{
    m_sFileName.CStr();
    m_pFile = NULL;
    m_pAsyncFile = NULL;
    m_nResourceType = 0;
    m_nFileSize = 0;
    m_nRefCount = 0;
    m_nAsyncRefCount = 0;
    m_bFileOpened = FALSE;
    m_bAsyncFileOpened = FALSE;
    m_pHeader = NULL;
    m_pResourceTable = NULL;
    return TRUE;
}
// PC 0x0040DFA0 GOG 0x0040E010 Xbox 0x0015E0E0
BOOL CExoResFile::OpenFile()
{
    if (m_bFileOpened)
    {
        return TRUE;
    }

    m_pFile = new CExoFile(m_sFileName, RESTYPE_BIF, "rb");

    if (m_pFile == NULL)
    {
        return FALSE;
    }

    if (!m_pFile->FileOpened())
    {
        delete m_pFile;
        m_pFile = NULL;
        return FALSE;
    }
    m_sFileName.CStr();
    m_bFileOpened = TRUE;
    return TRUE;
}
// PC 0x0040E0B0 GOG 0x0040E120 Xbox 0x0015E1A0
BOOL CExoResFile::OpenAsyncFile()
{
    if (m_bAsyncFileOpened)
    {
        return TRUE;
    }

    m_pAsyncFile = new CExoFile(m_sFileName, RESTYPE_BIF, "rb");

    if (m_pAsyncFile == NULL)
    {
        return FALSE;
    }

    if (!m_pAsyncFile->FileOpened())
    {
        delete m_pAsyncFile;
        m_pAsyncFile = NULL;
        return FALSE;
    }

    m_bAsyncFileOpened = TRUE;

    return TRUE;
}
// PC 0x0040E1C0 GOG 0x0040E230 Xbox 0x0015E260
BOOL CExoResFile::LoadHeader(unsigned char nType)
{
    if (m_bHeaderLoaded == FALSE)
    {
        AddRefCount();

        if (m_pFile == NULL)
        {
            m_nRefCount--;
            return FALSE;
        }
        m_sFileName.CStr();
        m_nFileSize = m_pFile->GetSize();
        m_pHeader = new CExoResFileHeader;

        if (m_pFile->Read(m_pHeader, sizeof(CExoResFileHeader), 1) !=
            sizeof(CExoResFileHeader))
        {
            delete m_pHeader;
            m_pHeader = NULL;
            DeleteRefCount();
            return FALSE;
        }

        if (*(unsigned long*)m_pHeader->szFileType != 0x46464942)
        {
            delete m_pHeader;
            m_pHeader = NULL;
            DeleteRefCount();
            return FALSE;
        }

        if (*(unsigned long*)m_pHeader->szVersion != 0x20203156)
        {
            delete m_pHeader;
            m_pHeader = NULL;
            DeleteRefCount();
            return FALSE;
        }

        m_pResourceTable = NULL;

        if (m_pHeader->nVariableResourceCount != 0)
        {
            m_pResourceTable =
                new CExoResFileEntry[m_pHeader->nVariableResourceCount];
        }

        if (m_pResourceTable == NULL)
        {
            delete m_pHeader;
            m_pHeader = NULL;
            DeleteRefCount();
            return FALSE;
        }

        m_pFile->Seek(m_pHeader->nVariableTableOffset, 0);
        m_pFile->Read(m_pResourceTable, sizeof(CExoResFileEntry),
                      m_pHeader->nVariableResourceCount);

        m_bHeaderLoaded = TRUE;
    }

    return TRUE;
}
// PC 0x0040E2D0 GOG 0x0040E340 Xbox 0x0015E370
unsigned long CExoResFile::ReadResource(unsigned long nId, void* pBuffer,
                                        unsigned long nSize,
                                        unsigned long nOffset)
{
    if (m_bFileOpened && pBuffer != NULL)
    {
        unsigned long nEntry = nId & 0x3FFF;

        if (nEntry < m_pHeader->nVariableResourceCount)
        {
            m_pFile->Seek(m_pResourceTable[nEntry].nOffset, 0);

            unsigned long nRead = m_pResourceTable[nEntry].nSize;

            if (nRead > nSize)
            {
                nRead = m_pFile->Read(pBuffer, nSize, 1);
            }
            else
            {
                nRead = m_pFile->Read(pBuffer, nRead, 1);
            }

            return nRead;
        }
    }

    return 0;
}
// PC 0x0040E350 GOG 0x0040E3C0 Xbox 0x0015E3F0
void CExoResFile::ReadResourceAsync(unsigned long nId, void* pBuffer,
                                    unsigned long nSize, unsigned long nOffset)
{
    if (m_bAsyncFileOpened && pBuffer != NULL)
    {
        unsigned long nEntry = nId & 0x3FFF;

        if (nEntry < m_pHeader->nVariableResourceCount)
        {
            m_pAsyncFile->Seek(m_pResourceTable[nEntry].nOffset, 0);

            unsigned long nRead = m_pResourceTable[nEntry].nSize;

            if (nRead > nSize)
            {
                m_pAsyncFile->ReadAsync(pBuffer, nSize, 1);
            }
            else
            {
                m_pAsyncFile->ReadAsync(pBuffer, nRead, 1);
            }
        }
    }
}

// PC 0x0040E3C0 GOG 0x0040DE80 Xbox 0x0015DF50
void CExoEncapsulatedFile::AddAsyncRefCount()
{
    if (m_nAsyncRefCount <= 0)
    {
        m_nAsyncRefCount = 0;
        OpenAsyncFile();
    }

    m_nAsyncRefCount++;
}
// PC 0x0040E3E0 GOG 0x0040E430 Xbox 0x0015E460
BOOL CExoEncapsulatedFile::CloseFile()
{
    if (m_bFileOpened)
    {
        if (m_pFile)
        {
            delete m_pFile;
            m_pFile = 0;
        }

        m_bFileOpened = FALSE;
    }

    return TRUE;
}
// PC 0x0040E420 GOG 0x0040DEE0 Xbox 0x0015DFB0
int CExoEncapsulatedFile::CloseAsyncFile()
{
    if (m_bAsyncFileOpened)
    {
        if (m_pAsyncFile)
        {
            delete m_pAsyncFile;
            m_pAsyncFile = NULL;
        }

        m_bAsyncFileOpened = FALSE;
    }

    return 1;
}
// PC 0x0040E460 GOG 0x0040E470 Xbox 0x0015E4A0
BOOL CExoEncapsulatedFile::UnloadHeader()
{
    if (m_bHeaderLoaded)
    {
        if (m_pResourceList)
        {
            delete[] m_pResourceList;
            m_pResourceList = 0;
        }

        m_lsDescription.ClearLocString();

        if (m_pHeader)
        {
            delete m_pHeader;
            m_pHeader = 0;
        }

        m_bHeaderLoaded = FALSE;
    }

    return TRUE;
}

// PC 0x0040E4B0 GOG 0x0040DF70 Xbox 0x0015E040
void CExoEncapsulatedFile::DeleteRefCount()
{
    int nRefCount = m_nRefCount;

    if (nRefCount <= 1)
    {
        m_nRefCount = 0;
        CloseFile();
    }
    else
    {
        nRefCount--;
        m_nRefCount = nRefCount;
    }
}

// PC 0x0040E4D0 GOG 0x0040DF90 Xbox 0x0015E060
void CExoEncapsulatedFile::DeleteAsyncRefCount()
{
    int nRefCount = m_nAsyncRefCount;

    if (nRefCount <= 1)
    {
        m_nAsyncRefCount = 0;
        CloseAsyncFile();
    }
    else
    {
        nRefCount--;
        m_nAsyncRefCount = nRefCount;
    }
}
// PC 0x0040E4F0 GOG 0x0040E4C0 Xbox 0x0015E4F0
unsigned long CExoEncapsulatedFile::GetResourceSize(unsigned long nId)
{
    return m_pResourceList[nId & 0x3FFF].nSize;
}
// PC 0x0040E510 GOG 0x0040E4E0 Xbox 0x0015E510
BOOL CExoEncapsulatedFile::Initialize()
{

    m_pFile = 0;
    m_pAsyncFile = 0;
    m_nResourceType = 0;
    m_nFileSize = 0;
    m_nRefCount = 0;
    m_nAsyncRefCount = 0;
    m_bFileOpened = FALSE;
    m_bAsyncFileOpened = FALSE;
    m_pHeader = 0;
    m_pResourceList = 0;
    m_bFlag = 0;

    return TRUE;
}
// PC 0x0040E540 GOG 0x0040E510 Xbox 0x0015E540
BOOL CExoEncapsulatedFile::OpenFile()
{
    if (m_bFileOpened)
    {
        return TRUE;
    }

    m_pFile = 0;

    if (m_bFlag == ENCAPSULATED_FILETYPE_MOD)
    {
        m_pFile = new CExoFile(m_sFileName, RESTYPE_MOD, "rb");
    }
    else if (m_bFlag == ENCAPSULATED_FILETYPE_SAV)
    {
        m_pFile = new CExoFile(m_sFileName, RESTYPE_SAV, "rb");
    }
    else if (m_bFlag == ENCAPSULATED_FILETYPE_ERF)
    {
        m_pFile = new CExoFile(m_sFileName, RESTYPE_ERF, "rb");
    }
    else if (m_bFlag == ENCAPSULATED_FILETYPE_HAK)
    {
        m_pFile = new CExoFile(m_sFileName, RESTYPE_HAK, "rb");
    }
    else if (m_bFlag == ENCAPSULATED_FILETYPE_NWM)
    {
        m_pFile = new CExoFile(m_sFileName, RESTYPE_NWM, "rb");
    }

    if (m_pFile)
    {
        if (m_pFile->FileOpened() == 0)
        {
            delete m_pFile;
            m_pFile = 0;
        }
        else
        {
            m_bFileOpened = TRUE;
            return TRUE;
        }
    }

    m_bFileOpened = FALSE;
    return FALSE;
}
// PC 0x0040E820 GOG 0x0040E7F0 Xbox 0x0015E740
BOOL CExoEncapsulatedFile::OpenAsyncFile()
{
    if (m_bAsyncFileOpened)
    {
        return TRUE;
    }

    m_pAsyncFile = 0;

    if (m_bFlag == 0)
    {
        m_pAsyncFile = new CExoFile(m_sFileName, RESTYPE_MOD, "rb");
    }
    else if (m_bFlag == 1)
    {
        m_pAsyncFile = new CExoFile(m_sFileName, RESTYPE_SAV, "rb");
    }
    else if (m_bFlag == 2)
    {
        m_pAsyncFile = new CExoFile(m_sFileName, 9997, "rb");
    }
    else if (m_bFlag == 3)
    {
        m_pAsyncFile = new CExoFile(m_sFileName, 2061, "rb");
    }
    else if (m_bFlag == 4)
    {
        m_pAsyncFile = new CExoFile(m_sFileName, RESTYPE_NWM, "rb");
    }

    if (m_pAsyncFile)
    {
        if (m_pAsyncFile->FileOpened() == 0)
        {
            delete m_pAsyncFile;
            m_pAsyncFile = 0;
        }
        else
        {
            m_bAsyncFileOpened = TRUE;
            return TRUE;
        }
    }

    m_bAsyncFileOpened = FALSE;
    return FALSE;
}
// PC 0x0040EB00 GOG 0x0040EAD0 Xbox 0x0015E940
BOOL CExoEncapsulatedFile::LoadHeader(unsigned char nType)
{
    CExoString sString;

    if (m_bHeaderLoaded == FALSE)
    {
        m_pFile = 0;

        if (nType == ENCAPSULATED_FILETYPE_MOD)
        {
            m_pFile = new CExoFile(m_sFileName, RESTYPE_MOD, "rb");
        }
        else if (nType == ENCAPSULATED_FILETYPE_SAV)
        {
            m_pFile = new CExoFile(m_sFileName, RESTYPE_SAV, "rb");
        }
        else if (nType == ENCAPSULATED_FILETYPE_ERF)
        {
            m_pFile = new CExoFile(m_sFileName, RESTYPE_ERF, "rb");
        }
        else if (nType == ENCAPSULATED_FILETYPE_HAK)
        {
            m_pFile = new CExoFile(m_sFileName, RESTYPE_HAK, "rb");
        }
        else if (nType == ENCAPSULATED_FILETYPE_NWM)
        {
            m_pFile = new CExoFile(m_sFileName, RESTYPE_NWM, "rb");
        }

        if (m_pFile == 0)
        {
            return FALSE;
        }

        if (m_pFile->FileOpened() == 0)
        {
            delete m_pFile;
            m_pFile = 0;
            return FALSE;
        }

        m_bFlag = nType;
        m_nFileSize = m_pFile->GetSize();

        m_pHeader = new CExoEncapsulatedFileHeader;

        if (m_pHeader == 0)
        {
            delete m_pFile;
            m_pFile = 0;
            return FALSE;
        }

        m_pFile->Read(m_pHeader, sizeof(CExoEncapsulatedFileHeader), 1);

        unsigned long nSignature = m_pHeader->nFileType;

        if (nType == ENCAPSULATED_FILETYPE_ERF)
        {
            if (nSignature != ENCAPSULATED_TYPE_ERF)
            {
                delete m_pHeader;
                m_pHeader = 0;
                delete m_pFile;
                m_pFile = 0;
                return FALSE;
            }
        }
        else if (nType == ENCAPSULATED_FILETYPE_HAK)
        {
            if (nSignature != ENCAPSULATED_TYPE_HAK)
            {
                delete m_pHeader;
                m_pHeader = 0;
                delete m_pFile;
                m_pFile = 0;
                return FALSE;
            }
        }
        else if (nSignature != ENCAPSULATED_TYPE_MOD)
        {
            delete m_pHeader;
            m_pHeader = 0;
            delete m_pFile;
            m_pFile = 0;
            return FALSE;
        }

        if (m_pHeader->nVersion != 0x302E3156)
        {
            delete m_pHeader;
            m_pHeader = 0;
            delete m_pFile;
            m_pFile = 0;
            return FALSE;
        }

        m_pFile->Seek(m_pHeader->nLocalizedStringOffset, 0);

        if (m_pHeader->nLocalizedStringSize)
        {
            unsigned char* pDescription =
                new unsigned char[m_pHeader->nLocalizedStringSize];

            if (pDescription == 0)
            {
                delete m_pHeader;
                m_pHeader = 0;
                delete m_pFile;
                m_pFile = 0;
                return FALSE;
            }

            m_pFile->Read(pDescription, 1, m_pHeader->nLocalizedStringSize);

            unsigned char* pString = pDescription;
            unsigned long nString;

            for (nString = 0; nString < m_pHeader->nLanguageCount; nString++)
            {
                int nLanguageId = *(int*)pString;
                pString += 4;

                int nLength = *(int*)pString;
                pString += 4;

                sString = CExoString((char*)pString, nLength);

                pString += nLength;

                m_lsDescription.AddString(nLanguageId, sString, 0);
            }

            delete[] pDescription;
        }

        m_pResourceList =
            new CExoEncapsulatedFileResource[m_pHeader->nEntryCount];

        if (m_pResourceList == 0)
        {
            delete m_pHeader;
            m_pHeader = 0;
            delete m_pFile;
            m_pFile = 0;
            return FALSE;
        }

        m_pFile->Seek(m_pHeader->nResourceListOffset, 0);
        m_pFile->Read(m_pResourceList, sizeof(CExoEncapsulatedFileResource),
                      m_pHeader->nEntryCount);

        m_bHeaderLoaded = TRUE;

        delete m_pFile;
    }

    return TRUE;
}
// PC 0x0040EF50 GOG 0x0040EF20 Xbox 0x0015ED00
unsigned long CExoEncapsulatedFile::ReadResource(unsigned long nId,
                                                 void* pBuffer,
                                                 unsigned long nSize,
                                                 unsigned long nOffset)
{
#ifdef _XBOX
    if (m_bFileOpened && pBuffer != NULL)
    {
        unsigned long nEntry = nId & 0x3FFF;

        if (nEntry >= m_pHeader->nEntryCount)
        {
            return 0;
        }
        m_pFile->Seek(m_pResourceList[nEntry].nOffset, 0);

        unsigned long nRead = m_pResourceList[nEntry].nSize;

        if (nRead > nSize)
        {
            return m_pFile->Read(pBuffer, nSize, 1);
        }

        return m_pFile->Read(pBuffer, nRead, 1);
    }
#else
    if (m_bFileOpened && pBuffer != NULL)
    {
        unsigned long nEntry = nId & 0x3FFF;

        if (nEntry < m_pHeader->nEntryCount)
        {
            m_pFile->Seek(m_pResourceList[nEntry].nOffset, 0);

            unsigned long nRead = m_pResourceList[nEntry].nSize;

            if (nRead > nSize)
            {
                return m_pFile->Read(pBuffer, nSize, 1);
            }

            return m_pFile->Read(pBuffer, nRead, 1);
        }
    }
#endif

    return 0;
}
// PC 0x0040EFC0 GOG 0x0040EF90 Xbox 0x0015ED80
void CExoEncapsulatedFile::ReadResourceAsync(unsigned long nId, void* pBuffer,
                                             unsigned long nSize,
                                             unsigned long nOffset)
{
    if (m_bAsyncFileOpened && pBuffer != 0)
    {
        unsigned long nEntry = nId & 0x3FFF;

        if (nEntry < m_pHeader->nEntryCount)
        {
            m_pAsyncFile->Seek(m_pResourceList[nEntry].nOffset, 0);

            unsigned long nRead = m_pResourceList[nEntry].nSize;

            if (nRead > nSize)
            {
                m_pAsyncFile->ReadAsync(pBuffer, nSize, 1);
            }
            else
            {
                m_pAsyncFile->ReadAsync(pBuffer, nRead, 1);
            }
        }
    }
}

// PC 0x0040F030 GOG 0x0040DE60 Xbox 0x0015DF30
void CExoEncapsulatedFile::AddRefCount()
{
    if (m_nRefCount <= 0)
    {
        m_nRefCount = 0;
        OpenFile();
    }

    m_nRefCount++;
}

#ifdef _XBOX
extern int g_nContiguousResourceMemory;
#endif
// PC 0x0040F050 GOG 0x0040F000 Xbox 0x0015EDF0
int CExoResourceImageFile::CloseFile()
{
    if (m_bFileOpened)
    {
        if (m_pImageFile)
        {
#ifdef _XBOX
            if (stricmp(m_sFileName.Right(2).CStr(), "dx") == 0)
            {
                g_nContiguousResourceMemory -= ROUND_TO_XBOX_PAGES(XPhysicalSize(m_pImageFile));
                D3D_FreeContiguousMemory(m_pImageFile);
            }
            else
            {
                delete[] m_pImageFile;
            }
#else
            delete[] m_pImageFile;
#endif
            m_pImageFile = NULL;
        }

        m_bFileOpened = FALSE;
    }

    return 1;
}
// PC 0x0040F080 GOG 0x0040F030 Xbox 0x0015EEA0
void CExoResourceImageFile::DeleteRefCount()
{
    int nRefCount = m_nRefCount;

    if (nRefCount <= 1)
    {
        m_nRefCount = 0;
    }
    else
    {
        nRefCount--;
        m_nRefCount = nRefCount;
    }
}

// Dead code: not in the PC executable
CExoResourceImageFileEntry* CExoResourceImageFile::GetKeyList()
{
    return (CExoResourceImageFileEntry*)(m_pImageFile +
                                         GetHeader()->m_nEntryOffset);
}

// Dead code: not in the PC executable
CExoResourceImageFileHeader* CExoResourceImageFile::GetHeader()
{
    return (CExoResourceImageFileHeader*)m_pImageFile;
}
// PC 0x0040F0A0 GOG 0x0040F050 Xbox 0x0015EEC0
int CExoResourceImageFile::Initialize()
{
    m_pFile = NULL;
    m_nResourceType = 0;
    m_nFileSize = 0;
    m_nRefCount = 0;
    m_bFileOpened = FALSE;
    m_pImageFile = NULL;

    return 1;
}
// PC 0x0040F0C0 GOG 0x0040F070 Xbox 0x0015EEE0
BOOL CExoResourceImageFile::OpenFile()
{
    if (m_bFileOpened)
    {
        return TRUE;
    }

    m_pFile = new CExoFile(m_sFileName, RESTYPE_RSV, "rb");

    if (m_pFile == NULL)
    {
        return FALSE;
    }

    if (!m_pFile->FileOpened())
    {
        delete m_pFile;
        m_pFile = NULL;

        m_pFile = new CExoFile(m_sFileName, RESTYPE_RIM, "rb");

        if (m_pFile == NULL)
        {
            return FALSE;
        }

        if (!m_pFile->FileOpened())
        {
            return FALSE;
        }
    }

    unsigned long nFileSize = m_pFile->GetSize();

    m_nFileSize = nFileSize;
#ifdef _XBOX
    if (stricmp(m_sFileName.Right(2).CStr(), "dx") == 0)
    {
        m_pImageFile = (unsigned char*)D3D_AllocContiguousMemory(nFileSize, 128);
        g_nContiguousResourceMemory += ROUND_TO_XBOX_PAGES(XPhysicalSize(m_pImageFile));
    }
    else
    {
        m_pImageFile = new unsigned char[nFileSize];
    }
#else
    m_pImageFile = new unsigned char[nFileSize];
#endif

    if (m_pImageFile == NULL)
    {
        delete m_pFile;
        m_pFile = NULL;

        return FALSE;
    }

    if (m_pFile->Read(m_pImageFile, nFileSize, 1) != nFileSize)
    {
        delete m_pFile;
        m_pFile = NULL;

        return FALSE;
    }

    m_bFileOpened = TRUE;

    delete m_pFile;
    m_pFile = NULL;

    return TRUE;
}
// PC 0x0040F2B0 GOG 0x0040F260 Xbox 0x0015F0D0
void CExoResourceImageFile::ReadResourceAsync(unsigned long nId, void* pBuffer,
                                              unsigned long nSize,
                                              unsigned long nOffset)
{
    ReadResource(nId, pBuffer, nSize, nOffset);
}
// PC 0x0040F2C0 GOG 0x0040F270 Xbox 0x0015F0E0
CKeyTableEntry* CExoKeyTable::AddKey(const CResRef& resRef,
                                     unsigned short nType, unsigned long nResId,
                                     int, CExoString sDirectory)
{
    int nCollisions = 0;
    BOOL bFound = FALSE;
    BOOL bWrapped;
    unsigned long i;

    do
    {
        bWrapped = FALSE;

        unsigned long nHash = Hash(resRef, nType);
        i = nHash;

        if (resRef == "")
        {
            return NULL;
        }

        while (bFound == FALSE && bWrapped == FALSE)
        {
            if (m_pKeyTable[i].m_resRef == "" ||
                (m_pKeyTable[i].m_resRef == resRef &&
                 m_pKeyTable[i].m_nType == nType))
            {
                if (m_pKeyTable[i].m_nResId != 0xFFFFFFFF &&
                    m_pKeyTable[i].m_resRef != "")
                {
                    char sMessage[100] =
                        "CExoKeyTable::AddKey: Duplicate Resource ";
                    char szResRef[17];

                    m_pKeyTable[i].m_resRef.CopyToString(szResRef);
                    strcat(sMessage, szResRef);
                    strcat(sMessage, " - Ignoring Duplicate");
                    return NULL;
                }

                unsigned long nKeyTableId = m_nId & 0x0FFFFFFF;
                m_pKeyTable[i].m_nResId = nResId;
                m_pKeyTable[i].m_nResId =
                    (m_pKeyTable[i].m_nResId & 0xFFF03FFF) |
                    (nKeyTableId << 14);
                m_pKeyTable[i].m_resRef = resRef;
                m_pKeyTable[i].m_nType = nType;
                m_pKeyTable[i].m_sDirectory = sDirectory;
                m_nCollisions++;
                bFound = TRUE;
            }
            else
            {
                m_nCollisions++;
                nCollisions++;
                i++;
                if (i >= m_nTableSize)
                {
                    i = 0;
                }
                if (i == nHash)
                {
                    bWrapped = TRUE;
                }
            }
        }
    } while (bWrapped == TRUE);

    if (bFound)
    {
        return &m_pKeyTable[i];
    }

    return NULL;
}

static CKeyTableEntry* AllocateKeyTableEntries(unsigned long nCount)
{
    return new CKeyTableEntry[nCount];
}
// PC 0x0040F520 GOG 0x0040F4D0 Xbox 0x0015F400
CKeyTableEntry* CExoKeyTable::FindKey(const CResRef& resRef,
                                      unsigned short nType)
{
    CKeyTableEntry* pEntry = NULL;
    BOOL bWrapped = FALSE;

    if (resRef == "")
    {
        return NULL;
    }

    if (m_nTableSize == 0)
    {
        return NULL;
    }

    unsigned long nHash = Hash(resRef, nType);
    unsigned long i = nHash;

    while (pEntry == NULL && bWrapped == FALSE)
    {
        if (m_pKeyTable[i].m_resRef == resRef &&
            m_pKeyTable[i].m_nType == nType)
        {
            pEntry = &m_pKeyTable[i];
            break;
        }

        if (m_pKeyTable[i].m_resRef == "")
        {
            break;
        }

        i++;
        if (i >= m_nTableSize)
        {
            i = 0;
        }
        if (i == nHash)
        {
            bWrapped = TRUE;
        }
    }

    return pEntry;
}
// PC 0x0040F750 GOG 0x0040F700 Xbox 0x0015F5D0
CExoResFile::CExoResFile()
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoResFile::CExoResFile() files %d\n", CExoArrayList<CExoString>().num);
    }
    m_nRefCount = 0;
    Initialize();
}
// PC 0x0040F7D0 GOG 0x0040F780 Xbox 0x0015F630
CExoResFile::~CExoResFile()
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoResFile::~CExoResFile() files %d\n", CExoArrayList<CExoString>().num);
    }
    CloseFile();
}
// PC 0x0040F860 GOG 0x0040F810 Xbox 0x0015F680
CExoEncapsulatedFile::CExoEncapsulatedFile()
{
    if (EXORESFILE_DEBUG)
    {
        void (CExoArrayList<CExoString>::*pfnSetSize)(int) = &CExoArrayList<CExoString>::SetSize;
    }
    Initialize();
}
// PC 0x0040F8E0 GOG 0x0040F890 Xbox 0x0015F6D0
CExoEncapsulatedFile::~CExoEncapsulatedFile()
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoEncapsulatedFile::~CExoEncapsulatedFile() files %d\n", CExoArrayList<CExoString>().num);
    }
    CloseFile();
}

// Dead code: not in the PC executable
CExoResourceImageFile::CExoResourceImageFile()
{
    if (EXORESFILE_DEBUG)
    {
        void (CExoArrayList<CExoString>::*pfnSetSize)(int) = &CExoArrayList<CExoString>::SetSize;
    }
    m_pFile = NULL;
    m_nResourceType = 0;
    m_nFileSize = 0;
    m_nRefCount = 0;
    m_bFileOpened = FALSE;
    m_pImageFile = NULL;
}
// PC 0x0040F970 GOG 0x0040F920
CExoResourceImageFile::~CExoResourceImageFile()
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoResourceImageFile::~CExoResourceImageFile() files %d\n", CExoArrayList<CExoString>().num);
    }
    CExoResourceImageFile::CloseFile();
}
// PC 0x0040F9F0 GOG 0x0040F9A0 Xbox 0x0015F720
unsigned long CExoResourceImageFile::GetResourceSize(unsigned long nId)
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoResourceImageFile::GetResourceSize() files %d\n", CExoArrayList<CExoString>().num);
    }
    CExoResourceImageFileEntry sEntry = GetKeyListEntry(nId & 0x3FFF);

    return sEntry.m_nSize;
}
// PC 0x0040FA30 GOG 0x0040F9E0 Xbox 0x0015F760
void* CExoResourceImageFile::GetResource(unsigned long nId)
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoResourceImageFile::GetResource() files %d\n", CExoArrayList<CExoString>().num);
    }
    CExoResourceImageFileEntry sEntry = GetKeyListEntry(nId & 0x3FFF);

    return m_pImageFile + sEntry.m_nOffset;
}
// PC 0x0040FA70 GOG 0x0040FA20 Xbox 0x0015F7A0
unsigned long CExoResourceImageFile::ReadResource(unsigned long nId,
                                                  void* pBuffer,
                                                  unsigned long nSize,
                                                  unsigned long nOffset)
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoResourceImageFile::ReadResource() files %d\n", CExoArrayList<CExoString>().num);
    }
#ifdef _XBOX
    if (m_bFileOpened && pBuffer != NULL)
    {
        unsigned long nEntry = nId & 0x3FFF;
        unsigned char* pImageFile = m_pImageFile;

        if (nEntry >= ((CExoResourceImageFileHeader*)pImageFile)->m_nEntryCount)
        {
            return 0;
        }
        CExoResourceImageFileEntry* pEntry = ((
            CExoResourceImageFileEntry**)(m_pImageFile +
                                          ((CExoResourceImageFileHeader*)m_pImageFile)->m_nEntryOffset))[nEntry];
        unsigned long nRead = pEntry->m_nSize < nSize ? pEntry->m_nSize : nSize;
        memcpy(pBuffer, pImageFile + pEntry->m_nOffset, nRead);
        return nRead;
    }

    return 0;
#else
    if (m_bFileOpened && pBuffer != NULL)
    {
        unsigned long nEntry = nId & 0x3FFF;

        CExoResourceImageFileHeader* pHeader =
            (CExoResourceImageFileHeader*)m_pImageFile;

        if (nEntry < pHeader->m_nEntryCount)
        {
            CExoResourceImageFileEntry* pEntry = ((
                CExoResourceImageFileEntry**)(m_pImageFile +
                                              pHeader->m_nEntryOffset))[nEntry];

            unsigned long nRead = pEntry->m_nSize;

            if (nRead >= nSize)
            {
                nRead = nSize;
            }

            memcpy(pBuffer, m_pImageFile + pEntry->m_nOffset, nRead);

            return nRead;
        }
    }

    return 0;
#endif
}
// PC 0x0040FAD0 GOG 0x0040FA80 Xbox 0x00027E80
template <>
inline CExoArrayList<CExoString>::CExoArrayList(
    const CExoArrayList<CExoString>& list)
{
    num = 0;
    array_size = 0;
    element = NULL;
    for (int i = 0; i < list.num; i++)
    {
        Add(list[i]);
    }
}
// PC 0x0040FB20 GOG 0x0040FAD0 Xbox 0x0015F890
CExoKeyTable::~CExoKeyTable()
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("CExoKeyTable::~CExoKeyTable() files %d\n", CExoArrayList<CExoString>().num);
    }
    if (m_pPackedFiles != NULL)
    {
        for (unsigned long i = 0; i < m_nPackedFileCount; i++)
        {
            if (m_pPackedFiles[i] != NULL)
            {
                m_pPackedFiles[i]->UnloadHeader();
                delete m_pPackedFiles[i];
            }
        }
        delete[] m_pPackedFiles;
    }
    if (m_pKeyTable != NULL)
    {
        delete[] m_pKeyTable;
    }

    m_bDestroying = 1;
    m_nUnknown00 = 0;
    m_nTableSize = 0;
    m_pKeyTable = NULL;
    m_nCollisions = 0;
    m_nUnknown18 = 0xFFFFFFFF;
    m_nTableType = 0;
    m_sResourceName = "";
    m_nPackedFileCount = 0;
    m_pPackedFiles = NULL;
}
// PC 0x0040FC00 GOG 0x0040FBB0 Xbox 0x0015F960
BOOL CExoKeyTable::AddEncapsulatedContents(BOOL bFlag)
{
    CExoString sDrive;
    CExoString sFileName;
    CResRef resRef;
    unsigned char nType;
    unsigned long nCount;
    CExoEncapsulatedFileHeader sHeader;
    CExoEncapsulatedFileKey sKey;

    CExoFile* pFile = new CExoFile(m_sResourceName, RESTYPE_NWM, "rb");

    if (pFile == NULL)
    {
        m_nUnknown00 = 0;
        return FALSE;
    }

    if (!pFile->FileOpened())
    {
        delete pFile;
        pFile = NULL;
    }
    else
    {
        nType = ENCAPSULATED_FILETYPE_NWM;
    }

    if (pFile == NULL)
    {
        pFile = new CExoFile(m_sResourceName, RESTYPE_MOD, "rb");

        if (pFile == NULL)
        {
            m_nUnknown00 = 0;
            return FALSE;
        }

        if (!pFile->FileOpened())
        {
            delete pFile;
            pFile = NULL;
        }
        else
        {
            nType = ENCAPSULATED_FILETYPE_MOD;
        }
    }

    if (pFile == NULL)
    {
        pFile = new CExoFile(m_sResourceName, RESTYPE_SAV, "rb");

        if (pFile == NULL)
        {
            m_nUnknown00 = 0;
            return FALSE;
        }

        if (!pFile->FileOpened())
        {
            delete pFile;
            pFile = NULL;
        }
        else
        {
            nType = ENCAPSULATED_FILETYPE_SAV;
        }
    }

    if (pFile == NULL)
    {
        pFile = new CExoFile(m_sResourceName, RESTYPE_ERF, "rb");

        if (pFile == NULL)
        {
            m_nUnknown00 = 0;
            return FALSE;
        }

        if (!pFile->FileOpened())
        {
            delete pFile;
            pFile = NULL;
        }
        else
        {
            nType = ENCAPSULATED_FILETYPE_ERF;
        }
    }

    if (pFile == NULL)
    {
        pFile = new CExoFile(m_sResourceName, RESTYPE_HAK, "rb");

        if (pFile == NULL)
        {
            m_nUnknown00 = 0;
            return FALSE;
        }

        if (!pFile->FileOpened())
        {
            delete pFile;
            pFile = NULL;
        }
        else
        {
            nType = ENCAPSULATED_FILETYPE_HAK;
        }
    }

    if (pFile == NULL)
    {
        m_nUnknown00 = 0;
        return FALSE;
    }

    pFile->Read(&sHeader, sizeof(CExoEncapsulatedFileHeader), 1);

    if (nType == ENCAPSULATED_FILETYPE_ERF)
    {
        if (sHeader.nFileType != ENCAPSULATED_TYPE_ERF)
        {
            m_nUnknown00 = 0;
            delete pFile;
            return FALSE;
        }
    }
    else if (nType == ENCAPSULATED_FILETYPE_HAK)
    {
        if (sHeader.nFileType != ENCAPSULATED_TYPE_HAK)
        {
            m_nUnknown00 = 0;
            delete pFile;
            return FALSE;
        }
    }
    else if (sHeader.nFileType != ENCAPSULATED_TYPE_MOD)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    if (sHeader.nVersion != 0x302E3156)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    if (sHeader.nEntryCount <= 0)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    nCount = sHeader.nEntryCount;

    m_nTableSize = (unsigned long)(nCount * 1.2);
    m_pKeyTable = AllocateTable(m_nTableSize);

    if (m_pKeyTable == NULL)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    pFile->Seek(sHeader.nKeyListOffset, 0);

    for (unsigned long i = 0; i < sHeader.nEntryCount; i++)
    {
        pFile->Read(&sKey, sizeof(CExoEncapsulatedFileKey), 1);
        resRef = sKey.szResRef;
        sKey.nResId =
            (sKey.nResId & 0xFFFFF) | (((m_nId & 0x3FF) | 0xFFFFF800) << 20);
        AddKey(resRef, sKey.nResType, sKey.nResId, bFlag, CExoString(""));
    }

    delete pFile;

    m_nPackedFileCount = 1;
    m_pPackedFiles = new CExoPackedFile*[1];

    if (m_pPackedFiles == NULL)
    {
        return FALSE;
    }

    m_pPackedFiles[0] = new CExoEncapsulatedFile;

    if (m_pPackedFiles[0] == NULL)
    {
        delete[] m_pPackedFiles;
        m_pPackedFiles = NULL;
        return FALSE;
    }

    m_pPackedFiles[0]->m_sFileName = m_sResourceName;
    m_pPackedFiles[0]->LoadHeader(nType);

    return TRUE;
}
// PC 0x004101F0 GOG 0x004101A0 Xbox 0x0015FDF0
BOOL CExoKeyTable::AddResourceImageContents(BOOL bFlag)
{
    CResRef resRef;
    CExoResourceImageFileEntry sEntry;
    unsigned long i;

    m_nPackedFileCount = 1;
    m_pPackedFiles = new CExoPackedFile*[1];

    if (m_pPackedFiles == NULL)
    {
        return FALSE;
    }

    m_pPackedFiles[0] = new CExoResourceImageFile;

    if (m_pPackedFiles[0] == NULL)
    {
        delete[] m_pPackedFiles;
        m_pPackedFiles = NULL;
        return FALSE;
    }

    m_pPackedFiles[0]->m_sFileName = m_sResourceName;

    if (!m_pPackedFiles[0]->OpenFile())
    {
        return FALSE;
    }

    CExoResourceImageFileHeader* pHeader =
        (CExoResourceImageFileHeader*)((CExoResourceImageFile*)
                                           m_pPackedFiles[0])
            ->m_pImageFile;

    if (pHeader->m_nEntryCount <= 0)
    {
        m_nUnknown00 = 0;
        delete m_pPackedFiles[0];
        delete[] m_pPackedFiles;
        m_pPackedFiles = NULL;
        return FALSE;
    }

    m_nTableSize = (unsigned long)(pHeader->m_nEntryCount * 1.2);
    m_pKeyTable = AllocateTable(m_nTableSize);

    if (m_pKeyTable == NULL)
    {
        m_nUnknown00 = 0;
        delete m_pPackedFiles[0];
        delete[] m_pPackedFiles;
        m_pPackedFiles = NULL;
        return FALSE;
    }

    for (i = 0; i < pHeader->m_nEntryCount; i++)
    {
        sEntry =
            ((CExoResourceImageFile*)m_pPackedFiles[0])->GetKeyListEntry(i);
        resRef = (unsigned char*)sEntry.m_szResRef;
        sEntry.m_nId =
            (sEntry.m_nId & 0xFFFFF) | (((m_nId & 0x3FF) | 0x400) << 20);
        AddKey(resRef, sEntry.m_nType, sEntry.m_nId, bFlag, CExoString(""));
    }

    return TRUE;
}
// PC 0x004103D0 GOG 0x00410380 Xbox 0x0015FFA0
BOOL CExoKeyTable::AddKeyTableContents(BOOL bFlag)
{
    CExoString sDrive;
    CExoString sFileName;
    CExoString sCD;
    CResRef resRef;
    CExoKeyFileHeader sHeader;
    CExoKeyFileKeyEntry sKey;
    unsigned char* pFileTable;
    unsigned long nFileTableSize;
    CExoKeyFileBifEntry* pEntries;
    int nDot;
    unsigned long i;

    CExoFile* pFile = new CExoFile(m_sResourceName, RESTYPE_KEY, "rb");

    if (pFile == NULL)
    {
        m_nUnknown00 = 0;
        return FALSE;
    }

    if (!pFile->FileOpened())
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    pFile->Read(&sHeader, 24, 1);

    if (sHeader.nFileType != KEYFILE_TYPE)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    if (sHeader.nVersion != 0x20203156)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    if (sHeader.nBifCount <= 0 && sHeader.nKeyCount <= 0)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    m_nTableSize =
        1023 - (unsigned long)((float)sHeader.nKeyCount * -1.1764705882352942);
    m_pKeyTable = AllocateTable(m_nTableSize);

    if (m_pKeyTable == NULL)
    {
        m_nUnknown00 = 0;
        delete pFile;
        return FALSE;
    }

    nFileTableSize = sHeader.nKeyTableOffset - sHeader.nBifTableOffset;
    pFileTable = (unsigned char*)EXOMALLOC(nFileTableSize, "exoresfile.cpp", 991);

    if (pFileTable == NULL)
    {
        m_nUnknown00 = 0;
        delete[] m_pKeyTable;
        m_pKeyTable = NULL;
        delete pFile;
        return FALSE;
    }

    pFile->Seek(sHeader.nBifTableOffset, 0);
    pFile->Read(pFileTable, nFileTableSize, 1);

    int nColon = m_sResourceName.Find(':', 0);

    if (nColon <= 0)
    {
        return FALSE;
    }

    sDrive = m_sResourceName.SubString(0, nColon);

    m_nPackedFileCount = sHeader.nBifCount;
    m_pPackedFiles = new CExoPackedFile*[sHeader.nBifCount];

    if (m_pPackedFiles == NULL)
    {
        delete[] m_pKeyTable;
        m_pKeyTable = NULL;
        EXOFREE(pFileTable, "exoresfile.cpp", 1055);
        delete pFile;
        return FALSE;
    }

    pEntries = (CExoKeyFileBifEntry*)pFileTable;

    for (i = 0; i < sHeader.nBifCount; i++)
    {
        m_pPackedFiles[i] = new CExoResFile;

        if (m_pPackedFiles[i] == NULL)
        {
            delete[] m_pPackedFiles;
            m_pPackedFiles = NULL;
            delete[] m_pKeyTable;
            m_pKeyTable = NULL;
            EXOFREE(pFileTable, "exoresfile.cpp", 1081);
            delete pFile;
            return FALSE;
        }

        m_pPackedFiles[i]->m_nResourceType = pEntries[i].nDrives;
        m_pPackedFiles[i]->m_nFileSize = pEntries[i].nFileSize;
        pEntries[i].nNameOffset -= sHeader.nBifTableOffset;
        sFileName = (char*)(pFileTable + pEntries[i].nNameOffset);

        nDot = sFileName.Find('.', 0);

        if (nDot < 0)
        {
            delete[] m_pPackedFiles;
            m_pPackedFiles = NULL;
            delete[] m_pKeyTable;
            m_pKeyTable = NULL;
            EXOFREE(pFileTable, "exoresfile.cpp", 1119);
            delete pFile;
            return FALSE;
        }

#ifdef _XBOX
        CExoString sCache("CACHE:");

        if (sFileName.SubString(0, 4).LowerCase() == "live")
        {
            sCache.Format("CACHE:%s\\", sFileName.SubString(0, 5));
        }

        m_pPackedFiles[i]->m_sFileName = sCache + sFileName.SubString(0, nDot);

        if (!LocateBifFile(m_pPackedFiles[i]->m_sFileName))
        {
            m_pPackedFiles[i]->m_sFileName =
                sDrive + ":" + sFileName.SubString(0, nDot);
        }

        if (!m_pPackedFiles[i]->LoadHeader(0))
        {
            g_pExoResMan->ReportMissingFile(m_pPackedFiles[i]->m_sFileName, RESTYPE_BIF, 1);
            if (sFileName.SubString(0, 4).LowerCase() != "live")
            {
                EXOFREE(pFileTable, __FILE__, __LINE__);
                delete pFile;
                return FALSE;
            }
        }
#else
        m_pPackedFiles[i]->m_sFileName =
            sDrive + ":" + sFileName.SubString(0, nDot);

        if (m_pPackedFiles[i]->m_nResourceType != 1 &&
            !LocateBifFile(m_pPackedFiles[i]->m_sFileName))
        {
            sCD = "CD0:";
            m_pPackedFiles[i]->m_sFileName = sCD + sFileName.SubString(0, nDot);
        }

        m_pPackedFiles[i]->LoadHeader(0);
#endif
    }

    pFile->Seek(sHeader.nKeyTableOffset, 0);

    for (i = 0; i < sHeader.nKeyCount; i++)
    {
        pFile->Read(sKey.szResRef, 16, 1);
        pFile->Read(&sKey.nType, 2, 1);
        pFile->Read(&sKey.nId, 4, 1);
        resRef = sKey.szResRef;
        sKey.nId &= 0x3FFFFFFF;
        AddKey(resRef, sKey.nType, sKey.nId, bFlag, CExoString(""));
    }

    delete pFile;
    EXOFREE(pFileTable, "exoresfile.cpp", 1213);

    return TRUE;
}
#ifdef _XBOX
extern unsigned long g_nMainThreadId;
extern BOOL g_bMissingFileDeferred;
extern CExoString g_sMissingFileDeferred;
#endif

// PC 0x00411340 GOG 0x004112F0 Xbox 0x00160EC0
BOOL CExoKeyTable::BuildNewTable(unsigned long nTableType,
                                 const CExoString& sName, unsigned long nId,
                                 BOOL bFlag)
{
#ifdef _XBOX
    bool bMainThread = GetCurrentThreadId() == g_nMainThreadId;
#endif

    if (sName == "")
    {
        return FALSE;
    }

    m_sResourceName = sName;

#ifdef _XBOX

    BOOL bResult;

    switch (nTableType)
    {
    case CExoResMan::TABLE_KEY:
        m_nId = nId;
        m_nTableType = CExoResMan::TABLE_KEY;
        bResult = AddKeyTableContents(bFlag);
        if (!bResult)
        {
            if (bMainThread)
            {
                g_pExoResMan->ReportMissingFile(sName, 9999, 0);
            }
            g_bMissingFileDeferred = TRUE;
            g_sMissingFileDeferred = sName;
        }
        break;
    case CExoResMan::TABLE_DIRECTORY:
        m_nId = nId;
        m_nTableType = CExoResMan::TABLE_DIRECTORY;
        return AddDirectoryContents(bFlag);
    case CExoResMan::TABLE_ENCAPSULATED:
        m_nId = nId;
        m_nTableType = 3;
        bResult = AddEncapsulatedContents(bFlag);
        if (!bResult)
        {
            if (bMainThread)
            {
                g_pExoResMan->ReportMissingFile(sName, 9997, 0);
            }
            g_bMissingFileDeferred = TRUE;
            g_sMissingFileDeferred = sName;
        }
        return bResult;
    case 4:
        m_nId = nId;
        m_nTableType = 4;
        bResult = AddResourceImageContents(bFlag);
        if (!bResult)
        {
            if (bMainThread)
            {
                g_pExoResMan->ReportMissingFile(sName, RESTYPE_RIM, 0);
            }
            g_bMissingFileDeferred = TRUE;
            g_sMissingFileDeferred = sName;
        }
        return bResult;
    default:
        return FALSE;
    }

    return bResult;
#else
    switch (nTableType)
    {
    case 1:
        m_nId = nId;
        m_nTableType = 1;
        return AddKeyTableContents(bFlag);
    case 2:
        m_nId = nId;
        m_nTableType = 2;
        return AddDirectoryContents(bFlag);
    case 3:
        m_nId = nId;
        m_nTableType = 3;
        return AddEncapsulatedContents(bFlag);
    case 4:
        m_nId = nId;
        m_nTableType = 4;
        return AddResourceImageContents(bFlag);
    }

    return FALSE;
#endif
}
// PC 0x00411410 GOG 0x004113C0 Xbox 0x00161000
void CExoKeyTable::RebuildTable()
{
    unsigned long nIndex = 0;
    CKeyTableEntry* pKeyEntry = NULL;
    CExoKeyTable* pKeyTable = NULL;

    if (m_pKeyTable == NULL)
    {
        if (m_nTableType != 0 && m_sResourceName != "")
        {
            BuildNewTable(m_nTableType, m_sResourceName, m_nId, 1);
        }
    }
    else
    {
        CKeyTableEntry* pOldTable = m_pKeyTable;
        unsigned long nOldTableSize = m_nTableSize;
        if (m_nTableType == 4)
        {
            if (m_pPackedFiles != NULL)
            {
                m_pPackedFiles[0]->CloseFile();
            }
        }
        m_nTableSize = 0;
        m_pKeyTable = NULL;
        BuildNewTable(m_nTableType, m_sResourceName, m_nId, 0);

        m_bDestroying = TRUE;

        for (unsigned long i = 0; i < nOldTableSize; i++)
        {
            if (pOldTable[i].m_pRes != NULL)
            {
                if (GetTableIndex(nIndex, pOldTable[i].m_resRef,
                                  pOldTable[i].m_nType))
                {
                    m_pKeyTable[nIndex].m_pRes = pOldTable[i].m_pRes;
                    m_pKeyTable[nIndex].m_pRes->m_nResId =
                        m_pKeyTable[nIndex].m_nResId;
                    pOldTable[i].m_pRes = NULL;
                    m_pKeyTable[nIndex].m_pRes->m_pKeyEntry =
                        &m_pKeyTable[nIndex];
                }
                else
                {
                    g_pExoResMan->GetKeyEntry(pOldTable[i].m_resRef,
                                              pOldTable[i].m_nType, &pKeyTable,
                                              &pKeyEntry);

                    if (pKeyEntry == NULL)
                    {
                        if (pOldTable[i].m_pRes->m_nDemandCount > 0)
                        {
                            pOldTable[i].m_pRes->m_nFlags |= RES_STATUS_ORPHANED;
                        }
                        else
                        {
                            pOldTable[i].m_pRes->Dump(0);
                            pOldTable[i].m_pRes->m_pKeyEntry = NULL;
                            pOldTable[i].m_pRes->m_nResId = 0xFFFFFFFF;
                        }
                    }
                    else
                    {
                        pKeyEntry->m_pRes = pOldTable[i].m_pRes;
                        pKeyEntry->m_pRes->m_nResId = pKeyEntry->m_nResId;
                        pOldTable[i].m_pRes = NULL;
                        pKeyEntry->m_pRes->m_pKeyEntry = pKeyEntry;

                        if (pKeyEntry->m_pRes->m_nDemandCount > 0)
                        {
                            pKeyEntry->m_pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
                        }
                        else
                        {
                            pKeyEntry->m_pRes->Dump(0);
                        }
                    }
                }
            }
        }

        delete[] pOldTable;

        for (unsigned long j = 0; j < m_nTableSize; j++)
        {
            if (m_pKeyTable[j].m_pRes == NULL)
            {
                g_pExoResMan->GetKeyEntry(m_pKeyTable[j].m_resRef,
                                          m_pKeyTable[j].m_nType, &pKeyTable,
                                          &pKeyEntry);

                if (pKeyEntry != NULL)
                {
                    CRes* pRes = pKeyEntry->m_pRes;

                    if (pRes != NULL && pKeyTable->m_nId < m_nId)
                    {
                        if (pRes->m_nDemandCount > 0)
                        {
                            pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
                        }
                        else
                        {
                            pRes->Dump(0);
                        }

                        m_pKeyTable[j].m_pRes = pKeyEntry->m_pRes;
                        m_pKeyTable[j].m_pRes->m_nResId =
                            m_pKeyTable[j].m_nResId;
                        pKeyEntry->m_pRes = NULL;
                        m_pKeyTable[j].m_pRes->m_pKeyEntry = &m_pKeyTable[j];
                    }
                }
            }
        }

        m_bDestroying = FALSE;
    }
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CExoResourceImageFile::AddAsyncRefCount()
{
}
// PC 0x0065D0F0 GOG 0x0065CF00 Xbox 0x000A7970
int CExoResourceImageFile::CloseAsyncFile()
{
    return 1;
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CExoResourceImageFile::DeleteAsyncRefCount()
{
}
// PC 0x0065D0F0 GOG 0x0065CF00 Xbox 0x000A7970
int CExoResourceImageFile::OpenAsyncFile()
{
    return 1;
}
// PC 0x006955A0 GOG 0x00695350 Xbox 0x0031ADD0
BOOL CExoResourceImageFile::LoadHeader(unsigned char)
{
    return FALSE;
}
// PC 0x0065D0F0 GOG 0x0065CF00 Xbox 0x000A7970
BOOL CExoResourceImageFile::UnloadHeader()
{
    return TRUE;
}

static inline int GetListCount(const CExoArrayList<CExoString>* pList)
{
    return pList->num;
}

static inline void TraceListAllocate();
// PC 0x00410BE0 GOG 0x00410B90
template <>
inline CExoArrayList<CExoArrayList<CExoString> >::~CExoArrayList()
{
    delete[] element;
    element = NULL;
}
// PC 0x00410C10 GOG 0x00410BC0 Xbox 0x001607B0
template <>
inline void CExoArrayList<CExoArrayList<CExoString> >::Allocate(int nSize)
{
    TraceListAllocate();
    CExoArrayList<CExoString>* pOld = element;

    array_size = nSize;
    element = new CExoArrayList<CExoString>[nSize];

    for (int i = 0; i < num; i++)
    {
        element[i] = pOld[i];
    }

    if (pOld != NULL)
    {
        delete[] pOld;
    }
}

static inline void TraceListAllocate()
{
    if (EXORESFILE_DEBUG)
    {
        EXOLOG("TraceListAllocate() files %d\n", CExoArrayList<CExoString>().num);
    }
}
