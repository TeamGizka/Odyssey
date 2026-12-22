#include "nwerffile.h"
#include "appmanager.h"
#include "resgff.h"
#include <malloc.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define ERF_RESOURCE_FILLER 0xABCDABCD
#define ERF_RESOURCE_PLACEHOLDER 0xBAADF00D

#define NWERFFILE_DEBUG 0
#define STRREF_ERF_MODULE_NOT_FOUND 66742
#define STRREF_ERF_NO_DESCRIPTION 67741


// Dead code: not in the PC executable
BOOL CERFRes::Read(CExoFile& file)
{
    file.Read(this, 4, 1);
    file.Read(&m_nSize, 4, 1);
    return TRUE;
}
// PC 0x0062AFA0 GOG 0x0062AE70 Xbox 0x0015D720
void CERFFile::ExportFilesFromERF(const CExoString& sFileName,
                                 const CExoString& sDirectory, void* hSignature,
                                 int (*pfnProgress)(int, int, int, int),
                                 int nBase, int nRange)
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFFile::ExportFilesFromERF() set entries %d\n", SetNumEntries(0));
    }

    CExoFile file(sFileName, 2057, "rb");

    if (file.FileOpened())
    {
        CExoString sPath;
        CExoLinkedListNode* pKeyPos = m_lstKeys.GetHeadPos();
        CExoLinkedListNode* pResPos = m_lstResources.GetHeadPos();

        for (unsigned long i = 0; i < m_nEntryCount; i++)
        {
            CERFKey* pKey = m_lstKeys.GetAtPos(pKeyPos);
            CERFRes* pRes = m_lstResources.GetAtPos(pResPos);
            sPath = sDirectory + pKey->m_sResRef;
            CExoFile* pOut = new CExoFile(sPath, pKey->m_nResType, "wb");
            pRes->CopyToFile(&file, pOut, hSignature);
            pOut->Flush();

            if (pfnProgress != NULL)
            {
                pfnProgress(i, m_nEntryCount, nBase, nRange);
            }

            delete pOut;
            m_lstKeys.GetNext(pKeyPos);
            m_lstResources.GetNext(pResPos);
        }

        if (pfnProgress != NULL)
        {
            pfnProgress(m_nEntryCount, m_nEntryCount, nBase, nRange);
        }
        return;
    }
}
// PC 0x0062B200 GOG 0x0062B0D0 Xbox 0x0015DA00
void CERFFile::ImportFiles(const CExoString& sDirectory, void* hSignature,
                          int (*pfnProgress)(int, int, int, int), int nBase,
                          int nRange)
{
    CExoArrayList<CExoString> lstFiles;
    CExoString sFile;

    g_pExoBase->GetDirectoryList(&lstFiles, sDirectory, RESTYPE_INVALID, 0, 0);
    SetNumEntries(lstFiles.num);

    for (int i = 0; i < lstFiles.num; i++)
    {
        sFile.Format("%s%s", sDirectory.CStr(), lstFiles.element[i]);
        WriteResource(sFile, hSignature);

        if (pfnProgress != NULL)
        {
            pfnProgress(i, lstFiles.num, nBase, nRange);
        }
    }

}

#ifdef _XBOX

int CERFFile::ReadHeaderVariance(const CExoString& sFileName, void* pSignature)  // Xbox 0x0015CB30
{
    CExoFile file(sFileName, 2057, "rb");
    HANDLE hSignature = INVALID_HANDLE_VALUE;
    unsigned long i;

    if (pSignature != NULL)
    {
        hSignature = XCalculateSignatureBegin(0);
    }

    if (file.FileOpened())
    {
        file.Seek(160, 0);

        for (i = 0; i < m_nLanguageCount; i++)
        {
            CERFString* pString = new CERFString;
            pString->Read(file);

            if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate(hSignature, (BYTE*)pString, 4);
                XCalculateSignatureUpdate(hSignature, (BYTE*)pString->m_pText,
                                          pString->m_nLength);
            }

            m_lstStrings.AddTail(pString);
        }

        for (i = 0; i < m_nEntryCount; i++)
        {
            CERFKey* pKey = new CERFKey;
            pKey->Read(file);

            if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate(hSignature, (BYTE*)pKey, 16);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pKey->m_nResId,
                                          4);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pKey->m_nResType,
                                          2);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pKey->m_nUnused,
                                          2);
            }

            m_lstKeys.AddTail(pKey);
        }

        for (i = 0; i < m_nEntryCount; i++)
        {
            CERFRes* pRes = new CERFRes;
            pRes->Read(file);

            if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate(hSignature, (BYTE*)pRes, 4);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pRes->m_nSize, 4);
            }

            m_lstResources.AddTail(pRes);
        }
    }

    if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
    {
        XCalculateSignatureEnd(hSignature, (PXCALCSIG_SIGNATURE)pSignature);
    }

    return 1;
}
#else
int CERFFile::ReadHeaderVariance(const CExoString& sFileName)  // PC 0x0062A3E0 GOG 0x0062A2B0
{
    CExoFile file(sFileName, 2057, "rb");

    if (file.FileOpened())
    {
        file.Seek(160, 0);

        for (unsigned long i = 0; i < m_nLanguageCount; i++)
        {
            CERFString* pString = new CERFString;
            pString->Read(file);
            m_lstStrings.AddTail(pString);
        }

        for (unsigned long j = 0; j < m_nEntryCount; j++)
        {
            CERFKey* pKey = new CERFKey;
            pKey->Read(file);
            m_lstKeys.AddTail(pKey);
        }

        for (unsigned long k = 0; k < m_nEntryCount; k++)
        {
            CERFRes* pRes = new CERFRes;
            pRes->Read(file);
            m_lstResources.AddTail(pRes);
        }
    }

    return 1;
}
#endif
// PC 0x0062A5C0 GOG 0x0062A490 Xbox 0x0015CE10
BOOL CERFFile::WriteStringTable()
{
    CExoFile* pFile = m_pFile;

    if (pFile != NULL)
    {
        unsigned long nCount = m_lstStrings.Count();
        unsigned long nSize = 0;
        unsigned long nStart = pFile->GetOffset();

        CExoLinkedListNode* pNode = m_lstStrings.GetHeadPos();

        while (pNode != NULL)
        {
            CERFString* pString = m_lstStrings.GetAtPos(pNode);
            nSize = pString->m_nLength + 8;
            pString->Write(*m_pFile);
            m_lstStrings.GetNext(pNode);
        }

        unsigned long nEnd = m_pFile->GetOffset();
        m_pFile->Seek(8, 0);
        m_pFile->Write(&nCount, 4, 1);
        m_pFile->Write(&nSize, 4, 1);
        int nPos = m_pFile->GetOffset() + 4;
        m_pFile->Seek(nPos, 0);
        m_nStringTablePos = nStart;
        m_pFile->Write(&nStart, 4, 1);
        m_nKeyListPos = nEnd;
        m_pFile->Write(&nEnd, 4, 1);
        m_pFile->SeekEnd();
        return TRUE;
    }

    return FALSE;
}
// PC 0x0062B320 GOG 0x0062B1F0 Xbox 0x0015D920
BOOL CERFFile::Reset()
{
    memset(this, 0, 160);

    while (!m_lstStrings.IsEmpty())
    {
        CERFString* pString = m_lstStrings.RemoveHead();

        if (pString != NULL)
        {
            delete pString;
        }
    }

    while (!m_lstKeys.IsEmpty())
    {
        CERFKey* pKey = m_lstKeys.RemoveHead();

        if (pKey != NULL)
        {
            delete pKey;
        }
    }

    while (!m_lstResources.IsEmpty())
    {
        CERFRes* pRes = m_lstResources.RemoveHead();

        if (pRes != NULL)
        {
            delete pRes;
        }
    }

    return TRUE;
}
// PC 0x0062B400 GOG 0x0062B2D0 Xbox 0x0015DAF0
CERFFile::~CERFFile()
{
    Reset();
}

// Dead code: not in the PC executable
BOOL CERFString::Write(CExoFile& file)
{
    file.Write(this, 4, 1);
    file.Write(&m_nLength, 4, 1);
    file.Write(m_pText, m_nLength, 1);
    return TRUE;
}
// PC 0x0062A730 GOG 0x0062A600
inline CERFKey::~CERFKey()
{
    m_nResId = 0;
    m_nResType = -1;
    memset(m_sResRef, 0, 16);
    if (NWERFFILE_DEBUG)
    {
        CExoFile* pFile = NULL;
        Write(*pFile);
    }
}

// Dead code: not in the PC executable
BOOL CERFKey::Reset()
{
    m_nResId = 0;
    m_nResType = -1;
    memset(m_sResRef, 0, 16);
    return TRUE;
}
// PC 0x0062A750 GOG 0x0062A620
inline CERFRes::~CERFRes()
{

    if (m_pData != NULL)
    {
        delete m_pData;
        m_pData = NULL;
    }

    m_nOffset = 0;
    m_nSize = 0;
    if (NWERFFILE_DEBUG)
    {
        CERFString* pString = NULL;
        delete pString;
    }
}

// Dead code: not in the PC executable
BOOL CERFRes::Reset()
{
    if (m_pData != NULL)
    {
        delete m_pData;
        m_pData = NULL;
    }

    m_nOffset = 0;
    m_nSize = 0;
    return TRUE;
}
// PC 0x0062A7F0 GOG 0x0062A6C0 Xbox 0x0015D000
CERFFile::CERFFile()
{
    memset(this, 0, 160);
    m_pFile = NULL;
    m_nNumEntries = 0;
    m_nCurEntry = 0;
}
// PC 0x0062A880 GOG 0x0062A750 Xbox 0x0015D090
BOOL CERFFile::SetNumEntries(unsigned long nEntries)
{
    CERFKey key;
    unsigned long nFiller;

    if (m_pFile != NULL)
    {
        m_nNumEntries = nEntries;
        m_nCurEntry = 0;
        m_pFile->Seek(16, 0);
        m_pFile->Write(&nEntries, 4, 1);
        m_pFile->Seek(m_nKeyListPos, 0);

        for (unsigned long i = 0; i < nEntries; i++)
        {
            m_pFile->Write(&key, 24, 1);
        }

        m_nResourceListPos = m_pFile->GetOffset();
        m_pFile->Seek(28, 0);
        m_pFile->Write(&m_nResourceListPos, 4, 1);
        m_pFile->SeekEnd();
        nFiller = ERF_RESOURCE_PLACEHOLDER;

        for (unsigned long j = 0; j < nEntries; j++)
        {
            m_pFile->Write(&nFiller, 4, 1);
            m_pFile->Write(&nFiller, 4, 1);
        }

        return TRUE;
    }

    if (NWERFFILE_DEBUG)
    {
        CERFRes* pRes = NULL;
        pRes->CopyToFile(m_pFile, m_pFile, NULL);
    }
    return FALSE;
}
// PC 0x0062A9F0 GOG 0x0062A8C0 Xbox 0x0015D1D0
BOOL CERFFile::WriteResource(const CExoString& sFileName, void* hSignature)
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFFile::WriteResource() set entries %d\n", SetNumEntries(m_nNumEntries));
    }
    if (m_nCurEntry < m_nNumEntries && m_pFile != NULL)
    {
        CERFKey key;
        CERFRes res;
        CExoFile* pIn;
        pIn = new CExoFile(sFileName, RESTYPE_INVALID, "rb");

        int nColon = sFileName.Find(":", 0);
        CExoString sName =
            sFileName.Right(sFileName.GetLength() - nColon - 1);
        int nDot = sName.Find(".", 0);
        CExoString sExtension = sName.Right(sName.GetLength() - nDot - 1);
        sName = sName.Left(nDot);

        unsigned long nType = g_pExoBase->GetResTypeFromExtension(sExtension);
        key.SetName(sName);
        key.m_nResId = m_nCurEntry;
        key.m_nResType = nType;

        int nSize = pIn->GetSize();
        int nRemaining = nSize;
        CAppManager* pApp = g_pAppManager;

        if (g_pAppManager->m_pLargeTempBuffer == NULL)
        {
            g_pAppManager->AllocLargeTempBuffer();
        }

        void* pTemp = pApp->m_pLargeTempBuffer;
        unsigned long nOffset = m_pFile->GetOffset();

        while (nRemaining > 0)
        {
            int nChunk = nRemaining > 0x3FFFF ? 0x3FFFF : nRemaining;

            pIn->Read(pTemp, 1, nChunk);
#ifdef _XBOX
            if (hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate((HANDLE)hSignature,
                                          (unsigned char*)pTemp, nChunk);
            }
#endif
            m_pFile->Write(pTemp, nChunk, 1);
            nRemaining -= nChunk;
        }
        m_pFile->Seek(m_nResourceListPos + m_nCurEntry * 8, 0);
        m_pFile->Write(&nOffset, 4, 1);
        m_pFile->Write(&nSize, 4, 1);
        m_pFile->SeekEnd();

        delete pIn;

        m_pFile->Seek(m_nKeyListPos + m_nCurEntry * 24, 0);
        key.Write(*m_pFile);
        m_pFile->SeekEnd();
        m_nCurEntry++;
        return TRUE;
    }

    return FALSE;
}
// PC 0x00629E70 GOG 0x00629D40 Xbox 0x0015C6F0
void CERFFile::SetVersion(char* sVersion)
{
    memcpy(m_sFileType, sVersion, 4);
    memcpy(m_sVersion, sVersion + 4, 4);
}

// Dead code: not in the PC executable
BOOL CERFFile::AddResource(CExoString& sFileName)
{
    CExoString sExtension;
    CExoString sName;
    CERFKey* pKey = new CERFKey;
    CERFRes* pRes = new CERFRes;
    CExoFile* pFile = new CExoFile(sFileName, RESTYPE_INVALID, "rb");

    if (pFile->FileOpened())
    {
        int nColon = sFileName.Find(":", 0);
        sName = sFileName.Right(sFileName.GetLength() - nColon - 1);
        int nDot = sName.Find(".", 0);
        sExtension = sName.Right(sName.GetLength() - nDot - 1);
        sName = sName.Left(nDot);

        unsigned short nResType =
            g_pExoBase->GetResTypeFromExtension(sExtension);
        pKey->SetName(sName);
        pKey->m_nResId = m_nEntryCount;
        pKey->m_nResType = nResType;

        pRes->m_nSize = pFile->GetSize();
        pRes->m_pData = new char[pRes->m_nSize];
        pFile->Read(pRes->m_pData, 1, pRes->m_nSize);

        m_lstKeys.AddTail(pKey);
        m_lstResources.AddTail(pRes);
        m_nEntryCount++;
        delete pFile;
        return TRUE;
    }

    return FALSE;
}

// Dead code: not in the PC executable
BOOL CERFFile::AddResource(char* sResRef, unsigned short nResType, CRes* pRes)
{
    CERFKey* pKey = new CERFKey;
    CERFRes* pERFRes = new CERFRes;

    memcpy(pKey->m_sResRef, sResRef, 16);
    pKey->m_nResId = m_nEntryCount;
    pKey->m_nResType = nResType;

    pERFRes->m_nSize = pRes->GetSize();
    pERFRes->m_pData = new char[pERFRes->m_nSize];
    memcpy(pERFRes->m_pData, pRes->GetData(), pERFRes->m_nSize);

    m_lstKeys.AddTail(pKey);
    m_lstResources.AddTail(pERFRes);
    m_nEntryCount++;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CERFFile::RemoveResource(CExoString& sResRef, unsigned short nResType)
{
    int bRemoved = FALSE;
    CExoLinkedListNode* pPos = m_lstKeys.GetHeadPos();

    while (pPos != NULL)
    {
        CERFKey* pKey = m_lstKeys.GetAtPos(pPos);

        if (pKey->m_nResType == nResType &&
            CExoString(pKey->m_sResRef) == sResRef)
        {
            CERFRes* pRes = m_lstResources.GetAtPos(pPos);
            delete pKey;
            delete pRes;
            m_lstKeys.Remove(pPos);
            m_lstResources.Remove(pPos);
            m_nEntryCount--;
            bRemoved = TRUE;
            break;
        }

        m_lstResources.GetNext(pPos);
    }

    return bRemoved;
}

// Dead code: not in the PC executable
BOOL CERFFile::RemoveResource(CERFRes* pRes)
{
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CERFFile::AddString(CERFString* pString)
{
    CERFString* pNewString = new CERFString;
    pNewString->m_nLanguageId = pString->m_nLanguageId;

    CExoString sText = pString->GetText();
    pNewString->SetText(sText);
    m_lstStrings.AddTail(pNewString);
    return TRUE;
}
// PC 0x00629E90 GOG 0x00629D60
#ifdef _XBOX

int CERFFile::Read(const CExoString& sFileName, void* pSignature)  // Xbox 0x0015C710
#else
BOOL CERFFile::Read(const CExoString& sFileName)
#endif
{
    CExoFile file(sFileName, 2057, "rb");

    if (file.FileOpened())
    {
        file.Seek(0, 0);
        m_nFileSize = file.GetSize();
        file.Read(this, 8, 1);
        file.Read(&m_nLanguageCount, 4, 1);
        file.Read(&m_nLocStringSize, 4, 1);
        file.Read(&m_nEntryCount, 4, 1);
        file.Read(&m_nOffsetToLocStrings, 4, 1);
        file.Read(&m_nOffsetToKeyList, 4, 1);
        file.Read(&m_nOffsetToResourceList, 4, 1);
        file.Read(&m_nBuildYear, 4, 1);
        file.Read(&m_nBuildDay, 4, 1);
        file.Read(&m_nDescriptionStrRef, 4, 1);
        file.Read(m_aReserved, 116, 1);
#ifdef _XBOX
        if (pSignature != NULL)
        {
            HANDLE hSignature = XCalculateSignatureBegin(0);

            if (hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate(hSignature, (BYTE*)this, 160);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&m_nFileSize, 4);
                XCalculateSignatureEnd(hSignature,
                                       (PXCALCSIG_SIGNATURE)pSignature);
            }
        }
#endif
    }

    return TRUE;
}
// PC 0x0062A000 GOG 0x00629ED0 Xbox 0x0015C880
BOOL CERFFile::Create(CExoString& sFileName)
{
    m_pFile = new CExoFile(sFileName, RESTYPE_SAV, "wb");
    return m_pFile->FileOpened() != 0;
}
// PC 0x0062A0C0 GOG 0x00629F90 Xbox 0x0015C900
BOOL CERFFile::WriteHeader()
{
    if (m_pFile != NULL)
    {
        time_t tTime = time(NULL);
        struct tm* pTime = localtime(&tTime);

        if (pTime != NULL)
        {
            m_nBuildYear = pTime->tm_year;
            m_nBuildDay = pTime->tm_yday;
        }

        m_pFile->Write(this, 160, 1);
        return TRUE;
    }

    return FALSE;
}
// PC 0x0062A120 GOG 0x00629FF0 Xbox 0x0015C960
BOOL CERFFile::Finish()
{
    m_pFile->Flush();
    delete m_pFile;
    m_pFile = NULL;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CERFFile::Write(CExoString& sFileName)
{
    int bResult = FALSE;
    CExoFile file(sFileName, RESTYPE_SAV, "wb");

    if (file.FileOpened())
    {
        RecalculateOffsets();

        time_t tTime = time(NULL);
        struct tm* pTime = localtime(&tTime);

        if (pTime != NULL)
        {
            m_nBuildYear = pTime->tm_year;
            m_nBuildDay = pTime->tm_yday;
        }

        file.Write(this, 8, 1);
        file.Write(&m_nLanguageCount, 4, 1);
        file.Write(&m_nLocStringSize, 4, 1);
        file.Write(&m_nEntryCount, 4, 1);
        file.Write(&m_nOffsetToLocStrings, 4, 1);
        file.Write(&m_nOffsetToKeyList, 4, 1);
        file.Write(&m_nOffsetToResourceList, 4, 1);
        file.Write(&m_nBuildYear, 4, 1);
        file.Write(&m_nBuildDay, 4, 1);
        file.Write(&m_nDescriptionStrRef, 4, 1);
        file.Write(m_aReserved, 116, 1);

        CExoLinkedListNode* pPos = m_lstStrings.GetHeadPos();

        while (pPos != NULL)
        {
            m_lstStrings.GetAtPos(pPos)->Write(file);
            m_lstStrings.GetNext(pPos);
        }

        pPos = m_lstKeys.GetHeadPos();

        while (pPos != NULL)
        {
            m_lstKeys.GetAtPos(pPos)->Write(file);
            m_lstKeys.GetNext(pPos);
        }

        unsigned long nValue = ERF_RESOURCE_FILLER;

        for (unsigned long i = 0; i < m_lstResources.Count(); i++)
        {
            file.Write(&nValue, 4, 1);
            file.Write(&nValue, 4, 1);
        }

        pPos = m_lstResources.GetHeadPos();
        nValue = 0;

        while (pPos != NULL)
        {
            m_lstResources.GetAtPos(pPos)->Write(file,
                                                 m_nOffsetToResourceList +
                                                     nValue);
            m_lstResources.GetNext(pPos);
            nValue += 8;
        }

        bResult = TRUE;
    }

    return bResult;
}

// Dead code: not in the PC executable
void CERFFile::RecalculateOffsets()
{
    m_nEntryCount = m_lstKeys.Count();
    m_nLanguageCount = m_lstStrings.Count();

    unsigned long nSize = 0;
    CExoLinkedListNode* pPos = m_lstStrings.GetHeadPos();

    while (pPos != NULL)
    {
        nSize += m_lstStrings.GetAtPos(pPos)->m_nLength + 8;
        m_lstStrings.GetNext(pPos);
    }

    m_nLocStringSize = nSize;
    m_nOffsetToLocStrings = 160;
    m_nOffsetToKeyList = m_nOffsetToLocStrings + m_nLocStringSize;
    m_nOffsetToResourceList = m_nOffsetToKeyList + m_lstKeys.Count() * 24;
}

// Dead code: not in the PC executable
BOOL CERFFile::ReadModuleDescription(const CExoString& sFileName,
                                     unsigned short nLanguage,
                                     unsigned long* pnStrRef,
                                     CExoString* psDescription)
{
    CExoFile* pFile = new CExoFile(sFileName, RESTYPE_MOD, "rb");

    if (!pFile->FileOpened())
    {
        *pnStrRef = STRREF_ERF_MODULE_NOT_FOUND;
        delete pFile;
        return FALSE;
    }

    unsigned long aHeader[40];
    pFile->Read(aHeader, 160, 1);

    if (aHeader[10] != 0xFFFFFFFF && aHeader[10] != 0)
    {
        *pnStrRef = aHeader[10];
        delete pFile;
        return TRUE;
    }

    *pnStrRef = 0xFFFFFFFF;
    int nLanguageCount = aHeader[2];

    if (nLanguageCount == 0)
    {
        *pnStrRef = STRREF_ERF_NO_DESCRIPTION;
        delete pFile;
        return TRUE;
    }

    CERFString* pStrings = new CERFString[nLanguageCount];

    for (int i = 0; i < nLanguageCount; i++)
    {
        unsigned long nLanguageId;
        unsigned long nLength;
        pFile->Read(&nLanguageId, 4, 1);
        pFile->Read(&nLength, 4, 1);
        char* pText = new char[nLength];
        pFile->Read(pText, 1, nLength);
        pStrings[i].m_nLanguageId = nLanguageId;
        pStrings[i].m_nLength = nLength;
        pStrings[i].m_pText = pText;
    }

    if (nLanguageCount == 1)
    {
        psDescription->Format("%s", pStrings[0].GetText().CStr());
        delete pFile;
        delete[] pStrings;
        return TRUE;
    }

    for (int j = 0; j < nLanguageCount; j++)
    {
        if (pStrings[j].m_nLanguageId == nLanguage)
        {
            psDescription->Format("%s", pStrings[j].GetText().CStr());
            delete pFile;
            delete[] pStrings;
            return TRUE;
        }
    }

    for (int k = 0; k < nLanguageCount; k++)
    {
        if (pStrings[k].m_nLanguageId == 0)
        {
            psDescription->Format("%s", pStrings[k].GetText().CStr());
            delete pFile;
            delete[] pStrings;
            return TRUE;
        }
    }

    psDescription->Format("%s", pStrings[0].GetText().CStr());
    delete pFile;
    delete[] pStrings;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CERFKey::Read(CExoFile& file)  // Xbox 0x0015C9F0
{
    EXOXBOXASSERT(file.FileOpened());
    file.Read(this, 16, 1);
    file.Read(&m_nResId, 4, 1);
    file.Read(&m_nResType, 2, 1);
    file.Read(&m_nUnused, 2, 1);
    return TRUE;
}
// PC 0x0062A160 GOG 0x0062A030 Xbox 0x0015C9A0
void CERFKey::SetName(CExoString& sName)
{
    memset(m_sResRef, 0, 16);
    memcpy(m_sResRef, sName.CStr(), sName.GetLength());
}
// PC 0x0062A1B0 GOG 0x0062A080 Xbox 0x0015C9F0
BOOL CERFKey::Write(CExoFile& file)
{
    EXOXBOXASSERT(file.FileOpened());
    file.Write(this, 16, 1);
    file.Write(&m_nResId, 4, 1);
    file.Write(&m_nResType, 2, 1);
    file.Write(&m_nUnused, 2, 1);
    return TRUE;
}
// PC 0x0062A780 GOG 0x0062A650 Xbox 0x0015CF80
int CERFRes::CopyToFile(CExoFile* pIn, CExoFile* pOut, void* pBuffer)
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFRes::CopyToFile() written %d\n", Write(*pOut, 0));
    }
    pIn->Seek(m_nOffset, 0);

    CAppManager* pApp = g_pAppManager;

    if (g_pAppManager->m_pLargeTempBuffer == NULL)
    {
        g_pAppManager->AllocLargeTempBuffer();
    }

    void* pTemp = pApp->m_pLargeTempBuffer;
    int nRemaining;
    unsigned long nChunk;

    for (nRemaining = m_nSize; nRemaining > 0; nRemaining -= nChunk)
    {
        nChunk = nRemaining;

        if (nRemaining >= 0x40000)
        {
            nChunk = 0x40000;
        }

        pIn->Read(pTemp, nChunk, 1);
        pOut->Write(pTemp, nChunk, 1);
#ifdef _XBOX
        if (pBuffer != INVALID_HANDLE_VALUE && nChunk != 0)
        {
            XCalculateSignatureUpdate((HANDLE)pBuffer, (unsigned char*)pTemp,
                                      nChunk);
        }
#endif
    }

    return 1;
}
// PC 0x0062AD60 GOG 0x0062AC30 Xbox 0x0015D4D0
BOOL CERFFile::WriteResource(char* sResRef, unsigned short nResType, CRes* pRes,
                             BOOL bIsGFF, void* hSignature)
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFFile::WriteResource() set entries %d\n", SetNumEntries(m_nNumEntries));
    }
    CERFKey key;
    CERFRes res;

    if (m_nCurEntry >= m_nNumEntries || m_pFile == NULL)
    {
        return FALSE;
    }

    CExoString sName(sResRef);
    key.SetName(sName);
    key.m_nResId = m_nCurEntry;
    key.m_nResType = nResType;

    if (bIsGFF != FALSE)
    {
        unsigned long nOffset = m_pFile->GetOffset();
        CResGFF* pGFF = (CResGFF*)pRes;
        pGFF->Pack(0, 0);
        pGFF->GetTotalSize();
#ifdef _XBOX
        if (hSignature != INVALID_HANDLE_VALUE)
        {
            XCalculateSignatureUpdate((HANDLE)hSignature,
                                      (unsigned char*)pGFF->GetData(),
                                      pGFF->GetSize());
        }
#endif
        unsigned long nSize;
        pGFF->WriteGFFData(*m_pFile, nSize);
        m_pFile->Seek(m_nResourceListPos + m_nCurEntry * 8, 0);
        m_pFile->Write(&nOffset, 4, 1);
        m_pFile->Write(&nSize, 4, 1);
    }
    else
    {
        res.m_nSize = pRes->GetSize();
        void* pData = new char[pRes->GetSize()];
        memcpy(pData, pRes->GetData(), pRes->GetSize());
#ifdef _XBOX
        if (hSignature != INVALID_HANDLE_VALUE)
        {
            XCalculateSignatureUpdate((HANDLE)hSignature,
                                      (unsigned char*)pRes->GetData(),
                                      pRes->GetSize());
        }
#endif
        res.m_pData = pData;
        res.Write(*m_pFile, m_nResourceListPos + m_nCurEntry * 8);
    }

    m_pFile->Seek(m_nKeyListPos + m_nCurEntry * 24, 0);
    key.Write(*m_pFile);
    m_pFile->SeekEnd();
    m_nCurEntry++;
    return TRUE;
}
// PC 0x0062A200 GOG 0x0062A0D0 Xbox 0x0015CA50
BOOL CERFRes::Write(CExoFile& file, unsigned long nTableOffset)
{
    m_nOffset = file.GetOffset();
    file.Write(m_pData, m_nSize, 1);
    file.Seek(nTableOffset, 0);
    file.Write(this, 4, 1);
    file.Write(&m_nSize, 4, 1);
    file.SeekEnd();
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CERFString::Reset()
{
    if (m_pText != NULL)
    {
        delete m_pText;
        m_pText = NULL;
    }

    m_nLanguageId = 0;
    m_nLength = 0;
    return TRUE;
}

// Dead code: not in the PC executable
CExoString CERFString::GetText()
{
    return CExoString(m_pText, m_nLength);
}
// PC 0x0062A260 GOG 0x0062A130 Xbox 0x0015CAB0
int CERFString::SetText(CExoString& sText)
{
    if (m_pText != NULL)
    {
        delete m_pText;
    }

    m_nLength = sText.GetLength();
#ifdef _XBOX
    m_pText = new char[m_nLength + 1];
    EXOXBOXASSERT(m_pText);
    int nLength = m_nLength;
#else
    char* pText = new char[m_nLength + 1];
    int nLength = m_nLength;
    m_pText = pText;
#endif
    memcpy(m_pText, sText.CStr(), nLength);
    m_pText[m_nLength] = 0;
    return nLength;
}
// PC 0x0062A2D0 GOG 0x0062A1A0
BOOL CERFString::Read(CExoFile& file)
{
    CExoString sText;

    file.Read(this, 4, 1);
    file.Read(&m_nLength, 4, 1);
    file.Read(sText, m_nLength);
    SetText(sText);
    return TRUE;
}
