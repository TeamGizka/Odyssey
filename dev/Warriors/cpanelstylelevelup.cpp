///////////////////////////////////////////////////////////////////////////////
//  cpanelstylelevelup.cpp
//
//  The level up of a style: the player spends style points on the choices of
//  each level.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exoresman.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cpanelstylelevelup.h"
#include "cpanelpcstyles.h"
#include "cguimessagebox.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccombat.h"
#include "cplayercreature.h"
#include "crules.h"

// The tables of the styles
#define TWODA_STYLEDATA             77
#define TWODA_STYLEADVANCE          87

// The columns of stylesuperlist.2da
#define STYLESUPERLIST_COLUMN_STYLEDATA         4
#define STYLESUPERLIST_COLUMN_POWER             29
#define STYLESUPERLIST_COLUMN_POWER_STRREF      30
#define STYLESUPERLIST_COLUMN_SPEED             31
#define STYLESUPERLIST_COLUMN_SPEED_STRREF      32
#define STYLESUPERLIST_COLUMN_RANGE             33
#define STYLESUPERLIST_COLUMN_RANGE_STRREF      34
#define STYLESUPERLIST_COLUMN_SPECIAL           35
#define STYLESUPERLIST_COLUMN_SPECIAL_STRREF    36

// The columns of the level up table of a style
#define LEVELUP_COLUMN_NUM_CHOICES  0
#define LEVELUP_COLUMN_STRREF       1
#define LEVELUP_COLUMN_FIRST_CHOICE 2

// The columns of styleadvance.2da
#define STYLEADVANCE_COLUMN_STRREF  1
#define STYLEADVANCE_COLUMN_COST    2
#define STRREF_OK                   120
#define STRREF_CANCEL               121
#define STRREF_CONFIRM_SAVE         19684
#define STRREF_PREVIOUS_LEVEL       22620
#define STRREF_PREVIOUS_UPGRADE     22621
#define STRREF_PREREQUISITE         22645
#define STRREF_NOT_ENOUGH_POINTS    37359
#define STRREF_FORTUNES_FAVORITE    38158
#define STRREF_GOLDEN_STAR          38637
#define STRREF_VERY_LITTLE_FOCUS    118524
#define STRREF_TANGS_VENGEANCE      124587
#define STRREF_HELP_CANNOT_UNDO     130055
#define STRREF_HELP_UNDO            130056
#define STRREF_HELP_CANNOT_PURCHASE 130057
#define STRREF_HELP_PURCHASE        130058
#define STRREF_HELP_BACK            130059
#define STRREF_NO_FOCUS             130250

static Vector s_vRed(0.78f, 0.0f, 0.0f);
static Vector s_vGreen(0.392f, 0.749f, 0.004f);

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00588AF0
CPanelStyleLevelUp::CPanelStyleLevelUp(CManagerWarriors* pManager, CStyleDescriptorSimple* pStyle)
    : CGuiPanel(pManager)
{
    int nStyleDataRow;
    int nPower;
    int nSpeed;
    int nRange;
    int nSpecial;
    int nPowerStrRef;
    int nSpeedStrRef;
    int nRangeStrRef;
    int nSpecialStrRef;

    C2DA* pSuperList = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLESUPERLIST);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_STYLEDATA, &nStyleDataRow);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_POWER, &nPower);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_SPEED, &nSpeed);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_RANGE, &nRange);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_SPECIAL, &nSpecial);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_POWER_STRREF, &nPowerStrRef);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_SPEED_STRREF, &nSpeedStrRef);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_RANGE_STRREF, &nRangeStrRef);
    pSuperList->GetINTEntry(pStyle->m_nStyle, STYLESUPERLIST_COLUMN_SPECIAL_STRREF, &nSpecialStrRef);
    STRREF nNameStrRef = pStyle->m_nNameStrRef;

    C2DA* pStyleData = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEDATA);
    BOOL bUseExcel = FALSE;
    pStyleData->GetINTEntry(nStyleDataRow, "UseExcel", &bUseExcel);

    m_pLevelUp2DA = new C2DA();
    BOOL bLoad2DA = TRUE;
    if (g_pRules->Get2DArrays()->GetUseExcel() && bUseExcel)
    {
        CExoString sWorkbook;
        CExoString sWorksheet;
        pStyleData->GetCExoStringEntry(nStyleDataRow, "Workbook", &sWorkbook);
        pStyleData->GetCExoStringEntry(nStyleDataRow, "LevelUpWorksheet", &sWorksheet);
        bLoad2DA = !m_pLevelUp2DA->Load2DArray(sWorkbook, sWorksheet);
    }
    if (bLoad2DA)
    {
        CExoString s2DA;
        pStyleData->GetCExoStringEntry(nStyleDataRow, "LevelUp2DA", &s2DA);
        m_pLevelUp2DA->SetResRef(s2DA, FALSE);
        m_pLevelUp2DA->Load2DArray();
    }

    m_pStyle = pStyle;
    m_cStyle = *pStyle;
    m_nTopRow = 0;
    m_nColumn = 0;
    m_nRow = 1;

    StartLoadFromLayout("lti_stylelevel");
    InitControl(m_lblStyleName, "lStyleName", TRUE);
    m_lblStyleName.m_cText.m_cParams.SetStrRef(nNameStrRef);
    InitControl(m_lblDescription, "lDescription", TRUE);
    InitControl(m_lblPoints, "lPoints", TRUE);
    InitControl(m_lblPointsNum, "lPointsNum", TRUE);
    InitControl(m_lblCost, "lCost", TRUE);
    InitControl(m_lblCostNum, "lCostNum", TRUE);
    InitControl(m_lbDesc, "lbDesc", TRUE);
    m_lbDesc.HandleInputEvent(GUIACTION_WHEEL_UP, -4);
    m_lbDesc.HandleInputEvent(GUIACTION_WHEEL_DOWN, 4);

    InitControl(m_btnBack, "ButtonBack", TRUE);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnEnter);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnBackButton);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnPageDown);

    InitControl(m_lblOption1, "lOption1", TRUE);
    InitControl(m_lblOption2, "lOption2", TRUE);
    InitControl(m_lblOption3, "lOption3", TRUE);

    m_lGems.SetSize(STYLELEVELUP_NUM_GEMS);
    int nNumGems = m_lGems.num;
    CExoString sIcon("bIcon");
    CExoString sControl;
    for (int nGem = 0; nGem < nNumGems; nGem++)
    {
        m_lGems[nGem].m_cHilite.m_cParams.SetFillImage("ui_impact");
        sControl = sIcon + CExoString(nGem + 1);
        InitControl(m_lGems[nGem], sControl, TRUE);
        m_lGems[nGem].m_cFlash.SetExtent(m_lGems[nGem].m_cBorder.m_cExtent);
        m_lGems[nGem].m_cFlash.m_cParams.SetFillImage("ui_impact");
        m_lGems[nGem].AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnActionButton);
        m_lGems[nGem].AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnActionButton);
        m_lGems[nGem].AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnEnter);
    }

    InitControl(m_lblPower, "LabelPower", TRUE);
    if (nPowerStrRef > 0)
    {
        m_lblPower.m_cText.m_cParams.SetStrRef(nPowerStrRef);
    }
    InitControl(m_lblSpeed, "LabelSpeed", TRUE);
    if (nSpeedStrRef > 0)
    {
        m_lblSpeed.m_cText.m_cParams.SetStrRef(nSpeedStrRef);
    }
    InitControl(m_lblRange, "LabelRange", TRUE);
    if (nRangeStrRef > 0)
    {
        m_lblRange.m_cText.m_cParams.SetStrRef(nRangeStrRef);
    }
    InitControl(m_lblSpecial, "LabelSpecial", TRUE);
    if (nSpecialStrRef > 0)
    {
        m_lblSpecial.m_cText.m_cParams.SetStrRef(nSpecialStrRef);
    }

    InitControl(m_pbPower, "PBPower", TRUE);
    m_pbPower.SetCurValue(nPower, 0.0f);
    InitControl(m_pbSpeed, "PBSpeed", TRUE);
    m_pbSpeed.SetCurValue(nSpeed, 0.0f);
    InitControl(m_pbRange, "PBRange", TRUE);
    m_pbRange.SetCurValue(nRange, 0.0f);
    InitControl(m_pbSpecial, "PBSpecial", TRUE);
    m_pbSpecial.SetCurValue(nSpecial, 0.0f);

    InitControl(m_btnUp, "bUp", TRUE);
    InitControl(m_btnDown, "bDown", TRUE);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnRight);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnRDown);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnRUp);
    StopLoadFromLayout();

    m_nPointsAvailable = g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cStyleMapping.m_nCombatStylePoints;
    m_nStartPoints = m_nPointsAvailable;
    for (int nLevel = 0; nLevel < m_cStyle.m_nLevel; nLevel++)
    {
        UpdateList(0, 1);
    }
    m_nNumRows = m_cStyle.m_nLevel + 1;
    UpdateList(0, 1);
    SetActiveControl(&m_lGems[0], FALSE);
    SetupListFromCurrentRow();
    SetupDescription();
}

// PC 0x005887F0
void CPanelStyleLevelUp::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack)
    {
        m_nRow = STYLELEVELUP_ROW_BACK;
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else
    {
        int nGem;
        for (nGem = 0; nGem < m_lGems.num; nGem++)
        {
            if (m_lGems[nGem].m_cExtent.m_nLeft == pControl->m_cExtent.m_nLeft &&
                m_lGems[nGem].m_cExtent.m_nTop == pControl->m_cExtent.m_nTop)
            {
                break;
            }
        }
        if (nGem < m_lGems.num)
        {
            m_nColumn = nGem % STYLE_CHOICES_PER_LEVEL;
            m_nRow = nGem / STYLE_CHOICES_PER_LEVEL + m_nTopRow;
        }
    }
    UpdateList(0, 0);
}

// PC 0x00588900
void CPanelStyleLevelUp::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        UpdateList(-1, 0);
    }
}

// PC 0x00588920
void CPanelStyleLevelUp::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        UpdateList(1, 0);
    }
}

// PC 0x00588940
void CPanelStyleLevelUp::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        UpdateList(0, -1);
    }
}

// PC 0x00586FF0
void CPanelStyleLevelUp::UpdatePointsAvailable()
{
    m_lblPointsNum.m_cText.m_cParams.SetText(CExoString(m_nPointsAvailable));
}

// PC 0x00587050
int CPanelStyleLevelUp::SetupRow(unsigned char nLevel, CGuiLabel& lblOption,
                                 CGuiButton& btnChoice1, CGuiButton& btnChoice2,
                                 CGuiButton& btnChoice3, CGuiButton& btnChoice4,
                                 CGuiButton& btnChoice5)
{
    int nNumChoices;
    int nStrRef;
    m_pLevelUp2DA->GetINTEntry(nLevel - 1, LEVELUP_COLUMN_NUM_CHOICES, &nNumChoices);
    m_pLevelUp2DA->GetINTEntry(nLevel - 1, LEVELUP_COLUMN_STRREF, &nStrRef);
    lblOption.m_cText.m_cParams.SetStrRef(nStrRef);

    if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 5))
    {
        btnChoice5.m_cBorder.SetFillImage("select");
    }
    else
    {
        btnChoice5.m_cBorder.SetFillImage("unselect");
    }
    if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 4))
    {
        btnChoice4.m_cBorder.SetFillImage("select");
    }
    else
    {
        btnChoice4.m_cBorder.SetFillImage("unselect");
        btnChoice5.m_cBorder.SetFillImage("unselectd");
    }
    if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 3))
    {
        btnChoice3.m_cBorder.SetFillImage("select");
    }
    else
    {
        btnChoice3.m_cBorder.SetFillImage("unselect");
        btnChoice4.m_cBorder.SetFillImage("unselectd");
    }
    if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 2))
    {
        btnChoice2.m_cBorder.SetFillImage("select");
    }
    else
    {
        btnChoice2.m_cBorder.SetFillImage("unselect");
        btnChoice3.m_cBorder.SetFillImage("unselectd");
    }
    if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 1))
    {
        btnChoice1.m_cBorder.SetFillImage("select");
    }
    else
    {
        btnChoice1.m_cBorder.SetFillImage("unselect");
        btnChoice2.m_cBorder.SetFillImage("unselectd");
    }

    if (nLevel - 1 == m_nRow && m_pActiveControl != &m_btnBack)
    {
        switch (m_nColumn)
        {
        case 0:
            if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 1))
            {
                btnChoice1.m_cBorder.SetFillImage("selecth");
            }
            else
            {
                btnChoice1.m_cBorder.SetFillImage("unselecth");
            }
            break;
        case 1:
            if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 2))
            {
                btnChoice2.m_cBorder.SetFillImage("selecth");
            }
            else
            {
                btnChoice2.m_cBorder.SetFillImage("unselecth");
            }
            break;
        case 2:
            if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 3))
            {
                btnChoice3.m_cBorder.SetFillImage("selecth");
            }
            else
            {
                btnChoice3.m_cBorder.SetFillImage("unselecth");
            }
            break;
        case 3:
            if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 4))
            {
                btnChoice4.m_cBorder.SetFillImage("selecth");
            }
            else
            {
                btnChoice4.m_cBorder.SetFillImage("unselecth");
            }
            break;
        case 4:
            if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, 5))
            {
                btnChoice5.m_cBorder.SetFillImage("selecth");
            }
            else
            {
                btnChoice5.m_cBorder.SetFillImage("unselecth");
            }
            break;
        }
    }
    return 0;
}

// PC 0x00587540
BOOL CPanelStyleLevelUp::CanToggleState(STRREF& nStrRef)
{
    int nColumn = m_nColumn;
    int nLevel = m_nRow + 1;
    if (m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, nColumn + 1))
    {
        if (m_pStyle->m_cLevelInfo.IsChoiceMade(nLevel, nColumn + 1))
        {
            nStrRef = STRREF_PREVIOUS_LEVEL;
            return FALSE;
        }
        if (nColumn + 1 < STYLE_CHOICES_PER_LEVEL && m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, nColumn + 2))
        {
            nStrRef = STRREF_PREREQUISITE;
            return FALSE;
        }
    }
    else
    {
        if (nColumn > 0 && !m_cStyle.m_cLevelInfo.IsChoiceMade(nLevel, nColumn))
        {
            nStrRef = STRREF_PREVIOUS_UPGRADE;
            return FALSE;
        }
        C2DA* pAdvance = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEADVANCE);
        int nAdvanceRow;
        unsigned int nCost;
        m_pLevelUp2DA->GetINTEntry(m_nRow, m_nColumn + LEVELUP_COLUMN_FIRST_CHOICE, &nAdvanceRow);
        pAdvance->GetINTEntry(nAdvanceRow, STYLEADVANCE_COLUMN_COST, (int*)&nCost);
        if (nCost > (unsigned int)m_nPointsAvailable)
        {
            nStrRef = STRREF_NOT_ENOUGH_POINTS;
            return FALSE;
        }
    }
    return TRUE;
}

// PC 0x00588480
void CPanelStyleLevelUp::OnActionButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        STRREF nStrRef;
        if (CanToggleState(nStrRef))
        {
            BOOL bChosen = FALSE;
            if (m_cStyle.m_cLevelInfo.IsChoiceMade(m_nRow + 1, m_nColumn + 1))
            {
                bChosen = TRUE;
            }
            C2DA* pAdvance = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEADVANCE);
            int nAdvanceRow;
            int nCost;
            m_pLevelUp2DA->GetINTEntry(m_nRow, m_nColumn + LEVELUP_COLUMN_FIRST_CHOICE, &nAdvanceRow);
            pAdvance->GetINTEntry(nAdvanceRow, STYLEADVANCE_COLUMN_COST, &nCost);
            unsigned int nLevel = m_nRow + 1;
            if (bChosen)
            {
                if (nLevel <= STYLE_MAX_LEVELS)
                {
                    m_cStyle.m_cLevelInfo.m_nChoices &= ~(((unsigned __int64)1 << m_nColumn) << (nLevel * 5 - 5));
                }
                m_nPointsAvailable += nCost;
            }
            else
            {
                if (nLevel <= STYLE_MAX_LEVELS)
                {
                    m_cStyle.m_cLevelInfo.m_nChoices |= ((unsigned __int64)1 << m_nColumn) << (nLevel * 5 - 5);
                }
                m_nPointsAvailable -= nCost;
            }
            SetupListFromCurrentRow();
            if (!bChosen)
            {
                PulseSelection(m_nColumn, m_nRow);
            }
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_JOURNAL_UPDATE);
        }
        else
        {
            g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_ERROR);
            DisplayErrorMessage(nStrRef);
        }
    }
}

// PC 0x00587670
void CPanelStyleLevelUp::SetDescription(int nColumn, int nRow)
{
    C2DA* pAdvance = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEADVANCE);
    int nAdvanceRow;
    int nStrRef;
    m_pLevelUp2DA->GetINTEntry(m_nRow, m_nColumn + LEVELUP_COLUMN_FIRST_CHOICE, &nAdvanceRow);
    pAdvance->GetINTEntry(nAdvanceRow, STYLEADVANCE_COLUMN_STRREF, &nStrRef);
    if (m_nRow == STYLELEVELUP_ROW_BACK || m_nRow == STYLELEVELUP_ROW_DESC)
    {
        CExoString sEmpty;
        sEmpty = "";
        m_lblDescription.m_cText.m_cParams.SetText(sEmpty);
        return;
    }
    if (nStrRef == STRREF_VERY_LITTLE_FOCUS && m_cStyle.m_nWeaponCount > 0)
    {
        if ((m_cStyle.m_nStyle == STYLE_SINGLESWORD && m_cStyle.m_nNameStrRef == STRREF_FORTUNES_FAVORITE) ||
            (m_cStyle.m_nStyle == STYLE_TWOAXES && m_cStyle.m_nNameStrRef == STRREF_TANGS_VENGEANCE) ||
            (m_cStyle.m_nStyle == STYLE_STAFF && m_cStyle.m_nNameStrRef == STRREF_GOLDEN_STAR))
        {
            nStrRef = STRREF_NO_FOCUS;
        }
    }
    m_lblDescription.m_cText.m_cParams.SetStrRef(nStrRef);
}

// PC 0x00587C40
void CPanelStyleLevelUp::SetCostText(int nColumn, int nRow)
{
    int nState = GetState(nRow, nColumn);
    if (nState != 2)
    {
        C2DA* pAdvance = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEADVANCE);
        int nAdvanceRow;
        m_pLevelUp2DA->GetINTEntry(m_nRow, m_nColumn + LEVELUP_COLUMN_FIRST_CHOICE, &nAdvanceRow);
        CExoString sCost;
        int nCost;
        pAdvance->GetINTEntry(nAdvanceRow, STYLEADVANCE_COLUMN_COST, &nCost);
        sCost.Format("%d", nCost);
        if (m_nRow == STYLELEVELUP_ROW_BACK || m_nRow == STYLELEVELUP_ROW_DESC)
        {
            sCost = "";
        }
        m_lblCostNum.m_cText.m_cParams.SetText(sCost);
        if (nCost > m_nPointsAvailable || nState == 1 ||
            (nState == 0 && m_cStyle.m_cLevelInfo.IsChoiceMade(m_nRow + 1, m_nColumn + 1)))
        {
            m_lblCostNum.m_cText.m_cParams.SetColor(s_vRed);
        }
        else
        {
            m_lblCostNum.m_cText.m_cParams.SetColor(s_vGreen);
        }
    }
}

// PC 0x00588960
void CPanelStyleLevelUp::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        UpdateList(0, 1);
    }
}

// PC 0x00587D90
void CPanelStyleLevelUp::DisplayErrorMessage(STRREF nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    pConfirm->SetTextLabel(nStrRef);
    pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnErrorMessageConfirmation);
    pConfirm->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnErrorMessageConfirmation);
    pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnErrorMessageConfirmation);
    pConfirm->HideCancelButton(TRUE);
}

// PC 0x005877B0
void CPanelStyleLevelUp::OnExitConfirmationSave(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        g_pAppBase->GetCampaign()->GetPlayerCreature()->ApplyStyleLevelUp(m_pStyle, &m_cStyle, m_pLevelUp2DA, pPlayer->m_cStyleMapping.m_nCombatStylePoints - m_nPointsAvailable);
        g_pAppBase->GetCampaign()->GetPlayerCreature()->m_cStyleMapping.m_nCombatStylePoints = m_nPointsAvailable;
        if (m_pLevelUp2DA != NULL)
        {
            delete m_pLevelUp2DA;
            m_pLevelUp2DA = NULL;
        }
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
        if (pManager->m_pStyleChoices != NULL)
        {
            pManager->m_pStyleChoices->SetToBeDeleted(FALSE);
            pManager->m_pStyleChoices = NULL;
        }
        pManager = g_pAppBase->GetGuiManager();
        if (pManager->m_pStyleLevelUp != NULL)
        {
            pManager->m_pStyleLevelUp->SetToBeDeleted(FALSE);
            pManager->m_pStyleLevelUp = NULL;
        }
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE) != NULL)
        {
            ((CPanelStyle*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE))->LoadPage();
        }
    }
}

// PC 0x00587E10
void CPanelStyleLevelUp::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nPointsAvailable != m_nStartPoints)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
            EXOASSERT(pConfirm != NULL);
            pConfirm->SetTextLabel(STRREF_CONFIRM_SAVE);
            pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_OK);
            pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_CANCEL);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnExitConfirmationSave);
            pConfirm->m_btnNo.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnExitConfirmationQuit);
            pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnExitConfirmationSave);
            pConfirm->m_btnNo.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelStyleLevelUp::OnExitConfirmationQuit);
        }
        else
        {
            if (m_pLevelUp2DA != NULL)
            {
                delete m_pLevelUp2DA;
                m_pLevelUp2DA = NULL;
            }
            CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
            if (pManager->m_pStyleChoices != NULL)
            {
                pManager->m_pStyleChoices->SetToBeDeleted(FALSE);
                pManager->m_pStyleChoices = NULL;
            }
            pManager = g_pAppBase->GetGuiManager();
            if (pManager->m_pStyleLevelUp != NULL)
            {
                pManager->m_pStyleLevelUp->SetToBeDeleted(FALSE);
                pManager->m_pStyleLevelUp = NULL;
            }
            if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE) != NULL)
            {
                ((CPanelStyle*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE))->LoadPage();
            }
        }
    }
}

// PC 0x00587F80
void CPanelStyleLevelUp::PulseSelection(int nColumn, int nRow)
{
    m_lGems[nColumn + nRow * STYLE_CHOICES_PER_LEVEL].m_fFlashTime = FLASHING_GEM_FLASH_TIME;
}

// PC 0x005878E0
void CPanelStyleLevelUp::OnExitConfirmationQuit(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_pLevelUp2DA != NULL)
        {
            delete m_pLevelUp2DA;
            m_pLevelUp2DA = NULL;
        }
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
        CManagerWarriors* pManager = g_pAppBase->GetGuiManager();
        if (pManager->m_pStyleChoices != NULL)
        {
            pManager->m_pStyleChoices->SetToBeDeleted(FALSE);
            pManager->m_pStyleChoices = NULL;
        }
        pManager = g_pAppBase->GetGuiManager();
        if (pManager->m_pStyleLevelUp != NULL)
        {
            pManager->m_pStyleLevelUp->SetToBeDeleted(FALSE);
            pManager->m_pStyleLevelUp = NULL;
        }
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE) != NULL)
        {
            ((CPanelStyle*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_STYLE))->LoadPage();
        }
    }
}

// Dead code: not in the PC executable
void CPanelStyleLevelUp::OnDescriptionButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
        pConfirm->SetTextLabel(g_pAppBase->GetCombat()->GetStyleGroup(m_pStyle->m_nStyle)->m_nDescriptionStrRef);
        pConfirm->HideCancelButton(TRUE);
    }
}

// PC 0x005879A0
int CPanelStyleLevelUp::GetState(int nRow, int nColumn)
{
    int nNumChoices;
    m_pLevelUp2DA->GetINTEntry(nRow, LEVELUP_COLUMN_NUM_CHOICES, &nNumChoices);
    if (nRow > nNumChoices)
    {
        return 2;
    }
    if (nColumn != 0 && !m_cStyle.m_cLevelInfo.IsChoiceMade(nRow + 1, nColumn))
    {
        return 1;
    }
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00587A00
void CPanelStyleLevelUp::SetupDescription()
{
    CGuiListBox* pListBox = &m_lbDesc;
    pListBox->ClearItems();
    CGuiLabel* pProto = m_lbDesc.GetProtoItem()->AsLabel();
    EXOASSERTMSG(pProto != NULL, "Bad stylelevel.gui");
    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->Initialize(pProto->m_cExtent, pProto);
    pLabel->m_cText.m_cParams.SetStrRef(m_pStyle->m_nDescriptionStrRef);
    CGuiExtent cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    pListBox->AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
    if (cExtent.m_nHeight > m_lbDesc.m_cExtent.m_nHeight)
    {
        pListBox->SetItemsOversized(TRUE);
    }
    else
    {
        pListBox->SetItemsOversized(FALSE);
    }
}

// PC 0x00587B50
void CPanelStyleLevelUp::OnRDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_DOWN, nParam);
    }
}

// PC 0x00587B80
void CPanelStyleLevelUp::OnRUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbDesc.HandleInputEvent(GUIEVENT_UP, nParam);
    }
}

// PC 0x00588600
void CPanelStyleLevelUp::UpdateList(int nX, int nY)
{
    if (nX != 0 || nY != 0)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
    }
    if (nX > 0)
    {
        nX = 1;
    }
    else if (nX < 0)
    {
        nX = -1;
    }
    if (nY > 0)
    {
        nY = 1;
    }
    else if (nY < 0)
    {
        nY = -1;
    }

    m_nColumn += nX;
    if (m_nColumn > STYLE_CHOICES_PER_LEVEL - 1)
    {
        m_nColumn = 0;
    }
    else if (m_nColumn < 0)
    {
        m_nColumn = STYLE_CHOICES_PER_LEVEL - 1;
    }

    switch (m_nRow)
    {
    case 0:
        if (nY > 0)
        {
            m_nRow = 1;
        }
        else if (nY < 0)
        {
            m_nRow = STYLELEVELUP_ROW_BACK;
            SetActiveControl(&m_btnBack, FALSE);
        }
        break;
    case 1:
        m_nRow = nY + 1;
        break;
    case 2:
        if (nY > 0)
        {
            m_nRow = STYLELEVELUP_ROW_BACK;
            SetActiveControl(&m_btnBack, FALSE);
        }
        else if (nY < 0)
        {
            m_nRow = 1;
        }
        break;
    case STYLELEVELUP_ROW_DESC:
        if (nY > 0)
        {
            if (m_lbDesc.m_cScrollBar.m_nCurValue < m_lbDesc.m_cScrollBar.m_nMaxValue)
            {
                m_lbDesc.m_cScrollBar.SetCurValue(m_lbDesc.m_cScrollBar.m_nCurValue + 4);
            }
            else
            {
                m_nRow = STYLELEVELUP_ROW_BACK;
                SetActiveControl(&m_btnBack, FALSE);
            }
        }
        else if (nY < 0)
        {
            if (m_lbDesc.m_cScrollBar.m_nCurValue > 0)
            {
                m_lbDesc.m_cScrollBar.SetCurValue(m_lbDesc.m_cScrollBar.m_nCurValue - 4);
            }
            else
            {
                m_nRow = 2;
                m_lbDesc.SetActive(FALSE);
                SetActiveControl(&m_lGems[10], FALSE);
            }
        }
        break;
    case STYLELEVELUP_ROW_BACK:
        if (nY > 0)
        {
            m_nRow = 0;
            m_btnBack.SetActive(FALSE);
        }
        else if (nY < 0)
        {
            m_nRow = 2;
            SetActiveControl(&m_lGems[10], FALSE);
        }
        break;
    }

    if (nX != 0)
    {
        int nNumChoices;
        m_pLevelUp2DA->GetINTEntry(m_nRow, LEVELUP_COLUMN_NUM_CHOICES, &nNumChoices);
        if (m_nColumn >= nNumChoices)
        {
            m_nColumn = nNumChoices - 1;
        }
    }
    if (nY != 0)
    {
        m_nTopRow = 0;
        m_btnUp.SetVisible(FALSE);
        m_btnDown.SetVisible(FALSE);
    }
    SetupListFromCurrentRow();
}

// PC 0x00587FE0
void CPanelStyleLevelUp::SetupListFromCurrentRow()
{
    SetupRow(m_nTopRow + 1, m_lblOption1, m_lGems[0], m_lGems[1], m_lGems[2], m_lGems[3], m_lGems[4]);
    SetupRow(m_nTopRow + 2, m_lblOption2, m_lGems[5], m_lGems[6], m_lGems[7], m_lGems[8], m_lGems[9]);
    SetupRow(m_nTopRow + 3, m_lblOption3, m_lGems[10], m_lGems[11], m_lGems[12], m_lGems[13], m_lGems[14]);
    SetCostText(m_nColumn, m_nRow);
    SetDescription(m_nColumn, m_nRow);
    UpdatePointsAvailable();

    if (m_pActiveControl != &m_btnBack)
    {
        int nColumn = m_nColumn;
        int nRow = m_nRow;
        BOOL bMade;
        BOOL bUnavailable;
        if (m_cStyle.m_cLevelInfo.IsChoiceMade(nRow + 1, nColumn + 1))
        {
            bMade = TRUE;
            bUnavailable = m_pStyle->m_cLevelInfo.IsChoiceMade(nRow + 1, nColumn + 1) |
                           m_cStyle.m_cLevelInfo.IsChoiceMade(nRow + 1, nColumn + 2);
        }
        else
        {
            BOOL bBlocked = FALSE;
            if (nColumn > 1)
            {
                bBlocked = m_cStyle.m_cLevelInfo.IsChoiceMade(nRow + 1, nColumn);
            }
            if (nColumn > 0 && !m_cStyle.m_cLevelInfo.IsChoiceMade(nRow + 1, nColumn))
            {
                bBlocked = TRUE;
            }
            C2DA* pAdvance = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEADVANCE);
            int nAdvanceRow;
            unsigned int nCost;
            m_pLevelUp2DA->GetINTEntry(m_nRow, m_nColumn + LEVELUP_COLUMN_FIRST_CHOICE, &nAdvanceRow);
            pAdvance->GetINTEntry(nAdvanceRow, STYLEADVANCE_COLUMN_COST, (int*)&nCost);
            bMade = FALSE;
            bUnavailable = nCost > (unsigned int)m_nPointsAvailable || bBlocked;
        }
        if (bMade)
        {
            if (bUnavailable)
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CANNOT_UNDO);
            }
            else
            {
                m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_UNDO);
            }
        }
        else if (bUnavailable)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CANNOT_PURCHASE);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_PURCHASE);
        }
    }
}

// PC 0x00587BB0
void CPanelStyleLevelUp::OnPageUp(CGuiControl* pControl, long nParam)
{
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
}

// PC 0x00587BD0
void CPanelStyleLevelUp::OnPageDown(CGuiControl* pControl, long nParam)
{
    m_lbDesc.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
}

// The image folds this body with another handler of the same text.
void CPanelStyleLevelUp::OnErrorMessageConfirmation(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    }
}
