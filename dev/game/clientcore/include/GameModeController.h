#ifndef GAMEMODECONTROLLER_H
#define GAMEMODECONTROLLER_H

class GameModeController
{
public:
    static void PushMode(int nMode, int nFlags, void* pData);
};

class CConversationManager
{
public:
    static void* CreateConversation(unsigned int nOwner, unsigned int nTarget, const ECBase::ECString& sConversation, int nFlags);
};

#endif // GAMEMODECONTROLLER_H
