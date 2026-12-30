///////////////////////////////////////////////////////////////////////////////
//  mgspecials.cpp
//
//  The special weapons and the score on the screen of the mini-game.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "mgspecials.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "../minigame/cminigame.h"

#define MGSPECIALS_NO_WEAPON        -1
#define MGSPECIALS_FADE_TIME        0.1f

#define MGSPECIALS_CYCLE_TIME       0.2f
#define MGSPECIALS_FADE_STEP        0.1f
#define MGSPECIALS_ALPHA_OTHERS     0.4f

// PC 0x00590D80
CMGSpecials::CMGSpecials(CGuiManager* pManager) : CGuiPanel(pManager)
{
    char szLabel[] = "LabelSpecial0";
    StartLoadFromLayout("lti_mgspecials");
    for (int i = 0; i < MGSPECIALS_NUM; i++)
    {
        szLabel[12] = '0' + i;
        InitControl(m_albSpecial[i], szLabel, TRUE);
        m_acExtent[i] = m_albSpecial[i].m_cExtent;
        m_anPositions[i] = i;
        if (i != 0)
        {
            float fAlpha = m_albSpecial[i].m_cBorder.m_cParams.m_fHilightAlpha;
            m_albSpecial[i].m_cEventScheduler.AddEventFade(fAlpha, MGSPECIALS_ALPHA_OTHERS, -MGSPECIALS_FADE_STEP, MGSPECIALS_CYCLE_TIME, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
    }
    InitControl(m_lblName, "LabelName", TRUE);
    CMiniGame* pMiniGame = g_pAppBase->GetCampaign()->m_pMiniGame;
    if (pMiniGame && pMiniGame->m_bFromMenu)
    {
        InitControl(m_lblHighScoreTitle, "LabelHigh", TRUE);
        InitControl(m_lblHighScoreTitleShadow, "LabelHighS", TRUE);
        InitControl(m_lblHighScore, "LabelScoreH", TRUE);
        InitControl(m_lblHighScoreShadow, "LabelScoreHS", TRUE);
        InitControl(m_lblScore, "LabelScore", TRUE);
        InitControl(m_lblScoreShadow, "LabelScoreS", TRUE);
    }
    m_nCurrent = -1;
    m_nNumSpecials = 0;
    m_nHighScore = -1;
    StopLoadFromLayout();
}

// PC 0x00591170
void CMGSpecials::Cycle(int nDirection)
{
    if (m_nNumSpecials <= 1 || m_nCurrent == -1)
        return;
    int nPrevious = m_nCurrent;
    m_nCurrent -= nDirection;
    if (m_nCurrent < 0)
        m_nCurrent = MGSPECIALS_NUM - 1;
    else if (m_nCurrent >= MGSPECIALS_NUM)
        m_nCurrent = 0;
    if (m_anIndices[m_nCurrent] == MGSPECIALS_NO_WEAPON)
    {
        m_nCurrent = nPrevious;
        Cycle(-nDirection);
        return;
    }
    for (int i = 0; i < MGSPECIALS_NUM; i++)
    {
        m_anPositions[i] = (m_anPositions[i] + nDirection) % MGSPECIALS_NUM;
        if (m_anPositions[i] < 0)
            m_anPositions[i] = MGSPECIALS_NUM - 1;
        m_albSpecial[i].m_cEventScheduler.AddEventMove(m_albSpecial[i].m_cExtent, m_acExtent[m_anPositions[i]], MGSPECIALS_CYCLE_TIME, 0.0f, GUI_EVENT_TYPE_APPEND);
        if (m_anPositions[i] == 0)
        {
            m_albSpecial[i].m_cEventScheduler.AddEventFade(m_albSpecial[i].m_cBorder.m_cParams.m_fHilightAlpha, 1.0f, MGSPECIALS_FADE_STEP, MGSPECIALS_CYCLE_TIME, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblName.m_cText.m_cParams.SetStrRef(g_pMiniGame->m_cObjManager.GetWeaponParams()[m_anIndices[i]].m_nNameStrRef);
            CGuiExtent cExtent = m_lblName.m_cExtent;
            int nBorder = m_lblName.m_cBorder.m_cParams.GetBorderDim();
            cExtent.m_nWidth = m_lblName.m_cText.GetIdealWidth(1) + 2 * nBorder;
            m_lblName.SetExtent(cExtent);
        }
        else
        {
            m_albSpecial[i].m_cEventScheduler.AddEventFade(m_albSpecial[i].m_cBorder.m_cParams.m_fHilightAlpha, MGSPECIALS_ALPHA_OTHERS, -MGSPECIALS_FADE_STEP, MGSPECIALS_CYCLE_TIME, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
    }
}

// PC 0x00591330
void CMGSpecials::SetIndices(int* pnIndices)
{
    CExoString sText;
    for (int i = 0; i < MGSPECIALS_NUM; i++)
    {
        m_anIndices[i] = pnIndices[i];
        if (m_anIndices[i] != MGSPECIALS_NO_WEAPON)
        {
            CMGWeaponParams* pWeaponParams = g_pMiniGame->m_cObjManager.GetWeaponParams();
            m_albSpecial[i].m_cBorder.m_cParams.SetFillImage(pWeaponParams[m_anIndices[i]].m_cResRef.GetResRefStr(), FALSE);
            m_nNumSpecials++;
        }
        else
        {
            m_albSpecial[i].AddEventFade(m_albSpecial[i].m_cBorder.m_cParams.m_fHilightAlpha, 0.0f, MGSPECIALS_FADE_TIME, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
    }
    if (m_anIndices[0] != MGSPECIALS_NO_WEAPON)
    {
        m_nCurrent = 0;
        CMGWeaponParams* pWeaponParams = g_pMiniGame->m_cObjManager.GetWeaponParams();
        m_lblName.m_cText.m_cParams.SetStrRef(pWeaponParams[m_anIndices[0]].m_nNameStrRef);
        CGuiExtent cExtent = m_lblName.m_cExtent;
        int nBorder = m_lblName.m_cBorder.m_cParams.GetBorderDim();
        cExtent.m_nWidth = m_lblName.m_cText.GetIdealWidth(1) + 2 * nBorder;
        m_lblName.SetExtent(cExtent);
    }
    if (m_nNumSpecials == 0)
        m_lblName.m_bVisible = FALSE;
}

// PC 0x005914C0
void CMGSpecials::SetScore(int nScore)
{
    CExoString sScore(nScore);
    m_lblScore.m_cText.m_cParams.SetText(sScore);
    m_lblScoreShadow.m_cText.m_cParams.SetText(sScore);
    if (nScore > m_nHighScore)
    {
        m_lblHighScore.m_cText.m_cParams.SetText(sScore);
        m_lblHighScoreShadow.m_cText.m_cParams.SetText(sScore);
    }
}

// PC 0x00591560
void CMGSpecials::SetHighScore(int nScore)
{
    CExoString sScore(nScore);
    m_nHighScore = nScore;
    m_lblHighScore.m_cText.m_cParams.SetText(sScore);
    m_lblHighScoreShadow.m_cText.m_cParams.SetText(sScore);
}
