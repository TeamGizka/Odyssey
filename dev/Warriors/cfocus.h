#ifndef _CFOCUS_H_
#define _CFOCUS_H_

#include "exobase.h"
#include "cobjectid.h"

class CCreature;
class CResGFF;
class CResStruct;

///////////////////////////////////////////////////////////////////////////////
//  CFocusInternal
//
//  The focus stat: its value, maximum and packets.
///////////////////////////////////////////////////////////////////////////////

class CFocusInternal
{
public:
    CFocusInternal();
    virtual ~CFocusInternal();

    void SetStatCur(float fStat);
    void SetStatMax(float fStat);
    void SetPacketsMax(int nPackets);
    void RemovePackets(float fPackets);
    void Resync();
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    int GetPacketsMax() { return (int)m_fPacketsMax; }

    float m_fStatMax;                       // +4
    float m_fStatCur;                       // +8
    float m_fPacketsMax;                    // +12
    unsigned char m_pReserved16[4];         // +16, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CFocus
//
//  The focus (slow time) state of a creature (52 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFocus : public CFocusInternal
{
public:
    CFocus();

    void SetOwner(CObjectId oidOwner) { m_oidOwner = oidOwner; }

    void LowerTimeRemaining(float fTime, int bForce);
    void SetStat(float fStat, int bForce);
    void SetStatMax(float fStat);
    CCreature* GetParentCreature();
    void RemoveSwingCost(int nCost);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    CObjectId m_oidOwner;                   // +20
    unsigned char m_pReserved24[28];        // +24, not named yet
};

#endif
