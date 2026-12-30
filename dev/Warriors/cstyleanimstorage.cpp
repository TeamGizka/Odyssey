///////////////////////////////////////////////////////////////////////////////
//  cstyleanimstorage.cpp
//
//  The animations of a style, loaded from the style's animation table; styles
//  that use the shared animations index past the shared ones.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "cstyleanimstorage.h"
#include "ccrusteffect.h"
#include "cappbase.h"
#include "ccombat.h"
#include "ccombatstyles.h"
#include <string.h>
#include <stdio.h>
#include "crules.h"
#include "../AuroraInterface/aurorainterface.h"

#define ANIM_IMAGE_TEXT_LENGTH          2048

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
BOOL CStyleAnimStorage::DumpAnimArrayImage(const char* szFileName)
{
    int nLength;
    FILE* pFile = fopen(szFileName, "wb+");
    if (pFile == NULL)
    {
        EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fopen error\n");
        return FALSE;
    }
    if (fwrite(&m_nNumMoves, sizeof(int), 1, pFile) != 1)

    {
        EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
        return FALSE;
    }

    for (int i = 0; i < m_nNumMoves; i++)
    {

        if (fwrite(&m_pMoves[i], sizeof(CAnimMoveStorage), 1, pFile) != 1)
        {
            EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
            return FALSE;
        }

        nLength = strlen(m_pMoves[i].m_sAnim.CStr());
        if (fwrite(&nLength, sizeof(int), 1, pFile) != 1)
        {
            EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
            return FALSE;
        }
        if (nLength > 0)
        {
            if (fwrite(m_pMoves[i].m_sAnim.CStr(), nLength, 1, pFile) != 1)
            {
                EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
                return FALSE;
            }
        }

        nLength = strlen(m_pMoves[i].m_sSwingSound.CStr());
        if (fwrite(&nLength, sizeof(int), 1, pFile) != 1)
        {
            EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
            return FALSE;
        }
        if (nLength > 0)
        {
            if (fwrite(m_pMoves[i].m_sSwingSound.CStr(), nLength, 1, pFile) != 1)
            {
                EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
                return FALSE;
            }
        }

        nLength = strlen(m_pMoves[i].m_sImpactScript.CStr());
        if (fwrite(&nLength, sizeof(int), 1, pFile) != 1)
        {
            EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
            return FALSE;
        }
        if (nLength > 0)
        {
            if (fwrite(m_pMoves[i].m_sImpactScript.CStr(), nLength, 1, pFile) != 1)
            {
                EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fwrite error\n");
                return FALSE;
            }
        }
    }

    if (fclose(pFile))
    {
        EXOASSERTMSG(FALSE, "CStyleAnimStorage::DumpAnimArrayImage : fclose error\n");
        return FALSE;
    }
    return FALSE;
}

// PC 0x0046A5F0
BOOL CStyleAnimStorage::LoadAnimArrayImage(unsigned char* pImage)
{
    CExoString sText;
    m_nNumMoves = *(int*)pImage;
    pImage += sizeof(int);
    if (m_nNumMoves > 0)
    {
        m_pMoves = new CAnimMoveStorage[m_nNumMoves];
        for (int i = 0; i < m_nNumMoves; i++)
        {
            char szText[ANIM_IMAGE_TEXT_LENGTH];
            memcpy(&m_pMoves[i], pImage, sizeof(CAnimMoveStorage));
            pImage += sizeof(CAnimMoveStorage);
            int nAnimLength = *(int*)pImage;
            pImage += sizeof(int);
            if (nAnimLength > 0)
            {
                memcpy(szText, pImage, nAnimLength);
                pImage += nAnimLength;
                szText[nAnimLength] = 0;
                sText = szText;
                memset(&m_pMoves[i].m_sAnim, 0, sizeof(CExoString));
                m_pMoves[i].SetAnim(sText);
            }
            else
            {
                sText = "";
                memset(&m_pMoves[i].m_sAnim, 0, sizeof(CExoString));
                m_pMoves[i].SetAnim(sText);
            }
            int nSoundLength = *(int*)pImage;
            pImage += sizeof(int);
            if (nSoundLength > 0)
            {
                memcpy(szText, pImage, nSoundLength);
                pImage += nSoundLength;
                szText[nSoundLength] = 0;
                sText = szText;
                memset(&m_pMoves[i].m_sSwingSound, 0, sizeof(CExoString));
                m_pMoves[i].SetSwingSound(sText);
            }
            else
            {
                sText = "";
                memset(&m_pMoves[i].m_sSwingSound, 0, sizeof(CExoString));
                m_pMoves[i].SetSwingSound(sText);
            }
            int nScriptLength = *(int*)pImage;
            pImage += sizeof(int);
            if (nScriptLength > 0)
            {
                memcpy(szText, pImage, nScriptLength);
                pImage += nScriptLength;
                szText[nScriptLength] = 0;
                sText = szText;
                memset(&m_pMoves[i].m_cImpactScript, 0, sizeof(CResRef));
                memset(&m_pMoves[i].m_sImpactScript, 0, sizeof(CExoString));
                m_pMoves[i].SetImpactScript(sText);
                m_pMoves[i].SetImpactScriptText(sText);
            }
            else
            {
                sText = "";
                memset(&m_pMoves[i].m_cImpactScript, 0, sizeof(CResRef));
                memset(&m_pMoves[i].m_sImpactScript, 0, sizeof(CExoString));
                m_pMoves[i].SetImpactScript(sText);
                m_pMoves[i].SetImpactScriptText(sText);
            }
        }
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

// PC 0x0046A930
CStyleAnimStorage::CStyleAnimStorage(int nStyle, BOOL bUseShared)
{
    m_bUseShared = bUseShared;
    m_nStyle = nStyle;
    m_pMoves = NULL;
    m_nNumMoves = 0;
    C2DA* pStyles = g_pRules->Get2DArrays()->Get2DA(TWODA_STYLEDATA);
    int nValue;
    float fValue;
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
        pStyles->GetCExoStringEntry(nStyle, "AnimSoundWorksheet", &sWorksheet);
        bFailed = !cTable.Load2DArray(sWorkbook, sWorksheet);
    }
    if (bFailed)
    {
        CExoString s2DA;
        pStyles->GetCExoStringEntry(nStyle, "AnimSound2DA", &s2DA);
        cTable.SetResRef(s2DA, FALSE);
        bFailed = !cTable.Load2DArray();
    }
    if (bFailed)
    {
        // Without the table the moves come from the image of the array
        char szName[256];
        sprintf(szName, "AAI_%d", nStyle);
        BOOL bLoaded = FALSE;
        {
            BinaryDataResource cImage(szName);
            if (cImage.LoadBytes())
            {
                unsigned char* pImage = (unsigned char*)cImage.GetDataBytes();
                if (pImage)
                {
                    LoadAnimArrayImage(pImage);
                    bLoaded = TRUE;
                }
                cImage.UnloadBytes();
                if (bLoaded)
                {
                    return;
                }
            }
        }
        sprintf(szName, "Could not find 2da for CStyleAnimStorage %d.", nStyle);
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, szName);
        m_nNumMoves = 1;
        m_pMoves = new CAnimMoveStorage[1];
        return;
    }
    else
    {
        m_nNumMoves = cTable.GetNumRows();
        m_pMoves = new CAnimMoveStorage[m_nNumMoves];
        for (int i = 0; i < m_nNumMoves; i++)
        {
            cTable.GetCExoStringEntry(i, STYLEANIM_COLUMN_ANIM, &sValue);
            m_pMoves[i].SetAnim(sValue);
            if (cTable.GetFLOATEntry(i, STYLEANIM_COLUMN_ANIM_SPEED, &fValue))
            {
                m_pMoves[i].SetAnimSpeed(fValue);
            }
            cTable.GetFLOATEntry(i, STYLEANIM_COLUMN_MIN_RANGE, &fValue);
            m_pMoves[i].SetMinRange(fValue);
            cTable.GetFLOATEntry(i, STYLEANIM_COLUMN_MAX_RANGE, &fValue);
            m_pMoves[i].SetMaxRange(fValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_HDAMAGE, &nValue);
            m_pMoves[i].SetHealthDamage(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_CDAMAGE, &nValue);
            m_pMoves[i].SetChiDamage(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_FDAMAGE, &nValue);
            m_pMoves[i].SetFocusDamage(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_DDAMAGE, &nValue);
            m_pMoves[i].SetDrunkDamage(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_EDAMAGE, &nValue);
            m_pMoves[i].SetEnergyDamage(nValue);
            cTable.GetCExoStringEntry(i, STYLEANIM_COLUMN_SWING_SOUND, &sValue);
            m_pMoves[i].SetSwingSound(sValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_HIT_SOUND, &nValue);
            m_pMoves[i].SetHitSound(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_ACTIVE_PARTS, &nValue);
            m_pMoves[i].SetActiveParts(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_AI_MOVE_TYPE, &nValue);
            m_pMoves[i].SetAIMoveType(nValue);
            if (cTable.GetINTEntry(i, STYLEANIM_COLUMN_CONTINUE_ANIM, &nValue))
            {
                m_pMoves[i].SetContinueAnim(nValue);
            }
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_REFRACT_TIME, &nValue))
            {
                m_pMoves[i].SetRefractTime(0);
            }
            else
            {
                m_pMoves[i].SetRefractTime(nValue);
            }
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_TIME_BUFFER, &nValue))
            {
                m_pMoves[i].SetTimeBuffer(0);
            }
            else
            {
                m_pMoves[i].SetTimeBuffer(nValue);
            }
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_SPELL_ID, &nValue);
            m_pMoves[i].SetSpellId(nValue);
            cTable.GetCExoStringEntry(i, STYLEANIM_COLUMN_IMPACT_SCRIPT, &sValue);
            m_pMoves[i].SetImpactScript(sValue);
            m_pMoves[i].SetImpactScriptText(sValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_EFFECT_ID, &nValue))
            {
                nValue = -1;
            }
            m_pMoves[i].SetEffectId(nValue);
            cTable.GetFLOATEntry(i, STYLEANIM_COLUMN_EFFECT_DURATION, &fValue);
            m_pMoves[i].SetEffectDuration(fValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_EFFECT_PARAMETER, &nValue);
            m_pMoves[i].SetEffectParameter(nValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_IMPACT_VISUAL_EFFECT_ID, &nValue))
            {
                nValue = -1;
            }
            m_pMoves[i].SetImpactVisualEffectId(nValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_IMPACT_VISUAL_VFX_ID, &nValue))
            {
                nValue = -1;
            }
            m_pMoves[i].SetImpactVisualVFXId(nValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_MOVE_VISUAL_EFFECT_ID, &nValue))
            {
                nValue = -1;
            }
            m_pMoves[i].SetMoveVisualEffectId(nValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_UNBLOCKABLE, &nValue))
            {
                nValue = 0;
            }
            if (nValue)
            {
                m_pMoves[i].SetUnblockable(TRUE);
            }
            else
            {
                m_pMoves[i].SetUnblockable(FALSE);
            }
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_WEAPON_STREAK, &nValue))
            {
                nValue = 0;
            }
            if (nValue)
            {
                m_pMoves[i].SetWeaponStreak(TRUE);
            }
            else
            {
                m_pMoves[i].SetWeaponStreak(FALSE);
            }
            if (!cTable.GetFLOATEntry(i, STYLEANIM_COLUMN_TRANS_TIME, &fValue))
            {
                fValue = -1.0f;
            }
            m_pMoves[i].SetTransitionTime(fValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_BLEND_TYPE, &nValue))
            {
                nValue = 0;
            }
            m_pMoves[i].SetBlendType(nValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_START_FRAME, &nValue))
            {
                nValue = 0;
            }
            m_pMoves[i].SetStartFrame(nValue);
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_GRAB_SUCCESS, &nValue))
            {
                nValue = 0;
            }
            if (nValue)
            {
                m_pMoves[i].SetGrabSuccess(TRUE);
            }
            else
            {
                m_pMoves[i].SetGrabSuccess(FALSE);
            }
            if (!cTable.GetINTEntry(i, STYLEANIM_COLUMN_GRAB_FAIL, &nValue))
            {
                nValue = 0;
            }
            if (nValue)
            {
                m_pMoves[i].SetGrabFail(TRUE);
            }
            else
            {
                m_pMoves[i].SetGrabFail(FALSE);
            }
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_GRAB_MONSTER, &nValue);
            m_pMoves[i].SetGrabMonster(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_THROWN_ANIM, &nValue);
            m_pMoves[i].SetThrownAnimation(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_SYNERGY_PRESTATE, &nValue);
            m_pMoves[i].SetSynergyPrestate(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_SYNERGY_START, &nValue);
            m_pMoves[i].SetSynergyStart(nValue);
            cTable.GetFLOATEntry(i, STYLEANIM_COLUMN_SYNERGY_DURATION, &fValue);
            m_pMoves[i].SetSynergyDuration(fValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_SYNERGY_EFFECT, &nValue);
            m_pMoves[i].SetSynergyEffect(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_PLAY_FULL_SPEED, &nValue);
            m_pMoves[i].SetPlayFullSpeed(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_CAMERA_BEHAVIOR, &nValue);
            m_pMoves[i].SetCameraBehavior(nValue);
            BOOL bFound = cTable.GetINTEntry(i, STYLEANIM_COLUMN_KNOCKDOWN_AVAILABLE, &nValue);
            if (!bFound)
            {
                nValue = 0;
            }
            m_pMoves[i].SetKnockdownAvailable(nValue);
            cTable.GetINTEntry(i, STYLEANIM_COLUMN_KNOCKBACK_EFFECT, &nValue);
            m_pMoves[i].SetKnockbackEffect(nValue);
        }
    }
}

// PC 0x0046B370
CStyleAnimStorage::~CStyleAnimStorage()
{
    delete[] m_pMoves;
}

static BOOL g_bGetMoveByIndexDefaultModeInitialized = FALSE;
static CAnimMoveStorage g_GetMoveByIndexDefaultMove;

// PC 0x0046A570
CAnimMoveStorage* CStyleAnimStorage::GetMoveByIndex(int nIndex)
{
    if (m_bUseShared)
    {
        if (nIndex < g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetSharedAnimStorage()->GetNumMoves())
        {
            return g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetSharedAnimStorage()->GetMoveByIndex(nIndex);
        }
        return &m_pMoves[nIndex - g_pAppBase->GetCombat()->GetCombatStyles()->GetStyleTree()->GetSharedAnimStorage()->GetNumMoves()];
    }

    if (nIndex < 0 || nIndex >= m_nNumMoves)
    {
        if (!g_bGetMoveByIndexDefaultModeInitialized)
        {
            g_bGetMoveByIndexDefaultModeInitialized = TRUE;
        }
        return &g_GetMoveByIndexDefaultMove;
    }
    return &m_pMoves[nIndex];
}
