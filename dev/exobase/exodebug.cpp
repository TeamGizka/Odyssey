#include "exobase.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/timeb.h>

// The debug object keeps one slot per log file; Jade opens none of them.
#define EXODEBUG_LOG_FILE_COUNT 6

// The log files by number
const int CExoDebug::LOG_LOG = 0;
const int CExoDebug::WARNING_LOG = 1;
const int CExoDebug::RESOURCE_LOG = 2;
const int CExoDebug::COMBAT_LOG = 3;
const int CExoDebug::DIALOG_LOG = 4;
const int CExoDebug::MAX_LOG_FILES = 5;

void* ExoMalloc(unsigned int nSize)
{
    return malloc(nSize);
}

void ExoFree(void* pMemory)
{
    free(pMemory);
}

// PC 0x00653380
CExoDebug::CExoDebug()
{
    m_bEnabled = TRUE;

    for (int nFile = 0; nFile < EXODEBUG_LOG_FILE_COUNT; nFile++)
    {
        m_aLogFiles.Add(NULL);
    }

    m_bFilesOpen = FALSE;
}

CExoDebug::~CExoDebug()
{
    CloseLogFiles();
}

// PC 0x006531F0
void CExoDebug::Assert(int nLine, char* sFile, const char* sMessage)
{
    CExoString sError;

    if (sMessage == NULL)
    {
        sError.Format("An Assertion failed in %s\n\nLine number %d", sFile, nLine);
    }
    else
    {
        sError.Format("An Assertion failed in %s\n\nLine number %d \n\nProgrammer says: %s", sFile, nLine, sMessage);
    }

    MessageBox(NULL, sError.CStr(), "Exo Assert", MB_ICONHAND | MB_SYSTEMMODAL);
}

void CExoDebug::CloseLogFiles()
{
}

void CExoDebug::FlushLogFile(int nFile)
{
}

unsigned long CExoDebug::GetCurrentAllocatedMemory()
{
    return 0;
}

unsigned long CExoDebug::GetMaxAllocatedMemory()
{
    return 0;
}

unsigned long CExoDebug::GetTotalMemoryAllocations()
{
    return 0;
}

unsigned long CExoDebug::GetCurrentMemoryAllocations()
{
    return 0;
}

void CExoDebug::OpenLogFiles(const CExoString& sPath, BOOL bAppend)
{
}

// PC 0x005A3290
void CExoDebug::Warning(int nLine, char* sFile, const char* sMessage)
{
}

// PC 0x0059F580
void CExoDebug::WriteToLogFile(const CExoString& sText, int nFile)
{
}

// PC 0x00653290
CExoString CExoDebug::GetCurrentTimeStamp(const CExoString& sFormat)
{
    struct _timeb tTime;
    _ftime(&tTime);

    CExoString sTimeStamp(ctime(&tTime.time));
    sTimeStamp = sTimeStamp.SubString(0, 19);

    if (sFormat.GetLength() > 0)
    {
        sTimeStamp = sTimeStamp + sFormat;
    }

    return sTimeStamp;
}
