///////////////////////////////////////////////////////////////////////////////
//  lti_debug.cpp
//
//  The switches of the allocation log.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <string.h>
#include <dbghelp.h>
#include "Lti/RenderSystem.h"
#include "Lti/Lti_Debug.h"

#pragma comment(lib, "dbghelp.lib")

// The code of the exceptions the engine raises itself
#define LTI_EXCEPTION_CODE      0xA00

#define LTI_DEBUG_RULE          "============================================================================\n"

static CONTEXT s_cContext;
static HANDLE s_hProcess = NULL;
static HANDLE s_hThread = NULL;
static DWORD s_dwThreadId = 0;

// PC 0x005954B0
void LtiDebug_Init()
{
    s_hProcess = GetCurrentProcess();
    s_hThread = GetCurrentThread();
    s_dwThreadId = GetCurrentThreadId();
    HANDLE hProcess = s_hProcess;
    OSVERSIONINFO cVersion;
    cVersion.dwOSVersionInfoSize = sizeof(cVersion);
    if (GetVersionEx(&cVersion) && cVersion.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
        hProcess = (HANDLE)GetCurrentProcessId();
    SymSetOptions(SYMOPT_DEFERRED_LOADS | SYMOPT_LOAD_LINES);
    if (!SymInitialize(hProcess, NULL, TRUE))
        RenderSystem::Log("SymInitialize() fails!\n");
}

// PC 0x00595550
static void LtiDebug_DumpStack()
{
    int nFrames = 0;
    STACKFRAME64 cFrame;
    memset(&cFrame, 0, sizeof(cFrame));
    cFrame.AddrPC.Offset = s_cContext.Eip;
    cFrame.AddrPC.Mode = AddrModeFlat;
    cFrame.AddrFrame.Offset = s_cContext.Ebp;
    cFrame.AddrFrame.Mode = AddrModeFlat;
    cFrame.AddrStack.Offset = s_cContext.Esp;
    cFrame.AddrStack.Mode = AddrModeFlat;
    while (StackWalk64(IMAGE_FILE_MACHINE_I386, s_hProcess, s_hThread, &cFrame, &s_cContext, NULL, SymFunctionTableAccess64, SymGetModuleBase64, NULL))
    {
        DWORD64 dwAddress = cFrame.AddrPC.Offset;
        DWORD dwDisplacement;
        IMAGEHLP_LINE64 cLine;
        memset(&cLine, 0, sizeof(cLine));
        cLine.SizeOfStruct = sizeof(cLine);
        BOOL bLine = SymGetLineFromAddr64(s_hProcess, dwAddress, &dwDisplacement, &cLine);
        IMAGEHLP_MODULE64 cModule;
        memset(&cModule, 0, sizeof(cModule));
        cModule.SizeOfStruct = sizeof(cModule);
        if (SymGetModuleInfo64(s_hProcess, dwAddress, &cModule))
            RenderSystem::Log("  [%s]: ", cModule.ModuleName);
        else
            RenderSystem::Log("  [Unknown Module]: ");
        if (bLine)
            RenderSystem::Log("%s(%i)\n", cLine.FileName, cLine.LineNumber);
        else
            RenderSystem::Log("0x%016x\n", dwAddress);
        nFrames++;
    }
    if (nFrames == 0)
        RenderSystem::Log("  Unable to obtain call stack info.\n");
    RenderSystem::Log(LTI_DEBUG_RULE);
}

// PC 0x00595730
static void LtiDebug_DumpException(EXCEPTION_RECORD* pRecord)
{
    RenderSystem::Log("\n\n");
    RenderSystem::Log(LTI_DEBUG_RULE);
    RenderSystem::Log("Exception Handler Invoked!\n");
    RenderSystem::Log(LTI_DEBUG_RULE);
    RenderSystem::Log("Description:\n");
    switch (pRecord->ExceptionCode)
    {
        case EXCEPTION_ACCESS_VIOLATION:
            RenderSystem::Log("  Access Violation: ");
            if (pRecord->ExceptionInformation[0] == 0)
                RenderSystem::Log("Attempt to read address: 0x%08X\n", pRecord->ExceptionInformation[1]);
            else
                RenderSystem::Log("Attempt to write address: 0x%08X\n", pRecord->ExceptionInformation[1]);
            break;
        case LTI_EXCEPTION_CODE:
            RenderSystem::Log("  LTI Software Exception: %s\n", (const char*)pRecord->ExceptionInformation[0]);
            break;
        case EXCEPTION_FLT_DIVIDE_BY_ZERO:
            RenderSystem::Log("  Floating Point Divide-By-Zero\n");
            break;
        case EXCEPTION_INT_DIVIDE_BY_ZERO:
            RenderSystem::Log("  Integer Divide-By-Zero\n");
            break;
        default:
            RenderSystem::Log("  Unknown Exception: code=0x%08X\n", pRecord->ExceptionCode);
            break;
    }
    RenderSystem::Log(LTI_DEBUG_RULE);
}

static LtiDebugMemDelta* dbg_pMemDelta = NULL;
static bool dbg_bMemLog = false;
static int dbg_iHookRefs = 0;
// INFERRED: an unread 1 in the executable, between the input settings and the render device.
// DEBT: the name, the type and the file.
static int dbg_iLogLevel = 1;

// PC 0x00595850
bool LtiDebug_SetMemAllocDeltas(LtiDebugMemDelta* pDeltas)
{
    bool bWasActive = dbg_pMemDelta != NULL;
    bool bIsActive = pDeltas != NULL;
    dbg_pMemDelta = pDeltas;
    if (bWasActive != bIsActive)
    {
        if (bWasActive)
        {
            if (dbg_iHookRefs > 0)
                dbg_iHookRefs--;
        }
        else
        {
            dbg_iHookRefs++;
        }
    }
    return bWasActive;
}

// PC 0x00595890
bool LtiDebug_EnableAllocLogging(bool bEnable)
{
    bool bWasActive = dbg_bMemLog;
    dbg_bMemLog = bEnable;
    if (bWasActive != bEnable)
    {
        if (bWasActive)
        {
            if (dbg_iHookRefs > 0)
                dbg_iHookRefs--;
        }
        else
        {
            dbg_iHookRefs++;
        }
    }
    return bWasActive;
}

// PC 0x005958C0
int LtiDebug_HandleException(_EXCEPTION_POINTERS* pPointers)
{
    LtiDebug_DumpException(pPointers->ExceptionRecord);
    s_cContext = *pPointers->ContextRecord;
    RenderSystem::Log("Stack Dump:\n");
    LtiDebug_DumpStack();
    return pPointers->ExceptionRecord->ExceptionCode == LTI_EXCEPTION_CODE ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_CONTINUE_SEARCH;
}

void LtiDebug_Shutdown()
{
}

// The registers of a thread can only be read by another one, while it stands still
// INFERRED: the body. The order of the image's imports shows three more kernel32 names in unused code from here on,
// not which ones: SuspendThread, GetThreadContext and DuplicateHandle fit the name of this function
// DEBT: other builds attest the name and the place, their body is empty
DWORD WINAPI LtiContextThreadProc(void* pThread)
{
    SuspendThread((HANDLE)pThread);
    s_cContext.ContextFlags = CONTEXT_FULL;
    GetThreadContext((HANDLE)pThread, &s_cContext);
    ResumeThread((HANDLE)pThread);
    return 0;
}

// INFERRED: the body. The order of the image's imports shows FormatMessage and LocalFree first named about here
// DEBT: other builds attest the name and the place, their body is empty. OpenThread(s_dwThreadId) in place of
// DuplicateHandle gives the same imports, but Windows 98, which LtiDebug_Init supports, does not have it
void LtiDebug_LogStackTrace(const char* sMessage, const char* sFile, int nLine)
{
    char* szError;
    HANDLE hThread;
    DWORD dwThreadId;
    RenderSystem::Log("%s(%i): %s\n", sFile, nLine, sMessage);
    if (FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, GetLastError(),
                      MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPSTR)&szError, 0, NULL) != 0)
    {
        RenderSystem::Log("%s\n", szError);
        LocalFree(szError);
    }
    DuplicateHandle(s_hProcess, GetCurrentThread(), s_hProcess, &hThread, 0, FALSE, DUPLICATE_SAME_ACCESS);
    HANDLE hContextThread = CreateThread(NULL, 0, LtiContextThreadProc, hThread, 0, &dwThreadId);
    WaitForSingleObject(hContextThread, INFINITE);
    CloseHandle(hContextThread);
    CloseHandle(hThread);
    LtiDebug_DumpStack();
}

// A check of the debug build: nothing is left of it here
void LtiDebug_CheckMemory()
{
}
