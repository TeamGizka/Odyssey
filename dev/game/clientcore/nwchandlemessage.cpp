#include <stdio.h>
#include <stdlib.h>
#include "guiingame.h"
#include "nwfeat.h"
#include "swmain.h"
#include "swparty.h"

#include "exobase.h"
#include "appmanager.h"
#include "exotlktable.h"
#include "nwtlktable.h"
#include "clientexoapp.h"
#include "nwmessage.h"
#include "aurcamera.h"
#include "clientoptions.h"
#include "nwcsoundobject.h"
#include "gameobjectarray.h"
#include "clientaimaster.h"
#include "nwcambientsound.h"
#include "nwcarea.h"
#include "nwcmappin.h"
#include "nwcmodule.h"
#include "nwcareaofeffectobject.h"
#include "nwcjournal.h"
#include "nwcitem.h"
#include "nwctrigger.h"
#include "nwcplaceable.h"
#include "nwcdoor.h"
#include "nwcprojectile.h"
#include "nwsobject.h"
#include "nwsitem.h"
#include "nwsplayer.h"
#include "swguiingame.h"
#include "swguicustompanel.h"
#include "nwccreature.h"
#include "nwrules.h"
#include "nwitem.h"
#include "nwcanimbase.h"
#include "clientexoappinternal.h"
#include "swguistore.h"
#include "nwccreaturestats.h"
#include "soundset.h"
#include "gameobjectarray.h"
#include "netlayer.h"
#include "nwcanimbase.h"
#include "serverexoapp.h"
#include "nwsplaceable.h"
#include "nwsdoor.h"
#include "twodimarrays.h"
#include "twodimarray.h"
#include "nwspell.h"
#include "nwcspellvisual.h"
#include "nwccreatureappearance.h"
#include "nwscript.h"
#include "nwreentrantserver.h"
#include "serverinfo.h"
#include "partytables.h"
#include "nwscreature.h"

#define NWCHANDLEMESSAGE_DEBUG 0

#define STRREF_CC_HIT 1371
#define STRREF_CC_MISS 1373
#define STRREF_CC_CRITICAL_HIT 1390
#define STRREF_CC_SUCCESS 1392
#define STRREF_CC_FAILURE 1393

int enablemodelrequest = 1;
BOOL g_bLogConversations = FALSE;
// PC 0x0069FDB0 GOG 0x0069FB90 Xbox 0x0006FFA0
void CSWCProjectile::SetDesiredPosition(const Vector& vPosition)
{
    m_vDesiredPosition = vPosition;
}
// PC 0x0069FDD0 GOG 0x0069FBB0 Xbox 0x0006FFC0
void CSWCProjectile::SetSourcePosition(const Vector& vPosition)
{
    m_vSourcePosition = vPosition;
}
// PC 0x0069FDF0 GOG 0x0069FBD0 Xbox 0x0006FFE0
CSWCPlayer::CSWCPlayer(unsigned long nPlayerId)
    : m_sPlayerName(),
      m_cPrimaryPCPortrait(),
      m_sPrimaryPCName()
{
    m_nPlayerId = nPlayerId;
    m_nLanguage = 0;
    m_nPrimaryPCPortraitId = -1;
}
// PC 0x0069FE60 GOG 0x0069FC40 Xbox 0x00070020
CSWCMessage::CSWCMessage()
{
}
// PC 0x0069FE80 GOG 0x0069FC60 Xbox 0x00070040
CSWCMessage::~CSWCMessage()
{
}
// PC 0x006A98F0 GOG 0x006A96D0 Xbox 0x00078C50
int CSWCMessage::HandleServerToPlayerChat(unsigned char nMinor)
{
    if (NWCHANDLEMESSAGE_DEBUG)
    {
        HandleServerToPlayerSetCustomToken(nMinor);
    }
    Vector vPosition;
    CExoString sMessage;
    CExoString sBubbleMessage;
    CResRef cVoice;
    CResRef cLip;
    CExoString sPrefix;
    CExoString sSpeakerName;
    STR_RES strRes;
    CSWCCreature* pCreature = NULL;
    CSWCObject* pObject = NULL;
    CGameObject* pGameObject = NULL;
    float fDuration = 0.0f;
    CClientExoApp* pClientApp = g_pAppManager->GetClientExoApp();
    unsigned long oidSpeaker = OBJECT_INVALID;
    BOOL bShowBubble = TRUE;
    BOOL bAllowMissingObject = FALSE;
    float fScale;
    char szPlayerId[16];

    if (MessageReadOverflow(1))
        return 0;

    if (nMinor != CHAT_SERVER_TELL && nMinor != CHAT_SERVER_STRREF)
        oidSpeaker = ReadOBJECTIDClient();
    else if (nMinor == CHAT_SERVER_STRREF)
        oidSpeaker = ReadOBJECTIDClient();

    if (nMinor == CHAT_MULTILANG_LISTED_RECIPIENT || nMinor == CHAT_MULTILANG)
    {
        fScale = 0.75f;
        bAllowMissingObject = TRUE;
        unsigned long oidTokenObject = ReadOBJECTIDClient();
        sMessage = ReadCExoLocStringClient(cLip, &fDuration);
        cVoice = ReadCResRef(16);
        if (!cVoice.IsValid())
            cVoice = cLip;
        unsigned long oidSoundObject = ReadOBJECTIDClient();
        CGameObject* pSoundObject = pClientApp->GetGameObject(oidSoundObject);
        if (pSoundObject != NULL && pSoundObject->AsSWCObject() != NULL)
        {
            pObject = pSoundObject->AsSWCObject();
            if (pObject->m_pVocalization != NULL &&
                pObject->m_nVocalizationFlag != 0)
                pObject->m_pVocalization->Stop();
        }
        BOOL bSuppressEmpty = ReadINT(32);
        if (sMessage == "" && bSuppressEmpty == TRUE)
            return 1;
        pGameObject = pClientApp->GetGameObject(oidTokenObject);
        sBubbleMessage = sMessage;
        g_pSWTlkTable->ParseStr(sBubbleMessage, pGameObject, 0, 1);
        g_pSWTlkTable->ParseStr(sMessage, pGameObject, 0, 0);
    }
    else
    {
        fScale = 1.0f;
        if (nMinor == CHAT_STRREF_TALK || nMinor == CHAT_STRREF_SHOUT ||
            nMinor == CHAT_STRREF_WHISPER || nMinor == CHAT_SERVER_STRREF)
        {
            STR_RES strMessage;
            unsigned long nStrRef = ReadDWORD(32);
            if (nStrRef != -1 &&
                g_pTlkTable->Fetch(nStrRef, strMessage, CTlkTable::GENDER_MALE))
                sMessage = strMessage.m_sString;
            sMessage == "";
        }
        else
            sMessage = ReadCExoString(32);
        sBubbleMessage = sMessage;
    }

    sPrefix = "";
    if (nMinor == CHAT_SHOUT || nMinor == CHAT_TELL || nMinor == CHAT_PARTY)
    {
        bAllowMissingObject = TRUE;
        ReadFLOAT(1.0f, 32);
        ReadFLOAT(1.0f, 32);
        ReadFLOAT(1.0f, 32);
        sPrefix = ReadCExoLocStringClient(CResRef(), NULL);
        sPrefix = sPrefix + " " + ReadCExoLocStringClient(CResRef(), NULL);
    }
    if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        return 0;

    if (nMinor != CHAT_SERVER_TELL && nMinor != CHAT_SERVER_STRREF)
    {
        pGameObject = pClientApp->GetGameObject(oidSpeaker);
        if (pGameObject == NULL && !bAllowMissingObject)
            return 0;
    }
    if (pGameObject != NULL)
    {
        pCreature = pGameObject->AsSWCCreature();
        pObject = pGameObject->AsSWCObject();
        if (pCreature == NULL && pObject == NULL && !bAllowMissingObject)
            return 0;
    }
    CSWCPlayer* pPlayer = g_pAppManager->GetClientExoApp()
        ->GetPlayerByGameObjectID(oidSpeaker);
    if (sPrefix == "" && nMinor != CHAT_SERVER_TELL &&
        nMinor != CHAT_SERVER_STRREF)
    {
        if (pCreature != NULL)
            sPrefix = pCreature->GetStats()->m_sFirstName;
        else if (pObject == NULL ||
            !g_pAppManager->GetClientExoApp()->GetObjectName(pObject->GetId(), sPrefix))
        {
            STR_RES strUnknownSpeaker;

            g_pTlkTable->Fetch(1360, strUnknownSpeaker, CTlkTable::GENDER_MALE);
            sPrefix = strUnknownSpeaker.m_sString;
        }
    }
    CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pGui == NULL)
        return 0;
    if (!pGui->m_bItemCreateMenuAvailable)
        return 0;
    sSpeakerName = sPrefix;
    sPrefix = sPrefix;
    unsigned long nMessageMask;
    switch (nMinor)
    {
    case CHAT_MULTILANG_LISTED_RECIPIENT:
        bShowBubble = FALSE;
    case CHAT_TALK:
    case CHAT_STRREF_TALK:
    case CHAT_MULTILANG:
        sPrefix = sPrefix + ": ";
        nMessageMask = CGuiInGame::MESSAGE_MASK_CHAT_TALK;
        break;
    case CHAT_SHOUT:
    case CHAT_STRREF_SHOUT:
        g_pTlkTable->Fetch(0, strRes, CTlkTable::GENDER_MALE);
        sPrefix = sPrefix + ": " + strRes.m_sString.CStr();
        nMessageMask = CGuiInGame::MESSAGE_MASK_CHAT_SHOUT;
        break;
    case CHAT_WHISPER:
    case CHAT_STRREF_WHISPER:
        g_pTlkTable->Fetch(0, strRes, CTlkTable::GENDER_MALE);
        sPrefix = sPrefix + ": " + strRes.m_sString.CStr();
        nMessageMask = CGuiInGame::MESSAGE_MASK_CHAT_WHISPER;
        break;
    case CHAT_TELL:
        g_pTlkTable->Fetch(0, strRes, CTlkTable::GENDER_MALE);
        sPrefix = sPrefix + ": " + strRes.m_sString.CStr();
        nMessageMask = CGuiInGame::MESSAGE_MASK_CHAT_TELL;
        break;
    case CHAT_SERVER_TELL:
    case CHAT_SERVER_STRREF:
        return 1;
    case CHAT_PARTY:
        g_pTlkTable->Fetch(0, strRes, CTlkTable::GENDER_MALE);
        sPrefix = sPrefix + ": " + strRes.m_sString.CStr();
        nMessageMask = CGuiInGame::MESSAGE_MASK_CHAT_PARTY;
        break;
    case CHAT_SOUND:
        break;
    default:
        return 0;
    }

    if (pObject != NULL)
    {
        vPosition = pObject->m_vPosition;
        vPosition.m_fZ += 2.0f;
    }
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (pModule == NULL)
        return 0;
    CAurCamera* pCamera = pModule->m_pModuleCamera;
    if (pCamera == NULL)
        return 0;
    vPosition = pCamera->MapToScreen(vPosition, false);
    if (cVoice.IsValid())
    {
        if (pObject != NULL)
        {
            pObject->NewVocalization(cVoice, 1);
            if (pObject->m_pVocalization != NULL)
            {
                pObject->m_pVocalization->Set3D(0);
                pObject->m_pVocalization->SetPosition(pObject->m_vPosition, 0.0f);
                if (pCreature != NULL &&
                    g_pAppManager->GetClientExoApp()->GetPlayerCreature() == pCreature)
                    pObject->m_pVocalization->SetPriorityGroup(
                        CExoStreamingSoundSource::PRIORITY_GROUP_PLAYER_VOICE);
                else
                    pObject->m_pVocalization->SetPriorityGroup(
                        CExoStreamingSoundSource::PRIORITY_GROUP_DIALOG_VOICE);
                pObject->m_pVocalization->Play();
                pObject->LipSync(cVoice);
            }
        }
    }
    if (pObject != NULL)
        pGui->m_oidDialogSoundObject = pObject->GetId();

    if (nMinor == CHAT_SOUND)
    {
        if (pObject != NULL)
        {
            CResRef cSound(sMessage);
            g_pExoSound->Play3DOneShotSound(cSound,
                pObject->m_vPosition, 0.0f, CExoSound::PRIORITY_GROUP_CHAT_SOUND,
                0, 0, 0.0f, 0.0f);
        }
        else
        {
            CResRef cSound(sMessage);
            g_pExoSound->PlayOneShotSound(cSound,
                CExoSound::PRIORITY_GROUP_CHAT_SOUND, 0, 0, 0.0f, 0.0f);
        }
    }
    else
    {
        if (g_bLogConversations)
        {
            if (pPlayer != NULL)
            {
                if (pCreature != NULL)
                    pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
                else if (pObject != NULL)
                {
                    if (pObject->GetPortrait(1).GetResRef()[0] == 0)
                        pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
                    else
                        pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
                }
                else
                    pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
            }
            else if (pCreature != NULL)
                pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
            else if (pObject != NULL)
            {
                if (pObject->GetPortrait(1).GetResRef()[0] == 0)
                    pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
                else
                    pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
            }
            else
                pGui->AppendToMsgBuffer(sPrefix + sMessage, nMessageMask, 0);
        }
        if (bShowBubble)
        {
            CSWCCreature* pPlayerCreature = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
            if (pPlayerCreature != NULL && pPlayer != NULL)
            {
                CSWCPlayer* pLocalPlayer = g_pAppManager->GetClientExoApp()
                    ->GetPlayerByGameObjectID(pPlayerCreature->GetId());
                sPrefix = "";
                if (pLocalPlayer == NULL || pPlayer->GetPlayerId() != pLocalPlayer->GetPlayerId())
                {
                    sprintf(szPlayerId, "%u", pPlayer->GetPlayerId());
                    sPrefix = "[";
                    sPrefix = sPrefix + sSpeakerName;
                    sPrefix = sPrefix + "]: ";
                }
            }
            if (pObject != NULL)
            {
                int nObjectType = pObject->m_nObjectType;
                switch (nObjectType)
                {
                case SW_OBJECT_TYPE_TRIGGER:
                case SW_OBJECT_TYPE_PLACEABLE:
                case SW_OBJECT_TYPE_DOOR:
                    sPrefix = CExoString("[") + sSpeakerName + "]: ";
                    break;
                default:
                    sPrefix = "";
                    break;
                }
                pObject->SetPopUpBubbleText(sPrefix + sBubbleMessage, 1, fScale, fDuration);
                pObject->m_nIdleDay = 1;
            }
        }
    }
    return 1;
}

// Dead code: not in the PC executable
int CSWCMessage::HandleServerToPlayerQuickChat(unsigned char nMinor)
{
    return 1;
}
// PC 0x006AAA60 GOG 0x006AA840 Xbox 0x00079A60
BOOL CSWCMessage::HandleServerToPlayerCreatureUpdate_Appearance()
{

    CExoString sFirstName;
    CExoString sLastName;
    unsigned long oidObject = ReadOBJECTIDClient();
    unsigned short nUpdateMask = ReadWORD(16);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidObject);
    if (pCreature == NULL)
    {
        return FALSE;
    }
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (pModule == NULL)
    {
        return FALSE;
    }
    CSWCArea* pArea = pModule->m_pArea;
    if (pArea == NULL)
    {
        return FALSE;
    }

    if (nUpdateMask & 0x400)
    {
        sFirstName = ReadCExoLocStringClient(CResRef(), NULL);
        sLastName = ReadCExoLocStringClient(CResRef(), NULL);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        pCreature->SetName(sFirstName, sLastName);
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    CCAppearanceInfo sAppearance = *pCreature->GetAppearance();
    BOOL bReAttach = FALSE;
    unsigned char nPartMask = 0;
    if (nUpdateMask & 0x1)
    {
        unsigned short nAppearance = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (nAppearance != sAppearance.m_nAppearance)
        {
            if (pCreature->m_pLoopingSound != NULL)
            {
                pCreature->DeleteLoopingCreatureSound();
            }
            int nSoundAppType;
            g_pRules->Get2DArrays()->GetAppearance()->GetINTEntry(
                nAppearance, "soundapptype", &nSoundAppType);
            CExoString sLooping;
            if (g_pRules->Get2DArrays()->GetAppearanceSounds()->GetCExoStringEntry(
                    nSoundAppType, "Looping", &sLooping))
            {
                pCreature->SetNewLoopingCreatureSound(sLooping);
            }
        }
        sAppearance.m_nAppearance = nAppearance;
    }
    if (nUpdateMask & 0x2)
    {
        sAppearance.m_nHeadVariation = ReadBYTE(8);
    }
    if (nUpdateMask & 0x4)
    {
        sAppearance.m_nGender = ReadBYTE(8);
    }
    if (nUpdateMask & 0x80)
    {
        sAppearance.m_nHead = ReadBYTE(8);
    }
    if (nUpdateMask & 0x4000)
    {
        sAppearance.m_bUseBackupHead = ReadBOOL();
    }
    if (nUpdateMask & 0x8000)
    {
        sAppearance.m_nHeadOverride = ReadBYTE(8);
    }
    if (nUpdateMask & 0x800)
    {
        sAppearance.m_nTail = ReadBYTE(8);
    }
    if (nUpdateMask & 0x1000)
    {
        sAppearance.m_nWing = ReadBYTE(8);
    }
    if (nUpdateMask & 0x8)
    {
        sAppearance.m_nColorSkin = ReadBYTE(8);
    }
    if (nUpdateMask & 0x10)
    {
        sAppearance.m_nColorHair = ReadBYTE(8);
    }
    if (nUpdateMask & 0x20)
    {
        sAppearance.m_nColorTattoo1 = ReadBYTE(8);
    }
    if (nUpdateMask & 0x40)
    {
        sAppearance.m_nColorTattoo2 = ReadBYTE(8);
    }
    if (nUpdateMask & 0x2000)
    {
        pCreature->SetSoundSet(ReadWORD(16));
    }

    CSWCCreatureAppearance* pAppearance = pCreature->GetAppearance();
    unsigned short nCurrentAppearance = pAppearance->m_nAppearance;
    if (sAppearance.m_nAppearance != nCurrentAppearance ||
        sAppearance.m_nHeadVariation != pAppearance->m_nHeadVariation ||
        sAppearance.m_nGender != pAppearance->m_nGender)
    {
        nPartMask = 0xEF;
        bReAttach = TRUE;
    }
    if (sAppearance.m_nHead != pAppearance->m_nHead ||
        sAppearance.m_nHeadOverride != pAppearance->m_nHeadOverride ||
        sAppearance.m_bUseBackupHead != pAppearance->m_bUseBackupHead)
    {
        nPartMask |= CSWCCreature::APPEARANCE_PART_HEAD;
    }
    if (sAppearance.m_nTail != pAppearance->m_nTail)
    {
        nPartMask |= CSWCCreature::APPEARANCE_PART_TAIL;
    }
    if (sAppearance.m_nWing != pAppearance->m_nWing)
    {
        nPartMask |= CSWCCreature::APPEARANCE_PART_WING;
    }

    BOOL bHasModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, 0) != NULL;
    CSWCItem* pLeftItem = NULL;
    CSWCItem* pRightItem = NULL;
    BOOL bLeftChanged = FALSE;
    BOOL bRightChanged = FALSE;
    BOOL bLeftLastInstant = FALSE;
    BOOL bRightLastInstant = FALSE;
    if (nUpdateMask & 0x200)
    {
        unsigned char nItems = ReadBYTE(8);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        for (unsigned char nItem = 0; nItem < nItems; nItem++)
        {
            unsigned char nAction = ReadCHAR(8);
            oidObject = ReadOBJECTIDClient();
            unsigned long nSlot = ReadDWORD(32);
            if (nSlot == INVENTORY_SLOT_RIGHTHAND)
            {
                bRightLastInstant = ReadBOOL();
            }
            else if (nSlot == INVENTORY_SLOT_LEFTHAND)
            {
                bLeftLastInstant = ReadBOOL();
            }
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }

            if (nAction == 'A')
            {
                unsigned long nBaseItem;
                unsigned char nModelVariation;
                unsigned char nBodyVariation;
                unsigned char nTextureVariation;
                HandleServerToPlayerItemAppearance(&nBaseItem, &nModelVariation,
                                                  &nBodyVariation, &nTextureVariation);
                CSWCItem* pItem =
                    g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidObject);
                if (pItem == NULL)
                {
                    if (sAppearance.m_nGender == CCAppearanceInfo::GENDER_MALE)
                    {
                        pItem = CreateItem(nBaseItem, nModelVariation, 'M');
                    }
                    else
                    {
                        pItem = CreateItem(nBaseItem, nModelVariation, 'F');
                    }
                    if (pItem == NULL)
                    {
                        continue;
                    }
                    pItem->SetId(oidObject);
                    if (pObjectArray->AddExternalObject(oidObject, (CGameObject*)(CSWCObject*)pItem, 1) !=
                        CGameObjectArray::SUCCESS)
                    {
                        continue;
                    }
                }
                else if (g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType()) == NULL)
                {
                    continue;
                }
                HandleServerToPlayerActiveItemProperties(oidObject);
                CSWBaseItem* pBaseItem =
                    g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType());
                if (pBaseItem->m_nModelType == BASEITEM_MODEL_TYPE_BODY_VARIATION)
                {
                    sAppearance.m_nBodyVariation = nBodyVariation;
                    sAppearance.m_nTextureVar = nTextureVariation;
                }
                bool bShowHeadModel = true;
                CSWSCreature* pServerCreature = pCreature->GetServerCreature();
                if (pServerCreature != NULL)
                {
                    CExoString& sTag = pServerCreature->GetTag();
                    if (sTag.CompareNoCase("kreia") || sTag.CompareNoCase("visasmarr") ||
                        (sTag.CompareNoCase("handmaiden") && sAppearance.m_nAppearance == 454))
                    {
                        bShowHeadModel = false;
                    }
                }
                if (nSlot == INVENTORY_SLOT_HEAD || nSlot == INVENTORY_SLOT_RIGHTHAND ||
                    nSlot == INVENTORY_SLOT_LEFTHAND)
                {
                    if (pItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, 1) == NULL)
                    {
                        if (nSlot != INVENTORY_SLOT_HEAD || bShowHeadModel)
                        {
                            pItem->LoadModel(pItem->m_cModelResRef,
                                             CSWCAnimBase::MODEL_SLOT_MAIN, 0);
                            if (pBaseItem->m_nPartEnvMap == 1)
                            {
                                CResRef cEnvMap("default");
                                pItem->SetEnvMap(CSWCAnimBase::MODEL_SLOT_MAIN, 1, cEnvMap);
                            }
                        }
                    }
                    else if (nSlot == INVENTORY_SLOT_HEAD && !bShowHeadModel)
                    {
                        CResRef cEnvMap("DEFAULT");
                        pItem->SetEnvMap(CSWCAnimBase::MODEL_SLOT_MAIN, 0, 1, cEnvMap);
                        pItem->UnloadModel(CSWCAnimBase::MODEL_SLOT_MAIN);
                    }
                }
                CAurScene* pScene = pArea->m_pScene;
                pItem->AttachToScene(pScene);
                if (nSlot == INVENTORY_SLOT_ARMOUR)
                {
                    pItem->AttachToScene(NULL);
                    pCreature->GetArmourClass();
                    sAppearance.m_bUseBodyVariation = 1;
                    sAppearance.m_anArmorModelPart[0] = pItem->m_anArmorModelPart[0];
                    sAppearance.m_anArmorModelPart[1] = pItem->m_anArmorModelPart[1];
                    sAppearance.m_anArmorModelPart[2] = pItem->m_anArmorModelPart[2];
                    sAppearance.m_anArmorModelPart[3] = pItem->m_anArmorModelPart[3];
                    sAppearance.m_anArmorModelPart[4] = pItem->m_anArmorModelPart[4];
                    sAppearance.m_anArmorModelPart[5] = pItem->m_anArmorModelPart[5];
                    nPartMask |= CSWCCreature::APPEARANCE_PART_BODY;
                    pCreature->EquipToInventorySlot(INVENTORY_SLOT_ARMOUR, pItem, 0);
                }
                else if (nSlot == INVENTORY_SLOT_HEAD)
                {
                    pItem->AttachToScene(NULL);
                    sAppearance.m_oidHeadItem = oidObject;
                    nPartMask |= CSWCCreature::APPEARANCE_PART_HEAD;
                    pCreature->EquipToInventorySlot(INVENTORY_SLOT_HEAD, pItem, 0);
                }
                else if (nSlot == INVENTORY_SLOT_LEFTHAND ||
                         nSlot == INVENTORY_SLOT_RIGHTHAND)
                {
                    if (nSlot == INVENTORY_SLOT_LEFTHAND)
                    {
                        pLeftItem = pItem;
                        bLeftChanged = TRUE;
                    }
                    else if (nSlot == INVENTORY_SLOT_RIGHTHAND)
                    {
                        pRightItem = pItem;
                        bRightChanged = TRUE;
                    }
                }
            }
            else if (nAction == 'D')
            {
                if (nSlot == INVENTORY_SLOT_ARMOUR)
                {
                    memset(sAppearance.m_anArmorModelPart, 0,
                           sizeof(sAppearance.m_anArmorModelPart));
                    pCreature->GetArmourClass();
                    sAppearance.m_bUseBodyVariation = 0;
                    sAppearance.m_nBodyVariation = 0;
                    nPartMask |= CSWCCreature::APPEARANCE_PART_BODY;
                }
                else if (nSlot == INVENTORY_SLOT_HEAD)
                {
                    sAppearance.m_oidHeadItem = CGameObjectArray::INVALIDOBJID;
                    nPartMask |= CSWCCreature::APPEARANCE_PART_HEAD;
                }
                else if (nSlot == INVENTORY_SLOT_LEFTHAND)
                {
                    pLeftItem = NULL;
                    bLeftChanged = TRUE;
                }
                else if (nSlot == INVENTORY_SLOT_RIGHTHAND)
                {
                    pRightItem = NULL;
                    bRightChanged = TRUE;
                }
                if (nSlot != INVENTORY_SLOT_LEFTHAND && nSlot != INVENTORY_SLOT_RIGHTHAND)
                {
                    pCreature->EquipToInventorySlot(nSlot, NULL, 0);
                }
            }
        }
    }

    if (nPartMask != 0)
    {
        if (enablemodelrequest)
        {
            if (g_pAppManager->GetClientExoApp()->GetAreaNotReadyToDisplay())
            {
                if (!pCreature->SetAppearance(&sAppearance, 0xEF,
                                              !bLeftChanged && !bRightChanged))
                {
                    EXOXBOXASSERT(0);
                    return FALSE;
                }
            }
            else
            {
                if (!pCreature->RequestAppearance(&sAppearance, nPartMask))
                {
                    return FALSE;
                }
                if (g_pAppManager->GetClientExoApp()->GetPauseState(
                        CClientExoAppInternal::PAUSE_TYPE_PAUSED_MASK) ||
                    g_pAppManager->GetClientExoApp()->GetPauseState(
                        CClientExoAppInternal::PAUSE_TYPE_COMBAT_MASK))
                {
                    pCreature->m_nCameraFollowDelay = 1;
                }
                else
                {
                    pCreature->m_nCameraFollowDelay = 500;
                }
            }
        }
        else
        {
            if (!pCreature->SetAppearance(&sAppearance, nPartMask,
                                          !bLeftChanged && !bRightChanged))
            {
                return FALSE;
            }
        }
    }

    if (enablemodelrequest)
    {
        BOOL bUpdateAppearance = TRUE;
        if (pCreature->m_nCameraFollowDelay > 0)
        {
            nCurrentAppearance = pCreature->GetAppearance()->m_nAppearance;
            if (sAppearance.m_nAppearance == nCurrentAppearance)
            {
                bUpdateAppearance = FALSE;
            }
        }
        if (bUpdateAppearance)
        {
            unsigned short nPreviousAppearance = pCreature->GetAppearance()->m_nAppearance;
            pCreature->m_nAppearance = nPreviousAppearance;
            pCreature->GetAppearance()->m_nAppearance = sAppearance.m_nAppearance;
        }
    }

    if (bLeftChanged)
    {
        if (pLeftItem != NULL)
        {
            BOOL bInLeftHand = FALSE;
            CAurObject* pLeftModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_LEFTHAND, 1);
            if (pLeftModel == pLeftItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, 1))
            {
                bInLeftHand = TRUE;
            }
            CAurObject* pRightModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_RIGHTHAND, 1);
            if (pRightModel != pLeftItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, 1) &&
                !bInLeftHand)
            {
                pLeftItem->AttachToScene(NULL);
            }
            pCreature->SetLastInstant(INVENTORY_SLOT_LEFTHAND, bLeftLastInstant);
            if (!bHasModel)
            {
                pLeftItem->SetEquippedBy(pCreature);
                pCreature->SetEquippedItemID(INVENTORY_SLOT_LEFTHAND, pLeftItem->GetId());
                pCreature->UpdateWeaponClass();
                SwitchWeaponEvent(NULL, "Loading", pCreature);
            }
            else
            {
                pCreature->EquipToInventorySlot(INVENTORY_SLOT_LEFTHAND, pLeftItem, 0);
            }
        }
        else
        {
            pCreature->SetLastInstant(INVENTORY_SLOT_LEFTHAND, bLeftLastInstant);
            pCreature->EquipToInventorySlot(INVENTORY_SLOT_LEFTHAND, NULL, 0);
        }
    }
    if (bRightChanged)
    {
        if (pRightItem != NULL)
        {
            BOOL bInLeftHand = FALSE;
            CAurObject* pLeftModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_LEFTHAND, 1);
            if (pLeftModel == pRightItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, 1))
            {
                bInLeftHand = TRUE;
            }
            CAurObject* pRightModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_RIGHTHAND, 1);
            if (pRightModel != pRightItem->GetModel(CSWCAnimBase::MODEL_SLOT_MAIN, 1) &&
                !bInLeftHand)
            {
                pRightItem->AttachToScene(NULL);
            }
            pCreature->SetLastInstant(INVENTORY_SLOT_RIGHTHAND, bRightLastInstant);
            if (!bHasModel)
            {
                pRightItem->SetEquippedBy(pCreature);
                pCreature->SetEquippedItemID(INVENTORY_SLOT_RIGHTHAND, pRightItem->GetId());
                pCreature->UpdateWeaponClass();
                SwitchWeaponEvent(NULL, "Loading", pCreature);
            }
            else
            {
                pCreature->EquipToInventorySlot(INVENTORY_SLOT_RIGHTHAND, pRightItem, 0);
            }
            pCreature->SetLastInstant(INVENTORY_SLOT_RIGHTHAND, 0);
        }
        else
        {
            pCreature->SetLastInstant(INVENTORY_SLOT_RIGHTHAND, bRightLastInstant);
            pCreature->EquipToInventorySlot(INVENTORY_SLOT_RIGHTHAND, NULL, 0);
        }
    }
    if (bLeftChanged || bRightChanged)
    {
        pCreature->DetachVisualEffects();
        pCreature->ReAttachVisualEffects();
    }
    pCreature->UpdateShadowBlob();

    BOOL bAttached;
    if (bReAttach)
    {
        CAurScene* pScene = pArea->m_pScene;
        pCreature->AttachToScene(pScene);
        bAttached = TRUE;
    }
    else
    {
        bAttached = FALSE;
    }

    if (g_pAppManager->GetClientExoApp()->GetPlayerCreature() == pCreature)
    {
        if (enablemodelrequest)
        {
            if (pCreature->m_nCameraFollowDelay > 0)
            {
                pCreature->m_bCameraFollowPending = TRUE;
            }
        }
        else if (bAttached)
        {
            if (pModule->GetCamera() == NULL)
            {
                return FALSE;
            }
            pModule->SetCameraFollow(pCreature->GetObjectId(), 0);
        }
    }
    else if (g_pAppManager->GetClientExoApp()->GetPlayerCreatureId() == pCreature->GetObjectId())
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCPlayer* pPlayer =
            pClientExoApp->GetPlayerByGameObjectID(pClientExoApp->GetPlayerCreatureId());
        if (pPlayer != NULL)
        {
            pPlayer->m_oidControlledObject = pCreature->GetObjectId();
        }
        g_pAppManager->GetClientExoApp()->SetPlayerCreature(pCreature->GetObjectId());
        CSWCModule* pPlayerModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pPlayerModule == NULL)
        {
            return FALSE;
        }
        if (pPlayerModule->GetCamera() == NULL)
        {
            return FALSE;
        }
        g_pAppManager->GetClientExoApp()->GetPlayerByGameObjectID(oidObject);
        g_pAppManager->GetClientExoApp()->AttachPlayerGameObjectToArea();
        if (enablemodelrequest)
        {
            if (pCreature->m_nCameraFollowDelay > 0)
            {
                pCreature->m_bCameraFollowPending = TRUE;
            }
        }
        else
        {
            pPlayerModule->SetCameraFollow(pCreature->GetObjectId(), 0);
        }
    }

    if (!bHasModel)
    {
        unsigned short nAnimation = pCreature->m_nServerUpdateValue;
        if (pCreature->AnimationLooping(nAnimation))
        {
            pCreature->SetLoopingAnimation(nAnimation);
        }
        pCreature->SetAnimation(nAnimation, 0, 0);
    }
    return TRUE;
}
// PC 0x006AB8A0 GOG 0x006AB680 Xbox 0x0007A870
BOOL CSWCMessage::HandleServerToPlayerSound(unsigned char nMinor)
{
    switch (nMinor)
    {
    case MESSAGE_SOUND_OBJECT_PLAY:
        return HandleServerToPlayerSoundObject_Play();
    case MESSAGE_SOUND_OBJECT_STOP:
        return HandleServerToPlayerSoundObject_Stop();
    case MESSAGE_SOUND_OBJECT_CHANGE_POSITION:
        return HandleServerToPlayerSoundObject_ChangePosition();
    }
    return FALSE;
}
// PC 0x006AB8D0 GOG 0x006AB6B0 Xbox 0x0007A8A0
BOOL CSWCMessage::HandleServerToPlayerUpdate_Add()
{
    unsigned char nObjectType = ReadBYTE(8);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        return HandleServerToPlayerCreatureUpdate_Add();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        return HandleServerToPlayerItemUpdate_Add(0, NULL);
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        return HandleServerToPlayerTriggerUpdate_Add();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        return HandleServerToPlayerDoorUpdate_Add();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
    {
        return HandleServerToPlayerAreaOfEffectUpdate_Add();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        return HandleServerToPlayerPlaceableUpdate_Add();
    }
    return FALSE;
}
// PC 0x006AB960 GOG 0x006AB740 Xbox 0x0007A930
BOOL CSWCMessage::HandleServerToPlayerUpdate_Appearance()
{
    unsigned char nObjectType = ReadBYTE(8);

    if (MessageReadOverflow(1) ||
        nObjectType != CGameObject::OBJECT_TYPE_CREATURE)
    {
        return FALSE;
    }
    return HandleServerToPlayerCreatureUpdate_Appearance();
}
// PC 0x006AB990 GOG 0x006AB770 Xbox 0x0007A960
BOOL CSWCMessage::HandleServerToPlayerUpdate_Delete()
{
    unsigned char nObjectType = ReadBYTE(8);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        return HandleServerToPlayerCreatureUpdate_Delete();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        return HandleServerToPlayerItemUpdate_Delete();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        return HandleServerToPlayerTriggerUpdate_Delete();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        return HandleServerToPlayerDoorUpdate_Delete();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
    {
        return HandleServerToPlayerAreaOfEffectUpdate_Delete();
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        return HandleServerToPlayerPlaceableUpdate_Delete();
    }
    return FALSE;
}
// PC 0x006ABA20 GOG 0x006AB800 Xbox 0x0007A9F0
int CSWCMessage::HandleServerToPlayerCCMessage(unsigned char nMinor)
{
    CExoString sMessage;
    STR_RES cString;
    CExoString sObjectName;
    switch (nMinor)
    {
    case CC_MESSAGE_OBJECT_TEXT:
    {
        unsigned long oidObject = ReadOBJECTIDClient();
        unsigned long nString = ReadDWORD(32);
        if (MessageReadOverflow(1))
            return 0;
        CExoString sText = g_pAppManager->GetClientExoApp()->GetGUIString(nString);
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        g_pTlkTable->SetCustomToken(1, sText);
        sMessage = g_pSWTlkTable->Fetch(1401, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_DAMAGE_WITHOUT_ATTACKER:
    {
        BOOL bFirst = TRUE;
        CExoString sDamage;
        unsigned long oidObject = ReadOBJECTIDClient();
        int anDamage[15];
        int nTotal = 0;
        int i;
        for (i = 0; i < 15; ++i)
        {
            BOOL bPresent = ReadBOOL();
            if (MessageReadOverflow(1))
                return 0;
            anDamage[i] = -1;
            if (bPresent)
            {
                anDamage[i] = ReadWORD(14);
                if (MessageReadOverflow(1))
                    return 0;
                nTotal += anDamage[i];
            }
            if (i == 14)
                nTotal = anDamage[14];
        }
        if (MessageReadOverflow(1))
            return 0;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        g_pTlkTable->SetCustomToken(1, CExoString(nTotal));
        sMessage = g_pSWTlkTable->Fetch(1402, NULL, 0, 0) + " (";
        if (anDamage[0] > -1 || anDamage[1] > -1 || anDamage[2] > -1)
        {
            int nPhysical = 0;
            if (anDamage[0] > -1)
                nPhysical = anDamage[0];
            if (anDamage[1] > -1)
                nPhysical += anDamage[1];
            if (anDamage[2] > -1)
                nPhysical += anDamage[2];
            g_pTlkTable->SetCustomToken(0, CExoString(nPhysical));
            sDamage = g_pSWTlkTable->Fetch(1423, NULL, 0, 0);
            if (!bFirst)
                sMessage = sMessage + " " + sDamage;
            else
            {
                sMessage = sMessage + sDamage;
                bFirst = FALSE;
            }
        }
        for (i = 0; i < 15; ++i)
        {
            if (i == 3)
            {
                if (anDamage[3] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[3]));
                    sDamage = g_pSWTlkTable->Fetch(1422, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 4)
            {
                if (anDamage[4] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[4]));
                    sDamage = g_pSWTlkTable->Fetch(1440, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 5)
            {
                if (anDamage[5] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[5]));
                    sDamage = g_pSWTlkTable->Fetch(1441, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 6)
            {
                if (anDamage[6] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[6]));
                    sDamage = g_pSWTlkTable->Fetch(1442, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 7)
            {
                if (anDamage[7] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[7]));
                    sDamage = g_pSWTlkTable->Fetch(1443, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 8)
            {
                if (anDamage[8] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[8]));
                    sDamage = g_pSWTlkTable->Fetch(1444, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 9)
            {
                if (anDamage[9] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[9]));
                    sDamage = g_pSWTlkTable->Fetch(1445, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 10)
            {
                if (anDamage[10] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[10]));
                    sDamage = g_pSWTlkTable->Fetch(1446, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 11)
            {
                if (anDamage[11] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[11]));
                    sDamage = g_pSWTlkTable->Fetch(1447, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 12)
            {
                if (anDamage[12] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[12]));
                    sDamage = g_pSWTlkTable->Fetch(1448, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 13)
            {
                if (anDamage[13] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[13]));
                    sDamage = g_pSWTlkTable->Fetch(41902, NULL, 0, 0);
                }
                else
                    continue;
            }
            else
                continue;
            if (!bFirst)
                sMessage = sMessage + " " + sDamage;
            else
            {
                bFirst = FALSE;
                sMessage = sMessage + sDamage;
            }
        }
        sMessage = sMessage + ")";
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_DAMAGE:
    {
        BOOL bFirst = TRUE;
        CExoString sAttacker;
        CExoString sUnknownAttacker;
        CExoString sDamage;
        unsigned long oidAttacker = ReadOBJECTIDClient();
        unsigned long oidObject = ReadOBJECTIDClient();
        int anDamage[15];
        int nTotal = 0;
        int i;
        for (i = 0; i < 15; ++i)
        {
            BOOL bPresent = ReadBOOL();
            if (MessageReadOverflow(1))
                return 0;
            anDamage[i] = -1;
            if (bPresent)
                anDamage[i] = ReadWORD(14);
            if (i == 14)
                nTotal = anDamage[14];
        }
        if (MessageReadOverflow(1))
            return 0;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
        {
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
            g_pTlkTable->SetCustomToken(1, sObjectName);
        }
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
            g_pTlkTable->SetCustomToken(1, cString.m_sString);
        }
        g_pTlkTable->SetCustomToken(2, CExoString(nTotal));
        sMessage = g_pSWTlkTable->Fetch(1403, NULL, 0, 0) + " (";
        if (anDamage[0] > -1 || anDamage[1] > -1 || anDamage[2] > -1)
        {
            int nPhysical = 0;
            if (anDamage[0] > -1)
                nPhysical = anDamage[0];
            if (anDamage[1] > -1)
                nPhysical += anDamage[1];
            if (anDamage[2] > -1)
                nPhysical += anDamage[2];
            g_pTlkTable->SetCustomToken(0, CExoString(nPhysical));
            sDamage = g_pSWTlkTable->Fetch(1423, NULL, 0, 0);
            if (!bFirst)
                sMessage = sMessage + " " + sDamage;
            else
            {
                sMessage = sMessage + sDamage;
                bFirst = FALSE;
            }
        }
        for (i = 0; i < 15; ++i)
        {
            if (i == 3)
            {
                if (anDamage[3] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[3]));
                    sDamage = g_pSWTlkTable->Fetch(1422, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 4)
            {
                if (anDamage[4] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[4]));
                    sDamage = g_pSWTlkTable->Fetch(1440, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 5)
            {
                if (anDamage[5] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[5]));
                    sDamage = g_pSWTlkTable->Fetch(1441, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 6)
            {
                if (anDamage[6] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[6]));
                    sDamage = g_pSWTlkTable->Fetch(1442, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 7)
            {
                if (anDamage[7] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[7]));
                    sDamage = g_pSWTlkTable->Fetch(1443, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 8)
            {
                if (anDamage[8] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[8]));
                    sDamage = g_pSWTlkTable->Fetch(1444, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 9)
            {
                if (anDamage[9] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[9]));
                    sDamage = g_pSWTlkTable->Fetch(1445, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 10)
            {
                if (anDamage[10] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[10]));
                    sDamage = g_pSWTlkTable->Fetch(1446, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 11)
            {
                if (anDamage[11] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[11]));
                    sDamage = g_pSWTlkTable->Fetch(1447, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 12)
            {
                if (anDamage[12] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[12]));
                    sDamage = g_pSWTlkTable->Fetch(1448, NULL, 0, 0);
                }
                else
                    continue;
            }
            else if (i == 13)
            {
                if (anDamage[13] > -1)
                {
                    g_pTlkTable->SetCustomToken(0, CExoString(anDamage[13]));
                    sDamage = g_pSWTlkTable->Fetch(41902, NULL, 0, 0);
                }
                else
                    continue;
            }
            else
                continue;
            if (!bFirst)
                sMessage = sMessage + " " + sDamage;
            else
            {
                bFirst = FALSE;
                sMessage = sMessage + sDamage;
            }
        }
        sMessage = sMessage + ")";
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        BOOL bDetails = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        if (bDetails)
        {
            CExoString sDetails;
            sDetails = ReadCExoString(32);
            if (MessageReadOverflow(1))
                return 0;
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sDetails, 0x80, 0);
        }
        return 1;
    }

    case CC_MESSAGE_MELEE_ATTACK:
    {
        STR_RES cAttackString;
        CExoString sSign;
        CExoString sAttacker;
        CExoString sResult;
        CExoString sUnknownAttacker;
        CExoString sThreatRoll;
        unsigned long oidAttacker = ReadOBJECTIDClient();
        unsigned long oidTarget = ReadOBJECTIDClient();
        if (MessageReadOverflow(1))
            return 0;
        int nModifier = ReadCHAR(8);
        unsigned char nRoll = ReadBYTE(5);
        unsigned char nResult = ReadBYTE(4);
        unsigned char nAttackMode = ReadBYTE(3);
        BOOL bOffHand = ReadBOOL();
        BOOL bSneakAttack = ReadBOOL();
        BOOL bAttackOfOpportunity = ReadBOOL();
        BOOL bCoupDeGrace = ReadBOOL();
        BOOL bCriticalThreat = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        unsigned long nThreatRoll;
        if (bCriticalThreat == TRUE)
            nThreatRoll = (unsigned char)ReadBYTE(5);
        unsigned char nConcealment = (nResult == 17 || nResult == 16) ? ReadBYTE(7) : 0;
        if (MessageReadOverflow(1))
            return 0;
        int nTotal = nModifier + nRoll;
        if (nModifier >= 0)
            sSign = "+";
        else
        {
            sSign = "-";
            nModifier = -nModifier;
        }
        if (bCriticalThreat == TRUE)
        {
            unsigned long nThreatTotal;
            if (sSign == "-")
                nThreatTotal = nThreatRoll - nModifier;
            else
                nThreatTotal = nThreatRoll + nModifier;
            g_pTlkTable->SetCustomToken(0, CExoString(nThreatRoll));
            sThreatRoll = g_pSWTlkTable->Fetch(1417, NULL, 0, 0);
            sThreatRoll.Format("%s %s %d = %d", sThreatRoll.CStr(), sSign.CStr(), nModifier, nThreatTotal);
        }
        if (nResult == 1)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_HIT);
        else if (nResult == 2)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_CRITICAL_HIT);
        else if (nResult == 8)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(0);
        else if (nResult == 4)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_MISS);
        else if (nResult == 3)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(1416);
        else if (nResult == 17)
        {
            g_pTlkTable->SetCustomToken(0, nConcealment);
            sResult = g_pSWTlkTable->Fetch(1418, NULL, 0, 0);
        }
        else if (nResult == 16)
        {
            g_pTlkTable->SetCustomToken(0, nConcealment);
            sResult = g_pSWTlkTable->Fetch(1419, NULL, 0, 0);
        }
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidTarget, sObjectName))
        {
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
        }
        else
        {
            CAppManager* pAppManager = g_pAppManager;
            sObjectName = pAppManager->m_pClientExoApp->GetGUIString(649);
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
        }
        g_pTlkTable->SetCustomToken(1, sObjectName);
        g_pTlkTable->SetCustomToken(2, sResult);
        g_pTlkTable->SetCustomToken(3, CExoString(nRoll));
        g_pTlkTable->SetCustomToken(4, sSign);
        g_pTlkTable->SetCustomToken(5, CExoString(nModifier));
        g_pTlkTable->SetCustomToken(6, CExoString(nTotal));
        if (bCriticalThreat == TRUE)
            g_pTlkTable->SetCustomToken(7, sThreatRoll);
        else
            g_pTlkTable->SetCustomToken(7, "");
        sMessage = g_pSWTlkTable->Fetch(1404, NULL, 0, 0);
        if (bCoupDeGrace == TRUE)
            sMessage = g_pAppManager->GetClientExoApp()->GetGUIString(0) + " : " + sMessage;
        if (bSneakAttack == TRUE)
            sMessage = g_pAppManager->GetClientExoApp()->GetGUIString(1391) + " : " + sMessage;
        if (nAttackMode != 0)
        {
            CExoString sAttackMode;
            if (nAttackMode == 2)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(178);
            else if (nAttackMode == 3)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(167);
            else if (nAttackMode == 5)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(160);
            else if (nAttackMode == 6)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(180);
            sMessage = sAttackMode + CExoString(" : ") + sMessage;
        }
        if (bAttackOfOpportunity == TRUE)
            sMessage = g_pAppManager->GetClientExoApp()->GetGUIString(0) + " : " + sMessage;
        if (bOffHand == TRUE)
            sMessage = g_pAppManager->GetClientExoApp()->GetGUIString(0) + " : " + sMessage;
        BOOL bAttackDebugText = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        if (bAttackDebugText != FALSE)
        {
            CExoString sAttackDebugText;
            sAttackDebugText = ReadCExoString(32);
            if (MessageReadOverflow(1))
                return 0;
        }
        return 1;
    }

    case CC_MESSAGE_RANGED_ATTACK:
    {
        CExoString sSign;
        CExoString sAttacker;
        CExoString sFeat;
        CExoString sResult;
        CExoString sUnknownAttacker;
        CExoString sThreatRoll;
        unsigned long oidAttacker = ReadOBJECTIDClient();
        unsigned long oidTarget = ReadOBJECTIDClient();
        int nModifier = ReadCHAR(8);
        unsigned char nRoll = ReadBYTE(5);
        unsigned char nResult = ReadBYTE(4);
        unsigned short nFeat = ReadWORD(16);
        unsigned char nAttackMode = ReadBYTE(3);
        BOOL bOffHand = ReadBOOL();
        BOOL bSneakAttack = ReadBOOL();
        BOOL bCriticalThreat = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        unsigned long nThreatRoll;
        if (bCriticalThreat == TRUE)
            nThreatRoll = (unsigned char)ReadBYTE(5);
        unsigned char nConcealment = (nResult == 17 || nResult == 16) ? ReadBYTE(7) : 0;
        if (MessageReadOverflow(1))
            return 0;
        int nTotal = nModifier + nRoll;
        if (nModifier >= 0)
            sSign = "+";
        else
        {
            sSign = "-";
            nModifier = -nModifier;
        }
        if (bCriticalThreat == TRUE)
        {
            unsigned long nThreatTotal = nThreatRoll + nModifier;
            g_pTlkTable->SetCustomToken(0, CExoString(nThreatRoll));
            sThreatRoll = g_pSWTlkTable->Fetch(1417, NULL, 0, 0);
            sThreatRoll.Format("%s %s %d = %d", sThreatRoll.CStr(), sSign.CStr(), nModifier, nThreatTotal);
        }
        if (nFeat != 0)
        {
            CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
            if (pFeat != NULL)
            {
                unsigned long nStrRef = pFeat->m_nNameStrRef;
                sFeat = g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef);
            }
        }
        if (nResult == 1)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_HIT);
        else if (nResult == 2)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_CRITICAL_HIT);
        else if (nResult == 8)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(0);
        else if (nResult == 4)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_MISS);
        else if (nResult == 5)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(1413);
        else if (nResult == 6)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(1414);
        else if (nResult == 17)
        {
            g_pTlkTable->SetCustomToken(0, nConcealment);
            sResult = g_pSWTlkTable->Fetch(1418, NULL, 0, 0);
        }
        else if (nResult == 16)
        {
            g_pTlkTable->SetCustomToken(0, nConcealment);
            sResult = g_pSWTlkTable->Fetch(1419, NULL, 0, 0);
        }
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidTarget, sObjectName))
        {
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
            g_pTlkTable->SetCustomToken(2, sObjectName);
        }
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
            g_pTlkTable->SetCustomToken(2, sObjectName);
        }
        g_pTlkTable->SetCustomToken(1, sFeat);
        g_pTlkTable->SetCustomToken(3, sResult);
        g_pTlkTable->SetCustomToken(4, CExoString(nRoll));
        g_pTlkTable->SetCustomToken(5, sSign);
        g_pTlkTable->SetCustomToken(6, CExoString(nModifier));
        g_pTlkTable->SetCustomToken(7, CExoString(nTotal));
        if (bCriticalThreat == TRUE)
            g_pTlkTable->SetCustomToken(8, sThreatRoll);
        else
            g_pTlkTable->SetCustomToken(8, "");
        sMessage = g_pSWTlkTable->Fetch(1405, NULL, 0, 0);
        if (bSneakAttack != FALSE)
            sMessage = g_pAppManager->GetClientExoApp()->GetGUIString(1391) + " : " + sMessage;
        if (nAttackMode != 0 && nAttackMode != 1)
        {
            CExoString sAttackMode;
            if (nAttackMode == 2)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(178);
            else if (nAttackMode == 3)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(167);
            else if (nAttackMode == 5)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(160);
            else if (nAttackMode == 6)
                sAttackMode = g_pAppManager->GetClientExoApp()->GetGUIString(180);
            sMessage = sAttackMode + CExoString(" : ") + sMessage;
        }
        if (bOffHand == TRUE)
            sMessage = g_pAppManager->GetClientExoApp()->GetGUIString(0) + " : " + sMessage;
        BOOL bAttackDebugText = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        if (bAttackDebugText != FALSE)
        {
            CExoString sAttackDebugText;
            sAttackDebugText = ReadCExoString(32);
            if (MessageReadOverflow(1))
                return 0;
        }
        return 1;
    }
    case CC_MESSAGE_FORCE_RESISTANCE:
    {
        CExoString sResult;
        BOOL bShowResult = TRUE;
        unsigned long oidObject = ReadOBJECTIDClient();
        int nResult = ReadBYTE(8);
        if (MessageReadOverflow(1))
            return 0;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        if (nResult == 0)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_FAILURE);
        else if (nResult == 1)
        {
            sMessage = g_pSWTlkTable->Fetch(38598, NULL, 0, 0);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
            return 1;
        }
        else
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(1400);
        if (bShowResult)
            g_pTlkTable->SetCustomToken(1, sResult);
        else
            g_pTlkTable->SetCustomToken(1, "");
        sMessage = g_pSWTlkTable->Fetch(38597, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_SPELL_RESISTANCE_CHECK:
    {
        unsigned long oidCaster = ReadOBJECTIDClient();
        unsigned long oidObject = ReadOBJECTIDClient();
        int nRoll = ReadBYTE(8);
        int nResistance = ReadBYTE(8);
        int nResult = ReadBYTE(8);
        if (MessageReadOverflow(1))
            return 0;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        g_pTlkTable->SetCustomToken(1, CExoString(nRoll));
        g_pTlkTable->SetCustomToken(2, CExoString(nResistance));
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidCaster, sObjectName))
            g_pTlkTable->SetCustomToken(3, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(3, sObjectName);
        }
        g_pTlkTable->SetCustomToken(4, CExoString(nResult));
        sMessage = g_pSWTlkTable->Fetch(42019, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_SAVING_THROW:
    {
        unsigned char nSave = ReadBYTE(8);
        ReadBYTE(8);
        unsigned char nRoll = ReadBYTE(5);
        char nModifier = ReadCHAR(8);
        char nBase = ReadCHAR(8);
        unsigned char nDifficulty = ReadBYTE(7);
        unsigned long oidObject = ReadOBJECTIDClient();
        if (MessageReadOverflow(1))
            return 0;
        CExoString sModifiers;
        if (nBase)
        {
            g_pTlkTable->SetCustomToken(0, nBase);
            sModifiers = sModifiers + g_pSWTlkTable->Fetch(42387, NULL, 0, 0);
        }
        if (nModifier)
        {
            g_pTlkTable->SetCustomToken(0, nModifier);
            sModifiers = sModifiers + g_pSWTlkTable->Fetch(42388, NULL, 0, 0);
        }

        CExoString sSaveTypeText;
        CExoString sSave;
        CExoString sVersusText;
        CExoString sResult;
        CExoString sCreature;
        CExoString sTargetText;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sCreature))
            g_pTlkTable->SetCustomToken(0, sCreature);
        else
        {
            sCreature = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sCreature);
        }
        switch (nSave)
        {
        case 1: sSave = g_pAppManager->GetClientExoApp()->GetGUIString(1375); break;
        case 2: sSave = g_pAppManager->GetClientExoApp()->GetGUIString(1374); break;
        case 3: sSave = g_pAppManager->GetClientExoApp()->GetGUIString(1376); break;
        }
        g_pTlkTable->SetCustomToken(1, sSave);
        if (nRoll + nModifier + nBase >= nDifficulty)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_SUCCESS);
        else
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_FAILURE);
        g_pTlkTable->SetCustomToken(2, sResult);
        g_pTlkTable->SetCustomToken(3, CExoString(nRoll + nBase + nModifier));
        g_pTlkTable->SetCustomToken(4, CExoString((int)nRoll));
        g_pTlkTable->SetCustomToken(5, sModifiers);
        g_pTlkTable->SetCustomToken(6, nDifficulty);
        sMessage = g_pSWTlkTable->Fetch(1406, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_DEATH:
    {
        CExoString sObject;
        CExoString sKiller;
        STR_RES cKiller;
        STR_RES cObject;
        unsigned long oidKiller = ReadOBJECTIDClient();
        unsigned long oidObject = ReadOBJECTIDClient();
        int nExperience = ReadINT(32);
        if (MessageReadOverflow(1))
            return 0;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObject))
            g_pTlkTable->SetCustomToken(0, sObject);
        else
        {
            sObject = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObject);
        }
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidKiller, sKiller))
            g_pTlkTable->SetCustomToken(1, sKiller);
        else
        {
            sKiller = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(1, sKiller);
        }
        g_pTlkTable->SetCustomToken(2, CExoString(nExperience));
        sMessage = g_pSWTlkTable->Fetch(1407, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_SPELL_DATA:
    {

        CExoString sCasterText;
        CExoString sSpell;
        unsigned long oidCaster = ReadOBJECTIDClient();
        unsigned long oidTarget = ReadOBJECTIDClient();
        int nSpell = ReadINT(32);
        BOOL bCustomName = ReadBOOL();
        CExoString sCustomName;
        if (bCustomName)
            sCustomName = ReadCExoLocStringClient(CResRef(), NULL);
        int nBaseCost = ReadINT(32);
        int nCost = ReadINT(32);
        ReadINT(32);
        int nHitPointCost = ReadINT(32);
        ReadINT(32);
        if (MessageReadOverflow(1))
            return 1;
        CSWSpell* pSpell = g_pRules->GetSpell(nSpell);
        if (pSpell != NULL)
        {
            if (pSpell->m_nAltMessage)
            {
                if (g_pAppManager->GetClientExoApp()->GetObjectName(oidCaster, sObjectName))
                    g_pTlkTable->SetCustomToken(0, sObjectName);
                else
                {
                    sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                    g_pTlkTable->SetCustomToken(0, sObjectName);
                }
                int nAltMessage = pSpell->m_nAltMessage;
                sMessage = g_pSWTlkTable->Fetch(nAltMessage, NULL, 0, 0);
            }
            else
            {
                if (!bCustomName)
                    sSpell = g_pAppManager->GetClientExoApp()->GetGUIString(pSpell->GetNameStrRef());
                else
                    sSpell = sCustomName;
                if (g_pAppManager->GetClientExoApp()->GetObjectName(oidCaster, sObjectName))
                    g_pTlkTable->SetCustomToken(0, sObjectName);
                else
                {
                    sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                    g_pTlkTable->SetCustomToken(0, sObjectName);
                }
                g_pTlkTable->SetCustomToken(1, sSpell);
                sMessage = g_pSWTlkTable->Fetch(32292, NULL, 0, 0);
            }
            int nModifier = nCost - nBaseCost;
            if (nCost)
            {
                CExoString sCost;
                if (nModifier >= 0)
                    sCost.Format(" %d (%d + %d ", nCost, nBaseCost, nModifier);
                else
                    sCost.Format(" %d (%d - %d ", nCost, nBaseCost, abs(nModifier));
                if (nHitPointCost)
                    sMessage = sMessage + " " +
                        g_pTlkTable->GetSimpleString(42006) + sCost +
                        g_pTlkTable->GetSimpleString(131356) + ")";
                else
                    sMessage = sMessage + " " +
                        g_pTlkTable->GetSimpleString(42006) + sCost +
                        g_pTlkTable->GetSimpleString(42008) + ")";
            }
            if (nHitPointCost)
            {
                CExoString sHitPointCost;
                sHitPointCost.Format(" %d ", nHitPointCost);
                sMessage = sMessage + " " +
                    g_pTlkTable->GetSimpleString(48451) + sHitPointCost;
            }
        }
        g_pAppManager->GetClientExoApp()->GetObjectName(oidTarget, sObjectName);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 1);
        return 1;
    }
    case CC_MESSAGE_SKILL:
    {
        CExoString sSign;

        CExoString sSkillText;
        CExoString sSkill;
        CExoString sReason;
        CExoString sResult;
        unsigned long oidObject = ReadOBJECTIDClient();
        unsigned long oidTarget = ReadOBJECTIDClient();
        unsigned long nSkillString = ReadDWORD(32);
        int nRoll = ReadBYTE(5);
        int nModifier = ReadCHAR(8);
        int nDifficulty = ReadBYTE(7);
        ReadBOOL();
        int nResult = ReadBYTE(8);
        unsigned long nReason = ReadDWORD(32);
        if (MessageReadOverflow(1))
            return 0;
        sSkill = g_pAppManager->GetClientExoApp()->GetGUIString(nSkillString);
        sReason = g_pAppManager->GetClientExoApp()->GetGUIString(nReason);
        if (nResult != 5)
        {
            switch (nResult)
            {
            case 1: case 4:
                sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_SUCCESS);
                break;
            case 0: case 2: case 3:
                sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_FAILURE);
                break;
            }
            int nTotal = nModifier + nRoll;
            if (nModifier < 0)
            {
                sSign = "-";
                nModifier = -nModifier;
            }
            else
                sSign = "+";
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, sResult);
            g_pTlkTable->SetCustomToken(2, sSkill);
            g_pTlkTable->SetCustomToken(3, CExoString(nTotal));
            g_pTlkTable->SetCustomToken(4, CExoString(nRoll));
            g_pTlkTable->SetCustomToken(5, sSign);
            g_pTlkTable->SetCustomToken(6, sReason);
            g_pTlkTable->SetCustomToken(7, CExoString(nModifier));
            g_pTlkTable->SetCustomToken(8, CExoString(nDifficulty));
            sMessage = g_pSWTlkTable->Fetch(1408, NULL, 0, 0);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(sMessage, 0x80, 0);
        }
        CGameObject* pGameObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidTarget);
        CSWCObject* pTarget = pGameObject != NULL ? pGameObject->AsSWCObject() : NULL;
        if (pTarget != NULL)
        {
            switch (nResult)
            {
            case 0:
                switch (nSkillString)
                {
                case 329: case 1529: case 1530: case 1531:
                    sMessage.Format("%s *%s*", sSkill.CStr(), sResult.CStr());
                    if (sMessage.GetLength() > 20)
                        sMessage.Format("*%s*", sResult.CStr());
                    pTarget->SetFeedbackInfo(sMessage);
                    break;
                }
                break;
            case 1:
                switch (nSkillString)
                {
                case 1529: case 1531:
                    sMessage.Format("%s *%s*", sSkill.CStr(), sResult.CStr());
                    if (sMessage.GetLength() > 20)
                        sMessage.Format("*%s*", sResult.CStr());
                    pTarget->SetFeedbackInfo(sMessage);
                    break;
                }
                break;
            case 3:
                switch (nSkillString)
                {
                case 329: case 1529: case 1530: case 1531:
                {
                    CExoString sFailure = g_pAppManager->GetClientExoApp()->GetGUIString(1519);
                    sMessage.Format("%s *%s*", sSkill.CStr(), sFailure.CStr());
                    if (sMessage.GetLength() > 20)
                        sMessage.Format("*%s*", sFailure.CStr());
                    pTarget->SetFeedbackInfo(sMessage);
                    break;
                }
                }
                break;
            case 5:
                if (nSkillString == 329)
                {
                    CExoString sFailure = g_pAppManager->GetClientExoApp()->GetGUIString(1370);
                    sMessage.Format("%s *%s*", sSkill.CStr(), sFailure.CStr());
                    if (sMessage.GetLength() > 20)
                        sMessage.Format("*%s*", sFailure.CStr());
                    pTarget->SetFeedbackInfo(sMessage);
                }
                break;
            }
        }
        return 1;
    }
    case CC_MESSAGE_TOUCH_ATTACK:
    {
        CExoString sSign;
        CExoString sAttacker;
        CExoString sResult;
        CExoString sTouch;
        CExoString sUnknownAttacker;
        unsigned long oidAttacker = ReadOBJECTIDClient();
        unsigned long oidTarget = ReadOBJECTIDClient();
        int nModifier = ReadCHAR(8);
        int nRoll = ReadBYTE(5);
        int nResult = ReadBYTE(4);
        BOOL bRanged = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        BOOL bConcealment = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        int nConcealment;
        BOOL bTouchRanged = FALSE;
        if (bConcealment == TRUE)
            nConcealment = ReadBYTE(7);
        else
            nConcealment = 0;
        if (bRanged == TRUE)
            bTouchRanged = TRUE;
        if (bTouchRanged)
            sTouch = g_pAppManager->GetClientExoApp()->GetGUIString(1410);
        else
            sTouch = g_pAppManager->GetClientExoApp()->GetGUIString(1411);
        if (nResult == 1)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_HIT);
        else if (nResult == 2)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_CRITICAL_HIT);
        else if (nResult == 4)
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(STRREF_CC_MISS);
        else if (nResult == 17)
        {
            g_pTlkTable->SetCustomToken(0, nConcealment);
            sResult = g_pSWTlkTable->Fetch(1418, NULL, 0, 0);
        }
        else if (nResult == 16)
        {
            g_pTlkTable->SetCustomToken(0, nConcealment);
            sResult = g_pSWTlkTable->Fetch(1419, NULL, 0, 0);
        }
        int nTotal = nRoll + nModifier;
        if (nModifier < 0)
        {
            sSign = "-";
            nModifier = -nModifier;
        }
        else
            sSign = "+";
        BOOL bTargetName = g_pAppManager->GetClientExoApp()->GetObjectName(oidTarget, sObjectName);
        if (bTargetName)
        {
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
        }
        else
        {
            CAppManager* pAppManager = g_pAppManager;
            sObjectName = pAppManager->m_pClientExoApp->GetGUIString(649);
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sAttacker))
                g_pTlkTable->SetCustomToken(0, sAttacker);
            else
            {
                sUnknownAttacker = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sUnknownAttacker);
            }
        }
        g_pTlkTable->SetCustomToken(2, sObjectName);
        g_pTlkTable->SetCustomToken(1, sTouch);
        g_pTlkTable->SetCustomToken(3, sResult);
        g_pTlkTable->SetCustomToken(4, CExoString(nRoll));
        g_pTlkTable->SetCustomToken(5, sSign);
        g_pTlkTable->SetCustomToken(6, CExoString(nModifier));
        g_pTlkTable->SetCustomToken(7, CExoString(nTotal));
        g_pTlkTable->SetCustomToken(8, "");
        sMessage = g_pSWTlkTable->Fetch(1405, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_INITIATIVE:
    {
        CExoString sSign;
        unsigned long oidObject = ReadOBJECTIDClient();
        int nRoll = ReadBYTE(5);
        int nModifier = ReadCHAR(8);
        if (MessageReadOverflow(1))
            return 0;
        int nTotal = nModifier + nRoll;
        if (nModifier < 0)
        {
            sSign = "-";
            nModifier = -nModifier;
        }
        else
            sSign = "+";
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        g_pTlkTable->SetCustomToken(1, CExoString(nTotal));
        g_pTlkTable->SetCustomToken(2, CExoString(nRoll));
        g_pTlkTable->SetCustomToken(3, sSign);
        g_pTlkTable->SetCustomToken(4, CExoString(nModifier));
        g_pTlkTable->SetCustomToken(5, CExoString(nTotal));
        sMessage = g_pSWTlkTable->Fetch(1412, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_FEEDBACK:
    {
        int nFeedback = ReadWORD(16);
        if (MessageReadOverflow(1))
            return 0;
        switch (nFeedback)
        {
        case CSWSCreature::FEEDBACK_SKILL_COOLDOWN:
        {
            int nSeconds = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetInteger(0, nSeconds);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_PARTY_LEADER_CHANGED:
        case CSWSCreature::FEEDBACK_PARTY_MEMBER_KICKED:
        case CSWSCreature::FEEDBACK_PARTY_ALREADY_CONSIDERING:
        case CSWSCreature::FEEDBACK_PARTY_ALREADY_INVOLVED:
        case CSWSCreature::FEEDBACK_PARTY_SENT_INVITATION:
        case CSWSCreature::FEEDBACK_PARTY_RECEIVED_INVITATION:
        case CSWSCreature::FEEDBACK_PARTY_MEMBER_JOINED:
        case CSWSCreature::FEEDBACK_PARTY_INVITATION_IGNORED:
        case CSWSCreature::FEEDBACK_PARTY_YOU_IGNORED_INVITATION:
        case CSWSCreature::FEEDBACK_PARTY_INVITATION_REJECTED:
        case CSWSCreature::FEEDBACK_PARTY_YOU_REJECTED_INVITATION:
        case CSWSCreature::FEEDBACK_INVITATION_EXPIRED:
        case CSWSCreature::FEEDBACK_PARTY_MEMBER_LEFT:
        case CSWSCreature::FEEDBACK_SKILL_PICKPOCKET_ATTEMPTING_TO_STEAL:
        case CSWSCreature::FEEDBACK_SKILL_PICKPOCKET_STOLE_GOLD_TARGET:
        case CSWSCreature::FEEDBACK_DISEASE_IMMUNITY:
        case CSWSCreature::FEEDBACK_CRITICAL_HITS_IMMUNITY:
        case CSWSCreature::FEEDBACK_DEATH_IMMUNITY:
        case CSWSCreature::FEEDBACK_FEAR_IMMUNITY:
        case CSWSCreature::FEEDBACK_KNOCKDOWN_IMMUNITY:
        case CSWSCreature::FEEDBACK_PARALYSIS_IMMUNITY:
        case CSWSCreature::FEEDBACK_NEGATIVE_LEVEL_IMMUNITY:
        case CSWSCreature::FEEDBACK_MIND_SPELLS_IMMUNITY:
        case CSWSCreature::FEEDBACK_POISON_IMMUNITY:
        case CSWSCreature::FEEDBACK_SNEAK_ATTACK_IMMUNITY:
        case CSWSCreature::FEEDBACK_SLEEP_IMMUNITY:
        case CSWSCreature::FEEDBACK_DAZED_IMMUNITY:
        case CSWSCreature::FEEDBACK_CONFUSED_IMMUNITY:
        case CSWSCreature::FEEDBACK_STUN_IMMUNITY:
        case CSWSCreature::FEEDBACK_BLINDNESS_IMMUNITY:
        case CSWSCreature::FEEDBACK_DEAFNESS_IMMUNITY:
        case CSWSCreature::FEEDBACK_CURSED_IMMUNITY:
        case CSWSCreature::FEEDBACK_ENTANGLE_IMMUNITY:
        case CSWSCreature::FEEDBACK_SILENCE_IMMUNITY:
        case CSWSCreature::FEEDBACK_SLOW_IMMUNITY:
        case CSWSCreature::FEEDBACK_PARTY_YOU_INVITED_NON_SINGLETON:
        case CSWSCreature::FEEDBACK_HORRIFIED_IMMUNITY:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_COUNT:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nCount = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nCount);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_COUNTER_PAIR:
        {
            int nValue0 = ReadINT(32);
            int nValue1 = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetInteger(0, nValue0);
            pMessage->SetInteger(1, nValue1);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_IMMUNITY:
        {
            STR_RES cImmunityString;
            unsigned long oidObject = ReadOBJECTIDClient();
            int nDamage = ReadINT(32);
            int nDamageFlags = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nDamage);
            pMessage->SetInteger(1, nDamageFlags);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_RESISTED:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nAbsorbed = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nAbsorbed);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_RESISTANCE_REMAINING:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nAbsorbed = ReadINT(32);
            int nRemaining = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nAbsorbed);
            pMessage->SetInteger(1, nRemaining);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_REDUCTION:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nAbsorbed = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nAbsorbed);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_DAMAGE_REDUCTION_REMAINING:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nAbsorbed = ReadINT(32);
            int nRemaining = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nAbsorbed);
            pMessage->SetInteger(1, nRemaining);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_SPELL_IMMUNITY:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nSpellId = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nSpellId);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_COUNTER:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nCount = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nCount);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_COUNTER_REMAINING:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nCount = ReadINT(32);
            int nRemaining = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nCount);
            pMessage->SetInteger(1, nRemaining);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_ATTRIBUTE_REDUCED:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nAbility = ReadINT(32);
            int nAmount = ReadINT(32);
            float fDuration = ReadFLOAT(1.0f, 32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nAbility);
            pMessage->SetInteger(1, nAmount);
            pMessage->SetFloat(0, fDuration);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_FLOATY_DATA:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nStrRefToDisplay = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nStrRefToDisplay);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_FLOATY_STRING:
        {
            CExoString sStringToDisplay;
            unsigned long oidObject = ReadOBJECTIDClient();
            sStringToDisplay = ReadCExoString(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetString(0, sStringToDisplay);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_CUSTOM_STRING:
        {
            CExoString szMessage;
            szMessage = ReadCExoString(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetString(0, szMessage);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_RECEIVED:
        {
            int nExperience = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetInteger(0, nExperience);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_SCRIPT_REPORT:
        {
            CExoString sReport;
            CExoString sTag;
            unsigned long oidObject = ReadOBJECTIDClient();
            sReport = ReadCExoString(32);
            sTag = ReadCExoString(32);
            int nReason = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetString(0, sReport);
            pMessage->SetString(1, sTag);
            pMessage->SetInteger(0, nReason);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_ACTION_LIST_OVERFLOW:
        case CSWSCreature::FEEDBACK_ACTION_LIST_ERASED:
        {
            CExoString sTag;
            unsigned long oidObject = ReadOBJECTIDClient();
            sTag = ReadCExoString(32);
            int nCount = ReadINT(32);
            int nLimit = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetString(1, sTag);
            pMessage->SetInteger(0, nCount);
            pMessage->SetInteger(1, nLimit);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_EFFECT_LIST_OVERFLOW:
        case CSWSCreature::FEEDBACK_EFFECT_LIST_ERASED:
        {
            CExoString sTag;
            unsigned long oidObject = ReadOBJECTIDClient();
            sTag = ReadCExoString(32);
            int nCount = ReadINT(32);
            int nLimit = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetString(1, sTag);
            pMessage->SetInteger(0, nCount);
            pMessage->SetInteger(1, nLimit);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_AI_UPDATE_TIME_OVERFLOW:
        {
            CExoString sTag;
            CExoString sScripts;
            unsigned long oidObject = ReadOBJECTIDClient();
            sTag = ReadCExoString(32);
            int nCount = ReadINT(32);
            int nLimit = ReadINT(32);
            sScripts = ReadCExoString(32);
            int nAction = ReadINT(32);
            int nFlags = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetString(1, sTag);
            pMessage->SetString(2, sScripts);
            pMessage->SetInteger(0, nCount);
            pMessage->SetInteger(1, nLimit);
            pMessage->SetInteger(2, nAction);
            pMessage->SetInteger(3, nFlags);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_ALIGNMENT_SHIFT:
        {
            int nAlignment = ReadINT(32);
            int nShift = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetInteger(0, nAlignment);
            pMessage->SetInteger(1, nShift);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_GOLD_ADDED:
        case CSWSCreature::FEEDBACK_GOLD_REMOVED:
        case CSWSCreature::FEEDBACK_COMPONENTS_ADDED:
        case CSWSCreature::FEEDBACK_CHEMICALS_ADDED:
        {
            int nAmount = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetInteger(0, nAmount);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_ITEM_RECEIVED:
        case CSWSCreature::FEEDBACK_ITEM_LOST:
        {
            BOOL bCustomName = ReadBOOL();
            if (MessageReadOverflow(1))
                return 0;
            unsigned char nBaseItem;
            if (bCustomName == TRUE)
                sObjectName = ReadCExoLocStringClient(CResRef(), NULL);
            else
                nBaseItem = ReadBYTE(8);
            if (MessageReadOverflow(1))
                return 0;
            if (bCustomName == FALSE)
                sObjectName = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->GetNameText();
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetString(0, sObjectName);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_ITEM_TEXT:
        case CSWSCreature::FEEDBACK_OBJECT_ITEM_NOTICE:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            BOOL bCustomName = ReadBOOL();
            if (MessageReadOverflow(1))
                return 0;
            unsigned char nBaseItem;
            if (bCustomName == TRUE)
                sObjectName = ReadCExoLocStringClient(CResRef(), NULL);
            else
                nBaseItem = ReadBYTE(8);
            if (MessageReadOverflow(1))
                return 0;
            if (bCustomName == FALSE)
                sObjectName = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->GetNameText();
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetString(0, sObjectName);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_HEALED:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nHeal = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nHeal);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_FORCE_POINTS_REGAINED:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            int nForcePoints = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            pMessage->SetInteger(0, nForcePoints);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_GAINED:
        case CSWSCreature::FEEDBACK_EXPERIENCE_POINTS_LOST:
        {
            int nExperience = ReadINT(32);
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetInteger(0, nExperience);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_OBJECT_LOCKED:
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            if (MessageReadOverflow(1))
                return 0;
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetObjectID(0, oidObject);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        case CSWSCreature::FEEDBACK_FORCE_POWER_NAME:
        {
            int nSpellId = ReadINT(32);
            CSWCCMessageData* pMessage = new CSWCCMessageData;
            pMessage->SetInteger(0, nSpellId);
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, pMessage, "");
            break;
        }
        default:
            g_pAppManager->GetClientExoApp()->AddFeedbackMessage(nFeedback, NULL, "");
            break;
        }
        return 1;
    }
    case CC_MESSAGE_DISPEL_MAGIC:
    {
        unsigned long oidObject = ReadOBJECTIDClient();
        unsigned char nCount = ReadBYTE(8);
        if (MessageReadOverflow(1))
            return 0;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        sMessage = g_pSWTlkTable->Fetch(0, NULL, 0, 0) +
            " : " + sObjectName + " : ";
        for (unsigned char i = 0; i < nCount; ++i)
        {
            int nSpell = ReadWORD(9);
            if (MessageReadOverflow(1))
                return 0;
            if (i > 0)
                sMessage = sMessage + ", ";
            CSWSpell* pSpell = g_pRules->GetSpell(nSpell);
            unsigned long nNameStrRef = pSpell->m_nNameStrRef;
            sMessage = sMessage + g_pAppManager->GetClientExoApp()->GetGUIString(nNameStrRef);
        }
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_STEALTH_DETECTION:
    {
        CExoString sObserver;
        CExoString sCreature;
        unsigned long oidObserver = ReadOBJECTIDClient();
        unsigned long oidCreature = ReadOBJECTIDClient();
        BOOL bDisplay = ReadBOOL();
        short nDetectionModifier = 0;
        short nDetectionBonus1 = 0;
        short nDetectionBonus2 = 0;
        short nDetectionBonus3 = 0;
        short nDetectionBonus4 = 0;
        short nDetectionBonus5 = 0;
        short nDetectionRoll = 0;
        short nStealthModifier = 0;
        short nStealthBonus = 0;
        short nStealthRoll = 0;
        nDetectionRoll = ReadSHORT(16);
        nStealthRoll = ReadSHORT(16);
        nDetectionModifier = ReadSHORT(16);
        nStealthModifier = ReadSHORT(16);
        nDetectionBonus1 = ReadSHORT(16);
        nStealthBonus = ReadSHORT(16);
        nDetectionBonus2 = ReadSHORT(16);
        nDetectionBonus3 = ReadSHORT(16);
        nDetectionBonus4 = ReadSHORT(16);
        nDetectionBonus5 = ReadSHORT(16);
        if (MessageReadOverflow(1))
            return 0;
        CExoString sObserverText;
        g_pAppManager->GetClientExoApp()->GetObjectName(oidObserver, sObserver);
        g_pAppManager->GetClientExoApp()->GetObjectName(oidCreature, sCreature);
        if (bDisplay)
        {
            short nDetection = nDetectionRoll + nDetectionModifier + nDetectionBonus1 + nDetectionBonus2 +
                nDetectionBonus3 + nDetectionBonus4 + nDetectionBonus5;
            short nStealth = nStealthRoll + nStealthModifier + nStealthBonus;
            g_pTlkTable->SetCustomToken(0, sObserver);
            g_pTlkTable->SetCustomToken(1, sCreature);
            g_pTlkTable->SetCustomToken(2, CExoString(nDetection));
            g_pTlkTable->SetCustomToken(3, CExoString(nStealth));
            sMessage = g_pSWTlkTable->Fetch(38023, NULL, 0, 0);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(sMessage, 0x80, 1);
            g_pTlkTable->SetCustomToken(0, sObserver);
            g_pTlkTable->SetCustomToken(1, CExoString(nDetection));
            g_pTlkTable->SetCustomToken(2, CExoString(nDetectionRoll));
            g_pTlkTable->SetCustomToken(3, CExoString(nDetectionModifier));
            sMessage = g_pSWTlkTable->Fetch(42123, NULL, 0, 0);
            if (nDetectionBonus1)
            {
                g_pTlkTable->SetCustomToken(0, CExoString(nDetectionBonus1));
                sMessage = sMessage + " + " + g_pSWTlkTable->Fetch(42125, NULL, 0, 0);
            }
            if (nDetectionBonus2)
            {
                g_pTlkTable->SetCustomToken(0, CExoString(nDetectionBonus2));
                sMessage = sMessage + " + " + g_pSWTlkTable->Fetch(42126, NULL, 0, 0);
            }
            if (nDetectionBonus3)
            {
                g_pTlkTable->SetCustomToken(0, CExoString(nDetectionBonus3));
                sMessage = sMessage + " + " + g_pSWTlkTable->Fetch(42127, NULL, 0, 0);
            }
            if (nDetectionBonus4)
            {
                g_pTlkTable->SetCustomToken(0, CExoString(nDetectionBonus4));
                sMessage = sMessage + " + " + g_pSWTlkTable->Fetch(42128, NULL, 0, 0);
            }
            if (nDetectionBonus5)
            {
                g_pTlkTable->SetCustomToken(0, CExoString(nDetectionBonus5));
                sMessage = sMessage + " + " + g_pSWTlkTable->Fetch(42129, NULL, 0, 0);
            }
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(sMessage, 0x80, 0);
            g_pTlkTable->SetCustomToken(0, sCreature);
            g_pTlkTable->SetCustomToken(1, CExoString(nStealth));
            g_pTlkTable->SetCustomToken(2, CExoString(nStealthRoll));
            g_pTlkTable->SetCustomToken(3, CExoString(nStealthModifier));
            sMessage = g_pSWTlkTable->Fetch(42122, NULL, 0, 0);

            if (nDetectionBonus1)
            {
                g_pTlkTable->SetCustomToken(0, CExoString(nStealthBonus));
                sMessage = sMessage + " + " + g_pSWTlkTable->Fetch(42125, NULL, 0, 0);
            }
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(sMessage, 0x80, 0);
        }
        return 1;
    }
    case CC_MESSAGE_MINE_DETECTION:
    {
        CExoString sCreature;
        CExoString sMine;
        unsigned long oidCreature = ReadOBJECTIDClient();
        unsigned long oidMine = ReadOBJECTIDClient();
        short nRoll = ReadSHORT(16);
        short nModifier = ReadSHORT(16);
        short nDifficulty = ReadSHORT(16);
        if (MessageReadOverflow(1))
            return 0;

        CExoString sMineText;
        short nTotal = nModifier + nRoll;
        g_pAppManager->GetClientExoApp()->GetObjectName(oidCreature, sCreature);
        g_pAppManager->GetClientExoApp()->GetObjectName(oidMine, sMine);
        g_pTlkTable->SetCustomToken(0, sCreature);
        g_pTlkTable->SetCustomToken(1, sMine);
        g_pTlkTable->SetCustomToken(2, CExoString(nTotal));
        g_pTlkTable->SetCustomToken(3, CExoString(nDifficulty));
        sMessage = g_pSWTlkTable->Fetch(42132, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(sMessage, 0x80, 1);
        g_pTlkTable->SetCustomToken(0, sCreature);
        g_pTlkTable->SetCustomToken(1, CExoString(nTotal));
        g_pTlkTable->SetCustomToken(2, CExoString(nRoll));
        g_pTlkTable->SetCustomToken(3, CExoString(nModifier));
        sMessage = g_pSWTlkTable->Fetch(42123, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToMsgBuffer(sMessage, 0x80, 0);
        return 1;
    }
    case CC_MESSAGE_FORCE_POINTS_SPENT:
    {
        CExoString sForcePowerName = ReadCExoString(32);
        int nBaseCost = ReadINT(32);
        int nCost = ReadINT(32);
        ReadINT(32);
        int nModifier = nCost - nBaseCost;
        if (nCost)
        {
            CExoString sCost;
            if (nModifier >= 0)
                sCost.Format(" %d (%d + %d ", nCost, nBaseCost, nModifier);
            else
                sCost.Format(" %d (%d - %d ", nCost, nBaseCost, abs(nModifier));
            sMessage = g_pTlkTable->GetSimpleString(42006) + sCost +
                g_pTlkTable->GetSimpleString(42008) + ")";
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        }
        return 1;
    }
    case CC_MESSAGE_ATTACK_SUMMARY:
    {
        CExoString sAttack;
        unsigned long oidAttacker = ReadOBJECTIDClient();
        unsigned long oidTarget = ReadOBJECTIDClient();
        int nResult = ReadINT(32);
        unsigned short nFeat = ReadWORD(16);
        int nRoll = ReadINT(32);
        int nModifier = ReadINT(32);
        int nDamage = ReadINT(32);
        BOOL bCritical = ReadINT(32);
        BOOL bSneak = ReadINT(32);
        BOOL bSpecial = ReadINT(32);
        int nEffect = ReadINT(32);
        BOOL bEffectResult = ReadBOOL();
        BOOL bAutomaticHit = ReadBOOL();
        BOOL bAutomaticMiss = ReadBOOL();
        if (MessageReadOverflow(1))
            return 0;
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidAttacker, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        if (nResult == 1 || nResult == 2 || nResult == 3)
            sAttack = g_pAppManager->GetClientExoApp()->GetGUIString(42043);
        else
            sAttack = g_pAppManager->GetClientExoApp()->GetGUIString(42044);
        g_pTlkTable->SetCustomToken(1, sAttack);
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidTarget, sObjectName))
            g_pTlkTable->SetCustomToken(2, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(2, sObjectName);
        }
        sMessage = g_pSWTlkTable->Fetch(42042, NULL, 0, 0) + ". ";
        if (nFeat)
        {
            CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
            unsigned long nStrRef = pFeat->m_nNameStrRef;
            g_pTlkTable->SetCustomToken(0, g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
            sMessage = sMessage + g_pSWTlkTable->Fetch(42046, NULL, 0, 0) + ". ";
        }
        if (nResult == 1 || nResult == 2 || nResult == 3)
            sAttack = g_pAppManager->GetClientExoApp()->GetGUIString(42133);
        else
            sAttack = g_pAppManager->GetClientExoApp()->GetGUIString(42134);
        g_pTlkTable->SetCustomToken(0, sAttack);
        g_pTlkTable->SetCustomToken(1, CExoString(nRoll));
        g_pTlkTable->SetCustomToken(2, CExoString(nModifier));
        if (nDamage < 0)
            nDamage = 0;
        g_pTlkTable->SetCustomToken(3, CExoString(nDamage));
        sMessage = sMessage + g_pSWTlkTable->Fetch(42119, NULL, 0, 0);
        if (bCritical)
            sMessage = sMessage + g_pSWTlkTable->Fetch(1511, NULL, 0, 0) + " ";
        if (bSneak)
            sMessage = sMessage + g_pSWTlkTable->Fetch(1459, NULL, 0, 0) + " ";
        if (bSpecial)
            sMessage = sMessage + g_pSWTlkTable->Fetch(42303, NULL, 0, 0) + " ";
        if (bAutomaticHit)
            sMessage = sMessage + g_pSWTlkTable->Fetch(42390, NULL, 0, 0) + " ";
        else if (bAutomaticMiss)
            sMessage = sMessage + g_pSWTlkTable->Fetch(42391, NULL, 0, 0) + " ";
        if (nResult == 8)
            sMessage = sMessage + g_pSWTlkTable->Fetch(42411, NULL, 0, 0) + " ";
        else if (nResult == 9)
            sMessage = sMessage + g_pSWTlkTable->Fetch(42421, NULL, 0, 0) + " ";
        if (nEffect)
        {
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidTarget, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            unsigned long nEffectString = 0;
            switch (nEffect)
            {
            case 1:
            case 16: nEffectString = bEffectResult ? 42072 : 42031; break;
            case 4: nEffectString = bEffectResult ? 42073 : 42032; break;
            case 7: nEffectString = bEffectResult ? 42074 : 42033; break;
            case 9: nEffectString = bEffectResult ? 42075 : 42034; break;
            case 2: nEffectString = bEffectResult ? 42076 : 42035; break;
            case 3: nEffectString = bEffectResult ? 42077 : 42036; break;
            case 5: nEffectString = bEffectResult ? 42078 : 42037; break;
            case 6: nEffectString = bEffectResult ? 42079 : 42038; break;
            case 10: nEffectString = bEffectResult ? 42080 : 42039; break;
            case 8: nEffectString = bEffectResult ? 42081 : 42040; break;
            case 14: nEffectString = bEffectResult ? 48177 : 48178; break;
            case 15: nEffectString = bEffectResult ? 48542 : 48541; break;
            case 18: nEffectString = bEffectResult ? 113791 : 113790; break;
            case 19: nEffectString = bEffectResult ? 124291 : 124290; break;
            }
            sAttack = g_pAppManager->GetClientExoApp()->GetGUIString(nEffectString);
            g_pTlkTable->SetCustomToken(1, sAttack);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42030, NULL, 0, 0);
        }
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 1);
        return 1;
    }
    case CC_MESSAGE_ATTACK_BREAKDOWN:
    {
        CExoString sHand;
        int nAttack = ReadINT(32);
        int nBase = ReadINT(32);
        ReadINT(32);
        int nAbility = ReadINT(32);
        int nAlternateAbility = ReadINT(32);
        int nFeat = ReadINT(32);
        int nFeatBonus = ReadINT(32);
        BOOL bOffHand = ReadINT(32);
        int nModifier1 = ReadINT(32);
        int nModifier2 = ReadINT(32);
        ReadINT(32);
        int nFeatBonus2 = ReadINT(32);
        int nFeat2 = ReadINT(32);
        int nModifier3 = ReadINT(32);
        int nModifier4 = ReadINT(32);
        int nModifier5 = ReadINT(32);
        int nModifier6 = ReadINT(32);
        int nRoll = ReadINT(32);
        int nModifier7 = ReadINT(32);
        BOOL bAutomaticHit = ReadINT(32);
        BOOL bAutomaticMiss = ReadINT(32);
        int nDualStrikeBonus = ReadINT(32);
        int nFeat3 = ReadINT(32);
        int nFeatBonus3 = ReadINT(32);
        int nSpell1 = ReadINT(32);
        int nSpellBonus1 = ReadINT(32);
        int nSpell2 = ReadINT(32);
        int nSpellBonus2 = ReadINT(32);
        int nCharismaModifier = ReadINT(32);
        int nSpell3 = ReadINT(32);
        int nSpellBonus3 = ReadINT(32);
        int nHandString = (bOffHand != FALSE) + 42314;
        sHand = g_pSWTlkTable->Fetch(nHandString, NULL, 0, 0);
        g_pTlkTable->SetCustomToken(0, sHand);
        g_pTlkTable->SetCustomToken(1, nAttack);
        sMessage = sMessage + g_pSWTlkTable->Fetch(42146, NULL, 0, 0);
        g_pTlkTable->SetCustomToken(0, nBase);
        sMessage = sMessage + g_pSWTlkTable->Fetch(42316, NULL, 0, 0);
        if (bAutomaticHit)
            sMessage = sMessage + " " + g_pSWTlkTable->Fetch(42390, NULL, 0, 0);
        else if (bAutomaticMiss)
            sMessage = sMessage + " " + g_pSWTlkTable->Fetch(42391, NULL, 0, 0);
        else
        {
            g_pTlkTable->SetCustomToken(0, nRoll);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42392, NULL, 0, 0);
            if (nModifier7)
            {
                g_pTlkTable->SetCustomToken(0, nModifier2 + nModifier7);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42333, NULL, 0, 0);
            }
            if (nModifier1)
            {
                g_pTlkTable->SetCustomToken(0, nModifier1);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42334, NULL, 0, 0);
            }
            if (nFeat && nFeatBonus)
            {
                CSWFeat* pFeat = g_pRules->GetFeat(nFeat);
                unsigned long nStrRef = pFeat->m_nNameStrRef;
                g_pTlkTable->SetCustomToken(0, g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
                g_pTlkTable->SetCustomToken(1, nFeatBonus);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nFeatBonus2)
            {
                CSWFeat* pFeat = g_pRules->GetFeat(nFeat2);
                unsigned long nStrRef = pFeat->m_nNameStrRef;
                g_pTlkTable->SetCustomToken(0, g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
                g_pTlkTable->SetCustomToken(1, nFeatBonus2);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nModifier3)
            {
                g_pTlkTable->SetCustomToken(0, nModifier3);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42330, NULL, 0, 0);
            }
            if (nModifier4)
            {
                g_pTlkTable->SetCustomToken(0, nModifier4);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42317, NULL, 0, 0);
            }
            if (nDualStrikeBonus)
            {
                g_pTlkTable->SetCustomToken(0, nDualStrikeBonus);
                sMessage = sMessage + g_pSWTlkTable->Fetch(48201, NULL, 0, 0);
            }
            if (nFeatBonus3)
            {
                CSWFeat* pFeat = g_pRules->GetFeat(nFeat3);
                unsigned long nStrRef = pFeat->m_nNameStrRef;
                g_pTlkTable->SetCustomToken(0, g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
                g_pTlkTable->SetCustomToken(1, nFeatBonus3);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nSpellBonus1)
            {
                CSWSpell* pSpell = g_pRules->GetSpell(nSpell1);
                unsigned long nStrRef = pSpell->m_nNameStrRef;
                g_pTlkTable->SetCustomToken(0, g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
                g_pTlkTable->SetCustomToken(1, nSpellBonus1);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nSpellBonus2)
            {
                CSWSpell* pSpell = g_pRules->GetSpell(nSpell2);
                unsigned long nStrRef = pSpell->m_nNameStrRef;
                g_pTlkTable->SetCustomToken(0, g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
                g_pTlkTable->SetCustomToken(1, nSpellBonus2);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nCharismaModifier)
            {
                g_pTlkTable->SetCustomToken(0, nCharismaModifier);
                sMessage = sMessage + g_pSWTlkTable->Fetch(126694, NULL, 0, 0);
            }
            if (nSpellBonus3)
            {
                CSWSpell* pSpell = g_pRules->GetSpell(nSpell3);
                unsigned long nStrRef = pSpell->m_nNameStrRef;
                g_pTlkTable->SetCustomToken(0, g_pAppManager->GetClientExoApp()->GetGUIString(nStrRef));
                g_pTlkTable->SetCustomToken(1, nSpellBonus3);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }

            CExoString sAbilityText;
            int nAbilityBonus;
            unsigned long nAbilityString;
            if (nAlternateAbility)
            {
                nAbilityBonus = nAlternateAbility;
                nAbilityString = 42375;
            }
            else
            {
                nAbilityBonus = nAbility;
                nAbilityString = 42154;
            }
            if (nAbilityBonus)
            {
                g_pTlkTable->SetCustomToken(0, nAbilityBonus);
                sMessage = sMessage + g_pSWTlkTable->Fetch(nAbilityString, NULL, 0, 0);
            }
            if (nModifier5)
            {
                g_pTlkTable->SetCustomToken(0, nModifier5);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42331, NULL, 0, 0);
            }
            if (nModifier6)
            {
                g_pTlkTable->SetCustomToken(0, nModifier6);
                sMessage = sMessage + g_pSWTlkTable->Fetch(42332, NULL, 0, 0);
            }
        }
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        break;
    }
    case CC_MESSAGE_THREAT_BREAKDOWN:
    {
        int nRoll = ReadINT(32);
        int nModifier = ReadINT(32);
        BOOL bDisplay = ReadINT(32);
        int nThreat = ReadINT(32);
        int nCritical = ReadINT(32);
        ReadINT(32);
        BOOL bSuccess = ReadINT(32);
        if (bDisplay)
        {
            g_pTlkTable->SetCustomToken(0, CExoString(nRoll));
            g_pTlkTable->SetCustomToken(1, CExoString(nModifier));
            CExoString sResult;
            sResult = g_pAppManager->GetClientExoApp()->GetGUIString(bSuccess ? 1392 : 1393);
            g_pTlkTable->SetCustomToken(2, sResult);
            g_pTlkTable->SetCustomToken(3, CExoString(nThreat));
            g_pTlkTable->SetCustomToken(4, CExoString(nCritical));
            sMessage = g_pSWTlkTable->Fetch(42148, NULL, 0, 0);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        }
        break;
    }
    case CC_MESSAGE_DEFENSE_BREAKDOWN:
    {
        int nDefense = ReadINT(32);
        int nBase = ReadINT(32);
        int nModifier1 = ReadINT(32);
        ReadINT(32);
        int nModifier2 = ReadINT(32);
        int nModifier3 = ReadINT(32);
        int nModifier4 = ReadINT(32);
        int nModifier5 = ReadINT(32);
        int nModifier6 = ReadINT(32);
        if (!nDefense)
            break;
        g_pTlkTable->SetCustomToken(0, nDefense);
        sMessage = g_pSWTlkTable->Fetch(42149, NULL, 0, 0);
        if (nBase)
        {
            g_pTlkTable->SetCustomToken(0, nBase);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42338, NULL, 0, 0);
        }
        if (nModifier1)
        {
            g_pTlkTable->SetCustomToken(0, nModifier1);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42339, NULL, 0, 0);
        }
        if (nModifier2)
        {
            g_pTlkTable->SetCustomToken(0, nModifier2);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42340, NULL, 0, 0);
        }
        if (nModifier3)
        {
            g_pTlkTable->SetCustomToken(0, nModifier3);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42341, NULL, 0, 0);
        }
        if (nModifier4)
        {
            g_pTlkTable->SetCustomToken(0, nModifier4);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42342, NULL, 0, 0);
        }
        if (nModifier5)
        {
            g_pTlkTable->SetCustomToken(0, nModifier5);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42343, NULL, 0, 0);
        }
        if (nModifier6)
        {
            g_pTlkTable->SetCustomToken(0, nModifier6);
            sMessage = sMessage + g_pSWTlkTable->Fetch(42427, NULL, 0, 0);
        }
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        break;
    }
    case CC_MESSAGE_DAMAGE_BREAKDOWN:
    {
        int anDamage[15] = {0};
        BOOL bFirst = TRUE;
        CExoString sDetails;
        int i;
        for (i = 0; i < 14; ++i)
        {
            if (i == 0 || i == 1 || i == 2)
            {
                int nPhysical = ReadINT(32);
                if (nPhysical > 0)
                    anDamage[2] += nPhysical;
            }
            else
                anDamage[i] = ReadINT(32);
        }
        int nTotal = ReadINT(32);
        ReadINT(32);
        int nModifier1 = ReadINT(32);
        ReadINT(32);
        int nModifier2 = ReadINT(32);
        ReadINT(32);
        int nModifier3 = ReadINT(32);
        int nModifier4 = ReadINT(32);
        int nModifier5 = ReadINT(32);
        int nReduction1 = ReadINT(32);
        int nReduction2 = ReadINT(32);
        ReadINT(32);
        ReadINT(32);
        ReadINT(32);
        int nSpellReduction = ReadINT(32);
        int nSpell = ReadINT(32);
        int nMiscEffectDamage = ReadINT(32);
        for (i = 0; i < 14; ++i)
        {
            unsigned long nString;
            int nDamage = anDamage[i];
            switch (i)
            {
            case 0: case 1: case 2: nString = 1423; break;
            case 3: nString = 1422; break;
            case 4: nString = 1440; break;
            case 5: nString = 1441; break;
            case 6: nString = 1442; break;
            case 7: nString = 1443; break;
            case 8: nString = 1444; break;
            case 9: nString = 1445; break;
            case 10: nString = 1446; break;
            case 11: nString = 1447; break;
            case 12: nString = 1448; break;
            case 13: nString = 41902; break;
            default: nString = 0; break;
            }
            if (nDamage > 0)
            {
                g_pTlkTable->SetCustomToken(0, nDamage);
                CExoString sDamage = g_pSWTlkTable->Fetch(nString, NULL, 0, 0);
                if (i == 12 || i == 0 || i == 1 || i == 2)
                {
                    if (!bFirst)
                        sDetails = sDamage + " + " + sDetails;
                    else
                    {
                        bFirst = FALSE;
                        sDetails = sDetails + sDamage;
                    }
                }
                else
                {
                    if (!bFirst)
                        sDetails = sDetails + " + " + sDamage;
                    else
                    {
                        bFirst = FALSE;
                        sDetails = sDetails + sDamage;
                    }
                }
            }
        }
        if (nTotal > 0)
        {
            if (nModifier1)
            {
                STR_RES cModifier;
                g_pTlkTable->SetCustomToken(0, nModifier1);
                sDetails = sDetails + " " + g_pSWTlkTable->Fetch(42154, NULL, 0, 0);
            }
            if (nModifier4)
            {
                g_pTlkTable->SetCustomToken(0, nModifier4);
                sDetails = sDetails + " " + g_pSWTlkTable->Fetch(42363, NULL, 0, 0);
            }
            if (nModifier2 > 0)
            {
                STR_RES cModifier;
                g_pTlkTable->SetCustomToken(0, nModifier2);
                sDetails = sDetails + " + " + g_pSWTlkTable->Fetch(42155, NULL, 0, 0);
            }
            if (nMiscEffectDamage)
            {
                STR_RES cModifier;
                g_pTlkTable->SetCustomToken(0, nMiscEffectDamage);
                sDetails = sDetails + " + " + g_pSWTlkTable->Fetch(113780, NULL, 0, 0);
            }
            if (nModifier3 > 0)
            {
                STR_RES cModifier;
                g_pTlkTable->SetCustomToken(0, nModifier3);
                sDetails = sDetails + " + " + g_pSWTlkTable->Fetch(42156, NULL, 0, 0);
            }
            if (nReduction1)
            {
                STR_RES cModifier;
                g_pTlkTable->SetCustomToken(0, nReduction1);
                sDetails = sDetails + " - " + g_pSWTlkTable->Fetch(42433, NULL, 0, 0);
            }
            if (nReduction2)
            {
                STR_RES cModifier;
                g_pTlkTable->SetCustomToken(0, nReduction2);
                sDetails = sDetails + " - " + g_pSWTlkTable->Fetch(42434, NULL, 0, 0);
            }
            if (nSpellReduction)
            {
                g_pTlkTable->SetCustomToken(0, g_pRules->m_pSpellArray->GetSpell(nSpell)->GetSpellNameText());
                g_pTlkTable->SetCustomToken(1, nSpellReduction);
                sDetails = sDetails + " - " + g_pSWTlkTable->Fetch(49125, NULL, 0, 0);
            }
            CExoString sTotal;
            if (nModifier5 > 0)
            {
                g_pTlkTable->SetCustomToken(0, nModifier5);
                sTotal = g_pSWTlkTable->Fetch(42386, NULL, 0, 0);
            }
            sTotal = sTotal + CExoString(nTotal);
            g_pTlkTable->SetCustomToken(0, sTotal);
            g_pTlkTable->SetCustomToken(1, sDetails);
            sMessage = g_pSWTlkTable->Fetch(42150, NULL, 0, 0);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        }
        break;
    }
    case CC_MESSAGE_EFFECT_APPLICATION_BREAKDOWN:
    {
        unsigned long oidObject = ReadOBJECTIDClient();
        ReadINT(32);
        int nEffect = ReadINT(32);
        ReadINT(32);
        ReadINT(32);
        ReadINT(32);
        ReadINT(32);
        ReadINT(32);
        ReadINT(32);
        int nResult = ReadINT(32);
        if (nResult == -1 || nResult == 1)
            break;
        CExoString sPrefix;
        sPrefix = g_pSWTlkTable->Fetch(42157, NULL, 0, 0);
        if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        unsigned long nResultString;
        switch (nResult)
        {
        default: nResultString = 42158; break;
        case 0: nResultString = 42158; break;
        case 1: nResultString = 42159; break;
        case 2: nResultString = 42160; break;
        }
        unsigned long nEffectString = 0;
        if (nEffect)
        {
            switch (nEffect)
            {
            case 1:
            case 16: nEffectString = 42031; break;
            case 4: nEffectString = 42032; break;
            case 7: nEffectString = 42033; break;
            case 9: nEffectString = 42034; break;
            case 2: nEffectString = 42035; break;
            case 3: nEffectString = 42036; break;
            case 5: nEffectString = 42037; break;
            case 6: nEffectString = 42038; break;
            case 10: nEffectString = 42039; break;
            case 8: nEffectString = 42040; break;
            case 14: nEffectString = 48178; break;
            case 15: nEffectString = 48541; break;
            case 18: nEffectString = 113790; break;
            case 19: nEffectString = 124290; break;
            }
            CExoString sEffect = g_pSWTlkTable->Fetch(nEffectString, NULL, 0, 0);
            g_pTlkTable->SetCustomToken(1, sEffect);
        }
        sMessage = sPrefix + g_pSWTlkTable->Fetch(nResultString, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        break;
    }
    case CC_MESSAGE_DEFLECT_BREAKDOWN:
    {
        unsigned long oidObject = ReadOBJECTIDClient();
        ReadINT(32);
        int nDifficulty = ReadINT(32);
        int nRoll = ReadINT(32);
        int nBase = ReadINT(32);
        int nFeatBonus = ReadINT(32);
        int nFeat = ReadINT(32);
        int nModifier1 = ReadINT(32);
        int nModifier2 = ReadINT(32);
        int nModifier3 = ReadINT(32);
        int nSpellBonus1 = ReadINT(32);
        int nSpell1 = ReadINT(32);
        int nSpellBonus2 = ReadINT(32);
        int nSpell2 = ReadINT(32);
        int nFeatBonus2 = ReadINT(32);
        int nFeat2 = ReadINT(32);
        int nFeatBonus3 = ReadINT(32);
        int nFeat3 = ReadINT(32);
        if (nRoll)
        {
            CExoString sDetails;
            GetSingleCustomTokenStringPart(nBase, 42316, sDetails);
            if (nFeatBonus)
            {
                g_pTlkTable->SetCustomToken(0, g_pRules->GetFeat(nFeat)->GetNameText());
                g_pTlkTable->SetCustomToken(1, nFeatBonus);
                sDetails = sDetails + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nFeatBonus2)
            {
                g_pTlkTable->SetCustomToken(0, g_pRules->GetFeat(nFeat2)->GetNameText());
                g_pTlkTable->SetCustomToken(1, nFeatBonus2);
                sDetails = sDetails + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nFeatBonus3)
            {
                g_pTlkTable->SetCustomToken(0, g_pRules->GetFeat(nFeat3)->GetNameText());
                g_pTlkTable->SetCustomToken(1, nFeatBonus3);
                sDetails = sDetails + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nSpellBonus1)
            {
                g_pTlkTable->SetCustomToken(0, g_pRules->GetSpell(nSpell1)->GetSpellNameText());
                g_pTlkTable->SetCustomToken(1, nSpellBonus1);
                sDetails = sDetails + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            if (nSpellBonus2)
            {
                g_pTlkTable->SetCustomToken(0, g_pRules->GetSpell(nSpell2)->GetSpellNameText());
                g_pTlkTable->SetCustomToken(1, nSpellBonus2);
                sDetails = sDetails + g_pSWTlkTable->Fetch(42318, NULL, 0, 0);
            }
            GetSingleCustomTokenStringPart(nModifier1, 42419, sDetails);
            GetSingleCustomTokenStringPart(nModifier2, 42420, sDetails);
            GetSingleCustomTokenStringPart(nModifier3, 42620, sDetails);
            if (g_pAppManager->GetClientExoApp()->GetObjectName(oidObject, sObjectName))
                g_pTlkTable->SetCustomToken(0, sObjectName);
            else
            {
                sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
                g_pTlkTable->SetCustomToken(0, sObjectName);
            }
            g_pTlkTable->SetCustomToken(1, nRoll);
            g_pTlkTable->SetCustomToken(2, sDetails);
            g_pTlkTable->SetCustomToken(3, nDifficulty);
            sMessage = g_pSWTlkTable->Fetch(42417, NULL, 0, 0);
            g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        }
        break;
    }
    case CC_MESSAGE_POISONED:
    {
        if (g_pAppManager->GetClientExoApp()->GetObjectName(ReadOBJECTIDClient(), sObjectName))
            g_pTlkTable->SetCustomToken(0, sObjectName);
        else
        {
            sObjectName = g_pAppManager->GetClientExoApp()->GetGUIString(649);
            g_pTlkTable->SetCustomToken(0, sObjectName);
        }
        int nPoison = ReadINT(32);
        g_pTlkTable->SetCustomToken(1, g_pTlkTable->GetSimpleString(nPoison));
        sMessage = g_pSWTlkTable->Fetch(47873, NULL, 0, 0);
        g_pAppManager->GetClientExoApp()->GetInGameGui()->AppendToCombatBuffer(sMessage, 0x80, 0);
        break;
    }
    }
    return 0;
}
// PC 0x006B90B0 GOG 0x006B8E90 Xbox 0x000851F0
BOOL CSWCMessage::HandleServerToPlayerSafeProjectile(unsigned char nMinor)
{
    int bSuccess;

    bSuccess = FALSE;
    if (nMinor == MESSAGE_SAFE_PROJECTILE_SPELL)
    {
        bSuccess = HandleServerToPlayerSafeProjectileSpell();
    }
    else if (nMinor == MESSAGE_SAFE_PROJECTILE_PROJECTILE)
    {
        bSuccess = HandleServerToPlayerSafeProjectileProjectile();
    }
    return bSuccess;
}
// PC 0x006B90D0 GOG 0x006B8EB0 Xbox 0x00085210
BOOL CSWCMessage::HandleServerToPlayerGuiInfoPopupMessage(unsigned char nMinor)
{
    if (NWCHANDLEMESSAGE_DEBUG)
    {
        HandleServerToPlayerChat(nMinor);
    }
    switch (nMinor)
    {
    case CSWSMessage::EXAMINE_GUI_ITEM_DATA:
        return TRUE;
    case CSWSMessage::EXAMINE_GUI_CREATURE_DATA:
        return FALSE;
    case MESSAGE_EXAMINE_GUI_PLACEABLE_DATA:
        return FALSE;
    case MESSAGE_EXAMINE_GUI_MINE_DATA:
        return FALSE;
    case CSWSMessage::EXAMINE_GUI_DOOR_DATA:
        return FALSE;
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::HandleServerToPlayerExamineGui_CreatureData()
{
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::HandleServerToPlayerExamineGui_ItemData()
{
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::HandleServerToPlayerExamineGui_PlaceableData()
{
    return FALSE;
}

// Dead code: not in the PC executable
int CSWCMessage::HandleServerToPlayerExamineGui_MineData()
{
    return 0;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::HandleServerToPlayerExamineGui_DoorData()
{
    return FALSE;
}
// PC 0x006B9110 GOG 0x006B8EF0 Xbox 0x00085250
BOOL CSWCMessage::HandleServerToPlayerCheatMessage(unsigned char nMinor)
{
    switch (nMinor)
    {
    case CHEAT_DO_NASTY:
        return HandleServerToPlayerCheat_DoNasty();
    case CHEAT_PONY_RIDE:
        return HandleServerToPlayerCheat_PonyRide();
    case CHEAT_DEBUG_MODE:
        return HandleServerToPlayerCheat_DebugMode();
    }
    return FALSE;
}
// PC 0x006B9190 GOG 0x006B8F70 Xbox 0x000852D0
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_AddQuest()
{
    if (NWCHANDLEMESSAGE_DEBUG)
    {
        HandleServerToPlayerGuiInfoPopupMessage(0);
    }
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();
    SJournalEntry entry;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    entry.m_lsName.AddString(
        g_pAppManager->m_pClientExoApp->GetClientLanguage(),
        ReadCExoLocStringClient(CResRef(), NULL), 0);
    entry.m_lsText.AddString(
        g_pAppManager->m_pClientExoApp->GetClientLanguage(),
        ReadCExoLocStringClient(CResRef(), NULL), 0);
    entry.m_nDate = ReadDWORD(32);
    entry.m_nTime = ReadDWORD(32);
    entry.m_sPlotID = ReadCExoString(32);
    entry.m_nState = ReadINT(32);
    entry.m_nPriority = ReadDWORD(32);
    entry.m_nPicture = ReadWORD(16);
    entry.m_bCompleted = ReadBOOL();
    entry.m_bNew = 1;
    entry.m_nPlotIndex = ReadINT(32);
    entry.m_nPlanetID = ReadINT(32);
    entry.m_nXP = ReadINT(32);
    pJournal->Add(entry, CSWSPlayerJournalQuestUpdates::QUEST_NEW);
    if (MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x0069FE90 GOG 0x0069FC70 Xbox 0x00070050
CSWCItem* CSWCMessage::CreateItem(unsigned long nBaseItem,
                                  unsigned char nVariation, char cPrefix)
{
    CSWCItem* pItem = new CSWCItem(nBaseItem);
    if (pItem == NULL)
    {
        return NULL;
    }
    CSWBaseItem* pBaseItem = g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem);
    if (pBaseItem == NULL)
    {
        return NULL;
    }
    CResRef cResRef;
    cResRef = pBaseItem->GetIconResRef(nVariation, cPrefix);
    if (!g_pExoResMan->Exists(cResRef, RESTYPE_TGA, (unsigned long*)NULL) &&
        !g_pExoResMan->Exists(cResRef, RESTYPE_TPC, (unsigned long*)NULL))
    {
        cResRef = CResRef(pBaseItem->m_resDefaultIcon);
        if (!g_pExoResMan->Exists(cResRef, RESTYPE_TGA, (unsigned long*)NULL) ||
            !g_pExoResMan->Exists(cResRef, RESTYPE_TPC, (unsigned long*)NULL))
        {
            CExoString sMessage;
            CExoString sIcon;
            CExoString sDefaultIcon;
            pBaseItem->GetIconResRef(nVariation, cPrefix).CopyToString(sIcon);
            cResRef.CopyToString(sDefaultIcon);
            sMessage.Format("Icon %s nor the default icon %s could be loaded.",
                            sIcon.CStr(), sDefaultIcon.CStr());
        }
    }
    pItem->m_cIconResRef = cResRef;
    pItem->m_nModelVariation = nVariation;
    pItem->m_nBodyVariation = cPrefix;
    cResRef = pBaseItem->GetModelResRef(nVariation, cPrefix);
    if (!g_pExoResMan->Exists(cResRef, RESTYPE_MDL, (unsigned long*)NULL))
    {
        cResRef = CResRef(pBaseItem->m_resDefaultModel);
        if (!g_pExoResMan->Exists(cResRef, RESTYPE_MDL, (unsigned long*)NULL))
        {
            CExoString sMessage;
            CExoString sModel;
            CExoString sDefaultModel;
            pBaseItem->GetModelResRef(nVariation, cPrefix).CopyToString(sModel);
            cResRef.CopyToString(sDefaultModel);
            sMessage.Format(
                "Model %s nor the default model %s could be loaded.",
                sModel.CStr(), sDefaultModel.CStr());
        }
    }
    pItem->m_cModelResRef = cResRef;
    return pItem;
}

// Dead code: not in the PC executable
int CSWCMessage::HandleServerToPlayerDialog(unsigned char nMinor)
{
    return 1;
}
// PC 0x006A0230 GOG 0x006A0010 Xbox 0x00070370
int CSWCMessage::HandleServerToPlayerCamera(unsigned char nMinor)
{
    unsigned char nFlags;
    float fYaw;
    float fDist;
    float fPitch;
    CAurCamera* pCamera;
    CClientOptions* pClientOptions;
    unsigned char nCameraMode;
    char szCommand[64];

    if (MessageReadOverflow(1))
    {
        return 0;
    }
    if (nMinor == MESSAGE_CAMERA_CHANGE_LOCATION)
    {
        nFlags = ReadBYTE(8);
        if (MessageReadOverflow(1))
        {
            return 0;
        }
        nMinor = nFlags & 1;
        if (nMinor != 0)
        {
            fYaw = ReadFLOAT(1.0f, 32);
        }
        if ((nFlags & 2) != 0)
        {
            fDist = ReadFLOAT(1.0f, 32);
        }
        if ((nFlags & 4) != 0)
        {
            fPitch = ReadFLOAT(1.0f, 32);
        }
        if ((nFlags & 8) != 0)
        {
            ReadBYTE(8);
        }
        if (MessageReadOverflow(1))
        {
            return 0;
        }
        if (g_pAppManager->m_pClientExoApp->GetModule() != NULL)
        {
            pCamera =
                g_pAppManager->m_pClientExoApp->GetModule()->m_pModuleCamera;
        }
        if (pCamera != NULL)
        {
            if (nMinor != 0)
            {
                sprintf(szCommand, "yaw %f", (fYaw - HALF_PI) * RAD_TO_DEG);
                pCamera->BehaviorMessage(szCommand);
            }
            if ((nFlags & 2) != 0)
            {
                sprintf(szCommand, "dist %f", fDist);
                pCamera->BehaviorMessage(szCommand);
            }
            if ((nFlags & 4) != 0)
            {
                sprintf(szCommand, "pitch %f", fPitch);
                pCamera->BehaviorMessage(szCommand);
                return 0;
            }
        }
    }
    else if (nMinor == MESSAGE_CAMERA_SET_MODE)
    {
        nCameraMode = ReadBYTE(8);
        if (!MessageReadOverflow(1))
        {
            pClientOptions = g_pAppManager->m_pClientExoApp->GetClientOptions();
            if (pClientOptions != NULL)
            {
                pClientOptions->SetCameraMode(nCameraMode);
            }
        }
    }
    return 0;
}
// PC 0x006A0400 GOG 0x006A01E0 Xbox 0x00070560
int CSWCMessage::HandleServerToPlayerArea(unsigned char nMinor)
{
    if (MessageReadOverflow(1))
        return 0;
    switch (nMinor)
    {
    case AREA_MESSAGE_WEATHER:
    {
        unsigned char nWeather = ReadBYTE(8);
        BOOL bEnabled = ReadBOOL();
        unsigned char nChance = ReadBYTE(8);
        CSWCModule* pModule = g_pAppManager->m_pClientExoApp->GetModule();
        if (pModule && pModule->m_pArea)
        {
            CSWCArea* pArea = pModule->m_pArea;
            if (bEnabled)
            {
                pArea->StartWeather(nWeather);
                if (nChance != 0)
                    pArea->m_nChanceRain = nChance;
            }
            else
                pArea->StopWeather(nWeather);
            return 1;
        }
        break;
    }
    case AREA_MESSAGE_VISUAL_EFFECT:
    {
        unsigned short nEffect = ReadWORD(16);
        Vector vPosition;
        vPosition.m_fX = ReadFLOAT(1.0f, 32);
        vPosition.m_fY = ReadFLOAT(1.0f, 32);
        vPosition.m_fZ = ReadFLOAT(1.0f, 32);
        CSWCModule* pModule = g_pAppManager->m_pClientExoApp->GetModule();
        if (pModule)
        {
            pModule->m_pArea->ApplyFireAndForgetVisualEffect(nEffect, vPosition);
            return 1;
        }
        break;
    }
    case AREA_MESSAGE_TRANSITION:
    {
        CSWCModule* pModule = g_pAppManager->m_pClientExoApp->GetModule();
        if (!pModule)
        {
            ClearReadMessage();
            return 0;
        }
        CSWCArea* pArea = pModule->m_pArea;
        CAurCamera* pCamera = pModule->m_pModuleCamera;
        if (!pArea || !pCamera)
        {
            ClearReadMessage();
            return 0;
        }
        CGameObject* pRemovedObject;
        g_pAppManager->GetClientExoApp()->GetGameObjectArray()->Delete(
            pArea->GetId(), &pRemovedObject);
        CExoString sCustomImage;
        unsigned char nImage = ReadBYTE(8);
        if (nImage == AREA_LOADSCREEN_CUSTOM)
            sCustomImage = ReadCExoString(32);
        CGuiAreaLoadscreen* pLoadScreen;
        {
            CExoString sImage;
            if (nImage == AREA_LOADSCREEN_RANDOM)
            {
                int nRows = g_pRules->Get2DArrays()->GetAreaTransition()->GetNumRows();
                if (nRows > AREA_LOADSCREEN_FIRST_TABLE_ROW)
                    nImage = rand() % (nRows - AREA_LOADSCREEN_FIRST_TABLE_ROW) +
                        AREA_LOADSCREEN_FIRST_TABLE_ROW;
            }
            if (nImage == AREA_LOADSCREEN_CUSTOM)
            {
                CClientExoAppInternal* pInternal =
                    g_pAppManager->GetClientExoApp()->m_pcExoAppInternal;
                pLoadScreen = pInternal->StartLoadBar(2, sCustomImage.CStr(), 1);
            }
            else
            {
                g_pRules->Get2DArrays()->GetAreaTransition()->GetCExoStringEntry(
                    nImage, "BMPResRef", &sImage);
                CClientExoAppInternal* pInternal =
                    g_pAppManager->GetClientExoApp()->m_pcExoAppInternal;
                pLoadScreen = pInternal->StartLoadBar(2, sImage.CStr(), 1);
            }
            g_pAppManager->m_pClientExoApp->GetModule()->Update(0.00000001f);
            SetClearColor("0 0 0");
            g_pExoBase->m_pcExoTimers->GetHighResolutionTimer();
            g_pAppManager->m_pClientExoApp->GetWorldTimer()->
                GetSnapshotTimeDifference();
        }
        g_pAppManager->m_pClientExoApp->EmptyHitcheckIgnoreList();
        UpdateScreen(0.05f, 0, 0);
        pArea->UnloadArea();
        float fX = ReadFLOAT(1.0f, 32);
        float fY = ReadFLOAT(1.0f, 32);
        float fZ = ReadFLOAT(1.0f, 32);
        float fYaw = ReadFLOAT(1.0f, 32);
        ReadBOOL();
        if (MessageReadOverflow(1))
        {
            ClearReadMessage();
            return 0;
        }
        BOOL bLoaded = pArea->LoadArea(pCamera, pLoadScreen, 1);
        if (!bLoaded)
        {
            ClearReadMessage();
            return 0;
        }
        CSWCCreature* pPlayer = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
        if (pPlayer)
        {
            Vector vPosition(fX, fY, fZ);
            pPlayer->SetPosition(vPosition);
            pPlayer->m_vDesiredPosition = vPosition;
            Vector vOrientation(cos(fYaw), sin(fYaw), 0.0f);
            pPlayer->SetOrientation(vOrientation);
            pPlayer->SetWayPoints(0, 0);
        }
        return 1;
    }
    }
    return 0;
}

// Dead code: not in the PC executable
int CSWCMessage::HandleServerToPlayerCharacterList(unsigned char nMinor)
{
    return 0;
}
// PC 0x006A08A0 GOG 0x006A0680 Xbox 0x000709A0
BOOL CSWCMessage::HandleServerToPlayerSetCustomToken(unsigned char nMinor)
{
    CExoString sToken;
    unsigned long nToken;
    unsigned long nCount;
    unsigned long i;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nMinor == CSWSMessage::CUSTOM_TOKEN_SINGLE)
    {
        nToken = ReadINT(32);
        sToken = ReadCExoString(32);
        g_pTlkTable->SetCustomToken(nToken, sToken);
    }
    else
    {
        if (nMinor != CSWSMessage::CUSTOM_TOKEN_LIST)
        {
            return FALSE;
        }
        nCount = ReadDWORD(32);
        for (i = 0; i < nCount; i++)
        {
            nToken = ReadINT(32);
            sToken = ReadCExoString(32);
            g_pTlkTable->SetCustomToken(nToken, sToken);
        }
    }
    if (!MessageReadOverflow(1) && MessageReadUnderflow(1) == 0)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A0A10 GOG 0x006A07F0 Xbox 0x00070AB0
BOOL CSWCMessage::HandleServerToPlayerCreatureUpdate_Add()
{

    Vector vOrientation;
    CSWCCreature* pPlayerCreature =
        g_pAppManager->m_pClientExoApp->GetPlayerCreature();
    BOOL bExisting = FALSE;
    unsigned long oidCreature = ReadOBJECTIDClient();
    unsigned char bInParty = ReadBYTE(8);
    float fX = ReadFLOAT(1.0f, 32);
    float fY = ReadFLOAT(1.0f, 32);
    float fZ = ReadFLOAT(1.0f, 32);
    vOrientation.m_fX = ReadFLOAT(1.0f, 32);
    vOrientation.m_fY = ReadFLOAT(1.0f, 32);
    vOrientation.m_fZ = ReadFLOAT(1.0f, 32);
    unsigned short nServerUpdateValue = ReadWORD(16);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    CSWCCreature* pCreature = pClientExoApp->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        bExisting = TRUE;
        pCreature->m_bFadeLocked = FALSE;
        if (pPlayerCreature != NULL)
        {
            pPlayerCreature->UpdateRelativePerception(oidCreature);
        }
        CSWCArea* pCreatureArea = pCreature->m_pArea;
        if (pCreatureArea->GetObjectsAtPositionVisible(pCreature->m_vPosition) == 1)
        {
            pCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 0, 0, 0);
        }
        else
        {
            pCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, 0, 0, 0);
        }
        pCreature->m_bVisibilityUpdated = TRUE;
    }
    pClientExoApp = g_pAppManager->m_pClientExoApp;
    CSWCArea* pArea = pClientExoApp->GetModule()->m_pArea;
    if (bExisting == FALSE)
    {
        pClientExoApp = g_pAppManager->m_pClientExoApp;
        pCreature = pClientExoApp->GetCreatureByGameObjectID(oidCreature);
        if (pCreature == NULL)
        {
            pCreature = new CSWCCreature;
            if (pCreature == NULL)
            {
                return FALSE;
            }
            pCreature->SetId(oidCreature);
            pCreature->SetArea(pArea);
            pCreature->SetInParty(bInParty == TRUE);
            Vector vPosition(fX, fY, fZ);
            pCreature->SetPosition(vPosition);
            pCreature->SetOrientation(vOrientation);
            pCreature->SetDesiredWalkOrientation(vOrientation);
            pCreature->SetDesiredStationaryOrientation(vOrientation);
            pCreature->m_vDesiredPosition = vPosition;
            pClientExoApp = g_pAppManager->m_pClientExoApp;
            if (pClientExoApp->GetGameObjectArray()->AddExternalObject(
                    oidCreature, (CGameObject*)pCreature, 1) != CGameObjectArray::SUCCESS)
            {
                return FALSE;
            }
            CClientAIMaster* pAIMaster =
                g_pAppManager->m_pClientExoApp->GetClientAIMaster();
            pAIMaster->AddObject(pCreature);
        }
        if (pPlayerCreature != NULL)
        {
            pPlayerCreature->UpdateRelativePerception(oidCreature);
        }
        pCreature->SetFadeState(CSWCObject::FADE_STATE_VISIBLE);
        pCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 0, 0, 0);
    }
    pCreature->AttachToScene(pArea->m_pScene);
    pCreature->m_nServerUpdateValue = nServerUpdateValue;
    pCreature->m_bFadeLocked = FALSE;
    return TRUE;
}
// PC 0x006A0D30 GOG 0x006A0B10 Xbox 0x00070D90
BOOL CSWCMessage::HandleServerToPlayerCreatureUpdate_VisEffect()
{

    Vector vSourcePosition;
    Vector vPosition;
    float fDuration = 0.0f;
    unsigned long oidDummy;
    unsigned long oidObject = ReadOBJECTIDClient();
    unsigned short nEffect = ReadWORD(16);
    if (MessageReadOverflow(1))
        return FALSE;

    vPosition.m_fX = ReadFLOAT(1.0f, 32);
    vPosition.m_fY = ReadFLOAT(1.0f, 32);
    vPosition.m_fZ = ReadFLOAT(1.0f, 32);
    if (CLoopingVisualEffect::GetIsBeam(nEffect))
    {
        unsigned long oidSource = ReadOBJECTIDClient();
        unsigned long oidTarget = ReadOBJECTIDClient();
        unsigned char nSourceNode = ReadBYTE(8);
        unsigned char nTargetNode = ReadBYTE(8);
        vSourcePosition.m_fX = ReadFLOAT(1.0f, 32);
        vSourcePosition.m_fY = ReadFLOAT(1.0f, 32);
        vSourcePosition.m_fZ = ReadFLOAT(1.0f, 32);
        if (oidObject == OBJECT_INVALID)
            fDuration = ReadFLOAT(1.0f, 32);
        if (MessageReadOverflow(1))
            return FALSE;

        CSWCObject* pSource = g_pAppManager->GetClientExoApp()->GetGameObject(oidSource);
        if (pSource == NULL ||
            (pSource->m_nObjectType != CGameObject::OBJECT_TYPE_CREATURE &&
             pSource->m_nObjectType != CGameObject::OBJECT_TYPE_PLACEABLE &&
             pSource->m_nObjectType != CGameObject::OBJECT_TYPE_DOOR))
        {
            CSWCCreature* pDummy = new CSWCCreature;
            if (pDummy == NULL)
                return FALSE;
            pDummy->m_nCameraFollowDelay = 0;
            if (pDummy->LoadModel("c_dummy", CSWCObject::MODEL_SLOT_DEFAULT, 0))
            {
                CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
                if (pArea != NULL)
                {
                    if (!g_pAppManager->GetClientExoApp()->GetGameObjectArray()->AddInternalObject(oidDummy, pDummy, 0))
                        return FALSE;
                    pDummy->SetId(oidDummy);
                    pDummy->SetArea(pArea);
                    CClientAIMaster* pAIMaster = g_pAppManager->GetClientExoApp()->GetClientAIMaster();
                    pAIMaster->AddObject(pDummy);
                    CAurScene* pScene = pArea->m_pScene;
                    pDummy->AttachToScene(pScene);
                    pDummy->SetPosition(vSourcePosition);
                    pDummy->m_vDesiredPosition = vSourcePosition;
                    pDummy->GetAppearance()->m_nAppearance = CCAppearanceInfo::APPEARANCE_SAFE_PROJECTILE_DUMMY;
                }
            }
            if (fDuration == 0.0f)
                pDummy->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 1, VISUAL_EFFECT_BEAM_DUMMY_DELAY, 0);
            else
                pDummy->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 1, (unsigned long)(fDuration * 1000.0f), 0);
            pDummy->m_bFadeLocked = TRUE;
        }

        CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
        if (pObject != NULL &&
            (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_CREATURE ||
             pObject->m_nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE ||
             pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR))
        {
            pObject = pObject->AsSWCObject();
        }
        else
        {
            CSWCCreature* pDummy = new CSWCCreature;
            if (pDummy == NULL)
                return FALSE;
            pDummy->m_nCameraFollowDelay = 0;
            if (pDummy->LoadModel("c_dummy", CSWCObject::MODEL_SLOT_DEFAULT, 0))
            {
                CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
                if (pArea != NULL)
                {
                    if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->AddInternalObject(oidDummy, pDummy, 0) != CGameObjectArray::SUCCESS)
                        return FALSE;
                    pDummy->SetId(oidDummy);
                    pDummy->SetArea(pArea);
                    CClientAIMaster* pAIMaster = g_pAppManager->GetClientExoApp()->GetClientAIMaster();
                    pAIMaster->AddObject(pDummy);
                    pDummy->AttachToScene(pArea->m_pScene);
                    pDummy->SetPosition(vPosition);
                    pDummy->m_vDesiredPosition = vPosition;
                    pDummy->GetAppearance()->m_nAppearance = CCAppearanceInfo::APPEARANCE_SAFE_PROJECTILE_DUMMY;
                }
            }
            if (fDuration == 0.0f)
                pDummy->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 1, VISUAL_EFFECT_BEAM_DUMMY_DELAY, 0);
            else
                pDummy->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 1, (unsigned long)(fDuration * 1000.0f), 0);
            pDummy->m_bFadeLocked = TRUE;
            pObject = pDummy;
        }
        if (fDuration == 0.0f)
        {
            if (oidObject == CGameObjectArray::INVALIDOBJID)
                pObject->AddVisualEffect(nEffect, 1, oidSource, oidTarget, nSourceNode, nTargetNode, vPosition);
            else
                pObject->AddVisualEffect(nEffect, 1, oidSource, oidTarget, nSourceNode, nTargetNode, Vector());
        }
        else
        {
            if (oidObject == CGameObjectArray::INVALIDOBJID)
                pObject->AddVisualEffect(nEffect, 0, oidSource, oidTarget, nSourceNode, nTargetNode, vPosition);
            else
                pObject->AddVisualEffect(nEffect, 0, oidSource, oidTarget, nSourceNode, nTargetNode, Vector());
        }
    }
    else
    {
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            return FALSE;
        if (oidObject == OBJECT_INVALID)
        {
            CSWCCreature* pDummy = new CSWCCreature;
            if (pDummy == NULL)
                return FALSE;
            pDummy->m_nCameraFollowDelay = 0;
            if (pDummy->LoadModel("c_dummy", CSWCObject::MODEL_SLOT_DEFAULT, 0))
            {
                CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
                if (pArea != NULL)
                {
                    if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->AddInternalObject(oidDummy, pDummy, 0) != CGameObjectArray::SUCCESS)
                        return FALSE;
                    pDummy->SetId(oidDummy);
                    pDummy->SetArea(pArea);
                    CClientAIMaster* pAIMaster = g_pAppManager->GetClientExoApp()->GetClientAIMaster();
                    pAIMaster->AddObject(pDummy);
                    pDummy->AttachToScene(pArea->m_pScene);
                    pDummy->SetPosition(vPosition);
                    pDummy->m_vDesiredPosition = vPosition;
                    pDummy->GetAppearance()->m_nAppearance = CCAppearanceInfo::APPEARANCE_SAFE_PROJECTILE_DUMMY;
                }
            }
            pDummy->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 1, VISUAL_EFFECT_DUMMY_DELAY, 0);
            pDummy->m_bFadeLocked = TRUE;
            pDummy->AddVisualEffect(nEffect, 1, OBJECT_INVALID, OBJECT_INVALID, 0, 0, vPosition);
        }
        else
        {
            CSWCObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
            if (pObject == NULL)
                return FALSE;
            pObject->AddVisualEffect(nEffect, 1, OBJECT_INVALID, OBJECT_INVALID, 0, 0, vPosition);
        }
    }
    return TRUE;
}
// PC 0x006A1460 GOG 0x006A1240 Xbox 0x00071480
BOOL CSWCMessage::HandleServerToPlayerCreatureUpdate_ControlObject(
    unsigned long oidObject)
{
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    pApp->SetCharacterChangeInProgress(0);
    CSWCCreature* pOldCreature = pApp->GetPlayerCreature();
    pApp->SetPlayerCreature(oidObject);
    if (pOldCreature != NULL)
    {
        unsigned long oidOldCreature = pOldCreature->m_nId;
        CSWCPlayer* pPlayer = pApp->GetPlayerByGameObjectID(oidOldCreature);
        if (pPlayer != NULL)
            pPlayer->m_oidControlledObject = oidObject;
    }
    CSWCCreature* pCreature = pApp->GetCreatureByGameObjectID(oidObject);
    if (pCreature == NULL)
    {
        return FALSE;
    }
    CSWCModule* pModule = pApp->GetModule();
    if (pModule == NULL)
    {
        return FALSE;
    }
    if (pModule->m_pModuleCamera == NULL)
    {
        return FALSE;
    }
    if (pOldCreature != pCreature)
    {
        pApp->GetPlayerByGameObjectID(oidObject);
        pCreature->m_pStats->GetMaxHitPoints();
        pApp->AttachPlayerGameObjectToArea();
        if (enablemodelrequest)
        {
            pCreature->m_bCameraFollowPending = TRUE;
            pCreature->m_bCameraFollowSnap = TRUE;
        }
        else
        {
            pModule->SetCameraFollow(pCreature->m_nId, 1);
        }
        if (pApp->GetModule()->m_pArea != NULL &&
            (pApp->GetModule()->m_pArea->m_nFlags & CSWArea::AREA_FLAG_HEAT_SHIMMER))
        {
            Vector vOffset;
            pCreature->AddVisualEffect(VFX_ARD_HEAT_SHIMMER, 0,
                                      OBJECT_INVALID, OBJECT_INVALID,
                                      0, 0, vOffset);
            if (pOldCreature != NULL)
            {
                pOldCreature->DeleteVisualEffect(VFX_ARD_HEAT_SHIMMER);
            }
        }
        SendPlayerToServerMessage(CONTROL_OBJECT_ACK_MAJOR,
                                 CONTROL_OBJECT_ACK_MINOR, NULL, 0);
    }
    else
    {
        if (enablemodelrequest)
        {
            pCreature->m_bCameraFollowPending = TRUE;
            pCreature->m_bCameraFollowSnap = TRUE;
        }
        else
        {
            pModule->SetCameraFollow(pCreature->m_nId, 1);
        }
    }
    return TRUE;
}
// PC 0x006A1600 GOG 0x006A13E0 Xbox 0x00071620
BOOL CSWCMessage::HandleServerToPlayerCreatureUpdate_Delete()
{

    unsigned long oidCreature = ReadOBJECTIDClient();
    BOOL bInstant = ReadBOOL();
    BOOL bHidden = ReadBOOL();
    unsigned long nFadeDuration = ReadDWORD(32);
    BOOL bDead = ReadBOOL();

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    unsigned long nFadeDelay = bInstant ? 0 : 45000;
    CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()
        ->GetCreatureByGameObjectID(oidCreature);
    if (pCreature != NULL)
    {
        CSWSCreature* pServerCreature = pCreature->GetServerCreature();
        if (!bDead)
        {
            if (bHidden)
            {
                pCreature->SetFadeState(CSWCObject::FADE_STATE_HIDDEN);
                pCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN,
                                               1, nFadeDelay, 0);
            }
            else
            {
                pCreature->SetFadeState(CSWCObject::FADE_STATE_VISIBLE);
                pCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN,
                                               1, nFadeDelay, nFadeDuration);
            }
        }
        else if (pCreature->m_pArea != NULL)
        {
            int nBodyBag;
            BOOL bFound;
            {
                CExoString sColumn("Body_Bag");
                unsigned short nAppearance =
                    pCreature->m_pAppearance->m_nAppearance;
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pAppearance = p2DArrays->m_pAppearance;
                bFound = pAppearance->GetINTEntry(nAppearance, sColumn,
                                                  &nBodyBag);
            }
            BOOL bCorpse;
            if (bFound)
            {
                CExoString sColumn("Corpse");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pBodyBag = p2DArrays->m_pBodyBag;
                bFound = pBodyBag->GetINTEntry(nBodyBag, sColumn, &bCorpse);
            }
            if (!bFound || !bCorpse)
            {
                pCreature->m_pArea->AddCorpse(pCreature->m_nId);
            }
        }
        pCreature->KillAllVisualEffects();
        pCreature->SetCombatState(0);
        pCreature->m_bInvisibilityVisualApplied = FALSE;
        if (pServerCreature != NULL || pCreature->m_pArea == NULL)
        {
            pCreature->m_bFadeLocked = TRUE;
        }
    }
    return TRUE;
}
// PC 0x006B9390 GOG 0x006B9170 Xbox 0x000854F0
int CSWCMessage::HandleServerToPlayerExportReply()
{

    CExoFile* pFile = NULL;
    CExoString sFilename;
    STR_RES strRes;
    CExoString sText;
    CExoString sFirstName;
    CExoString sLastName;

    sFirstName = ReadCExoLocStringClient(CResRef(), NULL);
    sLastName = ReadCExoLocStringClient(CResRef(), NULL);
    unsigned long nSize = ReadDWORD(32);
    void* pData = ReadVOIDPtr(nSize);

    if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        goto ExportFailed;
    {
        sFilename = "LOCALVAULT:";
        sFilename = sFilename + g_pAppManager->GetClientExoApp()
            ->GetPlayerCreature()->GetSaveCreatureFilename(sFirstName,
                                                          sLastName);
        pFile = new CExoFile(sFilename, RESTYPE_BIC, "wb");
    }
    if (pFile == NULL)
        goto ExportFailed;
    {
        pFile->Write(pData, nSize, 1);
        g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
            FEEDBACK_MESSAGE_CHARACTER_EXPORT_SUCCESS, NULL, "");
    }
    goto ExportDone;
ExportFailed:
    {
        g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
            FEEDBACK_MESSAGE_CHARACTER_EXPORT_FAILED, NULL, "");
    }
ExportDone:
    if (pFile != NULL)
        delete pFile;

    if (g_pAppManager->GetClientExoApp()->m_pcExoAppInternal
            ->m_nCharacterExportState ==
            CClientExoAppInternal::CHARACTER_EXPORT_PENDING)
    {
        CClientExoAppInternal* pInternal =
            g_pAppManager->GetClientExoApp()->m_pcExoAppInternal;
        pInternal->m_nCharacterExportState =
            CClientExoAppInternal::CHARACTER_EXPORT_IDLE;
    }
    return 1;
}
// PC 0x006B96B0 GOG 0x006B9490 Xbox 0x00085770
BOOL CSWCMessage::HandleServerToPlayerGuiQuickbar(unsigned char nMinor)
{
    unsigned char nButton;

    switch (nMinor)
    {
    case MESSAGE_GUI_QUICKBAR_SET_ALL_BUTTONS:
        return HandleServerToPlayerGuiQuickbar_SetButton(0, 1);
    case MESSAGE_GUI_QUICKBAR_SET_BUTTON:
        nButton = ReadBYTE(8);
        return HandleServerToPlayerGuiQuickbar_SetButton(nButton, 0);
    }
    return FALSE;
}
// PC 0x006B9700 GOG 0x006B94E0 Xbox 0x000857C0
BOOL CSWCMessage::HandleServerToPlayerMapPin(unsigned char nMinor)
{
    switch (nMinor)
    {
    case MESSAGE_MAP_PIN_ENABLED:
        return HandleServerToPlayerMapPinEnabled();
    case MESSAGE_MAP_PIN_REFERENCE_NUMBER:
        return HandleServerToPlayerMapPinReferenceNumber();
    }
    return FALSE;
}
// PC 0x006B9730 GOG 0x006B9510 Xbox 0x000857F0
BOOL CSWCMessage::HandleServerToPlayerDebugInfo_Creature(unsigned long oidObject)
{
    CExoString asEquippedItems[CSWInventory::TOTAL_SLOT_COUNT];
    CExoString sMessage;
    CExoString sLABEL;
    CExoString sTag;
    CExoString sFaction;
    CResRef cConversation;
    CExoString sAreaTag;
    char szBuffer[64];

    sTag = ReadCExoString(32);
    sFaction = ReadCExoString(32);
    cConversation = ReadCResRef(16);
    short nCurrentHP = ReadSHORT(16);
    short nMaxHP = ReadSHORT(16);
    short nArmorClass = ReadSHORT(16);
    int nAILevel = ReadINT(32);
    float fChallengeRating = ReadFLOAT(1.0f, 32);
    sAreaTag = ReadCExoString(32);
    unsigned long nEquipmentMask = ReadINT(32);
    int nEquippedItems = 0;
    unsigned long i;
    for (i = 0; i < CSWInventory::TOTAL_SLOT_COUNT; i++)
    {
        if (nEquipmentMask & (1 << i))
        {
            asEquippedItems[i] = ReadCExoString(32);
            nEquippedItems++;
        }
    }
    unsigned long nRepositoryItems = ReadINT(32);
    CExoString* psRepositoryItems = NULL;
    if (nRepositoryItems > 0)
    {
        psRepositoryItems = new CExoString[nRepositoryItems];
        if (psRepositoryItems == NULL)
            return FALSE;
    }
    for (i = 0; i < nRepositoryItems; i++)
        psRepositoryItems[i] = ReadCExoString(32);
    if (MessageReadOverflow(1))
        return FALSE;

    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidObject);
    if (pCreature == NULL)
        return FALSE;
    CSWCCreatureAppearance* pAppearance = pCreature->GetAppearance();
    CSWCCreatureStats* pStats = pCreature->GetStats();
    CSWCArea* pArea = pCreature->m_pArea;
    if (pAppearance == NULL || pStats == NULL || pArea == NULL)
        return FALSE;
    CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pGui == NULL)
        return FALSE;

    pGui->AppendToMsgBuffer("******************",
        CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    sMessage = "FirstName: ";
    sMessage = sMessage + pStats->GetFirstName();
    sMessage = sMessage + "    LastName: ";
    sMessage = sMessage + pStats->GetLastName();
    sMessage = sMessage + "    Tag: ";
    sMessage = sMessage + sTag;
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("FirstName: %s\n", pStats->GetFirstName().CStr());
    EXOLOG("LastName: %s\n", pStats->GetLastName().CStr());
    EXOLOG("Tag: %s\n", sTag.CStr());

    sMessage = "Conversation File: ";
    sMessage = sMessage + (char*)cConversation.GetResRef();
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("Conversation File: %s\n", cConversation.GetResRef());
    {
        CExoString sColumn = "LABEL";
        C2DA* pAppearanceTable = g_pRules->Get2DArrays()->m_pAppearance;
        pAppearanceTable->GetCExoStringEntry(
            pAppearance->m_nAppearance, sColumn, &sLABEL);
    }
    sMessage = "Appearance: ";
    sMessage = sMessage + sLABEL;
    sMessage = sMessage + "    Race: ";
    sMessage = sMessage + pStats->GetRaceString();
    sMessage = sMessage + "    Class: ";
    sMessage = sMessage + pStats->GetClassesString(' ');
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("Appearance: %s\n", sLABEL.CStr());
    EXOLOG("Race: %s\n", pStats->GetRaceString().CStr());
    EXOLOG("Class: %s\n", pStats->GetClassesString(' ').CStr());

    sMessage = "Faction: ";
    sMessage = sMessage + sFaction;
    sMessage = sMessage + "    AI Level: ";
    sMessage = sMessage + CExoString(nAILevel);
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("Faction: %s\n", sFaction.CStr());
    EXOLOG("AI Level: %s\n", CExoString(nAILevel));

    sMessage = "CurrentHP: ";
    sMessage = sMessage + CExoString(nCurrentHP);
    sMessage = sMessage + "    MaxHP: ";
    sMessage = sMessage + CExoString(nMaxHP);
    sMessage = sMessage + "    AC: ";
    sMessage = sMessage + CExoString(nArmorClass);
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("CurrentHP: %s\n", CExoString(pStats->GetCurrentHitPoints()).CStr());
    EXOLOG("MaxHP: %s\n", CExoString(pStats->GetMaxHitPoints()).CStr());
    EXOLOG("AC: %s\n", CExoString(pStats->GetArmorClass(0)).CStr());

    Vector vPosition = pCreature->m_vPosition;
    sprintf(szBuffer, "%.2f, %.2f, %.2f", vPosition.m_fX,
        vPosition.m_fY, vPosition.m_fZ);
    sMessage = "Area Name: ";
    sMessage = sMessage + pArea->m_sAreaName;
    sMessage = sMessage + "    Area Tag: ";
    sMessage = sMessage + sAreaTag;
    sMessage = sMessage + "    Pos: ";
    sMessage = sMessage + szBuffer;
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("%s\n", pArea->m_sAreaName.CStr());

    sMessage = "EquippedItems: ";
    sMessage = sMessage + CExoString(nEquippedItems);
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("EquippedItems: %s\n", CExoString(nEquippedItems).CStr());
    if (nEquipmentMask & INVENTORY_SLOT_HEAD)
    {
        sMessage = "    Head: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_HEAD];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("Head: %s\n", asEquippedItems[CSWInventory::SLOT_HEAD].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_ARMOUR)
    {
        sMessage = "    Chest: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_ARMOUR];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("Chest: %s\n", asEquippedItems[CSWInventory::SLOT_ARMOUR].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_BOOTS)
    {
        sMessage = "    Boots: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_BOOTS];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("Boots: %s\n", asEquippedItems[CSWInventory::SLOT_BOOTS].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_HANDS)
    {
        sMessage = "    Arms: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_HANDS];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("Arms: %s\n", asEquippedItems[CSWInventory::SLOT_HANDS].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_RIGHTHAND)
    {
        sMessage = "    RightHand: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_RIGHTHAND];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("RightHand: %s\n", asEquippedItems[CSWInventory::SLOT_RIGHTHAND].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_LEFTHAND)
    {
        sMessage = "    LeftHand: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_LEFTHAND];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("LeftHand: %s\n", asEquippedItems[CSWInventory::SLOT_LEFTHAND].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_LEFTRING)
    {
        sMessage = "    Cloak: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_LEFTRING];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("Cloak: %s\n", asEquippedItems[CSWInventory::SLOT_LEFTRING].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_NECK)
    {
        sMessage = "    RightForeArm: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_NECK];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("RightForeArm: %s\n", asEquippedItems[CSWInventory::SLOT_NECK].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_RIGHTRING)
    {
        sMessage = "    LeftForeArm: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_RIGHTRING];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("LeftForeArm: %s\n", asEquippedItems[CSWInventory::SLOT_RIGHTRING].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_BELT)
    {
        sMessage = "    Neck: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_BELT];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("Neck: %s\n", asEquippedItems[CSWInventory::SLOT_BELT].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_ARMS)
    {
        sMessage = "    Belt: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_ARMS];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("Belt: %s\n", asEquippedItems[CSWInventory::SLOT_ARMS].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_CREATUREWEAPON1)
    {
        sMessage = "    CWeapon1: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_CREATUREWEAPON1];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("CWeapon1: %s\n", asEquippedItems[CSWInventory::SLOT_CREATUREWEAPON1].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_CREATUREWEAPON2)
    {
        sMessage = "    CWeapon2: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_CREATUREWEAPON2];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("CWeapon2: %s\n", asEquippedItems[CSWInventory::SLOT_CREATUREWEAPON2].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_CREATUREWEAPON3)
    {
        sMessage = "    CWeapon3: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_CREATUREWEAPON3];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("CWeapon3: %s\n", asEquippedItems[CSWInventory::SLOT_CREATUREWEAPON3].CStr());
    }
    if (nEquipmentMask & INVENTORY_SLOT_CREATUREARMOUR)
    {
        sMessage = "    CArmor: ";
        sMessage = sMessage + asEquippedItems[CSWInventory::SLOT_CREATUREARMOUR];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("CArmor: %s\n", asEquippedItems[CSWInventory::SLOT_CREATUREARMOUR].CStr());
    }

    sMessage = "RepositoryItems: ";
    sMessage = sMessage + CExoString(nRepositoryItems);
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("RepositoryItems: %s\n", CExoString(nRepositoryItems).CStr());
    for (i = 0; i < nRepositoryItems; i++)
    {
        sMessage = "    ";
        sMessage = sMessage + psRepositoryItems[i];
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("%s\n", psRepositoryItems[i].CStr());
    }
    sMessage = "KnownSpells: ";
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    for (unsigned char nClass = 0; nClass < pStats->GetNumClasses(); nClass++)
    {
        CSWClass* pClass = &g_pRules->m_lstClasses[pStats->GetClass(nClass)];
        if (pClass != NULL)
        {
            sMessage = "    Class: ";
            sMessage = sMessage + pClass->GetNameText();
            pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
            EXOLOG("Class: %s\n", pClass->GetNameText().CStr());
        for (unsigned char nLevel = 0;
             nLevel < CSWCCreatureStats_ClassInfo::SPELL_LEVEL_COUNT; nLevel++)
            {
                unsigned short nSpells = pStats->GetNumberKnownSpells(nClass, nLevel);
            if (nSpells >= 1)
                {
                    sMessage = "        Level: ";
                    sMessage = sMessage + CExoString(nLevel);
                    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
                    EXOLOG("Level: %s\n", CExoString(nLevel).CStr());
                    if (CSWClass::IsJedi(pStats->GetClass(nClass)))
                    {
                        sMessage = "        SpellsPerDayLeft: ";
                        sMessage = sMessage + CExoString(pStats->GetSpellsPerDayLeft(nClass, nLevel));
                        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
                        EXOLOG("SpellsPerDayLeft: %s\n", CExoString(pStats->GetSpellsPerDayLeft(nClass, nLevel)).CStr());
                    }
                    for (i = 0; i < nSpells; i++)
                    {
                        unsigned long nKnownSpell = pStats->GetKnownSpell(nClass, nLevel, i);
                        if (g_pRules->m_pSpellArray->GetSpell(nKnownSpell) != NULL)
                        {
                            sMessage = "            ";
                            sMessage = sMessage + g_pRules->m_pSpellArray->GetSpell(nKnownSpell)->GetSpellNameText();
                            pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
                            EXOLOG("%s\n", g_pRules->m_pSpellArray->GetSpell(nKnownSpell)->GetSpellNameText().CStr());
                        }
                    }
                }
            }
        }
    }
    sprintf(szBuffer, "%.2f", fChallengeRating);
    sMessage = "ChallengeRating: ";
    sMessage = sMessage + szBuffer;
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    pGui->AppendToMsgBuffer("******************",
        CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    if (psRepositoryItems != NULL)
        delete[] psRepositoryItems;
    return TRUE;
}
// PC 0x006BB4E0 GOG 0x006BB2C0 Xbox 0x00086F90
BOOL CSWCMessage::HandleServerToPlayerAmbient(unsigned char nMinor)
{
    int bSuccess;

    switch (nMinor)
    {
    case MESSAGE_AMBIENT_MUSIC_PLAY:
        bSuccess = HandleServerToPlayerAmbientMusicPlay();
        break;
    case MESSAGE_AMBIENT_MUSIC_SET_DELAY:
        bSuccess = HandleServerToPlayerAmbientMusicSetDelay();
        break;
    case MESSAGE_AMBIENT_MUSIC_CHANGE_TRACK:
        bSuccess = HandleServerToPlayerAmbientMusicChangeTrack();
        break;
    case MESSAGE_AMBIENT_BATTLE_MUSIC_PLAY:
        bSuccess = HandleServerToPlayerAmbientBattleMusicPlay();
        break;
    case MESSAGE_AMBIENT_BATTLE_MUSIC_CHANGE:
        bSuccess = HandleServerToPlayerAmbientBattleMusicChange();
        break;
    case MESSAGE_AMBIENT_SOUND_LOOP_PLAY:
        bSuccess = HandleServerToPlayerAmbientSoundLoopPlay();
        break;
    case MESSAGE_AMBIENT_SOUND_LOOP_CHANGE:
        bSuccess = HandleServerToPlayerAmbientSoundLoopChange();
        break;
    case MESSAGE_AMBIENT_SOUND_VOLUME:
        bSuccess = HandleServerToPlayerAmbientSoundVolume();
        break;
    default:
        bSuccess = FALSE;
        break;
    }
    return bSuccess;
}
// PC 0x006BB560 GOG 0x006BB340 Xbox 0x00087010
BOOL CSWCMessage::HandleServerToPlayerGuiTimingEvent(unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_GUI_TIMING_EVENT_INFO:
        HandleServerToPlayerGuiTimingEvent_Info();
        break;
    }
    return !MessageReadOverflow(1) && MessageReadUnderflow(1) == 0;
}
// PC 0x006BB5B0 GOG 0x006BB390 Xbox 0x00087150
BOOL CSWCMessage::HandleServerToPlayerCreatureUpdate_Update(
    unsigned long oidObject, unsigned long nUpdateMask)
{
    CResRef cPortrait;
    Vector vPosition;
    Vector vOrientation;
    unsigned short nAnimation = 0;
    unsigned short nWayPointCount = 0;
    BOOL bCustomSpeed = FALSE;
    unsigned long oidPlayer;
    float fSpeed = 1.0f;
    unsigned char nAttackCount = 0;
    Vector vTargetPosition;
    unsigned long aoidAttackObjects[3];
    unsigned short anAttackDamageAmount[3];
    unsigned short anAttackCriticalMultiplier[3];
    unsigned short anAttackRoll[3];
    unsigned char anAttackType[3];
    unsigned short anAttackFlags[3];
    unsigned short anAttackDamage[3];
    int abAttackVisual[3];
    int abAttackImpact[3];
    unsigned char anAttackWeapon[3];
    unsigned long oidLockTarget;
    unsigned long nSpell;
    unsigned long nSpellFlags;
    unsigned long oidSpellTarget;
    unsigned char nSpellTargetType;

    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidObject);
    CSWCCreatureStats* pStats;
    if (pCreature != NULL)
        pStats = pCreature->GetStats();
    else
        pStats = NULL;

    BOOL bPosition = nUpdateMask & CREATURE_UPDATE_POSITION;
    if (bPosition)
    {
        vPosition.m_fX = ReadFLOAT(1.0f, 32);
        vPosition.m_fY = ReadFLOAT(1.0f, 32);
        vPosition.m_fZ = ReadFLOAT(1.0f, 32);
    }
    else if (pCreature != NULL)
        vPosition = pCreature->m_vPosition;

    BOOL bOrientation = nUpdateMask & CREATURE_UPDATE_ORIENTATION;
    if (bOrientation)
    {
        vOrientation.m_fX = ReadFLOAT(1.0f, 32);
        vOrientation.m_fY = ReadFLOAT(1.0f, 32);
        vOrientation.m_fZ = ReadFLOAT(1.0f, 32);
        if (ReadBYTE(8))
            oidLockTarget = ReadOBJECTIDClient();
        else
            oidLockTarget = CGameObjectArray::INVALIDOBJID;
        if (vOrientation.m_fZ * vOrientation.m_fZ +
            vOrientation.m_fY * vOrientation.m_fY +
            vOrientation.m_fX * vOrientation.m_fX < 0.00001f)
            vOrientation.m_fX = 1.0f;
    }
    else if (pCreature != NULL)
        vOrientation = pCreature->m_vOrientation;

    if (nUpdateMask & CREATURE_UPDATE_PORTRAIT)
    {
        CExoString sPrefix;
        CExoString sPortrait;
        unsigned short nPortrait = ReadWORD(16);
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
            pCreature->SetPortraitId(nPortrait);
        if (nPortrait >= PORTRAIT_ID_FIRST_RESERVED)
        {
            cPortrait = ReadCResRef(16);
            if (MessageReadOverflow(1))
                return FALSE;
            if (pCreature != NULL)
            {
                CSWCCreatureStats::CheckCustomPortrait(&cPortrait,
                    nPortrait == PORTRAIT_ID_CUSTOM_FEMALE);
                pCreature->SetPortrait(cPortrait);
            }
        }
        else
        {
            sPrefix = "po_";
            {
                CExoString sColumn("BaseResRef");
                C2DA* pPortraits = g_pRules->Get2DArrays()->m_pPortrait;
                pPortraits->GetCExoStringEntry(nPortrait, sColumn, &sPortrait);
            }
            sPortrait = sPrefix + sPortrait;
            cPortrait = sPortrait.CStr();
        }
    }

    if (pCreature != NULL)
    {
        nAnimation = pCreature->GetCurrentAnimation();
    }
    BOOL bAnimation = nUpdateMask & CREATURE_UPDATE_ANIMATION;
    if (bAnimation)
    {
        float fAnimationSpeed = ReadFLOAT(1.0f, 32);
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
            pCreature->m_fAnimationSpeed = fAnimationSpeed;
    }
    BOOL bSetAnimation = TRUE;
    if (bAnimation)
    {
        nAnimation = ReadWORD(16);
        if (nAnimation == 10009 || nAnimation == CREATURE_ANIMATION_MELEE_SEQUENCE)
        {
            nAttackCount = ReadBYTE(2);
            for (int i = 0; i < nAttackCount; ++i)
            {
                aoidAttackObjects[i] = ReadOBJECTIDClient();
                anAttackDamageAmount[i] = ReadWORD(16);
                anAttackCriticalMultiplier[i] = ReadWORD(16);
                anAttackRoll[i] = ReadWORD(16);
                anAttackType[i] = ReadBYTE(4);
                anAttackFlags[i] = ReadWORD(16);
                anAttackDamage[i] = ReadWORD(9);
                abAttackVisual[i] = ReadBOOL();
                abAttackImpact[i] = ReadBOOL();
                anAttackWeapon[i] = ReadBYTE(4);
            }
            if (MessageReadOverflow(1))
                return FALSE;
        }
        if (nAnimation == CREATURE_ANIMATION_CONJURE_1 ||
            nAnimation == CREATURE_ANIMATION_CONJURE_2 ||
            nAnimation == CREATURE_ANIMATION_CONJURE_3 ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_1 ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_2 ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_3 ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_4 ||
            nAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_11)
        {
            nSpell = ReadDWORD(32);
            unsigned long oidConjuringTarget = ReadOBJECTIDClient();
            if (MessageReadOverflow(1))
                return FALSE;
            if (pCreature != NULL)
            {
                pCreature->m_nConjuringSpell = nSpell;
                pCreature->m_oidConjuringTarget = oidConjuringTarget;
            }
        }
        if (nAnimation == CREATURE_ANIMATION_SPELLCAST_1 ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_2 ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_3 ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_4 ||
            nAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP ||
            nAnimation == CREATURE_ANIMATION_SPELLCAST_11)
        {
            nSpellTargetType = ReadBYTE(8);
            if (nSpellTargetType == 1)
                oidSpellTarget = ReadOBJECTIDClient();
            else if (nSpellTargetType == 2)
            {
                oidSpellTarget = OBJECT_INVALID;
                float fX = ReadFLOAT(1.0f, 32);
                float fY = ReadFLOAT(1.0f, 32);
                float fZ = ReadFLOAT(1.0f, 32);
                vTargetPosition = Vector(fX, fY, fZ);
            }
            nSpellFlags = ReadDWORD(32);
            if (MessageReadOverflow(1))
                return FALSE;
        }
    }
    else if (pCreature != NULL)
    {
        bSetAnimation = FALSE;
        nAnimation = pCreature->GetCurrentAnimation();
    }

    if ((nUpdateMask & CREATURE_UPDATE_VISUAL_EFFECTS) &&
        !HandleServerToPlayerUpdateVisualEffects(pCreature))
        return FALSE;

    unsigned char nWayPointSequence;
    BOOL bSkipMovement = FALSE;
    if (nUpdateMask & CREATURE_UPDATE_ANIMATION)
    {
        nWayPointSequence = ReadBYTE(8);
        if (pCreature != NULL)
            pCreature->m_nWayPointSequence = nWayPointSequence;
        else
            bSkipMovement = TRUE;
    }
    else
    {
        nWayPointSequence = 0;
        if (pCreature == NULL)
            bSkipMovement = TRUE;
    }

    unsigned short nOldAnimation;
    if (!bSkipMovement && pCreature != NULL)
    {
        if (bOrientation)
        {
            pCreature->SetDesiredStationaryOrientation(vOrientation);
            if (pCreature->m_bCustomSpeed &&
                pCreature->GetObjectId() != g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                pCreature->SetDesiredWalkOrientation(vOrientation);
            pCreature->SetLockOrientationToObject(oidLockTarget, 0);
        }
        nOldAnimation = pCreature->GetCurrentAnimation();
        if (!pCreature->AnimationStationary(nOldAnimation) &&
            pCreature->AnimationStationary(nAnimation) == 1 &&
            pCreature->AnimationLooping(nAnimation) == 1 &&
            nAnimation != CREATURE_ANIMATION_LOOPING_DEAD &&
            nAnimation != CREATURE_ANIMATION_DEAD1 &&
            nAnimation != CREATURE_ANIMATION_LOOPING_DEAD_PRONE &&
            nAnimation != CREATURE_ANIMATION_DIALOG_LISTEN &&
            nAnimation != CREATURE_ANIMATION_DIALOG_LISTEN_INJURED &&
            nAnimation != CREATURE_ANIMATION_DIALOG_SPEAK &&
            nAnimation != CREATURE_ANIMATION_DIALOG_SPEAK_INJURED &&
            nAnimation != 10039 && nAnimation != 10040 &&
            nAnimation != 10041 && nAnimation != 10042)
        {
            pCreature->SetLoopingAnimation(nAnimation);
            Vector* pEnd = pCreature->GetEndWayPoint();
            if (pEnd != NULL)
            {
                if (!bPosition)
                    bSkipMovement = TRUE;
                else
                {
                    Vector vDelta = *pEnd - vPosition;
                    if (vDelta.m_fY * vDelta.m_fY + vDelta.m_fX * vDelta.m_fX <= 0.00001f)
                        bSkipMovement = TRUE;
                }
            }
        }
    }

    if (!bSkipMovement)
    {
        if ((pCreature != NULL &&
             pCreature->AnimationStationary(nOldAnimation) == 1 &&
             pCreature->AnimationStationary(nAnimation) == 0 &&
             pCreature->m_vPosition * pCreature->m_vPosition <= 0.00001f) ||
            pCreature->m_bVisibilityUpdated == TRUE)
        {
            if (bPosition)
            {
                pCreature->SetPosition(vPosition);
                pCreature->m_vDesiredPosition = vPosition;
            }
            pCreature->m_bVisibilityUpdated = FALSE;
        }
        if (!pCreature->AnimationFireAndForget(nAnimation))
        {
            if (bSetAnimation)
                pCreature->SetAnimation(nAnimation, 0, 0);
        }
        else
        {
            if (bAnimation)
            {
                if (nAnimation == 10009 || nAnimation == CREATURE_ANIMATION_MELEE_SEQUENCE)
                {
                    CSWCCombatAttackData* pFirst = new CSWCCombatAttackData;
                    CSWCCombatAttackData* pAttack = pFirst;
                    for (int i = 0; i < nAttackCount; ++i)
                    {
                        pAttack->m_oidCreature = oidObject;
                        pAttack->m_nAttackRoll = anAttackRoll[i];
                        pAttack->m_nAttackResult = anAttackType[i];
                        pAttack->m_nAttackFlags = anAttackFlags[i];
                        pAttack->m_oidAttackObject = aoidAttackObjects[i];
                        pAttack->m_nDamageAmount = anAttackDamageAmount[i];
                        pAttack->m_nCriticalMultiplier = anAttackCriticalMultiplier[i];
                        pAttack->m_nDamage = anAttackDamage[i];
                        pAttack->m_bHit = 1;
                        pAttack->m_nImpactVisual = abAttackVisual[i];
                        pAttack->m_nImpactX = abAttackImpact[i];
                        pAttack->m_nImpactY = anAttackWeapon[i];
                        if (i < nAttackCount - 1)
                        {
                            pAttack->m_pNextAttack = new CSWCCombatAttackData;
                            pAttack = pAttack->m_pNextAttack;
                        }
                    }
                    pCreature->AddFireForgetAnimation(nAnimation, pFirst);
                }
                else if (nAnimation == CREATURE_ANIMATION_SPELLCAST_1 ||
                         nAnimation == CREATURE_ANIMATION_SPELLCAST_2 ||
                         nAnimation == CREATURE_ANIMATION_SPELLCAST_3 ||
                         nAnimation == CREATURE_ANIMATION_SPELLCAST_4 ||
                         nAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP ||
                         nAnimation == CREATURE_ANIMATION_SPELLCAST_11)
                {
                    if (nAnimation == CREATURE_ANIMATION_SPELLCAST_1)
                        pCreature->SetAnimation(CREATURE_ANIMATION_SPELLCAST_6, 0, 0);
                    else if (nAnimation == CREATURE_ANIMATION_SPELLCAST_2)
                        pCreature->SetAnimation(CREATURE_ANIMATION_SPELLCAST_7, 0, 0);
                    else if (nAnimation == CREATURE_ANIMATION_SPELLCAST_3)
                        pCreature->SetAnimation(CREATURE_ANIMATION_SPELLCAST_8, 0, 0);
                    else if (nAnimation == CREATURE_ANIMATION_SPELLCAST_4)
                        pCreature->SetAnimation(CREATURE_ANIMATION_SPELLCAST_9, 0, 0);
                    else if (nAnimation == CREATURE_ANIMATION_THROW_SABER_LOOP)
                        pCreature->SetAnimation(CREATURE_ANIMATION_SPELLCAST_10, 0, 0);
                    else if (nAnimation == CREATURE_ANIMATION_SPELLCAST_11)
                        pCreature->SetAnimation(CREATURE_ANIMATION_SPELLCAST_11, 0, 0);
                    CSWCCombatAttackData* pSpell = new CSWCCombatAttackData;
                    pSpell->m_nAttackState = nSpellTargetType;
                    pSpell->m_oidAttackObject = oidSpellTarget;
                    pSpell->m_vImpactPosition = vTargetPosition;
                    pSpell->m_nAttackIndex = nSpell;
                    pSpell->m_bHit = 4;
                    pSpell->m_nWeaponIndex = nSpellFlags;
                    pCreature->AddFireForgetAnimation(nAnimation, pSpell);
                }
            }
        }

        if (!pCreature->AnimationStationary(nAnimation))
        {
            if (bAnimation)
            {
                nWayPointCount = ReadWORD(16);
                if (nWayPointCount > 0)
                {
                    bCustomSpeed = ReadBOOL();
                    if (bCustomSpeed)
                        fSpeed = ReadFLOAT(1.0f, 32);
                }
            }
            else
            {
                unsigned short nOldWayPointCount;
                Vector* pOldWayPoints;
                unsigned short nCurrentWayPoint;
                pCreature->GetWayPoints(&nOldWayPointCount, &pOldWayPoints, &nCurrentWayPoint);
                nWayPointCount = nOldWayPointCount;
            }
            if (MessageReadOverflow(1))
                return FALSE;
        }
        else
        {
            if (bAnimation)
            {
                nWayPointCount = ReadWORD(16);
                if (nWayPointCount > 0)
                {
                    bCustomSpeed = ReadBOOL();
                    if (bCustomSpeed)
                        fSpeed = ReadFLOAT(1.0f, 32);
                }
            }
            if ((!bCustomSpeed && !pCreature->m_bCustomSpeed) ||
                !nWayPointSequence || pCreature->m_nLastWayPointSequence == nWayPointSequence)
            {
                pCreature->SetWayPoints(0, NULL);
                for (int i = 0; i < nWayPointCount; ++i)
                {
                    ReadFLOAT(1.0f, 32);
                    ReadFLOAT(1.0f, 32);
                    ReadFLOAT(1.0f, 32);
                }
                nWayPointCount = 0;
            }
        }
        if (nWayPointCount > 0)
        {
            pCreature->m_bCustomSpeed = bCustomSpeed || pCreature->m_bCustomSpeed;
            pCreature->m_fCustomSpeed = fSpeed;
        }
        {
            Vector vGroundNormal;
            if (!pCreature->AnimationStationary(nAnimation) && nWayPointCount > 0)
            {
                if (bAnimation)
                {
                    unsigned short nReceivedWayPointCount = nWayPointCount;
                    Vector* pWayPoints = new Vector[nReceivedWayPointCount];
                    if (pWayPoints == NULL)
                        return FALSE;
                    for (int i = 0; i < nReceivedWayPointCount; ++i)
                    {
                        pWayPoints[i].m_fX = ReadFLOAT(1.0f, 32);
                        pWayPoints[i].m_fY = ReadFLOAT(1.0f, 32);
                        pWayPoints[i].m_fZ = ReadFLOAT(1.0f, 32);
                        if (MessageReadOverflow(1))
                            return FALSE;
                    }
                    BOOL bEvaluateWayPoints = TRUE;
                    Vector* pEnd = pCreature->GetEndWayPoint();
                    if (pEnd != NULL)
                    {
                        Vector vLast = pWayPoints[nReceivedWayPointCount - 1];
                        Vector vDifference;
                        vDifference = *pEnd - vLast;
                        if (vDifference.m_fY * vDifference.m_fY +
                            vDifference.m_fX * vDifference.m_fX <= 0.00001f)
                        {
                            bEvaluateWayPoints = FALSE;
                            Vector vDifference2;
                            vDifference2 = pCreature->m_vPosition - vLast;
                            vDifference2.m_fZ = 0.0f;
                            if (vDifference2 * vDifference2 <= 0.00001f)
                                pCreature->SetAnimation(pCreature->GetLoopingAnimation(), 0, 0);
                        }
                    }
                    if (bEvaluateWayPoints)
                        pCreature->EvaluateNewWayPoints(nReceivedWayPointCount, pWayPoints,
                                                        nWayPointSequence, vPosition);
                    delete[] pWayPoints;
                }
                if (bOrientation && oidLockTarget == CGameObjectArray::INVALIDOBJID)
                    pCreature->SetLockOrientationToObject(oidLockTarget, 0);
            }
            else if (!pCreature->m_bCustomSpeed || !nWayPointSequence ||
                     pCreature->m_nLastWayPointSequence == nWayPointSequence)
            {
                if (pCreature->m_pArea != NULL)
                    pCreature->ComputeZValue(pCreature->m_pArea, &vPosition,
                                             vPosition.m_fZ, &vGroundNormal);
                if (bPosition)
                {
                    Vector vDifference = pCreature->m_vDesiredPosition - vPosition;
                    if (vDifference * vDifference > 0.00001f)
                    {
                        pCreature->m_vDesiredPosition = vPosition;
                        pCreature->ResetDesiredPositionTimer();
                        pCreature->SetGroundNormal(vGroundNormal);
                    }
                    vDifference = pCreature->m_vPosition - vPosition;
                    if (pCreature->m_vPosition * pCreature->m_vPosition <= 0.00001f ||
                        vDifference * vDifference >= 36.0f)
                    {
                        pCreature->SetPosition(vPosition);
                        pCreature->SetGroundNormal(vGroundNormal);
                        if (bOrientation)
                            pCreature->SetOrientation(vOrientation);
                    }
                }
            }
        }
    }
    else
    {
        if (bAnimation)
        {
            nWayPointCount = ReadWORD(16);
            if (nWayPointCount > 0)
            {
                bCustomSpeed = ReadBOOL();
                if (bCustomSpeed)
                    fSpeed = ReadFLOAT(1.0f, 32);
                if (pCreature != NULL)
                {
                    pCreature->m_bCustomSpeed = bCustomSpeed || pCreature->m_bCustomSpeed;
                    pCreature->m_fCustomSpeed = fSpeed;
                }
            }
        }
        if ((nUpdateMask & CREATURE_UPDATE_ANIMATION) && nWayPointCount > 0)
            for (int i = nWayPointCount; i > 0; --i)
            {
                ReadFLOAT(1.0f, 32);
                ReadFLOAT(1.0f, 32);
                ReadFLOAT(1.0f, 32);
            }
    }

    if (nUpdateMask & CREATURE_UPDATE_COMBAT_STATE)
    {
        unsigned short nOverlayState = ReadWORD(16);
        unsigned char nReadyState = ReadBYTE(8);
        unsigned short nMovementFlags = ReadWORD(16);
        unsigned char nReputationToPlayer = ReadBYTE(8);
        unsigned char nStealth = ReadBYTE(8);
        BOOL bSuppressAnimation = ReadBOOL();
        BOOL bCombatState = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        unsigned long oidTarget = nReadyState == 2 ? ReadOBJECTIDClient() : OBJECT_INVALID;
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
        {
            if (nStealth == 1)
            {
                if (pCreature->m_nStealthState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(85, pMessage, "");
                    if (pCreature->GetObjectId() == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                    {
                        CResRef cSound("sdr_invisible");
                        g_pExoSound->Play3DOneShotSound(cSound, pCreature->m_vPosition, 0.0f,
                            CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
                    }
                }
                pCreature->SetStealthState(1, bSuppressAnimation);
            }
            else if (nStealth == 0)
            {
                if (pCreature->m_nStealthState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(86, pMessage, "");
                    if (pCreature->GetObjectId() == g_pAppManager->GetClientExoApp()->GetPlayerCreatureId())
                    {
                        CResRef cSound("sdr_invisible");
                        g_pExoSound->Play3DOneShotSound(cSound, pCreature->m_vPosition, 0.0f,
                            CExoSound::PRIORITY_GROUP_GUI, 0, 0, 0.0f, 0.0f);
                    }
                }
                pCreature->SetStealthState(0, bSuppressAnimation);
            }
        }
        if (!nOverlayState)
        {
            if (pCreature != NULL)
            {
                if (!g_pAppManager->GetClientExoApp()->GetPlayerByGameObjectID(pCreature->GetObjectId()) &&
                    !pCreature->m_bDeadSelectable)
                    g_pAppManager->GetClientExoApp()->AddObjectToHitcheckIgnoreList(pCreature->GetObjectId());
                pCreature->ComputeWeaponOverlays(0, 0);
                unsigned long oidItem = pCreature->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND);
                CSWCItem* pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
                if (pItem != NULL)
                    pItem->PowerItem(0, 0, 1, 0);
                oidItem = pCreature->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND);
                pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
                if (pItem != NULL)
                    pItem->PowerItem(0, 0, 1, 0);
                if (g_pAppManager->GetClientExoApp()->GetSWParty()->IsPartyMember(pCreature->GetObjectId()) &&
                    g_pAppManager->GetClientExoApp()->GetSWParty()->GetNumCharacters() > 1)
                    g_pAppManager->GetClientExoApp()->ShowTutorialWindow(15, OBJECT_INVALID, OBJECT_INVALID, 0);
            }
        }
        else
        {
            if (pCreature != NULL)
                g_pAppManager->GetClientExoApp()->RemoveObjectFromHitcheckIgnoreList(pCreature->GetObjectId());
        }
        if (pCreature != NULL)
        {
            pCreature->m_nWeaponOverlayState = nOverlayState;
            pCreature->m_nReadyAnimationState = nReadyState;
            pCreature->m_nMovementFlags = nMovementFlags;
            pCreature->m_nReputationToPlayer = nReputationToPlayer;
            pCreature->m_oidCombatTarget = oidTarget;
            pCreature->SetCombatState(bCombatState);
            if (bCombatState && pCreature->m_bInParty &&
                g_pAppManager->GetClientExoApp()->GetClientOptions()->GetCameraMode() == CClientOptions::CAMERA_MODE_WORLD_CLICK_DISABLED)
            {
                g_bShowIndicator = TRUE;
                g_pAppManager->GetClientExoApp()->GetModule()->RestoreCamera();
                g_pAppManager->GetClientExoApp()->SetInputClass(INPUT_CLASS_GAME, 1);
            }
            g_pAppManager->GetClientExoApp()->GetInGameGui();
        }
    }
    if (nUpdateMask & CREATURE_UPDATE_SPEED)
    {
        float fWalkSpeed = ReadFLOAT(1.0f, 32);
        float fDriveSpeed = ReadFLOAT(1.0f, 32);
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
        {
            pCreature->m_fWalkSpeed = fWalkSpeed;
            pCreature->m_fDriveSpeed = fDriveSpeed;
            pCreature->GetAppearance()->m_fDriveMaxSpeed = fDriveSpeed * 0.001f;
            if (pCreature->GetAppearance()->GetRunLooksAwfulRate() > fDriveSpeed)
                pCreature->SetRunLooksAwful(1);
            else
                pCreature->SetRunLooksAwful(0);
        }
    }
    if (nUpdateMask & CREATURE_UPDATE_AREA)
    {
        ReadOBJECTIDClient();
        if (MessageReadOverflow(1))
            return FALSE;
    }
    if (nUpdateMask & CREATURE_UPDATE_COARSE_POSITION)
    {
        ReadINT(10);
        ReadINT(10);
        if (MessageReadOverflow(1))
            return FALSE;
    }
    if (nUpdateMask & CREATURE_UPDATE_HIT_POINTS)
    {
        short nCurrent = ReadSHORT(16);
        short nBase = ReadSHORT(16);
        short nBonus = ReadSHORT(16);
        short nMax = ReadSHORT(16);
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
        {
            pCreature->GetStats()->m_nHitPointsBase = nBase;
            pCreature->GetStats()->m_nHitPointBonus = nBonus;
            pCreature->GetStats()->m_nCurrentHitPoints = nCurrent;
            pCreature->GetStats()->m_nMaxHitPoints = nMax;
        }
    }
    if (nUpdateMask & CREATURE_UPDATE_FORCE_POINTS)
    {
        short nCurrent = ReadSHORT(16);
        short nBase = ReadSHORT(16);
        short nBonus = ReadSHORT(16);
        short nMax = ReadSHORT(16);
        if (MessageReadOverflow(1))
            return FALSE;
        CSWCCreature* pUpdatedCreature = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidObject);
        if (pUpdatedCreature != NULL)
        {
            pUpdatedCreature->GetStats()->m_nForcePointsBase = nBase;
            pUpdatedCreature->GetStats()->m_nForcePointBonus = nBonus;
            pUpdatedCreature->GetStats()->m_nCurrentForcePoints = nCurrent;
            pUpdatedCreature->GetStats()->m_nMaxForcePoints = nMax;
            CAurObject* pModel = pUpdatedCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 0);
            if (pModel != NULL)
                pModel->SetForcePoints(nMax);
            pModel = pUpdatedCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, 0);
            if (pModel != NULL)
                pModel->SetForcePoints(nMax);
        }
    }
    if (nUpdateMask & CREATURE_UPDATE_NAMES)
    {
        CExoString sFirstName = ReadCExoLocStringClient(CResRef(), NULL);
        CExoString sLastName = ReadCExoLocStringClient(CResRef(), NULL);
        if (MessageReadOverflow(1))
            return FALSE;
    }
    if (nUpdateMask & CREATURE_UPDATE_PARTY_STATUS)
    {
        BOOL bPartyMember = ReadBOOL();
        BOOL bSelectable = ReadBOOL();
        BOOL bAvailable = ReadBOOL();
        BOOL bLocked = ReadBOOL();
        BOOL bHasStatusObject = ReadBOOL();
        unsigned long oidStatus = OBJECT_INVALID;
        CExoString sStatus;
        CExoString sStatusDescription;
        if (bHasStatusObject)
        {
            oidStatus = ReadOBJECTIDClient();
            sStatus = ReadCExoLocStringClient(CResRef(), NULL);
            sStatusDescription = ReadCExoLocStringClient(CResRef(), NULL);
        }
        ReadBOOL();
        ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
        {
            if (pCreature->GetPartyStatus() == NULL)
                pCreature->m_pPartyStatus = new CSWCCreaturePartyStatus;
            pCreature->GetPartyStatus()->m_bPartyMember = bPartyMember;
            pCreature->GetPartyStatus()->m_bSelectable = bSelectable;
            pCreature->GetPartyStatus()->m_bAvailable = bAvailable;
            pCreature->GetPartyStatus()->m_bLocked = bLocked;
            pCreature->GetPartyStatus()->m_bHasStatusObject = bHasStatusObject;
            if (bHasStatusObject)
            {
                pCreature->GetPartyStatus()->m_oidStatusObject = oidStatus;
                pCreature->GetPartyStatus()->m_sStatusName = sStatus;
            }
        }
    }
    if (nUpdateMask & CREATURE_UPDATE_PERCEPTION)
    {
        CExoArrayList<CSWVisibilityNode*>& lstVisibility = pCreature->m_lstVisibilityList;
        CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        if (pPlayer == NULL)
            oidPlayer = OBJECT_INVALID;
        else
            oidPlayer = pPlayer->m_nId;
        BOOL bSeen = ReadBOOL();
        BOOL bHeard = ReadBOOL();
        BOOL bInvisible = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
        {
            CSWVisibilityNode* pNode;
            BOOL bFound = FALSE;
            int nVisibilityCount = lstVisibility.num;
            for (int i = 0; i < nVisibilityCount; ++i)
            {
                pNode = lstVisibility.element[i];
                unsigned long oidNode = pNode->m_oidObject;
                if (oidNode == oidPlayer)
                {
                    bFound = TRUE;
                    break;
                }
            }
            if (oidPlayer == oidObject)
            {
                if (!bFound)
                {
                    pNode = new CSWVisibilityNode;
                    pNode->m_oidObject = oidPlayer;
                    pNode->m_bSeen = 1;
                    pNode->m_bHeard = 1;
                    pNode->m_bInvisible = bInvisible;
                    lstVisibility.Add(pNode);
                    pCreature->UpdateRelativePerception(pNode);
                }
                else
                {
                    pNode->m_bSeen = 1;
                    pNode->m_bHeard = 1;
                    pNode->m_bInvisible = bInvisible;
                    pCreature->UpdateRelativePerception(pNode);
                }
            }
            else if (!bFound)
            {
                while (lstVisibility.num > 0)
                {
                    CSWVisibilityNode* pOldNode =
                        lstVisibility.element[0];
                    if (pOldNode != NULL)
                        delete pOldNode;
                    lstVisibility.DelIndex(0);
                }
                if (oidPlayer != OBJECT_INVALID)
                {
                    pNode = new CSWVisibilityNode;
                    pNode->m_oidObject = oidPlayer;
                    pNode->m_bSeen = bSeen;
                    pNode->m_bHeard = bHeard;
                    pNode->m_bInvisible = bInvisible;
                    lstVisibility.Add(pNode);
                }
            }
            else
            {
                pNode->m_bSeen = bSeen;
                pNode->m_bHeard = bHeard;
                pNode->m_bInvisible = bInvisible;
            }
        }
    }
    if (nUpdateMask & CREATURE_UPDATE_STATES)
    {
        unsigned char nStates = ReadBYTE(8);
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
        {
            if (nStates & 1)
            {
                if (pCreature->m_nDetectState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(83, pMessage, "");
                }
                pCreature->m_nDetectState = 1;
            }
            else if (!(nStates & 1))
            {
                if (pCreature->m_nDetectState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(84, pMessage, "");
                }
                pCreature->m_nDetectState = 0;
            }
            if (nStates & 2)
            {
                if (pCreature->m_nStealthState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(85, pMessage, "");
                }
                pCreature->SetStealthState(1, 0);
            }
            else if (!(nStates & 2))
            {
                if (pCreature->m_nStealthState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(86, pMessage, "");
                }
                pCreature->SetStealthState(0, 0);
            }
            if (nStates & 4)
            {
                if (pCreature->m_nParryState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(87, pMessage, "");
                }
                pCreature->m_nParryState = 1;
            }
            else if (!(nStates & 4))
            {
                if (pCreature->m_nParryState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(88, pMessage, "");
                }
                pCreature->m_nParryState = 0;
            }
            if (nStates & 8)
            {
                if (pCreature->m_nPowerAttackState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(89, pMessage, "");
                }
                pCreature->m_nPowerAttackState = 1;
            }
            else if (!(nStates & 8))
            {
                if (pCreature->m_nPowerAttackState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(90, pMessage, "");
                }
                pCreature->m_nPowerAttackState = 0;
            }
            if (nStates & 16)
            {
                if (pCreature->m_nImprovedPowerAttackState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(91, pMessage, "");
                }
                pCreature->m_nImprovedPowerAttackState = 1;
            }
            else if (!(nStates & 16))
            {
                if (pCreature->m_nImprovedPowerAttackState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(92, pMessage, "");
                }
                pCreature->m_nImprovedPowerAttackState = 0;
            }
            if (nStates & 64)
            {
                if (pCreature->m_nRapidShotState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(166, pMessage, "");
                }
                pCreature->m_nRapidShotState = 1;
            }
            else if (!(nStates & 64))
            {
                if (pCreature->m_nRapidShotState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(167, pMessage, "");
                }
                pCreature->m_nRapidShotState = 0;
            }
            if (nStates & 32)
            {
                if (pCreature->m_nFlurryState == 0)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(168, pMessage, "");
                }
                pCreature->m_nFlurryState = 1;
            }
            else if (!(nStates & 32))
            {
                if (pCreature->m_nFlurryState == 1)
                {
                    CSWCCMessageData* pMessage = new CSWCCMessageData;
                    pMessage->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(169, pMessage, "");
                }
                pCreature->m_nFlurryState = 0;
            }
        }
    }
    if (nUpdateMask & CREATURE_UPDATE_STATS_BYTE)
    {
        unsigned char nValue = ReadBYTE(8);
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
            pCreature->GetStats()->m_nMovementRate = nValue;
    }
    if (nUpdateMask & CREATURE_UPDATE_CLASSES)
    {
        CExoString sSubRace;
        unsigned short nRace = ReadWORD(16);
        sSubRace = ReadCExoString(32);
        unsigned char nSubraceIndex = ReadBYTE(8);
        unsigned char nGender = ReadBYTE(8);
        short nAlignment = ReadSHORT(16);
        short nBaseCNPCAlignment = ReadSHORT(16);
        int nCurrentForm = ReadINT(32);
        CExoString sTag = ReadCExoString(32);
        BOOL bDeadSelectable = ReadBOOL();
        unsigned char nClasses = ReadBYTE(8);
        if (MessageReadOverflow(1))
            return FALSE;
        if (pCreature != NULL)
        {
            pStats->m_sTag = sTag;
            pStats->m_nRace = nRace;
            pStats->m_sSubRace = sSubRace;
            pStats->m_nSubraceIndex = nSubraceIndex;
            pStats->m_nGender = nGender;
            pCreature->SetAlignmentGoodEvil(nAlignment);
            float fRed;
            float fGreen;
            float fBlue;
            float fAlpha;
            if (nAlignment > 60)
            {
                fAlpha = (nAlignment - 60) * 0.025f;
                fBlue = 1.0f;
                fRed = fAlpha * 0.01f + (1.0f - fAlpha) * 0.65f;
                fGreen = fAlpha * 0.05f + (1.0f - fAlpha) * 0.65f;
            }
            else if (nAlignment > 40)
            {
                float fScale;
                if (nAlignment >= 50)
                {
                    fScale = 1.0f - (nAlignment - 50) * 0.1f;
                    fBlue = 0.9f;
                    fGreen = fRed = fScale + (1.0f - fScale) * 0.65f;
                }
                else
                {
                    fScale = (nAlignment - 40) * 0.1f;
                    fRed = 1.0f;
                    fBlue = fGreen = fScale + (1.0f - fScale) * 0.65f;
                }
                fAlpha = fScale * 0.5f;
            }
            else
            {
                fAlpha = (40 - nAlignment) * 0.025f;
                fRed = 1.0f;
                fGreen = fAlpha * 0.05f + (1.0f - fAlpha) * 0.65f;
                fBlue = fAlpha * 0.01f + (1.0f - fAlpha) * 0.65f;
            }
            CAurObject* pModel = pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 0);
            if (pModel != NULL)
            {
                pModel->SetAlignmentValue(nAlignment);
                pModel->SetForceGlowColor(fRed, fGreen, fBlue, fAlpha);
                if (nRace != CSWRace::CRACE_DROID)
                    pModel->EnableForceGlow(1);
                else
                    pModel->EnableForceGlow(0);
                pModel->SetNonForceBlending(1);
            }
            pModel = pCreature->GetModel(CSWCAnimBase::MODEL_SLOT_HEAD, 0);
            if (pModel != NULL)
            {
                pModel->SetAlignmentValue(nAlignment);
                pModel->SetForceGlowColor(fRed, fGreen, fBlue, fAlpha);
                if (nRace != CSWRace::CRACE_DROID)
                    pModel->EnableForceGlow(1);
                else
                    pModel->EnableForceGlow(0);
                pModel->SetNonForceBlending(1);
            }
            pCreature->SetBaseCNPCAlignment(nBaseCNPCAlignment);
            CSWCAnimBase* pAnimBase = pCreature->GetAnimationBase();
            if (pAnimBase != NULL)
                pAnimBase->m_nCurrentForm = nCurrentForm;
            pCreature->UpdateFloatyText();
            pCreature->m_bDeadSelectable = bDeadSelectable;
            if (bDeadSelectable == TRUE)
                g_pAppManager->GetClientExoApp()->RemoveObjectFromHitcheckIgnoreList(pCreature->GetObjectId());
            else if (!g_pAppManager->GetClientExoApp()->GetPlayerByGameObjectID(pCreature->GetObjectId()) &&
                     !pCreature->m_nWeaponOverlayState)
                g_pAppManager->GetClientExoApp()->AddObjectToHitcheckIgnoreList(pCreature->GetObjectId());
            pStats->m_nClassCount = nClasses;
        }
        for (int i = 0; i < nClasses; ++i)
        {
            unsigned char nClass = ReadBYTE(8);
            unsigned char nLevel = ReadBYTE(8);
            if (MessageReadOverflow(1))
                return FALSE;
            if (pCreature != NULL)
            {
                pStats->SetClass(i, nClass);
                pStats->SetClassLevel(i, nLevel);
            }
        }
    }
    if ((nUpdateMask & CREATURE_UPDATE_SCENE) && pCreature != NULL)
    {
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (pModule != NULL)
        {
            CSWCArea* pArea = pModule->GetArea();
            if (pArea != NULL && pCreature->m_oidArea == pArea->m_nId)
            {
                CAurObject* pModel = pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 0);
                if (pModel != NULL)
                {
                    CAurScene* pScene = pArea->m_pScene;
                    if (pModel->GetScene() != pScene &&
                        g_pAppManager->GetClientExoApp()->ReattachCreatureToScene(pCreature->GetObjectId()))
                        pCreature->AttachToScene(pArea->m_pScene);
                }
            }
        }
    }
    return TRUE;
}
// PC 0x006BE010 GOG 0x006BDDF0 Xbox 0x000898A0
BOOL CSWCMessage::HandleServerToPlayerUpdate_CharacterSheet()
{
    unsigned long oidCreature = ReadOBJECTIDClient();
    CGameObject* pObject;
    if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->GetGameObject(
            oidCreature, &pObject) != CGameObjectArray::SUCCESS)
    {
        return FALSE;
    }
    CSWCCreature* pCreature = pObject->AsSWCCreature();
    CSWCCreatureStats* pStats = pCreature->GetStats();
    unsigned long nUpdateMask = ReadDWORD(32);
    if (MessageReadOverflow(1))
        return FALSE;

    if (nUpdateMask & CHARACTER_SHEET_ABILITIES)
    {
        unsigned char nStrength = ReadBYTE(8);
        unsigned char nDexterity = ReadBYTE(8);
        unsigned char nConstitution = ReadBYTE(8);
        unsigned char nIntelligence = ReadBYTE(8);
        unsigned char nWisdom = ReadBYTE(8);
        unsigned char nCharisma = ReadBYTE(8);
        unsigned char nStrengthBase = ReadCHAR(8);
        unsigned char nDexterityBase = ReadCHAR(8);
        unsigned char nConstitutionBase = ReadCHAR(8);
        unsigned char nIntelligenceBase = ReadCHAR(8);
        unsigned char nWisdomBase = ReadCHAR(8);
        unsigned char nCharismaBase = ReadCHAR(8);
        unsigned char nStrengthBonus = ReadCHAR(8);
        unsigned char nDexterityBonus = ReadCHAR(8);
        unsigned char nConstitutionBonus = ReadCHAR(8);
        unsigned char nIntelligenceBonus = ReadCHAR(8);
        unsigned char nWisdomBonus = ReadCHAR(8);
        unsigned char nCharismaBonus = ReadCHAR(8);
        unsigned char nMaxDexterityBonus = ReadCHAR(8);
        if (MessageReadOverflow(1))
            return FALSE;
        pStats->m_nStrength = nStrength;
        pStats->m_nDexterity = nDexterity;
        pStats->m_nConstitution = nConstitution;
        pStats->m_nIntelligence = nIntelligence;
        pStats->m_nWisdom = nWisdom;
        pStats->m_nCharisma = nCharisma;
        pStats->m_aBaseAbilities[0] = nStrengthBase;
        pStats->m_aBaseAbilities[1] = nDexterityBase;
        pStats->m_aBaseAbilities[2] = nConstitutionBase;
        pStats->m_aBaseAbilities[3] = nIntelligenceBase;
        pStats->m_aBaseAbilities[4] = nWisdomBase;
        pStats->m_aBaseAbilities[5] = nCharismaBase;
        pStats->m_aAbilities[0] = nStrengthBonus;
        pStats->m_aAbilities[1] = nDexterityBonus;
        pStats->m_aAbilities[2] = nConstitutionBonus;
        pStats->m_aAbilities[3] = nIntelligenceBonus;
        pStats->m_aAbilities[4] = nWisdomBonus;
        pStats->m_aAbilities[5] = nCharismaBonus;
        pStats->m_nDexterityBonus = nMaxDexterityBonus;
    }
    if (nUpdateMask & CHARACTER_SHEET_FORTITUDE)
    {
        char nFortitude = ReadCHAR(8);
        if (MessageReadOverflow(1))
            return FALSE;
        pStats->m_nFortitudeSave = nFortitude;
    }
    if (nUpdateMask & CHARACTER_SHEET_WILL)
    {
        char nWill = ReadCHAR(8);
        if (MessageReadOverflow(1))
            return FALSE;
        pStats->m_nWillSave = nWill;
    }
    if (nUpdateMask & CHARACTER_SHEET_REFLEX)
    {
        char nReflex = ReadCHAR(8);
        if (MessageReadOverflow(1))
            return FALSE;
        pStats->m_nReflexSave = nReflex;
    }
    if (nUpdateMask & CHARACTER_SHEET_EXPERIENCE)
    {
        unsigned long nExperience = ReadDWORD(32);
        if (MessageReadOverflow(1))
            return FALSE;
        pStats->m_nExperience = nExperience;
    }
    if (nUpdateMask & CHARACTER_SHEET_ATTACK)
    {
        unsigned char nBaseAttackBonus = ReadBYTE(8);
        BOOL bAttack = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        pStats->m_nBaseAttackBonus = nBaseAttackBonus;
        pStats->m_bUseMonkAttackTables = bAttack;
    }
    if (nUpdateMask & CHARACTER_SHEET_COMBAT)
    {
        CCombatInformation* pInfo = new CCombatInformation;
        unsigned char nNumAttacks = ReadBYTE(3);
        int nOnHandAttackMod = ReadCHAR(8);
        int nOnHandDamageMod = ReadCHAR(8);
        unsigned char nForceResistance = ReadCHAR(8);
        ReadBYTE(7);
        unsigned char nArmorCheckPenalty = ReadBYTE(5);
        unsigned char nUnarmedDamageDice = ReadBYTE(5);
        unsigned char nUnarmedDamageDie = ReadBYTE(5);
        unsigned char nCriticalRange = ReadBYTE(4);
        unsigned char nCriticalMultiplier = ReadBYTE(3);
        if (MessageReadOverflow(1))
            return FALSE;
        pInfo->m_nNumAttacks = nNumAttacks;
        pInfo->m_nOnHandAttackMod = nOnHandAttackMod;
        pInfo->m_nOnHandDamageMod = nOnHandDamageMod;
        pInfo->m_nForceResistance = nForceResistance;
        pInfo->m_nArmorCheckPenalty = nArmorCheckPenalty;
        pInfo->m_nUnarmedDamageDice = nUnarmedDamageDice;
        pInfo->m_nUnarmedDamageDie = nUnarmedDamageDie;
        pInfo->m_nOnHandCriticalRange = nCriticalRange;
        pInfo->m_nOnHandCriticalMultiplier = nCriticalMultiplier;
        BOOL bOffHandWeaponEquipped = ReadBOOL();
        if (MessageReadOverflow(1))
            return FALSE;
        pInfo->m_nOffHandWeaponEquipped = bOffHandWeaponEquipped;
        if (bOffHandWeaponEquipped == TRUE)
        {
            int nOffHandAttackMod = ReadCHAR(8);
            int nOffHandDamageMod = ReadCHAR(8);
            nCriticalRange = ReadBYTE(4);
            nCriticalMultiplier = ReadBYTE(3);
            if (MessageReadOverflow(1))
                return FALSE;
            pInfo->m_nOffHandAttackMod = nOffHandAttackMod;
            pInfo->m_nOffHandDamageMod = nOffHandDamageMod;
            pInfo->m_nOffHandCriticalRange = nCriticalRange;
            pInfo->m_nOffHandCriticalMultiplier = nCriticalMultiplier;
        }
        char nModifier;
        unsigned char nModifierType, nWeaponWield;
        unsigned char nVersusRace, nVersusGoodEvil;
        unsigned char nNodes = ReadBYTE(8);
        int nNode;
        for (nNode = 0; nNode < nNodes; ++nNode)
        {
            nModifier = ReadCHAR(8);
            nWeaponWield = ReadBYTE(3);
            nVersusRace = ReadBOOL() == 1 ? ReadBYTE(8) : g_pRules->m_nNumRaces;
            nVersusGoodEvil = ReadBOOL() == 1 ? ReadBYTE(3) : 0;
            if (MessageReadOverflow(1))
                return FALSE;
            CCombatInformationNode* pNode = new CCombatInformationNode;
            pNode->m_nModifier = nModifier;
            pNode->m_nWeaponWield = nWeaponWield;
            pNode->m_nVersusRace = nVersusRace;
            pNode->m_nVersusGoodEvil = nVersusGoodEvil;
            pInfo->m_pAttackList.Add(pNode);
        }
        nNodes = ReadBYTE(8);
        for (nNode = 0; nNode < nNodes; ++nNode)
        {
            nModifier = ReadCHAR(8);
            nModifierType = ReadBYTE(4);
            nWeaponWield = ReadBYTE(3);
            nVersusRace = ReadBOOL() == 1 ? ReadBYTE(8) : g_pRules->m_nNumRaces;
            nVersusGoodEvil = ReadBOOL() == 1 ? ReadBYTE(3) : 0;
            if (MessageReadOverflow(1))
                return FALSE;
            CCombatInformationNode* pNode = new CCombatInformationNode;
            pNode->m_nModifier = nModifier;
            pNode->m_nModifierType = nModifierType;
            pNode->m_nWeaponWield = nWeaponWield;
            pNode->m_nVersusRace = nVersusRace;
            pNode->m_nVersusGoodEvil = nVersusGoodEvil;
            pInfo->m_pDamageList.Add(pNode);
        }
        pStats->SetCombatInformation(pInfo);
    }
    if (nUpdateMask & CHARACTER_SHEET_DEFENSE)
        pStats->m_nArmorClass = ReadSHORT(16);
    if (nUpdateMask & CHARACTER_SHEET_SKILLS)
    {
        unsigned long nSkillMask = ReadDWORD(g_pRules->m_nNumSkills);
        if (MessageReadOverflow(1))
            return FALSE;
        for (unsigned short nSkill = 0; nSkill < g_pRules->m_nNumSkills; ++nSkill)
        {
            if (nSkillMask & (1 << nSkill))
            {
                char nRank = ReadCHAR(8);
                unsigned short bCanUse = ReadBOOL();
                if (MessageReadOverflow(1))
                    return FALSE;
                pStats->SetSkillRank(nSkill, nRank);
                SetGuiSkillRank(pCreature, 1, bCanUse, nSkill);
            }
        }
    }
    if (nUpdateMask & CHARACTER_SHEET_FEATS)
    {
        pStats->ClearFeats();
        unsigned short nFeats = ReadWORD(16);
        if (MessageReadOverflow(1))
            return FALSE;
        for (unsigned short nFeatIndex = 0; nFeatIndex < nFeats; ++nFeatIndex)
        {
            unsigned short nFeat = ReadWORD(16);
            if (MessageReadOverflow(1))
                return FALSE;
            pStats->m_lstFeats.AddUnique(nFeat);
        }
        unsigned short nBonusFeats = ReadWORD(16);
        if (MessageReadOverflow(1))
            return FALSE;
        for (unsigned short nBonusIndex = 0; nBonusIndex < nBonusFeats; ++nBonusIndex)
        {
            unsigned short nFeat = ReadWORD(16);
            if (MessageReadOverflow(1))
                return FALSE;
            pStats->m_lstBonusFeats.AddUnique(nFeat);
        }
    }
    return TRUE;
}
// PC 0x006A1800 GOG 0x006A15E0 Xbox 0x000717E0
void CSWCMessage::SetGuiSkillRank(CSWCCreature* pCreature,
                                unsigned short nSkillFlags,
                                unsigned short nSkillMask,
                                unsigned short nSkill)
{

    if (nSkillFlags & nSkillMask)
    {
        if (pCreature->GetStats()->GetSkillRankBase(nSkill) <= 0)
        {
            pCreature->GetStats()->CSWCCreatureStats::SetSkillRankBase(nSkill, 1);
        }
    }
    else
    {
        if (pCreature->GetStats()->GetSkillRankBase(nSkill) > 0)
        {
            pCreature->GetStats()->CSWCCreatureStats::SetSkillRankBase(nSkill, 0);
        }
    }
}
// PC 0x006A18A0 GOG 0x006A1680 Xbox 0x00071880
BOOL CSWCMessage::HandleServerToPlayerDoorUpdate_Add()
{

    CExoString sModel;
    CExoString sDescription;
    CExoString sTransitionDestination;
    BOOL bVisibleModel = TRUE;
    CGameObjectArray* pGameObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    unsigned long oidDoor = ReadOBJECTIDClient();
    BOOL bStatic = ReadBOOL();
    unsigned char nAppearanceType = ReadBYTE(8);
    unsigned char nGenericType;
    if (nAppearanceType == 0)
    {
        nGenericType = ReadBYTE(8);
    }
    sDescription = ReadCExoLocStringClient(CResRef(), NULL);
    ReadBOOL();
    unsigned short nAnimation = ReadWORD(16);
    BOOL bLockable = ReadBOOL();
    BOOL bNoVisibleModel = ReadBOOL();
    BOOL bLocked = ReadBOOL();
    BOOL bNotBlastable = ReadBOOL();
    BOOL bAreaTransition = ReadBOOL();
    sTransitionDestination = ReadCExoLocStringClient(CResRef(), NULL);
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nAppearanceType != 0)
    {
        {
            CExoString sColumn("Model");
            C2DA* pDoorTypes = g_pRules->Get2DArrays()->m_pDoorTypes;
            pDoorTypes->GetCExoStringEntry(nAppearanceType, sColumn, &sModel);
        }
        {
            CExoString sColumn("VisibleModel");
            C2DA* pDoorTypes = g_pRules->Get2DArrays()->m_pDoorTypes;
            pDoorTypes->GetINTEntry(nAppearanceType, sColumn, &bVisibleModel);
        }
    }
    else
    {
        CExoString sColumn("ModelName");
        C2DA* pGenericDoors = g_pRules->Get2DArrays()->m_pGenericDoors;
        pGenericDoors->GetCExoStringEntry(nGenericType, sColumn, &sModel);
    }
    CSWCDoor* pDoor =
        g_pAppManager->GetClientExoApp()->GetDoorByGameObjectID(oidDoor);
    if (pDoor == NULL)
    {
        pDoor = new CSWCDoor;
        pDoor->LoadModel(sModel, CSWCObject::MODEL_SLOT_DEFAULT,
                         CSWCDoor::NETWORK_MODEL_LOAD_FLAGS);
        pDoor->SetId(oidDoor);
        pDoor->SetArea(pArea);
        if (pGameObjectArray->AddExternalObject(oidDoor, pDoor, 1) !=
            CGameObjectArray::SUCCESS)
        {
            return FALSE;
        }
        CClientAIMaster* pClientAIMaster =
            g_pAppManager->GetClientExoApp()->GetClientAIMaster();
        pClientAIMaster->AddObject(pDoor);
    }
    else
    {
        pDoor->SetObjectVisibilityOnSetArea(pArea);
    }
    CAurScene* pScene = pArea->m_pScene;
    pDoor->AttachToScene(pScene);
    pDoor->m_sName = sDescription;
    if (nAnimation == DOOR_ANIMATION_CLOSED)
    {
        pDoor->SetState(CSWCDoor::DOOR_STATE_CLOSED);
    }
    else if (nAnimation == DOOR_ANIMATION_OPEN1)
    {
        pDoor->SetState(CSWCDoor::DOOR_STATE_OPEN1);
    }
    else if (nAnimation == DOOR_ANIMATION_OPEN2)
    {
        pDoor->SetState(CSWCDoor::DOOR_STATE_OPEN2);
    }
    else if (nAnimation == DOOR_ANIMATION_DESTROYED)
    {
        pDoor->SetState(CSWCDoor::DOOR_STATE_DESTROYED);
    }
    pDoor->SetAnimationWithoutTrigger(nAnimation);
    pDoor->m_bLockable = bLockable;
    pDoor->m_bNoVisibleModel = bNoVisibleModel;
    pDoor->m_bLocked = bLocked;
    pDoor->m_bNotBlastable = bNotBlastable;
    pDoor->SetIsAreaTransition(bAreaTransition);
    pDoor->m_nAppearanceType = nAppearanceType;
    pDoor->m_nGenericType = nGenericType;
    if (bVisibleModel == FALSE)
    {
        pDoor->m_bLocked = TRUE;
        pDoor->SetState(CSWCDoor::DOOR_STATE_DESTROYED);
    }
    pDoor->m_bStatic = bStatic;
    if (bStatic)
    {
        g_pAppManager->GetClientExoApp()->AddObjectToHitcheckIgnoreList(pDoor->GetId());
    }
    pDoor->m_sTransitionDestination = sTransitionDestination;
    CSWSDoor* pServerDoor = pDoor->GetServerDoor();
    if (pServerDoor != NULL && pServerDoor->m_bUseTweakColor)
    {
        unsigned long nTweakColor = pServerDoor->m_nTweakColor;
        float fRed = (float)(nTweakColor & 0xFF) * (1.0f / 255.0f);
        float fGreen = (float)((nTweakColor >> 8) & 0xFF) * (1.0f / 255.0f);
        float fBlue = (float)((nTweakColor >> 16) & 0xFF) * (1.0f / 255.0f);
        CAurObject* pModel = pDoor->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1);
        if (pModel != NULL)
        {
            pModel->EnableIllumination(true, fRed, fGreen, fBlue);
        }
    }
    return TRUE;
}
// PC 0x006A1DE0 GOG 0x006A1BC0 Xbox 0x00071CF0
BOOL CSWCMessage::HandleServerToPlayerDoorUpdate_Delete()
{
    unsigned long oidDoor = ReadOBJECTIDClient();
    CGameObjectArray* pGameObjectArray;
    CGameObject* pGameObject;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pGameObjectArray = g_pAppManager->m_pClientExoApp->GetGameObjectArray();
    if (pGameObjectArray->Delete(oidDoor, &pGameObject) !=
        CGameObjectArray::SUCCESS)
    {
        return FALSE;
    }
    if (pGameObject == NULL)
    {
        return FALSE;
    }
    if (pGameObject->AsSWCDoor() != NULL)
    {
        g_pAppManager->m_pClientExoApp->GetClientAIMaster();
        delete pGameObject->AsSWCDoor();
    }
    return TRUE;
}
// PC 0x006A1E60 GOG 0x006A1C40 Xbox 0x00071D70
BOOL CSWCMessage::HandleServerToPlayerDoorUpdate_Update(
    unsigned long oidObject, unsigned long nUpdateMask)
{
    CSWCDoor* pDoor =
        g_pAppManager->GetClientExoApp()->GetDoorByGameObjectID(oidObject);
    if (pDoor == NULL)
    {
        return FALSE;
    }
    if (nUpdateMask & DOOR_UPDATE_FLAGS)
    {
        BOOL bTrap = ReadBOOL();
        BOOL bTrapDetected = ReadBOOL();
        BOOL bLockable = ReadBOOL();
        BOOL bLocked = ReadBOOL();
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        pDoor->m_bTrap = bTrap;
        pDoor->m_bLockable = bLockable;
        pDoor->m_bLocked = bLocked;
        if (bTrapDetected)
        {
            if (!pDoor->m_bHilighted)
            {
                pDoor->HilightDoor(1);
            }
            pDoor->m_bTrapDetected = TRUE;
        }
        else
        {
            if (pDoor->m_bHilighted)
            {
                pDoor->HilightDoor(0);
            }
            pDoor->m_bTrapDetected = FALSE;
        }
    }
    return TRUE;
}
// PC 0x006A1F40 GOG 0x006A1D20 Xbox 0x00071E50
BOOL CSWCMessage::HandleServerToPlayerPlaceableUpdate_Add()
{

    CGameObjectArray* pObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    unsigned long oidPlaceable = ReadOBJECTIDClient();
    CExoString sName = ReadCExoLocStringClient(CResRef(), NULL);
    BOOL bTrapDetected = ReadBOOL();
    int nAppearance = ReadINT(32);
    unsigned short nAnimation = ReadWORD(16);
    BOOL bPlot = ReadBOOL();
    BOOL bUseable = ReadBOOL();
    BOOL bTrapDisarmable = ReadBOOL();
    BOOL bLockable = ReadBOOL();
    BOOL bLocked = ReadBOOL();
    BOOL bNotBlastable = ReadBOOL();
    BOOL bSelectable = ReadBOOL();
    BOOL bHasDescription = ReadBOOL();
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    CSWCPlaceable* pPlaceable = g_pAppManager->GetClientExoApp()
        ->GetPlaceableByGameObjectID(oidPlaceable);
    if (pPlaceable == NULL)
    {
        CExoString sModelName;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nGoreLevel == 0)
        {
            bool bNoLowGore;
            {
                CExoString sColumn("LowGore");
                C2DA* pTable = g_pRules->Get2DArrays()->m_pPlaceables;
                bNoLowGore = !pTable->GetCExoStringEntry(nAppearance, sColumn, &sModelName);
            }
            if (bNoLowGore)
            {
                CExoString sColumn("ModelName");
                C2DA* pTable = g_pRules->Get2DArrays()->m_pPlaceables;
                pTable->GetCExoStringEntry(nAppearance, sColumn, &sModelName);
            }
        }
        else
        {
            CExoString sColumn("ModelName");
            C2DA* pTable = g_pRules->Get2DArrays()->m_pPlaceables;
            pTable->GetCExoStringEntry(nAppearance, sColumn, &sModelName);
        }

        if (g_pAppManager->GetServerExoApp() == NULL)
        {
            return FALSE;
        }
        pPlaceable = new CSWCPlaceable;
        if (pPlaceable == NULL)
        {
            return FALSE;
        }
        CServerExoApp* pServer = g_pAppManager->GetServerExoApp();
        CSWSPlaceable* pServerPlaceable = pServer->GetPlaceableByGameObjectID(
            pServer->ClientToServerObjectId(oidPlaceable));
        CSWCCreature* pCorpse = NULL;
        if (pServerPlaceable != NULL && pServerPlaceable->m_bIsCorpse)
        {
            unsigned long oidCorpse = pServerPlaceable->m_oidBodyBagCreature;
            oidCorpse = g_pAppManager->GetClientExoApp()
                ->ServerToClientObjectId(oidCorpse);
            pCorpse = g_pAppManager->GetClientExoApp()
                ->GetCreatureByGameObjectID(oidCorpse);
        }
        if (pCorpse != NULL && pCorpse->GetAnimationBase() != NULL)
        {
            pPlaceable->AcquireAnimationBase(pCorpse);
            pPlaceable->SetLoopingAnimation(pCorpse->GetLoopingAnimation());
            CClientAIMaster* pAIMaster =
                g_pAppManager->GetClientExoApp()->GetClientAIMaster();
            pAIMaster->m_lstObjects.RemoveObject(pCorpse);
            CGameObject* pObject;
            if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()
                    ->Delete(pCorpse->GetId(), &pObject) == CGameObjectArray::SUCCESS &&
                pObject != NULL)
            {
                delete pCorpse;
            }
        }
        else
        {
            pPlaceable->LoadModel(sModelName,
                CSWCObject::MODEL_SLOT_DEFAULT,
                CSWCPlaceable::LOAD_MODEL_FLAGS_PLACEABLE);
        }
        pPlaceable->SetAppearance(nAppearance);
        pPlaceable->SetId(oidPlaceable);
        pPlaceable->SetArea(pArea);
        if (pObjectArray->AddExternalObject(oidPlaceable, pPlaceable, 1) !=
            CGameObjectArray::SUCCESS)
        {
            return FALSE;
        }
        CClientAIMaster* pAIMaster =
            g_pAppManager->GetClientExoApp()->GetClientAIMaster();
        pAIMaster->AddObject(pPlaceable);
        pPlaceable->LoadLight();
        if (pServerPlaceable != NULL && pServerPlaceable->m_bIsBodyBag &&
            !pServerPlaceable->m_bIsBodyBagVisible && pArea != NULL &&
            pArea->ParentCorpseExists(pPlaceable->GetId()))
        {
            pPlaceable->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, 0, 0, 0);
            pPlaceable->SetFadeState(CSWCObject::FADE_STATE_HIDDEN);
        }
    }
    else
    {
        pPlaceable->m_bFadeLocked = FALSE;
        pPlaceable->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 0, 0, 0);
        pPlaceable->SetObjectVisibilityOnSetArea(pArea);
    }
    pPlaceable->m_sName = sName;
    CAurScene* pScene = pArea->m_pScene;
    pPlaceable->AttachToScene(pScene);
    pPlaceable->m_bPlotObject = bPlot;
    pPlaceable->m_bUseable = bUseable;
    pPlaceable->m_bTrapDisarmable = bTrapDisarmable;
    pPlaceable->m_bLockable = bLockable;
    pPlaceable->m_bLocked = bLocked;
    pPlaceable->m_bNotBlastable = bNotBlastable;
    pPlaceable->m_bSelectable = bSelectable;
    pPlaceable->m_bHasDescription = bHasDescription;
    pPlaceable->m_bTrapDetected = bTrapDetected;
    pPlaceable->SetAnimation(nAnimation, 0, 0);
    if (pPlaceable->m_bUseable)
    {
        g_pAppManager->GetClientExoApp()
            ->RemoveObjectFromHitcheckIgnoreList(pPlaceable->GetId());
    }
    else
    {
        g_pAppManager->GetClientExoApp()
            ->AddObjectToHitcheckIgnoreList(pPlaceable->GetId());
    }
    {
        pPlaceable->SetEnvMap(1, 1, "DEFAULT");
    }
    CSWSPlaceable* pServerPlaceable = pPlaceable->GetServerPlaceable();
    if (pServerPlaceable != NULL && pServerPlaceable->m_bUseTweakColor)
    {
        unsigned long nTweakColor = pServerPlaceable->m_nTweakColor;
        float fRed = (float)(nTweakColor & 0xFF) * (1.0f / 255.0f);
        float fGreen = (float)((nTweakColor >> 8) & 0xFF) * (1.0f / 255.0f);
        float fBlue = (float)((nTweakColor >> 16) & 0xFF) * (1.0f / 255.0f);
        CAurObject* pModel = pPlaceable->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1);
        if (pModel != NULL)
        {
            pModel->EnableIllumination(true, fRed, fGreen, fBlue);
        }
    }
    return TRUE;
}
// PC 0x006A2560 GOG 0x006A2340 Xbox 0x000723C0
BOOL CSWCMessage::HandleServerToPlayerPlaceableUpdate_Delete()
{
    unsigned long oidPlaceable = ReadOBJECTIDClient();
    BOOL bInstant = ReadBOOL();
    BOOL bImmediate = ReadBOOL();
    unsigned long nFadeTime = ReadDWORD(32);
    CSWCObject* pObject;
    CSWCPlaceable* pPlaceable;
    unsigned long nFadeFlags;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pObject = g_pAppManager->m_pClientExoApp->GetGameObject(oidPlaceable);
    if (pObject == NULL)
    {
        return FALSE;
    }
    nFadeFlags = bInstant != 0 ? 0 : 0xAFC8;
    if (pObject->AsSWCPlaceable() != NULL)
    {
        pPlaceable = pObject->AsSWCPlaceable();
        if (bImmediate != FALSE)
        {
            pPlaceable->SetFadeState(CSWCObject::FADE_STATE_HIDDEN);
            pPlaceable->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, 1, nFadeFlags, 0);
        }
        else
        {
            pPlaceable->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, 1, nFadeFlags, nFadeTime);
        }
        pPlaceable->m_bFadeLocked = TRUE;
    }
    return TRUE;
}
// PC 0x006A2620 GOG 0x006A2400 Xbox 0x00072480
BOOL CSWCMessage::HandleServerToPlayerPlaceableUpdate_Update(
    unsigned long oidObject, unsigned long nUpdateMask)
{

    CSWCPlaceable* pPlaceable = g_pAppManager->GetClientExoApp()
        ->GetPlaceableByGameObjectID(oidObject);
    if (nUpdateMask & PLACEABLE_UPDATE_FLAGS)
    {
        BOOL bTrapDetected = ReadBOOL();
        BOOL bTrap = ReadBOOL();
        BOOL bLocked = ReadBOOL();
        BOOL bPlot = ReadBOOL();
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (pPlaceable != NULL)
        {
            pPlaceable->m_bTrapDetected = bTrapDetected;
            pPlaceable->m_bLocked = bLocked;
            pPlaceable->m_bPlotObject = bPlot;
            if (bTrap)
            {
                if (!pPlaceable->m_bHilighted)
                {
                    pPlaceable->HilightPlaceable(1);
                }
                pPlaceable->m_bTrap = TRUE;
            }
            else
            {
                if (pPlaceable->m_bHilighted)
                {
                    pPlaceable->HilightPlaceable(0);
                }
                pPlaceable->m_bTrap = FALSE;
            }
        }
    }
    return TRUE;
}
// PC 0x006A2700 GOG 0x006A24E0 Xbox 0x00072560
int CSWCMessage::HandleServerToPlayerUpdateVisualEffects(CSWCObject* pObject)
{
    unsigned short nCount = ReadWORD(16);
    unsigned char nUpdate;
    unsigned short nEffect;
    unsigned long oidCreator;
    unsigned char nBeamFlag;
    unsigned short nRemaining = nCount;

    if (MessageReadOverflow(1))
    {
        return 0;
    }
    for (; nRemaining > 0; nRemaining--)
    {
        nUpdate = ReadBYTE(8);
        nEffect = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return 0;
        }
        if (CLoopingVisualEffect::GetIsBeam(nEffect) != 0)
        {
            oidCreator = ReadOBJECTIDClient();
            nBeamFlag = ReadBYTE(8);
        }
        else
        {
            oidCreator = OBJECT_INVALID;
            nBeamFlag = 0;
        }
        if (MessageReadOverflow(1))
        {
            return 0;
        }
        if (nUpdate == 'A')
        {
            if (pObject != NULL)
            {
                Vector vOffset;
                pObject->AddVisualEffect(nEffect, 0, oidCreator, 2130706432,
                                         nBeamFlag, 0, vOffset);
            }
        }
        else if (nUpdate == 'D' && pObject != NULL)
        {
            pObject->DeleteVisualEffect(nEffect);
        }
    }
    return 1;
}
// PC 0x006A2830 GOG 0x006A2610 Xbox 0x00072690
BOOL CSWCMessage::HandleServerToPlayerUpdate_WorkRemaining()
{
    unsigned char nStep = ReadBYTE(8);
    unsigned char nStepCount = ReadBYTE(8);
    unsigned char nTotalSteps;
    CClientExoApp* pApp;
    CSWCModule* pModule;

    EXOXBOXASSERT(nStepCount > 0);
    if (nStepCount < 1)
    {
        nTotalSteps = 1;
    }
    else
    {
        nTotalSteps = nStepCount;
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pModule = g_pAppManager->m_pClientExoApp->GetModule();
    pApp = g_pAppManager->m_pClientExoApp;
    pApp->SetLoadBarProgress(
        (int)((float)pApp->GetLoadStep(3) +
              ((float)pApp->GetLoadStep(2) +
               ((float)pApp->GetLoadStep(1) +
                ((float)pApp->GetLoadStep(0) +
                 (float)pApp->GetLoadStep(4) *
                     ((float)nStep / (float)nTotalSteps))))),
        1);
    UpdateScreen(0.033333335f, 0, 0);
    if (nStep == nTotalSteps)
    {
        CExoString sAreaName;
        CResRef resArea = pModule->m_resStartMovie;
        resArea.CopyToString(sAreaName);
        SendPlayerToServerArea_AreaLoaded();
    }
    return TRUE;
}
// PC 0x006A29E0 GOG 0x006A27C0 Xbox 0x00072810
int CSWCMessage::HandleServerToPlayerGuiInventory(unsigned char nMinor)
{
    int bSuccess = TRUE;

    if (nMinor == MESSAGE_GUI_INVENTORY_STATUS)
    {
        ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
        {
            return 0;
        }
    }
    return bSuccess;
}

// Dead code: not in the PC executable
int CSWCMessage::HandleInventoryFindSourceAndUnghost(CSWCItem* pItem)
{
    return 0;
}

// Dead code: not in the PC executable
int CSWCMessage::HandleInventoryUnghostSourceItem(CSWCItem* pItem)
{
    return 0;
}
inline CSWGuiStore* CClientExoApp::GetStorePanel()
{
    return GetInGameGui()->m_pStorePanel;
}
// PC 0x006A2A20 GOG 0x006A2800 Xbox 0x00072850
int CSWCMessage::HandleServerToPlayerInventory(unsigned char nMinor)
{

    CGameObject* pObject = NULL;
    BOOL bInstant;
    unsigned long oidItem = ReadOBJECTIDClient();
    if (MessageReadOverflow(1))
    {
        return 0;
    }
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    if (pObjectArray == NULL)
    {
        return 0;
    }

    switch (nMinor)
    {
    case INVENTORY_DROP:
    case INVENTORY_DROP_CANCEL:
        if (MessageReadUnderflow(1))
        {
            return 0;
        }
        if (pObjectArray->GetGameObject(oidItem, &pObject) == CGameObjectArray::SUCCESS)
        {
            CSWCItem* pItem = pObject->AsSWCItem();
            if (pItem != NULL)
            {
                if (nMinor != INVENTORY_DROP_CANCEL)
                {
                    pItem->PlayDropSound();
                    CSWCCreature* pEquippedBy = pItem->GetEquippedBy();
                    if (pEquippedBy != NULL)
                    {
                        SwitchWeaponEvent(NULL, NULL, pEquippedBy);
                    }
                }
                pItem->m_bAttached = 0;
                if (nMinor == INVENTORY_DROP &&
                    g_pAppManager->m_pClientExoApp->GetPlayerCreature()->GetEquippedItemID(pItem->m_nEquipSlot) == pItem->m_nId)
                {
                    unsigned long nSlot = pItem->m_nEquipSlot;
                    if (nSlot != INVENTORY_SLOT_HEAD)
                    {
                        g_pAppManager->m_pClientExoApp->GetPlayerCreature()->EquipToInventorySlot(nSlot, NULL, 0);
                    }
                }
            }
        }
        return 1;

    case INVENTORY_EQUIP:
    case INVENTORY_EQUIP_CANCEL:
        {
            unsigned long nSlot = ReadDWORD(32);
            if (nMinor == INVENTORY_EQUIP)
            {
                bInstant = ReadBOOL();
            }
            if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            {
                return 0;
            }
            if (nMinor == INVENTORY_EQUIP &&
                g_pAppManager->m_pClientExoApp->GetPlayerCreature() != NULL)
            {
                g_pAppManager->m_pClientExoApp->GetPlayerCreature()->SetLastInstant(nSlot, bInstant);
                if (pObjectArray->GetGameObject(oidItem, &pObject) == CGameObjectArray::SUCCESS)
                {
                    CSWCItem* pItem = pObject->AsSWCItem();
                    if (pItem != NULL &&
                        g_pAppManager->m_pClientExoApp->GetPlayerCreature()->GetEquippedItemID(pItem->m_nEquipSlot) != pItem->m_nId &&
                        nSlot != INVENTORY_SLOT_HEAD)
                    {
                        g_pAppManager->m_pClientExoApp->GetPlayerCreature()->EquipToInventorySlot(nSlot, pItem, 0);
                    }
                }
            }
        }
        return 1;

    case INVENTORY_PICKUP:
    case INVENTORY_PICKUP_CANCEL:
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return 0;
        }
        if (pObjectArray->GetGameObject(oidItem, &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
        {
            CSWCItem* pItem = pObject->AsSWCItem();
            if (pItem != NULL)
            {
                if (nMinor == INVENTORY_PICKUP_CANCEL)
                {
                    pItem->m_bAttached = 0;
                }
                else
                {
                    pItem->PlayDropSound();
                    pItem->AttachToScene(NULL);
                    if (pItem->m_nAttachSlot != INVENTORY_SLOT_INVALID)
                    {
                        CSWCMessage* pMessage = g_pAppManager->m_pClientExoApp->GetSWCMessage();
                        if (pMessage != NULL)
                        {
                            pMessage->SendPlayerToServerInventory_Equip(pItem->GetId(), pItem->m_nAttachSlot);
                        }
                    }
                    else
                    {
                        pItem->m_bAttached = 0;
                    }
                    pItem->m_nAttachSlot = INVENTORY_SLOT_INVALID;
                }
            }
        }
        return 1;

    case INVENTORY_CONFIRM_DROP:
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return 0;
        }
        if (pObjectArray->GetGameObject(oidItem, &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
        {
            CSWCItem* pItem = pObject->AsSWCItem();
            if (pItem != NULL)
            {
                pItem->PlayDropSound();
            }
        }
        return 1;

    case INVENTORY_UNEQUIP:
    case INVENTORY_UNEQUIP_CANCEL:
        {
            BOOL bSuppressDraw;
            if (nMinor == INVENTORY_UNEQUIP)
            {
                bInstant = ReadBOOL();
                bSuppressDraw = ReadBOOL();
            }
            else
            {
                bSuppressDraw = FALSE;
            }
            if (MessageReadOverflow(1) || MessageReadUnderflow(1))
            {
                return 0;
            }
            if (pObjectArray->GetGameObject(oidItem, &pObject) == CGameObjectArray::SUCCESS && pObject != NULL)
            {
                CSWCItem* pItem = pObject->AsSWCItem();
                if (pItem != NULL)
                {
                    if (nMinor != INVENTORY_UNEQUIP_CANCEL && !bInstant)
                    {
                        pItem->PlayDropSound();
                    }
                    pItem->m_bAttached = 0;
                    if (nMinor == INVENTORY_UNEQUIP)
                    {
                        CSWCCreature* pCreature;
                        int nOverrideCharacter;
                        if (g_pAppManager->m_pClientExoApp->GetInGameGui() != NULL)
                        {
                            nOverrideCharacter = g_pAppManager->m_pClientExoApp->GetInGameGui()->GetTopMenuOverrideCharacter();
                            if (nOverrideCharacter != -1)
                            {
                                CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
                                pCreature = ((CSWSCreature*)pServerExoApp->GetGameObject(
                                    pServerExoApp->GetPartyTable()->GetNPCObject(nOverrideCharacter, 0, 1)))
                                    ->GetClientCreature();
                            }
                            else
                            {
                                pCreature = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
                            }
                        }
                        else
                        {
                            pCreature = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
                        }
                        int nEquipSlot = pItem->m_nEquipSlot;
                        if (pCreature->GetEquippedItemID(nEquipSlot) == pItem->m_nId)
                        {
                            if (pItem->m_nEquipSlot != INVENTORY_SLOT_HEAD ||
                                (g_pGuiMan != NULL &&
                                 g_pGuiMan->PanelExists(g_pAppManager->m_pClientExoApp->GetStorePanel())))
                            {
                                pCreature->SetLastInstant(pItem->m_nEquipSlot, bInstant);
                                pCreature->EquipToInventorySlot(pItem->m_nEquipSlot, NULL, bSuppressDraw);
                            }
                            if (pItem->m_nEquipSlot != INVENTORY_SLOT_INVALID)
                            {
                                pItem->m_nEquipSlot = INVENTORY_SLOT_INVALID;
                            }
                        }
                    }
                }
            }
        }
        return 1;

    case INVENTORY_LEARN_SCROLL:
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return 0;
        }
        pObject = g_pAppManager->m_pClientExoApp->GetGameObject(oidItem);
        if (pObject != NULL)
        {
            CSWCItem* pItem = pObject->AsSWCItem();
            if (pItem != NULL)
            {
                pItem->m_bAttached = 0;
            }
        }
        return 1;

    default:
        return 0;
    }
}
// PC 0x006A2F90 GOG 0x006A2D70 Xbox 0x00072D90
int CSWCMessage::HandleServerToPlayerActiveItemProperties(unsigned long oidItem)
{

    CExoString sName;
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;
    CSWCItem* pItem = pClientExoApp->GetItemByGameObjectID(oidItem);
    if (pItem != NULL &&
        pItem->GetBaseItem()->m_nItemType >= CSWBaseItem::ITEM_TYPE_ARMOR_FIRST &&
        pItem->GetBaseItem()->m_nItemType <= CSWBaseItem::ITEM_TYPE_ARMOR_LAST)
    {
        short nArmorClass = ReadSHORT(16);
        if (MessageReadOverflow(1))
        {
            return 0;
        }
        pItem->m_nArmorClass = nArmorClass;
    }
    sName = ReadCExoLocStringClient(CResRef(), NULL);
    BOOL bIdentified = ReadBOOL();
    unsigned long nCost = ReadDWORD(32);
    unsigned long nStackSize = ReadDWORD(32);
    BOOL bCanUse = ReadBOOL();
    BOOL bStolen = ReadBOOL();
    unsigned char nNumProperties = ReadBYTE(8);
    if (MessageReadOverflow(1))
    {
        return 0;
    }
    if (nNumProperties > 0)
    {
        if (pItem != NULL)
        {
            pItem->SetNumActiveProperties(nNumProperties);
        }
        for (int i = 0; i < nNumProperties; i++)
        {
            unsigned short nPropertyType = ReadWORD(16);
            unsigned short nSubtype = ReadWORD(16);
            unsigned short nCostValue = ReadWORD(16);
            unsigned char nParam1 = ReadBYTE(8);
            if (MessageReadOverflow(1))
            {
                return 0;
            }
            if (pItem != NULL)
            {
                pItem->GetActiveProperty(i)->m_nPropertyName = nPropertyType;
                pItem->GetActiveProperty(i)->m_nSubtype = nSubtype;
                pItem->GetActiveProperty(i)->m_nCostValue = nCostValue;
                pItem->GetActiveProperty(i)->m_nParam1 = nParam1;
                pItem->GetActiveProperty(i)->m_bUseable = TRUE;
                pItem->GetActiveProperty(i)->m_nUsesPerDay = 0;
                pItem->GetActiveProperty(i)->m_nUpgradeType = CSWItemProperty::UPGRADE_TYPE_NONE;
                if (nPropertyType == CSWItemProperty::ITEM_PROPERTY_ACTIVATE_ITEM &&
                    pItem->m_nActivePropertyIndex == CSWCItem::INVALID_ACTIVE_PROPERTY_INDEX)
                {
                    pItem->m_nActivePropertyIndex = i;
                }
            }
        }
    }
    if (pItem != NULL)
    {
        pItem->m_bIdentified = bIdentified;
        pItem->m_nCost = nCost;
        pItem->SetStackSize(nStackSize);
        pItem->m_sName = sName;
        pItem->m_bCanUse = bCanUse;
        pItem->m_bStolen = bStolen;
    }
    pClientExoApp = g_pAppManager->m_pClientExoApp;
    pClientExoApp->GetInGameGui();
    unsigned char nActiveMask = ReadBYTE(8);
    unsigned char nUsesMask = ReadBYTE(8);
    if (MessageReadOverflow(1))
    {
        return 0;
    }
    for (int i = 0; i < 8; i++)
    {
        if ((nUsesMask & (1 << i)) != 0)
        {
            unsigned char nUsesLeft = ReadBYTE(8);
            if (MessageReadOverflow(1))
            {
                return 0;
            }
            if (pItem != NULL)
            {
                pItem->SetItemPropertyUsesLeft(i, nUsesLeft);
                CSWItemProperty* pProperty = pItem->GetActiveProperty(i);
                if (pProperty != NULL)
                {
                    pProperty->m_bUseable = (nActiveMask & (1 << i)) != 0;
                }
            }
        }
    }
    return 1;
}
// PC 0x006A32F0 GOG 0x006A30D0 Xbox 0x000730B0
BOOL CSWCMessage::HandleServerToPlayerItemAppearance(
    unsigned long* pnBaseItem, unsigned char* pnModelVariation,
    unsigned char* pnBodyVariation, unsigned char* pnTextureVariation)
{
    *pnBaseItem = ReadDWORD(32);
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    *pnModelVariation = ReadBYTE(8);
    unsigned long nBaseItem = *pnBaseItem;
    if (g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItem)->m_nModelType == 1)
    {
        *pnBodyVariation = ReadBYTE(8);
        *pnTextureVariation = ReadBYTE(8);
    }
    return TRUE;
}
// PC 0x006A3370 GOG 0x006A3150 Xbox 0x00073130
BOOL CSWCMessage::HandleServerToPlayerItemUpdate_Add(int nMode, CSWCItem** ppItem)
{

    char cGender = 'M';
    unsigned long oidItem = ReadOBJECTIDClient();
    unsigned long nBaseItem;
    unsigned char nModelVariation;
    unsigned char nBodyVariation;
    unsigned char nTextureVariation;
    CGameObject* pObject;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    HandleServerToPlayerItemAppearance(&nBaseItem, &nModelVariation,
                                     &nBodyVariation, &nTextureVariation);
    CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    if (pObjectArray->GetGameObject(oidItem, &pObject) == CGameObjectArray::SUCCESS)
    {
        CSWCItem* pItem = pObject->AsSWCItem();
        pItem->m_bInRepository = FALSE;
        CSWBaseItem* pBaseItem =
            g_pRules->GetBaseItemArray()->GetBaseItem(pItem->GetBaseItemType());
        if (pBaseItem != NULL &&
            pBaseItem->m_nModelType == BASEITEM_MODEL_TYPE_BODY_VARIATION)
        {
            g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        }
        if (nMode == 0)
        {
            if (pItem->m_oidVisibleOwner == OBJECT_INVALID)
            {
                pItem->SetObjectVisibilityOnSetArea(pArea);
                pItem->AttachToScene(pArea->m_pScene);
                CClientAIMaster* pAIMaster =
                    g_pAppManager->GetClientExoApp()->GetClientAIMaster();
                pAIMaster->AddObject(pItem);
                HandleServerToPlayerActiveItemProperties(oidItem);
                return TRUE;
            }
            else
            {
                CSWCCreature* pEquippedBy = pItem->GetEquippedBy();
                if (pEquippedBy != NULL)
                {
                    if (pEquippedBy->GetEquippedItemID(INVENTORY_SLOT_RIGHTHAND) == oidItem)
                        pEquippedBy->EquipToInventorySlot(INVENTORY_SLOT_RIGHTHAND, NULL, 0);
                    if (pEquippedBy->GetEquippedItemID(INVENTORY_SLOT_LEFTHAND) == oidItem)
                        pEquippedBy->EquipToInventorySlot(INVENTORY_SLOT_LEFTHAND, NULL, 0);
                    if (pEquippedBy->GetEquippedItemID(INVENTORY_SLOT_HEAD) == oidItem)
                        pEquippedBy->EquipToInventorySlot(INVENTORY_SLOT_HEAD, NULL, 0);
                }
                else
                {
                    CClientAIMaster* pAIMaster =
                        g_pAppManager->GetClientExoApp()->GetClientAIMaster();
                    pAIMaster->AddObject(pItem);
                }
                pItem->SetEquippedBy(NULL);
                CGameObject* pPreviousOwner;
                unsigned long oidPreviousOwner = pItem->m_oidVisibleOwner;
                if (pObjectArray->GetGameObject(oidPreviousOwner, &pPreviousOwner) ==
                        CGameObjectArray::SUCCESS && pPreviousOwner->AsSWCCreature() != NULL)
                {
                    SwitchWeaponEvent(NULL, NULL, pPreviousOwner->AsSWCCreature());
                }
                pItem->SetArea(NULL);
                pItem->AttachToScene(pArea->m_pScene);
            }
            HandleServerToPlayerActiveItemProperties(oidItem);
            return TRUE;
        }
        else if (nMode == 1)
        {
            pItem->SetArea(NULL);
            *ppItem = pItem;
            HandleServerToPlayerActiveItemProperties(oidItem);
            return TRUE;
        }
    }
    CSWCCreature* pPlayerCreature =
        g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pPlayerCreature != NULL && pPlayerCreature->GetAppearance() != NULL)
    {
        cGender = pPlayerCreature->GetAppearance()->GetGenderChar();
    }
    CSWCItem* pItem = CreateItem(nBaseItem, nModelVariation, cGender);
    if (pItem == NULL)
    {
        return FALSE;
    }
    pItem->SetId(oidItem);
    if (nMode == 1)
    {
        pItem->AttachToScene(NULL);
        pItem->SetArea(NULL);
        *ppItem = pItem;
    }
    else
    {
        pItem->AttachToScene(pArea->m_pScene);
        pItem->SetArea(pArea);
        CClientAIMaster* pAIMaster =
            g_pAppManager->GetClientExoApp()->GetClientAIMaster();
        pAIMaster->AddObject(pItem);
    }
    if (pObjectArray->AddExternalObject(oidItem, pItem, 1) != CGameObjectArray::SUCCESS)
    {
        return FALSE;
    }
    HandleServerToPlayerActiveItemProperties(oidItem);
    return TRUE;
}
// PC 0x006A3680 GOG 0x006A3460 Xbox 0x00073440
BOOL CSWCMessage::HandleServerToPlayerItemUpdate_Delete()
{
    unsigned long oidItem = ReadOBJECTIDClient();
    BOOL bDelete = ReadBOOL();
    CGameObjectArray* pGameObjectArray;
    CGameObject* pGameObject;
    CSWCItem* pItem;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pGameObjectArray = g_pAppManager->m_pClientExoApp->GetGameObjectArray();
    if (bDelete == TRUE)
    {
        if (pGameObjectArray->Delete(oidItem, &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject != NULL)
        {
            if (pGameObject->AsSWCItem() != NULL)
            {
                pItem = pGameObject->AsSWCItem();
                if (pItem != NULL)
                {
                    delete pItem;
                    return TRUE;
                }
            }
            return TRUE;
        }
        return FALSE;
    }
    if (pGameObjectArray->GetGameObject(oidItem, &pGameObject) !=
        CGameObjectArray::SUCCESS)
    {
        return FALSE;
    }
    pItem = pGameObject->AsSWCItem();
    if (pItem == NULL)
    {
        return FALSE;
    }
    pItem->SetArea(NULL);
    if (pItem->GetEquippedBy() == NULL)
    {
        pItem->AttachToScene(NULL);
    }
    return TRUE;
}
// PC 0x006A3750 GOG 0x006A3530 Xbox 0x00073510
BOOL CSWCMessage::HandleServerToPlayerItemUpdate_Update(
    unsigned long oidObject, unsigned long nUpdateMask)
{
    CResRef cResRef;
    CSWCItem* pItem;
    CSWCArea* pArea;
    CClientExoApp* pApp;

    pApp = g_pAppManager->m_pClientExoApp;
    pItem = pApp->GetItemByGameObjectID(oidObject);
    if (pItem == NULL)
    {
        return FALSE;
    }
    pArea = g_pAppManager->m_pClientExoApp->GetModule()->m_pArea;
    pItem->AttachToScene(pArea->m_pScene);
    pItem->SetArea(pArea);
    return TRUE;
}
// PC 0x006A37C0 GOG 0x006A35A0 Xbox 0x000735A0
int CSWCMessage::HandleServerToPlayerLogin(unsigned char nMinor)
{
    CExoString sPlayerName;
    CExoString sPassword;
    int anPlayerIds[LOGIN_PLAYER_CAPACITY];
    unsigned char acPlayerTypes[LOGIN_PLAYER_CAPACITY];

    if (MessageReadOverflow(1))
        return 0;

    switch (nMinor)
    {
    case LOGIN_ACCEPTED:
        if (MessageReadUnderflow(1))
            return 0;
        g_bLoggedIn = TRUE;
        return 1;
    case LOGIN_ACKNOWLEDGED:
        if (MessageReadUnderflow(1))
            return 0;
        return 1;
    case LOGIN_CHARACTER_QUERY:
        {
            unsigned char nPlayers = ReadBYTE(8);
            for (unsigned char i = 0; i < nPlayers; ++i)
            {
                anPlayerIds[i] = ReadINT(32);
                acPlayerTypes[i] = ReadBYTE(8);
            }
            unsigned long nPlayerId = ReadDWORD(32);
            return 1;
        }
    case LOGIN_NEED_CHARACTER:
        g_pAppManager->m_pClientExoApp->EndLoadBar();
        return 1;
    case LOGIN_CHARACTER_FAIL:
        {
            unsigned long nCharacterId = ReadDWORD(32);
            if (MessageReadOverflow(1) || MessageReadUnderflow(1))
                return 0;
            return 1;
        }
    }
    return 0;
}
// PC 0x006A3990 GOG 0x006A3770 Xbox 0x00073710
int CSWCMessage::HandleServerToPlayerLoadBar(unsigned char nMinor)
{

    if (MessageReadOverflow(1))
        return 0;

    switch (nMinor)
    {
    case LOAD_BAR_START_STALL_EVENT:
        {
            unsigned long nEvent = ReadDWORD(32);
            if (MessageReadOverflow(1) || MessageReadUnderflow(1))
                return 0;
            BOOL bSuppressLoadBar = g_pAppManager->GetClientExoApp()
                ->m_pcExoAppInternal->m_bSuppressLoadBar;
            if (bSuppressLoadBar != FALSE && nEvent == LOADBAR_STALL_EVENT_SAVE_GAME)
            {
                g_pAppManager->GetClientExoApp()->m_pcExoAppInternal
                    ->m_bSaveStallEventSuppressed = TRUE;
                return 1;
            }
            if (g_pAppManager->m_pServerExoApp != NULL)
                return 1;
            if (nEvent == LOADBAR_STALL_EVENT_SAVE_GAME)
            {
                CExoString sFeedback("");
                g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                    FEEDBACK_MESSAGE_SAVE_GAME_STARTED, NULL, sFeedback);
            }
            g_pAppManager->m_pReentrantServerStats->StartStallEvent(nEvent);
            g_pAppManager->m_pReentrantServerStats->m_nProgress = 0;
            g_pAppManager->m_pReentrantServerStats->m_nProgressTotal = 0;
            return 1;
        }
    case LOAD_BAR_UPDATE_STALL_EVENT:
        {
            unsigned long nProgress = ReadDWORD(32);
            unsigned long nTotal = ReadDWORD(32);
            if (MessageReadOverflow(1) || MessageReadUnderflow(1))
                return 0;
            if (g_pAppManager->m_pClientExoApp->m_pcExoAppInternal
                    ->m_bSaveStallEventSuppressed == TRUE)
                return 1;
            if (g_pAppManager->m_pServerExoApp != NULL)
                return 1;
            g_pAppManager->m_pReentrantServerStats->m_nProgress = nProgress;
            if (nTotal != STALL_EVENT_PROGRESS_UNCHANGED)
                g_pAppManager->m_pReentrantServerStats->m_nProgressTotal = nTotal;
            return 1;
        }
    case LOAD_BAR_END_STALL_EVENT:
        {
            unsigned long nEvent = ReadDWORD(32);
            unsigned long bShutDown = ReadDWORD(3);
            if (MessageReadOverflow(1) || MessageReadUnderflow(1))
                return 0;
            if (g_pAppManager->GetClientExoApp()->GetExoAppInternal()
                    ->m_bSaveStallEventSuppressed == TRUE)
            {
                g_pAppManager->GetClientExoApp()->GetExoAppInternal()
                    ->m_bSaveStallEventSuppressed = FALSE;
                return 1;
            }
            g_pAppManager->GetClientExoApp()->GetExoAppInternal()
                ->m_bShutDownToMainMenuPending = bShutDown;
            if (g_pAppManager->m_pServerExoApp != NULL)
                return 1;
            if (nEvent == LOADBAR_STALL_EVENT_SAVE_GAME)
            {
                CExoString sFeedback("");
                g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                    FEEDBACK_MESSAGE_SAVE_GAME_FINISHED, NULL, sFeedback);
            }
            g_pAppManager->m_pReentrantServerStats->m_bOperationEndPending = TRUE;
            return 1;
        }
    }
    return 0;
}
// PC 0x006A3C10 GOG 0x006A39F0 Xbox 0x00073970
BOOL CSWCMessage::HandleServerToPlayerSoundObject_Play()
{
    unsigned long oidObject = ReadOBJECTIDClient();
    CSWCSoundObject* pSoundObject;

    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1) != 0))
    {
        pSoundObject =
            g_pAppManager->m_pClientExoApp->GetSoundObjectByGameObjectID(
                oidObject);
        if (pSoundObject != NULL)
        {
            pSoundObject->Play();
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A3C60 GOG 0x006A3A40 Xbox 0x000739C0
BOOL CSWCMessage::HandleServerToPlayerSoundObject_Stop()
{
    unsigned long oidObject = ReadOBJECTIDClient();
    CSWCSoundObject* pSoundObject;

    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1) != 0))
    {
        pSoundObject =
            g_pAppManager->m_pClientExoApp->GetSoundObjectByGameObjectID(
                oidObject);
        if (pSoundObject != NULL)
        {
            pSoundObject->Stop();
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A3CB0 GOG 0x006A3A90 Xbox 0x00073A10
BOOL CSWCMessage::HandleServerToPlayerSoundObject_ChangePosition()
{
    Vector vPosition;
    unsigned long oidObject = ReadOBJECTIDClient();
    CSWCSoundObject* pSoundObject;

    vPosition.m_fX = ReadFLOAT(1.0f, 32);
    vPosition.m_fY = ReadFLOAT(1.0f, 32);
    vPosition.m_fZ = ReadFLOAT(1.0f, 32);
    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1) != 0))
    {
        pSoundObject =
            g_pAppManager->m_pClientExoApp->GetSoundObjectByGameObjectID(
                oidObject);
        if (pSoundObject != NULL)
        {
            pSoundObject->ChangePosition(vPosition);
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A3D60 GOG 0x006A3B40 Xbox 0x00073AC0
int CSWCMessage::HandleServerToPlayerParty(unsigned char nMinor)
{
    if (MessageReadOverflow(1))
        return 0;

    switch (nMinor)
    {
    case MESSAGE_PARTY_INVITE:
        ReadOBJECTIDClient();
        return 1;
    case MESSAGE_PARTY_LIST:
    case MESSAGE_PARTY_LIST_ADD:
        {
            CGameObjectArray* pObjectArray = g_pAppManager->GetClientExoApp()
                ->m_pcExoAppInternal->m_pGameObjectArray;
            int nCount = ReadINT(32);
            for (; nCount > 0; --nCount)
            {
                unsigned long oidObject = ReadOBJECTIDClient();
                CGameObject* pObject;
                if (pObjectArray->GetGameObject(oidObject, &pObject) ==
                        CGameObjectArray::SUCCESS)
                    pObject->AsSWCCreature();
            }
        }
        break;
    case MESSAGE_PARTY_LIST_REMOVE:
        {
            int nCount = ReadINT(32);
            for (; nCount > 0; --nCount)
                ReadOBJECTIDClient();
        }
        break;
    default:
        return 0;
    }
    return 1;
}
// PC 0x006A3E40 GOG 0x006A3C20 Xbox 0x00073BA0
BOOL CSWCMessage::HandleServerToPlayerServerStatus(unsigned char nMinor)
{
    CExoString sCommand;
    CClientExoApp* pClientExoApp;

    if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        return FALSE;

    g_pAppManager->m_pClientExoApp->GetPlayModulePanel();
    switch (nMinor)
    {
    case SERVER_STATUS_RUN_REQUEST:
        g_pAppManager->m_pClientExoApp->ServerModeChange(
            CClientExoApp::SERVER_MODE_RUN_REQUESTED);
        sCommand.Format("%c%s.%s", MODULE_COMMAND_PREFIX, "Module", "Run");
        pClientExoApp = g_pAppManager->m_pClientExoApp;
        pClientExoApp->GetNetLayer()->SendMessageToPlayer(
            CNetLayer::PLAYERID_SERVER, (unsigned char*)sCommand.CStr(),
            sCommand.GetLength(), 0);
        return TRUE;
    case SERVER_STATUS_RESET:
        g_pAppManager->m_pClientExoApp->ServerModeChange(
            CClientExoApp::SERVER_MODE_RESET);
        return TRUE;
    case SERVER_STATUS_CHARACTER_LOGIN:
        g_pAppManager->m_pClientExoApp->ServerModeChange(
            CClientExoApp::SERVER_MODE_CHARACTER_LOGIN);
        if (g_pAppManager->m_pClientExoApp->GetLoadFromIFO())
        {
            g_pAppManager->m_pClientExoApp->SetLoadFromIFO(0);
        }
        else if (g_pAppManager->m_pClientExoApp->GetPlayerCharacterSet())
        {
            SendPlayerToServerLogin_LoginLocalCharacter(
                g_pAppManager->m_pClientExoApp->GetPlayerCharacterName(), 0);
        }
        return TRUE;
    default:
        return FALSE;
    }
    return FALSE;
}
// PC 0x006A4000 GOG 0x006A3DE0 Xbox 0x00073D50
BOOL CSWCMessage::HandleServerToPlayerTriggerUpdate_Update(
    unsigned long oidObject, unsigned long nUpdateMask)
{
    CSWCTrigger* pTrigger;
    BOOL bHighlight;
    CClientExoApp* pApp;

    pApp = g_pAppManager->m_pClientExoApp;
    pTrigger = pApp->GetTriggerByGameObjectID(oidObject);
    if (pTrigger == NULL)
    {
        return FALSE;
    }
    if ((nUpdateMask & 0x10) != 0 && pTrigger->m_bTrap != FALSE)
    {
        bHighlight = ReadBOOL();
        pTrigger->m_bHostile = bHighlight;
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (bHighlight != FALSE)
        {
            pTrigger->UpdateTriggerColor(0);
            return TRUE;
        }
        pTrigger->UpdateTriggerColor(1);
    }
    return TRUE;
}
// PC 0x006A4090 GOG 0x006A3E70 Xbox 0x00073DE0
BOOL CSWCMessage::HandleServerToPlayerTriggerUpdate_Add()
{

    Vector vVertex;
    CExoString sName;
    CExoString sTag;
    BOOL bHostile = FALSE;
    unsigned long oidTrigger = ReadOBJECTIDClient();
    sName = ReadCExoLocStringClient(CResRef(), NULL);
    BOOL bTrap = ReadBOOL();
    BOOL bAreaTransition = ReadBOOL();
    unsigned char nCursor = ReadBYTE(8);
    unsigned char nTrapType;
    if (bTrap != FALSE)
    {
        bHostile = ReadBOOL();
        nTrapType = ReadBYTE(8);
    }
    float fHighlightFade = ReadFLOAT(1.0f, 32);
    sTag = ReadCExoLocStringClient(CResRef(), NULL);
    unsigned char nVertices = ReadBYTE(8);
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    CGameObjectArray* pObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    CSWCTrigger* pTrigger = new CSWCTrigger;
    if (bTrap != FALSE)
    {
        CExoString sModel;
        bool bMissingModel;
        {
            CExoString sColumn("Model");
            C2DA* pTraps = g_pRules->Get2DArrays()->m_pTraps;
            bMissingModel = !pTraps->GetCExoStringEntry(nTrapType, sColumn, &sModel);
        }
        if (bMissingModel)
        {
            sModel = "v_mnfrag";
        }
        pTrigger->LoadModel(sModel, CSWCObject::MODEL_SLOT_DEFAULT,
                            CSWCTrigger::LOAD_MODEL_FLAGS_TRIGGER);
    }
    else
    {
        pTrigger->LoadModel("EMPTY", CSWCObject::MODEL_SLOT_DEFAULT,
                            CSWCTrigger::LOAD_MODEL_FLAGS_TRIGGER);
    }
    pTrigger->SetId(oidTrigger);
    pTrigger->SetArea(pArea);
    if (pObjectArray->AddExternalObject(oidTrigger, pTrigger, 1) !=
        CGameObjectArray::SUCCESS)
    {
        return FALSE;
    }
    CClientAIMaster* pAIMaster =
        g_pAppManager->GetClientExoApp()->GetClientAIMaster();
    pAIMaster->AddObject(pTrigger);
    pTrigger->m_sName = sName;
    if (bTrap != FALSE)
    {
        pTrigger->m_bTrap = TRUE;
        pTrigger->m_cTriggerType = nTrapType;
    }
    else if (bAreaTransition != FALSE)
    {
        pTrigger->m_bAreaTransition = TRUE;
    }
    pTrigger->m_bHostile = bHostile;
    pTrigger->SetCursor(nCursor);
    int nCurrentVertices = pTrigger->m_nNumVertices;
    pTrigger->m_fHighlightFade = fHighlightFade;
    if (nCurrentVertices < nVertices)
    {
        pTrigger->m_pvVertices = new Vector[nVertices];
        pTrigger->m_nNumVertices = nVertices;
    }
    for (int i = 0; i < nVertices; ++i)
    {
        vVertex.m_fX = ReadFLOAT(1.0f, 32);
        vVertex.m_fY = ReadFLOAT(1.0f, 32);
        vVertex.m_fZ = ReadFLOAT(1.0f, 32) + 0.05f;
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        Vector* pVertex = &pTrigger->m_pvVertices[i];
        *pVertex = vVertex;
    }
    if (bTrap != FALSE)
    {
        CAurScene* pScene = pArea->m_pScene;
        pTrigger->AttachToScene(pScene);
    }
    else if (bAreaTransition != FALSE)
    {
        pTrigger->AddToRenderList(CSWCTrigger::RENDER_AREA_TRANSITION);
        pTrigger->DisplayTrigger(1);
    }
    else
    {
        pTrigger->AddToRenderList(CSWCTrigger::RENDER_TRIGGER);
    }
    pTrigger->SpecialDisplayTrigger(RenderQATriggers);
    pTrigger->m_sTag = sTag;
    return TRUE;
}
// PC 0x006A4540 GOG 0x006A4320 Xbox 0x000741F0
BOOL CSWCMessage::HandleServerToPlayerTriggerUpdate_Delete()
{

    unsigned long oidTrigger = ReadOBJECTIDClient();
    unsigned char nMode = ReadBYTE(8);
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    CSWCTrigger* pTrigger =
        g_pAppManager->GetClientExoApp()->GetTriggerByGameObjectID(oidTrigger);
    if (pTrigger == NULL)
    {
        return FALSE;
    }
    pTrigger->RemoveFromRenderList();
    if (nMode == TRIGGER_DELETE_EXPLODE)
    {
        CExoString sExplosionSound;
        unsigned char nTriggerType = pTrigger->m_cTriggerType;
        if (nTriggerType != 255)
        {
            BOOL bFound;
            {
                CExoString sColumn("ExplosionSound");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pTraps = p2DArrays->m_pTraps;
                bFound = pTraps->GetCExoStringEntry(nTriggerType, sColumn,
                                                    &sExplosionSound);
            }
            if (bFound)
            {
                g_pExoSound->Play3DOneShotSound(sExplosionSound, pTrigger->m_vPosition,
                    0.0f, CExoSound::PRIORITY_GROUP_TRIGGER, 0, 0, 0.0f, 0.0f);
            }
        }
        pTrigger->AddFireAndForgetAnimation(CSWCTrigger::TRIGGER_ANIMATION_EXPLODE, NULL, 0);
    }
    else if (nMode == TRIGGER_DELETE_DISARM)
    {
        pTrigger->AddFireAndForgetAnimation(CSWCTrigger::TRIGGER_ANIMATION_DISARM, NULL, 0);
    }
    else
    {
        CGameObject* pObject;
        CGameObjectArray* pGameObjectArray =
            g_pAppManager->GetClientExoApp()->GetGameObjectArray();
        if (pGameObjectArray->Delete(oidTrigger, &pObject) != CGameObjectArray::SUCCESS)
        {
            return FALSE;
        }
        if (pObject == NULL)
        {
            return FALSE;
        }
        delete pObject->AsSWCTrigger();
    }
    return TRUE;
}
// PC 0x006A4700 GOG 0x006A44E0 Xbox 0x00074390
BOOL CSWCMessage::HandleServerToPlayerUpdate_GuiQuickbarItemUseCount()
{
    unsigned char nCount = ReadBYTE(8);
    unsigned long oidItem;
    unsigned char nProperty;
    unsigned short nUses;
    CSWCItem* pItem;
    CSWItemProperty* pProperty;
    int i;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    for (i = 0; i < nCount; i++)
    {
        ReadBYTE(8);
        ReadBYTE(8);
        oidItem = ReadOBJECTIDClient();
        nProperty = ReadBYTE(8);
        nUses = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        pItem = g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            pProperty = pItem->GetActiveProperty(nProperty);
            if (pProperty == NULL || pProperty->m_nCostValue == CSWItemProperty::ACTIVATE_ITEM_SINGLE_USE)
            {
                pItem->SetStackSize(nUses);
            }
            else
            {
                pItem->SetItemPropertyUsesLeft(nProperty, nUses);
            }
        }
    }
    return TRUE;
}
BOOL CSWCMessage::HandleServerToPlayerUpdate_GuiInventory()  // PC 0x006A47F0 GOG 0x006A45D0 Xbox 0x00074480
{
    unsigned char nMode = ReadCHAR(8);
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    if (nMode == GUI_INVENTORY_RECORD_ADD)
    {
        int nSlot = ReadINT(32);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        CSWCItem* pItem;
        if (!HandleServerToPlayerItemUpdate_Add(1, &pItem))
        {
            return FALSE;
        }
        pItem->m_nEquipSlot = nSlot;
        pItem->m_nInventorySlot = INVENTORY_SLOT_INVALID;
        CSWCCreature* pCreature;
        int nOverrideCharacter =
            g_pAppManager->m_pClientExoApp->GetInGameGui()->GetTopMenuOverrideCharacter();
        if (nOverrideCharacter != -1)
        {
            CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
            pCreature = ((CSWSCreature*)pServerExoApp->GetGameObject(
                pServerExoApp->GetPartyTable()->GetNPCObject(nOverrideCharacter, 0, 1)))
                ->GetClientCreature();
        }
        else
        {
            pCreature = g_pAppManager->m_pClientExoApp->GetPlayerCreature();
        }
        if (pCreature != NULL)
        {
            if (pCreature->GetEquippedItemID(nSlot) != pItem->GetId())
                pCreature->EquipToInventorySlot(nSlot, pItem, 0);
        }
        return TRUE;
    }
    else if (nMode == GUI_INVENTORY_RECORD_DELETE)
    {
        ReadINT(32);
        return !MessageReadOverflow(1);
    }
    return FALSE;
}
BOOL CSWCMessage::HandleServerToPlayerUpdate_GuiRepository(BOOL bBank)  // PC 0x006A4910 GOG 0x006A46F0 Xbox 0x000745A0
{
    unsigned char nMode = ReadCHAR(8);
    unsigned long oidItem;
    int nStackSize;
    int nCost;
    CSWCItem* pItem;
    CSWCItem* pNewItem;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nMode == 65)
    {
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        HandleServerToPlayerItemUpdate_Add(1, &pNewItem);
        return TRUE;
    }
    if (nMode == 85)
    {
        oidItem = ReadOBJECTIDClient();
        nStackSize = ReadDWORD(32);
        nCost = ReadDWORD(32);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        pItem = g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            pItem->SetStackSize(nStackSize);
            pItem->m_nCost = nCost;
        }
        return TRUE;
    }
    if (nMode == 68)
    {
        oidItem = ReadOBJECTIDClient();
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidItem);
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A4A10 GOG 0x006A47F0 Xbox 0x000746A0
BOOL CSWCMessage::HandleServerToPlayerUpdate_GuiContainer()
{
    unsigned char nMode = ReadCHAR(8);
    unsigned char nSlot;
    unsigned char nContainerType;
    unsigned long oidItem;
    int nStackSize;
    int nCost;
    CSWCItem* pItem;
    CSWCItem* pNewItem;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nMode == 'P')
    {
        ReadBYTE(8);
    }
    else if (nMode == 'A')
    {
        nSlot = ReadBYTE(8);
        nContainerType = ReadBYTE(8);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        HandleServerToPlayerItemUpdate_Add(1, &pNewItem);
        pItem = pNewItem;
        pItem->m_nContainerSlot = nSlot;
        pItem->m_nContainerType = nContainerType;
        pNewItem->m_bInRepository = TRUE;
        return TRUE;
    }
    else if (nMode == 'U')
    {
        oidItem = ReadOBJECTIDClient();
        nStackSize = ReadDWORD(32);
        nCost = ReadDWORD(32);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            pItem->SetStackSize(nStackSize);
            pItem->m_nCost = nCost;
        }
        return TRUE;
    }
    else if (nMode == 'D')
    {
        oidItem = ReadOBJECTIDClient();
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
        return TRUE;
    }
    else if (nMode == 'M')
    {
        nSlot = ReadBYTE(8);
        nContainerType = ReadBYTE(8);
        oidItem = ReadOBJECTIDClient();
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        pItem = g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
        if (pItem == NULL)
        {
            return FALSE;
        }
        pItem->m_nContainerSlot = nSlot;
        pItem->m_nContainerType = nContainerType;
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A4BD0 GOG 0x006A49B0 Xbox 0x00074860
int CSWCMessage::GetSingleCustomTokenStringPart(int nToken,
                                                unsigned long nStrRef,
                                                CExoString& sResult)
{
    int bSuccess = FALSE;
    CExoString sText;

    if (nToken != 0)
    {
        {
            CExoString sToken(nToken);
            g_pTlkTable->SetCustomToken(0, sToken);
        }
        sText = g_pSWTlkTable->Fetch(nStrRef, NULL, 0, 0);
        sResult = sResult + sText;
        bSuccess = TRUE;
    }
    return bSuccess;
}
// PC 0x006A4CD0 GOG 0x006A4AB0 Xbox 0x00074930
int CSWCMessage::HandleServerToPlayerSafeProjectileProjectile()
{

    int bResult = FALSE;
    unsigned long oidSource = ReadOBJECTIDClient();
    unsigned long oidTarget = ReadOBJECTIDClient();
    Vector vStart = ReadVector();
    Vector vEnd = ReadVector();
    unsigned long nTime = ReadINT(32);
    unsigned char nAttackResult = ReadBYTE(8);
    unsigned long nWeaponHand = ReadINT(32);
    unsigned char nAmmunitionType = ReadBYTE(8);
    unsigned char nVariation = ReadBYTE(8);
    unsigned long nSourceDuration = ReadINT(32);

    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidSource);
    if (pCreature != NULL)
    {
        Vector vPosition = vStart;
        BOOL bHookFound = FALSE;
        unsigned long nSlot = 0;
        CExoString sHook;
        if (nWeaponHand == SAFE_PROJECTILE_HAND_LEFT)
        {
            if (pCreature->GetModel(255, 1)->GetPart("lbullet") != NULL)
            {
                bHookFound = TRUE;
                sHook = "lbullet";
            }
            else
            {
                nSlot = INVENTORY_SLOT_LEFTHAND;
                sHook = "bullethook";
            }
        }
        else if (nWeaponHand == SAFE_PROJECTILE_HAND_RIGHT)
        {
            if (pCreature->GetModel(255, 1)->GetPart("rbullet") != NULL)
            {
                bHookFound = TRUE;
                sHook = "rbullet";
            }
            else
            {
                nSlot = INVENTORY_SLOT_RIGHTHAND;
                sHook = "bullethook";
            }
        }
        else if (nWeaponHand == SAFE_PROJECTILE_HAND_CREATURE)
        {
            sHook = "impact";
        }

        Quaternion qOrientation;
        CAurObject* pModel = NULL;
        if (bHookFound)
        {
            pModel = pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1);
            pModel->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
        }
        else
        {
            if (nWeaponHand == SAFE_PROJECTILE_HAND_CREATURE)
            {
                pModel = pCreature->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1);
            }
            else
            {
                CGameObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(
                    pCreature->GetEquippedItemID(nSlot));
                if (pObject != NULL && pObject->AsSWCItem() != NULL)
                {
                    pModel = pObject->AsSWCItem()->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1);
                }
            }
            if (pModel != NULL)
            {
                pModel->GetPartPosition(sHook.CStr(), &vPosition, &qOrientation);
            }
        }

        if (nAmmunitionType != 0xFF)
        {
            CExoString sModelColumn;
            CExoString sModel;
            CExoString sShotSoundColumn;
            CExoString sShotSound;
            CExoString sImpactSoundColumn;
            CExoString sImpactSound;
            CExoString sMuzzleFlash;
#ifdef _XBOX
            CTwoDimArrays* pXbox2DArrays = g_pRules->Get2DArrays();
            EXOXBOXASSERT(pXbox2DArrays->m_pAmmunitionTypes);
            C2DA* pAmmunitionTypes = pXbox2DArrays->m_pAmmunitionTypes;
#else
            C2DA* pAmmunitionTypes = g_pRules->Get2DArrays()->m_pAmmunitionTypes;
#endif
            CSWCProjectile* pProjectile = new CSWCProjectile;

            sModelColumn.Format("Model%d", nVariation);
            pAmmunitionTypes->GetCExoStringEntry(nAmmunitionType, sModelColumn,
                                                 &sModel);
            if (!pProjectile->LoadModel(sModel, 255, 0))
            {
                delete pProjectile;
                return 0;
            }
            pProjectile->SetEnvMap(255, 1, 0, "DEFAULT");
            pProjectile->SetPosition(vPosition);
            pProjectile->SetOrientation(normalize(vEnd - vStart));
            pProjectile->m_nOrientationType =
                CSWCProjectile::PROJECTILE_ORIENTATION_MOVEMENT;
            pProjectile->SetDesiredPositionTimer(nTime);
            pProjectile->m_nProjectileDuration = 0;
            pProjectile->SetAnimation(CSWCProjectile::PROJECTILE_ANIMATION_TRAVEL);
            sImpactSoundColumn.Format("ImpactSound%d", nVariation);
            pAmmunitionTypes->GetCExoStringEntry(nAmmunitionType,
                                                 sImpactSoundColumn,
                                                 &sImpactSound);
#ifdef _XBOX
            pProjectile->m_cImpactSound = static_cast<const CResRef&>(sImpactSound.CStr());
#else
            {
                CResRef cImpactSound(sImpactSound.CStr());
                pProjectile->m_cImpactSound = cImpactSound;
            }
#endif

            switch (nAttackResult)
            {
            case ATTACK_RESULT_HIT_SUCCESSFUL:
            case ATTACK_RESULT_CRITICAL_HIT:
            case ATTACK_RESULT_AUTOMATIC_HIT:
            case ATTACK_RESULT_ATTACK_RESISTED:
                pProjectile->SetDesiredTargetObject(oidTarget, "impact");
                pProjectile->m_nImpactType = CSWCProjectile::IMPACT_UNATTACHED_1;
                pProjectile->SetSpawnCombatVisualOnImpact(
                    1, nAttackResult == ATTACK_RESULT_CRITICAL_HIT, 0);
                pProjectile->SetProjectileType(
                    CSWCProjectile::PROJECTILE_PATH_TYPE_HOMING);
                break;
            case ATTACK_RESULT_PARRIED:
            case ATTACK_RESULT_DEFLECTED:
            case ATTACK_RESULT_WIDE_MISS:
                pProjectile->m_nSourceTargetId = oidSource;
                pProjectile->m_nImpactType = CSWCProjectile::IMPACT_UNATTACHED_1;
                pProjectile->m_nSourceDuration = nSourceDuration;
                pProjectile->SetDesiredTargetObject(oidTarget, "impact_bolt");
                if (nAttackResult == ATTACK_RESULT_PARRIED)
                {
                    pProjectile->SetSourcePosition(vEnd);
                    pProjectile->SetProjectileType(
                        CSWCProjectile::PROJECTILE_PATH_TYPE_PARRIED);
                }
                else if (nAttackResult == ATTACK_RESULT_WIDE_MISS)
                {
                    float fRadius = 0.0f;
                    CSWCCreature* pTarget =
                        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
                            oidTarget);
                    if (pTarget != NULL)
                    {
                        CSWCArea* pArea = pTarget->m_pArea;
                        pProjectile->SetArea(pArea);
                        int nAppearance = pTarget->GetAppearance()->m_nAppearance;
                        int nForceShield = pTarget->GetForceShield();
                        int nShield = 0;
                        int nShieldAppearance = 0;
                        CExoString sColumn;
                        while (nShieldAppearance != nAppearance && ++nShield <= 4)
                        {
                            sColumn.Format("Appearance_0%d", nShield);
#ifdef _XBOX
                            g_pRules->Get2DArrays()->GetForceShields()->GetINTEntry(
                                nForceShield, sColumn, &nShieldAppearance);
#else
                            C2DA* pForceShields = g_pRules->Get2DArrays()->m_pForceShields;
                            pForceShields->GetINTEntry(nForceShield, sColumn,
                                                       &nShieldAppearance);
#endif
                        }
                        sColumn.Format("Radius_0%d", nShield);
#ifdef _XBOX
                        g_pRules->Get2DArrays()->GetForceShields()->GetFLOATEntry(
                            nForceShield, sColumn, &fRadius);
#else
                        C2DA* pForceShields = g_pRules->Get2DArrays()->m_pForceShields;
                        pForceShields->GetFLOATEntry(nForceShield, sColumn, &fRadius);
#endif
                    }
                    pProjectile->m_fSourceDistance = fRadius;
                    pProjectile->SetSourcePosition(vEnd);
                    pProjectile->SetSpawnCombatVisualOnImpact(1, 0, 0);
                    pProjectile->SetProjectileType(
                        CSWCProjectile::PROJECTILE_PATH_TYPE_REFLECTED);
                }
                else
                {
                    pProjectile->m_nImpactType = CSWCProjectile::IMPACT_UNATTACHED_1;
                    pProjectile->SetSourcePosition(pCreature->m_vPosition);
                    pProjectile->SetSpawnCombatVisualOnImpact(1, 0, 0);
                    pProjectile->SetProjectileType(
                        CSWCProjectile::PROJECTILE_PATH_TYPE_DEFLECTED);
                }
                break;
            default:
                pProjectile->SetDesiredTargetObject(OBJECT_INVALID, "");
                pProjectile->SetDesiredPosition(vEnd);
                pProjectile->SetProjectileType(
                    CSWCProjectile::PROJECTILE_PATH_TYPE_HOMING);
                break;
            }

            CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
            if (pModule != NULL && pModule->m_pArea != NULL)
            {
                CAurScene* pScene = pModule->m_pArea->m_pScene;
                pProjectile->AttachToScene(pScene);
                pAmmunitionTypes->GetCExoStringEntry(
                    nAmmunitionType, "MuzzleFlash", &sMuzzleFlash);
                pProjectile->CreateMuzzleFlash(sMuzzleFlash, pModel, sHook);
            }
            sShotSoundColumn.Format("ShotSound%d", nVariation);
            pAmmunitionTypes->GetCExoStringEntry(nAmmunitionType,
                                                 sShotSoundColumn, &sShotSound);
            g_pExoSound->Play3DOneShotSound(sShotSound.CStr(),
                                            vPosition, 0.0f, 15, 0, 0, 0.0f,
                                            0.0f);
            bResult = TRUE;
        }
    }
    return bResult;
}
// PC 0x006A56B0 GOG 0x006A5490 Xbox 0x000751E0
BOOL CSWCMessage::HandleServerToPlayerSafeProjectileSpell()
{

    Vector vStart;
    Vector vEnd;
    Vector vOrientation;
    CSWCObject* pSource = NULL;
    CSWCObject* pTarget = NULL;
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    unsigned long oidSource = ReadOBJECTIDClient();
    unsigned long oidTarget = ReadOBJECTIDClient();
    vStart.m_fX = ReadFLOAT(1.0f, 32);
    vStart.m_fY = ReadFLOAT(1.0f, 32);
    vStart.m_fZ = ReadFLOAT(1.0f, 32);
    vEnd.m_fX = ReadFLOAT(1.0f, 32);
    vEnd.m_fY = ReadFLOAT(1.0f, 32);
    vEnd.m_fZ = ReadFLOAT(1.0f, 32);
    unsigned long nProjectileTime = ReadDWORD(32);
    unsigned char nSpellType = ReadBYTE(8);
    ReadDWORD(32);
    ReadINT(32);
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    unsigned long nSpellId;
    unsigned long nPathType;
    if (nSpellType == CSWSObject::SPELL_PROJECTILE_TYPE_NORMAL)
    {
        nSpellId = ReadDWORD(32);
    }
    else if (nSpellType == CSWSObject::SPELL_PROJECTILE_TYPE_CUSTOM_PATH)
    {
        nSpellId = ReadDWORD(32);
        nPathType = ReadBYTE(8);
    }
    else
    {
        nPathType = ReadBYTE(8);
        ReadBYTE(8);
        ReadBYTE(8);
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    CGameObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidSource);
    if (pObject != NULL)
    {
        pSource = pObject->AsSWCObject();
    }
    pObject = g_pAppManager->GetClientExoApp()->GetGameObject(oidTarget);
    if (pObject != NULL)
    {
        pTarget = pObject->AsSWCObject();
    }
    Vector vDirection = vEnd - vStart;
    if (vDirection * vDirection > SAFE_PROJECTILE_MIN_DIRECTION_SQUARED)
    {
        vOrientation = normalize(vEnd - vStart);
    }
    else
    {
        vOrientation = Vector(1.0f, 0.0f, 0.0f);
    }
    unsigned long oidDummy;
    if (oidTarget != CGameObjectArray::INVALIDOBJID && pTarget == NULL)
    {
        CSWCCreature* pCreature = new CSWCCreature;
        if (pCreature == NULL)
        {
            return FALSE;
        }
        pCreature->m_nCameraFollowDelay = 0;
        CResRef cDummy("c_dummy");
        if (pCreature->LoadModel(cDummy, CSWCObject::MODEL_SLOT_DEFAULT, 0) &&
            g_pAppManager->GetClientExoApp()->GetPlayerCreature() != NULL)
        {
            CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetPlayerCreature()->m_pArea;
            if (pArea != NULL)
            {
                if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()->AddInternalObject(
                        oidDummy, pCreature, 0) != CGameObjectArray::SUCCESS)
                {
                    return FALSE;
                }
                pCreature->SetId(oidDummy);
                pCreature->SetArea(pArea);
                CClientAIMaster* pAIMaster =
                    g_pAppManager->GetClientExoApp()->GetClientAIMaster();
                pAIMaster->AddObject(pCreature);
                CAurScene* pScene = pArea->m_pScene;
                pCreature->AttachToScene(pScene);
                pCreature->SetPosition(vEnd);
                pCreature->m_vDesiredPosition = vEnd;
                pCreature->GetAppearance()->m_nAppearance = CCAppearanceInfo::APPEARANCE_SAFE_PROJECTILE_DUMMY;
                oidTarget = oidDummy;
            }
        }
        pCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, 1, nProjectileTime + 500, 0);
        pCreature->m_bFadeLocked = TRUE;
        pTarget = pCreature->AsSWCObject();
    }
    if (nSpellType == CSWSObject::SPELL_PROJECTILE_TYPE_NORMAL ||
        nSpellType == CSWSObject::SPELL_PROJECTILE_TYPE_CUSTOM_PATH)
    {
        CSWSpell* pSpell = g_pRules->m_pSpellArray->GetSpell(nSpellId);
        if (pSpell != NULL)
        {
            Quaternion qOrientation;
            Vector vProjectileStart;
            CResRef cSound;
            vProjectileStart = vStart;
            vProjectileStart.m_fZ += 1.0f;
            if (nSpellType == CSWSObject::SPELL_PROJECTILE_TYPE_NORMAL)
            {
                nPathType = pSpell->m_nProjectileType;
            }
            if (pSource != NULL)
            {
                if (pSource->AsSWCCreature() != NULL)
                {
                    CSWCSpellCastVisual* pCastVisual = pSource->AsSWCCreature()->m_pSpellCastVisual;
                    pCastVisual->LoadCastVisual(
                        pSpell->m_resCastHeadVisual, pSpell->m_resCastHandVisual,
                        pSpell->m_resCastGroundVisual, pSource->AsSWCCreature());
                    pCastVisual = pSource->AsSWCCreature()->m_pSpellCastVisual;
                    pCastVisual->m_bTimerRunning = TRUE;
                }
                if (pSource->GetModel(255, 1) != NULL)
                {
                    if (pSpell->m_nProjectileSpawnPoint == CSWSpell::PROJECTILE_SPAWN_HAND)
                    {
                        pSource->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1)->GetPartPosition("handconjure", &vProjectileStart, &qOrientation);
                    }
                    else if (pSpell->m_nProjectileSpawnPoint == CSWSpell::PROJECTILE_SPAWN_HEAD)
                    {
                        pSource->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1)->GetPartPosition("headconjure", &vProjectileStart, &qOrientation);
                    }
                    else if (pSpell->m_nProjectileSpawnPoint == CSWSpell::PROJECTILE_SPAWN_RIGHT_HAND)
                    {
                        pSource->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1)->GetPartPosition("rhand", &vProjectileStart, &qOrientation);
                    }
                    else
                    {
                        pSource->GetModel(CSWCObject::MODEL_SLOT_DEFAULT, 1)->GetPartPosition("root", &vProjectileStart, &qOrientation);
                    }
                }
            }
            cSound = pSpell->m_resCastSound;
            if (cSound.GetResRef()[0] != 0)
            {
                if (pSource != NULL)
                {
                    g_pExoSound->Play3DOneShotSound(cSound, pSource->m_vPosition,
                        1.5f, 13, 0, 0, 0.0f, 0.0f);
                }
                else
                {
                    g_pExoSound->Play3DOneShotSound(cSound, vStart,
                        1.5f, 13, 0, 0, 0.0f, 0.0f);
                }
            }
            if (pSpell->m_nProjectile)
            {
                CSWCProjectile* pProjectile = new CSWCProjectile;
                pProjectile->SetProjectileSpellId(nSpellId);
                if (pProjectile->LoadModel(pSpell->m_resProjectileModel, 255, 0))
                {
                    pProjectile->SetPosition(Vector(vProjectileStart.m_fX, vProjectileStart.m_fY, vProjectileStart.m_fZ));
                    if (nPathType != CSWCProjectile::PROJECTILE_PATH_TYPE_LINKED)
                    {
                        pProjectile->SetOrientation(Vector(0.0f, 1.0f, 1.0f));
                    }
                    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
                    if (pModule != NULL && pModule->m_pArea != NULL)
                    {
                        CAurScene* pScene = pModule->m_pArea->m_pScene;
                        pProjectile->AttachToScene(pScene);
                    }
                    pProjectile->SetDesiredPositionTimer(nProjectileTime);
                    pProjectile->SetAnimation(CSWCProjectile::PROJECTILE_ANIMATION_TRAVEL);
                    pProjectile->SetDesiredPosition(vEnd);
                    unsigned char nItemTargeting = pSpell->m_nItemTargeting;
                    if (nItemTargeting == CSWSpell::ITEM_TARGETING_HOMING)
                    {
                        pProjectile->SetDesiredTargetObject(oidTarget, "");
                    }
                    pProjectile->SetProjectileType(nPathType);
                    if (nPathType == CSWCProjectile::PROJECTILE_PATH_TYPE_BURST_UP)
                    {
                        for (int i = 4; i != 0; --i)
                        {
                            CSWCProjectile* pExtra = new CSWCProjectile;
                            pExtra->SetProjectileSpellId(nSpellId);
                            if (pExtra->LoadModel(pSpell->m_resProjectileModel, 255, 0))
                            {
                                pExtra->SetPosition(Vector(vProjectileStart.m_fX, vProjectileStart.m_fY, vProjectileStart.m_fZ));
                                pExtra->SetOrientation(vOrientation);
                                pModule = g_pAppManager->GetClientExoApp()->GetModule();
                                if (pModule != NULL && pModule->m_pArea != NULL)
                                {
                                    CAurScene* pScene = pModule->m_pArea->m_pScene;
                                    pExtra->AttachToScene(pScene);
                                }
                                pExtra->SetDesiredPositionTimer(nProjectileTime);
                                pExtra->SetAnimation(CSWCProjectile::PROJECTILE_ANIMATION_TRAVEL);
                                pExtra->SetDesiredPosition(vEnd);
                                pExtra->SetDesiredTargetObject(oidTarget, "");
                                pExtra->SetProjectileType(CSWCProjectile::PROJECTILE_PATH_TYPE_BURST_UP);
                            }
                            else
                            {
                                delete pExtra;
                            }
                        }
                    }
                }
                else
                {
                    delete pProjectile;
                }
            }
        }
    }
    return TRUE;
}
// PC 0x006A6040 GOG 0x006A5E20 Xbox 0x00075B00
BOOL CSWCMessage::HandleServerToPlayerCombatRound(unsigned char nMinor)
{
    CExoString sText;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nMinor == MESSAGE_COMBAT_ROUND_STARTED)
    {
        ReadBYTE(8);
    }
    return TRUE;
}
// PC 0x006A60E0 GOG 0x006A5EC0 Xbox 0x00075B60
int CSWCMessage::HandleServerToPlayerActiveItemPropertyUpdate(
    unsigned char nMinor)
{
    unsigned long oidItem = ReadOBJECTIDClient();
    unsigned char nActiveMask = ReadBYTE(8);
    unsigned char nUsesMask = ReadBYTE(8);
    unsigned char aUsesLeft[8];
    unsigned char nUsesLeft;
    CSWCItem* pItem;
    CSWItemProperty* pProperty;
    int i;

    if (MessageReadOverflow(1))
    {
        return 0;
    }
    if (nMinor == MESSAGE_ITEM_PROPERTY_UPDATE_USES)
    {
        for (i = 0; i < 8; i++)
        {
            if (((1 << i) & nUsesMask) != 0)
            {
                nUsesLeft = ReadBYTE(8);
                if (MessageReadOverflow(1))
                {
                    return 0;
                }
                aUsesLeft[i] = nUsesLeft;
            }
        }
        pItem = g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidItem);
        if (pItem != NULL)
        {
            for (i = 0; i < pItem->m_nNumActiveProperties; i++)
            {
                pProperty = pItem->GetActiveProperty(i);
                if (pProperty != NULL)
                {
                    pProperty->m_bUseable = (nActiveMask & (1 << i)) != 0;
                }
            }
            for (i = 0; i < 64; i++)
            {
                if (((1 << i) & nUsesMask) != 0)
                {
                    pItem->SetItemPropertyUsesLeft(i, aUsesLeft[i]);
                }
            }
        }
    }
    return 1;
}
// PC 0x006A6200 GOG 0x006A5FE0 Xbox 0x00075CA0
BOOL CSWCMessage::HandleServerToPlayerAreaOfEffectUpdate_Add()
{
    unsigned long oidObject = ReadOBJECTIDClient();
    unsigned long nAreaEffectId = ReadINT(32);
    unsigned long oidCreator = ReadOBJECTIDClient();
    CSWCAreaOfEffectObject* pAreaOfEffect;
    CSWCArea* pArea;
    CGameObjectArray* pGameObjectArray;
    CClientAIMaster* pAIMaster;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pAreaOfEffect = new CSWCAreaOfEffectObject;
    if (pAreaOfEffect == NULL)
    {
        return FALSE;
    }
    if (pAreaOfEffect->LoadEffect(nAreaEffectId) == 0)
    {
        return FALSE;
    }
    pArea = g_pAppManager->m_pClientExoApp->GetModule()->m_pArea;
    pAreaOfEffect->SetId(oidObject);
    pAreaOfEffect->SetArea(pArea);
    pAreaOfEffect->m_oidCreator = oidCreator;
    pAreaOfEffect->m_pScene = pArea->m_pScene;
    pGameObjectArray = g_pAppManager->m_pClientExoApp->GetGameObjectArray();
    if (pGameObjectArray->AddExternalObject(oidObject,
                                            (CGameObject*)pAreaOfEffect,
                                            1) != CGameObjectArray::SUCCESS)
    {
        return FALSE;
    }
    pAIMaster = g_pAppManager->m_pClientExoApp->GetClientAIMaster();
    pAIMaster->AddObject(pAreaOfEffect);
    return TRUE;
}
// PC 0x006A6330 GOG 0x006A6110 Xbox 0x00075D90
BOOL CSWCMessage::HandleServerToPlayerAreaOfEffectUpdate_Delete()
{
    unsigned long oidObject = ReadOBJECTIDClient();
    CSWCAreaOfEffectObject* pAreaOfEffect;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pAreaOfEffect =
        g_pAppManager->m_pClientExoApp->GetAreaOfEffectByGameObjectID(
            oidObject);
    if (pAreaOfEffect != NULL)
    {
        pAreaOfEffect->StopEffect();
    }
    return TRUE;
}
// PC 0x006A6370 GOG 0x006A6150 Xbox 0x00075DD0
BOOL CSWCMessage::HandleServerToPlayerAreaOfEffectUpdate_Update(
    unsigned long oidObject, unsigned long nUpdateMask)
{
    CClientExoApp* pClientExoApp = g_pAppManager->m_pClientExoApp;

    return pClientExoApp->GetAreaOfEffectByGameObjectID(oidObject) != NULL;
}
// PC 0x006A6390 GOG 0x006A6170 Xbox 0x00075DF0
int CSWCMessage::HandleServerToPlayerGuiContainerObjectMessage(
    unsigned char nMinor)
{
    unsigned long oidContainer = ReadOBJECTIDClient();
    int nGuiType = ReadINT(32);

    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1) != 0))
    {
        if (nMinor == MESSAGE_GUI_CONTAINER_OPEN && oidContainer != OBJECT_INVALID)
        {
            g_pAppManager->m_pClientExoApp->GetInGameGui()->ShowContainerGui(
                oidContainer, nGuiType);
        }
        return 1;
    }
    return 0;
}
// PC 0x006A6400 GOG 0x006A61E0 Xbox 0x00075E60
BOOL CSWCMessage::HandleServerToPlayerGenericObjectUpdate_Update(
    unsigned long oidObject, unsigned long nUpdateMask)
{

    CResRef cPortrait;
    Vector vPosition;
    Vector vOrientation;
    CSWCObject* pObject = NULL;
    CSWCObject* pGameObject;
    unsigned short nPortraitId;
    float fAnimationSpeed;
    unsigned short nAnimation;

    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    pGameObject = pApp->GetGameObject(oidObject);
    if (nUpdateMask & GENERIC_OBJECT_UPDATE_POSITION)
    {
        vPosition.m_fX = ReadFLOAT(1.0f, 32);
        vPosition.m_fY = ReadFLOAT(1.0f, 32);
        vPosition.m_fZ = ReadFLOAT(1.0f, 32);
    }
    if (nUpdateMask & GENERIC_OBJECT_UPDATE_ORIENTATION)
    {
        vOrientation.m_fX = ReadFLOAT(1.0f, 32);
        vOrientation.m_fY = ReadFLOAT(1.0f, 32);
        vOrientation.m_fZ = ReadFLOAT(1.0f, 32);
    }
    if (nUpdateMask & GENERIC_OBJECT_UPDATE_PORTRAIT)
    {
        nPortraitId = ReadWORD(16);
        if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
        {
            cPortrait = ReadCResRef(16);
        }
    }
    if (nUpdateMask & GENERIC_OBJECT_UPDATE_ANIMATION)
    {
        fAnimationSpeed = ReadFLOAT(1.0f, 32);
    }
    if (nUpdateMask & GENERIC_OBJECT_UPDATE_ANIMATION)
    {
        nAnimation = ReadWORD(16);
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (pGameObject != NULL && pGameObject->AsSWCObject() != NULL)
    {
        pObject = pGameObject->AsSWCObject();
        if (nUpdateMask & GENERIC_OBJECT_UPDATE_POSITION)
        {
            pObject->SetPosition(vPosition);
        }
        if (nUpdateMask & GENERIC_OBJECT_UPDATE_ORIENTATION)
        {
            pObject->SetOrientation(vOrientation);
        }
        if (nUpdateMask & GENERIC_OBJECT_UPDATE_PORTRAIT)
        {
            pObject->SetPortraitId(nPortraitId);
            if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
            {
                pObject->SetPortrait(cPortrait);
            }
        }
        if (nUpdateMask & GENERIC_OBJECT_UPDATE_ANIMATION)
        {
            pObject->m_fAnimationSpeed = fAnimationSpeed;
            if (pObject->m_nObjectType == CGameObject::OBJECT_TYPE_DOOR)
            {
                if (nAnimation == DOOR_ANIMATION_CLOSED)
                {
                    pObject->AsSWCDoor()->SetState(CSWCDoor::DOOR_STATE_CLOSED);
                }
                else if (nAnimation == DOOR_ANIMATION_OPEN1)
                {
                    pObject->AsSWCDoor()->SetState(CSWCDoor::DOOR_STATE_OPEN1);
                }
                else if (nAnimation == DOOR_ANIMATION_OPEN2)
                {
                    pObject->AsSWCDoor()->SetState(CSWCDoor::DOOR_STATE_OPEN2);
                }
            }
            pObject->SetAnimation(nAnimation, 0, 0);
        }
    }
    if (nUpdateMask & GENERIC_OBJECT_UPDATE_VISUAL_EFFECTS)
    {
        if (HandleServerToPlayerUpdateVisualEffects(pObject) == 0)
        {
            return FALSE;
        }
    }
    return TRUE;
}
// PC 0x006A6670 GOG 0x006A6450 Xbox 0x000760F0
BOOL CSWCMessage::HandleServerToPlayerCreatureUpdate_StripEquippedItems()
{
    unsigned long oidObject = ReadOBJECTIDClient();
    CSWCCreature* pCreature;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pCreature =
        g_pAppManager->m_pClientExoApp->GetCreatureByGameObjectID(oidObject);
    if (pCreature == NULL)
    {
        return FALSE;
    }
    pCreature->StripEquippedItems();
    return TRUE;
}
// PC 0x006A66B0 GOG 0x006A6490 Xbox 0x00076130
BOOL CSWCMessage::HandleServerToPlayerItemUpdate_DestroyItem()
{
    unsigned long oidItem = ReadOBJECTIDClient();
    CSWCItem* pItem;
    CGameObjectArray* pGameObjectArray;
    CGameObject* pGameObject;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pItem = g_pAppManager->m_pClientExoApp->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
    {
        return FALSE;
    }
    pGameObjectArray = g_pAppManager->m_pClientExoApp->GetGameObjectArray();
    if (pGameObjectArray->Delete(pItem->GetId(), &pGameObject) !=
        CGameObjectArray::SUCCESS)
    {
        return FALSE;
    }
#ifdef _XBOX
    CSWCItem* pDeletedItem = pGameObject->AsSWCItem();
#endif
    delete pItem;
    return TRUE;
}
// PC 0x006A6720 GOG 0x006A6500 Xbox 0x000761B0
BOOL CSWCMessage::HandleServerToPlayerVoiceChatMessage(unsigned char nMinor)
{
    unsigned long oidCreature;
    unsigned char nVoiceChat;
    CSWCCreature* pCreature;

    if (nMinor == MESSAGE_VOICE_CHAT_PLAY)
    {
        oidCreature = ReadOBJECTIDClient();
        nVoiceChat = ReadBYTE(8);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
        {
            return FALSE;
        }
        pCreature =
            g_pAppManager->m_pClientExoApp->GetCreatureByGameObjectID(
                oidCreature);
        if (pCreature != NULL)
        {
            pCreature->PlaySoundSetSound(nVoiceChat, 1);
        }
    }
    return TRUE;
}
// PC 0x006A6790 GOG 0x006A6570 Xbox 0x00076220
BOOL CSWCMessage::HandleServerToPlayerCheat_DoNasty()
{

    unsigned long oidCreature = ReadOBJECTIDClient();
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    CGameObject* pObject;
    if (g_pAppManager->GetClientExoApp()->GetGameObjectArray()
            ->GetGameObject(oidCreature, &pObject) == CGameObjectArray::SUCCESS
        && pObject->AsSWCCreature() != NULL)
    {
        CSWCCreature* pCreature = pObject->AsSWCCreature();
        if (pCreature->m_pBloodEffect != NULL)
        {
            delete pCreature->m_pBloodEffect;
        }
        pCreature->m_pBloodEffect = NewCAurObject(
            "VWP_L_Blood_nast", "blood", NULL, NULL);
        if (pCreature->m_pBloodEffect == NULL)
        {
            return FALSE;
        }
        pCreature->PlaySoundSetSound(SOUNDSET_NASTY, 1);

        Quaternion qRoot;
        Vector vRoot;
        pCreature->m_pBloodEffect->GetPartLocalPosition("root", &vRoot, &qRoot);
        Vector vAxis(1.0f, 0.0f, 0.0f);
        pCreature->m_pBloodEffect->SetPartLocalPosition("root", vRoot,
            qRoot * Quaternion(vAxis, SWCCREATURE_NASTY_ROOT_ROTATION));
        pCreature->m_pBloodEffect->GetPartPosition("root", &vRoot, &qRoot);
        vRoot.m_fZ += SWCCREATURE_NASTY_EFFECT_HEIGHT;
        vRoot += pCreature->m_vPosition;
        pCreature->m_pBloodEffect->SetPosition(vRoot);
        pCreature->m_pBloodEffect->SetOrientation(
            YawPitchRoll(Yaw(-pCreature->m_vOrientation),
                         Pitch(-pCreature->m_vOrientation), 0.0f));
        pCreature->m_pBloodEffect->AttachToScene((Scene*)pCreature->m_pArea->m_pScene);
        pCreature->m_pBloodEffect->PlayAnimation("impact", 1.0f,
                                                Gob::ANIMATION_FLAG_NO_LOOP, 0.0f);
    }
    return TRUE;
}
// PC 0x006A6AE0 GOG 0x006A68C0 Xbox 0x00076680
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_RemoveQuest()
{
    CExoString sTag;
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    sTag = ReadCExoString(32);
    pJournal->Remove(sTag);
    if (MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006A6BC0 GOG 0x006A69A0 Xbox 0x00076710
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_SetQuestPicture()
{
    CSWCJournal* pJournal = g_pAppManager->m_pClientExoApp->GetQuestJournal();
    CExoString sTag;
    int nPicture;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    sTag = ReadCExoString(32);
    nPicture = ReadINT(32);
    pJournal->SetJournalPicture(sTag, nPicture);
    if (MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006A6CB0 GOG 0x006A6A90 Xbox 0x000767B0
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_AddWorld()
{
    CExoString sName;
    CExoString sText;
    CSWCWorldJournal* pJournal =
        g_pAppManager->m_pClientExoApp->GetWorldJournal();
    unsigned long nId;
    unsigned long nTime;
    unsigned long nDay;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    nId = ReadINT(32);
    sName = ReadCExoString(32);
    sText = ReadCExoString(32);
    nTime = ReadDWORD(32);
    nDay = ReadDWORD(32);
    pJournal->AddEntry(nId, sName, sText, nTime, nDay);
    if (MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006A6E20 GOG 0x006A6C00 Xbox 0x000768B0
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_AddWorldStrref()
{
    CSWCWorldJournal* pJournal =
        g_pAppManager->m_pClientExoApp->GetWorldJournal();
    unsigned long nStrRef;
    unsigned long nTime;
    unsigned long nDay;
    unsigned long nType;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    nStrRef = ReadDWORD(32);
    nTime = ReadDWORD(32);
    nDay = ReadDWORD(32);
    nType = ReadDWORD(32);
    pJournal->AddEntryStrRef(nStrRef, nTime, nDay, nType);
    return MessageReadUnderflow(1) == 0;
}
// PC 0x006A6EA0 GOG 0x006A6C80 Xbox 0x00076930
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_DeleteWorld()
{
    CSWCWorldJournal* pJournal =
        g_pAppManager->m_pClientExoApp->GetWorldJournal();
    unsigned long nId;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    nId = ReadINT(32);
    pJournal->DeleteEntry(nId);
    return MessageReadUnderflow(1) == 0;
}
// PC 0x006A6EF0 GOG 0x006A6CD0 Xbox 0x00076980
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_DeleteWorldStrref()
{
    CSWCWorldJournal* pJournal =
        g_pAppManager->m_pClientExoApp->GetWorldJournal();
    unsigned long nStrRef;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    nStrRef = ReadDWORD(32);
    pJournal->DeleteEntryStrRef(nStrRef);
    return MessageReadUnderflow(1) == 0;
}
// PC 0x006BE840 GOG 0x006BE620 Xbox 0x0008A050
int CSWCMessage::HandleServerToPlayerModule(unsigned char nMinor)
{
    if (NWCHANDLEMESSAGE_DEBUG)
    {
        HandleServerToPlayerUpdate_CharacterSheet();
    }

    if (!MessageReadOverflow(1))
    switch (nMinor)
    {
    case CSWSMessage::MODULE_LOAD:
    {
        CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
        if (!g_bLoggedIn)
        {
            ClearReadMessage();
            return 1;
        }
        if (!pModule)
            pModule = g_pAppManager->GetClientExoApp()->CreateModule();
        pModule->UnloadModule();
#ifdef _XBOX
        {
            char nPCLevel;
            unsigned char nSuperModelSet;
            g_pAppManager->GetServerExoApp()->GetGlobalVariableTable()->GetValueNumber(
                "G_PC_LEVEL", nPCLevel);
            if (nPCLevel <= 8)
                nSuperModelSet = 1;
            else if (nPCLevel <= 17)
                nSuperModelSet = 2;
            else
                nSuperModelSet = 3;
            unsigned char nCurrentSet = g_pAppManager->GetClientExoApp()->GetSuperModelSet();
            if (g_pAppManager->GetClientExoApp()->GetSuperModelSet() != nSuperModelSet)
            {
                switch (nCurrentSet)
                {
                case 1:
                    g_pExoResMan->RemoveEncapsulatedResourceFile("SUPERMODELS:smseta");
                    break;
                case 2:
                    g_pExoResMan->RemoveEncapsulatedResourceFile("SUPERMODELS:smsetb");
                    break;
                case 3:
                    g_pExoResMan->RemoveEncapsulatedResourceFile("SUPERMODELS:smsetc");
                    break;
                }
                switch (nSuperModelSet)
                {
                case 1:
                    g_pExoResMan->AddEncapsulatedResourceFile("SUPERMODELS:smseta", 1);
                    break;
                case 2:
                    g_pExoResMan->AddEncapsulatedResourceFile("SUPERMODELS:smsetb", 1);
                    break;
                case 3:
                    g_pExoResMan->AddEncapsulatedResourceFile("SUPERMODELS:smsetc", 1);
                    break;
                }
                g_pAppManager->GetClientExoApp()->SetSuperModelSet(nSuperModelSet);
            }
        }
#endif
        if (!pModule->LoadModule())
            break;
        g_pAppManager->GetClientExoApp()->InitializeInGameGUI();
        g_pAppManager->GetClientExoApp()->GetInGameGui()->ClearMapDisplays();
        return SendPlayerToServerModule_ModuleLoaded();
    }
    case CSWSMessage::MODULE_UPDATE_TIME:
        return HandleServerToPlayerModuleUpdate_Time();
    case CSWSMessage::MODULE_START_NEW:
        return HandleServerToPlayerModule_StartStartNewModule();
    case CSWSMessage::MODULE_END_NEW:
        return HandleServerToPlayerModule_EndStartNewModule();
    case CSWSMessage::MODULE_EXPORT_REPLY:
        return HandleServerToPlayerExportReply();
    case CSWSMessage::MODULE_UNLOAD:
        g_pAppManager->GetClientExoApp()->UnloadModule();
    case CSWSMessage::MODULE_LOADING:
        return 1;
    case CSWSMessage::MODULE_SAVE_STATUS:
        return HandleServerToPlayerSaveGameStatus();
    case CSWSMessage::MODULE_END_GAME:
        return HandleServerToPlayerEndGame();
    }
    return 0;
}
// PC 0x006BE990 GOG 0x006BE770 Xbox 0x0008A360
int CSWCMessage::HandleServerToPlayerPlayerList(unsigned char nMinor)
{
    CExoLinkedListNode* pNode;
    CExoString sPlayerName;
    CExoString sCommunityName;
    CExoString sFirstName;
    CExoString sLastName;
    CResRef cPortrait;

    if (MessageReadOverflow(1))
        return 0;

    CExoLinkedList<CSWCPlayer>* pPlayerList =
        g_pAppManager->GetClientExoApp()->GetPlayerList();
    g_pAppManager->GetClientExoApp()->GetInGameGui();

    unsigned char nPlayers;
    switch (nMinor)
    {
    case PLAYER_LIST_ALL:
        while (pPlayerList->GetHeadPos() != NULL)
            delete (CSWCPlayer*)pPlayerList->RemoveHead();
        nPlayers = ReadBYTE(8);
        break;
    case PLAYER_LIST_ADD:
        nPlayers = 1;
        break;
    case PLAYER_LIST_DELETE:
        {
            unsigned long nPlayerId = ReadDWORD(32);
            if (MessageReadOverflow(1) || MessageReadUnderflow(1))
                return 0;

            pNode = pPlayerList->GetHeadPos();
            CSWCPlayer* pPlayer = pPlayerList->GetHead();
            while (pPlayer != NULL)
            {
                if (pPlayer->m_nPlayerId == nPlayerId)
                {
                    pPlayerList->Remove(pNode);
                    delete pPlayer;
                    return 1;
                }
                pPlayer = pPlayerList->GetNext(pNode);
            }
            return 0;
        }
    default:
        return 0;
    }

    if (MessageReadOverflow(1))
        return 0;

    unsigned short nIndex = 0;
    for (; nIndex < (unsigned short)nPlayers; ++nIndex)
    {
        unsigned long nPlayerId = ReadDWORD(32);
        unsigned long oidControlledObject = ReadOBJECTIDClient();
        sPlayerName = ReadCExoString(32);
        BOOL bPrimaryPC = ReadBOOL();
        unsigned long oidPrimaryPC;
        unsigned short nPortraitId;
        if (bPrimaryPC == TRUE)
        {
            oidPrimaryPC = ReadOBJECTIDClient();
            sFirstName = ReadCExoLocStringClient(CResRef(), NULL);
            sLastName = ReadCExoLocStringClient(CResRef(), NULL);
            if (!sLastName.IsEmpty())
                sFirstName = sFirstName + " " + sLastName;
            nPortraitId = ReadWORD(16);
            if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
                cPortrait = ReadCResRef(16);
        }

        BOOL bNewPlayer = FALSE;
        if (MessageReadOverflow(1))
            return 0;

        CSWCPlayer* pPlayer;
        if (g_pAppManager->GetClientExoApp()->GetPlayerByPlayerID(nPlayerId) == NULL)
        {
            bNewPlayer = TRUE;
            pPlayer = new CSWCPlayer(nPlayerId);
            if (pPlayer == NULL)
                return 0;
        }
        else
        {
            pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerByPlayerID(nPlayerId);
            if (pPlayer == NULL)
                return 0;
        }

        pPlayer->m_oidControlledObject = oidControlledObject;
        pPlayer->m_sPlayerName = sPlayerName;
        if (bPrimaryPC == TRUE)
        {
            pPlayer->m_sPrimaryPCName = sFirstName;
            pPlayer->m_oidPrimaryPC = oidPrimaryPC;
            pPlayer->SetPrimaryPCPortraitId(nPortraitId);
            if (nPortraitId >= PORTRAIT_ID_FIRST_RESERVED)
            {
                CSWCCreatureStats::CheckCustomPortrait(&cPortrait,
                    nPortraitId == PORTRAIT_ID_CUSTOM_FEMALE);
                pPlayer->SetPrimaryPCPortraitResRef(cPortrait);
            }
        }
        if (bNewPlayer == TRUE)
            pPlayerList->AddHead(pPlayer);
    }

    if (MessageReadUnderflow(1))
        return 0;
    return 1;
}
// PC 0x006BEF00 GOG 0x006BECE0 Xbox 0x0008A800
BOOL CSWCMessage::HandleServerToPlayerUpdate_PlayerInfo()
{

    unsigned long oidCreature = ReadOBJECTIDClient();
    unsigned long nUpdateMask = ReadDWORD(32);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(oidCreature);
    CSWCCreatureStats* pStats = NULL;
    if (pCreature != NULL)
    {
        pStats = pCreature->m_pStats;
    }

    if (nUpdateMask & 0x1000)
    {
        pStats->ClearFeats();
        pStats->ClearKnownSpells();
        pCreature->DeleteSpellLikeAbilityList();
        if (pCreature != NULL)
        {
            pCreature->ClearVisibilityList();
        }
        g_pAppManager->m_pClientExoApp->GetInGameGui();
    }

    if (nUpdateMask & 0x1)
    {
        short nDefense = ReadSHORT(16);
        unsigned long nGold = ReadDWORD(32);
        int nItemComponent = ReadINT(32);
        int nChemicals = ReadINT(32);
        int nEncumbranceState = ReadINT(32);
        BOOL bLevelUp = ReadBOOL();
        unsigned long nExperience = ReadDWORD(32);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (pCreature != NULL)
        {
            pCreature->GetStats()->m_nExperience = nExperience;
            pCreature->GetStats()->m_nArmorClass = nDefense;
            pCreature->m_nGold = nGold;
            pCreature->m_nItemComponent = nItemComponent;
            pCreature->m_nChemicals = nChemicals;
            pCreature->m_nEncumbranceState = nEncumbranceState;
        }
        g_pAppManager->m_pClientExoApp->GetPlayerCreatureId();
        CGuiInGame* pGui = g_pAppManager->m_pClientExoApp->GetInGameGui();
        if (pGui != NULL)
        {
            pGui->SetLevelUpMode(bLevelUp);
        }
        if (bLevelUp == TRUE)
        {
            unsigned short nSkillPoints = ReadWORD(16);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            if (pCreature != NULL)
            {
                pCreature->GetStats()->m_nSkillPoints = nSkillPoints;
            }
            for (unsigned short nSkill = 0; nSkill < g_pRules->m_nNumSkills;
                 nSkill++)
            {
                char nRank = ReadCHAR(8);
                if (MessageReadOverflow(1))
                {
                    return FALSE;
                }
                if (pCreature != NULL)
                {
                    pCreature->GetStats()->CSWCCreatureStats::SetSkillRankBase(
                        nSkill, nRank);
                }
            }
            unsigned char nStartingPackage = ReadBYTE(8);
            ReadBYTE(8);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            if (pCreature != NULL)
            {
                pCreature->GetStats()->m_nStartingPackage = nStartingPackage;
            }
        }
    }

    if (nUpdateMask & 0x2)
    {
        unsigned short nSkillFlags = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (pCreature != NULL)
        {
            SetGuiSkillRank(pCreature, nSkillFlags, 0x2,
                            CSWRules::SKILL_DEMOLITIONS);
            SetGuiSkillRank(pCreature, nSkillFlags, 0x20,
                            CSWRules::SKILL_SECURITY);
            SetGuiSkillRank(pCreature, nSkillFlags, 0x10,
                            CSWRules::SKILL_STEALTH);
        }
    }

    if (nUpdateMask & 0x8)
    {
        unsigned short nFlags = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (pCreature != NULL)
        {
            if (nFlags & 0x1)
            {
                if (pCreature->m_nDetectState == 0)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        83, pData, "");
                }
                pCreature->m_nDetectState = 1;
            }
            else
            {
                if (pCreature->m_nDetectState == 1)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        84, pData, "");
                }
                pCreature->m_nDetectState = 0;
            }

            if (nFlags & 0x4)
            {
                if (pCreature->m_nParryState == 0)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        87, pData, "");
                }
                pCreature->m_nParryState = 1;
            }
            else
            {
                if (pCreature->m_nParryState == 1)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        88, pData, "");
                }
                pCreature->m_nParryState = 0;
            }

            if (nFlags & 0x8)
            {
                if (pCreature->m_nPowerAttackState == 0)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        89, pData, "");
                }
                pCreature->m_nPowerAttackState = 1;
            }
            else
            {
                if (pCreature->m_nPowerAttackState == 1)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        90, pData, "");
                }
                pCreature->m_nPowerAttackState = 0;
            }

            if (nFlags & 0x10)
            {
                if (pCreature->m_nImprovedPowerAttackState == 0)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        91, pData, "");
                }
                pCreature->m_nImprovedPowerAttackState = 1;
            }
            else
            {
                if (pCreature->m_nImprovedPowerAttackState == 1)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        92, pData, "");
                }
                pCreature->m_nImprovedPowerAttackState = 0;
            }

            if (nFlags & 0x40)
            {
                if (pCreature->m_nRapidShotState == 0)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        166, pData, "");
                }
                pCreature->m_nRapidShotState = 1;
            }
            else
            {
                if (pCreature->m_nRapidShotState == 1)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        167, pData, "");
                }
                pCreature->m_nRapidShotState = 0;
            }

            if (nFlags & 0x20)
            {
                if (pCreature->m_nFlurryState == 0)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        168, pData, "");
                }
                pCreature->m_nFlurryState = 1;
            }
            else
            {
                if (pCreature->m_nFlurryState == 1)
                {
                    CSWCCMessageData* pData = new CSWCCMessageData();
                    pData->SetObjectID(0, pCreature->GetId());
                    g_pAppManager->GetClientExoApp()->AddFeedbackMessage(
                        169, pData, "");
                }
                pCreature->m_nFlurryState = 0;
            }

            pCreature->m_bMovementSpeedLimited = (nFlags >> 7) & 1;
            if (nFlags & 0x100)
            {
                pCreature->SetSpecialWalkAnimation(1);
            }
            else
            {
                pCreature->SetSpecialWalkAnimation(0);
            }
            pCreature->m_bDisguised = (nFlags >> 10) & 1;
            pCreature->m_bCommandable = (nFlags >> 11) & 1;
            pCreature->m_bExcited = (nFlags >> 12) & 1;
            g_pAppManager->m_pClientExoApp->GetInGameGui();
            g_pAppManager->m_pClientExoApp->GetInGameGui();
        }
    }

    if (nUpdateMask & 0x80)
    {
        unsigned char nCount = ReadBYTE(8);
        for (unsigned char i = 0; i < nCount; i++)
        {
            ReadBYTE(8);
            ReadWORD(16);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
        }
        if (g_pAppManager->m_pClientExoApp->GetInGameGui() != NULL)
        {
            g_pAppManager->m_pClientExoApp->GetPlayerCreatureId();
        }
    }

    if (nUpdateMask & 0x10)
    {
        for (unsigned char nClass = 0; nClass < 2; nClass++)
        {
            unsigned short nRemoved = ReadWORD(16);
            for (; nRemoved != 0; nRemoved--)
            {
                unsigned long nSpell = ReadDWORD(32);
                if (pCreature != NULL)
                {
                    pStats->RemoveKnownSpell(nClass, nSpell);
                }
            }
            unsigned short nAdded = ReadWORD(16);
            for (; nAdded != 0; nAdded--)
            {
                unsigned long nSpell = ReadDWORD(32);
                if (pCreature != NULL)
                {
                    pStats->AddKnownSpell(nClass, nSpell);
                }
            }
        }
        if (g_pAppManager->m_pClientExoApp->GetInGameGui() != NULL)
        {
            g_pAppManager->m_pClientExoApp->GetPlayerCreatureId();
        }
    }

    if (nUpdateMask & 0x20)
    {
        for (unsigned char nClass = 0; nClass < 2; nClass++)
        {
            unsigned short nLevels = ReadWORD(16);
            for (; nLevels != 0; nLevels--)
            {
                ReadBYTE(8);
                ReadBYTE(8);
                if (MessageReadOverflow(1))
                {
                    return FALSE;
                }
            }
            unsigned short nMemorized = ReadWORD(16);
            for (; nMemorized != 0; nMemorized--)
            {
                ReadDWORD(32);
                ReadBYTE(8);
                ReadBYTE(8);
                ReadBOOL();
                ReadBOOL();
                ReadBYTE(8);
                if (MessageReadOverflow(1))
                {
                    return FALSE;
                }
            }
        }
    }

    if (nUpdateMask & 0x40)
    {
        unsigned char nCount = ReadBYTE(8);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        for (unsigned char i = 0; i < nCount; i++)
        {
            ReadBYTE(8);
            unsigned short nMask = ReadWORD(16);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            for (unsigned char j = 0; j < 1; j++)
            {
                if (nMask & (1 << j))
                {
                    ReadBYTE(8);
                    if (MessageReadOverflow(1))
                    {
                        return FALSE;
                    }
                }
            }
        }
    }

    if (nUpdateMask & 0x4)
    {
        unsigned short nFeats = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        for (int i = 0; i < nFeats; i++)
        {
            unsigned char nType = ReadCHAR(8);
            unsigned short nFeat = ReadWORD(16);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            if (nType == 'B')
            {
                if (pCreature != NULL)
                {
                    pStats->m_lstBonusFeats.AddUnique(nFeat);
                }
            }
            else if (nType == 'X')
            {
                if (pCreature != NULL)
                {
                    pStats->m_lstBonusFeats.Remove(nFeat);
                }
            }
            else if (nType == 'A')
            {
                if (pCreature != NULL)
                {
                    pStats->m_lstFeats.AddUnique(nFeat);
                }
            }
            else
            {
                if (pCreature != NULL)
                {
                    pStats->m_lstFeats.Remove(nFeat);
                }
            }
        }
        nFeats = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        for (int j = 0; j < nFeats; j++)
        {
            unsigned short nFeat = ReadWORD(16);
            unsigned char nUses = ReadBYTE(8);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            if (pCreature != NULL)
            {
                pStats->SetFeatRemainingUses(nFeat, nUses);
            }
        }
    }

    if (nUpdateMask & 0x100)
    {
        unsigned char nEffects = ReadBYTE(8);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        for (int i = 0; i < nEffects; i++)
        {
            unsigned char nType = ReadCHAR(8);
            if (nType == 'D')
            {
                ReadWORD(16);
                ReadWORD(16);
                if (MessageReadOverflow(1))
                {
                    return FALSE;
                }
            }
            else if (nType == 'S')
            {
                ReadWORD(16);
                ReadWORD(16);
                ReadOBJECTIDClient();
                if (MessageReadOverflow(1))
                {
                    return FALSE;
                }
            }
            else if (nType == 'A')
            {

                unsigned short nAction = ReadWORD(16);
                ReadWORD(16);
                if (nAction != ACTION_MOVETOPOINT && nAction != ACTION_DROPITEM)
                {
                    ReadOBJECTIDClient();
                }
                if (nAction == ACTION_MOVETOPOINT ||
                    nAction == ACTION_CASTSPELL ||
                    nAction == ACTION_ITEMCASTSPELL ||
                    nAction == ACTION_DROPITEM || nAction == ACTION_SETTRAP)
                {
                    ReadFLOAT(1.0f, 32);
                    ReadFLOAT(1.0f, 32);
                    ReadFLOAT(1.0f, 32);
                }
                if (nAction == ACTION_CASTSPELL)
                {
                    g_pRules->m_pSpellArray->GetSpell(ReadDWORD(32));
                }
                else if (nAction == ACTION_ITEMCASTSPELL)
                {
                    g_pRules->m_pSpellArray->GetSpell(ReadDWORD(32));
                }
            }
            else if (nType == 'U')
            {
                ReadWORD(16);
                ReadWORD(16);
                ReadOBJECTIDClient();
            }
        }
    }

    if (nUpdateMask & 0x2000)
    {
        if (pCreature == NULL)
        {
            return FALSE;
        }
        CExoArrayList<CSWVisibilityNode*>* pVisibility = &pCreature->m_lstVisibilityList;
        int nCount = ReadDWORD(32);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        int i;
        for (i = 0; i < nCount; i++)
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            for (int j = pVisibility->num - 1; j >= 0; j--)
            {
                CSWVisibilityNode* pNode = (*pVisibility)[j];
                if (pNode->m_oidObject == oidObject)
                {
                    pVisibility->DelIndex(j);
                    if (pNode != NULL)
                    {
                        delete pNode;
                    }
                    break;
                }
            }
        }

        nCount = ReadDWORD(32);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        for (i = 0; i < nCount; i++)
        {
            unsigned long oidObject = ReadOBJECTIDClient();
            BOOL bSeen = ReadBOOL();
            BOOL bHeard = ReadBOOL();
            BOOL bInvisible = ReadBOOL();
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            CSWVisibilityNode* pNode;
            BOOL bFound = FALSE;
            for (int n = 0; n < pVisibility->num; n++)
            {
                pNode = (*pVisibility)[n];
                if (pNode->m_oidObject == oidObject)
                {
                    bFound = TRUE;
                    break;
                }
            }
            if (!bFound)
            {
                pNode = new CSWVisibilityNode;
                pNode->m_oidObject = oidObject;
                if (bSeen == TRUE)
                {
                    pNode->m_bSeen = 1;
                    pNode->m_bHeard = 1;
                }
                else
                {
                    pNode->m_bHeard = bHeard;
                }
                pNode->m_bInvisible = bInvisible;
                pVisibility->Add(pNode);
            }
            else
            {

                if (bSeen == TRUE)
                {
                    pNode->m_bSeen = 1;
                    pNode->m_bHeard = 1;
                }
                else
                {
                    pNode->m_bSeen = bHeard;
                    pNode->m_bHeard = bSeen;
                }
                pNode->m_bInvisible = bInvisible;
            }
            pCreature->UpdateRelativePerception(pNode);
        }
    }

    if (nUpdateMask & 0x800)
    {
        BOOL bAbilities = ReadBOOL();
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        if (bAbilities == TRUE)
        {
            unsigned char nSTRBase = ReadBYTE(8);
            unsigned char nDEXBase = ReadBYTE(8);
            unsigned char nCONBase = ReadBYTE(8);
            unsigned char nINTBase = ReadBYTE(8);
            unsigned char nWISBase = ReadBYTE(8);
            unsigned char nCHABase = ReadBYTE(8);
            unsigned char nSTR = ReadBYTE(8);
            unsigned char nDEX = ReadBYTE(8);
            unsigned char nCON = ReadBYTE(8);
            unsigned char nINT = ReadBYTE(8);
            unsigned char nWIS = ReadBYTE(8);
            unsigned char nCHA = ReadBYTE(8);
            char nWillSave = ReadCHAR(8);
            char nReflexSave = ReadCHAR(8);
            char nFortitudeSave = ReadCHAR(8);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            if (pCreature != NULL)
            {
                pCreature->GetStats()->m_aAbilities[0] = nSTRBase;
                pCreature->GetStats()->m_aAbilities[1] = nDEXBase;
                pCreature->GetStats()->m_aAbilities[2] = nCONBase;
                pCreature->GetStats()->m_aAbilities[3] = nINTBase;
                pCreature->GetStats()->m_aAbilities[4] = nWISBase;
                pCreature->GetStats()->m_aAbilities[5] = nCHABase;
                pCreature->GetStats()->m_nStrength = nSTR;
                pCreature->GetStats()->m_nDexterity = nDEX;
                pCreature->GetStats()->m_nConstitution = nCON;
                pCreature->GetStats()->m_nIntelligence = nINT;
                pCreature->GetStats()->m_nWisdom = nWIS;
                pCreature->GetStats()->m_nCharisma = nCHA;
                pCreature->GetStats()->m_nWillSave = nWillSave;
                pCreature->GetStats()->m_nReflexSave = nReflexSave;
                pCreature->GetStats()->m_nFortitudeSave = nFortitudeSave;
            }
        }
    }

    if (nUpdateMask & 0x8000)
    {
        for (int nSkill = 0; nSkill < g_pRules->m_nNumSkills; nSkill++)
        {
            pCreature->GetStats()->CSWCCreatureStats::SetSkillRankBase(
                nSkill, ReadCHAR(8));
            pCreature->GetStats()->SetSkillRank(nSkill, ReadCHAR(8));
        }
    }

    if (nUpdateMask & 0x10000)
    {
        if (ReadWORD(16) >= PORTRAIT_ID_FIRST_RESERVED)
        {
            pCreature->SetPortrait(ReadCResRef(16));
        }
    }

    if (nUpdateMask & 0x200)
    {
        pCreature->GetStats()->m_nHitPointsBase = ReadSHORT(16);
        pCreature->GetStats()->m_nCurrentHitPoints = ReadSHORT(16);
        pCreature->GetStats()->m_nHitPointBonus = ReadSHORT(16);
        pCreature->GetStats()->m_nMaxHitPoints = ReadSHORT(16);
    }

    if (nUpdateMask & 0x20000)
    {
        pCreature->GetStats()->m_nForcePointsBase = ReadSHORT(16);
        pCreature->GetStats()->m_nCurrentForcePoints = ReadSHORT(16);
        pCreature->GetStats()->m_nForcePointBonus = ReadSHORT(16);
        pCreature->GetStats()->m_nMaxForcePoints = ReadSHORT(16);
    }

    if (nUpdateMask & 0x4000)
    {
        unsigned short nCount = ReadWORD(16);
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        for (; nCount > 0; nCount--)
        {
            unsigned char nType = ReadBYTE(8);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            if (nType == 'S')
            {
                if (pCreature->m_pSpellLikeAbilityList == NULL)
                {
                    pCreature->CreateNewSpellLikeAbilityList();
                }
                unsigned short nSize = ReadWORD(16);
                if (MessageReadOverflow(1))
                {
                    return FALSE;
                }
                pCreature->m_pSpellLikeAbilityList->SetSize(nSize);
            }
            else if (nType == 'U')
            {
                unsigned short nIndex = ReadWORD(16);
                int nCasterLevel = ReadBOOL();
                unsigned char bReady = ReadBYTE(8);
                unsigned short nSpell = ReadWORD(16);
                if (MessageReadOverflow(1))
                {
                    return FALSE;
                }
                (*pCreature->m_pSpellLikeAbilityList)[nIndex].m_nCasterLevel =
                    nCasterLevel;
                (*pCreature->m_pSpellLikeAbilityList)[nIndex].m_bReady = bReady;
                (*pCreature->m_pSpellLikeAbilityList)[nIndex].m_nSpell = nSpell;
            }
        }
    }

    if (g_pAppManager->m_pClientExoApp->GetPlayerCreatureId() != oidCreature &&
        g_pAppManager->m_pClientExoApp->GetMiniGame() == NULL)
    {
        HandleServerToPlayerCreatureUpdate_ControlObject(oidCreature);
    }
    return TRUE;
}
// PC 0x006C0570 GOG 0x006C0350 Xbox 0x0008BCA0
BOOL CSWCMessage::HandleServerToPlayerUpdate_GuiElements()
{
    unsigned char nType = ReadBYTE(8);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nType)
    {
    case 'I':
        return HandleServerToPlayerUpdate_GuiInventory();
    case 'S':
        return HandleServerToPlayerUpdate_CharacterSheet();
    case 'C':
        return HandleServerToPlayerUpdate_GuiContainer();
    case 'B':
        return HandleServerToPlayerUpdate_GuiRepository(1);
    case 'A':
    case 'R':
        return HandleServerToPlayerUpdate_GuiRepository(0);
    case 'Q':
        return HandleServerToPlayerUpdate_GuiQuickbarItemUseCount();
    }
    return FALSE;
}
// PC 0x006C0620 GOG 0x006C0400 Xbox 0x0008BD50
BOOL CSWCMessage::HandleServerToPlayerUpdate_Update()
{
    unsigned char nObjectType = ReadBYTE(8);
    unsigned long oidObject = ReadOBJECTIDClient();
    unsigned long nUpdateMask = ReadDWORD(32);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_CREATURE)
    {
        return HandleServerToPlayerCreatureUpdate_Update(oidObject,
                                                         nUpdateMask);
    }
    if (HandleServerToPlayerGenericObjectUpdate_Update(oidObject,
                                                       nUpdateMask) == 0)
    {
        return FALSE;
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_ITEM)
    {
        return HandleServerToPlayerItemUpdate_Update(oidObject, nUpdateMask);
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_TRIGGER)
    {
        return HandleServerToPlayerTriggerUpdate_Update(oidObject, nUpdateMask);
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_DOOR)
    {
        return HandleServerToPlayerDoorUpdate_Update(oidObject, nUpdateMask);
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_AREAOFEFFECTOBJECT)
    {
        return HandleServerToPlayerAreaOfEffectUpdate_Update(oidObject,
                                                             nUpdateMask);
    }
    if (nObjectType == CGameObject::OBJECT_TYPE_PLACEABLE)
    {
        return HandleServerToPlayerPlaceableUpdate_Update(oidObject,
                                                          nUpdateMask);
    }
    return FALSE;
}
// PC 0x006C06F0 GOG 0x006C04D0 Xbox 0x0008BE20
BOOL CSWCMessage::HandleServerToPlayerJournalMessage(unsigned char nMinor)
{
    if (NWCHANDLEMESSAGE_DEBUG)
    {
        HandleServerToPlayerUpdate_GuiElements();
    }
    switch (nMinor)
    {
    case MESSAGE_JOURNAL_ADD_QUEST:
        return HandleServerToPlayerJournalMessage_AddQuest();
    case MESSAGE_JOURNAL_REMOVE_QUEST:
        return HandleServerToPlayerJournalMessage_RemoveQuest();
    case MESSAGE_JOURNAL_SET_QUEST_PICTURE:
        return HandleServerToPlayerJournalMessage_SetQuestPicture();
    case MESSAGE_JOURNAL_ADD_WORLD:
        return HandleServerToPlayerJournalMessage_AddWorld();
    case MESSAGE_JOURNAL_ADD_WORLD_STRREF:
        return HandleServerToPlayerJournalMessage_AddWorldStrref();
    case MESSAGE_JOURNAL_DELETE_WORLD:
        return HandleServerToPlayerJournalMessage_DeleteWorld();
    case MESSAGE_JOURNAL_DELETE_WORLD_STRREF:
        return HandleServerToPlayerJournalMessage_DeleteWorldStrref();
    case MESSAGE_JOURNAL_DELETE_WORLD_ALL:
        return HandleServerToPlayerJournalMessage_DeleteWorldAll();
    case MESSAGE_JOURNAL_FULL_UPDATE:
        return HandleServerToPlayerJournalMessage_FullQuestUpdate();
    case MESSAGE_JOURNAL_UPDATED:
        return HandleServerToPlayerJournalMessage_Updated();
    }
    return FALSE;
}
// PC 0x006A6F40 GOG 0x006A6D20 Xbox 0x000769D0
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_DeleteWorldAll()
{
    CSWCWorldJournal* pJournal =
        g_pAppManager->m_pClientExoApp->GetWorldJournal();

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    ReadBYTE(8);
    pJournal->DeleteAllEntries();
    return MessageReadUnderflow(1) == 0;
}
// PC 0x006A6F90 GOG 0x006A6D70 Xbox 0x00076A20
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_FullQuestUpdate()
{

    CSWCJournal* pJournal =
        g_pAppManager->GetClientExoApp()->GetQuestJournal();
    SJournalEntry entry;

    if (MessageReadOverflow(1))
    {
        pJournal->CallFullUpdateComplete();
        return FALSE;
    }
    if (ReadBOOL())
    {
        pJournal->DisableSort();
        BOOL bFullUpdate = ReadBOOL();
        if (bFullUpdate)
        {
            pJournal->ClearAll();
        }
        int nEntries = ReadINT(32);
        for (; nEntries > 0; --nEntries)
        {
            unsigned short nFlags = ReadWORD(16);
            entry.m_sPlotID = ReadCExoString(32);
            if (!(nFlags & CSWSPlayerJournalQuestUpdates::QUEST_REMOVED))
            {
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NAME))
                    entry.m_lsName.AddString(
                        g_pAppManager->GetClientExoApp()->GetClientLanguage(),
                        ReadCExoLocStringClient(CResRef(), NULL), 0);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_TEXT))
                    entry.m_lsText.AddString(
                        g_pAppManager->GetClientExoApp()->GetClientLanguage(),
                        ReadCExoLocStringClient(CResRef(), NULL), 0);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_DATE))
                    entry.m_nDate = ReadDWORD(32);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_TIME))
                    entry.m_nTime = ReadDWORD(32);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_STATE))
                    entry.m_nState = ReadINT(32);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_PRIORITY))
                    entry.m_nPriority = ReadDWORD(32);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_PICTURE))
                    entry.m_nPicture = ReadWORD(16);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_COMPLETED))
                    entry.m_bCompleted = ReadBOOL();
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_PLOTINDEX))
                    entry.m_nPlotIndex = ReadINT(32);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_PLANETID))
                    entry.m_nPlanetID = ReadINT(32);
                if (bFullUpdate || (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_NEW) ||
                    (nFlags & CSWSPlayerJournalQuestUpdates::QUEST_XP))
                    entry.m_nXP = ReadINT(32);
                if (!(nFlags & CSWSPlayerJournalQuestUpdates::QUEST_QUIET))
                    entry.m_bNew = 1;
                else
                    entry.m_bNew = 0;
                pJournal->Add(entry, nFlags);
            }
            else
            {
                pJournal->Remove(entry.m_sPlotID);
            }
        }
        pJournal->EnableSort();
        pJournal->CallFullUpdateComplete();
    }
    else
    {
        pJournal->CallFullUpdateComplete();
    }
    if (MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006A72F0 GOG 0x006A70D0 Xbox 0x00076D80
BOOL CSWCMessage::HandleServerToPlayerJournalMessage_Updated()
{
    CSWCWorldJournal* pJournal =
        g_pAppManager->m_pClientExoApp->GetWorldJournal();
    CExoString sText;
    BOOL bFromServer;
    BOOL bActive;
    CClientExoApp* pClientExoApp;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    sText = ReadCExoLocStringClient(CResRef(), NULL);
    bFromServer = ReadBOOL();
    bActive = ReadBOOL();
    pClientExoApp = g_pAppManager->m_pClientExoApp;
    pClientExoApp->JournalUpdated(bFromServer, bActive, sText);
    if (MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006A73F0 GOG 0x006A71D0 Xbox 0x00076E30
BOOL CSWCMessage::HandleServerToPlayerLevelUpMessage(unsigned char nMinor)
{
    CGuiInGame* pInGameGui;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case 1:
        pInGameGui = g_pAppManager->m_pClientExoApp->GetInGameGui();
        if (pInGameGui != NULL)
        {
            pInGameGui->SetLevelUpMode(0);
        }
        break;
    }
    return !MessageReadOverflow(1) && MessageReadUnderflow(1) == 0;
}
// PC 0x006A7450 GOG 0x006A7230 Xbox 0x00076E90
BOOL CSWCMessage::HandleServerToPlayerModule_StartStartNewModule()
{
    g_pAppManager->m_pClientExoApp->SetInStartNewModule(1);
    return TRUE;
}
// PC 0x006A7470 GOG 0x006A7250 Xbox 0x00076EB0
BOOL CSWCMessage::HandleServerToPlayerModule_EndStartNewModule()
{
    int bSuccess = ReadBOOL();

    g_pAppManager->m_pClientExoApp->SetInStartNewModule(0);
    if (!(MessageReadOverflow(1) || MessageReadUnderflow(1) != 0))
    {
        if (bSuccess == TRUE)
        {
            SendPlayerToServerLogin_LoginIFOCharacter();
        }
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A74C0 GOG 0x006A72A0 Xbox 0x00076F00
BOOL CSWCMessage::HandleServerToPlayerModuleUpdate_Time()
{
    unsigned char nFlags = ReadBYTE(8);
    unsigned char bTimeOfDay = nFlags & 1;
    unsigned char nTimeOfDayState;
    unsigned long nTimeOfDayTime;
    unsigned char bHour;
    int nHour;
    unsigned char bDay;
    int nDay;
    unsigned char bMonth;
    int nMonth;
    unsigned char bYear;
    int nYear;
    CSWCModule* pModule;

    if (bTimeOfDay != 0)
    {
        nTimeOfDayState = ReadBYTE(8);
        if (nTimeOfDayState == 3 || nTimeOfDayState == 4)
        {
            nTimeOfDayTime = ReadDWORD(32);
        }
        else
        {
            nTimeOfDayTime = 0;
        }
    }
    bHour = nFlags & 2;
    if (bHour != 0)
    {
        nHour = ReadBYTE(8);
    }
    bDay = nFlags & 4;
    if (bDay != FALSE)
    {
        nDay = ReadBYTE(8);
    }
    bMonth = nFlags & 8;
    if (bMonth != 0)
    {
        nMonth = ReadBYTE(8);
    }
    bYear = nFlags & 0x10;
    if (bYear != 0)
    {
        nYear = ReadDWORD(32);
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    pModule = g_pAppManager->m_pClientExoApp->GetModule();
    if (pModule != NULL)
    {
        if (bTimeOfDay != 0)
        {
            pModule->SetTimeOfDayState(nTimeOfDayState, nTimeOfDayTime);
        }
        if (bHour != 0)
        {
            pModule->m_nTimeHour = nHour;
        }
        if (bDay != FALSE)
        {
            pModule->m_nTimeDay = nDay;
        }
        if (bMonth != 0)
        {
            pModule->m_nTimeMonth = nMonth;
        }
        if (bYear != 0)
        {
            pModule->m_nTimeYear = nYear;
        }
    }
    return TRUE;
}
// PC 0x006A7600 GOG 0x006A73E0 Xbox 0x00077040
BOOL CSWCMessage::HandleServerToPlayerSaveGameStatus()
{

    STR_RES strRes;
    CExoString sMessage;

    ReadBYTE(8);
    if (!MessageReadOverflow(1) && MessageReadUnderflow(1) == 0)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x006A76E0 GOG 0x006A74C0 Xbox 0x000770E0
BOOL CSWCMessage::HandleServerToPlayerEndGame()
{
    CExoString sMessage = ReadCExoString(32);

    return TRUE;
}
// PC 0x006A7710 GOG 0x006A74F0 Xbox 0x00077100
BOOL CSWCMessage::HandleServerToPlayerGuiQuickbar_SetButton(unsigned char nButton,
                                                         BOOL bClear)
{
    unsigned char nFirstButton;
    unsigned char nEndButton;
    unsigned char nCurrentButton;

    if (bClear)
    {
        nFirstButton = 0;
        nEndButton = QUICKBAR_BUTTON_COUNT;
    }
    else
    {
        nFirstButton = nButton;
        nEndButton = nButton + 1;
    }

    for (nCurrentButton = nFirstButton; nCurrentButton < nEndButton;
         ++nCurrentButton)
    {
        unsigned char nAction = ReadBYTE(8);
        switch (nAction)
        {
        case QUICKBAR_ACTION_COMPOSITE:
            ReadBYTE(8);
            ReadDWORD(32);
            ReadBYTE(8);
            ReadBYTE(8);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        case QUICKBAR_ACTION_DWORD_BYTE:
            ReadDWORD(32);
            ReadBYTE(8);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        case QUICKBAR_ACTION_STRINGS:
            {
                CExoString sCommand;
                CExoString sLabel;
                sCommand = ReadCExoString(32);
                sLabel = ReadCExoString(32);
                if (MessageReadOverflow(1))
                    return FALSE;
            }
            break;
        case QUICKBAR_ACTION_INTEGER_3:
            ReadINT(32);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        case QUICKBAR_ACTION_INTEGER_4:
            ReadINT(32);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        case QUICKBAR_ACTION_INTEGER_8:
            ReadINT(32);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        case QUICKBAR_ACTION_INTEGER_10:
            ReadINT(32);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        case QUICKBAR_ACTION_INTEGER_37:
            ReadINT(32);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        case QUICKBAR_ACTION_INTEGER_42:
            ReadINT(32);
            if (MessageReadOverflow(1))
                return FALSE;
            break;
        }
    }
    return TRUE;
}
// PC 0x006A7910 GOG 0x006A76F0 Xbox 0x000772A0
BOOL CSWCMessage::HandleServerToPlayerMapPinEnabled()
{
    unsigned long oidPin;
    BOOL bEnabled;
    CSWCArea* pArea;
    CSWCMapPin* pMapPin;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    oidPin = ReadOBJECTIDClient();
    bEnabled = ReadBOOL();
    pArea = g_pAppManager->m_pClientExoApp->GetModule()->m_pArea;
    pMapPin = pArea->GetMapPin(oidPin, 0);
    if (pMapPin != NULL)
    {
        pMapPin->m_bEnabled = bEnabled;
    }
    return MessageReadUnderflow(1) == 0;
}
// PC 0x006A7970 GOG 0x006A7750 Xbox 0x00077300
BOOL CSWCMessage::HandleServerToPlayerMapPinReferenceNumber()
{

    Vector vPosition;
    CExoString sText;

    if (MessageReadOverflow(1))
        return FALSE;

    vPosition.m_fX = ReadFLOAT(1.0f, 32);
    vPosition.m_fY = ReadFLOAT(1.0f, 32);
    vPosition.m_fZ = ReadFLOAT(1.0f, 32);
    sText = ReadCExoString(32);
    unsigned long nReference = ReadDWORD(32);
    if (MessageReadUnderflow(1))
        return FALSE;

    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    CSWCArea* pArea = pModule->m_pArea;
    CSWCMapPin* pMapPin = new CSWCMapPin;
    pMapPin->SetPosition(vPosition);
    pMapPin->m_sText = sText;
    pMapPin->m_nReference = nReference;
    pMapPin->m_nType = CSWCMapPin::PIN_TYPE_REFERENCE_NUMBER;
    pMapPin->m_bEnabled = 1;
    pArea->AddMapPin(pMapPin);
    return TRUE;
}
// PC 0x006A7B30 GOG 0x006A7910 Xbox 0x00077450
BOOL CSWCMessage::HandleServerToPlayerDebugInfo_Item(unsigned long oidItem)
{

    STR_RES strRes;
    CExoString sBaseType;
    CExoString sMessage;
    CExoString sTag;

    sTag = ReadCExoString(32);
    int nPassiveProperties = ReadINT(32);
    unsigned short* pnPassiveProperties = NULL;
    if (nPassiveProperties > 0)
    {
        pnPassiveProperties = new unsigned short[nPassiveProperties];
        if (pnPassiveProperties == NULL)
            return FALSE;
    }
    for (int i = 0; i < nPassiveProperties; ++i)
        pnPassiveProperties[i] = ReadWORD(16);

    if (MessageReadOverflow(1))
        return FALSE;

    C2DA* pItemProps = new C2DA("ITEMPROPS", 0);
    if (pItemProps == NULL)
        return FALSE;
    if (!pItemProps->Load2DArray())
        return FALSE;
    CSWCItem* pItem =
        g_pAppManager->GetClientExoApp()->GetItemByGameObjectID(oidItem);
    if (pItem == NULL)
        return FALSE;
    CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pGui == NULL)
        return FALSE;

    pGui->AppendToMsgBuffer("******************", CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    sBaseType = g_pRules->m_pBaseItemArray
        ->GetBaseItem(pItem->GetBaseItemType())->GetNameText();
    sMessage = "Name: ";
    sMessage = sMessage + pItem->GetName(0);
    sMessage = sMessage + "    Tag: ";
    sMessage = sMessage + sTag;
    sMessage = sMessage + "    BaseType: ";
    sMessage = sMessage + sBaseType;
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);

    EXOLOG("Name: %s\n", pItem->GetName(0).CStr());
    EXOLOG("Tag: %s\n", sTag.CStr());
    EXOLOG("BaseType: %s\n", sBaseType.CStr());

    sMessage = "Weight: ";
    sMessage = sMessage + CExoString(0);
    sMessage = sMessage + "    AC: ";
    sMessage = sMessage + CExoString(pItem->GetArmorClass());
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("Weight: %s\n", CExoString(0).CStr());
    EXOLOG("AC: %s\n", CExoString(pItem->GetArmorClass()).CStr());

    sMessage = "ActiveProperties: ";
    sMessage = sMessage + CExoString(pItem->GetNumActiveProperties());
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("ActiveProperties: %s\n", CExoString(pItem->GetNumActiveProperties()).CStr());
    int nStringRef;
    for (int nProperty = 0; nProperty < pItem->GetNumActiveProperties(); ++nProperty)
    {
        CSWItemProperty* pProperty = pItem->GetActiveProperty(nProperty);
        if (pProperty != NULL)
        {
            {
                CExoString sColumn = "STRINGREF";
                unsigned short nPropertyType = pProperty->m_nPropertyName;
                pItemProps->GetINTEntry(nPropertyType, sColumn, &nStringRef);
            }
            g_pTlkTable->Fetch(nStringRef, strRes, CTlkTable::GENDER_MALE);
            sMessage = "    ";
            sMessage = sMessage + strRes.m_sString;
            pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
            EXOLOG("%s\n", strRes.m_sString.CStr());
        }
    }

    sMessage = "PassiveProperties: ";
    sMessage = sMessage + CExoString(nPassiveProperties);
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("PassiveProperties: %s\n", CExoString(nPassiveProperties).CStr());
    for (int nPassive = 0; nPassive < nPassiveProperties; ++nPassive)
    {
        pItemProps->GetINTEntry(pnPassiveProperties[nPassive], "STRINGREF", &nStringRef);
        g_pTlkTable->Fetch(nStringRef, strRes, CTlkTable::GENDER_MALE);
        sMessage = "    ";
        sMessage = sMessage + strRes.m_sString;
        pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
        EXOLOG("%s\n", strRes.m_sString.CStr());
    }
    pGui->AppendToMsgBuffer("******************", CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    pItemProps->Unload2DArray();
    delete pItemProps;
    if (pnPassiveProperties != NULL)
        delete[] pnPassiveProperties;
    return TRUE;
}
// PC 0x006A8460 GOG 0x006A8240 Xbox 0x00077B90
BOOL CSWCMessage::HandleServerToPlayerDebugInfo_Placeable(unsigned long oidObject)
{
    CResRef cTemplate;
    CExoString sMessage;
    CExoString sLABEL;
    CExoString sName;
    CExoString sTag;
    CExoString sDebug;
    CExoString sFaction;

    sName = ReadCExoLocStringClient(CResRef(), NULL);
    sTag = ReadCExoString(32);
    unsigned char nHardness = ReadBYTE(8);
    short nHitPoints = ReadSHORT(16);
    unsigned char nFortitudeSave = ReadBYTE(8);
    unsigned char nReflexSave = ReadBYTE(8);
    unsigned char nWillSave = ReadBYTE(8);
    cTemplate = ReadCResRef(16);
    sFaction = ReadCExoString(32);

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    CSWCPlaceable* pPlaceable = g_pAppManager->GetClientExoApp()
        ->GetPlaceableByGameObjectID(oidObject);
    if (pPlaceable == NULL)
    {
        return FALSE;
    }
    CGuiInGame* pGui = g_pAppManager->GetClientExoApp()->GetInGameGui();
    if (pGui == NULL)
    {
        return FALSE;
    }

    pGui->AppendToMsgBuffer("******************",
                           CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    {
        CExoString sColumn = "LABEL";
        int nAppearance = pPlaceable->m_nAppearance;
        g_pRules->Get2DArrays()->m_pPlaceables->GetCExoStringEntry(
            nAppearance, sColumn, &sLABEL);
    }
    sMessage = "Name: ";
    sMessage = sMessage + sName;
    sMessage = sMessage + "    Tag: ";
    sMessage = sMessage + sTag;
    sMessage = sMessage + "    Appearance: ";
    sMessage = sMessage + sLABEL;
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("Name: %s\n", sName.CStr());
    EXOLOG("Tag: %s\n", sTag.CStr());
    EXOLOG("Appearance: %s\n", sLABEL.CStr());

    sMessage = "Hardness: ";
    sMessage = sMessage + CExoString(nHardness);
    sMessage = sMessage + "    HP: ";
    sMessage = sMessage + CExoString(nHitPoints);
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("Hardness: %s\n", CExoString(nHardness).CStr());
    EXOLOG("HP: %s\n", CExoString(nHitPoints).CStr());

    sMessage = "FortitudeSave: ";
    sMessage = sMessage + CExoString(nFortitudeSave);
    sMessage = sMessage + "    ReflexSave: ";
    sMessage = sMessage + CExoString(nReflexSave);
    sMessage = sMessage + "    WillSave: ";
    sMessage = sMessage + CExoString(nWillSave);
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("FortitudeSave: %s\n", CExoString(nFortitudeSave).CStr());
    EXOLOG("ReflexSave: %s\n", CExoString(nReflexSave).CStr());
    EXOLOG("WillSave: %s\n", CExoString(nWillSave).CStr());

    cTemplate.CopyToString(sLABEL);
    sMessage = "TemplateResRef: ";
    sMessage = sMessage + sLABEL;
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("TemplateResRef: %s\n", sLABEL.CStr());

    sMessage = "Faction: ";
    sMessage = sMessage + sFaction;
    pGui->AppendToMsgBuffer(sMessage, CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    EXOLOG("Faction: %s\n", sFaction.CStr());
    pGui->AppendToMsgBuffer("******************",
                           CGuiInGame::MESSAGE_MASK_DEBUG_INFO, 0);
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::HandleServerToPlayerDebugInfo_Area(unsigned long oidArea)
{
    return TRUE;
}
// PC 0x006A8E40 GOG 0x006A8C20 Xbox 0x00078290
int CSWCMessage::HandleServerToPlayerPopUpGUIPanel(unsigned char nMinor)
{
    switch (nMinor)
    {
    case POP_UP_GUI_CUSTOM:
        ReadCExoString(32);
        return 1;
    case MESSAGE_POP_UP_GUI_DESTROY_DEATH_GUI:
        g_pAppManager->m_pClientExoApp->GetInGameGui()
            ->DestroyDeathMenuGUI();
        return 1;
    case POP_UP_GUI_PLAYER_DEATH:
    {
        CExoString sText;

        if (!MessageReadOverflow(1))
        {
            ReadBOOL();
            ReadBOOL();
            ReadINT(32);
            sText = ReadCExoString(32);
            if (!MessageReadOverflow(1) && MessageReadUnderflow(1) == 0)
            {
                return 1;
            }
        }
        return 0;
    }
    }
    return 1;
}
// PC 0x006A8F90 GOG 0x006A8D70 Xbox 0x00078380
BOOL CSWCMessage::HandleServerToPlayerAmbientMusicPlay()
{
    int bPlay;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    bPlay = ReadBOOL();
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    g_pAppManager->m_pClientExoApp->GetModule()
        ->m_pArea->m_pAmbientSound->PlayMusic(bPlay);
    return TRUE;
}
// PC 0x006A8FF0 GOG 0x006A8DD0 Xbox 0x000783E0
BOOL CSWCMessage::HandleServerToPlayerAmbientMusicSetDelay()
{
    int nDelay;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    nDelay = ReadINT(32);
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    g_pAppManager->m_pClientExoApp->GetModule()
        ->m_pArea->m_pAmbientSound->SetMusicDelay(nDelay);
    return TRUE;
}
// PC 0x006A9060 GOG 0x006A8E40 Xbox 0x00078450
BOOL CSWCMessage::HandleServerToPlayerAmbientMusicChangeTrack()
{
    int bDay;
    int nTrack;
    BOOL bStreamingMusicForMovie;
    CSWCModule* pModule;
    CSWCArea* pArea;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    bDay = ReadBOOL();
    nTrack = ReadINT(32);
    bStreamingMusicForMovie = ReadBOOL();
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    pModule = g_pAppManager->GetClientExoApp()->GetModule();
    pArea = pModule->m_pArea;
    if (bDay)
    {
        pArea->m_pAmbientSound->SetMusicDayTrack(nTrack, 0);
    }
    else
    {
        pArea->m_pAmbientSound->SetMusicNightTrack(nTrack,
                                                   bStreamingMusicForMovie);
    }
    return TRUE;
}
// PC 0x006A90F0 GOG 0x006A8ED0 Xbox 0x000784E0
BOOL CSWCMessage::HandleServerToPlayerAmbientBattleMusicPlay()
{
    int bPlay;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    bPlay = ReadBOOL();
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    g_pAppManager->m_pClientExoApp->GetModule()
        ->m_pArea->m_pAmbientSound->PlayBattleMusic(bPlay);
    return TRUE;
}
// PC 0x006A9150 GOG 0x006A8F30 Xbox 0x00078540
BOOL CSWCMessage::HandleServerToPlayerAmbientBattleMusicChange()
{
    int nTrack;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    nTrack = ReadINT(32);
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    g_pAppManager->m_pClientExoApp->GetModule()
        ->m_pArea->m_pAmbientSound->SetBattleMusicTrack(nTrack);
    return TRUE;
}
// PC 0x006A91C0 GOG 0x006A8FA0 Xbox 0x000785B0
BOOL CSWCMessage::HandleServerToPlayerAmbientSoundLoopPlay()
{
    int bPlay;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    bPlay = ReadBOOL();
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    g_pAppManager->m_pClientExoApp->GetModule()
        ->m_pArea->m_pAmbientSound->PlayAmbientSound(bPlay);
    return TRUE;
}
// PC 0x006A9220 GOG 0x006A9000 Xbox 0x00078610
BOOL CSWCMessage::HandleServerToPlayerAmbientSoundLoopChange()
{
    int bDay;
    int nTrack;
    CSWCModule* pModule;
    CSWCArea* pArea;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    bDay = ReadBOOL();
    nTrack = ReadINT(32);
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    pModule = g_pAppManager->GetClientExoApp()->GetModule();
    pArea = pModule->m_pArea;
    if (bDay)
    {
        pArea->m_pAmbientSound->SetAmbientDayTrack(nTrack);
    }
    else
    {
        pArea->m_pAmbientSound->SetAmbientNightTrack(nTrack);
    }
    return TRUE;
}
// PC 0x006A92A0 GOG 0x006A9080 Xbox 0x00078690
BOOL CSWCMessage::HandleServerToPlayerAmbientSoundVolume()
{

    int bDay;
    int nVolume;
    CSWCArea* pArea;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    bDay = ReadBOOL();
    nVolume = ReadINT(32);
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    pArea = g_pAppManager->GetClientExoApp()->GetModule()->m_pArea;
    if (bDay)
    {
        pArea->m_pAmbientSound->SetAmbientDayVolume(nVolume);
    }
    else
    {
        pArea->m_pAmbientSound->SetAmbientNightVolume(nVolume);
    }
    return TRUE;
}
// PC 0x006A9320 GOG 0x006A9100 Xbox 0x00078710
BOOL CSWCMessage::HandleServerToPlayerCharacterDownload(unsigned char nMinor)
{

    CExoString sCharacterFile;
    CExoString sFirstName;
    CExoString sLastName;
    unsigned long nDataSize;
    unsigned char* pCharacterData;
    int nCharacterFileId;
    CClientExoApp* pClientExoApp;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case CHARACTER_DOWNLOAD_REPLY:
        sFirstName = ReadCExoLocStringClient(CResRef(), NULL);
        sLastName = ReadCExoLocStringClient(CResRef(), NULL);
        nDataSize = ReadDWORD(32);
        pCharacterData = (unsigned char*)ReadVOIDPtr(nDataSize);
        g_pAppManager->m_pClientExoApp->SetCharacterFile(
            nDataSize, pCharacterData, 0);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        break;
    case CHARACTER_DOWNLOAD_FILE:
        sCharacterFile = ReadCExoString(32);
        nCharacterFileId = ReadBOOL();
        g_pAppManager->GetClientExoApp()->SetCharacterFile(
            sCharacterFile.GetLength(), (unsigned char*)sCharacterFile.CStr(),
            nCharacterFileId);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCMessage::HandleServerToPlayerCheat_PonyRide()
{
    ReadOBJECTIDClient();
    ReadBOOL();
    return !MessageReadOverflow(1);
}

// Dead code: not in the PC executable
BOOL CSWCMessage::HandleServerToPlayerCheat_DebugMode()
{
    int bDebugMode = ReadBOOL();
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    g_pAppManager->GetClientExoApp()->SetDebugMode(bDebugMode);
    return TRUE;
}
// PC 0x006A9530 GOG 0x006A9310 Xbox 0x000788B0
BOOL CSWCMessage::HandleServerToPlayerSaveLoad(unsigned char nMinor)
{
    int bSuccess = TRUE;
    unsigned char nMode;
    unsigned long nFlag;

    switch (nMinor)
    {
    case MESSAGE_SAVE_LOAD_STATUS:
        nMode = ReadBYTE(8);
        nFlag = ReadDWORD(4);
        if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
        {
            return FALSE;
        }
        if (nFlag != 0 && nMode != 2)
        {
            g_pAppManager->m_pClientExoApp->m_pcExoAppInternal
                ->ShutDownLoadGameLoadBar();
        }
        break;
    }
    return bSuccess;
}
// PC 0x006A95A0 GOG 0x006A9380 Xbox 0x00078920
BOOL CSWCMessage::HandlePlayerToServerShutDownServer(unsigned char nMinor)
{

    STR_RES strRes;

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    ReadDWORD(32);
    if (MessageReadOverflow(1) || MessageReadUnderflow(1) != 0)
    {
        return FALSE;
    }
    return TRUE;
}
// PC 0x006A9660 GOG 0x006A9440 Xbox 0x000789B0
BOOL CSWCMessage::HandleServerToPlayerGuiTimingEvent_Info()
{
    if (ReadBOOL())
    {
        ReadDWORD(32);
        ReadBYTE(8);
    }
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    if (g_pAppManager->m_pClientExoApp->GetClientOptions()->m_bPlayMovies)
    {
        CGuiInGame* pGui =
            g_pAppManager->m_pClientExoApp->GetInGameGui();
        if (pGui == NULL || pGui->m_bItemCreateMenuAvailable == FALSE)
        {
            return FALSE;
        }
    }
    return TRUE;
}

// Dead code: not in the PC executable
int CSWCMessage::HandleServerToPlayerPlayModuleCharacterList(unsigned char nMinor)
{
    return 1;
}
// PC 0x006A96D0 GOG 0x006A94B0 Xbox 0x00078A20
BOOL CSWCMessage::HandleServerToPlayerGUICharacterSheet(unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case MESSAGE_GUI_CHARACTER_SHEET_NOT_PERMITTED:
        ReadOBJECTIDClient();
        if (MessageReadOverflow(1))
        {
            return FALSE;
        }
        g_pAppManager->m_pClientExoApp->GetInGameGui();
        break;
    }
    return !MessageReadOverflow(1) && MessageReadUnderflow(1) == 0;
}
// PC 0x006A9740 GOG 0x006A9520 Xbox 0x00078A90
BOOL CSWCMessage::HandleServerToPlayerItemScript_Add()
{
    unsigned long oidItem = ReadOBJECTIDClient();
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    unsigned long nBaseItem;
    unsigned char nModelVariation;
    unsigned char nBodyVariation;
    unsigned char nTextureVariation;
    HandleServerToPlayerItemAppearance(&nBaseItem, &nModelVariation,
                                      &nBodyVariation, &nTextureVariation);
    CSWCArea* pArea = g_pAppManager->m_pClientExoApp->GetModule()->m_pArea;
    CGameObjectArray* pObjectArray =
        g_pAppManager->m_pClientExoApp->GetGameObjectArray();
    CGameObject* pObject;
    CSWCItem* pItem;
    if (pObjectArray->GetGameObject(oidItem, &pObject) != CGameObjectArray::SUCCESS)
    {
        pItem = CreateItem(nBaseItem, nModelVariation, 'M');
        if (pItem == NULL)
        {
            return FALSE;
        }
        pItem->SetId(oidItem);
        pItem->SetArea(pArea);
        if (pObjectArray->AddExternalObject(oidItem, (CGameObject*)(CSWCObject*)pItem, 1) !=
            CGameObjectArray::SUCCESS)
        {
            return FALSE;
        }
    }
    else
    {
        pItem = pObject->AsSWCItem();
    }

    pItem->m_bInRepository = FALSE;
    pItem->SetObjectVisibilityOnSetArea(pArea);
    pItem->AttachToScene(pArea->m_pScene);
    CClientAIMaster* pAIMaster = g_pAppManager->m_pClientExoApp->GetClientAIMaster();
    pAIMaster->AddObject(pItem);
    HandleServerToPlayerActiveItemProperties(oidItem);
    if (!pItem->LoadModel(pItem->m_cModelResRef,
                          CSWCAnimBase::MODEL_SLOT_MAIN, 0))
    {
        return FALSE;
    }
    int nBaseItemType = pItem->m_nBaseItem;
    if (g_pRules->m_pBaseItemArray->GetBaseItem(nBaseItemType)->m_nPartEnvMap)
    {
        pItem->SetEnvMap(CSWCAnimBase::MODEL_SLOT_MAIN, 1, "default");
    }
    return TRUE;
}

// PC 0x006C0790 GOG 0x006C0570 Xbox 0x0008BEC0
BOOL CSWCMessage::HandleServerToPlayerDebugInfo(unsigned char nMinor)
{
    if (NWCHANDLEMESSAGE_DEBUG)
    {
        HandleServerToPlayerJournalMessage(nMinor);
    }
    unsigned long oidObject = ReadOBJECTIDClient();

    if (MessageReadOverflow(1))
    {
        return FALSE;
    }

    CSWCObject* pObject =
        g_pAppManager->GetClientExoApp()->GetGameObject(oidObject);
    if (pObject != NULL)
    {
        switch (pObject->m_nObjectType)
        {
        case SW_OBJECT_TYPE_CREATURE:
            return HandleServerToPlayerDebugInfo_Creature(oidObject);
        case SW_OBJECT_TYPE_ITEM:
            return HandleServerToPlayerDebugInfo_Item(oidObject);
        case SW_OBJECT_TYPE_PLACEABLE:
            return HandleServerToPlayerDebugInfo_Placeable(oidObject);
        }
    }
    else if (g_pAppManager->GetClientExoApp()->GetModule()->m_pArea->m_nId ==
             oidObject)
    {
        return TRUE;
    }
    return FALSE;
}
// PC 0x006C0820 GOG 0x006C0600 Xbox 0x0008BF50
BOOL CSWCMessage::HandleServerToPlayerGameObjectUpdate(unsigned char nMinor)
{
    if (MessageReadOverflow(1))
    {
        return FALSE;
    }
    switch (nMinor)
    {
    case GAME_OBJECT_UPDATE_RECORDS:
        while (MessageMoreDataToRead())
        {
            unsigned char nUpdate = ReadBYTE(8);
            if (MessageReadOverflow(1))
            {
                return FALSE;
            }
            switch (nUpdate)
            {
            case GAME_OBJECT_RECORD_ADD:
                HandleServerToPlayerUpdate_Add();
                break;
            case GAME_OBJECT_RECORD_UPDATE:
                HandleServerToPlayerUpdate_Update();
                break;
            case GAME_OBJECT_RECORD_DELETE:
                HandleServerToPlayerUpdate_Delete();
                break;
            case GAME_OBJECT_RECORD_APPEARANCE:
                HandleServerToPlayerUpdate_Appearance();
                break;
            case GAME_OBJECT_RECORD_PLAYER_INFO:
                HandleServerToPlayerUpdate_PlayerInfo();
                break;
            case GAME_OBJECT_RECORD_GUI_ELEMENTS:
                HandleServerToPlayerUpdate_GuiElements();
                break;
            case GAME_OBJECT_RECORD_WORK_REMAINING:
                HandleServerToPlayerUpdate_WorkRemaining();
                break;
            default:
                EXOXBOXASSERT(0);
                return FALSE;
            }
        }
        return TRUE;
    case GAME_OBJECT_UPDATE_CONTROL_OBJECT:
    {
        unsigned long oidObject = ReadOBJECTIDClient();
        if (MessageReadOverflow(1) || MessageReadUnderflow(1))
        {
            return FALSE;
        }
        return HandleServerToPlayerCreatureUpdate_ControlObject(oidObject);
    }
    case GAME_OBJECT_UPDATE_VISUAL_EFFECT:
        return HandleServerToPlayerCreatureUpdate_VisEffect();
    case GAME_OBJECT_UPDATE_STRIP_EQUIPPED_ITEMS:
        return HandleServerToPlayerCreatureUpdate_StripEquippedItems();
    case GAME_OBJECT_UPDATE_DESTROY_ITEM:
        return HandleServerToPlayerItemUpdate_DestroyItem();
    case GAME_OBJECT_UPDATE_ADD_ITEM_SCRIPT:
        return HandleServerToPlayerItemScript_Add();
    default:
        return FALSE;
    }
}

// PC 0x006C09C0 GOG 0x006C07A0 Xbox 0x0008C0E0
int CSWCMessage::HandleServerToPlayerMessage(unsigned char* pMessage,
                                            unsigned long nSize)
{

    CExoString sMajor;
    unsigned char nMessageType = pMessage[0];
    unsigned char nMajor = pMessage[1];
    unsigned char nMinor = pMessage[2];
    BOOL bResult = FALSE;

    SetReadMessage(pMessage + MESSAGE_HEADER_SIZE, nSize - MESSAGE_HEADER_SIZE,
                   RECIPIENT_UNSPECIFIED, 1);
    if (MessageReadOverflow(1))
    {
        return 0;
    }
    if (nMessageType != MESSAGE_PLAYER)
    {
        return 0;
    }

    sMajor.Format("unknown Major (0x%.2X)", nMajor);
    switch (nMajor)
    {
    case MESSAGE_AREA:
        sMajor = "Area";
        bResult = HandleServerToPlayerArea(nMinor);
        break;
    case MESSAGE_CAMERA:
        sMajor = "Camera";
        bResult = HandleServerToPlayerCamera(nMinor);
        break;
    case MESSAGE_DIALOG:
        sMajor = "Dialog";
        bResult = TRUE;
        break;
    case MESSAGE_CHAT:
        sMajor = "Chat";
        bResult = HandleServerToPlayerChat(nMinor);
        break;
    case MESSAGE_CUSTOM_TOKEN:
        sMajor = "CustomToken";
        bResult = HandleServerToPlayerSetCustomToken(nMinor);
        break;
    case MESSAGE_LOGIN:
        sMajor = "Login";
        bResult = HandleServerToPlayerLogin(nMinor);
        break;
    case MESSAGE_LOAD_BAR:
        sMajor = "LoadBar";
        bResult = HandleServerToPlayerLoadBar(nMinor);
        break;
    case MESSAGE_MODULE:
        sMajor = "Module";
        bResult = HandleServerToPlayerModule(nMinor);
        break;
    case MESSAGE_SERVER_STATUS:
        sMajor = "ServerStatus";
        bResult = HandleServerToPlayerServerStatus(nMinor);
        break;
    case MESSAGE_PLAYER_LIST:
        sMajor = "PlayerList";
        bResult = HandleServerToPlayerPlayerList(nMinor);
        break;
    case MESSAGE_GAME_OBJECT_UPDATE:
        sMajor = "GameObjUpdate";
        bResult = HandleServerToPlayerGameObjectUpdate(nMinor);
        break;
    case MESSAGE_INVENTORY:
        sMajor = "Inventory";
        bResult = HandleServerToPlayerInventory(nMinor);
        break;
    case MESSAGE_PARTY:
        sMajor = "Party";
        bResult = HandleServerToPlayerParty(nMinor);
        break;
    case MESSAGE_GUI_INVENTORY:
        sMajor = "GuiInventory";
        bResult = HandleServerToPlayerGuiInventory(nMinor);
        break;
    case MESSAGE_CHARACTER_LIST:
        sMajor = "CharList";
        bResult = FALSE;
        break;
    case MESSAGE_CC:
        sMajor = "ClientSideMessage";
        bResult = HandleServerToPlayerCCMessage(nMinor);
        break;
    case MESSAGE_QUICK_CHAT:
        sMajor = "QuickChat";
        bResult = TRUE;
        break;
    case MESSAGE_SOUND:
        sMajor = "Sound";
        bResult = HandleServerToPlayerSound(nMinor);
        break;
    case MESSAGE_COMBAT_ROUND:
        sMajor = "Combat_Round";
        bResult = HandleServerToPlayerCombatRound(nMinor);
        break;
    case MESSAGE_SAFE_PROJECTILE:
        sMajor = "SafeProjectile";
        bResult = HandleServerToPlayerSafeProjectile(nMinor);
        break;
    case MESSAGE_ITEM_PROPERTY:
        sMajor = "Item_Property";
        bResult = HandleServerToPlayerActiveItemPropertyUpdate(nMinor);
        break;
    case MESSAGE_CHEAT:
        sMajor = "Cheat";
        bResult = HandleServerToPlayerCheatMessage(nMinor);
        break;
    case MESSAGE_VOICE_CHAT:
        sMajor = "VoiceChat";
        bResult = HandleServerToPlayerVoiceChatMessage(nMinor);
        break;
    case MESSAGE_GUI_CONTAINER:
        sMajor = "GuiContainer";
        bResult = HandleServerToPlayerGuiContainerObjectMessage(nMinor);
        break;
    case MESSAGE_EXAMINE_GUI:
        sMajor = "GuiInfoPopup";
        bResult = HandleServerToPlayerGuiInfoPopupMessage(nMinor);
        break;
    case MESSAGE_JOURNAL:
        sMajor = "Journal";
        bResult = HandleServerToPlayerJournalMessage(nMinor);
        break;
    case MESSAGE_LEVEL_UP:
        sMajor = "LevelUp";
        bResult = HandleServerToPlayerLevelUpMessage(nMinor);
        break;
    case MESSAGE_GUI_QUICKBAR:
        sMajor = "GuiQuickbar";
        bResult = HandleServerToPlayerGuiQuickbar(nMinor);
        break;
    case MESSAGE_MAP_PIN:
        sMajor = "MapPin";
        bResult = HandleServerToPlayerMapPin(nMinor);
        break;
    case MESSAGE_DEBUG_INFO:
        sMajor = "DebugInfo";
        bResult = HandleServerToPlayerDebugInfo(nMinor);
        break;
    case MESSAGE_POP_UP_GUI:
        sMajor = "PopUpGUIPanel";
        bResult = HandleServerToPlayerPopUpGUIPanel(nMinor);
        break;
    case MESSAGE_AMBIENT:
        sMajor = "Ambient";
        bResult = HandleServerToPlayerAmbient(nMinor);
        break;
    case MESSAGE_CHARACTER_DOWNLOAD:
        sMajor = "Character_Download";
        bResult = HandleServerToPlayerCharacterDownload(nMinor);
        break;
    case MESSAGE_SAVE_LOAD:
        sMajor = "SaveLoad";
        bResult = HandleServerToPlayerSaveLoad(nMinor);
        break;
    case MESSAGE_SHUTDOWN_SERVER:
        sMajor = "ShutDownServer";
        bResult = HandlePlayerToServerShutDownServer(nMinor);
        break;
    case MESSAGE_GUI_TIMING_EVENT:
        sMajor = "LevelUp";
        bResult = HandleServerToPlayerGuiTimingEvent(nMinor);
        break;
    case MESSAGE_GUI_CHARACTER_SHEET:
        sMajor = "GUICharacterSheet";
        bResult = HandleServerToPlayerGUICharacterSheet(nMinor);
        break;
    case MESSAGE_PLAY_MODULE_CHARACTER_LIST:
        sMajor = "PlayModuleCharacterList";
        bResult = TRUE;
        break;
    }

    CExoString sError;
    if (MessageReadOverflow(0))
    {
        sError.Format("Client message OVERFLOW in %s (0x%.2X)\n"
                      "FIX this or FLOG the person responsible!",
                      sMajor.CStr(), nMinor);
    }
    if (MessageReadUnderflow(0))
    {
        sError.Format("Client message UNDERFLOW in %s (0x%.2X)\n"
                      "FIX this or FLOG the person responsible!",
                      sMajor.CStr(), nMinor);
    }
    return bResult;
}

