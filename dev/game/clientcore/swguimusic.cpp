#include "swguimusic.h"

#include "exobase.h"
#include "twodimarray.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "nwrules.h"
#include "twodimarrays.h"
#include "swguioptions.h"
#include "guiingame.h"
#ifndef _XBOX
// PC 0x0074C680 GOG 0x0074C4C0
void CSWGuiTitleMusic::OnPlayPicked(CSWGuiControl* pControl)
{
    if (m_lMusic.num >= 1 && m_pSelectedSong != NULL)
    {
        if (pControl->m_bSelected)
        {
            CMusicItemInfo* pInfo = (CMusicItemInfo*)m_pSelectedSong->GetUserData();
            m_pStreamingSound->SetLooping(m_bLooping);
            if (m_pStreamingSound->IsPlaying())
            {
                StopMusic();
            }
            CResRef cSong(pInfo->m_sFileName);
            m_pStreamingSound->Play(cSong, m_nMusicResType, FALSE, TRUE, FALSE);
            m_lblTrackName.m_cText.m_cParams.SetText(
                m_pSelectedSong->m_cText.m_cParams.m_sText);
        }
        m_bPlaying = TRUE;
    }
}
// PC 0x0074C730 GOG 0x0074C570
void CSWGuiTitleMusic::OnStopPicked(CSWGuiControl* pControl)
{
    if (m_lMusic.num >= 1 && pControl->m_bSelected &&
        m_pStreamingSound->IsPlaying())
    {
        StopMusic();
    }
}
// PC 0x0074C770 GOG 0x0074C5B0
void CSWGuiTitleMusic::OnNextPicked(CSWGuiControl* pControl)
{
    CSWGuiListBox* pList = &m_lbMusic;
    if (m_pSelectedSong == NULL)
    {
        pList->SetSelectedControl(0, FALSE);
    }
    else
    {
        int nNumItems = m_lbMusic.GetNumItems();
        pList->SetSelectedControl(m_pSelectedSong, FALSE);
        int nNext = m_lbMusic.m_nSelectedItem + 1;
        if (nNext >= nNumItems)
        {
            nNext = 0;
        }
        pList->SetSelectedControl(nNext, FALSE);
    }
    OnSongPicked(pList->GetSelectedControl());
    CMusicItemInfo* pInfo = (CMusicItemInfo*)m_pSelectedSong->GetUserData();
    m_pStreamingSound->SetLooping(m_bLooping);
    if (m_pStreamingSound->IsPlaying())
    {
        StopMusic();
    }
    CResRef cSong(pInfo->m_sFileName);
    m_pStreamingSound->Play(cSong, m_nMusicResType, FALSE, TRUE, FALSE);
    m_lblTrackName.m_cText.m_cParams.SetText(
        m_pSelectedSong->m_cText.m_cParams.m_sText);
    m_bPlaying = TRUE;
}

// PC 0x0074C200 GOG 0x0074C050
void CSWGuiTitleMusic::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0 &&
        (nEvent == GUIEVENT_CANCEL || nEvent == GUIEVENT_CANCEL_ALTERNATE))
    {
        if (m_pStreamingSound->IsPlaying())
        {
            m_pStreamingSound->Stop();
        }
        g_pAppManager->GetClientExoApp()->SetStartMenuMusicOnMovieEnd(TRUE);
        g_pAppManager->GetClientExoApp()->StartMenuMusic(TRUE, 127, 2);
        m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
        m_pManager->PopModalPanel();
        m_pManager->RemovePanel(this);
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
#endif
// PC 0x0074C290
CMusicItemInfo::CMusicItemInfo()
{
}
#ifndef _XBOX
// PC 0x0074C2A0 GOG 0x0074C0E0
void CSWGuiTitleMusic::OnLoopPicked(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_bLooping)
        {
            m_pStreamingSound->SetLooping(FALSE);
            m_bLooping = FALSE;
            m_btnLoop.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
            m_btnLoop.m_cHilite.m_cParams.SetPulsingAlpha(FALSE, FALSE, FALSE);
        }
        else
        {
            m_pStreamingSound->SetLooping(TRUE);
            m_bLooping = TRUE;
            m_btnLoop.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
            m_btnLoop.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, TRUE, FALSE);
        }
    }
}
// PC 0x0074C330 GOG 0x0074C170
void CSWGuiTitleMusic::StopMusic()
{
    m_bPlaying = FALSE;
    unsigned long nStartTime =
        (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    m_pStreamingSound->FadeAndStop(500);
    unsigned long nTime;
    do
    {
        g_pExoSound->Render();
        nTime = (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    } while (nTime - nStartTime < 500);
    m_lblTrackName.m_cText.m_cParams.SetText("");
}
// PC 0x0074C400 GOG 0x0074C240
void CSWGuiTitleMusic::OnSongPicked(CSWGuiControl* pControl)
{
    if (m_pSelectedSong != NULL)
    {
        m_pSelectedSong->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_pSelectedSong->m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_TEXT);
    }
    m_pSelectedSong = pControl->AsButton();
    m_pSelectedSong->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_BONUS;
    m_pSelectedSong->m_cText.m_cParams.SetDefaultColor(CGuiInGame::COLOR_NEW_BONUS);
    int nTrack = m_lbMusic.m_nSelectedItem + 1;
    CExoString sTrack;
    sTrack.Format("%d/%d", nTrack, m_nNumSongs);
    m_lblTrackNum.m_cText.m_cParams.SetText(sTrack);
}
// PC 0x0074C510 GOG 0x0074C350
void CSWGuiTitleMusic::OnMoveVolumeSlider(CSWGuiControl* pControl)
{
    int nMax = pControl->AsSlider()->GetMaxValue();
    int nValue = pControl->AsSlider()->m_nCurValue;
    g_pExoSound->SetMusicVolume((float)nValue / nMax, FALSE);
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume = nValue;
}
// PC 0x0074C570 GOG 0x0074C3B0
void CSWGuiTitleMusic::OnExitSlider(CSWGuiControl* pControl)
{
    CSWGuiImageParams* pParams = &pControl->AsSlider()->m_cImage.m_cParams;
    pParams->m_bPulsing = 1;
}
// PC 0x0074C850 GOG 0x0074C690
void CSWGuiTitleMusic::Draw(float fElapsed)
{
    if (m_bPlaying && !m_bLooping && m_pStreamingSound->IsDone())
    {
        OnNextPicked(NULL);
    }
    m_sldVolume.SetCurValue(m_sldVolume.m_nCurValue);
    CSWGuiPanel::Draw(fElapsed);
}
// PC 0x0074C970 GOG 0x0074C7B0
void CSWGuiTitleMusic::PopulateSongList()
{
    C2DA* pMusic = g_pRules->Get2DArrays()->m_pMusic;
    int nRows = pMusic->m_nNumRows;
    CMusicItemInfo cInfo;
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        CExoString sFileName;
        int nStrRef = 0;
        int nPlanet = 0;
        pMusic->GetCExoStringEntry(nRow, "FileName", &sFileName);
        pMusic->GetINTEntry(nRow, "StrrefName", &nStrRef);
        pMusic->GetINTEntry(nRow, "UnlockPlanet", &nPlanet);
        if (nPlanet >= 0 && nPlanet < TITLEMUSIC_NUM_PLANETS && m_bPlanetUnlocked[nPlanet])
        {
            cInfo.m_sFileName = sFileName;
            cInfo.m_nStrRef = nStrRef;
            m_lMusic.Add(cInfo);
        }
    }

    CExoArrayList<CSWGuiControl*> aControls;
    CSWGuiExtent cExtent = m_lbMusic.m_cItemExtent;
    CSWGuiControl* pProto = m_lbMusic.m_pProtoItem;
    int nNumSongs = m_lMusic.num;
    for (int nSong = 0; nSong < nNumSongs; nSong++)
    {
        CSWGuiButton* pButton = new CSWGuiButton();
        pButton->Initialize(cExtent, (CSWGuiButton*)pProto);
        pButton->m_cText.m_cParams.SetStrRef(m_lMusic[nSong].m_nStrRef);
        int nIndex = (int)&m_lMusic[nSong];
        pButton->m_nIndex = nIndex;
        cExtent.m_nHeight = 36;
        pButton->SetExtent(cExtent);
        pButton->AddEvent(GUIEVENT_ACTIVATE, this,
                          (CSWGuiHandler)&CSWGuiTitleMusic::OnPlayPicked);
        pButton->AddEvent(GUIEVENT_MOUSE_ENTER, this,
                          (CSWGuiHandler)&CSWGuiTitleMusic::OnSongPicked);
        pButton->SetFocusable(FALSE);
        aControls.Add(pButton);
    }
    m_lbMusic.AddControls(aControls, TRUE, FALSE, FALSE);
}
// PC 0x0074CD00 GOG 0x0074CB40
CSWGuiTitleMusic::CSWGuiTitleMusic(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    m_pSelectedSong = NULL;
    StartLoadFromLayout("titlemusic_p");
    InitControl(m_lblTitle, "LBL_MUSIC_TITLE", TRUE);
    InitControl(m_lblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_lblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_lblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnPlay, "BTN_PLAY", TRUE);
    InitControl(m_btnLoop, "BTN_LOOP", TRUE);
    InitControl(m_btnStop, "BTN_STOP", TRUE);
    InitControl(m_btnNext, "BTN_NEXT", TRUE);
    InitControl(m_lbMusic, "LB_MUSIC", TRUE);
    CSWGuiListBox* pList = &m_lbMusic;
    pList->SetSelectOnLeftClick(TRUE);
    InitControl(m_lblTrackName, "LBL_TRACKNAME", TRUE);
    InitControl(m_lblUnlocked, "LBL_UNLOCKED", TRUE);
    InitControl(m_lblTrackNum, "LBL_TRACKNUM", TRUE);
    InitControl(m_sldVolume, "SLI_VOLUME", TRUE);
    StopLoadFromLayout();

    m_btnPlay.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnPlayPicked);
    m_btnPlay.SetFocusable(FALSE);
    m_btnPlay.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnPlay.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;
    m_btnLoop.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnLoopPicked);
    m_btnLoop.SetFocusable(FALSE);
    m_btnLoop.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnLoop.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;
    m_btnStop.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnStopPicked);
    m_btnStop.SetFocusable(FALSE);
    m_btnStop.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnStop.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;
    m_btnNext.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnNextPicked);
    m_btnNext.SetFocusable(FALSE);
    m_btnNext.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnNext.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;
    m_btnBack.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiPanel::OnBButtonPressed);
    m_btnBack.SetFocusable(FALSE);
    m_btnBack.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnBack.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;

    m_nVolume = g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume;
    m_sldVolume.AddEvent(GUIEVENT_MOUSE_ENTER, this,
                         (CSWGuiHandler)&CSWGuiTitleMusic::OnExitSlider);
    m_sldVolume.AddEvent(1, this,
                         (CSWGuiHandler)&CSWGuiOptionsSound::OnExitSlider);
    m_sldVolume.AddEvent(GUIEVENT_LEFT, this,
                         (CSWGuiHandler)&CSWGuiTitleMusic::OnMoveVolumeSlider);
    m_sldVolume.AddEvent(GUIEVENT_RIGHT, this,
                         (CSWGuiHandler)&CSWGuiTitleMusic::OnMoveVolumeSlider);
    m_sldVolume.AddEvent(GUIEVENT_LEFT_ALTERNATE, this,
                         (CSWGuiHandler)&CSWGuiTitleMusic::OnMoveVolumeSlider);
    m_sldVolume.AddEvent(GUIEVENT_RIGHT_ALTERNATE, this,
                         (CSWGuiHandler)&CSWGuiTitleMusic::OnMoveVolumeSlider);
    m_sldVolume.AddEvent(GUIEVENT_ACTIVATE, this,
                         (CSWGuiHandler)&CSWGuiTitleMusic::OnMoveVolumeSlider);
    m_sldVolume.SetCurValue(m_nVolume);
    OnMoveVolumeSlider(&m_sldVolume);

    CExoIni cIni;
    CExoString sValue;
    cIni.ReadIniEntry(sValue, ".\\swkotor2.ini", "Game Options", "UnlockedPlanetSongs");
    int nUnlocked = sValue.AsINT();
    for (int nPlanet = 0; nPlanet < TITLEMUSIC_NUM_PLANETS; nPlanet++)
    {
        m_bPlanetUnlocked[nPlanet] = nUnlocked & (1 << nPlanet);
    }
    m_bPlanetUnlocked[0] = TRUE;

    PopulateSongList();
    m_nNumSongs = m_lbMusic.GetNumItems();
    SetActiveControl(&m_lbMusic, FALSE);
    m_nMusicResType = 8;
    m_bLooping = FALSE;
    m_bPlaying = FALSE;
    m_lblUnlocked.m_cText.m_cParams.SetStrRef(48556);
    m_lblTrackName.m_cText.m_cParams.SetText("");
    m_pStreamingSound = new CExoStreamingSoundSource();
}
// PC 0x0074D4B0 GOG 0x0074D2F0
CSWGuiTitleMusic::~CSWGuiTitleMusic()
{
    if (m_pStreamingSound->IsPlaying())
    {
        m_pStreamingSound->Stop();
    }
    delete m_pStreamingSound;
    m_lMusic.RemoveAll();
    float fVolume = (float)m_nVolume / m_sldVolume.GetMaxValue();
    g_pExoSound->SetMusicVolume(fVolume, FALSE);
    unsigned char nVolume = (unsigned char)m_nVolume;
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume = nVolume;
}
#endif
#ifdef _XBOX
// Xbox 0x0012BDB0
void CSWGuiTitleMusic::StopMusic()
{
    unsigned long nStartTime =
        (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    m_pStreamingSound->FadeAndStop(500);
    unsigned long nTime;
    do
    {
        g_pExoSound->Render();
        nTime = (unsigned long)(g_pExoBase->m_pcExoTimers->GetHighResolutionTimer() / 1000);
    } while (nTime - nStartTime < 500);
}
// Xbox 0x0012BE20
void CSWGuiTitleMusic::OnPanelRemoved()
{
    g_pExoSound->SetMusicVolume((float)m_nSavedVolume * 0.01f, FALSE);
    unsigned char nVolume = (unsigned char)m_nSavedVolume;
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume = nVolume;
}
// Xbox 0x0012BE60
void CSWGuiTitleMusic::OnPlayPicked(CSWGuiControl* pControl)
{
    if (m_lMusic.num >= 1 && pControl->m_bSelected)
    {
        CMusicItemInfo* pInfo = (CMusicItemInfo*)m_pSelectedSong->m_nIndex;
        m_pStreamingSound->SetLooping(m_bLooping);
        if (m_pStreamingSound->IsPlaying())
        {
            StopMusic();
        }
        m_pStreamingSound->Play(pInfo->m_sFileName, m_nMusicResType, FALSE, 1, FALSE);
        m_sCurrentSong = pInfo->m_sFileName;
    }
}
// Xbox 0x0012BEF0
void CSWGuiTitleMusic::OnLoopPicked(CSWGuiControl* pControl)
{
    if (pControl->m_bSelected)
    {
        if (m_bLooping)
        {
            m_pStreamingSound->SetLooping(FALSE);
            m_bLooping = FALSE;
            m_btnLoop.m_cBorder.m_cParams.SetPulsingAlpha(FALSE, 0, 0);
            m_btnLoop.m_cHilite.m_cParams.SetPulsingAlpha(FALSE, 0, 0);
        }
        else
        {
            m_pStreamingSound->SetLooping(TRUE);
            m_bLooping = TRUE;
            m_btnLoop.m_cBorder.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
            m_btnLoop.m_cHilite.m_cParams.SetPulsingAlpha(TRUE, 1, 0);
        }
    }
}
// Xbox 0x0012BF80
void CSWGuiTitleMusic::OnStopPicked(CSWGuiControl* pControl)
{
    if (m_lMusic.num >= 1 && pControl->m_bSelected &&
        m_pStreamingSound->IsPlaying())
    {
        StopMusic();
    }
}
// Xbox 0x0012BFC0
void CSWGuiTitleMusic::SetSongWindow(int nTopSong, int nSelectedSong)
{
    int nShown = m_lMusic.num > NUM_SONG_BUTTONS ? NUM_SONG_BUTTONS : m_lMusic.num;
    m_nTopSong = nTopSong;
    m_nSelectedSong = nSelectedSong;
    int nButton;
    for (nButton = 0; nButton < nShown; nButton++)
    {
        m_abtnSongs[nButton].m_cText.m_cParams.SetStrRef(m_lMusic[nTopSong + nButton].m_nStrRef);
        m_abtnSongs[nButton].m_nIndex = (int)&m_lMusic[nTopSong + nButton];
        m_abtnSongs[nButton].SetVisible(TRUE);
    }
    for (nButton = nShown; nButton < NUM_SONG_BUTTONS; nButton++)
    {
        m_abtnSongs[nButton].SetVisible(FALSE);
    }
    if (nSelectedSong != -1)
    {
        if (m_pSelectedSong != NULL)
        {
            m_pSelectedSong->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
            m_pSelectedSong->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_TEXT);
            m_pSelectedSong->m_cBorder.m_cParams.SetPulsingAlpha(FALSE, 0, 0);
            CSWGuiTextParams* pText = &m_pSelectedSong->m_cText.m_cParams;
            pText->m_bPulsing = 0;
        }
        m_pSelectedSong = &m_abtnSongs[nSelectedSong - nTopSong];
        m_pSelectedSong->m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_HIGHLIGHT;
        m_pSelectedSong->m_cText.m_cParams.SetColor(CGuiInGame::COLOR_NEW_HIGHLIGHT);
        m_pSelectedSong->m_cBorder.m_cParams.SetPulsingAlpha(TRUE, 1, 1);
        CSWGuiTextParams* pText = &m_pSelectedSong->m_cText.m_cParams;
        pText->m_bPulsing = 1;
    }
    m_lblUpArrow.SetVisible(m_nTopSong != 0);
    m_lblDownArrow.SetVisible(m_nTopSong + nShown < m_lMusic.num);
}
// Xbox 0x0012C230
void CSWGuiTitleMusic::SelectPreviousSong()
{
    int nSelected = m_nSelectedSong - 1;
    int nTop = m_nTopSong;
    if (nSelected < 0)
    {
        nSelected = m_lMusic.num - 1;
        nTop = nSelected - (NUM_SONG_BUTTONS - 1) < 0 ? 0 : nSelected - (NUM_SONG_BUTTONS - 1);
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected < nTop)
    {
        nTop = nSelected;
    }
    SetSongWindow(nTop, nSelected);
}
// Xbox 0x0012C290
void CSWGuiTitleMusic::SelectNextSong(BOOL bNoRefresh)
{
    int nSelected = m_nSelectedSong + 1;
    int nTop = m_nTopSong;
    if (nSelected >= m_lMusic.num)
    {
        nSelected = 0;
        nTop = 0;
        g_pExoInput->ClearEventRepeat(m_pManager->m_nLastInputEvent);
    }
    else if (nSelected - nTop > NUM_SONG_BUTTONS - 1)
    {
        nTop = nSelected - (NUM_SONG_BUTTONS - 1);
    }
    if (!bNoRefresh)
    {
        SetSongWindow(nTop, nSelected);
    }
}
// Xbox 0x0012C2F0
void CSWGuiTitleMusic::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_CANCEL:
        case GUIEVENT_ACCEPT:
        case GUIEVENT_CANCEL_ALTERNATE:
            if (m_pStreamingSound->IsPlaying())
            {
                m_pStreamingSound->Stop();
            }
            g_pAppManager->GetClientExoApp()->SetStartMenuMusicOnMovieEnd(TRUE);
            g_pAppManager->GetClientExoApp()->StartMenuMusic(TRUE, 127, 2);
            g_pAppManager->GetClientExoApp()->EnableMainMenuIdleTimer();
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICK);
            m_pManager->PopModalPanel();
            m_pManager->RemovePanel(this);
            break;
        case GUIEVENT_UP:
        case GUIEVENT_UP_ALTERNATE:
            SelectNextSong(FALSE);
            break;
        case GUIEVENT_DOWN:
        case GUIEVENT_DOWN_ALTERNATE:
            SelectPreviousSong();
            break;
        }
    }
    CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// Xbox 0x0012C450
void CSWGuiTitleMusic::OnNextPicked(CSWGuiControl* pControl)
{
    BOOL bNoRefresh = FALSE;
    if (m_lMusic.num >= 1 && pControl->m_bSelected)
    {
        if (!m_sCurrentSong.IsEmpty())
        {
            for (int nSong = 0; nSong < m_lMusic.num; nSong++)
            {
                SelectNextSong(FALSE);
                if (((CMusicItemInfo*)m_pSelectedSong->m_nIndex)->m_sFileName == m_sCurrentSong)
                {
                    break;
                }
            }
            SelectNextSong(bNoRefresh);
        }
        if (m_pStreamingSound->IsPlaying())
        {
            StopMusic();
        }
        CMusicItemInfo* pInfo = (CMusicItemInfo*)m_pSelectedSong->m_nIndex;
        m_pStreamingSound->SetLooping(m_bLooping);
        m_pStreamingSound->Play(pInfo->m_sFileName, m_nMusicResType, FALSE, 1, FALSE);
        m_sCurrentSong = pInfo->m_sFileName;
    }
}
// Xbox 0x0012C580
void CSWGuiTitleMusic::PopulateSongList()
{
    C2DA* pMusic = g_pRules->Get2DArrays()->m_pMusic;
    int nRows = pMusic->GetNumRows();
    CMusicItemInfo cInfo;
    for (int nRow = 0; nRow < nRows; nRow++)
    {
        CExoString sFileName;
        int nStrRef = 0;
        int nPlanet = 0;
        pMusic->GetCExoStringEntry(nRow, "FileName", &sFileName);
        pMusic->GetINTEntry(nRow, "StrrefName", &nStrRef);
        pMusic->GetINTEntry(nRow, "UnlockPlanet", &nPlanet);
        if (nPlanet >= 0 && nPlanet < TITLEMUSIC_NUM_PLANETS && m_bPlanetUnlocked[nPlanet])
        {
            cInfo.m_sFileName = sFileName;
            cInfo.m_nStrRef = nStrRef;
            m_lMusic.Add(cInfo);
        }
    }
}
// Xbox 0x0012C6D0
CSWGuiTitleMusic::CSWGuiTitleMusic(CSWGuiManager* pManager)
    : CSWGuiPanel(pManager)
{
    StartLoadFromLayout("titlemusic_x");
    InitControl(m_lblTitle, "LBL_MUSIC_TITLE", TRUE);
    m_lblTitle.SetVisible(TRUE);
    InitControl(m_btnPlay, "BTN_PLAY", TRUE);
    InitControl(m_btnLoop, "BTN_LOOP", TRUE);
    InitControl(m_btnStop, "BTN_STOP", TRUE);
    InitControl(m_btnNext, "BTN_NEXT", TRUE);
    InitControl(m_lblUpArrow, "LBL_UPARROW", TRUE);
    InitControl(m_lblDownArrow, "LBL_DOWNARROW", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblSelect, "LBL_SELECT", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    m_lblDownArrow.m_cBorder.m_cParams.m_fRotation = 180.0f;
    m_lblUpArrow.SetVisible(FALSE);
    m_lblDownArrow.SetVisible(FALSE);

    m_btnPlay.SetVisible(TRUE);
    m_btnPlay.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnPlayPicked);
    m_btnPlay.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_btnPlay.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnPlay.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;
    m_btnLoop.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnLoopPicked);
    m_btnLoop.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_btnLoop.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnLoop.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;
    m_btnStop.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnStopPicked);
    m_btnStop.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_btnStop.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnStop.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;
    m_btnNext.AddEvent(GUIEVENT_ACTIVATE, this,
                       (CSWGuiHandler)&CSWGuiTitleMusic::OnNextPicked);
    m_btnNext.m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
    m_btnNext.m_nClickSound = CSWGuiControl::GUISOUND_NONE;
    m_btnNext.m_nFocusSound = CSWGuiControl::GUISOUND_NONE;

    m_nSavedVolume = g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume;
    g_pExoSound->SetMusicVolume(1.0f, FALSE);
    g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nMusicVolume = 100;

    for (int nSong = 0; nSong < NUM_SONG_BUTTONS; nSong++)
    {
        InitControl(m_abtnSongs[nSong], CExoString("BTN_SONG") + CExoString(nSong + 1), TRUE);
        m_abtnSongs[nSong].m_cBorder.m_cParams.m_vColor = CGuiInGame::COLOR_NEW_GREEN;
        m_abtnSongs[nSong].SetVisible(TRUE);
    }
    StopLoadFromLayout();

    CExoIni cIni;
    CExoString sValue;
    CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
    int nUnlocked = pOptions->m_nUnlockedSongs;
    for (int nPlanet = 0; nPlanet < TITLEMUSIC_NUM_PLANETS; nPlanet++)
    {
        m_bPlanetUnlocked[nPlanet] = nUnlocked & (1 << nPlanet);
    }
    m_bPlanetUnlocked[0] = TRUE;

    PopulateSongList();
    SetActiveControl(&m_btnPlay, FALSE);
    m_pStreamingSound = new CExoStreamingSoundSource();
    m_pSelectedSong = NULL;
    m_nTopSong = 0;
    m_nSelectedSong = 0;
    if (m_lMusic.num < 1)
    {
        m_nSelectedSong = -1;
    }
    SetSongWindow(0, m_nSelectedSong);
    m_nMusicResType = 11;
    m_bLooping = FALSE;
}
// Xbox 0x0012CF60
CSWGuiTitleMusic::~CSWGuiTitleMusic()
{
    if (m_pStreamingSound->IsPlaying())
    {
        m_pStreamingSound->Stop();
    }
    delete m_pStreamingSound;
    m_lMusic.RemoveAll();
}
#endif
