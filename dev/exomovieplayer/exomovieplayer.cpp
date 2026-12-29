///////////////////////////////////////////////////////////////////////////////
//  exomovieplayer.cpp
//
//  Plays the Bink movies: each frame goes to a texture that is drawn over the
//  screen, and the loading screen shows the subtitles.
///////////////////////////////////////////////////////////////////////////////

#include <d3d9.h>
#include <d3dx9.h>
#include "exobase.h"
#include "exo2da.h"
#include "exotlktable.h"
#include "xbinput.h"
#include "Lti/RenderSystem.h"
#include "Lti\Dx9_State.h"
#include "Lti/SettingsSerializer.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurrenderdx.h"
#include "../Warriors/cappbase.h"
#include "../Warriors/ccampaign.h"
#include "../Warriors/cplayercreature.h"
#include "../Warriors/cgameoptions.h"
#include "../Warriors/cguimanager.h"
#include "../Warriors/cinputtypemanager.h"
#include "../Warriors/controllerrumble.h"
#include "../Warriors/cpanelloadingscreen.h"
#include "exomovieplayer.h"

///////////////////////////////////////////////////////////////////////////////
//  What the player uses of the Bink library
///////////////////////////////////////////////////////////////////////////////

struct BINK
{
    unsigned long Width;
    unsigned long Height;
    unsigned long Frames;
    unsigned long FrameNum;                 // the frame to come, from 1
};
typedef BINK* HBINK;
typedef void* (__stdcall *BINKSNDSYSOPEN)(unsigned long nParam);

#define BINKSNDTRACK                    0x4000      // the sound tracks are chosen
#define BINKSURFACEYUY2                 13
#define BINKCOPYALL                     0x80000000

extern "C"
{
__declspec(dllimport) HBINK __stdcall BinkOpen(const char* szName, unsigned long nFlags);
__declspec(dllimport) void __stdcall BinkClose(HBINK pBink);
__declspec(dllimport) char* __stdcall BinkGetError();
__declspec(dllimport) long __stdcall BinkDoFrame(HBINK pBink);
__declspec(dllimport) void __stdcall BinkNextFrame(HBINK pBink);
__declspec(dllimport) long __stdcall BinkWait(HBINK pBink);
__declspec(dllimport) long __stdcall BinkPause(HBINK pBink, long bPause);
__declspec(dllimport) long __stdcall BinkCopyToBuffer(HBINK pBink, void* pBuffer, long nPitch, unsigned long nHeight, unsigned long nX, unsigned long nY, unsigned long nFlags);
__declspec(dllimport) long __stdcall BinkSetSoundSystem(BINKSNDSYSOPEN pOpen, unsigned long nParam);
__declspec(dllimport) void __stdcall BinkSetSoundTrack(unsigned long nNumTracks, unsigned long* pTracks);
__declspec(dllimport) void __stdcall BinkSetVolume(HBINK pBink, unsigned long nTrack, long nVolume);
__declspec(dllimport) void* __stdcall BinkOpenDirectSound(unsigned long nParam);
__declspec(dllimport) long __stdcall BinkDX9SurfaceType(void* pSurface);
}

unsigned long SOUNDAPI_GetDirectSound();
extern bool g_ShuttingDown;
extern int g_nScreenWidth;
extern int g_nScreenHeight;

///////////////////////////////////////////////////////////////////////////////
//  The resources of the frame
///////////////////////////////////////////////////////////////////////////////

#define MOVIE_VERTEX_FORMAT             (D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1)
#define NUM_MOVIE_VERTICES              4

#define MOVIE_ERROR_FAILED              -1
#define MOVIE_ERROR_OPENING_FILE        1
#define MOVIE_ERROR_NOT_BINK            72260

#define MOVIE_SOUND_DELAY               100         // ms the sound has to stop or start
#define MOVIE_LISTENER_VOLUME           1.0f
#define GAME_LISTENER_VOLUME            0.9f
#define MOVIE_VOLUME_LOUD               0.8         // above it the sound is amplified
#define MOVIE_VOLUME_AMPLIFY            1.2
#define BINK_FULL_VOLUME                32768.0

#define STRREF_SKIP_MOVIE               34145

struct MovieVertex
{
    D3DXVECTOR4 m_vPosition;
    D3DCOLOR m_nColor;
    D3DXVECTOR2 m_vTexture;
};

DWORD g_dwShowFrameShader1 = MOVIE_VERTEX_FORMAT;
DWORD g_dwShowFrameShader2 = D3DFVF_XYZRHW | D3DFVF_DIFFUSE;
DWORD CExoMoviePlayer::cm_dwRenderFrameVertexShader = MOVIE_VERTEX_FORMAT;
static D3DFORMAT s_eMovieFormat = D3DFMT_YUY2;

int g_FlagsOverride = 0;
IDirect3DVertexBuffer9* g_BinkVB1 = NULL;
IDirect3DTexture9* g_BinkTex = NULL;
BOOL CExoMoviePlayer::m_bRenderedFrame = FALSE;
RenderSettings g_rSettingsSave;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

void DestroyMovieResources()
{
    if (g_BinkVB1)
    {
        g_BinkVB1->Release();
        g_BinkVB1 = NULL;
    }
    if (g_BinkTex)
    {
        g_BinkTex->Release();
        g_BinkTex = NULL;
    }
}

// PC 0x0067E420
static int CopyMovieFrame(HBINK pBink, unsigned long nSurfaceType)
{
    if (g_FlagsOverride)
        nSurfaceType = g_FlagsOverride;
    BinkDoFrame(pBink);
    if (g_BinkTex == NULL)
        return 0;
    D3DLOCKED_RECT cLocked;
    g_BinkTex->LockRect(0, &cLocked, NULL, 0);
    int nSkipped = BinkCopyToBuffer(pBink, cLocked.pBits, cLocked.Pitch, pBink->Height, 0, 0, nSurfaceType);
    g_BinkTex->UnlockRect(0);
    return nSkipped;
}

// PC 0x0067E490
void CreateMovieResources(unsigned int nMovieWidth, unsigned int nMovieHeight)
{
    if (g_BinkVB1 == NULL)
    {
        HRESULT hResult = D3DRender::cm_lpd3dDevice->CreateVertexBuffer(NUM_MOVIE_VERTICES * sizeof(MovieVertex), D3DUSAGE_DYNAMIC | D3DUSAGE_WRITEONLY, g_dwShowFrameShader1, D3DPOOL_DEFAULT, &g_BinkVB1, NULL);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }

    // The frames

    if (g_BinkTex == NULL)
    {
        HRESULT hResult = D3DRender::cm_lpd3dDevice->CreateTexture(nMovieWidth, nMovieHeight, 1, 0, s_eMovieFormat, D3DPOOL_MANAGED, &g_BinkTex, NULL);
        if (FAILED(hResult))
        {
            // The card may not know the packed colors
            if (s_eMovieFormat != D3DFMT_R5G6B5)
            {
                s_eMovieFormat = D3DFMT_R5G6B5;
                hResult = D3DRender::cm_lpd3dDevice->CreateTexture(nMovieWidth, nMovieHeight, 1, 0, s_eMovieFormat,
                                                                   D3DPOOL_MANAGED, &g_BinkTex, NULL);

                RenderSystem::LogError(hResult, __FILE__, __LINE__);
                if (g_BinkTex)
                {
                    IDirect3DSurface9* pSurface = NULL;
                    if (g_BinkTex->GetSurfaceLevel(0, &pSurface) == D3D_OK)
                        g_FlagsOverride = BinkDX9SurfaceType(pSurface);
                    pSurface->Release();
                }
            }
        }
    }
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0067E7B0
static void DrawMovieFrame(int nLeft, HBINK pBink, int nTop, int nFrameWidth, int nFrameHeight)
{
    RECT cScreen;
    RECT cWindow;
    cWindow.left = 0;
    cWindow.top = 0;
    cWindow.right = g_nScreenWidth;
    cWindow.bottom = g_nScreenHeight;
    cScreen.left = nLeft;
    cScreen.top = nTop;
    cScreen.right = nLeft + nFrameWidth;
    cScreen.bottom = nTop + nFrameHeight;
    IntersectRect(&cScreen, &cScreen, &cWindow);

    DWORD nAlphaTest = Dx9State::RenderStates[D3DRS_ALPHATESTENABLE];
    DWORD nAlphaBlend = Dx9State::RenderStates[D3DRS_ALPHABLENDENABLE];
    DWORD nSourceBlend = Dx9State::RenderStates[D3DRS_SRCBLEND];
    DWORD nDestBlend = Dx9State::RenderStates[D3DRS_DESTBLEND];
    DWORD nDepthTest = Dx9State::RenderStates[D3DRS_ZENABLE];
    Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    Dx9State::SetRenderState(D3DRS_ZENABLE, FALSE);
    D3DRender::cm_lpd3dDevice->SetTexture(0, g_BinkTex);
    Dx9State::SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1);
    Dx9State::SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP);
    Dx9State::SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP);

    MovieVertex* pVertex;
    HRESULT hResult = g_BinkVB1->Lock(0, 0, (void**)&pVertex, D3DLOCK_DISCARD);
    if (!RenderSystem::LogError(hResult, __FILE__, __LINE__))
    {
        pVertex->m_vPosition = D3DXVECTOR4(cScreen.left - 0.5f, cScreen.top - 0.5f, 0.0f, 1.0f);
        pVertex->m_nColor = 0xFFFFFFFF;
        pVertex->m_vTexture = D3DXVECTOR2((double)(1.0f / pBink->Width), (double)(1.0f / pBink->Height));
        pVertex++;
        pVertex->m_vPosition = D3DXVECTOR4(cScreen.right + 0.5f, cScreen.top - 0.5f, 0.0f, 1.0f);
        pVertex->m_nColor = 0xFFFFFFFF;
        pVertex->m_vTexture = D3DXVECTOR2(1.0f - 1.0f / pBink->Width, (double)(1.0f / pBink->Height));
        pVertex++;
        pVertex->m_vPosition = D3DXVECTOR4(cScreen.left - 0.5f, cScreen.bottom + 0.5f, 0.0f, 1.0f);
        pVertex->m_nColor = 0xFFFFFFFF;
        pVertex->m_vTexture = D3DXVECTOR2((double)(1.0f / pBink->Width), 1.0f - 1.0f / pBink->Height);
        pVertex++;
        pVertex->m_vPosition = D3DXVECTOR4(cScreen.right + 0.5f, cScreen.bottom + 0.5f, 0.0f, 1.0f);
        pVertex->m_nColor = 0xFFFFFFFF;
        pVertex->m_vTexture = D3DXVECTOR2(1.0f - 1.0f / pBink->Width, 1.0f - 1.0f / pBink->Height);
        g_BinkVB1->Unlock();

        D3DRender::cm_lpd3dDevice->SetFVF(g_dwShowFrameShader1);
        Dx9State::SetStreamSource(0, g_BinkVB1, 0, sizeof(MovieVertex));





        hResult = D3DRender::cm_lpd3dDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
        RenderSystem::LogError(hResult, __FILE__, __LINE__);
    }

    // The subtitles
    D3DRender::cm_lpd3dDevice->SetFVF(g_dwShowFrameShader2);
    Dx9State::SetRenderState(D3DRS_ZENABLE, FALSE);
    Dx9State::SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    Dx9State::SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA);
    Dx9State::SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    Dx9State::SetRenderState(D3DRS_ALPHATESTENABLE, FALSE);
    if (g_pAppBase->GetGuiManager()->GetLoadingScreen() && g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer && g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer->IsMoviePlaying())
    {
        CExoMoviePlayer* pPlayer = g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer;
        if (pPlayer->CheckRenderSubtitle(pBink->FrameNum))
        {
            pPlayer = g_pAppBase->GetGuiManager()->GetLoadingScreen()->m_pMoviePlayer;
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->UpdateSubtitle(pPlayer->m_pSubtitles[pPlayer->m_nSubtitle].m_sText);
        }
        else
        {
            CExoString sEmpty("");
            g_pAppBase->GetGuiManager()->GetLoadingScreen()->UpdateSubtitle(sEmpty);
        }
    }
    Dx9State::SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_MODULATE);
    Dx9State::SetRenderState(D3DRS_ALPHATESTENABLE, nAlphaTest);
    Dx9State::SetRenderState(D3DRS_ALPHABLENDENABLE, nAlphaBlend);
    Dx9State::SetRenderState(D3DRS_SRCBLEND, nSourceBlend);
    Dx9State::SetRenderState(D3DRS_DESTBLEND, nDestBlend);
    Dx9State::SetRenderState(D3DRS_ZENABLE, nDepthTest);
    D3DRender::cm_lpd3dDevice->SetVertexShader(NULL);
    D3DRender::cm_lpd3dDevice->SetPixelShader(NULL);
}

char* movie_play(char* sArguments)
{
    g_pAppBase->PlayBlockingMovie(sArguments, "");
    return "Did you enjoy the movie?";
}

char* movie_play_blocking(char* sArguments)
{
    g_pAppBase->PlayBlockingMovie(sArguments, "");
    return "Did you enjoy the movie?";
}

char* movie_stop(char* sArguments)
{
    return "Movie Stopped";
}

// PC 0x006800F0
void CExoMoviePlayer::StopMovie()
{
    CMovieBuffer* pBuffer = &m_cBuffer;
    pBuffer->Clear();
    if (m_bPlaying)
        StopBink();
    m_nReserved44 = 0;
    RemoveInputClass();
    g_pAppBase->ResetIdleTime();
}

// PC 0x0067F220
CExoMoviePlayer::CExoMoviePlayer()
{
    m_pInputType = NULL;
    m_nReserved52 = 0;
    m_fFrameTime = 0.0f;
    m_pBink = NULL;
    m_bPlaying = FALSE;
    m_bSeenBefore = FALSE;
    m_bCanSkip = FALSE;
    m_pSubtitles = NULL;
    m_nNumSubtitles = 0;
    m_nSubtitle = 0;
}

// PC 0x0067E590
BOOL CExoMoviePlayer::CheckRenderSubtitle(int nFrame)
{
    if (m_nSubtitle < m_nNumSubtitles)
    {
        CMovieSubtitle* pSubtitle = &m_pSubtitles[m_nSubtitle];
        if (nFrame > pSubtitle->m_nFrameStart + pSubtitle->m_nFrameDuration)
        {
            m_nSubtitle++;
            return FALSE;
        }
        if (nFrame >= pSubtitle->m_nFrameStart)
            return TRUE;
    }
    return FALSE;
}

// PC 0x0067E5D0
int CExoMoviePlayer::MapBinkError()
{
    int nResult = 0;
    CExoString sError(BinkGetError());
    if (sError.IsEmpty())
        nResult = MOVIE_ERROR_FAILED;
    if (sError == "Error opening file.")
        nResult = MOVIE_ERROR_OPENING_FILE;
    else if (sError == "Not a Bink file.")
        nResult = MOVIE_ERROR_NOT_BINK;
    return nResult;
}

// PC 0x00680150
CExoMoviePlayer::~CExoMoviePlayer()
{
    ShutDown();
}

// PC 0x0067F320
int CExoMoviePlayer::PlayBink(const CResRef& cMovie)
{
    unsigned long nFlags = 0;
    if (!D3DRender::cm_lpd3dDevice || m_pBink || m_bPlaying)
        return 0;

    g_pExoSound->Pause(TRUE);
    Sleep(MOVIE_SOUND_DELAY);
    g_pExoSound->SetListenerVolume(MOVIE_LISTENER_VOLUME);
    D3DRender::SetFrameBufferTexturesLoaded(false);
    BinkSetSoundSystem(BinkOpenDirectSound, SOUNDAPI_GetDirectSound());
    if (SettingsSerializer::GetSetting("Sound", "NoSound", 0, false, true))
    {
        BinkSetSoundTrack(0, NULL);
        nFlags = BINKSNDTRACK;
    }

    CExoString sMovie;
    CExoString sFileName;
    cMovie.CopyToString(sMovie);

    C2DA* p2DA = new C2DA("movie", FALSE);
    if (p2DA->Load2DArray())
    {
        // The movie may depend on the look of the player
        if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature() && g_pAppBase->GetCampaign()->GetPlayerCreature()->GetAppearanceType() != -1)
        {
            if (!p2DA->GetCExoStringEntry(cMovie.GetResRefStr(), CExoString("Appearance") + g_pAppBase->GetCampaign()->GetPlayerCreature()->GetAppearanceType(), &sMovie))
                cMovie.CopyToString(sMovie);
        }

        if (m_pSubtitles)
        {
            delete[] m_pSubtitles;
            m_pSubtitles = NULL;
        }
        m_nSubtitle = 0;
        if (!p2DA->GetINTEntry(cMovie.GetResRefStr(), CExoString("SubtitleNum"), &m_nNumSubtitles) || m_nNumSubtitles < 0)
            m_nNumSubtitles = 0;
        if (m_nNumSubtitles > 0)
        {
            m_pSubtitles = new CMovieSubtitle[m_nNumSubtitles];
            int nNumSubtitles = m_nNumSubtitles;
            int nSubtitle = 0;
            for (int i = 0; i < nNumSubtitles; i++)
            {
                int nStrRef;
                if (!p2DA->GetINTEntry(cMovie.GetResRefStr(), CExoString("Subtitle") + i + "StrRef", &nStrRef) || nStrRef < 0)
                {
                    m_nNumSubtitles--;
                    continue;
                }
                if (g_pAppBase->GetCampaign() && g_pAppBase->GetCampaign()->GetPlayerCreature())
                    m_pSubtitles[nSubtitle].m_sText = g_pExoBase->GetTlkTable()->GetSimpleString(nStrRef, FALSE, g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender());
                else
                    m_pSubtitles[nSubtitle].m_sText = g_pExoBase->GetTlkTable()->GetSimpleString(nStrRef, FALSE, 0);
                if (!p2DA->GetINTEntry(cMovie.GetResRefStr(), CExoString("Subtitle") + i + "FrameStart", &m_pSubtitles[nSubtitle].m_nFrameStart) || m_pSubtitles[nSubtitle].m_nFrameStart < 0)
                {
                    m_nNumSubtitles--;
                    continue;
                }
                if (!p2DA->GetINTEntry(cMovie.GetResRefStr(), CExoString("Subtitle") + i + "FrameDuration", &m_pSubtitles[nSubtitle].m_nFrameDuration) || m_pSubtitles[nSubtitle].m_nFrameDuration <= 0)
                {
                    m_nNumSubtitles--;
                    continue;
                }
                nSubtitle++;
            }
        }
    }
    delete p2DA;

    m_bSeenBefore = g_pAppBase->TestAndSetCutscene(cMovie.GetResRefStr());
    m_sSkipText = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_SKIP_MOVIE, FALSE, 0);

    sFileName = sMovie;
    sFileName.Format("LOCALIZEDMOVIES:%s", sFileName.CStr());
    sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_BIK, FALSE);
    m_pBink = BinkOpen(sFileName.CStr(), nFlags);
    int nResult = MapBinkError();
    if (!m_pBink && nResult == MOVIE_ERROR_OPENING_FILE)
    {
        sFileName = sMovie;
        sFileName.Format("HD0:MOVIES\\%s", sFileName.CStr());
        sFileName = g_pExoBase->GetExoAliasList()->ResolveFileName(sFileName, RESTYPE_BIK, FALSE);
        m_pBink = BinkOpen(sFileName.CStr(), 0);
        nResult = MapBinkError();
    }
    RenderSystem::Log("Playing Movie: %s\n", sFileName.CStr());

    if (m_pBink)
    {
        m_bPlaying = TRUE;
        CGameOptions* pGameOptions = g_pAppBase->GetGameOptions();
        unsigned int nMovieVolume = pGameOptions->GetMovieVolume();
        int nFullVolume = BINK_FULL_VOLUME;
        float fVolume = nMovieVolume * 0.01f;
        if (fVolume > MOVIE_VOLUME_LOUD)
            nFullVolume = (MOVIE_VOLUME_AMPLIFY * fVolume) * BINK_FULL_VOLUME;
        int nVolume = nFullVolume * fVolume;
        if (SettingsSerializer::GetSetting("Sound", "NoSound", 0, false, true))
            nVolume = 0;
        BinkSetVolume(m_pBink, 0, nVolume);
        m_nFrameParity = 0;
        CreateMovieResources(m_pBink->Width, m_pBink->Height);
        if (g_BinkTex)
        {
            g_pAppBase->GetControllerRumble()->PlayMovieRumblePatterns(cMovie.GetResRefStr());
            return -1;
        }
    }

    StopBink();
    m_bPlaying = FALSE;
    if (nResult == MOVIE_ERROR_OPENING_FILE)
        nResult = 0;
    else if (nResult == MOVIE_ERROR_NOT_BINK)
        sFileName.CStr();                   // of a message the release leaves out
    return nResult;
}

// PC 0x0067F060
BOOL CExoMoviePlayer::UpdateBink(BOOL bLoop, int nLeft, int nTop, int nWidth, int nHeight)
{
    if (!BinkWait(m_pBink))
    {
        if (CopyMovieFrame(m_pBink, BINKCOPYALL | BINKSURFACEYUY2) == 0)
        {
            m_nFrameParity ^= 1;
            DrawMovieFrame(nLeft, m_pBink, nTop, nWidth, nHeight);
            m_bRenderedFrame = TRUE;
        }
        if (!bLoop && m_pBink->FrameNum == m_pBink->Frames)
            StopBink();
        BinkNextFrame(m_pBink);
    }
    return TRUE;
}

// PC 0x0067E670
int CExoMoviePlayer::StopBink()
{
    g_pExoSound->SetListenerVolume(GAME_LISTENER_VOLUME);
    g_pExoSound->Resume();
    Sleep(MOVIE_SOUND_DELAY);
    if (m_pBink && m_bPlaying)
    {
        g_pAppBase->GetControllerRumble()->StopMovieRumblePatterns();
        BinkClose(m_pBink);
        DestroyMovieResources();
        m_pBink = NULL;
        m_bPlaying = FALSE;
        D3DRender::SetFrameBufferTexturesLoaded(true);
        return TRUE;
    }
    D3DRender::SetFrameBufferTexturesLoaded(true);
    return FALSE;
}

BOOL CExoMoviePlayer::AdvanceFrame()
{
    return FALSE;
}

// PC 0x006801B0
int CExoMoviePlayer::StartMovie(const CResRef& cMovie)
{
    if (SettingsSerializer::GetSetting("Render", "NoMovies", 0, false, true))
        return -1;
    return PlayBink(cMovie);
}

// PC 0x0067F0E0
BOOL CExoMoviePlayer::RenderFrame(BOOL bLoop, int nLeft, int nTop, int nFrameWidth, int nFrameHeight)
{
    if (m_bPlaying)
    {
        if (nLeft < 0)
            nLeft = 0;
        if (nTop < 0)
            nTop = 0;
        if (nFrameWidth <= 0)
            nFrameWidth = g_nScreenWidth;
        if (nFrameHeight <= 0)
            nFrameHeight = g_nScreenHeight;
        return UpdateBink(bLoop, nLeft, nTop, nFrameWidth, nFrameHeight);
    }
    return FALSE;
}

// PC 0x0067F130
void CExoMoviePlayer::RemoveInputClass()
{
    delete m_pInputType;
    m_pInputType = NULL;
}

void CExoMoviePlayer::Init()
{
    m_nReserved44 = (int)D3DRender::cm_lpd3dDevice;
    if (m_pInputType == NULL)
        m_pInputType = new CInputTypeManager(INPUT_TYPE_MOVIE);
    m_nReserved52 = 0;
    m_afReserved56[0] = 0.0f;
    m_afReserved56[1] = 0.0f;
    m_fFrameTime = 0.0f;
    m_bPlaying = FALSE;
}

void CExoMoviePlayer::StartBlockingMovie(const CResRef& cMovie)
{
    PlayBink(cMovie);
}

// PC 0x0067F280
void CExoMoviePlayer::ShutDown()
{
    Dx9State::SetRenderState(D3DRS_CULLMODE, D3DCULL_CW);
    Dx9State::SetRenderState(D3DRS_ZENABLE, TRUE);
    m_nReserved44 = 0;
    RemoveInputClass();
}

// PC 0x0067E710
BOOL CExoMoviePlayer::IsMoviePlaying()
{
    if (m_bPlaying)
        return m_pBink != NULL;
    return FALSE;
}

void CExoMoviePlayer::Mute(float fVolume)
{
    m_nReserved52 = 1;
    m_afReserved56[0] = m_afReserved56[1] = fVolume;
}

void CExoMoviePlayer::UnMute(float fVolume)
{
    m_nReserved52 = 0;
    m_afReserved56[0] = m_afReserved56[1] = fVolume;
}

// PC 0x0067F160
int CExoMoviePlayer::ProcessInput()
{
    CActionTrigger* pInput = g_pAppBase->m_cXbInput.GetMovieInput();
    if (g_ShuttingDown == true)
        return FALSE;
    BOOL bUpdated = g_pAppBase->m_cXbInput.UpdateGamepads();
    CAppBase* pAppBase = g_pAppBase;
    if (!bUpdated && !pAppBase->m_cXbInput.m_nNumGamepads)
    {
        pAppBase->ResetIdleTime();
        return 2;
    }
    if ((m_bSeenBefore || pAppBase->m_bPlayingMovie) && (pInput[MOVIEACTION_START].m_nState == -1 || pInput[MOVIEACTION_START].m_nState == (int)&CGuiManager::m_MouseInfo))
        return FALSE;   // the state is compared with the address of the mouse state, as in the Mac and Android programs
    if (((m_bSeenBefore && !m_bCanSkip) || pAppBase->m_bPlayingMovie) && (pInput[MOVIEACTION_SKIP].m_nState == 1 || pInput[MOVIEACTION_SKIP].m_nState == (int)&CGuiManager::m_MouseInfo))
        return FALSE;
    return TRUE;
}

// PC 0x0067E730
void CExoMoviePlayer::PauseMovie()
{
    if (m_bPlaying && m_pBink)
    {
        BinkPause(m_pBink, TRUE);
        DestroyMovieResources();
    }
}

// PC 0x0067E780
void CExoMoviePlayer::ResumeMovie()
{
    if (m_bPlaying && m_pBink)
    {
        CreateMovieResources(m_pBink->Width, m_pBink->Height);
        BinkPause(m_pBink, FALSE);
    }
}
