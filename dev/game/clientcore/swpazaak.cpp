#include <stdlib.h>

#include "swpazaak.h"
#include "twodimarray.h"
#include "exoresman.h"
#include "exobase.h"
#include "gameobjectarray.h"

int CPazaakCard::s_pnPazaakCardValues[28] =
{
    1, 2, 3, 4, 5, 6,
    -1, -2, -3, -4, -5, -6,
    1, 2, 3, 4, 5, 6,
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10
};
// PC 0x006E4C00  Xbox 0x0010D2D0
CSWPazaak::CSWPazaak()
{
    m_nWager = 0;
    m_oidOpponent = OBJECT_INVALID;
    m_nDeckIndex = -1;
    m_nAIState = AISTATE_DRAW;
}
// PC 0x006E4C60  Xbox 0x0010D330
CSWPazaak::EAIState CSWPazaak::PlayAITurn(CPazaakPlayer& cSelf,
                                          CPazaakPlayer& cOpponent,
                                          EAIState eState)
{
    int nCard;
    int nOpponentTotal = cOpponent.GetTotal();
    if (nOpponentTotal > 20)
    {
        nOpponentTotal = -1000000;
        cOpponent.m_bStanding = TRUE;
    }
    switch (eState)
    {
    case AISTATE_STAND:
    case AISTATE_END_TURN:
        return AISTATE_DRAW;
    case AISTATE_DRAW:
        if (cSelf.m_bStanding != FALSE)
        {
            return AISTATE_DRAW;
        }
        cSelf.AddGameCard(DrawCard());
        return AISTATE_PLAY_CARD;
    case AISTATE_PLAY_CARD:
    {
        BOOL bOpponentBehind;
        int nSelfTotal = cSelf.GetTotal();
        bOpponentBehind = TRUE;
        if (cOpponent.m_nWins + 1 >= 3)
        {
            bOpponentBehind = FALSE;
        }
        if (cOpponent.m_bStanding != FALSE && nSelfTotal > nOpponentTotal &&
            nSelfTotal <= 20)
        {
            cSelf.m_bStanding = TRUE;
            return AISTATE_STAND;
        }
        int nLowest = FindPotentialSidecardTotal(cSelf, &nCard, 1);
        nCard = -1;
        int nHighest = FindPotentialSidecardTotal(cSelf, &nCard, 0);
        if (nHighest >= 18 && nHighest >= nOpponentTotal &&
            (nHighest >= 20 || ((nHighest >= 19 && nLowest > 11) ||
                                nLowest > 13)) &&
            nCard >= 0)
        {
            cSelf.AddGameCard(cSelf.m_aSideDeck[nCard]);
            CPazaakCard cEmpty;
            cEmpty.m_nType = -1;
            cEmpty.m_bFlipped = FALSE;
            cSelf.m_aSideDeck[nCard] = cEmpty;
            return AISTATE_DECIDE;
        }
        else if (nSelfTotal > 20)
        {
            if (bOpponentBehind && nOpponentTotal >= 18 &&
                nHighest < nOpponentTotal)
            {
                return AISTATE_END_TURN;
            }
            if (nCard >= 0)
            {
                cSelf.AddGameCard(cSelf.m_aSideDeck[nCard]);
                CPazaakCard cEmpty;
                cEmpty.m_nType = -1;
                cEmpty.m_bFlipped = FALSE;
                cSelf.m_aSideDeck[nCard] = cEmpty;
                return AISTATE_DECIDE;
            }
        }
    }
    case AISTATE_DECIDE:
    {
        int nSelfTotal = cSelf.GetTotal();
        if (nSelfTotal > 20)
        {
            nSelfTotal = -1000000;
        }
        if (cOpponent.m_bStanding != FALSE && nSelfTotal < nOpponentTotal)
        {
            return AISTATE_END_TURN;
        }
        if (nSelfTotal >= 18)
        {
            cSelf.m_bStanding = TRUE;
            return AISTATE_STAND;
        }
        if (FindPotentialSidecardTotal(cSelf, &nCard, 1) >= 16)
        {
            cSelf.m_bStanding = TRUE;
            return AISTATE_STAND;
        }
        return AISTATE_END_TURN;
    }
    default:
        return AISTATE_END_TURN;
    }
}
// PC 0x006E4360  Xbox 0x0010CB30
int CPazaakPlayer::GetTotal()
{
    int nTotal = 0;

    for (int i = 0; i < 9; i++)
    {
        if (m_aBoard[i].m_nType == -1)
        {
            break;
        }
        nTotal += m_aBoard[i].GetCardValue();
    }
    return nTotal;
}
// PC 0x006E4580  Xbox 0x0010CC00
void CPazaakPlayer::ChooseSidedeck(CPazaakCard* pCards)
{
    int nCount = 10;
    CPazaakCard* pSlot = m_aSideDeck;
    CPazaakCard* pLast = &pCards[9];

    for (int i = 4; i != 0; i--)
    {
        int nChoice = rand() % nCount;
        *pSlot = pCards[nChoice];
        pCards[nChoice] = *pLast;
        CPazaakCard cEmpty;
        cEmpty.m_nType = -1;
        *pLast = cEmpty;
        pLast--;
        pSlot++;
        nCount--;
    }
}
// PC 0x006E45F0  Xbox 0x0010CC70
int CPazaakPlayer::AddGameCard(CPazaakCard cCard)
{
    int nSlot;

    for (nSlot = 0; nSlot < 9; nSlot++)
    {
        if (m_aBoard[nSlot].m_nType == -1)
        {
            m_aBoard[nSlot] = cCard;
            break;
        }
    }
    if (nSlot >= 8 || (nSlot = GetTotal()) == 20)
    {
        m_bStanding = TRUE;
    }
    return nSlot;
}
// PC 0x006E4640  Xbox 0x0010CCC0
void CSWPazaak::ClearGameBoard()
{
    for (int i = 0; i < 9; i++)
    {
        CPazaakCard cPlayerCard;
        cPlayerCard.m_nType = -1;
        cPlayerCard.m_bFlipped = FALSE;
        m_cPlayer.m_aBoard[i] = cPlayerCard;
        CPazaakCard cOpponentCard;
        cOpponentCard.m_nType = -1;
        cOpponentCard.m_bFlipped = FALSE;
        m_cOpponent.m_aBoard[i] = cOpponentCard;
    }
    m_cPlayer.m_bStanding = FALSE;
    m_cOpponent.m_bStanding = FALSE;
}
// PC 0x006E4730  Xbox 0x0010CDB0
void CSWPazaak::ShuffleDeck()
{
    CPazaakCard aCards[40];
    int i;

    for (i = 0; i < 40; i++)
    {
        CPazaakCard cCard;
        cCard.m_nType = (i % 10) + 18;
        aCards[i] = cCard;
    }
    int nCount = 40;
    for (i = 0; i < 40; i++)
    {
        int nChoice = rand() % nCount;
        m_aDeck[i] = aCards[nChoice];
        aCards[nChoice] = aCards[nCount - 1];
        CPazaakCard cEmpty;
        cEmpty.m_nType = -1;
        cEmpty.m_bFlipped = FALSE;
        aCards[nCount - 1] = cEmpty;
        nCount--;
    }
    m_nDeckIndex = 39;
}
// PC 0x006E4800  Xbox 0x0010CE80
CPazaakCard CSWPazaak::DrawCard()
{
    if (m_nDeckIndex < 0)
    {
        ShuffleDeck();
    }
    return m_aDeck[m_nDeckIndex--];
}
// PC 0x006E4840  Xbox 0x0010CEC0
BOOL CSWPazaak::CanUsePlayerSidedeckCard(int nIndex)
{
    return m_cPlayer.m_aSideDeck[nIndex].m_nType >= 0;
}
// PC 0x006E4860  Xbox 0x0010CEE0
BOOL CSWPazaak::UsePlayerSidedeckCard(int nIndex)
{
    if (m_cPlayer.m_aSideDeck[nIndex].m_nType < 0)
    {
        return FALSE;
    }
    m_cPlayer.AddGameCard(m_cPlayer.m_aSideDeck[nIndex]);
    CPazaakCard cEmpty;
    cEmpty.m_nType = -1;
    cEmpty.m_bFlipped = FALSE;
    m_cPlayer.m_aSideDeck[nIndex] = cEmpty;
    return TRUE;
}
// PC 0x006E48A0  Xbox 0x0010CF20
int CSWPazaak::DetermineWinner()
{
    int nPlayerTotal = m_cPlayer.GetTotal();
    int nOpponentTotal = m_cOpponent.GetTotal();
    int nWinner = 1;

    if (nPlayerTotal > 20 || nOpponentTotal > 20)
    {
        m_cPlayer.m_bStanding = TRUE;
        m_cOpponent.m_bStanding = TRUE;
    }
    if (!(m_cPlayer.m_bStanding == FALSE || m_cOpponent.m_bStanding == FALSE))
    {
        if (nPlayerTotal > 20)
        {
            nPlayerTotal = -1000000;
        }
        if (nOpponentTotal > 20)
        {
            nOpponentTotal = -1000000;
        }
        if (nPlayerTotal <= nOpponentTotal)
        {
            return (nPlayerTotal >= nOpponentTotal) + 2;
        }
        return nWinner;
    }
    return 0;
}
// PC 0x006E4910  Xbox 0x0010CF90
int CSWPazaak::FindPotentialSidecardTotal(CPazaakPlayer& cPlayer, int* pnCard,
                                          BOOL bLowest)
{
    int nTotal = cPlayer.GetTotal();
    int nBest = nTotal;
    if (nBest > 20)
    {
        nBest = -1000000;
    }
    int nBestCard = -1;
    int nBestFlipped = 0;
    BOOL bBestFlippable = FALSE;

    for (int nCard = 0; nCard < 4; nCard++)
    {
        int nType = cPlayer.m_aSideDeck[nCard].m_nType;
        for (int nTry = 2; nTry != 0; nTry--)
        {
            BOOL bFlipped = FALSE;
            if (nType >= 12 && nType < 18)
            {
                bFlipped = (nTry == 2);
                cPlayer.m_aSideDeck[nCard].m_bFlipped = bFlipped;
            }
            else
            {
                nTry = 1;
            }
            int nNew = nTotal + cPlayer.m_aSideDeck[nCard].GetCardValue();
            if (nNew > 20)
            {
                nNew = -1000000;
            }
            if ((bLowest == FALSE && nNew > nBest) ||
                (bLowest != FALSE && nNew < nBest && nNew > -1000000) ||
                (nNew == nBest && bBestFlippable != FALSE))
            {
                nBest = nNew;
                nBestCard = nCard;
                nBestFlipped = bFlipped;
                bBestFlippable = (nType >= 12 && nType < 18);
            }
        }
    }
    if (nBestCard >= 0)
    {
        *pnCard = nBestCard;
        cPlayer.m_aSideDeck[nBestCard].m_bFlipped = nBestFlipped;
    }
    return nBest;
}
// PC 0x006E4A40  Xbox 0x0010D0C0
void CSWPazaak::LoadInitialSideDeck(int nSideDeck, CPazaakCard* pCards)
{
    C2DA c2DA("PazaakDecks", 0);
    int nCard = 0;

    if (c2DA.Load2DArray() == 0)
    {
        return;
    }

    CExoString sEntry;

    if (nSideDeck < 0)
    {
        int nNumRows = c2DA.m_nNumRows;
        nSideDeck = rand() % nNumRows;
    }
    do
    {
        c2DA.GetCExoStringEntry(nSideDeck, nCard, &sEntry);
        int nType = sEntry[1] - '1';
        switch (sEntry[0])
        {
        case '*':
            nType += CPazaakCard::CARD_TYPE_FLIPPABLE_BASE;
            break;
        case '-':
            nType += CPazaakCard::CARD_TYPE_NEGATIVE_BASE;
            break;
        }
        CPazaakCard cCard;
        cCard.m_nType = nType;
        cCard.m_bFlipped = FALSE;
        *pCards = cCard;
        nCard++;
        pCards++;
    }
    while (nCard < 10);
    c2DA.Unload2DArray();
}
// PC 0x006E4B50  Xbox 0x0010D200
CPazaakPlayer::CPazaakPlayer()
{
    m_bStanding = FALSE;
    m_nWins = 0;
    for (int i = 0; i < 4; i++)
    {
        CPazaakCard cEmpty;
        cEmpty.m_nType = -1;
        cEmpty.m_bFlipped = FALSE;
        m_aSideDeck[i] = cEmpty;
    }
    for (int j = 0; j < 9; j++)
    {
        CPazaakCard cEmpty;
        cEmpty.m_nType = -1;
        cEmpty.m_bFlipped = FALSE;
        m_aBoard[j] = cEmpty;
    }
}
