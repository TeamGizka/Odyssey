///////////////////////////////////////////////////////////////////////////////
//  ctutorial.cpp
//
//  The tutorials: which were shown and how often, and the panels and texts
//  that show each kind.
///////////////////////////////////////////////////////////////////////////////

#include "exoresman.h"
#include "ctutorial.h"
#include "cgameobject.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "cguimanager.h"
#include "cguimessagebox.h"
#include "cpaneltutorial.h"
#include "cpaneltextandimages.h"
#include "cpanelcombatstyleselector.h"
#include "cfloatymanager.h"
#include "cconversation.h"
#include "resgff.h"
#include "../exosound/exosound.h"

// The speaker of a tutorial line in the conversation log.
//

// How long a tutorial text stays up.
#define TUTORIAL_TEXT_DURATION      5.0f

CExoArrayList<CTutorialStorage*> CTutorial::m_Storage;

// PC 0x00470F60
CTutorial::CTutorial()
{
}

// PC 0x00472060
BOOL CTutorial::ShowTutorial(eTutorial nType, unsigned long nID, const CExoString& sConversation, const CObjectId& oidSpeaker)
{
    CExoString sVoiceOver;
    if (!sConversation.IsEmpty())
    {
        CConversation cConversation;
        CExoLocString lsText;
        CExoString sScriptEntry;
        CExoString sScript;

        CResGFF* pGFF = new CResGFF(RESTYPE_DLG, "DLG ", sConversation);
        BOOL bLoaded = pGFF->GetLoaded();
        if (!bLoaded)
        {
            delete pGFF;
            return FALSE;
        }
        bLoaded = cConversation.LoadConversation(pGFF, FALSE);
        if (!bLoaded)
        {
            delete pGFF;
            return FALSE;
        }
        delete pGFF;

        CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
        unsigned long oidEntrySpeaker;
        CConversationAnimation* pAnimations;
        unsigned long nAnimations;
        if (pSpeaker && cConversation.GetStartEntryOneLiner(pSpeaker, oidEntrySpeaker, lsText, sVoiceOver, sScriptEntry, sScript, &pAnimations, nAnimations))
        {
            nID = lsText.m_dwStringRef;
            if (sVoiceOver.IsEmpty())
            {
                sVoiceOver = lsText.GetSound(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender());
            }
        }
    }

    unsigned int nTutorial = nType | nID;
    int nIndex;
    if (!ShouldShowTutorial(nTutorial, &nIndex))
    {
        return FALSE;
    }

    if (nIndex < 0)
    {
        AddToList(nTutorial, true);
    }
    else
    {
        m_Storage[nIndex]->m_nCount++;
    }

    ShowByType(nTutorial);

    if (!sVoiceOver.IsEmpty())
    {
        CVOSoundBank* pVOSoundBank = NULL;
        g_pExoSound->AcquireVOSoundBank(sConversation, &pVOSoundBank);
        g_pExoSound->PlayVOCue(pVOSoundBank, &m_cSoundCue, sVoiceOver);
        g_pExoSound->UnacquireVOSoundBank(&pVOSoundBank);
    }

    CExoLocString lsSpeaker;
    CExoLocString lsLine;
    CResRef cConversation;
    lsLine.SetStringRef(nID);
    lsSpeaker.SetStringRef(TUTORIAL_SPEAKER_STRREF);
    g_pAppBase->GetCampaign()->AddConversationString(lsSpeaker, lsLine, cConversation);
    return TRUE;
}

// PC 0x004724D0
void CTutorial::ShowTutorialForce(eTutorial nType, unsigned long nID)
{
    ShowByType(nType | nID);
}

// PC 0x00471B00
void CTutorial::ShowByType(unsigned long nTutorial)
{
    switch ((int)(nTutorial & TUTORIAL_TYPE_MASK))
    {
    case TUTORIAL_MOVE:
        ShowTutorial_Move(nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_FOCUS:
        ShowTutorial_Image(CExoString("ui_e3_focus"));
        break;
    case TUTORIAL_TARGET_SWITCH:
        ShowTutorial_Image(CExoString("ui_e3_cycle"));
        break;
    case TUTORIAL_EVADE:
        ShowTutorial_Image(CExoString("ui_e3_evade"));
        break;
    case TUTORIAL_STYLE_SWITCH:
        ShowTutorial_Image(CExoString("ui_e3_switch"));
        break;
    case TUTORIAL_STYLE_DEMON:
        ShowTutorial_Image(CExoString("ui_e3_demon"));
        break;
    case TUTORIAL_GUI:
        ShowTutorial_GUI(nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_GENERAL_TEXT:
        ShowTutorial_General_Text(nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_A:
        ShowTutorial_ImageText(CExoString("ui_button_a"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_B:
        ShowTutorial_ImageText(CExoString("ui_button_b"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_X:
        ShowTutorial_ImageText(CExoString("ui_button_x"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_Y:
        ShowTutorial_ImageText(CExoString("ui_button_y"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_AX:
        ShowTutorial_TwoImageText(CExoString("ui_button_a"), CExoString("ui_button_x"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_AB:
        ShowTutorial_TwoImageText(CExoString("ui_button_a"), CExoString("ui_button_b"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_GENERAL_TEXT2:
        ShowTutorial_General_Text(nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_DPAD:
        ShowTutorial_ImageText(CExoString("ui_button_dpad"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_BLACK:
        ShowTutorial_ImageText(CExoString("ui_button_black"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_WHITE:
        ShowTutorial_ImageText(CExoString("ui_button_white"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_BACK:
        ShowTutorial_ImageText(CExoString("ui_button_back"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_BUTTON_START:
        ShowTutorial_ImageText(CExoString("ui_button_start"), nTutorial & TUTORIAL_ID_MASK);
        break;
    case TUTORIAL_TEXT:
        ShowTutorial_ImageText(CExoString(""), nTutorial & TUTORIAL_ID_MASK);
        break;
    }
}

// PC 0x00470F70
void CTutorial::ShowTutorial_Image(CExoString sImage)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_TUTORIAL, 0);
    CPanelTutorial* pPanel = (CPanelTutorial*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_TUTORIAL);
    pPanel->SetImage(sImage);
}

// PC 0x00471ED0
int CTutorial::GetNumberTimesShown(unsigned long nTutorial, int* pnIndex)
{
    int nShown = 0;
    int nIndex = GetIndexOfTutorial(nTutorial);
    if (nIndex >= 0)
    {
        nShown = m_Storage[nIndex]->m_nCount;
    }
    if (pnIndex)
    {
        *pnIndex = nIndex;
    }
    return nShown;
}

int CTutorial::GetIndexOfTutorial(unsigned long nTutorial)
{
    return BinarySearch(nTutorial, 0, m_Storage.num - 1);
}

// PC 0x004714F0
int CTutorial::BinarySearch(unsigned long nID, int nLow, int nHigh)
{
    if (nLow > nHigh)
    {
        return -1;
    }

    int nMiddle = nLow + (nHigh - nLow) / 2;
    if (nID == m_Storage[nMiddle]->m_nID)
    {
        return nMiddle;
    }

    if (nID < m_Storage[nMiddle]->m_nID)
    {
        return BinarySearch(nID, nLow, nMiddle - 1);
    }
    return BinarySearch(nID, nMiddle + 1, nHigh);
}

// PC 0x00471F30
BOOL CTutorial::ShouldShowTutorial(unsigned long nTutorial, int* pnIndex)
{
    BOOL bShow = FALSE;
    int nShown = GetNumberTimesShown(nTutorial, pnIndex);
    int nMaxShown = 0;
    switch ((int)(nTutorial & TUTORIAL_TYPE_MASK))
    {
    case TUTORIAL_MOVE:
        nMaxShown = 3;
        break;
    case TUTORIAL_FOCUS:
        nMaxShown = 1;
        break;
    case TUTORIAL_TARGET_SWITCH:
        nMaxShown = 1;
        break;
    case TUTORIAL_EVADE:
        nMaxShown = 1;
        break;
    case TUTORIAL_STYLE_SWITCH:
        nMaxShown = 1;
        break;
    case TUTORIAL_STYLE_DEMON:
        nMaxShown = 1;
        break;
    case TUTORIAL_GUI:
        nMaxShown = 1;
        break;
    case TUTORIAL_GENERAL_TEXT2:
        nMaxShown = 1;
        break;
    case TUTORIAL_GENERAL_TEXT:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_A:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_B:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_X:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_Y:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_AX:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_AB:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_DPAD:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_BLACK:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_WHITE:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_BACK:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_BUTTON_START:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    case TUTORIAL_TEXT:
        nMaxShown = TUTORIAL_SHOW_ALWAYS;
        break;
    }
    if (nShown < nMaxShown)
    {
        bShow = TRUE;
    }
    return bShow;
}

// PC 0x00471790
int CTutorial::AddToList(unsigned long nID, bool bSorted)
{
    int nCount = m_Storage.num;
    int nIndex;
    if (!bSorted)
    {
        nIndex = nCount;
    }
    else
    {
        for (nIndex = 0; nIndex < nCount; nIndex++)
        {
            if (m_Storage[nIndex]->m_nID > nID)
            {
                break;
            }
        }
    }

    CTutorialStorage* pStorage = new CTutorialStorage;
    pStorage->m_nID = nID;
    pStorage->m_nCount = 1;
    m_Storage.Insert(pStorage, nIndex);
    return nIndex;
}

// PC 0x00471830
void CTutorial::ShowTutorial_Move(unsigned long nStrRef)
{
    CFloatyText cFloaty;

    CExoLocString lsText;
    lsText.SetStringRef(nStrRef);
    lsText.SetTlkFlags(0);
    cFloaty.m_sText = lsText.GetString(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender());
    cFloaty.m_pObject = g_pAppBase->GetCampaign()->GetPlayerCreature();
    cFloaty.m_fDuration = 2.0f;
    cFloaty.m_fStartHeight = 1.8f;
    cFloaty.m_fEndHeight = 2.5f;

    CFloatyManager cFloatyManager;
    cFloatyManager.AddElementFireAndForget(cFloaty);
}

// PC 0x00471000
void CTutorial::ShowTutorial_GUI(unsigned long nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    pPanel->HideCancelButton(TRUE);
    pPanel->DoAutoPause();

    CExoLocString lsText;
    lsText.SetStringRef(nStrRef);
    lsText.SetTlkFlags(0);
    pPanel->SetTextLabel(lsText.GetString(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender()));
}

// PC 0x004710F0
void CTutorial::ShowTutorial_General_Text(unsigned long nStrRef)
{
    unsigned long oidPlayer = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetId().GetId();
    unsigned char nGender = g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender();
    float fDuration = TUTORIAL_TEXT_DURATION;

    CExoLocString lsText;
    lsText.SetStringRef(nStrRef);
    lsText.SetTlkFlags(0);
    CExoString sSound("");
    g_pAppBase->GetCampaign()->GetPlayerCreature()->DisplayFloatingText(lsText, oidPlayer, nGender, sSound, FALSE, fDuration, TRUE, FALSE, TRUE, TRUE, FALSE);
}

// PC 0x00471200
void CTutorial::ShowTutorial_ImageText(CExoString sImage, unsigned long nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_TEXT_AND_IMAGES, 0);
    CPanelTextAndImages* pPanel = (CPanelTextAndImages*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_TEXT_AND_IMAGES);

    CExoLocString lsText;
    lsText.SetStringRef(nStrRef);
    lsText.SetTlkFlags(0);
    pPanel->SetText(lsText.GetString(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender()), TRUE);

    CGuiExtent cExtent = pPanel->m_cExtent;
    if (!CPanelCombatStyleSelector1::m_showingCross)
    {
        cExtent.m_nLeft = (g_pAppBase->GetGuiManager()->m_nScreenWidth - cExtent.m_nWidth) / 2;
    }
    pPanel->SetExtent(cExtent);
    pPanel->SetDeleteTimer(TUTORIAL_TEXT_DURATION);
}

// PC 0x00471340
void CTutorial::ShowTutorial_TwoImageText(CExoString sImage1, CExoString sImage2, unsigned long nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_TEXT_AND_IMAGES, 0);
    CPanelTextAndImages* pPanel = (CPanelTextAndImages*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_TEXT_AND_IMAGES);

    CExoLocString lsText;
    lsText.SetStringRef(nStrRef);
    lsText.SetTlkFlags(0);
    pPanel->SetText(lsText.GetString(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender()), TRUE);

    CGuiExtent cExtent = pPanel->m_cExtent;
    cExtent.m_nLeft = (g_pAppBase->GetGuiManager()->m_nScreenWidth - cExtent.m_nWidth) / 2;
    pPanel->SetExtent(cExtent);
    pPanel->SetDeleteTimer(TUTORIAL_TEXT_DURATION);
}

void CTutorial::ShowTutorial_FocusMode(unsigned long nStrRef)
{
    g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONFIRMATION, 0);
    CPanelConfirmation* pPanel = (CPanelConfirmation*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONFIRMATION);
    pPanel->HideCancelButton(TRUE);

    CExoLocString lsText;
    lsText.SetStringRef(nStrRef);
    lsText.SetTlkFlags(0);
    pPanel->SetTextLabel(lsText.GetString(g_pAppBase->GetCampaign()->GetPlayerCreature()->GetGender()));
    pPanel->DoAutoPause();
}

// PC 0x00471600
void CTutorial::Save(CResGFF* pGFF, CResStruct* pStruct)
{
    int nCount = m_Storage.num;
    CResList cList;
    CResStruct cElement;
    if (pGFF->AddList(&cList, pStruct, "TutorialList"))
    {
        for (int nIndex = 0; nIndex < nCount; nIndex++)
        {
            pGFF->AddListElement(&cElement, &cList, 0);
            int nShown = m_Storage[nIndex]->m_nCount;
            if (nShown)
            {
                pGFF->WriteFieldINT(&cElement, nShown, "Count");
            }
            unsigned int nID = m_Storage[nIndex]->m_nID;
            if (nID)
            {
                pGFF->WriteFieldDWORD(&cElement, nID, "ID");
            }
        }
    }
}

// PC 0x00471970
BOOL CTutorial::Load(CResGFF* pGFF, CResStruct* pStruct)
{
    CResList cList;
    if (!pGFF->GetList(&cList, pStruct, "TutorialList"))
    {
        return FALSE;
    }

    CResStruct cElement;
    int nCount = pGFF->GetListCount(&cList);
    for (int nElement = 0; nElement < nCount; nElement++)
    {
        if (pGFF->GetListElement(&cElement, &cList, nElement))
        {
            BOOL bSuccess;
            unsigned int nID = pGFF->ReadFieldDWORD(&cElement, "ID", bSuccess, 0);
            int nIndex = AddToList(nID, false);
            int nShown = pGFF->ReadFieldINT(&cElement, "Count", bSuccess, 0);
            m_Storage[nIndex]->m_nCount = nShown;
        }
    }
    return TRUE;
}

void CTutorial::ClearTutorialsOfType(eTutorial nType)
{
    int nCount = m_Storage.num;
    for (int nIndex = 0; nIndex < nCount; nIndex++)
    {
        CTutorialStorage* pStorage = m_Storage[nIndex];
        if ((pStorage->m_nID & TUTORIAL_TYPE_MASK) == nType)
        {
            pStorage->m_nCount = 0;
        }
    }
}

// PC 0x00471A80
void CTutorial::Clean()
{
    for (int nIndex = m_Storage.num - 1; nIndex >= 0; nIndex--)
    {
        CTutorialStorage* pStorage = m_Storage[nIndex];
        m_Storage.DelIndex(nIndex);
        delete pStorage;
    }
    m_Storage.SetSize(0);
}
