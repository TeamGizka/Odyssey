#ifndef _CEXOMOVIEPLAYER_H_
#define _CEXOMOVIEPLAYER_H_

#include "exobase.h"
#include "exoresman.h"

///////////////////////////////////////////////////////////////////////////////
//  CExoMoviePlayer
//
//  Plays the Bink movies of the game: the declaration the game objects need (80 bytes).
///////////////////////////////////////////////////////////////////////////////

class CExoMoviePlayer
{
public:
    CExoMoviePlayer();
    ~CExoMoviePlayer();
    int StartMovie(const CResRef& cMovie);
    int ProcessInput();
    int CanSkip() { return m_pReserved0 != NULL && m_bPlaying; }
    void RemoveInputClass();
    int RenderFrame(int bPresent, int nLeft, int nTop, int nWidth, int nHeight);
    void PauseMovie();
    void ResumeMovie();
    void StopMovie();
    BOOL IsMoviePlaying();

    void* m_pReserved0;                     // +0, not named yet
    int m_bPlaying;                         // +4
    unsigned char m_pReserved8[56];         // +8, not named yet
    float m_fFrameTime;                     // +64
    unsigned char m_pReserved68[12];        // +68, not named yet
};

#endif
