///////////////////////////////////////////////////////////////////////////////
//  cpanelcharmodel.cpp
//
//  The panel that makes a character: its abilities first, then its style.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "exoresman.h"
#include "exotlktable.h"
#include "exo2da.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurrenderdx.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cappbase.h"
#include "crules.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include "cpanelcharselect.h"
#include "cpanelmodelview.h"
#include "cpanelcharmodel.h"
#include "../Aurora/aurcamera.h"
#include "beziertrack.h"
#include "ccamerakingdom.h"
#include "croom.h"

#define APPEARANCE_COLUMN_MODEL         1
#define APPEARANCE_COLUMN_SHADOW_MODEL  25
#define STRREF_AVAILABLE_POINTS     2343
#define STRREF_SET_ABILITIES        43908
#define STRREF_SET_STYLE            43911
#define STRREF_SPEND_POINTS         66885

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00537F70
void CGui3DSceneView::ResetScene()
{
    if (m_pScene != NULL)
    {
        delete m_pScene;
    }
    m_pScene = NULL;
    m_pScene = new CGuiScene();
}

// PC 0x0053AC50
CPanelCharacterModelSelect::CPanelCharacterModelSelect(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_pCallBack(NULL),
      m_nPreviousStyle(-1),
      m_pModel(NULL),
      m_nCurrentStat(CUSTOM_STAT_BODY),
      m_nBody(2),
      m_nMind(2),
      m_nSpirit(2),
      m_nPointsLeft(4),
      m_nCurrentStyle(0)
{
    m_nReserved23552 = 0;
    C2DA* pMoves = new C2DA("gui_char_model", FALSE);
    pMoves->Load2DArray();
    m_lMoves.Allocate(NUM_CHAR_MODEL_MOVES);
    m_lMoves.num = NUM_CHAR_MODEL_MOVES;
    for (int nMove = 0; nMove < NUM_CHAR_MODEL_MOVES; nMove++)
    {
        pMoves->GetINTEntry(nMove, 1, &m_lMoves[nMove].m_cExtent.m_nLeft);
        pMoves->GetINTEntry(nMove, 2, &m_lMoves[nMove].m_cExtent.m_nTop);
        pMoves->GetINTEntry(nMove, 3, &m_lMoves[nMove].m_cExtent.m_nWidth);
        pMoves->GetINTEntry(nMove, 4, &m_lMoves[nMove].m_cExtent.m_nHeight);
        m_lMoves[nMove].m_fTimeAway = 0.0f;
        m_lMoves[nMove].m_fTimeBack = 0.0f;
    }
    if (pMoves != NULL)
    {
        delete pMoves;
    }

    StartLoadFromLayout("char_model");
    InitControl(m_cRoomView, "LabelRoom", TRUE);
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblLeftArrow, "LabelLeftArrow", TRUE);
    InitControl(m_lblRightArrow, "LabelRightArrow", TRUE);
    InitControl(m_lblCurrentName, "LabelCurrentName", TRUE);
    InitControl(m_lblModelBorder, "LabelModelBorder", TRUE);
    InitControl(m_lblButtonA, "LabelButtonA", TRUE);
    InitControl(m_lblButtonAText, "LabelButtonAText", TRUE);
    InitControl(m_lblButtonB, "LabelButtonB", TRUE);
    InitControl(m_lblButtonBText, "LabelButtonBText", TRUE);
    InitControl(m_lblDPad, "LabelDpad", TRUE);
    InitControl(m_lblDPadText, "LabelDPadText", TRUE);
    InitControl(m_lblBorder, "LabelBorder", TRUE);
    InitControl(m_lblDesc, "LabelDesc", TRUE);
    InitControl(m_lblStatsBG, "LabelStatsBG", TRUE);
    InitControl(m_lblBody, "LabelBody", TRUE);
    InitControl(m_lblMind, "LabelMind", TRUE);
    InitControl(m_lblSpirit, "LabelSpirit", TRUE);
    InitControl(m_lblPointsLeft, "LabelPointsLeft", TRUE);
    InitControl(m_lblCurrentStat, "LabelCurrentStat", TRUE);
    InitControl(m_pbBody, "ProgressBody", TRUE);
    InitControl(m_pbMind, "ProgressMind", TRUE);
    InitControl(m_pbSpirit, "ProgressSpirit", TRUE);
    InitControl(m_lblBodyStat, "LabelBodyStat", TRUE);
    InitControl(m_lblMindStat, "LabelMindStat", TRUE);
    InitControl(m_lblSpiritStat, "LabelSpiritStat", TRUE);
    InitControl(m_lblHealth, "LabelHealth", TRUE);
    InitControl(m_lblFocus, "LabelFocus", TRUE);
    InitControl(m_lblChi, "LabelChi", TRUE);
    InitControl(m_lblHealthStat, "LabelHealthStat", TRUE);
    InitControl(m_lblFocusStat, "LabelFocusStat", TRUE);
    InitControl(m_lblChiStat, "LabelChiStat", TRUE);
    InitControl(m_lblStyle, "LabelStyle", TRUE);
    InitControl(m_lblStyleDesc, "LabelStyleDesc", TRUE);
    InitControl(m_lbStyleDesc, "LBStyleDesc", TRUE);
    m_lblStyleDesc.m_bEnabled = FALSE;
    InitControl(m_lblPower, "LabelPower", TRUE);
    InitControl(m_lblSpeed, "LabelSpeed", TRUE);
    InitControl(m_lblRange, "LabelRange", TRUE);
    InitControl(m_lblDefense, "LabelDefense", TRUE);
    InitControl(m_lblSpecial, "LabelSpecial", TRUE);
    InitControl(m_pbPower, "PBPower", TRUE);
    InitControl(m_pbSpeed, "PBSpeed", TRUE);
    InitControl(m_pbRange, "PBRange", TRUE);
    InitControl(m_pbDefense, "PBDefense", TRUE);
    InitControl(m_pbSpecial, "PBSpecial", TRUE);
    AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnSelectButton);
    AddEvent(GUIEVENT_MOUSE_CLICK, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnSelectButton);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnBackButton);
    AddEvent(GUIEVENT_CANCEL, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnBackButton);
    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnRight);
    AddEvent(GUIEVENT_RSTICK_UP, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnRStickVertMove);
    AddEvent(GUIEVENT_RSTICK_DOWN, this, (PFNGUIEVENT)&CPanelCharacterModelSelect::OnRStickVertMove);
    StopLoadFromLayout();

    STR_RES cPoints;
    g_pExoBase->GetTlkTable()->Fetch(STRREF_AVAILABLE_POINTS, cPoints, 0, FALSE, TRUE);
    m_sPointsLeft = cPoints.m_sString;
    m_cRoomView.SetExtent(m_lMoves[CHAR_MODEL_MOVE_ROOM].m_cExtent);
    m_lblLeftArrow.SetExtent(m_lMoves[CHAR_MODEL_MOVE_LEFT_ARROW].m_cExtent);
    m_lblRightArrow.SetExtent(m_lMoves[CHAR_MODEL_MOVE_RIGHT_ARROW].m_cExtent);
    m_lblPointsLeft.SetExtent(m_lMoves[CHAR_MODEL_MOVE_POINTS_LEFT].m_cExtent);
    m_lblBody.SetExtent(CGuiExtent(m_lMoves[CHAR_MODEL_MOVE_BODY_BAR].m_cExtent.m_nLeft, m_lMoves[CHAR_MODEL_MOVE_BODY_BAR].m_cExtent.m_nTop - 22, m_lMoves[CHAR_MODEL_MOVE_BODY_BAR].m_cExtent.m_nWidth, m_lMoves[CHAR_MODEL_MOVE_BODY_BAR].m_cExtent.m_nHeight));
    m_lblMind.SetExtent(CGuiExtent(m_lMoves[CHAR_MODEL_MOVE_MIND_BAR].m_cExtent.m_nLeft, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR].m_cExtent.m_nTop - 22, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR].m_cExtent.m_nWidth, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR].m_cExtent.m_nHeight));
    m_lblSpirit.SetExtent(CGuiExtent(m_lMoves[CHAR_MODEL_MOVE_SPIRIT_BAR].m_cExtent.m_nLeft, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_BAR].m_cExtent.m_nTop - 22, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_BAR].m_cExtent.m_nWidth, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_BAR].m_cExtent.m_nHeight));
    CExoString sPoints;
    sPoints.Format(m_sPointsLeft.CStr(), m_nPointsLeft);
    m_lblPointsLeft.m_cText.m_cParams.SetText(sPoints);
    m_pbBody.SetMaxValue(6);
    m_pbBody.SetCurValue(m_nBody, 0.0f);
    m_pbMind.SetMaxValue(6);
    m_pbMind.SetCurValue(m_nMind, 0.0f);
    m_pbSpirit.SetMaxValue(6);
    m_pbSpirit.SetCurValue(m_nSpirit, 0.0f);
    MoveStatSelectTo(m_pbBody, 0.0f);
    m_lblStyle.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    m_lbStyleDesc.AddEventFade(0.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_REPLACE);
    LoadStyles();
    SetStyle(0, TRUE);
    LoadRIMs();
    {
        CExoString sRoom("AUI0");
        CGuiScene* pScene = m_cRoomView.GetScene();
        pScene->LoadLayout(sRoom);
    }
    SendControlToBack(&m_cRoomView);
    m_cRoomView.m_cEventScheduler.AddEventMove(m_lMoves[CHAR_MODEL_MOVE_ROOM].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_ROOM_STYLE].m_cExtent, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblLeftArrow.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblRightArrow.AddEventFade(1.0f, 0.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
    m_lblTitle.m_cText.m_cParams.SetStrRef(STRREF_SET_ABILITIES);
    RepositionModel();
    m_nStep = CUSTOM_STEP_STATS;
    SetupMode(CUSTOM_STEP_STATS, 0.0f);
    m_pCustomData = NULL;
    m_lblMindStat.m_cText.m_cParams.SetText(CExoString(m_nMind));
    m_lblBodyStat.m_cText.m_cParams.SetText(CExoString(m_nBody));
    m_lblSpiritStat.m_cText.m_cParams.SetText(CExoString(m_nSpirit));
    m_lblHealthStat.m_cText.m_cParams.SetText(CExoString(m_nMind));
    m_lblFocusStat.m_cText.m_cParams.SetText(CExoString(m_nBody));
    m_lblChiStat.m_cText.m_cParams.SetText(CExoString(m_nSpirit));
}

// PC 0x00539EE0
CPanelCharacterModelSelect::~CPanelCharacterModelSelect()
{
    if (m_pModel != NULL && m_pCallBack != NULL)
    {
        m_pModel->DeregisterStringCallback(m_pCallBack);
    }
}

void CPanelCharacterModelSelect::UnloadRIMs()
{
}

// PC 0x00538060
void CPanelCharacterModelSelect::LoadRIMs()
{
    EXOWARNING(g_pExoResMan->AddResourceImageFile("HD0:\\Data\\AUI0_01", FALSE, FALSE, TRUE), "Could Not Load MODELSELECT_RIM_ROOM");
//
//
//
    EXOWARNING(g_pExoResMan->AddResourceImageFile("HD0:\\Data\\AUI0-a", FALSE, FALSE, TRUE), "Could Not Load MODELSELECT_RIM_ROOM2");
//
//
//
    EXOWARNING(g_pExoResMan->AddResourceImageFile("HD0:\\Data\\AUI0_01-a", FALSE, FALSE, TRUE), "Could Not Load MODELSELECT_RIM_ROOM_ALIGNED");
}

// PC 0x005381C0
void CPanelCharacterModelSelect::Draw(float fElapsed)
{
    int nOldFrameBuffer = doframebuffer;
    doframebuffer = 0;
    CGuiPanel::Draw(fElapsed);
    doframebuffer = nOldFrameBuffer;
}

// PC 0x00538940
void CPanelCharacterModelSelect::SetExtent(CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);
    PlaceModelView();
}

// PC 0x00538960
void CPanelCharacterModelSelect::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 && m_nStep == CUSTOM_STEP_STATS)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        switch (m_nCurrentStat)
        {
            case CUSTOM_STAT_BODY:
                m_nCurrentStat = CUSTOM_STAT_SPIRIT;
                MoveStatSelectTo(m_pbSpirit, -1.0f);
                break;
            case CUSTOM_STAT_MIND:
                m_nCurrentStat = CUSTOM_STAT_BODY;
                MoveStatSelectTo(m_pbBody, -1.0f);
                break;
            case CUSTOM_STAT_SPIRIT:
                m_nCurrentStat = CUSTOM_STAT_MIND;
                MoveStatSelectTo(m_pbMind, -1.0f);
                break;
        }
    }
}

// PC 0x00538A10
void CPanelCharacterModelSelect::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 && m_nStep == CUSTOM_STEP_STATS)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
        switch (m_nCurrentStat)
        {
            case CUSTOM_STAT_BODY:
                m_nCurrentStat = CUSTOM_STAT_MIND;
                MoveStatSelectTo(m_pbMind, -1.0f);
                break;
            case CUSTOM_STAT_MIND:
                m_nCurrentStat = CUSTOM_STAT_SPIRIT;
                MoveStatSelectTo(m_pbSpirit, -1.0f);
                break;
            case CUSTOM_STAT_SPIRIT:
                m_nCurrentStat = CUSTOM_STAT_BODY;
                MoveStatSelectTo(m_pbBody, -1.0f);
                break;
        }
    }
}

// PC 0x00539CC0
void CPanelCharacterModelSelect::SetStyle(int nChange, BOOL bForce)
{
    if (nChange != 0 || bForce)
    {
        m_nPreviousStyle = m_nCurrentStyle;
        m_nCurrentStyle = m_nPreviousStyle + nChange;
        int nMax = m_lStyles.num - 1;
        if (nMax != -1)
        {
            while (m_nCurrentStyle < 0)
            {
                m_nCurrentStyle += nMax + 1;
            }
            while (m_nCurrentStyle > nMax)
            {
                m_nCurrentStyle -= nMax + 1;
            }
        }
        m_lblStyle.m_cText.m_cParams.SetStrRef(m_lStyles[m_nCurrentStyle].m_nNameStrRef);
        SetDescription(m_lStyles[m_nCurrentStyle].m_nDescriptionStrRef);
        if (m_pModel != NULL)
        {
            m_pModel->PlayAnimation("exit", 1.0f, 1, 0.0f, -1.0f, NULL);
            g_pExoResMan->AddResourceImageFile(m_lStyles[m_nCurrentStyle].m_sRIM, TRUE, FALSE, TRUE);
        }
        else
        {
            g_pExoResMan->AddResourceImageFile(m_lStyles[m_nCurrentStyle].m_sRIM, FALSE, FALSE, TRUE);
            SwapRIMs();
        }
    }
}

void CPanelCharacterModelSelect::LoadRoom()
{
    LoadRIMs();
    CExoString sLayout("AUI0");
    m_cRoomView.GetScene()->LoadLayout(sLayout);
}

// PC 0x0053A2B0
void CPanelCharacterModelSelect::OnBackButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        switch (m_nStep)
        {
            case CUSTOM_STEP_STATS:
                m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CHARACTER_MODEL_SELECT);
                if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_CHARACTER_SELECT) != NULL && m_pCustomData != NULL && !m_pCustomData->HasAbilities())
                {
                    m_pManager->AsWarriorsManager()->GetCharacterSelect()->ClearCustomData();
                }
                break;
            case CUSTOM_STEP_STYLE:
                SetupMode(CUSTOM_STEP_STATS, -1.0f);
                m_nPreviousStyle = m_nCurrentStyle;
                m_nCurrentStyle = -1;
                SwapRIMs();
                RepositionModel();
                m_lblTitle.m_cText.m_cParams.SetStrRef(STRREF_SET_ABILITIES);
                m_nStep = CUSTOM_STEP_STATS;
                break;
        }
    }
}

// PC 0x0053A390
void CPanelCharacterModelSelect::OnSelectButton(CGuiControl* pControl, long nParam)
{
    if (nParam > 0)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_A_BUTTON);
        switch (m_nStep)
        {
            case CUSTOM_STEP_STATS:
                if (m_nPointsLeft > 0)
                {
                    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                    CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
                    pConfirm->HideCancelButton(TRUE);
                    pConfirm->SetTextLabel(STRREF_SPEND_POINTS);
                }
                else
                {
                    SetupMode(CUSTOM_STEP_STYLE, -1.0f);
                    m_nPreviousStyle = -1;
                    m_nCurrentStyle = 0;
                    SwapRIMs();
                    m_lblTitle.m_cText.m_cParams.SetStrRef(STRREF_SET_STYLE);
                    m_nStep = CUSTOM_STEP_STYLE;
                }
                break;
            case CUSTOM_STEP_STYLE:
                if (m_pCustomData != NULL)
                {
                    m_pCustomData->m_nBody = m_nBody;
                    m_pCustomData->m_nMind = m_nMind;
                    m_pCustomData->m_nSpirit = m_nSpirit;
                    m_pCustomData->m_nStyle1 = m_lStyles[m_nCurrentStyle].m_nStyle;
                }
                m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CHARACTER_MODEL_SELECT);
                if (m_pManager->AsWarriorsManager()->GetPanel(PANEL_CHARACTER_SELECT) != NULL)
                {
                    m_pManager->AsWarriorsManager()->GetCharacterSelect()->UseCustomData();
                }
                break;
        }
    }
}

// PC 0x005381F0
void CPanelCharacterModelSelect::SetStat(unsigned int nStat, int nChange)
{
    if (m_nPointsLeft - nChange >= 0)
    {
        switch (nStat)
        {
            case CUSTOM_STAT_BODY:
                if (m_nBody + nChange < 2)
                {
                    return;
                }
                m_nBody += nChange;
                m_pbBody.SetCurValue(m_nBody, 0.1f);
                m_lblBodyStat.m_cText.m_cParams.SetText(CExoString(m_nBody));
                m_lblHealthStat.m_cText.m_cParams.SetText(CExoString(m_nBody));
                m_lblDesc.m_cText.m_cParams.SetStrRef(61466);
                break;
            case CUSTOM_STAT_MIND:
                if (m_nMind + nChange < 2)
                {
                    return;
                }
                m_nMind += nChange;
                m_pbMind.SetCurValue(m_nMind, 0.1f);
                m_lblMindStat.m_cText.m_cParams.SetText(CExoString(m_nMind));
                m_lblFocusStat.m_cText.m_cParams.SetText(CExoString(m_nMind));
                m_lblDesc.m_cText.m_cParams.SetStrRef(61468);
                break;
            case CUSTOM_STAT_SPIRIT:
                if (m_nSpirit + nChange < 2)
                {
                    return;
                }
                m_nSpirit += nChange;
                m_pbSpirit.SetCurValue(m_nSpirit, 0.1f);
                m_lblSpiritStat.m_cText.m_cParams.SetText(CExoString(m_nSpirit));
                m_lblChiStat.m_cText.m_cParams.SetText(CExoString(m_nSpirit));
                m_lblDesc.m_cText.m_cParams.SetStrRef(61471);
                break;
            default:
                return;
        }
        m_nPointsLeft -= nChange;
        CExoString sPoints;
        sPoints.Format(m_sPointsLeft.CStr(), m_nPointsLeft);
        m_lblPointsLeft.m_cText.m_cParams.SetText(sPoints);
    }
}

// PC 0x00538AC0
void CPanelCharacterModelSelect::SwapRIMs()
{
    if (m_nPreviousStyle >= 0)
    {
        m_nPreviousStyle = -1;
    }
    if (m_nCurrentStyle >= 0)
    {
        const CExoString& sRIM = m_lStyles[m_nCurrentStyle].m_sRIM;
        if (g_pExoResMan->GetResourceImageFileState(sRIM) != 3)
        {
            g_pExoResMan->AddResourceImageFile(m_lStyles[m_nCurrentStyle].m_sRIM, FALSE, FALSE, TRUE);
        }
        if (m_pModel != NULL)
        {
            RepositionModel();
            m_pModel->RemoveAddInAnimations(NULL);
            m_pModel->LoadAddInAnimations(m_lStyles[m_nCurrentStyle].m_sModel.CStr(), 0);
            m_pModel->PlayAnimation("ready", 1.0f, 0, 0.0f, 0.5f, NULL);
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

// PC 0x00538480
void CPanelCharacterModelSelect::RepositionModel()
{
    if (m_pModel != NULL)
    {
        CGuiScene* pScene = m_cRoomView.GetScene();
        CRoom* pRoom = pScene->GetRooms();
        EXOASSERT(pRoom);
        m_pModel->SetPositionFar(pScene->GetModelAttachPoint(pRoom));
        m_pModel->SetOrientationFar(pScene->GetModelOrientation(pRoom));
    }
}

// PC 0x00538540
void CPanelCharacterModelSelect::MoveStatSelectTo(CGuiProgressBar& pbStat, float fTime)
{
    int nBorder = m_lblCurrentStat.m_cBorder.m_cParams.GetBorderDim();
    if (fTime < 0.0f)
    {
        fTime = 0.2f;
    }
    CGuiExtent cFrom = m_lblCurrentStat.m_cExtent;
    CGuiExtent cTo = pbStat.m_cExtent;
    cTo.m_nLeft -= nBorder;
    cTo.m_nTop -= nBorder;
    cTo.m_nWidth += 2 * nBorder;
    cTo.m_nHeight += 2 * nBorder;
    m_lblCurrentStat.m_cEventScheduler.AddEventMove(cFrom, cTo, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
    SetStat(m_nCurrentStat, 0);
}

// PC 0x0053A4F0
void CPanelCharacterModelSelect::OnLeft(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        switch (m_nStep)
        {
            case CUSTOM_STEP_STATS:
                g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
                SetStat(m_nCurrentStat, -1);
                break;
            case CUSTOM_STEP_STYLE:
                g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
                SetStyle(-1, FALSE);
                break;
        }
    }
}

void CPanelCharacterModelSelect::EndAnimationCallBack(CAurObject* pObject, char* sEvent, void* pData, void* pReserved)
{
    if (strcmp(sEvent, "doneexit") == 0)
    {
        ((CPanelCharacterModelSelect*)pData)->SwapRIMs();
    }
    else if (strncmp(sEvent, "done", 4) == 0)
    {
        ((CPanelCharacterModelSelect*)pData)->RepositionModel();
    }
}

void CPanelCharacterModelSelect::SetCurrentModel(int nCurrentModel)
{
    CExoString sModel;
    CExoString sShadowModel;
    C2DA* pAppearance = g_pRules->Get2DArrays()->GetAppearanceTable();
    pAppearance->GetCExoStringEntry(nCurrentModel, APPEARANCE_COLUMN_MODEL, &sModel);
    pAppearance->GetCExoStringEntry(nCurrentModel, APPEARANCE_COLUMN_SHADOW_MODEL, &sShadowModel);
    if (m_pModel != NULL && m_pCallBack != NULL)
    {
        m_pModel->DeregisterStringCallback(m_pCallBack);
    }
    CGuiScene* pScene = m_cRoomView.GetScene();
    pScene->RemoveModel(0, TRUE);
    m_pModel = pScene->AddModel(sModel, 0);
    m_pModel->GraftShadowModel(sShadowModel.CStr());
    m_pModel->PlayAnimation("pause", 1.0f, 97, 0.0f, 0.01f, NULL);
    CRoom* pRoom = pScene->GetRooms();
    EXOASSERT(pRoom);
    m_pModel->SetPositionFar(pScene->GetModelAttachPoint(pRoom));
    m_pModel->SetOrientationFar(pScene->GetModelOrientation(pRoom));
    CRoom* pCameraRoom = m_cRoomView.GetScene()->ActivateCameraParms();
    m_nReserved23552 = (int)pCameraRoom;
    CAurCamera* pCamera = pScene->m_pCamera;
    Vector vCamera(0.0f, 0.0f, 0.0f);
    if (pCameraRoom != NULL && pCameraRoom->m_pCameraParameters != NULL)
    {
        pCameraRoom->m_pCameraParameters->m_pBezierTrack->BezierGetPointOnCurve(0, 1.0f, &vCamera);
    }
    else
    {
        vCamera = pCamera->GetPosition();
    }
    m_cRoomView.GetScene()->PointCameraAtObject(m_pModel, 0.75f, &vCamera);
    m_pCallBack = m_pModel->RegisterStringCallBack(EndAnimationCallBack, "*", this, 10.0f, true);
}

// PC 0x00538C10
void CPanelCharacterModelSelect::SetupMode(eCustomSteps nStep, float fTime)
{
    if (fTime < 0.0f)
    {
        fTime = 0.1f;
    }
    switch (nStep)
    {
        case CUSTOM_STEP_STATS:
            m_lblStyle.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lbStyleDesc.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblLeftArrow.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblRightArrow.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblCurrentName.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblPower.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpeed.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblRange.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDefense.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpecial.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbPower.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbSpeed.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbRange.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbDefense.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbSpecial.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblStatsBG.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblPointsLeft.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblCurrentStat.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDPad.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDPadText.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblHealth.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblFocus.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblChi.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblHealthStat.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblFocusStat.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblChiStat.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbBody.m_cEventScheduler.AddEventMove(m_pbBody.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_BAR].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_BAR_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbMind.m_cEventScheduler.AddEventMove(m_pbMind.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbSpirit.m_cEventScheduler.AddEventMove(m_pbSpirit.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_BAR].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblBody.m_cEventScheduler.AddEventMove(m_lblBody.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblMind.m_cEventScheduler.AddEventMove(m_lblMind.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpirit.m_cEventScheduler.AddEventMove(m_lblSpirit.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblBodyStat.m_cEventScheduler.AddEventMove(m_lblBodyStat.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_STAT].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_STAT_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblMindStat.m_cEventScheduler.AddEventMove(m_lblMindStat.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_STAT].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_STAT_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpiritStat.m_cEventScheduler.AddEventMove(m_lblSpiritStat.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_STAT].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_STAT_STYLE].m_fTimeBack, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDesc.m_bEnabled = TRUE;
            break;
        case CUSTOM_STEP_STYLE:
            m_lblStatsBG.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblPointsLeft.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblCurrentStat.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDPad.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDPadText.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblHealth.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblFocus.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblChi.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblHealthStat.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblFocusStat.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblChiStat.AddEventFade(1.0f, 0.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbBody.m_cEventScheduler.AddEventMove(m_pbBody.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_BAR_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_BAR].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbMind.m_cEventScheduler.AddEventMove(m_pbMind.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_BAR].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbSpirit.m_cEventScheduler.AddEventMove(m_pbSpirit.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_BAR_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_BAR].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblBody.m_cEventScheduler.AddEventMove(m_lblBody.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblMind.m_cEventScheduler.AddEventMove(m_lblMind.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpirit.m_cEventScheduler.AddEventMove(m_lblSpirit.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblBodyStat.m_cEventScheduler.AddEventMove(m_lblBodyStat.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_STAT_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_BODY_STAT].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblMindStat.m_cEventScheduler.AddEventMove(m_lblMindStat.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_STAT_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_MIND_STAT].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpiritStat.m_cEventScheduler.AddEventMove(m_lblSpiritStat.m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_STAT_STYLE].m_cExtent, m_lMoves[CHAR_MODEL_MOVE_SPIRIT_STAT].m_fTimeAway, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblStyle.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lbStyleDesc.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblCurrentName.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblPower.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpeed.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblRange.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDefense.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblSpecial.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbPower.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbSpeed.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbRange.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbDefense.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_pbSpecial.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblLeftArrow.SetExtent(m_lMoves[CHAR_MODEL_MOVE_LEFT_ARROW_STYLE].m_cExtent);
            m_lblRightArrow.SetExtent(m_lMoves[CHAR_MODEL_MOVE_RIGHT_ARROW_STYLE].m_cExtent);
            m_lblLeftArrow.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblRightArrow.AddEventFade(0.0f, 1.0f, 0.05f, fTime, 0.0f, GUI_EVENT_TYPE_REPLACE);
            m_lblDesc.m_bEnabled = FALSE;
            break;
    }
}

void CPanelCharacterModelSelect::OnRStickSideMove(CGuiControl* pControl, long nParam)
{
    if (m_pManager->AsWarriorsManager()->GetModelView() != NULL)
    {
        if (nParam == 1)
        {
            m_pManager->AsWarriorsManager()->GetModelView()->SetAnimation((CPanelModelView::eCustomModelAnimation)5);
        }
        else if (nParam == -1)
        {
            m_pManager->AsWarriorsManager()->GetModelView()->SetAnimation((CPanelModelView::eCustomModelAnimation)4);
        }
    }
}

void CPanelCharacterModelSelect::SetCurrentName(CExoString& sCurrentName)
{
    m_lblCurrentName.m_cText.m_cParams.SetText(sCurrentName);
}

// PC 0x0053A700
void CPanelCharacterModelSelect::OnRight(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        switch (m_nStep)
        {
            case CUSTOM_STEP_STATS:
                g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
                SetStat(m_nCurrentStat, 1);
                break;
            case CUSTOM_STEP_STYLE:
                g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
                SetStyle(1, FALSE);
                break;
        }
    }
}

// PC 0x00538600
void CPanelCharacterModelSelect::OnRStickVertMove(CGuiControl* pControl, long nParam)
{
    if (nParam == -1 || nParam == -3)
    {
        m_lbStyleDesc.HandleInputEvent(GUIEVENT_DOWN, 1);
    }
    else if (nParam == 1 || nParam == 3)
    {
        m_lbStyleDesc.HandleInputEvent(GUIEVENT_UP, 1);
    }
}

// PC 0x00538660
void CPanelCharacterModelSelect::SetDescription(unsigned int nStrRef)
{
    m_lbStyleDesc.ClearItems();
    CGuiExtent cExtent = m_lbStyleDesc.m_cExtent;
    cExtent.m_nWidth -= m_lbStyleDesc.m_cScrollBar.m_cExtent.m_nWidth;
    m_lblStyleDesc.SetExtent(cExtent);
    m_lblStyleDesc.m_cText.m_cParams.SetStrRef(nStrRef);
    int nHeight = m_lblStyleDesc.m_cText.GetIdealHeight(-1);
    if (nHeight == 0)
    {
        nHeight = 1;
    }
    cExtent.m_nHeight = nHeight;
    m_lblStyleDesc.SetExtent(cExtent);
    CGuiControl* pControl = &m_lblStyleDesc;
    m_lbStyleDesc.AddControls(&pControl, 1, FALSE, FALSE, FALSE, TRUE);
    if (nHeight > m_lbStyleDesc.m_cExtent.m_nHeight)
    {
        m_lbStyleDesc.SetItemsOversized(TRUE);
    }
    else
    {
        m_lbStyleDesc.SetItemsOversized(FALSE);
    }
}

// PC 0x00538730
void CPanelCharacterModelSelect::PlaceModelView()
{
    CPanelModelView* pView = m_pManager->AsWarriorsManager()->GetModelView();
    if (pView == NULL)
    {
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_MODEL_VIEW, 0);
        pView = m_pManager->AsWarriorsManager()->GetModelView();
        pView->AddParentPanel(this);
    }
    if (pView->GetCurrentParent() == this)
    {
        pView->SetExtent(CGuiExtent(0, m_cExtent.m_nTop, m_cExtent.m_nLeft, m_cExtent.m_nHeight));
    }
}

void CPanelCharacterModelSelect::ShutdownAnimation()
{
    m_nPreviousStyle = m_nCurrentStyle;
    m_nCurrentStyle = -1;
    SwapRIMs();
}

// PC 0x0053A910
void CPanelCharacterModelSelect::LoadStyles()
{
    int nNumStyles = m_lStyles.num;
    if (nNumStyles > 0)
    {
        m_lStyles.num = 0;
    }
    CCombat* pCombat = g_pAppBase->GetCombat();
    C2DA* pStyles = g_pRules->Get2DArrays()->GetStyleSuperListTable();
    int nNumRows = pStyles->GetNumRows();
    int nCount = 0;
    CExoString sPath("HD0:\\Data\\");
    CExoString sModel;
    for (int nStyle = 0; nStyle < nNumRows; nStyle++)
    {
        BOOL bStarting;
        pStyles->GetINTEntry(nStyle, "StartingStyle", &bStarting);
        if (bStarting)
        {
            unsigned int nName = pCombat->GetCombatStyles()->m_cStyleTree.GetStyleGroup(nStyle) ? pCombat->GetCombatStyles()->m_cStyleTree.GetStyleGroup(nStyle)->m_nNameStrRef : 0;
            unsigned int nDescription = pCombat->GetCombatStyles()->m_cStyleTree.GetStyleGroup(nStyle) ? pCombat->GetCombatStyles()->m_cStyleTree.GetStyleGroup(nStyle)->m_nDescriptionStrRef : 0;
            sModel = g_pAppBase->GetCombat()->m_pCombatStyles->m_cStyleTree.m_pStyleGroups[nStyle].m_cStuntModel.GetResRefStr();
            m_lStyles.Add();
            m_lStyles[nCount].m_nNameStrRef = nName;
            m_lStyles[nCount].m_nDescriptionStrRef = nDescription;
            m_lStyles[nCount].m_nStyle = nStyle;
            m_lStyles[nCount].m_sModel = sModel;
            m_lStyles[nCount].m_sRIM = sPath + sModel;
            nCount++;
        }
    }
}

void CPanelCharacterModelSelect::StartupAnimation()
{
    m_nPreviousStyle = -1;
    m_nCurrentStyle = 0;
    SwapRIMs();
}

void CPanelCharacterModelSelect::OnLeftTrigger(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        switch (m_nStep)
        {
            case CUSTOM_STEP_STATS:
                g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
                SetStat(m_nCurrentStat, -1);
                break;
            case CUSTOM_STEP_STYLE:
                g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_THUMBSTICK_SCROLLING);
                SetStyle(-1, FALSE);
                break;
        }
    }
}
