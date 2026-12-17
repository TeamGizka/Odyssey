#ifndef UTILITIES_H
#define UTILITIES_H

#include "BaseClasses/ECString.h"

class ECLog;
class ECRandInternal;
class UniqueIDGenerator;
class FileNameAliasing;

namespace Multithreading
{
class CriticalSection;
}

class Utilities
{
public:
    enum
    {
        StringTable_Count = 49
    };

    struct StringEntry
    {
        unsigned int     m_nID;
        unsigned int     m_nFlags;
        ECBase::ECString m_sValue;
    };

    Utilities();
    ~Utilities();

    static Utilities* GetUtilities();
    static UniqueIDGenerator* GetUniqueIDGenerator();
    static ECLog* GetLog();
    static unsigned __int64 GetTimeStamp();
    static void BeginProfile(int nCategory);
    static void EndProfile(int nCategory);
    static FileNameAliasing* GetFileNameAliasing();
    static ECRandInternal* GetRandom();
    static bool IsDejaConnected();

    UniqueIDGenerator* GetUniqueIDGeneratorInternal();
    ECLog* GetLogInternal();
    ECRandInternal* GetRandomInternal();
    FileNameAliasing* GetFileNameAliasingInternal();
    unsigned __int64 GetTimeStampInternal();
    bool IsShuttingDown();

    void LaunchApplication(const ECBase::ECString& a_sApplication, const ECBase::ECString& a_sCommandLine, bool a_bQuit);

    static Utilities* s_pUtilities;

private:
    void InitializeProfiling();
    void InitializeTimer();

    UniqueIDGenerator*               m_pUniqueIDGenerator;
    ECLog*                           m_pLog;
    ECRandInternal*                m_pRandom;
    unsigned __int64                 m_nTimerFrequency;
    FileNameAliasing*                m_pFileNameAliasing;
    StringEntry*                     m_apStringTable[StringTable_Count];
    Multithreading::CriticalSection* m_pCriticalSection;
    bool                             m_bShuttingDown;
};

class UniqueIDGenerator
{
public:
    UniqueIDGenerator();

private:
    unsigned int m_nNextID;
};

#endif // UTILITIES_H
