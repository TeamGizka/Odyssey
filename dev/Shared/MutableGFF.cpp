#include <windows.h>
#include "MutableGFF.h"
#include "Logging.h"

using namespace ECBase;

void* ECAllocateAligned(unsigned int a_nAlignmentShift, unsigned int a_nSize);

// PC 0x004D9680
bool CompareFieldsByLabel(const GFFField& a_Field1, const GFFField& a_Field2)
{
    return a_Field1.m_nLabel < a_Field2.m_nLabel;
}

// PC 0x004D96A0
unsigned int MutableGFF::GetStructAlignment(const GFFStructDefinitionReader& a_Definition) const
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
GFFStructDefinitionReader MutableGFF::GetStructDefinitionReader(unsigned int a_nStructIndex) const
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
bool MutableGFF::IsStructTypeCompatible(const MutableGFF* a_pOriginalGFF, GFFFieldType a_OriginalType,
                                        const MutableGFF* a_pNewGFF, GFFFieldType a_NewType) const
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
GFFStructDefinitionReader MutableGFF::GetStructDefinition(unsigned int a_nStructIndex) const
{
    return GetStructDefinitionReader(a_nStructIndex);
}

// PC 0x004D9F30
unsigned int MutableGFFStructInstance::GetStructType() const
{
    const MutableGFF* pGFF = m_pAllocation->m_pGFF;
    return pGFF->GetStructDefinition(m_Type.m_nType).GetStructType();
}

// PC 0x004D9F60
const GFFField* MutableGFFStructInstance::GetField(unsigned int nLabel) const
{
    const MutableGFF* pGFF = m_pAllocation->m_pGFF;
    return pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(nLabel);
}

// PC 0x004D9F90
bool MutableGFFStructInstance::HasField(unsigned int nLabel) const
{
    const MutableGFF* pGFF = m_pAllocation->m_pGFF;
    return pGFF->GetStructDefinition(m_Type.m_nType).GetFieldByLabel(nLabel) != NULL;
}

// PC 0x004D9FC0
MutableGFFStructInstance MutableGFFStructInstance::GetStruct(unsigned int a_nLabel) const
{
    const MutableGFF* pGFF = m_pAllocation->m_pGFF;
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
    const MutableGFF* pGFF = m_pAllocation->m_pGFF;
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
    const MutableGFF* pGFF = m_pAllocation->m_pGFF;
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
    const MutableGFF* pGFF = m_pAllocation->m_pGFF;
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
unsigned int MutableGFF::UpdateDataOffset()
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
bool MutableGFF::WriteDefinitions(char* a_pBuffer) const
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
unsigned int MutableGFF::GetFieldAlignment(GFFFieldType a_Type) const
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
unsigned int MutableGFF::GetFieldSize(GFFFieldType a_Type) const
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
int MutableGFF::FindStructDefinition(unsigned int a_nStructType) const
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
bool MutableGFF::GetDefaultStructMatch(const MutableGFF* a_pOriginalGFF, GFFFieldType a_OriginalType,
                                       const MutableGFF* a_pNewGFF, GFFFieldType& a_NewType) const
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
bool MutableGFF::GetAllocationSize(const MutableGFF* a_pGFF, GFFFieldType a_Type, unsigned int a_nCount, unsigned int a_nOffset,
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
MutableGFFAllocation* MutableGFF::AllocateData(const MutableGFF* a_pGFF, GFFFieldType a_Type, unsigned int a_nCount, const void* a_pData)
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
int MutableGFF::GetStructIndex(unsigned int a_nStructType) const
{
    return FindStructDefinition(a_nStructType);
}

// PC 0x004DAAF0
unsigned int MutableGFF::GetTypeAlignment(GFFFieldType a_Type) const
{
    return GetFieldAlignment(a_Type);
}

// PC 0x004DAB10
unsigned int MutableGFF::GetTypeSize(GFFFieldType a_Type) const
{
    return GetFieldSize(a_Type);
}

// PC 0x004DAB30
bool MutableGFF::CompareFieldsByAlignment(const GFFField& a_Field1, const GFFField& a_Field2) const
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
