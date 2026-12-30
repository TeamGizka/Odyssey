#ifndef CPARTY_H
#define CPARTY_H

#include <map>
#include <set>
#include <hash_map>

#include "cgameobject.h"
#include "Inventory.h"
#include "Message.h"
#include "../Shared/Messages/DataStream.h"
#include "ObjectIDLookupPolicies.h"
#include "../SmartData/SmartObject.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/ECHashMap.h"
#include "../Shared/BaseClasses/ECMap.h"
#include "../Shared/TlkString.h"
#include "../Shared/Math/Vector.h"

class CCCreature;
class CCItem;
class CCArea;
class CCParty;
class MutableGFFStructInstance;
class CResGFF;
struct CResStruct;

typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolAttribute;
typedef SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> IntAttribute;
typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> UIntAttribute;
typedef SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> FloatAttribute;
typedef SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectIDAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> ObjectIDArrayAttribute;
typedef SmartData::Attribute<ECBase::ECDynArray<BoolAttribute>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> BoolArrayAttribute;

class HideAlertMessage : public Messages::Message
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::Message::GetStaticType());
        return &s_Type;
    }
    HideAlertMessage(int a_nAlert = 0) : m_nAlert(a_nAlert) {}
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual void ReadDataFromStream(Messages::DataStream& a_Stream) { a_Stream.ReadInt(m_nAlert); }
    virtual const ECBase::ECString& GetName() const;

    int m_nAlert;
};

class HideUberAlertMessage : public Messages::Message
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::Message::GetStaticType());
        return &s_Type;
    }
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;
};

class FocusCameraOnObject : public Messages::GameMessage
{
public:
    FocusCameraOnObject(unsigned int a_nObjectId) : m_nObjectId(a_nObjectId) {}
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;

    unsigned int m_nObjectId;
};

class SelectCharacterMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    unsigned int m_nId;
};

class SelectNextCharacterMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
};

class SelectPreviousCharacterMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
};


class SelectPartyMemberIndexMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
    unsigned short m_nIndex;
    bool m_bAddToSelection;
};

class ToggleFullPartySelectMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
};

class ToggleHoldPartyMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
};

class ToggleRunWalkMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
};

class ApplyPartyPickerChangesMessage : public Messages::GameMessage
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::GameMessage::GetStaticType());
        return &s_Type;
    }
};


class PartyMemberApproval : public SmartData::SmartObject
{
public:
    PartyMemberApproval();
    virtual ~PartyMemberApproval();

    ObjectIDAttribute m_attrObjectID;
    IntAttribute m_attrApproval;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrDesc;
};

class PartyPickerEntry : public SmartData::SmartObject
{
public:
    PartyPickerEntry();
    virtual ~PartyPickerEntry();

    UIntAttribute m_attrObjectID;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrTag;
    IntAttribute m_attrState;
    SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrName;
    SmartData::Attribute<CCCreature*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCreature;
};

class Alert : public SmartData::SmartObject
{
public:
    Alert();
    virtual ~Alert();

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>     m_attrType;
    SmartData::Attribute<unsigned int, ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>          m_attrObjectID;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrPortrait;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrQuestResRef;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrQuestName;
    BoolAttribute                                                                                                                  m_attrQuestCompleted;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCustomText;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrCustomIcon;
    BoolAttribute                                                                                                                  m_attrNew;
    IntAttribute                                                                                                                   m_attrIntegerArg;
    BoolAttribute                                                                                                                  m_attrWasUber;
};

class Notifications : public SmartData::SmartObject
{
public:
    Notifications();
    virtual ~Notifications();
    void Update(float a_fDeltaTime);
    void OnItemAcquired(CCItem* a_pItem);
    void SetMemberAlert(unsigned int a_nId, bool a_bAlert);

    ECBase::ECDynArray<unsigned int> m_aPendingAlerts;
    SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrAlerts;
    SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrUberAlerts;
    unsigned char m_aNotificationState[68];
};

class ObjectIDSet
{
public:
    struct Position
    {
        Position() : m_bValid(false) {}

        std::set<unsigned int>::const_iterator m_it;
        bool m_bValid;
    };

    ObjectIDSet(int a_nOwner = 0);
    ~ObjectIDSet();
    void Clear();
    const unsigned int& GetFirst(Position& a_Position) const;
    const unsigned int& GetNext(Position& a_Position) const;

    std::set<unsigned int> m_setObjects;
    int* m_pOwner;
};

struct PartyMemberStats
{
    PartyMemberStats(unsigned int a_nId);

    unsigned int m_nCreatureId;
    float m_fTotals[7];
    unsigned char m_aReserved[8];
};

struct StoredItemInfo
{
    unsigned int m_nOwnerId;
    int m_nSlot;
    int m_nSlotSet;
};

struct FollowerInfo
{
    FollowerInfo()
        : m_nState(0)
        , m_nSubState(0)
        , m_bLocked(false)
        , m_bFollowPartyLeader(true)
    {
    }

    unsigned int m_nState;
    int m_nSubState;
    bool m_bLocked;
    bool m_bFollowPartyLeader;
};

struct SurvivalFlags
{
    unsigned char m_bHostility : 1;
    unsigned char m_bRace : 1;
    unsigned char m_bSubtype : 1;
    unsigned char m_bLevel : 1;
    unsigned char m_bStealth : 1;
    unsigned char m_bSenseDarkspawn : 1;
};

const int BODY_TYPE_QUADRUPED = 2;

const int PROPERTY_SIMPLE_EXPERIENCE = 19;
const int APPROVAL_MIN = -100;
const int APPROVAL_MAX = 100;
const int RANGE_SURVIVAL = 16;
const int EVENT_TYPE_TRAINING_FOLLOWER_SELECTED = 1060;
const int GUI_EVENT_CLICK = 43;
const int PARTY_PICKER_STATE_IN_PARTY = 1;
const int MINIMAP_UPDATE_TRACKED = 42;
const int MOVE_EXCLUDED_EFFECT_FLAGS = 129;
const int MOVE_FOLLOWER_DELAY = 300;
const int PARTY_PICKER_STATE_HERO = 7;
const int PARTY_PICKER_GUI_STATUS_DEFAULT = 2;
const int PARTY_PICKER_COLUMN_TAG = 2;

const int PARTY_PICKER_STATE_AVAILABLE = 2;

enum
{
    GFF_FIELD_PARTY_MEMBER_LIST = 16204,
    GFF_FIELD_PARTY_PLAYER = 16270,
    GFF_FIELD_PARTY_PICKER_GUI_STATUS = 16274,
    GFF_FIELD_PARTY_APPROVAL_LIST = 16275,
    GFF_FIELD_PARTY_APPROVAL_OBJECT_ID = 16276,
    GFF_FIELD_PARTY_APPROVAL = 16277,
    GFF_FIELD_PARTY_LEADER = 16278,
    GFF_FIELD_PARTY_STORED_ITEM_ID = 16284,
    GFF_FIELD_PARTY_STORED_ITEM_OWNER = 16285,
    GFF_FIELD_PARTY_STORED_ITEM_SLOT = 16286,
    GFF_FIELD_PARTY_STORED_ITEM_SLOT_SET = 16287,
    GFF_FIELD_PARTY_STORED_ITEM_LIST = 16288,
    GFF_FIELD_PARTY_NEW_ITEM_ID = 16289,
    GFF_FIELD_PARTY_NEW_ITEM_LIST = 16290,
    GFF_FIELD_PARTY_AUTO_LEVEL_DEFAULT = 16291,
    GFF_FIELD_PARTY_QUICKBAR_LOCKED = 16292,
    GFF_FIELD_PARTY_HOLD_POSITIONS = 16293,
    GFF_FIELD_PARTY_FIRST_UPDATE = 16294,
    GFF_FIELD_PARTY_APPROVAL_DESC = 16297,
    GFF_FIELD_PARTY_BACKPACK_OWNER = 16299,
    GFF_FIELD_PARTY_QUICKBAR_EXPAND_VALUE = 16310,
    GFF_FIELD_PARTY_CAMP_MEMBER_LIST = 16503
};

const unsigned int GFF_STRUCT_PARTY = 0x59545250;
const unsigned int GFF_STRUCT_PARTY_APPROVAL = 0x56525041;
const unsigned int GFF_STRUCT_PARTY_STORED_ITEM = 0x54495450;
const unsigned int GFF_STRUCT_PARTY_NEW_ITEM = 0x494E5450;

class PartyGameData
{
public:
    PartyGameData();
    void LoadFromGFF(MutableGFFStructInstance& a_GFF);
    void SaveToGFF(MutableGFFStructInstance& a_GFF);
    static unsigned int DeclareGFFStruct(MutableGFF& a_GFF);
};

class CCPartyFollowing
{
public:
    static void ComputeFormationPosition(unsigned int a_nLeader, const Math::Vector3f& a_vTarget, const Math::Vector3f& a_vFacing, int a_nIndex, CCCreature* a_pFollower, CCArea* a_pArea, Math::Vector3f& a_vPosition, int a_nFlags);
};

class PartyFormation
{
public:
    PartyFormation();
    void Update(CCParty* a_pParty);
    Math::Vector3f GetFollowerPosition(CCCreature* a_pLeader, CCCreature* a_pFollower, int a_nFollowerIndex, int a_nFlags);

    float m_aFormationData[11];
};

class CCParty : public CGameObject, public SmartData::SmartObject, public ItemPossessor
{
public:
    CCParty(void* a_pOwner, unsigned int a_nId);
    virtual ~CCParty();

    virtual CCItem* FindItemWithTag(const ECBase::ECString& a_sTag);
    virtual void OnItemAddFailed(const bool& a_bFull);
    virtual unsigned int GetPossessorId() const;
    virtual Inventory* GetInventory();
    virtual void OnItemAdded(CCItem* a_pItem);
    virtual void OnItemRemoved(CCItem* a_pItem);
    virtual void Notify(Messages::Message* a_pMessage);

    virtual Messages::MessageType* GetType() const;
    virtual CCParty* Clone() const;
    virtual void RegisterType();
    virtual void RegisterMessageHandlers();

    bool HandleMessage(const SelectCharacterMessage& a_Message);
    bool HandleMessage(const SelectNextCharacterMessage& a_Message);
    bool HandleMessage(const SelectPreviousCharacterMessage& a_Message);
    bool HandleMessage(const SelectPartyMemberIndexMessage& a_Message);
    bool HandleMessage(const ToggleFullPartySelectMessage& a_Message);
    bool HandleMessage(const ToggleHoldPartyMessage& a_Message);
    bool HandleMessage(const ToggleRunWalkMessage& a_Message);
    bool HandleMessage(const HideAlertMessage& a_Message);
    bool HandleMessage(const HideUberAlertMessage& a_Message);
    bool HandleMessage(const ApplyPartyPickerChangesMessage& a_Message);

    void FocusCameraOn(unsigned int a_nId);
    void LoadFromGFF(MutableGFFStructInstance& a_GFF);
    void CreateGameData();
    unsigned int GetLeader() const;
    unsigned int GetHero() const;
    int GetPoolMemberCount() const;
    const ECBase::ECDynArray<unsigned int>& GetPoolMembers() const
    {
        return m_attrPoolMembers.Get();
    }
    int GetPartySize() const;
    bool IsPerceivingHostiles() const;
    void AddItemToMembers(CCItem* a_pItem);
    void RemoveItemFromMembers(CCItem* a_pItem);
    CCArea* GetLeaderArea() const;
    void UpdateMemberStatus();
    int GetSelectedMask() const;
    void ApplyMemberQuickbars();
    void ClearMemberQuickbars();
    bool GetMemberNear(const Math::Vector3f& a_vPosition, float a_fRangeSquared, unsigned int& a_nId) const;
    void SetHero(CCCreature* a_pHero);
    void SetInventoryOwner(unsigned int a_nId);
    int GetApprovalLevel() const;
    int IsMember(unsigned int a_nId) const;
    BOOL IsPoolMember(unsigned int a_nId) const;
    void ShowMemberWeapons();
    void HideMemberWeapons();
    bool IsMemberId(unsigned int a_nId) const;
    int FindMember(unsigned int a_nId) const;
    int IsNonPartyMember(unsigned int a_nId) const;
    void Update(float a_fDeltaTime);
    void RegisterWithGUI();
    void ChangeApproval(unsigned int a_nId, int a_nChange);
    void SetApprovalDescription(unsigned int a_nId, const TlkString& a_Desc);
    int GetFollowerIndex(unsigned int a_nLeader, unsigned int a_nFollower);
    int RemoveNonPartyMember(unsigned int a_nId);
    void UpdateCampState();
    void UpdateSurvival();
    bool GetFormationPosition(unsigned int a_nLeader, unsigned int a_nFollower, Math::Vector3f& a_vPosition);
    void MoveFollowersToLeader();
    unsigned int GetFollowerState(unsigned int a_nId);
    void SetFollowerSubState(unsigned int a_nId, int a_nSubState);
    int GetFollowerSubState(unsigned int a_nId);
    void SetFollowerLocked(unsigned int a_nId, bool a_bLocked);
    bool IsFollowerLocked(unsigned int a_nId);
    void SetFollowPartyLeader(unsigned int a_nId, bool a_bFollowPartyLeader);
    bool GetFollowPartyLeader(unsigned int a_nId);
    bool GetPlayerFormationPosition(unsigned int a_nLeader, Math::Vector3f& a_vPosition);
    void UpdateTrackedCreatures(float a_fDeltaTime);
    int GetApproval(unsigned int a_nId);
    static void GetObjectIDs(ECBase::ECDynArray<unsigned int>& a_aIds, const SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& a_attrCreatures);
    int AddNonPartyMember(unsigned int a_nId);
    bool AddToSelection(unsigned int a_nId, bool a_bNotify);
    bool SetSelection(const ECBase::ECDynArray<unsigned int>& a_aIds, bool a_bReplace);
    bool SelectRelativeCharacter(int a_nDirection);
    void SelectMember(unsigned int a_nId, bool a_bAddToSelection);
    void UpdatePartyState();
    static ECBase::ECDynArray<unsigned int> GetIdDifference(const ECBase::ECDynArray<unsigned int>& a_aExclude, const ECBase::ECDynArray<unsigned int>& a_aIds);
    virtual ItemPossessor* AsItemPossessor();
    static Messages::MessageType* GetStaticType();
    void SelectAllMembers();
    void SetApprovalTracked(unsigned int a_nId, bool a_bTracked);
    void SetCreatures(SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& a_attrCreatures, const ECBase::ECDynArray<unsigned int>& a_aIds, bool a_bResetSelection);
    void UpdateSelectedCreatures();
    void GetMemberRooms(ECBase::ECDynArray<int>& a_aRooms, bool a_bUpdate);
    void ClearPartyPicker();
    void GetSelectedWithoutFlags(int a_nFlags, ECBase::ECDynArray<CCCreature*>& a_aCreatures) const;
    void SetLeader(unsigned int a_nId);
    void UpdateMemberAttributes();
    bool SelectCharacter(unsigned int a_nId, bool a_bPlaySound, bool a_bFocus);
    void SelectFirstAvailableMember();
    void SelectPendingLeader();
    bool RemoveFromSelection(unsigned int a_nId);
    int RemovePoolMember(unsigned int a_nId, bool a_bForce);
    bool IsInMemberRoom(CCObject* a_pObject);
    int AddPoolMember(unsigned int a_nId, unsigned int a_nState);
    int RemoveMember(unsigned int a_nId, bool a_bForce);
    int AddMember(unsigned int a_nId);
    void StorePartyItems(CCPlaceable* a_pStorage);
    void StoreMemberEquipment(CCCreature* a_pCreature, CCPlaceable* a_pStorage);
    void RetrievePartyItems(CCPlaceable* a_pStorage);
    void RetrieveMemberEquipment(CCCreature* a_pCreature, CCPlaceable* a_pStorage);
    bool IsInCamp() const;
    void MoveSelectedToLocation(const Math::Vector3f& a_vTarget, bool a_bRun);
    void PopulatePartyPicker();
    static unsigned int DeclareGFFStruct(MutableGFF& a_GFF);
    void LoadFromSaveGame();
    void SaveToSaveGame();
    void FlipFormation();
    const FollowerInfo& GetFollowerInfo(unsigned int a_nId) const
    {
        if (m_mapFollowers.size() != 0)
        {
            ECBase::ECHashMap<unsigned int, FollowerInfo>::const_iterator it = m_mapFollowers.find(a_nId);
            if (it != m_mapFollowers.end())
            {
                return it->second;
            }
        }
        return m_mapFollowers.m_DefaultValue;
    }

public:
    UIntAttribute m_attrPartyPickerGUIStatus;
    BoolAttribute m_attrAutoLevelDefault;
    BoolAttribute m_attrQuickbarLocked;
    BoolAttribute m_attrHoldPositions;
    FloatAttribute m_attrQuickbarExpandValue;
    int m_nMaxLevel;
    ObjectIDArrayAttribute m_attrMembers;
    BoolArrayAttribute m_attrMemberSelected;
    ObjectIDArrayAttribute m_attrSummons;
    BoolArrayAttribute m_attrSummonSelected;
    ObjectIDArrayAttribute m_attrFollowers;
    IntAttribute m_attrSelectableMemberCount;
    IntAttribute m_attrSelectedCount;
    ObjectIDAttribute m_attrSelectedChar;
    ECBase::ECDynArray<unsigned int> m_aSelectionOrder;
    SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrSelectedCreatures;
    UIntAttribute m_attrMaxMembers;
    IntAttribute m_attrSurvivalSkill;
    BoolAttribute m_attrCapturedOnDeath;
    unsigned int m_nOwnerId;
    int m_nGroupId;
    ObjectIDAttribute m_attrLeader;
    ObjectIDAttribute m_attrHero;
    unsigned int m_nPendingLeader;
    Inventory* m_pInventory;
    PartyGameData* m_pGameData;
    ECBase::ECDynArray<PartyMemberStats*> m_aMemberStats;
    float m_fUpdateTimer;
    float m_fTotalTime;
    PartyFormation* m_pFormation;
    unsigned int m_nLastLeader;
    ECBase::ECDynArray<unsigned int> m_aMembers;
    ObjectIDArrayAttribute m_attrPoolMembers;
    ECBase::ECDynArray<unsigned int> m_aNonPartyMembers;
    SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrPartyPickerList;
    ObjectIDArrayAttribute m_attrTrackedCreatures;
    ECBase::ECHashMap<unsigned int, FollowerInfo> m_mapFollowers;
    BoolAttribute m_attrInCamp;
    ECBase::ECDynArray<unsigned int> m_aCampMembers;
    SmartData::Attribute<ECBase::ECDynArray<PartyMemberApproval*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m_attrApproval;
    Math::Vector3f m_vLastLeaderPosition;
    Notifications m_Notifications;
    int m_nSurvivalLevel;
    ObjectIDSet m_SurvivalTargets;
    int m_nDetectLevel;
    float m_fDetectRange;
    SurvivalFlags m_SurvivalFlags;
    ECBase::ECMap<unsigned int, StoredItemInfo> m_mapStoredItems;
    bool m_bShowAlerts;
    ECBase::ECString m_sHeroName;
    ECBase::ECString m_sHeroBackground;
    ECBase::ECString m_sDogName;
    bool m_bFirstUpdate;
    bool m_bInventoryFull;
    bool m_bRegistered;
    bool m_bBackpackFullReported;
};

#endif // CPARTY_H
