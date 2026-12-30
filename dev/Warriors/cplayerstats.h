#ifndef _CPLAYERSTATS_H_
#define _CPLAYERSTATS_H_

#include "exobase.h"
#include "resgff.h"

//
//
//
//
//

class CDefeatedCreature
{
public:
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    int m_nAppearance;                  // +0
    int m_nCount;                       // +4
};

//
//
//
//
//

class CSynergyStorage
{
public:
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    int m_nSynergy;                     // +0
    int m_nCount;                       // +4
};

//
//
//
//
//

class CStatEntry
{
public:
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);

    STRREF m_nRef;                      // +0
    int m_nValue;                       // +4
};

//
//
//
//
//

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
    void IncrementSynergyCounter(int nSynergy);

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
