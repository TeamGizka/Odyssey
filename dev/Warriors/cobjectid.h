#ifndef _COBJECTID_H_
#define _COBJECTID_H_

// The object types of an object id (nwscript OBJECT_TYPE_*)
#define OBJECT_TYPE_INVALID             0
#define OBJECT_TYPE_CONTAINER           1
#define OBJECT_TYPE_CREATURE            2
#define OBJECT_TYPE_DOOR                3
#define OBJECT_TYPE_TRIGGER             4
#define OBJECT_TYPE_PLAYERCREATURE      5
#define OBJECT_TYPE_AREA                7
#define OBJECT_TYPE_PROJECTILE          8
#define OBJECT_TYPE_PLACEABLE           9
#define OBJECT_TYPE_AREAOFEFFECT        10
#define OBJECT_TYPE_WAYPOINT            11
#define OBJECT_TYPE_SOUND               12
#define OBJECT_TYPE_CROWD               13
#define OBJECT_TYPE_STORE               14
#define OBJECT_TYPE_CAMERAWAYPOINT      15

///////////////////////////////////////////////////////////////////////////////
//  CObjectId
//
//  The id of a game object, packed into one 32 bit value:
//
//      bits 27-31  object type
//      bits 19-26  area
//      bit  18     deleted (the slot is free)
//      bit  17     persistent (saved with the area)
//      bits 14-16  wrap count of a non persistent index
//      bits  0-16  index of a persistent object
//      bits  0-13  index of a non persistent object
///////////////////////////////////////////////////////////////////////////////

class CObjectId
{
public:
    static const unsigned long INVALID_ID;
    static const unsigned long MINOBJECTID;
    static const unsigned long MAXOBJECTID;
    static const unsigned long MASK_OBJECTTYPE;
    static const unsigned long SHIFT_OBJECTTYPE;
    static const unsigned long MASK_AREA;
    static const unsigned long SHIFT_AREA;
    static const unsigned long MASK_DELETED;
    static const unsigned long SHIFT_DELETED;
    static const unsigned long MASK_PERSISTANT;
    static const unsigned long SHIFT_PERSISTANT;
    static const unsigned long MASK_NP_WRAP;
    static const unsigned long SHIFT_NP_WRAP;
    static const unsigned long MASK_NP_INDEX;
    static const unsigned long SHIFT_NP_INDEX;
    static const unsigned long MASK_P_INDEX;
    static const unsigned long SHIFT_P_INDEX;

    static const CObjectId INVALID_OID;

    unsigned long m_nId;

    CObjectId()
    {
        m_nId = INVALID_ID;
    }

    CObjectId(unsigned long nId)
    {
        m_nId = nId;
    }

    CObjectId(const CObjectId& oid)
    {
        if (this != &oid)
        {
            m_nId = oid.m_nId;
        }
    }

    CObjectId(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex, int bDeleted, int bPersistant, unsigned long nWrap)
    {
        m_nId = INVALID_ID;
        Set(nArea, nObjectType, nIndex, bDeleted, bPersistant, nWrap);
    }

    CObjectId& operator=(const CObjectId& oid)
    {
        m_nId = oid.m_nId;
        return *this;
    }

    int operator==(const CObjectId& oid) const { return m_nId == oid.m_nId; }
    int operator!=(const CObjectId& oid) const { return m_nId != oid.m_nId; }

    unsigned long GetId() const { return m_nId; }
    int IsValid() const { return m_nId != INVALID_ID; }
    void Invalidate() { m_nId = INVALID_ID; }

    unsigned long GetObjectType() const { return (m_nId & MASK_OBJECTTYPE) >> SHIFT_OBJECTTYPE; }
    unsigned long GetArea() const { return (m_nId & MASK_AREA) >> SHIFT_AREA; }
    int GetDeleted() const { return (m_nId & MASK_DELETED) != 0; }
    int GetPersistant() const { return (m_nId & MASK_PERSISTANT) != 0; }
    unsigned long GetWrap() const
    {
        if (m_nId & MASK_PERSISTANT)
        {
            return 0;
        }
        return (m_nId & MASK_NP_WRAP) >> SHIFT_NP_WRAP;
    }

    unsigned long GetIndex() const
    {
        if (m_nId & MASK_PERSISTANT)
        {
            return (m_nId & MASK_P_INDEX) >> SHIFT_P_INDEX;
        }
        return (m_nId & MASK_NP_INDEX) >> SHIFT_NP_INDEX;
    }

    void SetArea(unsigned long nArea)
    {
        if (m_nId == INVALID_ID)
        {
            m_nId = 0;
        }
        m_nId &= ~MASK_AREA;
        m_nId |= (nArea << SHIFT_AREA) & MASK_AREA;
    }

    void SetObjectType(unsigned long nObjectType)
    {
        if (m_nId == INVALID_ID)
        {
            m_nId = 0;
        }
        m_nId &= ~MASK_OBJECTTYPE;
        m_nId |= (nObjectType << SHIFT_OBJECTTYPE) & MASK_OBJECTTYPE;
    }

    void SetIndex(unsigned long nIndex)
    {
        if (m_nId == INVALID_ID)
        {
            m_nId = 0;
        }
        if (m_nId & MASK_PERSISTANT)
        {
            m_nId &= ~MASK_P_INDEX;
            m_nId |= (nIndex << SHIFT_P_INDEX) & MASK_P_INDEX;
        }
        else
        {
            m_nId &= ~MASK_NP_INDEX;
            m_nId |= (nIndex << SHIFT_NP_INDEX) & MASK_NP_INDEX;
        }
    }

    void SetDeleted(int bDeleted)
    {
        if (m_nId == INVALID_ID)
        {
            m_nId = 0;
        }
        if (bDeleted)
        {
            m_nId |= MASK_DELETED;
        }
        else
        {
            m_nId &= ~MASK_DELETED;
        }
    }

    void SetPersistant(int bPersistant)
    {
        if (m_nId == INVALID_ID)
        {
            m_nId = 0;
        }
        if (bPersistant)
        {
            m_nId |= MASK_PERSISTANT;
        }
        else
        {
            m_nId &= ~MASK_PERSISTANT;
        }
    }

    void SetWrap(unsigned long nWrap)
    {
        if (m_nId == INVALID_ID)
        {
            m_nId = 0;
        }
        if ((m_nId & MASK_PERSISTANT) == 0)
        {
            m_nId &= ~MASK_NP_WRAP;
            m_nId |= (nWrap << SHIFT_NP_WRAP) & MASK_NP_WRAP;
        }
    }

    void Set(unsigned long nArea, unsigned long nObjectType, unsigned long nIndex, int bDeleted, int bPersistant, unsigned long nWrap)
    {
        SetArea(nArea);
        SetObjectType(nObjectType);
        SetIndex(nIndex);
        SetDeleted(bDeleted);
        SetPersistant(bPersistant);
        SetWrap(nWrap);
    }
};

#endif
