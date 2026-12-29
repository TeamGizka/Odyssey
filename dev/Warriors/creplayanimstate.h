#ifndef _CREPLAYANIMSTATE_H_
#define _CREPLAYANIMSTATE_H_

#include "exobase.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"

///////////////////////////////////////////////////////////////////////////////
//  CReplayAnimState
//
//  The animations a model was playing when the game was saved, read back
//  so that the model resumes them ("AnimState" in the save).
///////////////////////////////////////////////////////////////////////////////

class CReplayAnim
{
public:
    CResRef m_cName;                        // +0
    float m_fTime;                          // +16
    float m_fSpeed;                         // +20
    int m_nFlags;                           // +24
};

class CReplayAnimList
{
public:
    CReplayAnimList() {}

    int m_nNumAnims;                        // +0
    CReplayAnim* m_pAnims;                  // +4
    Vector m_vPosition;                     // +8
    Quaternion m_qOrientation;              // +20
};

class CReplayAnimState
{
public:
    // PC 0x004B5F10
    CReplayAnimState()
    {
        m_cBase.m_nNumAnims = 0;
        m_cWeapon.m_nNumAnims = 0;
        m_cHead.m_nNumAnims = 0;
        m_cBase.m_pAnims = NULL;
        m_cWeapon.m_pAnims = NULL;
        m_cHead.m_pAnims = NULL;
    }

    CReplayAnimList m_cBase;                // +0
    CReplayAnimList m_cWeapon;              // +36
    CReplayAnimList m_cHead;                // +72
};

#endif
