#include <string.h>
#include "exobase.h"
#include "exofileinternal.h"
// PC 0x00632140 GOG 0x00632030 Xbox 0x001495D0
CExoAliasList::CExoAliasList()
{
    m_pcExoAliasListInternal = new CExoAliasListInternal;
}
// PC 0x006321B0 GOG 0x006320A0 Xbox 0x00149600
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

#ifdef _XBOX

void CExoAliasList::ChangePath(const CExoString& sAlias, const CExoString& sPath)  // Xbox 0x00149610
{
    m_pcExoAliasListInternal->ChangePath(sAlias, sPath);
}
#endif
// PC 0x006321C0 GOG 0x006320B0 Xbox 0x00149620
const CExoString& CExoAliasList::GetAliasPath(const CExoString& sAlias,
                                              int nLength) const
{
    return m_pcExoAliasListInternal->GetAliasPath(sAlias, nLength);
}
// PC 0x006321D0 GOG 0x006320C0 Xbox 0x00149630
CExoString CExoAliasList::ResolveFileName(const CExoString& sAlias,
                                          RESTYPE nResType) const
{
    return m_pcExoAliasListInternal->ResolveFileName(sAlias, nResType);
}
// PC 0x00632200 GOG 0x006320F0 Xbox 0x00149650
CExoFile::CExoFile(const CExoString& path, RESTYPE resourceType,
                   const CExoString& mode)
{
    m_pcExoFileInternal = new CExoFileInternal(path, resourceType, mode);
}
// PC 0x00632270 GOG 0x00632160 Xbox 0x00149690
unsigned long CExoFile::GetOffset()
{
    return m_pcExoFileInternal->GetOffset();
}
// PC 0x00632280 GOG 0x00632170 Xbox 0x001496A0
int CExoFile::GetSize()
{
    return m_pcExoFileInternal->GetSize();
}
// PC 0x00632290 GOG 0x00632180 Xbox 0x001496B0
unsigned long CExoFile::Read(void* data, unsigned long size,
                             unsigned long count)
{
    return m_pcExoFileInternal->Read(data, size, count);
}
// PC 0x006322A0 GOG 0x00632190 Xbox 0x001496C0
unsigned long CExoFile::Read(CExoString& text, unsigned long count)
{
    return m_pcExoFileInternal->Read(&text, count);
}
// PC 0x006322B0 GOG 0x006321A0 Xbox 0x001496D0
void CExoFile::ReadAsync(void* data, unsigned long size, unsigned long count)
{
    m_pcExoFileInternal->ReadAsync(data, size, count);
}
// PC 0x006322C0 GOG 0x006321B0 Xbox 0x001496E0
BOOL CExoFile::ReadAsyncComplete()
{
    return m_pcExoFileInternal->ReadAsyncComplete();
}
// PC 0x006322D0 GOG 0x006321C0 Xbox 0x00149700
unsigned long CExoFile::Write(const char* text)
{
    return m_pcExoFileInternal->Write(text);
}
// PC 0x006322E0 GOG 0x006321D0 Xbox 0x00149710
CExoAliasList::~CExoAliasList()
{
    if (m_pcExoAliasListInternal != NULL)
    {
        delete m_pcExoAliasListInternal;
        m_pcExoAliasListInternal = NULL;
    }
}
// PC 0x00632310 GOG 0x00632200 Xbox 0x00149740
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
// PC 0x00632340 GOG 0x00632230 Xbox 0x00149770
BOOL CExoFile::FileOpened()
{
    return m_pcExoFileInternal->FileOpened();
}
// PC 0x00632350 GOG 0x00632240 Xbox 0x00149780
BOOL CExoFile::Flush()
{
    return m_pcExoFileInternal->Flush();
}
// PC 0x00632370 GOG 0x00632260 Xbox 0x001497A0
unsigned long CExoFile::Write(const void* data, unsigned long size,
                              unsigned long count)
{
    return m_pcExoFileInternal->Write(data, size, count);
}
// PC 0x006323A0 GOG 0x00632290 Xbox 0x001497D0
unsigned long CExoFile::Write(const CExoString& text)
{
    return m_pcExoFileInternal->Write(text);
}
// PC 0x006323F0 GOG 0x006322E0 Xbox 0x00149820
BOOL CExoFile::Seek(int offset, int origin)
{
    return m_pcExoFileInternal->Seek(offset, origin);
}
// PC 0x00632420 GOG 0x00632310 Xbox 0x00149850
BOOL CExoFile::SeekBeginning()
{
    return m_pcExoFileInternal->SeekBeginning();
}
// PC 0x00632440 GOG 0x00632330 Xbox 0x00149870
BOOL CExoFile::SeekEnd()
{
    return m_pcExoFileInternal->SeekEnd();
}

inline unsigned long CExoFileInternal::Write(const void* data,
                                             unsigned long size,
                                             unsigned long count)
{
    if (m_pFileHandle != NULL)
    {
        return size * fwrite(data, size, count, m_pFileHandle);
    }
    return 0;
}

inline unsigned long CExoFileInternal::Write(const CExoString& text)
{
    if (m_pFileHandle != NULL)
    {
        return fwrite(text.CStr(), 1, text.GetLength(), m_pFileHandle);
    }
    return 0;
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

#ifdef _XBOX

unsigned long CExoFile::ReadAsyncBytesRead()  // Xbox 0x001496F0
{
    return m_pcExoFileInternal->ReadAsyncBytesRead();
}
#endif
