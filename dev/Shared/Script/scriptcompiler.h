#ifndef SCRIPTCOMPILER_H
#define SCRIPTCOMPILER_H

#include "../BaseClasses/ECString.h"
#include "../BaseClasses/ECDynArray.h"
#include "../WorldDatabase/ResourceProxy.h"

typedef int BOOL;

#ifndef TRUE
#define TRUE 1
#endif

#define CSCRIPTCOMPILER_MAX_TOKEN_LENGTH 1024
#define CSCRIPTCOMPILER_MAX_DEBUG_FILES 256
#define CSCRIPTCOMPILER_MAX_DEBUG_FILE_NAMES 128
#define CSCRIPTCOMPILER_HASH_ENTRIES 0x4000
#define CSCRIPTCOMPILER_HASH_INDEX_MASK 0x3fff
#define CSCRIPTCOMPILER_KEYWORD_COUNT 47
#define CSCRIPTCOMPILER_POOL_NODES 4096
#define CSCRIPTCOMPILER_INCLUDE_LEVELS 16
#define CSCRIPTCOMPILER_MAX_STACK_TYPES 32768
#define CSCRIPTCOMPILER_SYMBOL_LABEL_CHAINS 512
#define CSCRIPTCOMPILERIDLISTENTRY_MAX_PARAMETERS 32

#define CSCRIPTCOMPILER_HASH_IDENTIFIER 1
#define CSCRIPTCOMPILER_HASH_KEYWORD 2
#define CSCRIPTCOMPILER_HASH_ENGINE_STRUCTURE 3

class CScriptCompilerKeyWordEntry
{
public:
    ECBase::ECString m_sKeyword;
    unsigned int m_nHash;
    int m_nLength;
    int m_nToken;
};

class CScriptCompilerIdentifierHashTableEntry
{
public:
    unsigned int m_nHash;
    unsigned int m_nIdentifierType;
    unsigned int m_nIndex;
};

class CScriptCompilerIdListEntry
{
public:
    ~CScriptCompilerIdListEntry();

    ECBase::ECString m_psIdentifier;
    unsigned int m_nIdentifierLength;
    unsigned int m_nNameHash;
    int m_nIdentifierType;
    int m_nReturnType;
    BOOL m_bImplementationInPlace;
    ECBase::ECString m_psStructureReturnName;

    ECBase::ECString m_psStringData;
    int m_nIntegerData;
    float m_fFloatData;
    float m_fVectorData[3];

    int m_nIdIdentifier;
    int m_nParameters;
    int m_nNonOptionalParameters;
    int m_nParameterSpace;
    char* m_pchParameters;
    ECBase::ECString* m_psStructureParameterNames;
    BOOL* m_pbOptionalParameters;
    int* m_pnOptionalParameterIntegerData;
    float* m_pfOptionalParameterFloatData;
    ECBase::ECString* m_psOptionalParameterStringData;
    unsigned long* m_poidOptionalParameterObjectData;
    float* m_pfOptionalParameterVectorData;

    int m_nBinarySourceStart;
    int m_nBinarySourceFinish;
    int m_nBinaryDestinationStart;
    int m_nBinaryDestinationFinish;
};

class CScriptCompilerVarStackEntry
{
public:
    ECBase::ECString m_psVarName;
    int m_nVarType;
    int m_nVarLevel;
    int m_nVarRunTimeLocation;
    ECBase::ECString m_sVarStructureName;
};

class CScriptCompilerStructureEntry
{
public:
    ECBase::ECString m_psName;
    int m_nFieldStart;
    int m_nFieldEnd;
    int m_nByteSize;
};

class CScriptCompilerStructureFieldEntry
{
public:
    char m_pchType;
    ECBase::ECString m_psStructureName;
    ECBase::ECString m_psVarName;
    int m_nLocation;
};

class CScriptCompilerStackEntry
{
public:
    int nState;
    int nRule;
    int nTerm;
    class CScriptParseTreeNode* pCurrentTree;
    class CScriptParseTreeNode* pReturnTree;
};

class CScriptCompilerIncludeFileStackEntry
{
public:
    ~CScriptCompilerIncludeFileStackEntry();

    ECBase::ECString m_sScriptName;
    ResourceProxy* m_pScriptResource;
    int m_nLine;
    int m_nCharacterOnLine;
    int m_nTokenStatus;
    int m_nTokenCharacters;
};

class CScriptParseTreeNode
{
public:
    ~CScriptParseTreeNode();

    int nOperation;
    ECBase::ECString* m_psStringData;
    int nIntegerData;
    int nIntegerData2;
    int nIntegerData3;
    int nIntegerData4;
    float fFloatData;
    float fVectorData[3];
    int m_nFile;
    int nLine;
    int nChar;
    CScriptParseTreeNode* pLeft;
    CScriptParseTreeNode* pRight;
    int nType;
    ECBase::ECString m_sTypeName;
    int m_nStackPointer;
};

class CScriptParseTreeNodeBlock
{
public:
    CScriptParseTreeNode m_pcNodes[CSCRIPTCOMPILER_POOL_NODES];
    CScriptParseTreeNodeBlock* m_pNext;
};

class CScriptCompilerSymbolTableEntry;

class CScriptCompiler
{
public:
    ~CScriptCompiler();

    unsigned int HashString(const wchar_t* pString);
    unsigned int HashString(const ECBase::ECString& sString);
    unsigned int HashManagerDelete(unsigned int nType, unsigned int nTypeIndex);
    void ShutDown();

    int m_nKeywordCount;
    CScriptCompilerKeyWordEntry* m_pcKeywordList;
    int m_nFreePoolNode;
    CScriptParseTreeNodeBlock* m_pActiveNodePool;
    CScriptParseTreeNodeBlock* m_pFirstNodePool;
    CScriptParseTreeNodeBlock* m_pLastNodePool;
    ECBase::ECString** m_ppsNodeFileNames;
    int m_nNodeFileNames;
    int m_nActiveNodeFileName;
    int m_nLineNumber;
    int m_nLineNumberFile;
    int m_nLineNumberDepth;
    int m_nLineNumberStart;
    int m_nLineNumberEnd;
    int m_nDebugFiles;
    ECBase::ECString m_psDebugFileNames[CSCRIPTCOMPILER_MAX_DEBUG_FILE_NAMES];
    int m_nDebugLines;
    int m_nResolvedDebugLines;
    ECBase::ECDynArray<int> m_aDebugLineFile;
    ECBase::ECDynArray<int> m_aDebugLineNumber;
    ECBase::ECDynArray<int> m_aDebugLineStart;
    ECBase::ECDynArray<int> m_aDebugLineEnd;
    ECBase::ECDynArray<int> m_aDebugLineResolved;
    ECBase::ECDynArray<int> m_aDebugLineOrder;
    int m_nDebugVars;
    int m_nResolvedDebugVars;
    ECBase::ECDynArray<int> m_aDebugVarType;
    ECBase::ECDynArray<ECBase::ECString> m_aDebugVarName;
    ECBase::ECDynArray<ECBase::ECString> m_aDebugVarStructure;
    ECBase::ECDynArray<int> m_aDebugVarLocation;
    ECBase::ECDynArray<int> m_aDebugVarStart;
    ECBase::ECDynArray<int> m_aDebugVarEnd;
    ECBase::ECDynArray<int> m_aDebugVarResolved;
    ECBase::ECDynArray<int> m_aDebugVarOrder;
    ECBase::ECDynArray<ECBase::ECString> m_aDebugVarTypeName;
    int m_nCompileDebugLevel;
    BOOL m_bCompileConditionalFile;
    BOOL m_bSavedCompileConditionalFile;
    BOOL m_bCompileConditionalOrMain;
    BOOL m_bCompileIncludeFiles;
    BOOL m_bCompileHeaderFiles;
    BOOL m_bWriteDebugFile;
    BOOL m_bWriteCompiledFile;
    ECBase::ECString m_sLanguageSource;
    ECBase::ECString m_sOutputAlias;
    ECBase::ECString m_sOutputPath;
    ECBase::ECString m_sIncludePath;
    ECBase::ECString m_sScriptName;
    int m_nLines;
    int m_nCharacterOnLine;
    int* m_pnHashString;
    CScriptCompilerIdentifierHashTableEntry* m_pcHashTable;
    int m_nTokenStatus;
    int m_nTokenCharacters;
    char m_pchToken[CSCRIPTCOMPILER_MAX_TOKEN_LENGTH];
    CScriptCompilerStackEntry* m_pSRStack;
    int m_nSRStackEntries;
    int m_nSRStackStates;
    BOOL m_bCompileIdentifierList;
    BOOL m_bCompileIdentifierConstants;
    int m_nIdentifierListState;
    int m_nIdentifierListVector;
    int m_nIdentifierListEngineStructure;
    int m_nIdentifierListReturnType;
    int m_nIdentifierListArray;
    CScriptCompilerIdListEntry* m_pcIdentifierList;
    int m_nOccupiedIdentifiers;
    int m_nMaxPredefinedIdentifierId;
    int m_nPredefinedIdentifierOrder;
    int m_nCompileFileLevel;
    CScriptCompilerIncludeFileStackEntry* m_pcIncludeFileStack[CSCRIPTCOMPILER_INCLUDE_LEVELS];
    int m_nVarStackRecursionLevel;
    CScriptCompilerVarStackEntry* m_pcVarStackList;
    int m_nOccupiedVariables;
    int m_nVarStackVariableType;
    ECBase::ECString m_sVarStackVariableTypeName;
    CScriptCompilerStructureEntry* m_pcStructList;
    CScriptCompilerStructureFieldEntry* m_pcStructFieldList;
    int m_nMaxStructures;
    int m_nMaxStructureFields;
    int m_nStructureDefinition;
    int m_nStructureDefinitionFieldStart;
    BOOL m_bGlobalVariableDefinition;
    int m_nGlobalVariables;
    int m_nGlobalVariableSize;
    CScriptParseTreeNode* m_pGlobalVariableParseTree;
    BOOL m_bConstDefinition;
    int m_nLoopIdentifier;
    int m_nLoopDepth;
    int m_nSwitchLevel;
    int m_nSwitchIdentifier;
    int m_nSwitchStackDepth;
    ECBase::ECString m_sUndefinedIdentifier;
    BOOL m_bSwitchLabelDefault;
    int m_nSwitchLabelNumber;
    int m_nSwitchLabelArraySize;
    int* m_pnSwitchLabelStatements;
    int m_nNumEngineDefinedStructures;
    BOOL* m_pbEngineDefinedStructureValid;
    ECBase::ECString* m_psEngineDefinedStructureName;
    BOOL m_bAssignmentToVariable;
    BOOL m_bInStructurePart;
    BOOL m_bFunctionImp;
    BOOL m_bFunctionImpInline;
    ECBase::ECString m_sFunctionImpName;
    int m_nFunctionImpReturnType;
    ECBase::ECString m_sFunctionImpReturnStructureName;
    int m_nFunctionImpAbortStackPointer;
    int m_nStackCurrentDepth;
    char m_pchStackTypes[CSCRIPTCOMPILER_MAX_STACK_TYPES];
    int m_nRunTimeIntegers;
    int m_nRunTimeFloats;
    int m_nRunTimeStrings;
    int m_nRunTimeObjects;
    int m_nRunTimeActions;
    int m_nRunTimeResources;
    int m_nRunTimeArrays;
    int m_nSymbolQueryListSize;
    int m_nSymbolQueryList;
    CScriptCompilerSymbolTableEntry* m_pSymbolQueryList;
    int m_nSymbolLabelListSize;
    int m_nSymbolLabelList;
    CScriptCompilerSymbolTableEntry* m_pSymbolLabelList;
    int m_pnSymbolLabelChain[CSCRIPTCOMPILER_SYMBOL_LABEL_CHAINS];
    int m_nGenerateDebuggerOutput;
    BOOL m_bAutomaticCleanUpAfterCompiles;
    BOOL m_bOptimizeBinaryCodeLength;
    int m_nTotalCompileNodes;
    BOOL m_bCompilingConditional;
    char* m_pchOutputCode;
    int m_nOutputCodeSize;
    int m_nOutputCodeLength;
    char* m_pchResolvedOutput;
    int m_nResolvedOutputSize;
    char* m_pchDebuggerOutput;
    int m_nDebuggerOutputSize;
    int m_nDebuggerOutputLength;
    char m_pchActionParameters[CSCRIPTCOMPILERIDLISTENTRY_MAX_PARAMETERS];
    ECBase::ECString m_pchActionParameterStructureNames[CSCRIPTCOMPILERIDLISTENTRY_MAX_PARAMETERS];
    int m_nFinalBinarySize;
    ECBase::ECString m_sLastErrorText;
    ECBase::ECDynArray<ECBase::ECString> m_aIncludeDirectories;
};

#endif
