#include <windows.h>
#include <shlobj.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "Logging.h"
#include "BaseClasses/FileAccess.h"
#include "Synchronization/CriticalSection.h"
#include "ResMan/IniFile.h"

using namespace ECBase;
using namespace ECFileAccess;
using namespace EC;

static wchar_t s_szReportPath[MAX_PATH];
static wchar_t s_szLogFilePath[MAX_PATH];

// PC 0x004BF0B0
ECString ECLog::GetLogTypeName(unsigned int a_nLogType)
{
    if (a_nLogType < LogType_Count)
    {
        return ECString(s_aszLogTypeNames[a_nLogType]);
    }
    ECString sName;
    sName.Format(L"%d", a_nLogType);
    return sName;
}

// PC 0x004BF180
void ECLog::CloseLogFile()
{
    m_pCriticalSection->Lock(INFINITE);
    if (m_pFile != NULL)
    {
        delete m_pFile;
        m_pFile = NULL;
    }
    m_pCriticalSection->Unlock();
}

// PC 0x004BF1C0
void ECLog::EnableLogType(unsigned short a_nLogType, bool a_bEnable)
{
    m_pCriticalSection->Lock(INFINITE);
    if (a_nLogType <= LogType_Plasma)
    {
        m_abLogTypes[(short)a_nLogType] = a_bEnable;
    }
    else if (a_nLogType == LogType_All)
    {
        memset(m_abLogTypes, a_bEnable, LogType_Count);
    }
    m_abLogTypes[LogType_Assert] = true;
    m_pCriticalSection->Unlock();
}

// PC 0x004BF220
void ECLog::DisableLogType(unsigned short a_nLogType)
{
    m_pCriticalSection->Lock(INFINITE);
    EnableLogType(a_nLogType, false);
    m_pCriticalSection->Unlock();
}

// PC 0x004BF250
ECLog::~ECLog()
{
    if (m_pFile != NULL)
    {
        m_pFile->Flush();
        delete m_pFile;
        m_pFile = NULL;
    }
    if (m_pCriticalSection != NULL)
    {
        delete m_pCriticalSection;
        m_pCriticalSection = NULL;
    }
}

// PC 0x004BF300
void ECLog::SetReportPath(const ECString& a_sPath)
{
    unsigned int nLength = a_sPath.length();
    if (nLength > MAX_PATH)
    {
        nLength = MAX_PATH;
    }
    wcsncpy(s_szReportPath, a_sPath.c_str(), nLength);
}

// PC 0x004BF3D0
void ECLog::OpenLogFile()
{
    if (m_bEnabled)
    {
        m_pCriticalSection->Lock(INFINITE);
        if (m_pFile != NULL)
        {
            delete m_pFile;
            m_pFile = NULL;
        }
        m_nFileIndex = 1;
        ECString sFileName = m_sDirectory + m_sName + L'_' + (int)m_nFileIndex + L".log";
        m_pFile = new FileAccess(sFileName, AccessType_Write, OPEN_ALWAYS, AccessPattern_Default);
        if (m_pFile != NULL && m_pFile->IsOpen())
        {
            m_pFile->SetOffset(FILE_END, 0);
        }
        unsigned int nLength = sFileName.length();
        if (nLength > MAX_PATH)
        {
            nLength = MAX_PATH;
        }
        wcsncpy(s_szLogFilePath, sFileName.c_str(), nLength);
        if (m_pFile != NULL)
        {
            if (!m_pFile->IsOpen())
            {
                delete m_pFile;
                m_pFile = NULL;
            }
            else
            {
                ECString sHeader(ECString::s_sEmptyString);
                if (!m_bAnsi)
                {
                    m_pFile->WriteByteOrderMark();
                }
                __time64_t nTime;
                _time64(&nTime);
                sHeader = _wctime64(&nTime);
                sHeader = sHeader.SubString(0, sHeader.length() - 1);
                sHeader += L"\r\n================================================================================";
                sHeader += L"\r\nLEVEL\tMESSAGE";
                sHeader += L"\r\n";
                if (m_bAnsi)
                {
                    size_t nConverted = 0;
                    size_t nSize = (wcslen(sHeader.c_str()) + 1) * sizeof(wchar_t);
                    char* szHeader = (char*)malloc(nSize);
                    wcstombs_s(&nConverted, szHeader, nSize, sHeader.c_str(), nSize);
                    m_pFile->Write(szHeader, 1, strlen(szHeader));
                    free(szHeader);
                }
                else
                {
                    m_pFile->Write(sHeader, sHeader.length());
                }
            }
        }
        m_nLineCount = 0;
        m_pCriticalSection->Unlock();
    }
}

// PC 0x004BF790
void ECLog::WriteLine(const wchar_t* a_szFile, int a_nLine, short a_nLogType, const wchar_t* a_szMessage, bool a_bFlush)
{
    if (m_bEnabled && m_pFile != NULL)
    {
        if (m_nLineCount > m_nMaxLines)
        {
            OpenLogFile();
        }
        ECString sLogType = GetLogTypeName(a_nLogType);
        wchar_t szFileLine[MAX_PATH];
        szFileLine[0] = 0;
        wchar_t szLine[MESSAGE_LENGTH];
        _snwprintf(szLine, MESSAGE_LENGTH - 1, L"%ls\t%ls%ls\r\n", sLogType.c_str(), a_szMessage, szFileLine);
        if (m_bAnsi)
        {
            size_t nConverted = 0;
            size_t nSize = (wcslen(szLine) + 1) * sizeof(wchar_t);
            char* szAnsiLine = (char*)malloc(nSize);
            wcstombs_s(&nConverted, szAnsiLine, nSize, szLine, nSize);
            m_pFile->Write(szAnsiLine, 1, strlen(szAnsiLine));
            free(szAnsiLine);
        }
        else
        {
            unsigned int nLength = wcslen(szLine);
            m_pFile->Write(ECString(szLine), nLength);
        }
        if (a_bFlush)
        {
            m_pFile->Flush();
        }
    }
}

// PC 0x004BF960
void ECLog::SetLogFile(const ECString& a_sName, unsigned char a_nMaxFiles, unsigned int a_nMaxLines)
{
    if (a_sName.length() > 0 && a_nMaxFiles > 0)
    {
        m_nMaxFiles = a_nMaxFiles;
        m_nFileIndex = 0;
        if (a_nMaxLines > 0)
        {
            m_nMaxLines = a_nMaxLines;
        }
        m_sName = a_sName;
        OpenLogFile();
    }
}

// PC 0x004BF9A0
void ECLog::Write(const wchar_t* a_szFile, int a_nLine, unsigned short a_nLogType, const wchar_t* a_szFormat, ...)
{
    if (a_nLogType <= LogType_All && m_abLogTypes[(short)a_nLogType])
    {
        m_pCriticalSection->Lock(INFINITE);
        m_szMessage[0] = 0;
        if (a_szFormat != NULL)
        {
            va_list args;
            va_start(args, a_szFormat);
            _vsnwprintf(m_szMessage, MESSAGE_LENGTH, a_szFormat, args);
            va_end(args);
        }
        WriteLine(a_szFile, a_nLine, a_nLogType, m_szMessage, true);
        m_pCriticalSection->Unlock();
    }
}

// PC 0x004BFA20
void ECLog::WriteNoFlush(const wchar_t* a_szFile, int a_nLine, unsigned short a_nLogType, const wchar_t* a_szFormat, ...)
{
    if (a_nLogType <= LogType_All && m_abLogTypes[(short)a_nLogType])
    {
        m_pCriticalSection->Lock(INFINITE);
        m_szMessage[0] = 0;
        if (a_szFormat != NULL)
        {
            va_list args;
            va_start(args, a_szFormat);
            _vsnwprintf(m_szMessage, MESSAGE_LENGTH, a_szFormat, args);
            va_end(args);
        }
        WriteLine(a_szFile, a_nLine, a_nLogType, m_szMessage, false);
        m_pCriticalSection->Unlock();
    }
}

// PC 0x004BFAA0
void ECLog::ReadSettings()
{
    if (!Utilities::IsDejaConnected())
    {
        ECString sValue;
        IniFile iniFile;
        for (unsigned int i = 0; i < LogType_Count; i++)
        {
            if (iniFile.ReadString(sValue, ECString(L".\\ECLog.ini"), ECString(L"LogTypes"), ECString(s_aszLogTypeNames[i])))
            {
                m_abLogTypes[i] = sValue.AsINT() > 0;
            }
        }
        if (iniFile.ReadString(sValue, ECString(L".\\ECLog.ini"), ECString(L"Format"), ECString(L"AppendFileNLine")))
        {
            m_bAppendFileNLine = sValue.AsINT() > 0;
        }
    }
}

// PC 0x004BFD00
ECLog::ECLog()
{
    m_nStartTime = ECBase::GetTickCount();
    m_nMaxLines = DEFAULT_MAX_LINES;
    m_nLineCount = 0;
    m_nFileIndex = 0;
    m_bOverwrite = false;
    m_pFile = NULL;
    m_bAppendFileNLine = true;
    m_nMaxFiles = DEFAULT_MAX_FILES;
    m_nLastFlushTime = 0;
    m_bEnabled = true;
    m_bLogToConsole = false;
    m_bLogToDebugger = false;
    m_bLogTime = false;
    m_bAnsi = false;
    memset(m_abLogTypes, true, LogType_Count);
    if (!Utilities::IsDejaConnected())
    {
        m_abLogTypes[LogType_GamesideAnimation] = false;
        m_abLogTypes[LogType_Combat] = false;
        m_abLogTypes[LogType_CombatDebug] = false;
        m_abLogTypes[LogType_FW_Animation] = false;
        m_abLogTypes[LogType_GameObjectUpdate] = false;
        m_abLogTypes[LogType_FW_Script] = false;
        m_abLogTypes[LogType_FW_GFF] = false;
        m_abLogTypes[LogType_FW_Pathfinding] = false;
        m_abLogTypes[LogType_FW_GUI] = false;
        m_abLogTypes[LogType_Stats] = false;
        m_abLogTypes[LogType_LayoutStreaming] = false;
        m_abLogTypes[LogType_2DASystem] = false;
        m_abLogTypes[LogType_Plasma] = false;
    }
    m_abLogTypes[LogType_DialogLog] = true;
    wchar_t szPath[MAX_PATH];
    wchar_t szDirectory[MAX_PATH];
    if (SHGetFolderPathW(NULL, CSIDL_PERSONAL, NULL, 0, szPath) != S_OK)
    {
        swprintf(szDirectory, L"..\\Logs\\");
    }
    else
    {
        swprintf(szDirectory, L"%ls\\BioWare\\Dragon Age\\Logs\\", szPath);
    }
    m_sDirectory = ECString(szDirectory);
    m_sName = L"DragonAge";
    ReadSettings();
    m_pCriticalSection = new Multithreading::CriticalSection(true, 0);
}
