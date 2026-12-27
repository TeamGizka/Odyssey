///////////////////////////////////////////////////////////////////////////////
//  cpanelcharmodel.h
//
//  The panel that makes a character: its abilities first, then its style.
///////////////////////////////////////////////////////////////////////////////

#ifndef _CPANELCHARMODEL_H_
#define _CPANELCHARMODEL_H_

#include "cgui.h"
#include "cguicontrol.h"

class CManagerWarriors;
class CCustomizeData;
class CAurObject;
class StringCallBack;

// The rows of gui_char_model: where a control stands in the first step, and
// in the style step.
enum
{
    CHAR_MODEL_MOVE_ROOM = 0,
    CHAR_MODEL_MOVE_ROOM_STYLE,
    CHAR_MODEL_MOVE_LEFT_ARROW,
    CHAR_MODEL_MOVE_LEFT_ARROW_STYLE,
    CHAR_MODEL_MOVE_RIGHT_ARROW,
    CHAR_MODEL_MOVE_RIGHT_ARROW_STYLE,
    CHAR_MODEL_MOVE_BODY_BAR,
    CHAR_MODEL_MOVE_BODY_BAR_STYLE,
    CHAR_MODEL_MOVE_MIND_BAR,
    CHAR_MODEL_MOVE_MIND_BAR_STYLE,
    CHAR_MODEL_MOVE_SPIRIT_BAR,
    CHAR_MODEL_MOVE_SPIRIT_BAR_STYLE,
    CHAR_MODEL_MOVE_POINTS_LEFT,
    CHAR_MODEL_MOVE_BODY_STAT,
    CHAR_MODEL_MOVE_BODY_STAT_STYLE,
    CHAR_MODEL_MOVE_MIND_STAT,
    CHAR_MODEL_MOVE_MIND_STAT_STYLE,
    CHAR_MODEL_MOVE_SPIRIT_STAT,
    CHAR_MODEL_MOVE_SPIRIT_STAT_STYLE,
    CHAR_MODEL_MOVE_BODY,
    CHAR_MODEL_MOVE_BODY_STYLE,
    CHAR_MODEL_MOVE_MIND,
    CHAR_MODEL_MOVE_MIND_STYLE,
    CHAR_MODEL_MOVE_SPIRIT,
    CHAR_MODEL_MOVE_SPIRIT_STYLE,
    NUM_CHAR_MODEL_MOVES
};

///////////////////////////////////////////////////////////////////////////////
//  CPanelCharacterModelSelect
///////////////////////////////////////////////////////////////////////////////
class CPanelCharacterModelSelect : public CGuiPanel
{
public:
    enum eCustomSteps
    {
        CUSTOM_STEP_STATS = 0,
        CUSTOM_STEP_STYLE = 1
    };

    enum
    {
        CUSTOM_STAT_BODY = 0,
        CUSTOM_STAT_MIND = 1,
        CUSTOM_STAT_SPIRIT = 2
    };

    // A style the player can start with (36 bytes).
    struct StyleInfo
    {
        StyleInfo()
            : m_nStyle(0)
        {
        }

        unsigned int m_nNameStrRef;         // +0
        unsigned int m_nDescriptionStrRef;  // +4
        int m_nStyle;                       // +8
        CExoString m_sModel;                // +12
        CExoString m_sRIM;                  // +24
    };

    // A model of the list (20 bytes).
    struct ModelInfo
    {
        CExoString m_sModel;                // +0
        int m_nReserved12;                  // +12, not named yet
        int m_nReserved16;                  // +16, not named yet
    };

    // Where a control moves and how long it takes (24 bytes).
    struct ControlMove
    {
        CGuiExtent m_cExtent;               // +0
        float m_fTimeAway;                  // +16
        float m_fTimeBack;                  // +20
    };

    CPanelCharacterModelSelect(CManagerWarriors* pManager);
    virtual ~CPanelCharacterModelSelect();
    virtual void SetExtent(const CGuiExtent& cExtent);
    virtual void Draw(float fElapsed);

    void LoadRIMs();
    void LoadStyles();
    void SwapRIMs();
    void SetStat(unsigned int nStat, int nChange);
    void SetStyle(int nChange, BOOL bForce);
    void SetDescription(unsigned int nStrRef);
    void SetupMode(eCustomSteps nStep, float fTime);
    void RepositionModel();
    void PlaceModelView();
    void MoveStatSelectTo(CGuiProgressBar& pbStat, float fTime);

    void OnUp(CGuiControl* pControl, long nParam);
    void OnDown(CGuiControl* pControl, long nParam);
    void OnLeft(CGuiControl* pControl, long nParam);
    void OnRight(CGuiControl* pControl, long nParam);
    void OnRStickVertMove(CGuiControl* pControl, long nParam);
    void OnSelectButton(CGuiControl* pControl, long nParam);
    void OnBackButton(CGuiControl* pControl, long nParam);
    static void EndAnimationCallBack(CAurObject*, char*, void*, void*);
    void LoadRoom();
    void OnLeftTrigger(CGuiControl* pControl, long nParam);
    void OnRStickSideMove(CGuiControl* pControl, long nParam);
    void SetCurrentModel(int nCurrentModel);
    void SetCurrentName(CExoString&);
    void ShutdownAnimation();
    void StartupAnimation();
    void UnloadRIMs();

    int m_nStep;                                // +212, one of eCustomSteps
    int m_nReserved216;                         // +216, not named yet
    CGui3DSceneView m_cRoomView;                // +220
    CGuiLabel m_lblTitle;                       // +376
    CGuiLabel m_lblLeftArrow;                   // +872
    CGuiLabel m_lblRightArrow;                  // +1368
    CGuiLabel m_lblButtonA;                     // +1864
    CGuiLabel m_lblButtonAText;                 // +2360
    CGuiLabel m_lblButtonB;                     // +2856
    CGuiLabel m_lblButtonBText;                 // +3352
    CGuiLabel m_lblDPad;                        // +3848
    CGuiLabel m_lblDPadText;                    // +4344
    CGuiLabel m_lblBorder;                      // +4840
    CGuiLabel m_lblDesc;                        // +5336
    StringCallBack* m_pCallBack;                // +5832
    int m_nPreviousStyle;                       // +5836
    CGuiLabel m_lblBody;                        // +5840
    CGuiLabel m_lblMind;                        // +6336
    CGuiLabel m_lblSpirit;                      // +6832
    CGuiLabel m_lblBodyStat;                    // +7328
    CGuiLabel m_lblMindStat;                    // +7824
    CGuiLabel m_lblSpiritStat;                  // +8320
    CGuiLabel m_lblHealth;                      // +8816
    CGuiLabel m_lblFocus;                       // +9312
    CGuiLabel m_lblChi;                         // +9808
    CGuiLabel m_lblHealthStat;                  // +10304
    CGuiLabel m_lblFocusStat;                   // +10800
    CGuiLabel m_lblChiStat;                     // +11296
    CGuiLabel m_lblStatsBG;                     // +11792
    CGuiLabel m_lblPointsLeft;                  // +12288
    CGuiLabel m_lblCurrentStat;                 // +12784
    CGuiLabel m_lblCurrentName;                 // +13280
    CGuiLabel m_lblModelBorder;                 // +13776
    CGuiProgressBar m_pbBody;                   // +14272
    CGuiProgressBar m_pbMind;                   // +14828
    CGuiProgressBar m_pbSpirit;                 // +15384
    CGuiLabel m_lblStyle;                       // +15940
    CGuiLabel m_lblStyleDesc;                   // +16436
    CGuiListBox m_lbStyleDesc;                  // +16932
    CGuiLabel m_lblPower;                       // +18288
    CGuiLabel m_lblSpeed;                       // +18784
    CGuiLabel m_lblRange;                       // +19280
    CGuiLabel m_lblDefense;                     // +19776
    CGuiLabel m_lblSpecial;                     // +20272
    CGuiProgressBar m_pbPower;                  // +20768
    CGuiProgressBar m_pbSpeed;                  // +21324
    CGuiProgressBar m_pbRange;                  // +21880
    CGuiProgressBar m_pbDefense;                // +22436
    CGuiProgressBar m_pbSpecial;                // +22992
    CAurObject* m_pModel;                       // +23548
    int m_nReserved23552;                       // +23552, not named yet
    unsigned int m_nCurrentStat;                // +23556
    int m_nBody;                                // +23560
    int m_nMind;                                // +23564
    int m_nSpirit;                              // +23568
    int m_nPointsLeft;                          // +23572
    CExoString m_sPointsLeft;                   // +23576
    int m_nCurrentStyle;                        // +23588
    CExoString m_sReserved23592;                // +23592
    CExoArrayList<ModelInfo> m_lModels;         // +23604
    CExoArrayList<StyleInfo> m_lStyles;         // +23616
    CExoArrayList<ControlMove> m_lMoves;        // +23628
    CCustomizeData* m_pCustomData;              // +23640
};

#endif
