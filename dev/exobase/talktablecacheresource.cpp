#include "talktablecacheresource.h"

TalkTableCacheResource::TalkTableCacheResource(const CResRef& cResRef)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, FALSE);
}

TalkTableCacheResource::~TalkTableCacheResource()
{
    UnloadBytes();
}

void TalkTableCacheResource::UnloadBytes()
{
    if (m_bLoaded)
    {
        m_pRes->Release();
        m_bLoaded = FALSE;
    }
}

BOOL TalkTableCacheResource::LoadBytes()
{
    if (m_pRes != NULL)
    {
        if (m_bLoaded)
        {
            return TRUE;
        }
        if (m_pRes->Demand() != NULL)
        {
            m_bLoaded = TRUE;
            return TRUE;
        }
    }
    return FALSE;
}

void* TalkTableCacheResource::GetDataBytes()
{
    if (m_bLoaded)
    {
        return m_pRes->GetData();
    }
    return NULL;
}

unsigned int TalkTableCacheResource::GetDataSize()
{
    if (m_bLoaded)
    {
        return m_pRes->GetSize();
    }
    return 0;
}
