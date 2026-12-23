#ifndef __NWSPELL_H__
#define __NWSPELL_H__

#include "exobase.h"
#include "exoresman.h"

class CSWSpell
{
public:
    static const int USERTYPE_NONE;
    static const int USERTYPE_FORCEPOWER;
    static const int USERTYPE_MONSTERPOWER;
    static const int USERTYPE_FEAT;
    static const int USERTYPE_ITEM;
    static const int USERTYPE_MASTER;

    enum ProjectileSpawnPoint
    {
        PROJECTILE_SPAWN_HAND = 1,
        PROJECTILE_SPAWN_HEAD = 2,
        PROJECTILE_SPAWN_RIGHT_HAND = 3
    };

    enum SubRadialType
    {
        SUBRADIAL_TYPE_HOSTILE_FORCE_POWER = 1,
        SUBRADIAL_TYPE_SELF_FORCE_POWER = 3
    };

    static const int SUBRADIAL_TYPE_SCALE = 1000;

    enum PowerPriority
    {
        POWER_PRIORITY_BASE = 0,
        POWER_PRIORITY_FIRST_UPGRADE = 1,
        POWER_PRIORITY_SECOND_UPGRADE = 2
    };

    enum ProjectileType
    {
        PROJECTILE_TYPE_HOMING = 1,
        PROJECTILE_TYPE_HIGH_BALLISTIC = 3,
        PROJECTILE_TYPE_ACCELERATING = 5,
        PROJECTILE_TYPE_SPIRAL = 6,
        PROJECTILE_TYPE_LINKED = 7,
        PROJECTILE_TYPE_BOUNCE = 8
    };

    enum ForcePowerID
    {
        FORCE_POWER_LIGHT_SABER_THROW_ADVANCED = 4,
        FORCE_POWER_AFFECT_MIND = 6,
        FORCE_POWER_DOMINATE = 14,
        FORCE_POWER_LIGHT_SABER_THROW = 49
    };

    static const unsigned char USER_TYPE_FORCE_POWER = 1;

    static const unsigned char USER_TYPE_LEVEL_UP_ALTERNATE = 5;

    static const int SPELL_INVALID = -1;

    enum { SPELL_LEVEL_INVALID = 255 };

    enum { ITEM_TARGETING_PERSONAL = 1, ITEM_TARGETING_PLACEABLE = 2 };

    enum { SPELL_KNOCK = 93 };

    CExoString m_sLabel;
    unsigned long m_nNameStrRef;
    unsigned long m_nDescriptionStrRef;
    CResRef m_resIcon;
    CExoString m_sRange;
    CExoString m_sComponent;
    unsigned short m_nTargetType;
    CExoString m_sImpactScript;
    unsigned char m_nGuardianLevel;
    unsigned char m_nConsularLevel;
    unsigned char m_nSentinelLevel;
    unsigned char m_nInnateLevel;
    unsigned char GetInnateLevel();
    unsigned char GetUserType();
    unsigned long m_nConjureTime;
    short m_nConjureAnim;
    CResRef m_resConjureHeadVisual;
    CResRef m_resConjureHandVisual;
    CResRef m_resConjureGroundVisual;
    CResRef m_resConjureSoundMale;
    CResRef m_resConjureSoundFemale;
    CResRef m_resConjureSoundVFX;
    short m_nCastAnim;
    unsigned long m_nCastTime;
    CResRef m_resCastHeadVisual;
    CResRef m_resCastHandVisual;
    CResRef m_resCastGroundVisual;
    CResRef m_resCastSound;
    int m_nCatchTime;
    short m_nCatchAnim;
    int m_nProjectile;
    CResRef m_resProjectileModel;
    unsigned long m_nProjectileType;
    unsigned char m_nProjectileSpawnPoint;
    CResRef m_resProjectileSound;
    unsigned char m_nProjectileOrientation;
    unsigned char m_nImmunityType;
    BOOL m_bImmunityItem;
    int m_nCategory;
    int m_nMaxCR;
    int* m_pSubRadialSpells;
    unsigned char m_nSubRadialSpellCount;
    BOOL m_bUseConcentration;
    int m_nCounter1;
    int m_nCounter2;
    unsigned char m_nUserType;
    unsigned long m_nAltMessage;
    BOOL m_bHostileSetting;
    short m_nFeatID;
    unsigned char m_nForcePoints;
    char m_cGoodEvil;
    CExoString m_sPrerequisites;
    CExoString m_sMasterSpells;
    int m_aPrerequisites[5];
    int m_aMasterSpells[5];
    int m_nExclusion;
    int m_nForbidItemMask;
    int m_nRequireItemMask;
    unsigned char m_nItemTargeting;

    CSWSpell();
    ~CSWSpell();

    unsigned char GetSpellLevel(unsigned char nClass);
    int GetPriority(int nIndex)  // PC 0x006474D0  Xbox 0x000A9E40
    {
        return GetSubRadialSpell(nIndex) -
               10 * ((unsigned int)GetSubRadialSpell(nIndex) / 10);
    }
    int GetSlot(int nIndex)  // PC 0x00647510  Xbox 0x000A9E80
    {
        return (GetSubRadialSpell(nIndex) -
                (int)(1000 * ((unsigned int)GetSubRadialSpell(nIndex) / 1000))) /
               10;
    }
    int GetSubRadialSpell(unsigned char nIndex);
    void SetSubRadialSpell(unsigned char nIndex, unsigned long nSpell);

    void SetLabel(const CExoString& value) { m_sLabel = value; }
    void SetIcon(const CResRef& value) { m_resIcon = value; }
    void SetRange(const CExoString& value) { m_sRange = value; }
    void SetImpactScript(const CExoString& value) { m_sImpactScript = value; }
    void SetConjureSoundMale(const CResRef& value) { m_resConjureSoundMale = value; }
    void SetConjureSoundFemale(const CResRef& value) { m_resConjureSoundFemale = value; }
    void SetConjureSoundVFX(const CResRef& value) { m_resConjureSoundVFX = value; }
    void SetConjureHeadVisual(const CResRef& value) { m_resConjureHeadVisual = value; }
    void SetConjureHandVisual(const CResRef& value) { m_resConjureHandVisual = value; }
    void SetConjureGroundVisual(const CResRef& value) { m_resConjureGroundVisual = value; }
    void SetCastHeadVisual(const CResRef& value) { m_resCastHeadVisual = value; }
    void SetCastHandVisual(const CResRef& value) { m_resCastHandVisual = value; }
    void SetCastSound(const CResRef& value) { m_resCastSound = value; }
    void SetCastGroundVisual(const CResRef& value) { m_resCastGroundVisual = value; }
    void SetProjectileModel(const CResRef& value) { m_resProjectileModel = value; }
    void SetProjectileSound(const CResRef& value) { m_resProjectileSound = value; }

    void SetPrerequisites(const CExoString& sPrerequisites);
    void SetMasterSpells(const CExoString& sMasterSpells);
    int GetAdjustedForcePoints(unsigned long nLevel, BOOL bAdjust);

    unsigned long GetNameStrRef() { return m_nNameStrRef; }
    unsigned long GetDescriptionStrRef() { return m_nDescriptionStrRef; }
    unsigned char GetForcePoints() { return m_nForcePoints; }
    CExoString GetSpellNameText();

    void SetSubRadialSpellCount(unsigned char nCount)
    {
        if (m_pSubRadialSpells != NULL)
        {
            delete m_pSubRadialSpells;
            m_pSubRadialSpells = NULL;
        }
        if (nCount > 0)
        {
            m_pSubRadialSpells = new int[nCount];
            if (m_pSubRadialSpells == NULL)
            {
                nCount = 0;
            }
        }
        m_nSubRadialSpellCount = nCount;
    }
};

class CSWSpellArray
{
public:
    int m_nNumSpells;
    CSWSpell* m_pSpells;

    CSWSpellArray();
    ~CSWSpellArray();

    CSWSpell* GetSpell(int nIndex) const;
    CSWSpell operator[](int nIndex) const;

    int GetNumSpells() const
    {
        return m_nNumSpells;
    }
    void Load();
};

#endif
