#ifndef __EXORESFILE_H__
#define __EXORESFILE_H__

#include "exobase.h"

class CExoPackedFile
{
public:
    CExoPackedFile()
    {
        m_bLoaded = 0;
        m_bHeaderLoaded = 0;
    }

    virtual ~CExoPackedFile();

    virtual void AddRefCount() = 0;
    virtual BOOL CloseFile() = 0;
    virtual void DeleteRefCount() = 0;
    virtual CExoFile* GetFile();
    virtual unsigned int GetResourceSize(unsigned long nId) = 0;
    virtual BOOL Initialize() = 0;
    virtual BOOL OpenFile() = 0;
    virtual unsigned int ReadResource(unsigned long nId, void* pBuffer,
                                      unsigned long nSize,
                                      unsigned long nOffset) = 0;
    virtual void ReadResourceAsync(unsigned long nId, void* pBuffer,
                                   unsigned long nSize,
                                   unsigned long nOffset) = 0;
    virtual BOOL LoadHeader() = 0;
    virtual BOOL UnloadHeader() = 0;

    CExoString m_sFileName;
    unsigned short m_wDrives;
    unsigned int m_nFileSize;
    CExoFile* m_pExoFile;
    int m_nRefCount;
    BOOL m_bLoaded;
    BOOL m_bHeaderLoaded;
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
    int nOffset;
    unsigned int nSize;
    unsigned int nType;
};

class CExoResFile : public CExoPackedFile
{
public:
    CExoResFile();

    virtual ~CExoResFile();

    virtual void AddRefCount();
    virtual BOOL CloseFile();
    virtual void DeleteRefCount();
    virtual unsigned int GetResourceSize(unsigned long nId);
    virtual BOOL Initialize();
    virtual BOOL OpenFile();
    virtual unsigned int ReadResource(unsigned long nId, void* pBuffer,
                                      unsigned long nSize,
                                      unsigned long nOffset);
    virtual void ReadResourceAsync(unsigned long nId, void* pBuffer,
                                   unsigned long nSize, unsigned long nOffset);
    virtual BOOL LoadHeader();
    virtual BOOL UnloadHeader();

    CExoResFileHeader* m_pBiffHeader;
    CExoResFileEntry* m_pBiffVarResEntry;
};

#endif
