#ifndef _EXOMOVIEPLAYER_H_
#define _EXOMOVIEPLAYER_H_

#include "exobase.h"
#include "exoresman.h"

///////////////////////////////////////////////////////////////////////////////
//  CExoMoviePlayer
//
//  Plays the Bink movies of the game, with their subtitles.
///////////////////////////////////////////////////////////////////////////////

struct BINK;
class CInputTypeManager;

struct CMovieSubtitle
{
    CExoString m_sText;
    int m_nFrameStart;                      // +12
    int m_nFrameDuration;                   // +16
};

struct CMovieBuffer
{
    CMovieBuffer(int nSize = 0)
    {
        m_nUsed = 0;
        m_nSize = 0;
        m_pData = NULL;
        EnsureCapacity(nSize);
    }
    ~CMovieBuffer() { if (m_pData) delete[] m_pData; }
    void Clear() { m_nUsed = 0; }
    void EnsureCapacity(int nSize)
    {
        if (nSize > m_nSize)
            Allocate(nSize);
    }
    void Allocate(int nSize)
    {
        m_pData = new unsigned char[nSize];
        m_nSize = nSize;
    }

    int m_nUsed;
    int m_nSize;
    unsigned char* m_pData;
};

class CExoMoviePlayer
{
public:
    CExoMoviePlayer();
    ~CExoMoviePlayer();
    void ShutDown();
    int StartMovie(const CResRef& cMovie);
    int PlayBink(const CResRef& cMovie);
    int MapBinkError();
    BOOL StopBink();
    BOOL UpdateBink(BOOL bLoop, int nLeft, int nTop, int nWidth, int nHeight);
    BOOL CheckRenderSubtitle(int nFrame);
    int ProcessInput();
    void SetFrameTime(float fFrameTime) { m_fFrameTime = fFrameTime; }
    BOOL CanSkip() { return m_bSeenBefore && m_bCanSkip; }
    void RemoveInputClass();
    BOOL RenderFrame(BOOL bLoop, int nLeft, int nTop, int nWidth, int nHeight);
    void PauseMovie();
    void ResumeMovie();
    void StopMovie();
    BOOL IsMoviePlaying();
    BOOL AdvanceFrame();
    void Init();
    void Mute(float);
    void StartBlockingMovie(const CResRef&);
    void UnMute(float);

    static BOOL m_bRenderedFrame;
    static unsigned long cm_dwRenderFrameVertexShader;

    BOOL m_bSeenBefore;                      // +0, the player has seen the movie
    BOOL m_bCanSkip;                         // +4
    CMovieSubtitle* m_pSubtitles;           // +8
    int m_nNumSubtitles;                    // +12
    int m_nSubtitle;                        // +16, the one shown now or next
    CExoString m_sSkipText;                 // +20
    CMovieBuffer m_cBuffer;                 // +32, nothing fills it on the PC
    int m_nReserved44;                      // +44, not named yet
    CInputTypeManager* m_pInputType;        // +48
    int m_nReserved52;                      // +52, not named yet
    float m_afReserved56[2];                // +56, not named yet
    float m_fFrameTime;                     // +64
    BOOL m_bPlaying;                         // +68
    BINK* m_pBink;                          // +72
    int m_nFrameParity;                     // +76
};

#endif
