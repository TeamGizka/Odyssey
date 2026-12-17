#ifndef _CEXOMOVIEPLAYER_H_
#define _CEXOMOVIEPLAYER_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CExoMoviePlayer
//
//  Plays the Bink movies of the game: the declaration the game objects need.
///////////////////////////////////////////////////////////////////////////////

class CExoMoviePlayer
{
public:
    void PauseMovie();
    void ResumeMovie();
    void StopMovie();
    BOOL IsMoviePlaying();
};

#endif
