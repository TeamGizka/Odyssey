#ifndef CAREA_H
#define CAREA_H

#include "cgameobject.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Math/Vector.h"

class CCObject;

class CCRoom
{
public:
    unsigned char m_aRoomData[20];
    int           m_nRoomId;
};

struct AreaFlag
{
    AreaFlag(int a_nGroup, int a_nFlag) : m_nGroup(a_nGroup), m_nFlag(a_nFlag) {}

    int m_nGroup;
    int m_nFlag;
};

const int AREA_FLAG_CAMP = 5;

class AreaFlags
{
public:
    bool IsSet(const AreaFlag& a_Flag) const;

    unsigned char m_aFlagData[16];
};

class CCArea : public CGameObject
{
public:
    bool IsLoaded() const;
    float ComputeZValue(const Vector3& vPosition, int nFlags, Vector3& vNormal);
    CCRoom* GetRoomAt(const Vector3& vPosition);
    void UpdatePositionInObjectsArray(CCObject* pObject);
    void AddObject(CCObject* pObject, int nTeamId);
    void RemoveObject(CCObject* pObject, int nTeamId);
    bool GetFirstObjectInArea(unsigned int& nId);
    bool GetNextObjectInArea(unsigned int& nId);
    void UpdateObjectRoom(CCRoom* pRoom);
    static bool GetFirstObjectInModule(unsigned int& nId);
    static bool GetNextObjectInModule(unsigned int& nId);
    static void UpdatePlayerRoom(CCRoom* pRoom);
    static void OnObjectAdded(unsigned int nId, bool bNotify);
    static void OnObjectRemoved(unsigned int nId);
    void ProcessScriptEvent(void* pEvent);

    unsigned char m_aLoadState[360];
    ECBase::ECString m_sName;
    unsigned char m_aLoadData[152];
    bool          m_bLoading;
    unsigned char m_aAreaState[43];
    AreaFlags     m_Flags;
    unsigned char m_aAreaData[344];
    void*         m_pCurrentEvent;
    unsigned char m_aLightingState[608];
    void*         m_pAreaLighting;
};

class TutorialControl
{
public:
    void DispatchTutorialMessage(int a_nEventType, int a_nParam);
};

class CCModule : public CGameObject
{
public:
    void ProcessScriptEvent(void* pEvent);
    ECBase::ECString GetPartyPickerTable() const;

    unsigned char m_aModuleState[80];
    bool          m_bLoadingSaveGame;
    unsigned char m_aSaveState[7];
    void*         m_pSaveGame;
    unsigned char m_aEventState[792];
    void*         m_pCurrentEvent;
    unsigned char m_aTutorialState[260];
    TutorialControl* m_pTutorialControl;
};

#endif // CAREA_H
