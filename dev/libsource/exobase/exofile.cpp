#include <string.h>
#include "exobase.h"
#include "exofileinternal.h"
// PC 0x005E6810  Xbox 0x00134990
CExoAliasList::CExoAliasList()
{
    m_pcExoAliasListInternal = new CExoAliasListInternal;
}
// PC 0x005E6880  Xbox 0x00134A00
void CExoAliasList::Add(const CExoString& sAlias, const CExoString& sPath)
{
    m_pcExoAliasListInternal->Add(sAlias, sPath);
}
// Dead code: not in the PC executable
void CExoAliasList::Clear()
{
    m_pcExoAliasListInternal->Clear();
}

// Dead code: not in the PC executable
void CExoAliasList::Delete(const CExoString& sAlias)
{
    m_pcExoAliasListInternal->Delete(sAlias);
}

// Dead code: not in the PC executable
// Xbox 0x00134A10
void CExoAliasList::ChangePath(const CExoString& sAlias, const CExoString& sPath)
{
    m_pcExoAliasListInternal->ChangePath(sAlias, sPath);
}
// PC 0x005E6890  Xbox 0x00134A20
const CExoString& CExoAliasList::GetAliasPath(const CExoString& sAlias,
                                              int nLength) const
{
    return m_pcExoAliasListInternal->GetAliasPath(sAlias, nLength);
}
// PC 0x005E68A0  Xbox 0x00134A30
CExoString CExoAliasList::ResolveFileName(const CExoString& sAlias,
                                          RESTYPE nResType) const
{
    return m_pcExoAliasListInternal->ResolveFileName(sAlias, nResType);
}
// PC 0x005E68D0  Xbox 0x00134A60
CExoFile::CExoFile(const CExoString& path, RESTYPE resourceType,
                   const CExoString& mode)
{
    m_pcExoFileInternal = new CExoFileInternal(path, resourceType, mode);
}
// PC 0x005E6940  Xbox 0x00134AD0
unsigned long CExoFile::GetOffset()
{
    return m_pcExoFileInternal->GetOffset();
}
// PC 0x005E6950  Xbox 0x00134AE0
int CExoFile::GetSize()
{
    return m_pcExoFileInternal->GetSize();
}
// PC 0x005E6960  Xbox 0x00134AF0
unsigned long CExoFile::Read(void* data, unsigned long size,
                             unsigned long count)
{
    return m_pcExoFileInternal->Read(data, size, count);
}
// PC 0x005E6970  Xbox 0x00134B00
unsigned long CExoFile::Read(CExoString& text, unsigned long count)
{
    return m_pcExoFileInternal->Read(&text, count);
}
// PC 0x005E6980  Xbox 0x00134B10
void CExoFile::ReadAsync(void* data, unsigned long size, unsigned long count)
{
    m_pcExoFileInternal->ReadAsync(data, size, count);
}
// PC 0x005E6990  Xbox 0x00134B20
BOOL CExoFile::ReadAsyncComplete()
{
    return m_pcExoFileInternal->ReadAsyncComplete();
}
// PC 0x005E69A0  Xbox 0x00134BE0
unsigned long CExoFile::Write(const void* data, unsigned long size,
                              unsigned long count)
{
    return m_pcExoFileInternal->Write(data, size, count);
}
// PC 0x005E69B0  Xbox 0x00134B50
CExoAliasList::~CExoAliasList()
{
    if (m_pcExoAliasListInternal != NULL)
    {
        delete m_pcExoAliasListInternal;
        m_pcExoAliasListInternal = NULL;
    }
}
// PC 0x005E69E0  Xbox 0x00134B80
CExoFile::~CExoFile()
{
    if (m_pcExoFileInternal)
    {
        delete m_pcExoFileInternal;
        m_pcExoFileInternal = 0;
    }
}
// Dead code: not in the PC executable
BOOL CExoFile::Eof()
{
    return m_pcExoFileInternal->Eof();
}
// PC 0x005E6A10  Xbox 0x00134BB0
BOOL CExoFile::FileOpened()
{
    return m_pcExoFileInternal->FileOpened();
}
// PC 0x005E6A20  Xbox 0x00134BC0
BOOL CExoFile::Flush()
{
    return m_pcExoFileInternal->Flush();
}
// PC 0x005E6A40  Xbox 0x00134B40
unsigned long CExoFile::Write(const char* text)
{
    return m_pcExoFileInternal->Write(text);
}
// PC 0x005E6A70  Xbox 0x00134C10
unsigned long CExoFile::Write(const CExoString& text)
{
    return m_pcExoFileInternal->Write(text);
}
// PC 0x005E6AA0  Xbox 0x00134C50
BOOL CExoFile::Seek(int offset, int origin)
{
    return m_pcExoFileInternal->Seek(offset, origin);
}
// PC 0x005E6AD0  Xbox 0x00134C80
BOOL CExoFile::SeekBeginning()
{
    return m_pcExoFileInternal->SeekBeginning();
}
// PC 0x005E6AF0  Xbox 0x00134CA0
BOOL CExoFile::SeekEnd()
{
    return m_pcExoFileInternal->SeekEnd();
}

#ifndef _XBOX
inline unsigned long CExoFileInternal::Write(const char* text)  // Xbox 0x00138AB0
{
    return Write(text, 1, strlen(text));
}
#endif

inline unsigned long CExoFileInternal::Write(const CExoString& text)
{
#ifdef _XBOX
    if (m_pFileHandle != NULL)
    {
        return fwrite(text.CStr(), 1, text.GetLength(), m_pFileHandle);
    }
    return 0;
#else
    return Write(text.CStr(), 1, text.GetLength());
#endif
}

inline BOOL CExoFileInternal::FileOpened()
{
    return m_pFileHandle != NULL;
}

inline BOOL CExoFileInternal::Flush()
{
    return m_pFileHandle ? (fflush(m_pFileHandle) == 0) : FALSE;
}

inline BOOL CExoFileInternal::Seek(int offset, int origin)
{
    return m_pFileHandle ? (fseek(m_pFileHandle, offset, origin) == 0) : FALSE;
}

inline BOOL CExoFileInternal::SeekBeginning()
{
    return m_pFileHandle ? (fseek(m_pFileHandle, 0, 0) == 0) : FALSE;
}

inline BOOL CExoFileInternal::SeekEnd()
{
    return m_pFileHandle ? (fseek(m_pFileHandle, 0, 2) == 0) : FALSE;
}

inline BOOL CExoFileInternal::Eof()
{
    return m_pFileHandle ? feof(m_pFileHandle) : FALSE;
}

// Dead code: not in the PC executable
// Xbox 0x00134B30
unsigned long CExoFile::ReadAsyncBytesRead()
{
    return m_pcExoFileInternal->ReadAsyncBytesRead();
}
