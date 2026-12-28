#ifndef _CRESDOOR_H_
#define _CRESDOOR_H_

#include "cresstaticfile.h"

///////////////////////////////////////////////////////////////////////////////
//  CResDoor
//
//  The template resource of a door (DOR).
///////////////////////////////////////////////////////////////////////////////

class CResDoor : public CResStaticFile
{
public:
    virtual BOOL ParseFile(void* pData);

    int m_nAppearance;                      // +160
    unsigned char m_nGenericType;           // +164
    unsigned char m_nLinkedToFlags;         // +165
    CExoString m_sLinkedToTag;              // +168
    CExoString m_sLinkedToArea;             // +180
    unsigned short m_nLoadScreen;           // +192
    unsigned short m_nKeyItemId;            // +194
    CResRef m_cConversation;                // +196
    CResStaticScriptArray m_aScripts;       // +212
    BOOL m_bInvulnerable;                   // +332
    BOOL m_bAreaTransition;                 // +336
};

#endif
