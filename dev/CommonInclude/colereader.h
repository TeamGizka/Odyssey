#ifndef _COLEREADER_H_
#define _COLEREADER_H_

#include "exobase.h"
#include <stdio.h>

// Reads the streams of an OLE compound file (an Excel workbook).
#define OLE_SECTOR_SIZE        512
#define OLE_SHORT_SECTOR_SIZE  64
#define OLE_PROP_BLOCK_SIZE    128
#define OLE_BIG_BLOCK_MIN_SIZE 0x1000
#define OLE_NAME_LENGTH        44
#define OLE_CHAIN_GROW_SIZE    25

// One directory entry of the compound file, opened as a stream.
struct COleRecord
{
    FILE* m_pFile;
    char m_szName[OLE_NAME_LENGTH];
    long m_nStartBlock;
    long m_nCurBlock;
    unsigned long m_nLength;
    long m_nOleOffset;
    long m_nFileOffset;
    unsigned char* m_pDirEntry;
    long m_nType;
    long m_nNumBlocks;
    long* m_pBlocks;
    BOOL m_bBigBlock;
};

class COleReader
{
public:
    COleReader();
    ~COleReader();

    void CloseFile();
    BOOL EndOfSubFile(COleRecord* pRecord);
    int CloseSubFile(COleRecord* pRecord);
    int OpenSubFile(COleRecord* pRecord);
    long ResolveFileBlockOffset(COleRecord* pRecord, int nBlock);
    unsigned long GetULong(int nOffset, unsigned char* pBuffer = NULL);
    long GetLong(int nOffset, unsigned char* pBuffer = NULL);
    int GetShort(int nOffset, unsigned char* pBuffer = NULL);
    BOOL OpenFile(char* szFileName);
    COleRecord* ReadDirectory();
    int Read(void* pData, int nSize, int nCount, COleRecord* pRecord);
    void Initialize();
    FILE* GetFile();
    BOOL IsValidOleType(unsigned char*);
    int ResolveOleType(unsigned char*);

    char* m_szFileName;
    FILE* m_pFile;
    unsigned char m_aHeader[OLE_SECTOR_SIZE];
    long m_nFileLength;
    unsigned char* m_pBBD;
    unsigned char* m_pSBD;
    unsigned char* m_pProperties;
    long m_nBBDNumBlocks;
    long m_nSBDNumber;
    long m_nPropCurrent;
    long m_nPropNumber;
    COleRecord* m_pRootEntry;
};

#endif
