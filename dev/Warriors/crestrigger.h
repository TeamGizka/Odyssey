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

    int m_bOneShot;                         // +160
    int m_bTrap;                            // +164
    int m_bAreaTransition;                  // +168
    int m_bDetectable;                      // +172
    int m_bDisarmable;                      // +176
    unsigned char m_pReserved180[12];       // +180, not named yet
    int m_bHenchmanData;                    // +192, the trigger places the henchmen in conversations
    unsigned char m_pReserved196[4];        // +196, not named yet
    CExoString m_sLinkedToTag;              // +200
    CExoString m_sLinkedToArea;             // +212
    CExoLocString m_lsTransitionText;       // +224
    unsigned char m_pReserved236[8];        // +236, not named yet
    CResStaticScriptArray m_aScripts;       // +244
};

#endif
