///////////////////////////////////////////////////////////////////////////////
//  crescreature.cpp
//
//  The template of a creature.
///////////////////////////////////////////////////////////////////////////////

#include <string.h>
#include "crescreature.h"

#define CREATURE_DEFAULT_TINT       0.5f
#define CREATURE_DEFAULT_STAT       100
#define CREATURE_BASE_STAT          10

// The scripts of the template
#define SCRIPT_CREATURE_ON_HEARTBEAT            0
#define SCRIPT_CREATURE_ON_USER_DEFINED         3
#define SCRIPT_CREATURE_ON_DAMAGED              4
#define SCRIPT_CREATURE_ON_DEATH                5
#define SCRIPT_CREATURE_ON_CLICKED              7
#define SCRIPT_CREATURE_ON_CONVERSATION         13
#define SCRIPT_CREATURE_ON_PERCEPTION           15
#define SCRIPT_CREATURE_ON_SPAWN                20
#define SCRIPT_CREATURE_ON_BLOCKED              22
#define SCRIPT_CREATURE_ON_PERCEPTION_VANISHED  24
#define SCRIPT_CREATURE_ON_DEAD                 26

//
//
//
//
//
//
//
//
//
//
//
//
//
//

// PC 0x004A6DF0
CResCreature::CResCreature()
{
    m_nGender = 0;
    m_nSubtype = 0;
    m_nHealth = CREATURE_DEFAULT_STAT;
    m_vDecalTint = Vector(CREATURE_DEFAULT_TINT, CREATURE_DEFAULT_TINT, CREATURE_DEFAULT_TINT);
    m_nChi = CREATURE_DEFAULT_STAT;
    m_nFocus = CREATURE_DEFAULT_STAT;
    m_nDrunk = CREATURE_DEFAULT_STAT;
    m_nCombatTemplate = 0;
    m_nAppearance = 0;
    m_nExperienceValue = 0;
    m_nAutoBalance = 0;
    m_nHeadType = -1;
    m_nRank = 1;
    memset(m_aStyles, 0, sizeof(m_aStyles));
}

// Dead code: not in the PC executable
int CResCreature::GetTrainingBonus(int nStat)
{
    if (nStat < 0 || nStat >= 5)
    {
        EXOWARNING(FALSE, "CResCreature::GetTrainingBonus(): Invalid Bonus Location!");
        return 0;
    }
    return m_pSpells[nStat];
}

// PC 0x004A68D0
BOOL CResCreature::ParseFile(void* pData)
{
    BOOL bSuccess;
    CResStruct cTopLevel;
    CResStruct cLooks;
    CResStruct cStats;
    CResStruct cScripts;
    BOOL bLoaded = m_bLoaded;
    if (!bLoaded)
    {
        return FALSE;
    }
    if (!GetTopLevelStruct(&cTopLevel))
    {
        return FALSE;
    }
    m_sSoundSet = ReadFieldCExoString(&cTopLevel, "SoundSet", bSuccess, "");
    if (!GetStructFromStruct(&cLooks, &cTopLevel, "Looks"))
    {
        return FALSE;
    }
    m_nGender = ReadFieldBYTE(&cLooks, "Gender", bSuccess, 0);
    m_nAppearance = ReadFieldINT(&cLooks, "Appearance", bSuccess, 0);
    m_nHeadType = ReadFieldINT(&cLooks, "HeadType", bSuccess, -1);
    m_vDecalTint = ReadFieldVector(&cLooks, "DecalTint", bSuccess, Vector(0.0f, 0.0f, 0.0f));
    // The file holds the tint between -1 and 1
    m_vDecalTint = m_vDecalTint + Vector(1.0f, 1.0f, 1.0f);
    m_vDecalTint = m_vDecalTint * 0.5f;
    if (m_nAppearance < 0)
    {
        m_nAppearance = 0;
    }
    if (!GetStructFromStruct(&cStats, &cTopLevel, "Stats"))
    {
        return FALSE;
    }
    m_lsFullName = ReadFieldCExoLocString(&cStats, "FNameText", bSuccess, CExoLocString());
    m_cConversation = ReadFieldCResRef(&cStats, "Conversation", bSuccess, "");
    m_nHealth = ReadFieldDWORD(&cStats, "HealthBase", bSuccess, CREATURE_BASE_STAT);
    m_nChi = ReadFieldDWORD(&cStats, "ChiBase", bSuccess, CREATURE_BASE_STAT);
    m_nFocus = ReadFieldDWORD(&cStats, "FocusBase", bSuccess, CREATURE_BASE_STAT);
    m_nDrunk = ReadFieldDWORD(&cStats, "DrunkBase", bSuccess, CREATURE_BASE_STAT);
    m_nExperienceValue = ReadFieldDWORD(&cStats, "ExperienceValue", bSuccess, 0);
    m_nRank = ReadFieldINT(&cStats, "Rank", bSuccess, 0);
    m_nAutoBalance = ReadFieldBYTE(&cStats, "AutoBalance", bSuccess, 0);
    if (!GetStructFromStruct(&cScripts, &cTopLevel, "Scripts"))
    {
        return FALSE;
    }
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_HEARTBEAT, this, &cScripts, "OnHeartBeat");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_PERCEPTION, this, &cScripts, "OnPerception");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_PERCEPTION_VANISHED, this, &cScripts, "OnPerceptionVan");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_DAMAGED, this, &cScripts, "OnDamaged");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_CONVERSATION, this, &cScripts, "OnConversation");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_SPAWN, this, &cScripts, "OnSpawn");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_DEATH, this, &cScripts, "OnDeath");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_BLOCKED, this, &cScripts, "OnBlocked");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_USER_DEFINED, this, &cScripts, "OnUserDefined");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_CLICKED, this, &cScripts, "OnClicked");
    bSuccess = m_aScripts.SetScript(SCRIPT_CREATURE_ON_DEAD, this, &cScripts, "OnDead");
    return TRUE;
}
