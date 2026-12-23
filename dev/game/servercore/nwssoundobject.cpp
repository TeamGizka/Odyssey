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

// PC 0x005C8F30  Xbox 0x002477B0
CSWSSoundObject::CSWSSoundObject(OBJECT_ID oidObject)
    : CSWSObject(CGameObject::OBJECT_TYPE_SOUND, oidObject, FALSE), m_lstSounds(0)
{
    if (NWSSOUNDOBJECT_DEBUG)
    {
        EXOLOG("CSWSSoundObject::CSWSSoundObject() oid object %lu\n", oidObject);
    }
    m_bActive = TRUE;
    m_bPositional = TRUE;
    m_bLooping = FALSE;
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
    m_bRandomOrder = FALSE;
    m_bRandomPosition = FALSE;
    m_fRandomRangeX = 0.0f;
    m_fRandomRangeY = 0.0f;
}
// PC 0x005C8660  Xbox 0x00246F00
CSWSSoundObject::~CSWSSoundObject()
{
}
// PC 0x005C86D0  Xbox 0x00246F70
void CSWSSoundObject::Save(CResGFF* pRes, CResStruct* pStruct)
{
    if (NWSSOUNDOBJECT_DEBUG)
    {
        EXOLOG("CSWSSoundObject::Save() actions count %lu\n", m_lQueuedActions.Count());
    }
    CResList lstSounds;
    CResStruct stSound;
    Vector vPosition = m_vPosition;
    float fValue;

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
    for (int nSound = 0; nSound < m_lstSounds.num; nSound++)
    {
        pRes->AddListElement(&stSound, &lstSounds, 0);
        pRes->WriteFieldCResRef(&stSound, m_lstSounds.element[nSound], "Sound");
    }
}
// PC 0x005C8950  Xbox 0x002471E0
void CSWSSoundObject::AddToArea(CSWSArea* pArea, BOOL bRunScripts)
{
    RemoveFromArea();
    if (pArea != NULL)
    {
        SetArea(pArea);
        pArea->AddObjectToArea(m_nId, bRunScripts);
        g_pAppManager->m_pServerExoApp->GetModule()->AddObjectToLookupTable(
            m_sTag, m_nId);
    }
}
// PC 0x005C89C0  Xbox 0x00247250
void CSWSSoundObject::PackIntoMessage(CSWSMessage* pMessage)
{
    if (NWSSOUNDOBJECT_DEBUG)
    {
        EXOLOG("CSWSSoundObject::PackIntoMessage() actions count %lu\n", m_lQueuedActions.Count());
    }
    Vector vPosition = m_vPosition;
    float fValue;

    pMessage->WriteOBJECTIDServer(m_nId);
    pMessage->WriteBOOL(m_bActive);
    pMessage->WriteBOOL(m_bPositional);
    pMessage->WriteBOOL(m_bLooping);
    pMessage->WriteBYTE(m_nVolume, 8);
    pMessage->WriteBYTE(m_nVolumeVariation, 8);
    pMessage->WriteBYTE(m_nTimes, 8);
    fValue = m_fPitchVariation;
    pMessage->WriteFLOAT(fValue);
    fValue = m_fFixedVariance;
    pMessage->WriteFLOAT(fValue);
    pMessage->WriteDWORD(m_nHours);
    pMessage->WriteBYTE(m_nGeneratedType, 8);
    pMessage->WriteDWORD(m_nInterval);
    pMessage->WriteDWORD(m_nIntervalVariation);
    fValue = m_fMinDistance;
    pMessage->WriteFLOAT(fValue);
    fValue = m_fMaxDistance;
    pMessage->WriteFLOAT(fValue);
    pMessage->WriteBOOL(m_bContinuous);
    pMessage->WriteBOOL(m_bRandomOrder);
    pMessage->WriteBOOL(m_bRandomPosition);
    fValue = m_fRandomRangeX;
    pMessage->WriteFLOAT(fValue);
    fValue = m_fRandomRangeY;
    pMessage->WriteFLOAT(fValue);
    fValue = vPosition.m_fX;
    pMessage->WriteFLOAT(fValue);
    fValue = vPosition.m_fY;
    pMessage->WriteFLOAT(fValue);
    fValue = vPosition.m_fZ;
    pMessage->WriteFLOAT(fValue);
    unsigned short nSounds = m_lstSounds.num;
    pMessage->WriteWORD(nSounds);
    for (unsigned short nSound = 0; nSound < nSounds; nSound++)
    {
        pMessage->WriteCResRef(m_lstSounds.element[nSound]);
    }
}
// PC 0x004015A0
void CSWSSoundObject::AIUpdate()
{
}
// PC 0x005C8650  Xbox 0x00246EF0
void CSWSSoundObject::EventHandler(unsigned long nEventId,
                                   OBJECT_ID oidCaller, void* pEventData,
                                   unsigned long nCalendarDay,
                                   unsigned long nTimeOfDay)
{
}
// PC 0x005C8BD0  Xbox 0x00247450
void CSWSSoundObject::Play()
{
    CExoLinkedListNode* pNext;
    CSWSPlayer* pPlayer;

    m_bActive = TRUE;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoLinkedList < CSWSClient >* pPlayerList = g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pMessage != NULL && pPlayerList != NULL)
    {
        CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
        pNext = pNode;
        while (pNext != NULL)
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
        }
    }
}
// PC 0x005C8C70  Xbox 0x002474F0
void CSWSSoundObject::Stop()
{
    CExoLinkedListNode* pNext;
    CSWSPlayer* pPlayer;

    m_bActive = FALSE;
    CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
    CExoLinkedList < CSWSClient >* pPlayerList = g_pAppManager->m_pServerExoApp->GetPlayerList();
    if (pMessage != NULL && pPlayerList != NULL)
    {
        CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
        pNext = pNode;
        while (pNext != NULL)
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
        }
    }
}
// PC 0x005C8D10  Xbox 0x00247590
void CSWSSoundObject::FadeAndStop(unsigned long nFadeTime)
{
    CSWCSoundObject* pSoundObject;

    m_bActive = FALSE;
    pSoundObject = GetClientSoundObject();
    if (pSoundObject != NULL)
    {
        pSoundObject->FadeAndStop(nFadeTime);
    }
}
// PC 0x005C8D50  Xbox 0x002475D0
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
// PC 0x005C8DA0  Xbox 0x00247620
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
// PC 0x005C8DF0  Xbox 0x00247670
void CSWSSoundObject::ChangeVolume(int nVolume)
{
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
        CSWCSoundObject* pSoundObject = GetClientSoundObject();
        if (pSoundObject != NULL)
        {
            pSoundObject->ChangeVolume(nNewVolume);
        }
    }
}
// PC 0x005C8E50  Xbox 0x002476D0
void CSWSSoundObject::ChangePosition(Vector vPosition)
{
    CExoLinkedListNode* pNext;
    CSWSPlayer* pPlayer;

    if (equal(vPosition, m_vPosition) == 0)
    {
        SetPosition(vPosition, TRUE, TRUE, FALSE);
        CSWSMessage* pMessage = g_pAppManager->m_pServerExoApp->GetSWSMessage();
        CExoLinkedList < CSWSClient >* pPlayerList = g_pAppManager->m_pServerExoApp->GetPlayerList();
        if (pMessage != NULL && pPlayerList != NULL)
        {
            CExoLinkedListNode* pNode = pPlayerList->GetHeadPos();
            pNext = pNode;
            while (pNext != NULL)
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
            }
        }
    }
}

// Dead code: not in the PC executable
CExoArrayList<OBJECT_ID> CSWSSoundObject::GetPeopleInSoundRange()
{
    CExoArrayList<OBJECT_ID> lstPeople;
    return lstPeople;
}
// PC 0x005C9040  Xbox 0x002478E0
BOOL CSWSSoundObject::Load(CResGFF* pRes, CResStruct* pStruct)
{
    BOOL bSuccess;
    Vector vPosition;
    CResList lstSounds;
    CResStruct stSound;
    CResRef resSound;
    float fPitchVariationOld;
    unsigned long nHoursOld;
    unsigned long nIntervalOld;
    unsigned long nIntervalVariationOld;
    float fMinDistanceOld;
    float fMaxDistanceOld;
    BOOL bRandomOrderOld;
    float fFixedVarianceOld;
    float fRandomRangeXOld;
    float fRandomRangeYOld;

    SetTag(pRes->ReadFieldCExoString(pStruct, "Tag", bSuccess, m_sTag));
    BOOL bActiveOld = m_bActive;
    m_bActive = pRes->ReadFieldBYTE(pStruct, "Active", bSuccess, bActiveOld);
    BOOL bPositionalOld = m_bPositional;
    m_bPositional =
        pRes->ReadFieldBYTE(pStruct, "Positional", bSuccess, bPositionalOld);
    BOOL bLoopingOld = m_bLooping;
    m_bLooping = pRes->ReadFieldBYTE(pStruct, "Looping", bSuccess, bLoopingOld);
    int nVolumeOld = m_nVolume;
    m_nVolume = pRes->ReadFieldBYTE(pStruct, "Volume", bSuccess, nVolumeOld);
    int nVolumeVariationOld = m_nVolumeVariation;
    m_nVolumeVariation = pRes->ReadFieldBYTE(pStruct, "VolumeVrtn", bSuccess,
                                             nVolumeVariationOld);
    int nTimesOld = m_nTimes;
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
    BOOL bContinuousOld = m_bContinuous;
    m_bContinuous =
        pRes->ReadFieldBYTE(pStruct, "Continuous", bSuccess, bContinuousOld);
    bRandomOrderOld = m_bRandomOrder;
    m_bRandomOrder =
        pRes->ReadFieldBYTE(pStruct, "Random", bSuccess, bRandomOrderOld);
    fFixedVarianceOld = m_fFixedVariance;
    fFixedVarianceOld = pRes->ReadFieldFLOAT(pStruct, "FixedVariance", bSuccess,
                                             fFixedVarianceOld);
    m_fFixedVariance = fFixedVarianceOld;
    BOOL bRandomPositionOld = m_bRandomPosition;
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
    vPosition.m_fX = pRes->ReadFieldFLOAT(pStruct, "XPosition", bSuccess);
    vPosition.m_fY = pRes->ReadFieldFLOAT(pStruct, "YPosition", bSuccess);
    vPosition.m_fZ = pRes->ReadFieldFLOAT(pStruct, "ZPosition", bSuccess);
    SetPosition(vPosition, TRUE, TRUE, FALSE);
    if (pRes->GetList(&lstSounds, pStruct, "Sounds"))
    {
        int nSounds = pRes->GetListCount(&lstSounds);
        for (int nSound = 0; nSound < nSounds; nSound++)
        {
            if (pRes->GetListElement(&stSound, &lstSounds, nSound))
            {
                CResRef cDefault("");

                resSound = pRes->ReadFieldCResRef(&stSound, "Sound", bSuccess,
                                                  cDefault);
                if (bSuccess)
                {
                    m_lstSounds.Add(resSound);
                }
            }
        }
    }
    return bSuccess;
}
// PC 0x005C94E0  Xbox 0x00247D80
BOOL CSWSSoundObject::LoadFromTemplate(const CResRef& resTemplate)
{
    CResGFF* pTemplate;
    CResStruct stTop;
    BOOL bSuccess;

    pTemplate = new CResGFF(2035, "UTS ", (CResRef&)resTemplate);
    if (!pTemplate->m_bLoaded)
    {
        delete pTemplate;
        return FALSE;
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
    OBJECT_ID oidSelf = m_nId;
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    OBJECT_ID oidClient = pApp->ServerToClientObjectId(oidSelf);
    return g_pAppManager->m_pClientExoApp->GetSoundObjectByGameObjectID(oidClient);
}
