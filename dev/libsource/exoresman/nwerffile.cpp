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

static inline void TraceSetNumEntries();
static inline void TraceERFFile();
// Dead code: not in the PC executable
BOOL CERFRes::Read(CExoFile& file)
{
    file.Read(this, 4, 1);
    file.Read(&m_nSize, 4, 1);
    return TRUE;
}
// PC 0x005DE1A0  Xbox 0x0014B1F0
void CERFFile::ImportFiles(const CExoString& sDirectory, void* hSignature,
                          int (*pfnProgress)(int, int, int, int), int nBase,
                          int nRange)
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFFile::ImportFiles() arg 2 %d\n", nRange);
    }
    CExoArrayList<CExoString> lstFiles;
    CExoString sFile;

    g_pExoBase->GetDirectoryList(&lstFiles, sDirectory, RESTYPE_INVALID, FALSE, 0);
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
// Xbox 0x0014A250
int CERFFile::ReadHeaderVariance(const CExoString& sFileName, void* pSignature)
{
    CExoFile file(sFileName, 2057, "rb");
    HANDLE hSignature = INVALID_HANDLE_VALUE;

    if (pSignature != NULL)
    {
        hSignature = XCalculateSignatureBegin(0);
    }

    if (file.FileOpened())
    {
        file.Seek(160, 0);

        for (unsigned long i = 0; i < m_nLanguageCount; i++)
        {
            CERFString* pString = new CERFString;
            pString->Read(file);

            if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate(hSignature, (BYTE*)pString, 4);
                XCalculateSignatureUpdate(hSignature, (BYTE*)pString->m_pText,
                                          pString->m_nSize);
            }

            m_lstStringList.AddTail(pString);
        }

        for (unsigned long j = 0; j < m_nEntryCount; j++)
        {
            CERFKey* pKey = new CERFKey;
            pKey->Read(file);

            if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate(hSignature, (BYTE*)pKey, 16);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pKey->m_nID,
                                          4);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pKey->m_nType,
                                          2);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pKey->m_nUnused,
                                          2);
            }

            m_lstKeyList.AddTail(pKey);
        }

        for (unsigned long k = 0; k < m_nEntryCount; k++)
        {
            CERFRes* pRes = new CERFRes;
            pRes->Read(file);

            if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate(hSignature, (BYTE*)pRes, 4);
                XCalculateSignatureUpdate(hSignature, (BYTE*)&pRes->m_nSize, 4);
            }

            m_lstResList.AddTail(pRes);
        }
    }

    if (pSignature != NULL && hSignature != INVALID_HANDLE_VALUE)
    {
        XCalculateSignatureEnd(hSignature, (PXCALCSIG_SIGNATURE)pSignature);
    }

    return 1;
}
#else
int CERFFile::ReadHeaderVariance(const CExoString& sFileName)  // PC 0x005DD3C0
{
    CExoFile file(sFileName, 2057, "rb");

    if (file.FileOpened())
    {
        file.Seek(160, 0);

        for (unsigned long i = 0; i < m_nLanguageCount; i++)
        {
            CERFString* pString = new CERFString;
            pString->Read(file);
            m_lstStringList.AddTail(pString);
        }

        for (unsigned long j = 0; j < m_nEntryCount; j++)
        {
            CERFKey* pKey = new CERFKey;
            pKey->Read(file);
            m_lstKeyList.AddTail(pKey);
        }

        for (unsigned long k = 0; k < m_nEntryCount; k++)
        {
            CERFRes* pRes = new CERFRes;
            pRes->Read(file);
            m_lstResList.AddTail(pRes);
        }
    }

    return 1;
}
#endif
// PC 0x005DD5A0  Xbox 0x0014A500
BOOL CERFFile::WriteStringTable()
{
    CExoFile* pFile = m_pOutFile;

    if (pFile != NULL)
    {
        unsigned long nCount = m_lstStringList.Count();
        unsigned long nSize = 0;
        unsigned long nStart = pFile->GetOffset();

        CExoLinkedListNode* pNode = m_lstStringList.GetHeadPos();

        while (pNode != NULL)
        {
            CERFString* pString = m_lstStringList.GetAtPos(pNode);
            nSize = pString->m_nSize + 8;
            pString->Write(*m_pOutFile);
            m_lstStringList.GetNext(pNode);
        }

        unsigned long nEnd = m_pOutFile->GetOffset();
        m_pOutFile->Seek(8, 0);
        m_pOutFile->Write(&nCount, 4, 1);
        m_pOutFile->Write(&nSize, 4, 1);
        int nPos = m_pOutFile->GetOffset() + 4;
        m_pOutFile->Seek(nPos, 0);
        m_nStringTablePos = nStart;
        m_pOutFile->Write(&nStart, 4, 1);
        m_nKeyOffset = nEnd;
        m_pOutFile->Write(&nEnd, 4, 1);
        m_pOutFile->SeekEnd();
        return TRUE;
    }

    return FALSE;
}
// PC 0x005DE2C0  Xbox 0x0014B310
BOOL CERFFile::Reset()
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFFile::Reset() %p\n", this);
    }
    memset(this, 0, 160);

    while (!m_lstStringList.IsEmpty())
    {
        CERFString* pString = m_lstStringList.RemoveHead();

        if (pString != NULL)
        {
            delete pString;
        }
    }

    while (!m_lstKeyList.IsEmpty())
    {
        CERFKey* pKey = m_lstKeyList.RemoveHead();

        if (pKey != NULL)
        {
            delete pKey;
        }
    }

    while (!m_lstResList.IsEmpty())
    {
        CERFRes* pRes = m_lstResList.RemoveHead();

        if (pRes != NULL)
        {
            delete pRes;
        }
    }

    return TRUE;
}
// PC 0x005DE3A0  Xbox 0x0014B3F0
CERFFile::~CERFFile()
{
    Reset();
}
// Dead code: not in the PC executable
BOOL CERFString::Write(CExoFile& file)
{
    file.Write(this, 4, 1);
    file.Write(&m_nSize, 4, 1);
    file.Write(m_pText, m_nSize, 1);
    return TRUE;
}
// PC 0x005DD710  Xbox 0x0014AF90
void CERFFile::ExportFilesFromERF(const CExoString& sFileName,
                                 const CExoString& sDirectory, void* hSignature,
                                 int (*pfnProgress)(int, int, int, int),
                                 int nBase, int nRange)
{
    CExoFile file(sFileName, 2057, "rb");

    if (file.FileOpened())
    {
        CExoString sPath;
        CExoLinkedListNode* pKeyPos = m_lstKeyList.GetHeadPos();
        CExoLinkedListNode* pResPos = m_lstResList.GetHeadPos();

        for (unsigned long i = 0; i < m_nEntryCount; i++)
        {
            CERFKey* pKey = m_lstKeyList.GetAtPos(pKeyPos);
            CERFRes* pRes = m_lstResList.GetAtPos(pResPos);
            sPath = sDirectory + pKey->m_sName;
            CExoFile* pOut = new CExoFile(sPath, pKey->m_nType, "wb");
            pRes->CopyToFile(&file, pOut, hSignature);
            pOut->Flush();

            if (pfnProgress != NULL)
            {
                pfnProgress(i, m_nEntryCount, nBase, nRange);
            }

            delete pOut;
            m_lstKeyList.GetNext(pKeyPos);
            m_lstResList.GetNext(pResPos);
        }

        if (pfnProgress != NULL)
        {
            pfnProgress(m_nEntryCount, m_nEntryCount, nBase, nRange);
        }
        return;
    }
}

// Dead code: not in the PC executable
void CERFFile::ExportFiles(const CExoString& sDirectory, void* hSignature,
                           int (*pfnProgress)(int, int, int, int), int nBase,
                           int nRange)
{
    CExoString sPath;
    CExoLinkedListNode* pKeyPos = m_lstKeyList.GetHeadPos();
    CExoLinkedListNode* pResPos = m_lstResList.GetHeadPos();

    for (unsigned long i = 0; i < m_nEntryCount; i++)
    {
        CERFKey* pKey = m_lstKeyList.GetAtPos(pKeyPos);
        CERFRes* pRes = m_lstResList.GetAtPos(pResPos);
        sPath = sDirectory + pKey->m_sName;
        CExoFile* pOut = new CExoFile(sPath, pKey->m_nType, "wb");
        pOut->Write(pRes->m_pData, pRes->m_nSize, 1);
        pOut->Flush();

        if (pfnProgress != NULL)
        {
            pfnProgress(i, m_nEntryCount, nBase, nRange);
        }

        delete pOut;
        m_lstKeyList.GetNext(pKeyPos);
        m_lstResList.GetNext(pResPos);
    }
}
// PC 0x005DD970  Xbox 0x0014A670
inline CERFKey::~CERFKey()
{
    if (NWERFFILE_DEBUG)
    {
        CExoFile* pFile = NULL;
        Write(*pFile);
    }
    m_nID = 0;
    m_nType = -1;
    memset(m_sName, 0, 16);
}
// Dead code: not in the PC executable
BOOL CERFKey::Reset()
{
    m_nID = 0;
    m_nType = -1;
    memset(m_sName, 0, 16);
    return TRUE;
}
// PC 0x005DD990  Xbox 0x0014A690
inline CERFRes::~CERFRes()
{
    if (NWERFFILE_DEBUG)
    {
        CERFString* pString = NULL;
        delete pString;
    }

    if (m_pData != NULL)
    {
        delete m_pData;
        m_pData = NULL;
    }

    m_nOffset = 0;
    m_nSize = 0;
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
// PC 0x005DD9C0  Xbox 0x0014A740
CERFFile::CERFFile()
{
    memset(this, 0, 160);
    m_pOutFile = NULL;
    m_nEntries = 0;
    m_nCurEntry = 0;
}
// PC 0x005DDA50  Xbox 0x0014A7D0
BOOL CERFFile::SetNumEntries(unsigned long nEntries)
{
    TraceSetNumEntries();
    CERFKey key;
    unsigned long nFiller;

    if (m_pOutFile != NULL)
    {
        m_nEntries = nEntries;
        m_nCurEntry = 0;
        m_pOutFile->Seek(16, 0);
        m_pOutFile->Write(&nEntries, 4, 1);
        m_pOutFile->Seek(m_nKeyOffset, 0);

        for (unsigned long i = 0; i < nEntries; i++)
        {
            m_pOutFile->Write(&key, 24, 1);
        }

        m_nResOffset = m_pOutFile->GetOffset();
        m_pOutFile->Seek(28, 0);
        m_pOutFile->Write(&m_nResOffset, 4, 1);
        m_pOutFile->SeekEnd();
        nFiller = ERF_RESOURCE_PLACEHOLDER;

        for (unsigned long j = 0; j < nEntries; j++)
        {
            m_pOutFile->Write(&nFiller, 4, 1);
            m_pOutFile->Write(&nFiller, 4, 1);
        }

        return TRUE;
    }

    return FALSE;
}
// PC 0x005DDBC0  Xbox 0x0014A940
BOOL CERFFile::WriteResource(const CExoString& sFileName, void* hSignature)
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFFile::WriteResource() set entries %d\n", SetNumEntries(m_nEntries));
    }
    if (m_nCurEntry < m_nEntries && m_pOutFile != NULL)
    {
        CERFKey key;
        CERFRes res;
        CExoFile* pIn;
        pIn = new CExoFile(sFileName, RESTYPE_INVALID, "rb");

        int nColon = sFileName.Find(":");
        CExoString sName =
            sFileName.Right(sFileName.GetLength() - nColon - 1);
        int nDot = sName.Find(".");
        CExoString sExtension = sName.Right(sName.GetLength() - nDot - 1);
        sName = sName.Left(nDot);

        unsigned long nType = g_pExoBase->GetResTypeFromExtension(sExtension);
        key.SetName(sName);
        key.m_nID = m_nCurEntry;
        key.m_nType = nType;

#ifdef _XBOX

        int nSize = pIn->GetSize();
        int nRemaining = nSize;
        CAppManager* pApp = g_pAppManager;

        if (g_pAppManager->m_pLargeTempBuffer == NULL)
        {
            g_pAppManager->AllocLargeTempBuffer();
        }

        void* pTemp = pApp->m_pLargeTempBuffer;
        unsigned long nOffset = m_pOutFile->GetOffset();

        while (nRemaining > 0)
        {
            int nChunk = nRemaining > 0x3FFFF ? 0x3FFFF : nRemaining;

            pIn->Read(pTemp, 1, nChunk);
            if (hSignature != INVALID_HANDLE_VALUE)
            {
                XCalculateSignatureUpdate((HANDLE)hSignature,
                                          (unsigned char*)pTemp, nChunk);
            }
            m_pOutFile->Write(pTemp, nChunk, 1);
            nRemaining -= nChunk;
        }
#else
        unsigned long nSize = pIn->GetSize();
        void* pData = new char[nSize + 1];
        unsigned long nOffset = m_pOutFile->GetOffset();
        pIn->Read(pData, nSize, 1);
        m_pOutFile->Write(pData, nSize, 1);
#endif
        m_pOutFile->Seek(m_nResOffset + m_nCurEntry * 8, 0);
        m_pOutFile->Write(&nOffset, 4, 1);
        m_pOutFile->Write(&nSize, 4, 1);
        m_pOutFile->SeekEnd();

        delete pIn;

        m_pOutFile->Seek(m_nKeyOffset + m_nCurEntry * 24, 0);
        key.Write(*m_pOutFile);
        m_pOutFile->SeekEnd();
        m_nCurEntry++;
        return TRUE;
    }

    return FALSE;
}
// PC 0x005DCE30  Xbox 0x00149CF0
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
        int nColon = sFileName.Find(":");
        sName = sFileName.Right(sFileName.GetLength() - nColon - 1);
        int nDot = sName.Find(".");
        sExtension = sName.Right(sName.GetLength() - nDot - 1);
        sName = sName.Left(nDot);

        unsigned short nResType =
            g_pExoBase->GetResTypeFromExtension(sExtension);
        pKey->SetName(sName);
        pKey->m_nID = m_nEntryCount;
        pKey->m_nType = nResType;

        pRes->m_nSize = pFile->GetSize();
        pRes->m_pData = new unsigned char[pRes->m_nSize];
        pFile->Read(pRes->m_pData, 1, pRes->m_nSize);

        m_lstKeyList.AddTail(pKey);
        m_lstResList.AddTail(pRes);
        m_nEntryCount++;
        delete pFile;
        return TRUE;
    }

    return FALSE;
}
// Dead code: not in the PC executable
BOOL CERFFile::AddResource(char* sResRef, RESTYPE nResType, CRes* pRes)
{
    CERFKey* pKey = new CERFKey;
    CERFRes* pERFRes = new CERFRes;

    memcpy(pKey->m_sName, sResRef, 16);
    pKey->m_nID = m_nEntryCount;
    pKey->m_nType = nResType;

    pERFRes->m_nSize = pRes->GetSize();
    pERFRes->m_pData = new unsigned char[pERFRes->m_nSize];
    memcpy(pERFRes->m_pData, pRes->GetData(), pERFRes->m_nSize);

    m_lstKeyList.AddTail(pKey);
    m_lstResList.AddTail(pERFRes);
    m_nEntryCount++;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL CERFFile::RemoveResource(CExoString& sResRef, unsigned short nResType)
{
    BOOL bRemoved = FALSE;
    CExoLinkedListNode* pPos = m_lstKeyList.GetHeadPos();

    while (pPos != NULL)
    {
        CERFKey* pKey = m_lstKeyList.GetAtPos(pPos);

        if (pKey->m_nType == nResType &&
            CExoString(pKey->m_sName) == sResRef)
        {
            CERFRes* pRes = m_lstResList.GetAtPos(pPos);
            delete pKey;
            delete pRes;
            m_lstKeyList.Remove(pPos);
            m_lstResList.Remove(pPos);
            m_nEntryCount--;
            bRemoved = TRUE;
            break;
        }

        m_lstResList.GetNext(pPos);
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
    m_lstStringList.AddTail(pNewString);
    return TRUE;
}
// PC 0x005DCE50  Xbox 0x00149D10
#ifdef _XBOX

BOOL CERFFile::Read(const CExoString& sFileName, void* pSignature)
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
// Dead code: not in the PC executable
BOOL CERFFile::ReadData(const CExoString& sFileName)
{
    m_sFileName = sFileName;
    CExoFile file(sFileName, 2057, "rb");

    if (file.FileOpened())
    {
        CExoLinkedListNode* pPos = m_lstResList.GetHeadPos();

        while (pPos != NULL)
        {
            CERFRes* pRes = m_lstResList.GetAtPos(pPos);
            pRes->m_pData = new unsigned char[pRes->m_nSize];
            file.Seek(pRes->m_nOffset, 0);
            file.Read(pRes->m_pData, pRes->m_nSize, 1);
            m_lstResList.GetNext(pPos);
        }
    }

    return TRUE;
}

// Dead code: not in the PC executable
BOOL CERFRes::ReadData(CExoFile& file)
{
    m_pData = new unsigned char[m_nSize];
    file.Seek(m_nOffset, 0);
    file.Read(m_pData, m_nSize, 1);
    return TRUE;
}

// PC 0x005DCFC0  Xbox 0x00149EB0
BOOL CERFFile::Create(CExoString& sFileName)
{
    m_pOutFile = new CExoFile(sFileName, RESTYPE_SAV, "wb");
    return m_pOutFile->FileOpened() != FALSE;
}
// PC 0x005DD080  Xbox 0x00149F70
BOOL CERFFile::WriteHeader()
{
    if (m_pOutFile != NULL)
    {
        time_t tTime = time(NULL);
        struct tm* pTime = localtime(&tTime);

#ifndef _XBOX
        if (pTime != NULL)
#endif
        {
            m_nBuildYear = pTime->tm_year;
            m_nBuildDay = pTime->tm_yday;
        }

        m_pOutFile->Write(this, 160, 1);
        return TRUE;
    }

    return FALSE;
}
// PC 0x005DD0E0  Xbox 0x00149FD0
BOOL CERFFile::Finish()
{
    m_pOutFile->Flush();
    delete m_pOutFile;
    m_pOutFile = NULL;
    return TRUE;
}
// Dead code: not in the PC executable
BOOL CERFFile::Write(CExoString& sFileName)
{
    BOOL bResult = FALSE;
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

        CExoLinkedListNode* pPos = m_lstStringList.GetHeadPos();

        while (pPos != NULL)
        {
            m_lstStringList.GetAtPos(pPos)->Write(file);
            m_lstStringList.GetNext(pPos);
        }

        pPos = m_lstKeyList.GetHeadPos();

        while (pPos != NULL)
        {
            m_lstKeyList.GetAtPos(pPos)->Write(file);
            m_lstKeyList.GetNext(pPos);
        }

        unsigned long nValue = ERF_RESOURCE_FILLER;

        for (unsigned long i = 0; i < m_lstResList.Count(); i++)
        {
            file.Write(&nValue, 4, 1);
            file.Write(&nValue, 4, 1);
        }

        pPos = m_lstResList.GetHeadPos();
        nValue = 0;

        while (pPos != NULL)
        {
            m_lstResList.GetAtPos(pPos)->Write(file,
                                               m_nOffsetToResourceList +
                                                     nValue);
            m_lstResList.GetNext(pPos);
            nValue += 8;
        }

        bResult = TRUE;
    }

    return bResult;
}
// Dead code: not in the PC executable
void CERFFile::RecalculateOffsets()
{
    m_nEntryCount = m_lstKeyList.Count();
    m_nLanguageCount = m_lstStringList.Count();

    unsigned long nSize = 0;
    CExoLinkedListNode* pPos = m_lstStringList.GetHeadPos();

    while (pPos != NULL)
    {
        nSize += m_lstStringList.GetAtPos(pPos)->m_nSize + 8;
        m_lstStringList.GetNext(pPos);
    }

    m_nLocStringSize = nSize;
    m_nOffsetToLocStrings = 160;
    m_nOffsetToKeyList = m_nOffsetToLocStrings + m_nLocStringSize;
    m_nOffsetToResourceList = m_nOffsetToKeyList + m_lstKeyList.Count() * 24;
}
// Dead code: not in the PC executable
BOOL CERFFile::ReadModuleDescription(const CExoString& sFileName,
                                     RESTYPE nLanguage,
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
        pStrings[i].m_nSize = nLength;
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
BOOL CERFKey::Read(CExoFile& file)
{
    EXOXBOXASSERT(file.FileOpened());
    file.Read(this, 16, 1);
    file.Read(&m_nID, 4, 1);
    file.Read(&m_nType, 2, 1);
    file.Read(&m_nUnused, 2, 1);
    return TRUE;
}
// PC 0x005DD120  Xbox 0x0014A010
BOOL CERFKey::Write(CExoFile& file)
{
    EXOXBOXASSERT(file.FileOpened());
    file.Write(this, 16, 1);
    file.Write(&m_nID, 4, 1);
    file.Write(&m_nType, 2, 1);
    file.Write(&m_nUnused, 2, 1);
    return TRUE;
}
// PC 0x005DD170  Xbox 0x0014A6C0
int CERFRes::CopyToFile(CExoFile* pIn, CExoFile* pOut, void* pBuffer)
{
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
// PC 0x005DDF30  Xbox 0x0014ACD0
BOOL CERFFile::WriteResource(char* sResRef, unsigned short nResType, CRes* pRes,
                             BOOL bIsGFF, void* hSignature)
{
    if (NWERFFILE_DEBUG)
    {
        EXOLOG("CERFFile::WriteResource() set entries %d\n", SetNumEntries(m_nEntries));
    }
    CERFKey key;
    CERFRes res;

    if (m_nCurEntry >= m_nEntries || m_pOutFile == NULL)
    {
        return FALSE;
    }

    CExoString sName(sResRef);
    memset(&key, 0, 16);
    memcpy(&key, sName.CStr(), sName.GetLength());
    key.m_nID = m_nCurEntry;
    key.m_nType = nResType;

    if (bIsGFF)
    {
        unsigned long nOffset = m_pOutFile->GetOffset();
        CResGFF* pGFF = (CResGFF*)pRes;
        pGFF->Pack();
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
        pGFF->WriteGFFData(*m_pOutFile, nSize);
        m_pOutFile->Seek(m_nResOffset + m_nCurEntry * 8, 0);
        m_pOutFile->Write(&nOffset, 4, 1);
        m_pOutFile->Write(&nSize, 4, 1);
    }
    else
    {
        res.m_nSize = pRes->GetSize();
        unsigned char* pData = new unsigned char[pRes->GetSize()];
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
        res.Write(*m_pOutFile, m_nResOffset + m_nCurEntry * 8);
    }

    m_pOutFile->Seek(m_nKeyOffset + m_nCurEntry * 24, 0);
    key.Write(*m_pOutFile);
    m_pOutFile->SeekEnd();
    m_nCurEntry++;
    return TRUE;
}
// PC 0x005DD1E0  Xbox 0x0014A070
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
    m_nSize = 0;
    return TRUE;
}
// Dead code: not in the PC executable
CExoString CERFString::GetText()
{
    return CExoString(m_pText, m_nSize);
}
// PC 0x005DD240  Xbox 0x0014A0D0
int CERFString::SetText(CExoString& sText)
{
    if (m_pText != NULL)
    {
        delete m_pText;
    }

    m_nSize = sText.GetLength();
#ifdef _XBOX
    m_pText = new char[m_nSize + 1];
    EXOXBOXASSERT(m_pText);
    int nLength = m_nSize;
#else
    char* pText = new char[m_nSize + 1];
    int nLength = m_nSize;
    m_pText = pText;
#endif
    memcpy(m_pText, sText.CStr(), nLength);
    m_pText[m_nSize] = 0;
    return nLength;
}
// PC 0x005DD2B0  Xbox 0x0014A140
BOOL CERFString::Read(CExoFile& file)
{
    CExoString sText;

    file.Read(this, 4, 1);
    file.Read(&m_nSize, 4, 1);
    file.Read(sText, m_nSize);
    SetText(sText);
    return TRUE;
}

static inline void TraceSetNumEntries()
{
    TraceERFFile();
}

static inline void TraceERFFile()
{
}
