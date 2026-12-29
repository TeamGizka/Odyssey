#include "colereader.h"
#include <stdlib.h>
#include <string.h>

// The first eight bytes of every compound file.
static char g_pOleHeader[] = { (char)0xD0, (char)0xCF, 0x11, (char)0xE0, (char)0xA1, (char)0xB1, 0x1A, (char)0xE1, 0 };

// PC 0x00664EA0
COleReader::COleReader()
{
    m_pBBD = NULL;
    m_pSBD = NULL;
    m_pProperties = NULL;
    m_pRootEntry = NULL;
    m_pFile = NULL;
    m_szFileName = NULL;
}

// PC 0x00665080
COleReader::~COleReader()
{
    CloseFile();
}

// PC 0x00665090
BOOL COleReader::OpenFile(char* szFileName)
{
    CloseFile();
    m_pFile = fopen(szFileName, "rb");
    if (m_pFile != NULL)
    {
        m_szFileName = szFileName;
    }
    return m_pFile != NULL;
}

// PC 0x00664ED0
void COleReader::CloseFile()
{
    if (m_pBBD != NULL)
    {
        free(m_pBBD);
        m_pBBD = NULL;
    }
    if (m_pSBD != NULL)
    {
        free(m_pSBD);
        m_pSBD = NULL;
    }
    if (m_pProperties != NULL)
    {
        free(m_pProperties);
        m_pProperties = NULL;
    }
    if (m_pRootEntry != NULL)
    {
        free(m_pRootEntry);
        m_pRootEntry = NULL;
    }
    if (m_pFile != NULL)
    {
        fclose(m_pFile);
        m_pFile = NULL;
        m_szFileName = NULL;
    }
}

// PC 0x006654C0
void COleReader::Initialize()
{
    if (m_pFile == NULL || m_pBBD != NULL)
    {
        return;
    }

    fseek(m_pFile, 0, SEEK_END);
    m_nFileLength = ftell(m_pFile);
    fseek(m_pFile, 0, SEEK_SET);
    BOOL bHeaderOk = fread(m_aHeader, 1, OLE_SECTOR_SIZE, m_pFile) == OLE_SECTOR_SIZE && strncmp((char*)m_aHeader, g_pOleHeader, 8) == 0;
    if (!bHeaderOk)
    {
        return;
    }

    m_nBBDNumBlocks = GetLong(0x2C);
    m_pBBD = (unsigned char*)malloc(m_nBBDNumBlocks * OLE_SECTOR_SIZE);
    if (m_pBBD == NULL)
    {
        return;
    }

    BOOL bReadOk = TRUE;
    int i;
    for (i = 0; i < m_nBBDNumBlocks; i++)
    {
        long nBlock = GetLong(0x4C + i * 4);
        if (nBlock < m_nFileLength / OLE_SECTOR_SIZE)
        {
            fseek(m_pFile, (nBlock + 1) * OLE_SECTOR_SIZE, SEEK_SET);
            bReadOk &= fread(m_pBBD + i * OLE_SECTOR_SIZE, 1, OLE_SECTOR_SIZE, m_pFile) == OLE_SECTOR_SIZE;
        }
    }
    // Two counters: the image keeps the test of bReadOk on the empty-table path, so one of them is set before it (names inferred).
    int nSBDCurrent = 0;
    if (!bReadOk)
    {
        return;
    }

    m_nSBDNumber = 0;
    int nSBDCount = 0;
    int nSBDMaxLength = 10;
    long nSBDStart = GetLong(0x3C);
    if (nSBDStart > 0)
    {
        m_pSBD = (unsigned char*)malloc(OLE_SECTOR_SIZE * nSBDMaxLength);
        if (m_pSBD == NULL)
        {
            return;
        }
        do
        {
            fseek(m_pFile, (nSBDStart + 1) * OLE_SECTOR_SIZE, SEEK_SET);
            fread(m_pSBD + nSBDCurrent * OLE_SECTOR_SIZE, 1, OLE_SECTOR_SIZE, m_pFile);
            nSBDCurrent++;
            if (++nSBDCount > nSBDMaxLength)
            {
                nSBDMaxLength += 5;
                unsigned char* pNewSBD = (unsigned char*)realloc(m_pSBD, nSBDMaxLength * OLE_SECTOR_SIZE);
                if (pNewSBD == NULL)
                {
                    return;
                }
                m_pSBD = pNewSBD;
            }
            nSBDStart = GetLong(nSBDStart * 4, m_pBBD);
        } while (nSBDStart >= 0 && nSBDStart < m_nFileLength / OLE_SECTOR_SIZE);
        m_nSBDNumber = (nSBDCount * OLE_SECTOR_SIZE) / OLE_SHORT_SECTOR_SIZE;
    }

    m_nPropNumber = 0;
    int nPropMaxLength = 5;
    int nPropCount = 0;
    m_nPropCurrent = GetLong(0x30);
    if (m_nPropCurrent >= 0)
    {
        m_pProperties = (unsigned char*)malloc(nPropMaxLength * OLE_SECTOR_SIZE);
        if (m_pProperties != NULL)
        {
            while (1)
            {
                fseek(m_pFile, (m_nPropCurrent + 1) * OLE_SECTOR_SIZE, SEEK_SET);
                fread(m_pProperties + nPropCount * OLE_SECTOR_SIZE, 1, OLE_SECTOR_SIZE, m_pFile);
                if (++nPropCount >= nPropMaxLength)
                {
                    nPropMaxLength += 5;
                    unsigned char* pNewProperties = (unsigned char*)realloc(m_pProperties, nPropMaxLength * OLE_SECTOR_SIZE);
                    if (pNewProperties == NULL)
                    {
                        break;
                    }
                    m_pProperties = pNewProperties;
                }
                m_nPropCurrent = GetLong(m_nPropCurrent * 4, m_pBBD);
                if (m_nPropCurrent < 0 || m_nPropCurrent >= m_nFileLength / OLE_SECTOR_SIZE)
                {
                    break;
                }
            }
            m_nPropNumber = (nPropCount * OLE_SECTOR_SIZE) / OLE_PROP_BLOCK_SIZE;
            m_nPropCurrent = 0;
        }
    }

    COleRecord* pRecord = ReadDirectory();
    while (pRecord != NULL)
    {
        if (strcmp(pRecord->m_szName, "Root Entry") == 0)
        {
            m_pRootEntry = pRecord;
            break;
        }
        CloseSubFile(pRecord);
        pRecord = ReadDirectory();
    }
    m_nPropCurrent = 0;
    fseek(m_pFile, 0, SEEK_SET);
}

// PC 0x006650D0
COleRecord* COleReader::ReadDirectory()
{
    COleRecord* pResult = NULL;
    if (m_pProperties != NULL && m_nPropCurrent < m_nPropNumber)
    {
        unsigned char* pEntry = m_pProperties + m_nPropCurrent * OLE_PROP_BLOCK_SIZE;
        int nType = pEntry[0x42];
        if (nType == 1 || nType == 2 || nType == 3 || nType == 5)
        {
            COleRecord* pRecord = (COleRecord*)malloc(sizeof(COleRecord));
            if (pRecord != NULL)
            {
                pResult = pRecord;
                pRecord->m_pDirEntry = pEntry;
                pRecord->m_nType = pEntry[0x42];
                pRecord->m_pFile = m_pFile;
                pRecord->m_nStartBlock = GetLong(0x74, pEntry);
                pRecord->m_pBlocks = NULL;

                int i;
                int nNameLength = (pEntry[0x40] | (pEntry[0x41] << 8)) / 2;
                i = 0;
                while (i < nNameLength)
                {
                    pRecord->m_szName[i] = (char)pEntry[i * 2];
                    i++;
                }
                pRecord->m_szName[i] = '\0';
                m_nPropCurrent++;

                pRecord->m_nLength = (long)pEntry[0x78] | ((long)pEntry[0x79] << 8) | ((long)pEntry[0x7A] << 16) | ((long)pEntry[0x7B] << 24);
                int nChainMaxLength = OLE_CHAIN_GROW_SIZE;
                pRecord->m_nNumBlocks = 0;
                long nChainCurrent = pRecord->m_nStartBlock;
                pRecord->m_bBigBlock = pRecord->m_nLength >= OLE_BIG_BLOCK_MIN_SIZE || strcmp(pRecord->m_szName, "Root Entry") == 0;

                if (nChainCurrent >= 0 && pRecord->m_nLength > 0 &&
                    nChainCurrent <= m_nFileLength / (pRecord->m_bBigBlock ? OLE_SECTOR_SIZE : OLE_SHORT_SECTOR_SIZE))
                {
                    pRecord->m_pBlocks = (long*)malloc(nChainMaxLength * sizeof(long));
                    if (pRecord->m_pBlocks != NULL)
                    {
                        while (1)
                        {
                            pRecord->m_pBlocks[pRecord->m_nNumBlocks] = nChainCurrent;
                            if (++pRecord->m_nNumBlocks >= nChainMaxLength)
                            {
                                nChainMaxLength += OLE_CHAIN_GROW_SIZE;
                                long* pNewChain = (long*)realloc(pRecord->m_pBlocks, nChainMaxLength * sizeof(long));
                                if (pNewChain == NULL)
                                {
                                    break;
                                }
                                pRecord->m_pBlocks = pNewChain;
                            }
                            if (pRecord->m_bBigBlock)
                            {
                                nChainCurrent = GetLong(nChainCurrent * 4, m_pBBD);
                            }
                            else
                            {
                                nChainCurrent = GetLong(nChainCurrent * 4, m_pSBD);
                            }
                            if (nChainCurrent < 0 ||
                                nChainCurrent >= (pRecord->m_bBigBlock ? (m_nBBDNumBlocks * OLE_SECTOR_SIZE) / 4 : (m_nSBDNumber * OLE_SHORT_SECTOR_SIZE) / 4) ||
                                pRecord->m_nNumBlocks > (long)pRecord->m_nLength / (pRecord->m_bBigBlock ? OLE_SECTOR_SIZE : OLE_SHORT_SECTOR_SIZE))
                            {
                                break;
                            }
                        }
                    }
                }

                if (pRecord->m_nLength > (unsigned long)((pRecord->m_bBigBlock ? OLE_SECTOR_SIZE : OLE_SHORT_SECTOR_SIZE) * pRecord->m_nNumBlocks))
                {
                    pRecord->m_nLength = (pRecord->m_bBigBlock ? OLE_SECTOR_SIZE : OLE_SHORT_SECTOR_SIZE) * pRecord->m_nNumBlocks;
                }
            }
        }
    }
    return pResult;
}

// PC 0x00665340
int COleReader::Read(void* pData, int nSize, int nCount, COleRecord* pRecord)
{
    long nRead = 0;
    long nLength = nSize * nCount;
    char* pDest = (char*)pData;

    if (pRecord->m_nOleOffset + nLength > (long)pRecord->m_nLength)
    {
        nLength = pRecord->m_nLength - pRecord->m_nOleOffset;
    }
    long nBlockSize = pRecord->m_bBigBlock ? OLE_SECTOR_SIZE : OLE_SHORT_SECTOR_SIZE;
    long nBlockNumber = pRecord->m_nOleOffset / nBlockSize;
    long nModBlock = pRecord->m_nOleOffset % nBlockSize;
    if (nBlockNumber < pRecord->m_nNumBlocks && nLength > 0)
    {
        long nBytesInBlock = nBlockSize - nModBlock;
        long nReadBlocks = 0;
        long nReadBytes = 0;
        if (nBytesInBlock < nLength)
        {
            nReadBlocks = (nLength - nBytesInBlock) / nBlockSize;
            nReadBytes = (nLength - nBytesInBlock) % nBlockSize;
        }
        long nNewOffset = ResolveFileBlockOffset(pRecord, nBlockNumber) + nModBlock;
        if (pRecord->m_nFileOffset != nNewOffset)
        {
            fseek(pRecord->m_pFile, pRecord->m_nFileOffset = nNewOffset, SEEK_SET);
        }
        nRead = fread(pDest, 1, nLength < nBytesInBlock ? nLength : nBytesInBlock, pRecord->m_pFile);
        pRecord->m_nFileOffset += nRead;
        for (; nReadBlocks > 0; nReadBlocks--)
        {
            nNewOffset = ResolveFileBlockOffset(pRecord, ++nBlockNumber);
            fseek(pRecord->m_pFile, pRecord->m_nFileOffset = nNewOffset, SEEK_SET);
            long nBytes = fread(pDest + nRead, 1, nLength - nRead < nBlockSize ? nLength - nRead : nBlockSize, pRecord->m_pFile);
            pRecord->m_nFileOffset += nBytes;
            nRead += nBytes;
        }
        if (nReadBytes > 0)
        {
            nNewOffset = ResolveFileBlockOffset(pRecord, nBlockNumber + 1);
            fseek(pRecord->m_pFile, pRecord->m_nFileOffset = nNewOffset, SEEK_SET);
            long nBytes = fread(pDest + nRead, 1, nReadBytes, pRecord->m_pFile);
            nRead += nBytes;
            pRecord->m_nFileOffset += nBytes;
        }
    }
    pRecord->m_nOleOffset += nRead;
    return nRead;
}

// PC 0x00664F60
BOOL COleReader::EndOfSubFile(COleRecord* pRecord)
{
    BOOL bResult = FALSE;
    if (pRecord != NULL)
    {
        bResult = pRecord->m_nOleOffset >= (long)pRecord->m_nLength;
    }
    return bResult;
}

// PC 0x00664F80
int COleReader::CloseSubFile(COleRecord* pRecord)
{
    int nResult = -1;
    if (pRecord != NULL)
    {
        if (pRecord->m_pBlocks != NULL)
        {
            free(pRecord->m_pBlocks);
        }
        free(pRecord);
        nResult = 0;
    }
    return nResult;
}

BOOL COleReader::IsValidOleType(unsigned char* pEntry)
{
    switch (pEntry[0x42])
    {
    case 1:
    case 2:
    case 3:
    case 5:
        return TRUE;
    }
    return FALSE;
}

int COleReader::ResolveOleType(unsigned char* pEntry)
{
    return pEntry[0x42];
}

int COleReader::GetShort(int nOffset, unsigned char* pBuffer)
{
    if (pBuffer == NULL)
    {
        pBuffer = m_aHeader;
    }
    return pBuffer[nOffset] | (pBuffer[nOffset + 1] << 8);
}

// PC 0x00527F80
FILE* COleReader::GetFile()
{
    return m_pFile;
}

// PC 0x00664FB0
int COleReader::OpenSubFile(COleRecord* pRecord)
{
    int nResult = -2;
    if (pRecord->m_nType == 2)
    {
        pRecord->m_nOleOffset = 0;
        pRecord->m_nFileOffset = ftell(pRecord->m_pFile);
        nResult = 0;
    }
    return nResult;
}

// PC 0x00664FE0
long COleReader::ResolveFileBlockOffset(COleRecord* pRecord, int nBlock)
{
    if (pRecord->m_bBigBlock)
    {
        return OLE_SECTOR_SIZE + pRecord->m_pBlocks[nBlock] * OLE_SECTOR_SIZE;
    }
    long nSBDPerSector = OLE_SECTOR_SIZE / OLE_SHORT_SECTOR_SIZE;
    long nSBDSecNum = pRecord->m_pBlocks[nBlock] / nSBDPerSector;
    long nSBDSecMod = pRecord->m_pBlocks[nBlock] % nSBDPerSector;
    return OLE_SECTOR_SIZE + m_pRootEntry->m_pBlocks[nSBDSecNum] * OLE_SECTOR_SIZE + nSBDSecMod * OLE_SHORT_SECTOR_SIZE;
}

unsigned long COleReader::GetULong(int nOffset, unsigned char* pBuffer)
{
    if (pBuffer == NULL)
    {
        pBuffer = m_aHeader;
    }
    return (unsigned long)pBuffer[nOffset] | ((unsigned long)pBuffer[nOffset + 1] << 8) | ((unsigned long)pBuffer[nOffset + 2] << 16) | ((unsigned long)pBuffer[nOffset + 3] << 24);
}

// PC 0x00665040
long COleReader::GetLong(int nOffset, unsigned char* pBuffer)
{
    if (pBuffer == NULL)
    {
        pBuffer = m_aHeader;
    }
    return (long)pBuffer[nOffset] | ((long)pBuffer[nOffset + 1] << 8) | ((long)pBuffer[nOffset + 2] << 16) | ((long)pBuffer[nOffset + 3] << 24);
}
