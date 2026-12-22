#ifndef __SERVERINFO_H__
#define __SERVERINFO_H__

#include "exobase.h"

extern const char* g_aszServerOptionText[];

struct SServerOption
{
    enum { OPTION_UNDEFINED = 0, OPTION_BOOLEAN = 1, OPTION_INTEGER = 2 };

    SServerOption() {}
    SServerOption(const char* szCategory, const char* szName, int* pValue, int nValueType)
        : pszCategory(szCategory), pszName(szName), pnValue(pValue), nType(nValueType) {}

    const char* pszCategory;
    const char* pszName;
    int* pnValue;
    int nType;
};

class CPersistantWorldOptions
{
public:
    CPersistantWorldOptions()
        : bVaultCharsOnly(0), bSaveCharsInSaveGame(1) {}
    BOOL bVaultCharsOnly;
    BOOL bSaveCharsInSaveGame;
};

class CServerInfo
{
public:

    enum { GAME_DIFFICULTY_NORMAL = 2 };
    enum { DEFAULT_MAX_PLAYERS = 16 };

    enum
    {
        DATA_CHANGED_SERVER_MODE = 0x1,
        DATA_CHANGED_OPTIONS = 0x2,
        DATA_CHANGED_MODULE_LIST = 0x10,
        DATA_CHANGED_PLAYER_LIST = 0x20,
        DATA_CHANGED_SAVEGAME_LIST = 0x80,
        DATA_CHANGED_VAULT_LIST = 0x100
    };
    int m_nDataChangedFlags;
    short m_nServerMode;
    CExoString m_sModuleList;
    CExoString m_sPlayerList;
    CExoString m_sSavegameList;
    CExoString m_sVaultList;
#ifdef _XBOX

    CExoString m_sXboxUnmapped028;
#endif
    BOOL m_bAllowLocal;
    BOOL m_bAllowServer;
    BOOL m_bAllowVault;
    BOOL m_bFixedParties;
    BOOL m_bAllowFighter;
    BOOL m_bAllowBarbarian;
    BOOL m_bAllowRanger;
    BOOL m_bAllowPaladin;
    BOOL m_bAllowWizard;
    BOOL m_bAllowSorcerer;
    BOOL m_bAllowCleric;
    BOOL m_bAllowDruid;
    BOOL m_bAllowRogue;
    BOOL m_bAllowBard;
    BOOL m_bAllowMonk;
    BOOL m_bAllowHuman;
    BOOL m_bAllowElf;
    BOOL m_bAllowDwarf;
    BOOL m_bAllowGnome;
    BOOL m_bAllowHalfling;
    BOOL m_bAllowHalfOrc;
    BOOL m_bAllowHalfElf;
    int m_nMaxPlayers;
    int m_nMaxParties;
    int m_nMaxItemPoints;
    int m_nMaxStatTotal;
    int m_nMinLevel;
    int m_nMaxLevel;
    int m_nPVP;
    BOOL m_bAllKillable;
    BOOL m_bNonPartyKillable;
    BOOL m_bRequireResurrection;
    BOOL m_bLoseStolenItems;
    BOOL m_bLoseItems;
    BOOL m_bLoseExp;
    BOOL m_bLoseGold;
    int m_nLoseGoldNum;
    int m_nLoseExpNum;
    int m_nLoseItemsNum;
    BOOL m_bPauseAndPlay;
#ifdef _XBOX
    BOOL m_bOnePartyOnly;
    BOOL m_bEnforceLegalCharacters;
#endif
    BOOL m_bItemLevelRestrictions;
    BOOL m_bResetOnVacant;
    BOOL m_bResetOnVictory;
    BOOL m_bResetOnFailure;
    BOOL m_bResetOnDeath;
    BOOL m_bResetOnPartyDeath;
    BOOL m_bAutoSaveAtIntervals;
    BOOL m_bAutoSaveAtSavePoints;
    BOOL m_bAutoSaveOnPlayerChange;
    int m_nAutoSaveInterval;
    CPersistantWorldOptions m_PersistantWorldOptions;

    BOOL m_bSuppressBaseServerVault;
    CExoString m_sModuleName;
#ifdef _XBOX

    short m_nGameType;
#endif
    unsigned int m_bPartyPicking : 1;

    unsigned int m_bConversationMultiPlayer : 1;
    unsigned int m_bConversationMultiPlayerViewOnly : 1;

#ifdef _XBOX
    int m_nXboxUnmapped11C;
#endif
    int m_nDifficultyLevel;
    SServerOption m_aOptions[50];
    ~CServerInfo()  // PC 0x004B1360  Xbox 0x00023970
    {
    }
    int FindOptionIndex(CExoString const&, CExoString const&);
    void SetDifficultyLevel(int);
    void SetModuleName(CExoString const&);
    CServerInfo();
};

#endif
