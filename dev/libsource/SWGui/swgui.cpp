#include "swgui.h"
#include "exobase.h"
#include "exoresman.h"
#include "exoinput.h"
#include "resgff.h"
#include "twodimarray.h"
#include <string.h>

#define SWGUI_DEBUG 0

static inline void TraceToolTip();
static inline void TraceGuiManager();

BOOL g_bDrawSafeRegion = FALSE;

CExoString CSWGuiManager::FULLSCREEN_BGS[5] = {
    "back", "store", "pazaak", "map", "comp"
};

char* g_asMouseCursorNames[] = {
    "", "gui_mp_defaultu", "gui_mp_defaultd", "gui_mp_walku",
    "gui_mp_walkd", "gui_mp_invalidu", "gui_mp_invalid", "gui_mp_bashu",
    "gui_mp_bashd", "gui_mp_bashup", "gui_mp_bashdp", "gui_mp_talku",
    "gui_mp_talkd", "gui_mp_notalku", "gui_mp_notalkd", "gui_mp_followu",
    "gui_mp_followd", "gui_mp_examineu", "gui_mp_examined", "gui_mp_noexamu",
    "gui_mp_noexamd", "gui_mp_transu", "gui_mp_transd", "gui_mp_dooru",
    "gui_mp_doord", "gui_mp_useu", "gui_mp_used", "gui_mp_useup",
    "gui_mp_usedp", "gui_mp_magicu", "gui_mp_magicd", "gui_mp_nomagicu",
    "gui_mp_nomagicd", "gui_mp_dismineu", "gui_mp_dismined", "gui_mp_dismineup",
    "gui_mp_disminedp", "gui_mp_recmineu", "gui_mp_recmined", "gui_mp_recmineup",
    "gui_mp_recminedp", "gui_mp_locku", "gui_mp_lockd", "gui_mp_doorup",
    "gui_mp_doordp", "gui_mp_selectu", "gui_mp_selectd", "gui_mp_createu",
    "gui_mp_created", "gui_mp_nocreatu", "gui_mp_nocreatd", "gui_mp_killu",
    "gui_mp_killd", "gui_mp_nokillu", "gui_mp_nokilld", "gui_mp_healu",
    "gui_mp_heald", "gui_mp_nohealu", "gui_mp_noheald", "gui_mp_pickupu",
    "gui_mp_pickupd", "gui_mp_arrun00", "gui_mp_arrun01", "gui_mp_arrun02",
    "gui_mp_arrun03", "gui_mp_arrun04", "gui_mp_arrun05", "gui_mp_arrun06",
    "gui_mp_arrun07", "gui_mp_arrun08", "gui_mp_arrun09", "gui_mp_arrun10",
    "gui_mp_arrun11", "gui_mp_arrun12", "gui_mp_arrun13", "gui_mp_arrun14",
    "gui_mp_arrun15", "gui_mp_arwalk00", "gui_mp_arwalk01", "gui_mp_arwalk02",
    "gui_mp_arwalk03", "gui_mp_arwalk04", "gui_mp_arwalk05", "gui_mp_arwalk06",
    "gui_mp_arwalk07", "gui_mp_arwalk08", "gui_mp_arwalk09", "gui_mp_arwalk10",
    "gui_mp_arwalk11", "gui_mp_arwalk12", "gui_mp_arwalk13", "gui_mp_arwalk14",
    "gui_mp_arwalk15",
};

Vector CSWGuiManager::DISABLED_TEXT(0.0f, 0.33f, 0.49f);
Vector CSWGuiManager::COLOR_YELLOW(0.98f, 1.0f, 0.0f);

void AurGUIStartLayer();
void AurGUIStopLayer();
int AurGUISetupViewport(int nX, int nY, int nWidth, int nHeight,
                        const Vector& vColor, bool bScissor, float fAlpha);
void AurGUICloseViewport();
// PC 0x00409DC0  Xbox 0x002FB2D0
int CSWGuiExtent::Load(CResGFF* pGFF, CResStruct& cStruct)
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
// PC 0x00409E60  Xbox 0x002FB370
void CSWGuiPanel::HandleInputEvent(int nEvent, int nState)
{
    if (m_pActiveControl != NULL)
    {
        m_pActiveControl->HandleInputEvent(nEvent, nState);
    }
}

#include "swguiingame.h"
#include "nwccreature.h"
#include "nwcanimbase.h"

#include "appmanager.h"
#include "clientexoapp.h"
#include "clientexoappinternal.h"
#include "clientoptions.h"
#include "aurora.h"
#include "aurcamera.h"
// PC 0x0040BAD0  Xbox 0x002FBFC0
CSWGuiManager::CSWGuiManager()
    : m_lPanels(0),
      m_lModalPanels(0)
{
    m_nWidth = 0;
    m_nHeight = 0;
    m_nBackgroundPanels = 0;
#ifndef _XBOX
    m_nCountedPanels = 0;
#endif
    m_nLastKeyTime = 0;
    m_nLastDirection = 0;
    m_pSafeRegionPanel = NULL;
    m_pSafeRegionBorder = NULL;
#ifndef _XBOX
    m_pPCBackground = NULL;
    m_sBackground = "800x600";
#endif
#ifndef _XBOX
    m_sBackground = m_sBackground + FULLSCREEN_BGS[0];
#endif
#ifndef _XBOX
    m_pMouseOverControl = NULL;
#endif
#ifndef _XBOX
    m_pMouseCapture = NULL;
#endif
#ifndef _XBOX
    m_nMouseCaptureType = 0;
    m_bLeftMouseDown = 0;
    m_bRightMouseDown = 0;
    m_pLastMouseOverControl = NULL;
    m_pKeyFocus = NULL;
    m_pMouseCursor = NULL;
    m_pMouseScene = NULL;
    m_resCursor = "";
    m_bCursorCentered = 0;
    m_nMouseCursor = 1;
    m_pToolTipPanel = new CSWGuiToolTipPanel(this);
    m_fToolTipTimer = 0;
    m_bToolTipShown = 0;
    m_pToolTipControl = NULL;
    m_bToolTipDisabled = FALSE;
    m_pToolTipDisabledControl = NULL;
    m_pDragControl = NULL;
#endif
    m_apGuiSounds = NULL;
    m_nGuiSounds = 0;
#ifndef _XBOX
    g_pGuiMan = this;
    m_nLastInputEvent = 0;
    if (g_pAppManager->m_pClientExoApp->GetClientOptions() != NULL)
    {
        double fToolTipDelay =
            g_pAppManager->m_pClientExoApp->GetClientOptions()->m_fToolTipDelay;
        m_fToolTipDelay = fToolTipDelay;
    }
#endif
#ifndef _XBOX
    m_nOldMouseX = -1;
    m_nOldMouseY = -1;
#endif
}
// PC 0x0040BC70  Xbox 0x002FC030
void CSWGuiManager::AddPanel(CSWGuiPanel* pPanel, int nFlags, BOOL bPlaySound)
{
    if (pPanel != NULL)
    {
        if (bPlaySound)
        {
            PlayGuiSound(pPanel->m_nOpenSound);
        }
        if (GetPosInPanelList(pPanel) != -1)
        {
            if (pPanel->m_nExitState == CSWGuiPanel::EXITSTATE_DELETE ||
                pPanel->m_nExitState != 0)
            {
                pPanel->m_bDeferredRemoval = 0;
                pPanel->m_nExitState = 0;
                if (nFlags & SWGUI_PANEL_FLAG_PUSH_MODAL)
                {
                    PushModalPanel(pPanel);
                }
                pPanel->OnPanelAdded();
                DetermineNeedToDraw();
            }
        }
        else
        {
            pPanel->m_bModal = (nFlags & SWGUI_PANEL_FLAG_MODAL) != 0;
#ifndef _XBOX
            pPanel->m_bOverlay = (nFlags & SWGUI_PANEL_FLAG_OVERLAY) != 0;
#endif
            if (pPanel->m_bModal)
            {
                m_nBackgroundPanels++;
            }
#ifndef _XBOX
            if ((pPanel->m_bOverlay) == 0)
            {
                m_nCountedPanels++;
            }
#endif
            m_lPanels.Add(pPanel);
            if (nFlags & SWGUI_PANEL_FLAG_PUSH_MODAL)
            {
                PushModalPanel(pPanel);
            }
            pPanel->OnPanelAdded();
            DetermineNeedToDraw();
        }
    }
}
// PC 0x0040BD20  Xbox 0x002FC0D0
void CSWGuiManager::SendPanelToBack(CSWGuiPanel* pPanel)
{
    if (m_lModalPanels.IndexOf(pPanel) == -1)
    {
        int nIndex = m_lPanels.IndexOf(pPanel);

        if (nIndex != -1)
        {
            m_lPanels.DelIndex(nIndex);
            m_lPanels.Insert(pPanel, 0);
        }
        DetermineNeedToDraw();
    }
}

// Dead code: not in the PC executable
void CSWGuiManager::BringPanelForward(CSWGuiPanel* pPanel)
{
    if (GetPosInModalStack(pPanel) == -1)
    {
        int nPosition = m_lPanels.IndexOf(pPanel);
        if (nPosition != -1 && nPosition < m_lPanels.num - 1)
        {
            m_lPanels.DelIndex(nPosition);
            m_lPanels.Insert(pPanel, nPosition + 1);
        }
        DetermineNeedToDraw();
    }
}

// Dead code: not in the PC executable
void CSWGuiManager::SendPanelBack(CSWGuiPanel* pPanel)
{
    if (GetPosInModalStack(pPanel) == -1)
    {
        int nPosition = m_lPanels.IndexOf(pPanel);
        if (nPosition != -1 && nPosition > 0)
        {
            m_lPanels.DelIndex(nPosition);
            m_lPanels.Insert(pPanel, nPosition - 1);
        }
        DetermineNeedToDraw();
    }
}
// PC 0x00409EE0  Xbox 0x002FB390
void CSWGuiManager::GetSafeMargin(int& nX, int& nY)
{
    nX = SAFE_MARGIN_X;
    nY = SAFE_MARGIN_Y;
}
// PC 0x00409F00  Xbox 0x002FBBC0
int CSWGuiManager::LoadGuiSounds()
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
    if (p2DA->m_nNumRows > 0)
    {
        CExoString sSoundResRef;

        int nNumRows = p2DA->m_nNumRows;
        m_nGuiSounds = nNumRows;
        m_apGuiSounds = new CExoSoundSource*[m_nGuiSounds];
        if (m_apGuiSounds != NULL)
        {
            for (int i = 0; i < m_nGuiSounds; i++)
            {
                if (p2DA->GetCExoStringEntry(i, "SoundResRef",
                                             &sSoundResRef))
                {
                    m_apGuiSounds[i] =
                        new CExoSoundSource(sSoundResRef);
                    if (m_apGuiSounds[i] != NULL)
                    {
                        m_apGuiSounds[i]->SetPriorityGroup(CExoSound::PRIORITY_GROUP_GUI);
                    }
                }
            }
        }
    }
    delete p2DA;
    return 1;
}
// PC 0x0040A0D0  Xbox 0x002FB3B0
void CSWGuiManager::UnloadGuiSounds()
{
    if (m_apGuiSounds != NULL)
    {
        for (int i = 0; i < m_nGuiSounds; i++)
        {
            if (m_apGuiSounds[i] != NULL)
            {
                delete m_apGuiSounds[i];
                m_apGuiSounds[i] = NULL;
            }
        }
        delete m_apGuiSounds;
        m_apGuiSounds = NULL;
    }
    m_nGuiSounds = 0;
}
// PC 0x0040A140  Xbox 0x002FB410
void CSWGuiManager::PlayGuiSound(char nSound)
{
    if (nSound != -1 && nSound < m_nGuiSounds)
    {
        if (m_apGuiSounds != NULL && m_apGuiSounds[nSound] != NULL)
        {
            m_apGuiSounds[nSound]->Play();
        }
    }
}

#ifndef _XBOX
BOOL CSWGuiManager::HandleLMouseUp()  // PC 0x0040A170
{
    BOOL bHandled = FALSE;

    if (m_pMouseCapture != NULL)
    {
        if (m_nMouseCaptureType == 1)
        {
            m_pMouseCapture->HandleLMouseUp();
            bHandled = TRUE;
        }
        else
        {
            bHandled = FALSE;
        }
    }
    m_bLeftMouseDown = 0;
    return bHandled;
}
#endif

#ifndef _XBOX
BOOL CSWGuiManager::HandleRMouseUp()  // PC 0x0040A1A0
{
    BOOL bHandled = FALSE;

    if (m_pMouseCapture != NULL)
    {
        if (m_nMouseCaptureType == 4)
        {
            m_pMouseCapture->HandleRMouseUp();
            bHandled = TRUE;
        }
        else
        {
            bHandled = FALSE;
        }
    }
    return bHandled;
}
#endif

#ifndef _XBOX
void CSWGuiManager::CaptureMouse(CSWGuiObject* pObject, int nType)  // PC 0x0040A1C0
{
    if (m_pMouseCapture != NULL)
    {
        m_pMouseCapture->HandleLoseMouseFocus();
    }
    m_pMouseCapture = pObject;
    m_nMouseCaptureType = nType;
}
#endif

#ifndef _XBOX
void CSWGuiManager::ReleaseMouse(CSWGuiObject* pObject)  // PC 0x0040A200
{
    if (pObject != NULL && m_pMouseCapture == pObject)
    {
        m_pMouseCapture = NULL;
        pObject->HandleLoseMouseFocus();
    }
    m_nMouseCaptureType = 0;
}
#endif

#ifndef _XBOX
void CSWGuiManager::DeactivateSoftwareMouse()  // PC 0x0040A230
{
    if (m_pMouseScene != NULL)
    {
        delete m_pMouseScene;
        m_pMouseScene = NULL;
    }
    if (m_pMouseCursor != NULL)
    {
        m_pMouseCursor = NULL;
    }
}
#endif
// PC 0x0040A260
void CSWGuiManager::HideSoftwareMouse()
{
#ifndef _XBOX
    DeactivateSoftwareMouse();
#endif
}

#ifndef _XBOX
void CSWGuiManager::SetSoftwareMouseCursor(int nCursor, BOOL bCentered,  // PC 0x0040A270
                                           BOOL bForce)
{
    m_nMouseCursor = nCursor;
    if (bForce)
    {
        nCursor += nCursor % 2;
    }
    m_resCursor = g_asMouseCursorNames[nCursor];
    if (m_pMouseCursor != NULL)
    {
        m_pMouseCursor->ReplaceTexture("", m_resCursor.GetResRefStr());
        if (bCentered != m_bCursorCentered)
        {
            char* sAnimation = "center";

            if (!bCentered)
            {
                sAnimation = "default";
            }
            m_pMouseCursor->PlayAnimation(sAnimation, 1.0f, 0, 0);
            m_pMouseCursor->AnimateExternal(1.0f);
            m_pMouseCursor->PlayAnimation("", 0.0f,
                                                  Gob::ANIMATION_FLAG_STOP, 0);
        }
    }
    m_bCursorCentered = bCentered;
}
#endif

#ifndef _XBOX
void CSWGuiManager::ChangeToolTipText(const CExoString& sText)  // PC 0x0040A340
{
    if (m_pToolTipPanel != NULL)
    {
        m_pToolTipPanel->SetToolTipText(sText);
    }
}
#endif

#ifndef _XBOX
void CSWGuiManager::ReloadToolTipPanel()  // PC 0x0040A350
{
    if (m_pToolTipPanel != NULL)
    {
        delete m_pToolTipPanel;
    }
    m_pToolTipPanel = new CSWGuiToolTipPanel(this);
}
#endif

#ifndef _XBOX
void CSWGuiManager::StoreCurrentMousePosition()  // PC 0x0040A3D0
{
    m_nOldMouseX = m_nMouseX;
    m_nOldMouseY = m_nMouseY;
}
#endif
// PC 0x0040A3E0
CExoString CSWGuiManager::GetScreenResolutionString(unsigned long nWidth,
                                                    unsigned long nHeight)
{
    if (nWidth == 1024)
    {
        if (nHeight == 768)
        {
            return CExoString("1024x768");
        }
    }
    else if (nWidth == 1280)
    {
        if (nHeight == 960)
        {
            return CExoString("1280x960");
        }
        if (nHeight == 1024)
        {
            return CExoString("1280x1024");
        }
    }
    else if (nWidth == 1600 && nHeight == 1200)
    {
        return CExoString("1600x1200");
    }
    return CExoString("800x600");
}
// PC 0x0040A4A0  Xbox 0x002FB440
CSWGuiExtent CSWGuiExtent::Intersection(const CSWGuiExtent& extentFirst,
                                        const CSWGuiExtent& extentSecond)
{
    CSWGuiExtent extentResult;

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
// PC 0x0040A520  Xbox 0x002FB4C0
CSWGuiExtent CSWGuiExtent::Union(const CSWGuiExtent& extentFirst,
                                 const CSWGuiExtent& extentSecond)
{
    CSWGuiExtent extentResult;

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
// PC 0x0040A5A0  Xbox 0x002FB540
void CSWGuiPanel::SetExtent(const CSWGuiExtent& cExtent)
{
    CSWGuiExtent cBorderExtent;

    m_cExtent = cExtent;
    cBorderExtent.m_nLeft = 0;
    cBorderExtent.m_nTop = 0;
    cBorderExtent.m_nWidth = cExtent.m_nWidth;
    cBorderExtent.m_nHeight = cExtent.m_nHeight;
    m_pBorder->SetExtent(cBorderExtent);
}
// PC 0x0040A600  Xbox 0x002FB5A0
void CSWGuiPanel::CenterPanel()
{
    m_cExtent.m_nLeft = (m_pManager->m_nWidth - m_cExtent.m_nWidth) / 2;
    m_cExtent.m_nTop = (m_pManager->m_nHeight - m_cExtent.m_nHeight) / 2;
#ifndef _XBOX
    m_bPositioned = 1;
#endif
}
// PC 0x0040A630  Xbox 0x002FB640
void CSWGuiPanel::SetActiveControl(CSWGuiControl* pControl, BOOL bPlaySound)
{
    if (m_pActiveControl != pControl)
    {
        if (m_pActiveControl != NULL)
        {
            m_pActiveControl->HandleInputEvent(1, 1);
        }
        m_pActiveControl = pControl;
        if (pControl != NULL)
        {
            pControl->HandleInputEvent(GUIEVENT_MOUSE_ENTER, 1);
            if (bPlaySound && m_pManager != NULL)
            {
                m_pManager->PlayGuiSound(pControl->m_nFocusSound);
            }
        }
    }
}
// PC 0x0040A680  Xbox 0x002FB780
void CSWGuiPanel::StartLoadFromLayout(const CResRef& cLayout)
{
    if (!m_bLoadingLayout)
    {
        CResGFF* pGFF = new CResGFF(RESTYPE_GUI, "GUI ", cLayout);

        m_pLayout = pGFF;
        if (pGFF->Demand() != NULL)
        {
            CResStruct cStruct;
            CResStruct cBorder;
            BOOL bSuccess;

            pGFF->GetTopLevelStruct(&cStruct);
            m_cExtent.Load(pGFF, cStruct);
            m_vColor = pGFF->ReadFieldVector(&cStruct, "COLOR", bSuccess,
                                             Vector(-1.0f, -1.0f, -1.0f));
            if (pGFF->GetStructFromStruct(&cBorder, &cStruct, "BORDER"))
            {
                {
                    CExoString sBorder("BORDER");

                    m_pBorder->Load(pGFF, cStruct, sBorder);
                }
                CSWGuiExtent cExtent;

                cExtent.m_nLeft = 0;
                cExtent.m_nTop = 0;
                cExtent.m_nWidth = m_cExtent.m_nWidth;
                cExtent.m_nHeight = m_cExtent.m_nHeight;
                m_pBorder->SetExtent(cExtent);
            }
            else
            {
                CResRef cDefault("");

                CSWGuiBorderParams& cParams = m_pBorder->m_cParams;

                CResRef* pFill = &pGFF->ReadFieldCResRef(&cStruct, "BACKGROUND",
                                                         bSuccess, cDefault);

                cParams.SetFillImage(*pFill, FALSE);
            }
            SetAlpha(pGFF->ReadFieldFLOAT(&cStruct, "ALPHA", bSuccess, 1.0f));
            pGFF->GetList(&m_lLayoutControls, &cStruct, "CONTROLS");
            m_bLoadingLayout = 1;
        }
    }
}
// PC 0x0040A870  Xbox 0x002FB9A0
void CSWGuiPanel::SetBackground(const CResRef& cBackground)
{
    m_pBorder->m_cParams.SetFillImage(cBackground, FALSE);
}
// PC 0x0040A890  Xbox 0x002FB9C0
void CSWGuiPanel::ConnectControlMoves()
{
    int nControls = m_lControls.num;

    for (int i = 0; i < nControls; i++)
    {
        CSWGuiControl* pControl = m_lControls.element[i];

        if (pControl != NULL)
        {
            CSWGuiNavigable* pNavigable = pControl->AsNavigable();

            if (pNavigable != NULL)
            {
                for (int j = 0; j < 4; j++)
                {
                    int nMoveTo = pNavigable->GetMoveToControl(j);

                    if (nMoveTo < 0 || nMoveTo >= nControls)
                    {
                        pNavigable->SetMoveToControl(j, NULL);
                    }
                    else
                    {
                        pNavigable->SetMoveToControl(
                            j, m_lControls.element[nMoveTo]);
                    }
                }
            }
        }
    }
}
// PC 0x0040A900
CExoString CSWGuiPanel::GetFullScreenBG()
{
    CExoString sBackground = CSWGuiManager::GetScreenResolutionString(
        g_nScreenWidth, g_nScreenHeight);

#ifndef _XBOX
    sBackground = sBackground + CSWGuiManager::FULLSCREEN_BGS[m_nBackground];
#endif
    return sBackground;
}
// PC 0x0040A9C0
void CSWGuiPanel::ResetFont()
{
#ifndef _XBOX
    if (m_bUseFont)
    {
        for (int i = 0; i < m_lControls.num; i++)
        {
            if (m_lControls.element[i] != NULL)
            {
                m_lControls.element[i]->ReSetFont();
            }
        }
    }
#endif
}
// PC 0x0040AA00
void CSWGuiPanel::GetExtentAccountingForPanelOffset(CSWGuiExtent* pExtent)
{
    *pExtent = m_cExtent;
    if (m_bModal)
    {
        pExtent->m_nLeft += (m_pManager->m_nWidth - pExtent->m_nWidth) / 2;
        pExtent->m_nTop += (m_pManager->m_nHeight - pExtent->m_nHeight) / 2;
    }
    else
    {
        if (m_bCenterHorizontal)
        {
            pExtent->m_nLeft += (m_pManager->m_nWidth - 640) / 2;
        }
        if (m_bCenterVertical)
        {
            pExtent->m_nTop += (m_pManager->m_nHeight - 480) / 2;
        }
    }
}
// PC 0x0040AAA0  Xbox 0x002FBA30
CSWGuiManager::~CSWGuiManager()
{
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
#ifndef _XBOX
    if (m_pPCBackground != NULL)
    {
        delete m_pPCBackground;
        m_pPCBackground = NULL;
    }
#endif
#ifndef _XBOX
    DeactivateSoftwareMouse();
    if (m_pToolTipPanel != NULL)
    {
        delete m_pToolTipPanel;
        m_pToolTipPanel = NULL;
    }
#endif
    UnloadGuiSounds();
#ifndef _XBOX
    g_pGuiMan = NULL;
#endif
}
// PC 0x0040AB70  Xbox 0x002FBAC0
int CSWGuiManager::GetPosInModalStack(CSWGuiPanel* pPanel)
{
    for (int i = 0; i < m_lModalPanels.num; i++)
    {
        if (m_lModalPanels.element[i] == pPanel)
        {
            return i;
        }
    }
    return -1;
}
// PC 0x0040BD70  Xbox 0x002FC120
BOOL CSWGuiManager::PanelExists(CSWGuiPanel* pPanel)
{
    return GetPosInPanelList(pPanel) != -1;
}
// PC 0x0040BD90  Xbox 0x002FC140
int CSWGuiManager::PushModalPanel(CSWGuiPanel* pPanel)
{
    if (pPanel == NULL)
    {
        return 0;
    }
#ifndef _XBOX
    if (m_pMouseOverControl != NULL)
    {
        m_pMouseOverControl->HandleMouseOver(FALSE);
    }
#endif
    if (GetPosInPanelList(pPanel) == -1)
    {
        AddPanel(pPanel, 0, TRUE);
    }
    if (GetPosInModalStack(pPanel) != -1)
    {
        return 0;
    }
#ifndef _XBOX
    if (m_pKeyFocus != NULL)
    {
        m_pKeyFocus->HandleFocusChange(FALSE);
    }
#endif
    m_lModalPanels.Add(pPanel);
    return 1;
}
// PC 0x0040ABA0  Xbox 0x002FBAF0
int CSWGuiManager::GetPosInPanelList(CSWGuiPanel* pPanel)
{
    for (int i = 0; i < m_lPanels.num; i++)
    {
        if (m_lPanels.element[i] != NULL && m_lPanels.element[i] == pPanel)
        {
            return i;
        }
    }
    return -1;
}
// PC 0x0040ABE0
int CSWGuiManager::HitCheckMouse(int nX, int nY, CSWGuiPanel** ppPanel,
                                 CSWGuiControl** ppControl, BOOL bModalOnly)
{
    int nModalCount = m_lModalPanels.num;

    if (nModalCount != 0)
    {
        CSWGuiControl* pHit =
            m_lModalPanels.element[nModalCount - 1]->HitCheckMouse(nX, nY);

        if (ppPanel != NULL)
        {
            if (pHit != NULL)
            {
                *ppPanel = m_lModalPanels.element[nModalCount - 1];
            }
            else
            {
                *ppPanel = NULL;
            }
        }
        if (ppControl != NULL)
        {
            *ppControl = pHit;
        }
        return (int)pHit;
    }
    for (int i = m_lPanels.num - 1; i >= 0; i--)
    {
        CSWGuiControl* pHit = m_lPanels.element[i]->HitCheckMouse(nX, nY);

        if (pHit != NULL)
        {
            if (ppPanel != NULL)
            {
                *ppPanel = m_lPanels.element[i];
            }
            if (ppControl != NULL)
            {
                *ppControl = pHit;
            }
            return 1;
        }
    }
    if (ppPanel != NULL)
    {
        *ppPanel = NULL;
    }
    if (ppControl != NULL)
    {
        *ppControl = NULL;
    }
    return 0;
}
// PC 0x0040BE00  Xbox 0x002FC190
CSWGuiPanel* CSWGuiManager::PopModalPanel()
{
    int nPanels = m_lModalPanels.num;
    if (nPanels == 0)
    {
        return NULL;
    }
    CSWGuiPanel* pPanel = m_lModalPanels.element[nPanels - 1];
    CExoArrayList<CSWGuiPanel*>* pModalPanels = &m_lModalPanels;
    pModalPanels->DelIndex(nPanels - 1);
    DetermineNeedToDraw();
#ifndef _XBOX
    if (m_lModalPanels.num > 0)
    {
        if (pModalPanels->element[m_lModalPanels.num - 1]
                ->GetActiveControl() != NULL)
        {
            pModalPanels->element[m_lModalPanels.num - 1]
                ->GetActiveControl()
                ->HandleFocusChange(TRUE);
        }
    }
#endif
    return pPanel;
}

// Dead code: not in the PC executable
void CSWGuiManager::BringPanelToFront(CSWGuiPanel* pPanel)
{
    if (GetPosInModalStack(pPanel) == -1)
    {
        int nPosition = m_lPanels.IndexOf(pPanel);
        if (nPosition != -1)
        {
            m_lPanels.DelIndex(nPosition);
            m_lPanels.Add(pPanel);
        }
        DetermineNeedToDraw();
    }
}
// PC 0x0040ACC0  Xbox 0x002FBB20
void CSWGuiManager::DetermineNeedToDraw()
{
    BOOL bBackgroundFound = FALSE;

    int nModalPanels = m_lModalPanels.num;

    for (int i = nModalPanels - 1; i >= 0; i--)
    {
        CSWGuiPanel* pPanel = m_lModalPanels.element[i];

        if (pPanel != NULL)
        {
            if (pPanel->m_bVisible)
            {
                if (bBackgroundFound)
                {
                    pPanel->m_bNeedsDraw = 0;
                }
                else
                {
                    pPanel->m_bNeedsDraw = 1;
                    if (pPanel->m_bModal)
                    {
                        bBackgroundFound = TRUE;
#ifndef _XBOX
                        m_sBackground = pPanel->GetFullScreenBG();
#endif
                    }
                }
            }
        }
    }
    int nPanels = m_lPanels.num;
    for (int j = nPanels - 1; j >= 0; j--)
    {
        CSWGuiPanel* pPanel = m_lPanels.element[j];

        if (pPanel != NULL)
        {
            if ((pPanel->m_bVisible) && GetPosInModalStack(pPanel) == -1)
            {
                if (bBackgroundFound)
                {
                    pPanel->m_bNeedsDraw = 0;
                }
                else
                {
                    pPanel->m_bNeedsDraw = 1;
                    if (pPanel->m_bModal)
                    {
                        bBackgroundFound = TRUE;
#ifndef _XBOX
                        m_sBackground = pPanel->GetFullScreenBG();
#endif
                    }
                }
            }
        }
    }
}
// PC 0x0040ADF0  Xbox 0x002FBD70
BOOL CSWGuiManager::IsOnTop(CSWGuiPanel* pPanel)
{
    int nIndex = m_lModalPanels.num - 1;

    while (nIndex >= 0)
    {
        if (m_lModalPanels.element[nIndex]->m_nExitState == 0)
        {
            return m_lModalPanels.element[nIndex] == pPanel;
        }
        nIndex--;
    }
    nIndex = m_lPanels.num - 1;
    while (nIndex >= 0)
    {
        if (m_lPanels.element[nIndex]->m_nExitState == 0)
        {
            return m_lPanels.element[nIndex] == pPanel;
        }
        nIndex--;
    }
    return FALSE;
}

#ifndef _XBOX
void CSWGuiManager::DrawPCBG(float fElapsed)  // PC 0x0040AE80
{
    AurGUIStartLayer();

    if (AurGUISetupViewport(0, 0, m_nWidth, m_nHeight, Vector(), false, 1.0f) !=
        0)
    {
        if (m_pPCBackground == NULL)
        {
            m_pPCBackground = new CSWGuiLabel();
            CResRef cBackground(m_sBackground);

            m_pPCBackground->Initialize(
                CSWGuiExtent(0, 0, m_nWidth, m_nHeight), CSWGuiTextParams(),
                CSWGuiBorderParams(CResRef(), CResRef(), cBackground,
                                   0, 0, 1.0f, Vector(1.0f, 1.0f, 1.0f), 0), 1.0f);
        }
        {
            CResRef cFill(m_sBackground);

            m_pPCBackground->m_cBorder.m_cParams.SetFillImage(cFill, FALSE);
            CSWGuiBorderParams& cParams = m_pPCBackground->m_cBorder.m_cParams;
            cParams.m_nFillStyle = CSWGuiBorderParams::FILL_STYLE_BACKGROUND;
        }
        m_pPCBackground->Draw(fElapsed);
        AurGUICloseViewport();
    }
    AurGUIStopLayer();
}
#endif

inline CAurCamera* CSWGuiScene::GetCamera()
{
    return m_pCamera;
}

#ifndef _XBOX
int CSWGuiManager::ActivateSoftwareMouse()  // PC 0x0040B060
{
    m_pMouseScene = new CSWGuiScene();
    if (m_pMouseScene == NULL)
    {
        return 0;
    }
    {
        CSWGuiExtent cExtent(0, 0, m_nWidth, m_nHeight);
        m_pMouseScene->SetExtent(cExtent);
    }
    m_pMouseCursor = m_pMouseScene->AddModel("gui_mouse", -1);
    if (m_pMouseCursor == NULL)
    {
        return 0;
    }
    m_pMouseCursor->ReplaceTexture("", m_resCursor.GetResRefStr());
    m_pMouseScene->GetCamera()->SetPosition(
        Vector(m_nWidth * 0.5f * 0.01f, m_nHeight * 0.5f * 0.01f, m_nWidth * 5.8f / 640.0f));
    m_pMouseCursor->SetPosition(
        Vector(m_nMouseX * 0.01f, (m_nHeight - m_nMouseY) * 0.01f, 0.0f));
    if (m_bCursorCentered)
    {
        m_pMouseCursor->PlayAnimation("center", 1.0f, 0, 0);
        m_pMouseCursor->AnimateExternal(1.0f);
        m_pMouseCursor->PlayAnimation("", 0.0f, Gob::ANIMATION_FLAG_STOP, 0);
    }
    m_pMouseCursor->SetIllumination(Vector(1.0f, 1.0f, 1.0f), 1);
    return 1;
}
#endif

#ifndef _XBOX
void CSWGuiManager::ShowSoftwareMouse()  // PC 0x0040B290
{
    if (m_pMouseCursor == NULL)
    {
        ActivateSoftwareMouse();
    }
}
#endif

#ifndef _XBOX
int CSWGuiManager::HandleKeyPress(int nKey)  // PC 0x0040B2A0
{
    if (m_lModalPanels.num != 0)
    {
        CSWGuiPanel* pTop = m_lModalPanels.element[m_lModalPanels.num - 1];
        CSWGuiEditbox* pFocus = m_pKeyFocus;

        if (pTop->GetActiveControl() == pFocus)
        {
            pFocus->HandleKeyPress(nKey);
        }
    }
    else if (m_pKeyFocus != NULL)
    {
        m_pKeyFocus->HandleKeyPress(nKey);
        return 1;
    }
    return 0;
}
#endif

#ifndef _XBOX
CSWGuiControl* CSWGuiManager::UpdateMouseOverControl()  // PC 0x0040B300
{
    CSWGuiPanel* pPanel;
    CSWGuiControl* pControl;

    HitCheckMouse(m_nMouseX, m_nMouseY, &pPanel, &pControl, FALSE);
    if (pControl != m_pMouseOverControl)
    {
        if (m_pMouseOverControl != NULL)
        {
            m_pMouseOverControl->HandleMouseOver(FALSE);
        }
        m_pMouseOverControl = pControl;
    }
    CSWGuiControl* pLast = m_pLastMouseOverControl;
    CSWGuiControl* pOver = m_pMouseOverControl;
    m_pLastMouseOverControl = pControl;
    if (pOver != pLast)
    {
        m_bLeftMouseDown = 0;
    }
    return pOver;
}
#endif
// PC 0x0040B360
void CSWGuiManager::GetUpdatedFontName(char* sFont)
{
    if (strcmp("fnt_console", sFont) != 0)
    {
        unsigned char nLength = strlen(sFont);

        switch (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_nFontMode)
        {
        case 1:
            sFont[nLength] = 'a';
            sFont[nLength + 1] = 0;
            break;
        case 2:
            sFont[nLength] = 'b';
            sFont[nLength + 1] = 0;
            break;
        default:
            if (g_nScreenWidth < 1280)
            {
                sFont[nLength] = 'a';
            }
            else if (g_nScreenWidth < 2500)
            {
                sFont[nLength] = 'b';
            }
            else
            {
                sFont[nLength] = 'b';
            }
            sFont[nLength + 1] = 0;
            break;
        }
    }
}

#ifndef _XBOX
void CSWGuiManager::SetSize(int nWidth, int nHeight)  // PC 0x0040BE70
{
    if (m_nWidth != nWidth || m_nHeight != nHeight)
    {
        m_nHeight = nHeight;
        m_nWidth = nWidth;
        UpdateAllFonts();
        if (m_pPCBackground != NULL)
        {
            delete m_pPCBackground;
            m_pPCBackground = NULL;
            DetermineNeedToDraw();
        }
    }
}
#endif

static inline const Vector& SafeRegionWhite(Vector& vColor)
{
    vColor.m_fX = 1.0f;
    vColor.m_fY = 1.0f;
    vColor.m_fZ = 1.0f;
    return vColor;
}
// PC 0x0040BEC0  Xbox 0x002FC6A0
void CSWGuiManager::DrawSafeRegion(float fElapsed)
{
    if (m_pSafeRegionPanel == NULL)
    {
        m_pSafeRegionPanel = new CSWGuiPanel(this);
        m_pSafeRegionBorder = new CSWGuiLabel();
        m_pSafeRegionPanel->AddControl(m_pSafeRegionBorder);
        CSWGuiPanel* pPanel = m_pSafeRegionPanel;
        {
            Vector vColor(-1.0f, -1.0f, -1.0f);
            pPanel->m_vColor = vColor;
            CResRef cCorner("border1b");
            CResRef cEdge("border2b");
            m_pSafeRegionBorder->Initialize(
                CSWGuiExtent(), CSWGuiTextParams(),
                CSWGuiBorderParams(cEdge, cCorner, CResRef(), 0, 0, 1.0f,
                                   SafeRegionWhite(vColor), 0), 1.0f);
        }
    }
    CSWGuiExtent cScreen(0, 0, m_nWidth, m_nHeight);
    m_pSafeRegionPanel->SetExtent(cScreen);
    int nX = SAFE_MARGIN_X - m_pSafeRegionBorder->m_cBorder.m_cParams.GetBorderDim();
    int nY = SAFE_MARGIN_Y - m_pSafeRegionBorder->m_cBorder.m_cParams.GetBorderDim();
    m_pSafeRegionBorder->SetExtent(
        CSWGuiExtent(nX, nY, m_nWidth - 2 * nX, m_nHeight - 2 * nY));
    m_pSafeRegionPanel->Draw(fElapsed);
}

#ifndef _XBOX
void CSWGuiManager::UpdateAllFonts()  // PC 0x0040B420
{
    for (int i = 0; i < m_lPanels.num; i++)
    {
#ifndef _XBOX
        if (m_lPanels.element[i]->m_bUseFont)
        {
            m_lPanels.element[i]->ResetFont();
        }
#endif
    }
    if (m_pToolTipPanel != NULL)
    {
        m_pToolTipPanel->ResetFont();
    }
    if (g_pAppManager->m_pClientExoApp->GetInGameGui() != NULL)
    {
        g_pAppManager->m_pClientExoApp->GetInGameGui()->ResetInterfaceFont();
    }
}
#endif

#ifndef _XBOX
void CSWGuiManager::DisplayToolTip(const CExoString& sText)  // PC 0x0040B490
{
    if (!m_bToolTipDisabled)
    {
        if (g_pAppManager->m_pClientExoApp->GetClientOptions()
                ->m_bEnableTooltips)
        {
            m_bToolTipShown = 1;
            m_pToolTipPanel->SetToolTipText(sText);
            m_pToolTipPanel->PositionToolTip();
        }
    }
}
#endif
// PC 0x0040C120  Xbox 0x002FC1C0
void CSWGuiManager::HideAllPanels()
{
    if (SWGUI_DEBUG)
    {
        EXOLOG("CSWGuiManager::HideAllPanels() is on top %d\n", IsOnTop(NULL));
    }
    for (int i = 0; i < m_lPanels.num; i++)
    {
        m_lPanels.element[i]->SetVisible(FALSE);
    }
}

// Dead code: not in the PC executable
void CSWGuiManager::ShowAllPanels()
{
    for (int i = 0; i < m_lPanels.num; i++)
    {
        m_lPanels.element[i]->SetVisible(TRUE);
    }
}
// PC 0x0040C170
void CSWGuiPanel::OnPanelRemoved()
{
#ifndef _XBOX
    g_pGuiMan->RemoveToolTip();
    CSWGuiEditbox* pFocus = g_pGuiMan->m_pKeyFocus;
#endif

#ifndef _XBOX
    if (pFocus != NULL)
    {
        if (pFocus == GetActiveControl())
        {
#ifndef _XBOX
            g_pGuiMan->m_pKeyFocus->HandleFocusChange(FALSE);
#endif
        }
    }
#endif
    CSWGuiManager* pManager = m_pManager;
#ifndef _XBOX
    CSWGuiControl* pOver = pManager->m_pMouseOverControl;
#endif

#ifndef _XBOX
    if (pOver != NULL)
    {
        int nControls = m_lControls.num;
        for (int nIndex = 0; nIndex < nControls; nIndex++)
        {
            if (m_lControls.element[nIndex] == pOver)
            {
#ifndef _XBOX
                pManager->m_pMouseOverControl = NULL;
#endif
                pOver->HandleMouseOver(FALSE);
                return;
            }
        }
    }
#endif
}

#ifndef _XBOX
void CSWGuiManager::MoveMouseToPosition(int nX, int nY)  // PC 0x0040C790
{
    m_nMouseX = nX;
    m_nMouseY = nY;
#ifndef _XBOX
    g_pExoInput->SetMousePos(nX, g_nScreenHeight - nY - 1);
#endif
    HandleMouseMove(nX, nY);
}
#endif

#ifndef _XBOX
void CSWGuiManager::RestoreOldMousePosition()  // PC 0x0040C7D0
{
    if (m_nOldMouseX >= 0)
    {
        m_nMouseX = m_nOldMouseX;
        m_nMouseY = m_nOldMouseY;
#ifndef _XBOX
        g_pExoInput->SetMousePos(m_nOldMouseX,
                                 g_nScreenHeight - m_nOldMouseY - 1);
#endif
        g_pAppManager->m_pClientExoApp->m_pcExoAppInternal
            ->RestoreMousePositionTo(m_nMouseX, m_nMouseY);
        m_nOldMouseX = -1;
        m_nOldMouseY = -1;
        HandleMouseMove(m_nMouseX, m_nMouseY);
    }
}
// Dead code: not in the PC executable
void CSWGuiManager::StoreMouseForMouseTeleportingToButtons()
{
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMouseTeleporting)
    {
        StoreCurrentMousePosition();
    }
}
// Dead code: not in the PC executable
void CSWGuiManager::RestoreMouseForMouseTeleportingToButtons()
{
    if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_bMouseTeleporting)
    {
        RestoreOldMousePosition();
    }
}
#endif
// PC 0x0040C830  Xbox 0x002FC1F0
BOOL CSWGuiManager::RemovePanel(CSWGuiPanel* pPanel)
{
    if (pPanel == NULL)
    {
        return FALSE;
    }
    if (GetPosInPanelList(pPanel) == -1)
    {
        return FALSE;
    }
    int nModalPos = GetPosInModalStack(pPanel);

    if (nModalPos != -1)
    {
        if (nModalPos == m_lModalPanels.num - 1)
        {
            PopModalPanel();
        }
        else
        {
            m_lModalPanels.DelIndex(nModalPos);
        }
    }
    pPanel->OnPanelRemoved();
    int nPos = GetPosInPanelList(pPanel);

    if (nPos == -1)
    {
        return FALSE;
    }
    m_lPanels.DelIndex(nPos);
    if (pPanel->m_bModal)
    {
        m_nBackgroundPanels--;
    }
#ifndef _XBOX
    if ((pPanel->m_bOverlay) == 0)
    {
        m_nCountedPanels--;
    }
#endif
    DetermineNeedToDraw();
#ifndef _XBOX
    m_pMouseOverControl = NULL;
#endif
#ifndef _XBOX
    HandleMouseMove(m_nMouseX, m_nMouseY);
#endif
#ifndef _XBOX
    m_pMouseCapture = NULL;
#endif
    return TRUE;
}

#ifndef _XBOX
void CSWGuiManager::HandleMouseMove(int nX, int nY)  // PC 0x0040C1E0
{
    CSWGuiPanel* pPanel;
    CSWGuiControl* pControl;

    m_nMouseX = nX;
    m_nMouseY = nY;
    if (m_pMouseCursor != NULL)
    {
        m_pMouseCursor
            ->SetPosition(Vector((float)nX * 0.01f,
                                 (float)(m_nHeight - nY) * 0.01f, 0.0f));
    }
    if (m_pMouseCapture != NULL &&
        m_pMouseCapture->HandleMouseCapturedMovement(nX, nY) != 0)
    {
        return;
    }
    HitCheckMouse(nX, nY, &pPanel, &pControl, FALSE);
    CSWGuiControl* pHit = pControl;

    if (pHit != m_pMouseOverControl)
    {
        if (m_bToolTipShown)
        {
            RemoveToolTip();
        }
        SetTemporarilyDisableToolTip(FALSE);
    }
    if (pHit == NULL)
    {
        CSWGuiControl* pOver = m_pMouseOverControl;

        if (pOver == NULL)
        {
            SetTemporarilyDisableToolTip(FALSE);
            return;
        }
        CSWGuiControl* pParent;

        if (pOver->m_bActive && !pOver->m_bFocusable)
        {
            pOver->HandleMouseOver(FALSE);
            pParent = m_pMouseOverControl->GetSelectableParent();
            if (pParent != NULL)
            {
                pParent->HandleMouseOver(FALSE);
            }
        }
        else
        {
            pParent = pOver->GetSelectableParent();
            if (pParent != NULL && pParent->m_bActive &&
                !m_pMouseOverControl->m_bFocusable)
            {
                pParent->HandleMouseOver(FALSE);
            }
        }
        m_pMouseOverControl = NULL;
        SetTemporarilyDisableToolTip(FALSE);
        return;
    }
    if (m_bToolTipDisabled == TRUE && pHit->AsListBox() == NULL &&
        pHit != m_pToolTipDisabledControl)
    {
        SetTemporarilyDisableToolTip(FALSE);
    }
    CSWGuiControl* pPrev = m_pMouseOverControl;

    m_pMouseOverControl = pHit;
    if (pHit->AsRadioButton() == NULL && m_pMouseOverControl->AsEditBox() == NULL)
    {
        CSWGuiPanel* pHitPanel = pPanel;
        CSWGuiControl* pCurrent = m_pMouseOverControl;

        if (pCurrent != pHitPanel->GetActiveControl())
        {
            if (pCurrent->GetIsSelectable() != 0 &&
                m_pMouseOverControl->m_bFocusable
#ifndef _XBOX
                && m_pMouseOverControl->m_bEnabled
#endif
                )
            {
                if (pHitPanel->GetActiveControl() != NULL)
                {
                    pHitPanel->GetActiveControl()->HandleFocusChange(FALSE);
                }
                m_pMouseOverControl->HandleFocusChange(TRUE);
            }
            else
            {
                CSWGuiControl* pSelectable =
                    m_pMouseOverControl->GetSelectableParent();

                if (pSelectable != NULL && pSelectable->AsRadioButton() == NULL &&
                    pSelectable->AsEditBox() == NULL)
                {
                    if (pSelectable->m_bFocusable
#ifndef _XBOX
                        && pSelectable->m_bEnabled
#endif
                        )
                    {
                        if (pSelectable != pHitPanel->GetActiveControl())
                        {
                            pSelectable->HandleFocusChange(TRUE);
                        }
                    }
                    else if (!pSelectable->m_bFocusable
#ifndef _XBOX
                             && pSelectable->m_bEnabled
#endif
                             )
                    {
                        pSelectable->HandleMouseOver(TRUE);
                    }
                }
            }
        }
        pHit = pControl;
    }
    CSWGuiControl* pNow = m_pMouseOverControl;
    BOOL bHilighted = FALSE;

    if (pPrev != pNow)
    {
        if (pNow->GetIsSelectable() != 0)
        {
            m_pMouseOverControl->HandleMouseOver(TRUE);
#ifndef _XBOX
            if (m_pMouseOverControl->m_bFocusable &&
                m_pMouseOverControl->m_bEnabled)
            {
                bHilighted = TRUE;
            }
#endif
        }
        CSWGuiControl* pWalk = m_pMouseOverControl;

        do
        {
#ifndef _XBOX
            pWalk = pWalk->m_pParent;
#endif
            if (pWalk != NULL && pWalk != pPrev &&
                pWalk->GetIsSelectable() != 0)
            {
                pWalk->HandleMouseOver(TRUE);
#ifndef _XBOX
                if (pWalk->m_bFocusable && pWalk->m_bEnabled)
                {
                    bHilighted = true;
                }
#endif
            }
        } while (pWalk != NULL);
        if (bHilighted)
        {
            if (pPrev != NULL)
            {
#ifndef _XBOX
                if (pPrev->m_pParent == NULL &&
                    !pPrev->GetIsChild(m_pMouseOverControl))
                {
                    pPrev->HandleMouseOver(FALSE);
                }
#endif
                if (pPrev->GetSelectableParent() != NULL)
                {
                    pPrev->HandleMouseOver(FALSE);
                }
            }
        }
        else if (pPrev != NULL)
        {
            CSWGuiControl* pSelectable;

            if (pPrev->m_bActive && !pPrev->m_bFocusable)
            {
                pPrev->HandleMouseOver(FALSE);
                pSelectable = pPrev->GetSelectableParent();
                if (pSelectable != NULL && pSelectable != m_pMouseOverControl &&
                    pSelectable != m_pMouseOverControl->GetSelectableParent())
                {
                    pSelectable->HandleMouseOver(FALSE);
                }
            }
            else
            {
                pSelectable = pPrev->GetSelectableParent();
                if (pSelectable != NULL && pSelectable->m_bActive &&
                    !pSelectable->m_bFocusable)
                {
                    if (pSelectable != m_pMouseOverControl &&
                        pSelectable !=
                            m_pMouseOverControl->GetSelectableParent())
                    {
                        pSelectable->HandleMouseOver(FALSE);
                    }
                }
            }
        }
        pHit = pControl;
    }
    CSWGuiListBox* pListBox = pHit->AsListBox();

    if (pListBox != NULL)
    {
        if (m_bToolTipDisabled == TRUE &&
            pListBox->HitCheckMouseLocal(NULL) != m_pToolTipDisabledControl)
        {
            SetTemporarilyDisableToolTip(FALSE);
        }
        pListBox->HandleMouseMove();
    }
    return;
}
#endif

#ifndef _XBOX
int CSWGuiManager::HandleLMouseDown(BOOL bDown)  // PC 0x0040C570
{
    m_bLeftMouseDown = bDown;
    if (m_bToolTipShown)
    {
        RemoveToolTip();
    }
    if (m_pMouseCapture != NULL && m_nMouseCaptureType == 1)
    {
        return 0;
    }
    if (g_pAppManager->m_pClientExoApp->GetInputClass() == 3)
    {
        for (int i = m_lPanels.num - 1; i >= 0; i--)
        {
            m_lPanels.element[i]->HandleInputEvent(505, 1);
        }
    }
    UpdateMouseOverControl();
    SetTemporarilyDisableToolTip(TRUE);
    CSWGuiControl* pControl = m_pMouseOverControl;

    if (pControl != NULL)
    {
        pControl->HandleLMouseDown();
        return 1;
    }
    return 0;
}
#endif

#ifndef _XBOX
int CSWGuiManager::HandleRMouseDown()  // PC 0x0040C610
{
    if (m_bToolTipShown)
    {
        RemoveToolTip();
    }
    if (m_pMouseCapture != NULL)
    {
        return 0;
    }
    UpdateMouseOverControl();
    SetTemporarilyDisableToolTip(TRUE);
    CSWGuiControl* pControl = m_pMouseOverControl;

    if (pControl != NULL)
    {
        pControl->HandleRMouseDown();
        return 1;
    }
    return 0;
}
#endif

#ifndef _XBOX
int CSWGuiManager::HandleZMouse(int nDelta)  // PC 0x0040C650
{
    CSWGuiPanel* pPanel;
    CSWGuiControl* pControl;

    if (m_bToolTipShown)
    {
        RemoveToolTip();
    }
    HitCheckMouse(m_nMouseX, m_nMouseY, &pPanel, &pControl, FALSE);
    CSWGuiControl* pParent = pControl;

    if (pControl != m_pMouseOverControl)
    {
        m_pMouseOverControl = pControl;
    }
    if (pParent == NULL)
    {
        return 0;
    }
    if (pParent->AsListBox() != NULL)
    {
        if (nDelta > 0)
        {
            while (nDelta > 0)
            {
                pParent->AsListBox()->HandleInputEvent(GUIEVENT_MOUSE_WHEEL_UP, 1);
                nDelta -= 120;
            }

            if (m_bToolTipDisabled == TRUE)
            {
                SetTemporarilyDisableToolTip(FALSE);
            }
            pParent->AsListBox()->HandleMouseMove();
        }
        else if (nDelta < 0)
        {
            while (nDelta < 0)
            {
                pParent->AsListBox()->HandleInputEvent(GUIEVENT_MOUSE_WHEEL_DOWN, 1);
                nDelta += 120;
            }

            if (m_bToolTipDisabled == TRUE)
            {
                SetTemporarilyDisableToolTip(FALSE);
            }
            pParent->AsListBox()->HandleMouseMove();
        }
        else
        {
            return 1;
        }
    }
    else
    {
        if (pParent->GetIsSelectable() == 0)
        {
            pParent = pParent->GetSelectableParent();
        }
        if (pParent != NULL && pParent->AsButton() != NULL && nDelta != 0)
        {
            pParent->HandleInputEvent((nDelta <= 0) + GUIEVENT_MOUSE_WHEEL_UP, 1);
        }
    }
    return 1;
}
#endif

#ifndef _XBOX
void CSWGuiManager::RemoveToolTip()  // PC 0x0040C150
{
    TraceToolTip();
    m_bToolTipShown = 0;
    ResetToolTipTimer();
    if (m_pToolTipControl != NULL)
    {
#ifndef _XBOX
        m_pToolTipControl->m_bToolTipShown = 0;
#endif
        m_pToolTipControl = NULL;
    }
}
#endif

#ifndef _XBOX
void CSWGuiManager::ResetToolTipTimer()  // PC 0x0040B4D0
{
    if (!m_bToolTipDisabled)
    {
        if (g_pAppManager->m_pClientExoApp->GetClientOptions()
                ->m_bEnableTooltips)
        {
            m_fToolTipTimer = 0;
        }
    }
    return;
}
#endif

#ifndef _XBOX
void CSWGuiManager::SetTemporarilyDisableToolTip(BOOL bDisable)  // PC 0x0040B500
{
    if (bDisable)
    {
        m_fToolTipTimer = -1.0f;
        if (m_pMouseOverControl != NULL)
        {
            CSWGuiControl* pControl;

            if (m_pMouseOverControl->AsListBox() != NULL)
            {
                pControl =
                    m_pMouseOverControl->AsListBox()->HitCheckMouseLocal(NULL);
            }
            else
            {
                pControl = m_pMouseOverControl;
            }
            m_bToolTipDisabled = bDisable;
            m_pToolTipDisabledControl = pControl;
            return;
        }
    }
    else
    {
        ResetToolTipTimer();
    }
    m_bToolTipDisabled = bDisable;
    m_pToolTipDisabledControl = NULL;
}
#endif
// PC 0x0040B570  Xbox 0x002FBDF0
CSWGuiPanel::CSWGuiPanel(CSWGuiManager* pManager)
    : m_lControls(0)
{
    m_pBorder = new CSWGuiBorder();
    m_pManager = pManager;
    m_pActiveControl = NULL;
    m_pLayout = NULL;
#ifndef _XBOX
    m_nBackground = 0;
    m_bPositioned = 0;
#endif
    m_bLoadingLayout = 0;
    m_bVisible = 1;
    m_bCenterHorizontal = 0;
    m_bCenterVertical = 0;
    m_bNeedsDraw = 1;
    m_bDeferredRemoval = 0;
    m_nExitState = 0;
    m_fAlpha = 1.0f;
    m_nOpenSound = -1;
#ifndef _XBOX
    m_bUseFont = TRUE;
#endif
}
#ifndef _XBOX
CSWGuiControl* CSWGuiPanel::HitCheckMouse(int nX, int nY)  // PC 0x0040B690  Xbox 0x002FB5D0
{
    CSWGuiExtent cExtent = m_cExtent;
#ifndef _XBOX
    if (!(m_bPositioned))
    {
        nX += (g_nScreenWidth - 640) / -2;
        nY += (g_nScreenHeight - 480) / -2;
    }
    else
#endif
    {
        GetExtentAccountingForPanelOffset(&cExtent);
    }
    if (nX >= cExtent.m_nLeft && nX <= cExtent.m_nLeft + cExtent.m_nWidth &&
        nY >= cExtent.m_nTop && nY <= cExtent.m_nTop + cExtent.m_nHeight)
    {
        int nLocalX = nX - cExtent.m_nLeft;
        int nLocalY = nY - cExtent.m_nTop;

        for (int i = m_lControls.num - 1; i >= 0; i--)
        {
            CSWGuiControl* pControl = m_lControls.element[i];

            if (pControl != NULL)
            {
                CSWGuiControl* pHit = pControl->HitCheckMouse(nLocalX, nLocalY);

                if (pHit != NULL)
                {
                    return pHit;
                }
            }
        }
    }
    return NULL;
}
#endif
void CSWGuiPanel::Draw(float fElapsed)  // PC 0x0040B760  Xbox 0x002FB690
{
    if (!m_bNeedsDraw)
    {
        return;
    }
    if (m_cExtent.m_nLeft < 0)
    {
        return;
    }
    if (m_cExtent.m_nTop < 0)
    {
        return;
    }
    if (m_cExtent.m_nHeight <= 0)
    {
        return;
    }
    if (m_cExtent.m_nWidth <= 0)
    {
        return;
    }
    CSWGuiExtent* pExtent = &m_cExtent;
    if (pExtent->m_nLeft + pExtent->m_nWidth > m_pManager->m_nWidth)
    {
        return;
    }
    if (pExtent->m_nTop + pExtent->m_nHeight > m_pManager->m_nHeight)
    {
        return;
    }

    int nControls = m_lControls.num;
    CSWGuiExtent cExtent = *pExtent;

#ifndef _XBOX
    GetExtentAccountingForPanelOffset(&cExtent);
#endif
    AurGUIStartLayer();
    if (AurGUISetupViewport(cExtent.m_nLeft, cExtent.m_nTop,
                            cExtent.m_nWidth, cExtent.m_nHeight,
                            m_vColor, false, m_fAlpha) != 0)
    {
        m_pBorder->Draw(fElapsed);
        for (int i = 0; i < nControls; i++)
        {
            CSWGuiControl* pControl = m_lControls.element[i];

            if (pControl != NULL && pControl->m_bVisible)
            {
                pControl->Draw(fElapsed);
            }
        }
        AurGUICloseViewport();
    }
    AurGUIStopLayer();
}
// PC 0x0040B870
void CSWGuiPanel::OnPanelAdded()
{
    ResetFont();
#ifndef _XBOX
    g_pGuiMan->UpdateMouseOverControl();
    CSWGuiControl* pOver = GetManager()->m_pMouseOverControl;
#endif

#ifndef _XBOX
    if (pOver != NULL)
    {
        for (int i = 0; i < m_lControls.num; i++)
        {
            if (m_lControls.element[i] == pOver)
            {
#ifndef _XBOX
                if (pOver->m_bEnabled)
                {
                    GetManager()->m_pMouseOverControl = pOver;
                    pOver->HandleMouseOver(TRUE);
                    if (m_pActiveControl != NULL && pOver != m_pActiveControl)
                    {
                        if (pOver->AsButton() != NULL && pOver->m_bFocusable)
                        {
                            m_pActiveControl->HandleInputEvent(1, 1);
                        }
                    }
                }
#endif
                return;
            }
        }
    }
#endif
}
// PC 0x0040B8F0  Xbox 0x002FBEB0
void CSWGuiPanel::StopLoadFromLayout()
{
    if (m_bLoadingLayout)
    {
        m_pLayout->Release();
        if (m_pLayout != NULL)
        {
            delete m_pLayout;
        }
        m_pLayout = NULL;
        m_bLoadingLayout = 0;
        ConnectControlMoves();
    }
}
// PC 0x0040B930  Xbox 0x002FBEF0
void CSWGuiPanel::InitControl(CSWGuiControl& cControl, const CExoString& sName,
                              BOOL bRequired)
{
    cControl.Load(this, m_pLayout, m_lLayoutControls, sName);
    if (bRequired)
    {
        int nIndex = cControl.m_nID;

        if (nIndex >= 0)
        {
            if (nIndex < m_lControls.num)
            {
                m_lControls.element[nIndex] = &cControl;
            }
            else
            {
                while (nIndex > m_lControls.num)
                {
                    m_lControls.Add(NULL);
                }
                m_lControls.Add(&cControl);
            }
        }
    }
}
// PC 0x0040B9A0  Xbox 0x002FBF60
void CSWGuiPanel::AddControl(CSWGuiControl* pControl)
{
    if (m_lControls.IndexOf(pControl) == -1)
    {
        pControl->m_pOwner = this;
        m_lControls.Add(pControl);
    }
}

// Dead code: not in the PC executable
void CSWGuiPanel::RemoveControl(CSWGuiControl* pControl)
{
    int nPosition = m_lControls.IndexOf(pControl);
    if (nPosition != -1)
    {
        pControl->m_pOwner = NULL;
        m_lControls.DelIndex(nPosition);
    }
}

// Dead code: not in the PC executable
void CSWGuiPanel::ClearControls()
{
    m_lControls.SetSize(0);
}

// Dead code: not in the PC executable
void CSWGuiPanel::BringControlToFront(CSWGuiControl* pControl)
{
    int nPosition = m_lControls.IndexOf(pControl);
    if (nPosition != -1)
    {
        m_lControls.DelIndex(nPosition);
        m_lControls.Add(pControl);
    }
}

// Dead code: not in the PC executable
void CSWGuiPanel::SendControlToBack(CSWGuiControl* pControl)
{
    int nPosition = m_lControls.IndexOf(pControl);
    if (nPosition != -1)
    {
        m_lControls.DelIndex(nPosition);
        m_lControls.Insert(pControl, 0);
    }
}

// Dead code: not in the PC executable
void CSWGuiPanel::BringControlForward(CSWGuiControl* pControl)
{
    int nPosition = m_lControls.IndexOf(pControl);
    if (nPosition != -1 && nPosition < m_lControls.num - 1)
    {
        m_lControls.DelIndex(nPosition);
        m_lControls.Insert(pControl, nPosition + 1);
    }
}

// Dead code: not in the PC executable
void CSWGuiPanel::SendControlBack(CSWGuiControl* pControl)
{
    int nPosition = m_lControls.IndexOf(pControl);
    if (nPosition != -1 && nPosition > 0)
    {
        m_lControls.DelIndex(nPosition);
        m_lControls.Insert(pControl, nPosition - 1);
    }
}
// PC 0x0040B9D0  Xbox 0x002FBF90
void CSWGuiPanel::SetVisible(BOOL bVisible)
{
    m_bVisible = bVisible;
    if (m_pManager != NULL)
    {
        m_pManager->DetermineNeedToDraw();
    }
}
// PC 0x0040BA00
CSWGuiControl* CSWGuiPanel::GetControl(int nIndex)
{
    if (nIndex < m_lControls.num)
    {
        return m_lControls.element[nIndex];
    }
    return NULL;
}

#ifndef _XBOX
void CSWGuiPanel::GetLocalMouseCoords(int* pnX, int* pnY)  // PC 0x0040BA20
{
    CSWGuiExtent cExtent;

    *pnX = g_pGuiMan->m_nMouseX;
    *pnY = g_pGuiMan->m_nMouseY;
    cExtent = m_cExtent;
#ifndef _XBOX
    if (!(m_bPositioned))
    {
        *pnX += (g_nScreenWidth - 640) / -2;
        *pnY += (g_nScreenHeight - 480) / -2;
        *pnX -= cExtent.m_nLeft;
        *pnY -= cExtent.m_nTop;
    }
    else
#endif
    {
        GetExtentAccountingForPanelOffset(&cExtent);
        *pnX -= cExtent.m_nLeft;
        *pnY -= cExtent.m_nTop;
    }
}
#endif

enum SWGuiDispatchEvent
{
    GUIEVENT_VERTICAL_AXIS = 51,
    GUIEVENT_HORIZONTAL_AXIS = 52,
    GUIEVENT_VERTICAL_SCROLL_AXIS = 55,
    GUIEVENT_HORIZONTAL_SCROLL_AXIS = 56,
    GUIEVENT_SCROLL_LEFT = 59,
    GUIEVENT_SCROLL_RIGHT = 60,
    GUIEVENT_CANCEL_SHORTCUT = 180,
    GUIEVENT_ACTIVATE_SHORTCUT = 181,
    GUIEVENT_UP_SHORTCUT = 182,
    GUIEVENT_DOWN_SHORTCUT = 183,
    GUIEVENT_LEFT_SHORTCUT = 184,
    GUIEVENT_RIGHT_SHORTCUT = 185,
    GUIEVENT_ACTIVATE_SHORTCUT_ALTERNATE = 187
};

enum SWGuiInputState
{
    GUIINPUT_RELEASED = 0,
    GUIINPUT_PRESSED = 1,
    GUIINPUT_AXIS_POSITIVE = 1,
    GUIINPUT_AXIS_NEGATIVE = -1
};
// PC 0x0040C8E0  Xbox 0x002FC270
void CSWGuiManager::HandleInputEvent(int nEvent, int nState)
{
    int nIndex;
    m_nLastInputEvent = nEvent;
    if (nState != GUIINPUT_RELEASED)
    {
        switch (nEvent)
        {
        case GUIEVENT_VERTICAL_AXIS:
            if (nState == GUIINPUT_AXIS_POSITIVE)
            {
                nEvent = GUIEVENT_DOWN_ALTERNATE;
            }
            else if (nState == GUIINPUT_AXIS_NEGATIVE)
            {
                nEvent = GUIEVENT_UP_ALTERNATE;
            }
            break;
        case GUIEVENT_HORIZONTAL_AXIS:
            if (nState == GUIINPUT_AXIS_POSITIVE)
            {
                nEvent = GUIEVENT_RIGHT_ALTERNATE;
            }
            else if (nState == GUIINPUT_AXIS_NEGATIVE)
            {
                nEvent = GUIEVENT_LEFT_ALTERNATE;
            }
            break;
        case GUIEVENT_VERTICAL_SCROLL_AXIS:
            if (nState == GUIINPUT_AXIS_POSITIVE)
            {
                nEvent = GUIEVENT_SCROLL_DOWN;
            }
            else if (nState == GUIINPUT_AXIS_NEGATIVE)
            {
                nEvent = GUIEVENT_SCROLL_UP;
            }
            break;
        case GUIEVENT_HORIZONTAL_SCROLL_AXIS:
            if (nState == GUIINPUT_AXIS_POSITIVE)
            {
                nEvent = GUIEVENT_SCROLL_RIGHT;
            }
            else if (nState == GUIINPUT_AXIS_NEGATIVE)
            {
                nEvent = GUIEVENT_SCROLL_LEFT;
            }
            break;
        default:
            break;
        }
        nState = GUIINPUT_PRESSED;
        unsigned long nTime = g_pExoBase->m_pcExoTimers->GetLowResolutionTimer();

        switch (nEvent)
        {
        case GUIEVENT_UP:
        case GUIEVENT_DOWN:
            if (m_nLastDirection == 0)
            {
                m_nLastDirection = nEvent;
            }
            else if (m_nLastDirection > GUIEVENT_LEFT - 1 &&
                     m_nLastDirection <= GUIEVENT_RIGHT)
            {
                if (nTime - m_nLastKeyTime < DIRECTION_CHANGE_DELAY)
                {
                    return;
                }
                m_nLastDirection = nEvent;
            }
            m_nLastKeyTime = nTime;
            break;
        case GUIEVENT_LEFT:
        case GUIEVENT_RIGHT:
            if (m_nLastDirection == 0)
            {
                m_nLastDirection = nEvent;
            }
            else if (m_nLastDirection > GUIEVENT_UP - 1 &&
                     m_nLastDirection <= GUIEVENT_DOWN)
            {
                if (nTime - m_nLastKeyTime < DIRECTION_CHANGE_DELAY)
                {
                    return;
                }
                m_nLastDirection = nEvent;
            }
            m_nLastKeyTime = nTime;
            break;
        default:
            break;
        }
    }
#ifndef _XBOX
    switch (nEvent)
    {
    case GUIEVENT_CANCEL_SHORTCUT:
    case GUIEVENT_EXIT:
        if (nState != GUIINPUT_RELEASED)
        {
            nEvent = GUIEVENT_CANCEL;
        }
        break;
    case GUIEVENT_ACTIVATE_SHORTCUT:
    case GUIEVENT_ACTIVATE_SHORTCUT_ALTERNATE:
        nEvent = GUIEVENT_ACTIVATE; break;
    case GUIEVENT_UP_SHORTCUT:
        nEvent = GUIEVENT_UP_ALTERNATE;
        break;
    case GUIEVENT_DOWN_SHORTCUT:
        nEvent = GUIEVENT_DOWN_ALTERNATE;
        break;
    case GUIEVENT_LEFT_SHORTCUT:
        nEvent = GUIEVENT_LEFT_ALTERNATE;
        break;
    case GUIEVENT_RIGHT_SHORTCUT:
        nEvent = GUIEVENT_RIGHT_ALTERNATE;
        break;
    default: break;
    }
#endif
    if (m_lModalPanels.num != 0)
    {
        m_lModalPanels.element[m_lModalPanels.num - 1]->HandleInputEvent(
            nEvent, nState);
    }
    else
    {
        CExoArrayList<CSWGuiPanel*> lPanels(0);
        lPanels.SetSize(m_lPanels.num);
        for (nIndex = 0; nIndex < m_lPanels.num; nIndex++)
        {
            lPanels.element[nIndex] = m_lPanels.element[nIndex];
        }
        for (nIndex = 0; nIndex < lPanels.num; nIndex++)
        {
            CSWGuiPanel* pPanel = lPanels.element[nIndex];

            if (m_lPanels.IndexOf(pPanel) != -1)
            {
                pPanel->HandleInputEvent(nEvent, nState);
            }
        }
    }
#ifdef _XBOX
    for (nIndex = m_lPanels.num - 1; nIndex >= 0; nIndex--)
#else
    int nPanels = m_lPanels.num; for (nIndex = nPanels - 1; nIndex >= 0; nIndex--)
#endif
    {
        CSWGuiPanel* pPanel = m_lPanels.element[nIndex];
        if (pPanel->m_nExitState == CSWGuiPanel::EXITSTATE_DELETE)
        {
            RemovePanel(pPanel); delete pPanel;
        }
        else if (pPanel->m_nExitState != 0)
        {
            pPanel->m_bDeferredRemoval = 0; pPanel->m_nExitState = 0;
            RemovePanel(pPanel);
        }
    }
    if (g_pExoResMan->m_bMainMenuImageLoaded) {
#ifdef _XBOX
        g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:MAINMENU"); g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:MAINMENUDX");
#else
        g_pExoResMan->RemoveResourceImageFile("RIMS:MAINMENU");
#endif
        g_pExoResMan->m_bMainMenuImageLoaded = 0; }
    if (g_pExoResMan->m_bCharGenImageLoaded) {
#ifdef _XBOX
        g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:CHARGEN"); g_pExoResMan->RemoveResourceImageFile("RIMSXBOX:CHARGENDX");
#else
        g_pExoResMan->RemoveResourceImageFile("RIMS:CHARGEN");
#endif
        g_pExoResMan->m_bCharGenImageLoaded = 0; }
}
// PC 0x0040CC50  Xbox 0x002FC970
void CSWGuiManager::Draw(float fElapsed)
{

    int nPanels = m_lPanels.num;

    AurMakeCurrent();
    CSWGuiListBox::UpdateArrowPulsing(fElapsed);
    CSWGuiDrawable::UpdatePulsing(fElapsed);
    if (m_nBackgroundPanels > 0)
    {
#ifndef _XBOX
        DrawPCBG(fElapsed);
#endif
    }
    for (int i = 0; i < nPanels; i++)
    {
        CSWGuiPanel* pPanel = m_lPanels.element[i];

        if (pPanel != NULL)
        {
            if ((pPanel->m_bVisible) && GetPosInModalStack(pPanel) == -1)
            {
                pPanel->Draw(fElapsed);
            }
        }
        else
        {
            m_lPanels.DelIndex(i--);
        }
    }
    int nModalPanels = m_lModalPanels.num;

    for (int k = 0; k < nModalPanels; k++)
    {
        CSWGuiPanel* pPanel = m_lModalPanels.element[k];

        if (pPanel != NULL)
        {
            if (pPanel->m_bVisible)
            {
                pPanel->Draw(fElapsed);
            }
        }
        else
        {
            m_lModalPanels.DelIndex(k--);
        }
    }
#ifndef _XBOX
    if (m_pDragControl != NULL)
    {
        AurGUIStartLayer();
        Vector vColor(-1.0f, -1.0f, -1.0f);

        if (AurGUISetupViewport(0, 0, m_nWidth, m_nHeight, vColor, false,
                                1.0f) != 0)
        {
            m_pDragControl->DrawDragDrop(m_nMouseX, m_nMouseY);
            AurGUICloseViewport();
        }
        AurGUIStopLayer();
    }
#endif
    if (!g_pAppManager->m_pClientExoApp->GetInFreeLook())
    {
#ifndef _XBOX
        if (m_bToolTipShown)
        {
            m_pToolTipPanel->Draw(fElapsed);
        }
        if (m_fToolTipTimer >= 0.0f)
        {
            m_fToolTipTimer = fElapsed + m_fToolTipTimer;
            if (m_fToolTipTimer > m_fToolTipDelay)
            {
                CSWGuiControl* pOver = m_pMouseOverControl;

                if (pOver != NULL && pOver->DisplayToolTip())
                {
                    m_pToolTipControl = m_pMouseOverControl;
                }
                m_fToolTipTimer = -1.0f;
            }
        }
#endif
    }
#ifndef _XBOX
    if (m_pMouseScene != NULL)
    {
        AurGUIStartLayer();
        m_pMouseScene->Draw(fElapsed);
        AurGUIStopLayer();
    }
#endif
    for (int j = m_lPanels.num - 1; j >= 0; j--)
    {
        CSWGuiPanel* pPanel = m_lPanels.element[j];

        if (pPanel->m_nExitState == CSWGuiPanel::EXITSTATE_DELETE)
        {
            RemovePanel(pPanel);
            delete pPanel;
        }
        else if (pPanel->m_nExitState != 0)
        {
            pPanel->m_bDeferredRemoval = 0;
            pPanel->m_nExitState = 0;
            RemovePanel(pPanel);
        }
    }
    if (g_bDrawSafeRegion)
    {
        DrawSafeRegion(fElapsed);
    }
}
// PC 0x0040CE70  Xbox 0x002FC5C0
void CSWGuiManager::Update(float fElapsed)
{

    int nPanels = m_lPanels.num;
    int i = 0;
    if (nPanels > 0)
    {
        CExoArrayList<CSWGuiPanel*>* pPanels = &m_lPanels;
        do
        {
            CSWGuiPanel* pPanel = pPanels->element[i];
            if (pPanel != NULL)
            {
                if (pPanel->m_bVisible && GetPosInModalStack(pPanels->element[i]) == -1)
                {
                    pPanel->Update(fElapsed);
                }
            }
            else
            {
                pPanels->DelIndex(i--);
            }
            i++;
        }
        while (i < nPanels);
    }
    int nModalPanels = m_lModalPanels.num;
    for (int k = 0; k < nModalPanels; k++)
    {
        CSWGuiPanel* pPanel = m_lModalPanels.element[k];
        if (pPanel != NULL)
        {
            if (pPanel->m_bVisible)
            {
                pPanel->Update(fElapsed);
            }
        }
        else
        {
            m_lModalPanels.DelIndex(k--);
        }
    }
    for (int j = m_lPanels.num - 1; j >= 0; j--)
    {
        CSWGuiPanel* pPanel = m_lPanels.element[j];
        if (!pPanel->m_bDeferredRemoval)
        {
            unsigned long nExitState = pPanel->m_nExitState;
            if (nExitState == CSWGuiPanel::EXITSTATE_DELETE)
            {
                RemovePanel(pPanel);
                delete pPanel;
            }
            else if (nExitState != 0)
            {
                pPanel->m_bDeferredRemoval = 0;
                pPanel->m_nExitState = 0;
                RemovePanel(pPanel);
            }
        }
    }
}
// PC 0x0040CF70  Xbox 0x002FC8D0
CSWGuiPanel::~CSWGuiPanel()
{
    if (m_pBorder != NULL)
    {
        delete m_pBorder;
    }
    m_pBorder = NULL;
    StopLoadFromLayout();
    if (m_pLayout != NULL)
    {
        delete m_pLayout;
    }
    CSWGuiManager* pManager = m_pManager;

    m_pLayout = NULL;
    if (pManager != NULL && pManager->PanelExists(this))
    {
        pManager->RemovePanel(this);
    }
}

static inline void TraceToolTip()
{
    TraceGuiManager();
}

static inline void TraceGuiManager()
{
}

#ifdef _XBOX
// PC 0x0040B690  Xbox 0x002FB5D0
CSWGuiControl* CSWGuiPanel::HitCheckMouse(int nX, int nY)
{
    if (nX >= m_cExtent.m_nLeft && nX <= m_cExtent.GetRight() &&
        nY >= m_cExtent.m_nTop && nY <= m_cExtent.GetBottom())
    {
        int nLocalX = nX - m_cExtent.m_nLeft;
        int nLocalY = nY - m_cExtent.m_nTop;
        for (int i = m_lControls.num - 1; i >= 0; i--)
        {
            if (m_lControls[i]->HitCheckMouse(nLocalX, nLocalY))
            {
                return m_lControls[i];
            }
        }
    }
    return NULL;
}
#endif
