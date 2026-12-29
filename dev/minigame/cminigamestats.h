#ifndef _CMINIGAMESTATS_H_
#define _CMINIGAMESTATS_H_

#include "exobase.h"
#include "exoresman.h"

///////////////////////////////////////////////////////////////////////////////
//  CMiniGameStats
//
//  INFERRED: the file. The image has the class behind script.h and ahead of cminigame.h, apart from the
//  classes of crebootinfo.h.
//
//  What a minigame leaves for the script that resumes the game (80 bytes).
///////////////////////////////////////////////////////////////////////////////

class CMiniGameStats
{
public:
    CMiniGameStats()
    {
        m_nScore = -1;
        m_nNumDeaths = 0;
        m_nNumEnemiesKilled = 0;
        m_nNumFriendliesKilled = 0;
        m_sResumeScript[0] = 0;
    }

    CMiniGameStats& operator=(const CMiniGameStats& cStats)
    {
        m_nScore = cStats.m_nScore;
        m_nNumDeaths = cStats.m_nNumDeaths;
        m_nNumEnemiesKilled = cStats.m_nNumEnemiesKilled;
        m_nNumFriendliesKilled = cStats.m_nNumFriendliesKilled;
        strncpy(m_sResumeScript, cStats.m_sResumeScript, sizeof(m_sResumeScript));
        return *this;
    }

    // PC 0x006818D0
    void SetResumeScript(CResRef cResRef)
    {
        strncpy(m_sResumeScript, cResRef.GetResRefStr(), sizeof(m_sResumeScript));
    }

    int m_nScore;                           // +0
    int m_nNumDeaths;                       // +4
    int m_nNumEnemiesKilled;                // +8
    int m_nNumFriendliesKilled;             // +12
    char m_sResumeScript[64];               // +16
};

#endif
