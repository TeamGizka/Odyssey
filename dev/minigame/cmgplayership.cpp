///////////////////////////////////////////////////////////////////////////////
//  cmgplayership.cpp
//
//  The ship of a player of the mini-game.
///////////////////////////////////////////////////////////////////////////////

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "exobase.h"
#include "resgff.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../exosound/exosound.h"
#include "xbinput.h"
#include "../Warriors/cdtree.h"
#include "../Warriors/cwartlktable.h"
#include "../Warriors/cguimanager.h"
#include "../Warriors/cguiareatransition.h"
#include "../Warriors/cgameoptions.h"
#include "../Warriors/cmgingamestats.h"
#include "../Warriors/cappbase.h"
#include "cmgplayership.h"
#include "mgpowerup.h"
#include "cminigame.h"

#define MGSHIP_TURN_TOLERANCE           2.0f
#define MGSHIP_INVULNERABLE_TIME        2.0f
#define MGSHIP_ENTER_SPEED              40.0f
#define MGSHIP_FALL_SPEED_FACTOR        0.8f
#define MGSHIP_MAX_CHI                  1000
#define MGSHIP_TEXT_BORDER              5
#define MGSHIP_BLINK_DIVISOR             2.2f
//

extern CAurScene* g_pScene;
CAurObject* NewCAurObject(char* sModel, char* sName, FILE* pModelFile, FILE* pVertexFile, FILE* pDataFile);

// PC 0x00689520
CMGPlayerShip::CMGPlayerShip()
{
    Reset();
}

// PC 0x006889C0
void CMGPlayerShip::Reset()
{
    m_nScorePoints = 0;
    m_nSpecial = -1;
    m_nGamepad = -1;
    m_nNumShots = 0;
    m_nNumKills = 0;
    m_fMoveSpeed = 0.0f;
    m_nSpeedLevel = 0;
    m_nHealthLevel = 0;
    m_fHealth = 0.0f;
    m_fBaseArmor = 0.0f;
    m_fMaxHealth = 0.0f;
    m_nSpecialAmmo = 0;
    m_nAirLevel = 0;
    m_nGroundLevel = 0;
    m_nSpecialLevel = 0;
    m_bInvisible = false;
    m_fMaxRoll = 0.0f;
    m_fTurnRate = 0.0f;
    m_fRoll = 0.0f;
    m_fTargetRoll = 0.0f;
    m_fPitch = 0.0f;
    m_fTargetPitch = 0.0f;
    m_pReticle = NULL;
    m_pShield = NULL;
    m_nHitDamage = 2;
    m_nMaxDamage = 10;
    m_fAirTimer = 0.0f;
    m_fGroundTimer = 0.0f;
    m_fDeathTime = 0.0f;
    m_fReticleScale = 1.0f;
    m_nNumDeaths = 0;
    m_nChi = MGSHIP_MAX_CHI;
    m_nChiTime = 0;
    m_fModelScale = 1.0f;
    m_nLives = 1;
}

// PC 0x00688AB0
void CMGPlayerShip::HandleInputEvent(const CActionTrigger* pTrigger)
{
    float fFrameTime = g_pAppBase->GetFrameTime();
    float fMoveX = pTrigger[MGACTION_MOVE_X].m_fValue;
    float fMoveY = pTrigger[MGACTION_MOVE_Y].m_fValue;
    Vector vPosition = m_pModel->GetPosition();

    vPosition.m_fX += fMoveX * m_fMoveSpeed * fFrameTime;
    vPosition.m_fY += fMoveY * m_fMoveSpeed * fFrameTime;
    m_vLastPosition = m_pModel->GetPosition();
    m_pModel->SetPosition(vPosition);
    m_fTargetRoll = fMoveX * m_fMaxRoll;
}

// PC 0x00688B80
void CMGPlayerShip::Load(CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess = FALSE;
    CResRef cWeaponStyle;

    float fSpeed = (float)pGFF->ReadFieldINT(pStruct, "Speed", bSuccess, 0);

    m_fMoveSpeed = fSpeed * g_fMiniGameShipSpeedIncrement + g_fMiniGameShipSpeedBase;
    m_fBaseArmor = (float)pGFF->ReadFieldINT(pStruct, "BaseArmor", bSuccess, 0);
    m_fMaxHealth = (float)pGFF->ReadFieldINT(pStruct, "MaxArmor", bSuccess, 0);
    m_nMaxDamage = (int)m_fMaxHealth;
    m_nDamage = m_nMaxDamage - (int)m_fBaseArmor;
    m_nHitDamage = pGFF->ReadFieldINT(pStruct, "InflictDamage", bSuccess, 0);

    cWeaponStyle = pGFF->ReadFieldCResRef(pStruct, "WeaponStyle", bSuccess, "");
    m_cWeaponStyle.Load(cWeaponStyle);

    m_cResRef = pGFF->ReadFieldCResRef(pStruct, "Model", bSuccess, "");
    m_pModel = NewCAurObject(m_cResRef.GetResRefStr(), "", NULL, NULL, NULL);

    Vector vMinimum;
    Vector vMaximum;

    m_pModel->GetBoundingBox(vMinimum, vMaximum);
    m_fRadius = magnitude(vMaximum - vMinimum) * 0.5f;
    m_fModelRadius = m_fRadius;

    if (m_pCdTree != NULL)
    {
        delete m_pCdTree;
    }

    if (m_pModel != NULL)
    {
        m_pCdTree = new CCdTree();

        if (m_pCdTree != NULL)
        {
            m_pCdTree->BuildUnknown((Gob*)m_pModel, FALSE);
            m_nState = MGOBJECT_STATE_INACTIVE;
        }
    }
    else
    {
        m_pCdTree = NULL;
    }
}

// PC 0x00688E60
bool CMGPlayerShip::LoadReticle(CResRef cResRef)
{
    if (m_pReticle != NULL)
    {
        delete m_pReticle;
    }

    m_pReticle = NewCAurObject(cResRef.GetResRefStr(), "", NULL, NULL, NULL);

    if (m_pReticle != NULL)
    {
        m_pReticle->SetObjectScale(m_fReticleScale, true);
        m_cReticleResRef = cResRef;
        m_pReticle->AttachToScene(g_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    }
    else
    {
        m_cReticleResRef = "";
    }

    return m_pReticle != NULL;
}

// PC 0x00688F20
void CMGPlayerShip::SetReticleScale(float fScale)
{
    m_fReticleScale = fScale;

    if (m_pReticle != NULL)
    {
        m_pReticle->SetObjectScale(fScale, true);
    }
}

// PC 0x00688F50
void CMGPlayerShip::Scroll(float fDistance)
{
    Vector vPosition = m_pModel->GetPosition();

    vPosition.m_fY += fDistance;

    if (m_nState != MGOBJECT_STATE_SPAWNING)
    {
        m_pModel->SetPosition(vPosition);
    }
}

// PC 0x00689720
void CMGPlayerShip::Update(float fDeltaTime)
{
    m_bOnScreen = g_pMiniGame->FullyInScreen(GetPosition(), m_fRadius);

    if (m_cEngineSound.IsPlaying())
    {
        m_cEngineSound.SetPosition(m_pModel->GetPosition());
    }

    if (m_cThrustSound.IsPlaying())
    {
        m_cThrustSound.SetPosition(m_pModel->GetPosition());
    }

    switch (m_nState)
    {
    case MGOBJECT_STATE_ACTIVE:
    case MGOBJECT_STATE_INVULNERABLE:
    {
        if (g_pMiniGame->m_bExiting)
        {
            m_fTargetRoll = 0.0f;

            Vector vPosition = GetPosition();

            static float g_fZipForward = 1.0f;
            vPosition.m_fY += g_fZipForward;
            SetPosition(vPosition);
            g_fZipForward *= 1.05f;
        }

        if (m_fTargetRoll - MGSHIP_TURN_TOLERANCE > m_fRoll)
        {
            m_fRoll += fDeltaTime * m_fTurnRate;
        }
        else if (m_fTargetRoll + MGSHIP_TURN_TOLERANCE < m_fRoll)
        {
            m_fRoll -= fDeltaTime * m_fTurnRate;
        }

        m_pModel->SetOrientation(YawPitchRoll(0.0f, 0.0f, m_fRoll));

        if (m_pReticle != NULL)
        {
            Vector vReticle = GetReticlePosition();

            m_pReticle->SetPosition(vReticle);
        }

        if (m_nState == MGOBJECT_STATE_INVULNERABLE)
        {
            m_fInvulnerableTime += fDeltaTime;

            if (m_fInvulnerableTime >= MGSHIP_INVULNERABLE_TIME)
            {
                m_pModel->DeleteLocalMaterial();
                m_nState = MGOBJECT_STATE_ACTIVE;
                m_fInvulnerableTime = 0.0f;
                m_nDamage = m_nMaxDamage - (int)m_fBaseArmor;
                ShowReticle();
            }
        }

        if (m_nFlashTime > 0)
        {
            m_nFlashTime--;

            if (m_nFlashTime <= 0)
            {
                m_pModel->DeleteLocalMaterial();
            }
        }

        if (m_bInvisible)
        {
            m_fInvisibleTime += fDeltaTime;
            m_fBlinkTime += fDeltaTime;

            if (m_bBlink)
            {
                m_pModel->SetLocalMaterial("om_MGGhost");
                m_bBlink = false;
            }
            else if (m_fBlinkTime >= m_fBlinkDuration)
            {
                m_fBlinkTime = 0.0f;
                m_fBlinkDuration /= MGSHIP_BLINK_DIVISOR;
                m_pModel->DeleteLocalMaterial();
                m_bBlink = true;
            }

            if (m_fInvisibleTime >= m_fInvisibleDuration)
            {
                m_pModel->DeleteLocalMaterial();
                m_bInvisible = false;
            }
        }
        break;
    }

    case MGOBJECT_STATE_SPAWNING:
        if (m_bOnScreen)
        {
            m_nState = MGOBJECT_STATE_INVULNERABLE;
            m_fInvulnerableTime = 0.0f;
            m_fRadius = m_fModelRadius;
            m_nAirLevel = 0;
            m_nGroundLevel = 0;
            m_nSpecialLevel = 0;
        }
        else
        {
            Vector vPosition = GetPosition();

            vPosition.m_fY += __max(fDeltaTime * MGSHIP_ENTER_SPEED, fDeltaTime * g_pMiniGame->m_fScrollSpeed * 4.0f);
            SetPosition(vPosition);
        }
        break;

    case MGOBJECT_STATE_DYING:
        if (m_fTargetRoll - MGSHIP_TURN_TOLERANCE > m_fRoll)
        {
            m_fRoll += fDeltaTime * m_fTurnRate;
        }
        else if (m_fTargetRoll + MGSHIP_TURN_TOLERANCE < m_fRoll)
        {
            m_fRoll -= fDeltaTime * m_fTurnRate;
        }

        if (m_fTargetPitch - MGSHIP_TURN_TOLERANCE > m_fPitch)
        {
            m_fPitch += fDeltaTime * m_fTurnRate;
        }
        else if (m_fTargetPitch + MGSHIP_TURN_TOLERANCE < m_fPitch)
        {
            m_fPitch -= fDeltaTime * m_fTurnRate;
        }

        m_pModel->SetOrientation(YawPitchRoll(0.0f, m_fPitch, m_fRoll));
        SpiralDown(fDeltaTime);
        break;

    case MGOBJECT_STATE_INACTIVE:
        m_cEngineSound.Stop(TRUE);
        m_cThrustSound.Stop(TRUE);
        ((Camera*)g_pMiniGame->m_pCamera)->SetupRenderTransforms();
        ((Camera*)g_pMiniGame->m_pCamera)->UnSetupRenderTransforms();
        Activate();
        break;
    }

    UpdateArmor();
    m_fAirTimer += fDeltaTime;
    m_fGroundTimer += fDeltaTime;
}

// PC 0x00689C60
bool CMGPlayerShip::TakeDamage(int nDamage)
{
    bool bDestroyed;

    if (IsInvulnerable() || m_nState != MGOBJECT_STATE_ACTIVE)
    {
        return false;
    }

    unsigned int nDifficulty = g_pAppBase->GetGameOptions()->m_nMinigameDifficulty;
    float fModifier = g_pAppBase->GetGameOptions()->m_afMinigameDamageModifier[nDifficulty];

    nDamage = (int)(nDamage * fModifier);
    m_nDamage += nDamage;

    if (m_nDamage >= m_nMaxDamage)
    {
        m_nDamage = m_nMaxDamage;
    }
    if (nDamage > 0)
    {
        int nOldPercent = 100 * (m_nDamage - nDamage) / m_nMaxDamage;
        List<CMGDamageBark>& lstDamageBarks = g_pMiniGame->m_lstDamageBarks;
        int nNewPercent = 100 * m_nDamage / m_nMaxDamage;
        List<CMGDamageBark> lstBarks;
        int nClosest = 1000;
        int nBark;

        for (nBark = 0; nBark < lstDamageBarks.GetSize(); nBark++)
        {
            CMGDamageBark cBark = lstDamageBarks[nBark];

            if (cBark.m_nPercent > nOldPercent && cBark.m_nPercent <= nNewPercent)
            {
                int nDiff = nNewPercent - cBark.m_nPercent;
                if (nDiff < nClosest)
                {
                    nClosest = nDiff;
                }
            }
        }

        for (nBark = 0; nBark < lstDamageBarks.GetSize(); nBark++)
        {
            CMGDamageBark cBark = lstDamageBarks[nBark];

            if (cBark.m_nPercent == nNewPercent - nClosest)
            {
                lstBarks.Add(cBark);
            }
        }

        if (rand() % 100 <= 100 && lstBarks.GetSize() != 0)
        {
            CMGDamageBark cBark = lstBarks[rand() % lstBarks.GetSize()];

            if (cBark.m_nStrRef != 0)
            {
                g_pAppBase->GetGuiManager()->NewPanel(PANEL_AREA_TRANSITION, 0);

                CGuiAreaTransition* pPanel = (CGuiAreaTransition*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_TRANSITION);
                CGuiExtent cExtent = pPanel->m_cExtent;
                CExoLocString lsText;
                CExoString sText;

                lsText.m_dwStringRef = cBark.m_nStrRef;
                lsText.m_sString = "";
                sText = lsText.GetString(0);

                float fTime = sText.GetLength() * 0.075f;

                pPanel->SetAreaTransitionText(lsText);
                pPanel->SetDeleteTimer(fTime);
                pPanel->SetAlpha(0.3f);

                if (m_nDamage >= m_nMaxDamage && m_nState != MGOBJECT_STATE_DYING)
                {
                    g_pMiniGame->SetFadeOutTime(fTime);
                }

                int nBorder = pPanel->m_lblAreaTrans.m_cBorder.m_cParams.GetBorderDim() + MGSHIP_TEXT_BORDER;

                cExtent.m_nHeight = pPanel->m_lblAreaTrans.m_cText.GetIdealHeight(-1) + 2 * nBorder;
                pPanel->SetExtent(cExtent);

                CGuiExtent cLabelExtent(nBorder, nBorder, cExtent.m_nWidth - nBorder, cExtent.m_nHeight - nBorder);

                pPanel->m_lblAreaTrans.SetExtent(cLabelExtent);

                STR_RES strRes;

                g_pAppBase->GetTlkTable()->Fetch(cBark.m_nStrRef, strRes, 0, FALSE, FALSE);
                g_pMiniGame->PlayVO(CExoString(strRes.m_nSound));
            }
        }
    }

    if (m_nDamage >= m_nMaxDamage && m_nState != MGOBJECT_STATE_DYING)
    {
        m_nState = MGOBJECT_STATE_DYING;
        m_fTargetRoll = 0.0f;
        m_fTargetPitch = 180.0f;
        m_pModel->DeleteLocalMaterial();
        m_fDeathTime = 0.0f;

        if (m_pReticle != NULL)
        {
            m_pReticle->AttachToScene(NULL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
        }

        m_nNumDeaths++;
        m_nDamage = m_nMaxDamage;
        g_pMiniGame->SetFreezeDuration(0.0f);
        bDestroyed = true;
    }
    else
    {
        if (m_nDamage < 0)
        {
            m_nDamage = 0;
        }

        if (nDamage > 0)
        {
            m_nFlashTime = 2;
            m_pModel->SetLocalMaterial("om_MGFlash");
        }

        PlayDamageAnimation();

        if (nDamage > 0)
        {
            if (nDamage < 200)
            {
                g_pAppBase->m_cXbInput.SetRumble(RUMBLE_RIGHT_MOTOR, 0.7f, 200, m_nGamepad);
            }
            else
            {
                g_pAppBase->m_cXbInput.SetRumble(RUMBLE_RIGHT_MOTOR, 0.5f, 200, m_nGamepad);
                g_pAppBase->m_cXbInput.SetRumble(RUMBLE_LEFT_MOTOR, 0.5f, 200, m_nGamepad);
            }
        }

        bDestroyed = false;
    }

    UpdateArmor();

    return bDestroyed;
}

void CMGPlayerShip::HideReticle()
{
    if (m_pReticle != NULL)
    {
        m_pReticle->AttachToScene(NULL, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    }
}

// PC 0x00688FB0
void CMGPlayerShip::PlayDamageAnimation()
{
    char sAnimation[] = "damage0 ";
    int nPercent = (int)((float)m_nDamage / m_nMaxDamage * 100.0f);
    int nLevel = nPercent / 25;

    if (nLevel != m_nDamageLevel)
    {
        if (nLevel == 0)
        {
            strcpy(sAnimation, "pause");
        }
        else
        {
            sAnimation[7] = '0' + nLevel;
        }

        m_pModel->PlayAnimation(NULL, 1.0f, 0, 0.0f, -1.0f, NULL);
        m_pModel->PlayAnimation(sAnimation, 1.0f, 0, 0.0f, -1.0f, NULL);
        m_nDamageLevel = nLevel;
    }
}

void CMGPlayerShip::UpdateArmor()
{
    m_fHealth = (float)m_nMaxDamage - (float)m_nDamage;
    m_fMaxHealth = (float)m_nMaxDamage;
    UpdateStats();
}

// PC 0x006890A0
void CMGPlayerShip::SpiralDown(float fDeltaTime)
{
    Vector vPosition = GetPosition();

    m_fDeathTime += fDeltaTime;

    if (m_fPitch < 90.0f)
    {
        vPosition.m_fY += (1.0f - m_fPitch / 90.0f) * m_fMoveSpeed * fDeltaTime * MGSHIP_FALL_SPEED_FACTOR;

        if (m_fPitch >= 80.0f)
        {
            m_fTargetRoll = 180.0f;
        }
    }
    else
    {
        float fFactor = (m_fPitch - 90.0f) / 90.0f;

        vPosition.m_fY -= fFactor * m_fMoveSpeed * fDeltaTime * MGSHIP_FALL_SPEED_FACTOR;

        if (fabs(m_fPitch - m_fTargetPitch) < 0.1f)
        {
            m_cThrustSound.Stop(TRUE);
            m_cEngineSound.Stop(TRUE);
        }
    }

    vPosition.m_fZ = m_fDeathTime * m_fDeathTime * 9.0f + g_pMiniGame->m_fPlaneHeight;
    m_pModel->SetPosition(vPosition);
}

// PC 0x006891D0
void CMGPlayerShip::Activate()
{
    Vector vPosition;

    vPosition = CMGTimeLine::GeneratePosition(MGPOSITION_BOTTOM_CENTER, m_fRadius);

    m_cThrustSound.Stop(TRUE);
    m_cEngineSound.Stop(TRUE);
    g_pExoSound->Play3DCue(&m_cEngineSound, m_sEngineSound, m_pModel->GetPosition(), SOUND_CUE_DEFAULT_FLAGS);
    m_nState = MGOBJECT_STATE_SPAWNING;
    m_fRoll = 0.0f;
    m_fPitch = 0.0f;
    m_fTargetRoll = 0.0f;
    m_pModel->SetPosition(vPosition);
    m_pModel->AttachToScene(g_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    m_pModel->SetObjectScale(m_fModelScale, true);

    CPanelMGInGameStats* pPanel = (CPanelMGInGameStats*)g_pAppBase->GetGuiManager()->m_pMGInGameStats;

    m_pModel->PlayAnimation("pause", 1.0f, 0, 0.0f, -1.0f, NULL);
    PlayDamageAnimation();
    m_nLives--;
    pPanel->SetLives(m_nLives);
}

// PC 0x00689310
void CMGPlayerShip::UpdateStats()
{
    CPanelMGInGameStats* pPanel = (CPanelMGInGameStats*)g_pAppBase->GetGuiManager()->m_pMGInGameStats;

    if (pPanel != NULL)
    {
        pPanel->UpdateStats((int)(m_nChi * 0.1f), (int)m_fHealth / 100);
    }
}

// PC 0x006895F0
void CMGPlayerShip::PowerUp(unsigned int nType)
{
    if (nType == MGPOWERUP_HEALTH)
    {
        PlayDamageAnimation();
        m_nDamage += m_nMaxDamage / -4;

        if (m_nDamage < 0)
        {
            m_nDamage = 0;
        }
    }
    else if (nType == MGPOWERUP_WEAPON)
    {
        m_nAirLevel++;

        if (m_nAirLevel >= m_cWeaponStyle.m_nNumLevels)
        {
            m_nAirLevel--;
        }
    }
    else if (nType == MGPOWERUP_BOMB)
    {
        m_nGroundLevel++;

        if (m_nGroundLevel >= m_cWeaponStyle.m_nNumLevels)
        {
            m_nGroundLevel--;
        }
    }
    else if (nType == MGPOWERUP_LIFE)
    {
        m_nLives++;
    }

    g_pExoSound->Play3DOneShotCue("mg_pickup1", m_pModel->GetPosition(), SOUND_CUE_DEFAULT_FLAGS);
    UpdateArmor();
}

// PC 0x006893A0
void CMGPlayerShip::ShowReticle()
{
    if (m_pReticle != NULL)
    {
        m_pReticle->AttachToScene(g_pScene, CAurBehaviorAttach::PROPAGATE_ANIMATION_SPEED | CAurBehaviorAttach::PROPAGATE_MOD_ALPHA);
    }
}

// PC 0x006893D0
void CMGPlayerShip::AddScorePoints(int nPoints)
{
    m_nNumKills++;
    m_nScorePoints += nPoints;

    if (m_nChi < MGSHIP_MAX_CHI)
    {
        m_nChi += nPoints;
    }
}

void CMGPlayerShip::SwitchElement(int nDirection)
{
    int nElement = m_eElement + nDirection;

    if (nElement == MG_ELEMENT_SPIRIT + 1)
    {
        nElement = MG_ELEMENT_BODY;
    }
    else if (nElement == MG_ELEMENT_NONE)
    {
        nElement = MG_ELEMENT_SPIRIT;
    }

    m_eElement = (CMGElement)nElement;
}

// PC 0x00689400
void CMGPlayerShip::SwitchSpecial(int nDirection)
{
    if (m_nNumSpecials > 0)
    {
        int nSpecial = m_nSpecial - nDirection;

        if (nSpecial == m_nNumSpecials)
        {
            nSpecial = 0;
        }
        else if (nSpecial == -1)
        {
            nSpecial = m_nNumSpecials - 1;
        }

        m_nSpecial = nSpecial;
    }
}

// PC 0x00689440
void CMGPlayerShip::SetSpecials(int* pnSpecials)
{
    m_nNumSpecials = 0;

    for (int nSpecial = 0; nSpecial < MG_NUM_SPECIALS; nSpecial++)
    {
        m_anSpecials[nSpecial] = pnSpecials[nSpecial];

        if (m_anSpecials[nSpecial] != MGWEAPON_NONE)
        {
            m_nNumSpecials++;
        }
    }

    m_nSpecial = m_nNumSpecials > 0 ? 0 : -1;
}

// PC 0x006894B0
void CMGPlayerShip::SetInvisibility(float fDuration)
{
    m_bInvisible = true;
    m_fInvisibleDuration = fDuration;
    m_fInvisibleTime = 0.0f;
    m_fBlinkDuration = fDuration / MGSHIP_BLINK_DIVISOR;
    m_fBlinkTime = 0.0f;
    m_bBlink = false;
    m_pModel->SetLocalMaterial("om_MGGhost");
}

// PC 0x00689500
void CMGPlayerShip::SetModelScale(float fScale)
{
    m_fModelScale = fScale;
    m_fRadius *= fScale;
    m_fModelRadius = m_fRadius;
}
