#ifndef SCRIPTVM_H
#define SCRIPTVM_H

#include "../BaseClasses/ECString.h"
#include "../BaseClasses/ECDynArray.h"
#include "../BaseClasses/ECIndexedString.h"
#include "../WorldDatabase/ResourceProxy.h"

typedef int BOOL;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

namespace Math
{
class Vector3f;
}
class CVirtualMachine;
class CVirtualMachineCache;
class CVirtualMachineArray;
class CVirtualMachineDebuggingContext;
class CVirtualMachineDebuggerInstance;
class CVirtualMachineScript;

#define VM_ERROR_SCRIPT_SOURCE_NOT_FOUND -603
#define VM_ERROR_TOO_MANY_INSTRUCTIONS -632
#define VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION -633
#define VM_ERROR_FILE_NOT_OPENED -634
#define VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY -635
#define VM_ERROR_INVALID_AUX_CODE -636
#define VM_ERROR_NULL_VIRTUAL_MACHINE_NODE -637
#define VM_ERROR_STACK_OVERFLOW -638
#define VM_ERROR_STACK_UNDERFLOW -639
#define VM_ERROR_INVALID_OP_CODE -640
#define VM_ERROR_INVALID_EXTRA_DATA_ON_OP_CODE -641
#define VM_ERROR_INVALID_COMMAND -642
#define VM_ERROR_FAKE_SHORTCUT_LOGICAL_OPERATION -643
#define VM_ERROR_DIVIDE_BY_ZERO -644
#define VM_ERROR_FAKE_ABORT_SCRIPT -645
#define VM_ERROR_IP_OUT_OF_CODE_SEGMENT -646
#define VM_ERROR_COMMAND_IMPLEMENTER_NOT_SET -647
#define VM_ERROR_UNKNOWN_TYPE_ON_RUN_TIME_STACK -648
#define VM_ERROR_ARRAY_ACCESS_OUT_OF_BOUNDS -649

#define VM_MAX_RECURSION_LEVEL 10
#define VM_MAX_INSTRUCTION_PTR_LEVEL 128
#define VM_STACK_ALLOCATION_INCREMENT 256
#define VM_STACK_COPY_INCREMENT 16
#define VM_STACK_MAX_COPY_ENTRIES 65536
#define VM_NCS_CODE_START 13
#define VM_MAX_ARRAY_INDEX 1024
#define VM_MAX_INSTRUCTIONS 0x20000
#define VM_OBJECT_INVALID 0xFFFFFFFF

enum VirtualMachineStackType
{
    VM_STACK_INTEGER = 3,
    VM_STACK_FLOAT = 4,
    VM_STACK_STRING = 5,
    VM_STACK_OBJECT = 6,
    VM_STACK_ENGINE_STRUCTURE_FIRST = 16,
    VM_STACK_ENGINE_STRUCTURE_LAST = 25,
    VM_STACK_INTEGER_ARRAY = 64,
    VM_STACK_FLOAT_ARRAY = 65,
    VM_STACK_STRING_ARRAY = 66,
    VM_STACK_OBJECT_ARRAY = 67,
    VM_STACK_RESOURCE_ARRAY = 68,
    VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST = 80,
    VM_STACK_ENGINE_STRUCTURE_ARRAY_LAST = 89,
    VM_STACK_RESOURCE = 96
};

enum VirtualMachineOpCode
{
    VM_CPDOWNSP = 1,
    VM_RSADD = 2,
    VM_CPTOPSP = 3,
    VM_CONST = 4,
    VM_ACTION = 5,
    VM_LOGAND = 6,
    VM_LOGOR = 7,
    VM_INCOR = 8,
    VM_EXCOR = 9,
    VM_BOOLAND = 10,
    VM_EQUAL = 11,
    VM_NEQUAL = 12,
    VM_GEQ = 13,
    VM_GT = 14,
    VM_LT = 15,
    VM_LEQ = 16,
    VM_SHLEFT = 17,
    VM_SHRIGHT = 18,
    VM_USHRIGHT = 19,
    VM_ADD = 20,
    VM_SUB = 21,
    VM_MUL = 22,
    VM_DIV = 23,
    VM_MOD = 24,
    VM_NEG = 25,
    VM_COMP = 26,
    VM_MOVSP = 27,
    VM_STORE_STATEALL = 28,
    VM_JMP = 29,
    VM_JSR = 30,
    VM_JZ = 31,
    VM_RETN = 32,
    VM_DESTRUCT = 33,
    VM_NOT = 34,
    VM_DECISP = 35,
    VM_INCISP = 36,
    VM_JNZ = 37,
    VM_CPDOWNBP = 38,
    VM_CPTOPBP = 39,
    VM_DECIBP = 40,
    VM_INCIBP = 41,
    VM_SAVEBP = 42,
    VM_RESTOREBP = 43,
    VM_STORE_STATE = 44,
    VM_NOP = 45,
    VM_STORE_STATE_DELAYED = 46,
    VM_STORE_STATE_TIMED = 47,
    VM_CPDOWNSP_ARRAY = 48,
    VM_CPDOWNBP_ARRAY = 49,
    VM_CPTOPSP_ARRAY = 50,
    VM_CPTOPBP_ARRAY = 51,
    VM_STORE_STATEALL_ARRAY = 52,
    VM_HALT = 53,
    VM_STORE_STATE_TIMEOUT = 54
};

enum VirtualMachineAuxCode
{
    VM_OPERAND_INTEGER_INTEGER = 32,
    VM_OPERAND_FLOAT_FLOAT = 33,
    VM_OPERAND_OBJECT_OBJECT = 34,
    VM_OPERAND_STRING_STRING = 35,
    VM_OPERAND_STRUCTURE_STRUCTURE = 36,
    VM_OPERAND_INTEGER_FLOAT = 37,
    VM_OPERAND_FLOAT_INTEGER = 38,
    VM_OPERAND_ENGINE_STRUCTURE_FIRST = 48,
    VM_OPERAND_ENGINE_STRUCTURE_LAST = 57,
    VM_OPERAND_VECTOR_VECTOR = 58,
    VM_OPERAND_VECTOR_FLOAT = 59,
    VM_OPERAND_FLOAT_VECTOR = 60
};

#define VM_IS_ARRAY_TYPE(nType)                                                                  \
    (((nType) >= VM_STACK_INTEGER_ARRAY && (nType) <= VM_STACK_ENGINE_STRUCTURE_ARRAY_LAST) || \
     (nType) == VM_STACK_RESOURCE_ARRAY)

class CVirtualMachineCmdImplementer
{
public:
    virtual ~CVirtualMachineCmdImplementer() {}
    virtual void InitializeCommands() = 0;
    virtual int ExecuteCommand(int nCommand, int nArgs) = 0;
    virtual void RunScriptCallback(ECBase::ECString* psScript) = 0;
    virtual void ReportError(ECBase::ECString& sError, int nError) = 0;
    virtual void* CreateGameDefinedStructure(int nType) = 0;
    virtual void DestroyGameDefinedStructure(int nType, void* pStructure) = 0;
    virtual int GetEqualGameDefinedStructure(int nType, void* pFirst, void* pSecond) = 0;
    virtual void* CopyGameDefinedStructure(int nType, void* pStructure) = 0;
    virtual BOOL SaveGameDefinedStructure(int nType, void* pStructure, void* pRes, void* pStruct) = 0;
    virtual BOOL LoadGameDefinedStructure(int nType, void** ppStructure, void* pRes, void* pStruct) = 0;
    virtual BOOL StoreDelayedCommand(CVirtualMachineScript* pScript, float fDelay)
    {
        return FALSE;
    }
    virtual BOOL StoreTimedCommand(CVirtualMachineScript* pScript, int nTime)
    {
        return FALSE;
    }
    virtual int GetCommandTimeSlice()
    {
        return 500;
    }
    virtual int GetCommandTimeLimit()
    {
        return 30000;
    }
    virtual void SetCommandTimeout(int nMilliseconds)
    {
    }
    virtual BOOL IsCommandTimeSliceUsed()
    {
        return FALSE;
    }
    virtual ECBase::ECString GetGameDefinedStructureName(int nType) = 0;
    virtual ECBase::ECString GetDebuggerLabelName(int nLabel) = 0;
    virtual void GetEngineStructureWatchView(int nType, void* pStructure, int* pnEntries, ECBase::ECString** ppNames,
                                             ECBase::ECString** ppValues) = 0;
    virtual void GetObjectWatchView(unsigned long oidObject, int* pnEntries, ECBase::ECString** ppNames,
                                    ECBase::ECString** ppValues) = 0;
    virtual int DebugGUIStart() = 0;
    virtual void DebugGUIStop() = 0;
    virtual void DebugGUISendMessageTo(char* pMessage, int nSize) = 0;
    virtual int DebugGUIGetMessageFrom(char** ppMessage, int* pnSize) = 0;
    virtual void DebugGUIUpdate() = 0;

    BOOL m_bValidObject;
    unsigned long m_oidObject;
};

class CVirtualMachineCache
{
public:
    CVirtualMachineCache(const ECBase::ECString& sFileExtension);
    ~CVirtualMachineCache();

    void PrecacheFile(const ECBase::ECString& sFileName);
    void ClearAllFiles();

    ECBase::ECDynArray<ResourceProxy> m_aFiles;
    ECBase::ECString m_sFileExtension;
};

class CVirtualMachineResource : public ECBase::ECString
{
public:
    CVirtualMachineResource(const ECBase::ECString& sName);
};

template <class T>
class CVirtualMachineArrayReference
{
public:
    explicit CVirtualMachineArrayReference(T* pArray)
        : m_pArray(pArray)
    {
        try
        {
            m_pnReferences = new int(1);
        }
        catch (...)
        {
            delete pArray;
            throw;
        }
    }

    CVirtualMachineArrayReference(const CVirtualMachineArrayReference<T>& cReference)
        : m_pArray(cReference.m_pArray), m_pnReferences(cReference.m_pnReferences)
    {
        ++*m_pnReferences;
    }

    ~CVirtualMachineArrayReference()
    {
        --*m_pnReferences;
        if (*m_pnReferences == 0)
        {
            delete m_pArray;
            delete m_pnReferences;
        }
    }

    T* m_pArray;
    int* m_pnReferences;
};

typedef ECBase::ECDynArray<int> CVirtualMachineIntegerArray;
typedef ECBase::ECDynArray<float> CVirtualMachineFloatArray;
typedef ECBase::ECDynArray<ECBase::ECString*> CVirtualMachineStringArray;
typedef ECBase::ECDynArray<CVirtualMachineResource*> CVirtualMachineResourceArray;
typedef ECBase::ECDynArray<unsigned long> CVirtualMachineObjectArray;
typedef ECBase::ECDynArray<void*> CVirtualMachineEngineStructureArray;

class CVirtualMachineArray
{
public:
    CVirtualMachineArray(const CVirtualMachineArray* pSource);
    CVirtualMachineArray(const CVirtualMachineIntegerArray& aIntegers);
    CVirtualMachineArray(const CVirtualMachineObjectArray& aObjects);
    CVirtualMachineArray(const CVirtualMachineStringArray& aStrings);
    CVirtualMachineArray(int nEngineStructureType, const CVirtualMachineEngineStructureArray& aEngineStructures);
    CVirtualMachineArray(int nType);
    ~CVirtualMachineArray();

    CVirtualMachineIntegerArray* GetIntegerArray();
    CVirtualMachineFloatArray* GetFloatArray();
    CVirtualMachineStringArray* GetStringArray();
    CVirtualMachineResourceArray* GetResourceArray();
    CVirtualMachineObjectArray* GetObjectArray();
    CVirtualMachineEngineStructureArray* GetEngineStructureArray();
    int GetSize();

    int m_nType;
    union
    {
        CVirtualMachineArrayReference<CVirtualMachineIntegerArray>* m_pIntegers;
        CVirtualMachineArrayReference<CVirtualMachineFloatArray>* m_pFloats;
        CVirtualMachineArrayReference<CVirtualMachineStringArray>* m_pStrings;
        CVirtualMachineArrayReference<CVirtualMachineResourceArray>* m_pResources;
        CVirtualMachineArrayReference<CVirtualMachineObjectArray>* m_pObjects;
        CVirtualMachineArrayReference<CVirtualMachineEngineStructureArray>* m_pEngineStructures;
    };
};

class CVirtualMachineDebuggingContext
{
public:
    CVirtualMachineDebuggingContext()
    {
        m_bStepInto = FALSE;
        m_bStepOver = FALSE;
        m_bRunToLineNumber = FALSE;
        m_nLineNumberToRunTo = -1;
        m_pDebuggerInstance = NULL;
    }

    BOOL m_bStepInto;
    BOOL m_bStepOver;
    BOOL m_bRunToLineNumber;
    int m_nLineNumberToRunTo;
    CVirtualMachineDebuggerInstance* m_pDebuggerInstance;
};

class CVirtualMachineScriptSource : public ResourceProxy
{
public:
    CVirtualMachineScriptSource();
    ~CVirtualMachineScriptSource();

    int LoadScriptSource(const ECBase::ECString& sFileName, const unsigned char** ppScriptSource,
                         unsigned int* pnScriptSourceSize, CVirtualMachine* pVMachine);
    void UnloadScriptSource();
};

#define VM_DEBUG_MESSAGE_BUFFER_SIZE 4096
#define VM_DEBUG_MAX_WATCH_SUBENTRIES 32

class CVirtualMachineDebuggerInstance
{
public:
    CVirtualMachineDebuggerInstance();
    ~CVirtualMachineDebuggerInstance();

    BOOL SpawnDebugger();
    BOOL DebuggerMainLoop();
    void ShutDownDebugger();
    int GenerateLineNumberFromInstructionPointer(int nInstructionPointer, BOOL bExactCheck);
    CVirtualMachine* GetVMachine()
    {
        return m_pVMachine;
    }

    BOOL ReadIntegerFromInput(int* pnSize, int* pnInteger);
    BOOL ReadStringFromInput(int* pnSize, ECBase::ECString* psString);
    BOOL ParseAndExecuteMessage(int* pnSize);
    const char* LoadScriptLine(const unsigned char* pResourceData, unsigned int nResourceSize, unsigned int nOffsetStart,
                               unsigned int* pnOffsetEnd, BOOL bIncludeReturns);
    int GenerateFunctionIDFromInstructionPointer(int nInstructionPointer);
    int GenerateTypeSize(ECBase::ECString* pNDBString);
    ECBase::ECString GenerateTypeName(ECBase::ECString* pNDBString);
    ECBase::ECString GenerateTypeValueFromStackLocation(int nStackLocation, ECBase::ECString* pTypeString);
    int GenerateStackSizeAtInstructionPointer(int nFunctionID, int nInstructionPointer);
    ECBase::ECString GenerateCallStackParameterView(int nStackLocation, ECBase::ECString* psVariableName,
                                                    ECBase::ECString* psTypeName);
    ECBase::ECString GenerateCallStackView(int nFunctionID, int nInstructionPointer, int nStackPointer);
    void SendCallStackWindowUpdateCommands();
    void SendWatchWindowEntry(ECBase::ECString* psLineNumber, ECBase::ECString* psVariableName,
                              ECBase::ECString* psVariableValue, ECBase::ECString* psTypeName, int nStackLocation);
    void SendWatchWindowUpdateCommands(int nActiveCallStackEntry);
    void SendLabelsAndKeywords();
    void SendCodeWindowUpdateCommands(ECBase::ECString sDebugFileName, int nCodeLine);
    int GenerateDebugVariableLocationForParameter(int nFunctionID, int nParameter);
    int GetNextDebugVariable(int nFunctionID, int nInstructionPointer, int nStackLocationToExceed);
    void ToggleWatchWindowExpansion(ECBase::ECString sLineNumber);
    BOOL DebuggerSingleStep(BOOL bStepOver);
    int FindEmptyWatchViewEntry();
    int FindWatchViewEntry(ECBase::ECString* psVariableName, ECBase::ECString* psTypeName, int nStackLocation);
    BOOL DebuggerDisplayCurrentLocation(int nActiveCallStackEntry, BOOL bInternalDebug);

    CVirtualMachine* m_pVMachine;
    int* m_pnInstructionPointer;
    char* m_pDebugInputMessageBuffer;
    int m_nDebugInputMessageSize;
    char* m_pDebugOutputMessageBuffer;
    int m_nDebugOutputMessageSize;
    int m_nDebugSourceFileNames;
    ECBase::ECString* m_pDebugSourceFileNames;
    int m_nDebugStructureDefines;
    ECBase::ECString* m_pDebugStructureNames;
    int* m_pDebugStructureFields;
    ECBase::ECString** m_ppDebugStructureFieldNames;
    ECBase::ECString** m_ppDebugStructureTypeNames;
    int m_nDebugFunctionNames;
    ECBase::ECString* m_pDebugFunctionNames;
    int* m_pDebugFunctionBinaryStart;
    int* m_pDebugFunctionBinaryEnd;
    int* m_pDebugFunctionParameters;
    ECBase::ECString* m_pDebugFunctionReturnTypeNames;
    ECBase::ECString** m_ppDebugFunctionParamTypeNames;
    int m_nDebugVariables;
    int* m_pDebugVariableBinaryStart;
    int* m_pDebugVariableBinaryEnd;
    int* m_pDebugVariableStackLocation;
    ECBase::ECString* m_pDebugVariableTypeNames;
    ECBase::ECString* m_pDebugVariableNames;
    int m_nDebugLineNumbers;
    int* m_pDebugLineNumberFileName;
    int* m_pDebugLineNumberCodeLine;
    int* m_pDebugLineNumberBinaryStart;
    int* m_pDebugLineNumberBinaryEnd;
    int m_nDebugWatchViewArraySize;
    BOOL* m_pDebugWatchViewEmpty;
    BOOL* m_pDebugWatchViewTouched;
    BOOL* m_pDebugWatchViewExpanded;
    int* m_pDebugWatchViewStackLocations;
    ECBase::ECString* m_pDebugWatchViewVariableNames;
    ECBase::ECString* m_pDebugWatchViewTypeNames;
    ECBase::ECString* m_pDebugWatchViewLineNumbers;
    ECBase::ECString* m_pDebugWatchViewVariableValues;
    ECBase::ECString m_sCurrentSourceFileName;
    CVirtualMachineScriptSource m_cCurrentSourceScriptSource;
    int m_nActiveCallStackEntry;
};

union CVirtualMachineStackValue
{
    int m_nInteger;
    unsigned long m_oidObject;
    float m_fFloat;
    void* m_pEngineStructure;
    ECBase::ECString* m_pString;
    CVirtualMachineArray* m_pArray;
};

class CVirtualMachineStack
{
public:
    CVirtualMachineStack();
    ~CVirtualMachineStack();

    int m_nStackPointer;
    int m_nBasePointer;
    int m_nAllocated;
    int* m_pTypes;
    CVirtualMachineStackValue* m_pValues;
    CVirtualMachine* m_pVirtualMachine;

    static int GetArrayElementType(int nType);
    void InitializeLocation(int nType, int nLocation);
    void AddToTopOfStack(int nType);
    void ModifyIntegerAtLocation(int nLocation, int nValue);
    void AssignLocationToLocation(int nSource, int nDestination);
    void CopyValue(int nType, CVirtualMachineStackValue* pSource, CVirtualMachineStackValue* pDestination);
    void CopyLocation(int nSource, int nDestination, CVirtualMachineStack* pSource);
    void DeleteArray(CVirtualMachineArray* pArray);
    void ClearValue(int nType, CVirtualMachineStackValue* pValue);
    void ClearLocation(int nLocation);
    void ClearStack();
    void InitializeStack();
    int GetStackPointer();
    void SetStackPointer(int nStackPointer);
    void CopyFromStack(CVirtualMachineStack* pStack, int nStackSize, int nBaseSize);
    BOOL AssignLocationToArrayElement(int nSourceLocation, int nArrayLocation, unsigned int nIndex, int nElementSize);
    BOOL AssignArrayElementToLocation(int nArrayLocation, int nDestinationLocation, unsigned int nIndex, int nElementSize);
};

class CVirtualMachineStackElement
{
public:
    CVirtualMachineStackElement();
    ~CVirtualMachineStackElement();

    void SetValue(int nType, CVirtualMachineStackValue* pValue, CVirtualMachineStack* pStack);

    int m_nType;
    CVirtualMachineStackValue m_cValue;
    CVirtualMachineStack* m_pStack;
};

class CVirtualMachineScript
{
public:
    CVirtualMachineScript();
    ~CVirtualMachineScript();

    bool InitializeScript(ResourceProxy& cResource);
    void DeleteScript();

    CVirtualMachineStack* m_pStack;
    int m_nStackSize;
    int m_nInstructionPtr;
    int m_nInstructPtrLevel;
    int m_anReturnStack[VM_MAX_INSTRUCTION_PTR_LEVEL];
    int m_nSavedInstructPtrLevel;
    unsigned long m_nObjectId;
    char* m_pCode;
    int m_nCodeSize;
    ECBase::ECString m_sName;
    ResourceProxy m_cResource;
};

class CVirtualMachine
{
public:
    CVirtualMachine(const ECBase::ECString& sLanguageSource, const ECBase::ECString& sScriptPath,
                    const ECBase::ECString& sOutputAlias);
    ~CVirtualMachine();

    BOOL RunScript(ECBase::ECString* psScript, unsigned long oid, BOOL bOidValid, int nEventType);
    BOOL RunScriptSituation(void* pScriptSituation, unsigned long oid, BOOL bOidValid);
    int RunScriptFile(int nInstructionPtr, bool bSituation);
    int ExecuteCode(int* pnInstructionPtr, char* pCode, int nCodeSize,
                    CVirtualMachineDebuggingContext* pDebuggingContext);
    int ReadScriptFile(ECBase::ECString* psScript);
    int SetUpScriptSituation(CVirtualMachineScript* pScript);
    BOOL PopInstructionPtr(int* pnInstructionPtr);
    BOOL PushInstructionPtr(int nInstructionPtr);
    BOOL GetRunScriptReturnValue(int* pnType, void** ppValue);
    BOOL StackPeekString(ECBase::ECString** ppsValue, int nDepth);
    void SetDebugGUIFlag(BOOL bValue);
    void Debugger(int* pnCurrentInstructionPointer);
    int GetRecursionLevel()
    {
        return m_nRecursionLevel;
    }
    int GetInstructPtrLevel()
    {
        return m_nInstructPtrLevel;
    }
    CVirtualMachineCmdImplementer* GetCmdImplementer()
    {
        return m_pCmdImplementer;
    }
    void SetCommandImplementer(CVirtualMachineCmdImplementer* pImplementer);
    ECBase::ECIndexedStringTable* GetIndexedStringTable();
    BOOL StackPushInteger(int nValue);
    BOOL StackPushFloat(float fValue);
    BOOL StackPushVector(const Math::Vector3f& vValue);
    BOOL StackPushString(const ECBase::ECString& sValue);
    BOOL StackPushArray(CVirtualMachineArray* pArray);
    BOOL StackPushNewArray(int nType);
    BOOL StackPushResource(const ECBase::ECString& sValue);
    BOOL StackPushEngineStructure(int nType, void* pValue);
    BOOL StackPushObject(unsigned long nValue);
    BOOL StackPopInteger(int* pnValue);
    BOOL StackPopFloat(float* pfValue);
    BOOL StackPopVector(Math::Vector3f* pvValue);
    BOOL StackPopString(ECBase::ECString* psValue);
    BOOL StackPopArray(CVirtualMachineArray** ppArray);
    BOOL StackPopResource(ECBase::ECString* psValue);
    BOOL StackPopEngineStructure(int nType, void** ppValue);
    BOOL StackPopObject(unsigned long* pnValue);
    BOOL StackPopElement(CVirtualMachineStackElement* pElement);
    BOOL StackPopElements(int nCount);
    BOOL StackPopCommand_Internal(CVirtualMachineScript** ppScript);
    void DeleteScriptSituation(void* pScript);

    int m_nScriptParameter;
    ECBase::ECString m_sLanguageSource;
    ECBase::ECString m_sScriptPath;
    ECBase::ECString m_sOutputAlias;
    int m_nReturnType;
    int m_nReturnValue;
    int m_nInstructionCount;
    int m_nRecursionLevel;
    CVirtualMachineScript m_aScripts[VM_MAX_RECURSION_LEVEL];
    BOOL m_abValidObjectRunScript[VM_MAX_RECURSION_LEVEL];
    unsigned long m_aoidObjectRunScript[VM_MAX_RECURSION_LEVEL];
    CVirtualMachineStack m_cRunTimeStack;
    int m_nInstructPtrLevel;
    int m_nSavedInstructPtrLevel;
    bool m_bValidateStack;
    int m_anRunTimeInstructPtr[VM_MAX_INSTRUCTION_PTR_LEVEL];
    int m_nSecondaryInstructionPointer;
    int m_nStackSizeToSave;
    int m_nBaseStackSizeToSave;
    CVirtualMachineCmdImplementer* m_pCmdImplementer;
    BOOL m_bDebugGUIRequired;
    BOOL m_bDebuggerSpawned;
    CVirtualMachineCache* m_pCache;
    ECBase::ECDynArray<char> m_aStringBuffer;
    BOOL m_bProfileOpCodes;
};

extern CVirtualMachine* g_pVirtualMachine;

#endif // SCRIPTVM_H
