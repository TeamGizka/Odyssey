#include "Resource.h"
#include "ResourceSource.h"
#include "ResourceManager.h"
#include "RIMSource.h"

using namespace ECBase;
using namespace ECResMan;

// PC 0x004BE890
Resource::Resource()
{
    m_pSource = NULL;
    m_pData = NULL;
    m_pReadRequest = NULL;
    m_eStatus = RESOURCE_STATUS_UNLOADED;
    m_nReferences = 0;
    m_bUnavailable = false;
    m_bDataValid = false;
    m_bExternalData = false;
    m_bDecoded = false;
    m_nOffset = 0xFFFFFFFF;
    m_nStoredSize = 0xFFFFFFFF;
    m_nSize = 0xFFFFFFFF;
}

// PC 0x004BE8D0
void Resource::AddReference()
{
    m_nReferences++;
}

// PC 0x004BE8E0
ReadRequest* Resource::GetReadRequest()
{
    if (m_pReadRequest == NULL)
    {
        m_pReadRequest = new ReadRequest(this);
    }
    return m_pReadRequest;
}

// PC 0x004BE950
void Resource::Decode()
{
    if (!m_bDecoded && m_pSource->Lock(false))
    {
        if (m_pSource->DecryptResource(m_pData, m_nStoredSize))
        {
            ECString sExtension = GetResourceExtension(m_sName);
            ResourceCodec* pCodec = GetResourceCodec(sExtension);
            if (pCodec != NULL)
            {
                void* pResult = NULL;
                unsigned int nResultSize = 0;
                if (pCodec->Decode(m_pData, m_nStoredSize, this, &pResult, &nResultSize) == true)
                {
                    if (!pCodec->IsInPlace())
                    {
                        if (!m_bExternalData)
                        {
                            delete m_pData;
                        }
                        m_pData = pResult;
                    }
                    m_eStatus = RESOURCE_STATUS_LOADED;
                }
                else
                {
                    m_eStatus = RESOURCE_STATUS_FAILED;
                }
            }
            else
            {
                m_eStatus = RESOURCE_STATUS_LOADED;
            }
        }
        else
        {
            m_eStatus = RESOURCE_STATUS_FAILED;
        }
        m_bDecoded = true;
        m_pSource->Unlock();
    }
}

// PC 0x004BEA90
void Resource::DeleteReadRequest()
{
    ReadRequest* pRequest = m_pReadRequest;
    m_pReadRequest = NULL;
    pRequest->m_CriticalSection.Unlock();
    delete pRequest;
}

// PC 0x004BEAC0
Resource::~Resource()
{
    if (m_pReadRequest != NULL)
    {
        m_pReadRequest->m_CriticalSection.Lock(INFINITE);
        if (m_pReadRequest->m_eState == ReadRequest::READ_STATE_QUEUED || m_pReadRequest->m_eState == ReadRequest::READ_STATE_READING)
        {
            m_pReadRequest->m_eState = ReadRequest::READ_STATE_CANCELLED;
            m_pReadRequest->m_CriticalSection.Unlock();
        }
        else
        {
            DeleteReadRequest();
        }
    }
    if (!m_bExternalData)
    {
        if (m_pData != NULL)
        {
            delete m_pData;
            m_pData = NULL;
        }
    }
    else if (m_eStatus == RESOURCE_STATUS_LOADED && m_pData != NULL)
    {
        ResourceCodec* pCodec = GetResourceCodec(GetResourceExtension(m_sName));
        if (pCodec != NULL)
        {
            pCodec->Release(m_pData, m_nSize, this);
            if (!pCodec->IsInPlace())
            {
                m_pData = NULL;
            }
        }
    }
}

// PC 0x004BEBC0
int Resource::GetStatus()
{
    if (m_eStatus == RESOURCE_STATUS_LOADING)
    {
        ResourceSource* pSource = m_pSource;
        if (pSource->Lock(false))
        {
            if (m_pReadRequest != NULL)
            {
                if (m_pReadRequest->m_CriticalSection.Lock(0))
                {
                    switch (m_pReadRequest->m_eState)
                    {
                    case ReadRequest::READ_STATE_COMPLETE:
                        m_eStatus = RESOURCE_STATUS_LOADED;
                        DeleteReadRequest();
                        break;
                    case ReadRequest::READ_STATE_QUEUED:
                    case ReadRequest::READ_STATE_READING:
                        m_eStatus = RESOURCE_STATUS_LOADING;
                        break;
                    case ReadRequest::READ_STATE_FAILED:
                        m_eStatus = RESOURCE_STATUS_FAILED;
                        DeleteReadRequest();
                        break;
                    case ReadRequest::READ_STATE_IDLE:
                    case ReadRequest::READ_STATE_CANCELLED:
                        m_eStatus = RESOURCE_STATUS_UNLOADED;
                        break;
                    }
                    if (m_pReadRequest != NULL)
                    {
                        m_pReadRequest->m_CriticalSection.Unlock();
                        pSource->Unlock();
                        return m_eStatus;
                    }
                }
            }
            else if (pSource->GetSourceType() != SOURCE_TYPE_RIM || pSource->m_bRemoved)
            {
                m_eStatus = RESOURCE_STATUS_UNLOADED;
            }
            else if (ResourceManager::s_nMainThreadId == 0xFFFFFFFF || GetCurrentThreadId() == ResourceManager::s_nMainThreadId)
            {
                ((RIMSource*)m_pSource)->FinishLoad();
                pSource->Unlock();
                return m_eStatus;
            }
            pSource->Unlock();
        }
    }
    return m_eStatus;
}

// PC 0x004BECD0
void Resource::Load(int a_nPriority, Multithreading::Task* a_pCompletionTask, bool a_bBlocking)
{
    ResourceSource* pSource = m_pSource;
    if (!pSource->m_bRemoved && m_eStatus != RESOURCE_STATUS_LOADING && m_eStatus != RESOURCE_STATUS_LOADED && m_nSize > 0)
    {
        m_eStatus = RESOURCE_STATUS_LOADING;
        if (m_nOffset != 0xFFFFFFFF)
        {
            if (pSource->ReadResource(this, a_nPriority, a_pCompletionTask, a_bBlocking) != true)
            {
                m_eStatus = RESOURCE_STATUS_FAILED;
            }
        }
        else
        {
            Resource* pOverride = ResourceManager::GetInstance()->FindOverride(m_sName, pSource->m_sName, a_nPriority, 0);
            if (pOverride != this && pOverride != NULL)
            {
                while (pOverride->GetStatus() == RESOURCE_STATUS_LOADING)
                {
                    ResourceManager::GetInstance()->Unlock();
                    ECBase::SwitchToThread();
                    ResourceManager::GetInstance()->Lock(false);
                }
                if (pOverride->GetStatus() == RESOURCE_STATUS_LOADED)
                {
                    m_pData = new unsigned char[pOverride->m_nSize];
                    if (m_pData != NULL)
                    {
                        memcpy(m_pData, pOverride->m_pData, pOverride->m_nSize);
                        m_eStatus = RESOURCE_STATUS_LOADED;
                        return;
                    }
                }
            }
            m_eStatus = RESOURCE_STATUS_FAILED;
        }
    }
}

// PC 0x004BEDE0
bool Resource::Unload()
{
    bool bResult = false;
    if (m_pSource->Lock(false))
    {
        if (m_nReferences == 0 && !m_bExternalData)
        {
            if (m_pReadRequest != NULL)
            {
                m_pReadRequest->m_CriticalSection.Lock(INFINITE);
                if (m_pReadRequest->m_eState == ReadRequest::READ_STATE_QUEUED || m_pReadRequest->m_eState == ReadRequest::READ_STATE_READING)
                {
                    m_pReadRequest->m_eState = ReadRequest::READ_STATE_CANCELLED;
                    m_pReadRequest->Unlock();
                    m_pReadRequest = NULL;
                }
                else
                {
                    DeleteReadRequest();
                    delete m_pData;
                    m_pData = NULL;
                    m_bDataValid = false;
                    m_eStatus = RESOURCE_STATUS_UNLOADED;
                }
            }
            if (m_eStatus == RESOURCE_STATUS_LOADED)
            {
                if (m_pData != NULL)
                {
                    ECString sExtension = GetResourceExtension(m_sName);
                    ResourceCodec* pCodec = GetResourceCodec(sExtension);
                    if (pCodec != NULL && m_bDecoded)
                    {
                        pCodec->Release(m_pData, m_nSize, this);
                        if (!pCodec->IsInPlace())
                        {
                            m_pData = NULL;
                        }
                    }
                    delete m_pData;
                    m_pData = NULL;
                }
                m_eStatus = RESOURCE_STATUS_UNLOADED;
                m_bDecoded = false;
                m_bDataValid = false;
            }
            bResult = true;
        }
        m_pSource->Unlock();
    }
    return bResult;
}

// PC 0x004BEF40
bool Resource::SetData(unsigned int a_nSize, unsigned int a_nStoredSize, void* a_pData)
{
    bool bResult = false;
    while (GetStatus() == RESOURCE_STATUS_LOADING)
    {
        ResourceManager::GetInstance()->Unlock();
        ECBase::SwitchToThread();
        ResourceManager::GetInstance()->Lock(false);
    }
    if (m_pSource->Lock(false))
    {
        if (m_nReferences == 0 && !m_bExternalData)
        {
            bResult = true;
            m_nStoredSize = a_nStoredSize;
            m_nSize = a_nSize;
            m_bUnavailable = false;
            delete m_pData;
            m_pData = a_pData;
            if (a_pData != NULL)
            {
                m_bDataValid = true;
                m_bDecoded = false;
                Decode();
                m_pSource->Unlock();
                return bResult;
            }
            m_bDataValid = false;
            m_eStatus = RESOURCE_STATUS_UNLOADED;
        }
        m_pSource->Unlock();
    }
    return bResult;
}

// PC 0x004BF010
void Resource::RemoveReference()
{
    if (m_nReferences > 0)
    {
        m_nReferences--;
    }
    if (m_nReferences == 0)
    {
        Unload();
    }
}

// PC 0x004BF030
void Resource::SetExternalData(void* a_pData, unsigned int a_nSize)
{
    Unload();
    m_pData = a_pData;
    m_nSize = a_nSize;
    m_nStoredSize = a_nSize;
    m_bExternalData = true;
    Decode();
    m_pReadRequest = NULL;
}

// PC 0x004BF060
void* Resource::GetData()
{
    if (GetStatus() == RESOURCE_STATUS_LOADED)
    {
        Decode();
        if (GetStatus() == RESOURCE_STATUS_LOADED)
        {
            return m_pData;
        }
    }
    return NULL;
}
