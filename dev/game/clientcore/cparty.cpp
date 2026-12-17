#include "cparty.h"
#include "ccreature.h"
#include "carea.h"
#include "cclientexoapp.h"
#include "MutableGFF.h"
#include "m2da.h"
#include "sscriptevent.h"
#include "GameModeController.h"
#include "../OnlineFeatures/OnlineFeatures.h"
#include "../GUI/GUIManager.h"
#include "../GUI/GUIMessages.h"

// PC 0x0062F260
void CCParty::FocusCameraOn(unsigned int a_nId)
{
    if (g_pAppManager->m_pPlayer != 0)
    {
        CCObject* pObject = g_pAppManager->GetObjectById(a_nId);
        pObject->SetAsCameraTarget();
        if (g_pAppManager != 0)
        {
            Messages::Send(FocusCameraOnObject(a_nId), g_pAppManager->m_pGameModeController);
        }
    }
    OnChanged();
}

// PC 0x0062F320
void CCParty::LoadFromGFF(MutableGFF& a_GFF)
{
    if (a_GFF.IsValid())
    {
        MutableGFF gameData;
        a_GFF.GetStruct(gameData, GFF_FIELD_PARTY_GAME_DATA);
        if (gameData.IsValid())
        {
            CreateGameData();
            if (m_pGameData != 0)
            {
                m_pGameData->LoadFromGFF(gameData);
            }
        }
        if (m_pInventory != 0)
        {
            m_pInventory->LoadFromGFF(a_GFF);
        }
    }
    OnChanged();
}

// PC 0x0062F390
unsigned int CCParty::GetHero() const
{
    return m_attrHero.GetValue();
}

// PC 0x0062F3A0
Messages::Message* HideAlertMessage::Clone() const
{
    return new HideAlertMessage(*this);
}

// PC 0x0062F410
const ECBase::ECString& HideAlertMessage::GetName() const
{
    static ECBase::ECString s_sName(L"HideAlertMessage");
    return s_sName;
}

// PC 0x0062F480
Messages::Message* HideUberAlertMessage::Clone() const
{
    return new HideUberAlertMessage(*this);
}

// PC 0x0062F4F0
const ECBase::ECString& HideUberAlertMessage::GetName() const
{
    static ECBase::ECString s_sName(L"HideUberAlertMessage");
    return s_sName;
}

// PC 0x0062F820
void CCParty::OnItemAddFailed(const bool& a_bFull)
{
    if (m_bBackpackFullReported || OnlineFeatures::GetInstance() == 0)
    {
        return;
    }
    Inventory* pInventory = m_pInventory;
    if (pInventory == 0 || pInventory->m_attrBackpack.GetValue() == 0)
    {
        return;
    }
    Backpack* pBackpack = pInventory->m_attrBackpack.GetValue();
    if (a_bFull)
    {
        return;
    }
    unsigned int nMaxSize = pBackpack->m_attrMaxSize.GetValue();
    if (pBackpack->GetUsedSlotCount() < nMaxSize)
    {
        return;
    }
    CCCreature* pHero = g_pAppManager->GetCreatureById(GetLeader());
    if (pHero == 0 || pHero->GetArea() == 0)
    {
        return;
    }
    ECBase::ECString sTelemetry;
    sTelemetry.Format(L"%s/%.2f/%.2f", pHero->GetArea()->m_sName.CStr(), pHero->m_vPosition.x, pHero->m_vPosition.y);
    OnlineFeatures::GetInstance()->GetTelemetry()->SendEvent(TELEMETRY_CATEGORY_GAME, TELEMETRY_EVENT_BACKPACK_FULL, sTelemetry, 0);
    m_bBackpackFullReported = true;
}

// PC 0x0062F9B0
int CCParty::GetPoolMemberCount() const
{
    return m_attrPoolMembers.Get().GetSize();
}

// PC 0x0062F9D0
int CCParty::GetPartySize() const
{
    return m_aMembers.GetSize();
}

// PC 0x0062F9F0
bool CCParty::IsPerceivingHostiles() const
{
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0 && pCreature->IsPerceivingHostiles())
        {
            return true;
        }
    }
    return false;
}

// PC 0x0062FA70
void CCParty::AddItemToMembers(CCItem* a_pItem)
{
    int nAbility = a_pItem->m_attrAbilityID.GetValue();
    if (nAbility == ABILITY_INVALID)
    {
        return;
    }
    CCCreature* pHero = g_pAppManager->GetCreatureById(GetHero());
    if (pHero == 0)
    {
        return;
    }
    if (pHero->m_attrStats.GetValue()->HasAbility(nAbility, a_pItem->m_sTag, (unsigned int)-1))
    {
        return;
    }
    const ECBase::ECDynArray<unsigned int>& aPool = m_attrPoolMembers.Get();
    for (unsigned int i = 0; i < aPool.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(aPool[i]);
        if (pCreature != 0)
        {
            pCreature->GrantItemAbility(nAbility, a_pItem);
        }
    }
}

// PC 0x0062FB40
void CCParty::RemoveItemFromMembers(CCItem* a_pItem)
{
    if (a_pItem == 0)
    {
        return;
    }
    int nAbility = a_pItem->m_attrAbilityID.GetValue();
    if (nAbility == ABILITY_INVALID || m_aMembers.GetSize() == 0)
    {
        return;
    }
    CCCreature* pFirst = g_pAppManager->GetCreatureById(m_aMembers[0]);
    if (!pFirst->m_attrStats.GetValue()->HasAbility(nAbility, a_pItem->m_sTag, a_pItem->GetId()))
    {
        return;
    }
    CCItem* pSource = pFirst->FindAbilityItem(nAbility, a_pItem->m_sTag, true);
    if (pSource != 0)
    {
        for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
        {
            CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
            if (pCreature != 0)
            {
                pCreature->GrantItemAbility(nAbility, pSource);
            }
        }
    }
    else
    {
        bool bKeep = pFirst->FindAbilityItem(nAbility, a_pItem->m_sTag, false) != 0;
        for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
        {
            CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
            if (pCreature != 0)
            {
                pCreature->RevokeItemAbility(nAbility, a_pItem->m_sTag, bKeep);
            }
        }
        Messages::Send(GUI::ForceInventoryRefreshMessage(), g_pAppManager->m_pGUIManager);
    }
}

// PC 0x0062FD10
CCArea* CCParty::GetLeaderArea() const
{
    if (m_aMembers.GetSize() != 0)
    {
        CCCreature* pLeader = g_pAppManager->GetCreatureById(g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1);
        if (pLeader != 0)
        {
            return pLeader->GetCurrentArea();
        }
    }
    return 0;
}

// PC 0x0062FD60
void CCParty::UpdateMemberStatus()
{
    const ECBase::ECDynArray<unsigned int>& aMembers = m_attrInCamp.GetValue() ? m_attrPoolMembers.Get() : m_aMembers;
    bool bQuickbarEventSent = false;
    for (unsigned int i = 0; i < aMembers.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(aMembers[i]);
        if (pCreature == 0)
        {
            continue;
        }
        pCreature->m_attrStats.GetValue()->UpdateAbilities();
        pCreature->m_attrStats.GetValue()->UpdateModifiers();
        pCreature->UpdateQuickbars();
        CreatureQuickbarSet* pQuickbars = pCreature->m_attrQuickbars.GetValue();
        if (pQuickbars->m_attrMainQuickbar.GetValue()->m_bDirty)
        {
            pQuickbars->m_attrMainQuickbar.Notify();
            pQuickbars->m_attrMainQuickbar.GetValue()->m_bDirty = false;
        }
        if (pQuickbars->m_attrCombatQuickbar.GetValue()->m_bDirty)
        {
            pQuickbars->m_attrCombatQuickbar.Notify();
            pQuickbars->m_attrCombatQuickbar.GetValue()->m_bDirty = false;
        }
        if (pQuickbars->m_attrAbilityQuickbar.GetValue()->m_bDirty)
        {
            pQuickbars->m_attrAbilityQuickbar.Notify();
            pQuickbars->m_attrAbilityQuickbar.GetValue()->m_bDirty = false;
            if (!bQuickbarEventSent && g_pAppManager != 0 && g_pAppManager->GetModule() != 0)
            {
                CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
                if (pAIMaster != 0)
                {
                    unsigned int nModule = g_pAppManager->GetModule()->GetId();
                    CScriptEvent* pEvent = new CScriptEvent();
                    pEvent->m_nEventType = EVENT_TYPE_QUICKBAR_CHANGED;
                    pEvent->m_nCaller = nModule;
                    pEvent->SetObject(0, pQuickbars->m_attrAbilityQuickbar.GetValue()->m_attrOwner.GetValue());
                    pAIMaster->AddEventDeltaTime(0, 0, nModule, nModule, EVENT_TYPE_SCRIPT, pEvent);
                }
                bQuickbarEventSent = true;
            }
        }
        pCreature->UpdateTactics();
        if (pCreature->GetController() != 0)
        {
            pCreature->GetController()->Refresh();
        }
    }
}

// PC 0x0062FFC0
int CCParty::GetSelectedMask() const
{
    const ECBase::ECDynArray<CCCreature*>& aCreatures = m_attrSelectedCreatures.Get();
    int nMask = -1;
    for (unsigned int i = 0; i < aCreatures.GetSize(); i++)
    {
        if (aCreatures[i] != 0)
        {
            nMask &= aCreatures[i]->GetEffectMask();
        }
    }
    return nMask;
}

// PC 0x00630040
void CCParty::ApplyMemberQuickbars()
{
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0)
        {
            pCreature->UpdatePartyStatus();
        }
    }
}

// PC 0x006300B0
void CCParty::ClearMemberQuickbars()
{
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0)
        {
            pCreature->RefreshQuickbar();
        }
    }
}

// PC 0x00630120
bool CCParty::GetMemberNear(const Vector3& a_vPosition, float a_fRangeSquared, unsigned int& a_nId) const
{
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0)
        {
            Vector3 vDelta = a_vPosition - pCreature->m_vPosition;
            if (a_fRangeSquared > vDelta.x * vDelta.x + vDelta.y * vDelta.y + 0.0f * 0.0f)
            {
                a_nId = m_aMembers[i];
                return true;
            }
        }
    }
    a_nId = (unsigned int)-1;
    return false;
}

// PC 0x00630240
void CCParty::SetHero(CCCreature* a_pHero)
{
    if (a_pHero == 0)
    {
        return;
    }
    m_sHeroName = ((TlkString&)a_pHero->m_attrName.Get()).GetString();
    m_attrHero.Set(a_pHero->GetId());
    int nBackground = 0;
    CCCreatureStats* pStats = a_pHero->m_attrStats.GetValue();
    if (pStats != 0)
    {
        nBackground = pStats->GetBackground();
    }
    int nStrRef = 0;
    if (g_pRules->m_p2DArrays->Get2DA(ECBase::ECString("background_defaults"))->GetInteger(nBackground, TWODA_COLUMN_NAME_STRREF, nStrRef))
    {
        TlkString sBackground(nStrRef);
        m_sHeroBackground = sBackground.GetString();
    }
}

// PC 0x00630380
void CCParty::SetInventoryOwner(unsigned int a_nId)
{
    if (m_pInventory != 0 && m_pInventory->m_attrBackpack.GetValue() != 0)
    {
        m_pInventory->m_attrBackpack.Get()->m_attrOwner.Set(a_nId);
    }
}

// PC 0x00630580
PartyMemberApproval::PartyMemberApproval()
    : m_attrObjectID(0)
    , m_attrApproval(0)
    , m_attrDesc(TlkString())
{
    RegisterMember(L"ObjectID", &m_attrObjectID);
    RegisterMember(L"Approval", &m_attrApproval);
    RegisterMember(L"Desc", &m_attrDesc);
}

// PC 0x00630790
PartyMemberApproval::~PartyMemberApproval()
{
}

// PC 0x00630B80
PartyPickerEntry::PartyPickerEntry()
    : m_attrObjectID(0)
    , m_attrTag(ECBase::ECString())
    , m_attrState(0)
    , m_attrName(TlkString())
    , m_attrCreature(0)
{
    RegisterMember(L"ObjectID", &m_attrObjectID);
    RegisterMember(L"Tag", &m_attrTag);
    RegisterMember(L"State", &m_attrState);
    RegisterMember(L"Name", &m_attrName);
    RegisterMember(L"Creature", &m_attrCreature);
}

// PC 0x00630EA0
PartyPickerEntry::~PartyPickerEntry()
{
}

// PC 0x00630F60
void CCParty::Update(float a_fDeltaTime)
{
    m_fUpdateTimer += a_fDeltaTime;
    m_fTotalTime += a_fDeltaTime;
    if (m_fUpdateTimer > 0.5f)
    {
        m_fUpdateTimer = 0.0f;
        if (GetPartySize() > 1 || m_aNonPartyMembers.GetSize() != 0)
        {
            m_pFormation->Update(this);
        }
        if (m_bInventoryFull)
        {
            m_bInventoryFull = false;
            if (g_pAppManager != 0 && g_pAppManager->GetModule() != 0 && g_pAppManager->m_pServerAIMaster != 0)
            {
                unsigned int nModule = g_pAppManager->GetModule()->GetId();
                CScriptEvent* pEvent = new CScriptEvent();
                pEvent->m_nEventType = EVENT_TYPE_INVENTORY_FULL;
                pEvent->m_nCaller = nModule;
                g_pAppManager->m_pServerAIMaster->AddEvent(nModule, nModule, EVENT_TYPE_SCRIPT, pEvent);
            }
        }
    }
    g_pAppManager->m_ProgressDisplay.Update(a_fDeltaTime, false);
}

// PC 0x006310C0
void CCParty::RegisterWithGUI()
{
    RegisterType();
    GUI::GUIManager::GetInstance()->RegisterMember(L"Party", this);
    Messages::Observer::Observe(m_attrSelectedCreatures.GetObservable());
    OnChanged();
}

// PC 0x006311A0
void CCParty::ChangeApproval(unsigned int a_nId, int a_nChange)
{
    ECBase::ECDynArray<PartyMemberApproval*>& aApproval = (ECBase::ECDynArray<PartyMemberApproval*>&)m_attrApproval.Get();
    unsigned int nCount = aApproval.GetSize();
    for (unsigned int i = 0; i < nCount; i++)
    {
        PartyMemberApproval* pApproval = aApproval[i];
        if (pApproval != 0 && pApproval->m_attrObjectID.GetValue() == a_nId)
        {
            int nApproval;
            if (a_nChange + pApproval->m_attrApproval.GetValue() > APPROVAL_MIN && a_nChange + pApproval->m_attrApproval.GetValue() >= APPROVAL_MAX)
            {
                nApproval = APPROVAL_MAX;
            }
            else if (a_nChange + pApproval->m_attrApproval.GetValue() <= APPROVAL_MIN)
            {
                nApproval = APPROVAL_MIN;
            }
            else
            {
                nApproval = a_nChange + pApproval->m_attrApproval.GetValue();
            }
            pApproval->m_attrApproval.Set(nApproval);
            break;
        }
    }
    m_attrApproval.Notify();
}

// PC 0x00631290
void CCParty::SetApprovalDescription(unsigned int a_nId, const TlkString& a_Desc)
{
    ECBase::ECDynArray<PartyMemberApproval*>& aApproval = (ECBase::ECDynArray<PartyMemberApproval*>&)m_attrApproval.Get();
    unsigned int nCount = aApproval.GetSize();
    for (unsigned int i = 0; i < nCount; i++)
    {
        if (aApproval[i] != 0 && aApproval[i]->m_attrObjectID.GetValue() == a_nId)
        {
            (TlkString&)aApproval[i]->m_attrDesc.Get() = a_Desc;
            break;
        }
    }
    m_attrApproval.Notify();
}

// PC 0x006313A0
void CCParty::OnItemAdded(CCItem* a_pItem)
{
    ItemPossessor::OnItemAdded(a_pItem);
    Backpack* pBackpack = m_pInventory->m_attrBackpack.Get();
    if (pBackpack != 0 && pBackpack->GetItemCount() >= pBackpack->m_attrMaxSize.GetValue())
    {
        m_bInventoryFull = true;
    }
    if ((g_nInventoryFlags & INVENTORY_FLAG_NO_PLAYER_NOTIFY) == 0)
    {
        CCCreature* pPlayer = g_pAppManager->GetCreatureById(g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1);
        if (pPlayer != 0)
        {
            pPlayer->NotifyItemAdded(a_pItem);
        }
        if ((g_nInventoryFlags & INVENTORY_FLAG_NO_ALERT) == 0)
        {
            m_Notifications.OnItemAcquired(a_pItem);
        }
    }
    if ((g_nInventoryFlags & INVENTORY_FLAG_NOT_NEW) == 0)
    {
        a_pItem->m_attrNewlyAcquired.Set(true);
    }
    if (a_pItem->m_attrAbilityID.GetValue() != ABILITY_INVALID)
    {
        AddItemToMembers(a_pItem);
    }
}

// PC 0x00631470
void CCParty::OnItemRemoved(CCItem* a_pItem)
{
    ItemPossessor::OnItemRemoved(a_pItem);
    CCCreature* pPlayer = g_pAppManager->GetCreatureById(g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1);
    if (pPlayer != 0)
    {
        pPlayer->NotifyItemRemoved(a_pItem);
    }
    if (a_pItem->m_attrAbilityID.GetValue() != ABILITY_INVALID)
    {
        RemoveItemFromMembers(a_pItem);
    }
}

// PC 0x006316D0
bool CCParty::IsMemberId(unsigned int a_nId) const
{
    if (a_nId == (unsigned int)-1)
    {
        return false;
    }
    return m_aMembers.Contains(a_nId);
}

// PC 0x006316F0
bool CCParty::IsPoolMember(unsigned int a_nId) const
{
    return m_attrPoolMembers.Get().Contains(a_nId);
}

// PC 0x00631710
void CCParty::ShowMemberWeapons()
{
    int nCount = GetPoolMemberCount();
    for (int i = 0; i < nCount; i++)
    {
        unsigned int nId = m_attrPoolMembers.Get()[i];
        if (!m_aMembers.Contains(nId))
        {
            CCCreature* pCreature = g_pAppManager->GetCreatureById(nId);
            if (pCreature != 0)
            {
                pCreature->ShowWeapons();
            }
        }
    }
}

// PC 0x006317A0
void CCParty::HideMemberWeapons()
{
    int nCount = GetPoolMemberCount();
    for (int i = 0; i < nCount; i++)
    {
        unsigned int nId = m_attrPoolMembers.Get()[i];
        if (!m_aMembers.Contains(nId))
        {
            CCCreature* pCreature = g_pAppManager->GetCreatureById(nId);
            if (pCreature != 0)
            {
                pCreature->HideWeapons();
            }
        }
    }
}

// PC 0x00631830
int CCParty::IsMember(unsigned int a_nId) const
{
    return m_aMembers.Contains(a_nId);
}

// PC 0x00631850
int CCParty::FindMember(unsigned int a_nId) const
{
    return m_aMembers.Find(a_nId);
}

// PC 0x00631870
int CCParty::IsNonPartyMember(unsigned int a_nId) const
{
    return m_aNonPartyMembers.Contains(a_nId);
}

// PC 0x00631D90
int CCParty::GetFollowerIndex(unsigned int a_nLeader, unsigned int a_nFollower)
{
    int nFollower = FindMember(a_nFollower);
    int nLeader = FindMember(a_nLeader);
    if (nLeader == 0)
    {
        return nFollower - 1;
    }
    if (nLeader > 0)
    {
        return nLeader - 1;
    }
    int nPartySize = GetPartySize();
    int nNonParty = m_aNonPartyMembers.Find(a_nLeader);
    if (nNonParty < 0)
    {
        return -1;
    }
    return nPartySize + nNonParty - 1;
}

// PC 0x00631E00
bool CCParty::RemoveNonPartyMember(unsigned int a_nId)
{
    if (!m_aNonPartyMembers.Contains(a_nId))
    {
        return false;
    }
    if (m_aNonPartyMembers.GetSize() == 0)
    {
        return false;
    }
    m_aNonPartyMembers.Remove(a_nId);
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (pCreature != 0)
    {
        pCreature->OnLeftParty();
        pCreature->m_attrUserSelected.Set(false);
        pCreature->QueueWeaponState(0);
        pCreature->m_nSelectionMode = 1;
        pCreature->UpdatePartyStatus();
    }
    OnChanged();
    return true;
}

// PC 0x00631EB0
void CCParty::UpdateCampState()
{
    m_attrInCamp.Set(false);
    CCArea* pArea = GetLeaderArea();
    if (pArea != 0)
    {
        AreaFlag flag(0, AREA_FLAG_CAMP);
        m_attrInCamp.Set(pArea->m_Flags.IsSet(flag));
    }
    if (m_attrInCamp.GetValue())
    {
        ShowMemberWeapons();
    }
    else
    {
        HideMemberWeapons();
    }
}
