#ifndef _CPLAYERSTATS_H_
#define _CPLAYERSTATS_H_

#include "exobase.h"
#include "resgff.h"

///////////////////////////////////////////////////////////////////////////////
//  CDefeatedCreature
//
//  How many creatures of one appearance the player has defeated (8 bytes).
///////////////////////////////////////////////////////////////////////////////

class CDefeatedCreature
{
public:
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct)
    {
        pRes->WriteFieldINT(pStruct, m_nAppearance, "App", 0);
        return pRes->WriteFieldINT(pStruct, m_nCount, "Data", 0);
    }

    int m_nAppearance;                  // +0
    int m_nCount;                       // +4
};

///////////////////////////////////////////////////////////////////////////////
//  CSynergyStorage
//
//  How often one synergy has fired (8 bytes).
///////////////////////////////////////////////////////////////////////////////

class CSynergyStorage
{
public:
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct)
    {
        pRes->WriteFieldINT(pStruct, m_nSynergy, "Syn", 0);
        return pRes->WriteFieldINT(pStruct, m_nCount, "Data", 0);
    }

    int m_nSynergy;                     // +0
    int m_nCount;                       // +4
};

///////////////////////////////////////////////////////////////////////////////
//  CStatEntry
//
//  One statistic the scripts keep (8 bytes).
///////////////////////////////////////////////////////////////////////////////

class CStatEntry
{
public:
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);

    unsigned long m_nRef;               // +0
    int m_nValue;                       // +4
};

///////////////////////////////////////////////////////////////////////////////
//  CPlayerStats
//
//  The statistics of the player (64 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPlayerStats
{
public:
    CPlayerStats();

    void RemoveEntry(unsigned long nRef);
    void AddEntry(unsigned long nRef, int nValue);
    void IncrementDeathCounter(int nAppearance);
    void Clean();

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    int GetAdditionalRows();
    void IncrementSynergyCounter(int);

    int GetNumStatEntries() { return m_lStatEntries.num; }
    int m_nKills;                                       // +0
    CExoArrayList<CDefeatedCreature*> m_lDefeated;      // +4
    CExoArrayList<CSynergyStorage*> m_lSynergies;       // +16
    int m_nHits;                                        // +28
    int m_nHitChances;                                  // +32
    int m_nSuccess;                                     // +36
    int m_nSuccessChances;                              // +40
    int m_nHighScore;                                   // +44
    CExoArrayList<CStatEntry*> m_lStatEntries;          // +48
    int m_nRomance;                                     // +60
};

#endif
