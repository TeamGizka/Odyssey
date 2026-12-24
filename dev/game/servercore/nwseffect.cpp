#include "exobase.h"
#include "resgff.h"
#include "appmanager.h"
#include "serverexoapp.h"
#include "nwsobject.h"
#include "nwseffectlist.h"
#include "nwseffect.h"
#include "nwsspellimpact.h"
#include "nwscript.h"

const unsigned short CGameEffect::DURATION_TYPE_INSTANTANEOUS = 0;
const unsigned short CGameEffect::DURATION_TYPE_EQUIPPED = 3;
const unsigned short CGameEffect::DURATION_TYPE_TEMPORARY = 1;
const unsigned short CGameEffect::DURATION_TYPE_PERMANENT = 2;
const unsigned short CGameEffect::DURATION_TYPE_INNATE = 4;
const unsigned short CGameEffect::SUBTYPE_MAGICAL = 8;
const unsigned short CGameEffect::SUBTYPE_SUPERNATURAL = 16;
const unsigned short CGameEffect::SUBTYPE_EXTRAORDINARY = 24;
unsigned __int64 CGameEffect::m_nNextID = 1;
// PC 0x00540BF0 GOG 0x00540D10 Xbox 0x0020E360
CGameEffect::~CGameEffect()
{
    if (m_pLinkLeft != NULL)
    {
        delete m_pLinkLeft;
        m_pLinkLeft = NULL;
    }

    if (m_pLinkRight != NULL)
    {
        delete m_pLinkRight;
        m_pLinkRight = NULL;
    }

    if (m_nParamInteger != NULL)
    {
        delete m_nParamInteger;
        m_nParamInteger = NULL;
    }
}
// PC 0x00540C90 GOG 0x00540DB0 Xbox 0x0020E3D0
void CGameEffect::SetNumIntegers(int nNumIntegers)
{
    m_nNumIntegers = nNumIntegers;

    if (m_nParamInteger != NULL)
    {
        delete m_nParamInteger;
        m_nParamInteger = NULL;
    }

    m_nParamInteger = new int[m_nNumIntegers];
    memset(m_nParamInteger, 0, m_nNumIntegers * 4);
}
// PC 0x00540CF0 GOG 0x00540E10 Xbox 0x0020E430
int CGameEffect::GetInteger(int nIndex)
{
    return m_nParamInteger[nIndex];
}
// PC 0x00540D00 GOG 0x00540E20 Xbox 0x0020E440
void CGameEffect::SetInteger(int nIndex, int nValue)
{
    EXOXBOXASSERT(nIndex >= 0 && nIndex < m_nNumIntegers);
    m_nParamInteger[nIndex] = nValue;
}
// PC 0x00540D20 GOG 0x00540E40 Xbox 0x0020E480
float CGameEffect::GetFloat(int nIndex)
{
    EXOXBOXASSERT(nIndex >= 0 && nIndex < 4);
    return m_nParamFloat[nIndex];
}
// PC 0x00540D30 GOG 0x00540E50 Xbox 0x0020E4A0
void CGameEffect::SetFloat(int nIndex, float fValue)
{
    EXOXBOXASSERT(nIndex >= 0 && nIndex < 4);
    m_nParamFloat[nIndex] = fValue;
}
// PC 0x00540D40 GOG 0x00540E60 Xbox 0x0020E4D0
OBJECT_ID CGameEffect::GetObjectID(int nIndex)
{
    EXOXBOXASSERT(nIndex >= 0 && nIndex < 4);
    return m_oidParamObjectID[nIndex];
}
// PC 0x00540D50 GOG 0x00540E70 Xbox 0x0020E4F0
void CGameEffect::SetObjectID(int nIndex, OBJECT_ID oidValue)
{
    EXOXBOXASSERT(nIndex >= 0 && nIndex < 4);
    m_oidParamObjectID[nIndex] = oidValue;
}
// PC 0x00540D60 GOG 0x00540E80 Xbox 0x0020E520
CExoString CGameEffect::GetString(int nIndex)
{
    EXOXBOXASSERT(nIndex >= 0 && nIndex < 6);
    return m_sParamString[nIndex];
}
// PC 0x00540D90 GOG 0x00540EB0 Xbox 0x0020E550
void CGameEffect::SetString(int nIndex, const CExoString& sValue)
{
    EXOXBOXASSERT(nIndex >= 0 && nIndex < 6);
    m_sParamString[nIndex] = sValue;
}
// PC 0x00540DB0 GOG 0x00540ED0 Xbox 0x0020E580
void CGameEffect::SetExpiryTime(unsigned long nDay, unsigned long nTime)
{
    m_nExpireDay = nDay;
    m_nExpireTime = nTime;
}
// PC 0x00540DD0 GOG 0x00540EF0 Xbox 0x0020E5A0
void CGameEffect::GetExpiryTime(unsigned long* pnDay, unsigned long* pnTime)
{
    *pnDay = m_nExpireDay;
    *pnTime = m_nExpireTime;
}
// PC 0x00540DF0 GOG 0x00540F10 Xbox 0x0020E5C0
BOOL CGameEffect::SaveGameEffect(CResGFF* pRes, CResStruct* pStruct)
{
    CResList list;
    CResStruct element;
    unsigned int i;
    BOOL bResult;

    unsigned __int64 nID = m_nID;
    pRes->WriteFieldDWORD64(pStruct, nID, "Id");
    unsigned short nType = m_nType;
    pRes->WriteFieldWORD(pStruct, nType, "Type");
    pRes->WriteFieldWORD(pStruct, m_nSubType, "SubType");
    float fDuration = m_fDuration;
    pRes->WriteFieldFLOAT(pStruct, fDuration, "Duration");
    BOOL bSkipOnLoad = m_bSkipOnLoad;
    pRes->WriteFieldBYTE(pStruct, bSkipOnLoad, "SkipOnLoad");
    unsigned long nExpireDay = m_nExpireDay;
    unsigned long nExpireTime = m_nExpireTime;
    pRes->WriteFieldDWORD(pStruct, nExpireDay, "ExpireDay");
    pRes->WriteFieldDWORD(pStruct, nExpireTime, "ExpireTime");
    OBJECT_ID oidCreator = m_oidCreator;
    pRes->WriteFieldDWORD(pStruct, oidCreator, "CreatorId");
    unsigned long nSpellId = m_nSpellId;
    pRes->WriteFieldDWORD(pStruct, nSpellId, "SpellId");
    BOOL bExposed = m_bExposed;
    pRes->WriteFieldINT(pStruct, bExposed, "IsExposed");
    int nNumIntegers = m_nNumIntegers;
    pRes->WriteFieldINT(pStruct, nNumIntegers, "NumIntegers");

    if (m_nNumIntegers > 0)
    {
        pRes->AddList(&list, pStruct, "IntList");
        for (i = 0; i < m_nNumIntegers; i++)
        {
            pRes->AddListElement(&element, &list, 3);
            int nValue = m_nParamInteger[i];
            pRes->WriteFieldINT(&element, nValue, "Value");
        }
    }

    pRes->AddList(&list, pStruct, "FloatList");
#ifdef _XBOX
    for (unsigned int nFloat = 0; nFloat < 4; nFloat++)
    {
        pRes->AddListElement(&element, &list, 4);
        pRes->WriteFieldFLOAT(&element, GetFloat(nFloat), "Value");
    }
#else
    float* pFloat = m_nParamFloat;
    for (int nFloat = 4; nFloat != 0; nFloat--)
    {
        pRes->AddListElement(&element, &list, 4);
        pRes->WriteFieldFLOAT(&element, *pFloat++, "Value");
    }
#endif

    pRes->AddList(&list, pStruct, "StringList");
    for (i = 0; i < 6; i++)
    {
        pRes->AddListElement(&element, &list, 5);
        pRes->WriteFieldCExoString(&element, GetString(i), "Value");
    }

    pRes->AddList(&list, pStruct, "ObjectList");
    for (i = 0; i < 4; i++)
    {
        pRes->AddListElement(&element, &list, 6);
#ifdef _XBOX
        int nIndex = i;
        EXOXBOXASSERT(nIndex >= 0 && nIndex < 4);
        bResult = pRes->WriteFieldDWORD(&element, m_oidParamObjectID[nIndex], "Value");
#else
        bResult = pRes->WriteFieldDWORD(&element, m_oidParamObjectID[i], "Value");
#endif
    }

    return bResult;
}
// PC 0x00541060 GOG 0x00541180 Xbox 0x0020E840
void CGameEffect::SetCreator(OBJECT_ID oidCreator)
{
    CGameObject* pObject =
        g_pAppManager->m_pServerExoApp->GetGameObject(oidCreator);

    m_oidCreator = oidCreator;

    if (pObject != NULL)
    {
        if (pObject->AsSWSObject() != NULL)
        {
            m_nSpellId = pObject->AsSWSObject()->GetEffectSpellId();

            if (pObject->AsSWSAreaOfEffectObject() != NULL)
            {
                pObject->AsSWSAreaOfEffectObject();
                m_oidCreator = pObject->AsSWSAreaOfEffectObject()->m_oidCreator;
            }
        }
    }
}
// PC 0x005410D0 GOG 0x005411F0 Xbox 0x0020E8B0
int CGameEffect::GetEffectTypeScriptConstant()
{
    int nResult = 0;
    int nType = m_nType;

    if (nType == CSWSEffectListHandler::EFFECT_INVALIDEFFECT)
    {
        return nResult;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_RESISTANCE)
    {
        nResult = EFFECT_TYPE_DAMAGE_RESISTANCE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_REGENERATE)
    {
        nResult = EFFECT_TYPE_REGENERATE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_REDUCTION)
    {
        nResult = EFFECT_TYPE_DAMAGE_REDUCTION;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_TEMPORARY_HITPOINTS)
    {
        nResult = EFFECT_TYPE_TEMPORARY_HITPOINTS;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ENTANGLE)
    {
        nResult = EFFECT_TYPE_ENTANGLE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DEAF)
    {
        nResult = EFFECT_TYPE_DEAF;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_IMMUNITY)
    {
        nResult = EFFECT_TYPE_IMMUNITY;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ENEMY_ATTACK_BONUS)
    {
        nResult = EFFECT_TYPE_ENEMY_ATTACK_BONUS;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ARCANE_SPELL_FAILURE)
    {
        nResult = EFFECT_TYPE_ARCANE_SPELL_FAILURE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_AREA_OF_EFFECT)
    {
        nResult = EFFECT_TYPE_AREA_OF_EFFECT;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_BEAM)
    {
        nResult = EFFECT_TYPE_BEAM;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SETSTATE)
    {
        switch (m_nParamInteger[0])
        {
        case 1:
            nResult = EFFECT_TYPE_CONFUSED;
            break;
        case 16:
            nResult = EFFECT_TYPE_DROID_CONFUSED;
            break;
        case 2:
            nResult = EFFECT_TYPE_FRIGHTENED;
            break;
        case 5:
            nResult = EFFECT_TYPE_PARALYZE;
            break;
        case 4:
            nResult = EFFECT_TYPE_STUNNED;
            break;
        case 6:
            nResult = EFFECT_TYPE_SLEEP;
            break;
        case 3:
            nResult = EFFECT_TYPE_TURNED;
            break;
        case 18:
            nResult = EFFECT_TYPE_MINDTRICK;
            break;
        case 19:
            nResult = EFFECT_TYPE_DROIDSCRAMBLE;
            break;
        }
    }
    else if (nType == CSWSEffectListHandler::EFFECT_POISON)
    {
        nResult = EFFECT_TYPE_POISON;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DISEASE)
    {
        nResult = EFFECT_TYPE_DISEASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_CURSE)
    {
        nResult = EFFECT_TYPE_CURSE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SILENCE)
    {
        nResult = EFFECT_TYPE_SILENCE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_HASTE)
    {
        nResult = EFFECT_TYPE_HASTE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SLOW)
    {
        nResult = EFFECT_TYPE_SLOW;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ABILITY_INCREASE)
    {
        nResult = EFFECT_TYPE_ABILITY_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ABILITY_DECREASE)
    {
        nResult = EFFECT_TYPE_ABILITY_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ATTACK_INCREASE)
    {
        nResult = EFFECT_TYPE_ATTACK_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ATTACK_DECREASE)
    {
        nResult = EFFECT_TYPE_ATTACK_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_INCREASE)
    {
        nResult = EFFECT_TYPE_DAMAGE_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_DECREASE)
    {
        nResult = EFFECT_TYPE_DAMAGE_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_INCREASE)
    {
        nResult = EFFECT_TYPE_DAMAGE_IMMUNITY_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_IMMUNITY_DECREASE)
    {
        nResult = EFFECT_TYPE_DAMAGE_IMMUNITY_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_AC_INCREASE)
    {
        nResult = EFFECT_TYPE_AC_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_AC_DECREASE)
    {
        nResult = EFFECT_TYPE_AC_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_INCREASE)
    {
        nResult = EFFECT_TYPE_MOVEMENT_SPEED_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_MOVEMENT_SPEED_DECREASE)
    {
        nResult = EFFECT_TYPE_MOVEMENT_SPEED_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SAVING_THROW_INCREASE)
    {
        nResult = EFFECT_TYPE_SAVING_THROW_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SAVING_THROW_DECREASE)
    {
        nResult = EFFECT_TYPE_SAVING_THROW_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_INCREASE)
    {
        nResult = EFFECT_TYPE_FORCE_RESISTANCE_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_FORCE_RESISTANCE_DECREASE)
    {
        nResult = EFFECT_TYPE_FORCE_RESISTANCE_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SKILL_INCREASE)
    {
        nResult = EFFECT_TYPE_SKILL_INCREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SKILL_DECREASE)
    {
        nResult = EFFECT_TYPE_SKILL_DECREASE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_INVISIBILITY)
    {
        nResult = EFFECT_TYPE_INVISIBILITY;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DARKNESS)
    {
        nResult = EFFECT_TYPE_DARKNESS;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DISPEL_ALL_MAGIC)
    {
        nResult = EFFECT_TYPE_DISPELMAGICALL;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DAMAGE_SHIELD)
    {
        nResult = EFFECT_TYPE_ELEMENTALSHIELD;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_NEGATIVE_LEVEL)
    {
        nResult = EFFECT_TYPE_NEGATIVELEVEL;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DISGUISE)
    {
        nResult = EFFECT_TYPE_DISGUISE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SANCTUARY)
    {
        nResult = EFFECT_TYPE_SANCTUARY;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_TRUESEEING)
    {
        nResult = EFFECT_TYPE_TRUESEEING;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SEEINVISIBLE)
    {
        nResult = EFFECT_TYPE_SEEINVISIBLE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_TIMESTOP)
    {
        nResult = EFFECT_TYPE_TIMESTOP;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_BLINDNESS)
    {
        nResult = EFFECT_TYPE_BLINDNESS;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SPELL_LEVEL_ABSORPTION)
    {
        nResult = EFFECT_TYPE_SPELLLEVELABSORPTION;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_DISPEL_BEST_MAGIC)
    {
        nResult = EFFECT_TYPE_DISPELMAGICBEST;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ULTRAVISION)
    {
        nResult = EFFECT_TYPE_ULTRAVISION;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_MISS_CHANCE)
    {
        nResult = EFFECT_TYPE_MISS_CHANCE;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_CONCEALMENT)
    {
        nResult = EFFECT_TYPE_CONCEALMENT;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_SPELL_IMMUNITY)
    {
        nResult = EFFECT_TYPE_SPELL_IMMUNITY;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ASSUREDHIT)
    {
        nResult = EFFECT_TYPE_ASSUREDHIT;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_VISUALEFFECT)
    {
        nResult = EFFECT_TYPE_VISUAL;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_LIGHTSABERTHROW)
    {
        nResult = EFFECT_TYPE_LIGHTSABERTHROW;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_FORCEJUMP)
    {
        nResult = EFFECT_TYPE_FORCEJUMP;
    }
    else if (nType == CSWSEffectListHandler::EFFECT_ASSUREDDEFLECTION)
    {
        nResult = EFFECT_TYPE_ASSUREDDEFLECTION;
    }

    return nResult;
}
// PC 0x005414E0 GOG 0x00541600 Xbox 0x0020ECC0
CGameEffect::CGameEffect(BOOL bDynamic)
{
    if (bDynamic == TRUE)
    {
        m_nID = m_nNextID++;
    }
    else
    {
        m_nID = 0;
    }

    m_bExposed = bDynamic;
    m_bSkipOnLoad = FALSE;
    m_nType = 0;
    m_nSubType = 0;
    m_fDuration = 0.0f;
    m_nExpireDay = 0;
    m_nExpireTime = 0;
    m_oidCreator = OBJECT_INVALID;
    m_pLinkLeft = NULL;
    m_pLinkRight = NULL;
    m_nCasterLevel = -1;
    m_nSpellId = SPELL_ID_INVALID;
    m_nParamInteger = NULL;
    m_nNumIntegers = 8;
    m_nParamInteger = new int[m_nNumIntegers];
    memset(m_nParamInteger, 0, m_nNumIntegers * 4);

    memset(m_nParamFloat, 0, sizeof(m_nParamFloat));

    for (int nString = 0; nString < 6; nString++)
    {
        m_sParamString[nString] = "";
    }

    for (int nObject = 0; nObject < 4; nObject++)
    {
        m_oidParamObjectID[nObject] = OBJECT_INVALID;
    }
}
// PC 0x00541610 GOG 0x00541730 Xbox 0x0020EDD0
CGameEffect::CGameEffect(CGameEffect* pEffect)
{
    m_nID = 0;
    m_bExposed = FALSE;
    m_nType = 0;
    m_nSubType = 0;
    m_fDuration = 0.0f;
    m_nExpireDay = 0;
    m_nExpireTime = 0;
    m_oidCreator = OBJECT_INVALID;
    m_pLinkLeft = NULL;
    m_pLinkRight = NULL;
    m_nParamInteger = NULL;
    m_nSpellId = SPELL_ID_INVALID;
    m_nCasterLevel = 0;
    SetNumIntegers(pEffect->m_nNumIntegers);

    memset(m_nParamFloat, 0, sizeof(m_nParamFloat));

    for (int nString = 0; nString < 6; nString++)
    {
        m_sParamString[nString] = "";
    }

    for (int nObject = 0; nObject < 4; nObject++)
    {
        m_oidParamObjectID[nObject] = OBJECT_INVALID;
    }

    m_nID = pEffect->m_nID;
    m_nSubType = pEffect->m_nSubType;
    m_fDuration = pEffect->m_fDuration;
    m_nExpireDay = pEffect->m_nExpireDay;
    m_nExpireTime = pEffect->m_nExpireTime;
    m_oidCreator = pEffect->m_oidCreator;
    m_nSpellId = pEffect->m_nSpellId;
    m_bSkipOnLoad = FALSE;
}
// PC 0x00541730 GOG 0x00541850 Xbox 0x0020EEC0
void CGameEffect::CopyEffect(CGameEffect* pEffect, BOOL bSkipIntegers)
{
    if (pEffect != NULL)
    {
        if (m_nID == 0)
        {
            m_nID = pEffect->m_nID;
        }

        m_nType = pEffect->m_nType;
        m_nSubType = pEffect->m_nSubType;
        m_bExposed = pEffect->m_bExposed;
        m_fDuration = pEffect->m_fDuration;
        m_nExpireDay = pEffect->m_nExpireDay;
        m_nExpireTime = pEffect->m_nExpireTime;
        m_oidCreator = pEffect->m_oidCreator;
        m_nSpellId = pEffect->m_nSpellId;
        m_nCasterLevel = pEffect->m_nCasterLevel;

        if (pEffect->m_pLinkLeft != NULL)
        {
            m_pLinkLeft = new CGameEffect(FALSE);
            m_pLinkLeft->CopyEffect(pEffect->m_pLinkLeft);
        }

        if (pEffect->m_pLinkRight != NULL)
        {
            m_pLinkRight = new CGameEffect(FALSE);
            m_pLinkRight->CopyEffect(pEffect->m_pLinkRight);
        }

        SetNumIntegers(pEffect->m_nNumIntegers);

        if (!bSkipIntegers)
        {
            for (int i = 0; i < m_nNumIntegers; i++)
            {
                m_nParamInteger[i] = pEffect->m_nParamInteger[i];
            }

            m_nParamFloat[0] = pEffect->m_nParamFloat[0];
            m_nParamFloat[1] = pEffect->m_nParamFloat[1];
            m_nParamFloat[2] = pEffect->m_nParamFloat[2];
            m_nParamFloat[3] = pEffect->m_nParamFloat[3];
            m_oidParamObjectID[0] = pEffect->m_oidParamObjectID[0];
            m_oidParamObjectID[1] = pEffect->m_oidParamObjectID[1];
            m_oidParamObjectID[2] = pEffect->m_oidParamObjectID[2];
            m_oidParamObjectID[3] = pEffect->m_oidParamObjectID[3];

            for (int j = 0; j < 6; j++)
            {
                m_sParamString[j] = pEffect->m_sParamString[j];
            }
        }
    }
}

// Dead code: not in the PC executable
CGameEffect& CGameEffect::operator=(const CGameEffect& cEffect)
{
    if (m_nID == 0)
    {
        m_nID = cEffect.m_nID;
    }

    m_nType = cEffect.m_nType;
    m_nSubType = cEffect.m_nSubType;
    m_bExposed = cEffect.m_bExposed;
    m_fDuration = cEffect.m_fDuration;
    m_nExpireDay = cEffect.m_nExpireDay;
    m_nExpireTime = cEffect.m_nExpireTime;
    m_oidCreator = cEffect.m_oidCreator;
    m_nSpellId = cEffect.m_nSpellId;

    if (cEffect.m_pLinkLeft != NULL)
    {
        m_pLinkLeft = new CGameEffect(FALSE);
        m_pLinkLeft->CopyEffect(cEffect.m_pLinkLeft);
    }

    if (cEffect.m_pLinkRight != NULL)
    {
        m_pLinkRight = new CGameEffect(FALSE);
        m_pLinkRight->CopyEffect(cEffect.m_pLinkRight);
    }

    SetNumIntegers(cEffect.m_nNumIntegers);

    for (int i = 0; i < m_nNumIntegers; i++)
    {
        m_nParamInteger[i] = cEffect.m_nParamInteger[i];
    }

    m_nParamFloat[0] = cEffect.m_nParamFloat[0];
    m_nParamFloat[1] = cEffect.m_nParamFloat[1];
    m_nParamFloat[2] = cEffect.m_nParamFloat[2];
    m_nParamFloat[3] = cEffect.m_nParamFloat[3];
    m_oidParamObjectID[0] = cEffect.m_oidParamObjectID[0];
    m_oidParamObjectID[1] = cEffect.m_oidParamObjectID[1];
    m_oidParamObjectID[2] = cEffect.m_oidParamObjectID[2];
    m_oidParamObjectID[3] = cEffect.m_oidParamObjectID[3];

    for (int j = 0; j < 6; j++)
    {
        m_sParamString[j] = cEffect.m_sParamString[j];
    }

    return *this;
}

// Dead code: not in the PC executable
BOOL CGameEffect::operator==(const CGameEffect& cEffect) const
{
    int i;

    if (m_nID != cEffect.m_nID || m_nType != cEffect.m_nType ||
        m_nSubType != cEffect.m_nSubType ||
        m_oidCreator != cEffect.m_oidCreator ||
        m_nSpellId != cEffect.m_nSpellId ||
        m_nNumIntegers != cEffect.m_nNumIntegers)
    {
        return FALSE;
    }

    for (i = 0; i < m_nNumIntegers; i++)
    {
        if (m_nParamInteger[i] != cEffect.m_nParamInteger[i])
        {
            return FALSE;
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (m_nParamFloat[i] != cEffect.m_nParamFloat[i])
        {
            return FALSE;
        }
    }

    for (i = 0; i < 4; i++)
    {
        if (m_oidParamObjectID[i] != cEffect.m_oidParamObjectID[i])
        {
            return FALSE;
        }
    }

    for (i = 0; i < 6; i++)
    {
        if (m_sParamString[i] != cEffect.m_sParamString[i])
        {
            return FALSE;
        }
    }

    return TRUE;
}

// Dead code: not in the PC executable
BOOL CGameEffect::operator!=(const CGameEffect& cEffect) const
{
    return !(*this == cEffect);
}
// PC 0x005418E0 GOG 0x00541A00 Xbox 0x0020F020
void CGameEffect::UpdateLinked()
{
    if (m_pLinkLeft != NULL)
    {
        switch (m_nSubType & SUBTYPE_MASK)
        {
        case SUBTYPE_MAGICAL:
            m_pLinkLeft->m_nSubType =
                (m_pLinkLeft->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                SUBTYPE_MAGICAL;
            break;
        case SUBTYPE_SUPERNATURAL:
            m_pLinkLeft->m_nSubType =
                (m_pLinkLeft->m_nSubType & ~SUBTYPE_MAGICAL) |
                SUBTYPE_SUPERNATURAL;
            break;
        case SUBTYPE_MASK:
            m_pLinkLeft->m_nSubType |= SUBTYPE_MASK;
            break;
        }

        m_pLinkLeft->UpdateLinked();
        m_pLinkLeft->SetCreator(m_oidCreator);
        float fDuration = m_fDuration;
        m_pLinkLeft->m_fDuration = fDuration;
        m_pLinkLeft->m_nSubType ^=
            ((m_pLinkLeft->m_nSubType ^ m_nSubType) & DURATION_MASK);
        m_pLinkLeft->m_nExpireDay = m_nExpireDay;
        m_pLinkLeft->m_nExpireTime = m_nExpireTime;
        m_pLinkLeft->m_nSpellId = m_nSpellId;
        m_pLinkLeft->m_nID = m_nID;
    }

    if (m_pLinkRight != NULL)
    {
        switch (m_nSubType & SUBTYPE_MASK)
        {
        case SUBTYPE_MAGICAL:
            m_pLinkRight->m_nSubType =
                (m_pLinkRight->m_nSubType & ~SUBTYPE_SUPERNATURAL) |
                SUBTYPE_MAGICAL;
            break;
        case SUBTYPE_SUPERNATURAL:
            m_pLinkRight->m_nSubType =
                (m_pLinkRight->m_nSubType & ~SUBTYPE_MAGICAL) |
                SUBTYPE_SUPERNATURAL;
            break;
        case SUBTYPE_MASK:
            m_pLinkRight->m_nSubType |= SUBTYPE_MASK;
            break;
        }

        m_pLinkRight->UpdateLinked();
        m_pLinkRight->SetCreator(m_oidCreator);
        float fDuration = m_fDuration;
        m_pLinkRight->m_fDuration = fDuration;
        m_pLinkRight->m_nSubType ^=
            ((m_pLinkRight->m_nSubType ^ m_nSubType) & DURATION_MASK);
        m_pLinkRight->m_nExpireDay = m_nExpireDay;
        m_pLinkRight->m_nExpireTime = m_nExpireTime;
        m_pLinkRight->m_nSpellId = m_nSpellId;
        m_pLinkRight->m_nID = m_nID;
    }
}
// PC 0x00541A40 GOG 0x00541B60 Xbox 0x0020F180
void CGameEffect::LoadGameEffect(CResGFF* pRes, CResStruct* pStruct)
{
    CResList list;
    CResStruct element;
    CExoString sValue;
    BOOL bSuccess;
#ifdef _XBOX
    int nValue;
#endif

    m_nID = pRes->ReadFieldDWORD64(pStruct, "Id", bSuccess);
    int nType = pRes->ReadFieldWORD(pStruct, "Type", bSuccess);
    m_nType = nType;
    m_nSubType = pRes->ReadFieldWORD(pStruct, "SubType", bSuccess);
    m_fDuration = pRes->ReadFieldFLOAT(pStruct, "Duration", bSuccess);
    int nSkip = pRes->ReadFieldBYTE(pStruct, "SkipOnLoad", bSuccess);
    m_bSkipOnLoad = nSkip;
    unsigned long nExpireDay =
        pRes->ReadFieldDWORD(pStruct, "ExpireDay", bSuccess);
    unsigned long nExpireTime =
        pRes->ReadFieldDWORD(pStruct, "ExpireTime", bSuccess);
    m_nExpireDay = nExpireDay;
    m_nExpireTime = nExpireTime;
    SetCreator(pRes->ReadFieldDWORD(pStruct, "CreatorId", bSuccess));
    m_nSpellId = pRes->ReadFieldDWORD(pStruct, "SpellId", bSuccess);
    m_bExposed = pRes->ReadFieldINT(pStruct, "IsExposed", bSuccess);
    SetNumIntegers(pRes->ReadFieldINT(pStruct, "NumIntegers", bSuccess));

    if (GetEffectType() == CSWSEffectListHandler::EFFECT_DAMAGE &&
        m_nNumIntegers < 21)
    {
        unsigned int nOldNum = m_nNumIntegers - 6;

        if (pRes->GetList(&list, pStruct, "IntList") == TRUE)
        {
            unsigned int nIndex = 0;
            unsigned int nElement = 0;

            do
            {
                if (nIndex < nOldNum)
                {
                    if (nElement < pRes->GetListCount(&list))
                    {
                        pRes->GetListElement(&element, &list, nElement);
#ifdef _XBOX
                        nValue = pRes->ReadFieldINT(&element, "Value", bSuccess);
                        SetInteger(nElement, nValue);
#else
                        m_nParamInteger[nElement] =
                            pRes->ReadFieldINT(&element, "Value", bSuccess);
#endif
                        nElement++;
                        nIndex++;
                    }
                }
                else if (nIndex < 15)
                {
#ifdef _XBOX
                    SetInteger(nElement, 0);
#else
                    m_nParamInteger[nElement] = 0;
#endif
                    nIndex++;
                }
                else
                {
                    if (nElement < pRes->GetListCount(&list))
                    {
                        pRes->GetListElement(&element, &list, nElement);
#ifdef _XBOX
                        nValue = pRes->ReadFieldINT(&element, "Value", bSuccess);
                        SetInteger(nElement, nValue);
#else
                        m_nParamInteger[nElement] =
                            pRes->ReadFieldINT(&element, "Value", bSuccess);
#endif
                        nElement++;
                        nIndex++;
                    }
                }
            } while (nIndex < 21);
        }

        SetNumIntegers(21);
    }
    else
    {
        if (m_nNumIntegers > 0 && pRes->GetList(&list, pStruct, "IntList") == TRUE)
        {
            for (unsigned int i = 0; i < pRes->GetListCount(&list); i++)
            {
                pRes->GetListElement(&element, &list, i);
#ifdef _XBOX
                nValue = pRes->ReadFieldINT(&element, "Value", bSuccess);
                SetInteger(i, nValue);
#else
                m_nParamInteger[i] =
                    pRes->ReadFieldINT(&element, "Value", bSuccess);
#endif
            }
        }
    }

    if (pRes->GetList(&list, pStruct, "FloatList") == TRUE)
    {
        unsigned int j = 0;
        float* pFloat = m_nParamFloat;
        for (; j < 4; j++, pFloat++)
        {
            pRes->GetListElement(&element, &list, j);
#ifdef _XBOX
            SetFloat(j, pRes->ReadFieldFLOAT(&element, "Value", bSuccess));
#else
            *pFloat = pRes->ReadFieldFLOAT(&element, "Value", bSuccess);
#endif
        }
    }

    if (pRes->GetList(&list, pStruct, "StringList") == TRUE)
    {
        unsigned int k = 0;
        CExoString* pString = m_sParamString;
        for (; k < 6; k++, pString++)
        {
            pRes->GetListElement(&element, &list, k);
            {
                CExoString sDefault("");
                sValue = pRes->ReadFieldCExoString(&element, "Value", bSuccess,
                                                   sDefault);
            }
#ifdef _XBOX
            SetString(k, sValue);
#else
            *pString = sValue;
#endif
        }
    }

    if (pRes->GetList(&list, pStruct, "ObjectList") == TRUE)
    {
        unsigned int m = 0;
        OBJECT_ID* pObject = m_oidParamObjectID;
        for (; m < 4; m++, pObject++)
        {
            pRes->GetListElement(&element, &list, m);
#ifdef _XBOX
            SetObjectID(m, pRes->ReadFieldDWORD(&element, "Value", bSuccess));
#else
            *pObject = pRes->ReadFieldDWORD(&element, "Value", bSuccess);
#endif
        }
    }
}
// PC 0x00541E90 GOG 0x00541FB0 Xbox 0x0020F610
void CGameEffect::SetLinked(CGameEffect* pLeft, CGameEffect* pRight)
{
    m_pLinkLeft = pLeft;
    m_pLinkRight = pRight;
    UpdateLinked();
}
