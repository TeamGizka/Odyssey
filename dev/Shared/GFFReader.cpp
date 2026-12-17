#include "GFFReader.h"
#include "Logging.h"

// PC 0x004D5070
GFFStructDefinitionReader::GFFStructDefinitionReader(const char* a_pBuffer, unsigned int a_nBufferSize,
                                                     const GFFStructDefinition* a_pDefinition, const GFFField* a_pFields)
    : m_pBuffer(a_pBuffer)
    , m_nBufferSize(a_nBufferSize)
    , m_pDefinition(a_pDefinition)
    , m_pFields(a_pFields)
{
    if (a_pBuffer == NULL || a_nBufferSize == 0 || a_pDefinition == NULL || a_pFields == NULL
        || (const char*)a_pDefinition > a_pBuffer + a_nBufferSize || (const char*)a_pDefinition <= a_pBuffer
        || (const char*)a_pFields > a_pBuffer + a_nBufferSize || (const char*)a_pFields <= a_pBuffer)
    {
        m_pBuffer = NULL;
        m_nBufferSize = 0;
        m_pDefinition = NULL;
        m_pFields = NULL;
    }
}

// PC 0x004D5120
GFFGenericReferenceReader GFFReferenceListReader::GetElement(unsigned int a_nIndex) const
{
    return GFFGenericReferenceReader(m_pBuffer, m_nBufferSize, m_pList[a_nIndex + 1], m_nStructIndex);
}

// PC 0x004D5150
bool operator==(const GFFStructReader& a_Struct1, const GFFStructReader& a_Struct2)
{
    return a_Struct1.m_pBuffer == a_Struct2.m_pBuffer && a_Struct1.m_nBufferSize == a_Struct2.m_nBufferSize
        && a_Struct1.m_nStructIndex == a_Struct2.m_nStructIndex && a_Struct1.m_pData == a_Struct2.m_pData;
}

// PC 0x004D5190
bool operator==(const GFFField& a_Field1, const GFFField& a_Field2)
{
    return a_Field1.m_nLabel == a_Field2.m_nLabel && a_Field1.m_Type.m_nType == a_Field2.m_Type.m_nType
        && a_Field1.m_nOffset == a_Field2.m_nOffset;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004D51D0
unsigned int GFFStructDefinitionReader::GetStructType() const
{
    if (m_pDefinition)
    {
        return m_pDefinition->m_nStructType;
    }
    EC_ASSERT(false, L"GFFStructDefinitionReader::GetStructType() on NULL struct definition - default returned.");
    return 0xFFFFFFFF;
}

//
//
// PC 0x004D51E0
unsigned int GFFStructDefinitionReader::GetFieldCount() const
{
    if (m_pDefinition)
    {
        return m_pDefinition->m_nFieldCount;
    }
    EC_ASSERT(false, L"GFFStructDefinitionReader::GetFieldCount() on NULL struct definition - default returned.");
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004D51F0
unsigned int GFFStructDefinitionReader::GetStructSize() const
{
    if (m_pDefinition)
    {
        return m_pDefinition->m_nStructSize;
    }
    EC_ASSERT(false, L"GFFStructDefinitionReader::GetStructSize() on NULL struct definition - default returned.");
    return 0;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004D5200
const GFFField* GFFStructDefinitionReader::GetFieldByIndex(unsigned int a_nIndex) const
{
    if (m_pDefinition && m_pFields && a_nIndex < GetFieldCount())
    {
        return &m_pFields[a_nIndex];
    }
    EC_ASSERT(false, L"GFFStructDefinitionReader::GetFieldByIndex() on invalid struct definition - default returned.");
    return NULL;
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004D5230
const GFFField* GFFStructDefinitionReader::GetFieldByLabel(unsigned int a_nLabel) const
{
    if (m_pDefinition && m_pFields)
    {
        int nLow = 0;
        int nHigh = GetFieldCount() - 1;
        while (nLow <= nHigh)
        {
            int nMiddle = (nLow + nHigh) / 2;
            const GFFField* pField = &m_pFields[nMiddle];
            if (m_pBuffer && m_nBufferSize
                && ((const char*)pField > m_pBuffer + m_nBufferSize || (const char*)pField <= m_pBuffer))
            {
                return NULL;
            }
            if (a_nLabel == pField->m_nLabel)
            {
                return pField;
            }
            if (a_nLabel < pField->m_nLabel)
            {
                nHigh = nMiddle - 1;
            }
            else
            {
                nLow = nMiddle + 1;
            }
        }
        return NULL;
    }
    EC_ASSERT(false, L"GFFStructDefinitionReader::GetFieldByLabel() on invalid struct definition - default returned.");
    return NULL;
}

// PC 0x004D52B0
GFFFieldType GFFStructReader::GetFieldType(const GFFField* a_pField) const
{
    GFFFieldType type = a_pField->m_Type;
    if (type.m_nBaseType == GFF_TYPE_GENERIC)
    {
        type = *(const GFFFieldType*)(m_pData + a_pField->m_nOffset);
    }
    return type;
}

// PC 0x004D52E0
unsigned int GFFStructReader::GetReferenceOffset(const GFFField* a_pField) const
{
    if (a_pField->m_Type.m_nBaseType == GFF_TYPE_GENERIC)
    {
        return *(const unsigned int*)(m_pData + a_pField->m_nOffset + 4);
    }
    return *(const unsigned int*)(m_pData + a_pField->m_nOffset);
}

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x004D5310
GFFStructReader GFFStructReader::GetStruct(const GFFField* a_pField) const
{
    if (a_pField)
    {
        EC_ASSERT(!a_pField->m_Type.IsList(), L"Expected struct but found list (field [%u])", a_pField->m_nLabel);
        EC_ASSERT(!a_pField->m_Type.IsReference(), L"Expected struct but found reference (field [%u])", a_pField->m_nLabel);
        EC_ASSERT(a_pField->m_Type.IsStruct(), L"Expected struct but found base type (field [%u])", a_pField->m_nLabel);
        return GFFStructReader(m_pBuffer, m_nBufferSize, a_pField->m_Type.m_nBaseType, m_pData + a_pField->m_nOffset);
    }
    else
    {
        EC_LOG(EC::LogType_FW_GFF, L"Reading missing field from GFF. Returning invalid struct");
    }
    return GFFStructReader();
}

// PC 0x004D5360
GFFStructReader GFFReader::GetRootStruct() const
{
    const GFFHeader* pHeader = (const GFFHeader*)m_pBuffer;
    return GFFStructReader(m_pBuffer, m_nBufferSize, 0, m_pBuffer + pHeader->m_nDataOffset);
}

// PC 0x004D53A0
GFFStructDefinitionReader GFFReader::GetStructDefinition(unsigned int a_nIndex) const
{
    const GFFStructDefinition* pDefinition = (const GFFStructDefinition*)(m_pBuffer + sizeof(GFFHeader)) + a_nIndex;
    const GFFField* pFields = NULL;
    if (pDefinition)
    {
        pFields = (const GFFField*)(m_pBuffer + pDefinition->m_nFieldOffset);
    }
    return GFFStructDefinitionReader(m_pBuffer, m_nBufferSize, pDefinition, pFields);
}

// PC 0x004D53E0
GFFStructReader GFFGenericReferenceReader::GetStruct() const
{
    if (m_nOffset == 0xFFFFFFFF)
    {
        return GFFStructReader(NULL, 0, 0, NULL);
    }
    const GFFHeader* pHeader = (const GFFHeader*)m_pBuffer;
    return GFFStructReader(m_pBuffer, m_nBufferSize, m_nStructIndex, m_pBuffer + m_nOffset + pHeader->m_nDataOffset);
}

GFFReader GFFStructReader::GetReader() const
{
    return GFFReader(m_pBuffer, m_nBufferSize);
}

// PC 0x004D5440
GFFStructDefinitionReader GFFStructListReader::GetStructDefinition() const
{
    GFFReader reader(m_pBuffer, m_nBufferSize);
    return reader.GetStructDefinition(m_nStructIndex);
}

// PC 0x004D5470
GFFStructReader GFFStructListReader::GetElement(unsigned int a_nIndex) const
{
    return GFFStructReader(m_pBuffer, m_nBufferSize, m_nStructIndex,
                           (const char*)m_pList + 4 + GetStructDefinition().GetStructSize() * a_nIndex);
}

// PC 0x004D54D0
GFFStructDefinitionReader GFFStructReader::GetStructDefinition() const
{
    return GetReader().GetStructDefinition(m_nStructIndex);
}

// PC 0x004D5500
bool GFFStructReader::HasField(unsigned int a_nLabel) const
{
    return GetStructDefinition().GetFieldByLabel(a_nLabel) != NULL;
}
