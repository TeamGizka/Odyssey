#ifndef _CRESCROWD_H_
#define _CRESCROWD_H_

#include "cresstaticfile.h"

#define RESTYPE_CROWD               3007
#define RESTYPE_CROWD_ATTRIBUTE     3025

///////////////////////////////////////////////////////////////////////////////
//  CResCrowdObject
//
//  The template of a crowd (184 bytes): its row of crowdlist and the
//  animations its members play.
///////////////////////////////////////////////////////////////////////////////

class CResCrowdObject : public CResStaticFile
{
public:
    CResCrowdObject() {}
    virtual ~CResCrowdObject() {}

    virtual BOOL ParseFile(void* pData);

    int m_nAppearance;                      // +160
    int m_nActionNone;                      // +164
    int m_nActionTalk;                      // +168
    int m_nActionScratch;                   // +172
    int m_nActionBrowse;                    // +176
    int m_nActionWalk;                      // +180
};

#endif
