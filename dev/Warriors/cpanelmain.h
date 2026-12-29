#ifndef _CPANELMAIN_H_
#define _CPANELMAIN_H_

#include "autorimloader.h"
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
    void SetRandomImage(int);

    int m_abImageShown[NUM_STATIC_IMAGES];  // +212

    static const char* m_pSplashScreens[NUM_STATIC_IMAGES];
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
    BOOL m_bWasPaused;                       // +708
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
    void SetReplies(const CExoLocString* pReplies, const unsigned long* pReplyIndices, unsigned long nReplies, unsigned long oidPlayer, unsigned long oidOwner, unsigned long nEntry, BOOL bEndOfConversation);
    void ResizePanel(float fScale);
    void SetPanelSize(ePanelSize nPanelSize, float fScale);
    void OnSelectReply(CGuiControl* pControl, long nParam);
    void SetRepliesVisible(BOOL bVisible);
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
    BOOL m_bNoReplies;                       // +2560
    unsigned long m_oidOwner;               // +2564
    unsigned long m_oidPlayer;              // +2568
    unsigned long m_nEntry;                 // +2572
    BOOL m_bEndOfConversation;               // +2576
    int m_nSelectedReply;                   // +2580
    int m_nListTop;                         // +2584
    int m_nListBottomMargin;                // +2588
    ePanelSize m_nPanelSize;                // +2592
    BOOL m_bReplying;                        // +2596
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
    void SetText(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender, BOOL bBark);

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
    void OnRespawnButton(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblDeath;                   // +212
    CGuiLabel m_lblDead;                    // +708
    CGuiButton m_btnLoad;                   // +1204
    CGuiButton m_btnReload;                 // +1912
    CGuiButton m_btnQuit;                   // +2620
    int m_nReserved3328;                    // +3328, not named yet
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
    BOOL m_bFadedOut;                        // +708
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
    virtual ~CPanelCharacterRecord();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    void OnProgressButton(CGuiControl* pControl, long nParam);
    void OnLevelUp(CGuiControl* pControl, long nParam);
    void OnX(CGuiControl* pControl, long nParam);
    void OnY(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void PlaceModelView();
    void GrabModelView();
    void AddPlayerModel(CExoString sModel);
    void AddPlayerModel(int nAppearance);
    void PlaceLevelCurrent();
    void PlaceLevelNext();
    void LoadRoom();
    void OnBlack(CGuiControl* pControl, long nParam);
    void PositionCurrentLevelLabel();
    void PositionNextLevelLabel();
    void ShowInventory();

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblName;                    // +708
    CGuiLabel m_lblBaseScores;              // +1204
    CGuiLabel m_lblBody;                    // +1700
    CGuiLabel m_lblMind;                    // +2196
    CGuiLabel m_lblSpirit;                  // +2692
    CGuiLabel m_lblBodyDisplay;             // +3188
    CGuiLabel m_lblMindDisplay;             // +3684
    CGuiLabel m_lblSpiritDisplay;           // +4180
    CGuiLabel m_lblHealth;                  // +4676
    CGuiLabel m_lblFocus;                   // +5172
    CGuiLabel m_lblChi;                     // +5668
    CGuiLabel m_lblHealthDisplay;           // +6164
    CGuiLabel m_lblFocusDisplay;            // +6660
    CGuiLabel m_lblChiDisplay;              // +7156
    CGuiLabel m_lblLevel;                   // +7652
    CGuiLabel m_lblLevelDisplay;            // +8148
    CGuiProgressBar m_pbLevel;              // +8644
    CGuiLabel m_lblLevelCurrent;            // +9200
    CGuiLabel m_lblLevelNext;               // +9696
    CGuiLabel m_lblCashSign;                // +10192
    CGuiLabel m_lblCashDisplay;             // +10688
    CGuiLabel m_lblLevelUp;                 // +11184
    CGuiLabel m_lblModelBorder;             // +11680
    CGuiButton m_btnConversation;           // +12176
    CGuiButton m_btnTechniques;             // +12884
    CGuiButton m_btnStats;                  // +13592
    CGuiButton m_btnBack;                   // +14300
    CGuiButton m_btnLevelUp;                // +15008
    CGuiLabel m_lblGoodEvilBack;            // +15716
    CGuiSlider m_slGoodEvil;                // +16212
    CGuiLabel m_lblReserved16944;           // +16944, not named yet
    CGuiLabel m_lblReserved17440;           // +17440, not named yet
    CGuiLabel m_lblLegend;                  // +17936
    CGuiLabel m_lblCharacter;               // +18432
    int m_nReserved18928;                   // +18928, not named yet
    CGuiLabel m_lblReserved18932;           // +18932, not named yet
    int m_nReserved19428;                   // +19428, not named yet
    CAutoFullscreenGuiRimLoader m_cRimLoader;// +19432
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharacterLevelUp
///////////////////////////////////////////////////////////////////////////////
class CPanelCharacterLevelUp : public CGuiPanel
{
public:
    CPanelCharacterLevelUp(CManagerWarriors* pManager);
    virtual ~CPanelCharacterLevelUp();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    void OnAddPoint(CGuiControl* pControl, long nParam);
    void OnRemovePoint(CGuiControl* pControl, long nParam);
    void OnRecommendedConfirmed(CGuiControl* pControl, long nParam);
    void OnAbortAccept(CGuiControl* pControl, long nParam);
    void OnLeftControl(CGuiControl* pControl, long nParam);
    void OnRightControl(CGuiControl* pControl, long nParam);
    void OnUpControl(CGuiControl* pControl, long nParam);
    void OnDownControl(CGuiControl* pControl, long nParam);
    void OnControlEnter(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    void AcceptChanges(CGuiControl* pControl, long nParam);
    void OnAbort(CGuiControl* pControl, long nParam);
    void OnDoneButton(CGuiControl* pControl, long nParam);
    void SetupBodyDisplay();
    void SetupMindDisplay();
    void SetupSpiritDisplay();
    void ApplyAdvancement();
    void AdjustCurrent(int nChange);
    void DoRecommended();
    void PlaceModelView();
    void CycleHilight(bool);
    void GrabModelView();
    void LoadRoom();
    void OnRecommendPoint(CGuiControl* pControl, long nParam);
    void OnRecommended(CGuiControl* pControl, long nParam);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabelHilight m_lblBody;             // +708
    CGuiLabelHilight m_lblMind;             // +1400
    CGuiLabelHilight m_lblSpirit;           // +2092
    CGuiLabel m_lblBodyDisplay;             // +2784
    CGuiLabel m_lblMindDisplay;             // +3280
    CGuiLabel m_lblSpiritDisplay;           // +3776
    CGuiLabel m_lblHealth;                  // +4272
    CGuiLabel m_lblFocus;                   // +4768
    CGuiLabel m_lblChi;                     // +5264
    CGuiLabel m_lblHealthDisplay;           // +5760
    CGuiLabel m_lblFocusDisplay;            // +6256
    CGuiLabel m_lblChiDisplay;              // +6752
    CGuiLabel m_lblLevel;                   // +7248
    CGuiLabel m_lblLevelDisplay;            // +7744
    CGuiLabel m_lblReserved8240;            // +8240, not named yet
    CGuiLabel m_lblReserved8736;            // +8736, not named yet
    CGuiLabel m_lblReserved9232;            // +9232, not named yet
    CGuiLabel m_lblReserved9728;            // +9728, not named yet
    CGuiLabel m_lblReserved10224;           // +10224, not named yet
    CGuiLabel m_lblReserved10720;           // +10720, not named yet
    CGuiLabel m_lblReserved11216;           // +11216, not named yet
    CGuiLabel m_lblReserved11712;           // +11712, not named yet
    CGuiLabel m_lblBaseScores;              // +12208
    CGuiLabel m_lblBodyL;                   // +12704
    CGuiLabel m_lblBodyR;                   // +13200
    CGuiLabel m_lblMindL;                   // +13696
    CGuiLabel m_lblMindR;                   // +14192
    CGuiLabel m_lblSpiritL;                 // +14688
    CGuiLabel m_lblSpiritR;                 // +15184
    CGuiLabel m_lblBorder;                  // +15680
    CGuiLabel m_lblPoints;                  // +16176
    CGuiLabel m_lblPointsDisplay;           // +16672
    CGuiLabel m_lblHelp;                    // +17168
    CGuiButton m_btnDone;                   // +17664
    CGuiButton m_btnBalanced;               // +18372
    CGuiButton m_btnCancel;                 // +19080
    int m_nBody;                            // +19788
    int m_nMind;                            // +19792
    int m_nSpirit;                          // +19796
    int m_nHealth;                          // +19800
    int m_nFocus;                           // +19804
    int m_nChi;                             // +19808
    int m_nBodyAdded;                       // +19812
    int m_nMindAdded;                       // +19816
    int m_nSpiritAdded;                     // +19820
    int m_nPointsRemaining;                 // +19824
    CExoString m_sPoints;                   // +19828
    CGuiControl* m_pCurrentControl;         // +19840
    Vector m_vAddedColor;                   // +19844
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharacterProgress
///////////////////////////////////////////////////////////////////////////////
class CPanelCharacterProgress : public CGuiPanel
{
public:
    CPanelCharacterProgress(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed)
    {
        CGuiPanel::Draw(fElapsed);
    }

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);

    unsigned char m_pReserved212[4];        // +212, not named yet
    CExoString m_sReserved216;              // +216, not named yet
    CGuiLabel m_lblTitle;                   // +228
    CGuiLabel m_lblLegend;                  // +724
    CGuiListBox m_lbMain;                   // +1220
    CGuiButton m_btnBack;                   // +2576
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleTraining
///////////////////////////////////////////////////////////////////////////////
class CPanelStyleTraining : public CGuiPanel
{
public:
    CPanelStyleTraining(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed)
    {
        CGuiPanel::Draw(fElapsed);
    }

    CGuiLabel m_lblText;                    // +212
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelStyleTrainingPopup
///////////////////////////////////////////////////////////////////////////////
#define NUM_STYLE_TRAINING_OPTIONS  3

class CPanelStyleTrainingPopup : public CGuiPanel
{
public:
    CPanelStyleTrainingPopup(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed)
    {
        CGuiPanel::Draw(fElapsed);
    }

    CGuiLabel m_lblReturn;                  // +212
    CGuiListBox m_lbOptions;                // +708
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelPaused
///////////////////////////////////////////////////////////////////////////////
class CPanelPaused : public CGuiPanel
{
public:
    CPanelPaused(CManagerWarriors* pManager);
    virtual void Draw(float fElapsed)
    {
        CGuiPanel::Draw(fElapsed);
    }

    void ResizeHorizontally();
    void ShowController();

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
