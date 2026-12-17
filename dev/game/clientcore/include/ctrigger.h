#ifndef CTRIGGER_H
#define CTRIGGER_H

#include "cobject.h"

class CResGFF;
struct CResStruct;

class CCTrigger : public CCObject
{
public:
    virtual int LoadFromGFF(CResGFF* a_pGFF, CResStruct* a_pStruct, int a_nFlags);
    virtual int LoadFromTemplate(const CResRef& a_resTemplate, bool a_bLoadInventory, const ECBase::ECString* a_pTag);
    virtual void* GetTriggerData();
    virtual int GetTriggerType() const { return 0; }
    virtual CCTrigger* AsTrap() { return 0; }
    virtual CCTrigger* AsAudioReverb() { return 0; }
    virtual CCTrigger* AsAudioVolume() { return 0; }
    virtual CCTrigger* AsAudioMusicVolume() { return 0; }
    virtual CCTrigger* AsAreaTransition() { return 0; }
    virtual void OnLeaderEnter(bool a_bLeader) {}
    virtual void OnLeaderExit(bool a_bLeader) {}

    unsigned char m_aTriggerState[208];
};

#endif // CTRIGGER_H
