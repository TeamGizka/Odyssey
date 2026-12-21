///////////////////////////////////////////////////////////////////////////////
//  mgspecials.cpp
//
//  The special weapons and the score on the screen of the mini-game.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "mgspecials.h"
#include "../minigame/cminigame.h"

#define MGSPECIALS_NO_WEAPON        -1
#define MGSPECIALS_FADE_TIME        0.1f

// PC 0x00591330
void CMGSpecials::SetIndices(int* pnIndices)
{
    CExoString sText;
    for (int i = 0; i < MGSPECIALS_NUM; i++)
    {
        m_anIndices[i] = pnIndices[i];
        if (m_anIndices[i] != MGSPECIALS_NO_WEAPON)
        {
            m_albSpecial[i].m_cBorder.m_cParams.SetFillImage(CResRef(g_pMiniGame->m_cObjManager.m_pWeaponParams[m_anIndices[i]].m_cResRef.GetResRefStr()), FALSE);
            m_nNumSpecials++;
        }
        else
        {
            m_albSpecial[i].m_cEventScheduler.AddEventFade(m_albSpecial[i].m_cBorder.m_cParams.m_fHilightAlpha, 0.0f, MGSPECIALS_FADE_TIME, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
        }
    }
    if (m_anIndices[0] != MGSPECIALS_NO_WEAPON)
    {
        m_nCurrent = 0;
        m_lblName.m_cText.m_cParams.SetStrRef(g_pMiniGame->m_cObjManager.m_pWeaponParams[m_anIndices[0]].m_nColumn16);
        CGuiExtent cExtent = m_lblName.m_cExtent;
        int nBorder = m_lblName.m_cBorder.m_cParams.GetBorderDim();
        cExtent.m_nWidth = m_lblName.m_cText.GetIdealWidth(1) + 2 * nBorder;
        m_lblName.SetExtent(cExtent);
    }
    if (m_nNumSpecials == 0)
        m_lblName.m_bEnabled = FALSE;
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
