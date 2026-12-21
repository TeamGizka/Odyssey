#ifndef _CDYINGEFFECTS_H_
#define _CDYINGEFFECTS_H_

class CDeathType;

// The columns of dyingtype.2da
#define DYINGTYPE_COLUMN_KEEPBODY       1
#define DYINGTYPE_COLUMN_FADESTART      2
#define DYINGTYPE_COLUMN_FADETIME       3
#define DYINGTYPE_COLUMN_DEATHEFFECT    4
#define DYINGTYPE_COLUMN_EFFECTPARAM    5
#define DYINGTYPE_COLUMN_ONDIE          6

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

    int m_nNumDeathTypes;                   // +0
    CDeathType* m_pDeathTypes;              // +4
};

#endif
