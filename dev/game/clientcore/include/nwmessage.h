#ifndef __NWMESSAGE_H__
#define __NWMESSAGE_H__

class CClientExoAppInternal;
class CResRef;
class Vector;
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"

#define MESSAGE_AMBIENT_MUSIC_PLAY 1
#define MESSAGE_AMBIENT_MUSIC_SET_DELAY 2
#define MESSAGE_AMBIENT_MUSIC_CHANGE_TRACK 3
#define MESSAGE_AMBIENT_BATTLE_MUSIC_PLAY 4
#define MESSAGE_AMBIENT_BATTLE_MUSIC_CHANGE 5
#define MESSAGE_AMBIENT_SOUND_LOOP_PLAY 6
#define MESSAGE_AMBIENT_SOUND_LOOP_CHANGE 7
#define MESSAGE_AMBIENT_SOUND_VOLUME 8
#define MESSAGE_AREA_LOADED 3
#define MESSAGE_CAMERA_CHANGE_LOCATION 1
#define MESSAGE_CAMERA_SET_MODE 2
#define MESSAGE_CHARACTER_DOWNLOAD_REQUEST 1
#define MESSAGE_CHARLIST_REQUEST 1
#define MESSAGE_CHARLIST_UPDATE_CHAR 3
#define MESSAGE_CHEAT_MOVE_TO_AREA 1
#define MESSAGE_CHEAT_RESURRECT 2
#define MESSAGE_CHEAT_CAST_SPELL 3
#define MESSAGE_CHEAT_INVULNERABILITY 4
#define MESSAGE_CHEAT_KILL 7
#define MESSAGE_CHEAT_RUN_SCRIPT 8
#define MESSAGE_CHEAT_TOGGLE_COMBAT_DEBUGGING 9
#define MESSAGE_CHEAT_PLAY_VISUAL_EFFECT 10
#define MESSAGE_CHEAT_RAIN_OF_COWS 13
#define MESSAGE_CHEAT_SUMMON_NASTY 14
#define MESSAGE_CHEAT_TOGGLE_FLOATY_EFFECTS 15
#define MESSAGE_CHEAT_SHOW_SERVER_MEM 17
#define MESSAGE_CHEAT_LEVEL_UP 18
#define MESSAGE_CHEAT_TOGGLE_MOVEMENT_SPEED_DEBUGGING 22
#define MESSAGE_CHEAT_PLAYER_PATHFIND_RULE 25
#define MESSAGE_CHEAT_COMPUTE_SAFE_LOCATION 32
#define MESSAGE_COMBAT_ROUND_STARTED 1
#define MESSAGE_DEATH_RESPAWN 1
#define MESSAGE_DEATH_MAJOR 37
#define MESSAGE_DEBUG_INFO_ITEM 2
#define MESSAGE_DEBUG_INFO_AREA 4
#define MESSAGE_DIALOG_ENTRY 1
#define MESSAGE_DIALOG_REPLIES 2
#define MESSAGE_DIALOG_REPLY 3
#define MESSAGE_DIALOG_REPLY_CHOSEN 4
#define MESSAGE_DIALOG_CLOSE 5
#define MESSAGE_DIALOG_MODELS 6
#define MESSAGE_EXAMINE_GUI_PLACEABLE_DATA 4
#define MESSAGE_EXAMINE_GUI_MINE_DATA 5
#define MESSAGE_GOLD_GIVE 1
#define MESSAGE_GOLD_MAJOR 8
#define MESSAGE_GUI_CHARACTER_SHEET_STATUS 1
#define MESSAGE_GUI_CHARACTER_SHEET_NOT_PERMITTED 2
#define MESSAGE_GUI_CONTAINER_OPEN 1
#define MESSAGE_GUI_CONTAINER_CLOSE 2
#define MESSAGE_GUI_INVENTORY_STATUS 1
#define MESSAGE_GUI_QUICKBAR_SET_ALL_BUTTONS 1
#define MESSAGE_GUI_QUICKBAR_SET_BUTTON 2
#define MESSAGE_GUI_TIMING_EVENT_INFO 1
#define MESSAGE_INPUT_WALK_TO_WAYPOINT 1
#define MESSAGE_INPUT_ATTACK 2
#define MESSAGE_INPUT_CHANGE_DOOR_STATE 3
#define MESSAGE_INPUT_PLAY_ANIMATION 4
#define MESSAGE_INPUT_EXAMINE 5
#define MESSAGE_INPUT_USE_FEAT 6
#define MESSAGE_INPUT_USE_SKILL 7
#define MESSAGE_INPUT_DIALOG 8
#define MESSAGE_INPUT_USE_ITEM 9
#define MESSAGE_INPUT_TOGGLE_MODE 10
#define MESSAGE_INPUT_USE_OBJECT 11
#define MESSAGE_INPUT_UNLOCK_OBJECT 12
#define MESSAGE_INPUT_REST 13
#define MESSAGE_INPUT_LOCK_OBJECT 14
#define MESSAGE_INPUT_STOP_DRAG_MODE 15
#define MESSAGE_INPUT_MEMORIZE_SPELL 16
#define MESSAGE_INPUT_UNMEMORIZE_SPELL 17
#define MESSAGE_INPUT_CAST_SPELL 18
#define MESSAGE_INPUT_CANCEL_ACTION 20
#define MESSAGE_INPUT_DEBUG_INFO 21
#define MESSAGE_INPUT_MERGE_ITEM 22
#define MESSAGE_INPUT_SPLIT_ITEM 23
#define MESSAGE_INPUT_TOGGLE_PAUSE 24
#define MESSAGE_INPUT_SET_PAUSE 25
#define MESSAGE_INPUT_ALWAYS_RUN 26
#define MESSAGE_INPUT_ASSOCIATE_COMMAND 27
#define MESSAGE_INPUT_CHANGE_FACING 28
#define MESSAGE_INPUT_DRIVE_CONTROL 29
#define MESSAGE_INPUT_CANCEL_DISGUISE 30
#define MESSAGE_INPUT_EXPORT_CHARACTER 31
#define MESSAGE_INPUT_ABORT_DRIVE_CONTROL 33
#define MESSAGE_INPUT_CANCEL_GUI_TIMING_EVENT 34
#define MESSAGE_INPUT_USE_TALENT 35
#define MESSAGE_INPUT_GIVE_ITEM 36
#define MESSAGE_INPUT_DOOR_SABER 37
#define MESSAGE_INPUT_SWITCH_WEAPONS 38
#define MESSAGE_INPUT_STANCE 39
#define MESSAGE_INPUT_MAJOR 6
#define MESSAGE_INVENTORY_EQUIP_PAIR 11
#define MESSAGE_INVENTORY_ITEM_USE 12
#define MESSAGE_INVENTORY_LEARN_SCROLL 13
#define MESSAGE_ITEM_PROPERTY_UPDATE_USES 1
#define MESSAGE_JOURNAL_ADD_WORLD 1
#define MESSAGE_JOURNAL_ADD_WORLD_STRREF 2
#define MESSAGE_JOURNAL_DELETE_WORLD 3
#define MESSAGE_JOURNAL_DELETE_WORLD_STRREF 4
#define MESSAGE_JOURNAL_DELETE_WORLD_ALL 5
#define MESSAGE_JOURNAL_ADD_QUEST 6
#define MESSAGE_JOURNAL_REMOVE_QUEST 7
#define MESSAGE_JOURNAL_SET_QUEST_PICTURE 8
#define MESSAGE_JOURNAL_FULL_UPDATE 9
#define MESSAGE_JOURNAL_UPDATED 12
#define MESSAGE_LEVEL_UP_CONFIRM 0
#define MESSAGE_LOGIN_FINISH 11
#define MESSAGE_MAP_PIN_ENABLED 1
#define MESSAGE_MAP_PIN_SET_MAP_PIN_AT 2
#define MESSAGE_MAP_PIN_DESTROY_MAP_PIN 3
#define MESSAGE_MAP_PIN_REFERENCE_NUMBER 4
#define MESSAGE_MAP_PIN_CHANGE_PIN 5
#define MESSAGE_PARTY_LIST 1
#define MESSAGE_PARTY_GET_LIST 2
#define MESSAGE_PARTY_LIST_ADD 3
#define MESSAGE_PARTY_LIST_REMOVE 4
#define MESSAGE_PARTY_LEAVE 6
#define MESSAGE_PARTY_KICK 7
#define MESSAGE_PARTY_TRANSFER_LEADERSHIP 8
#define MESSAGE_PARTY_INVITE 9
#define MESSAGE_PARTY_IGNORE_INVITATION 10
#define MESSAGE_PARTY_ACCEPT_INVITATION 11
#define MESSAGE_PARTY_REJECT_INVITATION 12
#define MESSAGE_PLAY_MODULE_CHARACTER_LIST_START 1
#define MESSAGE_PLAY_MODULE_CHARACTER_LIST_STOP 2
#define MESSAGE_POP_UP_GUI_DESTROY_DEATH_GUI 2
#define MESSAGE_SAFE_PROJECTILE_SPELL 1
#define MESSAGE_SAFE_PROJECTILE_PROJECTILE 2
#define MESSAGE_SAVE_LOAD_STATUS 1
#define MESSAGE_SERVER_CHAT_MAJOR 11
#define MESSAGE_SERVER_STATUS_STATUS 0
#define MESSAGE_SOUND_OBJECT_PLAY 2
#define MESSAGE_SOUND_OBJECT_STOP 3
#define MESSAGE_SOUND_OBJECT_CHANGE_POSITION 5
#define MESSAGE_STORE_CLOSE 5
#define MESSAGE_STORE 7
#define MESSAGE_VOICE_CHAT_PLAY 1

#define SAFE_PROJECTILE_MIN_DIRECTION_SQUARED 0.00001f

class CResGFF;
class CResStruct;

class CSWMessage
{
public:
    static const int DEFAULT_WRITE_BUFFER_SIZE;

    enum CCMessageSelector
    {

        CC_MESSAGE_OBJECT_TEXT = 1,

        CC_MESSAGE_DAMAGE_WITHOUT_ATTACKER = 2,
        CC_MESSAGE_DAMAGE = 3,

        CC_MESSAGE_DEATH = 4,

        CC_MESSAGE_MELEE_ATTACK = 5,
        CC_MESSAGE_RANGED_ATTACK = 6,

        CC_MESSAGE_SAVING_THROW = 7,

        CC_MESSAGE_SPELL_DATA = 8,
        CC_MESSAGE_SKILL = 9,

        CC_MESSAGE_FORCE_RESISTANCE = 10,
        CC_MESSAGE_FEEDBACK = 11,

        CC_MESSAGE_FORCE_POINTS_SPENT = 12,
        CC_MESSAGE_TOUCH_ATTACK = 13,
        CC_MESSAGE_INITIATIVE = 14,

        CC_MESSAGE_DISPEL_MAGIC = 15,

        CC_MESSAGE_STEALTH_DETECTION = 16,
        CC_MESSAGE_SPELL_RESISTANCE_CHECK = 17,

        CC_MESSAGE_ATTACK_SUMMARY = 18,

        CC_MESSAGE_MINE_DETECTION = 19,
        CC_MESSAGE_ATTACK_BREAKDOWN = 20,
        CC_MESSAGE_THREAT_BREAKDOWN = 21,
        CC_MESSAGE_DEFENSE_BREAKDOWN = 22,
        CC_MESSAGE_DAMAGE_BREAKDOWN = 23,
        CC_MESSAGE_EFFECT_APPLICATION_BREAKDOWN = 25,
        CC_MESSAGE_DEFLECT_BREAKDOWN = 26,

        CC_MESSAGE_POISONED = 27
    };

    enum LoadBarSelector
    {
        LOAD_BAR_START_STALL_EVENT = 1,
        LOAD_BAR_UPDATE_STALL_EVENT = 2,
        LOAD_BAR_END_STALL_EVENT = 3
    };
    enum { STALL_EVENT_PROGRESS_UNCHANGED = 0xFFFFFFFF };
    enum GuiInventoryRecord
    {
        GUI_INVENTORY_RECORD_ADD = 'A',
        GUI_INVENTORY_RECORD_DELETE = 'D'
    };
    enum ChatAdditionalSelector { CHAT_SOUND = 7, CHAT_SERVER_STRREF = 15 };

    enum AreaMessageSelector
    {
        AREA_MESSAGE_TRANSITION = 1,
        AREA_MESSAGE_VISUAL_EFFECT = 2,
        AREA_MESSAGE_WEATHER = 4
    };
    enum AreaLoadscreenSelector
    {
        AREA_LOADSCREEN_RANDOM = 0,
        AREA_LOADSCREEN_CUSTOM = 1,
        AREA_LOADSCREEN_FIRST_TABLE_ROW = 2
    };

    enum VisualEffectDummyDelay
    {
        VISUAL_EFFECT_BEAM_DUMMY_DELAY = 6000,
        VISUAL_EFFECT_DUMMY_DELAY = 10000
    };

    enum LoadBarStallEvent
    {

        LOADBAR_STALL_EVENT_LOAD_MODULE = 1,
        LOADBAR_STALL_EVENT_SAVE_GAME = 2,
        LOADBAR_STALL_EVENT_LOAD_GAME = 3
    };
    enum MultiLangChatType { CHAT_TYPE_MULTILANG = 8 };
    enum ChatTellSelector { CHAT_TELL = 4 };
    enum ChatShoutSelector { CHAT_SHOUT = 2 };
    enum ChatDispatchSelector
    {
        CHAT_TALK = 1,
        CHAT_WHISPER = 3,
        CHAT_SERVER_TELL = 5,
        CHAT_PARTY = 6,
        CHAT_DIALOG = 13,
        CHAT_DIALOG_SHOUT = 14
    };
    enum MultiLangChatSelector
    {
        CHAT_MULTILANG = 11,
        CHAT_MULTILANG_LISTED_RECIPIENT = 12
    };
    enum StrRefChatType
    {
        CHAT_STRREF_TALK = 8,
        CHAT_STRREF_SHOUT = 9,
        CHAT_STRREF_WHISPER = 10
    };

    enum GameObjectMessageSelector { MESSAGE_GAME_OBJECT_UPDATE = 5 };
    enum ChatMessageSelector { MESSAGE_CHAT = 9 };
    enum CCMessageMajorSelector { MESSAGE_CC = 18 };
    enum PlayModuleMessageSelector { MESSAGE_PLAY_MODULE_CHARACTER_LIST = 49 };
    enum ExamineMessageSelector { MESSAGE_EXAMINE_GUI = 27 };
    enum CustomTokenMessageSelector { MESSAGE_CUSTOM_TOKEN = 50 };
    enum MessageMajorSelector
    {
        MESSAGE_LOGIN = 2,
        MESSAGE_MODULE = 3,
        MESSAGE_AREA = 4,
        MESSAGE_INVENTORY = 12,
        MESSAGE_GUI_INVENTORY = 13,
        MESSAGE_PARTY = 14,
        MESSAGE_CHEAT = 15,
        MESSAGE_CAMERA = 16,
        MESSAGE_CHARACTER_LIST = 17,
        MESSAGE_COMBAT_ROUND = 19,
        MESSAGE_DIALOG = 20,
        MESSAGE_GUI_CHARACTER_SHEET = 21,
        MESSAGE_QUICK_CHAT = 22,
        MESSAGE_SOUND = 23,
        MESSAGE_ITEM_PROPERTY = 24,
        MESSAGE_GUI_CONTAINER = 25,
        MESSAGE_VOICE_CHAT = 26,
        MESSAGE_JOURNAL = 28,
        MESSAGE_LEVEL_UP = 29,
        MESSAGE_GUI_QUICKBAR = 30,
        MESSAGE_MAP_PIN = 32,
        MESSAGE_SAFE_PROJECTILE = 34,
        MESSAGE_AMBIENT = 40,
        MESSAGE_LOAD_BAR = 44,
        MESSAGE_SAVE_LOAD = 45,
        MESSAGE_SHUTDOWN_SERVER = 47,
        MESSAGE_GUI_TIMING_EVENT = 48
    };

    enum MessageHeader { MESSAGE_PLAYER = 'P', MESSAGE_HEADER_SIZE = 3 };

    enum CharListSelector { CHAR_LIST_REPLY = 2 };

    enum GuiUpdateCategory
    {
        GUI_UPDATE_INVENTORY = 'I',
        GUI_UPDATE_CONTAINER = 'C',
        GUI_UPDATE_REPOSITORY = 'R'
    };
    enum CreatureModeMask
    {
        CREATURE_MODE_DETECT = 0x01, CREATURE_MODE_STEALTH = 0x02,
        CREATURE_MODE_PARRY = 0x04, CREATURE_MODE_POWER_ATTACK = 0x08,
        CREATURE_MODE_IMPROVED_POWER_ATTACK = 0x10, CREATURE_MODE_FLURRY = 0x20,
        CREATURE_MODE_RAPID_SHOT = 0x40, CREATURE_MODE_COUNTERSPELL = 0x80
    };

    enum CharacterSheetUpdateMask
    {
        CHARACTER_SHEET_ABILITIES = 0x0001,
        CHARACTER_SHEET_FORTITUDE = 0x0002,
        CHARACTER_SHEET_WILL = 0x0004,
        CHARACTER_SHEET_REFLEX = 0x0008,
        CHARACTER_SHEET_EXPERIENCE = 0x0010,
        CHARACTER_SHEET_ATTACK = 0x0020,
        CHARACTER_SHEET_COMBAT = 0x0040,
        CHARACTER_SHEET_SKILLS = 0x0080,
        CHARACTER_SHEET_FEATS = 0x0200,
        CHARACTER_SHEET_DEFENSE = 0x0400
    };

    enum MessageRecipient { RECIPIENT_UNSPECIFIED = 0xFFFFFFFF };

    enum PlayerListMessageSelector { MESSAGE_PLAYER_LIST = 10 };
    enum PlayerListSelector { PLAYER_LIST_ALL = 1, PLAYER_LIST_ADD = 2, PLAYER_LIST_DELETE = 3 };

    enum InventorySelector
    {
        INVENTORY_EQUIP = 1,
        INVENTORY_EQUIP_CANCEL = 2,
        INVENTORY_DROP = 3,
        INVENTORY_DROP_CANCEL = 4,
        INVENTORY_PICKUP = 5,
        INVENTORY_PICKUP_CANCEL = 6,
        INVENTORY_UNEQUIP = 7,
        INVENTORY_UNEQUIP_CANCEL = 8,
        INVENTORY_LEARN_SCROLL = 14,
        INVENTORY_LEARN_SCROLL_SOUND = 15
    };

    enum GameObjectUpdateRecord
    {
        GAME_OBJECT_RECORD_ADD = 'A',
        GAME_OBJECT_RECORD_UPDATE = 'U',
        GAME_OBJECT_RECORD_DELETE = 'D',
        GAME_OBJECT_RECORD_APPEARANCE = 'P',
        GAME_OBJECT_RECORD_PLAYER_INFO = 'I',
        GAME_OBJECT_RECORD_GUI_ELEMENTS = 'G',
        GAME_OBJECT_RECORD_WORK_REMAINING = 'W'
    };

    enum PlayerGameObjectUpdate
    {
        PLAYER_OBJECT_ADD_ITEM = 'A', PLAYER_OBJECT_SUMMON_CREATURE = 'C',
        PLAYER_OBJECT_DELETE = 'D', PLAYER_OBJECT_APPEARANCE_PART1 = 'G',
        PLAYER_OBJECT_APPEARANCE_PART6 = 'H', PLAYER_OBJECT_APPEARANCE_PART = 'L',
        PLAYER_OBJECT_EFFECT_M = 'M', PLAYER_OBJECT_APPEARANCE = 'P',
        PLAYER_OBJECT_APPEARANCE_TYPE = 'R', PLAYER_OBJECT_APPEARANCE_PART0 = 'T'
    };
    enum PlayerGameObjectUpdateMinor { PLAYER_OBJECT_UPDATE = 1 };

    enum PlayerAppearancePart
    {
        PLAYER_APPEARANCE_PART2 = 0, PLAYER_APPEARANCE_PART3 = 1,
        PLAYER_APPEARANCE_PART4 = 6, PLAYER_APPEARANCE_PART5 = 7
    };

    enum DebugInfoMessageSelector { MESSAGE_DEBUG_INFO = 33 };

    enum DebugInfoSelector { DEBUG_INFO_CREATURE = 1, DEBUG_INFO_PLACEABLE = 3 };

    enum TriggerDeleteSelector
    {
        TRIGGER_DELETE_EXPLODE = 1,
        TRIGGER_DELETE_DISARM = 2,

        TRIGGER_DELETE_NORMAL = 3
    };

    enum CharacterDownloadMessageSelector { MESSAGE_CHARACTER_DOWNLOAD = 43 };
    enum CharacterDownloadSelector
    {
        CHARACTER_DOWNLOAD_REPLY = 2,
        CHARACTER_DOWNLOAD_FILE = 3
    };

    enum ServerStatusMessageSelector { MESSAGE_SERVER_STATUS = 1 };

    enum ServerStatusSelector
    {
        SERVER_STATUS_RUN_REQUEST = 1,
        SERVER_STATUS_RESET = 2,
        SERVER_STATUS_CHARACTER_LOGIN = 3
    };

    enum PopUpGUIMessageSelector { MESSAGE_POP_UP_GUI = 36 };
    enum PopUpGUISelector
    {
        POP_UP_GUI_PLAYER_DEATH = 1,
        POP_UP_GUI_CUSTOM = 3
    };

    CSWMessage();
    virtual ~CSWMessage();

    void ClearReadMessage();
    CResRef ReadCResRef(int nLength);
    void* ReadVOIDPtr(int nBytes);
    BOOL MessageReadOverflow(int nBytes);
    BOOL MessageReadUnderflow(int nBytes);
    BOOL MessageMoreDataToRead();
    void ExtendWriteBuffer(unsigned long nExtraBytes);
    void WriteBYTE(unsigned char cValue, int nBits);
    void WriteCHAR(char cValue, int nBits);
    void WriteWORD(unsigned short nValue, int nBits);
    void WriteSHORT(short nValue, int nBits);
    void WriteINT(int nValue, int nBits);
    void WriteDWORD(unsigned long nValue, int nBits);
    void WriteCResRef(CResRef cResRef, int nLength);
    void WriteVOIDPtr(void* pValue, int nBytes);
    BOOL GetWriteMessage(unsigned char** ppBuffer, unsigned long* pnSize);
    void SetReadMessage(unsigned char* pBuffer, unsigned long nSize,
                        unsigned long nRecipient, int nMsgType);
    BOOL ReadBOOL();
    unsigned char ReadBYTE(int nBits);
    char ReadCHAR(int nBits);
    unsigned short ReadWORD(int nBits);
    short ReadSHORT(int nBits);
    unsigned long ReadDWORD(int nBits);
    int ReadINT(int nBits);
    float ReadFLOAT(float fDefault, int nBits);
    CExoString ReadCExoString(int nBits);
    void CreateWriteMessage(unsigned long nMsgLen, unsigned long nRecipient,
                            int nMsgType);
    void WriteBOOL(BOOL bValue);
    void WriteFLOAT(float fValue, float fDefault, int nBits);
    void WriteCExoString(const CExoString& sValue, int nBits);
    Vector ReadVector();
    void WriteVector(const Vector& vValue);

    unsigned long PeekAtWriteMessageSize();

    unsigned char ReadBit(unsigned char nBit);
    unsigned __int64 ReadBits(int nBits);
    __int64 ReadSigned(int nBits);
    unsigned __int64 ReadUnsigned(int nBits);
    void WriteBit(unsigned char bValue);
    void WriteBits(unsigned __int64 nValue, int nBits);
    void WriteSigned(__int64 nValue, int nBits);
    void WriteUnsigned(unsigned __int64 nValue, int nBits);
    void ExtendWriteFragmentsBuffer(unsigned long nExtraBytes);
    double ReadDOUBLE(double fLowerRange, double fUpperRange, int nBits);
    double ReadDOUBLE(double fDefault, int nBits);
    unsigned __int64 ReadDWORD64(int nBits);
    float ReadFLOAT(float fLowerRange, float fUpperRange, int nBits);
    __int64 ReadINT64(int nBits);
    void WriteDOUBLE(double fValue, double fLowerRange, double fUpperRange, int nBits);
    void WriteDOUBLE(double fValue, double fDefault, int nBits);
    void WriteDWORD64(unsigned __int64 nValue, int nBits);
    void WriteFLOAT(float fValue, float fLowerRange, float fUpperRange, int nBits);
    void WriteINT64(__int64 nValue, int nBits);
    unsigned char* m_pnWriteBuffer;
    unsigned long m_nWriteBufferSize;
    unsigned long m_nWriteIndex;
    unsigned char* m_pnWriteFragmentsBuffer;
    unsigned long m_nWriteFragmentsBufferSize;
    unsigned long m_nWriteFragmentsIndex;
    unsigned long m_nTotalBytesWritten;
    unsigned long m_nWriteFragmentsBitPos;
    BOOL m_bInWriteMessage;
    unsigned char* m_pnReadBuffer;
    unsigned long m_nReadBufferSize;
    unsigned long m_nReadIndex;
    unsigned char* m_pnReadFragmentsBuffer;
    unsigned long m_nReadFragmentsBufferSize;
    unsigned long m_nReadFragmentsIndex;
    unsigned long m_nReadFragmentsOffset;
    unsigned char m_nReadFragmentsBitPos; unsigned char m_nLastByteBits;
#ifndef _XBOX
    unsigned char m_aUnknown46[2];
#endif
    int m_nMsgType; unsigned long m_dwPlayerID;
};

class CSWCCMessageData
{
public:

    enum InvitationObjectID { INVITATION_INVITER = 0 };

    enum ResistanceFeedbackInteger
    {
        RESISTANCE_FEEDBACK_MESSAGE = 0,
        RESISTANCE_FEEDBACK_ABSORBED = 1,
        RESISTANCE_FEEDBACK_REMAINING = 2
    };
    enum ResistanceFeedbackObjectID { RESISTANCE_FEEDBACK_TARGET = 0 };

    enum SkillDataObjectID { SKILL_DATA_CREATURE = 0, SKILL_DATA_TARGET = 1 };
    enum SkillDataInteger
    {
        SKILL_DATA_NAME = 0, SKILL_DATA_ROLL = 1, SKILL_DATA_RANK = 2,
        SKILL_DATA_DC = 3, SKILL_DATA_TAKE_20 = 4, SKILL_DATA_RESULT = 5,
        SKILL_DATA_DESCRIPTION = 6
    };
    enum SkillDataResult
    {
        SKILL_RESULT_FAILED = 0, SKILL_RESULT_SUCCESS = 1,
        SKILL_RESULT_CRITICAL_FAILURE = 2, SKILL_RESULT_RETRY = 3,
        SKILL_RESULT_OWN_MINE = 4, SKILL_RESULT_IMPOSSIBLE = 5
    };
    enum
    {
        SKILL_DATA_DEMOLITIONS_STRREF = 324,
        SKILL_DATA_SECURITY_STRREF = 329,
        SKILL_DATA_TREAT_INJURY_STRREF = 330,
        SKILL_DATA_DISARM_STRREF = 1529, SKILL_DATA_SET_STRREF = 1530,
        SKILL_DATA_RECOVER_STRREF = 1531, SKILL_DATA_EXAMINE_STRREF = 1532
    };

    enum SpellDataObjectID { SPELL_DATA_CASTER = 0, SPELL_DATA_ITEM = 1,
                             SPELL_DATA_TARGET = 2 };

    enum TouchAttackObjectID { TOUCH_ATTACK_ATTACKER = 0, TOUCH_ATTACK_TARGET = 1 };
    enum TouchAttackInteger
    {
        TOUCH_ATTACK_BONUS = 0, TOUCH_ATTACK_ROLL = 1,
        TOUCH_ATTACK_RESULT = 2, TOUCH_ATTACK_RANGED = 3,
        TOUCH_ATTACK_CONCEALMENT = 4
    };
    enum TouchAttackResult
    {
        TOUCH_ATTACK_MISS = 0, TOUCH_ATTACK_HIT = 1,
        TOUCH_ATTACK_CRITICAL = 2, TOUCH_ATTACK_MESSAGE_MISS = 4
    };
    enum SpellDataInteger { SPELL_DATA_SPELL = 0, SPELL_DATA_CAST = 2,
                            SPELL_DATA_BASE_ITEM = 3 };

    enum SpellDataCast { SPELL_DATA_CAST_STARTED = 1 };

    enum FloatingTextInteger
    {
        FLOATING_TEXT_STR_REF = 0,
        FLOATING_TEXT_FEEDBACK = 9
    };
    enum FloatingTextString { FLOATING_TEXT_STRING = 0 };
    enum FloatingTextObjectID { FLOATING_TEXT_CREATURE = 0 };

    enum AttackSummaryInteger
    {
        SUMMARY_ATTACK_RESULT = 0,
        SUMMARY_ATTACK_TYPE = 1,
        SUMMARY_DEFENSE_TOTAL = 2,
        SUMMARY_ATTACK_FLAGS = 3,
        SUMMARY_BASE_DAMAGE = 4,
        SUMMARY_DAMAGE_DETAIL = 5,
        SUMMARY_SNEAK_ATTACK = 6,
        SUMMARY_COUP_DE_GRACE = 7,
        SUMMARY_HIT_DETAIL = 8,
        SUMMARY_HIT_MODIFIER = 9,
        SUMMARY_DEFENSE_ROLL = 10,
        SUMMARY_DEFENSE_MODIFIER = 11
    };

    enum AttackBreakdownInteger
    {
        ATTACK_TOTAL = 0,
        ATTACK_ROLL = 1,
        ATTACK_BONUS = 2,
        ATTACK_MODIFIER1 = 3,
        ATTACK_MODIFIER2 = 4,
        ATTACK_TYPE = 5,
        ATTACK_MODIFIER3 = 6,
        ATTACK_DETAIL = 7,
        ATTACK_MODIFIER4 = 8,
        ATTACK_MODIFIER5 = 9,
        ATTACK_DETAIL1 = 10,
        ATTACK_MODIFIER6 = 11,
        ATTACK_DETAIL2 = 12,
        ATTACK_MODIFIER7 = 13,
        ATTACK_MODIFIER8 = 14,
        ATTACK_MODIFIER9 = 15,
        ATTACK_MODIFIER10 = 16,
        ATTACK_DETAIL3 = 17,
        ATTACK_MODIFIER11 = 18,
        ATTACK_DEFENSE_ROLL = 19,
        ATTACK_DEFENSE_MODIFIER = 20,
        ATTACK_MODIFIER12 = 21,
        ATTACK_DETAIL4 = 22,
        ATTACK_MODIFIER13 = 23,
        ATTACK_DETAIL5 = 24,
        ATTACK_MODIFIER14 = 25,
        ATTACK_DETAIL6 = 26,
        ATTACK_MODIFIER15 = 27,
        ATTACK_MODIFIER16 = 28,
        ATTACK_DETAIL7 = 29,
        ATTACK_MODIFIER17 = 30
    };
    enum ThreatBreakdownInteger
    {
        THREAT_ATTACK_ROLL = 0,
        THREAT_ROLL = 1,
        THREAT_DETAIL = 2,
        THREAT_TOTAL = 3,
        THREAT_DEFENSE = 4,
        THREAT_DETAIL1 = 5,
        THREAT_MODIFIER = 6
    };
    enum DefenseBreakdownInteger
    {
        DEFENSE_MODIFIER0 = 0,
        DEFENSE_MODIFIER1 = 1,
        DEFENSE_MODIFIER2 = 2,
        DEFENSE_MODIFIER3 = 3,
        DEFENSE_MODIFIER4 = 4,
        DEFENSE_MODIFIER5 = 5,
        DEFENSE_MODIFIER6 = 6,
        DEFENSE_MODIFIER7 = 7,
        DEFENSE_MODIFIER8 = 8
    };
    enum EffectApplicationBreakdownInteger
    {
        EFFECT_SAVE_TYPE = 0,
        EFFECT_STATE = 1,
        EFFECT_VERSUS_TYPE = 2,
        EFFECT_SAVE_ROLL = 3,
        EFFECT_SAVE_EFFECT_BONUS = 4,
        EFFECT_SAVE_BONUS = 5,
        EFFECT_SAVE_TOTAL = 6,
        EFFECT_SAVE_DC = 7,
        EFFECT_SAVE_RESULT = 8
    };
    enum DeflectBreakdownInteger
    {
        DEFLECT_DETAIL0 = 0,
        DEFLECT_DETAIL1 = 1,
        DEFLECT_DETAIL2 = 2,
        DEFLECT_DETAIL3 = 3,
        DEFLECT_DETAIL4 = 4,
        DEFLECT_DETAIL5 = 5,
        DEFLECT_DETAIL6 = 6,
        DEFLECT_DETAIL7 = 7,
        DEFLECT_DETAIL8 = 8,
        DEFLECT_DETAIL9 = 9,
        DEFLECT_DETAIL10 = 10,
        DEFLECT_DETAIL11 = 11,
        DEFLECT_DETAIL12 = 12,
        DEFLECT_DETAIL13 = 13,
        DEFLECT_DETAIL14 = 14,
        DEFLECT_DETAIL15 = 15,
        DEFLECT_DETAIL16 = 16
    };

    enum BreakdownObjectID { BREAKDOWN_REACT_OBJECT = 0 };
    enum AttackSummaryObjectID
    {
        SUMMARY_ATTACKER = 0,
        SUMMARY_TARGET = 1
    };

    enum SavingThrowDataType { DATA_TYPE_SAVING_THROW = 1 };

    enum FeedbackDataType { DATA_TYPE_FEEDBACK = 3 };
    enum FeedbackInteger { FEEDBACK_MESSAGE = 0 };
    enum SavingThrowInteger
    {
        SAVING_THROW_SAVE_TYPE = 0,
        SAVING_THROW_VERSUS_TYPE = 1,
        SAVING_THROW_ROLL = 2,
        SAVING_THROW_EFFECT_BONUS = 3,
        SAVING_THROW_BASE_BONUS = 4,
        SAVING_THROW_DC = 5,
        SAVING_THROW_CREATURE = 6
    };
    CSWCCMessageData();
    ~CSWCCMessageData();

    int GetInteger(int nIndex);
    float GetFloat(int nIndex);
    unsigned long GetObjectID(int nIndex);
    CExoString GetString(int nIndex);
    int SaveData(CResGFF* pRes, CResStruct* pStruct);
    void SetString(int nIndex, const CExoString& sValue);
    int LoadData(CResGFF* pRes, CResStruct* pStruct);
    void CopyTo(CSWCCMessageData* pData);

    void SetInteger(int nIndex, int nValue);
    void SetFloat(int nIndex, float fValue);
    void SetObjectID(int nIndex, unsigned long oidValue);
    void ClearData();

    unsigned char m_nType;
    CExoArrayList<int> m_lstIntegers;
    CExoArrayList<float> m_lstFloats;
    CExoArrayList<CExoString> m_lstStrings;
    CExoArrayList<unsigned long> m_lstObjectIDs;
};

class CExoLocString;
class CGameObject;
class CGuiInGame;
class CGameObjectArray;
class CItemRepository;
class CLoopingVisualEffect;
class CLastUpdateObject;
class CLastUpdatePartyObject;
class CResRef;
class CSWCCMessageData;
class CSWSArea;
class CSWSAreaOfEffectObject;
class CSWSCombatAttackData;
class CSWSCreature;
class CSWSDoor;
class CSWSItem;
class CSWSObject;
class CSWSPlaceable;
class CSWSPlayerLUOInventory;
class CSWSPlayerLastUpdateObject;
class CSWSPlayerLUOSortedObjectList;
class CSWSTrigger;
class Vector;

class CSWSPlayer;

class CSWSMessage : public CSWMessage
{
public:
    static const int GUI_PANEL_PLAYER_DEATH;
    static const int GUI_PANEL_PARTY_INVITATION_RECEIVED;

    enum LoginCharacterRequest
    {
        LOGIN_LOCAL_CHARACTER = 1,
        LOGIN_SERVER_CHARACTER = 2,
        LOGIN_MODULE_CHARACTER = 14,
        LOGIN_DEFAULT_MODULE_CHARACTER = 15,
        LOGIN_SERVER_PLAYER_CHARACTER = 17,
        LOGIN_LOCAL_CHARACTER_DATA = 19
    };

    enum SaveLoadStatus
    {
        SAVELOAD_STATUS_LOAD_FAILED = 1,
        SAVELOAD_STATUS_SAVE_FAILED = 2
    };
    enum SaveLoadFailure
    {
        SAVELOAD_FAILURE_DISK_SPACE = 1,

        SAVELOAD_FAILURE_MODULE_NOT_FOUND = 3
    };

    enum ModuleSaveGameStatus { SAVEGAME_STATUS_STARTED = 0, SAVEGAME_STATUS_COMPLETE = 1 };

    enum GameObjectUpdateSelector
    {

        GAME_OBJECT_UPDATE_RECORDS = 1,
        GAME_OBJECT_UPDATE_VISUAL_EFFECT = 3
    };

    BOOL SendServerToPlayerGameObjUpdateVisEffect(CSWSPlayer* pPlayer,
        unsigned short nVisualEffectId, unsigned long oidTarget,
        unsigned long oidCreator, unsigned long oidBeamTarget,
        unsigned char nBeamType, unsigned char nBeamMode,
        Vector vTargetPosition, float fDuration);

    BOOL SendServerToPlayerChatMultiLangMessage(unsigned char nType,
        unsigned long oidSpeaker, CExoLocString& lsMessage,
        unsigned long oidTarget, unsigned char nGender,
        unsigned long* pnRecipients, unsigned long nRecipientCount,
        BOOL bExcludeUnlisted, const CResRef& resSound,
        unsigned long oidSound, int nSoundVolume);

    BOOL SendServerToPlayerChatMultiLang_Helper(unsigned long nPlayerId,
        unsigned char nType, unsigned long oidSpeaker, CExoLocString& lsMessage,
        unsigned long oidTarget, unsigned char nGender, BOOL bListedRecipient,
        const CResRef& resSound, unsigned long oidSound, int nSoundVolume);

    enum ModuleMessageSelector
    {
        MODULE_LOADED = 2,
        MODULE_SAVE_GAME = 4,
        MODULE_LOAD_GAME = 5,
        MODULE_RUN = 7,

        MODULE_LOAD = 1,
        MODULE_UPDATE_TIME = 3,
        MODULE_SUCCESS = 6,
        MODULE_UNLOAD = 8,
        MODULE_EXPORT_REPLY = 10,
        MODULE_START_NEW = 11,
        MODULE_END_NEW = 12,
        MODULE_SAVE_STATUS = 13,
        MODULE_END_GAME = 14
    };

    enum JournalMessageSelector
    {
        JOURNAL_QUEST_SCREEN_OPEN = 10,
        JOURNAL_QUEST_SCREEN_CLOSE = 11,
        JOURNAL_ADD_WORLD_ENTRY = 13,
        JOURNAL_DELETE_WORLD_ENTRY = 14
    };

    enum FeedbackIntegerParameter
    {

        FEEDBACK_INTEGER_EXPERIENCE = 0,
        FEEDBACK_INTEGER_MESSAGE = 9
    };

    enum FeedbackMessageSelector { FEEDBACK_MESSAGE_EXPERIENCE_GAINED = 143 };

    enum PlayModuleCharacterListSelector { PLAY_MODULE_CHARACTER_LIST_RESPONSE = 3 };

    enum ExamineGuiSelector
    {

        EXAMINE_GUI_ITEM_DATA = 2,
        EXAMINE_GUI_CREATURE_DATA = 3,

        EXAMINE_GUI_DOOR_DATA = 6
    };

    enum ExamineMineDifficulty
    {
        EXAMINE_MINE_EASY = 0,
        EXAMINE_MINE_MODERATE = 1,
        EXAMINE_MINE_DIFFICULT = 2,
        EXAMINE_MINE_VERY_DIFFICULT = 3,
        EXAMINE_MINE_IMPOSSIBLE = 4
    };

    CSWSMessage();
    virtual ~CSWSMessage();

    void AddTriggerGeometryToMessage(CSWSTrigger* pTrigger);

    void WriteGameObjUpdate_MinorGUIPanels(CSWSPlayer* pPlayer);
    BOOL WriteGameObjUpdate_PartyAIState(CSWSPlayer* pPlayer);
    void WriteGameObjUpdate_CharacterSheet(CSWSPlayer* pPlayer,
                                          unsigned long nUpdateRequired);

    BOOL SendServerToPlayerCCMessage(unsigned long nPlayerId,
                                     unsigned char nMessage,
                                     CSWCCMessageData* pMessageData,
                                     CSWSCombatAttackData* pAttackData);

    BOOL HandlePlayerToServerQuickChatMessage(CSWSPlayer* pPlayer,
                                              unsigned char nMinor);
    BOOL HandlePlayerToServerGuiInventoryMessage(CSWSPlayer* pPlayer,
                                                 unsigned char nMinor);
    BOOL HandlePlayerToServerInputCancelGuiTimingEvent(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerInputDriveControl(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerInputAbortDriveControl(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerShutDownServer(CSWSPlayer* pPlayer,
                                            unsigned char nMinor);
    BOOL HandlePlayerToServerPlayModuleCharacterList_Stop(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerMapPinMessage(CSWSPlayer* pPlayer,
                                           unsigned char nMinor);
    BOOL HandlePlayerToServerMapPinSetMapPinAt(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerMapPinDestroyMapPin(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerMapPinChangePin(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerMapPinAdded(CSWSPlayer* pPlayer, Vector vPosition,
                                       const CExoString& sNote,
                                       unsigned long nMapPin);
    BOOL SendServerToPlayerDebugInfo_Creature(CSWSPlayer* pPlayer,
                                              unsigned long oidObject);
    BOOL SendServerToPlayerDebugInfo_Area(CSWSPlayer* pPlayer,
                                          unsigned long oidObject);
    BOOL SendServerToPlayerDebugInfo_Placeable(CSWSPlayer* pPlayer,
                                             unsigned long oidObject);
    BOOL SendServerToAllPlayersCreatureUpdate_StripEquippedItems(
        unsigned long oidCreature);
    BOOL SendServerToPlayerDebugInfo_Item(CSWSPlayer* pPlayer,
                                          unsigned long oidObject);
    BOOL HandlePlayerToServerDialogMessage(CSWSPlayer* pPlayer,
                                           unsigned char nMinor);
    BOOL HandlePlayerToServerServerStatusMessage(CSWSPlayer* pPlayer,
                                                 unsigned char nMinor);
    BOOL HandlePlayerToServerCharacterDownload(CSWSPlayer* pPlayer,
                                               unsigned char nMinor);
    BOOL HandlePlayerToServerPlayModuleCharacterList(CSWSPlayer* pPlayer,
                                                     unsigned char nMinor);
    BOOL HandlePlayerToServerPlayModuleCharacterList_Start(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerServerStatus_Status(unsigned long nPlayerId);
    BOOL SendServerToPlayerCharacterDownloadFail(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerCharacterDownloadReply(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerAreaMessage(CSWSPlayer* pPlayer,
                                         unsigned char nMinor);
    BOOL SendServerToPlayerPlayerList_Add(unsigned long nPlayerId,
                                          CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerPlayerList_All(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerModule_SetPauseState(unsigned char nPauseType,
                                                BOOL bPause);
    BOOL HandlePlayerToServerCharListMessage(CSWSPlayer* pPlayer,
                                             unsigned char nMinor);
    BOOL HandlePlayerToServerLoginMessage(CSWSPlayer* pPlayer,
                                          unsigned char nMinor);
    BOOL HandlePlayerToServerModuleMessage(CSWSPlayer* pPlayer,
                                           unsigned char nMinor);
    BOOL HandlePlayerToServerCheatMessage(CSWSPlayer* pPlayer,
                                          unsigned char nMinor);
    BOOL HandlePlayerToServerGameObjectUpdate(CSWSPlayer* pPlayer,
                                              unsigned char nMinor);
    BOOL HandlePlayerToServerInputMessage(CSWSPlayer* pPlayer,
                                          unsigned char nMinor);
    BOOL HandlePlayerToServerInputWalkToWaypoint(CSWSPlayer* pPlayer);
    BOOL HandlePlayerToServerInventoryMessage(CSWSPlayer* pPlayer,
                                              unsigned char nMinor);
    BOOL HandlePlayerToServerParty(CSWSPlayer* pPlayer, unsigned char nMinor);
    BOOL HandlePlayerToServerJournalMessage(CSWSPlayer* pPlayer,
                                            unsigned char nMinor);
    BOOL SendServerToPlayerJournalFullUpdate(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerLevelUp_Confirmation(unsigned long nPlayerId,
                                                BOOL bSuccess);
    BOOL SendServerToPlayerParty_List(unsigned long nPlayerId, int nCount,
                                      unsigned long* pMembers,
                                      unsigned char nMinor,
                                      unsigned long oidExclude);
    BOOL SendServerToPlayerChat_Party(unsigned long nPlayerId,
                                      unsigned long nVolume,
                                      const CExoString& sMessage);
    BOOL SendServerToPlayerChat_Talk(unsigned long nPlayerId,
                                     unsigned long oidSpeaker,
                                     const CExoString& sMessage);
    BOOL SendServerToPlayerChat_ServerTell(unsigned long nPlayerId,
                                           const CExoString& sMessage);
    BOOL SendServerToPlayerChat_Tell(unsigned long nPlayerId,
                                     unsigned long oidSpeaker,
                                     const CExoString& sMessage);
    BOOL SendServerToPlayerChat_Shout(unsigned long nPlayerId,
                                      unsigned long oidSpeaker,
                                      const CExoString& sMessage);
    BOOL SendServerToPlayerChat_Whisper(unsigned long nPlayerId,
                                        unsigned long oidSpeaker,
                                        const CExoString& sMessage);
    BOOL SendServerToPlayerJournalAddQuest(
        CSWSPlayer* pPlayer, const CExoString& sQuestTag, int nState,
        unsigned long nDate, unsigned short nTime, BOOL bPicture,
        unsigned long nNameStrRef, unsigned long nTextStrRef,
        CExoLocString& lsName, CExoLocString& lsText, int nPriority,
        int nPercentComplete, BOOL bComplete);
    BOOL SendServerToPlayerJournalRemoveQuest(CSWSPlayer* pPlayer,
                                              const CExoString& sQuestTag);

    enum CustomTokenSelector
    {
        CUSTOM_TOKEN_SINGLE = 1,
        CUSTOM_TOKEN_LIST = 2
    };
    BOOL SendServerToPlayerSetCustomToken(unsigned long nPlayerId, int nToken,
                                          const CExoString& sValue);
    BOOL SendServerToPlayerAIActionPlaySound(unsigned long nPlayerId,
                                             unsigned long oidSpeaker,
                                             const CExoString& sSound);
    BOOL SendServerToPlayerSaveLoad_Status(CSWSPlayer* pPlayer,
                                           unsigned char nStatus,
                                           unsigned long nValue);
    BOOL SendServerToPlayerArea_VisualEffect(CSWSPlayer* pPlayer,
                                             unsigned short nEffect,
                                             Vector vPosition);
    BOOL SendServerToPlayerSoundObject_Play(CSWSPlayer* pPlayer,
                                            unsigned long oidSound);
    BOOL SendServerToPlayerSoundObject_Stop(CSWSPlayer* pPlayer,
                                            unsigned long oidSound);
    BOOL SendServerToPlayerSoundObject_ChangePosition(CSWSPlayer* pPlayer,
                                                      unsigned long oidSound,
                                                      Vector vPosition);
    int SendServerToPlayerSafeProjectileProjectile(
        CSWSPlayer* pPlayer, unsigned long oidSource, unsigned long oidTarget,
        Vector vStart, Vector vEnd, unsigned long nProjectileType,
        unsigned char nProjectileFlags, int nDelay, unsigned char nSpellType,
        unsigned char nSpellLevel, int nSpellId);
    int SendServerToPlayerSafeProjectileSpell(
        CSWSPlayer* pPlayer, unsigned long oidSource, unsigned long oidTarget,
        Vector vStart, Vector vEnd, unsigned long nProjectileType,
        unsigned char nSpellType, unsigned long nSpellId,
        unsigned char nPathType, unsigned char nSpellLevel,
        unsigned char nCasterLevel, unsigned long nDelay, int nVisualEffect);
    BOOL SendServerToPlayerCheatDebugMode(BOOL bDebugMode);
    BOOL SendServerToPlayerModule_SaveGameStatus(unsigned char nStatus);
    BOOL SendServerToPlayerLoadBar_StartStallEvent(unsigned long nEvent);
    BOOL SendServerToPlayerLoadBar_UpdateStallEvent(unsigned long nEvent,
                                                    unsigned long nProgress);
    BOOL SendServerToPlayerLoadBar_EndStallEvent(unsigned long nEvent,
                                                 unsigned long nResult);
    BOOL HandlePlayerToServerLevelUpMessage(CSWSPlayer* pPlayer,
                                            unsigned char nMinor);
    BOOL HandlePlayerToServerPlayerDeath(CSWSPlayer* pPlayer,
                                         unsigned char nMinor);
    int HandlePlayerToServerMessage(unsigned long nPlayerId,
                                    unsigned char* pMessage,
                                    unsigned long nSize);
    BOOL HandleServerAdminToServerMessage(unsigned long nPlayerId,
                                          unsigned char* pMessage,
                                          unsigned long nSize);
    BOOL ParseGetString(unsigned char* pString, unsigned long nLength,
                        CExoString& sString, unsigned long nMaxLength);
    BOOL ParseToken(const char* szToken, unsigned char** ppString,
                    unsigned long& nLength, BOOL bPeriod);
    BOOL SendServerToPlayerModule_Loading(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerArea_ClientArea(CSWSPlayer* pPlayer, CSWSArea* pArea,
                                           float fX, float fY, float fZ,
                                           const Vector& vOrientation,
                                           BOOL bPlayerIsNewToModule);
    BOOL SendServerToPlayerSetCustomTokenList(unsigned long nPlayerId);
    BOOL SendServerToPlayerModule_StartStartNewModule();
    BOOL SendServerToPlayerLogin_NeedCharacter(unsigned long nPlayerId);
    BOOL SendServerToPlayerLogin_Confirm(unsigned long nPlayerId);
    BOOL SendServerToPlayerUpdateCharResponse(CSWSPlayer* pPlayer,
                                              unsigned char nResponse,
                                              CResRef resFile);

    enum UpdateCharacterSource
    {
        UPDATE_CHARACTER_LOCAL = 1,
        UPDATE_CHARACTER_MODULE = 4,
        UPDATE_CHARACTER_SERVER_VAULT = 5
    };
    enum UpdateCharacterSelector { UPDATE_CHARACTER_RESPONSE = 4 };
    BOOL SendServerToPlayerCharList(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerPlayModuleCharacterListResponse(
        unsigned long nPlayerId, unsigned long oidPlayer, BOOL bStart);
    BOOL HandlePlayerToServerGuiContainerMessage(CSWSPlayer* pPlayer,
                                                 unsigned char nMinor);
    BOOL HandlePlayerToServerCharacterSheetMessage(CSWSPlayer* pPlayer,
                                                   unsigned char nMinor);
    BOOL HandlePlayerToServerGoldMessage(CSWSPlayer* pPlayer,
                                         unsigned char nMinor);
    BOOL SendServerToPlayerGUICharacterSheet_NotPermitted(
        unsigned long nPlayerId, unsigned long oidCreature);
    int SendServerToPlayerItemScriptAdd(unsigned long nPlayerId,
                                        CSWSArea* pArea, CSWSItem* pItem,
                                        Vector vPosition);
    void AssignCreatureLists(CExoArrayList<unsigned long>* pSource,
                             CExoArrayList<unsigned long>* pDestination);
    BOOL CompareCreatureLists(CExoArrayList<unsigned long>* pFirst,
                              CExoArrayList<unsigned long>* pSecond);
    BOOL CompareVisualEffectLists(CExoArrayList<CLoopingVisualEffect*>* pFirst,
                                  CExoArrayList<CLoopingVisualEffect*>* pSecond);
    void AssignVisualEffectLists(CExoArrayList<CLoopingVisualEffect*>* pDestination,
                                 CExoArrayList<CLoopingVisualEffect*>* pSource);
    BOOL ComputeVisibilityLists(CSWSCreature* pCreature,
                                CSWSPlayerLastUpdateObject* pLastUpdateObject);
    BOOL HandlePlayerToServerChatMessage(CSWSPlayer* pPlayer,
                                         unsigned char nMinor);
    BOOL SendServerToPlayerChatMessage(unsigned char nType,
                                       unsigned long oidSpeaker,
                                       CExoString sMessage,
                                       unsigned long nPlayerId,
                                       const CExoString& sTargetName);

    BOOL SendServerToPlayerChatStrRefMessage(unsigned char nType,
                                             unsigned long oidSpeaker,
                                             unsigned long nStrRef);
    BOOL SendServerToPlayerAIActionPlaySound(unsigned long nPlayerId,
                                             unsigned long oidObject,
                                             CExoString* pSound);
    BOOL SendServerToPlayerQuickChatMessage(unsigned long nPlayerId,
                                            unsigned short nQuickChat);

    unsigned long ReadOBJECTIDServer();
    void WriteOBJECTIDServer(unsigned long oidObject);
    void WriteCExoLocStringServer(CExoLocString& lsString,
                                  unsigned char nGender);

    static BOOL GetLocStringServer(unsigned long nPlayerId,
                                   CExoLocString& lsFirst,
                                   CExoLocString& lsSecond, CExoString& sResult,
                                   unsigned char nGender);
    static BOOL GetLocStringServerTime(unsigned long nPlayerId,
                                       CExoLocString& lsString,
                                       CExoString& sResult, float& fTime,
                                       unsigned char nGender);

    BOOL SendServerToServerAdminMessage(unsigned long nPlayerId,
                                        const CExoString& sMessage);
    void SendServerToServerAdminServerStatus(unsigned long nPlayerId);
    void SendServerToServerAdminPlayerList(unsigned long nPlayerId);
    void SendServerToServerAdminModuleList(unsigned long nPlayerId);

    BOOL SendServerToPlayerAmbientMusicPlay(unsigned long nPlayerId, BOOL bPlay);
    BOOL SendServerToPlayerAmbientMusicSetDelay(unsigned long nPlayerId,
                                                int nDelay);
    BOOL SendServerToPlayerAmbientMusicChangeTrack(unsigned long nPlayerId,
                                                   BOOL bDay, int nTrack,
                                                   BOOL bStreamingMusicForMovie = FALSE);
    BOOL SendServerToPlayerAmbientBattleMusicPlay(unsigned long nPlayerId,
                                                  BOOL bPlay);
    BOOL SendServerToPlayerAmbientBattleMusicChange(unsigned long nPlayerId,
                                                    int nTrack);
    BOOL SendServerToPlayerAmbientSoundLoopPlay(unsigned long nPlayerId,
                                                BOOL bPlay);
    BOOL SendServerToPlayerAmbientSoundLoopChange(unsigned long nPlayerId,
                                                  BOOL bDay, int nTrack);
    BOOL SendServerToPlayerAmbientSoundVolumeChange(unsigned long nPlayerId,
                                                    BOOL bDay, int nVolume);
    BOOL SendServerToPlayerDestroyDeathGUI(unsigned long nPlayerId);
    BOOL SendServerToPlayerMessage(unsigned long nPlayerId, unsigned char nMajor,
                                   unsigned char nMinor, unsigned char* pMessage,
                                   unsigned long nSize);
    BOOL SendServerToPlayerModule_Info(unsigned long nPlayerId);
    BOOL SendServerToPlayerExamineGui_ItemData(CSWSPlayer* pPlayer,
                                               unsigned long oidItem);
    BOOL SendServerToPlayerExamineGui_CreatureData(CSWSPlayer* pPlayer,
                                                   unsigned long oidCreature);
    BOOL SendServerToPlayerExamineGui_PlaceableData(CSWSPlayer* pPlayer,
                                                    unsigned long oidObject);
    BOOL SendServerToPlayerExamineGui_DoorData(CSWSPlayer* pPlayer,
                                               unsigned long oidObject);
    int SendServerToPlayerExamineGui_MineData(CSWSPlayer* pPlayer,
                                              unsigned long oidObject,
                                              CSWSCreature* pCreature,
                                              BOOL bRecoverable);
    BOOL SendServerToPlayerGameObjUpdate_ObjControl(unsigned long nPlayerId,
                                                    unsigned long oidObject);
    BOOL SendServerToPlayerInventory_Drop(unsigned long nPlayerId,
                                          unsigned long oidObject);
    BOOL SendServerToPlayerInventory_DropCancel(unsigned long nPlayerId,
                                                unsigned long oidObject);
    BOOL SendServerToPlayerInventory_EquipCancel(unsigned long nPlayerId,
                                                 unsigned long oidObject,
                                                 unsigned long nInventorySlot);
    BOOL SendServerToPlayerInventory_Pickup(unsigned long nPlayerId,
                                            unsigned long oidObject);
    BOOL SendServerToPlayerInventory_PickupCancel(unsigned long nPlayerId,
                                                  unsigned long oidObject);
    BOOL SendServerToPlayerInventory_Unequip(unsigned long nPlayerId,
                                             unsigned long oidObject, BOOL bInstant,
                                             BOOL bSuppressDraw = FALSE);
    BOOL SendServerToPlayerInventory_UnequipCancel(unsigned long nPlayerId,
                                                   unsigned long oidObject);
    BOOL ComputeGameObjectUpdateForCategory(unsigned long nCategory,
        unsigned long nMessageSizeLimit, CSWSPlayer* pPlayer,
        CSWSObject* pPlayerObject, CGameObjectArray* pObjectArray,
        CSWSPlayerLUOSortedObjectList* pObjects, int nObjectCount);
    CSWSPlayerLUOSortedObjectList* SortObjectsForGameObjectUpdate(
        CSWSPlayer* pPlayer, CSWSObject* pPlayerObject,
        CGameObjectArray* pObjectArray, int* pObjectCount);

    enum { DEFAULT_OBJECT_VISIBLE_DISTANCE = 250 };
    void WriteGameObjUpdate_MajorGUIPanels(CSWSPlayer* pPlayer);

    enum
    {
        GAME_OBJECT_UPDATE_BUFFER_SIZE = 1024,
        GAME_OBJECT_UPDATE_SIZE_LIMIT = 2000
    };
    enum GameObjectUpdateStage
    {
        GAME_OBJECT_STAGE_DELETE_OTHER_AREAS = 0,
        GAME_OBJECT_STAGE_PLAYER = 1,
        GAME_OBJECT_STAGE_MAJOR_GUI = 2,
        GAME_OBJECT_STAGE_COMBAT = 3,
        GAME_OBJECT_STAGE_MINOR_GUI = 4,
        GAME_OBJECT_STAGE_RESERVED_CATEGORY = 6,
        GAME_OBJECT_STAGE_CREATURES = 7,
        GAME_OBJECT_STAGE_PARTY_AI = 8,
        GAME_OBJECT_STAGE_TRIGGERS = 9,
        GAME_OBJECT_STAGE_DOORS = 10,
        GAME_OBJECT_STAGE_ITEMS = 11,
        GAME_OBJECT_STAGE_PLACEABLES = 12,
        GAME_OBJECT_STAGE_AREA_EFFECTS = 13,
        GAME_OBJECT_STAGE_COMPLETE = 14
    };
    void ComputeGameObjectUpdateForObject(CSWSPlayer* pPlayer,
                                          CSWSObject* pPlayerObject,
                                          CGameObjectArray* pObjectArray,
                                          unsigned long oidObject);
    BOOL TestObjectVisible(CSWSObject* pObject, CSWSObject* pPlayerObject);
    unsigned long ComputeUpdateRequired(CSWSPlayer* pPlayer,
        CSWSObject* pObject, CLastUpdateObject* pLastUpdateObject,
        BOOL bPlayerObject);

    enum AppearanceUpdateMask
    {

        APPEARANCE_UPDATE_ALL = 0xFFFFFFFF,
        APPEARANCE_UPDATE_TYPE = 0x0001,
        APPEARANCE_UPDATE_PART0 = 0x0002,
        APPEARANCE_UPDATE_PART1 = 0x0004,
        APPEARANCE_UPDATE_PART2 = 0x0008,
        APPEARANCE_UPDATE_PART3 = 0x0010,
        APPEARANCE_UPDATE_PART4 = 0x0020,
        APPEARANCE_UPDATE_PART5 = 0x0040,
        APPEARANCE_UPDATE_PART6 = 0x0080,
        APPEARANCE_UPDATE_PART7 = 0x0800,
        APPEARANCE_UPDATE_PART8 = 0x1000,
        APPEARANCE_UPDATE_EQUIPMENT = 0x0200,

        APPEARANCE_UPDATE_NAME = 0x0400,
        APPEARANCE_UPDATE_FLAGS = 0x2000,
        APPEARANCE_UPDATE_STATE = 0x4000,
        APPEARANCE_UPDATE_VARIANT = 0x8000
    };
    unsigned long ComputeAppearanceUpdateRequired(CSWSObject* pObject,
        CLastUpdateObject* pLastUpdateObject);
    void WriteGameObjUpdate_UpdateAppearance(CSWSObject* pObject,
        CLastUpdateObject* pLastUpdateObject, unsigned long nAppearanceMask);
    void WriteGameObjUpdate_WriteInventorySlotDelete(CSWSCreature* pCreature,
                                                    unsigned long nSlot);

    enum NewObjectUpdateMask
    {
        NEW_OBJECT_UPDATE_DOOR = 0xFFFFFFF7,
        NEW_OBJECT_UPDATE_ITEM = 0xFFFFFFF3,
        NEW_OBJECT_UPDATE_AREA_EFFECT = 0xFFFFFFFF,
        NEW_OBJECT_UPDATE_TRIGGER = 0xFFFFFFF3,
        NEW_OBJECT_UPDATE_PLACEABLE = 0xFFFFFFF7,
        NEW_OBJECT_UPDATE_CREATURE = 0x00103967
    };
    CLastUpdateObject* CreateNewLastUpdateObject(CSWSPlayer* pPlayer,
        CSWSObject* pObject, unsigned long* pnUpdateMask,
        unsigned long* pnAppearanceMask);
    void TestObjectUpdateDifferences(CSWSPlayer* pPlayer, CSWSObject* pObject,
                                    CLastUpdateObject** ppLastUpdateObject,
                                    unsigned long* pnUpdateMask,
                                    unsigned long* pnAppearanceMask);
    void WriteGameObjUpdate_UpdateObject(CSWSPlayer* pPlayer,
                                        CSWSObject* pObject,
                                        CLastUpdateObject* pLastUpdateObject,
                                        unsigned long nUpdateMask,
                                        unsigned long nAppearanceMask);

    enum ObjectUpdateMask
    {
        OBJECT_UPDATE_LOCATION = 0x00000001,
        OBJECT_UPDATE_ORIENTATION = 0x00000002,
        OBJECT_UPDATE_ANIMATION = 0x00000004,
        OBJECT_UPDATE_VISUAL_EFFECTS = 0x00000008,
        OBJECT_UPDATE_TRAP_STATE = 0x00000010,
        OBJECT_UPDATE_PORTRAIT = 0x00000020,
        OBJECT_UPDATE_AI_STATE = 0x00000040,
        OBJECT_UPDATE_MOVEMENT_RATES = 0x00000100,
        OBJECT_UPDATE_POSITION = 0x00000200,
        OBJECT_UPDATE_HIT_POINTS = 0x00000400,
        OBJECT_UPDATE_DAMAGE_LEVEL = 0x00000800,
        OBJECT_UPDATE_CHARACTER_DETAILS = 0x00001000,
        OBJECT_UPDATE_PARTY_STATE = 0x00004000,
        OBJECT_UPDATE_PERCEPTION = 0x00008000,
        OBJECT_UPDATE_NAME = 0x00010000,
        OBJECT_UPDATE_ASSOCIATE_STATE = 0x00020000,
        OBJECT_UPDATE_AREA = 0x00040000,
        OBJECT_UPDATE_FORCE_POINTS = 0x00080000,
        OBJECT_UPDATE_CORPSE = 0x00100000,
        OBJECT_UPDATE_NEW_PARTY_OBJECT = 0x00056660
    };
    void TestPartyObjectUpdateDifferences(CSWSPlayer* pPlayer,
        CSWSCreature* pCreature, CLastUpdatePartyObject** ppLastUpdateObject,
        unsigned long* pnUpdateMask);
    void StoreValuesInLastUpdatePartyObject(CSWSCreature* pPlayerCreature,
        CLastUpdatePartyObject* pLastUpdateObject, CSWSCreature* pCreature,
        unsigned long nUpdateMask);
    void DeleteLastUpdateObjectsForObject(CSWSPlayer* pPlayer,
                                         unsigned long oidObject);
    void StoreValuesInLastUpdateObject(CSWSPlayer* pPlayer,
                                      CLastUpdateObject* pLastUpdateObject,
                                      CSWSObject* pObject,
                                      unsigned long nUpdateMask,
                                      unsigned long nAppearanceMask);
    BOOL SendServerToPlayerGameObjUpdate(CSWSPlayer* pPlayer,
                                         unsigned long oidObject);
    BOOL SendServerToPlayerGameObjUpdate(CSWSPlayer* pPlayer);
    void DeleteLastUpdateObjectsInOtherAreas(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerCheatNasty(unsigned long nPlayerId,
                                      unsigned long oidObject);
    BOOL SendServerPlayerItemUpdate_DestroyItem(CSWSPlayer* pPlayer,
                                                unsigned long oidItem);
    BOOL SendServerToPlayerPlayerList_Delete(unsigned long nPlayerId,
                                             CSWSPlayer* pPlayer);
    void UpdateLastUpdateInventory(CSWSPlayer* pPlayer, unsigned long nSlot);
    BOOL SendServerToPlayerInventory_LearnScroll(unsigned long nPlayerId,
                                                 unsigned long oidItem,
                                                 unsigned char nMinor);
    BOOL SendServerToPlayerShutDownServer(unsigned long nPlayerId,
                                          unsigned long nReason);
    BOOL SendServerToPlayerModule_DumpPlayer(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerChat_StrRef(unsigned long nPlayerId,
                                       unsigned long oidSpeaker,
                                       unsigned char nMinor,
                                       unsigned long nStrRef);
    BOOL SendServerToPlayerQuickChat(unsigned long nPlayerId,
                                     unsigned long oidSpeaker,
                                     unsigned short nQuickChat);

    void UpdateLastUpdateObject(CSWSPlayer* pPlayer, CSWSObject* pObject,
                               CLastUpdateObject* pLastUpdateObject,
                               unsigned long nUpdateMask);
    void WriteGameObjUpdate_PlayerUpdate(CSWSPlayer* pPlayer,
        CSWSPlayerLastUpdateObject* pPlayerUpdate,
        CLastUpdateObject* pObjectUpdate, unsigned long nUpdateMask);
    void UpdateLastUpdateObjectAppearance(CSWSObject* pObject,
                                         CLastUpdateObject* pLastUpdateObject,
                                         unsigned long nAppearanceMask);
    void AddDoorAppearanceToMessage(CSWSDoor* pDoor);
    void AddPlaceableAppearanceToMessage(CSWSPlaceable* pPlaceable);
    void AddAreaOfEffectObjectToMessage(
        CSWSAreaOfEffectObject* pAreaOfEffectObject);
    void AddActiveItemPropertiesToMessage(CSWSItem* pItem,
                                          CSWSCreature* pCreature);
    void AddItemAppearanceToMessage(CSWSItem* pItem);
    BOOL ComputeInventoryUpdateRequired(CSWSPlayer* pPlayer,
                                        unsigned long nSlot);
    unsigned short ComputeLastUpdate_GuiSkills(CSWSCreature* pCreature);
    BOOL ComputeLastUpdate_GuiKnownSpells(CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);
    void TestPlayerUpdateDifferences(CSWSPlayer* pPlayer,
        CSWSPlayerLastUpdateObject* pPlayerLastUpdate,
        CLastUpdateObject* pLastUpdateObject, unsigned long& nUpdateMask);
    void StoreValuesInLastPlayerUpdateObject(CSWSPlayer* pPlayer,
        CSWSPlayerLastUpdateObject* pPlayerLastUpdate,
        CLastUpdateObject* pLastUpdateObject, unsigned long nUpdateMask);
    void UpdateLastUpdateVisibilityList(CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);

    enum PlayerUpdateMask
    {
        PLAYER_UPDATE_ALL = 0xFFFFFFFF,
        PLAYER_UPDATE_CHARACTER = 0x00000001,
        PLAYER_UPDATE_GUI_SKILLS = 0x00000002,
        PLAYER_UPDATE_GUI_FEATS = 0x00000004,
        PLAYER_UPDATE_STATE = 0x00000008,
        PLAYER_UPDATE_KNOWN_SPELLS = 0x00000010,
        PLAYER_UPDATE_RESERVED_SPELL_LISTS = 0x00000020,
        PLAYER_UPDATE_KNOWN_SPELL_USES = 0x00000040,
        PLAYER_UPDATE_RESERVED_CLASS_SPELL_MASKS = 0x00000080,
        PLAYER_UPDATE_ACTION_QUEUE = 0x00000100,
        PLAYER_UPDATE_HIT_POINTS = 0x00000200,
        PLAYER_UPDATE_ABILITIES = 0x00000800,
        PLAYER_UPDATE_VISIBILITY = 0x00002000,
        PLAYER_UPDATE_SPELL_LIKE_ABILITIES = 0x00004000,
        PLAYER_UPDATE_SKILLS = 0x00008000,
        PLAYER_UPDATE_PORTRAIT = 0x00010000,
        PLAYER_UPDATE_FORCE_POINTS = 0x00020000
    };
    BOOL ComputeLastUpdate_GuiFeats(CSWSCreature* pCreature,
                                  CSWSPlayerLastUpdateObject* pLastUpdate);

    int ComputeLastUpdate_CompareSpellLikeAbility(
        CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);
    void ComputeLastUpdate_WriteSpellLikeAbility(CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);

    enum PlayerFeatUpdate
    {
        PLAYER_FEAT_ADD = 'A', PLAYER_FEAT_DELETE = 'D',
        PLAYER_BONUS_FEAT_ADD = 'B', PLAYER_BONUS_FEAT_DELETE = 'X'
    };
    enum PlayerActionUpdate
    {
        PLAYER_ACTION_ADD = 'A', PLAYER_ACTION_DELETE = 'D',
        PLAYER_ACTION_SPELL = 'S'
    };
    enum SpellLikeAbilityUpdate
    {
        SPELL_LIKE_ABILITY_SIZE = 'S', SPELL_LIKE_ABILITY_UPDATE = 'U'
    };
    enum { PLAYER_SPELL_USES_LEVEL_ZERO = 1 };
    void ComputeLastUpdate_StoreUpdateSpellLikeAbility(
        CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);
    BOOL ComputeLastUpdate_GuiKnownSpellUses(
        CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);

    enum PlayerStateMask
    {
        PLAYER_STATE_DETECT = 0x0001,
        PLAYER_STATE_STEALTH = 0x0002,
        PLAYER_STATE_ASSOCIATE_1 = 0x0004,
        PLAYER_STATE_ASSOCIATE_2 = 0x0008,
        PLAYER_STATE_ASSOCIATE_3 = 0x0010,
        PLAYER_STATE_ASSOCIATE_5 = 0x0020,
        PLAYER_STATE_ASSOCIATE_6 = 0x0040,
        PLAYER_STATE_CREATURE_8E8 = 0x0080,
        PLAYER_STATE_SPECIAL_WALK = 0x0100,
        PLAYER_STATE_ASSOCIATE_4 = 0x0200,
        PLAYER_STATE_DISGUISED = 0x0400,
        PLAYER_STATE_CREATURE_E8 = 0x0800,
        PLAYER_STATE_CREATURE_384 = 0x1000
    };
    unsigned short ComputeLastUpdate_PlayerState(CSWSCreature* pCreature);

    enum GameObjectUpdateCategory
    {
        GAME_OBJECT_CATEGORY_PLAYER = 0,
        GAME_OBJECT_CATEGORY_CREATURE_COMBAT = 1,

        GAME_OBJECT_CATEGORY_RESERVED_3 = 3,
        GAME_OBJECT_CATEGORY_CREATURE = 4,
        GAME_OBJECT_CATEGORY_TRIGGER = 5,
        GAME_OBJECT_CATEGORY_DOOR = 6,
        GAME_OBJECT_CATEGORY_ITEM = 7,
        GAME_OBJECT_CATEGORY_PLACEABLE = 8,
        GAME_OBJECT_CATEGORY_AREA_OF_EFFECT = 9,
        GAME_OBJECT_CATEGORY_NONE = 0xFF
    };
    unsigned long SelectCategoryForGameObject(CGameObject* pGameObject,
        CSWSObject* pPlayerObject);
    unsigned char ComputeLastUpdate_AssociateState(CSWSCreature* pCreature);
    BOOL ComputeLastUpdate_ActionQueue(
        CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);
    void UpdateLastUpdateActionQueue(
        CSWSCreature* pCreature,
        CSWSPlayerLastUpdateObject* pLastUpdateObject);
    void WriteGameObjUpdate_WriteInventorySlotAdd(CSWSCreature* pCreature,
                                                  CSWSItem* pItem,
                                                  unsigned long nSlot);
    BOOL SendServerToPlayerUpdateActiveItemProperties(CSWSPlayer* pPlayer,
                                                      unsigned long oidItem,
                                                      unsigned char nProperty,
                                                      unsigned char nMask,
                                                      unsigned char* pValues);
    BOOL SendServerToPlayerVoiceChat_Play(CSWSPlayer* pPlayer,
                                          unsigned long oidObject,
                                          unsigned char nVolume);
    int SendServerToPlayerGuiContainerObject_Open(CSWSPlayer* pPlayer,
                                                  unsigned long oidObject,
                                                  BOOL bOpen);
    BOOL SendServerToPlayerJournalAddWorld(CSWSPlayer* pPlayer, int nIndex,
                                           const CExoString& sText,
                                           const CExoString& sTag,
                                           unsigned long nCalendarDay,
                                           unsigned long nTimeOfDay);
    BOOL SendServerToPlayerJournalAddWorldStrref(CSWSPlayer* pPlayer,
                                                 unsigned long nIndex,
                                                 unsigned long nTitleStrRef,
                                                 unsigned long nTextStrRef,
                                                 unsigned long nTagStrRef);
    BOOL SendServerToPlayerJournalDeleteWorld(CSWSPlayer* pPlayer, int nIndex);
    BOOL SendServerToPlayerJournalDeleteWorldStrref(CSWSPlayer* pPlayer,
                                                    unsigned long nStrRef);
    BOOL SendServerToPlayerJournalDeleteWorldAll(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerJournalFullUpdateNotNeeded(CSWSPlayer* pPlayer,
                                                      BOOL bFullUpdate);
    BOOL SendServerToPlayerJournalUpdated(CSWSPlayer* pPlayer, BOOL bAdded,
                                          BOOL bCompleted,
                                          CExoLocString& lsJournalEntry);
    BOOL SendServerToPlayerModuleUpdate_Time(
        CSWSPlayer* pPlayer, unsigned char nUpdateMask,
        unsigned long nYear, unsigned long nDayOfMonth,
        unsigned long nMonth, unsigned long nHour, unsigned char nTimeOfDayState,
        unsigned long nTimeOfDayTime);
    BOOL SendServerToPlayerMapPinEnabled(CSWSPlayer* pPlayer,
                                         unsigned long oidMapPin, BOOL bEnabled);
    BOOL SendServerToPlayerGuiTimingEvent(CSWSPlayer* pPlayer, BOOL bStarted,
                                          unsigned char nEventType,
                                          unsigned long nEventId);
    BOOL SendServerToPlayerCamera_ChangeLocation(CSWSPlayer* pPlayer,
                                                 int nUpdateMask, float fX,
                                                 float fY, float fZ, int nMode);
    BOOL SendServerToPlayerCamera_SetMode(CSWSPlayer* pPlayer,
                                          unsigned char nMode);
    BOOL SendServerToPlayerLogin_CharacterQuery(CSWSPlayer* pPlayer,
                                                unsigned char& nClassCount,
                                                int* pnClasses,
                                                unsigned char* pnClassLevels,
                                                unsigned long& nExperience);
    BOOL SendServerToPlayerModule_ExportReply(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerModule_EndStartNewModule(BOOL bSuccess);
    BOOL SendServerToPlayerArea_Weather(CSWSPlayer* pPlayer,
                                        unsigned char nWeather, BOOL bEnabled,
                                        unsigned char nChanceRain);
    BOOL SendServerToPlayerPopUpGUIPanel(unsigned long oidPC, int nGUIPanel,
                                         int bRespawnButtonEnabled,
                                         int bWaitForHelpButtonEnabled,
                                         int nHelpStringReference,
                                         const CExoString& sHelpString);
    BOOL HasValidString(CExoLocString& lsString, unsigned char nGender);

    void WriteGameObjUpdate_WorkRemaining(CSWSObject* pObject, CSWSArea* pArea,
                                          int nStagesCompleted, int nCompleteStage);
    void WriteRepositoryUpdate(CSWSPlayer* pPlayer, CSWSObject* pObject,
                                CItemRepository* pRepository,
                                CSWSPlayerLUOInventory* pLastUpdateInventory,
                                unsigned char nList, char nGUI);
    int ComputeGameObjectUpdateForYourself(CSWSPlayer* pPlayer, CSWSObject* pObject, CGameObjectArray* pGameObjectArray, unsigned long oidObject);
    BOOL ComputeLastUpdate_GuiMemorizedSpells(CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pPlayerLastUpdateObject);
    BOOL ComputeLastUpdate_GuiNumberMemorizedSpells(CSWSCreature* pCreature, CSWSPlayerLastUpdateObject* pPlayerLastUpdateObject);
    BOOL ComputeRepositoryUpdateRequired(CSWSPlayer* pPlayer, CExoLinkedListNode* pRepositoryNode, CExoLinkedListNode* pLastUpdateNode);
    BOOL HandlePlayerToServerGroupInputWalkToWaypoint(CSWSPlayer* pPlayer, CSWSCreature* pCreature, unsigned long oidArea, float fPositionX, float fPositionY, float fPositionZ, unsigned char nMovementRate, int bRun, int bUsePath, unsigned long oidTarget);
    int HandlePlayerToServerServerChatMessage(CSWSPlayer* pPlayer, unsigned char nMinor);
    BOOL ParseGetBool(unsigned char* pString, unsigned long nLength, int& bValue);
    BOOL SendPlayerToServerGuiInventory_Status(CSWSPlayer* pPlayer, int nStatus);
    BOOL SendServerToPlayerCheatPonyRide(unsigned long oidObject, unsigned long oidTarget);
    BOOL SendServerToPlayerCheatRainOfCows(unsigned long oidObject, unsigned long oidTarget);
    BOOL SendServerToPlayerCombatRoundStarted(CSWSPlayer* pPlayer);
    BOOL SendServerToPlayerDialogClose(unsigned long oidObject);
    BOOL SendServerToPlayerDialogEntry(unsigned long nPlayerId, unsigned long oidTarget, unsigned long oidSpeaker, unsigned long oidListener, unsigned long oidCamera, unsigned char nGender, CExoLocString& sText, unsigned long nAnimations, unsigned long* pAnimationObjects, unsigned short* pAnimations, unsigned long nCameraAngle, int nCameraId, float fCameraHeight, float fTargetHeight, unsigned long oidCameraTarget, unsigned short nCameraAnimation, float fFieldOfView, unsigned char nFadeType, Vector vFadeColor, float fFadeDelay, float fFadeLength);
    int SendServerToPlayerDialogModels(unsigned long oidPlayer, unsigned long nModels, unsigned long* pObjectIds, CResRef* pModels, const CResRef& cCameraModel);
    BOOL SendServerToPlayerDialogReplies(unsigned long oidPlayer, unsigned long oidSpeaker, unsigned char nComputerType, CExoLocString* psText, unsigned long* pnReplyIndex, unsigned long* poidListener, unsigned long* pnCameraAngle, int* pnCameraId, float* pfCameraHeight, float* pfTargetHeight, unsigned long* pnWaitFlags, unsigned short* pnCameraAnimation, float* pfFieldOfView, unsigned char* pnFadeType, Vector* pvFadeColor, float* pfFadeDelay, float* pfFadeLength, unsigned long nEntries, unsigned long nReplies, unsigned long nReplyContext, unsigned long* pnAnimations, unsigned long** ppnAnimationIDs, unsigned short** ppnAnimationFlags, BOOL bEndOfDialog);
    BOOL SendServerToPlayerDialogReplyChosen(unsigned long oidSpeaker, unsigned long nReply, unsigned long nReplyCount, CExoLocString& sText, unsigned long nSound, unsigned char nFlags, BOOL bSelected);
    BOOL SendServerToPlayerInventory_ConfirmDrop(unsigned long oidObject, unsigned long oidTarget);
    BOOL SendServerToPlayerInventory_Equip(unsigned long nPlayerId, unsigned long oidObject, unsigned long nInventorySlot, BOOL bInstant);
    BOOL SendServerToPlayerJournalSetQuestPicture(CSWSPlayer* pPlayer, const CExoString& sTag, int nPicture);
    BOOL SendServerToPlayerLogin_Fail(unsigned long oidObject, unsigned long oidTarget);
    BOOL SendServerToPlayerModule_EndGame(unsigned long oidObject, const CExoString& sString);
    BOOL SendServerToPlayerParty_Invite(unsigned long oidObject, unsigned long oidTarget);
};

class CResRef;
class CSWCCreature;
class CSWCItem;
class CSWCObject;
class Vector;
#include "exobase.h"
#include "exoresman.h"
#include "math3d.h"

extern BOOL g_bLoggedIn;

class CSWCLevelUpStats;

class CSWCMessage : public CSWMessage
{
public:

    enum CreatureUpdateMask
    {
        CREATURE_UPDATE_POSITION = 0x00001,
        CREATURE_UPDATE_ORIENTATION = 0x00002,
        CREATURE_UPDATE_ANIMATION = 0x00004,
        CREATURE_UPDATE_VISUAL_EFFECTS = 0x00008,
        CREATURE_UPDATE_PORTRAIT = 0x00020,
        CREATURE_UPDATE_COMBAT_STATE = 0x00040,
        CREATURE_UPDATE_SPEED = 0x00100,
        CREATURE_UPDATE_COARSE_POSITION = 0x00200,
        CREATURE_UPDATE_HIT_POINTS = 0x00400,
        CREATURE_UPDATE_STATS_BYTE = 0x00800,
        CREATURE_UPDATE_CLASSES = 0x01000,
        CREATURE_UPDATE_SCENE = 0x02000,
        CREATURE_UPDATE_PARTY_STATUS = 0x04000,
        CREATURE_UPDATE_PERCEPTION = 0x08000,
        CREATURE_UPDATE_NAMES = 0x10000,
        CREATURE_UPDATE_STATES = 0x20000,
        CREATURE_UPDATE_AREA = 0x40000,
        CREATURE_UPDATE_FORCE_POINTS = 0x80000
    };

    enum QuickbarActionSelector
    {
        QUICKBAR_ACTION_COMPOSITE = 2,
        QUICKBAR_ACTION_INTEGER_3 = 3,
        QUICKBAR_ACTION_INTEGER_4 = 4,
        QUICKBAR_ACTION_INTEGER_8 = 8,
        QUICKBAR_ACTION_INTEGER_10 = 10,
        QUICKBAR_ACTION_STRINGS = 18,
        QUICKBAR_ACTION_INTEGER_37 = 37,
        QUICKBAR_ACTION_INTEGER_42 = 42,
        QUICKBAR_ACTION_DWORD_BYTE = 44
    };

    enum { QUICKBAR_BUTTON_COUNT = 36 };

    enum DoorUpdateMask { DOOR_UPDATE_FLAGS = 0x10 };

    enum PlaceableUpdateMask { PLACEABLE_UPDATE_FLAGS = 0x10 };

    enum GenericObjectUpdateMask
    {
        GENERIC_OBJECT_UPDATE_POSITION = 0x01,
        GENERIC_OBJECT_UPDATE_ORIENTATION = 0x02,
        GENERIC_OBJECT_UPDATE_ANIMATION = 0x04,
        GENERIC_OBJECT_UPDATE_VISUAL_EFFECTS = 0x08,
        GENERIC_OBJECT_UPDATE_PORTRAIT = 0x20
    };

    enum { MODULE_COMMAND_PREFIX = 's' };

    enum SafeProjectileWeaponHand
    {
        SAFE_PROJECTILE_HAND_RIGHT = 0,
        SAFE_PROJECTILE_HAND_LEFT = 1,
        SAFE_PROJECTILE_HAND_CREATURE = 2
    };

    enum ControlObjectMessage
    {
        CONTROL_OBJECT_ACK_MAJOR = 14,
        CONTROL_OBJECT_ACK_MINOR = 2
    };

    enum GameObjectUpdateSelector
    {
        GAME_OBJECT_UPDATE_RECORDS = 1,
        GAME_OBJECT_UPDATE_CONTROL_OBJECT = 2,
        GAME_OBJECT_UPDATE_VISUAL_EFFECT = 3,
        GAME_OBJECT_UPDATE_STRIP_EQUIPPED_ITEMS = 6,
        GAME_OBJECT_UPDATE_DESTROY_ITEM = 7,
        GAME_OBJECT_UPDATE_ADD_ITEM_SCRIPT = 8
    };

    CSWCMessage();

    enum LoginSelector
    {
        LOGIN_ACCEPTED = 5,
        LOGIN_ACKNOWLEDGED = 6,
        LOGIN_PLAYER_RECORDS = 10,
        LOGIN_END_LOAD_BAR = 16,
        LOGIN_CHARACTER_REPLY = 18
    };

    enum { LOGIN_PLAYER_CAPACITY = 2 };
    ~CSWCMessage();
    int HandleServerToPlayerGuiInventory(unsigned char nMinor);
    int HandleServerToPlayerGuiContainerObjectMessage(unsigned char nMinor);
    BOOL HandleServerToPlayerJournalMessage_AddWorldStrref();
    BOOL HandleServerToPlayerJournalMessage_DeleteWorldAll();
    BOOL HandleServerToPlayerModule_EndStartNewModule();
    BOOL HandleServerToPlayerSafeProjectile(unsigned char nMinor);
    BOOL HandleServerToPlayerSafeProjectileSpell();
    int HandleServerToPlayerSafeProjectileProjectile();
    unsigned long ReadOBJECTIDClient();

    void WriteOBJECTIDClient(unsigned long oidObject);
    BOOL HandleServerToPlayerAreaOfEffectUpdate_Add();
    BOOL HandleServerToPlayerAreaOfEffectUpdate_Delete();
    BOOL HandleServerToPlayerAreaOfEffectUpdate_Update(
        unsigned long oidObject, unsigned long nUpdateMask);
    BOOL HandleServerToPlayerCreatureUpdate_Add();
    BOOL HandleServerToPlayerCreatureUpdate_Appearance();
    void SetGuiSkillRank(CSWCCreature* pCreature, unsigned short nSkillFlags,
                         unsigned short nSkillMask, unsigned short nSkill);
    BOOL HandleServerToPlayerCreatureUpdate_Delete();
    BOOL HandleServerToPlayerCreatureUpdate_Update(unsigned long oidObject,
                                                   unsigned long nUpdateMask);
    BOOL HandleServerToPlayerCreatureUpdate_StripEquippedItems();
    BOOL HandleServerToPlayerDoorUpdate_Add();
    BOOL HandleServerToPlayerDoorUpdate_Delete();
    BOOL HandleServerToPlayerDoorUpdate_Update(unsigned long oidObject,
                                               unsigned long nUpdateMask);
    BOOL HandleServerToPlayerGenericObjectUpdate_Update(
        unsigned long oidObject, unsigned long nUpdateMask);
    BOOL HandleServerToPlayerItemUpdate_Add(int nMode, CSWCItem** ppItem);
    CSWCItem* CreateItem(unsigned long nBaseItem, unsigned char nVariation,
                         char cPrefix);
    BOOL HandleServerToPlayerItemUpdate_Delete();
    BOOL HandleServerToPlayerItemUpdate_Update(unsigned long oidObject,
                                               unsigned long nUpdateMask);
    BOOL HandleServerToPlayerModule_StartStartNewModule();
    BOOL HandleServerToPlayerPlaceableUpdate_Add();
    BOOL HandleServerToPlayerPlaceableUpdate_Delete();
    BOOL HandleServerToPlayerPlaceableUpdate_Update(unsigned long oidObject,
                                                    unsigned long nUpdateMask);
    BOOL HandleServerToPlayerSoundObject_Play();
    BOOL HandleServerToPlayerSoundObject_Stop();
    BOOL HandleServerToPlayerSoundObject_ChangePosition();
    BOOL HandleServerToPlayerSound(unsigned char nMinor);
    BOOL HandleServerToPlayerTriggerUpdate_Add();
    BOOL HandleServerToPlayerTriggerUpdate_Delete();
    BOOL HandleServerToPlayerTriggerUpdate_Update(unsigned long oidObject,
                                                  unsigned long nUpdateMask);
    BOOL HandleServerToPlayerUpdate_Add();
    BOOL HandleServerToPlayerUpdate_Appearance();
    BOOL HandleServerToPlayerUpdate_Delete();
    BOOL HandleServerToPlayerUpdate_Update();

    BOOL HandleServerToPlayerSaveLoad(unsigned char nMinor);
    BOOL HandleServerToPlayerLevelUpMessage(unsigned char nMinor);
    BOOL HandleServerToPlayerGuiInfoPopupMessage(unsigned char nMinor);
    BOOL HandleServerToPlayerGUICharacterSheet(unsigned char nMinor);

    enum CheatSelector
    {
        CHEAT_DO_NASTY = 11,
        CHEAT_PONY_RIDE = 12,
        CHEAT_DEBUG_MODE = 21
    };
    BOOL HandleServerToPlayerCheatMessage(unsigned char nMinor);
    BOOL HandleServerToPlayerCheat_DoNasty();
    BOOL HandleServerToPlayerCheat_PonyRide();
    BOOL HandleServerToPlayerCheat_DebugMode();
    BOOL HandleServerToPlayerGuiQuickbar(unsigned char nMinor);
    BOOL HandleServerToPlayerGuiQuickbar_SetButton(unsigned char nButton,
                                                   BOOL bClear);
    BOOL HandleServerToPlayerGuiTimingEvent(unsigned char nMinor);
    BOOL HandleServerToPlayerGuiTimingEvent_Info();
    BOOL HandleServerToPlayerEndGame();
    BOOL HandleServerToPlayerVoiceChatMessage(unsigned char nMinor);
    BOOL HandleServerToPlayerCombatRound(unsigned char nMinor);
    BOOL HandleServerToPlayerMapPin(unsigned char nMinor);
    BOOL HandleServerToPlayerMapPinEnabled();
    BOOL HandleServerToPlayerMapPinReferenceNumber();
    BOOL HandleServerToPlayerJournalMessage_DeleteWorld();
    BOOL HandleServerToPlayerJournalMessage_DeleteWorldStrref();
    BOOL HandleServerToPlayerJournalMessage_RemoveQuest();
    BOOL HandleServerToPlayerJournalMessage_SetQuestPicture();
    BOOL HandleServerToPlayerJournalMessage_AddWorld();
    BOOL HandleServerToPlayerItemUpdate_DestroyItem();
    BOOL HandleServerToPlayerJournalMessage(unsigned char nMinor);
    BOOL HandleServerToPlayerJournalMessage_AddQuest();
    BOOL HandleServerToPlayerJournalMessage_FullQuestUpdate();
    BOOL HandleServerToPlayerJournalMessage_Updated();
    CExoString ReadCExoLocStringClient(CResRef& cResRef, float* pfLength);
    CExoString ReadCExoLocStringClient();
    BOOL HandleServerToPlayerAmbientMusicPlay();
    BOOL HandleServerToPlayerAmbientMusicSetDelay();
    BOOL HandleServerToPlayerAmbientMusicChangeTrack();
    BOOL HandleServerToPlayerAmbientBattleMusicPlay();
    BOOL HandleServerToPlayerAmbientBattleMusicChange();
    BOOL HandleServerToPlayerAmbientSoundLoopPlay();
    BOOL HandleServerToPlayerAmbientSoundLoopChange();
    BOOL HandleServerToPlayerAmbientSoundVolume();
    BOOL HandleServerToPlayerAmbient(unsigned char nMinor);
    BOOL HandlePlayerToServerShutDownServer(unsigned char nMinor);
    BOOL HandleServerToPlayerUpdate_GuiElements();
    BOOL HandleServerToPlayerUpdate_GuiRepository(BOOL bBank);
    BOOL HandleServerToPlayerUpdate_GuiContainer();
    BOOL HandleServerToPlayerUpdate_GuiInventory();
    BOOL HandleServerToPlayerUpdate_GuiQuickbarItemUseCount();
    BOOL HandleServerToPlayerUpdate_CharacterSheet();
    BOOL HandleServerToPlayerGameObjectUpdate(unsigned char nMinor);
    BOOL HandleServerToPlayerCreatureUpdate_ControlObject(
        unsigned long oidObject);
    BOOL HandleServerToPlayerCreatureUpdate_VisEffect();
    BOOL HandleServerToPlayerItemScript_Add();
    BOOL HandleServerToPlayerUpdate_PlayerInfo();
    BOOL HandleServerToPlayerUpdate_WorkRemaining();
    BOOL HandleServerToPlayerSetCustomToken(unsigned char nMinor);
    int GetSingleCustomTokenStringPart(int nToken, unsigned long nStrRef,
                                       CExoString& sResult);
    int HandleServerToPlayerCamera(unsigned char);
    int HandleServerToPlayerArea(unsigned char);
    int HandleServerToPlayerUpdateVisualEffects(CSWCObject*);
    int HandleServerToPlayerInventory(unsigned char);
    int HandleServerToPlayerActiveItemProperties(unsigned long);
    BOOL HandleServerToPlayerItemAppearance(unsigned long*, unsigned char*,
                                            unsigned char*, unsigned char*);
    int HandleServerToPlayerLogin(unsigned char);
    int HandleServerToPlayerLoadBar(unsigned char);
    int HandleServerToPlayerParty(unsigned char);
    BOOL HandleServerToPlayerServerStatus(unsigned char);
    int HandleServerToPlayerActiveItemPropertyUpdate(unsigned char);
    BOOL HandleServerToPlayerModuleUpdate_Time();
    BOOL HandleServerToPlayerSaveGameStatus();
    BOOL HandleServerToPlayerDebugInfo_Item(unsigned long);
    BOOL HandleServerToPlayerDebugInfo_Placeable(unsigned long);
    int HandleServerToPlayerPopUpGUIPanel(unsigned char);
    BOOL HandleServerToPlayerCharacterDownload(unsigned char);
    int HandleServerToPlayerChat(unsigned char);
    int HandleServerToPlayerCCMessage(unsigned char);
    int HandleServerToPlayerExportReply();
    BOOL HandleServerToPlayerDebugInfo_Creature(unsigned long);
    int HandleServerToPlayerPlayerList(unsigned char);
    BOOL HandleServerToPlayerDebugInfo(unsigned char);
    int HandleServerToPlayerModule(unsigned char);
    int HandleServerToPlayerMessage(unsigned char*, unsigned long);
    BOOL SendPlayerToServerMessage(unsigned char nMajor, unsigned char nMinor,
                                   unsigned char* pData, unsigned long nSize);
    BOOL SendPlayerToServerJournalMessage_QuestScreenOpen();
    BOOL SendPlayerToServerInput_AbortDriveControl();
    BOOL SendPlayerToServerModule_ModuleLoaded();
#ifdef _XBOX
    BOOL SendPlayerToServerModule_SaveGame(unsigned long nSlot,
                                           const CExoString& sName);

    BOOL SendPlayerToServerModule_SaveGame(unsigned long nSlot,
                                           const CExoString& sName,
                                           const CExoString& sPath);
#else
    BOOL SendPlayerToServerModule_SaveGame(unsigned long nSlot,
                                           const CExoString& sName,
                                           const CExoString& sPath);
#endif
    BOOL SendPlayerToServerModule_LoadGame(unsigned long nSlot,
                                           const CExoString& sName,
                                           const CExoString& sPath);
    BOOL SendPlayerToServerParty_Action(unsigned long oidTarget, int nAction);
    BOOL SendPlayerToServerStatus_RequestStatus();
    int SendPlayerToServerGuiContainer_Close(unsigned long oidContainer,
                                             BOOL bTakeAll);
    BOOL SendPlayerToServerInput_CastSpell(unsigned long nSpell,
                                           unsigned char nMultiClass,
                                           unsigned char nDomainLevel,
                                           unsigned char nMetaMagic, BOOL bCheat,
                                           const Vector& vTarget,
                                           unsigned long oidTarget);
    BOOL SendPlayerToServerInput_TogglePauseRequest();
    int SendPlayerToServerInput_GiveItem(unsigned long oidItem,
                                         unsigned long oidTarget,
                                         unsigned long oidOwner, int nStack);
    BOOL SendPlayerToServerArea_AreaLoaded();
    BOOL SendPlayerToServerCheat_Resurrect();
    BOOL SendPlayerToServerCheat_Invulnerability();
    BOOL SendPlayerToServerGuiInventory_Status(int nStatus);
    BOOL SendPlayerToServerInput_Attack(unsigned long oidTarget,
                                        unsigned short nAction);
    BOOL SendPlayerToServerInput_UseSkill(unsigned char nSkill,
                                          unsigned char nUseType,
                                          unsigned long oidTarget,
                                          const Vector& vTarget);
    BOOL SendPlayerToServerInput_UseItem(unsigned long oidItem,
                                         unsigned char nPropertyIndex,
                                         unsigned char nSubIndex,
                                         unsigned long oidTarget,
                                         const Vector& vTarget);
    BOOL SendPlayerToServerInput_UseObject(unsigned long oidObject);
    BOOL SendPlayerToServerInput_ChangeDoorState(unsigned long oidDoor, unsigned short nState);
    BOOL SendPlayerToServerInput_UnlockObject(unsigned long oidObject, unsigned long oidKey);
    int SendPlayerToServerInput_SwitchWeapons(unsigned long oidCreature, int nWeaponSet);
    int SendPlayerToServerInput_DoorSaber(unsigned long oidDoor);
    BOOL SendPlayerToServerInput_Dialog(unsigned long oidObject);
    BOOL SendPlayerToServerInventory_Equip(unsigned long oidItem, unsigned long nSlot);
#ifdef _XBOX
    BOOL SendPlayerToServerInventory_Unequip(unsigned long oidItem, unsigned long oidRepository);
#endif
    BOOL SendPlayerToServerLogin_LoginLocalCharacter(unsigned char* pData,
                                                     unsigned long nSize,
                                                     BOOL bNewCharacter);
    BOOL SendPlayerToServerLogin_LoginIFOCharacter();
    BOOL SendPlayerToServerLogin_LoginLocalCharacter(const CResRef& cResRef,
                                                     BOOL bNewCharacter);
    BOOL SendPlayerToServer_LevelUp(CSWCLevelUpStats* pOldStats,
                                    CSWCLevelUpStats* pNewStats);
    BOOL SendPlayerToServerCheat_CastSpell(unsigned long nSpellId, const Vector& vTarget, unsigned long oidTarget);
    BOOL SendPlayerToServerCheat_Kill(unsigned long oidTarget, unsigned long oidKiller);
    BOOL SendPlayerToServerCheat_MoveToArea(const CExoString& sArea, const Vector& vPosition);
    BOOL SendPlayerToServerCheat_PlayerPathfindRule(unsigned char nRule);
    BOOL SendPlayerToServerCheat_RunScript(const CExoString& sScript);
    BOOL SendPlayerToServerCheat_SummonNasty(unsigned long oidArea, unsigned char nCount, const CResRef& cResRef);
    BOOL SendPlayerToServerCheat_ToggleCombatDebugging(int bEnable);
    BOOL SendPlayerToServerCheat_ToggleMovementSpeedDebugging(int bEnable);
    BOOL SendPlayerToServerChat_Party(const CExoString& sMessage);
    BOOL SendPlayerToServerChat_Shout(const CExoString& sMessage);
    BOOL SendPlayerToServerChat_Talk(const CExoString& sMessage);
    BOOL SendPlayerToServerChat_Tell(unsigned long nPlayerId, const CExoString& sMessage);
    BOOL SendPlayerToServerChat_TellName(const CExoString& sName, const CExoString& sMessage);
    BOOL SendPlayerToServerChat_Whisper(const CExoString& sMessage);
    BOOL SendPlayerToServerCheat_DebugMode(int bDebugMode);
    BOOL SendPlayerToServerCheat_ComputeSafeLocation();
    BOOL SendPlayerToServerCheat_PlayVisualEffect(unsigned long oidTarget, unsigned short nVisualEffect,
                                                  float fDuration, unsigned long oidSource,
                                                  unsigned char nType);

    BOOL SendPlayerToServerUpdate_AppearanceRace(unsigned long oidCreature, unsigned short nRace);
    BOOL SendPlayerToServerItem_Add(unsigned long oidArea, const Vector& vPosition, const CResRef& cResRef,
                                    unsigned char nA, unsigned char nB, unsigned char nC);
    int SendPlayerToServerParty_Add(unsigned long oidArea, const Vector& vPosition, const CExoString& sTemplate);
    int HandleInventoryFindSourceAndUnghost(CSWCItem* pItem);
    int HandleInventoryUnghostSourceItem(CSWCItem* pItem);
    int HandleSaveLoadErrorPanelExit(int nA);
    int HandleServerToPlayerCharacterList(unsigned char nMinor);
    BOOL HandleServerToPlayerDebugInfo_Area(unsigned long oidObject);
    int HandleServerToPlayerDialog(unsigned char nMinor);
    BOOL HandleServerToPlayerExamineGui_CreatureData();
    BOOL HandleServerToPlayerExamineGui_DoorData();
    BOOL HandleServerToPlayerExamineGui_ItemData();
    int HandleServerToPlayerExamineGui_MineData();
    BOOL HandleServerToPlayerExamineGui_PlaceableData();
    int HandleServerToPlayerPlayModuleCharacterList(unsigned char nMinor);
    int HandleServerToPlayerQuickChat(unsigned char nMinor);
    BOOL SendPlayerToServerCharacterDownloadGimme();
    BOOL SendPlayerToServerCheatLevelUp();
    BOOL SendPlayerToServerCheat_PonyRide();
    BOOL SendPlayerToServerCheat_RainOfCows();
    BOOL SendPlayerToServerCheat_ShowServerMem();
    BOOL SendPlayerToServerCheat_ToggleFloatyEffects();
    BOOL SendPlayerToServerCreature_Add(unsigned long oidObject, const Vector& vPosition, const CExoString& sString);
    BOOL SendPlayerToServerDialog_Reply(unsigned long oidObject, unsigned long nReplyIndex, unsigned char bEscape, unsigned long nEntryId);
    BOOL SendPlayerToServerGold_TransferGold(unsigned long oidTarget, const Vector& vPosition, int nAmount);
    BOOL SendPlayerToServerGuiCharacterSheet_Status(char nPanel, unsigned long oidCreature);
    BOOL SendPlayerToServerGuiPlayerDeath_Respawn();
    BOOL SendPlayerToServerGuiQuickbar_SetButton_Item(unsigned char nA, unsigned long oidObject, int nB, unsigned long oidTarget);
    BOOL SendPlayerToServerGuiQuickbar_SetButton_Spell(unsigned char nA, unsigned char nB, unsigned long oidObject, unsigned char nC, unsigned char nD);
    BOOL SendPlayerToServerGuiQuickbar_SetButton_SpellLikeAbility(unsigned char nA, unsigned long oidObject, unsigned char nB);
    BOOL SendPlayerToServerInput_AlwaysRun(int bAlwaysRun);
    BOOL SendPlayerToServerInput_AssociateCommand(unsigned long oidObject, int nCommand);
    BOOL SendPlayerToServerInput_CancelAction(unsigned short nGroupId, unsigned short nActionId);
    int SendPlayerToServerInput_CancelDisguise(unsigned long oidObject);
    BOOL SendPlayerToServerInput_CancelGuiTimingEvent();
    BOOL SendPlayerToServerInput_CastSpellLikeAbility(unsigned long oidObject, unsigned char nA, const Vector& vPosition, unsigned long oidTarget);
    BOOL SendPlayerToServerInput_DriveControl(const Vector& vPosition, unsigned short nDirection, unsigned char nDriveMode, unsigned char nFlags);
    BOOL SendPlayerToServerInput_Examine(unsigned long oidObject);
    BOOL SendPlayerToServerInput_ExportRequest();
    BOOL SendPlayerToServerInput_GetObjectDebugInfo(unsigned long oidObject);
    BOOL SendPlayerToServerInput_LockObject(unsigned long oidObject);
    BOOL SendPlayerToServerInput_MergeItem(unsigned long oidObject, unsigned long oidTarget);
    BOOL SendPlayerToServerInput_PlayAnimation(unsigned long oidObject, const Vector& vPosition, unsigned short nAnimation);
    BOOL SendPlayerToServerInput_Rest();
    BOOL SendPlayerToServerInput_SetPauseRequest(int bPause);
    BOOL SendPlayerToServerInput_SplitItem(unsigned long oidItem, int nCount);
    int SendPlayerToServerInput_Stance(char nStance, unsigned long oidObject);
    BOOL SendPlayerToServerInput_StopDragMode();
    BOOL SendPlayerToServerInput_ToggleMode(unsigned char nMode, unsigned long oidTarget);
    BOOL SendPlayerToServerInput_TurnOnSpot(const Vector& vPosition);
    BOOL SendPlayerToServerInput_UseFeat(unsigned short nFeat, unsigned short nAction, unsigned long oidTarget);
    BOOL SendPlayerToServerInput_WalkToWayPoint(unsigned long oidArea, float fPositionX, float fPositionY, float fPositionZ, unsigned char nMovementRate, int bRun, int bUsePath, unsigned char nClientMoving, unsigned long oidTarget);
    BOOL SendPlayerToServerInventory_Drop(unsigned long oidItem, float fPositionX, float fPositionY, float fPositionZ);
    BOOL SendPlayerToServerInventory_EquipToggle(unsigned long oidObject, unsigned long oidTarget);
    BOOL SendPlayerToServerInventory_LearnScroll(unsigned long oidObject);
    BOOL SendPlayerToServerInventory_Pickup(unsigned long oidObject, unsigned long oidTarget);
    BOOL SendPlayerToServerInventory_Use(unsigned long oidObject);
    BOOL SendPlayerToServerJournalMessage_QuestScreenClosed();
    BOOL SendPlayerToServerJournalMessage_RequestAdd(const CExoString& sString, const CExoString& sStringB);
    BOOL SendPlayerToServerJournalMessage_RequestDelete(int nIndex, int bStrRef);
    BOOL SendPlayerToServerLogin_CharacterResponse(int bSuccess);
    BOOL SendPlayerToServerLogin_LoginServerCharacter(const CResRef& cResRef, int nA, int nB);
    BOOL SendPlayerToServerMapPinAdded(const Vector& vPosition, const CExoString& sString);
    BOOL SendPlayerToServerMapPinChanged(const Vector& vPosition, const CExoString& sNote, int nMapPin);
    BOOL SendPlayerToServerMapPinRemoved(int nMapPin);
    BOOL SendPlayerToServerModule_RunModule();
    BOOL SendPlayerToServerPlayModuleCharacterList_Start();
    BOOL SendPlayerToServerPlayModuleCharacterList_Stop();
    BOOL SendPlayerToServerQuickChat(unsigned short nQuickChat);
    BOOL SendPlayerToServerShutDownServer(int bSave);
    BOOL SendPlayerToServerSpellMemorize(unsigned char nA, unsigned long oidObject, unsigned char nB, unsigned char nC, unsigned char nD);
    BOOL SendPlayerToServerSpellUnMemorize(unsigned char nA, unsigned char nB, unsigned char nC);
    BOOL SendPlayerToServerStore_Close();
    BOOL SendPlayerToServerStore_RequestBuy(unsigned long oidObject, unsigned char nA, unsigned char nB);
    BOOL SendPlayerToServerStore_RequestSell(unsigned long oidObject);
    BOOL SendPlayerToServerUpdate_AppearanceGender(unsigned long oidObject, unsigned char nGender);
    BOOL SendPlayerToServerUpdate_AppearanceHeadVariation(unsigned long oidObject, unsigned char nHeadVariation);
    BOOL SendPlayerToServerUpdate_AppearancePLTColor(unsigned long oidObject, unsigned char nLayer, unsigned char nColor);
    BOOL SendPlayerToServerUpdate_AppearancePartVariation(unsigned long oidObject, unsigned char nPart, unsigned char nVariation);
    BOOL SendPlayerToServerUpdate_AppearancePhenoType(unsigned long oidObject, unsigned char nPhenoType);
    BOOL SendPlayerToServer_RequestCharacterListUpdate(unsigned char nResponse, const CResRef& cResRef);
    BOOL SendPlayerToServer_RequestServerCharacterList();
    void UpdateModels(CGuiInGame* pGuiInGame);
    void UpdatePlayerDialog(CGuiInGame* pGuiInGame);
    void UpdatePlayerReplies(CGuiInGame* pGuiInGame);
    void UpdatePlayerReplyChosen(CGuiInGame* pGuiInGame);
    void UpdateStuntAnimations(CGuiInGame* pGuiInGame);
};

#endif
