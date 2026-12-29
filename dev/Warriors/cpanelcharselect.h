#ifndef _CPANELCHARSELECT_H_
#define _CPANELCHARSELECT_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;

class CAurObject;
class C2DA;
class CRebootInfoQuickStart;

///////////////////////////////////////////////////////////////////////////////
//  CCustomizeData
//
//  The abilities and styles of a character made by the player (20 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCustomizeData
{
public:
    CCustomizeData() { Reset(); }
    void Reset()
    {
        m_nBody = 0;
        m_nMind = 0;
        m_nSpirit = 0;
        ResetStyles();
    }
    void ResetStyles()
    {
        m_nStyle1 = -1;
        m_nStyle2 = -1;
    }
    // PC 0x00537FF0
    BOOL HasAbilities() { return m_nBody != 0 || m_nMind != 0 || m_nSpirit != 0; }

    int m_nBody;                            // +0
    int m_nMind;                            // +4
    int m_nSpirit;                          // +8
    int m_nStyle1;                          // +12
    int m_nStyle2;                          // +16
};

///////////////////////////////////////////////////////////////////////////////
//  CCharacterSelectPlayer
//
//  A character of players.2da (120 bytes).
///////////////////////////////////////////////////////////////////////////////

class CCharacterSelectPlayer
{
public:
    CExoString m_sModel;                    // +0
    CExoString m_sPortrait;                 // +12
    int m_nAppearance;                      // +24
    unsigned char m_nGender;                // +28
    int m_nNameStrRef;                      // +32
    int m_nDescriptionStrRef;               // +36
    unsigned int m_nStyle1StrRef;           // +40
    int m_nStyle1;                          // +44
    unsigned int m_nStyle2StrRef;           // +48
    int m_nStyle2;                          // +52
    int m_nBody;                            // +56
    int m_nMind;                            // +60
    int m_nSpirit;                          // +64
    int m_nHealth;                          // +68
    int m_nFocus;                           // +72
    int m_nChi;                             // +76
    int m_nSelectable;                      // +80 (PLAYER_SELECTABLE_)
    CExoString m_sIdleAnimation;            // +84
    CExoString m_sRareAnimation;            // +96
    int m_nTypeStrRef;                      // +108
    BOOL m_bHideInKiosk;                     // +112
    int m_nRow;                             // +116
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharacterSelect
//
//  The selection of the character of a new game (16640 bytes).
///////////////////////////////////////////////////////////////////////////////

class CPanelCharacterSelect : public CGuiPanel
{
public:
    CPanelCharacterSelect(CManagerWarriors* pManager);
    virtual ~CPanelCharacterSelect();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void HandleInputEvent(int nEvent, long nParam);
    virtual void Draw(float fElapsed);

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnMouseWheel(CGuiControl* pControl, long nParam);
    void OnMaster(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnExit(CGuiControl* pControl, long nParam);
    void OnPageUp(CGuiControl* pControl, long nParam);
    void OnPageDown(CGuiControl* pControl, long nParam);
    void OnRStickUp(CGuiControl* pControl, long nParam);
    void OnRStickDown(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnCustomizeButton(CGuiControl* pControl, long nParam);
    void OnHelp(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnLeftTrigger(CGuiControl* pControl, long nParam);
    void OnNameClick(CGuiControl* pControl, long nParam);
    void OnKeyboardCancel(const CExoString& sText);
    void OnKeyboardOK(const CExoString& sText);
    void ClearCustomData();
    void UseCustomData();
    void PlaceModelView();
    void SetDescription(int nPlayer);
    void SetValidRangesOnProgressBars();
    CExoString GetRandomAnimation();
    void ShowKeyboard(CExoString sName, int nGender);
    void CreatePlayersFrom2DA();
    void SetToPlayer(int nPlayer);
    void SetToPlayerIndex(int nAppearance, BOOL bForce);
    void StartKeyboard();
    void UpdateStats(int nDirection);
    CExoString GetAnimName(int);
    void LoadRIMs();
    void LoadRoom();
    void OnDefaultButton(CGuiControl* pControl, long nParam);
    void OnRStickSideMove(CGuiControl* pControl, long nParam);
    void UnloadRIMs();

    CAurObject* m_pModel;                   // +212
    int m_nCurrentPlayer;                   // +216
    CExoString m_sName;                     // +220
    CGui3DSceneView m_cSceneView;           // +232
    CGuiLabel m_lblLegend;                  // +388
    CGuiLabel m_lblTitle;                   // +884
    CGuiLabel m_lblName;                    // +1380
    CGuiButton m_btnName;                   // +1876
    CGuiLabel m_lblDescription;             // +2584
    CGuiLabel m_lblStyle;                   // +3080
    CGuiLabel m_lblStyle1;                  // +3576
    CGuiLabel m_lblStyle2;                  // +4072
    CGuiLabel m_lblMind;                    // +4568
    CGuiLabel m_lblSpirit;                  // +5064
    CGuiLabel m_lblBody;                    // +5560
    CGuiLabel m_lblArrowLeft;               // +6056
    CGuiLabel m_lblArrowRight;              // +6552
    CGuiProgressBar m_pbMind;               // +7048
    CGuiProgressBar m_pbBody;               // +7604
    CGuiProgressBar m_pbSpirit;             // +8160
    CGuiListBox m_lbDescription;            // +8716
    CGuiButton m_btnAccept;                 // +10072
    CGuiButton m_btnTechnique;              // +10780
    CGuiButton m_btnBack;                   // +11488
    CGuiButton m_btnHelp;                   // +12196
    CGuiButton m_btnMaster;                 // +12904
    CGuiLabel m_lblType;                    // +13612
    CGuiLabel m_lblTypeTitle;               // +14108
    CGuiLabel m_lblModelBorder;             // +14604
    CGuiLabel m_lblBodyStat;                // +15100
    CGuiLabel m_lblMindStat;                // +15596
    CGuiLabel m_lblSpiritStat;              // +16092
    CRebootInfoQuickStart* m_pRebootInfo;   // +16588, the demonstration to start
    CCustomizeData* m_pCustomData;          // +16592, the character made by the player
    int m_nReserved16596;                   // +16596, not named yet
    int m_nReserved16600;                   // +16600, not named yet
    int m_nReserved16604;                   // +16604, not named yet
    int m_nReserved16608;                   // +16608, not named yet
    CExoArrayList<CCharacterSelectPlayer*> m_lPlayers;// +16612
    CExoArrayList<int> m_lReserved16624;    // +16624, not named yet
    int m_nReserved16636;                   // +16636, not named yet
};

#endif
