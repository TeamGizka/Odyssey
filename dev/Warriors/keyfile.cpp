///////////////////////////////////////////////////////////////////////////////
//  keyfile.cpp
//
//  The key file: a scrambled file that lets a build run until a given day.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "keyfile.h"

#define KEYFILE_SIZE            1024
#define KEYFILE_SEED            27463

static unsigned long s_nKeyFileSeed = 0;

static void KeyFileSeed(unsigned long nSeed)
{
    s_nKeyFileSeed = nSeed;
}

static int KeyFileRandom()
{
    s_nKeyFileSeed = s_nKeyFileSeed * 214013 + 2531011;
    return (s_nKeyFileSeed >> 16) & 0x7fff;
}

BOOL KeyFileRead(FILE* pFile, KeyFileData* pData)
{
    unsigned char pBuffer[KEYFILE_SIZE];
    KeyFileData cData;

    int nSize = fread(pBuffer, 1, KEYFILE_SIZE, pFile);
    KeyFileSeed(KEYFILE_SEED);
    for (int i = 0; i < nSize; i++)
    {
        pBuffer[i] -= KeyFileRandom();
    }

    nSize -= sizeof(int);
    if (nSize < 0)
    {
        return FALSE;
    }

    int nCheckSum = *(int*)pBuffer;
    int nSum = 0;
    for (int j = 0; j < nSize; j++)
    {
        nSum += pBuffer[sizeof(int) + j];
    }
    if (nCheckSum != nSum)
    {
        return FALSE;
    }

    memcpy(&cData, pBuffer + sizeof(int), nSize);
    if (nSize != sizeof(KeyFileData))
    {
        return FALSE;
    }

    pData->nMonth = cData.nMonth;
    pData->nDay = cData.nDay;
    pData->nYear = cData.nYear;
    pData->nVersion = cData.nVersion;
    strncpy(pData->szName, cData.szName, sizeof(pData->szName));
    pData->szName[15] = '\0';
    strncpy(pData->szDescription, cData.szDescription, sizeof(pData->szDescription));
    pData->szDescription[971] = '\0';
    return TRUE;
}

void KeyFileWrite(FILE* pFile, KeyFileData* pData)
{
    unsigned char pBuffer[KEYFILE_SIZE];
    KeyFileData cData;

    cData.nMonth = pData->nMonth;
    cData.nDay = pData->nDay;
    cData.nYear = pData->nYear;
    cData.nVersion = pData->nVersion;

    // What the two texts leave free is filled with noise
    KeyFileSeed(time(NULL));
    for (int i = 16; i < sizeof(KeyFileData); i++)
    {
        ((unsigned char*)&cData)[i] = KeyFileRandom();
    }
    pData->szName[15] = '\0';
    strcpy(cData.szName, pData->szName);
    pData->szDescription[987] = '\0';
    strcpy(cData.szDescription, pData->szDescription);

    *(int*)pBuffer = 0;
    memcpy(pBuffer + sizeof(int), &cData, sizeof(KeyFileData));
    for (int j = sizeof(int); j < KEYFILE_SIZE; j++)
    {
        *(int*)pBuffer += pBuffer[j];
    }

    KeyFileSeed(KEYFILE_SEED);
    for (int k = 0; k < KEYFILE_SIZE; k++)
    {
        pBuffer[k] += KeyFileRandom();
    }
    fwrite(pBuffer, 1, KEYFILE_SIZE, pFile);
}

void KeyFileDestroy(FILE* pFile)
{
    unsigned char pBuffer[KEYFILE_SIZE];

    KeyFileSeed(time(NULL));
    for (int i = 0; i < KEYFILE_SIZE; i++)
    {
        pBuffer[i] = KeyFileRandom();
    }
    fwrite(pBuffer, 1, KEYFILE_SIZE, pFile);
}

BOOL KeyFileExpired(KeyFileData* pData, int nMonth, int nDay, int nYear)
{
    return pData->nYear < nYear || (pData->nYear == nYear && (pData->nMonth < nMonth || (pData->nMonth == nMonth && pData->nDay <= nDay)));
}

void KeyFileGetCurrentTime(int* pMonth, int* pDay, int* pYear)
{
    SYSTEMTIME cTime;

    GetSystemTime(&cTime);
    *pMonth = cTime.wMonth;
    *pDay = cTime.wDay;
    *pYear = cTime.wYear;
}

// INFERRED: strcmpi. The image was linked with this old C name, no unit of ours spelled it
// DEBT: no build shows which function spells it so
int KeyFileValidate(char* szFileName, char* szName, int nVersion, KeyFileData* pData)
{
    int nMonth;
    int nDay;
    int nYear;

    FILE* pFile = fopen(szFileName, "rb");
    if (!pFile)
    {
        return KEYFILE_NOT_FOUND;
    }
    BOOL bRead = KeyFileRead(pFile, pData);
    KeyFileGetCurrentTime(&nMonth, &nDay, &nYear);
    fclose(pFile);
    if (!bRead)
    {
        return KEYFILE_CORRUPT;
    }
    if (KeyFileExpired(pData, nMonth, nDay, nYear))
    {
        return KEYFILE_EXPIRED;
    }
    if (pData->nVersion < nVersion)
    {
        return KEYFILE_WRONG_VERSION;
    }
    if (strcmpi(szName, pData->szName) != 0)
    {
        return KEYFILE_WRONG_NAME;
    }
    return KEYFILE_VALID;
}
