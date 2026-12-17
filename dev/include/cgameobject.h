#ifndef CGAMEOBJECT_H
#define CGAMEOBJECT_H

#include "../SmartData/Attribute.h"

class CCArea;
class CCCreature;
class CCItem;
class CCModule;
class CCObject;
class CCPlaceable;
class CCTrigger;
class CCWaypoint;
class CCStore;
class CCSound;
class CCAreaOfEffectObject;
class CCProjectile;
class CCParty;
class CCEncounter;
class CCMapNote;
class CCStage;
class CCPlayer;
class MutableGFFStructInstance;
class GFFStructDefinitionReader;
class SEffectsHolder;
class CResGFF;
struct CResStruct;

class CGameObject
{
public:
    CGameObject(unsigned int nId, unsigned char nObjectType);
    virtual ~CGameObject();
    virtual void SetId(unsigned int nId);
    virtual CCArea* AsArea() { return 0; }
    virtual CCItem* AsItem() { return 0; }
    virtual CCCreature* AsCreature() { return 0; }
    virtual CCPlaceable* AsPlaceable() { return 0; }
    virtual CCObject* AsObject() { return 0; }
    virtual CCModule* AsModule() { return 0; }
    virtual CCTrigger* AsTrigger() { return 0; }
    virtual CCWaypoint* AsWaypoint() { return 0; }
    virtual CCStore* AsStore() { return 0; }
    virtual CCSound* AsSound() { return 0; }
    virtual CCAreaOfEffectObject* AsAreaOfEffectObject() { return 0; }
    virtual CCProjectile* AsProjectile() { return 0; }
    virtual CCPlayer* AsPlayer() { return 0; }
    virtual SEffectsHolder* AsEffectsHolder() { return 0; }
    virtual CCParty* AsParty() { return 0; }
    virtual CCEncounter* AsEncounter() { return 0; }
    virtual CCMapNote* AsMapNote() { return 0; }
    virtual CCStage* AsStage() { return 0; }
    virtual void* AsDialog() { return 0; }
    virtual void SaveDataToGFF(MutableGFFStructInstance& gff);
    virtual bool ReadDataFromGFF(MutableGFFStructInstance& gff, int nVersion);
    virtual bool ReadDataFromGFF(CResGFF* pGFF, CResStruct* pStruct, int nFlags);
    virtual void GetDebugString(ECBase::ECString& sDebug);
    virtual void OnChanged() {}
    virtual void OnDestroyed() {}
    virtual void OnLoaded() {}
    virtual void OnGameModeChanged(int nGameMode) {}

    unsigned int GetId() const { return m_idSelf.Get(); }

public:
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> m_idSelf;
    unsigned char m_nObjectType;
};

#endif // CGAMEOBJECT_H
