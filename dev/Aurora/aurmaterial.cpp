#include <string.h>
#include "aurora.h"
#include "aurtexman.h"
#include "aurmaterial.h"

// PC 0x005F4090
CAurTexture* LoadTexture(const char* sName)
{
    if (sName != NULL && *sName != '\0' && strcmp("NULL", sName) != 0)
    {
        return AurTextureGet(sName);
    }
    CAurTexture* pTexture = AurTextureGetNULL();
    AurTextureAddRef(pTexture);
    return pTexture;
}

// PC 0x005F40D0
CBaseMaterial::CBaseMaterial()
{
    m_fBumpCoordMultiplier = 1.0f;
    m_fTerrainCoordMultiplier = 1.0f;
    m_fWaterAlpha = 1.0f;
    m_nOpacity1 = 1;
    m_nOpacity2 = 1;
    m_nDestBlend = 1;
    m_vDecalMultiplier = Vector(0.5f, 0.5f, 0.5f);
    m_vAmbient = Vector(0.2f, 0.2f, 0.2f);
    m_nRenderPathID = -1;
    m_fCubeMultiplier = 0.0f;
    m_fFalloff = 0.0f;
    m_bBumpMapIsSpecular = false;
    m_pTexture0 = NULL;
    m_pTexture1 = NULL;
    m_pTexture2 = NULL;
    m_pTexture3 = NULL;
    m_pBumpMap = NULL;
    m_pEnvMap = NULL;
    m_nSourceBlend = 0;
    m_bDoublesided = false;
    m_nRefCount = 0;
}

// PC 0x005F4190
void CBaseMaterial::ClearTextures()
{
    if (m_pTexture0 != NULL)
    {
        AurTextureRelease(m_pTexture0);
        m_pTexture0 = NULL;
    }
    if (m_pTexture1 != NULL)
    {
        AurTextureRelease(m_pTexture1);
        m_pTexture1 = NULL;
    }
    if (m_pTexture2 != NULL)
    {
        AurTextureRelease(m_pTexture2);
        m_pTexture2 = NULL;
    }
    if (m_pTexture3 != NULL)
    {
        AurTextureRelease(m_pTexture3);
        m_pTexture3 = NULL;
    }
    if (m_pBumpMap != NULL)
    {
        AurTextureRelease(m_pBumpMap);
        m_pBumpMap = NULL;
    }
    if (m_pEnvMap != NULL)
    {
        AurTextureRelease(m_pEnvMap);
        m_pEnvMap = NULL;
    }
}

// TODO 0x005F4210 CBaseMaterial::Write
// TODO 0x005F4660 CBaseMaterial::SetDownSampling
// TODO 0x005F46F0 CBaseMaterial::SetBlendingMode
// TODO 0x005F4760 CBaseMaterial::UnSetBlendingMode
// TODO 0x005F4810 CBaseMaterial::HasBumpMap
// TODO 0x005F48D0 CBaseMaterial::HasEnvMap

// PC 0x005F4900
int CBaseMaterial::GetTextureTID()
{
    return AurTextureGetTID(m_pTexture0);
}

// TODO 0x005F4910 CBaseMaterial::ReplaceTexture0

// PC 0x005F4990
void CBaseMaterial::SetTexture(int nTexture, const char* sName)
{
    switch (nTexture)
    {
    case 0:
        if (m_pTexture0 != NULL)
            AurTextureRelease(m_pTexture0);
        m_pTexture0 = LoadTexture(sName);
        break;
    case 1:
        if (m_pTexture1 != NULL)
            AurTextureRelease(m_pTexture1);
        m_pTexture1 = LoadTexture(sName);
        break;
    case 2:
        if (m_pTexture2 != NULL)
            AurTextureRelease(m_pTexture2);
        m_pTexture2 = LoadTexture(sName);
        break;
    case 3:
        if (m_pTexture3 != NULL)
            AurTextureRelease(m_pTexture3);
        m_pTexture3 = LoadTexture(sName);
        break;
    }
}

// PC 0x005F4A50
void CBaseMaterial::SetBumpMap(char* sName)
{
    if (m_pBumpMap != NULL)
    {
        AurTextureRelease(m_pBumpMap);
        m_pBumpMap = NULL;
    }
    if (_stricmp("NULL", sName) != 0)
    {
        m_pBumpMap = AurTextureGet(sName);
    }
}
