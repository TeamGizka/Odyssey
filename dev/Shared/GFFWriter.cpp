#include <windows.h>
#include <string.h>
#include "GFFWriter.h"

using namespace ECBase;

class Color4f;
class Matrix4x4f;

void SwapBytes(unsigned int* a_pValue);
void SwapBytes(unsigned short* a_pValues, int a_nCount);
void SwapBytes(short* a_pValues, int a_nCount);
void SwapBytes(wchar_t* a_pValues, int a_nCount);
void SwapBytes(unsigned int* a_pValues, int a_nCount);
void SwapBytes(int* a_pValues, int a_nCount);
void SwapBytes(float* a_pValues, int a_nCount);
void SwapBytes(unsigned __int64* a_pValues, int a_nCount);
void SwapBytes(__int64* a_pValues, int a_nCount);
void SwapBytes(double* a_pValues, int a_nCount);
void SwapBytes(Vector3* a_pValues, int a_nCount);
void SwapBytes(Vector4* a_pValues, int a_nCount);
void SwapBytes(Quaternion* a_pValues, int a_nCount);
void SwapBytes(Color4f* a_pValues, int a_nCount);
void SwapBytes(Matrix4x4f* a_pValues, int a_nCount);

static const unsigned int s_nNullReference = 0xFFFFFFFF;

class GFFWriterFieldCompare
{
public:
    GFFWriterFieldCompare(const GFFWriter* a_pWriter)
        : m_pWriter(a_pWriter)
    {
    }

    bool operator()(const GFFField& a_Field1, const GFFField& a_Field2) const
    {
        return m_pWriter->CompareFieldsByAlignment(a_Field1, a_Field2);
    }

    const GFFWriter* m_pWriter;
};

// PC 0x00A2A3F0
GFFStructInstanceWriter::GFFStructInstanceWriter(GFFWriter* a_pWriter, unsigned int a_nStructIndex, unsigned int a_nOffset)
    : m_pWriter(a_pWriter)
    , m_nStructIndex(a_nStructIndex)
    , m_nOffset(a_nOffset)
{
}

// PC 0x00A2A410
GFFStructInstanceWriter GFFWriter::GetTopLevelStruct()
{
    return GFFStructInstanceWriter(this, 0, 0);
}

// PC 0x00A2A430
void SwapBaseTypeData(unsigned int a_nBaseType, void* a_pData, int a_nCount)
{
    switch (a_nBaseType)
    {
    case GFF_TYPE_UINT16:
        SwapBytes((unsigned short*)a_pData, a_nCount);
        break;
    case GFF_TYPE_INT16:
        SwapBytes((short*)a_pData, a_nCount);
        break;
    case GFF_TYPE_UINT32:
        SwapBytes((unsigned int*)a_pData, a_nCount);
        break;
    case GFF_TYPE_INT32:
        SwapBytes((int*)a_pData, a_nCount);
        break;
    case GFF_TYPE_UINT64:
        SwapBytes((unsigned __int64*)a_pData, a_nCount);
        break;
    case GFF_TYPE_INT64:
        SwapBytes((__int64*)a_pData, a_nCount);
        break;
    case GFF_TYPE_FLOAT32:
        SwapBytes((float*)a_pData, a_nCount);
        break;
    case GFF_TYPE_DOUBLE:
        SwapBytes((double*)a_pData, a_nCount);
        break;
    case GFF_TYPE_VECTOR3:
        SwapBytes((Vector3*)a_pData, a_nCount);
        break;
    case GFF_TYPE_VECTOR4:
        SwapBytes((Vector4*)a_pData, a_nCount);
        break;
    case GFF_TYPE_QUATERNION:
        SwapBytes((Quaternion*)a_pData, a_nCount);
        break;
    case GFF_TYPE_COLOR:
        SwapBytes((Color4f*)a_pData, a_nCount);
        break;
    case GFF_TYPE_MATRIX4X4:
        SwapBytes((Matrix4x4f*)a_pData, a_nCount);
        break;
    case GFF_TYPE_ECSTRING:
        SwapBytes((unsigned int*)a_pData, a_nCount);
        break;
    case GFF_TYPE_TLKSTRING:
        SwapBytes((unsigned int*)a_pData, a_nCount * 2);
        break;
    }
}

// PC 0x00A2A5B0
void GFFField::SwapByteOrder()
{
    unsigned int* pValue = (unsigned int*)this;
    for (int i = sizeof(GFFField) / sizeof(unsigned int); i != 0; --i)
    {
        SwapBytes(pValue);
        ++pValue;
    }
}

// PC 0x00A2A5E0
GFFGenericReferenceListWriter GFFWriter::GetGenericReferenceList(unsigned int a_nOffset)
{
    return GFFGenericReferenceListWriter(this, a_nOffset);
}

// PC 0x00A2A5F0
GFFStructInstanceWriter GFFStructInstanceWriter::GetStruct(const GFFField* a_pField) const
{
    if (a_pField != NULL)
    {
        return GFFStructInstanceWriter(m_pWriter, a_pField->m_Type.m_nBaseType, m_nOffset + a_pField->m_nOffset);
    }
    return GFFStructInstanceWriter();
}

// PC 0x00A2A630
bool GFFWriter::CompareFieldsByAlignment(const GFFField& a_Field1, const GFFField& a_Field2) const
{
    return GetFieldAlignment(a_Field1.m_Type) > GetFieldAlignment(a_Field2.m_Type);
}

// PC 0x00A2A9C0
char* GFFStructInstanceWriter::GetData() const
{
    return (char*)m_pWriter->m_aData.GetData() + m_nOffset;
}

// PC 0x00A2AA10
char* GFFStructInstanceWriter::GetFieldData(const GFFField* a_pField) const
{
    unsigned int nOffset = a_pField->m_nOffset;
    return GetData() + nOffset;
}

// PC 0x00A2AA30
void GFFStructInstanceWriter::SetReference(const GFFField* a_pField, unsigned int a_nOffset)
{
    if (a_pField != NULL)
    {
        GFFFieldType type = a_pField->m_Type;
        if ((type.IsReference() || type.IsList() || type.m_nBaseType == GFF_TYPE_ECSTRING) && (type.m_nBaseType != GFF_TYPE_GENERIC || type.IsList()))
        {
            *(unsigned int*)GetFieldData(a_pField) = a_nOffset;
        }
    }
}

// PC 0x00A2AA80
void GFFStructInstanceWriter::SetReference(const GFFField* a_pField, GFFFieldType a_Type, unsigned int a_nOffset)
{
    if (a_pField != NULL)
    {
        GFFFieldType type = a_pField->m_Type;
        if (type.IsReference() && type.m_nBaseType == GFF_TYPE_GENERIC)
        {
            unsigned int* pReference = (unsigned int*)GetFieldData(a_pField);
            pReference[0] = a_Type.m_nType;
            pReference[1] = a_nOffset;
        }
    }
}

// PC 0x00A2AAC0
void GFFStructInstanceWriter::SetReference(const GFFField* a_pField, const GFFStructInstanceWriter& a_Target)
{
    if (a_pField != NULL && a_pField->m_Type.IsReference())
    {
        const char* pData;
        if (!m_pWriter->m_aData.empty())
        {
            pData = (const char*)&m_pWriter->m_aData.front();
        }
        else
        {
            pData = NULL;
        }
        unsigned int nOffset = a_Target.GetData() - pData;
        if (a_pField->m_Type.m_nBaseType == GFF_TYPE_GENERIC)
        {
            SetReference(a_pField, GFFFieldType(a_Target.m_nStructIndex | GFF_FIELD_TYPE_STRUCT), nOffset);
        }
        else if (a_pField->m_Type.IsStruct() && a_pField->m_Type.m_nBaseType == a_Target.m_nStructIndex)
        {
            SetReference(a_pField, nOffset);
        }
    }
}

// PC 0x00A2AE90
GFFStructDefinitionReader GFFStructInstanceWriter::GetDefinition() const
{
    return m_pWriter->GetStructDefinitionReader(m_nStructIndex);
}

// PC 0x00A2AEB0
GFFStructInstanceWriter GFFWriter::GetStruct(unsigned int a_nOffset)
{
    return GFFStructInstanceWriter(this, (unsigned short)m_References.Get(a_nOffset), a_nOffset);
}

// PC 0x00A2AEE0
GFFStructListWriter GFFWriter::GetStructList(int a_nOffset)
{
    return GFFStructListWriter(this, a_nOffset, (unsigned short)m_References.Get(a_nOffset));
}

// PC 0x00A2B020
void GFFWriter::SwapByteOrder(GFFReader a_Reader, GFFFieldType a_Type, unsigned int a_nOffset, std::vector<bool>& a_abSwapped)
{
    if (!a_abSwapped[a_nOffset])
    {
        char* pBase = (char*)a_Reader.m_pBuffer + ((const GFFHeader*)a_Reader.m_pBuffer)->m_nDataOffset;
        unsigned int* pData = (unsigned int*)(pBase + a_nOffset);
        if (a_Type.IsList())
        {
            unsigned int nListOffset = *pData;
            GFFFieldType elementType(a_Type.m_nType & ~GFF_FIELD_TYPE_LIST);
            SwapBytes(pData, 1);
            if (nListOffset != s_nNullReference)
            {
                pBase = (char*)a_Reader.m_pBuffer + ((const GFFHeader*)a_Reader.m_pBuffer)->m_nDataOffset;
                unsigned int nCount = *(unsigned int*)(pBase + nListOffset);
                unsigned int* pList = (unsigned int*)(pBase + nListOffset);
                if (a_abSwapped[nListOffset])
                {
                    return;
                }
                SwapBytes(pList, 1);
                a_abSwapped[nListOffset] = true;
                if (a_Type.IsReference())
                {
                    if (a_Type.m_nBaseType == GFF_TYPE_GENERIC)
                    {
                        unsigned int nElementOffset = nListOffset + 4;
                        for (unsigned int i = nCount; i != 0; --i)
                        {
                            SwapByteOrder(a_Reader, elementType, nElementOffset, a_abSwapped);
                            nElementOffset += 8;
                        }
                    }
                    else
                    {
                        unsigned int nElementOffset = nListOffset + 4;
                        for (unsigned int i = nCount; i != 0; --i)
                        {
                            SwapByteOrder(a_Reader, elementType, nElementOffset, a_abSwapped);
                            nElementOffset += 4;
                        }
                    }
                }
                else if (a_Type.IsStruct())
                {
                    unsigned int nStructSize = a_Reader.GetStructDefinition(a_Type.m_nBaseType).GetStructSize();
                    unsigned int nElementOffset = nListOffset + 4;
                    for (unsigned int i = nCount; i != 0; --i)
                    {
                        SwapByteOrder(a_Reader, elementType, nElementOffset, a_abSwapped);
                        nElementOffset += nStructSize;
                    }
                }
                else
                {
                    unsigned int nElementSize = GetGFFBaseTypeSize(elementType.m_nType);
                    if (nElementSize > 1)
                    {
                        unsigned int nElementOffset = nListOffset + 4;
                        for (unsigned int i = nCount; i != 0; --i)
                        {
                            SwapByteOrder(a_Reader, elementType, nElementOffset, a_abSwapped);
                            nElementOffset += nElementSize;
                        }
                    }
                }
            }
        }
        else if (a_Type.IsReference())
        {
            unsigned int nTargetType;
            unsigned int* pReference;
            unsigned int nTargetOffset;
            if (a_Type.m_nBaseType == GFF_TYPE_GENERIC)
            {
                nTargetType = *pData;
                pReference = pData + 1;
                SwapBytes(pData, 1);
                nTargetOffset = a_nOffset + 4;
            }
            else
            {
                nTargetOffset = a_nOffset;
                nTargetType = a_Type.m_nType & ~GFF_FIELD_TYPE_REFERENCE;
                pReference = pData;
            }
            GFFFieldType targetType(nTargetType);
            if (targetType.IsStruct() || targetType.m_nBaseType != GFF_TYPE_ECSTRING)
            {
                unsigned int nReference = *pReference;
                SwapBytes(pReference, 1);
                if (nReference != s_nNullReference)
                {
                    SwapByteOrder(a_Reader, nTargetType, nReference, a_abSwapped);
                }
            }
            else
            {
                SwapByteOrder(a_Reader, GFF_TYPE_ECSTRING, nTargetOffset, a_abSwapped);
            }
        }
        else if (a_Type.IsStruct())
        {
            GFFStructReader structReader(a_Reader.m_pBuffer, a_Reader.m_nBufferSize, a_Type.m_nBaseType, (const char*)pData);
            GFFStructDefinitionReader definition = structReader.GetStructDefinition();
            for (unsigned int i = 0; i < definition.GetFieldCount(); ++i)
            {
                const GFFField* pField = definition.GetFieldByIndex(i);
                SwapByteOrder(a_Reader, pField->m_Type, a_nOffset + pField->m_nOffset, a_abSwapped);
            }
        }
        else if (a_Type.m_nBaseType == GFF_TYPE_ECSTRING)
        {
            unsigned int nStringOffset = *pData;
            SwapBytes(pData, 1);
            if (nStringOffset != s_nNullReference && !a_abSwapped[nStringOffset])
            {
                pBase = (char*)a_Reader.m_pBuffer + ((const GFFHeader*)a_Reader.m_pBuffer)->m_nDataOffset;
                unsigned int nLength = *(unsigned int*)(pBase + nStringOffset);
                unsigned int* pString = (unsigned int*)(pBase + nStringOffset);
                SwapBytes((wchar_t*)(pString + 1), nLength);
                SwapBytes(pString, 1);
                a_abSwapped[nStringOffset] = true;
            }
        }
        else if (a_Type.m_nBaseType == GFF_TYPE_TLKSTRING)
        {
            SwapBytes(pData, 1);
            if (pData[1] != 0)
            {
                SwapByteOrder(a_Reader, GFF_TYPE_ECSTRING, a_nOffset + 4, a_abSwapped);
            }
        }
        else if (GetGFFBaseTypeSize(a_Type.m_nType) > 1)
        {
            SwapBaseTypeData(a_Type.m_nType, pData, 1);
        }
        a_abSwapped[a_nOffset] = true;
    }
}

// PC 0x00A2B800
unsigned int GFFWriter::AllocateData(unsigned int a_nSize, unsigned int a_nAlignment, const void* a_pData, bool a_bIsList, unsigned int a_nCount)
{
    unsigned int nCurrentSize = m_aData.size();
    unsigned int nCountSize = 0;
    unsigned int nSize = a_nSize;
    unsigned int nPadding = 0;
    if (a_bIsList)
    {
        nCountSize = sizeof(unsigned int);
        nPadding = -(int)nCurrentSize & 3;
        m_nMaxAlignment = max(m_nMaxAlignment, 4);
        nSize *= a_nCount;
    }
    nPadding += (a_nAlignment - (nCurrentSize + nCountSize + nPadding) % a_nAlignment) % a_nAlignment;
    m_nMaxAlignment = max(m_nMaxAlignment, a_nAlignment);
    m_aData.resize(m_aData.size() + nSize + nCountSize + nPadding, 0xFF);
    unsigned int nOffset = nCurrentSize + nPadding;
    unsigned int* pData = (unsigned int*)(m_aData.GetData() + nOffset);
    if (a_bIsList)
    {
        *pData++ = a_nCount;
    }
    if (a_pData != NULL)
    {
        memcpy(pData, a_pData, nSize);
    }
    return nOffset;
}

// PC 0x00A2B900
void GFFWriter::SwapByteOrder(char* a_pBuffer, unsigned int a_nBufferSize)
{
    GFFReader reader;
    reader.m_pBuffer = a_pBuffer;
    reader.m_nBufferSize = a_nBufferSize;
    std::vector<bool> abSwapped(a_nBufferSize - ((const GFFHeader*)a_pBuffer)->m_nDataOffset, false);
    SwapByteOrder(reader, GFF_FIELD_TYPE_STRUCT, 0, abSwapped);
    GFFHeader* pHeader = (GFFHeader*)reader.m_pBuffer;
    for (unsigned int i = 0; i < pHeader->m_nStructCount; ++i)
    {
        GFFStructDefinitionReader definition = reader.GetStructDefinition(i);
        for (unsigned int j = 0; j < definition.GetFieldCount(); ++j)
        {
            ((GFFField*)definition.GetFieldByIndex(j))->SwapByteOrder();
        }
        GFFStructDefinition* pDefinition = (GFFStructDefinition*)definition.m_pDefinition;
        SwapBytes(&pDefinition->m_nFieldCount);
        SwapBytes(&pDefinition->m_nFieldOffset);
        SwapBytes(&pDefinition->m_nStructSize);
    }
    SwapBytes(&pHeader->m_nStructCount);
    SwapBytes(&pHeader->m_nDataOffset);
}

// PC 0x00A2BB00
GFFStructDefinitionEntry GFFWriter::LayoutStructDefinition(GFFStructDefinitionEntry a_Definition) const
{
    std::sort(a_Definition.m_aFields.begin(), a_Definition.m_aFields.end(), GFFWriterFieldCompare(this));
    unsigned int nOffset = 0;
    for (unsigned int i = 0; i < a_Definition.m_nFieldCount; ++i)
    {
        GFFField& field = a_Definition.m_aFields[i];
        unsigned int nAlignment = GetFieldAlignment(field.m_Type);
        field.m_nOffset = (nAlignment - nOffset % nAlignment) % nAlignment + nOffset;
        nOffset = GetFieldSize(field.m_Type) + field.m_nOffset;
    }
    if (a_Definition.m_nFieldCount != 0)
    {
        unsigned int nAlignment = GetFieldAlignment(a_Definition.m_aFields[0].m_Type);
        nOffset += (nAlignment - nOffset % nAlignment) % nAlignment;
    }
    GFFStructDefinitionReader reader = a_Definition.GetReader();
    GFFStructDefinitionEntry definition;
    definition.m_nStructType = reader.GetStructType();
    definition.m_nStructSize = nOffset;
    for (unsigned int i = 0; i < reader.GetFieldCount(); ++i)
    {
        definition.m_aFields.Add(*reader.GetFieldByIndex(i));
        definition.m_nFieldCount = definition.m_aFields.GetSize();
    }
    return definition;
}

// PC 0x00A2BD90
unsigned int GFFWriter::AllocateStruct(unsigned int a_nStructIndex, const void* a_pData)
{
    GFFStructDefinitionReader definition = GetStructDefinitionReader(a_nStructIndex);
    unsigned int nSize = definition.GetStructSize();
    unsigned int nAlignment = GetStructAlignment(definition);
    unsigned int nOffset = AllocateData(nSize, nAlignment, a_pData, false, 0);
    m_References.Insert(nOffset, a_nStructIndex | GFF_FIELD_TYPE_STRUCT);
    return nOffset;
}

// PC 0x00A2BE00
unsigned int GFFWriter::AllocateStructList(unsigned int a_nStructIndex, unsigned int a_nCount, const void* a_pData)
{
    if (a_nCount == 0)
    {
        return s_nNullReference;
    }
    GFFStructDefinitionReader definition = GetStructDefinitionReader(a_nStructIndex);
    unsigned int nSize = definition.GetStructSize();
    unsigned int nAlignment = GetStructAlignment(definition);
    unsigned int nOffset = AllocateData(nSize, nAlignment, a_pData, true, a_nCount);
    m_References.Insert(nOffset, a_nStructIndex | GFF_FIELD_TYPE_STRUCT | GFF_FIELD_TYPE_LIST);
    return nOffset;
}

// PC 0x00A2BE90
unsigned int GFFWriter::AllocateReferenceList(unsigned int a_nStructIndex, unsigned int a_nCount, const void* a_pData)
{
    if (a_nCount == 0)
    {
        return s_nNullReference;
    }
    unsigned int nOffset = AllocateData(sizeof(unsigned int), sizeof(unsigned int), a_pData, true, a_nCount);
    m_References.Insert(nOffset, a_nStructIndex | GFF_FIELD_TYPE_REFERENCE | GFF_FIELD_TYPE_STRUCT | GFF_FIELD_TYPE_LIST);
    return nOffset;
}

// PC 0x00A2BEF0
unsigned int GFFWriter::AllocateGenericReferenceList(unsigned int a_nCount, const void* a_pData)
{
    if (a_nCount == 0)
    {
        return s_nNullReference;
    }
    unsigned int nOffset = AllocateData(2 * sizeof(unsigned int), sizeof(unsigned int), a_pData, true, a_nCount);
    m_References.Insert(nOffset, GFF_TYPE_GENERIC | GFF_FIELD_TYPE_REFERENCE | GFF_FIELD_TYPE_LIST);
    return nOffset;
}

// PC 0x00A2BF50
void GFFWriter::GenerateOutput(unsigned int a_nPlatform, char** a_ppData, unsigned int* a_pSize)
{
    unsigned char acEndianTest[2] = { 1, 0 };
    bool bHostLittleEndian = *(unsigned short*)acEndianTest == 1;
    bool bTargetLittleEndian;
    switch (a_nPlatform)
    {
    case GFF_PLATFORM_PC:
        bTargetLittleEndian = true;
        break;
    case GFF_PLATFORM_PS3:
    case GFF_PLATFORM_XBOX360:
        bTargetLittleEndian = false;
        break;
    default:
        bTargetLittleEndian = bHostLittleEndian;
        break;
    }
    bool bSwap = bHostLittleEndian != bTargetLittleEndian;
    m_aOutput.DeleteAll(false);
    unsigned int nStructCount = m_aStructDefinitions.size();
    unsigned int nFieldCount = 0;
    for (unsigned int i = 0; i < nStructCount; ++i)
    {
        nFieldCount += GetStructDefinitionReader(i).GetFieldCount();
    }
    unsigned int nDefinitionsSize = nStructCount * sizeof(GFFStructDefinition);
    unsigned int nHeaderSize = sizeof(GFFHeader) + nDefinitionsSize + nFieldCount * sizeof(GFFField);
    unsigned int nDataOffset = nHeaderSize + (m_nMaxAlignment - nHeaderSize % m_nMaxAlignment) % m_nMaxAlignment;
    m_aOutput.resize(nDataOffset + m_aData.size(), 0xFF);
    char* pOutput = (char*)m_aOutput.GetData();
    m_Header.m_nStructCount = m_aStructDefinitions.size();
    m_Header.m_nDataOffset = nDataOffset;
    m_Header.m_nPlatform = a_nPlatform;
    memcpy(pOutput, &m_Header, sizeof(GFFHeader));
    GFFStructDefinition* pDefinition = (GFFStructDefinition*)(pOutput + sizeof(GFFHeader));
    char* pField = (char*)pDefinition + nDefinitionsSize;
    for (unsigned int i = 0; i < nStructCount; ++i)
    {
        GFFStructDefinitionReader definition = GetStructDefinitionReader(i);
        *pDefinition = *definition.m_pDefinition;
        pDefinition->m_nFieldOffset = pField - pOutput;
        unsigned int nCount = definition.GetFieldCount();
        for (unsigned int j = 0; j < nCount; ++j)
        {
            *(GFFField*)pField = *definition.GetFieldByIndex(j);
            pField += sizeof(GFFField);
        }
        ++pDefinition;
    }
    memcpy(pOutput + nDataOffset, m_aData.GetData(), m_aData.size());
    if (bSwap)
    {
        SwapByteOrder((char*)m_aOutput.GetData(), m_aOutput.size());
    }
    *a_ppData = (char*)m_aOutput.GetData();
    *a_pSize = m_aOutput.size();
}

// PC 0x00A2C240
unsigned int GFFWriter::DefineTopLevelStruct(const GFFStructDefinitionEntry& a_Definition)
{
    m_aStructDefinitions[0] = SortStructDefinition(a_Definition);
    m_aData.DeleteAll(false);
    m_aOutput.DeleteAll(false);
    m_References.clear();
    m_StringOffsets.clear();
    unsigned int nAlignment = GetStructAlignment(GetStructDefinitionReader(0));
    AllocateData(m_aStructDefinitions[0].m_nStructSize, nAlignment, NULL, false, 0);
    return 0;
}

// PC 0x00A2C3C0
GFFWriter::GFFWriter(unsigned int a_nFileType, unsigned int a_nFileVersion)
    : m_Header()
{
    m_Header.m_nMagic = GFF_MAGIC;
    m_Header.m_nVersion = GFF_VERSION_4_0;
    m_Header.m_nFileType = a_nFileType;
    m_Header.m_nFileVersion = a_nFileVersion;
    GFFStructDefinitionEntry definition;
    definition.m_nStructSize = 0xFFFFFFFF;
    m_aStructDefinitions.Add(definition);
    m_nMaxAlignment = 1;
}

GFFStructDefinitionReader GFFWriter::GetStructDefinitionReader(unsigned int a_nStructIndex) const
{
    GFFStructDefinitionReader reader = m_aStructDefinitions[a_nStructIndex].GetReader();
    return reader;
}

unsigned int GFFWriter::GetStructAlignment(const GFFStructDefinitionReader& a_Definition) const
{
    unsigned int nFieldCount = a_Definition.GetFieldCount();
    if (nFieldCount != 0)
    {
        for (unsigned int i = 0; i < nFieldCount; ++i)
        {
            const GFFField* pField = a_Definition.GetFieldByIndex(i);
            if (pField->m_nOffset == 0)
            {
                return GetFieldAlignment(pField->m_Type);
            }
        }
    }
    return 1;
}

unsigned int GFFWriter::GetFieldAlignment(GFFFieldType a_Type) const
{
    if (a_Type.IsList() || a_Type.IsReference())
    {
        return 4;
    }
    if (a_Type.IsStruct())
    {
        return GetStructAlignment(GetStructDefinitionReader(a_Type.m_nBaseType));
    }
    return GetGFFBaseTypeAlignment(a_Type.m_nBaseType);
}

unsigned int GFFWriter::GetFieldSize(GFFFieldType a_Type) const
{
    if (a_Type.IsList())
    {
        return 4;
    }
    if (a_Type.IsReference())
    {
        return a_Type.m_nBaseType == GFF_TYPE_GENERIC ? 8 : 4;
    }
    if (a_Type.IsStruct())
    {
        return GetStructDefinitionReader(a_Type.m_nBaseType).GetStructSize();
    }
    return GetGFFBaseTypeSize(a_Type.m_nBaseType);
}
