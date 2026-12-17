#include <windows.h>
#include <wchar.h>

#include "FileAccess.h"
#include "Utilities.h"

namespace ECFileAccess
{

const AccessType FileAccess::ACCESS_WRITE = AccessType_Write;
const AccessType FileAccess::ACCESS_READ = AccessType_Read;
const AccessType FileAccess::ACCESS_READ_WRITE = AccessType_ReadWrite;
const AccessType FileAccess::ACCESS_POLL_DIRECTORY = AccessType_PollDirectory;
const DWORD FileAccess::CREATION_CREATE_NEW = CREATE_NEW;
const DWORD FileAccess::CREATION_CREATE_ALWAYS = CREATE_ALWAYS;
const DWORD FileAccess::CREATION_OPEN_EXISTING = OPEN_EXISTING;
const DWORD FileAccess::CREATION_OPEN_ALWAYS = OPEN_ALWAYS;
const unsigned char FileAccess::MOVE_BEGIN = FILE_BEGIN;
const unsigned char FileAccess::MOVE_CURRENT = FILE_CURRENT;
const unsigned char FileAccess::MOVE_END = FILE_END;

unsigned __int64 FileAccess::s_nBytesRead;
unsigned __int64 FileAccess::s_nReadTime;
unsigned __int64 FileAccess::s_nBytesWritten;
unsigned __int64 FileAccess::s_nWriteTime;

// PC 0x004C89D0
DWORD FileAccess::GetOffset()
{
    DWORD nOffset = INVALID_SET_FILE_POINTER;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        nOffset = SetFilePointer(m_hFile, 0, NULL, FILE_CURRENT);
    }
    return nOffset;
}

// PC 0x004C89F0
DWORD FileAccess::SetOffset(unsigned char a_nMoveMethod, __int64 a_nOffset)
{
    DWORD nOffset = INVALID_SET_FILE_POINTER;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        LARGE_INTEGER nDistance;
        nDistance.QuadPart = a_nOffset;
        nOffset = SetFilePointer(m_hFile, nDistance.LowPart, &nDistance.HighPart, a_nMoveMethod);
    }
    return nOffset;
}

// PC 0x004C8A30
DWORD FileAccess::GetSize()
{
    DWORD nSize = INVALID_FILE_SIZE;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        nSize = GetFileSize(m_hFile, NULL);
    }
    return nSize;
}

// PC 0x004C8A50
int FileAccess::SetEndOfFile()
{
    DWORD nResult = INVALID_SET_FILE_POINTER;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        nResult = ::SetEndOfFile(m_hFile);
    }
    return nResult;
}

// PC 0x004C8A70
unsigned int FileAccess::Read(void* a_pBuffer, unsigned int a_nSize, unsigned int a_nCount)
{
    unsigned int nResult = 0;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        unsigned __int64 nStartTime = 0;
        if (Utilities::s_pUtilities != NULL)
        {
            nStartTime = Utilities::GetTimeStamp();
        }
        DWORD nBytesRead = 0;
        ReadFile(m_hFile, a_pBuffer, a_nSize * a_nCount, &nBytesRead, NULL);
        if (nStartTime != 0)
        {
            s_nReadTime += Utilities::GetTimeStamp() - nStartTime;
        }
        s_nBytesRead += nBytesRead;
        nResult = nBytesRead;
    }
    return nResult;
}

// PC 0x004C8AF0
unsigned int FileAccess::Write(const void* a_pBuffer, unsigned int a_nSize, unsigned int a_nCount)
{
    unsigned int nResult = 0;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        unsigned __int64 nStartTime = 0;
        if (Utilities::s_pUtilities != NULL)
        {
            nStartTime = Utilities::GetTimeStamp();
        }
        DWORD nBytesWritten = 0;
        WriteFile(m_hFile, a_pBuffer, a_nSize * a_nCount, &nBytesWritten, NULL);
        if (nStartTime != 0)
        {
            s_nWriteTime += Utilities::GetTimeStamp() - nStartTime;
        }
        s_nBytesWritten += nBytesWritten;
        nResult = nBytesWritten;
    }
    return nResult;
}

// PC 0x004C8B70
bool FileAccess::WriteByteOrderMark()
{
    wchar_t cByteOrderMark = 0xFEFF;
    if (m_hFile != INVALID_HANDLE_VALUE && GetOffset() == 0 && Write(&cByteOrderMark, sizeof(cByteOrderMark), 1) == sizeof(cByteOrderMark))
    {
        return true;
    }
    return false;
}

// PC 0x004C8BB0
bool FileAccess::Flush()
{
    bool bResult = false;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        if (FlushFileBuffers(m_hFile))
        {
            bResult = true;
        }
    }
    return bResult;
}

// PC 0x004C8BD0
bool FileAccess::PollDirectoryChanges(unsigned int a_nBufferSize)
{
    bool bResult = false;
    if (m_apBuffer[0] == NULL)
    {
        m_nBufferSize = a_nBufferSize;
        m_apBuffer[0] = new unsigned char[a_nBufferSize];
    }
    if (m_apBuffer[1] == NULL)
    {
        m_apBuffer[1] = new unsigned char[m_nBufferSize];
    }
    if (ReadDirectoryChangesW(m_hFile, m_apBuffer[m_nCurrentBuffer], m_nBufferSize, FALSE,
                              FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_DIR_NAME | FILE_NOTIFY_CHANGE_SIZE | FILE_NOTIFY_CHANGE_LAST_WRITE,
                              NULL, &m_aOverlapped[m_nCurrentBuffer], NULL))
    {
        bResult = true;
    }
    return bResult;
}

// PC 0x004C8C40
void* FileAccess::GetDirectoryChanges(unsigned int& a_nSize)
{
    int nBuffer = m_nCurrentBuffer;
    void* pChanges = NULL;
    DWORD nBytesTransferred = 0;
    if (WaitForSingleObject(m_ahEvent[nBuffer], 0) == WAIT_OBJECT_0)
    {
        m_nCurrentBuffer = (m_nCurrentBuffer == 0);
        if (PollDirectoryChanges(a_nSize) && GetOverlappedResult(m_hFile, &m_aOverlapped[nBuffer], &nBytesTransferred, FALSE))
        {
            a_nSize = nBytesTransferred;
            pChanges = m_apBuffer[nBuffer];
        }
        ResetEvent(m_ahEvent[nBuffer]);
    }
    return pChanges;
}

// PC 0x004C8CC0
void FileAccess::StopPollingDirectory()
{
    if (m_ahEvent[m_nCurrentBuffer] != INVALID_HANDLE_VALUE)
    {
        DWORD nBytesTransferred = 0;
        if (WaitForSingleObject(m_ahEvent[m_nCurrentBuffer], 0) == WAIT_OBJECT_0)
        {
            GetOverlappedResult(m_hFile, &m_aOverlapped[m_nCurrentBuffer], &nBytesTransferred, FALSE);
        }
        CancelIo(m_hFile);
    }
    for (int i = 0; i < 2; i++)
    {
        if (m_ahEvent[i] != INVALID_HANDLE_VALUE)
        {
            CloseHandle(m_ahEvent[i]);
            m_ahEvent[i] = INVALID_HANDLE_VALUE;
        }
    }
}

// PC 0x004C8DC0
FileAccess::~FileAccess()
{
    StopPollingDirectory();
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        FlushFileBuffers(m_hFile);
        CloseHandle(m_hFile);
        m_hFile = INVALID_HANDLE_VALUE;
    }
    if (m_apBuffer[0] != NULL)
    {
        delete[] (unsigned char*)m_apBuffer[0];
    }
    if (m_apBuffer[1] != NULL)
    {
        delete[] (unsigned char*)m_apBuffer[1];
    }
}

// PC 0x004C8E30
bool DirectoryEntry::operator<(const DirectoryEntry& a_Entry) const
{
    unsigned int nLength = m_sName.size() > a_Entry.m_sName.size() ? m_sName.size() : a_Entry.m_sName.size();
    int nCompare = _wcsnicmp(m_sName.c_str(), a_Entry.m_sName.c_str(), nLength);
    if (nCompare != 0)
    {
        return nCompare < 0;
    }
    if (m_nSize != a_Entry.m_nSize)
    {
        return m_nSize < a_Entry.m_nSize;
    }
    return m_nModifiedTime < a_Entry.m_nModifiedTime;
}

// PC 0x004C8F60
bool FileAccess::Delete(const ECString& a_sFileName)
{
    return DeleteFileW(a_sFileName.c_str());
}

// PC 0x004C8F90
bool FileAccess::DeleteDirectory(const ECString& a_sDirectory)
{
    return RemoveDirectoryW(a_sDirectory.c_str());
}

// PC 0x004C8FC0
bool FileAccess::Copy(const ECString& a_sSource, const ECString& a_sDestination, bool a_bFailIfExists)
{
    return CopyFileW(a_sSource.c_str(), a_sDestination.c_str(), a_bFailIfExists) > 0;
}

// PC 0x004C9010
bool FileAccess::MakeDirectory(const ECString& a_sDirectory, bool a_bRecursive)
{
    if (a_sDirectory == L".\\")
    {
        return false;
    }

    bool bResult = true;
    if (!a_bRecursive)
    {
        if (!CreateDirectoryW(a_sDirectory.c_str(), NULL) && GetLastError() != ERROR_ALREADY_EXISTS)
        {
            bResult = false;
        }
    }
    else
    {
        int nPosition = a_sDirectory.Find(L"\\", 0);
        if (nPosition == -1)
        {
            bResult = MakeDirectory(a_sDirectory, false);
        }
        else
        {
            if (nPosition == 0)
            {
                nPosition = a_sDirectory.Find(L"\\", 2);
            }
            while (nPosition != -1)
            {
                nPosition = a_sDirectory.Find(L"\\", nPosition + 1);
                bResult = MakeDirectory(a_sDirectory.SubString(0, nPosition), false);
            }
        }
    }
    return bResult;
}

// PC 0x004C9170
FileAccess::FileAccess(const ECString& a_sFileName, AccessType a_eAccessType, DWORD a_nCreationDisposition, AccessPattern a_eAccessPattern)
{
    DWORD nFlags;
    switch (a_eAccessPattern)
    {
    case AccessPattern_Sequential:
        nFlags = FILE_FLAG_SEQUENTIAL_SCAN;
        break;
    case AccessPattern_Random:
        nFlags = FILE_FLAG_RANDOM_ACCESS;
        break;
    default:
        nFlags = 0;
        break;
    }

    m_nBufferSize = 0;
    m_nCurrentBuffer = 0;
    m_apBuffer[0] = NULL;
    m_apBuffer[1] = NULL;
    m_ahEvent[0] = INVALID_HANDLE_VALUE;
    m_ahEvent[1] = INVALID_HANDLE_VALUE;

    if (!(a_sFileName.size() > 0))
    {
        m_hFile = INVALID_HANDLE_VALUE;
        return;
    }

    if (a_eAccessType == AccessType_PollDirectory)
    {
        m_hFile = CreateFileW(a_sFileName.c_str(), FILE_LIST_DIRECTORY, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, NULL,
                              OPEN_EXISTING, FILE_FLAG_BACKUP_SEMANTICS | FILE_FLAG_OVERLAPPED, NULL);
        m_ahEvent[0] = CreateEventW(NULL, TRUE, FALSE, NULL);
        m_ahEvent[1] = CreateEventW(NULL, TRUE, FALSE, NULL);
        if (m_ahEvent[0] == INVALID_HANDLE_VALUE || m_ahEvent[1] == INVALID_HANDLE_VALUE)
        {
            m_hFile = INVALID_HANDLE_VALUE;
            return;
        }
        m_aOverlapped[0].hEvent = m_ahEvent[0];
        m_aOverlapped[1].hEvent = m_ahEvent[1];
    }
    else if (a_eAccessType == AccessType_Read)
    {
        m_hFile = CreateFileW(a_sFileName.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, a_nCreationDisposition,
                              nFlags | FILE_ATTRIBUTE_NORMAL, NULL);
    }
    else
    {
        int nPosition = a_sFileName.ReverseFind(L"\\");
        if (nPosition != -1)
        {
            MakeDirectory(a_sFileName.SubString(0, nPosition + 1), true);
        }
        m_hFile = CreateFileW(a_sFileName.c_str(), a_eAccessType, FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, a_nCreationDisposition,
                              FILE_ATTRIBUTE_NORMAL, NULL);
    }
}

// PC 0x004C9300
unsigned int FileAccess::Write(const ECString& a_sString, unsigned int a_nLength)
{
    unsigned int nResult = 0;
    if (m_hFile != INVALID_HANDLE_VALUE)
    {
        unsigned __int64 nStartTime = 0;
        if (Utilities::s_pUtilities != NULL)
        {
            nStartTime = Utilities::GetTimeStamp();
        }
        DWORD nBytesWritten = 0;
        WriteFile(m_hFile, a_sString.c_str(), a_nLength * sizeof(wchar_t), &nBytesWritten, NULL);
        if (nStartTime != 0)
        {
            s_nWriteTime += Utilities::GetTimeStamp() - nStartTime;
        }
        s_nBytesWritten += nBytesWritten;
        nResult = nBytesWritten / sizeof(wchar_t);
    }
    return nResult;
}

// PC 0x004C97C0
bool FileAccess::GetDirectoryListingWildcard(const ECString& a_sDirectory, const ECString& a_sWildcard, DirectoryListing& a_lEntries, bool a_bSort)
{
    bool bResult = false;
    bool bDone = false;
    ECString sSearch(a_sDirectory);
    DirectoryEntry Entry;

    if (sSearch[sSearch.size() - 1] != L'\\')
    {
        sSearch.append(1, L'\\');
    }
    sSearch += a_sWildcard;

    WIN32_FIND_DATAW FindData;
    HANDLE hFind = FindFirstFileW(sSearch.c_str(), &FindData);
    if (hFind != INVALID_HANDLE_VALUE)
    {
        bResult = true;
        do
        {
            ECString sName;
            if (wcscmp(FindData.cFileName, L".") != 0 && wcscmp(FindData.cFileName, L"..") != 0)
            {
                Entry.m_bDirectory = (FindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
                sName = FindData.cFileName;
                Entry.m_sName = sName;
                Entry.m_nSize = FindData.nFileSizeLow;
                Entry.m_nModifiedTime = (*(unsigned __int64*)&FindData.ftLastWriteTime - 116444736000000000) / 10000000;
                a_lEntries.push_back(Entry);
            }
            if (!FindNextFileW(hFind, &FindData))
            {
                bDone = true;
                if (GetLastError() != ERROR_NO_MORE_FILES)
                {
                    bResult = false;
                }
            }
        }
        while (!bDone);

        if (a_bSort)
        {
            a_lEntries.sort();
        }
        FindClose(hFind);
    }
    return bResult;
}

// PC 0x004C9A90
bool FileAccess::GetDirectoryListing(const ECString& a_sDirectory, DirectoryListing& a_lEntries, bool a_bSort)
{
    return GetDirectoryListingWildcard(a_sDirectory, ECString(L"*"), a_lEntries, a_bSort);
}

}
