#ifndef _CCUTSCENESTUNTMODEL_H_
#define _CCUTSCENESTUNTMODEL_H_

#include "exobase.h"
#include "cobjectid.h"
#include "../Math3D/math3d.h"

class CGameObject;
class CAnimBase;
class Gob;

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneStuntModel
//
//  An object that plays the animation of a stunt model, or a prop that the
//  cutscene loaded by itself (68 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCutsceneStuntModel
{
public:
    CCutsceneStuntModel();
    ~CCutsceneStuntModel();

    CObjectId m_oidOwner;                   // +0
    CAnimBase* m_pAnimBase;                 // +4
    Gob* m_pModel;                          // +8
    Gob* m_pHeadModel;                      // +12
    float m_fAnimationLength;               // +16
    BOOL m_bPausingConversation;             // +20
    CExoString m_sStuntTag;                 // +24
    CExoString m_sAttachPart;               // +36
    CExoString m_sModel;                    // +48
    BOOL m_bProp;                            // +60
    BOOL m_bKeepActive;                      // +64
};

///////////////////////////////////////////////////////////////////////////////
//  CCutsceneStuntModelManager
//
//  The stunt models and props of the running cutscene (12 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCutsceneStuntModelManager
{
public:
    CCutsceneStuntModelManager();
    ~CCutsceneStuntModelManager();

    void Update(CGameObject* pConversationObject);
    void Clean(CGameObject* pConversationObject);
    void AddStuntModel(CObjectId& oidTarget, CExoString& sModel, CExoString& sAnimation, CGameObject* pConversationObject, bool bLoopingAnimation, bool bMoveToOrigin, bool bPauseConversation, float fTargetScale);
    int LoadProp(CResRef& cResRef, CExoString& sPropTag);
    int UnloadProp(CExoString& sPropTag);
    int AttachProp(CExoString& sPropTag, CExoString& sAttachTarget, CExoString& sPart);
    int DetachProp(CExoString& sPropTag);
    int SetPropPosition(CExoString& sPropTag, Vector vPosition);
    int SetPropOrientation(CExoString& sPropTag, const Quaternion& qOrientation);
    CCutsceneStuntModel* FindStuntModelByOwner(CObjectId oidOwner);
    CCutsceneStuntModel* FindStuntModelByStuntTag(CExoString& sStuntTag);
    int DeleteStuntModelByStuntTag(CExoString& sStuntTag);
    int PlayPropAnimation(CExoString& sPropTag, CExoString& sAnimation, BOOL bLooping);
    BOOL SetPropOrientation(CExoString&, Vector);

    CExoArrayList<CCutsceneStuntModel*> m_lStuntModels; // +0
};

#endif
