#ifndef _CGUIMAPPINGCROSS_H_
#define _CGUIMAPPINGCROSS_H_

#include "cgui.h"
#include "cguicontrol.h"
#include "cguimanager.h"

class CManagerWarriors;

//
//
//
//
//
//

//
#define MAPPINGCROSS_LEFT           0
#define MAPPINGCROSS_RIGHT          1
#define MAPPINGCROSS_UP             2
#define MAPPINGCROSS_DOWN           3
#define MAPPINGCROSS_NUM_INFOS      10

//
#define MAPPINGCROSS_NO_SLOT        0xFF

//
//
//
//
//

class CStyleMapInfo
{
public:
    CStyleMapInfo() { Reset(); }  // PC 0x00532180
    void Reset()
    {
        m_nStyle = -1;
        m_nNameStrRef = 0;
        m_sIcon = "";
        m_nLevel = 0;
        m_sLevelIcon = "";
    }

    int m_nStyle;                           // +0
    STRREF m_nNameStrRef;                   // +4
    CExoString m_sIcon;                     // +8
    int m_nLevel;                           // +20
    CExoString m_sLevelIcon;                // +24
};

//
//
//

class CPanelMappingCross : public CGuiPanel
{
public:
    CPanelMappingCross(CManagerWarriors* pManager);
    virtual ~CPanelMappingCross();
    virtual void Draw(float fElapsed);
    virtual void OnLeft(CGuiControl* pControl, long nParam);
    virtual void OnRight(CGuiControl* pControl, long nParam);
    virtual void OnUp(CGuiControl* pControl, long nParam);
    virtual void OnDown(CGuiControl* pControl, long nParam);
    virtual ePanelTypes GetPanelEnum();

    void OnBackButton(CGuiControl* pControl, long nParam);
    void OnAction(CGuiControl* pControl, long nParam);
    void OnMappingReplaceConfirmation(CGuiControl* pControl, long nParam);
    void SetDefaultData();
    void Hilight(int nDirection, BOOL bShowReplace);
    BOOL SetData(CStyleMapInfo* pInfo, int nStyle);
    void SetupIcons();
    void LoadStyle(int nSlot);
    void OnDelete(CGuiControl* pControl, long nParam);
    void OnEnter(CGuiControl* pControl, long nParam);
    void OnMappingRemoveConfirmation(CGuiControl* pControl, long nParam);
    void PerformAction(unsigned char nSlot);
    void SetTempStyle(int nTempStyle);

    CGuiLabel m_lblTitle;                   // +212
    CGuiLabel m_lblUp;                      // +708
    CGuiLabel m_lblDown;                    // +1204
    CGuiLabel m_lblRight;                   // +1700
    CGuiLabel m_lblLeft;                    // +2196
    CGuiLabel m_lblNameUp;                  // +2692
    CGuiLabel m_lblNameDown;                // +3188
    CGuiLabel m_lblNameRight;               // +3684
    CGuiLabel m_lblNameLeft;                // +4180
    CGuiLabel m_lblCross;                   // +4676
    CGuiListBox m_lbStyles;                 // +5172
    CGuiLabel m_lblA;                       // +6528
    CGuiLabel m_lblAText;                   // +7024
    CGuiLabel m_lblB;                       // +7520
    CGuiLabel m_lblBText;                   // +8016
    CGuiLabel m_lblDPad;                    // +8512
    CGuiLabel m_lblDPadText;                // +9008
    CGuiLabel m_lblInstructions;            // +9504
    CGuiLabel m_lblStyleLvlT;               // +10000
    CGuiLabel m_lblStyleLvlB;               // +10496
    CGuiLabel m_lblStyleLvlR;               // +10992
    CGuiLabel m_lblStyleLvlL;               // +11488
    CGuiLabel m_lblReplace;                 // +11984
    CGuiLabel m_lblReplaceName;             // +12480
    CGuiLabel m_lblReplaceLevel;            // +12976
    CGuiLabel m_lblTo;                      // +13472
    CGuiLabel m_lblToName;                  // +13968
    CGuiLabel m_lblToLevel;                 // +14464
    unsigned char m_nSlot;                  // +14960
    CStyleMapInfo m_cCurrent;               // +14964
    CStyleMapInfo m_aInfo[MAPPINGCROSS_NUM_INFOS]; // +15000
};

#endif
