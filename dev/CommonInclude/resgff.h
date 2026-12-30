#ifndef __RESGFF_H__
#define __RESGFF_H__

// The type of a field
#define GFF_FIELD_TYPE_BYTE             0
#define GFF_FIELD_TYPE_CHAR             1
#define GFF_FIELD_TYPE_WORD             2
#define GFF_FIELD_TYPE_DWORD            4
#define GFF_FIELD_TYPE_INT              5
#define GFF_FIELD_TYPE_DWORD64          6
#define GFF_FIELD_TYPE_FLOAT            8
#define GFF_FIELD_TYPE_CEXOSTRING       10
#define GFF_FIELD_TYPE_CRESREF          11
#define GFF_FIELD_TYPE_VOID             13
#define GFF_FIELD_TYPE_STRUCT           14
#define GFF_FIELD_TYPE_LIST             15
#define GFF_FIELD_TYPE_ORIENTATION      16
#define GFF_FIELD_TYPE_VECTOR           17
#define GFF_FIELD_TYPE_STRREF           18
#define GFF_FIELD_TYPE_SHORT         3
#define GFF_FIELD_TYPE_INT64         7
#define GFF_FIELD_TYPE_DOUBLE        9
#define GFF_FIELD_TYPE_CEXOLOCSTRING 12
#define RESGFF_LABEL_LENGTH          16

class CExoFile;
class CExoLocString;
class CResRef;
#include "exobase.h"
#include "exoresman.h"

#include "../Math3D/math3d.h"

class CResStruct
{
public:
    CResStruct() { m_nStructIndex = 0xFFFFFFFF; }
    unsigned long m_nStructIndex;
};

class CResList
{
public:
    CResList()
    {
        m_nStructIndex = 0xFFFFFFFF;
        m_nFieldIndex = 0xFFFFFFFF;
    }
    unsigned long m_nStructIndex;
    unsigned long m_nFieldIndex;
};





class CResGFFHeader
{
public:
    unsigned long m_nFileType;
    unsigned long m_nFileVersion;
    unsigned long m_nStructOffset;
    unsigned long m_nStructCount;
    unsigned long m_nFieldOffset;
    unsigned long m_nFieldCount;
    unsigned long m_nLabelOffset;
    unsigned long m_nLabelCount;
    unsigned long m_nDataFieldOffset;
    unsigned long m_nDataFieldCount;
    unsigned long m_nDataLayoutFieldOffset;
    unsigned long m_nDataLayoutFieldCount;
    unsigned long m_nDataLayoutListOffset;
    unsigned long m_nDataLayoutListCount;
};

class CResGFFStruct
{
public:
    unsigned long m_nType;
    unsigned long m_nDataOrDataOffset;
    unsigned long m_nFieldCount;
};

class CResGFFField
{
public:
    unsigned long m_nType;
    unsigned long m_nLabelIndex;
    union
    {
        unsigned long m_nDataOrDataOffset;
        unsigned char m_nByte;
        char m_cChar;
        unsigned short m_nWord;
        short m_nShort;
        float m_fFloat;
    };
};

class CResGFFLabel
{
public:
    unsigned long m_anName[4];
};

class CResGFF : public CRes
{
public:
    static const int STRUCT_STARTSIZE;
    static const int FIELD_STARTSIZE;
    static const int LABEL_STARTSIZE;
    static const int DATAFIELD_STARTSIZE;
    static const int DATALAYOUTFIELD_STARTSIZE;
    static const int DATALAYOUTLIST_STARTSIZE;

    enum { FIELD_BYTE = 0, FIELD_DWORD = 4, FIELD_INT = 5, FIELD_FLOAT = 8, FIELD_STRUCT = 14, FIELD_INDEX_INVALID = 0xFFFFFFFF };

    CResGFF();
    CResGFF(RESTYPE nResType, char* szFileType, const CResRef& cResRef);
    virtual ~CResGFF();

    virtual BOOL OnResourceFreed();
    virtual BOOL OnResourceServiced();

    void ReleaseResource();
    CResGFFStruct* GetStruct(CResStruct* pStructure);

    CResGFFField* GetField(CResGFFStruct* pStruct, unsigned long nIndex);
    CResGFFField* GetField(CResStruct* pStructure, unsigned long nIndex);
    unsigned char* GetDataField(CResGFFField* pField, unsigned long& nSize);
    unsigned char* GetDataLayoutList(CResGFFField* pField,
                                     unsigned long& nSize);

    int InitializeForWriting();
    unsigned long AddStruct(unsigned long nStructType);
    unsigned long AddLabel(char* szLabel);
    unsigned char* AddDataField(unsigned long nOldOffset,
                                unsigned long nOldSize, unsigned long nSize);
    unsigned char* AddDataLayoutField(unsigned long nOldOffset,
                                      unsigned long nOldSize,
                                      unsigned long nSize);
    unsigned char* AddDataLayoutList(unsigned long nOldOffset,
                                     unsigned long nOldSize,
                                     unsigned long nSize);
    int GetFileData(char* szFileName);
    unsigned long GetElementType(CResStruct* pStructure);
    unsigned long GetFieldCount(CResStruct* pStructure);
    BOOL GetTopLevelStruct(CResStruct* pStructure);
    BOOL CreateGFFFile(CResStruct* pStructure, const CExoString& sFileType);
    BOOL WriteGFFData(CExoFile& file, unsigned long& nSize);
    BOOL WriteGFFFile(char* szFileName);
    BOOL WriteGFFToPointer(void** ppData, int& nSize);
    unsigned long GetTotalSize();
    unsigned long GetFieldByLabel(CResStruct* pStructure, char* szLabel);
    CResGFFField* AddField(CResStruct* pStructure, char* szLabel,
                           unsigned long nFieldType);
    unsigned long GetFieldType(CResStruct* pStructure, char* szLabel,
                               unsigned long nIndex);
    unsigned long GetFieldSize(CResStruct* pStructure, char* szLabel,
                               unsigned long nIndex);

    BOOL GetList(CResList* pList, CResStruct* pStructure, char* szLabel);
    unsigned long GetListCount(CResList* pList);
    BOOL GetListElement(CResStruct* pStructure, CResList* pList,
                        unsigned long nIndex);
    BOOL GetStructFromStruct(CResStruct* pNewStruct, CResStruct* pParent,
                             char* szLabel);
    BOOL AddStructToStruct(CResStruct* pNewStruct, CResStruct* pParent,
                           char* szLabel, unsigned long nStructType);
    BOOL AddList(CResList* pList, CResStruct* pStructure, char* szLabel);
    BOOL AddListElement(CResStruct* pStructure, CResList* pList,
                        unsigned long nStructType);

    unsigned char ReadFieldBYTE(CResStruct* pStructure, char* szLabel,
                                BOOL& bSuccess, unsigned char nDefault = 0);
    char ReadFieldCHAR(CResStruct* pStructure, char* szLabel, BOOL& bSuccess,
                       char nDefault = 0);
    unsigned short ReadFieldWORD(CResStruct* pStructure, char* szLabel,
                                 BOOL& bSuccess, unsigned short nDefault = 0);
    short ReadFieldSHORT(CResStruct* pStructure, char* szLabel, BOOL& bSuccess,
                         short nDefault);
    unsigned long ReadFieldDWORD(CResStruct* pStructure, char* szLabel,
                                 BOOL& bSuccess, unsigned long nDefault = 0);
    int ReadFieldINT(CResStruct* pStructure, char* szLabel, BOOL& bSuccess,
                     int nDefault = 0);
    float ReadFieldFLOAT(CResStruct* pStructure, char* szLabel, BOOL& bSuccess,
                         float fDefault = 0.0f);
    unsigned __int64 ReadFieldDWORD64(CResStruct* pStructure, char* szLabel,
                                      BOOL& bSuccess, unsigned __int64 nDefault = 0);
    CResRef ReadFieldCResRef(CResStruct* pStructure, char* szLabel,
                             BOOL& bSuccess, const CResRef& cDefault = "");
    CExoString ReadFieldCExoString(CResStruct* pStructure, char* szLabel,
                                   BOOL& bSuccess, const CExoString& sDefault = "");
    CExoLocString ReadFieldCExoLocString(CResStruct* pStructure, char* szLabel,
                                         BOOL& bSuccess,
                                         const CExoLocString& lsDefault = CExoLocString());
    Quaternion ReadFieldQuaternion(CResStruct* pStructure, char* szLabel,
                                   BOOL& bSuccess, const Quaternion& qDefault);
    Vector ReadFieldVector(CResStruct* pStructure, char* szLabel,
                           BOOL& bSuccess, const Vector& vDefault);
    void* ReadFieldVOID(CResStruct* pStructure, void* pBuffer,
                        unsigned long nSize, char* szLabel, BOOL& bSuccess,
                        void* pDefault = NULL);

    BOOL WriteFieldBYTE(CResStruct* pStructure, unsigned char nValue,
                        char* szLabel);
    BOOL WriteFieldCHAR(CResStruct* pStructure, char cValue, char* szLabel);
    BOOL WriteFieldWORD(CResStruct* pStructure, unsigned short wValue,
                        char* szLabel);
    BOOL WriteFieldSHORT(CResStruct* pStructure, short nValue, char* szLabel);
    BOOL WriteFieldDWORD(CResStruct* pStructure, unsigned long lValue,
                         char* szLabel);
    BOOL WriteFieldINT(CResStruct* pStructure, int nValue, char* szLabel);
    BOOL WriteFieldDWORD64(CResStruct* pStructure, unsigned __int64 nValue,
                           char* szLabel);
    BOOL WriteFieldFLOAT(CResStruct* pStructure, float fValue, char* szLabel);
    BOOL WriteFieldBYTE(CResStruct* pStructure, unsigned char nValue, char* szLabel,
                        unsigned char nDefault)
    {
        if (nValue == nDefault)
            return TRUE;
        return WriteFieldBYTE(pStructure, nValue, szLabel);
    }
    BOOL WriteFieldDWORD64(CResStruct* pStructure, unsigned __int64 nValue, char* szLabel,
                           unsigned __int64 nDefault)
    {
        if (nValue == nDefault)
            return TRUE;
        return WriteFieldDWORD64(pStructure, nValue, szLabel);
    }
    BOOL WriteFieldCResRef(CResStruct* pStructure, const CResRef& cValue,
                           char* szLabel);
    BOOL WriteFieldCExoString(CResStruct* pStructure, const CExoString& sValue,
                              char* szLabel);
    BOOL WriteFieldCExoLocString(CResStruct* pStructure,
                                 const CExoLocString& lsValue, char* szLabel);
    BOOL WriteFieldWORD(CResStruct* pStructure, unsigned short wValue,
                        char* szLabel, unsigned short wDefault)
    {
        if (wValue == wDefault)
            return TRUE;
        return WriteFieldWORD(pStructure, wValue, szLabel);
    }
    BOOL WriteFieldDWORD(CResStruct* pStructure, unsigned long lValue,
                         char* szLabel, unsigned int lDefault)
    {
        if (lValue == lDefault)
            return TRUE;
        return WriteFieldDWORD(pStructure, lValue, szLabel);
    }
    BOOL WriteFieldINT(CResStruct* pStructure, int nValue, char* szLabel,
                       int nDefault)
    {
        if (nValue == nDefault)
            return TRUE;
        return WriteFieldINT(pStructure, nValue, szLabel);
    }
    BOOL WriteFieldFLOAT(CResStruct* pStructure, float fValue, char* szLabel,
                         float fDefault)
    {
        if (fValue == fDefault)
            return TRUE;
        return WriteFieldFLOAT(pStructure, fValue, szLabel);
    }
    BOOL WriteFieldCResRef(CResStruct* pStructure, const CResRef& cValue,
                           char* szLabel, const CResRef& cDefault)
    {
        if (cValue == cDefault)
            return TRUE;
        return WriteFieldCResRef(pStructure, cValue, szLabel);
    }
    BOOL WriteFieldCExoString(CResStruct* pStructure, const CExoString& sValue,
                              char* szLabel, const CExoString& sDefault)
    {
        if (sValue == sDefault)
            return TRUE;
        return WriteFieldCExoString(pStructure, sValue, szLabel);
    }
    BOOL WriteFieldCExoLocString(CResStruct* pStructure,
                                 const CExoLocString& lsValue, char* szLabel,
                                 const CExoLocString& lsDefault)
    {
        if (lsValue.QuickCompare(lsDefault))
            return TRUE;
        return WriteFieldCExoLocString(pStructure, lsValue, szLabel);
    }
    BOOL WriteFieldVOID(CResStruct* pStructure, const void* pData,
                        unsigned long nSize, char* szLabel);
    BOOL WriteFieldQuaternion(CResStruct* pStructure, const Quaternion& qValue,
                              char* szLabel);
    BOOL WriteFieldVector(CResStruct* pStructure, const Vector& vValue,
                          char* szLabel);
    BOOL WriteFieldQuaternion(CResStruct* pStructure, const Quaternion& qValue,
                              char* szLabel, const Quaternion& qDefault)
    {
        if (qValue.m_fX == qDefault.m_fX && qValue.m_fY == qDefault.m_fY &&
            qValue.m_fZ == qDefault.m_fZ && qValue.m_fW == qDefault.m_fW)
            return TRUE;
        return WriteFieldQuaternion(pStructure, qValue, szLabel);
    }
    BOOL WriteFieldVector(CResStruct* pStructure, const Vector& vValue,
                          char* szLabel, const Vector& vDefault)
    {
        if (equal(vValue, vDefault))
            return TRUE;
        return WriteFieldVector(pStructure, vValue, szLabel);
    }

    void Pack(unsigned char nFlag = 0, unsigned long nSize = 0);
    BOOL WriteGFFFile(const CExoString& sFileName, RESTYPE nResType);
    unsigned long ByteSwap(unsigned long nValue);
    unsigned __int64 ByteSwap64(unsigned __int64 nValue);
    char* GetLabel(CResStruct* pStructure, unsigned long nIndex);
    void* GetDataLayoutField(CResGFFField* pField, unsigned long& nSize);
    unsigned long GetFieldCount(CResGFFStruct* pStruct);
    BOOL IsDataInPlace(unsigned long nType);
    void GetGFFFileInfo(CExoString* psFileType, CExoString* psFileVersion);
    BOOL GetDataFromPointer(void* pData, int nDataSize);
    void SetFileType(char* szFileType);
    char* GetFieldLabel(CResStruct* pStructure, unsigned long nIndex);
    char* GetFieldStringID(CResStruct* pStructure, unsigned long nIndex);
    __int64 ReadFieldINT64(CResStruct* pStructure, char* szLabel, BOOL& bSuccess, __int64 nDefault);
    int SetFieldINT(CResStruct* pStructure, char* szLabel, BOOL& bSuccess, int nValue);
    double ReadFieldDOUBLE(CResStruct* pStructure, char* szLabel, BOOL& bSuccess, double fDefault);
    BOOL WriteFieldINT64(CResStruct* pStructure, __int64 nValue, char* szLabel);
    BOOL WriteFieldDOUBLE(CResStruct* pStructure, double fValue, char* szLabel);
    BOOL GetLoaded() { return m_bLoaded; }

    static char* VERSION;

    unsigned long m_nStructAllocInc;
    unsigned long m_nFieldAllocInc;
    unsigned long m_nLabelAllocInc;
    unsigned long m_nDataFieldAllocInc;
    unsigned long m_nDataLayoutFieldAllocInc;
    unsigned long m_nDataLayoutListAllocInc;
    CResGFFHeader* m_pHeader;
    CResGFFStruct* m_pStruct;
    unsigned long m_nStructAllocated;
    CResGFFField* m_pField;
    unsigned long m_nFieldAllocated;
    CResGFFLabel* m_pLabel;
    unsigned long m_nLabelAllocated;
    unsigned char* m_pDataField;
    unsigned long m_nDataFieldAllocated;
    unsigned char* m_pDataLayoutField;
    unsigned long m_nDataLayoutFieldAllocated;
    unsigned long m_nDataLayoutFieldWasted;
    unsigned char* m_pDataLayoutList;
    unsigned long m_nDataLayoutListAllocated;
    unsigned long m_nDataLayoutListWasted;
    unsigned char m_aLabelBuffer[RESGFF_LABEL_LENGTH];
    char m_cFlags;
    char m_szFileType[4];
    unsigned char m_aPad91[3];
    BOOL m_bLoaded;
    BOOL m_bResourceLoaded;
    BOOL m_bSelfDemanded;
};

#endif
