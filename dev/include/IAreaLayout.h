#ifndef IAREALAYOUT_H
#define IAREALAYOUT_H

#include "../Shared/Math/Vector.h"

class CCRoom;

enum
{
    AREA_LAYOUT_CHUNKED = 1,
    AREA_LAYOUT_ROOMS = 2
};
class MutableGFFStructInstance;

class IAreaLayout
{
public:
    virtual ~IAreaLayout();
    virtual int GetRoomCount() const;
    virtual CCRoom* GetRoomAtPosition(void* a_pScene, const Math::Vector3f& a_vPosition);
    virtual CCRoom* GetRoom(unsigned int a_nIndex) const;
    virtual CCRoom* GetRoomById(int a_nRoomId) const;
    virtual CCRoom* GetCurrentRoom() const { return 0; }
    virtual bool LoadARL(MutableGFFStructInstance& a_GFF);
    virtual void Unload();

    unsigned char m_aLayoutData[120];
    int           m_nLayoutType;
};

#endif // IAREALAYOUT_H
