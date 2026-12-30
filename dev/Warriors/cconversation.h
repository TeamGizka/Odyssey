#ifndef _CCONVERSATION_H_
#define _CCONVERSATION_H_

#include "exobase.h"
#include "exoresman.h"
#include "cobjectid.h"

class CGameObject;
class CResGFF;

///////////////////////////////////////////////////////////////////////////////
//  CConversationLinkEntry
//
//  A link from one node of a conversation to another, with the script that
//  makes it active.
///////////////////////////////////////////////////////////////////////////////

class CConversationLinkEntry
{
public:
    CConversationLinkEntry()
    {
        m_bReverseCond = FALSE;
        m_nDesignerNumber = 0;
        m_nIndex = 0xFFFFFFFF;
    }

    CExoString m_sActive;                   // +0
    BOOL m_bReverseCond;                    // +12
    int m_nDesignerNumber;                  // +16
    unsigned long m_nIndex;                 // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CConversationLinkReply
//
//  A link from an entry to one of its replies, with the script that makes it
//  active.
//
//  [INFERRED] A class of its own beside CConversationLinkEntry, as the two link
//  classes of the lineage's dialog: the image lists the link destructor behind
//  the entry's, though Cleanup frees an entry's reply links first.
///////////////////////////////////////////////////////////////////////////////

class CConversationLinkReply
{
public:
    CConversationLinkReply()
    {
        m_bReverseCond = FALSE;
        m_nDesignerNumber = 0;
        m_nIndex = 0xFFFFFFFF;
    }

    CExoString m_sActive;                   // +0
    BOOL m_bReverseCond;                    // +12
    int m_nDesignerNumber;                  // +16
    unsigned long m_nIndex;                 // +20
};

///////////////////////////////////////////////////////////////////////////////
//  CConversationAnimation
//
//  An animation and emotion a participant plays with an entry.
///////////////////////////////////////////////////////////////////////////////

#define CONVERSATION_ANIMATION_NONE     0xFFFF
#define CONVERSATION_EMOTION_NONE       0xFFFF
#define CONVERSATION_INDEX_OWNER        -1
#define CONVERSATION_INDEX_PLAYER       -2

class CConversationAnimation
{
public:
    CConversationAnimation()
    {
        m_nIndex = -1;
        m_nAnimation = 0;
    }

    int m_nIndex;                           // +0
    unsigned short m_nAnimation;            // +4
    unsigned short m_nEmotion;              // +6
};

///////////////////////////////////////////////////////////////////////////////
//  CConversationEntry
//
//  A line spoken by a creature of the conversation (132 bytes).
///////////////////////////////////////////////////////////////////////////////

class CConversationEntry
{
public:
    CConversationEntry()  // PC 0x0044CDB0
    {
        m_pReplies = NULL;
        m_nReplies = 0;
        m_bSkippable = TRUE;
        m_nSpeakerIndex = CONVERSATION_INDEX_OWNER;
        m_nListenerIndex = CONVERSATION_INDEX_PLAYER;
        m_pAnimations = NULL;
        m_nAnimations = 0;
    }

    int m_nSpeakerIndex;                    // +0
    int m_nListenerIndex;                   // +4
    CExoLocString m_lsText;                 // +8
    CConversationLinkReply* m_pReplies;     // +28
    unsigned long m_nReplies;               // +32
    CExoString m_sScriptEntry;              // +36
    CExoString m_sScriptCamEntry;           // +48
    CExoString m_sCameraEntry;              // +60
    CExoString m_sScript;                   // +72
    CExoString m_sScriptCamReplies;         // +84
    CExoString m_sCameraReplies;            // +96
    CExoString m_sVoiceOver;                // +108
    unsigned char m_bSkippable;             // +120
    CConversationAnimation* m_pAnimations;  // +124
    unsigned long m_nAnimations;            // +128
};

///////////////////////////////////////////////////////////////////////////////
//  CConversationReply
//
//  A line the player can choose (44 bytes).
///////////////////////////////////////////////////////////////////////////////

class CConversationReply
{
public:
    CConversationReply()
    {
        m_nAnimation = CONVERSATION_ANIMATION_NONE;
        m_nEmotion = CONVERSATION_EMOTION_NONE;
        m_pEntries = NULL;
        m_nEntries = 0;
    }

    CExoLocString m_lsText;                 // +0
    CConversationLinkEntry* m_pEntries;     // +20
    unsigned long m_nEntries;               // +24
    CExoString m_sScript;                   // +28
    unsigned short m_nAnimation;            // +40
    unsigned short m_nEmotion;              // +42
};

///////////////////////////////////////////////////////////////////////////////
//  CConversationTag
//
//  A participant of a conversation, by tag, and the object found for it.
///////////////////////////////////////////////////////////////////////////////

class CConversationTag
{
public:
    CConversationTag()
    {
        m_oidObject = 0xFFFFFFFF;
    }

    CExoString m_sTag;                      // +0
    unsigned long m_oidObject;              // +12
};

///////////////////////////////////////////////////////////////////////////////
//  CConversation
//
//  A running conversation: its dialog file, owner and camera (124 bytes).
///////////////////////////////////////////////////////////////////////////////


#define CONVERSATION_SECONDS_PER_CHAR   (0.15f * 0.75f)

class CConversation
{
public:
    CConversation();
    virtual ~CConversation() { Cleanup(); }

    void ClearConversationOwnerInObject(unsigned long oidObject);
    BOOL LoadConversation(CResGFF* pGFF, BOOL bLoadReplies);
    BOOL RemovePlayer(unsigned long oidPlayer);
    BOOL HasPlayer() { return m_oidPlayer != 0xFFFFFFFF; }
    void SetPlayer(unsigned long oidPlayer, unsigned char nGender)
    {
        m_oidPlayer = oidPlayer;
        m_nPlayerGender = nGender;
    }
    void SetOwnerForCamera(unsigned long oidOwner);
    CGameObject* GetObject(CGameObject* pOwner, int nIndex, BOOL bSpeaker);
    BOOL CheckScript(CGameObject* pObject, const CExoString& sScript, BOOL bReverseCond, int nDesignerNumber);
    void RunScript(CGameObject* pObject, const CExoString& sScript);
    // PC 0x004D8E10
    void RunEndConversationScript(CGameObject* pOwner)
    {
        CExoString sScript(m_cEndConversation.GetResRefStr());
        RunScript(pOwner, sScript);
    }
    // PC 0x00479930
    CExoString GetCameraTagEntry()
    {
        if (m_pEntries && m_nCurrentEntry < m_nEntries)
        {
            return m_pEntries[m_nCurrentEntry].m_sCameraEntry;
        }
        return CExoString("");
    }
    // PC 0x00479980
    CExoString GetCameraTagReplies()
    {
        if (m_pEntries && m_nCurrentEntry < m_nEntries)
        {
            return m_pEntries[m_nCurrentEntry].m_sCameraReplies;
        }
        return CExoString("");
    }
    int GetStartEntry(CGameObject* pOwner);
    BOOL GetStartEntryOneLiner(CGameObject* pOwner, unsigned long& oidSpeaker, CExoLocString& lsText, CExoString& sVoiceOver, CExoString& sScriptEntry, CExoString& sScript, CConversationAnimation** ppAnimations, unsigned long& nAnimations);
    static float CalculateTextDuration(const CExoLocString& lsText, unsigned long oidSpeaker, unsigned char nGender, unsigned long nMinimum);
    BOOL HandleReply(BOOL bPlayer, CGameObject* pOwner, unsigned long nReply, BOOL bEscape, unsigned long nEntry);
    void DisplayConversationEntry(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender);
    void DisplayFloatingText(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender, const CExoString& sSound, BOOL bQueue, unsigned long oidLastSpeaker, float& fDuration, BOOL bBark, BOOL bSkippable, BOOL bClear);
    static void ModifyNonConversationGUIs(BOOL bVisible);
    void SetPlayerReplyEmotion(unsigned long nReply);
    void SetPlayerReplyAnimation(unsigned long nReply);
    BOOL SendConversationEntry(CGameObject* pOwner, unsigned long nEntry, BOOL bOneLiner);
    void DisplayConversationReplies(const CExoLocString* pReplies, const unsigned long* pReplyIndices, unsigned long nReplies, unsigned long oidPlayer);
    void Cleanup();
    BOOL SendConversationReplies(CGameObject* pOwner);

    unsigned long m_nEntries;               // +4
    CConversationEntry* m_pEntries;         // +8
    unsigned long m_nReplies;               // +12
    CConversationReply* m_pReplies;         // +16
    unsigned long m_nStartingEntries;       // +20
    CConversationLinkEntry* m_pStartingEntries;  // +24
    CResRef m_cEndConversation;             // +28
    unsigned long m_oidPlayer;              // +44
    unsigned char m_nPlayerGender;          // +48
    BOOL m_bEndOfConversation;              // +52
    unsigned long m_nCurrentEntry;          // +56
    unsigned char m_nCurrentPlayerGender;   // +60
    unsigned long m_oidLastObject;       // +64
    unsigned long GetCurrentPlayer() const { return m_oidPlayer != 0xFFFFFFFF ? m_oidLastObject : 0xFFFFFFFF; }
    unsigned long m_oidConversationOwner;   // +68
    CConversationTag* m_pTags;              // +72
    unsigned long m_nTags;                  // +76
    unsigned long m_oidLastEntrySpeaker;    // +80
    unsigned long m_oidLastReplySpeaker;    // +84
    unsigned long m_oidSpeaker;             // +88
    unsigned long m_oidListener;            // +92
    BOOL m_bAutoFace;                       // +96
    unsigned long m_oidOwnerForCamera;      // +100
    CResRef m_cResRef;                      // +104
    int m_nConversationNumber;              // +120
};

#endif
