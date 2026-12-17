///////////////////////////////////////////////////////////////////////////////
//  cguicontrol.cpp
//
//  The controls the interface panels are built of.
///////////////////////////////////////////////////////////////////////////////

#include "cgui.h"
#include "resgff.h"
#include "../Aurora/aurora.h"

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
        if (pCapture && pCapture->AsCGuiControl())
        {
            if (nEvent == GUIEVENT_MOUSE_UP && m_bMouseClicks)
            {
                m_pParent->ReleaseMouse(this);
                int nY = pMouse->m_nY;
                int nX = pMouse->m_nX;
                CGuiObject* pFrame;
                if (AsScrollBar())
                {
                    pFrame = m_pParent->AsCGuiControl()->m_pParent;
                }
                else
                {
                    pFrame = m_pParent;
                }
                pMouse->GetGUILocalCoords(pFrame, nX, nY);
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
                            m_pParent->AsCGuiControl()->m_pParent, nX, nY);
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
// PC 0x0051E880
CGuiControl* CGuiNavigable::GetNextValidControl(int nDirection)
{
    CGuiControl* pControl = m_apMoveToControl[nDirection];
    while (pControl)
    {
        if (pControl->m_bEnabled)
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
// PC 0x0051EA70
void CGuiControl::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;

    m_cExtent.Load(pGFF, cStruct);
    SetExtent(m_cExtent);
    m_nID = pGFF->ReadFieldINT(&cStruct, "ID", bSuccess, -1);
    m_b6VertexPoly = pGFF->ReadFieldBYTE(&cStruct, "Obj_6VertexPoly", bSuccess, 0);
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
    if (nIndex != -1 &&
        GetTopForVisibleUnequal((short)nIndex) <= m_nTopVisibleItem)
    {
        return TRUE;
    }
    return FALSE;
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
    if (g_psDebugHitNames || !m_bIgnoreMouse)
    {
        return CGuiObject::HitCheckMouse(nX, nY);
    }
    return NULL;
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x005241C0
void CGuiButton::HandleInputEvent(int nEvent, long nParam)
{
    if (nParam)
    {
        if (nEvent != GUIEVENT_ACTIVATE && nEvent != GUIEVENT_MOUSE_CLICK &&
            nEvent != GUIEVENT_SELECT)
        {
            CGuiNavigable::HandleInputEvent(nEvent, nParam);
            return;
        }
        if (nEvent == GUIEVENT_MOUSE_CLICK)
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
                CGuiNavigable::HandleInputEvent(nEvent, nParam);
                return;
            }
        }

        if ((nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo) &&
            m_pParent)
        {
            CGuiPanel* pPanel;
            if (m_pParent->AsCGuiPanel())
            {
                pPanel = m_pParent->AsCGuiPanel();
            }
            else if (m_pParent->AsCGuiListBox())
            {
                pPanel = m_pParent->AsCGuiListBox()->m_pParent->AsCGuiPanel();
            }
            else
            {
                EXOWARNING(FALSE, "CGuiButton::HandleInputEvent - Afoot is a bad thing");
                CGuiNavigable::HandleInputEvent(nEvent, nParam);
                return;
            }
            if (pPanel->GetManager())
            {
                pPanel->GetManager()->PlayGuiSound(m_nClickSound);
            }
        }
    }
    CGuiNavigable::HandleInputEvent(nEvent, nParam);
}
// PC 0x005242D0
CGuiButtonToggle::CGuiButtonToggle()
{
    m_bToggled = FALSE;
    m_nToggleEvent = GUIEVENT_ACTIVATE;
    m_nClickSound = 0;
}
// PC 0x0051F040
void CGuiButtonToggle::Draw(float fElapsed)
{
    Update(fElapsed);
    if (m_bToggled)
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
    CGuiExtent::Intersection(
        CGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                 m_cHilite.GetInnerExtent()),
        CGuiExtent::Intersection(m_cToggleBorder.GetInnerExtent(),
                                 m_cToggleHilite.GetInnerExtent()));
    m_cText.SetExtent(cExtent);
}
// PC 0x00520A50
void CGuiButtonToggle::Load(CResGFF* pGFF, CResStruct& cStruct)
{
    int bSuccess;

    m_cToggleBorder.Load(pGFF, cStruct, "SELECTED");
    m_cToggleHilite.Load(pGFF, cStruct, "HILIGHTSELECTED");
    m_bToggled = pGFF->ReadFieldBYTE(&cStruct, "ISSELECTED", bSuccess, 0);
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
    CGuiExtent cInner = CGuiExtent::Intersection(
        CGuiExtent::Intersection(m_cBorder.GetInnerExtent(),
                                 m_cHilite.GetInnerExtent()),
        CGuiExtent::Intersection(m_cToggleBorder.GetInnerExtent(),
                                 m_cToggleHilite.GetInnerExtent()));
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
        m_bToggled = !m_bToggled;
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
    m_cThumb.Initialize(m_cExtent,
                        CGuiImageParams(cThumb, FALSE, 0, 0.0f,
                                        CGuiImageParams::ALIGNMENT_DEFAULT,
                                        1.0f, Vector(1.0f, 1.0f, 1.0f)));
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
// PC 0x0051F610
int CGuiSlider::GetValueFromPosition(int nPosition)
{
    CGuiExtent cExtent = m_cExtent;
    CGuiExtent cThumb = m_cThumb.m_cExtent;

    if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
    {
        int nOffset = nPosition - cExtent.m_nTop;
        if (nOffset > 0 && cThumb.m_nHeight < cExtent.m_nHeight)
        {
            int nRange = cExtent.m_nHeight - cThumb.m_nHeight;
            if (nOffset < nRange)
            {
                return nOffset * m_nMaxValue / nRange;
            }
            return m_nMaxValue;
        }
        return 0;
    }
    int nOffset = nPosition - cExtent.m_nLeft;
    if (nOffset > 0 && cThumb.m_nWidth < cExtent.m_nWidth)
    {
        int nRange = cExtent.m_nWidth - cThumb.m_nWidth;
        if (nOffset < nRange)
        {
            return nOffset * m_nMaxValue / nRange;
        }
        return m_nMaxValue;
    }
    return 0;
}
// PC 0x00524410
void CGuiSlider::HandleInputEvent(int nEvent, long nParam)
{
    bool bChanged = false;

    if (nEvent >= GUIEVENT_MOUSE_FIRST && nEvent <= GUIEVENT_MOUSE_LAST)
    {
        CGuiMouseInfo* pMouse = (CGuiMouseInfo*)nParam;
        int nY = pMouse->m_nY;
        int nX = pMouse->m_nX;
        pMouse->GetGUILocalCoords(m_pParent, nX, nY);

        CGuiObject* pCapture = m_pParent->m_pMouseCapture;
        if (pCapture && pCapture->AsCGuiControl() && m_nDragOffset >= 0)
        {
            if (nEvent != GUIEVENT_MOUSE_ENTER)
            {
                if (nEvent == GUIEVENT_MOUSE_UP)
                {
                    m_nDragOffset = -1;
                }
                CGuiNavigable::HandleInputEvent(nEvent, nParam);
                return;
            }

            int nValue = m_nCurValue;
            int nNewValue;
            if (m_cExtent.m_nHeight <= m_cExtent.m_nWidth)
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
            }
            else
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
            }
            if (nValue != nNewValue)
            {
                SetCurValue(nNewValue);
                bChanged = true;
            }
            if (m_nCurValue != nValue)
            {
                m_pParent->HandleInputEvent(GUIEVENT_SLIDER_CHANGED, m_nCurValue);
                nValue = m_nCurValue;

                int nEventCount = m_lEvents.num;
                for (int i = 0; i < nEventCount; i++)
                {
                    CGuiControlEvent* pEvent = &m_lEvents[i];
                    if (pEvent->m_nEvent == GUIEVENT_SLIDER_CHANGED &&
                        pEvent->m_pHandler != NULL)
                    {
                        m_nEvent = GUIEVENT_SLIDER_CHANGED;
                        m_nEventParam = nValue;
                        (pEvent->m_pObject->*pEvent->m_pHandler)(this, nValue);
                        break;
                    }
                }
            }
        }
        else if (nEvent == GUIEVENT_MOUSE_WHEEL)
        {
            int nValue = m_nCurValue;
            SetCurValue(nValue + pMouse->m_nWheel);
            bChanged = nValue != m_nCurValue;
            pMouse->m_bWheelEvent = FALSE;
        }
        else
        {
            if (nEvent == GUIEVENT_MOUSE_DOWN && m_cExtent.Contains(nX, nY))
            {
                m_nDragStartValue = m_nCurValue;
                if (m_cExtent.m_nHeight <= m_cExtent.m_nWidth)
                {
                    m_nDragOffset = nX - m_cThumb.m_cExtent.m_nLeft;
                }
                else
                {
                    m_nDragOffset = nY - m_cThumb.m_cExtent.m_nTop;
                }
                pMouse->m_bLeftClick = FALSE;
            }
            CGuiNavigable::HandleInputEvent(nEvent, nParam);
            return;
        }
    }
    else
    {
        if (nParam != 1 && nParam != -1)
        {
            CGuiNavigable::HandleInputEvent(nEvent, nParam);
            return;
        }
        if (m_cExtent.m_nHeight <= m_cExtent.m_nWidth)
        {
            if (nEvent == GUIEVENT_LEFT)
            {
                bChanged = m_nCurValue != 0;
                SetCurValue(m_nCurValue - 1);
            }
            else if (nEvent == GUIEVENT_RIGHT)
            {
                bChanged = m_nCurValue != m_nMaxValue;
                SetCurValue(m_nCurValue + 1);
            }
            else
            {
                CGuiNavigable::HandleInputEvent(nEvent, nParam);
                return;
            }
        }
        else
        {
            if (nEvent == GUIEVENT_DOWN)
            {
                bChanged = m_nCurValue != m_nMaxValue;
                SetCurValue(m_nCurValue + 1);
            }
            else if (nEvent == GUIEVENT_UP)
            {
                bChanged = m_nCurValue != 0;
                SetCurValue(m_nCurValue - 1);
            }
            else
            {
                CGuiNavigable::HandleInputEvent(nEvent, nParam);
                return;
            }
        }
    }

    if (bChanged && m_pParent)
    {
        CGuiPanel* pPanel;
        if (m_pParent->AsCGuiPanel())
        {
            pPanel = m_pParent->AsCGuiPanel();
        }
        else if (m_pParent->AsCGuiListBox())
        {
            pPanel = m_pParent->AsCGuiListBox()->m_pParent->AsCGuiPanel();
        }
        else
        {
            CGuiNavigable::HandleInputEvent(nEvent, nParam);
            return;
        }
        if (pPanel->GetManager())
        {
            pPanel->GetManager()->PlayGuiSound(m_nSlideSound);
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
// PC 0x00522180
CGuiScrollBar::CGuiScrollBar()
{
    m_bDrawMode = 0;
    m_bHilightOnOver = FALSE;
    m_nMaxValue = 0;
    m_nCurValue = 0;
    m_nVisibleValue = 0;
    m_nTopValue = 0;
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
        m_cArrow.m_cParams.m_nDrawStyle = GUI_IMAGE_DRAW_STYLE_NORMAL;
        m_cArrow.SetExtent(cArrow);
        m_cArrow.Draw(fElapsed);
    }
    if (bDrawBottomArrow)
    {
        if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
        {
            cArrow.m_nTop = m_cExtent.GetBottom() - cArrow.m_nHeight;
            m_cArrow.m_cParams.m_nDrawStyle = GUI_IMAGE_DRAW_STYLE_FLIP_VERTICAL;
        }
        else
        {
            cArrow.m_nLeft = m_cExtent.GetRight() - cArrow.m_nWidth;
            m_cArrow.m_cParams.m_nDrawStyle = GUI_IMAGE_DRAW_STYLE_FLIP_HORIZONTAL;
        }
        m_cArrow.SetExtent(cArrow);
        m_cArrow.Draw(fElapsed);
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
    CGuiExtent cThumb = m_cThumb.m_cExtent;
    CGuiExtent cArrow = m_cArrow.m_cExtent;
    CGuiExtent cExtent = m_cExtent;

    if (m_cExtent.m_nHeight > m_cExtent.m_nWidth)
    {
        int nStart = cExtent.m_nTop + cArrow.m_nHeight < 0 ?
                     0 : cExtent.m_nTop + cArrow.m_nHeight;
        int nRange = cExtent.m_nHeight - 2 * cArrow.m_nHeight - cThumb.m_nHeight;
        if (nRange < 1)
        {
            nRange = 1;
        }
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
    int nStart = cArrow.m_nWidth + cExtent.m_nLeft < 0 ?
                 0 : cArrow.m_nWidth + cExtent.m_nLeft;
    int nRange = cExtent.m_nWidth - 2 * cArrow.m_nWidth - cThumb.m_nWidth;
    if (nRange < 1)
    {
        nRange = 1;
    }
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
