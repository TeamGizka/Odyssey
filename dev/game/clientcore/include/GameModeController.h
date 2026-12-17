#ifndef GAMEMODECONTROLLER_H
#define GAMEMODECONTROLLER_H

#include "../include/Message.h"
#include "../SmartData/SmartObject.h"

class GameMode : public SmartData::SmartObject
{
};

class GameModeController : public Messages::MessageReceiver
{
public:
    static void PushMode(int nMode, int nFlags, void* pData);
    int GetCurrentModeIndex() const;
    bool IsInCombat() const;

    unsigned char m_aControllerState[80];
    GameMode**    m_pModes;
    unsigned char m_aModeState[4];
    void*         m_pCamera;
    unsigned char m_aControllerTail[116];
};

class CConversationManager
{
public:
    static void* CreateConversation(unsigned int nOwner, unsigned int nTarget, const ECBase::ECString& sConversation, int nFlags);
};

#endif // GAMEMODECONTROLLER_H
