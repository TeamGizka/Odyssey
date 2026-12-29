#ifndef __SCRIPT_H__
#define __SCRIPT_H__

#include "exobase.h"
#include "resgff.h"
#include "exoresman.h"
#include "../Math3D/math3d.h"


class CResGFF;
class CResStruct;
class Vector;
class CVirtualMachine;
class CVirtualMachineDebuggerInstance;
class CScriptCompilerInternal;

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
    VM_RESTOREBP = 43, VM_STORE_STATE = 44, VM_NOP = 45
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
    VM_ERROR_INVALID_OPERAND = -97,
    VM_ERROR_STACK_PUSH = -99,
    VM_ERROR_STACK_POP = -100,
    VM_ERROR_INVALID_INSTRUCTION = -101,
    VM_ERROR_INVALID_COMMAND = -103,
    VM_ERROR_DIVIDE_BY_ZERO = -105,
    VM_ERROR_INVALID_CODE = -107,
    VM_ERROR_NO_COMMAND_IMPLEMENTER = -108,
    VM_ERROR_INVALID_STACK_TYPE = -109
};

#define VM_MAX_EXECUTED_INSTRUCTIONS 131072
#define VM_MAX_SCRIPTS 8
#define OBJECT_INVALID 0xFFFFFFFF
#define VM_DEBUG_PRINTF ((CExoString*)g_pExoBase->GetExoDebug())->DummyFormat
#define VM_MAX_INSTRUCTION_PTR_LEVEL 128

union CVirtualMachineStackValue
{
    int m_nInteger;
    unsigned int m_oidObject;
    float m_fFloat;
    void* m_pEngineStructure;
    CExoString* m_pString;
};

class CVirtualMachineStack
{
public:
    CVirtualMachineStack()
    {
        m_nStackPointer = 0;
        m_nBasePointer = 0;
        m_nTotalSize = 0;
        m_pTypes = 0;
        m_pValues = 0;
    }

    ~CVirtualMachineStack();

    int m_nStackPointer;
    int m_nBasePointer;
    int m_nTotalSize;
    char* m_pTypes;
    CVirtualMachineStackValue* m_pValues;
    CVirtualMachine* m_pVirtualMachine;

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
    ~CVirtualMachineScript()
    {
        if (m_pStack != 0)
        {
            delete m_pStack;
        }
        m_pStack = 0;
        delete m_pCode;
        m_pCode = 0;
    }

    CVirtualMachineStack* m_pStack;
    int m_nStackSize;
    int m_nInstructionPtr;
    int m_nSecondaryPtr;
    char* m_pCode;
    int m_nCodeSize;
    CExoString m_sName;
    BOOL m_bLoaded;
};

class CVirtualMachineCmdImplementer
{
public:
    BOOL m_bValidObjectRunScript;
    unsigned int m_oidObjectRunScript;

    CVirtualMachineCmdImplementer() {}
    virtual ~CVirtualMachineCmdImplementer() {}
    virtual void InitializeCommands() = 0;
    virtual int ExecuteCommand(int nCommand, int nArgs) = 0;
    virtual void RunScriptCallback(CExoString& sScript) = 0;
    virtual void ReportError(CExoString& sError, int nError) = 0;
    virtual void* CreateGameDefinedStructure(int nType) = 0;
    virtual void DestroyGameDefinedStructure(int nType, void* pStructure) = 0;
    virtual int GetEqualGameDefinedStructure(int nType, void* pFirst,
                                             void* pSecond) = 0;
    virtual void* CopyGameDefinedStructure(int nType, void* pStructure) = 0;
    virtual int SaveGameDefinedStructure(int nType, void* pStructure,
                                         CResGFF* pGFF, CResStruct* pStruct) = 0;
    virtual int LoadGameDefinedStructure(int nType, void** ppStructure,
                                         CResGFF* pGFF, CResStruct* pStruct) = 0;
    virtual CExoString GetGameDefinedStructureName(int nType) = 0;
    virtual CExoString GetDebuggerLabelName(int nLabel) = 0;
    virtual void GetEngineStructureWatchView(int nType, void* pStructure,
                                             int* pnEntries,
                                             CExoString** ppNames,
                                             CExoString** ppValues) = 0;
    virtual void GetObjectWatchView(unsigned long oidObject, int* pnEntries,
                                    CExoString** ppNames,
                                    CExoString** ppValues) = 0;
    virtual int DebugGUIStart() = 0;
    virtual void DebugGUIStop() = 0;
    virtual void DebugGUISendMessageTo(char* pMessage, int nSize) = 0;
    virtual int DebugGUIGetMessageFrom(char** ppMessage, int* pnSize) = 0;
    virtual void DebugGUIUpdate() = 0;
};

class CVirtualMachineFile : public CResHelper<CResNCS, RESTYPE_NCS>
{
public:
    virtual ~CVirtualMachineFile();
    BOOL LoadFile(const CExoString& sFileName);
    void UnloadFile();
    void GetData(char** ppData, unsigned long& nSize);
};

class CVirtualMachineCache
{
public:
    ~CVirtualMachineCache()
    {
        ClearAllFiles();
    }

    void ClearAllFiles();
    void PrecacheFile(const CExoString& sFileName);

    CExoArrayList<CVirtualMachineFile*> m_lstFiles;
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

class CVirtualMachineDebuggingContext;

class CVirtualMachine
{
public:
    CVirtualMachine();
    ~CVirtualMachine();

    void InitializeScript(CVirtualMachineScript* pScript, char* pCode,
                          int nCodeSize);
    BOOL DeleteScript(CVirtualMachineScript* pScript);
    BOOL PopInstructionPtr(int* pnInstructionPtr);
    BOOL PushInstructionPtr(int nInstructionPtr);
    int ReadScriptFile(CExoString* psScript);
    int SetUpScriptSituation(CVirtualMachineScript* pScript);
    void Debugger(int* pnInstructionPtr);
    BOOL Test_RunAllScriptsInDirectory(CExoString& sDirectory);

    BOOL RunScript(CExoString* psScript, unsigned long nObjectId,
                   BOOL bValidObjectRunScript);
    BOOL RunScriptSituation(CVirtualMachineScript* pScript,
                            unsigned long nObjectId, BOOL bOneInstruction);
    BOOL GetRunScriptReturnValue(int* pnType, void** ppValue);
    void SetDebugGUIFlag(BOOL bValue);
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
    BOOL StackPopObject(unsigned long* pnValue);
    BOOL StackPushObject(unsigned long nValue);
    BOOL StackPopCommand_Internal(CVirtualMachineScript** ppCommand);
    BOOL StackPopCommand(void** ppCommand)
    {
        return StackPopCommand_Internal((CVirtualMachineScript**)ppCommand);
    }
    BOOL SaveScriptSituation_Internal(CVirtualMachineScript* pScript,
                                      CResGFF* pGFF, CResStruct* pStruct);
    BOOL SaveScriptSituation(void* pScript, CResGFF* pGFF, CResStruct* pStruct)
    {
        return SaveScriptSituation_Internal((CVirtualMachineScript*)pScript,
                                            pGFF, pStruct);
    }
    BOOL LoadScriptSituation_Internal(CVirtualMachineScript** ppScript,
                                      CResGFF* pGFF, CResStruct* pStruct);
    BOOL LoadScriptSituation(void** ppScript, CResGFF* pGFF, CResStruct* pStruct)
    {
        return LoadScriptSituation_Internal((CVirtualMachineScript**)ppScript,
                                            pGFF, pStruct);
    }
    void DeleteScriptSituation(void* pScript);
    int ExecuteCode(int* pnInstructionPtr, char* pCode, int nCodeSize,
                    CVirtualMachineDebuggingContext* pDebuggingContext);
    int RunScriptFile(int nStartInstructionPtr);
    int GetCurrentScript() const { return m_nCurrentScript; }
    int GetInstructPtrLevel() { return m_nReturnStackPointer; }
    CVirtualMachineCmdImplementer* GetCmdImplementer() { return m_pCommandImplementer; }

    int m_nReturnType;
    int m_nReturnValue;
    int m_nInstructionCount;
    int m_nCurrentScript;
    CVirtualMachineScript m_aScripts[VM_MAX_SCRIPTS];
    int m_abValidObjectRunScript[VM_MAX_SCRIPTS];
    unsigned int m_aoidObjectRunScript[VM_MAX_SCRIPTS];
    CVirtualMachineStack m_cStack;
    int m_nReturnStackPointer;
    int m_anReturnStack[VM_MAX_INSTRUCTION_PTR_LEVEL];
    int m_nSavedInstructionPtr;
    int m_nSavedStackPointer;
    int m_nSavedStackSize;
    CVirtualMachineCmdImplementer* m_pCommandImplementer;
    BOOL m_bDebugGUIRequired;
    BOOL m_bDebuggerSpawned;
    CVirtualMachineFile m_cVMFile;
    CVirtualMachineCache* m_pCache;
};

extern CVirtualMachine* g_pVirtualMachine;

#endif
