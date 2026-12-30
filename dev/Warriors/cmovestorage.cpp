///////////////////////////////////////////////////////////////////////////////
//  cmovestorage.cpp
//
//  A move kept until it is carried out.
///////////////////////////////////////////////////////////////////////////////

#include "cmovestorage.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "ccombat.h"
#include "exotlktable.h"


// The text that joins the part before (token 0) and the part behind (token 1)
#define STRREF_COMBO_THEN                   4190

// PC 0x0045EAF0
CMoveStorage::CMoveStorage()
{
    m_nDescStrRef = 0;
    m_nPreviousMove = MOVE_ANY;
    m_nInput = 0;
    m_nAnimation = 0;
    m_nNameStrRef = 0;
    m_nPrereqChoices = 0;
    m_nChiCost = 0;
    m_nHealthCost = 0;
    m_nFocusCost = 0;
    m_nDrunkCost = 0;
    m_nChiQuantaCost = 0;
    m_nBackupMove = -1;
}

int CMoveStorage::CalculateDescCombo()
{
    CExoString sResult("");
    CExoString sPart("");
    STR_RES strRes;
    BOOL bFound = FALSE;

    unsigned int nPart = m_nInput & 0xF;
    if (nPart)
    {
        sPart = "P";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        sResult = sPart;
        bFound = TRUE;
    }

    nPart = (m_nInput >> 4) & 0xF;
    if (nPart)
    {
        sPart = "B";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        if (bFound)
        {
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sResult);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sPart);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_THEN, strRes, 0, TRUE, TRUE);
            sResult = strRes.m_sString;
        }
        else
        {
            bFound = TRUE;
            sResult = sPart;
        }
    }

    nPart = (m_nInput >> 8) & 0xF;
    if (nPart)
    {
        sPart = "K";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        if (bFound)
        {
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sResult);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sPart);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_THEN, strRes, 0, TRUE, TRUE);
            sResult = strRes.m_sString;
        }
        else
        {
            bFound = TRUE;
            sResult = sPart;
        }
    }

    nPart = (m_nInput >> 12) & 0xF;
    if (nPart)
    {
        sPart = "S";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        if (bFound)
        {
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sResult);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sPart);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_THEN, strRes, 0, TRUE, TRUE);
            sResult = strRes.m_sString;
        }
        else
        {
            bFound = TRUE;
            sResult = sPart;
        }
    }

    nPart = (m_nInput >> 16) & 0xF;
    if (nPart)
    {
        sPart = "L";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        if (bFound)
        {
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sResult);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sPart);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_THEN, strRes, 0, TRUE, TRUE);
            sResult = strRes.m_sString;
        }
        else
        {
            bFound = TRUE;
            sResult = sPart;
        }
    }

    nPart = (m_nInput >> 20) & 0xF;
    if (nPart)
    {
        sPart = "R";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        if (bFound)
        {
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sResult);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sPart);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_THEN, strRes, 0, TRUE, TRUE);
            sResult = strRes.m_sString;
        }
        else
        {
            bFound = TRUE;
            sResult = sPart;
        }
    }

    nPart = (m_nInput >> 24) & 0xF;
    if (nPart)
    {
        sPart = "U";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        if (bFound)
        {
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sResult);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sPart);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_THEN, strRes, 0, TRUE, TRUE);
            sResult = strRes.m_sString;
        }
        else
        {
            bFound = TRUE;
            sResult = sPart;
        }
    }

    nPart = (m_nInput >> 28) & 0xF;
    if (nPart)
    {
        sPart = "D";
        while (nPart >>= 1)
        {
            sPart = sPart + "-";
        }
        if (bFound)
        {
            g_pExoBase->GetTlkTable()->SetCustomToken(0, sResult);
            g_pExoBase->GetTlkTable()->SetCustomToken(1, sPart);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_THEN, strRes, 0, TRUE, TRUE);
            sResult = strRes.m_sString;
        }
        else
        {
            bFound = TRUE;
            sResult = sPart;
        }
    }

    g_pAppBase->GetCombat()->m_sComboDescription = sResult;
    return TRUE;
}
