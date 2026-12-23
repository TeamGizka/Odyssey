#include "exobase.h"

#include "exomovieplayerinternal.h"
// PC 0x0070C170  Xbox 0x00303DB0
CExoMoviePlayer::CExoMoviePlayer()
{
    m_pcExoMoviePlayerInternal = new CExoMoviePlayerInternal();
}

#ifdef _XBOX
int CExoMoviePlayer::Initialize(void* pParam)  // PC 0x0063E7C0  Xbox 0x00303E20
{
    return m_pcExoMoviePlayerInternal->Initialize(pParam);
}
// Xbox 0x00303E30
void CExoMoviePlayer::CancelMovie()
{
    m_pcExoMoviePlayerInternal->CancelMovie();
}
#else
int CExoMoviePlayer::Initialize(void* pParam)  // PC 0x0063E7C0  Xbox 0x00303E20
{
    return 0;
}
// PC 0x0070C1E0
int CExoMoviePlayer::CancelMovie(int nResult, BOOL bForce)
{
    return m_pcExoMoviePlayerInternal->CancelMovie(nResult, bForce);
}
#endif
// Dead code: not in the PC executable
BOOL CExoMoviePlayer::StartMovie(const CExoString& sMovie)
{
    return m_pcExoMoviePlayerInternal->StartMovie(sMovie);
}
// PC 0x0070C1F0  Xbox 0x00303E40
BOOL CExoMoviePlayer::IsMoviePlaying()
{
    return m_pcExoMoviePlayerInternal->IsMoviePlaying();
}

#ifdef _XBOX
int CExoMoviePlayer::PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies,  // Xbox 0x00303E50
                                     int nMode)
{
    return m_pcExoMoviePlayerInternal->PlayMoviesAsync(lstMovies, nMode);
}
// PC 0x0070C210  Xbox 0x00303E60
void CExoMoviePlayer::ShowFadePanel()
{
    m_pcExoMoviePlayerInternal->ShowFadePanel();
}
// Xbox 0x00303E70
void CExoMoviePlayer::HideFadePanel(BOOL bWait)
{
    m_pcExoMoviePlayerInternal->HideFadePanel(bWait);
}
// Xbox 0x00303E80
void CExoMoviePlayer::SetFadeMsg(unsigned long nStrRef)
{
    m_pcExoMoviePlayerInternal->SetFadeMsg(nStrRef);
}
#else
BOOL CExoMoviePlayer::PlayMoviesAsync(const CExoArrayList<CExoString>& lstMovies,  // PC 0x0070C200
                                      int nMode,
                                      const CExoArrayList<int>* lstSkippable)
{
    return m_pcExoMoviePlayerInternal->PlayMoviesAsync(lstMovies, nMode, lstSkippable);
}
// PC 0x0070C210  Xbox 0x00303E60
void CExoMoviePlayer::ShowFadePanel()
{
    m_pcExoMoviePlayerInternal->ShowFadePanel();
}
// PC 0x0070C220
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
// PC 0x0070C230
int CExoMoviePlayer::GetNumberOfMoviesToPlay()
{
    if (m_pcExoMoviePlayerInternal != NULL)
    {
        return m_pcExoMoviePlayerInternal->GetNumberOfMoviesToPlay();
    }
    return 0;
}
// PC 0x0070C240
BOOL CExoMoviePlayer::RestartMoviesAsync()
{
    return m_pcExoMoviePlayerInternal->RestartMoviesAsync();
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
void CExoMoviePlayer::StopMovie()
{
    m_pcExoMoviePlayerInternal->StopMovie();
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
// PC 0x0070C250  Xbox 0x00303E90
CExoMoviePlayer::~CExoMoviePlayer()
{
    if (m_pcExoMoviePlayerInternal != 0)
    {
        delete m_pcExoMoviePlayerInternal;
        m_pcExoMoviePlayerInternal = 0;
    }
}
