///////////////////////////////////////////////////////////////////////////////
//  cpanelmodelview.cpp
//  The model view: a model in a room of its own, shown by the character
//  panels.
///////////////////////////////////////////////////////////////////////////////

#include "exobase.h"
#include "exo2da.h"
#include "cguimanager.h"
#include "cpanelmodelview.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cplayercreature.h"
#include "crules.h"
#include "croom.h"
#include "cameraparameters.h"
#include "beziertrack.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurcamera.h"
#include "../Aurora/aurbehavior.h"

// The room a model view shows when the player's alignment does not choose one
#define MODELVIEW_DEFAULT_ROOM          "AEG0"

// The model a model view shows before it is given one
#define MODELVIEW_DEFAULT_MODEL         "p_blossom_"

// The column of the model offsets table that holds the model names
#define MODELOFFSETS_COLUMN_MODEL       1

// The columns of the players table
#define PLAYERS_COLUMN_APPEARANCE       1
#define PLAYERS_COLUMN_FEMALE           12

// The column of the appearance table that holds the model name
#define APPEARANCE_COLUMN_MODEL         1

// The alignments at which the idle animations of the player change
#define MODELVIEW_ALIGNMENT_CLOSED_FIST 85
#define MODELVIEW_ALIGNMENT_OPEN_PALM   170

// The flags of the animations a model view plays
#define MODELVIEW_ANIM_CLEAR            0x1000
#define MODELVIEW_ANIM_STOP             0x80
#define MODELVIEW_ANIM_IDLE             0x61
#define MODELVIEW_ANIM_GESTURE          0x21

// How far along the camera track of the room the model is seen from
float g_fModelViewTrackPosition = 0.75f;

// PC 0x0056E330
CPanelModelView::CPanelModelView(CManagerWarriors* pManager)
    : CGuiPanel(pManager),
      m_pModel(NULL),
      m_bNoIdle(FALSE),
      m_nModelType(0),
      m_bAlignmentRoom(FALSE),
      m_bModelChanged(FALSE),
      m_fDelay(0.5f)
{
    m_pModelData = new CModelViewData;

    StartLoadFromLayout("lti_modelview");

    InitControl(m_cSceneView, "Label3D", TRUE);
    m_cSceneView.SetEnabledFlag(FALSE);
    InitControl(m_lblBorder, "LabelBorder", TRUE);
    InitControl(m_lblLevelUp, "lLevelUp", TRUE);
    InitControl(m_lblAlignment, "lAlignment", TRUE);
    InitControl(m_slAlignment, "slAlignment", TRUE);
    m_slAlignment.m_bIgnoreMouse = TRUE;
    m_slAlignment.m_bMouseClicks = FALSE;
    m_slAlignment.m_bHilightOnOver = FALSE;
    m_slAlignment.m_bSelectable = FALSE;
    InitControl(m_lblDisable, "lDisable", TRUE);
    m_lblDisable.SetEnabledFlag(FALSE);
    InitControl(m_lblDisableText, "disabletext", TRUE);
    m_lblDisableText.SetEnabledFlag(FALSE);
    InitControl(m_lblDelayCover, "lDelayCover", TRUE);

    m_lblLevelUp.SetEnabledFlag(FALSE);
    m_lblAlignment.SetEnabledFlag(FALSE);
    m_slAlignment.SetEnabledFlag(FALSE);

    StopLoadFromLayout();

    m_pRoom = NULL;
    g_pAppBase->GetGuiManager()->SaveGameScene();
}

// PC 0x0056E6A0
CPanelModelView::~CPanelModelView()
{
    g_pAppBase->GetGuiManager()->RestoreGameScene();

    if (m_pModelData != NULL)
    {
        delete m_pModelData;
    }
    m_pModelData = NULL;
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
// PC 0x0056DD60
void CPanelModelView::Draw(float fElapsed)
{
    if (m_fDelay > 0.0f)
    {
        m_fDelay -= fElapsed;
        if (m_fDelay < 0.0f)
        {
            m_fDelay = 0.0f;
        }
    }

    if (m_fDelay <= 0.0f)
    {
        m_cSceneView.SetEnabledFlag(TRUE);

        if (m_cSceneView.m_pScene->m_pRooms == NULL)
        {
            LoadRoom();
            SetOffsetOfModel();
            m_lblDelayCover.m_cEventScheduler.AddEventFade(1.0f, 1.0f, 1.0f, 0.0f, 0.0f, GUI_EVENT_TYPE_APPEND);
            m_lblDelayCover.m_cEventScheduler.AddEventFade(1.0f, 0.0f, 0.05f, 0.5f, 0.0f, GUI_EVENT_TYPE_APPEND);
        }

        if (m_bModelChanged)
        {
            if (m_pModelData == NULL)
            {
                SetupModelInRoom(MODELVIEW_DEFAULT_MODEL);
            }
            else
            {
                SetupModelInRoom(m_pModelData->m_sModel);
            }
            RepositionCamera();

            if (m_nModelType == 0 && m_pModel != NULL)
            {
                m_pModel->LoadAddInAnimations("start_", 0);
            }
            m_bModelChanged = FALSE;
        }
    }

    if (m_pModel != NULL && m_pModel->GetNumberAnimations() <= 1)
    {
        float fStart = (m_pModel->GetNumberAnimations() != 0) ? -1.0f : 0.0f;

        if (m_nModelType == 0)
        {
            if (!m_bNoIdle)
            {
                char* sIdle = m_pModelData->m_bFemale ? "pausef" : "pausem";
                m_pModel->PlayAnimation(sIdle, 1.0f, MODELVIEW_ANIM_IDLE, 0.0f, fStart, NULL);
            }
        }
        else if (m_nModelType == 1)
        {
            CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
            EXOASSERT(pPlayer != NULL);
            int nAlignment = pPlayer->m_nAlignment;

            CExoString sIdle;
            if (nAlignment < MODELVIEW_ALIGNMENT_CLOSED_FIST)
            {
                sIdle = "pausee";
            }
            else if (nAlignment > MODELVIEW_ALIGNMENT_OPEN_PALM)
            {
                sIdle = "pauseg";
            }
            else
            {
                sIdle = "pause";
            }
            m_pModel->PlayAnimation(sIdle.CStr(), 1.0f, 0, 0.0f, fStart, NULL);
        }
    }

    CGuiPanel::Draw(fElapsed);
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
// PC 0x0056D730
void CPanelModelView::LoadRoom()
{
    CExoString sRoom(MODELVIEW_DEFAULT_ROOM);
    CPlayerCreature* pPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature();
    if (m_bAlignmentRoom && pPlayer != NULL)
    {
        int nAlignment = pPlayer->m_nAlignment;
        pPlayer->GetAlignmentGuiRoom(nAlignment).CopyToString(sRoom);
    }
    m_cSceneView.m_pScene->LoadLayout(sRoom);
    m_sRoom = sRoom;
}
//
// PC 0x0056D7E0
void CPanelModelView::SetupModelInRoom(CExoString sModel)
{
    CGuiScene* pScene = m_cSceneView.m_pScene;

    m_pRoom = pScene->ActivateCameraParms();
    EXOWARNING(m_pRoom != NULL, "No room with valid camera params (Bad Art)");

    CAurCamera* pCamera = pScene->m_pCamera;
    Vector vCamera(0.0f, 0.0f, 0.0f);
    if (m_pRoom != NULL && m_pRoom->m_pCameraParameters != NULL)
    {
        CBezierTrack* pTrack = m_pRoom->m_pCameraParameters->m_pBezierTrack;
        pTrack->BezierGetPointOnCurve(0, g_fModelViewTrackPosition, &vCamera);
    }
    else
    {
        vCamera = pCamera->GetPosition();
    }

    pScene->RemoveModel(0, TRUE);
    m_pModel = pScene->AddModel(sModel, -1);

    Vector vPosition(0.0f, 0.0f, 0.0f);
    if (m_pRoom != NULL)
    {
        vPosition = pScene->GetModelAttachPoint(m_pRoom);
    }
    m_pModel->SetPositionFar(vPosition);
}

// PC 0x0056D950
void CPanelModelView::SetAnimation(eCustomModelAnimation nAnimation)
{
    if (m_pModel != NULL)
    {
        m_pModel->PlayAnimation(NULL, 1.0f, MODELVIEW_ANIM_CLEAR, 0.0f, -1.0f, NULL);
        m_pModel->PlayAnimation("pausef", 1.0f, MODELVIEW_ANIM_STOP, 0.0f, -1.0f, NULL);
        m_pModel->PlayAnimation("pausem", 1.0f, MODELVIEW_ANIM_STOP, 0.0f, -1.0f, NULL);

        if (m_pModel->GetNumberAnimations() == 0)
        {
            CExoString sAnimation;
            switch (nAnimation)
            {
            case CUSTOM_MODEL_ANIMATION_BODY:
                sAnimation = "bodyup";
                break;
            case CUSTOM_MODEL_ANIMATION_MIND:
                sAnimation = "mindup";
                break;
            case CUSTOM_MODEL_ANIMATION_SPIRIT:
                sAnimation = "spiritup";
                break;
            case CUSTOM_MODEL_ANIMATION_GREET:
                sAnimation = "greet";
                break;
            }

            if (sAnimation.GetLength() != 0)
            {
                m_pModel->PlayAnimation(sAnimation.CStr(), 1.0f, MODELVIEW_ANIM_GESTURE, 0.0f, -1.0f, NULL);
            }
        }
    }
}

// PC 0x0056DAB0
void CPanelModelView::SetBorder(CExoString sBorder)
{
    m_lblBorder.m_cBorder.m_cParams.SetFillImage(sBorder);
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
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x0056DB20
void CPanelModelView::SetOffsetOfModel()
{
    int nRow = 0;
    if (m_pModelData != NULL && m_cSceneView.m_pScene->m_pRooms != NULL)
    {
        m_pModelData->m_fOffset = 0.0f;
        CExoString sModel = m_pModelData->m_sModel;
        if (sModel.GetLength() <= 0)
        {
            m_pModelData = NULL;
            return;
        }
        else
        {
            C2DA* pOffsets = g_pRules->m_p2DArrays->Get2DA(TWODA_MODELOFFSETS);
            EXOASSERT(pOffsets != NULL);

            CExoString sRowModel;
            int nRows = pOffsets->GetNumRows();
            for (nRow = 0; nRow < nRows; nRow++)
            {
                pOffsets->GetCExoStringEntry(nRow, MODELOFFSETS_COLUMN_MODEL, &sRowModel);
                if (sModel.CompareNoCase(sRowModel))
                {
                    float fOffset = 0.0f;
                    pOffsets->GetFLOATEntry(nRow, m_sRoom, &fOffset);
                    m_pModelData->m_fOffset = fOffset;
                    break;
                }
            }
        }
    }
}

// PC 0x0056DC90
void CPanelModelView::RepositionCamera()
{
    if (m_pRoom != NULL)
    {
        m_cSceneView.m_pScene->ActivateCameraParms(m_pRoom);
    }

    Vector vPosition = m_cSceneView.m_pScene->m_pCamera->GetPosition();
    if (m_pModelData != NULL)
    {
        vPosition.m_fZ += m_pModelData->m_fOffset;
        ((CAurBehaviorCameraFollow*)m_cSceneView.m_pScene->m_pCamera->GetBehavior(-1))->m_fMinDistance = m_pModelData->m_fOffset;
    }
    m_cSceneView.m_pScene->m_pCamera->SetPosition(vPosition);
}

// PC 0x0056DD30
void CPanelModelView::ShowDisable(int bShow)
{
    m_lblDisable.m_bEnabled = bShow;
    m_lblDisableText.m_bEnabled = bShow;
}

// PC 0x0056DFF0
void CPanelModelView::SetModel(CExoString sModel)
{
    m_nModelType = 1;
    m_pModelData->m_sModel = sModel;
    SetOffsetOfModel();
    m_bModelChanged = TRUE;
}

// PC 0x0056E070
void CPanelModelView::GetModelData(int nModel)
{
    if (m_pModelData != NULL)
    {
        delete m_pModelData;
    }
    m_pModelData = new CModelViewData;

    if (nModel < 0)
    {
        return;
    }

    C2DA* pPlayers;
    if (Kiosk)
    {
        pPlayers = new C2DA("jdk_players", FALSE);
    }
    else
    {
        pPlayers = new C2DA("players", FALSE);
    }

    if (!pPlayers->Load2DArray())
    {
        delete pPlayers;
        return;
    }
    if (nModel >= pPlayers->GetNumRows())
    {
        delete pPlayers;
        return;
    }

    CExoString sModel;
    int nValue;
    int nAppearance = pPlayers->GetINTEntry(nModel, PLAYERS_COLUMN_APPEARANCE, &nValue) ? nValue : 0;
    g_pRules->m_p2DArrays->GetAppearanceTable()->GetCExoStringEntry(nAppearance, APPEARANCE_COLUMN_MODEL, &sModel);
    m_pModelData->m_nRow = nModel;
    m_pModelData->m_bFemale = pPlayers->GetINTEntry(nModel, PLAYERS_COLUMN_FEMALE, &nValue) ? nValue : 0;
    m_pModelData->m_sModel = sModel;
    m_pModelData->m_bValid = TRUE;
    SetOffsetOfModel();
    delete pPlayers;
}

// PC 0x0056E280
int CPanelModelView::FindParent(CGuiPanel* pPanel)
{
    int nNumParents = m_lParents.num;
    int nIndex = -1;
    for (int nParent = 0; nParent < nNumParents; nParent++)
    {
        if (m_lParents[nParent] == pPanel)
        {
            nIndex = nParent;
            break;
        }
    }
    return nIndex;
}

// PC 0x0056E2F0
CGuiPanel* CPanelModelView::GetCurrentParent()
{
    CGuiPanel* pParent = NULL;
    int nParent = m_lParents.num - 1;
    if (nParent >= 0)
    {
        pParent = m_lParents[nParent];
    }
    return pParent;
}

// PC 0x0056E7E0
void CPanelModelView::SetModel(int nModel)
{
    m_nModelType = 0;
    GetModelData(nModel);
    SetOffsetOfModel();
    if (m_pModelData->m_bValid)
    {
        m_bModelChanged = TRUE;
    }
}

// PC 0x0056E820
void CPanelModelView::AddParentPanel(CGuiPanel* pPanel)
{
    if (pPanel != NULL)
    {
        if (FindParent(pPanel) < 0)
        {
            m_lParents.Add(pPanel);
        }
        pPanel->SetExtent(pPanel->m_cExtent);
    }
}

// PC 0x0056E860
void CPanelModelView::RemoveParentPanel(CGuiPanel* pPanel)
{
    int nParent = FindParent(pPanel);
    if (nParent >= 0)
    {
        m_lParents.DelIndex(nParent);
        CGuiPanel* pParent = GetCurrentParent();
        if (pParent != NULL)
        {
            pParent->SetExtent(pParent->m_cExtent);
        }
    }
}

// PC 0x0056D6A0
void CPanelModelView::SetExtent(const CGuiExtent& cExtent)
{
    CGuiPanel::SetExtent(cExtent);

    CGuiExtent cLocal = cExtent;
    cLocal.m_nLeft = 0;
    cLocal.m_nTop = 0;
    m_cSceneView.SetExtent(cLocal);
    m_lblBorder.SetExtent(cLocal);
    m_lblDisable.SetExtent(cLocal);
    m_lblDelayCover.SetExtent(cLocal);
}
