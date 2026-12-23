// cpanelplayerstatus.cpp: the icons that tell the player of a change
#include "exobase.h"
#include "cguimanager.h"
#include "cpanelplayerstatus.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "worldtimer.h"

// PC 0x0057EC50
int CPanelPlayerStatus::GetIndexOfStatus(ePlayerStatus nStatus)
{
    int nNumStatus = m_lStatus.num;
    for (int nIndex = 0; nIndex < nNumStatus; nIndex++)
    {
        if (m_lStatus[nIndex]->m_nStatus == nStatus)
        {
            return nIndex;
        }
    }
    return -1;
}

// PC 0x0057ECC0
int CPanelPlayerStatus::GetExtentOfStatusIcon(ePlayerStatus nStatus, CGuiExtent* pExtent)
{
    int nNumStatus = m_lStatus.num;
    int bFound = FALSE;
    for (int nIndex = 0; nIndex < nNumStatus; nIndex++)
    {
        if (m_lStatus[nIndex]->m_nStatus == nStatus)
        {
            bFound = TRUE;
            if (pExtent != NULL)
            {
                *pExtent = m_lStatus[nIndex]->m_lblIcon.m_cExtent;
            }
            break;
        }
    }
    return bFound;
}

// PC 0x0057ED80
int CPanelPlayerStatus::IsStatusActive(ePlayerStatus nStatus)
{
    return GetIndexOfStatus(nStatus) >= 0;
}

// PC 0x0057EDA0
CPanelPlayerStatus::CPanelPlayerStatus(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_nRepositionFrom = PLAYER_STATUS_NO_REPOSITION;
    m_asIcons[PLAYER_STATUS_JOURNAL_UPDATED] = "ui_i_journal";
    m_asIcons[PLAYER_STATUS_QUEST_COMPLETE] = "ui_i_journal";
    m_asIcons[PLAYER_STATUS_CUTSCENE] = "ui_i_cutscene";
    m_asIcons[PLAYER_STATUS_LEVEL_UP] = "ui_i_levelup";
    m_asIcons[PLAYER_STATUS_MONEY] = "ui_i_money";
    m_asIcons[PLAYER_STATUS_GOOD] = "ui_i_good";
    m_asIcons[PLAYER_STATUS_EVIL] = "ui_i_evil";
    StartLoadFromLayout("playerstatus");
    InitControl(m_lblMoneyText, "lMoneyText", TRUE);
    InitControl(m_lblMoneyTextB, "lMoneyTextB", TRUE);
    {
        CGuiExtent cExtent = m_lblMoneyText.m_cExtent;
        cExtent = CGuiExtent(PLAYER_STATUS_ICON_SIZE, cExtent.m_nTop, cExtent.m_nWidth, PLAYER_STATUS_ICON_SIZE);
        m_lblMoneyText.SetExtent(cExtent);
        cExtent.m_nLeft += 2;
        cExtent.m_nTop += 2;
        m_lblMoneyTextB.SetExtent(cExtent);
    }
    StopLoadFromLayout();
}

// PC 0x0057EFA0
CPanelPlayerStatus::~CPanelPlayerStatus()
{
    int nNumStatus = m_lStatus.num;
    for (int nIndex = 0; nIndex < nNumStatus; nIndex++)
    {
        delete m_lStatus[nIndex];
        m_lStatus[nIndex] = NULL;
    }
}

// PC 0x0057F160
void CPanelPlayerStatus::AddFarRightStatus(ePlayerStatus nStatus)
{
    int nIndex = GetIndexOfStatus(nStatus);
    if (nIndex < 0)
    {
        CPlayerStatusData* pData = new CPlayerStatusData;
        pData->m_nStatus = nStatus;
        m_lStatus.Add(pData);
        pData->m_lblIcon.m_cBorder.m_cParams.SetFillImage(m_asIcons[nStatus].CStr(), 0);
        CGuiLabel* pLabel = &pData->m_lblIcon;
        AddControl(pLabel);
        CGuiExtent cPanelExtent = m_cExtent;
        CGuiExtent cExtent;
        cExtent.m_nWidth = PLAYER_STATUS_ICON_SIZE;
        cExtent.m_nHeight = PLAYER_STATUS_ICON_SIZE;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = cPanelExtent.m_nHeight - PLAYER_STATUS_ICON_SIZE;
        pLabel->SetExtent(cExtent);
    }
}

// PC 0x0057F270
void CPanelPlayerStatus::AddStandardStatus(ePlayerStatus nStatus, float fDuration, int nValue, const char* szIcon, int nAmount)
{
    if (E3 && (nStatus == PLAYER_STATUS_JOURNAL_UPDATED || nStatus == PLAYER_STATUS_QUEST_COMPLETE))
    {
        return;
    }
    int nIndex = GetIndexOfStatus(nStatus);
    if (nIndex < 0)
    {
        if (nStatus == PLAYER_STATUS_JOURNAL_UPDATED)
        {
            nIndex = GetIndexOfStatus(PLAYER_STATUS_QUEST_COMPLETE);
        }
        else if (nStatus == PLAYER_STATUS_QUEST_COMPLETE)
        {
            nIndex = GetIndexOfStatus(PLAYER_STATUS_JOURNAL_UPDATED);
        }
    }
    CPlayerStatusData* pData;
    if (nIndex < 0)
    {
        pData = new CPlayerStatusData;
        pData->m_nStatus = nStatus;
        m_lStatus.Add(pData);
        int nNumStatus = m_lStatus.num;
        if (szIcon == NULL)
        {
            szIcon = m_asIcons[nStatus].CStr();
        }
        pData->m_lblIcon.m_cBorder.m_cParams.SetFillImage((char*)szIcon);
        CGuiLabel* pLabel = &pData->m_lblIcon;
        AddControl(pLabel);
        nIndex = nNumStatus - 1;
        int nTop = nIndex * PLAYER_STATUS_ICON_SPACING;
        CGuiExtent cExtent;
        cExtent.m_nWidth = PLAYER_STATUS_ICON_SIZE;
        cExtent.m_nHeight = PLAYER_STATUS_ICON_SIZE;
        cExtent.m_nLeft = 0;
        cExtent.m_nTop = nTop;
        pLabel->SetExtent(cExtent);
    }
    else
    {
        pData = m_lStatus[nIndex];
    }
    pData->m_nValue = nValue;
    pData->m_nAmount = nAmount;
    if (fDuration > 0.0f)
    {
        pData->m_nExpireTime = g_pAppBase->GetPauseTimer()->GetSnapshotTime() + (unsigned __int64)(fDuration * 1000000.0f);
    }
    else
    {
        pData->m_nExpireTime = (unsigned __int64)-1;
    }
    CGuiEventScheduler& cScheduler = pData->m_lblIcon.m_cEventScheduler;
    cScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.2f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    if (nStatus == PLAYER_STATUS_JOURNAL_UPDATED || nStatus == PLAYER_STATUS_QUEST_COMPLETE)
    {
        cScheduler.AddEventSound("gui_journal_entry", 0.5f, GUI_EVENT_TYPE_APPEND);
    }
    cScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.2f, 0.5f, GUI_EVENT_TYPE_APPEND);
    cScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.2f, 1.0f, GUI_EVENT_TYPE_APPEND);
    cScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.2f, 1.5f, GUI_EVENT_TYPE_APPEND);
    cScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.2f, 2.0f, GUI_EVENT_TYPE_APPEND);
    cScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.2f, 2.5f, GUI_EVENT_TYPE_APPEND);
    cScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.2f, 3.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x0057F570
void CPanelPlayerStatus::PositionMoneyText()
{
    CGuiExtent cExtent;
    if (!GetExtentOfStatusIcon(PLAYER_STATUS_MONEY, &cExtent))
    {
        m_lblMoneyText.m_bEnabled = FALSE;
        m_lblMoneyTextB.m_bEnabled = FALSE;
        return;
    }
    CGuiLabel* pTextB = &m_lblMoneyTextB;
    CGuiLabel* pText = &m_lblMoneyText;
    pText->m_bEnabled = TRUE;
    pTextB->m_bEnabled = TRUE;
    CGuiExtent cText = m_lblMoneyText.m_cExtent;
    int nTop = cExtent.m_nTop + (cExtent.m_nHeight >> 1) - (cText.m_nHeight >> 1);
    cExtent.m_nHeight = cText.m_nHeight;
    cExtent.m_nTop = nTop;
    cExtent.m_nLeft = cText.m_nLeft;
    cExtent.m_nWidth = cText.m_nWidth;
    pText->SetExtent(cExtent);
    cExtent.m_nLeft += 2;
    cExtent.m_nTop += 2;
    pTextB->SetExtent(cExtent);
}

// PC 0x0057F630
void CPanelPlayerStatus::InitMoneyText(int nAmount)
{
    m_lblMoneyText.m_cText.m_cParams.SetText(CExoString(nAmount));
    m_lblMoneyTextB.m_cText.m_cParams.SetText(CExoString(nAmount));
    int nWidth = m_lblMoneyText.m_cText.GetIdealWidth(1);
    CGuiExtent cText = m_lblMoneyText.m_cExtent;
    CGuiExtent cExtent(cText.m_nLeft, cText.m_nTop, nWidth, cText.m_nHeight);
    m_lblMoneyText.SetExtent(cExtent);
    cExtent.m_nLeft += 2;
    cExtent.m_nTop += 2;
    m_lblMoneyTextB.SetExtent(cExtent);
    BringControlToFront(&m_lblMoneyTextB);
    BringControlToFront(&m_lblMoneyText);
    CGuiExtent cPanelExtent = m_cExtent;
    if (cPanelExtent.m_nWidth < cText.m_nLeft + nWidth)
    {
        cPanelExtent.m_nWidth = cText.m_nLeft + nWidth + 2;
        SetExtent(cPanelExtent);
    }
    PositionMoneyText();
}

// PC 0x0057F7B0
void CPanelPlayerStatus::RepositionLabels(int nFrom)
{
    BOOL bMoney = FALSE;
    int nNumStatus = m_lStatus.num;
    for (int nIndex = 0, nTop = 0; nIndex < nNumStatus; nIndex++, nTop += PLAYER_STATUS_ICON_SPACING)
    {
        CPlayerStatusData* pData = m_lStatus[nIndex];
        CGuiExtent cExtent(0, nTop, PLAYER_STATUS_ICON_SIZE, PLAYER_STATUS_ICON_SIZE);
        pData->m_lblIcon.SetExtent(cExtent);
        if (pData->m_nStatus == PLAYER_STATUS_MONEY)
        {
            bMoney = TRUE;
        }
    }
    if (bMoney)
    {
        PositionMoneyText();
    }
}

// PC 0x0057F860
void CPanelPlayerStatus::AddStatus(ePlayerStatus nStatus, float fDuration, int nValue, const char* szIcon, int nAmount)
{
    if (nStatus == PLAYER_STATUS_CUTSCENE)
    {
        AddFarRightStatus(nStatus);
    }
    else if (nStatus == PLAYER_STATUS_RESERVED5)
    {
    }
    else if (nStatus == PLAYER_STATUS_MONEY)
    {
        if (nAmount != 0)
        {
            CManagerWarriors* pManager = m_pManager->AsWarriorsManager();
            if (pManager->GetPanel(PANEL_STORE) == NULL)
            {
                AddStandardStatus(PLAYER_STATUS_MONEY, fDuration, nValue, szIcon, nAmount);
                InitMoneyText(nAmount);
                m_pManager->PlayGuiSound(GUI_SOUND_MONEY);
            }
        }
    }
    else if (nStatus == PLAYER_STATUS_LEVEL_UP)
    {
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL && !pPlayer->m_bLevelUpDisabled)
        {
            AddStandardStatus(PLAYER_STATUS_LEVEL_UP, fDuration, nValue, szIcon, nAmount);
        }
    }
    else
    {
        AddStandardStatus(nStatus, fDuration, nValue, szIcon, nAmount);
    }
}

// PC 0x0057F940
void CPanelPlayerStatus::RemoveStatusAtIndex(int nIndex)
{
    if (nIndex >= 0 && nIndex < m_lStatus.num)
    {
        BOOL bMoney = m_lStatus[nIndex]->m_nStatus == PLAYER_STATUS_MONEY;
        RemoveControl(&m_lStatus[nIndex]->m_lblIcon);
        delete m_lStatus[nIndex];
        m_lStatus.DelIndex(nIndex);
        if (nIndex < m_nRepositionFrom)
        {
            m_nRepositionFrom = nIndex;
        }
        if (bMoney)
        {
            PositionMoneyText();
        }
    }
}

// PC 0x0057FA10
void CPanelPlayerStatus::UpdateListToTime(unsigned __int64 nTime)
{
    for (int nIndex = 0; nIndex < m_lStatus.num; nIndex++)
    {
        if (m_lStatus[nIndex]->m_nExpireTime <= nTime)
        {
            RemoveStatusAtIndex(nIndex--);
        }
        else if (m_lStatus[nIndex]->m_nValue)
        {
            CPlayerStatusData* pData = m_lStatus[nIndex];
        }
    }
}

// PC 0x0057FB00
void CPanelPlayerStatus::RemoveStatus(ePlayerStatus nStatus)
{
    int nIndex = GetIndexOfStatus(nStatus);
    if (nIndex >= 0)
    {
        RemoveStatusAtIndex(nIndex);
    }
}

// PC 0x0057FB20
void CPanelPlayerStatus::Draw(float fElapsed)
{
    UpdateListToTime(g_pAppBase->GetPauseTimer()->GetSnapshotTime());
    if (m_nRepositionFrom < PLAYER_STATUS_NO_REPOSITION)
    {
        RepositionLabels(m_nRepositionFrom);
        m_nRepositionFrom = PLAYER_STATUS_NO_REPOSITION;
    }
    if (m_lStatus.num > 0)
    {
        CGuiPanel::Draw(fElapsed);
    }
}
