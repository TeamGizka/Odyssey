#include "aurorainterface.h"

// PC 0x005F52F0
CResPVD::~CResPVD()
{
}
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x005F5300
BOOL BinaryDataResource::LoadBytes()
{
    if (m_pRes == NULL)
    {
        return FALSE;
    }
    if (m_bLoaded)
    {
        return TRUE;
    }
    unsigned char* pData = (unsigned char*)m_pRes->Demand();
    if (pData != NULL)
    {
        EXOASSERT(m_pRes->GetDemands() == 1);
        unsigned char* pPrefix = pData - sizeof(SResourceHelperInfo);
        *(unsigned short*)pPrefix = RESTYPE_PVD;
        pPrefix += sizeof(unsigned short);
        *(BinaryDataResource**)pPrefix = this;
        m_bLoaded = TRUE;
        return TRUE;
    }
    return FALSE;
}

// PC 0x005F5370
void* BinaryDataResource::GetDataBytes()
{
    if (!m_bLoaded)
    {
        return NULL;
    }
    return m_pRes->GetData();
}

// PC 0x005F5390
unsigned int BinaryDataResource::GetDataSize()
{
    if (!m_bLoaded)
    {
        return 0;
    }
    return m_pRes->GetSize();
}

// PC 0x005F53B0
template CResHelper<CResPVD, RESTYPE_PVD>::~CResHelper();

// PC 0x005F5400
template void CResHelper<CResPVD, RESTYPE_PVD>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x005F55C0
BinaryDataResource::BinaryDataResource(const CResRef& cResRef)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, FALSE);
}

// PC 0x005F5640
BinaryDataResource::~BinaryDataResource()
{
    UnloadBytes();
}

void BinaryDataResource::UnloadBytes()
{
    if (m_bLoaded)
    {
        m_pRes->Release();
        m_bLoaded = FALSE;
    }
}
