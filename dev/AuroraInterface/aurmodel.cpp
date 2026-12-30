#include "aurorainterface.h"

// PC 0x0064FDD0
template CResHelper<CResMDL, RESTYPE_MDL>::~CResHelper();

// PC 0x0064FE20
template void CResHelper<CResMDL, RESTYPE_MDL>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x0064FFE0
CAuroraModel::CAuroraModel(const CResRef& cResRef, BOOL bAutoRequest)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, bAutoRequest);
}

CAuroraModel::~CAuroraModel()
{
    UnloadModel();
}

void CAuroraModel::UnloadModel()
{
    if (m_bLoaded)
    {
        m_pRes->Release();
        m_bLoaded = FALSE;
    }
}

unsigned long CAuroraModel::GetModelDataSize()
{
    if (!m_bLoaded)
    {
        return 0;
    }
    return m_pRes->GetMDLSize();
}

unsigned char* CAuroraModel::GetModelDataPtr()
{
    if (!m_bLoaded)
    {
        return NULL;
    }
    return m_pRes->GetMDLDataPtr();
}

// PC 0x0064FDA0
BOOL CAuroraModel::LoadModel()
{
    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    SResourceHelperInfo* pPrefix = (SResourceHelperInfo*)(m_pRes->GetMDLDataPtr() - sizeof(SResourceHelperInfo));
    pPrefix->pOwner = this;
    pPrefix->nType = RESTYPE_MDL;
    m_bLoaded = TRUE;
    return TRUE;
}
