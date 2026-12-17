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

#define VM_MAX_RECURSION_LEVEL 10
#define VM_MAX_INSTRUCTION_PTR_LEVEL 128
#define VM_STACK_ALLOCATION_INCREMENT 256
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
    void CopyLocation(int nSource, int nDestination, CVirtualMachineStack* pSource);
    void ClearValue(int nType, CVirtualMachineStackValue* pValue);
    void ClearLocation(int nLocation);
    void ClearStack();
    void InitializeStack();
    int GetStackPointer();
    void SetStackPointer(int nStackPointer);
    void CopyFromStack(CVirtualMachineStack* pStack, int nStackSize, int nBaseSize);
};

class CVirtualMachineScript
{
public:
    CVirtualMachineScript();
    ~CVirtualMachineScript();

    void DeleteScript();

    CVirtualMachineStack* m_pStack;
    int m_nStackSize;
    int m_nInstructionPtr;
    int m_nSecondaryPtr;
    int m_anReturnStack[VM_MAX_INSTRUCTION_PTR_LEVEL];
    int m_bLoaded;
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

    BOOL InitializeScript(CVirtualMachineScript* pScript, ResourceProxy& cResource);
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
    BOOL StackPushResource(const ECBase::ECString& sValue);
    BOOL StackPushEngineStructure(int nType, void* pValue);
    BOOL StackPushObject(unsigned long nValue);
    BOOL StackPopInteger(int* pnValue);
    BOOL StackPopFloat(float* pfValue);
    BOOL StackPopVector(Vector3* pvValue);
    BOOL StackPopString(ECBase::ECString* psValue);
    BOOL StackPopResource(ECBase::ECString* psValue);
    BOOL StackPopEngineStructure(int nType, void** ppValue);
    BOOL StackPopObject(unsigned long* pnValue);
    BOOL StackPopElements(int nCount);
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
    int m_nSavedStackPointer;
    int m_anRunTimeInstructPtr[VM_MAX_INSTRUCTION_PTR_LEVEL];
    int m_nSecondaryInstructionPointer;
    int m_nStackSizeToSave;
    int m_nBaseStackSizeToSave;
    CVirtualMachineCmdImplementer* m_pCmdImplementer;
    BOOL m_bDebugGUIRequired;
    BOOL m_bDebuggerSpawned;
    CVirtualMachineFile* m_pScriptFile;
    ECBase::ECDynArray<void*> m_aScriptSituations;
    int m_nScriptSituationCount;
};

#endif // SCRIPTVM_H
