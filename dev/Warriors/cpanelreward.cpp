// cpanelreward.cpp: the reward screen
#include "exobase.h"
#include "exo2da.h"
#include "../Aurora/aurgui.h"
#include "cguimanager.h"
#include "cpanelreward.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "cstyletreestorage.h"
#include "crules.h"
#include "cwartlktable.h"
#include "../script/script.h"

// PC 0x0057FB80
void CPanelReward::OnDone(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_REWARD);
        if (m_sScript.GetLength() > 0)
        {
            CVirtualMachine* pVirtualMachine = g_pAppBase->m_pVirtualMachine;
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            pVirtualMachine->RunScript(&m_sScript, pPlayer->m_oidSelf.m_nId, TRUE);
        }
    }
}

// PC 0x0057FBE0
int CPanelReward::GetItemStrRefFromIndex(int nIndex)
{
    if (nIndex < 0)
    {
        return 0;
    }
    C2DA* pItems = g_pRules->m_p2DArrays->GetItemsTable();
    if (nIndex >= pItems->GetNumRows())
    {
        return 0;
    }
    int nStrRef;
    pItems->GetINTEntry(nIndex, "STRREF_NAME", &nStrRef);
    return nStrRef;
}

// PC 0x0057FCC0
CExoString CPanelReward::GetItemIconFromIndex(int nIndex)
{
    if (nIndex < 0)
    {
        return "";
    }
    C2DA* pItems = g_pRules->m_p2DArrays->GetItemsTable();
    if (nIndex >= pItems->GetNumRows())
    {
        return "";
    }
    CExoString sIcon;
    pItems->GetCExoStringEntry(nIndex, "ICON", &sIcon);
    return sIcon;
}

// PC 0x0057FDF0
int CPanelReward::GetIdealHeightForListbox(CGuiListBox& lbList)
{
    int nNumItems = lbList.GetNumItems();
    int nHeight = 0;
    for (int nItem = 0; nItem < nNumItems; nItem++)
    {
        CGuiControl* pControl = lbList.GetControl(nItem);
        if (pControl)
        {
            nHeight += pControl->m_cExtent.m_nHeight;
        }
    }
    return nHeight;
}

// PC 0x0057FE30
CPanelReward::CPanelReward(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("rewards");
    InitControl(m_lbText, "ListBoxText", TRUE);
    InitControl(m_btnDone, "ButtonDone", TRUE);
    InitControl(m_lblHeader, "lHeader", TRUE);
    InitControl(m_lbRemoved, "LBRemoved", TRUE);
    InitControl(m_lblRemoved, "lRemoved", TRUE);

    CExoString sDone = m_btnDone.m_cText.m_cParams.m_sText;
    CWarTlkTable* pTlkTable = g_pAppBase->m_pTlkTable;
    pTlkTable->m_pObject = NULL;
    pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
    pTlkTable->m_bUseObject = TRUE;
    pTlkTable->m_nReserved88 = 0;
    pTlkTable->ParseStrInternal(sDone);
    CAurGUIStringInternal* pString = m_btnDone.m_cText.m_pString;
    pString->SetString(sDone.CStr());

    m_lblUnused3632.m_bEnabled = FALSE;
    m_lbText.m_bIgnoreMouse = TRUE;
    m_lbText.m_bMouseClicks = FALSE;
    m_lbText.m_bHilightOnOver = FALSE;
    m_lbText.m_bSelectable = FALSE;
    m_btnDone.m_bIgnoreMouse = TRUE;
    m_btnDone.m_bMouseClicks = FALSE;
    m_btnDone.m_bHilightOnOver = FALSE;
    m_btnDone.m_bSelectable = FALSE;
    AddEvent(GUIEVENT_NONE, this, (PFNGUIEVENT)&CPanelReward::OnDone);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelReward::OnDone);
    StopLoadFromLayout();
    SetActiveControl(&m_lbText, FALSE);
}

// PC 0x00580110
CPanelReward::~CPanelReward()
{
    m_lbText.ClearItems();
    for (int i = 0; i < m_lRewards.num; i++)
    {
        delete m_lRewards[i];
        m_lRewards[i] = NULL;
    }
    m_lRewards.SetSize(0);
    m_lbRemoved.ClearItems();
    for (int j = 0; j < m_lRemoved.num; j++)
    {
        delete m_lRemoved[j];
        m_lRemoved[j] = NULL;
    }
    m_lRemoved.SetSize(0);
}

// PC 0x00580420
void CPanelReward::ResizeForCurrentControls()
{
    CGuiExtent cExtent;
    int nBorder = m_pBackground->m_cParams.GetBorderDim();
    int nTop = nBorder;
    int nTextHeight = GetIdealHeightForListbox(m_lbText);
    if (!nTextHeight)
    {
        m_lbText.m_bEnabled = FALSE;
        m_lblHeader.m_bEnabled = FALSE;
    }
    else
    {
        m_lbText.m_bEnabled = TRUE;
        m_lblHeader.m_bEnabled = TRUE;
        nTop = nBorder + m_lblHeader.m_cExtent.m_nHeight;
        cExtent = m_lbText.m_cExtent;
        cExtent.m_nTop = nTop;
        cExtent.m_nHeight = nTextHeight;
        m_lbText.SetExtent(cExtent);
        nTop += nTextHeight;
    }
    int nRemovedHeight = GetIdealHeightForListbox(m_lbRemoved);
    if (!nRemovedHeight)
    {
        m_lbRemoved.m_bEnabled = FALSE;
        m_lblRemoved.m_bEnabled = FALSE;
    }
    else
    {
        m_lbRemoved.m_bEnabled = TRUE;
        m_lblRemoved.m_bEnabled = TRUE;
        cExtent = m_lblRemoved.m_cExtent;
        cExtent.m_nTop = nTop;
        m_lblRemoved.SetExtent(cExtent);
        nTop += m_lblRemoved.m_cExtent.m_nHeight;
        cExtent = m_lbRemoved.m_cExtent;
        cExtent.m_nTop = nTop;
        cExtent.m_nHeight = nRemovedHeight;
        m_lbRemoved.SetExtent(cExtent);
        nTop += nRemovedHeight;
    }
    cExtent = m_btnDone.m_cExtent;
    cExtent.m_nTop = nTop;
    m_btnDone.SetExtent(cExtent);
    nTop += cExtent.m_nHeight + nBorder;
    CGuiExtent cPanelExtent = m_cExtent;
    cPanelExtent.m_nTop = (GUI_SCREEN_HEIGHT - nTop) / 2;
    cPanelExtent.m_nLeft = (GUI_SCREEN_WIDTH - cPanelExtent.m_nWidth) / 2;
    cPanelExtent.m_nHeight = nTop;
    SetExtent(cPanelExtent);
}

// PC 0x00580610
void CPanelReward::AddButtonToArray(CExoString sText, CExoString sIcon, CExoArrayList<CGuiControl*>* plControls)
{
    if (plControls)
    {
        CGuiButton* pProto = (CGuiButton*)m_lbText.m_pProtoItem;
        if (pProto)
        {
            CGuiExtent cExtent = pProto->m_cExtent;
            CGuiIconTextButton* pButton = new CGuiIconTextButton;
            pButton->Initialize(pProto->m_cText, pProto->m_cBorder, pProto->m_cHilite, cExtent.m_nWidth, REWARD_ROW_HEIGHT, 0);
            pButton->InitializeIcon(sIcon, sIcon, "", 0, TRUE);
            pButton->m_bFixedIconSize = 1;
            pButton->m_cText.m_cParams.SetText(sText);
            cExtent = pButton->m_cExtent;
            int nIdealHeight = pButton->m_cText.GetIdealHeight(-1);
            cExtent.m_nHeight = REWARD_ROW_HEIGHT;
            if (nIdealHeight >= REWARD_ROW_HEIGHT)
            {
                cExtent.m_nHeight = nIdealHeight;
            }
            pButton->SetExtent(cExtent);
            plControls->Add(pButton);
        }
    }
}

// PC 0x005807C0
void CPanelReward::Draw(float fElapsed)
{
    BOOL bResize = FALSE;
    if (m_lRewards.num != m_lbText.GetNumItems())
    {
        m_lbText.AddControls(m_lRewards, FALSE, FALSE, TRUE, TRUE);
        bResize = TRUE;
    }
    if (m_lRemoved.num != m_lbRemoved.GetNumItems())
    {
        m_lbRemoved.AddControls(m_lRemoved, FALSE, FALSE, TRUE, TRUE);
        bResize = TRUE;
    }
    if (bResize)
    {
        ResizeForCurrentControls();
    }
    CGuiPanel::Draw(fElapsed);
}

// PC 0x00580840
void CPanelReward::AddDescLabel(CExoString sText, CExoString sIcon)
{
    AddButtonToArray(sText, sIcon, &m_lRewards);
}

// PC 0x005808E0
void CPanelReward::AddRewardXP(int nXP)
{
    CExoString sText;
    CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(46320, TRUE, 0);
    sText.Format(sFormat.CStr(), nXP);
    AddDescLabel(sText, "ui_ex_xpoints");
}

// PC 0x005809B0
void CPanelReward::AddRewardSilver(int nSilver)
{
    CExoString sText;
    CExoString sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(46321, TRUE, 0);
    sText.Format(sFormat.CStr(), nSilver);
    AddDescLabel(sText, "ui_i_money");
}

// PC 0x00580A80
void CPanelReward::AddRewardItem(int nItem)
{
    int nStrRef = GetItemStrRefFromIndex(nItem);
    CExoString sIcon = GetItemIconFromIndex(nItem);
    CExoString sText = g_pAppBase->GetTlkTable()->GetSimpleString(nStrRef, TRUE, 0);
    AddButtonToArray(sText, sIcon, &m_lRewards);
}

// PC 0x00580B50
void CPanelReward::AddRewardStyle(unsigned int nStyle)
{
    CCombat* pCombat = g_pAppBase->m_pCombat;
    if (pCombat->GetStyleGroup(nStyle) == NULL || pCombat->GetStyleGroup(nStyle)->m_nDuration == 0)
    {
        unsigned int nNameStrRef = pCombat->GetStyleNameStrRef(nStyle);
        CExoString sIcon(pCombat->GetStyleIcon(nStyle).GetResRefStr());
        CExoString sText = g_pAppBase->GetTlkTable()->GetSimpleString(129030, TRUE, 0);
        sText = sText + g_pAppBase->GetTlkTable()->GetSimpleString(nNameStrRef, TRUE, 0);
        AddDescLabel(sText, sIcon);
    }
}

// PC 0x00580CD0
void CPanelReward::RemoveItem(int nItem)
{
    int nStrRef = GetItemStrRefFromIndex(nItem);
    CExoString sIcon = GetItemIconFromIndex(nItem);
    CExoString sText = g_pAppBase->GetTlkTable()->GetSimpleString(nStrRef, TRUE, 0);
    AddButtonToArray(sText, sIcon, &m_lRemoved);
}

// PC 0x00580DA0
void CPanelReward::AddText(int nStrRef, CExoString sIcon)
{
    CExoString sText = g_pAppBase->GetTlkTable()->GetSimpleString(nStrRef, TRUE, 0);
    AddButtonToArray(sText, sIcon, &m_lRewards);
}
