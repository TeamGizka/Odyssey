#ifndef _CPANELMAIN_H_
#define _CPANELMAIN_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;

///////////////////////////////////////////////////////////////////////////////
//  cpanelmain.h
//
//  The panels of the main game screens.
///////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
//  CPanelStatic
//
//  A full screen of static, a random image of NUM_STATIC_IMAGES each time.
///////////////////////////////////////////////////////////////////////////////
#define NUM_STATIC_IMAGES 7

class CPanelStatic : public CGuiPanel
{
public:
    CPanelStatic(CGuiManager* pManager);

    void SetRandomStaticImage();

    int m_abImageShown[NUM_STATIC_IMAGES];  // +212
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiInputPanic
//
//  Shown when the gamepad in use is lost: pauses the game until a button is
//  pressed.
///////////////////////////////////////////////////////////////////////////////
class CGuiInputPanic : public CGuiPanel
{
public:
    CGuiInputPanic(CManagerWarriors* pManager);

    void OnButton(CGuiControl* pControl, long nParam);
    void ResizeToFit();

    CGuiLabel m_lblPanic;                   // +212
    int m_bWasPaused;                       // +708
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelFloatingText
//
//  The text spoken over the head of an object.
///////////////////////////////////////////////////////////////////////////////
class CPanelFloatingText : public CGuiPanel
{
public:
    CPanelFloatingText(CManagerWarriors* pManager);
    virtual ~CPanelFloatingText();

    void SetText(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender, int bBark);
    void ResizeForCurrentText();

    CGuiLabel m_lblText;                    // +212
    CGuiLabel m_lblTextShadow;              // +708
    CGuiLabel m_lblName;                    // +1204
    unsigned char m_pReserved1700[12];      // +1700, not named yet
    unsigned long m_oidSpeaker;             // +1712
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelConversationEntry
///////////////////////////////////////////////////////////////////////////////
class CPanelConversationEntry : public CGuiPanel
{
public:
    enum ePanelSize
    {
        PANEL_SIZE_SMALL = 0
    };

    CPanelConversationEntry(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void SetEntry(const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender);
    void ResizePanel(float fScale);
    void SetPanelSize(ePanelSize nPanelSize, float fScale);
    CExoString GetEntryText();

    CGuiListBox m_lbEntry;
    int m_nListTop;                         // +1568
    int m_nListBottomMargin;                // +1572
    ePanelSize m_nPanelSize;                // +1576
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelConversationReply
///////////////////////////////////////////////////////////////////////////////
class CPanelConversationReply : public CGuiPanel
{
public:
    enum ePanelSize
    {
        PANEL_SIZE_SMALL = 0
    };

    CPanelConversationReply(CManagerWarriors* pManager);
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual CGuiObject* HitCheckMouse(int nX, int nY);
    virtual void Draw(float fElapsed);

    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnEnterButton(CGuiControl* pControl, long nParam);
    void OnExitButton(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void SetEntry(const CExoString& sEntry, unsigned long oidOwner);
    void SetReplies(const CExoLocString* pReplies, const unsigned long* pReplyIndices, unsigned long nReplies, unsigned long oidPlayer, unsigned long oidOwner, unsigned long nEntry, int bEndOfConversation);
    void ResizePanel(float fScale);
    void SetPanelSize(ePanelSize nPanelSize, float fScale);

    CGuiListBox m_lbReplies;
    CGuiLabel m_lblTop;                     // +1568, not named yet
    CGuiLabel m_lblBottom;                  // +2064, not named yet
    int m_nReserved2560;                    // +2560, not named yet
    unsigned char m_pReserved2564[28];      // +2564, not named yet
    ePanelSize m_nPanelSize;                // +2592
    int m_bReplying;                        // +2596
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCurrentSelectedObject
///////////////////////////////////////////////////////////////////////////////
class CPanelCurrentSelectedObject : public CGuiPanel
{
public:
    CPanelCurrentSelectedObject(CManagerWarriors* pManager);
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    void Pulse();

    CGuiLabel m_lblName;                    // +212, m_nUserData holds the object's id
    int m_bFadedOut;                        // +708
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelSaveInProgress
//
//  Shown while the game saves: the save itself runs a few frames after the
//  panel first draws.
///////////////////////////////////////////////////////////////////////////////
class CPanelSaveInProgress : public CGuiPanel
{
public:
    CPanelSaveInProgress(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    CGuiLabel m_lblSaveInProgress;          // +212
    int m_nFrames;                          // +708
    bool m_bSaved;                          // +712
    float m_fTimeLeft;                      // +716
    CExoString m_sSaveName;                 // +720
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharacterRecord
///////////////////////////////////////////////////////////////////////////////
class CPanelCharacterRecord : public CGuiPanel
{
public:
    CPanelCharacterRecord(CManagerWarriors* pManager);
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    void OnProgressButton(CGuiControl* pControl, long nParam);
    void OnLevelUp(CGuiControl* pControl, long nParam);
    void OnX(CGuiControl* pControl, long nParam);
    void OnY(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void PlaceModelView();

    unsigned char m_pReserved212[19224];    // +212, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharacterLevelUp
///////////////////////////////////////////////////////////////////////////////
class CPanelCharacterLevelUp : public CGuiPanel
{
public:
    CPanelCharacterLevelUp(CManagerWarriors* pManager);
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    void OnAddPoint(CGuiControl* pControl, long nParam);
    void OnRemovePoint(CGuiControl* pControl, long nParam);
    void OnRecommendedConfirmed(CGuiControl* pControl, long nParam);
    void OnAbortAccept(CGuiControl* pControl, long nParam);
    void OnLeftControl(CGuiControl* pControl, long nParam);
    void OnRightControl(CGuiControl* pControl, long nParam);
    void AdjustCurrent(int nChange);
    void DoRecommended();
    void PlaceModelView();

    unsigned char m_pReserved212[17720];    // +212, not named yet
    float m_fAddPointAlpha;                 // +17932
    unsigned char m_pReserved17936[1888];   // +17936, not named yet
    int m_nPointsRemaining;                 // +19824
    unsigned char m_pReserved19828[28];     // +19828, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharacterProgress
///////////////////////////////////////////////////////////////////////////////
class CPanelCharacterProgress : public CGuiPanel
{
public:
    CPanelCharacterProgress(CManagerWarriors* pManager);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);

    unsigned char m_pReserved212[4];        // +212, not named yet
    CExoString m_sReserved216;              // +216, not named yet
    CGuiLabel m_lblTitle;                   // +228
    CGuiLabel m_lblReserved724;             // +724, not named yet
    CGuiListBox m_lbProgress;               // +1220
    CGuiNavigable m_cReserved2576;          // +2576, not named yet
    unsigned char m_pReserved2744[540];     // +2744, not named yet
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleTraining
///////////////////////////////////////////////////////////////////////////////
class CPanelStyleTraining : public CGuiPanel
{
public:
    CPanelStyleTraining(CManagerWarriors* pManager);

    CGuiLabel m_lblText;                    // +212
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelPaused
///////////////////////////////////////////////////////////////////////////////
class CPanelPaused : public CGuiPanel
{
public:
    CPanelPaused(CManagerWarriors* pManager);

    void ResizeHorizontally();

    CGuiLabel m_lblPaused;                  // +212
    CGuiLabel m_lblLabel2;                  // +708
    CGuiLabel m_lblLabel3;                  // +1204
    CGuiLabel m_lblLabel4;                  // +1700
    CGuiLabel m_lblLabel5;                  // +2196
    CGamePause m_cGamePause;                // +2692
};

#endif
