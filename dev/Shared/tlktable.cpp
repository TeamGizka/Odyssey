#include "tlktable.h"
#include "ResMan/ResourceManager.h"
#include "ResMan/Resource.h"
#include "WorldDatabase/WorldDatabase.h"
#include "Messages/MessageDispatcher.h"
#include "../game/clientcore/include/coptions.h"

using ECBase::ECString;

// PC 0x004E4230
Messages::MessageType* RimLoadedMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x004E4270
Messages::MessageType* RimUnloadedMessage::GetType() const
{
    return GetStaticType();
}

// PC 0x004E45D0
CTlkFile::CTlkFile(ECString sFileName)
    : m_Reader(NULL, 0)
{
    m_sFileName = sFileName;
}

// PC 0x004E46E0
CTlkFile* CTlkTable::OpenRimFile(ECString sRimName)
{
    CTlkFile* pFile = NULL;
    Resource* pResource = ResourceManager::GetInstance()->GetResource(sRimName + ".tlk", WorldDatabase::s_nImmediatePriority, 0, false);
    if (pResource != NULL && pResource->GetStatus() == Resource::RESOURCE_STATUS_LOADED)
    {
        pFile = new CTlkFile(sRimName);
        pFile->m_Reader = GFFReader((const char*)pResource->GetData(), pResource->m_nSize);
    }
    return pFile;
}

// PC 0x004E47F0
const wchar_t* CTlkFile::GetString(unsigned int nStrRef) const
{
    GFFStructReader cRoot = m_Reader.GetRootStruct();
    GFFStructListReader cStrings = cRoot.GetListByLabel(TLK_TALK_STRING_LIST);
    if (cStrings.m_pList != NULL)
    {
        unsigned int nCount = cStrings.GetElementCount();
        unsigned int nHash = ~nStrRef + (nStrRef << 15);
        nHash = nHash ^ (nHash >> 12);
        nHash = nHash + (nHash << 2);
        nHash = nHash ^ (nHash >> 4);
        nHash = nHash * 2057;
        nHash = nHash ^ (nHash >> 16);
        unsigned int nStart = nHash % nCount;
        unsigned int nIndex = nStart;
        do
        {
            unsigned int nId = cStrings.GetElement(nIndex).GetValueByLabel(TLK_TALK_STRING_ID, 0u);
            if (nId == nStrRef)
            {
                return cStrings.GetElement(nIndex).GetValueByLabel(TLK_TALK_STRING, (const wchar_t*)NULL);
            }
            if (nId == 0xFFFFFFFF)
            {
                break;
            }
            nIndex = (nIndex + 1) % nCount;
        } while (nIndex != nStart);
    }
    return NULL;
}

// PC 0x004E4990
bool CTlkTable::FetchInternal(unsigned int nStrRef, ECString& sResult, bool bParseTokens)
{
    for (unsigned int nFile = 0; nFile < m_aFiles.GetSize(); nFile++)
    {
        const wchar_t* szString = m_aFiles[nFile].m_pFile->GetString(nStrRef);
        if (szString != NULL)
        {
            sResult = szString;
            return true;
        }
    }
    return false;
}

// PC 0x004E4BD0
bool CTlkTable::CloseFile(const ECString& sFileName)
{
    for (unsigned int nFile = 0; nFile < m_aFiles.GetSize(); nFile++)
    {
        CTlkFile* pFile = m_aFiles[nFile].m_pFile;
        if (pFile != NULL && pFile->m_sFileName == sFileName)
        {
            delete pFile;
            m_aFiles.RemoveAt(nFile);
            nFile--;
        }
    }
    return true;
}

// PC 0x004E4CA0
CTlkTable::~CTlkTable()
{
    for (unsigned int nFile = 0; nFile < m_aFiles.GetSize(); nFile++)
    {
        CTlkFile* pFile = m_aFiles[nFile].m_pFile;
        if (pFile != NULL)
        {
            delete pFile;
        }
    }
}

// PC 0x004E4D90
Messages::MessageType* CTlkTable::GetType() const
{
    return GetStaticType();
}

// PC 0x004E4E50
bool CTlkTable::HandleMessage(const RimUnloadedMessage& a_Message)
{
    return CloseFile(a_Message.m_sRimName);
}

// PC 0x004E5770
bool CTlkTable::HandleMessage(const RimLoadedMessage& a_Message)
{
    CTlkFile* pFile = OpenRimFile(a_Message.m_sRimName);
    if (pFile != NULL)
    {
        STlkFileEntry cEntry;
        cEntry.m_pFile = pFile;
        m_aFiles.Add(cEntry);
    }
    return true;
}

// PC 0x004E5810
bool CTlkTable::OpenFile(const ECString& sFileName, const ECString& sLanguage, bool bFeminine)
{
    ECString sName = sFileName + sLanguage + (bFeminine ? "_f" : "");
    ResourceProxy cResource = WorldDatabase::DemandResource(sName + ".tlk");
    if (cResource.GetStatus() == Resource::RESOURCE_STATUS_LOADED)
    {
        CTlkFile* pFile = new CTlkFile(sFileName);
        pFile->m_Reader = GFFReader((const char*)cResource.GetData(), cResource.GetSize());
        STlkFileEntry cEntry;
        cEntry.m_pFile = pFile;
        cEntry.m_Resource = cResource;
        cEntry.m_bFeminine = bFeminine;
        m_aFiles.Add(cEntry);
        return true;
    }
    return false;
}

// PC 0x004E5A80
bool CTlkTable::OpenFile(const ECString& sFileName)
{
    ECString sName = sFileName;
    ECString sLanguage = L"_" + g_pClientOptions->m_attrLocale.GetValue();
    if (!ResourceManager::GetInstance()->ResourceExists(sName + sLanguage + ".tlk"))
    {
        sLanguage = L"_en-us";
    }
    if (!OpenFile(sName, sLanguage, false))
    {
        return false;
    }
    if (ResourceManager::GetInstance()->ResourceExists(sName + sLanguage + "_f.tlk") != false)
    {
        OpenFile(sName, sLanguage, true);
    }
    return true;
}

// PC 0x004E5CF0
void CTlkTable::SetGender(unsigned char nGender)
{
    for (unsigned int nFile = 0; nFile < m_aFiles.GetSize(); nFile++)
    {
        STlkFileEntry cEntry = m_aFiles[nFile];
        ECString sFileName = cEntry.m_pFile->m_sFileName;
        if (cEntry.m_bFeminine)
        {
            if (nGender == GENDER_FEMALE)
            {
                m_aFiles.RemoveAt(nFile);
                m_aFiles.InsertAt(cEntry, 0);
            }
        }
        else if (nGender == GENDER_MALE)
        {
            m_aFiles.RemoveAt(nFile);
            m_aFiles.InsertAt(cEntry, 0);
        }
    }
}

// PC 0x004E5EF0
CTlkTable::CTlkTable(const CTlkTable& a_Other)
    : Messages::MessageObserver(a_Other)
    , m_nCurGender(a_Other.m_nCurGender)
    , m_nLanguage(a_Other.m_nLanguage)
    , m_aFiles(a_Other.m_aFiles)
{
}

// PC 0x004E5F70
Messages::MessageReceiver* CTlkTable::Clone() const
{
    return new CTlkTable(*this);
}

// PC 0x004E5FE0
void CTlkTable::RegisterMessageHandlers()
{
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CTlkTable, RimLoadedMessage, &CTlkTable::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CTlkTable, RimUnloadedMessage, &CTlkTable::HandleMessage>();
}

// PC 0x004E6000
void CTlkTable::RegisterType()
{
    if (GetStaticType()->m_nId == -1)
    {
        Messages::MessageObserver::RegisterType();
        CTlkTable::RegisterMessageHandlers();
    }
}

// PC 0x004E6060
CTlkTable::CTlkTable()
    : m_nCurGender(0)
    , m_nLanguage(0)
{
    CTlkTable::RegisterMessageHandlers();
}
