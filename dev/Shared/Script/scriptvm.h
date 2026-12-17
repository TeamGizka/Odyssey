#ifndef SCRIPTVM_H
#define SCRIPTVM_H

#include "../BaseClasses/ECString.h"
#include "../BaseClasses/ECDynArray.h"
#include "../WorldDatabase/ResourceProxy.h"

typedef int BOOL;

#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif

class Vector3;
class CVirtualMachine;
class CVirtualMachineFile;
class CVirtualMachineArray;
class CVirtualMachineDebuggingContext;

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

#define VM_MAX_RECURSION_LEVEL 10
#define VM_MAX_INSTRUCTION_PTR_LEVEL 128
#define VM_STACK_ALLOCATION_INCREMENT 256
#define VM_STACK_COPY_INCREMENT 16
#define VM_STACK_MAX_COPY_ENTRIES 65536
#define VM_NCS_CODE_START 13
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

    BOOL m_bValidObject;
    unsigned long m_oidObject;
};

class CVirtualMachineFile
{
public:
    CVirtualMachineFile(const ECBase::ECString& sLanguageSource);
    ~CVirtualMachineFile();

    unsigned char m_aData[44];
};

class CVirtualMachineArray
{
public:
    CVirtualMachineArray(int nType);
    CVirtualMachineArray(const CVirtualMachineArray* pSource);
    ~CVirtualMachineArray();

    int m_nType;
    void* m_pData;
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
};

class CVirtualMachineStackElement
{
public:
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
    void SetCommandImplementer(CVirtualMachineCmdImplementer* pImplementer);
    BOOL StackPushInteger(int nValue);
    BOOL StackPushFloat(float fValue);
    BOOL StackPushVector(const Vector3& vValue);
    BOOL StackPushString(const ECBase::ECString& sValue);
    BOOL StackPushArray(CVirtualMachineArray* pArray);
    BOOL StackPushNewArray(int nType);
    BOOL StackPushResource(const ECBase::ECString& sValue);
    BOOL StackPushEngineStructure(int nType, void* pValue);
    BOOL StackPushObject(unsigned long nValue);
    BOOL StackPopInteger(int* pnValue);
    BOOL StackPopFloat(float* pfValue);
    BOOL StackPopVector(Vector3* pvValue);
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
    CVirtualMachineFile* m_pScriptFile;
    ECBase::ECDynArray<void*> m_aScriptSituations;
    CVirtualMachineDebuggingContext* m_pDebuggingContext;
};

#endif // SCRIPTVM_H
