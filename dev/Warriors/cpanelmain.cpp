///////////////////////////////////////////////////////////////////////////////
//  cpanelmain.cpp
//
//  The game's interface manager and the panels of the main game screens.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <string.h>
#include "exobase.h"
#include "exoresman.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "cguifade.h"
#include "cpanelhelpbar.h"
#include "cinputtypemanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "croom.h"
#include "cguiareatransition.h"
#include "cwartlktable.h"
#include "cobjectid.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurrenderdx.h"
#include "cpanelcombatstyleselector.h"
#include "cpanelcutsceneskip.h"
#include "cpanelloadingscreen.h"
#include "crebootinfo.h"
#include "ccreature.h"
#include "cpanelload.h"
#include "cpanelingameloop.h"
#include "cplayercreature.h"
#include "carea.h"
#include "cchapterscreen.h"
#include "cfloatymanager.h"
#include "cguimessagebox.h"
#include "cpanelcombathealth.h"
#include "cguicollections.h"
#include "cpanelmodelview.h"
#include "cpanelplayerstatus.h"
#include "cpanelpcstyles.h"
#include "crules.h"
#include "cguijournal.h"
#include "cguikeyboard.h"
#include "mgspecials.h"
#include "cpanelamulet2.h"
#include "careamap.h"
#include "cpanelareaselect.h"
#include "cpanelcharsummary.h"
#include "cpanelcharmodel.h"
#include "cpanelcharselect.h"
#include "cpanelcontroldisplay.h"
#include "cpanelconversationstats.h"
#include "cpanelcurrenthenchman.h"
#include "cpanelcustomstats.h"
#include "cpanelcustomstyle.h"
#include "cpanelcustomvideo.h"
#include "cpanele3disabled.h"
#include "cpanele3focusmode.h"
#include "cpanele3quitgame.h"
#include "cpanele3start.h"
#include "cpanelesrb.h"
#include "cpanelfocusstats.h"
#include "cpanelfocustime.h"
#include "cpanelhenchmanmode.h"
#include "cpanelhenchmen.h"
#include "cpanelhideload.h"
#include "cpanelhint.h"
#include "cpanelimprovweapon.h"
#include "mgdeath.h"
#include "cpanelmgspecialselect.h"
#include "cpanelmaplegend.h"
#include "cpanelmaster.h"
#include "cpanelmenu.h"
#include "cpanelminigame.h"
#include "cpaneloptions.h"
#include "cpaneloptionsexplore.h"
#include "cpanelpcstylemap.h"
#include "cpanelreward.h"
#include "cpanelringscrolling.h"
#include "cpanelstartscene.h"
#include "cpanelstore.h"
#include "cpanelstyleflash.h"
#include "cpanelstyleinfo.h"
#include "cpanelstylemapper.h"
#include "cpanelstyleselectquick.h"
#include "cpanelcombatstyleswitcherbig.h"
#include "cpaneltextandimages.h"
#include "cpaneltutorial.h"
#include "cworldmap.h"
#include "cgameoptions.h"
#include "../ExoBase/xbox_port/iniparser.h"

#define SAVE_ERROR_NONE             0

#define STRREF_END_CONVERSATION     1194
#define STRREF_CONTINUE_CONVERSATION 1195
#define STRREF_HELP_QUIT            26593
#define STRREF_SKIP_CUTSCENE        34145
#define STRREF_SKIP_ALIEN_VO        113596
#define STRREF_HELP_LOAD            130073
#define STRREF_HELP_RELOAD          130074
#define STRREF_LEVELUP_ABORT        107035
#define STRREF_LEVELUP_POINTS       2343
#define STRREF_LEVELUP_BODY         6140
#define STRREF_LEVELUP_MIND         6141
#define STRREF_LEVELUP_SPIRIT       6142
#define STRREF_LEVELUP_DONE         6143
#define STRREF_LEVELUP_BALANCED     6357
#define STRREF_LEVELUP_CANCEL       130084
#define STRREF_LEVELUP_POINTS_LEFT  66885
#define STRREF_HELP_BACK            88618
#define STRREF_HELP_PROGRESS        130071
#define STRREF_HELP_CONVERSATIONS   130075
#define STRREF_HELP_TECHNIQUES      130076
#define STRREF_HELP_STATS           130077
#define STRREF_HELP_LEVEL_UP        130078
#define STRREF_RECORD_CLOSE         115254
#define STRREF_RECORD_EXPERIENCE    102439
#define STRREF_HELP_RECORD          130079
#define STRREF_HELP_LEVELUP_STAT    130080
#define STRREF_HELP_LEVELUP_POINTS  130081
#define STRREF_HELP_LEVELUP_DONE    130082
#define STRREF_HELP_LEVELUP_BALANCED 130083
#define STRREF_HELP_LEVELUP_CANCEL  130085

// What one point of body, mind or spirit adds to health, focus or chi
#define LEVELUP_STAT_PER_POINT      10.0f

#define MODELVIEW_ALIGNMENT_MAX     205
#define MODELVIEW_ALIGNMENT_BOTTOM  230

// The layout an artist loads in place of the area's own
BOOL g_bArtistOverride = FALSE;
CResRef g_cOverrideLayout;

static Vector vYellow(0.75f, 0.55f, 0.01f);
#define PROGRESS_ROW_HEIGHT         22
#define STRREF_STYLE_TRAINING_OPTION 6621
#define STRREF_PROGRESS_KILLS       5304
#define STRREF_PROGRESS_FAVORITE_STYLE 44905
static Vector vWhite(0.91f, 0.91f, 0.91f);

// The animation of the player while a line is spoken or answered
#define ANIMATION_PROGRAMMERDEFAULTLISTEN 331
#define ANIMATION_RESET_DIALOG              342
#define STRREF_TUTORIAL_JOURNAL             26867
#define STRREF_TUTORIAL_CONVERSATIONS       125344
#define STRREF_TUTORIAL_LEVEL_UP            68107
#define STRREF_TUTORIAL_MAP                 107172
#define STRREF_TUTORIAL_AMULET              71426
#define STRREF_TUTORIAL_AMULET_SECOND_PIECE 117370
#define STRREF_TUTORIAL_AMULET_THIRD_PIECE  19536
#define STRREF_TUTORIAL_STYLE_POINTS        45877
#define STRREF_TUTORIAL_FOCUS_MODE          107590
#define OBJECT_INVALID              0xFFFFFFFF



const char* CPanelStatic::m_pSplashScreens[NUM_STATIC_IMAGES] =
{
    "ui_ls_tiger", "ui_ls_furious", "ui_ls_lu", "ui_ls_monk", "ui_ls_scholar", "ui_ls_wu", "ui_ls_radient"
};

//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0055BC70
CPanelStatic::CPanelStatic(CGuiManager* pManager)
    : CGuiPanel(pManager)
{
    memset(m_abImageShown, 0, sizeof(m_abImageShown));
    StartLoadFromLayout("staticpanel");
    StopLoadFromLayout();
}

// PC 0x00563630
CGuiInputPanic::CGuiInputPanic(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("inputpanic");
    InitControl(m_lblPanic, "LabelPanic", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CGuiInputPanic::OnButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CGuiInputPanic::OnButton);
    StopLoadFromLayout();

    m_bWasPaused = g_pAppBase->GetGamePaused();
    g_pAppBase->SetGamePaused(TRUE, FALSE);
    ResizeToFit();
}

// PC 0x005616E0
void CGuiInputPanic::OnButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->m_cXbInput.SetActiveGamepad(g_pAppBase->m_cXbInput.m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState, 0);
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_INPUT_PANIC);
        g_pAppBase->SetGamePaused(m_bWasPaused, FALSE);
        g_pExoBase->GetExoDebug()->m_sLogString.DummyFormat("%s:%d: Input panic panel dismissed.", __FILE__, __LINE__);
    }
}

// PC 0x0055BD00
void CGuiInputPanic::ResizeToFit()
{
    int nMaxWidth = 2 * g_nScreenWidth / 3;
    int nWidth = g_nScreenWidth + 1;
    int nLines = 0;
    while (nWidth > nMaxWidth)
    {
        nLines++;
        nWidth = m_lblPanic.m_cText.GetIdealWidth(nLines);
    }

    CGuiExtent cExtent = m_lblPanic.m_cExtent;
    cExtent.m_nWidth = nWidth;
    m_lblPanic.SetExtent(cExtent);

    int nHeight = m_lblPanic.m_cText.GetIdealHeight(-1);
    cExtent.m_nLeft = 16;
    cExtent.m_nTop = 16;
    cExtent.m_nHeight = nHeight;
    m_lblPanic.SetExtent(cExtent);

    CGuiExtent cPanelExtent = m_cExtent;
    cPanelExtent.m_nLeft = (640 - cExtent.m_nWidth) / 2;
    cPanelExtent.m_nTop = (480 - cExtent.m_nHeight) / 2;
    cPanelExtent.m_nWidth = nWidth + 32;
    cPanelExtent.m_nHeight = nHeight + 32;
    SetExtent(cPanelExtent);
}

// PC 0x0055BE10
CGuiAreaTransition::CGuiAreaTransition(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("areatrans");
    InitControl(m_lblAreaTrans, "LabelAreaTrans", TRUE);
    StopLoadFromLayout();
    SetActiveControl(&m_lblAreaTrans, FALSE);
}

// PC 0x0055E0A0
CPanelConversationEntry::CPanelConversationEntry(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_nPanelSize = PANEL_SIZE_SMALL;
    StartLoadFromLayout("lti_convoent");
    InitControl(m_lbEntry, "lbMain", TRUE);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelConversationEntry::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelConversationEntry::OnRStickDown);
    StopLoadFromLayout();
    SetActiveControl(&m_lbEntry, FALSE);

    CGuiExtent cListExtent = m_lbEntry.m_cExtent;
    m_nListTop = cListExtent.m_nTop;
    m_nListBottomMargin = m_cExtent.m_nHeight - cListExtent.m_nHeight - cListExtent.m_nTop;

    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nHeight = 0;
    SetExtent(cExtent);
}

// PC 0x0055BED0
void CPanelConversationEntry::Draw(float fElapsed)
{
    BOOL bVisible = m_lbEntry.m_bVisible;
    if (m_cEventScheduler.GetNumPendingEvents())
    {
        m_lbEntry.m_bVisible = FALSE;
    }
    CGuiPanel::Draw(fElapsed);
    m_lbEntry.m_bVisible = bVisible;
}

// PC 0x0055BF20
void CPanelConversationEntry::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbEntry.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x0055BF50
void CPanelConversationEntry::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbEntry.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
}

// PC 0x00560540
void CPanelConversationEntry::SetEntry(const CExoLocString& lsText, unsigned long oidSpeaker, unsigned char nGender)
{
    CGuiManager::m_MouseInfo.HideMouseCursor();

    CExoString sText;
    sText = lsText.GetString(nGender);

    CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
    CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
    pTlkTable->m_pObject = pSpeaker;
    pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
    pTlkTable->m_bUseObject = FALSE;
    pTlkTable->m_bRemoveActions = 0;
    pTlkTable->ParseStrInternal(sText);

    CGuiControl* pProto = m_lbEntry.m_pProtoItem;
    CGuiLabel* pLabel = new CGuiLabel();
    pLabel->Initialize(pProto->m_cExtent, (CGuiLabel*)pProto);
    pLabel->m_cText.m_cParams.SetText(sText);
    CGuiExtent cExtent = pLabel->m_cExtent;
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1);
    pLabel->SetExtent(cExtent);
    m_lbEntry.AddControls((CGuiControl**)&pLabel, 1, TRUE, FALSE, FALSE, TRUE);
    ResizePanel(0.0f);
}

// PC 0x0055E260
void CPanelConversationEntry::ResizePanel(float fDuration)
{
    CGuiControl* pControl = m_lbEntry.GetControl(0);
    if (pControl != NULL)
    {
        int nIdealHeight = ((CGuiLabel*)pControl)->m_cText.GetIdealHeight(-1);
        int nHeight = m_lbEntry.m_bVisible ? nIdealHeight : 0;
        if (nHeight > 0)
        {
            nHeight += m_nListTop + m_nListBottomMargin;
        }
        int nPanelHeight = GetIdealHeight();
        CGuiExtent cPanelExtent = m_cExtent;
        CGuiExtent cListExtent = m_lbEntry.m_cExtent;
        cPanelExtent.m_nHeight = nHeight > nPanelHeight && nHeight < nPanelHeight + (nPanelHeight >> 2) ? nHeight : GetIdealHeight();
        cListExtent.m_nHeight = cPanelExtent.m_nHeight - m_nListBottomMargin - m_nListTop;
        int nItemHeight = max(cListExtent.m_nHeight, nIdealHeight);
        CGuiExtent cItemExtent = pControl->m_cExtent;
        cItemExtent.m_nHeight = nItemHeight;
        pControl->SetExtent(cItemExtent);
        m_lbEntry.SetItemsOversized(nItemHeight > cListExtent.m_nHeight);

        m_cEventScheduler.AddEventMove(m_cExtent, cPanelExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lbEntry.m_cEventScheduler.AddEventMove(m_lbEntry.m_cExtent, cListExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
    }
    else
    {
        CGuiExtent cPanelExtent = m_cExtent;
        CGuiExtent cListExtent = m_lbEntry.m_cExtent;
        cPanelExtent.m_nHeight = GetIdealHeight();
        cListExtent.m_nHeight = cPanelExtent.m_nHeight - cListExtent.m_nTop;
        m_cEventScheduler.AddEventMove(m_cExtent, cPanelExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
        m_lbEntry.m_cEventScheduler.AddEventMove(m_lbEntry.m_cExtent, cListExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
    }
}

int CPanelConversationEntry::GetIdealHeight()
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

// PC 0x0055E4A0
void CPanelConversationEntry::SetPanelSize(ePanelSize nPanelSize, float fScale)
{
    if (nPanelSize != m_nPanelSize)
    {
        m_nPanelSize = nPanelSize;
        ResizePanel(fScale);
    }
}

// PC 0x0055BF80
CExoString CPanelConversationEntry::GetEntryText()
{
    CExoString sText;
    CGuiLabel* pLabel = (CGuiLabel*)m_lbEntry.GetControl(0);
    if (pLabel)
    {
        sText = pLabel->m_cText.m_cParams.m_sText;
    }
    return sText;
}

// PC 0x005606D0
CPanelConversationReply::CPanelConversationReply(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    m_bNoReplies = TRUE;
    m_oidPlayer = CObjectId::INVALID_OID.m_nId;
    m_oidOwner = (unsigned long)-1;
    m_nSelectedReply = -1;
    StartLoadFromLayout("lti_convorep");
    InitControl(m_lbReplies, "ListBoxReply", TRUE);
    InitControl(m_lblArrowLeft, "LabelArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "LabelArrowRight", TRUE);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelConversationReply::OnRStickUp);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelConversationReply::OnRStickDown);
    StopLoadFromLayout();
    SetActiveControl(&m_lbReplies, FALSE);
    m_lblArrowLeft.SetVisible(FALSE);
    m_lblArrowRight.SetVisible(FALSE);

    CGuiExtent& cListExtent = m_lbReplies.m_cExtent;
    m_nListTop = cListExtent.m_nTop;
    m_nListBottomMargin = m_cExtent.m_nHeight - cListExtent.m_nHeight - m_nListTop;
    m_lbReplies.SetClipItems(TRUE);

    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nTop += cExtent.m_nHeight;
    cExtent.m_nHeight = 0;
    SetExtent(cExtent);
    m_bReplying = FALSE;
    m_lbReplies.m_bMouseScrolling = TRUE;
}

// PC 0x0055C010
CGuiObject* CPanelConversationReply::HitCheckMouse(int nX, int nY)
{
    CGuiPanel::HitCheckMouse(nX, nY);
    return this;
}

// PC 0x0055E4C0
void CPanelConversationReply::HandleInputEvent(int nEvent, long nParam)
{
    if (m_bReplying)
    {
        if (nEvent == GUIEVENT_MOUSE_DOWN)
        {
            if (m_lbReplies.GetSelectedControl() != NULL)
            {
                OnSelectButton(m_lbReplies.GetSelectedControl(), 1);
            }
            return;
        }
        CGuiPanel::HandleInputEvent(nEvent, nParam);
        return;
    }

    if (!m_bNoReplies && m_lbReplies.GetNumItems() > 0)
    {
        CGuiManager::m_MouseInfo.ShowMouseCursor();
    }
    CGuiPanel::HandleInputEvent(nEvent, nParam);
}

// PC 0x00567700
void CPanelConversationReply::Draw(float fElapsed)
{
    BOOL bVisible = m_lbReplies.m_bVisible;
    if (m_cEventScheduler.GetNumPendingEvents())
    {
        m_lbReplies.m_bVisible = FALSE;
    }
    m_lblArrowLeft.m_bVisible = FALSE;
    if (m_pManager->AsWarriorsManager()->m_pPanels[PANEL_IN_GAME_LOOP] == NULL || m_pManager->AsWarriorsManager()->GetInGameLoopPanel()->m_bWaitingForFade)
    {
        CGuiPanel::Draw(fElapsed);
    }
    m_lbReplies.SetVisible(bVisible);

    CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidOwner);
    BOOL bAlienVOSkip = pOwner ? pOwner->GetConversationAlienVOSkip() : FALSE;
    CPanelCutsceneSkip* pPanel = (CPanelCutsceneSkip*)m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CUTSCENE_SKIP];
    if (bAlienVOSkip)
    {
        if (pPanel == NULL)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CUTSCENE_SKIP, 0);
            pPanel = (CPanelCutsceneSkip*)m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CUTSCENE_SKIP];
        }
        if (!pPanel->m_cEventScheduler.GetNumPendingEvents())
        {
            pPanel->SetDeleteTimer(0.0f);
            pPanel->m_lblXButton.m_cBorder.SetFillImage("");
            pPanel->m_lblXText.m_cText.m_cParams.SetStrRef(STRREF_SKIP_ALIEN_VO);
        }
        CGuiExtent cExtent = pPanel->m_cExtent;
        cExtent.m_nTop = m_cExtent.m_nTop - cExtent.m_nHeight;
        pPanel->SetExtent(cExtent);
    }
    else if (g_pAppBase->GetCampaign()->m_cRegisteredScript.IsValid())
    {
        if (pPanel == NULL)
        {
            m_pManager->AsWarriorsManager()->NewPanel(PANEL_CUTSCENE_SKIP, 0);
            pPanel = (CPanelCutsceneSkip*)m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CUTSCENE_SKIP];
        }
        pPanel->m_lblXButton.m_cBorder.SetFillImage("");
        pPanel->m_lblXText.m_cText.m_cParams.SetStrRef(STRREF_SKIP_CUTSCENE);
        CGuiExtent cExtent = pPanel->m_cExtent;
        cExtent.m_nTop = m_cExtent.m_nTop - cExtent.m_nHeight;
        pPanel->SetExtent(cExtent);
    }
    else if (pPanel)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CUTSCENE_SKIP);
    }
}

// PC 0x0055E540
void CPanelConversationReply::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    CGuiPanel* pPanel = m_pManager->AsWarriorsManager()->GetPanel(PANEL_CUTSCENE_SKIP);
    if (pPanel)
    {
        CGuiExtent cPanelExtent = pPanel->m_cExtent;
        cPanelExtent.m_nTop = m_cExtent.m_nTop - cPanelExtent.m_nHeight;
        pPanel->SetExtent(cPanelExtent);
    }
}

// PC 0x00560950
void CPanelConversationReply::SetEntry(const CExoString& sEntry, unsigned long oidOwner)
{
    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lControls;
    CExoString sText;
    CGuiLabelHilight* pProto = (CGuiLabelHilight*)m_lbReplies.m_pProtoItem;
    cExtent = m_lbReplies.m_cItemExtent;
    lControls.SetSize(1);

    CGuiLabelHilightReply* pLabel = new CGuiLabelHilightReply;
    pLabel->Initialize(cExtent, pProto);
    pLabel->m_cText.m_cParams.SetText(sEntry);
    cExtent.m_nHeight = pLabel->m_cText.GetIdealHeight(-1) + pLabel->m_cHilite.m_cParams.GetBorderDim() * 2;
    pLabel->SetExtent(cExtent);
    pLabel->m_cHilite.m_cParams.SetCornerImage("");
    pLabel->m_cHilite.m_cParams.SetEdgeImage("");
    pLabel->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelConversationReply::OnSelectButton);
    pLabel->AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelConversationReply::OnSelectButton);
    m_bReplying = TRUE;
    lControls[0] = pLabel;
    m_lbReplies.AddControls(lControls, TRUE, FALSE, FALSE, TRUE);
    m_lbReplies.SetSelectedControl(0, FALSE);
    m_oidOwner = oidOwner;
    m_oidPlayer = CObjectId::INVALID_OID.m_nId;
    m_bNoReplies = TRUE;
    m_lblArrowLeft.SetVisible(FALSE);
    m_lblArrowRight.SetVisible(FALSE);
    ResizePanel(0.0f);
    m_lbReplies.SetAutoScroll(0.01f, 0.01f);
    m_lbReplies.SetVisible(TRUE);
}

// PC 0x00561750
void CPanelConversationReply::SetReplies(const CExoLocString* pReplies, const unsigned long* pReplyIndices, unsigned long nReplies, unsigned long oidPlayer, unsigned long oidOwner, unsigned long nEntry, BOOL bEndOfConversation)
{
    if (nReplies > 0)
    {
        SetPanelSize(PANEL_SIZE_LARGE, 0.0f);
    }

    CGuiExtent cExtent;
    CExoArrayList<CGuiControl*> lControls;
    CExoString sText;
    CGameObject* pPlayer = g_pAppBase->GetCampaign()->GetGameObject(oidPlayer);
    cExtent = m_lbReplies.m_cItemExtent;
    CGuiLabelHilight* pProto = (CGuiLabelHilight*)m_lbReplies.m_pProtoItem;
    lControls.SetSize(nReplies);
    for (unsigned long i = 0; i < nReplies; i++)
    {
        CGuiLabelHilightReply* pLabel = new CGuiLabelHilightReply;
        pLabel->Initialize(cExtent, pProto);
        sText = pReplies[i].GetString(pPlayer->GetGender());
        if (sText.IsEmpty())
        {
            if (bEndOfConversation)
            {
                pLabel->m_cText.m_cParams.SetStrRef(STRREF_END_CONVERSATION);
            }
            else
            {
                pLabel->m_cText.m_cParams.SetStrRef(STRREF_CONTINUE_CONVERSATION);
            }
        }
        else
        {
            CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
            pTlkTable->m_pObject = pPlayer;
            pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
            pTlkTable->m_bUseObject = FALSE;
            pTlkTable->m_bRemoveActions = 0;
            pTlkTable->ParseStrInternal(sText);
            pLabel->m_cText.m_cParams.SetText(sText);
        }
        unsigned long nReplyIndex = pReplyIndices[i];
        pLabel->m_nReplyIndex = nReplyIndex;
        int nBorder = pLabel->m_cHilite.m_cParams.GetBorderDim();
        int nHeight = pLabel->m_cText.GetIdealHeight(-1) + nBorder * 2 + 5;
        cExtent.m_nHeight = nHeight;
        pLabel->SetExtent(cExtent);
        pLabel->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelConversationReply::OnSelectButton);
        pLabel->AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelConversationReply::OnSelectButton);
        m_bReplying = FALSE;
        pLabel->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelConversationReply::OnSelectButton);
        pLabel->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelConversationReply::OnEnterButton);
        pLabel->AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelConversationReply::OnExitButton);
        if (i >= nReplies)
        {
            pLabel->SetActive(FALSE);
        }
        lControls[i] = pLabel;
    }
    m_oidOwner = oidOwner;
    m_oidPlayer = oidPlayer;
    m_lbReplies.AddControls(lControls, TRUE, FALSE, TRUE, TRUE);
    m_lbReplies.SetSelectedControl(0, FALSE);
    m_nEntry = nEntry;
    m_bEndOfConversation = bEndOfConversation;
    m_bNoReplies = FALSE;
    m_nSelectedReply = -1;
    ResizePanel(0.0f);
    m_lbReplies.SetAutoScroll(0.5f, 0.5f);
    m_lbReplies.SetVisible(TRUE);
}

// PC 0x00560B90
void CPanelConversationReply::SetPanelSize(ePanelSize nPanelSize, float fScale)
{
    if (nPanelSize != m_nPanelSize)
    {
        m_nPanelSize = nPanelSize;
        ResizePanel(fScale);
    }
}

// PC 0x0055E5D0
void CPanelConversationReply::ResizePanel(float fDuration)
{
    int nHeight = 0;
    CGuiControl* pControl = m_lbReplies.GetControl(0);
    if (pControl && pControl->AsLabelHilight())
    {
        CGuiLabelHilight* pLabel = pControl->AsLabelHilight();
        nHeight = pLabel->m_cText.GetIdealHeight(-1);
        if (nHeight > 0)
        {
            nHeight += m_nListTop + m_nListBottomMargin;
        }
    }
    int nMaxHeight = GetIdealHeight() + (GetIdealHeight() >> 2);
    CGuiExtent cPanelExtent = m_cExtent;
    CGuiExtent cListExtent = m_lbReplies.m_cExtent;
    int nPanelHeight = nHeight > GetIdealHeight() && nHeight < nMaxHeight ? nHeight : GetIdealHeight();
    cPanelExtent.m_nTop = 480 - nPanelHeight;
    cPanelExtent.m_nHeight = nPanelHeight;
    cPanelExtent.m_nTop++;
    cListExtent.m_nHeight = nPanelHeight - m_nListBottomMargin;
    m_cEventScheduler.AddEventMove(m_cExtent, cPanelExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lbReplies.m_cEventScheduler.AddEventMove(m_lbReplies.m_cExtent, cListExtent, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);
}

int CPanelConversationReply::GetIdealHeight()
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

// PC 0x0055C030
void CPanelConversationReply::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0 && !m_cEventScheduler.GetNumPendingEvents() && pControl->AsLabelHilight())
    {
        if (m_bNoReplies)
        {
            CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidOwner);
            if (pOwner)
            {
                if (pOwner->IsConversationEntrySkippable() && !pOwner->IsConversationPaused())
                {
                    pOwner->SetConversationDelay(0.0f, OBJECT_INVALID);
                    g_pAppBase->GetCampaign()->StopLastConversationVO(ANIMATION_PROGRAMMERDEFAULTLISTEN);
                }
                return;
            }
            m_bEndOfConversation = TRUE;
        }
        else
        {
            unsigned long nReply = ((CGuiLabelHilightReply*)pControl->AsLabelHilight())->m_nReplyIndex;
            if (!m_bEndOfConversation)
            {
                CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidOwner);
                if (pOwner)
                {
                    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
                    pPlayer->SetAnimation(ANIMATION_PROGRAMMERDEFAULTLISTEN, 1.0f, 0, 0.0f, NULL);
                    pOwner->ReplyConversation(TRUE, nReply, FALSE, m_nEntry);
                }
                else
                {
                    m_bEndOfConversation = TRUE;
                }
            }
            else
            {
                CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidOwner);
                if (pObject)
                {
                    pObject->StopConversation();
                }
            }
        }

        if (m_bEndOfConversation)
        {
            g_pAppBase->GetCampaign()->EndCutscene(TRUE, FALSE, TRUE);
        }
    }
}

// PC 0x0055C1C0
void CPanelConversationReply::OnEnterButton(CGuiControl* pControl, long nParam)
{
    CGuiLabelHilight* pLabel = pControl->AsLabelHilight();
    if (pLabel)
    {
        pLabel->m_cText.m_cParams.SetColor(Vector(0.75f, 0.61f, 0.13f));
        unsigned long nReply = ((CGuiLabelHilightReply*)pControl->AsLabelHilight())->m_nReplyIndex;
        CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidOwner);
        if (pOwner)
        {
            pOwner->GetCGameObject_AI()->SetPlayerReplyEmotion(nReply);
            pOwner->GetCGameObject_AI()->SetPlayerReplyAnimation(nReply);
        }
    }
}

// PC 0x0055E770
void CPanelConversationReply::OnRStickUp(CGuiControl* pControl, long nParam)
{
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONVERSATION_ENTRY))
    {
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONVERSATION_ENTRY)->HandleInputEvent(GUIEVENT_RSTICK_UP, nParam);
    }
}

// PC 0x0055E7B0
void CPanelConversationReply::OnRStickDown(CGuiControl* pControl, long nParam)
{
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONVERSATION_ENTRY))
    {
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_CONVERSATION_ENTRY)->HandleInputEvent(GUIEVENT_RSTICK_DOWN, nParam);
    }
}

// PC 0x0055C260
void CPanelConversationReply::OnExitButton(CGuiControl* pControl, long nParam)
{
    CGuiLabelHilight* pLabel = pControl->AsLabelHilight();
    if (pLabel)
    {
        pLabel->m_cText.m_cParams.SetColor(Vector(0.91f, 0.91f, 0.91f));
    }
}

// PC 0x0055C2A0
CPanelFloatingText::CPanelFloatingText(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("floatingtext");
    InitControl(m_lblText, "LabelFloatingText", TRUE);
    InitControl(m_lblClose, "LabelClose", TRUE);

    CExoString sClose = m_lblClose.m_cText.m_cParams.m_sText;
    CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
    pTlkTable->m_pObject = NULL;
    pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
    pTlkTable->m_bUseObject = TRUE;
    pTlkTable->m_bRemoveActions = 0;
    pTlkTable->ParseStrInternal(sClose);
    CAurGUIStringInternal* pString = m_lblClose.m_cText.m_pString;
    pString->SetString(sClose.CStr());

    StopLoadFromLayout();
    SetActiveControl(&m_lblText, FALSE);
    m_nRight = m_cExtent.m_nLeft + m_cExtent.m_nWidth;
    m_nBottom = m_cExtent.m_nTop + m_cExtent.m_nHeight;
    m_nWidth = m_cExtent.m_nWidth;
    m_oidSpeaker = (unsigned long)-1;
}

// PC 0x0055C450
void CPanelFloatingText::ResizeForCurrentText()
{
    CGuiExtent cTextExtent = m_lblText.m_cExtent;
    CGuiExtent cPanelExtent = m_cExtent;
    int nBorder = m_lblText.m_cBorder.m_cParams.GetBorderDim() * 2 + 10;
    if (m_pManager->AsWarriorsManager()->m_pCombatStyleSelector != NULL && m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->GetVisible())
    {
        CGuiExtent cSelectorExtent = m_pManager->AsWarriorsManager()->m_pCombatStyleSelector->m_cExtent;
        CGuiExtent cNameExtent = *m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->GetStyleNameExtent();
        cPanelExtent.m_nLeft = cSelectorExtent.m_nLeft + cNameExtent.m_nLeft + 5;
        cPanelExtent.m_nWidth = m_nRight - cPanelExtent.m_nLeft;
    }
    else
    {
        cPanelExtent.m_nWidth = m_nWidth;
        cPanelExtent.m_nLeft = m_nRight - m_nWidth;
    }
    cTextExtent.m_nWidth = cPanelExtent.m_nWidth;
    m_lblText.SetExtent(cTextExtent);
    cTextExtent.m_nHeight = m_lblText.m_cText.GetIdealHeight(-1) + nBorder;
    m_lblText.SetExtent(cTextExtent);

    if (m_pManager->AsWarriorsManager()->m_pCurrentSelectedObject != NULL)
    {
        CGuiPanel* pPanel = m_pManager->AsWarriorsManager()->m_pCurrentSelectedObject;
        m_pManager->AsWarriorsManager()->BringPanelToFront(pPanel);
        cPanelExtent.m_nHeight = cTextExtent.m_nHeight + m_pManager->AsWarriorsManager()->m_pCurrentSelectedObject->m_cExtent.m_nHeight;
    }
    else
    {
        cPanelExtent.m_nHeight = cTextExtent.m_nHeight + m_lblIcon.m_cExtent.m_nHeight;
    }
    cPanelExtent.m_nTop = m_nBottom - cPanelExtent.m_nHeight;
    SetExtent(cPanelExtent);

    cTextExtent = m_lblIcon.m_cExtent;
    cTextExtent.m_nLeft = 0;
    cTextExtent.m_nTop = cPanelExtent.m_nHeight - cTextExtent.m_nHeight;
    m_lblIcon.SetExtent(cTextExtent);

    cTextExtent = m_lblClose.m_cExtent;
    cTextExtent.m_nLeft = m_lblIcon.m_cExtent.m_nWidth;
    cTextExtent.m_nTop = cPanelExtent.m_nHeight - cTextExtent.m_nHeight;
    m_lblClose.SetExtent(cTextExtent);
}

// PC 0x0055C660
void CPanelFloatingText::SetText(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender, BOOL bBark)
{
    CExoString sName;
    CExoString sText;
    if (GetVisible())
    {
        CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
        if (pSpeaker && bBark)
        {
            sName = pSpeaker->GetFullName().GetString(0);
            if (!sName.IsEmpty())
            {
                sName = sName + ": ";
            }
        }
        sText = lsText.GetString(nGender);
        if (!sText.IsEmpty())
        {
            sText = sName + sText;
        }

        CGameObject* pListener = g_pAppBase->GetCampaign()->GetGameObject(oidListener);
        CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
        pTlkTable->m_pObject = pListener;
        pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
        pTlkTable->m_bUseObject = TRUE;
        pTlkTable->m_bRemoveActions = TRUE;
        pTlkTable->ParseStrInternal(sText);
        m_lblText.m_cText.m_cParams.SetText(sText);
        ResizeForCurrentText();
    }
    else
    {
        m_lblText.m_cText.m_cParams.SetText("");
    }
    m_oidSpeaker = oidSpeaker;
    m_cEventScheduler.AddEventFade(0.8f, 0.8f, 0.05f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    SetDeleteTimer(0.0f);
}

// PC 0x00563730
CPanelPlayerDeath::CPanelPlayerDeath(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_playerdeath");
    InitControl(m_lblDeath, "LabelDeath", TRUE);
    InitControl(m_lblDead, "Ldead", TRUE);
    InitControl(m_btnLoad, "ButtonLoad", TRUE);
    InitControl(m_btnReload, "ButtonReload", TRUE);
    InitControl(m_btnQuit, "ButtonQuit", TRUE);
    m_btnLoad.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnSelectButton);
    m_btnLoad.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnSelectButton);
    m_btnLoad.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnEnter);
    m_btnReload.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnLoadMR);
    m_btnReload.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnLoadMR);
    m_btnReload.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnEnter);
    m_btnQuit.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnBackButton);
    m_btnQuit.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnBackButton);
    m_btnQuit.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelPlayerDeath::OnEnter);
    pManager->NewPanel(PANEL_HELP_BAR, 0);
    pManager->m_pPanels[PANEL_HELP_BAR]->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
    SetActiveControl(&m_btnReload, FALSE);
    g_pAppBase->GetCampaign()->SetMostRecentSavegame(NULL);
    if (g_pAppBase->GetCampaign()->m_sMostRecentSavePath == "")
    {
        m_btnLoad.AddEventFade(1.0f, 0.4f, -0.1f, 2.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        m_btnReload.AddEventFade(1.0f, 0.4f, -0.1f, 2.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    }
    StopLoadFromLayout();
    if (g_pAppBase->GetCampaign()->m_nDeathHintOverride != -1)
    {
        m_lblDeath.m_cText.m_cParams.SetStrRef(g_pAppBase->GetCampaign()->m_nDeathHintOverride);
    }
    SetVisible(TRUE);
}

// PC 0x00561AC0
void CPanelPlayerDeath::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (Kiosk)
    {
        g_pAppBase->SetRebootInfo(new CRebootInfo(REBOOT_TYPE_RESTART), FALSE);
        return;
    }
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOAD, 0);
    ((CPanelLoad*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOAD))->SetInGame(false);
    ((CPanelLoad*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOAD))->SetBackPanel(PANEL_PLAYER_DEATH);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_PLAYER_DEATH);
    g_pAppBase->GetGuiManager()->SetFade(TRUE, 0.5f, 1.0f, Vector(0.0f, 0.0f, 0.0f));
}

// PC 0x00560BB0
void CPanelPlayerDeath::OnBackButton(CGuiControl* pControl, long nParam)
{
    OnConfirmTitle(pControl, nParam);
}

// PC 0x0055E880
void CPanelPlayerDeath::OnLoadMR(CGuiControl* pControl, long nParam)
{
    CExoString sImage = g_pExoBase->GetExoAliasList()->ResolveFileName("SAVE:", RESTYPE_INVALID, FALSE);
    sImage = sImage + g_pAppBase->GetCampaign()->m_sMostRecentSavePath + "SaveImage.tga";
    int nError = CPanelSave::ValidateFile(sImage, FALSE);
    if (nError == SAVE_ERROR_NONE)
    {
        nError = CCampaign::CopyToInProgress(g_pAppBase->GetCampaign()->m_sMostRecentSavePath, FALSE);
    }
    if (nError == SAVE_ERROR_NONE)
    {
        CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame;
        pRebootInfo->SetSaveName(g_pAppBase->GetCampaign()->m_sMostRecentSavePath);
        pRebootInfo->m_nBuildType = E3;
        pRebootInfo->SetGamepad(g_pAppBase->m_cXbInput.m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState);
        int nLoadMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(1);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
        ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(STRREF_INVALID, TRUE);
        pRebootInfo->SetScreenIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nScreenIndex);
        pRebootInfo->SetMovieIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex);
        pRebootInfo->m_nLoadMovie = nLoadMovie;
        g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
    }
    else
    {
        CPanelLoad::DisplayErrorMessage(nError, g_pAppBase->GetCampaign()->m_sMostRecentSave);
    }
}

// PC 0x0055EB50
void CPanelPlayerDeath::OnConfirmTitle(CGuiControl* pControl, long nParam)
{
    CRebootInfoEndGame* pRebootInfo = new CRebootInfoEndGame;
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(1);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(STRREF_INVALID, TRUE);
    pRebootInfo->m_nScreenIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nScreenIndex;
    pRebootInfo->m_nMovieIndex = ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex;
    g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
}

// Dead code: not in the PC executable
void CPanelPlayerDeath::OnRespawnButton(CGuiControl* pControl, long nParam)
{
    CExoString sSavePath;
    g_pAppBase->GetCampaign()->SaveCombatRetryToDisk(sSavePath);
    CRebootInfoLoadGame* pRebootInfo = new CRebootInfoLoadGame;
    pRebootInfo->SetSaveName(sSavePath);
    pRebootInfo->m_nBuildType = E3;
    pRebootInfo->SetGamepad(g_pAppBase->m_cXbInput.m_cGUIInput.GetActions()[GUIACTION_GAMEPAD].m_nState);
    int nLoadMovie = g_pAppBase->GetCampaign()->GetLoadMovieID();
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_LOADING_SCREEN, 0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetSteps(1);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetCurrentStep(0);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetScreenSet(LOADINGSCREEN_SET_END_GAME);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->UpdateLabel(STRREF_INVALID, TRUE);
    pRebootInfo->SetScreenIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nScreenIndex);
    pRebootInfo->SetMovieIndex(((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->m_nMovieIndex);
    ((CPanelLoadingScreen*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_LOADING_SCREEN))->SetMovieIndex(nLoadMovie, FALSE);
    pRebootInfo->m_nLoadMovie = nLoadMovie;
    g_pAppBase->SetRebootInfo(pRebootInfo, FALSE);
}

// PC 0x00560BC0
void CPanelPlayerDeath::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnLoad)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LOAD);
    }
    else if (pControl == &m_btnReload)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_RELOAD);
    }
    else if (pControl == &m_btnQuit)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_QUIT);
    }
}

// Dead code: not in the PC executable
CPanelCompass::CPanelCompass(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("compass");
    InitControl(m_lblOrientation, "LabelOrientation", TRUE);
    StopLoadFromLayout();
    SetActiveControl(&m_lblOrientation, FALSE);
    m_lblOrientation.m_cText.m_cParams.SetText("");
    m_lblOrientation.m_bVisible = TRUE;
}

// Dead code: not in the PC executable
void CPanelCompass::SetCurrentOrientation(Vector& vDirection)
{
    float fAxisX;
    float fAxisY;
    float fQuarter;

    if (vDirection.m_fX >= 0.0f)
    {
        if (vDirection.m_fY >= 0.0f)
        {
            fAxisX = 0.0f;
            fAxisY = 1.0f;
            fQuarter = 0.0f;
        }
        else
        {
            fAxisX = 1.0f;
            fAxisY = 0.0f;
            fQuarter = 90.0f;
        }
    }
    else if (vDirection.m_fY >= 0.0f)
    {
        fAxisX = -1.0f;
        fAxisY = 0.0f;
        fQuarter = 270.0f;
    }
    else
    {
        fAxisX = 0.0f;
        fAxisY = -1.0f;
        fQuarter = 180.0f;
    }
    float fAngle = (float)acos(fAxisX * vDirection.m_fX + fAxisY * vDirection.m_fY);
    m_sOrientation.Format("%.2f", fAngle * 180.0f / 3.14159f + fQuarter);
    m_lblOrientation.m_cText.m_cParams.SetText(m_sOrientation);
}

// Dead code: not in the PC executable
void CPanelCompass::SetCurrentOrientation(float fOrientation)
{
    m_sOrientation.Format("%.2f", fOrientation);
    m_lblOrientation.m_cText.m_cParams.SetText(m_sOrientation);
}

// Dead code: not in the PC executable
void CPanelCompass::Draw(float fElapsed)
{
    Update();
    CGuiPanel::Draw(fElapsed);
}

// Dead code: not in the PC executable
void CPanelCompass::Update()
{
    static Quaternion qLast(1.0f, 0.0f, 0.0f, 0.0f);

    Quaternion qCamera = g_pAppBase->m_pCampaign->GetCamera()->GetOrientation();
    if (qCamera != qLast)
    {
        SetCurrentOrientation(Yaw(qCamera));
        qLast = qCamera;
    }
}

// PC 0x0055C8D0
CPanelCurrentSelectedObject::CPanelCurrentSelectedObject(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_curselobj");
    InitControl(m_lblName, "LabelCurSelObj", TRUE);
    StopLoadFromLayout();
    {
        CExoString sText("");
        CGuiLabel* pLabel = m_lblName.AsLabel();
        pLabel->m_cText.m_cParams.SetText(sText);
    }
    m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_bFadedOut = FALSE;
}

// PC 0x0055C9E0
void CPanelCurrentSelectedObject::SetCurrentSelectedObject(CGameObject* pObject)
{
    CExoString sName;
    unsigned long oidObject;
    if (pObject)
    {
        sName = pObject->GetFullName().GetString(0);
        oidObject = pObject->GetId().m_nId;
    }
    else
    {
        oidObject = CObjectId::INVALID_ID;
    }
    if (oidObject != m_lblName.GetUserData())
    {
        m_lblName.m_nUserData = oidObject;
        CExoString sOldName = m_lblName.AsLabel()->m_cText.m_cParams.m_sText;
        CGuiLabel* pLabel = m_lblName.AsLabel();
        pLabel->m_cText.m_cParams.SetText(sName);
        BOOL bFadeIn;
        if (sName.GetLength() > 0)
        {
            m_lblName.SetVisible(TRUE);
            float fAlpha = m_lblName.m_cBorder.m_cParams.m_fHilightAlpha;
            float fDuration = (1.0f - fAlpha) * 0.125f;
            m_lblName.AddEventFade(fAlpha, 1.0f, 0.1f, fDuration, 0.0f, GUI_EVENT_TYPE_REPLACE);

            CGuiExtent cExtent = m_cExtent;
            int nBottom = cExtent.GetBottom();
            int nBorder = m_lblName.m_cBorder.m_cParams.GetBorderDim() >> 1;
            cExtent.m_nHeight = m_lblName.m_cText.GetIdealHeight(-1) + nBorder;
            cExtent.m_nTop = nBottom - cExtent.m_nHeight;
            SetExtent(cExtent);
            bFadeIn = TRUE;
        }
        else
        {
            if (sOldName.GetLength() > 0)
            {
                float fAlpha = m_lblName.m_cBorder.m_cParams.m_fHilightAlpha;
                m_lblName.AddEventFade(fAlpha, 0.0f, 0.1f, 0.125f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            }
            bFadeIn = FALSE;
        }
        if (bFadeIn)
        {
            m_cEventScheduler.AddEventFade(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_bFadedOut = FALSE;
        }
        else
        {
            m_cEventScheduler.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_bFadedOut = TRUE;
        }
    }
}

// PC 0x0055CC10
void CPanelCurrentSelectedObject::Pulse()
{
    CExoString sText = m_lblName.AsLabel()->m_cText.m_cParams.m_sText;
    if (sText.GetLength() > 0)
    {
        float fAlpha = m_lblName.m_cBorder.m_cParams.m_fHilightAlpha;
        GuiEventType nType = GUI_EVENT_TYPE_REPLACE;
        if (fAlpha < 1.0f)
        {
            float fDelay = (1.0f - fAlpha) * 0.125f;
            m_lblName.AddEventFade(fAlpha, 1.0f, 0.1f, fDelay, 0.0f, nType);
            nType = GUI_EVENT_TYPE_APPEND;
        }
        m_lblName.AddEventFade(1.0f, 0.7f, 0.1f, 0.125f, 5.0f, nType);
    }
}

// PC 0x0055CD00
void CPanelCurrentSelectedObject::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    m_lblName.SetExtent(CGuiExtent(0, 0, cExtent.m_nWidth, cExtent.m_nHeight));
}

// PC 0x0055EC80
void CPanelCurrentSelectedObject::Draw(float fElapsed)
{
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_FLOATING_TEXT) == NULL)
    {
        CGuiPanel::Draw(fElapsed);
    }
}

// PC 0x0055CD50
CPanelSaveInProgress::CPanelSaveInProgress(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("saveinprog");
    InitControl(m_lblSaveInProgress, "LabelSaveInProgress", TRUE);
    StopLoadFromLayout();
    m_nFrames = 0;
    m_bSaved = false;
    m_fTimeLeft = 3.0f;
}

// PC 0x00561C10
void CPanelSaveInProgress::Draw(float fElapsed)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    CGuiPanel::Draw(fElapsed);
    if (!m_bSaved && m_nFrames > 1)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_IN_GAME_LOOP);
        AurGUIStopLayer();
        pCampaign->Save(m_sSaveName, SAVETYPE_NORMAL);
        AurGUIStartLayer();
        m_bSaved = true;
    }
    if (m_bSaved && m_nFrames > 15 && m_fTimeLeft < 0.0f)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_SAVE_IN_PROGRESS);
    }
    m_nFrames++;
    m_fTimeLeft -= fElapsed;
}

// PC 0x00561CD0
CPanelCharacterRecord::CPanelCharacterRecord(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_cRimLoader(0)
{
    m_nLevelsPending = 0;
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    StartLoadFromLayout("lti_char_record");
    InitControl(m_lblName, "LabelName", TRUE);
    InitControl(m_lblBaseScores, "LabelBaseScores", TRUE);
    InitControl(m_lblBody, "LabelBody", TRUE);
    InitControl(m_lblMind, "LabelMind", TRUE);
    InitControl(m_lblSpirit, "LabelSpirit", TRUE);
    InitControl(m_lblBodyDisplay, "LabelBodyDisplay", TRUE);
    InitControl(m_lblMindDisplay, "LabelMindDisplay", TRUE);
    InitControl(m_lblSpiritDisplay, "LabelSpiritDisplay", TRUE);
    InitControl(m_lblHealth, "LabelHealth", TRUE);
    InitControl(m_lblFocus, "LabelFocus", TRUE);
    InitControl(m_lblChi, "LabelChi", TRUE);
    InitControl(m_lblHealthDisplay, "LabelHealthDisplay", TRUE);
    InitControl(m_lblFocusDisplay, "LabelFocusDisplay", TRUE);
    InitControl(m_lblChiDisplay, "LabelChiDisplay", TRUE);
    InitControl(m_lblLevel, "LabelLevel", TRUE);
    InitControl(m_lblLevelDisplay, "LabelLevelDisplay", TRUE);
    InitControl(m_pbLevel, "LevelProgress", TRUE);
    InitControl(m_lblLevelCurrent, "LabelLevelCurrent", TRUE);
    m_lblLevelCurrent.SetExtent(m_pbLevel.m_cExtent);
    InitControl(m_lblCashSign, "LabelCashSign", TRUE);
    InitControl(m_lblCashDisplay, "LabelCashDisplay", TRUE);
    InitControl(m_lblLegend, "Llegend", TRUE);
    InitControl(m_lblCharacter, "Lcha", TRUE);
    InitControl(m_btnConversation, "ButtonConv", TRUE);
    InitControl(m_btnTechniques, "ButtonTechniques", TRUE);
    InitControl(m_btnStats, "ButtonStats", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    InitControl(m_btnLevelUp, "ButtonLevelUp", TRUE);
    CManagerWarriors* pGuiManager = g_pAppBase->m_pGuiManager;
    if (pGuiManager->IsGameSceneSaved())
    {
        CGuiButton* pButton = m_btnBack.AsButton();
        pButton->m_cText.m_cParams.SetStrRef(STRREF_RECORD_CLOSE);
    }
    m_btnConversation.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnY);
    m_btnConversation.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnY);
    m_btnConversation.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnEnter);
    m_btnConversation.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnExit);
    m_btnTechniques.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnX);
    m_btnTechniques.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnX);
    m_btnTechniques.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnEnter);
    m_btnTechniques.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnExit);
    m_btnStats.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnProgressButton);
    m_btnStats.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnProgressButton);
    m_btnStats.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnEnter);
    m_btnStats.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnExit);
    CPanelInGameLoop* pInGameLoop = m_pManager->AsWarriorsManager()->GetInGameLoopPanel();
    if (pInGameLoop != NULL)
    {
        m_btnBack.AddEvent(GUIEVENT_SELECT, pInGameLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
        m_btnBack.AddEvent(GUIEVENT_ACTIVATE, pInGameLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
        m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnEnter);
        m_btnBack.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnExit);
        AddEvent(GUIEVENT_BACK, pInGameLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
        AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, pInGameLoop, (PFNGUIEVENT)&CPanelInGameLoop::OnBackButton);
    }
    else
    {
        m_btnBack.SetVisible(FALSE);
    }
    m_btnLevelUp.SetVisible(FALSE);
    CPanelHelpBar* pHelpBar = m_pManager->AsWarriorsManager()->GetHelpBar();
    if (pHelpBar != NULL)
    {
        pHelpBar->SetHelpText(STRREF_HELP_RECORD);
    }
    InitControl(m_lblGoodEvilBack, "GoodEvilBack", TRUE);
    InitControl(m_slGoodEvil, "GoodEvil", TRUE);
    m_lblGoodEvilBack.SetVisible(FALSE);
    m_slGoodEvil.SetVisible(FALSE);
    InitControl(m_lblLevelUp, "LabelLevelUp", TRUE);
    m_lblLevelUp.SetVisible(FALSE);
    InitControl(m_lblModelBorder, "LabelModelBorder", TRUE);
    m_lblModelBorder.SetVisible(FALSE);
    if (pPlayer->m_nCombatState == 0 && !pPlayer->m_bPolymorphed &&
        (pPlayer->IsLevelUpPending() || pPlayer->m_nUnspentStylePoints != 0))
    {
        m_btnLevelUp.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnLevelUp);
        m_btnLevelUp.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnLevelUp);
        m_btnLevelUp.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnEnter);
        m_btnLevelUp.AddEvent(GUIEVENT_ACTIVE_OFF, this, (PFNGUIEVENT)&CPanelCharacterRecord::OnExit);
    }
    StopLoadFromLayout();

    {
        CExoString sText;
        m_lblName.m_cText.m_cParams.SetText(pPlayer->GetFullName().GetString(0));
        m_lblBodyDisplay.m_cText.m_cParams.SetText(CExoString(pPlayer->m_nBody < 1 ? 1 : pPlayer->m_nBody));
        m_lblMindDisplay.m_cText.m_cParams.SetText(CExoString(pPlayer->m_nMind < 1 ? 1 : pPlayer->m_nMind));
        m_lblSpiritDisplay.m_cText.m_cParams.SetText(CExoString(pPlayer->m_nSpirit < 1 ? 1 : pPlayer->m_nSpirit));
        int nValue = pPlayer->GetHealth() < 0 ? 0 : pPlayer->GetHealth();
        int nHealthMax = (int)pPlayer->GetHealthBase() < 0 ? 0 : (int)pPlayer->GetHealthBase();
        sText = CExoString(nValue) + "/" + CExoString(nHealthMax);
        m_lblHealthDisplay.m_cText.m_cParams.SetText(sText);
        nValue = (int)pPlayer->m_cFocus.GetStatCur() < 0 ? 0 : (int)pPlayer->m_cFocus.GetStatCur();
        int nFocusMax = (int)pPlayer->m_cFocus.GetStatMax() < 0 ? 0 : (int)pPlayer->m_cFocus.GetStatMax();
        sText = CExoString(nValue) + "/" + CExoString(nFocusMax);
        m_lblFocusDisplay.m_cText.m_cParams.SetText(sText);
        nValue = pPlayer->GetChi() < 0 ? 0 : pPlayer->GetChi();
        int nChiMax = (int)pPlayer->GetChiBase() < 0 ? 0 : (int)pPlayer->GetChiBase();
        sText = CExoString(nValue) + "/" + CExoString(nChiMax);
        m_lblChiDisplay.m_cText.m_cParams.SetText(sText);
        m_lblCashDisplay.m_cText.m_cParams.SetText(CExoString((int)pPlayer->GetMoney()));
        if (Kiosk)
        {
            m_lblLevelDisplay.m_cText.m_cParams.SetText("5");
        }
        else
        {
            m_lblLevelDisplay.m_cText.m_cParams.SetText(CExoString(pPlayer->m_nLevel));
        }

        unsigned long nExperience = pPlayer->m_nExperience;
        int nLevel = pPlayer->m_nLevel - 1;
        unsigned long nNeeded;
        do
        {
            nLevel++;
            nNeeded = g_pRules->GetXpNeededForLevel(nLevel + 1);
        } while (nNeeded < nExperience);
        unsigned long nBase = g_pRules->GetXpNeededForLevel(nLevel);
        int nCurrent = nExperience - nBase;
        int nNext = nNeeded - nBase;
        m_pbLevel.SetMaxValue(nNext);
        m_pbLevel.SetCurValue(nCurrent, 0.0f);

        CExoString sExperience;
        CExoString sFormat;
        sFormat = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_RECORD_EXPERIENCE, TRUE, 0);
        sExperience.Format(sFormat.CStr(), nCurrent, nNext);
        m_lblLevelCurrent.m_cText.m_cParams.SetText(sExperience);
        PositionCurrentLevelLabel();
        PositionNextLevelLabel();
        m_slGoodEvil.SetMaxValue(MODELVIEW_ALIGNMENT_BOTTOM);
        int nAlignment = pPlayer->m_nAlignment;
        m_slGoodEvil.SetCurValue(MODELVIEW_ALIGNMENT_BOTTOM - nAlignment);
    }
    GrabModelView();

    BOOL bTransformed = FALSE;
    int nAppearance;
    if (pPlayer->GetStatus(STATUS_TRANSFORMED) || pPlayer->GetStatus(STATUS_NO_TRANSFORMATION))
    {
        CTransformation* pTransformation = (CTransformation*)pPlayer->m_cTransformations.GetCurrentTransformation();
        if (pTransformation != NULL)
        {
            nAppearance = pTransformation->m_nPreviousAppearance;
            bTransformed = TRUE;
        }
    }
    if (bTransformed)
    {
        AddPlayerModel(nAppearance);
    }
    else
    {
        CExoString sModel = pPlayer->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->m_pModel->m_sName;
        AddPlayerModel(sModel);
    }
    if (m_btnLevelUp.m_bVisible)
    {
        SetActiveControl(&m_btnLevelUp, FALSE);
    }
    else
    {
        SetActiveControl(&m_btnConversation, FALSE);
    }
}

// PC 0x00563100
CPanelCharacterRecord::~CPanelCharacterRecord()
{
    if (m_pManager->AsWarriorsManager()->GetModelViewPanel())
    {
        m_pManager->AsWarriorsManager()->GetModelViewPanel()->RemoveParentPanel(this);
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_MODEL_VIEW);
    }
}

// PC 0x0055ED30
void CPanelCharacterRecord::AddPlayerModel(CExoString sModel)
{
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_MODEL_VIEW) != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelViewPanel()->SetModel(sModel);
    }
}

// PC 0x0055EDC0
void CPanelCharacterRecord::AddPlayerModel(int nAppearance)
{
    CExoString sModel;
    int nSpawnCrust;
    g_pRules->Get2DArrays()->GetAppearanceTable()->GetCExoStringEntry(nAppearance, "MODELA", &sModel);
    g_pRules->Get2DArrays()->GetAppearanceTable()->GetINTEntry(nAppearance, "SpawnCrust", &nSpawnCrust);
    AddPlayerModel(sModel);
}

// Dead code: not in the PC executable
void CPanelCharacterRecord::LoadRoom()
{
}

// PC 0x0055EEF0
void CPanelCharacterRecord::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelView()->SetVisible(TRUE);
        m_pManager->AsWarriorsManager()->GetModelView()->Draw(fElapsed);
        m_pManager->AsWarriorsManager()->GetModelView()->SetVisible(FALSE);
        m_btnLevelUp.Draw(fElapsed);
    }
}

// PC 0x00560C50
void CPanelCharacterRecord::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x0055EF80
void CPanelCharacterRecord::GrabModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelView();
    if (!pModelView)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pModelView = m_pManager->AsWarriorsManager()->GetModelView();
        pModelView->m_bAlignmentRoom = TRUE;
    }
    pModelView->AddParentPanel(this);
}

// PC 0x0055EFE0
void CPanelCharacterRecord::PlaceModelView()
{
    CPanelModelView* pModelView = (CPanelModelView*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_MODEL_VIEW);
    if (pModelView->GetCurrentParent() == this)
    {
        CGuiExtent cExtent = m_lblModelBorder.m_cExtent;
        pModelView->SetExtent(cExtent);
        pModelView->SetBorder(m_lblModelBorder.m_cBorder.m_cParams.m_cFillImage.GetResRefStr());

        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        cExtent = m_lblGoodEvilBack.m_cExtent;
        cExtent.m_nLeft -= pModelView->m_cExtent.m_nLeft;
        cExtent.m_nTop -= pModelView->m_cExtent.m_nTop;
        pModelView->m_lblAlignment.SetExtent(cExtent);
        pModelView->m_lblAlignment.SetVisible(TRUE);

        cExtent = m_slGoodEvil.m_cExtent;
        cExtent.m_nLeft -= pModelView->m_cExtent.m_nLeft;
        cExtent.m_nTop -= pModelView->m_cExtent.m_nTop;
        pModelView->m_slAlignment.SetExtent(cExtent);
        pModelView->m_slAlignment.SetVisible(TRUE);
        pModelView->m_slAlignment.SetMaxValue(MODELVIEW_ALIGNMENT_MAX);
        pModelView->m_slAlignment.SetCurValue(MODELVIEW_ALIGNMENT_BOTTOM - pPlayer->m_nAlignment);

        BOOL bNotInCombat = pPlayer->m_nCombatState == 0;
        BOOL bPending = pPlayer->IsLevelUpPending() || pPlayer->m_nUnspentStylePoints;
        if (bPending & (pPlayer->m_bPolymorphed == FALSE) & bNotInCombat)
        {
            m_btnLevelUp.SetVisible(TRUE);
            cExtent = m_lblLevelUp.m_cExtent;
            cExtent.m_nLeft -= pModelView->m_cExtent.m_nLeft;
            cExtent.m_nTop -= pModelView->m_cExtent.m_nTop;
            pModelView->m_lblLevelUp.SetExtent(cExtent);
            pModelView->m_lblLevelUp.SetVisible(TRUE);
        }
    }
}

// Dead code: not in the PC executable
void CPanelCharacterRecord::OnBlack(CGuiControl* pControl, long nParam)
{
}

// PC 0x0055CE30
void CPanelCharacterRecord::PositionCurrentLevelLabel()
{
    CGuiExtent cExtent = m_lblLevelCurrent.m_cExtent;
    CGuiExtent cProgress = m_pbLevel.m_cExtent;
    cExtent.m_nLeft = cProgress.m_nLeft + 10;
    cExtent.m_nTop = cProgress.m_nTop;
    m_lblLevelCurrent.SetExtent(cExtent);
}

// PC 0x0055CEA0
void CPanelCharacterRecord::PositionNextLevelLabel()
{
    CGuiExtent cExtent = m_lblLevelNext.m_cExtent;
    CGuiExtent cProgress = m_pbLevel.m_cExtent;
    cExtent.m_nLeft = cProgress.m_nLeft + cProgress.m_nWidth - cExtent.m_nWidth - 5;
    cExtent.m_nTop = cProgress.m_nTop;
    m_lblLevelNext.SetExtent(cExtent);
}

// PC 0x00560C70
void CPanelCharacterRecord::OnX(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        ShowInventory();
    }
}

// PC 0x00560CD0
void CPanelCharacterRecord::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BACK);
    }
    else if (pControl == &m_btnConversation)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CONVERSATIONS);
    }
    else if (pControl == &m_btnTechniques)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_TECHNIQUES);
    }
    else if (pControl == &m_btnStats)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_STATS);
    }
    else if (pControl == &m_btnLevelUp)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVEL_UP);
    }
}

// PC 0x00560DC0
void CPanelCharacterRecord::OnExit(CGuiControl* pControl, long nParam)
{
    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_RECORD);
}

// PC 0x0055CF10
void CPanelCharacterRecord::OnProgressButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CHARACTER_PROGRESS, 0);
    }
}

// PC 0x0055CF50
void CPanelCharacterRecord::OnLevelUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CHARACTER_LEVEL_UP, 0);
    }
}

// PC 0x0055CF80
void CPanelCharacterRecord::OnY(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONVERSATION_STATS, 0);
    }
}

// PC 0x00564580
CPanelCharacterLevelUp::CPanelCharacterLevelUp(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("lti_levelup");
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnDownControl);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnUpControl);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnRightControl);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnLeftControl);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAbort);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAbort);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblBody, "LabelBody", TRUE);
    InitControl(m_lblMind, "LabelMind", TRUE);
    InitControl(m_lblSpirit, "LabelSpirit", TRUE);
    InitControl(m_lblBodyDisplay, "LabelBodyDisplay", TRUE);
    InitControl(m_lblMindDisplay, "LabelMindDisplay", TRUE);
    InitControl(m_lblSpiritDisplay, "LabelSpiritDisplay", TRUE);
    InitControl(m_lblHealth, "LabelHealth", TRUE);
    InitControl(m_lblFocus, "LabelFocus", TRUE);
    InitControl(m_lblChi, "LabelChi", TRUE);
    InitControl(m_lblHealthDisplay, "LabelHealthDisplay", TRUE);
    InitControl(m_lblFocusDisplay, "LabelFocusDisplay", TRUE);
    InitControl(m_lblChiDisplay, "LabelChiDisplay", TRUE);
    InitControl(m_lblLevel, "LabelLevel", TRUE);
    InitControl(m_lblLevelDisplay, "LabelLevelDisplay", TRUE);
    InitControl(m_lblPoints, "LabelPoints", TRUE);
    InitControl(m_lblPointsDisplay, "lPointsNum", TRUE);
    InitControl(m_lblHelp, "LabelHelp", TRUE);
    InitControl(m_btnDone, "ButtonDone", TRUE);
    m_btnDone.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnDoneButton);
    m_btnDone.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnDoneButton);
    InitControl(m_btnBalanced, "ButtonBalanced", TRUE);
    m_btnBalanced.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnRecommendedConfirmed);
    m_btnBalanced.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnRecommendedConfirmed);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAbort);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAbort);
    m_lblBodyDisplay.SetHilightOnOver(TRUE);
    m_lblBodyDisplay.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnControlEnter);
    m_lblMindDisplay.SetHilightOnOver(TRUE);
    m_lblMindDisplay.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnControlEnter);
    m_lblSpiritDisplay.SetHilightOnOver(TRUE);
    m_lblSpiritDisplay.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnControlEnter);
    InitControl(m_lblBaseScores, "LabelBaseScores", TRUE);
    InitControl(m_lblBodyL, "LabelBodyL", TRUE);
    InitControl(m_lblBodyR, "LabelBodyR", TRUE);
    InitControl(m_lblMindL, "LabelMindL", TRUE);
    InitControl(m_lblMindR, "LabelMindR", TRUE);
    InitControl(m_lblSpiritL, "LabelSpiritL", TRUE);
    InitControl(m_lblSpiritR, "LabelSpiritR", TRUE);
    InitControl(m_lblBorder, "LBorder", TRUE);
    m_lblBodyL.SetMouseClicks(TRUE);
    m_lblBodyR.SetMouseClicks(TRUE);
    m_lblMindL.SetMouseClicks(TRUE);
    m_lblMindR.SetMouseClicks(TRUE);
    m_lblSpiritL.SetMouseClicks(TRUE);
    m_lblSpiritR.SetMouseClicks(TRUE);
    m_lblBodyL.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnRemovePoint);
    m_lblMindL.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnRemovePoint);
    m_lblSpiritL.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnRemovePoint);
    m_lblBodyR.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAddPoint);
    m_lblMindR.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAddPoint);
    m_lblSpiritR.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAddPoint);
    StopLoadFromLayout();
    m_vAddedColor = m_lblBodyDisplay.m_cText.m_cParams.m_vColor;
    m_btnDone.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnControlEnter);
    m_btnBalanced.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnControlEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnControlEnter);

    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        while (pPlayer->IsLevelUpPending())
        {
            pPlayer->AdvanceLevelIfPossible();
        }
        int nLevel = pPlayer->m_nLevel;
        m_nBody = pPlayer->GetBody();
        m_nMind = pPlayer->GetMind();
        m_nSpirit = pPlayer->GetSpirit();
        m_nHealth = pPlayer->GetHealthBase();
        m_nFocus = (int)pPlayer->m_cFocus.m_fStatMax;
        m_nChi = pPlayer->GetChiBase();
        int nPoints = pPlayer->m_nUnspentStylePoints;
        m_nPointsRemaining = nPoints;
        m_lblBodyDisplay.m_cText.m_cParams.SetText(CExoString(m_nBody));
        m_lblMindDisplay.m_cText.m_cParams.SetText(CExoString(m_nMind));
        m_lblSpiritDisplay.m_cText.m_cParams.SetText(CExoString(m_nSpirit));
        m_lblHealthDisplay.m_cText.m_cParams.SetText(CExoString(m_nHealth));
        m_lblFocusDisplay.m_cText.m_cParams.SetText(CExoString(m_nFocus));
        m_lblChiDisplay.m_cText.m_cParams.SetText(CExoString(m_nChi));
        m_lblLevelDisplay.m_cText.m_cParams.SetText(CExoString(nLevel));
    }
    else
    {
        m_nBody = 0;
        m_nMind = 0;
        m_nSpirit = 0;
        m_nPointsRemaining = 0;
    }
    m_nBodyAdded = 0;
    m_nMindAdded = 0;
    m_nSpiritAdded = 0;
    m_sPoints = g_pAppBase->GetTlkTable()->GetSimpleString(STRREF_LEVELUP_POINTS, TRUE, 0);
    m_lblPointsDisplay.m_cText.m_cParams.SetText(CExoString(m_nPointsRemaining));
    if (m_nPointsRemaining > 0)
    {
        m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha = 0.3f;
    }
    SetActiveControl(&m_lblBodyDisplay, FALSE);
    m_pCurrentControl = &m_lblBodyDisplay;
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelViewPanel();
    if (pModelView == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pModelView = m_pManager->AsWarriorsManager()->GetModelViewPanel();
    }
    pModelView->AddParentPanel(this);
}

// Dead code: not in the PC executable
void CPanelCharacterLevelUp::LoadRoom()
{
}

// Dead code: not in the PC executable
void CPanelCharacterLevelUp::GrabModelView()
{
    CPanelModelView* pModelView = m_pManager->AsWarriorsManager()->GetModelViewPanel();
    if (pModelView == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pModelView = m_pManager->AsWarriorsManager()->GetModelViewPanel();
    }
    pModelView->AddParentPanel(this);
}

// PC 0x0055F190
CPanelCharacterLevelUp::~CPanelCharacterLevelUp()
{
    if (m_pManager->AsWarriorsManager()->GetCombatHealthPanel())
    {
        m_pManager->AsWarriorsManager()->GetCombatHealthPanel()->UpdateStats();
    }
    if (m_pManager->AsWarriorsManager()->m_pPanels[PANEL_MODEL_VIEW] != NULL)
    {
        m_pManager->AsWarriorsManager()->GetModelViewPanel()->RemoveParentPanel(this);
    }
}

// PC 0x0055F4A0
void CPanelCharacterLevelUp::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
    if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_MODEL_VIEW) != NULL)
    {
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_MODEL_VIEW)->SetVisible(TRUE);
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_MODEL_VIEW)->Draw(fElapsed);
        m_pManager->AsWarriorsManager()->GetPanel(PANEL_MODEL_VIEW)->SetVisible(FALSE);
    }
}

// PC 0x00560E10
void CPanelCharacterLevelUp::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x0055F520
void CPanelCharacterLevelUp::OnDownControl(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        CycleHilight(false);
    }
}

// PC 0x0055F5B0
void CPanelCharacterLevelUp::OnUpControl(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        CycleHilight(true);
    }
}

void CPanelCharacterLevelUp::CycleHilight(bool bUp)
{
    if (m_pActiveControl == &m_lblBodyDisplay)
    {
        if (!bUp)
        {
            m_pCurrentControl = &m_lblSpiritDisplay;
        }
        else if (m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha < 1.0f)
        {
            m_pCurrentControl = &m_btnBalanced;
        }
        else
        {
            m_pCurrentControl = &m_btnDone;
        }
    }
    else if (m_pActiveControl == &m_lblMindDisplay)
    {
        if (bUp)
        {
            m_pCurrentControl = &m_lblSpiritDisplay;
        }
        else if (m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha < 1.0f)
        {
            m_pCurrentControl = &m_btnBalanced;
        }
        else
        {
            m_pCurrentControl = &m_btnDone;
        }
    }
    else if (m_pActiveControl == &m_lblSpiritDisplay)
    {
        m_pCurrentControl = bUp ? (CGuiControl*)&m_lblBodyDisplay : (CGuiControl*)&m_lblMindDisplay;
    }
    else if (m_pActiveControl->AsButton())
    {
        m_pCurrentControl = bUp ? (CGuiControl*)&m_lblMindDisplay : (CGuiControl*)&m_lblBodyDisplay;
    }
    SetActiveControl(m_pCurrentControl, FALSE);
}

// PC 0x00563410
void CPanelCharacterLevelUp::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_LEVEL_UP);
        CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer && pPlayer->m_cStyleMapping.m_nCombatStylePoints > 0)
        {
            if (m_pManager->AsWarriorsManager()->m_pPanels[PANEL_IN_GAME_LOOP] == NULL)
            {
                m_pManager->AsWarriorsManager()->NewPanel(PANEL_IN_GAME_LOOP, 0);
            }
            else
            {
                m_pManager->AsWarriorsManager()->m_pPanels[PANEL_IN_GAME_LOOP]->SetVisible(TRUE);
            }
            m_pManager->AsWarriorsManager()->GetInGameLoopPanel()->SetActivePage(PANEL_STYLE);
            if (m_pManager->AsWarriorsManager()->m_pPanels[PANEL_STYLE] != NULL)
            {
                m_pManager->AsWarriorsManager()->GetStylePanel()->ReportStylePoints();
            }
        }
    }
}

// PC 0x00563B40
void CPanelCharacterLevelUp::OnAbort(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pPanel = (CPanelConfirmation*)m_pManager->AsWarriorsManager()->m_pPanels[PANEL_CONFIRMATION];
        pPanel->SetTextLabel(STRREF_LEVELUP_ABORT);
        pPanel->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAbortAccept);
        pPanel->m_btnYes.AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAbortAccept);
        pPanel->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterLevelUp::OnAbortAccept);
    }
}

// PC 0x005634F0
void CPanelCharacterLevelUp::OnAbortAccept(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_LEVEL_UP);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
}

// PC 0x00563520
void CPanelCharacterLevelUp::OnLeftControl(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 && !pControl->AsButton())
    {
        OnRemovePoint(pControl, nParam);
    }
}

// PC 0x00563550
void CPanelCharacterLevelUp::OnRightControl(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 && !pControl->AsButton())
    {
        OnAddPoint(pControl, nParam);
    }
}

// PC 0x00560E30
void CPanelCharacterLevelUp::OnAddPoint(CGuiControl* pControl, long nParam)
{
    if (m_nPointsRemaining > 0)
    {
        AdjustCurrent(1);
        if (m_nPointsRemaining <= 0)
        {
            m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        }
        else
        {
            m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha = 0.3f;
        }
    }
}

// PC 0x00560E70
void CPanelCharacterLevelUp::OnRemovePoint(CGuiControl* pControl, long nParam)
{
    AdjustCurrent(-1);
    m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha = 0.3f;
}

// PC 0x00560E90
void CPanelCharacterLevelUp::OnRecommendedConfirmed(CGuiControl* pControl, long nParam)
{
    DoRecommended();
}

// Dead code: not in the PC executable
void CPanelCharacterLevelUp::OnRecommendPoint(CGuiControl* pControl, long nParam)
{
    if (m_nPointsRemaining > 0 && g_pAppBase->GetCampaign()->GetPlayerCreature())
    {
        m_pCurrentControl = &m_lblBody;
        SetActiveControl(m_pCurrentControl, FALSE);
        OnAddPoint(pControl, nParam);
    }
}

// Dead code: not in the PC executable
void CPanelCharacterLevelUp::OnRecommended(CGuiControl* pControl, long nParam)
{
}

// PC 0x0055F660
void CPanelCharacterLevelUp::DoRecommended()
{
    m_nPointsRemaining += m_nBodyAdded + m_nMindAdded + m_nSpiritAdded;
    int nBody = m_nBody;
    int nMind = m_nMind;
    int nSpirit = m_nSpirit;
    m_nBodyAdded = 0;
    m_nMindAdded = 0;
    m_nSpiritAdded = 0;
    while (m_nPointsRemaining > 0)
    {
        int nChange;
        if (nBody <= nMind && nBody <= nSpirit)
        {
            nChange = min(nMind, nSpirit) - nBody;
            nChange = max(1, nChange);
            nChange = min(nChange, m_nPointsRemaining);
            m_nBodyAdded += nChange;
            nBody += nChange;
        }
        else if (nMind <= nBody && nMind <= nSpirit)
        {
            nChange = min(nBody, nSpirit) - nMind;
            nChange = max(1, nChange);
            nChange = min(nChange, m_nPointsRemaining);
            m_nMindAdded += nChange;
            nMind += nChange;
        }
        else
        {
            nChange = nSpirit - nMind;
            nChange = max(1, nChange);
            nChange = min(nChange, m_nPointsRemaining);
            m_nSpiritAdded += nChange;
            nSpirit += nChange;
        }
        m_nPointsRemaining -= nChange;
    }
    SetupBodyDisplay();
    SetupMindDisplay();
    SetupSpiritDisplay();
    m_lblPointsDisplay.m_cText.m_cParams.SetText(CExoString(m_nPointsRemaining));
    m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
}

// PC 0x00563BC0
void CPanelCharacterLevelUp::OnDoneButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        if (m_nPointsRemaining > 0)
        {
            g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
            CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->m_pPanels[PANEL_CONFIRMATION];
            pPanel->SetTextLabel(STRREF_LEVELUP_POINTS_LEFT);
            pPanel->HideCancelButton(TRUE);
        }
        else
        {
            AcceptChanges(pControl, nParam);
        }
    }
}

// PC 0x005635A0
void CPanelCharacterLevelUp::AcceptChanges(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    ApplyAdvancement();
    OnBackButton(pControl, nParam);
    if (g_pAppBase->GetGuiManager()->m_pPanels[PANEL_PLAYER_STATUS])
    {
        ((CPanelPlayerStatus*)g_pAppBase->GetGuiManager()->m_pPanels[PANEL_PLAYER_STATUS])->RemoveStatus(PLAYER_STATUS_LEVEL_UP);
    }
}

// PC 0x0055F7D0
void CPanelCharacterLevelUp::AdjustCurrent(int nChange)
{
    if (m_pCurrentControl == &m_lblBodyDisplay)
    {
        m_nBodyAdded += nChange;
        if (m_nBodyAdded < 0)
        {
            m_nBodyAdded = 0;
        }
        else
        {
            m_nPointsRemaining -= nChange;
            SetupBodyDisplay();
        }
    }
    if (m_pCurrentControl == &m_lblMindDisplay)
    {
        m_nMindAdded += nChange;
        if (m_nMindAdded < 0)
        {
            m_nMindAdded = 0;
        }
        else
        {
            m_nPointsRemaining -= nChange;
            SetupMindDisplay();
        }
    }
    if (m_pCurrentControl == &m_lblSpiritDisplay)
    {
        m_nSpiritAdded += nChange;
        if (m_nSpiritAdded < 0)
        {
            m_nSpiritAdded = 0;
        }
        else
        {
            m_nPointsRemaining -= nChange;
            SetupSpiritDisplay();
        }
    }
    m_lblPointsDisplay.m_cText.m_cParams.SetText(CExoString(m_nPointsRemaining));
}

// PC 0x0055F8C0
void CPanelCharacterLevelUp::PlaceModelView()
{
    CPanelModelView* pModelView = (CPanelModelView*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_MODEL_VIEW);
    if (pModelView->GetCurrentParent() == this)
    {
        CGuiExtent cExtent = m_lblBorder.m_cExtent;
        pModelView->SetExtent(cExtent);
        pModelView->SetBorder(m_lblBorder.m_cBorder.m_cParams.m_cFillImage.GetResRefStr());
        pModelView->m_lblAlignment.m_bVisible = FALSE;
        pModelView->m_slAlignment.m_bVisible = FALSE;
        pModelView->m_lblLevelUp.m_bVisible = FALSE;
    }
}

// PC 0x00560EA0
void CPanelCharacterLevelUp::OnControlEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_lblBodyDisplay)
    {
        m_lblHelp.m_cText.m_cParams.SetStrRef(STRREF_LEVELUP_BODY);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVELUP_STAT);
    }
    else if (pControl == &m_lblMindDisplay)
    {
        m_lblHelp.m_cText.m_cParams.SetStrRef(STRREF_LEVELUP_MIND);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVELUP_STAT);
    }
    else if (pControl == &m_lblSpiritDisplay)
    {
        m_lblHelp.m_cText.m_cParams.SetStrRef(STRREF_LEVELUP_SPIRIT);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVELUP_STAT);
    }
    else if (pControl == &m_btnDone)
    {
        m_lblHelp.m_cText.m_cParams.SetStrRef(STRREF_LEVELUP_DONE);
        if (m_btnDone.m_cBorder.m_cParams.m_fHilightAlpha < 1.0f)
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVELUP_POINTS);
        }
        else
        {
            m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVELUP_DONE);
        }
    }
    else if (pControl == &m_btnBalanced)
    {
        m_lblHelp.m_cText.m_cParams.SetStrRef(STRREF_LEVELUP_BALANCED);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVELUP_BALANCED);
    }
    else if (pControl == &m_btnCancel)
    {
        m_lblHelp.m_cText.m_cParams.SetStrRef(STRREF_LEVELUP_CANCEL);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_LEVELUP_CANCEL);
    }
    m_pCurrentControl = pControl;
    SetupBodyDisplay();
    SetupMindDisplay();
    SetupSpiritDisplay();
}

// PC 0x0055CFB0
void CPanelCharacterLevelUp::SetupBodyDisplay()
{
    if (m_nBodyAdded > 0)
    {
        m_lblBodyDisplay.m_cText.m_cParams.SetColor(m_vAddedColor);
        m_lblHealthDisplay.m_cText.m_cParams.SetColor(m_vAddedColor);
    }
    else
    {
        m_lblBodyDisplay.m_cText.m_cParams.SetColor(vWhite);
        m_lblHealthDisplay.m_cText.m_cParams.SetColor(vWhite);
    }
    m_lblBodyDisplay.m_cText.m_cParams.SetText(CExoString(m_nBody + m_nBodyAdded));
    int nTotal = m_nHealth;
    nTotal -= (int)(m_nBodyAdded * -LEVELUP_STAT_PER_POINT);
    m_lblHealthDisplay.m_cText.m_cParams.SetText(CExoString(nTotal));

    BOOL bCanRemove = FALSE;
    BOOL bCanAdd = FALSE;
    if (m_pActiveControl == &m_lblBodyDisplay)
    {
        m_lblBodyDisplay.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        bCanAdd = m_nPointsRemaining > 0;
        bCanRemove = m_nBodyAdded > 0;
    }
    else
    {
        m_lblBodyDisplay.m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
    }
    m_lblBodyL.SetVisible(bCanRemove);
    m_lblBodyR.SetVisible(bCanAdd);
}

// PC 0x0055D110
void CPanelCharacterLevelUp::SetupMindDisplay()
{
    if (m_nMindAdded > 0)
    {
        m_lblMindDisplay.m_cText.m_cParams.SetColor(m_vAddedColor);
        m_lblFocusDisplay.m_cText.m_cParams.SetColor(m_vAddedColor);
    }
    else
    {
        m_lblMindDisplay.m_cText.m_cParams.SetColor(vWhite);
        m_lblFocusDisplay.m_cText.m_cParams.SetColor(vWhite);
    }
    m_lblMindDisplay.m_cText.m_cParams.SetText(CExoString(m_nMind + m_nMindAdded));
    int nTotal = m_nFocus;
    nTotal -= (int)(m_nMindAdded * -LEVELUP_STAT_PER_POINT);
    m_lblFocusDisplay.m_cText.m_cParams.SetText(CExoString(nTotal));

    BOOL bCanRemove = FALSE;
    BOOL bCanAdd = FALSE;
    if (m_pActiveControl == &m_lblMindDisplay)
    {
        m_lblMindDisplay.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        bCanAdd = m_nPointsRemaining > 0;
        bCanRemove = m_nMindAdded > 0;
    }
    else
    {
        m_lblMindDisplay.m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
    }
    m_lblMindL.SetVisible(bCanRemove);
    m_lblMindR.SetVisible(bCanAdd);
}

// PC 0x0055D270
void CPanelCharacterLevelUp::SetupSpiritDisplay()
{
    if (m_nSpiritAdded > 0)
    {
        m_lblSpiritDisplay.m_cText.m_cParams.SetColor(m_vAddedColor);
        m_lblChiDisplay.m_cText.m_cParams.SetColor(m_vAddedColor);
    }
    else
    {
        m_lblSpiritDisplay.m_cText.m_cParams.SetColor(vWhite);
        m_lblChiDisplay.m_cText.m_cParams.SetColor(vWhite);
    }
    m_lblSpiritDisplay.m_cText.m_cParams.SetText(CExoString(m_nSpirit + m_nSpiritAdded));
    int nTotal = m_nChi;
    nTotal -= (int)(m_nSpiritAdded * -LEVELUP_STAT_PER_POINT);
    m_lblChiDisplay.m_cText.m_cParams.SetText(CExoString(nTotal));

    BOOL bCanRemove = FALSE;
    BOOL bCanAdd = FALSE;
    if (m_pActiveControl == &m_lblSpiritDisplay)
    {
        m_lblSpiritDisplay.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        bCanAdd = m_nPointsRemaining > 0;
        bCanRemove = m_nSpiritAdded > 0;
    }
    else
    {
        m_lblSpiritDisplay.m_cBorder.m_cParams.m_fHilightAlpha = 0.0f;
    }
    m_lblSpiritL.SetVisible(bCanRemove);
    m_lblSpiritR.SetVisible(bCanAdd);
}

// PC 0x0055D3D0
void CPanelCharacterLevelUp::ApplyAdvancement()
{
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (pPlayer)
    {
        pPlayer->m_nBody = m_nBody + m_nBodyAdded;
        pPlayer->m_nMind = m_nMind + m_nMindAdded;
        pPlayer->m_nSpirit = m_nSpirit + m_nSpiritAdded;
        pPlayer->SetHealthBase(m_nHealth - (int)(m_nBodyAdded * -LEVELUP_STAT_PER_POINT));
        pPlayer->SetChiBase(m_nChi - (int)(m_nSpiritAdded * -LEVELUP_STAT_PER_POINT));
        unsigned long nHealth = pPlayer->GetHealthBase();
        pPlayer->SetHealth((float)nHealth, FALSE);
        unsigned long nChi = pPlayer->GetChiBase();
        pPlayer->SetChi((float)nChi, FALSE);
        pPlayer->m_cFocus.SetStat(pPlayer->m_cFocus.m_fStatMax + m_nMindAdded * LEVELUP_STAT_PER_POINT, TRUE);
        pPlayer->m_cFocus.SetStatCur(pPlayer->m_cFocus.m_fStatMax);
        pPlayer->m_nUnspentStylePoints = m_nPointsRemaining;
    }
}

// PC 0x00563C30
CPanelCharacterProgress::CPanelCharacterProgress(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CExoArrayList<CGuiControl*> lItems;
    CGuiExtent cExtent;
    CExoString sValue;
    STR_RES strText;

    StartLoadFromLayout("lti_char_prog");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblLegend, "LabelLegend", TRUE);
    InitControl(m_lbMain, "ListBoxMain", TRUE);
    InitControl(m_btnBack, "ButtonBack", TRUE);
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnBackButton);
    m_btnBack.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnEnter);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnBackButton);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnBackButton);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnDown);
    AddEvent(GUIEVENT_PAGE_UP, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnPageUp);
    AddEvent(GUIEVENT_PAGE_DOWN, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnPageDown);
    m_lbMain.HandleInputEvent(GUIACTION_WHEEL_UP, -4);
    m_lbMain.HandleInputEvent(GUIACTION_WHEEL_DOWN, 4);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnDown);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelCharacterProgress::OnUp);
    StopLoadFromLayout();

    cExtent = m_lbMain.m_cItemExtent;
    CGuiButton* pProto = (CGuiButton*)m_lbMain.m_pProtoItem;
    CPlayerCreature* pPlayer = g_pAppBase->m_pCampaign->GetPlayerCreature();
    if (pPlayer != NULL)
    {
        CGuiButton* pButton = new CGuiButton;
        pButton->Initialize(cExtent, pProto);
        sValue.Format("%d", pPlayer->m_cPlayerStats.m_nKills);
        g_pExoBase->GetTlkTable()->SetCustomToken(0, sValue);
        g_pExoBase->GetTlkTable()->Fetch(STRREF_PROGRESS_KILLS, strText, 0, FALSE, TRUE);
        CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
        pTlkTable->m_pObject = NULL;
        pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
        pTlkTable->m_bUseObject = TRUE;
        pTlkTable->m_bRemoveActions = 0;
        pTlkTable->ParseStrInternal(strText.m_sString);
        pButton->m_cText.m_cParams.SetText(strText.m_sString);
        cExtent.m_nHeight = PROGRESS_ROW_HEIGHT;
        pButton->SetExtent(cExtent);
        lItems.Add(pButton);

        for (int nEntry = 0; nEntry < pPlayer->m_cPlayerStats.GetNumStatEntries(); nEntry++)
        {
            CGuiButton* pButton = new CGuiButton;
            pButton->Initialize(cExtent, pProto);
            sValue.Format("%d", pPlayer->m_cPlayerStats.m_lStatEntries[nEntry]->m_nValue);
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sValue);
            g_pExoBase->GetTlkTable()->Fetch(pPlayer->m_cPlayerStats.m_lStatEntries[nEntry]->m_nRef, strText, 0, FALSE, TRUE);
            CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
            pTlkTable->m_pObject = NULL;
            pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
            pTlkTable->m_bUseObject = TRUE;
            pTlkTable->m_bRemoveActions = 0;
            pTlkTable->ParseStrInternal(strText.m_sString);
            pButton->m_cText.m_cParams.SetText(strText.m_sString);
            cExtent.m_nHeight = PROGRESS_ROW_HEIGHT;
            pButton->SetExtent(cExtent);
            lItems.Add(pButton);
        }

        for (int nType = -1; nType < g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES)->GetNumRows(); nType++)
        {
            CStyleDescriptor* pStyle = pPlayer->GetMostPopularStyleDescriptor(nType);
            if (pStyle == NULL)
            {
                continue;
            }
            int nTypeStrRef;
            if (nType == -1)
            {
                nTypeStrRef = STRREF_PROGRESS_FAVORITE_STYLE;
            }
            else
            {
                int nNameStrRef;
                BOOL bFound = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLETYPES)->GetINTEntry(nType, STYLETYPES_COLUMN_FAVORITETEXT, &nNameStrRef);
                nTypeStrRef = nNameStrRef;
                if (!bFound)
                {
                    continue;
                }
            }

            CGuiButton* pButton = new CGuiButton;
            pButton->Initialize(cExtent, pProto);
            g_pExoBase->GetTlkTable()->Fetch(nTypeStrRef, strText, 0, FALSE, TRUE);
            CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
            pTlkTable->m_pObject = NULL;
            pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
            pTlkTable->m_bUseObject = TRUE;
            pTlkTable->m_bRemoveActions = 0;
            pTlkTable->ParseStrInternal(strText.m_sString);
            sValue = strText.m_sString;
            pButton->m_cText.m_cParams.SetText(sValue);
            cExtent.m_nHeight = PROGRESS_ROW_HEIGHT;
            pButton->SetExtent(cExtent);
            lItems.Add(pButton);

            CGuiButton* pStyleButton = new CGuiButton;
            pStyleButton->Initialize(cExtent, pProto);
            CGuiTextParams& cText = pStyleButton->m_cText.m_cParams;
            STRREF nStyleStrRef = pStyle->m_nNameStrRef;
            cText.SetStrRef(nStyleStrRef);
            cText.SetColor(vYellow);
            cText.SetAlignment(CGuiTextParams::ALIGNMENT_CENTER);
            cExtent.m_nHeight = PROGRESS_ROW_HEIGHT;
            pStyleButton->SetExtent(cExtent);
            lItems.Add(pStyleButton);
        }
    }

    SetActiveControl(&m_btnBack, FALSE);
    m_lbMain.AddControls(lItems, TRUE, FALSE, FALSE, TRUE);
    m_lbMain.SetAutoScroll(0.25f, 0.25f);
}

//
//
// PC 0x0055D540
void CPanelCharacterProgress::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbMain.HandleInputEvent(GUIEVENT_SCROLL_UP, nParam);
    }
}

// PC 0x0055D570
void CPanelCharacterProgress::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbMain.HandleInputEvent(GUIEVENT_SCROLL_DOWN, nParam);
    }
}

// PC 0x0055D5A0
void CPanelCharacterProgress::OnPageUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbMain.HandleInputEvent(GUIEVENT_PAGE_UP, nParam);
    }
}

// PC 0x0055D5D0
void CPanelCharacterProgress::OnPageDown(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == 3)
    {
        m_lbMain.HandleInputEvent(GUIEVENT_PAGE_DOWN, nParam);
    }
}

void CPanelCharacterRecord::ShowInventory()
{
    m_pManager->AsWarriorsManager()->NewPanel(PANEL_INVENTORY, 0);
    ((CPanelInventory*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_INVENTORY))->AddFilter(CPanelInventory::FILTER_TECHNIQUES);
    ((CPanelInventory*)m_pManager->AsWarriorsManager()->GetPanel(PANEL_INVENTORY))->AddFilter(CPanelInventory::FILTER_FLYER);
}

// PC 0x00563600
void CPanelCharacterProgress::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CHARACTER_PROGRESS);
    }
}

// PC 0x00560FC0
void CPanelCharacterProgress::OnEnter(CGuiControl* pControl, long nParam)
{
    if (pControl == &m_btnBack)
    {
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_PROGRESS);
    }
}

// PC 0x0055D600
CPanelStyleTraining::CPanelStyleTraining(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("styletrain");
    InitControl(m_lblText, "LabelText", TRUE);
    StopLoadFromLayout();
}

void CPanelStyleTraining::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

// PC 0x00560FF0
CPanelStyleTrainingPopup::CPanelStyleTrainingPopup(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CExoArrayList<CGuiControl*> lOptions;
    CGuiExtent cExtent;

    StartLoadFromLayout("styletrainop");
    InitControl(m_lblReturn, "LabelReturn", TRUE);
    InitControl(m_lbOptions, "ListBoxOptions", TRUE);
    StopLoadFromLayout();

    cExtent = m_lbOptions.m_cItemExtent;
    cExtent.m_nHeight = 25;
    CGuiButton* pProto = (CGuiButton*)m_lbOptions.m_pProtoItem;
    CGuiButton* pButton;
    lOptions.SetSize(NUM_STYLE_TRAINING_OPTIONS);
    pButton = new CGuiButton;
    pButton->Initialize(cExtent, pProto);
    pButton->m_cText.m_cParams.SetStrRef(STRREF_STYLE_TRAINING_OPTION);
    pButton->SetExtent(cExtent);
    lOptions[0] = pButton;
    pButton = new CGuiButton;
    pButton->Initialize(cExtent, pProto);
    pButton->m_cText.m_cParams.SetStrRef(STRREF_STYLE_TRAINING_OPTION + 1);
    pButton->SetExtent(cExtent);
    lOptions[1] = pButton;
    pButton = new CGuiButton;
    pButton->Initialize(cExtent, pProto);
    pButton->m_cText.m_cParams.SetStrRef(STRREF_STYLE_TRAINING_OPTION + 2);
    pButton->SetExtent(cExtent);
    lOptions[2] = pButton;
    m_lbOptions.AddControls(lOptions, TRUE, FALSE, FALSE, TRUE);
    m_lbOptions.SetSelectedControl(0, FALSE);
    SetActiveControl(&m_lbOptions, FALSE);
}

void CPanelStyleTrainingPopup::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

// PC 0x0055F9A0
CPanelPaused::CPanelPaused(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    StartLoadFromLayout("paused");
    InitControl(m_lblPaused, "Label1", TRUE);
    StopLoadFromLayout();
    m_bWantsInput = FALSE;
    m_fAlpha = 0.0f;
    m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.02f, 0.75f, 0.0f, GUI_EVENT_TYPE_APPEND);
    ResizeHorizontally();
}

// PC 0x0055D6C0
void CPanelPaused::ResizeHorizontally()
{
    CGuiExtent cExtent = m_cExtent;
    cExtent.m_nWidth = m_lblPaused.m_cText.GetIdealWidth(1) + 50;
    cExtent.m_nHeight = m_lblPaused.m_cText.GetIdealHeight(-1) + 14;
    cExtent.m_nLeft = (640 - cExtent.m_nWidth) / 2;
    SetExtent(cExtent);

    CGuiExtent cLabelExtent = m_lblPaused.m_cExtent;
    cLabelExtent.m_nLeft = 0;
    cLabelExtent.m_nTop = 0;
    cLabelExtent.m_nWidth = cExtent.m_nWidth;
    cLabelExtent.m_nHeight = cExtent.m_nHeight;
    m_lblPaused.SetExtent(cLabelExtent);
}

void CPanelPaused::Draw(float fElapsed)
{
    CGuiPanel::Draw(fElapsed);
}

void CPanelPaused::ShowController()
{
}

// PC 0x0055D780
CManagerWarriors::CManagerWarriors() : m_cHiddenInGameGUIs()
{
    m_nScreenWidth = 640;
    m_nScreenHeight = 480;
    m_pFade = NULL;
    m_pKeyBoard = NULL;
    m_pCurrentSelectedObject = NULL;
    m_pDebugPanel = NULL;
    m_pCurrentSelectedHenchman = NULL;
    m_pChapterScreen = NULL;
    m_pStyleChoices = NULL;
    m_pCombatStyleSelector = NULL;
    m_pMGMultiplayer = NULL;
    m_pMGInGameStats = NULL;
    m_pStyleLevelUp = NULL;
    m_pScoreBoard = NULL;
    m_pMessage = NULL;
    m_bGameSceneSaved = FALSE;
    m_pPanels = new CGuiPanel*[NUM_PANEL_TYPES];
    memset(m_pPanels, 0, sizeof(CGuiPanel*) * NUM_PANEL_TYPES);
    m_pInputTypeManager = NULL;
    m_pSavedRoom = NULL;
}

// PC 0x0055FBA0
CManagerWarriors::~CManagerWarriors()
{
    delete m_pFade;
    m_pFade = NULL;
    delete m_pKeyBoard;
    m_pKeyBoard = NULL;
    delete m_pCurrentSelectedObject;
    m_pCurrentSelectedObject = NULL;
    delete m_pCurrentSelectedHenchman;
    m_pCurrentSelectedHenchman = NULL;
    delete m_pDebugPanel;
    m_pDebugPanel = NULL;
    delete m_pChapterScreen;
    m_pChapterScreen = NULL;
    delete m_pStyleChoices;
    m_pStyleChoices = NULL;
    delete m_pCombatStyleSelector;
    m_pCombatStyleSelector = NULL;
    delete m_pMGMultiplayer;
    m_pMGMultiplayer = NULL;
    delete m_pMGInGameStats;
    m_pMGInGameStats = NULL;

    for (int nPanel = 0; nPanel < NUM_PANEL_TYPES; nPanel++)
    {
        delete m_pPanels[nPanel];
    }
    delete[] m_pPanels;
    m_pPanels = NULL;

    delete m_pInputTypeManager;
    m_pInputTypeManager = NULL;
    delete m_pSavedRoom;
    m_pSavedRoom = NULL;

    if (g_pExoResMan->Exists("SAVEIMAGE", RESTYPE_TGA, (unsigned long*)NULL))
    {
        g_pExoResMan->RemoveResourceDirectory("SCRATCH:");
    }
}

// PC 0x0055FD60
void CManagerWarriors::ClearPanelsTransition()
{
    int nPanel = 0;

    if (m_pKeyBoard)
    {
        delete m_pKeyBoard;
        m_pKeyBoard = NULL;
    }
    if (m_pCurrentSelectedObject)
    {
        delete m_pCurrentSelectedObject;
        m_pCurrentSelectedObject = NULL;
    }
    if (m_pStyleChoices)
    {
        delete m_pStyleChoices;
        m_pStyleChoices = NULL;
    }
    if (m_pCombatStyleSelector)
    {
        delete m_pCombatStyleSelector;
        m_pCombatStyleSelector = NULL;
    }
    if (m_pStyleLevelUp)
    {
        delete m_pStyleLevelUp;
        m_pStyleLevelUp = NULL;
    }
    if (m_pScoreBoard)
    {
        delete m_pScoreBoard;
        m_pScoreBoard = NULL;
    }
    if (m_pDebugPanel)
    {
        delete m_pDebugPanel;
        m_pDebugPanel = NULL;
    }
    if (m_pMessage)
    {
        delete m_pMessage;
        m_pMessage = NULL;
    }
    if (m_pMGMultiplayer)
    {
        delete m_pMGMultiplayer;
        m_pMGMultiplayer = NULL;
    }
    if (m_pMGInGameStats)
    {
        delete m_pMGInGameStats;
        m_pMGInGameStats = NULL;
    }

    while (nPanel < m_lPanels.num)
    {
        CGuiPanel* pPanel = m_lPanels[nPanel];
        ePanelTypes nType = g_pAppBase->GetGuiManager()->GetPanelType(pPanel);
        if (nType != PANEL_LOADING_SCREEN && nType != 16 && nType != PANEL_NONE)
        {
            RemovePanel(pPanel);
            DeletePanel(pPanel);
            delete pPanel;
        }
        else
        {
            nPanel++;
        }
    }
}

ePanelTypes CManagerWarriors::GetPanelType(CGuiPanel* pPanel)
{
    if (pPanel == NULL)
    {
        return PANEL_NONE;
    }
    int nType = PANEL_NONE;
    for (int nPanel = 1; nPanel != NUM_PANEL_TYPES; nPanel++)
    {
        if (m_pPanels[nPanel] == pPanel)
        {
            nType = nPanel;
            break;
        }
    }
    return (ePanelTypes)nType;
}

// PC 0x0055D840
void CManagerWarriors::SetFade(BOOL bFadeIn, float fFadeStart, float fFadeLength, Vector vColor)
{
    if (m_pFade == NULL)
    {
        m_pFade = new CGuiFade(this);
        AddPanel(m_pFade, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        if (m_pInputTypeManager == NULL)
        {
            m_pInputTypeManager = new CInputTypeManager(INPUT_TYPE_GUI);
        }
    }
    m_pFade->SetFade(bFadeIn, fFadeStart, fFadeLength, vColor);
}

// Dead code: not in the PC executable
void CManagerWarriors::FadeCycle(float fFadeStart, float fFadeLength, Vector vColor)
{
    if (m_pFade == NULL)
    {
        m_pFade = new CGuiFade(this);
        AddPanel(m_pFade, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    m_pFade->FadeOutAndIn(fFadeStart, fFadeLength, vColor);
}

// Dead code: not in the PC executable
void CManagerWarriors::ResetFade()
{
    if (m_pFade)
    {
        m_pFade->ResetFade();
    }
}

// PC 0x0055D920
BOOL CManagerWarriors::IsFadeDone()
{
    if (m_pFade)
    {
        return m_pFade->IsFadeDone();
    }
    return TRUE;
}

// PC 0x0055FEB0
void CManagerWarriors::EndFade()
{
    if (m_pFade)
    {
        m_pFade->SetToBeDeleted(FALSE);
        m_pFade = NULL;
        delete m_pInputTypeManager;
        m_pInputTypeManager = NULL;
        g_pAppBase->ResetIdleTime();
    }
}

//
// PC 0x0055FF10
void CManagerWarriors::ShowChapterScreen(STRREF nTitle, STRREF nText, const CExoString& sSound, float fScrollSpeed, BOOL bSkippable, CResRef cBackground, BOOL bOverrideTitleColor, const Vector& vTitleColor, BOOL bOverrideTextColor, const Vector& vTextColor, BOOL bOverrideGUI, CResRef cGui)
{
    if (m_pChapterScreen == NULL)
    {
        m_pChapterScreen = new CGuiChapterScreen(this, cGui);
        AddPanel(m_pChapterScreen, GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pChapterScreen->SetWantsInput(TRUE);
        ((CGuiChapterScreen*)m_pChapterScreen)->Display(nTitle, nText, sSound, fScrollSpeed, bSkippable, cBackground, bOverrideTitleColor, vTitleColor, bOverrideTextColor, vTextColor, bOverrideGUI);
    }
    else
    {
        CChapterInfo* pInfo = new CChapterInfo;
        pInfo->m_nTitle = nTitle;
        pInfo->m_nText = nText;
        pInfo->m_sSound = sSound;
        pInfo->m_fScrollSpeed = fScrollSpeed;
        pInfo->m_bSkippable = bSkippable;
        pInfo->m_cBackground = cBackground;
        pInfo->m_bOverrideTitleColor = bOverrideTitleColor;
        pInfo->m_vTitleColor = vTitleColor;
        pInfo->m_bOverrideTextColor = bOverrideTextColor;
        pInfo->m_vTextColor = vTextColor;
        pInfo->m_bCenter = bOverrideGUI;
        ((CGuiChapterScreen*)m_pChapterScreen)->m_lChapters.AddTail(pInfo);
    }
}

// PC 0x00567960
void CManagerWarriors::ShowWorldMap(CExoString sArea)
{
    if (!g_pAppBase->IsPlayerInCombatState())
    {
        NewPanel(PANEL_IN_GAME_LOOP, 0);
        if (m_pPanels[PANEL_IN_GAME_LOOP])
        {
            ((CPanelInGameLoop*)m_pPanels[PANEL_IN_GAME_LOOP])->SetActivePage(PANEL_WORLD_MAP);
            ((CPanelInGameLoop*)m_pPanels[PANEL_IN_GAME_LOOP])->SetWorldMapArea(sArea);
        }
    }
}

void CManagerWarriors::ClearSelfDestroyingPanels()
{
}

// PC 0x0055D9A0
void CManagerWarriors::InputEventPassThrough(int nEvent, int nParam)
{
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    if (pCampaign && pCampaign->m_nHexGridSize > 0)
    {
        if ((nEvent == GUIEVENT_X && nParam > 0) || (nEvent == GUIACTION_MOUSE_LEFT && nParam > 0) || (nEvent == GUIACTION_MOUSE_RIGHT && nParam > 0))
        {
            pCampaign->RunRegisteredScript();
        }
    }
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x005653B0
void CManagerWarriors::NewPanel(ePanelTypes nPanel, unsigned long nParam)
{
    if (m_pPanels[nPanel] != NULL)
    {
        m_pPanels[nPanel]->SetDeleteTimer(0.0f);
        return;
    }

    unsigned int nTutorial = 0;
    BOOL bFlag;
    BOOL bStopsDrawing;
    CPlayerCreature* pPlayer;
    CGuiPanel* pPaused;
    switch (nPanel)
    {
    case PANEL_MENU:
        CGuiManager::m_MouseInfo.ShowMouseCursor();
        bFlag = nParam != 0;
        m_pPanels[PANEL_MENU] = new CPanelMenu(this, bFlag);
        AddPanel(m_pPanels[PANEL_MENU], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_MENU]->SetWantsInput(TRUE);
        m_pPanels[PANEL_MENU]->m_bDrawControls = FALSE;
        break;
    case PANEL_LOAD:
        m_pPanels[PANEL_LOAD] = new CPanelLoad(this);
        AddPanel(m_pPanels[PANEL_LOAD], 0, TRUE);
        m_pPanels[PANEL_LOAD]->SetWantsInput(TRUE);
        break;
    case PANEL_SAVE:
        m_pPanels[PANEL_SAVE] = new CPanelSave(this);
        AddPanel(m_pPanels[PANEL_SAVE], 0, TRUE);
        break;
    case PANEL_OPTIONS:
        m_pPanels[PANEL_OPTIONS] = new CPanelOptions(this);
        AddPanel(m_pPanels[PANEL_OPTIONS], 0, TRUE);
        pPaused = m_pPanels[PANEL_PAUSED];
        if (pPaused != NULL)
        {
            pPaused->m_bDrawControls = FALSE;
            m_pPanels[PANEL_PAUSED]->SetVisible(FALSE);
        }
        m_pPanels[PANEL_OPTIONS]->SetWantsInput(TRUE);
        break;
    case PANEL_CHARACTER_SELECT:
        m_pPanels[PANEL_CHARACTER_SELECT] = new CPanelCharacterSelect(this);
        AddPanel(m_pPanels[PANEL_CHARACTER_SELECT], 0, TRUE);
        break;
    case PANEL_CHARACTER_MODEL_SELECT:
        m_pPanels[PANEL_CHARACTER_MODEL_SELECT] = new CPanelCharacterModelSelect(this);
        AddPanel(m_pPanels[PANEL_CHARACTER_MODEL_SELECT], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_CHARACTER_MODEL_SELECT]->m_bDrawControls = FALSE;
        break;
    case PANEL_CONFIRMATION:
        m_pPanels[PANEL_CONFIRMATION] = new CPanelConfirmation(this);
        AddPanel(m_pPanels[PANEL_CONFIRMATION], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_CONFIRMATION]->SetWantsInput(TRUE);
        break;
    case PANEL_OPTIONS_AUDIO:
        m_pPanels[PANEL_OPTIONS_AUDIO] = new CPanelOptionsAudio(this);
        AddPanel(m_pPanels[PANEL_OPTIONS_AUDIO], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_OPTIONS_AUDIO]->SetWantsInput(TRUE);
        break;
    case PANEL_OPTIONS_VIDEO:
        m_pPanels[PANEL_OPTIONS_VIDEO] = new CPanelOptionsVideo(this);
        AddPanel(m_pPanels[PANEL_OPTIONS_VIDEO], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_OPTIONS_VIDEO]->SetWantsInput(TRUE);
        break;
    case PANEL_OPTIONS_DIFFICULTY:
        m_pPanels[PANEL_OPTIONS_DIFFICULTY] = new CPanelOptionsDifficulty(this);
        AddPanel(m_pPanels[PANEL_OPTIONS_DIFFICULTY], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_OPTIONS_DIFFICULTY]->SetWantsInput(TRUE);
        break;
    case PANEL_OPTIONS_FEEDBACK:
        m_pPanels[PANEL_OPTIONS_FEEDBACK] = new CPanelOptionsFeedback(this);
        AddPanel(m_pPanels[PANEL_OPTIONS_FEEDBACK], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_OPTIONS_FEEDBACK]->SetWantsInput(TRUE);
        break;
    case PANEL_OPTIONS_CONTROL:
        m_pPanels[PANEL_OPTIONS_CONTROL] = new CPanelOptionsControl(this);
        AddPanel(m_pPanels[PANEL_OPTIONS_CONTROL], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_OPTIONS_CONTROL]->SetWantsInput(TRUE);
        break;
    case PANEL_OPTIONS_CONTROLLER:
        m_pPanels[PANEL_OPTIONS_CONTROLLER] = new CPanelOptionsController(this);
        AddPanel(m_pPanels[PANEL_OPTIONS_CONTROLLER], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_OPTIONS_CONTROLLER]->SetWantsInput(TRUE);
        break;
    case PANEL_KEYBOARD_SYMBOLS:
        m_pPanels[PANEL_KEYBOARD_SYMBOLS] = new CGuiKeyBoardSymbols(this);
        AddPanel(m_pPanels[PANEL_KEYBOARD_SYMBOLS], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_JOURNAL:
        m_pPanels[PANEL_JOURNAL] = new CGuiJournal(this);
        AddPanel(m_pPanels[PANEL_JOURNAL], 0, TRUE);
        nTutorial = STRREF_TUTORIAL_JOURNAL;
        break;
    case PANEL_INPUT_PANIC:
        m_pPanels[PANEL_INPUT_PANIC] = new CGuiInputPanic(this);
        AddPanel(m_pPanels[PANEL_INPUT_PANIC], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_INPUT_PANIC]->SetWantsInput(TRUE);
        break;
    case PANEL_AREA_TRANSITION:
        m_pPanels[PANEL_AREA_TRANSITION] = new CGuiAreaTransition(this);
        AddPanel(m_pPanels[PANEL_AREA_TRANSITION], 0, TRUE);
        break;
    case PANEL_CONVERSATION_ENTRY:
        m_pPanels[PANEL_CONVERSATION_ENTRY] = new CPanelConversationEntry(this);
        AddPanel(m_pPanels[PANEL_CONVERSATION_ENTRY], 0, TRUE);
        break;
    case PANEL_CONVERSATION_REPLY:
        m_pPanels[PANEL_CONVERSATION_REPLY] = new CPanelConversationReply(this);
        AddPanel(m_pPanels[PANEL_CONVERSATION_REPLY], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_FLOATING_TEXT:
        m_pPanels[PANEL_FLOATING_TEXT] = new CPanelFloatingText(this);
        AddPanel(m_pPanels[PANEL_FLOATING_TEXT], 0, TRUE);
        break;
    case PANEL_INVENTORY:
    case PANEL_RESERVED47:
        m_pPanels[PANEL_INVENTORY] = new CPanelInventory(this);
        AddPanel(m_pPanels[PANEL_INVENTORY], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_INVENTORY]->SetWantsInput(TRUE);
        break;
    case PANEL_AREA_MAP:
        m_pPanels[PANEL_AREA_MAP] = new CPanelAreaMap(this);
        AddPanel(m_pPanels[PANEL_AREA_MAP], 0, TRUE);
        break;
    case PANEL_AREA_MINI_MAP:
        m_pPanels[PANEL_AREA_MINI_MAP] = new CPanelAreaMiniMap(this);
        AddPanel(m_pPanels[PANEL_AREA_MINI_MAP], 0, TRUE);
        break;
    case PANEL_SAVE_IN_PROGRESS:
        m_pPanels[PANEL_SAVE_IN_PROGRESS] = new CPanelSaveInProgress(this);
        AddPanel(m_pPanels[PANEL_SAVE_IN_PROGRESS], 0, TRUE);
        break;
    case PANEL_CHARACTER_RECORD:
        m_pPanels[PANEL_CHARACTER_RECORD] = new CPanelCharacterRecord(this);
        AddPanel(m_pPanels[PANEL_CHARACTER_RECORD], 0, TRUE);
        pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer->m_nUnspentStylePoints > 0 && pPlayer->m_nCombatState == 0)
        {
            nTutorial = STRREF_TUTORIAL_CONVERSATIONS;
        }
        break;
    case PANEL_CHARACTER_LEVEL_UP:
        m_pPanels[PANEL_CHARACTER_LEVEL_UP] = new CPanelCharacterLevelUp(this);
        AddPanel(m_pPanels[PANEL_CHARACTER_LEVEL_UP], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_CHARACTER_LEVEL_UP]->SetStopsGameDrawing(TRUE);
        m_pPanels[PANEL_CHARACTER_LEVEL_UP]->SetWantsInput(TRUE);
        nTutorial = STRREF_TUTORIAL_LEVEL_UP;
        break;
    case PANEL_CHARACTER_PROGRESS:
        m_pPanels[PANEL_CHARACTER_PROGRESS] = new CPanelCharacterProgress(this);
        AddPanel(m_pPanels[PANEL_CHARACTER_PROGRESS], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_COMBAT_HEALTH:
        m_pPanels[PANEL_COMBAT_HEALTH] = new CPanelCombatHealth(this);
        AddPanel(m_pPanels[PANEL_COMBAT_HEALTH], 0, TRUE);
        break;
    case PANEL_PC_STYLE_MAP:
        m_pPanels[PANEL_PC_STYLE_MAP] = new CPanelPcStyleMap(this);
        AddPanel(m_pPanels[PANEL_PC_STYLE_MAP], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_IN_GAME_LOOP:
        CGuiManager::m_MouseInfo.ShowMouseCursor();
        m_pPanels[PANEL_IN_GAME_LOOP] = new CPanelInGameLoop(this);
        AddPanel(m_pPanels[PANEL_IN_GAME_LOOP], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_IN_GAME_LOOP]->SetWantsInput(TRUE);
        ShowAllInGameGUIs(FALSE, HIDE_GUI_IN_GAME_LOOP);
        CFloatyManager().ShowAllElements(FALSE, HIDE_GUI_IN_GAME_LOOP);
        pPaused = m_pPanels[PANEL_PAUSED];
        if (pPaused != NULL)
        {
            pPaused->SetVisible(FALSE);
        }
        break;
    case PANEL_WORLD_MAP:
        m_pPanels[PANEL_WORLD_MAP] = new CPanelWorldMap(this);
        AddPanel(m_pPanels[PANEL_WORLD_MAP], 0, TRUE);
        nTutorial = STRREF_TUTORIAL_MAP;
        break;
    case PANEL_STYLE_TRAINING:
        m_pPanels[PANEL_STYLE_TRAINING] = new CPanelStyleTraining(this);
        AddPanel(m_pPanels[PANEL_STYLE_TRAINING], 0, TRUE);
        break;
    case PANEL_STYLE_TRAINING_POPUP:
        m_pPanels[PANEL_STYLE_TRAINING_POPUP] = new CPanelStyleTrainingPopup(this);
        AddPanel(m_pPanels[PANEL_STYLE_TRAINING_POPUP], 0, TRUE);
        break;
    case PANEL_MINIGAME:
        m_pPanels[PANEL_MINIGAME] = new CPanelMinigame(this);
        AddPanel(m_pPanels[PANEL_MINIGAME], 0, TRUE);
        break;
    case PANEL_AMULET:
        m_pPanels[PANEL_AMULET] = new CPanelAmulet2(this);
        AddPanel(m_pPanels[PANEL_AMULET], 0, TRUE);
        pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
        if (pPlayer != NULL && pPlayer->m_cAmulet.GetState() != 0)
        {
            switch (pPlayer->m_cAmulet.GetState())
            {
            case 0:
            case 1:
            case 4:
                nTutorial = STRREF_TUTORIAL_AMULET;
                break;
            case 2:
                nTutorial = STRREF_TUTORIAL_AMULET_SECOND_PIECE;
                break;
            case 3:
                nTutorial = STRREF_TUTORIAL_AMULET_THIRD_PIECE;
                break;
            }
        }
        break;
    case PANEL_AMULET_STATS:
        m_pPanels[PANEL_AMULET_STATS] = new CPanelAmuletStats(this);
        AddPanel(m_pPanels[PANEL_AMULET_STATS], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_PAUSED:
        m_pPanels[PANEL_PAUSED] = new CPanelPaused(this);
        AddPanel(m_pPanels[PANEL_PAUSED], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_PAUSED]->SetWantsInput(FALSE);
        break;
    case PANEL_STYLE_SWITCH_BIG:
        m_pPanels[PANEL_STYLE_SWITCH_BIG] = new CPanelStyleSwitchBig(this);
        AddPanel(m_pPanels[PANEL_STYLE_SWITCH_BIG], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_STYLE_SWITCH_BIG]->SetWantsInput(TRUE);
        break;
    case PANEL_PLAYER_DEATH:
        CGuiManager::m_MouseInfo.ShowMouseCursor();
        m_pPanels[PANEL_PLAYER_DEATH] = new CPanelPlayerDeath(this);
        AddPanel(m_pPanels[PANEL_PLAYER_DEATH], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_PLAYER_DEATH]->SetStopsGameDrawing(TRUE);
        m_pPanels[PANEL_PLAYER_DEATH]->SetWantsInput(TRUE);
        break;
    case PANEL_LOADING_SCREEN:
        CGuiManager::m_MouseInfo.HideMouseCursor();
        bFlag = nParam != 0;
        bStopsDrawing = !bFlag;
        m_pPanels[PANEL_LOADING_SCREEN] = new CPanelLoadingScreen(this, bFlag);
        AddPanel(m_pPanels[PANEL_LOADING_SCREEN], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_LOADING_SCREEN]->SetStopsGameDrawing(bStopsDrawing);
        m_pPanels[PANEL_LOADING_SCREEN]->SetWantsInput(TRUE);
        break;
    case PANEL_REWARD:
        m_pPanels[PANEL_REWARD] = new CPanelReward(this);
        AddPanel(m_pPanels[PANEL_REWARD], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_REWARD]->SetWantsInput(TRUE);
        break;
    case PANEL_PLAYER_STATUS:
        m_pPanels[PANEL_PLAYER_STATUS] = new CPanelPlayerStatus(this);
        m_pPanels[PANEL_PLAYER_STATUS]->SetExtent(CGuiExtent(15, 120, 100, 500));
        AddPanel(m_pPanels[PANEL_PLAYER_STATUS], 0, TRUE);
        break;
    case PANEL_RING_SCROLLING:
        m_pPanels[PANEL_RING_SCROLLING] = new CPanelRingScrolling(this);
        AddPanel(m_pPanels[PANEL_RING_SCROLLING], 0, TRUE);
        m_pPanels[PANEL_RING_SCROLLING]->SetWantsInput(TRUE);
        break;
    case PANEL_STYLE:
        m_pPanels[PANEL_STYLE] = new CPanelStyle(this, FALSE);
        AddPanel(m_pPanels[PANEL_STYLE], 0, TRUE);
        m_pPanels[PANEL_STYLE]->SetWantsInput(TRUE);
        nTutorial = STRREF_TUTORIAL_STYLE_POINTS;
        break;
    case PANEL_CHAR_SUMMARY:
        m_pPanels[PANEL_CHAR_SUMMARY] = new CPanelCharSummary(this);
        AddPanel(m_pPanels[PANEL_CHAR_SUMMARY], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_CHAR_SUMMARY]->SetWantsInput(TRUE);
        m_pPanels[PANEL_CHAR_SUMMARY]->m_bDrawControls = FALSE;
        break;
    case PANEL_FOCUS_TIME:
        m_pPanels[PANEL_FOCUS_TIME] = new CPanelFocusTime(this);
        AddPanel(m_pPanels[PANEL_FOCUS_TIME], 0, TRUE);
        break;
    case PANEL_START_SCENE:
        m_pPanels[PANEL_START_SCENE] = new CPanelStartScene(this);
        AddPanel(m_pPanels[PANEL_START_SCENE], 0, TRUE);
        break;
    case PANEL_E3_START:
        m_pPanels[PANEL_E3_START] = new CPanelE3Start(this);
        AddPanel(m_pPanels[PANEL_E3_START], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_E3_DISABLED:
        m_pPanels[PANEL_E3_DISABLED] = new CPanelE3Disabled(this);
        AddPanel(m_pPanels[PANEL_E3_DISABLED], 0, TRUE);
        break;
    case PANEL_HINT:
        m_pPanels[PANEL_HINT] = new CPanelHint(this);
        AddPanel(m_pPanels[PANEL_HINT], 0, TRUE);
        break;
    case PANEL_E3_QUIT_GAME:
        m_pPanels[PANEL_E3_QUIT_GAME] = new CPanelE3QuitGame(this);
        AddPanel(m_pPanels[PANEL_E3_QUIT_GAME], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_FOCUS_MODE:
        m_pPanels[PANEL_FOCUS_MODE] = new CPanelE3FocusMode(this);
        AddPanel(m_pPanels[PANEL_FOCUS_MODE], 0, TRUE);
        nTutorial = STRREF_TUTORIAL_FOCUS_MODE;
        break;
    case PANEL_TUTORIAL:
        m_pPanels[PANEL_TUTORIAL] = new CPanelTutorial(this);
        AddPanel(m_pPanels[PANEL_TUTORIAL], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_TUTORIAL]->SetWantsInput(TRUE);
        break;
    case PANEL_STYLE_SELECT_QUICK:
        m_pPanels[PANEL_STYLE_SELECT_QUICK] = new CPanelStyleSelectQuick2(this);
        AddPanel(m_pPanels[PANEL_STYLE_SELECT_QUICK], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_STYLE_SELECT_QUICK]->SetWantsInput(TRUE);
        break;
    case PANEL_STYLE_MAPPER:
        m_pPanels[PANEL_STYLE_MAPPER] = new CPanelStyleMapper(this);
        AddPanel(m_pPanels[PANEL_STYLE_MAPPER], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_STYLE_MAPPER]->SetWantsInput(TRUE);
        break;
    case PANEL_STORE:
        CGuiManager::m_MouseInfo.ShowMouseCursor();
        m_pPanels[PANEL_STORE] = new CPanelStore(this);
        AddPanel(m_pPanels[PANEL_STORE], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_STORE]->SetWantsInput(TRUE);
        m_pPanels[PANEL_STORE]->SetStopsGameDrawing(TRUE);
        break;
    case PANEL_HENCHMEN:
        m_pPanels[PANEL_HENCHMEN] = new CPanelHenchmen(this);
        AddPanel(m_pPanels[PANEL_HENCHMEN], 0, TRUE);
        break;
    case PANEL_AREA_SELECT:
        m_pPanels[PANEL_AREA_SELECT] = new CPanelAreaSelect(this);
        AddPanel(m_pPanels[PANEL_AREA_SELECT], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_STATIC:
        m_pPanels[PANEL_STATIC] = new CPanelStatic(this);
        AddPanel(m_pPanels[PANEL_STATIC], 0, TRUE);
        break;
    case PANEL_STATIC_FULL_SCREEN:
        m_pPanels[PANEL_STATIC] = new CPanelStatic(this);
        AddPanel(m_pPanels[PANEL_STATIC], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_MG_SPECIAL_SELECT:
        m_pPanels[PANEL_MG_SPECIAL_SELECT] = new CPanelMGSpecialSelect(this);
        m_pPanels[PANEL_MG_SPECIAL_SELECT]->SetWantsInput(TRUE);
        AddPanel(m_pPanels[PANEL_MG_SPECIAL_SELECT], 0, TRUE);
        break;
    case PANEL_STYLE_FLASH:
        m_pPanels[PANEL_STYLE_FLASH] = new CPanelStyleFlash(this);
        AddPanel(m_pPanels[PANEL_STYLE_FLASH], 0, TRUE);
        break;
    case PANEL_IMPROV_WEAPON:
        m_pPanels[PANEL_IMPROV_WEAPON] = new CPanelImprovWeapon(this);
        AddPanel(m_pPanels[PANEL_IMPROV_WEAPON], 0, TRUE);
        break;
    case PANEL_MG_SPECIALS:
        m_pPanels[PANEL_MG_SPECIALS] = new CMGSpecials(this);
        AddPanel(m_pPanels[PANEL_MG_SPECIALS], 0, TRUE);
        break;
    case PANEL_STYLE_INFO:
        m_pPanels[PANEL_STYLE_INFO] = new CPanelStyleInfo(this);
        AddPanel(m_pPanels[PANEL_STYLE_INFO], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_CONTROL_DISPLAY:
        m_pPanels[PANEL_CONTROL_DISPLAY] = new CPanelControlDisplay(this);
        AddPanel(m_pPanels[PANEL_CONTROL_DISPLAY], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_CUSTOM_VIDEO:
        m_pPanels[PANEL_CUSTOM_VIDEO] = new CPanelCustomVideo(this);
        AddPanel(m_pPanels[PANEL_CUSTOM_VIDEO], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_pPanels[PANEL_CUSTOM_VIDEO]->SetWantsInput(TRUE);
        break;
    case PANEL_HELP_BAR:
        m_pPanels[PANEL_HELP_BAR] = new CPanelHelpBar(this);
        AddPanel(m_pPanels[PANEL_HELP_BAR], 0, TRUE);
        break;
    case PANEL_CONTROLLER_DISPLAY:
        m_pPanels[PANEL_CONTROLLER_DISPLAY] = new CPanelControllerDisplay(this);
        AddPanel(m_pPanels[PANEL_CONTROLLER_DISPLAY], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_MASTER:
        m_pPanels[PANEL_MASTER] = new CPanelMaster(this);
        AddPanel(m_pPanels[PANEL_MASTER], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_TEXT_AND_IMAGES:
        m_pPanels[PANEL_TEXT_AND_IMAGES] = new CPanelTextAndImages(this);
        AddPanel(m_pPanels[PANEL_TEXT_AND_IMAGES], 0, TRUE);
        break;
    case PANEL_CUTSCENE_SKIP:
        m_pPanels[PANEL_CUTSCENE_SKIP] = new CPanelCutsceneSkip(this);
        AddPanel(m_pPanels[PANEL_CUTSCENE_SKIP], 0, TRUE);
        break;
    case PANEL_FOCUS_STATS:
        m_pPanels[PANEL_FOCUS_STATS] = new CPanelFocusStats(this);
        AddPanel(m_pPanels[PANEL_FOCUS_STATS], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_MODEL_VIEW:
        m_pPanels[PANEL_MODEL_VIEW] = new CPanelModelView(this);
        AddPanel(m_pPanels[PANEL_MODEL_VIEW], 0, TRUE);
        break;
    case PANEL_CUSTOM_STATS:
        m_pPanels[PANEL_CUSTOM_STATS] = new CPanelCustomStats(this);
        AddPanel(m_pPanels[PANEL_CUSTOM_STATS], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_CUSTOM_STYLE:
        m_pPanels[PANEL_CUSTOM_STYLE] = new CPanelCustomStyle(this);
        AddPanel(m_pPanels[PANEL_CUSTOM_STYLE], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_CONVERSATION_STATS:
        m_pPanels[PANEL_CONVERSATION_STATS] = new CPanelConversationStats(this);
        AddPanel(m_pPanels[PANEL_CONVERSATION_STATS], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_ESRB:
        m_pPanels[PANEL_ESRB] = new CPanelESRB(this);
        AddPanel(m_pPanels[PANEL_ESRB], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_MAP_LEGEND:
        m_pPanels[PANEL_MAP_LEGEND] = new CPanelMapLegend(this);
        AddPanel(m_pPanels[PANEL_MAP_LEGEND], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_CURRENT_SELECTED_HENCHMAN:
        m_pPanels[PANEL_CURRENT_SELECTED_HENCHMAN] = new CPanelCurrentSelectedHenchman(this);
        AddPanel(m_pPanels[PANEL_CURRENT_SELECTED_HENCHMAN], 0, TRUE);
        break;
    case PANEL_FREE_TARGET_MODE:
        m_pPanels[PANEL_FREE_TARGET_MODE] = new CPanelFreeTargetMode(this);
        AddPanel(m_pPanels[PANEL_FREE_TARGET_MODE], 0, TRUE);
        break;
    case PANEL_HENCHMAN_MODE:
        m_pPanels[PANEL_HENCHMAN_MODE] = new CPanelHenchmanMode(this);
        AddPanel(m_pPanels[PANEL_HENCHMAN_MODE], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_HIDE_LOAD:
        m_pPanels[PANEL_HIDE_LOAD] = new CPanelHideLoad(this);
        AddPanel(m_pPanels[PANEL_HIDE_LOAD], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_MG_DEATH:
        m_pPanels[PANEL_MG_DEATH] = new CPanelMGDeath(this);
        AddPanel(m_pPanels[PANEL_MG_DEATH], GUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        break;
    case PANEL_TITLE_SCREEN:
    case PANEL_RESERVED77:
    case NUM_PANEL_TYPES:
        break;
    default:
        EXOASSERTMSG(FALSE, "Unhandled New Panel in the case statement");
        break;
    }

    if (nPanel != NUM_PANEL_TYPES && m_pPanels[nPanel] != NULL)
    {
        if (g_pAppBase->GetGameOptions()->m_bTutorials)
        {
            m_pPanels[nPanel]->m_nTutorial = nTutorial;
        }
        m_pPanels[nPanel]->PostCreation();
    }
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
//
//
//
//
//

// PC 0x005613A0
void CManagerWarriors::DeletePanel(ePanelTypes nPanel)
{
    switch (nPanel)
    {
        case PANEL_TITLE_SCREEN:
        case PANEL_MENU:
        case PANEL_CHARACTER_SELECT:
        case PANEL_CHARACTER_MODEL_SELECT:
        case PANEL_CONFIRMATION:
        case PANEL_OPTIONS_AUDIO:
        case PANEL_OPTIONS_VIDEO:
        case PANEL_OPTIONS_DIFFICULTY:
        case PANEL_OPTIONS_FEEDBACK:
        case PANEL_OPTIONS_CONTROL:
        case PANEL_OPTIONS_CONTROLLER:
        case (ePanelTypes)16:
        case PANEL_KEYBOARD:
        case PANEL_KEYBOARD_SYMBOLS:
        case PANEL_RESERVED20:
        case PANEL_INPUT_PANIC:
        case PANEL_CONVERSATION_ENTRY:
        case PANEL_CONVERSATION_REPLY:
        case PANEL_INVENTORY:
        case PANEL_STYLE_INFO:
        case (ePanelTypes)28:
        case PANEL_AREA_MINI_MAP:
        case PANEL_SAVE_IN_PROGRESS:
        case (ePanelTypes)32:
        case PANEL_CURRENT_SELECTED_HENCHMAN:
        case (ePanelTypes)34:
        case PANEL_CHARACTER_LEVEL_UP:
        case PANEL_CHARACTER_PROGRESS:
        case PANEL_MODULE_LOAD:
        case PANEL_COMBAT_HEALTH:
        case (ePanelTypes)40:
        case (ePanelTypes)41:
        case (ePanelTypes)42:
        case PANEL_PC_STYLE_MAP:
        case (ePanelTypes)45:
        case (ePanelTypes)46:
        case PANEL_RESERVED47:
        case (ePanelTypes)50:
        case (ePanelTypes)51:
        case (ePanelTypes)52:
        case (ePanelTypes)53:
        case (ePanelTypes)54:
        case PANEL_STYLE_TRAINING:
        case PANEL_STYLE_TRAINING_POPUP:
        case PANEL_MINIGAME:
        case PANEL_AMULET_STATS:
        case (ePanelTypes)60:
        case PANEL_PAUSED:
        case PANEL_RESERVED62:
        case PANEL_STYLE_SWITCH_BIG:
        case PANEL_PLAYER_DEATH:
        case PANEL_AREA_TRANSITION:
        case PANEL_REWARD:
        case PANEL_PLAYER_STATUS:
        case PANEL_RING_SCROLLING:
        case PANEL_CHAR_SUMMARY:
        case PANEL_FOCUS_TIME:
        case PANEL_START_SCENE:
        case (ePanelTypes)73:
        case PANEL_E3_START:
        case PANEL_E3_DISABLED:
        case PANEL_HINT:
        case PANEL_RESERVED77:
        case PANEL_E3_QUIT_GAME:
        case PANEL_FOCUS_MODE:
        case PANEL_TUTORIAL:
        case PANEL_STYLE_SELECT_QUICK:
        case PANEL_STYLE_MAPPER:
        case PANEL_AREA_SELECT:
        case PANEL_STATIC:
        case PANEL_STATIC_FULL_SCREEN:
        case PANEL_MG_SPECIAL_SELECT:
        case PANEL_STYLE_FLASH:
        case PANEL_IMPROV_WEAPON:
        case PANEL_MG_SPECIALS:
        case PANEL_CONTROL_DISPLAY:
        case PANEL_TEXT_AND_IMAGES:
        case PANEL_CUTSCENE_SKIP:
        case PANEL_FOCUS_STATS:
        case PANEL_MODEL_VIEW:
        case PANEL_CUSTOM_STATS:
        case PANEL_CUSTOM_STYLE:
        case PANEL_CONVERSATION_STATS:
        case PANEL_ESRB:
        case PANEL_MAP_LEGEND:
        case PANEL_FREE_TARGET_MODE:
        case PANEL_HENCHMAN_MODE:
        case PANEL_MG_DEATH:
        case PANEL_CUSTOM_VIDEO:
        case PANEL_HELP_BAR:
        case PANEL_CONTROLLER_DISPLAY:
        case PANEL_MASTER:
            if (m_pPanels[nPanel])
            {
                m_pPanels[nPanel]->SetToBeDeleted(FALSE);
                m_pPanels[nPanel] = NULL;
            }
            break;
        case PANEL_FLOATING_TEXT:
            if (m_pPanels[nPanel])
            {
                g_pAppBase->GetCampaign()->StopLastConversationVO(ANIMATION_RESET_DIALOG);
                m_pPanels[nPanel]->SetToBeDeleted(FALSE);
                m_pPanels[nPanel] = NULL;
            }
            break;
        case PANEL_LOAD:
            if (m_pPanels[nPanel])
            {
                ((CPanelLoad*)m_pPanels[PANEL_LOAD])->ClearPicture();
                m_pPanels[nPanel]->SetToBeDeleted(TRUE);
                m_pPanels[nPanel] = NULL;
            }
            break;
        case PANEL_SAVE:
            if (m_pPanels[nPanel])
            {
                ((CPanelSave*)m_pPanels[PANEL_SAVE])->ClearPicture();
                m_pPanels[nPanel]->SetToBeDeleted(TRUE);
                m_pPanels[nPanel] = NULL;
            }
            break;
        case PANEL_OPTIONS:
        case PANEL_JOURNAL:
        case PANEL_STYLE:
        case PANEL_AREA_MAP:
        case PANEL_CHARACTER_RECORD:
        case PANEL_STORE:
        case PANEL_WORLD_MAP:
        case PANEL_AMULET:
        case PANEL_HENCHMEN:
        case PANEL_HIDE_LOAD:
            if (m_pPanels[nPanel])
            {
                m_pPanels[nPanel]->SetToBeDeleted(TRUE);
                m_pPanels[nPanel] = NULL;
            }
            break;
        case PANEL_IN_GAME_LOOP:
        {
            CPanelInGameLoop* pPanel = (CPanelInGameLoop*)m_pPanels[PANEL_IN_GAME_LOOP];
            if (pPanel)
            {
                pPanel->Shutdown();
                pPanel->SetToBeDeleted(TRUE);
                m_pPanels[nPanel] = NULL;
                ShowAllInGameGUIs(TRUE, HIDE_GUI_IN_GAME_LOOP);
                CFloatyManager().ShowAllElements(TRUE, HIDE_GUI_IN_GAME_LOOP);
                CGuiPanel* pPaused = m_pPanels[PANEL_PAUSED];
                if (pPaused)
                {
                    pPaused->SetVisible(TRUE);
                }
            }
            break;
        }
        case PANEL_LOADING_SCREEN:
        {
            CPanelLoadingScreen* pLoadingScreen = (CPanelLoadingScreen*)m_pPanels[PANEL_LOADING_SCREEN];
            if (pLoadingScreen)
            {
                pLoadingScreen->StartThreadedMovie();
                ((CPanelLoadingScreen*)m_pPanels[PANEL_LOADING_SCREEN])->FinishThreadedMovie();
                if (m_pPanels[PANEL_LOADING_SCREEN])
                {
                    m_pPanels[PANEL_LOADING_SCREEN]->SetToBeDeleted(FALSE);
                    m_pPanels[PANEL_LOADING_SCREEN] = NULL;
                }
            }
            break;
        }
        case NUM_PANEL_TYPES:
            break;
        default:
            EXOASSERTMSG(FALSE, "Unhandled Delete Panel in the case statement");
            break;
    }
}

// PC 0x00561680
void CManagerWarriors::DeletePanel(CGuiPanel* pPanel)
{
    DeletePanel(GetPanelType(pPanel));
}

// PC 0x005600D0
void CManagerWarriors::ShowAllInGameGUIs(BOOL bShow, int nReason)
{
    if (!bShow)
    {
        m_cHiddenInGameGUIs.m_nReasons |= nReason;
    }
    else
    {
        m_cHiddenInGameGUIs.m_nReasons &= ~nReason;
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH)->SetVisible(!AreInGameGUIsHidden());
    }
    if (g_pAppBase->GetGuiManager()->m_pCombatStyleSelector)
    {
        BOOL bHidden = AreInGameGUIsHidden();
        g_pAppBase->GetGuiManager()->m_pCombatStyleSelector->SetVisible(!bHidden);
        if (!bHidden)
        {
            g_pAppBase->GetGuiManager()->m_pCombatStyleSelector->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
        }
    }
    if (g_pAppBase->GetGuiManager()->m_pCombatStyleSelector)
    {
        g_pAppBase->GetGuiManager()->m_pCombatStyleSelector->SetVisible(m_cHiddenInGameGUIs.IsHidden(HIDE_GUI_COMBAT));
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION)->SetVisible(!m_cHiddenInGameGUIs.IsHidden());
    }
    if (g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject)
    {
        g_pAppBase->GetGuiManager()->m_pCurrentSelectedObject->SetVisible(!AreInGameGUIsHidden());
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP)->SetVisible(!m_cHiddenInGameGUIs.IsHidden());
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_CURRENT_SELECTED_HENCHMAN)->SetVisible(!AreInGameGUIsHidden());
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_IMPROV_WEAPON))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_IMPROV_WEAPON)->SetVisible(!AreInGameGUIsHidden());
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_PLAYER_STATUS)->SetVisible(!AreInGameGUIsHidden());
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_TEXT_AND_IMAGES))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_TEXT_AND_IMAGES)->SetVisible(!AreInGameGUIsHidden());
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_TUTORIAL))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_TUTORIAL)->SetVisible(!AreInGameGUIsHidden());
    }
}

// PC 0x0055D9F0
CGuiPanel* CManagerWarriors::GetPanel(ePanelTypes nPanel)
{
    CGuiPanel* pPanel = NULL;
    if (nPanel != NUM_PANEL_TYPES)
    {
        pPanel = m_pPanels[nPanel];
    }
    return pPanel;
}

// PC 0x0055DA10
void CManagerWarriors::RestoreGameScene()
{
    if (IsGameSceneSaved())
    {
        CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
        if (pArea && pArea->m_bArtSettingsLoaded)
        {
            CExoString sLayout;
            pArea->GetLayout()->CopyToString(sLayout);
            CIniParser cParser;
            if (cParser.LoadResource(sLayout.CStr(), RESTYPE_ART))
            {
                CArea::DotArtLoadScene(cParser);
                g_pAppBase->GetCampaign()->GetActiveArea()->OnEnterNewRoom(NULL, m_pSavedRoom, FALSE);
            }
        }
    }
    if (m_pSavedRoom)
    {
        m_pSavedRoom->FakePreDestruct();
        delete m_pSavedRoom;
        m_pSavedRoom = NULL;
    }
}

// PC 0x005603C0
void CManagerWarriors::SaveGameScene()
{
    CArea* pArea = g_pAppBase->GetCampaign() != NULL ? g_pAppBase->GetCampaign()->GetActiveArea() : NULL;
    CAurScene* pScene = pArea != NULL ? pArea->GetScene() : NULL;
    if (pScene != NULL && pArea != NULL)
    {
        CPlayerCreature* pPlayerCreature = g_pAppBase->GetCampaign()->GetPlayerCreature();
        CRoom* pRoom = pArea->GetRoom(pPlayerCreature->m_cPositional.m_vPosition, NULL, NULL);
        if (pRoom != NULL)
        {
            if (m_pSavedRoom == NULL)
            {
                m_pSavedRoom = new CRoom;
            }
            *m_pSavedRoom = *pRoom;
        }
        if (m_pSavedRoom != NULL)
        {
            Vector vFogColour = pScene->GetFogColor();
            m_pSavedRoom->SetFogColour(vFogColour.m_fX, vFogColour.m_fY, vFogColour.m_fZ);
            float fNear;
            float fFar;
            pScene->GetFogRange(fNear, fFar);
            m_pSavedRoom->m_fFogFar = fFar;
            m_pSavedRoom->m_fFogNear = fNear;
        }
    }
}

// PC 0x00560500
void CManagerWarriors::SetHelpBarText(const CExoString& sText)
{
    CPanelHelpBar* pHelpBar = GetHelpBar();
    if (pHelpBar)
    {
        pHelpBar->SetHelpText(sText);
    }
}

// PC 0x00560520
void CManagerWarriors::SetHelpBarText(STRREF nStrRef)
{
    CPanelHelpBar* pHelpBar = GetHelpBar();
    if (pHelpBar)
    {
        pHelpBar->SetHelpText(nStrRef);
    }
}

void CPanelStatic::SetRandomImage(int nSet)
{
    C2DA* p2DA = new C2DA(CResRef("loadscreen"), FALSE);
    CExoString sImage;
    p2DA->Load2DArray();
    int nRow;
    if (nSet)
    {
        CExoArrayList<int> lRows;
        int nNumRows = p2DA->GetNumRows();
        for (int i = 0; i < nNumRows; i++)
        {
            int nRowSet;
            p2DA->GetINTEntry(i, CExoString("Set"), &nRowSet);
            if (nRowSet == nSet)
            {
                lRows.Add(i);
            }
        }
        nRow = lRows[rand() % lRows.num];
    }
    else
    {
        nRow = rand() % p2DA->GetNumRows();
    }
    p2DA->GetCExoStringEntry(nRow, CExoString("ResRef"), &sImage);
    delete p2DA;
    SetBackground(CResRef(sImage));
}

// PC 0x0055DF00
void CPanelStatic::SetRandomStaticImage()
{
    int nImage;
    int nImagesLeft = 0;
    for (int i = 0; i < NUM_STATIC_IMAGES; i++)
    {
        if (!m_abImageShown[i])
        {
            nImagesLeft++;
        }
    }
    if (nImagesLeft > 0)
    {
        nImage = g_pExoBase->GetExoRand()->Rand() % nImagesLeft;
        for (int i = 0; i < NUM_STATIC_IMAGES; i++)
        {
            if (!m_abImageShown[i])
            {
                if (nImage == 0)
                {
                    nImage = i;
                    break;
                }
                nImage--;
            }
        }
    }
    else
    {
        memset(m_abImageShown, 0, sizeof(m_abImageShown));
        nImage = g_pExoBase->GetExoRand()->Rand() % NUM_STATIC_IMAGES;
    }
    m_abImageShown[nImage] = TRUE;
    CExoString sImage(m_pSplashScreens[nImage]);
    SetBackground(CResRef(sImage));
}
