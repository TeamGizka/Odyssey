#include "aurorainterface.h"
#include "../Math3D/math3d.h"
#include <stdio.h>
#include <string.h>

#define AURORAINTERFACE_RESOURCE_IMAGE_DIRECTORY "HD0:\\Data\\"

static int g_nMaxTexMem = 64 * 1024 * 1024;

CExoLinkedList CAuroraInterface::m_lstModel;

// Space held by code that is not part of this build.
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005D7E20
CAuroraInterface::CAuroraInterface()
{
    AurGetResourceImagePath = GetRIMDirectory;
    AurAddResourceImageFile = AddResourceImageFile;
    AurRemoveResourceImageFile = RemoveResourceImageFile;
    AurResourceImageFileState = GetResourceImageFileState;
    AurResourceImageFileExists = ResourceImageFileExists;
    AurGetResourceImageFileSize = GetResourceImageFileSize;
    AurGetResource = GetResource;
    AurReleaseResource = ReleaseResource;
    AurGetRaster = GetRaster;
    AurReleaseRaster = ReleaseRaster;
    AurGetRasterHeader = ReadRasterHeader;
    AurGetProcessedRaster = GetProcessedRaster;
    AurGetProcessedRasterHeader = ReadProcessedRasterHeader;
    AurTextureSetDim(0, 0);
    AurTextureSetMem(g_nMaxTexMem);
}

CAuroraInterface::~CAuroraInterface()
{
    while (m_lstModel.GetHeadPos() != NULL)
    {
        CAuroraModel* pModel = (CAuroraModel*)m_lstModel.RemoveHead();
        if (pModel != NULL)
        {
            pModel->UnloadModel();
            delete pModel;
        }
    }
}

unsigned short CAuroraInterface::GetHighestPriorityTextureFormat(CResRef resRef, BOOL bTXB, BOOL bDDS, BOOL b4PC,
                                                      BOOL bTGA)
{
    unsigned long nTGA = CExoResMan::TABLE_NONE;
    unsigned long nTXB = CExoResMan::TABLE_NONE;
    if (bTXB && !g_pExoResMan->Exists(resRef, RESTYPE_TXB, &nTXB))
    {
        nTXB = CExoResMan::TABLE_NONE;
    }
    if (bTGA && !g_pExoResMan->Exists(resRef, RESTYPE_TGA, &nTGA))
    {
        nTGA = CExoResMan::TABLE_NONE;
    }
    if (bTXB && nTXB == CExoResMan::TABLE_DIRECTORY)
    {
        return RESTYPE_TXB;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_DIRECTORY)
    {
        return RESTYPE_TGA;
    }
    if (bTXB && nTXB == CExoResMan::TABLE_RESOURCE_IMAGE)
    {
        return RESTYPE_TXB;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_RESOURCE_IMAGE)
    {
        return RESTYPE_TGA;
    }
    if (bTXB && nTXB == CExoResMan::TABLE_ENCAPSULATED)
    {
        return RESTYPE_TXB;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_ENCAPSULATED)
    {
        return RESTYPE_TGA;
    }
    if (bTXB && nTXB == CExoResMan::TABLE_KEY)
    {
        return RESTYPE_TXB;
    }
    if (bTGA && nTGA == CExoResMan::TABLE_KEY)
    {
        return RESTYPE_TGA;
    }
    return RESTYPE_INVALID;
}

void CAuroraInterface::RequestModel(char* szName)
{
    CExoString sModelName;
    CExoString sLowerName;
    CExoLinkedListNode* pPosition;
    CAuroraModel* pModel;

    sLowerName = szName;
    sLowerName = sLowerName.LowerCase();
    pPosition = m_lstModel.GetHeadPos();
    pModel = (CAuroraModel*)m_lstModel.GetHead();
    while (pPosition != NULL)
    {
        if (pModel != NULL)
        {
            pModel->GetResRef().CopyToString(sModelName);
            sModelName = sModelName.LowerCase();
            if (sModelName == sLowerName)
            {
                return;
            }
            if (sModelName > sLowerName)
            {
                break;
            }
        }
        pModel = (CAuroraModel*)m_lstModel.GetNext(pPosition);
    }
    pModel = new CAuroraModel(szName, TRUE);
    if (pModel != NULL)
    {
        if (pPosition != NULL)
        {
            m_lstModel.AddBefore(pModel, pPosition);
        }
        else
        {
            m_lstModel.AddTail(pModel);
        }
    }
}

// PC 0x005D6B10
unsigned char* CAuroraInterface::GetRaster(char* szName, int* pnWidth, int* pnHeight, int* pnBytesPerPixel)
{
    CAuroraTexture* pTexture;
    unsigned long nWidth;
    unsigned long nHeight;
    unsigned char nBitsPerPixel;
    unsigned int nBpp;

    pTexture = new CAuroraTexture(szName, FALSE);
    if (pTexture == NULL)
    {
        return NULL;
    }
    if (!pTexture->LoadTexture())
    {
        delete pTexture;
        return NULL;
    }
    pTexture->GetTextureAttrib(&nWidth, &nHeight, &nBitsPerPixel);
    *pnWidth = nWidth;
    nBpp = nBitsPerPixel;
    *pnHeight = nHeight;
    *pnBytesPerPixel = nBpp >> 3;
    return pTexture->GetTextureDataPtr();
}

// PC 0x005D6BF0
void CAuroraInterface::ReleaseRaster(void* pRaster, int nDataSize, int nTXISize, bool bProcessed, bool bCompressed,
                                     bool b16Bit)
{
    if (bProcessed)
    {
        SResourceHelperInfo* pTrailer =
            (SResourceHelperInfo*)((unsigned char*)pRaster + nDataSize + nTXISize + sizeof(unsigned long));
        if (pTrailer->nType != RESTYPE_TXB)
        {
            EXOWARNING(FALSE, "CAuroraInterface::ReleaseRaster(): Trying to release something as a processed texture even though it is not.");
            return;
        }
        CAuroraProcessedTexture* pTexture = (CAuroraProcessedTexture*)pTrailer->pOwner;
        pTexture->UnloadTexture();
        delete pTexture;
    }
    // Space held by branches that are not part of this build.
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    //
    else
    {
        SResourceHelperInfo* pTrailer =
            (SResourceHelperInfo*)((unsigned char*)pRaster + nDataSize + sizeof(unsigned long));
        if (pTrailer->nType != RESTYPE_TGA)
        {
            EXOWARNING(FALSE, "CAuroraInterface::ReleaseRaster(): Trying to release something as a TGA even though it is not.");
            return;
        }
        CAuroraTexture* pTexture = (CAuroraTexture*)pTrailer->pOwner;
        pTexture->UnloadTexture();
        delete pTexture;
    }
}

// PC 0x005D6C80
int CAuroraInterface::ReadRasterHeader(char* szName, int* pnWidth, int* pnHeight, int* pnBytesPerPixel)
{
    if (strlen(szName) > 16)
    {
        return 0;
    }
    CAuroraTexture cTexture(szName, FALSE);
    return cTexture.ReadTextureHeader(pnWidth, pnHeight, pnBytesPerPixel);
}

// PC 0x005D6D30
int CAuroraInterface::ReadProcessedRasterHeader(char* szName, int* pnWidth, int* pnHeight, char* pnEncoding,
                                                int* pnCompressedSize, int* pnDataSize, float* pfAlphaBlending,
                                                float* pfBumpMapScale, char* pnMipMapCount)
{
    if (strlen(szName) > 16)
    {
        return 0;
    }
    CAuroraProcessedTexture cTexture(szName, FALSE);
    return cTexture.ReadProcessedTextureHeader(pnWidth, pnHeight, pnEncoding, pnCompressedSize, pnDataSize,
                                               pfAlphaBlending, pfBumpMapScale, pnMipMapCount);
}

// PC 0x005D6E00
int CAuroraInterface::GetResourceImageFileState(char* szFileName)
{
    CExoString sFileName;
    sFileName = AURORAINTERFACE_RESOURCE_IMAGE_DIRECTORY;
    sFileName = sFileName + szFileName;
    return g_pExoResMan->GetResourceImageFileState(sFileName);
}

// PC 0x005D6EC0
int CAuroraInterface::ResourceImageFileExists(char* szFileName)
{
    CExoString sFileName;
    sFileName = AURORAINTERFACE_RESOURCE_IMAGE_DIRECTORY;
    sFileName = sFileName + szFileName;
    return g_pExoResMan->ResourceImageFileExists(sFileName);
}

// PC 0x005D6F80
int CAuroraInterface::RemoveResourceImageFile(char* szFileName)
{
    CExoString sFileName;
    sFileName = AURORAINTERFACE_RESOURCE_IMAGE_DIRECTORY;
    sFileName = sFileName + szFileName;
    return g_pExoResMan->RemoveResourceImageFile(sFileName);
}

// PC 0x005D7040
int CAuroraInterface::AddResourceImageFile(char* szFileName, BOOL bBackgroundLoad)
{
    CExoString sFileName;
    sFileName = AURORAINTERFACE_RESOURCE_IMAGE_DIRECTORY;
    sFileName = sFileName + szFileName;
    return g_pExoResMan->AddResourceImageFile(sFileName, bBackgroundLoad, FALSE, TRUE);
}

// PC 0x005D7110
unsigned int CAuroraInterface::GetResourceImageFileSize(char* szFileName)
{
    CExoString sFileName;
    sFileName = AURORAINTERFACE_RESOURCE_IMAGE_DIRECTORY;
    sFileName = sFileName + szFileName;
    return g_pExoResMan->GetResourceImageFileSize(sFileName);
}

        // PC 0x005D71D0
        unsigned char* CAuroraInterface::GetProcessedRaster(char* szName, int* pnWidth, int* pnHeight, char* pnEncoding,
                                                    int* pnCompressedSize, int* pnDataSize, int* pnTXISize,
                                                    int* pnTextureType, float* pfAlphaBlending,
                                                    float* pfBumpMapScale, char* pnMipMapCount)
{
    if (GetHighestPriorityTextureFormat(szName, TRUE, FALSE, FALSE, TRUE) != RESTYPE_TXB)
    {
        return NULL;
    }
    CAuroraProcessedTexture* pTexture = new CAuroraProcessedTexture(szName, FALSE);
    if (pTexture == NULL)
    {
        return NULL;
    }
    if (!pTexture->LoadTexture())
    {
        delete pTexture;
        return NULL;
    }
    pTexture->GetProcessedTextureAttrib(pnWidth, pnHeight, pnEncoding, pnCompressedSize, pnDataSize, pnTXISize,
                                        pnTextureType, pfAlphaBlending, pfBumpMapScale, pnMipMapCount);
    return pTexture->GetProcessedTextureDataPtr();
}

// PC 0x005D7330
void* CAuroraInterface::GetResource(char* szName, char* szExtension, int* pnSize, unsigned short* pnType)
{
    char* szActualExtension;
    char szBuffer[256];

    if (szExtension == NULL || pnSize == NULL || szName == NULL || *szName == '\0' || pnType == NULL)
    {
        return NULL;
    }
    szActualExtension = szExtension;
    if (*szExtension == '.')
    {
        szActualExtension++;
    }
    sprintf(szBuffer, "%s", szActualExtension);
    strupr(szBuffer);
    if (strcmp(szBuffer, "MDL") == 0)
    {
        CExoString sModelName;
        BOOL bFound;
        CExoString sLowerName;
        CExoLinkedListNode* pPosition;
        CAuroraModel* pModel;

        sLowerName = szName;
        sLowerName = sLowerName.LowerCase();
        pPosition = m_lstModel.GetHeadPos();
        pModel = (CAuroraModel*)m_lstModel.GetHead();
        bFound = FALSE;
        while (pPosition != NULL)
        {
            if (pModel != NULL)
            {
                pModel->GetResRef().CopyToString(sModelName);
                sModelName = sModelName.LowerCase();
                if (sModelName == sLowerName)
                {
                    bFound = TRUE;
                    break;
                }
                if (sModelName > sLowerName)
                {
                    bFound = FALSE;
                    break;
                }
            }
            pModel = (CAuroraModel*)m_lstModel.GetNext(pPosition);
        }
        if (!bFound)
        {
            pModel = new CAuroraModel(szName, FALSE);
            if (pModel == NULL)
            {
                return NULL;
            }
        }
        if (!pModel->LoadModel())
        {
            if (bFound)
            {
                m_lstModel.Remove(pPosition);
            }
            delete pModel;
            return NULL;
        }
        if (!bFound)
        {
            if (pPosition != NULL)
            {
                m_lstModel.AddBefore(pModel, pPosition);
            }
            else
            {
                m_lstModel.AddTail(pModel);
            }
        }
        *pnSize = pModel->GetModelDataSize();
        *pnType = RESTYPE_MDL;
        return pModel->GetModelDataPtr();
    }
    else if (strcmp(szBuffer, "MDX") == 0)
    {
        CAuroraModelX* pModelX = new CAuroraModelX(szName, FALSE);
        if (pModelX == NULL)
        {
            return NULL;
        }
        if (!pModelX->Load())
        {
            delete pModelX;
            return NULL;
        }
        *pnSize = pModelX->GetModelDataSize();
        *pnType = RESTYPE_MDX;
        return pModelX->GetModelDataPtr();
    }
    else if (strcmp(szBuffer, "TXI") == 0)
    {
        if (g_pExoResMan->Exists(szName, RESTYPE_TXB, (unsigned long*)NULL))
        {
            CAuroraProcessedTexture* pProcessedTexture = new CAuroraProcessedTexture(szName, FALSE);
            if (pProcessedTexture == NULL)
            {
                return NULL;
            }
            if (!pProcessedTexture->LoadTexture())
            {
                delete pProcessedTexture;
                return NULL;
            }
            *pnSize = -1 - pProcessedTexture->GetProcessedTextureTXISize();
            return pProcessedTexture->GetProcessedTextureTXIPtr();
        }
        else
        {
            CAuroraTXI* pTXI = new CAuroraTXI(szName, FALSE);
            if (pTXI == NULL)
            {
                return NULL;
            }
            if (!pTXI->LoadTXI())
            {
                delete pTXI;
                return NULL;
            }
            *pnSize = pTXI->GetTXIDataSize();
            *pnType = RESTYPE_TXI;
            return pTXI->GetTXIDataPtr();
        }
    }
    else if (strcmp(szBuffer, "MAT") == 0)
    {
        CAuroraMAT* pMAT = new CAuroraMAT(szName, FALSE);
        if (pMAT == NULL)
        {
            return NULL;
        }
        if (!pMAT->LoadMAT())
        {
            delete pMAT;
            return NULL;
        }
        *pnSize = pMAT->GetMATDataSize();
        *pnType = RESTYPE_MAT;
        return pMAT->GetMATDataPtr();
    }
    else if (strcmp(szBuffer, "MAB") == 0)
    {
        CAuroraMAB* pMAB = new CAuroraMAB(szName, FALSE);
        if (pMAB == NULL)
        {
            return NULL;
        }
        if (!pMAB->LoadMAB())
        {
            delete pMAB;
            return NULL;
        }
        *pnSize = pMAB->GetMABDataSize();
        *pnType = RESTYPE_MAB;
        return pMAB->GetMABDataPtr();
    }
    else if (strcmp(szBuffer, "TGA") == 0)
    {
        CAuroraTexture* pTexture = new CAuroraTexture(szName, FALSE);
        if (pTexture == NULL)
        {
            return NULL;
        }
        if (!pTexture->LoadTexture())
        {
            delete pTexture;
            return NULL;
        }
        *pnSize = pTexture->GetTextureDataSize();
        *pnType = RESTYPE_TGA;
        return pTexture->GetTextureDataPtr();
    }
    else if (strcmp(szBuffer, "VIS") == 0)
    {
        CAuroraVisibility* pVisibility = new CAuroraVisibility(szName, FALSE);
        if (pVisibility == NULL)
        {
            return NULL;
        }
        if (!pVisibility->LoadVisibility())
        {
            delete pVisibility;
            return NULL;
        }
        *pnSize = pVisibility->GetVisibilityDataSize();
        *pnType = RESTYPE_VIS;
        return pVisibility->GetVisibilityDataPtr();
    }
    else if (strcmp(szBuffer, "TXB") == 0)
    {
        CAuroraProcessedTexture* pProcessedTexture = new CAuroraProcessedTexture(szName, FALSE);
        if (pProcessedTexture == NULL)
        {
            return NULL;
        }
        if (!pProcessedTexture->LoadTexture())
        {
            delete pProcessedTexture;
            return NULL;
        }
        *pnSize = pProcessedTexture->GetProcessedTextureDataSize();
        *pnType = RESTYPE_TXB;
        return pProcessedTexture->GetProcessedTextureDataPtr();
    }
    else if (strcmp(szBuffer, "PVD") == 0)
    {
        BinaryDataResource* pBinaryData = new BinaryDataResource(szName);
        if (pBinaryData == NULL)
        {
            return NULL;
        }
        if (!pBinaryData->LoadBytes())
        {
            delete pBinaryData;
            return NULL;
        }
        *pnSize = pBinaryData->GetDataSize();
        *pnType = RESTYPE_PVD;
        return pBinaryData->GetDataBytes();
    }
    return NULL;
}

// PC 0x005D7B90
void CAuroraInterface::ReleaseResource(void* pResource, int nSize, unsigned short nType)
{
    unsigned char* pData;
    unsigned short nResourceType;

    if (nSize >= 0)
    {
        if (nType != RESTYPE_MDX)
        {
            pData = (unsigned char*)pResource - sizeof(SResourceHelperInfo);
        }
        else
        {
            pData = (unsigned char*)pResource + nSize + sizeof(unsigned long);
        }
        nResourceType = *(unsigned short*)pData;
        pData += sizeof(unsigned short);
        switch (nResourceType)
        {
        case RESTYPE_MDL:
        {
            CExoString sModelName;
            CExoString sName;
            CExoLinkedListNode* pPosition = m_lstModel.GetHeadPos();
            CAuroraModel* pListModel = (CAuroraModel*)m_lstModel.GetHead();
            CAuroraModel* pModel = *(CAuroraModel**)pData;

            pModel->GetResRef().CopyToString(sName);
            sName = sName.LowerCase();
            while (pPosition != NULL)
            {
                if (pListModel != NULL)
                {
                    pListModel->GetResRef().CopyToString(sModelName);
                    sModelName = sModelName.LowerCase();
                    if (sModelName == sName)
                    {
                        m_lstModel.Remove(pPosition);
                        break;
                    }
                    if (sModelName > sName)
                    {
                        return;
                    }
                }
                pListModel = (CAuroraModel*)m_lstModel.GetNext(pPosition);
            }
            pModel->UnloadModel();
            delete pModel;
            break;
        }
        case RESTYPE_MDX:
        {
            CAuroraModelX* pModelX = *(CAuroraModelX**)pData;
            pModelX->Unload();
            delete pModelX;
            break;
        }
        case RESTYPE_TXI:
        {
            CAuroraTXI* pTXI = *(CAuroraTXI**)pData;
            pTXI->UnloadTXI();
            delete pTXI;
            break;
        }
        case RESTYPE_MAT:
        {
            CAuroraMAT* pMAT = *(CAuroraMAT**)pData;
            pMAT->UnloadMAT();
            delete pMAT;
            break;
        }
        case RESTYPE_MAB:
        {
            CAuroraMAB* pMAB = *(CAuroraMAB**)pData;
            pMAB->UnloadMAB();
            delete pMAB;
            break;
        }
        case RESTYPE_VIS:
            delete *(CAuroraVisibility**)pData;
            break;
        case RESTYPE_PVD:
            delete *(BinaryDataResource**)pData;
            break;
        }
    }
    else
    {
        pData = (unsigned char*)pResource - nSize + 3;
        nResourceType = *(unsigned short*)pData;
        pData += sizeof(unsigned short);
        if (nResourceType == RESTYPE_TXB)
        {
            CAuroraProcessedTexture* pProcessedTexture = *(CAuroraProcessedTexture**)pData;
            pProcessedTexture->UnloadTexture();
            delete pProcessedTexture;
        }
    }
}
