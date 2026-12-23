#include "exobase.h"

#include <stdio.h>
#include <string.h>
#include <sys/timeb.h>
#include <time.h>
#include <eh.h>
#include <exception>
#include <new.h>
#include <stdlib.h>
#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif

bool g_bDisplayServicedResources = false;
bool g_bExtendedResourceTracking = false;
// PC 0x005EC290  Xbox 0x00135830
CExoDebugInternal::CExoDebugInternal()
{
    m_pScriptLogFile = NULL;
    m_pLogFile = NULL;
    m_pAuxiliaryLogFileOne = NULL;
    m_pAuxiliaryLogFileTwo = NULL;
    m_bFilesOpen = FALSE;
}
// Dead code: not in the PC executable
void CExoDebugInternal::Assert(int line, char* file, const char* message)
{
    CExoString sAssert;

    if (message == NULL)
    {
        sAssert.Format("An assertion has failed:\n\n File: %s\n\n"
                       "Line #: %d\n\n", file, line);
    }
    else
    {
        sAssert.Format("An assertion has failed:\n\n File: %s\n\n"
                       "Line #: %d \n\n"
                       "Programmer says: %s\n\n", file, line, message);
    }

    FILE* pFile = fopen("Logs\\swcAsserts.txt", "at");

    if (pFile)
    {
        fprintf(pFile, sAssert.CStr());
        fclose(pFile);
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::FlushErrorFile()
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileOne->Flush();
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::FlushLogFile()
{
    if (m_bFilesOpen)
    {
        m_pLogFile->Flush();
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::FlushResourcesLogFile()
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileTwo->Flush();
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::FlushSoundLogFile()
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileThree->Flush();
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::FlushResourceTrackingFile()
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileFour->Flush();
    }
}
// Dead code: not in the PC executable
CExoFile* CExoDebugInternal::OpenLogFile(const CExoString& path, CExoString name)
{
    CExoString sFileName;
    CExoString sMode;
    CExoFile* pFile;

    sFileName.Format("LOGS:%s%s", path.CStr(), name.CStr());

    if (name == CExoString("Tracking"))
    {
        if (g_bExtendedResourceTracking)
        {
            pFile = new CExoFile(sFileName, 10, "a");
        }
        else
        {
            pFile = new CExoFile(sFileName, 10, "w");
        }
    }
    else
    {
        pFile = new CExoFile(sFileName, 10, "w");
    }

    return pFile;
}
// Dead code: not in the PC executable
void CExoDebugInternal::InitializeWarningFile()
{
    time_t tNow;
    char szHeader[256];

    time(&tNow);
    sprintf(szHeader,
            "\n--------------------------------------\n"
            "Messages for: %s"
            "--------------------------------------\n",
            ctime(&tNow));

    CExoString sHeader(szHeader);

    FILE* pFile = fopen("Logs\\swcWarnings.txt", "at");

    if (pFile)
    {
        fprintf(pFile, sHeader.CStr());
        fclose(pFile);
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::InitializeAssertFile()
{
    time_t tNow;
    char szHeader[256];

    time(&tNow);
    sprintf(szHeader,
            "\n--------------------------------------\n"
            "Messages for: %s"
            "--------------------------------------\n",
            ctime(&tNow));

    CExoString sHeader(szHeader);

    FILE* pFile = fopen("Logs\\swcAsserts.txt", "at");

    if (pFile)
    {
        fprintf(pFile, sHeader.CStr());
        fclose(pFile);
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::WriteToErrorFile(const CExoString& text)
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileOne->Write(text);
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::WriteToLogFile(const CExoString& text)
{
    if (m_bFilesOpen)
    {
        m_pLogFile->Write(text);
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::WriteToResourcesLogFile(const CExoString& text)
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileTwo->Write(text);
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::WriteToSoundLogFile(const CExoString& text)
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileThree->Write(text);
        FlushSoundLogFile();
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::WriteToResourceTrackingFile(const CExoString& text)
{
    if (m_bFilesOpen)
    {
        m_pAuxiliaryLogFileFour->Write(text);
        FlushResourceTrackingFile();
    }
}
// Dead code: not in the PC executable
void CExoDebugInternal::WriteResourceToScreen(const CExoString& text,
                                              int nColumn, int nRow,
                                              float fDuration)
{
    if (g_bDisplayServicedResources)
    {
        text.CStr();
    }
}
// PC 0x005EC2B0  Xbox 0x00135850
void CExoDebugInternal::Warning(int line, char* file, const char* message)
{
    CExoString sWarning;
    if (message == NULL)
    {
        sWarning.Format("A warning has occured:\n\n File: %s\n\n"
                        "Line #: %d\n\n"
                        "Press Abort to quit, Retry to debug, "
                        "or Ignore to continue",
                        file, line);
    }
    else
    {
        sWarning.Format("A warning has occured:\n\n File: %s\n\n"
                        "Line #: %d \n\n"
                        "Programmer says: %s\n\n"
                        "Press Abort to quit, Retry to debug, "
                        "or Ignore to continue",
                        file, line, message);
    }
    FILE* pFile = fopen("Logs\\swcWarnings.txt", "at");
    if (pFile)
    {
        fprintf(pFile, sWarning.CStr());
    }
    CExoString sLine;
    CExoString sComment;
    char* szFileName = strrchr(file, '\\');
    if (szFileName == NULL)
    {
        szFileName = file;
    }
    else
    {
        szFileName++;
    }
    sLine.Format("WARNING: %s(%d) Comment:", szFileName, line);
#ifdef _XBOX
    void AurPostString(char* szString, int nColumn, int nRow, float fDuration);
    AurPostString(sLine.CStr(), 7, 10, 5.0f);
    int nRow = 11;
#else
    sLine.CStr();
#endif
    if (message)
    {
        sComment = message;
        int nLength = sComment.GetLength();
        while (nLength != 0)
        {
            if (nLength <= 50)
            {
                sLine = sComment;
                sComment = "";
            }
            else
            {
                sLine = sComment.Left(50);
                int nBreak = 50;
                const char* szBreak;

                szBreak = strrchr(sLine.CStr(), ' ');
                if (szBreak)
                {
                    nBreak = szBreak - sLine.CStr();
                }
                szBreak = strrchr(sLine.CStr(), '\t');
                if (szBreak)
                {
                    nBreak = szBreak - sLine.CStr();
                }
                szBreak = strrchr(sLine.CStr(), '\r');
                if (szBreak)
                {
                    nBreak = szBreak - sLine.CStr();
                }

                sLine = sComment.Left(nBreak);
                sComment = sComment.Right(nLength - nBreak);
            }

#ifdef _XBOX
            AurPostString(sLine.CStr(), 7, nRow, 15.0f);
            nRow++;
#else
            sLine.CStr();
#endif
            nLength = sComment.GetLength();
        }
    }

    if (pFile)
    {
        fclose(pFile);
    }
}
// PC 0x005EC560  Xbox 0x00135B30
void CExoDebugInternal::GetCurrentTimestamp(CExoString& timestamp)
{
    struct _timeb tb;
    char szTimestamp[20];

    _ftime(&tb);
    sprintf(szTimestamp, "%.19s", ctime(&tb.time));
    timestamp.Format(szTimestamp);
}
// PC 0x005EC5A0  Xbox 0x00135B70
void CExoDebugInternal::WriteToScriptLogFile(const CExoString& text)
{
    if (m_bFilesOpen)
    {
        m_pScriptLogFile->Write(text);
    }
}
// PC 0x005EC5B0  Xbox 0x00135B80
void CExoDebugInternal::FlushScriptLogFile()
{
    if (m_bFilesOpen)
    {
        m_pScriptLogFile->Flush();
    }
}
// PC 0x0060E760
void CExoDebugInternal::OpenLogFiles(const CExoString& path)
{
}
// PC 0x005EC5C0  Xbox 0x00135B90
void CExoDebugInternal::CloseLogFiles()
{
    if (m_bFilesOpen)
    {
        if (m_pLogFile)
        {
            delete m_pLogFile;
            m_pLogFile = NULL;
        }
        if (m_pAuxiliaryLogFileOne)
        {
            delete m_pAuxiliaryLogFileOne;
            m_pAuxiliaryLogFileOne = NULL;
        }
        if (m_pAuxiliaryLogFileTwo)
        {
            delete m_pAuxiliaryLogFileTwo;
            m_pAuxiliaryLogFileTwo = NULL;
        }
        if (m_pAuxiliaryLogFileThree)
        {
            delete m_pAuxiliaryLogFileThree;
            m_pAuxiliaryLogFileThree = NULL;
        }
        if (m_pAuxiliaryLogFileFour)
        {
            delete m_pAuxiliaryLogFileFour;
            m_pAuxiliaryLogFileFour = NULL;
        }
        if (m_pScriptLogFile)
        {
            delete m_pScriptLogFile;
            m_pScriptLogFile = NULL;
        }
        m_bFilesOpen = FALSE;
    }
}
// PC 0x005EC680  Xbox 0x00135C50
CExoDebugInternal::~CExoDebugInternal()
{
    CloseLogFiles();
}
// Dead code: not in the PC executable
static void ExoTranslateStructuredException(unsigned int nCode, EXCEPTION_POINTERS* pExceptionPointers)
{
    if (std::uncaught_exception())
    {
        abort();
    }
    throw nCode;
}
// Dead code: not in the PC executable
static void ExoTerminate()
{
    abort();
}
// Dead code: not in the PC executable
void ExoInstallExceptionHandlers()
{
    _set_se_translator(ExoTranslateStructuredException);
    set_terminate(ExoTerminate);
    _set_new_mode(1);
}
