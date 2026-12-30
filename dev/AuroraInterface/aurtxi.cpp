#include "aurorainterface.h"

// PC 0x00642340
template CResHelper<CResTXI, RESTYPE_TXI>::~CResHelper();

// PC 0x00642390
template void CResHelper<CResTXI, RESTYPE_TXI>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x00642550
CAuroraTXI::CAuroraTXI(CResRef cResRef, BOOL bAutoRequest)
{
    m_bLoaded = FALSE;
    SetResRef(cResRef, bAutoRequest);
}

CAuroraTXI::~CAuroraTXI()
{
    UnloadTXI();
}

void CAuroraTXI::UnloadTXI()
{
    if (m_bLoaded)
    {
        m_pRes->Release();
        m_bLoaded = FALSE;
    }
}

unsigned long CAuroraTXI::GetTXIDataSize()
{
    if (!m_bLoaded)
    {
        return 0;
    }
    return m_pRes->GetTXISize();
}

unsigned char* CAuroraTXI::GetTXIDataPtr()
{
    if (!m_bLoaded)
    {
        return NULL;
    }
    return (unsigned char*)m_pRes->GetTXIDataPtr();
}

// PC 0x00642310
BOOL CAuroraTXI::LoadTXI()
{
    if (!m_pRes->Demand())
    {
        return FALSE;
    }
    SResourceHelperInfo* pPrefix =
        (SResourceHelperInfo*)((unsigned char*)m_pRes->GetTXIDataPtr() - sizeof(SResourceHelperInfo));
    pPrefix->pOwner = this;
    pPrefix->nType = RESTYPE_TXI;
    m_bLoaded = TRUE;
    return TRUE;
}
