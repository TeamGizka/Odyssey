///////////////////////////////////////////////////////////////////////////////
//  ccreature.cpp
//
//  The creatures of the game world.
///////////////////////////////////////////////////////////////////////////////

#include "CCreature.h"
#include "cgameeffect.h"
#include "creplayanimstate.h"

#define AMBIENT_SOUND_CLAP      0
#define AMBIENT_SOUND_MUSKET    1
#define AMBIENT_SOUND_DOG       2

// PC 0x004B6200
void WeaponHitGroundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CCreature*)pUserData)->m_cSoundSource.PlayOneShotCue("SND_wpn_gnd", -1);
}

// PC 0x004B6270
void SoundSetEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CGameObject* pGameObject = (CGameObject*)pUserData;

    int nEvent = (int)pEventData;
    if (nEvent == 0)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_BATTLECRY);
    }
    else if (nEvent == 1)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_FIRE);
    }
    else if (nEvent == 2)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_VICTORY);
    }
    else if (nEvent == 3)
    {
        pGameObject->SoundSource_PlaySoundSet(SOUNDSET_ENTRY_EVADE);
    }
}

// PC 0x004B62F0
void AmbientSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    CCreature* pCreature = (CCreature*)pUserData;

    int nSound = (int)pEventData;
    if (nSound == AMBIENT_SOUND_CLAP)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("amb_clap", -1);
    }
    else if (nSound == AMBIENT_SOUND_MUSKET)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("pl_musket_fire", -1);
    }
    else if (nSound == AMBIENT_SOUND_DOG)
    {
        pCreature->m_cSoundSource.PlayOneShotCue("dog", -1);
    }
}

// PC 0x004B63C0
void JumpSoundEvent(CAurObject* pObject, char* szEvent, void* pUserData, void* pEventData)
{
    ((CGameObject*)pUserData)->SoundSource_PlayOneShotCue("genconcutscene", -1);
}

// PC 0x004B6490
void CCreature::DeleteReplayModelAnimState()
{
    if (m_pReplayModelAnimState)
    {
        delete[] m_pReplayModelAnimState->m_cBase.m_pAnims;
        delete[] m_pReplayModelAnimState->m_cHead.m_pAnims;
        delete[] m_pReplayModelAnimState->m_cWeapon.m_pAnims;
        delete m_pReplayModelAnimState;
        m_pReplayModelAnimState = NULL;
    }
}

// PC 0x004B6890
void CCreature::CreateStaticCResObject()
{
    m_pStaticCResObject = g_pExoResMan->GetResObject(m_cResRef, RESTYPE_CRE);
    if (!m_pStaticCResObject)
    {
        m_pStaticCResObject = new CResCreature();
        strncpy(((CResCreature*)m_pStaticCResObject)->m_szFileType, "CRE ", 4);
        g_pExoResMan->SetResObject(m_cResRef, RESTYPE_CRE, m_pStaticCResObject);
    }
    m_pStaticCResObject->Demand();
}

// PC 0x004B6A00
void CCreature::Hilite()
{
    m_bHilited = TRUE;

    if (!GetCGameObject_VisualEffects()->HasVisualEffectApplied(VFX_SELECTED_AIOPPONENT))
    {
        GetCGameObject_VisualEffects()->Create(VFX_SELECTED_AIOPPONENT, FALSE, EFFECT_LOD_NEVER, 0, 0, -1, "HeadBone", "Root", Vector(0.0f, 0.0f, 1.0f));
    }
}

// PC 0x004B6AE0
void CCreature::Unhilite()
{
    m_bHilited = FALSE;
    GetCGameObject_VisualEffects()->Destroy(VFX_SELECTED_AIOPPONENT);
}

// PC 0x004B6B00
int CCreature::GetStatBase(int nStat)
{
    int nValue = 0;

    switch (nStat)
    {
        case STAT_HEALTH:
            nValue = GetHealthBase();
            break;
        case STAT_CHI:
            nValue = GetChiBase();
            break;
        case STAT_FOCUS:
            nValue = GetFocusBase();
            break;
        case STAT_DRUNK:
            nValue = GetDrunkBase();
            break;
    }

    return nValue;
}

// PC 0x004B6D20
void CCreature::RemoveDyingEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DYING, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004B6D40
void CCreature::RemoveDeathEffect()
{
    CGameEffect* pEffect = m_cEffects.FindEffect(EFFECT_TYPE_DEATH, -1);
    if (pEffect)
    {
        m_cEffects.RemoveEffect(pEffect);
    }
}

// PC 0x004B8130
void CCreature::SetCombatProbabilities(float* pProbabilities)
{
    m_fProbabilityAttack = pProbabilities[0];
    m_fProbabilityBlock = pProbabilities[1];
    m_fProbabilityHeal = pProbabilities[2];
    m_fProbabilityMove = pProbabilities[3];
    m_fProbabilitySwitchStyle = pProbabilities[4];
    m_fProbabilityIdle = pProbabilities[5];
}

// PC 0x004B87E0
void CCreature::ResetAppearanceType()
{
    m_nAppearance = ((CResCreature*)m_pStaticCResObject)->m_nAppearance;
}

// PC 0x004B8840
BOOL CCreature::GetIsNeutral()
{
    BOOL bNeutral = FALSE;
    int nFaction = GetCGameObject_AI()->m_nFaction;
    if (nFaction == STANDARD_FACTION_NEUTRAL || nFaction < 0 || nFaction > STANDARD_FACTION_LAST)
    {
        bNeutral = TRUE;
    }
    return bNeutral;
}

// PC 0x004B8960
BOOL CCreature::GetIsHenchman()
{
    return m_bIsHenchman;
}

// PC 0x004B8E70
void CCreature::SetTravelGiver(int bTravelGiver)
{
    m_bTravelGiver = bTravelGiver;
}
