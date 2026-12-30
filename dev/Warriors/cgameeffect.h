#ifndef _CGAMEEFFECT_H_
#define _CGAMEEFFECT_H_

#include "exobase.h"
#include "cobjectid.h"

class CResGFF;
class CResStruct;
class CGameObject;

#define GAMEEFFECT_NUM_INTEGERS     8
#define GAMEEFFECT_NUM_FLOATS       4
#define GAMEEFFECT_NUM_STRINGS      6
#define GAMEEFFECT_NUM_OBJECTS      4

// The effect ids of the effect list handler
#define EFFECT_TYPE_AREAEFFECT          1
#define EFFECT_TYPE_DEATH               4
#define EFFECT_TYPE_KNOCKBACK           8
#define EFFECT_TYPE_RESURRECTION        11
#define EFFECT_TYPE_STATBATTERY         12
#define EFFECT_TYPE_DYING               21
#define EFFECT_TYPE_TRANSFORMED         23
#define EFFECT_TYPE_CONFUSION           29
#define EFFECT_TYPE_MODSTATOVERTIME     30
#define EFFECT_TYPE_MODSTYLETYPEDAMAGE  33
#define EFFECT_TYPE_RELEASEPOWERUP      34
#define EFFECT_TYPE_STATSHIELD          50

#define EFFECT_SUBTYPE_MAGICAL          8

// Rows of effects.2da
#define EFFECT_2DA_KNOCKBACK            5
#define EFFECT_2DA_MODIFYHEALTH         9
#define EFFECT_2DA_MODIFYCHI            10
#define EFFECT_2DA_MODIFYFOCUS          11
#define EFFECT_2DA_MODIFYDRUNK          12
#define EFFECT_2DA_RINGOUT              20
#define EFFECT_2DA_DAMAGEHEALTHNOANIM   21
#define EFFECT_2DA_DAMAGEHEALTH         22
#define EFFECT_2DA_DAMAGECHI            23
#define EFFECT_2DA_DAMAGEFOCUS          24
#define EFFECT_2DA_DAMAGEDRUNK          25
#define EFFECT_2DA_STATMODIFY           27
#define EFFECT_2DA_DYING                32
#define EFFECT_2DA_DEATH                33
#define EFFECT_2DA_RESURRECTION         35
#define EFFECT_2DA_TRANSFORMATION       53
#define EFFECT_2DA_TRANSFORMED          55
#define EFFECT_2DA_EVADE                57
#define EFFECT_2DA_PROJECTILE           63
#define EFFECT_2DA_TIMESTOP             108

///////////////////////////////////////////////////////////////////////////////
//  CGameEffect
///////////////////////////////////////////////////////////////////////////////

class CGameEffect
{
public:
    static const unsigned short DURATION_TYPE_INSTANTANEOUS;
    static const unsigned short DURATION_TYPE_TEMPORARY;
    static const unsigned short DURATION_TYPE_PERMANENT;
    static const unsigned short DURATION_TYPE_EQUIPPED;
    static const unsigned short DURATION_TYPE_INNATE;
    static const unsigned short DURATION_TYPE_HEARTBEAT;
    static const unsigned short DURATION_TYPE_TEMPORARY2;
    static const unsigned short DURATION_TYPE_HEARTBEAT2;

    enum
    {
        DURATION_MASK = 0x07,
        SUBTYPE_MASK = 0x18, SUBTYPE_SUPERNATURAL = 0x10,
        SUBTYPE_UNBLOCKABLE = 0x20,
        SUBTYPE_EXTRAORDINARY = 0x18
    };

    CGameEffect(BOOL bCreateNewID = TRUE);
    CGameEffect(CGameEffect* pParent, BOOL bCopyIconVisibility);
    ~CGameEffect();

    CGameEffect& operator=(const CGameEffect& cEffect);
    int operator==(const CGameEffect& cEffect) const;
    BOOL operator!=(const CGameEffect& cEffect) const;

    int GetInteger(int nStorageLocation);
    void SetInteger(int nStorageLocation, int nValue);
    void SetUnblockable(BOOL bUnblockable) // PC 0x00423B00
    {
        if (bUnblockable)
        {
            m_nSubType |= SUBTYPE_UNBLOCKABLE;
        }
        else
        {
            m_nSubType &= ~SUBTYPE_UNBLOCKABLE;
        }
    }
    float GetFloat(int nStorageLocation);
    void SetFloat(int nStorageLocation, float fValue);
    const CObjectId& GetObjectID(int nStorageLocation);
    void SetObjectID(int nStorageLocation, const CObjectId& oidValue);
    const CExoString& GetString(int nStorageLocation);
    void SetString(int nStorageLocation, const CExoString& sString);

    void SetExpiryTime(unsigned long nCalendarDayExpiry, unsigned long nTimeOfDayExpiry);
    void GetExpiryTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    void AddToExpiryTime(float fSeconds, BOOL bShortLimit);
    void GetNextHeartbeatTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    void SetNextHeartbeatTime(unsigned long nCalendarDay, unsigned long nTimeOfDay);
    void GetDelayTime(unsigned long* pCalendarDay, unsigned long* pTimeOfDay);
    void SetDelayTime(unsigned long nCalendarDay, unsigned long nTimeOfDay);

    void CopyEffect(const CGameEffect* pEffect, BOOL bIgnoreArrayLists = FALSE);
    void SetCreator(const CObjectId& oidCreator);
    BOOL GetShowFloaties(CGameObject* pObject);
    void SetLinked(CGameEffect* pLeft, CGameEffect* pRight);
    void UpdateLinked();
    BOOL HasExpiryTime() const { return (m_nSubType & DURATION_MASK) == DURATION_TYPE_TEMPORARY || (m_nSubType & DURATION_MASK) == DURATION_TYPE_HEARTBEAT; }
    void SaveGameEffect(CResGFF* pRes, CResStruct* pStruct);
    void LoadGameEffect(CResGFF* pRes, CResStruct* pStruct);
    void SetDuration(float fDuration) { m_fDuration = fDuration; }

    unsigned __int64 GetID() const { return m_nID; }
    unsigned short GetType() const { return m_nType; }
    unsigned short GetDurationType() const { return m_nSubType & DURATION_MASK; }
    unsigned short GetSubType() const { return m_nSubType & SUBTYPE_MASK; }
    void SetSubType(unsigned short nSubType) { m_nSubType = nSubType | (m_nSubType & ~SUBTYPE_MASK); }
    void SetDurationType(unsigned short nDurationType) { m_nSubType = nDurationType | (m_nSubType & ~DURATION_MASK); }
    // PC 0x00479B10
    BOOL IsTemporaryDuration() const
    {
        return (m_nSubType & DURATION_MASK) == DURATION_TYPE_TEMPORARY || (m_nSubType & DURATION_MASK) == DURATION_TYPE_TEMPORARY2 || (m_nSubType & DURATION_MASK) == DURATION_TYPE_HEARTBEAT || (m_nSubType & DURATION_MASK) == DURATION_TYPE_HEARTBEAT2;
    }
    float GetDuration() const { return m_fDuration; }
    float GetDelay() const { return m_fDelay; }
    float GetHeartbeatInterval() const { return m_fHeartbeatInterval; }
    const CObjectId& GetCreator() const { return m_oidCreator; }

    unsigned __int64 m_nID;                             // +0
    unsigned short m_nType;                             // +8
    unsigned short m_nSubType;                          // +10
    float m_fDuration;                                  // +12
    unsigned long m_nExpiryCalendarDay;                 // +16
    unsigned long m_nExpiryTimeOfDay;                   // +20
    CObjectId m_oidCreator;                             // +24
    unsigned long m_nSpellId;               // +28
    unsigned long GetSpellId() const { return m_nSpellId; }
    int m_nEffectiveDamage;                             // +32
    BOOL m_bExpose;                                     // +36
    BOOL m_bShowIcon;                                   // +40
    BOOL m_bShowFloaties;                               // +44
    CGameEffect* m_pLinkLeft;                           // +48
    CGameEffect* m_pLinkRight;                          // +52
    int m_nParamInteger[GAMEEFFECT_NUM_INTEGERS];       // +56
    float m_fParamFloat[GAMEEFFECT_NUM_FLOATS];         // +88
    CExoString m_sParamString[GAMEEFFECT_NUM_STRINGS];  // +104
    CObjectId m_oidParamObjectID[GAMEEFFECT_NUM_OBJECTS];   // +176
    BOOL m_bSkipOnLoad;                                 // +192
    BOOL m_bBeingRemoved;                               // +196
    float m_fHeartbeatInterval;                         // +200
    unsigned long m_nHeartbeatCalendarDay;              // +204
    unsigned long m_nHeartbeatTimeOfDay;                // +208
    int m_n2DAEffect;                                   // +212
    int Get2DAEffect() const { return m_n2DAEffect; }
    int m_nRowIndex;                        // +216
    int GetRowIndex() { return m_nRowIndex; }
    int m_nGemSlot;                         // +220, the amulet slot of the gem that gave the effect
    int GetGemSlot() const { return m_nGemSlot; }
    float m_fDelay;                                     // +224
    unsigned long m_nDelayCalendarDay;                  // +228
    unsigned long m_nDelayTimeOfDay;                    // +232
    BOOL m_bScripted;                                   // +236
    float m_fOverrideDuration;              // +240
    float GetOverrideDuration() const { return m_fOverrideDuration; }
    BOOL m_bImmediatePulse;                             // +244
    unsigned long m_nManagedFloatyID;       // +248
    unsigned long GetManagedFloatyID() const { return m_nManagedFloatyID; }
    BOOL m_bKeepBlockEffect;                            // +252

private:
    static unsigned __int64 m_nNextID;
};

#endif
