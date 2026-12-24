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
    CFocusInternal()
    {
        m_fStatMax = 0.0f;
        m_fStatCur = 0.0f;
        m_fPacketsMax = 0.0f;
        m_fStatPerPacket = 0.0f;
    }


    void SetStatCur(float fStat);
    virtual void SetStatMax(float fStat);
    void SetPacketsMax(int nPackets);
    void RemovePackets(float fPackets) { SetStatCur(m_fStatCur - fPackets * m_fStatPerPacket); }
    void Resync()
    {
        if (m_fPacketsMax != 0.0f)
        {
            m_fStatPerPacket = m_fStatMax / m_fPacketsMax;
        }
        else
        {
            m_fStatPerPacket = 0.0f;
        }
    }
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    float GetStatMax() { return m_fStatMax; }
    float GetStatCur() { return m_fStatCur; }
    float GetPacketsMax() { return (int)m_fPacketsMax; }

    float m_fStatMax;                       // +4
    float m_fStatCur;                       // +8
    float m_fPacketsMax;                    // +12
    float m_fStatPerPacket;                 // +16
};

///////////////////////////////////////////////////////////////////////////////
//  CFocus
//
//  The focus (slow time) state of a creature (48 bytes).
///////////////////////////////////////////////////////////////////////////////

class CFocus : public CFocusInternal
{
public:
    CFocus();

    void SetOwner(CObjectId oidOwner) { m_oidOwner = oidOwner; }

    void LowerTimeRemaining(float fTime, BOOL bForce);
    void SetStat(float fStat, BOOL bForce);
    virtual void SetStatMax(float fStat);
    CCreature* GetParentCreature();
    void RemoveSwingCost(int nCost);
    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);

    CObjectId m_oidOwner;                   // +20
    float m_fTimeFactor;                    // +24
    float GetTimeFactor() { return m_fTimeFactor; }
    float m_fDamage;                        // +28
    float m_fSwing;                         // +32
    float m_fDazed;                         // +36
    BOOL m_bInvulnerable;                    // +40
    BOOL m_bVulnerable;                      // +44
};

#endif
