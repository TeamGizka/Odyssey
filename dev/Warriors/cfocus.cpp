///////////////////////////////////////////////////////////////////////////////
//  cfocus.cpp
//
//  The focus of a creature: the stat, and what being in focus mode costs.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "resgff.h"
#include "../Math3D/math3d.h"
#include "cfocus.h"
#include "cfocusrules.h"
#include "crules.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccreature.h"
#include "cguimanager.h"
#include "cpanelcombathealth.h"

#define FOCUS_DRAIN_RATE            0.01f
#define FOCUS_DRAIN_RATE_FORCED     0.2f

extern const int infinitefocus = 0;

CFocusInternal::CFocusInternal()
{
    m_fStatMax = 0.0f;
    m_fStatCur = 0.0f;
    m_fPacketsMax = 0.0f;
    m_fStatPerPacket = 0.0f;
}

// PC 0x00456650
void CFocusInternal::SetStatMax(float fStat)
{
    float fDelta = fStat - m_fStatMax;
    m_fStatMax = max(fStat, 0.0f);
    SetStatCur(m_fStatCur + fDelta);
    Resync();
}

// PC 0x00456290
void CFocusInternal::SetStatCur(float fStat)
{
    m_fStatCur = max(fStat, 0.0f);
    m_fStatCur = min(m_fStatCur, m_fStatMax);
}

// PC 0x004566E0
void CFocusInternal::SetPacketsMax(int nPackets)
{
    m_fPacketsMax = max((float)nPackets, 0.0f);
    Resync();
}

// No code of its own in the executable: every call is expanded
void CFocusInternal::Resync()
{
    if (m_fPacketsMax != 0.0f)
    {
        m_fStatPerPacket = m_fStatMax / m_fPacketsMax;
    }
    else
    {
        m_fStatPerPacket = 0.0f;
    }
}

// No code of its own in the executable: every call is expanded
void CFocusInternal::RemovePackets(float fPackets)
{
    SetStatCur(m_fStatCur - fPackets * m_fStatPerPacket);
}

// PC 0x004562D0
BOOL CFocusInternal::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    m_fStatMax = pRes->ReadFieldFLOAT(pStruct, "STAT_MAX", bSuccess, 0.0f);
    m_fStatCur = pRes->ReadFieldFLOAT(pStruct, "STAT_CUR", bSuccess, 0.0f);
    m_fPacketsMax = pRes->ReadFieldFLOAT(pStruct, "PACKETS", bSuccess, 0.0f);
    Resync();
    return TRUE;
}

// PC 0x00456360
BOOL CFocusInternal::Save(CResGFF* pRes, CResStruct* pStruct)
{
    float fStatMax = m_fStatMax;
    if (fStatMax)
    {
        pRes->WriteFieldFLOAT(pStruct, fStatMax, "STAT_MAX");
    }
    float fStatCur = m_fStatCur;
    if (fStatCur)
    {
        pRes->WriteFieldFLOAT(pStruct, fStatCur, "STAT_CUR");
    }
    float fPacketsMax = m_fPacketsMax;
    if (fPacketsMax)
    {
        pRes->WriteFieldFLOAT(pStruct, fPacketsMax, "PACKETS");
    }
    return TRUE;
}

// PC 0x00456400
CFocus::CFocus()
{
    m_fTimeFactor = 0.5f;
    m_oidOwner = CObjectId::INVALID_OID;
    m_fDamage = 1.0f;
    m_fDazed = 0.0f;
    m_bInvulnerable = FALSE;
    m_bVulnerable = FALSE;
}

// PC 0x00456440
void CFocus::LowerTimeRemaining(float fTime, BOOL bForce)
{
    if (bForce)
    {
        fTime *= FOCUS_DRAIN_RATE_FORCED;
    }
    else
    {
        fTime *= FOCUS_DRAIN_RATE;
    }
    RemovePackets(fTime);
}

// PC 0x00456730
void CFocus::SetStat(float fStat, BOOL bApplyEffects)
{
    if (bApplyEffects)
    {
        CCreature* pCreature = GetParentCreature();
        if (pCreature)
        {
            CFocusRules cFocusRules = g_pRules->m_cFocusRules;
            cFocusRules.ApplyEffects(pCreature, (int)m_fStatMax, (int)fStat);
        }
    }
    SetStatMax(fStat);
}

CCreature* CFocus::GetParentCreature()
{
    return g_pAppBase->GetCampaign()->GetCreature(m_oidOwner);
}

// PC 0x004564A0
BOOL CFocus::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;

    CFocusInternal::Load(pRes, pStruct);
    m_fTimeFactor = pRes->ReadFieldFLOAT(pStruct, "TIMEFACTOR", bSuccess, 0.0f);
    m_fDamage = pRes->ReadFieldFLOAT(pStruct, "DAMAGE", bSuccess, 0.0f);
    m_fSwing = pRes->ReadFieldFLOAT(pStruct, "SWING", bSuccess, 0.0f);
    m_fDazed = pRes->ReadFieldFLOAT(pStruct, "DAZED", bSuccess, 0.0f);
    m_bInvulnerable = pRes->ReadFieldINT(pStruct, "INVUL", bSuccess, 0);
    m_bVulnerable = pRes->ReadFieldINT(pStruct, "VUL", bSuccess, 0);
    return TRUE;
}

// PC 0x00456550
BOOL CFocus::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CFocusInternal::Save(pRes, pStruct);
    float fTimeFactor = m_fTimeFactor;
    if (fTimeFactor)
    {
        pRes->WriteFieldFLOAT(pStruct, fTimeFactor, "TIMEFACTOR");
    }
    float fDamage = m_fDamage;
    if (fDamage)
    {
        pRes->WriteFieldFLOAT(pStruct, fDamage, "DAMAGE");
    }
    float fSwing = m_fSwing;
    if (fSwing)
    {
        pRes->WriteFieldFLOAT(pStruct, fSwing, "SWING");
    }
    float fDazed = m_fDazed;
    if (fDazed)
    {
        pRes->WriteFieldFLOAT(pStruct, fDazed, "DAZED");
    }
    if (m_bInvulnerable)
    {
        pRes->WriteFieldINT(pStruct, m_bInvulnerable, "INVUL");
    }
    if (m_bVulnerable)
    {
        pRes->WriteFieldINT(pStruct, m_bVulnerable, "VUL");
    }
    return TRUE;
}

void CFocus::RemoveSwingCost(int nCost)
{
    SetStatCur(m_fStatCur - nCost * m_fSwing);
}

// PC 0x004567C0
void CFocus::SetStatMax(float fStat)
{
    CFocusInternal::SetStatMax(fStat);

    CCreature* pCreature = GetParentCreature();
    if (pCreature && pCreature->AsCPlayerCreature() && g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))
    {
        ((CPanelCombatHealth*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))->m_bStatsChanged = TRUE;
    }
}
