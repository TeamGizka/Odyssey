#ifndef ERFSOURCE_H
#define ERFSOURCE_H

#include "ResourceSource.h"
#include "Resource.h"

class CBWCBase;

namespace ECFileAccess
{
class FileAccess;
}

namespace ECResMan
{

struct ErfHeader
{
    wchar_t      m_szFileType[8];
    unsigned int m_nResourceCount;
    unsigned int m_nBuildYear;
    unsigned int m_nBuildDay;
    unsigned int m_nDescription;
};

struct ErfHeaderV22
{
    wchar_t       m_szFileType[8];
    unsigned int  m_nResourceCount;
    unsigned int  m_nBuildYear;
    unsigned int  m_nBuildDay;
    unsigned int  m_nDescription;
    unsigned int  m_nFlags;
    unsigned int  m_nModuleId;
    unsigned char m_aPasswordDigest[16];
};

struct ErfEntry
{
    wchar_t      m_szName[32];
    unsigned int m_nOffset;
    unsigned int m_nSize;
};

struct ErfEntryV22
{
    wchar_t      m_szName[32];
    unsigned int m_nOffset;
    unsigned int m_nStoredSize;
    unsigned int m_nSize;
};

class ErfSource : public ResourceSource
{
public:
    enum ErfVersion
    {
        ERF_VERSION_V20 = 0,
        ERF_VERSION_V22 = 1
    };

    enum
    {
        ERF_FLAG_GPU = 0x10,
        ERF_ENCRYPTION_MASK = 0xF0,
        ERF_ENCRYPTION_NONE = 0x00,
        ERF_ENCRYPTION_XOR = 0x10,
        ERF_ENCRYPTION_BLOWFISH = 0x20
    };

    ErfSource(const ECBase::ECString& a_sName, int a_nPriority, bool a_bOverride);
    virtual ~ErfSource();

    virtual bool ReadResource(Resource* a_pResource, int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking);
    virtual bool Update(bool a_bForce, bool a_bFull);
    virtual bool AddResource(const ECBase::ECString& a_sName, unsigned int a_nSize);
    virtual bool DecryptResource(void* a_pData, unsigned int a_nSize);
    virtual void Unload();
    virtual int GetSourceType()
    {
        return SOURCE_TYPE_ERF;
    }

    bool ReadHeader(unsigned int* a_pnResourceCount, unsigned int* a_pnCompression, unsigned short* a_pnFlags);
    bool Initialize();
    bool SetPassword(const ECBase::ECString& a_sPassword);
    bool ReadIndex(unsigned int a_nResourceCount, ECBase::ECString* a_pNames);
    bool ReloadIndex();

    static ResourceSource* __stdcall Create(const ECBase::ECString& a_sName, int a_nPriority, const ECBase::ECDynArray<ECBase::ECString>* a_pExclusionList, bool a_bDetectChanges, bool a_bOverride);

    int                           m_nVersion;
    unsigned int                  m_nFlags;
    unsigned int                  m_nModuleId;
    unsigned char                 m_aPasswordDigest[16];
    CBWCBase*                     m_pCipher;
    unsigned __int64              m_nKey;
    ECFileAccess::FileAccess*     m_pFile;
    ECBase::ECDynArray<Resource>  m_aResources;
    bool                          m_bModified;

protected:
    ErfSource()
        : ResourceSource(ECBase::ECString(L""), 0, false)
        , m_nVersion(ERF_VERSION_V20)
        , m_nFlags(0)
        , m_nModuleId(0)
        , m_pCipher(NULL)
        , m_nKey(0)
        , m_aResources(0)
    {
    }
};

}

#endif // ERFSOURCE_H
