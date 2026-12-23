///////////////////////////////////////////////////////////////////////////////
//  cpanelloadingscreen.cpp
//
//  The loading screen and the movies played over it
///////////////////////////////////////////////////////////////////////////////

#include "../Aurora/aurora.h"
#include "../Aurora/aurgui.h"
#include "../Aurora/aurrenderdx.h"
#include "cpanelloadingscreen.h"

#include "cappbase.h"
#include "carea.h"
#include "ccampaign.h"
#include "cexomovieplayer.h"
#include "cgameoptions.h"
#include "cgamepause.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "controllerrumble.h"
#include "cplayercreature.h"
#include "crules.h"
#include "exo2da.h"
#include "exotlktable.h"
#include "../script/script.h"

int AurWindowUp();
void SetClearColor(float fRed, float fGreen, float fBlue, float fAlpha);

// The columns of loadscreen.2da and loadmovie.2da
#define LOADSCREEN_IMAGE                1
#define LOADSCREEN_SET                  2
#define LOADMOVIE_MOVIE                 1

// The column of worldmapinfo.2da with the set of loading screens of the area
#define AREAS_TAG                       1
#define AREAS_LOADSCREEN_SET            21

#define STRREF_SKIP                     130661

#define LOADING_HINT_TIME               10000000
#define LOADING_MOVIE_SLEEP             6
#define LOADING_MOVIE_FRAME_TIME        0.006f

// The movie played when one is not found, and the one that cannot be skipped
#define MOVIE_FALLBACK                  "quickbink"
#define MOVIE_CREDITS                   "creditmovie"

//
inline void GetClearColor(float* pfColor)
{
    pfColor[0] = (D3DRender::cm_pfClearColor & 0xFF) / 255.0f;
    pfColor[1] = ((D3DRender::cm_pfClearColor >> 8) & 0xFF) / 255.0f;
    pfColor[2] = ((D3DRender::cm_pfClearColor >> 16) & 0xFF) / 255.0f;
    pfColor[3] = ((D3DRender::cm_pfClearColor >> 24) & 0xFF) / 255.0f;
}

// PC 0x00559FB0
void CPanelLoadingScreen::SetSteps(int nSteps)
{
    m_pbProgress.SetMaxValue(nSteps);
}

// PC 0x00559FC0
void CPanelLoadingScreen::SetCurrentStep(int nStep)
{
    m_pbProgress.SetCurValue(nStep, 0.0f);
}

// PC 0x00559FE0
void CPanelLoadingScreen::IncrementStep()
{
    if (this != NULL)
    {
        m_pbProgress.SetCurValue(m_pbProgress.m_nCurValue + 1, 0.0f);
    }
}

// PC 0x0055A000
C2DA* CPanelLoadingScreen::GetLoading2DA()
{
    C2DA* pLoading = new C2DA("loadscreen", FALSE);
    if (pLoading != NULL)
    {
        pLoading->Load2DArray();
    }
    return pLoading;
}

// PC 0x0055A080
C2DA* CPanelLoadingScreen::GetMovie2DA()
{
    C2DA* pMovies = new C2DA("loadmovie", FALSE);
    if (pMovies != NULL)
    {
        pMovies->Load2DArray();
    }
    return pMovies;
}

// PC 0x0055A100
void CPanelLoadingScreen::SetBackground(const CExoString& sImage)
{
    m_pBackground->SetFillImage(sImage);
}

// PC 0x0055A130
int CPanelLoadingScreen::GetNextLoadScreenHint(int bTechnical)
{
    int nHint = 0;
    int nResult = 0;
    int nHintNum = 0;
    int nOverride = -1;
    CCampaign* pCampaign = g_pAppBase->m_pCampaign;
    if (pCampaign != NULL)
    {
        nHintNum = pCampaign->m_nHintNum;
        nOverride = pCampaign->m_nLoadHintOverride;
    }
    C2DA* pAreaHints = new C2DA("hintsarea", FALSE);
    C2DA* pGeneralHints = new C2DA("hintsgeneral", FALSE);
    C2DA* pTechHints = new C2DA("hintstech", FALSE);
    if (pAreaHints != NULL && pGeneralHints != NULL && pTechHints != NULL)
    {
        if (pAreaHints->Load2DArray() && pGeneralHints->Load2DArray() && pTechHints->Load2DArray())
        {
            if (nOverride == -1 && !bTechnical)
            {
                int nChapter = g_pAppBase->GetCampaign()->m_nReserved416;
                if (nChapter < 1)
                {
                    nChapter = 1;
                }
                if (!pAreaHints->GetINTEntry(m_sAreaTag, m_nHintsUsed, &nHint))
                {
                    if (pGeneralHints->GetINTEntry(nHintNum, nChapter - 1, &nHint))
                    {
                        nHintNum++;
                    }
                    else
                    {
                        pGeneralHints->GetINTEntry(0, nChapter - 1, &nHint);
                        nHintNum = 1;
                    }
                    if (g_pAppBase->m_pCampaign != NULL)
                    {
                        g_pAppBase->GetCampaign()->m_nHintNum = nHintNum;
                    }
                }
                else
                {
                    g_pAppBase->GetCampaign()->SetHintsUsedByTag(m_sAreaTag, m_nHintsUsed++);
                }
                nResult = nHint;
            }
            else if (bTechnical)
            {
                int nRow = g_pAppBase->GetGameOptions()->m_nReserved540;
                nRow = nRow % pTechHints->GetNumRows();
                if (pTechHints->GetINTEntry(nRow, 0, &nHint))
                {
                    nResult = nHint;
                }
                g_pAppBase->GetGameOptions()->m_nReserved540 = nRow + 1;
                g_pAppBase->GetGameOptions()->SaveToDisk();
            }
            else
            {
                nResult = nOverride;
                g_pAppBase->GetCampaign()->m_nLoadHintOverride = -1;
            }
            pAreaHints->Unload2DArray();
            delete pAreaHints;
            pGeneralHints->Unload2DArray();
            delete pGeneralHints;
            pTechHints->Unload2DArray();
            delete pTechHints;
            return nResult;
        }
        delete pAreaHints;
        delete pGeneralHints;
        delete pTechHints;
    }
    return 0;
}

// PC 0x0055A490
void CPanelLoadingScreen::UpdateLabel(unsigned int nStrRef, int bTechnical)
{
    m_lblLoading.m_bEnabled = FALSE;
    if (nStrRef == (unsigned int)-1)
    {
        nStrRef = GetNextLoadScreenHint(bTechnical);
    }
    m_lblHint.m_cText.m_cParams.SetStrRef(nStrRef);
    m_nMovieIndex = nStrRef;
}

// PC 0x0055A4D0
void CPanelLoadingScreen::OnA(CGuiControl* pControl, long nParam)
{
    if (nParam == 1)
    {
        m_pManager->PlayGuiSound(0);
        m_bSkipped = TRUE;
    }
}

// PC 0x0055A500
void CPanelLoadingScreen::Update(float fElapsed)
{
    if (m_bSkipped)
    {
        m_pManager->AsWarriorsManager()->DeletePanel(PANEL_LOADING_SCREEN);
        return;
    }
    CGuiPanel::Update(fElapsed);
    if (m_nMovieIndex != -1 && g_pAppBase->m_pCampaign != NULL)
    {
        unsigned __int64 nTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
        if (nTime - m_nLastHintTime > LOADING_HINT_TIME)
        {
            UpdateLabel((unsigned int)-1, TRUE);
            m_nLastHintTime = nTime;
        }
    }
}

// PC 0x0055A5C0
void CPanelLoadingScreen::SetSubtitle(const CExoString& sText)
{
    m_lblSubtitle.SetEnabledFlag(!sText.IsEmpty() && g_pAppBase->GetGameOptions()->m_nSubtitles < 1);
    m_lblSubtitle.m_cText.m_cParams.SetText(sText);
}

// PC 0x0055A610
void CPanelLoadingScreen::InitializeThreadedMovie()
{
    if (m_hMovieDone == INVALID_HANDLE_VALUE)
    {
        m_pGamePause = new CGamePause;
        g_pAppBase->m_bThreadedMovie = TRUE;
        m_lblLoading.m_bEnabled = FALSE;
        m_lblHint.m_bEnabled = FALSE;
        m_lblLogo.m_bEnabled = FALSE;
        m_lblShade.m_bEnabled = FALSE;
        m_pbProgress.m_bEnabled = FALSE;
        CExoString sImage;
        m_pBackground->SetFillImage(sImage);
        m_hMovieThread = (HANDLE)1;
        m_hMovieDone = (HANDLE)1;
    }
}

// PC 0x0055A700
DWORD WINAPI ProgressThreadProc2(void* pParam)
{
    CPanelLoadingScreen* pPanel = (CPanelLoadingScreen*)pParam;
    UpdateScreen(TRUE, TRUE);
    while (TRUE)
    {
        bool bFinished = !pPanel->m_pMoviePlayer->IsMoviePlaying() || pPanel->m_bSkipped;
        if (bFinished)
        {
            break;
        }
        UpdateScreen(TRUE, TRUE);
        if (g_pAppBase->m_pControllerRumble != NULL)
        {
            g_pAppBase->GetControllerRumble()->UpdateRumble(LOADING_MOVIE_FRAME_TIME, LOADING_MOVIE_FRAME_TIME);
        }
        if (!pPanel->m_pMoviePlayer->ProcessInput())
        {
            break;
        }
        AurWindowUp();
        Sleep(LOADING_MOVIE_SLEEP);
    }
    pPanel->m_pMoviePlayer->StopMovie();
    g_pAppBase->m_bThreadedMovie = FALSE;
    float fColor[4];
    GetClearColor(fColor);
    SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    D3DRender::Clear(0, NULL, D3DCLEAR_TARGET, D3DRender::cm_pfClearColor, 1.0f, D3DRender::cm_dwClearStencil);
    SetClearColor(fColor[2], fColor[1], fColor[0], fColor[3]);
    D3DRender::BeginScene();
    return 0;
}

// PC 0x0055A8C0
void CPanelLoadingScreen::SetScreenIndex(int nScreenIndex)
{
    C2DA* pLoading = GetLoading2DA();
    if (pLoading != NULL)
    {
        CExoString sImage;
        pLoading->GetCExoStringEntry(nScreenIndex, LOADSCREEN_IMAGE, &sImage);
        m_pBackground->SetFillImage(sImage);
        m_nScreenIndex = nScreenIndex;
        delete pLoading;
    }
}

// PC 0x0055ABA0
CPanelLoadingScreen::CPanelLoadingScreen(CManagerWarriors* pManager, unsigned int bAutoSave)
    : CGuiPanel(pManager)
{
    m_pGamePause = NULL;
    m_hMovieDone = INVALID_HANDLE_VALUE;
    m_hMovieThread = INVALID_HANDLE_VALUE;
    m_nMovieIndex = -1;
    m_nScreenIndex = -1;
    m_nReserved4296 = 0;
    m_bSkipped = FALSE;
    m_nLastHintTime = g_pExoBase->GetExoTimers()->GetHighResolutionTimer();
    if (bAutoSave)
    {
        StartLoadFromLayout("autosaveprogress");
        InitControl(m_lblShade, "LabelShade", TRUE);
        InitControl(m_lblLogo, "LabelLogo", TRUE);
        InitControl(m_pbProgress, "ProgressBarMain", TRUE);
        InitControl(m_lblLoading, "lLoading", TRUE);
    }
    else
    {
        StartLoadFromLayout("loadprogress");
        InitControl(m_lblShade, "LabelShade", TRUE);
        InitControl(m_lblLogo, "LabelLogo", TRUE);
        InitControl(m_pbProgress, "ProgressBarMain", TRUE);
        InitControl(m_lblHint, "lLoadHint", TRUE);
        InitControl(m_lblSkip, "LabelSkip", TRUE);
        STR_RES strSkip;
        g_pExoBase->GetTlkTable()->Fetch(STRREF_SKIP, strSkip, 0, FALSE, TRUE);
        CAurGUIStringInternal* pString = m_lblSkip.m_cText.m_pString;
        pString->SetString(strSkip.m_sString.CStr());
        InitControl(m_lblLoading, "lLoading", TRUE);
        InitControl(m_lblSubtitle, "LabelSubtitle", TRUE);
    }
    AddEvent(GUIEVENT_BACK, this, (PFNGUIEVENT)&CPanelLoadingScreen::OnA);
    StopLoadFromLayout();
    SetActiveControl(&m_pbProgress, FALSE);
    m_lblSkip.SetEnabledFlag(FALSE);
    m_lblReserved2752.SetEnabledFlag(FALSE);
    m_lblSubtitle.SetEnabledFlag(FALSE);
    CGuiExtent cExtent = m_lblShade.m_cExtent;
    cExtent.m_nTop += 2;
    m_lblShade.SetExtent(cExtent);
    m_pbProgress.SetCurValue(0, 0.0f);
    m_pMoviePlayer = new CExoMoviePlayer;
    m_bThreadedMovie = TRUE;
    m_pbProgress.m_cFill.GetParams().m_bRoundTilesX = FALSE;
}

// PC 0x0055B070
CPanelLoadingScreen::~CPanelLoadingScreen()
{
    FinishThreadedMovie();
    delete m_pMoviePlayer;
    m_pMoviePlayer = NULL;
}

// PC 0x0055B1B0
void CPanelLoadingScreen::SetMovieIndex(int nMovieIndex, int bThreaded)
{
    C2DA* pMovies = GetMovie2DA();
    if (pMovies != NULL)
    {
        CExoString sMovie;
        pMovies->GetCExoStringEntry(nMovieIndex, LOADMOVIE_MOVIE, &sMovie);
        if (bThreaded)
        {
            m_lMovies.Add(sMovie);
            m_lCompleteScripts.Add();
        }
        else if (!sMovie.IsEmpty())
        {
            CExoString sImage("black");
            SetBackground(sImage);
            m_lblLogo.m_bEnabled = FALSE;
            m_pbProgress.m_bEnabled = FALSE;
            m_lblShade.m_bEnabled = FALSE;
        }
        delete pMovies;
    }
}

// PC 0x0055B2B0
void CPanelLoadingScreen::SetScreenSet(int nScreenSet)
{
    C2DA* pLoading = GetLoading2DA();
    if (pLoading != NULL)
    {
        if (pLoading->GetNumRows() != 0)
        {
            int nScreenIndex = -1;
            if (nScreenSet == 0)
            {
                nScreenIndex = rand() % pLoading->m_nNumRows;
            }
            else
            {
                CExoArrayList<int> lScreens;
                int nRows = pLoading->GetNumRows();
                int nSet;
                for (int nRow = 0; nRow < nRows; nRow++)
                {
                    pLoading->GetINTEntry(nRow, LOADSCREEN_SET, &nSet);
                    if (nSet == nScreenSet)
                    {
                        lScreens.Add(nRow);
                    }
                }
                if (lScreens.num != 0)
                {
                    nScreenIndex = lScreens[rand() % lScreens.num];
                }
            }
            if (nScreenIndex != -1)
            {
                CExoString sImage;
                pLoading->GetCExoStringEntry(nScreenIndex, LOADSCREEN_IMAGE, &sImage);
                if (m_hMovieDone == INVALID_HANDLE_VALUE)
                {
                    m_pBackground->SetFillImage(sImage);
                }
                m_nScreenIndex = nScreenIndex;
            }
        }
        delete pLoading;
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

// PC 0x0055A970
void CPanelLoadingScreen::FinishThreadedMovie()
{
    if (m_bThreadedMovie)
    {
        m_pMoviePlayer->m_bCanSkip = TRUE;
    }
    if (m_pMoviePlayer->CanSkip())
    {
        m_lblSkip.m_bEnabled = TRUE;
        m_lblReserved2752.m_bEnabled = TRUE;
    }
    if (m_hMovieDone != INVALID_HANDLE_VALUE)
    {
        ProgressThreadProc2(this);
    }
    m_bSkipped = TRUE;
    if (m_hMovieThread != INVALID_HANDLE_VALUE)
    {
        m_hMovieThread = INVALID_HANDLE_VALUE;
    }
    if (m_hMovieDone != INVALID_HANDLE_VALUE)
    {
        m_hMovieDone = INVALID_HANDLE_VALUE;
    }
    m_lblSkip.SetEnabledFlag(FALSE);
    m_lblReserved2752.SetEnabledFlag(FALSE);
    SetScreenIndex(GetScreenIndex());
    m_pbProgress.m_bEnabled = TRUE;
    m_lblShade.m_bEnabled = TRUE;
    m_lblLogo.m_bEnabled = TRUE;
    m_lblHint.m_bEnabled = TRUE;
    m_lblLoading.m_bEnabled = TRUE;
    g_pAppBase->m_bThreadedMovie = FALSE;
    delete m_pGamePause;
    m_pGamePause = NULL;
    if (m_lCompleteScripts.num > 0 && m_lCompleteScripts[0].IsValid())
    {
        CExoString sScript;
        unsigned long nAreaId = (unsigned long)-1;
        if (g_pAppBase->m_pCampaign != NULL && g_pAppBase->GetCampaign()->GetActiveArea() != NULL)
        {
            nAreaId = g_pAppBase->GetCampaign()->GetActiveArea()->m_oidSelf.m_nId;
        }
        m_lCompleteScripts[0].CopyToString(sScript);
        EXOWARNING(g_pAppBase->GetVirtualMachine()->RunScript(&sScript, nAreaId, TRUE), "CExoMoviePlayer:: Could not run OnCompleteScript");
        m_lCompleteScripts.DelIndex(0);
    }
}

//

#pragma inline_recursion(on)
// PC 0x0055B460
void CPanelLoadingScreen::UpdateThreadedMovie(float fElapsed)
{
    if (!m_pMoviePlayer->IsMoviePlaying())
    {
        int nError = m_pMoviePlayer->StartMovie(GetMovie(0));
        if (nError != -1)
        {
            if (nError != 0)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
                CPanelConfirmation* pPanel = g_pAppBase->GetGuiManager()->GetConfirmation();
                pPanel->HideCancelButton(TRUE);
                pPanel->SetTextLabel(nError);
                pPanel->DoAutoPause();
            }
            CExoString sMessage;
            sMessage.Format("Movie %s not found or other error occured.", GetMovie(0).GetResRefStr());
            EXOWARNING(FALSE, sMessage.CStr());
            if (GetMovie(0) != MOVIE_FALLBACK)
            {
                m_lMovies.DelIndex(0);
                m_lMovies.Add(MOVIE_FALLBACK);
                UpdateThreadedMovie(fElapsed);
            }
            else
            {
                SetScreenIndex(GetScreenIndex());
                m_pbProgress.SetEnabledFlag(TRUE);
                m_lblShade.SetEnabledFlag(TRUE);
                m_lblLogo.SetEnabledFlag(TRUE);
                m_lblHint.SetEnabledFlag(TRUE);
                m_lblLoading.SetEnabledFlag(TRUE);
                SetEvent(m_hMovieDone);
                if (m_lMovies.num > 0)
                {
                    m_lMovies.DelIndex(0);
                }
                if (m_lCompleteScripts.num > 0)
                {
                    m_lCompleteScripts.DelIndex(0);
                }
                return;
            }
        }
        else
        {
            if (GetMovie(0) != MOVIE_CREDITS && m_pMoviePlayer->CanSkip())
            {
                m_lblSkip.SetEnabledFlag(TRUE);
                m_lblReserved2752.SetEnabledFlag(TRUE);
            }
            m_pMoviePlayer->RemoveInputClass();
        }
    }
    else
    {
        m_pMoviePlayer->m_fFrameTime = fElapsed;
        m_pMoviePlayer->RenderFrame(FALSE, 0, 0, g_nScreenWidth, g_nScreenHeight);
        if (!m_pMoviePlayer->IsMoviePlaying())
        {
            SetEvent(m_hMovieDone);
            if (m_lMovies.num > 0)
            {
                m_lMovies.DelIndex(0);
            }
        }
    }
}

// PC 0x0055B990
void CPanelLoadingScreen::UpdateBackground()
{
    C2DA* pAreas = g_pRules->Get2DArrays()->Get2DA(TWODA_WORLDMAPINFO);
    int nRows = pAreas->GetNumRows();
    CExoString sTag;
    int nFound = -1;
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        pAreas->GetCExoStringEntry(nRow, AREAS_TAG, &sTag);
        if (m_sAreaTag.CompareNoCase(sTag))
        {
            nFound = nRow;
            break;
        }
    }
    if (nFound >= 0)
    {
        SetScreenSet(pAreas->GetINTEntry(nFound, AREAS_LOADSCREEN_SET));
    }
}

// PC 0x0055BA80
void CPanelLoadingScreen::Draw(float fElapsed)
{
    if (m_pManager->AsWarriorsManager()->GetLoadingScreen() == NULL)
    {
        FinishThreadedMovie();
    }
    else if (m_lMovies.num > 0 && m_lMovies[0].GetLength() > 0)
    {
        if (m_hMovieDone == INVALID_HANDLE_VALUE)
        {
            InitializeThreadedMovie();
        }
        else
        {
            UpdateThreadedMovie(fElapsed);
        }
        AurGUIRestoreSettings();
    }
    if (m_nExitState != m_nDefaultExitState)
    {
        CGuiPanel::Draw(fElapsed);
    }
}

void CPanelLoadingScreen::StartThreadedMovie()
{
}
