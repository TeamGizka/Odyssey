#include "aurora.h"
// PC 0x00783630 GOG 0x00783460 Xbox 0x0032ED20
void CAuroraCompressedTexture::Unload()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        m_pRes->Release();
    }
}
// PC 0x00783FE0 GOG 0x00783400 Xbox 0x00331360
unsigned char* CAuroraCompressedTexture::GetCompressedTextureDataPtr()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetDDSDataPtr();
    }
    return NULL;
}
// PC 0x00783BF0 GOG 0x007839F0 Xbox 0x00330FC0
BOOL CAuroraCompressedTexture::GetCompressedTextureAttrib(
    unsigned long* pnWidth, unsigned long* pnHeight, unsigned char* pnBpp,
    unsigned long* pnSize, float* pfAlpha)
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetDDSAttrib(pnWidth, pnHeight, pnBpp, pnSize, pfAlpha);
    }
    else
    {
        return FALSE;
    }
}

// Dead code: not in the PC executable
int CAuroraCompressedTexture::GetCompressedTextureDataSize()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetDDSSize();
    }
    return 0;
}
// PC 0x00783C30 GOG 0x00783A30 Xbox 0x00331000
int CAuroraCompressedTexture::Load()
{
    SCompressedTextureDataTrailer* pInfo;

    if (m_pRes->Demand() == 0)
    {
        return 0;
    }
    pInfo = (SCompressedTextureDataTrailer*)(m_pRes->GetDDSDataPtr() - 26);
    pInfo->pOwner = this;
    pInfo->nType = 2033;
    return 1;
}
// PC 0x00783C60 GOG 0x00783A60 Xbox 0x00331030
int CAuroraCompressedTexture::ReadTextureHeader(int* pnWidth, int* pnHeight,
                                                int* pnBpp, int* pnSize,
                                                float* pfAlpha)
{
    struct
    {
        long nWidth;
        long nHeight;
        long nBpp;
        long nSize;
        float fAlpha;
    } header;

    if (m_pRes == NULL)
    {
        return 0;
    }
    if (m_pRes->ReadRaw(sizeof(header), (char*)&header) == 0)
    {
        return 0;
    }
    *pnWidth = header.nWidth;
    *pnHeight = header.nHeight;
    *pnBpp = header.nBpp;
    *pnSize = header.nSize;
    *pfAlpha = header.fAlpha;
    return 1;
}
// PC 0x00783CC0 GOG 0x00783AC0 Xbox 0x003310A0
unsigned char* CAuroraCompressedTexture::GetPtrToResHelperInfo()
{
    if (m_pRes == NULL || m_pRes->GetDemands() < 1)
    {
        return NULL;
    }
    return (GetCompressedTextureDataPtr() - 26);
}
// PC 0x00783EE0 GOG 0x00783CE0 Xbox 0x00331280
CAuroraCompressedTexture::CAuroraCompressedTexture(CResRef cResRef, BOOL bRequest)
{
    SetResRef(cResRef, bRequest);
}
// PC 0x00783F70 GOG 0x00783D70 Xbox 0x003312E0
CAuroraCompressedTexture::~CAuroraCompressedTexture()
{
}
