#ifndef _CFACTIONS_H_
#define _CFACTIONS_H_

#include "exobase.h"

//
#define REPUTATION_NEUTRAL              50

class CResGFF;

//
//
//
//
//

struct CFactionsOverride
{
    int m_nFaction;                         // +0
    int m_nOtherFaction;                    // +4
    unsigned char m_nReputation;            // +8
};

class CFactionsOverrideList : public CExoLinkedList
{
public:
    // PC 0x00469E40
    ~CFactionsOverrideList()
    {
        Clean();
    }

    void Clean();
};

//
//
//
//
//

class CFactions
{
public:
    CFactions() { Init(); }

    // PC 0x00469E90
    ~CFactions()
    {
        Clean();
    }

    void Init();
    void Clean();
    unsigned char GetReputation(int nFaction, int nOtherFaction) const;
    void SetReputation(int nFaction, int nOtherFaction, unsigned char nReputation);
    void SaveOverrideList(CResGFF* pGFF);
    void LoadOverrideList(CResGFF* pGFF);
    int GetFirstHostileFaction(int nFaction);

    unsigned short m_nNumFactions;          // +0
    unsigned short m_nNumOtherFactions;     // +2
    unsigned char* m_pReputations;          // +4
    CFactionsOverrideList m_lOverrides;     // +8
};

#endif
