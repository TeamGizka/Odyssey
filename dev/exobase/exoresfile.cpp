#include "exobase.h"
#include "exoresman.h"
#include <ctype.h>
#include <malloc.h>
#include <stdio.h>
#include <string.h>

unsigned long CExoKeyTable::m_nCRC32[256];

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
//
//
//
//
//

// PC 0x00660210
CExoKeyTable::CExoKeyTable()
{
    m_nReferenceCount = 0;
    m_bAutoRemove = FALSE;
    m_bLoaded = FALSE;
    m_nPriority = 0;
    m_bBackgroundLoad = FALSE;
    m_bExcludeFromSearches = FALSE;
    m_nTableEntries = 0;
    m_pEntries = NULL;
    m_nSearchs = 0;
    m_nWorstSearch = 0xFFFFFFFF;
    m_nTableType = 0;
    m_sName = "";
    m_nNumPackedFiles = 0;
    m_pExoPackedFile = NULL;

    for (unsigned long i = 0; i <= 0xFF; i++)
    {
        unsigned long nValue = i;
        for (int j = 8; j != 0; j--)
        {
            if (nValue & 1)
            {
                nValue = (nValue >> 1) ^ 0xEDB88320;
            }
            else
            {
                nValue >>= 1;
            }
        }
        m_nCRC32[i] = nValue;
    }
}

// PC 0x006602D0
CExoKeyTable::~CExoKeyTable()
{
    if (m_pExoPackedFile != NULL)
    {
        for (unsigned int i = 0; i < m_nNumPackedFiles; i++)
        {
            if (m_pExoPackedFile[i] != NULL)
            {
                m_pExoPackedFile[i]->UnloadHeader();
                delete m_pExoPackedFile[i];
            }
        }
        delete[] m_pExoPackedFile;
    }

    if (m_pEntries != NULL)
    {
        delete[] m_pEntries;
    }

    m_bExcludeFromSearches = TRUE;
    m_bLoaded = FALSE;
    m_nTableEntries = 0;
    m_pEntries = NULL;
    m_nSearchs = 0;
    m_nWorstSearch = 0xFFFFFFFF;
    m_nTableType = 0;
    m_sName = "";
    m_nNumPackedFiles = 0;
    m_pExoPackedFile = NULL;
}

// PC 0x00661D90
BOOL CExoKeyTable::AddDirectoryContents(BOOL bPopulateTable)
{
    CExoString sFile;
    CExoArrayList<CExoString> lstFiles;
    CResRef cResRef;

    g_pExoBase->GetDirectoryList(&lstFiles, m_sName, RESTYPE_INVALID, FALSE, 0);

    int nFiles = lstFiles.GetSize();

    EXOASSERTMSG(m_pEntries == NULL, "CExoKeyTable::AddDirectoryContents: Table already allocated!!");

    if (nFiles > 256)
    {
        m_nTableEntries = (unsigned long)(nFiles * 1.1f);
    }
    else
    {
        m_nTableEntries = (unsigned long)(nFiles * 1.5f);
    }

    if (m_nTableEntries != 0 && m_nTableEntries == (m_nTableEntries >> 1) * 2)
    {
        m_nTableEntries++;
    }

    m_pEntries = AllocateTable(m_nTableEntries);

    if (m_pEntries == NULL)
    {
        return FALSE;
    }

    for (int i = 0; i < nFiles; i++)
    {
        sFile = lstFiles[i];

        RESTYPE nType = g_pExoResMan->GetResTypeFromFile(sFile);

        if (nType != RESTYPE_INVALID)
        {
            g_pExoResMan->GetResRefFromFile(cResRef, sFile);

            if (cResRef != "")
            {
                unsigned long nResID = (m_nTableID | 0xFFFFFC00) << 20;
                AddKey(cResRef, nType, nResID, bPopulateTable);
            }
        }
    }

    return TRUE;
}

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

// PC 0x00662010
BOOL CExoKeyTable::AddEncapsulatedContents(BOOL bPopulateTable)
{
    CExoString sFile;
    CExoString sResRef;
    CExoEncapsulatedFileHeader cHeader;
    CResRef cResRef;

    EXOWARNING(g_pExoBase != NULL, NULL);

    CExoFile* pFile = new CExoFile(m_sName, RESTYPE_MOD, CExoFile::ACCESSMODE_READ, TRUE, FALSE);

    if (pFile == NULL)
    {
        m_bLoaded = FALSE;
        return FALSE;
    }

    if (!pFile->FileOpened())
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    unsigned int nAmountRead = pFile->Read(&cHeader, sizeof(CExoEncapsulatedFileHeader), 1);

    if (nAmountRead != sizeof(CExoEncapsulatedFileHeader))
    {
        //
        //
        //
        //
        //
        //
        //
        //
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::AddEncapsulatedContents(): Failed to read in entire header.");
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    if (cHeader.nFileType != ' DOM')
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }
    if (cHeader.nVersion != '0.1V')
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }
    if (cHeader.nEntryCount <= 0)
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    if (cHeader.nEntryCount > 256)
    {
        m_nTableEntries = (unsigned long)(cHeader.nEntryCount * 1.1f);
    }
    else
    {
        m_nTableEntries = (unsigned long)(cHeader.nEntryCount * 1.5f);
    }
            if (m_nTableEntries != 0 && m_nTableEntries == (m_nTableEntries >> 1) * 2)
    {
        m_nTableEntries++;
    }

    m_pEntries = AllocateTable(m_nTableEntries);

    if (m_pEntries == NULL)
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    pFile->Seek((int)cHeader.nKeyListOffset, FILE_BEGIN);

    CExoEncapsulatedFileKey* pKeyList = new CExoEncapsulatedFileKey[cHeader.nEntryCount];

    nAmountRead = pFile->Read(pKeyList, sizeof(CExoEncapsulatedFileKey), cHeader.nEntryCount);

    if (nAmountRead != sizeof(CExoEncapsulatedFileKey) * cHeader.nEntryCount && nAmountRead != sizeof(CExoEncapsulatedFileKey))
    {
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::AddEncapsulatedContents(): Failed to read in Key List entry.");
    }

    for (unsigned long i = 0; i < cHeader.nEntryCount; i++)
    {
        cResRef = pKeyList[i].szResRef;
        pKeyList[i].nResId = (pKeyList[i].nResId & 0x000FFFFF) |
                             (((m_nTableID & 0x3FF) | 0xFFFFF800) << 20);
        AddKey(cResRef, pKeyList[i].nResType, pKeyList[i].nResId, bPopulateTable);
    }

    delete pFile;
    delete[] pKeyList;

    m_nNumPackedFiles = 1;
    m_pExoPackedFile = new CExoPackedFile*[1];

    if (m_pExoPackedFile == NULL)
    {
        return FALSE;
    }

    m_pExoPackedFile[0] = new CExoEncapsulatedFile;

    if (m_pExoPackedFile[0] == NULL)
    {
        delete[] m_pExoPackedFile;
        m_pExoPackedFile = NULL;
        return FALSE;
    }

    m_pExoPackedFile[0]->m_sFileName = m_sName;

    if (!m_pExoPackedFile[0]->LoadHeader())
    {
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::AddEncapsulatedContents(): Failed to load header info");
    }

    return TRUE;
}

// PC 0x006603B0
BOOL CExoKeyTable::IsBackgroundLoadComplete()
{
    return m_pExoPackedFile[0] != NULL &&
           ((CExoResourceImageFile*)m_pExoPackedFile[0])->IsBackgroundLoadComplete();
}

// PC 0x00662450
BOOL CExoKeyTable::FinishResourceImageContents(BOOL bPopulateTable)
{
    CResRef cResRef;

    ((CExoResourceImageFile*)m_pExoPackedFile[0])->CompleteBackgroundLoad();

    m_bBackgroundLoad = FALSE;

    CExoResourceImageFile* pImageFile = (CExoResourceImageFile*)m_pExoPackedFile[0];
    CExoResourceImageFileHeader* pHeader = (CExoResourceImageFileHeader*)pImageFile->m_pImageFile;

    if (pHeader == NULL || pHeader->m_nEntryCount <= 0)
    {
        m_bLoaded = FALSE;
        delete m_pExoPackedFile[0];
        delete[] m_pExoPackedFile;
        m_pExoPackedFile = NULL;
        m_nNumPackedFiles = 0;
        return FALSE;
    }

    if (pHeader->m_nEntryCount > 256)
    {
        m_nTableEntries = (unsigned long)(pHeader->m_nEntryCount * 1.1f);
    }
    else
    {
        m_nTableEntries = (unsigned long)(pHeader->m_nEntryCount * 1.5f);
    }
            if (m_nTableEntries != 0 && m_nTableEntries == (m_nTableEntries >> 1) * 2)
    {
        m_nTableEntries++;
    }

    m_pEntries = AllocateTable(m_nTableEntries);

    if (m_pEntries == NULL)
    {
        m_bLoaded = FALSE;
        if (m_pExoPackedFile[0] != NULL)
        {
            delete m_pExoPackedFile[0];
        }
        delete[] m_pExoPackedFile;
        m_nTableEntries = 0;
        m_pExoPackedFile = NULL;
        m_nNumPackedFiles = 0;
        return FALSE;
    }

    m_bLoaded = TRUE;

    for (unsigned int i = 0; i < pHeader->m_nEntryCount; i++)
    {
        CExoResourceImageFileEntry cEntry =
            ((CExoResourceImageFile*)m_pExoPackedFile[0])->GetKeyListEntry(i);

        cResRef = (unsigned char*)cEntry.m_szResRef;
        cEntry.m_nId = (cEntry.m_nId & 0x000FFFFF) | (((m_nTableID & 0x3FF) | 0x400) << 20);
        AddKey(cResRef, cEntry.m_nType, cEntry.m_nId, bPopulateTable);
    }

    return TRUE;
}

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

// PC 0x00662640
BOOL CExoKeyTable::AddResourceImageContents(BOOL bPopulateTable, BOOL bAutoRemove,
                                            BOOL bDetectChanges)
{
    EXOWARNING(g_pExoBase != NULL, NULL);

    m_nNumPackedFiles = 1;
    m_pExoPackedFile = new CExoPackedFile*[1];

    if (m_pExoPackedFile == NULL)
    {
        return FALSE;
    }

    m_pExoPackedFile[0] = new CExoResourceImageFile;

    if (m_pExoPackedFile[0] == NULL)
    {
        delete[] m_pExoPackedFile;
        m_pExoPackedFile = NULL;
        return FALSE;
    }

    m_pExoPackedFile[0]->m_sFileName = m_sName;
    m_bAutoRemove = bAutoRemove;
    m_nReferenceCount++;

    if (m_bBackgroundLoad)
    {
        return ((CExoResourceImageFile*)m_pExoPackedFile[0])->OpenFileBackgroundLoad(FALSE);
    }

    m_pExoPackedFile[0]->OpenFile();

    return FinishResourceImageContents(bPopulateTable);
}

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

// PC 0x00661530
CKeyTableEntry* CExoKeyTable::AddKey(const CResRef& cNewResRef, RESTYPE nType,
                                     unsigned long nNewResID, BOOL bPopulateEntry)
{
    int nCollisions = 0;
    CKeyTableEntry* pKeyEntry = NULL;
    CExoKeyTable* pKeyTable = NULL;
    BOOL bFound = FALSE;
    BOOL bWrapped;
    unsigned long i;

    do
    {
        bWrapped = FALSE;
        unsigned long nHash = Hash(cNewResRef, nType);
        i = nHash;

        if (cNewResRef == "")
        {
            return NULL;
        }

        while (!bFound && !bWrapped)
        {
            if (m_pEntries[i].m_resRef == "" ||
                (m_pEntries[i].m_resRef == cNewResRef && m_pEntries[i].m_nType == nType))
            {
                if (m_pEntries[i].m_nResId != 0xFFFFFFFF && m_pEntries[i].m_resRef != "")
                {
                    char szMessage[100] = "CExoKeyTable::AddKey: Duplicate Resource ";
                    char szResRef[17];
                    m_pEntries[i].m_resRef.CopyToString(szResRef);
                    strcat(szMessage, szResRef);
                    strcat(szMessage, " - Ignoring Duplicate In ");
                    strcat(szMessage, m_sName.CStr());
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, szMessage);
                    return NULL;
                }
                unsigned int nTableID = m_nTableID & CExoKeyTable::TABLE_ID_MASK;
                m_pEntries[i].m_nResId = nNewResID;
                m_pEntries[i].m_nResId = (m_pEntries[i].m_nResId & 0xFFF03FFF) | (nTableID << CRes::RESID_TABLE_SHIFT);
                m_pEntries[i].m_resRef = cNewResRef;
                m_pEntries[i].m_nType = nType;

                if (bPopulateEntry)
                {
                    m_bExcludeFromSearches = TRUE;
                    g_pExoResMan->GetKeyEntry(m_pEntries[i].m_resRef, m_pEntries[i].m_nType,
                                              &pKeyTable, &pKeyEntry);

                    if (pKeyEntry != NULL && pKeyEntry->m_pRes != NULL &&
                        pKeyTable->m_nTableID != m_nTableID)
                    {
                        if (pKeyEntry->m_pRes->m_nDemands > 0)
                        {
                            pKeyEntry->m_pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
                        }
                        else
                        {
                            pKeyEntry->m_pRes->Dump(FALSE);
                        }

                        m_pEntries[i].m_pRes = pKeyEntry->m_pRes;
                        pKeyEntry->m_pRes = NULL;
                        m_pEntries[i].m_pRes->m_pKeyEntry = &m_pEntries[i];
                    }

                    m_bExcludeFromSearches = FALSE;
                }

                m_nSearchs++;
                bFound = TRUE;
            }
            else
            {
                m_nSearchs++;
                nCollisions++;
                i++;

                if (i >= m_nTableEntries)
                {
                    i = 0;
                }

                if (i == nHash)
                {
                    bWrapped = TRUE;
                }
            }
        }
    } while (bWrapped == TRUE);

    if (bFound)
    {
        return &m_pEntries[i];
    }

    return NULL;
}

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
//
//
//
//
//

// PC 0x00662760
BOOL CExoKeyTable::AddKeyTableContents(BOOL bPopulateTable)
{
    CExoString sDrive;
    CExoString sFileName;
    CExoKeyFileHeader cHeader;
    CResRef cResRef;

    EXOWARNING(g_pExoBase != NULL, NULL);

    CExoFile* pFile = new CExoFile(m_sName, RESTYPE_KEY, CExoFile::ACCESSMODE_READ, TRUE, FALSE);

    if (pFile == NULL)
    {
        m_bLoaded = FALSE;
        return FALSE;
    }

    if (!pFile->FileOpened())
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    if (pFile->Read(&cHeader, sizeof(CExoKeyFileHeader), 1) != sizeof(CExoKeyFileHeader))
    {
        //
        //
        //
        //
        //
        //
        //
        //
        //
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::AddKeyTableContents(): Failed to read in entire header.");
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    if (cHeader.nFileType != ' YEK')
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }
    if (cHeader.nVersion != '  1V')
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }
    if (cHeader.nBifCount <= 0 && cHeader.nKeyCount <= 0)
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    if (cHeader.nKeyCount > 256)
    {
        m_nTableEntries = (unsigned long)(cHeader.nKeyCount * 1.1f);
    }
    else
    {
        m_nTableEntries = (unsigned long)(cHeader.nKeyCount * 1.5f);
    }

    if (m_nTableEntries != 0 && m_nTableEntries == (m_nTableEntries >> 1) * 2)
    {
        m_nTableEntries++;
    }

    m_pEntries = AllocateTable(m_nTableEntries);

    if (m_pEntries == NULL)
    {
        m_bLoaded = FALSE;
        delete pFile;
        return FALSE;
    }

    unsigned long nFileTableSize = cHeader.nKeyTableOffset - cHeader.nBifTableOffset;
    char* pFileTable = new char[nFileTableSize];

    if (pFileTable == NULL)
    {
        m_bLoaded = FALSE;
        delete[] m_pEntries;
        m_pEntries = NULL;
        delete pFile;
        return FALSE;
    }

    pFile->Seek((int)cHeader.nBifTableOffset, FILE_BEGIN);

    if (pFile->Read(pFileTable, nFileTableSize, 1) != nFileTableSize)
    {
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::AddKeyTableContents(): Failed to read in Resource List.");
    }
    int nColon = m_sName.Find(":");

    if (nColon <= 0)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::AddKeyTableContents() Filename does not contain an alias.");
        delete[] m_pEntries;
        m_pEntries = NULL;
        delete[] pFileTable;
        delete pFile;
        m_bLoaded = FALSE;
        return FALSE;
    }

    sDrive = m_sName.SubString(0, nColon);

    m_nNumPackedFiles = cHeader.nBifCount;
    m_pExoPackedFile = new CExoPackedFile*[cHeader.nBifCount];

    if (m_pExoPackedFile == NULL)
    {
        m_nNumPackedFiles = 0;
        m_pExoPackedFile = NULL;
        delete[] m_pEntries;
        m_pEntries = NULL;
        delete[] pFileTable;
        delete pFile;
        m_bLoaded = FALSE;
        return FALSE;
    }

    int nFile;
    BOOL bFailed = FALSE;
    for (nFile = 0; nFile < (int)cHeader.nBifCount; nFile++)
    {
        CExoKeyFileBifEntry* pBifEntry =
            (CExoKeyFileBifEntry*)(pFileTable + nFile * sizeof(CExoKeyFileBifEntry));

        m_pExoPackedFile[nFile] = new CExoResFile;

        if (m_pExoPackedFile[nFile] == NULL)
        {
            nFile--;
            bFailed = TRUE;
            break;
        }

        m_pExoPackedFile[nFile]->m_wDrives = pBifEntry->nDrives;
        m_pExoPackedFile[nFile]->m_nFileSize = pBifEntry->nFileSize;
        pBifEntry->nNameOffset -= cHeader.nBifTableOffset;
        sFileName = pFileTable + pBifEntry->nNameOffset;

        int nDot = sFileName.Find(".");

        if (nDot < 0)
        {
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
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::AddKeyTableContents() No filename extension.");
            bFailed = TRUE;
            break;
        }

        m_pExoPackedFile[nFile]->m_sFileName = sDrive + ":" + sFileName.SubString(0, nDot);
        m_pExoPackedFile[nFile]->LoadHeader();
    }

    if (bFailed)
    {
        for (; nFile >= 0; nFile--)
        {
            if (m_pExoPackedFile[nFile] != NULL)
            {
                delete m_pExoPackedFile[nFile];
            }
        }

        delete[] m_pExoPackedFile;
        m_nNumPackedFiles = 0;
        m_pExoPackedFile = NULL;
        delete[] m_pEntries;
        m_pEntries = NULL;
        delete[] pFileTable;
        delete pFile;
        m_bLoaded = FALSE;
        return FALSE;
    }

    unsigned char* pKeyEntryReadBuffer =
        (unsigned char*)malloc(KEYFILE_KEYENTRY_SIZE * cHeader.nKeyCount);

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
    EXOASSERTMSG(pKeyEntryReadBuffer != NULL, "CExoKeyTable::AddKeyTableContents : pKeyEntryReadBuffer malloc error\n");

    pFile->Seek((int)cHeader.nKeyTableOffset, FILE_BEGIN);

    unsigned int nKeysRead = pFile->Read(pKeyEntryReadBuffer, KEYFILE_KEYENTRY_SIZE, cHeader.nKeyCount);

    //
    //
    //
    //
    EXOASSERTMSG(nKeysRead / KEYFILE_KEYENTRY_SIZE == cHeader.nKeyCount, "CExoKeyTable::AddKeyTableContents : nKeysRead != header.nKeys\n");

    unsigned char* pKeyEntry = pKeyEntryReadBuffer;
    CExoKeyFileKeyEntry cKeyEntry;

    for (unsigned long i = 0; i < cHeader.nKeyCount; i++)
    {
        memcpy(cKeyEntry.szResRef, pKeyEntry, sizeof(cKeyEntry.szResRef));
        pKeyEntry += sizeof(cKeyEntry.szResRef);
        memcpy(&cKeyEntry.nType, pKeyEntry, sizeof(cKeyEntry.nType));
        pKeyEntry += sizeof(cKeyEntry.nType);
        memcpy(&cKeyEntry.nId, pKeyEntry, sizeof(cKeyEntry.nId));
        pKeyEntry += sizeof(cKeyEntry.nId);

        cResRef = cKeyEntry.szResRef;
        AddKey(cResRef, cKeyEntry.nType, cKeyEntry.nId, bPopulateTable);
    }

    free(pKeyEntryReadBuffer);
    delete pFile;
    delete[] pFileTable;

    return TRUE;
}

// PC 0x00661820
CKeyTableEntry* CExoKeyTable::AllocateTable(unsigned long nTableEntries)
{
    if (nTableEntries == 0)
    {
        return NULL;
    } CKeyTableEntry* pTable = new CKeyTableEntry[nTableEntries];

    for (unsigned long i = 0; i < nTableEntries; i++)
    {
        CKeyTableEntry* pEntry = &pTable[i];

        if (pEntry != NULL)
        {
            pEntry->m_resRef = "";
            pEntry->m_pRes = NULL;
            pEntry->m_nResId = 0xFFFFFFFF;
            pEntry->m_nRefCount = 0;
            pEntry->m_nType = RESTYPE_INVALID;
        }
    }

    return pTable;
}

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

// PC 0x00662F20
BOOL CExoKeyTable::BuildNewTable(unsigned long nTableType, const CExoString& sName,
                                 unsigned long nTableID, BOOL bPopulateTable,
                                 BOOL bBackgroundLoad, BOOL bAutoRemove, BOOL bDetectChanges)
{
    if (sName == "")
    {
        return FALSE;
    }

    m_sName = sName;

    if (bBackgroundLoad && m_bBackgroundLoad)
    {
        return TRUE;
    }

    if (m_bBackgroundLoad == TRUE && nTableType == CExoResMan::TABLE_RESOURCE_IMAGE)
    {
        return FinishResourceImageContents(FALSE);
    }

    m_bBackgroundLoad = bBackgroundLoad;

    switch (nTableType)
    {
    case CExoResMan::TABLE_KEY:
        m_nTableID = 0;
        m_nTableType = CExoResMan::TABLE_KEY;
        return AddKeyTableContents(bPopulateTable);
    case CExoResMan::TABLE_DIRECTORY:
        EXOWARNING((nTableID & TABLE_ID_MASK) < 0x400, "CExoKeyTable::BuildNewTable:\nToo many Key tables!!!");
        m_nTableID = nTableID;
        m_nTableType = CExoResMan::TABLE_DIRECTORY;
        return AddDirectoryContents(bPopulateTable);
    case CExoResMan::TABLE_ENCAPSULATED:
        //
        //
        //
        EXOWARNING((nTableID & TABLE_ID_MASK) < 0x400, "CExoKeyTable::BuildNewTable:\nToo many Key tables!!!");
        m_nTableID = nTableID;
        m_nTableType = CExoResMan::TABLE_ENCAPSULATED;
        return AddEncapsulatedContents(bPopulateTable);
    case CExoResMan::TABLE_RESOURCE_IMAGE:
        //
        //
        //
        EXOWARNING((nTableID & TABLE_ID_MASK) < 0x400, "CExoKeyTable::BuildNewTable:\nToo many Key tables!!!");
        m_nTableID = nTableID;
        m_nTableType = CExoResMan::TABLE_RESOURCE_IMAGE;
        return AddResourceImageContents(bPopulateTable, bAutoRemove, bDetectChanges);
    }

    return FALSE;
}

// PC 0x006603D0
void CExoKeyTable::DestroyTable()
{
    CExoKeyTable* pKeyTable = NULL;
    CKeyTableEntry* pKeyEntry = NULL;

    if (m_bBackgroundLoad == TRUE && m_pExoPackedFile[0]->GetFile())
    {
        m_pExoPackedFile[0]->GetFile()->ReadAsyncComplete(TRUE);
        m_pExoPackedFile[0]->CloseFile();
    }

    m_bExcludeFromSearches = TRUE;

    for (unsigned long i = 0; i < m_nTableEntries; i++)
    {
        if (m_pEntries[i].m_pRes != NULL)
        {
            if ((m_pEntries[i].m_nResId & 0xC0000000) != 0x40000000)
            {
                g_pExoResMan->GetKeyEntry(m_pEntries[i].m_resRef, m_pEntries[i].m_nType, &pKeyTable, &pKeyEntry);
            }
            else
            {
                pKeyEntry = NULL;
                pKeyTable = NULL;
            }
            if (pKeyEntry == NULL)
            {
                if (m_pEntries[i].m_pRes->m_nDemands > 0)
                {
                    m_pEntries[i].m_pRes->m_nFlags |= RES_STATUS_ORPHANED;
                }
                else
                {
                    m_pEntries[i].m_pRes->Dump(FALSE);
                    m_pEntries[i].m_pRes->m_pKeyEntry = NULL;
                    m_pEntries[i].m_pRes->m_nResId = 0xFFFFFFFF;
                }
            }
            else
            {
                pKeyEntry->m_pRes = m_pEntries[i].m_pRes;
                pKeyEntry->m_pRes->m_nResId = pKeyEntry->m_nResId;
                m_pEntries[i].m_pRes->m_pKeyEntry = pKeyEntry;
                m_pEntries[i].m_pRes = NULL;

                if (pKeyEntry->m_pRes->m_nDemands > 0)
                {
                    pKeyEntry->m_pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
                }
                else
                {
                    pKeyEntry->m_pRes->Dump(FALSE);
                }
            }
        }
    }
}

//
//
// PC 0x00661900
CKeyTableEntry* CExoKeyTable::FindKey(const CResRef& cResRef, RESTYPE nType)
{
    CKeyTableEntry* pEntry = NULL;
    BOOL bWrapped = FALSE;

    if (cResRef == "")
    {
        return NULL;
    }
    if (m_nTableEntries == 0)
    {
        return NULL;
    }

    unsigned long nHash = Hash(cResRef, nType);
    unsigned long i = nHash;

    while (pEntry == NULL && !bWrapped)
    {
        if (m_pEntries[i].m_resRef == cResRef && m_pEntries[i].m_nType == nType)
        {
            pEntry = &m_pEntries[i];
            break;
        }

        if (m_pEntries[i].m_resRef == "")
        {
            break;
        }

        i++;

        if (i >= m_nTableEntries)
        {
            i = 0;
        }

        if (i == nHash)
        {
            bWrapped = TRUE;
        }
    }

    return pEntry;
}

// Dead code: not in the PC executable
CKeyTableEntry* CExoKeyTable::FindKey(CRes* pRes)
{
    if (pRes != NULL && pRes->m_pKeyEntry != NULL)
    {
        return FindKey(pRes->m_pKeyEntry->m_resRef, pRes->m_pKeyEntry->m_nType);
    }

    return NULL;
}

// Dead code: not in the PC executable
CExoStringList* CExoKeyTable::GetKeysOfType(RESTYPE nType)
{
    if (nType == RESTYPE_INVALID)
    {
        return NULL;
    }

    if (m_nTableEntries == 0)
    {
        return NULL;
    }

    CExoStringList* pList = new CExoStringList(0, 1, 5);

    for (unsigned long i = 0; i < m_nTableEntries; i++)
    {
        if (m_pEntries[i].m_nType == nType)
        {
            char szResRef[17];

            m_pEntries[i].m_resRef.CopyToString(szResRef);
            pList->Add(new CExoString(szResRef));
        }
    }

    if (pList->GetCount() <= 0)
    {
        delete pList;
        pList = NULL;
    }

    return pList;
}

// Dead code: not in the PC executable
CRes* CExoKeyTable::GetRes(const CResRef& cResRef, RESTYPE nType)
{
    CKeyTableEntry* pEntry = FindKey(cResRef, nType);

    if (pEntry != NULL)
    {
        return pEntry->m_pRes;
    }

    return NULL;
}

// Dead code: not in the PC executable
unsigned long CExoKeyTable::GetResID(const CResRef& cResRef, RESTYPE nType)
{
    CKeyTableEntry* pEntry = FindKey(cResRef, nType);

    if (pEntry != NULL)
    {
        return pEntry->m_nResId;
    }

    return 0xFFFFFFFF;
}

// Dead code: not in the PC executable
BOOL CExoKeyTable::GetTableEntry(unsigned long nIndex, CResRef& cResRef, RESTYPE& nType)
{
    if (m_pEntries != NULL && nIndex < m_nTableEntries)
    {
        CKeyTableEntry* pEntry = &m_pEntries[nIndex];

        if (pEntry != NULL)
        {
            cResRef = pEntry->m_resRef;
            nType = pEntry->m_nType;
            return TRUE;
        }
    }

    return FALSE;
}

// PC 0x00660510
BOOL CExoKeyTable::GetTableIndex(unsigned long& nIndex, const CResRef& cResRef,
                                 RESTYPE nType)
{
    if (m_pEntries == NULL)
    {
        return FALSE;
    }

    for (unsigned long i = 0; i < m_nTableEntries; i++)
    {
        if (m_pEntries[i].m_nType == nType && m_pEntries[i].m_resRef == cResRef)
        {
            nIndex = i;
            return TRUE;
        }
    }

    return FALSE;
}

// PC 0x00660580
unsigned long CExoKeyTable::Hash(const CResRef& cResRef, RESTYPE nType)
{
    unsigned long nHash = 0;

    for (unsigned long i = 0; i < RESREF_LENGTH; i++)
    {
        unsigned char nChar = ((const unsigned char*)&cResRef)[i];
        if (nChar == 0)
        {
            break;
        }
        nHash = m_nCRC32[(nHash ^ (nChar + nType)) & 0xFF] ^ (nHash >> 8);
    }

    return nHash % m_nTableEntries;
}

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
//
//
//
//
//
//
//
//

// PC 0x006630C0
void CExoKeyTable::RebuildTable(BOOL bBackgroundLoad, BOOL bAutoRemove)
{
    unsigned long nIndex = 0;
    CKeyTableEntry* pKeyEntry = NULL;
    CExoKeyTable* pKeyTable = NULL;
    CKeyTableEntry* pOldTable = m_pEntries;

    if (pOldTable == NULL)
    {
        if (m_nTableType != 0 && m_sName != "")
        {
            BuildNewTable(m_nTableType, m_sName, m_nTableID, TRUE, bBackgroundLoad, bAutoRemove, TRUE);
        }
        else
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::RebuildTable\nTried to rebuild a non initialized table");
        }

        return;
    }

    {
        unsigned int nOldTableEntries = m_nTableEntries;

        //
        //
        m_nTableEntries = 0;
        m_pEntries = NULL;

        BuildNewTable(m_nTableType, m_sName, m_nTableID, FALSE, FALSE, FALSE, TRUE);

        m_bExcludeFromSearches = TRUE;

        for (unsigned long i = 0; i < nOldTableEntries; i++)
        {
            if (pOldTable[i].m_pRes != NULL)
            {
                if (GetTableIndex(nIndex, pOldTable[i].m_resRef, pOldTable[i].m_nType))
                {
                    m_pEntries[nIndex].m_pRes = pOldTable[i].m_pRes;
                    m_pEntries[nIndex].m_pRes->m_nResId = m_pEntries[nIndex].m_nResId;
                    pOldTable[i].m_pRes = NULL;
                    m_pEntries[nIndex].m_pRes->m_pKeyEntry = &m_pEntries[nIndex];
                }
                else
                {
                    g_pExoResMan->GetKeyEntry(pOldTable[i].m_resRef, pOldTable[i].m_nType,
                                              &pKeyTable, &pKeyEntry);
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

                    if (pKeyEntry == NULL)
                    {
                        if (pOldTable[i].m_pRes->m_nDemands > 0)
                        {
                            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoKeyTable::RebuildTable: Resource still in demand during table deletion");
                            pOldTable[i].m_pRes->m_nFlags |= RES_STATUS_ORPHANED;
                        }
                        else
                        {
                            pOldTable[i].m_pRes->Dump(FALSE);
                            pOldTable[i].m_pRes->m_pKeyEntry = NULL;
                            pOldTable[i].m_pRes->m_nResId = 0xFFFFFFFF;
                        }
                    }
                    else
                    {
                        pKeyEntry->m_pRes = pOldTable[i].m_pRes;
                        pKeyEntry->m_pRes->m_nResId = pKeyEntry->m_nResId;
                        pOldTable[i].m_pRes = NULL;
                        pKeyEntry->m_pRes->m_pKeyEntry = pKeyEntry;

                        if (pKeyEntry->m_pRes->m_nDemands > 0)
                        {
                            pKeyEntry->m_pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
                        }
                        else
                        {
                            pKeyEntry->m_pRes->Dump(FALSE);
                        }
                    }
                }
            }
        }
        delete[] pOldTable;

        for (unsigned long j = 0; j < m_nTableEntries; j++)
        {
            if (m_pEntries[j].m_pRes == NULL)
            {
                g_pExoResMan->GetKeyEntry(m_pEntries[j].m_resRef, m_pEntries[j].m_nType,
                                          &pKeyTable, &pKeyEntry);

                if (pKeyEntry != NULL && pKeyEntry->m_pRes != NULL &&
                    pKeyTable->m_nTableID < m_nTableID)
                {
                    if (pKeyEntry->m_pRes->m_nDemands > 0)
                    {
                        pKeyEntry->m_pRes->m_nFlags |= RES_STATUS_DEMANDED_IN_OLD_TABLE;
                    }
                    else
                    {
                        pKeyEntry->m_pRes->Dump(FALSE);
                    }

                    m_pEntries[j].m_pRes = pKeyEntry->m_pRes;
                    m_pEntries[j].m_pRes->m_nResId = m_pEntries[j].m_nResId;
                    pKeyEntry->m_pRes = NULL;
                    m_pEntries[j].m_pRes->m_pKeyEntry = &m_pEntries[j];
                }
            }
        }

        m_bExcludeFromSearches = FALSE;
    }
}

CExoPackedFile::CExoPackedFile()
{
    m_bLoaded = FALSE;
    m_bHeaderLoaded = FALSE;
}

// PC 0x00660620
CExoPackedFile::~CExoPackedFile()
{
}

// PC 0x00660630
CExoFile* CExoPackedFile::GetFile()
{
    return m_pExoFile;
}

// PC 0x006619F0
CExoResFile::CExoResFile()
{
    Initialize();
}

// PC 0x00661A50
CExoResFile::~CExoResFile()
{
    CloseFile();
}

// PC 0x00660640
void CExoResFile::AddRefCount()
{
    if (m_nRefCount <= 0)
    {
        m_nRefCount = 0;
        OpenFile();
    }

    m_nRefCount++;
}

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

// PC 0x00660660
BOOL CExoResFile::CloseFile()
{
    EXOWARNING(m_nRefCount < 1, "CExoResFile::CloseFile(): Closing a file that is still being referenced.");

    if (m_bLoaded)
    {
        if (m_pExoFile)
        {
            delete m_pExoFile;
            m_pExoFile = NULL;
        }

        m_bLoaded = FALSE;
    }

    return TRUE;
}

// PC 0x006606C0
BOOL CExoResFile::UnloadHeader()
{
    if (m_bHeaderLoaded)
    {
        if (m_pBiffVarResEntry != NULL)
        {
            delete[] m_pBiffVarResEntry;
            m_pBiffVarResEntry = NULL;
        }

        if (m_pBiffHeader != NULL)
        {
            delete m_pBiffHeader;
            m_pBiffHeader = NULL;
        }

        m_bHeaderLoaded = FALSE;
        DeleteRefCount();
    }

    return TRUE;
}

// PC 0x00660B90
void CExoResFile::DeleteRefCount()
{
    if (m_nRefCount <= 1)
    {
        m_nRefCount = 0;
        CloseFile();
    }
    else
    {
        m_nRefCount--;
    }
}

// PC 0x00660710
unsigned long CExoResFile::GetResourceSize(unsigned long nID)
{
    return m_pBiffVarResEntry[nID & 0x3FFF].nSize;
}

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

// PC 0x00660730
BOOL CExoResFile::Initialize()
{
    EXOWARNING(!m_bLoaded, "CExoResFile::Initialize(): A file is already loaded.");

    m_pExoFile = NULL;
    m_wDrives = 0;
    m_nFileSize = 0;
    m_nRefCount = 0;
    m_bLoaded = FALSE;
    m_pBiffHeader = NULL;
    m_pBiffVarResEntry = NULL;

    return TRUE;
}

// PC 0x00660780
BOOL CExoResFile::OpenFile()
{
    if (m_bLoaded)
    {
        return TRUE;
    }

    m_pExoFile = new CExoFile(m_sFileName, RESTYPE_BIF, CExoFile::ACCESSMODE_READ, FALSE, FALSE);

    if (m_pExoFile == NULL)
    {
        return FALSE;
    }

    if (!m_pExoFile->FileOpened())
    {
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    m_bLoaded = TRUE;

    return TRUE;
}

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

// PC 0x00660850
BOOL CExoResFile::LoadHeader()
{
    if (m_bHeaderLoaded)
    {
        return TRUE;
    }

    AddRefCount();

    if (m_pExoFile == NULL)
    {
        m_nRefCount--;
        return FALSE;
    }

    m_nFileSize = m_pExoFile->GetSize();
    m_pBiffHeader = new CExoResFileHeader;

    if (m_pExoFile->Read(m_pBiffHeader, sizeof(CExoResFileHeader), 1) != sizeof(CExoResFileHeader))
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResFile::OpenFile(): Failed to read BIFF header.");
        m_nFileSize = 0;
        delete m_pBiffHeader;
        m_pBiffHeader = NULL;
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    if (*(unsigned int*)m_pBiffHeader->szFileType != 'FFIB' ||
        *(unsigned int*)m_pBiffHeader->szVersion != '  1V')
    {
        m_nFileSize = 0;
        delete m_pBiffHeader;
        m_pBiffHeader = NULL;
        DeleteRefCount();
        return FALSE;
    }

    m_pBiffVarResEntry = NULL;

    if (m_pBiffHeader->nVariableResourceCount != 0)
    {
        m_pBiffVarResEntry = new CExoResFileEntry[m_pBiffHeader->nVariableResourceCount];
    }

    if (m_pBiffVarResEntry == NULL)
    {
        m_nFileSize = 0;
        delete m_pBiffHeader;
        m_pBiffHeader = NULL;
        DeleteRefCount();
        return FALSE;
    }

    m_pExoFile->Seek((int)m_pBiffHeader->nVariableTableOffset, FILE_BEGIN);

    if (m_pExoFile->Read(m_pBiffVarResEntry, sizeof(CExoResFileEntry), m_pBiffHeader->nVariableResourceCount) !=
        sizeof(CExoResFileEntry) * m_pBiffHeader->nVariableResourceCount)
    {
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResFile::OpenFile: Failed to read in entire variable resource table.");
        delete[] m_pBiffVarResEntry;
        m_pBiffVarResEntry = NULL;
        m_nFileSize = 0;
        delete m_pBiffHeader;
        m_pBiffHeader = NULL;
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    m_bHeaderLoaded = TRUE;

    return TRUE;
}

// PC 0x006609F0
unsigned long CExoResFile::ReadResource(unsigned long nID, void* pData, unsigned long nSize,
                                        unsigned long nDataOffset)
{
    if (!m_bLoaded || pData == NULL)
    {
        return 0;
    }

    unsigned int nItemID = nID & 0x3FFF;

    if (nItemID >= m_pBiffHeader->nVariableResourceCount)
    {
        return 0;
    }

    m_pExoFile->Seek(m_pBiffVarResEntry[nItemID].nOffset, FILE_BEGIN);

    if (m_pBiffVarResEntry[nItemID].nSize > nSize)
    {
        return m_pExoFile->Read(pData, nSize, 1);
    }

    return m_pExoFile->Read(pData, m_pBiffVarResEntry[nItemID].nSize, 1);
}

// PC 0x00660A70
void CExoResFile::ReadResourceAsync(unsigned long nID, void* pData, unsigned long nSize,
                                    unsigned long nDataOffset)
{
    if (!m_bLoaded || pData == NULL)
    {
        return;
    }

    unsigned int nItemID = nID & 0x3FFF;

    if (nItemID >= m_pBiffHeader->nVariableResourceCount)
    {
        return;
    }

    m_pExoFile->Seek(m_pBiffVarResEntry[nItemID].nOffset, FILE_BEGIN);

    if (m_pBiffVarResEntry[nItemID].nSize > nSize)
    {
        m_pExoFile->ReadAsync(pData, nSize, 1);
    }
    else
    {
        m_pExoFile->ReadAsync(pData, m_pBiffVarResEntry[nItemID].nSize, 1);
    }
}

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

// PC 0x00661AB0
CExoEncapsulatedFile::CExoEncapsulatedFile()
{
    Initialize();
}

// PC 0x00661B50
CExoEncapsulatedFile::~CExoEncapsulatedFile()
{
    CloseFile();
}

// PC 0x00660640
void CExoEncapsulatedFile::AddRefCount()
{
    if (m_nRefCount <= 0)
    {
        m_nRefCount = 0;
        OpenFile();
    }

    m_nRefCount++;
}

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

// PC 0x00660AE0
BOOL CExoEncapsulatedFile::CloseFile()
{
    EXOWARNING(m_nRefCount < 1, "CExoEncapsulatedFile::CloseFile(): Closing a file that is still being referenced.");

    if (m_bLoaded)
    {
        if (m_pExoFile)
        {
            delete m_pExoFile;
            m_pExoFile = NULL;
        }

        m_bLoaded = FALSE;
    }

    return TRUE;
}

// PC 0x00660B40
BOOL CExoEncapsulatedFile::UnloadHeader()
{
    if (m_bHeaderLoaded)
    {
        if (m_pResListEntry != NULL)
        {
            delete[] m_pResListEntry;
            m_pResListEntry = NULL;
        }

        if (m_pEncapsulatedHeader != NULL)
        {
            delete m_pEncapsulatedHeader;
            m_pEncapsulatedHeader = NULL;
        }

        m_bHeaderLoaded = FALSE;
        DeleteRefCount();
    }

    return TRUE;
}

// PC 0x00660B90
void CExoEncapsulatedFile::DeleteRefCount()
{
    if (m_nRefCount <= 1)
    {
        m_nRefCount = 0;
        CloseFile();
    }
    else
    {
        m_nRefCount--;
    }
}

// PC 0x00660BB0
unsigned long CExoEncapsulatedFile::GetResourceSize(unsigned long nID)
{
    return m_pResListEntry[nID & 0x3FFF].nSize;
}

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

// PC 0x00660BD0
BOOL CExoEncapsulatedFile::Initialize()
{
    EXOWARNING(!m_bLoaded, "CExoResFile::Initialize(): A file is already loaded.");

    m_pExoFile = NULL;
    m_wDrives = 0;
    m_nFileSize = 0;
    m_nRefCount = 0;
    m_bLoaded = FALSE;
    m_pEncapsulatedHeader = NULL;
    m_pResListEntry = NULL;

    return TRUE;
}

// PC 0x00660C20
BOOL CExoEncapsulatedFile::OpenFile()
{
    if (m_bLoaded)
    {
        return TRUE;
    }

    m_pExoFile = new CExoFile(m_sFileName, RESTYPE_MOD, CExoFile::ACCESSMODE_READ, FALSE, FALSE);

    if (m_pExoFile == NULL)
    {
        return FALSE;
    }

    if (!m_pExoFile->FileOpened())
    {
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    m_bLoaded = TRUE;

    return TRUE;
}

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

// PC 0x00660CF0
BOOL CExoEncapsulatedFile::LoadHeader()
{
    CExoString sString;

    if (m_bHeaderLoaded)
    {
        return TRUE;
    }

    AddRefCount();

    if (m_pExoFile == NULL)
    {
        m_nRefCount--;
        return FALSE;
    }

    m_nFileSize = m_pExoFile->GetSize();
    m_pEncapsulatedHeader = new CExoEncapsulatedFileHeader;

    if (m_pEncapsulatedHeader == NULL)
    {
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    unsigned int nAmountRead = m_pExoFile->Read(m_pEncapsulatedHeader, sizeof(CExoEncapsulatedFileHeader), 1);
    if (nAmountRead != sizeof(CExoEncapsulatedFileHeader))
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoEncapsulatedFile::OpenFile(): Failed to read Encapsulated File header.");
        m_nFileSize = 0;
        delete m_pEncapsulatedHeader;
        m_pEncapsulatedHeader = NULL;
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    if (m_pEncapsulatedHeader->nFileType != ' DOM' || m_pEncapsulatedHeader->nVersion != '0.1V')
    {
        m_nFileSize = 0;
        delete m_pEncapsulatedHeader;
        m_pEncapsulatedHeader = NULL;
        DeleteRefCount();
        return FALSE;
    }

    m_pExoFile->Seek((int)m_pEncapsulatedHeader->nLocalizedStringOffset, FILE_BEGIN);

    if (m_pEncapsulatedHeader->nLocalizedStringSize != 0)
    {
        char* pDescription = new char[m_pEncapsulatedHeader->nLocalizedStringSize];

        if (pDescription == NULL)
        {
            m_nFileSize = 0;
            delete m_pEncapsulatedHeader;
            m_pEncapsulatedHeader = NULL;
            DeleteRefCount();
            return FALSE;
        }

        nAmountRead = m_pExoFile->Read(pDescription, 1, m_pEncapsulatedHeader->nLocalizedStringSize);
        if (nAmountRead != m_pEncapsulatedHeader->nLocalizedStringSize)
        {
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
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoEncapsulatedFile::OpenFile(): Failed to read localized string data.");
            delete[] pDescription;
            m_nFileSize = 0;
            delete m_pEncapsulatedHeader;
            m_pEncapsulatedHeader = NULL;
            DeleteRefCount();
            return FALSE;
        }

        char* pString = pDescription;

        for (unsigned long nString = 0; nString < m_pEncapsulatedHeader->nLanguageCount; nString++)
        {
            pString += 4;
            unsigned int nLength = *(unsigned int*)pString;
            pString += 4;
            sString = CExoString(pString, nLength);
            pString += nLength;
        }

        delete[] pDescription;
    }

    m_pResListEntry = new CExoEncapsulatedFileResource[m_pEncapsulatedHeader->nEntryCount];

    if (m_pResListEntry == NULL)
    {
        m_nFileSize = 0;
        delete m_pEncapsulatedHeader;
        m_pEncapsulatedHeader = NULL;
        DeleteRefCount();
        return FALSE;
    }

    m_pExoFile->Seek((int)m_pEncapsulatedHeader->nResourceListOffset, FILE_BEGIN);

    nAmountRead = m_pExoFile->Read(m_pResListEntry, sizeof(CExoEncapsulatedFileResource), m_pEncapsulatedHeader->nEntryCount);
    if (nAmountRead != sizeof(CExoEncapsulatedFileResource) * m_pEncapsulatedHeader->nEntryCount)
    {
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
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoEncapsulatedFile::OpenFile: Failed to read in entire resource list.");
        delete[] m_pResListEntry;
        m_pResListEntry = NULL;
        m_nFileSize = 0;
        delete m_pEncapsulatedHeader;
        m_pEncapsulatedHeader = NULL;
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    m_bHeaderLoaded = TRUE;

    return TRUE;
}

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

// PC 0x00661000
unsigned long CExoEncapsulatedFile::ReadResource(unsigned long nID, void* pData, unsigned long nSize,
                                                 unsigned long nDataOffset)
{
    if (!m_bLoaded || pData == NULL)
    {
        return 0;
    }

    unsigned int nItemID = nID & 0x3FFF;

    if (nItemID >= m_pEncapsulatedHeader->nEntryCount)
    {
        return 0;
    }

    unsigned int nAmountRead;

    m_pExoFile->Seek(m_pResListEntry[nItemID].nOffset, FILE_BEGIN);

    if (m_pResListEntry[nItemID].nSize > nSize)
    {
        nAmountRead = m_pExoFile->Read(pData, nSize, 1);
        EXOWARNING(nAmountRead == nSize, "CExoEncapsulatedFile::ReadResource(): Failed to fill buffer with truncated resource data.");
    }
    else
    {
        nAmountRead = m_pExoFile->Read(pData, m_pResListEntry[nItemID].nSize, 1);
        //
        //
        //
        //
        EXOWARNING(nAmountRead == m_pResListEntry[nItemID].nSize, "CExoEncapsulatedFile::ReadResource(): Failed to read in entire resource data.");
    }

    return nAmountRead;
}

// PC 0x006610D0
void CExoEncapsulatedFile::ReadResourceAsync(unsigned long nID, void* pData, unsigned long nSize,
                                             unsigned long nDataOffset)
{
    if (!m_bLoaded || pData == NULL)
    {
        return;
    }

    unsigned int nItemID = nID & 0x3FFF;

    if (nItemID >= m_pEncapsulatedHeader->nEntryCount)
    {
        return;
    }

    m_pExoFile->Seek(m_pResListEntry[nItemID].nOffset, FILE_BEGIN);

    if (m_pResListEntry[nItemID].nSize > nSize)
    {
        m_pExoFile->ReadAsync(pData, nSize, 1);
    }
    else
    {
        m_pExoFile->ReadAsync(pData, m_pResListEntry[nItemID].nSize, 1);
    }
}

// PC 0x00661BC0
CExoResourceImageFile::CExoResourceImageFile()
{
    Initialize();
}

// PC 0x00661C40
CExoResourceImageFile::~CExoResourceImageFile()
{
    CloseFile();
}

// PC 0x00660640
void CExoResourceImageFile::AddRefCount()
{
    if (m_nRefCount <= 0)
    {
        m_nRefCount = 0;
        OpenFile();
    }

    m_nRefCount++;
}

// PC 0x00661140
BOOL CExoResourceImageFile::CloseFile()
{
    if (!m_bLoaded && !m_bBackgroundLoading)
    {
        return TRUE;
    }

    if (m_bBackgroundLoading == TRUE)
    {
        m_bBackgroundLoading = FALSE;

        if (m_pExoFile != NULL)
        {
            m_pExoFile->CloseAsync();
            delete m_pExoFile;
            m_pExoFile = NULL;
        }
    }
    else if (m_pExoFile != NULL)
    {
        delete m_pExoFile;
        m_pExoFile = NULL;
    }

    if (m_pImageFile != NULL)
    {
        delete[] m_pImageFile;
        m_pImageFile = NULL;
    }

    m_bLoaded = FALSE;

    return TRUE;
}

// One body in the image with CCollisionMesh::LoadDefaultMesh (its address)
BOOL CExoResourceImageFile::UnloadHeader()
{
    return TRUE;
}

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

// PC 0x006611B0
void CExoResourceImageFile::DeleteRefCount()
{
    if (--m_nRefCount < 0)
    {
        m_nRefCount = 0;
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "CExoResourceImageFile::DeleteRefCount() - Negative References! Tell Programmer!");
    }

    m_sFileName.CStr();
}

// PC 0x00661CA0
unsigned long CExoResourceImageFile::GetResourceSize(unsigned long nID)
{
    return GetKeyListEntry(nID & 0x3FFF).m_nSize;
}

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

// PC 0x006611F0
BOOL CExoResourceImageFile::Initialize()
{
    EXOWARNING(!m_bLoaded, "CExoResFile::Initialize(): A file is already loaded.");

    m_bBackgroundLoading = FALSE;
    m_pExoFile = NULL;
    m_wDrives = 0;
    m_nFileSize = 0;
    m_nRefCount = 0;
    m_bLoaded = FALSE;
    m_nFakeReferences = 0;
    m_pImageFile = NULL;

    return TRUE;
}

// PC 0x00661CE0
void* CExoResourceImageFile::GetResource(unsigned long nID)
{
    return m_pImageFile + GetKeyListEntry(nID & 0x3FFF).m_nOffset;
}

// PC 0x00661240
BOOL CExoResourceImageFile::CompleteBackgroundLoad()
{
    if (m_bBackgroundLoading && !m_bLoaded)
    {
        m_pExoFile->ReadAsyncComplete(TRUE);
        m_bBackgroundLoading = FALSE;
        m_bLoaded = TRUE;
    }

    return TRUE;
}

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

// PC 0x00661270
BOOL CExoResourceImageFile::OpenFileBackgroundLoad(BOOL bFlag)
{
    if (!m_bLoaded && !m_bBackgroundLoading)
    {
        m_bLoaded = FALSE;

        if (m_pExoFile == NULL)
        {
            m_pExoFile = new CExoFile(m_sFileName, RESTYPE_RIM, CExoFile::ACCESSMODE_READ, TRUE, TRUE);
        }

        if (m_pExoFile == NULL)
        {
            return FALSE;
        }

        if (!m_pExoFile->FileOpened())
        {
            delete m_pExoFile;
            m_pExoFile = NULL;
            return FALSE;
        }

        unsigned int nSize = m_pExoFile->GetSizeSectorAligned();
        m_pImageFile = new unsigned char[nSize];

        if (m_pImageFile == NULL)
        {
            g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Could not allocate space for resource image.");
            if (m_pExoFile != NULL)
            {
                delete m_pExoFile;
                m_pExoFile = NULL;
            }
            return FALSE;
        }

        m_pExoFile->ReadAsync(m_pImageFile);
        m_nFileSize = nSize;
        m_bBackgroundLoading = TRUE;
        return TRUE;
    }

    return TRUE;
}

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

// PC 0x006613A0
BOOL CExoResourceImageFile::OpenFile()
{
    if (m_bLoaded)
    {
        return TRUE;
    }

    m_pExoFile = new CExoFile(m_sFileName, RESTYPE_RIM, CExoFile::ACCESSMODE_READ, TRUE, FALSE);

    if (m_pExoFile == NULL)
    {
        return FALSE;
    }

    if (!m_pExoFile->FileOpened())
    {
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    unsigned long nFileSize = m_pExoFile->GetSize();
    m_pImageFile = new unsigned char[nFileSize];

    if (m_pImageFile == NULL)
    {
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Could not allocate space for resource image.");
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    if (m_pExoFile->Read(m_pImageFile, nFileSize, 1) != nFileSize)
    {
        //
        //
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Entire resource image not loaded.");
        delete m_pExoFile;
        m_pExoFile = NULL;
        return FALSE;
    }

    m_nFileSize = nFileSize;
    m_bLoaded = TRUE;
    delete m_pExoFile;
    m_pExoFile = NULL;
    return TRUE;
}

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

// PC 0x00661500
BOOL CExoResourceImageFile::LoadHeader()
{
    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, "Don't call LoadHeader().  Call OpenFile()");
    return FALSE;
}

// PC 0x00661D20
unsigned long CExoResourceImageFile::ReadResource(unsigned long nID, void* pData, unsigned long nSize,
                                                  unsigned long nDataOffset)
{
    if (m_bLoaded && pData != NULL)
    {
        CExoResourceImageFileHeader* pHeader = GetHeader();
        unsigned int nItemID = nID & 0x3FFF;
        if (nItemID >= pHeader->m_nEntryCount)
        {
            return 0;
        }
        CExoResourceImageFileEntry* pEntry =
            ((CExoResourceImageFileEntry**)GetKeyList())[nItemID];
        unsigned long nRead = (pEntry->m_nSize < nSize) ? pEntry->m_nSize : nSize;
        memcpy(pData, (unsigned char*)pHeader + pEntry->m_nOffset, nRead);
        return nRead;
    }
    return 0;
}

// PC 0x00661520
void CExoResourceImageFile::ReadResourceAsync(unsigned long nID, void* pData, unsigned long nSize,
                                              unsigned long nDataOffset)
{
    ReadResource(nID, pData, nSize, nDataOffset);
}

CExoResourceImageFileHeader* CExoResourceImageFile::GetHeader()
{
    return (CExoResourceImageFileHeader*)m_pImageFile;
}

CExoResourceImageFileEntry* CExoResourceImageFile::GetKeyList()
{
    return (CExoResourceImageFileEntry*)(m_pImageFile + GetHeader()->m_nEntryOffset);
}

CExoResourceImageFileEntry CExoResourceImageFile::GetKeyListEntry(unsigned long nIndex)
{
    return GetKeyList()[nIndex];
}
