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
    unsigned int m_nStructIndex;
};

class CResList
{
public:
    CResList()
    {
        m_nStructIndex = 0xFFFFFFFF;
        m_nFieldIndex = 0xFFFFFFFF;
    }
    unsigned int m_nStructIndex;
    unsigned int m_nFieldIndex;
};

#define RESGFF_MAX_STRUCT_DEPTH 16

// The open structures of a file, from the top down.
class CResStructStack
{
public:
    CResStructStack() { m_nDepth = 0; }

    CResStruct m_aStructs[RESGFF_MAX_STRUCT_DEPTH];
    int m_nDepth;
};










class CResGFFHeader
{
public:
    unsigned int m_nFileType;
    unsigned int m_nFileVersion;
    unsigned int m_nStructOffset;
    unsigned int m_nStructCount;
    unsigned int m_nFieldOffset;
    unsigned int m_nFieldCount;
    unsigned int m_nLabelOffset;
    unsigned int m_nLabelCount;
    unsigned int m_nDataFieldOffset;
    unsigned int m_nDataFieldCount;
    unsigned int m_nDataLayoutFieldOffset;
    unsigned int m_nDataLayoutFieldCount;
    unsigned int m_nDataLayoutListOffset;
    unsigned int m_nDataLayoutListCount;
};

class CResGFFStruct
{
public:
    unsigned int m_nType;
    unsigned int m_nDataOrDataOffset;
    unsigned int m_nFieldCount;
};

class CResGFFField
{
public:
    unsigned int m_nType;
    unsigned int m_nLabelIndex;
    union
    {
        unsigned int m_nDataOrDataOffset;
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
    unsigned int m_anName[4];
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
    CResGFFStruct* GetStruct(CResStruct* pStructure)
    {
        if (pStructure != NULL && m_pHeader != NULL && m_pStruct != NULL &&
            pStructure->m_nStructIndex < m_pHeader->m_nStructCount)
        {
            return &m_pStruct[pStructure->m_nStructIndex];
        }
        return NULL;
    }

    CResGFFField* GetField(CResGFFStruct* pStruct, unsigned long nIndex);
    CResGFFField* GetField(CResStruct* pStructure, unsigned long nIndex);
    unsigned char* GetDataField(CResGFFField* pField, unsigned long& nSize);
    unsigned char* GetDataLayoutList(CResGFFField* pField,
                                     unsigned long& nSize);

    int InitializeForWriting();
    int AddStruct(unsigned long nStructType);
    int AddLabel(char* szLabel);
    unsigned char* AddDataField(unsigned long nOldOffset,
                                unsigned long nOldSize, unsigned long nSize);
    unsigned char* AddDataLayoutField(unsigned long nOldOffset,
                                      unsigned long nOldSize,
                                      unsigned long nSize);
    unsigned char* AddDataLayoutList(unsigned long nOldOffset,
                                     unsigned long nOldSize,
                                     unsigned long nSize);
    int GetFileData(char* szFileName);
    int GetElementType(CResStruct* pStructure);
    unsigned int GetFieldCount(CResStruct* pStructure);
    BOOL GetTopLevelStruct(CResStruct* pStructure);
    BOOL CreateGFFFile(CResStruct* pStructure, const CExoString& sFileType);
    BOOL WriteGFFData(CExoFile& file, unsigned long& nSize);
    BOOL WriteGFFFile(char* szFileName);
    BOOL WriteGFFToPointer(void** ppData, int& nSize);
    int GetTotalSize();
    unsigned int GetFieldByLabel(CResStruct* pStructure, char* szLabel);
    CResGFFField* AddField(CResStruct* pStructure, char* szLabel,
                           unsigned long nFieldType);
    int GetFieldType(CResStruct* pStructure, char* szLabel,
                     unsigned long nIndex);
    unsigned int GetFieldSize(CResStruct* pStructure, char* szLabel,
                               unsigned long nIndex);

    BOOL GetList(CResList* pList, CResStruct* pStructure, char* szLabel);
    unsigned int GetListCount(CResList* pList);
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
                                int& bSuccess, unsigned char nDefault);
    char ReadFieldCHAR(CResStruct* pStructure, char* szLabel, int& bSuccess,
                       char nDefault);
    unsigned short ReadFieldWORD(CResStruct* pStructure, char* szLabel,
                                 int& bSuccess, unsigned short nDefault);
    short ReadFieldSHORT(CResStruct* pStructure, char* szLabel, int& bSuccess,
                         short nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStructure, char* szLabel,
                                 int& bSuccess, unsigned long nDefault);
    int ReadFieldINT(CResStruct* pStructure, char* szLabel, int& bSuccess,
                     int nDefault);
    float ReadFieldFLOAT(CResStruct* pStructure, char* szLabel, int& bSuccess,
                         float fDefault);
    unsigned __int64 ReadFieldDWORD64(CResStruct* pStructure, char* szLabel,
                                      int& bSuccess, unsigned __int64 nDefault);
    CResRef ReadFieldCResRef(CResStruct* pStructure, char* szLabel,
                             int& bSuccess, const CResRef& cDefault);
    CExoString ReadFieldCExoString(CResStruct* pStructure, char* szLabel,
                                   int& bSuccess, const CExoString& sDefault);
    CExoLocString ReadFieldCExoLocString(CResStruct* pStructure, char* szLabel,
                                         int& bSuccess,
                                         const CExoLocString& lsDefault);
    Quaternion ReadFieldQuaternion(CResStruct* pStructure, char* szLabel,
                                   int& bSuccess, const Quaternion& qDefault);
    Vector ReadFieldVector(CResStruct* pStructure, char* szLabel,
                           int& bSuccess, const Vector& vDefault);
    void* ReadFieldVOID(CResStruct* pStructure, void* pBuffer,
                        unsigned long nSize, char* szLabel, int& bSuccess,
                        void* pDefault);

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

    void Pack(unsigned char nFlag, unsigned long nSize);
    BOOL WriteGFFFile(const CExoString& sFileName, RESTYPE nResType);
    unsigned int ByteSwap(unsigned int nValue);
    unsigned __int64 ByteSwap64(unsigned __int64 nValue);
    char* GetLabel(CResStruct* pStructure, unsigned long nIndex);
    void* GetDataLayoutField(CResGFFField* pField, unsigned long& nSize);
    unsigned int GetFieldCount(CResGFFStruct* pStruct);
    BOOL IsDataInPlace(unsigned int nType);
    void GetGFFFileInfo(CExoString* psFileType, CExoString* psFileVersion);
    BOOL GetDataFromPointer(void* pData, int nDataSize);
    void SetFileType(char* szFileType);
    char* GetFieldLabel(CResStruct* pStructure, unsigned long nIndex);
    char* GetFieldStringID(CResStruct* pStructure, unsigned long nIndex);
    __int64 ReadFieldINT64(CResStruct* pStructure, char* szLabel, int& bSuccess, __int64 nDefault);
    int SetFieldINT(CResStruct* pStructure, char* szLabel, int& bSuccess, int nValue);
    double ReadFieldDOUBLE(CResStruct* pStructure, char* szLabel, int& bSuccess, double fDefault);
    BOOL WriteFieldINT64(CResStruct* pStructure, __int64 nValue, char* szLabel);
    BOOL WriteFieldDOUBLE(CResStruct* pStructure, double fValue, char* szLabel);
    BOOL GetLoaded() { return m_bLoaded; }

    static char* VERSION;

    unsigned int m_nStructAllocInc;
    unsigned int m_nFieldAllocInc;
    unsigned int m_nLabelAllocInc;
    unsigned int m_nDataFieldAllocInc;
    unsigned int m_nDataLayoutFieldAllocInc;
    unsigned int m_nDataLayoutListAllocInc;
    CResGFFHeader* m_pHeader;
    CResGFFStruct* m_pStruct;
    unsigned int m_nStructAllocated;
    CResGFFField* m_pField;
    unsigned int m_nFieldAllocated;
    CResGFFLabel* m_pLabel;
    unsigned int m_nLabelAllocated;
    unsigned char* m_pDataField;
    unsigned int m_nDataFieldAllocated;
    unsigned char* m_pDataLayoutField;
    unsigned int m_nDataLayoutFieldAllocated;
    unsigned int m_nDataLayoutFieldWasted;
    unsigned char* m_pDataLayoutList;
    unsigned int m_nDataLayoutListAllocated;
    unsigned int m_nDataLayoutListWasted;
    unsigned char m_aLabelBuffer[16];
    char m_cFlags;
    char m_szFileType[4];
    unsigned char m_aPad91[3];
    BOOL m_bLoaded;
    BOOL m_bResourceLoaded;
    BOOL m_bSelfDemanded;
};

#endif
