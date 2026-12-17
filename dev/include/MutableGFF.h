#ifndef MUTABLEGFF_H
#define MUTABLEGFF_H

#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/Math/Vector.h"

enum
{
    GFF_TYPE_RESOURCE = 14
};

enum
{
    GFF_FIELD_TAG_LIST = 3,
    GFF_FIELD_POSITION = 4,
    GFF_FIELD_ORIENTATION = 5,
    GFF_FIELD_ACTIVE = 16201,
    GFF_FIELD_IMMORTAL = 16220,
    GFF_FIELD_SCRIPT = 16221,
    GFF_FIELD_TAG = 16222,
    GFF_FIELD_PLOT = 16250,
    GFF_FIELD_APPEARANCE = 16255,
    GFF_FIELD_PARTY_GAME_DATA = 16400,
    GFF_FIELD_LOOPING_ANIMATION = 16256,
    GFF_FIELD_INTERACT_RADIUS = 16262,
    GFF_FIELD_TEAM = 16453,
    GFF_FIELD_COMMAND_LIST = 16721,
    GFF_FIELD_CURRENT_COMMAND = 16740
};

struct GFFField
{
    unsigned int m_nLabel;
    unsigned int m_nType;
    unsigned int m_nOffset;
};

class GFFStructDefinitionReader
{
public:
    GFFStructDefinitionReader(void* pDefinition);
    const GFFField* GetFieldByLabel(unsigned int nLabel) const;

    void* m_pDefinition;
    void* m_pFields;
};

class MutableGFFAllocation
{
public:
    unsigned int m_nReserved;
    char*        m_pData;
    void*        m_pDefinition;
    unsigned int m_nSize;
};

class MutableGFF
{
public:
    bool HasField(unsigned int nLabel) const;
    const GFFField* GetField(unsigned int nLabel) const;
    void WriteVector3(unsigned int nLabel, const Vector3& vValue);
    void WriteQuaternion(unsigned int nLabel, const Quaternion& qValue);
    void WriteByte(unsigned int nLabel, const unsigned char& nValue);
    void WriteInt(unsigned int nLabel, const int& nValue);
    void WriteString(unsigned int nLabel, const ECBase::ECString& sValue);
    void WriteResource(unsigned int nLabel, const void* pResource);
    void GetList(MutableGFF& list, unsigned int nLabel);
    void GetStruct(MutableGFF& gffStruct, unsigned int nLabel);
    void SetListSize(unsigned int nSize);
    void GetListElement(MutableGFF& element, unsigned int nIndex);
    bool IsValid() const { return m_pAllocation != 0; }
    unsigned int GetListSize() const;
    unsigned char ReadByte(unsigned int nLabel, const unsigned char& nDefault);
    int ReadInt(unsigned int nLabel, const int& nDefault);
    float ReadFloat(unsigned int nLabel, const float& fDefault);
    ECBase::ECString ReadString(unsigned int nLabel, int& bFound);
    ECBase::ECString ReadString(unsigned int nLabel, const ECBase::ECString& sDefault);
    ECBase::ECString ReadResource(unsigned int nLabel, void* pResource);

    MutableGFFAllocation* m_pAllocation;
    void*                 m_pStructDefinition;
    unsigned int          m_nOffset;
};

class MutableGFFStruct
{
public:
    MutableGFFStruct(MutableGFF& gff);

    Vector3 GetVector3(unsigned int nLabel, const Vector3& vDefault) const;
    Quaternion GetQuaternion(unsigned int nLabel, const Quaternion& qDefault) const;

    void* m_pStruct;
    void* m_pDefinition;
    void* m_pData;
    void* m_pAllocation;
};

#endif // MUTABLEGFF_H
