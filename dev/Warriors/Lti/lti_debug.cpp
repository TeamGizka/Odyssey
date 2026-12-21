///////////////////////////////////////////////////////////////////////////////
//  lti_debug.cpp
//
//  The switches of the allocation log.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <string.h>
#include <dbghelp.h>
#include "Lti/RenderSystem.h"

// The code of the exceptions the engine raises itself
#define LTI_EXCEPTION_CODE      0xA00

#define LTI_DEBUG_RULE          "============================================================================\n"

struct LtiDebugMemDelta;

static CONTEXT s_cContext;
static HANDLE s_hProcess;
static HANDLE s_hThread;
static DWORD s_dwThreadId;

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
    STACKFRAME64 cFrame;
    memset(&cFrame, 0, sizeof(cFrame));
    cFrame.AddrPC.Offset = s_cContext.Eip;
    cFrame.AddrPC.Mode = AddrModeFlat;
    cFrame.AddrFrame.Offset = s_cContext.Ebp;
    cFrame.AddrFrame.Mode = AddrModeFlat;
    cFrame.AddrStack.Offset = s_cContext.Esp;
    cFrame.AddrStack.Mode = AddrModeFlat;
    int nFrames = 0;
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
            RenderSystem::Log("0x%016x\n", (DWORD)dwAddress);
        nFrames++;
    }
    if (nFrames == 0)
        RenderSystem::Log("  Unable to obtain call stack info.\n");
    RenderSystem::Log(LTI_DEBUG_RULE);
}

// PC 0x00595730
static void LtiDebug_HandleException(EXCEPTION_RECORD* pRecord)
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

static LtiDebugMemDelta* s_pMemDeltas = 0;
static bool s_bAllocLogging = false;
static int s_nAllocHooks = 0;

// PC 0x00595850
bool LtiDebug_SetMemAllocDeltas(LtiDebugMemDelta* pDeltas)
{
    bool bWasActive = s_pMemDeltas != 0;
    bool bIsActive = pDeltas != 0;
    s_pMemDeltas = pDeltas;
    if (bWasActive != bIsActive)
    {
        if (bWasActive)
        {
            if (s_nAllocHooks > 0)
                s_nAllocHooks--;
        }
        else
        {
            s_nAllocHooks++;
        }
    }
    return bWasActive;
}

// PC 0x00595890
bool LtiDebug_EnableAllocLogging(bool bEnable)
{
    bool bWasActive = s_bAllocLogging;
    s_bAllocLogging = bEnable;
    if (bWasActive != bEnable)
    {
        if (bWasActive)
        {
            if (s_nAllocHooks > 0)
                s_nAllocHooks--;
        }
        else
        {
            s_nAllocHooks++;
        }
    }
    return bWasActive;
}

// PC 0x005958C0
int LtiDebug_ExceptionFilter(_EXCEPTION_POINTERS* pPointers)
{
    LtiDebug_HandleException(pPointers->ExceptionRecord);
    s_cContext = *pPointers->ContextRecord;
    RenderSystem::Log("Stack Dump:\n");
    LtiDebug_DumpStack();
    return pPointers->ExceptionRecord->ExceptionCode == LTI_EXCEPTION_CODE ? EXCEPTION_CONTINUE_EXECUTION : EXCEPTION_CONTINUE_SEARCH;
}

void LtiDebug_Shutdown()
{
}

// A check of the debug build: nothing is left of it here
void LtiDebug_CheckMemory()
{
}
