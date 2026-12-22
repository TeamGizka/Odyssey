#ifndef DRAGONAGEGUISYSTEM_H
#define DRAGONAGEGUISYSTEM_H

#include "../SmartData/SmartObject.h"
#include "../include/Message.h"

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

class AttachRuneToItemMessage : public Messages::GameMessage
{
public:
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual void ReadDataFromStream(Messages::DataStream& a_Stream);
    virtual const ECBase::ECString& GetName() const;

    unsigned int m_nRuneId;
    int          m_nSlot;
};

class ShowCraftingGUIMessage : public Messages::GameMessage
{
public:
    ShowCraftingGUIMessage(int nCraftingType) : m_nCraftingType(nCraftingType) {}
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual void ReadDataFromStream(Messages::DataStream& a_Stream);
    virtual const ECBase::ECString& GetName() const;

    int m_nCraftingType;
};

class DetachRuneFromItemMessage : public Messages::GameMessage
{
public:
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual void ReadDataFromStream(Messages::DataStream& a_Stream);
    virtual const ECBase::ECString& GetName() const;

    int m_nSlot;
};

#endif // DRAGONAGEGUISYSTEM_H
