///////////////////////////////////////////////////////////////////////////////
//  cguicontrol.cpp
//
//  The controls the interface panels are built of.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "resgff.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurgui.h"
#include "Lti/RenderSystem.h"
#include "cguimanager.h"

extern int doframebuffer;

float CGuiListBox::m_fArrowAlpha = 1.0f;
float CGuiListBox::m_fArrowAlphaPulseTime = 0.75f;
bool CGuiListBox::m_bArrowAlphaPulseUp;

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x00522D00
CGuiNavigable::CGuiNavigable()
{
    for (int nDirection = 0; nDirection < GUI_NAVIGATE_DIRECTIONS; ++nDirection)
    {
        m_apMoveToControl[nDirection] = NULL;
    }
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

// PC 0x00524120
void CGuiNavigable::HandleInputEvent(int nEvent, long nParam)
{
    if (nParam == 1 || nParam == -1)
    {
        CGuiControl* pControl = NULL;

        switch (nEvent)
        {
        case GUIEVENT_DOWN:
            pControl = GetNextValidControl(GUI_NAVIGATE_DOWN);
            break;
        case GUIEVENT_UP:
            pControl = GetNextValidControl(GUI_NAVIGATE_UP);
            break;
        case GUIEVENT_LEFT:
            pControl = GetNextValidControl(GUI_NAVIGATE_LEFT);
            break;
        case GUIEVENT_RIGHT:
            pControl = GetNextValidControl(GUI_NAVIGATE_RIGHT);
            break;
        }
        if (pControl && m_pParent)
        {
            m_pParent->SetActiveControl(pControl, TRUE);
        }
    }
    CGuiControl::HandleInputEvent(nEvent, nParam);
}

// PC 0x0051E880
CGuiControl* CGuiNavigable::GetNextValidControl(int nDirection)
{
    CGuiControl* pControl = m_apMoveToControl[nDirection];
    while (pControl)
    {
        if (pControl->GetEnabled())
        {
            break;
        }
        pControl = pControl->GetNextValidControl(nDirection);
        if (pControl == this)
        {
            break;
        }
    }
    return pControl;
}
// PC 0x00520750
void CGuiNavigable::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    CResStruct cMoveTo;
    int bSuccess;

    if (pGFF->GetStructFromStruct(&cMoveTo, &cStruct, "MOVETO"))
    {
        m_apMoveToControl[GUI_NAVIGATE_LEFT] =
            (CGuiControl*)pGFF->ReadFieldINT(&cMoveTo, "LEFT", bSuccess, 0);
        m_apMoveToControl[GUI_NAVIGATE_RIGHT] =
            (CGuiControl*)pGFF->ReadFieldINT(&cMoveTo, "RIGHT", bSuccess, 0);
        m_apMoveToControl[GUI_NAVIGATE_UP] =
            (CGuiControl*)pGFF->ReadFieldINT(&cMoveTo, "UP", bSuccess, 0);
        m_apMoveToControl[GUI_NAVIGATE_DOWN] =
            (CGuiControl*)pGFF->ReadFieldINT(&cMoveTo, "DOWN", bSuccess, 0);
    }
    CGuiControl::Load(pGFF, cStruct);
}

// PC 0x00520810
CGuiControl::~CGuiControl()
{
    if (m_pParent)
    {
        if (m_pParent->m_pMouseCapture == this)
        {
            m_pParent->ReleaseMouse(this);
        }
        if (m_pParent->m_pMouseOver == this)
        {
            m_pParent->m_pMouseOver = NULL;
        }
    }
}

// PC 0x00521E70
CGuiControl::CGuiControl()
{
    m_pParent = NULL;
    m_bActive = FALSE;
    m_bEnabled = TRUE;
    m_bIgnoreMouse = FALSE;
    m_bMouseClicks = TRUE;
    m_bHilightOnOver = TRUE;
    m_bSelectable = FALSE;
    m_nUserData = 0;
    m_nClickSound = 0;
    m_nID = -1;
    m_nFocusSound = 4;
    // [INFERRED] The exception map guards the event scheduler here: a call that folded away. Form: the destructor's.
    if (m_pParent)
    {
        m_pParent->ReleaseMouse(this);
    }
}

// PC 0x00521F30
void CGuiControl::AddEvent(int nEvent, CGuiObject* pObject,
                           PFNGUIEVENT pHandler)
{
    int nEventCount = m_lEvents.num;
    for (int i = 0; i < nEventCount; i++)
    {
        CGuiControlEvent* pEvent = &m_lEvents[i];

        if (pEvent->m_nEvent == nEvent)
        {
            if (pHandler)
            {
                pEvent->m_pObject = pObject;
                pEvent->m_pHandler = pHandler;
            }
            else
            {
                m_lEvents.DelIndex(i);
            }
            return;
        }
    }

    if (pHandler)
    {
        CGuiControlEvent cEvent;

        cEvent.m_nEvent = nEvent;
        cEvent.m_pHandler = pHandler;
        cEvent.m_pObject = pObject;
        m_lEvents.Add(cEvent);
    }
}
// PC 0x005208B0
int CGuiControl::GetEvent(int nEvent, CGuiObject** ppObject,
                          PFNGUIEVENT* ppHandler)
{
    int nEventCount = m_lEvents.num;
    for (int i = 0; i < nEventCount; i++)
    {
        CGuiControlEvent* pEvent = &m_lEvents[i];

        if (pEvent->m_nEvent == nEvent)
        {
            if (ppObject)
            {
                *ppObject = pEvent->m_pObject;
            }
            if (ppHandler)
            {
                *ppHandler = pEvent->m_pHandler;
            }
            return TRUE;
        }
    }
    if (ppObject)
    {
        *ppObject = NULL;
    }
    if (ppHandler)
    {
        *ppHandler = NULL;
    }
    return FALSE;
}

// PC 0x00522D50
void CGuiControl::HandleInputEvent(int nEvent, long nParam)
{
    CGuiMouseInfo* pMouse = (CGuiMouseInfo*)nParam;

    if (nParam)
    {
        switch (nEvent)
        {
        case GUIEVENT_ACTIVE_ON:
            SetActive(TRUE);
            break;
        case GUIEVENT_ACTIVE_OFF:
            SetActive(FALSE);
            break;
        case GUIEVENT_SELECT:
            if (m_bSelectable)
            {
                if (m_pParent)
                {
                    m_pParent->SetActiveControl(this, TRUE);
                }
                else
                {
                    SetActive(TRUE);
                }
            }
            break;
        }
    }
    if (nEvent >= GUIEVENT_MOUSE_FIRST && nEvent <= GUIEVENT_MOUSE_LAST &&
             m_pParent)
    {
        CGuiObject* pCapture = m_pParent->m_pMouseCapture;
        CGuiControl* pControl = pCapture ? pCapture->AsCGuiControl() : NULL;
        if (pControl)
        {
            if (nEvent == GUIEVENT_MOUSE_UP && m_bMouseClicks)
            {
                m_pParent->ReleaseMouse(this);
                int nX = pMouse->m_nX;
                int nY = pMouse->m_nY;
                if (AsScrollBar())
                {
                    pMouse->GetGUILocalCoords(m_pParent->AsCGuiControl()->GetParent(), nX, nY);
                }
                else
                {
                    pMouse->GetGUILocalCoords(m_pParent, nX, nY);
                }
                if (HitCheckMouse(nX, nY))
                {
                    HandleInputEvent(GUIEVENT_SELECT, nParam);
                }
                else
                {
                    if (m_pParent->AsCGuiControl())
                    {
                        nX = pMouse->m_nX;
                        nY = pMouse->m_nY;
                        pMouse->GetGUILocalCoords(
                            m_pParent->AsCGuiControl()->GetParent(), nX, nY);
                        m_pParent->AsCGuiControl()->HitCheckMouse(nX, nY);
                    }
                    m_pParent->HandleInputEvent(GUIEVENT_MOUSE_ENTER, nParam);
                }
            }
        }
        else if (nEvent == GUIEVENT_MOUSE_ENTER)
        {
            if (m_bHilightOnOver)
            {
                if (m_pParent->AsCGuiListBox() &&
                    m_pParent->AsCGuiListBox()->m_bMouseScrolling)
                {
                    if (m_pParent->AsCGuiListBox()->IsControlFullyInView(this))
                    {
                        m_pParent->SetActiveControl(this, TRUE);
                    }
                }
                else
                {
                    if (m_pParent->AsCGuiListBox())
                    {
                        m_pParent->AsCGuiListBox()->m_bMouseSelecting = TRUE;
                    }
                    m_pParent->SetActiveControl(this, TRUE);
                    if (m_pParent->AsCGuiListBox())
                    {
                        m_pParent->AsCGuiListBox()->m_bMouseSelecting = FALSE;
                    }
                }
            }
        }
        else if (nEvent == GUIEVENT_MOUSE_DOWN && m_bMouseClicks)
        {
            if (m_pParent->AsCGuiListBox() &&
                m_pParent->AsCGuiListBox()->m_bMouseScrolling)
            {
                if (m_pParent->AsCGuiListBox()->IsControlFullyInView(this))
                {
                    m_pParent->CaptureMouse(this);
                }
                return;
            }
            if (AsCGuiListBox() && AsCGuiListBox()->m_bMouseScrolling)
            {
                if (AsCGuiListBox()->IsControlFullyInView(this))
                {
                    m_pParent->CaptureMouse(this);
                }
                return;
            }
            m_pParent->CaptureMouse(this);
        }
    }

    int nEventCount = m_lEvents.num;
    for (int i = 0; i < nEventCount; i++)
    {
        CGuiControlEvent* pEvent = &m_lEvents[i];
        if (pEvent->m_nEvent == nEvent && pEvent->m_pHandler != NULL)
        {
            m_nEvent = nEvent;
            m_nEventParam = nParam;
            (pEvent->m_pObject->*pEvent->m_pHandler)(this, nParam);
            return;
        }
    }
}

// PC 0x0051E8B0
void CGuiControl::Draw(float fElapsed)
{
    Update(fElapsed);
}
// PC 0x0051E8C0
void CGuiControl::Update(float fElapsed)
{
    m_cEventScheduler.Update(this, fElapsed);
}

// PC 0x0051E8E0
CGuiObject* CGuiControl::HitCheckMouse(int nX, int nY)
{
    if (CGuiManager::m_MouseInfo.m_psTags)
    {
        return CGuiObject::HitCheckMouse(nX, nY);
    }
    if (m_bIgnoreMouse)
    {
        return NULL;
    }
    return CGuiObject::HitCheckMouse(nX, nY);
}
// PC 0x0051E900
void CGuiControl::Load(CGuiObject* pParent, CResGFF* pGFF,
                       CResStruct& cStruct, const CExoString& sName)
{
    CResStruct cChild;

    m_pParent = pParent;
    if (pGFF->GetStructFromStruct(&cChild, &cStruct, (char*)sName.CStr()))
    {
        Load(pGFF, cChild);
    }
}
// PC 0x0051E950
void CGuiControl::Load(CGuiObject* pParent, CResGFF* pGFF,
                       CResList& lControls, const CExoString& sName)
{
    CResStruct cStruct;
    int bSuccess;

    m_pParent = pParent;
    int nCount = pGFF->GetListCount(&lControls);
    CExoString sTag;
    for (int i = 0; i < nCount; i++)
    {
        pGFF->GetListElement(&cStruct, &lControls, i);
        sTag = pGFF->ReadFieldCExoString(&cStruct, "TAG", bSuccess, "");
        if (sTag == sName)
        {
            Load(pGFF, cStruct);
            break;
        }
    }
}

// PC 0x0051EA70
void CGuiControl::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;

    m_cExtent.Load(pGFF, cStruct);
    SetExtent(m_cExtent);
    m_nID = pGFF->ReadFieldINT(&cStruct, "ID", bSuccess, -1);
    m_b6VertexPoly = pGFF->ReadFieldBYTE(&cStruct, "Obj_6VertexPoly", bSuccess, 0);
}

// PC 0x0051EAD0
void CGuiLabel::Initialize(const CGuiExtent& cExtent,
                           const CGuiTextParams& cText,
                           const CGuiBorderParams& cBorder)
{
    m_cExtent = cExtent;
    m_cBorder.Initialize(m_cExtent, cBorder);
    CGuiExtent cInner = m_cBorder.GetInnerExtent();
    m_cText.Initialize(cInner, cText);
    m_bIgnoreMouse = TRUE;
    m_bMouseClicks = FALSE;
    m_bHilightOnOver = FALSE;
    m_bSelectable = FALSE;
}
// PC 0x0051EB40
void CGuiLabel::Initialize(const CGuiExtent& cExtent, CGuiLabel* pProto)
{
    Initialize(cExtent, pProto->m_cText.m_cParams, pProto->m_cBorder.m_cParams);
}
// PC 0x0051EB60
void CGuiLabel::Draw(float fElapsed)
{
    Update(fElapsed);
    m_cBorder.Draw(fElapsed);
    m_cText.Draw(fElapsed);
}
// PC 0x0051EBA0
void CGuiLabel::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    m_cText.Load(pGFF, cStruct, "TEXT");
    m_cBorder.Load(pGFF, cStruct, "BORDER");
    CGuiControl::Load(pGFF, cStruct);
}
// PC 0x0051EC60
void CGuiLabel::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    m_cBorder.SetExtent(m_cExtent);
    CGuiExtent cInner = m_cBorder.GetInnerExtent();
    m_cText.SetExtent(cInner);
}
// PC 0x00521FE0
void CGuiLabelHilight::Initialize(const CGuiExtent& cExtent,
                                  const CGuiTextParams& cText,
                                  const CGuiBorderParams& cBorder,
                                  const CGuiBorderParams& cHilite)
{
    m_cExtent = cExtent;
    m_cBorder.Initialize(m_cExtent, cBorder);
    m_cHilite.Initialize(m_cExtent, cHilite);
    CGuiExtent cInner = CGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                                 m_cHilite.GetInnerExtent());
    m_cText.Initialize(cInner, cText);
    m_bIgnoreMouse = FALSE;
    m_bMouseClicks = TRUE;
    m_bHilightOnOver = TRUE;
    m_bSelectable = FALSE;
}
// PC 0x0051ECC0
void CGuiLabelHilight::Initialize(const CGuiExtent& cExtent,
                                  CGuiLabelHilight* pProto)
{
    Initialize(cExtent, pProto->m_cText.m_cParams,
               pProto->m_cBorder.m_cParams, pProto->m_cHilite.m_cParams);
}
// PC 0x0051ECF0
void CGuiLabelHilight::Draw(float fElapsed)
{
    Update(fElapsed);
    if (m_bActive)
    {
        m_cHilite.Draw(fElapsed);
    }
    else
    {
        m_cBorder.Draw(fElapsed);
    }
    m_cText.Draw(fElapsed);
}
// PC 0x0051ED50
void CGuiLabelHilight::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    m_cBorder.SetExtent(m_cExtent);
    m_cHilite.SetExtent(m_cExtent);
    CGuiExtent cInner = CGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                                 m_cHilite.GetInnerExtent());
    m_cText.SetExtent(cInner);
}
// PC 0x0051EDF0
void CGuiLabelHilight::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    m_cHilite.Load(pGFF, cStruct, "HILIGHT");
    CGuiLabel::Load(pGFF, cStruct);
}
// PC 0x0051EE70
void CGuiButton::Initialize(const CGuiExtent& cExtent,
                            const CGuiTextParams& cText,
                            const CGuiBorderParams& cBorder,
                            const CGuiBorderParams& cHilite)
{
    m_cExtent = cExtent;
    m_cBorder.Initialize(m_cExtent, cBorder);
    m_cHilite.Initialize(m_cExtent, cHilite);
    CGuiExtent cBorderInner = m_cBorder.GetInnerExtent();
    CGuiExtent cHiliteInner = m_cHilite.GetInnerExtent();
    CGuiExtent cInner = CGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                                 m_cHilite.GetInnerExtent());
    m_cText.Initialize(cInner, cText);
}
// PC 0x0051EF20
void CGuiButton::Initialize(const CGuiExtent& cExtent, CGuiButton* pProto)
{
    Initialize(cExtent, pProto->m_cText.m_cParams,
               pProto->m_cBorder.m_cParams, pProto->m_cHilite.m_cParams);
}
// PC 0x0051EF50
void CGuiButton::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    m_cBorder.SetExtent(cExtent);
    m_cHilite.SetExtent(cExtent);
    m_cText.SetExtent(CGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                               m_cHilite.GetInnerExtent()));
}
// PC 0x00520950
void CGuiButton::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    m_cBorder.Load(pGFF, cStruct, "BORDER");
    m_cHilite.Load(pGFF, cStruct, "HILIGHT");
    m_cText.Load(pGFF, cStruct, "TEXT");
    CGuiNavigable::Load(pGFF, cStruct);
}
// PC 0x0051EFE0
void CGuiButton::Draw(float fElapsed)
{
    Update(fElapsed);
    if (m_bActive)
    {
        m_cHilite.Draw(fElapsed);
    }
    else
    {
        m_cBorder.Draw(fElapsed);
    }
    m_cText.Draw(fElapsed);
}

// PC 0x005241C0
void CGuiButton::HandleInputEvent(int nEvent, long nParam)
{
    if (nParam)
    {
        switch (nEvent)
        {
            case GUIEVENT_MOUSE_CLICK:
                {
                    CGuiObject* pActivateObject;
                    PFNGUIEVENT pActivateHandler;
                    CGuiObject* pClickObject;
                    PFNGUIEVENT pClickHandler;
                    GetEvent(GUIEVENT_ACTIVATE, &pActivateObject, &pActivateHandler);
                    GetEvent(GUIEVENT_MOUSE_CLICK, &pClickObject, &pClickHandler);
                    if (!pClickObject || pClickObject != pActivateObject ||
                            pClickHandler != pActivateHandler)
                    {
                        break;
                    }
                }
            case GUIEVENT_ACTIVATE:
            case GUIEVENT_SELECT:
                if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) &&
                        m_pParent)
                {
                    CGuiManager* pManager = NULL;
                    if (m_pParent->AsCGuiPanel())
                    {
                        pManager = m_pParent->AsCGuiPanel()->GetManager();
                    }
                    else if (m_pParent->AsCGuiListBox())
                    {
                        pManager = m_pParent->AsCGuiListBox()->GetParent()->AsCGuiPanel()->GetManager();
                    }
                    else
                    {
                        EXOASSERTMSG(FALSE, "CGuiButton::HandleInputEvent - Afoot is a bad thing");
                    }
                    if (pManager)
                    {
                        pManager->PlayGuiSound(m_nClickSound);
                    }
                }
                break;
        }
    }
    CGuiNavigable::HandleInputEvent(nEvent, nParam);
}

// PC 0x005242D0
CGuiButtonToggle::CGuiButtonToggle()
{
    m_bIsSelected = FALSE;
    m_nToggleEvent = GUIEVENT_ACTIVATE;
    m_nClickSound = 0;
}
// PC 0x0051F040
void CGuiButtonToggle::Draw(float fElapsed)
{
    Update(fElapsed);
    if (m_bIsSelected)
    {
        if (m_bActive)
        {
            m_cToggleHilite.Draw(fElapsed);
        }
        else
        {
            m_cToggleBorder.Draw(fElapsed);
        }
    }
    else
    {
        if (m_bActive)
        {
            m_cHilite.Draw(fElapsed);
        }
        else
        {
            m_cBorder.Draw(fElapsed);
        }
    }
    m_cText.Draw(fElapsed);
}
// PC 0x0051F0E0
void CGuiButtonToggle::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    m_cBorder.SetExtent(cExtent);
    m_cHilite.SetExtent(cExtent);
    m_cToggleBorder.SetExtent(cExtent);
    m_cToggleHilite.SetExtent(cExtent);
    CGuiExtent cBorder = m_cBorder.GetInnerExtent();
    CGuiExtent cHilite = m_cHilite.GetInnerExtent();
    CGuiExtent cToggleBorder = m_cToggleBorder.GetInnerExtent();
    CGuiExtent cToggleHilite = m_cToggleHilite.GetInnerExtent();
    CGuiExtent::Intersection(CGuiExtent::Intersection(cBorder, cHilite),
            CGuiExtent::Intersection(cToggleBorder, cToggleHilite));
    m_cText.SetExtent(cExtent);
}
// PC 0x00520A50
void CGuiButtonToggle::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;

    m_cToggleBorder.Load(pGFF, cStruct, "SELECTED");
    m_cToggleHilite.Load(pGFF, cStruct, "HILIGHTSELECTED");
    m_bIsSelected = pGFF->ReadFieldBYTE(&cStruct, "ISSELECTED", bSuccess, 0);
    CGuiButton::Load(pGFF, cStruct);
}
// PC 0x0051F1E0
void CGuiButtonToggle::Initialize(const CGuiExtent& cExtent,
                                  const CGuiTextParams& cText,
                                  const CGuiBorderParams& cBorder,
                                  const CGuiBorderParams& cHilite,
                                  const CGuiBorderParams& cToggleBorder,
                                  const CGuiBorderParams& cToggleHilite)
{
    m_cExtent = cExtent;
    m_cBorder.Initialize(m_cExtent, cBorder);
    m_cHilite.Initialize(m_cExtent, cHilite);
    m_cToggleBorder.Initialize(m_cExtent, cToggleBorder);
    m_cToggleHilite.Initialize(m_cExtent, cToggleHilite);
    CGuiExtent cBorderExtent = m_cBorder.GetInnerExtent();
    CGuiExtent cHiliteExtent = m_cHilite.GetInnerExtent();
    CGuiExtent cToggleBorderExtent = m_cToggleBorder.GetInnerExtent();
    CGuiExtent cToggleHiliteExtent = m_cToggleHilite.GetInnerExtent();
    CGuiExtent cInner = CGuiExtent::Intersection(CGuiExtent::Intersection(cBorderExtent, cHiliteExtent),
            CGuiExtent::Intersection(cToggleBorderExtent, cToggleHiliteExtent));
    m_cText.Initialize(cInner, cText);
}
// PC 0x0051F300
void CGuiButtonToggle::Initialize(const CGuiExtent& cExtent,
                                  CGuiButtonToggle* pProto)
{
    Initialize(cExtent, pProto->m_cText.m_cParams,
               pProto->m_cBorder.m_cParams, pProto->m_cHilite.m_cParams,
               pProto->m_cToggleBorder.m_cParams,
               pProto->m_cToggleHilite.m_cParams);
}
// PC 0x005243D0
void CGuiButtonToggle::HandleInputEvent(int nEvent, long nParam)
{
    if (nParam && (nEvent == m_nToggleEvent || nEvent == GUIEVENT_SELECT))
    {
        m_bIsSelected = !m_bIsSelected;
    }
    CGuiButton::HandleInputEvent(nEvent, nParam);
}
// PC 0x00523060
CGuiSlider::CGuiSlider()
{
    m_nMaxValue = 0;
    m_nCurValue = 0;
    m_nSlideSound = 4;
    m_nDragOffset = -1;
}
// PC 0x0051F340
void CGuiSlider::Initialize(const CGuiExtent& cExtent,
                            const CGuiBorderParams& cBorder,
                            const CGuiBorderParams& cHilite,
                            const CResRef& cThumb)
{
    m_cExtent = cExtent;
    m_cBorder.Initialize(m_cExtent, cBorder);
    m_cHilite.Initialize(m_cExtent, cHilite);
    m_cThumb.Initialize(m_cExtent, cThumb);
    SetExtent(m_cExtent);
}
// PC 0x0051F3F0
void CGuiSlider::Initialize(const CGuiExtent& cExtent, CGuiSlider* pProto)
{
    Initialize(cExtent, pProto->m_cBorder.m_cParams,
               pProto->m_cHilite.m_cParams, pProto->m_cThumb.m_cParams.m_cImage);
}
// PC 0x0051F420
void CGuiSlider::SetExtent(const CGuiExtent& cExtent)
{
    CGuiExtent cThumb;

    m_cExtent = cExtent;
    m_cBorder.SetExtent(m_cExtent);
    m_cHilite.SetExtent(m_cExtent);
    cThumb = m_cThumb.GetImageExtent();
    if (m_nMaxValue > 0)
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            cThumb.m_nWidth = m_cExtent.m_nWidth;
            cThumb.m_nLeft = m_cExtent.m_nLeft;
            if (m_cExtent.m_nHeight > cThumb.m_nHeight)
            {
                cThumb.m_nTop = m_cExtent.m_nTop +
                    m_nCurValue * (m_cExtent.m_nHeight - cThumb.m_nHeight) / m_nMaxValue;
            }
            else
            {
                cThumb.m_nTop = 0;
                cThumb.m_nHeight = m_cExtent.m_nHeight;
            }
        }
        else
        {
            cThumb.m_nHeight = m_cExtent.m_nHeight;
            cThumb.m_nTop = m_cExtent.m_nTop;
            if (m_cExtent.m_nWidth > cThumb.m_nWidth)
            {
                cThumb.m_nLeft = m_cExtent.m_nLeft +
                    m_nCurValue * (m_cExtent.m_nWidth - cThumb.m_nWidth) / m_nMaxValue;
            }
            else
            {
                cThumb.m_nLeft = 0;
                cThumb.m_nWidth = m_cExtent.m_nWidth;
            }
        }
    }
    else
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            cThumb.m_nWidth = m_cExtent.m_nWidth;
            if (cThumb.m_nHeight >= m_cExtent.m_nHeight)
            {
                cThumb.m_nHeight = m_cExtent.m_nHeight;
            }
        }
        else
        {
            cThumb.m_nHeight = m_cExtent.m_nHeight;
            if (cThumb.m_nWidth >= m_cExtent.m_nWidth)
            {
                cThumb.m_nWidth = m_cExtent.m_nWidth;
            }
        }
        cThumb.m_nLeft = m_cExtent.m_nLeft;
        cThumb.m_nTop = m_cExtent.m_nTop;
    }
    m_cThumb.SetExtent(cThumb);
}
// PC 0x0051F570
void CGuiSlider::Draw(float fElapsed)
{
    Update(fElapsed);
    m_cBorder.Draw(fElapsed);
    m_cThumb.Draw(fElapsed);
}

// PC 0x00520B30
void CGuiSlider::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;

    m_cBorder.Load(pGFF, cStruct, "BORDER");
    m_cHilite.Load(pGFF, cStruct, "HILIGHT");
    m_cThumb.Load(pGFF, cStruct, "THUMB");
    SetMaxValue(pGFF->ReadFieldINT(&cStruct, "MAXVALUE", bSuccess, 0));
    SetCurValue(pGFF->ReadFieldINT(&cStruct, "CURVALUE", bSuccess, 0));
    CGuiNavigable::Load(pGFF, cStruct);
}

// PC 0x0051F5B0
void CGuiSlider::SetMaxValue(int nMaxValue)
{
    if (m_nMaxValue != nMaxValue && nMaxValue >= 0)
    {
        m_nMaxValue = nMaxValue;
        SetExtent(m_cExtent);
    }
}
// PC 0x0051F5E0
void CGuiSlider::SetCurValue(int nValue)
{
    if (nValue < 0)
    {
        nValue = 0;
    }
    else if (nValue > m_nMaxValue)
    {
        nValue = m_nMaxValue;
    }
    m_nCurValue = nValue;
    SetExtent(m_cExtent);
}

// PC 0x0051F610
int CGuiSlider::GetValueFromPosition(int nPosition)
{
    CGuiExtent cExtent = m_cExtent;
    CGuiExtent cThumb = m_cThumb.m_cExtent;

    if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
    {
        nPosition -= cExtent.m_nTop;
        if (nPosition > 0 && cThumb.m_nHeight < cExtent.m_nHeight)
        {
            if (nPosition < cExtent.m_nHeight - cThumb.m_nHeight)
            {
                return nPosition * m_nMaxValue / (cExtent.m_nHeight - cThumb.m_nHeight);
            }
            return m_nMaxValue;
        }
        return 0;
    }
    nPosition -= cExtent.m_nLeft;
    if (nPosition > 0 && cThumb.m_nWidth < cExtent.m_nWidth)
    {
        if (nPosition < cExtent.m_nWidth - cThumb.m_nWidth)
        {
            return nPosition * m_nMaxValue / (cExtent.m_nWidth - cThumb.m_nWidth);
        }
        return m_nMaxValue;
    }
    return 0;
}
// PC 0x00524410
void CGuiSlider::HandleInputEvent(int nEvent, long nParam)
{
    BOOL bChanged = FALSE;

    if (nEvent >= GUIEVENT_MOUSE_FIRST && nEvent <= GUIEVENT_MOUSE_LAST)
    {
        CGuiMouseInfo* pMouse = (CGuiMouseInfo*)nParam;
        int nX = pMouse->m_nX;
        int nY = pMouse->m_nY;
        pMouse->GetGUILocalCoords(m_pParent, nX, nY);

        CGuiObject* pCapture = m_pParent->m_pMouseCapture;
        if (pCapture && pCapture->AsCGuiControl() && m_nDragOffset >= 0)
        {
            if (nEvent == GUIEVENT_MOUSE_ENTER)
            {
                int nValue = m_nCurValue;
                int nNewValue;
                if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
                {
                    if (nX >= m_cExtent.m_nLeft - 30 &&
                        nX <= m_cExtent.m_nLeft + m_cExtent.m_nWidth + 30)
                    {
                        nNewValue = GetValueFromPosition(nY - m_nDragOffset);
                    }
                    else
                    {
                        nNewValue = m_nDragStartValue;
                    }
                    if (m_nCurValue != nNewValue)
                    {
                        SetCurValue(nNewValue);
                        bChanged = TRUE;
                    }
                }
                else
                {
                    if (nY >= m_cExtent.m_nTop - 30 &&
                        nY <= m_cExtent.m_nTop + m_cExtent.m_nHeight + 30)
                    {
                        nNewValue = GetValueFromPosition(nX - m_nDragOffset);
                    }
                    else
                    {
                        nNewValue = m_nDragStartValue;
                    }
                    if (m_nCurValue != nNewValue)
                    {
                        SetCurValue(nNewValue);
                        bChanged = TRUE;
                    }
                }
                if (m_nCurValue != nValue)
                {
                    m_pParent->HandleInputEvent(GUIEVENT_SLIDER_CHANGED, m_nCurValue);
                    CGuiControl::HandleInputEvent(GUIEVENT_SLIDER_CHANGED, m_nCurValue);
                }
            }
            else if (nEvent == GUIEVENT_MOUSE_UP)
            {
                m_nDragOffset = -1;
            }
        }
        else if (nEvent == GUIEVENT_MOUSE_WHEEL)
        {
            int nValue = m_nCurValue;
            SetCurValue(pMouse->m_nWheel + nValue);
            bChanged = nValue != m_nCurValue;
            pMouse->m_bWheelEvent = FALSE;
        }
        else if (nEvent == GUIEVENT_MOUSE_DOWN && m_cThumb.m_cExtent.Contains(nX, nY))
        {
            m_nDragStartValue = m_nCurValue;
            if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
            {
                m_nDragOffset = nY - m_cThumb.m_cExtent.m_nTop;
            }
            else
            {
                m_nDragOffset = nX - m_cThumb.m_cExtent.m_nLeft;
            }
            pMouse->m_bLeftClick = FALSE;
        }
    }
    else if (nParam == 1 || nParam == -1)
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            switch (nEvent)
            {
            case GUIEVENT_UP:
                bChanged = m_nCurValue != 0;
                SetCurValue(m_nCurValue - 1);
                break;
            case GUIEVENT_DOWN:
                bChanged = m_nCurValue != m_nMaxValue;
                SetCurValue(m_nCurValue + 1);
                break;
            }
        }
        else
        {
            switch (nEvent)
            {
            case GUIEVENT_LEFT:
                bChanged = m_nCurValue != 0;
                SetCurValue(m_nCurValue - 1);
                break;
            case GUIEVENT_RIGHT:
                bChanged = m_nCurValue != m_nMaxValue;
                SetCurValue(m_nCurValue + 1);
                break;
            }
        }
    }

    if (bChanged && m_pParent)
    {
        CGuiManager* pManager = NULL;
        if (m_pParent->AsCGuiPanel())
        {
            CGuiPanel* pPanel = m_pParent->AsCGuiPanel();
            pManager = pPanel->GetManager();
        }
        else if (m_pParent->AsCGuiListBox())
        {
            CGuiListBox* pListBox = m_pParent->AsCGuiListBox();
            CGuiPanel* pPanel = pListBox->m_pParent->AsCGuiPanel();
            pManager = pPanel->GetManager();
        }
        if (pManager)
        {
            pManager->PlayGuiSound(m_nSlideSound);
        }
    }
    CGuiNavigable::HandleInputEvent(nEvent, nParam);
}

// PC 0x00522080
CGuiProgressBar::CGuiProgressBar()
{
    m_bStartFromLeft = TRUE;
    m_nMaxValue = 0;
    m_nCurValue = 0;
}
// PC 0x0051F6C0
void CGuiProgressBar::Initialize(const CGuiExtent& cExtent,
                                 const CGuiBorderParams& cBorder,
                                 const CGuiBorderParams& cFill)
{
    m_cExtent = cExtent;
    m_cBorder.Initialize(m_cExtent, cBorder);
    m_cFill.Initialize(m_cExtent, cFill);
    SetExtent(m_cExtent);
    m_bIgnoreMouse = TRUE;
    m_bMouseClicks = FALSE;
    m_bHilightOnOver = FALSE;
    m_bSelectable = FALSE;
}
// PC 0x0051F720
void CGuiProgressBar::Initialize(const CGuiExtent& cExtent,
                                 CGuiProgressBar* pProto)
{
    Initialize(cExtent, pProto->m_cBorder.m_cParams, pProto->m_cFill.m_cParams);
}
// PC 0x0051F740
void CGuiProgressBar::SetExtent(const CGuiExtent& cExtent)
{
    SetExtent(cExtent, 0.0f);
}
// PC 0x0051F750
void CGuiProgressBar::SetExtent(const CGuiExtent& cExtent, float fTime)
{
    m_cExtent = cExtent;
    CGuiExtent cFill;
    m_cBorder.SetExtent(m_cExtent);
    cFill = m_cBorder.GetInnerExtent();
    if (m_nMaxValue > 0)
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            int nHeight = (int)((float)m_nCurValue / m_nMaxValue * cFill.m_nHeight);
            if (!m_bStartFromLeft)
            {
                cFill.m_nTop += cFill.m_nHeight - nHeight;
            }
            cFill.m_nHeight = nHeight;
        }
        else
        {
            int nWidth = (int)((float)m_nCurValue / m_nMaxValue * cFill.m_nWidth);
            if (!m_bStartFromLeft)
            {
                cFill.m_nLeft += cFill.m_nWidth - nWidth;
            }
            cFill.m_nWidth = nWidth;
        }
    }
    if (fTime == 0.0f)
    {
        m_cFill.SetExtent(cFill);
    }
    else
    {
        m_cFill.m_cEventScheduler.AddEventMove(m_cFill.m_cExtent, cFill, fTime,
                                               0.0f, GUI_EVENT_TYPE_APPEND);
    }
}
// PC 0x0051F8B0
void CGuiProgressBar::Draw(float fElapsed)
{
    Update(fElapsed);
    m_cBorder.Draw(fElapsed);
    m_cFill.Draw(fElapsed);
}

// PC 0x00520CA0
void CGuiProgressBar::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;

    m_cBorder.Load(pGFF, cStruct, "BORDER");
    m_cFill.Load(pGFF, cStruct, "PROGRESS");
    SetMaxValue(pGFF->ReadFieldINT(&cStruct, "MAXVALUE", bSuccess, 0));
    SetCurValue(pGFF->ReadFieldINT(&cStruct, "CURVALUE", bSuccess, 0), 0.0f);
    SetStartFromLeft(pGFF->ReadFieldBYTE(&cStruct, "STARTFROMLEFT", bSuccess, 1));
    CGuiControl::Load(pGFF, cStruct);
}

// PC 0x0051F8F0
void CGuiProgressBar::SetMaxValue(int nMaxValue)
{
    if (m_nMaxValue != nMaxValue && nMaxValue >= 0)
    {
        m_nMaxValue = nMaxValue;
        SetExtent(m_cExtent);
    }
}
// PC 0x0051F920
void CGuiProgressBar::SetCurValue(int nValue, float fTime)
{
    if (nValue < 0)
    {
        nValue = 0;
    }
    else if (nValue > m_nMaxValue)
    {
        nValue = m_nMaxValue;
    }
    if (m_nCurValue != nValue)
    {
        m_nCurValue = nValue;
        SetExtent(m_cExtent, fTime);
    }
}

void CGuiProgressBar::SetStartFromLeft(BOOL bStartFromLeft)
{
    if (m_bStartFromLeft != bStartFromLeft)
    {
        m_bStartFromLeft = bStartFromLeft;
        SetExtent(m_cExtent);
    }
}

void CGuiProgressBarReveal::SetExtent(const CGuiExtent& cExtent)
{
    CGuiExtent cFill = cExtent;
    cFill.m_nLeft = 0;
    cFill.m_nTop = 0;

    m_cExtent = cExtent;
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

void CGuiProgressBarReveal::Draw(float fElapsed)
{
    Update(fElapsed);
    m_cBorder.Draw(fElapsed);
    if (AurGUISetupViewport(m_cStartExtent.m_nLeft, m_cStartExtent.m_nTop, m_cStartExtent.m_nWidth, m_cStartExtent.m_nHeight,
                            CGuiDrawable::NO_COLOURING, false, 1.0f) != 0)
    {
        m_cFill.Draw(fElapsed);
        AurGUICloseViewport();
    }
}

// PC 0x00522180
CGuiScrollBar::CGuiScrollBar()
{
    m_bDrawMode = 0;
    m_bHilightOnOver = FALSE;
    m_nMaxValue = 0;
    m_nCurValue = 0;
    m_nVisibleValue = 0;
    m_nTopValue = 0;
    SetMaxValue(0);
}
// PC 0x0051F960
void CGuiScrollBar::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    AurMakeCurrent();
    CGuiExtent cArrow = m_cArrow.GetImageExtent();
    CGuiExtent cBorder;
    CGuiExtent cThumb;

    int nArrowHeight = cArrow.m_nHeight < cExtent.m_nWidth ?
                       cArrow.m_nHeight : cExtent.m_nWidth;
    cArrow.m_nHeight = nArrowHeight;
    if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
    {
        if (2 * cArrow.m_nHeight > m_cExtent.m_nHeight)
        {
            cArrow.m_nHeight = m_cExtent.m_nHeight / 2;
        }
        if (cArrow.m_nWidth < m_cExtent.m_nWidth)
        {
            cArrow.m_nLeft = m_cExtent.m_nLeft +
                             (m_cExtent.m_nWidth - cArrow.m_nWidth) / 2;
        }
        else
        {
            cArrow.m_nLeft = m_cExtent.m_nLeft;
            cArrow.m_nWidth = m_cExtent.m_nWidth;
        }
        m_cArrow.SetExtent(cArrow);
        cBorder.m_nTop = cArrow.m_nHeight + m_cExtent.m_nTop;
        cBorder.m_nHeight = m_cExtent.m_nHeight - 2 * cArrow.m_nHeight;
        cBorder.m_nWidth = m_cExtent.m_nWidth / 3 + m_cExtent.m_nWidth / 5;
        cBorder.m_nLeft = m_cExtent.m_nLeft + m_cExtent.m_nWidth / 2 -
                          cBorder.m_nWidth / 2;
    }
    else
    {
        if (2 * cArrow.m_nWidth > m_cExtent.m_nWidth)
        {
            cArrow.m_nWidth = m_cExtent.m_nWidth / 2;
        }
        if (nArrowHeight < m_cExtent.m_nHeight)
        {
            cArrow.m_nTop = m_cExtent.m_nTop +
                            (m_cExtent.m_nHeight - nArrowHeight) / 2;
        }
        else
        {
            cArrow.m_nTop = m_cExtent.m_nTop;
            cArrow.m_nHeight = m_cExtent.m_nHeight;
        }
        m_cArrow.SetExtent(cArrow);
        cBorder.m_nLeft = cArrow.m_nWidth + m_cExtent.m_nLeft;
        cBorder.m_nTop = m_cExtent.m_nTop;
        cBorder.m_nWidth = m_cExtent.m_nWidth - 2 * cArrow.m_nWidth;
        cBorder.m_nHeight = m_cExtent.m_nHeight;
    }
    m_cBorder.SetExtent(cBorder);
    CGuiExtent cInner = m_cBorder.GetInnerExtent();
    if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
    {
        cThumb.m_nWidth = cInner.m_nWidth;
        cThumb.m_nLeft = cInner.m_nLeft;
        if (m_nMaxValue > 0)
        {
            cThumb.m_nHeight = (int)((float)m_nVisibleValue /
                                     (m_nMaxValue + m_nVisibleValue) *
                                     cInner.m_nHeight);
            cThumb.m_nTop = cInner.m_nTop + m_nCurValue *
                            (cInner.m_nHeight - cThumb.m_nHeight) / m_nMaxValue;
        }
        else
        {
            cThumb.m_nHeight = cInner.m_nHeight;
            cThumb.m_nTop = cInner.m_nTop;
        }
    }
    else
    {
        cThumb.m_nHeight = cInner.m_nHeight;
        cThumb.m_nTop = cInner.m_nTop;
        if (m_nMaxValue != 0)
        {
            cThumb.m_nWidth = (int)((float)m_nVisibleValue /
                                    (m_nMaxValue + m_nVisibleValue) *
                                    cInner.m_nWidth);
            cThumb.m_nLeft = cInner.m_nLeft + m_nCurValue *
                             (cInner.m_nWidth - cThumb.m_nWidth) / m_nMaxValue;
        }
        else
        {
            cThumb.m_nWidth = cInner.m_nWidth;
            cThumb.m_nLeft = cInner.m_nLeft;
        }
    }
    m_cThumb.SetExtent(cThumb);
}
// PC 0x0051FC40
BOOL CGuiScrollBar::GetTopArrowOn()
{
    return m_nMaxValue > 0 && m_nTopValue >= 1;
}
// PC 0x0051FC60
BOOL CGuiScrollBar::GetBottomArrowOn()
{
    return m_nMaxValue > 0 && m_nTopValue < m_nMaxValue;
}
// PC 0x0051FC80
void CGuiScrollBar::Draw(float fElapsed)
{
    Update(fElapsed);

    int bDrawTopArrow = FALSE;
    int bDrawBottomArrow = FALSE;
    switch (m_bDrawMode)
    {
    case 0:
        m_cBorder.Draw(fElapsed);
        m_cThumb.Draw(fElapsed);
        bDrawTopArrow = TRUE;
        bDrawBottomArrow = TRUE;
        break;
    case 1:
        bDrawTopArrow = m_nMaxValue > 0 && m_nTopValue >= 1;
        if (m_nMaxValue > 0 && m_nTopValue < m_nMaxValue)
        {
            bDrawBottomArrow = TRUE;
        }
        else
        {
            bDrawBottomArrow = FALSE;
        }
        break;
    }

    CGuiExtent cArrow = m_cArrow.m_cExtent;
    if (bDrawTopArrow)
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            cArrow.m_nTop = m_cExtent.m_nTop;
        }
        else
        {
            cArrow.m_nLeft = m_cExtent.m_nLeft;
        }
        CGuiImageParams& cParams = m_cArrow.m_cParams;
        cParams.SetFlipStyle(GUI_IMAGE_DRAW_STYLE_NORMAL);
        m_cArrow.SetExtent(cArrow);
        m_cArrow.Draw(fElapsed);
    }
    if (bDrawBottomArrow)
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            cArrow.m_nTop = m_cExtent.GetBottom() - cArrow.m_nHeight;
            m_cArrow.m_cParams.SetFlipStyle(GUI_IMAGE_DRAW_STYLE_FLIP_VERTICAL);
        }
        else
        {
            cArrow.m_nLeft = m_cExtent.GetRight() - cArrow.m_nWidth;
            m_cArrow.m_cParams.SetFlipStyle(GUI_IMAGE_DRAW_STYLE_FLIP_HORIZONTAL);
        }
        m_cArrow.SetExtent(cArrow);
        m_cArrow.Draw(fElapsed);
    }
}

// PC 0x0051FDE0
void CGuiScrollBar::SetMaxValue(int nMaxValue, unsigned char bScrollOnly)
{
    if (m_nMaxValue != nMaxValue && nMaxValue >= 0)
    {
        m_nMaxValue = nMaxValue;
        m_bScrollOnly = bScrollOnly;
        SetExtent(m_cExtent);
    }
}

// PC 0x0051FE20
void CGuiScrollBar::SetCurValue(int nValue)
{
    if (nValue < 0)
    {
        nValue = 0;
    }
    else if (nValue > m_nMaxValue)
    {
        nValue = m_nMaxValue;
    }
    m_nCurValue = nValue;
    SetExtent(m_cExtent);
}
// PC 0x0051FE50
void CGuiScrollBar::SetVisibleValue(int nValue)
{
    if (m_nVisibleValue != nValue)
    {
        if (nValue < 0 || (nValue == 0 && m_nMaxValue != 0))
        {
            m_nVisibleValue = 1;
        }
        else
        {
            m_nVisibleValue = nValue;
        }
    }
    SetExtent(m_cExtent);
}
// PC 0x0051FE90
void CGuiScrollBar::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;

    m_cBorder.Load(pGFF, cStruct, "BORDER");
    m_cArrow.Load(pGFF, cStruct, "DIR");
    m_cThumb.Load(pGFF, cStruct, "THUMB");
    SetMaxValue(pGFF->ReadFieldINT(&cStruct, "MAXVALUE", bSuccess, 0));
    SetCurValue(pGFF->ReadFieldINT(&cStruct, "CURVALUE", bSuccess, 0));
    SetVisibleValue(pGFF->ReadFieldINT(&cStruct, "VISIBLEVALUE", bSuccess, 0));
    m_bDrawMode = pGFF->ReadFieldBYTE(&cStruct, "DRAWMODE", bSuccess, 0);
    CGuiControl::Load(pGFF, cStruct);
}
// PC 0x00520060
void CGuiScrollBar::Initialize(const CGuiExtent& cExtent,
                               const CGuiBorderParams& cBorder,
                               const CResRef& cArrow, const CResRef& cThumb)
{
    m_cExtent = cExtent;
    m_cBorder.Initialize(m_cExtent, cBorder);
    CGuiImageParams cParams(CResRef(), FALSE, 0, 0.0f,
                            CGuiImageParams::ALIGNMENT_DEFAULT, 1.0f,
                            Vector(1.0f, 1.0f, 1.0f));
    cParams.SetImage(cArrow, FALSE);
    m_cArrow.Initialize(m_cExtent, cParams);
    cParams.SetImage(cThumb, FALSE);
    m_cThumb.Initialize(m_cExtent, cParams);
    SetExtent(m_cExtent);
}
// PC 0x00520140
void CGuiScrollBar::Initialize(const CGuiExtent& cExtent,
                               CGuiScrollBar* pProto)
{
    Initialize(cExtent, pProto->m_cBorder.m_cParams,
               pProto->m_cArrow.m_cParams.m_cImage,
               pProto->m_cThumb.m_cParams.m_cImage);
}
// PC 0x00520170
int CGuiScrollBar::GetValueFromPosition(int nPosition)
{
    CGuiExtent cExtent = m_cExtent;
    CGuiExtent cThumb = m_cThumb.m_cExtent;
    CGuiExtent cArrow = m_cArrow.m_cExtent;

    if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
    {
        int nStart = max(0, cExtent.m_nTop + cArrow.m_nHeight);
        int nRange = max(1, cExtent.m_nHeight - 2 * cArrow.m_nHeight - cThumb.m_nHeight);
        int nOffset = nPosition - nStart;
        if (nOffset > 0 && nRange > 1)
        {
            if (nOffset < nRange)
            {
                return nOffset * m_nMaxValue / nRange;
            }
            return m_nMaxValue;
        }
        return 0;
    }
    int nStart = max(0, cExtent.m_nLeft + cArrow.m_nWidth);
    int nRange = max(1, cExtent.m_nWidth - 2 * cArrow.m_nWidth - cThumb.m_nWidth);
    int nOffset = nPosition - nStart;
    if (nOffset > 0 && nRange > 1)
    {
        if (nOffset < nRange)
        {
            return nOffset * m_nMaxValue / nRange;
        }
        return m_nMaxValue;
    }
    return 0;
}

// PC 0x005231A0
void CGuiScrollBar::HandleInputEvent(int nEvent, long nParam)
{
    if (!m_bEnabled)
    {
        return;
    }

    int bTopArrow = m_bDrawMode == 0 || (m_nMaxValue > 0 && m_nTopValue >= 1);
    int bBottomArrow = m_bDrawMode == 0 ||
                       (m_nMaxValue > 0 && m_nTopValue < m_nMaxValue);
    CGuiExtent cArrow = m_cArrow.m_cExtent;
    CGuiExtent cThumb = m_cThumb.m_cExtent;
    int bHandled = FALSE;
    int nX;
    int nY;

    if (nEvent >= 0 && nEvent <= 4){
        nX = CGuiManager::m_MouseInfo.m_nX;
        nY = CGuiManager::m_MouseInfo.m_nY;
        CGuiManager::m_MouseInfo.GetGUILocalCoords(
            GetParent()->AsCGuiControl()->GetParent(), nX, nY);
        if (bTopArrow)
        {
            if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
            {
                cArrow.m_nTop = m_cExtent.m_nTop;
            }
            else
            {
                cArrow.m_nLeft = m_cExtent.m_nLeft;
            }
            if (cArrow.Contains(nX, nY))
            {
                GetParent()->HandleInputEvent(GUIEVENT_UP, nParam);
                bHandled = TRUE;
            }
        }
        if (bBottomArrow && !bHandled)
        {
            cArrow = m_cArrow.m_cExtent;
            if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
            {
                cArrow.m_nTop = m_cExtent.GetBottom() - cArrow.m_nHeight;
            }
            else
            {
                cArrow.m_nLeft = m_cExtent.GetRight() - cArrow.m_nWidth;
            }
            if (cArrow.Contains(nX, nY))
            {
                GetParent()->HandleInputEvent(GUIEVENT_DOWN, nParam);
            }
        }
    }
    else if (nEvent >= GUIEVENT_MOUSE_FIRST && nEvent <= GUIEVENT_MOUSE_LAST &&
             m_bDrawMode == 0)
    {
        CGuiMouseInfo* pMouse = (CGuiMouseInfo*)nParam;
        nX = pMouse->m_nX;
        nY = pMouse->m_nY;
        if (GetParent()->AsCGuiControl())
        {
            pMouse->GetGUILocalCoords(GetParent()->AsCGuiControl()->GetParent(), nX, nY);
        }
        else
        {
            pMouse->GetGUILocalCoords(GetParent(), nX, nY);
        }

        CGuiObject* pCapture = GetParent()->m_pMouseCapture;
        if (pCapture && pCapture->AsCGuiControl() && m_nDragOffset >= 0)
        {
            if (nEvent == GUIEVENT_MOUSE_ENTER)
            {
                int nValue = m_nCurValue;
                int nNewValue;
                if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
                {
                    if (nX >= m_cExtent.m_nLeft - 30 &&
                        nX <= m_cExtent.m_nLeft + m_cExtent.m_nWidth + 30)
                    {
                        nNewValue = GetValueFromPosition(nY - m_nDragOffset);
                    }
                    else
                    {
                        nNewValue = m_nDragStartValue;
                    }
                    if (m_nCurValue != nNewValue)
                    {
                        SetCurValue(nNewValue);
                    }
                }
                else
                {
                    if (nY >= m_cExtent.m_nTop - 30 &&
                        nY <= m_cExtent.m_nTop + m_cExtent.m_nHeight + 30)
                    {
                        nNewValue = GetValueFromPosition(nX - m_nDragOffset);
                    }
                    else
                    {
                        nNewValue = m_nDragStartValue;
                    }
                    if (m_nCurValue != nNewValue)
                    {
                        SetCurValue(nNewValue);
                    }
                }
                if (m_nCurValue != nValue)
                {
                    GetParent()->HandleInputEvent(GUIEVENT_SLIDER_CHANGED, m_nCurValue);
                }
            }
            else if (nEvent == GUIEVENT_MOUSE_UP)
            {
                m_nDragOffset = -1;
            }
        }
        else if (m_cThumb.m_cExtent.Contains(nX, nY) &&
                 nEvent == GUIEVENT_MOUSE_DOWN)
        {
            m_nDragStartValue = m_nCurValue;
            if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
            {
                m_nDragOffset = nY - m_cThumb.m_cExtent.m_nTop;
            }
            else
            {
                m_nDragOffset = nX - m_cThumb.m_cExtent.m_nLeft;
            }
            pMouse->m_bLeftClick = FALSE;
        }
    }
    else if (nEvent == GUIEVENT_SELECT)
    {
        CGuiMouseInfo* pMouse = (CGuiMouseInfo*)nParam;
        nX = pMouse->m_nX;
        nY = pMouse->m_nY;
        pMouse->GetGUILocalCoords(GetParent()->AsCGuiControl()->GetParent(), nX, nY);
        if (bTopArrow)
        {
            if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
            {
                cArrow.m_nTop = m_cExtent.m_nTop;
            }
            else
            {
                cArrow.m_nLeft = m_cExtent.m_nLeft;
            }
            if (cArrow.Contains(nX, nY))
            {
                if (!GetParent()->AsCGuiListBox())
                {
                    GetParent()->HandleInputEvent(GUIEVENT_SCROLL_UP, 1);
                }
                bHandled = TRUE;
            }
            else if (m_bDrawMode == 0)
            {
                if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
                {
                    cArrow.m_nTop = cArrow.GetBottom();
                    cArrow.m_nHeight = cThumb.m_nTop - cArrow.m_nTop;
                }
                else
                {
                    cArrow.m_nLeft = cArrow.GetRight();
                    cArrow.m_nWidth = cThumb.m_nLeft - cArrow.m_nLeft;
                }
                if (cArrow.Contains(nX, nY))
                {
                    GetParent()->HandleInputEvent(GUIEVENT_PAGE_UP, 1);
                    bHandled = TRUE;
                }
            }
        }
        if (bBottomArrow && !bHandled)
        {
            cArrow = m_cArrow.m_cExtent;
            if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
            {
                cArrow.m_nTop = m_cExtent.GetBottom() - cArrow.m_nHeight;
            }
            else
            {
                cArrow.m_nLeft = m_cExtent.GetRight() - cArrow.m_nWidth;
            }
            if (cArrow.Contains(nX, nY))
            {
                if (!GetParent()->AsCGuiListBox())
                {
                    GetParent()->HandleInputEvent(GUIEVENT_SCROLL_DOWN, 1);
                }
            }
            else if (m_bDrawMode == 0)
            {
                if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
                {
                    cArrow.m_nTop = cThumb.GetBottom();
                    cArrow.m_nHeight = m_cExtent.GetBottom() - cArrow.m_nTop;
                }
                else
                {
                    cArrow.m_nLeft = cThumb.GetRight();
                    cArrow.m_nWidth = m_cExtent.GetRight() - cArrow.m_nLeft;
                }
                if (cArrow.Contains(nX, nY))
                {
                    GetParent()->HandleInputEvent(GUIEVENT_PAGE_DOWN, 1);
                }
            }
        }
    }
    CGuiControl::HandleInputEvent(nEvent, nParam);
}

// PC 0x005236E0
CGuiListBox::CGuiListBox()
{
    m_bHilightOnOver = FALSE;
    m_nSelectedItem = -1;
    m_nScrollPosition = 1;
    m_fScrollStep = 1.0f;
    m_nPadding = 0;
    m_pProtoItem = NULL;
    m_bOwnsItems = TRUE;
    m_bRestoreExtents = FALSE;
    m_bOrganizePending = TRUE;
    m_bScrollBarOnLeft = TRUE;
    m_bShowScrollBar = TRUE;
    m_bLooping = FALSE;
    m_bUnequalItems = FALSE;
    m_bScrollOnly = FALSE;
    m_bClipItems = FALSE;
    m_bPulseArrows = TRUE;
    m_bClickSelectItems = FALSE;
    m_bActivateSelection = TRUE;
    m_bMouseScrolling = FALSE;
    m_bMouseSelecting = FALSE;
    m_nSelectSound = -1;
    m_fAutoScrollRepeat = 0.2f;
    m_fAutoScrollTime = -1.0f;
    m_fAutoScrollDelay = 0.2f;
    SetAutoScrollSpeed(1.0f, 1.0f);
    m_fAutoScrollMaxSpeed = 1.0f;
    m_cHilite.m_cParams.SetFillImage("ui_button_ra", FALSE);
    m_bItemsOversized = FALSE;
}
// PC 0x00523870
CGuiListBox::~CGuiListBox()
{
    if (m_pProtoItem)
    {
        delete m_pProtoItem;
        m_pProtoItem = NULL;
    }
    ClearItems();
}
// PC 0x00522230
void CGuiListBox::ClearItems()
{
    if (m_pMouseCapture)
    {
        ReleaseCapture();
    }
    m_pMouseOver = NULL;
    for (int i = 0; i < m_lItems.num; i++)
    {
        ClearItem(i);
    }
    m_lItems.RemoveAll(FALSE);
    m_lItemExtents.RemoveAll(FALSE);
    m_nSelectedItem = -1;
    m_nScrollPosition = 1;
    m_bItemsOversized = FALSE;
    m_cScrollBar.SetMaxValue(0);
    m_cScrollBar.SetCurValue(0);
    m_cScrollBar.SetVisibleValue(1);
    m_cScrollBar.m_nTopValue = 0;
}
// PC 0x00520E80
void CGuiListBox::ClearItem(int nIndex)
{
    if (m_bOwnsItems)
    {
        delete m_lItems[nIndex];
        m_lItems[nIndex] = NULL;
    }
    else
    {
        if (m_bRestoreExtents)
        {
            m_lItems[nIndex]->SetExtent(m_lItemExtents[nIndex]);
        }
        m_lItems[nIndex]->m_pParent = NULL;
    }
}
// PC 0x005247E0
void CGuiListBox::Initialize(const CGuiExtent& cExtent,
                             const CGuiBorderParams& cBorder, int nPadding)
{
    m_cExtent = cExtent;
    CGuiExtent cBorderExtent = cExtent;
    CGuiExtent cScrollBarExtent = m_cScrollBar.m_cExtent;
    if (m_bScrollBarOnLeft)
    {
        cBorderExtent.m_nLeft += cScrollBarExtent.m_nWidth;
    }
    cBorderExtent.m_nWidth -= cScrollBarExtent.m_nWidth;
    m_cBorder.Initialize(cBorderExtent, cBorder);
    m_cItemExtent = m_cBorder.GetInnerExtent();
    SetPadding(nPadding);
}
// PC 0x00520280
void CGuiListBox::Initialize(const CGuiExtent& cExtent, CGuiListBox* pProto)
{
    Initialize(cExtent, pProto->m_cBorder.m_cParams, pProto->m_nPadding);
    CGuiScrollBar* pScrollBar = &pProto->m_cScrollBar;
    m_cScrollBar.Initialize(pScrollBar->m_cExtent, pScrollBar);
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

// PC 0x00520FB0
void CGuiListBox::InitializeScrollBar(CGuiExtent& cExtent,
                                      const CGuiBorderParams& cBorder,
                                      const CResRef& cArrow,
                                      const CResRef& cThumb, int bLeft)
{
    m_bScrollBarOnLeft = bLeft;
    if (cExtent.m_nWidth > m_cExtent.m_nWidth)
    {
        EXOWARNING(FALSE, "CGuiListBox::InitializeScrollbar - the scroll bar really can't be wider than the list box");
        cExtent.m_nWidth = m_cExtent.m_nWidth;
    }
    cExtent.m_nTop = m_cExtent.m_nTop;
    cExtent.m_nHeight = m_cExtent.m_nHeight;
    if (m_bScrollBarOnLeft)
    {
        cExtent.m_nLeft = m_cExtent.m_nLeft;
    }
    else
    {
        cExtent.m_nLeft = m_cExtent.m_nWidth + m_cExtent.m_nLeft - cExtent.m_nWidth;
    }
    m_cScrollBar.Initialize(cExtent, cBorder, cArrow, cThumb);
    m_cScrollBar.SetMaxValue(m_lItems.GetSize());
    SetExtent(m_cExtent);
}
// PC 0x00523940
void CGuiListBox::SetExtent(const CGuiExtent& cExtent)
{
    m_cExtent = cExtent;
    int nScrollBarWidth = m_cScrollBar.m_cExtent.m_nWidth;
    CGuiExtent cBorderExtent = cExtent;
    if (m_bScrollBarOnLeft)
    {
        cBorderExtent.m_nLeft += nScrollBarWidth;
    }
    cBorderExtent.m_nWidth -= nScrollBarWidth;
    m_cBorder.SetExtent(cBorderExtent);
    m_cItemExtent = m_cBorder.GetInnerExtent();
    SetScrollBarExtent(nScrollBarWidth, FALSE);
    m_bOrganizePending = TRUE;
    OrganizeControls();
    CGuiExtent cHiliteExtent(m_cScrollBar.m_cExtent.m_nLeft + (nScrollBarWidth >> 1) - 16,
            (cBorderExtent.m_nHeight >> 1) + cBorderExtent.m_nTop - 16,
            32, 32);
    m_cHilite.SetExtent(cHiliteExtent);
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

// PC 0x005202D0
void CGuiListBox::SetScrollBarExtent(int nWidth, int bUpdate)
{
    if (m_cExtent.m_nWidth)
    {
        CGuiExtent cScrollBar;
        if (nWidth > m_cExtent.m_nWidth)
        {
            EXOWARNING(FALSE, "CGuiListBox::SetScrollBarExtent - the scroll bar really can't be wider than the list box");
            nWidth = m_cExtent.m_nWidth;
        }
        cScrollBar.m_nTop = m_cExtent.m_nTop;
        cScrollBar.m_nWidth = nWidth;
        cScrollBar.m_nHeight = m_cExtent.m_nHeight;
        if (m_bScrollBarOnLeft)
        {
            cScrollBar.m_nLeft = m_cExtent.m_nLeft;
        }
        else
        {
            cScrollBar.m_nLeft = m_cExtent.m_nLeft + m_cExtent.m_nWidth - nWidth;
        }
        m_cScrollBar.SetExtent(cScrollBar);
        if (bUpdate)
        {
            SetExtent(m_cExtent);
        }
    }
}

void CGuiListBox::SetScrollBarOnLeft(BOOL bLeft)
{
    if (m_bScrollBarOnLeft != bLeft)
    {
        m_bScrollBarOnLeft = bLeft;
        SetScrollBarExtent(m_cScrollBar.m_cExtent.m_nWidth, TRUE);
    }
}

// PC 0x005248A0
void CGuiListBox::HandleInputEvent(int nEvent, long nParam)
{
    int bChanged = FALSE;
    if ((nEvent >= GUIEVENT_MOUSE_FIRST && nEvent <= GUIEVENT_MOUSE_LAST) ||
        (nEvent >= GUIEVENT_SELECT && nEvent <= GUIEVENT_SELECT_UP) ||
        nEvent == GUIEVENT_NONE)
    {
        if (m_pMouseCapture)
        {
            m_pMouseOver = m_pMouseCapture->AsCGuiControl();
        }
        if (m_pMouseOver)
        {
            m_pMouseOver->HandleInputEvent(nEvent, nParam);
        }
        if (nEvent == GUIEVENT_MOUSE_WHEEL)
        {
            CGuiMouseInfo* pMouse = (CGuiMouseInfo*)nParam;
            if (pMouse->m_bWheelEvent)
            {
                pMouse->m_bWheelEvent = FALSE;
                nParam = pMouse->m_nWheel;
                if (nParam > 0)
                {
                    if (m_bShowScrollBar && m_cScrollBar.GetTopArrowOn())
                    {
                        if (IsOversized())
                        {
                            HandleInputEvent(GUIEVENT_UP, 1);
                        }
                        else
                        {
                            m_nTopVisibleItem--;
                            SetSelectedControl(m_nSelectedItem - 1, FALSE);
                        }
                    }
                }
                else if (nParam < 0)
                {
                    if (m_bShowScrollBar && m_cScrollBar.GetBottomArrowOn())
                    {
                        if (IsOversized())
                        {
                            HandleInputEvent(GUIEVENT_DOWN, 1);
                        }
                        else
                        {
                            m_nTopVisibleItem++;
                            SetSelectedControl(m_nSelectedItem + 1, FALSE);
                        }
                    }
                }
            }
        }
        CGuiControl::HandleInputEvent(nEvent, nParam);
        return;
    }

    if (nEvent == GUIEVENT_SCROLL_UP)
    {
        nParam = -1;
    }
    else if (nEvent == GUIEVENT_SCROLL_DOWN)
    {
        nParam = 1;
    }

    if (nEvent == GUIEVENT_PAGE_UP && nParam == 1)
    {
        if (IsOversized())
        {
            bChanged = m_nScrollPosition != 1;
            m_nScrollPosition = max(1, m_nScrollPosition - (int)m_fScrollStep);
            OrganizeOversized();
        }
        else
        {
            short nTop = max(m_nTopVisibleItem - m_nVisibleItems, 0);
            short nSelected = m_nSelectedItem - m_nTopVisibleItem + nTop;
            bChanged = m_nTopVisibleItem != 0;
            m_nTopVisibleItem = nTop;
            SetSelectedControl(nSelected, FALSE);
        }
    }
    else if (nEvent == GUIEVENT_PAGE_DOWN && nParam == 1)
    {
        if (IsOversized())
        {
            bChanged = m_nScrollPosition != GetNumSegments();
            m_nScrollPosition = min(GetNumSegments(), m_nScrollPosition + (int)m_fScrollStep);
            OrganizeOversized();
        }
        else
        {
            short nTop = min(m_nVisibleItems + m_nTopVisibleItem, max(m_lItems.GetSize() - m_nVisibleItems, 0));
            short nSelected = min(m_nSelectedItem - m_nTopVisibleItem + nTop, m_lItems.GetSize() - 1);
            bChanged = nTop != m_nTopVisibleItem;
            m_nTopVisibleItem = nTop;
            SetSelectedControl(nSelected, FALSE);
        }
    }
    else if (nEvent == GUIEVENT_SLIDER_CHANGED)
    {
        if (IsOversized())
        {
            int nPosition = nParam / (m_nVisibleHeight / (int)m_fScrollStep) + 1;
            bChanged = m_nScrollPosition != nPosition;
            m_nScrollPosition = min(GetNumSegments(), nPosition);
            OrganizeOversized();
        }
        else
        {
            short nTop = min(nParam, max(m_lItems.GetSize() - m_nVisibleItems, 0));
            short nSelected = m_nSelectedItem - m_nTopVisibleItem + nTop;
            m_nTopVisibleItem = nTop;
            SetSelectedControl(nSelected, FALSE);
        }
        nParam = 0;
    }
    else if (nParam == 1 || nParam == -1)
    {
        if (nEvent == GUIEVENT_DOWN || nEvent == GUIEVENT_SCROLL_DOWN)
        {
            if (m_nSelectedItem == -1)
            {
                if (m_bScrollOnly)
                {
                    bChanged = m_nTopVisibleItem != max(m_lItems.GetSize() - m_nVisibleItems, 0);
                    m_nTopVisibleItem = min(m_nTopVisibleItem + 1, max(m_lItems.GetSize() - m_nVisibleItems, 0));
                    OrganizeControls();
                }
                else if (m_lItems.GetSize() != 0)
                {
                    bChanged = m_lItems.GetSize() > 1;
                    SetSelectedControl(0, bChanged);
                }
            }
            else if (IsOversized())
            {
                bChanged = m_nScrollPosition != GetNumSegments();
                m_nScrollPosition = min(GetNumSegments(), m_nScrollPosition + 1);
                OrganizeOversized();
            }
            else if (m_nSelectedItem < m_lItems.GetSize() - 1)
            {
                SetSelectedControl(m_nSelectedItem + 1, TRUE);
                bChanged = TRUE;
            }
            else if (m_bLooping && m_lItems.GetSize() > 1)
            {
                SetSelectedControl(0, TRUE);
                if (m_pParent && m_pParent->AsCGuiPanel())
                {
                }
                bChanged = TRUE;
            }
        }
        else if (nEvent == GUIEVENT_UP || nEvent == GUIEVENT_SCROLL_UP)
        {
            if (m_nSelectedItem == -1)
            {
                if (m_bScrollOnly)
                {
                    bChanged = m_nTopVisibleItem != 0;
                    m_nTopVisibleItem = max(m_nTopVisibleItem - 1, 0);
                    OrganizeControls();
                }
                else if (m_lItems.GetSize() != 0)
                {
                    SetSelectedControl(0, FALSE);
                    bChanged = TRUE;
                }
            }
            else if (IsOversized())
            {
                bChanged = m_nScrollPosition != 1;
                m_nScrollPosition = max(1, m_nScrollPosition - 1);
                OrganizeOversized();
            }
            else if (m_nSelectedItem > 0)
            {
                SetSelectedControl(m_nSelectedItem - 1, TRUE);
                bChanged = TRUE;
            }
            else if (m_bLooping && m_lItems.GetSize() > 1)
            {
                SetSelectedControl(m_lItems.GetSize() - 1, TRUE);
                if (m_pParent && m_pParent->AsCGuiPanel())
                {
                }
                bChanged = TRUE;
            }
        }
        else
        {
        }
    }

    if (bChanged && m_nSelectSound != -1 && m_pParent &&
        m_pParent->AsCGuiPanel())
    {
        m_pParent->AsCGuiPanel()->GetManager()->PlayGuiSound(m_nSelectSound);
    }

    if (nEvent == GUIEVENT_DOWN || nEvent == GUIEVENT_UP ||
        nEvent == GUIEVENT_PAGE_DOWN || nEvent == GUIEVENT_PAGE_UP)
    {
        if (nParam == 2 || nParam == -2)
        {
            ClearAutoScroll();
        }
        else if (nParam == 1 || nParam == -1)
        {
            m_fAutoScrollTime = m_fAutoScrollDelay;
        }
        else if (m_fAutoScrollTime == 0.0f)
        {
            if (m_fAutoScrollSpeed > 0.0f)
            {
                m_fAutoScrollSpeed -= m_fAutoScrollDelay;
                if (m_fAutoScrollSpeed <= 0.0f)
                {
                    m_fAutoScrollDelay /= m_fAutoScrollMaxSpeed;
                }
            }
            if (nParam == 3)
            {
                HandleInputEvent(nEvent, 1);
                return;
            }
            if (nParam == -3)
            {
                HandleInputEvent(nEvent, -1);
                return;
            }
        }
    }
    if (m_nSelectedItem != -1)
    {
        m_lItems[m_nSelectedItem]->HandleInputEvent(nEvent, nParam);
    }
    CGuiControl::HandleInputEvent(nEvent, nParam);
}

// PC 0x00523A40
void CGuiListBox::SetSelectedControl(int nIndex, int bPlaySound)
{
    if (m_nSelectedItem == (short)nIndex &&
        (nIndex < 0 ||
         (!m_lItems[nIndex]->m_bSelectable && m_lItems[nIndex]->GetActive())))
    {
        return;
    }
    if (m_nSelectedItem != -1)
    {
        m_lItems[m_nSelectedItem]->HandleInputEvent(GUIEVENT_ACTIVE_OFF, 1);
    }
    if (nIndex >= 0 && nIndex < m_lItems.num)
    {
        m_nSelectedItem = nIndex;
        if (!m_bUnequalItems && !m_bScrollOnly)
        {
            m_cScrollBar.SetCurValue(m_nSelectedItem + 1);
        }
        m_lItems[m_nSelectedItem]->HandleInputEvent(GUIEVENT_ACTIVE_ON, 1);
        if (bPlaySound)
        {
            ((CGuiPanel*)m_pParent)->GetManager()->PlayGuiSound(
                m_lItems[m_nSelectedItem]->GetFocusSound());
            OrganizeControls();
            return;
        }
    }
    else
    {
        m_nSelectedItem = -1;
    }
    OrganizeControls();
}

// PC 0x00523B90
void CGuiListBox::SetSelectedControl(CGuiControl* pControl, int bPlaySound)
{
    SetSelectedControl(m_lItems.IndexOf(pControl), bPlaySound);
}

// PC 0x00522300
CGuiObject* CGuiListBox::HitCheckMouse(int nX, int nY)
{
    CGuiObject* pHit = CGuiControl::HitCheckMouse(nX, nY);
    if (pHit)
    {
        int nLocalX = nX - m_cExtent.m_nLeft;
        int nLocalY = nY - m_cExtent.m_nTop;
        if (m_bScrollBarOnLeft)
        {
            nLocalX -= m_cScrollBar.m_cExtent.m_nWidth;
        }
        int nCheckX;
        int nCheckY;
        if (m_pMouseOver == &m_cScrollBar)
        {
            nCheckX = nX;
            nCheckY = nY;
        }
        else
        {
            m_pMouseOver = GetSelectedControl();
            nCheckX = nLocalX;
            nCheckY = nLocalY;
        }
        if (!m_pMouseOver || !m_pMouseOver->HitCheckMouse(nCheckX, nCheckY))
        {
            m_pMouseOver = m_cScrollBar.HitCheckMouse(nX, nY);
            if (!m_pMouseOver)
            {
                int i;
                for (i = 0; i < m_lItems.num; i++)
                {
                    if (i != m_nSelectedItem &&
                        m_lItems[i]->HitCheckMouse(nLocalX, nLocalY))
                    {
                        m_pMouseOver = m_lItems[i];
                        break;
                    }
                }
                if (i == m_lItems.num)
                {
                    m_pMouseOver = NULL;
                }
            }
        }
    }
    return pHit;
}

// PC 0x005224B0
void CGuiListBox::SetClickSelectItems(int bClickSelect)
{
    if (bClickSelect != m_bClickSelectItems)
    {
        int nCount = m_lItems.num;
        for (int i = 0; i < nCount; i++)
        {
            if (bClickSelect)
            {
                CGuiControl* pItem = m_lItems[i];
                pItem->m_bIgnoreMouse = FALSE;
                pItem->m_bMouseClicks = TRUE;
                pItem->m_bHilightOnOver = FALSE;
                pItem->m_bSelectable = TRUE;
            }
            else
            {
                CGuiControl* pItem = m_lItems[i];
                pItem->m_bIgnoreMouse = FALSE;
                pItem->m_bHilightOnOver = TRUE;
                pItem->m_bSelectable = FALSE;
            }
        }
        m_bClickSelectItems = bClickSelect;
    }
}

// PC 0x00522580
int CGuiListBox::IsControlFullyInView(CGuiControl* pControl)
{
    int nIndex = -1;
    for (int i = 0; i < m_lItems.num; i++)
    {
        if (GetControl(i) == pControl)
        {
            nIndex = i;
            break;
        }
    }
    if (nIndex != -1)
    {
        short nTop = m_nTopVisibleItem;
        if (GetTopForVisibleUnequal((short)nIndex) <= nTop)
        {
            return TRUE;
        }
    }
    return FALSE;
}

// GetControl is inline in cguicontrol.h.
// PC 0x00521090
short CGuiListBox::GetTopForVisibleUnequal(short nItem)
{
    short nTop = nItem;
    int nSpace = m_cItemExtent.m_nHeight - m_nPadding + 2;
    while (nTop >= 0)
    {
        nSpace -= m_nPadding + m_lItems[nTop]->m_cExtent.m_nHeight;
        if (nSpace <= -5)
        {
            if (m_bClipItems && nSpace < 0 && nTop < nItem)
            {
                nTop++;
            }
            break;
        }
        if (nTop == 0)
        {
            break;
        }
        nTop--;
    }
    return nTop;
}

// PC 0x00521130
void CGuiListBox::OrganizeUnequal()
{
    int nCount = m_lItems.num;
    CExoString sDebug;
    if (m_bOrganizePending)
    {
        if (nCount == 1)
        {
            m_nItemHeight = m_lItems[0]->GetIdealHeight();
        }
        else
        {
            m_nItemHeight = 0;
            for (int nItem = 0; nItem < nCount - 1; nItem++)
            {
                int nHeight = m_lItems[nItem]->GetIdealHeight();
                if (nHeight > m_nItemHeight)
                {
                    m_nItemHeight = nHeight;
                }
            }
        }
        m_bTopAnchored = TRUE;
        m_nTopVisibleItem = 0;
        m_nBottomVisibleItem = -1;
        if (m_nItemHeight == 0)
        {
            return;
        }
        m_nVisibleItems = (m_cExtent.m_nHeight + 5) / m_nItemHeight;
        m_cScrollBar.SetVisibleValue(m_nVisibleItems);
        int bClipItems = m_bClipItems;
        m_bClipItems = TRUE;
        m_cScrollBar.SetMaxValue(GetTopForVisibleUnequal(nCount - 1));
        m_bClipItems = bClipItems;
        m_bOrganizePending = FALSE;
    }

    if (m_nSelectedItem != -1)
    {
        if (m_nTopVisibleItem != -1 && m_nSelectedItem < m_nTopVisibleItem)
        {
            m_nTopVisibleItem = m_nSelectedItem;
            m_bTopAnchored = TRUE;
            m_nBottomVisibleItem = -1;
        }
        else if (!m_bClipItems && m_nBottomVisibleItem != -1 &&
                 m_nSelectedItem > m_nBottomVisibleItem)
        {
            m_nTopVisibleItem = -1;
            m_nBottomVisibleItem = m_nSelectedItem;
            m_bTopAnchored = FALSE;
        }
        else
        {
            short nTop = GetTopForVisibleUnequal(m_nSelectedItem);
            if (nTop > m_nTopVisibleItem && !m_bMouseSelecting)
            {
                m_nTopVisibleItem = nTop;
            }
            m_bTopAnchored = TRUE;
            m_nBottomVisibleItem = -1;
        }
    }

    CGuiExtent cItem(m_nPadding, 0, m_cItemExtent.m_nWidth - 2 * m_nPadding, 0);
    int nAnchor;
    int nTop;
    if (m_bTopAnchored)
    {
        nAnchor = m_nTopVisibleItem;
        nTop = m_nPadding;
    }
    else
    {
        nAnchor = m_nBottomVisibleItem;
        nTop = m_cItemExtent.m_nHeight - m_lItems[nAnchor]->m_cExtent.m_nHeight - m_nPadding;
    }
    cItem.m_nTop = nTop;
    cItem.m_nHeight = m_lItems[nAnchor]->m_cExtent.m_nHeight;
    m_lItems[nAnchor]->SetExtent(cItem);
    int nItem;
    for (nItem = nAnchor - 1; nItem >= 0; nItem--)
    {
        int nHeight = m_lItems[nItem]->m_cExtent.m_nHeight;
        nTop -= nHeight + m_nPadding;
        cItem.m_nHeight = nHeight;
        cItem.m_nTop = nTop;
        m_lItems[nItem]->SetExtent(cItem);
    }
    int nNext = m_nPadding + m_lItems[nAnchor]->m_cExtent.GetBottom();
    for (nItem = nAnchor + 1; nItem < nCount; nItem++)
    {
        int nHeight = m_lItems[nItem]->m_cExtent.m_nHeight;
        cItem.m_nTop = nNext;
        nNext += nHeight + m_nPadding;
        cItem.m_nHeight = nHeight;
        m_lItems[nItem]->SetExtent(cItem);
    }

    if (m_bTopAnchored)
    {
        for (nItem = m_nTopVisibleItem + 1; nItem < nCount; nItem++)
        {
            if (m_lItems[nItem]->m_cExtent.GetBottom() > m_cItemExtent.m_nHeight)
            {
                m_nBottomVisibleItem = nItem - 1;
                break;
            }
        }
        if (m_nBottomVisibleItem == -1)
        {
            m_nBottomVisibleItem = nCount - 1;
        }
    }
    else
    {
        for (nItem = m_nBottomVisibleItem - 1; nItem >= 0; nItem--)
        {
            if (m_lItems[nItem]->m_cExtent.m_nTop < 0)
            {
                m_nTopVisibleItem = nItem + 1;
                break;
            }
        }
        if (m_nTopVisibleItem == -1)
        {
            m_nTopVisibleItem = 0;
        }
    }

    for (nItem = 0; nItem < m_nTopVisibleItem; nItem++)
    {
        CGuiControl* pItem = m_lItems[nItem];
    }
    m_cScrollBar.m_nTopValue = m_nTopVisibleItem;
    for (nItem = m_nTopVisibleItem; nItem < m_nSelectedItem; nItem++)
    {
        CGuiControl* pItem = m_lItems[nItem];
    }
    m_cScrollBar.SetCurValue(m_nTopVisibleItem);
    if (m_cScrollBar.GetTopArrowOn() || m_cScrollBar.GetBottomArrowOn())
    {
        m_bShowScrollBar = TRUE;
        m_cScrollBar.SetEnabledFlag(TRUE);
    }
}

//
//
//

// PC 0x00523BD0
void CGuiListBox::SetPadding(int nPadding)
{
    if (m_nPadding > m_cItemExtent.m_nWidth / 2 ||
        m_nPadding > m_cItemExtent.m_nHeight / 2)
    {
        EXOWARNING(FALSE, "CGuiListBox::SetPadding - uh, where is the control going to go exactly?");
        return;
    }
    m_bOrganizePending = TRUE;
    m_nPadding = nPadding;
    OrganizeControls();
}

// PC 0x00522610
void CGuiListBox::OrganizeControls()
{
    int nCount = m_lItems.num;
    m_bShowScrollBar = FALSE;
    m_cScrollBar.SetEnabledFlag(FALSE);
    if (nCount == 0)
    {
        if (m_bOrganizePending)
        {
            m_cScrollBar.SetMaxValue(0);
            m_cScrollBar.SetCurValue(0);
            m_cScrollBar.SetVisibleValue(1);
            m_bOrganizePending = FALSE;
            m_cScrollBar.m_nTopValue = 0;
        }
        return;
    }
    if (m_bUnequalItems)
    {
        OrganizeUnequal();
        return;
    }

    int nItemSpace = m_nItemHeight + m_nPadding;
    if (m_bOrganizePending)
    {
        m_nItemHeight = 0;
        for (int nItem = 0; nItem < nCount; nItem++)
        {
            m_lItems[nItem]->SetExtent(m_lItemExtents[nItem]);
            int nHeight = m_lItems[nItem]->GetIdealHeight();
            if (nHeight > m_nItemHeight)
            {
                m_nItemHeight = nHeight;
            }
        }
        m_nTopVisibleItem = 0;
        if (m_nItemHeight == 0)
        {
            m_cScrollBar.SetMaxValue(0);
            m_cScrollBar.SetCurValue(0);
            m_cScrollBar.SetVisibleValue(1);
            m_cScrollBar.m_nTopValue = 0;
            return;
        }
        nItemSpace = m_nItemHeight + m_nPadding;
        m_nVisibleItems = (m_cItemExtent.m_nHeight - m_nPadding) / nItemSpace;
        if (IsOversized())
        {
            CGuiLabel* pLabel = m_lItems[0]->AsLabel();
            if (pLabel)
            {
                int nFontHeight = pLabel->m_cText.GetFontHeight();
                if (nFontHeight)
                {
                    m_nVisibleHeight = nFontHeight * (m_cItemExtent.m_nHeight / nFontHeight);
                    m_nItemHeight = nFontHeight * ((m_nItemHeight + nFontHeight - 1) / nFontHeight);
                    m_fScrollStep = (float)m_nVisibleHeight / nFontHeight;
                    m_cScrollBar.SetMaxValue(m_nItemHeight - m_nVisibleHeight, m_bScrollOnly);
                    m_cScrollBar.SetVisibleValue(m_nVisibleHeight);
                }
                else
                {
                    RenderSystem::Log("!!! An oversized label without font height!\n");
                    m_fScrollStep = 1.0f;
                }
            }
            else
            {
                RenderSystem::Log("!!! An oversized control that doesn't use a label!!");
                m_fScrollStep = 1.0f;
            }
            if (m_fScrollStep == 1.0f)
            {
                m_cScrollBar.SetMaxValue(m_nItemHeight, m_bScrollOnly);
                m_cScrollBar.SetVisibleValue(m_cItemExtent.m_nHeight);
            }
        }
        else
        {
            if (m_bScrollOnly)
            {
                int nMax = nCount - m_nVisibleItems;
                if (nMax <= 1)
                {
                    nMax = 1;
                }
                m_cScrollBar.SetMaxValue(nMax, m_bScrollOnly);
                m_cScrollBar.SetVisibleValue(1);
            }
            else
            {
                m_cScrollBar.SetMaxValue(nCount - m_nVisibleItems, m_bScrollOnly);
                m_cScrollBar.SetVisibleValue(m_nVisibleItems < nCount ?
                                             m_nVisibleItems : nCount);
            }
        }
        m_bOrganizePending = FALSE;
    }

    if (IsOversized())
    {
        OrganizeOversized();
        return;
    }

    if (m_nSelectedItem != -1 &&
        (m_nSelectedItem < m_nTopVisibleItem || m_nSelectedItem >= m_nTopVisibleItem + m_nVisibleItems))
    {
        m_nTopVisibleItem = m_nSelectedItem < m_nTopVisibleItem ? m_nSelectedItem :
                            (short)max(0, m_nSelectedItem - m_nVisibleItems + 1);
    }
    m_cScrollBar.m_nTopValue = m_nTopVisibleItem;
    m_cScrollBar.SetCurValue(m_nTopVisibleItem);
    if (m_cScrollBar.GetTopArrowOn() || m_cScrollBar.GetBottomArrowOn())
    {
        m_bShowScrollBar = TRUE;
        m_cScrollBar.SetEnabledFlag(TRUE);
    }

    int nExtra = m_cItemExtent.m_nHeight - nItemSpace * m_nVisibleItems - m_nPadding;
    int nExtraHeight = nExtra / m_nVisibleItems;
    nExtra -= m_nVisibleItems * nExtraHeight;
    CGuiExtent cItem(m_nPadding, 0, m_cItemExtent.m_nWidth - 2 * m_nPadding,
                     m_nItemHeight);
    int nTop = m_nPadding - nItemSpace * m_nTopVisibleItem;
    int nItem;
    for (nItem = 0; nItem < m_nTopVisibleItem; nItem++)
    {
        cItem.m_nTop = nTop;
        m_lItems[nItem]->SetExtent(cItem);
        nTop += nItemSpace;
    }
    int nLast = m_nVisibleItems + m_nTopVisibleItem < nCount ?
                m_nVisibleItems + m_nTopVisibleItem : nCount;
    int nHeight = nExtraHeight + m_nItemHeight;
    for (nItem = m_nTopVisibleItem; nItem < nLast; nItem++)
    {
        cItem.m_nHeight = nHeight;
        cItem.m_nTop = nTop;
        if (nExtra)
        {
            nTop++;
            cItem.m_nHeight = nHeight + 1;
            nExtra--;
        }
        m_lItems[nItem]->SetExtent(cItem);
        nTop += nHeight + m_nPadding;
    }
    cItem.m_nHeight = m_nItemHeight;
    for (nItem = m_nTopVisibleItem + m_nVisibleItems; nItem < nCount; nItem++)
    {
        cItem.m_nTop = nTop;
        m_lItems[nItem]->SetExtent(cItem);
        nTop += nItemSpace;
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

// PC 0x005217E0
void CGuiListBox::OrganizeOversized()
{
    if (m_lItems.num > 1)
    {
        EXOWARNING(FALSE, "CGuiListBox::OrganizeOversized - this is not intended to be used with more than one control at this point");
    }
    m_bShowScrollBar = TRUE;
    m_cScrollBar.SetEnabledFlag(TRUE);
    CGuiExtent cItem(m_nPadding, 0, m_cItemExtent.m_nWidth - 2 * m_nPadding,
                     m_nItemHeight);
    int nPositions = GetNumSegments();
    if (m_nScrollPosition == nPositions)
    {
        cItem.m_nTop = m_cItemExtent.m_nHeight - m_nItemHeight - m_nPadding;
        m_cScrollBar.SetCurValue(m_cScrollBar.m_nMaxValue);
        m_cScrollBar.m_nTopValue = m_cScrollBar.m_nMaxValue;
    }
    else
    {
        int nTop = m_nPadding -
                   (int)((m_nScrollPosition - 1) * m_nVisibleHeight / m_fScrollStep);
        if (m_nScrollPosition == 1)
        {
            m_cScrollBar.SetCurValue(0);
            m_cScrollBar.m_nTopValue = 0;
        }
        else
        {
            float fFraction;
            if (nPositions > 1)
            {
                fFraction = (float)(m_nScrollPosition - 1) / (nPositions - 1);
            }
            else
            {
                fFraction = 0.0f;
            }
            cItem.m_nTop = nTop;
            int nValue = (int)((m_nItemHeight - m_nVisibleHeight) * fFraction);
            m_cScrollBar.SetCurValue(nValue);
            m_cScrollBar.m_nTopValue = nValue;
        }
    }
    m_lItems[0]->SetExtent(cItem);
}

// PC 0x005219F0
void CGuiListBox::Draw(float fElapsed)
{
    Update(fElapsed);
    int nCount = m_lItems.num;
    if (m_fAutoScrollTime > 0.0f)
    {
        m_fAutoScrollTime -= fElapsed;
        if (m_fAutoScrollTime < 0.0f)
        {
            m_fAutoScrollTime = 0.0f;
        }
    }
    if (m_bShowScrollBar)
    {
        if (m_bPulseArrows)
        {
            m_cScrollBar.m_cArrow.m_cParams.m_fAlpha = m_fArrowAlpha;
        }
        m_cScrollBar.Draw(fElapsed);
    }
    m_cBorder.Draw(fElapsed);
    if (AurGUISetupViewport(m_cItemExtent.m_nLeft, m_cItemExtent.m_nTop,
                            m_cItemExtent.m_nWidth, m_cItemExtent.m_nHeight,
                            m_vColor, FALSE, 1.0f))
    {
        if (m_nItemHeight + m_nPadding <= m_cItemExtent.m_nHeight ||
            m_lItems.num <= 0 || m_bUnequalItems)
        {
            for (int i = 0; i < nCount; i++)
            {
                int nTop = m_lItems[i]->m_cExtent.m_nTop;
                if (m_lItems[i]->m_cExtent.GetBottom() > 0 && nTop < m_cItemExtent.m_nHeight)
                {
                    if (m_bClipItems)
                    {
                        if (nTop >= 0)
                        {
                            m_lItems[i]->Draw(fElapsed);
                        }
                    }
                    else if (!m_bClipItems)
                    {
                        m_lItems[i]->Draw(fElapsed);
                    }
                }
            }
        }
        else
        {
            m_lItems[0]->Draw(fElapsed);
        }
        AurGUICloseViewport();
    }
}

// PC 0x00521BD0
CGuiControl* CGuiListBox::GetControl(int nIndex)
{
    if (nIndex < 0 || nIndex >= m_lItems.num)
    {
        return NULL;
    }
    return m_lItems[nIndex];
}

// PC 0x00520380
void CGuiListBox::ClearAutoScroll()
{
    m_fAutoScrollTime = -1.0f;
    m_fAutoScrollDelay = m_fAutoScrollRepeat;
    m_fAutoScrollSpeed = m_fAutoScrollStartSpeed;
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

// PC 0x00523C40
void CGuiListBox::AddControls(CExoArrayList<CGuiControl*>& lControls,
                              int bOwnsItems, int bRestoreExtents,
                              int bUnequalItems, int bCheckDuplicates)
{
    int nID = 0;
    int nCount = lControls.num;
    ClearItems();
    m_bOwnsItems = bOwnsItems;
    m_bRestoreExtents = bRestoreExtents;
    for (int nControl = 0; nControl < nCount; nControl++)
    {
        CGuiControl* pControl = lControls[nControl];
        if (bCheckDuplicates && m_lItems.IndexOf(pControl) != -1)
        {
            EXOWARNING(FALSE, "CGuiListBox::AddControls - duplicate entry, pruning");
            continue;
        }
        SetupAddedControl(pControl, nID++);
        m_lItems.Add(pControl);
        m_lItemExtents.Add(pControl->m_cExtent);
    }
    m_bUnequalItems = bUnequalItems;
    m_bOrganizePending = TRUE;
    OrganizeControls();
}

void CGuiListBox::SetupAddedControl(CGuiControl* pControl, int nID)
{
    pControl->m_pParent = this;
    pControl->m_nID = nID;
    if (m_bClickSelectItems)
    {
        pControl->SetMouseClicks(TRUE);
        pControl->SetSelectable(TRUE);
    }
    else
    {
        pControl->SetHilightOnOver(TRUE);
    }
}

// PC 0x00523DD0
void CGuiListBox::AddControls(CGuiControl** pControls, int nCount,
                              int bOwnsItems, int bRestoreExtents,
                              int bUnequalItems, int bCheckDuplicates)
{
    int nID = 0;
    ClearItems();
    m_bOwnsItems = bOwnsItems;
    m_bRestoreExtents = bRestoreExtents;
    for (int nControl = 0; nControl < nCount; nControl++)
    {
        CGuiControl* pControl = pControls[nControl];
        if (bCheckDuplicates && m_lItems.IndexOf(pControl) != -1)
        {
            EXOWARNING(FALSE, "CGuiListBox::AddControls - duplicate entry, pruning");
            continue;
        }
        SetupAddedControl(pControl, nID++);
        m_lItems.Add(pControl);
        m_lItemExtents.Add(pControl->m_cExtent);
    }
    m_bUnequalItems = bUnequalItems;
    m_bOrganizePending = TRUE;
    OrganizeControls();
}

void CGuiListBox::ReplaceControl(int nIndex, CGuiControl* pControl, BOOL bOrganize)
{
    if (nIndex >= 0 && nIndex < m_lItems.num)
    {
        ClearItem(nIndex);
        SetupAddedControl(pControl, nIndex);
        m_lItems[nIndex] = pControl;
        m_lItemExtents[nIndex] = pControl->m_cExtent;
        if (bOrganize)
        {
            OrganizeControls();
        }
    }
}

void CGuiListBox::SetActiveControl(CGuiControl* pControl, BOOL bPlaySound)
{
    SetSelectedControl(pControl, bPlaySound);
}

// PC 0x00523F40
void CGuiListBox::SetActive(int bActive)
{
    m_bActive = bActive;
    if (m_bActive)
    {
        if (m_nSelectedItem != -1 || m_bScrollOnly)
        {
            OrganizeControls();
        }
        else
        {
            SetSelectedControl(0, FALSE);
        }
    }
    else if (m_bActivateSelection && GetControl(m_nSelectedItem))
    {
        GetSelectedControl()->SetActive(TRUE);
    }
}

// PC 0x005252E0
void CGuiListBox::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;
    m_cBorder.Load(pGFF, cStruct, "BORDER");
    m_cScrollBar.CGuiControl::Load(this, pGFF, cStruct, "SCROLLBAR");
    SetScrollBarOnLeft(pGFF->ReadFieldBYTE(&cStruct, "LEFTSCROLLBAR", bSuccess, 1));
    SetPadding(pGFF->ReadFieldINT(&cStruct, "PADDING", bSuccess, 0));
    m_vColor = pGFF->ReadFieldVector(&cStruct, "COLOR", bSuccess, Vector(0.0f, 0.0f, 0.0f));
    int bLooping = pGFF->ReadFieldBYTE(&cStruct, "LOOPING", bSuccess, 0);
    m_bLooping = bLooping;
    CGuiNavigable::Load(pGFF, cStruct);
    LoadProtoItem(pGFF, cStruct);
}

// PC 0x005203B0
void CGuiListBox::UpdateArrowPulsing(float fElapsed)
{
    m_fArrowAlphaPulseTime -= fElapsed;
    if (m_fArrowAlphaPulseTime <= 0.0f)
    {
        m_fArrowAlphaPulseTime = 0.75f;
        m_bArrowAlphaPulseUp = !m_bArrowAlphaPulseUp;
    }
    float fTo;
    float fFrom;
    if (m_bArrowAlphaPulseUp)
    {
        fTo = 1.0f;
        fFrom = 0.2f;
    }
    else
    {
        fTo = 0.2f;
        fFrom = 1.0f;
    }
    float fProgress = (0.75f - m_fArrowAlphaPulseTime) / 0.75f;
    m_fArrowAlpha = (fTo - fFrom) * fProgress + fFrom;
}

// PC 0x00521C00
CGuiControl* CGuiListBox::GetSelectedControl()
{
    return GetControl(m_nSelectedItem);
}

// PC 0x00520430
CGuiListBox::COrganizationInfo CGuiListBox::GetOrganizationInfo()
{
    COrganizationInfo cInfo;
    cInfo.m_nSelectedItem = m_nSelectedItem;
    cInfo.m_nTopVisibleItem = m_nTopVisibleItem;
    cInfo.m_nBottomVisibleItem = m_nBottomVisibleItem;
    cInfo.m_bTopAnchored = m_bTopAnchored;
    return cInfo;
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

// PC 0x005250A0
void CGuiListBox::LoadProtoItem(CResGFF* pGFF, CResStruct& cStruct)
{
    CResStruct cProtoItem;
    int bSuccess;

    if (pGFF->GetStructFromStruct(&cProtoItem, &cStruct, "PROTOITEM"))
    {
        m_nCONTROLTYPE = pGFF->ReadFieldINT(&cProtoItem, "CONTROLTYPE", bSuccess, 0);
        switch (m_nCONTROLTYPE)
        {
        case CONTROL_NONE:
            break;
        case CONTROL_LABEL:
            m_pProtoItem = new CGuiLabel;
            break;
        case CONTROL_LABEL_HILIGHT:
            m_pProtoItem = new CGuiLabelHilight;
            break;
        case CONTROL_BUTTON:
            m_pProtoItem = new CGuiButton;
            break;
        case CONTROL_BUTTON_TOGGLE:
            m_pProtoItem = new CGuiButtonToggle;
            break;
        case CONTROL_SLIDER:
            m_pProtoItem = new CGuiSlider;
            break;
        default:
            EXOWARNING(FALSE, "CGuiListBox::LoadProtoItem - do not understand prototype item control type ID.");
            break;
        }
        if (m_pProtoItem != NULL)
        {
            m_pProtoItem->CGuiControl::Load(this, pGFF, cStruct, "PROTOITEM");
        }
    }
}

// PC 0x00523FD0
void CGuiListBox::SetOrganizationInfo(COrganizationInfo cInfo)
{
    SetSelectedControl(cInfo.m_nSelectedItem, FALSE);
    m_nTopVisibleItem = cInfo.m_nTopVisibleItem;
    m_nBottomVisibleItem = cInfo.m_nBottomVisibleItem;
    m_bTopAnchored = cInfo.m_bTopAnchored;
    OrganizeControls();
}

// PC 0x00524020
CGuiLabelScrolling::CGuiLabelScrolling()
{
    m_bIgnoreMouse = FALSE;
    m_bMouseClicks = FALSE;
    m_bHilightOnOver = FALSE;
    m_bSelectable = FALSE;
    m_fScrollSpeed = 0.0f;
    m_fScrollPosition = 0.0f;
    m_fScrollDelay = 0.0f;
    m_nLineHeight = 0;
    m_nScrollDirection = 0;
    m_nLines = 0;
    m_pDoneHandler = NULL;
    m_pDoneObject = NULL;
    // [INFERRED] The PC image keeps the unwind frame of a call that folded away after the stores; form: Draw's use.
    if (m_nScrollDirection)
    {
        OnDoneScroll();
    }
}
// PC 0x00521C30
void CGuiLabelScrolling::Draw(float fElapsed)
{
    Update(fElapsed);
    if (m_fScrollDelay <= 0.0f)
    {
        int bScroll;
        if (m_cExtent.m_nHeight > m_cViewPort.m_nHeight)
        {
            if (m_nScrollDirection <= 0)
            {
                bScroll = m_cExtent.GetBottom() >= m_cViewPort.m_nHeight;
            }
            else
            {
                bScroll = m_cExtent.m_nTop < 0;
            }
        }
        else
        {
            bScroll = m_cExtent.m_nTop >= 0;
        }
        if (bScroll)
        {
            m_fScrollPosition += m_nLineHeight * m_fScrollSpeed * fElapsed;
            if (m_fScrollPosition > 1.0f)
            {
                m_cExtent.m_nTop += m_nScrollDirection * (int)m_fScrollPosition;
                SetExtent(m_cExtent);
                m_fScrollPosition -= (int)m_fScrollPosition;
            }
        }
        else if (m_nScrollDirection)
        {
            OnDoneScroll();
        }
    }
    else
    {
        m_fScrollDelay -= fElapsed;
    }
    if (AurGUISetupViewport(m_cViewPort.m_nLeft, m_cViewPort.m_nTop,
                            m_cViewPort.m_nWidth, m_cViewPort.m_nHeight,
                            Vector(-1.0f, -1.0f, -1.0f), FALSE, 1.0f))
    {
        m_cBorder.Draw(fElapsed);
        m_cText.Draw(fElapsed);
        AurGUICloseViewport();
    }
}

// PC 0x00520480
void CGuiLabelScrolling::SetStrRef(unsigned long nStrRef)
{
    m_cText.m_cParams.SetStrRef(nStrRef);
    m_cExtent.m_nHeight = m_cText.GetIdealHeight(-1);
    m_cExtent.m_nTop = 0;
    m_cExtent.m_nLeft = 0;
    SetExtent(m_cExtent);
    m_nLineHeight = m_cText.m_pString->GetFontPixelHeight();
    m_nLines = m_cExtent.m_nHeight / m_nLineHeight;
}
// PC 0x005204E0
void CGuiLabelScrolling::SetString(const CExoString& sString)
{
    m_cText.m_cParams.SetText(sString);
    m_cExtent.m_nHeight = m_cText.GetIdealHeight(-1);
    m_cExtent.m_nTop = 0;
    m_cExtent.m_nLeft = 0;
    SetExtent(m_cExtent);
    m_nLineHeight = m_cText.m_pString->GetFontPixelHeight();
    m_nLines = m_cExtent.m_nHeight / m_nLineHeight;
}

// no PC address: expanded in its callers (Mac 0x10048001E)
void CGuiLabelScrolling::OnDoneScroll()
{
    m_nScrollDirection = 0;
    if (m_pDoneObject && m_pDoneHandler)
    {
        (m_pDoneObject->*m_pDoneHandler)(this, TRUE);
    }
}

// PC 0x00520540
void CGuiLabelScrolling::AddEventDONESCROLL(CGuiObject* pObject, PFNGUIEVENT pHandler)
{
    m_pDoneHandler = pHandler;
    m_pDoneObject = pObject;
}

CGuiTreeView::CGuiTreeView()
{
    m_nNumBranches = 0;
    m_nBranchIndex = 0;
    m_nSeparatorStrRef = 0;
    m_bCollapsed = TRUE;
    m_bCanCollapse = TRUE;
    m_bHideRoot = TRUE;
    m_bActive = FALSE;
    for (int i = 0; i < GUI_TREEVIEW_MAX_BRANCHES; i++)
    {
        m_pBranches[i] = NULL;
    }
    m_pParentBranch = NULL;
}

CGuiTreeView::~CGuiTreeView()
{
    for (int i = 0; i < m_nNumBranches; i++)
    {
        if (m_pBranches[i])
        {
            delete m_pBranches[i];
        }
    }
}

void CGuiTreeView::InitializeRoot(CGuiLabelHilight* pProto)
{
    if (m_pParentBranch == NULL)
    {
        m_pProto = pProto;
        m_cViewPort = pProto->m_cExtent;
        m_cExtent = pProto->m_cExtent;
        GetLabel()->Initialize(CGuiExtent(0, 0, m_cExtent.m_nWidth, GUI_TREEVIEW_BRANCH_HEIGHT),
                               pProto->m_cText.m_cParams, pProto->m_cBorder.m_cParams,
                               pProto->m_cHilite.m_cParams);
        CGuiExtent cImage(0, 0, GUI_TREEVIEW_IMAGE_SIZE, GUI_TREEVIEW_IMAGE_SIZE);
        CGuiImageParams cCollapsed(m_cCollapsedImage);
        CGuiImageParams cExpanded(m_cExpandedImage);
        m_cExpanded.Initialize(cImage, cExpanded);
        m_cCollapsed.Initialize(cImage, cCollapsed);
    }
}

void CGuiTreeView::Initialize(const CGuiExtent& cExtent,
                              const CGuiTextParams& cText,
                              const CGuiBorderParams& cBorder)
{
    m_cExpandedImage = m_pParentBranch->m_cExpandedImage;
    m_cCollapsedImage = m_pParentBranch->m_cCollapsedImage;
    m_cExpanded = m_pParentBranch->m_cExpanded;
    m_cCollapsed = m_pParentBranch->m_cCollapsed;
    m_cViewPort = m_pParentBranch->m_cViewPort;
    m_cExtent = cExtent;
    GetLabel()->Initialize(cExtent, m_pProto->m_cText.m_cParams,
                           m_pProto->m_cBorder.m_cParams, m_pProto->m_cHilite.m_cParams);
}

void CGuiTreeView::Initialize(const CGuiExtent& cExtent, CGuiLabelHilight* pProto)
{
    m_pProto = pProto;
    Initialize(cExtent, pProto->m_cText.m_cParams, pProto->m_cBorder.m_cParams);
}

void CGuiTreeView::SetActive(BOOL bActive)
{
    CGuiTreeView* pRoot = GetTreeRoot();
    int nEventCount = pRoot->m_lEvents.GetSize();
    m_bActive = bActive;
    GetLabel()->SetActive(bActive);
    int nEvent = bActive ? GUIEVENT_ACTIVE_ON : GUIEVENT_ACTIVE_OFF;
    for (int i = 0; i < nEventCount; i++)
    {
        CGuiControlEvent* pEvent = &pRoot->m_lEvents[i];
        if (pEvent->m_nEvent == nEvent)
        {
            m_nEvent = nEvent;
            m_nEventParam = TRUE;
            (pEvent->m_pObject->*pEvent->m_pHandler)(this, TRUE);
            return;
        }
    }
}

CGuiTreeView* CGuiTreeView::GetTreeRoot()
{
    CGuiTreeView* pRoot = this;
    while (pRoot->m_pParentBranch)
    {
        pRoot = pRoot->m_pParentBranch;
    }
    return pRoot;
}

void CGuiTreeView::FinalizeTree()
{
    if (m_pParentBranch == NULL)
    {
        SetActive(TRUE);
        if (m_bHideRoot && m_nNumBranches > 0)
        {
            m_pBranches[0]->SetActive(TRUE);
        }
        m_bCollapsed = FALSE;
        m_bCanCollapse = !m_bHideRoot;
        OrganizeTree();
    }
}

void CGuiTreeView::OrganizeTree()
{
    GetTreeRoot()->OrganizeTree(m_bHideRoot ? -GUI_TREEVIEW_BRANCH_HEIGHT : 0, 0);
}

BOOL CGuiTreeView::AddBranch(CGuiTreeView* pBranch, unsigned long nStrRef)
{
    if (pBranch == NULL || m_nNumBranches >= GUI_TREEVIEW_MAX_BRANCHES)
    {
        return FALSE;
    }
    pBranch->m_pParentBranch = this;
    CGuiExtent cExtent = m_cLabel.m_cExtent;
    cExtent.m_nLeft += GUI_TREEVIEW_IMAGE_SIZE;
    cExtent.m_nTop += GUI_TREEVIEW_BRANCH_HEIGHT;
    cExtent.m_nWidth = m_cViewPort.m_nWidth - cExtent.m_nLeft;
    cExtent.m_nHeight = GUI_TREEVIEW_BRANCH_HEIGHT;
    pBranch->Initialize(cExtent, m_pProto);
    pBranch->m_nBranchIndex = m_nNumBranches;
    pBranch->m_bHideRoot = m_bHideRoot;
    pBranch->SetActive(FALSE);
    pBranch->m_nSeparatorStrRef = m_nSeparatorStrRef;
    if (nStrRef != 0)
    {
        pBranch->m_cLabel.m_cText.m_cParams.SetStrRef(nStrRef);
    }
    m_pBranches[m_nNumBranches++] = pBranch;
    return TRUE;
}

BOOL CGuiTreeView::AddBranch(CGuiTreeView* pBranch, CExoLocString& lsText)
{
    if (pBranch == NULL || m_nNumBranches >= GUI_TREEVIEW_MAX_BRANCHES)
    {
        return FALSE;
    }
    pBranch->m_pParentBranch = this;
    CGuiExtent cExtent = m_cLabel.m_cExtent;
    cExtent.m_nLeft += GUI_TREEVIEW_IMAGE_SIZE;
    cExtent.m_nTop += GUI_TREEVIEW_BRANCH_HEIGHT;
    cExtent.m_nWidth = m_cViewPort.m_nWidth - cExtent.m_nLeft;
    cExtent.m_nHeight = GUI_TREEVIEW_BRANCH_HEIGHT;
    pBranch->Initialize(cExtent, m_pProto);
    pBranch->m_nBranchIndex = m_nNumBranches;
    pBranch->m_bHideRoot = m_bHideRoot;
    pBranch->SetActive(FALSE);
    pBranch->m_nSeparatorStrRef = m_nSeparatorStrRef;
    m_pBranches[m_nNumBranches++] = pBranch;
    pBranch->m_cLabel.m_cText.m_cParams.SetText(lsText.GetString(0));
    return TRUE;
}

void CGuiTreeView::SetCollapsed(BOOL bCollapsed)
{
    CGuiTreeView* pRoot = GetTreeRoot();
    if (m_bCanCollapse && m_nNumBranches > 0)
    {
        int nEventCount = pRoot->m_lEvents.GetSize();
        m_bCollapsed = bCollapsed;
        OrganizeTree();
        int nEvent = bCollapsed ? GUIEVENT_TREE_COLLAPSE : GUIEVENT_TREE_EXPAND;
        for (int i = 0; i < nEventCount; i++)
        {
            CGuiControlEvent* pEvent = &pRoot->m_lEvents[i];
            if (pEvent->m_nEvent == nEvent)
            {
                m_nEvent = nEvent;
                m_nEventParam = TRUE;
                (pEvent->m_pObject->*pEvent->m_pHandler)(this, TRUE);
                return;
            }
        }
    }
}

int CGuiTreeView::OrganizeTree(int nTop, int nDepth)
{
    CGuiExtent cImage = m_cExpanded.m_cExtent;
    cImage.m_nWidth = GUI_TREEVIEW_IMAGE_SIZE;
    cImage.m_nHeight = GUI_TREEVIEW_IMAGE_SIZE;
    int nLeft;
    if (m_bHideRoot)
    {
        nLeft = nDepth ? (nDepth - 1) * GUI_TREEVIEW_IMAGE_SIZE : 0;
    }
    else
    {
        nLeft = nDepth * GUI_TREEVIEW_IMAGE_SIZE;
    }
    int nHeight = m_cLabel.GetIdealHeight();
    m_cLabel.SetExtent(CGuiExtent(nLeft + GUI_TREEVIEW_IMAGE_SIZE, nTop,
                                  m_cViewPort.m_nWidth - (nLeft + GUI_TREEVIEW_IMAGE_SIZE),
                                  nHeight));
    cImage.m_nLeft = nLeft;
    cImage.m_nTop = nTop + ((nHeight - GUI_TREEVIEW_IMAGE_SIZE) >> 1);
    m_cExpanded.SetExtent(cImage);
    m_cCollapsed.SetExtent(cImage);
    if (!m_bCollapsed)
    {
        for (int i = 0; i < m_nNumBranches; i++)
        {
            nTop = m_pBranches[i]->OrganizeTree(nTop + nHeight, nDepth + 1);
        }
    }
    return nTop;
}

CGuiTreeView* CGuiTreeView::GetBranch(int nBranch)
{
    if (nBranch >= 0 && nBranch < GUI_TREEVIEW_MAX_BRANCHES)
    {
        return m_pBranches[nBranch];
    }
    return NULL;
}

int CGuiTreeView::GetDepth()
{
    int nDepth = -1;
    CGuiTreeView* pBranch = this;
    while (pBranch != NULL)
    {
        pBranch = pBranch->m_pParentBranch;
        nDepth++;
    }
    return nDepth;
}

void CGuiTreeView::Draw(float fElapsed)
{
    Update(fElapsed);
    if (m_pParentBranch == NULL)
    {
        if (!AurGUISetupViewport(m_cViewPort.m_nLeft, m_cViewPort.m_nTop,
                                 m_cViewPort.m_nWidth, m_cViewPort.m_nHeight,
                                 Vector(-1.0f, -1.0f, -1.0f), FALSE, 1.0f))
        {
            return;
        }
    }
    if (m_pParentBranch != NULL || !m_bHideRoot)
    {
        m_cLabel.Draw(fElapsed);
        if (m_nNumBranches > 0)
        {
            if (m_bCollapsed)
            {
                m_cCollapsed.Draw(fElapsed);
            }
            else
            {
                m_cExpanded.Draw(fElapsed);
            }
        }
    }
    if (!m_bCollapsed)
    {
        for (int i = 0; i < m_nNumBranches; i++)
        {
            m_pBranches[i]->Draw(fElapsed);
        }
    }
    if (m_pParentBranch == NULL)
    {
        AurGUICloseViewport();
    }
}

void CGuiTreeView::SetNextActiveBranch(int nDirection)
{
    if (nDirection == -1 && m_pParentBranch != NULL)
    {
        if (m_nBranchIndex != 0)
        {
            CGuiTreeView* pBranch = m_pParentBranch->GetBranch(m_nBranchIndex - 1);
            BOOL bCollapsed = pBranch->m_bCollapsed;
            SetActive(FALSE);
            pBranch->SetActive(TRUE);
            if (!bCollapsed)
            {
                pBranch->m_pBranches[pBranch->m_nNumBranches - 1]->SetActive(TRUE);
            }
        }
        else if (m_pParentBranch->m_pParentBranch != NULL || !m_bHideRoot)
        {
            m_pParentBranch->SetActive(TRUE);
            SetActive(FALSE);
        }
    }
    else if (nDirection == 1)
    {
        if (!m_bCollapsed)
        {
            m_pBranches[0]->SetActive(TRUE);
        }
        else if (m_pParentBranch != NULL)
        {
            if (m_nBranchIndex != m_pParentBranch->m_nNumBranches - 1)
            {
                SetActive(FALSE);
                m_pParentBranch->m_pBranches[m_nBranchIndex + 1]->SetActive(TRUE);
                return;
            }
            CGuiTreeView* pBranch = this;
            while (pBranch->m_pParentBranch != NULL)
            {
                if (pBranch->m_nBranchIndex != pBranch->m_pParentBranch->m_nNumBranches - 1)
                {
                    pBranch->m_pParentBranch->m_pBranches[pBranch->m_nBranchIndex]->SetActive(FALSE);
                    pBranch->m_pParentBranch->m_pBranches[pBranch->m_nBranchIndex + 1]->SetActive(TRUE);
                    return;
                }
                pBranch->SetActive(FALSE);
                pBranch = pBranch->m_pParentBranch;
            }
            pBranch = this;
            while (pBranch->m_pParentBranch != NULL)
            {
                pBranch->SetActive(TRUE);
                pBranch = pBranch->m_pParentBranch;
            }
            SetActive(TRUE);
        }
    }
}

CGuiTreeView* CGuiTreeView::GetActiveBranch()
{
    for (int i = 0; i < m_nNumBranches; i++)
    {
        if (m_pBranches[i]->GetActive())
        {
            return m_pBranches[i]->GetActiveBranch();
        }
    }
    return this;
}

void CGuiTreeView::HandleInputEvent(int nEvent, long nParam)
{
    if (!m_bActive)
    {
        return;
    }
    CGuiTreeView* pBranch = GetActiveBranch();
    do
    {
        if (nParam == -1 || nParam == 1)
        {
            switch (nEvent)
            {
            case GUIEVENT_ACTIVATE:
            case GUIEVENT_MOUSE_CLICK:
                pBranch->SetCollapsed(!pBranch->m_bCollapsed);
                break;
            case GUIEVENT_DOWN:
                pBranch->SetNextActiveBranch(1);
                break;
            case GUIEVENT_UP:
                pBranch->SetNextActiveBranch(-1);
                break;
            }
        }
        pBranch = GetActiveBranch();
    } while (pBranch->m_cLabel.m_cText.m_cParams.m_nStrRef == pBranch->m_nSeparatorStrRef);
    int nEventCount = m_lEvents.GetSize();
    for (int i = 0; i < nEventCount; i++)
    {
        CGuiControlEvent* pEvent = &m_lEvents[i];
        if (pEvent->m_nEvent == nEvent)
        {
            m_nEvent = nEvent;
            m_nEventParam = TRUE;
            (pEvent->m_pObject->*pEvent->m_pHandler)(pBranch, TRUE);
            return;
        }
    }
}

void CGuiTreeView::Load(CResGFF* pGFF, CResStruct& cStruct)
{
}
// PC 0x00520560
void CGui3DSceneView::SetExtent(const CGuiExtent& cExtent)
{
    m_pScene->SetExtent(cExtent);
    m_cExtent = cExtent;
}

// PC 0x005205A0
void CGui3DSceneView::Draw(float fElapsed)
{
    Update(fElapsed);
    AurGUIStopLayer();
    int nOldFrameBuffer = doframebuffer;
    BOOL bFrameBuffer = FALSE;
    if (m_pParent != NULL && m_pParent->AsCGuiPanel() != NULL &&
        m_pParent->AsCGuiPanel()->GetManager() != NULL &&
        m_pParent->AsCGuiPanel()->GetManager()->AsWarriorsManager() != NULL)
    {
        bFrameBuffer = !m_pParent->AsCGuiPanel()->GetManager()->AsWarriorsManager()->IsGameSceneSaved();
    }
    if (doframebuffer && !bFrameBuffer)
    {
        doframebuffer = bFrameBuffer;
    }
    m_pScene->Draw(fElapsed);
    doframebuffer = nOldFrameBuffer;
    AurGUIStartLayer();
}
