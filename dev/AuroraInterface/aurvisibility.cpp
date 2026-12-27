#include "aurorainterface.h"

// PC 0x00641820
unsigned int CAuroraVisibility::GetVisibilityDataSize()
{
    if (!m_bLoaded)
    {
        return 0;
    }
    return m_pRes->GetVISSize();
}

// PC 0x00641840
unsigned char* CAuroraVisibility::GetVisibilityDataPtr()
{
    if (!m_bLoaded)
    {
        return NULL;
    }
    return m_pRes->GetVISDataPtr();
}

// PC 0x00641860
BOOL CAuroraVisibility::LoadVisibility()
{
    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    SResourceHelperInfo* pPrefix = (SResourceHelperInfo*)(m_pRes->GetVISDataPtr() - sizeof(SResourceHelperInfo));
    pPrefix->pOwner = this;
    pPrefix->nType = RESTYPE_VIS;
    m_bLoaded = TRUE;
    return TRUE;
}

// PC 0x00641890
template CResHelper<CResVIS, RESTYPE_VIS>::~CResHelper();

// PC 0x006418E0
template void CResHelper<CResVIS, RESTYPE_VIS>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x00641AA0
CAuroraVisibility::CAuroraVisibility(CResRef cResRef, BOOL bAutoRequest)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, bAutoRequest);
}

// PC 0x00641B20
CAuroraVisibility::~CAuroraVisibility()
{
    UnloadVisibility();
}

void CAuroraVisibility::UnloadVisibility()
{
    if (m_bLoaded)
    {
        m_pRes->Release();
        m_bLoaded = FALSE;
        SetResRef("", TRUE);
    }
}
