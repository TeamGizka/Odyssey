#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "aurora.h"
#include "aurlist.h"
#include "aurrenderdx.h"
#include "Lti/RenderSystem.h"

class CAurInternal
{
public:
    virtual ~CAurInternal();
    virtual int FullScreen();
    virtual int Initialize(HWND hApplicationWindow, HWND hRenderWindow,
                           unsigned long nWidth, unsigned long nHeight,
                           unsigned char nBitsPerPixel,
                           unsigned long nRefreshRate, BOOL bFullScreen,
                           int nColorDepth, int nDepthBits) = 0;
    virtual bool GetValidMode(unsigned long* pnWidth, unsigned long* pnHeight,
                              unsigned char* pnBitsPerPixel,
                              unsigned long* pnRefreshRate, bool bSetMode);
    virtual int InitEditor(HWND hApplicationWindow, HWND hRenderWindow,
                           unsigned long nWidth, unsigned long nHeight,
                           unsigned char nBitsPerPixel,
                           unsigned long nRefreshRate, BOOL bFullScreen) = 0;
    virtual void Reshape(int nWidth, int nHeight) = 0;
    virtual void RestoreDesktopDisplayMode();
    virtual void RestoreAuroraDisplayMode();
    virtual void ShutDown(BOOL bReleaseRenderer) = 0;
};

CAurInternal* NewCAurora(); void DestroyCAurora();
void AurTextureRefreshAll(); void AurStringsFree(); void AurFreeFont();
void SetJadeCursor();
void AurRenderStrings();
int GetPerfTime();

extern bool bInD3dScene;
extern int g_nScreenWidth;
extern int g_nScreenHeight;

float DeltaT = 0.1f;
float FPS = 30.0f;
float ViewAngle = 45.0f;
const float clipnear = 0.1f;
const float clipfar = 50.0f;
int WindowActive = 1;

char* g_pWindowTitle;
int BindingActivated;
HWND aurlitehwnd;
static CAurInternal* g_pLiteAurora;
char comstring[512];
HGLRC hRC = NULL;
HDC hDC = NULL;
float GlobalTime = 0.0f;
int MouseXold = 0;
int MouseYold = 0;
int MouseLeft = 0;
int MouseRight = 0;
HWND hWnd = NULL;
HINSTANCE g_hInstance = NULL;
bool g_bReInitializing = false;
int entertext = 0;
int aurlite = 0;
int MouseX = g_nScreenWidth >> 1;
int MouseY = g_nScreenHeight >> 1;

class Binding
{
public:
    char m_cKey;
    char m_sCommand[256];
    BOOL m_bRepeat;
    BOOL m_bDown;

    Binding();
    ~Binding();
};

class TimeTrigger;

List<Binding*> bindings;
List<TimeTrigger*> timetriggers;

class TimeTrigger
{
public:
    TimeTrigger(float fTime, char* sCommand);
    ~TimeTrigger();

    float m_fTime;
    char m_sCommand[256];
};
// PC 0x005D9210
void CalcFPSDeltaT()
{
    static int start2;
    static int current;
    static int frame2;
    static int start;
    static int last;
    static int frame;
    static int timeinit;

    if (!timeinit)
    {
        frame = 0;
        start = last = GetPerfTime();
        timeinit = 1;
    }
    frame++;
    frame2++;
    current = GetPerfTime();

    double fElapsed = (current - start) * 0.001;
    double fFPS;
    if (fElapsed != 0.0)
    {
        fFPS = frame / fElapsed;
    }
    else
    {
        fFPS = -1.0;
    }
    if (fElapsed < 0.0 || (fElapsed > 2.0 && frame > 10))
    {
        start = start2;
        frame = frame2;
        start2 = GetPerfTime();
        frame2 = 0;
    }

    if (current == last)
    {
        DeltaT = 0.002f;
    }
    FPS = (float)fFPS;
    last = current;
    GlobalTime += DeltaT;
}

void ComputeMouseVector(int nX, int nY)
{
}

void Reshape(int nWidth, int nHeight)
{
    g_nScreenWidth = nWidth;
    g_nScreenHeight = nHeight;
    if (nWidth < 1)
    {
        nWidth = 1;
    }
    if (nHeight < 1)
    {
        nHeight = 1;
    }
    if (nWidth != 1 && nHeight != 1)
    {
        D3DRender::SetViewPort(0, 0, nWidth, nHeight);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_PERSPECTIVE);
        D3DRender::LoadMatrixIdentity();
        D3DRender::SetPerspectiveTransform(ViewAngle, (float)nWidth / nHeight, clipnear, clipfar);
        D3DRender::SetMatrixMode(Aurora::TRANSFORM_MODELVIEW);
        D3DRender::LoadMatrixIdentity();
    }
}

char* reshape(char* sArguments)
{
    static char sResult[256];

    Reshape(g_nScreenWidth, g_nScreenHeight);
    safesprintf(sResult, 256, "win=%dx%d fov=%2.0f clip=%4.3f,%4.1f", g_nScreenWidth, g_nScreenHeight,
                ViewAngle, clipnear, clipfar);
    return sResult;
}

void doconsole(char cKey)
{
    char sLine[1024];

    switch (cKey)
    {
    case '`':
        entertext = 0;
        comstring[0] = 0;
        AurPostString("", 0, 0, 5.0f);
        break;
    case '\b':
        if (comstring[0] != 0)
        {
            comstring[strlen(comstring) - 1] = 0;
        }
        break;
    case '\t':
        // The console that completed the line is not in the shipped game.
        safestrcpy(comstring, NULL, sizeof(comstring));
        AurPostString(NULL, 0, 1, 1.0f);
        break;
    case '\n':
    case '\r':
        entertext = 0;
        safesprintf(sLine, 1024, "* %s", comstring);
        AurPostString(sLine, 0, 0, 5.0f);
        // AurPostString(FuncInterp(comstring), 0, 1, 5.0f);
        AurPostString(NULL, 0, 1, 5.0f);
        break;
    default:
        {
            int nLength = min((int)strlen(comstring), 500);
            comstring[nLength] = cKey;
            comstring[nLength + 1] = 0;
        }
        break;
    }
}

Binding::Binding()
{
    m_cKey = 0;
    m_sCommand[0] = 0;
    bindings.Add(this);
    m_bRepeat = FALSE;
    m_bDown = FALSE;
}

Binding::~Binding()
{
    bindings.Remove(this);
}

Binding* FindBinding(char cKey)
{
    for (int i = 0; i < bindings.m_nCount; i++)
    {
        if (bindings[i]->m_cKey == cKey)
        {
            return bindings[i];
        }
    }
    return NULL;
}

// PC 0x005D97B0
void DoBindings()
{
    for (int i = 0; i < bindings.GetSize(); i++)
    {
        GetAsyncKeyState(bindings[i]->m_cKey);
        if (GetAsyncKeyState(bindings[i]->m_cKey))
        {
            if (bindings[i]->m_bRepeat || !bindings[i]->m_bDown)
            {
                BindingActivated = 0;
            }
            bindings[i]->m_bDown = TRUE;
        }
        else
        {
            bindings[i]->m_bDown = FALSE;
        }
    }
}

void unbindall()
{
    while (bindings.m_nCount)
    {
        Binding* pBinding = bindings[bindings.m_nCount - 1];
        if (pBinding)
        {
            delete pBinding;
        }
    }
}

TimeTrigger::TimeTrigger(float fTime, char* sCommand)
{
    int i;

    m_fTime = fTime;
    safestrcpy(m_sCommand, sCommand ? sCommand : "", sizeof(m_sCommand));
    for (i = 0; i < timetriggers.m_nCount; i++)
    {
        if (!(m_fTime > timetriggers[i]->m_fTime))
        {
            break;
        }
    }
    timetriggers.Insert(this, i);
}

TimeTrigger::~TimeTrigger()
{
    timetriggers.Remove(this);
}
// PC 0x005D9830
void DoTimeTriggers()
{
    while (timetriggers.m_nCount && timetriggers[0]->m_fTime < GlobalTime)
    {
        TimeTrigger* pTrigger = timetriggers[0];
        delete pTrigger;
        timetriggers.DelIndex(0);
    }
}

// PC 0x005D9320
LRESULT CALLBACK AurWndProc(HWND hWindow, UINT nMsg, WPARAM wParam, LPARAM lParam)
{
    static PAINTSTRUCT ps;

    switch (nMsg)
    {
    case WM_DESTROY:
        if (g_bReInitializing)
        {
            g_bReInitializing = false;
            return 0;
        }
        PostQuitMessage(0);
    case WM_SIZE:
        return 0;
    case WM_ACTIVATE:
        if (g_pLiteAurora != NULL)
        {
            if (wParam == 0)
            {
                WindowActive = 0;
                RenderSystem::Log("aurlite.cpp NULL #1!!!\n");
                ClipCursor(NULL);
                if (g_pLiteAurora->FullScreen())
                {
                    g_pLiteAurora->RestoreDesktopDisplayMode();
                    ShowWindow(hWindow, SW_MINIMIZE);
                }
            }
            else
            {
                RECT rect;
                WindowActive = 1;
                rect.top = 0;
                rect.left = 0;
                rect.right = RenderSystem::r_settings.m_nWidth;
                rect.bottom = RenderSystem::r_settings.m_nHeight;
                if (bInD3dScene)
                {
                    RenderSystem::Log("aurlite.cpp SET #1!!!\n");
                    if (!ClipCursor(&rect))
                    {
                        RenderSystem::Log("Unable to clip rect: (%i)\n", GetLastError());
                    }
                }
                if (g_pLiteAurora->FullScreen())
                {
                    ShowWindow(hWindow, SW_SHOWNORMAL);
                    g_pLiteAurora->RestoreAuroraDisplayMode();
                }
            }
        }
        return 0;
    case WM_PAINT:
        BeginPaint(hWindow, &ps);
        EndPaint(hWindow, &ps);
        return 0;
    case WM_CLOSE:
        exit(0);
    case WM_CHAR:
        return 0;
    case WM_SYSKEYDOWN:
        if (g_pLiteAurora != NULL && (lParam & (KF_ALTDOWN << 16)) && wParam == VK_RETURN)
        {
            char bFullScreen = g_pLiteAurora->FullScreen();
            g_bReInitializing = true;
            ReleaseDC(hWindow, hDC);
            g_pLiteAurora->ShutDown(TRUE);
            if (bFullScreen)
            {
                g_pLiteAurora->Initialize(hWindow, hWindow, g_nScreenWidth, g_nScreenHeight, 32, 60, FALSE, 32, 32);
            }
            else
            {
                g_pLiteAurora->Initialize(hWindow, hWindow, g_nScreenWidth, g_nScreenHeight, 32, 60, TRUE, 32, 32);
            }
            AurTextureRefreshAll();
            hDC = GetDC(hWindow);
            return 0;
        }
        break;
    case WM_LBUTTONDOWN:
        SetCapture(hWindow);
        MouseLeft = 1;
        return 0;
    case WM_RBUTTONDOWN:
        SetCapture(hWindow);
        MouseRight = 1;
        return 0;
    case WM_LBUTTONUP:
        MouseLeft = 0;
        if (!MouseRight)
        {
            ReleaseCapture();
        }
        return 0;
    case WM_RBUTTONUP:
        MouseRight = 0;
        if (!MouseLeft)
        {
            ReleaseCapture();
        }
        return 0;
    case WM_MOUSEMOVE:
        SetJadeCursor();
        return 0;
    }
    return DefWindowProc(hWindow, nMsg, wParam, lParam);
}
// PC 0x005D9640
HWND AurCreateWindow(char* sName, int nUnused, WNDPROC pWndProc)
{
    g_pWindowTitle = sName;
    if (g_hInstance == NULL)
    {
        WNDCLASS wc;
        g_hInstance = GetModuleHandle(NULL);
        wc.style = CS_OWNDC;
        wc.lpfnWndProc = pWndProc;
        wc.cbClsExtra = 0;
        wc.cbWndExtra = 0;
        wc.hInstance = g_hInstance;
        wc.hIcon = LoadIcon(g_hInstance, MAKEINTRESOURCE(101));
        wc.hCursor = NULL;
        wc.hbrBackground = NULL;
        wc.lpszMenuName = NULL;
        wc.lpszClassName = "JadeDirect3D";
        if (!RegisterClass(&wc))
        {
            MessageBox(NULL, "RegisterClass() failed:  Cannot register window class.", "Error", 0);
            return NULL;
        }
    }
    if (RenderSystem::r_settings.m_bWindowed)
    {
        if (aurlitehwnd == NULL)
        {
            hWnd = CreateWindowEx(0, "JadeDirect3D", sName,
                                  WS_OVERLAPPEDWINDOW | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
                                  0, 0, g_nScreenWidth, g_nScreenHeight, NULL, NULL, g_hInstance, NULL);
        }
        else
        {
            hWnd = aurlitehwnd;
        }
    }
    else
    {
        if (aurlitehwnd == NULL)
        {
            hWnd = CreateWindowEx(0, "JadeDirect3D", sName,
                                  WS_POPUP | WS_CLIPSIBLINGS | WS_CLIPCHILDREN,
                                  0, 0, g_nScreenWidth, g_nScreenHeight, NULL, NULL, g_hInstance, NULL);
        }
        else
        {
            hWnd = aurlitehwnd;
        }
    }
    if (hWnd == NULL)
    {
        MessageBox(NULL, "CreateWindow() failed:  Cannot create a window.", "Error", 0);
        return NULL;
    }
    g_pLiteAurora = NewCAurora();
    g_pLiteAurora->Initialize(hWnd, hWnd, g_nScreenWidth, g_nScreenHeight, 32, 60, FALSE, 32, 32);
    hDC = GetDC(hWnd);
    aurlite = 1;
    return hWnd;
}

void AurPrintStats()
{
    char sLine[1024];

    if (entertext)
    {
        safesprintf(sLine, 1024, "> %s", comstring);
        AurPostString(sLine, 0, 0, -5.0f);
    }
}

// PC 0x005D9900
int AurWindowUp()
{
    MSG msg;

    CalcFPSDeltaT();
    if (aurlitehwnd == NULL && PeekMessage(&msg, hWnd, 0, 0, PM_NOREMOVE))
    {
        do
        {
            if (!GetMessage(&msg, hWnd, 0, 0))
            {
                return 0;
            }
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        } while (PeekMessage(&msg, hWnd, 0, 0, PM_NOREMOVE));
    }
    DoTimeTriggers();
    if (!entertext && WindowActive)
    {
        DoBindings();
    }
    return 1;
}

void AurCloseWindow()
{
    while (bindings.m_nCount)
    {
        Binding* pBinding = bindings[bindings.m_nCount - 1];
        if (pBinding)
        {
            delete pBinding;
        }
    }
    AurStringsFree();
    AurFreeFont();
    aurlite = 0;
    DestroyCAurora();
    g_pLiteAurora = NULL;
    ReleaseDC(hWnd, hDC);
    DestroyWindow(hWnd);
}

void AurSwapBuffers()
{
    AurPrintStats();
    AurRenderStrings();
    D3DRender::cm_lpd3dDevice->Present(NULL, NULL, NULL, NULL);
}
