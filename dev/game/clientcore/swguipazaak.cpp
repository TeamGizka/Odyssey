#include <aurlist.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

template List<unsigned long>::List(int);

#include "exobase.h"

#include "swguipazaak.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "partytables.h"
#include "guiingame.h"
#include "swguiingame.h"
#include "swguiingame.inl"
#include "nwccreature.h"
#include "nwtlktable.h"

BOOL g_bPazaakShowNPCSideDeck = FALSE;

#include <math.h>

#define PAZAAK_REFRESH_DISABLED 0

static inline void TracePazaakStateChange();
static inline void TracePazaakUiUpdate();
static inline void TracePazaak();

static inline void TracePazaakStateChange()
{
    TracePazaakUiUpdate();
}

static inline void TracePazaakUiUpdate()
{
    TracePazaak();
}

static inline void TracePazaak()
{
}

// Dead code: not in the PC executable
CSWGuiActivatedButton::CSWGuiActivatedButton()
{
    m_fFlashTimer = -1.0f;
#ifndef _XBOX
    m_bEnabled = 1;
#else
    m_bActivated = TRUE;
#endif
}

#ifndef _XBOX
inline void CSWGuiPazaakGame::CancelHandAction()
{
    m_nHandAction = 0;
    SetHandEnabled(FALSE);
}
#endif

inline CSWPazaak* CSWGuiPazaakGame::GetPazaak() { return m_pPazaak; }

static inline BOOL PazaakCardsDiffer(CPazaakCard cShown, CPazaakCard cCard)
{
    return cShown.m_nType != cCard.m_nType || cShown.m_bFlipped != cCard.m_bFlipped ||
           cShown.m_nValue != cCard.m_nValue;
}

static inline int PazaakCardValue(const CPazaakCard& cCard)
{
    return cCard.m_nValue;
}

#ifdef _XBOX
void CSWGuiPazaakGame::OnHandCardEntered(CSWGuiControl* pControl)  // Xbox 0x00096370
{
    RefreshDisplay();
}

BOOL CSWGuiPazaakStart::AddChosenCard(int nAvail)
{
    if (m_anAvailCount[nAvail] < 1)
    {
        return FALSE;
    }
    int nSlot;
    for (nSlot = 0; nSlot < ChosenCardCount; nSlot++)
    {
        if (m_aChosen[nSlot].m_nType < 0)
        {
            break;
        }
    }
    if (nSlot == ChosenCardCount)
    {
        return FALSE;
    }
    CPazaakCard cCard;
    cCard.m_nType = nAvail;
    m_aChosen[nSlot] = cCard;
    m_anAvailCount[nAvail]--;
    {
        CExoString sCount(m_anAvailCount[nAvail]);
        m_lblAvailCount[nAvail].m_cText.m_cParams.SetText(sCount);
    }
    CResRef cImage = m_cAvail[nAvail].m_cBorder.m_cParams.m_cFillImage;
    m_cChosen[nSlot].m_cBorder.m_cParams.SetFillImage(cImage, FALSE);
    CExoString sText = m_cAvail[nAvail].m_lblCard.m_cText.m_cParams.m_sText;
    m_cChosen[nSlot].m_lblCard.m_cText.m_cParams.SetText(sText);
    m_bSideDeckFull = TRUE;
    for (int i = 0; i < ChosenCardCount; i++)
    {
        int nType = m_aChosen[i].m_nType;
        if (nType < 0)
        {
            m_bSideDeckFull = FALSE;
            break;
        }
    }
    ShowDisabledButtons();
    return TRUE;
}

void CSWGuiWagerPopup::Draw(float fElapsed)  // Xbox 0x00095A40
{
    for (int i = m_lFlashLabels.num - 1; i >= 0; i--)
    {
        m_lFlashLabels[i].fTimer -= fElapsed;
        if (m_lFlashLabels[i].fTimer <= 0.0f)
        {
            m_lFlashLabels[i].pLabel->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
            m_lFlashLabels.DelIndex(i);
        }
    }
    CSWGuiPanel::Draw(fElapsed);
}

void CSWGuiWagerPopup::FlashArrow(CSWGuiLabel* pLabel)  // Xbox 0x00096B40
{
    int nCount = m_lFlashLabels.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_lFlashLabels[i].pLabel == pLabel)
        {
            m_lFlashLabels[i].fTimer = 0.25f;
            return;
        }
    }
    m_lFlashLabels.SetSize(nCount + 1);
    m_lFlashLabels[nCount].pLabel = pLabel;
    m_lFlashLabels[nCount].fTimer = 0.25f;
    pLabel->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_YELLOW;
}

void CSWGuiWagerPopup::HandleInputEvent(int nEvent, int nState)  // Xbox 0x00097F40
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            m_pStart->HandleWagerExit(m_nWager);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_pManager->RemovePanel(this);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(TRUE);
            pMessageBox->SetCallback(
                m_pStart, (CSWGuiHandler)&CSWGuiPazaakStart::HandleQuitDialog,
                NULL);
            pMessageBox->SetMessage(STRREF_PAZAAK_QUIT_FORFEIT);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            break;
        }
        case GUIEVENT_DPAD_LEFT:
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_RIGHT_STICK_DOWN:
        case GUIEVENT_RIGHT_STICK_LEFT:
        case GUIEVENT_LEFT_STICK_DOWN:
        case GUIEVENT_LEFT_STICK_LEFT:
            if (m_nWager > 1)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                m_nWager--;
                UpdateWagerText();
                FlashArrow(&m_lblLess);
            }
            break;
        case GUIEVENT_DPAD_RIGHT:
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_RIGHT_STICK_UP:
        case GUIEVENT_RIGHT_STICK_RIGHT:
        case GUIEVENT_LEFT_STICK_UP:
        case GUIEVENT_LEFT_STICK_RIGHT:
            if (m_nWager < m_nMaxWager)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                m_nWager++;
                UpdateWagerText();
                FlashArrow(&m_lblMore);
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x006D2F50 GOG 0x006D2CE0 Xbox 0x00095390
inline void CSWPazaak::DrawPlayerCard()
{
    m_cPlayer.AddGameCard(DrawCard());
}
// PC 0x006D2F90 GOG 0x006D2D20 Xbox 0x000953D0
inline int CSWPazaak::AIPlayNPCTurn()
{
    m_nAIState = PlayAITurn(m_cOpponent, m_cPlayer, m_nAIState);
    return m_nAIState;
}
// PC 0x006D2FC0 GOG 0x006D2D50
inline void CSWGuiWagerPopup::HandleButtonLess(CSWGuiControl* pControl)
{
    HandleInputEvent(GUIEVENT_DPAD_LEFT, 1);
}
// PC 0x006D2FD0 GOG 0x006D2D60
inline void CSWGuiWagerPopup::HandleButtonMore(CSWGuiControl* pControl)
{
    HandleInputEvent(GUIEVENT_DPAD_RIGHT, 1);
}
// PC 0x006D2FE0 GOG 0x006D2D70
inline void CSWGuiWagerPopup::HandleButtonWager(CSWGuiControl* pControl)
{
    HandleInputEvent(GUIEVENT_START_BUTTON, 1);
}
#ifdef _XBOX
// Xbox 0x00095360
CPazaakCard CSWPazaak::GetPlayerSidedeckCard(int nIndex)
{
    return m_cPlayer.m_aSideDeck[nIndex];
}
#endif

// PC 0x006D2FF0 GOG 0x006D2BE0 Xbox 0x00095270
inline void CSWGuiActivatedButton::ActivateLabel(const Vector& vColor)
{
    m_fFlashTimer = 0.8f;
    m_vFlashColor = vColor;
}
// PC 0x006D3020 GOG 0x006D2D80 Xbox 0x00095400
void CSWGuiActivatedButton::Draw(float fElapsed)
{
    if (m_fFlashTimer >= 0.0f)
    {
#ifdef _XBOX
        Vector vColor = CGuiInGame::DISABLED_TEXT;
        float fTime = m_fFlashTimer - fElapsed;
#else
        float fTime = m_fFlashTimer - fElapsed;
        Vector vColor = CGuiInGame::DISABLED_TEXT;
#endif
        m_fFlashTimer = fTime;
        if (fTime < 0.0f)
        {
#ifndef _XBOX
            if (m_bEnabled)
            {
                vColor = CGuiInGame::COLOR_PAZAAK_GOLD;
            }
#else
            if (m_bActivated)
            {
                vColor = CGuiInGame::COLOR_PAZAAK_GOLD;
            }
#endif
        }
        else
        {
            float fSin = (float)sin(fTime * 23.561945f);
            float fBlend = (fSin + 1.0f) * 0.5f;
#ifdef _XBOX
            float fInverse = 1.0f - fBlend;
            Vector vDim(vColor.m_fX * fInverse,
                        vColor.m_fY * fInverse,
                        (1.0f - fBlend) * vColor.m_fZ);
#else
            Vector vDim(vColor.m_fX * (1.0f - fBlend),
                        vColor.m_fY * (1.0f - fBlend),
                        (1.0f - fBlend) * vColor.m_fZ);
#endif
            Vector vFlash(m_vFlashColor.m_fX * fBlend,
                          m_vFlashColor.m_fY * fBlend,
                          m_vFlashColor.m_fZ * fBlend);
            vColor = Vector(vDim.m_fX + vFlash.m_fX, vDim.m_fY + vFlash.m_fY,
                            vDim.m_fZ + vFlash.m_fZ);
        }
        m_cText.m_cParams.SetColor(vColor);
#ifndef _XBOX
        m_cBorder.m_cParams.m_vColor = vColor;
#endif
    }
#ifdef _XBOX
    CSWGuiLabel::Draw(fElapsed);
#else
    CSWGuiButton::Draw(fElapsed);
#endif
}

#ifndef _XBOX
void CSWGuiActivatedButton::SetEnabled(BOOL bEnabled)  // PC 0x006D3160 GOG 0x006D2EC0
{
    CSWGuiButton::SetEnabled(bEnabled);
    if (m_fFlashTimer < 0.0f)
    {
        Vector* pColor = &CGuiInGame::COLOR_PAZAAK_GOLD;
        if (!m_bEnabled)
        {
            pColor = &CGuiInGame::DISABLED_TEXT;
        }
        m_cText.m_cParams.SetColor(*pColor);
        BOOL bHilight = m_bEnabled;
        m_cBorder.m_cParams.m_vColor =
            bHilight ? CGuiInGame::COLOR_PAZAAK_GOLD : CGuiInGame::DISABLED_TEXT;
        SetActive(bHilight && this == g_pGuiMan->m_pMouseOverControl);
    }
}
#else
inline void CSWGuiActivatedButton::SetActivated(BOOL bActivated)
{
    if (m_fFlashTimer < 0.0f)
    {
        m_cText.m_cParams.SetColor(m_bActivated ? CGuiInGame::COLOR_PAZAAK_GOLD
                                                : CGuiInGame::DISABLED_TEXT);
    }
}
#endif
// PC 0x006D3200 GOG 0x006D2F60 Xbox 0x00095540
void CSWGuiPazaakCard::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    CSWGuiButton::Load(pGFF, cStruct);
    m_cHilite.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
}
// PC 0x006D3230 GOG 0x006D2F90 Xbox 0x00095570
void CSWGuiPazaakCard::SetCard(CPazaakCard cCard)
{
    static char* s_pszCardLabels[33] = {"+1",
                                       "+2",
                                       "+3",
                                       "+4",
                                       "+5",
                                       "+6",
                                       "-1",
                                       "-2",
                                       "-3",
                                       "-4",
                                       "-5",
                                       "-6",
                                       "\xB1"
                                       "1",
                                       "\xB1"
                                       "2",
                                       "\xB1"
                                       "3",
                                       "\xB1"
                                       "4",
                                       "\xB1"
                                       "5",
                                       "\xB1"
                                       "6",
                                       "\xB1"
                                       "1T",
                                       "D",
                                       "2|4",
                                       "3|6",
                                       "\xB1"
                                       "1|2",
                                       "1",
                                       "2",
                                       "3",
                                       "4",
                                       "5",
                                       "6",
                                       "7",
                                       "8",
                                       "9",
                                       "10"};

    m_cCard = cCard;
    if (cCard.m_nType >= 0 && cCard.m_nType < 33)
    {
        if (cCard.m_nType >= CPazaakCard::CARD_TYPE_TIEBREAKER &&
            cCard.m_nType < CPazaakCard::CARD_TYPE_DECK_BASE)
        {
            CExoString sText;
            if (cCard.m_nType == CPazaakCard::CARD_TYPE_TIEBREAKER)
            {
                if (cCard.m_bFlipped)
                {
                    sText = "-1T";
                }
                else
                {
                    sText = "+1T";
                }
            }
            else if (cCard.m_nType == CPazaakCard::CARD_TYPE_DOUBLE)
            {
                if (cCard.GetCardValue() != 0)
                {
                    sText.Format("%d", cCard.GetCardValue());
                }
                else
                {
                    sText = "D";
                }
            }
            else if (cCard.m_nType == CPazaakCard::CARD_TYPE_FLIP_2_4)
            {
                if (cCard.m_nValue != 0)
                {
                    sText = "0";
                }
                else
                {
                    sText = "2&4";
                }
            }
            else if (cCard.m_nType == CPazaakCard::CARD_TYPE_FLIP_3_6)
            {
                if (cCard.m_nValue != 0)
                {
                    sText = "0";
                }
                else
                {
                    sText = "3&6";
                }
            }
            else if (cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2)
            {
                sText.Format("%d", cCard.GetCardValue());
            }
            m_lblCard.m_cText.m_cParams.SetText(sText);
        }
        else if (cCard.m_nValue != 0)
        {
            CExoString sText;
            sText.Format("%d", cCard.m_nValue);
            m_lblCard.m_cText.m_cParams.SetText(sText);
        }
        else if (cCard.m_nType >= CPazaakCard::CARD_TYPE_FLIPPABLE_BASE &&
                 cCard.m_nType < CPazaakCard::CARD_TYPE_TIEBREAKER)
        {
            if (cCard.m_bFlipped)
            {
                m_lblCard.m_cText.m_cParams.SetText(s_pszCardLabels[cCard.m_nType - 6]);
            }
            else
            {
                m_lblCard.m_cText.m_cParams.SetText(s_pszCardLabels[cCard.m_nType - 12]);
            }
        }
        else
        {
            m_lblCard.m_cText.m_cParams.SetText(s_pszCardLabels[cCard.m_nType]);
        }
    }
    else
    {
        m_lblCard.m_cText.m_cParams.SetText("");
    }

    CResRef cImage;
    switch (cCard.m_nType)
    {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
#ifdef _XBOX
        cImage = "PCARDS_POS_X";
#else
        cImage = "PCARDS_POS_P";
#endif
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
#ifdef _XBOX
        cImage = "PCARDS_NEG_X";
#else
        cImage = "PCARDS_NEG_P";
#endif
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
        if (cCard.m_bFlipped)
        {
#ifdef _XBOX
            cImage = "PCARDS_DBLNEG_X";
#else
            cImage = "PCARDS_DBLNEG_P";
#endif
        }
        else
        {
#ifdef _XBOX
            cImage = "PCARDS_DBLPOS_X";
#else
            cImage = "PCARDS_DBLPOS_P";
#endif
        }
        break;
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
#ifdef _XBOX
        cImage = "PCARDS_GOLD_X";
#else
        cImage = "PCARDS_GOLD_P";
#endif
        break;
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
#ifdef _XBOX
        cImage = "PCARDS_GENERIC_X";
#else
        cImage = "PCARDS_GENERIC_P";
#endif
        break;
    case -1:
        cImage = "";
        break;
    default:
#ifdef _XBOX
        cImage = "PCARDS_BACK_X";
#else
        cImage = "PCARDS_BACK_P";
#endif
        break;
    }
    m_cBorder.m_cParams.SetFillImage(cImage, FALSE);
}
// PC 0x006D3580 GOG 0x006D2C10 Xbox 0x000952A0
void CSWGuiPazaakCard::Draw(float fElapsed)
{
    if (m_bActive)
    {
        m_cBorder.Draw(fElapsed);
        m_cHilite.Draw(fElapsed);
        return;
    }
    CSWGuiButton::Draw(fElapsed);
}

#ifndef _XBOX
void CSWGuiPazaakCard::DrawDragDrop(int nX, int nY)  // PC 0x006D35C0 GOG 0x006D32E0
{
#ifndef _XBOX
    if (g_pGuiMan->m_pMouseCapture == this &&
        g_pGuiMan->m_nMouseCaptureType == 1)
#else
    if (0)
#endif
    {
        CSWGuiExtent cBorderOrig = m_cBorder.m_cExtent;
        CSWGuiExtent cBorderDrag = m_cBorder.m_cExtent;
        cBorderDrag.m_nLeft = nX - cBorderDrag.m_nWidth / 2;
        cBorderDrag.m_nTop = nY - cBorderDrag.m_nHeight / 2;
        m_cBorder.SetExtent(cBorderDrag);
        m_cBorder.Draw(0.0f);
        CSWGuiExtent cLabelOrig = m_lblCard.m_cExtent;
        CSWGuiExtent cLabelDrag = m_lblCard.m_cExtent;
        cLabelDrag.m_nLeft += cBorderDrag.m_nLeft - cBorderOrig.m_nLeft;
        cLabelDrag.m_nTop += cBorderDrag.m_nTop - cBorderOrig.m_nTop;
        m_lblCard.SetExtent(cLabelDrag);
        m_lblCard.Draw(0.0f);
        m_lblCard.SetExtent(cLabelOrig);
        m_cBorder.SetExtent(cBorderOrig);
    }
    else
    {
#ifndef _XBOX
        g_pGuiMan->m_pDragControl = NULL;
#endif
    }
}
#endif

// PC 0x006D3700 GOG 0x006D2C50 Xbox 0x000952E0
void CSWGuiPazaakCard::HandleInputEvent(int nEvent, int nState)
{
#ifndef _XBOX
    if (nEvent == GUIEVENT_A_BUTTON)
#endif
    {
        return CSWGuiNavigable::HandleInputEvent(nEvent, nState);
    }
#ifndef _XBOX
    return CSWGuiButton::HandleInputEvent(nEvent, nState);
#endif
}
#ifndef _XBOX
// PC 0x006D3720 GOG 0x006D3420
void CSWGuiPazaakCard::HandleLMouseDown()
{
#ifndef _XBOX
    m_nDownX = g_pGuiMan->m_nMouseX;
    m_nDownY = g_pGuiMan->m_nMouseY;
#endif
    CSWGuiControl::HandleLMouseDown();
}
// PC 0x006D3740 GOG 0x006D3440
int CSWGuiPazaakCard::HandleMouseCapturedMovement(int nX, int nY)
{
#ifndef _XBOX
    if (m_bDraggable && g_pGuiMan->m_nMouseCaptureType == 1 &&
        g_pGuiMan->m_pDragControl != this &&
        *m_cBorder.m_cParams.m_cFillImage.GetResRef() != 0 &&
        (abs(nX - m_nDownX) > 12 || abs(nY - m_nDownY) > 12))
    {
        g_pGuiMan->m_pDragControl = this;
    }
#endif
    return 0;
}
// PC 0x006D37B0 GOG 0x006D34B0
void CSWGuiPazaakCard::HandleLMouseUp()
{
#ifndef _XBOX
    if (g_pGuiMan->m_pDragControl == this)
    {
        g_pGuiMan->m_pDragControl = NULL;
        HandleInputEvent(EVENT_CARD_DROP, 1);
        g_pGuiMan->ReleaseMouse(this);
        HandleLoseMouseFocus();
        return;
    }
#endif
    CSWGuiControl::HandleLMouseUp();
}
#endif
// PC 0x006D37F0 GOG 0x006D34F0 Xbox 0x00095860
void CSWGuiTutorial::PlaceRightOf(CSWGuiControl* pControl)
{
    CSWGuiExtent cExtent = pControl->m_cExtent;
#ifndef _XBOX
    CSWGuiControl* pParent = (CSWGuiControl*)pControl->m_pOwner;
#endif
    int nRight = cExtent.m_nLeft + cExtent.m_nWidth;
    int nCenter = cExtent.m_nTop + cExtent.m_nHeight / 2;
#ifndef _XBOX
    if (pParent != NULL)
    {
        CSWGuiPanel* pPanel = pParent->AsSWGuiPanel();
        if (pPanel != NULL)
        {
            pPanel->GetExtentAccountingForPanelOffset(&cExtent);
        }
        nRight += cExtent.m_nLeft;
        nCenter += cExtent.m_nTop;
    }
#endif
    cExtent = m_cExtent;
    cExtent.m_nLeft = nRight;
    cExtent.m_nTop = nCenter - cExtent.m_nHeight / 2;
    SetExtent(cExtent);
}
// PC 0x006D38A0 GOG 0x006D35A0 Xbox 0x000958D0
void CSWGuiTutorial::PlaceAbove(CSWGuiControl* pControl)
{
#ifndef _XBOX
    m_pPlacedAbove = pControl;
#endif
    CSWGuiExtent cExtent = pControl->m_cExtent;
#ifndef _XBOX
    CSWGuiControl* pParent = (CSWGuiControl*)pControl->m_pOwner;
#endif
    int nLeft = cExtent.m_nLeft;
    int nTop = cExtent.m_nTop;
#ifndef _XBOX
    if (pParent != NULL)
    {
        CSWGuiPanel* pPanel = pParent->AsSWGuiPanel();
        if (pPanel != NULL)
        {
            pPanel->GetExtentAccountingForPanelOffset(&cExtent);
        }
        nLeft += cExtent.m_nLeft;
        nTop += cExtent.m_nTop;
    }
#endif
    cExtent = m_cExtent;
    cExtent.m_nLeft = nLeft;
    cExtent.m_nTop = nTop - cExtent.m_nHeight;
    SetExtent(cExtent);
}

// Dead code: not in the PC executable
unsigned long CSWGuiTutorial::GetHelpText()
{
    if (m_nHelpIndex < m_lHelp.m_nCount)
    {
        return m_lHelp[m_nHelpIndex];
    }
    return 0;
}
void CSWGuiWagerPopup::UpdateWagerText()  // PC 0x006D3940 GOG 0x006D3720 Xbox 0x00095A00
{
    CExoString sWager(m_nWager);
    m_lblWagerval.m_cText.m_cParams.SetText(sWager);
}
#ifndef _XBOX
// PC 0x006D39B0
void CSWGuiWagerPopup::Draw(float fElapsed)
{
    CSWGuiPanel::Draw(fElapsed);
}
#endif
// PC 0x006D39C0 GOG 0x006D3790 Xbox 0x00095AF0
void CSWGuiPazaakStart::HandleWagerExit(int nWager)
{
    m_pPazaak->m_nWager = nWager;
    SetActiveControl(&m_cAvail[0], FALSE);
}
void CSWGuiPazaakStart::HandleQuitDialog(CSWGuiControl* pControl)  // PC 0x006D39E0 GOG 0x006D37B0 Xbox 0x00095B80
{
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->m_pMessageBox->m_bAccepted)
    {
        if (m_pManager->PanelExists(m_pWagerPopup))
        {
            m_pManager->RemovePanel(m_pWagerPopup);
        }
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        CSWPazaak* pPazaak = m_pPazaak;
        g_pAppManager->GetClientExoApp()->EndPazaakGame(0, pPazaak->m_nWager, FALSE,
                                                      pPazaak->m_oidOpponent);
    }
}
// PC 0x006D3A60 GOG 0x006D3830
BOOL CSWGuiPazaakStart::IsLeftSideActive()
{
    int nIndex = m_pActiveControl->m_nID;
    if (nIndex >= 0 && nIndex < AvailCardCount)
    {
        return m_pActiveControl == &m_cAvail[nIndex];
    }
    return FALSE;
}
// PC 0x006D3A90 GOG 0x006D3860
BOOL CSWGuiPazaakStart::IsRightSideActive()
{
    int nIndex = m_pActiveControl->m_nID;
    if (nIndex >= 0 && nIndex < 10)
    {
        return m_pActiveControl == &m_cChosen[nIndex];
    }
    return FALSE;
}
// PC 0x006D3AC0 GOG 0x006D3890 Xbox 0x00095CD0
int CSWGuiPazaakGame::RefreshDisplay()
{
    if (PAZAAK_REFRESH_DISABLED)
    {
        return 0;
    }
    EXOLOG("RefreshDisplay %d %d %d", m_nState, GetPazaak()->m_cPlayer.m_bStanding,
           GetPazaak()->m_cOpponent.m_bStanding);
    BOOL bPlayerChanged = FALSE;
    BOOL bNpcChanged = FALSE;
    BOOL bPlayerStand = GetPazaak()->m_cPlayer.m_bStanding;
    BOOL bNpcStand = GetPazaak()->m_cOpponent.m_bStanding;
    if (m_nState >= 10)
    {
        bPlayerStand = FALSE;
        bNpcStand = FALSE;
    }
    CPazaakCard cCard;
    for (int i = 0; i < 9; i++)
    {
        cCard = GetPazaak()->m_cPlayer.m_aBoard[i];
        if (PazaakCardsDiffer(m_cPlayerBoard[i].m_cCard, cCard) || PazaakCardValue(cCard) != 0)
        {
            m_cPlayerBoard[i].SetCard(cCard);
            bPlayerChanged = TRUE;
        }
        m_cPlayerBoard[i].SetDimmed(bPlayerStand);

        cCard = GetPazaak()->m_cOpponent.m_aBoard[i];
        if (PazaakCardsDiffer(m_cNpcBoard[i].m_cCard, cCard))
        {
            m_cNpcBoard[i].SetCard(cCard);
            bNpcChanged = TRUE;
        }
        m_cNpcBoard[i].SetDimmed(bNpcStand);
    }

#ifndef _XBOX
    BOOL bAnyCard = FALSE;
    BOOL bAnyFlip = FALSE;
    BOOL bAnyChange = FALSE;
#endif
    for (int i = 0; i < 4; i++)
    {
        cCard = GetPazaak()->m_cPlayer.m_aSideDeck[i];
#ifndef _XBOX
        bAnyFlip = bAnyFlip || cCard.IsFlippable() ||
                   cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2;
        bAnyChange = bAnyChange || cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2;
#endif
        if (PazaakCardsDiffer(m_cPlayerHand[i].m_cCard, cCard))
        {
            m_cPlayerHand[i].SetCard(cCard);
#ifndef _XBOX
            m_btnFlip[i].SetEnabled(cCard.IsFlippable() ||
                                    cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2);
            m_btnFlip[i].SetShown(cCard.IsFlippable() ||
                                  cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2);
            m_btnChange[i].SetShown(cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2);
#endif
        }
#ifndef _XBOX
        m_cPlayerHand[i].SetDimmed(m_nState != 3);
        CPazaakCard cShown = m_cPlayerHand[i].m_cCard;
        if (cShown.m_nType >= 0)
        {
            bAnyCard = TRUE;
        }
#endif
        cCard = GetPazaak()->m_cOpponent.m_aSideDeck[i];
        if (!g_bPazaakShowNPCSideDeck)
        {
            if (cCard.m_nType >= 0)
            {
                cCard = CPazaakCard(-2);
            }
            if (PazaakCardsDiffer(m_cNpcHand[i].m_cCard, cCard))
            {
                m_cNpcHand[i].SetCard(cCard);
            }
        }
        else
        {
            if (PazaakCardsDiffer(m_cNpcHand[i].m_cCard, cCard))
            {
                m_cNpcHand[i].SetCard(cCard);
            }
        }
    }
#ifndef _XBOX
    m_lblFlipIcon.SetShown(bAnyFlip);
    m_lblFlipLegend.SetShown(bAnyFlip);
    m_lblChangeIcon.SetShown(bAnyChange);
    m_lblChangeLegend.SetShown(bAnyChange);
#endif
    if (bPlayerChanged)
    {
        CExoString sTotal(GetPazaak()->GetPlayerTotal());
        m_lblPlayerTotal.m_cText.m_cParams.SetText(sTotal);
    }
    if (bNpcChanged)
    {
        CExoString sTotal(GetPazaak()->GetOpponentTotal());
        m_lblNpcTotal.m_cText.m_cParams.SetText(sTotal);
    }
    if (m_nState == 10)
    {
        int nPlayerWin = GetPazaak()->m_cPlayer.m_nWins - 1;
        if (nPlayerWin >= 0 && nPlayerWin < 3)
        {
#ifdef _XBOX
#ifdef _XBOX
            m_lblPlayerScore[nPlayerWin].m_cBorder.m_cParams.SetFillImage("pz_rounds_on", FALSE);
#else
            m_lblPlayerScore[nPlayerWin].m_cBorder.m_cParams.SetFillImage("lbl_winmark02", FALSE);
#endif
#else
            CResRef cMark("pz_rounds_on");
            m_lblPlayerScore[nPlayerWin].m_cBorder.m_cParams.SetFillImage(cMark,
                                                                          FALSE);
#endif
        }
        int nNpcWin = GetPazaak()->m_cOpponent.m_nWins - 1;
        if (nNpcWin >= 0 && nNpcWin < 3)
        {
#ifdef _XBOX
#ifdef _XBOX
            m_lblNpcScore[nNpcWin].m_cBorder.m_cParams.SetFillImage("pz_rounds_on", FALSE);
#else
            m_lblNpcScore[nNpcWin].m_cBorder.m_cParams.SetFillImage("lbl_winmark02", FALSE);
#endif
#else
            CResRef cMark("pz_rounds_on");
            m_lblNpcScore[nNpcWin].m_cBorder.m_cParams.SetFillImage(cMark, FALSE);
#endif
        }
    }
#ifdef _XBOX
    m_btnX.SetActivated(m_nState == 3 && m_pActiveControl != NULL);
    BOOL bFlip = FALSE;
    BOOL bChange = FALSE;
    if (m_pActiveControl != NULL)
    {
        int nCard = m_pActiveControl->m_nID;
        if (nCard >= 0 && nCard < 4 &&
            m_pActiveControl == &m_cPlayerHand[nCard])
        {
            CPazaakCard cFlip = GetPazaak()->m_cPlayer.m_aSideDeck[nCard];
            bFlip = cFlip.m_nType >= 12 && cFlip.m_nType < 18;
            bChange = cFlip.m_nType == 22;
        }
    }
    m_btnBlack.SetActivated(bFlip);
    m_btnWhite.SetActivated(bChange);
    BOOL bContinue = !GetPazaak()->m_cPlayer.m_bStanding &&
                    (m_nState == 3 || m_nState == 4);
    m_btnContinue.SetActivated(bContinue);
    m_btnStand.SetActivated(bContinue);
#else
    m_btnX.SetEnabled(m_nState == 3 && m_pActiveControl != NULL &&
                      m_nHandAction == 0 && bAnyCard);
    m_btnBlack.SetEnabled(bAnyCard && m_nHandAction == 0);
    BOOL bContinue = !GetPazaak()->m_cPlayer.m_bStanding &&
                    (m_nState == 3 || m_nState == 4) && m_nHandAction == 0;
    m_btnContinue.SetEnabled(bContinue);
    m_btnStand.SetEnabled(bContinue);
#endif
}
// PC 0x006D41E0 GOG 0x006D3FB0 Xbox 0x000961E0
void CSWGuiPazaakGame::ReconnectSidedeckButtons()
{
    BOOL bActiveEmptied = FALSE;
    int nLastCard = -1;
    for (int i = 3; i >= 0; i--)
    {
        m_cPlayerHand[i].SetMoveToControl(0, NULL);
        m_cPlayerHand[i].SetMoveToControl(2, NULL);
        CPazaakCard cCard = m_cPlayerHand[i].m_cCard;
        if (cCard.m_nType >= 0)
        {
            nLastCard = i;
        }
    }
    for (int i = 3; i >= 0; i--)
    {
        CPazaakCard cCard = m_cPlayerHand[i].m_cCard;
        if (cCard.m_nType < 0)
        {
            if (m_pActiveControl == &m_cPlayerHand[i])
            {
                bActiveEmptied = TRUE;
            }
        }
        else
        {
            if (nLastCard >= 0)
            {
                m_cPlayerHand[i].SetMoveToControl(3, &m_cPlayerHand[nLastCard]);
                m_cPlayerHand[nLastCard].SetMoveToControl(1, &m_cPlayerHand[i]);
            }
            nLastCard = i;
        }
    }
#ifdef _XBOX
    if (bActiveEmptied != FALSE)
#else
    if (bActiveEmptied && m_nHandAction != 0)
#endif
    {
        if (nLastCard >= 0)
        {
            SetActiveControl(&m_cPlayerHand[nLastCard], FALSE);
        }
        else
        {
            SetActiveControl(NULL, FALSE);
        }
    }
}
// PC 0x006D4310 GOG 0x006D40E0 Xbox 0x00096310
void CSWGuiPazaakGame::HandleQuitDialog(CSWGuiControl* pControl)
{
    if (g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->m_pMessageBox->m_bAccepted)
    {
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        g_pAppManager->GetClientExoApp()->EndPazaakGame(0, m_pPazaak->m_nWager, FALSE,
                                                      m_pPazaak->m_oidOpponent);
    }
}

#ifndef _XBOX
int CSWGuiPazaakGame::SetHandEnabled(BOOL bEnabled)  // PC 0x006D4370 GOG 0x006D4140
{
    for (int i = 3; i >= 0; i--)
    {
        CPazaakCard cCard = m_cPlayerHand[i].m_cCard;
        if (cCard.m_nType >= 0)
        {
            m_cPlayerHand[i].m_bSelectable = bEnabled;
        }
        else
        {
            m_cPlayerHand[i].m_bSelectable = FALSE;
        }
    }
    m_btnContinue.SetEnabled(bEnabled == FALSE);
    m_btnStand.SetEnabled(bEnabled == FALSE);
    m_btnX.SetEnabled(bEnabled == FALSE);
    m_btnBlack.SetEnabled(bEnabled == FALSE);
    return RefreshDisplay();
}
// PC 0x006D4420 GOG 0x006D41F0
void CSWGuiPazaakGame::HandleXButton(CSWGuiControl* pControl)
{
    if (pControl == NULL || pControl->m_bSelected)
    {
        m_nHandAction = 1;
        SetHandEnabled(TRUE);
    }
}
// PC 0x006D4450 GOG 0x006D4220
void CSWGuiPazaakGame::HandleBlackButton(CSWGuiControl* pControl)
{
    if (pControl == NULL || pControl->m_bSelected)
    {
        m_nHandAction = 2;
        SetHandEnabled(TRUE);
    }
}
// PC 0x006D4480 GOG 0x006D4250
void CSWGuiPazaakGame::HandleFlipHandCard()
{
    if (m_pActiveControl != NULL)
    {
        int nCard = m_pActiveControl->m_nID;
        if (nCard >= 0 && nCard < 4 &&
            m_pActiveControl == &m_cPlayerHand[nCard])
        {
            CPazaakCard cCard = GetPazaak()->m_cPlayer.m_aSideDeck[nCard];
            if (cCard.IsFlippable() || cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2)
            {
                m_btnBlack.ActivateLabel(CGuiInGame::COLOR_CYAN);
                m_pPazaak->m_cPlayer.m_aSideDeck[nCard].m_bFlipped =
                    m_pPazaak->m_cPlayer.m_aSideDeck[nCard].m_bFlipped == FALSE;
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                RefreshDisplay();
            }
        }
    }
}
// PC 0x006D4530 GOG 0x006D4300
void CSWGuiPazaakGame::HandleChangeHandCard()
{
    if (m_pActiveControl != NULL)
    {
        int nCard = m_pActiveControl->m_nID;
        if (nCard >= 0 && nCard < 4 &&
            m_pActiveControl == &m_cPlayerHand[nCard])
        {
            CPazaakCard cCard = GetPazaak()->m_cPlayer.m_aSideDeck[nCard];
            if (cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2)
            {
                m_pPazaak->m_cPlayer.m_aSideDeck[nCard].m_nValue =
                    (cCard.m_nValue == 1 || cCard.m_nValue == 0) ? 2 : 1;
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                RefreshDisplay();
            }
        }
    }
}
// PC 0x006D45C0 GOG 0x006D4390
void CSWGuiPazaakGame::HandleHandCardRightClick(CSWGuiControl* pControl)
{
    if (pControl != NULL)
    {
        CSWGuiControl* pOldActive = m_pActiveControl;
        m_pActiveControl = pControl;
        HandleFlipHandCard();
        m_pActiveControl = pOldActive;
    }
}
// PC 0x006D45E0 GOG 0x006D43B0
void CSWGuiPazaakGame::HandleFlipButtons(CSWGuiControl* pControl)
{
    CSWGuiControl* pOldActive = m_pActiveControl;
    m_pActiveControl = &m_cPlayerHand[pControl->m_nID];
    HandleFlipHandCard();
    m_pActiveControl = pOldActive;
}
// PC 0x006D4610 GOG 0x006D43E0
void CSWGuiPazaakGame::HandleChangeButtons(CSWGuiControl* pControl)
{
    CSWGuiControl* pOldActive = m_pActiveControl;
    m_pActiveControl = &m_cPlayerHand[pControl->m_nID];
    HandleChangeHandCard();
    m_pActiveControl = pOldActive;
}
// PC 0x006D4640 GOG 0x006D4410
void CSWGuiPazaakGame::HandleForfeitButton(CSWGuiControl* pControl)
{
    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
    CSWGuiMessageBox* pMessageBox =
        g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
    pMessageBox->SetAllowCancel(TRUE);
    pMessageBox->SetCallback(
        this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleQuitDialog, NULL);
    pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                  CGuiInGame::COLOR_NEW_HIGHLIGHT);
    pMessageBox->SetMessage(STRREF_PAZAAK_CONFIRM_FORFEIT);
    m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
}
#endif
// PC 0x006D46E0 GOG 0x006D44B0 Xbox 0x000992B0
CSWGuiPazaakCard::CSWGuiPazaakCard()
{
#ifndef _XBOX
    m_bDraggable = TRUE;
    m_bSelectable = TRUE;
#endif
    m_cCard = CPazaakCard(-1);
    CSWGuiLabel* pLabel = &m_lblCard;
#ifndef _XBOX
    pLabel->m_bIgnoreMouse = 1;
#endif
}
#ifndef _XBOX
CSWGuiPazaakCard::~CSWGuiPazaakCard()  // PC 0x006D47A0 GOG 0x006D4570
{
#ifndef _XBOX
    if (g_pGuiMan->m_pDragControl == this)
    {
        g_pGuiMan->m_pDragControl = NULL;
    }
#endif
}
#endif
#ifndef _XBOX
#endif


CSWGuiTutorial::CSWGuiTutorial(CSWGuiManager* pManager)  // PC 0x006D5310 GOG 0x006D45E0
    : CSWGuiMessageBox(pManager), m_lHelp(0)
{
    TracePazaakStateChange();
#ifdef _XBOX
    m_bEnabled = TRUE;
    m_nHelpIndex = 0;
#else
    m_nHelpIndex = 0;
    m_pPlacedAbove = NULL;
    m_bEnabled = TRUE;
#endif
}
// PC 0x006D4870 GOG 0x006D3640 Xbox 0x00095930
void CSWGuiTutorial::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
#ifndef _XBOX
        case SWGUI_MESSAGEEVENT_OK:
#endif
            if (m_nHelpIndex < m_lHelp.m_nCount - 1)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                m_nHelpIndex++;
                SetAllowCancel(TRUE);
                SetMessage(m_lHelp[m_nHelpIndex]);
#ifndef _XBOX
                if (m_pPlacedAbove != NULL)
                {
                    PlaceAbove(m_pPlacedAbove);
                }
#endif
                return;
            }
            break;
        case GUIEVENT_B_BUTTON:
#ifndef _XBOX
        case GUIEVENT_BACK_BUTTON:
        case SWGUI_MESSAGEEVENT_CANCEL:
#endif
            if (m_nHelpIndex > 0)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                if (--m_nHelpIndex == 0)
                {
                    SetAllowCancel(FALSE);
                }
                SetMessage(m_lHelp[m_nHelpIndex]);
#ifndef _XBOX
                if (m_pPlacedAbove != NULL)
                {
                    PlaceAbove(m_pPlacedAbove);
                }
#endif
                return;
            }
            break;
        }
    }
    return CSWGuiMessageBox::HandleInputEvent(nEvent, nState);
}
#ifndef _XBOX
void CSWGuiWagerPopup::HandleInputEvent(int nEvent, int nState)  // PC 0x006D4950 GOG 0x006D4840
{
    TracePazaakUiUpdate();
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            m_pStart->HandleWagerExit(m_nWager);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            m_pManager->PopModalPanel();
            m_pManager->RemovePanel(this);
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(TRUE);
            pMessageBox->SetCallback(
                m_pStart, (CSWGuiHandler)&CSWGuiPazaakStart::HandleQuitDialog,
                NULL);
            pMessageBox->SetMessage(STRREF_PAZAAK_QUIT_FORFEIT);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            break;
        }
        case GUIEVENT_DPAD_LEFT:
        case GUIEVENT_DPAD_DOWN:
        case GUIEVENT_RIGHT_STICK_DOWN:
        case GUIEVENT_RIGHT_STICK_LEFT:
        case GUIEVENT_LEFT_STICK_DOWN:
        case GUIEVENT_LEFT_STICK_LEFT:
            if (m_nWager > 1)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                m_nWager--;
                UpdateWagerText();
            }
            break;
        case GUIEVENT_DPAD_RIGHT:
        case GUIEVENT_DPAD_UP:
        case GUIEVENT_RIGHT_STICK_UP:
        case GUIEVENT_RIGHT_STICK_RIGHT:
        case GUIEVENT_LEFT_STICK_UP:
        case GUIEVENT_LEFT_STICK_RIGHT:
            if (m_nWager < m_nMaxWager)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                m_nWager++;
                UpdateWagerText();
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x006D53A0 GOG 0x006D46B0 Xbox 0x00096380
void CSWGuiTutorial::ShowHelp(unsigned long nHelpStrRef,
                              unsigned long nTitleStrRef,
                              unsigned long nButtonStrRef)
{
    TracePazaakStateChange();
    m_lHelp.m_nCount = 0;
    m_nHelpIndex = 0;
#ifndef _XBOX
    m_pPlacedAbove = NULL;
#endif
    if (m_nExitState != 0)
    {
        m_bDeferredRemoval = 0;
        m_nExitState = 0;
        m_pManager->RemovePanel(this);
    }
    if (m_bEnabled)
    {
        m_lHelp.Add(nHelpStrRef);
        if (nTitleStrRef == 0xFFFFFFFF && nButtonStrRef == STRREF_PAZAAK_CANCEL)
        {
            SetAllowCancel(FALSE);
#ifdef _XBOX
            m_lblOk.m_cText.m_cParams.SetStrRef(STRREF_PAZAAK_CONTINUE);
#else
            m_btnOk.m_cText.m_cParams.SetStrRef(STRREF_PAZAAK_CONTINUE);
#endif
        }
        else
        {
            SetAllowCancel(TRUE);
#ifdef _XBOX
            m_lblOk.m_cText.m_cParams.SetStrRef(nTitleStrRef);
            m_lblCancel.m_cText.m_cParams.SetStrRef(nButtonStrRef);
#else
            m_btnOk.m_cText.m_cParams.SetStrRef(nTitleStrRef);
            m_btnCancel.m_cText.m_cParams.SetStrRef(nButtonStrRef);
#endif
        }
        SetMessage(nHelpStrRef);
        m_pManager->AddPanel(this, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
}

// Dead code: not in the PC executable
void CSWGuiTutorial::SetBButtonEnabled(BOOL bEnabled)
{
    SetAllowCancel(bEnabled);
}
// PC 0x006D5490 GOG 0x006D47A0 Xbox 0x00096460
void CSWGuiTutorial::ShowMultipleHelp(const unsigned long* pStrRefs, int nCount)
{
    if (m_bEnabled)
    {
        ShowHelp(pStrRefs[0], 0xFFFFFFFF, STRREF_PAZAAK_CANCEL);
        for (int i = 1; i < nCount; i++)
        {
            m_lHelp.Add(pStrRefs[i]);
        }
#ifdef _XBOX
        m_lblCancel.m_cText.m_cParams.SetStrRef(STRREF_PAZAAK_BACK);
#else
        m_btnCancel.m_cText.m_cParams.SetStrRef(STRREF_PAZAAK_BACK);
#endif
    }
}
// PC 0x006D5530 GOG 0x006D58E0 Xbox 0x00096500
CSWGuiWagerPopup::CSWGuiWagerPopup(CSWGuiManager* pManager,
                                   CSWGuiPazaakStart* pStart, int nMaxWager)
    : CSWGuiPanel(pManager)
{
    m_pStart = pStart;
    m_nMaxWager = nMaxWager;
    m_nWager = nMaxWager;
#ifdef _XBOX
    StartLoadFromLayout("pazaakwager_x");
#else
    StartLoadFromLayout("pazaakwager_p");
#endif
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
    InitControl(m_lblMaximum, "LBL_MAXIMUM", TRUE);
    InitControl(m_lblWagerval, "LBL_WAGERVAL", TRUE);
#ifdef _XBOX
    InitControl(m_lblLess, "LBL_LESS", TRUE);
    InitControl(m_lblMore, "LBL_MORE", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblWager, "LBL_WAGER", TRUE);
    InitControl(m_lblQuit, "LBL_QUIT", TRUE);
#else
    InitControl(m_btnLess, "BTN_LESS", TRUE);
    InitControl(m_btnMore, "BTN_MORE", TRUE);
    InitControl(m_btnWager, "BTN_WAGER", TRUE);
    InitControl(m_btnQuit, "BTN_QUIT", TRUE);
#endif
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_lblBg, "LBL_BG", TRUE);
    StopLoadFromLayout();
#ifdef _XBOX
    m_lblLess.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
    m_lblMore.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_BLUE;
#else
    m_btnLess.AddEvent(CSWGuiSpeedButton::EVENT_REPEAT_LEFT, this,
                       (CSWGuiHandler)&CSWGuiWagerPopup::HandleButtonLess);
    m_btnMore.AddEvent(CSWGuiSpeedButton::EVENT_REPEAT_LEFT, this,
                       (CSWGuiHandler)&CSWGuiWagerPopup::HandleButtonMore);
    m_btnWager.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiWagerPopup::HandleButtonWager);
    m_btnQuit.AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiHandler)&CSWGuiWagerPopup::HandleButtonQuit);
    m_btnLess.m_fRepeatDelay = 1.0f / 15.0f;
    m_btnMore.m_fRepeatDelay = 1.0f / 15.0f;
    m_btnLess.SetFocusable(FALSE);
    m_btnMore.SetFocusable(FALSE);
    m_btnWager.SetFocusable(FALSE);
    m_btnQuit.SetFocusable(FALSE);
#endif
    CSWCCreature* pPlayer =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    OBJECT_ID oidServer =
        g_pAppManager->GetServerExoApp()->ClientToServerObjectId(pPlayer->GetObjectId());
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidServer);
    int nGold = 0;
    if (pCreature != NULL)
    {
        nGold = pCreature->GetGold();
    }
    UpdateWagerText();
    CExoString sText = g_pTlkTable->GetSimpleString(STRREF_MAXIMUM_WAGER) + " " + m_nMaxWager +
                       "\n" + g_pTlkTable->GetSimpleString(STRREF_CREDITS) + " " + nGold;
    m_lblMaximum.m_cText.m_cParams.SetText(sText);
}
#ifndef _XBOX
#endif
// PC 0x006D8CD0 GOG 0x006D89C0
CSWGuiPazaakStart::CSWGuiPazaakStart(CSWGuiManager* pManager, int nWager,
                                     int nSideDeck, BOOL bTutorial,
                                     OBJECT_ID oidOpponent)
    : CSWGuiPanel(pManager),
      m_cMessageBox(pManager),
      m_cTutorial(pManager)
{
    m_pWagerPopup = NULL;
#ifdef _XBOX
    m_bChosenActive = FALSE;
#endif
    m_bSideDeckFull = FALSE;
    m_pChosenCards = &m_cChosen[0];
#ifndef _XBOX
    m_pAvailCards = &m_cAvail[0];
#endif
    for (int i = 0; i < AvailCardCount; i++)
    {
        m_anAvailCount[i] = 0;
    }
    for (int i = 0; i < 10; i++)
    {
        m_aChosen[i] = CPazaakCard(-1);
    }
    m_cTutorial.m_bEnabled = bTutorial;
    m_pPazaak = new CSWPazaak;
    m_pPazaak->m_nWager = nWager;
    CSWPazaak* pPazaak = m_pPazaak;
    pPazaak->m_oidOpponent = oidOpponent;
    if (nWager > 0)
    {
        CSWPazaak& cPazaak = *m_pPazaak;
        cPazaak.m_nWager = 1;
        m_pWagerPopup = new CSWGuiWagerPopup(pManager, this, nWager);
    }
    CPazaakCard aSideDeck[10];
    m_pPazaak->LoadInitialSideDeck(nSideDeck, aSideDeck);
    pPazaak = m_pPazaak;
    pPazaak->m_cOpponent.ChooseSidedeck(aSideDeck);

#ifdef _XBOX
    StartLoadFromLayout("pazaaksetup_x");
#else
    StartLoadFromLayout("pazaaksetup_p");
#endif
    InitControl(m_lblTitle, "LBL_TITLE", TRUE);
#ifdef _XBOX
    InitControl(m_btnMove, "LBL_YTEXT", TRUE);
    InitControl(m_btnAtext, "LBL_ATEXT", TRUE);
#else
    InitControl(m_btnAtext, "BTN_ATEXT", TRUE);
    InitControl(m_btnClearCards, "BTN_CLEARCARDS", TRUE);
#endif
    InitControl(m_lblLtext, "LBL_LTEXT", TRUE);
    InitControl(m_lblRtext, "LBL_RTEXT", TRUE);
#ifdef _XBOX
    InitControl(m_lblYbutton, "LBL_YBUTTON", TRUE);
    InitControl(m_lblAbutton, "LBL_ABUTTON", TRUE);
    InitControl(m_lblLbutton, "LBL_LBUTTON", TRUE);
    InitControl(m_lblRbutton, "LBL_RBUTTON", TRUE);
    InitControl(m_lblXbutton, "LBL_XBUTTON", TRUE);
    InitControl(m_lblXtext, "LBL_XTEXT", TRUE);
#endif
    char szChosenButton[16];
    char szChosenLabel[16];
    strcpy(szChosenButton, "BTN_CHOSENx    ");
    strcpy(szChosenLabel, "LBL_CHOSENx    ");
    for (int i = 0; i < 10; i++)
    {
        sprintf(&szChosenButton[10], "%d", i);
        sprintf(&szChosenLabel[10], "%d", i);
        InitControl(m_cChosen[i], szChosenButton, TRUE);
        InitControl(m_cChosen[i].m_lblCard, szChosenLabel, TRUE);
        m_cChosen[i].m_nID = i;
        m_cChosen[i].AddEvent(
#ifdef _XBOX
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiPazaakStart::OnAvailCardEntered);
#else
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiPazaakStart::OnChosenCardEntered);
#endif
#ifndef _XBOX
        m_cChosen[i].AddEvent(
            CSWGuiPazaakCard::EVENT_CARD_DROP, this,
            (CSWGuiHandler)&CSWGuiPazaakStart::HandleChosenCardDrop);
#endif
#ifndef _XBOX
        m_cChosen[i].AddEvent(
            GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPazaakStart::HandleMoveCard);
#endif
    }
    char szAvailButton[16];
    char szAvailLabel[16];
    char szAvailCount[16];
    strcpy(szAvailButton, "BTN_AVAILxx    ");
    strcpy(szAvailLabel, "LBL_AVAILxx    ");
    strcpy(szAvailCount, "LBL_AVAILNUMxx ");
    for (int i = 0; i < AvailCardCount; i++)
    {
        CSWGuiLabel* pCount = &m_lblAvailCount[i];
        int nRow = i / 6;
        int nColumn = i % 6;
        sprintf(&szAvailButton[9], "%d%d", nRow, nColumn);
        sprintf(&szAvailLabel[9], "%d%d", nRow, nColumn);
        sprintf(&szAvailCount[12], "%d%d", nRow, nColumn);
        InitControl(m_cAvail[i], szAvailButton, TRUE);
        InitControl(m_cAvail[i].m_lblCard, szAvailLabel, TRUE);
        InitControl(*pCount, szAvailCount, TRUE);
        m_cAvail[i].m_nID = i;
        m_cAvail[i].AddEvent(
            GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiPazaakStart::OnAvailCardEntered);
#ifndef _XBOX
        m_cAvail[i].AddEvent(
            CSWGuiPazaakCard::EVENT_CARD_DROP, this,
            (CSWGuiHandler)&CSWGuiPazaakStart::HandleAvailCardDrop);
#endif
#ifndef _XBOX
        m_cAvail[i].AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiPazaakStart::HandleMoveCard);
#endif
#ifndef _XBOX
        pCount->m_bIgnoreMouse = 1;
#endif
    }
    InitControl(m_lblHelp, "LBL_HELP", TRUE);
    StopLoadFromLayout();
#ifndef _XBOX
    m_btnAtext.AddEvent(GUIEVENT_A_BUTTON, this,
                         (CSWGuiHandler)&CSWGuiPazaakStart::HandleAcceptButton);
    m_btnAtext.SetFocusable(FALSE);
    m_btnClearCards.AddEvent(GUIEVENT_A_BUTTON, this,
                             (CSWGuiHandler)&CSWGuiPazaakStart::ClearSideDeck);
    m_btnClearCards.SetFocusable(FALSE);
#endif
#ifndef _XBOX
    m_nBackground = PC_BACKGROUND_SUFFIX_PAZAAK;
#endif
}
// PC 0x006D4AF0 GOG 0x006D49E0 Xbox 0x00098100
CSWGuiPazaakStart::~CSWGuiPazaakStart()
{
    if (m_pWagerPopup != NULL)
    {
        delete m_pWagerPopup;
        m_pWagerPopup = NULL;
    }
    if (m_pPazaak != NULL)
    {
        delete m_pPazaak;
        m_pPazaak = NULL;
    }
}
#ifndef _XBOX
void CSWGuiPazaakStart::ShowDisabledButtons()  // PC 0x006D4C50 GOG 0x006D4B40
{
    TracePazaakUiUpdate();
    m_btnAtext.SetEnabled(m_bSideDeckFull);
    if (!m_bSideDeckFull)
    {
        m_btnAtext.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_DARK_TAN);
        m_btnAtext.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_DARK_TAN;
    }
    else
    {
        m_btnAtext.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_PAZAAK_GOLD);
        m_btnAtext.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_PAZAAK_GOLD;
    }
}
#endif
#ifndef _XBOX
#endif

// PC 0x006D4CE0 GOG 0x006D4BD0 Xbox 0x00095C00
void CSWGuiPazaakStart::UpdateHelpText(int nCardType)
{
    TracePazaakUiUpdate();
    unsigned long nStrRef = 0xFFFFFFFF;
    if (nCardType != -1)
    {
        if (nCardType >= 0 && nCardType < CPazaakCard::CARD_TYPE_NEGATIVE_BASE)
            nStrRef = STRREF_PAZAAK_HELP_CARD_PLUS;
        else if (nCardType >= CPazaakCard::CARD_TYPE_NEGATIVE_BASE &&
                 nCardType < CPazaakCard::CARD_TYPE_FLIPPABLE_BASE)
            nStrRef = STRREF_PAZAAK_HELP_CARD_MINUS;
        else if (nCardType >= CPazaakCard::CARD_TYPE_FLIPPABLE_BASE &&
                 nCardType < CPazaakCard::CARD_TYPE_TIEBREAKER)
            nStrRef = STRREF_PAZAAK_HELP_CARD_PLUS_MINUS;
        else if (nCardType == CPazaakCard::CARD_TYPE_TIEBREAKER)
            nStrRef = STRREF_PAZAAK_HELP_CARD_TIEBREAKER;
        else if (nCardType == CPazaakCard::CARD_TYPE_DOUBLE)
            nStrRef = STRREF_PAZAAK_HELP_CARD_DOUBLE;
        else if (nCardType == CPazaakCard::CARD_TYPE_FLIP_2_4)
            nStrRef = STRREF_PAZAAK_HELP_CARD_FLIP_2_4;
        else if (nCardType == CPazaakCard::CARD_TYPE_FLIP_3_6)
            nStrRef = STRREF_PAZAAK_HELP_CARD_FLIP_3_6;
        else if (nCardType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2)
            nStrRef = STRREF_PAZAAK_HELP_CARD_PLUS_MINUS_1_2;
    }
#ifdef _XBOX
    if (m_anAvailCount[nCardType] != -1 && nStrRef != 0xFFFFFFFF)
        m_lblHelp.m_cText.m_cParams.SetStrRef(nStrRef);
    else
        m_lblHelp.m_cText.m_cParams.SetText("");
#else
    CSWGuiControl* pControl = m_pActiveControl;
    BOOL bAvail = (pControl->m_nID >= 0 && pControl->m_nID < AvailCardCount)
                     ? (pControl == &m_cAvail[pControl->m_nID]) : FALSE;
    if (bAvail && m_anAvailCount[nCardType] == -1)
        nStrRef = 0xFFFFFFFF;
    BOOL bChosen = (pControl->m_nID >= 0 && pControl->m_nID < ChosenCardCount)
                      ? (pControl == &m_cChosen[pControl->m_nID]) : FALSE;
    if (!bChosen && nStrRef != 0xFFFFFFFF)
        m_lblHelp.m_cText.m_cParams.SetStrRef(nStrRef);
    else
        m_lblHelp.m_cText.m_cParams.SetText("");
#endif
}
// PC 0x006D4E50 GOG 0x006D4D40
void CSWGuiPazaakStart::OnChosenCardEntered(CSWGuiControl* pControl)
{
#ifndef _XBOX
    UpdateHelpText(pControl->m_nID);
#endif
    ShowDisabledButtons();
}
// PC 0x006D4E50 GOG 0x006D4D40 Xbox 0x000972F0
void CSWGuiPazaakStart::OnAvailCardEntered(CSWGuiControl* pControl)
{
#ifdef _XBOX
    int nCard = m_pActiveControl->m_nID;
    if (m_bChosenActive || &m_cAvail[nCard] != m_pActiveControl)
    {
        nCard = -1;
    }
    UpdateHelpText(nCard);
#else
    UpdateHelpText(pControl->m_nID);
#endif
    ShowDisabledButtons();
}
// PC 0x006D5D10 GOG 0x006D60C0 Xbox 0x00096BF0
void CSWGuiPazaakStart::OnPanelAdded()
{
    int i;
    if (m_pWagerPopup != NULL)
    {
        SetActiveControl(NULL, FALSE);
        m_pManager->AddPanel(m_pWagerPopup, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
    }
    CSWPartyTable* pPartyTable =
        g_pAppManager->GetServerExoApp()->GetPartyTable();
    for (i = 0; i < AvailCardCount; i++)
    {
        m_anAvailCount[i] = pPartyTable->m_anPazaakCards[i];
        if (m_anAvailCount[i] == 0)
        {
            m_anAvailCount[i] = -1;
            m_cAvail[i].SetCard(-1);
        }
    }
    m_bSideDeckFull = TRUE;
    for (i = 0; i < 10; i++)
    {
        m_aChosen[i] = CPazaakCard(pPartyTable->m_anPazaakSideDeck[i]);
        int nCard = m_aChosen[i].m_nType;
#ifdef _XBOX
        int* pAvailCount = &m_anAvailCount[nCard];
        if (*pAvailCount > 0)
        {
            *pAvailCount = *pAvailCount - 1;
        }
        else
        {
            m_aChosen[i] = CPazaakCard(-1);
        }
#else
        if (nCard < 0 || m_anAvailCount[nCard] <= 0)
        {
            m_aChosen[i] = CPazaakCard(-1);
        }
        else
        {
            m_anAvailCount[nCard]--;
        }
#endif
        m_cChosen[i].SetCard(m_aChosen[i]);
        if (m_aChosen[i].m_nType < 0)
        {
            m_bSideDeckFull = FALSE;
        }
    }
    for (i = 0; i < AvailCardCount; i++)
    {
        if (m_anAvailCount[i] >= 0)
        {
            m_lblAvailCount[i].m_cText.m_cParams.SetText(
                CExoString(m_anAvailCount[i]));
        }
        else
        {
            CExoString sZero("0");
            m_lblAvailCount[i].m_cText.m_cParams.SetText(sZero);
        }
#ifndef _XBOX
        if (m_anAvailCount[i] == 0)
        {
            m_cAvail[i].SetDimmed(TRUE);
#ifndef _XBOX
            m_cAvail[i].m_bDraggable = FALSE;
#endif
        }
#endif
    }
    for (i = 0; i < 10; i++)
    {
        m_cChosen[i].SetMoveToControl(1, &m_cChosen[(i + 9) % 10]);
        m_cChosen[i].SetMoveToControl(3, &m_cChosen[(i + 1) % 10]);
        m_cChosen[i].SetMoveToControl(0, &m_cChosen[(i + 8) % 10]);
        m_cChosen[i].SetMoveToControl(2, &m_cChosen[(i + 2) % 10]);
    }
    for (i = 0; i < AvailCardCount; i++)
    {
        m_cAvail[i].SetMoveToControl(0, &m_cAvail[(i + 18) % AvailCardCount]);
        m_cAvail[i].SetMoveToControl(2, &m_cAvail[(i + 6) % AvailCardCount]);
        m_cAvail[i].SetMoveToControl(1, &m_cAvail[6 * (i / 6) + (i + 5) % 6]);
        m_cAvail[i].SetMoveToControl(3, &m_cAvail[6 * (i / 6) + (i + 1) % 6]);
    }
    m_cAvail[AvailCardCount - 1].SetShown(FALSE);
    m_cAvail[AvailCardCount - 1].m_lblCard.SetShown(FALSE);
    m_lblAvailCount[AvailCardCount - 1].SetShown(FALSE);
    m_cAvail[17].SetMoveToControl(2, &m_cAvail[5]);
    m_cAvail[5].SetMoveToControl(0, &m_cAvail[17]);
    m_cAvail[22].SetMoveToControl(3, &m_cAvail[18]);
    m_cAvail[18].SetMoveToControl(1, &m_cAvail[22]);
    if (m_pWagerPopup == NULL)
    {
        SetActiveControl(&m_cAvail[0], FALSE);
    }
    ShowDisabledButtons();
    unsigned long aHelp[3];
    aHelp[0] = STRREF_PAZAAK_HELP_SIDEDECK_INTRO;
    aHelp[1] = STRREF_PAZAAK_HELP_BASIC_DECK;
    aHelp[2] = STRREF_PAZAAK_HELP_SELECT_SIDEDECK;
    m_cTutorial.ShowMultipleHelp(aHelp, 3);
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
#ifndef _XBOX
BOOL CSWGuiPazaakStart::AddChosenCard(int nAvail, int nSlot)  // PC 0x006D6190 GOG 0x006D6540
{
    TracePazaakStateChange();
    if (m_anAvailCount[nAvail] < 1)
    {
        return FALSE;
    }
    if (nSlot < 0)
    {
        for (nSlot = 0; nSlot < ChosenCardCount; nSlot++)
        {
            if (m_aChosen[nSlot].m_nType < 0)
            {
                break;
            }
        }
    }
    if (nSlot >= ChosenCardCount)
    {
        return FALSE;
    }
    CPazaakCard cCard;
    cCard.m_nType = nAvail;
    m_aChosen[nSlot] = cCard;
    m_anAvailCount[nAvail]--;
    {
        CExoString sCount(m_anAvailCount[nAvail]);
        m_lblAvailCount[nAvail].m_cText.m_cParams.SetText(sCount);
    }
    CResRef cImage = m_cAvail[nAvail].m_cBorder.m_cParams.m_cFillImage;
    m_cChosen[nSlot].m_cBorder.m_cParams.SetFillImage(cImage, FALSE);
    if (m_anAvailCount[nAvail] == 0)
    {
        m_cAvail[nAvail].SetDimmed(TRUE);
#ifndef _XBOX
        m_cAvail[nAvail].m_bDraggable = FALSE;
#endif
    }
    CExoString sText = m_cAvail[nAvail].m_lblCard.m_cText.m_cParams.m_sText;
    m_cChosen[nSlot].m_lblCard.m_cText.m_cParams.SetText(sText);
    m_bSideDeckFull = TRUE;
    for (int i = 0; i < ChosenCardCount; i++)
    {
        int nType = m_aChosen[i].m_nType;
        if (nType < 0)
        {
            m_bSideDeckFull = FALSE;
            break;
        }
    }
    ShowDisabledButtons();
    return TRUE;
}
#endif
BOOL CSWGuiPazaakStart::RemoveChosenCard(int nSlot)  // PC 0x006D6390 GOG 0x006D6740 Xbox 0x00097200
{
    TracePazaakStateChange();
    int nCard = m_aChosen[nSlot].m_nType;
    if (nCard < 0)
    {
        return FALSE;
    }
    m_bSideDeckFull = FALSE;
    ShowDisabledButtons();
    m_aChosen[nSlot] = CPazaakCard(-1);
    m_anAvailCount[nCard]++;
    {
        CExoString sCount(m_anAvailCount[nCard]);
        m_lblAvailCount[nCard].m_cText.m_cParams.SetText(sCount);
    }
#ifndef _XBOX
    m_cAvail[nCard].SetDimmed(FALSE);
#endif
#ifndef _XBOX
    m_cAvail[nCard].m_bDraggable = TRUE;
#endif
    m_cChosen[nSlot].m_cBorder.m_cParams.SetFillImage("", FALSE);
    m_cChosen[nSlot].m_lblCard.m_cText.m_cParams.SetText("");
    return TRUE;
}

#ifndef _XBOX
void CSWGuiPazaakStart::HandleAvailCardDrop(CSWGuiControl* pControl)  // PC 0x006D64F0 GOG 0x006D68A0
{
    int nAvail = pControl->m_nID;
    CSWGuiControl* pDropTarget = g_pGuiMan->m_pMouseOverControl;
    if (pDropTarget != NULL)
    {
        int nChosen = pDropTarget->m_nID;
        if (nChosen >= 0 && nChosen < 10 && pDropTarget == &m_cChosen[nChosen])
        {
            RemoveChosenCard(nChosen);
            AddChosenCard(nAvail, nChosen);
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiPazaakStart::HandleChosenCardDrop(CSWGuiControl* pControl)  // PC 0x006D6540 GOG 0x006D68F0
{
    int nSlot = pControl->m_nID;
    int nSlotCard = m_aChosen[nSlot].m_nType;
    CSWGuiControl* pDropTarget = g_pGuiMan->m_pMouseOverControl;
    if (pDropTarget != NULL)
    {
        int nTarget = pDropTarget->m_nID;
        if (nTarget >= 0)
        {
            int nSource;
            if (nTarget < 10 && pDropTarget == &m_cChosen[nTarget])
            {
                nSource = 2;
            }
            else
            {
                if (nTarget >= AvailCardCount || pDropTarget != &m_cAvail[nTarget])
                {
                    return;
                }
                nSource = 1;
            }
            RemoveChosenCard(nSlot);
            if (nSource == 2)
            {
                int nTargetCard = m_aChosen[nTarget].m_nType;
                RemoveChosenCard(nTarget);
                if (nTargetCard >= 0)
                {
                    AddChosenCard(nTargetCard, nSlot);
                }
                if (nSlotCard >= 0)
                {
                    AddChosenCard(nSlotCard, nTarget);
                }
            }
        }
    }
}
#endif
#ifndef _XBOX
#endif
// PC 0x006D6600 GOG 0x006D69B0 Xbox 0x00097330
void CSWGuiPazaakStart::ClearSideDeck(CSWGuiControl* pControl)
{
    for (int i = 0; i < ChosenCardCount; i++)
    {
        RemoveChosenCard(i);
    }
}

#ifdef _XBOX

void CSWGuiPazaakStart::ShowDisabledButtons()  // Xbox 0x00095B10
{
    m_btnAtext.SetActivated(m_bSideDeckFull);
    if (m_pActiveControl != NULL)
    {
        int nIndex = m_pActiveControl->m_nID;
        if (!m_bChosenActive)
        {
            BOOL bEnabled = m_bSideDeckFull == FALSE;
            if (&m_cAvail[nIndex] == m_pActiveControl &&
                m_anAvailCount[nIndex] < 1)
            {
                bEnabled = FALSE;
            }
            m_btnMove.SetActivated(bEnabled);
        }
        else
        {
            BOOL bEnabled = TRUE;
            if (&m_cChosen[nIndex] == m_pActiveControl &&
                m_aChosen[nIndex].m_nType < 0)
            {
                bEnabled = FALSE;
            }
            m_btnMove.SetActivated(bEnabled);
        }
    }
    else
    {
        m_btnMove.SetActivated(FALSE);
    }
}
#else
#endif
// PC 0x006D7950 GOG 0x006D7480 Xbox 0x00099F00
CSWGuiPazaakGame::CSWGuiPazaakGame(CSWGuiManager* pManager, CSWPazaak* pPazaak,
                                   BOOL bTutorial, OBJECT_ID oidOpponent)
    : CSWGuiPanel(pManager),
      m_cMessageBox(pManager),
      m_cTutorial(pManager)
{
#ifndef _XBOX
    m_pPazaak = pPazaak;
#endif
    m_szStartTurnSound = "mgs_startturn";
    m_szDrawMainSound = "mgs_drawmain";
    m_szPlaySideSound = "mgs_playside";
    m_szWarnBustSound = "mgs_warnbust";
#ifdef _XBOX
    m_pPazaak = pPazaak;
#endif
    m_nState = STATE_START_GAME;
    m_fTimer = -1.0f;
    m_bShownFlipCardHelp = 0;
    m_bShownFirstCardHelp = 0;
    m_bShownOpponentTurnHelp = 0;
    m_bShownGameStartHelp = 0;
    m_bShownTwentyHelp = 0;
#ifdef _XBOX
    m_bShownChangeCardHelp = 0;
#endif
    m_nShownHelpFlags = 0;
#ifndef _XBOX
    m_nPlayedCard = -1;
#endif
    m_szEndSound = NULL;
#ifndef _XBOX
    m_nHandAction = 0;
#endif
    m_cTutorial.SetCallback(
        this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleTutorialClose, NULL);
    m_cTutorial.m_bEnabled = bTutorial;
    m_cMessageBox.SetAllowCancel(FALSE);

#ifdef _XBOX
    StartLoadFromLayout("pazaakgame_x");
#else
    StartLoadFromLayout("pazaakgame_p");
#endif
    InitControl(m_lblPlayerName, "LBL_PLRNAME", TRUE);
    InitControl(m_lblNpcName, "LBL_NPCNAME", TRUE);
    InitControl(m_lblPlayerTotal, "LBL_PLRTOTAL", TRUE);
    InitControl(m_lblNpcTotal, "LBL_NPCTOTAL", TRUE);
    InitControl(m_lblPlayerSideDeck, "LBL_PLRSIDEDECK", TRUE);
    InitControl(m_lblNpcSideDeck, "LBL_NPCSIDEDECK", TRUE);
    InitControl(m_lblPlayerTurn, "LBL_PLRTURN", TRUE);
    InitControl(m_lblNpcTurn, "LBL_NPCTURN", TRUE);
    m_lblPlayerTurn.m_cBorder.m_cParams.SetFillImage("PZ_PLAYERLITEOFF", FALSE);
    m_lblNpcTurn.m_cBorder.m_cParams.SetFillImage("PZ_PLAYERLITEOFF", FALSE);
    InitControl(m_lblPlayerScore[0], "LBL_PLRSCORE0", TRUE);
    InitControl(m_lblPlayerScore[1], "LBL_PLRSCORE1", TRUE);
    InitControl(m_lblPlayerScore[2], "LBL_PLRSCORE2", TRUE);
    InitControl(m_lblNpcScore[0], "LBL_NPCSCORE0", TRUE);
    InitControl(m_lblNpcScore[1], "LBL_NPCSCORE1", TRUE);
    InitControl(m_lblNpcScore[2], "LBL_NPCSCORE2", TRUE);
#ifndef _XBOX
    InitControl(m_lblFlipIcon, "LBL_FLIPICON", TRUE);
    InitControl(m_lblFlipLegend, "LBL_FLIPLEGEND", TRUE);
    InitControl(m_lblChangeIcon, "LBL_CHANGEICON", TRUE);
    InitControl(m_lblChangeLegend, "LBL_CHANGELEGEND", TRUE);
    InitControl(m_btnForfeitGame, "BTN_FORFEITGAME", TRUE);
#endif
    int i;
    {
        char szPlayerButton[16];
        char szNpcButton[16];
        char szPlayerLabel[16];
        char szNpcLabel[16];
        strcpy(szPlayerButton, "BTN_PLRx       ");
        strcpy(szNpcButton, "BTN_NPCx       ");
        strcpy(szPlayerLabel, "LBL_PLRx       ");
        strcpy(szNpcLabel, "LBL_NPCx       ");
        for (i = 0; i < 9; i++)
        {
#ifndef _XBOX
            CSWGuiPazaakCard* pNpcCard = &m_cNpcBoard[i];
#endif
            sprintf(&szPlayerButton[7], "%d", i);
            sprintf(&szNpcButton[7], "%d", i);
            sprintf(&szPlayerLabel[7], "%d", i);
            sprintf(&szNpcLabel[7], "%d", i);
            InitControl(m_cPlayerBoard[i], szPlayerButton, TRUE);
            InitControl(m_cPlayerBoard[i].m_lblCard, szPlayerLabel, TRUE);
#ifdef _XBOX
            InitControl(m_cNpcBoard[i], szNpcButton, TRUE);
            InitControl(m_cNpcBoard[i].m_lblCard, szNpcLabel, TRUE);
#else
            InitControl(*pNpcCard, szNpcButton, TRUE);
            InitControl(pNpcCard->m_lblCard, szNpcLabel, TRUE);
#endif
#ifndef _XBOX
            pNpcCard->m_bIgnoreMouse = 1;
#endif
#ifndef _XBOX
            m_cPlayerBoard[i].SetEnabled(FALSE);
#endif
#ifndef _XBOX
            m_cPlayerBoard[i].m_bDraggable = FALSE;
#endif
        }
    }
    {
        char szHandButton[16];
        char szNpcHandButton[16];
        char szHandLabel[16];
        char szNpcHandLabel[16];
#ifndef _XBOX
        char szFlipButton[16];
        char szChangeButton[16];
#endif
        strcpy(szHandButton, "BTN_PLRSIDEx   ");
        strcpy(szNpcHandButton, "BTN_NPCSIDEx   ");
        strcpy(szHandLabel, "LBL_PLRSIDEx   ");
        strcpy(szNpcHandLabel, "LBL_NPCSIDEx   ");
#ifndef _XBOX
        strcpy(szFlipButton, "BTN_FLIPx      ");
        strcpy(szChangeButton, "BTN_CHANGEx    ");
#endif
        for (i = 0; i < 4; i++)
        {
#ifndef _XBOX
            CSWGuiPazaakCard* pNpcCard = &m_cNpcHand[i];
            CSWGuiButton* pChangeButton = &m_btnChange[i];
#endif
            sprintf(&szHandButton[11], "%d", i);
            sprintf(&szNpcHandButton[11], "%d", i);
            sprintf(&szHandLabel[11], "%d", i);
            sprintf(&szNpcHandLabel[11], "%d", i);
#ifndef _XBOX
            sprintf(&szFlipButton[8], "%d", i);
            sprintf(&szChangeButton[10], "%d", i);
#endif
            InitControl(m_cPlayerHand[i], szHandButton, TRUE);
            InitControl(m_cPlayerHand[i].m_lblCard, szHandLabel, TRUE);
#ifndef _XBOX
            InitControl(m_btnFlip[i], szFlipButton, TRUE);
            InitControl(*pChangeButton, szChangeButton, TRUE);
            m_btnFlip[i].m_nID = i;
            pChangeButton->m_nID = i;
#endif
            m_cPlayerHand[i].m_nID = i;
#ifdef _XBOX
            InitControl(m_cNpcHand[i], szNpcHandButton, TRUE);
            InitControl(m_cNpcHand[i].m_lblCard, szNpcHandLabel, TRUE);
#else
            InitControl(*pNpcCard, szNpcHandButton, TRUE);
            InitControl(pNpcCard->m_lblCard, szNpcHandLabel, TRUE);
#endif
#ifdef _XBOX
            m_cPlayerHand[i].AddEvent(
                GUIEVENT_MOUSE_ENTER, this, (CSWGuiHandler)&CSWGuiPazaakGame::OnHandCardEntered);
#else
            m_cPlayerHand[i].AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleHandcardAction);
#ifndef _XBOX
            m_cPlayerHand[i].AddEvent(
                CSWGuiPazaakCard::EVENT_CARD_DROP, this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleHandCardDrop);
#endif
            m_cPlayerHand[i].AddEvent(
                CSWGuiControl::EVENT_DOUBLE_CLICK, this,
                (CSWGuiHandler)&CSWGuiPazaakGame::HandleHandCardDoubleClick);
            m_cPlayerHand[i].AddEvent(
                GUIEVENT_RIGHT_CLICK, this,
                (CSWGuiHandler)&CSWGuiPazaakGame::HandleHandCardRightClick);
            m_cPlayerHand[i].m_bFocusable = 0;
            pNpcCard->m_bIgnoreMouse = 1;
            m_btnFlip[i].AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleFlipButtons);
            pChangeButton->AddEvent(
                GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleChangeButtons);
            m_btnFlip[i].m_bFocusable = 0;
            pChangeButton->SetFocusable(FALSE);
#endif
        }
    }
#ifdef _XBOX
    InitControl(m_lblXbutton, "LBL_XBUTTON", TRUE);
    InitControl(m_btnContinue, "LBL_XTEXT", TRUE);
    InitControl(m_lblYbutton, "LBL_YBUTTON", TRUE);
    InitControl(m_btnStand, "LBL_YTEXT", TRUE);
    InitControl(m_lblAbutton, "LBL_ABUTTON", TRUE);
    InitControl(m_btnX, "LBL_ATEXT", TRUE);
    InitControl(m_lblBbutton, "LBL_BBUTTON", TRUE);
    InitControl(m_btnBlack, "LBL_BTEXT", TRUE);
    InitControl(m_lblWbutton, "LBL_WBUTTON", TRUE);
    InitControl(m_btnWhite, "LBL_WTEXT", TRUE);
#else
    InitControl(m_btnContinue, "BTN_XTEXT", TRUE);
    InitControl(m_btnStand, "BTN_YTEXT", TRUE);
#endif
    StopLoadFromLayout();
#ifndef _XBOX
    m_btnContinue.AddEvent(GUIEVENT_A_BUTTON, this,
                           (CSWGuiHandler)&CSWGuiPazaakGame::HandleContinue);
    m_btnStand.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiPazaakGame::HandleStand);
    m_btnX.AddEvent(GUIEVENT_A_BUTTON, this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleXButton);
    m_btnBlack.AddEvent(GUIEVENT_A_BUTTON, this,
                        (CSWGuiHandler)&CSWGuiPazaakGame::HandleBlackButton);
    m_btnForfeitGame.AddEvent(GUIEVENT_A_BUTTON, this,
                              (CSWGuiHandler)&CSWGuiPazaakGame::HandleForfeitButton);
    m_btnContinue.SetFocusable(FALSE);
    m_btnStand.SetFocusable(FALSE);
    m_btnX.SetFocusable(FALSE);
    m_btnBlack.SetFocusable(FALSE);
    m_btnForfeitGame.SetFocusable(FALSE);
#endif
    CSWSCreature* pCreature =
        g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(oidOpponent);
    if (pCreature != NULL)
    {
        CExoString sName = pCreature->GetStats()->GetFullName();
        g_pSWTlkTable->ParseStr(sName, (CGameObject*)pCreature, 0, 1);
        m_lblNpcName.m_cText.m_cParams.SetText(sName);
    }
#ifndef _XBOX
    if (m_btnContinue.m_cText.GetIdealHeight() >
        m_btnContinue.m_cExtent.m_nHeight)
    {
        m_btnContinue.m_cText.m_cParams.SetAlignment(10);
    }
    if (m_btnStand.m_cText.GetIdealHeight() > m_btnStand.m_cExtent.m_nHeight)
    {
        m_btnStand.m_cText.m_cParams.SetAlignment(10);
    }
#endif
#ifndef _XBOX
    m_nBackground = PC_BACKGROUND_SUFFIX_PAZAAK;
#endif
    m_bPlayerStarts = TRUE;
}
CSWGuiPazaakGame::~CSWGuiPazaakGame()  // PC 0x006D4E70 GOG 0x006D4D60 Xbox 0x00098450
{
    if (m_pPazaak != NULL)
    {
        delete m_pPazaak;
        m_pPazaak = NULL;
    }
}

#ifdef _XBOX

void CSWGuiPazaakGame::HandleInputEvent(int nEvent, int nState)  // Xbox 0x000973C0
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()
                    ->m_pMessageBox;
            pMessageBox->SetAllowCancel(TRUE);
            pMessageBox->SetCallback(
                this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleQuitDialog,
                NULL);
            pMessageBox->SetMessage(STRREF_PAZAAK_CONFIRM_FORFEIT);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            break;
        }
        case GUIEVENT_X_BUTTON:
            if (m_nState == 3 && m_pActiveControl != NULL)
            {
                int nIndex = m_pActiveControl->m_nID;
                if (nIndex >= 0 && nIndex < 4 &&
                    m_pActiveControl == &m_cPlayerHand[nIndex])
                {
                    if (m_pPazaak->CanUsePlayerSidedeckCard(nIndex))
                    {
                        m_btnX.ActivateLabel(CGuiInGame::COLOR_CYAN);
                        if (m_cTutorial.m_bEnabled &&
                            m_pPazaak->GetPlayerTotal() <= 12)
                        {
                            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                            m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_PLAY_CARD, STRREF_PAZAAK_PLAY_CARD, STRREF_PAZAAK_CANCEL);
                        }
                        else
                        {
                            m_pPazaak->UsePlayerSidedeckCard(nIndex);
                            g_pExoSound->PlayOneShotSound(m_szPlaySideSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
                            m_nState = 4;
                            m_fTimer = 0.4f;
                            RefreshDisplay();
                            ReconnectSidedeckButtons();
                        }
                    }
                }
            }
            break;
        case GUIEVENT_BLACK_BUTTON:
            if (m_bShownFlipCardHelp == 0)
            {
                m_bShownFlipCardHelp = 1;
                unsigned long aHelp[2];
                aHelp[0] = STRREF_PAZAAK_HELP_FLIP_CARDS;
                aHelp[1] = STRREF_PAZAAK_HELP_DECLARE_SIGN;
                m_cTutorial.ShowMultipleHelp(aHelp, 2);
            }
            if (m_pActiveControl != NULL)
            {
                int nCard = m_pActiveControl->m_nID;
                if (nCard >= 0 && nCard < 4 &&
                    m_pActiveControl == &m_cPlayerHand[nCard])
                {
                    CPazaakCard cCard = m_pPazaak->GetPlayerSidedeckCard(nCard);
                    if ((cCard.m_nType >= CPazaakCard::CARD_TYPE_FLIPPABLE_BASE &&
                         cCard.m_nType < CPazaakCard::CARD_TYPE_TIEBREAKER) ||
                        cCard.m_nType == CPazaakCard::CARD_TYPE_TIEBREAKER ||
                        cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2)
                    {
                        m_btnBlack.ActivateLabel(CGuiInGame::COLOR_CYAN);
                        m_pPazaak->m_cPlayer.m_aSideDeck[nCard].m_bFlipped =
                            m_pPazaak->m_cPlayer.m_aSideDeck[nCard].m_bFlipped == FALSE;
                        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                        RefreshDisplay();
                    }
                }
            }
            break;
        case GUIEVENT_WHITE_BUTTON:
            if (m_bShownChangeCardHelp == 0)
            {
                m_bShownChangeCardHelp = 1;
                unsigned long aHelp[2];
                aHelp[0] = STRREF_PAZAAK_HELP_FLIP_CARDS;
                aHelp[1] = STRREF_PAZAAK_HELP_DECLARE_SIGN;
                m_cTutorial.ShowMultipleHelp(aHelp, 2);
            }
            if (m_pActiveControl != NULL)
            {
                int nCard = m_pActiveControl->m_nID;
                if (nCard >= 0 && nCard < 4 &&
                    m_pActiveControl == &m_cPlayerHand[nCard])
                {
                    CSWPazaak* pPazaak = m_pPazaak;
                    CPazaakCard cCard = pPazaak->GetPlayerSidedeckCard(nCard);
                    if (cCard.m_nType == CPazaakCard::CARD_TYPE_PLUS_MINUS_1_2)
                    {
                        pPazaak->m_cPlayer.m_aSideDeck[nCard].m_nValue =
                            (cCard.m_nValue == 1 || cCard.m_nValue == 0) ? 2 : 1;
                        m_btnWhite.ActivateLabel(CGuiInGame::COLOR_CYAN);
                        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                        RefreshDisplay();
                    }
                }
            }
            break;
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            if (!m_pPazaak->m_cPlayer.m_bStanding)
            {
                if (m_nState == 3 || m_nState == 4)
                {
                    m_btnContinue.ActivateLabel(CGuiInGame::COLOR_CYAN);
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                    if (m_cTutorial.m_bEnabled &&
                        m_pPazaak->GetPlayerTotal() >= 16)
                    {
                        m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_END_TURN, STRREF_PAZAAK_END_TURN, STRREF_PAZAAK_CANCEL);
                    }
                    else
                    {
                        m_nState = 5;
                        m_fTimer = 0.4f;
                        RefreshDisplay();
                    }
                }
            }
            break;
        case GUIEVENT_Y_BUTTON:
            if (!m_pPazaak->m_cPlayer.m_bStanding)
            {
                if (m_nState == 3 || m_nState == 4)
                {
                    m_btnStand.ActivateLabel(CGuiInGame::COLOR_CYAN);
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                    if (m_cTutorial.m_bEnabled &&
                        m_pPazaak->GetPlayerTotal() <= 13)
                    {
                        m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_STAND, STRREF_PAZAAK_STAND, STRREF_PAZAAK_CANCEL);
                    }
                    else
                    {
                        m_pPazaak->m_cPlayer.m_bStanding = TRUE;
                        m_nState = 5;
                        m_fTimer = 0.4f;
                        RefreshDisplay();
                    }
                }
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#else
void CSWGuiPazaakGame::HandleInputEvent(int nEvent, int nState)  // PC 0x006D50F0 GOG 0x006D5060
{
    if (nState != 0)
    {
        if (nEvent == GUIEVENT_B_BUTTON || nEvent == GUIEVENT_BACK_BUTTON)
        {
            if (m_nHandAction != 0)
            {
                CancelHandAction();
            }
            else
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()
                        ->m_pMessageBox;
                pMessageBox->SetAllowCancel(TRUE);
                pMessageBox->SetCallback(
                    this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleQuitDialog,
                    NULL);
                pMessageBox->SetMessage(STRREF_PAZAAK_CONFIRM_FORFEIT);
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            }
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x006D6640 GOG 0x006D4FE0 Xbox 0x00097350
void CSWGuiPazaakGame::StartNewGame()
{
    m_pPazaak->ClearGameBoard();
    m_nState = STATE_START_GAME;
    RefreshDisplay();
    m_bShownTwentyHelp = 0;
    if (m_bShownGameStartHelp == 0)
    {
        m_bShownGameStartHelp = 1;
        unsigned long aHelp[2];
        aHelp[0] = STRREF_PAZAAK_HELP_OBJECT;
        aHelp[1] = STRREF_PAZAAK_HELP_SETS;
        m_cTutorial.ShowMultipleHelp(aHelp, 2);
    }
#ifndef _XBOX
    m_nHandAction = 0;
    SetHandEnabled(TRUE);
#endif
}
// PC 0x006D66C0 GOG 0x006D5260 Xbox 0x00097890
void CSWGuiPazaakGame::HandleEndDialog(CSWGuiControl* pControl)
{
    if (m_pPazaak->m_cPlayer.m_nWins >= 3 ||
        m_pPazaak->m_cOpponent.m_nWins >= 3)
    {
        m_cTutorial.ShowHelp(STRREF_PAZAAK_MATCH_OVER, 0xFFFFFFFF, STRREF_PAZAAK_CANCEL);
        m_nState = 12;
    }
    else
    {
        m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_MATCH, 0xFFFFFFFF, STRREF_PAZAAK_QUIT);
        m_nState = 11;
    }
}
// PC 0x006D6730 GOG 0x006D52D0 Xbox 0x00097900
void CSWGuiPazaakGame::HandleTutorialClose(CSWGuiControl* pControl)
{
    int nHelp;
    CSWGuiTutorial* pTutorial = &m_cTutorial;
    if (pTutorial->m_nHelpIndex < pTutorial->m_lHelp.m_nCount)
    {
        nHelp = pTutorial->m_lHelp.m_pList[pTutorial->m_nHelpIndex];
    }
    else
    {
        nHelp = 0;
    }
    if (m_cTutorial.m_bAccepted)
    {
        switch (nHelp)
        {
        case STRREF_PAZAAK_HELP_DRAW:
        {
#ifdef _XBOX
            unsigned long aHelp[3];
#else
            unsigned long aHelp[5];
#endif
            aHelp[0] = STRREF_PAZAAK_HELP_HAND;
            aHelp[1] = STRREF_PAZAAK_HELP_PLAY_HAND_CARD;
            aHelp[2] = STRREF_PAZAAK_HELP_NEGATIVE_TIP;
#ifdef _XBOX
            pTutorial->ShowMultipleHelp(aHelp, 3);
#else
            aHelp[3] = STRREF_PAZAAK_HELP_FLIP_CARDS;
            aHelp[4] = STRREF_PAZAAK_HELP_DECLARE_SIGN;
            pTutorial->ShowMultipleHelp(aHelp, 5);
#endif
            pTutorial->PlaceAbove(&m_cPlayerHand[0]);
            break;
        }
        case STRREF_PAZAAK_HELP_NEGATIVE_TIP:
#ifndef _XBOX
        case STRREF_PAZAAK_HELP_DECLARE_SIGN:
#endif
        {
            unsigned long aHelp[3];
            aHelp[0] = STRREF_PAZAAK_HELP_TURN_OVER;
            aHelp[1] = STRREF_PAZAAK_HELP_STAND_RULES;
            aHelp[2] = STRREF_PAZAAK_HELP_CHOOSE_ACTION;
            pTutorial->ShowMultipleHelp(aHelp, 3);
#ifdef _XBOX
            pTutorial->PlaceAbove(&m_lblXbutton);
#else
            pTutorial->PlaceAbove(&m_btnContinue);
#endif
            break;
        }
        case STRREF_PAZAAK_HELP_STAND:
            m_pPazaak->m_cPlayer.m_bStanding = TRUE;
            m_nState = STATE_END_PLAYER_TURN;
            m_fTimer = 0.4f;
            RefreshDisplay();
            break;
        case STRREF_PAZAAK_HELP_END_TURN:
            m_nState = STATE_END_PLAYER_TURN;
            m_fTimer = 0.4f;
            RefreshDisplay();
            break;
        case STRREF_PAZAAK_HELP_PLAY_CARD:
        {
#ifdef _XBOX
            m_pPazaak->UsePlayerSidedeckCard(m_pActiveControl->m_nID);
#else
            m_pPazaak->UsePlayerSidedeckCard(m_nPlayedCard);
            m_nPlayedCard = -1;
#endif
            g_pExoSound->PlayOneShotSound(m_szPlaySideSound, CExoSound::SOUND_TYPE_GUI, 0, 0, 0.0f, 0.0f);
            m_nState = STATE_PLAYER_SIDE_CARD_PLAYED;
            RefreshDisplay();
            ReconnectSidedeckButtons();
            break;
        }
        case STRREF_PAZAAK_MATCH_OVER:
            m_bDeferredRemoval = 0;
            m_nExitState = EXITSTATE_DELETE;
            g_pAppManager->GetClientExoApp()->EndPazaakGame(
                m_pPazaak->m_cPlayer.m_nWins > m_pPazaak->m_cOpponent.m_nWins,
                m_pPazaak->m_nWager, FALSE, m_pPazaak->m_oidOpponent);
            break;
        }
    }
    else if ((unsigned int)nHelp >= STRREF_PAZAAK_HELP_MATCH && (unsigned int)nHelp <= STRREF_PAZAAK_MATCH_OVER)
    {
        m_nState = STATE_EXIT_GAME;
    }
}

#ifndef _XBOX
void CSWGuiPazaakGame::HandleContinue(CSWGuiControl* pControl)  // PC 0x006D6940 GOG 0x006D54E0
{
    if (pControl == NULL || pControl->m_bSelected)
    {
        if (!m_pPazaak->m_cPlayer.m_bStanding)
        {
            if (m_nState == 3 || m_nState == 4)
            {
                if (m_nHandAction == 0)
                {
                    m_btnContinue.ActivateLabel(CGuiInGame::COLOR_CYAN);
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                    if (m_cTutorial.m_bEnabled)
                    {
                        if (m_pPazaak->GetPlayerTotal() >= 16)
                        {
                            m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_END_TURN, STRREF_PAZAAK_END_TURN, STRREF_PAZAAK_CANCEL);
                        }
                        else
                        {
                            m_fTimer = 0.4f;
                            m_nState = 5;
                            RefreshDisplay();
                        }
                    }
                    else
                    {
                        m_fTimer = 0.4f;
                        m_nState = 5;
                        RefreshDisplay();
                    }
                }
            }
        }
    }
}
// PC 0x006D6A20 GOG 0x006D55C0
void CSWGuiPazaakGame::HandleStand(CSWGuiControl* pControl)
{
    if (pControl == NULL || pControl->m_bSelected)
    {
        if (!m_pPazaak->m_cPlayer.m_bStanding)
        {
            if (m_nState == 3 || m_nState == STATE_PLAYER_SIDE_CARD_PLAYED)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                if (m_cTutorial.m_bEnabled &&
                    m_pPazaak->GetPlayerTotal() <= 13)
                {
                    m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_STAND, STRREF_PAZAAK_STAND, STRREF_PAZAAK_CANCEL);
                }
                else
                {
                    m_pPazaak->m_cPlayer.m_bStanding = TRUE;
                    m_nState = STATE_END_PLAYER_TURN;
                    m_fTimer = 0.4f;
                    RefreshDisplay();
                }
            }
        }
    }
}
// PC 0x006D6AD0 GOG 0x006D5670
void CSWGuiPazaakGame::HandlePlayHandCard(int nIndex)
{
    if (m_nState == 3 && nIndex >= 0 && nIndex < 4)
    {
        if (m_pPazaak->CanUsePlayerSidedeckCard(nIndex))
        {
            m_btnX.ActivateLabel(CGuiInGame::COLOR_CYAN);
            if (m_cTutorial.m_bEnabled &&
                m_pPazaak->GetPlayerTotal() <= 12)
            {
                m_nPlayedCard = nIndex;
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_PLAY_CARD, STRREF_PAZAAK_PLAY_CARD, STRREF_PAZAAK_CANCEL);
            }
            else
            {
                m_pPazaak->UsePlayerSidedeckCard(nIndex);
                int nPlayerTotal = m_pPazaak->GetPlayerTotal();
                BOOL bOpponentStanding = m_pPazaak->m_cOpponent.m_bStanding;
                int nOpponentTotal = m_pPazaak->GetOpponentTotal();
                if (bOpponentStanding && nPlayerTotal > nOpponentTotal &&
                    nOpponentTotal > PAZAAK_TOTAL_BUST && nPlayerTotal < PAZAAK_TOTAL_TARGET &&
                    nOpponentTotal < PAZAAK_TOTAL_TARGET)
                {
                    m_pPazaak->m_cPlayer.m_bStanding = TRUE;
                }
                CResRef cSound(m_szPlaySideSound);
                g_pExoSound->PlayOneShotSound(cSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
                m_nState = STATE_PLAYER_SIDE_CARD_PLAYED;
                m_fTimer = 0.4f;
                m_cPlayerHand[nIndex].m_bSelectable = FALSE;
                m_cPlayerHand[nIndex].SetActive(FALSE);
                RefreshDisplay();
                ReconnectSidedeckButtons();
            }
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiPazaakGame::HandleHandCardDrop(CSWGuiControl* pControl)  // PC 0x006D6C60 GOG 0x006D5800
{
    CSWGuiControl* pDropTarget = g_pGuiMan->m_pMouseOverControl;
    CSWGuiControl* pOldActive = m_pActiveControl;
    if (pDropTarget != NULL)
    {
        if (pDropTarget == &m_btnBlack)
        {
            m_pActiveControl = pControl;
            HandleFlipHandCard();
            m_pActiveControl = pOldActive;
        }
        else if (m_nState == 3)
        {
            BOOL bFound = pDropTarget == &m_btnX;
            if (!bFound)
            {
                for (int i = 0; i < 9; i++)
                {
                    if (pDropTarget == &m_cPlayerBoard[i])
                    {
                        bFound = TRUE;
                        break;
                    }
                }
            }
            if (bFound)
            {
                HandlePlayHandCard(pControl->m_nID);
            }
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiPazaakGame::HandleHandCardDoubleClick(CSWGuiControl* pControl)  // PC 0x006D6CE0 GOG 0x006D5880
{
    if (pControl != NULL && m_nState == 3)
    {
        HandlePlayHandCard(pControl->m_nID);
    }
}
#endif
#ifndef _XBOX
void CSWGuiPazaakStart::HandleMoveCard(CSWGuiControl* pControl)  // PC 0x006D6D00 GOG 0x006D73C0
{
    if (pControl != NULL && pControl->m_bSelected)
    {
        int nIndex = pControl->m_nID;
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        CSWGuiControl* pActive = m_pActiveControl;
        BOOL bChanged;
        if (IsRightSideActive())
        {
            bChanged = FALSE;
            if (&m_cChosen[nIndex] == pActive)
            {
                bChanged = RemoveChosenCard(nIndex);
            }
        }
        else
        {
            bChanged = FALSE;
            if (IsLeftSideActive() && &m_cAvail[nIndex] == pActive)
            {
                bChanged = AddChosenCard(nIndex, -1);
            }
        }
        if (bChanged)
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        }
        ShowDisabledButtons();
    }
}
#endif
// PC 0x006D6DC0 GOG 0x006D69F0 Xbox 0x00098940
void CSWGuiPazaakGame::OnPanelAdded()
{
    StartNewGame();
#ifdef _XBOX
    SetActiveControl(&m_cPlayerHand[3], FALSE);
#endif
    CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
    CSWSCreature* pCreature =
        pServer->GetPlayerCreature();
    CSWSCreatureStats* pStats = pCreature->m_pStats;
    m_lblPlayerName.m_cText.m_cParams.SetText(pStats->GetFullName());
    ReconnectSidedeckButtons();
#ifndef _XBOX
    CSWGuiPanel::OnPanelAdded();
#endif
}
// PC 0x006D6E50 GOG 0x006D6A80 Xbox 0x000989B0
BOOL CSWGuiPazaakGame::DoGameSequence()
{
    BOOL bResult = FALSE;
    switch (m_nState)
    {
    case 0:
        if (m_bPlayerStarts)
        {
            m_nState = 1;
            m_bPlayerStarts = FALSE;
        }
        else
        {
            m_nState = 7;
            m_bPlayerStarts = TRUE;
        }
        bResult = TRUE;
        break;
    case 1:
    {
        if (m_pPazaak->m_cPlayer.m_bStanding)
        {
            m_nState = 5;
            bResult = TRUE;
            break;
        }
        m_lblPlayerTurn.m_cBorder.m_cParams.SetFillImage("pz_playerliteon", FALSE);
        m_lblNpcTurn.m_cBorder.m_cParams.SetFillImage("PZ_PLAYERLITEOFF", FALSE);
        g_pExoSound->PlayOneShotSound(m_szStartTurnSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
        m_fTimer = 0.1f;
        m_nState = 2;
        break;
    }
    case 2:
    {
        m_pPazaak->DrawPlayerCard();
        g_pExoSound->PlayOneShotSound(m_szDrawMainSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
        if (m_bShownFirstCardHelp == 0)
        {
            m_bShownFirstCardHelp = 1;
            m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_DRAW, 0xFFFFFFFF, STRREF_PAZAAK_CANCEL);
            m_cTutorial.PlaceRightOf(&m_cPlayerBoard[0]);
        }
        if (m_pPazaak->m_cPlayer.m_bStanding)
        {
#ifdef _XBOX
            m_btnStand.ActivateLabel(CGuiInGame::COLOR_CYAN);
#endif
            m_fTimer = 0.4f;
        }
        int nPlayerTotal = m_pPazaak->GetPlayerTotal();
        if (nPlayerTotal > PAZAAK_TOTAL_TARGET)
        {
            g_pExoSound->PlayOneShotSound(m_szWarnBustSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
        }
        BOOL bOpponentStanding = m_pPazaak->m_cOpponent.m_bStanding;
        int nOpponentTotal = m_pPazaak->GetOpponentTotal();
        if (bOpponentStanding && nPlayerTotal > nOpponentTotal &&
            nOpponentTotal > PAZAAK_TOTAL_BUST && nPlayerTotal < PAZAAK_TOTAL_TARGET &&
            nOpponentTotal < PAZAAK_TOTAL_TARGET)
        {
            m_pPazaak->m_cPlayer.m_bStanding = TRUE;
        }
        m_nState = 3;
#ifndef _XBOX
        CSWGuiControl* pActive = GetActiveControl();
        SetActiveControl(NULL, FALSE);
        SetActiveControl(pActive, FALSE);
#endif
        RefreshDisplay();
        break;
    }
    case 3:
    {
        BOOL bOpponentStanding = m_pPazaak->m_cOpponent.m_bStanding;
        int nOpponentTotal = m_pPazaak->GetOpponentTotal();
        int nPlayerTotal = m_pPazaak->GetPlayerTotal();
        if (bOpponentStanding && nPlayerTotal > nOpponentTotal &&
            nOpponentTotal > PAZAAK_TOTAL_BUST && nPlayerTotal < PAZAAK_TOTAL_TARGET &&
            nOpponentTotal < PAZAAK_TOTAL_TARGET)
        {
            m_pPazaak->m_cPlayer.m_bStanding = TRUE;
        }
    }
    case 4:
        if (!m_pPazaak->m_cPlayer.m_bStanding)
        {
            break;
        }
        m_nState = 5;
        bResult = TRUE;
        break;
    case 5:
    {
        int nTotal = m_pPazaak->GetPlayerTotal();
        if (nTotal > PAZAAK_TOTAL_TARGET)
        {
            m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_BUST, 0xFFFFFFFF, STRREF_PAZAAK_CANCEL);
        }
        else if (nTotal == PAZAAK_TOTAL_TARGET && m_bShownTwentyHelp == 0)
        {
            m_bShownTwentyHelp = 1;
            m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_TWENTY, 0xFFFFFFFF, STRREF_PAZAAK_CANCEL);
        }
        if (m_pPazaak->DetermineWinner() != 0)
        {
            m_nState = 8;
            bResult = TRUE;
            break;
        }
        m_nState = 6;
    }
    case 6:
    {
        if (m_pPazaak->m_cOpponent.m_bStanding)
        {
            m_nState = 8;
            bResult = TRUE;
            break;
        }
        m_lblPlayerTurn.m_cBorder.m_cParams.SetFillImage("pz_playerliteoff", FALSE);
        m_lblNpcTurn.m_cBorder.m_cParams.SetFillImage("pz_playerliteon", FALSE);
        g_pExoSound->PlayOneShotSound(m_szStartTurnSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
        m_fTimer = 0.1f;
        m_nState = 7;
        if (m_bShownOpponentTurnHelp != 0)
        {
            break;
        }
        m_bShownOpponentTurnHelp = 1;
        m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_OPPONENT, 0xFFFFFFFF, STRREF_PAZAAK_CANCEL);
        break;
    }
    case 7:
    {
        int nAction = m_pPazaak->AIPlayNPCTurn();
        switch (nAction)
        {
        case 1:
        {
            g_pExoSound->PlayOneShotSound(m_szDrawMainSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
            CSWPazaak* pPazaak = m_pPazaak;
            if (pPazaak->m_cOpponent.GetTotal() > PAZAAK_TOTAL_TARGET)
            {
                g_pExoSound->PlayOneShotSound(m_szWarnBustSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
            }
            break;
        }
        case 2:
        {
            m_btnX.ActivateLabel(CGuiInGame::COLOR_RED);
            g_pExoSound->PlayOneShotSound(m_szPlaySideSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
            break;
        }
        case 3:
#ifdef _XBOX
            m_btnStand.ActivateLabel(CGuiInGame::COLOR_RED);
#endif
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        case 4:
            m_btnContinue.ActivateLabel(CGuiInGame::COLOR_RED);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            break;
        default:
            break;
        }
        if (nAction == 1 || nAction == 2)
        {
            m_fTimer = 0.2f;
            CSWPazaak* pPazaak = m_pPazaak;
            if (pPazaak->m_cOpponent.GetTotal() == PAZAAK_TOTAL_TARGET)
            {
                if (m_bShownTwentyHelp == 0)
                {
                    m_bShownTwentyHelp = 1;
                    m_cTutorial.ShowHelp(STRREF_PAZAAK_HELP_TWENTY, 0xFFFFFFFF, STRREF_PAZAAK_CANCEL);
                }
            }
        }
        if (nAction != 0)
        {
            RefreshDisplay();
            break;
        }
        m_fTimer = 0.4f;
        m_nState = 8;
    }
    case 8:
    {
        int nWinner = m_pPazaak->DetermineWinner();
        if (nWinner != 0)
        {
            m_cMessageBox.SetAllowCancel(FALSE);
            if (nWinner == 1)
            {
                m_pPazaak->m_cPlayer.m_nWins++;
                if (m_pPazaak->m_cPlayer.m_nWins >= 3)
                {
                    m_cMessageBox.SetMessage(STRREF_PAZAAK_MATCH_WON);
                    m_szEndSound = "mgs_winmatch";
                    m_nState = 9;
                }
                else
                {
                    m_cMessageBox.SetMessage(STRREF_PAZAAK_SET_WON);
                    m_szEndSound = "mgs_winset";
                    m_nState = 9;
                }
            }
            else if (nWinner == 2)
            {
                m_pPazaak->m_cOpponent.m_nWins++;
                if (m_pPazaak->m_cOpponent.m_nWins >= 3)
                {
                    m_cMessageBox.SetMessage(STRREF_PAZAAK_MATCH_LOST);
                    m_szEndSound = "mgs_losematch";
                    m_nState = 9;
                }
                else
                {
                    m_cMessageBox.SetMessage(STRREF_PAZAAK_SET_LOST);
                    m_szEndSound = "mgs_loseset";
                    m_nState = 9;
                }
            }
            else
            {
                m_cMessageBox.SetMessage(STRREF_PAZAAK_SET_TIED);
                m_nState = 9;
            }
        }
        else
        {
            m_nState = 1;
        }
        RefreshDisplay();
        break;
    }
    case 9:
    {
        if (m_szEndSound != NULL)
        {
            g_pExoSound->PlayOneShotSound(m_szEndSound, CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
            m_szEndSound = NULL;
        }
        m_cMessageBox.SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                       CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_cMessageBox.SetCallback(
            this, (CSWGuiHandler)&CSWGuiPazaakGame::HandleEndDialog, NULL);
        m_pManager->AddPanel(&m_cMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        m_nState = 10;
        RefreshDisplay();
        break;
    }
    case 11:
        StartNewGame();
        break;
    case 12:
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        g_pAppManager->GetClientExoApp()->EndPazaakGame(
            m_pPazaak->m_cPlayer.m_nWins > m_pPazaak->m_cOpponent.m_nWins,
            m_pPazaak->m_nWager, FALSE, m_pPazaak->m_oidOpponent);
        break;
    default:
        break;
    }
    return bResult;
}
// PC 0x006D76C0 GOG 0x006D72F0 Xbox 0x00099240
void CSWGuiPazaakGame::Draw(float fElapsed)
{
    if (m_fTimer >= 0.0f)
    {
        m_fTimer -= fElapsed;
        if (m_fTimer < 0.0f)
        {
            RefreshDisplay();
        }
    }
    else
    {
        while (m_pManager->IsOnTop(this) && DoGameSequence())
        {
        }
    }
    return CSWGuiPanel::Draw(fElapsed);
}

#ifndef _XBOX
// PC 0x006D7740 GOG 0x006D7370
void CSWGuiPazaakGame::HandleHandcardAction(CSWGuiControl* pControl)
{
    if (pControl == NULL || pControl->m_bSelected)
    {
        int nAction = m_nHandAction;
        if (nAction == 1)
        {
            HandlePlayHandCard(pControl->m_nID);
        }
        else if (nAction == 2)
        {
            HandleFlipHandCard();
        }
        m_nHandAction = 0;
    }
}
#endif

#ifdef _XBOX

void CSWGuiPazaakStart::HandleInputEvent(int nEvent, int nState)  // Xbox 0x0009B080
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_X_BUTTON:
            ClearSideDeck(NULL);
            break;
        case GUIEVENT_A_BUTTON: case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            if (m_bSideDeckFull)
            {
                m_cMessageBox.SetMessage(STRREF_PAZAAK_CONFIRM_SIDEDECK);
                m_cMessageBox.SetCallback(
                    this, (CSWGuiHandler)&CSWGuiPazaakStart::HandleStartDialog,
                    NULL);
                m_cMessageBox.SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                               CGuiInGame::COLOR_NEW_HIGHLIGHT);
                m_pManager->AddPanel(&m_cMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            }
            else
            {
                CSWGuiMessageBox* pMessageBox =
                    g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
                pMessageBox->SetAllowCancel(FALSE);
                pMessageBox->SetCallback(NULL, NULL, NULL);
                pMessageBox->SetMessage(STRREF_PAZAAK_SELECT_TEN_CARDS);
                pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                              CGuiInGame::COLOR_NEW_HIGHLIGHT);
                m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            }
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(TRUE);
            pMessageBox->SetCallback(
                this, (CSWGuiHandler)&CSWGuiPazaakStart::HandleQuitDialog,
                NULL);
            pMessageBox->SetMessage(STRREF_PAZAAK_QUIT_FORFEIT);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            break;
        }
        case GUIEVENT_Y_BUTTON:
        {
            int nIndex = m_pActiveControl->m_nID;
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            BOOL bChanged = FALSE;
            if (m_bChosenActive)
            {
                if (&m_cChosen[nIndex] == m_pActiveControl)
                {
                    bChanged = RemoveChosenCard(nIndex);
                }
            }
            else
            {
                if (&m_cAvail[nIndex] == m_pActiveControl)
                {
                    bChanged = AddChosenCard(nIndex);
                }
            }
            if (bChanged)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            }
            ShowDisabledButtons();
            break;
        }
        case GUIEVENT_LEFT_TRIGGER:
            if (m_bChosenActive)
            {
                CSWGuiControl* pActive = m_pActiveControl;
                m_bChosenActive = FALSE;
                SetActiveControl(m_pChosenCards, FALSE);
                m_pChosenCards = pActive;
                m_btnMove.m_cText.m_cParams.SetStrRef(STRREF_PAZAAK_ADD_CARD);
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
            break;
        case GUIEVENT_RIGHT_TRIGGER:
            if (!m_bChosenActive)
            {
                CSWGuiControl* pActive = m_pActiveControl;
                m_bChosenActive = TRUE;
                SetActiveControl(m_pChosenCards, FALSE);
                m_pChosenCards = pActive;
                m_btnMove.m_cText.m_cParams.SetStrRef(STRREF_PAZAAK_REMOVE_CARD);
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            }
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#else
void CSWGuiPazaakStart::HandleInputEvent(int nEvent, int nState)  // PC 0x006D7790 GOG 0x006D85C0
{
    if (nState != 0)
    {
        int nCode = nEvent;
        if (nEvent == 186)
        {
            if (IsRightSideActive())
            {
                nCode = GUIEVENT_LEFT_TRIGGER;
            }
            else
            {
                nCode = GUIEVENT_RIGHT_TRIGGER;
            }
        }
        switch (nCode)
        {
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
        {
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(TRUE);
            pMessageBox->SetCallback(
                this, (CSWGuiHandler)&CSWGuiPazaakStart::HandleQuitDialog,
                NULL);
            pMessageBox->SetMessage(STRREF_PAZAAK_QUIT_FORFEIT);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
            break;
        }
        case GUIEVENT_Y_BUTTON:
            HandleMoveCard(m_pActiveControl);
            break;
        case GUIEVENT_LEFT_TRIGGER:
            if (IsRightSideActive())
            {
                m_pChosenCards = m_pActiveControl;
            }
            if (IsLeftSideActive())
            {
                break;
            }
            SetActiveControl(m_pAvailCards, FALSE);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            break;
        case GUIEVENT_RIGHT_TRIGGER:
            if (IsLeftSideActive())
            {
                m_pAvailCards = m_pActiveControl;
            }
            if (IsRightSideActive())
            {
                break;
            }
            SetActiveControl(m_pChosenCards, FALSE);
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x006D8A90 GOG 0x006D8780 Xbox 0x0009AF60
void CSWGuiPazaakStart::HandleStartDialog(CSWGuiControl* pControl)
{
    if (m_cMessageBox.m_bAccepted)
    {
        CSWPartyTable* pPartyTable =
            g_pAppManager->GetServerExoApp()->GetPartyTable();
        for (int i = 0; i < 10; i++)
        {
            pPartyTable->m_anPazaakSideDeck[i] = m_aChosen[i].m_nType;
        }
        CSWPazaak* pPazaak = m_pPazaak;
        pPazaak->m_cPlayer.ChooseSidedeck(m_aChosen);
        m_pManager->PopModalPanel();
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        CSWGuiPazaakGame* pGame =
            new CSWGuiPazaakGame(m_pManager, m_pPazaak, m_cTutorial.GetEnabled(),
                                 m_pPazaak->GetOpponent());
        m_pPazaak = NULL;
        m_pManager->AddPanel(pGame, SWGUI_PANEL_FLAG_PUSH_MODAL | SWGUI_PANEL_FLAG_MODAL, TRUE);
    }
}
// PC 0x006D8BE0 GOG 0x006D88D0
void CSWGuiPazaakStart::HandleAcceptButton(CSWGuiControl* pControl)
{
    if (pControl != NULL && pControl->m_bSelected)
    {
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        if (m_bSideDeckFull)
        {
            m_cMessageBox.SetMessage(STRREF_PAZAAK_CONFIRM_SIDEDECK);
            m_cMessageBox.SetCallback(
                this, (CSWGuiHandler)&CSWGuiPazaakStart::HandleStartDialog,
                NULL);
            m_cMessageBox.SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                           CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_pManager->AddPanel(&m_cMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
        else
        {
            CSWGuiMessageBox* pMessageBox =
                g_pAppManager->GetClientExoApp()->GetInGameGui()->m_pMessageBox;
            pMessageBox->SetAllowCancel(FALSE);
            pMessageBox->SetCallback(NULL, NULL, NULL);
            pMessageBox->SetMessage(STRREF_PAZAAK_SELECT_TEN_CARDS);
            pMessageBox->SetMessageColors(CGuiInGame::COLOR_DARK_GOLD,
                                          CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_pManager->AddPanel(pMessageBox, SWGUI_PANEL_FLAG_PUSH_MODAL, TRUE);
        }
    }
}
