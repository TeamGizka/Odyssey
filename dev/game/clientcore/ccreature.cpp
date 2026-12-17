#include "ccreature.h"

// PC 0x0069E480
void CCCreature::SetIsHero(bool a_bIsHero)
{
    m_bIsHero = a_bIsHero;
}

// PC 0x0069EE60
void CCCreature::SetTurning(bool a_bTurning)
{
    m_bTurnStateSet = true;
    m_bTurning = a_bTurning;
}

// PC 0x0069F170
int CCCreature::GetLevelOfDetail() const
{
    return CCObject::GetLevelOfDetail();
}

// PC 0x0069F1D0
void CCCreature::SetWeaponState(int nWeaponState)
{
    CCObject::SetWeaponState(nWeaponState);
}

// PC 0x006A0160
AttackImpactData* CCCreature::GetMainHandAttackImpact()
{
    return m_ScriptEvents.GetAttackImpact(0);
}

// PC 0x006A0170
AttackImpactData* CCCreature::GetOffHandAttackImpact()
{
    return m_ScriptEvents.GetAttackImpact(1);
}

// PC 0x006A0180
CommandEventData* CCCreature::GetCommandData()
{
    return m_ScriptEvents.GetCommandData();
}

// PC 0x006A0190
void CCCreature::OnOrientationChanged()
{
    CCObject::OnOrientationChanged();
    SetTurning(false);
}

// PC 0x006A0EA0
void CCCreature::SetSelectable(bool bSelectable)
{
    if (bSelectable != CCObject::m_bSelectable)
    {
        CCObject::SetSelectable(bSelectable);
        if (bSelectable)
        {
            m_fSelectionTimer = -1.0f;
        }
    }
}

// PC 0x006B8450
void CCCreature::SetGroupId(int nGroupId)
{
    int nOldGroupId = m_nGroupId;
    if (nOldGroupId != nGroupId)
    {
        m_nGroupId = nGroupId;
        OnGroupIdChanged(nOldGroupId, nGroupId);
    }
}
