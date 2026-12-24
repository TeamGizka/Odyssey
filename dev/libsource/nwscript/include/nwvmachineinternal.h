#ifndef __NWVMACHINEINTERNAL_H__
#define __NWVMACHINEINTERNAL_H__

#include "exobase.h"
#include "gameobjectarray.h"
#include "exoresman.h"
#include "nwscript.h"

class CVirtualMachineInternal;
class CResGFF;
class CResStruct;

#define VM_STACK_MAX_COPY_ENTRIES 65536
#define VM_STACK_COPY_INCREMENT 16
#define VM_STACK_ALLOCATION_INCREMENT 256

enum VirtualMachineStackType
{
    VM_STACK_INTEGER = 3,
    VM_STACK_FLOAT = 4,
    VM_STACK_STRING = 5,
    VM_STACK_OBJECT = 6,
    VM_STACK_ENGINE_STRUCTURE_FIRST = 16,
    VM_STACK_ENGINE_STRUCTURE_LAST = 25
};

enum VirtualMachineOpcode
{
    VM_CPDOWNSP = 1, VM_RSADD = 2, VM_CPTOPSP = 3, VM_CONST = 4,
    VM_ACTION = 5, VM_LOGAND = 6, VM_LOGOR = 7, VM_INCOR = 8,
    VM_EXCOR = 9, VM_BOOLAND = 10, VM_EQUAL = 11, VM_NEQUAL = 12,
    VM_GEQ = 13, VM_GT = 14, VM_LT = 15, VM_LEQ = 16,
    VM_SHLEFT = 17, VM_SHRIGHT = 18, VM_USHRIGHT = 19,
    VM_ADD = 20, VM_SUB = 21, VM_MUL = 22, VM_DIV = 23,
    VM_MOD = 24, VM_NEG = 25, VM_COMP = 26, VM_MOVSP = 27,
    VM_STORE_STATEALL = 28, VM_JMP = 29, VM_JSR = 30, VM_JZ = 31,
    VM_RETN = 32, VM_DESTRUCT = 33, VM_NOT = 34, VM_DECISP = 35,
    VM_INCISP = 36, VM_JNZ = 37, VM_CPDOWNBP = 38, VM_CPTOPBP = 39,
    VM_DECIBP = 40, VM_INCIBP = 41, VM_SAVEBP = 42,
    VM_RESTOREBP = 43, VM_STORE_STATE = 44
};

enum VirtualMachineOperandType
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

enum VirtualMachineError
{
    VM_ERROR_TOO_MANY_INSTRUCTIONS = -93,
    VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION = -94,
    VM_ERROR_FILE_NOT_OPENED = -95,
    VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY = -96,
    VM_ERROR_INVALID_AUX_CODE = -97,
    VM_ERROR_NULL_VIRTUAL_MACHINE_NODE = -98,
    VM_ERROR_STACK_OVERFLOW = -99,
    VM_ERROR_STACK_UNDERFLOW = -100,
    VM_ERROR_INVALID_OP_CODE = -101,
    VM_ERROR_INVALID_EXTRA_DATA_ON_OP_CODE = -102,
    VM_ERROR_INVALID_COMMAND = -103,
    VM_ERROR_FAKE_SHORTCUT_LOGICAL_OPERATION = -104,
    VM_ERROR_DIVIDE_BY_ZERO = -105,
    VM_ERROR_FAKE_ABORT_SCRIPT = -106,
    VM_ERROR_IP_OUT_OF_CODE_SEGMENT = -107,
    VM_ERROR_COMMAND_IMPLEMENTER_NOT_SET = -108,
    VM_ERROR_UNKNOWN_TYPE_ON_RUN_TIME_STACK = -109
};

#define VM_MAX_EXECUTED_INSTRUCTIONS 131072

union CVirtualMachineStackValue
{
    int m_nInteger;
    OBJECT_ID m_oidObject;
    float m_fFloat;
    void* m_pEngineStructure;
    CExoString* m_pString;
};

class CVirtualMachineStack
{
public:  // Xbox 0x0014A1B0
    CVirtualMachineStack()
    {
        m_nStackPointer = 0;
        m_nBasePointer = 0;
        m_nTotalSize = 0;
        m_pTypes = NULL;
        m_pValues = NULL;
    }

    ~CVirtualMachineStack();

    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    char* m_pTypes;
    CVirtualMachineStackValue* m_pValues;
    CVirtualMachineInternal* m_pVirtualMachine;

    void AddToTopOfStack(int nType);
    void ModifyIntegerAtLocation(int nLocation, int nValue);
    void AssignLocationToLocation(int nSource, int nDestination);
    BOOL SaveStack(CResGFF* pGFF, CResStruct* pStruct);
    void ClearStack();
    void InitializeStack();
    int GetBasePointer();
    void SetBasePointer(int nBasePointer);
    int GetStackPointer();
    void SetStackPointer(int nStackPointer);
    BOOL LoadStack(CResGFF* pGFF, CResStruct* pStruct);
    void CopyFromStack(CVirtualMachineStack* pStack, int nStackSize,
                       int nBaseSize);
};

class CVirtualMachineScript
{
public:
    CVirtualMachineScript();
    ~CVirtualMachineScript()  // PC 0x006201A0 GOG 0x00620170
    {
        CVirtualMachineStack* pStack;
        char* pCode;

        pStack = m_pStack;
        if (m_pStack != 0)
        {
            delete pStack;
        }

#ifndef _XBOX
        pCode = m_pCode;
#endif
        m_pStack = 0;
#ifndef _XBOX
        if (pCode != 0)
        {
            delete pCode;
            m_pCode = 0;
        }
#endif
    }

    CVirtualMachineStack* m_pStack;
    int m_nStackSize;
    int m_nInstructionPtr;
    int m_nSecondaryPtr;
    char* m_pCode;
    int m_nCodeSize;
    CExoString m_sName;
    BOOL m_bLoaded;
    unsigned long m_nCRC;
};

#define VM_MAX_RECURSION_LEVEL 8
#define VM_MAX_INSTRUCTION_PTR_LEVEL 128
#define VM_NCS_CODE_START 13

#ifdef _XBOX

class CVirtualMachineFile : public CResHelper<CResNCS, RESTYPE_NCS>
{
public:
    int LoadFile(CExoString* psFileName, char** ppData,
                 unsigned long* pnSize);
};

class CVirtualMachineInternal
#else
class CVirtualMachineInternal : public CResHelper<CResNCS, RESTYPE_NCS>
#endif
{
public:
    CVirtualMachineInternal();
#ifdef _XBOX
    ~CVirtualMachineInternal();
    void InitializeCRCTable();
    unsigned long ComputeCRC(char* pData, unsigned long nSize);
#else
    virtual ~CVirtualMachineInternal();
#endif

    void InitializeScript(CVirtualMachineScript* pScript, char* pCode,
                          int nCodeSize);
    BOOL DeleteScript(CVirtualMachineScript* pScript);
    BOOL PopInstructionPtr(int* pnInstructionPtr);
    BOOL PushInstructionPtr(int nInstructionPtr);
    int ReadScriptFile(CExoString* psScript);
    int SetUpScriptSituation(CVirtualMachineScript* pScript);

    BOOL RunScript(CExoString* psScript, OBJECT_ID nObjectId,
                   BOOL bValidObjectRunScript);
    BOOL RunScriptSituation(CVirtualMachineScript* pScript,
                            OBJECT_ID nObjectId, BOOL bOneInstruction);
    BOOL GetRunScriptReturnValue(int* pnType, void** ppValue);
    void SetCommandImplementer(CVirtualMachineCmdImplementer* pImplementer);
    BOOL StackPopInteger(int* pnValue);
    BOOL StackPushInteger(int nValue);
    BOOL StackPopFloat(float* pfValue);
    BOOL StackPushFloat(float fValue);
    BOOL StackPopVector(Vector* pvValue);
    BOOL StackPushVector(Vector vValue);
    BOOL StackPopString(CExoString* psValue);
    BOOL StackPushString(const CExoString& sValue);
    BOOL StackPopEngineStructure(int nType, void** ppValue);
    BOOL StackPushEngineStructure(int nType, void* pValue);
    BOOL StackPopObject(OBJECT_ID* pnValue);
    BOOL StackPushObject(OBJECT_ID nValue);
    BOOL StackPopCommand(CVirtualMachineScript** ppCommand);
    BOOL SaveScriptSituation(CVirtualMachineScript* pScript, CResGFF* pGFF,
                             CResStruct* pStruct);
    BOOL LoadScriptSituation(CVirtualMachineScript** ppScript, CResGFF* pGFF,
                             CResStruct* pStruct);
    void DeleteScriptSituation(CVirtualMachineScript* pScript);
    int ExecuteCode(int* pnInstructionPtr, char* pCode, int nCodeSize);
    int RunScriptFile(int nStartInstructionPtr);

    int m_nReturnType;
    int m_nReturnValue;
    int m_nInstructionCount;
    int m_nCurrentScript;
#ifdef _XBOX
    unsigned long m_aCRCTable[256];
    CVirtualMachineFile m_aVMFile[VM_MAX_RECURSION_LEVEL];
#endif
    CVirtualMachineScript m_aScripts[VM_MAX_RECURSION_LEVEL];
    BOOL m_abValidObjectRunScript[VM_MAX_RECURSION_LEVEL];
    OBJECT_ID m_aoidObjectRunScript[VM_MAX_RECURSION_LEVEL];
    CVirtualMachineStack m_cStack;
    int m_nReturnStackPointer;
    int m_anReturnStack[VM_MAX_INSTRUCTION_PTR_LEVEL];
    int m_nSavedInstructionPtr;
    int m_nSavedStackPointer;
    int m_nSavedStackSize;
    CVirtualMachineCmdImplementer* m_pCommandImplementer;
};

#endif
