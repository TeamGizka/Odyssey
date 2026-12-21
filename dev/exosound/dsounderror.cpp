///////////////////////////////////////////////////////////////////////////////
//  dsounderror.cpp
//
//  The report of a failed DirectSound call.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <stdarg.h>
#include <stdio.h>

#define DEBUG_STRING_LENGTH         512

// PC 0x0067DEB0
void DSoundPrint(const char* szFormat, ...)
{
    char szText[DEBUG_STRING_LENGTH];
    va_list pArgs;
    va_start(pArgs, szFormat);
    _vsnprintf(szText, sizeof(szText) - 1, szFormat, pArgs);
    va_end(pArgs);
    OutputDebugString(szText);
}

// PC 0x0067DEF0
void DSoundError(HRESULT hResult, char* szFile, int nLine)
{
    const char* szError;
    switch (hResult)
    {
        case DS_NO_VIRTUALIZATION:
            return;
        case DSERR_NOINTERFACE:
            szError = "DSERR_NOINTERFACE: The requested COM interface is not available.";
            break;
        case DSERR_GENERIC:
            szError = "DSERR_GENERIC: An undetermined error occurred inside the DirectSound subsystem.";
            break;
        case DSERR_ACCESSDENIED:
            szError = "DSERR_ACCESSDENIED: The request failed because access was denied.";
            break;
        case DSERR_NOAGGREGATION:
            szError = "DSERR_NOAGGREGATION: The object does not support aggregation.";
            break;
        case DSERR_OUTOFMEMORY:
            szError = "DSERR_OUTOFMEMORY: The DirectSound subsystem could not allocate sufficient memory to complete the caller's request.";
            break;
        case DSERR_ALLOCATED:
            szError = "DSERR_ALLOCATED: The request failed because resources, such as a priority level, were already in use by another caller.";
            break;
        case DSERR_INVALIDPARAM:
            szError = "DSERR_INVALIDPARAM: An invalid parameter was passed to the returning function.";
            break;
        case DSERR_CONTROLUNAVAIL:
            szError = "DSERR_CONTROLUNAVAIL: The buffer control (volume, pan, and so on) requested by the caller is not available.";
            break;
        case DSERR_PRIOLEVELNEEDED:
            szError = "DSERR_PRIOLEVELNEEDED: The caller does not have the priority level required for the function to succeed.";
            break;
        case DSERR_INVALIDCALL:
            szError = "DSERR_INVALIDCALL: This function is not valid for the current state of this object.";
            break;
        case DSERR_BADFORMAT:
            szError = "DSERR_BADFORMAT: The specified wave format is not supported.";
            break;
        case DSERR_ALREADYINITIALIZED:
            szError = "DSERR_ALREADYINITIALIZED: The object is already initialized.";
            break;
        case DSERR_BUFFERLOST:
            szError = "DSERR_BUFFERLOST: The buffer memory has been lost and must be restored.";
            break;
        case DSERR_NODRIVER:
            szError = "DSERR_NODRIVER: No sound driver is available for use, or the given GUID is not a valid DirectSound device ID.";
            break;
        case DSERR_OTHERAPPHASPRIO:
            szError = "DSERR_OTHERAPPHASPRIO: Another application has a higher priority level, preventing this call from succeeding.";
            break;
        case DSERR_UNINITIALIZED:
            szError = "DSERR_UNINITIALIZED: The IDirectSound8::Initialize method has not been called or has not been called successfully before other methods were called.";
            break;
        case DSERR_BUFFERTOOSMALL:
            szError = "DSERR_BUFFERTOOSMALL: The buffer size is not great enough to enable effects processing.";
            break;
        case DSERR_OBJECTNOTFOUND:
            szError = "DSERR_OBJECTNOTFOUND: The requested object was not found.";
            break;
        case DSERR_DS8_REQUIRED:
            szError = "DSERR_DS8_REQUIRED: A DirectSound object of class CLSID_DirectSound8 or later is required for the requested functionality. For more information, see IDirectSound8.";
            break;
        case DS_OK:
            szError = "DS_OK: The method succeeded.";
            break;
        case DSERR_UNSUPPORTED:
            szError = "Unknown";
            break;
        default:
            szError = "Unknown";
            break;
    }
    DSoundPrint("DS Error: [%s], line %d: %s (%08x)\r\n", szFile, nLine, szError, hResult);
}
