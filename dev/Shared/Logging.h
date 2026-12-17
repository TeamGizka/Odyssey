#ifndef LOGGING_H
#define LOGGING_H

#include "BaseClasses/ECString.h"
#include "Utilities.h"

namespace ECFileAccess
{
class FileAccess;
}

namespace Multithreading
{
class CriticalSection;
}

namespace EC
{

enum LogType
{
    LogType_Error = 0,
    LogType_Assert,
    LogType_Warning,
    LogType_FW_Logging,
    LogType_FW_FileAccess,
    LogType_FW_ResMan,
    LogType_FW_WorldDatabase,
    LogType_FW_Input,
    LogType_FW_Compression,
    LogType_FW_Memory,
    LogType_FW_MemoryHeap,
    LogType_FW_FiniteState,
    LogType_FW_AIManager,
    LogType_FW_GUI,
    LogType_FW_DADM,
    LogType_FW_Network,
    LogType_FW_Physics,
    LogType_FW_Pathfinding,
    LogType_FW_Compiler,
    LogType_FW_SniffTest,
    LogType_FW_Script,
    LogType_FW_Audio,
    LogType_FW_General,
    LogType_FW_GFF,
    LogType_FW_Netlayer,
    LogType_FW_Animation,
    LogType_FW_Graphics,
    LogType_Toolset_MainApplication,
    LogType_Toolset_PluginSystem,
    LogType_Combat,
    LogType_CombatDebug,
    LogType_Platform,
    LogType_GamesideAnimation,
    LogType_GameObjectUpdate,
    LogType_Dialog,
    LogType_SmartObjects,
    LogType_FacialAnimation,
    LogType_Environments,
    LogType_Profiling,
    LogType_Stats,
    LogType_ScriptClient,
    LogType_AreaTransition,
    LogType_LayoutStreaming,
    LogType_DialogLog,
    LogType_2DASystem,
    LogType_INISystem,
    LogType_OnlineFeatures,
    LogType_Plasma,
    LogType_Count,
    LogType_All = LogType_Count
};

}

class ECLog
{
public:
    enum
    {
        MESSAGE_LENGTH = 1024,
        DEFAULT_MAX_LINES = 65000,
        DEFAULT_MAX_FILES = 4
    };

    ECLog();
    ~ECLog();

    ECBase::ECString GetLogTypeName(unsigned int a_nLogType);
    void CloseLogFile();
    void EnableLogType(unsigned short a_nLogType, bool a_bEnable);
    void DisableLogType(unsigned short a_nLogType);
    void SetReportPath(const ECBase::ECString& a_sPath);
    void OpenLogFile();
    void WriteLine(const wchar_t* a_szFile, int a_nLine, short a_nLogType, const wchar_t* a_szMessage, bool a_bFlush);
    void SetLogFile(const ECBase::ECString& a_sName, unsigned char a_nMaxFiles, unsigned int a_nMaxLines);
    void Write(const wchar_t* a_szFile, int a_nLine, unsigned short a_nLogType, const wchar_t* a_szFormat, ...);
    void WriteNoFlush(const wchar_t* a_szFile, int a_nLine, unsigned short a_nLogType, const wchar_t* a_szFormat, ...);
    void ReadSettings();

    static const wchar_t* s_aszLogTypeNames[EC::LogType_Count];

    ECBase::ECString                 m_sName;
    ECBase::ECString                 m_sDirectory;
    ECFileAccess::FileAccess*        m_pFile;
    unsigned int                     m_nLineCount;
    unsigned int                     m_nMaxLines;
    unsigned char                    m_nFileIndex;
    unsigned char                    m_nMaxFiles;
    bool                             m_bOverwrite;
    wchar_t                          m_szMessage[MESSAGE_LENGTH];
    bool                             m_abLogTypes[EC::LogType_Count];
    bool                             m_bEnabled;
    bool                             m_bLogToDebugger;
    bool                             m_bLogToConsole;
    bool                             m_bLogTime;
    bool                             m_bAnsi;
    Multithreading::CriticalSection* m_pCriticalSection;
    bool                             m_bAppendFileNLine;
    unsigned int                     m_nStartTime;
    unsigned int                     m_nLastFlushTime;
};

#define EC_SOURCE_FILE _CRT_WIDE(__FILE__)

// The trace tool takes the message while it is connected; otherwise it goes to the log file.
#define ECLOG(a_eLogType, a_szFormat, ...) \
    if (Utilities::IsDejaConnected()) \
    { \
    } \
    else if (Utilities::GetUtilities() != NULL) \
        Utilities::GetLog()->Write(EC_SOURCE_FILE, __LINE__, a_eLogType, a_szFormat, __VA_ARGS__)

// Asserts and checked log calls are compiled out of the shipped build.
#define EC_ASSERT(a_bCondition, a_szMessage, ...)
#define EC_LOG(a_eLogType, a_szMessage, ...)

#endif // LOGGING_H
