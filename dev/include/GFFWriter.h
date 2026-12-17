#ifndef GFFWRITER_H
#define GFFWRITER_H

#include <vector>
#include "../Shared/BaseClasses/ECString.h"
#include "../Shared/BaseClasses/ECDynArray.h"
#include "../Shared/BaseClasses/ECMap.h"
#include "../Shared/BaseClasses/ECHashMap.h"
#include "GFFReader.h"
#include "MutableGFF.h"

enum
{
    GFF_PLATFORM_PS3 = 0x20335350,
    GFF_PLATFORM_XBOX360 = 0x30363358
};

class GFFWriter;

class GFFStructInstanceWriter
{
public:
    GFFStructInstanceWriter()
        : m_pWriter(NULL)
    {
    }
    GFFStructInstanceWriter(GFFWriter* a_pWriter, unsigned int a_nStructIndex, unsigned int a_nOffset);

    GFFStructInstanceWriter GetStruct(const GFFField* a_pField) const;
    char* GetData() const;
    char* GetFieldData(const GFFField* a_pField) const;
    void SetReference(const GFFField* a_pField, unsigned int a_nOffset);
    void SetReference(const GFFField* a_pField, GFFFieldType a_Type, unsigned int a_nOffset);
    void SetReference(const GFFField* a_pField, const GFFStructInstanceWriter& a_Target);
    GFFStructDefinitionReader GetDefinition() const;

    GFFWriter*   m_pWriter;
    unsigned int m_nStructIndex;
    unsigned int m_nOffset;
};

class GFFGenericReferenceListWriter
{
public:
    GFFGenericReferenceListWriter(GFFWriter* a_pWriter, unsigned int a_nOffset)
        : m_pWriter(a_pWriter)
        , m_nOffset(a_nOffset)
    {
    }

    GFFWriter*   m_pWriter;
    unsigned int m_nOffset;
};

class GFFStructListWriter
{
public:
    GFFStructListWriter(GFFWriter* a_pWriter, unsigned int a_nOffset, unsigned int a_nStructIndex)
        : m_pWriter(a_pWriter)
        , m_nOffset(a_nOffset)
        , m_nStructIndex(a_nStructIndex)
    {
    }

    GFFWriter*   m_pWriter;
    unsigned int m_nOffset;
    unsigned int m_nStructIndex;
};

class GFFWriter
{
public:
    GFFWriter(unsigned int a_nFileType, unsigned int a_nFileVersion);

    GFFStructInstanceWriter GetTopLevelStruct();
    GFFGenericReferenceListWriter GetGenericReferenceList(unsigned int a_nOffset);
    bool CompareFieldsByAlignment(const GFFField& a_Field1, const GFFField& a_Field2) const;
    GFFStructInstanceWriter GetStruct(unsigned int a_nOffset);
    GFFStructListWriter GetStructList(int a_nOffset);
    unsigned int AllocateData(unsigned int a_nSize, unsigned int a_nAlignment, const void* a_pData, bool a_bIsList, unsigned int a_nCount);
    GFFStructDefinitionEntry LayoutStructDefinition(GFFStructDefinitionEntry a_Definition) const;
    unsigned int AllocateStruct(unsigned int a_nStructIndex, const void* a_pData);
    unsigned int AllocateStructList(unsigned int a_nStructIndex, unsigned int a_nCount, const void* a_pData);
    unsigned int AllocateReferenceList(unsigned int a_nStructIndex, unsigned int a_nCount, const void* a_pData);
    unsigned int AllocateGenericReferenceList(unsigned int a_nCount, const void* a_pData);
    void GenerateOutput(unsigned int a_nPlatform, char** a_ppData, unsigned int* a_pSize);
    unsigned int DefineTopLevelStruct(const GFFStructDefinitionEntry& a_Definition);

    GFFStructDefinitionEntry SortStructDefinition(GFFStructDefinitionEntry a_Definition) const
    {
        std::sort(a_Definition.m_aFields.begin(), a_Definition.m_aFields.end(), CompareFieldsByLabel);
        if (a_Definition.m_nStructSize == 0)
        {
            a_Definition.m_nStructSize = 1;
        }
        return a_Definition;
    }
    GFFStructDefinitionReader GetStructDefinitionReader(unsigned int a_nStructIndex) const;
    unsigned int GetFieldAlignment(GFFFieldType a_Type) const;
    unsigned int GetFieldSize(GFFFieldType a_Type) const;
    unsigned int GetStructAlignment(const GFFStructDefinitionReader& a_Definition) const;

    static void SwapByteOrder(GFFReader a_Reader, GFFFieldType a_Type, unsigned int a_nOffset, std::vector<bool>& a_abSwapped);
    static void SwapByteOrder(char* a_pBuffer, unsigned int a_nBufferSize);

    GFFHeader                                                   m_Header;
    ECBase::ECDynArray<GFFStructDefinitionEntry>                m_aStructDefinitions;
    ECBase::ECDynArray<unsigned char>                           m_aData;
    unsigned int                                                m_nMaxAlignment;
    ECBase::ECHashMap<unsigned int, unsigned int>               m_References;
    ECBase::ECDynArray<unsigned char>                           m_aOutput;
    ECBase::ECMap<ECBase::ECString, unsigned int>               m_StringOffsets;
};

#endif // GFFWRITER_H
