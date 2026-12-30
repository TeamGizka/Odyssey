#ifndef _CGAMEOBJECT_AI_H_
#define _CGAMEOBJECT_AI_H_

#include "exobase.h"
#include "exoresman.h"
#include "../exosound/exosound.h"
#include "../Math3D/math3d.h"
#include "cobjectid.h"

class CGameObject;
#include "cconversation.h"
class CVOSoundBank;
class CResGFF;
class CResStruct;

// The standard factions (nwscript STANDARD_FACTION_*); factions past the last standard one are neutral
#define STANDARD_FACTION_NEUTRAL        5
#define STANDARD_FACTION_LAST           8
#define AI_LEVEL_VERY_LOW               0
// How often an object runs its AI
#define AI_LEVEL_LOW                    1
#define AI_LEVEL_NORMAL                 2
#define AI_LEVEL_HIGH                   3
#define AI_LEVEL_VERY_HIGH              4
// The number of object scripts (nwscript SCRIPT_*, the last is SCRIPT_ONSUBCOMBATEND 29)
#define GAMEOBJECT_NUM_SCRIPTS          30
#define ACTION_PARAMETER_TYPE_INT       1
#define ACTION_PARAMETER_TYPE_FLOAT     2
#define ACTION_PARAMETER_TYPE_DWORD     3
#define ACTION_PARAMETER_TYPE_STRING    4
#define ACTION_PARAMETER_TYPE_SCRIPT    5

// The action ids (nwscript ACTION_*)
#define ACTION_JUMPTOPOINT              1
#define ACTION_PLAYERCOMBAT             2
#define ACTION_CHECKMOVEAWAYFROMOBJECT  3
#define ACTION_ZZFREEID1                4
#define ACTION_MOVETOPOINT              5
#define ACTION_PLAYANIMATION            6
#define ACTION_ZZFREEID2                7
#define ACTION_CHECKMOVETOOBJECTRADIUS  8
#define ACTION_SETFACING                9
#define ACTION_OPENDOOR                 10
#define ACTION_CLOSEDOOR                11
#define ACTION_PLAYSOUND                12
#define ACTION_STARTCONVERSATION        13
#define ACTION_WAIT                     14
#define ACTION_PAUSECONVERSATION        15
#define ACTION_RESUMECONVERSATION       16
#define ACTION_SPEAKSTRREF              17
#define ACTION_GIVEITEM                 18
#define ACTION_TAKEITEM                 19
#define ACTION_DOCOMMAND                20
#define ACTION_OPENLOCK                 21
#define ACTION_LOCK                     22
#define ACTION_INTERACTOBJECT           23
#define ACTION_CHECKMOVEAWAYFROMLOCATION 24
#define ACTION_RANDOMWALK               25
#define ACTION_JUMPTOOBJECT             26
#define ACTION_CHANGEFACINGPOINT        27
#define ACTION_DRIVE                    28
#define ACTION_CASTSPELL                29
#define ACTION_FOLLOWCREATURE           30
#define ACTION_CHECKFOLLOWCREATURE      31
#define ACTION_PUSHBACKTOPOINT          32
#define ACTION_INVALID                  65535

// A new action group, and the group of the action added last
#define ACTION_GROUP_NEW                0xFFFF
#define ACTION_GROUP_LAST               0xFFFE

///////////////////////////////////////////////////////////////////////////////
//  CAIActionNode
///////////////////////////////////////////////////////////////////////////////

class CAIActionNode
{
public:
    CAIActionNode();
    ~CAIActionNode();

    enum { MAX_ACTION_PARAMETERS = 12 };

    int m_nActionId;
    unsigned long m_anParamType[MAX_ACTION_PARAMETERS];
    void* m_pParameter[MAX_ACTION_PARAMETERS];
    unsigned short m_nGroupActionId;
    unsigned short m_nNumParams;
    unsigned short GetNumParams() const { return m_nNumParams; }
    BOOL m_bInterruptable;
};

///////////////////////////////////////////////////////////////////////////////
//  CGameObject_AI
//
//  The action queue, conversation and floating text part of a game object.
///////////////////////////////////////////////////////////////////////////////

class CGameObject_AI
{
public:
    CGameObject_AI();
    ~CGameObject_AI();

    BOOL Load(CResGFF* pRes, CResStruct* pStruct);
    BOOL Save(CResGFF* pRes, CResStruct* pStruct);
    void LoadActionQueue(CResGFF* pRes, CResStruct* pStruct);
    void SaveActionQueue(CResGFF* pRes, CResStruct* pStruct);
    void SetUserDefinedEventNumber(int nEventNumber) { m_nUserDefinedEventNumber = nEventNumber; }

    void AddAction(
        unsigned long nActionType, unsigned short nGroupId,
        unsigned long nParamType1 = 0, void* pParameter1 = NULL, unsigned long nParamType2 = 0,
        void* pParameter2 = NULL, unsigned long nParamType3 = 0, void* pParameter3 = NULL,
        unsigned long nParamType4 = 0, void* pParameter4 = NULL, unsigned long nParamType5 = 0,
        void* pParameter5 = NULL, unsigned long nParamType6 = 0, void* pParameter6 = NULL,
        unsigned long nParamType7 = 0, void* pParameter7 = NULL, unsigned long nParamType8 = 0,
        void* pParameter8 = NULL, unsigned long nParamType9 = 0, void* pParameter9 = NULL,
        unsigned long nParamType10 = 0, void* pParameter10 = NULL, unsigned long nParamType11 = 0,
        void* pParameter11 = NULL, unsigned long nParamType12 = 0, void* pParameter12 = NULL);
    void AddActionToFront(
        unsigned long nActionType, unsigned short nGroupId,
        unsigned long nParamType1 = 0, void* pParameter1 = NULL, unsigned long nParamType2 = 0,
        void* pParameter2 = NULL, unsigned long nParamType3 = 0, void* pParameter3 = NULL,
        unsigned long nParamType4 = 0, void* pParameter4 = NULL, unsigned long nParamType5 = 0,
        void* pParameter5 = NULL, unsigned long nParamType6 = 0, void* pParameter6 = NULL,
        unsigned long nParamType7 = 0, void* pParameter7 = NULL, unsigned long nParamType8 = 0,
        void* pParameter8 = NULL, unsigned long nParamType9 = 0, void* pParameter9 = NULL,
        unsigned long nParamType10 = 0, void* pParameter10 = NULL, unsigned long nParamType11 = 0,
        void* pParameter11 = NULL, unsigned long nParamType12 = 0, void* pParameter12 = NULL);
    void AddActionNodeParameter(CAIActionNode* pNode, unsigned long nIndex, unsigned long nType, void* pParameter);
    unsigned short GetNewGroupID();
    int GetCurrentActionId();
    BOOL ClearAction(CAIActionNode* pNode, BOOL bForceClear);
    void ClearAllActions();
    BOOL CancelAction(unsigned short nGroupId);
    BOOL TerminateAISliceAfterAction(unsigned long nAction);
    void TestActionList();
    void RunActions(unsigned long nCalendarDay, unsigned long nTimeOfDay, unsigned __int64 nTimeAvailable);
    BOOL AIUpdate();
    void ActivateAI();
    void DeactivateAI();
    void UpdateObjectState(int nOldFaction, int nNewFaction);
    // PC 0x004799D0
    CExoString GetCameraTagEntry()
    {
        if (m_pConversation)
        {
            return m_pConversation->GetCameraTagEntry();
        }
        return CExoString("");
    }
    // PC 0x00479A10
    CExoString GetCameraTagReplies()
    {
        if (m_pConversation)
        {
            return m_pConversation->GetCameraTagReplies();
        }
        return CExoString("");
    }
    CResRef GetCurrentConversationResRef()
    {
        if (m_pConversation)
        {
            return m_pConversation->m_cResRef;
        }
        return CResRef("");
    }
    // PC 0x00479AA0
    void SignalWait(int nSemaphoreCount)
    {
        if (m_nPlayerReplyAnimation > nSemaphoreCount)
        {
            m_nPlayerReplyAnimation -= nSemaphoreCount;
        }
        else
        {
            m_nPlayerReplyAnimation = 0;
        }
    }
    // PC 0x00479AD0
    void SetFaction(int nFaction)
    {
        UpdateObjectState(m_nFaction, nFaction);
        m_nFaction = nFaction;
    }
    void AcquireVOSoundBank(const CExoString& sConversation) { g_pExoSound->AcquireVOSoundBank(sConversation, &m_pVOSoundBank); }
    void SetLockOrientationToObject(unsigned long oidTarget);
    CObjectId GetLockOnTarget() const { return m_oidLockOnTarget; }
    unsigned long AIActionDoCommand(CAIActionNode* pNode);
    unsigned long AIActionPauseConversation(CAIActionNode* pNode);
    unsigned long AIActionPlaySound(CAIActionNode* pNode);
    unsigned long AIActionResumeConversation(CAIActionNode* pNode);
    unsigned long AIActionTakeItem(CAIActionNode* pNode);
    unsigned long AIActionWait(CAIActionNode* pNode);
    unsigned long AIActionCloseDoor(CAIActionNode* pNode);
    unsigned long AIActionGiveItem(CAIActionNode* pNode);
    unsigned long AIActionLock(CAIActionNode* pNode);
    unsigned long AIActionOpenDoor(CAIActionNode* pNode);
    unsigned long AIActionOpenLock(CAIActionNode* pNode);
    unsigned long AIActionPlayAnimation(CAIActionNode* pNode);
    unsigned long AIActionInteractObject(CAIActionNode* pNode);
    unsigned long AIActionSpeakStrRef(CAIActionNode* pNode);
    unsigned long AIActionStartConversation(CAIActionNode* pNode);
    unsigned long AIActionPlayerCombat(CAIActionNode* pNode);

    CExoString GetHeartbeatScriptName();
    CResRef GetConversationResref();
    void SetConversationDelay(float fDelay, unsigned long oidSpeaker);
    BOOL GetConversationDelay();
    BOOL GetConversationAlienVOSkip();
    BOOL GetConversationInterruptable() { return TRUE; }
    BOOL SendConversationEntry(unsigned long nEntry, BOOL bOneLiner);
    BOOL SendConversationReplies();
    BOOL ReplyConversation(BOOL bPlayer, unsigned long nReply, BOOL bEscape, unsigned long nEntry);
    void SetConversationOwner(unsigned long oidOwner);
    void SetFloatingTextDuration(float fDuration);
    void UpdateFloatingTextDuration();
    void SetPlayerReplyEmotion(unsigned long nEmotion);
    void SetPlayerReplyAnimation(unsigned long nAnimation);
    BOOL StartConversation(unsigned long oidTarget, const CResRef& cDialog, BOOL bPlayHello, BOOL bWideScreen);
    BOOL StopConversation();
    BOOL IsInConversation() { return m_pConversation != NULL; }
    void SetConversationAutoFace(BOOL bAutoFace)
    {
        if (m_pConversation)
        {
            m_pConversation->m_bAutoFace = bAutoFace;
        }
        else
        {
            m_bConversationAutoFace = bAutoFace;
        }
    }
    void SetConversationOwnerForCamera(unsigned long oidOwner)
    {
        if (m_pConversation)
        {
            m_pConversation->SetOwnerForCamera(oidOwner);
        }
        else
        {
            m_oidOwnerForCamera = oidOwner;
        }
    }
    BOOL RemoveObjectFromConversation(unsigned long oidObject);
    BOOL RunConversationOneLiner(const CExoString& sConversation, unsigned long oidListener, BOOL bVisible);
    void SetConversation(const CResRef& cDialog) { m_cConversation = cDialog; }
    unsigned long GetConversationSpeaker()
    {
        if (m_pConversation)
        {
            return m_pConversation->m_oidSpeaker;
        }
        return 0xFFFFFFFF;
    }
    unsigned long GetConversationListener()
    {
        if (m_pConversation)
        {
            return m_pConversation->m_oidListener;
        }
        return 0xFFFFFFFF;
    }
    void SetConversationResumeCount(int nResumeCountRequired)
    {
        if (nResumeCountRequired > 0)
        {
            m_nConversationResumeCount = nResumeCountRequired;
        }
        else
        {
            m_nConversationResumeCount = 0;
        }
    }
    BOOL UpdateConversation();
    void DisplayFloatingText(CExoLocString sText, unsigned long oidListener, unsigned char nGender, const CExoString& sSound, BOOL bQueue, float& fDuration, BOOL bShowPanel, BOOL bBark, BOOL bSkippable, BOOL bVisible, BOOL bAutoSkip);

    CGameObject* m_pParent;                 // +0
    CGameObject* GetParent() const { return m_pParent; }
    int m_nAILevel;                         // +4
    int GetAILevel() { return m_nAILevel; }
    int m_nFaction;                         // +8
    int GetFaction() const { return m_nFaction; }
    unsigned long m_nPriorActivation;       // +12
    CAIActionNode* m_pCurrentActionNode;    // +16
    CExoLinkedList m_lActionQueue;          // +20
    unsigned short m_nNextGroupId;          // +32
    unsigned short m_nCurrentGroupId;       // +34
    unsigned long m_nStartActionCalendarDay;    // +36
    unsigned long m_nStartActionTimeOfDay;      // +40
    unsigned long m_nLastUpdateCalendarDay;     // +44
    unsigned long m_nLastUpdateTimeOfDay;       // +48
    unsigned long m_nAIUpdateDifference;    // +52
    unsigned long m_nAnimationStartCalendarDay; // +56
    unsigned long m_nAnimationStartTimeOfDay;   // +60
    Vector m_vLockOrientation;              // +64
    unsigned long m_oidSpellTarget;         // +76
    int m_nSpellId;                         // +80
    CObjectId m_oidLockOnTarget;            // +84
    BOOL m_bDelayedConversation;                 // +88
    unsigned long m_oidDelayedConversation; // +92
    CResRef m_cConversation;                // +96
    BOOL m_bConversationOneLiner;            // +112
    CConversation* m_pConversation;         // +116
    unsigned long m_oidConversationOwner;   // +120
    int m_nConversationEntry;               // +124
    int m_nConversationReply;               // +128
    int m_nConversationState;               // +132
    BOOL m_bConversationPaused;              // +136
    int m_nConversationFlags;               // +140
    unsigned long m_nConversationResumeCount; // +144
    BOOL m_bConversationAutoFace;            // +148
    unsigned long m_oidOwnerForCamera;      // +152
    int m_nPlayerReplyAnimation;            // +156
    unsigned long m_nFloatingTextCalendarDay; // +160
    unsigned long m_nFloatingTextTimeOfDay;     // +164
    BOOL m_bAIActive;                        // +168
    CSoundCue m_cVoiceCue;                  // +172
    int m_nUserDefinedEventNumber;          // +264
    BOOL m_bPlayerVisible;                   // +268
    double m_fTimeFactor;                   // +272
    CVOSoundBank* m_pVOSoundBank;           // +280
    unsigned char m_pReserved284[4];        // +284, not named yet

    static const int ACTION_IN_PROGRESS;
    static const int ACTION_COMPLETE;
    static const int ACTION_FAILED;
    static const int AI_UPDATE_FREQUENCY;     // between two heartbeats of an object, in milliseconds
    static const int AI_UPDATE_STAGGER;
    static const int AI_TIME_SLICE;           // what one update may spend running actions, in milliseconds
};

#endif
