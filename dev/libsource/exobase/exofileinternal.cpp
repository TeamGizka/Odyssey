#include "exofileinternal.h"
#include "exobase.h"

#include <stdio.h>
#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif

DWORD WINAPI AsyncReadThreadProc(LPVOID lpParameter);
// PC 0x00636F60 GOG 0x00636E60
CExoFileThread::~CExoFileThread()
{
    m_bStop = TRUE;
    ResumeThread(m_hThread);
    if (m_hThread != (HANDLE)-1)
    {
        WaitForSingleObject(m_hThread, INFINITE);
        CloseHandle(m_hThread);
    }
}
// PC 0x00636FA0 GOG 0x00636EA0 Xbox 0x0014C990
CExoAliasListInternal::CExoAliasListInternal()
{
    m_pAliasList = NULL;
    m_sDefault = "";
}
// PC 0x00636FF0 GOG 0x00636EF0 Xbox 0x0001D080
inline CExoAliasListInternal::CExoAlias::CExoAlias()
{
}
// PC 0x00637040 GOG 0x00636F40 Xbox 0x0014D000
const CExoString& CExoAliasListInternal::GetAliasPath(const CExoString& sAlias,
                                                      int nLength) const
{
    if (sAlias == "")
    {
        return m_sDefault;
    }

    if (nLength == 0)
    {
        nLength = sAlias.GetLength();
    }

    BOOL bFound = FALSE;
    CExoAlias* pAlias = m_pAliasList;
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
    return m_sDefault;
}
// PC 0x006370B0 GOG 0x00636FB0 Xbox 0x0014D070
CExoString CExoAliasListInternal::ResolveFileName(const CExoString& sName,
                                                  RESTYPE nResType) const
{
    CExoString sResult;
    int nPos = sName.Find(':');

    if (nPos <= 0)
    {
        return "";
    }
    if (g_pExoBase->m_pcExoAliasList->GetAliasPath(sName, nPos).GetLength() == 0)
    {
        return "";
    }

    {
        int nAliasLength = nPos;
        if (sName.CStr()[nPos + 1] == '\\')
        {
            nPos++;
        }
        if (g_pExoBase->GetResourceExtension(nResType).GetLength() != 0)
        {
            sResult.Format(
                "%s%s.%s",
                g_pExoBase->m_pcExoAliasList->GetAliasPath(sName, nAliasLength)
                    .CStr(),
                sName.CStr() + nPos + 1,
                g_pExoBase->GetResourceExtension(nResType).CStr());
        }
        else
        {
            sResult.Format(
                "%s%s",
                g_pExoBase->m_pcExoAliasList->GetAliasPath(sName, nAliasLength)
                    .CStr(),
                sName.CStr() + nPos + 1);
        }
        return sResult;
    }
}
// PC 0x00637250 GOG 0x00637150 Xbox 0x0014C9B0
CExoFileInternal::CExoFileInternal(const CExoString& path,
                                   RESTYPE resourceType,
                                   const CExoString& mode)
{
    CExoString sFileName;

    m_pFileHandle = NULL;
    sFileName =
        g_pExoBase->m_pcExoAliasList->ResolveFileName(path, resourceType);
    m_pFileHandle = fopen(sFileName.CStr(), mode.CStr());
    m_sFileName = sFileName;
}
// PC 0x00637320 GOG 0x00637220 Xbox 0x0014CA40
CExoFileInternal::~CExoFileInternal()
{
    if (m_pFileHandle)
    {
        fclose(m_pFileHandle);
        m_pFileHandle = NULL;
    }
}
// PC 0x00637350 GOG 0x00637250
unsigned long CExoFileInternal::GetOffset()
{
    if (m_pFileHandle != NULL)
    {
        return ftell(m_pFileHandle);
    }
    return 0;
}


// PC 0x00637370 GOG 0x00637270
int CExoFileInternal::GetSize()
{
    if (m_pFileHandle != NULL)
    {
        fflush(m_pFileHandle);
        long lOffset = ftell(m_pFileHandle);
        if (lOffset >= 0)
        {
            fseek(m_pFileHandle, 0, SEEK_END);
            unsigned long nSize = ftell(m_pFileHandle);
            fseek(m_pFileHandle, lOffset, SEEK_SET);
            return nSize;
        }
    }
    return -1;
}
static CExoFileThread g_AsyncFileThread;

// PC 0x006373D0 GOG 0x006372D0 Xbox 0x0014CAF0
unsigned long CExoFileInternal::Read(CExoString* text, unsigned long count)
{
    if (m_pFileHandle != NULL)
    {
        char* pBuffer = new char[count + 1];
        unsigned long nBytesRead = fread(pBuffer, 1, count, m_pFileHandle);
        if (nBytesRead != count)
        {
            if (ferror(m_pFileHandle))
            {
                EXOLOG("CExoFile: read error in %s", m_sFileName.CStr());
                clearerr(m_pFileHandle);
                return 0;
            }
            if (feof(m_pFileHandle))
            {
                EXOLOG("CExoFile: unexpected end of %s", m_sFileName.CStr());
                clearerr(m_pFileHandle);
                return 0;
            }
        }
        pBuffer[nBytesRead] = 0;
        *text = pBuffer;
        operator delete(pBuffer);
        return nBytesRead;
    }
    return 0;
}
// PC 0x00637470 GOG 0x00637370 Xbox 0x0014CB90
unsigned long CExoFileInternal::Read(void* data, unsigned long size,
                                     unsigned long count)
{
    if (m_pFileHandle != NULL)
    {
        unsigned long nRead = fread(data, size, count, m_pFileHandle);
        if (nRead != count)
        {
            if (ferror(m_pFileHandle))
            {
                EXOLOG("CExoFile: read error in %s", m_sFileName.CStr());
                clearerr(m_pFileHandle);
                return 0;
            }
            if (feof(m_pFileHandle))
            {
                EXOLOG("CExoFile: unexpected end of %s", m_sFileName.CStr());
                clearerr(m_pFileHandle);
                return 0;
            }
        }
        return size * nRead;
    }
    return 0;
}
// PC 0x006374F0 GOG 0x006373F0 Xbox 0x0014CC10
void CExoFileInternal::ReadAsync(void* data, unsigned long size,
                                 unsigned long count)
{
    g_AsyncFileThread.Read(data, size, count, m_pFileHandle);
}
// PC 0x00637550 GOG 0x00637450
BOOL CExoFileInternal::ReadAsyncComplete()
{
    return g_AsyncFileThread.m_bComplete;
}

// PC 0x00637560 GOG 0x00637460 Xbox 0x0014CC70
unsigned long CExoFileInternal::Write(const char* text)
{
    if (m_pFileHandle != NULL)
    {
        return fwrite(text, 1, strlen(text), m_pFileHandle);
    }
    return 0;
}
// PC 0x006375A0 GOG 0x006374A0 Xbox 0x0014CCB0
DWORD WINAPI AsyncReadThreadProc(LPVOID lpParameter)
{
    while (!g_AsyncFileThread.m_bStop)
    {
        g_AsyncFileThread.m_csAsyncRead.EnterCriticalSection();
        g_AsyncFileThread.AsyncRead();
        g_AsyncFileThread.m_csAsyncRead.LeaveCriticalSection();
        SuspendThread(g_AsyncFileThread.m_hThread);
    }
    ExitThread(1);
}
// PC 0x00637660 GOG 0x00637560
CExoFileThread::CExoFileThread()
{
    m_bComplete = FALSE;
    m_bStop = FALSE;
    m_pFile = NULL;
    m_nBytesRead = 0;
    m_nCount = 0;
    m_nSize = 0;
    m_pBuffer = NULL;
    unsigned long nParameter = 0;
    m_hThread = CreateThread(NULL, 0x10000, AsyncReadThreadProc, &nParameter,
                             CREATE_SUSPENDED, &m_nThreadId);
    SetThreadPriority(m_hThread, THREAD_PRIORITY_LOWEST);
}
// PC 0x006376C0 GOG 0x006375C0 Xbox 0x0014CD70
void CExoAliasListInternal::Add(const CExoString& sAlias,
                                const CExoString& sPath)
{
    CExoString sNewAlias = sAlias;
    CExoString sNewPath = sPath;

    if (sNewPath == "")
    {
        return;
    }

    sNewAlias = sNewAlias.UpperCase();
    const char* pPath = sNewPath.CStr();
    if (pPath[sNewPath.GetLength() - 1] != '\\')
    {
        sNewPath = sNewPath + "\\";
    }

    BOOL bFound = FALSE;
    CExoAlias* pPrev = NULL;
    CExoAlias* pAlias = m_pAliasList;
    while (!bFound && pAlias != NULL)
    {
        if (pAlias->m_sAlias > sNewAlias)
        {
            bFound = TRUE;
        }
        else
        {
            pPrev = pAlias;
            pAlias = pAlias->m_pNext;
        }
    }

    CExoAlias* pNew = new CExoAlias;
    pNew->m_sAlias = sNewAlias;
    pNew->m_sPath = sNewPath;
    if (m_pAliasList == pAlias)
    {
        m_pAliasList = pNew;
    }
    pNew->m_pPrev = pPrev;
    pNew->m_pNext = pAlias;
    if (pPrev != NULL)
    {
        pPrev->m_pNext = pNew;
    }
    if (pAlias != NULL)
    {
        pAlias->m_pPrev = pNew;
    }
}

// Dead code: not in the PC executable
void CExoAliasListInternal::ChangePath(const CExoString& sAlias,  // Xbox 0x0014CEE0
                                   const CExoString& sPath)
{
    CExoString sNewAlias = sAlias;
    CExoString sNewPath = sPath;

    if (!(sNewPath == ""))
    {
        sNewAlias = sNewAlias.UpperCase();
        const char* pPath = sNewPath.CStr();
        if (pPath[sNewPath.GetLength() - 1] != '\\')
        {
            sNewPath = sNewPath + "\\";
        }

        BOOL bFound = FALSE;
        CExoAlias* pAlias = m_pAliasList;
        while (!bFound && pAlias != NULL)
        {
            if (pAlias->m_sAlias == sNewAlias)
            {
                pAlias->m_sPath = sNewPath;
                bFound = TRUE;
            }
            else
            {
                pAlias = pAlias->m_pNext;
            }
        }
        if (!bFound)
        {
            Add(sNewAlias, sNewPath);
        }
    }
}

// PC 0x00637880 GOG 0x00637780 Xbox 0x0014D1F0
CExoAliasListInternal::~CExoAliasListInternal()
{
    CExoAlias* pAlias = m_pAliasList;
    while (pAlias != NULL)
    {
        CExoAlias* pNext = pAlias->m_pNext;
        delete pAlias;
        pAlias = pNext;
    }
}

// Dead code: not in the PC executable
void CExoAliasListInternal::Clear()
{
    CExoAlias* pAlias = m_pAliasList;
    while (pAlias != NULL)
    {
        CExoAlias* pNext = pAlias->m_pNext;
        delete pAlias;
        m_pAliasList = NULL;
        pAlias = pNext;
    }
}

// Dead code: not in the PC executable
void CExoAliasListInternal::Delete(const CExoString& sAlias)
{
    CExoString sDeleteAlias = sAlias;

    if (sDeleteAlias == "")
    {
        return;
    }

    CExoAlias* pPrev = NULL;
    CExoAlias* pAlias = m_pAliasList;
    while (pAlias != NULL)
    {
        CExoAlias* pNext = pAlias->m_pNext;
        if (pAlias->m_sAlias.CompareNoCase(sDeleteAlias))
        {
            if (m_pAliasList == pAlias)
            {
                m_pAliasList = pAlias->m_pNext;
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
            return;
        }
        pPrev = pAlias;
        pAlias = pNext;
    }
}

// Dead code: not in the PC executable
unsigned long CExoFileInternal::ReadAsyncBytesRead()
{
    return g_AsyncFileThread.m_nBytesRead;
}
