#ifndef __NWSSPELLIMPACT_H__
#define __NWSSPELLIMPACT_H__

#include "exobase.h"
#include "math3d.h"
#include "nwsobject.h"

class CResGFF;
class CResStruct;
class CSWSArea;

class CSWSAreaOfEffectObject : public CSWSObject
{
public:

    enum { DEFAULT_SPELL_SAVE_DC = 14 };

    enum { SHAPE_CIRCLE = 0, SHAPE_RECTANGLE = 1 };

    enum { HEARTBEAT_INTERVAL = 6000 };

    enum ScriptIndex
    {
        SCRIPT_HEARTBEAT = 0,
        SCRIPT_USER_DEFINED = 1,
        SCRIPT_ON_ENTER = 2,
        SCRIPT_ON_EXIT = 3
    };
    virtual ~CSWSAreaOfEffectObject();
    virtual CSWSAreaOfEffectObject* AsSWSAreaOfEffectObject() { return this; }  // PC 0x00698BD0 GOG 0x00698980 Xbox 0x0025DD00
    virtual void AIUpdate();
    virtual void EventHandler(unsigned long nEventId, OBJECT_ID oidCaller,
                              void* pEventData, unsigned long nCalendarDay,
                              unsigned long nTimeOfDay);
    virtual unsigned long GetEffectSpellId()  // PC 0x00571A40 GOG 0x00571B70 Xbox 0x00278D90
    {
        return m_EffectSpellId;
    }
    virtual void SetEffectSpellId(unsigned long nSpellId)  // PC 0x00571A50 GOG 0x00571B80 Xbox 0x00278DA0
    {
        m_EffectSpellId = nSpellId;
    }

    CSWSAreaOfEffectObject(OBJECT_ID oidObject);
    void SetShape(unsigned char nShape, float fWidth = 0.0f, float fLength = 0.0f);

    float GetRadius()
    {
        return m_fRadius;
    }

    Vector GetPosition();
    void SetDuration(unsigned char nDurationType, float fDuration = 0.0f);
    void LoadAreaEffect(int nAreaEffectId);
    BOOL LoadEffect(CResGFF* pRes, CResStruct* pStruct);
    BOOL SaveEffect(CResGFF* pRes, CResStruct* pStruct);
    OBJECT_ID GetCreator() { return m_oidCreator; }
    void SetCreator(OBJECT_ID oidCreator);
    BOOL LineSegmentIntersectAreaOfEffect(Vector vStart, Vector vEnd);
    BOOL InAreaOfEffect(Vector vPosition);
    void SetTargetObjID(OBJECT_ID oidTarget);
    void UpdateSubAreas(Vector* pvLastPosition = NULL);
    void RemoveFromSubAreas(BOOL bNotify = FALSE);
    void AddToArea(CSWSArea* pArea, float fX, float fY, float fZ,
                  BOOL bRunScripts = TRUE);
    void RemoveFromArea();
    void JumpToPoint(CSWSArea* pArea, const Vector& vPosition);

    unsigned short m_nObjectIterator;
    int m_nAreaEffectId;
    unsigned char m_nShape;
    unsigned long m_EffectSpellId;
    float m_fRadius;
    float m_fWidth;
    float m_fLength;
    Vector* m_pVertices;
    OBJECT_ID m_oidCreator;
    OBJECT_ID m_oidLinkedToObj;
    OBJECT_ID m_oidLastEntered;
    OBJECT_ID m_oidLastLeft;
    int m_nSpellSaveDC;
    int m_nSpellLevel;

    CExoString m_asScripts[4];
    unsigned long m_nLastHeartbeatScriptCalendarDay;
    unsigned long m_nLastHeartbeatScriptTimeOfDay;
    unsigned long m_nDuration;
    unsigned char m_nDurationType;

public:

    void SetLastEntered(OBJECT_ID nLastEntered)
    {
        m_oidLastEntered = nLastEntered;
    }
    OBJECT_ID GetLastEntered()
    {
        return m_oidLastEntered;
    }
    OBJECT_ID GetLastLeft()
    {
        return m_oidLastLeft;
    }
    void SetLastLeft(OBJECT_ID nLastLeft)
    {
        m_oidLastLeft = nLastLeft;
    }
    unsigned char GetShape()
    {
        return m_nShape;
    }
    int GetAreaEffectId()
    {
        return m_nAreaEffectId;
    }
    int GetSpellSaveDC()
    {
        return m_nSpellSaveDC;
    }
    int GetSpellLevel()
    {
        return m_nSpellLevel;
    }
};

#endif
