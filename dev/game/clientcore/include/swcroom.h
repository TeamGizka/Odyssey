#ifndef __SWCROOM_H__
#define __SWCROOM_H__

class CAurScene;
class CAurRoom;
class CAurObject;
#include "swroom.h"

class CSWCRoom : public CSWRoom
{
public:
    CSWCRoom();
    ~CSWCRoom();
    CAurObject* SpawnRoom(CAurScene* pScene);
    CAurRoom* GetAurRoom();
    void PlayAnimation(unsigned short nAnimation);

    CAurRoom* m_pAuroraRoom;
    CAurObject* m_pRoomGob;
    int m_nRoomIndex;
};

#endif
