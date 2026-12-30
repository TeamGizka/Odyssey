///////////////////////////////////////////////////////////////////////////////
//  cstylestorage.cpp
//
//  The moves of a style, loaded from the style's move table.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cstylestorage.h"
#include "cstyleanimstorage.h"
#include <stdio.h>
#include "crules.h"
#include "../AuroraInterface/aurorainterface.h"
#include "../Math3D/math3d.h"
#include "cappbase.h"
#include "ccombat.h"
#include "exotlktable.h"

#define MOVE_NONE                       -1

// The text that joins the moves before (token 0) and the move itself (token 1)
#define STRREF_COMBO_AFTER              4191

// The number of the shared animations among the styles
#define STYLE_SHARED_ANIMATIONS         33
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

// Dead code: not in the PC executable
BOOL CStyleStorage::DumpMoveArrayImage(const char* szFile)
{
    FILE* pFile = fopen(szFile, "wb+");
    if (pFile == NULL)
    {
        EXOASSERTMSG(FALSE, "CStyleStorage::DumpMoveArrayImage : fopen error\n");
        return FALSE;
    }

    if (fwrite(&m_nNumMoves, sizeof(int), 1, pFile) != 1)
    {
        EXOASSERTMSG(FALSE, "CStyleStorage::DumpMoveArrayImage : fwrite error\n");
        return FALSE;
    }

    if (m_nNumMoves > 0)
    {
        if (fwrite(m_pMoves, m_nNumMoves * sizeof(CMoveStorage), 1, pFile) != 1)
        {
            EXOASSERTMSG(FALSE, "CStyleStorage::DumpMoveArrayImage : fwrite error\n");
            return FALSE;
        }
    }

    if (fclose(pFile) != 0)
    {
        EXOASSERTMSG(FALSE, "CStyleStorage::DumpMoveArrayImage : fclose error\n");
        return FALSE;
    }
    return TRUE;
}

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
//
//

// PC 0x0046DEF0
BOOL CStyleStorage::LoadMoveArrayImage(unsigned char* pImage)
{
    m_nNumMoves = *(int*)pImage;
    pImage += sizeof(int);
    if (m_nNumMoves > 0)
    {
        m_pMoves = new CMoveStorage[m_nNumMoves];
        memcpy(m_pMoves, pImage, m_nNumMoves * sizeof(CMoveStorage));
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL GetStyleStorageFileName(int nStyle, CExoString& sFileName)
{
    BOOL bUseExcel = FALSE;
    C2DA* pStyles = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEDATA);
    pStyles->GetINTEntry(nStyle, "UseExcel", &bUseExcel);
    if (g_pRules->Get2DArrays()->GetUseExcel() && bUseExcel)
    {
        pStyles->GetCExoStringEntry(nStyle, "Workbook", &sFileName);
        return FALSE;
    }
    pStyles->GetCExoStringEntry(nStyle, "Move2DA", &sFileName);
    return TRUE;
}

// Dead code: not in the PC executable
char* DumpStyleArrayImages(char* sArguments)
{
    static char sResult[256];
    char szDirectory[256];
    char szFile[256];
    char szLine[256];
    if (sscanf(sArguments, "%s\n", szDirectory) == 1)
    {
        CExoString sName;
        unsigned int nNumStyles = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->m_nNumStyleGroups;
        sprintf(szFile, "%s\\MoveAndAnimArrayDumpSummary.txt", szDirectory);
        FILE* pFile = fopen(szFile, "wb+");
        EXOASSERTMSG(pFile, "DumpStyleArrayImages : fopen error\n");

        //
        // Every style: its moves, its animations and a line of the summary
        //
        for (unsigned int i = 0; i < nNumStyles; i++)
        {
            CStyleStorage* pStorage = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetStyleStorage(i);
            CStyleAnimStorage* pAnimStorage = pStorage->m_pAnimStorage;
            int nStyle = pStorage->m_nStyle;
            BOOL b2DA = GetStyleStorageFileName(nStyle, sName);

            // The moves of the style
            sprintf(szFile, "%s\\MAI_%d.pvd", szDirectory, nStyle);
            pStorage->DumpMoveArrayImage(szFile);

            // The animations of the style
            sprintf(szFile, "%s\\AAI_%d.pvd", szDirectory, nStyle);
            pAnimStorage->DumpAnimArrayImage(szFile);

            // The table or the workbook they come from
            if (b2DA)
            {
                sprintf(szLine, "%s.2da", sName.CStr());
            }
            else
            {
                sprintf(szLine, "%s.xlc", sName.CStr());
            }

            // The name of the file
            if (fwrite(szLine, strlen(szLine), 1, pFile) != 1)
            {
                EXOASSERTMSG(FALSE, "DumpStyleArrayImages : fwrite error\n");
            }

            // The end of the line
            szLine[0] = '\r';
            szLine[1] = '\n';
            fwrite(szLine, 2, 1, pFile);
        }

        //
        // The animations all styles share: one image, under the number of the shared style
        // (it is not one of the groups above)
        //
        CStyleAnimStorage* pSharedStorage = g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->m_pSharedAnimStorage;
        sprintf(szFile, "%s\\AAI_%d.pvd", szDirectory, STYLE_SHARED_ANIMATIONS);
        pSharedStorage->DumpAnimArrayImage(szFile);
        if (fclose(pFile) != 0)
        {
            EXOASSERTMSG(FALSE, "DumpStyleArrayImages : fclose error\n");
        }
        sprintf(sResult, "Created all distinct MoveArray and AnimArray images in %s\n", szDirectory);
    }
    else
    {
        strcpy(sResult, "Invalid arguments\n");
    }
    return sResult;
}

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
//
//
//
//
//
//
//
//
//

// PC 0x0046DFB0
CStyleStorage::CStyleStorage(int nStyle, BOOL bUseDefault, const CExoString& sSoundSet)
{
    m_bUseDefault = bUseDefault;
    m_nStyle = nStyle;
    m_sSoundSet = sSoundSet;
    m_pMoves = NULL;
    m_pAnimStorage = new CStyleAnimStorage(nStyle, bUseDefault);
    C2DA* pStyles = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEDATA);
    int nValue;
    BOOL bUseExcel = FALSE;
    pStyles->GetINTEntry(nStyle, "UseExcel", &bUseExcel);
    CExoString sValue;
    C2DA cTable;
    BOOL bFailed = TRUE;
    if (g_pRules->Get2DArrays()->GetUseExcel() && bUseExcel)
    {
        CExoString sWorkbook;
        CExoString sWorksheet;
        pStyles->GetCExoStringEntry(nStyle, "Workbook", &sWorkbook);
        pStyles->GetCExoStringEntry(nStyle, "MoveWorksheet", &sWorksheet);
        bFailed = !cTable.Load2DArray(sWorkbook, sWorksheet);
    }
    if (bFailed)
    {
        CExoString s2DA;
        pStyles->GetCExoStringEntry(nStyle, "Move2DA", &s2DA);
        cTable.SetResRef(s2DA, FALSE);
        bFailed = !cTable.Load2DArray();
    }
    if (bFailed)
    {
        // Without the table the moves come from the image of the array
        char szName[256];
        sprintf(szName, "MAI_%d", nStyle);
        BOOL bLoaded = FALSE;
        {
            BinaryDataResource cImage(szName);
            if (cImage.LoadBytes())
            {
                unsigned char* pImage = (unsigned char*)cImage.GetDataBytes();
                if (pImage)
                {
                    LoadMoveArrayImage(pImage);
                    bLoaded = TRUE;
                }
                cImage.UnloadBytes();
                if (bLoaded)
                {
                    return;
                }
            }
        }
        sprintf(szName, "Could not find 2da for CStyleStorage %d.", nStyle);
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, szName);
        m_nNumMoves = 1;
        m_pMoves = new CMoveStorage[1];
        return;
    }
    else
    {
        m_nNumMoves = cTable.GetNumRows();
        m_pMoves = new CMoveStorage[GetNumMoves()];
        for (int i = 0; i < GetNumMoves(); i++)
        {
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_NAME_REF, &nValue);
            m_pMoves[i].SetNameStrRef(nValue);
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_DESC_REF, &nValue);
            m_pMoves[i].SetDescStrRef(nValue);
            if (cTable.GetINTEntry(i, STYLEMOVE_COLUMN_PRE_MOVE, &nValue) && nValue != -1)
            {
                m_pMoves[i].SetPreviousMove(nValue);
            }
            else
            {
                m_pMoves[i].SetPreviousMove(MOVE_ANY);
            }
            if (cTable.GetINTEntry(i, STYLEMOVE_COLUMN_PREREQ_CHOICES, &nValue) && nValue != -1)
            {
                m_pMoves[i].SetPrereqChoices(nValue);
            }
            else
            {
                m_pMoves[i].SetPrereqChoices(0);
            }
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_MOVE, &nValue);
            m_pMoves[i].SetInput(nValue);
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_ANIM_NUMBER, &nValue);
            m_pMoves[i].SetAnimation(nValue);
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_HEA_COST, &nValue);
            m_pMoves[i].SetHealthCost(nValue);
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_CHI_COST, &nValue);
            m_pMoves[i].SetChiCost(nValue);
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_FOC_COST, &nValue);
            m_pMoves[i].SetFocusCost(nValue);
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_DRU_COST, &nValue);
            m_pMoves[i].SetDrunkCost(nValue);
            BOOL bFound = cTable.GetINTEntry(i, STYLEMOVE_COLUMN_BACKUP_MOVE, &nValue);
            if (bFound && nValue != -1)
            {
                m_pMoves[i].SetBackupMove(nValue);
            }
            else
            {
                m_pMoves[i].SetBackupMove(-1);
            }
            cTable.GetINTEntry(i, STYLEMOVE_COLUMN_CHI_QUANTA_COST, &nValue);
            m_pMoves[i].SetChiQuantaCost(nValue);
        }
    }
}

// PC 0x0046E5D0
CStyleStorage::~CStyleStorage()
{
    if (m_pMoves)
    {
        delete[] m_pMoves;
        m_pMoves = NULL;
    }
    if (m_pAnimStorage)
    {
        delete m_pAnimStorage;
        m_pAnimStorage = NULL;
    }
}

int CStyleStorage::GetNumExistentMoves()
{
    int nCount = 0;
    for (int nMove = 0; nMove < m_nNumMoves; nMove++)
    {
        if (GetMoveExists(nMove))
        {
            nCount++;
        }
    }
    return nCount;
}

CMoveStorage* CStyleStorage::GetMoveByExistentIndex(int nIndex)
{
    int nExistent = 0;
    for (int nMove = 0; nMove < m_nNumMoves; nMove++)
    {
        if (GetMoveExists(nMove))
        {
            if (nExistent == nIndex)
            {
                return &m_pMoves[nMove];
            }
            nExistent++;
        }
    }
    return NULL;
}

// PC 0x0046DF90
BOOL CStyleStorage::GetMoveExists(int nMove)
{
    if (m_pMoves[nMove].GetAnimation())
    {
        return TRUE;
    }
    return FALSE;
}

BOOL CStyleStorage::CalculateExistentComboDescriptionWithPrerequisites(int nIndex)
{
    STR_RES strRes;
    CMoveStorage* pMove = GetMoveByExistentIndex(nIndex);
    if (pMove != NULL)
    {
        int nPreviousMove = pMove->GetPreviousMove();
        if (nPreviousMove == MOVE_NONE || nPreviousMove == MOVE_ANY)
        {
            pMove->CalculateDescCombo();
        }
        else
        {
            CalculateComboDescriptionWithPrerequisites(nPreviousMove);
            g_pExoBase->GetTlkTable()->SetCustomToken(0, g_pAppBase->GetCombat()->m_sComboDescription);
            pMove->CalculateDescCombo();
            g_pExoBase->GetTlkTable()->SetCustomToken(1, g_pAppBase->GetCombat()->m_sComboDescription);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_AFTER, strRes, 0, TRUE, TRUE);
            g_pAppBase->GetCombat()->m_sComboDescription = strRes.m_sString;
        }
    }
    return TRUE;
}

BOOL CStyleStorage::CalculateComboDescriptionWithPrerequisites(int nMove)
{
    STR_RES strRes;
    CMoveStorage* pMove = GetMove(nMove);
    if (pMove != NULL)
    {
        int nPreviousMove = pMove->GetPreviousMove();
        if (nPreviousMove == MOVE_NONE || nPreviousMove == MOVE_ANY)
        {
            pMove->CalculateDescCombo();
        }
        else
        {
            CalculateComboDescriptionWithPrerequisites(nPreviousMove);
            g_pExoBase->GetTlkTable()->SetCustomToken(0, g_pAppBase->GetCombat()->m_sComboDescription);
            pMove->CalculateDescCombo();
            g_pExoBase->GetTlkTable()->SetCustomToken(1, g_pAppBase->GetCombat()->m_sComboDescription);
            g_pExoBase->GetTlkTable()->Fetch(STRREF_COMBO_AFTER, strRes, 0, TRUE, TRUE);
            g_pAppBase->GetCombat()->m_sComboDescription = strRes.m_sString;
        }
    }
    return TRUE;
}
