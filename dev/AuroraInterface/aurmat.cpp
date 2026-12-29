#include "aurorainterface.h"

// PC 0x00641C70
template CResHelper<CResMAT, RESTYPE_MAT>::~CResHelper();

// PC 0x00641CC0
template void CResHelper<CResMAT, RESTYPE_MAT>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x00641E20
template CResHelper<CResMAB, RESTYPE_MAB>::~CResHelper();

// PC 0x00641E70
template void CResHelper<CResMAB, RESTYPE_MAB>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x00642090
CAuroraMAT::CAuroraMAT(CResRef cResRef, BOOL bAutoRequest)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, bAutoRequest);
}

// PC 0x00642110
CAuroraMAT::~CAuroraMAT()
{
    UnloadMAT();
}

unsigned int CAuroraMAT::GetMATDataSize()
{
    if (!m_bLoaded)
    {
        return 0;
    }
    return m_pRes->GetMATSize();
}

unsigned char* CAuroraMAT::GetMATDataPtr()
{
    if (!m_bLoaded)
    {
        return NULL;
    }
    return m_pRes->GetMATDataPtr();
}

// PC 0x00641BF0
BOOL CAuroraMAT::LoadMAT()
{
    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    SResourceHelperInfo* pPrefix = (SResourceHelperInfo*)(m_pRes->GetMATDataPtr() - sizeof(SResourceHelperInfo));
    pPrefix->pOwner = this;
    pPrefix->nType = RESTYPE_MAT;
    m_bLoaded = TRUE;
    return TRUE;
}

// PC 0x00641C20
void CAuroraMAT::UnloadMAT()
{
    if (m_bLoaded)
    {
        m_pRes->Release();
        m_bLoaded = FALSE;
    }
}

// PC 0x006421B0
CAuroraMAB::CAuroraMAB(CResRef cResRef, BOOL bAutoRequest)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, bAutoRequest);
}

// PC 0x00642230
CAuroraMAB::~CAuroraMAB()
{
    UnloadMAB();
}

void CAuroraMAB::UnloadMAB()
{
    if (m_bLoaded)
    {
        m_pRes->Release();
        m_bLoaded = FALSE;
    }
}

unsigned int CAuroraMAB::GetMABDataSize()
{
    if (!m_bLoaded)
    {
        return 0;
    }
    return m_pRes->GetMABSize();
}

unsigned char* CAuroraMAB::GetMABDataPtr()
{
    if (!m_bLoaded)
    {
        return NULL;
    }
    return m_pRes->GetMABDataPtr();
}

// PC 0x00641C40
BOOL CAuroraMAB::LoadMAB()
{
    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    SResourceHelperInfo* pPrefix = (SResourceHelperInfo*)(m_pRes->GetMABDataPtr() - sizeof(SResourceHelperInfo));
    pPrefix->pOwner = this;
    pPrefix->nType = RESTYPE_MAB;
    m_bLoaded = TRUE;
    return TRUE;
}
