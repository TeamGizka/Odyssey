#ifndef GFFREADER_H
#define GFFREADER_H

#include "../Shared/BaseClasses/ECString.h"

class CExoLocString;
class CResRef
{
public:
    CResRef();
    CResRef(const char* pName);
    bool IsBlank() const;
    void GetString(ECBase::ECString& sValue) const;

    char m_aName[16];
};

struct CResStruct
{
    unsigned int m_nIndex;
    unsigned int m_nType;
    void*        m_pData;
};

struct CResList
{
    unsigned int m_nIndex;
    unsigned int m_nCount;
    void*        m_pData;
    unsigned int m_nType;
    unsigned int m_nOffset;
};

class CResGFF
{
public:
    float ReadFieldFLOAT(CResStruct* pStruct, const char* pLabel, int& bSuccess, float fDefault);
    int ReadFieldINT(CResStruct* pStruct, const char* pLabel, int& bSuccess, int nDefault);
    unsigned int ReadFieldDWORD(CResStruct* pStruct, const char* pLabel, int& bSuccess, unsigned int nDefault);
    unsigned char ReadFieldBYTE(CResStruct* pStruct, const char* pLabel, int& bSuccess, unsigned char nDefault);
    ECBase::ECString ReadFieldCExoString(CResStruct* pStruct, const char* pLabel, int& bSuccess, const ECBase::ECString& sDefault);
    ECBase::ECString ReadFieldCExoLocString(CResStruct* pStruct, const char* pLabel, int& bSuccess, const ECBase::ECString& sDefault);
    CResRef ReadFieldCResRef(CResStruct* pStruct, const char* pLabel, int& bSuccess, const CResRef& rDefault);
    bool GetStructFromStruct(CResStruct* pResult, CResStruct* pStruct, const char* pLabel);
    bool GetList(CResList* pList, CResStruct* pStruct, const char* pLabel);
    int GetListCount(CResList* pList);
    bool GetListElement(CResStruct* pElement, CResList* pList, int nIndex);
};

enum
{
    GFF_TYPE_UINT8 = 0,
    GFF_TYPE_UINT16 = 2,
    GFF_TYPE_INT16 = 3,
    GFF_TYPE_UINT32 = 4,
    GFF_TYPE_INT32 = 5,
    GFF_TYPE_UINT64 = 6,
    GFF_TYPE_INT64 = 7,
    GFF_TYPE_FLOAT32 = 8,
    GFF_TYPE_DOUBLE = 9,
    GFF_TYPE_VECTOR3 = 10,
    GFF_TYPE_VECTOR4 = 12,
    GFF_TYPE_QUATERNION = 13,
    GFF_TYPE_ECSTRING = 14,
    GFF_TYPE_COLOR = 15,
    GFF_TYPE_MATRIX4X4 = 16,
    GFF_TYPE_TLKSTRING = 17,
    GFF_TYPE_GENERIC = 0xFFFF
};

enum
{
    GFF_FIELD_TYPE_REFERENCE = 0x20000000,
    GFF_FIELD_TYPE_STRUCT = 0x40000000,
    GFF_FIELD_TYPE_LIST = 0x80000000
};

enum
{
    GFF_MAGIC = 0x20464647,
    GFF_VERSION_4_0 = 0x302E3456,
    GFF_PLATFORM_PC = 0x20204350
};

class GFFFieldType
{
public:
    GFFFieldType()
    {
    }
    GFFFieldType(unsigned int a_nType)
        : m_nType(a_nType)
    {
    }
    GFFFieldType(const GFFFieldType& a_Type)
        : m_nType(a_Type.m_nType)
    {
    }

    bool IsList() const
    {
        return m_bIsList;
    }
    bool IsStruct() const
    {
        return m_bIsStruct;
    }
    int IsGenericReference() const
    {
        return IsReference() && m_nBaseType == GFF_TYPE_GENERIC;
    }

    bool IsReference() const
    {
        return m_bIsReference;
    }

    union
    {
        struct
        {
            unsigned int m_nBaseType : 16;
            unsigned int m_nReserved : 13;
            unsigned int m_bIsReference : 1;
            unsigned int m_bIsStruct : 1;
            unsigned int m_bIsList : 1;
        };
        unsigned int m_nType;
    };
};

struct GFFField
{
    void SwapByteOrder();

    unsigned int m_nLabel;
    GFFFieldType m_Type;
    unsigned int m_nOffset;
};

bool operator==(const GFFField& a_Field1, const GFFField& a_Field2);

unsigned int GetGFFBaseTypeSize(unsigned int a_nBaseType);
unsigned int GetGFFBaseTypeAlignment(unsigned int a_nBaseType);

struct GFFHeader
{
    unsigned int m_nMagic;
    unsigned int m_nVersion;
    unsigned int m_nPlatform;
    unsigned int m_nFileType;
    unsigned int m_nFileVersion;
    unsigned int m_nStructCount;
    unsigned int m_nDataOffset;
};

struct GFFStructDefinition
{
    unsigned int m_nStructType;
    unsigned int m_nFieldCount;
    unsigned int m_nFieldOffset;
    unsigned int m_nStructSize;
};

bool operator==(const GFFStructDefinition& a_Definition1, const GFFStructDefinition& a_Definition2);

class GFFStructDefinitionReader
{
public:
    GFFStructDefinitionReader(const char* a_pBuffer, unsigned int a_nBufferSize,
                              const GFFStructDefinition* a_pDefinition, const GFFField* a_pFields);
    GFFStructDefinitionReader(const GFFStructDefinition* a_pDefinition, const GFFField* a_pFields)
    {
        m_pDefinition = a_pDefinition;
        m_pFields = a_pFields;
        m_pBuffer = NULL;
        m_nBufferSize = 0;
    }

    unsigned int GetStructType() const;
    unsigned int GetFieldCount() const;
    unsigned int GetStructSize() const;
    const GFFField* GetFieldByIndex(unsigned int a_nIndex) const;
    const GFFField* GetFieldByLabel(unsigned int a_nLabel) const;

    const char*                m_pBuffer;
    unsigned int               m_nBufferSize;
    const GFFStructDefinition* m_pDefinition;
    const GFFField*            m_pFields;
};

class GFFReader;
class GFFStructListReader;

class GFFStructReader
{
public:
    GFFStructReader()
    {
        m_pBuffer = NULL;
        m_nBufferSize = 0;
        m_pData = NULL;
    }
    GFFStructReader(const char* a_pBuffer, unsigned int a_nBufferSize, unsigned int a_nStructIndex, const char* a_pData)
        : m_pBuffer(a_pBuffer)
        , m_nBufferSize(a_nBufferSize)
        , m_nStructIndex(a_nStructIndex)
        , m_pData(a_pData)
    {
        if (m_pData > m_pBuffer + m_nBufferSize || m_pData <= m_pBuffer)
        {
            m_pBuffer = NULL;
            m_nBufferSize = 0;
            m_pData = NULL;
        }
    }

    GFFFieldType GetFieldType(const GFFField* a_pField) const;
    unsigned int GetReferenceOffset(const GFFField* a_pField) const;
    GFFStructReader GetStruct(const GFFField* a_pField) const;
    GFFStructDefinitionReader GetStructDefinition() const;
    bool HasField(unsigned int a_nLabel) const;
    GFFReader GetReader() const;
    GFFStructListReader GetList(const GFFField* a_pField) const;
    GFFStructListReader GetListByLabel(unsigned int a_nLabel) const;
    template <class T>
    T GetValue(const GFFField* a_pField, const T& a_Default) const;
    template <class T>
    T GetValueByLabel(unsigned int a_nLabel, const T& a_Default) const
    {
        const GFFField* pField = GetStructDefinition().GetFieldByLabel(a_nLabel);
        return GetValue(pField, a_Default);
    }

    const char*  m_pBuffer;
    unsigned int m_nBufferSize;
    unsigned int m_nStructIndex;
    const char*  m_pData;
};

bool operator==(const GFFStructReader& a_Struct1, const GFFStructReader& a_Struct2);

class GFFGenericReferenceReader
{
public:
    GFFGenericReferenceReader(const char* a_pBuffer, unsigned int a_nBufferSize, unsigned int a_nOffset, unsigned int a_nStructIndex)
        : m_pBuffer(a_pBuffer)
        , m_nBufferSize(a_nBufferSize)
        , m_nOffset(a_nOffset)
        , m_nStructIndex(a_nStructIndex)
    {
    }

    GFFStructReader GetStruct() const;

    const char*  m_pBuffer;
    unsigned int m_nBufferSize;
    unsigned int m_nOffset;
    unsigned int m_nStructIndex;
};

class GFFReferenceListReader
{
public:
    GFFGenericReferenceReader GetElement(unsigned int a_nIndex) const;

    const unsigned int* m_pList;
    const char*         m_pBuffer;
    unsigned int        m_nBufferSize;
    unsigned int        m_nStructIndex;
};

class GFFStructListReader
{
public:
    GFFStructListReader()
        : m_pList(NULL)
        , m_pBuffer(NULL)
        , m_nBufferSize(0)
        , m_nStructIndex(0xFFFFFFFF)
    {
    }
    GFFStructListReader(const unsigned int* a_pList, const char* a_pBuffer, unsigned int a_nBufferSize, unsigned int a_nStructIndex)
        : m_pList(a_pList)
        , m_pBuffer(a_pBuffer)
        , m_nBufferSize(a_nBufferSize)
        , m_nStructIndex(a_nStructIndex)
    {
    }

    unsigned int GetElementCount() const
    {
        if (m_pList != NULL)
        {
            return *m_pList;
        }
        return 0;
    }
    GFFStructDefinitionReader GetStructDefinition() const;
    GFFStructReader GetElement(unsigned int a_nIndex) const;

    const unsigned int* m_pList;
    const char*         m_pBuffer;
    unsigned int        m_nBufferSize;
    unsigned int        m_nStructIndex;
};

class GFFReader
{
public:
    GFFReader()
    {
    }
    GFFReader(const char* a_pBuffer, unsigned int a_nBufferSize)
        : m_pBuffer(a_pBuffer)
        , m_nBufferSize(a_nBufferSize)
    {
    }

    bool IsValid() const
    {
        return m_pBuffer != NULL && m_nBufferSize > sizeof(GFFHeader)
            && ((const GFFHeader*)m_pBuffer)->m_nMagic == GFF_MAGIC
            && ((const GFFHeader*)m_pBuffer)->m_nVersion == GFF_VERSION_4_0;
    }
    const GFFHeader* GetHeader() const
    {
        return (const GFFHeader*)m_pBuffer;
    }
    const char* GetDataBlock() const
    {
        return m_pBuffer + GetHeader()->m_nDataOffset;
    }
    GFFStructReader GetRootStruct() const;
    GFFStructDefinitionReader GetStructDefinition(unsigned int a_nIndex) const;

    const char*  m_pBuffer;
    unsigned int m_nBufferSize;
};

template <class T>
T GFFReadData(const char* a_pData, unsigned int a_nOffset)
{
    return *(const T*)(a_pData + a_nOffset);
}

template <class T>
T GFFReadString(const char* a_pData, unsigned int a_nOffset)
{
    if (a_nOffset == 0xFFFFFFFF)
    {
        return T(L"");
    }
    return T((const wchar_t*)(a_pData + a_nOffset + 4));
}

template <>
ECBase::ECString GFFReadData<ECBase::ECString>(const char* a_pData, unsigned int a_nOffset)
{
    return GFFReadString<ECBase::ECString>(a_pData, *(const unsigned int*)(a_pData + a_nOffset));
}

inline GFFStructListReader GFFStructReader::GetList(const GFFField* a_pField) const
{
    if (a_pField != NULL)
    {
        unsigned int nOffset = *(const unsigned int*)(m_pData + a_pField->m_nOffset);
        if (nOffset != 0xFFFFFFFF)
        {
            const GFFHeader* pHeader = (const GFFHeader*)m_pBuffer;
            return GFFStructListReader((const unsigned int*)(m_pBuffer + pHeader->m_nDataOffset + nOffset), m_pBuffer, m_nBufferSize,
                                       a_pField->m_Type.m_nBaseType);
        }
    }
    return GFFStructListReader();
}

inline GFFStructListReader GFFStructReader::GetListByLabel(unsigned int a_nLabel) const
{
    return GetList(GetStructDefinition().GetFieldByLabel(a_nLabel));
}

template <class T>
T GFFStructReader::GetValue(const GFFField* a_pField, const T& a_Default) const
{
    if (a_pField == NULL)
    {
        return a_Default;
    }
    const char* pDataBlock = GetReader().GetDataBlock();
    return GFFReadData<T>(pDataBlock, (unsigned int)(m_pData + a_pField->m_nOffset - pDataBlock));
}

#endif // GFFREADER_H
