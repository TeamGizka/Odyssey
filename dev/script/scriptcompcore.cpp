///////////////////////////////////////////////////////////////////////////////
//  scriptcompcore.cpp
//
//  The script compiler: its set-up, the hash table of its names, and the
//  compiling of a file.
///////////////////////////////////////////////////////////////////////////////

#include <stdio.h>
#include <string.h>
#include "script.h"
#include "scriptinternal.h"

CScriptCompilerIdListEntry::CScriptCompilerIdListEntry()
{
    m_nIdentifierType = 0;
    m_nReturnType = 0;
    m_bImplementationInPlace = FALSE;

    m_nIntegerData = 0;
    m_fFloatData = 0.0f;
    m_fVectorData[0] = 0.0f;
    m_fVectorData[1] = 0.0f;
    m_fVectorData[2] = 0.0f;
    m_nParameters = 0;
    m_nNonOptionalParameters = 0;

    m_nParameterSpace = 0;
    m_pchParameters = NULL;
    m_psStructureParameterNames = NULL;
    m_pbOptionalParameters = NULL;
    m_pnOptionalParameterIntegerData = NULL;
    m_pfOptionalParameterFloatData = NULL;
    m_psOptionalParameterStringData = NULL;
    m_poidOptionalParameterObjectData = NULL;
    m_pfOptionalParameterVectorData = NULL;

    m_nBinarySourceStart = -1;
    m_nBinarySourceFinish = -1;
    m_nBinaryDestinationStart = -1;
    m_nBinaryDestinationFinish = -1;
}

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

int CScriptCompilerIdListEntry::ExpandParameterSpace()
{
    int nNewParameterSpace;

    if (m_nParameterSpace == CSCRIPTCOMPILERIDLISTENTRY_MAX_PARAMETERS)
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_TOO_MANY_PARAMETERS_ON_FUNCTION;
    }

    if (m_nParameterSpace == 0)
    {
        nNewParameterSpace = 4;
    }
    else
    {
        nNewParameterSpace = m_nParameterSpace * 2;
    }

    char* pchNewParameters = new char[nNewParameterSpace];
    CExoString* psNewStructureParameterNames = new CExoString[nNewParameterSpace];
    BOOL* pbNewOptionalParameters = new BOOL[nNewParameterSpace];
    int* pnNewOptionalParameterIntegerData = new int[nNewParameterSpace];
    float* pfNewOptionalParameterFloatData = new float[nNewParameterSpace];
    CExoString* psNewOptionalParameterStringData = new CExoString[nNewParameterSpace];
    unsigned long* poidNewOptionalParameterObjectData = new unsigned long[nNewParameterSpace];
    float* pfNewOptionalParameterVectorData = new float[nNewParameterSpace * 3];

    int nCount;

    if (m_nParameterSpace != 0)
    {
        for (nCount = 0; nCount < m_nParameterSpace; ++nCount)
        {
            pchNewParameters[nCount] = m_pchParameters[nCount];
        }
        for (nCount = 0; nCount < m_nParameterSpace; ++nCount)
        {
            psNewStructureParameterNames[nCount] = m_psStructureParameterNames[nCount];
        }
        for (nCount = 0; nCount < m_nParameterSpace; ++nCount)
        {
            pbNewOptionalParameters[nCount] = m_pbOptionalParameters[nCount];
        }
        for (nCount = 0; nCount < m_nParameterSpace; ++nCount)
        {
            pnNewOptionalParameterIntegerData[nCount] = m_pnOptionalParameterIntegerData[nCount];
        }
        for (nCount = 0; nCount < m_nParameterSpace; ++nCount)
        {
            pfNewOptionalParameterFloatData[nCount] = m_pfOptionalParameterFloatData[nCount];
        }
        for (nCount = 0; nCount < m_nParameterSpace; ++nCount)
        {
            psNewOptionalParameterStringData[nCount] = m_psOptionalParameterStringData[nCount];
        }
        for (nCount = 0; nCount < m_nParameterSpace; ++nCount)
        {
            poidNewOptionalParameterObjectData[nCount] = m_poidOptionalParameterObjectData[nCount];
        }
        for (nCount = 0; nCount < m_nParameterSpace * 3; ++nCount)
        {
            pfNewOptionalParameterVectorData[nCount] = m_pfOptionalParameterVectorData[nCount];
        }
    }

    for (nCount = m_nParameterSpace; nCount < nNewParameterSpace; ++nCount)
    {
        pchNewParameters[nCount] = 0;
        psNewStructureParameterNames[nCount] = "";
        pbNewOptionalParameters[nCount] = FALSE;
        pnNewOptionalParameterIntegerData[nCount] = 0;
        pfNewOptionalParameterFloatData[nCount] = 0.0f;
        psNewOptionalParameterStringData[nCount] = "";
        poidNewOptionalParameterObjectData[nCount] = CSCRIPTCOMPILER_OBJECT_INVALID;
    }

    for (nCount = m_nParameterSpace * 3; nCount < nNewParameterSpace * 3; ++nCount)
    {
        pfNewOptionalParameterVectorData[nCount] = 0.0f;
    }

    m_nParameterSpace = nNewParameterSpace;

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

    m_pchParameters = pchNewParameters;
    m_psStructureParameterNames = psNewStructureParameterNames;
    m_pbOptionalParameters = pbNewOptionalParameters;
    m_pnOptionalParameterIntegerData = pnNewOptionalParameterIntegerData;
    m_pfOptionalParameterFloatData = pfNewOptionalParameterFloatData;
    m_psOptionalParameterStringData = psNewOptionalParameterStringData;
    m_poidOptionalParameterObjectData = poidNewOptionalParameterObjectData;
    m_pfOptionalParameterVectorData = pfNewOptionalParameterVectorData;

    return 0;
}

// PC 0x0069C2A0
template void CResHelper<CResNSS, RESTYPE_NSS>::SetResRef(const CResRef& cResRef, BOOL bRequest);

// PC 0x0069C400
CScriptSourceFile::CScriptSourceFile()
{
}

// PC 0x0069C450
int CScriptSourceFile::LoadScript(const CExoString& sFileName, char** ppScript, unsigned long* pnScriptLength)
{
    SetResRef(sFileName, FALSE);

    if (!m_pRes->Demand())
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_FILE_NOT_FOUND;
    }

    *ppScript = m_pRes->GetNSSDataPtr();
    *pnScriptLength = m_pRes->GetNSSSize();
    return 0;
}

// PC 0x0069C4B0
void CScriptSourceFile::UnloadScript()
{
    m_pRes->Release();
    SetResRef("", FALSE);
}

CScriptCompiler::CScriptCompiler(CExoRand* pRand)
{
    m_nCompileDebugLevel = 0;
    m_nCompileSymbolicOutput = 0;
    m_nGenerateDebuggerOutput = 1;

    m_sLanguageSource = "";
    m_sOutputAlias = "OVERRIDE";
    m_bOptimizeBinaryCodeLength = TRUE;
    m_nIdentifierListState = CSCRIPTCOMPILER_IDENT_STATE_START_OF_LINE;

    m_pSRStack = NULL;
    m_pcIdentifierList = NULL;
    m_pcVarStackList = NULL;
    m_pcStructList = NULL;
    m_pcStructFieldList = NULL;
    m_pcKeywordList = NULL;
    m_pSymbolQueryList = NULL;
    m_pSymbolLabelList = NULL;
    m_pcHashTable = NULL;
    m_ppsNodeFileNames = NULL;
    m_pFirstNodePool = NULL;
    m_pLastNodePool = NULL;
    m_nFreePoolNode = -1;
    m_pActiveNodePool = NULL;

    m_pnHashString = new int[256];
    for (int nCount = 0; nCount < 256; ++nCount)
    {
        m_pnHashString[nCount] = pRand->Rand();
    }

    m_pcHashTable = new CScriptCompilerIdentifierHashTableEntry[CSCRIPTCOMPILER_HASH_ENTRIES];

    m_nCompileFileLevel = 0;
    m_bCompileConditionalFile = FALSE;
    m_bSavedCompileConditionalFile = FALSE;
    m_bCompileConditionalOrMain = FALSE;
    m_bAutomaticCleanUpAfterCompiles = TRUE;

    m_nNumEngineDefinedStructures = 0;
    m_pbEngineDefinedStructureValid = NULL;
    m_psEngineDefinedStructureName = NULL;
    m_nIdentifierListEngineStructure = 0;

    m_pchOutputCode = NULL;
    m_pchDebuggerOutput = NULL;
    m_pchResolvedOutput = NULL;
    m_nResolvedOutputSize = 0;

    Initialize();
}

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
    }
}

void CScriptCompiler::Initialize()
{
    m_sLastErrorText = "";

    m_nLines = 1;
    m_nCharacterOnLine = 1;

    m_nSRStackStates = -1;
    m_nSRStackEntries = CSCRIPTCOMPILER_MAX_STACK_ENTRIES;
    if (m_pSRStack == NULL)
    {
        m_pSRStack = new CScriptCompilerStackEntry[m_nSRStackEntries];
    }
    PushSRStack(0, 0, 0, NULL);

    if (m_pcStructList == NULL)
    {
        m_pcStructList = new CScriptCompilerStructureEntry[CSCRIPTCOMPILER_MAX_STRUCTURES];
    }

    if (m_pcStructFieldList == NULL)
    {
        m_pcStructFieldList = new CScriptCompilerStructureFieldEntry[CSCRIPTCOMPILER_MAX_STRUCTURE_FIELDS];
    }

    if (m_ppsNodeFileNames == NULL)
    {
        m_ppsNodeFileNames = new CExoString*[CSCRIPTCOMPILER_MAX_DEBUG_FILES];
        for (int nCount = 0; nCount < CSCRIPTCOMPILER_MAX_DEBUG_FILES; ++nCount)
        {
            m_ppsNodeFileNames[nCount] = NULL;
        }
    }

    for (int nCount = 0; nCount < CSCRIPTCOMPILER_MAX_DEBUG_FILES; ++nCount)
    {
        if (m_ppsNodeFileNames[nCount] != NULL)
        {
            delete m_ppsNodeFileNames[nCount];
            m_ppsNodeFileNames[nCount] = NULL;
        }
    }

    for (int nCount = 0; nCount < CSCRIPTCOMPILER_SYMBOL_LABEL_CHAINS; ++nCount)
    {
        m_pnSymbolLabelChain[nCount] = -1;
    }

    m_nActiveNodeFileName = -1;
    m_nNodeFileNames = 0;

    m_nFreePoolNode = -1;
    m_pActiveNodePool = m_pFirstNodePool;
    if (m_pActiveNodePool != NULL)
    {
        m_pActiveNodePool->CleanBlockEntries();
        m_nFreePoolNode = CSCRIPTCOMPILER_POOL_NODES - 1;
    }

    if (m_pcKeywordList == NULL)
    {
        m_nKeywordCount = CSCRIPTCOMPILER_KEYWORD_COUNT;
        m_pcKeywordList = new CScriptCompilerKeyWordEntry[CSCRIPTCOMPILER_KEYWORD_COUNT];
        m_pcKeywordList[0].Add("if", HashString("if"), CSCRIPTCOMPILER_TOKEN_KEYWORD_IF);
        m_pcKeywordList[1].Add("do", HashString("do"), CSCRIPTCOMPILER_TOKEN_KEYWORD_DO);
        m_pcKeywordList[2].Add("else", HashString("else"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ELSE);
        m_pcKeywordList[3].Add("int", HashString("int"), CSCRIPTCOMPILER_TOKEN_KEYWORD_INT);
        m_pcKeywordList[4].Add("float", HashString("float"), CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT);
        m_pcKeywordList[5].Add("string", HashString("string"), CSCRIPTCOMPILER_TOKEN_KEYWORD_STRING);
        m_pcKeywordList[6].Add("object", HashString("object"), CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT);
        m_pcKeywordList[7].Add("return", HashString("return"), CSCRIPTCOMPILER_TOKEN_KEYWORD_RETURN);
        m_pcKeywordList[8].Add("while", HashString("while"), CSCRIPTCOMPILER_TOKEN_KEYWORD_WHILE);
        m_pcKeywordList[9].Add("for", HashString("for"), CSCRIPTCOMPILER_TOKEN_KEYWORD_FOR);
        m_pcKeywordList[10].Add("void", HashString("void"), CSCRIPTCOMPILER_TOKEN_KEYWORD_VOID);
        m_pcKeywordList[11].Add("case", HashString("case"), CSCRIPTCOMPILER_TOKEN_KEYWORD_CASE);
        m_pcKeywordList[12].Add("break", HashString("break"), CSCRIPTCOMPILER_TOKEN_KEYWORD_BREAK);
        m_pcKeywordList[13].Add("struct", HashString("struct"), CSCRIPTCOMPILER_TOKEN_KEYWORD_STRUCT);
        m_pcKeywordList[14].Add("action", HashString("action"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ACTION);
        m_pcKeywordList[15].Add("switch", HashString("switch"), CSCRIPTCOMPILER_TOKEN_KEYWORD_SWITCH);
        m_pcKeywordList[16].Add("default", HashString("default"), CSCRIPTCOMPILER_TOKEN_KEYWORD_DEFAULT);
        m_pcKeywordList[17].Add("#include", HashString("#include"), CSCRIPTCOMPILER_TOKEN_KEYWORD_INCLUDE);
        m_pcKeywordList[18].Add("continue", HashString("continue"), CSCRIPTCOMPILER_TOKEN_KEYWORD_CONTINUE);
        m_pcKeywordList[19].Add("vector", HashString("vector"), CSCRIPTCOMPILER_TOKEN_KEYWORD_VECTOR);
        m_pcKeywordList[20].Add("const", HashString("const"), CSCRIPTCOMPILER_TOKEN_KEYWORD_CONST);
        m_pcKeywordList[21].Add("#define", HashString("#define"), CSCRIPTCOMPILER_TOKEN_KEYWORD_DEFINE);
        m_pcKeywordList[22].Add("OBJECT_SELF", HashString("OBJECT_SELF"), CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT_SELF);
        m_pcKeywordList[23].Add("OBJECT_INVALID", HashString("OBJECT_INVALID"), CSCRIPTCOMPILER_TOKEN_KEYWORD_OBJECT_INVALID);
        m_pcKeywordList[24].Add("ENGINE_NUM_STRUCTURES", HashString("ENGINE_NUM_STRUCTURES"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_NUM_STRUCTURES_DEFINITION);
        m_pcKeywordList[25].Add("ENGINE_STRUCTURE_0", HashString("ENGINE_STRUCTURE_0"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[26].Add("ENGINE_STRUCTURE_1", HashString("ENGINE_STRUCTURE_1"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[27].Add("ENGINE_STRUCTURE_2", HashString("ENGINE_STRUCTURE_2"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[28].Add("ENGINE_STRUCTURE_3", HashString("ENGINE_STRUCTURE_3"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[29].Add("ENGINE_STRUCTURE_4", HashString("ENGINE_STRUCTURE_4"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[30].Add("ENGINE_STRUCTURE_5", HashString("ENGINE_STRUCTURE_5"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[31].Add("ENGINE_STRUCTURE_6", HashString("ENGINE_STRUCTURE_6"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[32].Add("ENGINE_STRUCTURE_7", HashString("ENGINE_STRUCTURE_7"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[33].Add("ENGINE_STRUCTURE_8", HashString("ENGINE_STRUCTURE_8"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);
        m_pcKeywordList[34].Add("ENGINE_STRUCTURE_9", HashString("ENGINE_STRUCTURE_9"), CSCRIPTCOMPILER_TOKEN_KEYWORD_ENGINE_STRUCTURE_DEFINITION);

        for (int nCount = 0; nCount < CSCRIPTCOMPILER_KEYWORD_COUNT; ++nCount)
        {
            HashManagerAdd(CSCRIPTCOMPILER_HASH_KEYWORD, nCount);
        }
    }

    m_nMaxStructures = 0;
    m_nMaxStructureFields = 0;
    m_nStructureDefinition = 0;

    m_bGlobalVariableDefinition = FALSE;
    m_nGlobalVariables = 0;
    m_nGlobalVariableSize = 0;

    m_bConstDefinition = FALSE;

    m_nVarStackRecursionLevel = 0;
    m_nSwitchLevel = 0;
    m_nSwitchIdentifier = 0;
    m_nSwitchStackDepth = 0;

    m_bSwitchLabelDefault = FALSE;
    m_nSwitchLabelNumber = 0;
    m_nSwitchLabelArraySize = CSCRIPTCOMPILER_SWITCH_LABEL_ARRAY_SIZE;
    m_pnSwitchLabelStatements = NULL;

    m_nLoopIdentifier = 0;
    m_nLoopDepth = 0;

    InitializePreDefinedStructures();

    m_bCompileIdentifierList = FALSE;
    m_bCompileIdentifierConstants = FALSE;

    if (m_pcVarStackList == NULL)
    {
        m_pcVarStackList = new CScriptCompilerVarStackEntry[CSCRIPTCOMPILER_MAX_VARIABLES];
    }
    m_nOccupiedVariables = -1;
    m_nVarStackVariableType = CSCRIPTCOMPILER_OPERATION_KEYWORD_DECLARATION;
    m_nStackCurrentDepth = 0;
    m_bAssignmentToVariable = FALSE;
    m_bInStructurePart = FALSE;
    m_nBinaryCodeLength = 0;

    ClearAllSymbolLists();

    m_bFunctionImp = FALSE;
    m_sFunctionImpName = "";
    m_nFunctionImpReturnType = 0;
    m_sFunctionImpReturnStructureName = "";
    m_nFunctionImpAbortStackPointer = 0;

    m_pGlobalVariableParseTree = NULL;

    m_nLineNumber = 0;
    m_nLineNumberFile = -1;
    m_nLineNumberDepth = 0;
    m_nLineNumberStart = 0;
    m_nLineNumberEnd = 0;
    m_nDebugFiles = 0;
    m_nDebugLines = 0;
    m_nResolvedDebugLines = 0;
    m_nDebugVars = 0;
    m_nResolvedDebugVars = 0;

    TokenInitialize();
}

unsigned long CScriptCompiler::HashString(const char* pString)
{
    if (m_pnHashString == NULL || pString == NULL)
    {
        return 0;
    }

    unsigned long nNameHash = 0;
    unsigned long nLength = strlen(pString);

    for (unsigned long nCount = 0; nCount < nLength; ++nCount)
    {
        nNameHash = (nNameHash ^ m_pnHashString[(int)pString[nCount]]) + 512 + nCount;
    }
    return nNameHash;
}

unsigned long CScriptCompiler::HashString(const CExoString& sString)
{
    if (m_pnHashString == NULL)
    {
        return 0;
    }

    unsigned long nNameHash = 0;
    unsigned long nLength = sString.GetLength();
    const char* pString = sString.CStr();

    for (unsigned long nCount = 0; nCount < nLength; ++nCount)
    {
        nNameHash = (nNameHash ^ m_pnHashString[(int)pString[nCount]]) + 512 + nCount;
    }
    return nNameHash;
}

int CScriptCompiler::GetHashEntryByName(const char* psIdentifierName)
{
    unsigned long nNameHash = HashString(psIdentifierName);
    int nLength = strlen(psIdentifierName);
    unsigned long nSlot = nNameHash % CSCRIPTCOMPILER_HASH_ENTRIES;
    unsigned long nLastSlot = (nNameHash + CSCRIPTCOMPILER_HASH_INDEX_MASK) & CSCRIPTCOMPILER_HASH_INDEX_MASK;

    do
    {
        if (m_pcHashTable[nSlot].m_nHash == nNameHash)
        {
            unsigned long nType = m_pcHashTable[nSlot].m_nIdentifierType;
            unsigned long nIndex = m_pcHashTable[nSlot].m_nIndex;
            CExoString* psName = NULL;

            if (nType == CSCRIPTCOMPILER_HASH_KEYWORD)
            {
                psName = &m_pcKeywordList[nIndex].m_sKeyword;
            }
            else if (nType == CSCRIPTCOMPILER_HASH_ENGINE_STRUCTURE)
            {
                psName = &m_psEngineDefinedStructureName[nIndex];
            }
            else if (nType == CSCRIPTCOMPILER_HASH_IDENTIFIER)
            {
                psName = &m_pcIdentifierList[nIndex].m_psIdentifier;
            }

            if (psName != NULL && strncmp(psName->CStr(), psIdentifierName, nLength) == 0)
            {
                return nSlot;
            }
        }

        if (nSlot == nLastSlot)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER;
        }

        if (m_pcHashTable[nSlot].m_nIdentifierType == 0)
        {
            return STRREF_CSCRIPTCOMPILER_ERROR_UNDEFINED_IDENTIFIER;
        }

        nSlot = (nSlot + 1) & CSCRIPTCOMPILER_HASH_INDEX_MASK;
    } while (TRUE);
}

unsigned long CScriptCompiler::HashManagerAdd(unsigned long nType, unsigned long nTypeIndex)
{
    unsigned long nNameHash = 0;

    if (nType == CSCRIPTCOMPILER_HASH_KEYWORD)
    {
        nNameHash = HashString(m_pcKeywordList[nTypeIndex].m_sKeyword.CStr());
    }
    else if (nType == CSCRIPTCOMPILER_HASH_ENGINE_STRUCTURE)
    {
        nNameHash = HashString(m_psEngineDefinedStructureName[nTypeIndex]);
    }
    else if (nType == CSCRIPTCOMPILER_HASH_IDENTIFIER)
    {
        nNameHash = HashString(m_pcIdentifierList[nTypeIndex].m_psIdentifier);
    }

    unsigned long nSlot = nNameHash % CSCRIPTCOMPILER_HASH_ENTRIES;
    unsigned long nLastSlot = (nNameHash + CSCRIPTCOMPILER_HASH_INDEX_MASK) & CSCRIPTCOMPILER_HASH_INDEX_MASK;

    while (nSlot != nLastSlot && m_pcHashTable[nSlot].m_nIdentifierType != 0)
    {
        nSlot = (nSlot + 1) & CSCRIPTCOMPILER_HASH_INDEX_MASK;
    }

    if (m_pcHashTable[nSlot].m_nIdentifierType == 0)
    {
        m_pcHashTable[nSlot].m_nHash = nNameHash;
        m_pcHashTable[nSlot].m_nIdentifierType = nType;
        m_pcHashTable[nSlot].m_nIndex = nTypeIndex;
    }

    return 0;
}

unsigned long CScriptCompiler::HashManagerDelete(unsigned long nType, unsigned long nTypeIndex)
{
    unsigned long nNameHash = 0;

    if (nType == CSCRIPTCOMPILER_HASH_KEYWORD)
    {
        nNameHash = HashString(m_pcKeywordList[nTypeIndex].m_sKeyword.CStr());
    }
    else if (nType == CSCRIPTCOMPILER_HASH_ENGINE_STRUCTURE)
    {
        nNameHash = HashString(m_psEngineDefinedStructureName[nTypeIndex]);
    }
    else if (nType == CSCRIPTCOMPILER_HASH_IDENTIFIER)
    {
        nNameHash = HashString(m_pcIdentifierList[nTypeIndex].m_psIdentifier);
    }

    unsigned long nSlot = nNameHash % CSCRIPTCOMPILER_HASH_ENTRIES;
    unsigned long nLastSlot = (nNameHash + CSCRIPTCOMPILER_HASH_INDEX_MASK) & CSCRIPTCOMPILER_HASH_INDEX_MASK;

    while ((m_pcHashTable[nSlot].m_nHash != nNameHash ||
            m_pcHashTable[nSlot].m_nIdentifierType != nType ||
            m_pcHashTable[nSlot].m_nIndex != nTypeIndex) &&
           nSlot != nLastSlot)
    {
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

void CScriptCompiler::InitializePreDefinedStructures()
{
    m_nMaxStructures = 1;

    m_pcStructList[0].m_nByteSize = 12;
    m_pcStructList[0].m_nFieldStart = 0;
    m_pcStructList[0].m_nFieldEnd = 2;
    m_pcStructList[0].m_psName = "vector";

    m_nMaxStructureFields = 3;

    m_pcStructFieldList[0].m_psVarName = "x";
    m_pcStructFieldList[0].m_nLocation = 0;
    m_pcStructFieldList[0].m_pchType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;

    m_pcStructFieldList[1].m_psVarName = "y";
    m_pcStructFieldList[1].m_nLocation = 4;
    m_pcStructFieldList[1].m_pchType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;

    m_pcStructFieldList[2].m_psVarName = "z";
    m_pcStructFieldList[2].m_nLocation = 8;
    m_pcStructFieldList[2].m_pchType = CSCRIPTCOMPILER_TOKEN_KEYWORD_FLOAT;
}

void CScriptCompiler::InitializeIncludeFile(int nCompileFileLevel)
{
    if (nCompileFileLevel >= 1)
    {
        m_pcIncludeFileStack[nCompileFileLevel - 1].m_nLine = m_nLines;
        m_pcIncludeFileStack[nCompileFileLevel - 1].m_nCharacterOnLine = m_nCharacterOnLine;
        m_pcIncludeFileStack[nCompileFileLevel - 1].m_nTokenStatus = m_nTokenStatus;
        m_pcIncludeFileStack[nCompileFileLevel - 1].m_nTokenCharacters = m_nTokenCharacters;

        m_nLines = 1;
        m_nCharacterOnLine = 1;
        TokenInitialize();
    }
}

void CScriptCompiler::ShutdownIncludeFile(int nCompileFileLevel)
{
    if (nCompileFileLevel >= 1)
    {
        m_nLines = m_pcIncludeFileStack[nCompileFileLevel - 1].m_nLine;
        m_nCharacterOnLine = m_pcIncludeFileStack[nCompileFileLevel - 1].m_nCharacterOnLine;
        m_nTokenStatus = m_pcIncludeFileStack[nCompileFileLevel - 1].m_nTokenStatus;
        m_nTokenCharacters = m_pcIncludeFileStack[nCompileFileLevel - 1].m_nTokenCharacters;
    }
}

void CScriptCompiler::DeleteParseTree(BOOL bStack, CScriptParseTreeNode* pNode)
{
    if (pNode != NULL)
    {
        DeleteParseTree(bStack, pNode->pLeft);
        DeleteParseTree(bStack, pNode->pRight);

        if (bStack == TRUE)
        {

            for (int nCount = 0; nCount <= m_nSRStackStates; ++nCount)
            {
                if (m_pSRStack[nCount].pCurrentTree != NULL)
                {
                    m_pSRStack[nCount].pCurrentTree = NULL;
                }
                if (m_pSRStack[nCount].pReturnTree != NULL)
                {
                    m_pSRStack[nCount].pReturnTree = NULL;
                }
            }
        }

        DeleteScriptParseTreeNode(pNode);
    }
}

void CScriptCompiler::SetCompileDebugLevel(int nValue)
{
    m_nCompileDebugLevel = nValue;
}

void CScriptCompiler::SetGenerateDebuggerOutput(int nValue)
{
    m_nGenerateDebuggerOutput = nValue;
}

void CScriptCompiler::SetCompileSymbolicOutput(int nValue)
{
    m_nCompileSymbolicOutput = nValue;
}

void CScriptCompiler::SetIdentifierSpecification(const CExoString& sLanguageSource)
{
    if (m_sLanguageSource != sLanguageSource)
    {
        m_sLanguageSource = sLanguageSource;

        if (m_pcIdentifierList != NULL)
        {
            unsigned long nHashType = CSCRIPTCOMPILER_HASH_IDENTIFIER;
            while (m_nOccupiedIdentifiers > 0)
            {
                --m_nOccupiedIdentifiers;
                HashManagerDelete(nHashType, m_nOccupiedIdentifiers);
            }

            if (m_pcIdentifierList != NULL)
            {
                delete[] m_pcIdentifierList;
            }
        }

        if (m_pbEngineDefinedStructureValid != NULL)
        {
            for (int nCount = CSCRIPTCOMPILER_MAX_ENGINE_STRUCTURES - 1; nCount >= 0; --nCount)
            {
                if (m_pbEngineDefinedStructureValid[nCount] == TRUE)
                {
                    HashManagerDelete(CSCRIPTCOMPILER_HASH_ENGINE_STRUCTURE, nCount);
                    m_pbEngineDefinedStructureValid[nCount] = FALSE;
                }
            }
        }

        if (m_pcIdentifierList == NULL)
        {
            m_pcIdentifierList = new CScriptCompilerIdListEntry[CSCRIPTCOMPILER_MAX_IDENTIFIERS];
            m_bCompileIdentifierList = TRUE;
            m_bCompileIdentifierConstants = TRUE;
            m_nOccupiedIdentifiers = 0;
            m_nMaxPredefinedIdentifierId = 0;

            ParseIdentifierFile();
            m_nLines = 1;
            m_nCharacterOnLine = 1;
            m_nSRStackStates = -1;
            m_bCompileIdentifierList = FALSE;
            m_bCompileIdentifierConstants = FALSE;
        }
    }
}

void CScriptCompiler::SetOutputAlias(const CExoString& sAlias)
{
    m_sOutputAlias = sAlias;
}

void CScriptCompiler::SetOptimizeBinaryCodeLength(BOOL bValue)
{
    m_bOptimizeBinaryCodeLength = bValue;
}

void CScriptCompiler::SetCompileConditionalFile(BOOL bValue)
{
    m_bCompileConditionalFile = bValue;
}

void CScriptCompiler::SetCompileConditionalOrMain(BOOL bValue)
{
    m_bCompileConditionalOrMain = bValue;
}

void CScriptCompiler::SetAutomaticCleanUpAfterCompiles(BOOL bValue)
{
    m_bAutomaticCleanUpAfterCompiles = bValue;
}

void CScriptCompiler::CleanUpAfterCompiles()
{
    CExoString sDirectory;
    sDirectory.Format("%s:", m_sOutputAlias.CStr());
    g_pExoResMan->UpdateResourceDirectory(sDirectory.CStr());

    if (m_pchDebuggerOutput != NULL)
    {
        delete[] m_pchDebuggerOutput;
        m_pchDebuggerOutput = NULL;
        m_nDebuggerOutputSize = 0;
    }

    if (m_pchResolvedOutput != NULL)
    {
        delete[] m_pchResolvedOutput;
        m_pchResolvedOutput = NULL;
        m_nResolvedOutputSize = 0;
    }

    ClearCompiledScriptCode();
}

void CScriptCompiler::ClearCompiledScriptCode()
{
    m_nOutputCodeSize = 0;
    if (m_pchOutputCode != NULL)
    {
        delete[] m_pchOutputCode;
        m_pchOutputCode = NULL;
    }
    m_nOutputCodeLength = 0;
}

int CScriptCompiler::CompileFile(const CExoString& sFileName)
{
    char* pScript;
    unsigned long nScriptLength;

    if (m_nCompileFileLevel == 0)
    {
        Initialize();
    }

    if (m_nCompileFileLevel >= CSCRIPTCOMPILER_INCLUDE_LEVELS)
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_INCLUDE_TOO_MANY_LEVELS;
    }

    if (m_nCompileFileLevel > 0)
    {
        for (int nCount = 0; nCount < m_nCompileFileLevel; ++nCount)
        {
            if (m_pcIncludeFileStack[nCount].m_sFileName == sFileName)
            {
                VM_DEBUG_PRINTF("Current Script: %s\n", sFileName.CStr());
                for (int nPrevious = m_nCompileFileLevel - 1; nPrevious >= 0; --nPrevious)
                {
                    VM_DEBUG_PRINTF("Previous Script [%d]: %s\n", nPrevious, m_pcIncludeFileStack[nPrevious].m_sFileName.CStr());
                }
                return STRREF_CSCRIPTCOMPILER_ERROR_INCLUDE_RECURSIVE;
            }
        }

        InitializeIncludeFile(m_nCompileFileLevel);
    }

    m_pcIncludeFileStack[m_nCompileFileLevel].m_sFileName = sFileName;
    VM_DEBUG_PRINTF("\n\nParsing File %s\n---------------------------\n", sFileName.CStr());

    int nReturnValue = m_pcIncludeFileStack[m_nCompileFileLevel].m_cSourceScript.LoadScript(sFileName, &pScript, &nScriptLength);
    if (nReturnValue < 0)
    {
        if (m_nCompileFileLevel > 0)
        {
            ShutdownIncludeFile(m_nCompileFileLevel);
        }
        return nReturnValue;
    }

    ++m_nCompileFileLevel;

    nReturnValue = ParseSource(pScript, nScriptLength);
    if (nReturnValue < 0)
    {
        m_pcIncludeFileStack[m_nCompileFileLevel].m_cSourceScript.UnloadScript();
        return nReturnValue;
    }

    m_pcIncludeFileStack[m_nCompileFileLevel - 1].m_cSourceScript.UnloadScript();
    --m_nCompileFileLevel;

    if (m_nCompileFileLevel > 0)
    {
        ShutdownIncludeFile(m_nCompileFileLevel);
        return 0;
    }

    if (m_nCompileDebugLevel >= 1)
    {
        VM_DEBUG_PRINTF("Script compiled successfully.\n");
    }

    InitializeFinalCode();

    nReturnValue = GenerateFinalCodeFromParseTree(sFileName);
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    FinalizeFinalCode();

    return WriteFinalCodeToFile(sFileName);
}

int CScriptCompiler::CompileScriptChunk(const CExoString& sScriptChunk)
{
    Initialize();

    if (m_nCompileFileLevel != 0)
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_INCLUDE_TOO_MANY_LEVELS;
    }

    m_pcIncludeFileStack[m_nCompileFileLevel].m_sFileName = "!Chunk";
    VM_DEBUG_PRINTF("\n\nParsing Script Chunk\n---------------------------\n");

    int nScriptLength = sScriptChunk.GetLength() + 13;
    char* pScript = new char[nScriptLength + 13];
    sprintf(pScript, "void main(){%s}", sScriptChunk.CStr());

    ++m_nCompileFileLevel;

    int nReturnValue = ParseSource(pScript, nScriptLength);
    delete[] pScript;
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    --m_nCompileFileLevel;

    InitializeFinalCode();

    nReturnValue = GenerateFinalCodeFromParseTree("!Chunk");
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    FinalizeFinalCode();

    return 0;
}

int CScriptCompiler::CompileScriptConditional(const CExoString& sScriptConditional)
{
    Initialize();

    if (m_nCompileFileLevel != 0)
    {
        return STRREF_CSCRIPTCOMPILER_ERROR_INCLUDE_TOO_MANY_LEVELS;
    }

    m_pcIncludeFileStack[m_nCompileFileLevel].m_sFileName = "!Conditional";
    VM_DEBUG_PRINTF("\n\nParsing Script Conditional\n---------------------------\n");

    int nScriptLength = sScriptConditional.GetLength() + 22;
    char* pScript = new char[nScriptLength + 22];
    sprintf(pScript, "int main(){ return(%s);}", sScriptConditional.CStr());

    ++m_nCompileFileLevel;

    int nReturnValue = ParseSource(pScript, nScriptLength);
    delete[] pScript;
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    --m_nCompileFileLevel;

    InitializeFinalCode();

    nReturnValue = GenerateFinalCodeFromParseTree("!Conditional");
    if (nReturnValue < 0)
    {
        return nReturnValue;
    }

    FinalizeFinalCode();

    return 0;
}

int CScriptCompiler::GetCompiledScriptCode(char** pnCode, int* nCodeSize)
{
    *nCodeSize = m_nOutputCodeSize;
    *pnCode = m_pchOutputCode;
    return 0;
}

int CScriptCompiler::OutputError(int nError, CExoString* psFileName, int nLineNumber, const CExoString& sErrorText)
{
    if (nError == STRREF_CSCRIPTCOMPILER_ERROR_REPORTED)
    {
        return nError;
    }

    CExoString sFullErrorString;

    if (psFileName->Left(1) == "!")
    {
        if (nLineNumber > 0)
        {
            sFullErrorString.Format("%s(%d): %s\n", psFileName->Right(psFileName->GetLength() - 1).CStr(), nLineNumber, sErrorText.CStr());
        }
        else
        {
            sFullErrorString.Format("%s: %s\n", psFileName->Right(psFileName->GetLength() - 1).CStr(), sErrorText.CStr());
        }
    }
    else
    {
        if (nLineNumber > 0)
        {
            sFullErrorString.Format("%s.nss(%d): %s\n", psFileName->CStr(), nLineNumber, sErrorText.CStr());
        }
        else
        {
            sFullErrorString.Format("%s.nss: %s\n", psFileName->CStr(), sErrorText.CStr());
        }
    }

    m_sLastErrorText = sFullErrorString;

    VM_DEBUG_PRINTF("%s", sFullErrorString.CStr());

    return nError;
}

void CScriptCompiler::Test_CompileAllScriptsInDirectory(CExoString& sSourceAlias, CExoString& sTargetAlias, CExoString& sLanguageSource)
{
    g_pExoResMan->AddResourceDirectory(sSourceAlias + ":");
    SetIdentifierSpecification(sLanguageSource);

    if (sSourceAlias != sTargetAlias)
    {
        g_pExoResMan->CleanDirectory(sTargetAlias + ":", TRUE, TRUE);
        g_pExoResMan->AddResourceDirectory(sTargetAlias + ":");
    }

    {
        CExoString sTargetFile;
        sTargetFile.Format("%s:nw_ut_scripttgt", sTargetAlias.CStr());
        CExoFile* pTargetFile = new CExoFile(sTargetFile, RESTYPE_NSS, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
        if (pTargetFile->FileOpened())
        {
            CExoString sText = "void main() { } // This is the target directory. ";
            pTargetFile->Write(sText.CStr(), 1, sText.GetLength());
        }
        delete pTargetFile;
    }

    SetAutomaticCleanUpAfterCompiles(FALSE);

    CVirtualMachineDebugLoader* pLoader = new CVirtualMachineDebugLoader;
    CExoString sSourceFile = "nw_ut_scriptsrc";
    if (pLoader->DemandDebugInfo(&sSourceFile) == TRUE && pLoader->m_pRes != NULL)
    {
        CExoStringList* pList = g_pExoResMan->GetResOfType(RESTYPE_NSS, pLoader->m_pRes);
        if (pList != NULL)
        {
            int nCount = pList->GetCount();
            for (int nFile = 0; nFile < nCount; ++nFile)
            {
                CExoString* pFileName = pList->GetString(nFile);
                SetOutputAlias(sTargetAlias);
                SetCompileConditionalFile(FALSE);
                SetCompileConditionalOrMain(TRUE);
                SetCompileDebugLevel(0);
                SetCompileSymbolicOutput(0);
                SetGenerateDebuggerOutput(1);

                CExoString sFileName = *pFileName;
                if (CompileFile(sFileName) < 0)
                {
                    CExoString sErrorFile;
                    sErrorFile.Format("%s:%s", sTargetAlias.CStr(), sFileName.CStr());
                    CExoFile* pErrorFile = new CExoFile(sErrorFile, RESTYPE_NCS, CExoFile::ACCESSMODE_WRITE, FALSE, FALSE);
                    if (pErrorFile->FileOpened())
                    {
                        pErrorFile->Write(m_sLastErrorText.CStr(), 1, m_sLastErrorText.GetLength());
                    }
                    delete pErrorFile;
                }
            }
            delete pList;
        }
    }

    CleanUpAfterCompiles();
    SetAutomaticCleanUpAfterCompiles(TRUE);
    pLoader->ReleaseDebugInfo();
    delete pLoader;

    if (sSourceAlias != sTargetAlias)
    {
        g_pExoResMan->RemoveResourceDirectory(sTargetAlias + ":");
    }
    g_pExoResMan->RemoveResourceDirectory(sSourceAlias + ":");
}

BOOL CScriptCompiler::Test_CompareDirectoryContents(CExoString& sBaseAlias, CExoString& sTargetAlias)
{
    CScriptSourceFile* pSourceFile = new CScriptSourceFile;
    CExoString sMessage;
    BOOL bSame = TRUE;
    char* pScript;
    unsigned long nScriptLength;

    g_pExoResMan->AddResourceDirectory(sBaseAlias + ":");
    g_pExoResMan->AddResourceDirectory(sTargetAlias + ":");

    if (pSourceFile->LoadScript("nw_ut_scripttgt", &pScript, &nScriptLength) == 0)
    {
        CRes* pRes = pSourceFile->m_pRes;
        if (pRes != NULL)
        {
            CExoStringList* pList = g_pExoResMan->GetResOfType(RESTYPE_NCS, pRes);
            if (!Test_CompareFileInclusion(sBaseAlias, sTargetAlias, pList, RESTYPE_NCS))
            {
                bSame = FALSE;
            }
            delete pList;

            pList = g_pExoResMan->GetResOfType(RESTYPE_NDB, pRes);
            if (!Test_CompareFileInclusion(sBaseAlias, sTargetAlias, pList, RESTYPE_NDB))
            {
                bSame = FALSE;
            }
            delete pList;
        }
        pSourceFile->UnloadScript();
    }
    else
    {
        sMessage.Format("Can't find target directory nw_ut_scripttgt\n");
        EXOWARNING(FALSE, sMessage.CStr());
        bSame = FALSE;
    }

    g_pExoResMan->RemoveResourceDirectory(sTargetAlias + ":");
    g_pExoResMan->RemoveResourceDirectory(sBaseAlias + ":");
    g_pExoResMan->AddResourceDirectory(sTargetAlias + ":");
    g_pExoResMan->AddResourceDirectory(sBaseAlias + ":");

    if (pSourceFile->LoadScript("nw_ut_scriptbas", &pScript, &nScriptLength) == 0)
    {
        CRes* pRes = pSourceFile->m_pRes;
        if (pRes != NULL)
        {
            CExoStringList* pList = g_pExoResMan->GetResOfType(RESTYPE_NCS, pRes);
            if (!Test_CompareFileInclusion(sTargetAlias, sBaseAlias, pList, RESTYPE_NCS))
            {
                bSame = FALSE;
            }
            delete pList;

            pList = g_pExoResMan->GetResOfType(RESTYPE_NDB, pRes);
            if (!Test_CompareFileInclusion(sTargetAlias, sBaseAlias, pList, RESTYPE_NDB))
            {
                bSame = FALSE;
            }
            delete pList;
        }
        pSourceFile->UnloadScript();
    }
    else
    {
        sMessage.Format("Can't find base directory nw_ut_scriptbas\n");
        EXOWARNING(FALSE, sMessage.CStr());
        bSame = FALSE;
    }

    g_pExoResMan->RemoveResourceDirectory(sBaseAlias + ":");
    g_pExoResMan->RemoveResourceDirectory(sTargetAlias + ":");

    return bSame;
}

BOOL CScriptCompiler::Test_CompareFileInclusion(CExoString& sFirstAlias, CExoString& sSecondAlias, CExoStringList* pList, unsigned short nResType)
{
    CExoString sMessage;
    BOOL bSame = TRUE;

    if (pList != NULL)
    {
        int nCount = pList->GetCount();
        for (int nFile = 0; nFile < nCount; ++nFile)
        {
            CExoString* pFileName = pList->GetString(nFile);
            CExoString sFirstFile;
            CExoString sSecondFile;
            sFirstFile.Format("%s:%s", sFirstAlias.CStr(), pFileName->CStr());
            sSecondFile.Format("%s:%s", sSecondAlias.CStr(), pFileName->CStr());

            CExoString sUnused;
            CExoFile* pFirstFile = new CExoFile(sFirstFile, nResType, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
            if (pFirstFile->FileOpened())
            {
                CExoFile* pSecondFile = new CExoFile(sSecondFile, nResType, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
                if (!pSecondFile->FileOpened())
                {
                    sMessage.Format("%s: file is missing\n", sSecondFile.CStr());
                    EXOWARNING(FALSE, sMessage.CStr());
                    bSame = FALSE;
                }
                else if (pFirstFile->GetSize() != pSecondFile->GetSize())
                {
                    sMessage.Format("%s: file is of size %d; %s file is of size %d\n", sFirstFile.CStr(), pFirstFile->GetSize(), sSecondFile.CStr(), pSecondFile->GetSize());
                    EXOWARNING(FALSE, sMessage.CStr());
                    bSame = FALSE;
                }
                else
                {
                    int nSize = pFirstFile->GetSize();
                    char* pFirstData = new char[nSize + 1];
                    char* pSecondData = new char[nSize + 1];
                    int nFirstRead = pFirstFile->Read(pFirstData, 1, nSize);
                    int nSecondRead = pSecondFile->Read(pSecondData, 1, nSize);
                    if (nFirstRead != nSize || nSecondRead != nSize || memcmp(pFirstData, pSecondData, nSize) != 0)
                    {
                        sMessage.Format("%s: binary contents differ from %s\n", sFirstFile.CStr(), sSecondFile.CStr());
                        EXOWARNING(FALSE, sMessage.CStr());
                        bSame = FALSE;
                    }
                    delete[] pFirstData;
                    delete[] pSecondData;
                }
                delete pSecondFile;
            }
            delete pFirstFile;
        }
    }

    return bSame;
}
