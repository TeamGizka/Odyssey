///////////////////////////////////////////////////////////////////////////////
//  cgui.cpp
//
//  The interface manager, the panels it keeps and the mouse.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "cgui.h"
#include "resgff.h"
#include "exo2da.h"
#include "cinputtypemanager.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurgui.h"

CExoString* g_psDebugHitNames;
int g_nDebugHitNames;
int g_nMaxDebugHitNames;
int CGuiGameDrawBlock::m_nRequests;

// PC 0x0051B610
int CGuiExtent::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    CResStruct cExtent;
    int bSuccess;
    int nResult;

    nResult = pGFF->GetStructFromStruct(&cExtent, &cStruct, "EXTENT");
    if (nResult != 0)
    {
        m_nLeft = pGFF->ReadFieldINT(&cExtent, "LEFT", bSuccess, 0);
        m_nTop = pGFF->ReadFieldINT(&cExtent, "TOP", bSuccess, 0);
        m_nWidth = pGFF->ReadFieldINT(&cExtent, "WIDTH", bSuccess, 0);
        nResult = m_nHeight =
            pGFF->ReadFieldINT(&cExtent, "HEIGHT", bSuccess, 0);
    }
    return nResult;
}
// PC 0x0051B6B0
CGuiExtent CGuiExtent::Intersection(const CGuiExtent& extentFirst,
                                    const CGuiExtent& extentSecond)
{
    CGuiExtent extentResult;

    extentResult.m_nLeft = (extentFirst.m_nLeft > extentSecond.m_nLeft)
                               ? extentFirst.m_nLeft
                               : extentSecond.m_nLeft;
    extentResult.m_nTop = (extentFirst.m_nTop > extentSecond.m_nTop)
                              ? extentFirst.m_nTop
                              : extentSecond.m_nTop;
    extentResult.m_nWidth =
        ((extentFirst.m_nLeft + extentFirst.m_nWidth <
          extentSecond.m_nLeft + extentSecond.m_nWidth)
             ? extentFirst.m_nLeft + extentFirst.m_nWidth
             : extentSecond.m_nLeft + extentSecond.m_nWidth) -
        extentResult.m_nLeft;
    extentResult.m_nHeight =
        ((extentFirst.m_nTop + extentFirst.m_nHeight <
          extentSecond.m_nTop + extentSecond.m_nHeight)
             ? extentFirst.m_nTop + extentFirst.m_nHeight
             : extentSecond.m_nTop + extentSecond.m_nHeight) -
        extentResult.m_nTop;
    return extentResult;
}
// PC 0x0051B730
BOOL CGuiExtent::Contains(int nX, int nY) const
{
    if (nX >= m_nLeft && nY >= m_nTop && nX <= m_nLeft + m_nWidth &&
        nY <= m_nTop + m_nHeight)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x0051B770
CGuiObject* CGuiObject::HitCheckMouse(int nX, int nY)
{
    if (nX < m_cExtent.m_nLeft || nX > m_cExtent.m_nWidth + m_cExtent.m_nLeft ||
        nY < m_cExtent.m_nTop || nY > m_cExtent.m_nHeight + m_cExtent.m_nTop)
    {
        return NULL;
    }
    if (g_psDebugHitNames != NULL && g_nDebugHitNames < g_nMaxDebugHitNames)
    {
        if (!m_sTag.IsEmpty())
        {
            g_psDebugHitNames[g_nDebugHitNames++] = m_sTag;
            return this;
        }
        if (AsCGuiControl() != NULL)
        {
            if (AsCGuiControl()->AsButton() != NULL)
            {
                g_psDebugHitNames[g_nDebugHitNames++] =
                    AsCGuiControl()->AsButton()->m_cText.m_cParams.m_sText;
                return this;
            }
            if (AsCGuiControl()->AsLabel() != NULL)
            {
                g_psDebugHitNames[g_nDebugHitNames++] =
                    AsCGuiControl()->AsLabel()->m_cText.m_cParams.m_sText;
                return this;
            }
        }
        g_psDebugHitNames[g_nDebugHitNames++] = "";
    }
    return this;
}
// PC 0x0051D150
CGuiPanel::CGuiPanel(CGuiManager* pManager)
{
    m_fDeleteTimer = 0.0f;
    m_pBackground = new CGuiBorder;
    m_pManager = pManager;
    m_pActiveControl = NULL;
    m_pLayout = NULL;
    m_nFullScreenBG = 0;
    m_bStopsGameDrawing = 0;
    m_bWantsInput = 0;
    m_pGameDrawBlock = NULL;
    m_pInputTypeManager = NULL;
    m_nTutorial = 0;
    m_bLoading = 0;
    m_bVisible = 1;
    m_bDrawGame = 0;
    m_bCenter = 0;
    m_bNeedToDraw = 1;
    m_bToBeDeleted = 0;
    m_nExitState = 0;
    m_bGrabsInput = 0;
    m_fAlpha = 1.0f;
    m_nOpenSound = -1;
    m_bDrawControls = 1;
}
// PC 0x0051D390
void CGuiPanel::StopLoadFromLayout()
{
    if (m_bLoading)
    {
        m_pLayout->Release();
        if (m_pLayout != NULL)
        {
            delete m_pLayout;
        }
        m_bLoading = 0;
        m_pLayout = NULL;
        ConnectControlMoves();
    }
}
// PC 0x0051BCD0
void CGuiPanel::StartGameDrawing()
{
    if (m_pGameDrawBlock != NULL)
    {
        delete m_pGameDrawBlock;
        m_pGameDrawBlock = NULL;
    }
}
// PC 0x0051BC90
void CGuiPanel::StopGameDrawing()
{
    if (m_pGameDrawBlock == NULL)
    {
        m_pGameDrawBlock = new CGuiGameDrawBlock;
    }
}
// TODO 0x0051C390 CGuiPanel::PostCreation
// PC 0x0051B8C0
void CGuiPanel::SetExtent(const CGuiExtent& cExtent)
{
    CGuiExtent cBorderExtent;

    m_cExtent = cExtent;
    cBorderExtent.m_nLeft = 0;
    cBorderExtent.m_nTop = 0;
    cBorderExtent.m_nWidth = cExtent.m_nWidth;
    cBorderExtent.m_nHeight = cExtent.m_nHeight;
    m_pBackground->SetExtent(cBorderExtent);
}
// PC 0x0051C430
void CGuiPanel::HandleInputEvent(int nEvent, long nParam)
{
    int nEvents = m_lEvents.num;
    CGuiObject* pTarget = m_pActiveControl;

    if ((nEvent >= 0 && nEvent <= 4) ||
        (nEvent >= GUIEVENT_MOUSE_FIRST && nEvent <= GUIEVENT_MOUSE_LAST) ||
        (nEvent >= GUIEVENT_SELECT && nEvent <= GUIEVENT_SELECT_UP))
    {
        if (m_pMouseCapture != NULL)
        {
            pTarget = m_pMouseCapture;
        }
        else
        {
            pTarget = m_pMouseOver;
        }
    }
    m_bPassInputToControl = 1;
    for (int i = 0; i < nEvents; i++)
    {
        CGuiControlEvent& cEvent = m_lEvents[i];
        if (cEvent.m_nEvent == nEvent)
        {
            (cEvent.m_pObject->*cEvent.m_pHandler)((CGuiControl*)pTarget, nParam);
            break;
        }
    }
    if (pTarget != NULL && m_bPassInputToControl)
    {
        pTarget->HandleInputEvent(nEvent, nParam);
    }
}
// PC 0x0051D270
void CGuiPanel::AddEvent(int nEvent, CGuiObject* pObject, PFNGUIEVENT pHandler)
{
    CGuiControlEvent cEvent;
    int nEvents = m_lEvents.num;

    cEvent.m_pObject = pObject;
    cEvent.m_pHandler = pHandler;
    cEvent.m_nEvent = nEvent;
    for (int i = 0; i < nEvents; i++)
    {
        if (m_lEvents[i].m_nEvent == nEvent)
        {
            m_lEvents[i] = cEvent;
            return;
        }
    }
    m_lEvents.Add(cEvent);
}
// PC 0x0051C500
CGuiObject* CGuiPanel::HitCheckMouse(int nX, int nY)
{
    CGuiObject* pResult = CGuiObject::HitCheckMouse(nX, nY);

    m_pMouseOver = NULL;
    if (pResult != NULL)
    {
        nX -= m_cExtent.m_nLeft;
        nY -= m_cExtent.m_nTop;
        for (int i = m_lControls.num - 1; i >= 0; i--)
        {
            if (m_lControls[i] != NULL && m_lControls[i]->m_bEnabled)
            {
                m_pMouseOver = m_lControls[i]->HitCheckMouse(nX, nY);
                if (m_pMouseOver != NULL)
                {
                    break;
                }
            }
        }
    }
    return pResult;
}
// TODO 0x0051C5F0 ResChangeUpdateHelper
// TODO 0x0051C6F0 CGuiPanel::ResChangeUpdate
// PC 0x0051C970
void CGuiPanel::SetActiveControl(CGuiControl* pControl, int bPlaySound)
{
    if (m_pActiveControl != pControl)
    {
        if (m_pActiveControl != NULL)
        {
            m_pActiveControl->HandleInputEvent(GUIEVENT_ACTIVE_OFF, 1);
        }
        m_pActiveControl = pControl;
        if (pControl != NULL)
        {
            pControl->HandleInputEvent(GUIEVENT_ACTIVE_ON, 1);
            if (bPlaySound != 0 && m_pManager != NULL)
            {
                m_pManager->PlayGuiSound(pControl->m_nFocusSound);
            }
        }
    }
}
// PC 0x0051BF00
void CGuiManager::PlayGuiSound(char nSound)
{
    if (nSound >= 0 && nSound < m_nGuiSounds)
    {
        g_pExoSound->Play2DOneShotCue(m_psGuiSounds[nSound], -1);
    }
}
// PC 0x0051B920
void CGuiPanel::Update(float fElapsed)
{
    if (m_fDeleteTimer > 0.0f)
    {
        m_fDeleteTimer -= fElapsed;
        if (m_fDeleteTimer <= 0.0f)
        {
            m_pManager->DeletePanel(this);
            m_fDeleteTimer = 0.0f;
        }
    }
    m_cEventScheduler.Update(this, fElapsed);
}
// TODO 0x0051C9C0 CGuiPanel::Draw
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0051B970
void CGuiPanel::StartLoadFromLayout(const CResRef& cLayout)
{
    if (m_bLoading)
    {
        EXOWARNING(FALSE, "CGuiPanel::StartLoadFromLayout - already started load");
        return;
    }
    CResGFF* pGFF = new CResGFF(RESTYPE_GUI, "GUI ",
                                cLayout);

    m_pLayout = pGFF;
    if (pGFF->Demand() != NULL)
    {
        CResStruct cStruct;
        CResStruct cBorder;
        int bSuccess;

        {
            CExoString sLayout(cLayout.GetResRefStr());

            m_sTag = CExoString("CGuiPanel.") + sLayout;
        }
        OutputDebugString("\n");
        OutputDebugString(m_sTag.CStr());
        OutputDebugString("\n");

        pGFF->GetTopLevelStruct(&cStruct);
        m_cExtent.Load(pGFF, cStruct);
        m_vColor = pGFF->ReadFieldVector(&cStruct, "COLOR", bSuccess,
                                         Vector(-1.0f, -1.0f, -1.0f));
        if (pGFF->GetStructFromStruct(&cBorder, &cStruct, "BORDER"))
        {
            {
                CExoString sBorder("BORDER");

                m_pBackground->Load(pGFF, cStruct, sBorder);
            }
            CGuiExtent cExtent;

            cExtent.m_nLeft = 0;
            cExtent.m_nTop = 0;
            cExtent.m_nWidth = m_cExtent.m_nWidth;
            cExtent.m_nHeight = m_cExtent.m_nHeight;
            m_pBackground->SetExtent(cExtent);
        }
        else
        {
            CGuiBorderParams& cParams = m_pBackground->m_cParams;

            cParams.SetFillImage(pGFF->ReadFieldCResRef(&cStruct, "BACKGROUND",
                                                        bSuccess, ""));
        }
        SetAlpha(pGFF->ReadFieldFLOAT(&cStruct, "ALPHA", bSuccess, 1.0f));
        pGFF->GetList(&m_lLayoutControls, &cStruct, "CONTROLS");
        m_bLoading = 1;
    }
    else
    {
        EXOWARNING(FALSE, "CGuiPanel::StartLoadFromLayout - can not demand resource");
        delete m_pLayout;
        m_pLayout = NULL;
    }
}
// PC 0x0051BC70
void CGuiPanel::SetBackground(const CResRef& cBackground)
{
    m_pBackground->m_cParams.SetFillImage(cBackground, 0);
}
// PC 0x0051CAD0
void CGuiPanel::ConnectControlMoves()
{
    int nControls = m_lControls.num;

    for (int i = 0; i < nControls; i++)
    {
        if (m_lControls[i] != NULL)
        {
            CGuiNavigable* pNavigable = m_lControls[i]->AsNavigable();

            if (pNavigable != NULL)
            {
                for (int j = 0; j < GUI_NAVIGATE_DIRECTIONS; j++)
                {
                    int nMoveTo = pNavigable->GetMoveToControl(j);

                    if (nMoveTo < 0 || nMoveTo >= nControls)
                    {
                        pNavigable->SetMoveToControl(j, NULL);
                    }
                    else
                    {
                        pNavigable->SetMoveToControl(j, m_lControls[nMoveTo]);
                    }
                }
            }
        }
    }
}
// PC 0x0051D3D0
void CGuiPanel::InitControl(CGuiControl& cControl, const CExoString& sTag,
                            int bAdd)
{
    cControl.Load(this, m_pLayout, m_lLayoutControls, sTag);
    cControl.m_sTag = sTag;
    if (bAdd != 0)
    {
        int nIndex = cControl.m_nID;

        if (nIndex >= 0)
        {
            if (nIndex < m_lControls.num)
            {
                m_lControls[nIndex] = &cControl;
            }
            else
            {
                if (nIndex > m_lControls.num)
                {
                    do
                    {
                        m_lControls.Add(NULL);
                    } while (nIndex > m_lControls.num);
                }
                m_lControls.Add(&cControl);
            }
        }
    }
}
// PC 0x0051D460
void CGuiPanel::AddControl(CGuiControl* pControl)
{
    if (m_lControls.IndexOf(pControl) == -1)
    {
        pControl->m_pParent = this;
        m_lControls.Add(pControl);
    }
}
// PC 0x0051CBD0
void CGuiPanel::RemoveControl(CGuiControl* pControl)
{
    int nIndex = m_lControls.IndexOf(pControl);

    if (nIndex != -1)
    {
        pControl->m_pParent = NULL;
        m_lControls.DelIndex(nIndex);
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
// PC 0x0051D4C0
void CGuiPanel::BringControlToFront(CGuiControl* pControl)
{
    int nIndex = m_lControls.IndexOf(pControl);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiPanel::BringControlToFront - control is not a part of the panel");
        return;
    }
    m_lControls.DelIndex(nIndex);
    m_lControls.Add(pControl);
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
// PC 0x0051D530
void CGuiPanel::SendControlToBack(CGuiControl* pControl)
{
    int nIndex = m_lControls.IndexOf(pControl);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiPanel::SendControlToBack - control is not a part of the panel");
        return;
    }
    m_lControls.DelIndex(nIndex);
    m_lControls.Insert(pControl, 0);
}
// PC 0x0051D5A0
void CGuiPanel::SetVisible(int bVisible)
{
    m_bVisible = bVisible;
    if (m_pManager != NULL)
    {
        m_pManager->DetermineNeedToDraw();
    }
    if (m_bStopsGameDrawing && m_bVisible)
    {
        StopGameDrawing();
    }
    else if (!m_bStopsGameDrawing)
    {
        StartGameDrawing();
    }
    if (m_bWantsInput && m_bVisible)
    {
        GrabInput();
    }
    else if (!m_bWantsInput)
    {
        if (m_pInputTypeManager != NULL)
        {
            delete m_pInputTypeManager;
            m_pInputTypeManager = NULL;
        }
    }
}
// PC 0x0051CE40
void CGuiManager::DetermineNeedToDraw()
{
    for (int i = m_lPanels.num - 1; i >= 0; i--)
    {
        CGuiPanel* pPanel = m_lPanels[i];
        pPanel->m_bNeedToDraw = pPanel->GetVisible();
    }
}
// PC 0x0051BCF0
void CGuiPanel::GrabInput()
{
    if (m_pInputTypeManager == NULL)
    {
        m_pInputTypeManager = new CInputTypeManager(INPUT_TYPE_GUI);
    }
}
// PC 0x0051BD50
int CGuiManager::LoadGuiSounds()
{
    C2DA* p2DA = new C2DA("guisounds", 0);

    if (p2DA == NULL)
    {
        return 0;
    }
    if (p2DA->Load2DArray() == 0)
    {
        delete p2DA;
        return 0;
    }
    if (p2DA->GetNumRows() > 0)
    {
        CExoString sSoundResRef;

        m_nGuiSounds = (char)p2DA->GetNumRows();
        m_psGuiSounds = new CExoString[m_nGuiSounds];
        if (m_psGuiSounds != NULL)
        {
            for (int i = 0; i < m_nGuiSounds; i++)
            {
                if (p2DA->GetCExoStringEntry(i, "SoundResRef", &sSoundResRef))
                {
                    m_psGuiSounds[i] = sSoundResRef;
                }
            }
        }
    }
    delete p2DA;
    return 1;
}
// PC 0x0051CC70
int CGuiManager::GetPosInPanelList(CGuiPanel* pPanel)
{
    int nPanels = m_lPanels.num;

    for (int i = 0; i < nPanels; i++)
    {
        if (m_lPanels[i] != NULL && m_lPanels[i] == pPanel)
        {
            return i;
        }
    }
    return -1;
}
// PC 0x0051CC10
int CGuiManager::GetPosInModalStack(CGuiPanel* pPanel)
{
    int nPanels = m_lModalStack.num;

    for (int i = 0; i < nPanels; i++)
    {
        if (m_lModalStack[i] == pPanel)
        {
            return i;
        }
    }
    return -1;
}
// TODO 0x0051CEA0 CGuiMouseInfo::Update
// PC 0x0051C120
void CGuiMouseInfo::DoMouseEvents()
{
    if (m_pMouseOver == NULL)
    {
        return;
    }
    unsigned long nTime = GetTickCount();
    if (m_bMouseEnter)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_ENTER, (long)this);
        m_nClickCount = -1;
    }
    if (m_bWheelEvent)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_WHEEL, (long)this);
    }
    if (m_bLeftClick)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_DOWN, (long)this);
        ++m_nClickCount;
        m_nClickTime = nTime;
    }
    else if (m_bLeftRelease)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_UP, (long)this);
        if (m_nClickCount >= 0)
        {
            m_nClickTime = nTime;
            if (++m_nClickCount == 3)
            {
                m_pMouseOver->HandleInputEvent(GUIEVENT_SELECT_UP, (long)this);
                m_nClickCount = -1;
            }
        }
    }
    else if (m_nClickCount >= 0 && nTime - m_nClickTime > 250)
    {
        m_nClickCount = -1;
    }
    if (m_bMiddleClick)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, (long)this);
    }
    if (m_bMiddleRelease)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_MIDDLE_UP, (long)this);
    }
    if (m_bRightClick)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_RIGHT_DOWN, (long)this);
    }
    if (m_bRightRelease)
    {
        m_pMouseOver->HandleInputEvent(GUIEVENT_MOUSE_RIGHT_UP, (long)this);
    }
}
// TODO 0x0051CD00 CGuiManager::HitCheckMouse
// TODO 0x0051BF30 CGuiManager::DrawPCBG
// PC 0x0051C0F0
void CGuiMouseInfo::ReleaseMouse(CGuiObject* pObject)
{
    if (pObject != g_pMouseCapture)
    {
        OutputDebugString("ReleaseMouse() called for object that doesn't have it captured!\n");
        if (pObject != NULL)
        {
            return;
        }
    }
    g_pMouseCapture = NULL;
}
// TODO 0x0051C210 SetJadeCursor
// PC 0x0051C290
void CGuiMouseInfo::GetGUILocalCoords(CGuiObject* pObject, int& nX, int& nY)
{
    if (pObject != NULL)
    {
        if (pObject->AsCGuiControl() != NULL)
        {
            GetGUILocalCoords(pObject->AsCGuiControl()->m_pParent, nX, nY);
        }
        nX -= pObject->m_cExtent.m_nLeft;
        nY -= pObject->m_cExtent.m_nTop;
    }
}
// TODO 0x0051C2E0 CGuiMouseInfo::ShowMouseCursor
// PC 0x0051B5B0
void CGuiObject::ReleaseMouse(CGuiObject* pObject)
{
    m_pMouseCapture = NULL;
}
// PC 0x0051E840
void CGuiNavigable::SetMoveToControl(int nDirection, CGuiControl* pControl)
{
    if (nDirection >= 0 && nDirection < GUI_NAVIGATE_DIRECTIONS)
    {
        m_apMoveToControl[nDirection] = pControl;
    }
}
// PC 0x0051E860
int CGuiNavigable::GetMoveToControl(int nDirection)
{
    if (nDirection >= 0 && nDirection < GUI_NAVIGATE_DIRECTIONS)
    {
        return (int)m_apMoveToControl[nDirection];
    }
    return 0;
}
