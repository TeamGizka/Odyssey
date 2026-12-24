#ifndef __SWGUIDIALOG_H__
#define __SWGUIDIALOG_H__

#include "swguiabilitieschargen.h"
#include "swguiingamecharacter.h"

class CExoSoundSource;

class CSWGuiDialog : public CSWGuiPanel
{
public:

    enum DialogInputEvent
    {
        GUIEVENT_REPLY_1 = 254,
        GUIEVENT_REPLY_2 = 255,
        GUIEVENT_REPLY_3 = 256,
        GUIEVENT_REPLY_4 = 257,
        GUIEVENT_REPLY_5 = 258,
        GUIEVENT_REPLY_6 = 259,
        GUIEVENT_REPLY_7 = 260,
        GUIEVENT_REPLY_8 = 261,
        GUIEVENT_REPLY_9 = 262
    };

    enum { MAX_REPLIES = 30, NUMBERED_REPLIES = 9 };
    CSWGuiDialog(CSWGuiManager* pManager);

    virtual void HandleInputEvent(int nEvent, int nState);
    virtual BOOL SelectReply(int nReply);
    virtual void Reset();
    virtual void SetReplies(int nCount, CExoString* pReplies,
                            unsigned long* pReplyIndices, int nStartIndex,
                            BOOL bShowReplies);
    virtual OBJECT_ID SetOwner(OBJECT_ID nOwner)  // PC 0x0070E380 GOG 0x0070E110 Xbox 0x000E8A60
    {
        m_nOwner = nOwner;
        return nOwner;
    }
    virtual void SetDialogMessage(const CExoString& sMessage);
    virtual void ShowDialogMessage();
    virtual BOOL HandleSelectReply(CSWGuiControl* pControl);

    void EndDialog();
    void SetReplyActive(CSWGuiControl* pControl);
    void SetReplyInactive(CSWGuiControl* pControl);
    int GetReplyIndex(int nReply);

    unsigned long m_nReplyContext;
    int m_nSelectedReply;
    int m_nReplyCount;
    CSWGuiLabel m_lblReply[MAX_REPLIES];
    unsigned long m_aReplyIndex[MAX_REPLIES];
    OBJECT_ID m_nOwner;
    CSWGuiListBox m_lbReplies;
    CSWGuiLabel m_lblMessage;
    Vector m_vReplyColor;
    Vector m_vReplyHighlightColor;
    CExoString m_sMessage;
    unsigned long m_bDialogActive : 1;
    unsigned long m_bDialogWaiting : 1;
    unsigned long m_bDialogEnded : 1;
};

struct CSWGuiZeroExtent : public CSWGuiExtent
{
    CSWGuiZeroExtent()
    {
        m_nHeight = 0;
        m_nWidth = 0;
        m_nTop = 0;
        m_nLeft = 0;
    }
};

class CSWGuiDialogLetterbox : public CSWGuiPanel
{
public:

    enum Position
    {
        POSITION_TOP = 1,
        POSITION_BOTTOM = 2,
        POSITION_MIDDLE = 3
    };

    CSWGuiDialogLetterbox(CSWGuiManager* pManager);

    virtual void SetExtent(const CSWGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    BOOL IsFadeDone();
    int GetLetterboxChangeHeight(const float& fElapsed);
    int GetLetterboxChangeTop(const float& fElapsed);
    void SetExtentSpecial(CSWGuiExtent cExtent);
    void SetTop();
    void SetBottom();
    CSWGuiManager* SetMiddle();
    void ResetFade();
    void SetFade(BOOL bFadeIn, float fDelay, float fLength,
                 const Vector& vColor);

    CSWGuiZeroExtent m_cTarget;
    CSWGuiZeroExtent m_cStart;
    int m_nPosition;
    BOOL m_bDone;
    CExoString m_sFadeText;
    float m_fFadeDelay;
    float m_fFadeLength;
    float m_fFadeTime;
    BOOL m_bFadeIn;
    void Reset();
};

class CSWGuiDialogTop : public CSWGuiPanel
{
public:
    CSWGuiDialogTop(CSWGuiManager* pManager, const CResRef& cFont,
                    const Vector& vColor);

    void SetReply(const CExoString& sReply);

    CSWGuiLabel m_lblReply;
    void HandleButtonChoice(CSWGuiControl*);
    void SetReplies(int, CExoString*);
};

class CSWGuiDialogCinematic : public CSWGuiDialog
{
public:
    CSWGuiDialogCinematic(CSWGuiManager* pManager);
    virtual ~CSWGuiDialogCinematic();

    virtual void SetExtent(const CSWGuiExtent& cExtent);
    virtual BOOL SelectReply(int nReply);
    virtual void Reset();
    virtual void SetReplies(int nCount, CExoString* pReplies,
                            unsigned long* pReplyIndices, int nStartIndex,
                            BOOL bShowReplies);
    virtual void ShowDialogMessage();

    CSWGuiDialogTop* m_pTop;
};

class CSWGuiDialogComputerInfo
{
public:
    CSWGuiLabel m_lblName;
    CSWGuiLabel m_lblValue;
};

class CSWGuiDialogComputer : public CSWGuiDialog
{
public:

    enum InfoIndex
    {
        INFO_COMP_SKILL = 0,
        INFO_REP_SKILL = 1,
        INFO_COMP_SPIKES = 2,
        INFO_REP_UNITS = 3
    };

    CSWGuiDialogComputer(CSWGuiManager* pManager);
    virtual ~CSWGuiDialogComputer();

    virtual void HandleInputEvent(int nEvent, int nState);
    virtual void OnPanelAdded();
    virtual void OnPanelRemoved();
    virtual void SetReplies(int nCount, CExoString* pReplies,
                            unsigned long* pReplyIndices, int nStartIndex,
                            BOOL bShowReplies);
    virtual void SetDialogMessage(const CExoString& sMessage);
    SWGUI_PCVIRTUAL CExoString GetFullScreenBG();

    void UpdateSkills();
    void SetType(unsigned char nType);

    CSWGuiDialogComputerInfo m_aInfo[4];
    CSWGuiListBox m_lbMessage;
#ifdef _XBOX
    CSWGuiLabel m_lblRAnalog;
    CSWGuiLabel m_lblBar[6];
#else
    CSWGuiLabel m_lblBar[10];
#endif
    CExoSoundSource* m_pSound;
    void HandleButtonChoice(CSWGuiControl*);
};

class CSWGuiDialogComputerCamera : public CSWGuiDialog
{
public:
    CSWGuiDialogComputerCamera(CSWGuiManager* pManager);
    virtual ~CSWGuiDialogComputerCamera();
    void SetLiveFeedMessageVisible(BOOL bVisible);

    CSWGuiLabel m_lblCameraTitle;
    CSWGuiBlackenedLabel m_lblReturn;
    CSWGuiDialogTop* m_pTop;
};

#endif
