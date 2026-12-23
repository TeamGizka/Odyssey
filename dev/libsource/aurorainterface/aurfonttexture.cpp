#include "aurfonttexture.h"

// Dead code: not in the PC executable
CAuroraFontTexture::CAuroraFontTexture(CResRef cResRef, BOOL bRequest)
    : CResHelper<CResFNT, RESTYPE_FNT>()
{
    SetResRef(cResRef, bRequest);
}

// Dead code: not in the PC executable
CAuroraFontTexture::~CAuroraFontTexture()
{
}

// Dead code: not in the PC executable
unsigned long* CAuroraFontTexture::GetFontDataPtr()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetFNTDataPtr();
    }
    return NULL;
}

// Dead code: not in the PC executable
BOOL CAuroraFontTexture::GetFontTextureAttrib(unsigned long* pnWidth,
                                         unsigned long* pnHeight,
                                         unsigned char* pnDepth)
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTGAAttrib(pnWidth, pnHeight, pnDepth);
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CAuroraFontTexture::CopyFontData(unsigned char* pData)
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->CopyFNTData(pData);
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CAuroraFontTexture::CopyFontTextureData(unsigned char* pData)
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->CopyTGAData(pData);
    }
    return FALSE;
}

// Dead code: not in the PC executable
unsigned char* CAuroraFontTexture::GetFontTextureDataPtr()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTGADataPtr();
    }
    return 0;
}

// Dead code: not in the PC executable
unsigned long CAuroraFontTexture::GetFontDataSize()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetFNTSize();
    }
    return 0;
}

// Dead code: not in the PC executable
unsigned long CAuroraFontTexture::GetFontTextureDataSize()
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        return m_pRes->GetTGASize();
    }
    return NULL;
}

// Dead code: not in the PC executable
unsigned char* CAuroraFontTexture::GetPtrToResHelperInfo()
{
    if (m_pRes == NULL || m_pRes->GetDemands() < 1)
    {
        return NULL;
    }
    unsigned char* pFontInfo = (unsigned char*)GetFontDataPtr();
    return pFontInfo + FNT_FONT_INFO_OFFSET +
           FNT_GLYPH_SIZE * *m_pRes->GetFNTDataPtr();
}

// Dead code: not in the PC executable
BOOL CAuroraFontTexture::Load()
{
    unsigned long nWidth;
    unsigned long nHeight;
    unsigned char nDepth;
    SFontTextureDataTrailer* pTrailer;

    if (m_pRes->Demand() == NULL)
    {
        return FALSE;
    }
    m_pRes->GetTGAAttrib(&nWidth, &nHeight, &nDepth);
    if ((nDepth != 24 && nDepth != 32) || m_pRes->GetTGADataPtr() == NULL)
    {
        m_pRes->Release();
        return FALSE;
    }
    unsigned long nGlyphs = *m_pRes->GetFNTDataPtr();
    pTrailer = (SFontTextureDataTrailer*)((unsigned char*)m_pRes->GetFNTDataPtr() +
                                          FNT_FONT_INFO_OFFSET +
                                          FNT_GLYPH_SIZE * nGlyphs);
    pTrailer->pOwner = this;
    pTrailer->nType = RESTYPE_FNT;
    return TRUE;
}

// Dead code: not in the PC executable
void CAuroraFontTexture::Unload()  // Xbox 0x0032ED20
{
    if (m_pRes != NULL && m_pRes->GetDemands() >= 1)
    {
        m_pRes->Release();
    }
}
