///////////////////////////////////////////////////////////////////////////////
//  cconversation.cpp
//
//  A conversation: the entries spoken by the creatures, the replies of the
//  player, the camera and the panels that show them.
///////////////////////////////////////////////////////////////////////////////

#include <float.h>
#include "cconversation.h"
#include "cgameobject.h"
#include "CCreature.h"
#include "cplayercreature.h"
#include "canimbase.h"
#include "cappbase.h"
#include "ccampaign.h"
#include "aimaster.h"
#include "cguimanager.h"
#include "cpanelmain.h"
#include "cwartlktable.h"
#include "canimationsystem.h"
#include "resgff.h"
#include "../Aurora/aurora.h"
#include "../Aurora/aurmodel.h"
#include "../exosound/exosound.h"
#include "../script/script.h"

#define CONVERSATION_ANIMATION_OFFSET   1000
#define CONVERSATION_ANIMATION_FLAGS    0x800
#define CONVERSATION_VO_FADE_TIME       342
#define CONVERSATION_CLICK_DEAD_TIME    500
#define CONVERSATION_LOOK_AT_RANGE      4.0f

// PC 0x0044CDB0
inline CConversationEntry::CConversationEntry()
{
    m_pReplies = NULL;
    m_nReplies = 0;
    m_bSkippable = TRUE;
    m_nSpeakerIndex = CONVERSATION_INDEX_OWNER;
    m_nListenerIndex = CONVERSATION_INDEX_PLAYER;
    m_pAnimations = NULL;
    m_nAnimations = 0;
}

// PC 0x0044D0C0
CConversation::CConversation()
{
    m_pEntries = NULL;
    m_nEntries = 0;
    m_pReplies = NULL;
    m_nReplies = 0;
    m_pStartingEntries = NULL;
    m_nStartingEntries = 0;
    m_bEndOfConversation = FALSE;
    m_nCurrentEntry = 0;
    m_oidPlayer = OBJECT_INVALID;
    m_oidConversationOwner = OBJECT_INVALID;
    m_oidLastObject = OBJECT_INVALID;
    m_nCurrentPlayerGender = 0;
    m_oidLastEntrySpeaker = OBJECT_INVALID;
    m_oidLastReplySpeaker = OBJECT_INVALID;
    m_pTags = NULL;
    m_nTags = 0;
    m_oidSpeaker = OBJECT_INVALID;
    m_oidListener = OBJECT_INVALID;
    m_bAutoFace = TRUE;
    m_oidOwnerForCamera = OBJECT_INVALID;
    m_nConversationNumber = 0;
}

// PC 0x0044D130
void CConversation::ClearConversationOwnerInObject(unsigned long oidObject)
{
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (pObject && pObject->GetConversationOwner() == m_oidConversationOwner)
    {
        pObject->SetConversationOwner(OBJECT_INVALID);

        if (m_bAutoFace && !pObject->GetBit(GAMEOBJECT_BIT_ANIMATION_LOCKED))
        {
            if (pObject->AsCCreature())
            {
                pObject->AsCCreature()->LookAt(OBJECT_INVALID, CONVERSATION_LOOK_AT_RANGE, FALSE);
            }
            pObject->SetLockOrientationToObject(OBJECT_INVALID);

            if (m_oidPlayer != OBJECT_INVALID && pObject->GetTag() == "j00h_wflower")
            {
                pObject->AsCCreature()->SetEmotion(CREATURE_EMOTION_NONE, FALSE, 0.0f);
            }
        }
    }
}

// PC 0x0044FA00
void CConversation::Cleanup()
{
    unsigned long i;

    CGameObject* pOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidConversationOwner);
    if (pOwner && pOwner->GetCGameObject_AI())
    {
        g_pExoSound->UnacquireVOSoundBank(&pOwner->GetCGameObject_AI()->m_pVOSoundBank);
    }

    ClearConversationOwnerInObject(m_oidConversationOwner);
    ClearConversationOwnerInObject(m_oidOwnerForCamera);
    if (m_oidPlayer == OBJECT_INVALID)
    {
        ClearConversationOwnerInObject(m_oidLastObject);
    }
    else
    {
        g_pAppBase->GetCampaign()->EndCutscene(TRUE, FALSE, TRUE);
        g_pAppBase->GetAIMaster()->SetOnClickDeadTime(CONVERSATION_CLICK_DEAD_TIME);
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY))
        {
            CPanelConversationEntry* pEntry = (CPanelConversationEntry*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
            pEntry->m_lbEntry.m_bEnabled = FALSE;
            pEntry->ResizePanel(0.0f);
        }
        if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
        {
            ((CPanelConversationReply*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))->SetReplies(NULL, NULL, 0, OBJECT_INVALID, OBJECT_INVALID, 0, FALSE);
        }
        ClearConversationOwnerInObject(m_oidPlayer);
    }

    if (m_oidPlayer != OBJECT_INVALID)
    {
        float fDuration;
        DisplayFloatingText(m_oidLastObject, CExoLocString(), m_oidLastObject, m_nCurrentPlayerGender, "", FALSE, m_oidLastEntrySpeaker, fDuration, TRUE, TRUE, FALSE);
        g_pAppBase->GetCampaign()->StopLastConversationVO(CONVERSATION_VO_FADE_TIME);
    }

    if (m_pTags)
    {
        for (i = 0; i < m_nTags; i++)
        {
            ClearConversationOwnerInObject(m_pTags[i].m_oidObject);
        }
        delete[] m_pTags;
        m_pTags = NULL;
        m_nTags = 0;
    }

    if (m_pEntries)
    {
        for (i = 0; i < m_nEntries; i++)
        {
            delete[] m_pEntries[i].m_pReplies;
            delete[] m_pEntries[i].m_pAnimations;
        }
        delete[] m_pEntries;
        m_pEntries = NULL;
        m_nEntries = 0;
    }

    if (m_pReplies)
    {
        for (i = 0; i < m_nReplies; i++)
        {
            delete[] m_pReplies[i].m_pEntries;
        }
        delete[] m_pReplies;
        m_pReplies = NULL;
        m_nReplies = 0;
    }

    if (m_pStartingEntries)
    {
        delete[] m_pStartingEntries;
        m_pStartingEntries = NULL;
        m_nStartingEntries = 0;
    }

    m_bEndOfConversation = FALSE;
    m_nCurrentEntry = 0;
    m_oidConversationOwner = OBJECT_INVALID;
    m_oidLastObject = OBJECT_INVALID;
    m_nCurrentPlayerGender = 0;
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

// PC 0x0044D300
BOOL CConversation::LoadConversation(CResGFF* pGFF, int bLoadReplies)
{
    CResStruct cTopLevel;
    CResStruct cEntry;
    CResStruct cLink;
    CResList lList;
    CResList lSubList;
    int bSuccess;
    unsigned long i;
    unsigned long j;

    pGFF->GetTopLevelStruct(&cTopLevel);
    m_cEndConversation = pGFF->ReadFieldCResRef(&cTopLevel, "EndConversation", bSuccess, "");

    pGFF->GetList(&lList, &cTopLevel, "TagList");
    m_nTags = pGFF->GetListCount(&lList);
    if (m_nTags)
    {
        m_pTags = new CConversationTag[m_nTags];
    }
    for (i = 0; i < m_nTags; i++)
    {
        pGFF->GetListElement(&cEntry, &lList, i);
        m_pTags[i].m_sTag = pGFF->ReadFieldCExoString(&cEntry, "Tag", bSuccess, "").LowerCase();
    }

    pGFF->GetList(&lList, &cTopLevel, "ReplyList");
    m_nReplies = pGFF->GetListCount(&lList);

    pGFF->GetList(&lList, &cTopLevel, "EntryList");
    m_nEntries = pGFF->GetListCount(&lList);
    m_pEntries = new CConversationEntry[m_nEntries];
    for (i = 0; i < m_nEntries; i++)
    {
        pGFF->GetListElement(&cEntry, &lList, i);
        m_pEntries[i].m_nSpeakerIndex = pGFF->ReadFieldINT(&cEntry, "SpeakerIndex", bSuccess, CONVERSATION_INDEX_OWNER);
        m_pEntries[i].m_nListenerIndex = pGFF->ReadFieldINT(&cEntry, "ListenerIndex", bSuccess, CONVERSATION_INDEX_PLAYER);
        m_pEntries[i].m_lsText = pGFF->ReadFieldCExoLocString(&cEntry, "Text", bSuccess, CExoLocString());
        m_pEntries[i].m_lsText.SetTlkFlags(0);
        m_pEntries[i].m_sScriptEntry = pGFF->ReadFieldCResRef(&cEntry, "ScriptEntry", bSuccess, "").GetResRefStr();
        m_pEntries[i].m_sScriptCamEntry = pGFF->ReadFieldCResRef(&cEntry, "ScriptCamEntry", bSuccess, "camscrentdef").GetResRefStr();
        m_pEntries[i].m_sCameraEntry = pGFF->ReadFieldCExoString(&cEntry, "CameraEntry", bSuccess, "").LowerCase();
        m_pEntries[i].m_sScript = pGFF->ReadFieldCResRef(&cEntry, "Script", bSuccess, "").GetResRefStr();
        m_pEntries[i].m_sScriptCamReplies = pGFF->ReadFieldCResRef(&cEntry, "ScriptCamReplies", bSuccess, "camscrrepdef").GetResRefStr();
        m_pEntries[i].m_sCameraReplies = pGFF->ReadFieldCExoString(&cEntry, "CameraReplies", bSuccess, "").LowerCase();
        m_pEntries[i].m_sVoiceOver = pGFF->ReadFieldCExoString(&cEntry, "VoiceOver", bSuccess, "");
        m_pEntries[i].m_bSkippable = pGFF->ReadFieldBYTE(&cEntry, "Skippable", bSuccess, TRUE);

        pGFF->GetList(&lSubList, &cEntry, "RepliesList");
        m_pEntries[i].m_nReplies = pGFF->GetListCount(&lSubList);
        if (bLoadReplies)
        {
            if (m_pEntries[i].m_nReplies)
            {
                m_pEntries[i].m_pReplies = new CConversationLink[m_pEntries[i].m_nReplies];
            }
            for (j = 0; j < m_pEntries[i].m_nReplies; j++)
            {
                pGFF->GetListElement(&cLink, &lSubList, j);
                m_pEntries[i].m_pReplies[j].m_sActive = pGFF->ReadFieldCResRef(&cLink, "Active", bSuccess, "").GetResRefStr();
                m_pEntries[i].m_pReplies[j].m_bReverseCond = pGFF->ReadFieldBYTE(&cLink, "ReverseCond", bSuccess, FALSE) != 0;
                m_pEntries[i].m_pReplies[j].m_nDesignerNumber = pGFF->ReadFieldINT(&cLink, "DesignerNumber", bSuccess, 0);
                m_pEntries[i].m_pReplies[j].m_nIndex = pGFF->ReadFieldDWORD(&cLink, "Index", bSuccess, 0);
                EXOWARNING(m_pEntries[i].m_pReplies[j].m_nIndex <= m_nReplies, "Bad conversation reply index in file");
            }
        }

        // The animations and emotions of the participants.
        pGFF->GetList(&lSubList, &cEntry, "AnimationList");
        m_pEntries[i].m_nAnimations = pGFF->GetListCount(&lSubList);
        if (m_pEntries[i].m_nAnimations)
        {
            m_pEntries[i].m_pAnimations = new CConversationAnimation[m_pEntries[i].m_nAnimations];
        }
        for (j = 0; j < m_pEntries[i].m_nAnimations; j++)
        {
            pGFF->GetListElement(&cLink, &lSubList, j);
            m_pEntries[i].m_pAnimations[j].m_nIndex =
                pGFF->ReadFieldINT(&cLink, "Index", bSuccess, 0x7FFFFFFF);
            m_pEntries[i].m_pAnimations[j].m_nAnimation =
                pGFF->ReadFieldWORD(&cLink, "Animation", bSuccess, 0);
            m_pEntries[i].m_pAnimations[j].m_nEmotion =
                pGFF->ReadFieldWORD(&cLink, "Emotion", bSuccess, 0);
        }
    }

    // The replies of the player.
    if (bLoadReplies)
    {
        pGFF->GetList(&lList, &cTopLevel, "ReplyList");
        m_pReplies = new CConversationReply[m_nReplies];
        for (i = 0; i < m_nReplies; i++)
        {
            pGFF->GetListElement(&cEntry, &lList, i);
            m_pReplies[i].m_lsText =
                pGFF->ReadFieldCExoLocString(&cEntry, "Text", bSuccess, CExoLocString());
            m_pReplies[i].m_lsText.SetTlkFlags(0);
            m_pReplies[i].m_sScript =
                pGFF->ReadFieldCResRef(&cEntry, "Script", bSuccess, "").GetResRefStr();
            m_pReplies[i].m_nAnimation =
                pGFF->ReadFieldWORD(&cEntry, "Animation", bSuccess, CONVERSATION_ANIMATION_NONE);
            m_pReplies[i].m_nEmotion =
                pGFF->ReadFieldWORD(&cEntry, "Emotion", bSuccess, 0);

            pGFF->GetList(&lSubList, &cEntry, "EntriesList");
            m_pReplies[i].m_nEntries = pGFF->GetListCount(&lSubList);
            if (m_pReplies[i].m_nEntries)
            {
                m_pReplies[i].m_pEntries = new CConversationLink[m_pReplies[i].m_nEntries];
            }
            for (j = 0; j < m_pReplies[i].m_nEntries; j++)
            {
                pGFF->GetListElement(&cLink, &lSubList, j);
                m_pReplies[i].m_pEntries[j].m_sActive =
                    pGFF->ReadFieldCResRef(&cLink, "Active", bSuccess, "").GetResRefStr();
                m_pReplies[i].m_pEntries[j].m_bReverseCond =
                    pGFF->ReadFieldBYTE(&cLink, "ReverseCond", bSuccess, FALSE) != 0;
                m_pReplies[i].m_pEntries[j].m_nDesignerNumber =
                    pGFF->ReadFieldINT(&cLink, "DesignerNumber", bSuccess, 0);
                m_pReplies[i].m_pEntries[j].m_nIndex =
                    pGFF->ReadFieldDWORD(&cLink, "Index", bSuccess, 0);
                EXOWARNING(m_pReplies[i].m_pEntries[j].m_nIndex <= m_nEntries, "Bad conversation entry index in file");
            }
        }
    }
    else
    {
        m_nReplies = 0;
    }

    pGFF->GetList(&lSubList, &cTopLevel, "StartingList");
    m_nStartingEntries = pGFF->GetListCount(&lSubList);
    if (!m_nStartingEntries)
    {
        m_pStartingEntries = NULL;
    }
    else
    {
        m_pStartingEntries = new CConversationLink[m_nStartingEntries];
    }
    for (i = 0; i < m_nStartingEntries; i++)
    {
        pGFF->GetListElement(&cLink, &lSubList, i);
        m_pStartingEntries[i].m_sActive = pGFF->ReadFieldCResRef(&cLink, "Active", bSuccess, "").GetResRefStr();
        m_pStartingEntries[i].m_bReverseCond = pGFF->ReadFieldBYTE(&cLink, "ReverseCond", bSuccess, FALSE) != 0;
        m_pStartingEntries[i].m_nDesignerNumber = pGFF->ReadFieldINT(&cLink, "DesignerNumber", bSuccess, 0);
        m_pStartingEntries[i].m_nIndex = pGFF->ReadFieldDWORD(&cLink, "Index", bSuccess, 0);
        EXOWARNING(m_pStartingEntries[i].m_nIndex <= m_nEntries, "Bad conversation entry index in file");
    }

    return TRUE;
}

// PC 0x0044E290
BOOL CConversation::RemovePlayer(unsigned long oidPlayer)
{
    return oidPlayer != m_oidPlayer;
}

// PC 0x0044E2A0
void CConversation::SetOwnerForCamera(unsigned long oidOwner)
{
    m_oidOwnerForCamera = oidOwner;

    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidOwner);
    if (pObject)
    {
        pObject->ClearAllActions();
        pObject->SetConversationOwner(m_oidConversationOwner);
    }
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

// PC 0x0044E310
CGameObject* CConversation::GetObject(CGameObject* pOwner, int nIndex, int bSpeaker)
{
    unsigned long oidObject;

    if (nIndex == CONVERSATION_INDEX_OWNER)
    {
        if (m_oidOwnerForCamera == OBJECT_INVALID)
        {
            if (pOwner->IsActive())
                return pOwner;

            EXOWARNING(FALSE, "Owner of conversation is not active and can not be speaker/listener");
            return NULL;
        }

        oidObject = m_oidOwnerForCamera;
    }
    else if (nIndex == CONVERSATION_INDEX_PLAYER)
    {
        // The player the conversation is with: there is none in a
        // conversation that is only overheard.
        if (m_oidLastObject == OBJECT_INVALID)
        {
            return NULL;
        }

        oidObject = m_oidLastObject;
    }
    else
    {
        // A participant named by its tag in the conversation file: the
        // object is looked up once, the nearest of that tag to the owner
        // or to the owner of the camera.
        if ((unsigned long)nIndex >= m_nTags || nIndex < 0)
        {
            EXOWARNING(FALSE, "File format error: Tag index of speaker/listener is out of range");
            return NULL;
        }

        oidObject = m_pTags[nIndex].m_oidObject;
    }

    if (oidObject == OBJECT_INVALID)
    {
        // Not looked up yet: search the objects with the tag for the
        // one nearest to the owner, or to the owner of the camera when
        // the conversation has one.
        float fNearest = FLT_MAX;
        unsigned long oidNearest = OBJECT_INVALID;
        unsigned long nNth = 0;
        Vector vPosition = pOwner->GetPosition();

        if (m_oidOwnerForCamera != OBJECT_INVALID)
        {
            // The conversation is seen from the owner of the camera.
            CGameObject* pCameraOwner = g_pAppBase->GetCampaign()->GetGameObject(m_oidOwnerForCamera);
            if (pCameraOwner)
            {
                vPosition = pCameraOwner->GetPosition();
            }
        }

        // The lookup returns OBJECT_INVALID behind the last object that
        // has the tag.
        unsigned long oidFound;
        do
        {
            oidFound = g_pAppBase->GetCampaign()->FindObjectInTagLookup(m_pTags[nIndex].m_sTag, nNth++, 0);
            CGameObject* pFound = g_pAppBase->GetCampaign()->GetGameObject(oidFound);
            if (pFound)
            {
                float fDistance = fastmag(pFound->GetPosition() - vPosition);
                if (fDistance < fNearest)
                {
                    fNearest = fDistance;
                    oidNearest = oidFound;
                }
            }
        } while (oidFound != OBJECT_INVALID);

        // Kept for the next line that names this participant.
        oidObject = oidNearest;
        m_pTags[nIndex].m_oidObject = oidNearest;
    }

    // The object found takes part in this conversation.
    CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(oidObject);
    if (!pObject)
    {
        return NULL;
    }

    // The object must not be in another conversation: an owner that is
    // not in its own conversation any more does not hold it.
    if (pObject->GetConversationOwner() != OBJECT_INVALID && pObject->GetConversationOwner() != m_oidConversationOwner)
    {
        // The other conversation still holds the object while its owner
        // is in it.
        CGameObject* pOtherOwner = g_pAppBase->GetCampaign()->GetGameObject(pObject->GetConversationOwner());
        if (pOtherOwner && pOtherOwner->GetConversationOwner() == pObject->GetConversationOwner())
        {
            EXOWARNING(FALSE, "Speaker/listener object is involved in another conversation");
            return NULL;
        }
        pObject->SetConversationOwner(OBJECT_INVALID);
    }

    if (pObject->GetConversationOwner() == OBJECT_INVALID)
    {
        pObject->SetConversationOwner(m_oidConversationOwner);
    }

    return pObject;
}

// PC 0x0044E610
BOOL CConversation::CheckScript(CGameObject* pObject, const CExoString& sScript, int bReverseCond, int nDesignerNumber)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->m_pVirtualMachine;

    m_nConversationNumber = nDesignerNumber;
    if (sScript == "")
    {
        return TRUE;
    }

    CExoString sScriptName(sScript);
    BOOL bResult = pVirtualMachine->RunScript(&sScriptName, pObject->GetId().GetId(), TRUE);
    if (bResult == FALSE)
    {
        OutputDebugString((CExoString("Problem running script ") + sScript + CExoString("\n")).CStr());
    }
    else if (bResult == TRUE)
    {
        int nType;
        void* pValue;
        if (pVirtualMachine->GetRunScriptReturnValue(&nType, &pValue) && nType == VM_STACK_INTEGER)
        {
            bResult = pValue != NULL;
            if (bReverseCond)
            {
                bResult = !bResult;
            }
        }
        else
        {
            bResult = FALSE;
        }
    }

    return bResult;
}

// PC 0x0044E7A0
void CConversation::RunScript(CGameObject* pObject, const CExoString& sScript)
{
    CVirtualMachine* pVirtualMachine = g_pAppBase->m_pVirtualMachine;
    if (sScript == "")
    {
        return;
    }
    CExoString sScriptName(sScript);
    pVirtualMachine->RunScript(&sScriptName, pObject->GetId().GetId(), TRUE);
}

// PC 0x0044E830
int CConversation::GetStartEntry(CGameObject* pOwner)
{
    for (unsigned long i = 0; i < m_nStartingEntries; i++)
    {
        if (GetObject(pOwner, m_pEntries[m_pStartingEntries[i].m_nIndex].m_nSpeakerIndex, FALSE) &&
            CheckScript(pOwner, m_pStartingEntries[i].m_sActive, m_pStartingEntries[i].m_bReverseCond, m_pStartingEntries[i].m_nDesignerNumber))
        {
            if (m_pEntries[m_pStartingEntries[i].m_nIndex].m_nReplies == 0 && m_oidPlayer != OBJECT_INVALID)
            {
                g_pAppBase->GetCampaign()->EndCutscene(TRUE, FALSE, TRUE);
                SetPlayer(OBJECT_INVALID, 0);
            }
            return m_pStartingEntries[i].m_nIndex;
        }
    }

    return -1;
}

// PC 0x0044E8F0
BOOL CConversation::GetStartEntryOneLiner(CGameObject* pOwner, unsigned long& oidSpeaker, CExoLocString& lsText, CExoString& sVoiceOver, CExoString& sScriptEntry, CExoString& sScript, CConversationAnimation** ppAnimations, unsigned long& nAnimations)
{
    for (unsigned long i = 0; i < m_nStartingEntries; i++)
    {
        CGameObject* pSpeaker = GetObject(pOwner, m_pEntries[m_pStartingEntries[i].m_nIndex].m_nSpeakerIndex, FALSE);
        if (pSpeaker &&
            CheckScript(pOwner, m_pStartingEntries[i].m_sActive, m_pStartingEntries[i].m_bReverseCond, m_pStartingEntries[i].m_nDesignerNumber) &&
            m_pEntries[m_pStartingEntries[i].m_nIndex].m_nReplies == 0)
        {
            oidSpeaker = pSpeaker->GetId().m_nId;
            m_oidSpeaker = oidSpeaker;
            lsText = m_pEntries[m_pStartingEntries[i].m_nIndex].m_lsText;
            sVoiceOver = m_pEntries[m_pStartingEntries[i].m_nIndex].m_sVoiceOver;
            sScriptEntry = m_pEntries[m_pStartingEntries[i].m_nIndex].m_sScriptEntry;
            sScript = m_pEntries[m_pStartingEntries[i].m_nIndex].m_sScript;
            *ppAnimations = m_pEntries[m_pStartingEntries[i].m_nIndex].m_pAnimations;
            nAnimations = m_pEntries[m_pStartingEntries[i].m_nIndex].m_nAnimations;
            return TRUE;
        }
    }

    return FALSE;
}

// PC 0x0044EA60
float CConversation::CalculateTextDuration(const CExoLocString& lsText, unsigned long oidSpeaker, unsigned char nGender, unsigned long nMinimum)
{
    CExoString sText;
    sText = lsText.GetString(nGender);

    CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
    if (pSpeaker)
    {
        CWarTlkTable* pTlkTable = g_pAppBase->GetTlkTable();
        pTlkTable->m_pObject = pSpeaker;
        pTlkTable->m_currentGender = pTlkTable->GetObjectGender();
        pTlkTable->m_bUseObject = TRUE;
        pTlkTable->m_nReserved88 = 0;
        pTlkTable->ParseStrInternal(sText);
    }

    float fDuration = (float)(sText.GetLength() * CONVERSATION_SECONDS_PER_CHAR);
    if (fDuration > 0.0f && (unsigned long)(int)fDuration < nMinimum)
    {
        fDuration = (float)nMinimum;
    }

    return fDuration;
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

// PC 0x0044F290
BOOL CConversation::SendConversationEntry(CGameObject* pOwner, unsigned long nEntry, int bOneLiner)
{
    CExoString sVoiceOver;

    if (nEntry >= m_nEntries)
    {
        EXOWARNING(nEntry == 0xFFFFFFFF, "Bad conversation entry index");
        return FALSE;
    }

    // The speaker and the listener of the entry.
    CGameObject* pSpeaker = GetObject(pOwner, m_pEntries[nEntry].m_nSpeakerIndex, TRUE);
    if (!pSpeaker)
    {
        EXOWARNING(FALSE, "Speaker not found during conversation");
        return FALSE;
    }
    m_oidSpeaker = pSpeaker->GetId().GetId();

    CGameObject* pListener = GetObject(pOwner, m_pEntries[nEntry].m_nListenerIndex, TRUE);
    if (!pListener)
    {
        EXOWARNING(FALSE, "Listener not found during conversation");
        return FALSE;
    }
    m_oidListener = pListener->GetId().GetId();

    // The entry goes to the history of the conversation.
    //
    //
    //
    //
    //
    if (!m_pEntries[nEntry].m_lsText.IsEmpty())
    {
        g_pAppBase->GetCampaign()->AddConversationString(pSpeaker->GetFullName(), m_pEntries[nEntry].m_lsText, m_cResRef);
    }

    if (m_oidPlayer != OBJECT_INVALID)
    {
        // A conversation with the player shows the entry in its panel.
        //
        //
        //
        //
        //
        DisplayConversationEntry(pSpeaker->GetId().GetId(), m_pEntries[nEntry].m_lsText, m_oidLastObject, m_nCurrentPlayerGender);
    }

    //
    //
    //
    //
    //
    m_nCurrentEntry = nEntry;

    // The speaker and the listener face each other.
    //
    //
    //
    //
    //
    if (m_bAutoFace)
    {
        if (!pSpeaker->GetAnimationLocked() && pSpeaker->IsActive())
        {
            pSpeaker->SetLockOrientationToObject(m_oidListener);
        }
        pListener = g_pAppBase->GetCampaign()->GetGameObject(m_oidListener);
        if (!pListener->GetAnimationLocked() && pListener->IsActive())
        {
            pListener->SetLockOrientationToObject(m_oidSpeaker);
        }
    }

    // A speaker without animations of its own stops a looping animation
    // and talks.
    //
    //
    //
    //
    //
    if (m_pEntries[m_nCurrentEntry].m_nAnimations == 0 && pSpeaker->AsCCreature() && pSpeaker->IsActive() &&
        !pSpeaker->GetAnimationLocked())
    {
        CAnimationSystem* pAnimationSystem = g_pAppBase->m_pAnimationSystem;
        EXOASSERT(pAnimationSystem);
        CAnimation* pAnimation = pAnimationSystem->GetCurrentAnimation(pSpeaker);
        if (pAnimation && (pAnimation->m_nFlags & ANIMATION_FLAG_LOOPING))
        {
            pSpeaker->AsCCreature()->SetAnimation(ANIMATION_PROGRAMMERDEFAULTSPEAK, 1.0f, CONVERSATION_ANIMATION_FLAGS, 0.0f, NULL);
        }
    }

    BOOL bSpeakerAnimation = TRUE;
    for (unsigned long i = 0; i < m_pEntries[m_nCurrentEntry].m_nAnimations; i++)
    {
        CGameObject* pObject = GetObject(pOwner, m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nIndex, FALSE);
        if ((pObject != pSpeaker || bSpeakerAnimation) && pObject && pObject->AsCCreature() && pObject->IsActive() &&
            !pObject->GetAnimationLocked())
        {
            if (!pObject->AsCCreature()->GetIsStunnedOrKnockedDown() ||
                pObject->GetId().GetId() == pSpeaker->GetId().m_nId || pObject->GetId().m_nId == pListener->GetId().m_nId)
            {
                if (m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nAnimation != CONVERSATION_ANIMATION_NONE)
                {
                    unsigned short nAnimation = m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nAnimation;
                    if (nAnimation >= CONVERSATION_ANIMATION_OFFSET)
                    {
                        nAnimation -= CONVERSATION_ANIMATION_OFFSET;
                    }
                    CAnimation cAnimation(0, CObjectId(0), ANIMATION_MODE_CONVERSATION);
                    cAnimation.m_nDefaultAnimation = ANIMATION_PROGRAMMERDEFAULTSPEAK;
                    pObject->AsCCreature()->SetAnimation(nAnimation, 1.0f, CONVERSATION_ANIMATION_FLAGS, 0.0f, &cAnimation);
                    pObject->AsCCreature();
                    if (pObject == pSpeaker)
                    {
                        bSpeakerAnimation = FALSE;
                    }
                }

                if (m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nEmotion != CONVERSATION_EMOTION_NONE && pObject->GetAnimBase() &&
                    m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nEmotion != pObject->GetAnimBase()->GetModel(0xFF)->GetEmotionalState())
                {
                    if (m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nAnimation == CONVERSATION_ANIMATION_NONE)
                        pObject->AsCCreature()->SetEmotion((ECreatureEmotions)m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nEmotion, TRUE, 0.0f);
                    else
                        pObject->AsCCreature()->SetEmotion((ECreatureEmotions)m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nEmotion, FALSE, 0.0f);
                }
                else if (m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nEmotion == CONVERSATION_EMOTION_NONE)
                {
                    if (m_pEntries[m_nCurrentEntry].m_pAnimations[i].m_nAnimation == CONVERSATION_ANIMATION_NONE)
                        pObject->AsCCreature()->SetEmotion(CREATURE_EMOTION_NONE, TRUE, 0.0f);
                    else
                        pObject->AsCCreature()->SetEmotion(CREATURE_EMOTION_NONE, FALSE, 0.0f);
                }
            }
        }
    }

    sVoiceOver = m_pEntries[nEntry].m_sVoiceOver;

    float fDuration;
    unsigned long oidSpeaker = pSpeaker->GetId().m_nId;
    if (m_oidPlayer != OBJECT_INVALID)
    {
        m_oidLastEntrySpeaker = oidSpeaker;
        DisplayFloatingText(pSpeaker->GetId().GetId(), m_pEntries[nEntry].m_lsText, m_oidLastObject, m_nCurrentPlayerGender, sVoiceOver, bOneLiner, m_oidLastReplySpeaker, fDuration, FALSE, m_pEntries[nEntry].m_bSkippable, TRUE);
    }
    else
    {
        DisplayFloatingText(oidSpeaker, m_pEntries[nEntry].m_lsText, m_oidLastObject, m_nCurrentPlayerGender, sVoiceOver, bOneLiner, m_oidLastReplySpeaker, fDuration, TRUE, TRUE, TRUE);
    }

    if (g_pAppBase->GetCampaign()->m_pAnimatedCamera && m_oidPlayer != OBJECT_INVALID)
    {
        fDuration = 0.0f;
    }
    if (m_oidPlayer == OBJECT_INVALID && m_pEntries[nEntry].m_nReplies == 0)
    {
        fDuration = 0.0f;
    }

    pOwner->SetConversationDelay(fDuration, pSpeaker->GetId().m_nId);

    if (m_oidPlayer != OBJECT_INVALID)
    {
        RunScript(pOwner, m_pEntries[m_nCurrentEntry].m_sScriptCamEntry);
    }
    RunScript(pOwner, m_pEntries[m_nCurrentEntry].m_sScriptEntry);

    return pOwner->GetCGameObject_AI() ? pOwner->GetCGameObject_AI()->SendConversationReplies() : FALSE;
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

// PC 0x0044FD70
BOOL CConversation::SendConversationReplies(CGameObject* pOwner)
{
    if (m_nCurrentEntry >= m_nEntries)
    {
        EXOWARNING(FALSE, "Bad conversation entry index");
        return FALSE;
    }

    m_oidListener = m_oidSpeaker;
    m_oidSpeaker = m_oidLastObject;

    unsigned long nMaxReplies = m_pEntries[m_nCurrentEntry].m_nReplies + 1;
    CExoLocString* pReplies = new CExoLocString[nMaxReplies];
    unsigned long* pReplyIndices = new unsigned long[nMaxReplies];
    pReplyIndices[0] = (unsigned long)-1;

    RunScript(pOwner, m_pEntries[m_nCurrentEntry].m_sScript);

    if (!pOwner->IsInConversation())
    {
        delete[] pReplyIndices;
        delete[] pReplies;
        return FALSE;
    }

    int nConversationNumber = m_nConversationNumber;
    unsigned long nReplies = 1;
    for (unsigned long i = 0; i < m_pEntries[m_nCurrentEntry].m_nReplies; i++)
    {
        if (CheckScript(pOwner, m_pEntries[m_nCurrentEntry].m_pReplies[i].m_sActive, m_pEntries[m_nCurrentEntry].m_pReplies[i].m_bReverseCond, m_pEntries[m_nCurrentEntry].m_pReplies[i].m_nDesignerNumber))
        {
            pReplies[nReplies] = m_pReplies[m_pEntries[m_nCurrentEntry].m_pReplies[i].m_nIndex].m_lsText;
            pReplyIndices[nReplies++] = i;
        }
    }
    m_nConversationNumber = nConversationNumber;

    BOOL bNoReplies = nReplies == 1 || (nReplies == 2 && pReplies[1].m_dwStringRef == STRREF_INVALID && pReplies[1].m_sString.IsEmpty());
    BOOL bResult;
    if (m_oidPlayer != OBJECT_INVALID && !bNoReplies)
    {
        if (m_bAutoFace)
        {
            CGameObject* pObject = g_pAppBase->GetCampaign()->GetGameObject(m_oidSpeaker);
            if (pObject && !pObject->GetAnimationLocked() && pObject->IsActive())
            {
                pObject->SetLockOrientationToObject(m_oidListener);
            }
            CGameObject* pListener = g_pAppBase->GetCampaign()->GetGameObject(m_oidListener);
            if (pListener && !pListener->GetAnimationLocked() && pListener->IsActive())
            {
                pListener->SetLockOrientationToObject(m_oidSpeaker);
            }
        }

        RunScript(pOwner, m_pEntries[m_nCurrentEntry].m_sScriptCamReplies);

        if (nReplies > 1)
        {
            if (nReplies == 2 &&
                m_pReplies[m_pEntries[m_nCurrentEntry].m_pReplies[pReplyIndices[1]].m_nIndex].m_nEntries == 0 &&
                m_pReplies[m_pEntries[m_nCurrentEntry].m_pReplies[pReplyIndices[1]].m_nIndex].m_sScript.IsEmpty())
            {
                m_bEndOfConversation = TRUE;
            }
            bResult = TRUE;
            DisplayConversationReplies(pReplies + 1, pReplyIndices + 1, nReplies - 1, m_oidLastObject);
        }
        else
        {
            m_bEndOfConversation = TRUE;
            bResult = TRUE;
            DisplayConversationReplies(pReplies, pReplyIndices, 1, m_oidLastObject);
        }
    }
    else if (nReplies > 1)
    {
        if (nReplies == 2 && m_pReplies[m_pEntries[m_nCurrentEntry].m_pReplies[pReplyIndices[1]].m_nIndex].m_nEntries == 0)
        {
            m_bEndOfConversation = TRUE;
        }
        bResult = pOwner->ReplyConversation(m_oidPlayer != OBJECT_INVALID, pReplyIndices[1], FALSE, m_nCurrentEntry);
    }
    else
    {
        m_bEndOfConversation = TRUE;
        bResult = pOwner->ReplyConversation(m_oidPlayer != OBJECT_INVALID, pReplyIndices[0], FALSE, m_nCurrentEntry);
    }

    delete[] pReplyIndices;
    delete[] pReplies;
    return bResult;
}

// PC 0x0044EBA0
BOOL CConversation::HandleReply(int bPlayer, CGameObject* pOwner, unsigned long nReply, int bEscape, unsigned long nEntry)
{
    if (!bEscape && nEntry != m_nCurrentEntry)
    {
        return TRUE;
    }

    if (bPlayer)
    {
        if (bEscape)
        {
            CGameObject* pPlayer = g_pAppBase->GetCampaign()->GetGameObject(m_oidPlayer);
            if (pPlayer)
            {
                pPlayer->StopConversation();
            }
            return TRUE;
        }
        m_oidLastObject = m_oidPlayer;
        m_nCurrentPlayerGender = m_nPlayerGender;
    }
    if (nReply >= m_pEntries[m_nCurrentEntry].m_nReplies)
    {
        return FALSE;
    }

    CGameObject* pPlayer = g_pAppBase->GetCampaign()->GetGameObject(m_oidLastObject);
    if (!pPlayer)
    {
        return FALSE;
    }
    unsigned long nReplyIndex = m_pEntries[m_nCurrentEntry].m_pReplies[nReply].m_nIndex;
    m_nConversationNumber = m_pEntries[m_nCurrentEntry].m_pReplies[nReply].m_nDesignerNumber;
    if (m_oidPlayer != OBJECT_INVALID)
    {
        m_oidLastReplySpeaker = m_oidLastObject;
    }

    pOwner->SetConversationDelay(0.0f, OBJECT_INVALID);

    if (m_pReplies[nReplyIndex].m_lsText.m_dwStringRef != STRREF_INVALID || !m_pReplies[nReplyIndex].m_lsText.m_sString.IsEmpty())
    {
        g_pAppBase->GetCampaign()->AddConversationString(pPlayer->GetFullName(), m_pReplies[nReplyIndex].m_lsText, m_cResRef);
    }

    RunScript(pOwner, m_pReplies[nReplyIndex].m_sScript);

    if (!pOwner->IsInConversation())
    {
        return FALSE;
    }

    for (unsigned long i = 0; i < m_pReplies[nReplyIndex].m_nEntries; i++)
    {
        if (GetObject(pOwner, m_pEntries[m_pReplies[nReplyIndex].m_pEntries[i].m_nIndex].m_nSpeakerIndex, TRUE) &&
            CheckScript(pOwner, m_pReplies[nReplyIndex].m_pEntries[i].m_sActive, m_pReplies[nReplyIndex].m_pEntries[i].m_bReverseCond, m_pReplies[nReplyIndex].m_pEntries[i].m_nDesignerNumber))
        {
            return pOwner->SendConversationEntry(m_pReplies[nReplyIndex].m_pEntries[i].m_nIndex, FALSE);
        }
    }

    m_bEndOfConversation = TRUE;
    return FALSE;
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

// PC 0x0044EE20
void CConversation::DisplayConversationEntry(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender)
{
    EXOASSERTMSG(g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY) || g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY), "Conversation Panels were not found! You probably forgot to call StartCutscene() along with a ResumeConversation()!");
    g_pAppBase->GetGuiManager()->GetConversationEntry()->SetEntry(lsText, oidListener, nGender);
    CPanelConversationEntry* pEntry = (CPanelConversationEntry*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
    pEntry->m_lbEntry.m_bEnabled = FALSE;
    pEntry->ResizePanel(0.0f);
    g_pAppBase->GetGuiManager()->GetConversationReply()->SetEntry(g_pAppBase->GetGuiManager()->GetConversationEntry()->GetEntryText(), m_oidConversationOwner);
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

// PC 0x0044F8E0
void CConversation::DisplayConversationReplies(const CExoLocString* pReplies, const unsigned long* pReplyIndices, unsigned long nReplies, unsigned long oidPlayer)
{
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY))
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONVERSATION_ENTRY, 0);
    }
    if (!g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY))
    {
        g_pAppBase->GetGuiManager()->NewPanel(PANEL_CONVERSATION_REPLY, 0);
    }
    CGuiManager::m_MouseInfo.ShowMouseCursor();
    ModifyNonConversationGUIs(FALSE);

    EXOASSERTMSG(g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY) && g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY), "Conversation Panels were not found! You probably called EndCutscene() too many times!");
    CPanelConversationEntry* pEntry = (CPanelConversationEntry*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_ENTRY);
    pEntry->m_lbEntry.m_bEnabled = TRUE;
    pEntry->ResizePanel(0.0f);
    CPanelConversationReply* pReply = (CPanelConversationReply*)g_pAppBase->GetGuiManager()->GetPanel(PANEL_CONVERSATION_REPLY);
    pReply->SetReplies(pReplies, pReplyIndices, nReplies, oidPlayer, m_oidConversationOwner, m_nCurrentEntry, m_bEndOfConversation);
}

// PC 0x0044EF40
void CConversation::DisplayFloatingText(unsigned long oidSpeaker, const CExoLocString& lsText, unsigned long oidListener, unsigned char nGender, const CExoString& sSound, int bQueue, unsigned long oidLastSpeaker, float& fDuration, int bBark, int bSkippable, int bClear)
{
    CGameObject* pSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidSpeaker);
    if (pSpeaker)
    {
        pSpeaker->DisplayFloatingText(lsText, oidListener, nGender, sSound, bQueue, fDuration, bBark, TRUE, bSkippable, TRUE, bClear);
    }

    CGameObject* pLastSpeaker = g_pAppBase->GetCampaign()->GetGameObject(oidLastSpeaker);
    if (pLastSpeaker)
    {
        float fLastDuration = 0.0f;
        pLastSpeaker->DisplayFloatingText(CExoLocString(), OBJECT_INVALID, 0, "", FALSE, fLastDuration, TRUE, TRUE, TRUE, TRUE, FALSE);
    }
}

// PC 0x0044F070
void CConversation::ModifyNonConversationGUIs(int bVisible)
{
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_AREA_MINI_MAP)->SetVisible(bVisible);
    }
    if (g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH))
    {
        g_pAppBase->GetGuiManager()->GetPanel(PANEL_COMBAT_HEALTH)->SetVisible(bVisible);
    }
}

// PC 0x0044F0E0
void CConversation::SetPlayerReplyEmotion(unsigned long nReply)
{
    unsigned long nIndex = m_pEntries[m_nCurrentEntry].m_pReplies[nReply].m_nIndex;
    g_pAppBase->GetCampaign()->GetPlayerCreature()->SetEmotion((ECreatureEmotions)m_pReplies[nIndex].m_nEmotion, TRUE, 0.25f);
}

// PC 0x0044F140
void CConversation::SetPlayerReplyAnimation(unsigned long nReply)
{
    unsigned short nAnimation = m_pReplies[m_pEntries[m_nCurrentEntry].m_pReplies[nReply].m_nIndex].m_nAnimation;
    if (nAnimation >= CONVERSATION_ANIMATION_OFFSET)
    {
        nAnimation -= CONVERSATION_ANIMATION_OFFSET;
    }

    if (m_pReplies[m_pEntries[m_nCurrentEntry].m_pReplies[nReply].m_nIndex].m_nAnimation == CONVERSATION_ANIMATION_NONE)
    {
        g_pAppBase->GetCampaign()->GetPlayerCreature()->AsCCreature()->SetAnimation(ANIMATION_PROGRAMMERDEFAULTSPEAK, 1.0f, CONVERSATION_ANIMATION_FLAGS, 0.0f, NULL);
    }
    else if (g_pAppBase->GetCampaign()->GetPlayerCreature()->AsCCreature()->GetControllerAnimation() != nAnimation)
    {
        CAnimation cAnimation(0, CObjectId(0), ANIMATION_MODE_CONVERSATION);
        cAnimation.m_nDefaultAnimation = ANIMATION_PROGRAMMERDEFAULTSPEAK;
        g_pAppBase->GetCampaign()->GetPlayerCreature()->AsCCreature()->SetAnimation(nAnimation, 1.0f, CONVERSATION_ANIMATION_FLAGS, 0.0f, &cAnimation);
    }
}
