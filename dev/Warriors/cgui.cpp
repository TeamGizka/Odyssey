///////////////////////////////////////////////////////////////////////////////
//  cgui.cpp
//
//  The interface manager, the panels it keeps and the mouse.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "cguicontrol.h"
#include "resgff.h"
#include "exo2da.h"
#include "cinputtypemanager.h"
#include "../exosound/exosound.h"
#include "../Aurora/aurgui.h"
#include "ctutorial.h"
#include "cobjectid.h"
#include "../Aurora/aurrenderdx.h"
#include "../Aurora/aurora.h"
#include "cappbase.h"
#include "cguimanager.h"
#include "cpanelhelpbar.h"

#define LAST_MOUSE_BUTTON           2
//
//

extern int MouseXold;
extern int MouseYold;
extern float g_ScrXScale;
extern float g_ScrYScale;

// The cursors of the executable for the screen heights
#define CURSOR_LARGE                2
#define CURSOR_800                  112
#define CURSOR_600                  130
#define CURSOR_480                  131

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

static void ReinitializeButton(CGuiControl* pControl, CGuiControl* pOld, CGuiControl* pProto)
{
    CGuiButton* pButton = pControl->AsButton();
    CGuiButton* pOldButton = pOld->AsButton();
    pButton->Initialize(pOldButton->m_cExtent, pProto->AsButton());
}

// PC 0x0051B610
int CGuiExtent::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    CResStruct cExtent;
    BOOL bSuccess;
    int nResult;

    nResult = pGFF->GetStructFromStruct(&cExtent, &cStruct, "EXTENT");
    if (nResult != 0)
    {
        m_nLeft = pGFF->ReadFieldINT(&cExtent, "LEFT", bSuccess);
        m_nTop = pGFF->ReadFieldINT(&cExtent, "TOP", bSuccess);
        m_nWidth = pGFF->ReadFieldINT(&cExtent, "WIDTH", bSuccess);
        nResult = m_nHeight =
            pGFF->ReadFieldINT(&cExtent, "HEIGHT", bSuccess);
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

// Dead code: not in the PC executable
CGuiExtent CGuiExtent::Union(const CGuiExtent& extentFirst,
                             const CGuiExtent& extentSecond)
{
    CGuiExtent extentResult;

    extentResult.m_nLeft = (extentFirst.m_nLeft < extentSecond.m_nLeft)
                               ? extentFirst.m_nLeft
                               : extentSecond.m_nLeft;
    extentResult.m_nTop = (extentFirst.m_nTop < extentSecond.m_nTop)
                              ? extentFirst.m_nTop
                              : extentSecond.m_nTop;
    extentResult.m_nWidth =
        ((extentFirst.m_nLeft + extentFirst.m_nWidth >
          extentSecond.m_nLeft + extentSecond.m_nWidth)
             ? extentFirst.m_nLeft + extentFirst.m_nWidth
             : extentSecond.m_nLeft + extentSecond.m_nWidth) -
        extentResult.m_nLeft;
    extentResult.m_nHeight =
        ((extentFirst.m_nTop + extentFirst.m_nHeight >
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
    if (nX < m_cExtent.m_nLeft || nX > m_cExtent.GetRight() ||
        nY < m_cExtent.m_nTop || nY > m_cExtent.GetBottom())
    {
        return NULL;
    }
    if (CGuiManager::m_MouseInfo.m_psTags != NULL && CGuiManager::m_MouseInfo.m_nTags < CGuiManager::m_MouseInfo.m_nMaxTags)
    {
        if (!m_sTag.IsEmpty())
        {
            CGuiManager::m_MouseInfo.m_psTags[CGuiManager::m_MouseInfo.m_nTags] = m_sTag;
        }
        else if (AsCGuiControl() == NULL)
        {
            CGuiManager::m_MouseInfo.m_psTags[CGuiManager::m_MouseInfo.m_nTags] = "???";
        }
        else if (AsCGuiControl()->AsButton() != NULL)
        {
            CGuiManager::m_MouseInfo.m_psTags[CGuiManager::m_MouseInfo.m_nTags] = AsCGuiControl()->AsButton()->m_cText.m_cParams.m_sText;
        }
        else if (AsCGuiControl()->AsLabel() != NULL)
        {
            CGuiManager::m_MouseInfo.m_psTags[CGuiManager::m_MouseInfo.m_nTags] = AsCGuiControl()->AsLabel()->m_cText.m_cParams.m_sText;
        }
        else
        {
            CGuiManager::m_MouseInfo.m_psTags[CGuiManager::m_MouseInfo.m_nTags] = "???";
        }
        CGuiManager::m_MouseInfo.m_nTags++;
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
    m_bStopsGameDrawing = FALSE;
    m_bWantsInput = FALSE;
    m_pGameDrawBlock = NULL;
    m_pInputTypeManager = NULL;
    m_nTutorial = 0;
    m_bLoading = FALSE;
    m_bVisible = TRUE;
    m_bDrawGame = FALSE;
    m_bCenter = FALSE;
    m_bNeedToDraw = TRUE;
    m_bToBeDeleted = FALSE;
    m_nExitState = 0;
    m_bGrabsInput = FALSE;
    m_fAlpha = 1.0f;
    m_nOpenSound = -1;
    m_bDrawControls = TRUE;
}

// PC 0x0051E490
CGuiPanel::~CGuiPanel()
{
    if (m_pBackground != NULL)
    {
        delete m_pBackground;
    }
    m_pBackground = NULL;
    StopLoadFromLayout();
    if (m_pLayout != NULL)
    {
        delete m_pLayout;
    }
    m_pLayout = NULL;
    if (m_pManager != NULL && CGuiManager::m_MouseInfo.m_pMouseOver == this)
    {
        CGuiManager::m_MouseInfo.m_pMouseOver = NULL;
    }
    if (m_pManager != NULL && m_pManager->PanelExists(this))
    {
        m_pManager->RemovePanel(this);
    }
    StartGameDrawing();
    ReleaseInput();
}

// PC 0x0051C390
void CGuiPanel::PostCreation()
{
    if (m_nTutorial > 0)
    {
        CObjectId oidSpeaker(0xFFFFFFFF);
        CTutorial().ShowTutorial(TUTORIAL_GUI, m_nTutorial, "", oidSpeaker);
    }
}
// PC 0x0051B8C0
void CGuiPanel::SetExtent(const CGuiExtent& cExtent)
{
    CGuiExtent cBorderExtent;

    CGuiObject::SetExtent(cExtent);
    cBorderExtent.m_nLeft = 0;
    cBorderExtent.m_nTop = 0;
    cBorderExtent.m_nWidth = cExtent.m_nWidth;
    cBorderExtent.m_nHeight = cExtent.m_nHeight;
    m_pBackground->SetExtent(cBorderExtent);
}

// Dead code: not in the PC executable
void CGuiPanel::CenterPanel()
{
    m_cExtent.m_nLeft = (m_pManager->m_nScreenWidth - m_cExtent.m_nWidth) / 2;
    m_cExtent.m_nTop = (m_pManager->m_nScreenHeight - m_cExtent.m_nHeight) / 2;
}
// PC 0x0051C430
void CGuiPanel::HandleInputEvent(int nEvent, long nParam)
{
    int nEvents = m_lEvents.num;
    CGuiObject* pTarget = m_pActiveControl;

    if ((nEvent >= GUIACTION_MOUSE_LEFT && nEvent <= GUIACTION_WHEEL_DOWN) ||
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
    m_bPassInputToControl = TRUE;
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

    for (int i = 0; i < nEvents; i++)
    {
        cEvent = m_lEvents[i];
        if (cEvent.m_nEvent == nEvent)
        {
            cEvent.m_pObject = pObject;
            cEvent.m_pHandler = pHandler;
            m_lEvents[i] = cEvent;
            return;
        }
    }
    cEvent.m_pObject = pObject;
    cEvent.m_pHandler = pHandler;
    cEvent.m_nEvent = nEvent;
    m_lEvents.Add(cEvent);
}
// PC 0x0051C500
CGuiObject* CGuiPanel::HitCheckMouse(int nLocalX, int nLocalY)
{
    CGuiObject* pResult = CGuiObject::HitCheckMouse(nLocalX, nLocalY);

    m_pMouseOver = NULL;
    if (pResult != NULL)
    {
        nLocalX -= m_cExtent.m_nLeft;
        nLocalY -= m_cExtent.m_nTop;
        for (int i = m_lControls.GetSize() - 1; i >= 0; i--)
        {
            if (m_lControls[i] != NULL && m_lControls[i]->GetVisible())
            {
                m_pMouseOver = m_lControls[i]->HitCheckMouse(nLocalX, nLocalY);
                if (m_pMouseOver != NULL)
                {
                    break;
                }
            }
        }
    }
    return pResult;
}

static void ReinitializeLabel(CGuiControl* pControl, CGuiControl* pOld, CGuiControl* pProto)
{
    CGuiLabel* pLabel = pControl->AsLabel();
    CGuiLabel* pOldLabel = pOld->AsLabel();
    pLabel->Initialize(pOldLabel->m_cExtent, pProto->AsLabel());
}

// PC 0x0051C5F0
void ResChangeUpdateHelper(CGuiListBox& cListBox)
{
    for (int i = 0; i < cListBox.m_lItems.GetSize(); i++)
    {
        if (cListBox.GetControl(i)->AsButton())
        {
            ReinitializeButton(cListBox.GetControl(i), cListBox.GetControl(i), cListBox.GetControl(i));
        }
        else if (cListBox.GetControl(i)->AsLabel())
        {
            ReinitializeLabel(cListBox.GetControl(i), cListBox.GetControl(i), cListBox.GetControl(i));
        }
    }
}
// PC 0x0051C6F0
void CGuiPanel::ResChangeUpdate()
{
    for (int i = 0; i < m_lControls.GetSize(); i++)
    {
        if (m_lControls[i])
        {
            if (m_lControls[i]->AsButton())
            {
                ReinitializeButton(GetControl(i), GetControl(i), GetControl(i));
            }
            else if (m_lControls[i]->AsLabel())
            {
                ReinitializeLabel(GetControl(i), GetControl(i), GetControl(i));
            }
            if (m_lControls[i]->AsCGuiListBox())
            {
                ResChangeUpdateHelper(*m_lControls[i]->AsCGuiListBox());
            }
        }
    }
}
// PC 0x0051C970
void CGuiPanel::SetActiveControl(CGuiControl* pControl, BOOL bPlaySound)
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
            if (bPlaySound && m_pManager != NULL)
            {
                m_pManager->PlayGuiSound(pControl->GetFocusSound());
            }
        }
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
// PC 0x0051C9C0
void CGuiPanel::Draw(float fElapsed)
{
    if (!m_bNeedToDraw)
    {
        return;
    }
    if (m_cExtent.GetRight() < 0 || m_cExtent.GetBottom() < 0 ||
        m_cExtent.m_nLeft >= m_pManager->m_nScreenWidth || m_cExtent.m_nTop >= m_pManager->m_nScreenHeight)
    {
        return;
    }
    if (m_fAlpha > 0.0f)
    {
        int nControls = m_lControls.GetSize();
        CGuiExtent cExtent = m_cExtent;
        if (AurGUISetupViewport(cExtent.m_nLeft, cExtent.m_nTop, cExtent.m_nWidth, cExtent.m_nHeight,
                                m_vColor, false, m_fAlpha))
        {
            DrawBeforeAllControls(fElapsed);
            m_pBackground->Draw(fElapsed);
            for (int i = 0; i < nControls; i++)
            {
                if (m_lControls[i] != NULL)
                {
                    if (m_lControls[i]->GetVisible())
                    {
                        m_lControls[i]->Draw(fElapsed);
                    }
                    else
                    {
                        m_lControls[i]->Update(fElapsed);
                    }
                }
            }
            DrawAfterAllControls(fElapsed);
            AurGUICloseViewport();
        }
    }
}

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
        BOOL bSuccess;

        m_sTag = CExoString("CGuiPanel.") + cLayout.GetResRefStr();
        //
        //
        //
        //
        OutputDebugString("\n");
        OutputDebugString(m_sTag.CStr());
        OutputDebugString("\n");

        pGFF->GetTopLevelStruct(&cStruct);
        m_cExtent.Load(pGFF, cStruct);
        m_vColor = pGFF->ReadFieldVector(&cStruct, "COLOR", bSuccess,
                                         Vector(-1.0f, -1.0f, -1.0f));
        if (pGFF->GetStructFromStruct(&cBorder, &cStruct, "BORDER"))
        {
            m_pBackground->Load(pGFF, cStruct, "BORDER");
            //
            //
            //
            //
            CGuiExtent cExtent;

            cExtent.m_nLeft = 0;
            cExtent.m_nTop = 0;
            cExtent.m_nWidth = m_cExtent.m_nWidth;
            cExtent.m_nHeight = m_cExtent.m_nHeight;
            m_pBackground->SetExtent(cExtent);
        }
        else
        {
            m_pBackground->GetParams().SetFillImage(pGFF->ReadFieldCResRef(&cStruct,
                                                                           "BACKGROUND",
                                                                           bSuccess,
                                                                           ""));
        }
        SetAlpha(pGFF->ReadFieldFLOAT(&cStruct, "ALPHA", bSuccess, 1.0f));
        pGFF->GetList(&m_lLayoutControls, &cStruct, "CONTROLS");
        m_bLoading = TRUE;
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
    m_pBackground->GetParams().SetFillImage(cBackground, FALSE);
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
        m_bLoading = FALSE;
        m_pLayout = NULL;
        ConnectControlMoves();
    }
}

// PC 0x0051BC90
void CGuiPanel::StopGameDrawing()
{
    if (m_pGameDrawBlock == NULL)
    {
        m_pGameDrawBlock = new CPreventGameFromDrawing;
    }
}

void CGuiPanel::ReleaseInput()
{
    if (m_pInputTypeManager != NULL)
    {
        delete m_pInputTypeManager;
        m_pInputTypeManager = NULL;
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

// PC 0x0051CAD0
void CGuiPanel::ConnectControlMoves()
{
    int nControls = m_lControls.GetSize();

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
                            BOOL bAdd)
{
    cControl.Load(this, m_pLayout, m_lLayoutControls, sTag);
    cControl.m_sTag = sTag;
    if (bAdd)
    {
        int nIndex = cControl.GetID();

        if (nIndex >= 0)
        {
            if (nIndex < m_lControls.GetSize())
            {
                m_lControls[nIndex] = &cControl;
            }
            else
            {
                while (nIndex > m_lControls.GetSize())
                {
                    m_lControls.Add(NULL);
                }
                m_lControls.Add(&cControl);
            }
        }
    }
}
//
//
//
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

// Dead code: not in the PC executable
void CGuiPanel::ClearControls()
{
    m_lControls.num = 0;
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

//
//
//
//
//
//
//

// Dead code: not in the PC executable
void CGuiPanel::BringControlForward(CGuiControl* pControl)
{
    int nIndex = m_lControls.IndexOf(pControl);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiPanel::BringControlForward - control is not a part of the panel");
        return;
    }
    if (nIndex < m_lControls.GetSize() - 1)
    {
        m_lControls.DelIndex(nIndex);
        m_lControls.Insert(pControl, nIndex + 1);
    }
}

//
//
//
//

// Dead code: not in the PC executable
void CGuiPanel::SendControlBack(CGuiControl* pControl)
{
    int nIndex = m_lControls.IndexOf(pControl);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiPanel::SendControlBack - control is not a part of the panel");
        return;
    }
    if (nIndex > 0)
    {
        m_lControls.DelIndex(nIndex);
        m_lControls.Insert(pControl, nIndex - 1);
    }
}
// PC 0x0051D5A0
void CGuiPanel::SetVisible(BOOL bVisible)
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
        ReleaseInput();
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

// PC 0x0051D640
CGuiManager::CGuiManager()
{
    m_nScreenWidth = 0;
    m_nScreenHeight = 0;
    m_nBackgroundPanels = 0;
    m_bNeedToDraw = FALSE;
    m_bInputGrabbed = FALSE;
    m_pSafeRegionPanel = NULL;
    m_pSafeRegionBorder = NULL;
    m_pFullScreenBG = NULL;
    m_sFullScreenBG = FULLSCREEN_BGS[0];
    m_psGuiSounds = NULL;
    m_nGuiSounds = 0;
    LoadGuiSounds();
}

// PC 0x0051E5D0
CGuiManager::~CGuiManager()
{
    if (m_MouseInfo.m_pCursor != NULL)
    {
        delete m_MouseInfo.m_pCursor;
        m_MouseInfo.m_pCursor = NULL;
    }
    if (m_pSafeRegionBorder != NULL)
    {
        delete m_pSafeRegionBorder;
        m_pSafeRegionBorder = NULL;
    }
    if (m_pSafeRegionPanel != NULL)
    {
        delete m_pSafeRegionPanel;
        m_pSafeRegionPanel = NULL;
    }
    if (m_pFullScreenBG != NULL)
    {
        delete m_pFullScreenBG;
        m_pFullScreenBG = NULL;
    }
    while (m_lPanels.num > 0)
    {
        CGuiPanel* pPanel = m_lPanels[0];
        RemovePanel(pPanel);
        DeletePanel(pPanel);
        delete pPanel;
    }
    m_lPanels.SetSize(0);
    UnloadGuiSounds();
}

void CGuiManager::UnloadGuiSounds()
{
    if (m_psGuiSounds != NULL)
    {
        delete[] m_psGuiSounds;
        m_psGuiSounds = NULL;
    }
    m_nGuiSounds = 0;
}

// PC 0x0051D6E0
void CGuiManager::AddPanel(CGuiPanel* pPanel, int nFlags, BOOL bPlaySound)
{
    if (pPanel == NULL)
    {
        return;
    }
    if (bPlaySound)
    {
        PlayGuiSound(pPanel->m_nOpenSound);
    }
    if (GetPosInPanelList(pPanel) != -1)
    {
        if (pPanel->m_nExitState == CGuiPanel::DELETE_ME || pPanel->m_nExitState != 0)
        {
            pPanel->m_bToBeDeleted = FALSE;
            pPanel->m_nExitState = 0;
            if (nFlags & GUI_PANEL_FLAG_PUSH_MODAL)
            {
                PushModalPanel(pPanel);
            }
            pPanel->OnPanelAdded();
            DetermineNeedToDraw();
        }
    }
    else
    {
        pPanel->SetModal((nFlags & GUI_PANEL_FLAG_MODAL) != 0);
        if (pPanel->m_bModal)
        {
            m_nBackgroundPanels++;
        }
        m_lPanels.Add(pPanel);
        if (nFlags & GUI_PANEL_FLAG_PUSH_MODAL)
        {
            PushModalPanel(pPanel);
        }
        pPanel->OnPanelAdded();
        DetermineNeedToDraw();
    }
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

BOOL CGuiManager::PanelExists(CGuiPanel* pPanel)
{
    return GetPosInPanelList(pPanel) != -1;
}

// PC 0x0051DA10
BOOL CGuiManager::RemovePanel(CGuiPanel* pPanel)
{
    if (pPanel == NULL)
    {
        return FALSE;
    }
    int nIndex = GetPosInPanelList(pPanel);
    if (nIndex == -1)
    {
        return FALSE;
    }
    int nModalPos = GetPosInModalStack(pPanel);
    if (nModalPos != -1)
    {
        if (nModalPos == m_lModalStack.num - 1)
        {
            PopModalPanel();
        }
        else
        {
            m_lModalStack.DelIndex(nModalPos);
        }
    }
    pPanel->OnPanelRemoved();
    m_lPanels.DelIndex(nIndex);
    if (pPanel->m_bModal)
    {
        m_nBackgroundPanels--;
    }
    DetermineNeedToDraw();
    return TRUE;
}

// PC 0x0051BD50
int CGuiManager::LoadGuiSounds()
{
    C2DA* p2DA = new C2DA("guisounds", FALSE);

    if (p2DA == NULL)
    {
        return 0;
    }
    if (!p2DA->Load2DArray())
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

// Dead code: not in the PC executable
void CGuiManager::ClearPanels()
{
    m_lModalStack.SetSize(0);
    m_lPanels.SetSize(0);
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

// PC 0x0051D7A0
void CGuiManager::BringPanelToFront(CGuiPanel* pPanel)
{
    if (m_lModalStack.IndexOf(pPanel) != -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Can't change order of modal panels using these functions");
        return;
    }

    int nIndex = m_lPanels.IndexOf(pPanel);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Panel is not controlled by manager");
    }
    else
    {
        m_lPanels.DelIndex(nIndex);
        m_lPanels.Add(pPanel);
    }
    DetermineNeedToDraw();
}

// PC 0x0051BF00
void CGuiManager::PlayGuiSound(char nSound)
{
    if (nSound >= 0 && nSound < m_nGuiSounds)
    {
        g_pExoSound->Play2DOneShotCue(m_psGuiSounds[nSound]);
    }
}

// PC 0x0051D860
void CGuiManager::SendPanelToBack(CGuiPanel* pPanel)
{
    if (m_lModalStack.IndexOf(pPanel) != -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Can't change order of modal panels using these functions");
        return;
    }

    int nIndex = m_lPanels.IndexOf(pPanel);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Panel is not controlled by manager");
    }
    else
    {
        m_lPanels.DelIndex(nIndex);
        m_lPanels.Insert(pPanel, 0);
    }
    DetermineNeedToDraw();
}

//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
void CGuiManager::BringPanelForward(CGuiPanel* pPanel)
{
    if (m_lModalStack.IndexOf(pPanel) != -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Can't change order of modal panels using these functions");
        return;
    }

    int nIndex = m_lPanels.IndexOf(pPanel);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Panel is not controlled by manager");
    }
    else if (nIndex < m_lPanels.num - 1)
    {
        m_lPanels.DelIndex(nIndex);
        m_lPanels.Insert(pPanel, nIndex + 1);
    }
    DetermineNeedToDraw();
}

//
//
//
//
//
//
//
//

// Dead code: not in the PC executable
void CGuiManager::SendPanelBack(CGuiPanel* pPanel)
{
    if (m_lModalStack.IndexOf(pPanel) != -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Can't change order of modal panels using these functions");
        return;
    }

    int nIndex = m_lPanels.IndexOf(pPanel);

    if (nIndex == -1)
    {
        EXOWARNING(FALSE, "CGuiManager::BringPanelToFront - Panel is not controlled by manager");
    }
    else if (nIndex > 0)
    {
        m_lPanels.DelIndex(nIndex);
        m_lPanels.Insert(pPanel, nIndex - 1);
    }
    DetermineNeedToDraw();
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

// PC 0x0051D920
int CGuiManager::PushModalPanel(CGuiPanel* pPanel)
{
    if (pPanel == NULL)
    {
        EXOWARNING(FALSE, "CGuiManager::PushModalPanel - No panel specified");
        return FALSE;
    }

    if (GetPosInPanelList(pPanel) == -1)
    {
        AddPanel(pPanel, 0, TRUE);
    }

    if (GetPosInModalStack(pPanel) != -1)
    {
        EXOWARNING(FALSE, "CGuiManager::PushModalPanel - Specified panel is already on the modal stack");
        return FALSE;
    }
    m_lModalStack.Add(pPanel);
    return TRUE;
}

// PC 0x0051D9B0
CGuiPanel* CGuiManager::PopModalPanel()
{
    if (m_lModalStack.num == 0)
    {
        return NULL;
    }
    int nIndex = m_lModalStack.num - 1;
    CGuiPanel* pPanel = m_lModalStack[nIndex];
    m_lModalStack.DelIndex(nIndex);
    DetermineNeedToDraw();
    return pPanel;
}

// PC 0x0051DA90
void CGuiManager::HandleInputEvent(const CActionTrigger* pTrigger)
{
    m_MouseInfo.Update(pTrigger);
    m_MouseInfo.DoMouseEvents();
    for (int nAction = 0; nAction < NUM_GUI_ACTIONS + 2; nAction++)
    {
        int nEvent;
        int nValue;
        if (nAction == NUM_GUI_ACTIONS)
        {
            nEvent = GUIEVENT_PAGE_UP;
            if (g_pAppBase->m_cXbInput.GetKeyPressed(DIK_PRIOR))
            {
                nValue = 1;
            }
            else if (g_pAppBase->m_cXbInput.GetKeyDown(DIK_PRIOR))
            {
                nValue = 3;
            }
            else
            {
                continue;
            }
        }
        else if (nAction == NUM_GUI_ACTIONS + 1)
        {
            nEvent = GUIEVENT_PAGE_DOWN;
            if (g_pAppBase->m_cXbInput.GetKeyPressed(DIK_NEXT))
            {
                nValue = 1;
            }
            else if (g_pAppBase->m_cXbInput.GetKeyDown(DIK_NEXT))
            {
                nValue = 3;
            }
            else
            {
                continue;
            }
        }
        else
        {
            nValue = pTrigger[nAction].m_nState;
            if (nValue == 0)
            {
                continue;
            }
        }
        if (nAction < NUM_GUI_ACTIONS)
        {
            nEvent = nAction;
            if (nAction == GUIACTION_LSTICK_Y)
            {
                switch (nValue)
                {
                case -3:
                case -2:
                case -1:
                    nEvent = GUIEVENT_DOWN;
                    break;
                case 1:
                case 2:
                case 3:
                    nEvent = GUIEVENT_UP;
                    break;
                }
            }
            else if (nAction == GUIACTION_LSTICK_X)
            {
                switch (nValue)
                {
                case -3:
                case -2:
                case -1:
                    nEvent = GUIEVENT_LEFT;
                    break;
                case 1:
                case 2:
                case 3:
                    nEvent = GUIEVENT_RIGHT;
                    break;
                }
            }
            else if (nAction == GUIACTION_RSTICK_Y)
            {
                switch (nValue)
                {
                case -3:
                case -2:
                case -1:
                    nEvent = GUIEVENT_RSTICK_DOWN;
                    break;
                case 1:
                case 2:
                case 3:
                    nEvent = GUIEVENT_RSTICK_UP;
                    break;
                }
            }
            else if (nAction == GUIACTION_RSTICK_X)
            {
                switch (nValue)
                {
                case -3:
                case -2:
                case -1:
                    nEvent = GUIEVENT_RSTICK_LEFT;
                    break;
                case 1:
                case 2:
                case 3:
                    nEvent = GUIEVENT_RSTICK_RIGHT;
                    break;
                }
            }
        }
        InputEventPassThrough(nEvent, nValue);
        int nModal = m_lModalStack.GetSize();
        BOOL bHandled = FALSE;
        while (!bHandled && nModal > 0)
        {
            nModal--;
            CGuiPanel* pPanel = m_lModalStack[nModal];
            if (pPanel->m_bDrawControls || pPanel->GetVisible())
            {
                pPanel->HandleInputEvent(nEvent, nValue);
                bHandled = TRUE;
            }
        }
        if (!bHandled)
        {
            // the panels are copied: one may be removed by the event
            CExoArrayList<CGuiPanel*> lPanels;
            for (int nPanel = 0; nPanel < m_lPanels.GetSize(); nPanel++)
            {
                if (GetPosInModalStack(m_lPanels[nPanel]) < 0)
                {
                    lPanels.Add(m_lPanels[nPanel]);
                }
            }
            for (int nPanel = 0; nPanel < lPanels.GetSize(); nPanel++)
            {
                if (m_lPanels.IndexOf(lPanels[nPanel]) != -1)
                {
                    CGuiPanel* pPanel = lPanels[nPanel];
                    BOOL bVisible = pPanel->m_bDrawControls || pPanel->GetVisible();
                    if (bVisible)
                    {
                        pPanel->HandleInputEvent(nEvent, nValue);
                    }
                }
            }
        }
        for (int nPanel = m_lPanels.GetSize() - 1; nPanel >= 0; nPanel--)
        {
            if (nPanel >= m_lPanels.GetSize())
            {
                nPanel = m_lPanels.GetSize() - 1;
            }
            if (!m_lPanels[nPanel]->m_bToBeDeleted)
            {
                if (m_lPanels[nPanel]->m_nExitState == CGuiPanel::DELETE_ME)
                {
                    CGuiPanel* pPanel = m_lPanels[nPanel];
                    RemovePanel(m_lPanels[nPanel]);
                    delete pPanel;
                }
                else if (m_lPanels[nPanel]->m_nExitState)
                {
                    m_lPanels[nPanel]->ClearExitState();
                    RemovePanel(m_lPanels[nPanel]);
                }
            }
        }
    }
}

// PC 0x0051CD00
BOOL CGuiManager::HitCheckMouse(int nX, int nY, CGuiPanel** ppPanel)
{
    CGuiPanel* pPanel = NULL;
    int nTop;
    if (m_lModalStack.num != 0 && m_lModalStack[nTop = m_lModalStack.num - 1]->GetVisible())
    {
        CGuiObject* pObject = m_lModalStack[nTop]->HitCheckMouse(nX, nY);
        pPanel = pObject ? pObject->AsCGuiPanel() : NULL;
    }
    else
    {
        for (int i = m_lPanels.num - 1; i >= 0; i--)
        {
            if (m_lPanels[i]->GetVisible())
            {
                CGuiObject* pObject = m_lPanels[i]->HitCheckMouse(nX, nY);
                pPanel = pObject ? pObject->AsCGuiPanel() : NULL;
                if (pPanel)
                {
                    break;
                }
            }
        }
    }
    if (ppPanel)
    {
        *ppPanel = pPanel;
    }
    return pPanel != NULL;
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

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x0051E090
void CGuiManager::Draw(float fElapsed)
{
    int nPanel;
    m_MouseInfo.Update(NULL);
    m_MouseInfo.DoMouseEvents();
    g_ltiShowHud = TRUE;
    AurMakeCurrent();
    AurGUIStartLayer();
    CGuiListBox::UpdateArrowPulsing(fElapsed);
    CGuiDrawable::UpdatePulsing(fElapsed);
    if (m_nBackgroundPanels > 0)
    {
        DrawPCBG(fElapsed);
    }

    for (nPanel = 0; nPanel < m_lPanels.num; nPanel++)
    {
        CGuiPanel* pPanel = m_lPanels[nPanel];
        if (pPanel != NULL)
        {
            if (pPanel->m_bGrabsInput && GetPosInModalStack(pPanel) == -1)
            {
                if (pPanel->GetVisible() && g_ltiShowHud)
                {
                    pPanel->Draw(fElapsed);
                }
                pPanel->Update(fElapsed);
            }
        }
        else
        {
            EXOWARNING(FALSE, "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_lPanels.DelIndex(nPanel);
            nPanel--;
        }
    }

    //
    //
    //
    for (nPanel = 0; nPanel < m_lModalStack.num; nPanel++)
    {
        CGuiPanel* pPanel = m_lModalStack[nPanel];
        if (pPanel != NULL)
        {
            if (pPanel->m_bGrabsInput)
            {
                if (pPanel->GetVisible() && g_ltiShowHud)
                {
                    pPanel->Draw(fElapsed);
                }
                pPanel->Update(fElapsed);
            }
        }
        else
        {
            EXOWARNING(FALSE, "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_lModalStack.DelIndex(nPanel);
            nPanel--;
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
    for (nPanel = 0; nPanel < m_lPanels.num; nPanel++)
    {
        CGuiPanel* pPanel = m_lPanels[nPanel];
        if (pPanel != NULL)
        {
            if (!pPanel->m_bGrabsInput && pPanel != AsWarriorsManager()->GetHelpBar())
            {
                if (GetPosInModalStack(pPanel) == -1 && pPanel->GetVisible() && g_ltiShowHud)
                {
                    pPanel->Draw(fElapsed);
                }

                pPanel->Update(fElapsed);
            }
        }
        else
        {
            EXOWARNING(FALSE, "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_lPanels.DelIndex(nPanel);
            nPanel--;
        }
    }

    //
    //
    //
    for (nPanel = 0; nPanel < m_lModalStack.num; nPanel++)
    {
        CGuiPanel* pPanel = m_lModalStack[nPanel];
        if (pPanel != NULL)
        {
            if (!pPanel->m_bGrabsInput)
            {
                if (pPanel->GetVisible() && g_ltiShowHud)
                {
                    pPanel->Draw(fElapsed);
                }
                pPanel->Update(fElapsed);
            }
        }
        else
        {
            EXOWARNING(FALSE, "CGuiManager::Draw - Panel has been deleted before being removed from GUI manager");
            m_lModalStack.DelIndex(nPanel);
            nPanel--;
        }
    }

    CGuiPanel* pHelpBar = AsWarriorsManager()->GetHelpBar();
    if (pHelpBar != NULL)
    {
        if (pHelpBar->GetVisible() && g_ltiShowHud)
        {
            pHelpBar->Draw(fElapsed);
        }
        pHelpBar->Update(fElapsed);
    }

    for (nPanel = m_lPanels.num - 1; nPanel >= 0; nPanel--)
    {
        if (nPanel >= m_lPanels.num)
        {
            nPanel = m_lPanels.num - 1;
        }
        CGuiPanel* pPanel = m_lPanels[nPanel];
        if (pPanel->m_nExitState == CGuiPanel::DELETE_ME)
        {
            RemovePanel(pPanel);
            delete pPanel;
        }
        else if (pPanel->m_nExitState)
        {
            pPanel->ClearExitState();
            RemovePanel(pPanel);
        }
    }

    if (m_MouseInfo.m_pCursor != NULL && m_MouseInfo.GetCursor())
    {
        m_MouseInfo.m_pCursor->Draw(fElapsed);
    }
    AurGUIStopLayer();
}

// Dead code: not in the PC executable
void CGuiMouseInfo::DrawCursor(float fElapsed)
{
    if (m_pCursor != NULL && m_nCursor)
    {
        m_pCursor->Draw(fElapsed);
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

// Dead code: not in the PC executable
void CGuiManager::Update(float fElapsed)
{
    int nPanel;
    int nPanels = m_lPanels.num;

    for (nPanel = 0; nPanel < nPanels; nPanel++)
    {
        CGuiPanel* pPanel = m_lPanels[nPanel];
        if (pPanel != NULL)
        {
            if (pPanel->GetVisible() && GetPosInModalStack(pPanel) == -1)
            {
                pPanel->Update(fElapsed);
            }
        }
        else
        {
            EXOWARNING(FALSE, "CGuiManager::Update - Panel has been deleted before being removed from GUI manager");
            m_lPanels.DelIndex(nPanel);
            nPanel--;
        }
    }

    nPanels = m_lModalStack.num;
    for (nPanel = 0; nPanel < nPanels; nPanel++)
    {
        CGuiPanel* pPanel = m_lModalStack[nPanel];
        if (pPanel != NULL)
        {
            if (pPanel->GetVisible())
            {
                pPanel->Update(fElapsed);
            }
        }
        else
        {
            EXOWARNING(FALSE, "CGuiManager::Update - Panel has been deleted before being removed from GUI manager");
            m_lModalStack.DelIndex(nPanel);
            nPanel--;
        }
    }

    for (nPanel = m_lPanels.num - 1; nPanel >= 0; nPanel--)
    {
        if (nPanel >= m_lPanels.num)
        {
            nPanel = m_lPanels.num - 1;
        }
        CGuiPanel* pPanel = m_lPanels[nPanel];
        if (!pPanel->m_bToBeDeleted)
        {
            if (pPanel->m_nExitState == CGuiPanel::DELETE_ME)
            {
                RemovePanel(pPanel);
                delete pPanel;
            }
            else if (pPanel->m_nExitState)
            {
                pPanel->ClearExitState();
                RemovePanel(pPanel);
            }
        }
    }
}

void CGuiManager::DrawSafeRegion(float fElapsed)
{
    if (m_pSafeRegionPanel == NULL)
    {
        EXOWARNING(m_pSafeRegionBorder == NULL, NULL);
        m_pSafeRegionPanel = new CGuiPanel(this);
        m_pSafeRegionBorder = new CGuiLabel;
        m_pSafeRegionPanel->AddControl(m_pSafeRegionBorder);
        m_pSafeRegionPanel->m_vColor = Vector(-1.0f, -1.0f, -1.0f);
        m_pSafeRegionBorder->Initialize(CGuiExtent(),
                                        CGuiTextParams(),
                                        CGuiBorderParams("border2b", "border1b", CResRef(), GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f)));
    }
    m_pSafeRegionPanel->SetExtent(CGuiExtent(0, 0, m_nScreenWidth, m_nScreenHeight));
    int nX = MARGIN_NTSC_HORIZONTAL - m_pSafeRegionBorder->m_cBorder.GetBorderDim();
    int nY = MARGIN_NTSC_VERTICAL - m_pSafeRegionBorder->m_cBorder.GetBorderDim();
    m_pSafeRegionBorder->SetExtent(CGuiExtent(nX, nY, m_nScreenWidth - 2 * nX, m_nScreenHeight - 2 * nY));
    m_pSafeRegionPanel->Draw(fElapsed);
}

void CGuiManager::HideAllPanels()
{
    for (int i = 0; i < m_lPanels.num; i++)
    {
        m_lPanels.element[i]->SetVisible(FALSE);
    }
}

void CGuiManager::ShowAllPanels()
{
    for (int i = 0; i < m_lPanels.num; i++)
    {
        m_lPanels.element[i]->SetVisible(TRUE);
    }
}

void CGuiManager::GetSafeMargin(int& nX, int& nY)
{
    nX = MARGIN_NTSC_HORIZONTAL;
    nY = MARGIN_NTSC_VERTICAL;
}

// PC 0x0051BF30
void CGuiManager::DrawPCBG(float fElapsed)
{
    AurGUIStartLayer();
    if (AurGUISetupViewport(0, 0, m_nScreenWidth, m_nScreenHeight, Vector(0.0f, 0.0f, 0.0f), false, 1.0f))
    {
        if (m_pFullScreenBG == NULL)
        {
            m_pFullScreenBG = new CGuiLabel;
            m_pFullScreenBG->Initialize(CGuiExtent(0, 0, m_nScreenWidth, m_nScreenHeight),
                                        CGuiTextParams(),
                                        CGuiBorderParams(CResRef(), CResRef(), "800x600back", GUI_BORDER_FILL_MODE_STRETCH, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f)));
        }
        m_pFullScreenBG->m_cBorder.GetParams().SetFillImage(m_sFullScreenBG);
        m_pFullScreenBG->Draw(fElapsed);
        AurGUICloseViewport();
    }
    AurGUIStopLayer();
}

BOOL CGuiManager::IsOnTop(CGuiPanel* pPanel)
{
    int nIndex;

    for (nIndex = m_lModalStack.num - 1; nIndex >= 0; nIndex--)
    {
        if (m_lModalStack[nIndex]->m_nExitState == 0)
        {
            return m_lModalStack[nIndex] == pPanel;
        }
    }
    for (nIndex = m_lPanels.num - 1; nIndex >= 0; nIndex--)
    {
        if (m_lPanels[nIndex]->m_nExitState == 0)
        {
            return m_lPanels[nIndex] == pPanel;
        }
    }
    return FALSE;
}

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

CGuiMouseInfo::CGuiMouseInfo() : m_nClickCount(-1), m_nCursor(1)
{
    m_nLastX = g_nScreenWidth >> 1;
    m_nLastY = g_nScreenHeight >> 1;
}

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

// PC 0x0051C210
void SetJadeCursor()
{
    if (GetCursor())
    {
        HINSTANCE hInstance = GetModuleHandle(NULL);
        int nCursor;
        if (RenderSystem::r_settings.m_nHeight <= 480)
        {
            nCursor = CURSOR_480;
        }
        else if (RenderSystem::r_settings.m_nHeight <= 600)
        {
            nCursor = CURSOR_600;
        }
        else if (RenderSystem::r_settings.m_nHeight <= 800 && RenderSystem::r_settings.m_nWidth != 1152)
        {
            nCursor = CURSOR_800;
        }
        else
        {
            nCursor = CURSOR_LARGE;
        }
        SetCursor(LoadCursor(hInstance, (LPCTSTR)nCursor));
    }
}

// PC 0x0051CEA0
void CGuiMouseInfo::Update(const CActionTrigger* pTrigger)
{
    float fScaleX = 1.0f / g_ScrXScale;
    float fScaleY = 1.0f / g_ScrYScale;
    POINT cPoint;
    WINDOWINFO cInfo;
    GetCursorPos(&cPoint);
    GetWindowInfo(g_hWnd, &cInfo);
    MouseXold = MouseX;
    MouseYold = MouseY;
    MouseX = cPoint.x - cInfo.rcClient.left;
    MouseY = cPoint.y - cInfo.rcClient.top;
    m_nX = (int)(MouseX * fScaleX);
    m_nY = (int)(MouseY * fScaleY);
    if (m_nCursor == 0 && WindowActive && !g_pAppBase->GetGamePaused())
    {
        SetCursorPos(m_nLastX, m_nLastY);
    }

    m_nReleaseEvents = 0;
    m_nMouseEvents = 0;
    if (MouseX != MouseXold || MouseY != MouseYold)
    {
        g_pAppBase->ResetIdleTime();
        m_bMouseEnter = TRUE;
    }
    if (pTrigger != NULL)
    {
        for (int nButton = 0; nButton <= LAST_MOUSE_BUTTON; nButton++)
        {
            switch (pTrigger[nButton].m_nState)
            {
            case 1:
                m_nMouseEvents |= 1 << nButton;
                break;
            case 2:
                m_nReleaseEvents |= 1 << nButton;
                break;
            case 3:
                m_nButtons |= 1 << nButton;
                break;
            }
        }
        m_nWheel = pTrigger[GUIACTION_WHEEL_UP].m_nState + pTrigger[GUIACTION_WHEEL_DOWN].m_nState;
        if (m_nWheel)
        {
            m_bWheelEvent = TRUE;
        }

        CXbInput* pInput = &g_pAppBase->m_cXbInput;
        m_nButtonEvent = 0;
        if ((pInput->m_aKeyState[DIK_LSHIFT] | pInput->m_aKeyState[DIK_RSHIFT]) & 0x80)
        {
            m_nButtonEvent = 1;
        }
        if ((pInput->m_aKeyState[DIK_LCONTROL] | pInput->m_aKeyState[DIK_RCONTROL]) & 0x80)
        {
            m_nButtonEvent |= 2;
        }
        if ((pInput->m_aKeyState[DIK_LMENU] | pInput->m_aKeyState[DIK_RMENU]) & 0x80)
        {
            m_nButtonEvent |= 4;
        }
    }

    if (m_nMouseEvents | m_nReleaseEvents)
    {
        if (g_pMouseCapture != NULL)
        {
            m_pMouseOver = g_pMouseCapture->AsCGuiPanel();
        }
        else
        {
            g_pAppBase->GetGuiManager()->HitCheckMouse(m_nX, m_nY, (CGuiPanel**)&m_pMouseOver);
        }
    }
}

//
// PC 0x0051C290
void CGuiMouseInfo::GetGUILocalCoords(CGuiObject* pObject, int& nX, int& nY)
{
    if (pObject != NULL)
    {
        if (pObject->AsCGuiControl() != NULL)
        {
            GetGUILocalCoords(pObject->AsCGuiControl()->GetParent(), nX, nY);
        }
        nX -= pObject->m_cExtent.m_nLeft;
        nY -= pObject->m_cExtent.m_nTop;
    }
}
// PC 0x0051C2E0
void CGuiMouseInfo::ShowMouseCursor()
{
    while (ShowCursor(TRUE) < 0)
    {
    }
    HINSTANCE hInstance = GetModuleHandle(NULL);
    int nCursor;
    if (RenderSystem::r_settings.m_nHeight <= 480)
    {
        nCursor = CURSOR_480;
    }
    else if (RenderSystem::r_settings.m_nHeight <= 600)
    {
        nCursor = CURSOR_600;
    }
    else if (RenderSystem::r_settings.m_nHeight <= 800 && RenderSystem::r_settings.m_nWidth != 1152)
    {
        nCursor = CURSOR_800;
    }
    else
    {
        nCursor = CURSOR_LARGE;
    }
    SetCursor(LoadCursor(hInstance, (LPCTSTR)nCursor));
}

// PC 0x0051C370
void CGuiMouseInfo::HideMouseCursor()
{
    while (ShowCursor(FALSE) >= 0)
    {
    }
}

void CGuiMouseInfo::SetMouseCursorImage(CExoString sImage, int nDeltaX, int nDeltaY)
{
    if (m_pCursor != NULL)
    {
        m_pCursor->GetParams().SetFillImage(sImage);
        m_pCursor->GetParams().SetFillMode(GUI_BORDER_FILL_MODE_STRETCH);
        m_pCursor->GetParams().m_bRoundTilesX = TRUE;
        m_pCursor->GetParams().m_bRoundTilesY = TRUE;
        m_nDeltaX = nDeltaX;
        m_nDeltaY = nDeltaY;
    }
}

int CGuiMouseInfo::GetMouseTags(CExoString* psTags, int nMaxTags)
{
    if (m_pMouseOver == NULL)
    {
        return 0;
    }
    m_psTags = psTags;
    m_nTags = 0;
    m_nMaxTags = nMaxTags;
    m_nX = (int)(MouseX / g_ScrXScale);
    m_nY = (int)(MouseY / g_ScrYScale);
    g_pAppBase->GetGuiManager()->HitCheckMouse(m_nX, m_nY, NULL);
    m_psTags = NULL;
    return m_nTags;
}

CGuiObject* CGuiMouseInfo::g_pMouseCapture;
int g_ltiKeyDown = 0;

const unsigned char CGuiPanel::LEAVE_ME_ALONE = 0;
const unsigned char CGuiPanel::REMOVE_ME = 1;
const unsigned char CGuiPanel::DELETE_ME = 2;
const unsigned char CGuiManager::MARGIN_NTSC_VERTICAL = 36;
const unsigned char CGuiManager::MARGIN_NTSC_HORIZONTAL = 48;
CExoString CGuiManager::FULLSCREEN_BGS[GUI_FULLSCREEN_BG_COUNT] =
{
    "800x600back",
    "800x600store",
    "800x600pazaak",
    "800x600map",
    "800x600comp"
};
CGuiMouseInfo CGuiManager::m_MouseInfo;

BOOL g_ltiShowHud = TRUE;
