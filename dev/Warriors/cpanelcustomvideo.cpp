///////////////////////////////////////////////////////////////////////////////
//  cpanelcustomvideo.cpp
//
//  The advanced video options.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include <stdio.h>
#include "exobase.h"
#include "exotlktable.h"
#include "../Aurora/aurrenderdx.h"
#include "Lti/RenderSystem.h"
#include "Lti/DisplayMode.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpanelhelpbar.h"
#include "cappbase.h"
#include "cpaneloptions.h"
#include "cpanelcombatstyleselector.h"
#include "cpanelcustomvideo.h"

#define STRREF_ASPECT_RATIO_NORMAL  130206
#define STRREF_HERTZ                130699
#define STRREF_CONFIRM_CANCEL       130231
#define STRREF_YES                  35200
#define STRREF_NO                   35201

// Wider than this is a wide screen.
#define ASPECT_RATIO_NORMAL         1.3343333f

#define PCI_VENDOR_ATI              0x1002
#define STRREF_RESOLUTION                129746
#define STRREF_SOFT_SHADOWS              129748
#define STRREF_BRIGHTNESS                129749
#define STRREF_ANTIALIASING              129750
#define STRREF_BLOOM_LIGHTING            129751
#define STRREF_FRAME_BUFFER_EFFECTS      129752
#define STRREF_FOCUS_TRAILS              129753
#define STRREF_RESOLUTION_640_480        130089
#define STRREF_HELP_ACCEPT               130093
#define STRREF_HELP_DEFAULT              130094
#define STRREF_HELP_CANCEL               130095
#define STRREF_HELP_RESOLUTION           130097
#define STRREF_HELP_BRIGHTNESS           130100
#define STRREF_ASPECT_RATIO              130204
#define STRREF_HELP_ASPECT_RATIO         130205
#define STRREF_HELP_SOFT_SHADOWS         130218
#define STRREF_HELP_ANTIALIASING         130219
#define STRREF_HELP_BLOOM_LIGHTING       130220
#define STRREF_HELP_FRAME_BUFFER_EFFECTS 130221
#define STRREF_HELP_FOCUS_TRAILS         130222
#define STRREF_REFRESH_RATE              130697
#define STRREF_HELP_REFRESH_RATE         130698

// The names of the options, in the order of the rows.
static unsigned int g_acVideoOptions[NUM_CUSTOM_VIDEO_OPTIONS] =
{
    STRREF_ASPECT_RATIO, STRREF_RESOLUTION, STRREF_REFRESH_RATE, STRREF_SOFT_SHADOWS, STRREF_ANTIALIASING, STRREF_BLOOM_LIGHTING, STRREF_FRAME_BUFFER_EFFECTS, STRREF_FOCUS_TRAILS, STRREF_BRIGHTNESS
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0054D2B0
static void setFSAAValue(CGuiButton* pButton, unsigned int nType)
{
    if (pButton != NULL && RenderSystem::pCurDev != NULL && RenderSystem::pCurDev->m_pCurMode != NULL)
    {
        MultiSampleType* pType = RenderSystem::pCurDev->m_pCurMode->GetMultiSampleType(nType);
        unsigned int nSamples = 0;
        if (pType != NULL)
        {
            nSamples = pType->m_eType;
        }
        if (nSamples == 0)
        {
            pButton->m_cText.m_cParams.SetStrRef(STRREF_OPTION_OFF);
        }
        else
        {
            char sBuffer[32];
            sprintf(sBuffer, "%ux", nSamples);
            pButton->m_cText.m_cParams.SetText(sBuffer);
        }
    }
}

// PC 0x0054D380
static void setRateValue(CGuiButton* pButton, unsigned int nRate)
{
    if (pButton != NULL && RenderSystem::pCurDev != NULL && RenderSystem::pCurDev->m_pCurMode != NULL &&
        g_pExoBase != NULL && g_pExoBase->GetTlkTable() != NULL)
    {
        char sBuffer[32];
        CExoString sHertz = g_pExoBase->GetTlkTable()->GetSimpleString(STRREF_HERTZ, TRUE, 0);
        sprintf(sBuffer, "%u%s", nRate, sHertz.CStr());
        pButton->m_cText.m_cParams.SetText(sBuffer);
    }
}

static void setBoolValue(CGuiButton* pButton, bool bValue)
{
    pButton->m_cText.m_cParams.SetStrRef(bValue ? STRREF_OPTION_ON : STRREF_OPTION_OFF);
}

// PC 0x0054D470
static void toggleValue(CGuiButton* pButton, bool& bValue)
{
    bValue = !bValue;
    if (pButton != NULL)
    {
        setBoolValue(pButton, bValue);
    }
}

// PC 0x0054E890
CPanelCustomVideo::CPanelCustomVideo(CManagerWarriors* pManager)
    : CGuiPanel(pManager)
{
    CGuiExtent cOptionExtent;
    CGuiExtent cValueExtent;
    CExoArrayList<CGuiControl*> lOptions;
    CExoArrayList<CGuiControl*> lValues;

    m_cSettings = RenderSystem::r_settings;
    StartLoadFromLayout("lti_opt_video");
    InitControl(m_lblTitle, "LabelTitle", TRUE);
    InitControl(m_lblOptions, "LabelOptions", TRUE);
    InitControl(m_lblSettings, "LabelSettings", TRUE);
    InitControl(m_btnAccept, "ButtonAccept", TRUE);
    InitControl(m_btnDefaults, "ButtonDefaults", TRUE);
    InitControl(m_btnCancel, "ButtonCancel", TRUE);
    InitControl(m_lblArrowLeft, "LabelArrowLeft", TRUE);
    InitControl(m_lblArrowRight, "LabelArrowRight", TRUE);
    InitControl(m_lbOptions, "ListOptions", TRUE);
    m_lbOptions.SetActivateSelection(FALSE);
    InitControl(m_lbValues, "ListValues", TRUE);
    m_lbValues.SetActivateSelection(FALSE);
    m_lblArrowLeft.m_bEnabled = FALSE;
    m_lblArrowRight.m_bEnabled = FALSE;
    CGuiButton* pOptionProto = (CGuiButton*)m_lbOptions.GetProtoItem();
    cOptionExtent = pOptionProto->m_cExtent;
    CGuiButton* pValueProto = (CGuiButton*)m_lbValues.GetProtoItem();
    cValueExtent = pValueProto->m_cExtent;
    StopLoadFromLayout();

    AddEvent(GUIEVENT_UP, this, (PFNGUIEVENT)&CPanelCustomVideo::OnUp);
    AddEvent(GUIEVENT_DOWN, this, (PFNGUIEVENT)&CPanelCustomVideo::OnDown);
    AddEvent(GUIEVENT_LEFT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnLeft);
    AddEvent(GUIEVENT_RIGHT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnRight);
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelCustomVideo::OnCancel);
    AddEvent(GUIEVENT_MOUSE_MIDDLE_DOWN, this, (PFNGUIEVENT)&CPanelCustomVideo::OnCancel);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomVideo::OnAccept);
    m_btnAccept.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnAccept);
    m_btnAccept.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomVideo::OnEnter);
    m_btnDefaults.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomVideo::OnDefaults);
    m_btnDefaults.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnDefaults);
    m_btnDefaults.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomVideo::OnEnter);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomVideo::OnCancel);
    m_btnCancel.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnCancel);
    m_btnCancel.AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomVideo::OnEnter);
    CPanelHelpBar* pHelpBar = pManager->GetHelpBar();
    pHelpBar->m_cEventScheduler.AddEventFade(0.0f, 1.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);

    m_nNumOptions = NUM_CUSTOM_VIDEO_OPTIONS;
    lOptions.Allocate(m_nNumOptions);
    lValues.Allocate(m_nNumOptions);
    m_nNumOptions = 0;
    for (unsigned int nOption = 0; nOption < NUM_CUSTOM_VIDEO_OPTIONS; nOption++)
    {
        if (RenderSystem::pCurDev->m_cIdentifier.VendorId == PCI_VENDOR_ATI && !RenderSystem::r_settings.m_bAllowAtiAntiAliasing &&
            nOption == VIDEO_OPTION_ANTIALIASING)
        {
            continue;
        }
        CGuiButton* pOption = new CGuiButton();
        pOption->Initialize(cOptionExtent, pOptionProto);
        pOption->m_cText.m_cParams.SetStrRef(g_acVideoOptions[nOption]);
        pOption->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomVideo::OnEnter);
        pOption->AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelCustomVideo::OnMouseWheel);
        if (nOption == VIDEO_OPTION_BRIGHTNESS)
        {
            pOption->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomVideo::OnBrightness);
            pOption->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnBrightness);
        }
        lOptions.Add(pOption);

        CGuiButton* pValue = new CGuiButton();
        pValue->Initialize(cValueExtent, pValueProto);
        pValue->AddEvent(GUIEVENT_ACTIVE_ON, this, (PFNGUIEVENT)&CPanelCustomVideo::OnEnter);
        pValue->AddEvent(GUIEVENT_MOUSE_WHEEL, this, (PFNGUIEVENT)&CPanelCustomVideo::OnMouseWheel);
        pValue->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnButtonClick);
        switch (nOption)
        {
            case VIDEO_OPTION_BRIGHTNESS:
                pValue->m_cText.m_cParams.SetText("");
                pValue->AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomVideo::OnBrightness);
                pValue->AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnBrightness);
                break;
            case VIDEO_OPTION_ASPECT_RATIO:
            {
                RenderDevice* pDevice = &RenderSystem::devices[m_cSettings.m_nAdapter];
                BOOL bWidescreen = FALSE;
                BOOL bNormal = FALSE;
                for (unsigned int nMode = 0; nMode < pDevice->GetNumModes(); nMode++)
                {
                    DisplayMode* pMode = pDevice->GetDisplayMode(nMode);
                    float fRatio = pMode->GetAspectRatio();
                    if (pMode->GetBitsPerPixel() == (m_cSettings.m_nDisplayFormat + 1) * 16 && pMode->GetRefreshRate() == m_cSettings.m_nRefreshRate)
                    {
                        if (fRatio <= ASPECT_RATIO_NORMAL)
                        {
                            bNormal = TRUE;
                        }
                        else
                        {
                            bWidescreen = TRUE;
                        }
                    }
                }
                m_bBothAspectRatios = bWidescreen && bNormal;
                if (!m_bBothAspectRatios)
                {
                    m_cSettings.m_bWidescreen = bWidescreen != FALSE;
                    pValue->m_cText.m_cParams.SetColor(Vector(0.5f, 0.5f, 0.5f));
                }
                pValue->m_cText.m_cParams.SetStrRef(STRREF_ASPECT_RATIO_NORMAL + (m_cSettings.m_bWidescreen ? 1 : 0));
                break;
            }
            case VIDEO_OPTION_RESOLUTION:
            {
                char sBuffer[24];
                memset(sBuffer, 0, sizeof(sBuffer));
                sprintf(sBuffer, "%i x %i", m_cSettings.m_nWidth, m_cSettings.m_nHeight);
                pValue->m_cText.m_cParams.SetText(sBuffer);
                break;
            }
            case VIDEO_OPTION_REFRESH_RATE:
                setRateValue(pValue, m_cSettings.m_nRefreshRate);
                break;
            case VIDEO_OPTION_SOFT_SHADOWS:
                setBoolValue(pValue, m_cSettings.m_bSoftShadows);
                break;
            case VIDEO_OPTION_ANTIALIASING:
                setFSAAValue(pValue, m_cSettings.m_nAntiAliasing);
                break;
            case VIDEO_OPTION_BLOOM_LIGHTING:
                setBoolValue(pValue, m_cSettings.m_bBloomLighting);
                break;
            case VIDEO_OPTION_FRAME_BUFFER_EFFECTS:
                setBoolValue(pValue, m_cSettings.m_bFrameBufferEffects);
                break;
            case VIDEO_OPTION_MOTION_TRAILS:
                setBoolValue(pValue, m_cSettings.m_bMotionTrails);
                break;
        }
        lValues.Add(pValue);
        cOptionExtent.m_nTop += cOptionExtent.m_nHeight;
        cValueExtent.m_nTop += cValueExtent.m_nHeight;
        m_nNumOptions++;
    }
    m_lbOptions.AddControls(lOptions, TRUE, FALSE, FALSE, TRUE);
    m_lbValues.AddControls(lValues, TRUE, FALSE, FALSE, TRUE);
    SetActiveControl(&m_lbOptions, FALSE);
}

// PC 0x0054D6D0
CPanelCustomVideo::~CPanelCustomVideo()
{
    CPanelHelpBar* pHelpBar = m_pManager->AsWarriorsManager()->GetHelpBar();
    pHelpBar->m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
}

// PC 0x0054D4A0
int CPanelCustomVideo::GetVideoButtonValue(CGuiButton* pButton)
{
    if (pButton != NULL)
    {
        for (int nOption = 0; nOption < NUM_CUSTOM_VIDEO_OPTIONS; nOption++)
        {
            if (pButton->m_cText.m_cParams.m_nStrRef == g_acVideoOptions[nOption])
            {
                return nOption;
            }
        }
    }
    return -1;
}

// PC 0x0054D810
CGuiButton* CPanelCustomVideo::GetVideoValueButton(int nOption)
{
    CGuiListBox* pListBox = &m_lbOptions;
    for (int nRow = 0; nRow < pListBox->GetNumItems(); nRow++)
    {
        CGuiButton* pButton = pListBox->GetControl(nRow)->AsButton();
        if (pButton != NULL && pButton->m_cText.m_cParams.m_nStrRef == g_acVideoOptions[nOption])
        {
            return m_lbValues.GetControl(nRow)->AsButton();
        }
    }
    return NULL;
}

// PC 0x0054D880
void CPanelCustomVideo::SetDefaults(BOOL bKeepAdapter)
{
    if (!bKeepAdapter)
    {
        m_cSettings.m_nAdapter = 0;
    }
    m_cSettings.m_nWidth = DEFAULT_WIDTH;
    m_cSettings.m_nHeight = DEFAULT_HEIGHT;
    m_cSettings.m_nDisplayFormat = 1;
    m_cSettings.m_bSoftShadows = true;
    m_cSettings.m_bWidescreen = false;
    m_cSettings.m_nAntiAliasing = 0;
    m_cSettings.m_bBloomLighting = true;
    m_cSettings.m_bFrameBufferEffects = true;
    m_cSettings.m_bMotionTrails = true;
    m_cSettings.m_nRefreshRate = DEFAULT_REFRESH_RATE;
    if (m_lbValues.GetNumItems() > 0)
    {
        unsigned int anDefaults[] =
        {
            STRREF_ASPECT_RATIO_NORMAL, STRREF_RESOLUTION_640_480, STRREF_HELP_REFRESH_RATE, STRREF_OPTION_ON,
            STRREF_OPTION_OFF, STRREF_OPTION_ON, STRREF_OPTION_ON, STRREF_OPTION_ON
        };
        for (int nOption = 0; nOption < VIDEO_OPTION_BRIGHTNESS; nOption++)
        {
            CGuiButton* pButton = GetVideoValueButton(nOption);
            if (pButton != NULL)
            {
                if (nOption == VIDEO_OPTION_ANTIALIASING)
                {
                    setFSAAValue(pButton, m_cSettings.m_nAntiAliasing);
                }
                else if (nOption == VIDEO_OPTION_REFRESH_RATE)
                {
                    setRateValue(pButton, m_cSettings.m_nRefreshRate);
                }
                else
                {
                    pButton->m_cText.m_cParams.SetStrRef(anDefaults[nOption]);
                }
            }
        }
    }
}

// PC 0x0054D990
void CPanelCustomVideo::OnAccept(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        OnSaveAndExit(pControl, nParam);
    }
}

// PC 0x0054D4D0
void CPanelCustomVideo::OnBrightness(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_CUSTOM_VIDEO);
        m_pManager->AsWarriorsManager()->NewPanel(PANEL_OPTIONS_VIDEO, 0);
    }
}

// PC 0x0054D9D0
void CPanelCustomVideo::OnUp(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        m_bPassInputToControl = FALSE;
        if (pControl == &m_btnAccept || pControl == &m_btnDefaults || pControl == &m_btnCancel)
        {
            m_lbOptions.SetSelectedControl(m_lbOptions.GetNumItems() - 1, FALSE);
            SetActiveControl(&m_lbOptions, FALSE);
        }
        else if (m_lbOptions.GetSelectedItem() == 0)
        {
            m_lbValues.SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_btnAccept, FALSE);
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x0054DA70
void CPanelCustomVideo::OnDown(CGuiControl* pControl, long nParam)
{
    if (nParam == -1)
    {
        m_bPassInputToControl = FALSE;
        if (pControl == &m_btnAccept || pControl == &m_btnDefaults || pControl == &m_btnCancel)
        {
            m_lbOptions.SetSelectedControl(0, FALSE);
            SetActiveControl(&m_lbOptions, FALSE);
        }
        else if (m_lbOptions.GetSelectedItem() == m_lbOptions.GetNumItems() - 1)
        {
            m_lbValues.SetSelectedControl(-1, FALSE);
            SetActiveControl(&m_btnAccept, FALSE);
        }
        else
        {
            m_bPassInputToControl = TRUE;
        }
    }
}

// PC 0x0054DB10
void CPanelCustomVideo::OnLeft(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pListBox = pControl->AsCGuiListBox();
    if (pListBox != NULL && pListBox->GetSelectedItem() >= 0 && nParam == -1)
    {
        int nOption = GetVideoButtonValue(m_lbOptions.GetControl(pListBox->GetSelectedItem())->AsButton());
        RenderDevice* pDevice = &RenderSystem::devices[m_cSettings.m_nAdapter];
        BOOL bAspectChanged = FALSE;
        unsigned int nTried = 0;
        CGuiButton* pButton;
        switch (nOption)
        {
            case VIDEO_OPTION_ASPECT_RATIO:
                if (!m_bBothAspectRatios)
                {
                    break;
                }
                m_cSettings.m_bWidescreen = !m_cSettings.m_bWidescreen;
                pButton = GetVideoValueButton(VIDEO_OPTION_ASPECT_RATIO);
                pButton->m_cText.m_cParams.SetStrRef(STRREF_ASPECT_RATIO_NORMAL + (m_cSettings.m_bWidescreen ? 1 : 0));
                bAspectChanged = TRUE;
            case VIDEO_OPTION_RESOLUTION:
            {
                DisplayMode* pOldMode = pDevice->GetDisplayMode(m_cSettings.m_nWidth, m_cSettings.m_nHeight, (m_cSettings.m_nDisplayFormat + 1) * 16, m_cSettings.m_nRefreshRate);
                unsigned int nMode = pOldMode->m_nMode;
                DisplayMode* pMode;
                float fRatio;
                do
                {
                    if (!bAspectChanged || nTried != 0)
                    {
                        if (bAspectChanged && m_cSettings.m_bWidescreen)
                        {
                            nMode++;
                        }
                        else
                        {
                            nMode--;
                        }
                    }
                    if (nMode >= pDevice->GetNumModes())
                    {
                        nMode = pDevice->GetNumModes() - 1;
                    }
                    pMode = pDevice->GetDisplayMode(nMode);
                    fRatio = pMode->GetAspectRatio();
                    if (++nTried > pDevice->GetNumModes())
                    {
                        pMode = pOldMode;
                        break;
                    }
                }
                while (pMode->GetBitsPerPixel() != (m_cSettings.m_nDisplayFormat + 1) * 16 ||
                       pMode->GetRefreshRate() != m_cSettings.m_nRefreshRate ||
                       (fRatio <= ASPECT_RATIO_NORMAL && m_cSettings.m_bWidescreen) ||
                       (fRatio > ASPECT_RATIO_NORMAL && !m_cSettings.m_bWidescreen));
                m_cSettings.m_nWidth = pMode->GetWidth();
                m_cSettings.m_nHeight = pMode->GetHeight();
                char sBuffer[32];
                sprintf(sBuffer, "%u x %u", m_cSettings.m_nWidth, m_cSettings.m_nHeight);
                CExoString sMode(sBuffer);
                pButton = GetVideoValueButton(VIDEO_OPTION_RESOLUTION);
                pButton->m_cText.m_cParams.SetText(sMode);
                break;
            }
            case VIDEO_OPTION_REFRESH_RATE:
            {
                DisplayMode* pOldMode = pDevice->GetDisplayMode(m_cSettings.m_nWidth, m_cSettings.m_nHeight, (m_cSettings.m_nDisplayFormat + 1) * 16, m_cSettings.m_nRefreshRate);
                unsigned int nMode = pOldMode->m_nMode;
                DisplayMode* pMode;
                do
                {
                    nMode--;
                    if (nMode >= pDevice->GetNumModes())
                    {
                        nMode = pDevice->GetNumModes() - 1;
                    }
                    pMode = pDevice->GetDisplayMode(nMode);
                    nTried++;
                    if (nTried > pDevice->GetNumModes())
                    {
                        pMode = pOldMode;
                        break;
                    }
                }
                while (pMode->GetBitsPerPixel() != (m_cSettings.m_nDisplayFormat + 1) * 16 ||
                       pMode->GetWidth() != m_cSettings.m_nWidth ||
                       pMode->GetHeight() != m_cSettings.m_nHeight);
                m_cSettings.m_nRefreshRate = pMode->GetRefreshRate();
                setRateValue(GetVideoValueButton(VIDEO_OPTION_REFRESH_RATE), m_cSettings.m_nRefreshRate);
                break;
            }
            case VIDEO_OPTION_SOFT_SHADOWS:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_SOFT_SHADOWS), m_cSettings.m_bSoftShadows);
                break;
            case VIDEO_OPTION_ANTIALIASING:
            {
                DisplayMode* pMode = pDevice->GetDisplayMode(m_cSettings.m_nWidth, m_cSettings.m_nHeight, (m_cSettings.m_nDisplayFormat + 1) * 16, m_cSettings.m_nRefreshRate);
                if (pMode != NULL)
                {
                    m_cSettings.m_nAntiAliasing = m_cSettings.m_nAntiAliasing == 0 ? pMode->m_nMultiSampleTypes - 1 : m_cSettings.m_nAntiAliasing - 1;
                    setFSAAValue(GetVideoValueButton(VIDEO_OPTION_ANTIALIASING), m_cSettings.m_nAntiAliasing);
                }
                break;
            }
            case VIDEO_OPTION_BLOOM_LIGHTING:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_BLOOM_LIGHTING), m_cSettings.m_bBloomLighting);
                break;
            case VIDEO_OPTION_FRAME_BUFFER_EFFECTS:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_FRAME_BUFFER_EFFECTS), m_cSettings.m_bFrameBufferEffects);
                break;
            case VIDEO_OPTION_MOTION_TRAILS:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_MOTION_TRAILS), m_cSettings.m_bMotionTrails);
                break;
        }
    }
}

// PC 0x0054DEE0
void CPanelCustomVideo::OnRight(CGuiControl* pControl, long nParam)
{
    CGuiListBox* pListBox = pControl->AsCGuiListBox();
    if (pListBox != NULL && pListBox->GetSelectedItem() >= 0 && nParam == 1)
    {
        int nOption = GetVideoButtonValue(m_lbOptions.GetControl(pListBox->GetSelectedItem())->AsButton());
        RenderDevice* pDevice = &RenderSystem::devices[m_cSettings.m_nAdapter];
        BOOL bAspectChanged = FALSE;
        unsigned int nTried = 0;
        CGuiButton* pButton;
        switch (nOption)
        {
            case VIDEO_OPTION_ASPECT_RATIO:
                if (!m_bBothAspectRatios)
                {
                    break;
                }
                m_cSettings.m_bWidescreen = !m_cSettings.m_bWidescreen;
                pButton = GetVideoValueButton(VIDEO_OPTION_ASPECT_RATIO);
                pButton->m_cText.m_cParams.SetStrRef(STRREF_ASPECT_RATIO_NORMAL + (m_cSettings.m_bWidescreen ? 1 : 0));
                bAspectChanged = TRUE;
            case VIDEO_OPTION_RESOLUTION:
            {
                DisplayMode* pOldMode = pDevice->GetDisplayMode(m_cSettings.m_nWidth, m_cSettings.m_nHeight, (m_cSettings.m_nDisplayFormat + 1) * 16, m_cSettings.m_nRefreshRate);
                unsigned int nMode = pOldMode->m_nMode;
                DisplayMode* pMode;
                float fRatio;
                do
                {
                    if (bAspectChanged)
                    {
                        if (nTried != 0)
                        {
                            if (m_cSettings.m_bWidescreen)
                            {
                                nMode = (nMode + 1) % pDevice->m_nModes;
                            }
                            else
                            {
                                nMode = (nMode - 1) % pDevice->m_nModes;
                            }
                        }
                    }
                    else
                    {
                        nMode = (nMode + 1) % pDevice->m_nModes;
                    }
                    pMode = pDevice->GetDisplayMode(nMode);
                    fRatio = pMode->GetAspectRatio();
                    if (++nTried > pDevice->GetNumModes())
                    {
                        pMode = pOldMode;
                        break;
                    }
                }
                while (pMode->GetBitsPerPixel() != (m_cSettings.m_nDisplayFormat + 1) * 16 ||
                       pMode->GetRefreshRate() != m_cSettings.m_nRefreshRate ||
                       (fRatio <= ASPECT_RATIO_NORMAL && m_cSettings.m_bWidescreen) ||
                       (fRatio > ASPECT_RATIO_NORMAL && !m_cSettings.m_bWidescreen));
                m_cSettings.m_nWidth = pMode->GetWidth();
                m_cSettings.m_nHeight = pMode->GetHeight();
                char sBuffer[32];
                sprintf(sBuffer, "%u x %u", m_cSettings.m_nWidth, m_cSettings.m_nHeight);
                CExoString sMode(sBuffer);
                pButton = GetVideoValueButton(VIDEO_OPTION_RESOLUTION);
                pButton->m_cText.m_cParams.SetText(sMode);
                break;
            }
            case VIDEO_OPTION_REFRESH_RATE:
            {
                DisplayMode* pOldMode = pDevice->GetDisplayMode(m_cSettings.m_nWidth, m_cSettings.m_nHeight, (m_cSettings.m_nDisplayFormat + 1) * 16, m_cSettings.m_nRefreshRate);
                unsigned int nMode = pOldMode->m_nMode;
                DisplayMode* pMode;
                do
                {
                    nMode = (nMode + 1) % pDevice->GetNumModes();
                    pMode = pDevice->GetDisplayMode(nMode);
                    nTried++;
                    if (nTried > pDevice->GetNumModes())
                    {
                        pMode = pOldMode;
                        break;
                    }
                }
                while (pMode->GetBitsPerPixel() != (m_cSettings.m_nDisplayFormat + 1) * 16 ||
                       pMode->GetWidth() != m_cSettings.m_nWidth ||
                       pMode->GetHeight() != m_cSettings.m_nHeight);
                m_cSettings.m_nRefreshRate = pMode->GetRefreshRate();
                setRateValue(GetVideoValueButton(VIDEO_OPTION_REFRESH_RATE), m_cSettings.m_nRefreshRate);
                break;
            }
            case VIDEO_OPTION_SOFT_SHADOWS:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_SOFT_SHADOWS), m_cSettings.m_bSoftShadows);
                break;
            case VIDEO_OPTION_ANTIALIASING:
            {
                DisplayMode* pMode = pDevice->GetDisplayMode(m_cSettings.m_nWidth, m_cSettings.m_nHeight, (m_cSettings.m_nDisplayFormat + 1) * 16, m_cSettings.m_nRefreshRate);
                if (pMode != NULL && pMode->m_nMultiSampleTypes != 0)
                {
                    m_cSettings.m_nAntiAliasing = (m_cSettings.m_nAntiAliasing + 1) % pMode->m_nMultiSampleTypes;
                    setFSAAValue(GetVideoValueButton(VIDEO_OPTION_ANTIALIASING), m_cSettings.m_nAntiAliasing);
                }
                break;
            }
            case VIDEO_OPTION_BLOOM_LIGHTING:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_BLOOM_LIGHTING), m_cSettings.m_bBloomLighting);
                break;
            case VIDEO_OPTION_FRAME_BUFFER_EFFECTS:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_FRAME_BUFFER_EFFECTS), m_cSettings.m_bFrameBufferEffects);
                break;
            case VIDEO_OPTION_MOTION_TRAILS:
                toggleValue(GetVideoValueButton(VIDEO_OPTION_MOTION_TRAILS), m_cSettings.m_bMotionTrails);
                break;
        }
    }
}

// PC 0x0054E2A0
void CPanelCustomVideo::OnEnter(CGuiControl* pControl, long nParam)
{
    CGuiLabel* pArrowLeft = &m_lblArrowLeft;
    CGuiLabel* pArrowRight = &m_lblArrowRight;
    pArrowLeft->SetEnabledFlag(FALSE);
    pArrowRight->SetEnabledFlag(FALSE);
    if (pControl == &m_btnAccept)
    {
        m_lbValues.SetSelectedControl(-1, FALSE);
        m_lbOptions.SetSelectedControl(-1, FALSE);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ACCEPT);
    }
    else if (pControl == &m_btnDefaults)
    {
        m_lbValues.SetSelectedControl(-1, FALSE);
        m_lbOptions.SetSelectedControl(-1, FALSE);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_DEFAULT);
    }
    else if (pControl == &m_btnCancel)
    {
        m_lbValues.SetSelectedControl(-1, FALSE);
        m_lbOptions.SetSelectedControl(-1, FALSE);
        m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_CANCEL);
    }
    else
    {
        CGuiListBox* pListBox = pControl->m_pParent->AsCGuiListBox();
        CGuiListBox* pOther;
        if (pListBox == &m_lbOptions)
        {
            pOther = &m_lbValues;
        }
        else
        {
            pOther = &m_lbOptions;
        }
        int nOption;
        if (pListBox->GetSelectedItem() >= 0)
        {
            nOption = GetVideoButtonValue(m_lbOptions.GetControl(pListBox->GetSelectedItem())->AsButton());
        }
        else
        {
            nOption = -1;
        }
        if (pOther != NULL)
        {
            pOther->SetTopVisible(pListBox->m_nTopVisibleItem, false);
            pOther->SetSelectedControl(pListBox->GetSelectedItem(), FALSE);
        }
        if (nOption >= 0)
        {
            SetActiveControl(&m_lbOptions, FALSE);
            if (nOption == VIDEO_OPTION_RESOLUTION || nOption == VIDEO_OPTION_SOFT_SHADOWS || nOption == VIDEO_OPTION_ASPECT_RATIO ||
                (nOption == VIDEO_OPTION_REFRESH_RATE && RenderSystem::pCurDev->countRefreshRates(m_cSettings.m_nWidth, m_cSettings.m_nHeight, (m_cSettings.m_nDisplayFormat + 1) * 16) > 1) ||
                (nOption == VIDEO_OPTION_ANTIALIASING && RenderSystem::pCurDev->m_pCurMode->m_nMultiSampleTypes > 1) ||
                nOption == VIDEO_OPTION_BLOOM_LIGHTING || nOption == VIDEO_OPTION_FRAME_BUFFER_EFFECTS || nOption == VIDEO_OPTION_MOTION_TRAILS)
            {
                CGuiExtent cArrow = m_lblArrowLeft.m_cExtent;
                CGuiExtent cList = m_lbValues.m_cExtent;
                CGuiExtent cItem = m_lbValues.GetSelectedControl()->m_cExtent;
                cArrow.m_nLeft = cItem.m_nLeft + cList.m_nLeft;
                cArrow.m_nTop = cItem.m_nTop + cList.m_nTop;
                pArrowLeft->SetExtent(cArrow);
                pArrowLeft->SetEnabledFlag(TRUE);
                cArrow.m_nLeft = cList.m_nLeft + cItem.m_nLeft + cItem.m_nWidth - cArrow.m_nWidth;
                pArrowRight->SetExtent(cArrow);
                pArrowRight->SetEnabledFlag(TRUE);
            }
            switch (nOption)
            {
                case VIDEO_OPTION_ASPECT_RATIO:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ASPECT_RATIO);
                    break;
                case VIDEO_OPTION_RESOLUTION:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_RESOLUTION);
                    break;
                case VIDEO_OPTION_REFRESH_RATE:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_REFRESH_RATE);
                    break;
                case VIDEO_OPTION_BRIGHTNESS:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BRIGHTNESS);
                    break;
                case VIDEO_OPTION_SOFT_SHADOWS:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_SOFT_SHADOWS);
                    break;
                case VIDEO_OPTION_ANTIALIASING:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_ANTIALIASING);
                    break;
                case VIDEO_OPTION_BLOOM_LIGHTING:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_BLOOM_LIGHTING);
                    break;
                case VIDEO_OPTION_FRAME_BUFFER_EFFECTS:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_FRAME_BUFFER_EFFECTS);
                    break;
                case VIDEO_OPTION_MOTION_TRAILS:
                    m_pManager->AsWarriorsManager()->SetHelpBarText(STRREF_HELP_FOCUS_TRAILS);
                    break;
            }
        }
    }
}

// PC 0x0054E650
void CPanelCustomVideo::OnDefaults(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        SetDefaults(FALSE);
    }
}

void CPanelCustomVideo::OnMouseWheel(CGuiControl* pControl, long nParam)
{
}

// PC 0x0054E670
void CPanelCustomVideo::OnButtonClick(CGuiControl* pControl, long nParam)
{
    if (m_lblArrowLeft.GetEnabled())
    {
        CGuiExtent cArrow = m_lblArrowLeft.m_cExtent;
        CGuiMouseInfo* pMouseInfo = (CGuiMouseInfo*)nParam;
        int nX = pMouseInfo->m_nX;
        int nY = pMouseInfo->m_nY;
        pMouseInfo->GetGUILocalCoords(pControl, nX, nY);
        if (nX < cArrow.m_nWidth)
        {
            OnLeft(&m_lbValues, -1);
        }
        else if (nX > pControl->m_cExtent.m_nWidth - cArrow.m_nWidth)
        {
            OnRight(&m_lbValues, 1);
        }
    }
}

// PC 0x0054E860
void CPanelCustomVideo::OnCancel(CGuiControl* pControl, long nParam)
{
    if (nParam == 1 || nParam == (long)&CGuiManager::m_MouseInfo)
    {
        g_pAppBase->GetGuiManager()->PlayGuiSound(GUI_SOUND_B_BUTTON);
        ConfirmCancelChanges();
    }
}

// PC 0x0054E710
void CPanelCustomVideo::ConfirmCancelChanges()
{
    BOOL bChanged = FALSE;
    if (RenderSystem::r_settings.m_nWidth != m_cSettings.m_nWidth ||
        RenderSystem::r_settings.m_nHeight != m_cSettings.m_nHeight ||
        RenderSystem::r_settings.m_nDisplayFormat != m_cSettings.m_nDisplayFormat ||
        RenderSystem::r_settings.m_nRefreshRate != m_cSettings.m_nRefreshRate ||
        RenderSystem::r_settings.m_bSoftShadows != m_cSettings.m_bSoftShadows ||
        RenderSystem::r_settings.m_nAntiAliasing != m_cSettings.m_nAntiAliasing ||
        RenderSystem::r_settings.m_bBloomLighting != m_cSettings.m_bBloomLighting ||
        RenderSystem::r_settings.m_bFrameBufferEffects != m_cSettings.m_bFrameBufferEffects ||
        RenderSystem::r_settings.m_bMotionTrails != m_cSettings.m_bMotionTrails)
    {
        bChanged = TRUE;
    }
    if (bChanged)
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
        CPanelConfirmation* pConfirm = g_pAppBase->GetGuiManager()->GetConfirmation();
        EXOASSERT(pConfirm);
        pConfirm->SetTextLabel(STRREF_CONFIRM_CANCEL);
        pConfirm->m_btnYes.m_cText.m_cParams.SetStrRef(STRREF_YES);
        pConfirm->m_btnNo.m_cText.m_cParams.SetStrRef(STRREF_NO);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_ACTIVATE, this, (PFNGUIEVENT)&CPanelCustomVideo::OnExitNoSave);
        pConfirm->m_btnYes.AddEvent(GUIEVENT_SELECT, this, (PFNGUIEVENT)&CPanelCustomVideo::OnExitNoSave);
    }
    else
    {
        OnExitNoSave(NULL, 0);
    }
}

// PC 0x0054D510
void CPanelCustomVideo::OnExitNoSave(CGuiControl* pControl, long nParam)
{
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CUSTOM_VIDEO);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
}

// PC 0x0054D570
void CPanelCustomVideo::OnSaveAndExit(CGuiControl* pControl, long nParam)
{
    if (RenderSystem::r_settings.m_nWidth != m_cSettings.m_nWidth ||
        RenderSystem::r_settings.m_nHeight != m_cSettings.m_nHeight ||
        RenderSystem::r_settings.m_nDisplayFormat != m_cSettings.m_nDisplayFormat ||
        RenderSystem::r_settings.m_nRefreshRate != m_cSettings.m_nRefreshRate ||
        RenderSystem::r_settings.m_bSoftShadows != m_cSettings.m_bSoftShadows ||
        RenderSystem::r_settings.m_nAntiAliasing != m_cSettings.m_nAntiAliasing ||
        RenderSystem::r_settings.m_bBloomLighting != m_cSettings.m_bBloomLighting ||
        RenderSystem::r_settings.m_bFrameBufferEffects != m_cSettings.m_bFrameBufferEffects ||
        RenderSystem::r_settings.m_bMotionTrails != m_cSettings.m_bMotionTrails)
    {
        D3DRender::EndScene(FALSE);
        RenderSystem::ApplySettings(&m_cSettings);
        m_cSettings.Save();
    }
    if (m_pManager->AsWarriorsManager()->GetPanel100() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetPanel100()->ResChangeUpdate();
    }
    if (m_pManager->AsWarriorsManager()->GetCombatStyleSelector() != NULL)
    {
        m_pManager->AsWarriorsManager()->GetCombatStyleSelector()->ResChangeUpdate();
    }
    for (int nPanel = 0; nPanel < NUM_PANEL_TYPES; nPanel++)
    {
        if (m_pManager->AsWarriorsManager()->GetPanel((ePanelTypes)nPanel) != NULL)
        {
            m_pManager->AsWarriorsManager()->GetPanel((ePanelTypes)nPanel)->ResChangeUpdate();
        }
    }
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CUSTOM_VIDEO);
    g_pAppBase->GetGuiManager()->DeletePanel(PANEL_CONFIRMATION);
    if (!g_pAppBase->GetGuiManager()->IsGameSceneSaved())
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_OPTIONS, 0);
    }
}

