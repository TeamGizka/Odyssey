#ifndef DRAGONAGEGUISYSTEM_H
#define DRAGONAGEGUISYSTEM_H

#include "../SmartData/SmartObject.h"

namespace GUI
{

class DragonAgeGUISystem : public SmartData::SmartObject
{
public:
    void SetSelectedChar(unsigned int a_nId);
    void UpdateMinimap(int a_nUpdate, ECBase::ECDynArray<unsigned int>& a_aIds, float a_fDeltaTime);

    unsigned char m_aGUIState[240];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrMinimapOpen;
    // +0x158..+0x278: the SmartData fields SelectedChar, TooltipText, Dragging, DragData, GuiHighlights,
    // ShowRawFormattingTags, AbilityScene, QuickbarXMax, ShowBookBack and the state between them;
    // written with the constructor (0x00613B40)
    unsigned char m_aGUIStateTail[288];
};

}

#endif // DRAGONAGEGUISYSTEM_H
