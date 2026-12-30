#ifndef GAMEMODECONTROLLER_H
#define GAMEMODECONTROLLER_H

#include "../include/Message.h"
#include "../SmartData/SmartObject.h"

class GameMode : public SmartData::SmartObject
{
public:
    unsigned char m_aModeState[4];
    int           m_nMode;
};

class GameModeDialog : public GameMode
{
public:
    bool IsParticipant(unsigned int a_oidObject);
};

class GameModeController : public Messages::MessageReceiver
{
public:
    static void PushMode(int nMode, int nFlags, void* pData);
    int GetCurrentModeIndex() const;
    bool IsInCombat() const;
    GameMode* GetMode(int a_nMode) const { return m_pModes[a_nMode]; }

    unsigned char m_aControllerState[80];
    GameMode**    m_pModes;
    unsigned char m_aModeState[4];
    void*         m_pCamera;
    unsigned char m_aControllerTail[16];
    GameMode*     m_pCurrentMode;
    unsigned char m_aControllerEnd[96];
};

class CConversationManager
{
public:
    static void* CreateConversation(unsigned int nOwner, unsigned int nTarget, const ECBase::ECString& sConversation, int nFlags);
};

#endif // GAMEMODECONTROLLER_H
