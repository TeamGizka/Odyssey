#include "exobase.h"
#include "resgff.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "serverexoapp.h"
#include "nwsarea.h"
#include "nwsmodule.h"
#include "nwmessage.h"
#include "nwsplayer.h"
#include "nwcsoundobject.h"
#include "nwssoundobject.h"

#define NWSSOUNDOBJECT_DEBUG 0

// PC 0x00570470 GOG 0x005705A0 Xbox 0x00281F60
CSWSSoundObject::CSWSSoundObject(unsigned long oidObject)
    : CSWSObject(CGameObject::OBJECT_TYPE_SOUND, oidObject, 0), m_lstSounds(0)
{
    m_bActive = 1;
    m_bPositional = TRUE;
    m_bLooping = 0;
    m_nVolume = 127;
    m_nVolumeVariation = 0;
    m_nTimes = 3;
    m_fPitchVariation = 0.0f;
    m_fFixedVariance = 1.0f;
    m_nHours = 0;
    m_nGeneratedType = 0;
    m_nInterval = 0;
    m_nIntervalVariation = 0;
    m_fMinDistance = 10.0f;
    m_fMaxDistance = 20.0f;
    m_bContinuous = FALSE;
    m_bRandomOrder = 0;
    m_bRandomPosition = FALSE;
    m_fRandomRangeX = 0.0f;
    m_fRandomRangeY = 0.0f;
}
// PC 0x0056FBA0 GOG 0x0056FCD0
CSWSSoundObject::~CSWSSoundObject()
{
}
// PC 0x0056FC10 GOG 0x0056FD40 Xbox 0x00281720
void CSWSSoundObject::Save(CResGFF* pRes, CResStruct* pStruct)
{
    CResList lstSounds;
    CResStruct stSound;
    Vector vPosition = m_vPosition;
    float fValue;
    int nSound;

    pRes->WriteFieldCExoString(pStruct, m_sTag, "Tag");
    pRes->WriteFieldBYTE(pStruct, m_bActive, "Active");
    pRes->WriteFieldBYTE(pStruct, m_bPositional, "Positional");
    pRes->WriteFieldBYTE(pStruct, m_bLooping, "Looping");
    pRes->WriteFieldBYTE(pStruct, m_nVolume, "Volume");
    pRes->WriteFieldBYTE(pStruct, m_nVolumeVariation, "VolumeVrtn");
    pRes->WriteFieldBYTE(pStruct, m_nTimes, "Times");
    fValue = m_fPitchVariation;
    pRes->WriteFieldFLOAT(pStruct, fValue, "PitchVariation");
    pRes->WriteFieldDWORD(pStruct, m_nHours, "Hours");
    pRes->WriteFieldDWORD(pStruct, m_nGeneratedType, "GeneratedType");
    pRes->WriteFieldDWORD(pStruct, m_nInterval, "Interval");
    pRes->WriteFieldDWORD(pStruct, m_nIntervalVariation, "IntervalVrtn");
    fValue = m_fMinDistance;
    pRes->WriteFieldFLOAT(pStruct, fValue, "MinDistance");
    fValue = m_fMaxDistance;
    pRes->WriteFieldFLOAT(pStruct, fValue, "MaxDistance");
    pRes->WriteFieldBYTE(pStruct, m_bContinuous, "Continuous");
    pRes->WriteFieldBYTE(pStruct, m_bRandomOrder, "Random");
    fValue = m_fFixedVariance;
    pRes->WriteFieldFLOAT(pStruct, fValue, "FixedVariance");
    pRes->WriteFieldBYTE(pStruct, m_bRandomPosition, "RandomPosition");
    fValue = m_fRandomRangeX;
    pRes->WriteFieldFLOAT(pStruct, fValue, "RandomRangeX");
    fValue = m_fRandomRangeY;
    pRes->WriteFieldFLOAT(pStruct, fValue, "RandomRangeY");
    fValue = vPosition.m_fX;
    pRes->WriteFieldFLOAT(pStruct, fValue, "XPosition");
    fValue = vPosition.m_fY;
    pRes->WriteFieldFLOAT(pStruct, fValue, "YPosition");
    fValue = vPosition.m_fZ;
    pRes->WriteFieldFLOAT(pStruct, fValue, "ZPosition");
    pRes->AddList(&lstSounds, pStruct, "Sounds");
    for (nSound = 0; nSound < m_lstSounds.num; nSound++)
    {
        pRes->AddListElement(&stSound, &lstSounds, 0);
        pRes->WriteFieldCResRef(&stSound, m_lstSounds[nSound], "Sound");
    }
}
// PC 0x0056FE90 GOG 0x0056FFC0 Xbox 0x00281990
void CSWSSoundObject::AddToArea(CSWSArea* pArea, BOOL bLoadingGame)
{
    RemoveFromArea();
    if (pArea != NULL)
    {
        SetArea(pArea);
        pArea->AddObjectToArea(m_nId, bLoadingGame);
        g_pAppManager->m_pServerExoApp->GetModule()->AddObjectToLookupTable(
            m_sTag, m_nId);
    }
}
// PC 0x0056FF00 GOG 0x00570030 Xbox 0x00281A00
void CSWSSoundObject::PackIntoMessage(CSWSMessage* pMessage)
{
    Vector vPosition = m_vPosition;
    float fValue;
    unsigned short nSounds;
    unsigned short nSound;

    pMessage->WriteOBJECTIDServer(m_nId);
    pMessage->WriteBOOL(m_bActive);
    pMessage->WriteBOOL(m_bPositional);
    pMessage->WriteBOOL(m_bLooping);
    pMessage->WriteBYTE(m_nVolume, 8);
    pMessage->WriteBYTE(m_nVolumeVariation, 8);
    pMessage->WriteBYTE(m_nTimes, 8);
    fValue = m_fPitchVariation;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    fValue = m_fFixedVariance;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    pMessage->WriteDWORD(m_nHours, 32);
    pMessage->WriteBYTE(m_nGeneratedType, 8);
    pMessage->WriteDWORD(m_nInterval, 32);
    pMessage->WriteDWORD(m_nIntervalVariation, 32);
    fValue = m_fMinDistance;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    fValue = m_fMaxDistance;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    pMessage->WriteBOOL(m_bContinuous);
    pMessage->WriteBOOL(m_bRandomOrder);
    pMessage->WriteBOOL(m_bRandomPosition);
    fValue = m_fRandomRangeX;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    fValue = m_fRandomRangeY;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    fValue = vPosition.m_fX;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    fValue = vPosition.m_fY;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    fValue = vPosition.m_fZ;
    pMessage->WriteFLOAT(fValue, 1.0f, 32);
    nSounds = m_lstSounds.num;
    pMessage->WriteWORD(nSounds, 16);
    for (nSound = 0; nSound < nSounds; nSound++)
    {
        pMessage->WriteCResRef(m_lstSounds[nSound], 16);
    }
}
// PC 0x004015A0 GOG 0x004015A0 Xbox 0x001A2B40
void CSWSSoundObject::AIUpdate()
{
}
// PC 0x0056FB90 GOG 0x0056FCC0 Xbox 0x00281710
void CSWSSoundObject::EventHandler(unsigned long nEventId,
                                   unsigned long oidCaller, void* pEventData,
                                   unsigned long nCalendarDay,
                                   unsigned long nTimeOfDay)
{
}
// PC 0x00570110 GOG 0x00570240 Xbox 0x00281C00
void CSWSSoundObject::Play()
{
    if (NWSSOUNDOBJECT_DEBUG)
    {
        EXOLOG("CSWSSoundObject::Play() client sound %p\n", GetClientSoundObject());
    }
    CSWSMessage* pMessage;
    CExoLinkedList<CSWSClient>* pPlayerList;
    CExoLinkedListNode* pNode;
    CExoLinkedListNode* pNext;
    CSWSPlayer* pPlayer;

    m_bActive = 1;
    pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    pPlayerList = g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pMessage != NULL && pPlayerList != NULL)
    {
        pNode = pPlayerList->GetHeadPos();
        pNext = pNode;
        if (pNode != NULL)
        {
            do
            {
                pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pNode);
                if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                {
                    if (pPlayer->GetGameObject()->AsSWSCreature() != NULL)
                    {
                        pMessage->SendServerToPlayerSoundObject_Play(pPlayer,
                                                                     m_nId);
                    }
                }
                pPlayerList->GetNext(pNext);
                pNode = pNext;
            } while (pNext != NULL);
        }
    }
}
// PC 0x005701B0 GOG 0x005702E0 Xbox 0x00281CA0
void CSWSSoundObject::Stop()
{
    if (NWSSOUNDOBJECT_DEBUG)
    {
        EXOLOG("CSWSSoundObject::Stop() client sound %p\n", GetClientSoundObject());
    }
    CSWSMessage* pMessage;
    CExoLinkedList<CSWSClient>* pPlayerList;
    CExoLinkedListNode* pNode;
    CExoLinkedListNode* pNext;
    CSWSPlayer* pPlayer;

    m_bActive = 0;
    pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    pPlayerList = g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pMessage != NULL && pPlayerList != NULL)
    {
        pNode = pPlayerList->GetHeadPos();
        pNext = pNode;
        if (pNode != NULL)
        {
            do
            {
                pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pNode);
                if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                {
                    if (pPlayer->GetGameObject()->AsSWSCreature() != NULL)
                    {
                        pMessage->SendServerToPlayerSoundObject_Stop(pPlayer,
                                                                     m_nId);
                    }
                }
                pPlayerList->GetNext(pNext);
                pNode = pNext;
            } while (pNext != NULL);
        }
    }
}
// PC 0x00570250 GOG 0x00570380 Xbox 0x00281D40
void CSWSSoundObject::FadeAndStop(unsigned long nFadeTime)
{
    CSWCSoundObject* pSoundObject;

    m_bActive = 0;
    pSoundObject = GetClientSoundObject();
    if (pSoundObject != NULL)
    {
        pSoundObject->FadeAndStop(nFadeTime);
    }
}
// PC 0x00570290 GOG 0x005703C0 Xbox 0x00281D80
void CSWSSoundObject::ChangePitchVariation(float fVariation)
{
    CSWCSoundObject* pSoundObject;

    if (fVariation != m_fPitchVariation)
    {
        m_fPitchVariation = fVariation;
        pSoundObject = GetClientSoundObject();
        if (pSoundObject != NULL)
        {
            pSoundObject->ChangePitchVariation(fVariation);
        }
    }
}
// PC 0x005702E0 GOG 0x00570410 Xbox 0x00281DD0
void CSWSSoundObject::ChangeFixedVariance(float fVariance)
{
    CSWCSoundObject* pSoundObject;

    if (fVariance != m_fFixedVariance)
    {
        m_fFixedVariance = fVariance;
        pSoundObject = GetClientSoundObject();
        if (pSoundObject != NULL)
        {
            pSoundObject->ChangeFixedVariance(fVariance);
        }
    }
}
// PC 0x00570330 GOG 0x00570460 Xbox 0x00281E20
void CSWSSoundObject::ChangeVolume(int nVolume)
{
    CSWCSoundObject* pSoundObject;
    int nNewVolume;

    nNewVolume = nVolume;
    if (nNewVolume > 127)
    {
        nNewVolume = 127;
    }
    nNewVolume = nNewVolume < 0 ? 0 : nNewVolume;
    if (nNewVolume != m_nVolume)
    {
        m_nVolume = nNewVolume;
        pSoundObject = GetClientSoundObject();
        if (pSoundObject != NULL)
        {
            pSoundObject->ChangeVolume(nNewVolume);
        }
    }
}
// PC 0x00570390 GOG 0x005704C0 Xbox 0x00281E80
void CSWSSoundObject::ChangePosition(Vector vPosition)
{
    if (NWSSOUNDOBJECT_DEBUG)
    {
        EXOLOG("CSWSSoundObject::ChangePosition() client sound %p\n", GetClientSoundObject());
    }
    CSWSMessage* pMessage;
    CExoLinkedList<CSWSClient>* pPlayerList;
    CExoLinkedListNode* pNode;
    CExoLinkedListNode* pNext;
    CSWSPlayer* pPlayer;

    if (equal(vPosition, m_vPosition) == 0)
    {
        SetPosition(vPosition, 1, 1, 0);
        pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
        pPlayerList = g_pAppManager->m_pServerExoApp->GetPlayerList();
        if (pMessage != NULL && pPlayerList != NULL)
        {
            pNode = pPlayerList->GetHeadPos();
            pNext = pNode;
            if (pNode != NULL)
            {
                do
                {
                    pPlayer = (CSWSPlayer*)pPlayerList->GetAtPos(pNode);
                    if (pPlayer != NULL && pPlayer->GetGameObject() != NULL)
                    {
                        if (pPlayer->GetGameObject()->AsSWSCreature() !=
                            NULL)
                        {
                            pMessage
                                ->SendServerToPlayerSoundObject_ChangePosition(
                                    pPlayer, m_nId, vPosition);
                        }
                    }
                    pPlayerList->GetNext(pNext);
                    pNode = pNext;
                } while (pNext != NULL);
            }
        }
    }
}

// Dead code: not in the PC executable
CExoArrayList<unsigned long> CSWSSoundObject::GetPeopleInSoundRange()
{
    CExoArrayList<unsigned long> lstPeople;
    return lstPeople;
}
// PC 0x00570580 GOG 0x005706B0 Xbox 0x00282090
BOOL CSWSSoundObject::Load(CResGFF* pRes, CResStruct* pStruct)
{
    int bSuccess;
    Vector vPosition;
    CResList lstSounds;
    CResStruct stSound;
    CResRef resSound;
    int nSounds;
    int nSound;
    BOOL bActiveOld;
    BOOL bPositionalOld;
    BOOL bLoopingOld;
    int nVolumeOld;
    int nVolumeVariationOld;
    int nTimesOld;
    float fPitchVariationOld;
    unsigned long nHoursOld;
    unsigned long nIntervalOld;
    unsigned long nIntervalVariationOld;
    float fMinDistanceOld;
    float fMaxDistanceOld;
    BOOL bContinuousOld;
    BOOL bRandomOrderOld;
    float fFixedVarianceOld;
    BOOL bRandomPositionOld;
    float fRandomRangeXOld;
    float fRandomRangeYOld;

    SetTag(pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess, m_sTag));
    bActiveOld = m_bActive;
    m_bActive = pRes->ReadFieldBYTE(pStruct, "Active", bSuccess, bActiveOld);
    bPositionalOld = m_bPositional;
    m_bPositional =
        pRes->ReadFieldBYTE(pStruct, "Positional", bSuccess, bPositionalOld);
    bLoopingOld = m_bLooping;
    m_bLooping = pRes->ReadFieldBYTE(pStruct, "Looping", bSuccess, bLoopingOld);
    nVolumeOld = m_nVolume;
    m_nVolume = pRes->ReadFieldBYTE(pStruct, "Volume", bSuccess, nVolumeOld);
    nVolumeVariationOld = m_nVolumeVariation;
    m_nVolumeVariation = pRes->ReadFieldBYTE(pStruct, "VolumeVrtn", bSuccess,
                                             nVolumeVariationOld);
    nTimesOld = m_nTimes;
    m_nTimes = pRes->ReadFieldBYTE(pStruct, "Times", bSuccess, nTimesOld);
    fPitchVariationOld = m_fPitchVariation;
    fPitchVariationOld = pRes->ReadFieldFLOAT(pStruct, "PitchVariation",
                                              bSuccess, fPitchVariationOld);
    m_fPitchVariation = fPitchVariationOld;
    nHoursOld = m_nHours;
    m_nHours = pRes->ReadFieldDWORD(pStruct, "Hours", bSuccess, nHoursOld);
    m_nGeneratedType = pRes->ReadFieldDWORD(pStruct, "GeneratedType", bSuccess,
                                            m_nGeneratedType);
    nIntervalOld = m_nInterval;
    m_nInterval =
        pRes->ReadFieldDWORD(pStruct, "Interval", bSuccess, nIntervalOld);
    nIntervalVariationOld = m_nIntervalVariation;
    m_nIntervalVariation = pRes->ReadFieldDWORD(
        pStruct, "IntervalVrtn", bSuccess, nIntervalVariationOld);
    fMinDistanceOld = m_fMinDistance;
    fMinDistanceOld =
        pRes->ReadFieldFLOAT(pStruct, "MinDistance", bSuccess, fMinDistanceOld);
    m_fMinDistance = fMinDistanceOld;
    fMaxDistanceOld = m_fMaxDistance;
    fMaxDistanceOld =
        pRes->ReadFieldFLOAT(pStruct, "MaxDistance", bSuccess, fMaxDistanceOld);
    m_fMaxDistance = fMaxDistanceOld;
    bContinuousOld = m_bContinuous;
    m_bContinuous =
        pRes->ReadFieldBYTE(pStruct, "Continuous", bSuccess, bContinuousOld);
    bRandomOrderOld = m_bRandomOrder;
    m_bRandomOrder =
        pRes->ReadFieldBYTE(pStruct, "Random", bSuccess, bRandomOrderOld);
    fFixedVarianceOld = m_fFixedVariance;
    fFixedVarianceOld = pRes->ReadFieldFLOAT(pStruct, "FixedVariance", bSuccess,
                                             fFixedVarianceOld);
    m_fFixedVariance = fFixedVarianceOld;
    bRandomPositionOld = m_bRandomPosition;
    m_bRandomPosition = pRes->ReadFieldBYTE(pStruct, "RandomPosition", bSuccess,
                                            bRandomPositionOld);
    fRandomRangeXOld = m_fRandomRangeX;
    fRandomRangeXOld = pRes->ReadFieldFLOAT(pStruct, "RandomRangeX", bSuccess,
                                            fRandomRangeXOld);
    m_fRandomRangeX = fRandomRangeXOld;
    fRandomRangeYOld = m_fRandomRangeY;
    fRandomRangeYOld = pRes->ReadFieldFLOAT(pStruct, "RandomRangeY", bSuccess,
                                            fRandomRangeYOld);
    m_fRandomRangeY = fRandomRangeYOld;
    vPosition.m_fX = pRes->ReadFieldFLOAT(pStruct, "XPosition", bSuccess, 0.0f);
    vPosition.m_fY = pRes->ReadFieldFLOAT(pStruct, "YPosition", bSuccess, 0.0f);
    vPosition.m_fZ = pRes->ReadFieldFLOAT(pStruct, "ZPosition", bSuccess, 0.0f);
    SetPosition(vPosition, 1, 1, 0);
    if (pRes->GetList(&lstSounds, pStruct, "Sounds") != 0)
    {
        nSounds = pRes->GetListCount(&lstSounds);
        for (nSound = 0; nSound < nSounds; nSound++)
        {
            if (pRes->GetListElement(&stSound, &lstSounds, nSound) != 0)
            {
                CResRef cDefault("");

                resSound = pRes->ReadFieldCResRef(&stSound, "Sound", bSuccess,
                                                  cDefault);
                if (bSuccess != FALSE)
                {
                    m_lstSounds.Add(resSound);
                }
            }
        }
    }
    return bSuccess;
}
// PC 0x00570A20 GOG 0x00570B50 Xbox 0x00282510
int CSWSSoundObject::LoadFromTemplate(const CResRef& resTemplate)
{
    CResGFF* pTemplate;
    CResStruct stTop;
    BOOL bSuccess;

    pTemplate = new CResGFF(2035, "UTS ", (CResRef&)resTemplate);
    if (pTemplate->m_bLoaded == FALSE)
    {
        delete pTemplate;
        return 0;
    }
    pTemplate->GetTopLevelStruct(&stTop);
    bSuccess = Load(pTemplate, &stTop);
    delete pTemplate;
    return bSuccess;
}

// Dead code: not in the PC executable
void CSWSSoundObject::RemoveFromArea()
{
    if (GetArea() != NULL)
    {
        GetArea()->RemoveObjectFromArea(m_nId);
    }
    SetArea(NULL);
}

// Dead code: not in the PC executable
CSWCSoundObject* CSWSSoundObject::GetClientSoundObject()
{
    unsigned long oidSelf = m_nId;
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    unsigned long oidClient = pApp->ServerToClientObjectId(oidSelf);
    return g_pAppManager->m_pClientExoApp->GetSoundObjectByGameObjectID(oidClient);
}
