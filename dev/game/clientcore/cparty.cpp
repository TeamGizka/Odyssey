#include "cparty.h"
#include "ccreature.h"
#include "carea.h"
#include "cclientexoapp.h"
#include "MutableGFF.h"
#include "m2da.h"
#include "rules.h"
#include "PlayerInput.h"
#include "sscriptevent.h"
#include "GameModeController.h"
#include "../OnlineFeatures/OnlineFeatures.h"
#include "../GUI/GUIManager.h"
#include "../GUI/GUIMessages.h"
#include "../SmartData/TokenManager.h"
#include "DragonAgeGUISystem.h"
#include "ctrigger.h"
#include "../Shared/Messages/MessageHandler.h"
#include "../Shared/BaseClasses/ECClassFactory.h"
#include "gameobjectarray.h"
#include "Money.h"

// PC 0x0062EC80
CCItem* CCParty::FindItemWithTag(const ECBase::ECString& a_sTag)
{
    return m_pInventory->FindItemWithTag(a_sTag);
}

// PC 0x0062EC90
Inventory* CCParty::GetInventory()
{
    return m_pInventory;
}

// PC 0x0062EF80
Messages::MessageType* CCParty::GetStaticType()
{
    static Messages::MessageType s_Type(SmartData::SmartObject::GetStaticType());
    return &s_Type;
}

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
void CCParty::LoadFromGFF(MutableGFFStructInstance& a_GFF)
{
    if (a_GFF.IsValid())
    {
        MutableGFFStructInstance gameData = a_GFF.GetStruct(GFF_FIELD_PARTY_GAME_DATA);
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
            m_pInventory->LoadDataFromGFF(a_GFF);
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
        Messages::Send(GUI::ForceInventoryRefreshMessage(), g_pAppManager->m_pGUISystem);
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
    bool bMoneyEventSent = false;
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
        Inventory* pInventory = pCreature->m_attrInventory.GetValue();
        if (pInventory->m_attrBackpack.GetValue()->IsDirty())
        {
            pInventory->m_attrBackpack.Notify();
            pInventory->m_attrBackpack.GetValue()->SetDirty(false);
        }
        if (pInventory->m_attrPlotItems.GetValue()->IsDirty())
        {
            pInventory->m_attrPlotItems.Notify();
            pInventory->m_attrPlotItems.GetValue()->SetDirty(false);
        }
        if (pInventory->m_attrMoney.GetValue()->IsDirty())
        {
            pInventory->m_attrMoney.Notify();
            pInventory->m_attrMoney.GetValue()->SetDirty(false);
            if (!bMoneyEventSent && g_pAppManager != 0 && g_pAppManager->GetModule() != 0)
            {
                CSAIMaster* pAIMaster = g_pAppManager->m_pServerAIMaster;
                if (pAIMaster != 0)
                {
                    unsigned int nModule = g_pAppManager->GetModule()->GetId();
                    CScriptEvent* pEvent = new CScriptEvent();
                    pEvent->m_nEventType = EVENT_TYPE_PARTY_MONEY_CHANGED;
                    pEvent->m_nCaller = nModule;
                    pEvent->SetInteger(0, pInventory->m_attrMoney.GetValue()->m_attrTotal.GetValue());
                    pAIMaster->AddEventDeltaTime(0, 0, nModule, nModule, EVENT_TYPE_SCRIPT, pEvent);
                }
                bMoneyEventSent = true;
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
    for (unsigned int i = 0; i < aCreatures.GetCount(); i++)
    {
        if (aCreatures[i] != 0)
        {
            nMask &= aCreatures[i]->GetEffectFlags();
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
            vDelta.z = 0.0f;
            float fDistanceSquared = vDelta.x * vDelta.x + vDelta.y * vDelta.y + vDelta.z * vDelta.z;
            if (fDistanceSquared < a_fRangeSquared)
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
    g_pAppManager->m_ProgressDisplay.Update(this, a_fDeltaTime, false);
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
int CCParty::RemoveNonPartyMember(unsigned int a_nId)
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
        pCreature->UpdateVisibility();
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

// PC 0x00631F30
void CCParty::UpdateSurvival()
{
    int nSurvivalLevel = 0;
    int nHighestLevel = 0;
    bool bSenseDarkspawn = false;
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        CCCreatureStats* pStats = pCreature->m_attrStats.GetValue();
        if (pCreature != 0 && !pCreature->IsControlLocked())
        {
            int nLevel = 0;
            for (int j = 0; j < 4; j++)
            {
                if (pStats->HasAbility(ABILITY_SKILL_SURVIVAL_4 - j, ABILITY_TYPE_SKILL))
                {
                    nLevel = 4 - j;
                    break;
                }
            }
            if (nLevel > nSurvivalLevel)
            {
                nSurvivalLevel = nLevel;
            }
            int nCreatureLevel = (int)pCreature->m_attrAttributes.Get()[PROPERTY_SIMPLE_LEVEL]->m_attrTotal.GetValue();
            if (nCreatureLevel > nHighestLevel)
            {
                nHighestLevel = nCreatureLevel;
            }
            if (!bSenseDarkspawn)
            {
                bSenseDarkspawn = pStats->HasAbility(ABILITY_SKILL_SENSE_DARKSPAWN, ABILITY_TYPE_SKILL);
            }
        }
    }
    m_nSurvivalLevel = nSurvivalLevel;
    m_attrSurvivalSkill.Set(nSurvivalLevel);
    m_SurvivalFlags.m_bSenseDarkspawn = bSenseDarkspawn;
    if (m_nSurvivalLevel <= 0)
    {
        m_fDetectRange = 0.0f;
        m_nDetectLevel = -1;
        m_SurvivalTargets.m_setObjects.clear();
        m_SurvivalFlags.m_bHostility = false;
        m_SurvivalFlags.m_bRace = false;
        m_SurvivalFlags.m_bSubtype = false;
        m_SurvivalFlags.m_bLevel = false;
        m_SurvivalFlags.m_bStealth = false;
        if (!m_SurvivalFlags.m_bSenseDarkspawn)
        {
            return;
        }
    }
    float fPrimaryRange = 0.0f;
    g_pRules->Get2DAFloat(TWODA_RANGES, RANGE_SURVIVAL, TWODA_COLUMN_PRIMARY_RANGE, fPrimaryRange);
    C2DASource* pSurvival = g_pRules->m_p2DArrays->Get2DA(TWODA_SURVIVAL);
    int nRow = m_nSurvivalLevel;
    if (nRow <= 0 && m_SurvivalFlags.m_bSenseDarkspawn)
    {
        int nRange;
        pSurvival->GetInteger(1, TWODA_COLUMN_RANGE, nRange);
        m_fDetectRange = (float)nRange * fPrimaryRange / 100.0f;
    }
    else
    {
        int nRange;
        int nDetectLevel;
        bool bHostility;
        bool bRace;
        bool bSubtype;
        bool bLevel;
        bool bStealth;
        pSurvival->GetInteger(nRow, TWODA_COLUMN_RANGE, nRange);
        pSurvival->GetInteger(nRow, TWODA_COLUMN_DETECT_LEVEL, nDetectLevel);
        pSurvival->GetBool(nRow, TWODA_COLUMN_HOSTILITY, bHostility);
        pSurvival->GetBool(nRow, TWODA_COLUMN_RACE, bRace);
        pSurvival->GetBool(nRow, TWODA_COLUMN_SUBTYPE, bSubtype);
        pSurvival->GetBool(nRow, TWODA_COLUMN_LEVEL, bLevel);
        pSurvival->GetBool(nRow, TWODA_COLUMN_STEALTH, bStealth);
        m_nDetectLevel = nHighestLevel + nDetectLevel;
        m_SurvivalFlags.m_bHostility = bHostility;
        m_SurvivalFlags.m_bRace = bRace;
        m_SurvivalFlags.m_bSubtype = bSubtype;
        m_SurvivalFlags.m_bLevel = bLevel;
        m_SurvivalFlags.m_bStealth = bStealth;
        m_fDetectRange = (float)nRange * fPrimaryRange / 100.0f;
    }
}

// PC 0x00632640
bool CCParty::GetFormationPosition(unsigned int a_nLeader, unsigned int a_nFollower, Vector3& a_vPosition)
{
    if (a_nLeader == a_nFollower)
    {
        return false;
    }
    int nIndex = GetFollowerIndex(a_nLeader, a_nFollower);
    CCCreature* pLeader = g_pAppManager->GetCreatureById(a_nLeader);
    CCCreature* pFollower = g_pAppManager->GetCreatureById(a_nFollower);
    a_vPosition = m_pFormation->GetFollowerPosition(pLeader, pFollower, nIndex, 0);
    return true;
}

// PC 0x006326C0
void CCParty::MoveFollowersToLeader()
{
    if (m_attrHoldPositions.GetValue())
    {
        return;
    }
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        unsigned int nId = m_aMembers[i];
        if (nId == (g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1))
        {
            continue;
        }
        CCCreature* pCreature = g_pAppManager->GetCreatureById(nId);
        if (pCreature == 0)
        {
            continue;
        }
        CCRoom* pRoom = pCreature->m_pCurrentRoom;
        unsigned int nPlayer = g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1;
        bool bReachable;
        if (!pCreature->CanReachObject(nPlayer, 0, true, pCreature->GetArea(), pRoom, pCreature->m_vPosition, bReachable))
        {
            Vector3 vPosition(0.0f, 0.0f, 0.0f);
            if (GetFormationPosition(nId, g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1, vPosition))
            {
                pCreature->SetPos(vPosition, false);
            }
        }
    }
}

// PC 0x00632810
unsigned int CCParty::GetTrackedCreatureId(unsigned int a_nId)
{
    unsigned int nCreatureId = 0;
    if (m_mapTrackedCreatures.size() != 0 && m_mapTrackedCreatures.find(a_nId) != m_mapTrackedCreatures.end())
    {
        nCreatureId = m_mapTrackedCreatures[a_nId].m_nCreatureId;
    }
    return nCreatureId;
}

// PC 0x00632880
void CCParty::SetTrackedDistance(unsigned int a_nId, int a_nDistance)
{
    if (!m_mapTrackedCreatures.empty() && m_mapTrackedCreatures.find(a_nId) != m_mapTrackedCreatures.end())
    {
        m_mapTrackedCreatures[a_nId].m_nDistance = a_nDistance;
    }
}

// PC 0x006328E0
int CCParty::GetTrackedDistance(unsigned int a_nId)
{
    if (m_mapTrackedCreatures.empty() || m_mapTrackedCreatures.find(a_nId) == m_mapTrackedCreatures.end())
    {
        return 0;
    }
    return m_mapTrackedCreatures[a_nId].m_nDistance;
}

// PC 0x00632950
void CCParty::SetTracked(unsigned int a_nId, bool a_bTracked)
{
    if (!m_mapTrackedCreatures.empty() && m_mapTrackedCreatures.find(a_nId) != m_mapTrackedCreatures.end())
    {
        m_mapTrackedCreatures[a_nId].m_bTracked = a_bTracked;
    }
}

// PC 0x006329B0
bool CCParty::IsTracked(unsigned int a_nId)
{
    if (m_mapTrackedCreatures.empty() || m_mapTrackedCreatures.find(a_nId) == m_mapTrackedCreatures.end())
    {
        return false;
    }
    return m_mapTrackedCreatures[a_nId].m_bTracked;
}

// PC 0x00632A20
void CCParty::SetTrackedHostile(unsigned int a_nId, bool a_bHostile)
{
    if (!m_mapTrackedCreatures.empty() && m_mapTrackedCreatures.find(a_nId) != m_mapTrackedCreatures.end())
    {
        m_mapTrackedCreatures[a_nId].m_bHostile = a_bHostile;
    }
}

// PC 0x00632A80
bool CCParty::IsTrackedHostile(unsigned int a_nId)
{
    if (m_mapTrackedCreatures.empty() || m_mapTrackedCreatures.find(a_nId) == m_mapTrackedCreatures.end())
    {
        return true;
    }
    return m_mapTrackedCreatures[a_nId].m_bHostile;
}

// PC 0x00632BB0
bool CCParty::GetPlayerFormationPosition(unsigned int a_nLeader, Vector3& a_vPosition)
{
    return GetFormationPosition(a_nLeader, g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1, a_vPosition);
}

// PC 0x00633E10
void CCParty::UpdateTrackedCreatures(float a_fDeltaTime)
{
    unsigned int i = 0;
    ECBase::ECDynArray<unsigned int> aTracked;
    aTracked.reserve(m_attrTrackedCreatures.Get().size());
    ECBase::ECDynArray<unsigned int> aPerceived;
    aPerceived.reserve(20);
    for (; i < m_aMembers.size(); i++)
    {
        CCCreature* pMember = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pMember == 0)
        {
            continue;
        }
        if (!pMember->IsPlayerCreature())
        {
            aTracked.Add(m_aMembers[i]);
        }
        aPerceived = pMember->GetPerceivedCreatures(0);
        for (unsigned int j = 0; j < aPerceived.size(); j++)
        {
            CCCreature* pCreature = g_pAppManager->GetCreatureById(aPerceived[j]);
            if (pMember->IsHostileTo(aPerceived[j]) != 0 || (pCreature != 0 && pCreature->m_attrShowAsAllyOnMap.GetValue()))
            {
                const unsigned int& nId = aPerceived[j];
                if (aTracked.Find(nId) == -1)
                {
                    aTracked.push_back(nId);
                }
            }
        }
    }
    ObjectIDSet::Position position;
    for (unsigned int nId = m_SurvivalTargets.GetFirst(position); position.m_bValid == true; nId = m_SurvivalTargets.GetNext(position))
    {
        if (aTracked.Find(nId) == -1)
        {
            aTracked.push_back(nId);
        }
    }
    m_attrTrackedCreatures.Set(aTracked);
    GUI::DragonAgeGUISystem* pGUISystem = g_pAppManager->m_pGUISystem;
    if (pGUISystem != 0 && pGUISystem->m_attrMinimapOpen.GetValue() && g_pAppManager->GetPlayerCreature() != 0)
    {
        unsigned int nPlayer = g_pAppManager->GetPlayerCreatureId();
        aTracked.Add(nPlayer);
        pGUISystem->UpdateMinimap(MINIMAP_UPDATE_TRACKED, aTracked, a_fDeltaTime);
    }
}

// PC 0x006341C0
int CCParty::GetApproval(unsigned int a_nId)
{
    ECBase::ECDynArray<PartyMemberApproval*> aApproval = m_attrApproval.Get();
    unsigned int nCount = aApproval.GetSize();
    for (unsigned int i = 0; i < nCount; i++)
    {
        PartyMemberApproval* pApproval = aApproval[i];
        if (pApproval != 0 && pApproval->m_attrObjectID.GetValue() == a_nId)
        {
            return pApproval->m_attrApproval.GetValue();
        }
    }
    return 0;
}

// PC 0x00634260
void CCParty::GetObjectIDs(ECBase::ECDynArray<unsigned int>& a_aIds, const SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& a_attrCreatures)
{
    a_aIds.SetSize(0);
    const ECBase::ECDynArray<CCCreature*>& aCreatures = a_attrCreatures.Get();
    for (unsigned int i = 0; i < aCreatures.GetCount(); i++)
    {
        if (aCreatures[i] != 0)
        {
            unsigned int nId = aCreatures[i]->m_idSelf.GetValue();
            a_aIds.Add(nId);
        }
    }
}

// PC 0x006342E0
int CCParty::AddNonPartyMember(unsigned int a_nId)
{
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (pCreature == 0)
    {
        return false;
    }
    if (m_aNonPartyMembers.Contains(a_nId) || m_attrPoolMembers.Get().Contains(a_nId))
    {
        return false;
    }
    m_aNonPartyMembers.Add(a_nId);
    pCreature->UpdateVisibility();
    pCreature->m_nSelectionMode = 0;
    if (!pCreature->IsActive())
    {
        pCreature->SetActive(true);
    }
    CCObject::s_fAlwaysUpdateTime = -1.0f;
    OnChanged();
    return true;
}

// PC 0x006343A0
void CCParty::SaveToSaveGame()
{
    MutableGFFStructInstance gff = g_pAppManager->m_pSaveGame->GetPartyStruct();
    if (!gff.IsValid())
    {
        return;
    }
    CGameObject::SaveDataToGFF(gff);
    MutableGFFList<MutableGFFStructInstance> members = gff.GetList(GFF_FIELD_PARTY_MEMBER_LIST);
    members.SetListSize(0);
    unsigned int nHero = g_pAppManager->GetParty()->GetHero();
    const ECBase::ECDynArray<unsigned int>& aPool = m_attrPoolMembers.Get();
    members.SetListSize(aPool.size() - 1);
    unsigned int nIndex = 0;
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        if (m_aMembers[i] != nHero)
        {
            CGameObject* pObject = g_pAppManager->GetObjectById(m_aMembers[i]);
            if (pObject != 0)
            {
                MutableGFFStructInstance member = members.GetElement(nIndex);
                if (member.IsValid())
                {
                    pObject->AsCreature()->SaveDataToGFF(member);
                    nIndex++;
                }
            }
        }
    }
    for (unsigned int i = 0; i < aPool.GetSize(); i++)
    {
        if (aPool[i] != nHero && !m_aMembers.Contains(aPool[i]))
        {
            CGameObject* pObject = g_pAppManager->GetObjectById(aPool[i]);
            if (pObject != 0)
            {
                MutableGFFStructInstance member = members.GetElement(nIndex);
                if (member.IsValid())
                {
                    pObject->AsCreature()->SaveDataToGFF(member);
                    nIndex++;
                }
            }
        }
    }
    unsigned int nLeader = m_attrLeader.GetValue();
    gff.WriteUInt(GFF_FIELD_PARTY_LEADER, nLeader);
    unsigned int nPlayer = g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : INVALID_OBJECT_ID;
    gff.WriteUInt(GFF_FIELD_PARTY_PLAYER, nPlayer);
    MutableGFFStructInstance gameData = gff.GetStruct(GFF_FIELD_PARTY_GAME_DATA);
    if (gameData.IsValid() && m_pGameData != 0)
    {
        m_pGameData->SaveToGFF(gameData);
    }
    if (m_pInventory != 0)
    {
        m_pInventory->SaveDataToGFF(gff);
    }
    MutableGFFList<unsigned int> campMembers = gff.GetIntList(GFF_FIELD_PARTY_CAMP_MEMBER_LIST);
    if (campMembers.IsValid())
    {
        unsigned int nCount = m_aCampMembers.size();
        campMembers.SetListSize(nCount);
        for (unsigned int i = 0; i < nCount; i++)
        {
            campMembers.SetElement(i, m_aCampMembers[i]);
        }
    }
    unsigned char nValue;
    if (gff.HasField(GFF_FIELD_PARTY_AUTO_LEVEL_DEFAULT))
    {
        nValue = m_attrAutoLevelDefault.GetValue();
        gff.WriteByte(GFF_FIELD_PARTY_AUTO_LEVEL_DEFAULT, nValue);
    }
    if (gff.HasField(GFF_FIELD_PARTY_QUICKBAR_LOCKED))
    {
        nValue = m_attrQuickbarLocked.GetValue();
        gff.WriteByte(GFF_FIELD_PARTY_QUICKBAR_LOCKED, nValue);
    }
    if (gff.HasField(GFF_FIELD_PARTY_HOLD_POSITIONS))
    {
        nValue = m_attrHoldPositions.GetValue();
        gff.WriteByte(GFF_FIELD_PARTY_HOLD_POSITIONS, nValue);
    }
    if (gff.HasField(GFF_FIELD_PARTY_FIRST_UPDATE))
    {
        nValue = m_bFirstUpdate;
        gff.WriteByte(GFF_FIELD_PARTY_FIRST_UPDATE, nValue);
    }
    if (gff.HasField(GFF_FIELD_PARTY_QUICKBAR_EXPAND_VALUE))
    {
        float fValue = m_attrQuickbarExpandValue.GetValue();
        gff.WriteFloat(GFF_FIELD_PARTY_QUICKBAR_EXPAND_VALUE, fValue);
    }
    unsigned int nStatus = m_attrPartyPickerGUIStatus.GetValue();
    gff.WriteUInt(GFF_FIELD_PARTY_PICKER_GUI_STATUS, nStatus);
    nValue = m_pInventory->m_attrBackpack.GetValue()->GetOwnerId();
    gff.WriteByte(GFF_FIELD_PARTY_BACKPACK_OWNER, nValue);
    if (gff.HasField(GFF_FIELD_PARTY_APPROVAL_LIST))
    {
        MutableGFFList<MutableGFFStructInstance> approvals = gff.GetList(GFF_FIELD_PARTY_APPROVAL_LIST);
        ECBase::ECDynArray<PartyMemberApproval*> aApprovals(m_attrApproval.Get());
        unsigned int nCount = aApprovals.size();
        approvals.SetListSize(nCount);
        MutableGFFStructInstance approval;
        for (unsigned int i = 0; i < nCount; i++)
        {
            approval = approvals.GetElement(i);
            unsigned int nId = aApprovals[i]->m_attrObjectID.GetValue();
            approval.WriteUInt(GFF_FIELD_PARTY_APPROVAL_OBJECT_ID, nId);
            int nApproval = aApprovals[i]->m_attrApproval.GetValue();
            approval.WriteInt(GFF_FIELD_PARTY_APPROVAL, nApproval);
            if (approval.HasField(GFF_FIELD_PARTY_APPROVAL_DESC))
            {
                approval.WriteTlkString(GFF_FIELD_PARTY_APPROVAL_DESC, aApprovals[i]->m_attrDesc.Get());
            }
        }
    }
    if (gff.HasField(GFF_FIELD_PARTY_STORED_ITEM_LIST))
    {
        MutableGFFList<MutableGFFStructInstance> storedItems = gff.GetList(GFF_FIELD_PARTY_STORED_ITEM_LIST);
        storedItems.SetListSize(m_mapStoredItems.size());
        unsigned int nItem = 0;
        for (std::map<unsigned int, StoredItemInfo>::iterator it = m_mapStoredItems.begin(); it != m_mapStoredItems.end(); ++it)
        {
            MutableGFFStructInstance storedItem = storedItems.GetElement(nItem);
            storedItem.WriteUInt(GFF_FIELD_PARTY_STORED_ITEM_ID, it->first);
            storedItem.WriteUInt(GFF_FIELD_PARTY_STORED_ITEM_OWNER, it->second.m_nOwnerId);
            storedItem.WriteUInt(GFF_FIELD_PARTY_STORED_ITEM_SLOT, (const unsigned int&)it->second.m_nSlot);
            storedItem.WriteUInt(GFF_FIELD_PARTY_STORED_ITEM_SLOT_SET, (const unsigned int&)it->second.m_nSlotSet);
            nItem++;
        }
    }
    if (gff.HasField(GFF_FIELD_PARTY_NEW_ITEM_LIST))
    {
        ECBase::ECDynArray<unsigned int> aNewItems;
        unsigned int nCount = m_pInventory->m_attrBackpack.GetValue()->GetItemCount();
        for (unsigned int j = 0; j < nCount; j++)
        {
            CCItem* pItem = m_pInventory->m_attrBackpack.GetValue()->GetItemAt(j);
            if (pItem != 0 && pItem->m_attrNewlyAcquired.GetValue())
            {
                aNewItems.Add(pItem->GetId());
            }
        }
        unsigned int nPlotCount = m_pInventory->m_attrPlotItems.GetValue()->GetItemCount();
        for (unsigned int j = 0; j < nPlotCount; j++)
        {
            CCItem* pItem = m_pInventory->m_attrPlotItems.GetValue()->GetItemAt(j);
            if (pItem != 0 && pItem->m_attrNewlyAcquired.GetValue())
            {
                aNewItems.Add(pItem->GetId());
            }
        }
        MutableGFFList<MutableGFFStructInstance> newItems = gff.GetList(GFF_FIELD_PARTY_NEW_ITEM_LIST);
        unsigned int nNewCount = aNewItems.size();
        newItems.SetListSize(nNewCount);
        for (unsigned int k = 0; k < nNewCount; k++)
        {
            MutableGFFStructInstance newItem = newItems.GetElement(k);
            newItem.WriteUInt(GFF_FIELD_PARTY_NEW_ITEM_ID, aNewItems[k]);
        }
    }
}

// PC 0x006353D0
ECBase::ECDynArray<unsigned int> CCParty::GetIdDifference(const ECBase::ECDynArray<unsigned int>& a_aExclude, const ECBase::ECDynArray<unsigned int>& a_aIds)
{
    unsigned int i = 0;
    ECBase::ECDynArray<unsigned int> aResult;
    if (!a_aIds.IsEmpty())
    {
        aResult.reserve(a_aIds.size());
        for (; i < a_aIds.GetCount(); i++)
        {
            if (!a_aExclude.Contains(a_aIds[i]))
            {
                const unsigned int& nId = a_aIds[i];
                if (aResult.Find(nId) == -1)
                {
                    aResult.Add(nId);
                }
            }
        }
    }
    return aResult;
}

// PC 0x006355A0
bool CCParty::AddToSelection(unsigned int a_nId, bool a_bNotify)
{
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (pCreature == 0)
    {
        return false;
    }
    if (m_aSelectionOrder.Find(a_nId) == -1)
    {
        m_aSelectionOrder.Add(a_nId);
    }
    ECBase::ECDynArray<CCCreature*>& aSelected = (ECBase::ECDynArray<CCCreature*>&)m_attrSelectedCreatures.Get();
    if (aSelected.Find(pCreature) == -1)
    {
        aSelected.Add(pCreature);
    }
    m_attrSelectedCreatures.Notify();
    return true;
}

// PC 0x00635630
bool CCParty::SetSelection(const ECBase::ECDynArray<unsigned int>& a_aIds, bool a_bReplace)
{
    if (a_aIds.GetSize() == 0)
    {
        return false;
    }
    for (unsigned int i = 0; i < a_aIds.GetCount(); i++)
    {
        if (g_pAppManager->GetCreatureById(a_aIds[i]) == 0)
        {
            return false;
        }
    }
    if (a_bReplace)
    {
        m_aSelectionOrder.SetSize(0);
        m_attrSelectedCreatures.Get().SetSize(0);
    }
    ECBase::ECDynArray<CCCreature*>& aCreatures = m_attrSelectedCreatures.Get();
    for (unsigned int i = 0; i < a_aIds.GetCount(); i++)
    {
        const unsigned int& nId = a_aIds[i];
        if (m_aSelectionOrder.Find(nId) == -1)
        {
            m_aSelectionOrder.push_back(nId);
        }
        CCCreature* pCreature = g_pAppManager->GetCreatureById(a_aIds[i]);
        if (aCreatures.Find(pCreature) == -1)
        {
            aCreatures.push_back(pCreature);
        }
    }
    m_attrSelectedCreatures.Notify();
    return true;
}

// PC 0x00635860
void CCParty::SelectAllMembers()
{
    for (unsigned int i = 0; i < m_aMembers.GetSize(); )
    {
        if (!m_aSelectionOrder.Contains(m_aMembers[i]))
        {
            CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
            if (pCreature != 0 && pCreature->m_bSelectable && !pCreature->IsControlLocked())
            {
                AddToSelection(m_aMembers[i++], true);
                continue;
            }
        }
        i++;
    }
}

// PC 0x00635960
void CCParty::SetApprovalTracked(unsigned int a_nId, bool a_bTracked)
{
    ECBase::ECDynArray<PartyMemberApproval*>& aApproval = (ECBase::ECDynArray<PartyMemberApproval*>&)m_attrApproval.Get();
    unsigned int nCount = aApproval.GetSize();
    for (unsigned int i = 0; i < nCount; i++)
    {
        PartyMemberApproval* pApproval = aApproval[i];
        if (pApproval != 0 && pApproval->m_attrObjectID.GetValue() == a_nId)
        {
            if (!a_bTracked)
            {
                aApproval.Remove(pApproval);
                delete pApproval;
            }
            m_attrApproval.Notify();
            return;
        }
    }
    if (a_bTracked)
    {
        PartyMemberApproval* pApproval = new PartyMemberApproval();
        pApproval->m_attrObjectID.Set(a_nId);
        aApproval.Add(pApproval);
    }
    m_attrApproval.Notify();
}

// PC 0x00635A90
void CCParty::SetCreatures(SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>& a_attrCreatures, const ECBase::ECDynArray<unsigned int>& a_aIds, bool a_bResetSelection)
{
    ECBase::ECDynArray<CCCreature*>& aCreatures = (ECBase::ECDynArray<CCCreature*>&)a_attrCreatures.Get();
    aCreatures.SetSize(0);
    for (unsigned int i = 0; i < a_aIds.GetCount(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(a_aIds[i]);
        if (pCreature != 0)
        {
            aCreatures.Add(pCreature);
            if (a_bResetSelection && pCreature->m_nSelectionMode != 0)
            {
                pCreature->m_nSelectionMode = 0;
            }
        }
    }
    a_attrCreatures.Notify();
}

// PC 0x00635B40
void CCParty::UpdateSelectedCreatures()
{
    SetCreatures(m_attrSelectedCreatures, m_aSelectionOrder, false);
}

// PC 0x00635B60
void CCParty::UpdateMemberAttributes()
{
    int nCount = 0;
    int nSelectable = 0;
    int nSelected = 0;
    ECBase::ECDynArray<unsigned int> aMembers(4);
    ECBase::ECDynArray<unsigned int> aSummons(4);
    ECBase::ECDynArray<BoolAttribute> aMemberSelected(4);
    ECBase::ECDynArray<BoolAttribute> aSummonSelected(4);
    for (unsigned int i = 0; i < 4; ++i)
    {
        aMembers[i] = INVALID_OBJECT_ID;
        aSummons[i] = INVALID_OBJECT_ID;
        aMemberSelected[i].Set(false);
        aSummonSelected[i].Set(false);
    }
    unsigned int nMembers = m_aMembers.GetSize();
    for (unsigned int i = 0; i < nMembers; ++i)
    {
        if (nCount >= 4)
        {
            break;
        }
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0)
        {
            nSelectable += pCreature->IsTargetableFlagSet() && !pCreature->IsControlLocked();
            if (!pCreature->m_attrIsSummonedCreature.GetValue())
            {
                aMembers[nCount] = m_aMembers[i];
                aSummons[nCount] = pCreature->m_attrSummonedCreatureID.GetValue();
                aMemberSelected[nCount].Set(m_aSelectionOrder.Contains(m_attrMembers.Get()[nCount]));
                unsigned int nSummon = pCreature->m_attrSummonedCreatureID.GetValue();
                aSummonSelected[nCount].Set(m_aSelectionOrder.Contains(nSummon));
                nSelected += aMemberSelected[nCount].GetValue() + aSummonSelected[nCount].GetValue();
                ++nCount;
            }
        }
    }
    m_attrMembers.Set(aMembers);
    m_attrSummons.Set(aSummons);
    m_attrMemberSelected.Set(aMemberSelected);
    m_attrSummonSelected.Set(aSummonSelected);
    m_attrSelectableMemberCount.Set(nSelectable);
    m_attrSelectedCount.Set(nSelected);
}

// PC 0x00635FD0
void CCParty::GetMemberRooms(ECBase::ECDynArray<int>& a_aRooms, bool a_bUpdate)
{
    unsigned int nCount = m_aMembers.GetSize();
    for (unsigned int i = 0; i < nCount; i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0)
        {
            if (a_bUpdate)
            {
                pCreature->UpdateCurrentRoom();
            }
            int nRoom = pCreature->m_nCurrentRoomId;
            if (nRoom != -1 && a_aRooms.Find(nRoom) == -1)
            {
                a_aRooms.Add(nRoom);
            }
        }
    }
}

// PC 0x00636090
void CCParty::ClearPartyPicker()
{
    ((ECBase::ECDynArray<PartyPickerEntry*>&)m_attrPartyPickerList.Get()).DeleteAll(false);
    m_attrPartyPickerList.Notify();
}

// PC 0x006360C0
void CCParty::GetSelectedWithoutFlags(int a_nFlags, ECBase::ECDynArray<CCCreature*>& a_aCreatures) const
{
    const ECBase::ECDynArray<CCCreature*>& aSelected = m_attrSelectedCreatures.Get();
    for (unsigned int i = 0; i < aSelected.GetCount(); i++)
    {
        if (aSelected[i] != 0 && (aSelected[i]->GetEffectFlags() & a_nFlags) == 0)
        {
            a_aCreatures.Add(aSelected[i]);
        }
    }
}

// PC 0x00636180
void CCParty::SetLeader(unsigned int a_nId)
{
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (pCreature == 0)
    {
        return;
    }
    m_attrLeader.Set(a_nId);
    g_pPlayerInput->SetQuadrupedControls(pCreature->m_pAppearance->m_nBodyType == BODY_TYPE_QUADRUPED);
    if (m_aMembers.Contains(a_nId) && m_aMembers[0] != a_nId)
    {
        m_aMembers.Remove(a_nId);
        m_aMembers.InsertAt(a_nId, 0);
        UpdateSelectedCreatures();
        UpdateMemberAttributes();
    }
}

// PC 0x006368F0
bool CCParty::SelectCharacter(unsigned int a_nId, bool a_bPlaySound, bool a_bFocus)
{
    bool bSelected = false;
    if (m_aSelectionOrder.GetSize() != 0)
    {
        if (m_aSelectionOrder.GetSize() == 1 && m_aSelectionOrder[0] == a_nId)
        {
            return false;
        }
        CCCreature* pPrevious = g_pAppManager->GetCreatureById(m_aSelectionOrder[0]);
        if (pPrevious != 0)
        {
            ECBase::ECDynArray<unsigned int>* pTriggers = &pPrevious->m_aTriggers;
            if (pTriggers != 0)
            {
                for (unsigned int i = 0; i < pTriggers->GetCount(); i++)
                {
                    CCTrigger* pTrigger = (CCTrigger*)g_pAppManager->GetObjectById((*pTriggers)[i]);
                    if (pTrigger != 0)
                    {
                        pTrigger->OnLeaderExit(true);
                    }
                }
            }
            if (m_aSelectionOrder[0] != a_nId)
            {
                pPrevious->m_pDriveController->Stop();
                pPrevious->SetMoveDirection(0.0f, 0.0f);
            }
        }
        m_aSelectionOrder.SetSize(0);
    }
    if (a_nId != INVALID_OBJECT_ID)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
        if (pCreature != 0)
        {
            m_aSelectionOrder.Add(a_nId);
            ECBase::ECDynArray<unsigned int>* pTriggers = &pCreature->m_aTriggers;
            if (pTriggers != 0)
            {
                for (unsigned int i = 0; i < pTriggers->GetCount(); i++)
                {
                    CCTrigger* pTrigger = (CCTrigger*)g_pAppManager->GetObjectById((*pTriggers)[i]);
                    if (pTrigger != 0)
                    {
                        pTrigger->OnLeaderEnter(true);
                    }
                }
            }
            bSelected = true;
            pCreature->UpdateInputState();
        }
        if (a_nId != m_attrLeader.GetValue() && g_pAppManager->GetModule() != 0 && g_pAppManager->GetModule()->m_pTutorialControl != 0)
        {
            g_pAppManager->GetModule()->m_pTutorialControl->DispatchTutorialMessage(EVENT_TYPE_TRAINING_FOLLOWER_SELECTED, 0);
        }
    }
    SetCreatures(m_attrSelectedCreatures, m_aSelectionOrder, false);
    if (m_pFormation != 0)
    {
        m_pFormation->Update(this);
    }
    if (bSelected == true && a_bPlaySound == true)
    {
        GUI::GUIManager::GetInstance()->PlayGUIEvent(GUI_EVENT_CLICK, ECBase::ECString(L"Click"));
    }
    return bSelected;
}

// PC 0x00636C00
void CCParty::SelectFirstAvailableMember()
{
    for (unsigned int i = 0; i < m_aMembers.GetSize(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0 && pCreature->m_bSelectable && !pCreature->IsControlLocked())
        {
            SelectCharacter(m_aMembers[i], true, true);
            return;
        }
    }
}

// PC 0x00636CD0
bool CCParty::SelectRelativeCharacter(int a_nDirection)
{
    CClientExoApp* pApp = g_pAppManager;
    if (pApp == 0)
    {
        return false;
    }
    const ECBase::ECDynArray<unsigned int>& aMembers = m_attrMembers.Get();
    if (aMembers.IsEmpty())
    {
        return false;
    }
    unsigned int nCurrent = pApp->GetPlayerCreatureId();
    unsigned int nCount = aMembers.GetSize();
    int nIndex = aMembers.Find(nCurrent);
    if (nIndex == -1)
    {
        return false;
    }
    while (true)
    {
        nIndex = (nIndex + nCount + a_nDirection) % nCount;
        if (aMembers[nIndex] != INVALID_OBJECT_ID)
        {
            if (aMembers[nIndex] == nCurrent)
            {
                break;
            }
            CCCreature* pCreature = g_pAppManager->GetCreatureById(aMembers[nIndex]);
            if (pCreature->m_bSelectable && !pCreature->IsControlLocked())
            {
                break;
            }
        }
    }
    SelectCharacter(aMembers[nIndex], true, true);
    return true;
}

// PC 0x00636E20
bool CCParty::HandleMessage(const SelectNextCharacterMessage& a_Message)
{
    return SelectRelativeCharacter(1);
}

// PC 0x00636E30
bool CCParty::HandleMessage(const SelectPreviousCharacterMessage& a_Message)
{
    return SelectRelativeCharacter(-1);
}

// PC 0x00636E40
bool CCParty::HandleMessage(const ToggleFullPartySelectMessage& a_Message)
{
    int nControllable = 0;
    for (unsigned int i = 0; i < m_aMembers.GetSize(); ++i)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(m_aMembers[i]);
        if (pCreature != 0 && !pCreature->IsControlLocked())
        {
            ++nControllable;
        }
    }
    if (m_aSelectionOrder.GetSize() != nControllable)
    {
        SelectAllMembers();
        return true;
    }
    if (m_aSelectionOrder.GetSize() == 0)
    {
        return true;
    }
    SelectCharacter(m_aSelectionOrder[0], false, true);
    return true;
}

// PC 0x00636F50
bool CCParty::HandleMessage(const ApplyPartyPickerChangesMessage& a_Message)
{
    unsigned int nModule = g_pAppManager->GetModule()->GetId();
    const ECBase::ECDynArray<PartyPickerEntry*>& aEntries = m_attrPartyPickerList.Get();
    unsigned int nCount = aEntries.size();
    for (unsigned int i = 0; i < nCount; i++)
    {
        unsigned int nId = aEntries[i]->m_attrObjectID.GetValue();
        int nState = aEntries[i]->m_attrState.GetValue();
        int nOldState = GetTrackedInfo(nId).m_nCreatureId;
        if (nState == nOldState || g_pAppManager->GetCreatureById(nId) == 0)
        {
            continue;
        }
        if (nState == PARTY_PICKER_STATE_IN_PARTY)
        {
            if (nOldState == PARTY_PICKER_STATE_AVAILABLE)
            {
                CScriptEvent* pEvent = new CScriptEvent();
                pEvent->m_nCaller = nModule;
                pEvent->SetObjectID(0, nId);
                pEvent->m_nEventType = EVENT_TYPE_PARTYMEMBER_ADDED;
                g_pAppManager->m_pServerAIMaster->AddEventDeltaTime(0, 0, nModule, nModule, EVENT_TYPE_SCRIPT, pEvent);
            }
        }
        else if (nState == PARTY_PICKER_STATE_AVAILABLE && nOldState == PARTY_PICKER_STATE_IN_PARTY)
        {
            CScriptEvent* pEvent = new CScriptEvent();
            pEvent->m_nCaller = nModule;
            pEvent->SetObjectID(0, nId);
            pEvent->m_nEventType = EVENT_TYPE_PARTYMEMBER_DROPPED;
            g_pAppManager->m_pServerAIMaster->AddEventDeltaTime(0, 0, nModule, nModule, EVENT_TYPE_SCRIPT, pEvent);
        }
    }
    ClearPartyPicker();
    CScriptEvent* pEvent = new CScriptEvent();
    pEvent->m_nCaller = nModule;
    pEvent->m_nEventType = EVENT_TYPE_PARTYPICKER_CLOSED;
    g_pAppManager->m_pServerAIMaster->AddEventDeltaTime(0, 0, nModule, nModule, EVENT_TYPE_SCRIPT, pEvent);
    return true;
}

// PC 0x00637220
void CCParty::UpdatePartyState()
{
    GetObjectIDs(m_aSelectionOrder, m_attrSelectedCreatures);
    const ECBase::ECDynArray<CCCreature*>& aSelected = m_attrSelectedCreatures.Get();
    for (unsigned int i = 0; i < aSelected.size(); i++)
    {
        CCCreature* pCreature = aSelected[i];
        if (pCreature != 0)
        {
            pCreature->UpdateCurrentRoom();
            pCreature->m_attrUserSelected.Set(true);
        }
    }
    ECBase::ECDynArray<unsigned int> aUnselected = GetIdDifference(m_aSelectionOrder, m_aMembers);
    for (unsigned int i = 0; i < aUnselected.size(); i++)
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(aUnselected[i]);
        if (pCreature != 0)
        {
            pCreature->m_attrUserSelected.Set(false);
        }
    }
    unsigned int nFocus = (unsigned int)-1;
    if (!aSelected.IsEmpty() && aSelected[0] != 0)
    {
        nFocus = aSelected[0]->GetId();
    }
    FocusCameraOn(nFocus);
    CClientExoApp* pApp = g_pAppManager;
    if (pApp->m_attrPaused.GetValue())
    {
        int nGameMode = pApp->GetGameMode();
        if (nGameMode == 0 || nGameMode == 1)
        {
            g_pAppManager->m_ProgressDisplay.Update(this, 0.0f, true);
        }
    }
    UpdateMemberAttributes();
    SmartData::TokenManager* pTokens = SmartData::TokenManager::GetInstance();
    SmartData::IAttribute* pAttribute = pTokens->GetMember(pTokens->m_attrRoot.GetMemberKey(ECBase::ECString(L"SelectedChar")));
    if (pAttribute != &SmartData::NullAttribute::s_Instance)
    {
        static_cast<ObjectIDAttribute*>(pAttribute)->Set(g_pAppManager != 0 ? g_pAppManager->GetPlayerCreatureId() : (unsigned int)-1);
    }
    if (g_pAppManager->m_pGUISystem != 0)
    {
        g_pAppManager->m_pGUISystem->SetSelectedChar(g_pAppManager->GetPlayerCreatureId());
    }
}

// PC 0x00637460
bool CCParty::IsInMemberRoom(CCObject* a_pObject)
{
    CCPlaceable* pPlaceable = a_pObject->AsPlaceable();
    ECBase::ECDynArray<int> aRooms;
    GetMemberRooms(aRooms, false);
    for (unsigned int i = 0; i < aRooms.GetSize(); ++i)
    {
        if (a_pObject->m_nCurrentRoomId == aRooms[i])
        {
            return true;
        }
        if (pPlaceable != 0)
        {
            if (pPlaceable->m_nFrontRoomId == aRooms[i] || pPlaceable->m_nBackRoomId == aRooms[i])
            {
                return true;
            }
        }
    }
    return false;
}

// PC 0x00637560
int CCParty::AddMember(unsigned int a_nId)
{
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (pCreature == 0)
    {
        return 0;
    }
    if (m_aMembers.Contains(a_nId) || m_aNonPartyMembers.Contains(a_nId))
    {
        return 0;
    }
    pCreature->m_nPartyOwnerId = m_nOwnerId;
    pCreature->SetGroupId(m_nGroupId);
    bool bIsHero = pCreature->m_bIsHero;
    if (bIsHero == true || a_nId == m_attrLeader.GetValue())
    {
        m_aMembers.InsertAt(a_nId, 0);
    }
    else if (bIsHero)
    {
        unsigned int i = 0;
        for (; i < m_aMembers.GetSize(); ++i)
        {
            CCCreature* pMember = g_pAppManager->GetCreatureById(m_aMembers[i]);
            if (pMember != 0 && bIsHero < pMember->m_bIsHero)
            {
                m_aMembers.InsertAt(a_nId, i);
                break;
            }
        }
        if (i >= m_aMembers.GetSize())
        {
            m_aMembers.Add(a_nId);
        }
    }
    else
    {
        m_aMembers.Add(a_nId);
    }
    if (m_aMembers.GetSize() == 1)
    {
        m_attrLeader.Set(a_nId);
        SelectCharacter(a_nId, false, true);
    }
    unsigned int j = 0;
    for (; j < m_aMemberStats.GetSize(); ++j)
    {
        if (m_aMemberStats[j]->m_nCreatureId == pCreature->GetId())
        {
            break;
        }
    }
    if (j >= m_aMemberStats.GetSize())
    {
        PartyMemberStats* pStats = new PartyMemberStats(pCreature->GetId());
        m_aMemberStats.Add(pStats);
    }
    pCreature->UpdateVisibility();
    pCreature->m_nSelectionMode = 0;
    if (!pCreature->IsActive())
    {
        pCreature->SetActive(true);
    }
    CCObject::s_fAlwaysUpdateTime = -1.0f;
    pCreature->CreateController();
    pCreature->CreateFloaty();
    pCreature->UpdatePlotIcon();
    UpdateSelectedCreatures();
    UpdateSurvival();
    OnChanged();
    return 1;
}

// PC 0x006377E0
int CCParty::RemoveMember(unsigned int a_nId, bool a_bForce)
{
    if (m_aMembers.Contains(a_nId))
    {
        if (!a_bForce && m_aMembers.GetSize() <= 1)
        {
            return 0;
        }
        m_aMembers.Remove(a_nId);
        m_Notifications.SetMemberAlert(a_nId, false);
        if (a_nId == g_pAppManager->GetPlayerCreatureId())
        {
            if (m_aMembers.GetSize() != 0)
            {
                SelectCharacter(m_aMembers[0], false, true);
            }
            else
            {
                SelectCharacter(INVALID_OBJECT_ID, false, true);
            }
        }
        CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
        if (pCreature != 0)
        {
            pCreature->m_nPartyOwnerId = INVALID_OBJECT_ID;
            if (m_aMembers.GetSize() != 0)
            {
                CCCreature* pLeader = g_pAppManager->GetCreatureById(m_aMembers[0]);
                if (pLeader != 0)
                {
                    pLeader->m_attrStats.GetValue()->NotifyPartyRemove(4, pCreature);
                }
            }
            pCreature->UpdateVisibility();
            pCreature->m_attrUserSelected.Set(false);
            pCreature->QueueWeaponState(0);
            pCreature->m_nSelectionMode = 1;
            pCreature->UpdatePartyStatus();
            if (!IsInCamp())
            {
                pCreature->ReleaseController();
            }
            pCreature->ReleaseFloaty();
            pCreature->UpdatePlotIcon();
        }
        UpdateSelectedCreatures();
        if (m_attrSelectedCreatures.Get().Contains(pCreature))
        {
            m_attrSelectedCreatures.Get().Remove(pCreature);
            m_attrSelectedCreatures.Notify();
        }
        UpdateSurvival();
        OnChanged();
    }
    return 1;
}

// PC 0x006379B0
unsigned int CCParty::DeclareGFFStruct(MutableGFF& a_GFF)
{
    GFFStructDefinitionEntry party;
    party.m_nStructType = GFF_STRUCT_PARTY;
    CGameObject::DeclareGFFFields(party, a_GFF);
    party.AddField(GFF_FIELD_PARTY_MEMBER_LIST, GFF_FIELD_TYPE_LIST | GFF_FIELD_TYPE_STRUCT | CCCreature::DeclareGFFStruct(a_GFF));
    party.AddField(GFF_FIELD_PARTY_GAME_DATA, GFF_FIELD_TYPE_STRUCT | PartyGameData::DeclareGFFStruct(a_GFF));
    party.AddField(GFF_FIELD_PARTY_CAMP_MEMBER_LIST, GFF_FIELD_TYPE_LIST | GFF_TYPE_UINT32);
    Inventory::DeclareGFFFields(party, a_GFF);
    party.AddField(GFF_FIELD_PARTY_LEADER, GFF_TYPE_UINT32);
    party.AddField(GFF_FIELD_PARTY_PLAYER, GFF_TYPE_UINT32);
    party.AddField(GFF_FIELD_PARTY_AUTO_LEVEL_DEFAULT, GFF_TYPE_UINT8);
    party.AddField(GFF_FIELD_PARTY_QUICKBAR_LOCKED, GFF_TYPE_UINT8);
    party.AddField(GFF_FIELD_PARTY_HOLD_POSITIONS, GFF_TYPE_UINT8);
    party.AddField(GFF_FIELD_PARTY_FIRST_UPDATE, GFF_TYPE_UINT8);
    party.AddField(GFF_FIELD_PARTY_QUICKBAR_EXPAND_VALUE, GFF_TYPE_FLOAT32);
    party.AddField(GFF_FIELD_PARTY_PICKER_GUI_STATUS, GFF_TYPE_UINT32);
    party.AddField(GFF_FIELD_PARTY_BACKPACK_OWNER, GFF_TYPE_UINT8);

    GFFStructDefinitionEntry approval;
    approval.m_nStructType = GFF_STRUCT_PARTY_APPROVAL;
    approval.AddField(GFF_FIELD_PARTY_APPROVAL_OBJECT_ID, GFF_TYPE_UINT32);
    approval.AddField(GFF_FIELD_PARTY_APPROVAL, GFF_TYPE_INT32);
    approval.AddField(GFF_FIELD_PARTY_APPROVAL_DESC, GFF_TYPE_TLKSTRING);
    party.AddField(GFF_FIELD_PARTY_APPROVAL_LIST, GFF_FIELD_TYPE_LIST | GFF_FIELD_TYPE_STRUCT | a_GFF.ChangeStruct(approval));

    GFFStructDefinitionEntry storedItem;
    storedItem.m_nStructType = GFF_STRUCT_PARTY_STORED_ITEM;
    storedItem.AddField(GFF_FIELD_PARTY_STORED_ITEM_ID, GFF_TYPE_UINT32);
    storedItem.AddField(GFF_FIELD_PARTY_STORED_ITEM_OWNER, GFF_TYPE_UINT32);
    storedItem.AddField(GFF_FIELD_PARTY_STORED_ITEM_SLOT, GFF_TYPE_UINT32);
    storedItem.AddField(GFF_FIELD_PARTY_STORED_ITEM_SLOT_SET, GFF_TYPE_UINT32);
    party.AddField(GFF_FIELD_PARTY_STORED_ITEM_LIST, GFF_FIELD_TYPE_LIST | GFF_FIELD_TYPE_STRUCT | a_GFF.ChangeStruct(storedItem));

    GFFStructDefinitionEntry newItem;
    newItem.m_nStructType = GFF_STRUCT_PARTY_NEW_ITEM;
    newItem.AddField(GFF_FIELD_PARTY_NEW_ITEM_ID, GFF_TYPE_UINT32);
    party.AddField(GFF_FIELD_PARTY_NEW_ITEM_LIST, GFF_FIELD_TYPE_LIST | GFF_FIELD_TYPE_STRUCT | a_GFF.ChangeStruct(newItem));

    return a_GFF.ChangeStruct(party);
}

// PC 0x00637D50
void CCParty::LoadFromSaveGame()
{
    MutableGFFStructInstance gff = g_pAppManager->m_pSaveGame->GetPartyStruct();
    if (gff.IsValid())
    {
        unsigned int i = 0;
        MutableGFFStructInstance member;
        MutableGFFList<MutableGFFStructInstance> members = gff.GetList(GFF_FIELD_PARTY_MEMBER_LIST);
        if (members.IsValid())
        {
            unsigned int nCount = members.GetListSize();
            for (; i < nCount; i++)
            {
                member = members.GetElement(i);
                if (member.IsValid())
                {
                    int nDefault = INVALID_OBJECT_ID;
                    unsigned int nId = member.ReadInt(GFF_FIELD_OBJECT_ID, nDefault);
                    if (g_pAppManager->GetCreatureById(nId) == 0)
                    {
                        CCCreature* pCreature = new CCCreature(nId, 0, true);
                        if (pCreature != 0)
                        {
                            if (!pCreature->LoadFromGFF(0, 0, &member, true))
                            {
                                delete pCreature;
                            }
                            else
                            {
                                pCreature->ApplyAppearance();
                            }
                        }
                    }
                }
            }
        }
        int nLeader = m_attrLeader.GetValue();
        SetLeader(gff.ReadInt(GFF_FIELD_PARTY_LEADER, nLeader));
        int nPlayer = INVALID_OBJECT_ID;
        m_nPendingLeader = gff.ReadInt(GFF_FIELD_PARTY_PLAYER, nPlayer);
        MutableGFFStructInstance gameData = gff.GetStruct(GFF_FIELD_PARTY_GAME_DATA);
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
            unsigned int nFlags = g_nInventoryFlags;
            g_nInventoryFlags |= INVENTORY_FLAG_NO_PLAYER_NOTIFY;
            m_pInventory->LoadDataFromGFF(gff);
            g_nInventoryFlags = nFlags;
        }
        MutableGFFList<unsigned int> campMembers = gff.GetIntList(GFF_FIELD_PARTY_CAMP_MEMBER_LIST);
        if (campMembers.IsValid())
        {
            unsigned int nCount = campMembers.GetListSize();
            m_aCampMembers.SetSize(nCount);
            for (unsigned int j = 0; j < nCount; j++)
            {
                m_aCampMembers[j] = campMembers.GetElement(j);
            }
        }
        if (gff.HasField(GFF_FIELD_PARTY_AUTO_LEVEL_DEFAULT))
        {
            unsigned char nDefault = 0;
            m_attrAutoLevelDefault.Set(gff.ReadByte(GFF_FIELD_PARTY_AUTO_LEVEL_DEFAULT, nDefault) == 1);
        }
        if (gff.HasField(GFF_FIELD_PARTY_QUICKBAR_LOCKED))
        {
            unsigned char nDefault = 0;
            m_attrQuickbarLocked.Set(gff.ReadByte(GFF_FIELD_PARTY_QUICKBAR_LOCKED, nDefault) == 1);
        }
        if (gff.HasField(GFF_FIELD_PARTY_HOLD_POSITIONS))
        {
            unsigned char nDefault = 0;
            m_attrHoldPositions.Set(gff.ReadByte(GFF_FIELD_PARTY_HOLD_POSITIONS, nDefault) == 1);
        }
        if (gff.HasField(GFF_FIELD_PARTY_FIRST_UPDATE) && !gff.IsFieldUnset(GFF_FIELD_PARTY_FIRST_UPDATE))
        {
            unsigned char nDefault = 0;
            m_bFirstUpdate = gff.ReadByte(GFF_FIELD_PARTY_FIRST_UPDATE, nDefault) == 1;
        }
        if (gff.HasField(GFF_FIELD_PARTY_QUICKBAR_EXPAND_VALUE) && !gff.IsFieldUnset(GFF_FIELD_PARTY_QUICKBAR_EXPAND_VALUE))
        {
            float fDefault = 0.0f;
            m_attrQuickbarExpandValue.Set(gff.ReadFloat(GFF_FIELD_PARTY_QUICKBAR_EXPAND_VALUE, fDefault));
        }
        int nStatus = PARTY_PICKER_GUI_STATUS_DEFAULT;
        m_attrPartyPickerGUIStatus.Set(gff.ReadInt(GFF_FIELD_PARTY_PICKER_GUI_STATUS, nStatus));
        if (!gff.IsFieldUnset(GFF_FIELD_PARTY_BACKPACK_OWNER))
        {
            unsigned char nDefault = 0;
            unsigned char nOwner = gff.ReadByte(GFF_FIELD_PARTY_BACKPACK_OWNER, nDefault);
            m_pInventory->m_attrBackpack.Get()->m_attrOwner.Set(nOwner);
        }
        if (gff.HasField(GFF_FIELD_PARTY_APPROVAL_LIST))
        {
            MutableGFFList<MutableGFFStructInstance> approvals = gff.GetList(GFF_FIELD_PARTY_APPROVAL_LIST);
            if (approvals.IsValid())
            {
                MutableGFFStructInstance approval;
                unsigned int nCount = approvals.GetListSize();
                for (unsigned int k = 0; k < nCount; k++)
                {
                    approval = approvals.GetElement(k);
                    TlkString desc;
                    int nDefaultId = 0;
                    int nDefaultApproval = 0;
                    unsigned int nId = approval.ReadInt(GFF_FIELD_PARTY_APPROVAL_OBJECT_ID, nDefaultId);
                    int nApproval = approval.ReadInt(GFF_FIELD_PARTY_APPROVAL, nDefaultApproval);
                    if (approval.HasField(GFF_FIELD_PARTY_APPROVAL_DESC) && !approval.IsFieldUnset(GFF_FIELD_PARTY_APPROVAL_DESC))
                    {
                        unsigned int nDefaultStrRef = 0;
                        desc = approval.ReadTlkString(GFF_FIELD_PARTY_APPROVAL_DESC, nDefaultStrRef);
                    }
                    SetApprovalTracked(nId, true);
                    ChangeApproval(nId, nApproval);
                    SetApprovalDescription(nId, desc);
                }
            }
        }
        if (gff.HasField(GFF_FIELD_PARTY_STORED_ITEM_LIST))
        {
            MutableGFFList<MutableGFFStructInstance> storedItems = gff.GetList(GFF_FIELD_PARTY_STORED_ITEM_LIST);
            unsigned int nCount = storedItems.GetListSize();
            for (unsigned int k = 0; k < nCount; k++)
            {
                MutableGFFStructInstance storedItem = storedItems.GetElement(k);
                int nDefaultId = 0;
                int nDefaultOwner = 0;
                int nDefaultSlot = 0;
                int nDefaultSlotSet = 0;
                unsigned int nItemId = storedItem.ReadInt(GFF_FIELD_PARTY_STORED_ITEM_ID, nDefaultId);
                unsigned int nOwnerId = storedItem.ReadInt(GFF_FIELD_PARTY_STORED_ITEM_OWNER, nDefaultOwner);
                int nSlot = storedItem.ReadInt(GFF_FIELD_PARTY_STORED_ITEM_SLOT, nDefaultSlot);
                int nSlotSet = storedItem.ReadInt(GFF_FIELD_PARTY_STORED_ITEM_SLOT_SET, nDefaultSlotSet);
                StoredItemInfo& info = m_mapStoredItems[nItemId];
                info.m_nOwnerId = nOwnerId;
                info.m_nSlot = nSlot;
                info.m_nSlotSet = nSlotSet;
            }
        }
        if (gff.HasField(GFF_FIELD_PARTY_NEW_ITEM_LIST))
        {
            MutableGFFList<MutableGFFStructInstance> newItems = gff.GetList(GFF_FIELD_PARTY_NEW_ITEM_LIST);
            unsigned int nCount = newItems.GetListSize();
            for (unsigned int k = 0; k < nCount; k++)
            {
                MutableGFFStructInstance newItem = newItems.GetElement(k);
                int nDefaultId = 0;
                unsigned int nItemId = newItem.ReadInt(GFF_FIELD_PARTY_NEW_ITEM_ID, nDefaultId);
                if (g_pAppManager != 0)
                {
                    CCItem* pItem = g_pAppManager->GetItemById(nItemId);
                    if (pItem != 0)
                    {
                        pItem->m_attrNewlyAcquired.Set(true);
                    }
                }
            }
        }
    }
    OnChanged();
}

// PC 0x00638560
void CCParty::SelectPendingLeader()
{
    if (m_nPendingLeader != INVALID_OBJECT_ID)
    {
        SelectCharacter(m_nPendingLeader, false, true);
    }
}

// PC 0x00638580
void CCParty::PopulatePartyPicker()
{
    ClearPartyPicker();
    unsigned int nHero = GetHero();
    CCCreature* pHero = g_pAppManager->GetCreatureById(nHero);
    PartyPickerEntry* pEntry = new PartyPickerEntry();
    if (pEntry != 0 && pHero != 0)
    {
        pEntry->m_attrObjectID.Set(nHero);
        pEntry->m_attrTag.Set(pHero->m_sTag);
        pEntry->m_attrState.Set(PARTY_PICKER_STATE_HERO);
        pEntry->m_attrName.Set((const TlkString&)pHero->m_attrName.Get());
        pEntry->m_attrCreature.Set(pHero);
        m_attrPartyPickerList.Get().Add(pEntry);
    }
    ECBase::ECString sTable(ECBase::ECString::s_sEmptyString);
    if (g_pAppManager->GetModule() != 0)
    {
        sTable = g_pAppManager->GetModule()->GetPartyPickerTable();
    }
    C2DASource* pTable = g_pRules->m_p2DArrays->Get2DA(sTable);
    if (pTable != 0)
    {
        int nRows = pTable->GetRowCount();
        for (int nRow = 0; nRow < nRows; nRow++)
        {
            ECBase::ECString sTag;
            if (pTable->GetStringIndex(nRow, PARTY_PICKER_COLUMN_TAG, sTag))
            {
                const ECBase::ECDynArray<unsigned int>& aPool = m_attrPoolMembers.Get();
                unsigned int nCount = aPool.size();
                bool bFound = false;
                for (unsigned int i = 0; i < nCount; i++)
                {
                    unsigned int nId = aPool[i];
                    CCCreature* pCreature = g_pAppManager->GetObjectById(nId)->AsCreature();
                    if (pCreature != 0 && pCreature->m_sTag == sTag)
                    {
                        PartyPickerEntry* pMember = new PartyPickerEntry();
                        if (pMember != 0)
                        {
                            bFound = true;
                            pMember->m_attrObjectID.Set(nId);
                            pMember->m_attrTag.Set(sTag);
                            pMember->m_attrState.Set(m_mapTrackedCreatures[nId].m_nCreatureId);
                            pMember->m_attrName.Set((const TlkString&)pCreature->m_attrName.Get());
                            pMember->m_attrCreature.Set(pCreature);
                            m_attrPartyPickerList.Get().Add(pMember);
                        }
                    }
                }
                if (!bFound)
                {
                    PartyPickerEntry* pEmpty = new PartyPickerEntry();
                    if (pEmpty != 0)
                    {
                        pEmpty->m_attrObjectID.Set(INVALID_OBJECT_ID);
                        pEmpty->m_attrTag.Set(sTag);
                        pEmpty->m_attrState.Set(0);
                        pEmpty->m_attrCreature.Set(0);
                        m_attrPartyPickerList.Get().Add(pEmpty);
                    }
                }
            }
        }
    }
    m_attrPartyPickerList.Notify();
}

// PC 0x006389F0
void CCParty::MoveSelectedToLocation(const Vector3& a_vTarget, bool a_bRun)
{
    unsigned int nCount = 0;
    ECBase::ECDynArray<CCCreature*> aCreatures;
    GetSelectedWithoutFlags(MOVE_EXCLUDED_EFFECT_FLAGS, aCreatures);
    if (aCreatures.GetSize() == 0)
    {
        return;
    }
    CCCreature* pLeader = g_pAppManager->GetPlayerCreature();
    pLeader->MoveToLocation(a_vTarget, a_bRun, 0.0f, true, 0);
    Vector3 vFacing;
    Vector3 vDirection = a_vTarget - pLeader->m_vPosition;
    if (vDirection.x == 0.0f && vDirection.y == 0.0f && vDirection.z == 0.0f)
    {
        vFacing = pLeader->m_vOrientation;
    }
    else
    {
        vFacing = Vector3::Normalize(vDirection);
    }
    float fDot = pLeader->m_vOrientation.x * vFacing.x + pLeader->m_vOrientation.y * vFacing.y + pLeader->m_vOrientation.z * vFacing.z;
    if (fDot < 0.0f)
    {
        g_pAppManager->GetParty()->FlipFormation();
    }
    unsigned int nLeader = pLeader->GetId();
    nCount = aCreatures.size();
    Vector3 vLeaderDelta = pLeader->m_vPosition - a_vTarget;
    vLeaderDelta.z = 0.0f;
    float fLeaderDistance = vLeaderDelta.x * vLeaderDelta.x + vLeaderDelta.y * vLeaderDelta.y + vLeaderDelta.z * vLeaderDelta.z;
    Vector3 vLastDelta = aCreatures[nCount - 1]->m_vPosition - a_vTarget;
    vLastDelta.z = 0.0f;
    float fLastDistance = vLastDelta.x * vLastDelta.x + vLastDelta.y * vLastDelta.y + vLastDelta.z * vLastDelta.z;
    int nBaseDelay = MOVE_FOLLOWER_DELAY;
    if (fLeaderDistance <= fLastDistance)
    {
        nBaseDelay = 0;
    }
    bool bStealthed = pLeader->IsStealthed();
    for (int i = 0; i < (int)nCount; i++)
    {
        CCCreature* pCreature = aCreatures[i];
        if (pCreature->GetId() == nLeader)
        {
            continue;
        }
        Vector3 vPosition(0.0f, 0.0f, 0.0f);
        int nIndex = GetFollowerIndex(pCreature->GetId(), nLeader);
        CCPartyFollowing::ComputeFormationPosition(nLeader, a_vTarget, vFacing, nIndex, pCreature, pCreature->GetArea(), vPosition, 0);
        int nOrder = nIndex + 1;
        if (nOrder >= (int)nCount)
        {
            nOrder = nCount;
        }
        int nDelay = nBaseDelay + MOVE_FOLLOWER_DELAY * nOrder;
        if (bStealthed)
        {
            nDelay /= 5;
        }
        pCreature->MoveToLocation(vPosition, a_bRun, 0.0f, true, nDelay);
    }
}

// PC 0x00638D10
void CCParty::StorePartyItems(CCPlaceable* a_pStorage)
{
    if (a_pStorage == 0)
    {
        return;
    }
    Backpack* pBackpack = m_pInventory->m_attrBackpack.Get();
    ItemRepository* pRepository = a_pStorage->m_attrInventory.Get();
    for (ItemIterator it(pBackpack); it.IsValid(); it.Next())
    {
        if (it.GetItem() != 0)
        {
            ItemPosition position = it.GetPosition();
            StoredItemInfo& info = m_mapStoredItems[it.GetItemId()];
            info.m_nOwnerId = GetId();
            info.m_nSlot = 0;
            info.m_nSlotSet = 0;
        }
    }
    unsigned int nFlags = g_nInventoryFlags;
    g_nInventoryFlags |= INVENTORY_FLAG_PARTY_STORAGE;
    ItemLocation::MoveAllItems(pBackpack, pRepository);
    m_pInventory->m_attrBackpack.Notify();
    a_pStorage->m_attrInventory.Notify();
    a_pStorage->SetTargetable(true);
    g_nInventoryFlags = nFlags;
}

// PC 0x00638EB0
void CCParty::StoreMemberEquipment(CCCreature* a_pCreature, CCPlaceable* a_pStorage)
{
    if (a_pCreature == 0 || a_pStorage == 0)
    {
        return;
    }
    Equipment* pEquipment = a_pCreature->m_attrEquipment.Get();
    ItemRepository* pRepository = a_pStorage->m_attrInventory.Get();
    for (ItemIterator it(pEquipment); it.IsValid(); it.Next())
    {
        if (it.GetItem() != 0)
        {
            ItemPosition position = it.GetPosition();
            StoredItemInfo& info = m_mapStoredItems[it.GetItemId()];
            info.m_nOwnerId = a_pCreature->GetId();
            info.m_nSlot = position.m_nSlot;
            info.m_nSlotSet = position.m_nSlotSet;
        }
    }
    unsigned int nFlags = g_nInventoryFlags;
    g_nInventoryFlags |= INVENTORY_FLAG_PARTY_STORAGE;
    ItemLocation::MoveAllItems(pEquipment, pRepository);
    a_pCreature->m_attrEquipment.Notify();
    a_pStorage->m_attrInventory.Notify();
    a_pStorage->SetTargetable(true);
    g_nInventoryFlags = nFlags;
}

// PC 0x00639070
void CCParty::RetrievePartyItems(CCPlaceable* a_pStorage)
{
    if (a_pStorage == 0)
    {
        return;
    }
    ItemRepository* pRepository = a_pStorage->m_attrInventory.Get();
    Backpack* pBackpack = m_pInventory->m_attrBackpack.Get();
    ECBase::ECDynArray<CCItem*> aItems;
    for (ItemIterator it(pRepository); it.IsValid(); it.Next())
    {
        unsigned int nItemId = it.GetItemId();
        if (m_mapStoredItems.find(nItemId) != m_mapStoredItems.end())
        {
            nItemId = it.GetItemId();
            if (m_mapStoredItems[nItemId].m_nOwnerId == GetId())
            {
                aItems.Add(it.GetItem());
            }
        }
    }
    unsigned int nFlags = g_nInventoryFlags;
    g_nInventoryFlags |= INVENTORY_FLAG_PARTY_STORAGE;
    for (unsigned int i = 0; i < aItems.GetSize(); ++i)
    {
        ItemLocation::MoveItem(aItems[i], pBackpack);
    }
    a_pStorage->m_attrInventory.Notify();
    m_pInventory->m_attrBackpack.Notify();
    g_nInventoryFlags = nFlags;
}

// PC 0x00639290
void CCParty::RetrieveMemberEquipment(CCCreature* a_pCreature, CCPlaceable* a_pStorage)
{
    if (a_pCreature == 0 || a_pStorage == 0)
    {
        return;
    }
    ItemRepository* pRepository = a_pStorage->m_attrInventory.Get();
    Equipment* pEquipment = a_pCreature->m_attrEquipment.Get();
    ECBase::ECDynArray<CCItem*> aItems;
    for (ItemIterator it(pRepository); it.IsValid(); it.Next())
    {
        unsigned int nItemId = it.GetItemId();
        if (m_mapStoredItems.find(nItemId) != m_mapStoredItems.end())
        {
            nItemId = it.GetItemId();
            if (m_mapStoredItems[nItemId].m_nOwnerId == a_pCreature->GetId())
            {
                aItems.Add(it.GetItem());
            }
        }
    }
    unsigned int nFlags = g_nInventoryFlags;
    g_nInventoryFlags |= INVENTORY_FLAG_PARTY_STORAGE;
    for (unsigned int i = 0; i < aItems.size(); i++)
    {
        CCItem* pItem = aItems[i];
        unsigned int nItemId = pItem->GetId();
        const StoredItemInfo& info = m_mapStoredItems[nItemId];
        ItemPosition position;
        position.m_nSlot = info.m_nSlot;
        position.m_nSlotSet = info.m_nSlotSet;
        ItemLocation::MoveItem(pItem, pEquipment, position);
    }
    a_pStorage->m_attrInventory.Notify();
    a_pCreature->m_attrEquipment.Notify();
    g_nInventoryFlags = nFlags;
}

// PC 0x00639D30
Messages::MessageType* CCParty::GetType() const
{
    return GetStaticType();
}

// PC 0x00639D40
ItemPossessor* CCParty::AsItemPossessor()
{
    return this;
}

// PC 0x00639DA0
unsigned int CCParty::GetPossessorId() const
{
    return m_idSelf.GetValue();
}

// PC 0x00639DB0
bool CCParty::RemoveFromSelection(unsigned int a_nId)
{
    bool bRemoved = false;
    if (m_aSelectionOrder.Contains(a_nId))
    {
        CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
        if (pCreature != 0)
        {
            if (m_aSelectionOrder.GetSize() > 1)
            {
                m_aSelectionOrder.Remove(a_nId);
                m_attrSelectedCreatures.Get().Remove(pCreature);
                m_attrSelectedCreatures.Notify();
            }
            else
            {
                SelectRelativeCharacter(1);
            }
            bRemoved = true;
        }
    }
    return bRemoved;
}

// PC 0x00639E50
void CCParty::SelectMember(unsigned int a_nId, bool a_bAddToSelection)
{
    bool bSelectable = false;
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (pCreature != 0 && pCreature->m_bSelectable)
    {
        bSelectable = pCreature->IsControlLocked() == 0;
    }
    if (a_bAddToSelection)
    {
        if (IsMemberId(a_nId))
        {
            if (m_aSelectionOrder.GetSize() > 1)
            {
                RemoveFromSelection(a_nId);
            }
        }
        else if (bSelectable)
        {
            AddToSelection(a_nId, true);
        }
    }
    else if (bSelectable)
    {
        if (SelectCharacter(a_nId, true, true))
        {
            CScriptEvent* pEvent = new CScriptEvent();
            pEvent->m_nEventType = EVENT_TYPE_ON_SELECT;
            pEvent->m_nCaller = a_nId;
            pEvent->m_nTarget = a_nId;
            pCreature->ProcessScriptEvent(&pEvent);
        }
    }
}

// PC 0x00639F80
void CCParty::Notify(Messages::Message* a_pMessage)
{
    UpdatePartyState();
}

// PC 0x00639F90
bool CCParty::HandleMessage(const SelectCharacterMessage& a_Message)
{
    SelectMember(a_Message.m_nId, false);
    return true;
}

// PC 0x00639FB0
bool CCParty::HandleMessage(const SelectPartyMemberIndexMessage& a_Message)
{
    unsigned short nIndex = a_Message.m_nIndex;
    const ECBase::ECDynArray<unsigned int>& aMembers = m_attrMembers.Get();
    if (nIndex < aMembers.GetSize())
    {
        SelectMember(aMembers[nIndex], a_Message.m_bAddToSelection);
    }
    return true;
}

// PC 0x0063A020
int CCParty::AddPoolMember(unsigned int a_nId, unsigned int a_nTrackedId)
{
    if (m_attrPoolMembers.Get().Contains(a_nId))
    {
        m_mapTrackedCreatures[a_nId].m_nCreatureId = a_nTrackedId;
        OnChanged();
        return 1;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (pCreature == 0)
    {
        if (a_nId != INVALID_OBJECT_ID)
        {
            g_pAppManager->GetObjectById(a_nId);
        }
        return 0;
    }
    m_attrPoolMembers.Get().Add(a_nId);
    if (pCreature->m_attrStats.GetValue()->GetAutoLevelMode() != 2)
    {
        bool bAutoLevel = m_attrAutoLevelDefault.GetValue();
        pCreature->m_attrStats.GetValue()->SetAutoLevel(bAutoLevel);
    }
    TrackedCreatureInfo info;
    info.m_nCreatureId = a_nTrackedId;
    info.m_nDistance = 0;
    info.m_bTracked = false;
    info.m_bHostile = true;
    m_mapTrackedCreatures.insert(std::pair<const unsigned int, TrackedCreatureInfo>(a_nId, info));
    pCreature->CreateTactics();
    pCreature->SetInventory(m_pInventory);
    pCreature->m_attrStats.GetValue()->CreatePlayerStats();
    CCCreature* pHero = g_pAppManager->GetCreatureById(GetHero());
    if (pHero != 0)
    {
        pHero->m_attrStats.GetValue()->NotifyPartyChange(4, pCreature);
    }
    if (pCreature->m_bIsHero == true)
    {
        SetHero(pCreature);
    }
    else if (pCreature->m_sTag == L"gen00fl_dog")
    {
        m_sDogName = ((TlkString&)pCreature->m_attrName.Get()).GetString();
    }
    OnChanged();
    return 1;
}

// PC 0x0063A240
CCParty* CCParty::Clone() const
{
    return new CCParty(*this);
}


// PC 0x0063A3C0
CCParty::CCParty(void* a_pOwner, unsigned int a_nId)
    : CGameObject(CGameObject::OBJECT_TYPE_PARTY, a_nId)
    , m_attrPartyPickerGUIStatus(0)
    , m_attrAutoLevelDefault(false)
    , m_attrQuickbarLocked(false)
    , m_attrHoldPositions(false)
    , m_attrQuickbarExpandValue(0.0f)
    , m_nMaxLevel(0)
    , m_attrMembers(ECBase::ECDynArray<unsigned int>())
    , m_attrMemberSelected(ECBase::ECDynArray<BoolAttribute>())
    , m_attrSummons(ECBase::ECDynArray<unsigned int>())
    , m_attrSummonSelected(ECBase::ECDynArray<BoolAttribute>())
    , m_attrFollowers(ECBase::ECDynArray<unsigned int>())
    , m_attrSelectableMemberCount(0)
    , m_attrSelectedCount(0)
    , m_attrSelectedChar(INVALID_OBJECT_ID)
    , m_attrSelectedCreatures(ECBase::ECDynArray<CCCreature*>())
    , m_attrMaxMembers(4)
    , m_attrSurvivalSkill(0)
    , m_attrCapturedOnDeath(false)
    , m_attrLeader(0)
    , m_attrHero(0)
    , m_nPendingLeader(INVALID_OBJECT_ID)
    , m_fTotalTime(0.0f)
    , m_attrPoolMembers(ECBase::ECDynArray<unsigned int>())
    , m_attrPartyPickerList(ECBase::ECDynArray<PartyPickerEntry*>())
    , m_attrTrackedCreatures(ECBase::ECDynArray<unsigned int>())
    , m_attrInCamp(false)
    , m_attrApproval(ECBase::ECDynArray<PartyMemberApproval*>())
    , m_vLastLeaderPosition(0.0f, 0.0f, 0.0f)
    , m_SurvivalTargets(0)
    , m_bShowAlerts(true)
    , m_bFirstUpdate(true)
    , m_bInventoryFull(false)
    , m_bBackpackFullReported(false)
{
    GameObjectArray* pObjectArray = g_pAppManager->m_pObjectArray;
    m_idSelf.Set(pObjectArray->AddObject(m_idSelf.GetValue(), this));
    m_nGroupId = 0;
    m_attrLeader.Set(INVALID_OBJECT_ID);
    m_attrHero.Set(INVALID_OBJECT_ID);
    m_pGameData = 0;
    m_pFormation = new PartyFormation();
    m_fUpdateTimer = 0.0f;
    m_nOwnerId = (unsigned int)a_pOwner;
    m_pInventory = new Inventory(m_idSelf.GetValue(), 9, 12);

    RegisterMember(L"Leader", &m_attrLeader);
    RegisterMember(L"Hero", &m_attrHero);
    RegisterMember(L"Members", &m_attrMembers);
    RegisterMember(L"MemberSelected", &m_attrMemberSelected);
    RegisterMember(L"Summons", &m_attrSummons);
    RegisterMember(L"SummonSelected", &m_attrSummonSelected);
    RegisterMember(L"PoolMembers", &m_attrPoolMembers);
    RegisterMember(L"SelectableMemberCount", &m_attrSelectableMemberCount);
    RegisterMember(L"SelectedCount", &m_attrSelectedCount);
    RegisterMember(L"InCamp", &m_attrInCamp);

    m_attrMembers.Get().resize(4);
    m_attrMemberSelected.Get().resize(4);
    m_attrSummons.Get().resize(4);
    m_attrSummonSelected.Get().resize(4);

    RegisterMember(L"Backpack", &m_pInventory->m_attrBackpack);
    RegisterMember(L"BackpackSize", &m_pInventory->m_attrBackpack.GetValue()->m_attrSize);
    RegisterMember(L"BackpackMaxSize", &m_pInventory->m_attrBackpack.GetValue()->m_attrMaxSize);
    RegisterMember(L"BackpackSort", &m_pInventory->m_attrBackpack.GetValue()->m_attrOwner);
    RegisterMember(L"PlotItems", &m_pInventory->m_attrPlotItems);
    RegisterMember(L"Money", &m_pInventory->m_attrMoney);
    RegisterMember(L"TrackedCreatures", &m_attrTrackedCreatures);
    RegisterMember(L"Alerts", &m_Notifications.m_attrAlerts);
    RegisterMember(L"UberAlerts", &m_Notifications.m_attrUberAlerts);
    RegisterMember(L"CapturedOnDeath", &m_attrCapturedOnDeath);
    RegisterMember(L"AutoLevelDefault", &m_attrAutoLevelDefault);
    RegisterMember(L"QuickbarLocked", &m_attrQuickbarLocked);
    RegisterMember(L"HoldPositions", &m_attrHoldPositions);
    RegisterMember(L"QuickbarExpandValue", &m_attrQuickbarExpandValue);
    RegisterMember(L"PartyPickerList", &m_attrPartyPickerList);
    RegisterMember(L"PartyPickerGUIStatus", &m_attrPartyPickerGUIStatus);
    RegisterMember(L"MaxMembers", &m_attrMaxMembers);
    RegisterMember(L"SurvivalSkill", &m_attrSurvivalSkill);
    RegisterMember(L"Approval", &m_attrApproval);
    SmartData::TokenManager::GetInstance()->RegisterMember(L"SelectedChar", &m_attrSelectedChar);

    ECBase::ECClassFactory<Messages::Message>::GetInstance()->Register<HideAlertMessage>(L"HideAlertMessage");
    ECBase::ECClassFactory<Messages::Message>::GetInstance()->Register<HideUberAlertMessage>(L"HideUberAlertMessage");

    m_bRegistered = true;

    C2DASource* pProperties = g_pRules->m_p2DArrays->Get2DA(TWODA_PROPERTIES);
    C2DASource* pExperience = g_pRules->m_p2DArrays->Get2DA(TWODA_EXPERIENCE);
    float fMaxExperience;
    if (pProperties != 0 && pExperience != 0 && pProperties->GetFloat(PROPERTY_SIMPLE_EXPERIENCE, TWODA_COLUMN_MAX, fMaxExperience))
    {
        int nRows = pExperience->GetRowCount();
        for (int i = 0; i < nRows; ++i)
        {
            int nExperience;
            if (!pExperience->GetIntegerByRowId(i, TWODA_COLUMN_XP, nExperience))
            {
                break;
            }
            if (nExperience > (int)fMaxExperience)
            {
                break;
            }
            m_nMaxLevel = i;
        }
    }
    g_pAppManager->m_ProgressDisplay.Show();
}

// PC 0x0063B830
void CCParty::RegisterMessageHandlers()
{
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, SelectCharacterMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, SelectNextCharacterMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, SelectPreviousCharacterMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, SelectPartyMemberIndexMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, ToggleFullPartySelectMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, ToggleHoldPartyMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, HideAlertMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, HideUberAlertMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, ApplyPartyPickerChangesMessage, &CCParty::HandleMessage>();
    Messages::MessageDispatcher::GetInstance()->RegisterHandler<CCParty, ToggleRunWalkMessage, &CCParty::HandleMessage>();
}

// PC 0x0063B8B0
int CCParty::RemovePoolMember(unsigned int a_nId, bool a_bForce)
{
    const ECBase::ECDynArray<unsigned int>& aPoolMembers = GetPoolMembers();
    if (!aPoolMembers.Contains(a_nId))
    {
        return 0;
    }
    CCCreature* pCreature = g_pAppManager->GetCreatureById(a_nId);
    if (!a_bForce)
    {
        if (aPoolMembers.GetSize() <= 1 || (pCreature != 0 && pCreature->m_bIsHero == true))
        {
            return 0;
        }
    }
    m_attrPoolMembers.Get().Remove(a_nId);
    m_mapTrackedCreatures.erase(a_nId);
    if (pCreature != 0)
    {
        pCreature->ClearTactics();
        pCreature->ResetInventory();
        pCreature->m_attrStats.GetValue()->ClearPartyData();
    }
    if (m_attrHero.GetValue() == a_nId)
    {
        m_attrHero.Set(INVALID_OBJECT_ID);
    }
    OnChanged();
    return 1;
}