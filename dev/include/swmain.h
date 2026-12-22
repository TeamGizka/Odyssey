#ifndef __SWMAIN_H__
#define __SWMAIN_H__

#if defined(_WIN32) && !defined(_XBOX)
#include <windows.h>
#else
#include "platform.h"
#endif

#define WM_MOVIE_WINDOWPOS_CHANGING (WM_USER + 7)
#define WM_MOVIE_WINDOWPOS_CHANGED (WM_USER + 8)
#define WM_MOVIE_MODE_ACTIVATE (WM_USER + 9)
#define WM_MOVIE_RESTORE_RESOLUTION (WM_USER + 10)

extern BOOL g_bMovieResolutionLocked;

extern BOOL g_bAllowWindowedMode;

extern int enablemodelrequest;

extern BOOL g_bShowIndicator;

extern float DeltaT;
extern BOOL g_bRenderWindowActive;

extern BOOL g_bDisableSound;
extern bool g_bVODebugEnabled;

extern BOOL g_bEnableCombatDebugging;

extern int NPCTurbo;

extern int g_nHackAlignment;
enum { HACK_ALIGNMENT_DISABLED = -1 };

void UpdateScreen(float fElapsed, BOOL bRunWorld, BOOL bSkipRender);
void SetWindowTitle();
#ifdef _XBOX
void messagepump(int nUnused = 0);
#else
void messagepump();
#endif
void SetClearColor(char* sColor);
#ifndef _XBOX
const char* DumpLogCounters(char* sBuffer);
#endif
class CExoString;
extern int g_fullScreenDesired;
extern CExoString g_sBuildNumber;
extern BOOL g_bDo3DGUIs;
void HandleLoadError(unsigned long nError);
extern float displayFPS;
extern HINSTANCE g_hInst;
extern int g_nScreenWidth;
extern int g_nScreenHeight;
extern HWND g_hRenderWnd;
extern HWND g_hWnd;
extern CExoString g_sGameName;
extern CExoString g_sVersionNumber;
extern CExoString g_sCopyrightInfo;
extern BOOL g_bSwappingBuffers;
extern BOOL g_bDisableSound;

#ifdef _XBOX
char* DumpLogCounters(char* sBuffer);
#endif

#endif
