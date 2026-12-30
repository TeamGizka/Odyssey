///////////////////////////////////////////////////////////////////////////////
//  dsounderror.cpp
//
//  The report of a failed DirectSound call, and the reading of wave files.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

#define DEBUG_STRING_LENGTH         512
#define WAVE_FORMAT_SIZE            18
#define ALIGN_SAMPLES(nSize)        (((nSize) + 3) & ~3)

extern BOOL g_bNoSound;

// INFERRED: the executable keeps 512 unread zero bytes between exosoundbank and exomovieplayer, the place of this file;
// DSoundPrint writes a text of the same length. DEBT: the name, and that it is a text.
char g_szDebugText[DEBUG_STRING_LENGTH];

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

// PC 0x0067E0D0
HMMIO OpenWaveFile(const char* szFile, WAVEFORMATEX* pFormat, DWORD* pnSize)
{
    MMCKINFO cRiff;
    MMCKINFO cFormat;
    MMCKINFO cData;
    DWORD nSize;
    HMMIO hFile = mmioOpen((char*)szFile, NULL, MMIO_ALLOCBUF);
    cRiff.fccType = mmioStringToFOURCC("WAVE", 0);
    if (hFile == NULL)
        return NULL;
    if (mmioDescend(hFile, &cRiff, NULL, MMIO_FINDRIFF) == 0)
    {
        cFormat.ckid = mmioStringToFOURCC("fmt ", 0);
        mmioDescend(hFile, &cFormat, &cRiff, MMIO_FINDCHUNK);
        mmioRead(hFile, (HPSTR)pFormat, WAVE_FORMAT_SIZE);
        mmioAscend(hFile, &cFormat, 0);
        if (pFormat->wFormatTag == WAVE_FORMAT_PCM)
        {
            cData.ckid = mmioStringToFOURCC("data", 0);
            mmioDescend(hFile, &cData, &cRiff, MMIO_FINDCHUNK);
            if (cData.cksize != 0)
                nSize = ALIGN_SAMPLES(cData.cksize);
            *pnSize = nSize;
            return hFile;
        }
    }
    return NULL;
}

// PC 0x0067E1C0
char* LoadWaveFile(const char* szFile, WAVEFORMATEX* pFormat, DWORD* pnSize)
{
    char* pSamples = NULL;
    HANDLE hFile = CreateFile(szFile, GENERIC_READ, 0, NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
    if (hFile == INVALID_HANDLE_VALUE)
    {
        LPVOID pMessage;
        FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, GetLastError(),
            MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPTSTR)&pMessage, 0, NULL);
        OutputDebugString((LPCTSTR)pMessage);
        LocalFree(pMessage);
        return NULL;
    }
    DWORD nSizeHigh;
    DWORD nFileSize = GetFileSize(hFile, &nSizeHigh);
    char* pFile = (char*)malloc(nFileSize);
    DWORD nRead;
    BOOL bRead = ReadFile(hFile, pFile, nFileSize, &nRead, NULL);
    if (nFileSize != nRead)
    {
        if (bRead && nRead == 0)
            OutputDebugString("Sizein bigger than file\n");
        else
            OutputDebugString("Read Error\n");
        free(pFile);
        CloseHandle(hFile);
        return NULL;
    }
    CloseHandle(hFile);

    MMIOINFO cInfo;
    memset(&cInfo, 0, sizeof(cInfo));
    cInfo.pchBuffer = pFile;
    cInfo.fccIOProc = FOURCC_MEM;
    cInfo.cchBuffer = nFileSize;
    cInfo.adwInfo[0] = 0;
    HMMIO hWave = mmioOpen((char*)szFile, &cInfo, 0);
    MMCKINFO cRiff;
    MMCKINFO cFormat;
    MMCKINFO cData;
    DWORD nSize;
    cRiff.fccType = mmioStringToFOURCC("WAVE", 0);
    if (hWave == NULL)
    {
        free(pFile);
        return NULL;
    }
    if (mmioDescend(hWave, &cRiff, NULL, MMIO_FINDRIFF) == 0)
    {
        cFormat.ckid = mmioStringToFOURCC("fmt ", 0);
        mmioDescend(hWave, &cFormat, &cRiff, MMIO_FINDCHUNK);
        mmioRead(hWave, (HPSTR)pFormat, WAVE_FORMAT_SIZE);
        mmioAscend(hWave, &cFormat, 0);
        if (pFormat->wFormatTag == WAVE_FORMAT_PCM)
        {
            cData.ckid = mmioStringToFOURCC("data", 0);
            mmioDescend(hWave, &cData, &cRiff, MMIO_FINDCHUNK);
            DWORD nDataSize = cData.cksize;
            if (nDataSize != 0)
            {
                nSize = ALIGN_SAMPLES(nDataSize);
                pSamples = new char[nSize];
                memset(pSamples, 0, nSize);
                if (g_bNoSound != TRUE && pSamples != NULL)
                    mmioRead(hWave, pSamples, nDataSize);
            }
        }
    }
    mmioClose(hWave, 0);
    *pnSize = nSize;
    free(pFile);
    return pSamples;
}
