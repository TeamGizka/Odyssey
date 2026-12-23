#include "exoresman.h"
#include "exobase.h"
#include "resgff.h"
#include "swmain.h"
#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif
#include <ctype.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

char CResRef::RETURN_BUFFERS[4][17];

FILE* g_fpNRL = NULL;
int CResRef::s_nCurBufferIndex = 0;

#define EXORESMAN_DEBUG 0

// PC 0x00405ED0  Xbox 0x0013DDD0
CResRef::CResRef()
{
    for (unsigned int i = 0; i < 16; i++)
    {
        m_resRef[i] = 0;
    }
}
// PC 0x00405EF0  Xbox 0x0013DDF0
CResRef::CResRef(unsigned char* pResRef, unsigned char nLength)
{
    if (pResRef)
    {
        unsigned char nRemaining = 16 - (nLength < 16 ? nLength : 16);
        memset(m_resRef + 16 - nRemaining, 0, nRemaining);
        memcpy(m_resRef, pResRef, 16 - nRemaining);
    }
    else
    {
        for (unsigned int i = 0; i < 16; i++)
        {
            m_resRef[i] = 0;
        }
    }
}
// PC 0x00406D60  Xbox 0x0013F5E0
CResRef::CResRef(const CExoString& sString)
{
    *this = sString;
}
// PC 0x00406D80  Xbox 0x0013F600
CResRef::CResRef(char* pString)
{
    *this = pString;
}
// PC 0x00406DA0  Xbox 0x0013F620
CResRef::CResRef(unsigned char* pResRef)
{
    *this = pResRef;
}
// PC 0x00406DC0  Xbox 0x0013F640
BOOL CResRef::operator!=(const CResRef& other) const
{
    return !(*this == other);
}
// PC 0x00406DE0  Xbox 0x0013F660
BOOL CResRef::operator!=(const CExoString& sString) const
{
    if (EXORESMAN_DEBUG)
    {
        EXOLOG("CResRef::operator!=() resref %s\n", CResRef(sString).GetResRefStr());
    }
    sString.IsEmpty();

    const char* pString = sString.CStr();
    unsigned int nLength = sString.GetLength() + 1;
    if (nLength > 16)
    {
        nLength = 16;
    }
    return memcmp(pString, m_resRef, nLength) != 0;
}
// PC 0x00641DB0
unsigned char* CResRef::GetResRef() const
{
    return (unsigned char*)m_resRef;
}

#ifndef _XBOX
int CExoResMan::FindModuleDownloadedPkg(const CExoString& sModuleName)  // PC 0x0063E7C0  Xbox 0x00142280
{
    return 0;
}
#endif
// PC 0x00408670  Xbox 0x001413A0
CExoResMan::~CExoResMan()
{
    m_bExitAsyncThread = TRUE;
    ResumeThread(m_hAsyncThread);

    if (m_hAsyncThread != INVALID_HANDLE_VALUE)
    {
        WaitForSingleObject(m_hAsyncThread, INFINITE);
        CloseHandle(m_hAsyncThread);
    }
}
// PC 0x004087A0  Xbox 0x001414C0
BOOL CExoResMan::AddEncapsulatedResourceFile(const CExoString& sFileName,
                                             unsigned long nId)
{
    return AddKeyTable(sFileName, TABLE_ENCAPSULATED, nId);
}
// PC 0x004087C0  Xbox 0x001414E0
void CExoResMan::AddResourceImageFile(const CExoString& sFileName)
{
    AddKeyTable(sFileName, TABLE_RESOURCE_IMAGE, 0);
}
// PC 0x004087E0  Xbox 0x00141500
void CExoResMan::AddFixedKeyTableFile(const CExoString& sFileName)
{
    AddKeyTable(sFileName, TABLE_KEY, 0);
}
// PC 0x00408800  Xbox 0x00141520
void CExoResMan::AddResourceDirectory(const CExoString& sFileName)
{
    AddKeyTable(sFileName, TABLE_DIRECTORY, 0);
}
// PC 0x00406E20  Xbox 0x0013F6A0
BOOL CExoResMan::AddKeyTable(const CExoString& sFileName, unsigned long nType,
                             unsigned long nId)
{
    CExoLinkedList<CExoKeyTable>* pList;
    unsigned long nIdBase;
    unsigned long nTableId = 0;
#ifndef _XBOX
    unsigned long anUsedIds[2];
#endif
    CExoKeyTable* pTable;

    switch (nType)
    {
    case 1:
        pList = &m_lstKeyTables;
        nIdBase = 0;
        break;
    case 2:
        pList = &m_lstDirectories;
        nIdBase = 0x80000000;
        break;
    case 3:
        pList = &m_lstEncapsulated;
        nIdBase = 0x40000000;
        break;
    case 4:
        pList = &m_lstResourceImages;
        nIdBase = 0x20000000;
        break;
    default:
        return FALSE;
    }

#ifndef _XBOX
    anUsedIds[0] = 0;
    anUsedIds[1] = 0;
#endif

    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL)
        {
            if (pTable->m_sName == sFileName)
            {
#ifndef _XBOX
                CExoString sMessage;

                if (nType == 4)
                {
                    sMessage.Format(
                        "Table being rebuilt, this RIM is being leaked: %s",
                        sFileName);
                }
#endif

                pTable->RebuildTable();

                return TRUE;
            }

#ifdef _XBOX
            if (pTable->m_nId > nTableId)
            {
                nTableId = pTable->m_nId;
            }
#else
            unsigned long nUsedId = pTable->m_nId & 0x0FFFFFFF;

            anUsedIds[nUsedId >> 5] |= 1 << (nUsedId & 0x1F);
#endif
        }

        pTable = pList->GetNext(pPos);
    }

#ifdef _XBOX
    EXOXBOXASSERT((nTableId & 0x0FFFFFFF) < 0x0FFFFFFF);

    nTableId = ((nTableId + 1) & 0x0FFFFFFF) | nIdBase;
#else
    for (int i = 1; i < 64; i++)
    {
        if (!(anUsedIds[i >> 5] & (1 << (i & 0x1F))))
        {
            nTableId = i;
            break;
        }
    }

    nTableId |= nIdBase;
#endif

    CExoKeyTable* pNewTable = new CExoKeyTable;
    CExoLinkedListNode* pNode = pList->AddHead(pNewTable);

    BOOL bResult = pNewTable->BuildNewTable(nType, sFileName, nTableId, TRUE);
    pNewTable->m_nPriority = nId;

    if (!bResult)
    {
        pList->Remove(pNode);
        delete pNewTable;
    }

    return bResult;
}
// PC 0x00408820  Xbox 0x00141540
BOOL CExoResMan::RemoveEncapsulatedResourceFile(const CExoString& sFileName)
{
    return RemoveKeyTable(sFileName, TABLE_ENCAPSULATED);
}
// PC 0x00408830  Xbox 0x00141550
BOOL CExoResMan::RemoveResourceImageFile(const CExoString& sFileName)
{
    return RemoveKeyTable(sFileName, TABLE_RESOURCE_IMAGE);
}
// PC 0x004088C0  Xbox 0x00141560
BOOL CExoResMan::RemoveFixedKeyTableFile(const CExoString& sFileName)
{
    return RemoveKeyTable(sFileName, TABLE_KEY);
}
// PC 0x004088D0  Xbox 0x00141570
BOOL CExoResMan::RemoveResourceDirectory(const CExoString& sFileName)
{
    return RemoveKeyTable(sFileName, TABLE_DIRECTORY);
}
// Dead code: not in the PC executable
BOOL CExoResMan::UpdateEncapsulatedResourceFile(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_ENCAPSULATED);
}
// Dead code: not in the PC executable
BOOL CExoResMan::UpdateResourceImageFile(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_RESOURCE_IMAGE);
}
// Dead code: not in the PC executable
BOOL CExoResMan::UpdateFixedKeyTableFile(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_KEY);
}
// PC 0x004088E0  Xbox 0x00141580
BOOL CExoResMan::UpdateResourceDirectory(const CExoString& sFileName)
{
    return UpdateKeyTable(sFileName, TABLE_DIRECTORY);
}
// PC 0x004088F0  Xbox 0x00141590
int CExoResMan::CancelRequest(CRes* pRes)
{
    if (pRes == NULL)
    {
        return 0;
    }

    unsigned long nFlags = pRes->m_nFlags;

    if (nFlags & 0x4)
    {
        return 0;
    }

    if (pRes->m_nRequestCount == 0)
    {
        return 0;
    }

    pRes->m_nRequestCount--;

    if (pRes->m_nRequestCount == 0 && (nFlags & 0x10))
    {
        CExoKeyTable* pTable = GetTable(pRes);

        if (pTable == NULL)
        {
            return 0;
        }

        switch (pRes->GetID() >> 30)
        {
        case 3:
            if (m_pCurrentAsyncFile != NULL && pRes->m_nRequestCount == 0)
            {
                delete m_pCurrentAsyncFile;
            }
            break;
        case 1:
        case 2:
            pTable->m_pExoPackedFile[0]->DeleteRefCount();
            break;
        case 0:
            pTable->m_pExoPackedFile[(pRes->GetID() >> 20) & 0x3FF]
                ->DeleteRefCount();
            break;
        }

        m_pCurrentAsyncRes = NULL;
        m_pCurrentAsyncFile = NULL;
    }

    CExoLinkedListNode* pPos = m_lstRequests.GetHeadPos();
    CRes* pCurrent = m_lstRequests.GetHead();

    while (pPos != NULL)
    {
        if (pCurrent == pRes)
        {
            if (pRes->m_nRequestCount == 0)
            {
                m_lstRequests.Remove(pPos);
            }

            break;
        }

        pCurrent = m_lstRequests.GetNext(pPos);
    }

    return pRes->m_nRequestCount;
}
// PC 0x004089F0  Xbox 0x00142EA0
void* CExoResMan::Demand(CRes* pRes)
{
    CExoLinkedListNode* pPos;
    CRes* pCurrent;

    if (pRes != NULL && pRes->GetID() != 0xFFFFFFFF)
    {
        unsigned long nFlags = pRes->m_nFlags;

        if ((nFlags & 0x4) && pRes->m_pResource != NULL)
        {
#ifndef _XBOX
            if (pRes->m_nDemands == 0 && (nFlags & RES_STATUS_DEMANDED_IN_OLD_TABLE))
            {
                pPos = m_lstToBeFreed.GetHeadPos();
                pCurrent = m_lstToBeFreed.GetHead();

                while (pCurrent != NULL)
                {
                    if (pCurrent == pRes)
                    {
                        m_lstToBeFreed.Remove(pPos);
                        pRes->m_nFlags &= ~0x100;
                        break;
                    }

                    pCurrent = m_lstToBeFreed.GetNext(pPos);
                }
            }
#endif

            pRes->m_nDemands++;
            return pRes->m_pResource;
        }

        if (nFlags & 0x10)
        {
            if (m_pCurrentAsyncFile == NULL)
            {
                return pRes->m_pResource;
            }

            while (!m_pCurrentAsyncFile->ReadAsyncComplete())
            {
                Sleep(5);
            }

            if (ServiceCurrentAsyncRes())
            {
                pRes->m_nDemands++;
                return pRes->m_pResource;
            }
        }
        else
        {
            BOOL bServiced;

            switch (pRes->GetID() >> 30)
            {
            case 3:
                bServiced = ServiceFromDirectory(pRes, FALSE);
                break;
            case 2:
                bServiced = ServiceFromEncapsulated(pRes, FALSE);
                break;
            case 0:
                bServiced = ServiceFromResFile(pRes, FALSE);
                break;
            case 1:
                bServiced = ServiceFromImage(pRes, FALSE);
                break;
            }

            if (bServiced)
            {
                pPos = m_lstRequests.GetHeadPos();
                pCurrent = m_lstRequests.GetHead();

                while (pPos != NULL)
                {
                    if (pCurrent == pRes)
                    {
                        m_lstRequests.Remove(pPos);
                        break;
                    }

                    pCurrent = m_lstRequests.GetNext(pPos);
                }

                pRes->m_nDemands++;
                return pRes->m_pResource;
            }
        }
    }

    return NULL;
}
// PC 0x00408B90  Xbox 0x00141690
void CExoResMan::Dump(CRes* pRes, BOOL bFlag)
{
    if (pRes != NULL)
    {
        if (pRes->m_nDemands > 0)
        {
            pRes->m_nFlags |= 0x100;
        }
        else if ((pRes->m_nFlags & 0x14) && pRes->m_pResource != NULL)
        {
            Free(pRes);
        }
    }
}
// PC 0x00408BC0  Xbox 0x001416C0
BOOL CExoResMan::Exists(const CResRef& cResRef, RESTYPE nType,
                        unsigned long* pnTableType)
{
    CExoKeyTable* pTable = NULL;
    CKeyTableEntry* pEntry;

    BOOL bExists = GetKeyEntry(cResRef, nType, &pTable, &pEntry);

    if (bExists && pnTableType != NULL)
    {
        *pnTableType = pTable->m_nTableType;
    }

    return bExists;
}
// PC 0x00408C00  Xbox 0x00141700
BOOL CExoResMan::Exists(const CResRef& cResRef, RESTYPE nType,
                        unsigned long nTableType)
{
    CExoLinkedList<CExoKeyTable>* pList = NULL;
    CExoKeyTable* pTable;
    CKeyTableEntry* pEntry;

    switch (nTableType)
    {
    case 1:
        pList = &m_lstKeyTables;
        break;
    case 2:
        pList = &m_lstDirectories;
        break;
    case 3:
        pList = &m_lstEncapsulated;
        break;
    case 4:
        pList = &m_lstResourceImages;
        break;
    }

    if (pList != NULL)
    {
        return GetKeyEntryFromTable(*pList, cResRef, nType, &pTable, &pEntry,
                                    0);
    }

    return FALSE;
}
// PC 0x00408C60  Xbox 0x00141760
CExoStringList* CExoResMan::GetResOfType(RESTYPE nType, CRes* pRes)
{
    EXOXBOXASSERT(pRes);
    CExoKeyTable* pTable = GetTable(pRes);
    CExoStringList* pList = NULL;

    if (pTable != NULL && !pTable->m_bExcludeFromSearches)
    {
        pList = pTable->GetKeysOfType(nType);
    }

    return pList;
}
// PC 0x00408C90  Xbox 0x001417A0
int CExoResMan::Release(CRes* pRes)
{
    if (pRes == NULL)
    {
        return -1;
    }

    if ((pRes->GetID() & 0xC0000000) == 0x40000000)
    {
        CExoKeyTable* pTable = GetTable(pRes);

        pTable->m_pExoPackedFile[0]->DeleteRefCount();
    }

    if (pRes->m_nDemands > 1)
    {
        return pRes->m_nDemands--;
    }

    if (pRes->m_nDemands == 0)
    {
        return -1;
    }

    pRes->m_nDemands = 0;

    unsigned long nFlags = pRes->m_nFlags;

    if (nFlags & RES_STATUS_DEMANDED_IN_OLD_TABLE)
    {
        Dump(pRes);
#ifndef _XBOX
        if (pRes->m_pResource != NULL)
        {
            m_lstToBeFreed.AddHead(pRes);
            Dump(pRes);
        }
#endif
        pRes->m_nFlags &= ~0x100;

        return 0;
    }

    m_lstToBeFreed.AddHead(pRes);
    pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;

    return 0;
}
// PC 0x00408D40  Xbox 0x00141B40
void CExoResMan::Update(unsigned long nTime)
{
    BOOL bStarted;

    if (m_bUpdateDisabled)
    {
        return;
    }

    if (m_lstRequests.IsEmpty())
    {
        return;
    }

    if (m_pCurrentAsyncRes == NULL)
    {
        m_pCurrentAsyncRes = m_lstRequests.GetHead();
    }

    unsigned long nResId = m_pCurrentAsyncRes->GetID();

    if (nResId == 0xFFFFFFFF)
    {
        m_lstRequests.RemoveHead();
        m_pCurrentAsyncRes = NULL;
        m_pCurrentAsyncFile = NULL;
        return;
    }

    if (m_pCurrentAsyncRes->m_nFlags & 0x4)
    {
        m_lstRequests.RemoveHead();
        m_pCurrentAsyncRes = NULL;
        m_pCurrentAsyncFile = NULL;
        return;
    }

    if (m_pCurrentAsyncRes->m_nFlags & 0x10)
    {
        if (m_pCurrentAsyncFile != NULL && m_pCurrentAsyncFile->ReadAsyncComplete())
        {
#ifdef _XBOX
            m_pCurrentAsyncFile->ReadAsyncBytesRead();
#endif
            ServiceCurrentAsyncRes();
        }
        return;
    }

    switch (nResId >> 30)
    {
    case 3:
        bStarted = ServiceFromDirectory(m_pCurrentAsyncRes, TRUE);
        break;
    case 2:
        bStarted = ServiceFromEncapsulated(m_pCurrentAsyncRes, TRUE);
        break;
    case 0:
        bStarted = ServiceFromResFile(m_pCurrentAsyncRes, TRUE);
        break;
    case 1:
        bStarted = ServiceFromImage(m_pCurrentAsyncRes, TRUE);
        break;
    }

    if (bStarted)
    {
        if (!(m_pCurrentAsyncRes->m_nFlags & 0x4))
        {
            m_pCurrentAsyncRes->m_nFlags |= 0x10;
        }
    }
}
// PC 0x00408E30  Xbox 0x00141C30
BOOL CExoResMan::ReadRaw(CRes* pRes, int nSize, char* pBuffer)
{
    BOOL bResult;

    switch (pRes->GetID() >> 30)
    {
    case 3:
        bResult = ServiceFromDirectoryRaw(pRes, nSize, pBuffer);
        break;
    case RESID_SOURCE_ENCAPSULATED:
        bResult = ServiceFromEncapsulatedRaw(pRes, nSize, pBuffer);
        break;
    case 1:
        bResult = ServiceFromImageRaw(pRes, nSize, pBuffer);
        break;
    case 0:
        bResult = ServiceFromResFileRaw(pRes, nSize, pBuffer);
        break;
    }

    return bResult;
}
// PC 0x00408E90  Xbox 0x00141C90
BOOL CExoResMan::WipeDirectory(const CExoString& sPath, BOOL bDeleteFiles,
                               BOOL bRemoveDirectory, BOOL bRecurseClean,
                               BOOL bRecurse)
{
    CExoString sFullPath;
    BOOL bResult = TRUE;

    if (bDeleteFiles)
    {
        CExoArrayList<CExoString> lstFiles;
        CExoString sFile;

        g_pExoBase->GetDirectoryList(&lstFiles, sPath, RESTYPE_INVALID, FALSE, 0);

        for (int i = 0; i < lstFiles.num; i++)
        {
            sFile = lstFiles[i];

            unsigned short nType = g_pExoResMan->GetResTypeFromFile(sFile);

            if (nType != 0xFFFF)
            {
                int nDot = sFile.Find('.');

                if (nDot < 0)
                {
                    return FALSE;
                }

                if (!RemoveFile(sPath + "\\" + sFile.SubString(0, nDot), nType))
                {
                    return FALSE;
                }
            }
        }
    }

    if (bRecurse)
    {
        CExoArrayList<CExoString> lstDirectories;
        CExoString sDirectory;

        g_pExoBase->GetDirectoryList(&lstDirectories, sPath, RESTYPE_INVALID, TRUE, 0);

        for (int i = 0; i < lstDirectories.num; i++)
        {
            sDirectory = lstDirectories[i];

            if (!WipeDirectory(sPath + "\\" + sDirectory, bDeleteFiles, TRUE, TRUE,
                               TRUE))
            {
                return FALSE;
            }
        }
    }
    else if (bRecurseClean)
    {
        CExoArrayList<CExoString> lstDirectories;
        CExoString sDirectory;

        g_pExoBase->GetDirectoryList(&lstDirectories, sPath, RESTYPE_INVALID, TRUE, 0);

        for (int i = 0; i < lstDirectories.num; i++)
        {
            sDirectory = lstDirectories[i];

            if (!WipeDirectory(sPath + "\\" + sDirectory, bDeleteFiles, FALSE, TRUE,
                               FALSE))
            {
                return FALSE;
            }
        }
    }

    if (bRemoveDirectory)
    {
        sFullPath = g_pExoBase->m_pcExoAliasList->ResolveFileName(sPath, RESTYPE_INVALID);

        if (sFullPath.GetLength() == 0)
        {
            return FALSE;
        }

        bResult = RemoveDirectoryA(sFullPath.CStr());
    }

    return bResult;
}
// PC 0x00409460  Xbox 0x00142240
BOOL CExoResMan::CleanDirectory(const CExoString& sPath, BOOL bRecurse,
                                BOOL bRecurseClean)
{
    return WipeDirectory(sPath, TRUE, FALSE, bRecurseClean, bRecurse);
}
// PC 0x00409480  Xbox 0x00142260
BOOL CExoResMan::NukeDirectory(const CExoString& sPath, BOOL bDeleteFiles,
                               BOOL bRecurse)
{
    return WipeDirectory(sPath, bDeleteFiles, TRUE, FALSE, bRecurse);
}
#ifndef _XBOX
void CExoResMan::AsyncLoad()  // PC 0x004094A0  Xbox 0x00142430
{
    CExoCriticalSection* pCriticalSection = &m_csAsync;
    pCriticalSection->EnterCriticalSection();

    BOOL bResult = TRUE;
    BOOL bSaveGame = FALSE;
    CExoString sPath;
    CExoString sName;
    int nDownloadedPackage = FindModuleDownloadedPkg(m_sAsyncModuleName);

    if (!m_bAsyncIsModule)
    {
        sPath = CExoString("RIMS:") + m_sAsyncModuleName;
        bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
    }
    else
    {
        sPath = m_sAsyncModuleName + CExoString("_a");
        if (Exists(sPath, RESTYPE_RIM))
        {
            if (nDownloadedPackage == 0)
            {
                sPath = CExoString("RIMS:") + sPath;
            }
            else
            {
                CExoString sDirectory;
                sDirectory.Format("LIVE%d:RIMSXBOX\\%s", nDownloadedPackage,
                                  sPath.CStr());
                sPath = sDirectory;
            }
            bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);

            if (bResult)
            {
                m_nAsyncLoadedFlags |= LOADED_MODULE_AREA_RIM;
            }
        }

        if (bResult)
        {
            sPath = m_sAsyncModuleName + CExoString("_adx");
            if (Exists(sPath, RESTYPE_RIM))
            {
                if (nDownloadedPackage == 0)
                {
                    sPath = CExoString("RIMS:") + sPath;
                }
                else
                {
                    CExoString sDirectory;
                    sDirectory.Format("LIVE%d:RIMSXBOX\\%s",
                                      nDownloadedPackage, sPath.CStr());
                    sPath = sDirectory;
                }
                bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);

                if (bResult)
                {
                    m_nAsyncLoadedFlags |= LOADED_MODULE_ADX_RIM;
                }
            }

            if (bResult)
            {
                AddKeyTable("MODULES:", TABLE_DIRECTORY, 0);
                if (!Exists(m_sAsyncModuleName, RESTYPE_MOD))
                {
                    sPath = m_sAsyncModuleName + CExoString("_s");
                    if (Exists(sPath, RESTYPE_RIM))
                    {
                        if (nDownloadedPackage == 0)
                        {
                            sPath = CExoString("MODULES:") + sPath;
                        }
                        else
                        {
                            sPath = CExoString("MODULES\\") + sPath;
                            CExoString sDirectory;
                            sDirectory.Format("LIVE%d:%s", nDownloadedPackage,
                                              sPath.CStr());
                            sPath = sDirectory;
                        }
                        bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);

                        if (bResult)
                        {
                            bSaveGame = TRUE;
                            m_nAsyncLoadedFlags |= LOADED_SAVE_GAME_RIM;
                        }
                    }
                }
                else
                {
                    if (nDownloadedPackage == 0)
                    {
                        sPath = CExoString("MODULES:") + m_sAsyncModuleName;
                    }
                    else
                    {
                        sPath = CExoString("MODULES\\") + m_sAsyncModuleName;
                        CExoString sDirectory;
                        sDirectory.Format("LIVE%d:%s", nDownloadedPackage,
                                          sPath.CStr());
                        sPath = sDirectory;
                    }
                    bResult = AddKeyTable(sPath, TABLE_ENCAPSULATED, PRIORITY_MODULE);

                    if (bResult)
                    {
                        m_nAsyncLoadedFlags |= LOADED_MODULE_RIM;
                    }
                }

                RemoveKeyTable("MODULES:", TABLE_DIRECTORY);
            }
        }

        if (!m_bAsyncFromCurrentGame && bResult)
        {
            sPath = CExoString("CURRENTGAME:") + m_sAsyncModuleName;

            AddKeyTable("CURRENTGAME:", TABLE_DIRECTORY, 0);
            if (Exists(m_sAsyncModuleName, RESTYPE_RSV) ||
                Exists(m_sAsyncModuleName, RESTYPE_RIM))
            {
                bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);

                if (bResult)
                {
                    m_nAsyncLoadedFlags |= LOADED_CURRENT_GAME_RIM;
                }
            }

            RemoveKeyTable("CURRENTGAME:", TABLE_DIRECTORY);
        }
        else
        {
            sPath = CExoString("CURRENTGAME:") + m_sAsyncModuleName;
            bResult = AddKeyTable(sPath, TABLE_ENCAPSULATED, PRIORITY_MODULE);

            if (bResult)
            {
                m_nAsyncLoadedFlags |= LOADED_CURRENT_GAME_KEY;
            }
        }
    }

    if (bResult)
    {
        m_nAsyncState = (bSaveGame == FALSE) + ASYNC_MODULE_LOADED;
    }
    else
    {
        m_nAsyncState = ASYNC_LOAD_FAILED;
    }

    pCriticalSection->LeaveCriticalSection();

}
#endif
// Dead code: not in the PC executable
BOOL CExoResMan::GetNewResRef(const CResRef& cResRef, RESTYPE nType,
                              CResRef& cNewResRef)
{
    char szResRef[20];
    char* pPrefix = NULL;
    char* pNumber = NULL;
    int nSplit, nPrefixLength, nNumber, nNext;
    BOOL bFound = FALSE;

    cNewResRef = cResRef;
    memcpy(szResRef, cNewResRef.GetResRef(), 16);
    szResRef[16] = 0;
    int nLength = strlen(szResRef);

    nSplit = nLength;
    int nDigits = 0;
    while (nDigits < 8 && nSplit > 0 && szResRef[nSplit - 1] >= '0' &&
           szResRef[nSplit - 1] <= '9')
    {
        nSplit--;
        nDigits++;
    }
    nPrefixLength = nSplit <= 13 ? nSplit : 13;
    if (nPrefixLength != 0)
    {
        pPrefix = (char*)calloc(nPrefixLength + 1, 1);
        strncpy(pPrefix, szResRef, nPrefixLength);
    }
    if (nSplit <= 13 && nLength != nPrefixLength)
    {
        pNumber = (char*)calloc(nLength - nPrefixLength, 1);
        strncpy(pNumber, szResRef + nPrefixLength, nLength - nPrefixLength);
        nNumber = atoi(pNumber);
    }
    else
    {
        pNumber = (char*)calloc(nPrefixLength > 3 ? nPrefixLength : 3, 1);
        nNumber = 0;
    }
    sprintf(pNumber, "%d", nNumber);
    nNext = nNumber + 1;

    if (strlen(pNumber) <= 3)
    {
        while (nNumber >= 0)
        {
            if (pPrefix != NULL)
            {
                sprintf(szResRef, "%s%03d", pPrefix, nNext % 1000);
            }
            else
            {
                sprintf(szResRef, "%03d", nNext);
            }
            cNewResRef = szResRef;

            CExoKeyTable* pTable = NULL;
            CKeyTableEntry* pEntry = NULL;
            BOOL bExists = GetKeyEntry(cNewResRef, nType, &pTable, &pEntry);
            sprintf(pNumber, "%d", nNext++);
            if (!bExists)
            {
                bFound = TRUE;
                break;
            }
            if (strlen(pNumber) > 3)
            {
                break;
            }
        }
    }

    if (pPrefix != NULL)
    {
        free(pPrefix);
    }
    if (pNumber != NULL)
    {
        free(pNumber);
    }
    return bFound;
}
// PC 0x00409B00  Xbox 0x00142CC0
void CRes::CancelRequest()
{
    g_pExoResMan->CancelRequest(this);
}
// PC 0x00409B10  Xbox 0x00143080
void* CRes::Demand()
{
    return g_pExoResMan->Demand(this);
}
// PC 0x00409B20  Xbox 0x00142CD0
BOOL CRes::ReadRaw(int nSize, char* pBuffer)
{
    return g_pExoResMan->ReadRaw(this, nSize, pBuffer);
}
// PC 0x00409B40  Xbox 0x00142CF0
void CRes::Dump(BOOL bFlag)
{
    g_pExoResMan->Dump(this, bFlag);
}
// PC 0x00409B80  Xbox 0x00142D30
int CRes::Release()
{
    return g_pExoResMan->Release(this);
}
// Dead code: not in the PC executable
void CRes::SetID(unsigned long nResId)
{
    g_pExoResMan->Dump(this, TRUE);
    m_nResId = nResId;
}
// PC 0x00409B90  Xbox 0x00142D40
void AsyncRimLoadThreadProc(void* pParameter)
{
    while (g_pExoResMan != NULL)
    {
        if (g_pExoResMan->m_bExitAsyncThread)
        {
            break;
        }

        g_pExoResMan->m_csAsync.EnterCriticalSection();
        g_pExoResMan->AsyncLoad();
        g_pExoResMan->m_csAsync.LeaveCriticalSection();

        SuspendThread(g_pExoResMan->m_hAsyncThread);
    }

    ExitThread(1);
}
// PC 0x00409BF0  Xbox 0x00142DA0
CExoResMan::CExoResMan()
{
    MEMORYSTATUS msStatus;

    CResGFFFieldIDHash::Initialize();

    m_pCurrentAsyncRes = NULL;
    m_bUpdateDisabled = FALSE;
    m_bCharGenImageLoaded = 0;
    m_bMainMenuImageLoaded = 0;
    m_nImageLoadedFlagsUnused = 0;

    GlobalMemoryStatus(&msStatus);

    m_nTotalPhysicalMemory = msStatus.dwTotalPhys;

    int nLimit = (int)m_nTotalPhysicalMemory >> 1;

    if (nLimit > 0x1000000)
    {
        m_nMemoryLimit = nLimit;
        m_nAvailableMemory = nLimit;
    }
    else
    {
        m_nMemoryLimit = 0x1000000;
        m_nAvailableMemory = 0x1000000;
    }

    m_nAsyncState = CExoResMan::ASYNC_IDLE;
    m_nAsyncLoadedFlags = 0;
    m_bExitAsyncThread = FALSE;

    int nParameter = 0;

    m_hAsyncThread = CreateThread(
        NULL, 0x10000, (LPTHREAD_START_ROUTINE)AsyncRimLoadThreadProc,
        &nParameter, CREATE_SUSPENDED, &m_nAsyncThreadId);
}
// PC 0x00409CF0  Xbox 0x00142FE0
int CExoResMan::ReleaseResObject(CRes* pRes)
{
    if (pRes != NULL)
    {
        if (pRes->m_nRefCount > 1)
        {
            pRes->m_nRefCount--;
            return pRes->m_nRefCount;
        }

        pRes->m_nRefCount = 0;

        if (pRes->m_nDemands > 0)
        {
            return 0;
        }

        if (pRes->m_pKeyEntry != NULL)
        {
            pRes->m_pKeyEntry->m_pRes = NULL;
        }

        pRes->Dump(TRUE);

        if (pRes->m_nFlags & 0x8)
        {
            pRes->m_nFlags |= 0x200;
        }
    }

    return 0;
}
// Dead code: not in the PC executable
void CExoResMan::ResumeServicing()
{
    m_bUpdateDisabled = FALSE;
}
// Dead code: not in the PC executable
int CExoResMan::ValidateSignedResource(const CExoString& sFileName,
                                       unsigned short nType,
                                       unsigned long nSize,
                                       unsigned long nFlags)
{
    return 1;
}
// Dead code: not in the PC executable
BOOL CExoResMan::SetTotalResourceMemory(int nMemory)
{
    if (nMemory > (int)m_nTotalPhysicalMemory)
    {
        return FALSE;
    }

    if (m_nMemoryLimit > nMemory)
    {
        if (m_nMemoryLimit - nMemory > m_nAvailableMemory)
        {
            return FALSE;
        }

        m_nAvailableMemory -= m_nMemoryLimit - nMemory;
    }
    else
    {
        m_nAvailableMemory += nMemory - m_nMemoryLimit;
    }

    m_nMemoryLimit = nMemory;

    return TRUE;
}
// Dead code: not in the PC executable
void CExoResMan::SuspendServicing()
{
    m_bUpdateDisabled = TRUE;
}
// PC 0x00409D40  Xbox 0x00143030
CRes::~CRes()
{
    if (m_nDemands > 0)
    {
        m_nFlags |= 0x100;
    }
    else if ((m_nFlags & 0x14) && m_pResource != NULL)
    {
        g_pExoResMan->Free(this);
    }
}
// PC 0x00407020  Xbox 0x0013F840
BOOL CExoResMan::Free(CRes* pRes)
{
    if (pRes == NULL || pRes->m_pResource == NULL)
    {
        return FALSE;
    }

    CExoLinkedListNode* pPos = m_lstToBeFreed.GetHeadPos();
    CRes* pCurrent = m_lstToBeFreed.GetHead();

    if (pCurrent == NULL)
    {
        return FALSE;
    }

    while (pCurrent != NULL)
    {
        if (pCurrent == pRes)
        {
            pRes->OnResourceFreed();

            if (pRes->m_nFlags & RES_STATUS_PINNED)
            {
                return FALSE;
            }

            m_lstToBeFreed.Remove(pPos);
            FreeResourceData(pRes);
            pRes->m_nFlags &= ~0x114;

            return TRUE;
        }

        pCurrent = m_lstToBeFreed.GetNext(pPos);
    }

    return FALSE;
}
// Dead code: not in the PC executable
void CExoResMan::DumpAll()
{
    DumpTable(m_lstEncapsulated);
    DumpTable(m_lstResourceImages);
    DumpTable(m_lstDirectories);
    DumpTable(m_lstKeyTables);
}
// Dead code: not in the PC executable
void CExoResMan::DumpTable(CExoLinkedList<CExoKeyTable>& lstTables)
{
    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = lstTables.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = lstTables.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL)
        {
            for (unsigned long i = 0; i < pTable->m_nTableEntries; i++)
            {
                CKeyTableEntry* pEntry = &pTable->m_pEntries[i];
                if (pEntry != NULL)
                {
                    Dump(pEntry->m_pRes, TRUE);
                }
            }
        }

        pTable = lstTables.GetNext(pPos);
    }
}
// PC 0x004070A0  Xbox 0x0013F8C0
BOOL CExoResMan::FreeChunk()
{
    unsigned long nFreed = 0;
    CExoLinkedListNode* pPos = m_lstToBeFreed.GetHeadPos();
    CRes* pRes = m_lstToBeFreed.GetHead();

    while (pRes != NULL)
    {
        if (m_lstToBeFreed.GetHeadPos() == NULL || nFreed >= 0x100000)
        {
            break;
        }

        if (pRes->m_nFlags & RES_STATUS_PINNED)
        {
            pRes = m_lstToBeFreed.GetNext(pPos);
        }
        else if (pRes->m_nDemands > 0)
        {
            pRes->m_nFlags &= ~RES_STATUS_DEMANDED_IN_OLD_TABLE;

            CExoLinkedListNode* pRemove = pPos;

            pRes = m_lstToBeFreed.GetNext(pPos);
            m_lstToBeFreed.Remove(pRemove);
        }
        else
        {
            pRes->OnResourceFreed();

            nFreed -= m_nAvailableMemory;
            FreeResourceData(pRes);
            nFreed += m_nAvailableMemory;

            pRes->m_nFlags &= ~0x114;

            CExoLinkedListNode* pRemove = pPos;

            pRes = m_lstToBeFreed.GetNext(pPos);
            m_lstToBeFreed.Remove(pRemove);
        }
    }

    return nFreed > 0;
}
// PC 0x004071A0  Xbox 0x0013F970
BOOL CExoResMan::GetKeyEntryFromTable(CExoLinkedList<CExoKeyTable>& lstTables,
                                      const CResRef& cResRef,
                                      unsigned short nType,
                                      CExoKeyTable** ppTable,
                                      CKeyTableEntry** ppEntry,
                                      unsigned long nId)
{
    CKeyTableEntry* pEntry;
    CExoKeyTable* pTable;

    CExoLinkedListNode* pPos = lstTables.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = lstTables.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if ((nId == 0 || pTable->m_nPriority == nId) && pTable != NULL &&
            !pTable->m_bExcludeFromSearches)
        {
            pEntry = pTable->FindKey(cResRef, nType);

            if (pEntry != NULL)
            {
                *ppTable = pTable;
                *ppEntry = pEntry;
                return TRUE;
            }
        }

        pTable = lstTables.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00407230  Xbox 0x0013FA00
BOOL CExoResMan::GetKeyEntry(const CResRef& cResRef, unsigned short nType,
                             CExoKeyTable** ppTable, CKeyTableEntry** ppEntry)
{
    if (GetKeyEntryFromTable(m_lstDirectories, cResRef, nType, ppTable, ppEntry,
                             0))
    {
        return TRUE;
    }

    if (GetKeyEntryFromTable(m_lstEncapsulated, cResRef, nType, ppTable,
                             ppEntry, 1))
    {
        return TRUE;
    }

    if (GetKeyEntryFromTable(m_lstResourceImages, cResRef, nType, ppTable,
                             ppEntry, 0))
    {
        return TRUE;
    }

    if (GetKeyEntryFromTable(m_lstEncapsulated, cResRef, nType, ppTable,
                             ppEntry, 2))
    {
        return TRUE;
    }

    if (GetKeyEntryFromTable(m_lstKeyTables, cResRef, nType, ppTable, ppEntry,
                             0))
    {
        return TRUE;
    }

    *ppTable = NULL;
    *ppEntry = NULL;

    return FALSE;
}
// PC 0x004072E0  Xbox 0x00140060
CExoStringList* CExoResMan::GetResOfTypeFromTable(
    CExoLinkedList<CExoKeyTable>& lstTables, unsigned short nType)
{
    CExoStringList* pList = NULL;

    CExoLinkedListNode* pPos = lstTables.GetHeadPos();

    if (pPos != NULL)
    {
        CExoKeyTable* pTable = lstTables.GetAtPos(pPos);

        while (pPos != NULL)
        {
            if (pTable != NULL && !pTable->m_bExcludeFromSearches)
            {
                if (pList != NULL)
                {
                    CExoStringList* pTableList = pTable->GetKeysOfType(nType);
                    CExoStringList* pMerged = pList->Merge(pTableList, 0, 1);

                    delete pList;
                    delete pTableList;

                    pList = pMerged;
                }
                else
                {
                    pList = pTable->GetKeysOfType(nType);
                }
            }

            pTable = lstTables.GetNext(pPos);
        }
    }

    return pList;
}
// PC 0x00407390  Xbox 0x00140110
CExoStringList* CExoResMan::GetResOfType(RESTYPE nType,
                                         BOOL bEncapsulatedOnly)
{
    CExoStringList* pList = GetResOfTypeFromTable(m_lstEncapsulated, nType);

    if (bEncapsulatedOnly)
    {
        return pList;
    }

    if (pList != NULL)
    {
        CExoStringList* pImageList =
            GetResOfTypeFromTable(m_lstResourceImages, nType);
        CExoStringList* pMerged = pList->Merge(pImageList, 0, 1);

        delete pList;
        delete pImageList;

        pList = pMerged;
    }
    else
    {
        pList = GetResOfTypeFromTable(m_lstResourceImages, nType);
    }

    if (pList != NULL)
    {
        CExoStringList* pDirectoryList =
            GetResOfTypeFromTable(m_lstDirectories, nType);
        CExoStringList* pMerged = pList->Merge(pDirectoryList, 0, 1);

        delete pList;
        delete pDirectoryList;

        pList = pMerged;
    }
    else
    {
        pList = GetResOfTypeFromTable(m_lstDirectories, nType);
    }

    if (pList != NULL)
    {
        CExoStringList* pKeyTableList =
            GetResOfTypeFromTable(m_lstKeyTables, nType);
        CExoStringList* pMerged = pList->Merge(pKeyTableList, 0, 1);

        delete pList;
        delete pKeyTableList;

        return pMerged;
    }

    return GetResOfTypeFromTable(m_lstKeyTables, nType);
}
// PC 0x004074D0  Xbox 0x00140250
CRes* CExoResMan::GetResObject(const CResRef& cResRef, RESTYPE nType)
{
    CExoKeyTable* pTable = NULL;
    CKeyTableEntry* pEntry = NULL;

    if (GetKeyEntry(cResRef, nType, &pTable, &pEntry))
    {
        if (pEntry->m_pRes != NULL)
        {
            pEntry->m_pRes->m_nRefCount++;
        }

        if (pTable->m_nTableType != 4 &&
            (pEntry->m_pRes == NULL || pEntry->m_pRes->m_nRefCount == 1))
        {
            CExoString sResRef;
            CExoString sTableType;
            CExoString sExtension;
            BOOL bReport = TRUE;

            switch (pTable->m_nTableType)
            {
            case 1:
                sTableType = "BIF";
                bReport = FALSE;
                break;
            case 2:
                CExoKeyTable* pImageTable;
                CKeyTableEntry* pImageEntry;

                if (GetKeyEntryFromTable(m_lstResourceImages, cResRef, nType,
                                         &pImageTable, &pImageEntry, 0))
                {
                    bReport = FALSE;
                }
                else
                {
                    sTableType = "DIR";
                }
                break;
            case 3:
                sTableType = "ERF";
                break;
            }

            if (bReport)
            {
                sExtension = g_pExoBase->GetResourceExtension(pEntry->m_nType);
                cResRef.CopyToString(sResRef);

#ifdef _XBOX
                pTable->m_sName.CStr();
                sTableType.CStr();
                sExtension.CStr();
                sResRef.CStr();
#else
                sResRef.CStr();
                sExtension.CStr();
                sTableType.CStr();
                pTable->m_sName.CStr();
#endif
            }
        }

        return pEntry->m_pRes;
    }

    return NULL;
}
// PC 0x00407680  Xbox 0x00140400
void CExoResMan::SetResObject(const CResRef& cResRef, RESTYPE nType,
                              CRes* pRes)
{
    CExoKeyTable* pTable;
    CKeyTableEntry* pEntry = NULL;

    if (pRes != NULL && GetKeyEntry(cResRef, nType, &pTable, &pEntry))
    {
        if (pEntry->m_pRes == NULL)
        {
            pEntry->m_pRes = pRes;
            pRes->m_pKeyEntry = pEntry;
            pEntry->m_pRes->m_nRefCount = 1;
            pEntry->m_pRes->m_nResId = pEntry->m_nResId;
        }
    }
}
// Dead code: not in the PC executable
unsigned long CExoResMan::GetResID(const CResRef& cResRef, RESTYPE nType)
{
    CExoKeyTable* pTable = NULL;
    CKeyTableEntry* pEntry = NULL;

    if (GetKeyEntry(cResRef, nType, &pTable, &pEntry))
    {
        return pEntry->m_nResId;
    }

    return 0xFFFFFFFF;
}
// PC 0x004076E0  Xbox 0x00140460
CExoKeyTable* CExoResMan::GetTable(CRes* pRes)
{
    CExoLinkedList<CExoKeyTable>* pList;

    switch (pRes->GetID() >> 30)
    {
    case 3:
        pList = &m_lstDirectories;
        break;
    case 2:
        pList = &m_lstEncapsulated;
        break;
    case 0:
        pList = &m_lstKeyTables;
        break;
    case 1:
        pList = &m_lstResourceImages;
        break;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->GetID() >> 14) & 0x3F))
        {
            return pTable;
        }

        pTable = pList->GetNext(pPos);
    }

    return NULL;
}
// PC 0x00407780  Xbox 0x00140500
int CExoResMan::GetTableCount(CRes* pRes, BOOL bCountAll)
{
    CExoKeyTable* pTable = GetTable(pRes);

    if (pTable != NULL)
    {
        return pTable->GetEntryCount(bCountAll);
    }

    return -1;
}

#ifdef _XBOX

int g_nContiguousResourceMemory;
#endif
// PC 0x004077B0  Xbox 0x00140530
BOOL CExoResMan::Malloc(CRes* pRes)
{
    while ((int)pRes->GetSize() > m_nAvailableMemory && FreeChunk())
    {
    }

    m_nAvailableMemory -= pRes->GetSize();

#ifdef _XBOX
    if (pRes->m_bAllocPrefix)
    {
        if (pRes->m_pKeyEntry->m_nType == RESTYPE_MDX)
        {
            pRes->m_pResource = D3D_AllocContiguousMemory(pRes->m_nSize + 6, 128);
            g_nContiguousResourceMemory += pRes->GetSize() + 6;
        }
        else
        {
            pRes->m_pResource = new char[pRes->m_nSize + 6];
        }
        pRes->m_pResource = (char*)pRes->m_pResource + 6;
    }
    else if (pRes->m_bAllocSuffix)
    {
        if (pRes->m_pKeyEntry->m_nType == RESTYPE_TPC)
        {
            pRes->m_pResource = D3D_AllocContiguousMemory(pRes->m_nSize + 10, 128);
            g_nContiguousResourceMemory += pRes->GetSize() + 10;
        }
        else
        {
            pRes->m_pResource = new char[pRes->m_nSize + 10];
        }
    }
#else
    if (pRes->m_bAllocPrefix)
    {
        pRes->m_pResource = new char[pRes->m_nSize + 6] + 6;
    }
    else if (pRes->m_bAllocSuffix)
    {
        pRes->m_pResource = new char[pRes->m_nSize + 10];
    }
#endif
    else
    {
        pRes->m_pResource = new char[pRes->m_nSize];
    }

    if (pRes->m_pResource == NULL)
    {
        m_nAvailableMemory += pRes->GetSize();
        return FALSE;
    }

    return TRUE;
}
// PC 0x00407830  Xbox 0x00140620
BOOL CExoResMan::RemoveKeyTable(const CExoString& sFileName, unsigned long nType)
{
    CExoLinkedList<CExoKeyTable>* pList;

    switch (nType)
    {
    case 1:
        pList = &m_lstKeyTables;
        break;
    case 2:
        pList = &m_lstDirectories;
        break;
    case 3:
        pList = &m_lstEncapsulated;
        break;
    case 4:
        pList = &m_lstResourceImages;
        break;
    default:
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL && pTable->m_sName == sFileName)
        {
            pTable->DestroyTable();
            pList->Remove(pPos);
            delete pTable;

            return TRUE;
        }

        pTable = pList->GetNext(pPos);
    }

    return FALSE;
}
// PC 0x004078F0  Xbox 0x00141830
BOOL CExoResMan::ServiceFromDirectory(CRes* pRes, BOOL bAsync)
{
    CExoString sFullPath;
    CExoString sResRef;

    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        return FALSE;
    }

    if (pRes->m_pKeyEntry == NULL)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstDirectories.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstDirectories.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & CExoKeyTable::TABLE_ID_MASK) ==
                ((pRes->m_nResId >> CRes::RESID_TABLE_SHIFT) & CRes::RESID_TABLE_MASK))
        {
            pRes->m_pKeyEntry->m_resRef.CopyToString(sResRef);
            sFullPath = pTable->m_sName + "\\" + sResRef;

            if (pTable->m_sName == "REBOOTDATA:")
            {
#ifdef _XBOX
                if (!VerifySignatureFile(sFullPath, pRes->m_pKeyEntry->m_nType,
                                         0, 0))
                {
                    return FALSE;
                }
#endif

#ifdef _DEBUG
                EXOLOG("Loading %s from the reboot directory\n", sFullPath.CStr());
#endif
            }

            CExoFile* pFile =
                new CExoFile(sFullPath, pRes->m_pKeyEntry->m_nType, "rb");

            if (pFile == NULL)
            {
                return FALSE;
            }

            if (!pFile->FileOpened())
            {
                delete pFile;
                return FALSE;
            }

            unsigned long nSize = pFile->GetSize();

            pRes->m_nSize = nSize;

            if (nSize == 0)
            {
                delete pFile;
                return FALSE;
            }

            if (!Malloc(pRes))
            {
                delete pFile;
                return FALSE;
            }

            if (bAsync)
            {
                m_pCurrentAsyncFile = pFile;
                pFile->ReadAsync(pRes->m_pResource, nSize, 1);
                return TRUE;
            }

            pFile->Read(pRes->m_pResource, nSize, 1);
            delete pFile;

            BOOL bServiced = pRes->OnResourceServiced();

            pRes->m_nFlags = (pRes->m_nFlags & ~CRes::FLAG_SERVICED) | (bServiced ? CRes::FLAG_SERVICED : 0);

            return bServiced;
        }
        pTable = m_lstDirectories.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00407BD0  Xbox 0x001406F0
BOOL CExoResMan::ServiceFromEncapsulated(CRes* pRes, BOOL bAsync)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstEncapsulated.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstEncapsulated.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->GetID() >> 14) & 0x3F))
        {
            if (bAsync)
            {
                pTable->m_pExoPackedFile[0]->AddAsyncRefCount();

                unsigned long nSize =
                    pTable->m_pExoPackedFile[0]->GetResourceSize(pRes->m_nResId &
                                                                 0x3FFF);

                pRes->m_nSize = nSize;

                if (!Malloc(pRes))
                {
                    pTable->m_pExoPackedFile[0]->DeleteAsyncRefCount();
                    return FALSE;
                }

                m_pCurrentAsyncFile = pTable->m_pExoPackedFile[0]->GetAsyncFile();
                pTable->m_pExoPackedFile[0]->ReadResourceAsync(
                    pRes->GetID(), pRes->m_pResource, nSize, 0);
                return TRUE;
            }

            pTable->m_pExoPackedFile[0]->AddRefCount();

            unsigned long nSize = pTable->m_pExoPackedFile[0]->GetResourceSize(
                pRes->m_nResId & 0x3FFF);

            pRes->m_nSize = nSize;

            if (!Malloc(pRes))
            {
                pTable->m_pExoPackedFile[0]->DeleteRefCount();
                return FALSE;
            }

            if (pTable->m_pExoPackedFile[0]->ReadResource(
                    pRes->m_nResId, pRes->m_pResource, nSize, 0) != nSize)
            {
                pTable->m_pExoPackedFile[0]->DeleteRefCount();
                return FALSE;
            }

            pTable->m_pExoPackedFile[0]->DeleteRefCount();

            BOOL bServiced = pRes->OnResourceServiced();

            pRes->m_nFlags = (pRes->m_nFlags & ~CRes::FLAG_SERVICED) | (bServiced ? CRes::FLAG_SERVICED : 0);

            return bServiced;
        }

        pTable = m_lstEncapsulated.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00407D50  Xbox 0x00140860
BOOL CExoResMan::ServiceFromImage(CRes* pRes, BOOL bAsync)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & 0x4)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstResourceImages.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstResourceImages.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->GetID() >> 14) & 0x3F))
        {
            unsigned long nIndex = pRes->GetID() & 0x3FFF;

            pRes->m_nSize = pTable->m_pExoPackedFile[0]->GetResourceSize(nIndex);
            pRes->m_pResource =
                ((CExoResourceImageFile*)pTable->m_pExoPackedFile[0])
                    ->GetResource(nIndex);
            pRes->m_nFlags |= 0x4;

            return pRes->OnResourceServiced();
        }

        pTable = m_lstResourceImages.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00407E00  Xbox 0x00140910
BOOL CExoResMan::ServiceFromResFile(CRes* pRes, BOOL bAsync)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_nFlags & CRes::FLAG_SERVICED)
    {
        return FALSE;
    }

    unsigned long nFile = (pRes->GetID() >> 20) & 0x3FF;

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstKeyTables.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstKeyTables.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->GetID() >> 14) & 0x3F))
        {
            if (bAsync)
            {
                pTable->m_pExoPackedFile[nFile]->AddAsyncRefCount();

                unsigned long nSize =
                    pTable->m_pExoPackedFile[nFile]->GetResourceSize(
                        pRes->m_nResId & 0x3FFF);

                pRes->m_nSize = nSize;

                if (!Malloc(pRes))
                {
                    pTable->m_pExoPackedFile[nFile]->DeleteAsyncRefCount();
                    return FALSE;
                }

                m_pCurrentAsyncFile =
                    pTable->m_pExoPackedFile[nFile]->GetAsyncFile();
                pTable->m_pExoPackedFile[nFile]->ReadResourceAsync(
                    pRes->GetID(), pRes->m_pResource, nSize, 0);
                return TRUE;
            }

            pTable->m_pExoPackedFile[nFile]->AddRefCount();

            unsigned long nSize =
                pTable->m_pExoPackedFile[nFile]->GetResourceSize(pRes->m_nResId &
                                                                 0x3FFF);

            pRes->m_nSize = nSize;

            if (!Malloc(pRes))
            {
                pTable->m_pExoPackedFile[nFile]->DeleteRefCount();
                return FALSE;
            }

            if (pTable->m_pExoPackedFile[nFile]->ReadResource(
                    pRes->m_nResId, pRes->m_pResource, nSize, 0) != nSize)
            {
                pTable->m_pExoPackedFile[nFile]->DeleteRefCount();
                return FALSE;
            }

            pTable->m_pExoPackedFile[nFile]->DeleteRefCount();

            BOOL bServiced = pRes->OnResourceServiced();

            if (bServiced)
            {

                pRes->m_pKeyEntry->m_resRef.GetResRefStr();
#ifdef _XBOX
                pTable->m_pExoPackedFile[nFile]->m_sFileName.CStr();
                g_pExoBase->GetResourceExtension(pRes->m_pKeyEntry->m_nType)
                    .CStr();
#else
                g_pExoBase->GetResourceExtension(pRes->m_pKeyEntry->m_nType)
                    .CStr();
                pTable->m_pExoPackedFile[nFile]->m_sFileName.CStr();
#endif
                pRes->m_pKeyEntry->m_resRef.GetResRefStr();
            }

            pRes->m_nFlags = (pRes->m_nFlags & ~CRes::FLAG_SERVICED) | (bServiced ? CRes::FLAG_SERVICED : 0);

            return bServiced;
        }

        pTable = m_lstKeyTables.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00407FE0  Xbox 0x00140AF0
BOOL CExoResMan::UpdateKeyTable(const CExoString& sFileName, unsigned long nType)
{
    CExoLinkedList<CExoKeyTable>* pList;

    switch (nType)
    {
    case 1:
        pList = &m_lstKeyTables;
        break;
    case 2:
        pList = &m_lstDirectories;
        break;
    case 3:
        pList = &m_lstEncapsulated;
        break;
    case 4:
        pList = &m_lstResourceImages;
        break;
    default:
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = pList->GetHeadPos();

    if (pPos != NULL)
    {
        pTable = pList->GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL && sFileName.CompareNoCase(pTable->m_sName))
        {
            pTable->RebuildTable();
            return TRUE;
        }

        pTable = pList->GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00408080  Xbox 0x00140B90
BOOL CExoResMan::ServiceFromDirectoryRaw(CRes* pRes, int nSize, char* pBuffer)
{
    CExoString sFullPath;
    CExoString sResRef;

    if (pRes == NULL)
    {
        return FALSE;
    }

    if (pRes->m_pKeyEntry == NULL)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstDirectories.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstDirectories.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->m_nResId >> 14) & 0x3F))
        {
            pRes->m_pKeyEntry->m_resRef.CopyToString(sResRef);
            sFullPath = pTable->m_sName + "\\" + sResRef;

            CExoFile* pFile =
                new CExoFile(sFullPath, pRes->m_pKeyEntry->m_nType, "rb");

            if (pFile == NULL)
            {
                return FALSE;
            }

            if (!pFile->FileOpened())
            {
                delete pFile;
                return FALSE;
            }

            pRes->m_nSize = nSize;
            pFile->Read(pBuffer, nSize, 1);
            delete pFile;

            return TRUE;
        }

        pTable = m_lstDirectories.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00405F70  Xbox 0x0013DE70
void CResRef::CopyToString(CExoString& sString) const
{
    char szResRef[17];

    memcpy(szResRef, m_resRef, 16);
    szResRef[16] = 0;
    sString = szResRef;
}
// PC 0x00405FB0  Xbox 0x0013DEB0
void CResRef::CopyToString(char* pString) const
{
    memcpy(pString, m_resRef, 16);
    pString[16] = 0;
}
// PC 0x00405FE0  Xbox 0x0013DEE0
char* CResRef::GetResRefStr() const
{
    s_nCurBufferIndex = (s_nCurBufferIndex + 1) % 4;
    memcpy(RETURN_BUFFERS[s_nCurBufferIndex], m_resRef, 16);
    RETURN_BUFFERS[s_nCurBufferIndex][16] = 0;
    return RETURN_BUFFERS[s_nCurBufferIndex];
}
// PC 0x00406030  Xbox 0x0013DF30
BOOL CResRef::IsValid() const
{
    return m_resRef[0] != 0;
}
// PC 0x00406040  Xbox 0x0013DF40
unsigned char CResRef::GetLength() const
{
    unsigned char nLength = 0;
    while (nLength < 16 && m_resRef[nLength])
    {
        nLength++;
    }
    return nLength;
}
// PC 0x00406060  Xbox 0x0013DF60
BOOL CResRef::operator!=(char* pString) const
{
    for (unsigned int i = 0; i < 16; ++i)
    {
        int nChar = tolower((signed char)pString[i]);
        if (nChar != tolower(m_resRef[i]))
        {
            return TRUE;
        }
        if (!nChar)
        {
            break;
        }
    }
    return FALSE;
}
// PC 0x004060B0  Xbox 0x0013DFB0
BOOL CResRef::operator==(const CResRef& other) const
{
    return memcmp(other.m_resRef, m_resRef, 16) == 0;
}
// PC 0x004060D0  Xbox 0x0013DFD0
BOOL CResRef::operator==(char* pString) const
{
    for (unsigned int i = 0; i < 16; ++i)
    {
        int nChar = tolower((signed char)pString[i]);
        if (nChar != tolower(m_resRef[i]))
        {
            return FALSE;
        }
        if (!nChar)
        {
            break;
        }
    }
    return TRUE;
}
// PC 0x00406120  Xbox 0x0013E020
CResRef CResRef::operator=(const CResRef& other)
{
    for (unsigned int i = 0; i < 16; ++i)
    {
        m_resRef[i] = (unsigned char)tolower(other.m_resRef[i]);
    }
    return *this;
}
// PC 0x00406170  Xbox 0x0013E070
CResRef CResRef::operator=(unsigned char* pResRef)
{
    memcpy(m_resRef, pResRef, 16);
    for (unsigned int i = 0; i < 16; ++i)
    {
        if (!m_resRef[i])
        {
            memset(m_resRef + i + 1, 0, 15 - i);
            break;
        }
        m_resRef[i] = (unsigned char)tolower(m_resRef[i]);
    }
    return *this;
}
// PC 0x004061F0  Xbox 0x0013E0F0
CResRef CResRef::operator=(const CExoString& sString)
{
    unsigned int nLength = sString.GetLength();

    for (unsigned int i = 0; i < 16; ++i)
    {
        m_resRef[i] = 0;
    }

    if (nLength > 0)
    {
        const char* pString = sString.CStr();

        memcpy(m_resRef, pString, nLength > 16 ? 16 : nLength);

        for (unsigned int i = 0; i < (nLength > 16 ? 16 : nLength); ++i)
        {
            m_resRef[i] = (unsigned char)tolower(m_resRef[i]);
        }
    }

    return *this;
}
// PC 0x00406290  Xbox 0x0013E190
CResRef CResRef::operator=(char* pString)
{
    for (unsigned int i = 0; i < 16; ++i)
    {
        m_resRef[i] = 0;
    }
    if (pString)
    {
        EXOXBOXASSERT(strlen(pString) <= 16);
        for (unsigned int i = 0; i < 16; ++i)
        {
            if (!pString[i])
            {
                break;
            }
            m_resRef[i] = (unsigned char)tolower((signed char)pString[i]);
        }
    }
    return *this;
}
// PC 0x00406300  Xbox 0x0013E210
CResRef CResRef::operator+=(const CExoString& sString)
{
    CExoString sTemp;
    char szResRef[17];

    memcpy(szResRef, m_resRef, 16);
    szResRef[16] = 0;
    sTemp = szResRef;
    sTemp = sTemp + sString;
    sTemp = sTemp.LowerCase();

    for (unsigned int i = 0; i < 16; ++i)
    {
        m_resRef[i] = 0;
    }
    if (sTemp.GetLength() > 0)
    {
        memcpy(m_resRef, sTemp.CStr(),
               sTemp.GetLength() > sizeof(m_resRef) ? sizeof(m_resRef)
                                                    : sTemp.GetLength());
    }
    return *this;
}
// PC 0x00406460  Xbox 0x0013E370
CRes::CRes()
{
    m_nDemands = 0;
    m_nResId = 0xFFFFFFFF;
    m_nRequestCount = 0;
    m_nSize = 0;
    m_pResource = NULL;
    m_pKeyEntry = NULL;
    m_nRefCount = 0;
    m_bAllocPrefix = FALSE;
    m_bAllocSuffix = FALSE;
    m_nFlags = 0;
}
// PC 0x004064A0
void* CRes::GetData()
{
    return m_pResource;
}
// PC 0x00644760  Xbox 0x0001C8A0
int CRes::GetSize()
{
    return m_nSize;
}
// PC 0x004064B0  Xbox 0x0013E3A0
int CRes::GetDemands()
{
    return m_nDemands;
}
// Dead code: not in the PC executable
int CRes::GetRequests()
{
    return m_nRequestCount;
}
// Dead code: not in the PC executable
unsigned long CRes::GetID()
{
    return m_nResId;
}
// PC 0x004064C0  Xbox 0x0013E3B0
void CRes::GetResRef(CResRef& cResRef, unsigned short& nType)
{
    cResRef = m_pKeyEntry->m_resRef;
    nType = m_pKeyEntry->m_nType;
}
// PC 0x004064F0  Xbox 0x0013E3E0
void CExoResMan::AddResourceImageFilesAsync(const CExoString& sModuleName,
                                            BOOL bIsModule, BOOL bFromCurrentGame)
{
    while (m_nAsyncState == CExoResMan::ASYNC_LOAD_REQUESTED)
    {
    }

    m_csAsync.EnterCriticalSection();

    m_sAsyncModuleName = sModuleName;
    m_bAsyncIsModule = bIsModule;
    m_bAsyncFromCurrentGame = bFromCurrentGame;
    m_nAsyncState = CExoResMan::ASYNC_LOAD_REQUESTED;
    m_nAsyncLoadedFlags = 0;

    ResumeThread(m_hAsyncThread);

    m_csAsync.LeaveCriticalSection();
}
// PC 0x00406540  Xbox 0x0013E430
void CExoResMan::FreeResourceData(CRes* pRes)
{
    if (pRes != NULL)
    {
        if (pRes->m_pResource != NULL)
        {
            if ((pRes->GetID() & 0xC0000000) != 0x40000000)
            {
#ifdef _XBOX
                if (pRes->m_bAllocPrefix)
                {
                    if (pRes->m_pKeyEntry->m_nType == RESTYPE_MDX)
                    {
                        g_nContiguousResourceMemory -= pRes->GetSize() + 6;
                        D3D_FreeContiguousMemory((char*)pRes->m_pResource - 6);
                    }
                    else
                    {
                        delete[] ((char*)pRes->m_pResource - 6);
                    }
                }
                else
                {
                    if (pRes->m_pKeyEntry->m_nType == RESTYPE_TPC)
                    {
                        g_nContiguousResourceMemory -= pRes->GetSize() + 10;
                        D3D_FreeContiguousMemory(pRes->m_pResource);
                    }
                    else
                    {
                        delete[] (char*)pRes->m_pResource;
                    }
                }
#else
                if (pRes->m_bAllocPrefix)
                {
                    delete[] ((char*)pRes->m_pResource - 6);
                }
                else
                {
                    delete[] (char*)pRes->m_pResource;
                }
#endif
                m_nAvailableMemory += pRes->GetSize();
            }

            pRes->m_nSize = 0;
            pRes->m_pResource = NULL;
        }
    }
}
// PC 0x004065A0  Xbox 0x0013E4E0
void CExoResMan::GetResRefFromFile(CResRef& cResRef,
                                   const CExoString& sFileName)
{
    int nDot = sFileName.Find('.');

    if (nDot <= 0)
    {
        cResRef = "";
    }
    else
    {
        if (nDot > 16)
        {
            nDot = 16;
        }

        cResRef = sFileName.SubString(0, nDot);
    }
}
// PC 0x00406650  Xbox 0x0013E590
unsigned short CExoResMan::GetResTypeFromFile(const CExoString& sFileName)
{
    CExoString sExtension;

    int nDot = sFileName.Find('.');

    if (nDot < 0)
    {
        return 0xFFFF;
    }

    sExtension = sFileName.SubString(nDot + 1, 3);

    return g_pExoBase->GetResTypeFromExtension(sExtension);
}
// PC 0x00406720  Xbox 0x0013E660
BOOL CExoResMan::GetIsStaticType(RESTYPE nType)
{
    switch (nType)
    {
    case RESTYPE_NSS:
    case RESTYPE_NCS:
    case RESTYPE_ARE:
    case RESTYPE_UTI:
    case RESTYPE_UTC:
    case RESTYPE_DLG:
    case RESTYPE_ITP:
    case RESTYPE_UTT:
    case RESTYPE_UTS:
    case RESTYPE_UTE:
    case RESTYPE_UTD:
    case RESTYPE_UTP:
    case RESTYPE_GIC:
    case RESTYPE_UTM:
    case RESTYPE_JRL:
    case RESTYPE_UTW:
    case 3003:
        return TRUE;
    }

    return FALSE;
}
// Dead code: not in the PC executable
unsigned long CExoResMan::GetTotalPhysicalMemory()
{
    return m_nTotalPhysicalMemory;
}
// PC 0x004067B0  Xbox 0x0013E6F0
BOOL CExoResMan::GetFreeDiskSpace(const CExoString& sPath,
                                  unsigned __int64* pnFreeBytes)
{
    CExoString sFullPath;
    ULARGE_INTEGER nFreeBytesAvailable;
    ULARGE_INTEGER nTotalFreeBytes;
    ULARGE_INTEGER nTotalBytes;

    sFullPath = g_pExoBase->m_pcExoAliasList->ResolveFileName(sPath, RESTYPE_INVALID);

    if (sFullPath.GetLength() == 0)
    {
        return FALSE;
    }

    BOOL bResult;

#ifdef _XBOX
    bResult = GetDiskFreeSpaceExA(sFullPath.CStr(), &nFreeBytesAvailable,
                                  &nTotalBytes, &nTotalFreeBytes);
    GetLastError();
    if (bResult)
    {
        *pnFreeBytes = nFreeBytesAvailable.QuadPart;
    }
#else
    if (GetProcAddress(GetModuleHandleA("kernel32.dll"),
                       "GetDiskFreeSpaceExA") != NULL)
    {
        GetDiskFreeSpaceExA(sFullPath.CStr(), &nFreeBytesAvailable,
                            &nTotalBytes, &nTotalFreeBytes);
        bResult = TRUE;
        *pnFreeBytes = nFreeBytesAvailable.QuadPart;
    }
    else
    {
        bResult = FALSE;
    }
#endif

    return bResult;
}
// PC 0x004068C0  Xbox 0x0013E7F0
BOOL CExoResMan::CreateDirectory2(const CExoString& sPath)
{
    CExoString sFullPath;

    sFullPath = g_pExoBase->m_pcExoAliasList->ResolveFileName(sPath, RESTYPE_INVALID);

    if (sFullPath.GetLength() == 0)
    {
        return FALSE;
    }

    return CreateDirectoryA(sFullPath.CStr(), NULL);
}
// PC 0x00406990  Xbox 0x0013E8C0
BOOL CExoResMan::FileCopy(const CExoString& sSource, const CExoString& sDest,
                          unsigned short nSourceType, unsigned short nDestType)
{
    if (sSource == sDest)
    {
        return FALSE;
    }

    if (nDestType == 0xFFFF)
    {
        nDestType = nSourceType;
    }

    CExoFile fSource(sSource, nSourceType, "rb");
    CExoFile fDest(sDest, nDestType, "wb");

    if (fSource.FileOpened() && fDest.FileOpened())
    {
        char* pBuffer = new char[fSource.GetSize()];

        fSource.Read(pBuffer, fSource.GetSize(), 1);
        fDest.Write(pBuffer, fSource.GetSize(), 1);
        fDest.Flush();

        delete[] pBuffer;

        return TRUE;
    }

    return FALSE;
}
// PC 0x00406B20  Xbox 0x0013EA60
BOOL CExoResMan::RemoveFile(const CExoString& sFileName, RESTYPE nType)
{
    CExoString sFullPath;
    struct stat stStatus;

    sFullPath = g_pExoBase->m_pcExoAliasList->ResolveFileName(sFileName, nType);

    if (sFullPath.GetLength() == 0)
    {
        return FALSE;
    }
#ifdef _XBOX
    return DeleteFile(sFullPath.CStr()) != 0;
#else
    if (stat(sFullPath.CStr(), &stStatus) == -1)
    {
        return FALSE;
    }
    if (stStatus.st_mode & _S_IFDIR)
    {
        return FALSE;
    }
    chmod(sFullPath.CStr(), _S_IWRITE);
    return remove(sFullPath.CStr()) != -1;
#endif
}

#ifdef _XBOX

#define RESTYPE_SIG 3010
#define SIGNATURE_SIZE 20
#include "appmanager.h"
#include "clientexoapp.h"
#include "aurora.h"
#include "aurgui.h"

void AurFlushPostedStrings();
// Xbox 0x0013EB30
void CExoResMan::ReportMissingFile(const CExoString& sFileName,
                                   unsigned short nType, BOOL bFatal)
{
    bool bReport =
        bFatal || nType == 9998 || nType == 3002 ||
        (nType == 9999 ? sFileName.Right(6).CompareNoCase("chitin")
                       : nType == 9997 ? sFileName.Right(7).CompareNoCase("players")
                                       : 0);

    if (bReport)
    {
        bool bOptional = sFileName.Right(5).CompareNoCase("legal") ||
                         sFileName.Left(4).CompareNoCase("live");

        if (!bOptional)
        {
            if (g_pAuroraInterface == NULL)
            {
                g_pAppManager->GetClientExoApp()->SetMissingFilePending(TRUE);
            }
            else
            {
                g_pAppManager->GetClientExoApp()->ShutDownLegalScreen();
                AurGUIStartLayer();
                AurGUISetupViewport(0, 0, 640, 480, Vector(0.0f, 0.0f, 0.0f),
                                    false, 1.0f);
                CAurGUIImageInternal* pImage = NewCAurGUIImage("lbl_warning");
                AurMakeCurrent();
                pImage->Draw(0, 0, 640, 480, 0, 0.0f,
                             Vector(-1.0f, -1.0f, -1.0f), 1.0f);
                AurGUICloseViewport();
                AurGUIStopLayer();

                AurFlushPostedStrings();

                for (;;)
                {
                }
            }
        }
    }
}
#endif

#ifdef _XBOX

#define SIGNATURE_BUFFER_SIZE 0x10000
// Xbox 0x0013ED90
BOOL CExoResMan::CreateSignatureFile(const CExoString& sFileName,
                                     unsigned short nType, unsigned long nSize,
                                     unsigned char* pSignature,
                                     unsigned long nFlags)
{
    unsigned long nTotalRead = 0;
    memset(pSignature, 0, SIGNATURE_SIZE);
    BOOL bResult = FALSE;
    unsigned char* pBuffer = NULL;

    CExoFile* pFile = new CExoFile(sFileName, nType, "rb");
    if (pFile != NULL)
    {
        if (pFile->FileOpened())
        {
            if (nSize == 0)
            {
                nSize = pFile->GetSize();
            }
            pBuffer = new unsigned char[SIGNATURE_BUFFER_SIZE];
            memset(pBuffer, 0, SIGNATURE_BUFFER_SIZE);
            if (pBuffer != NULL)
            {
                HANDLE hSignature = XCalculateSignatureBegin(nFlags);
                if (hSignature != INVALID_HANDLE_VALUE)
                {
                    do
                    {
                        unsigned long nChunk = nSize - nTotalRead;
                        if (nChunk > SIGNATURE_BUFFER_SIZE)
                        {
                            nChunk = SIGNATURE_BUFFER_SIZE;
                        }
                        unsigned long nRead = pFile->Read(pBuffer, nChunk, 1);
                        nTotalRead += nRead;
                        if (nRead == 0)
                        {
                            break;
                        }
                        if (XCalculateSignatureUpdate(hSignature, pBuffer, nRead) == ERROR_SUCCESS)
                        {
                            bResult = TRUE;
                        }
                    } while (nTotalRead < nSize);

                    if (!bResult || XCalculateSignatureEnd(hSignature, pSignature) != ERROR_SUCCESS)
                    {
                        bResult = FALSE;
                    }
                }
            }
        }
        delete pFile;
        if (pBuffer != NULL)
        {
            delete[] pBuffer;
        }
    }
    return bResult;
}
// Xbox 0x0013EF30
BOOL CExoResMan::VerifySignatureFile(const CExoString& sFileName,
                                     const unsigned char* pSignature)
{
    unsigned char aSignature[SIGNATURE_SIZE];

    g_pExoBase->m_pcExoAliasList->ResolveFileName(sFileName, RESTYPE_SIG).CStr();
    CExoFile* pFile = new CExoFile(sFileName, RESTYPE_SIG, "rb+");
    if (pFile != NULL)
    {
        if (pFile->GetSize() != SIGNATURE_SIZE)
        {
            delete pFile;
            return FALSE;
        }
        if (pFile->Read(aSignature, SIGNATURE_SIZE, 1) == SIGNATURE_SIZE)
        {
            delete pFile;
            return strncmp((char*)aSignature, (char*)pSignature, SIGNATURE_SIZE) == 0;
        }
        delete pFile;
        return FALSE;
    }
    return FALSE;
}
// Xbox 0x0013F080
void CExoResMan::WriteSignatureFile(const CExoString& sFileName,
                                    const unsigned char* pSignature)
{
    CExoFile* pFile = new CExoFile(sFileName, RESTYPE_SIG, "wb+");
    if (pFile != NULL)
    {
        pFile->Write(pSignature, SIGNATURE_SIZE, 1);
        delete pFile;
    }
}
// PC 0x00406C70  Xbox 0x0013F140
CExoString CExoResMan::CacheResource(const CExoString& sFileName,
                                     unsigned short nType, int& nResult)
{
    CExoString sResult(sFileName);
    CExoString sCacheName("CACHE:");
    CExoString sSource =
        g_pExoBase->m_pcExoAliasList->ResolveFileName(sFileName, nType);
    CExoString sDest;
    CExoString sDirectory;
    BOOL bCached = FALSE;

    nResult = 0;

    int nColon = sFileName.Find(":");
    if (nColon == -1)
    {
        sCacheName = sCacheName + sFileName;
    }
    else
    {
        sCacheName =
            sCacheName + sFileName.Right(sFileName.GetLength() - nColon - 1);
    }

    CreateDirectory2("CACHE:");

    int nSlash = sCacheName.Find("\\");
    if (nSlash != -1)
    {
        sDirectory = sCacheName.Left(nSlash);
        CreateDirectory2(sDirectory);
    }

    sDest = g_pExoBase->m_pcExoAliasList->ResolveFileName(sCacheName, nType);

    if (!CopyFile(sSource.CStr(), sDest.CStr(), TRUE))
    {
        if (GetLastError() == ERROR_ALREADY_EXISTS)
        {
            HANDLE hSource = CreateFile(sSource.CStr(), GENERIC_READ,
                                        FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                                        FILE_ATTRIBUTE_NORMAL, NULL);
            HANDLE hDest = CreateFile(sDest.CStr(), GENERIC_READ,
                                      FILE_SHARE_DELETE, NULL, OPEN_EXISTING,
                                      FILE_ATTRIBUTE_NORMAL, NULL);
            unsigned long nSourceSize = GetFileSize(hSource, NULL);
            unsigned long nDestSize = GetFileSize(hDest, NULL);
            CloseHandle(hSource);
            CloseHandle(hDest);

            if (nSourceSize != nDestSize)
            {
                SetFileAttributes(sDest.CStr(), FILE_ATTRIBUTE_NORMAL);
                if (!CopyFile(sSource.CStr(), sDest.CStr(), FALSE))
                {
                    return sResult;
                }
                nResult = 1;
            }

            sResult = sCacheName;
            bCached = TRUE;
        }
    }
    else
    {
        sResult = sCacheName;
        nResult = 1;
        bCached = TRUE;
    }

    if (nResult)
    {
        SetFileAttributes(sDest.CStr(), FILE_ATTRIBUTE_NORMAL);
    }

    if (!bCached)
    {
        AurPostString("!!!WARNING!!! ATTEMPT TO CACHE FILE FAILED!!!", 5, 5,
                      60.0f);
        AurPostString(sDest.CStr(), 5, 7, 60.0f);
        AurPostString("!!!WARNING!!! CACHE MAY CONTAIN INVALID FILES!!!", 5, 10,
                      60.0f);
        AurPostString("!!!WARNING!!! PROGRAM MAY NOT BEHAVE AS EXPECTED!!!", 5,
                      15, 60.0f);
    }

    return sResult;
}
#endif

#ifndef _XBOX
BOOL CExoResMan::CreateSignatureFile(const CExoString& sFileName,  // PC 0x00406C60  Xbox 0x00141220
                                     unsigned short nType, unsigned long nSize,
                                     unsigned long nFlags)
{
    return TRUE;
}
#endif
// Dead code: not in the PC executable
// Xbox 0x0013FAB0
int CExoResMan::GetResourcesInMemory(int* pnResources, int* pnKeys,
                                     int* pnServicedSize, int* pnImageSize,
                                     int* pnModelSize, int* pnModelDataSize,
                                     int* pnTextureSize, int* pnWaveSize)
{
    CResRef cResRef;
    CExoKeyTable* pImageTable;
    CKeyTableEntry* pImageEntry;
    int nTotal = 0;

    *pnResources = 0;
    *pnKeys = 0;
    *pnServicedSize = 0;
    *pnImageSize = 0;
    *pnWaveSize = 0;
    *pnTextureSize = 0;
    *pnModelDataSize = 0;
    *pnModelSize = 0;

    CExoLinkedListNode* pPos = m_lstResourceImages.GetHeadPos();
    if (pPos != NULL)
    {
        CExoKeyTable* pTable = m_lstResourceImages.GetAtPos(pPos);
        while (pPos != NULL)
        {
            if (pTable != NULL && !pTable->m_bExcludeFromSearches)
            {
                *pnImageSize += pTable->m_pExoPackedFile[0]->m_nFileSize;
                for (unsigned long i = 0; i < pTable->m_nTableEntries; i++)
                {
                    CKeyTableEntry* pEntry = &pTable->m_pEntries[i];
                    if (pEntry == NULL)
                    {
                        continue;
                    }

                    (*pnKeys)++;
                    if (pEntry->m_nResId == 0xFFFFFFFF)
                    {
                        continue;
                    }

                    int nSize = pTable->m_pExoPackedFile[0]->GetResourceSize(
                        pEntry->m_nResId);
                    (*pnResources)++;
                    nTotal += nSize;
                    switch (pEntry->m_nType)
                    {
                    case RESTYPE_MDL:
                        *pnModelSize += nSize;
                        break;
                    case RESTYPE_MDX:
                        *pnModelDataSize += nSize;
                        break;
                    case RESTYPE_TPC:
                        *pnTextureSize += nSize;
                        break;
                    case RESTYPE_WAV:
                        *pnWaveSize += nSize;
                        break;
                    }
                }
            }
            pTable = m_lstResourceImages.GetNext(pPos);
        }
    }

    pPos = m_lstDirectories.GetHeadPos();
    if (pPos != NULL)
    {
        CExoKeyTable* pTable = m_lstDirectories.GetAtPos(pPos);
        while (pPos != NULL)
        {
            if (pTable != NULL && !pTable->m_bExcludeFromSearches)
            {
                for (unsigned long i = 0; i < pTable->m_nTableEntries; i++)
                {
                    CKeyTableEntry* pEntry = &pTable->m_pEntries[i];
                    if (pEntry == NULL)
                    {
                        continue;
                    }

                    (*pnKeys)++;
                    CRes* pRes = pEntry->m_pRes;
                    if (pRes == NULL || !(pRes->m_nFlags & CRes::FLAG_SERVICED))
                    {
                        continue;
                    }

                    pImageEntry = NULL;
                    cResRef = pEntry->m_resRef;
                    GetKeyEntryFromTable(m_lstResourceImages, cResRef,
                                         pEntry->m_nType, &pImageTable,
                                         &pImageEntry, 0);
                    if (pImageEntry != NULL)
                    {
                        int nImageSize =
                            pImageTable->m_pExoPackedFile[0]->GetResourceSize(
                                pImageEntry->m_nResId);
                        nTotal -= nImageSize;
                        (*pnResources)--;
                        switch (pImageEntry->m_nType)
                        {
                        case RESTYPE_MDL:
                            *pnModelSize -= nImageSize;
                            break;
                        case RESTYPE_MDX:
                            *pnModelDataSize -= nImageSize;
                            break;
                        case RESTYPE_TPC:
                            *pnTextureSize -= nImageSize;
                            break;
                        case RESTYPE_WAV:
                            *pnWaveSize -= nImageSize;
                            break;
                        }
                    }

                    int nSize = pRes->GetSize();
                    *pnServicedSize += nSize;
                    nTotal += nSize;
                    (*pnResources)++;
                    switch (pEntry->m_nType)
                    {
                    case RESTYPE_MDL:
                        *pnModelSize += nSize;
                        break;
                    case RESTYPE_MDX:
                        *pnModelDataSize += nSize;
                        break;
                    case RESTYPE_TPC:
                        *pnTextureSize += nSize;
                        break;
                    case RESTYPE_WAV:
                        *pnWaveSize += nSize;
                        break;
                    }
                }
            }
            pTable = m_lstDirectories.GetNext(pPos);
        }
    }

    pPos = m_lstEncapsulated.GetHeadPos();
    if (pPos != NULL)
    {
        CExoKeyTable* pTable = m_lstEncapsulated.GetAtPos(pPos);
        while (pPos != NULL)
        {
            if (pTable != NULL && !pTable->m_bExcludeFromSearches)
            {
                for (unsigned long i = 0; i < pTable->m_nTableEntries; i++)
                {
                    CKeyTableEntry* pEntry = &pTable->m_pEntries[i];
                    if (pEntry == NULL)
                    {
                        continue;
                    }

                    (*pnKeys)++;
                    CRes* pRes = pEntry->m_pRes;
                    if (pRes == NULL || !(pRes->m_nFlags & CRes::FLAG_SERVICED))
                    {
                        continue;
                    }

                    if (pTable->m_nPriority == 1)
                    {
                        pImageEntry = NULL;
                        cResRef = pEntry->m_resRef;
                        GetKeyEntryFromTable(m_lstResourceImages, cResRef,
                                             pEntry->m_nType, &pImageTable,
                                             &pImageEntry, 0);
                        if (pImageEntry != NULL)
                        {
                            int nImageSize =
                                pImageTable->m_pExoPackedFile[0]->GetResourceSize(
                                    pImageEntry->m_nResId);
                            (*pnResources)--;
                            nTotal -= nImageSize;
                            switch (pImageEntry->m_nType)
                            {
                            case RESTYPE_MDL:
                                *pnModelSize -= nImageSize;
                                break;
                            case RESTYPE_MDX:
                                *pnModelDataSize -= nImageSize;
                                break;
                            case RESTYPE_TPC:
                                *pnTextureSize -= nImageSize;
                                break;
                            case RESTYPE_WAV:
                                *pnWaveSize -= nImageSize;
                                break;
                            }
                        }
                    }

                    int nSize = pRes->GetSize();
                    nTotal += nSize;
                    *pnServicedSize += nSize;
                    (*pnResources)++;
                    switch (pEntry->m_nType)
                    {
                    case RESTYPE_MDL:
                        *pnModelSize += nSize;
                        break;
                    case RESTYPE_MDX:
                        *pnModelDataSize += nSize;
                        break;
                    case RESTYPE_TPC:
                        *pnTextureSize += nSize;
                        break;
                    case RESTYPE_WAV:
                        *pnWaveSize += nSize;
                        break;
                    }
                }
            }
            pTable = m_lstEncapsulated.GetNext(pPos);
        }
    }

    pPos = m_lstKeyTables.GetHeadPos();
    if (pPos != NULL)
    {
        CExoKeyTable* pTable = m_lstKeyTables.GetAtPos(pPos);
        while (pPos != NULL)
        {
            if (pTable != NULL && !pTable->m_bExcludeFromSearches)
            {
                for (unsigned long i = 0; i < pTable->m_nTableEntries; i++)
                {
                    CKeyTableEntry* pEntry = &pTable->m_pEntries[i];
                    if (pEntry == NULL)
                    {
                        continue;
                    }

                    (*pnKeys)++;
                    CRes* pRes = pEntry->m_pRes;
                    if (pRes == NULL || !(pRes->m_nFlags & CRes::FLAG_SERVICED))
                    {
                        continue;
                    }

                    int nSize = pRes->GetSize();
                    nTotal += nSize;
                    *pnServicedSize += nSize;
                    (*pnResources)++;
                    switch (pEntry->m_nType)
                    {
                    case RESTYPE_MDL:
                        *pnModelSize += nSize;
                        break;
                    case RESTYPE_MDX:
                        *pnModelDataSize += nSize;
                        break;
                    case RESTYPE_TPC:
                        *pnTextureSize += nSize;
                        break;
                    case RESTYPE_WAV:
                        *pnWaveSize += nSize;
                        break;
                    }
                }
            }
            pTable = m_lstKeyTables.GetNext(pPos);
        }
    }

    return nTotal;
}
// PC 0x004082D0  Xbox 0x00140DE0
BOOL CExoResMan::ServiceFromEncapsulatedRaw(CRes* pRes, int nSize, char* pBuffer)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstEncapsulated.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstEncapsulated.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->GetID() >> 14) & 0x3F))
        {
            pTable->m_pExoPackedFile[0]->AddRefCount();

            pRes->m_nSize = nSize;

            if (pTable->m_pExoPackedFile[0]->ReadResource(
                    pRes->m_nResId, pBuffer, nSize, 0) != nSize)
            {
                return FALSE;
            }

            Free(pRes);
            pTable->m_pExoPackedFile[0]->DeleteRefCount();

            return TRUE;
        }

        pTable = m_lstEncapsulated.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00408390  Xbox 0x00140EA0
BOOL CExoResMan::ServiceFromImageRaw(CRes* pRes, int nSize, char* pBuffer)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstResourceImages.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstResourceImages.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->GetID() >> 14) & 0x3F))
        {
            pTable->m_pExoPackedFile[0]->GetResourceSize(pRes->GetID() & 0x3FFF);

            pRes->m_nSize = nSize;

            if (!Malloc(pRes))
            {
                return FALSE;
            }

            if (pTable->m_pExoPackedFile[0]->ReadResource(
                    pRes->m_nResId, pBuffer, nSize, 0) != (unsigned long)nSize)
            {
                return FALSE;
            }

            return TRUE;
        }

        pTable = m_lstResourceImages.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00408450  Xbox 0x00140F60
BOOL CExoResMan::ServiceFromResFileRaw(CRes* pRes, int nSize, char* pBuffer)
{
    if (pRes == NULL)
    {
        return FALSE;
    }

    unsigned long nFile = (pRes->GetID() >> 20) & 0x3FF;

    CExoKeyTable* pTable;
    CExoLinkedListNode* pPos = m_lstKeyTables.GetHeadPos();

    if (pPos != NULL)
    {
        pTable = m_lstKeyTables.GetAtPos(pPos);
    }

    while (pPos != NULL)
    {
        if (pTable != NULL &&
            (pTable->m_nId & 0x0FFFFFFF) == ((pRes->GetID() >> 14) & 0x3F))
        {
            pTable->m_pExoPackedFile[nFile]->AddRefCount();

            int nResourceSize = pTable->m_pExoPackedFile[nFile]->GetResourceSize(
                pRes->m_nResId & 0x3FFF);
            int nRead = nSize;

            if (nRead > nResourceSize)
            {
                nRead = nResourceSize;
            }

            pRes->m_nSize = nRead;

            if (pTable->m_pExoPackedFile[nFile]->ReadResource(
                    pRes->m_nResId, pBuffer, nRead, 0) != nRead)
            {
                return FALSE;
            }

            pTable->m_pExoPackedFile[nFile]->DeleteRefCount();

            return TRUE;
        }

        pTable = m_lstKeyTables.GetNext(pPos);
    }

    return FALSE;
}
// PC 0x00408530  Xbox 0x00141040
BOOL CExoResMan::ServiceCurrentAsyncRes()
{
    BOOL bServiced = FALSE;

    CExoKeyTable* pTable = GetTable(m_pCurrentAsyncRes);

    if (pTable == NULL)
    {
        return FALSE;
    }

    switch (m_pCurrentAsyncRes->GetID() >> 30)
    {
    case 3:
        if (m_pCurrentAsyncFile != NULL)
        {
            delete m_pCurrentAsyncFile;
            m_pCurrentAsyncFile = NULL;
        }
        break;
    case 1:
    case 2:
        pTable->m_pExoPackedFile[0]->DeleteAsyncRefCount();
        break;
    case 0:
        pTable->m_pExoPackedFile[(m_pCurrentAsyncRes->m_nResId >> 20) & 0x3FF]
            ->DeleteAsyncRefCount();
        break;
    }

    m_pCurrentAsyncRes->m_nFlags &= ~0x10;
    m_pCurrentAsyncRes->m_nFlags |= 0x4;

    if (m_pCurrentAsyncRes->m_pResource != NULL)
    {
        m_pCurrentAsyncRes->m_nRequestCount = 0;
        bServiced = m_pCurrentAsyncRes->OnResourceServiced();
        m_lstRequests.RemoveHead();
        m_pCurrentAsyncRes = NULL;
        m_pCurrentAsyncFile = NULL;
    }

    return bServiced;
}
// PC 0x004085F0  Xbox 0x00141320
CExoString CExoResMan::CacheResource(const CExoString& sFileName,
                                     unsigned short nType)
{
    int nResult;

    return CacheResource(sFileName, nType, nResult);
}

#ifndef _XBOX
CExoString CExoResMan::CacheResource(const CExoString& sFileName,  // PC 0x00406C70  Xbox 0x0013F140
                                     unsigned short nType, int& nResult)
{
    CExoString sCached(sFileName);

    return sCached;
}
#endif
// PC 0x00408620  Xbox 0x00141350
BOOL CRes::Request()
{
    return g_pExoResMan->Request(this);
}

#ifdef _XBOX
#include "exotlktable.h"
// Xbox 0x00141100
BOOL CExoResMan::VerifySignatureFile(const CExoString& sFileName,
                                     unsigned short nType, unsigned long nSize,
                                     unsigned long nFlags)
{
    unsigned char aSignature[SIGNATURE_SIZE];
    unsigned char aStored[SIGNATURE_SIZE];
    BOOL bResult = FALSE;

    CExoFile* pFile = new CExoFile(sFileName, RESTYPE_SIG, "rb");
    if (pFile != NULL)
    {
        if (pFile->FileOpened() &&
            CreateSignatureFile(sFileName, nType, nSize, aSignature, nFlags) == TRUE)
        {
            pFile->Read(aStored, SIGNATURE_SIZE, 1);
            if (memcmp(aSignature, aStored, SIGNATURE_SIZE) == 0)
            {
                bResult = TRUE;
            }
        }
        delete pFile;
    }
    return bResult;
}
// PC 0x00406C60  Xbox 0x00141220
BOOL CExoResMan::CreateSignatureFile(const CExoString& sFileName,
                                     unsigned short nType, unsigned long nSize,
                                     unsigned long nFlags)
{
    unsigned char aSignature[SIGNATURE_SIZE];
    BOOL bResult = FALSE;

    if (CreateSignatureFile(sFileName, nType, nSize, aSignature, nFlags) == TRUE)
    {
        CExoFile* pFile = new CExoFile(sFileName, RESTYPE_SIG, "wb");
        if (pFile->Write(aSignature, SIGNATURE_SIZE, 1) == SIGNATURE_SIZE)
        {
            pFile->Flush();
            bResult = TRUE;
        }
        if (pFile != NULL)
        {
            delete pFile;
        }
    }
    return bResult;
}
// PC 0x0063E7C0  Xbox 0x00142280
int CExoResMan::FindModuleDownloadedPkg(const CExoString& sModuleName)
{
    CExoString sAlias;
    int nPackage;

    for (nPackage = 1; nPackage < CTlkTable::NUM_CONTENT_PKGS; nPackage++)
    {
        sAlias.Format("LIVE%d", nPackage);
        if (g_pExoBase->m_pcExoAliasList->GetAliasPath(sAlias).GetLength())
        {
            sAlias = sAlias + ":MODULES";
            AddResourceDirectory(sAlias);
            if (Exists(CResRef(sModuleName), RESTYPE_MOD) ||
                Exists(CResRef(sModuleName), RESTYPE_RIM))
            {
                RemoveResourceDirectory(sAlias);
                break;
            }
            RemoveResourceDirectory(sAlias);
        }
    }

    return nPackage < CTlkTable::NUM_CONTENT_PKGS ? nPackage : 0;
}
#endif

#ifdef _XBOX
// PC 0x004094A0  Xbox 0x00142430
void CExoResMan::AsyncLoad()
{
    CExoCriticalSection* pCriticalSection = &m_csAsync;
    pCriticalSection->EnterCriticalSection();

    BOOL bResult = TRUE;
    BOOL bSaveGame = FALSE;
    CExoString sPath;
    CExoString sDirectory;

    if (!m_bAsyncIsModule)
    {
        sPath = CExoString("RIMS:") + m_sAsyncModuleName;
        bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
    }
    else
    {
        int nDownloadedPackage = FindModuleDownloadedPkg(m_sAsyncModuleName);

        sPath = m_sAsyncModuleName + CExoString("_a");
        if (Exists(sPath, RESTYPE_RIM))
        {
            if (nDownloadedPackage == 0)
            {
                sPath = CExoString("RIMSXBOX:") + sPath;
                bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
            }
            else
            {
                sDirectory.Format("LIVE%d:RIMSXBOX\\", nDownloadedPackage);
                sPath = sDirectory + sPath;
                bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
            }

            if (bResult)
            {
                m_nAsyncLoadedFlags |= LOADED_MODULE_AREA_RIM;
            }
        }

        if (bResult)
        {
            sPath = m_sAsyncModuleName + CExoString("_adx");
            if (Exists(sPath, RESTYPE_RIM))
            {
                if (nDownloadedPackage == 0)
                {
                    sPath = CExoString("RIMSXBOX:") + sPath;
                    bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
                }
                else
                {
                    sDirectory.Format("LIVE%d:RIMSXBOX\\", nDownloadedPackage);
                    sPath = sDirectory + sPath;
                    bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
                }

                if (bResult)
                {
                    m_nAsyncLoadedFlags |= LOADED_MODULE_ADX_RIM;
                }
            }

            if (bResult)
            {
                AddKeyTable("MODULES:", TABLE_DIRECTORY, 0);
                if (nDownloadedPackage != 0)
                {
                    sDirectory.Format("LIVE%d:MODULES", nDownloadedPackage);
                    AddKeyTable(sDirectory, TABLE_DIRECTORY, 0);
                }
                if (!Exists(m_sAsyncModuleName, RESTYPE_MOD))
                {
                    sPath = m_sAsyncModuleName + CExoString("_s");
                    if (Exists(sPath, RESTYPE_RIM))
                    {
                        if (nDownloadedPackage == 0)
                        {
                            sPath = CExoString("MODULES:") + sPath;
                            bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
                        }
                        else
                        {
                            sDirectory = sDirectory + "\\";
                            sPath = sDirectory + sPath;
                            bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);
                        }

                        if (bResult)
                        {
                            bSaveGame = TRUE;
                            m_nAsyncLoadedFlags |= LOADED_SAVE_GAME_RIM;
                        }
                    }
                }
                else
                {
                    if (nDownloadedPackage == 0)
                    {
                        sPath = CExoString("MODULES:") + m_sAsyncModuleName;
                    }
                    else
                    {
                        sDirectory = sDirectory + "\\";
                        sPath = sDirectory + m_sAsyncModuleName;
                    }
                    bResult = AddKeyTable(sPath, TABLE_ENCAPSULATED, PRIORITY_MODULE);

                    if (bResult)
                    {
                        m_nAsyncLoadedFlags |= LOADED_MODULE_RIM;
                    }
                }

                RemoveKeyTable("MODULES:", TABLE_DIRECTORY);
                if (nDownloadedPackage != 0)
                {
                    sDirectory.Format("LIVE%d:MODULES", nDownloadedPackage);
                    RemoveKeyTable(sDirectory, TABLE_DIRECTORY);
                }
            }
        }

        if (!m_bAsyncFromCurrentGame && bResult)
        {
            sPath = CExoString("CURRENTGAME:") + m_sAsyncModuleName;

            AddKeyTable("CURRENTGAME:", TABLE_DIRECTORY, 0);
            if (Exists(m_sAsyncModuleName, RESTYPE_RSV) ||
                Exists(m_sAsyncModuleName, RESTYPE_RIM))
            {
                bResult = AddKeyTable(sPath, TABLE_RESOURCE_IMAGE, 0);

                if (bResult)
                {
                    m_nAsyncLoadedFlags |= LOADED_CURRENT_GAME_RIM;
                }
            }

            RemoveKeyTable("CURRENTGAME:", TABLE_DIRECTORY);
        }
        else
        {
            sPath = CExoString("CURRENTGAME:") + m_sAsyncModuleName;
            bResult = AddKeyTable(sPath, TABLE_ENCAPSULATED, PRIORITY_MODULE);

            if (bResult)
            {
                m_nAsyncLoadedFlags |= LOADED_CURRENT_GAME_KEY;
            }
        }
    }

    if (bResult)
    {
        m_nAsyncState = (bSaveGame == FALSE) + ASYNC_MODULE_LOADED;
    }
    else
    {
        m_nAsyncState = ASYNC_LOAD_FAILED;
    }

    pCriticalSection->LeaveCriticalSection();
}
#endif

// Dead code: not in the PC executable
const char* RIMStartTracking(char* szFileName)
{
    g_fpNRL = fopen(szFileName, "w");
    if (g_fpNRL == NULL)
    {
        return "could not open file";
    }
    return "tracking begun";
}

// Dead code: not in the PC executable
const char* RIMStopTracking(char* szArgs)
{
    if (g_fpNRL == NULL)
    {
        return "wasn't tracking";
    }
    fclose(g_fpNRL);
    return "tracking stopped";
}
