#include "aurorainterface.h"

// PC 0x00642730
template void CResHelper<CResMDX, RESTYPE_MDX>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x006428F0
CAuroraModelX::CAuroraModelX(CResRef cResRef, BOOL bAutoRequest)
{
    SetResRef(cResRef, bAutoRequest);
}

// PC 0x00642980
template CResHelper<CResMDX, RESTYPE_MDX>::~CResHelper();

CAuroraModelX::~CAuroraModelX()
{
}

// PC 0x00642690
unsigned long CAuroraModelX::GetModelDataSize()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetMDXSize();
    }
    return 0;
}

// PC 0x006426C0
unsigned char* CAuroraModelX::GetModelDataPtr()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetMDXDataPtr();
    }
    return NULL;
}

// PC 0x006426F0
BOOL CAuroraModelX::Load()
{
    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    SResourceHelperInfo* pTrailer =
        (SResourceHelperInfo*)(m_pRes->GetMDXSize() + m_pRes->GetMDXDataPtr() + 4);
    pTrailer->pOwner = this;
    pTrailer->nType = RESTYPE_MDX;
    return TRUE;
}

void CAuroraModelX::Unload()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        m_pRes->Release();
    }
}

unsigned char* CAuroraModelX::GetPtrToResHelperInfo()
{
    if (m_pRes == NULL || m_pRes->GetDemands() < 1)
    {
        return NULL;
    }
    unsigned char* pData = GetModelDataPtr();
    return GetModelDataSize() + pData + 4;
}
