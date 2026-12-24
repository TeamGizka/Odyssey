#include "nwcanimbase.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "nwscreaturestats.h"
#include "exotlktable.h"
#include "partytables.h"
#include "swmain.h"
#include "appmanager.h"
#include "aurcamera.h"
#include "clientexoappinternal.h"
#include "aurgui.h"
#include "swparty.h"
#include "nwccreature.h"
#include "nwccreaturestats.h"
#include "swguimaininterfacepc2.h"
#include "swguicustompanel.h"
#include "nwsobject.h"
#include "nwscombatround.h"
#include "nwsitem.h"
#include "guiingame.h"
#include "serverexoapp.h"
#include "nwsmodule.h"
#include "nwcdoor.h"
#include "nwcplaceable.h"
#include "nwsplaceable.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "nwctrigger.h"
#include "nwcjournal.h"
#include "nwtlktable.h"

#include <math.h>

static inline void TraceFloatyText();
static inline void TraceInterfaceEvent();
static inline void TraceActionScroll();
static inline void TraceMainInterface();
#define SWGUIMAININTERFACEPC2_DEBUG 0

// PC 0x004015A0 GOG 0x004015A0
void CSWGuiMainInterface::QueueActiveAction()
{
}
#ifndef _XBOX
// Dead code: not in the PC executable
int CSWGuiMainInterface::GetActiveActionIdx(int nMenu)
{
    int nSelected = m_aSelectedPersonalActions[nMenu];
    if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
    {
        for (int nAction = 0; nAction < m_aPersonalActionLists[nMenu].num; nAction++)
        {
            if (m_aPersonalActionLists[nMenu][nAction].m_nAction == nSelected)
            {
                return nAction;
            }
        }
    }
    return 0;
}
#endif

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiTargetActionMenu::ResetFont()
{
#ifndef _XBOX
    m_cNameLabel.ReSetFont();
#endif
#ifndef _XBOX
    m_cNameBackground.ReSetFont();
#endif
#ifndef _XBOX
    m_cHealthBackground.ReSetFont();
#endif
}

// Dead code: not in the PC executable
void CSWGuiCharButton::SetCharPointer(CSWGuiMainInterfaceChar* pCharacter)
{
    m_pCharacter = pCharacter;
}
#endif

#ifdef _XBOX
void CSWGuiMainInterfaceAction::StopSlide()  // Xbox 0x000D6F60
{
    m_fSlideTimer = 0.0f;
    m_lblIcon.m_cBorder.m_cParams = m_lblIconB.m_cBorder.m_cParams;
    m_lblIcon.SetExtent(m_cIconExtent);
    m_lblIcon.SetVisible(TRUE);
}

void CSWGuiMainInterfaceAction::Draw(float fElapsed)  // Xbox 0x000D6FA0
{
    if (m_fSlideTimer > 0.0f)
    {
        AurGUIStartLayer();
        if (AurGUISetupViewport(m_cIconExtent.m_nLeft, m_cIconExtent.m_nTop,
                                m_cIconExtent.m_nWidth, m_cIconExtent.m_nHeight,
                                CSWGuiDrawable::NO_COLOURING, false, 1.0f) != 0)
        {
            m_lblIconB.Draw(fElapsed);
            m_lblIcon.SetVisible(TRUE);
            m_lblIcon.Draw(fElapsed);
            m_lblIcon.SetVisible(FALSE);
            AurGUICloseViewport();
        }
        AurGUIStopLayer();
    }
}
#endif

#ifndef _XBOX
// Dead code: not in the PC executable
void CSWGuiMainInterfaceAction::Pulse(BOOL bPulse)
{
    if (bPulse)
    {
        m_nFadeSteps = 2;
        m_fFadeTimer = 0.1f;
    }
    else
    {
        m_nFadeSteps = 0;
        m_btnIcon.m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        m_btnIcon.m_cHilite.m_cParams.m_fHilightAlpha = 1.0f;
    }
}
#endif

// Dead code: not in the PC executable
void CSWGuiMainInterface::ShiftControl(CSWGuiControl& cControl, int nOffset)
{
    CSWGuiExtent cExtent = cControl.m_cExtent;
    cExtent.m_nTop += nOffset;
    cControl.SetExtent(cExtent);
}

// Dead code: not in the PC executable
void CSWGuiMainInterfaceStatus::ShiftControl(int nOffset)
{
    CSWGuiExtent cExtent = m_cLabel.m_cExtent;
    cExtent.m_nTop += nOffset;
    m_cLabel.SetExtent(cExtent);
}



#ifdef _XBOX
CSWGuiMainInterfaceAction::CSWGuiMainInterfaceAction()  // Xbox 0x000DCEC0
{
    m_nFadeSteps = 0;
    m_fSlideTimer = 0.0f;
}
#else
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnCharacterRightClicked(CSWGuiControl* pControl)  // PC 0x005EE1C0 GOG 0x005EE1A0
{
}
#endif

static inline void TraceFloatyText()
{
    TraceInterfaceEvent();
}

static inline void TraceInterfaceEvent()
{
    TraceActionScroll();
}

static inline void TraceActionScroll()
{
    TraceMainInterface();
}

static inline void TraceMainInterface()
{
}

#ifdef _XBOX

void CSWGuiMainInterfaceChar::SetupGoto(int nPosition, int nCount, CSWGuiManager* pManager)  // Xbox 0x000D75C0
{
    switch (nPosition)
    {
    case 0:
        m_nEndX = m_nStartX;
        m_nEndY = pManager->m_nHeight;
        break;
    case 1:
        m_nEndX = pManager->m_nWidth - 128;
        m_nEndY = pManager->m_nHeight - 105;
        break;
    case 2:
        if (nCount == 2)
        {
            m_nEndX = pManager->m_nWidth - 128;
            m_nEndY = pManager->m_nHeight - 105;
        }
        else
        {
            m_nEndX = pManager->m_nWidth - 117;
            m_nEndY = pManager->m_nHeight - 141;
        }
        break;
    case 3:
        m_nEndX = pManager->m_nWidth - 106;
        m_nEndY = m_nStartY;
        break;
    }
}

void CSWGuiMainInterface::StartRotation()  // Xbox 0x000D8ED0
{
    int nCount = g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters();
    m_bPersonalActionScrolled = FALSE;
    if (nCount > 1)
    {
        m_fPortraitTransitionTime = 0.25f;
        for (int nPortrait = 0; nPortrait < 3; nPortrait++)
            m_aCharacters[nPortrait].SetupGoto(nPortrait, nCount, m_pManager);
        m_cTransitionCharacter.SetupGoto(3, nCount, m_pManager);
    }
}

void CSWGuiCharBar::SetExtent(const CSWGuiExtent& cExtent)  // Xbox 0x00334A20
{
    CSWGuiExtent cFill = cExtent;

    m_cExtent = cExtent;
    cFill.m_nLeft = 0;
    cFill.m_nTop = 0;
    m_cStartExtent = cExtent;
    m_cBorder.SetExtent(cExtent);
    if (m_nMaxValue > 0)
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            int nHeight = (int)((float)m_nCurValue / (float)m_nMaxValue * m_cStartExtent.m_nHeight);
            if (!m_bStartFromLeft)
            {
                m_cStartExtent.m_nTop += m_cStartExtent.m_nHeight - nHeight;
                cFill.m_nTop += nHeight - m_cStartExtent.m_nHeight;
            }
            m_cStartExtent.m_nHeight = nHeight;
        }
        else
        {
            int nWidth = (int)((float)m_nCurValue / (float)m_nMaxValue * m_cStartExtent.m_nWidth);
            if (!m_bStartFromLeft)
            {
                m_cStartExtent.m_nLeft += m_cStartExtent.m_nWidth - nWidth;
                cFill.m_nLeft += nWidth - m_cStartExtent.m_nWidth;
            }
            m_cStartExtent.m_nWidth = nWidth;
        }
    }
    m_cFill.SetExtent(cFill);
}

void CSWGuiCharBar::Draw(float fElapsed)  // Xbox 0x00333D60
{
    m_cBorder.Draw(fElapsed);
    if (AurGUISetupViewport(m_cStartExtent.m_nLeft, m_cStartExtent.m_nTop, m_cStartExtent.m_nWidth, m_cStartExtent.m_nHeight,
                            CSWGuiDrawable::NO_COLOURING, false, 1.0f) != 0)
    {
        m_cFill.Draw(fElapsed);
        AurGUICloseViewport();
    }
}
#endif
// PC 0x004DD4D0 GOG 0x00431EC0 Xbox 0x001308E0
template <> void CExoArrayList<CSWGuiFloatyText*>::DelIndex(int nIndex)
{
    num--;
    for (; nIndex < num; nIndex++)
    {
        element[nIndex] = element[nIndex + 1];
    }
}
// PC 0x006DCFD0 GOG 0x006DD3E0 Xbox 0x000F0750
void CSWGuiButtonToggle::SetSelected(BOOL bSelected)
{
    m_bIsSelected = bSelected;
}

#ifndef _XBOX
inline BOOL CSWGuiMainInterfaceAction::GetActive()  // PC 0x006DCFF0 GOG 0x006DD660
{
    return m_btnIcon.m_bActive != 0 ||
           m_btnUp.m_bActive != 0 ||
           m_btnDown.m_bActive != 0 || m_btnAction.m_bActive != 0;
}
#endif

#ifndef _XBOX
#ifndef _XBOX
void CSWGuiMainInterfaceAction::Draw(float fElapsed)  // PC 0x006DD020 GOG 0x006DD690
{
    if (m_btnAction.m_bVisible != 0)
    {
        m_btnAction.Draw(fElapsed);
    }
    if (m_btnUp.m_bVisible != 0)
    {
        m_btnUp.Draw(fElapsed);
    }
    if (m_btnDown.m_bVisible != 0)
    {
        m_btnDown.Draw(fElapsed);
    }
    if (m_btnIcon.m_bVisible != 0)
    {
        m_btnIcon.Draw(fElapsed);
    }
}
#endif
CSWGuiControl* CSWGuiMainInterfaceAction::HitCheckMouse(int nX, int nY)  // PC 0x006DD090 GOG 0x006DCC90
{
    CSWGuiControl* pControl = NULL;
    if (m_btnUp.HitCheckMouse(nX, nY) != 0)
    {
        pControl = &m_btnUp;
    }
    else if (m_btnDown.HitCheckMouse(nX, nY) != 0)
    {
        pControl = &m_btnDown;
    }
    else if (m_btnIcon.HitCheckMouse(nX, nY) != 0)
    {
        pControl = &m_btnIcon;
    }
    else if (m_btnAction.HitCheckMouse(nX, nY) != 0)
    {
        pControl = &m_btnAction;
    }
    return pControl;
}
#endif

#ifdef _XBOX
void CSWGuiMainInterfaceAction::Update(float fElapsed, BOOL bHidden)
{
    if (m_nFadeSteps != 0)
    {
        m_fFadeTimer -= fElapsed;
        if (m_fFadeTimer <= 0.0f)
        {
            m_nFadeSteps--;
            m_fFadeTimer = 0.1f;
        }

        float fAlpha = 1.0f;
        if (m_nFadeSteps != 0)
        {
            fAlpha = (0.1f - m_fFadeTimer) * 10.0f;
            if (m_nFadeSteps == 2)
            {
                fAlpha = 1.0f - fAlpha;
            }
        }
        if (!bHidden)
            m_lblIcon.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    }

    if (m_fSlideTimer > 0.0f)
    {
        m_fSlideTimer -= fElapsed;
        if (m_fSlideTimer <= 0.0f)
        {
            StopSlide();
        }
        else
        {
            CSWGuiExtent cExtentB = m_lblIconB.m_cExtent;
            CSWGuiExtent cExtent = m_lblIcon.m_cExtent;
            float fFraction = m_fSlideTimer * 10.0f;
            float fOffset = fFraction * m_cIconExtent.m_nHeight;
            if (cExtentB.m_nTop < 0)
            {
                cExtentB.m_nTop = -(int)fOffset;
                cExtent.m_nTop = cExtentB.m_nTop + cExtentB.m_nHeight;
            }
            else
            {
                cExtentB.m_nTop = (int)fOffset;
                cExtent.m_nTop = cExtentB.m_nTop - cExtent.m_nHeight;
            }
            m_lblIconB.SetExtent(cExtentB);
            m_lblIcon.SetExtent(cExtent);
        }
    }
}
#else
void CSWGuiMainInterfaceAction::Update(float fElapsed)  // PC 0x006DD110 GOG 0x006DD700
{
    if (m_nFadeSteps != 0)
    {
        m_fFadeTimer -= fElapsed;
        if (m_fFadeTimer <= 0.0f)
        {
            m_nFadeSteps--;
            m_fFadeTimer = 0.1f;
        }

        float fAlpha = 1.0f;
        if (m_nFadeSteps != 0)
        {
            fAlpha = (0.1f - m_fFadeTimer) * 10.0f;
            if (m_nFadeSteps == 2)
            {
                fAlpha = 1.0f - fAlpha;
            }
        }
        m_btnIcon.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_btnIcon.m_cHilite.m_cParams.m_fHilightAlpha = fAlpha;
    }
}
#endif

#ifdef _XBOX
// Xbox 0x000D7020
void CSWGuiMainInterfaceAction::SetIcon(const CResRef& cIcon, BOOL bEnabled,
                                        BOOL bHidden, unsigned char nSlide)
{
    if (m_fSlideTimer > 0.0f
            ? cIcon != m_lblIconB.m_cBorder.m_cParams.m_cFillImage
            : cIcon != m_lblIcon.m_cBorder.m_cParams.m_cFillImage)
    {
        if (nSlide != 0)
        {
            if (m_fSlideTimer > 0.0f)
            {
                StopSlide();
            }
            m_lblIconB.m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
            CSWGuiExtent cExtent = m_cIconExtent;
            cExtent.m_nLeft = 0;
            cExtent.m_nTop = nSlide != 1 ? -cExtent.m_nHeight : cExtent.m_nHeight;
            m_lblIconB.SetExtent(cExtent);
            cExtent.m_nTop += cExtent.m_nHeight;
            m_lblIcon.SetExtent(cExtent);
            m_lblIcon.SetVisible(FALSE);
            m_fSlideTimer = 0.1f;
        }
        else
        {
            StopSlide();
            m_lblIcon.m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
        }
        m_nFadeSteps = 0;
    }

    if (!bHidden)
    {
        m_lblIconB.m_cBorder.m_cParams.m_fHilightAlpha =
            bEnabled != 0 ? 1.0f : 0.25f;
        m_lblIcon.m_cBorder.m_cParams.m_fHilightAlpha =
            bEnabled != 0 ? 1.0f : 0.25f;
    }
}
#else
void CSWGuiMainInterfaceAction::SetIcon(const CResRef& cIcon,  // PC 0x006DD190 GOG 0x006DD780
                                        const CExoString& sToolTip,
                                        BOOL bEnabled, unsigned char nFadeSteps)
{
    if (cIcon != m_btnIcon.m_cBorder.m_cParams.m_cFillImage)
    {
        m_btnIcon.m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
        m_btnIcon.m_cHilite.m_cParams.SetFillImage(cIcon, FALSE);
        m_nFadeSteps = 0;
    }

    m_btnIcon.m_cBorder.m_cParams.m_fHilightAlpha =
        bEnabled ? 1.0f : 0.25f;
    m_btnIcon.m_cHilite.m_cParams.m_fHilightAlpha =
        bEnabled ? 1.0f : 0.25f;
}
#endif

#ifndef _XBOX
void CSWGuiTargetActionMenu::SetFriend(BOOL bFriend, BOOL bPoisoned)  // PC 0x006DD210 GOG 0x006DD800
{
    CExoString sScroll;

    if (bFriend)
    {
        if (bPoisoned)
        {
            CResRef cBar("POISON_BAR");
            m_cHealthBar.m_cFill.m_cParams.SetFillImage(cBar, FALSE);
        }
        else
        {
            CResRef cBar("FRIEND_BAR");
            m_cHealthBar.m_cFill.m_cParams.SetFillImage(cBar, FALSE);
        }
        sScroll = "lbl_miscroll_f";
    }
    else
    {
        if (bPoisoned)
        {
            CResRef cBar("POISON_BAR");
            m_cHealthBar.m_cFill.m_cParams.SetFillImage(cBar, FALSE);
        }
        else
        {
            CResRef cBar("ENEMY_BAR");
            m_cHealthBar.m_cFill.m_cParams.SetFillImage(cBar, FALSE);
        }
        sScroll = "lbl_miscroll_h";
    }

    for (int nAction = 0; nAction < 3; nAction++)
    {
        CResRef cScroll(sScroll);
        m_aActions[nAction].m_btnAction.m_cBorder.m_cParams.SetFillImage(
            cScroll, FALSE);
    }
}
#endif

#ifndef _XBOX
inline void CSWGuiTargetActionMenu::UpdateTimers(float fElapsed)  // PC 0x006DD320 GOG 0x006DCD10
{
    if (m_fFeedbackTimer != -1.0f)
    {
        m_fFeedbackTimer -= fElapsed;
        if (m_fFeedbackTimer <= 0.0f)
            m_fFeedbackTimer = -1.0f;
    }
    if (m_fMouseOverTimer != -1.0f)
    {
        m_fMouseOverTimer -= fElapsed;
        if (m_fMouseOverTimer <= 0.0f)
            m_fMouseOverTimer = -1.0f;
    }
}
#endif

#ifndef _XBOX
void CSWGuiTargetActionMenu::Draw(float fElapsed)  // PC 0x006DD380 GOG 0x006DE020
{
    if (m_bVisible != 0)
    {
        AurGUIStartLayer();
        if (AurGUISetupViewport(m_cExtent.m_nLeft, m_cExtent.m_nTop,
                                m_cExtent.m_nWidth, m_cExtent.m_nHeight,
                                CSWGuiDrawable::NO_COLOURING, false, 1.0f) != 0)
        {
            m_cHealthBackground.Draw(fElapsed);
            m_cNameBackground.Draw(fElapsed);
            m_cNameLabel.Draw(fElapsed);
            m_cHealthBar.Draw(fElapsed);
            for (int nAction = 0; nAction < 3; nAction++)
            {
                m_aActions[nAction].Draw(fElapsed);
            }
            AurGUICloseViewport();
        }
        AurGUIStopLayer();
    }
}
#endif

#ifndef _XBOX
char CSWGuiTargetActionMenu::IsTargetActionMenuControl(CSWGuiControl* pControl)  // PC 0x006DD440 GOG 0x006DCD70
{
    if (pControl == &m_cNameLabel || pControl == &m_cHealthBar ||
        pControl == &m_cNameBackground || pControl == &m_cHealthBackground)
    {
        return 1;
    }

    for (int nAction = 0; nAction < 3; nAction++)
    {
        if (pControl == &m_aActions[nAction].m_btnUp ||
            pControl == &m_aActions[nAction].m_btnDown ||
            pControl == &m_aActions[nAction].m_btnIcon ||
            pControl == &m_aActions[nAction].m_btnAction)
        {
            return 2;
        }
    }
    return 0;
}
#endif

#ifndef _XBOX
void CSWGuiCharButton::UpdateToolTipText()  // PC 0x006DD4C0 GOG 0x006DCDF0
{
    if (m_pCharacter != NULL)
    {
        if (m_pCharacter->m_nMaxForce != 0)
        {
            m_sToolTipText.Format("%s %s\n%s: %d/%d\n%s: %d/%d\n%s: %d\n%s: %d",
                m_pCharacter->m_sName.CStr(),
                m_pCharacter->m_sDescription.CStr(),
                g_pTlkTable->GetSimpleString(STRREF_VITALITY).CStr(),
                m_pCharacter->m_nCurHealth, m_pCharacter->m_nMaxHealth,
                g_pTlkTable->GetSimpleString(STRREF_FORCE).CStr(),
                m_pCharacter->m_nCurForce, m_pCharacter->m_nMaxForce,
                g_pTlkTable->GetSimpleString(STRREF_LEVEL).CStr(),
                m_pCharacter->m_nLevel,
                g_pTlkTable->GetSimpleString(STRREF_XP_NEEDED).CStr(),
                m_pCharacter->m_nXPNeeded);
        }
        else
        {
            m_sToolTipText.Format("%s %s\n%s: %d/%d\n%s: %d\n%s: %d",
                m_pCharacter->m_sName.CStr(),
                m_pCharacter->m_sDescription.CStr(),
                g_pTlkTable->GetSimpleString(STRREF_VITALITY).CStr(),
                m_pCharacter->m_nCurHealth, m_pCharacter->m_nMaxHealth,
                g_pTlkTable->GetSimpleString(STRREF_LEVEL).CStr(),
                m_pCharacter->m_nLevel,
                g_pTlkTable->GetSimpleString(STRREF_XP_NEEDED).CStr(),
                m_pCharacter->m_nXPNeeded);
        }
    }
}
#endif
#ifdef _XBOX
// Xbox 0x000D71A0
void CSWGuiMainInterfaceChar::Show(BOOL bShow, unsigned char nState,
                                   unsigned char nBuffCount,
                                   unsigned char nDebuffCount, BOOL bPicked)
{
    m_aLabels[LABEL_CHAR].SetVisible(bShow & 1);
    if (bPicked)
    {
        m_aLabels[LABEL_BACK].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_TEXT;
        m_aLabels[LABEL_PICKNPC].SetVisible(TRUE);
    }
    else
    {
        m_aLabels[LABEL_BACK].m_cBorder.m_cParams.m_vColor = m_vBackColor;
        m_aLabels[LABEL_PICKNPC].SetVisible(FALSE);
    }
#else
// PC 0x006DD720 GOG 0x006DE940
void CSWGuiMainInterfaceChar::Show(BOOL bShow, unsigned char nState,
                                   unsigned char nBuffCount,
                                   unsigned char nDebuffCount)
{
    m_aLabels[LABEL_CHAR].SetVisible(bShow & 1);
#endif
    m_aLabels[LABEL_BACK].SetVisible(bShow & 1);
    m_aBars[BAR_VIT].SetVisible(bShow & 1);
    m_aBars[BAR_FORCE].SetVisible(bShow & 1);
    m_aLabels[LABEL_DEBILATATED].SetVisible(bShow && (nState & PORTRAIT_DEBILITATED));
    m_aLabels[LABEL_DISABLED].SetVisible(bShow && (nState & PORTRAIT_DEAD));
    m_aLabels[LABEL_LEVELUP].SetVisible(bShow && (nState & PORTRAIT_LEVEL_UP));
    m_nBuffCount = nState != 0 ? 0 : nBuffCount;
    m_nDebuffCount = nState != 0 ? 0 : nDebuffCount;
#ifndef _XBOX
    m_cCharButton.SetVisible(bShow & 1);
#endif
}
// PC 0x006DD830 GOG 0x006DD050 Xbox 0x000D7680
void CSWGuiMainInterfaceChar::Adjust(float fElapsed)
{
    CSWGuiExtent cExtent;
    int nIndex;

    float fStep = fElapsed * 4.0f;

    cExtent = m_aBars[0].m_cExtent;
    float fRemaining = 1.0f - fStep;
    int nOffsetX =
        (int)((m_nEndX - m_nStartX) * fRemaining + m_nStartX - cExtent.m_nLeft);
    int nOffsetY =
        (int)((m_nEndY - m_nStartY) * fRemaining + m_nStartY - cExtent.m_nTop);

#ifndef _XBOX
    for (nIndex = 0; nIndex <= LABEL_CHAR; nIndex++)
#else
    for (nIndex = 0; nIndex <= LABEL_PICKNPC; nIndex++)
#endif
    {
        cExtent = m_aLabels[nIndex].m_cExtent;
        cExtent.m_nLeft += nOffsetX;
        cExtent.m_nTop += nOffsetY;
        m_aLabels[nIndex].SetExtent(cExtent);
    }

    for (nIndex = 0; nIndex < 2; nIndex++)
    {
        cExtent = m_aBars[nIndex].m_cExtent;
        cExtent.m_nLeft += nOffsetX;
        cExtent.m_nTop += nOffsetY;
        m_aBars[nIndex].SetExtent(cExtent);
    }

#ifndef _XBOX
    cExtent = m_cCharButton.m_cExtent;
    cExtent.m_nLeft += nOffsetX;
    cExtent.m_nTop += nOffsetY;
    m_cCharButton.SetExtent(cExtent);
#endif
}
// PC 0x006DD9B0 GOG 0x006DD1D0 Xbox 0x000D77C0
void CSWGuiMainInterfaceChar::DrawStack(float fElapsed, BOOL bLarge, BOOL bBuff)
{
    CSWGuiExtent cViewport = m_aLabels[LABEL_CHAR].m_cExtent;
    AurGUIStartLayer();
    if (AurGUISetupViewport(cViewport.m_nLeft, cViewport.m_nTop,
                            cViewport.m_nWidth, cViewport.m_nHeight,
                            CSWGuiDrawable::NO_COLOURING, false, 1.0f) != 0)
    {
        unsigned char nCount = bBuff ? m_nBuffCount : m_nDebuffCount;
        if (bLarge)
            nCount = min(nCount, MAX_LARGE_STACK_COUNT);
        else
            nCount = min(nCount, MAX_SMALL_STACK_COUNT);

        CSWGuiLabel* pLabel = bBuff ? &m_cBuffLabel : &m_cDebuffLabel;
        unsigned char nHeight = bLarge ? 16 : 8;
        CSWGuiExtent cOriginal = pLabel->m_cExtent;
        CSWGuiExtent cExtent = pLabel->m_cExtent;
        unsigned char nSpacing;
        if (nCount < MAX_SMALL_STACK_COUNT)
        {
            nSpacing = bLarge ? 10 : 5;
            if (bBuff)
                cExtent.m_nTop = cOriginal.m_nTop - (nCount - 1) * (nSpacing >> 1);
            else
                cExtent.m_nTop = cOriginal.m_nTop + (nCount - 1) * (nSpacing >> 1);
        }
        else
        {
            if (bBuff)
                cExtent.m_nTop = 1;
            else
                cExtent.m_nTop = cViewport.m_nHeight - nHeight - 1;
            if (bLarge)
            {
                switch (nCount)
                {
                case 5: nSpacing = 10; break;
                case 6: nSpacing = 8; break;
                case 7: nSpacing = 7; break;
                case 8: nSpacing = 6; break;
                case 9: nSpacing = 5; break;
                }
            }
            else
                nSpacing = 5;
        }
        for (int nIndex = 0; nIndex < nCount; nIndex++)
        {
            pLabel->SetExtent(cExtent);
            pLabel->Draw(fElapsed);
            if (bBuff)
                cExtent.m_nTop += nSpacing;
            else
                cExtent.m_nTop -= nSpacing;
            if ((nCount == 7 || nCount == 8) && (nIndex == 0 || nIndex == 2))
            {
                if (bBuff)
                    cExtent.m_nTop--;
                else
                    cExtent.m_nTop++;
            }
        }
        pLabel->SetExtent(cOriginal);
        AurGUICloseViewport();
    }
    AurGUIStopLayer();
}
// PC 0x006DDBC0 GOG 0x006DEAA0 Xbox 0x000D79D0
void CSWGuiMainInterfaceStatus::Initialize(CSWGuiMainInterface* pInterface,
                                           unsigned char nStatusEffect)
{
    CExoString sLabelName;

    m_nStatusEffect = nStatusEffect;
#ifdef _XBOX
    m_bWasEnabled = 0;
    m_bPaused = 0;
#endif

    switch (nStatusEffect)
    {
    case GUI_STATUS_JOURNAL:
        sLabelName = "LBL_JOURNAL";
        break;

    case GUI_STATUS_CREDITS:
        sLabelName = "LBL_CASH";
        break;

    case GUI_STATUS_XP:
        sLabelName = "LBL_PLOTXP";
        break;

    case GUI_STATUS_STEALTH_XP:
        sLabelName = "LBL_STEALTHXP";
        break;

    case GUI_STATUS_DARK_SHIFT:
        sLabelName = "LBL_DARKSHIFT";
        break;

    case GUI_STATUS_LIGHT_SHIFT:
        sLabelName = "LBL_LIGHTSHIFT";
        break;

    case GUI_STATUS_NET_SHIFT:
        m_cLabel.m_bVisible = 0;
        return;

    case GUI_STATUS_ITEM_RECEIVED:
        sLabelName = "LBL_ITEMRCVD";
        break;

    case GUI_STATUS_ITEM_LOST:
        sLabelName = "LBL_ITEMLOST";
        break;
#ifdef _XBOX

    case GUI_STATUS_INFLUENCE_GAIN:
        sLabelName = "LBL_INFLUENCE_RECV";
        break;

    case GUI_STATUS_INFLUENCE_LOST:
        sLabelName = "LBL_INFLUENCE_LOST";
        break;

    case GUI_STATUS_MAX_FP_GAIN:
        sLabelName = "LBL_MAX_FP_GAINED";
        break;

    case GUI_STATUS_MAX_FP_LOST:
        sLabelName = "LBL_MAX_FP_LOST";
        break;
#endif
    }

    pInterface->InitControl(m_cLabel, sLabelName, TRUE);
    m_cLabel.m_bVisible = 0;
    m_cLabel.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
}
// PC 0x006DDCC0 GOG 0x006DEBA0 Xbox 0x000D7AF0
void CSWGuiMainInterfaceStatus::Update(float fElapsed)
{
#ifdef _XBOX
    if (m_bPaused)
    {
        if (fElapsed > 0.0f)
        {
            m_cLabel.m_bVisible = m_bWasEnabled;
            m_bPaused = 0;
        }
    }
    else if (fElapsed == 0.0f)
    {
        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->IsPauseGUIVisible())
        {
            m_bWasEnabled = m_cLabel.m_bVisible;
            m_bPaused = 1;
            m_cLabel.m_bVisible = 0;
        }
    }
#endif
    if (m_cLabel.m_bVisible)
    {
#ifdef _XBOX
        if (m_bDisplayed && fElapsed > 0.0f)
#else
        if ((m_nDisplayFlags & STATUS_EFFECT_DISPLAYED) && fElapsed > 0.0f)
#endif
        {
            if (m_nStatusEffect != 0)
            {
                g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(GUI_STATUS_NEW_QUEST,
                                                                             0);
            }
#ifdef _XBOX
            m_bDisplayed = FALSE;
#else
            m_nDisplayFlags &= ~STATUS_EFFECT_DISPLAYED;
#endif
        }

        m_fDisplayTime -= fElapsed;
        if (m_fDisplayTime <= 0.0f)
        {
            m_cLabel.m_bVisible = 0;
        }
    }
}

#ifndef _XBOX
void CSWGuiMainInterface::SetActionDescription(const CExoString& sDescription)  // PC 0x006DDD40 GOG 0x006DD400
{
    m_cActionDescription.m_cText.m_cParams.SetText(sDescription);

    CSWGuiExtent cExtent = m_cActionDescription.m_cExtent;
    int nHeight = m_cActionDescription.m_cText.GetIdealHeight();
    cExtent.m_nHeight = nHeight;
    cExtent.m_nTop = m_nActionDescriptionBottom - nHeight;
    m_cActionDescription.SetExtent(cExtent);
    m_cActionDescriptionBackground.SetExtent(cExtent);
}
#endif
// PC 0x006DDDD0 GOG 0x006DD490
int CSWGuiMainInterface::SetTarget(OBJECT_ID nTargetId, int nFlags)
{
    if (m_nTargetId != nTargetId)
    {
        m_nTargetId = nTargetId;
        m_fTargetUpdateDelay = -1.0f;
    }
    return nTargetId;
}
// PC 0x006DDDF0 GOG 0x006DF090 Xbox 0x000D7EC0
void CSWGuiMainInterface::GetActionIcon(
    CSWSCombatRound* pCombatRound, CSWSObjectActionNode* pAction,
    CSWSCombatRoundAction* pCombatAction, int& nActionId,
    CResRef& cIcon, CResRef& cDefaultIcon)
{
    cIcon = "";
    cDefaultIcon = "";
    int nActionType = CSWSObject::ACTION_PHYSICAL_ATTACKS;
    if (pAction != NULL)
        nActionType = pAction->m_nActionId;

    switch (nActionType)
    {
    case CSWSObject::ACTION_PHYSICAL_ATTACKS:
        if (pCombatAction != NULL)
        {
            int nSpecialAttack = pCombatAction->m_nSpecialAttack;
            switch (pCombatAction->m_nActionType)
            {
            case CSWSCombatRoundAction::ACTION_ATTACK:
                cIcon = "i_attack";
                cDefaultIcon = "i_attackm";
                break;
            case CSWSCombatRoundAction::ACTION_EQUIP_ITEM:
                cIcon = "i_equip";
                cDefaultIcon = "i_equipm";
                break;
            case CSWSCombatRoundAction::ACTION_UNEQUIP_ITEM:
                cIcon = "i_unequip";
                cDefaultIcon = "i_equipm";
                break;
            case CSWSCombatRoundAction::ACTION_ITEM_CAST_SPELL:
                {
                    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->
                        GetItemByGameObjectID(pCombatAction->m_oidSpellItem);
                    if (pItem != NULL)
                    {
                        cIcon = pItem->GetIcon();
                        cDefaultIcon = "i_useitemm";
                    }
                }
                break;
            case CSWSCombatRoundAction::ACTION_CAST_SPELL:
                {
                    int nSpellId = pCombatAction->m_nSpellId;
                    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
                    if (pSpell != NULL)
                    {
                        cIcon = pSpell->m_resIcon;
                        cDefaultIcon = "i_powerm";
                    }
                }
                break;
            case CSWSCombatRoundAction::ACTION_SPECIAL_ATTACK:
                {
                    CSWFeat* pFeat = g_pRules->GetFeat(nSpecialAttack);
                    if (pFeat != NULL)
                    {
                        cIcon = pFeat->m_cIcon;
                        cDefaultIcon = "i_featm";
                    }
                }
                break;
            }
        }
        break;
    case CSWSObject::ACTION_COMBAT:
        if (pCombatAction != NULL)
        {
            switch (pCombatAction->m_nActionType)
            {
            case CSWSCombatRoundAction::ACTION_ATTACK:
                cIcon = "i_attack";
                cDefaultIcon = "i_attackm";
                break;
            case CSWSCombatRoundAction::ACTION_EQUIP_ITEM:
                cIcon = "i_equip";
                cDefaultIcon = "i_equipm";
                break;
            case CSWSCombatRoundAction::ACTION_UNEQUIP_ITEM:
                cIcon = "i_unequip";
                cDefaultIcon = "i_equipm";
                break;
            case CSWSCombatRoundAction::ACTION_ITEM_CAST_SPELL:
                {
                    CSWSItem* pItem = g_pAppManager->GetServerExoApp()->
                        GetItemByGameObjectID(pCombatAction->m_oidSpellItem);
                    if (pItem != NULL)
                    {
                        cIcon = pItem->GetIcon();
                        cDefaultIcon = "i_useitemm";
                    }
                }
                break;
            case CSWSCombatRoundAction::ACTION_CAST_SPELL:
                {
                    int nSpellId = pCombatAction->m_nSpellId;
                    CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
                    if (pSpell != NULL)
                    {
                        cIcon = pSpell->m_resIcon;
                        cDefaultIcon = "i_powerm";
                    }
                }
                break;
            case CSWSCombatRoundAction::ACTION_SWITCH_WEAPONS:
                cIcon = "i_swtchwpn";
                cDefaultIcon = "i_swtchwpn";
                break;
            case CSWSCombatRoundAction::ACTION_SPECIAL_ATTACK:
                {
                    CSWFeat* pFeat = g_pRules->GetFeat(pCombatAction->m_nSpecialAttack);
                    if (pFeat != NULL)
                    {
                        cIcon = pFeat->m_cIcon;
                        cDefaultIcon = "i_featm";
                    }
                }
                break;
            case CSWSCombatRoundAction::ACTION_STANCE:
                cIcon = "i_stancedef";
                cDefaultIcon = "i_stancedefm";
                break;
            }
        }
        else
        {
            CSWCCreature* pPlayer =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
            CSWSCreature* pCreature = NULL;
            if (pPlayer != NULL)
                pCreature = pPlayer->GetServerCreature();
            if (pCreature != NULL)
            {
                if (pCreature->IsInTotalDefense())
                {
                    cIcon = "i_stancedef";
                    cDefaultIcon = "i_stancedefm";
                }
                else
                {
                    cIcon = "i_attack";
                    cDefaultIcon = "i_attackm";
                }
            }
            else
            {
                cIcon = "i_attack";
                cDefaultIcon = "i_attackm";
            }
        }
        break;
    case CSWSObject::ACTION_ITEM_CAST_SPELL:
        {
            OBJECT_ID oidItem =
                (OBJECT_ID)pAction->m_pParameter[CSWSObjectActionNode::ITEM_SPELL_ITEM_PARAMETER];
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidItem);
            if (pItem != NULL)
            {
                cIcon = pItem->GetIcon();
                cDefaultIcon = "i_useitemm";
            }
        }
        break;
    case CSWSObject::ACTION_CAST_SPELL:
        {
            int nSpellId = (int)pAction->m_pParameter[CSWSObjectActionNode::SPELL_ID_PARAMETER];
            cIcon = g_pRules->m_pSpellArray->GetSpell(nSpellId)->m_resIcon;
            cDefaultIcon = "i_powerm";
        }
        break;
    }
}
// PC 0x006DE410 GOG 0x006DD4B0 Xbox 0x000D84E0
void CSWGuiMainInterface::ShowActionIcon(int& nIcon, const CResRef& cIcon,
                                         const CResRef& cDefaultIcon,
                                         BOOL bEnabled, BOOL bForce)
{
    if (bForce || cIcon != "")
    {
        if (cIcon.IsValid())
        {
            m_aActionIcons[nIcon].m_cBorder.m_cParams.SetFillImage(cIcon, FALSE);
        }
        else
        {
            m_aActionIcons[nIcon].m_cBorder.m_cParams.SetFillImage(cDefaultIcon,
                                                                   FALSE);
        }

        if (bEnabled || nIcon != 0)
        {
            m_aActionIcons[nIcon].m_cBorder.m_cParams.m_fHilightAlpha = 1.0f;
        }
        else
        {
            m_aActionIcons[0].m_cBorder.m_cParams.m_fHilightAlpha = 0.25f;
        }

        CSWGuiLabel* pIcon = &m_aActionIcons[nIcon];
        nIcon++;
        pIcon->SetVisible(TRUE);
    }
}
// PC 0x006DE4C0 GOG 0x006DF8F0 Xbox 0x000D85A0
void CSWGuiMainInterface::SetCombatMessage(unsigned long nMessage)
{
    if (m_fCombatMessageTime != -1.0f)
    {
        return;
    }

    switch (nMessage)
    {
    case 42476:
        if (g_pAppManager->GetClientExoApp()->GetAutoPaused())
        {
            return;
        }
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    case 42477:
        if (g_pAppManager->GetClientExoApp()->GetAutoPaused())
        {
            return;
        }
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    case 42478:
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_fCombatMessageTime = m_fCombatMessageDuration = 2.5f;
        break;
    case 47859:
        if (g_pAppManager->GetClientExoApp()->GetAutoPaused())
        {
            return;
        }
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_fCombatMessageTime = m_fCombatMessageDuration = 2.5f;
        break;
    case 47915:
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        break;
    case 111303:
#ifdef _XBOX
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_RED);
#else
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
#endif
        break;
    default:
        m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_fCombatMessageTime = m_fCombatMessageDuration = 2.5f;
        break;
    }

    m_nCombatMessage = nMessage;
    CExoString sMessage =
        g_pAppManager->GetClientExoApp()->GetGUIString(nMessage);
    m_lblCmbtmodemsg.m_cText.m_cParams.SetText(sMessage);
    m_lblCmbtmodemsg.m_cText.m_cParams.m_fAlpha = 1.0f;
}

#ifndef _XBOX
// PC 0x006DE600 GOG 0x006E0140
void CSWGuiMainInterface::UpdateGameMenu()
{
    if (g_pAppManager->GetServerExoApp()->GetPartyTable()->GetPartyItems()->m_nNewItems > 0)
    {
        if (!m_btnInv.m_cBorder.m_cParams.m_bPulsing)
        {
            m_btnInv.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
        }
    }
    else
    {
        m_btnInv.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
    }
    if (g_pAppManager->GetClientExoApp()->GetQuestJournal()->HasNewEntries())
    {
        if (!m_btnJou.m_cBorder.m_cParams.m_bPulsing)
        {
            m_btnJou.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
        }
    }
    else
    {
        m_btnJou.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
    }
}
#endif
// PC 0x006DE690 GOG 0x006E01D0 Xbox 0x000D8D60
void CSWGuiMainInterface::InitializeMap()
{
    BOOL bMapEnabled = FALSE;
    CSWSModule* pModule = g_pAppManager->GetServerExoApp()->GetModule();
    CExoString sArea;
    CExoString sMap;
    pModule->m_cAreaResRef.CopyToString(sArea);
    sMap.Format("lbl_map%s", sArea.CStr());

    if (pModule->m_pAreaMap->m_nExploredSize > 0)
    {
        float fScale = pModule->m_pAreaMap->m_fInverseZoom;
        CSWGuiBorderParams* pBorder;
#ifndef _XBOX
        {
            CResRef cMap(sMap);
            pBorder = &m_lblMap.m_cBorder.m_cParams;
            pBorder->SetFillImage(cMap, FALSE);
        }
#else
        m_lblMap.m_cBorder.m_cParams.SetFillImage(sMap, 0);
        pBorder = &m_lblMap.m_cBorder.m_cParams;
#endif
        pBorder->m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_MAP;
#ifndef _XBOX
        if (g_pAppManager->GetClientExoApp()->GetSWGuiManager() != NULL &&
            (g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth >= 1600 ||
             g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight >= 1200))
        {
            m_nMapWidth--;
            m_nMapHeight--;
        }
#endif
        {
            CSWGuiExtent cExtent(0, 0, (int)(m_nMapWidth * fScale),
                                (int)(m_nMapHeight * fScale));
            m_lblMap.SetExtent(cExtent);
        }
        bMapEnabled = TRUE;
    }

    CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions != NULL)
    {
        m_lblMapborder.m_bVisible = bMapEnabled && pOptions->m_bMiniMap;
        m_lblArrow.m_bVisible = bMapEnabled && pOptions->m_bMiniMap;
    }
}
#ifndef _XBOX
int CSWGuiMainInterface::StartRotation()  // PC 0x006DE880 GOG 0x006E03C0
{
    return (int)g_pAppManager->GetClientExoApp()->GetSWParty();
}
#endif
void CSWGuiMainInterface::ShowFlashingStatus(unsigned char nEffect)  // PC 0x006DE890 GOG 0x006E03D0 Xbox 0x000D8F50
{
    switch (nEffect)
    {
    case 4:
        m_aEffects[5].Show(FALSE);
        break;

    case 5:
        m_aEffects[4].Show(FALSE);
        break;

    case 3:
        m_aEffects[2].Show(FALSE);
        break;

    case 2:
        m_aEffects[3].Show(FALSE);
        break;
    }

    m_aEffects[nEffect].Show(TRUE);
}
// PC 0x006DE910 GOG 0x006E04D0 Xbox 0x000D8FE0
void CSWGuiMainInterface::OnCombatYButton()
{
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    CSWCCreature* pPlayer = pParty->GetPlayerCharacter();
    CSWSCreature* pServerCreature = pPlayer->GetServerCreature();

    if (pServerCreature != NULL)
    {
        CSWSCombatRound* pCombatRound = pServerCreature->m_pcCombatRound;
        if (pCombatRound != NULL && !pCombatRound->RemoveLastAction())
        {
            pServerCreature->ClearAllActions(TRUE);
        }
    }
}

#ifndef _XBOX
void CSWGuiMainInterface::UpdateAndDrawFogOfWar(CSWGuiExtent const& cExtent)  // PC 0x006DE950 GOG 0x006E0510
{
    CSWSAreaMap* pMap = g_pAppManager->GetServerExoApp()->GetModule()->GetAreaMap();
    if (pMap != NULL && pMap->m_nExploredSize > 0)
    {
        unsigned long nMapSize;
        int nMapWidth;
        int nMapHeight;
        unsigned long* pMapData = pMap->GetMapData(nMapSize, nMapWidth, nMapHeight);
        if (pMapData != NULL)
        {
            float fScaleX = (float)m_nMapWidth / nMapWidth;
            float fScaleY = (float)m_nMapHeight / nMapHeight;
            float fDotWidth = fScaleX * FOG_POINT_SPAN;
            float fDotHeight = fScaleY * FOG_POINT_SPAN;
            float fInverseX = 1.0f / fScaleX;
            int nOffsetX = (int)(fDotWidth * fInverseX * -0.5f);
            int nStartX = nOffsetX - (int)(cExtent.m_nLeft * fInverseX);
            int nEndX = nStartX + (int)(m_cMapViewport.m_nWidth * fInverseX) - 2 * nOffsetX;
            float fTop = (float)cExtent.m_nTop;
            float fInverseY = 1.0f / fScaleY;
            int nOffsetY = (int)(fDotHeight * fInverseY * -0.5f);
            int nStartY = nOffsetY - (int)(fTop * fInverseY);
            int nEndY = nStartY + (int)(m_cMapViewport.m_nHeight * fInverseY) - 2 * nOffsetY;
            float fY = fTop + nStartY * fScaleY;
            int nRowStart = nStartY * (nMapWidth + 1);
            if (nStartY < 0)
            {
                nRowStart += -nStartY * (nMapWidth + 1);
                fY -= nStartY * fScaleY;
                nStartY = 0;
            }
            if (nEndY > nMapHeight)
                nEndY = nMapHeight;
            if (nStartX < 0)
                nStartX = 0;
            if (nEndX > nMapWidth)
                nEndX = nMapWidth;

            for (int nY = nStartY; nY <= nEndY; nY++)
            {
                float fX = cExtent.m_nLeft + nStartX * fScaleX;
                for (int nX = nStartX; nX <= nEndX; nX++)
                {
                    int nPixel = nRowStart + nX;
                    if (!(pMapData[nPixel / CSWSAreaMap::EXPLORED_BITS_PER_WORD] &
                         (1 << (nPixel % CSWSAreaMap::EXPLORED_BITS_PER_WORD))))
                    {
                        m_pBlackDot->DrawBuffered(
                            (fX - fDotWidth * 0.5f) / m_cMapViewport.m_nWidth,
                            (fY - fDotHeight * 0.5f) / m_cMapViewport.m_nHeight,
                            fDotWidth / m_cMapViewport.m_nWidth,
                            fDotHeight / m_cMapViewport.m_nHeight,
                            0, 0.0f, Vector(-1.0f, -1.0f, -1.0f), 1.0f);
                    }
                    fX += fScaleX;
                }
                fY += fScaleY;
                nRowStart += nMapWidth + 1;
            }
            CAurGUIImage::FlushBuffer(CAurGUIImage::cm_fAlpha);
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnMenuButtonPressed(CSWGuiControl* pControl)  // PC 0x006DEC10 GOG 0x006E07D0
{
    if (pControl->m_bSelected)
    {
        CSWGuiButton* pButton = pControl->AsButton();
        int nMenu;

        if (pButton == &m_btnEqu)
        {
            nMenu = 0;
        }
        else if (pButton == &m_btnInv)
        {
            nMenu = 1;
        }
        else if (pButton == &m_btnChar)
        {
            nMenu = 2;
        }
        else if (pButton == &m_btnAbi)
        {
            nMenu = 3;
        }
        else if (pButton == &m_btnMsg)
        {
            nMenu = 4;
        }
        else if (pButton == &m_btnJou)
        {
            nMenu = 5;
        }
        else if (pButton == &m_btnMap ||
                 pButton == &m_btnMinimap)
        {
            nMenu = 6;
        }
        else
        {
            nMenu = 7;
        }

        if (g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowSWInGameGui(
                nMenu) != 0)
        {
#ifdef _XBOX
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI);
#else
            g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GUI, TRUE);
#endif
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnDefaultActionFocus(CSWGuiControl* pControl)  // PC 0x006DECE0 GOG 0x006DD560
{
    if (pControl->m_bSelected)
    {
        if (pControl->m_nIndex != m_nDefaultAction)
        {
            m_nDefaultAction = pControl->m_nIndex;
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnTargetActionFocus(CSWGuiControl* pControl)  // PC 0x006DED00 GOG 0x006E08A0
{
    if (pControl->m_bSelected)
    {
        m_cTargetActionMenu.m_nSelectedAction = pControl->m_nIndex - 6;
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnPauseButtonPressed(CSWGuiControl* pControl)  // PC 0x006DED20 GOG 0x006E09C0
{
    if (pControl->m_bSelected)
    {
        BOOL bPausedByCombat =
            g_pAppManager->GetClientExoApp()->GetPausedByCombat();

        g_pAppManager->GetClientExoApp()->SetPausedByCombat(bPausedByCombat == FALSE,
                                                          CGuiInGame::PAUSE_REASON_INPUT, FALSE);
        if (g_pAppManager->GetClientExoApp()->GetAutoPaused())
        {
            g_pAppManager->GetClientExoApp()->SetAutoPaused(FALSE, 0);
        }
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_PAUSE_GAME, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnSoloButtonPressed(CSWGuiControl* pControl)  // PC 0x006DEDA0 GOG 0x006E0A40
{
    if (pControl->m_bSelected)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()->ShowSoloModeQuery(0);
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnStealthButtonPressed(CSWGuiControl* pControl)  // PC 0x006DEDD0 GOG 0x006E0A70
{
    if (pControl->m_bSelected)
    {
        CSWCCreature* pPlayer =
            g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        if (pPlayer->IsStealthCapable())
        {
            g_pAppManager->GetClientExoApp()->GetSWParty()
                ->GetPlayerCharacter()
                ->PartyMenuStealth(0, NULL);
        }
    }
}
// PC 0x006DEE20 GOG 0x006E0C40
void CSWGuiMainInterface::OnCharacterEntered(CSWGuiControl* pControl)
{
    if (m_bSelectingUseItemTarget && pControl != NULL)
    {
        m_nUseItemTargetMember = pControl->m_nIndex - 1;
    }
}

// PC 0x006DEE40 GOG 0x006E0C60
void CSWGuiMainInterface::OnCharacterExited(CSWGuiControl* pControl)
{
    if (m_bSelectingUseItemTarget)
    {
        m_nUseItemTargetMember = -1;
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::ClearOneAction()  // PC 0x006DEE60 GOG 0x006E0C80
{
    if (m_btnClearone.m_bVisible != 0)
    {
        if (!g_pAppManager->GetClientExoApp()->ShowTutorialWindow(
                TUTORIAL_IN_COMBAT_Y_BUTTON, OBJECT_INVALID, OBJECT_INVALID, 0))
        {
            OnCombatYButton();
        }
    }
}
#endif
#ifndef _XBOX
void CSWGuiMainInterface::ClearAllActions()  // PC 0x006DEEA0 GOG 0x006E0CC0
{
    CSWParty* pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
    CSWCCreature* pPlayer = pParty->GetPlayerCharacter();

    if (pPlayer != NULL)
    {
        pPlayer->SetCombatMode(FALSE);
        pPlayer->ClearAllActions();
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
        m_fTargetUpdateDelay = -1.0f;
        m_fActionDescriptionTimer = -1.0f;
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::UpdateStickyTarget()  // PC 0x006DEEF0 GOG 0x006E0EB0
{
    BOOL bRotate = g_bMouseCameraRotateToggle;
    CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(m_oidStickyTarget);
    CSWCObject* pTarget = pObject != NULL ? pObject->AsSWCObject() : NULL;
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMouseLook)
        bRotate = !bRotate;
    if (pTarget != NULL && bRotate)
    {
        m_oidStickyTarget = 0;
        return;
    }

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    if (pTarget != NULL && pPlayer != NULL)
    {
        CSWGuiExtent cExtent = m_lblStickyReticle.m_cExtent;
        Vector vPoint;
        int nPoint = pTarget->GetReticlePoint(vPoint);
        int nSize = STICKY_RETICLE_MAX_SIZE;
        BOOL bFriendly = TRUE;
        if (nPoint == CSWCObject::RETICLE_POINT_UNAVAILABLE)
            return;

        Vector vOffset = pPlayer->m_vPosition - pTarget->m_vPosition;
        float fDistanceSquared = vOffset * vOffset;
        if (pTarget->AsSWCCreature() != NULL)
        {
            if (fDistanceSquared >= STICKY_RETICLE_FAR_RANGE * STICKY_RETICLE_FAR_RANGE)
                nSize = STICKY_RETICLE_CREATURE_MIN_SIZE;
            else if (fDistanceSquared > STICKY_RETICLE_NEAR_RANGE * STICKY_RETICLE_NEAR_RANGE)
            {
                double fScale = (sqrt(fDistanceSquared) - STICKY_RETICLE_NEAR_RANGE) /
                                (STICKY_RETICLE_FAR_RANGE - STICKY_RETICLE_NEAR_RANGE);
                nSize = STICKY_RETICLE_MAX_SIZE - (int)(fScale * (STICKY_RETICLE_MAX_SIZE - STICKY_RETICLE_CREATURE_MIN_SIZE));
            }
            bFriendly = !pTarget->IsHostile();
        }
        else
        {
            if (fDistanceSquared >= STICKY_RETICLE_OBJECT_FAR_RANGE * STICKY_RETICLE_OBJECT_FAR_RANGE)
                nSize = STICKY_RETICLE_OBJECT_MIN_SIZE;
            else if (fDistanceSquared > STICKY_RETICLE_NEAR_RANGE * STICKY_RETICLE_NEAR_RANGE)
            {
                double fScale = (sqrt(fDistanceSquared) - STICKY_RETICLE_NEAR_RANGE) /
                                (STICKY_RETICLE_OBJECT_FAR_RANGE - STICKY_RETICLE_NEAR_RANGE);
                nSize = STICKY_RETICLE_MAX_SIZE - (int)(fScale * (STICKY_RETICLE_MAX_SIZE - STICKY_RETICLE_OBJECT_MIN_SIZE));
            }
            if (pTarget->AsSWCDoor() != NULL && pTarget->AsSWCDoor()->m_bTrapDetected && pTarget->AsSWCDoor()->m_bTrap)
                bFriendly = FALSE;
            else if (pTarget->AsSWCTrigger() != NULL)
                bFriendly = !pTarget->IsHostile();
            else if ((pTarget->AsSWCPlaceable() != NULL && pTarget->AsSWCPlaceable()->m_bTrap && pTarget->AsSWCPlaceable()->m_bTrapDetected) ||
                     (pTarget->AsSWCPlaceable() != NULL && pTarget->AsSWCPlaceable()->IsHostile() &&
                      pTarget->AsSWCPlaceable()->GetServerObject()->GetReputation(pPlayer->GetServerObject()->GetId(), FALSE) <= CSWSObject::MAX_HOSTILE_REPUTATION))
                bFriendly = FALSE;
        }

        CSWGuiExtent cMargin = m_lblArrowMargin.m_cExtent;
        BOOL bShow = TRUE;
        if (nPoint == CSWCObject::RETICLE_POINT_BEHIND)
            bShow = FALSE;
        else if (cMargin.m_nLeft + STICKY_RETICLE_MARGIN > vPoint.m_fX ||
            cMargin.GetRight() - STICKY_RETICLE_MARGIN < vPoint.m_fX)
            bShow = FALSE;
        else if (cMargin.m_nTop + STICKY_RETICLE_MARGIN > vPoint.m_fY ||
            cMargin.GetBottom() - STICKY_RETICLE_MARGIN < vPoint.m_fY)
            bShow = FALSE;
        else
        {
            cExtent.m_nTop = (int)(vPoint.m_fY - nSize / 2);
            cExtent.m_nLeft = (int)(vPoint.m_fX - nSize / 2);
        }
        cExtent.m_nHeight = nSize;
        cExtent.m_nWidth = nSize;
        if (bShow)
        {
            m_lblStickyReticle.SetVisible(TRUE);
            m_lblStickyReticle.SetExtent(cExtent);
            CResRef cReticle(bFriendly ? "friendlyreticle" : "hostilereticle");
            m_lblStickyReticle.m_cBorder.m_cParams.SetFillImage(cReticle, FALSE);
            m_lblStickyReticle.m_cBorder.m_cParams.m_fHilightAlpha = 0.5f;
        }
        else
            m_lblStickyReticle.SetVisible(FALSE);
    }
    else
        m_lblStickyReticle.SetVisible(FALSE);
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::DisplayToolTipMessage()  // PC 0x006DF2F0 GOG 0x006DD580
{
    m_lblCmbtmodemsg.SetVisible(FALSE);
    m_cToolTip.SetVisible(TRUE);
    m_cCombatMessageBackground.SetVisible(TRUE);
    m_bToolTipShown = TRUE;
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::RemoveToolTipMessage()  // PC 0x006DF320 GOG 0x006DD5B0
{
    m_cToolTip.SetVisible(FALSE);
    if (m_cActionDescriptionState.m_bEnabled != 0)
    {
        m_lblCmbtmodemsg.SetVisible(TRUE);
    }
    m_cCombatMessageBackground.SetVisible(m_lblCmbtmodemsg.m_bVisible);
    m_bToolTipShown = FALSE;
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::SetupPauseGuiExtent(CSWGuiExtent* pExtent)  // PC 0x006DF370 GOG 0x006E12B0
{
    pExtent->m_nTop = 11;
    CClientOptions* pOptions =
        g_pAppManager->GetClientExoApp()->GetClientOptions();
    BOOL bShowGUI;
    if (pOptions != NULL)
    {
        bShowGUI = !pOptions->m_bHideInGameGUI;
    }
    else
    {
        bShowGUI = TRUE;
    }
    if (bShowGUI)
    {
        int nOffset = m_btnEqu.m_cExtent.m_nTop +
                      m_btnEqu.m_cExtent.m_nHeight - 1;
        pExtent->m_nTop += nOffset;
    }
    pExtent->m_nLeft = m_pManager->m_nWidth - pExtent->m_nWidth - 6;
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::ResetFont()  // PC 0x006DF3D0 GOG 0x006DD600
{
    CSWGuiPanel::ResetFont();
#ifndef _XBOX
    m_cTargetActionMenu.m_cNameLabel.ReSetFont();
#endif
#ifndef _XBOX
    m_cTargetActionMenu.m_cNameBackground.ReSetFont();
#endif
#ifndef _XBOX
    m_cTargetActionMenu.m_cHealthBackground.ReSetFont();
#endif
}
#endif
// PC 0x006DF410 GOG 0x006E1310 Xbox 0x000D9020
void CSWGuiFloatyText::CreateEntry(OBJECT_ID oidObject,
                                   const CExoString& sText,
                                   const Vector& vColor, float fDuration)
{
    m_fTimeLeft = fDuration;
    m_fDuration = fDuration;
    m_bActive = TRUE;
    m_oidObject = oidObject;
    m_cText.m_cParams.SetAlignment(CSWGuiTextParams::ALIGNMENT_CENTER);
    m_cText.m_cParams.SetText(sText);
    m_cText.m_cParams.SetColor(vColor);
    m_cText.m_cParams.m_fAlpha = 1.0f;
#ifdef _XBOX
    m_cText.m_cParams.SetFont("fnt_d16x16");
#else
    {
        CResRef cFont("fnt_d16x16");
        m_cText.m_cParams.SetBaseFont(cFont);
    }
#endif

    Vector vPosition;
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    CSWCObject* pObject = pClientExoApp->GetGameObject(m_oidObject);
    if (pObject != NULL)
    {
        pObject = pObject->AsSWCObject();
        if (pObject != NULL)
        {
            pObject->GetReticlePoint(vPosition);
            m_cExtent.m_nWidth = 200;
            m_cExtent.m_nHeight = m_cText.GetFontHeight();
            m_cExtent.m_nTop =
                (int)(vPosition.m_fY - 32.0 - m_cExtent.m_nHeight);
            m_cExtent.m_nLeft = (int)(vPosition.m_fX - 100.0f);
            SetExtent(m_cExtent);
            if (pObject->AsSWCCreature() != NULL)
            {
                CAurObject* pModel = pObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
#ifdef _XBOX
                g_pAppManager->GetClientExoApp()->GetModuleCamera();
#endif
                Vector vScreen =
                    g_pAppManager->GetClientExoApp()->GetModuleCamera()
                        ->MapToScreen(pModel->GetPosition(), true);
                m_nScreenX =
                    (short)(g_pAppManager->GetClientExoApp()->GetSWGuiManager()
                                ->m_nWidth *
                            vScreen.m_fX);
                m_nScreenY =
                    (short)(g_pAppManager->GetClientExoApp()->GetSWGuiManager()
                                ->m_nHeight *
                            vScreen.m_fY);
            }
        }
    }
}

// Dead code: not in the PC executable
BOOL CSWGuiFloatyText::IncrementPosition()
{
    if (++m_bActive <= SWGUI_FLOATY_TEXT_MAX_LINES)
    {
        m_cExtent.m_nTop -= m_cExtent.m_nHeight;
        SetExtent(m_cExtent);
        return TRUE;
    }
    return FALSE;
}
// PC 0x006DF5F0 GOG 0x006E1700
void CSWGuiMainInterface::OnSwapWeaponsPressed(CSWGuiControl* pControl)
{
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pCreature != NULL)
    {
        pCreature->ActionMenuSwitchWeapons(0, NULL);
    }
}
#ifndef _XBOX
// PC 0x006DF610 GOG 0x006DD640
void CSWGuiMainInterface::ResetPartyMemberItemUse()
{
    m_nUseItemTargetMember = -1;
    m_bSelectingUseItemTarget = FALSE;
}
#endif

#ifndef _XBOX
CSWGuiMainInterfaceAction::CSWGuiMainInterfaceAction()  // PC 0x006DF630 GOG 0x006E1750
{
    m_nFadeSteps = 0;
    m_bTarget = FALSE;
}
#endif

#ifdef _XBOX
// Xbox 0x000D9270
void CSWGuiMainInterfaceAction::Show(BOOL bActive, BOOL bEmpty, BOOL bArrow, BOOL bHidden)
{
    if (m_fSlideTimer > 0.0f)
    {
        if (!bActive)
        {
            StopSlide();
        }
    }
    else
    {
        m_lblIcon.SetExtent(bActive ? m_cIconExtent : m_cIconBExtent);
    }
    m_lbhBorder.SetExtent(bActive ? m_cBorderExtent : m_cBorderBExtent);
    m_lbhBorder.m_cBorder.m_cParams.SetFillImage(
        bEmpty ? "lbl_mibox03" : "lbl_mibox01", 0);
    m_lbhArrow.SetVisible(bArrow);
    if (bArrow)
    {
        m_lbhArrow.SetActive(bActive);
        m_lbhArrow.SetExtent(bActive ? m_cArrowExtent : m_cArrowBExtent);
    }
    if (bEmpty)
    {
        SetIcon("", 1, bHidden, 0);
    }
}
#else
void CSWGuiMainInterfaceAction::Show(BOOL bEmpty, BOOL bEnabled)  // PC 0x006DF6B0 GOG 0x006E17D0
{
    float fBorderAlpha;
    float fHiliteAlpha;

    if (bEmpty)
    {
        {
            CExoString sEmpty("");
            CResRef cEmpty("");

            SetIcon(cEmpty, sEmpty, TRUE, 0);
        }
        fBorderAlpha = 0.5f;
    }
    else
    {
        fBorderAlpha = 1.0f;
    }
    m_btnAction.m_cBorder.m_cParams.m_fHilightAlpha = fBorderAlpha;

    if (bEmpty)
    {
        fHiliteAlpha = 0.5f;
    }
    else
    {
        fHiliteAlpha = 1.0f;
    }
    m_btnAction.m_cHilite.m_cParams.m_fHilightAlpha = fHiliteAlpha;

    m_btnUp.SetVisible(bEnabled);
    m_btnDown.SetVisible(bEnabled);
}
#endif

CSWGuiMainInterfaceAction::~CSWGuiMainInterfaceAction()  // PC 0x006DF7D0 GOG 0x006E18F0 Xbox 0x000DC2C0
{
}

#ifndef _XBOX
void CSWGuiTargetActionMenu::SetNameLabel(const CExoString& sName)  // PC 0x006DF840 GOG 0x006DD910
{
    CExoString sText = sName;
    int nTokenStart = sText.Find('<');
    int nCustomStart = sText.Find('{');
    if (nTokenStart != -1 || nCustomStart != -1)
    {
        g_pSWTlkTable->ParseStr(
            sText,
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
            0, 1);
    }
    m_cNameLabel.m_cText.m_cParams.SetText(sText);

    CSWGuiExtent cExtent = m_cNameLabel.m_cExtent;
    cExtent.m_nHeight = m_cNameLabel.m_cText.GetIdealHeight();
    m_cNameLabel.SetExtent(cExtent);
    m_cNameBackground.SetExtent(cExtent);

    int nBottom = cExtent.m_nTop + cExtent.m_nHeight;
    cExtent = m_cHealthBar.m_cExtent;
    cExtent.m_nTop = nBottom + m_nHealthBarSpacing;
    m_cHealthBar.SetExtent(cExtent);
    m_cHealthBackground.SetExtent(cExtent);

    int nOffset = nBottom + m_nActionSpacing -
                  m_aActions[0].m_btnAction.m_cExtent.m_nTop;
    for (int nAction = 0; nAction < 3; nAction++)
    {
        CSWGuiButton& cButton0 = m_aActions[nAction].m_btnAction;
        CSWGuiButton& cButton1 = m_aActions[nAction].m_btnIcon;
        CSWGuiButton& cButton2 = m_aActions[nAction].m_btnUp;
        CSWGuiButton& cButton3 = m_aActions[nAction].m_btnDown;

        m_pMainInterface->ShiftControl(cButton1, nOffset);

        m_pMainInterface->ShiftControl(cButton0, nOffset);

        m_pMainInterface->ShiftControl(cButton2, nOffset);

        m_pMainInterface->ShiftControl(cButton3, nOffset);
    }
}
#endif

#ifndef _XBOX
void CSWGuiTargetActionMenu::UpdateNameLabel(CSWCObject* pTarget)  // PC 0x006DFAB0 GOG 0x006DDB80
{
    CExoString sName;
    if (pTarget != NULL)
    {
        CSWSObject* pServerObject = pTarget->GetServerObject();
        if (pServerObject != NULL)
        {

            CExoString sFeedback;
            unsigned long nFeedbackTime;
            pTarget->GetFeedbackInfo(sName, nFeedbackTime);
            if (nFeedbackTime == 0)
            {
                if (m_fFeedbackTimer > 0.0f)
                {
                    sName = g_pAppManager->GetClientExoApp()->GetGUIString(
                        m_nFeedbackStrRef);
                }
                else
                {
                    int nMenu = m_nSelectedAction;
                    int nActions;
                    if (m_aActions[nMenu].GetActive() &&
                        nMenu >= 0 &&
                        (nActions = m_aActionLists[nMenu].num) > 0)
                    {
                        CExoArrayList<CSWGuiInterfaceAction>& aActions =
                            m_aActionLists[nMenu];
                        CSWGuiInterfaceAction* pAction = NULL;
                        int nSelected =
                            m_aSelectedActions[m_nTargetType][nMenu];
                        if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
                        {
                            int nAction = 0;
                            if (nAction < nActions)
                            {
                                do
                                {
                                    if (aActions.element[nAction].m_nAction == nSelected)
                                        pAction = &aActions.element[nAction];
                                    nAction++;
                                } while (nAction < nActions);
                            }
                        }
                        if (pAction == NULL)
                            pAction = &aActions.element[0];
                        sName = pAction->m_sName;
#ifndef _XBOX
                        int nStackSize = pAction->m_nStackSize;
                        if (nStackSize > 1)
                            sName.Format("%s (%d)", sName.CStr(), nStackSize);
#endif
                    }
                    else
                    {
                        sName = pTarget->GetName();
                        if (pTarget->AsSWCPlaceable() != NULL)
                        {
                            CSWSPlaceable* pPlaceable =
                                pTarget->AsSWCPlaceable()->GetServerPlaceable();
                            if (pPlaceable != NULL &&
                                pPlaceable->m_bHasInventory &&
                                pPlaceable->AsSWSPlaceable()->GetItemCount(FALSE) == 0)
                            {
                                BOOL bUseSearch = FALSE;
                                g_pRules->Get2DArrays()->m_pPlaceables->GetINTEntry(
                                    pTarget->AsSWCPlaceable()->GetAppearance(),
                                    "UseSearch", &bUseSearch);
                                if (bUseSearch)
                                {
                                    sName = sName + " (" +
                                            g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_NOTHING) +
                                            ")";
                                }
                                else
                                {
                                    sName = sName + " (" +
                                            g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_EMPTY) +
                                            ")";
                                }
                            }
                        }
                    }
                }
            }
            m_cHealthBar.SetMaxValue(pServerObject->GetMaxHitPoints());
            m_cHealthBar.SetCurValue(pServerObject->GetCurrentHitPoints());
        }
    }
    SetNameLabel(sName);
    m_cNameLabel.m_cText.m_cParams.m_fAlpha = 1.0f;
}
#endif

#ifndef _XBOX
CSWGuiControl* CSWGuiTargetActionMenu::HitCheckMouse(int nX, int nY)  // PC 0x006DFF50 GOG 0x006DE0E0
{
    CSWGuiControl* pHit = NULL;

    if (m_bVisible != 0)
    {
        nX -= m_cExtent.m_nLeft;
        nY -= m_cExtent.m_nTop;
        if (m_cNameLabel.HitCheckMouse(nX, nY) != 0)
        {
            pHit = &m_cNameLabel;
        }
        else if (m_cHealthBar.HitCheckMouse(nX, nY) != 0)
        {
            pHit = &m_cHealthBar;
        }
        else
        {
            BOOL bActions = FALSE;
            for (int nList = 0; nList < 3 && !bActions; nList++)
            {
                if (m_aActionLists[nList].num != 0)
                {
                    bActions = TRUE;
                }
            }
            if (bActions)
            {
                for (int nAction = 0; nAction < 3 && pHit == NULL; nAction++)
                {
                    pHit = m_aActions[nAction].HitCheckMouse(nX, nY);
                }
            }
        }
    }

    if (m_bMouseOver != 0 && pHit == NULL)
    {
        m_fMouseOverTimer = 0.5f;
    }
    m_bMouseOver = pHit != NULL;
    return pHit;
}
#endif

#ifndef _XBOX
void CSWGuiTargetActionMenu::PositionMenu(CSWCCreature* pCreature,  // PC 0x006E0050 GOG 0x006DE1E0
                                        CSWCObject* pTarget)
{
    if (pTarget != NULL)
    {
        BOOL bActions = FALSE;
        m_bVisible = 1;
        for (int nMenu = 0; nMenu < 3 && !bActions; nMenu++)
        {
            if (m_aActionLists[nMenu].num != 0)
                bActions = TRUE;
        }

        int nOldHeight = m_cExtent.m_nHeight;
        if (bActions)
            m_cExtent.m_nHeight =
                m_aActions[0].m_btnAction.m_cExtent.GetBottom();
        else
            m_cExtent.m_nHeight = m_cHealthBar.m_cExtent.GetBottom();

        if (m_bMouseOver || m_fMouseOverTimer > 0.0f)
        {
            m_cExtent.m_nTop += nOldHeight - m_cExtent.m_nHeight;
        }
        else
        {
            Vector vPoint;
            int nPoint;
            if (pTarget->AsSWCCreature() != NULL)
                nPoint = pTarget->AsSWCCreature()->GetMenuPoint(vPoint);
            else
                nPoint = pTarget->GetReticlePoint(vPoint);

            int nWidth =
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth;
            int nHeight =
                g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight;

            if (nPoint != CSWCObject::RETICLE_POINT_UNAVAILABLE)
            {
                if (nPoint == CSWCObject::RETICLE_POINT_BEHIND)
                {
                    if (nWidth / 2 > vPoint.m_fX)
                        m_cExtent.m_nLeft = m_cBounds.GetRight() - m_cExtent.m_nWidth;
                    else
                        m_cExtent.m_nLeft = m_cBounds.m_nLeft;

                    if (m_cBounds.m_nTop + MENU_POINT_SPACING > vPoint.m_fY)
                        m_cExtent.m_nTop = m_cBounds.GetBottom() -
                            m_cExtent.m_nHeight - MENU_POINT_SPACING;
                    else if (m_cBounds.GetBottom() - MENU_POINT_SPACING < vPoint.m_fY)
                        m_cExtent.m_nTop = m_cBounds.m_nTop;
                    else if (nHeight / 2 > vPoint.m_fY)
                        m_cExtent.m_nTop = nHeight -
                            (int)(m_cExtent.m_nHeight + vPoint.m_fY +
                                  (float)MENU_POINT_SPACING);
                    else
                        m_cExtent.m_nTop = (int)(vPoint.m_fY -
                            (float)MENU_POINT_SPACING - m_cExtent.m_nHeight);
                }
                else
                {
                    float fLeft = vPoint.m_fX - m_cExtent.m_nWidth / 2;
                    if (m_cBounds.m_nLeft > fLeft)
                    {
                        m_cExtent.m_nLeft = m_cBounds.m_nLeft;
                        if (m_cBounds.m_nTop + MENU_POINT_SPACING > vPoint.m_fY)
                            m_cExtent.m_nTop = m_cBounds.m_nTop;
                        else if (m_cBounds.GetBottom() - MENU_POINT_SPACING < vPoint.m_fY)
                            m_cExtent.m_nTop = m_cBounds.GetBottom() -
                                m_cExtent.m_nHeight - MENU_POINT_SPACING;
                        else
                            m_cExtent.m_nTop = (int)(vPoint.m_fY -
                                (float)MENU_POINT_SPACING - m_cExtent.m_nHeight);
                    }
                    else if (vPoint.m_fX + m_cExtent.m_nWidth / 2 >
                             m_cBounds.GetRight())
                    {
                        m_cExtent.m_nLeft = m_cBounds.GetRight() - m_cExtent.m_nWidth;
                        if (m_cBounds.m_nTop + MENU_POINT_SPACING > vPoint.m_fY)
                            m_cExtent.m_nTop = m_cBounds.m_nTop;
                        else if (m_cBounds.GetBottom() - MENU_POINT_SPACING < vPoint.m_fY)
                            m_cExtent.m_nTop = m_cBounds.GetBottom() -
                                m_cExtent.m_nHeight - MENU_POINT_SPACING;
                        else
                            m_cExtent.m_nTop = (int)(vPoint.m_fY -
                                (float)MENU_POINT_SPACING - m_cExtent.m_nHeight);
                    }
                    else
                    {
                        if (m_cBounds.m_nTop + MENU_POINT_SPACING > vPoint.m_fY)
                        {
                            m_cExtent.m_nTop = m_cBounds.m_nTop;
                            m_cExtent.m_nLeft = (int)fLeft;
                        }
                        else if (m_cBounds.GetBottom() - MENU_POINT_SPACING < vPoint.m_fY)
                        {
                            m_cExtent.m_nTop = m_cBounds.GetBottom() -
                                m_cExtent.m_nHeight - MENU_POINT_SPACING;
                            m_cExtent.m_nLeft = (int)fLeft;
                        }
                        else
                        {
                            m_cExtent.m_nLeft = (int)vPoint.m_fX - m_cExtent.m_nWidth / 2;
                            m_cExtent.m_nTop = (int)vPoint.m_fY -
                                m_cExtent.m_nHeight - MENU_POINT_SPACING;
                        }
                    }
                }
            }

            m_cExtent.m_nLeft = max(m_cBounds.m_nLeft,
                min(m_cBounds.GetRight() - m_cExtent.m_nWidth, m_cExtent.m_nLeft));
            m_cExtent.m_nTop = max(m_cBounds.m_nTop,
                min(m_cBounds.GetBottom() - m_cExtent.m_nHeight, m_cExtent.m_nTop));
        }
    }
    else
    {
        m_bVisible = 0;
    }
}
#endif
#ifndef _XBOX
void CSWGuiTargetActionMenu::SelectNextAction(int nMenu)  // PC 0x006E0570 GOG 0x006DE700
{
    if (nMenu >= 0 && nMenu < 3 && m_aActionLists[nMenu].num != 0)
    {
        CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
        pParty->GetPlayerCharacter();

        CSWGuiInterfaceAction* pNext = NULL;
        int nSelected = m_aSelectedActions[m_nTargetType][nMenu];
        if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
        {
            for (int nAction = 0; nAction < m_aActionLists[nMenu].num;
                 nAction++)
            {
                if (m_aActionLists[nMenu].element[nAction].m_nAction ==
                    nSelected)
                {
                    if (nAction + 1 < m_aActionLists[nMenu].num)
                    {
                        pNext = &m_aActionLists[nMenu].element[nAction + 1];
                    }
                    else
                    {
                        pNext = &m_aActionLists[nMenu].element[0];
                    }
                    break;
                }
            }
        }

        if (m_aActionLists[nMenu].num > 1)
        {
            if (pNext == NULL)
            {
                pNext = &m_aActionLists[nMenu].element[1];
            }
            m_aSelectedActions[m_nTargetType][nMenu] = pNext->m_nAction;
            g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PlayGuiSound(
                CSWGuiManager::SOUND_ACTION_CHANGE);
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiTargetActionMenu::SelectPrevAction(int nMenu)  // PC 0x006E0640 GOG 0x006DE7D0
{
    if (nMenu >= 0 && nMenu < 3 && m_aActionLists[nMenu].num != 0)
    {
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();

        CSWGuiInterfaceAction* pPrev = NULL;
        int nSelected = m_aSelectedActions[m_nTargetType][nMenu];
        if (nSelected != -1)
        {
            for (int nAction = 0; nAction < m_aActionLists[nMenu].num;
                 nAction++)
            {
                if (m_aActionLists[nMenu].element[nAction].m_nAction ==
                    nSelected)
                {
                    if (nAction > 0)
                    {
                        pPrev = &m_aActionLists[nMenu].element[nAction - 1];
                    }
                    else
                    {
                        pPrev = &m_aActionLists[nMenu]
                                     .element[m_aActionLists[nMenu].num - 1];
                    }
                    break;
                }
            }
        }

        if (m_aActionLists[nMenu].num > 1)
        {
            if (pPrev == NULL)
            {
                pPrev = &m_aActionLists[nMenu]
                             .element[m_aActionLists[nMenu].num - 1];
            }
            m_aSelectedActions[m_nTargetType][nMenu] = pPrev->m_nAction;
            g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_SCROLL);
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiTargetActionMenu::DoTargetAction(int nMenu, BOOL bFromHotKey)  // PC 0x006E0710 GOG 0x006E1B60
{
    if (m_pMainInterface != NULL)
    {
        m_pMainInterface->ResetPartyMemberItemUse();
    }
    CExoArrayList<CSWGuiInterfaceAction>& lActions = m_aActionLists[nMenu];
    if (lActions.num != 0)
    {
        CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pPlayer = pClientApp->GetSWParty()->GetPlayerCharacter();
        CSWGuiInterfaceAction* pAction = NULL;
        int nSelected = m_aSelectedActions[m_nTargetType][nMenu];
        if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
        {
            for (int nAction = 0; nAction < lActions.num; nAction++)
            {
                if (lActions.element[nAction].m_nAction == nSelected)
                {
                    pAction = &lActions.element[nAction];
                    break;
                }
            }
        }
        if (pAction == NULL)
            pAction = &lActions.element[0];

        if (pPlayer != NULL && pAction != NULL)
        {
            CSWCObject* pGameObject = g_pAppManager->GetClientExoApp()->GetGameObject(
                pAction->m_oidTarget);
            if (pGameObject != NULL)
            {
                CSWCObject* pObject = pGameObject->AsSWCObject();
                if (pObject != NULL)
                {
                    if (pAction->m_bEnabled && pAction->m_pfnAction != NULL)
                    {
                        BOOL bStartCombat = FALSE;
                        if (pPlayer->m_bCombatMode == 0)
                        {
                            if (pClientApp->GetCombatMode() == 0 &&
                                m_nTargetType == CSWCCreature::TARGET_INTERFACE_HOSTILE)
                                bStartCombat = TRUE;
                            pPlayer->ClearAllQueuedCombatActions();
                            if ((m_nTargetType == CSWCCreature::TARGET_INTERFACE_DOOR_OR_CONTAINER &&
                                 pAction->m_nAction == CSWGuiInterfaceAction::ACTION_BASH) ||
                                m_nTargetType == CSWCCreature::TARGET_INTERFACE_HOSTILE)
                            {
                                m_pMainInterface->m_fCombatMessageTime = -1.0f;
                                m_pMainInterface->SetCombatMessage(
                                    CSWGuiMainInterface::STRREF_COMBAT_MODE_ENGAGED);
                            }
                        }
                        else if (pClientApp->GetAutoPaused())
                        {
                            pClientApp->GetInGameGui()->SetPaused(
                                TRUE, CGuiInGame::PAUSE_REASON_ACTION_SELECTED);
                        }
                        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PlayGuiSound(
                            CSWGuiManager::GUISOUND_ACTION_MENU_USE);
                        (pObject->*pAction->m_pfnAction)(pAction->m_nAction, pPlayer);
                        m_aActions[nMenu].Pulse(TRUE);
                        if (pPlayer->m_bCombatMode == 0)
                        {
                            if (bStartCombat)
                                pPlayer->SetCombatMode(TRUE);
                            if (pPlayer->GetServerCreature() != NULL)
                                pPlayer->GetServerCreature()->ClearAllActions(FALSE);
                        }
                    }
                    else
                    {
                        if (pAction->m_nDisabledReason != CSWGuiInterfaceAction::DISABLED_REASON_NONE)
                        {
                            switch (pAction->m_nDisabledReason)
                            {
                            case CSWGuiInterfaceAction::DISABLED_REASON_FORCE_POINTS:
                                m_nFeedbackStrRef = CSWGuiMainInterface::STRREF_FORCE_DEPLETED;
                                break;
                            case CSWGuiInterfaceAction::DISABLED_REASON_FORBIDDEN_ITEM:
                                m_nFeedbackStrRef = CSWGuiMainInterface::STRREF_RESTRICTED_BY_ARMOR;
                                break;
                            case CSWGuiInterfaceAction::DISABLED_REASON_REQUIRED_ITEM:
                                m_nFeedbackStrRef = CSWGuiMainInterface::STRREF_MISSING_ITEM;
                                break;
                            case CSWGuiInterfaceAction::DISABLED_REASON_RANGE:
                                m_nFeedbackStrRef = CSWGuiMainInterface::STRREF_TARGET_TOO_CLOSE;
                                break;
                            case CSWGuiInterfaceAction::DISABLED_REASON_FULL_HEALTH:
                                m_nFeedbackStrRef = CSWGuiMainInterface::STRREF_FULL_HEALTH;
                                break;
                            case CSWGuiInterfaceAction::DISABLED_REASON_DEAD:
                                m_nFeedbackStrRef = CSWGuiMainInterface::STRREF_PC_DEAD;
                                break;
                            }
                            m_fFeedbackTimer = 5.0f;
                        }
                        g_pAppManager->GetClientExoApp()->GetSWGuiManager()->PlayGuiSound(
                            CSWGuiManager::GUISOUND_ERROR_DEFAULT);
                    }
                }
            }
        }
    }
}
#endif

#ifndef _XBOX
BOOL CSWGuiCharButton::DisplayToolTip()  // PC 0x006E09C0 GOG 0x006DE8A0
{
    if (m_bVisible == 0)
    {
        return FALSE;
    }

    UpdateToolTipText();
#ifndef _XBOX
    g_pGuiMan->DisplayToolTip(m_sToolTipText);
#endif
#ifndef _XBOX
    m_bToolTipShown = 1;
#endif
    return TRUE;
}
#endif

#ifndef _XBOX
void CSWGuiCharButton::Draw(float fElapsed)  // PC 0x006E0A00 GOG 0x006DE8E0
{
#ifndef _XBOX
    if (m_bToolTipShown != 0 && m_pCharacter != NULL &&
        m_pCharacter->m_bToolTipDirty)
    {
        UpdateToolTipText();
        g_pGuiMan->ChangeToolTipText(m_sToolTipText);
        m_pCharacter->m_bToolTipDirty = FALSE;
    }
#endif
    CSWGuiButton::Draw(fElapsed);
}
#endif

void CSWGuiMainInterfaceChar::DrawEffects(float fElapsed, BOOL bLarge)  // Xbox 0x000D95A0
{
    if (m_aLabels[LABEL_CHAR].m_bVisible)
    {
        if (m_nBuffCount > 0)
            DrawStack(fElapsed, bLarge, TRUE);
        if (m_nDebuffCount > 0)
            DrawStack(fElapsed, bLarge, FALSE);
    }
}
// PC 0x006E0AB0 GOG 0x006DEC20 Xbox 0x0004B930
CSWGuiMainInterfaceStatus::CSWGuiMainInterfaceStatus()
{
}

#ifndef _XBOX
CSWGuiControl* CSWGuiMainInterface::HitCheckMouse(int nX, int nY)  // PC 0x006E0AC0 GOG 0x006DEC30
{
    CSWGuiControl* pControl = m_cTargetActionMenu.HitCheckMouse(nX, nY);

    if (pControl == NULL)
    {
        return CSWGuiPanel::HitCheckMouse(nX, nY);
    }
    return pControl;
}
#endif
// PC 0x006E0AF0 GOG 0x006DEC60 Xbox 0x000D95F0
void CSWGuiMainInterface::Update(float fElapsed)
{
    for (int nText = m_lFloatyText.num - 1; nText >= 0; nText--)
    {
#ifdef _XBOX
        if (m_lFloatyText[nText] != NULL)
            m_lFloatyText[nText]->Update(fElapsed);
#else
        if (m_lFloatyText.element[nText] != NULL)
            m_lFloatyText.element[nText]->Update(fElapsed);
#endif
    }

    if (m_fCombatMessageTime != -1.0f)
    {
        fElapsed = m_fCombatMessageTime - fElapsed;
        m_fCombatMessageTime = fElapsed;
        if (fElapsed <= 0.0f)
        {
            m_fCombatMessageTime = -1.0f;
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            int nMember = pClient->GetSWParty()->GetIndex(pClient->GetPlayerCreatureId());
            if (nMember >= 0)
            {
                CSWParty* pParty = pClient->GetSWParty();
#ifdef _XBOX
                EXOXBOXASSERT(0 <= nMember && nMember < 3);
                pParty->m_aPartyMemberData[nMember].SetCombatMessage(STRREF_COMBAT_MODE_ENGAGED);
#else
                pParty->m_aPartyMemberData[nMember].SetCombatMessage(STRREF_COMBAT_MODE_ENGAGED);
#endif
            }
        }
        else
        {
            float fAlpha = 1.0f;
            float fFraction = fElapsed / m_fCombatMessageDuration;
            if (fFraction < 0.5)
                fAlpha = fFraction + fFraction;
            m_lblCmbtmodemsg.m_cText.m_cParams.m_fAlpha = fAlpha;
        }
    }

#ifdef _XBOX
    CSWSCreature* pCreature = g_pAppManager->GetServerExoApp()->GetCreatureByGameObjectID(
        g_pAppManager->GetServerExoApp()->GetPlayerCreatureId());
    if (!m_cActionDescriptionState.m_bAttackJustQueued)
    {
        if (pCreature != NULL &&
            pCreature->m_oidAttemptedAttackTarget == OBJECT_INVALID &&
            pCreature->m_oidAttemptedSpellTarget == OBJECT_INVALID)
        {
            m_cActionDescriptionState.m_bTargetChanged = 0;
        }
    }
    else
    {
        m_cActionDescriptionState.m_bAttackJustQueued = 0;
    }
    m_lblSolomode.m_bVisible = g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bSoloMode;
#else
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    m_tbSolo.m_bVisible = g_pAppManager->GetServerExoApp()->GetPartyTable()->m_nNumMembers > 0;
    m_tbSolo.m_bIsSelected = g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bSoloMode;
    m_tbStealth.m_bVisible = pPlayer != NULL ? pPlayer->IsStealthCapable() : 0;
    m_tbStealth.m_bIsSelected = pPlayer != NULL ? pPlayer->m_nStealthState : 0;
    m_btnSwapWeapons.m_bVisible = pPlayer != NULL ? pPlayer->CanSwapWeapons() : 0;
    m_tbPause.m_bIsSelected = g_pAppManager->GetClientExoApp()->GetPausedByCombat();

    CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    BOOL bShowMenus = pOptions != NULL ? !pOptions->m_bHideInGameGUI : TRUE;
    m_btnEqu.SetVisible(bShowMenus);
    m_btnInv.SetVisible(bShowMenus);
    m_btnChar.SetVisible(bShowMenus);
    m_btnAbi.SetVisible(bShowMenus);
    m_btnMsg.SetVisible(bShowMenus);
    m_btnJou.SetVisible(bShowMenus);
    m_btnMap.SetVisible(bShowMenus);
    m_btnOpt.SetVisible(bShowMenus);
    m_lblMenubg.SetVisible(bShowMenus);
#endif
}

#ifdef _XBOX
enum
{
    XBOX_STRREF_STEALTH_ACTIVE = 48058
};

void CSWGuiMainInterface::UpdateActionDescription(CSWGuiControl* pControl)  // Xbox 0x000D9760
{
    CExoString sDescription;
    float fAlpha = 1.0f;

    if (m_fActionDescriptionTimer > 0.0f)
    {
        float fFraction = m_fActionDescriptionTimer / 5.0f;
        if (fFraction < 0.5f)
        {
            fAlpha = fFraction + fFraction;
        }
        sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(
            m_nActionDescription);
    }
    else if (m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                 .element[m_nSelectedAction].m_nAction == XBOX_ACTION_STEALTH)
    {
        CSWCCreature* pPlayer =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
        if (pPlayer != NULL)
        {
            CSWSCreature* pCreature = pPlayer->GetServerCreature();
            if (pCreature != NULL)
            {
                if (pCreature->m_nStealthMode == 1)
                {
                    sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(
                        XBOX_STRREF_STEALTH_ACTIVE);
                }
                else
                {
                    sDescription = m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                                       .element[m_nSelectedAction].m_sName;
                }
            }
        }
    }
    else
    {
        sDescription = m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                           .element[m_nSelectedAction].m_sName;
    }
    m_cActionDescription.m_cText.m_cParams.SetText(sDescription);
    if (!m_bActionBarHidden)
    {
        m_cActionDescription.m_cText.m_cParams.m_fAlpha = fAlpha;
    }
}
#else
void CSWGuiMainInterface::UpdateActionDescription()  // PC 0x006E0D90 GOG 0x006DEF00
{
    CExoString sDescription;
    float fAlpha = 1.0f;

    if (m_fActionDescriptionTimer > 0.0f)
    {
        float fFraction = m_fActionDescriptionTimer / 5.0f;
        if (fFraction < 0.5f)
        {
            fAlpha = fFraction + fFraction;
        }
        sDescription = g_pAppManager->GetClientExoApp()->GetGUIString(
            m_nActionDescription);
    }
    else if (m_aPersonalActions[m_nDefaultAction].GetActive() &&
             m_nDefaultAction >= 0)
    {
        int nCount = m_aPersonalActionLists[m_nDefaultAction].num;
        if (nCount > 0)
        {
            CSWGuiInterfaceAction* pAction = NULL;
            int nSelected = m_aSelectedPersonalActions[m_nDefaultAction];
            if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
            {
                int nAction = 0;
                if (nAction < nCount)
                {
                    do
                    {
                        if (m_aPersonalActionLists[m_nDefaultAction]
                                .element[nAction].m_nAction == nSelected)
                        {
                            pAction = &m_aPersonalActionLists[m_nDefaultAction]
                                           .element[nAction];
                        }
                        nAction++;
                    } while (nAction < nCount);
                }
            }
            if (pAction == NULL)
            {
                pAction = &m_aPersonalActionLists[m_nDefaultAction].element[0];
            }
            sDescription = pAction->m_sName;
#ifndef _XBOX
            int nStackSize = pAction->m_nStackSize;
            if (nStackSize > 1)
            {
                sDescription.Format("%s (%d)", sDescription.CStr(), nStackSize);
            }
#endif
        }
    }
    SetActionDescription(sDescription);
    m_cActionDescription.m_cText.m_cParams.m_fAlpha = fAlpha;
}
#endif
// PC 0x006E0F20 GOG 0x006E25E0 Xbox 0x000DA080
void CSWGuiMainInterface::UpdateActionQueue()
{
    CSWSCreature* pCreature = g_pAppManager->GetClientExoApp()->GetSWParty()->
        GetPlayerCharacter()->GetServerCreature();
    CSWSCombatRound* pCombatRound = pCreature->m_pcCombatRound;
    BOOL bCurrentAction = pCombatRound->m_bRoundStarted &&
        pCombatRound->GetCurrentAction() != 0;
    CExoString sDescription;
    CExoString sSeparator("-");
    CResRef cIcon;
    CResRef cDefaultIcon;
    int nIcon = 0;
    CExoLinkedListNode* pActionPos = pCreature->m_lQueuedActions.GetHeadPos();
    BOOL bCurrentShown = FALSE;

    while (pActionPos != NULL && nIcon < ACTION_QUEUE_ICON_COUNT)
    {
        CSWSObjectActionNode* pAction = pCreature->m_lQueuedActions.GetAtPos(pActionPos);
        if (pAction != NULL)
        {
            if (((pAction->m_nActionId == CSWSObject::ACTION_COMBAT && bCurrentAction) ||
                 pAction->m_nActionId == CSWSObject::ACTION_PHYSICAL_ATTACKS ||
                 pAction->m_nActionId == CSWSObject::ACTION_CAST_SPELL ||
                 pAction->m_nActionId == CSWSObject::ACTION_ITEM_CAST_SPELL) && !bCurrentShown)
            {
                int nActionId = -1;
                if (pCombatRound->m_pCurrentAction != NULL)
                {
                    bCurrentShown = TRUE;
                    GetActionIcon(pCombatRound, pAction, pCombatRound->m_pCurrentAction,
                                  nActionId, cIcon, cDefaultIcon);
                    ShowActionIcon(nIcon, cIcon, cDefaultIcon, bCurrentAction, FALSE);
                }
                else if (pAction->m_nActionId != CSWSObject::ACTION_COMBAT)
                {
                    GetActionIcon(pCombatRound, pAction, NULL,
                                  nActionId, cIcon, cDefaultIcon);
                    ShowActionIcon(nIcon, cIcon, cDefaultIcon, bCurrentAction, FALSE);
                    bCurrentShown = TRUE;
                }
            }

            if (pAction->m_nActionId == CSWSObject::ACTION_COMBAT && pCombatRound->m_pScheduledActions != NULL)
            {
                CExoLinkedListNode* pCombatPos = pCombatRound->m_pScheduledActions->GetHeadPos();
                if (pCombatPos != NULL)
                {
                    while (nIcon < ACTION_QUEUE_ICON_COUNT && pCombatPos != NULL)
                    {
                        CSWSCombatRoundAction* pCombatAction =
                            pCombatRound->m_pScheduledActions->GetAtPos(pCombatPos);
                        int nActionId;
                        GetActionIcon(pCombatRound, pAction, pCombatAction,
                                      nActionId, cIcon, cDefaultIcon);
                        ShowActionIcon(nIcon, cIcon, cDefaultIcon, bCurrentAction, FALSE);
                        pCombatRound->m_pScheduledActions->GetNext(pCombatPos);
                    }
                }
                else if (!bCurrentShown)
                {
                    int nActionId;
                    CSWSCombatRoundAction* pCurrentAction = pCombatRound->m_pCurrentAction;
                    GetActionIcon(pCombatRound, pAction, pCurrentAction,
                                  nActionId, cIcon, cDefaultIcon);
                    ShowActionIcon(nIcon, cIcon, cDefaultIcon, bCurrentAction, FALSE);
                }
            }
        }
        pCreature->m_lQueuedActions.GetNext(pActionPos);
    }

    while (nIcon < ACTION_QUEUE_ICON_COUNT)
        m_aActionIcons[nIcon++].SetVisible(FALSE);
}
// PC 0x006E1220 GOG 0x006DF6B0 Xbox 0x000DA360
void CSWGuiMainInterface::ShowActionQueue(BOOL bShow)
{
    if (bShow == m_cActionDescriptionState.m_bEnabled)
    {
        return;
    }

    BOOL bMoveMap = TRUE;
    m_cActionDescriptionState.m_bEnabled = bShow;
    if (!bShow && !m_lblActionQueueBackground.m_bVisible)
    {
        bMoveMap = FALSE;
    }

#ifdef _XBOX
    m_lblBg1.SetVisible(bShow);
    m_lblHighlight.SetVisible(bShow);
    m_lblActionQueueBackground.SetVisible(bShow);
    m_lblCmbtmodemsg.SetVisible(bShow);
#else
    for (int nIcon = 0; nIcon < 2; nIcon++)
    {
        m_aCombatbg[nIcon].SetVisible(bShow);
    }
    m_lblHighlight.SetVisible(bShow);
    m_lblActionQueueBackground.SetVisible(bShow);
    m_btnClearone.SetVisible(bShow);
    m_btnClearone2.SetVisible(bShow);
    m_btnClearall.SetVisible(bShow);
    if (!m_bToolTipShown)
    {
        m_lblCmbtmodemsg.SetVisible(bShow);
        m_cCombatMessageBackground.SetVisible(bShow);
    }
#endif
    for (int nIcon = 0; nIcon < ACTION_QUEUE_FIRST_ICON; nIcon++)
    {
        m_aActionIcons[nIcon].SetVisible(bShow);
    }

    int nOffset = m_nInterfaceOffset;
    if (!bShow)
    {
        nOffset = -nOffset;
        m_fCombatMessageTime = -1.0f;
    }
    if (bMoveMap)
    {
#ifdef _XBOX
        ShiftControl(m_lblIndicate, nOffset);
        ShiftControl(m_lblName, nOffset);
#endif
        ShiftControl(m_lblMapborder, nOffset);
        ShiftControl(m_lblMap, nOffset);
#ifdef _XBOX
        ShiftControl(m_pbHealth, nOffset);
#else
        ShiftControl(m_btnMinimap, nOffset);
#endif
        m_cMapViewport.m_nTop += nOffset;
        for (int nStatus = 0; nStatus < GUI_STATUS_COUNT; nStatus++)
        {
            m_aEffects[nStatus].ShiftControl(nOffset);
        }
    }
}
// PC 0x006E1460 GOG 0x006DFA30 Xbox 0x000DA5B0
void CSWGuiMainInterface::UpdatePortraits()
{
#ifdef _XBOX
    int nShown = 0;
#endif
    CSWParty* pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
#ifndef _XBOX
    CExoString sName;
#endif
    for (int nMember = 0; nMember < CSWParty::MAX_MEMBERS; nMember++)
    {
        CSWCCreature* pCreature = pParty->GetCharacter(nMember);
        CSWSCreature* pServer = pCreature != NULL ? pCreature->GetServerCreature() : NULL;
        BOOL bShow = pServer != NULL;
        unsigned char nState = 0;
        unsigned char nBuffCount = 0;
        unsigned char nDebuffCount = 0;
        int nPortrait = nMember;
        if (m_fPortraitTransitionTime > 0.0f)
        {
#ifdef _XBOX
            m_fActionBarAlpha = 0.0f;
            m_fActionBarIdleElapsed = 0.0f;
#endif
            switch (nMember)
            {
            case 0:
                nPortrait = 1;
                break;
            case 1:
                if (pParty->GetNumCharacters() == 2)
                {
                    nPortrait = 0;
                    bShow = FALSE;
                }
                else
                    nPortrait = 2;
                break;
            case 2:
                if (pParty->GetNumCharacters() == 2)
                    bShow = TRUE;
                nPortrait = 0;
                break;
            }
        }
        else if (pParty->GetNumCharacters() == 2)
        {
            if (nMember == 1)
            {
                bShow = FALSE;
                nPortrait = 2;
            }
            else if (nMember == 2)
                bShow = TRUE;
        }

        if (pServer != NULL)
        {
#ifdef _XBOX
            nShown++;
#else
            m_aCharacters[nPortrait].m_sName = pCreature->GetStats()->GetFirstName();
            m_aCharacters[nPortrait].m_sDescription = pCreature->GetStats()->GetLastName();
#endif
            m_aCharacters[nPortrait].SetPortrait(pCreature->GetPortrait(TRUE));
            int nPoisonState = pServer->m_nPoisonState;
            m_aCharacters[nPortrait].SetHealth(pServer->GetCurrentHitPoints(),
                                 pServer->GetMaxHitPoints(), nPoisonState);
#ifdef _XBOX
            int nCurForce = pServer->GetStats()->m_nCurrentForcePoints + (unsigned short)pServer->GetStats()->m_nTemporaryForcePoints;
            m_aCharacters[nPortrait].SetForce((short)nCurForce, pServer->GetMaxForcePoints());
#else
            CSWSCreatureStats* pStats = pServer->GetStats();
            int nMaxForce = pServer->GetMaxForcePoints();
            m_aCharacters[nPortrait].SetForce(pStats->GetCurrentForcePoints(), nMaxForce);
#endif
#ifndef _XBOX
            m_aCharacters[nPortrait].SetLevel(pServer->GetStats()->GetLevel());
            m_aCharacters[nPortrait].SetXPNeeded((int)(pServer->GetStats()->GetExpNeededForLevelUp() -
                                       pServer->GetStats()->GetExperience()) > 0 ?
                                  pServer->GetStats()->GetExpNeededForLevelUp() -
                                  pServer->GetStats()->GetExperience() : 0);
#endif
            if (pServer->GetDead() || pServer->GetDeadTemp())
                nState = CSWGuiMainInterfaceChar::PORTRAIT_DEAD;
#ifdef _XBOX
            else if (pServer->GetStats()->CanLevelUp() && !m_bActionBarHidden)
            {
                if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bAutoLevelUpNPCs &&
                    pCreature->GetId() != g_pAppManager->GetClientExoApp()->GetPlayerCreature()->GetId())
#else
            else if (pServer->GetStats()->CanLevelUp())
            {
                if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bAutoLevelUpNPCs &&
                    pCreature->GetId() != g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_nId &&
                    !pServer->m_bPlayerCreated)
#endif
                {
                    pServer->GetStats()->AutoLevelup(TRUE);
                }
                else
                {
                    nState = CSWGuiMainInterfaceChar::PORTRAIT_LEVEL_UP;
                    if (pCreature->m_bLevelUpSent)
                    {
                        g_pAppManager->GetClientExoApp()->GetInGameGui()->UpdateStatus(GUI_STATUS_LEVEL_UP, 0);
                        pCreature->m_bLevelUpSent = 0;
                    }
                }
            }
            else if (pServer->IsDebilitated(FALSE))
            {
                nState = CSWGuiMainInterfaceChar::PORTRAIT_DEBILITATED;
                if (nMember == 0)
                    SetCombatMessage(STRREF_DEBILITATED);
            }
            else
            {
#ifdef _XBOX
                int nEffectCount = pServer->GetEffectIconCount();
                for (int nIcon = 0; nIcon < nEffectCount; nIcon++)
                {
                    CEffectIconObject* pIcon = pServer->m_lstEffectIcons.element[nIcon];
                    if (pIcon->m_nGood)
                    {
                        if (pIcon->m_bGood)
                            nBuffCount++;
                        else
                            nDebuffCount++;
                    }
                }
#else
                int nIcon = 0;
                int nEffectCount = pServer->GetEffectIconCount();
                if (nEffectCount > 0)
                {
                    do
                    {
                        CEffectIconObject* pIcon = pServer->m_lstEffectIcons.element[nIcon];
                        if (pIcon->m_nGood)
                        {
                            if (pIcon->m_bGood)
                                nBuffCount++;
                            else
                                nDebuffCount++;
                        }
                        nIcon++;
                    } while (nIcon < nEffectCount);
                }
#endif
            }
#ifdef _XBOX
            if (!pServer->IsDebilitated(FALSE) && m_nCombatMessage == STRREF_DEBILITATED)
            {
                SetCombatMessage(STRREF_COMBAT_MODE_ENGAGED);
            }
            if (nMember == 0 && m_bSelectingUseItemTarget)
            {
                if (pServer->IsDebilitated(FALSE) || (pServer)->GetDead() ||
                    pServer->GetDeadTemp())
                {
                    m_bSelectingUseItemTarget = FALSE;
                }
            }
            if (m_bSelectingUseItemTarget && m_nUseItemTargetMember == nPortrait)
                m_aCharacters[nPortrait].Show(1, nState, nBuffCount, nDebuffCount, 1);
            else if (m_bSelectingUseItemTarget && m_nUseItemTargetMember == 1 && nPortrait == 2 &&
                     g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() == 2)
                m_aCharacters[2].Show(1, nState, nBuffCount, nDebuffCount, 1);
            else
                m_aCharacters[nPortrait].Show(1, nState, nBuffCount, nDebuffCount, 0);
#else
            if (!pServer->IsDebilitated(FALSE) && m_nCombatMessage == STRREF_DEBILITATED &&
                m_fCombatMessageTime == -1.0f)
            {
                m_lblCmbtmodemsg.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
                m_nCombatMessage = STRREF_COMBAT_MODE_ENGAGED;
                CExoString sMessage = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_COMBAT_MODE_ENGAGED);
                m_lblCmbtmodemsg.m_cText.m_cParams.SetText(sMessage);
                m_lblCmbtmodemsg.m_cText.m_cParams.m_fAlpha = 1.0f;
            }
            m_aCharacters[nPortrait].Show(TRUE, nState, nBuffCount, nDebuffCount);
#endif
            if (m_fPortraitTransitionTime > 0.0f && nPortrait == 0)
            {
#ifndef _XBOX
                m_cTransitionCharacter.m_sName = pCreature->GetStats()->GetFirstName();
                m_cTransitionCharacter.m_sDescription = pCreature->GetStats()->GetLastName();
#endif
                m_cTransitionCharacter.SetPortrait(pCreature->GetPortrait(TRUE));
#ifdef _XBOX
                m_cTransitionCharacter.SetHealth(pServer->GetCurrentHitPoints(),
                    pServer->GetMaxHitPoints(), pServer->m_nPoisonState);
#else
                int nTransitionPoisonState = pServer->m_nPoisonState;
                m_cTransitionCharacter.SetHealth(pServer->GetCurrentHitPoints(),
                    pServer->GetMaxHitPoints(), nTransitionPoisonState);
#endif
#ifdef _XBOX
                int nTransitionForce = pServer->GetStats()->m_nCurrentForcePoints + (unsigned short)pServer->GetStats()->m_nTemporaryForcePoints;
                m_cTransitionCharacter.SetForce((short)nTransitionForce, pServer->GetMaxForcePoints());
#else
                CSWSCreatureStats* pTransitionStats = pServer->GetStats();
                int nTransitionMaxForce = pServer->GetMaxForcePoints();
                m_cTransitionCharacter.SetForce(pTransitionStats->GetCurrentForcePoints(), nTransitionMaxForce);
#endif
#ifndef _XBOX
                m_cTransitionCharacter.SetLevel(pServer->GetStats()->GetLevel());
                m_cTransitionCharacter.SetXPNeeded((int)(pServer->GetStats()->GetExpNeededForLevelUp() -
                    pServer->GetStats()->GetExperience()) > 0 ?
                    pServer->GetStats()->GetExpNeededForLevelUp() - pServer->GetStats()->GetExperience() : 0);
#endif
#ifdef _XBOX
                m_cTransitionCharacter.Show(1, nState, nBuffCount, nDebuffCount, 0);
#else
                m_cTransitionCharacter.Show(TRUE, nState, nBuffCount, nDebuffCount);
#endif
            }
        }
        if (!bShow)
#ifdef _XBOX
            m_aCharacters[nMember].Show(0, 0, 0, 0, 0);
#else
            m_aCharacters[nMember].Show(FALSE, 0, 0, 0);
#endif
    }
#ifdef _XBOX
    m_lblBg2.m_bVisible = nShown > 1;
#endif
}

#ifndef _XBOX
void CSWGuiMainInterface::UpdateIndicator(float fElapsed)  // PC 0x006E1B70 GOG 0x006E28E0
{
    CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(m_nTargetId);
    BOOL bTarget = FALSE;
    int nPoint = 0;
    int nSize = STICKY_RETICLE_MAX_SIZE;
    Vector vPoint;
    CResRef cReticle;
    CResRef cArrow;
    CSWGuiExtent cExtent;
    int nWidth = m_pManager->m_nWidth;
    int nHeight = m_pManager->m_nHeight;

    if (pObject != NULL && pObject->AsSWCObject() != NULL)
    {
        CSWCObject* pTarget = pObject->AsSWCObject();
        BOOL bFriendly = TRUE;
        int nPoisonState = 0;
        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
        bTarget = TRUE;
        nPoint = pTarget->GetReticlePoint(vPoint);
        if (nPoint != CSWCObject::RETICLE_POINT_UNAVAILABLE)
        {
            switch (pObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                {
                    CSWSCreature* pCreature = pTarget->AsSWCCreature()->GetServerCreature();
                    bFriendly = !pTarget->IsHostile() && !g_pAppManager->GetClientExoApp()->GetTargetChanging();
                    int nCreaturePoison = pCreature != NULL ? pCreature->m_nPoisonState : 0;
                    nPoisonState = nCreaturePoison;
                    Vector vOffset = pPlayer->m_vPosition - pTarget->m_vPosition;
                    float fDistanceSquared = vOffset * vOffset;
                    if (fDistanceSquared >= STICKY_RETICLE_FAR_RANGE * STICKY_RETICLE_FAR_RANGE)
                        nSize = STICKY_RETICLE_CREATURE_MIN_SIZE;
                    else if (fDistanceSquared > STICKY_RETICLE_NEAR_RANGE * STICKY_RETICLE_NEAR_RANGE)
                        nSize = STICKY_RETICLE_MAX_SIZE - (int)(((sqrt(fDistanceSquared) - STICKY_RETICLE_NEAR_RANGE) / (STICKY_RETICLE_FAR_RANGE - STICKY_RETICLE_NEAR_RANGE)) * (STICKY_RETICLE_MAX_SIZE - STICKY_RETICLE_CREATURE_MIN_SIZE));

                    if (bFriendly)
                    {
                        cReticle = "friendlyreticle2";
                        cArrow = "friendlyarrow";
                    }
                    else
                    {
                        if (g_pAppManager->GetClientExoApp()->GetCombatMode())
                        {
                            cReticle = "combatreticle";
                            if (m_fTargetUpdateDelay > 0.0f)
                            {
                                m_fTargetUpdateDelay -= fElapsed;
                                if (m_fTargetUpdateDelay <= 0.0f)
                                    m_fTargetUpdateDelay = 0.0f;
                                else
                                    nSize += (int)((1.0f - (0.5f - m_fTargetUpdateDelay) * 2.0f) * STICKY_RETICLE_MAX_SIZE);
                            }
                            else if (m_fTargetUpdateDelay == -1.0f)
                            {
                                nSize += STICKY_RETICLE_MAX_SIZE;
                                m_fTargetUpdateDelay = 0.5f;
                            }
                        }
                        else
                            cReticle = "hostilereticle2";
                        cArrow = "hostilearrow";
                    }
                }
                break;
            case SW_OBJECT_TYPE_TRIGGER:
            case SW_OBJECT_TYPE_PLACEABLE:
            case SW_OBJECT_TYPE_DOOR:
                {
                    CSWCDoor* pDoor = pTarget->AsSWCDoor();
                    CSWCPlaceable* pPlaceable = pTarget->AsSWCPlaceable();
                    CSWCTrigger* pTrigger = pTarget->AsSWCTrigger();
                    if (pDoor != NULL && pDoor->m_bTrapDetected && pDoor->m_bTrap)
                        bFriendly = FALSE;
                    else if (pTrigger != NULL)
                        bFriendly = !pTrigger->IsHostile();
                    else if (pPlaceable != NULL)
                    {
                        if (pPlaceable->m_bTrap && pPlaceable->m_bTrapDetected)
                            bFriendly = FALSE;
                        else if (pPlaceable->IsHostile())
                        {
                            if (pPlaceable->GetServerObject()->GetReputation(pPlayer->GetServerObject()->GetId(), FALSE) <= CSWSObject::MAX_HOSTILE_REPUTATION)
                                bFriendly = FALSE;
                        }
                    }
                    Vector vOffset = pPlayer->m_vPosition - pTarget->m_vPosition;
                    float fDistanceSquared = vOffset * vOffset;
                    if (fDistanceSquared >= STICKY_RETICLE_OBJECT_FAR_RANGE * STICKY_RETICLE_OBJECT_FAR_RANGE)
                        nSize = STICKY_RETICLE_OBJECT_MIN_SIZE;
                    else if (fDistanceSquared > STICKY_RETICLE_NEAR_RANGE * STICKY_RETICLE_NEAR_RANGE)
                        nSize = STICKY_RETICLE_MAX_SIZE - (int)(((sqrt(fDistanceSquared) - STICKY_RETICLE_NEAR_RANGE) / (STICKY_RETICLE_OBJECT_FAR_RANGE - STICKY_RETICLE_NEAR_RANGE)) * (STICKY_RETICLE_MAX_SIZE - STICKY_RETICLE_OBJECT_MIN_SIZE));
                    cReticle = bFriendly ? "friendlyreticle2" : "hostilereticle2";
                    cArrow = bFriendly ? "friendlyarrow" : "hostilearrow";
                }
                break;
            default:
                return;
            }
        }
        m_cTargetActionMenu.SetFriend(bFriendly, nPoisonState);
        if (nPoint != CSWCObject::RETICLE_POINT_UNAVAILABLE)
        {
            float fRotation = 0.0f;
            CSWGuiExtent cMargin = m_lblArrowMargin.m_cExtent;
            if (nPoint == CSWCObject::RETICLE_POINT_BEHIND)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                if (vPoint.m_fX < nWidth / 2)
                {
                    fRotation = 180.0f;
                    cExtent.m_nLeft = cMargin.GetRight() - nSize;
                }
                else
                    cExtent.m_nLeft = cMargin.m_nLeft;
                if (vPoint.m_fY < cMargin.m_nTop + STICKY_RETICLE_MARGIN)
                    cExtent.m_nTop = cMargin.GetBottom() - nSize;
                else if (vPoint.m_fY > cMargin.GetBottom() - STICKY_RETICLE_MARGIN)
                    cExtent.m_nTop = cMargin.m_nTop;
                else if (vPoint.m_fY < nHeight / 2)
                    cExtent.m_nTop = nHeight - (int)(vPoint.m_fY + 16.0f);
                else
                    cExtent.m_nTop = (int)(vPoint.m_fY - 16.0f);
            }
            else if (vPoint.m_fX < cMargin.m_nLeft + STICKY_RETICLE_MARGIN)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nLeft = cMargin.m_nLeft;
                if (vPoint.m_fY < cMargin.m_nTop + STICKY_RETICLE_MARGIN)
                    cExtent.m_nTop = cMargin.m_nTop;
                else if (vPoint.m_fY > cMargin.GetBottom() - STICKY_RETICLE_MARGIN)
                    cExtent.m_nTop = cMargin.GetBottom() - nSize;
                else
                    cExtent.m_nTop = (int)(vPoint.m_fY - 16.0f);
            }
            else if (vPoint.m_fX > cMargin.GetRight() - STICKY_RETICLE_MARGIN)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nLeft = cMargin.GetRight() - nSize;
                fRotation = 180.0f;
                if (vPoint.m_fY < cMargin.m_nTop + STICKY_RETICLE_MARGIN)
                    cExtent.m_nTop = cMargin.m_nTop;
                else if (vPoint.m_fY > cMargin.GetBottom() - STICKY_RETICLE_MARGIN)
                    cExtent.m_nTop = cMargin.GetBottom() - nSize;
                else
                    cExtent.m_nTop = (int)(vPoint.m_fY - 16.0f);
            }
            else if (vPoint.m_fY < cMargin.m_nTop + STICKY_RETICLE_MARGIN)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nTop = cMargin.m_nTop;
                cExtent.m_nLeft = (int)(vPoint.m_fX - 16.0f);
                fRotation = 270.0f;
            }
            else if (vPoint.m_fY > cMargin.GetBottom() - STICKY_RETICLE_MARGIN)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nTop = cMargin.GetBottom() - nSize;
                cExtent.m_nLeft = (int)(vPoint.m_fX - 16.0f);
                fRotation = 90.0f;
            }
            else
            {
                cExtent.m_nTop = (int)(vPoint.m_fY - nSize / 2);
                cExtent.m_nLeft = (int)(vPoint.m_fX - nSize / 2);
            }
            cExtent.m_nHeight = nSize;
            cExtent.m_nWidth = nSize;
            m_lblReticle.SetExtent(cExtent);
            m_lblReticle.m_cBorder.m_cParams.m_fRotation = fRotation;
            m_lblReticle.m_cBorder.m_cParams.SetFillImage(cReticle, FALSE);
        }
    }
    m_lblReticle.SetVisible(nPoint != CSWCObject::RETICLE_POINT_UNAVAILABLE);
    m_cTargetActionMenu.m_bVisible = bTarget;
    UpdateStickyTarget();
}
#endif
// PC 0x006E2370 GOG 0x006E30E0
void CSWGuiMainInterface::DrawMap(float fElapsed)
{
    CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    if (pOptions == NULL || pOptions->m_bMiniMap)
    {
        if (g_pAppManager->GetServerExoApp()->GetPartyTable()->m_bDisableMap)
        {
#ifdef _XBOX
            m_lblMapborder.SetVisible(0);
#else
            m_btnMinimap.SetVisible(FALSE);
            m_lblMap.SetVisible(FALSE);
            m_lblMapborder.SetVisible(FALSE);
#endif
            return;
        }
        CSWSAreaMap* pMap = g_pAppManager->GetServerExoApp()->GetModule()->GetAreaMap();
        if (pMap != NULL && pMap->m_nExploredSize > 0)
        {
#ifdef _XBOX
            m_lblMapborder.SetVisible(1);
#else
            if (m_lblMap.m_cBorder.m_cParams.m_cFillImage == "")
                InitializeMap();
#endif

            CSWGuiExtent cExtent = m_lblMap.m_cExtent;
            float fScale = pMap->m_fInverseZoom;
            int nMapX;
            int nMapY;
            pMap->GetPartyMemberMapLocation(0, nMapX, nMapY);
#ifdef _XBOX
            nMapX = m_nMapWidth * nMapX / MINIMAP_SOURCE_WIDTH;
            nMapY = m_nMapHeight * nMapY / MINIMAP_SOURCE_HEIGHT;
#else
            nMapX = (int)((float)m_nMapWidth * nMapX / MINIMAP_SOURCE_WIDTH);
            nMapY = (int)((float)m_nMapHeight * nMapY / MINIMAP_SOURCE_HEIGHT);
#endif
            cExtent.m_nLeft = (int)((m_cMapViewport.m_nWidth / 2) - (nMapX * fScale));
            cExtent.m_nTop = (int)((m_cMapViewport.m_nHeight / 2) - (nMapY * fScale));
            m_lblMap.SetExtent(cExtent);

#ifdef _XBOX
            m_lblArrow.m_cBorder.m_cParams.m_fRotation =
                pMap->GetPartyMemberMapOrientation(0);
#else
            m_lblArrow.m_cBorder.m_cParams.m_fRotation =
                pMap->GetMapRotateCCWFromWorldOrientation(
                    -g_pAppManager->GetClientExoApp()->GetModuleCamera()->GetOrientation().zdir());
#endif

            AurGUIStartLayer();
            if (AurGUISetupViewport(m_cMapViewport.m_nLeft, m_cMapViewport.m_nTop,
                                    m_cMapViewport.m_nWidth, m_cMapViewport.m_nHeight,
                                    CGuiInGame::COLOR_BLACK, false, m_fAlpha))
            {
                m_lblMap.Draw(fElapsed);
#ifndef _XBOX
                UpdateAndDrawFogOfWar(cExtent);
#endif
                m_lblArrow.Draw(fElapsed);
                AurGUICloseViewport();
            }
            AurGUIStopLayer();
#ifndef _XBOX
            m_btnMinimap.SetVisible(TRUE);
            m_lblMapborder.SetVisible(TRUE);
            return;
#endif
        }
    }
#ifndef _XBOX
    m_btnMinimap.SetVisible(FALSE);
#endif
}

inline CSWGuiFloatyText* NewFloatyText()
{
    return new CSWGuiFloatyText;
}
// PC 0x006E2610 GOG 0x006E0470 Xbox 0x000DB900
void CSWGuiMainInterface::RemoveFloatyText(CSWGuiFloatyText* pFloatyText)
{
    if (pFloatyText != NULL)
    {
        int nIndex = m_lFloatyText.IndexOf(pFloatyText);

        if (nIndex != -1)
        {
            m_lFloatyText.DelIndex(nIndex);
        }
        delete pFloatyText;
    }
}

#ifndef _XBOX
void CSWGuiMainInterface::DoTargetAction(int nAction, BOOL bFromHotKey)  // PC 0x006E2670 GOG 0x006E3370
{
    if (nAction >= 0 && nAction < 3)
    {
        if (g_bShiftActionState)
        {
            ClearAllActions();
        }
        m_cTargetActionMenu.DoTargetAction(nAction, TRUE);
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::DoPersonalAction(int nMenu, BOOL bFromHotKey)  // PC 0x006E26B0 GOG 0x006E33B0
{
    if (nMenu >= 0 && nMenu < 7)
    {
        if (g_bShiftActionState)
        {
            ClearAllActions();
        }
        ResetPartyMemberItemUse();
        m_nDefaultAction = nMenu;

        if (m_aPersonalActionLists[nMenu].num != 0)
        {
            CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
            CSWCCreature* pPlayer =
                pClientApp->GetSWParty()->GetPlayerCharacter();

            CSWGuiInterfaceAction* pAction = NULL;
            int nSelected = m_aSelectedPersonalActions[nMenu];
            if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
            {
                for (int nAction = 0;
                     nAction < m_aPersonalActionLists[nMenu].num; nAction++)
                {
                    if (m_aPersonalActionLists[nMenu].element[nAction].m_nAction ==
                        nSelected)
                    {
                        pAction = &m_aPersonalActionLists[nMenu].element[nAction];
                        break;
                    }
                }
            }
            if (pAction == NULL)
            {
                pAction = &m_aPersonalActionLists[nMenu].element[0];
            }

            if (pPlayer != NULL && pAction != NULL)
            {
                CSWCObject* pGameObject =
                    g_pAppManager->GetClientExoApp()->GetGameObject(
                        pAction->m_oidTarget);
                if (pGameObject != NULL)
                {
                    CSWCObject* pObject = pGameObject->AsSWCObject();
                    if (pObject != NULL)
                    {
                        if (pAction->m_bEnabled && pAction->m_pfnAction != NULL)
                        {
                            if (pPlayer->m_bCombatMode == 0)
                            {
                                pPlayer->ClearAllQueuedCombatActions();
                                m_pManager->PlayGuiSound(
                                    CSWGuiManager::GUISOUND_ACTION_MENU_USE);
                            }
                            else if (pClientApp->GetAutoPaused())
                            {
                                pClientApp->GetInGameGui()->SetPaused(TRUE, CGuiInGame::PAUSE_REASON_ACTION_SELECTED);
                            }
                            (pObject->*pAction->m_pfnAction)(pAction->m_nAction,
                                                             pPlayer);
                            m_aPersonalActions[nMenu].Pulse(TRUE);
                            if (pPlayer->m_bCombatMode == 0 &&
                                pPlayer->GetServerCreature() != NULL)
                            {
                                pPlayer->GetServerCreature()->ClearAllActions(FALSE);
                            }
                        }
                        else
                        {
                            if (pAction->m_nDisabledReason !=
                                CSWGuiInterfaceAction::DISABLED_REASON_NONE)
                            {
                                switch (pAction->m_nDisabledReason)
                                {
                                case CSWGuiInterfaceAction::DISABLED_REASON_FORCE_POINTS:
                                    m_nActionDescription = STRREF_FORCE_DEPLETED;
                                    break;
                                case CSWGuiInterfaceAction::DISABLED_REASON_FORBIDDEN_ITEM:
                                    m_nActionDescription = STRREF_RESTRICTED_BY_ARMOR;
                                    break;
                                case CSWGuiInterfaceAction::DISABLED_REASON_REQUIRED_ITEM:
                                    m_nActionDescription = STRREF_MISSING_ITEM;
                                    break;
                                case CSWGuiInterfaceAction::DISABLED_REASON_RANGE:
                                    m_nActionDescription = STRREF_TARGET_TOO_CLOSE;
                                    break;
                                case CSWGuiInterfaceAction::DISABLED_REASON_FULL_HEALTH:
                                    m_nActionDescription = STRREF_FULL_HEALTH;
                                    break;
                                case CSWGuiInterfaceAction::DISABLED_REASON_DEAD:
                                    m_nActionDescription = STRREF_PC_DEAD;
                                    break;
                                }
                                m_fActionDescriptionTimer = 5.0f;
                            }
                            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ERROR_DEFAULT);
                        }
                    }
                }
            }
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnTargetUpArrowPressed(CSWGuiControl* pControl)  // PC 0x006E28D0 GOG 0x006E08C0
{
    if (pControl->m_bSelected)
    {
        ResetPartyMemberItemUse();
        int nIndex = pControl->m_nIndex;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()
                ->m_bAutopauseActionMenu != 0)
        {
            g_pAppManager->GetClientExoApp()->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
        }
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_USE_VERTICAL_MENU, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        m_cTargetActionMenu.SelectPrevAction(nIndex - 6);
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnTargetDownArrowPressed(CSWGuiControl* pControl)  // PC 0x006E2950 GOG 0x006E0940
{
    if (pControl->m_bSelected)
    {
        ResetPartyMemberItemUse();
        int nIndex = pControl->m_nIndex;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()
                ->m_bAutopauseActionMenu != 0)
        {
            g_pAppManager->GetClientExoApp()->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
        }
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_USE_VERTICAL_MENU, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        m_cTargetActionMenu.SelectNextAction(nIndex - 6);
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnCharacterClicked(CSWGuiControl* pControl)  // PC 0x006E29D0 GOG 0x006E0AC0
{
    if (pControl->m_bSelected)
    {
        if (m_bSelectingUseItemTarget)
        {
            int nMember = pControl->m_nIndex - 1;
            if (nMember == 2 &&
                g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters != 3)
            {
                nMember = 1;
            }
            m_nUseItemTargetMember = nMember;
            CSWCCreature* pLeader =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(0);
            if (pLeader != NULL)
            {
                pLeader->PartyMenuUseItemSelect(
                    m_oidUseItemPending | OBJECT_LISTTYPE_MASK, NULL);
                return;
            }
            ResetPartyMemberItemUse();
            return;
        }
        int nButton = pControl->m_nIndex - 1;

        if (nButton == 0)
        {
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            CSWCCreature* pCreature = pClient->GetSWParty()->GetCharacter(0);
            if (pCreature != NULL)
            {
                CSWSCreature* pServerCreature = pCreature->GetServerCreature();
                if (pServerCreature != NULL)
                {
                    if (pServerCreature->m_pStats->CanLevelUp())
                    {
                        m_btnChar.m_bSelected = TRUE;
                        OnMenuButtonPressed(&m_btnChar);
                    }
                    else
                    {
                        m_btnEqu.m_bSelected = TRUE;
                        OnMenuButtonPressed(&m_btnEqu);
                    }
                }
            }
        }
        else if (nButton < CSWParty::MAX_MEMBERS)
        {
            int nIndex = pControl->m_nIndex - 1;
            if (g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters <
                CSWParty::MAX_MEMBERS)
            {
                nIndex = 1;
            }

            CSWCCreature* pCreature =
                g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(
                    nIndex);
            if (pCreature != NULL && pCreature->GetServerCreature() != NULL &&
                !pCreature->GetServerCreature()->GetDeadTemp())
            {
                g_pAppManager->GetClientExoApp()->ChangeCharacter(nIndex, TRUE);
            }
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnClearOneButtonPressed(CSWGuiControl* pControl)  // PC 0x006E2B50 GOG 0x006E3760
{
    if (pControl->m_bSelected)
    {
        ClearOneAction();
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnClearAllButtonPressed(CSWGuiControl* pControl)  // PC 0x006E2BA0 GOG 0x006E37B0
{
    if (pControl->m_bSelected)
    {
        ClearAllActions();
    }
}
// PC 0x006E39E0 GOG 0x006E35D0
void CSWGuiMainInterface::OnPersonalActionExit(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected && m_bPersonalActionScrolled)
    {
        int nMenu = pControl->m_nIndex;
        int nSelected = m_aSelectedPersonalActions[nMenu];
        if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
        {
            CSWGuiInterfaceAction* pAction = NULL;
            for (int nAction = 0; nAction < m_aPersonalActionLists[nMenu].num; nAction++)
            {
                if (m_aPersonalActionLists[nMenu][nAction].m_nAction == nSelected)
                {
                    pAction = &m_aPersonalActionLists[nMenu][nAction];
                    break;
                }
            }
            if (pAction != NULL && pAction->m_bRevertActionBar)
            {
                RevertActionBarStates();
            }
        }
        m_bPersonalActionScrolled = FALSE;
    }
}
#endif
#ifndef _XBOX
void CSWGuiMainInterface::SelectNextPersonalAction(int nMenu)  // PC 0x006E2BC0 GOG 0x006E0D10
{
    if (nMenu >= 0 && nMenu < 6 &&
        m_aPersonalActionLists[nMenu].num != 0)
    {
        CSWParty* pParty = g_pAppManager->m_pClientExoApp->GetSWParty();
        CSWCCreature* pPlayer = pParty->GetPlayerCharacter();

        CSWGuiInterfaceAction* pNext = NULL;
        int nSelected = m_aSelectedPersonalActions[nMenu];
        if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
        {
            for (int nAction = 0;
                 nAction < m_aPersonalActionLists[nMenu].num; nAction++)
            {
                if (m_aPersonalActionLists[nMenu].element[nAction].m_nAction ==
                    nSelected)
                {
                    if (nAction + 1 < m_aPersonalActionLists[nMenu].num)
                    {
                        pNext = &m_aPersonalActionLists[nMenu].element[nAction + 1];
                    }
                    else
                    {
                        pNext = &m_aPersonalActionLists[nMenu].element[0];
                    }
                    break;
                }
            }
        }

        if (m_aPersonalActionLists[nMenu].num > 1)
        {
            if (pNext == NULL)
            {
                pNext = &m_aPersonalActionLists[nMenu].element[1];
            }
            m_aSelectedPersonalActions[nMenu] = pNext->m_nAction;
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_SCROLL);
        }
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::SelectPrevPersonalAction(int nMenu)
{
    if (nMenu >= 0 && nMenu < 6 &&
        m_aPersonalActionLists[nMenu].num != 0)
    {
        CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
        CSWCCreature* pPlayer = pParty->GetPlayerCharacter();

        CSWGuiInterfaceAction* pPrev = NULL;
        int nSelected = m_aSelectedPersonalActions[nMenu];
        if (nSelected != CSWGuiInterfaceAction::INVALID_ACTION)
        {
            for (int nAction = 0;
                 nAction < m_aPersonalActionLists[nMenu].num; nAction++)
            {
                if (m_aPersonalActionLists[nMenu].element[nAction].m_nAction ==
                    nSelected)
                {
                    if (nAction > 0)
                    {
                        pPrev = &m_aPersonalActionLists[nMenu].element[nAction - 1];
                    }
                    else
                    {
                        pPrev = &m_aPersonalActionLists[nMenu].element
                                     [m_aPersonalActionLists[nMenu].num - 1];
                    }
                    break;
                }
            }
        }

        if (m_aPersonalActionLists[nMenu].num > 1)
        {
            if (pPrev == NULL)
            {
                pPrev = &m_aPersonalActionLists[nMenu].element
                             [m_aPersonalActionLists[nMenu].num - 1];
            }
            m_aSelectedPersonalActions[nMenu] = pPrev->m_nAction;
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_SCROLL);
        }
    }
}
#endif
// PC 0x006E2D60 GOG 0x006E14F0 Xbox 0x000DBDD0
void CSWGuiFloatyText::Update(float fDeltaTime)
{
    m_fTimeLeft -= fDeltaTime;
    if (m_fTimeLeft <= 0.0f)
    {
        m_pMainInterface->RemoveFloatyText(this);
        return;
    }

    CSWCObject* pObject =
        g_pAppManager->GetClientExoApp()->GetGameObject(m_oidObject);
    if (pObject != NULL)
    {
        CSWCObject* pSWCObject = pObject->AsSWCObject();
        if (pSWCObject != NULL && pSWCObject->AsSWCCreature() != NULL)
        {
            CAurObject* pModel = pSWCObject->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, TRUE);
            CAurCamera* pCamera =
                g_pAppManager->GetClientExoApp()->GetModuleCamera();

            Vector vView = -pCamera->GetOrientation().zdir();
            if (vView * pModel->GetPosition() > vView * pCamera->GetPosition())
            {
                Vector vScreen =
                    pCamera->MapToScreen(pModel->GetPosition(), true);
                short nScreenX =
                    (short)(g_pAppManager->GetClientExoApp()->GetSWGuiManager()
                                ->m_nWidth *
                            vScreen.m_fX);
                short nScreenY =
                    (short)(g_pAppManager->GetClientExoApp()->GetSWGuiManager()
                                ->m_nHeight *
                            vScreen.m_fY);
                m_cExtent.m_nTop += nScreenY - m_nScreenY;
                m_cExtent.m_nLeft += nScreenX - m_nScreenX;
                m_nScreenY = nScreenY;
                m_nScreenX = nScreenX;
                SetExtent(m_cExtent);
                m_bVisible = TRUE;
            }
            else
            {
                m_bVisible = FALSE;
            }
        }
    }

    m_cText.m_cParams.m_fAlpha = m_fTimeLeft / m_fDuration;
}

#ifndef _XBOX
// PC 0x006E2F70 GOG 0x006E1720
void CSWGuiMainInterface::OnCancelPartyItemSelect(CSWGuiControl* pControl)
{
    if (pControl != NULL && pControl->m_bSelected)
    {
        m_nUseItemTargetMember = -1;
        m_bSelectingUseItemTarget = FALSE;
    }
}

void CSWGuiTargetActionMenu::PopulateMenus(CSWCCreature* pCreature,  // PC 0x006E2FA0 GOG 0x006E1960
                                         BOOL bDisabled, CSWCObject* pTarget)
{
    m_nTargetType = pCreature->GetTargetInterfaceTargetType(pTarget);
    for (int nMenu = 0; nMenu < 3; nMenu++)
    {
        for (int nAction = 0; nAction < m_aActionLists[nMenu].num; nAction++)
        {
            m_aActionLists[nMenu].element[nAction].Clear();
        }
        m_aActionLists[nMenu].num = 0;
        pCreature->GetTargetActions(pTarget, nMenu, m_aActionLists[nMenu]);
    }

    for (int nMenu = 0; nMenu < 3; nMenu++)
    {
        BOOL bFound = FALSE;
        int nAction;
        for (nAction = 0; nAction < m_aActionLists[nMenu].num; nAction++)
        {
            if (m_aActionLists[nMenu].element[nAction].m_nAction ==
                m_aSelectedActions[m_nTargetType][nMenu])
            {
                bFound = TRUE;
                break;
            }
        }
        if (bFound)
        {
            m_aActions[nMenu].Show(FALSE, m_aActionLists[nMenu].num > 1);
            m_aActions[nMenu].SetIcon(
                m_aActionLists[nMenu].element[nAction].m_resIcon,
                m_aActionLists[nMenu].element[nAction].m_sName,
                m_aActionLists[nMenu].element[nAction].m_bEnabled &&
                    !bDisabled, 0);
        }
        else if (m_aActionLists[nMenu].num > 0)
        {
            m_aActions[nMenu].Show(FALSE, m_aActionLists[nMenu].num > 1);
            m_aActions[nMenu].SetIcon(
                m_aActionLists[nMenu].element[0].m_resIcon,
                m_aActionLists[nMenu].element[0].m_sName,
                m_aActionLists[nMenu].element[0].m_bEnabled &&
                    !bDisabled, 0);
        }
        else
        {
            m_aActions[nMenu].Show(TRUE, FALSE);
        }
    }
    UpdateNameLabel(pTarget);
    PositionMenu(pCreature, pTarget);
}
#endif
// PC 0x006E31A0 GOG 0x006E1E10 Xbox 0x000D7300
void CSWGuiMainInterfaceChar::Initialize(CSWGuiMainInterface* pMainInterface,
                                        int nCharacter)
{
    CExoString sControl;
    sControl.Format("LBL_CHAR%d", nCharacter);
    pMainInterface->InitControl(m_aLabels[LABEL_CHAR], sControl, TRUE);
    sControl.Format("PB_VIT%d", nCharacter);
    pMainInterface->InitControl(m_aBars[BAR_VIT], sControl, TRUE);
    sControl.Format("PB_FORCE%d", nCharacter);
    pMainInterface->InitControl(m_aBars[BAR_FORCE], sControl, TRUE);
    sControl.Format("LBL_LEVELUP%d", nCharacter);
    pMainInterface->InitControl(m_aLabels[LABEL_LEVELUP], sControl, TRUE);
    sControl.Format("LBL_BACK%d", nCharacter);
    pMainInterface->InitControl(m_aLabels[LABEL_BACK], sControl, TRUE);
    sControl.Format("LBL_DEBILATATED%d", nCharacter);
    pMainInterface->InitControl(m_aLabels[LABEL_DEBILATATED], sControl, TRUE);
    sControl.Format("LBL_DISABLED%d", nCharacter);
    pMainInterface->InitControl(m_aLabels[LABEL_DISABLED], sControl, TRUE);
    sControl.Format("LBL_CMBTEFCTINC%d", nCharacter);
    pMainInterface->InitControl(m_cBuffLabel, sControl, FALSE);
    sControl.Format("LBL_CMBTEFCTRED%d", nCharacter);
    pMainInterface->InitControl(m_cDebuffLabel, sControl, FALSE);
#ifndef _XBOX
    sControl.Format("BTN_CHAR%d", nCharacter);
    pMainInterface->InitControl(m_cCharButton, sControl, TRUE);
#else
    sControl.Format("LBL_PICKNPC%d", nCharacter);
    pMainInterface->InitControl(m_aLabels[LABEL_PICKNPC], sControl, 1);
#endif

    m_aLabels[LABEL_LEVELUP].m_cBorder.m_cParams.SetPulsingAlpha(TRUE, FALSE, TRUE);
    CSWGuiExtent cPortrait = m_aLabels[LABEL_CHAR].m_cExtent;
    CSWGuiExtent cExtent = m_cBuffLabel.m_cExtent;
    cExtent.m_nLeft -= cPortrait.m_nLeft;
    cExtent.m_nTop -= cPortrait.m_nTop;
    m_cBuffLabel.SetExtent(cExtent);
    cExtent = m_cDebuffLabel.m_cExtent;
    cExtent.m_nLeft -= cPortrait.m_nLeft;
    cExtent.m_nTop -= cPortrait.m_nTop;
    m_cDebuffLabel.SetExtent(cExtent);
#ifndef _XBOX
    float fScaleX = pMainInterface->m_fScaleX;
    cExtent = m_aBars[BAR_VIT].m_cExtent;
    m_nStartX = (short)(cExtent.m_nLeft * fScaleX);
    float fScaleY = pMainInterface->m_fScaleY;
    m_nStartY = (short)(cExtent.m_nTop * fScaleY);
#else
    cExtent = m_aBars[BAR_VIT].m_cExtent;
    m_nStartX = (short)cExtent.m_nLeft;
    m_nStartY = (short)cExtent.m_nTop;
    m_vBackColor = m_aLabels[LABEL_BACK].m_cBorder.m_cParams.m_vColor;
#endif
#ifndef _XBOX
    m_cCharButton.m_nIndex = nCharacter;
    m_cCharButton.SetFocusable(FALSE);
    m_cCharButton.AddEvent(GUIEVENT_A_BUTTON, pMainInterface,
        (PFNGUIEVENT)&CSWGuiMainInterface::OnCharacterClicked);
    m_cCharButton.AddEvent(GUIEVENT_RIGHT_CLICK, pMainInterface,
        (PFNGUIEVENT)&CSWGuiMainInterface::OnCharacterRightClicked);
    m_cCharButton.AddEvent(GUIEVENT_MOUSE_ENTER, pMainInterface,
        (PFNGUIEVENT)&CSWGuiMainInterface::OnCharacterEntered);
    m_cCharButton.AddEvent(GUIEVENT_MOUSE_EXIT, pMainInterface,
        (PFNGUIEVENT)&CSWGuiMainInterface::OnCharacterExited);
    m_cCharButton.m_pCharacter = this;
    m_nCurHealth = 0;
    m_nMaxHealth = 0;
    m_nCurForce = 0;
    m_nMaxForce = 0;
    m_nLevel = 0;
    m_nXPNeeded = 0;
    m_bToolTipDirty = FALSE;
#endif
}

#ifdef _XBOX
// Xbox 0x000D98C0
void CSWGuiMainInterface::PopulateMenus(BOOL bForce)  // Xbox 0x000D98C0
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    CSWSCreature* pServerCreature =
        pCreature != NULL ? pCreature->GetServerCreature() : NULL;
    CSWCObject* pTarget =
        g_pAppManager->GetClientExoApp()->GetGameObject(m_nTargetId);
    CSWCObject* pTargetObject = NULL;
    BOOL bDisabled = TRUE;
    int nMenu;
    int nAction;

    if (pServerCreature != NULL && !pServerCreature->GetDead() &&
        !pServerCreature->GetDeadTemp())
    {
        bDisabled = FALSE;
    }
    if (pCreature->GetId() != m_oidPlayerCharacter)
    {
        for (nMenu = 0; nMenu < NUM_TARGET_TYPES; nMenu++)
        {
            m_aSelectedMenu[nMenu] = 0;
        }
        m_oidPlayerCharacter = pCreature->GetId();
    }
    if (pTarget != NULL)
    {
        pTargetObject = pTarget->AsSWCObject();
    }

    int nOldTargetType = m_nTargetType;
    int nTargetType = pCreature->GetInterfaceTargetType(pTargetObject);
    if (nTargetType != nOldTargetType)
    {
        if (nOldTargetType == CSWCCreature::INTERFACE_TARGET_HOSTILE &&
            !g_pAppManager->GetClientExoApp()->GetTargetChanging())
        {
            pCreature->SetCombatMode(FALSE);
        }
        if (nOldTargetType != 0xff && m_bPersonalActionScrolled)
        {
            if (m_aSelectedMenu[nOldTargetType] != 0xff)
            {
                CSWGuiInterfaceAction* pAction =
                    &m_aPersonalActionLists[m_aSelectedMenu[nOldTargetType]][m_nSelectedAction];
                if (pAction != NULL && pAction->m_bRevertActionBar && bForce)
                {
                    RevertActionBarStates();
                }
            }
            m_bPersonalActionScrolled = FALSE;
        }
        m_aSelectedMenu[nOldTargetType] = 0;
        m_nTargetType = nTargetType;
    }

    for (nMenu = 0; nMenu < NUM_PERSONAL_MENUS; nMenu++)
    {
        for (nAction = 0; nAction < m_aPersonalActionLists[nMenu].num;
             nAction++)
        {
            m_aPersonalActionLists[nMenu][nAction].Clear();
        }
        m_aPersonalActionLists[nMenu].num = 0;
        pCreature->GetTargetActions(pTargetObject, nMenu,
                                    m_aPersonalActionLists[nMenu]);
    }

    BOOL bFound;
    if (m_nDefaultAction != CSWGuiInterfaceAction::INVALID_ACTION)
    {
        bFound = FALSE;
        for (nMenu = 0; nMenu < NUM_PERSONAL_MENUS && !bFound; nMenu++)
        {
            for (nAction = 0;
                 nAction < m_aPersonalActionLists[nMenu].num && !bFound;
                 nAction++)
            {
                if (m_aPersonalActionLists[nMenu][nAction].m_nAction ==
                    m_nDefaultAction)
                {
                    m_aSelectedMenu[m_nTargetType] = nMenu;
                    m_aSelectedPersonalActions[m_nTargetType][nMenu] =
                        m_nDefaultAction;
                    m_nDefaultAction = CSWGuiInterfaceAction::INVALID_ACTION;
                    bFound = TRUE;
                }
            }
        }
        if (!bFound)
        {
            m_aSelectedMenu[m_nTargetType] = 0;
            m_nDefaultAction = CSWGuiInterfaceAction::INVALID_ACTION;
        }
    }
    else if (m_aSelectedMenu[m_nTargetType] == 0xff)
    {
        m_aSelectedMenu[m_nTargetType] = 0;
    }

    if (m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]].num == 0)
    {
        bFound = FALSE;
        m_aSelectedMenu[m_nTargetType] = 0;
        for (nMenu = NUM_PERSONAL_MENUS - 1; nMenu >= 0; nMenu--)
        {
            if (m_aPersonalActionLists[nMenu].num > 0)
            {
                m_aSelectedMenu[m_nTargetType] = nMenu;
                bFound = TRUE;
            }
        }
        if (!bFound)
        {
            m_aSelectedMenu[m_nTargetType] = 0xff;
        }
    }

    int nLeaderNPC = g_pAppManager->GetServerExoApp()->GetPartyTable()->GetNPCID(
        pServerCreature->GetId());
    if (nLeaderNPC != m_nLeaderNPC && bForce)
    {
        RevertActionBarStates();
        m_nLeaderNPC = nLeaderNPC;
    }

    EXOLOG("PopulateMenus: target %d selected %d %d %d %d %d %d %d\n", m_nTargetType,
           m_aSelectedPersonalActions[m_nTargetType][0], m_aSelectedPersonalActions[m_nTargetType][1],
           m_aSelectedPersonalActions[m_nTargetType][2], m_aSelectedPersonalActions[m_nTargetType][3],
           m_aSelectedPersonalActions[m_nTargetType][4], m_aSelectedPersonalActions[m_nTargetType][5],
           m_aSelectedPersonalActions[m_nTargetType][6]);

    for (nMenu = 0; nMenu < NUM_PERSONAL_MENUS; nMenu++)
    {
        bFound = FALSE;
        for (nAction = 0; nAction < m_aPersonalActionLists[nMenu].num;
             nAction++)
        {
            if (nMenu == CSWCCreature::PERSONAL_ACTION_DEFAULT &&
                m_nTargetType == CSWCCreature::INTERFACE_TARGET_DOOR_OR_CONTAINER &&
                m_aSelectedPersonalActions[m_nTargetType][nMenu] ==
                    CSWGuiInterfaceAction::INVALID_ACTION)
            {
                m_aSelectedPersonalActions[m_nTargetType][nMenu] =
                    m_aPersonalActionLists[nMenu][0].m_nAction;
            }
            if (m_aPersonalActionLists[nMenu][nAction].m_nAction ==
                m_aSelectedPersonalActions[m_nTargetType][nMenu])
            {
                bFound = TRUE;
                break;
            }
        }
        if (bFound)
        {
            if (nMenu == m_aSelectedMenu[m_nTargetType])
            {
                m_nSelectedAction = nAction;
            }
            m_aPersonalActions[nMenu].Show(
                nMenu == m_aSelectedMenu[m_nTargetType], 0,
                m_aPersonalActionLists[nMenu].num > 1 && !m_bSelectingUseItemTarget,
                m_bActionBarHidden);
            m_aPersonalActions[nMenu].SetIcon(
                m_aPersonalActionLists[nMenu][nAction].m_resIcon,
                m_aPersonalActionLists[nMenu][nAction].m_bEnabled &&
                    !bDisabled, m_bActionBarHidden, 0);
        }
        else
        {
            if (nMenu == m_aSelectedMenu[m_nTargetType])
            {
                m_nSelectedAction = 0;
            }
            if (m_aPersonalActionLists[nMenu].num > 0)
            {
                m_aPersonalActions[nMenu].Show(
                    nMenu == m_aSelectedMenu[m_nTargetType], 0,
                    m_aPersonalActionLists[nMenu].num > 1 && !m_bSelectingUseItemTarget,
                    m_bActionBarHidden);
                m_aPersonalActions[nMenu].SetIcon(
                    m_aPersonalActionLists[nMenu][0].m_resIcon,
                    m_aPersonalActionLists[nMenu][0].m_bEnabled &&
                        !bDisabled, m_bActionBarHidden, 0);
            }
            else
            {
                m_aPersonalActions[nMenu].Show(0, 1, 0, m_bActionBarHidden);
            }
        }
    }

    SetActiveControl(NULL, 0);
    m_cActionDescription.m_cText.m_cParams.SetText("");
    if (m_aSelectedMenu[m_nTargetType] != 0xff)
    {
        SetActiveControl(
            &m_aPersonalActions[m_aSelectedMenu[m_nTargetType]].m_lbhBorder, 0);
    }
}
#else
void CSWGuiMainInterface::PopulateMenus(BOOL bForce)  // PC 0x006E3530 GOG 0x006E21A0
{
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    CSWSCreature* pServerCreature =
        pCreature != NULL ? pCreature->GetServerCreature() : NULL;
    CSWCObject* pTarget =
        g_pAppManager->GetClientExoApp()->GetGameObject(m_nTargetId);
    CSWCObject* pTargetObject = NULL;
    BOOL bDisabled = TRUE;

    if (pCreature != NULL)
    {
        if (pServerCreature != NULL && !pServerCreature->GetDead() &&
            !pServerCreature->GetDeadTemp())
        {
            bDisabled = FALSE;
        }
        if (pCreature->GetId() != m_oidPlayerCharacter)
        {
            m_oidPlayerCharacter = pCreature->GetId();
            RevertActionBarStates();
        }
        if (pTarget != NULL)
        {
            pTargetObject = pTarget->AsSWCObject();
        }
        for (int nMenu = 0; nMenu < 7; nMenu++)
        {
            for (int nAction = 0; nAction < m_aPersonalActionLists[nMenu].num;
                 nAction++)
            {
                m_aPersonalActionLists[nMenu].element[nAction].Clear();
            }
            m_aPersonalActionLists[nMenu].num = 0;
            pCreature->GetPersonalActions(nMenu, m_aPersonalActionLists[nMenu]);
        }
        m_cTargetActionMenu.PopulateMenus(pCreature, bDisabled, pTargetObject);

        for (int nMenu = 0; nMenu < 6; nMenu++)
        {
            BOOL bFound = FALSE;
            int nAction;
            for (nAction = 0; nAction < m_aPersonalActionLists[nMenu].num;
                 nAction++)
            {
                if (m_aPersonalActionLists[nMenu].element[nAction].m_nAction ==
                    m_aSelectedPersonalActions[nMenu])
                {
                    bFound = TRUE;
                    break;
                }
            }
            if (bFound)
            {
                m_aPersonalActions[nMenu].Show(FALSE,
                    m_aPersonalActionLists[nMenu].num > 1);
                m_aPersonalActions[nMenu].SetIcon(
                    m_aPersonalActionLists[nMenu].element[nAction].m_resIcon,
                    m_aPersonalActionLists[nMenu].element[nAction].m_sName,
                    m_aPersonalActionLists[nMenu].element[nAction].m_bEnabled &&
                        !bDisabled, 0);
            }
            else if (m_aPersonalActionLists[nMenu].num > 0)
            {
                m_aPersonalActions[nMenu].Show(FALSE,
                    m_aPersonalActionLists[nMenu].num > 1);
                m_aPersonalActions[nMenu].SetIcon(
                    m_aPersonalActionLists[nMenu].element[0].m_resIcon,
                    m_aPersonalActionLists[nMenu].element[0].m_sName,
                    m_aPersonalActionLists[nMenu].element[0].m_bEnabled &&
                        !bDisabled, 0);
            }
            else
            {
                m_aPersonalActions[nMenu].Show(TRUE, FALSE);
            }
        }
        UpdateActionDescription();
    }
}
#endif

// PC 0x006E37E0 GOG 0x006E2450 Xbox 0x000D9F20
void CSWGuiMainInterface::RevertActionBarStates()
{
    int nImplantAction = -1;
    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    if (pPlayer == NULL)
    {
        return;
    }
    CSWSCreature* pServerCreature = pPlayer->GetServerCreature();
    if (pServerCreature == NULL)
    {
        return;
    }
    char nImplant = 0;
    if (pServerCreature->m_pStats->HasFeat(CSWFeat::FEAT_IMPLANT_SWITCHING))
    {
        g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
            "CANDEROUS_CUR_IMPLANT", nImplant);
        switch (nImplant)
        {
        case CSWCCreature::CANDEROUS_IMPLANT_REGEN:
            nImplantAction = CSWCCreature::ACTION_SWAP_IMPLANT_REGEN;
            break;
        case CSWCCreature::CANDEROUS_IMPLANT_STR:
            nImplantAction = CSWCCreature::ACTION_SWAP_IMPLANT_STR;
            break;
        case CSWCCreature::CANDEROUS_IMPLANT_END:
            nImplantAction = CSWCCreature::ACTION_SWAP_IMPLANT_END;
            break;
        case CSWCCreature::CANDEROUS_IMPLANT_AGI:
            nImplantAction = CSWCCreature::ACTION_SWAP_IMPLANT_AGI;
            break;
        }
    }
    int nBehaviorAction;
    switch (pServerCreature->m_pStats->m_nAIState)
    {
    case CSWCCreature::AI_STATE_AGGRESSIVE:
        nBehaviorAction = CSWCCreature::ACTION_BEHAVIOR_AGGRESSIVE;
        break;
    case CSWCCreature::AI_STATE_PASSIVE:
        nBehaviorAction = CSWCCreature::ACTION_BEHAVIOR_PASSIVE;
        break;
    case CSWCCreature::AI_STATE_RANGED:
        nBehaviorAction = CSWCCreature::ACTION_BEHAVIOR_RANGED;
        break;
    case CSWCCreature::AI_STATE_STATIONARY:
        nBehaviorAction = CSWCCreature::ACTION_BEHAVIOR_STATIONARY;
        break;
    case CSWCCreature::AI_STATE_SUPPORT:
        nBehaviorAction = CSWCCreature::ACTION_BEHAVIOR_SUPPORT;
        break;
    default:
        nBehaviorAction = -1;
        break;
    }
    int nFormAction = pServerCreature->m_nCurrentForm;
    if (nFormAction > 0)
    {
        nFormAction &= ~ACTION_FORM_FLAG;
    }
#ifndef _XBOX
    if (nImplantAction > 0)
    {
        m_aSelectedPersonalActions[CSWCCreature::PERSONAL_ACTION_FORCE_POWERS] = nImplantAction;
    }
    if (nBehaviorAction > 0)
    {
        m_aSelectedPersonalActions[CSWCCreature::PERSONAL_ACTION_BEHAVIORS] = nBehaviorAction;
    }
    if (nFormAction > 0)
    {
        m_aSelectedPersonalActions[CSWCCreature::PERSONAL_ACTION_STANCES] = nFormAction;
    }
#else
    for (int nType = 0; nType < NUM_TARGET_TYPES; nType++)
    {
        if (nImplantAction > 0)
        {
            m_aSelectedPersonalActions[nType][CSWCCreature::PERSONAL_ACTION_FORCE_POWERS] = nImplantAction;
        }
        if (nBehaviorAction > 0)
        {
            m_aSelectedPersonalActions[nType][CSWCCreature::PERSONAL_ACTION_BEHAVIORS] = nBehaviorAction;
        }
        if (nFormAction > 0)
        {
            m_aSelectedPersonalActions[nType][CSWCCreature::PERSONAL_ACTION_STANCES] = nFormAction;
        }
    }
#endif
    PopulateMenus(FALSE);
}
#ifdef _XBOX
CSWGuiMainInterface::CSWGuiMainInterface(CSWGuiManager* pManager)  // Xbox 0x000DD590
    : CSWGuiPanel(pManager)
{
    CExoString sControl;
    CSWGuiLabel lblMapview;
    int nIndex;
    CSWGuiFloatyText::m_pMainInterface = this;

    StartLoadFromLayout("maininterface_x");

    for (nIndex = 0; nIndex < NUM_PERSONAL_MENUS; nIndex++)
        m_aPersonalActions[nIndex].Initialize(this, nIndex + 1);
    for (nIndex = 0; nIndex < 3; nIndex++)
        m_aCharacters[nIndex].Initialize(this, nIndex + 1);
    m_cTransitionCharacter.Initialize(this, 4);
    for (nIndex = 0; nIndex < 4; nIndex++)
    {
        sControl.Format("LBL_QUEUE%d", nIndex);
        InitControl(m_aActionIcons[nIndex], sControl, 1);
    }
    for (nIndex = 0; nIndex < GUI_STATUS_COUNT; nIndex++)
        m_aEffects[nIndex].Initialize(this, nIndex);

    InitControl(m_lblBg1, "LBL_BG1", 1);
    InitControl(m_lblBg2, "LBL_BG2", 1);
    InitControl(m_lblHighlight, "LBL_HIGHLIGHT", 1);
    InitControl(m_cActionDescription, "LBL_ACTIONDESC", 1);
    InitControl(m_cActionDescriptionBackground, "LBL_ACTIONDESCBG", 1);
    InitControl(m_lblActiondescbg2, "LBL_ACTIONDESCBG2", 1);
    InitControl(m_lblSolomode, "LBL_SOLOMODE", 1);
    m_cActionDescription.SetVisible(0);
    m_cActionDescriptionBackground.SetVisible(0);
    InitControl(m_lblName, "LBL_NAME", 1);
    InitControl(m_lblIndicate, "LBL_INDICATE", 1);
    InitControl(m_pbHealth, "PB_HEALTH", 1);
    InitControl(m_lblMapborder, "LBL_MAPBORDER", 1);
    InitControl(m_lblArrow, "LBL_ARROW", 0);
    InitControl(m_lblMap, "LBL_MAP", 0);
    InitControl(lblMapview, "LBL_MAPVIEW", 0);
    StopLoadFromLayout();

    int nSafeX, nSafeY;
    GetManager()->GetSafeMargin(nSafeX, nSafeY);

    m_lblCmbtmodemsg.Initialize(
        CSWGuiExtent(nSafeX, nSafeY, m_pManager->m_nWidth - 2 * nSafeX, 20),
        CSWGuiTextParams(STRREF_COMBAT_MODE_ENGAGED, "fnt_d16x16", CGuiInGame::COLOR_RED,
                         CSWGuiTextParams::ALIGNMENT_CENTER, 1.0f),
        CSWGuiBorderParams(CResRef(), CResRef(), CResRef(), 0, 0, 1.0f,
                           Vector(1.0f, 1.0f, 1.0f), 0));
    m_cActionDescriptionState.m_bTargetChanged = 0;
    m_cActionDescriptionState.m_bAttackJustQueued = 0;
    m_nInterfaceOffset = 0;
    m_fCombatMessageTime = -1.0f;
    m_lblCmbtmodemsg.m_cText.m_cParams.SetStrRef(STRREF_COMBAT_MODE_ENGAGED);
    m_nInterfaceOffset =
        max(m_nInterfaceOffset, m_lblCmbtmodemsg.m_cText.GetIdealHeight());
    m_lblCmbtmodemsg.m_cText.m_cParams.SetStrRef(42478);
    m_nInterfaceOffset =
        max(m_nInterfaceOffset, m_lblCmbtmodemsg.m_cText.GetIdealHeight());
    m_lblCmbtmodemsg.m_cText.m_cParams.SetStrRef(42477);
    m_nInterfaceOffset =
        max(m_nInterfaceOffset, m_lblCmbtmodemsg.m_cText.GetIdealHeight());
    m_lblCmbtmodemsg.m_cText.m_cParams.SetStrRef(42476);
    m_nInterfaceOffset =
        max(m_nInterfaceOffset, m_lblCmbtmodemsg.m_cText.GetIdealHeight());
    m_lblCmbtmodemsg.SetExtent(CSWGuiExtent(nSafeX, nSafeY,
                                            m_pManager->m_nWidth - 2 * nSafeX,
                                            m_nInterfaceOffset));

    m_lblActionQueueBackground.m_cBorder.m_cParams.SetFillImage("uibit_fill_2bt", 0);
    m_lblActionQueueBackground.m_cBorder.m_cParams.SetCornerImage("uibit_brdr_16bct", 0);
    m_lblActionQueueBackground.m_cBorder.m_cParams.SetEdgeImage("uibit_brdr_16bet", 0);
    m_lblActionQueueBackground.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_lblActionQueueBackground.m_cBorder.m_cParams.m_nBorderDim = 16;
    m_nInterfaceOffset +=
        m_lblActionQueueBackground.m_cBorder.m_cParams.GetBorderDim() / 2;
    m_lblActionQueueBackground.SetExtent(
        CSWGuiExtent(-10, -10, m_pManager->m_nWidth + 20,
                     m_nInterfaceOffset + nSafeY + 11));
    m_lblActionQueueBackground.SetVisible(0);
    AddControl(&m_lblActionQueueBackground);
    AddControl(&m_lblCmbtmodemsg);

    m_nMapHeight = m_lblMap.m_cExtent.m_nHeight;
    m_nMapWidth = m_lblMap.m_cExtent.m_nWidth;
    m_cMapViewport = lblMapview.m_cExtent;
    m_cActionDescriptionBackgroundExtent = m_cActionDescriptionBackground.m_cExtent;
    m_nActionDescriptionMargin =
        m_cActionDescriptionBackgroundExtent.m_nHeight - m_cActionDescription.m_cExtent.m_nHeight;
    CSWGuiExtent cArrowExtent = m_lblArrow.m_cExtent;
    cArrowExtent.m_nLeft = (m_cMapViewport.m_nWidth - cArrowExtent.m_nWidth) / 2;
    cArrowExtent.m_nTop = (m_cMapViewport.m_nHeight - cArrowExtent.m_nHeight) / 2;
    m_lblArrow.SetExtent(cArrowExtent);

    cArrowExtent = m_cActionDescription.m_cExtent;
    cArrowExtent.m_nTop -= m_cActionDescriptionBackgroundExtent.m_nTop;
    cArrowExtent.m_nLeft -= m_cActionDescriptionBackgroundExtent.m_nLeft;
    m_cActionDescription.SetExtent(cArrowExtent);
    cArrowExtent = m_cActionDescriptionBackgroundExtent;
    cArrowExtent.m_nTop = 0;
    cArrowExtent.m_nLeft = 0;
    m_cActionDescriptionBackground.SetExtent(cArrowExtent);

    CExoString sSoloMode = m_lblSolomode.m_cText.m_cParams.m_sText;
    g_pTlkTable->ParseStr(sSoloMode);
    m_lblSolomode.m_cText.m_cParams.SetText(sSoloMode);
    cArrowExtent = m_lblSolomode.m_cExtent;
    CSWGuiText* pText = &m_lblSolomode.m_cText;
    int nInnerOffset = m_lblSolomode.m_cBorder.m_cParams.GetVerticalInnerOffset();
    cArrowExtent.m_nHeight =
        pText->GetIdealHeight() + (m_lblSolomode.m_cBorder.m_cParams.GetBorderDim() - nInnerOffset) * 2;
    m_lblSolomode.SetExtent(cArrowExtent);

    m_lblReticle.m_cBorder.m_cParams.m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    AddControl(&m_lblReticle);
    m_nTargetType = 0;
    m_fTargetUpdateDelay = -1.0f;
    m_fActionDescriptionTimer = -1.0f;
    m_nTargetId = OBJECT_INVALID;
    m_oidPlayerCharacter = OBJECT_INVALID;

    for (nIndex = 0; nIndex < NUM_PERSONAL_MENUS; nIndex++) m_aSelectedMenu[nIndex] = 0xff;
    for (int nType = 0; nType < NUM_TARGET_TYPES; nType++)
        for (nIndex = 0; nIndex < NUM_PERSONAL_MENUS; nIndex++)
            m_aSelectedPersonalActions[nType][nIndex] = CSWGuiInterfaceAction::INVALID_ACTION;
    m_nDefaultAction = CSWGuiInterfaceAction::INVALID_ACTION;
    m_nSelectedAction = 0;
    m_cActionDescriptionState.m_bEnabled = 1;
    m_fPortraitTransitionTime = 0.0f;
    ShowActionQueue(0);
    m_bSelectingUseItemTarget = FALSE;
    m_nUseItemTargetMember = 0;
    m_nCombatMessage = STRREF_COMBAT_MODE_ENGAGED;

    cArrowExtent.m_nLeft = 48;
    cArrowExtent.m_nTop = 279;
    cArrowExtent.m_nHeight = 80;
    cArrowExtent.m_nWidth = 264;
    m_lblHelp.m_cBorder.m_cParams.SetCornerImage("uibit_brdr_16bct", 0);
    m_lblHelp.m_cBorder.m_cParams.SetEdgeImage("uibit_brdr_16bet", 0);
    m_lblHelp.m_cBorder.m_cParams.SetFillImage("uibit_fill_2bt", 0);
    m_lblHelp.m_cBorder.m_cParams.m_nBorderDim = 16;
    m_lblHelp.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_lblHelp.m_cBorder.m_cParams.m_nInnerOffset = 10;
    m_lblHelp.m_cBorder.m_cParams.m_nInnerOffsetY = 12;
    m_lblHelp.SetExtent(cArrowExtent);
    AddControl(&m_lblHelp);

    CExoIni cIni;
    CExoString sValue;
    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "ActionBarIdleTime"))
        m_fActionBarIdleTime = sValue.AsFLOAT();
    else
        m_fActionBarIdleTime = 7.0f;
    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Video Options", "ActionBarFadeTime"))
        m_fActionBarFadeTime = sValue.AsFLOAT();
    else
        m_fActionBarFadeTime = 3.0f;
    m_fActionBarAlpha = 0.0f;
    m_fActionBarFadeTimer = -1.0f;
    m_bActionBarHidden = FALSE;
    m_fActionBarTargetAlpha = 1.0f;
    if (cIni.ReadIniEntry(sValue, "d:\\swkotor2.ini", "Game Options", "EnableActionBarFade"))
        m_bActionBarFadeEnabled = sValue.AsINT() != 0;
    else
        m_bActionBarFadeEnabled = TRUE;
    m_fActionBarIdleRemaining = m_fActionBarIdleTime;
    m_fActionBarIdleElapsed = 0.0f;
    m_fActionBarFadeRemaining = m_fActionBarFadeTime;
    m_fActionBarFadeElapsed = -1.0f;
    m_bActionBarFading = FALSE;
    m_fActionBarAlphaScale = 1.0f;
    m_fFormMessageTime = 0.0f;
    m_nFormMessage = 0;
    m_vIndicateColor = m_lblIndicate.m_cBorder.m_cParams.m_vColor;
    m_bPersonalActionScrolled = FALSE;
    m_nLeaderNPC = -1;
}
#else
CSWGuiMainInterface::CSWGuiMainInterface(CSWGuiManager* pManager)  // PC 0x006E5170 GOG 0x006E4E30
    : CSWGuiPanel(pManager)
{
    CExoString sControl;
    CSWGuiLabel lblMapview;
    int nIndex;
    CSWGuiFloatyText::m_pMainInterface = this;

    m_fScaleX = 1.0f;
    m_fScaleY = 1.0f;
    float fWidthScale = (float)pManager->m_nWidth;
    fWidthScale /= (float)g_nGUIWidth;
    float fHeightScale = (float)pManager->m_nHeight / (float)g_nGUIHeight;
    m_fScaleX = fWidthScale;
    m_fScaleY = fHeightScale;
    StartLoadFromLayout("mipc28x6_p");

#ifndef _XBOX
    m_bPositioned = 1;
#endif
    for (nIndex = 0; nIndex < 6; nIndex++)
        m_aPersonalActions[nIndex].Initialize(this, nIndex, FALSE);
    for (nIndex = 0; nIndex < 3; nIndex++)
        m_aCharacters[nIndex].Initialize(this, nIndex + 1);
    m_cTransitionCharacter.Initialize(this, 4);
    for (nIndex = 0; nIndex < 4; nIndex++)
    {
        sControl.Format("LBL_QUEUE%d", nIndex);
        InitControl(m_aActionIcons[nIndex], sControl, TRUE);
    }
    for (nIndex = 0; nIndex < GUI_STATUS_COUNT; nIndex++)
        m_aEffects[nIndex].Initialize(this, nIndex);
    m_cTargetActionMenu.Initialize(this);
    InitControl(m_aMoulding[0], "LBL_MOULDING1", TRUE);
    InitControl(m_aMoulding[1], "LBL_MOULDING3", TRUE);
    InitControl(m_aCombatbg[0], "LBL_COMBATBG2", TRUE);
    InitControl(m_aCombatbg[1], "LBL_COMBATBG3", TRUE);

    InitControl(m_btnClearone, "BTN_CLEARONE", TRUE);
    InitControl(m_btnClearone2, "BTN_CLEARONE2", TRUE);
    InitControl(m_btnClearall, "BTN_CLEARALL", TRUE);
    InitControl(m_cActionDescription, "LBL_ACTIONDESC", TRUE);
    InitControl(m_cActionDescriptionBackground, "LBL_ACTIONDESCBG", TRUE);
    InitControl(m_lblMapborder, "LBL_MAPBORDER", TRUE);
    InitControl(m_lblArrow, "LBL_ARROW", FALSE);
    InitControl(m_lblMap, "LBL_MAP", FALSE);
    InitControl(lblMapview, "LBL_MAPVIEW", FALSE);
    InitControl(m_btnMinimap, "BTN_MINIMAP", TRUE);
    InitControl(m_lblCmbtmodemsg, "LBL_CMBTMODEMSG", TRUE);
    m_cToolTip.Initialize(m_lblCmbtmodemsg.m_cExtent, &m_lblCmbtmodemsg, 1.0f);
    InitControl(m_cCombatMessageBackground, "LBL_CMBTMSGBG", TRUE);
    m_lblCmbtmodemsg.SetVisible(FALSE);
    m_cCombatMessageBackground.SetVisible(FALSE);
    m_cToolTip.SetVisible(FALSE);
    m_cToolTip.m_cText.m_cParams.SetText(g_pTlkTable->GetSimpleString(STRREF_HOTKEY_HELP));
    InitControl(m_btnEqu, "BTN_EQU", TRUE);
    InitControl(m_btnInv, "BTN_INV", TRUE);
    InitControl(m_btnChar, "BTN_CHAR", TRUE);
    InitControl(m_btnAbi, "BTN_ABI", TRUE);
    InitControl(m_btnMsg, "BTN_MSG", TRUE);
    InitControl(m_btnJou, "BTN_JOU", TRUE);
    InitControl(m_btnMap, "BTN_MAP", TRUE);
    InitControl(m_btnOpt, "BTN_OPT", TRUE);
    InitControl(m_lblMenubg, "LBL_MENUBG", TRUE);
    InitControl(m_lblArrowMargin, "LBL_ARROW_MARGIN", TRUE);
    InitControl(m_tbPause, "TB_PAUSE", TRUE);
    InitControl(m_tbSolo, "TB_SOLO", TRUE);
    InitControl(m_tbStealth, "TB_STEALTH", TRUE);
    InitControl(m_btnSwapWeapons, "BTN_SWAPWEAPONS", TRUE);
    StopLoadFromLayout();

    {
        CSWGuiExtent cBounds;
        cBounds.m_nLeft = m_lblArrowMargin.m_cExtent.m_nLeft;
        cBounds.m_nTop = m_lblMenubg.m_cExtent.GetBottom();
        cBounds.m_nHeight = m_tbPause.m_cExtent.m_nTop - cBounds.m_nTop;
        cBounds.m_nWidth = m_pManager->m_nWidth - 2 * cBounds.m_nLeft;
        m_cTargetActionMenu.m_cBounds = cBounds;
    }
    AddControl(&m_cToolTip);
    if (pManager->m_nWidth >= 1024)
    {
        CSWGuiExtent cExtent = m_cExtent;
        cExtent.m_nHeight = g_nScreenHeight;
        cExtent.m_nWidth = g_nScreenWidth;
        CSWGuiPanel::SetExtent(cExtent);
    }
    int nSafeX, nSafeY;
    GetManager()->GetSafeMargin(nSafeX, nSafeY);
    m_nMapHeight = m_lblMap.m_cExtent.m_nHeight;
    m_nMapWidth = m_lblMap.m_cExtent.m_nWidth;
    m_cMapViewport = lblMapview.m_cExtent;
    CSWGuiExtent cNewExtent = m_lblArrow.m_cExtent;
    cNewExtent.m_nLeft = (m_cMapViewport.m_nWidth - cNewExtent.m_nWidth) / 2;
    cNewExtent.m_nTop = (m_cMapViewport.m_nHeight - cNewExtent.m_nHeight) / 2;
    m_nInterfaceOffset = 0;
    m_fCombatMessageTime = -1.0f;
    m_lblArrow.SetExtent(cNewExtent);

    m_lblReticle.m_cBorder.m_cParams.m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
    CSWGuiLabel* pLabel = &m_lblReticle;
#ifndef _XBOX
    pLabel->m_bIgnoreMouse = 1;
#endif
    AddControl(pLabel);
    pLabel = &m_lblStickyReticle;
    pLabel->SetExtent(CSWGuiExtent(0, 0, 16, 16));
    m_lblStickyReticle.m_cBorder.m_cParams.m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
#ifndef _XBOX
    pLabel->m_bIgnoreMouse = 1;
#endif
    m_lblStickyReticle.SetVisible(FALSE);
    AddControl(pLabel);
    m_oidStickyTarget = OBJECT_INVALID;
    m_nTargetId = OBJECT_INVALID;
    m_oidPlayerCharacter = OBJECT_INVALID;
    m_fTargetUpdateDelay = -1.0f;
    m_fActionDescriptionTimer = -1.0f;
    for (nIndex = 0; nIndex < 7; nIndex++)
        m_aSelectedPersonalActions[nIndex] = CSWGuiInterfaceAction::INVALID_ACTION;
    m_cActionDescriptionState.m_bEnabled = 1;
    m_fPortraitTransitionTime = 0.0f;
    ShowActionQueue(FALSE);
    m_nCombatMessage = STRREF_COMBAT_MODE_ENGAGED;
    m_bToolTipShown = FALSE;
    m_btnEqu.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnInv.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnChar.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnAbi.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnJou.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnMsg.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnMap.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnOpt.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnMinimap.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnMenuButtonPressed);
    m_btnEqu.SetFocusable(FALSE);
    m_btnInv.SetFocusable(FALSE);
    m_btnChar.SetFocusable(FALSE);
    m_btnAbi.SetFocusable(FALSE);
    m_btnJou.SetFocusable(FALSE);
    m_btnMsg.SetFocusable(FALSE);
    m_btnMap.SetFocusable(FALSE);
    m_btnOpt.SetFocusable(FALSE);
    m_btnMinimap.SetFocusable(FALSE);
    m_btnClearone.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnClearOneButtonPressed);
    m_btnClearone2.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnClearOneButtonPressed);
    m_btnClearall.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnClearAllButtonPressed);
    m_btnClearone.SetFocusable(FALSE);
    m_btnClearone2.SetFocusable(FALSE);
    m_btnClearall.SetFocusable(FALSE);
    m_lblArrowMargin.SetVisible(FALSE);
    m_lblArrowMargin.SetFocusable(FALSE);
    m_tbPause.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnPauseButtonPressed);
    m_tbSolo.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnSoloButtonPressed);
    m_tbStealth.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnStealthButtonPressed);
    m_tbPause.SetFocusable(FALSE);
    m_tbSolo.SetFocusable(FALSE);
    m_tbStealth.SetFocusable(FALSE);
    m_btnSwapWeapons.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnSwapWeaponsPressed);
    m_btnSwapWeapons.SetFocusable(FALSE);
    m_pBlackDot = NewCAurGUIImage("blackdot");
    m_nDefaultAction = 0;
    m_lblCmbtmodemsg.m_cText.m_cParams.SetText("");
    m_nActionDescriptionBottom = m_cActionDescription.m_cExtent.GetBottom();
    SetActionDescription("");
    UpdateActionDescription();
    m_btnEqu.SetToolTip(STRREF_MENU_EQUIPMENT, GUIEVENT_MENU_EQUIPMENT);
    m_btnInv.SetToolTip(STRREF_MENU_INVENTORY, GUIEVENT_MENU_INVENTORY);
    m_btnChar.SetToolTip(STRREF_MENU_CHARACTER, GUIEVENT_MENU_CHARACTER);
    m_btnMap.SetToolTip(STRREF_MENU_MAP, GUIEVENT_MENU_MAP);
    m_btnMinimap.SetToolTip(STRREF_MENU_MAP, GUIEVENT_MENU_MAP);
    m_btnAbi.SetToolTip(STRREF_MENU_ABILITIES, GUIEVENT_MENU_ABILITIES);
    m_btnJou.SetToolTip(STRREF_MENU_JOURNAL, GUIEVENT_MENU_JOURNAL);
    m_btnOpt.SetToolTip(STRREF_MENU_OPTIONS, GUIEVENT_MENU_OPTIONS);
    m_btnMsg.SetToolTip(STRREF_MENU_MESSAGES, GUIEVENT_MENU_MESSAGES);
    m_tbPause.SetToolTip(STRREF_PAUSE, GUIEVENT_PAUSE);
    m_tbSolo.SetToolTip(STRREF_SOLO, GUIEVENT_SOLO);
    m_tbStealth.SetToolTip(STRREF_STEALTH, GUIEVENT_STEALTH);
    m_btnClearone.SetToolTip(STRREF_CLEAR_ONE, GUIEVENT_CLEAR_ONE);
    m_btnClearone2.SetToolTip(STRREF_CLEAR_ONE, GUIEVENT_CLEAR_ONE);
    m_btnClearall.SetToolTip(STRREF_CLEAR_ALL, GUIEVENT_CLEAR_ALL);
    m_btnSwapWeapons.SetToolTip(STRREF_SWITCH_WEAPONS, GUIEVENT_SWITCH_WEAPONS);
    m_bSelectingUseItemTarget = FALSE;
    m_nUseItemTargetMember = 0;
    m_oidUseItemPending = OBJECT_INVALID;
    m_fFormMessageTime = 0.0f;
    m_nFormMessage = 0;

    float fScaleX = 1.0f;
    float fScaleY = 1.0f;
    if (g_pAppManager->GetClientExoApp()->GetSWGuiManager() != NULL)
    {
        fScaleX = (float)g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nWidth / (float)g_nGUIWidth;
        fScaleY = (float)g_pAppManager->GetClientExoApp()->GetSWGuiManager()->m_nHeight / (float)g_nGUIHeight;
    }
    cNewExtent.m_nLeft = (int)(fScaleX * CANCEL_ITEM_SELECT_LEFT);
    cNewExtent.m_nTop = (int)(fScaleY * CANCEL_ITEM_SELECT_TOP);
    cNewExtent.m_nHeight = (int)(fScaleY * CANCEL_ITEM_SELECT_HEIGHT);
    cNewExtent.m_nWidth = (int)(fScaleX * CANCEL_ITEM_SELECT_WIDTH);
    m_btnCancelPartyItemSelect.m_cBorder.m_cParams.SetCornerImage("uibit_brdr_16bct", FALSE);
    m_btnCancelPartyItemSelect.m_cBorder.m_cParams.SetEdgeImage("uibit_brdr_16bet", FALSE);
    m_btnCancelPartyItemSelect.m_cBorder.m_cParams.SetFillImage("uibit_fill_2bt", FALSE);
    m_btnCancelPartyItemSelect.m_cBorder.m_cParams.m_nBorderDim = 16;
    m_btnCancelPartyItemSelect.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_btnCancelPartyItemSelect.m_cBorder.m_cParams.m_nInnerOffset = 10;
    m_btnCancelPartyItemSelect.m_cBorder.m_cParams.m_nInnerOffsetY = 12;
    m_btnCancelPartyItemSelect.m_cHilite.m_cParams.SetCornerImage("uibit_brdr_16bct", FALSE);
    m_btnCancelPartyItemSelect.m_cHilite.m_cParams.SetEdgeImage("uibit_brdr_16bet", FALSE);
    m_btnCancelPartyItemSelect.m_cHilite.m_cParams.SetFillImage("uibit_fill_2bt", FALSE);
    m_btnCancelPartyItemSelect.m_cHilite.m_cParams.m_nBorderDim = 16;
    m_btnCancelPartyItemSelect.m_cHilite.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_btnCancelPartyItemSelect.m_cHilite.m_cParams.m_nInnerOffset = 10;
    m_btnCancelPartyItemSelect.m_cHilite.m_cParams.m_nInnerOffsetY = 12;
    m_btnCancelPartyItemSelect.AddEvent(GUIEVENT_A_BUTTON, this, (PFNGUIEVENT)&CSWGuiMainInterface::OnCancelPartyItemSelect);
    m_btnCancelPartyItemSelect.SetFocusable(FALSE);
    m_btnCancelPartyItemSelect.SetExtent(cNewExtent);
    AddControl(&m_btnCancelPartyItemSelect);
    m_bPersonalActionScrolled = FALSE;
}
#endif
#ifndef _XBOX
void CSWGuiMainInterface::OnDefaultActionLeft(CSWGuiControl* pControl)  // PC 0x006E3980 GOG 0x006E4670
{
    if (pControl->m_bSelected)
    {
        int nIndex = pControl->m_nIndex;
        if (nIndex >= 0 && nIndex < 6)
        {
            DoPersonalAction(nIndex, FALSE);
            return;
        }

        DoTargetAction(nIndex - 6, TRUE);
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnActionUpArrowPressed(CSWGuiControl* pControl)  // PC 0x006E3A70 GOG 0x006E3660
{
    TraceActionScroll();
    if (pControl->m_bSelected)
    {
        ResetPartyMemberItemUse();
        m_bPersonalActionScrolled = TRUE;
        int nIndex = pControl->m_nIndex;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()
                ->m_bAutopauseActionMenu != 0)
        {
            g_pAppManager->GetClientExoApp()->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
        }
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_USE_VERTICAL_MENU, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        SelectPrevPersonalAction(nIndex);
    }
}
#endif

#ifndef _XBOX
void CSWGuiMainInterface::OnActionDownArrowPressed(CSWGuiControl* pControl)  // PC 0x006E3AF0 GOG 0x006E36E0
{
    TraceActionScroll();
    if (pControl->m_bSelected)
    {
        ResetPartyMemberItemUse();
        int nIndex = pControl->m_nIndex;
        m_bPersonalActionScrolled = TRUE;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()
                ->m_bAutopauseActionMenu != 0)
        {
            g_pAppManager->GetClientExoApp()->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
        }
        g_pAppManager->GetClientExoApp()->ShowTutorialWindow(TUTORIAL_USE_VERTICAL_MENU, OBJECT_INVALID,
                                                           OBJECT_INVALID, 0);
        SelectNextPersonalAction(nIndex);
    }
}
#endif

#ifdef _XBOX
void CSWGuiMainInterfaceAction::Initialize(CSWGuiMainInterface* pMainInterface,  // Xbox 0x000DC060
                                          int nAction)
{
    CExoString sControl;
    CSWGuiLabel cLabel;

    sControl.Format("LBL_ICON%d", nAction);
    pMainInterface->InitControl(m_lblIcon, sControl, 1);
    m_cIconExtent = m_lblIcon.m_cExtent;
    sControl.Format("LBH_BORDER%d", nAction);
    pMainInterface->InitControl(m_lbhBorder, sControl, 1);
    m_cBorderExtent = m_lbhBorder.m_cExtent;
    sControl.Format("LBH_ARROW%d", nAction);
    pMainInterface->InitControl(m_lbhArrow, sControl, 1);
    m_cArrowExtent = m_lbhArrow.m_cExtent;
    sControl.Format("LBL_ICON%dB", nAction);
    pMainInterface->InitControl(cLabel, sControl, 0);
    m_cIconBExtent = cLabel.m_cExtent;
    sControl.Format("LBH_BORDER%dB", nAction);
    pMainInterface->InitControl(cLabel, sControl, 0);
    m_cBorderBExtent = cLabel.m_cExtent;
    sControl.Format("LBH_ARROW%dB", nAction);
    pMainInterface->InitControl(cLabel, sControl, 0);
    m_cArrowBExtent = cLabel.m_cExtent;
    m_lbhBorder.AddEvent(GUIEVENT_MOUSE_ENTER, pMainInterface,
        (PFNGUIEVENT)&CSWGuiMainInterface::UpdateActionDescription);
}
#else
void CSWGuiMainInterfaceAction::Initialize(CSWGuiMainInterface* pMainInterface,  // PC 0x006E3B70 GOG 0x006E46D0
                                          int nAction, BOOL bTarget)
{

    CExoString sControl;
    CSWGuiLabel cLabel;
    m_bTarget = bTarget;
    CExoString sType(bTarget ? "TARGET" : "ACTION");

    sControl.Format("BTN_%s%d", sType.CStr(), nAction);
    BOOL bAddToPanel = !bTarget;
    pMainInterface->InitControl(m_btnAction, sControl, bAddToPanel);
    sControl.Format("LBL_%s%d", sType.CStr(), nAction);
    pMainInterface->InitControl(m_btnIcon, sControl, bAddToPanel);
    sControl.Format("BTN_%sUP%d", sType.CStr(), nAction);
    pMainInterface->InitControl(m_btnUp, sControl, bAddToPanel);
    sControl.Format("BTN_%sDOWN%d", sType.CStr(), nAction);
    pMainInterface->InitControl(m_btnDown, sControl, bAddToPanel);

    if (m_bTarget)
    {
        m_btnAction.AddChildControl(&m_btnIcon);
#ifndef _XBOX
        m_btnIcon.m_pParent = &m_btnAction;
#endif
        m_btnAction.AddChildControl(&m_btnUp);
#ifndef _XBOX
        m_btnUp.m_pParent = &m_btnAction;
#endif
        m_btnAction.AddChildControl(&m_btnDown);
#ifndef _XBOX
        m_btnDown.m_pParent = &m_btnAction;
#endif
        nAction += 6;
    }

    PFNGUIEVENT pUp;
    PFNGUIEVENT pDown;
    PFNGUIEVENT pFocus;
    if (bTarget)
    {
        pUp = (PFNGUIEVENT)&CSWGuiMainInterface::OnTargetUpArrowPressed;
        pDown = (PFNGUIEVENT)&CSWGuiMainInterface::OnTargetDownArrowPressed;
        pFocus = (PFNGUIEVENT)&CSWGuiMainInterface::OnTargetActionFocus;
    }
    else
    {
        pUp = (PFNGUIEVENT)&CSWGuiMainInterface::OnActionUpArrowPressed;
        pDown = (PFNGUIEVENT)&CSWGuiMainInterface::OnActionDownArrowPressed;
        pFocus = (PFNGUIEVENT)&CSWGuiMainInterface::OnDefaultActionFocus;
    }

    m_btnIcon.SetFocusable(FALSE);
    m_btnIcon.AddEvent(GUIEVENT_A_BUTTON, pMainInterface,
        (PFNGUIEVENT)&CSWGuiMainInterface::OnDefaultActionLeft);
    m_btnIcon.AddEvent(GUIEVENT_MOUSE_ENTER, pMainInterface, pFocus);
    m_btnIcon.AddEvent(GUIEVENT_MOUSE_WHEEL_UP, pMainInterface, pUp);
    m_btnIcon.AddEvent(GUIEVENT_MOUSE_WHEEL_DOWN, pMainInterface, pDown);
    m_btnIcon.m_nIndex = nAction;

    m_btnAction.SetFocusable(FALSE);
    m_btnAction.AddEvent(GUIEVENT_MOUSE_ENTER, pMainInterface, pFocus);
    m_btnAction.AddEvent(GUIEVENT_MOUSE_WHEEL_UP, pMainInterface, pUp);
    m_btnAction.AddEvent(GUIEVENT_MOUSE_WHEEL_DOWN, pMainInterface, pDown);
    m_btnAction.AddEvent(GUIEVENT_MOUSE_EXIT, pMainInterface,
        (PFNGUIEVENT)&CSWGuiMainInterface::OnPersonalActionExit);
    m_btnAction.m_nIndex = nAction;

    m_btnUp.SetFocusable(FALSE);
    m_btnUp.AddEvent(GUIEVENT_A_BUTTON, pMainInterface, pUp);
    m_btnUp.AddEvent(GUIEVENT_MOUSE_ENTER, pMainInterface, pFocus);
    m_btnUp.AddEvent(GUIEVENT_MOUSE_WHEEL_UP, pMainInterface, pUp);
    m_btnUp.AddEvent(GUIEVENT_MOUSE_WHEEL_DOWN, pMainInterface, pDown);
    m_btnUp.m_nIndex = nAction;

    m_btnDown.SetFocusable(FALSE);
    m_btnDown.AddEvent(GUIEVENT_A_BUTTON, pMainInterface, pDown);
    m_btnDown.AddEvent(GUIEVENT_MOUSE_ENTER, pMainInterface, pFocus);
    m_btnDown.AddEvent(GUIEVENT_MOUSE_WHEEL_UP, pMainInterface, pUp);
    m_btnDown.AddEvent(GUIEVENT_MOUSE_WHEEL_DOWN, pMainInterface, pDown);
    m_btnDown.m_cBorder.m_cParams.m_fRotation = 180.0f;
    m_btnDown.m_cHilite.m_cParams.m_fRotation = 180.0f;
    m_btnDown.m_nIndex = nAction;

    m_btnUp.SetToolTip(STRREF_ACTION_MENU_UP, GUIEVENT_ACTION_MENU_UP);
    m_btnDown.SetToolTip(STRREF_ACTION_MENU_DOWN, GUIEVENT_ACTION_MENU_DOWN);
    switch (nAction)
    {
    case 4:
        m_btnIcon.m_nToolTipStrRef = STRREF_SELECT_BEHAVIOR;
        break;
    case 5:
        m_btnIcon.m_nToolTipStrRef = STRREF_ACTIVATE_FORM;
        break;
    case 0:
        m_btnIcon.SetToolTip(STRREF_ACTIVATE_FRIENDLY_POWER,
                                    GUIEVENT_ACTIVATE_FRIENDLY_POWER);
        break;
    case 1:
        m_btnIcon.SetToolTip(STRREF_ACTIVATE_MEDICAL_ITEM,
                                    GUIEVENT_ACTIVATE_MEDICAL_ITEM);
        break;
    case 2:
        m_btnIcon.SetToolTip(STRREF_ACTIVATE_NON_MEDICAL_ITEM,
                                    GUIEVENT_ACTIVATE_NON_MEDICAL_ITEM);
        break;
    case 3:
        m_btnIcon.SetToolTip(STRREF_ACTIVATE_MINE, GUIEVENT_ACTIVATE_MINE);
        break;
    case 6:
        m_btnIcon.SetToolTip(STRREF_ACTIVATE_LEFT_ACTION,
                                    GUIEVENT_ACTIVATE_LEFT_ACTION);
        break;
    case 7:
        m_btnIcon.SetToolTip(STRREF_ACTIVATE_MIDDLE_ACTION,
                                    GUIEVENT_ACTIVATE_MIDDLE_ACTION);
        break;
    case 8:
        m_btnIcon.SetToolTip(STRREF_ACTIVATE_RIGHT_ACTION,
                                    GUIEVENT_ACTIVATE_RIGHT_ACTION);
        break;
    }
}
#endif

#ifndef _XBOX
#endif

#ifndef _XBOX
CSWGuiTargetActionMenu::~CSWGuiTargetActionMenu()  // PC 0x006E41C0 GOG 0x006E37D0
{
}
#endif
#ifndef _XBOX
CSWGuiMainInterface::~CSWGuiMainInterface()  // PC 0x006E4270 GOG 0x006E3880
{
#ifndef _XBOX
    if (m_pBlackDot != NULL)
    {
        delete m_pBlackDot;
    }
#endif
}
#endif
CSWGuiMainInterface* CSWGuiFloatyText::m_pMainInterface;
// PC 0x006E45C0 GOG 0x006E3BD0 Xbox 0x000DC3B0
void CSWGuiMainInterface::Draw(float fElapsed)
{
    if (!m_bNeedsDraw)
        return;

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
    if (pPlayer == NULL || pPlayer->GetId() == OBJECT_INVALID)
        return;

    if (m_fActionDescriptionTimer != -1.0f)
    {
        m_fActionDescriptionTimer -= fElapsed;
        if (m_fActionDescriptionTimer <= 0.0f)
            m_fActionDescriptionTimer = -1.0f;
    }
#ifndef _XBOX
    UpdatePortraits();
    UpdateGameMenu();
    float fIndicatorElapsed = m_pManager->m_fGuiScale;
    UpdateIndicator(fIndicatorElapsed);
    m_cTargetActionMenu.UpdateTimers(fElapsed);
#endif
#ifdef _XBOX
    if (m_bSelectingUseItemTarget)
    {
        m_fActionBarAlpha = 0.0f;
        m_fActionBarIdleElapsed = 0.0f;
    }
    for (int nCharacter = 0; nCharacter < 3; nCharacter++)
    {
        if (m_aCharacters[nCharacter].m_aBars[CSWGuiMainInterfaceChar::BAR_VIT].m_bVisible &&
            m_aCharacters[nCharacter].m_aBars[CSWGuiMainInterfaceChar::BAR_VIT].m_nMaxValue !=
                m_aCharacters[nCharacter].m_aBars[CSWGuiMainInterfaceChar::BAR_VIT].m_nCurValue)
        {
            m_fActionBarIdleElapsed = 0.0f;
            break;
        }
    }
    if (m_bActionBarFadeEnabled && g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bGuiFade)
    {
        m_fActionBarAlpha += fElapsed;
        m_fActionBarIdleElapsed += fElapsed;
    }
    if (m_fActionBarAlpha >= m_fActionBarIdleTime)
    {
        if (!m_bActionBarHidden)
        {
            m_fActionBarFadeTimer = m_fActionBarFadeTime;
            m_bActionBarHidden = TRUE;
        }
    }
    else
    {
        m_bActionBarHidden = FALSE;
        m_fActionBarFadeTimer = -1.0f;
        m_fActionBarTargetAlpha = 1.0f;
        SetActionBarAlpha(1.0f);
    }
    if (m_fActionBarIdleElapsed >= m_fActionBarIdleRemaining)
    {
        if (!m_bActionBarFading)
        {
            m_fActionBarFadeElapsed = m_fActionBarFadeRemaining;
            m_bActionBarFading = TRUE;
        }
    }
    else
    {
        m_bActionBarFading = FALSE;
        m_fActionBarFadeElapsed = -1.0f;
        m_fActionBarAlphaScale = 1.0f;
        SetPartyBarAlpha(1.0f);
    }
    if (m_bActionBarHidden)
    {
        if (m_fActionBarFadeTimer != -1.0f)
        {
            m_fActionBarFadeTimer -= fElapsed;
            if (m_fActionBarFadeTimer <= -1.0f)
                m_fActionBarFadeTimer = -1.0f;
        }
        if (m_fActionBarFadeTimer > 0.0f)
            m_fActionBarTargetAlpha = (1.0f / m_fActionBarFadeTime) * m_fActionBarFadeTimer;
        else
            m_fActionBarTargetAlpha = 0.0f;
        SetActionBarAlpha(m_fActionBarTargetAlpha);
    }
    if (m_bActionBarFading)
    {
        if (m_fActionBarFadeElapsed != 1.0f)
        {
            m_fActionBarFadeElapsed -= fElapsed;
            if (m_fActionBarFadeElapsed <= -1.0f)
                m_fActionBarFadeElapsed = -1.0f;
        }
        if (m_fActionBarFadeElapsed > 0.0f)
            m_fActionBarAlphaScale = (1.0f / m_fActionBarFadeRemaining) * m_fActionBarFadeElapsed;
        else
            m_fActionBarAlphaScale = 0.0f;
        SetPartyBarAlpha(m_fActionBarAlphaScale);
    }
#endif
    PopulateMenus(TRUE);
#ifdef _XBOX
    if (m_bSelectingUseItemTarget)
    {
        m_fFormMessageTime = 0.0f;
        m_nFormMessage = 0;
        CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(m_nUseItemTargetMember);
        OBJECT_ID oidItem = m_oidUseItemPending;
        OBJECT_ID oidServer = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidItem);
        CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidServer);
        CSWSCreature* pServerCharacter = pCharacter->GetServerCreature();
        CExoString sText;
        if (pServerCharacter->CanUseItem(pItem, FALSE, TRUE))
        {
            sText = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_XBOX_USE_ITEM_ON) + " " + pCharacter->GetName();
            sText = sText + "\n" + g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_XBOX_USE_ITEM_CANCEL);
            m_lblHelp.m_cText.m_cParams.SetText(sText);
            m_lblHelp.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        }
        else
        {
            sText = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_XBOX_CANNOT_USE_ITEM_ON) + " " + pCharacter->GetName();
            sText = sText + "\n" + g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_XBOX_USE_ITEM_CANCEL);
            m_lblHelp.m_cText.m_cParams.SetText(sText);
            m_lblHelp.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        }
        m_lblHelp.SetVisible(1);
        m_lblHelp.Draw(fElapsed);
    }
    else if (m_fFormMessageTime > 0.0f)
    {
        m_fFormMessageTime -= fElapsed;
        if (m_fFormMessageTime <= 0.0f)
        {
            m_fFormMessageTime = 0.0f;
        }
        else
        {
            m_lblHelp.m_cText.m_cParams.SetText(g_pAppManager->GetClientExoApp()->GetGUIString(m_nFormMessage));
            m_lblHelp.m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_lblHelp.SetVisible(1);
            m_lblHelp.Draw(fElapsed);
        }
    }
    else
    {
        m_lblHelp.SetVisible(0);
    }
#else
    if (SWGUIMAININTERFACEPC2_DEBUG)
    {
        CExoArrayList<CSWGuiInterfaceAction> lstActions;
    }
    if (m_bSelectingUseItemTarget)
    {
        CSWSCreature* pServerCreature = pPlayer->GetServerCreature();
        if (pServerCreature != NULL &&
            (pServerCreature->IsDebilitated(FALSE) || (pServerCreature)->GetDead() ||
             pServerCreature->GetDeadTemp()))
        {
            m_bSelectingUseItemTarget = FALSE;
        }
    }
    BOOL bSelectingUseItemTarget = m_bSelectingUseItemTarget;
    if (bSelectingUseItemTarget)
    {
        m_fFormMessageTime = 0.0f;
        m_nFormMessage = 0;
        CExoString sText;
        if (m_nUseItemTargetMember == -1)
        {
            sText = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_USE_ITEM_SELECT_MEMBER);
            sText = sText + "\n" + g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_USE_ITEM_CANCEL);
            m_btnCancelPartyItemSelect.m_cText.m_cParams.SetText(sText);
            m_btnCancelPartyItemSelect.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        }
        else
        {
            int nMember = m_nUseItemTargetMember;
            if (nMember == 2 &&
                g_pAppManager->GetClientExoApp()->GetSWParty()->m_nCharacters != 3)
            {
                nMember = 1;
            }
            CSWCCreature* pCharacter = g_pAppManager->GetClientExoApp()->GetSWParty()->GetCharacter(nMember);
            OBJECT_ID oidItem = m_oidUseItemPending;
            OBJECT_ID oidServer = g_pAppManager->GetServerExoApp()->ClientToServerObjectId(oidItem);
            CSWSItem* pItem = g_pAppManager->GetServerExoApp()->GetItemByGameObjectID(oidServer);
            CSWSCreature* pServerCharacter = pCharacter->GetServerCreature();
            if (pServerCharacter->CanUseItem(pItem, FALSE, TRUE))
            {
                sText = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_USE_ITEM_ON);
                sText = sText + " " + pCharacter->GetName();
                sText = sText + "\n" + g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_USE_ITEM_CANCEL);
                m_btnCancelPartyItemSelect.m_cText.m_cParams.SetText(sText);
                m_btnCancelPartyItemSelect.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            }
            else
            {
                sText = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CANNOT_USE_ITEM_ON);
                sText = sText + " " + pCharacter->GetName();
                sText = sText + "\n" + g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_USE_ITEM_CANCEL);
                m_btnCancelPartyItemSelect.m_cText.m_cParams.SetText(sText);
                m_btnCancelPartyItemSelect.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            }
        }
        m_btnCancelPartyItemSelect.SetEnabled(TRUE);
        m_btnCancelPartyItemSelect.SetVisible(TRUE);
        m_btnCancelPartyItemSelect.Draw(fElapsed);
    }
    else if (m_fFormMessageTime > 0.0f)
    {
        m_fFormMessageTime -= fElapsed;
        if (m_fFormMessageTime <= 0.0f)
        {
            m_fFormMessageTime = 0.0f;
        }
        else
        {
            m_btnCancelPartyItemSelect.m_cText.m_cParams.SetText(
                g_pAppManager->GetClientExoApp()->GetGUIString(m_nFormMessage));
            m_btnCancelPartyItemSelect.m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
            m_btnCancelPartyItemSelect.SetEnabled(FALSE);
            m_btnCancelPartyItemSelect.SetVisible(TRUE);
            m_btnCancelPartyItemSelect.Draw(fElapsed);
        }
    }
    else
    {
        m_btnCancelPartyItemSelect.SetVisible(FALSE);
    }
#endif
    for (int nStatus = 0; nStatus < GUI_STATUS_COUNT; nStatus++)
    {
        float fStatusElapsed = m_pManager->m_fGuiScale;
        m_aEffects[nStatus].Update(fStatusElapsed);
    }

    if (m_fPortraitTransitionTime > 0.0f)
    {
        m_fPortraitTransitionTime -= fElapsed;
        if (m_fPortraitTransitionTime > 0.0f)
        {
            for (int nPortrait = 0; nPortrait < 3; nPortrait++)
                m_aCharacters[nPortrait].Adjust(m_fPortraitTransitionTime);
            m_cTransitionCharacter.Adjust(m_fPortraitTransitionTime);
        }
        else
        {
            for (int nPortrait = 0; nPortrait < 3; nPortrait++)
                m_aCharacters[nPortrait].Adjust(0.25f);
            m_cTransitionCharacter.Adjust(0.25f);
#ifdef _XBOX
            m_cTransitionCharacter.Show(0, 0, 0, 0, 0);
#else
            m_cTransitionCharacter.Show(FALSE, 0, 0, 0);
#endif
            m_fPortraitTransitionTime = 0.0f;
        }
    }
#ifdef _XBOX
    UpdatePortraits();
    float fIndicatorElapsed = m_pManager->m_fGuiScale;
    UpdateIndicator(fIndicatorElapsed);
#endif
    ShowActionQueue(g_pAppManager->GetClientExoApp()->GetCombatMode());
    for (int nAction = 0; nAction < 7; nAction++)
#ifdef _XBOX
        m_aPersonalActions[nAction].Update(fElapsed, m_bActionBarHidden);
#else
        m_aPersonalActions[nAction].Update(fElapsed);
#endif
    if (m_cActionDescriptionState.m_bEnabled)
        UpdateActionQueue();

    if (g_bShowIndicator)
    {
        DrawMap(fElapsed);
#ifdef _XBOX
        DrawActionDescription(fElapsed);
#endif
        CSWGuiPanel::Draw(fElapsed);
#ifndef _XBOX
        m_cTargetActionMenu.Draw(fElapsed);
#endif
        AurGUIStartLayer();
        if (AurGUISetupViewport(m_cExtent.m_nLeft, m_cExtent.m_nTop,
                                m_cExtent.m_nWidth, m_cExtent.m_nHeight,
                                m_vColor, false, m_fAlpha))
        {
            for (int nText = m_lFloatyText.num - 1; nText >= 0; nText--)
            {
                if (m_lFloatyText[nText] != NULL)
                    m_lFloatyText[nText]->Draw(fElapsed);
            }
            AurGUICloseViewport();
        }
        for (int nPortrait = 0; nPortrait < 3; nPortrait++)
        {
            BOOL bLarge = nPortrait == 0;
            m_aCharacters[nPortrait].DrawEffects(fElapsed, bLarge);
        }
        m_cTransitionCharacter.DrawEffects(fElapsed, FALSE);
#ifdef _XBOX
        for (int nAction = 0; nAction < NUM_PERSONAL_MENUS; nAction++)
            m_aPersonalActions[nAction].Draw(fElapsed);
#endif
        AurGUIStopLayer();
    }
}

#ifndef _XBOX
void CSWGuiTargetActionMenu::Initialize(CSWGuiMainInterface* pMainInterface)  // PC 0x006E4010 GOG 0x006E4C80
{
    m_pMainInterface = pMainInterface;

    for (int nMenu = 0; nMenu < 3; nMenu++)
    {
        m_aActions[nMenu].Initialize(pMainInterface, nMenu, TRUE);
    }

    pMainInterface->InitControl(m_cNameLabel, "LBL_NAME", FALSE);
    pMainInterface->InitControl(m_cNameBackground, "LBL_NAMEBG", FALSE);
    pMainInterface->InitControl(m_cHealthBackground, "LBL_HEALTHBG", FALSE);
    pMainInterface->InitControl(m_cHealthBar, "PB_HEALTH", FALSE);

    CSWGuiExtent& cNameExtent = m_cNameLabel.m_cExtent;
    m_cExtent.m_nWidth = cNameExtent.m_nWidth;
    char nBottom = cNameExtent.m_nTop + cNameExtent.m_nHeight;
    m_nHealthBarSpacing = m_cHealthBar.m_cExtent.m_nTop - nBottom;
    m_nActionSpacing =
        m_aActions[0].m_btnAction.m_cExtent.m_nTop - nBottom;

    SetNameLabel("");
}
#endif

// PC 0x006E4EB0 GOG 0x006E44C0 Xbox 0x000DECF0
void CSWGuiMainInterface::AddFloatyText(OBJECT_ID oidObject,
                                        const CExoString& sText,
                                        const Vector& vColor, float fDuration)
{
    TraceFloatyText();
    CSWGuiFloatyText* pFloatyText = new CSWGuiFloatyText;
    pFloatyText->CreateEntry(oidObject, sText, vColor, fDuration);

    for (int i = m_lFloatyText.num - 1; i >= 0; i--)
    {
        CSWGuiFloatyText* pOldText = m_lFloatyText.element[i];
        if (pOldText->m_oidObject == oidObject)
        {
            if (++pOldText->m_bActive <= SWGUI_FLOATY_TEXT_MAX_LINES)
            {
                pOldText->m_cExtent.m_nTop -= pOldText->m_cExtent.m_nHeight;
                pOldText->SetExtent(pOldText->m_cExtent);
            }
            else
            {
                delete m_lFloatyText.element[i];
                m_lFloatyText.DelIndex(i);
            }
        }
    }

    m_lFloatyText.Add(pFloatyText);
}
#ifndef _XBOX
CSWGuiTargetActionMenu::CSWGuiTargetActionMenu()  // PC 0x006E5060 GOG 0x006E4B70
{
    for (int nTargetType = 0; nTargetType < 4; nTargetType++)
    {
        for (int nMenu = 0; nMenu < 3; nMenu++)
        {
            m_aSelectedActions[nTargetType][nMenu] =
                CSWGuiInterfaceAction::INVALID_ACTION;
        }
    }
    m_nTargetType = CSWCCreature::TARGET_INTERFACE_INVALID;
    m_bVisible = 0;
    m_bMouseOver = 0;
    m_fFeedbackTimer = -1.0f;
    m_fMouseOverTimer = -1.0f;
    m_nSelectedAction = 0;
}
#endif

#ifdef _XBOX

enum
{
    XBOX_RETICLE_OBJECT_FAR_RANGE = 10,
    XBOX_ITEM_ACTION_MASK = 0x40000000,
    XBOX_ACTION_CLEAR_SELECTION = 1036,
    XBOX_STRREF_ATTACK_ALREADY_QUEUED = 42478
};

// Xbox 0x000D9210
void CSWGuiMainInterface::ParseTargetName(CExoString& sName)
{
    int nTokenStart = sName.Find('<');
    int nCustomStart = sName.Find('{');
    if (nTokenStart != -1 || nCustomStart != -1)
    {
        g_pSWTlkTable->ParseStr(
            sName,
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter(),
            0, 1);
    }
}

void CSWGuiMainInterface::UpdateIndicator(float fElapsed)  // Xbox 0x000DAC90
{
    CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(m_nTargetId);
    BOOL bTarget = FALSE;
    int nPoint = 0;
    int nSize = STICKY_RETICLE_MAX_SIZE;
    Vector vPoint;
    CResRef cReticle;
    CResRef cArrow;
    CSWGuiExtent cExtent;
    int nWidth = m_pManager->m_nWidth;
    int nHeight = m_pManager->m_nHeight;

    if (pObject != NULL && pObject->AsSWCObject() != NULL)
    {
        m_fActionBarAlpha = 0.0f;
        m_fActionBarIdleElapsed = 0.0f;
        CSWCObject* pTarget = pObject->AsSWCObject();
        BOOL bFriendly = TRUE;
        int nPoisonState = 0;
        int nMarginX;
        int nMarginY;
        m_pManager->GetSafeMargin(nMarginX, nMarginY);
        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
        bTarget = TRUE;
        nPoint = pTarget->GetReticlePoint(vPoint);
        if (nPoint != CSWCObject::RETICLE_POINT_UNAVAILABLE)
        {
            switch (pObject->m_nObjectType)
            {
            case SW_OBJECT_TYPE_CREATURE:
                {
                    CSWSCreature* pCreature = pTarget->AsSWCCreature()->GetServerCreature();
                    bFriendly = !pTarget->IsHostile() && !g_pAppManager->GetClientExoApp()->GetTargetChanging();
                    int nCreaturePoison = pCreature != NULL ? pCreature->m_nPoisonState : 0;
                    nPoisonState = nCreaturePoison;
                    Vector vOffset = pPlayer->m_vPosition - pTarget->m_vPosition;
                    float fDistanceSquared = vOffset * vOffset;
                    if (fDistanceSquared >= STICKY_RETICLE_FAR_RANGE * STICKY_RETICLE_FAR_RANGE)
                        nSize = STICKY_RETICLE_CREATURE_MIN_SIZE;
                    else if (fDistanceSquared > STICKY_RETICLE_NEAR_RANGE * STICKY_RETICLE_NEAR_RANGE)
                        nSize = STICKY_RETICLE_MAX_SIZE - (int)(((sqrt(fDistanceSquared) - STICKY_RETICLE_NEAR_RANGE) / (STICKY_RETICLE_FAR_RANGE - STICKY_RETICLE_NEAR_RANGE)) * (STICKY_RETICLE_MAX_SIZE - STICKY_RETICLE_CREATURE_MIN_SIZE));

                    if (bFriendly)
                    {
                        cReticle = "friendlyreticle";
                        cArrow = "friendlyarrow";
                    }
                    else
                    {
                        if (g_pAppManager->GetClientExoApp()->GetCombatMode())
                        {
                            cReticle = "combatreticle";
                            if (m_fTargetUpdateDelay > 0.0f)
                            {
                                m_fTargetUpdateDelay -= fElapsed;
                                if (m_fTargetUpdateDelay <= 0.0f)
                                    m_fTargetUpdateDelay = 0.0f;
                                else
                                    nSize += (int)((1.0f - (0.5f - m_fTargetUpdateDelay) * 2.0f) * STICKY_RETICLE_MAX_SIZE);
                            }
                            else if (m_fTargetUpdateDelay == -1.0f)
                            {
                                m_fTargetUpdateDelay = 0.5f;
                                nSize += STICKY_RETICLE_MAX_SIZE;
                            }
                        }
                        else
                            cReticle = "hostilereticle";
                        cArrow = "hostilearrow";
                    }
                }
                break;
            case SW_OBJECT_TYPE_TRIGGER:
            case SW_OBJECT_TYPE_PLACEABLE:
            case SW_OBJECT_TYPE_DOOR:
                {
                    CSWCDoor* pDoor = pTarget->AsSWCDoor();
                    CSWCPlaceable* pPlaceable = pTarget->AsSWCPlaceable();
                    CSWCTrigger* pTrigger = pTarget->AsSWCTrigger();
                    if (pDoor != NULL && pDoor->m_bTrapDetected && pDoor->m_bTrap)
                        bFriendly = FALSE;
                    else if (pTrigger != NULL)
                        bFriendly = !pTrigger->IsHostile();
                    else if (pPlaceable != NULL)
                    {
                        if (pPlaceable->m_bTrap && pPlaceable->m_bTrapDetected)
                            bFriendly = FALSE;
                        else if (pPlaceable->IsHostile())
                        {
                            if (pPlaceable->GetServerObject()->GetReputation(pPlayer->GetServerObject()->GetId(), FALSE) <= CSWSObject::MAX_HOSTILE_REPUTATION)
                                bFriendly = FALSE;
                        }
                    }
                    float fX = pPlayer->m_vPosition.m_fX - pTarget->m_vPosition.m_fX;
                    float fY = pPlayer->m_vPosition.m_fY - pTarget->m_vPosition.m_fY;
                    float fZ = pPlayer->m_vPosition.m_fZ - pTarget->m_vPosition.m_fZ;
                    float fDistanceSquared = fX * fX + fY * fY + fZ * fZ;
                    if (fDistanceSquared >= XBOX_RETICLE_OBJECT_FAR_RANGE * XBOX_RETICLE_OBJECT_FAR_RANGE)
                        nSize = STICKY_RETICLE_OBJECT_MIN_SIZE;
                    else if (fDistanceSquared > STICKY_RETICLE_NEAR_RANGE * STICKY_RETICLE_NEAR_RANGE)
                        nSize = STICKY_RETICLE_MAX_SIZE - (int)(((sqrt(fDistanceSquared) - STICKY_RETICLE_NEAR_RANGE) / (XBOX_RETICLE_OBJECT_FAR_RANGE - STICKY_RETICLE_NEAR_RANGE)) * (STICKY_RETICLE_MAX_SIZE - STICKY_RETICLE_OBJECT_MIN_SIZE));
                    cReticle = bFriendly ? "friendlyreticle" : "hostilereticle";
                    cArrow = bFriendly ? "friendlyarrow" : "hostilearrow";
                }
                break;
            default:
                return;
            }
        }

        CSWSObject* pServerObject = pTarget->GetServerObject();
        if (pServerObject != NULL)
        {
            float fAlpha = 1.0f;
            CExoString sName;
            unsigned long nFeedbackTime;
            pTarget->GetFeedbackInfo(sName, nFeedbackTime);
            if (nFeedbackTime != 0)
            {
                float fFraction = nFeedbackTime * 0.0002f;
                if (fFraction < 0.5)
                    fAlpha = fFraction * 2.0f;
            }
            else
            {
                sName = pTarget->GetName();
                if (pTarget->AsSWCPlaceable() != NULL)
                {
                    CSWSPlaceable* pPlaceable =
                        pTarget->AsSWCPlaceable()->GetServerPlaceable();
                    if (pPlaceable != NULL &&
                        pPlaceable->m_bHasInventory &&
                        pPlaceable->AsSWSPlaceable()->GetItemCount(FALSE) == 0)
                    {
                        BOOL bUseSearch = FALSE;
                        g_pRules->Get2DArrays()->m_pPlaceables->GetINTEntry(
                            pTarget->AsSWCPlaceable()->GetAppearance(),
                            "UseSearch", &bUseSearch);
                        if (bUseSearch)
                        {
                            sName = sName + " (" +
                                    g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_NOTHING) +
                                    ")";
                        }
                        else
                        {
                            sName = sName + " (" +
                                    g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_EMPTY) +
                                    ")";
                        }
                    }
                }
            }
            ParseTargetName(sName);
            m_lblName.m_cText.m_cParams.SetText(sName);
            m_lblName.m_cText.m_cParams.m_fAlpha = fAlpha;
            m_pbHealth.SetMaxValue(pServerObject->GetMaxHitPoints());
            m_pbHealth.SetCurValue(pServerObject->GetCurrentHitPoints());
        }

        if (bFriendly)
        {
            if (nPoisonState)
                m_pbHealth.m_cFill.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
            else
                m_pbHealth.m_cFill.m_cParams.m_vColor = m_vIndicateColor;
            m_lblIndicate.m_cBorder.m_cParams.m_vColor = m_vIndicateColor;
        }
        else
        {
            if (nPoisonState)
                m_pbHealth.m_cFill.m_cParams.m_vColor = CGuiInGame::COLOR_GREEN;
            else
                m_pbHealth.m_cFill.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
            m_lblIndicate.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_RED;
        }

        if (nPoint != CSWCObject::RETICLE_POINT_UNAVAILABLE)
        {
            float fRotation = 0.0f;
            if (nPoint == CSWCObject::RETICLE_POINT_BEHIND)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                if (vPoint.m_fX < nWidth / 2)
                {
                    fRotation = 180.0f;
                    cExtent.m_nLeft = nWidth - nMarginX - nSize;
                }
                else
                    cExtent.m_nLeft = nMarginX;
                if (vPoint.m_fY < nMarginY)
                    cExtent.m_nTop = nHeight - nMarginY - nSize;
                else if (vPoint.m_fY > nHeight - nMarginY)
                    cExtent.m_nTop = nMarginY;
                else if (vPoint.m_fY < nHeight / 2)
                    cExtent.m_nTop = nHeight - (int)(vPoint.m_fY + 16.0f);
                else
                    cExtent.m_nTop = (int)(vPoint.m_fY - 16.0f);
            }
            else if (vPoint.m_fX < nMarginX)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nLeft = nMarginX;
                if (vPoint.m_fY < nMarginY)
                    cExtent.m_nTop = nMarginY;
                else if (vPoint.m_fY > nHeight - nMarginY)
                    cExtent.m_nTop = nHeight - nMarginY - nSize;
                else
                    cExtent.m_nTop = (int)(vPoint.m_fY - 16.0f);
            }
            else if (vPoint.m_fX > nWidth - nMarginX)
            {
                cReticle = cArrow;
                fRotation = 180.0f;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nLeft = nWidth - nMarginX - nSize;
                if (vPoint.m_fY < nMarginY)
                    cExtent.m_nTop = nMarginY;
                else if (vPoint.m_fY > nHeight - nMarginY)
                    cExtent.m_nTop = nHeight - nMarginY - nSize;
                else
                    cExtent.m_nTop = (int)(vPoint.m_fY - 16.0f);
            }
            else if (vPoint.m_fY < nMarginY)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nTop = nMarginY;
                cExtent.m_nLeft = (int)(vPoint.m_fX - 16.0f);
                fRotation = 270.0f;
            }
            else if (vPoint.m_fY > nHeight - nMarginY)
            {
                cReticle = cArrow;
                nSize = STICKY_RETICLE_MARGIN;
                cExtent.m_nTop = nHeight - nMarginY - nSize;
                cExtent.m_nLeft = (int)(vPoint.m_fX - 16.0f);
                fRotation = 90.0f;
            }
            else
            {
                cExtent.m_nTop = (int)(vPoint.m_fY - nSize / 2);
                cExtent.m_nLeft = (int)(vPoint.m_fX - nSize / 2);
            }
            cExtent.m_nHeight = nSize;
            cExtent.m_nWidth = nSize;
            m_lblReticle.SetExtent(cExtent);
            m_lblReticle.m_cBorder.m_cParams.m_fRotation = fRotation;
            m_lblReticle.m_cBorder.m_cParams.SetFillImage(cReticle, 0);
        }
    }
    m_lblReticle.SetVisible(nPoint != CSWCObject::RETICLE_POINT_UNAVAILABLE);
    m_lblName.SetVisible(bTarget);
    m_lblIndicate.SetVisible(bTarget);
    m_pbHealth.SetVisible(bTarget);
}

void CSWGuiMainInterface::DrawActionDescription(float fElapsed)  // Xbox 0x000D8A40
{
    CSWGuiExtent cExtent = m_cActionDescription.m_cExtent;
    int nTextHeight = m_cActionDescription.m_cText.GetIdealHeight();
    cExtent.m_nHeight = nTextHeight;
    m_cActionDescription.SetExtent(cExtent);

    cExtent = m_cActionDescriptionBackgroundExtent;
    cExtent.m_nTop = m_cActionDescriptionBackgroundExtent.GetBottom() - m_nActionDescriptionMargin - nTextHeight;
    cExtent.m_nHeight = m_cActionDescriptionBackgroundExtent.GetBottom() - cExtent.m_nTop + 1;

    AurGUIStartLayer();
    if (AurGUISetupViewport(cExtent.m_nLeft, cExtent.m_nTop, cExtent.m_nWidth,
                            cExtent.m_nHeight, CSWGuiDrawable::NO_COLOURING,
                            false, m_fAlpha))
    {
        m_cActionDescriptionBackground.Draw(fElapsed);
        m_cActionDescription.Draw(fElapsed);
        AurGUICloseViewport();
    }
    AurGUIStopLayer();

    CSWGuiExtent cSoloExtent = m_lblSolomode.m_cExtent;
    cSoloExtent.m_nTop = cExtent.m_nTop - cSoloExtent.m_nHeight;
    m_lblSolomode.SetExtent(cSoloExtent);
}

// Xbox 0x000DB960
void CSWGuiMainInterface::OnCombatXButton(int nEvent, BOOL bKeepSelection)
{
    if (m_aSelectedMenu[m_nTargetType] != 0xff)
    {
        CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pPlayer =
            pClientApp->GetSWParty()->GetPlayerCharacter();
        if (m_nTargetType == 0xff)
        {
            return;
        }
        CSWGuiInterfaceAction* pAction =
            &m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                 .element[m_nSelectedAction];
        if (pAction != NULL && pAction->m_nAction == XBOX_ACTION_CLEAR_SELECTION)
        {
            m_aSelectedPersonalActions[m_nTargetType][m_aSelectedMenu[m_nTargetType]] =
                CSWGuiInterfaceAction::INVALID_ACTION;
        }

        if (pPlayer != NULL && pAction != NULL)
        {
            if (pAction->m_bEnabled && pAction->m_pfnAction != NULL)
            {
                BOOL bEnterCombat = FALSE;
                BOOL bDoAction = TRUE;
                if (nEvent == GUIEVENT_A_BUTTON)
                {
                    if (!pClientApp->GetCombatMode() && m_nTargetType == 4)
                    {
                        bEnterCombat = TRUE;
                        if (m_aSelectedMenu[4] == CSWCCreature::PERSONAL_ACTION_USABLE_ITEMS ||
                            m_aSelectedMenu[4] == CSWCCreature::PERSONAL_ACTION_FORCE_POWERS)
                        {
                            bEnterCombat = FALSE;
                        }
                        else if (m_aSelectedMenu[4] == CSWCCreature::PERSONAL_ACTION_MINES)
                        {
                            if (pAction->m_nAction & XBOX_ITEM_ACTION_MASK)
                            {
                                CSWSItem* pItem =
                                    g_pAppManager->GetServerExoApp()
                                        ->GetItemByGameObjectID(
                                            pAction->m_nAction &
                                            ~XBOX_ITEM_ACTION_MASK);
                                if (pItem != NULL &&
                                    pItem->GetBaseItem()->m_nItemType ==
                                        CSWBaseItem::ITEM_TYPE_MINE)
                                {
                                    bEnterCombat = FALSE;
                                }
                            }
                        }
                    }
                    if (!m_bSelectingUseItemTarget)
                    {
                        pPlayer->ClearAllQueuedCombatActions();
                    }
                    if (pClientApp->GetAutoPaused())
                    {
                        pClientApp->SetAutoPaused(FALSE, 0);
                    }
                    if ((m_nTargetType == 1 &&
                         pAction->m_nAction ==
                             CSWGuiInterfaceAction::ACTION_BASH) ||
                        (m_nTargetType == 4 &&
                         pAction->m_nAction == CSWGuiInterfaceAction::ACTION_ATTACK))
                    {
                        if (m_aSelectedMenu[m_nTargetType] == 0 &&
                            m_cActionDescriptionState.m_bTargetChanged &&
                            m_nQueuedAction == pAction->m_nAction)
                        {
                            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ERROR_DEFAULT);
                            SetCombatMessage(XBOX_STRREF_ATTACK_ALREADY_QUEUED);
                            bDoAction = FALSE;
                        }
                        else
                        {
                            m_cActionDescriptionState.m_bTargetChanged = 1;
                            m_nQueuedAction = pAction->m_nAction;
                            m_cActionDescriptionState.m_bAttackJustQueued = 1;
                            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_USE);
                            m_fCombatMessageTime = -1.0f;
                            SetCombatMessage(STRREF_COMBAT_MODE_ENGAGED);
                        }
                    }
                    else
                    {
                        m_cActionDescriptionState.m_bTargetChanged = 0;
                        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_USE);
                    }
                }
                else
                {
                    if (m_nTargetType == 1 &&
                        pAction->m_nAction == CSWGuiInterfaceAction::ACTION_BASH)
                    {
                        bDoAction = FALSE;
                    }
                    if (pClientApp->GetAutoPaused())
                    {
                        pClientApp->GetInGameGui()->SetPaused(
                            TRUE, CGuiInGame::PAUSE_REASON_ACTION_SELECTED);
                    }
                }
                if (bDoAction)
                {
                    (((CSWCObject*)pAction->m_oidTarget)->*pAction->m_pfnAction)(
                        pAction->m_nAction, pPlayer);
                }
                m_aPersonalActions[m_aSelectedMenu[m_nTargetType]].Pulse();
                if (nEvent == GUIEVENT_A_BUTTON)
                {
                    if (bEnterCombat)
                    {
                        pPlayer->SetCombatMode(TRUE);
                    }
                    if (bDoAction && pPlayer->GetServerCreature() != NULL)
                    {
                        pPlayer->GetServerCreature()->ClearAllActions(FALSE);
                    }
                    if (!bKeepSelection && !m_bSelectingUseItemTarget)
                    {
                        m_aSelectedMenu[m_nTargetType] = 0xff;
                    }
                }
            }
            else
            {
                if (pAction->m_nDisabledReason !=
                    CSWGuiInterfaceAction::DISABLED_REASON_NONE)
                {
                    switch (pAction->m_nDisabledReason)
                    {
                    case CSWGuiInterfaceAction::DISABLED_REASON_FORCE_POINTS:
                        m_nActionDescription = STRREF_FORCE_DEPLETED;
                        break;
                    case CSWGuiInterfaceAction::DISABLED_REASON_FORBIDDEN_ITEM:
                        m_nActionDescription = STRREF_RESTRICTED_BY_ARMOR;
                        break;
                    case CSWGuiInterfaceAction::DISABLED_REASON_REQUIRED_ITEM:
                        m_nActionDescription = STRREF_MISSING_ITEM;
                        break;
                    case CSWGuiInterfaceAction::DISABLED_REASON_RANGE:
                        m_nActionDescription = STRREF_TARGET_TOO_CLOSE;
                        break;
                    case CSWGuiInterfaceAction::DISABLED_REASON_FULL_HEALTH:
                        m_nActionDescription = STRREF_FULL_HEALTH;
                        break;
                    case CSWGuiInterfaceAction::DISABLED_REASON_DEAD:
                        m_nActionDescription = STRREF_PC_DEAD;
                        break;
                    case CSWGuiInterfaceAction::DISABLED_REASON_HIT_POINTS:
                        m_nActionDescription = STRREF_NOT_ENOUGH_HIT_POINTS;
                        break;
                    }
                    m_fActionDescriptionTimer = 5.0f;
                }
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ERROR_DEFAULT);
            }
        }
    }
}

void CSWGuiMainInterface::OnNonCombatXButton()
{
    if (m_nTargetType == 4)
    {
        CSWCCreature* pPlayer =
            g_pAppManager->GetClientExoApp()->GetSWParty()->GetPlayerCharacter();
        pPlayer->SetCombatMode(TRUE);
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_QUEUE);
        OnCombatXButton(GUIEVENT_X_BUTTON, 0);
    }
}

// Xbox 0x000D86C0
void CSWGuiMainInterface::SelectNextUseItemTarget()
{
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    if (m_nUseItemTargetMember == pParty->GetNumCharacters() - 1)
    {
        m_nUseItemTargetMember = 0;
    }
    else
    {
        m_nUseItemTargetMember++;
    }
}

// Xbox 0x000D8700
void CSWGuiMainInterface::SelectPreviousUseItemTarget()
{
    CSWParty* pParty = g_pAppManager->GetClientExoApp()->GetSWParty();
    if (m_nUseItemTargetMember == 0)
    {
        m_nUseItemTargetMember = pParty->GetNumCharacters() - 1;
    }
    else
    {
        m_nUseItemTargetMember--;
    }
}

// Xbox 0x000D8730
void CSWGuiMainInterface::SetActionBarAlpha(float fAlpha)
{
    if (fAlpha < 0.0)
        fAlpha = 0.0f;
    m_lblSolomode.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    m_lblSolomode.m_cText.m_cParams.m_fAlpha = fAlpha;
    m_cActionDescription.m_cText.m_cParams.m_fAlpha = fAlpha;
    m_cActionDescription.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    m_cActionDescriptionBackground.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    m_cActionDescriptionBackground.m_cText.m_cParams.m_fAlpha = fAlpha;
    m_lblActiondescbg2.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    for (int nAction = 0; nAction < NUM_PERSONAL_MENUS; nAction++)
    {
        m_aPersonalActions[nAction].m_lblIcon.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_aPersonalActions[nAction].m_lblIcon.m_cText.m_cParams.m_fAlpha = fAlpha;
        m_aPersonalActions[nAction].m_lblIconB.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_aPersonalActions[nAction].m_lblIconB.m_cText.m_cParams.m_fAlpha = fAlpha;
        m_aPersonalActions[nAction].m_lbhArrow.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_aPersonalActions[nAction].m_lbhArrow.m_cHilite.m_cParams.m_fHilightAlpha = fAlpha;
        m_aPersonalActions[nAction].m_lbhBorder.m_cHilite.m_cParams.m_fHilightAlpha = fAlpha;
        m_aPersonalActions[nAction].m_lbhBorder.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    }
}

// Xbox 0x000D8950
void CSWGuiMainInterface::SetPartyBarAlpha(float fAlpha)
{
    if (fAlpha < 0.0f)
        fAlpha = 0.0f;
    for (int nCharacter = 0; nCharacter < 3; nCharacter++)
    {
        CSWGuiMainInterfaceChar& cCharacter = m_aCharacters[nCharacter];
        for (int nLabel = 0; nLabel < 6; nLabel++)
            cCharacter.m_aLabels[nLabel].m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        for (int nBar = 0; nBar < 2; nBar++)
        {
            cCharacter.m_aBars[nBar].m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
            cCharacter.m_aBars[nBar].m_cFill.m_cParams.m_fHilightAlpha = fAlpha;
        }
        cCharacter.m_cBuffLabel.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        cCharacter.m_cDebuffLabel.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    }
    for (int nLabel = 0; nLabel < 6; nLabel++)
        m_cTransitionCharacter.m_aLabels[nLabel].m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    for (int nBar = 0; nBar < 2; nBar++)
    {
        m_cTransitionCharacter.m_aBars[nBar].m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
        m_cTransitionCharacter.m_aBars[nBar].m_cFill.m_cParams.m_fHilightAlpha = fAlpha;
    }
    m_cTransitionCharacter.m_cBuffLabel.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    m_cTransitionCharacter.m_cDebuffLabel.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
    m_lblBg2.m_cBorder.m_cParams.m_fHilightAlpha = fAlpha;
}

// Xbox 0x000DCFE0
void CSWGuiMainInterface::HandleInputEvent(int nEvent, int nState)  // Xbox 0x000DCFE0
{
    if (nState != 0)
    {
        CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pPlayer =
            pClientApp->GetSWParty()->GetPlayerCharacter();
        CSWSCreature* pServerCreature =
            pPlayer != NULL ? pPlayer->GetServerCreature() : NULL;
        BOOL bDead = pServerCreature == NULL || pServerCreature->GetDead() ||
                    pServerCreature->GetDeadTemp();

        int nOldMenu;
        int nCount;
        CSWGuiInterfaceAction* pAction;
        m_fActionBarAlpha = 0.0f;
        m_fActionBarIdleElapsed = 0.0f;
        switch (nEvent)
        {
        case GUIEVENT_X_BUTTON:
            if (!bDead)
            {
                if (!pClientApp->GetCombatMode())
                {
                    if (!pClientApp->ShowTutorialWindow(TUTORIAL_OUT_OF_COMBAT_X_BUTTON, OBJECT_INVALID,
                                                        OBJECT_INVALID, 0))
                    {
                        OnNonCombatXButton();
                    }
                }
                else
                {
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_QUEUE);
                    if (!pClientApp->ShowTutorialWindow(TUTORIAL_IN_COMBAT_X_BUTTON, OBJECT_INVALID,
                                                        OBJECT_INVALID, 0))
                    {
                        OnCombatXButton(nEvent, 0);
                    }
                }
            }
            break;
        case GUIEVENT_A_BUTTON:
            if (!bDead)
            {
                OnCombatXButton(nEvent, 0);
            }
            break;
        case GUIEVENT_B_BUTTON:
            if (m_bSelectingUseItemTarget)
            {
                m_bSelectingUseItemTarget = FALSE;
            }
            if (pClientApp->GetCombatMode())
            {
                CSWCCreature* pLeader =
                    pClientApp->GetSWParty()->GetPlayerCharacter();
                if (pLeader != NULL)
                {
                    pLeader->SetCombatMode(FALSE);
                    pLeader->ClearAllActions();
                    m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                    m_fTargetUpdateDelay = -1.0f;
                    m_fActionDescriptionTimer = -1.0f;
                    m_cActionDescriptionState.m_bTargetChanged = 0;
                }
            }
            break;
        case GUIEVENT_Y_BUTTON:
            if (!bDead)
            {
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
                if (pClientApp->GetCombatMode())
                {
                    if (!pClientApp->ShowTutorialWindow(TUTORIAL_IN_COMBAT_Y_BUTTON, OBJECT_INVALID,
                                                        OBJECT_INVALID, 0))
                    {
                        OnCombatYButton();
                    }
                }
                else
                {
                    if (!pClientApp->ShowTutorialWindow(TUTORIAL_OUT_OF_COMBAT_Y_BUTTON, OBJECT_INVALID,
                                                        OBJECT_INVALID, 0))
                    {
                        pClientApp->PlayerFlourishWeapons();
                    }
                    pClientApp->GetInGameGui()->StopBarkBubble(FALSE);
                }
            }
            break;
        case GUIEVENT_DPAD_LEFT:
            if (!m_bSelectingUseItemTarget && !bDead &&
                m_aSelectedMenu[m_nTargetType] != 0xff)
            {
                pAction = &m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]][m_nSelectedAction];
                if (pAction != NULL && pAction->m_bRevertActionBar && m_bPersonalActionScrolled)
                {
                    RevertActionBarStates();
                }
                m_bPersonalActionScrolled = FALSE;
                nOldMenu = m_aSelectedMenu[m_nTargetType];
                do
                {
                    if (m_aSelectedMenu[m_nTargetType] == 0)
                    {
                        m_aSelectedMenu[m_nTargetType] = NUM_PERSONAL_MENUS - 1;
                    }
                    else
                    {
                        m_aSelectedMenu[m_nTargetType]--;
                    }
                } while (m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                                 .num == 0 &&
                         m_aSelectedMenu[m_nTargetType] != nOldMenu);
                if (nOldMenu != m_aSelectedMenu[m_nTargetType])
                {
                    m_fActionDescriptionTimer = -1.0f;
                }
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                CClientOptions* pClientOptions = pClientApp->GetClientOptions();
                if (pClientOptions->m_bAutopauseActionMenu &&
                    m_nTargetType == 4)
                {
                    pClientApp->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
                }
                m_bPersonalActionScrolled = FALSE;
            }
            break;
        case GUIEVENT_DPAD_RIGHT:
            if (!m_bSelectingUseItemTarget && !bDead &&
                m_aSelectedMenu[m_nTargetType] != 0xff)
            {
                pAction = &m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]][m_nSelectedAction];
                if (pAction != NULL && pAction->m_bRevertActionBar && m_bPersonalActionScrolled)
                {
                    RevertActionBarStates();
                }
                m_bPersonalActionScrolled = FALSE;
                nOldMenu = m_aSelectedMenu[m_nTargetType];
                do
                {
                    m_aSelectedMenu[m_nTargetType] =
                        (m_aSelectedMenu[m_nTargetType] + 1) % NUM_PERSONAL_MENUS;
                } while (m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                                 .num == 0 &&
                         m_aSelectedMenu[m_nTargetType] != nOldMenu);
                if (nOldMenu != m_aSelectedMenu[m_nTargetType])
                {
                    m_fActionDescriptionTimer = -1.0f;
                }
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
                if (pClientApp->GetClientOptions()->m_bAutopauseActionMenu &&
                    m_nTargetType == 4)
                {
                    pClientApp->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
                }
                m_bPersonalActionScrolled = FALSE;
            }
            break;
        case GUIEVENT_DPAD_UP:
            if (m_bSelectingUseItemTarget)
            {
                SelectNextUseItemTarget();
                break;
            }
            m_bPersonalActionScrolled = TRUE;
            if (!bDead && m_aSelectedMenu[m_nTargetType] != 0xff &&
                m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]].num > 1)
            {
                m_nSelectedAction++;
                if (m_nSelectedAction >=
                    m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]].num)
                {
                    m_nSelectedAction = 0;
                }
                m_aSelectedPersonalActions[m_nTargetType]
                                          [m_aSelectedMenu[m_nTargetType]] =
                    m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                        .element[m_nSelectedAction].m_nAction;
                m_aPersonalActions[m_aSelectedMenu[m_nTargetType]].SetIcon(
                    m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                        .element[m_nSelectedAction].m_resIcon,
                    m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                        .element[m_nSelectedAction].m_bEnabled,
                    m_bActionBarHidden, 2);
                m_fActionDescriptionTimer = -1.0f;
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_SCROLL);
                if (pClientApp->GetClientOptions()->m_bPauseVertMenu &&
                    m_nTargetType == 4)
                {
                    pClientApp->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
                }
                pClientApp->ShowTutorialWindow(TUTORIAL_USE_VERTICAL_MENU, OBJECT_INVALID,
                                               OBJECT_INVALID, 0);
            }
            break;
        case GUIEVENT_DPAD_DOWN:
            if (m_bSelectingUseItemTarget)
            {
                SelectPreviousUseItemTarget();
                break;
            }
            m_bPersonalActionScrolled = TRUE;
            if (!bDead && m_aSelectedMenu[m_nTargetType] != 0xff &&
                (nCount = m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                              .num) > 1)
            {
                if (m_nSelectedAction == 0)
                {
                    m_nSelectedAction = nCount - 1;
                }
                else
                {
                    m_nSelectedAction--;
                }
                m_aSelectedPersonalActions[m_nTargetType]
                                          [m_aSelectedMenu[m_nTargetType]] =
                    m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                        .element[m_nSelectedAction].m_nAction;
                m_aPersonalActions[m_aSelectedMenu[m_nTargetType]].SetIcon(
                    m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                        .element[m_nSelectedAction].m_resIcon,
                    m_aPersonalActionLists[m_aSelectedMenu[m_nTargetType]]
                        .element[m_nSelectedAction].m_bEnabled,
                    m_bActionBarHidden, 1);
                m_fActionDescriptionTimer = -1.0f;
                m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ACTION_MENU_SCROLL);
                if (pClientApp->GetClientOptions()->m_bPauseVertMenu &&
                    m_nTargetType == 4)
                {
                    pClientApp->SetAutoPaused(TRUE, CClientExoApp::AUTOPAUSE_ACTION_MENU_USED);
                }
                pClientApp->ShowTutorialWindow(TUTORIAL_USE_VERTICAL_MENU, OBJECT_INVALID,
                                               OBJECT_INVALID, 0);
            }
            break;
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
