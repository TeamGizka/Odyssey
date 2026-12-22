#include "nwcmappin.h"
#include "nwsobject.h"
#include "nwcanimbase.h"
// PC 0x006EBFA0 GOG 0x006EBC60 Xbox 0x000BEB50
CSWCMapPin::CSWCMapPin()
    : CSWCObject(CGameObject::OBJECT_TYPE_WAYPOINT)
{
    m_nCurrentAnimation = CREATURE_ANIMATION_PAUSE_READY;
    m_bEnabled = FALSE;
    m_nType = 0;
}
// PC 0x006EC010 GOG 0x006EBCD0
CSWCMapPin::~CSWCMapPin()
{
}
