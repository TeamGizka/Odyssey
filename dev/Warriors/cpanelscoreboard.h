#ifndef _CPANELSCOREBOARD_H_
#define _CPANELSCOREBOARD_H_

#include "exobase.h"

///////////////////////////////////////////////////////////////////////////////
//  CScoreEntry
//
//  One name and score of a score board (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CScoreEntry
{
public:
    CScoreEntry()
    {
        m_nRank = -1;
        m_bNew = TRUE;
    }

    CExoString m_sName;                     // +0
    int m_nRank;                            // +12
    int m_bNew;                             // +16
    int m_nScore;                           // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CScoreList
//
//  The entries of a score board, kept in a file (16 bytes).
///////////////////////////////////////////////////////////////////////////////

class CScoreList
{
public:
    BOOL Load(const CResRef& cResRef, int bAscending);
    void Save(const CResRef& cResRef);
    void Clear();
    int GetPosition(int nScore);

    CExoArrayList<CScoreEntry*> m_lEntries; // +0
    int m_bAscending;                       // +12
};

#endif
