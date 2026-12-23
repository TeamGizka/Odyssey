#ifndef __NWCAREA_H__
#define __NWCAREA_H__



#define ROOM_SOUND_CALLBACK_DELAY 10000.0f

class CAurCamera;
class CGuiAreaLoadscreen;
class CSWBehaviorAttachSound;
class CExoLinkedListInternal;
class CSWCAmbientSound;
class CSWCMapPin;
class CSWCRoom;
class CSWMiniGame;
class CSWSArea;
class CWalkHitInfo;
class Vector;
#include "exoresman.h"
#include "math3d.h"
#include <aurlist.h>
#include "exobase.h"
#include "nwarea.h"
#include "nwsobject.h"

class CAurScene;
class CAurObject;



struct CSWCPlaceableObjectLight
{
    OBJECT_ID m_oidPlaceable;
    CAurObject* m_pLight;
};

void PlayRoomSoundEvent(CAurObject* pObject, char* sEvent, void* pData);

class CSWCArea : public CSWArea, public CGameObject
{
public:


    enum { GRID_COORDINATE_INVALID = 0xFF };




    enum { WEATHER_FADE_DURATION = 6000 };
    enum { LIGHTNING_DELAY_RANGE = 5000 };
    enum { WIND_GUST_DELAY_RANGE = 5000 };


    static const int MAX_INTERTILE_PATH_DEPTH;

    CSWCArea();
    virtual ~CSWCArea();
    // PC 0x00606470  Xbox 0x00036630
    virtual CSWCArea* AsSWCArea()
    {
        return this;
    }

    virtual BOOL SetWind(unsigned char nWind);
    virtual BOOL SetGlobalLightDiffuse(int nLight, Vector vColor);
    virtual BOOL SetGlobalLightAmbient(int nLight, Vector vColor);
    virtual BOOL SetWeather(unsigned char nWeather, float fStrength);
    virtual BOOL SetFog(float fNear, float fFar, const Vector& vColor);
    BOOL SetFogColor(const Vector& vColor);
    void AttachmentFromServerArea(CSWSArea* pArea);
    void RemovePlaceableObjectLight(OBJECT_ID oidPlaceable, BOOL bFlag);
    void UpdateShadowingLights();
    BOOL GetIsDark();
    void SetAsNight();
    void SetAsDay();
    void SetAsDawn();
    void SetAsDusk();
    CSWMiniGame* RestartMiniGame();
    void ForceBrightSunAndMoon();
    void UpdateSoundObjectsTimeOfDay();
    CAurObject* GetPlaceableObjectLight(OBJECT_ID oidPlaceable);
    BOOL AddPlaceableObjectLight(OBJECT_ID oidPlaceable,
                                 unsigned char nAppearance, Vector vPosition);
    BOOL AddPlaceableObjectStatic(OBJECT_ID oidPlaceable,
                                  unsigned char nAppearance, Vector vPosition,
                                  Vector vOrientation);
    void ClearAllMapPins();
    void UpdateDayNightCycle(float fTimeStep);
    void ClearTilePathNodes();
    void EmptyCAurObjectToHitCheckIgnoreList();
    void SetLightningDone();
    void UnloadArea();
    BOOL LoadArea(CAurCamera* pCamera, CGuiAreaLoadscreen* pLoadScreen,
                  BOOL bTransition);
    void HiliteAreaObjects(BOOL bHilite);
    void Update(float fTimeDelta);
    CSWSArea* GetServerArea();
    BOOL GetObjectsAtPositionVisible(const Vector& vPosition);
    CSWCMapPin* GetMapPin(OBJECT_ID nReference, int nType);
    void RemoveMapPin(OBJECT_ID nReference);
    void AddCAurObjectToHitCheckIgnoreList(CAurObject* pObject);
    void AddMapPin(CSWCMapPin* pMapPin);
    void AddCorpse(OBJECT_ID oidCorpse);
    int TestDirectLine(OBJECT_ID oidObject, const Vector& vStart,
                       const Vector& vEnd, const float& fDistance, float fWidth,
                       int nFlags, CWalkHitInfo* pWalkHitInfo);
    BOOL TestLineWalkable(CSWCCreature* pCreature, Vector vStart, Vector vEnd, float fRadius);
    void StartWeather(unsigned char nWeather);
    void StopWeather(unsigned char nWeather);
    void DetachFromServerArea();
    void StartSounds();
    BOOL ParentCorpseExists(OBJECT_ID oidParent);
    int GetSurfaceMaterial(Vector vPosition);
    int ApplyFireAndForgetVisualEffect(unsigned short nEffect,
                                       Vector vPosition);
    BOOL GetIsObjectCorpse(OBJECT_ID oidObject);
    int ClearLineOfSightOneWay(Vector vStart, Vector vEnd, Vector* pHit);
    void UnhighlightAreaTransitions();
    void ChangeTriggerDisplay(BOOL bDisplay);
    void DisplayAllTriggers(BOOL bDisplay);
    CSWCRoom* GetRoom(int nRoom);
    CSWCRoom* GetRoom(const Vector& vPosition);
    CSWCRoom* GetRoom(const CExoString& sRoomName);
    int GetRoomIndex(const Vector& vPosition, BOOL bAllMaterials);
    void SetHideFadeGeometryMode(unsigned char nMode);
    int TranslateBitCompressedAddress(int nByte, int nBit, int* pnX, int* pnY);
    BOOL LoadBorder();

    CResRef m_cAreaResRef;

    CExoArrayList<OBJECT_ID> m_lstRenderTriggerIds;
    Vector m_vMoonAmbientColor;
    Vector m_vMoonDiffuseColor;
    Vector m_vMoonFogColor;
    Vector m_vSunAmbientColor;
    Vector m_vSunDiffuseColor;
    Vector m_vSunFogColor;
    Vector m_vDynAmbientColor;


    CExoString m_sAreaName;
    CAurScene* m_pScene;
    CAurObject* m_pShadowLight;
    CAurObject* m_apWeatherEffects[6];
    CAurObject* m_pLightningEffect;

    int m_nID;
    int m_nCreatorID;
    unsigned long m_nVersion;
    BOOL m_bDawning;
    BOOL m_bDusking;
    BOOL m_bDayNightTransitionStarted;
    BOOL m_bLightingChanged;
    CExoArrayList<CSWCMapPin*> m_lstMapPins;
    CExoArrayList<OBJECT_ID> m_lstSoundObjectIds;
    CSWCAmbientSound* m_pAmbientSound;
#ifdef _XBOX
    CSWCAmbientSound* GetAmbientSound() { return m_pAmbientSound; }

#endif
    float m_fLightningTimer;


    float m_fLightningFlashTime;
    int m_nLightningFlashCount;
    unsigned long m_nWeatherDuration;
    unsigned char m_nWeatherType;
    unsigned char m_nNewWeatherType;
    unsigned char m_aWeatherTypeAlignment[0x2];

    float m_fWeatherStrength;
    float m_fWindGustTimer;
    unsigned long m_nCalendarDay;
    unsigned long m_nTimeOfDay;
    CExoLinkedList<CAurObject> m_lstHitCheckIgnoreObjects;
    BOOL m_bHitCheckIgnoreChanged;
    CExoArrayList<OBJECT_ID> m_lstObjectIds;
    CExoArrayList<CSWCPlaceableObjectLight*> m_lstPlaceableLights;
    CExoArrayList<OBJECT_ID> m_lstDeferredDeleteIds;
    BOOL m_bLightCountChanged;
    BOOL m_bIsDark;


    List<Vector> m_lstTilePathNodes;
    List<int> m_lstTilePathNodeIds;
    void* m_pAreaGrid;
    unsigned char m_nGridX;
    unsigned char m_nGridY;
    unsigned char m_nGridZ;
    unsigned char m_aGridAlignment[0x1];
    int m_nGridCellCount;
    int m_nRoomCount;
    CSWCRoom* m_pRooms;
    CSWMiniGame* m_pMiniGame;
    OBJECT_ID m_anCorpseObjectIds[4];
    unsigned char m_nCorpseReadIndex;
    unsigned char m_nCorpseWriteIndex;
    unsigned char m_aCorpseIndexAlignment[0x2];
    CSWSArea* m_pServerArea;
#ifndef _XBOX
    CExoLinkedList<CSWBehaviorAttachSound> m_lstRoomSounds;
#endif
};

#endif
