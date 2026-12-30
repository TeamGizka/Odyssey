#include <string.h>
#include <windows.h>
#include "aurora.h"
#include "aurrenderdx.h"
#include "aurtexman.h"
#include "aurmaterial.h"
#include "aurmodel.h"
#include "aurscene.h"

extern float alphatest;
const float materialalpha = 0.35f;
// PC 0x005F4090
CAurTexture* LoadTexture(const char* sName)
{
    CAurTexture* pTexture;
    if (sName != NULL && *sName != '\0' && strcmp("NULL", sName) != 0)
    {
        pTexture = AurTextureGet(sName);
    }
    else
    {
        pTexture = AurTextureGetNULL();
        AurTextureAddRef(pTexture);
    }
    return pTexture;
}

char* EditMaterial(char* sArguments)
{
    int nModelType;
    char sObject[64];
    char sPart[64];
    char sProperty[64];
    char sValue1[64];
    char sValue2[64];
    char sValue3[64];
    Part* pPart = NULL;
    int nRenderPathID;
    int nOpacity1;
    int nOpacity2;
    float fDiffuseRed;
    float fDiffuseGreen;
    float fDiffuseBlue;
    float fAmbientRed;
    float fAmbientGreen;
    float fAmbientBlue;
    float fCubeMultiplier;
    float fFalloff;
    float fBumpCoordMultiplier;
    int nDoublesided;

    int nCount = sscanf(sArguments, "%d%s%s%s%s%s%s", &nModelType, sObject, sPart, sProperty, sValue1, sValue2, sValue3);
    if (nCount < 5)
    {
        return "incorrect parameters  usage: EditMaterial ModelType GobName PartName PropertyName Value\n";
    }
    if (nModelType == 1)
    {
        Scene* pScene = FindScene("mainscene");
        if (pScene == NULL)
        {
            pScene = FindScene("scene");
        }
        CAurRoom* pRoom = pScene->FindRoom(sObject);
        if (pRoom == NULL)
        {
            return "Object not found.\n";
        }
        bool bFound = false;
        for (int i = 0; i < pRoom->m_lstTriMeshes.m_nCount && !bFound; i++)
        {
            pPart = pRoom->m_lstTriMeshes[i];
            if (stricmp(sPart, pPart->Name()) == 0)
            {
                bFound = true;
            }
        }
        if (!bFound)
        {
            return "Part not found in room.\n";
        }
    }
    else if (nModelType == 0)
    {
        Gob* pGob = FindGob(sObject);
        if (pGob == NULL)
        {
            return "Object not found.\n";
        }
        pPart = pGob->GetPart(sPart);
        if (pPart == NULL)
        {
            return "Part not found on object.\n";
        }
    }
    else
    {
        return "Invalid ModelType!  Use 0 for Gob, and 1 for Room.\n";
    }

    PartTriMesh* pTriMesh = pPart->AsPartTriMesh();
    if (pTriMesh == NULL)
    {
        return "Part is not a trimesh.\n";
    }

    CBaseMaterial* pMaterial = pTriMesh->m_pLocalMaterial;
    CNodeMaterial* pNodeMaterial = pTriMesh->m_pMdlNode->AsMdlNodeTriMesh()->m_pNodeMaterial;
    if (pMaterial == NULL && pNodeMaterial == NULL)
    {
        return "Part and node do not have a material.\n";
    }
    if (pMaterial == NULL)
    {
        pMaterial = new CBaseMaterial;
        pTriMesh->m_pLocalMaterial = pMaterial;
        pMaterial->Copy(pNodeMaterial);
    }

    if (stricmp("Texture0", sProperty) == 0)
    {
        pMaterial->SetTexture(0, sValue1);
    }
    else if (stricmp("Texture1", sProperty) == 0)
    {
        pMaterial->SetTexture(1, sValue1);
    }
    else if (stricmp("Texture2", sProperty) == 0)
    {
        pMaterial->SetTexture(2, sValue1);
    }
    else if (stricmp("Texture3", sProperty) == 0)
    {
        pMaterial->SetTexture(3, sValue1);
    }
    else if (stricmp("bumpmap", sProperty) == 0)
    {
        pMaterial->SetBumpMap(sValue1);
    }
    else if (stricmp("envmap", sProperty) == 0)
    {
        pMaterial->SetEnvMap(sValue1);
    }
    else if (stricmp("RenderPathID", sProperty) == 0)
    {
        if (sscanf(sValue1, "%d", &nRenderPathID) == 0)
        {
            return "Invalid parameter for property 'RenderPathID'.\n";
        }
        if (!pMaterial->SetRenderPathID(nRenderPathID))
        {
            return "Parameter out of range for property 'RenderPathID'.\n";
        }
    }
    else if (stricmp("Opacity1", sProperty) == 0)
    {
        if (sscanf(sValue1, "%d", &nOpacity1) == 0)
        {
            return "Invalid parameter for property 'Opacity1'.\n";
        }
        if (!pMaterial->SetOpacity1(nOpacity1))
        {
            return "Parameter out of range for property 'Opacity1'.\n";
        }
    }
    else if (stricmp("Opacity2", sProperty) == 0)
    {
        if (sscanf(sValue1, "%d", &nOpacity2) == 0)
        {
            return "Invalid parameter for property 'Opacity2'.\n";
        }
        if (!pMaterial->SetOpacity2(nOpacity2))
        {
            return "Parameter out of range for property 'Opacity2'.\n";
        }
    }
    else if (stricmp("Diffuse", sProperty) == 0)
    {
        if (nCount < 6)
        {
            return "incorrect parameters  usage: EditMaterial GobName PartName PropertyName R G B\n";
        }
        if (sscanf(sValue1, "%f", &fDiffuseRed) == 0)
        {
            return "Invalid parameter for property 'Diffuse' (Red).\n";
        }
        if (sscanf(sValue2, "%f", &fDiffuseGreen) == 0)
        {
            return "Invalid parameter for property 'Diffuse' (Green).\n";
        }
        if (sscanf(sValue3, "%f", &fDiffuseBlue) == 0)
        {
            return "Invalid parameter for property 'Diffuse' (Blue).\n";
        }
        pMaterial->SetDiffuse(Vector(fDiffuseRed, fDiffuseGreen, fDiffuseBlue));
    }
    else if (stricmp("Ambient", sProperty) == 0)
    {
        if (nCount < 6)
        {
            return "incorrect parameters  usage: EditMaterial GobName PartName PropertyName R G B\n";
        }
        if (sscanf(sValue1, "%f", &fAmbientRed) == 0)
        {
            return "Invalid parameter for property 'Ambient' (Red).\n";
        }
        if (sscanf(sValue2, "%f", &fAmbientGreen) == 0)
        {
            return "Invalid parameter for property 'Ambient' (Green).\n";
        }
        if (sscanf(sValue3, "%f", &fAmbientBlue) == 0)
        {
            return "Invalid parameter for property 'Ambient' (Blue).\n";
        }
        pMaterial->SetAmbient(Vector(fAmbientRed, fAmbientGreen, fAmbientBlue));
    }
    else if (stricmp("CubeMultiplier", sProperty) == 0)
    {
        if (sscanf(sValue1, "%f", &fCubeMultiplier) == 0)
        {
            return "Invalid parameter for property 'CubeMultiplier'.\n";
        }
        pMaterial->SetCubeMultiplier(fCubeMultiplier);
    }
    else if (stricmp("Falloff", sProperty) == 0)
    {
        if (sscanf(sValue1, "%f", &fFalloff) == 0)
        {
            return "Invalid parameter for property 'Falloff'.\n";
        }
        if (fFalloff < 0.0f || fFalloff > 180.0f)
        {
            return "Invalid range for property 'Falloff'.  Value should be between 0 and 90.\n";
        }
        pMaterial->SetFalloff(fFalloff);
    }
    else if (stricmp("BumpCoordMultiplier", sProperty) == 0)
    {
        if (sscanf(sValue1, "%f", &fBumpCoordMultiplier) == 0)
        {
            return "Invalid parameter for property 'BumpCoordMultiplier'.\n";
        }
        pMaterial->SetBumpCoordMultiplier(fBumpCoordMultiplier);
    }
    else if (stricmp("Doublesided", sProperty) == 0)
    {
        if (sscanf(sValue1, "%d", &nDoublesided) == 0)
        {
            return "Invalid parameter for property 'Doublesided'.\n";
        }
        pMaterial->SetDoublesided(nDoublesided);
    }
    else
    {
        return "Unable to find that property.\n;";
    }
    return "SUCCESS\n";
}

char* EditGobMaterial(char* sArguments)
{
    char sCommand[256];

    safesprintf(sCommand, sizeof(sCommand), "%d %s", 0, sArguments);
    return EditMaterial(sCommand);
}

char* EditRoomMaterial(char* sArguments)
{
    char sCommand[256];

    safesprintf(sCommand, sizeof(sCommand), "%d %s", 1, sArguments);
    return EditMaterial(sCommand);
}

// PC 0x005F4EC0
CBaseMaterial::~CBaseMaterial()
{
    ClearTextures();
}

// PC 0x005F40D0
CBaseMaterial::CBaseMaterial()
{
    m_fBumpCoordMultiplier = 1.0f;
    m_fTerrainCoordMultiplier = 1.0f;
    m_fWaterAlpha = 1.0f;
    m_nOpacity1 = 1;
    m_nOpacity2 = 1;
    m_nDestBlend = Aurora::BLEND_ONE_MINUS_SRC_ALPHA;
    m_vDecalMultiplier = Vector(0.5f, 0.5f, 0.5f);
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
    m_nSourceBlend = Aurora::BLEND_SRC_ALPHA;
    m_bDoublesided = false;
    m_vAmbient = Vector(0.2f, 0.2f, 0.2f);
    m_nRefCount = 0;
}

// PC 0x005F4ED0
void CBaseMaterial::Copy(CBaseMaterial* pOther)
{
    ClearTextures();
    m_nRenderPathID = pOther->m_nRenderPathID;
    m_fCubeMultiplier = pOther->m_fCubeMultiplier;
    m_fWaterAlpha = pOther->m_fWaterAlpha;
    m_bBumpMapIsSpecular = pOther->m_bBumpMapIsSpecular;
    m_nSourceBlend = pOther->m_nSourceBlend;
    m_nDestBlend = pOther->m_nDestBlend;
    m_fFalloff = pOther->m_fFalloff;
    m_nOpacity1 = pOther->m_nOpacity1;
    m_nOpacity2 = pOther->m_nOpacity2;
    m_vDecalMultiplier = pOther->m_vDecalMultiplier;
    m_vAmbient = pOther->m_vAmbient;
    m_fBumpCoordMultiplier = pOther->m_fBumpCoordMultiplier;
    m_fTerrainCoordMultiplier = pOther->m_fTerrainCoordMultiplier;
    m_bDoublesided = pOther->m_bDoublesided;
    m_pTexture0 = LoadTexture(pOther->m_pTexture0->GetName());
    m_pTexture1 = LoadTexture(pOther->m_pTexture1->GetName());
    m_pTexture2 = LoadTexture(pOther->m_pTexture2->GetName());
    m_pTexture3 = LoadTexture(pOther->m_pTexture3->GetName());
    if (pOther->m_pBumpMap != NULL)
    {
        m_pBumpMap = AurTextureGet(pOther->m_pBumpMap->GetName());
    }
    if (pOther->m_pEnvMap != NULL)
    {
        m_pEnvMap = AurTextureGet(pOther->m_pEnvMap->GetName());
        m_pEnvMap->SetBumpyShinyStyle(1);
        m_pTexture0->SetIsEnvironmentMapped(true);
    }
}

// PC 0x005F50B0
void CBaseMaterial::InitializeTextures(const char* sTexture0, const char* sTexture1,
                                       const char* sTexture2, const char* sTexture3)
{
    ClearTextures();
    m_pTexture0 = LoadTexture(sTexture0);
    m_pTexture1 = LoadTexture(sTexture1);
    m_pTexture2 = LoadTexture(sTexture2);
    m_pTexture3 = LoadTexture(sTexture3);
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

void CBaseMaterial::Write(FILE* pFile)
{
    fprintf(pFile, "    RenderPathID %d\n", m_nRenderPathID);
    fprintf(pFile, "    CubeMultiplier %f\n", m_fCubeMultiplier);
    fprintf(pFile, "    Opacity1 %d\n", m_nOpacity1);
    fprintf(pFile, "    Opacity2 %d\n", m_nOpacity2);
    fprintf(pFile, "    BumpCoordMultiplier %f\n", m_fBumpCoordMultiplier);
    fprintf(pFile, "    TerrainCoordMultiplier  %f\n", m_fTerrainCoordMultiplier);
    fprintf(pFile, "    Falloff %f\n", m_fFalloff);
    fprintf(pFile, "    WaterAlpha %f\n", m_fWaterAlpha);
    fprintf(pFile, "    Diffuse %f %f %f\n", m_vDecalMultiplier.m_fX, m_vDecalMultiplier.m_fY, m_vDecalMultiplier.m_fZ);
    fprintf(pFile, "    Ambient %f %f %f\n", m_vAmbient.m_fX, m_vAmbient.m_fY, m_vAmbient.m_fZ);
    fprintf(pFile, "    BumpMapIsSpecular %d\n", m_bBumpMapIsSpecular);
    fprintf(pFile, "    DoubleSided %d\n", m_bDoublesided);

    int nBlending = MATERIAL_BLENDING_NORMAL;
    if (m_nSourceBlend == Aurora::BLEND_SRC_ALPHA && m_nDestBlend == Aurora::BLEND_ONE)
    {
        nBlending = MATERIAL_BLENDING_ADDITIVE;
    }
    else if (m_nSourceBlend == Aurora::BLEND_ONE && m_nDestBlend == Aurora::BLEND_ZERO)
    {
        nBlending = MATERIAL_BLENDING_PUNCHTHROUGH;
    }
    fprintf(pFile, "    blending %d\n", nBlending);
}

// PC 0x005F4210
void CBaseMaterial::Write(char* sBuffer)
{
    char sLine[64];

    safesprintf(sLine, sizeof(sLine), "RenderPathID %d\n", m_nRenderPathID);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "CubeMultiplier %f\n", m_fCubeMultiplier);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Opacity1 %d\n", m_nOpacity1);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Opacity2 %d\n", m_nOpacity2);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "BumpCoordMultiplier %f\n", m_fBumpCoordMultiplier);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "TerrainCoordMultiplier  %f\n", m_fTerrainCoordMultiplier);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Falloff %f\n", m_fFalloff);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "WaterAlpha %f\n", m_fWaterAlpha);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Diffuse %f %f %f\n", m_vDecalMultiplier.m_fX, m_vDecalMultiplier.m_fY, m_vDecalMultiplier.m_fZ);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Ambient %f %f %f\n", m_vAmbient.m_fX, m_vAmbient.m_fY, m_vAmbient.m_fZ);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "BumpMapIsSpecular %d\n", m_bBumpMapIsSpecular);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "DoubleSided %d\n", m_bDoublesided);
    strcat(sBuffer, sLine);

    int nBlending = MATERIAL_BLENDING_NORMAL;
    if (m_nSourceBlend == Aurora::BLEND_SRC_ALPHA && m_nDestBlend == Aurora::BLEND_ONE)
    {
        nBlending = MATERIAL_BLENDING_ADDITIVE;
    }
    else if (m_nSourceBlend == Aurora::BLEND_ONE && m_nDestBlend == Aurora::BLEND_ZERO)
    {
        nBlending = MATERIAL_BLENDING_PUNCHTHROUGH;
    }
    safesprintf(sLine, sizeof(sLine), "blending %d\n", nBlending);
    strcat(sBuffer, sLine);
}

// PC 0x005F4660
void CBaseMaterial::SetDownSampling(int nMax, int nTexture)
{
    char sCommand[20];

    safesprintf(sCommand, sizeof(sCommand), "downsamplemax %d", nMax);
    switch (nTexture)
    {
    case 0:
        AurTextureMessage(m_pTexture0, sCommand);
        break;
    case 1:
        AurTextureMessage(m_pTexture1, sCommand);
        break;
    case 2:
        AurTextureMessage(m_pTexture2, sCommand);
        break;
    case 3:
        AurTextureMessage(m_pTexture3, sCommand);
        break;
    }
}

// PC 0x005F46F0
void CBaseMaterial::SetBlendingMode()
{
    D3DRender::SetBlendFunc((Aurora::AuroraBlendModes)m_nSourceBlend, (Aurora::AuroraBlendModes)m_nDestBlend);
    if (m_nSourceBlend == Aurora::BLEND_SRC_ALPHA && m_nDestBlend == Aurora::BLEND_ONE)
    {
        D3DRender::SetDepthMask(FALSE);
    }
    if (m_nSourceBlend == Aurora::BLEND_ONE && m_nDestBlend == Aurora::BLEND_ZERO)
    {
        D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, materialalpha);
    }
}

// PC 0x005F4760
void CBaseMaterial::UnSetBlendingMode()
{
    D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, alphatest);
    if (m_nSourceBlend == Aurora::BLEND_SRC_ALPHA && m_nDestBlend == Aurora::BLEND_ONE)
    {
        D3DRender::SetDepthMask(TRUE);
    }
}

// PC 0x005F47C0
void CBaseMaterial::SetGUIBlendingMode()
{
    D3DRender::SetBlendFunc((Aurora::AuroraBlendModes)m_nSourceBlend, (Aurora::AuroraBlendModes)m_nDestBlend);
    if (m_nSourceBlend == Aurora::BLEND_ONE && m_nDestBlend == Aurora::BLEND_ZERO)
    {
        D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, materialalpha);
    }
}

// PC 0x005F47F0
void CBaseMaterial::UnSetGUIBlendingMode()
{
    D3DRender::SetAlphaFunc(Aurora::CMP_GREATER, alphatest);
}

// PC 0x005F4810
bool CBaseMaterial::HasBumpMap()
{
    if (m_pBumpMap == NULL)
    {
        return false;
    }
    if (m_pBumpMap->IsFullyLoaded() && !m_pBumpMap->IsBumpMap() && !m_pBumpMap->IsNormalMap())
    {
        char sMessage[256];
        safesprintf(sMessage, sizeof(sMessage), "Invalid bumpmap: %s.tga", m_pBumpMap->GetName());
        MessageBox(NULL, sMessage, "Invalid Bumpmap!", MB_OK | MB_ICONEXCLAMATION | MB_SYSTEMMODAL);
        AurTextureRelease(m_pBumpMap);
        m_pBumpMap = NULL;
        return false;
    }
    return true;
}

// PC 0x005F48D0
bool CBaseMaterial::HasEnvMap()
{
    if (m_pEnvMap != NULL && !m_pEnvMap->IsNull() && !m_pEnvMap->IsInvalid())
    {
        return true;
    }
    return false;
}

// PC 0x005F51C0
int CBaseMaterial::BindTexture0()
{
    PurgeBadTexture(&m_pTexture0);
    m_pTexture0->Bind();
    return GetTextureTID();
}

void CBaseMaterial::PurgeBadTexture(CAurTexture** ppTexture)
{
    CAurTexture* pTexture = *ppTexture;
    if (pTexture == NULL || pTexture->IsInvalid())
    {
        if (pTexture != NULL)
        {
            AurTextureRelease(pTexture);
        }
        pTexture = AurTextureGetNULL();
        AurTextureAddRef(pTexture);
        *ppTexture = pTexture;
    }
}

int CBaseMaterial::BindTexture1()
{
    PurgeBadTexture(&m_pTexture1);
    m_pTexture1->Bind();
    return AurTextureGetTID(m_pTexture1);
}

int CBaseMaterial::BindTexture2()
{
    PurgeBadTexture(&m_pTexture2);
    m_pTexture2->Bind();
    return AurTextureGetTID(m_pTexture2);
}

int CBaseMaterial::BindTexture3()
{
    PurgeBadTexture(&m_pTexture3);
    m_pTexture3->Bind();
    return AurTextureGetTID(m_pTexture3);
}

// PC 0x005F4900
int CBaseMaterial::GetTextureTID()
{
    return AurTextureGetTID(m_pTexture0);
}

int CBaseMaterial::BindBumpMap()
{
    m_pBumpMap->Bind();
    return AurTextureGetTID(m_pBumpMap);
}

int CBaseMaterial::BindEnvMap()
{
    PurgeBadTexture(&m_pEnvMap);
    m_pEnvMap->Bind();
    return AurTextureGetTID(m_pEnvMap);
}

// PC 0x005F4910
void CBaseMaterial::ReplaceTexture0(char* sName)
{
    if (m_pTexture0 != NULL && !m_pTexture0->IsNull())
    {
        bool bEnvironmentMapped = m_pTexture0->IsEnvironmentMapped();
        bool bStatic = !m_pTexture0->IsDynamic();
        AurTextureRelease(m_pTexture0);
        m_pTexture0 = AurTextureGet(sName);
        if (bStatic)
        {
            m_pTexture0->SetIsDynamic(false);
        }
        if (bEnvironmentMapped)
        {
            m_pTexture0->SetIsEnvironmentMapped(true);
        }
    }
}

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
    if (stricmp("NULL", sName) != 0)
    {
        m_pBumpMap = AurTextureGet(sName);
    }
}

// PC 0x005F4AA0
void CBaseMaterial::SetEnvMap(char* sName)
{
    if (m_pEnvMap != NULL)
    {
        AurTextureRelease(m_pEnvMap);
        m_pEnvMap = NULL;
    }
    if (stricmp("NULL", sName) != 0)
    {
        m_pEnvMap = AurTextureGet(sName);
        m_pEnvMap->SetBumpyShinyStyle(1);
        if (m_pTexture0 != NULL)
        {
            m_pTexture0->SetIsEnvironmentMapped(true);
        }
    }
    else
    {
        if (m_pTexture0 != NULL)
        {
            m_pTexture0->SetIsEnvironmentMapped(false);
        }
    }
}

bool CBaseMaterial::SetRenderPathID(int nRenderPathID)
{
    if (nRenderPathID < 0 || nRenderPathID > 20)
        return false;
    m_nRenderPathID = nRenderPathID;
    return true;
}

bool CBaseMaterial::SetOpacity1(int nOpacity1)
{
    if (nOpacity1 < 0 || nOpacity1 > 1)
        return false;
    m_nOpacity1 = nOpacity1;
    return true;
}

bool CBaseMaterial::SetOpacity2(int nOpacity2)
{
    if (nOpacity2 < 0 || nOpacity2 > 1)
        return false;
    m_nOpacity2 = nOpacity2;
    return true;
}

void CBaseMaterial::SetDiffuse(Vector vDiffuse)
{
    m_vDecalMultiplier = vDiffuse;
}

void CBaseMaterial::SetAmbient(Vector vAmbient)
{
    m_vAmbient = vAmbient;
}

void CBaseMaterial::SetCubeMultiplier(float fMultiplier)
{
    m_fCubeMultiplier = fMultiplier;
}

void CBaseMaterial::SetFalloff(float fFalloff)
{
    m_fFalloff = 1.0f - fFalloff / 90.0f;
}

void CBaseMaterial::SetBumpCoordMultiplier(float fMultiplier)
{
    m_fBumpCoordMultiplier = fMultiplier;
}

void CBaseMaterial::SetDoublesided(int bDoublesided)
{
    m_bDoublesided = bDoublesided != 0;
}

// PC 0x005F5210
CNodeMaterial::CNodeMaterial()
{
    safestrcpy(m_asTextures[0], "NULL", sizeof(m_asTextures[0]));
    safestrcpy(m_asTextures[1], "NULL", sizeof(m_asTextures[1]));
    safestrcpy(m_asTextures[2], "NULL", sizeof(m_asTextures[2]));
    safestrcpy(m_asTextures[3], "NULL", sizeof(m_asTextures[3]));
    safestrcpy(m_asTextures[4], "NULL", sizeof(m_asTextures[4]));
    safestrcpy(m_asTextures[5], "NULL", sizeof(m_asTextures[5]));
    m_nMaterialID = AUR_MATERIAL_ID_NONE;
}

void CNodeMaterial::ExportToBinary(FILE* pFile)
{
    unsigned char* pBuffer = new unsigned char[sizeof(unsigned int) + sizeof(CNodeMaterial)];
    CAurTexture* pTexture0 = m_pTexture0;
    CAurTexture* pTexture1 = m_pTexture1;
    CAurTexture* pTexture2 = m_pTexture2;
    CAurTexture* pTexture3 = m_pTexture3;
    CAurTexture* pBumpMap = m_pBumpMap;
    CAurTexture* pEnvMap = m_pEnvMap;
    m_pTexture0 = NULL;
    m_pTexture1 = NULL;
    m_pTexture2 = NULL;
    m_pTexture3 = NULL;
    m_pBumpMap = NULL;
    m_pEnvMap = NULL;

    *(unsigned int*)pBuffer = sizeof(CNodeMaterial);
    memcpy(pBuffer + sizeof(unsigned int), this, sizeof(CNodeMaterial));
    fwrite(pBuffer, 1, sizeof(unsigned int) + sizeof(CNodeMaterial), pFile);
    delete[] pBuffer;

    m_pTexture0 = pTexture0;
    m_pTexture1 = pTexture1;
    m_pTexture2 = pTexture2;
    m_pTexture3 = pTexture3;
    m_pBumpMap = pBumpMap;
    m_pEnvMap = pEnvMap;
}

void CNodeMaterial::Write(FILE* pFile)
{
    fprintf(pFile, "  beginmaterial\n");
    fprintf(pFile, "    ID %d\n", m_nMaterialID);
    fprintf(pFile, "    Texture0 %s\n", m_asTextures[0]);
    fprintf(pFile, "    Texture1 %s\n", m_asTextures[1]);
    fprintf(pFile, "    Texture2 %s\n", m_asTextures[2]);
    fprintf(pFile, "    Texture3 %s\n", m_asTextures[3]);
    fprintf(pFile, "    bumpmap %s\n", m_asTextures[4]);
    fprintf(pFile, "    envmap %s\n", m_asTextures[5]);
    CBaseMaterial::Write(pFile);
    fprintf(pFile, "  endmaterial\n");
}

// PC 0x005F4B20
void CNodeMaterial::Write(char* sBuffer)
{
    char sLine[64];

    safesprintf(sLine, sizeof(sLine), "Texture0 %s\n", m_asTextures[0]);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Texture1 %s\n", m_asTextures[1]);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Texture2 %s\n", m_asTextures[2]);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "Texture3 %s\n", m_asTextures[3]);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "bumpmap %s\n", m_asTextures[4]);
    strcat(sBuffer, sLine);
    safesprintf(sLine, sizeof(sLine), "envmap %s\n", m_asTextures[5]);
    strcat(sBuffer, sLine);
    CBaseMaterial::Write(sBuffer);
}

// PC 0x005F4D30
void CNodeMaterial::InitializeTextures()
{
    m_pTexture0 = LoadTexture(m_asTextures[0]);
    m_pTexture1 = LoadTexture(m_asTextures[1]);
    m_pTexture2 = LoadTexture(m_asTextures[2]);
    m_pTexture3 = LoadTexture(m_asTextures[3]);
    if (m_asTextures[4][0] != '\0' && strcmp("NULL", m_asTextures[4]) != 0)
    {
        m_pBumpMap = AurTextureGet(m_asTextures[4]);
    }
    if (m_asTextures[5][0] != '\0' && strcmp("NULL", m_asTextures[5]) != 0)
    {
        m_pEnvMap = AurTextureGet(m_asTextures[5]);
        m_pEnvMap->SetBumpyShinyStyle(1);
        m_pTexture0->SetIsEnvironmentMapped(true);
    }
}

// PC 0x005F4EA0
bool AurIsBlendModePunchThrough(Aurora::AuroraBlendModes nSourceBlend, Aurora::AuroraBlendModes nDestBlend)
{
    return nSourceBlend == Aurora::BLEND_ONE && nDestBlend == Aurora::BLEND_ZERO;
}
