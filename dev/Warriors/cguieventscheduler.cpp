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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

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

// Dead code: not in the PC executable
void CGuiEventScheduler::AddEventAnimateImage(float fDelay, float fStepTime, unsigned long nLoops,
                                              CExoString sBaseName, CExoString sLastImage)
{
    float fTime = fDelay;
    CExoString sFrame = sBaseName + CExoString(5);
    int nFrames = 5;
    while (g_pExoResMan->Exists(CResRef(sFrame.CStr()), RESTYPE_TGA) ||
           g_pExoResMan->Exists(CResRef(sFrame.CStr()), RESTYPE_TXB))
    {
        nFrames += 5;
        sFrame = sBaseName + CExoString(nFrames);
    }
    nFrames--;
    while (!g_pExoResMan->Exists(CResRef(sFrame.CStr()), RESTYPE_TGA) &&
           !g_pExoResMan->Exists(CResRef(sFrame.CStr()), RESTYPE_TXB))
    {
        nFrames--;
        sFrame = sBaseName + CExoString(nFrames);
    }
    nFrames++;

    int nSteps = nLoops * nFrames;
    int nFrame = 0;
    fTime += m_fTime;
    for (int i = 0; i < nSteps; i++)
    {
        CGuiEventScheduleAnimateImage* pImage = new CGuiEventScheduleAnimateImage;
        pImage->m_fTime = fTime;
        pImage->m_sImage = sBaseName + CExoString(nFrame);
        m_lAnimateEvents.Add(pImage);
        nFrame = (nFrame + 1) % nFrames;
        fTime += fStepTime;
    }

    CGuiEventScheduleAnimateImage* pImage = new CGuiEventScheduleAnimateImage;
    pImage->m_fTime = fTime;
    pImage->m_sImage = sLastImage;
    m_lAnimateEvents.Add(pImage);
}

// Dead code: not in the PC executable
void CGuiEventScheduler::AddEventAnimateImage(float fDelay, float fDuration, float fStepTime,
                                              CExoString sBaseName, CExoString sLastImage)
{
    float fTime = m_fTime + fDelay;
    int nSteps = (int)(fDuration / fStepTime);
    for (int i = 0; i < nSteps; i++)
    {
        CGuiEventScheduleAnimateImage* pImage = new CGuiEventScheduleAnimateImage;
        pImage->m_fTime = fTime;
        pImage->m_sImage = sBaseName;
        pImage->m_nFrame = i;
        m_lAnimateEvents.Add(pImage);
        fTime += fStepTime;
    }

    if (sLastImage.GetLength() <= 0)
    {
        sLastImage = CExoString(sBaseName);
    }
    CGuiEventScheduleAnimateImage* pImage = new CGuiEventScheduleAnimateImage;
    pImage->m_fTime = fTime;
    pImage->m_sImage = sLastImage;
    pImage->m_nFrame = 0;
    m_lAnimateEvents.Add(pImage);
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

// Dead code: not in the PC executable
void CGuiEventScheduler::AddEventRotate(float fFrom, float fTo, float fStep, float fDuration,
                                        float fDelay, GuiEventType nType)
{
    if (nType == GUI_EVENT_TYPE_REPLACE)
    {
        CleanLists(GUI_EVENT_LIST_ROTATE, GUI_EVENT_TIME_FOREVER);
    }

    float fNow = m_fTime;
    float fTime = fNow + fDelay;
    float fEnd = fTime + fDuration;
    float fDelta = fTo - fFrom;
    if (fDelta != 0.0f && fEnd > fNow)
    {
        if ((fDelta < 0.0f && fStep > 0.0f) || (fDelta > 0.0f && fStep < 0.0f))
        {
            fStep *= -1.0f;
        }
        float fRotation = fFrom;
        float fStepTime = (fEnd - fTime) / (unsigned int)(fDelta / fStep);
        while (fTime < fEnd)
        {
            CGuiEventScheduleRotateImage* pRotate = new CGuiEventScheduleRotateImage;
            pRotate->m_fRotation = fRotation;
            pRotate->m_fTime = fTime;
            m_lRotateEvents.Add(pRotate);
            fRotation += fStep;
            fTime += fStepTime;
        }
    }

    CGuiEventScheduleRotateImage* pRotate = new CGuiEventScheduleRotateImage;
    pRotate->m_fRotation = fTo;
    pRotate->m_fTime = fEnd;
    m_lRotateEvents.Add(pRotate);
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

    int nNumMoves = m_lMoveEvents.num;
    m_fTime += fElapsed;
    float fTime = m_fTime;
    int i;
    for (i = 0; i < nNumMoves; i++)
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
            g_pExoSound->Play2DOneShotCue(m_lSoundEvents[i]->m_sSound, SOUND_CUE_DEFAULT_FLAGS);
        }
    }

    if (m_lAnimateEvents.num > 0 || m_lFadeEvents.num > 0)
    {
        CGuiControl* pControl = pObject->AsCGuiControl();
        if (pControl)
        {
            if (pControl->AsButton())
            {
                UpdateAnimations(pControl->AsButton()->GetBorder(), fTime);
                UpdateAlpha(pControl->AsButton()->GetBorder(), fTime);
                UpdateRotate(pControl->AsButton()->GetBorder(), fTime);
                if (pControl->AsButton()->GetBorder()->m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bVisible = FALSE;
                }
                else
                {
                    pControl->m_bVisible = TRUE;
                }
                UpdateAnimations(pControl->AsButton()->GetText(), fTime);
                UpdateAlpha(pControl->AsButton()->GetText(), fTime);
                UpdateRotate(pControl->AsButton()->GetText(), fTime);
            }
            else if (pControl->AsLabel())
            {
                UpdateAnimations(pControl->AsLabel()->GetBorder(), fTime);
                UpdateAlpha(pControl->AsLabel()->GetBorder(), fTime);
                UpdateRotate(pControl->AsLabel()->GetBorder(), fTime);
                if (pControl->AsLabel()->GetBorder()->m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bVisible = FALSE;
                }
                else
                {
                    pControl->m_bVisible = TRUE;
                }
                UpdateAnimations(pControl->AsLabel()->GetText(), fTime);
                UpdateAlpha(pControl->AsLabel()->GetText(), fTime);
                UpdateRotate(pControl->AsLabel()->GetText(), fTime);
            }
            else if (pControl->AsSlider())
            {
                UpdateAnimations(pControl->AsSlider()->GetBorder(), fTime);
                UpdateAlpha(pControl->AsSlider()->GetBorder(), fTime);
                UpdateRotate(pControl->AsSlider()->GetBorder(), fTime);
                if (pControl->AsSlider()->GetBorder()->m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bVisible = FALSE;
                }
                else
                {
                    pControl->m_bVisible = TRUE;
                }
            }
            else if (pControl->AsProgressBar())
            {
                UpdateAnimations(pControl->AsProgressBar()->GetBorder(), fTime);
                UpdateAlpha(pControl->AsProgressBar()->GetBorder(), fTime);
                UpdateRotate(pControl->AsProgressBar()->GetBorder(), fTime);
                if (pControl->AsProgressBar()->GetBorder()->m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bVisible = FALSE;
                }
                else
                {
                    pControl->m_bVisible = TRUE;
                }
                UpdateAnimations(pControl->AsProgressBar()->GetFill(), fTime);
                UpdateAlpha(pControl->AsProgressBar()->GetFill(), fTime);
                UpdateRotate(pControl->AsProgressBar()->GetFill(), fTime);
            }
            else if (pControl->AsScrollBar())
            {
                UpdateAnimations(pControl->AsScrollBar()->GetBorder(), fTime);
                UpdateAlpha(pControl->AsScrollBar()->GetBorder(), fTime);
                UpdateRotate(pControl->AsScrollBar()->GetBorder(), fTime);
                if (pControl->AsScrollBar()->GetBorder()->m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bVisible = FALSE;
                }
                else
                {
                    pControl->m_bVisible = TRUE;
                }
            }
            else if (pControl->AsListBox())
            {
                UpdateAnimations(pControl->AsListBox()->GetBorder(), fTime);
                UpdateAlpha(pControl->AsListBox()->GetBorder(), fTime);
                UpdateRotate(pControl->AsListBox()->GetBorder(), fTime);
                if (pControl->AsListBox()->GetBorder()->m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bVisible = FALSE;
                }
                else
                {
                    pControl->m_bVisible = TRUE;
                }
                int nNumItems = pControl->AsListBox()->m_lItems.num;
                int nSelected = pControl->AsListBox()->GetSelectedItem();
                for (int nItem = 0; nItem < nNumItems; nItem++)
                {
                    CGuiControl* pItem = pControl->AsListBox()->GetControl(nItem);
                    if (pItem->AsButton())
                    {
                        UpdateAnimations(pItem->AsButton()->GetBorder(), fTime);
                        UpdateAlpha(pItem->AsButton()->GetBorder(), fTime);
                        UpdateRotate(pItem->AsButton()->GetBorder(), fTime);
                        UpdateAnimations(pItem->AsButton()->GetText(), fTime);
                        UpdateAlpha(pItem->AsButton()->GetText(), fTime);
                        UpdateRotate(pItem->AsButton()->GetText(), fTime);
                    }
                    else if (pItem->AsLabel())
                    {
                        UpdateAnimations(pItem->AsLabel()->GetBorder(), fTime);
                        UpdateAlpha(pItem->AsLabel()->GetBorder(), fTime);
                        UpdateRotate(pItem->AsLabel()->GetBorder(), fTime);
                        UpdateAnimations(pItem->AsLabel()->GetText(), fTime);
                        UpdateAlpha(pItem->AsLabel()->GetText(), fTime);
                        UpdateRotate(pItem->AsLabel()->GetText(), fTime);
                        if (nItem == nSelected && pItem->AsLabelHilight())
                        {
                            UpdateAnimations(pItem->AsLabelHilight()->GetHilite(), fTime);
                            UpdateAlpha(pItem->AsLabelHilight()->GetHilite(), fTime);
                            UpdateRotate(pItem->AsLabelHilight()->GetHilite(), fTime);
                            UpdateAnimations(pItem->AsLabelHilight()->GetHilite(), fTime);
                            UpdateAlpha(pItem->AsLabelHilight()->GetHilite(), fTime);
                            UpdateRotate(pItem->AsLabelHilight()->GetHilite(), fTime);
                        }
                    }
                }
            }
            else if (pControl->AsTreeView())
            {
                UpdateAnimations(pControl->AsTreeView()->GetBorder(), fTime);
                UpdateAlpha(pControl->AsTreeView()->GetBorder(), fTime);
                UpdateRotate(pControl->AsTreeView()->GetBorder(), fTime);
                if (pControl->AsTreeView()->GetBorder()->m_cParams.m_fHilightAlpha <= 0.0f)
                {
                    pControl->m_bVisible = FALSE;
                }
                else
                {
                    pControl->m_bVisible = TRUE;
                }
            }
        }
    }
    CleanLists(GUI_EVENT_LIST_ALL, fTime);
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

//
//
//
//
//
//
//
//
//
//
//
//
//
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

//
//
//
//
//
//
//
//
//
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
