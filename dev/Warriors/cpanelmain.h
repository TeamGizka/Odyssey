#ifndef _CPANELMAIN_H_
#define _CPANELMAIN_H_

#include "cgui.h"
#include "cguimanager.h"
#include "cguicontrol.h"
#include "cgamepause.h"

class CManagerWarriors;
class CGameObject;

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
//  CPanelConversationEntry
///////////////////////////////////////////////////////////////////////////////
class CPanelConversationEntry : public CGuiPanel
{
public:
    enum ePanelSize
    {
        PANEL_SIZE_SMALL = 0,
        PANEL_SIZE_MEDIUM,
        PANEL_SIZE_LARGE
    };

    CPanelConversationEntry(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed);

    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void SetEntry(const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender);
    void ResizePanel(float fScale);
    void SetPanelSize(ePanelSize nPanelSize, float fScale);
    CExoString GetEntryText();
    int GetPanelSizeHeight()
    {
        int nHeight = 0;
        switch (m_nPanelSize)
        {
        case PANEL_SIZE_SMALL:
            nHeight = 0;
            break;
        case PANEL_SIZE_MEDIUM:
            nHeight = 81;
            break;
        case PANEL_SIZE_LARGE:
            nHeight = 121;
            break;
        }
        return nHeight;
    }

    CGuiListBox m_lbEntry;
    int m_nListTop;                         // +1568
    int m_nListBottomMargin;                // +1572
    ePanelSize m_nPanelSize;                // +1576
};

///////////////////////////////////////////////////////////////////////////////
//  CGuiLabelHilightReply
//
//  A line the player can choose in the list of replies.
///////////////////////////////////////////////////////////////////////////////
class CGuiLabelHilightReply : public CGuiLabelHilight
{
public:
    unsigned long m_nReplyIndex;            // +692
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelConversationReply
///////////////////////////////////////////////////////////////////////////////
class CPanelConversationReply : public CGuiPanel
{
public:
    enum ePanelSize
    {
        PANEL_SIZE_SMALL = 0,
        PANEL_SIZE_MEDIUM,
        PANEL_SIZE_LARGE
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
    int GetPanelSizeHeight()
    {
        int nHeight = 0;
        switch (m_nPanelSize)
        {
        case PANEL_SIZE_SMALL:
            nHeight = 0;
            break;
        case PANEL_SIZE_MEDIUM:
            nHeight = 81;
            break;
        case PANEL_SIZE_LARGE:
            nHeight = 121;
            break;
        }
        return nHeight;
    }

    CGuiListBox m_lbReplies;
    CGuiLabel m_lblArrowLeft;               // +1568
    CGuiLabel m_lblArrowRight;              // +2064
    int m_bNoReplies;                       // +2560
    unsigned long m_oidOwner;               // +2564
    unsigned long m_oidPlayer;              // +2568
    unsigned long m_nEntry;                 // +2572
    int m_bEndOfConversation;               // +2576
    int m_nSelectedReply;                   // +2580
    int m_nListTop;                         // +2584
    int m_nListBottomMargin;                // +2588
    ePanelSize m_nPanelSize;                // +2592
    int m_bReplying;                        // +2596
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelFloatingText
//
//  The text spoken over the head of an object, with a close label below it.
///////////////////////////////////////////////////////////////////////////////
class CPanelFloatingText : public CGuiPanel
{
public:
    CPanelFloatingText(CManagerWarriors* pManager);

    void ResizeForCurrentText();
    void SetText(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender, int bBark);

    CGuiLabel m_lblText;                    // +212
    CGuiLabel m_lblClose;                   // +708
    CGuiLabel m_lblIcon;                    // +1204
    int m_nRight;                           // +1700
    int m_nBottom;                          // +1704
    int m_nWidth;                           // +1708
    unsigned long m_oidSpeaker;             // +1712
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelPlayerDeath
//
//  Shown when the player dies: load a game, load the last one or quit.
///////////////////////////////////////////////////////////////////////////////
class CPanelPlayerDeath : public CGuiPanel
{
public:
    CPanelPlayerDeath(CManagerWarriors* pManager);

    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnLoadMR(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnConfirmTitle(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblDeath;                   // +212
    CGuiLabel m_lblDead;                    // +708
    CGuiButton m_btnLoad;                   // +1204
    CGuiButton m_btnReload;                 // +1912
    CGuiButton m_btnQuit;                   // +2620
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
    void SetCurrentSelectedObject(CGameObject* pObject);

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

    void ResizeHorizontally(); void ShowController();

    CGuiLabel m_lblPaused;                  // +212
    CGuiLabel m_lblLabel2;                  // +708
    CGuiLabel m_lblLabel3;                  // +1204
    CGuiLabel m_lblLabel4;                  // +1700
    CGuiLabel m_lblLabel5;                  // +2196
    CGamePause m_cGamePause;                // +2692
};

// PC 0x00408C60
inline void CManagerWarriors::NewCurrentSelectedObject()
{
    m_pPanel100 = new CPanelCurrentSelectedObject(this);
    AddPanel(m_pPanel100, FALSE, TRUE);
}

#endif
