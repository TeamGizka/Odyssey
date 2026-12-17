#include <string.h>
#include "scriptcompiler.h"
#include "../WorldDatabase/ResourceProxy.h"

using ECBase::ECString;

// PC 0x00A32300
unsigned int CScriptCompiler::HashString(const wchar_t* pString)
{
    if (m_pnHashString == NULL || pString == NULL)
    {
        return 0;
    }

    unsigned int nNameHash = 0;
    unsigned int nLength = wcslen(pString);

    for (unsigned int nCount = 0; nCount < nLength; ++nCount)
    {
        nNameHash = (nNameHash ^ m_pnHashString[pString[nCount]]) + 512 + nCount;
    }
    return nNameHash;
}

// PC 0x00A32360
CScriptParseTreeNode::~CScriptParseTreeNode()
{
    if (m_psStringData != NULL)
    {
        delete m_psStringData;
        m_psStringData = NULL;
    }
}

// PC 0x00A323E0
CScriptCompilerIdListEntry::~CScriptCompilerIdListEntry()
{
    if (m_pchParameters != NULL)
    {
        delete[] m_pchParameters;
    }
    if (m_psStructureParameterNames != NULL)
    {
        delete[] m_psStructureParameterNames;
    }
    if (m_pbOptionalParameters != NULL)
    {
        delete[] m_pbOptionalParameters;
    }
    if (m_pnOptionalParameterIntegerData != NULL)
    {
        delete[] m_pnOptionalParameterIntegerData;
    }
    if (m_pfOptionalParameterFloatData != NULL)
    {
        delete[] m_pfOptionalParameterFloatData;
    }
    if (m_psOptionalParameterStringData != NULL)
    {
        delete[] m_psOptionalParameterStringData;
    }
    if (m_poidOptionalParameterObjectData != NULL)
    {
        delete[] m_poidOptionalParameterObjectData;
    }
    if (m_pfOptionalParameterVectorData != NULL)
    {
        delete[] m_pfOptionalParameterVectorData;
    }
}

// PC 0x00A32510
CScriptCompilerIncludeFileStackEntry::~CScriptCompilerIncludeFileStackEntry()
{
    delete m_pScriptResource;
}

// PC 0x00A32580
unsigned int CScriptCompiler::HashString(const ECString& sString)
{
    if (m_pnHashString == NULL)
    {
        return 0;
    }

    unsigned int nNameHash = 0;
    unsigned int nLength = sString.GetLength();
    const wchar_t* pString = sString.CStr();

    for (unsigned int nCount = 0; nCount < nLength; ++nCount)
    {
        nNameHash = (nNameHash ^ m_pnHashString[pString[nCount]]) + 512 + nCount;
    }
    return nNameHash;
}

// PC 0x00A325D0
unsigned int CScriptCompiler::HashManagerDelete(unsigned int nType, unsigned int nTypeIndex)
{
    unsigned int nNameHash = 0;

    if (nType == CSCRIPTCOMPILER_HASH_IDENTIFIER)
    {
        nNameHash = HashString(m_pcIdentifierList[nTypeIndex].m_psIdentifier);
    }
    else if (nType == CSCRIPTCOMPILER_HASH_KEYWORD)
    {
        nNameHash = HashString(m_pcKeywordList[nTypeIndex].m_sKeyword.CStr());
    }
    else if (nType == CSCRIPTCOMPILER_HASH_ENGINE_STRUCTURE)
    {
        nNameHash = HashString(m_psEngineDefinedStructureName[nTypeIndex]);
    }

    unsigned int nSlot = nNameHash & CSCRIPTCOMPILER_HASH_INDEX_MASK;
    unsigned int nLastSlot = (nSlot + CSCRIPTCOMPILER_HASH_INDEX_MASK) & CSCRIPTCOMPILER_HASH_INDEX_MASK;

    while (TRUE)
    {
        if (m_pcHashTable[nSlot].m_nHash == nNameHash &&
            m_pcHashTable[nSlot].m_nIdentifierType == nType &&
            m_pcHashTable[nSlot].m_nIndex == nTypeIndex)
        {
            break;
        }
        if (nSlot == nLastSlot)
        {
            break;
        }
        nSlot = (nSlot + 1) & CSCRIPTCOMPILER_HASH_INDEX_MASK;
    }

    if (m_pcHashTable[nSlot].m_nIdentifierType == nType &&
        m_pcHashTable[nSlot].m_nIndex == nTypeIndex &&
        m_pcHashTable[nSlot].m_nHash == nNameHash)
    {
        m_pcHashTable[nSlot].m_nHash = 0;
        m_pcHashTable[nSlot].m_nIdentifierType = 0;
        m_pcHashTable[nSlot].m_nIndex = 0;
    }

    return 0;
}

// PC 0x00A326D0
void CScriptCompiler::ShutDown()
{
    if (m_pSRStack != NULL)
    {
        delete[] m_pSRStack;
    }

    if (m_pcIdentifierList != NULL)
    {
        delete[] m_pcIdentifierList;
    }

    if (m_pcVarStackList != NULL)
    {
        delete[] m_pcVarStackList;
    }

    for (int nCount = CSCRIPTCOMPILER_KEYWORD_COUNT - 1; nCount >= 0; --nCount)
    {
        HashManagerDelete(CSCRIPTCOMPILER_HASH_KEYWORD, nCount);
    }

    if (m_pcKeywordList != NULL)
    {
        delete[] m_pcKeywordList;
    }

    if (m_pcStructList != NULL)
    {
        delete[] m_pcStructList;
        m_pcStructList = NULL;
    }

    if (m_pcStructFieldList != NULL)
    {
        delete[] m_pcStructFieldList;
        m_pcStructFieldList = NULL;
    }

    if (m_psEngineDefinedStructureName != NULL)
    {
        delete[] m_psEngineDefinedStructureName;
        m_psEngineDefinedStructureName = NULL;
    }

    if (m_pbEngineDefinedStructureValid != NULL)
    {
        delete[] m_pbEngineDefinedStructureValid;
        m_pbEngineDefinedStructureValid = NULL;
    }

    if (m_ppsNodeFileNames != NULL)
    {
        for (int nCount = 0; nCount < CSCRIPTCOMPILER_MAX_DEBUG_FILES; ++nCount)
        {
            if (m_ppsNodeFileNames[nCount] != NULL)
            {
                delete m_ppsNodeFileNames[nCount];
                m_ppsNodeFileNames[nCount] = NULL;
            }
        }
        delete[] m_ppsNodeFileNames;
        m_ppsNodeFileNames = NULL;

        for (int nLevel = 0; nLevel < CSCRIPTCOMPILER_INCLUDE_LEVELS; ++nLevel)
        {
            if (m_pcIncludeFileStack[nLevel] != NULL)
            {
                delete m_pcIncludeFileStack[nLevel];
            }
            m_pcIncludeFileStack[nLevel] = NULL;
        }
    }
}

// PC 0x00A328A0
CScriptCompiler::~CScriptCompiler()
{
    ShutDown();

    if (m_pcHashTable != NULL)
    {
        delete[] m_pcHashTable;
        m_pcHashTable = NULL;
    }

    if (m_pnHashString != NULL)
    {
        delete[] m_pnHashString;
        m_pnHashString = NULL;
    }

    if (m_pchResolvedOutput != NULL)
    {
        delete[] m_pchResolvedOutput;
        m_pchResolvedOutput = NULL;
    }

    if (m_pFirstNodePool != NULL)
    {
        CScriptParseTreeNodeBlock* pNextBlock = m_pFirstNodePool;
        while (pNextBlock != NULL)
        {
            CScriptParseTreeNodeBlock* pBlock = pNextBlock;
            pNextBlock = pBlock->m_pNext;
            delete pBlock;
        }
    }
}
