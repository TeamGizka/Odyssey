#include "exobase.h"
#include "netlayer.h"

static unsigned long s_nUDPReceivePort = CNetLayer::DEFAULT_SERVER_PORT;
static unsigned long s_nSessionMaxPlayers = 16;

unsigned long CNetLayer::GetUDPRecievePort()
{
    return s_nUDPReceivePort;
}

BOOL CNetLayer::StartProtocol(unsigned long nProtocol, unsigned long nAdapter,
                              unsigned long nPort, BOOL bServer)
{
    if (nPort == 0)
    {
        return FALSE;
    }

    s_nUDPReceivePort = nPort;
    return TRUE;
}

int CNetLayer::EndProtocol(unsigned long nProtocol)
{
    s_nUDPReceivePort = 0;
    return 1;
}

void CNetLayer::SetPlayerPassword(CExoString sPassword)
{
    m_sPlayerPassword = sPassword;
}

void CNetLayer::SetGameMasterPassword(CExoString sPassword)
{
    m_sGameMasterPassword = sPassword;
}

void CNetLayer::SetServerAdminPassword(CExoString sPassword)
{
    m_sServerAdminPassword = sPassword;
}

void CNetLayer::SetSessionMaxPlayers(unsigned long nMaxPlayers)
{
    s_nSessionMaxPlayers = nMaxPlayers;
}

unsigned long CNetLayer::GetSessionMaxPlayers()
{
    return s_nSessionMaxPlayers;
}

void CNetLayer::SetSessionName(CExoString sSessionName)
{
    m_sServerName = sSessionName;
}

CExoString CNetLayer::GetSessionName()
{
    return m_sServerName;
}

BOOL CNetLayer::DisconnectPlayer(unsigned long nPlayerId, unsigned long nStrRef,
                                 BOOL bSendMessage)
{
    if (m_cPlayerInfo.m_nPlayerId != (int)nPlayerId || m_pExoApp == NULL)
    {
        return FALSE;
    }

    m_pExoApp->PlayerListChange(nPlayerId, FALSE, FALSE);
    m_cPlayerInfo.m_sPlayerName = "";
    return TRUE;
}

CExoString CNetLayer::GetPlayerAddress(unsigned long nPlayerId)
{
    return CExoString("127.0.0.1");
}
