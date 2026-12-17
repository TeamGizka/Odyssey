#include "scriptvm.h"
#include "../Math/Vector.h"
#include <string.h>

using ECBase::ECString;

// PC 0x00A2CE80
CVirtualMachineScript::CVirtualMachineScript()
{
    m_pStack = NULL;
    m_nStackSize = 0;
    m_nInstructionPtr = 0;
    m_nSecondaryPtr = 0;
    m_bLoaded = 0;
    for (int nLevel = 0; nLevel < VM_MAX_INSTRUCTION_PTR_LEVEL; nLevel++)
    {
        m_anReturnStack[nLevel] = -1;
    }
    m_nObjectId = 0;
    m_pCode = NULL;
    m_nCodeSize = 0;
}

// PC 0x00A2CF10
bool CVirtualMachineScript::InitializeScript(ResourceProxy& cResource)
{
    char* pNCSData;
    int nNCSSize;
    char cVersion;
    char cRevision;
    int nVersion;

    pNCSData = (char*)cResource.GetData();
    nNCSSize = cResource.GetSize();
    if (pNCSData == NULL || nNCSSize < VM_NCS_CODE_START || pNCSData[0] != 'N' || pNCSData[1] != 'C' ||
        pNCSData[2] != 'S' || pNCSData[3] != ' ' || pNCSData[4] != 'V' || pNCSData[6] != '.')
    {
        return false;
    }

    cVersion = pNCSData[5];
    nVersion = 0;
    if (cVersion >= '1' && cVersion <= '9')
    {
        nVersion = 10 * (cVersion - '0');
    }

    cRevision = pNCSData[7];
    if (cRevision >= '1' && cRevision <= '9')
    {
        nVersion += cRevision - '0';
    }

    if (nVersion != 10 && pNCSData[8] != 'B')
    {
        return false;
    }

    m_pStack = NULL;
    m_nStackSize = 0;
    m_nInstructionPtr = VM_NCS_CODE_START;
    m_nObjectId = 0;
    m_cResource = cResource;
    m_pCode = pNCSData + VM_NCS_CODE_START;
    m_nCodeSize = nNCSSize + VM_NCS_CODE_START;
    return true;
}

// PC 0x00A2CFF0
CVirtualMachineStack::CVirtualMachineStack()
{
    m_nStackPointer = 0;
    m_nBasePointer = 0;
    m_nAllocated = 0;
    m_pTypes = NULL;
    m_pValues = NULL;
}

int CVirtualMachineStack::GetStackPointer()
{
    return m_nStackPointer;
}

// PC 0x00A2D010
int CVirtualMachineStack::GetArrayElementType(int nType)
{
    switch (nType)
    {
    case VM_STACK_INTEGER_ARRAY:
        return VM_STACK_INTEGER;
    case VM_STACK_FLOAT_ARRAY:
        return VM_STACK_FLOAT;
    case VM_STACK_STRING_ARRAY:
        return VM_STACK_STRING;
    case VM_STACK_RESOURCE_ARRAY:
        return VM_STACK_RESOURCE;
    case VM_STACK_OBJECT_ARRAY:
        return VM_STACK_OBJECT;
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 1:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 2:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 3:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 4:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 5:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 6:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 7:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 8:
    case VM_STACK_ENGINE_STRUCTURE_ARRAY_LAST:
        return nType - (VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST - VM_STACK_ENGINE_STRUCTURE_FIRST);
    }
    return nType;
}

// PC 0x00A2D090
void CVirtualMachineStack::InitializeLocation(int nType, int nLocation)
{
    m_pTypes[nLocation] = nType;
    if (nType == VM_STACK_STRING || nType == VM_STACK_RESOURCE)
    {
        m_pValues[nLocation].m_pString = NULL;
    }
    else if (nType >= VM_STACK_ENGINE_STRUCTURE_FIRST && nType <= VM_STACK_ENGINE_STRUCTURE_LAST)
    {
        m_pValues[nLocation].m_pEngineStructure = NULL;
    }
    else if (nType >= VM_STACK_INTEGER_ARRAY && nType <= VM_STACK_ENGINE_STRUCTURE_ARRAY_LAST)
    {
        m_pValues[nLocation].m_pArray = NULL;
    }
    else if (nType == VM_STACK_RESOURCE_ARRAY)
    {
        m_pValues[nLocation].m_pArray = NULL;
    }
    else if (nType == VM_STACK_INTEGER)
    {
        m_pValues[nLocation].m_nInteger = 0;
    }
    else if (nType == VM_STACK_FLOAT)
    {
        m_pValues[nLocation].m_fFloat = 0.0f;
    }
    else if (nType == VM_STACK_OBJECT)
    {
        m_pValues[nLocation].m_oidObject = VM_OBJECT_INVALID;
    }
}

// PC 0x00A2D110
void CVirtualMachineStack::ModifyIntegerAtLocation(int nLocation, int nValue)
{
    if (nLocation >= 0 && m_pVirtualMachine != NULL && m_pTypes[nLocation] == VM_STACK_INTEGER)
    {
        m_pValues[nLocation].m_nInteger += nValue;
    }
}

// PC 0x00A2D140
BOOL CVirtualMachine::PopInstructionPtr(int* pnInstructionPtr)
{
    --m_nInstructPtrLevel;
    if (m_nInstructPtrLevel < 0)
    {
        m_nInstructPtrLevel = 0;
        return FALSE;
    }
    *pnInstructionPtr = m_anRunTimeInstructPtr[m_nInstructPtrLevel];
    return TRUE;
}

// PC 0x00A2D180
BOOL CVirtualMachine::PushInstructionPtr(int nInstructionPtr)
{
    m_anRunTimeInstructPtr[m_nInstructPtrLevel++] = nInstructionPtr;
    return m_nInstructPtrLevel < VM_MAX_INSTRUCTION_PTR_LEVEL;
}

// PC 0x00A2D1B0
BOOL CVirtualMachine::GetRunScriptReturnValue(int* pnType, void** ppValue)
{
    if (m_nReturnType != VM_STACK_INTEGER)
    {
        return FALSE;
    }
    *pnType = VM_STACK_INTEGER;
    *ppValue = (void*)m_nReturnValue;
    return TRUE;
}

// PC 0x00A2D1E0
BOOL CVirtualMachine::StackPeekString(ECString** ppsValue, int nDepth)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= nDepth || nDepth < 0)
    {
        return FALSE;
    }
    int nLocation = nStackPointer - 1 - nDepth;
    if (m_cRunTimeStack.m_pTypes[nLocation] != VM_STACK_STRING)
    {
        return FALSE;
    }
    *ppsValue = m_cRunTimeStack.m_pValues[nLocation].m_pString;
    return TRUE;
}

// PC 0x00A2D230
void CVirtualMachine::SetDebugGUIFlag(BOOL bValue)
{
    m_bDebugGUIRequired = bValue;
}

// PC 0x00A2D240
void CVirtualMachine::SetCommandImplementer(CVirtualMachineCmdImplementer* pImplementer)
{
    m_pCmdImplementer = pImplementer;
    if (pImplementer != NULL)
    {
        pImplementer->InitializeCommands();
    }
}

// PC 0x00A2D420
void CVirtualMachineStack::AddToTopOfStack(int nType)
{
    CVirtualMachineStackValue* pValues;
    int* pTypes;

    if (m_nStackPointer == m_nAllocated)
    {
        m_nAllocated += VM_STACK_ALLOCATION_INCREMENT;
        pValues = new CVirtualMachineStackValue[m_nAllocated];
        pTypes = new int[m_nAllocated];
        if (m_nStackPointer != 0)
        {
            memcpy(pValues, m_pValues, sizeof(CVirtualMachineStackValue) * m_nStackPointer);
            memcpy(pTypes, m_pTypes, sizeof(int) * m_nStackPointer);
        }

        if (m_pTypes != NULL)
        {
            delete[] m_pTypes;
        }

        if (m_pValues != NULL)
        {
            delete[] m_pValues;
        }

        m_pValues = pValues;
        m_pTypes = pTypes;
    }

    if (m_nStackPointer >= 0)
    {
        InitializeLocation(nType, m_nStackPointer);
        m_nStackPointer++;
    }
}

// PC 0x00A2D650
BOOL CVirtualMachine::StackPushInteger(int nValue)
{
    m_cRunTimeStack.AddToTopOfStack(VM_STACK_INTEGER);
    m_cRunTimeStack.m_pValues[m_cRunTimeStack.GetStackPointer() - 1].m_nInteger = nValue;
    return TRUE;
}

// PC 0x00A2D690
BOOL CVirtualMachine::StackPushFloat(float fValue)
{
    m_cRunTimeStack.AddToTopOfStack(VM_STACK_FLOAT);
    m_cRunTimeStack.m_pValues[m_cRunTimeStack.GetStackPointer() - 1].m_fFloat = fValue;
    return TRUE;
}

// PC 0x00A2D6D0
BOOL CVirtualMachine::StackPushVector(const Vector3& vValue)
{
    float fValue;

    fValue = vValue.x;
    BOOL bResult = StackPushFloat(fValue);
    if (bResult == TRUE)
    {
        fValue = vValue.y;
        bResult = StackPushFloat(fValue);
        if (bResult == TRUE)
        {
            fValue = vValue.z;
            bResult = StackPushFloat(fValue);
        }
    }
    return bResult;
}

// PC 0x00A2D730
BOOL CVirtualMachine::StackPushString(const ECString& sValue)
{
    m_cRunTimeStack.AddToTopOfStack(VM_STACK_STRING);
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    m_cRunTimeStack.m_pValues[nStackPointer - 1].m_pString = new ECString(sValue);
    return TRUE;
}

// PC 0x00A2D890
BOOL CVirtualMachine::StackPushResource(const ECString& sValue)
{
    m_cRunTimeStack.AddToTopOfStack(VM_STACK_RESOURCE);
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    ECString* pResource = new ECString(sValue);
    m_cRunTimeStack.m_pValues[nStackPointer - 1].m_pString = pResource;
    return TRUE;
}

// PC 0x00A2D920
BOOL CVirtualMachine::StackPushEngineStructure(int nType, void* pValue)
{
    if (m_pCmdImplementer == NULL)
    {
        return FALSE;
    }
    void* pCopy = m_pCmdImplementer->CopyGameDefinedStructure(nType, pValue);
    m_cRunTimeStack.AddToTopOfStack(nType + VM_STACK_ENGINE_STRUCTURE_FIRST);
    m_cRunTimeStack.m_pValues[m_cRunTimeStack.GetStackPointer() - 1].m_pEngineStructure = pCopy;
    return TRUE;
}

// PC 0x00A2D980
BOOL CVirtualMachine::StackPushObject(unsigned long nValue)
{
    m_cRunTimeStack.AddToTopOfStack(VM_STACK_OBJECT);
    m_cRunTimeStack.m_pValues[m_cRunTimeStack.GetStackPointer() - 1].m_oidObject = nValue;
    return TRUE;
}

// PC 0x00A2F300
void CVirtualMachineStack::ClearLocation(int nLocation)
{
    ClearValue(m_pTypes[nLocation], &m_pValues[nLocation]);
    m_pTypes[nLocation] = 0;
}

// PC 0x00A2F330
void CVirtualMachineStack::ClearStack()
{
    if (m_pTypes != NULL && m_pValues != NULL)
    {
        for (int nLocation = m_nStackPointer - 1; nLocation >= 0; --nLocation)
        {
            ClearLocation(nLocation);
        }
    }

    m_nBasePointer = 0;
    m_nStackPointer = 0;
    m_nAllocated = 0;
    if (m_pTypes != NULL)
    {
        delete[] m_pTypes;
        m_pTypes = NULL;
    }

    if (m_pValues != NULL)
    {
        delete[] m_pValues;
        m_pValues = NULL;
    }
}

// PC 0x00A2F390
void CVirtualMachineStack::SetStackPointer(int nStackPointer)
{
    if (nStackPointer < m_nStackPointer)
    {
        for (int nLocation = m_nStackPointer - 1; nLocation >= nStackPointer; --nLocation)
        {
            ClearLocation(nLocation);
        }
        m_nStackPointer = nStackPointer;
    }
}

// PC 0x00A2F3C0
BOOL CVirtualMachine::StackPopInteger(int* pnValue)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }
    nStackPointer--;
    if (m_cRunTimeStack.m_pTypes[nStackPointer] != VM_STACK_INTEGER)
    {
        return FALSE;
    }
    *pnValue = m_cRunTimeStack.m_pValues[nStackPointer].m_nInteger;
    m_cRunTimeStack.SetStackPointer(nStackPointer);
    return TRUE;
}

// PC 0x00A2F410
BOOL CVirtualMachine::StackPopFloat(float* pfValue)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }
    nStackPointer--;
    if (m_cRunTimeStack.m_pTypes[nStackPointer] != VM_STACK_FLOAT)
    {
        return FALSE;
    }
    *pfValue = m_cRunTimeStack.m_pValues[nStackPointer].m_fFloat;
    m_cRunTimeStack.SetStackPointer(nStackPointer);
    return TRUE;
}

// PC 0x00A2F460
BOOL CVirtualMachine::StackPopVector(Vector3* pvValue)
{
    float fValue;
    BOOL bResult = StackPopFloat(&fValue);
    if (bResult == TRUE)
    {
        pvValue->z = fValue;
        bResult = StackPopFloat(&fValue);
        if (bResult == TRUE)
        {
            pvValue->y = fValue;
            bResult = StackPopFloat(&fValue);
            if (bResult == TRUE)
            {
                pvValue->x = fValue;
            }
        }
    }
    return bResult;
}

// PC 0x00A2F4C0
BOOL CVirtualMachine::StackPopString(ECString* psValue)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }
    nStackPointer--;
    if (m_cRunTimeStack.m_pTypes[nStackPointer] != VM_STACK_STRING)
    {
        return FALSE;
    }
    *psValue = *m_cRunTimeStack.m_pValues[nStackPointer].m_pString;
    m_cRunTimeStack.SetStackPointer(nStackPointer);
    return TRUE;
}

// PC 0x00A2F5F0
BOOL CVirtualMachine::StackPopResource(ECString* psValue)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }
    nStackPointer--;
    if (m_cRunTimeStack.m_pTypes[nStackPointer] != VM_STACK_RESOURCE)
    {
        return FALSE;
    }
    *psValue = *m_cRunTimeStack.m_pValues[nStackPointer].m_pString;
    m_cRunTimeStack.SetStackPointer(nStackPointer);
    return TRUE;
}

// PC 0x00A2F650
BOOL CVirtualMachine::StackPopEngineStructure(int nType, void** ppValue)
{
    CVirtualMachineStack* pStack;
    void* pStructure;
    int nStackPointer;

    pStack = &m_cRunTimeStack;
    nStackPointer = pStack->GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (m_cRunTimeStack.m_pTypes[nStackPointer] != nType + VM_STACK_ENGINE_STRUCTURE_FIRST)
    {
        return FALSE;
    }

    pStructure = m_cRunTimeStack.m_pValues[nStackPointer].m_pEngineStructure;
    if (m_pCmdImplementer == NULL)
    {
        return FALSE;
    }

    *ppValue = m_pCmdImplementer->CopyGameDefinedStructure(nType, pStructure);
    pStack->SetStackPointer(nStackPointer);
    return TRUE;
}

// PC 0x00A2F6D0
BOOL CVirtualMachine::StackPopObject(unsigned long* pnValue)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }
    nStackPointer--;
    if (m_cRunTimeStack.m_pTypes[nStackPointer] != VM_STACK_OBJECT)
    {
        return FALSE;
    }
    *pnValue = m_cRunTimeStack.m_pValues[nStackPointer].m_oidObject;
    m_cRunTimeStack.SetStackPointer(nStackPointer);
    return TRUE;
}

// PC 0x00A2F780
BOOL CVirtualMachine::StackPopElements(int nCount)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= nCount - 1 || nCount <= 0)
    {
        return FALSE;
    }
    m_cRunTimeStack.SetStackPointer(nStackPointer - nCount);
    return TRUE;
}

// PC 0x00A2F7E0
CVirtualMachineStack::~CVirtualMachineStack()
{
    ClearStack();
}

void CVirtualMachineStack::InitializeStack()
{
    ClearStack();
}

// PC 0x00A2F7F0
void CVirtualMachineStack::AssignLocationToLocation(int nSource, int nDestination)
{
    if (nSource >= 0 && nDestination >= 0 && m_pVirtualMachine != NULL)
    {
        if (nDestination == m_nStackPointer)
        {
            AddToTopOfStack(m_pTypes[nSource]);
        }
        ClearLocation(nDestination);
        m_pTypes[nDestination] = m_pTypes[nSource];
        CopyLocation(nSource, nDestination, NULL);
    }
}

// PC 0x00A2FE90
void CVirtualMachineScript::DeleteScript()
{
    CVirtualMachineStack* pStack;

    pStack = m_pStack;
    if (m_pStack != NULL)
    {
        delete pStack;
        m_pStack = NULL;
    }

    if (m_cResource.m_pResource != NULL)
    {
        m_cResource.Release();
    }

    m_pCode = NULL;
    m_nStackSize = 0;
    m_nInstructionPtr = VM_NCS_CODE_START;
    m_nObjectId = 0;
    m_nCodeSize = 0;
}

// PC 0x00A2FEF0
CVirtualMachineScript::~CVirtualMachineScript()
{
    DeleteScript();
}

// PC 0x00A30190
void CVirtualMachine::DeleteScriptSituation(void* pScript)
{
    if (pScript != NULL)
    {
        delete (CVirtualMachineScript*)pScript;
    }
}
