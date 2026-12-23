#include "aurora.h"
// PC 0x00783FA0 GOG 0x00783DA0 Xbox 0x00331320
BOOL CAurora16BitTexture::GetTextureAttrib(unsigned long* pnWidth,
                                           unsigned long* pnHeight, float* pfAlpha,
                                           int* pnFormat)
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->Get4PCAttrib(pnWidth, pnHeight, pfAlpha, pnFormat);
    }
    return FALSE;
}
// PC 0x00783FE0 GOG 0x00783400 Xbox 0x00331360
unsigned char* CAurora16BitTexture::GetTextureDataPtr()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->Get4PCDataPtr();
    }
    return NULL;
}

// Dead code: not in the PC executable
unsigned long CAurora16BitTexture::GetTextureDataSize()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->Get4PCSize();
    }
    return 0;
}

// PC 0x00784010 GOG 0x00783DE0 Xbox 0x00331390
int CAurora16BitTexture::Load()
{
    S16BitTextureDataTrailer* pTrailer;
    int nResult = (int)m_pRes->Demand();
    if (nResult == 0)
    {
        return nResult;
    }
    pTrailer = (S16BitTextureDataTrailer*)(m_pRes->Get4PCDataPtr() - 22);
    pTrailer->pOwner = this;
    pTrailer->nType = 2059;
    return 1;
}
// PC 0x00783630 GOG 0x00783460 Xbox 0x0032ED20
void CAurora16BitTexture::Unload()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        m_pRes->Release();
    }
}
// PC 0x00784040 GOG 0x00783E10 Xbox 0x003313C0
BOOL CAurora16BitTexture::ReadTextureHeader(int* pnA, int* pnB, float* pfC,
                                            int* pnD)
{
    S16BitTextureHeader textureHeader;
    if (m_pRes == NULL)
    {
        return FALSE;
    }
    if (m_pRes->ReadRaw(16, (char*)&textureHeader) == 0)
    {
        return FALSE;
    }
    double fValue = textureHeader.fAlpha;
    *pnA = textureHeader.nWidth;
    *pnB = textureHeader.nHeight;
    *pfC = fValue;
    *pnD = textureHeader.nFormat;
    return TRUE;
}
// PC 0x007840A0 GOG 0x00783E70 Xbox 0x00331420
unsigned char* CAurora16BitTexture::GetPtrToResHelperInfo()
{
    if (m_pRes == NULL || m_pRes->GetDemands() < 1)
    {
        return NULL;
    }
    return GetTextureDataPtr() - 22;
}
// PC 0x007842C0 GOG 0x00784090 Xbox 0x00331600
CAurora16BitTexture::CAurora16BitTexture(CResRef cResRef, BOOL bRequest)
    : CResHelper<CRes4PC, RESTYPE_4PC>()
{
    SetResRef(cResRef, bRequest);
}
// PC 0x00784350 GOG 0x00784120 Xbox 0x00331660
CAurora16BitTexture::~CAurora16BitTexture()
{
}
