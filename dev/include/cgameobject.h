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
class CCWayPoint;
class CCVisualEffect;
class CCAreaOfEffectObject;
class CCProjectile;
class CCSoundObject;
class CCSoundObjectPannable;
class CCTile;
class ItemPossessor;
class MapObject;
class MapLocation;
class Store;
class MutableGFFStructInstance;
class GFFStructDefinitionReader;
class GFFStructDefinitionEntry;
class MutableGFF;
class SEffectsHolder;
class CResGFF;
struct CResStruct;

#define INVALID_OBJECT_ID 0xFFFFFFFF

class CGameObject
{
public:
    static const unsigned char OBJECT_TYPE_GUI;
    static const unsigned char OBJECT_TYPE_TILE;
    static const unsigned char OBJECT_TYPE_MODULE;
    static const unsigned char OBJECT_TYPE_AREA;
    static const unsigned char OBJECT_TYPE_CREATURE;
    static const unsigned char OBJECT_TYPE_ITEM;
    static const unsigned char OBJECT_TYPE_TRIGGER;
    static const unsigned char OBJECT_TYPE_PROJECTILE;
    static const unsigned char OBJECT_TYPE_PLACEABLE;
    static const unsigned char OBJECT_TYPE_AREAOFEFFECTOBJECT;
    static const unsigned char OBJECT_TYPE_WAYPOINT;
    static const unsigned char OBJECT_TYPE_STORE;
    static const unsigned char OBJECT_TYPE_SOUND;
    static const unsigned char OBJECT_TYPE_PARTY;
    static const unsigned char OBJECT_TYPE_MAPLOCATION;
    static const unsigned char OBJECT_TYPE_VISUALEFFECT;
    static const unsigned char OBJECT_TYPE_MAPOBJECT;

    CGameObject(unsigned char nObjectType, unsigned int nId);
    virtual ~CGameObject();
    virtual void SetId(unsigned int nId) {}
    virtual CCArea* AsArea() { return 0; }
    virtual CCAreaOfEffectObject* AsAreaOfEffectObject() { return 0; }
    virtual CCCreature* AsCreature() { return 0; }
    virtual CCItem* AsItem() { return 0; }
    virtual CCObject* AsObject() { return 0; }
    virtual CCModule* AsModule() { return 0; }
    virtual CCProjectile* AsProjectile() { return 0; }
    virtual CCPlaceable* AsPlaceable() { return 0; }
    virtual CCTrigger* AsTrigger() { return 0; }
    virtual CCVisualEffect* AsVisualEffect() { return 0; }
    virtual CCWayPoint* AsWayPoint() { return 0; }
    virtual ItemPossessor* AsItemPossessor() { return 0; }
    virtual CCTile* AsTile() { return 0; }
    virtual SEffectsHolder* AsEffectsHolder() { return 0; }
    virtual CCSoundObject* AsSoundObject() { return 0; }
    virtual CCSoundObjectPannable* AsSoundObjectPannable() { return 0; }
    virtual MapObject* AsMapObject() { return 0; }
    virtual MapLocation* AsMapLocation() { return 0; }
    virtual Store* AsStore() { return 0; }
    virtual void SaveDataToGFF(MutableGFFStructInstance& gff);
    static void DeclareGFFFields(GFFStructDefinitionEntry& a_Definition, MutableGFF& a_GFF);
    virtual bool ReadDataFromGFF(MutableGFFStructInstance& gff, int nVersion) { return true; }
    virtual bool ReadDataFromGFF(CResGFF* pGFF, CResStruct* pStruct, int nFlags);
    virtual void GetDebugString(ECBase::ECString& sDebug);
    virtual void OnChanged() {}
    virtual void OnDestroyed() {}
    virtual void OnLoaded() {}
    virtual void SetDebugName(const wchar_t* sName) {}

    unsigned int GetId() const { return m_idSelf.GetValue(); }

public:
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification> m_idSelf;
    unsigned char m_nObjectType;
};

#endif // CGAMEOBJECT_H
