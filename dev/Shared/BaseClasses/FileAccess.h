#ifndef FILEACCESS_H
#define FILEACCESS_H

#include <windows.h>
#include <list>

#include "ECString.h"

namespace ECFileAccess
{

using ECBase::ECString;

enum AccessType
{
    AccessType_PollDirectory = FILE_LIST_DIRECTORY,
    AccessType_Read = GENERIC_READ,
    AccessType_Write = GENERIC_WRITE,
    AccessType_ReadWrite = GENERIC_READ | GENERIC_WRITE
};

enum AccessPattern
{
    AccessPattern_Sequential,
    AccessPattern_Random,
    AccessPattern_Default
};

struct DirectoryEntry
{
    DirectoryEntry()
        : m_nModifiedTime(0), m_nSize(0), m_bDirectory(false)
    {
    }

    bool operator<(const DirectoryEntry& a_Entry) const;

    ECString         m_sName;
    unsigned __int64 m_nModifiedTime;
    unsigned int     m_nSize;
    bool             m_bDirectory;
};

typedef std::list<DirectoryEntry> DirectoryListing;

class FileAccess
{
public:
    FileAccess(const ECString& a_sFileName, AccessType a_eAccessType, DWORD a_nCreationDisposition, AccessPattern a_eAccessPattern);
    virtual ~FileAccess();

    bool IsOpen() const
    {
        return m_hFile != INVALID_HANDLE_VALUE;
    }

    DWORD GetOffset();
    DWORD SetOffset(unsigned char a_nMoveMethod, __int64 a_nOffset);
    DWORD GetSize();
    int SetEndOfFile();
    unsigned int Read(void* a_pBuffer, unsigned int a_nSize, unsigned int a_nCount);
    unsigned int Write(const void* a_pBuffer, unsigned int a_nSize, unsigned int a_nCount);
    unsigned int Write(const ECString& a_sString, unsigned int a_nLength);
    bool WriteByteOrderMark();
    bool Flush();

    bool PollDirectoryChanges(unsigned int a_nBufferSize);
    void* GetDirectoryChanges(unsigned int& a_nSize);
    void StopPollingDirectory();

    static bool MakeDirectory(const ECString& a_sDirectory, bool a_bRecursive);
    static bool Delete(const ECString& a_sFileName);
    static bool DeleteDirectory(const ECString& a_sDirectory);
    static bool Copy(const ECString& a_sSource, const ECString& a_sDestination, bool a_bFailIfExists);
    static bool GetDirectoryListingWildcard(const ECString& a_sDirectory, const ECString& a_sWildcard, DirectoryListing& a_lEntries, bool a_bSort);
    static bool GetDirectoryListing(const ECString& a_sDirectory, DirectoryListing& a_lEntries, bool a_bSort);

    static const AccessType ACCESS_WRITE;
    static const AccessType ACCESS_READ;
    static const AccessType ACCESS_READ_WRITE;
    static const AccessType ACCESS_POLL_DIRECTORY;
    static const DWORD CREATION_CREATE_NEW;
    static const DWORD CREATION_CREATE_ALWAYS;
    static const DWORD CREATION_OPEN_EXISTING;
    static const DWORD CREATION_OPEN_ALWAYS;
    static const unsigned char MOVE_BEGIN;
    static const unsigned char MOVE_CURRENT;
    static const unsigned char MOVE_END;

    static unsigned __int64 s_nBytesRead;
    static unsigned __int64 s_nReadTime;
    static unsigned __int64 s_nBytesWritten;
    static unsigned __int64 s_nWriteTime;

private:
    HANDLE       m_hFile;
    OVERLAPPED   m_aOverlapped[2];
    HANDLE       m_ahEvent[2];
    void*        m_apBuffer[2];
    unsigned int m_nBufferSize;
    int          m_nCurrentBuffer;
};

}

#endif // FILEACCESS_H
