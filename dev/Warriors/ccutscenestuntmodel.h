#ifndef _CCUTSCENESTUNTMODEL_H_
#define _CCUTSCENESTUNTMODEL_H_

#include "exobase.h"
#include "cobjectid.h"
#include "../Math3D/math3d.h"

class CGameObject;

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneStuntModelManager
//
//  The stunt models and props of the running cutscene (12 bytes): the
//  declaration the campaign needs.
///////////////////////////////////////////////////////////////////////////////

class CCutsceneStuntModelManager
{
public:
    CCutsceneStuntModelManager();
    ~CCutsceneStuntModelManager();

    void Update(CGameObject* pConversationObject);
    void Clean(CGameObject* pConversationObject);
    void AddStuntModel(CObjectId& oidTarget, CExoString& sModel, CExoString& sAnimation, CGameObject* pConversationObject, bool bLoopingAnimation, bool bMoveToOrigin, bool bPauseConversation, float fTargetScale);
    void LoadProp(CResRef& cResRef, CExoString& sPropTag);
    void UnloadProp(CExoString& sPropTag);
    void AttachProp(CExoString& sPropTag, CExoString& sAttachTarget, CExoString& sPart);
    void DetachProp(CExoString& sPropTag);
    void SetPropPosition(CExoString& sPropTag, Vector vPosition);
    void SetPropOrientation(CExoString& sPropTag, const Quaternion& qOrientation);
    void PlayPropAnimation(CExoString& sPropTag, CExoString& sAnimation, int bLooping);

    unsigned char m_pReserved0[12];         // +0, not named yet
};

#endif
