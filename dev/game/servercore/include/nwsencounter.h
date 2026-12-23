#ifndef __NWSENCOUNTER_H__
#define __NWSENCOUNTER_H__

#include "exobase.h"
#include "exoresman.h"
#include "nwsobject.h"

class CResGFF;
class CResList;
class CResStruct;
class CSWSArea;

#define ENCOUNTER_SPAWN_COST_TOLERANCE 0.001f

#define ENCOUNTER_SPAWN_POOL_ALLOWANCE_DIVISOR 10.0f

#define ENCOUNTER_ENEMY_SEARCH_RADIUS 30.0f

#define ENCOUNTER_SAFE_SPAWN_RADIUS 20.0f
#define ENCOUNTER_NON_VISIBLE_SPAWN_RADIUS 40.0f
#define ENCOUNTER_SPAWN_ORIENTATION_OFFSET HALF_PI

#define ENCOUNTER_DEFAULT_AREA_HALF_EXTENT 7.5f

class CEncounterListEntry
{
public:
    CEncounterListEntry()  // PC 0x0056B680 GOG 0x0056B7B0 Xbox 0x0027A230
    {
        m_cResRef = "";
        m_fChallengeRating = 0.0f;
        m_fCreaturePoints = 0.0f;
        m_bSingleSpawn = FALSE;
        m_bSpawned = FALSE;
        m_bSelected = FALSE;
        m_nGuaranteedCount = 0;
    }
    ~CEncounterListEntry() {}  // PC 0x004015A0 GOG 0x004015A0
    CEncounterListEntry& operator=(const CEncounterListEntry& other);

    CResRef m_cResRef;
    float m_fChallengeRating;
    float m_fCreaturePoints;
    BOOL m_bSpawned;
    BOOL m_bSelected;
    BOOL m_bSingleSpawn;
    int m_nGuaranteedCount;
};

class CEncounterSpawnListEntry
{
public:
    CEncounterSpawnListEntry()
    {
        m_cResRef = "";
        m_fChallengeRating = 0.0f;
        m_nSpawnCount = 0;
        m_nTotalSpawned = 0;
        m_nSpawnLimit = 0;
        m_nSpawned = 0;
    }

    CResRef m_cResRef;
    float m_fChallengeRating;
    int m_nSpawnCount;
    int m_nSpawnLimit;
    int m_nSpawned;
    int m_nTotalSpawned;
};

class CEncounterSpawnPoint
{
public:
    CEncounterSpawnPoint();

    Vector m_vPosition;
    float m_fOrientation;
};

class CSWSEncounter : public CSWSObject
{
public:

    enum { SPAWN_OPTION_ONCE = 0, SPAWN_OPTION_CONTINUOUS = 1 };

    enum { RESPAWNS_UNLIMITED = -1 };

    static const unsigned long HEARTBEAT_INTERVAL = 6000;

    CSWSEncounter(OBJECT_ID oidEncounter = OBJECT_INVALID);
    virtual ~CSWSEncounter();
    virtual CSWSEncounter* AsSWSEncounter() { return this; }  // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual void AIUpdate();

    BOOL LineSegmentIntersectActivateArea(const Vector& vStart,
                                          const Vector& vEnd);
    BOOL GetInActivateArea(const Vector& vPosition);
    BOOL GetInActivateAreaList(OBJECT_ID oidObject);
    void AddToActivateAreaList(OBJECT_ID oidObject);
    int RemoveFromActivateAreaList(OBJECT_ID oidObject);
    void LoadEncounterSpawnPoints(CResGFF* pRes, CResList& lstSpawnPoints);
    BOOL LoadEncounterGeometry(CResGFF* pRes, CResList& lstGeometry);
    void ReadEncounterScriptsFromGff(CResGFF* pRes, CResStruct* pStruct);
    void SetDifficulty(int nDifficulty);
    void PadOutCreatureCount(CEncounterListEntry* pEntries, int& nCount);
    void UpdateActivateAreaList(OBJECT_ID oidObject);
    void BuildInitialSpawnList(CEncounterListEntry* pEntries, int& nCount);
    BOOL SaveEncounter(CResGFF* pRes, CResStruct* pStruct);
    float CalculatePointsFromCR(float fChallengeRating);
    void TallyEnemyRadiusPoints();
    void SpawnCreatureFromSpawnList();
    void ClearSpawnList();
    void RemoveFromArea();
    void AddCreaturesToSpawnList(CEncounterListEntry* pEntries, int& nCount,
                                int nIndex, CEncounterListEntry cEntry);
    BOOL ReadEncounterFromGff(CResGFF* pRes, CResStruct* pStruct,
                              BOOL bLoadPosition = FALSE, Vector* pvPosition = NULL);
    void CalculateSpawnPool(float fMultiplier = -1.0f);
    void LoadFractionalCRData();
    void AddToArea(CSWSArea* pArea, float fX, float fY, float fZ, BOOL bRunScripts = TRUE);
    void BuildSpawnList();
    BOOL LoadEncounter(CResGFF* pRes, CResStruct* pStruct);
    BOOL LoadFromTemplate(const CResRef& cResRef, BOOL bLoadPosition = FALSE,
                          Vector* pvPosition = NULL);
    void SpawnIfAppropriate(OBJECT_ID oidObject = OBJECT_INVALID, float fMultiplier = -1.0f);
    void SetActive(BOOL bActive);
    virtual void EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay);
    void RemoveFromActiveCreatureCount(float fChallengeRating, BOOL bAddToPool);
    virtual CExoLocString& GetFirstName()  // Xbox 0x0027D230
    {
        return m_lsFirstName;
    }

    unsigned short m_nActivateObjectArrayIndex;
    unsigned long m_nFaction;
    CExoLocString m_lsFirstName;
    BOOL m_bActive;
    BOOL m_bReset;
    int m_nResetTime;
    int m_nSpawnOption;
    int m_nDifficulty;
    int m_nDifficultyIndex;
    int m_nRecommendedCreatures;
    int m_nMaxCreatures;
    CExoArrayList<CEncounterListEntry*> m_lstSpawnList;
    int m_nNumberSpawned;
    unsigned long m_nLastHeartbeatScriptCalendarDay;
    unsigned long m_nLastHeartbeatScriptTimeOfDay;
    unsigned long m_nLastCreatureKilledCalendarDay;
    unsigned long m_nLastCreatureKilledTimeOfDay;
    BOOL m_bStarted;
    BOOL m_bExhausted;
    int m_nAreaListMaxSize;
    OBJECT_ID* m_pActivateAreaList;
    int m_nActivateAreaListSize;
    BOOL m_bNewEntry;
    Vector* m_pvActivateVertices;
    int m_nActivateAreaVertexDataSize;
    unsigned long* m_pActivateAreaIndices;
    int m_nActivateAreaVertexCount;
    float m_fMinX;
    float m_fMaxX;
    float m_fMinY;
    float m_fMaxY;
    CEncounterListEntry* m_pEncounterList;
    int m_nNumEncounterListEntries;
    CEncounterSpawnPoint* m_pSpawnPoints;
    int m_nSpawnPointCount;
    int m_nSpawnLevel;
    int m_nRespawns;
    int m_nCurrentSpawns;

    float m_fCreaturePoints;
    float m_fSmallestCreature;
    float m_fAreaPoints;
    float m_fSpawnPool;
    float m_fSpawnPoolActive;
    OBJECT_ID m_oidLastEntered;
    OBJECT_ID m_oidLastLeft;
    CExoString m_asScripts[5];
    CExoArrayList<float>* m_plstFractionalCR;
    int m_nCustomScriptId;
    BOOL m_bPlayerOnly;
    int m_nSpawnsAtCurrentPoint;
    int m_nSpawnsPerPoint;
    int m_nCurrentSpawnPoint;

    static CExoArrayList<float> m_sPowerLookup;

public:

    OBJECT_ID GetLastEntered()
    {
        return m_oidLastEntered;
    }
    OBJECT_ID GetLastLeft()
    {
        return m_oidLastLeft;
    }
    BOOL GetActive()
    {
        return m_bActive;
    }
    int GetDifficulty()
    {
        return m_nDifficulty;
    }
    int GetDifficultyIndex()
    {
        return m_nDifficultyIndex;
    }
    void SetLastEntered(OBJECT_ID nLastEntered)
    {
        m_oidLastEntered = nLastEntered;
    }
    void SetLastLeft(OBJECT_ID nLastLeft)
    {
        m_oidLastLeft = nLastLeft;
    }
    unsigned short GetActivateObjectArrayIndex()
    {
        return m_nActivateObjectArrayIndex;
    }
    void SetActivateObjectArrayIndex(unsigned short nActivateObjectArrayIndex)
    {
        m_nActivateObjectArrayIndex = nActivateObjectArrayIndex;
    }
};

#endif
