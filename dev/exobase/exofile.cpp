#include "exobase.h"
#include <stdlib.h>
#include <string.h>

class RenderSystem
{
public:
    static void Log(const char* szFormat, ...);
};

// Asynchronous reads go straight to the disk: the buffer size is rounded up to whole blocks.
#define EXOFILE_ASYNC_BLOCK_SIZE 1024
#define EXOFILE_SECTOR_SIZE 512

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
static void ExoFilePrint(const char* szFormat, ...)
{
}

// PC 0x0065B3A0
CExoAliasList::CExoAliasList()
{
    m_pAliases = NULL;
    m_sDefaultPath = "";
}

// Dead code: not in the PC executable
CExoAliasList::~CExoAliasList()
{
    Clear();
}

class CExoAlias
{
public:
    CExoString m_sAlias;
    CExoString m_sPath;
    CExoAlias* m_pNext;
    CExoAlias* m_pPrev;
};

// PC 0x0065BA70
void CExoAliasList::Add(const CExoString& sAlias, const CExoString& sPath)
{
    if (sPath == "")
    {
        return;
    }

    CExoString sUpperAlias = sAlias.UpperCase();
    CExoAlias* pNext = m_pAliases;
    CExoAlias* pPrev = NULL;

    BOOL bFound = FALSE;
    while (!bFound && pNext != NULL)
    {
        if (pNext->m_sAlias > sUpperAlias)
        {
            bFound = TRUE;
        }
        else
        {
            pPrev = pNext;
            pNext = pNext->m_pNext;
        }
    }

    CExoAlias* pAlias = new CExoAlias;
    pAlias->m_sAlias = sUpperAlias;

    const char* pPath = sPath.CStr();
    if (pPath[sPath.GetLength() - 1] != '\\')
    {
        pAlias->m_sPath = sPath + "\\";
    }
    else
    {
        pAlias->m_sPath = sPath;
    }

    if (m_pAliases == pNext)
    {
        m_pAliases = pAlias;
    }

    pAlias->m_pPrev = pPrev;
    pAlias->m_pNext = pNext;

    if (pPrev != NULL)
    {
        pPrev->m_pNext = pAlias;
    }

    if (pNext != NULL)
    {
        pNext->m_pPrev = pAlias;
    }
}

// Dead code: not in the PC executable
void CExoAliasList::Clear()
{
    CExoAlias* pAlias = m_pAliases;
    while (pAlias != NULL)
    {
        CExoAlias* pNext = pAlias->m_pNext;
        delete pAlias;
        m_pAliases = NULL;
        pAlias = pNext;
    }
}

// Dead code: not in the PC executable
void CExoAliasList::Delete(const CExoString& sAlias)
{
    if (sAlias == "")
    {
        return;
    }

    CExoString sUpperAlias = sAlias.UpperCase();
    CExoAlias* pAlias = m_pAliases;
    CExoAlias* pNext = pAlias->m_pNext;
    CExoAlias* pPrev = NULL;

    BOOL bFound = FALSE;
    while (pAlias != NULL && !bFound)
    {
        if (pAlias->m_sAlias == sUpperAlias)
        {
            bFound = TRUE;
        }
        else
        {
            pPrev = pAlias;
            pAlias = pAlias->m_pNext;
            if (pAlias != NULL)
            {
                pNext = pAlias->m_pNext;
            }
            else
            {
                pNext = NULL;
            }
        }
    }

    if (bFound)
    {
        if (m_pAliases == pAlias)
        {
            m_pAliases = pAlias->m_pNext;
        }

        if (pPrev != NULL)
        {
            pPrev->m_pNext = pNext;
        }

        if (pNext != NULL)
        {
            pNext->m_pPrev = pPrev;
        }

        delete pAlias;
    }
}

// PC 0x0065B450
const CExoString& CExoAliasList::GetAliasPath(const CExoString& sAlias, int nLength) const
{
    if (sAlias == "")
    {
        return m_sDefaultPath;
    }

    if (nLength == 0)
    {
        nLength = sAlias.GetLength();
    }
    BOOL bFound = FALSE;
    CExoAlias* pAlias = m_pAliases;
    while (!bFound && pAlias != NULL)
    {
        if (pAlias->m_sAlias.ComparePrefixNoCase(sAlias, nLength) == TRUE)
        {
            bFound = TRUE;
        }
        else
        {
            pAlias = pAlias->m_pNext;
        }
    }
    if (bFound)
    {
        return pAlias->m_sPath;
    }
    return m_sDefaultPath;
}

// PC 0x0065B4C0
CExoString CExoAliasList::ResolveFileName(const CExoString& sFileName, RESTYPE nResType,
                                          BOOL bUseDefault) const
{
    CExoString sResolved;
    int nColon = sFileName.Find(':');

    if (nColon == 1)
    {
        EXOASSERTMSG(FALSE, "Remove the hardcoded pathname or suffer Dan Morris's wrath!! PL");
    }
    else if (nColon <= 0)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoFile::CExoFile() Filename passed does not contain an alias.");
        return CExoString("");
    }

    int nAlias = nColon;

    if (sFileName.CStr()[nColon + 1] == '\\')
    {
        nColon++;
    }

    if (g_pExoBase->GetResourceExtension(nResType).GetLength() != 0)
    {
        sResolved.Format("%s%s.%s", g_pExoBase->GetExoAliasList()->GetAliasPath(sFileName, nAlias).CStr(), sFileName.CStr() + nColon + 1,
                         g_pExoBase->GetResourceExtension(nResType).CStr());
    }
    else
    {
        sResolved.Format("%s%s", g_pExoBase->GetExoAliasList()->GetAliasPath(sFileName, nAlias).CStr(), sFileName.CStr() + nColon + 1);
    }

    return sResolved;
}

struct CExoFileAsyncData
{
    BOOL m_bComplete;
    unsigned int m_nAlignedSize;
    DWORD m_nBytesRead;
    OVERLAPPED m_cOverlapped;
};

const int CExoFile::ACCESSMODE_READ = GENERIC_READ;
const int CExoFile::ACCESSMODE_WRITE = GENERIC_WRITE;
const int CExoFile::ACCESSMODE_WRITEAPPEND = -1;
const int CExoFile::ACCESSMODE_READWRITE = GENERIC_READ | GENERIC_WRITE;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0065BBD0
CExoFile::CExoFile(const CExoString& sFileName, RESTYPE nResourceType,
                   unsigned long nAccess, BOOL bSequential, BOOL bAsync)
{
    m_bReadOnly = FALSE;
    BOOL bAppend = FALSE;
    m_pAsyncData = NULL;

    if (nAccess == ACCESSMODE_WRITEAPPEND)
    {
        nAccess = ACCESSMODE_READWRITE;
        bAppend = TRUE;
    }

    if (bAsync)
    {
        m_pAsyncData = new CExoFileAsyncData;
        m_pAsyncData->m_nBytesRead = 0;
        m_pAsyncData->m_bComplete = FALSE;
    }

    m_nWriteAccess = nAccess & GENERIC_WRITE;

    DWORD dwFlags;

    if (nAccess & GENERIC_WRITE)
    {
        if (bAsync)
        {
            EXOASSERTMSG(FALSE, "CExoFile::CExoFile() Asynchrounous write access not supported");
            return;
        }
    }

    if (bAsync)
    {
        dwFlags = FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING;
    }
    else
    {
        dwFlags = bSequential ? FILE_FLAG_SEQUENTIAL_SCAN : FILE_FLAG_RANDOM_ACCESS;
    }

    DWORD dwCreation;

    if (bAppend)
    {
        dwCreation = OPEN_ALWAYS;
    }
    else
    {
        dwCreation = m_nWriteAccess ? CREATE_ALWAYS : OPEN_EXISTING;
    }

    m_sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, nResourceType, TRUE);
    m_hFile = CreateFile(m_sFileName.CStr(), nAccess, FILE_SHARE_READ, NULL, dwCreation, dwFlags, NULL);

    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        char* szError;

        if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                          NULL, GetLastError(), MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&szError, 0, NULL) != 0)
        {
            RenderSystem::Log("CExoFile(%s): FAILED: %s\n", m_sFileName.CStr(), szError);
            LocalFree(szError);
        }
    }
    else
    {
        if (bAppend)
        {
            Seek(0, FILE_END);
        }

        if (bAsync)
        {
            char szDrive[MAX_PATH];
            char szDirectory[256];

            _splitpath(m_sFileName.CStr(), szDrive, szDirectory, NULL, NULL);
            strcat(szDrive, szDirectory);

            m_pAsyncData->m_nAlignedSize = GetSize();
            unsigned int nRemainder = m_pAsyncData->m_nAlignedSize & (EXOFILE_ASYNC_BLOCK_SIZE - 1);
            if (nRemainder)
            {
                m_pAsyncData->m_nAlignedSize += EXOFILE_ASYNC_BLOCK_SIZE - nRemainder;
            }
        }
    }
}

// PC 0x0065B670
CExoFile::~CExoFile()
{
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        CloseHandle(m_hFile);
        m_hFile = INVALID_HANDLE_VALUE;
    }

    if (m_pAsyncData != NULL)
    {
        delete m_pAsyncData;
    }
}

// PC 0x0065B6E0
int CExoFile::GetSize()
{
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        return (int)INVALID_HANDLE_VALUE;
    }

    return GetFileSize(m_hFile, NULL);
}

// Dead code: not in the PC executable
BOOL CExoFile::Flush()
{
    if (m_hFile == INVALID_HANDLE_VALUE || !m_nWriteAccess)
    {
        return FALSE;
    }

    return FlushFileBuffers(m_hFile);
}

// Dead code: not in the PC executable
unsigned long CExoFile::GetOffset()
{
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        return 0;
    }

    return SetFilePointer(m_hFile, 0, NULL, FILE_CURRENT);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0065B700
int CExoFile::GetSizeSectorAligned()
{
    if (m_pAsyncData == NULL)
    {
        EXOASSERTMSG(FALSE, "CExoFile::GetSizeSectorAligned() Only valid for asynchronous reading.");
        return GetSize();
    }

    return m_pAsyncData->m_nAlignedSize;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0065B750
unsigned long CExoFile::Read(void* pData, unsigned long nSize, unsigned long nCount)
{
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        return 0;
    }

    if (m_pAsyncData != NULL)
    {
        EXOASSERTMSG(FALSE, "CExoFile::Read() Aynchronous reading not implemented for partial file reading");
        return 0;
    }

    DWORD nBytesRead = 0;

    if (!ReadFile(m_hFile, pData, nSize * nCount, &nBytesRead, NULL))
    {
        ExoFilePrint("CExoFile::Read() failed on %s\n", m_sFileName.CStr());
        return 0;
    }

    return nBytesRead;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// Dead code: not in the PC executable
unsigned long CExoFile::Read(CExoString& sText, unsigned long nCount)
{
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        return 0;
    }

    DWORD nBytesRead = 0;
    char* pBuffer = new char[nCount + 1];

    if (m_pAsyncData != NULL)
    {
        delete[] pBuffer;
        EXOASSERTMSG(FALSE, "CExoFile::Read() Aynchronous reading not implemented for partial file reading");
        return 0;
    }

    if (!ReadFile(m_hFile, pBuffer, nCount, &nBytesRead, NULL))
    {
        ExoFilePrint("CExoFile::Read() failed on %s\n", m_sFileName.CStr());
    }

    pBuffer[nBytesRead] = 0;
    sText = pBuffer;
    delete[] pBuffer;
    return nBytesRead;
}

// PC 0x0065B7D0
BOOL CExoFile::CloseAsync()
{
    if (m_pAsyncData != NULL)
    {
        CancelIo(m_hFile);

        if (m_hFile != INVALID_HANDLE_VALUE)
        {
            if (m_bReadOnly)
            {
                return TRUE;
            }

            CloseHandle(m_hFile);
            m_hFile = INVALID_HANDLE_VALUE;
        }

        if (!m_bReadOnly)
        {
            delete m_pAsyncData;
            m_pAsyncData = NULL;
        }
    }

    return TRUE;
}

//
//
//
//
//
//
//

// PC 0x0065B820
void CExoFile::ReadAsync(void* pData)
{
    if (m_pAsyncData == NULL)
    {
        EXOASSERTMSG(FALSE, "CExoFile::ReadAsync() File not opened for Asynchronous reading.");
        return;
    }

    m_pAsyncData->m_nBytesRead = 0;
    m_pAsyncData->m_bComplete = TRUE;

    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        //
        //
        //
        //
        //
        //
        EXOASSERT(((unsigned int)pData & 3) == 0);

        BY_HANDLE_FILE_INFORMATION cInformation;
        GetFileInformationByHandle(m_hFile, &cInformation);

        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        //
        EXOASSERT(GetSizeSectorAligned() % EXOFILE_SECTOR_SIZE == 0);

        m_pAsyncData->m_cOverlapped.Offset = 0;
        m_pAsyncData->m_cOverlapped.OffsetHigh = 0;
        m_pAsyncData->m_cOverlapped.hEvent = NULL;

        if (!ReadFile(m_hFile, pData, m_pAsyncData->m_nAlignedSize, NULL, &m_pAsyncData->m_cOverlapped))
        {
            DWORD nError = GetLastError();

            if (nError == ERROR_IO_PENDING || nError == ERROR_IO_INCOMPLETE)
            {
                m_pAsyncData->m_bComplete = FALSE;
            }
            else
            {
                ExoFilePrint("CExoFile::ReadAsync() failed on %s\n", m_sFileName.CStr());
            }
        }
    }
}

void CExoFile::ReadAsync(void* pData, unsigned long nSize, unsigned long nCount)
{
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0065B930
BOOL CExoFile::ReadAsyncComplete(BOOL bWait)
{
    if (m_pAsyncData == NULL)
    {
        EXOASSERTMSG(FALSE, "CExoFile::ReadAsyncComplete() File not opened for Asynchronous reading.");
        return FALSE;
    }

    if (m_pAsyncData->m_bComplete)
    {
        return TRUE;
    }

    if (GetOverlappedResult(m_hFile, &m_pAsyncData->m_cOverlapped, &m_pAsyncData->m_nBytesRead, bWait))
    {
        m_pAsyncData->m_bComplete = TRUE;
        return TRUE;
    }

    DWORD nError = GetLastError();

    if (nError != ERROR_IO_PENDING && nError != ERROR_IO_INCOMPLETE)
    {
        ExoFilePrint("CExoFile::ReadAsyncComplete() failed on %s\n", m_sFileName.CStr());
        m_pAsyncData->m_bComplete = TRUE;
    }

    return FALSE;
}

//
//
//
//
//
//
//
//
//
//
//
//
// The bytes the last finished read brought
unsigned long CExoFile::ReadAsyncBytesRead()
{
    if (m_pAsyncData == NULL)
    {
        EXOASSERTMSG(FALSE, "CExoFile::ReadAsyncBytesRead() File not opened for Asynchronous reading.");
        return 0;
    }

    return m_pAsyncData->m_nBytesRead;
}
//
//
//
//
//
//
//
//

// PC 0x0065B9C0
unsigned long CExoFile::Write(const void* pData, unsigned long nSize, unsigned long nCount)
{
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        return 0;
    }

    DWORD nBytesWritten = 0;

    if (!m_nWriteAccess)
    {
        EXOASSERTMSG(FALSE, "CExoFile::Write() File not opened with write privileges.");
        return 0;
    }

    if (!WriteFile(m_hFile, pData, nSize * nCount, &nBytesWritten, NULL))
    {
        return 0;
    }

    return nBytesWritten;
}

unsigned long CExoFile::Write(const char* szText)
{
    return Write(szText, strlen(szText), 1);
}

unsigned long CExoFile::Write(const CExoString& sText)
{
    return Write(sText.CStr(), sText.GetLength(), 1);
}

// PC 0x0065BA20
BOOL CExoFile::Seek(__int64 nOffset, int nOrigin)
{
    if (m_hFile == INVALID_HANDLE_VALUE)
    {
        return FALSE;
    }

    LARGE_INTEGER nDistance;
    nDistance.QuadPart = nOffset;
    return SetFilePointerEx(m_hFile, nDistance, NULL, nOrigin);
}

// PC 0x0065BA50
BOOL CExoFile::SeekBeginning()
{
    return Seek(0, FILE_BEGIN);
}

BOOL CExoFile::SeekEnd()
{
    return Seek(0, FILE_END);
}
