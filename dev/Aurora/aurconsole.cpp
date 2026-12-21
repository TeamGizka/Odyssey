#include <stdio.h>
#include <string.h>
#include <stddef.h>

#include "exobase.h"
#include "aurconsole.h"

const int MAX_CONSOLE_LINE = 16384;

ConsoleFunc* ConsoleFuncs[16384];

char junkstring[256];
char returnvalue[1024];
int ConsoleFuncs_num = 0;
int g_nHistoryPosition = 0;
bool g_bKeepHistory = false;
extern "C"
{
void* (*AurGetResource)(char*, char*, int*, unsigned short*) = 0;
void (*AurReleaseResource)(void*, int, unsigned short) = 0;
}
List<char*> g_listHistory;
List<OpenResource*> Resources;
// PC 0x00613900
unsigned char* AurResGetDataBytes(unsigned int nBytes, void* pResource)
{
    OpenResource* pOpenResource = (OpenResource*)pResource;

    if (pOpenResource->m_pFile == 0)
    {
        char* pData = pOpenResource->m_pData;
        pOpenResource->m_nDataLeft -= nBytes;
        pOpenResource->m_nBytesRead += nBytes;
        pOpenResource->m_pData = pData + nBytes;
        return (unsigned char*)pData;
    }

    unsigned char* pData = new unsigned char[nBytes];
    if (fread(pData, 1, nBytes, pOpenResource->m_pFile) < nBytes)
    {
        delete[] pData;
        pData = 0;
    }
    return pData;
}
// PC 0x00613960
void AurResFreeDataBytes(void* pResource, unsigned char* pData)
{
    OpenResource* pOpenResource = (OpenResource*)pResource;

    if (pOpenResource->m_pFile != 0 && pData != 0)
    {
        delete[] pData;
    }
}
// PC 0x00613980
OpenResource* GetResource(void* pResource)
{
    int i;

    if (pResource == 0)
    {
        return Resources.m_pList[Resources.m_nCount - 1];
    }

    for (i = 0; i < Resources.m_nCount; i++)
    {
        if (pResource == Resources.m_pList[i])
        {
            return Resources.m_pList[i];
        }
    }

    return 0;
}
// PC 0x006139D0
static char* getnextline_file(void* pResource)
{
    OpenResource* pOpenResource = GetResource(pResource);

    pOpenResource->m_nLines++;

    if (pOpenResource->m_pBuffer == 0)
    {
        pOpenResource->m_pBuffer = new char[pOpenResource->m_nBufferSize];
        pOpenResource->m_pBuffer[0] = 0;
    }

    return fgets(pOpenResource->m_pBuffer, 4000, pOpenResource->m_pFile);
}
// PC 0x00613A10
static char* getnextline_res(void* pResource)
{
    OpenResource* pOpenResource = GetResource(pResource);
    char* pData = pOpenResource->m_pData;
    int i = 0;

    if (pOpenResource->m_nDataLeft <= 0)
    {
        return 0;
    }

    if (pOpenResource->m_pBuffer == 0)
    {
        pOpenResource->m_pBuffer = new char[pOpenResource->m_nBufferSize];
        pOpenResource->m_pBuffer[0] = 0;
    }

    do
    {
        if (i >= pOpenResource->m_nBufferSize - 1)
        {
            return 0;
        }

        pOpenResource->m_pBuffer[i] = *pData;
        i++;
        pData++;
    } while (i < pOpenResource->m_nDataLeft &&
             pOpenResource->m_pBuffer[i - 1] != '\n');

    pOpenResource->m_nDataLeft -= i;
    pOpenResource->m_pData = pData;

    if (pOpenResource->m_nDataLeft < 0)
    {
        return 0;
    }

    pOpenResource->m_pBuffer[i] = 0;
    return pOpenResource->m_pBuffer;
}
// PC 0x00613A90
char* GetDataFromFile(int nBytes)
{
    OpenResource* pOpenResource = Resources.m_pList[Resources.m_nCount - 1];

    if (pOpenResource->m_pBuffer == 0)
    {
        pOpenResource->m_pBuffer = new char[pOpenResource->m_nBufferSize];
        pOpenResource->m_pBuffer[0] = 0;
    }

    fread(pOpenResource->m_pBuffer, 1, nBytes, pOpenResource->m_pFile);
    return pOpenResource->m_pBuffer;
}
// PC 0x00613AE0
static char* GetDataFromResource(int nBytes)
{
    OpenResource* pOpenResource =
        Resources.m_pList[Resources.m_nCount - 1];
    char* pData = pOpenResource->m_pData;
    int i = 0;

    if (pOpenResource->m_pBuffer == 0)
    {
        pOpenResource->m_pBuffer = new char[pOpenResource->m_nBufferSize];
        pOpenResource->m_pBuffer[0] = 0;
    }

    do
    {
        pOpenResource->m_pBuffer[i] = *pData;
        i++;
        pData++;
    } while (i < pOpenResource->m_nDataLeft && i < nBytes);

    pOpenResource->m_nDataLeft -= i;
    pOpenResource->m_pData = pData;

    if (pOpenResource->m_nDataLeft < 0)
    {
        return 0;
    }

    pOpenResource->m_pBuffer[i] = 0;
    return pOpenResource->m_pBuffer;
}
// PC 0x00613B50
char* AurResGetNextLine()
{
    if (Resources.m_nCount == 0)
    {
        return 0;
    }

    if (Resources.m_pList[Resources.m_nCount - 1]->m_pFile != 0)
    {
        return getnextline_file(0);
    }

    return getnextline_res(0);
}
// PC 0x00613B80
char* AurResGetNextLine(void* pResource)
{
    OpenResource* pOpenResource = GetResource(pResource);

    if (pOpenResource == 0)
    {
        return 0;
    }

    if (pOpenResource->m_pFile != 0)
    {
        return getnextline_file(pOpenResource);
    }

    return getnextline_res(pOpenResource);
}
// PC 0x00613BB0
void* AurResGetData(int nBytes)
{
    if (Resources.m_nCount == 0)
    {
        return 0;
    }

    if (Resources.m_pList[Resources.m_nCount - 1]->m_pFile != 0)
    {
        return GetDataFromFile(nBytes);
    }

    return GetDataFromResource(nBytes);
}
// PC 0x00613BE0
static OpenResource* GetOpenResource(char* sName, char* sExtension, int* pnSize, unsigned short* pnResType)
{
    int nSize;
    unsigned short nResType;
    void* pData = AurGetResource(sName, sExtension, &nSize, &nResType);

    if (pData == 0)
    {
        return 0;
    }

    OpenResource* pOpenResource = new OpenResource(0x2000);

    pOpenResource->m_pResource = pData;
    pOpenResource->m_pData = (char*)pData;

    if (nSize >= 0)
    {
        pOpenResource->m_nDataLeft = nSize;
    }
    else
    {
        pOpenResource->m_nDataLeft = -1 - nSize;
    }

    if (pnSize != 0)
    {
        *pnSize = nSize;
    }

    pOpenResource->m_nResType = nResType;

    if (pnResType != 0)
    {
        *pnResType = nResType;
    }

    Resources.Add(pOpenResource);
    return pOpenResource;
}
// PC 0x00613CD0
void* AurResGet(char* sName, char* sExtension, int* pnSize, bool bRaw)
{
    if (sExtension == 0)
    {
        sExtension = "";
    }

    if (AurGetResource != 0)
    {
        OpenResource* pResource = GetOpenResource(sName, sExtension, pnSize, 0);

        if (pResource != 0)
        {
            return pResource;
        }
    }

    return 0;
}
// PC 0x00613D10
void* AurResGet(FILE* pFile)
{
    OpenResource* pOpenResource = new OpenResource(500000);

    pOpenResource->m_pFile = pFile;
    pOpenResource->m_nLines = 0;

    Resources.Add(pOpenResource);
    return pOpenResource;
}
// PC 0x00613DA0
void AurResRemove(void* pResource)
{
    for (int nIndex = 0; nIndex < Resources.m_nCount; nIndex++)
    {
        if (pResource == Resources.m_pList[nIndex])
        {
            Resources.DelIndex(nIndex);
            if (Resources.m_nCount == 0)
            {
                Resources.SetSize(0);
            }
            return;
        }
    }
}
// PC 0x00613E20
void AurResFree(void* pResource, int nSize)
{
    OpenResource* pOpenResource = (OpenResource*)pResource;

    if (pOpenResource != 0)
    {
        if (nSize == 0)
        {
            nSize = pOpenResource->m_nBytesRead;
        }

        if (pOpenResource->m_pFile != 0)
        {
            fclose(pOpenResource->m_pFile);
            pOpenResource->m_pFile = 0;
        }
        else
        {
            AurReleaseResource(pOpenResource->m_pResource, nSize, pOpenResource->m_nResType);
            pOpenResource->m_pResource = 0;
        }

        if (Resources.Contains(pOpenResource))
        {
            Resources.Remove(pOpenResource);
            if (Resources.m_nCount == 0)
            {
                Resources.SetSize(0);
            }
        }

        if (pOpenResource->m_pBuffer != 0)
        {
            delete pOpenResource->m_pBuffer;
            pOpenResource->m_pBuffer = 0;
        }

        delete pOpenResource;
    }
}
