#include <windows.h>
#include "MutableGFF.h"
#include "Logging.h"

using namespace ECBase;

void* ECAllocateAligned(unsigned int a_nAlignmentShift, unsigned int a_nSize);

static const unsigned int s_nNullReference = 0xFFFFFFFF;

// PC 0x004D9450
MutableGFFAllocation::MutableGFFAllocation(MutableGFF* a_pGFF, GFFFieldType a_Type, char* a_pData, unsigned int a_nSize, char* a_pBlock) throw()
    : m_pGFF(a_pGFF)
    , m_Type(a_Type)
    , m_pData(a_pData)
    , m_nSize(a_nSize)
    , m_pBlock(a_pBlock)
    , m_pReferencedAllocations(NULL)
{
}

// PC 0x004D9680
bool CompareFieldsByLabel(const GFFField& a_Field1, const GFFField& a_Field2)
{
    return a_Field1.m_nLabel < a_Field2.m_nLabel;
}

// PC 0x004D96A0
unsigned int MutableGFFDefinition::GetStructAlignment(const GFFStructDefinitionReader& a_Definition) const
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

// PC 0x004D9D50
GFFStructDefinitionReader MutableGFFDefinition::GetStructDefinitionReader(unsigned int a_nStructIndex) const
{
    GFFStructDefinitionReader reader = m_aStructDefinitions[a_nStructIndex].GetReader();
    return reader;
}

// PC 0x004D9DB0
bool MutableGFFAllocation::GetReferencedAllocation(unsigned int a_nOffset, MutableGFFAllocation*& a_pAllocation)
{
    MutableGFFAllocation* pAllocation = NULL;
    if (m_pReferencedAllocations)
    {
        ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->Find(a_nOffset);
        if (position.m_bValid)
        {
            pAllocation = m_pReferencedAllocations->GetValue(position);
        }
    }
    a_pAllocation = pAllocation;
    return pAllocation != NULL;
}

// PC 0x004D9E10
bool MutableGFFAllocation::GetReferencedAllocation(unsigned int a_nOffset, MutableGFFAllocation*& a_pAllocation) const
{
    MutableGFFAllocation* pAllocation = NULL;
    if (m_pReferencedAllocations)
    {
        ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->Find(a_nOffset);
        if (position.m_bValid)
        {
            pAllocation = (*position.m_It).second;
        }
    }
    a_pAllocation = pAllocation;
    return pAllocation != NULL;
}

// PC 0x004D9E70
bool MutableGFFDefinition::IsStructTypeCompatible(const MutableGFFDefinition* a_pOriginalGFF, GFFFieldType a_OriginalType,
                                        const MutableGFFDefinition* a_pNewGFF, GFFFieldType a_NewType) const
{
    EC_ASSERT(a_OriginalType.IsStruct(), L"The original type passed to MutableGFF::IsStructTypeCompatible was not a struct type");
    EC_ASSERT(a_NewType.IsStruct(), L"The new type passed to MutableGFF::IsStructTypeCompatible was not a struct type");
    bool bCompatible = false;
    if (a_OriginalType.IsStruct() && a_NewType.IsStruct())
    {
        if (a_OriginalType.m_nBaseType != 0 || a_NewType.m_nBaseType != 0)
        {
            GFFStructDefinitionReader originalDefinition = a_pOriginalGFF->GetStructDefinitionReader(a_OriginalType.m_nBaseType);
            GFFStructDefinitionReader newDefinition = a_pNewGFF->GetStructDefinitionReader(a_NewType.m_nBaseType);
            unsigned int nOriginalStructType = originalDefinition.GetStructType();
            unsigned int nNewStructType = newDefinition.GetStructType();
            if (nOriginalStructType != 0xFFFFFFFF && nNewStructType != 0xFFFFFFFF && nOriginalStructType == nNewStructType)
            {
                bCompatible = true;
            }
        }
        else
        {
            bCompatible = true;
        }
    }
    return bCompatible;
}

// PC 0x004D9F10
GFFStructDefinitionReader MutableGFFDefinition::GetStructDefinition(unsigned int a_nStructIndex) const
{
    return GetStructDefinitionReader(a_nStructIndex);
}

// PC 0x004D9F30
unsigned int MutableGFFStructInstance::GetStructType() const
{
    const MutableGFFDefinition* pGFF = m_pAllocation->m_pGFF;
    return pGFF->GetStructDefinition(m_Type.m_nType).GetStructType();
}

// PC 0x004D9F60
const GFFField* MutableGFFStructInstance::GetField(unsigned int nLabel) const
{
    const MutableGFFDefinition* pGFF = m_pAllocation->m_pGFF;
    return pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(nLabel);
}

// PC 0x004D9F90
bool MutableGFFStructInstance::HasField(unsigned int nLabel) const
{
    const MutableGFFDefinition* pGFF = m_pAllocation->m_pGFF;
    return pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(nLabel) != NULL;
}

// PC 0x004D9FC0
MutableGFFStructInstance MutableGFFStructInstance::GetStruct(unsigned int a_nLabel) const
{
    const MutableGFFDefinition* pGFF = m_pAllocation->m_pGFF;
    const GFFField* pField = pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(a_nLabel);
    if (pField)
    {
        GFFFieldType type = pField->m_Type;
        if (type.IsStruct())
        {
            type.m_bIsStruct = false;
            return MutableGFFStructInstance(m_pAllocation, m_nOffset + pField->m_nOffset, type);
        }
    }
    return MutableGFFStructInstance();
}

// PC 0x004DA040
MutableGFFList<MutableGFFStructInstance> MutableGFFStructInstance::GetList(unsigned int a_nLabel) const
{
    const MutableGFFDefinition* pGFF = m_pAllocation->m_pGFF;
    const GFFField* pField = pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(a_nLabel);
    if (pField)
    {
        GFFFieldType type = pField->m_Type;
        if (type.IsList() && type.IsStruct())
        {
            type.m_bIsList = false;
            return MutableGFFList<MutableGFFStructInstance>(m_pAllocation, m_nOffset + pField->m_nOffset, type);
        }
    }
    return MutableGFFList<MutableGFFStructInstance>();
}

// PC 0x004DA0C0
MutableGFFGenericReference MutableGFFStructInstance::GetGenericReference(unsigned int a_nLabel) const
{
    const MutableGFFDefinition* pGFF = m_pAllocation->m_pGFF;
    const GFFField* pField = pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(a_nLabel);
    if (pField && pField->m_Type.IsReference() && pField->m_Type.m_nBaseType == GFF_TYPE_GENERIC)
    {
        return MutableGFFGenericReference(m_pAllocation, m_nOffset + pField->m_nOffset);
    }
    return MutableGFFGenericReference();
}

// PC 0x004DA130
MutableGFFList<MutableGFFGenericReference> MutableGFFStructInstance::GetGenericReferenceList(unsigned int a_nLabel) const
{
    const MutableGFFDefinition* pGFF = m_pAllocation->m_pGFF;
    const GFFField* pField = pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(a_nLabel);
    if (pField)
    {
        GFFFieldType type = pField->m_Type;
        if (type.IsList() && type.IsReference() && type.m_nBaseType == GFF_TYPE_GENERIC)
        {
            type.m_bIsList = false;
            return MutableGFFList<MutableGFFGenericReference>(m_pAllocation, m_nOffset + pField->m_nOffset, type);
        }
    }
    return MutableGFFList<MutableGFFGenericReference>();
}

// PC 0x004DA1C0
template <>
MutableGFFGenericReference MutableGFFList<MutableGFFGenericReference>::GetElement(unsigned int a_nIndex) const
{
    MutableGFFAllocation* pAllocation = NULL;
    if (m_pAllocation->GetReferencedAllocation(m_nOffset, pAllocation))
    {
        return MutableGFFGenericReference(pAllocation, a_nIndex * 8 + 4);
    }
    return MutableGFFGenericReference();
}

// PC 0x004DA210
unsigned int MutableGFFDefinition::UpdateDataOffset()
{
    unsigned int nFieldCount = 0;
    unsigned int nStructCount = m_aStructDefinitions.size();
    for (unsigned int i = 0; i < nStructCount; ++i)
    {
        nFieldCount += m_aStructDefinitions[i].GetReader().GetFieldCount();
    }
    unsigned int nDataOffset = sizeof(GFFHeader) + nStructCount * sizeof(GFFStructDefinition) + nFieldCount * sizeof(GFFField);
    unsigned int nAlignment = 1;
    unsigned int nDefinitionCount = m_aStructDefinitions.size();
    for (unsigned int i = 0; i < nDefinitionCount; ++i)
    {
        nAlignment = max(nAlignment, GetStructAlignment(m_aStructDefinitions[i].GetReader()));
    }
    m_Header.m_nStructCount = m_aStructDefinitions.size();
    m_Header.m_nDataOffset = nDataOffset + (nAlignment - nDataOffset % nAlignment) % nAlignment;
    return m_Header.m_nDataOffset;
}

// PC 0x004DA480
bool MutableGFFDefinition::WriteDefinitions(char* a_pBuffer) const
{
    unsigned int nStructCount = m_aStructDefinitions.size();
    *(GFFHeader*)a_pBuffer = m_Header;
    GFFStructDefinition* pDefinition = (GFFStructDefinition*)(a_pBuffer + sizeof(GFFHeader));
    GFFField* pField = (GFFField*)(pDefinition + nStructCount);
    for (unsigned int i = 0; i < nStructCount; ++i)
    {
        const GFFStructDefinitionEntry& entry = m_aStructDefinitions[i];
        GFFStructDefinitionReader reader = entry.GetReader();
        *pDefinition = entry;
        pDefinition->m_nFieldOffset = (char*)pField - a_pBuffer;
        unsigned int nFieldCount = reader.GetFieldCount();
        for (unsigned int j = 0; j < nFieldCount; ++j)
        {
            *pField = *reader.GetFieldByIndex(j);
            ++pField;
        }
        ++pDefinition;
    }
    return true;
}

// PC 0x004DA5C0
unsigned int MutableGFFDefinition::GetFieldAlignment(GFFFieldType a_Type) const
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

// PC 0x004DA630
unsigned int MutableGFFDefinition::GetFieldSize(GFFFieldType a_Type) const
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

// PC 0x004DA6B0
int MutableGFFDefinition::FindStructDefinition(unsigned int a_nStructType) const
{
    unsigned int nStructCount = m_aStructDefinitions.size();
    for (unsigned int i = 0; i < nStructCount; ++i)
    {
        if (a_nStructType == m_aStructDefinitions[i].GetReader().GetStructType())
        {
            return i;
        }
    }
    return -1;
}

// PC 0x004DA870
bool MutableGFFDefinition::GetDefaultStructMatch(const MutableGFFDefinition* a_pOriginalGFF, GFFFieldType a_OriginalType,
                                       const MutableGFFDefinition* a_pNewGFF, GFFFieldType& a_NewType) const
{
    EC_ASSERT(a_OriginalType.IsStruct(), L"The original type passed to MutableGFF::GetDefaultStructMatch was not a struct type");
    bool bResult = true;
    if (a_OriginalType.m_nBaseType == 0)
    {
        a_NewType = a_OriginalType;
    }
    else
    {
        GFFStructDefinitionReader definition = a_pOriginalGFF->GetStructDefinitionReader(a_OriginalType.m_nBaseType);
        int nStructIndex = a_pNewGFF->FindStructDefinition(definition.GetStructType());
        if (nStructIndex == -1)
        {
            return false;
        }
        a_NewType.m_nType = a_OriginalType.m_nType | (unsigned short)nStructIndex;
    }
    return bResult;
}

// PC 0x004DA8E0
bool MutableGFFDefinition::GetAllocationSize(const MutableGFFDefinition* a_pGFF, GFFFieldType a_Type, unsigned int a_nCount, unsigned int a_nOffset,
                                   unsigned int& a_nSize, unsigned int& a_nPadding, unsigned int& a_nAlignment) const
{
    unsigned int nPadding = 0;
    unsigned int nAlignment = 0;
    unsigned int nSize;
    unsigned int nCountSize;
    if (a_Type.m_nType == GFF_TYPE_ECSTRING || a_Type.IsList())
    {
        unsigned int nElementSize = 0;
        nCountSize = 4;
        if (a_Type.m_nType == GFF_TYPE_ECSTRING)
        {
            nElementSize = 2;
            nAlignment = 2;
        }
        else if (a_Type.IsList())
        {
            GFFFieldType elementType = a_Type;
            elementType.m_bIsList = false;
            nElementSize = a_pGFF->GetFieldSize(elementType);
            nAlignment = a_pGFF->GetFieldAlignment(elementType);
        }
        nSize = a_nCount * nElementSize + 4;
        nPadding = (4 - a_nOffset % 4) % 4;
    }
    else
    {
        nSize = a_pGFF->GetFieldSize(a_Type);
        nAlignment = a_pGFF->GetFieldAlignment(a_Type);
        nCountSize = 0;
    }
    a_nSize = nSize;
    a_nPadding = nPadding + (nAlignment - (a_nOffset + nPadding + nCountSize) % nAlignment) % nAlignment;
    a_nAlignment = nAlignment;
    return true;
}

// PC 0x004DA9B0
MutableGFFAllocation* MutableGFF::AllocateData(const MutableGFFDefinition* a_pGFF, GFFFieldType a_Type, unsigned int a_nCount, const void* a_pData)
{
    unsigned int nSize = 0;
    unsigned int nPadding = 0;
    unsigned int nAlignment = 0;
    GetAllocationSize(a_pGFF, a_Type, a_nCount, 0, nSize, nPadding, nAlignment);
    unsigned int nTotalSize = nPadding + nSize;
    unsigned int nAlignmentShift = 0;
    if (nAlignment != 0)
    {
        for (unsigned int nValue = (int)nAlignment >> 1; (int)nValue > 0; nValue = (int)nValue >> 1)
        {
            ++nAlignmentShift;
        }
    }
    char* pBlock = (char*)ECAllocateAligned(nAlignmentShift, nTotalSize);
    char* pData = pBlock + nPadding;
    memset(pBlock, 0xFF, nTotalSize);
    MutableGFFAllocation* pAllocation = new MutableGFFAllocation(this, a_Type, pData, nSize, pBlock);
    if (a_Type.IsList() || a_Type.m_nType == GFF_TYPE_ECSTRING)
    {
        *(unsigned int*)pData = a_nCount;
        pData += 4;
        nSize -= 4;
    }
    if (a_pData)
    {
        memcpy(pData, a_pData, nSize);
    }
    return pAllocation;
}

// PC 0x004DAAA0
MutableGFFStructInstance MutableGFF::GetRootStruct() const
{
    GFFStructDefinitionReader definition = GetStructDefinition(0);
    return MutableGFFStructInstance(m_pRootAllocation, 0, definition.GetStructType());
}

// PC 0x004DAAE0
int MutableGFFDefinition::GetStructIndex(unsigned int a_nStructType) const
{
    return FindStructDefinition(a_nStructType);
}

// PC 0x004DAAF0
unsigned int MutableGFFDefinition::GetTypeAlignment(GFFFieldType a_Type) const
{
    return GetFieldAlignment(a_Type);
}

// PC 0x004DAB10
unsigned int MutableGFFDefinition::GetTypeSize(GFFFieldType a_Type) const
{
    return GetFieldSize(a_Type);
}

// PC 0x004DAB30
bool MutableGFFDefinition::CompareFieldsByAlignment(const GFFField& a_Field1, const GFFField& a_Field2) const
{
    unsigned int nAlignment1 = GetFieldAlignment(a_Field1.m_Type);
    unsigned int nAlignment2 = GetFieldAlignment(a_Field2.m_Type);
    if (nAlignment1 > nAlignment2)
    {
        return true;
    }
    if (nAlignment1 < nAlignment2)
    {
        return false;
    }
    return a_Field1.m_nLabel < a_Field2.m_nLabel;
}

// PC 0x004DACD0
bool MutableGFFAllocation::IsDataUnset(unsigned int a_nOffset, GFFFieldType a_Type)
{
    unsigned int nSize = m_pGFF->GetTypeSize(a_Type);
    if (m_pData)
    {
        const unsigned char* pData = (const unsigned char*)m_pData + a_nOffset;
        for (unsigned int i = 0; i < nSize; ++i)
        {
            if (*pData != 0xFF)
            {
                return false;
            }
            ++pData;
        }
    }
    if (m_pReferencedAllocations)
    {
        for (ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->GetHeadPosition();
             position.m_bValid; m_pReferencedAllocations->GetNext(position))
        {
            unsigned int nReferenceOffset = m_pReferencedAllocations->GetKey(position);
            if (nReferenceOffset >= a_nOffset && nReferenceOffset < a_nOffset + nSize)
            {
                return false;
            }
        }
    }
    return true;
}

// PC 0x004DADD0
bool MutableGFF::WriteAllocation(MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset, char* a_pBuffer,
                                 unsigned int a_nBufferSize) const
{
    unsigned int nSize = a_pAllocation->m_nSize;
    if (a_nOffset > a_nBufferSize)
    {
        EC_ASSERT(false, L"Can not write allocation because the offset given is larger than the allocated buffer.");
        return false;
    }
    if (a_nOffset + nSize > a_nBufferSize)
    {
        EC_ASSERT(false, L"Can not write allocation because the offset given and allocation size extends past the allocated buffer.");
        return false;
    }
    memcpy(a_pBuffer + a_nOffset, a_pAllocation->m_pData, nSize);
    ECMap<unsigned int, MutableGFFAllocation*>* pReferences = a_pAllocation->m_pReferencedAllocations;
    if (pReferences)
    {
        for (ECMap<unsigned int, MutableGFFAllocation*>::Position position = pReferences->GetHeadPosition();
             position.m_bValid; pReferences->GetNext(position))
        {
            MutableGFFAllocation* pReference = pReferences->GetValue(position);
            if (pReference)
            {
                unsigned int nReferenceOffset = a_pAllocation->GetData<unsigned int>(pReferences->GetKey(position), GFF_TYPE_UINT32);
                if (!WriteAllocation(pReference, nReferenceOffset, a_pBuffer, a_nBufferSize))
                {
                    return false;
                }
            }
        }
    }
    return true;
}

// PC 0x004DAF10
bool MutableGFF::LayoutAllocation(MutableGFFAllocation* a_pAllocation, unsigned int& a_nDataOffset, unsigned int& a_nOffset) const
{
    unsigned int nOffset = a_nOffset;
    GFFFieldType type = a_pAllocation->m_Type;
    unsigned int nCount = 0;
    if (type.m_nType == GFF_TYPE_ECSTRING || type.IsList())
    {
        nCount = a_pAllocation->GetData<unsigned int>(0, GFF_TYPE_UINT32);
    }
    unsigned int nSize = 0;
    unsigned int nPadding = 0;
    unsigned int nAlignment;
    GetAllocationSize(this, type, nCount, nOffset, nSize, nPadding, nAlignment);
    a_nDataOffset = nOffset + nPadding;
    a_nOffset = nSize + nOffset + nPadding;
    ECMap<unsigned int, MutableGFFAllocation*>* pReferences = a_pAllocation->m_pReferencedAllocations;
    if (pReferences)
    {
        for (ECMap<unsigned int, MutableGFFAllocation*>::Position position = pReferences->GetHeadPosition();
             position.m_bValid; pReferences->GetNext(position))
        {
            unsigned int nReferenceOffset = (*position.m_It).first;
            MutableGFFAllocation* pReference = pReferences->GetValue(position);
            if (pReference)
            {
                unsigned int nDataOffset = 0;
                if (!LayoutAllocation(pReference, nDataOffset, a_nOffset))
                {
                    return false;
                }
                a_pAllocation->SetData(nReferenceOffset, nDataOffset);
            }
            else
            {
                a_pAllocation->SetData(nReferenceOffset, s_nNullReference);
            }
        }
    }
    return true;
}

// PC 0x004DB0B0
bool MutableGFFDefinition::GetAllocationSize(GFFFieldType a_Type, unsigned int a_nCount, unsigned int a_nOffset, unsigned int& a_nSize,
                                   unsigned int& a_nPadding, unsigned int& a_nAlignment) const
{
    return GetAllocationSize(this, a_Type, a_nCount, a_nOffset, a_nSize, a_nPadding, a_nAlignment);
}

// PC 0x004DB0E0
MutableGFFAllocation* MutableGFF::AllocateData(GFFFieldType a_Type, unsigned int a_nCount, const void* a_pData)
{
    return AllocateData(this, a_Type, a_nCount, a_pData);
}

// PC 0x004DB100
bool MutableGFF::ValidateAllocation(const MutableGFFAllocation* a_pAllocation) const
{
    GFFFieldType type = a_pAllocation->m_Type;
    unsigned int nSize;
    if (type.m_nType == GFF_TYPE_ECSTRING)
    {
        nSize = a_pAllocation->GetData<unsigned int>(0, GFF_TYPE_UINT32) * 2 + 4;
    }
    else if (type.IsList())
    {
        type.m_bIsList = false;
        nSize = a_pAllocation->GetData<unsigned int>(0, GFF_TYPE_UINT32) * GetTypeSize(type) + 4;
    }
    else
    {
        nSize = GetTypeSize(type);
    }
    unsigned int nAlignment = GetTypeAlignment(type);
    EC_ASSERT((a_pAllocation->m_pData - a_pAllocation->m_pBlock) % nAlignment == 0, L"Allocation is not aligned");
    if (nSize != a_pAllocation->m_nSize)
    {
        return false;
    }
    ECMap<unsigned int, MutableGFFAllocation*>* pReferences = a_pAllocation->m_pReferencedAllocations;
    if (pReferences)
    {
        for (ECMap<unsigned int, MutableGFFAllocation*>::Position position = pReferences->GetHeadPosition();
             position.m_bValid; pReferences->GetNext(position))
        {
            MutableGFFAllocation* pReference = (*position.m_It).second;
            if (pReference && !ValidateAllocation(pReference))
            {
                return false;
            }
        }
    }
    return true;
}

// PC 0x004DB240
bool MutableGFFStructInstance::IsFieldUnset(unsigned int a_nLabel) const
{
    GFFStructDefinitionReader definition = m_pAllocation->m_pGFF->GetStructDefinition(m_Type.m_nType);
    const GFFField* pField = definition.GetFieldByLabel(a_nLabel);
    if (pField)
    {
        return m_pAllocation->IsDataUnset(m_nOffset + pField->m_nOffset, pField->m_Type);
    }
    return true;
}

// PC 0x004DB2A0
template <>
unsigned int MutableGFFList<MutableGFFStructInstance>::GetListSize() const
{
    MutableGFFAllocation* pAllocation = NULL;
    if (m_pAllocation->GetReferencedAllocation(m_nOffset, pAllocation))
    {
        return pAllocation->GetData<unsigned int>(0, GFF_TYPE_UINT32);
    }
    return 0;
}

// PC 0x004DB2E0
template <>
MutableGFFStructInstance MutableGFFList<MutableGFFStructInstance>::GetElement(unsigned int a_nIndex) const
{
    MutableGFFAllocation* pAllocation = NULL;
    if (m_pAllocation->GetReferencedAllocation(m_nOffset, pAllocation))
    {
        GFFFieldType type = m_Type;
        type.m_bIsStruct = false;
        return MutableGFFStructInstance(pAllocation, a_nIndex * m_pAllocation->m_pGFF->GetTypeSize(m_Type) + 4, type);
    }
    return MutableGFFStructInstance();
}

// PC 0x004DB360
GFFFieldType MutableGFFGenericReference::GetTargetType() const
{
    return GFFFieldType(m_pAllocation->GetData<unsigned int>(m_nOffset, GFF_TYPE_UINT32));
}

// PC 0x004DB5B0
bool MutableGFF::Validate() const
{
    return ValidateAllocation(m_pRootAllocation);
}

// PC 0x004DBF40
bool MutableGFF::WriteToBuffer(ECDynArray<unsigned char>& a_aBuffer)
{
    unsigned int nDataOffset = UpdateDataOffset();
    unsigned int nRootOffset;
    unsigned int nDataSize = 0;
    LayoutAllocation(m_pRootAllocation, nRootOffset, nDataSize);
    a_aBuffer.resize(nDataOffset + nDataSize, 0xFF);
    WriteDefinitions(a_aBuffer.empty() ? NULL : (char*)&a_aBuffer.front());
    char* pData = a_aBuffer.empty() ? NULL : (char*)&a_aBuffer.front();
    WriteAllocation(m_pRootAllocation, 0, pData + nDataOffset, nDataSize);
    return true;
}

// PC 0x004DC210
bool MutableGFFAllocation::RemoveReference(unsigned int a_nOffset, MutableGFFAllocation*& a_pAllocation)
{
    a_pAllocation = NULL;
    if (m_pReferencedAllocations)
    {
        ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->Find(a_nOffset);
        if (position.m_bValid)
        {
            a_pAllocation = (*position.m_It).second;
            m_pReferencedAllocations->Remove(position);
        }
        if (m_pReferencedAllocations->size() == 0)
        {
            delete m_pReferencedAllocations;
            m_pReferencedAllocations = NULL;
        }
    }
    SetData(a_nOffset, s_nNullReference);
    return true;
}

// PC 0x004DC430
MutableGFFAllocation::~MutableGFFAllocation()
{
    if (m_pReferencedAllocations)
    {
        ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->GetHeadPosition();
        while (position.m_bValid)
        {
            delete m_pReferencedAllocations->GetValue(position);
            m_pReferencedAllocations->GetNext(position);
        }
        delete m_pReferencedAllocations;
        m_pReferencedAllocations = NULL;
    }
    delete[] m_pBlock;
    m_pBlock = NULL;
    m_pData = NULL;
}

// PC 0x004DC530
bool MutableGFFAllocation::SetReference(unsigned int a_nOffset, MutableGFFAllocation* a_pAllocation)
{
    if (a_pAllocation && m_pReferencedAllocations == NULL)
    {
        m_pReferencedAllocations = new ECMap<unsigned int, MutableGFFAllocation*>(NULL);
    }
    if (m_pReferencedAllocations)
    {
        ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->Find(a_nOffset);
        if (position.m_bValid)
        {
            delete (*position.m_It).second;
            if (a_pAllocation)
            {
                (*position.m_It).second = a_pAllocation;
            }
            else
            {
                m_pReferencedAllocations->Remove(position);
                if (m_pReferencedAllocations->size() == 0)
                {
                    delete m_pReferencedAllocations;
                    m_pReferencedAllocations = NULL;
                }
            }
        }
        else if (a_pAllocation)
        {
            m_pReferencedAllocations->Add(a_nOffset, a_pAllocation);
        }
    }
    SetData(a_nOffset, s_nNullReference);
    return true;
}

// PC 0x004DC680
bool MutableGFFAllocation::DeleteReference(unsigned int a_nOffset)
{
    if (m_pReferencedAllocations)
    {
        ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->Find(a_nOffset);
        if (position.m_bValid)
        {
            delete (*position.m_It).second;
            m_pReferencedAllocations->Remove(position);
        }
        if (m_pReferencedAllocations->size() == 0)
        {
            delete m_pReferencedAllocations;
            m_pReferencedAllocations = NULL;
        }
    }
    SetData(a_nOffset, s_nNullReference);
    return true;
}

// PC 0x004DC750
bool MutableGFFAllocation::Resize(unsigned int a_nSize, unsigned int a_nPadding, unsigned int a_nAlignment)
{
    unsigned int nOldSize = m_nSize;
    char* pOldData = m_pData;
    char* pOldBlock = m_pBlock;
    if (nOldSize == a_nSize && (unsigned int)(m_pData - pOldBlock) == a_nPadding && (unsigned int)pOldBlock % a_nAlignment == 0)
    {
        return true;
    }
    unsigned int nAlignmentShift = 0;
    if (a_nAlignment != 0)
    {
        for (unsigned int nValue = (int)a_nAlignment >> 1; (int)nValue > 0; nValue = (int)nValue >> 1)
        {
            ++nAlignmentShift;
        }
    }
    char* pBlock = (char*)ECAllocateAligned(nAlignmentShift, a_nPadding + a_nSize);
    char* pData = pBlock + a_nPadding;
    memset(pBlock, 0xFF, a_nPadding + a_nSize);
    memcpy(pData, pOldData, nOldSize < a_nSize ? nOldSize : a_nSize);
    m_pData = pData;
    m_nSize = a_nSize;
    m_pBlock = pBlock;
    delete[] pOldBlock;
    if (nOldSize > a_nSize && m_pReferencedAllocations)
    {
        ECMap<unsigned int, MutableGFFAllocation*>::Position position = m_pReferencedAllocations->GetHeadPosition();
        while (position.m_bValid)
        {
            if (m_pReferencedAllocations->GetKey(position) >= a_nSize)
            {
                delete m_pReferencedAllocations->GetValue(position);
                position = m_pReferencedAllocations->Remove(position);
            }
            else
            {
                m_pReferencedAllocations->GetNext(position);
            }
        }
        if (m_pReferencedAllocations->size() == 0)
        {
            delete m_pReferencedAllocations;
            m_pReferencedAllocations = NULL;
        }
    }
    return true;
}

// PC 0x004DC930
bool MutableGFFAllocation::ShiftData(unsigned int a_nOffset, int a_nShift)
{
    if (a_nOffset >= m_nSize)
    {
        EC_LOG(EC::LogType_FW_GFF, L"MutableGFF - Attempting to shift data that doesn't belong to the allocation");
        return false;
    }
    unsigned int nNewOffset = a_nOffset + a_nShift;
    if ((int)nNewOffset < 0)
    {
        EC_LOG(EC::LogType_FW_GFF, L"MutableGFF - Attempting to shift data before the start of the allocation");
        return false;
    }
    if (nNewOffset >= m_nSize)
    {
        EC_LOG(EC::LogType_FW_GFF, L"MutableGFF - Attempting to shift data past the end of the allocation");
        return false;
    }
    char* pSource = m_pData + a_nOffset;
    char* pDestination = pSource + a_nShift;
    unsigned int nShiftSize = abs(a_nShift);
    unsigned int nMoveSize;
    if (pDestination > pSource)
    {
        nMoveSize = m_nSize - nShiftSize - a_nOffset;
        memcpy(pDestination, pSource, nMoveSize);
        memset(pSource, 0xFF, nShiftSize);
    }
    else
    {
        nMoveSize = m_nSize - a_nOffset;
        memcpy(pDestination, pSource, nMoveSize);
        memset(pDestination + nMoveSize, 0xFF, nShiftSize);
    }
    if (m_pReferencedAllocations == NULL)
    {
        return true;
    }
    ECMap<unsigned int, MutableGFFAllocation*>* pReferences = new ECMap<unsigned int, MutableGFFAllocation*>(NULL);
    ECMap<unsigned int, MutableGFFAllocation*>::Position position;
    m_pReferencedAllocations->GetHeadPosition(position);
    while (position.m_bValid)
    {
        unsigned int nReference = m_pReferencedAllocations->GetKey(position);
        bool bKeep = true;
        if (nReference >= a_nOffset)
        {
            if (nReference < a_nOffset + nMoveSize)
            {
                EC_ASSERT(!pReferences->Find(nReference + a_nShift).m_bValid, L"Memory overwrite resulting in lost allocation.");
                nReference += a_nShift;
            }
            else
            {
                bKeep = false;
            }
        }
        else if (nReference < nNewOffset)
        {
            EC_ASSERT(!pReferences->Find(nReference).m_bValid, L"Memory overwrite resulting in lost allocation.");
        }
        else
        {
            bKeep = false;
        }
        if (bKeep)
        {
            pReferences->Add(nReference, m_pReferencedAllocations->GetValue(position));
        }
        else
        {
            delete m_pReferencedAllocations->GetValue(position);
        }
        m_pReferencedAllocations->GetNext(position);
    }
    delete m_pReferencedAllocations;
    m_pReferencedAllocations = pReferences;
    if (pReferences->size() == 0)
    {
        delete pReferences;
        m_pReferencedAllocations = NULL;
    }
    return true;
}

// PC 0x004DCB70
bool MutableGFF::RestructureAllocation(MutableGFFAllocation* a_pAllocation, const MutableGFFDefinition* a_pOriginalGFF, GFFFieldType a_NewType,
                                       const MutableGFFDefinition* a_pNewGFF, MutableGFFAllocation*& a_pNewAllocation)
{
    a_pNewAllocation = NULL;
    if (a_pAllocation == NULL)
    {
        return true;
    }
    GFFFieldType originalType = a_pAllocation->m_Type;
    if (!originalType.IsGenericReference() && !originalType.IsStruct() && originalType.m_nType == a_NewType.m_nType)
    {
        a_pNewAllocation = a_pAllocation;
        return true;
    }
    bool bGenericReferenceList = originalType.IsGenericReference() && originalType.IsList() && a_NewType.IsGenericReference() && a_NewType.IsList();
    bool bCompatibleStruct = originalType.IsStruct() && a_NewType.IsStruct() && originalType.IsReference() == a_NewType.IsReference() &&
                             a_NewType.IsList() == originalType.IsList() &&
                             IsStructTypeCompatible(a_pOriginalGFF, originalType, a_pNewGFF, a_NewType);
    if (bGenericReferenceList || bCompatibleStruct)
    {
        bool bList = originalType.IsList();
        unsigned int nCount = 0;
        if (bList)
        {
            nCount = a_pAllocation->GetData<unsigned int>(0, GFF_TYPE_UINT32);
        }
        unsigned int nSize = 0;
        unsigned int nPadding = 0;
        unsigned int nAlignment = 0;
        GetAllocationSize(a_pNewGFF, a_NewType, nCount, 0, nSize, nPadding, nAlignment);
        unsigned int nTotalSize = nPadding + nSize;
        unsigned int nAlignmentShift = 0;
        if (nAlignment != 0)
        {
            for (unsigned int nValue = (int)nAlignment >> 1; (int)nValue > 0; nValue = (int)nValue >> 1)
            {
                ++nAlignmentShift;
            }
        }
        char* pBlock = (char*)ECAllocateAligned(nAlignmentShift, nTotalSize);
        char* pData = pBlock + nPadding;
        memset(pBlock, 0xFF, nTotalSize);
        MutableGFFAllocation* pNewAllocation = new MutableGFFAllocation(this, a_NewType, pData, nSize, pBlock);
        if (!bList)
        {
            if (!RestructureAllocationData(a_pOriginalGFF, a_pAllocation, 0, originalType, a_pNewGFF, pNewAllocation, 0, a_NewType))
            {
                delete pNewAllocation;
                delete a_pAllocation;
                return false;
            }
        }
        else
        {
            pNewAllocation->SetData(0, nCount);
            GFFFieldType originalElementType = originalType;
            originalElementType.m_bIsList = false;
            GFFFieldType newElementType = a_NewType;
            newElementType.m_bIsList = false;
            unsigned int nOriginalElementSize = a_pOriginalGFF->GetFieldSize(originalElementType);
            unsigned int nNewElementSize = a_pNewGFF->GetFieldSize(newElementType);
            unsigned int nOriginalOffset = 4;
            unsigned int nNewOffset = 4;
            for (unsigned int i = 0; i < nCount; ++i)
            {
                if (!RestructureAllocationData(a_pOriginalGFF, a_pAllocation, nOriginalOffset, originalElementType, a_pNewGFF, pNewAllocation,
                                               nNewOffset, newElementType))
                {
                    delete pNewAllocation;
                    delete a_pAllocation;
                    return false;
                }
                nOriginalOffset += nOriginalElementSize;
                nNewOffset += nNewElementSize;
            }
        }
        delete a_pAllocation;
        a_pNewAllocation = pNewAllocation;
        return true;
    }
    EC_LOG(EC::LogType_FW_GFF, L"MutableGFF::RestructureAllocation could not find an acceptable conversion - data will be lost.");
    delete a_pAllocation;
    a_pNewAllocation = NULL;
    return true;
}

// PC 0x004DCF00
bool MutableGFF::RestructureAllocationData(const MutableGFFDefinition* a_pOriginalGFF, MutableGFFAllocation* a_pAllocation, unsigned int a_nOffset,
                                           GFFFieldType a_Type, const MutableGFFDefinition* a_pNewGFF, MutableGFFAllocation* a_pNewAllocation,
                                           unsigned int a_nNewOffset, GFFFieldType a_NewType)
{
    bool bList = a_Type.IsList();
    if (a_Type.IsList() || a_Type.IsGenericReference() || a_Type.IsReference())
    {
        bool bNewList = a_NewType.IsList();
        bool bReference = a_Type.IsReference();
        if (bList == bNewList && a_Type.IsGenericReference() == a_NewType.IsGenericReference() && bReference == a_NewType.IsReference() &&
            (!a_Type.IsStruct() || IsStructTypeCompatible(a_pOriginalGFF, a_Type, a_pNewGFF, a_NewType)))
        {
            unsigned int nOffset = a_nOffset;
            bool bConverted = true;
            GFFFieldType targetType = a_NewType;
            unsigned int nNewOffset = a_nNewOffset;
            if (!bList)
            {
                if (a_Type.IsGenericReference())
                {
                    GFFFieldType referencedType = a_pAllocation->GetData<unsigned int>(nOffset, a_Type);
                    if (referencedType.IsStruct())
                    {
                        bConverted = GetDefaultStructMatch(a_pOriginalGFF, referencedType, a_pNewGFF, targetType);
                    }
                    else
                    {
                        targetType = referencedType;
                    }
                    nOffset += 4;
                    nNewOffset = a_nNewOffset + 4;
                }
                else
                {
                    if (!bReference)
                    {
                        EC_LOG(EC::LogType_FW_GFF, L"MutableGFF - RestructureAllocationData was not completed.");
                        return false;
                    }
                    targetType.m_bIsReference = false;
                }
            }
            MutableGFFAllocation* pNewReference = NULL;
            MutableGFFAllocation* pReference = NULL;
            MutableGFFAllocation* pRestructured = NULL;
            if (a_pAllocation->RemoveReference(nOffset, pReference))
            {
                if (bConverted)
                {
                    if (!RestructureAllocation(pReference, a_pOriginalGFF, targetType, a_pNewGFF, pRestructured))
                    {
                        delete pReference;
                        return false;
                    }
                    pNewReference = pRestructured;
                    a_pNewAllocation->SetReference(nNewOffset, pRestructured);
                }
                else
                {
                    delete pReference;
                    EC_LOG(EC::LogType_FW_GFF, L"MutableGFF::RestructureAllocationData - could not find valid conversion for data type 0x%X",
                           a_Type.m_nType);
                }
            }
            if (a_NewType.IsGenericReference() && !bNewList && pNewReference)
            {
                a_pNewAllocation->SetData(a_nNewOffset, pNewReference->m_Type);
                return true;
            }
            return true;
        }
        EC_LOG(EC::LogType_FW_GFF, L"MutableGFF::RestructureAllocationData - could not convert data types from 0x%X to 0x%X", a_Type.m_nType,
               a_NewType.m_nType);
    }
    else if (a_Type.IsStruct())
    {
        if (a_NewType.IsStruct() && !a_NewType.IsList() && !a_NewType.IsReference() &&
            IsStructTypeCompatible(a_pOriginalGFF, a_Type, a_pNewGFF, a_NewType))
        {
            GFFStructDefinitionReader definition = a_pOriginalGFF->GetStructDefinitionReader(a_Type.m_nBaseType);
            GFFStructDefinitionReader newDefinition = a_pNewGFF->GetStructDefinitionReader(a_NewType.m_nBaseType);
            unsigned int nFieldCount = definition.GetFieldCount();
            for (unsigned int i = 0; i < nFieldCount; ++i)
            {
                const GFFField* pField = definition.GetFieldByIndex(i);
                const GFFField* pNewField = newDefinition.GetFieldByLabel(pField->m_nLabel);
                if (pNewField)
                {
                    if (!RestructureAllocationData(a_pOriginalGFF, a_pAllocation, a_nOffset + pField->m_nOffset, pField->m_Type, a_pNewGFF,
                                                   a_pNewAllocation, a_nNewOffset + pNewField->m_nOffset, pNewField->m_Type))
                    {
                        return false;
                    }
                }
            }
            return true;
        }
        EC_LOG(EC::LogType_FW_GFF, L"MutableGFF::RestructureAllocationData - could not convert data types from 0x%X to 0x%X", a_Type.m_nType,
               a_NewType.m_nType);
    }
    else
    {
        if (a_Type.m_nBaseType == a_NewType.m_nBaseType && a_NewType.m_nType == a_NewType.m_nBaseType)
        {
            memcpy(a_pNewAllocation->m_pData + a_nNewOffset, a_pAllocation->m_pData + a_nOffset, a_pOriginalGFF->GetFieldSize(a_Type));
            MutableGFFAllocation* pReference = NULL;
            if (a_Type.m_nType == GFF_TYPE_ECSTRING)
            {
                if (a_pAllocation->RemoveReference(a_nOffset, pReference) && pReference)
                {
                    a_pNewAllocation->SetReference(a_nNewOffset, pReference);
                }
            }
            else if (a_Type.m_nType == GFF_TYPE_TLKSTRING)
            {
                if (a_pAllocation->RemoveReference(a_nOffset + 4, pReference) && pReference)
                {
                    a_pNewAllocation->SetReference(a_nNewOffset + 4, pReference);
                    return true;
                }
            }
            return true;
        }
        EC_LOG(EC::LogType_FW_GFF, L"MutableGFF::RestructureAllocationData - could not convert data types from 0x%X to 0x%X", a_Type.m_nType,
               a_NewType.m_nType);
    }
    return true;
}

// PC 0x004DD320
bool MutableGFF::ReadAllocation(const char* a_pBuffer, unsigned int a_nBufferSize, unsigned int a_nOffset, GFFFieldType a_Type,
                                MutableGFFAllocation*& a_pAllocation)
{
    if (a_nOffset > a_nBufferSize)
    {
        return false;
    }
    unsigned int nCount = 0;
    if (a_Type.m_nType == GFF_TYPE_ECSTRING || a_Type.IsList())
    {
        nCount = *(const unsigned int*)(a_pBuffer + a_nOffset);
    }
    unsigned int nSize = 0;
    unsigned int nPadding = 0;
    unsigned int nAlignment = 0;
    GetAllocationSize(this, a_Type, nCount, 0, nSize, nPadding, nAlignment);
    unsigned int nTotalSize = nPadding + nSize;
    if (nSize + a_nOffset > a_nBufferSize)
    {
        return false;
    }
    unsigned int nAlignmentShift = 0;
    if (nAlignment != 0)
    {
        for (unsigned int nValue = (int)nAlignment >> 1; (int)nValue > 0; nValue = (int)nValue >> 1)
        {
            ++nAlignmentShift;
        }
    }
    char* pBlock = (char*)ECAllocateAligned(nAlignmentShift, nTotalSize);
    char* pData = pBlock + nPadding;
    memset(pBlock, 0xFF, nTotalSize);
    memcpy(pData, a_pBuffer + a_nOffset, nSize);
    MutableGFFAllocation* pAllocation = new MutableGFFAllocation(this, a_Type, pData, nSize, pBlock);
    if (!a_Type.IsList())
    {
        if (a_Type.IsStruct() && !ReadAllocationData(a_pBuffer, a_nBufferSize, pAllocation, 0, a_Type))
        {
            delete pAllocation;
            return false;
        }
    }
    else
    {
        GFFFieldType elementType = a_Type;
        elementType.m_bIsList = false;
        unsigned int nElementSize = GetTypeSize(elementType);
        unsigned int nOffset = 4;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (!ReadAllocationData(a_pBuffer, a_nBufferSize, pAllocation, nOffset, elementType))
            {
                delete pAllocation;
                return false;
            }
            nOffset += nElementSize;
        }
    }
    a_pAllocation = pAllocation;
    return true;
}

// PC 0x004DD520
bool MutableGFF::ReadAllocationData(const char* a_pBuffer, unsigned int a_nBufferSize, MutableGFFAllocation* a_pAllocation,
                                    unsigned int a_nOffset, GFFFieldType a_Type)
{
    if (a_Type.IsList() || a_Type.IsGenericReference() || a_Type.IsReference() || a_Type.m_nType == GFF_TYPE_ECSTRING)
    {
        unsigned int nOffset = a_nOffset;
        GFFFieldType targetType = a_Type;
        if (!a_Type.IsList())
        {
            if (a_Type.IsGenericReference())
            {
                targetType = a_pAllocation->GetData<unsigned int>(a_nOffset, a_Type);
                nOffset += 4;
            }
            else if (a_Type.IsReference())
            {
                targetType.m_bIsReference = false;
            }
            else if (a_Type.m_nType != GFF_TYPE_ECSTRING)
            {
                return false;
            }
        }
        unsigned int nDataOffset = a_pAllocation->GetData<unsigned int>(nOffset, GFF_TYPE_UINT32);
        if (nDataOffset != s_nNullReference)
        {
            MutableGFFAllocation* pReference = NULL;
            if (!ReadAllocation(a_pBuffer, a_nBufferSize, nDataOffset, targetType, pReference) ||
                !a_pAllocation->SetReference(nOffset, pReference))
            {
                return false;
            }
        }
    }
    else if (a_Type.m_nType == GFF_TYPE_TLKSTRING)
    {
        unsigned int nOffset = a_nOffset + 4;
        unsigned int nDataOffset = a_pAllocation->GetData<unsigned int>(nOffset, a_Type);
        if (nDataOffset != 0 && nDataOffset != s_nNullReference)
        {
            MutableGFFAllocation* pReference = NULL;
            if (!ReadAllocation(a_pBuffer, a_nBufferSize, nDataOffset, GFF_TYPE_ECSTRING, pReference) ||
                !a_pAllocation->SetReference(nOffset, pReference))
            {
                return false;
            }
        }
    }
    else if (a_Type.IsStruct())
    {
        GFFStructDefinitionReader definition = GetStructDefinition(a_Type.m_nBaseType);
        unsigned int nFieldCount = definition.GetFieldCount();
        for (unsigned int i = 0; i < nFieldCount; ++i)
        {
            const GFFField* pField = definition.GetFieldByIndex(i);
            if (!ReadAllocationData(a_pBuffer, a_nBufferSize, a_pAllocation, a_nOffset + pField->m_nOffset, pField->m_Type))
            {
                return false;
            }
        }
    }
    return true;
}

// PC 0x004DD730
template <>
void MutableGFFList<MutableGFFStructInstance>::SetListSize(unsigned int a_nSize)
{
    unsigned int nSize = GetListSize();
    if (a_nSize == 0)
    {
        m_pAllocation->DeleteReference(m_nOffset);
        return;
    }
    if (a_nSize != nSize)
    {
        MutableGFFAllocation* pAllocation = NULL;
        if (m_pAllocation->GetReferencedAllocation(m_nOffset, pAllocation))
        {
            unsigned int nAllocationSize = 0;
            unsigned int nPadding = 0;
            unsigned int nAlignment = 0;
            GFFFieldType type = m_Type;
            type.m_bIsList = true;
            m_pAllocation->m_pGFF->GetAllocationSize(type, a_nSize, 0, nAllocationSize, nPadding, nAlignment);
            pAllocation->SetData(0, a_nSize);
            pAllocation->Resize(nAllocationSize, nPadding, nAlignment);
        }
        else
        {
            GFFFieldType type = m_Type;
            type.m_bIsList = true;
            m_pAllocation->SetReference(m_nOffset, m_pAllocation->m_pGFF->AllocateData(type, a_nSize, NULL));
        }
    }
}

// PC 0x004DD810
template <>
bool MutableGFFList<MutableGFFStructInstance>::RemoveElement(unsigned int a_nIndex)
{
    MutableGFFAllocation* pAllocation = NULL;
    if (m_pAllocation->GetReferencedAllocation(m_nOffset, pAllocation))
    {
        unsigned int nSize = pAllocation->GetData<unsigned int>(0, GFF_TYPE_UINT32);
        if (a_nIndex < nSize)
        {
            unsigned int nElementSize = pAllocation->m_pGFF->GetTypeSize(m_Type);
            unsigned int nElementOffset = a_nIndex * nElementSize + 4;
            unsigned int nNewSize = nSize - 1;
            if (a_nIndex == nNewSize || pAllocation->ShiftData(nElementOffset + nElementSize, -(int)nElementSize))
            {
                unsigned int nAllocationSize = 0;
                unsigned int nPadding = 0;
                unsigned int nAlignment = 0;
                GFFFieldType type = m_Type;
                type.m_bIsList = true;
                m_pAllocation->m_pGFF->GetAllocationSize(type, nNewSize, 0, nAllocationSize, nPadding, nAlignment);
                pAllocation->SetData(0, nNewSize);
                return pAllocation->Resize(nAllocationSize, nPadding, nAlignment);
            }
        }
    }
    return false;
}

// PC 0x004DD910
template <>
MutableGFFStructInstance MutableGFFList<MutableGFFStructInstance>::AddListElement()
{
    unsigned int nSize = GetListSize() + 1;
    SetListSize(nSize);
    return GetElement(nSize);
}

// PC 0x004DD940
void MutableGFFGenericReference::SetTargetStruct(GFFFieldType a_Type)
{
    a_Type.m_bIsStruct = true;
    m_pAllocation->SetReference(m_nOffset + 4, m_pAllocation->m_pGFF->AllocateData(a_Type, 0, NULL));
    m_pAllocation->SetData(m_nOffset, a_Type.m_nType);
}

class FieldAlignmentCompare
{
public:
    FieldAlignmentCompare(const MutableGFFDefinition* a_pDefinition)
        : m_pDefinition(a_pDefinition)
    {
    }

    bool operator()(const GFFField& a_Field1, const GFFField& a_Field2) const
    {
        return m_pDefinition->CompareFieldsByAlignment(a_Field1, a_Field2);
    }

    const MutableGFFDefinition* m_pDefinition;
};

// PC 0x004DDE40
GFFStructDefinitionEntry MutableGFFDefinition::LayoutStructDefinition(GFFStructDefinitionEntry a_Definition) const
{
    std::sort(a_Definition.m_aFields.begin(), a_Definition.m_aFields.end(), FieldAlignmentCompare(this));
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

// PC 0x004DE0D0
bool MutableGFFDefinition::UpdateStructDefinitions(unsigned int a_nStructIndex)
{
    unsigned int nCount = m_aStructDefinitions.GetSize();
    for (unsigned int i = 0; i < nCount; ++i)
    {
        GFFStructDefinitionReader reader = m_aStructDefinitions[i].GetReader();
        unsigned int nFieldCount = reader.GetFieldCount();
        for (unsigned int j = 0; j < nFieldCount; ++j)
        {
            const GFFField* pField = reader.GetFieldByIndex(j);
            if (pField->m_Type.m_nBaseType == a_nStructIndex && pField->m_Type.IsStruct() && !pField->m_Type.IsReference() &&
                !pField->m_Type.IsList())
            {
                GFFStructDefinitionEntry definition;
                definition.m_nStructType = reader.GetStructType();
                for (unsigned int k = 0; k < nFieldCount; ++k)
                {
                    const GFFField* pDefinitionField = reader.GetFieldByIndex(k);
                    definition.AddField(pDefinitionField->m_nLabel, pDefinitionField->m_Type);
                }
                m_aStructDefinitions[i] = SortStructDefinition(LayoutStructDefinition(definition));
                UpdateStructDefinitions(i);
                break;
            }
        }
    }
    return true;
}

// PC 0x004DE780
unsigned int MutableGFFDefinition::SetTopLevelStructDefinition(const GFFStructDefinitionEntry& a_Definition)
{
    m_aStructDefinitions[0] = SortStructDefinition(a_Definition);
    UpdateStructDefinitions(0);
    return 0;
}

// PC 0x004DEA20
unsigned int MutableGFFDefinition::DefineTopLevelStruct(const GFFStructDefinitionEntry& a_Definition)
{
    return SetTopLevelStructDefinition(LayoutStructDefinition(a_Definition));
}

// PC 0x004DEAC0
unsigned int MutableGFF::ChangeTopLevelStruct(const GFFStructDefinitionEntry& a_Definition)
{
    if (m_pNewDefinition == NULL)
    {
        m_pNewDefinition = new MutableGFFDefinition(*this);
    }
    return m_pNewDefinition->DefineTopLevelStruct(a_Definition);
}

// PC 0x004DEB60
bool MutableGFF::ApplyStructDefinitionChanges()
{
    if (m_pNewDefinition)
    {
        if (m_pRootAllocation)
        {
            MutableGFFAllocation* pRootAllocation = NULL;
            bool bResult = RestructureAllocation(m_pRootAllocation, this, GFF_FIELD_TYPE_STRUCT, m_pNewDefinition, pRootAllocation);
            m_pRootAllocation = pRootAllocation;
            MutableGFFDefinition::operator=(*m_pNewDefinition);
            delete m_pNewDefinition;
            m_pNewDefinition = NULL;
            return bResult;
        }
        MutableGFFDefinition::operator=(*m_pNewDefinition);
        delete m_pNewDefinition;
        m_pNewDefinition = NULL;
        m_pRootAllocation = AllocateData(this, GFF_FIELD_TYPE_STRUCT, 0, NULL);
        return true;
    }
    return false;
}

// PC 0x004DEE40
MutableGFFDefinition::MutableGFFDefinition()
    : m_Header()
{
    m_Header.m_nMagic = GFF_MAGIC;
    m_Header.m_nVersion = GFF_VERSION_4_0;
    m_Header.m_nPlatform = GFF_PLATFORM_PC;
    GFFStructDefinitionEntry definition;
    definition.m_nStructSize = 0xFFFFFFFF;
    m_aStructDefinitions.Add(definition);
}

// PC 0x004DEF00
void MutableGFFDefinition::Clear()
{
    m_Header.m_nStructCount = 0;
    m_Header.m_nDataOffset = 0;
    m_aStructDefinitions.DeleteAll(false);
}

// PC 0x004DEF20
bool MutableGFFDefinition::ReadDefinitions(const char* a_pBuffer, unsigned int a_nBufferSize)
{
    GFFReader reader;
    reader.m_pBuffer = a_pBuffer;
    reader.m_nBufferSize = a_nBufferSize;
    memcpy(&m_Header, a_pBuffer, sizeof(GFFHeader));
    unsigned int nCount = ((const GFFHeader*)a_pBuffer)->m_nStructCount;
    m_aStructDefinitions.reserve(nCount);
    for (unsigned int i = 0; i < nCount; ++i)
    {
        GFFStructDefinitionReader definitionReader = reader.GetStructDefinition(i);
        GFFStructDefinitionEntry definition;
        definition.m_nStructType = definitionReader.GetStructType();
        definition.m_nStructSize = definitionReader.GetStructSize();
        unsigned int nFieldCount = definitionReader.GetFieldCount();
        for (unsigned int j = 0; j < nFieldCount; ++j)
        {
            definition.m_aFields.Add(*definitionReader.GetFieldByIndex(j));
            definition.m_nFieldCount = definition.m_aFields.GetSize();
        }
        m_aStructDefinitions.Add(definition);
    }
    return true;
}

// PC 0x004DF060
unsigned int MutableGFFDefinition::AddStructDefinition(const GFFStructDefinitionEntry& a_Definition)
{
    GFFStructDefinitionEntry definition = SortStructDefinition(a_Definition);
    if (definition.m_nStructType != 0)
    {
        unsigned int nCount = m_aStructDefinitions.GetSize();
        for (unsigned int i = 0; i < nCount; ++i)
        {
            if (m_aStructDefinitions[i].m_nStructType == definition.m_nStructType)
            {
                m_aStructDefinitions[i] = definition;
                UpdateStructDefinitions(i);
                return i;
            }
        }
    }
    unsigned int nIndex;
    {
        GFFStructDefinitionEntry newDefinition = SortStructDefinition(a_Definition);
        nIndex = m_aStructDefinitions.Find(newDefinition);
        if (nIndex == -1)
        {
            nIndex = m_aStructDefinitions.GetSize();
            m_aStructDefinitions.Add(newDefinition);
        }
    }
    UpdateStructDefinitions(nIndex);
    return nIndex;
}

// PC 0x004DF230
unsigned int MutableGFFDefinition::DefineStruct(const GFFStructDefinitionEntry& a_Definition)
{
    return AddStructDefinition(LayoutStructDefinition(a_Definition));
}

// PC 0x004DF2D0
MutableGFF::MutableGFF()
{
    m_pNewDefinition = NULL;
    m_pRootAllocation = NULL;
}

// PC 0x004DF2F0
unsigned int MutableGFF::ChangeStruct(const GFFStructDefinitionEntry& a_Definition)
{
    if (m_pNewDefinition == NULL)
    {
        m_pNewDefinition = new MutableGFFDefinition(*this);
    }
    return m_pNewDefinition->DefineStruct(a_Definition);
}

// PC 0x004DF390
void MutableGFF::Clear()
{
    MutableGFFDefinition::Clear();
    delete m_pNewDefinition;
    m_pNewDefinition = NULL;
    delete m_pRootAllocation;
    m_pRootAllocation = NULL;
}

// PC 0x004DF3E0
bool MutableGFF::ReadFromBuffer(const char* a_pBuffer, unsigned int a_nBufferSize)
{
    GFFReader reader;
    reader.m_pBuffer = a_pBuffer;
    reader.m_nBufferSize = a_nBufferSize;
    if (a_pBuffer == NULL || a_nBufferSize <= sizeof(GFFHeader) || ((const GFFHeader*)a_pBuffer)->m_nMagic != GFF_MAGIC ||
        ((const GFFHeader*)a_pBuffer)->m_nVersion != GFF_VERSION_4_0)
    {
        return false;
    }
    Clear();
    bool bResult = ReadDefinitions(a_pBuffer, a_nBufferSize);
    MutableGFFAllocation* pRootAllocation = NULL;
    if (bResult)
    {
        unsigned int nDataOffset = ((const GFFHeader*)reader.m_pBuffer)->m_nDataOffset;
        GFFFieldType rootType = reader.GetStructDefinition(0).GetStructType();
        rootType.m_bIsStruct = true;
        bResult = ReadAllocation(a_pBuffer + nDataOffset, a_nBufferSize - nDataOffset, 0, rootType, pRootAllocation);
        if (bResult)
        {
            m_pRootAllocation = pRootAllocation;
        }
    }
    return bResult;
}

// PC 0x004DF490
MutableGFF::~MutableGFF()
{
    Clear();
}
