///////////////////////////////////////////////////////////////////////////////
//  cfloatylabel.cpp
//
//  A floating text or image over an object.
///////////////////////////////////////////////////////////////////////////////

#include <windows.h>
#include "exobase.h"
#include "../Aurora/aurmodel.h"
#include "../Aurora/aurscene.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurrenderdx.h"
#include "cfloatyobjects.h"
#include "cfloatyconfig.h"
#include "cguimanager.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "ccreature.h"
#include "cplayercreature.h"
#include "artplaceable.h"
#include "artplaceablemesh.h"
#include "canimbase.h"
#include "worldtimer.h"
#define FLOATY_MICROSECONDS_PER_SECOND  1000000.0f
#define FLOATY_NO_END_TIME              0xFFFFFFFFFFFFFFFF

// The part of its time a text stays opaque, the rest it fades out.
#define FLOATY_FADE_DELAY       0.25f
#define FLOATY_FADE_DURATION    0.75f
#define FLOATY_FADE_STEP        0.05f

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

// PC 0x00518E80
CFloatyLabel::CFloatyLabel(CFloatyText& cConfig)
    : CFloatyObject(cConfig.m_pObject), m_fHeight(0.0f), m_fClimbSpeed(0.0f), m_fFanX(0.0f)
{
    m_pLabelAndIcon = NULL;
    m_pOneLabel = NULL;
    if (cConfig.GetImage().GetLength() > 0)
    {
        m_pLabelAndIcon = new CPanelLabelAndIcon(g_pAppBase->GetGuiManager());
        g_pAppBase->GetGuiManager()->AddPanel(m_pLabelAndIcon, 0, TRUE);
    }
    else
    {
        m_pOneLabel = new CPanelOneLabel(g_pAppBase->GetGuiManager());
        g_pAppBase->GetGuiManager()->AddPanel(m_pOneLabel, 0, TRUE);
    }
    Config(cConfig);
}

// PC 0x00518FC0
CFloatyLabel::CFloatyLabel(CFloatyImage& cConfig)
    : CFloatyObject(cConfig.m_pObject), m_fHeight(0.0f), m_fClimbSpeed(0.0f), m_fFanX(0.0f)
{
    m_pLabelAndIcon = NULL;
    m_pOneLabel = new CPanelOneLabel(g_pAppBase->GetGuiManager());
    g_pAppBase->GetGuiManager()->AddPanel(m_pOneLabel, 0, TRUE);
    Config(cConfig);
}

// PC 0x00518990
CFloatyLabel::~CFloatyLabel()
{
    if (m_pLabelAndIcon)
    {
        g_pAppBase->GetGuiManager()->RemovePanel(m_pLabelAndIcon);
        delete m_pLabelAndIcon;
        m_pLabelAndIcon = NULL;
    }
    if (m_pOneLabel)
    {
        g_pAppBase->GetGuiManager()->RemovePanel(m_pOneLabel);
        delete m_pOneLabel;
        m_pOneLabel = NULL;
    }
}

// PC 0x00518B20
void CFloatyLabel::Config(CFloatyText& cConfig)
{
    SetText(cConfig.GetText(), cConfig.m_vColor);

    unsigned __int64 nEndTime;
    unsigned __int64 nDuration;
    if (cConfig.GetDuration() < 0.0f)
    {
        nEndTime = FLOATY_NO_END_TIME;
        nDuration = FLOATY_NO_END_TIME;
    }
    else
    {
        nEndTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
        nDuration = (unsigned __int64)(cConfig.GetDuration() * FLOATY_MICROSECONDS_PER_SECOND);
        nEndTime += nDuration;
    }
    m_nEndTime = nEndTime;
    float fClimb = cConfig.m_fEndHeight;
    m_fHeight = fClimb;
    if (fClimb == cConfig.GetStartHeight())
    {
        m_fClimbSpeed = 0.0f;
    }
    else
    {
        fClimb -= cConfig.GetStartHeight();
        m_fClimbSpeed = fClimb / (float)nDuration;
    }
    m_fFanX = cConfig.m_fFanX;
    if (cConfig.m_nReserved20)
    {
        if (m_pOneLabel)
        {
            m_pOneLabel->m_cEventScheduler.AddEventFade(1.0f, 0.0f, FLOATY_FADE_STEP, cConfig.GetDuration() * FLOATY_FADE_DURATION,
                                                        cConfig.GetDuration() * FLOATY_FADE_DELAY, GUI_EVENT_TYPE_REPLACE);
        }
        if (m_pLabelAndIcon)
        {
            m_pLabelAndIcon->m_cEventScheduler.AddEventFade(1.0f, 0.0f, FLOATY_FADE_STEP, cConfig.GetDuration() * FLOATY_FADE_DURATION,
                                                            cConfig.GetDuration() * FLOATY_FADE_DELAY, GUI_EVENT_TYPE_REPLACE);
        }
    }
    if (m_pLabelAndIcon)
    {
        m_pLabelAndIcon->SetIcon(cConfig.GetImage());
    }
    SetHook(cConfig.GetHook());
}

// PC 0x00518D40
void CFloatyLabel::Config(CFloatyImage& cConfig)
{
    SetImage(cConfig.m_cImage, cConfig.m_nWidth, cConfig.m_nHeight);

    unsigned __int64 nEndTime;
    unsigned __int64 nDuration;
    if (cConfig.GetDuration() < 0.0f)
    {
        nEndTime = FLOATY_NO_END_TIME;
        nDuration = FLOATY_NO_END_TIME;
    }
    else
    {
        nEndTime = g_pAppBase->GetWorldTimer()->GetSnapshotTime();
        nDuration = (unsigned __int64)(cConfig.GetDuration() * FLOATY_MICROSECONDS_PER_SECOND);
        nEndTime += nDuration;
    }
    m_nEndTime = nEndTime;
    float fClimb = cConfig.m_fEndHeight;
    m_fHeight = fClimb;
    if (fClimb == cConfig.GetStartHeight())
    {
        m_fClimbSpeed = 0.0f;
    }
    else
    {
        fClimb -= cConfig.GetStartHeight();
        m_fClimbSpeed = fClimb / (float)nDuration;
    }
    SetHook(cConfig.GetHook());
}

// PC 0x00518A40
void CFloatyLabel::SetText(const CExoString& sText, Vector vColor)
{
    if (m_pOneLabel)
    {
        m_pOneLabel->SetText(sText, vColor, TRUE, 1);
    }
    if (m_pLabelAndIcon)
    {
        m_pLabelAndIcon->SetText(sText, vColor, TRUE, 1);
    }
}

// No code of its own in the executable: every call is expanded
void CFloatyLabel::SetImage(CResRef cImage, int nWidth, int nHeight)
{
    if (m_pOneLabel)
    {
        m_pOneLabel->SetImage(cImage, nWidth, nHeight);
    }
}

// PC 0x00519090
void CFloatyLabel::Update(unsigned __int64 nTime)
{
    if (nTime > GetEndTime())
    {
        m_nEndTime = 0;
        return;
    }

    Vector vPosition;
    if (m_pObject->AsCArtPlaceable())
    {
        EXOASSERTMSG(m_pObject->AsCArtPlaceable()->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY), "CFloatyLabel::Update(): The placeable this floaty is attached to has a NULL model. See Ernesto.");
        CWalkToPoint* pWalkToPoint = m_pObject->AsCArtPlaceable()->m_pWalkToPoint;
        if (g_pAppBase->GetCampaign()->GetPlayerCreature() &&
            g_pAppBase->GetCampaign()->GetPlayerCreature()->GetIsInUseRange(GetGameObject()->GetId().GetId(), 0.0f, FALSE, FALSE))
        {
            m_pObject->AsCArtPlaceable()->LabelCanActivate(TRUE);
        }
        else
        {
            m_pObject->AsCArtPlaceable()->LabelCanActivate(FALSE);
        }
        if (pWalkToPoint)
        {
            Quaternion qOrientation = m_pObject->AsCArtPlaceable()->m_cAnimBase.GetModel(ANIMBASE_MODEL_BODY)->GetOrientation();
            vPosition = pWalkToPoint->GetWorldPosition(m_pObject->GetPosition(), qOrientation);
            Vector vDirection = m_pObject->GetCGameObject_Positional()->GetPosition() - vPosition;
            vDirection.m_fZ = 0.0f;
            vDirection.Normalize();
            vPosition = vPosition + vDirection * 0.5f;
        }
        else
        {
            vPosition = m_pObject->GetCGameObject_Positional()->GetPosition();
        }
    }
    else if (m_pObject->AsCCreature())
    {
        if (m_pObject->GetAnimBase())
        {
            m_pObject->GetAnimBase()->GetModel(ANIMBASE_MODEL_BODY)->GetPartPosition(GetHook().CStr(), &vPosition, NULL);
        }
        else
        {
            SetVisible(FALSE);
        }
    }
    else
    {
        vPosition = m_pObject->GetCGameObject_Positional()->GetPosition();
    }
    MoveZ(&vPosition, nTime);

    Vector vScreen;
    CGuiExtent cExtent = m_pOneLabel ? m_pOneLabel->m_cExtent : m_pLabelAndIcon->m_cExtent;
    Vector vLookDir = g_pAppBase->GetCampaign()->GetCamera()->GetLookDir();
    if ((vPosition - g_pAppBase->GetCampaign()->GetCamera()->GetPosition()) * vLookDir >= 0.0f)
    {
        CAurScene* pScene = NULL;
        if (m_pObject)
        {
            CAnimBase* pAnimBase = m_pObject->GetAnimBase();
            if (pAnimBase)
            {
                CAurObject* pModel = pAnimBase->GetModel(ANIMBASE_MODEL_BODY);
                if (pModel)
                {
                    pScene = pModel->GetScene();
                }
            }
        }
        BOOL bInView = TRUE;
        if (pScene)
        {
            CHitInfo cHitInfo(CHitInfo::HIT_STATIC, 0);
            cHitInfo.m_bIgnoreCharacters = TRUE;
            if (pScene->HitCheck(g_pAppBase->GetCampaign()->GetCamera()->GetPosition(), vPosition, NULL, &cHitInfo))
            {
                vScreen.m_fX = (float)(2 * g_nScreenWidth);
                bInView = FALSE;
            }
        }
        if (bInView)
        {
            vScreen = g_pAppBase->GetCampaign()->GetCamera()->MapToScreen(vPosition, true);
            vScreen.m_fX *= GUI_SCREEN_WIDTH;
            vScreen.m_fY *= GUI_SCREEN_HEIGHT;
            vScreen.m_fX += (int)m_fFanX;
        }
    }
    else
    {
        vScreen.m_fX = (float)(2 * g_nScreenWidth);
    }

    if (m_pOneLabel)
    {
        m_pOneLabel->Move((int)(vScreen.m_fX - cExtent.m_nWidth / 2), (int)(vScreen.m_fY - cExtent.m_nHeight / 2), -1, -1);
    }
    if (m_pLabelAndIcon)
    {
        m_pLabelAndIcon->Move((int)(vScreen.m_fX - cExtent.m_nWidth / 2), (int)(vScreen.m_fY - cExtent.m_nHeight / 2), -1, -1);
    }
}

void CFloatyLabel::MoveZ(Vector* pvPosition, unsigned __int64 nTime)
{
    pvPosition->m_fZ += m_fHeight - (GetEndTime() - nTime) * m_fClimbSpeed;
}

// PC 0x00518AA0
void CFloatyLabel::SetVisible(BOOL bVisible)
{
    if (m_pOneLabel)
    {
        m_pOneLabel->SetVisible(bVisible);
    }
    if (m_pLabelAndIcon)
    {
        m_pLabelAndIcon->SetVisible(bVisible);
    }
}

// PC 0x00518AD0
CGuiExtent& CFloatyLabel::GetExtent()
{
    if (m_pOneLabel)
    {
        return m_pOneLabel->m_cExtent;
    }
    return m_pLabelAndIcon->m_cExtent;
}

// PC 0x00518AE0
void CFloatyLabel::SetExtent(CGuiExtent& cExtent)
{
    if (m_pOneLabel)
    {
        m_pOneLabel->SetExtent(cExtent);
    }
    else
    {
        m_pLabelAndIcon->SetExtent(cExtent);
    }
}
