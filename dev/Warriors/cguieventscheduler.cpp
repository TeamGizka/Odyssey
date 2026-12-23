///////////////////////////////////////////////////////////////////////////////
//  cguieventscheduler.cpp
//
//  Timed changes of an interface object. Each event is a list of steps, each
//  step with the time it is due at; the update applies the steps that are due
//  and cleans them out.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdlib.h>
#include "exobase.h"
#include "../Aurora/aurora.h"
#include "../exosound/exosound.h"
#include "cguieventscheduler.h"
#include "cguidrawable.h"
#include "cguicontrol.h"
#include "cgui.h"

struct CGuiEventScheduleMoveData
{
    CGuiEventScheduleMoveData()
        : m_fTime(0.0f)
    {
    }

    float m_fTime;
    CGuiExtent m_cExtent;
};

struct CGuiEventScheduleAnimateImage
{
    float m_fTime;
    CExoString m_sImage;
    int m_nFrame;
};

struct CGuiEventScheduleAlphaData
{
    float m_fTime;
    float m_fAlpha;
};

struct CGuiEventScheduleRotateImage
{
    float m_fTime;
    float m_fRotation;
};

struct CGuiEventScheduleSound
{
    CGuiEventScheduleSound()
        : m_fTime(0.0f)
    {
    }

    float m_fTime;
    CExoString m_sSound;
};

// PC 0x00529FA0
CGuiEventScheduler::CGuiEventScheduler()
{
    m_fTime = 0.0f;
}

// PC 0x0052AAB0
CGuiEventScheduler::~CGuiEventScheduler()
{
    CleanLists(GUI_EVENT_LIST_ALL, GUI_EVENT_TIME_FOREVER);
}

// PC 0x0052A000
void CGuiEventScheduler::CleanLists(unsigned short nLists, float fTime)
{
    int i;
    if (nLists & GUI_EVENT_LIST_MOVE)
    {
        for (i = 0; i < m_lMoveEvents.num; i++)
        {
            if (m_lMoveEvents[i]->m_fTime <= fTime)
            {
                delete m_lMoveEvents[i];
                m_lMoveEvents.DelIndex(i--);
            }
        }
    }
    if (nLists & GUI_EVENT_LIST_FADE)
    {
        for (i = 0; i < m_lFadeEvents.num; i++)
        {
            if (m_lFadeEvents[i]->m_fTime <= fTime)
            {
                delete m_lFadeEvents[i];
                m_lFadeEvents.DelIndex(i--);
            }
        }
    }
    if (nLists & GUI_EVENT_LIST_ANIMATE)
    {
        for (i = 0; i < m_lAnimateEvents.num; i++)
        {
            if (m_lAnimateEvents[i]->m_fTime <= fTime)
            {
                delete m_lAnimateEvents[i];
                m_lAnimateEvents.DelIndex(i--);
            }
        }
    }
    if (nLists & GUI_EVENT_LIST_ROTATE)
    {
        for (i = 0; i < m_lRotateEvents.num; i++)
        {
            if (m_lRotateEvents[i]->m_fTime <= fTime)
            {
                delete m_lRotateEvents[i];
                m_lRotateEvents.DelIndex(i--);
            }
        }
    }
    if (nLists & GUI_EVENT_LIST_SOUND)
    {
        for (i = 0; i < m_lSoundEvents.num; i++)
        {
            if (m_lSoundEvents[i]->m_fTime <= fTime)
            {
                delete m_lSoundEvents[i];
                m_lSoundEvents.DelIndex(i--);
            }
        }
    }
}

// PC 0x0052A300
void CGuiEventScheduler::AddEventMove(const CGuiExtent& cFrom, const CGuiExtent& cTo,
                                      float fDuration, float fDelay, GuiEventType nType)
{
    if (nType == GUI_EVENT_TYPE_REPLACE)
    {
        CleanLists(GUI_EVENT_LIST_MOVE, GUI_EVENT_TIME_FOREVER);
    }
    else if (nType == GUI_EVENT_TYPE_REPLACE_LATER)
    {
        CleanLists(GUI_EVENT_LIST_MOVE, fDelay + m_fTime);
    }

    float fStart = fDelay + m_fTime;
    float fEnd = fStart + fDuration;
    if (fEnd > fStart)
    {
        CGuiExtent cStart;
        if (m_lMoveEvents.num > 0)
        {
            cStart = m_lMoveEvents[m_lMoveEvents.num - 1]->m_cExtent;
        }
        else
        {
            cStart = cFrom;
        }
        int nDeltaLeft = cTo.m_nLeft - cStart.m_nLeft;
        int nDeltaTop = cTo.m_nTop - cStart.m_nTop;
        int nDeltaWidth = cTo.m_nWidth - cStart.m_nWidth;
        int nDeltaHeight = cTo.m_nHeight - cStart.m_nHeight;
        int nSteps = abs(nDeltaLeft);
        if (nSteps < abs(nDeltaTop))
        {
            nSteps = abs(nDeltaTop);
        }
        if (nSteps < abs(nDeltaWidth))
        {
            nSteps = abs(nDeltaWidth);
        }
        if (nSteps < abs(nDeltaHeight))
        {
            nSteps = abs(nDeltaHeight);
        }
        if (nSteps > 0)
        {
            float fStepTime = (float)fabs(fDuration / nSteps);
            float fStepLeft = nDeltaLeft / (float)nSteps;
            float fStepTop = nDeltaTop / (float)nSteps;
            float fStepWidth = nDeltaWidth / (float)nSteps;
            float fStepHeight = nDeltaHeight / (float)nSteps;
            int nStep = 1;

            for (float fTime = fStart; fTime < fEnd; fTime += fStepTime, nStep++)
            {
                CGuiEventScheduleMoveData* pMove = new CGuiEventScheduleMoveData;
                pMove->m_cExtent.m_nLeft = cStart.m_nLeft + (int)(fStepLeft * nStep);
                pMove->m_cExtent.m_nTop = cStart.m_nTop + (int)(fStepTop * nStep);
                pMove->m_cExtent.m_nWidth = cStart.m_nWidth + (int)(fStepWidth * nStep);
                pMove->m_cExtent.m_nHeight = cStart.m_nHeight + (int)(fStepHeight * nStep);
                pMove->m_fTime = fTime;
                m_lMoveEvents.Add(pMove);
            }
        }
    }

    CGuiEventScheduleMoveData* pMove = new CGuiEventScheduleMoveData;
    if (pMove)
    {
        pMove->m_cExtent = cTo;
        pMove->m_fTime = fEnd;
        m_lMoveEvents.Add(pMove);
    }
}

// PC 0x0052A640
void CGuiEventScheduler::AddEventFade(float fFrom, float fTo, float fStep, float fDuration,
                                      float fDelay, GuiEventType nType)
{
    if (nType == GUI_EVENT_TYPE_REPLACE)
    {
        CleanLists(GUI_EVENT_LIST_FADE, GUI_EVENT_TIME_FOREVER);
    }

    float fNow = m_fTime;
    float fEnd = fNow + fDuration + fDelay;
    float fDelta = fTo - fFrom;
    if (fEnd > fNow && fDelta != 0.0f && fStep > 0.0f)
    {
        if (fDelta < 0.0f)
        {
            fStep *= -1.0f;
        }
        float fAlpha = fFrom;
        float fTime = fNow + fDelay;
        float fStepTime = (fEnd - fTime) / (unsigned int)(fDelta / fStep);
        while (fTime < fEnd)
        {
            CGuiEventScheduleAlphaData* pFade = new CGuiEventScheduleAlphaData;
            pFade->m_fAlpha = fAlpha;
            pFade->m_fTime = fTime;
            m_lFadeEvents.Add(pFade);
            fAlpha += fStep;
            fTime += fStepTime;
        }
    }

    CGuiEventScheduleAlphaData* pFade = new CGuiEventScheduleAlphaData;
    pFade->m_fAlpha = fTo;
    pFade->m_fTime = fEnd;
    m_lFadeEvents.Add(pFade);
}

// PC 0x0052A7C0
void CGuiEventScheduler::AddEventSound(const CExoString& sSound, float fDelay,
                                       GuiEventType nType)
{
    if (nType == GUI_EVENT_TYPE_REPLACE)
    {
        CleanLists(GUI_EVENT_LIST_SOUND, GUI_EVENT_TIME_FOREVER);
    }

    if (!sSound.IsEmpty())
    {
        float fCurrentTime = m_fTime;
        float fTime = fCurrentTime + fDelay;
        CGuiEventScheduleSound* pSound = new CGuiEventScheduleSound;
        pSound->m_sSound = sSound;
        pSound->m_fTime = fTime;
        m_lSoundEvents.Add(pSound);
    }
}
// PC 0x00529E30
int CGuiEventScheduler::GetNumPendingEvents()
{
    return m_lMoveEvents.num + m_lAnimateEvents.num + m_lFadeEvents.num + m_lRotateEvents.num;
}

// PC 0x0052AB70
void CGuiEventScheduler::Update(CGuiObject* pObject, float fElapsed)
{
    if (pObject == NULL)
    {
        return;
    }
    if (m_lMoveEvents.num == 0 && m_lAnimateEvents.num == 0 && m_lFadeEvents.num == 0 &&
        m_lSoundEvents.num == 0)
    {
        m_fTime = 0.0f;
        return;
    }

    m_fTime += fElapsed;
    float fTime = m_fTime;
    int i;
    for (i = 0; i < m_lMoveEvents.num; i++)
    {
        if (!(m_lMoveEvents[i]->m_fTime <= fTime))
        {
            break;
        }
        pObject->SetExtent(m_lMoveEvents[i]->m_cExtent);
    }

    int nNumSounds = m_lSoundEvents.num;
    for (i = 0; i < nNumSounds; i++)
    {
        if (m_lSoundEvents[i]->m_fTime <= fTime)
        {
            g_pExoSound->Play2DOneShotCue(m_lSoundEvents[i]->m_sSound, 0xFFFFFFFF);
        }
    }

    if (m_lAnimateEvents.num > 0 || m_lFadeEvents.num > 0)
    {
        CGuiControl* pControl = pObject->AsCGuiControl();
        if (pControl)
        {
            if (pControl->AsButton())
            {
                UpdateAnimations(&pControl->AsButton()->m_cBorder, fTime);
                UpdateAlpha(&pControl->AsButton()->m_cBorder, fTime);
                UpdateRotate(&pControl->AsButton()->m_cBorder, fTime);
                if (pControl->AsButton()->m_cBorder.m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bEnabled = FALSE;
                }
                else
                {
                    pControl->m_bEnabled = TRUE;
                }
                UpdateAnimations(&pControl->AsButton()->m_cText, fTime);
                UpdateAlpha(&pControl->AsButton()->m_cText, fTime);
                UpdateRotate(&pControl->AsButton()->m_cText, fTime);
            }
            else if (pControl->AsLabel())
            {
                UpdateAnimations(&pControl->AsLabel()->m_cBorder, fTime);
                UpdateAlpha(&pControl->AsLabel()->m_cBorder, fTime);
                UpdateRotate(&pControl->AsLabel()->m_cBorder, fTime);
                if (pControl->AsLabel()->m_cBorder.m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bEnabled = FALSE;
                }
                else
                {
                    pControl->m_bEnabled = TRUE;
                }
                UpdateAnimations(&pControl->AsLabel()->m_cText, fTime);
                UpdateAlpha(&pControl->AsLabel()->m_cText, fTime);
                UpdateRotate(&pControl->AsLabel()->m_cText, fTime);
            }
            else if (pControl->AsSlider())
            {
                CGuiSlider* pSlider = pControl->AsSlider();
                UpdateAnimations(&pSlider->m_cBorder, fTime);
                UpdateAlpha(&pControl->AsSlider()->m_cBorder, fTime);
                UpdateRotate(&pControl->AsSlider()->m_cBorder, fTime);
                if (pControl->AsSlider()->m_cBorder.m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bEnabled = FALSE;
                }
                else
                {
                    pControl->m_bEnabled = TRUE;
                }
            }
            else if (pControl->AsProgressBar())
            {
                CGuiProgressBar* pProgressBar = pControl->AsProgressBar();
                UpdateAnimations(&pProgressBar->m_cBorder, fTime);
                UpdateAlpha(&pControl->AsProgressBar()->m_cBorder, fTime);
                UpdateRotate(&pControl->AsProgressBar()->m_cBorder, fTime);
                if (pControl->AsProgressBar()->m_cBorder.m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bEnabled = FALSE;
                }
                else
                {
                    pControl->m_bEnabled = TRUE;
                }
                UpdateAnimations(&pControl->AsProgressBar()->m_cFill, fTime);
                UpdateAlpha(&pControl->AsProgressBar()->m_cFill, fTime);
                UpdateRotate(&pControl->AsProgressBar()->m_cFill, fTime);
            }
            else if (pControl->AsScrollBar())
            {
                CGuiScrollBar* pScrollBar = pControl->AsScrollBar();
                UpdateAnimations(&pScrollBar->m_cBorder, fTime);
                UpdateAlpha(&pControl->AsScrollBar()->m_cBorder, fTime);
                UpdateRotate(&pControl->AsScrollBar()->m_cBorder, fTime);
                if (pControl->AsScrollBar()->m_cBorder.m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bEnabled = FALSE;
                }
                else
                {
                    pControl->m_bEnabled = TRUE;
                }
            }
            else if (pControl->AsListBox())
            {
                CGuiListBox* pListBox = pControl->AsListBox();
                UpdateAnimations(&pListBox->m_cBorder, fTime);
                UpdateAlpha(&pControl->AsListBox()->m_cBorder, fTime);
                UpdateRotate(&pControl->AsListBox()->m_cBorder, fTime);
                if (pControl->AsListBox()->m_cBorder.m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bEnabled = FALSE;
                }
                else
                {
                    pControl->m_bEnabled = TRUE;
                }
                int nNumItems = pControl->AsListBox()->m_lItems.num;
                int nSelected = pControl->AsListBox()->m_nSelectedItem;
                for (int nItem = 0; nItem < nNumItems; nItem++)
                {
                    CGuiControl* pItem = pControl->AsListBox()->GetControl(nItem);
                    if (pItem->AsButton())
                    {
                        CGuiButton* pButton = pItem->AsButton();
                        UpdateAnimations(&pButton->m_cBorder, fTime);
                        UpdateAlpha(&pItem->AsButton()->m_cBorder, fTime);
                        UpdateRotate(&pItem->AsButton()->m_cBorder, fTime);
                        UpdateAnimations(&pItem->AsButton()->m_cText, fTime);
                        UpdateAlpha(&pItem->AsButton()->m_cText, fTime);
                        UpdateRotate(&pItem->AsButton()->m_cText, fTime);
                    }
                    else if (pItem->AsLabel())
                    {
                        CGuiLabel* pLabel = pItem->AsLabel();
                        UpdateAnimations(&pLabel->m_cBorder, fTime);
                        UpdateAlpha(&pItem->AsLabel()->m_cBorder, fTime);
                        UpdateRotate(&pItem->AsLabel()->m_cBorder, fTime);
                        UpdateAnimations(&pItem->AsLabel()->m_cText, fTime);
                        UpdateAlpha(&pItem->AsLabel()->m_cText, fTime);
                        UpdateRotate(&pItem->AsLabel()->m_cText, fTime);
                        if (nItem == nSelected && pItem->AsLabelHilight())
                        {
                            CGuiLabelHilight* pLabelHilight = pItem->AsLabelHilight();
                            UpdateAnimations(&pLabelHilight->m_cHilite, fTime);
                            UpdateAlpha(&pItem->AsLabelHilight()->m_cHilite, fTime);
                            UpdateRotate(&pItem->AsLabelHilight()->m_cHilite, fTime);
                            UpdateAnimations(&pItem->AsLabelHilight()->m_cHilite, fTime);
                            UpdateAlpha(&pItem->AsLabelHilight()->m_cHilite, fTime);
                            UpdateRotate(&pItem->AsLabelHilight()->m_cHilite, fTime);
                        }
                    }
                }
            }
            else if (pControl->AsTreeView())
            {
                CGuiTreeView* pTreeView = pControl->AsTreeView();
                UpdateAnimations(&pTreeView->m_cBorder, fTime);
                UpdateAlpha(&pControl->AsTreeView()->m_cBorder, fTime);
                UpdateRotate(&pControl->AsTreeView()->m_cBorder, fTime);
                if (pControl->AsTreeView()->m_cBorder.m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bEnabled = FALSE;
                }
                else
                {
                    pControl->m_bEnabled = TRUE;
                }
            }
        }
    }
    CleanLists(GUI_EVENT_LIST_ALL, fTime);
}
///
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0052AA00
void CGuiEventScheduler::UpdateAnimations(CGuiDrawable* pDrawable, float fTime)
{
    if (pDrawable)
    {
        int nNumAnimations = m_lAnimateEvents.num;
        for (int i = 0; i < nNumAnimations; i++)
        {
            CGuiEventScheduleAnimateImage* pAnimate = m_lAnimateEvents[i];
            EXOASSERT(pAnimate);
            if (pAnimate->m_fTime <= fTime)
            {
                AurTextureSetFrame(pAnimate->m_sImage.CStr(), pAnimate->m_nFrame, 0);
            }
        }
        AurMakeCurrent();
        CleanLists(GUI_EVENT_LIST_ANIMATE, fTime);
    }
}

///
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00529E40
void CGuiEventScheduler::UpdateAlpha(CGuiDrawable* pDrawable, float fTime)
{
    if (pDrawable)
    {
        int nNumFades = m_lFadeEvents.num;
        for (int i = 0; i < nNumFades; i++)
        {
            CGuiEventScheduleAlphaData* pFade = m_lFadeEvents[i];
            EXOASSERT(pFade);
            if (!(pFade->m_fTime <= fTime))
            {
                break;
            }
            if (pDrawable->AsCGuiBorder())
            {
                pDrawable->AsCGuiBorder()->m_cParams.m_fHilightAlpha = pFade->m_fAlpha;
            }
            else if (pDrawable->AsCGuiText())
            {
                pDrawable->AsCGuiText()->m_cParams.m_fAlpha = pFade->m_fAlpha;
            }
        }
    }
}

///
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00529F00
void CGuiEventScheduler::UpdateRotate(CGuiDrawable* pDrawable, float fTime)
{
    if (pDrawable)
    {
        int nNumRotations = m_lRotateEvents.num;
        for (int i = 0; i < nNumRotations; i++)
        {
            CGuiEventScheduleRotateImage* pRotate = m_lRotateEvents[i];
            EXOASSERT(pRotate);
            if (!(pRotate->m_fTime <= fTime))
            {
                break;
            }
            if (pDrawable->AsCGuiBorder())
            {
                CGuiBorder* pBorder = pDrawable->AsCGuiBorder();
                pBorder->m_cParams.m_fRotation = pRotate->m_fRotation;
            }
        }
    }
}

// PC 0x0052B2A0
void CGuiEventScheduler::Update(CGuiDrawable* pDrawable, float fElapsed)
{
    if (pDrawable)
    {
        if (m_lMoveEvents.num || m_lAnimateEvents.num || m_lFadeEvents.num || m_lSoundEvents.num)
        {
            m_fTime += fElapsed;
            float fTime = m_fTime;
            int nNumMoves = m_lMoveEvents.num;
            for (int i = 0; i < nNumMoves; i++)
            {
                if (!(m_lMoveEvents[i]->m_fTime <= fTime))
                {
                    break;
                }
                pDrawable->SetExtent(m_lMoveEvents[i]->m_cExtent);
            }
            UpdateAnimations(pDrawable, fTime);
            UpdateAlpha(pDrawable, fTime);
            UpdateRotate(pDrawable, fTime);
            CleanLists(GUI_EVENT_LIST_ALL, fTime);
        }
        else
        {
            m_fTime = 0.0f;
        }
    }
}

// PC 0x0052A880
void CGuiEventScheduler::Update(CGuiPanel* pPanel, float fElapsed)
{
    if (pPanel)
    {
        if (m_lMoveEvents.num || m_lAnimateEvents.num || m_lFadeEvents.num || m_lSoundEvents.num)
        {
            m_fTime += fElapsed;
            float fTime = m_fTime;
            int nNumMoves = m_lMoveEvents.num;
            int i;
            for (i = 0; i < nNumMoves; i++)
            {
                if (!(m_lMoveEvents[i]->m_fTime <= fTime))
                {
                    break;
                }
                pPanel->SetExtent(m_lMoveEvents[i]->m_cExtent);
            }
            int nNumFades = m_lFadeEvents.num;
            for (i = 0; i < nNumFades; i++)
            {
                if (!(m_lFadeEvents[i]->m_fTime <= fTime))
                {
                    break;
                }
                pPanel->SetAlpha(m_lFadeEvents[i]->m_fAlpha);
            }
            CleanLists(GUI_EVENT_LIST_ALL, fTime);
        }
        else
        {
            m_fTime = 0.0f;
        }
    }
}
