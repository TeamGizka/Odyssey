#include "cgameobject.h"
#include "gameobjectarray.h"

const unsigned char CGameObject::OBJECT_TYPE_GUI = 1;
const unsigned char CGameObject::OBJECT_TYPE_TILE = 2;
const unsigned char CGameObject::OBJECT_TYPE_MODULE = 3;
const unsigned char CGameObject::OBJECT_TYPE_AREA = 4;
const unsigned char CGameObject::OBJECT_TYPE_CREATURE = 6;
const unsigned char CGameObject::OBJECT_TYPE_ITEM = 7;
const unsigned char CGameObject::OBJECT_TYPE_TRIGGER = 8;
const unsigned char CGameObject::OBJECT_TYPE_PROJECTILE = 9;
const unsigned char CGameObject::OBJECT_TYPE_PLACEABLE = 10;
const unsigned char CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT = 12;
const unsigned char CGameObject::OBJECT_TYPE_WAYPOINT = 13;
const unsigned char CGameObject::OBJECT_TYPE_STORE = 5;
const unsigned char CGameObject::OBJECT_TYPE_SOUND = 15;
const unsigned char CGameObject::OBJECT_TYPE_PARTY = 16;
const unsigned char CGameObject::OBJECT_TYPE_MAPLOCATION = 17;
const unsigned char CGameObject::OBJECT_TYPE_VISUALEFFECT = 18;
const unsigned char CGameObject::OBJECT_TYPE_MAPOBJECT = 19;

const unsigned char GameObjectArray::SUCCESS = 0;
const unsigned char GameObjectArray::BAD_ID = 1;
const unsigned long GameObjectArray::INVALIDOBJID = 0xFFFFFFFF;
