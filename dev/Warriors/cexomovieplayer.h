#ifndef _CEXOMOVIEPLAYER_H_
#define _CEXOMOVIEPLAYER_H_

#include "exobase.h"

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
    void StartMovie(const CResRef& cMovie);
    void RemoveInputClass();
    int RenderFrame(int bPresent, int nLeft, int nTop, int nWidth, int nHeight);
    void PauseMovie();
    void ResumeMovie();
    void StopMovie();
    BOOL IsMoviePlaying();

    unsigned char m_pReserved0[64];         // +0, not named yet
    float m_fFrameTime;                     // +64
    unsigned char m_pReserved68[12];        // +68, not named yet
};

#endif
