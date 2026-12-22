#include <stdio.h>
#include <windows.h>
#include <GL/gl.h>
#include "bink.h"
#include "mss.h"

HWND g_hMovieWnd;

#include "appmanager.h"
#include "aurinternal.h"
#include "aurrendergl.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "clientoptions.h"
#include "swguifade.h"
#include "exobase.h"
#include "exoresman.h"

#include "exomovieplayerinternal.h"
#include "swmain.h"

#define EXOMOVIEPLAYERINTERNAL_DEBUG 0
#define MOVIE_REFERENCE_WIDTH 800.0f
#define MOVIE_REFERENCE_HEIGHT 600.0f

template <class T> inline void TraceListRelease(CExoArrayList<T>*)
{
}

template <class T> inline void ExoArrayListReleased(CExoArrayList<T>* pList)
{
    TraceListRelease(pList);
}

// Dead code: not in the PC executable
void MovieSetUpProjection()
{
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
}
// PC 0x00404BD0 GOG 0x00404BD0
void AurOrtho(double dLeft, double dRight, double dBottom, double dTop,
              double dNear, double dFar)
{
    glOrtho(dLeft, dRight, dBottom, dTop, dNear, dFar);
}

// Dead code: not in the PC executable
void MovieSetUpAlphaTest()
{
    glAlphaFunc(GL_GREATER, 0.0f);
}

static CExoMoviePlayerInternal* g_pMoviePlayer;
// PC 0x00404F70 GOG 0x00404F70
LRESULT CALLBACK MovieMessageHandler(HWND hWnd, UINT nMsg, WPARAM wParam,
                                    LPARAM lParam)
{
    switch (nMsg)
    {
    case WM_ACTIVATEAPP:
        if (wParam == 0)
        {
            if (g_pMoviePlayer != NULL && g_pMoviePlayer->m_bShuttingDown == FALSE)
            {
                g_pMoviePlayer->OnDeactivation(0);
                g_pMoviePlayer->PauseMovie();
                g_pAppManager->GetClientExoApp()->PauseAllSoundsForMovieLostFocus();
            }
        }
        else
        {
            g_pAppManager->GetClientExoApp()->ResumeStreamMusicForMovie();
        }
        break;
    case WM_KEYDOWN:
        if (wParam == VK_ESCAPE && g_pMoviePlayer != NULL)
        {
            g_pMoviePlayer->CancelMovie(0, 0);
        }
        break;
    case WM_SYSKEYDOWN:
        if (wParam == VK_F4 && (lParam & (KF_ALTDOWN << 16)) != 0 &&
            g_hWnd != NULL)
        {
            PostMessageA(g_hWnd, WM_CLOSE, 0, 0);
        }
        break;
    case WM_SYSKEYUP:
        if (wParam == VK_RETURN && (lParam & (KF_ALTDOWN << 16)) != 0 &&
            g_pMoviePlayer != NULL)
        {
            g_pMoviePlayer->OnDeactivation(0);
            g_pMoviePlayer->PauseMovie();
            return 0;
        }
        break;
    case WM_LBUTTONDOWN:
        return 0;
    case WM_LBUTTONDBLCLK:
        return 0;
    case WM_RBUTTONDOWN:
        return 0;
    case WM_RBUTTONDBLCLK:
        return 0;
    case WM_LBUTTONUP:
        if (g_pMoviePlayer != NULL &&
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bReverseMouseButtons == FALSE)
            g_pMoviePlayer->CancelMovie(0, 0);
        return 0;
    case WM_RBUTTONUP:
        if (g_pMoviePlayer != NULL &&
            g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bReverseMouseButtons != FALSE)
            g_pMoviePlayer->CancelMovie(0, 0);
        return 0;
    case WM_MOVIE_WINDOWPOS_CHANGING:
        g_pMoviePlayer->WindowsPosChanging((WINDOWPOS*)lParam);
        delete (WINDOWPOS*)lParam;
        return 0;
    case WM_MOVIE_WINDOWPOS_CHANGED:
        g_pMoviePlayer->WindowsPosChanged((WINDOWPOS*)lParam);
        delete (WINDOWPOS*)lParam;
        return 0;
    }
    return DefWindowProcA(hWnd, nMsg, wParam, lParam);
}
// PC 0x004051E0 GOG 0x004051E0
BOOL CExoMoviePlayerInternal::StartMovie(const CExoString& sMovie)
{
    static BOOL bClassRegistered;
    WINDOWINFO wi;
    WNDCLASSA WndClass;
    HDIGDRIVER hDig;
    const char* pszMovie;
    int nMovieVolume;
    int nScaledWidth, nScaledHeight;
    HDC hDC;

    m_hMovieWnd = NULL;
    g_hMovieWnd = NULL;

    if (!bClassRegistered)
    {
        WndClass.style = 0;
        WndClass.lpfnWndProc = MovieMessageHandler;
        WndClass.cbClsExtra = 0;
        WndClass.cbWndExtra = 0;
        WndClass.hInstance = g_hInst;
        WndClass.hIcon = LoadIconA(g_hInst, (LPCSTR)0x65);
        WndClass.hCursor = LoadCursorA(NULL, (LPCSTR)0x7F00);
        WndClass.hbrBackground = NULL;
        WndClass.lpszMenuName = NULL;
        WndClass.lpszClassName = "SWMovieWindow";
        if (RegisterClassA(&WndClass) == 0)
        {
            LPSTR pszError;

            FormatMessageA(
                FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM |
                    FORMAT_MESSAGE_IGNORE_INSERTS,
                NULL, GetLastError(), 0x400, (LPSTR)&pszError, 0, NULL);
            MessageBoxA(NULL, pszError, "Error", MB_OK | MB_ICONINFORMATION);
            LocalFree(pszError);
            return FALSE;
        }
        bClassRegistered = TRUE;
    }

    m_bMoviePlaying = TRUE;
    wi.cbSize = sizeof(wi);
    if (!GetWindowInfo(g_hRenderWnd, &wi))
    {
        return FALSE;
    }

    RECT rcClient = wi.rcClient;

    m_hMovieWnd = CreateWindowExA(
        0, "SWMovieWindow", "SW Movie Player Window", WS_POPUP | WS_VISIBLE,
        rcClient.left, rcClient.top, rcClient.right - rcClient.left,
        rcClient.bottom - rcClient.top, g_hRenderWnd, NULL, g_hInst,
        NULL);
    g_hMovieWnd = m_hMovieWnd;
    SetCapture(g_hMovieWnd);
    g_pAurora->FullScreen();
    SetWindowLongA(m_hMovieWnd, GWL_STYLE, WS_POPUP | WS_CLIPCHILDREN);
    SetWindowPos(m_hMovieWnd, HWND_TOPMOST, rcClient.left, rcClient.top, rcClient.right - rcClient.left, rcClient.bottom - rcClient.top,
                 SWP_NOSIZE | SWP_FRAMECHANGED | SWP_NOCOPYBITS);

    m_nCurrentFrame = 0;
    if (m_bPaused == 0)
    {
        m_hBink = NULL;
    }

    pszMovie = strchr(sMovie.CStr(), '.');
    if (pszMovie == NULL)
    {
        m_sMovieFileName = sMovie;
        if (strchr(m_sMovieFileName.CStr(), ':') == NULL)
        {
            m_sMovieFileName.Format("MOVIES:%s", m_sMovieFileName.CStr());
        }
        m_sMovieFileName = g_pExoBase->m_pcExoAliasList->ResolveFileName(
            m_sMovieFileName, RESTYPE_BIK);
    }
    else
    {
        m_sMovieFileName = sMovie;
    }

    AIL_quick_handles(&hDig, NULL, NULL);
    BinkSoundUseMiles(hDig);

    if (m_bPaused == 0)
    {
        m_hBink = BinkOpen(m_sMovieFileName.CStr(), 0x8000000);
    }
    if (m_hBink == NULL)
    {
        CExoString sMessage;

        sMessage = "CExoMoviePlayerInternal::CExoMoviePlayerInternal()  Can't "
                   "open movie: ";
        sMessage = sMessage + m_sMovieFileName;
        ShutDown();
        m_bMoviePlaying = FALSE;
        return FALSE;
    }

    m_hBinkBuffer = NULL;
    m_hBinkBuffer = BinkBufferOpen(m_hMovieWnd, m_hBink->Width,
                                   m_hBink->Height, 0x5D000000);
    if (m_hBinkBuffer == NULL)
    {
        BinkClose(m_hBink);
        m_bMoviePlaying = FALSE;
        return FALSE;
    }

    nMovieVolume = g_pAppManager->GetClientExoApp()
                       ->GetClientOptions()
                       ->m_nMovieVolume;
    if (g_pAppManager->GetClientExoApp()->m_pcExoAppInternal
            ->m_bEvilEndingHackInProgress)
    {
        nMovieVolume = 0;
    }
    BinkSetVolume(m_hBink, 0, (nMovieVolume << 15) / 100);

    if ((rcClient.right - rcClient.left) != m_hBink->Width)
    {
        float fScale = (float)(rcClient.right - rcClient.left) / (float)m_hBink->Width;

        nScaledWidth = (int)(m_hBink->Width * fScale);
        nScaledHeight = (int)(m_hBink->Height * fScale);
        BinkBufferSetScale(m_hBinkBuffer, nScaledWidth, nScaledHeight);
        m_nVideoOffsetX = (rcClient.right - nScaledWidth - rcClient.left) / 2;
        m_nVideoOffsetY = (rcClient.bottom - nScaledHeight - rcClient.top) / 2;
    }
    else
    {
        m_nVideoOffsetX = (rcClient.right - m_hBink->Width - rcClient.left) / 2;
        m_nVideoOffsetY = (rcClient.bottom - m_hBink->Height - rcClient.top) / 2;
    }

    BinkBufferSetOffset(m_hBinkBuffer, m_nVideoOffsetX,
                        m_nVideoOffsetY);
    m_bMoviePlaying = TRUE;
    while (g_bSwappingBuffers == TRUE)
    {
        Sleep(1);
    }
    hDC = GetDC(g_hRenderWnd);
    PatBlt(hDC, 0, 0, g_nScreenWidth, g_nScreenHeight, BLACKNESS);
    ReleaseDC(g_hRenderWnd, hDC);
    ShowWindow(m_hMovieWnd, SW_SHOWNA);
    return TRUE;
}
// PC 0x00405E30 GOG 0x00405E00
CExoMoviePlayerInternal::CExoMoviePlayerInternal()
    : m_lstMovies(0),
      m_lstSkippable(0)
{
    m_sCurrentMovie = "";
    m_bMoviePlaying = FALSE;
    m_bExitRequested = FALSE;
    m_hWakeEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
    m_hWorkerThread = CreateThread(
        NULL, 0x8000,
        (LPTHREAD_START_ROUTINE)CExoMoviePlayerInternal::PlayMoviesAsync, this,
        0, (LPDWORD)&m_dwWorkerThreadId);
    m_nCurrentMovie = 0;
    m_bCancelMovie = FALSE;
    m_nCancelResult = 0;
    m_bDeactivated = 0;
    m_bToggleFullScreen = FALSE;
    m_bShuttingDown = FALSE;
    m_pFadePanel = NULL;
    m_hBinkBuffer = NULL;
    m_hBink = NULL;
    m_nFrameRate = 0;
    m_hMovieWnd = NULL;
    m_bPaused = 0;
}
// PC 0x00405B10 GOG 0x00405AE0
CExoMoviePlayerInternal::~CExoMoviePlayerInternal()
{
    DWORD dwExitCode;

    m_bExitRequested = 1;
    SetEvent(m_hWakeEvent);
    do
    {
        GetExitCodeThread(m_hWorkerThread, &dwExitCode);
    } while (dwExitCode == STILL_ACTIVE);
    CloseHandle(m_hWorkerThread);
    CloseHandle(m_hWakeEvent);

    if (m_pFadePanel != NULL)
    {
        delete m_pFadePanel;
        m_pFadePanel = NULL;
    }

    ShutDown();
}
// PC 0x00404C20 GOG 0x00404C20
int CExoMoviePlayerInternal::ShutDown()
{
    int nResult;
    HBINKBUFFER hBinkBuffer;
    BINKSUMMARY sum;

    nResult = (int)m_hBink;
    m_bShuttingDown = TRUE;
    if (nResult != 0)
    {
        BinkGetSummary(m_hBink, &sum);
        BinkPause(m_hBink, 1);
        if (m_bPaused == 0)
        {
            BinkClose(m_hBink);
            m_hBink = NULL;
        }
        hBinkBuffer = m_hBinkBuffer;
        if (hBinkBuffer != NULL)
        {
            BinkBufferClose(hBinkBuffer);
            m_hBinkBuffer = NULL;
        }
        nResult = DestroyWindow(m_hMovieWnd);
        m_hMovieWnd = NULL;
        g_hMovieWnd = NULL;
    }
    m_bShuttingDown = FALSE;
    return nResult;
}
// PC 0x00404C90 GOG 0x00404C90
void CExoMoviePlayerInternal::OnDeactivation(BOOL bToggleFullScreen)
{
    m_bDeactivated = 1;
    if (m_bToggleFullScreen == FALSE || bToggleFullScreen == TRUE)
        m_bToggleFullScreen = bToggleFullScreen;
}
// PC 0x00404CB0 GOG 0x00404CB0
int CExoMoviePlayerInternal::CancelMovie(int nResult, BOOL bForce)
{
    if (bForce == FALSE)
    {
        if (m_bMoviePlaying == TRUE)
        {
            if (m_bSkippable == FALSE)
            {
                m_nCancelResult = nResult;
                return nResult;
            }
        }
        else
        {
            m_nCancelResult = nResult;
            return 1;
        }
    }

    m_bCancelMovie = TRUE;
    m_nCancelResult = nResult;
    return nResult;
}
// PC 0x004056E0 GOG 0x004056E0
int CExoMoviePlayerInternal::RenderFrame(int nWait)
{
    MSG msg;
    BINKSUMMARY summary;

    if (m_hBink != NULL)
    {
        if (m_bPaused != 0)
        {
            UnpauseMovie();
        }
        while (m_hBink->Frames != m_hBink->FrameNum)
        {
            BinkDoFrame(m_hBink);
            if (BinkBufferLock(m_hBinkBuffer))
            {
                BinkCopyToBuffer(m_hBink, m_hBinkBuffer->Buffer,
                                 m_hBinkBuffer->BufferPitch,
                                 m_hBinkBuffer->Height, 0, 0,
                                 m_hBinkBuffer->SurfaceType);
                BinkBufferUnlock(m_hBinkBuffer);
            }
            BinkBufferBlit(m_hBinkBuffer, m_hBink->FrameRects,
                           BinkGetRects(m_hBink, m_hBinkBuffer->SurfaceType));
            BinkNextFrame(m_hBink);
            while (BinkWait(m_hBink) == 1)
            {
                Sleep(1);
                if (m_bPaused != 0)
                {
                    break;
                }
            }
            if (m_bCancelMovie == TRUE || m_bPaused != 0)
            {
                break;
            }
            while (PeekMessageA(&msg, NULL, 0, 0, PM_NOREMOVE))
            {
                if (!GetMessageA(&msg, NULL, 0, 0))
                {
                    break;
                }
                TranslateMessage(&msg);
                DispatchMessageA(&msg);
            }
        }
        BinkGetSummary(m_hBink, &summary);
    }
    return 0;
}
// Dead code: not in the PC executable
void CExoMoviePlayerInternal::ShowFrame(int nX, int nY, int nWidth, int nHeight)
{
    float fScaleX = 1.0f;
    float fScaleY = 1.0f;

    if (!g_pAurora->FullScreen())
    {
        fScaleX = (float)g_nScreenWidth / MOVIE_REFERENCE_WIDTH;
        fScaleY = (float)g_nScreenHeight / MOVIE_REFERENCE_HEIGHT;
    }
    glClear(GL_COLOR_BUFFER_BIT);
    glAlphaFunc(GL_ALWAYS, 0.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glDisable(GL_BLEND);
    AurOrtho(-fScaleY, fScaleY, -fScaleX, fScaleX, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    GLRender::RenderObjectsVTQuad(m_nVertexPool, 4);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    BinkNextFrame(m_hBink);
}
// PC 0x00404CF0 GOG 0x00404CF0
BOOL CExoMoviePlayerInternal::IsMoviePlaying()
{
    return m_bMoviePlaying;
}
// PC 0x00404D00 GOG 0x00404D00
void CExoMoviePlayerInternal::FinishMovie()
{
    ShutDown();
    m_bMoviePlaying = FALSE;
}
// PC 0x00405840 GOG 0x00405840
void CExoMoviePlayerInternal::ShowFadePanel()
{
    m_critSect.EnterCriticalSection();
    if (EXOMOVIEPLAYERINTERNAL_DEBUG)
    {
        EXOLOG("CExoMoviePlayerInternal::ShowFadePanel() movie %s\n", m_lstMovies[0].CStr());
    }
    if (m_pFadePanel == NULL)
    {
        m_pFadePanel = new CSWGuiFade(g_pAppManager->GetClientExoApp()->GetSWGuiManager());
        m_pFadePanel->m_vColor = Vector(0.0f, 0.0f, 0.0f);
    }
    g_pAppManager->GetClientExoApp()->GetSWGuiManager()->AddPanel(m_pFadePanel, CSWGuiManager::PANEL_MODE_MODAL, 1);
    m_pFadePanel->SetAlpha(1.0f);
    UpdateScreen(1.0f / 30.0f, 0, 1);
    m_critSect.LeaveCriticalSection();
}
// PC 0x00405940 GOG 0x00405940
void CExoMoviePlayerInternal::HideFadePanel()
{
    m_critSect.EnterCriticalSection();
    if (EXOMOVIEPLAYERINTERNAL_DEBUG)
    {
        EXOLOG("CExoMoviePlayerInternal::HideFadePanel() movie %s\n", m_lstMovies[0].CStr());
    }
    if (m_pFadePanel != NULL)
    {
        m_pFadePanel->SetAlpha(0.0f);
        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->RemovePanel(m_pFadePanel);
    }
    m_critSect.LeaveCriticalSection();
}
// PC 0x00404D20 GOG 0x00404D20
void CExoMoviePlayerInternal::WindowsPosChanging(WINDOWPOS* pWindowPos)
{
    if (m_hBinkBuffer != NULL)
    {
        S32 nX = pWindowPos->x;
        S32 nY = pWindowPos->y;
        BinkBufferCheckWinPos(m_hBinkBuffer, &nX, &nY);
        pWindowPos->x = nX;
        pWindowPos->y = nY;
    }
}
// PC 0x00404D60 GOG 0x00404D60
void CExoMoviePlayerInternal::WindowsPosChanged(WINDOWPOS*)
{
    if (m_hBinkBuffer != NULL)
        BinkBufferSetOffset(m_hBinkBuffer, m_nVideoOffsetX, m_nVideoOffsetY);

    WINDOWINFO wi;
    wi.cbSize = sizeof(wi);
    if (GetWindowInfo(g_hRenderWnd, &wi))
    {
        if (!MoveWindow(m_hMovieWnd, wi.rcClient.left, wi.rcClient.top,
                        wi.rcClient.right - wi.rcClient.left,
                        wi.rcClient.bottom - wi.rcClient.top, TRUE))
            GetLastError();
        HDC hDC = GetDC(g_hRenderWnd);
        PatBlt(hDC, 0, 0, g_nScreenWidth, g_nScreenHeight, BLACKNESS);
        ReleaseDC(g_hRenderWnd, hDC);
        ShowWindow(m_hMovieWnd, SW_SHOWNA);
    }
}
// PC 0x00404E20 GOG 0x00404E20
void CExoMoviePlayerInternal::PauseMovie()
{
    if (m_hBink != NULL && m_bPaused == 0)
    {
        m_bPaused = 1;
        BinkPause(m_hBink, 1);
    }
}
// PC 0x00404E40 GOG 0x00404E40
void CExoMoviePlayerInternal::UnpauseMovie()
{
    if (m_hBink != NULL && m_bPaused == 1)
    {
        m_bPaused = 0;
        BinkPause(m_hBink, 0);
    }
}
// PC 0x00404E60 GOG 0x00404E60
int CExoMoviePlayerInternal::GetNumberOfMoviesToPlay()
{
    return m_lstMovies.num;
}
// PC 0x00404E70 GOG 0x00404E70
int CExoMoviePlayerInternal::RestartMoviesAsync()
{
    SetThreadPriority(m_hWorkerThread, THREAD_PRIORITY_NORMAL);
    SetThreadPriority(m_hWorkerThread, THREAD_PRIORITY_NORMAL);
    m_bMoviePlaying = TRUE;
    return SetEvent(m_hWakeEvent);
}

// Dead code: not in the PC executable
double MovieGetFrameRate()
{
    if (g_pMoviePlayer == NULL || g_pMoviePlayer->m_hBink == NULL)
    {
        return -1.0;
    }
    return (double)(S32)g_pMoviePlayer->m_hBink->FrameRate /
           (double)(S32)g_pMoviePlayer->m_hBink->FrameRateDiv;
}
// PC 0x00405BF0 GOG 0x00405BC0
DWORD WINAPI CExoMoviePlayerInternal::PlayMoviesAsync(LPVOID pParam)
{
    CExoMoviePlayerInternal* self;
    int i;

    self = (CExoMoviePlayerInternal*)pParam;
    g_pMoviePlayer = self;
    if (self == NULL)
    {
        ExitThread(0);
    }

    WaitForSingleObject(self->m_hWakeEvent, INFINITE);
    while (self->m_bExitRequested == FALSE)
    {
        for (int nMovie = 0; nMovie < self->m_lstMovies.num; nMovie++)
        {
            self->m_lstMovies[nMovie] != "";
        }
        self->m_bSkippable = TRUE;
        for (i = 0; i < self->m_lstMovies.num; i++)
        {
            CExoString* pMovie = &self->m_lstMovies[i];
            if (*pMovie != "")
            {
                if (self->m_lstSkippable.num > 0)
                {
                    if (i < self->m_lstSkippable.num)
                        self->m_bSkippable = self->m_lstSkippable[i];
                    else
                        self->m_bSkippable = TRUE;
                }
                if (self->StartMovie(*pMovie) == 1)
                {
                    self->RenderFrame(1);
                    Sleep(5);
                    if (self->m_bDeactivated == 0)
                        self->m_lstMovies[i] = "";
                    self->FinishMovie();
                }
                if (self->m_bSkippable != FALSE)
                {
                    if (self->m_bCancelMovie == TRUE)
                    {
                        if (self->m_nCancelResult != 0)
                            break;
                        self->m_bCancelMovie = FALSE;
                    }
                }
                else
                    self->m_bCancelMovie = FALSE;
            }
        }
        if (self->m_bDeactivated == 0)
            self->m_lstMovies.SetSize(0);
        self->m_bCancelMovie = FALSE;
        self->m_nCancelResult = 0;
        self->m_bMoviePlaying = FALSE;
        if (self->m_bDeactivated == 1)
        {
            g_bMovieResolutionLocked = TRUE;
            if (self->m_bToggleFullScreen == TRUE)
            {
                if (g_pAurora->FullScreen() == 1)
                    PostMessageA(g_hRenderWnd, WM_MOVIE_MODE_ACTIVATE, 0, 0);
                else
                    PostMessageA(g_hRenderWnd, WM_MOVIE_MODE_ACTIVATE, 1, 0);
            }
            else
                PostMessageA(g_hRenderWnd, WM_ACTIVATEAPP, 0, 0);
            self->m_bToggleFullScreen = FALSE;
            self->m_bDeactivated = 0;
        }
        else
        {
            g_bMovieResolutionLocked = FALSE;
            PostMessageA(g_hRenderWnd, WM_MOVIE_RESTORE_RESOLUTION, 0, 0);
        }
        WaitForSingleObject(self->m_hWakeEvent, INFINITE);
    }
    ExitThread(0);
}
// PC 0x00405F10 GOG 0x00405EE0
int CExoMoviePlayerInternal::PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies,
                                        int nMode,
                                        const CExoArrayList<int>* pSkippable)
{
    SetThreadPriority(m_hWorkerThread, THREAD_PRIORITY_NORMAL);
    m_lstMovies = lstMovies;
    m_nPlaybackMode = nMode;
    if (pSkippable != NULL)
    {
        m_lstSkippable = *pSkippable;
    }
    else
    {
        m_lstSkippable.RemoveAll(0);
    }
    m_bMoviePlaying = TRUE;
    return SetEvent(m_hWakeEvent);
}

// Dead code: not in the PC executable
void MovieDumpQueue(const char* szFileName)
{
    if (g_pMoviePlayer == NULL)
    {
        return;
    }
    CExoArrayList<CExoString> lstMovies;
    g_pMoviePlayer->m_critSect.EnterCriticalSection();
    lstMovies = g_pMoviePlayer->m_lstMovies;
    g_pMoviePlayer->m_critSect.LeaveCriticalSection();
    FILE* pFile = fopen(szFileName, "w");
    if (pFile == NULL)
    {
        return;
    }
    for (int i = 0; i < lstMovies.num; i++)
    {
        fprintf(pFile, "%s", lstMovies[i].CStr());
        fprintf(pFile, "\n");
    }
    fclose(pFile);
}
