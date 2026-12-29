#ifndef AURCONSOLE_H
#define AURCONSOLE_H

#include <stdio.h>

#include "exobase.h"
#include "aurlist.h"
#include "aurora.h"

class OpenResource
{
public:
    OpenResource(int nBufferSize)
    {
        m_pFile = 0;
        m_nLines = -1;
        m_nBufferSize = nBufferSize;
        m_pBuffer = 0;
        m_pData = 0;
        m_nDataLeft = 0;
        m_nResType = 0;
        m_nBytesRead = 0;
        m_pResource = 0;
    }
    ~OpenResource();

    FILE* m_pFile;
    int m_nLines;
    char* m_pBuffer;
    char* m_pData;
    int m_nDataLeft;
    int m_nBufferSize;
    unsigned short m_nResType;
    int m_nBytesRead;
    void* m_pResource;
};

extern char returnvalue[1024];
char* GetToken(char** psLine);

class funcholderbase
{
public:
    virtual ~funcholderbase();
    virtual void Engage(char* sArguments)
    {
    }
    virtual void PreEngage(char* sArguments)
    {
    }
};

template <class T> class funcholder : public funcholderbase
{
public:
    funcholder(T pFunction)
    {
        m_pFunction = pFunction;
    }

    virtual void Engage(char* sArguments);
    // PC 0x0044C000  Xbox 0x002A1060
    virtual void PreEngage(char* sArguments)
    {
        returnvalue[0] = 0;
    }

    T m_pFunction;
};


class ConsoleFunc
{
public:
    ConsoleFunc(const char* sName, void (*pFunction)());
    ConsoleFunc(const char* sName, void (*pFunction)(char*));
    ConsoleFunc(const char* sName, void (*pFunction)(int));
    ~ConsoleFunc();

    char m_sName[80];
    funcholderbase* m_pHolder;
};

void ConsoleFuncs_Add(ConsoleFunc* pFunc);
void ConsoleFuncs_Remove(const char* sName);
funcholderbase* FindConCallBack(char* sName);
char* FuncPreInterp(char* sLine);
char* FuncInterp(char* sLine);
char* dofile(char* sFileName);
void* AurResGet(char* sName, char* sExtension, int* pnSize, bool bRaw);
void* AurResGet(FILE* pFile);
unsigned char* AurResGetDataBytes(unsigned long nBytes, void* pResource);
void AurResFreeDataBytes(void* pResource, unsigned char* pData);
void AurResFree(void* pResource, int nSize);
void AurResFree();
char* GetDataFromFile(int nBytes);
char* AurResGetNextLine(void* pResource);
char* AurResGetNextLine();
void* AurResGetData(int nBytes);
char* CommandCompletion(char* sLine, List<char*>& lstCompletions);
unsigned char* AurResGetDataBytes(unsigned long nBytes, void* pResource);
void AurResFreeDataBytes(void* pResource, unsigned char* pData);
OpenResource* GetResource(void* pResource);

void AurResRemove(void* pResource);
extern "C" int (*AurResourceImageFileState)(char* sFileName);

#endif
