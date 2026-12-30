#ifndef MUTABLEGFF_H
#define MUTABLEGFF_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Math/Vector.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECMap.h"
#include "GFFReader.h"

class TlkString;

enum
{
    GFF_TYPE_RESOURCE = 14
};

enum
{
    GFF_FIELD_TAG_LIST = 3,
    GFF_FIELD_POSITION = 4,
    GFF_FIELD_OBJECT_ID = 23,
    GFF_FIELD_ORIENTATION = 5,
    GFF_FIELD_ACTIVE = 16201,
    GFF_FIELD_IMMORTAL = 16220,
    GFF_FIELD_SCRIPT = 16221,
    GFF_FIELD_TAG = 16222,
    GFF_FIELD_PLOT = 16250,
    GFF_FIELD_NAME = 16255,
    GFF_FIELD_PARTY_GAME_DATA = 16400,
    GFF_FIELD_LOOPING_ANIMATION = 16256,
    GFF_FIELD_INTERACT_RADIUS = 16262,
    GFF_FIELD_TEAM = 16453,
    GFF_FIELD_COMMAND_LIST = 16721,
    GFF_FIELD_CURRENT_COMMAND = 16740
};

class MutableGFFDefinition;
class MutableGFF;
class MutableGFFAllocation;
class MutableGFFStructInstance;

bool CompareFieldsByLabel(const GFFField& a_Field1, const GFFField& a_Field2);

class GFFStructDefinitionEntry : public GFFStructDefinition
{
public:
    GFFStructDefinitionEntry()
        : GFFStructDefinition()
    {
    }

    void AddField(unsigned int a_nLabel, GFFFieldType a_Type)
    {
        if (a_Type.m_nBaseType != GFF_TYPE_GENERIC || a_Type.IsReference())
        {
            GFFField field;
            field.m_nLabel = a_nLabel;
            field.m_Type = a_Type;
            field.m_nOffset = 0;
            m_aFields.Add(field);
            m_nFieldCount = m_aFields.GetSize();
        }
    }

    bool operator==(const GFFStructDefinitionEntry& a_Definition) const
    {
        return (const GFFStructDefinition&)*this == (const GFFStructDefinition&)a_Definition && m_aFields == a_Definition.m_aFields;
    }

    GFFStructDefinitionReader GetReader() const
    {
        const GFFField* pFields = NULL;
        if (m_aFields.size() != 0)
        {
            pFields = &m_aFields.front();
        }
        return GFFStructDefinitionReader(this, pFields);
    }

    ECBase::ECDynArray<GFFField> m_aFields;
};

class MutableGFFDefinition
{
public:
    MutableGFFDefinition();

    void Clear();
    bool ReadDefinitions(const char* a_pBuffer, unsigned int a_nBufferSize);
    GFFStructDefinitionEntry LayoutStructDefinition(GFFStructDefinitionEntry a_Definition) const;
    bool UpdateStructDefinitions(unsigned int a_nStructIndex);
    unsigned int SetTopLevelStructDefinition(const GFFStructDefinitionEntry& a_Definition);
    unsigned int DefineTopLevelStruct(const GFFStructDefinitionEntry& a_Definition);
    unsigned int AddStructDefinition(const GFFStructDefinitionEntry& a_Definition);
    unsigned int DefineStruct(const GFFStructDefinitionEntry& a_Definition);

    GFFStructDefinitionEntry SortStructDefinition(GFFStructDefinitionEntry a_Definition) const
    {
        std::sort(a_Definition.m_aFields.begin(), a_Definition.m_aFields.end(), CompareFieldsByLabel);
        if (a_Definition.m_nStructSize == 0)
        {
            a_Definition.m_nStructSize = 1;
        }
        return a_Definition;
    }
    bool IsStructTypeCompatible(const MutableGFFDefinition* a_pOriginalGFF, GFFFieldType a_OriginalType,
                                const MutableGFFDefinition* a_pNewGFF, GFFFieldType a_NewType) const;
    GFFStructDefinitionReader GetStructDefinitionReader(unsigned int a_nStructIndex) const;
    GFFStructDefinitionReader GetStructDefinition(unsigned int a_nStructIndex) const;
    unsigned int GetFieldAlignment(GFFFieldType a_Type) const;
    unsigned int GetFieldSize(GFFFieldType a_Type) const;
    unsigned int GetStructAlignment(const GFFStructDefinitionReader& a_Definition) const;
    unsigned int UpdateDataOffset();
    bool WriteDefinitions(char* a_pBuffer) const;
    int FindStructDefinition(unsigned int a_nStructType) const;
    bool GetDefaultStructMatch(const MutableGFFDefinition* a_pOriginalGFF, GFFFieldType a_OriginalType, const MutableGFFDefinition* a_pNewGFF,
                               GFFFieldType& a_NewType) const;
    bool GetAllocationSize(const MutableGFFDefinition* a_pGFF, GFFFieldType a_Type, unsigned int a_nCount, unsigned int a_nOffset,
                           unsigned int& a_nSize, unsigned int& a_nPadding, unsigned int& a_nAlignment) const;
    int GetStructIndex(unsigned int a_nStructType) const;
    unsigned int GetTypeAlignment(GFFFieldType a_Type) const;
    unsigned int GetTypeSize(GFFFieldType a_Type) const;
    bool CompareFieldsByAlignment(const GFFField& a_Field1, const GFFField& a_Field2) const;
    bool GetAllocationSize(GFFFieldType a_Type, unsigned int a_nCount, unsigned int a_nOffset, unsigned int& a_nSize,
                           unsigned int& a_nPadding, unsigned int& a_nAlignment) const;

    GFFHeader                                    m_Header;
    ECBase::ECDynArray<GFFStructDefinitionEntry> m_aStructDefinitions;
};

class MutableGFF : public MutableGFFDefinition
{
public:
    MutableGFF();
    ~MutableGFF();

    void Clear();
    bool ReadFromBuffer(const char* a_pBuffer, unsigned int a_nBufferSize);
    unsigned int ChangeTopLevelStruct(const GFFStructDefinitionEntry& a_Definition);
    unsigned int ChangeStruct(const GFFStructDefinitionEntry& a_Definition);
    bool ApplyStructDefinitionChanges();
    MutableGFFAllocation* AllocateData(const MutableGFFDefinition* a_pGFF, GFFFieldType a_Type, unsigned int a_nCount, const void* a_pData);
    MutableGFFStructInstance GetRootStruct() const;
    MutableGFFAllocation* AllocateData(GFFFieldType a_Type, unsigned int a_nCount, const void* a_pData);
    bool LayoutAllocation(MutableGFFAllocation* a_pAllocation, unsigned int& a_nDataOffset, unsigned int& a_nOffset) const;
    bool ValidateAllocation(const MutableGFFAllocation* a_pAllocation) const;
    bool Validate() const;
    bool WriteToBuffer(ECBase::ECDynArray<unsigned char>& a_aBuffer);
    bool WriteAllocation(MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset, char* a_pBuffer, unsigned int a_nBufferSize) const;
    bool RestructureAllocation(MutableGFFAllocation* a_pAllocation, const MutableGFFDefinition* a_pOriginalGFF, GFFFieldType a_NewType,
                               const MutableGFFDefinition* a_pNewGFF, MutableGFFAllocation*& a_pNewAllocation);
    bool RestructureAllocationData(const MutableGFFDefinition* a_pOriginalGFF, MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset,
                                   GFFFieldType a_Type, const MutableGFFDefinition* a_pNewGFF, MutableGFFAllocation* a_pNewAllocation,
                                   unsigned int a_nNewOffset, GFFFieldType a_NewType);
    bool ReadAllocation(const char* a_pBuffer, unsigned int a_nBufferSize, unsigned int a_nOffset, GFFFieldType a_Type,
                        MutableGFFAllocation*& a_pAllocation);
    bool ReadAllocationData(const char* a_pBuffer, unsigned int a_nBufferSize, MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset,
                            GFFFieldType a_Type);

    MutableGFFDefinition*                        m_pNewDefinition;
    MutableGFFAllocation*                        m_pRootAllocation;
};

class MutableGFFAllocation
{
public:
    MutableGFFAllocation(MutableGFF* a_pGFF, GFFFieldType a_Type, char* a_pData, unsigned int a_nSize, char* a_pBlock) throw();

    bool GetReferencedAllocation(unsigned int a_nOffset, MutableGFFAllocation*& a_pAllocation);
    bool GetReferencedAllocation(unsigned int a_nOffset, MutableGFFAllocation*& a_pAllocation) const;
    ~MutableGFFAllocation();

    bool IsDataUnset(unsigned int a_nOffset, GFFFieldType a_Type);
    bool RemoveReference(unsigned int a_nOffset, MutableGFFAllocation*& a_pAllocation);
    bool SetReference(unsigned int a_nOffset, MutableGFFAllocation* a_pAllocation);
    bool DeleteReference(unsigned int a_nOffset);
    bool Resize(unsigned int a_nSize, unsigned int a_nPadding, unsigned int a_nAlignment);
    bool ShiftData(unsigned int a_nOffset, int a_nShift);

    template <class T>
    T GetData(unsigned int a_nOffset, GFFFieldType a_Type) const;
    template <class T>
    void SetData(unsigned int a_nOffset, const T& a_Value);

    MutableGFF*                                                  m_pGFF;
    GFFFieldType                                                 m_Type;
    char*                                                        m_pData;
    unsigned int                                                 m_nSize;
    char*                                                        m_pBlock;
    ECBase::ECMap<unsigned int, MutableGFFAllocation*>*          m_pReferencedAllocations;
};

class MutableGFFGenericReference
{
public:
    MutableGFFGenericReference()
        : m_pAllocation(NULL)
    {
    }
    MutableGFFGenericReference(MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset)
        : m_pAllocation(a_pAllocation)
        , m_nOffset(a_nOffset)
    {
    }

    GFFFieldType GetTargetType() const;
    void SetTargetStruct(GFFFieldType a_Type);

    MutableGFFAllocation* m_pAllocation;
    unsigned int          m_nOffset;
};

template <class T>
class MutableGFFList
{
public:
    MutableGFFList()
    {
        m_pAllocation = NULL;
        m_nOffset = 0;
        m_Type.m_nType = 0;
    }
    MutableGFFList(MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset, GFFFieldType a_Type)
        : m_pAllocation(a_pAllocation)
        , m_nOffset(a_nOffset)
        , m_Type(a_Type)
    {
    }

    bool IsValid() const { return m_pAllocation != 0; }
    unsigned int GetListSize() const;
    void SetListSize(unsigned int nSize);
    T GetElement(unsigned int a_nIndex) const;
    void SetElement(unsigned int a_nIndex, const T& a_Value);
    bool RemoveElement(unsigned int a_nIndex);
    T AddListElement();

    MutableGFFAllocation* m_pAllocation;
    unsigned int          m_nOffset;
    GFFFieldType          m_Type;
};

class MutableGFFStructInstance
{
public:
    MutableGFFStructInstance()
    {
        m_pAllocation = NULL;
        m_nOffset = 0;
        m_Type.m_nType = 0;
    }
    MutableGFFStructInstance(MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset, GFFFieldType a_Type)
        : m_pAllocation(a_pAllocation)
        , m_nOffset(a_nOffset)
        , m_Type(a_Type)
    {
    }

    unsigned int GetStructType() const;
    const GFFField* GetField(unsigned int nLabel) const;
    bool HasField(unsigned int nLabel) const;
    MutableGFFStructInstance GetStruct(unsigned int a_nLabel) const;
    MutableGFFList<MutableGFFStructInstance> GetList(unsigned int a_nLabel) const;
    MutableGFFGenericReference GetGenericReference(unsigned int a_nLabel) const;
    MutableGFFList<MutableGFFGenericReference> GetGenericReferenceList(unsigned int a_nLabel) const;
    MutableGFFList<unsigned int> GetIntList(unsigned int a_nLabel) const;
    bool IsFieldUnset(unsigned int a_nLabel) const;

    void WriteVector3(unsigned int nLabel, const Math::Vector3f& vValue);
    void WriteQuaternion(unsigned int nLabel, const Math::Quaternionf& qValue);
    void WriteByte(unsigned int nLabel, const unsigned char& nValue);
    void WriteInt(unsigned int nLabel, const int& nValue);
    void WriteUInt(unsigned int nLabel, const unsigned int& nValue);
    void WriteFloat(unsigned int nLabel, const float& fValue);
    void WriteTlkString(unsigned int nLabel, const TlkString& sValue);
    void WriteString(unsigned int nLabel, const ECBase::ECString& sValue);
    bool IsValid() const { return m_pAllocation != 0; }
    unsigned char ReadByte(unsigned int nLabel, const unsigned char& nDefault);
    int ReadInt(unsigned int nLabel, const int& nDefault);
    unsigned int ReadUInt(unsigned int nLabel, const unsigned int& nDefault);
    float ReadFloat(unsigned int nLabel, const float& fDefault);
    TlkString ReadTlkString(unsigned int nLabel, const unsigned int& nDefaultStrRef);
    TlkString ReadTlkString(unsigned int nLabel, const TlkString& lsDefault);
    ECBase::ECString ReadString(unsigned int nLabel, int& bFound);
    ECBase::ECString ReadString(unsigned int nLabel, const ECBase::ECString& sDefault);

    MutableGFFAllocation* m_pAllocation;
    unsigned int          m_nOffset;
    GFFFieldType          m_Type;
};

template <>
MutableGFFGenericReference MutableGFFList<MutableGFFGenericReference>::GetElement(unsigned int a_nIndex) const;
template <>
MutableGFFStructInstance MutableGFFList<MutableGFFStructInstance>::GetElement(unsigned int a_nIndex) const;
template <>
unsigned int MutableGFFList<MutableGFFStructInstance>::GetListSize() const;
template <>
void MutableGFFList<MutableGFFStructInstance>::SetListSize(unsigned int a_nSize);
template <>
bool MutableGFFList<MutableGFFStructInstance>::RemoveElement(unsigned int a_nIndex);
template <>
MutableGFFStructInstance MutableGFFList<MutableGFFStructInstance>::AddListElement();

class MutableGFFStruct
{
public:
    MutableGFFStruct(MutableGFFStructInstance& gff);

    Math::Vector3f GetVector3(unsigned int nLabel, const Math::Vector3f& vDefault) const;
    Math::Quaternionf GetQuaternion(unsigned int nLabel, const Math::Quaternionf& qDefault) const;

    void* m_pStruct;
    void* m_pDefinition;
    void* m_pData;
    void* m_pAllocation;
};

#endif // MUTABLEGFF_H
