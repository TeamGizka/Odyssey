#ifndef RESGFF_H
#define RESGFF_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/TlkString.h"
#include "../Shared/WorldDatabase/ResourceProxy.h"

typedef int BOOL;
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif

class CResRef
{
public:
    CResRef();
    CResRef(const char* pName);
    CResRef(const void* pData, unsigned char nLength);
    bool IsBlank() const;
    void GetString(ECBase::ECString& sValue) const;
    char* GetResRefStr() const;
    CResRef operator=(const CResRef& cResRef);

    char m_resRefLowerCase[33];
    char m_resRef[32];
};

struct CResStruct
{
    unsigned long m_nStructIndex;
};

struct CResList
{
    unsigned long m_nStructIndex;
    char          m_szLabel[16];
};

class CResGFFHeader
{
public:
    unsigned long m_nFileType;
    unsigned long m_nVersion;
    unsigned long m_nStructOffset;
    unsigned long m_nStructCount;
    unsigned long m_nFieldOffset;
    unsigned long m_nFieldCount;
    unsigned long m_nLabelOffset;
    unsigned long m_nLabelCount;
    unsigned long m_nFieldDataOffset;
    unsigned long m_nFieldDataCount;
    unsigned long m_nFieldIndicesOffset;
    unsigned long m_nFieldIndicesCount;
    unsigned long m_nListIndicesOffset;
    unsigned long m_nListIndicesCount;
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
        unsigned long  m_nDataOrDataOffset;
        unsigned char  m_nByte;
        unsigned short m_nWord;
        short          m_nShort;
        float          m_fFloat;
    };
};

class CResGFFLabel
{
public:
    unsigned long m_anName[4];
};

enum
{
    RESGFF_FIELD_BYTE = 0,
    RESGFF_FIELD_WORD = 2,
    RESGFF_FIELD_SHORT = 3,
    RESGFF_FIELD_DWORD = 4,
    RESGFF_FIELD_INT = 5,
    RESGFF_FIELD_FLOAT = 8,
    RESGFF_FIELD_CEXOSTRING = 10,
    RESGFF_FIELD_CRESREF = 11,
    RESGFF_FIELD_CEXOLOCSTRING = 12,
    RESGFF_FIELD_VOID = 13,
    RESGFF_FIELD_STRUCT = 14,
    RESGFF_FIELD_LIST = 15
};

class CResGFF
{
public:
    static const int STRUCT_STARTSIZE;
    static const int FIELD_STARTSIZE;
    static const int LABEL_STARTSIZE;
    static const int DATAFIELD_STARTSIZE;
    static const int DATALAYOUTFIELD_STARTSIZE;
    static const int DATALAYOUTLIST_STARTSIZE;
    static char* VERSION;

    CResGFF(unsigned short nResType, const ECBase::ECString& sFileType, const CResRef& cResRef);
    virtual ~CResGFF();

    CResGFFStruct* GetStruct(CResStruct* pStructure);
    unsigned long GetFieldCount(CResGFFStruct* pStruct);
    CResGFFField* GetField(CResGFFStruct* pStruct, unsigned long nIndex);
    CResGFFField* GetField(CResStruct* pStructure, unsigned long nIndex);
    unsigned char* GetDataField(CResGFFField* pField, unsigned long& nSize);
    unsigned char* GetDataLayoutList(CResGFFField* pField, unsigned long& nSize);

    void InitializeForWriting();
    int AddStruct(unsigned long nStructType);
    int AddLabel(const char* szLabel);
    unsigned char* AddDataField(unsigned long nOldOffset, unsigned long nOldSize, unsigned long nSize);
    unsigned char* AddDataLayoutField(unsigned long nOldOffset, unsigned long nOldSize, unsigned long nSize);
    unsigned char* AddDataLayoutList(unsigned long nOldOffset, unsigned long nOldSize, unsigned long nSize);
    int GetElementType(CResStruct* pStructure);
    BOOL GetTopLevelStruct(CResStruct* pStructure);
    unsigned long GetFieldByLabel(CResStruct* pStructure, const char* szLabel);
    CResGFFField* AddField(CResStruct* pStructure, const char* szLabel, unsigned long nFieldType);
    int GetFieldType(CResStruct* pStructure, const char* szLabel, unsigned long nIndex);

    BOOL GetList(CResList* pList, CResStruct* pStructure, const char* szLabel);
    unsigned long GetListCount(CResList* pList);
    BOOL GetListElement(CResStruct* pStructure, CResList* pList, unsigned long nIndex);
    BOOL GetStructFromStruct(CResStruct* pNewStruct, CResStruct* pParent, const char* szLabel);
    BOOL AddList(CResList* pList, CResStruct* pStructure, const char* szLabel);
    BOOL AddListElement(CResStruct* pStructure, CResList* pList, unsigned long nStructType);
    BOOL AddStructToStruct(CResStruct* pNewStruct, CResStruct* pParent, const char* szLabel, unsigned long nStructType);

    unsigned char ReadFieldBYTE(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, unsigned char nDefault);
    unsigned short ReadFieldWORD(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, unsigned short nDefault);
    short ReadFieldSHORT(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, short nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, unsigned int nDefault);
    int ReadFieldINT(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, int nDefault);
    float ReadFieldFLOAT(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, float fDefault);
    CResRef ReadFieldCResRef(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, const CResRef& cDefault);
    ECBase::ECString ReadFieldCExoString(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, const ECBase::ECString& sDefault);
    TlkString ReadFieldCExoLocString(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, const TlkString& lsDefault);
    // Older form still called by the game objects: the image passes a TlkString default there too.
    ECBase::ECString ReadFieldCExoLocString(CResStruct* pStructure, const char* szLabel, BOOL& bSuccess, const ECBase::ECString& sDefault);
    void* ReadFieldVOID(CResStruct* pStructure, void* pBuffer, unsigned long nSize, const char* szLabel, BOOL& bSuccess, void* pDefault);

    BOOL WriteFieldBYTE(CResStruct* pStructure, unsigned char nValue, const char* szLabel);
    BOOL WriteFieldWORD(CResStruct* pStructure, unsigned short nValue, const char* szLabel);
    BOOL WriteFieldDWORD(CResStruct* pStructure, unsigned long nValue, const char* szLabel);
    BOOL WriteFieldINT(CResStruct* pStructure, int nValue, const char* szLabel);
    BOOL WriteFieldFLOAT(CResStruct* pStructure, float fValue, const char* szLabel);
    BOOL WriteFieldCExoString(CResStruct* pStructure, const ECBase::ECString& sValue, const char* szLabel);

    unsigned long  m_nStructAllocInc;
    unsigned long  m_nFieldAllocInc;
    unsigned long  m_nLabelAllocInc;
    unsigned long  m_nFieldDataAllocInc;
    unsigned long  m_nFieldIndicesAllocInc;
    unsigned long  m_nListIndicesAllocInc;
    CResGFFHeader* m_pHeader;
    CResGFFStruct* m_pStructs;
    unsigned long  m_nStructsAlloc;
    CResGFFField*  m_pFields;
    unsigned long  m_nFieldsAlloc;
    CResGFFLabel*  m_pLabels;
    unsigned long  m_nLabelsAlloc;
    unsigned char* m_pFieldData;
    unsigned long  m_nFieldDataAlloc;
    unsigned char* m_pFieldIndices;
    unsigned long  m_nFieldIndicesAlloc;
    unsigned long  m_nFieldIndicesLost;
    unsigned char* m_pListIndices;
    unsigned long  m_nListIndicesAlloc;
    unsigned long  m_nListIndicesLost;
    char           m_szFileType[4];
    BOOL           m_bLoaded;
    BOOL           m_bResourceLoaded;
    BOOL           m_bSelfDemanded;
    CResRef        m_cResRef;
    ResourceProxy  m_Resource;
    BOOL           m_bReplaceExistingFields;
};

#endif // RESGFF_H
