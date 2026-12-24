#ifndef _CRESTRIGGER_H_
#define _CRESTRIGGER_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResTrigger
//
//  The template resource of a trigger (TRG, 364 bytes).
///////////////////////////////////////////////////////////////////////////////

class CResTrigger : public CResStaticFile
{
public:
    CResTrigger();
    virtual ~CResTrigger();

    virtual BOOL ParseFile(void* pData);

    BOOL m_bOneShot;                         // +160
    BOOL m_bTrap;                            // +164
    BOOL m_bAreaTransition;                  // +168
    BOOL m_bDetectable;                      // +172
    BOOL m_bDisarmable;                      // +176
    BOOL m_bFlagged;                         // +180
    unsigned char m_pReserved184[4];        // +184, not named yet
    BOOL m_bAutoRemoveKey;                   // +188
    BOOL m_bHenchmanData;                    // +192, the trigger places the henchmen in conversations
    unsigned short m_nLoadScreen;           // +196
    unsigned char m_nLinkedToFlags;         // +198
    CExoString m_sLinkedToTag;              // +200
    CExoString m_sLinkedToArea;             // +212
    CExoLocString m_lsTransitionText;       // +224
    CResStaticScriptArray m_aScripts;       // +244
};

#endif
