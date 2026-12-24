#include <stdlib.h>
#include "aurcamera.h"

#include "exobase.h"
#include "exoresman.h"
#include "twodimarray.h"
#include "swguiquickpanel.h"

#include "nwccreature.h"
#include "swguicustompanel.h"
#include "aurscene.h"
#include "nwccreaturestats.h"
#include "nwscript.h"

#ifndef _XBOX
void CSWGuiPortraitCharGen::OnLeftArrowPressed(CSWGuiControl* pControl)  // PC 0x006D2FC0 GOG 0x006D2D50
{
    HandleInputEvent(GUIEVENT_DPAD_LEFT, 1);
}
// PC 0x006D2FD0 GOG 0x006D2D60
void CSWGuiPortraitCharGen::OnRightArrowPressed(CSWGuiControl* pControl)
{
    HandleInputEvent(GUIEVENT_DPAD_RIGHT, 1);
}
#endif
// PC 0x0076AAC0 GOG 0x0076A8E0 Xbox 0x00145830
void CSWGuiPortraitCharGen::OnPanelAdded()
{
    int nRandom = rand();
    m_fBlinkTimer = (nRandom % 300) * 0.01f + 1.0f;
#ifdef _XBOX
    UpdatePortraitButton();
#endif
}
// PC 0x0076AAF0 GOG 0x0076A910 Xbox 0x00145310
void CSWGuiPortraitCharGen::SetParentPanel(CSWGuiPanel* pParent,
                                           int nParentType)
{
    m_pParentPanel = pParent;
    m_nParentType = nParentType;
}
// PC 0x0076AB10 GOG 0x0076A930 Xbox 0x00145330
void CSWGuiPortraitCharGen::OnSelectDisplayButton()
{
#ifdef _XBOX
    m_pCreature->SetPortrait("");
#else
    CResRef cPortrait("");

    m_pCreature->SetPortrait(cPortrait);
#endif
    m_pCreature->SetPortraitId(m_lstPortraits[m_nPortraitIndex]);
    m_pCreature->m_pStats->m_nAppearance =
        m_lstAppearances[m_nPortraitIndex];
    m_pManager->PopModalPanel();
    m_bDeferredRemoval = 0;
    m_nExitState = EXITSTATE_DELETE;
    if (m_nParentType == CSWGuiNameChargen::PARENT_QUICK)
    {
        ((CSWGuiQuickPanel*)m_pParentPanel)->PortraitCreationCompleted();
    }
    else if (m_nParentType == CSWGuiNameChargen::PARENT_CUSTOM)
    {
        ((CSWGuiCustomPanel*)m_pParentPanel)->PortraitCreationCompleted();
    }
}
// PC 0x0076ABC0 GOG 0x0076A9E0 Xbox 0x001453E0
void CSWGuiPortraitCharGen::UpdatePortraitButton()
{
    int* pnPortrait = &m_lstPortraits[m_nPortraitIndex];

    if (m_pCreature->m_pStats->m_nPortraitId != *pnPortrait)
    {
        m_pCreature->SetPortraitId(*pnPortrait);
        CCAppearanceInfo cAppearance = *m_pCreature->m_pAppearance;
        cAppearance.m_nAppearance = m_lstAppearances[m_nPortraitIndex];
        m_pCreature->SetAppearance(&cAppearance, 2, TRUE, TRUE);
        m_pCreature->m_pAppearance->m_nAppearance =
            m_lstAppearances[m_nPortraitIndex];
        if (g_bDo3DGUIs)
        {
            CAurObject* pHead = m_pCreature->GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
            if (pHead != NULL)
            {
                pHead->PlayAnimation("pause1", 1.0f, 2, 0);
            }
            CAurObject* pBody = m_pCreature->GetAnimationBase()->GetModel(254);
            if (pBody != NULL)
            {
                pBody->PlayAnimation("pause1", 1.0f, 2, 0);
            }
        }
    }
    CResRef* pPortrait = &m_pCreature->GetPortrait(FALSE);
    m_lblPortrait.m_cBorder.m_cParams.SetFillImage(*pPortrait, FALSE);
    if (g_bDo3DGUIs)
    {
        m_pCreature->AttachToScene(m_viewHead.m_cScene.m_pScene);
        CAurBehaviorAttachTranslate* pNode = (CAurBehaviorAttachTranslate*)m_viewHead.m_cScene.m_pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
        if (pNode != NULL)
        {
            pNode->m_nWorldSpace = 0;
            pNode->m_vTranslation =
                Vector(0.0f, m_pCreature->GetHeadHeightOffset(), 0.0f);
        }
    }
}
// PC 0x0076AD50 GOG 0x0076AB70 Xbox 0x00145590
void CSWGuiPortraitCharGen::Draw(float fTimeStep)
{
    int nCount = m_lstTimedControls.num;

    for (int i = nCount - 1; i >= 0; i--)
    {
        m_lstTimedControls.element[i].m_fTimeLeft -= fTimeStep;
        if (m_lstTimedControls.element[i].m_fTimeLeft <= 0.0f)
        {
            m_lstTimedControls.element[i].m_pControl->SetActive(FALSE);
            m_lstTimedControls.DelIndex(i);
        }
    }
    if (m_pCreature != NULL && g_bDo3DGUIs)
    {
        CAurObject* pHead = m_pCreature->GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
        CAurScene* pScene = m_viewHead.m_cScene.m_pScene;
        if (pHead->GetScene() != pScene)
        {
            pScene = m_viewHead.m_cScene.m_pScene;
            m_pCreature->AttachToScene(pScene);
            CAurBehaviorAttachTranslate* pNode =
                (CAurBehaviorAttachTranslate*)m_viewHead.m_cScene.m_pCamera->GetBehavior(CAurBehavior::TYPE_ATTACH_TRANSLATE);
            if (pNode != NULL)
            {
                pNode->m_nWorldSpace = 0;
                pNode->m_vTranslation =
                    Vector(0.0f, m_pCreature->GetHeadHeightOffset(), 0.0f);
            }
        }
        m_fBlinkTimer -= fTimeStep;
        if (m_fBlinkTimer <= 0.0f)
        {
            CExoString sAnimation;
            CExoString sIdle("pause1");
            CAurObject* pFace = m_pCreature->GetAnimationBase()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT);
            int nChoice = rand() % 2;
            switch (nChoice)
            {
            case 0:
                sAnimation = "pause2";
                break;
            case 1:
                sAnimation = "listen";
                break;
            }
            if (pFace != NULL)
            {
                pFace->AddAnimationFlag(1);
                pFace->PlayAnimation(sAnimation.CStr(), 1.0f, 33, 0);
                pFace->PlayAnimation(sIdle.CStr(), 1.0f, 96, 0);
            }
            CAurObject* pEyes = m_pCreature->GetAnimationBase()->GetModel(254);
            if (pEyes != NULL)
            {
                pEyes->AddAnimationFlag(1);
                pEyes->PlayAnimation(sAnimation.CStr(), 1.0f, 33, 0);
                pEyes->PlayAnimation(sIdle.CStr(), 1.0f, 96, 0);
            }
            m_fBlinkTimer = (rand() % 300) * 0.01f + 1.0f;
        }
    }
    return CSWGuiPanel::Draw(fTimeStep);
}
// PC 0x0076B030 GOG 0x0076AE50 Xbox 0x00145870
void CSWGuiPortraitCharGen::HandleCancelButton()
{
    if (m_pParentPanel != NULL)
    {
        int nIndex = m_lstPortraits.IndexOf(m_nOriginalPortrait);
        m_nPortraitIndex = nIndex;
        UpdatePortraitButton();
        m_pManager->PopModalPanel();
        m_bDeferredRemoval = 0;
        m_nExitState = EXITSTATE_DELETE;
        if (m_nParentType == CSWGuiNameChargen::PARENT_QUICK)
        {
            ((CSWGuiQuickPanel*)m_pParentPanel)->CancelledByChild();
        }
        else if (m_nParentType == CSWGuiNameChargen::PARENT_CUSTOM)
        {
            ((CSWGuiCustomPanel*)m_pParentPanel)->CancelledByChild();
        }
    }
}

// Dead code: not in the PC executable
void CSWGuiPortraitCharGen::HandleLeftButton()  // Xbox 0x00145990
{
    m_nPortraitIndex--;
    if (m_nPortraitIndex < 0)
    {
        m_nPortraitIndex = m_lstPortraits.num - 1;
    }
    UpdatePortraitButton();
#ifdef _XBOX
    FlashArrow(&m_lblhArrL);
#endif
}
// PC 0x0076B0B0 GOG 0x0076AED0 Xbox 0x001459C0
void CSWGuiPortraitCharGen::HandleRightButton()
{
    int nCount = m_lstPortraits.num;

    m_nPortraitIndex++;
    if (m_nPortraitIndex >= nCount)
    {
        m_nPortraitIndex = 0;
    }
    UpdatePortraitButton();
#ifdef _XBOX
    FlashArrow(&m_lblhArrR);
#endif
}
// PC 0x0076B0E0 GOG 0x0076AF00 Xbox 0x00146760
void CSWGuiPortraitCharGen::HandleInputEvent(int nEvent, int nState)
{
    if (nState != 0)
    {
        switch (nEvent)
        {
        case GUIEVENT_A_BUTTON:
        case GUIEVENT_START_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            OnSelectDisplayButton();
            break;
        case GUIEVENT_B_BUTTON:
        case GUIEVENT_BACK_BUTTON:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_CLICKED_DEFAULT);
            HandleCancelButton();
            break;
        case GUIEVENT_DPAD_LEFT:
        case GUIEVENT_LEFT_TRIGGER:
        case GUIEVENT_LEFT_STICK_LEFT:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            HandleLeftButton();
            break;
        case GUIEVENT_DPAD_RIGHT:
        case GUIEVENT_RIGHT_TRIGGER:
        case GUIEVENT_LEFT_STICK_RIGHT:
            m_pManager->PlayGuiSound(CSWGuiManager::GUISOUND_ENTERED_DEFAULT);
            HandleRightButton();
            break;
        }
    }
    return CSWGuiPanel::HandleInputEvent(nEvent, nState);
}
// PC 0x0076B1E0 GOG 0x0076B000 Xbox 0x00145A00
void CSWGuiPortraitCharGen::GetPortraitsList(int nGender)
{
    C2DA* p2DA = new C2DA("PORTRAITS", FALSE);
    EXOXBOXVERIFY(p2DA->Load2DArray());
    int nRows = p2DA->m_nNumRows;
    CExoString sBaseResRef;
    CResRef cResRef;

    CExoArrayList<int>* pPortraits = &m_lstPortraits;
    CExoArrayList<int>* pAppearances = &m_lstAppearances;

    pAppearances->num = 0;
    pPortraits->num = 0;
    for (int i = 0; i < nRows; i++)
    {
        int nSex = -1;
        int nAppearance = -1;
        p2DA->GetINTEntry(i, "Sex", &nSex);
        if (nSex == nGender)
        {
            int nForPC;
            p2DA->GetINTEntry(i, "ForPC", &nForPC);
            if (nForPC == 1)
            {
                switch (m_pCreature->GetStats()->GetClass(0))
                {
                case CLASS_TYPE_JEDICONSULAR:
                    p2DA->GetINTEntry(i, "Appearance_S", &nAppearance);
                    break;
                case CLASS_TYPE_JEDISENTINEL:
                    p2DA->GetINTEntry(i, "AppearanceNumber", &nAppearance);
                    break;
                case CLASS_TYPE_JEDIGUARDIAN:
                    p2DA->GetINTEntry(i, "Appearance_L", &nAppearance);
                    break;
                default:
                    p2DA->GetINTEntry(i, "AppearanceNumber", &nAppearance);
                    break;
                }
                p2DA->GetCExoStringEntry(i, "BaseResRef", &sBaseResRef);
                if (m_pCreature->GetStats()->m_nPortraitId == i)
                {
                    int nIndex = pPortraits->num;
                    m_nPortraitIndex = nIndex;
                }
                pPortraits->Add(i);
                pAppearances->Add(nAppearance);
            }
        }
    }
    delete p2DA;
}
// PC 0x0076B520 GOG 0x0076B340
CSWGuiPortraitCharGen::CSWGuiPortraitCharGen(CSWGuiManager* pManager,
                                             CSWCCreature* pCreature)
    : CSWGuiPanel(pManager)
{
    m_pCreature = pCreature;
#ifdef _XBOX
    StartLoadFromLayout("PORTCUST_x");
#else
    StartLoadFromLayout("PORTCUST_p");
#endif
    InitControl(m_lblTitle, "MAIN_TITLE_LBL", TRUE);
    InitControl(m_lblSubTitle, "SUB_TITLE_LBL", TRUE);
    InitControl(m_lblPortrait, "LBL_PORTRAIT", TRUE);
    InitControl(m_viewHead, "LBL_HEAD", TRUE);
    InitControl(m_lblBevel[0], "LBL_BEVEL_L", TRUE);
#ifndef _XBOX
    InitControl(m_lblBevel[1], "LBL_BEVEL_M", TRUE);
#endif
    InitControl(m_lblBevel[2], "LBL_BEVEL_R", TRUE);
    InitControl(m_lblBevel[3], "LBL_BEVEL_T", TRUE);
    InitControl(m_lblBevel[4], "LBL_BEVEL_B", TRUE);
#ifdef _XBOX
    InitControl(m_lblAccept, "LBL_ACCEPT", TRUE);
    InitControl(m_lblBack, "LBL_BACK", TRUE);
    InitControl(m_lblA, "LBL_A", TRUE);
    InitControl(m_lblB, "LBL_B", TRUE);
    InitControl(m_lblhArrL, "LBLH_ARRL", TRUE);
    InitControl(m_lblhArrR, "LBLH_ARRR", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
#else
    InitControl(m_btnBack, "BTN_BACK", TRUE);
    InitControl(m_btnAccept, "BTN_ACCEPT", TRUE);
    InitControl(m_btnLeft, "BTN_ARRL", TRUE);
    InitControl(m_btnRight, "BTN_ARRR", TRUE);
    InitControl(m_alblBar[0], "LBL_BAR1", TRUE);
    InitControl(m_alblBar[1], "LBL_BAR2", TRUE);
    InitControl(m_alblBar[2], "LBL_BAR3", TRUE);
    InitControl(m_alblBar[3], "LBL_BAR4", TRUE);
    InitControl(m_alblBar[4], "LBL_BAR5", TRUE);
    InitControl(m_alblBar[5], "LBL_BAR6", TRUE);
    InitControl(m_alblBar[6], "LBL_BAR7", TRUE);
    InitControl(m_alblBar[7], "LBL_BAR8", TRUE);
#endif
    StopLoadFromLayout();

    unsigned short nPortrait = m_pCreature->GetStats()->m_nPortraitId;
    m_nOriginalPortrait = nPortrait;
    m_nPortraitIndex = 0;
    unsigned char nGender = m_pCreature->GetStats()->m_nGender;
    GetPortraitsList(nGender);

#ifdef _XBOX
    CSWGuiScene* pHeadScene = &m_viewHead.m_cScene;
    CAurCamera* pCamera = pHeadScene->m_pCamera;
    CAurScene* pScene = pHeadScene->m_pScene;
#else
    CAurScene* pScene = m_viewHead.m_cScene.m_pScene;
    CAurCamera* pCamera = m_viewHead.m_cScene.m_pCamera;
#endif
    if (pCamera != NULL)
    {
        pCamera->SetViewAngle(65.0f);
    }
    if (g_bDo3DGUIs)
    {
        CExoString sCameraHook;
        sCameraHook.Format("camerahook%c",
                           m_pCreature->GetStats()->m_nGender == 0 ? 'm' : 'f');
        pScene->SpawnRoom("gui3D_room", Vector(), Quaternion(0, 0, 0, 1));
        CAurObject* pLight;
#ifdef _XBOX
        pLight = pHeadScene->AddModel("cghead_light", -1);
#else
        pLight = m_viewHead.m_cScene.AddModel("cghead_light", -1);
#endif
        if (pLight != NULL)
        {
            pLight->PlayAnimation("default", 1.0f, 0, 0);
            pCamera->AttachToObject(pLight, sCameraHook.CStr(), Gob::ATTACH_TRANSLATE);
            pCamera->SetViewAngle(22.726f);
        }
    }
#ifndef _XBOX
    CSWGuiButton* pButton = &m_btnBack;
    pButton->m_bFocusable = 0;
    pButton->AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiEventHandler)&CSWGuiPanel::OnBButtonPressed);
    pButton = &m_btnAccept;
    pButton->m_bFocusable = 0;
    pButton->AddEvent(GUIEVENT_A_BUTTON, this,
                      (CSWGuiEventHandler)&CSWGuiPanel::OnAButtonPressed);
    pButton = &m_btnRight;
    pButton->m_bFocusable = 0;
    pButton->AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiPortraitCharGen::OnRightArrowPressed);
    pButton = &m_btnLeft;
    pButton->m_bFocusable = 0;
    pButton->AddEvent(
        GUIEVENT_A_BUTTON, this,
        (CSWGuiEventHandler)&CSWGuiPortraitCharGen::OnLeftArrowPressed);
    UpdatePortraitButton();
#endif
    m_fBlinkTimer = 0.0f;
}

// Dead code: not in the PC executable
void CSWGuiPortraitCharGen::FlashArrow(CSWGuiControl* pControl)  // Xbox 0x001458F0
{
    int nCount = m_lstTimedControls.num;

    for (int i = 0; i < nCount; i++)
    {
        if (m_lstTimedControls[i].m_pControl == pControl)
        {
            m_lstTimedControls[i].m_fTimeLeft = 0.25f;
            return;
        }
    }
    m_lstTimedControls.SetSize(nCount + 1);
    m_lstTimedControls[nCount].m_pControl = pControl;
    m_lstTimedControls[nCount].m_fTimeLeft = 0.25f;
    pControl->SetActive(TRUE);
}
