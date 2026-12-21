#ifndef _RESARTPLACEABLE_H_
#define _RESARTPLACEABLE_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResArtPlaceable
//
//  The template resource of a placeable (340 bytes).
///////////////////////////////////////////////////////////////////////////////

// The scripts of a placeable
#define SCRIPT_PLACEABLE_ON_HEARTBEAT       0
#define SCRIPT_PLACEABLE_ON_USER_DEFINED    3
#define SCRIPT_PLACEABLE_ON_DAMAGED         4
#define SCRIPT_PLACEABLE_ON_DEATH           5
#define SCRIPT_PLACEABLE_ON_DISARM          6
#define SCRIPT_PLACEABLE_ON_CLICKED         7
#define SCRIPT_PLACEABLE_ON_OPEN            9
#define SCRIPT_PLACEABLE_ON_CLOSE           10
#define SCRIPT_PLACEABLE_ON_TRAP_TRIGGERED  8
#define SCRIPT_PLACEABLE_ON_UNLOCK          11
#define SCRIPT_PLACEABLE_ON_FAIL_TO_OPEN    12
#define SCRIPT_PLACEABLE_ON_DIALOGUE        13
#define SCRIPT_PLACEABLE_ON_ACTIVATE        14
#define SCRIPT_PLACEABLE_ON_SPAWN           20
#define SCRIPT_PLACEABLE_ON_USE             25
#define SCRIPT_PLACEABLE_ON_STATE_CHANGE    27

class CResArtPlaceable : public CResStaticFile
{
public:
    CResArtPlaceable();

    virtual BOOL ParseFile(void* pData);

    CExoString GetSoundCue() { return m_sSoundCue; }

    int m_nAppearance;                      // +160
    CResStaticScriptArray m_cScripts;       // +164
    CResRef m_cConversation;                // +284
    CResRef m_cSoundAppType;                // +300
    int m_nHitPoints;                       // +316
    CExoString m_sSoundCue;                 // +320
    BOOL m_bIndestructible;                 // +332
    BOOL m_bDisableAutoUse;                 // +336
};

#endif
