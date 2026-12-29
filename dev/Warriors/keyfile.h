#ifndef _KEYFILE_H_
#define _KEYFILE_H_

#include <stdio.h>
#include <windows.h>

///////////////////////////////////////////////////////////////////////////////
//  KeyFileData
//
//  What a key file holds: the last day it is good for, the version it is good
//  up to and the text it was made for (1020 bytes).
///////////////////////////////////////////////////////////////////////////////

struct KeyFileData
{
    int nMonth;                             // +0
    int nDay;                               // +4
    int nYear;                              // +8
    int nVersion;                           // +12
    char szName[16];                        // +16
    char szDescription[988];                // +32
};

// What KeyFileValidate gives back
#define KEYFILE_VALID               0
#define KEYFILE_NOT_FOUND           1
#define KEYFILE_CORRUPT             2
#define KEYFILE_EXPIRED             3
#define KEYFILE_WRONG_VERSION       4
#define KEYFILE_WRONG_NAME          5

BOOL KeyFileRead(FILE* pFile, KeyFileData* pData);
void KeyFileWrite(FILE* pFile, KeyFileData* pData);
void KeyFileDestroy(FILE* pFile);
BOOL KeyFileExpired(KeyFileData* pData, int nMonth, int nDay, int nYear);
void KeyFileGetCurrentTime(int* pMonth, int* pDay, int* pYear);
int KeyFileValidate(char* szFileName, char* szName, int nVersion, KeyFileData* pData);

#endif
