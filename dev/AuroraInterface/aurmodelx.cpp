#include "aurorainterface.h"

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

// PC 0x00642730
template void CResHelper<CResMDX, 3016>::SetResRef(const CResRef& cResRef, int bRequest);

// PC 0x006428F0
CAuroraModelX::CAuroraModelX(CResRef cResRef, BOOL bAutoRequest)
{
    SetResRef(cResRef, bAutoRequest);
}

// PC 0x00642980
template CResHelper<CResMDX, 3016>::~CResHelper();

CAuroraModelX::~CAuroraModelX()
{
}
