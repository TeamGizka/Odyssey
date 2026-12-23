#include "exobase.h"

#include "exomovieplayerinternal.h"
// PC 0x0077F8F0 GOG 0x0077F710 Xbox 0x0033A640
CExoMoviePlayer::CExoMoviePlayer()
{
    m_pcExoMoviePlayerInternal = new CExoMoviePlayerInternal();
}

#ifdef _XBOX
int CExoMoviePlayer::Initialize(void* pParam)  // Xbox 0x0033A670
{
    return m_pcExoMoviePlayerInternal->Initialize(pParam);
}

void CExoMoviePlayer::CancelMovie()  // Xbox 0x0033A680
{
    m_pcExoMoviePlayerInternal->CancelMovie();
}
#else

// Dead code: not in the PC executable
BOOL CExoMoviePlayer::StartMovie(const CExoString& sMovie)
{
    return m_pcExoMoviePlayerInternal->StartMovie(sMovie);
}
int CExoMoviePlayer::Initialize(void* pParam)  // PC 0x006955A0 GOG 0x00695350
{
    return 0;
}
// PC 0x0077F960 GOG 0x0077F780
int CExoMoviePlayer::CancelMovie(int nResult, BOOL bForce)
{
    return m_pcExoMoviePlayerInternal->CancelMovie(nResult, bForce);
}
#endif
// PC 0x0077F970 GOG 0x0077F790 Xbox 0x0033A690
BOOL CExoMoviePlayer::IsMoviePlaying()
{
    return m_pcExoMoviePlayerInternal->IsMoviePlaying();
}

#ifdef _XBOX
int CExoMoviePlayer::PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies,  // Xbox 0x0033A6A0
                                     int nMode)
{
    return m_pcExoMoviePlayerInternal->PlayMoviesAsync(lstMovies, nMode);
}

void CExoMoviePlayer::ShowFadePanel()  // Xbox 0x0033A6B0
{
    m_pcExoMoviePlayerInternal->ShowFadePanel();
}

void CExoMoviePlayer::HideFadePanel(BOOL bWait)  // Xbox 0x0033A6C0
{
    m_pcExoMoviePlayerInternal->HideFadePanel(bWait);
}

void CExoMoviePlayer::SetFadeMsg(unsigned long nStrRef)  // Xbox 0x0033A6D0
{
    m_pcExoMoviePlayerInternal->SetFadeMsg(nStrRef);
}
#else
BOOL CExoMoviePlayer::PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies,  // PC 0x0077F980 GOG 0x0077F7A0
                                      int nMode,
                                      const CExoArrayList<int>* lstSkippable)
{
    return m_pcExoMoviePlayerInternal->PlayMoviesAsync(lstMovies, nMode, lstSkippable);
}
// PC 0x0077F990 GOG 0x0077F7B0
void CExoMoviePlayer::ShowFadePanel()
{
    m_pcExoMoviePlayerInternal->ShowFadePanel();
}
// PC 0x0077F9A0 GOG 0x0077F7C0
void CExoMoviePlayer::HideFadePanel()
{
    m_pcExoMoviePlayerInternal->HideFadePanel();
}

// Dead code: not in the PC executable
void CExoMoviePlayer::PauseMovie()
{
    if (m_pcExoMoviePlayerInternal != NULL)
    {
        m_pcExoMoviePlayerInternal->PauseMovie();
    }
}

// Dead code: not in the PC executable
void CExoMoviePlayer::UnpauseMovie()
{
    if (m_pcExoMoviePlayerInternal != NULL)
    {
        m_pcExoMoviePlayerInternal->UnpauseMovie();
    }
}
// PC 0x0077F9B0 GOG 0x0077F7D0
int CExoMoviePlayer::GetNumberOfMoviesToPlay()
{
    if (m_pcExoMoviePlayerInternal != NULL)
    {
        return m_pcExoMoviePlayerInternal->GetNumberOfMoviesToPlay();
    }
    return 0;
}
// PC 0x0077F9C0 GOG 0x0077F7E0
BOOL CExoMoviePlayer::RestartMoviesAsync()
{
    return m_pcExoMoviePlayerInternal->RestartMoviesAsync();
}
// Dead code: not in the PC executable
void CExoMoviePlayer::StopMovie()
{
    m_pcExoMoviePlayerInternal->StopMovie();
}

// Dead code: not in the PC executable
BOOL CExoMoviePlayer::RenderFrame(int nWait)
{
    if (m_pcExoMoviePlayerInternal != NULL)
    {
        return m_pcExoMoviePlayerInternal->RenderFrame(nWait);
    }
    return FALSE;
}

// Dead code: not in the PC executable
void CExoMoviePlayer::WindowsPosChanged()
{
}

// Dead code: not in the PC executable
void CExoMoviePlayer::ClearMovies()
{
    if (m_pcExoMoviePlayerInternal != NULL)
    {
        m_pcExoMoviePlayerInternal->m_lstMovies.RemoveAll();
    }
}
#endif
// PC 0x0077F9D0 GOG 0x0077F7F0 Xbox 0x0033A6E0
CExoMoviePlayer::~CExoMoviePlayer()
{
    if (m_pcExoMoviePlayerInternal != 0)
    {
        delete m_pcExoMoviePlayerInternal;
        m_pcExoMoviePlayerInternal = 0;
    }
}
