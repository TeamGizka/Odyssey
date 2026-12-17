#ifndef AURMATERIAL_H
#define AURMATERIAL_H

#include "../Math3D/math3d.h"

class CAurTexture;

class CNodeMaterial;
class CBaseMaterial;

class CAurMaterialLibrary
{
public:
    CBaseMaterial* LoadLocalMaterial(char* sName);
    void Delete(CNodeMaterial* pMaterial);
};

extern CAurMaterialLibrary* g_pMaterialLibrary;

class CBaseMaterial
{
public:
    CBaseMaterial();
    ~CBaseMaterial()
    {
        ClearTextures();
    }

    void ClearTextures();
    void InitializeTextures(const char* sTexture0, const char* sTexture1,
                            const char* sTexture2, const char* sTexture3);
    void Copy(CBaseMaterial* pOther);
    void ReplaceTexture0(char* sName);

    void SetCubeMultiplier(float fMultiplier)
    {
        if (fMultiplier >= 0.0f && fMultiplier <= 1.0f)
            m_fCubeMultiplier = fMultiplier;
    }

    void SetBumpCoordMultiplier(float fMultiplier)
    {
        if (fMultiplier >= 0.0f)
            m_fBumpCoordMultiplier = fMultiplier;
    }

    void SetFalloff(float fFalloff)
    {
        if (fFalloff * fFalloff <= 1.0f)
            m_fFalloff = fFalloff;
    }

    int m_nReserved0;
    int m_nReserved4;
    int m_nReserved8;
    float m_fCubeMultiplier;
    float m_fBumpCoordMultiplier;
    float m_fReserved14;
    float m_fFalloff;
    float m_fReserved1C;
    char m_bReserved20;
    char m_bDoublesided;
    short m_nReserved22;
    Vector m_vDecalMultiplier;
    Vector m_vAmbient;
    CAurTexture* m_pTexture0;
    CAurTexture* m_pTexture1;
    CAurTexture* m_pTexture2;
    CAurTexture* m_pTexture3;
    CAurTexture* m_pBumpMap;
    CAurTexture* m_pEnvMap;
    int m_nReserved54;
    int m_nReserved58;
    int m_nRefCount;
};

class CNodeMaterial : public CBaseMaterial
{
public:
    CNodeMaterial();
    int ParseField(char* szField);
    int Write(char* sFile);
    int InitializeTextures();

    char m_asTextures[6][32];
    unsigned int m_nMaterialID;
};


#endif
