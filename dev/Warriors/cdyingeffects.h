#ifndef _CDYINGEFFECTS_H_
#define _CDYINGEFFECTS_H_


// The columns of dyingtype.2da
#define DYINGTYPE_COLUMN_KEEPBODY       1
#define DYINGTYPE_COLUMN_FADESTART      2
#define DYINGTYPE_COLUMN_FADETIME       3
#define DYINGTYPE_COLUMN_DEATHEFFECT    4
#define DYINGTYPE_COLUMN_EFFECTPARAM    5
#define DYINGTYPE_COLUMN_ONDIE          6

///////////////////////////////////////////////////////////////////////////////
//  CDeathType
//
//  One row of death.2da: the effect a death of this type applies (24 bytes).
///////////////////////////////////////////////////////////////////////////////

class CDeathType
{
public:
    int m_bKeepBody;                        // +0, the columns of the table
    int m_nFadeStart;                       // +4
    int m_nFadeTime;                        // +8
    int m_nEffect;                          // +12
    int m_nEffectParameter;                 // +16
    int m_nOnDie;                           // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CDyingEffects
//
//  The ways a creature can die, one for each row of dyingtype.2da.
///////////////////////////////////////////////////////////////////////////////

class CDyingEffects
{
public:
    void Load();
    void Unload();
    // PC 0x004B61E0
    CDeathType* GetDeathType(int nDeathType)
    {
        if (nDeathType >= 0 && nDeathType < m_nNumDeathTypes)
        {
            return &m_pDeathTypes[nDeathType];
        }
        return m_pDeathTypes;
    }

    int m_nNumDeathTypes;                   // +0
    CDeathType* m_pDeathTypes;              // +4
};

#endif
