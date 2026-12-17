#ifndef __EXORESFILE_H__
#define __EXORESFILE_H__

#include "exobase.h"

class CExoPackedFile
{
public:
    CExoPackedFile()
    {
        m_bFileOpened = 0;
        m_bHeaderLoaded = 0;
    }

    virtual ~CExoPackedFile();

    virtual void AddRefCount() = 0;
    virtual int CloseFile() = 0;
    virtual void DeleteRefCount() = 0;
    virtual CExoFile* GetFile();
    virtual unsigned int GetResourceSize(unsigned int nId) = 0;
    virtual int Initialize() = 0;
    virtual int OpenFile() = 0;
    virtual unsigned int ReadResource(unsigned int nId, void* pBuffer,
                                      unsigned int nSize,
                                      unsigned int nOffset) = 0;
    virtual void ReadResourceAsync(unsigned int nId, void* pBuffer,
                                   unsigned int nSize,
                                   unsigned int nOffset) = 0;
    virtual int LoadHeader() = 0;
    virtual int UnloadHeader() = 0;

    CExoString m_sFileName;
    unsigned short m_nResourceType;
    unsigned int m_nFileSize;
    CExoFile* m_pFile;
    int m_nRefCount;
    int m_bFileOpened;
    int m_bHeaderLoaded;
};

struct CExoResFileHeader
{
    char szFileType[4];
    char szVersion[4];
    unsigned int nVariableResourceCount;
    unsigned int nFixedResourceCount;
    unsigned int nVariableTableOffset;
};

struct CExoResFileEntry
{
    unsigned int nId;
    unsigned int nOffset;
    unsigned int nSize;
    unsigned int nType;
};

class CExoResFile : public CExoPackedFile
{
public:
    CExoResFile();

    virtual ~CExoResFile();

    virtual void AddRefCount();
    virtual int CloseFile();
    virtual void DeleteRefCount();
    virtual unsigned int GetResourceSize(unsigned int nId);
    virtual int Initialize();
    virtual int OpenFile();
    virtual unsigned int ReadResource(unsigned int nId, void* pBuffer,
                                      unsigned int nSize,
                                      unsigned int nOffset);
    virtual void ReadResourceAsync(unsigned int nId, void* pBuffer,
                                   unsigned int nSize, unsigned int nOffset);
    virtual int LoadHeader();
    virtual int UnloadHeader();

    CExoResFileHeader* m_pHeader;
    CExoResFileEntry* m_pResourceTable;
};

#endif
