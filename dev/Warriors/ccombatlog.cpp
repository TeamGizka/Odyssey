///////////////////////////////////////////////////////////////////////////////
//  ccombatlog.cpp
//
//  The combat log: one line per combat event, tagged from combatlog.2da.
///////////////////////////////////////////////////////////////////////////////

#include "ccombatlog.h"
#include "crules.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "carea.h"
#include "cplayercreature.h"

extern int memoryused;

// PC 0x0044AA10
void CCombatLog::LogMessage(int nType, const CExoString& sMessage, const CExoString& sParam1, const CExoString& sParam2, const CExoString& sParam3)
{
    CExoString sLine;
    CExoString sTag;
    g_pRules->Get2DArrays()->Get2DA(TWODA_COMBATLOG)->GetCExoStringEntry(nType, "Tag", &sTag);
    if (!sTag.IsEmpty())
    {
        sLine = sTag + ", ";
    }
    if (!sMessage.IsEmpty())
    {
        sLine = sLine + sMessage;
    }
    if (!sParam1.IsEmpty())
    {
        sLine = sLine + ", " + sParam1;
    }
    if (!sParam2.IsEmpty())
    {
        sLine = sLine + ", " + sParam2;
    }
    if (!sParam3.IsEmpty())
    {
        sLine = sLine + ", " + sParam3;
    }
    int nTimeStamp = 0;
    g_pRules->Get2DArrays()->Get2DA(TWODA_COMBATLOG)->GetINTEntry(nType, "TimeStamp", &nTimeStamp);
    if (nTimeStamp > 0)
    {
        g_pExoBase->GetExoDebug()->m_sLogDirectory.DummyFormat(sLine.CStr());
    }
    else
    {
        g_pExoBase->GetExoDebug()->m_sLogDirectory.DummyFormat(sLine.CStr());
    }
}

void CCombatLog::LogSummary()
{
    CExoString sMessage;
    sMessage.Format("Summary Money %d", g_pAppBase->GetCampaign()->GetPlayerCreature()->GetMoney());
    LogMessage(0, sMessage, "", "", "");
    sMessage.Format("Summary XP %d", g_pAppBase->GetCampaign()->GetPlayerCreature()->m_nExperience);
    LogMessage(0, sMessage, "", "", "");
}

// PC 0x0044AD50
void CCombatLog::LogMemory()
{
    CExoString sMessage;
    CArea* pArea = g_pAppBase->GetCampaign()->GetActiveArea();
    sMessage.Format(" Area: %s Memory: %5.2f", pArea->GetResRef().GetResRefStr(), memoryused / 1024.0f);
    LogMessage(0, sMessage, "", "", "");
}
