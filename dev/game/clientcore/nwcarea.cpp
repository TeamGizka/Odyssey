#include "exobase.h"
#include "appmanager.h"
#include "clientexoapp.h"
#include "clientoptions.h"
#include "exobase.h"
#include "nwcambientsound.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "serverexoapp.h"
#include "math3d.h"
#include "clientaimaster.h"
#include "guiingame.h"
#include "nwcdoor.h"
#include "nwcmappin.h"
#include "nwcmodule.h"
#include "nwcplaceable.h"
#include "nwctrigger.h"
#include "nwsplaceable.h"
#include "nwcsoundobject.h"
#include "nwcanimbase.h"
#include "nwsarea.h"
#include "nwsmodule.h"
#include "nwcvisualeffect.h"
#include "nwccreature.h"
#include "nwclass.h"
#include "twodimarray.h"
#include "twodimarrays.h"
#include "worldtimer.h"
#include "aurscene.h"
#include "aurcamera.h"
#include "swcroom.h"
#include "nwcarea.h"
#include "gameobjectarray.h"
#include "swmain.h"
#include "swminigame.h"
#include "nwmessage.h"
#include "aurgrass.h"
#include "aurtexman.h"
#include "auremitter.h"
#include "nwrules.h"

#define NWCAREA_DEBUG 0

const int CSWCArea::MAX_INTERTILE_PATH_DEPTH = 5;



float g_fOldShadowAlpha = 0.0f;

int RyanStartTextureSize = 0;
int RyanEndTextureSize = 0;
int RyanLevelTextureSize = 0;
int RyanTotalLevelVertices = 0;
int RyanLevelVertices = 0;
int RyanTotalLevelVertSize = 0;
int RyanLevelVertSize = 0;
int RyanStartParts = 0;
int RyanEndParts = 0;
int RyanLevelTotalParts = 0;



extern int countpart;


float darkvaluemultiplier = 0.35f;
float lightvaluemultiplier = 0.5f;
float g_fWeatherRadius = 4.5f;
// PC 0x00650B80 GOG 0x00650A30 Xbox 0x00031330
void PlayRoomSoundEvent(CAurObject* pObject, char* sEvent, void* pData)
{
    if (pData != NULL)
    {
        static_cast<CSWBehaviorAttachSound*>(pData)->PlaySoundA();
    }
}

static CSWCRoom* AllocateRoomArray(int nCount)
{
    return new CSWCRoom[nCount];
}
// PC 0x00650BF0 GOG 0x00650AA0 Xbox 0x00031340
BOOL CSWCArea::GetIsObjectCorpse(OBJECT_ID oidObject)
{
    for (int i = 0; i < 4; i++)
    {
        if (m_anCorpseObjectIds[i] == oidObject)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00650C20 GOG 0x00650AD0 Xbox 0x00031370
int CSWCArea::GetSurfaceMaterial(Vector vPosition)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    if (pServerExoApp != NULL)
    {
        CSWSModule* pModule = pServerExoApp->GetModule();
        if (pModule != NULL)
        {
            CSWSArea* pArea = pModule->GetArea();
            if (pArea != NULL)
            {
                return pArea->GetSurfaceMaterial(vPosition);
            }
        }
    }
    return 0;
}
// PC 0x00650C70 GOG 0x00650B20 Xbox 0x000313C0
int CSWCArea::TestDirectLine(OBJECT_ID oidObject, const Vector& vStart,
                             const Vector& vEnd, const float& fDistance,
                             float fWidth, int nFlags,
                             CWalkHitInfo* pWalkHitInfo)
{
    if (g_pAppManager->m_pServerExoApp != NULL)
    {
        return g_pAppManager->m_pServerExoApp->TestDirectLine(
            oidObject, m_cAreaResRef, vStart, vEnd, fDistance, fWidth, nFlags,
            pWalkHitInfo);
    }
    return FALSE;
}

// Dead code: not in the PC executable
BOOL CSWCArea::TestLineWalkable(CSWCCreature* pCreature, Vector vStart, Vector vEnd, float fRadius)
{
    return TRUE;
}
// PC 0x00650CC0 GOG 0x00650B70 Xbox 0x00031410
int CSWCArea::ApplyFireAndForgetVisualEffect(unsigned short nEffect,
                                             Vector vPosition)
{
    CSWCVisualEffect* pEffect = new CSWCVisualEffect(TRUE);
    if (pEffect == NULL)
    {
        return FALSE;
    }
    if (!pEffect->LoadEffect(nEffect))
    {
        delete pEffect;
        return FALSE;
    }
    pEffect->AttachToScene(m_pScene);
    pEffect->m_bDeleteWhenFinished = TRUE;
    pEffect->m_bOneShot = TRUE;
    pEffect->SetPosition(vPosition);
    pEffect->SetAnimation(1);
    pEffect->DoVFXRumble();
    return TRUE;
}
// PC 0x00650DA0 GOG 0x00650C50 Xbox 0x000314B0
void CSWCArea::StartSounds()
{
    g_pExoSound->SetSoundMode(CExoSound::CEXOSOUND_MODE_GENERIC);
    g_pAppManager->GetClientExoApp()->StopMenuMusic();
    m_pAmbientSound->StartSounds();
    g_pAppManager->GetClientExoApp()->StopLoadMusic();
}
// PC 0x00650DE0 GOG 0x00650C90 Xbox 0x000314F0
BOOL CSWCArea::SetWeather(unsigned char nWeather, float fStrength)
{

    char* const sRainModel = "fx_rain";
    char* const sSnowModel = "fx_snow";
    char* const sLightningModel = "fx_lightning01";
    char* const sWeatherObject = "weather";
    char* const sLightningObject = "weatherlight";
    CExoString sAnimation;
    float fTime;
    float fLength;

    if (fStrength != 0.0f)
    {
        if (m_nWeatherType != nWeather)
        {
            for (unsigned char i = 0; i < 6; i++)
            {
                if (m_apWeatherEffects[i] != NULL)
                {
                    delete m_apWeatherEffects[i];
                    m_apWeatherEffects[i] = NULL;
                }
            }
            switch (nWeather)
            {
            case WEATHER_CLEAR:
                break;
            case WEATHER_RAIN:
                if (m_nChanceRain > 0)
                {
                    for (unsigned char i = 0; i < 6; i++)
                    {
                        m_apWeatherEffects[i] =
                            NewCAurObject(sRainModel, sWeatherObject, NULL,
                                          NULL);
                        if (m_apWeatherEffects[i] == NULL)
                        {
                            return FALSE;
                        }
                        m_apWeatherEffects[i]->SetEmitterAsWeather(true);
                    }
                }
                break;
            case WEATHER_SNOW:
                for (unsigned char i = 0; i < 6; i++)
                {
                    m_apWeatherEffects[i] =
                        NewCAurObject(sSnowModel, sWeatherObject, NULL, NULL);
                    if (m_apWeatherEffects[i] == NULL)
                    {
                        return FALSE;
                    }
                    m_apWeatherEffects[i]->SetEmitterAsWeather(true);
                }
                break;
            default:
                return FALSE;
            }
            for (unsigned char i = 0; i < 6; i++)
            {
                if (m_apWeatherEffects[i] != NULL)
                {
                    m_apWeatherEffects[i]->AttachToScene((Scene*)m_pScene);
                }
            }
            m_nWeatherType = nWeather;
        }
        if (m_nChanceLightning > 0)
        {
            if (m_pLightningEffect != NULL)
            {
                delete m_pLightningEffect;
                m_pLightningEffect = NULL;
            }
            switch (m_nWeatherType)
            {
            case WEATHER_RAIN:
                m_pLightningEffect = NewCAurObject(
                    sLightningModel, sLightningObject, NULL, NULL);
                break;
            case WEATHER_SNOW:
                m_pLightningEffect = NewCAurObject(
                    sLightningModel, sLightningObject, NULL, NULL);
                break;
            default:
                return FALSE;
            }
            if (m_pLightningEffect != NULL)
            {
                m_pLightningEffect->AttachToScene(m_pScene);
            }
        }
        else if (m_pLightningEffect != NULL)
        {
            delete m_pLightningEffect;
            m_pLightningEffect = NULL;
        }
    }
    else
    {
        for (unsigned char i = 0; i < 6; i++)
        {
            if (m_apWeatherEffects[i] != NULL)
            {
                delete m_apWeatherEffects[i];
                m_apWeatherEffects[i] = NULL;
            }
        }
        if (m_pLightningEffect != NULL)
        {
            delete m_pLightningEffect;
            m_pLightningEffect = NULL;
        }
        m_nWeatherType = WEATHER_CLEAR;
    }
    switch (nWeather)
    {
    case WEATHER_RAIN:
        sAnimation = "rain";
        break;
    case WEATHER_SNOW:
        sAnimation = "snow";
        break;
    }
    for (unsigned char i = 0; i < 6; i++)
    {
        if (m_apWeatherEffects[i] != NULL)
        {
            m_apWeatherEffects[i]->PlayAnimation(sAnimation.CStr(), 0.0f,
                                                 Gob::ANIMATION_FLAG_STOP,
                                                 0.0f);
            m_apWeatherEffects[i]->PlayAnimation(sAnimation.CStr(),
                                                 fStrength * 0.01f, 0, 0.0f);
            m_apWeatherEffects[i]->GetAnimation(sAnimation.CStr(),
                                                &fTime, &fLength);
            m_apWeatherEffects[i]->AnimateExternal(fLength);
            m_apWeatherEffects[i]->PlayAnimation(sAnimation.CStr(), 0.0f, 0,
                                                 0.0f);
        }
    }
    return TRUE;
}
// PC 0x006510F0 GOG 0x00650FA0 Xbox 0x000317E0
BOOL CSWCArea::SetFogColor(const Vector& vColor)
{
    if (m_pScene == NULL)
    {
        return FALSE;
    }
    m_pScene->SetFogColor(vColor);
    CExoString sColor;
    sColor.Format("%f %f %f", vColor.m_fX, vColor.m_fY, vColor.m_fZ);
    SetClearColor(sColor.CStr());
    m_vFogColor = vColor;
    return TRUE;
}
// PC 0x006511C0 GOG 0x00651070 Xbox 0x00031870
BOOL CSWCArea::SetGlobalLightDiffuse(int nLight, Vector vColor)
{
    char szCommand[128];

    if (m_pShadowLight == NULL)
    {
        return FALSE;
    }
    if (nLight == 0)
    {
        m_pShadowLight->AttachToScene(NULL);
    }
    else
    {
        sprintf(szCommand, "sun gidy_sun_diff color %f %f %f", vColor.m_fX,
                vColor.m_fY, vColor.m_fZ);
        AurControlPart(szCommand);
    }
    return TRUE;
}
// PC 0x00651250 GOG 0x00651100 Xbox 0x00031920
BOOL CSWCArea::SetGlobalLightAmbient(int nLight, Vector vColor)
{
    char szCommand[128];

    if (m_pScene == NULL)
    {
        return FALSE;
    }
    sprintf(szCommand, "sun gidy_sun_amb color %f %f %f", vColor.m_fX,
            vColor.m_fY, vColor.m_fZ);
    AurControlPart(szCommand);
    return TRUE;
}
// PC 0x006512C0 GOG 0x00651170 Xbox 0x000319B0
BOOL CSWCArea::SetWind(unsigned char nWind)
{
    float fMaximumDeviation = 0.0f;
    float fVariation = 0.0f;
    Vector vDirection(1.0f, 1.0f, 0.0f);
    vDirection = normalize(vDirection);
    BOOL bWind = FALSE;
    float fStrength;

    switch (nWind)
    {
    case WIND_NONE:
        break;
    case WIND_LIGHT:
        bWind = TRUE;
        fStrength = 1.0f;
        fMaximumDeviation = 100.0f;
        fVariation = 3.0f;
        break;
    case WIND_HEAVY:
        bWind = TRUE;
        fStrength = 2.0f;
        fMaximumDeviation = 150.0f;
        fVariation = 5.0f;
        break;
    default:
        return FALSE;
    }
    AurSetGlobalWind(vDirection * (bWind ? fStrength : 0.0f));
    AurSetGlobalWindVariation(fMaximumDeviation, fVariation);
    m_nWind = nWind;
    return TRUE;
}

// PC 0x006513D0 GOG 0x00651280 Xbox 0x00031AE0
int CSWCArea::ClearLineOfSightOneWay(Vector vStart, Vector vEnd, Vector* pHit)
{
    return 1;
}

// Dead code: not in the PC executable
void CSWCArea::UnhighlightAreaTransitions()
{
    for (int i = m_lstRenderTriggerIds.num - 1; i >= 0; i--)
    {
        CSWCTrigger* pTrigger =
            g_pAppManager->GetClientExoApp()->GetTriggerByGameObjectID(m_lstRenderTriggerIds[i]);
        if (pTrigger != NULL && !pTrigger->m_bTrap && pTrigger->m_bDisplayed)
        {
            if (!g_pAppManager->GetClientExoApp()->GetDebugMode())
            {
                pTrigger->DisplayTrigger(FALSE);
            }
            continue;
        }

        CSWCDoor* pDoor =
            g_pAppManager->GetClientExoApp()->GetDoorByGameObjectID(m_lstRenderTriggerIds[i]);
        if (pDoor != NULL)
        {
            pDoor->GetAnimationBase()->SetOverlayAnimation(DOOR_ANIMATION_TRANS, FALSE);
            if (pDoor->GetState() == CSWCDoor::DOOR_STATE_CLOSED)
            {
                pDoor->SetAnimation(DOOR_ANIMATION_CLOSED, 0, 0);
            }
            else if (pDoor->GetState() == CSWCDoor::DOOR_STATE_OPEN1)
            {
                pDoor->SetAnimation(DOOR_ANIMATION_OPEN1, 0, 0);
            }
            else if (pDoor->GetState() == CSWCDoor::DOOR_STATE_OPEN2)
            {
                pDoor->SetAnimation(DOOR_ANIMATION_OPEN2, 0, 0);
            }
            else if (pDoor->GetState() == CSWCDoor::DOOR_STATE_DESTROYED)
            {
                pDoor->SetAnimation(DOOR_ANIMATION_DESTROYED, 0, 0);
            }
            m_lstRenderTriggerIds.Remove(pDoor->GetId());
        }
    }
}






// Dead code: not in the PC executable
void CSWCArea::ChangeTriggerDisplay(BOOL bDisplay)
{
    for (int i = m_lstRenderTriggerIds.num - 1; i >= 0; i--)
    {
        CSWCTrigger* pTrigger =
            g_pAppManager->m_pClientExoApp->GetTriggerByGameObjectID(
                m_lstRenderTriggerIds.element[i]);
        if (pTrigger != NULL && !pTrigger->m_bAreaTransition &&
            !pTrigger->m_bTrap)
        {
            pTrigger->DisplayTrigger(bDisplay);
        }
    }
}

// Dead code: not in the PC executable
void CSWCArea::DisplayAllTriggers(BOOL bDisplay)
{
    for (int i = m_lstRenderTriggerIds.num - 1; i >= 0; i--)
    {
        CSWCTrigger* pTrigger =
            g_pAppManager->m_pClientExoApp->GetTriggerByGameObjectID(
                m_lstRenderTriggerIds[i]);
        pTrigger->SpecialDisplayTrigger(bDisplay);
    }
}
// PC 0x006513E0 GOG 0x00651290 Xbox 0x00031AF0
void CSWCArea::StartWeather(unsigned char nWeather)
{
    m_nNewWeatherType = nWeather;
    m_nWeatherDuration = WEATHER_FADE_DURATION;
}
// PC 0x00651400 GOG 0x006512B0 Xbox 0x00031B10
void CSWCArea::StopWeather(unsigned char nWeather)
{
    m_nNewWeatherType = WEATHER_CLEAR;
    m_nWeatherDuration = WEATHER_FADE_DURATION;
}
// PC 0x00651420 GOG 0x006512D0 Xbox 0x00031B30
void CSWCArea::SetLightningDone()
{
    shadowalpha = g_fOldShadowAlpha;
    int nRandom = rand();
    m_fLightningTimer = (nRandom % LIGHTNING_DELAY_RANGE) * 0.001f + 5.0f;
    if (m_pLightningEffect != NULL)
    {
        m_pLightningEffect->AttachToScene(NULL);
    }
}
// PC 0x00651470 GOG 0x00651320 Xbox 0x00031BD0
void CSWCArea::UpdateShadowingLights()
{
    if (m_pShadowLight != NULL)
    {
        CSWCCreature* pCreature =
            g_pAppManager->GetClientExoApp()->GetPlayerCreature();
        if (pCreature != NULL)
        {
            pCreature->GetCreatureLight(TRUE);
        }
    }
}
// PC 0x006514A0 GOG 0x00651350 Xbox 0x00031C00
BOOL CSWCArea::GetIsDark()
{
    if (m_pScene == NULL)
    {
        return FALSE;
    }
    CSWCCreature* pCreature =
        g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    if (pCreature != NULL)
    {
        pCreature->GetCreatureLight(FALSE);
    }
    Vector vLight(1.0f, 1.0f, 1.0f);
    float fLightSquared = vLight.m_fX * vLight.m_fX +
                          vLight.m_fY * vLight.m_fY +
                          vLight.m_fZ * vLight.m_fZ;
    float fDark = darkvaluemultiplier * 1.732;
    BOOL bIsDark;
    if (fLightSquared <= fDark * fDark)
    {
        bIsDark = TRUE;
    }
    else
    {
        float fBright = lightvaluemultiplier * 1.732;
        if (fLightSquared >= fBright * fBright)
        {
            bIsDark = FALSE;
        }
        else
        {
            bIsDark = m_bIsDark;
        }
    }
    m_bIsDark = bIsDark;
    return bIsDark;
}
// PC 0x00651540 GOG 0x006513F0 Xbox 0x001500F0
BOOL CSWCArea::GetObjectsAtPositionVisible(const Vector& vPosition)
{
    return TRUE;
}
// PC 0x00651550 GOG 0x00651400 Xbox 0x00031D00
CSWCRoom* CSWCArea::GetRoom(int nRoom)
{
    CSWCRoom* pRoom = NULL;
    if (nRoom != -1)
    {
        pRoom = &m_pRooms[nRoom];
    }
    return pRoom;
}
// PC 0x00651570 GOG 0x00651420 Xbox 0x00031D20
CSWCRoom* CSWCArea::GetRoom(const CExoString& sRoomName)
{
    CSWCRoom* pRoom = NULL;
    for (int i = 0; i < m_nRoomCount; i++)
    {
        CSWCRoom* pCurrentRoom = &m_pRooms[i];
        CResRef cResRef = pCurrentRoom->m_cResRef;
        CExoString sResRef;
        cResRef.CopyToString(sResRef);
        if (sRoomName.CompareNoCase(sResRef.CStr()))
        {
            pRoom = &m_pRooms[i];
            break;
        }
    }
    return pRoom;
}
// PC 0x006518D0 GOG 0x00651780 Xbox 0x000320F0
BOOL CSWCArea::SetFog(float fNear, float fFar, const Vector& vColor)
{
    if (NWCAREA_DEBUG)
    {
        EXOLOG("CSWCArea::SetFog() server area %p\n", GetServerArea());
    }
    if (m_pScene == NULL)
    {
        return FALSE;
    }
    m_pScene->SetFogRange(fNear, fFar);
    m_fFogNear = fNear;
    m_fFogFar = fFar;
    SetFogColor(vColor);
    return TRUE;
}
// PC 0x00651920 GOG 0x006517D0 Xbox 0x00032140
void CSWCArea::SetAsDay()
{
    if (NWCAREA_DEBUG)
    {
        EXOLOG("CSWCArea::SetAsDay() server area %p\n", GetServerArea());
    }
    if (!m_bDayNightCycle && m_bIsNight)
    {
        SetAsNight();
        return;
    }
    projectionalpha = 0.05f;
    shadowalpha = m_nShadowOpacity * 0.01f;
    m_bLightingChanged = TRUE;
    m_bDawning = FALSE;
    m_bDusking = FALSE;
    m_bIsNight = FALSE;
    SetFog(m_fSunFogNear, m_fSunFogFar, m_vSunFogColor);
    SetGlobalLightAmbient(1, m_vSunAmbientColor);
    SetGlobalLightDiffuse(1, m_vSunDiffuseColor);
    UpdateShadowingLights();
}
// PC 0x00651A20 GOG 0x006518D0 Xbox 0x00032240
void CSWCArea::SetAsNight()
{
    if (!m_bDayNightCycle && !m_bIsNight)
    {
        SetAsDay();
        return;
    }
    projectionalpha = 0.0f;
    shadowalpha = m_nShadowOpacity * 0.01f;
    m_bLightingChanged = TRUE;
    m_bDawning = FALSE;
    m_bDusking = FALSE;
    m_bIsNight = TRUE;
    SetFog(m_fMoonFogNear, m_fMoonFogFar, m_vMoonFogColor);
    SetGlobalLightAmbient(1, m_vMoonAmbientColor);
    SetGlobalLightDiffuse(1, m_vMoonDiffuseColor);
    UpdateShadowingLights();
}
// PC 0x00651B20 GOG 0x006519D0 Xbox 0x00032340
CSWCMapPin* CSWCArea::GetMapPin(OBJECT_ID nReference, int nType)
{
    if (NWCAREA_DEBUG)
    {
        EXOLOG("CSWCArea::GetMapPin() server area %p\n", GetServerArea());
    }
    int nCount = m_lstMapPins.num;
    for (int i = 0; i < nCount; i++)
    {
        CSWCMapPin* pMapPin = m_lstMapPins[i];
        if (pMapPin != NULL && pMapPin->m_nReference == nReference &&
            pMapPin->m_nType == nType)
        {
            return pMapPin;
        }
    }
    return NULL;
}

// Dead code: not in the PC executable
void CSWCArea::RemoveMapPin(OBJECT_ID nReference)
{
    int nCount = m_lstMapPins.num;
    for (int i = 0; i < nCount; i++)
    {
        CSWCMapPin* pMapPin = m_lstMapPins[i];
        if (pMapPin->m_nReference == nReference &&
            pMapPin->m_nType == CSWCMapPin::PIN_TYPE_REFERENCE_NUMBER)
        {
            m_lstMapPins.DelIndex(i);
            delete pMapPin;
        }
    }
}

// Dead code: not in the PC executable
void CSWCArea::AddCAurObjectToHitCheckIgnoreList(CAurObject* pObject)
{
    CExoLinkedListNode* pPosition = m_lstHitCheckIgnoreObjects.GetHeadPos();
    CAurObject* pCurrent = m_lstHitCheckIgnoreObjects.GetAtPos(pPosition);
    while (pCurrent != pObject && pPosition != NULL)
    {
        pCurrent = m_lstHitCheckIgnoreObjects.GetNext(pPosition);
    }
    if (pCurrent == NULL)
    {
        m_lstHitCheckIgnoreObjects.AddTail(pObject);
    }
}
// PC 0x00651B70 GOG 0x00651A20 Xbox 0x00032390
void CSWCArea::UpdateSoundObjectsTimeOfDay()
{
    if (NWCAREA_DEBUG)
    {
        EXOLOG("CSWCArea::UpdateSoundObjectsTimeOfDay() server area %p\n", GetServerArea());
    }
    int nCount = m_lstSoundObjectIds.num;
    for (int i = 0; i < nCount; i++)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCSoundObject* pSoundObject =
            pClientExoApp->GetSoundObjectByGameObjectID(
                m_lstSoundObjectIds[i]);
        if (pSoundObject != NULL)
        {
            pSoundObject->UpdateTimeOfDay();
        }
    }
}
// PC 0x00651BB0 GOG 0x00651A60 Xbox 0x000323D0
void CSWCArea::RemovePlaceableObjectLight(OBJECT_ID oidPlaceable, BOOL bFlag)
{
    int nCount = m_lstPlaceableLights.num;
    for (int i = 0; i < nCount; i++)
    {
        CSWCPlaceableObjectLight* pLight = m_lstPlaceableLights[i];
        if (pLight != NULL && pLight->m_oidPlaceable == oidPlaceable)
        {
            if (bFlag)
            {
                CAurObject* pGob = m_lstPlaceableLights[i]->m_pLight;
                if (pGob != NULL)
                {
                    delete pGob;
                }
            }
            delete m_lstPlaceableLights[i];
            m_lstPlaceableLights.DelIndex(i);
            return;
        }
    }
}
// PC 0x00651C50 GOG 0x00651B00 Xbox 0x00032470
CAurObject* CSWCArea::GetPlaceableObjectLight(OBJECT_ID oidPlaceable)
{
    if (NWCAREA_DEBUG)
    {
        EXOLOG("CSWCArea::GetPlaceableObjectLight() server area %p\n", GetServerArea());
    }
    int nCount = m_lstPlaceableLights.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_lstPlaceableLights[i] != NULL &&
            m_lstPlaceableLights[i]->m_oidPlaceable == oidPlaceable)
        {
            return m_lstPlaceableLights[i]->m_pLight;
        }
    }
    return NULL;
}
// PC 0x00651CA0 GOG 0x00651B50 Xbox 0x000324C0
void CSWCArea::HiliteAreaObjects(BOOL bHilite)
{
    if (NWCAREA_DEBUG)
    {
        EXOLOG("CSWCArea::HiliteAreaObjects() server area %p\n", GetServerArea());
    }
    for (int i = 0; i < m_lstObjectIds.num; i++)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CGameObject* pGameObject =
            pClientExoApp->GetGameObject(m_lstObjectIds[i]);
        if (pGameObject == NULL)
        {
            continue;
        }
        CSWCObject* pObject = pGameObject->AsSWCObject();
        if (pObject == NULL || pObject->m_nFadeState == 0)
        {
            continue;
        }
        switch (pObject->m_nObjectType)
        {
        case SW_OBJECT_TYPE_CREATURE:
        {
            CSWCCreature* pCreature = pObject->AsSWCCreature();
            if (bHilite)
            {
                if (pCreature ==
                    g_pAppManager->GetClientExoApp()->GetPlayerCreature())
                {
                    pObject->Hilite(Vector(1.0f, 1.0f, 1.0f), 2, 0.0f, TRUE);
                }
                else if (pCreature->m_nReputationToPlayer == 1)
                {
                    pObject->Hilite(Vector(0.3f, 1.0f, 0.3f), 2, 0.0f, TRUE);
                }
                else if (pCreature->m_nReputationToPlayer == 0)
                {
                    pObject->Hilite(Vector(0.4f, 0.4f, 1.0f), 2, 0.0f, TRUE);
                }
                else
                {
                    pObject->Hilite(Vector(1.0f, 0.1f, 0.1f), 2, 0.0f, TRUE);
                }
            }
            else
            {
                pCreature->SetPopUpBubbleDecayTime(0.0f);
                pObject->UnHilite(2);
            }
            break;
        }
        case SW_OBJECT_TYPE_ITEM:
            if (bHilite)
            {
                pObject->Hilite(Vector(0.3f, 1.0f, 1.0f), 2, 0.0f, TRUE);
            }
            else
            {
                pObject->UnHilite(2);
            }
            break;
        case SW_OBJECT_TYPE_DOOR:
            if (bHilite)
            {
                pObject->Hilite(Vector(0.3f, 1.0f, 1.0f), 2, 0.0f, TRUE);
            }
            else
            {
                pObject->UnHilite(2);
            }
            break;
        case SW_OBJECT_TYPE_PLACEABLE:
            if (bHilite)
            {
                pObject->Hilite(Vector(0.3f, 1.0f, 1.0f), 2, 0.0f, TRUE);
            }
            else
            {
                pObject->UnHilite(2);
            }
            break;
        }
    }
}
// PC 0x00651EB0 GOG 0x00651D60
CSWMiniGame* CSWCArea::RestartMiniGame()
{
    if (m_pMiniGame != NULL)
    {
        CSWMiniGame* pMiniGame = new CSWMiniGame(this);
        int nTracks = m_pMiniGame->m_lstTracks.num;
        for (int i = 0; i < nTracks; i++)
        {
            SWMGTrackInfo* pTrack = m_pMiniGame->GetProtoTrack(i);
            pMiniGame->AddTrack(pTrack->m_cResRef, pTrack->m_vPosition);
        }
        int nObstacles = m_pMiniGame->m_lstObstacleIds.num;
        for (int j = 0; j < nObstacles; j++)
        {
            CSWMGObstacle* pObstacle = m_pMiniGame->GetObstacle(j);
            CAurObject* pModel = (CAurObject*)pObstacle->m_pModel;
            CResRef cModel(pModel->GetModelName());
            pMiniGame->AddObstacle(cModel, pModel->GetPosition());
        }
        if (!pMiniGame->Load())
        {
            return NULL;
        }
        pMiniGame->SetCamera(m_pMiniGame->m_pCam);
        delete m_pMiniGame;
        m_pMiniGame = pMiniGame;
        m_pMiniGame->Go();
    }
    return m_pMiniGame;
}
// PC 0x00652000 GOG 0x00651EB0 Xbox 0x00032710
CSWCRoom* CSWCArea::GetRoom(const Vector& vPosition)
{
    CSWCRoom* pRoom = NULL;
    int nRoom = GetRoomIndex(vPosition, FALSE);
    if (nRoom != -1)
    {
        pRoom = &m_pRooms[nRoom];
    }
    return pRoom;
}
// PC 0x00651670 GOG 0x00651520 Xbox 0x00031E00
int CSWCArea::GetRoomIndex(const Vector& vPosition, BOOL bAllMaterials)
{
    CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
    return pServerExoApp->GetRoomIndex(m_cAreaResRef, vPosition, bAllMaterials);
}
// PC 0x006516A0 GOG 0x00651550 Xbox 0x00031E30
CSWSArea* CSWCArea::GetServerArea()
{
    if (m_pServerArea == NULL)
    {
        CServerExoApp* pServerExoApp = g_pAppManager->m_pServerExoApp;
        OBJECT_ID nServerId = m_nId;
        nServerId = pServerExoApp->ClientToServerObjectId(nServerId);
        m_pServerArea = pServerExoApp->GetAreaByGameObjectID(nServerId);
        if (m_pServerArea != NULL)
        {
            m_pServerArea->AttachmentFromClientArea(this);
        }
    }
    return m_pServerArea;
}
// PC 0x006516F0 GOG 0x006515A0 Xbox 0x00031E80
void CSWCArea::AttachmentFromServerArea(CSWSArea* pArea)
{
    m_pServerArea = pArea;
}
// PC 0x00651700 GOG 0x006515B0 Xbox 0x00031E90
void CSWCArea::DetachFromServerArea()
{
    m_pServerArea = NULL;
}
// PC 0x00651710 GOG 0x006515C0 Xbox 0x00031EA0
void CSWCArea::AddCorpse(OBJECT_ID oidCorpse)
{
    m_anCorpseObjectIds[m_nCorpseWriteIndex] = oidCorpse;
    m_nCorpseWriteIndex++;
    if (m_nCorpseWriteIndex >= 4)
    {
        m_nCorpseWriteIndex = 0;
    }
    if (m_nCorpseReadIndex == m_nCorpseWriteIndex)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature = pClientExoApp->GetCreatureByGameObjectID(
            m_anCorpseObjectIds[m_nCorpseReadIndex]);
        if (pCreature != NULL)
        {
            OBJECT_ID oidParent = pCreature->m_oidParentCorpse;
            CClientExoApp* pApp = g_pAppManager->GetClientExoApp();
            CSWCPlaceable* pPlaceable =
                pApp->GetPlaceableByGameObjectID(oidParent);
            if (pPlaceable != NULL)
            {
                CSWSPlaceable* pServerPlaceable =
                    pPlaceable->GetServerPlaceable();
                if (pServerPlaceable != NULL)
                {
                    pServerPlaceable->m_bIsBodyBagVisible = TRUE;
                }
                pPlaceable->SetDesiredFadeState(CSWCObject::FADE_STATE_VISIBLE, FALSE, 0, 0);
            }
            pCreature->SetFadeState(CSWCObject::FADE_STATE_VISIBLE);
            pCreature->SetDesiredFadeState(CSWCObject::FADE_STATE_HIDDEN, TRUE, 0xAFC8, 0x3E8);
            pCreature->m_bFadeLocked = TRUE;
        }
        m_anCorpseObjectIds[m_nCorpseReadIndex] = OBJECT_INVALID;
        m_nCorpseReadIndex++;
        if (m_nCorpseReadIndex >= 4)
        {
            m_nCorpseReadIndex = 0;
        }
    }
}
// PC 0x00651810 GOG 0x006516C0 Xbox 0x00031FA0
BOOL CSWCArea::ParentCorpseExists(OBJECT_ID oidParent)
{
    for (unsigned char i = 0; i < 4; i++)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pClientExoApp->GetCreatureByGameObjectID(m_anCorpseObjectIds[i]);
        if (pCreature != NULL && pCreature->m_oidParentCorpse == oidParent)
        {
            return TRUE;
        }
    }
    return FALSE;
}
// PC 0x00652040 GOG 0x00651EF0
void CSWCArea::ForceBrightSunAndMoon()
{
    Vector vBlack(0.0f, 0.0f, 0.0f);
    m_vMoonAmbientColor = vBlack;
    m_vSunAmbientColor = vBlack;
    Vector vWhite(1.0f, 1.0f, 1.0f);
    m_vMoonDiffuseColor = vWhite;
    m_vSunDiffuseColor = vWhite;
    m_bSunFogOn = 0;
    if (m_bIsNight)
    {
        SetAsNight();
    }
    else
    {
        SetAsDay();
    }
}
// PC 0x006520F0 GOG 0x00651FA0 Xbox 0x000327D0
CSWCArea::CSWCArea()
    : CGameObject(CGameObject::OBJECT_TYPE_AREA, OBJECT_INVALID)
{
    m_sAreaName = "";
    m_pScene = NULL;
    m_pShadowLight = NULL;
    for (unsigned char i = 0; i < 6; i++)
    {
        m_apWeatherEffects[i] = NULL;
    }
    InitializeStaticObjects();
    m_pLightningEffect = NULL;
    m_vMoonAmbientColor = Vector();
    m_vMoonDiffuseColor = Vector();
    m_vMoonFogColor = Vector();
    m_vSunAmbientColor = Vector();
    m_vSunDiffuseColor = Vector();
    m_vSunFogColor = Vector();
    m_bDawning = FALSE;
    m_bDusking = FALSE;
    m_bIsNight = FALSE;
    m_vDynAmbientColor = Vector();
    m_bDayNightTransitionStarted = FALSE;
    m_bLightingChanged = TRUE;
    m_pAmbientSound = new CSWCAmbientSound(this);
    m_fLightningTimer = 0.0f;
    m_fLightningFlashTime = 0.0f;
    m_fLightningFlashCount = 0.0f;
    m_nWeatherDuration = 0;
    m_nWeatherType = WEATHER_CLEAR;
    m_nNewWeatherType = WEATHER_CLEAR;
    m_fWeatherStrength = 0.0f;
    m_fWindGustTimer = 0.0f;
    unsigned long nDay;
    unsigned long nTime;
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(&nDay, &nTime);
    m_nCalendarDay = nDay;
    m_nTimeOfDay = nTime;
    m_fHitCheckIgnoreTimer = 0.0f;
    m_bLightCountChanged = FALSE;
    m_bIsDark = FALSE;
    m_pAreaGrid = NULL;
    m_nGridX = GRID_COORDINATE_INVALID;
    m_nGridY = GRID_COORDINATE_INVALID;
    m_nGridZ = GRID_COORDINATE_INVALID;
    m_nGridCellCount = 0;
    m_nRoomCount = 0;
    m_pRooms = NULL;
    m_pMiniGame = NULL;
    m_nCorpseReadIndex = 0;
    m_nCorpseWriteIndex = 1;
    m_pServerArea = NULL;
}
// PC 0x00653610 GOG 0x006534C0 Xbox 0x00033E60
void CSWCArea::ClearTilePathNodes()
{
    m_lstTilePathNodeIds.SetSize(0);
    m_lstTilePathNodes.SetSize(0);
}
// PC 0x00653670 GOG 0x00653520 Xbox 0x00033EC0
BOOL CSWCArea::LoadArea(CAurCamera* pCamera, CGuiAreaLoadscreen* pLoadScreen,
                        BOOL bLoad)
{
    CSWCMessage* pMessage = g_pAppManager->GetClientExoApp()->GetSWCMessage();
    if (pMessage == NULL)
        return FALSE;

    m_nId = pMessage->ReadOBJECTIDClient();
    CResRef cArea;
    cArea = pMessage->ReadCResRef();
    m_cAreaResRef = cArea;
    m_sAreaName = pMessage->ReadCExoLocStringClient(CResRef(), NULL);
    m_nID = pMessage->ReadINT();
    m_nCreatorID = pMessage->ReadINT();
    m_nVersion = pMessage->ReadINT();
    m_nFlags = pMessage->ReadINT();
    m_nCameraStyle = pMessage->ReadINT();
    m_cDefaultEnvMap = pMessage->ReadCResRef();
    if (pMessage->ReadBYTE(8))
    {
        m_pMiniGame = new CSWMiniGame(this);
        AurDisableInterleavedAnimations();
    }
    else
        AurEnableInterleavedAnimations();

    m_nMoonAmbientColor = pMessage->ReadDWORD();
    m_nMoonDiffuseColor = pMessage->ReadDWORD();
    m_bMoonFogOn = pMessage->ReadBYTE(8);
    m_nMoonFogColor = pMessage->ReadDWORD();
    m_fMoonFogNear = pMessage->ReadFLOAT();
    m_fMoonFogFar = pMessage->ReadFLOAT();
    m_bMoonShadows = pMessage->ReadBOOL();
    m_nSunAmbientColor = pMessage->ReadDWORD();
    m_nSunDiffuseColor = pMessage->ReadDWORD();
    m_bSunFogOn = pMessage->ReadBYTE(8);
    m_nSunFogColor = pMessage->ReadDWORD();
    m_fSunFogNear = pMessage->ReadFLOAT();
    m_fSunFogFar = pMessage->ReadFLOAT();
    m_bSunShadows = pMessage->ReadBOOL();
    m_bDayNightCycle = pMessage->ReadBYTE(8);
    m_bIsNight = pMessage->ReadBYTE(8);
    m_nDynAmbientColor = pMessage->ReadDWORD();
    m_bNoRest = pMessage->ReadBYTE(8);
    m_nShadowOpacity = pMessage->ReadBYTE(8);
    m_pAmbientSound->LoadFromMessage(pMessage);

    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    unsigned char nTimeState = pMessage->ReadBYTE(8);
    unsigned long nTime = pMessage->ReadINT();
    int nHour = pMessage->ReadBYTE(8);
    int nDay = pMessage->ReadBYTE(8);
    int nMonth = pMessage->ReadBYTE(8);
    int nYear = pMessage->ReadINT();
    unsigned char nDawnHour = pMessage->ReadBYTE(8);
    unsigned char nDuskHour = pMessage->ReadBYTE(8);

    m_cGrassTexName = pMessage->ReadCResRef();
    m_fGrassDensity = pMessage->ReadFLOAT();
    m_fGrassQuadSize = pMessage->ReadFLOAT();
    m_nGrassDiffuse = pMessage->ReadDWORD();
    m_nGrassAmbient = pMessage->ReadDWORD();
    m_nGrassEmissive = pMessage->ReadDWORD();
    for (int nProbability = 0; nProbability < GRASS_PROB_COUNT; nProbability++)
        m_fGrassProbability[nProbability] = pMessage->ReadFLOAT();

    CAurGrassInfo grassInfo;
    m_cGrassTexName.CopyToString(grassInfo.m_szTextureName);
    grassInfo.m_fDensity = m_fGrassDensity;
    grassInfo.m_fQuadSize = m_fGrassQuadSize;
    grassInfo.m_vAmbient.m_fX = (m_nGrassAmbient & 0xFF) / 255.0f;
    grassInfo.m_vAmbient.m_fY = ((m_nGrassAmbient >> 8) & 0xFF) / 255.0f;
    grassInfo.m_vAmbient.m_fZ = ((m_nGrassAmbient >> 16) & 0xFF) / 255.0f;
    grassInfo.m_vDiffuse.m_fX = (m_nGrassDiffuse & 0xFF) / 255.0f;
    grassInfo.m_vDiffuse.m_fY = ((m_nGrassDiffuse >> 8) & 0xFF) / 255.0f;
    grassInfo.m_vDiffuse.m_fZ = ((m_nGrassDiffuse >> 16) & 0xFF) / 255.0f;
    grassInfo.m_vEmissive.m_fX = (m_nGrassEmissive & 0xFF) / 255.0f;
    grassInfo.m_vEmissive.m_fY = ((m_nGrassEmissive >> 8) & 0xFF) / 255.0f;
    grassInfo.m_vEmissive.m_fZ = ((m_nGrassEmissive >> 16) & 0xFF) / 255.0f;
    memcpy(grassInfo.m_afProbability, m_fGrassProbability, sizeof(m_fGrassProbability));
    BOOL bGrass;
    for (int nMaterial = 0; nMaterial < 32; nMaterial++)
    {
        {
            CExoString sColumn("Grass");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pSurfaceMaterial = p2DArrays->m_pSurfaceMaterial;
            pSurfaceMaterial->GetINTEntry(nMaterial, sColumn, &bGrass);
        }
        if (bGrass)
            AurGrassAddInfo(nMaterial, grassInfo);
    }
    m_nChanceLightning = pMessage->ReadBYTE(8);
    m_nWind = pMessage->ReadBYTE(8);
    unsigned char nWeather = pMessage->ReadBYTE(8);
    BOOL bWeather = pMessage->ReadBOOL();
    unsigned char nChanceRain = pMessage->ReadBYTE(8);
    m_fAlphaTest = pMessage->ReadFLOAT();

    CExoString* pasRoomNames = NULL;
    int* panEnvAudio = NULL;
    float* pafAmbientScale = NULL;
    int nAudioRooms = pMessage->ReadINT();
    if (nAudioRooms)
    {
        pasRoomNames = new CExoString[nAudioRooms];
        panEnvAudio = new int[nAudioRooms];
        pafAmbientScale = new float[nAudioRooms];
    }
    for (int nAudioRoom = 0; nAudioRoom < nAudioRooms; nAudioRoom++)
    {
        pasRoomNames[nAudioRoom] = pMessage->ReadCExoString();
        panEnvAudio[nAudioRoom] = pMessage->ReadINT();
        pafAmbientScale[nAudioRoom] = pMessage->ReadFLOAT();
    }
    int nPartSounds = pMessage->ReadINT();
    CExoString* pasSoundRooms = new CExoString[nPartSounds];
    BOOL* pabLooping = new int[nPartSounds];
    CExoString* pasModelParts = new CExoString[nPartSounds];
    CExoString* pasOmenEvents = new CExoString[nPartSounds];
    CResRef* pacSounds = new CResRef[nPartSounds];
    int i;
    for (i = 0; i < nPartSounds; i++)
    {
        pasSoundRooms[i] = pMessage->ReadCExoString();
        pabLooping[i] = pMessage->ReadBOOL();
        pasModelParts[i] = pMessage->ReadCExoString();
        pasOmenEvents[i] = pMessage->ReadCExoString();
        pacSounds[i] = pMessage->ReadCResRef();
    }
    pMessage->ReadINT();
    m_nWidth = pMessage->ReadINT();
    m_nHeight = pMessage->ReadINT();
    if (pMessage->MessageReadOverflow(1))
        return FALSE;

    if (bWeather)
        StartWeather(nWeather);
    else
        StartWeather(WEATHER_CLEAR);
    m_nChanceRain = nChanceRain;
    m_pScene = NewCAurScene("mainscene");
    if (m_pScene == NULL)
        return FALSE;
    m_pScene->InitBSP(m_nWidth, m_nHeight, 5, true, 10.0f);
    CLYT* pLayout = new CLYT;
    pLayout->LoadLayout(m_cAreaResRef);
    m_nRoomCount = pLayout->GetRoomCount();
    if (m_nRoomCount)
        m_pRooms = new CSWCRoom[m_nRoomCount];
    AurTextureMakeCurrent();
    RyanStartTextureSize = usedtexturememory;
    RyanTotalLevelVertices = 0;
    RyanTotalLevelVertSize = 0;
    RyanStartParts = countpart;
    int nSceneRoom = 0;
    for (i = 0; i < m_nRoomCount; i++)
    {
        if (i % 5 == 0 || i == m_nRoomCount - 1)
        {
            CClientExoApp* pClient = g_pAppManager->GetClientExoApp();
            pClient->SetLoadBarProgress(
                (int)((float)pClient->GetLoadStep(3) +
                      ((float)pClient->GetLoadStep(1) +
                       ((float)pClient->GetLoadStep(0) +
                        (float)pClient->GetLoadStep(2) *
                            ((float)(i + 1) / (float)m_nRoomCount)))),
                TRUE);
            UpdateScreen(1.0f / 30.0f, FALSE, FALSE);
        }
        m_pRooms[i].SetRoomInfo(pLayout->GetRoomName(i),
                                   pLayout->GetRoomPosition(i));
        m_pRooms[i].SetRoomEnvAudioProps(nAudioRooms, pasRoomNames,
                                             panEnvAudio, pafAmbientScale);
        if (m_pRooms[i].m_bNoWalkMesh)
            m_pRooms[i].m_nRoomIndex = -1;
        else
            m_pRooms[i].m_nRoomIndex = nSceneRoom++;
        CAurObject* pRoom = m_pRooms[i].SpawnRoom(m_pScene);
        if (pRoom)
        {
            pRoom->PlayAnimation("animloop1", 1.0f,
                AnimRun::FLAG_CURRENT_ANIMATION_PENDING, 0.0f);
            pRoom->PlayAnimation("animloop2", 1.0f,
                AnimRun::FLAG_CURRENT_ANIMATION_PENDING, 0.0f);
            pRoom->PlayAnimation("animloop3", 1.0f,
                AnimRun::FLAG_CURRENT_ANIMATION_PENDING, 0.0f);
        }
        CSWCRoom* pCurrentRoom = &m_pRooms[i];
        CResRef cResRef = pCurrentRoom->m_cResRef;
        CExoString sRoom(cResRef.GetResRefStr());
        for (int nAttachSound = 0; nAttachSound < nPartSounds; nAttachSound++)
        {
            if (pasSoundRooms[nAttachSound] == sRoom && pRoom)
            {
                CAurObject* pSoundDummy = NewCAurObject("MGB_null",
                                                       "sounddummy", NULL, NULL);
                CAurPart* pPart = pRoom->GetPart(pasModelParts[nAttachSound].CStr());
                if (pPart)
                {
                    CSWBehaviorAttachSound* pBehavior =
                        new CSWBehaviorAttachSound(pSoundDummy, pRoom, pPart,
                            pacSounds[nAttachSound].GetResRefStr());
                    pSoundDummy->SetBehavior(pBehavior);
                    pSoundDummy->AttachToScene((Scene*)m_pScene);
                    pSoundDummy->EnableAlwaysRender();
                    if (!pasOmenEvents[nAttachSound].IsEmpty())
                        pRoom->RegisterCallBack(PlayRoomSoundEvent,
                            pasOmenEvents[nAttachSound].CStr(), pBehavior,
                            9999.0f, false);
                    else
                        pBehavior->PlaySoundA();
#ifndef _XBOX
                    m_lstRoomSounds.AddHead(pBehavior);
#endif
                }
            }
        }
    }
    delete[] pasSoundRooms;
    delete[] pabLooping;
    delete[] pasModelParts;
    delete[] pasOmenEvents;
    delete[] pacSounds;
    AurTextureMakeCurrent();
    RyanEndParts = countpart;
    RyanEndTextureSize = usedtexturememory;
    RyanLevelTextureSize = RyanEndTextureSize - RyanStartTextureSize;
    RyanLevelTotalParts = RyanEndParts - RyanStartParts;
    RyanLevelVertices = RyanTotalLevelVertices;
    RyanLevelVertSize = RyanTotalLevelVertSize;
    delete[] pasRoomNames;
    if (panEnvAudio)
        delete[] panEnvAudio;
    if (pafAmbientScale)
        delete[] pafAmbientScale;

    if (m_pMiniGame)
    {
        char szName[17];
        int nTracks = pLayout->GetTrackCount();
        if (nTracks > 0)
        {
            for (i = 0; i < nTracks; i++)
            {
                pLayout->GetTrackName(i).CopyToString(szName);
                m_pMiniGame->AddTrack(szName, pLayout->GetTrackPosition(i));
            }
        }
        int nObstacles = pLayout->GetObstacleCount();
        if (nObstacles > 0)
        {
            for (i = 0; i < nObstacles; i++)
            {
                pLayout->GetObstacleName(i).CopyToString(szName);
                m_pMiniGame->AddObstacle(szName,
                                         pLayout->GetObstaclePosition(i));
            }
        }
        if (!m_pMiniGame->Load())
        {
            delete pLayout;
            delete[] m_pRooms;
            m_pRooms = NULL;
            return FALSE;
        }
    }
    pLayout->UnloadLayout();
    delete pLayout;
    if (m_pScene->LoadVisibility(m_cAreaResRef.GetResRefStr()))
    {
        m_pScene->SetCurrentRoom(0);
        m_pScene->EnableVisibilityGraph();
    }
    else
        m_pScene->DisableVisibilityGraph();
    AurTextureSuspendUpdates();
    g_pAppManager->GetClientExoApp()->GetInGameGui();
    Vector vPosition;
    int nPins = pMessage->ReadINT();
    for (int nPin = 0; nPin < nPins; nPin++)
    {
        CSWCMapPin* pPin = new CSWCMapPin;
        pPin->m_nReference = pMessage->ReadOBJECTIDClient();
        vPosition.m_fX = pMessage->ReadFLOAT();
        vPosition.m_fY = pMessage->ReadFLOAT();
        vPosition.m_fZ = pMessage->ReadFLOAT();
        pPin->SetPosition(vPosition);
        pPin->m_bEnabled = pMessage->ReadBOOL();
        pPin->m_sText = pMessage->ReadCExoLocStringClient(CResRef(), NULL);
        pPin->m_nType = CSWCMapPin::PIN_TYPE_OBJECT_ID;
        AddMapPin(pPin);
    }
    int nReferencePins = pMessage->ReadINT();
    for (int nReferencePin = 0; nReferencePin < nReferencePins; nReferencePin++)
    {
        CSWCMapPin* pPin = new CSWCMapPin;
        pPin->m_nReference = pMessage->ReadINT();
        pPin->m_sText = pMessage->ReadCExoString();
        vPosition.m_fX = pMessage->ReadFLOAT();
        vPosition.m_fY = pMessage->ReadFLOAT();
        vPosition.m_fZ = pMessage->ReadFLOAT();
        pPin->SetPosition(vPosition);
        pPin->m_bEnabled = TRUE;
        pPin->m_nType = CSWCMapPin::PIN_TYPE_REFERENCE_NUMBER;
        AddMapPin(pPin);
    }
    CGameObjectArray* pObjects = g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    unsigned short nSoundObjects = pMessage->ReadWORD();
    for (unsigned short nSoundObject = 0; nSoundObject < nSoundObjects;
         nSoundObject++)
    {
        CSWCSoundObject* pSound = new CSWCSoundObject;
        pSound->LoadFromMessage(pMessage);
        pSound->AddToArea(this, pObjects);
    }
    OBJECT_ID oidPlaceable;
    int nAppearance;
    Vector vPlaceablePosition;
    Vector vPlaceableOrientation;
    unsigned short nLights = pMessage->ReadWORD();
    for (i = 0; i < nLights; i++)
    {
        oidPlaceable = pMessage->ReadOBJECTIDClient();
        nAppearance = pMessage->ReadINT();
        vPlaceablePosition.m_fX = pMessage->ReadFLOAT();
        vPlaceablePosition.m_fY = pMessage->ReadFLOAT();
        vPlaceablePosition.m_fZ = pMessage->ReadFLOAT();
        if (pMessage->MessageReadOverflow(1))
            break;
        AddPlaceableObjectLight(oidPlaceable, nAppearance, vPlaceablePosition);
    }
    unsigned short nStatics = pMessage->ReadWORD();
    for (i = 0; i < nStatics; i++)
    {
        oidPlaceable = pMessage->ReadOBJECTIDClient();
        nAppearance = pMessage->ReadINT();
        vPlaceablePosition.m_fX = pMessage->ReadFLOAT();
        vPlaceablePosition.m_fY = pMessage->ReadFLOAT();
        vPlaceablePosition.m_fZ = pMessage->ReadFLOAT();
        vPlaceableOrientation.m_fX = pMessage->ReadFLOAT();
        vPlaceableOrientation.m_fY = pMessage->ReadFLOAT();
        vPlaceableOrientation.m_fZ = pMessage->ReadFLOAT();
        if (pMessage->MessageReadOverflow(1))
            break;
        AddPlaceableObjectStatic(oidPlaceable, nAppearance,
                                 vPlaceablePosition, vPlaceableOrientation);
    }
    AurTextureResumeUpdates();
    if (pMessage->MessageReadOverflow(1) || pMessage->MessageReadUnderflow(1))
    {
        delete m_pScene;
        m_pScene = NULL;
        return FALSE;
    }
    m_pShadowLight = NewCAurObject("gidy_sun", "sun", NULL, NULL);
    if (!m_pShadowLight)
    {
        delete m_pScene;
        m_pScene = NULL;
        return FALSE;
    }
    m_pShadowLight->SetPosition(Vector(4000.0f, 4500.0f, 7000.0f));
    m_pShadowLight->AttachToScene(m_pScene);
    m_pScene->SetFog((unsigned char)m_bSunFogOn);
    projectionalpha = 0.05f;
    m_vMoonFogColor.m_fX = (m_nMoonFogColor & 0xFF) / 255.0f;
    m_vMoonFogColor.m_fY = ((m_nMoonFogColor >> 8) & 0xFF) / 255.0f;
    m_vMoonFogColor.m_fZ = ((m_nMoonFogColor >> 16) & 0xFF) / 255.0f;
    m_vMoonAmbientColor.m_fX = (m_nMoonAmbientColor & 0xFF) / 255.0f;
    m_vMoonAmbientColor.m_fY = ((m_nMoonAmbientColor >> 8) & 0xFF) / 255.0f;
    m_vMoonAmbientColor.m_fZ = ((m_nMoonAmbientColor >> 16) & 0xFF) / 255.0f;
    m_vMoonDiffuseColor.m_fX = (m_nMoonDiffuseColor & 0xFF) / 255.0f;
    m_vMoonDiffuseColor.m_fY = ((m_nMoonDiffuseColor >> 8) & 0xFF) / 255.0f;
    m_vMoonDiffuseColor.m_fZ = ((m_nMoonDiffuseColor >> 16) & 0xFF) / 255.0f;
    m_vSunFogColor.m_fX = (m_nSunFogColor & 0xFF) / 255.0f;
    m_vSunFogColor.m_fY = ((m_nSunFogColor >> 8) & 0xFF) / 255.0f;
    m_vSunFogColor.m_fZ = ((m_nSunFogColor >> 16) & 0xFF) / 255.0f;
    m_vSunAmbientColor.m_fX = (m_nSunAmbientColor & 0xFF) / 255.0f;
    m_vSunAmbientColor.m_fY = ((m_nSunAmbientColor >> 8) & 0xFF) / 255.0f;
    m_vSunAmbientColor.m_fZ = ((m_nSunAmbientColor >> 16) & 0xFF) / 255.0f;
    m_vSunDiffuseColor.m_fX = (m_nSunDiffuseColor & 0xFF) / 255.0f;
    m_vSunDiffuseColor.m_fY = ((m_nSunDiffuseColor >> 8) & 0xFF) / 255.0f;
    m_vSunDiffuseColor.m_fZ = ((m_nSunDiffuseColor >> 16) & 0xFF) / 255.0f;
    if (m_bIsNight)
        SetAsNight();
    else
        SetAsDay();
    m_vDynAmbientColor.m_fX = (m_nDynAmbientColor & 0xFF) / 255.0f;
    m_vDynAmbientColor.m_fY = ((m_nDynAmbientColor >> 8) & 0xFF) / 255.0f;
    m_vDynAmbientColor.m_fZ = ((m_nDynAmbientColor >> 16) & 0xFF) / 255.0f;
    m_pScene->SetAmbient(m_vDynAmbientColor);
    m_pScene->FinishSceneGeometry();
    m_pScene->ComputeStaticLighting();
    pCamera->AttachToScene(m_pScene);
    SetWind(m_nWind);
    pModule->SetTimeOfDayState(nTimeState, 0);
    pModule->m_fTimeOfDay = nTime * 0.001f;
    pModule->m_nTimeYear = nYear;
    pModule->m_nTimeMonth = nMonth;
    pModule->m_nTimeDay = nDay;
    pModule->m_nTimeHour = nHour;
    pModule->m_nDawnHour = nDawnHour;
    pModule->m_nDuskHour = nDuskHour;
    UpdateSoundObjectsTimeOfDay();
    m_pAmbientSound->UpdateTimeOfDay();
    {
        CClientOptions* pOptions = g_pAppManager->GetClientExoApp()->GetClientOptions();
        if (m_pScene)
        {
            int nFade;
            switch (pOptions->m_nHideFadeGeometryMode)
            {
            case 0: nFade = CAurScene::ENABLE_FADE; break;
            case 1: nFade = CAurScene::DISABLE_FADE; break;
            case 2: nFade = CAurScene::ALWAYS_FADE; break;
            }
            m_pScene->SetGeomFadeProperties(nFade);
        }
    }
    if (g_pAppManager->GetClientExoApp()->GetPlayerCreature())
        g_pAppManager->GetClientExoApp()->GetPlayerCreature()->RefreshVisualEffects(FALSE);
    for (int nObject = 0; nObject < m_lstObjectIds.num; nObject++)
    {
        CSWCCreature* pCreature = g_pAppManager->GetClientExoApp()->GetCreatureByGameObjectID(
            m_lstObjectIds[nObject]);
        if (pCreature)
            pCreature->UpdateAreaId();
    }
    return TRUE;

    delete m_pScene;
    m_pScene = NULL;
    return FALSE;
}
// PC 0x00655500 GOG 0x006553B0 Xbox 0x00035C40
void CSWCArea::UnloadArea()
{
#ifndef _XBOX
    if (g_pAppManager->GetClientExoApp()->GetInGameGui() != NULL)
    {
        g_pAppManager->GetClientExoApp()->GetInGameGui()
            ->FadeAndStopDialogAmbientTrack();
    }
#endif
    AurGrassClearInfo();
    ClearTilePathNodes();
    m_lstRenderTriggerIds.SetSize(0);
    for (int nEffect = 0; nEffect < 6; nEffect++)
    {
        if (m_apWeatherEffects[nEffect] != NULL)
        {
            delete m_apWeatherEffects[nEffect];
            m_apWeatherEffects[nEffect] = NULL;
        }
    }
    CGameObjectArray* pGameObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    CClientAIMaster* pClientAIMaster =
        g_pAppManager->GetClientExoApp()->GetClientAIMaster();
    int nSoundObjects = m_lstSoundObjectIds.num;
    for (int i = 0; i < nSoundObjects; i++)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCSoundObject* pSoundObject =
            pClientExoApp->GetSoundObjectByGameObjectID(
                m_lstSoundObjectIds[i]);
        if (pSoundObject != NULL)
        {
            pSoundObject->Stop();
            pClientAIMaster->RemoveObject(pSoundObject);
            pGameObjectArray->Delete(m_lstSoundObjectIds[i]);
            delete pSoundObject;
        }
    }
    m_lstSoundObjectIds.SetSize(0);
    if (m_pAmbientSound != NULL)
    {
        m_pAmbientSound->StopSounds(FALSE);
    }
    if (m_pLightningEffect != NULL)
    {
        delete m_pLightningEffect;
        m_pLightningEffect = NULL;
    }
    m_fLightningTimer = 0.0f;
    m_fLightningFlashTime = 0.0f;
    m_fLightningFlashCount = 0.0f;
    m_nWeatherDuration = 0;
    m_nWeatherType = WEATHER_CLEAR;
    m_nNewWeatherType = WEATHER_CLEAR;
    m_fWeatherStrength = 0.0f;
    m_fWindGustTimer = 0.0f;
    ClearAllMapPins();
    if (m_pShadowLight != NULL)
    {
        delete m_pShadowLight;
        m_pShadowLight = NULL;
    }
    if (m_pScene != NULL)
    {
        delete m_pScene;
        m_pScene = NULL;
    }
#ifndef _XBOX
    while (m_lstRoomSounds.GetHeadPos() != NULL)
    {
        CSWBehaviorAttachSound* pBehavior = m_lstRoomSounds.RemoveHead();
        if (pBehavior != NULL)
        {
            delete pBehavior;
        }
    }
#endif
    EmptyCAurObjectToHitCheckIgnoreList();
    for (int j = m_lstPlaceableLights.num - 1; j >= 0; j--)
    {
        CSWCPlaceableObjectLight* pLight = m_lstPlaceableLights[j];
        if (pLight != NULL)
        {
            if (pLight->m_pLight != NULL)
            {
                delete pLight->m_pLight;
            }
            delete m_lstPlaceableLights[j];
            m_lstPlaceableLights.DelIndex(j);
        }
    }
    for (int k = m_lstDeferredDeleteIds.num - 1; k >= 0; k--)
    {
        CGameObject* pGameObject;
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        if (pClientExoApp->GetGameObjectArray()->Delete(
                m_lstDeferredDeleteIds[k], &pGameObject) ==
                CGameObjectArray::SUCCESS &&
            pGameObject != NULL &&
            reinterpret_cast<CSWCObject*>(pGameObject)->AsSWCPlaceable() !=
                NULL &&
            pGameObject != NULL)
        {
            delete reinterpret_cast<CSWCObject*>(pGameObject);
        }
        m_lstDeferredDeleteIds.DelIndex(k);
    }
    if (m_pAreaGrid != NULL)
    {
        delete m_pAreaGrid;
        m_pAreaGrid = NULL;
        m_nGridX = GRID_COORDINATE_INVALID;
        m_nGridY = GRID_COORDINATE_INVALID;
        m_nGridZ = GRID_COORDINATE_INVALID;
        m_nGridCellCount = 0;
    }
    for (int m = 0; m < 4; m++)
    {
        CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
        CSWCCreature* pCreature =
            pClientExoApp->GetCreatureByGameObjectID(m_anCorpseObjectIds[m]);
        if (pCreature != NULL)
        {
            CGameObject* pGameObject;
            CClientAIMaster* pAIMaster =
                g_pAppManager->GetClientExoApp()->GetClientAIMaster();
            pAIMaster->m_lstObjects.RemoveObject(pCreature);
            pClientExoApp = g_pAppManager->GetClientExoApp();
            if (pClientExoApp->GetGameObjectArray()->Delete(
                    m_anCorpseObjectIds[m], &pGameObject) ==
                    CGameObjectArray::SUCCESS &&
                pGameObject != NULL)
            {
                if (pGameObject->AsSWCCreature() == pCreature)
                {
                    delete pCreature;
                }
            }
        }
        m_anCorpseObjectIds[m] = OBJECT_INVALID;
    }
    m_nCorpseReadIndex = 0;
    m_nCorpseWriteIndex = 1;
}
// PC 0x006558E0 GOG 0x00655790 Xbox 0x00035FD0
void CSWCArea::Update(float fTimeDelta)
{
    unsigned long nCalendarDay;
    unsigned long nTimeOfDay;
    unsigned long nDayDifference;
    unsigned long nTimeDifference;

    g_pAppManager->GetClientExoApp()->GetWorldTimer()->GetWorldTime(
        &nCalendarDay, &nTimeOfDay);
    g_pAppManager->GetClientExoApp()->GetWorldTimer()->SubtractWorldTimes(
        nCalendarDay, nTimeOfDay, m_nCalendarDay, m_nTimeOfDay,
        &nDayDifference, &nTimeDifference);
    m_nCalendarDay = nCalendarDay;
    m_nTimeOfDay = nTimeOfDay;
    float fTimeStep = nTimeDifference / 1000.0f;

    if (m_pScene == NULL)
    {
        return;
    }

    CSWCCreature* pPlayer = g_pAppManager->GetClientExoApp()->GetPlayerCreature();
    CAurCamera* pCamera = g_pAppManager->GetClientExoApp()->GetModuleCamera();
    g_pWeatherCamera = pCamera;
    if (pPlayer != NULL && pCamera != NULL)
    {
        Vector vPosition;
        Vector vDirection;
        Vector vRight;
        Vector vForward;
        Vector vPlayerPosition = pPlayer->m_vPosition;
        unsigned char bDisableWeather = FALSE;
        CSWSArea* pServerArea = GetServerArea();
        if (pServerArea != NULL)
        {
            unsigned char bWeatherActive = FALSE;
            for (short i = 0; i < 6; i++)
            {
                if (m_apWeatherEffects[i] != NULL)
                {
                    bWeatherActive = TRUE;
                    break;
                }
            }
            bDisableWeather = pServerArea->GetRoomDisableWeather(vPlayerPosition);
            if (bDisableWeather)
            {
                if (bWeatherActive)
                {
                    SetWeather(WEATHER_CLEAR, 0.0f);
                }
            }
            else if (!bWeatherActive)
            {
                SetWeather(m_nNewWeatherType, m_fWeatherStrength);
            }
        }

        vPosition = pCamera->GetPosition();
        vPosition.m_fZ = vPlayerPosition.m_fZ + 8.0f;
        vDirection = pCamera->GetOrientation().zdir();
        vDirection.m_fZ = 0.0f;
        vDirection = normalize(vDirection);
        vRight = cross(vDirection, Vector(0.0f, 0.0f, 1.0f));
        vForward = vDirection;
        vRight.m_fZ = 0.0f;
        vForward.m_fZ = 0.0f;

        static float offset_pattern[6][3] =
        {
            { 0.0f, g_fWeatherRadius, 0.0f },
            { -(float)sin(PI / 3.0f) * g_fWeatherRadius,
              (float)cos(PI / 3.0f) * g_fWeatherRadius, 5.0f },
            { -(float)sin(PI / 3.0f) * g_fWeatherRadius,
              -(float)cos(PI / 3.0f) * g_fWeatherRadius, 5.0f },
            { 0.0f, -g_fWeatherRadius, 0.0f },
            { (float)sin(PI / 3.0f) * g_fWeatherRadius,
              -(float)cos(PI / 3.0f) * g_fWeatherRadius, 5.0f },
            { (float)sin(PI / 3.0f) * g_fWeatherRadius,
              (float)cos(PI / 3.0f) * g_fWeatherRadius, 5.0f }
        };

        for (short i = 0; i < 6; i++)
        {
            if (m_apWeatherEffects[i] != NULL)
            {
                m_apWeatherEffects[i]->SetOrientation(
                    YawPitchRoll(Yaw(vDirection), 0.0f, 0.0f));
                m_apWeatherEffects[i]->SetPosition(
                    vPosition + vRight * offset_pattern[i][0] +
                    vForward * offset_pattern[i][1] +
                    Vector(0.0f, 0.0f, offset_pattern[i][2]));
            }
        }

        if (m_pLightningEffect != NULL && !bDisableWeather)
        {
            BOOL bStartFlash = TRUE;
            if (m_fLightningFlashTime != 0.0f)
            {
                if (m_fLightningFlashTime <= fTimeStep)
                {
                    m_fLightningFlashTime = 0.0f;
                    SetLightningDone();
                }
                else
                {
                    bStartFlash = FALSE;
                    m_fLightningFlashTime -= fTimeStep;
                }
            }
            if (m_fLightningTimer != 0.0f)
            {
                if (m_fLightningTimer <= fTimeStep)
                {
                    m_fLightningTimer = 0.0f;
                }
                else
                {
                    bStartFlash = FALSE;
                    m_fLightningTimer -= fTimeStep;
                }
            }
            if (bStartFlash)
            {
                m_fLightningTimer =
                    (rand() % LIGHTNING_DELAY_RANGE) / 1000.0f + 5.0f;
                if (rand() % 100 < m_nChanceLightning)
                {
                    if (rand() % 2)
                    {
                        char szAnimation[16];
                        float fAnimationTime;
                        float fAnimationLength;
                        vPosition = pPlayer->m_vPosition;
                        vPosition.m_fZ += 10.0f;
                        if (rand() % 2)
                        {
                            vPosition.m_fX += (rand() % 100) / 10.0f;
                        }
                        else
                        {
                            vPosition.m_fX -= (rand() % 100) / 10.0f;
                        }
                        if (rand() % 2)
                        {
                            vPosition.m_fY += (rand() % 100) / 10.0f;
                        }
                        else
                        {
                            vPosition.m_fY -= (rand() % 100) / 10.0f;
                        }
                        m_pLightningEffect->AttachToScene(m_pScene);
                        m_pLightningEffect->SetPosition(vPosition);
                        sprintf(szAnimation, "flash0%i", rand() % 3 + 1);
                        m_pLightningEffect->GetAnimation(szAnimation,
                                                         &fAnimationTime,
                                                         &fAnimationLength);
                        m_fLightningFlashTime = fAnimationLength;
                        m_pLightningEffect->PlayAnimation(szAnimation, 1.0f,
                                                          0x43, 0.0f);
                        g_fOldShadowAlpha = shadowalpha;
                        shadowalpha *= 0.4f;
                        m_pAmbientSound->Thunder(FALSE);
                        g_pAppManager->GetClientExoApp()->GetInGameGui();
                    }
                    else
                    {
                        m_pAmbientSound->Thunder(TRUE);
                    }
                }
            }
        }
    }

    if (m_nWind == 1 || m_nWind == 2)
    {
        if (m_fWindGustTimer <= fTimeStep)
        {
            int nGust;
            switch (m_nWind)
            {
            case 1:
                nGust = rand();
                break;
            case 2:
                nGust = rand();
                break;
            }
            m_fWindGustTimer = (rand() % WIND_GUST_DELAY_RANGE) / 1000.0f + 5.0f;
        }
        else
        {
            m_fWindGustTimer -= fTimeStep;
        }
    }

    if (m_bDayNightCycle)
    {
        UpdateDayNightCycle(fTimeStep);
    }
    if (m_bIsNight && m_bLightCountChanged)
    {
        m_bLightCountChanged = FALSE;
    }

    if (m_nWeatherDuration > 0)
    {
        if (m_nWeatherDuration > nTimeDifference)
        {
            m_fWeatherStrength =
                ((WEATHER_FADE_DURATION - m_nWeatherDuration) / 6000.0f) *
                100.0f;
            if (m_nNewWeatherType == WEATHER_RAIN)
            {
                SetWeather(WEATHER_RAIN, m_fWeatherStrength);
            }
            else if (m_nNewWeatherType == WEATHER_SNOW)
            {
                SetWeather(WEATHER_SNOW, m_fWeatherStrength);
            }
            else if (m_nNewWeatherType == WEATHER_CLEAR)
            {
                m_fWeatherStrength = (m_nWeatherDuration / 6000.0f) * 100.0f;
                SetWeather(m_nWeatherType, m_fWeatherStrength);
            }
            m_nWeatherDuration -= nTimeDifference;
        }
        else
        {
            m_nWeatherDuration = 0;
            SetWeather(m_nNewWeatherType, 100.0f);
        }
    }

    m_pAmbientSound->Update();
    g_pAppManager->GetClientExoApp()->GetAnimationTimer()->SetSnapshotTime();
    m_pScene->Animate(
        (float)(__int64)g_pAppManager->GetClientExoApp()->GetAnimationTimer()
            ->GetSnapshotTimeDifference() /
        1000000.0f);
    if (m_pMiniGame != NULL)
    {
        m_pMiniGame->Update(fTimeDelta);
    }

    for (int i = m_lstToBeDeletedEmitters.m_nCount - 1; i >= 0; i--)
    {
        CAurObject* pEmitter = m_lstToBeDeletedEmitters[i];
        if (pEmitter != NULL)
        {
            PartEmitter* pPart =
                (PartEmitter*)pEmitter->GetPart("OmenEmitter01");
            if (pPart != NULL)
            {
                if (pPart->m_lstActive.m_nCount == 0)
                {
                    pEmitter->AttachToScene(NULL);
                    delete pEmitter;
                    m_lstToBeDeletedEmitters.DelIndex(i);
                }
            }
            else
            {
                pEmitter->AttachToScene(NULL);
                delete pEmitter;
                m_lstToBeDeletedEmitters.DelIndex(i);
            }
        }
    }
}


// PC 0x00652500 GOG 0x006523B0 Xbox 0x00032C70
void CSWCArea::UpdateDayNightCycle(float fTimeStep)
{
    Vector vAmbient;
    Vector vDiffuse;
    Vector vFog;
    float fFogNear;
    float fFogFar;
    char sCommand[128];

    if (!m_bDawning && !m_bDusking)
    {
        return;
    }
    CSWCModule* pModule = g_pAppManager->GetClientExoApp()->GetModule();
    if (pModule == NULL)
    {
        return;
    }
    float fDuration = pModule->m_fTimeOfDayHours;
    float fTime = pModule->m_fTimeOfDay;
    if (!m_bDayNightTransitionStarted)
    {

        if (m_bDawning)
        {
            for (int i = 0; i < m_nWidth * m_nHeight; i++)
            {
            }
        }
        else if (m_bDusking)
        {
            for (int i = 0; i < m_nWidth * m_nHeight; i++)
            {
            }
        }
        m_bDayNightTransitionStarted = TRUE;
    }
    if (m_bDawning)
    {
        if (fTime >= fDuration)
        {
            projectionalpha = 0.05f;
            shadowalpha = m_nShadowOpacity * 0.01f;
            m_bDayNightTransitionStarted = FALSE;
            m_bDawning = FALSE;
            vAmbient = m_vSunAmbientColor;
            vDiffuse = m_vSunDiffuseColor;
            vFog = m_vSunFogColor;
            fFogNear = m_fSunFogNear;
            fFogFar = m_fSunFogFar;
            UpdateShadowingLights();
            m_bIsNight = FALSE;
        }
        else
        {
            float fFraction = fTime / fDuration;
            projectionalpha = 0.05f * fFraction;
            Vector vAmbientDelta = m_vSunAmbientColor - m_vMoonAmbientColor;
            Vector vDiffuseDelta = m_vSunDiffuseColor - m_vMoonDiffuseColor;
            Vector vFogDelta = m_vSunFogColor - m_vMoonFogColor;
            vAmbient = vAmbientDelta * fFraction + m_vMoonAmbientColor;
            vDiffuse = vDiffuseDelta * fFraction + m_vMoonDiffuseColor;
            vFog = vFogDelta * fFraction + m_vMoonFogColor;
            fFogNear = (m_fSunFogNear - m_fMoonFogNear) * fFraction + m_fMoonFogNear;
            fFogFar = (m_fSunFogFar - m_fMoonFogFar) * fFraction + m_fMoonFogFar;
        }
    }
    else if (m_bDusking)
    {
        if (fTime >= fDuration)
        {
            projectionalpha = 0.0f;
            shadowalpha = m_nShadowOpacity * 0.01f;
            m_bDayNightTransitionStarted = FALSE;
            m_bDusking = FALSE;
            vAmbient = m_vMoonAmbientColor;
            vDiffuse = m_vMoonDiffuseColor;
            vFog = m_vMoonFogColor;
            fFogNear = m_fFogNear;
            fFogFar = m_fFogFar;
            UpdateShadowingLights();
            m_bIsNight = TRUE;
        }
        else
        {
            float fFraction = fTime / fDuration;
            projectionalpha = 0.05f - 0.05f * fFraction;
            Vector vAmbientDelta = m_vMoonAmbientColor - m_vSunAmbientColor;
            Vector vDiffuseDelta = m_vMoonDiffuseColor - m_vSunDiffuseColor;
            Vector vFogDelta = m_vMoonFogColor - m_vSunFogColor;
            vAmbient = vAmbientDelta * fFraction + m_vSunAmbientColor;
            vDiffuse = vDiffuseDelta * fFraction + m_vSunDiffuseColor;
            vFog = vFogDelta * fFraction + m_vSunFogColor;
            fFogNear = (m_fMoonFogNear - m_fSunFogNear) * fFraction + m_fSunFogNear;
            fFogFar = (m_fMoonFogFar - m_fSunFogFar) * fFraction + m_fSunFogFar;
        }
    }

    float fHalfDuration = fDuration * 0.5f;
    if (fTime >= fHalfDuration && m_bLightingChanged)
    {
        if (m_bDusking)
        {
            m_bIsNight = TRUE;
        }
        else if (m_bDawning)
        {
            m_bIsNight = FALSE;
        }
        UpdateShadowingLights();
        m_bLightingChanged = FALSE;
    }
    if (fTime < fDuration)
    {
        if (m_bLightingChanged)
        {
            float fShadowAlpha = m_nShadowOpacity * 0.01f;
            float fShadowDelta = -fShadowAlpha;
            shadowalpha = (fTime / fHalfDuration) * fShadowDelta + fShadowAlpha;
        }
        else
        {
            shadowalpha = (fTime / fHalfDuration - 1.0f) * (m_nShadowOpacity * 0.01f);
        }
    }
    sprintf(sCommand, "sun gidy_sun_amb color %f %f %f",
            vAmbient.m_fX, vAmbient.m_fY, vAmbient.m_fZ);
    AurControlPart(sCommand);
    sprintf(sCommand, "sun gidy_sun_diff color %f %f %f",
            vDiffuse.m_fX, vDiffuse.m_fY, vDiffuse.m_fZ);
    AurControlPart(sCommand);
    m_fFogNear = fFogNear;
    m_fFogFar = fFogFar;
    m_pScene->SetFogRange(fFogNear, fFogFar);
    m_pScene->SetFogColor(vFog);
    sprintf(sCommand, "%f %f %f", vFog.m_fX, vFog.m_fY, vFog.m_fZ);
    SetClearColor(sCommand);
    UpdateSoundObjectsTimeOfDay();
    m_pAmbientSound->UpdateTimeOfDay();
}
// PC 0x00652CC0 GOG 0x00652B70 Xbox 0x00033640
void CSWCArea::SetAsDusk()
{
    if (!m_bDayNightCycle)
    {
        if (m_bIsNight)
        {
            SetAsNight();
        }
        else
        {
            SetAsDay();
        }
    }
    else
    {
        projectionalpha = 0.05f;
        shadowalpha = m_nShadowOpacity * 0.01f;
        m_bLightingChanged = TRUE;
        m_bDusking = TRUE;
        m_bDawning = FALSE;
        m_bIsNight = FALSE;
        UpdateShadowingLights();
    }
}
// PC 0x00652D60 GOG 0x00652C10 Xbox 0x000336E0
void CSWCArea::SetAsDawn()
{
    if (!m_bDayNightCycle)
    {
        if (m_bIsNight)
        {
            SetAsNight();
        }
        else
        {
            SetAsDay();
        }
    }
    else
    {
        projectionalpha = 0.0f;
        shadowalpha = m_nShadowOpacity * 0.01f;
        m_bLightingChanged = TRUE;
        m_bDawning = TRUE;
        m_bDusking = FALSE;
        m_bIsNight = TRUE;
        UpdateShadowingLights();
    }
}
// PC 0x00652E00 GOG 0x00652CB0 Xbox 0x00033780
void CSWCArea::AddMapPin(CSWCMapPin* pMapPin)
{
    m_lstMapPins.Add(pMapPin);
}
// PC 0x00652E40 GOG 0x00652CF0 Xbox 0x000337C0
void CSWCArea::ClearAllMapPins()
{
    int nCount = m_lstMapPins.num;
    for (int i = 0; i < nCount; i++)
    {
        CSWCMapPin* pMapPin = m_lstMapPins[i];
        if (pMapPin != NULL)
        {
            delete pMapPin;
        }
    }
    m_lstMapPins.SetSize(0);
}
// PC 0x00652EA0 GOG 0x00652D50 Xbox 0x00033820
BOOL CSWCArea::AddPlaceableObjectLight(OBJECT_ID oidPlaceable,
                                       int nAppearance,
                                       Vector vPosition)
{
    Quaternion qOrientation;
    Vector vColor;
    Vector vOffset;
    Vector vRootPosition;
    int nLightColor;
    bool bFailed;
    {
        CExoString sColumn("LightColor");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pPlaceables = p2DArrays->m_pPlaceables;
        bFailed = !pPlaceables->GetINTEntry(nAppearance, sColumn,
                                            &nLightColor);
    }
    if (bFailed)
    {
        return TRUE;
    }

    BOOL bFound = FALSE;
    CSWCPlaceableObjectLight* pLight;
    int nCount = m_lstPlaceableLights.num;
    for (int i = 0; i < nCount; i++)
    {
        if (m_lstPlaceableLights[i] != NULL &&
            m_lstPlaceableLights[i]->m_oidPlaceable == oidPlaceable)
        {
            pLight = m_lstPlaceableLights[i];
            bFound = TRUE;
            break;
        }
    }
    if (!bFound)
    {
        pLight = new CSWCPlaceableObjectLight;
        if (pLight == NULL)
        {
            return FALSE;
        }
    }
    pLight->m_pLight =
        NewCAurObject("fx_placeable01", "placeablelight", NULL, NULL);
    if (pLight->m_pLight == NULL)
    {
        delete pLight;
        return FALSE;
    }
    pLight->m_oidPlaceable = oidPlaceable;
    {
        CExoString sColumn("RED");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pLightColor = p2DArrays->m_pLightColor;
        pLightColor->GetFLOATEntry(nLightColor, sColumn, &vColor.m_fX);
    }
    {
        CExoString sColumn("GREEN");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pLightColor = p2DArrays->m_pLightColor;
        pLightColor->GetFLOATEntry(nLightColor, sColumn, &vColor.m_fY);
    }
    {
        CExoString sColumn("BLUE");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pLightColor = p2DArrays->m_pLightColor;
        pLightColor->GetFLOATEntry(nLightColor, sColumn, &vColor.m_fZ);
    }
    {
        CExoString sColumn("LightOffsetX");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pPlaceables = p2DArrays->m_pPlaceables;
        bFailed = !pPlaceables->GetFLOATEntry(nAppearance, sColumn,
                                              &vOffset.m_fX);
    }
    if (bFailed)
    {
        vOffset.m_fX = 0.0f;
    }
    {
        CExoString sColumn("LightOffsetY");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pPlaceables = p2DArrays->m_pPlaceables;
        bFailed = !pPlaceables->GetFLOATEntry(nAppearance, sColumn,
                                              &vOffset.m_fY);
    }
    if (bFailed)
    {
        vOffset.m_fY = 0.0f;
    }
    {
        CExoString sColumn("LightOffsetZ");
        CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
        C2DA* pPlaceables = p2DArrays->m_pPlaceables;
        bFailed = !pPlaceables->GetFLOATEntry(nAppearance, sColumn,
                                              &vOffset.m_fZ);
    }
    if (bFailed)
    {
        vOffset.m_fZ = 3.0f;
    }

    pLight->m_pLight->GetPartLocalPosition("root", &vRootPosition,
                                           &qOrientation);
    pLight->m_pLight->SetPartLocalPosition("root", vRootPosition + vOffset,
                                           qOrientation);
    pLight->m_pLight->SetPosition(vPosition);
    pLight->m_pLight->AttachToScene(m_pScene);
    if (!bFound)
    {
        m_lstPlaceableLights.Add(pLight);
    }
    return TRUE;
}
// PC 0x00653330 GOG 0x006531E0 Xbox 0x00033C00
BOOL CSWCArea::AddPlaceableObjectStatic(OBJECT_ID oidPlaceable,
                                      int nAppearance,
                                      Vector vPosition, Vector vOrientation)
{
    CGameObjectArray* pGameObjectArray =
        g_pAppManager->GetClientExoApp()->GetGameObjectArray();
    CClientExoApp* pClientExoApp = g_pAppManager->GetClientExoApp();
    CSWCPlaceable* pPlaceable =
        pClientExoApp->GetPlaceableByGameObjectID(oidPlaceable);
    if (pPlaceable == NULL)
    {
        CExoString sModel;
        if (g_pAppManager->GetClientExoApp()->GetClientOptions()->m_nGoreLevel ==
            0)
        {
            bool bMissing;
            {
                CExoString sColumn("LowGore");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pPlaceables = p2DArrays->m_pPlaceables;
                bMissing = pPlaceables->GetCExoStringEntry(
                    nAppearance, sColumn, &sModel) == FALSE;
            }
            if (bMissing)
            {
                CExoString sColumn("ModelName");
                CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
                C2DA* pPlaceables = p2DArrays->m_pPlaceables;
                pPlaceables->GetCExoStringEntry(nAppearance, sColumn, &sModel);
            }
        }
        else
        {
            CExoString sColumn("ModelName");
            CTwoDimArrays* p2DArrays = g_pRules->m_p2DArrays;
            C2DA* pPlaceables = p2DArrays->m_pPlaceables;
            pPlaceables->GetCExoStringEntry(nAppearance, sColumn, &sModel);
        }
        pPlaceable = new CSWCPlaceable;
        if (pPlaceable == NULL)
        {
            return FALSE;
        }
        pPlaceable->SetAppearance(nAppearance);
        pPlaceable->SetId(oidPlaceable);
        pPlaceable->SetArea(this);
        if (pGameObjectArray->AddExternalObject(
                oidPlaceable, pPlaceable, TRUE) !=
            CGameObjectArray::SUCCESS)
        {
            return FALSE;
        }
        pPlaceable->SetPosition(vPosition);
        pPlaceable->SetOrientation(vOrientation);
        Quaternion qOrientation = YawPitchRoll(Yaw(vOrientation), 0.0f, 0.0f);
    }
    pPlaceable->m_bPlotObject = TRUE;
    pPlaceable->m_bUseable = FALSE;
    pPlaceable->m_bTrapDisarmable = FALSE;
    pPlaceable->m_bLockable = FALSE;
    pPlaceable->m_bLocked = FALSE;
    pPlaceable->m_bSelectable = FALSE;
    pPlaceable->m_bHasDescription = FALSE;
    pPlaceable->m_bTrapDetected = FALSE;
    pPlaceable->SetAnimation(0, 0, 0);
    g_pAppManager->GetClientExoApp()->RemoveObjectFromHitcheckIgnoreList(
        oidPlaceable);
    m_lstDeferredDeleteIds.Add(oidPlaceable);
    return TRUE;
}

// Dead code: not in the PC executable
void CSWCArea::EmptyCAurObjectToHitCheckIgnoreList()
{
    while (m_lstHitCheckIgnoreObjects.GetHeadPos() != NULL)
    {
        m_lstHitCheckIgnoreObjects.RemoveHead();
    }
}
// PC 0x00656310 GOG 0x006561C0
CSWCArea::~CSWCArea()
{
    for (int i = 0; i < m_lstToBeDeletedEmitters.m_nCount; i++)
    {
        CAurObject* pEmitter = m_lstToBeDeletedEmitters[i];
        if (pEmitter != NULL)
        {
            pEmitter->AttachToScene(NULL);
            delete pEmitter;
            m_lstToBeDeletedEmitters[i] = NULL;
        }
    }
    UnloadArea();
    delete m_pAmbientSound;
    m_pAmbientSound = 0;
    delete[] m_pRooms;
    m_pRooms = 0;
    delete m_pMiniGame;
    if (m_pServerArea != 0)
    {
        m_pServerArea->DetachFromClientArea();
        m_pServerArea = 0;
    }
}

#if defined(_XBOX) && defined(_DEBUG)
#include "aurconsole.h"




#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* setweatherdensity(char* sArguments)
{
    int nDensity;
    int nWeather;
    int nUnused;
    if (sscanf(sArguments, "%i %i %i", &nWeather, &nDensity, &nUnused) != 3)
    {
        return "Failure";
    }
    if (g_pAppManager != NULL && g_pAppManager->GetClientExoApp() != NULL &&
        g_pAppManager->GetClientExoApp()->GetModule() != NULL)
    {
        CSWCArea* pArea = g_pAppManager->GetClientExoApp()->GetModule()->GetArea();
        if (pArea != NULL)
        {
            pArea->SetWeather(nWeather, nDensity);
        }
    }
    return "Success";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFsetweatherdensity("setweatherdensity", setweatherdensity);
#endif

// Dead code: not in the PC executable
void CSWCArea::SetHideFadeGeometryMode(unsigned char nMode)  // Xbox 0x00031B80
{
    if (m_pScene)
    {
        int nFade;
        switch (nMode)
        {
        case 0: nFade = CAurScene::ENABLE_FADE; break;
        case 1: nFade = CAurScene::DISABLE_FADE; break;
        case 2: nFade = CAurScene::ALWAYS_FADE; break;
        }
        m_pScene->SetGeomFadeProperties(nFade);
    }
}

// Dead code: not in the PC executable
int CSWCArea::TranslateBitCompressedAddress(int nByte, int nBit, int* pnX, int* pnY)
{
    int nAddress = nByte * 8 + nBit;
    *pnY = nAddress / m_nWidth;
    *pnX = nAddress - *pnY * m_nWidth;
    return TRUE;
}

// Dead code: not in the PC executable
BOOL CSWCArea::LoadBorder()
{
    return TRUE;
}

#if defined(_XBOX) && defined(_DEBUG)


#include "aurconsole.h"


#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* sethighlightamplitude(char* szArgs)
{
    return "Success";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* sethighlightfrequency(char* szArgs)
{
    return "Success";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* sethighlightsize(char* szArgs)
{
    return "Success";
}
#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* sethighlightintensity(char* szArgs)
{
    return "Success";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFsethighlightamplitude("sethighlightamplitude", sethighlightamplitude);
ConsoleFunc ConFsethighlightfrequency("sethighlightfrequency", sethighlightfrequency);
ConsoleFunc ConFsethighlightsize("sethighlightsize", sethighlightsize);
ConsoleFunc ConFsethighlightintensity("sethighlightintensity", sethighlightintensity);


#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* daytonight(char* szArgs)
{
    if (g_pAppManager == NULL || g_pAppManager->GetClientExoApp() == NULL ||
        g_pAppManager->GetClientExoApp()->GetModule() == NULL ||
        g_pAppManager->GetClientExoApp()->GetModule()->GetArea() == NULL)
    {
        return "Failure";
    }
    g_pAppManager->GetClientExoApp()->GetModule()->GetArea()->SetAsDusk();
    g_pAppManager->GetClientExoApp()->GetModule()->m_fTimeOfDayHours = (float)atof(szArgs);
    g_pAppManager->GetClientExoApp()->GetModule()->m_fTimeOfDay = 0.0f;
    return "Success";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFdaytonight("daytonight", daytonight);


#endif

#if !defined(_XBOX) || defined(_DEBUG)
// Dead code: not in the PC executable
char* nighttoday(char* szArgs)
{
    if (g_pAppManager == NULL || g_pAppManager->GetClientExoApp() == NULL ||
        g_pAppManager->GetClientExoApp()->GetModule() == NULL ||
        g_pAppManager->GetClientExoApp()->GetModule()->GetArea() == NULL)
    {
        return "Failure";
    }
    g_pAppManager->GetClientExoApp()->GetModule()->GetArea()->SetAsDawn();
    g_pAppManager->GetClientExoApp()->GetModule()->m_fTimeOfDayHours = (float)atof(szArgs);
    g_pAppManager->GetClientExoApp()->GetModule()->m_fTimeOfDay = 0.0f;
    return "Success";
}
#endif

#if defined(_XBOX) && defined(_DEBUG)
ConsoleFunc ConFnighttoday("nighttoday", nighttoday);
#endif
