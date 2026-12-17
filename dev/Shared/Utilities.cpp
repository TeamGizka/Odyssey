#include <windows.h>
#include <string.h>
#include "Utilities.h"
#include "Logging.h"
#include "BaseClasses/FileNameAliasing.h"
#include "BaseClasses/ECRandInternal.h"
#include "Synchronization/CriticalSection.h"

using ECBase::ECString;

Utilities* Utilities::s_pUtilities = NULL;

DWORD ECBase::GetTickCount()
{
    return ::GetTickCount();
}

// PC 0x004BFF10
void Utilities::InitializeTimer()
{
    LARGE_INTEGER nFrequency;
    if (QueryPerformanceFrequency(&nFrequency) == TRUE)
    {
        m_nTimerFrequency = nFrequency.QuadPart;
    }
}

// PC 0x004BFF40
unsigned __int64 Utilities::GetTimeStampInternal()
{
    LARGE_INTEGER nCounter;
    if (QueryPerformanceCounter(&nCounter) == TRUE)
    {
        return (unsigned __int64)(nCounter.QuadPart * 1000000) / m_nTimerFrequency;
    }
    return 0;
}

// PC 0x004BFF90
bool Utilities::IsShuttingDown()
{
    return m_bShuttingDown;
}

// PC 0x004BFFA0
UniqueIDGenerator* Utilities::GetUniqueIDGenerator()
{
    if (s_pUtilities != NULL)
    {
        return s_pUtilities->GetUniqueIDGeneratorInternal();
    }
    return NULL;
}

// PC 0x004BFFC0
Utilities* Utilities::GetUtilities()
{
    return s_pUtilities;
}

// PC 0x004BFFD0
ECLog* Utilities::GetLog()
{
    if (s_pUtilities != NULL)
    {
        return s_pUtilities->GetLogInternal();
    }
    return NULL;
}

// PC 0x004BFFF0
unsigned __int64 Utilities::GetTimeStamp()
{
    if (s_pUtilities != NULL)
    {
        return s_pUtilities->GetTimeStampInternal();
    }
    return 0;
}

// PC 0x004C0010
FileNameAliasing* Utilities::GetFileNameAliasing()
{
    if (s_pUtilities != NULL)
    {
        return s_pUtilities->GetFileNameAliasingInternal();
    }
    return NULL;
}

// PC 0x004C0030
ECRandInternal* Utilities::GetRandom()
{
    if (s_pUtilities != NULL)
    {
        return s_pUtilities->GetRandomInternal();
    }
    return NULL;
}

// PC 0x004C0050
Utilities::Utilities()
{
    InitializeProfiling();
    m_bShuttingDown = false;
    m_pLog = new ECLog();
    m_pUniqueIDGenerator = new UniqueIDGenerator();
    InitializeTimer();
    m_pFileNameAliasing = new FileNameAliasing();
    for (int i = 0; i < StringTable_Count; i++)
    {
        m_apStringTable[i] = NULL;
    }
    m_pRandom = new ECRandInternal();
    m_pCriticalSection = new Multithreading::CriticalSection(true, 0);
}

// PC 0x004C01A0
Utilities::~Utilities()
{
    if (m_pUniqueIDGenerator != NULL)
    {
        delete m_pUniqueIDGenerator;
        m_pUniqueIDGenerator = NULL;
    }
    if (m_pLog != NULL)
    {
        delete m_pLog;
        m_pLog = NULL;
    }
    if (m_pFileNameAliasing != NULL)
    {
        delete m_pFileNameAliasing;
        m_pFileNameAliasing = NULL;
    }
    for (int i = 0; i < StringTable_Count; i++)
    {
        if (m_apStringTable[i] != NULL)
        {
            delete m_apStringTable[i];
            m_apStringTable[i] = NULL;
        }
    }
    if (m_pRandom != NULL)
    {
        delete m_pRandom;
        m_pRandom = NULL;
    }
    if (m_pCriticalSection != NULL)
    {
        delete m_pCriticalSection;
        m_pCriticalSection = NULL;
    }
}

bool Utilities::IsDejaConnected()
{
    return false;
}

// PC 0x004C0260
void Utilities::LaunchApplication(const ECString& a_sApplication, const ECString& a_sCommandLine, bool a_bQuit)
{
    STARTUPINFOW aStartupInfo;
    PROCESS_INFORMATION aProcessInformation;
    memset(&aStartupInfo, 0, sizeof(aStartupInfo));
    aStartupInfo.cb = sizeof(aStartupInfo);
    memset(&aStartupInfo, 0, sizeof(aProcessInformation));
    wchar_t* szCommandLine = new wchar_t[a_sCommandLine.size() + 1];
    wcscpy(szCommandLine, a_sCommandLine.c_str());
    szCommandLine[a_sCommandLine.size()] = L'\0';
    if (CreateProcessW(a_sApplication.c_str(), szCommandLine, NULL, NULL, FALSE, 0, NULL, NULL, &aStartupInfo, &aProcessInformation) && a_bQuit)
    {
        PostQuitMessage(0);
    }
    delete[] szCommandLine;
}

// PC 0x004621C0
UniqueIDGenerator* Utilities::GetUniqueIDGeneratorInternal()
{
    return m_pUniqueIDGenerator;
}

// PC 0x00A222A0
ECLog* Utilities::GetLogInternal()
{
    return m_pLog;
}

// PC 0x007B51E0
ECRandInternal* Utilities::GetRandomInternal()
{
    return m_pRandom;
}

// PC 0x0096BDF0
FileNameAliasing* Utilities::GetFileNameAliasingInternal()
{
    return m_pFileNameAliasing;
}

void Utilities::BeginProfile(int nCategory)
{
}

void Utilities::EndProfile(int nCategory)
{
}
