#ifndef CAREA_H
#define CAREA_H

#include "cgameobject.h"
#include "Message.h"
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECMap.h"
#include "../Shared/Math/Vector.h"
#include "resare.h"
#include "../SmartData/SmartObject.h"
#include "SEffectsHolder.h"

class CCObject;
class IAreaLayout;

class CCCreature;

class IKDNode
{
public:
    virtual ~IKDNode() {}
    virtual int IsBranch() const = 0;
};

struct KDCreatureEntry
{
    CCCreature* m_pCreature;
    int         m_nFlags;
};

class KDCreatureNode : public IKDNode
{
public:
    KDCreatureNode();
    virtual ~KDCreatureNode()
    {
        m_pNextByY = 0;
        m_pNextByX = 0;
    }
    virtual int IsBranch() const { return 0; }
    KDCreatureEntry GetEntry() const;

    KDCreatureEntry m_Entry;
    KDCreatureNode* m_pNextByX;
    KDCreatureNode* m_pNextByY;
};

struct KDCreatureList
{
    KDCreatureNode* m_pHead;
    KDCreatureNode* m_pTail;
    unsigned int    m_nCount;
};

class KDCreatureBranch : public IKDNode
{
public:
    KDCreatureBranch();
    virtual int IsBranch() const;
    void GetSplit(int& a_nAxis, float& a_fSplit) const;

    IKDNode* m_pLeft;
    IKDNode* m_pRight;
    float    m_fSplit;
    int      m_nAxis;
    int      m_nCreatureCount;
    int      m_aMin[4];
    int      m_aMax[4];
};

class KDCreatureTree
{
public:
    static void LinkNodes(KDCreatureNode** a_apNodes, unsigned int a_nCount, int a_bByX);
    static void PartitionList(KDCreatureList& a_List, int a_bByY, float a_fSplit, unsigned int a_nMaxLow, KDCreatureList& a_Low, KDCreatureList& a_High);
    static void SplitList(KDCreatureList& a_List, int a_bByY, KDCreatureList& a_Low, KDCreatureList& a_High);
};

class OnMinimapScaleChangedMessage : public Messages::Message
{
public:
    static Messages::MessageType* GetStaticType()
    {
        static Messages::MessageType s_Type(Messages::Message::GetStaticType());
        return &s_Type;
    }
    OnMinimapScaleChangedMessage(float a_fScale = 1.0f) : m_fScale(a_fScale) {}
    virtual Messages::MessageType* GetType() const;
    virtual Messages::Message* Clone() const;
    virtual void RegisterType() const;
    virtual const ECBase::ECString& GetName() const;

    float m_fScale;
};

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

class CCArea : public CGameObject, public CResARE, public SEffectsHolder, public SmartData::SmartObject
{
public:
    bool IsLoaded() const;
    virtual void GetDebugString(ECBase::ECString& sDebug);
    virtual int ApplyVisualEffect(CCEffect* pEffect);
    virtual int HandleNewVisualEffect(void* pVisualEffect, int nEffectId, int nTarget, const Vector3* pSource, const Vector3* pTarget);
    CResRef GetResRef() const { return m_cResRef; }
    float ComputeZValue(const Vector3& vPosition, int nFlags, Vector3& vNormal);
    CCRoom* GetRoomAt(const Vector3& vPosition);
    int UpdatePositionInObjectsArray(CGameObject* pObject);
    typedef ECBase::ECMap<int, ECBase::ECDynArray<unsigned int>*> TeamMap;

    TeamMap* GetTeams(int nObjectType);
    void AddObject(CCObject* pObject, int nTeamId);
    void RemoveObject(CCObject* pObject, int nTeamId);
    void UpdateObjectRoom(CCRoom* pRoom);
    static bool GetFirstObjectInModule(unsigned int& nId);
    static bool GetNextObjectInModule(unsigned int& nId);
    void UpdatePlayerRoom(CCRoom* pRoom);
    void OnObjectAdded(unsigned int nId, bool bNotify);
    void OnObjectRemoved(unsigned int nId);
    void ProcessScriptEvent(void* pEvent);
    bool HandleMessage(const OnMinimapScaleChangedMessage& a_Message);
    static Messages::MessageType* GetStaticType();
    virtual void RegisterMessageHandlers();
    CCRoom* GetRoomWithID(int a_nRoomId);
    int GetRoomIdAt(const Vector3& vPosition);
    CCRoom* GetRoom(int a_nIndex);
    int GetRoomCount();
    bool IsChunked() const;
    static bool IsCurrentAreaRoomBased();
    void RemoveCreature(IKDNode* a_pNode, CCCreature* a_pCreature);
    void RemoveCreatureFromTree(CCCreature* a_pCreature);
    void DestroyAreaObject(unsigned int nId);
    CCObject* GetAreaObject(unsigned int nId);
    void DestroyOwnedObjects();
    int GetFirstObjectInArea(unsigned int& nId);
    int GetNextObjectInArea(unsigned int& nId);
    int GetFirstObjectIndiceByX(int* pnIndex, float fX);
    void DeleteAreaObject(unsigned int nId);
    void RemoveOwnedObject(unsigned int nId);
    void DeleteAreaObjects();
    void RemoveAreaObject(unsigned int nId);
    void RemoveObjectFromArea(unsigned int nId);
    void AddOwnedObject(unsigned int nId);
    void AddAreaObject(unsigned int nId);
    void AddObjectToArea(unsigned int nId);
    void RunEventScript(CScriptEvent* pEvent, ECBase::ECString* psScript);
    void RunScript(CScriptEvent* pEvent);
    void ApplyObjectAppearances();

    unsigned char m_aLoadState[84];
    ECBase::ECString m_sName;
    unsigned char m_aLoadData[124];
    ECBase::ECMap<int, TeamMap*> m_Teams;
    unsigned char m_aTeamState[8];
    bool          m_bLoading;
    unsigned char m_aAreaState[43];
    AreaFlags     m_Flags;
    unsigned char m_aAreaData[284];
    ECBase::ECString m_sScript;
    unsigned char m_aScriptState[28];
    CScriptEvent* m_pCurrentEvent;
    unsigned char m_aLightingState[428];
    float         m_fMinimapScale;
    unsigned char m_aMinimapState[12];
    IKDNode*      m_pCreatureTree;
    unsigned char m_aMinimapData[164];
    void*         m_pAreaLighting;
    unsigned char m_aLayoutState[40];
    IAreaLayout*  m_pAreaLayout;
    unsigned char m_aAreaObjectState[20];
    ECBase::ECDynArray<unsigned int> m_aOwnedObjects;
    ECBase::ECDynArray<unsigned int> m_aAreaObjects;
    ECBase::ECDynArray<unsigned int> m_aGameObjects;
    unsigned char m_aObjectListState[16];
    int           m_nPosGameObjects;
    unsigned char m_aAreaTail[52];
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
    unsigned char m_aEventState[288];
    bool          m_bScriptDebuggerEnabled;
    unsigned char m_aDebuggerState[503];
    void*         m_pCurrentEvent;
    unsigned char m_aTutorialState[260];
    TutorialControl* m_pTutorialControl;
};

#endif // CAREA_H
