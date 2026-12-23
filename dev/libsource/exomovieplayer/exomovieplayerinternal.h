#ifndef _EXOMOVIEPLAYERINTERNAL_H_
#define _EXOMOVIEPLAYERINTERNAL_H_

#ifdef _XBOX
#include <xtl.h>
#include <xmv.h>
#include "bink.h"
#else
#include <windows.h>
#include "bink.h"
#endif
#include "exobase.h"

class CSWGuiFade;

#ifdef _XBOX

class CExoMoviePlayerInternal
{
public:
    CExoMoviePlayerInternal();
    ~CExoMoviePlayerInternal();

    int Initialize(void* pParam);
    void CancelMovie();
    BOOL IsMoviePlaying();
    BOOL StartMovie(const CExoString& sMovie);
    int PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies, int nMode);
    void ShowFadePanel();
    void HideFadePanel(BOOL bWait);
    void SetFadeMsg(unsigned long nStrRef);

private:
    friend DWORD WINAPI AsyncPlayThreadProc(LPVOID pParam);
    void RenderFrame(int nWait);
    void FinishMovie();
    void ShutDown();

public:

    enum { FADE_PANEL_HOLD_TIME = 4000 };
    enum { NUM_FRAME_BUFFERS = 2 };

    struct CMovieFrameBuffer
    {
        D3DTexture* m_pTexture;
        D3DSurface* m_pSurface;
    };

    BOOL m_bExitRequested;
    HANDLE m_hWakeEvent;
    CExoArrayList<CExoString> m_lstMovies;
    BOOL m_bCancelMovie;
    int m_nPlaybackMode;
    XMVDecoder* m_pDecoder;
    XMVVIDEO_DESC m_VideoDesc;
    CExoString m_sCurrentMovie;
    BOOL m_bMoviePlaying;
    int m_nCurrentMovie;
    HANDLE m_hWorkerThread;
    unsigned long m_dwWorkerThreadId;
    CExoCriticalSection m_critSect;
    CSWGuiFade* m_pFadePanel;
    unsigned long m_nFinishTime;
    CMovieFrameBuffer m_aFrameBuffers[NUM_FRAME_BUFFERS];
    HBINK m_hBink;
};
#else
class CExoMoviePlayerInternal
{
public:
    CExoMoviePlayerInternal();
    ~CExoMoviePlayerInternal();

    int ShutDown();
    void OnDeactivation(BOOL bToggleFullScreen);
    int CancelMovie(int nResult, BOOL bForce);
    BOOL IsMoviePlaying();
    BOOL StartMovie(const CExoString& sMovie);
    BOOL PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies, int nMode,
                    const CExoArrayList<int>* lstSkippable);
    void ShowFadePanel();
    void HideFadePanel();

    void WindowsPosChanging(WINDOWPOS* pWindowPos);
    void WindowsPosChanged(WINDOWPOS* pWindowPos);
    int GetNumberOfMoviesToPlay();
    BOOL RestartMoviesAsync();
    void PauseMovie();
    void UnpauseMovie();

    void AddMovie(const CExoString& sMovie) { m_lstMovies.Add(sMovie); }

private:
    friend DWORD WINAPI AsyncPlayThreadProc(LPVOID pParam);

    BOOL RenderFrame(int nWait);
    void ShowFrame(int nX, int nY, int nWidth, int nHeight);
    void FinishMovie();

public:
    BOOL m_bExitRequested;
    HANDLE m_hWakeEvent;
    CExoArrayList<CExoString> m_lstMovies;
    BOOL m_bCancelMovie;
    int m_nCancelResult;
    BOOL m_bDeactivated;
    BOOL m_bToggleFullScreen;
    BOOL m_bShuttingDown;
    CExoString m_sCurrentMovie;
    BOOL m_bMoviePlaying;
    int m_nCurrentMovie;
    HANDLE m_hWorkerThread;
    unsigned long m_dwWorkerThreadId;
    CExoCriticalSection m_critSect;
    CSWGuiFade* m_pFadePanel;
    HBINK m_hBink;
    HBINKBUFFER m_hBinkBuffer;
    HWND m_hMovieWnd;
    char m_aUnmapped54[12];
    int m_nCurrentFrame;
    BOOL m_bPaused;
    CExoString m_sMovieFileName;
    int m_nFrameRate;
    unsigned long m_anUnmapped74[2];
    unsigned long m_nVertexPool;
    unsigned long m_nUnmapped80;
    int m_nVideoOffsetX;
    int m_nVideoOffsetY;
    int m_nPlaybackMode;
    CExoArrayList<int> m_lstSkippable;
    BOOL m_bSkippable;
};
#endif

#endif
