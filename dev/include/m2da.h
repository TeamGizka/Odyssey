#ifndef M2DA_H
#define M2DA_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECLinkedList.h"
#include "../Shared/BaseClasses/ECMap.h"
#include "GFFReader.h"
#include "../Shared/WorldDatabase/ResourceProxy.h"

enum
{
    TWODA_APPEARANCE = 2,
    TWODA_BASEITEMS = 6,
    TWODA_COMMANDS = 94,
    TWODA_PROPERTIES = 98,
    TWODA_GLOBALS = 105,
    TWODA_SURVIVAL = 112,
    TWODA_ENGINEEVENTS = 114,
    TWODA_RANGES = 134,
    TWODA_EQUIPMENT_LAYOUT = 161,
    TWODA_EXPERIENCE = 164
};

const int TWODA_COLUMN_ID = 0x66FBC936;
const int TWODA_COLUMN_DECAY_BEHAVIOUR = 0x98BFB469;
const int TWODA_COLUMN_CAN_BLEED = 0x423AD260;
const int TWODA_COLUMN_COMBAT_MODEL_TREE = -561990632;
const int TWODA_COLUMN_DWARF_OFFSET = -432428859;
const int TWODA_COLUMN_NAME = 0xABD5A48D;
const int TWODA_COLUMN_SCRIPT = -214696439;
const int TWODA_COLUMN_NAME_STRREF = 410244073;
const int TWODA_COLUMN_PRIMARY_RANGE = 0x45BD822C;
const int TWODA_COLUMN_RANGE = 0x81F2A384;
const int TWODA_COLUMN_DETECT_LEVEL = 0xAFE43727;
const int TWODA_COLUMN_HOSTILITY = 0x0E855E11;
const int TWODA_COLUMN_RACE = 0x79E65274;
const int TWODA_COLUMN_SUBTYPE = 0x59CC31ED;
const int TWODA_COLUMN_LEVEL = 0xA891EF11;
const int TWODA_COLUMN_STEALTH = 0x7D392386;
const int TWODA_COLUMN_MAX = 0x61D4DEBF;
const int TWODA_COLUMN_XP = 0xA0F02E99;
const int TWODA_COLUMN_COMBAT_RATING = 0xA2CE7725;
const int TWODA_COLUMN_BASE_DAMAGE = 1058702582;
const int TWODA_COLUMN_STRENGTH_MODIFIER = 393353036;
const int TWODA_COLUMN_TAG = -2007530638;
const int TWODA_COLUMN_LAYOUT = 900158400;
const int TWODA_COLUMN_ENABLE_WEAPON_SETS = -1350976932;
const int TWODA_COLUMN_AVAILABLE_EQUIPMENT_SLOTS = -1082876319;
const int TWODA_COLUMN_ADD_BEHAVIOR = -315201910;
const int TWODA_COLUMN_ADD_BEHAVIOR_SELF = 1969837178;

enum
{
    G2DA_COLUMN_NAME = 10000,
    G2DA_COLUMN_HASH = 10001,
    G2DA_COLUMN_LIST = 10002,
    G2DA_ROW_LIST = 10003,
    G2DA_COLUMN_1 = 10005,
    G2DA_COLUMN_TYPE = 10999
};

enum
{
    G2DA_VERSION_0_2 = 0x322E3056
};

enum
{
    TWODA_TYPE_STRING = 0,
    TWODA_TYPE_INT = 1,
    TWODA_TYPE_FLOAT = 2,
    TWODA_TYPE_BOOL = 3
};

class G2DA;

class C2DASource
{
public:
    virtual ~C2DASource()
    {
    }
    virtual bool IsLoaded() const = 0;
    virtual bool Load() = 0;
    virtual bool Unload() = 0;
    virtual int GetColumnCount() const = 0;
    virtual int GetRowCount() const = 0;
    virtual int GetColumnIndex(unsigned int nColumn) = 0;
    virtual int GetRowIndex(int nRowId) = 0;
    virtual bool GetString(int nRowId, unsigned int nColumn, ECBase::ECString& sValue) = 0;
    virtual bool GetFloat(int nRowId, unsigned int nColumn, float& fValue) = 0;
    virtual bool GetInteger(int nRowId, unsigned int nColumn, int& nValue) = 0;
    virtual bool GetBool(int nRowId, unsigned int nColumn, bool& bValue) = 0;
    virtual bool GetStringIndex(int nRow, int nColumn, ECBase::ECString& sValue) = 0;
    virtual bool GetFloatIndex(int nRow, int nColumn, float& fValue) = 0;
    virtual bool GetIntegerIndex(int nRow, int nColumn, int& nValue) = 0;
    virtual bool GetBoolIndex(int nRow, int nColumn, bool& bValue) = 0;
    virtual bool GetStringByRowId(int nRow, unsigned int nColumn, ECBase::ECString& sValue) = 0;
    virtual bool GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue) = 0;
    virtual bool GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue) = 0;
    virtual bool GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue) = 0;
    virtual bool GetColumnType(int nRowId, unsigned int nColumn, int& nType) = 0;
    virtual bool GetColumnTypeIndex(int nRow, int nColumn, int& nType) = 0;
};

class M2DA : public C2DASource
{
public:
    virtual ~M2DA();
    virtual bool IsLoaded() const
    {
        return m_bLoaded;
    }
    virtual bool Load()
    {
        return false;
    }
    virtual bool Unload();
    virtual int GetColumnCount() const
    {
        return m_nColumnCount;
    }
    virtual int GetRowCount() const
    {
        return m_nRowCount;
    }
    virtual int GetColumnIndex(unsigned int nColumn);
    virtual int GetRowIndex(int nRowId);
    virtual bool GetString(int nRowId, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloat(int nRowId, unsigned int nColumn, float& fValue);
    virtual bool GetInteger(int nRowId, unsigned int nColumn, int& nValue);
    virtual bool GetBool(int nRowId, unsigned int nColumn, bool& bValue);
    virtual bool GetStringIndex(int nRow, int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatIndex(int nRow, int nColumn, float& fValue);
    virtual bool GetIntegerIndex(int nRow, int nColumn, int& nValue);
    virtual bool GetBoolIndex(int nRow, int nColumn, bool& bValue);
    virtual bool GetStringByRowId(int nRow, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue);
    virtual bool GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue);
    virtual bool GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue);
    virtual bool GetColumnType(int nRowId, unsigned int nColumn, int& nType);
    virtual bool GetColumnTypeIndex(int nRow, int nColumn, int& nType);

    M2DA(const wchar_t* szName);
    M2DA(const ECBase::ECString& sName);

    bool GetIndices(int nRowId, unsigned int nColumn, int* pRow, int* pColumn);
    void Reset();
    void Clear();
    int AddRow(int nRowId);
    bool MergeTable(G2DA* pTable);
    bool LoadTable(G2DA* pTable, bool bRenumber);
    bool AddTable(const ECBase::ECString& sName, bool bRenumber);
    int AddTables(ECBase::ECLinkedList<ECBase::ECString>* pNames, bool bRenumber);

    ECBase::ECString                    m_sName;
    ECBase::ECDynArray<GFFStructReader> m_aRows;
    ECBase::ECDynArray<G2DA*>           m_aTables;
    int                                 m_nColumnCount;
    int                                 m_nRowCount;
    bool                                m_bLoaded;
};

class G2DA : public C2DASource
{
public:
    virtual ~G2DA();
    virtual bool IsLoaded() const;
    virtual bool Load();
    virtual bool Unload();
    virtual int GetColumnCount() const;
    virtual int GetRowCount() const
    {
        return m_nRowCount;
    }
    virtual int GetColumnIndex(unsigned int nColumn);
    virtual int GetRowIndex(int nRowId);
    virtual bool GetString(int nRowId, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloat(int nRowId, unsigned int nColumn, float& fValue);
    virtual bool GetInteger(int nRowId, unsigned int nColumn, int& nValue);
    virtual bool GetBool(int nRowId, unsigned int nColumn, bool& bValue);
    virtual bool GetStringIndex(int nRow, int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatIndex(int nRow, int nColumn, float& fValue);
    virtual bool GetIntegerIndex(int nRow, int nColumn, int& nValue);
    virtual bool GetBoolIndex(int nRow, int nColumn, bool& bValue);
    virtual bool GetStringByRowId(int nRow, unsigned int nColumn, ECBase::ECString& sValue);
    virtual bool GetFloatByRowId(int nRow, unsigned int nColumn, float& fValue);
    virtual bool GetIntegerByRowId(int nRow, unsigned int nColumn, int& nValue);
    virtual bool GetBoolByRowId(int nRow, unsigned int nColumn, bool& bValue);
    virtual bool GetColumnType(int nRowId, unsigned int nColumn, int& nType);
    virtual bool GetColumnTypeIndex(int nRow, int nColumn, int& nType);

    G2DA(const ECBase::ECString& sName);

    bool GetIndices(int nRowId, unsigned int nColumn, int* pRow, int* pColumn);
    bool GetRow(int nRow, GFFStructReader& row);
    bool RenumberRows(int nFirstRowId);
    void Reset();
    void Release();

    bool             m_bLoaded;
    ECBase::ECString m_sName;
    ResourceProxy    m_Resource;
    GFFReader*       m_pReader;
    int              m_nColumnCount;
    int              m_nRowCount;
};

class CTwoDimArrays
{
public:
    CTwoDimArrays();
    ~CTwoDimArrays();

    bool GetTableId(int nIndex, int& nId);
    bool GetTableName(int nIndex, ECBase::ECString& sName);
    C2DASource* Get2DA(int n2DA);
    C2DASource* Get2DA(const ECBase::ECString& sName);
    int UnloadG2DAs();
    void UnloadM2DAs();
    void AddM2DA(int nIndex, const ECBase::ECString& sName, ECBase::ECLinkedList<ECBase::ECString>* pFiles);
    void LoadM2DAs();
    int LoadG2DAs();

    ECBase::ECMap<unsigned int, C2DASource*> m_G2DAs;
    ECBase::ECMap<unsigned int, C2DASource*> m_M2DAs;
    C2DASource**                             m_ppTables;
    int                                      m_nTableCount;
    M2DA*                                    m_pTableList;
};

extern CTwoDimArrays* g_pTwoDimArrays;

class TwoDimArrayCache
{
public:
    class Entry
    {
    public:
        Entry();
        virtual ~Entry() {}
        virtual void Load() = 0;

        int m_nRow;
        int m_nRefCount;
    };

    virtual Entry* CreateEntry() = 0;
    virtual ~TwoDimArrayCache();

    Entry* GetEntry(int nRow);
};

#endif // M2DA_H
