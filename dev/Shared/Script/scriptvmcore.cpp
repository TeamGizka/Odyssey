#include "scriptvm.h"
#include "../Math/Vector.h"
#include "../WorldDatabase/WorldDatabase.h"
#include "../Utilities.h"
#include <string.h>

using ECBase::ECString;

// PC 0x00A2CE80
CVirtualMachineScript::CVirtualMachineScript()
{
    m_pStack = NULL;
    m_nStackSize = 0;
    m_nInstructionPtr = 0;
    m_nInstructPtrLevel = 0;
    m_nSavedInstructPtrLevel = 0;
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
    else if (VM_IS_ARRAY_TYPE(nType))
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

// PC 0x00A2D4E0
void CVirtualMachineStack::CopyValue(int nType, CVirtualMachineStackValue* pSource, CVirtualMachineStackValue* pDestination)
{
    if (nType == VM_STACK_STRING || nType == VM_STACK_RESOURCE)
    {
        pDestination->m_pString = new ECString(*pSource->m_pString);
    }
    else if (nType >= VM_STACK_ENGINE_STRUCTURE_FIRST && nType <= VM_STACK_ENGINE_STRUCTURE_LAST)
    {
        pDestination->m_pEngineStructure = m_pVirtualMachine->m_pCmdImplementer->CopyGameDefinedStructure(
            nType - VM_STACK_ENGINE_STRUCTURE_FIRST, pSource->m_pEngineStructure);
    }
    else if (VM_IS_ARRAY_TYPE(nType))
    {
        pDestination->m_pArray = new CVirtualMachineArray(pSource->m_pArray);
    }
    else
    {
        *pDestination = *pSource;
    }
}

// PC 0x00A2D610
void CVirtualMachineStack::CopyLocation(int nSource, int nDestination, CVirtualMachineStack* pSource)
{
    if (pSource == NULL)
    {
        pSource = this;
    }
    CopyValue(pSource->m_pTypes[nSource], &pSource->m_pValues[nSource], &m_pValues[nDestination]);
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

// PC 0x00A2D7C0
BOOL CVirtualMachine::StackPushArray(CVirtualMachineArray* pArray)
{
    if (pArray != NULL)
    {
        m_cRunTimeStack.AddToTopOfStack(pArray->m_nType);
        int nStackPointer = m_cRunTimeStack.GetStackPointer();
        m_cRunTimeStack.m_pValues[nStackPointer - 1].m_pArray = new CVirtualMachineArray(pArray);
        return TRUE;
    }
    return FALSE;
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

// PC 0x00A2DB10
void CVirtualMachineStackElement::SetValue(int nType, CVirtualMachineStackValue* pValue, CVirtualMachineStack* pStack)
{
    m_nType = nType;
    m_pStack = pStack;
    pStack->CopyValue(nType, pValue, &m_cValue);
}

// PC 0x00A2DC10
int CVirtualMachine::ReadScriptFile(ECString* psScript)
{
    m_nRecursionLevel++;
    if (m_nRecursionLevel >= VM_MAX_RECURSION_LEVEL)
    {
        int nLevel = m_nRecursionLevel - 1;
        ECString sError;
        sError.Format(L"%s", psScript->c_str());
        for (; nLevel >= 0; --nLevel)
        {
            sError.Format(L"%s <- %s", sError.c_str(), m_aScripts[nLevel].m_sName.c_str());
        }
        m_nRecursionLevel--;
        return VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION;
    }

    ECString sFileName;
    sFileName.Format(L"%ls%ls", psScript->c_str(), m_sLanguageSource.c_str());
    ResourceProxy cResource = WorldDatabase::DemandResource(sFileName);
    if (cResource.m_pResource == NULL)
    {
        m_nRecursionLevel--;
        return VM_ERROR_FILE_NOT_OPENED;
    }

    m_aScripts[m_nRecursionLevel].m_sName = *psScript;
    if (!m_aScripts[m_nRecursionLevel].InitializeScript(cResource))
    {
        m_nRecursionLevel--;
        return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
    }

    return 0;
}

// PC 0x00A2DE20
int CVirtualMachine::SetUpScriptSituation(CVirtualMachineScript* pScript)
{
    if (pScript->m_pCode == NULL)
    {
        int nResult = ReadScriptFile(&pScript->m_sName);
        if (nResult != 0)
        {
            return nResult;
        }
    }
    else
    {
        m_nRecursionLevel++;
        if (m_nRecursionLevel >= VM_MAX_RECURSION_LEVEL)
        {
            m_nRecursionLevel--;
            return VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION;
        }
    }

    m_aScripts[m_nRecursionLevel].m_sName = pScript->m_sName;
    m_aScripts[m_nRecursionLevel].m_pStack = pScript->m_pStack;
    m_aScripts[m_nRecursionLevel].m_nStackSize = pScript->m_nStackSize;
    m_aScripts[m_nRecursionLevel].m_nInstructionPtr = pScript->m_nInstructionPtr;
    m_aScripts[m_nRecursionLevel].m_nInstructPtrLevel = pScript->m_nInstructPtrLevel;
    m_aScripts[m_nRecursionLevel].m_nSavedInstructPtrLevel = pScript->m_nSavedInstructPtrLevel;
    for (int nLevel = 0; nLevel < VM_MAX_INSTRUCTION_PTR_LEVEL; nLevel++)
    {
        m_aScripts[m_nRecursionLevel].m_anReturnStack[nLevel] = pScript->m_anReturnStack[nLevel];
    }
    m_aScripts[m_nRecursionLevel].m_nObjectId = pScript->m_nObjectId;
    if (pScript->m_pCode != NULL)
    {
        m_aScripts[m_nRecursionLevel].m_pCode = pScript->m_pCode;
        m_aScripts[m_nRecursionLevel].m_nCodeSize = pScript->m_nCodeSize;
    }

    pScript->m_pStack = NULL;
    pScript->m_pCode = NULL;
    return 0;
}

// PC 0x00A2F140
BOOL CVirtualMachine::StackPushNewArray(int nType)
{
    m_cRunTimeStack.AddToTopOfStack(nType);
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    m_cRunTimeStack.m_pValues[nStackPointer - 1].m_pArray = new CVirtualMachineArray(nType);
    return TRUE;
}

// PC 0x00A2F1D0
void CVirtualMachineStack::DeleteArray(CVirtualMachineArray* pArray)
{
    delete pArray;
}

// PC 0x00A2F260
void CVirtualMachineStack::ClearValue(int nType, CVirtualMachineStackValue* pValue)
{
    if (nType == VM_STACK_STRING || nType == VM_STACK_RESOURCE)
    {
        if (pValue->m_pString != NULL)
        {
            delete pValue->m_pString;
            pValue->m_pString = NULL;
        }
    }
    else if (nType >= VM_STACK_ENGINE_STRUCTURE_FIRST && nType <= VM_STACK_ENGINE_STRUCTURE_LAST)
    {
        if (pValue->m_pEngineStructure != NULL)
        {
            m_pVirtualMachine->m_pCmdImplementer->DestroyGameDefinedStructure(nType - VM_STACK_ENGINE_STRUCTURE_FIRST,
                                                                              pValue->m_pEngineStructure);
        }
        pValue->m_pEngineStructure = NULL;
    }
    else if (VM_IS_ARRAY_TYPE(nType))
    {
        if (pValue->m_pArray != NULL)
        {
            DeleteArray(pValue->m_pArray);
        }
        pValue->m_pArray = NULL;
    }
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

// PC 0x00A2F520
BOOL CVirtualMachine::StackPopArray(CVirtualMachineArray** ppArray)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (!VM_IS_ARRAY_TYPE(m_cRunTimeStack.m_pTypes[nStackPointer]))
    {
        return FALSE;
    }

    *ppArray = new CVirtualMachineArray(m_cRunTimeStack.m_pValues[nStackPointer].m_pArray);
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

// PC 0x00A2F720
BOOL CVirtualMachine::StackPopElement(CVirtualMachineStackElement* pElement)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    pElement->SetValue(m_cRunTimeStack.m_pTypes[nStackPointer], &m_cRunTimeStack.m_pValues[nStackPointer], &m_cRunTimeStack);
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

// PC 0x00A2F7C0
CVirtualMachineStackElement::~CVirtualMachineStackElement()
{
    if (m_pStack != NULL)
    {
        m_pStack->ClearValue(m_nType, &m_cValue);
    }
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

// PC 0x00A2FB90
void CVirtualMachineStack::CopyFromStack(CVirtualMachineStack* pStack, int nStackSizeToSave, int nBaseStackSizeToSave)
{
    InitializeStack();
    int nStackSize = nStackSizeToSave >> 2;
    int nBaseSize = nBaseStackSizeToSave >> 2;
    m_pTypes = NULL;
    m_pValues = NULL;
    m_nAllocated = 0;
    m_nBasePointer = 0;
    m_nStackPointer = 0;
    if (nStackSize == 0 && nBaseSize == 0)
    {
        nStackSize = pStack->m_nStackPointer - pStack->m_nBasePointer;
        nBaseSize = pStack->m_nBasePointer;
    }

    if (nBaseSize > VM_STACK_MAX_COPY_ENTRIES)
    {
        nBaseSize = VM_STACK_MAX_COPY_ENTRIES;
    }
    else if (nBaseSize < 0)
    {
        nBaseSize = 0;
    }
    if (pStack->m_nBasePointer < nBaseSize)
    {
        nBaseSize = pStack->m_nBasePointer;
    }

    if (nStackSize > VM_STACK_MAX_COPY_ENTRIES)
    {
        nStackSize = VM_STACK_MAX_COPY_ENTRIES;
    }
    else if (nStackSize < 0)
    {
        nStackSize = 0;
    }
    if (pStack->m_nBasePointer < nBaseSize)
    {
        nBaseSize = pStack->m_nBasePointer;
    }

    int nAllocated = nBaseSize + nStackSize;
    if (nAllocated != 0)
    {
        m_pTypes = new int[nAllocated + VM_STACK_COPY_INCREMENT];
        m_pValues = new CVirtualMachineStackValue[nAllocated + VM_STACK_COPY_INCREMENT];
        m_nAllocated = nAllocated + VM_STACK_COPY_INCREMENT;
        m_nStackPointer = nAllocated;
        m_nBasePointer = nBaseSize;
        memcpy(&m_pTypes[nBaseSize], &pStack->m_pTypes[pStack->m_nStackPointer - nStackSize], sizeof(int) * nStackSize);
        memcpy(m_pTypes, &pStack->m_pTypes[pStack->m_nBasePointer - nBaseSize], sizeof(int) * nBaseSize);
        for (int nLocation = 0; nLocation < nBaseSize; nLocation++)
        {
            CopyLocation(nLocation + pStack->m_nBasePointer - nBaseSize, nLocation, pStack);
        }
        for (int nLocation = 0; nLocation < nStackSize; nLocation++)
        {
            CopyLocation(nLocation + pStack->m_nStackPointer - nStackSize, nLocation + m_nBasePointer, pStack);
        }
    }
}

// PC 0x00A2FD10
BOOL CVirtualMachine::StackPopCommand_Internal(CVirtualMachineScript** ppScript)
{
    *ppScript = new CVirtualMachineScript();
    (*ppScript)->m_nObjectId = 0;
    (*ppScript)->m_nInstructionPtr = m_nSecondaryInstructionPointer;
    (*ppScript)->m_nStackSize = m_cRunTimeStack.GetStackPointer();
    (*ppScript)->m_pStack = new CVirtualMachineStack();
    (*ppScript)->m_pStack->m_pVirtualMachine = this;
    (*ppScript)->m_pStack->CopyFromStack(&m_cRunTimeStack, m_nStackSizeToSave, m_nBaseStackSizeToSave);
    (*ppScript)->m_sName = m_aScripts[m_nRecursionLevel].m_sName;
    (*ppScript)->m_nSavedInstructPtrLevel = m_nSavedInstructPtrLevel;
    (*ppScript)->m_nInstructPtrLevel = m_nInstructPtrLevel;
    for (int nLevel = 0; nLevel < VM_MAX_INSTRUCTION_PTR_LEVEL; nLevel++)
    {
        (*ppScript)->m_anReturnStack[nLevel] = m_anRunTimeInstructPtr[nLevel];
    }
    return TRUE;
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

// PC 0x00A2FF60
CVirtualMachine::CVirtualMachine(const ECString& sLanguageSource, const ECString& sScriptPath,
                                 const ECString& sOutputAlias)
{
    m_nScriptParameter = 0;
    m_nRecursionLevel = -1;
    m_pCmdImplementer = NULL;
    m_sLanguageSource = sLanguageSource;
    m_sScriptPath = sScriptPath;
    m_sOutputAlias = sOutputAlias;
    m_cRunTimeStack.InitializeStack();
    m_cRunTimeStack.m_pVirtualMachine = this;
    m_bDebugGUIRequired = FALSE;
    m_pDebuggingContext = NULL;
    m_pScriptFile = new CVirtualMachineFile(sLanguageSource);
}

// PC 0x00A300A0
CVirtualMachine::~CVirtualMachine()
{
    for (int nScript = 0; nScript < VM_MAX_RECURSION_LEVEL; nScript++)
    {
        m_aScripts[nScript].DeleteScript();
    }

    if (m_pScriptFile != NULL)
    {
        delete m_pScriptFile;
        m_pScriptFile = NULL;
    }
}

// PC 0x00A30190
void CVirtualMachine::DeleteScriptSituation(void* pScript)
{
    if (pScript != NULL)
    {
        delete (CVirtualMachineScript*)pScript;
    }
}

// PC 0x00A31D00
int CVirtualMachine::RunScriptFile(int nInstructionPtr, bool bSituation)
{
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    int nInstructPtrLevel = m_nInstructPtrLevel;
    m_nReturnType = 0;
    m_nReturnValue = 0;
    m_bValidateStack = true;
    if (!bSituation)
    {
        PushInstructionPtr(-1);
    }

    int nCurrentInstructionPtr = nInstructionPtr;
    int nReturn = ExecuteCode(&nCurrentInstructionPtr, m_aScripts[m_nRecursionLevel].m_pCode,
                              m_aScripts[m_nRecursionLevel].m_nCodeSize, NULL);
    m_pDebuggingContext = NULL;
    if (nReturn < 0 || (m_bValidateStack == true && m_nSavedInstructPtrLevel != m_nInstructPtrLevel))
    {
        ECString sScriptName(m_aScripts[m_nRecursionLevel].m_sName);
        m_pCmdImplementer->ReportError(sScriptName, -nReturn);
        if (m_cRunTimeStack.m_nStackPointer > nStackPointer)
        {
            m_cRunTimeStack.SetStackPointer(nStackPointer);
        }
        else
        {
            m_cRunTimeStack.m_nStackPointer = nStackPointer;
        }
        m_nInstructPtrLevel = nInstructPtrLevel;
    }

    if (m_bValidateStack == false)
    {
        if (m_cRunTimeStack.m_nStackPointer > nStackPointer)
        {
            m_cRunTimeStack.SetStackPointer(nStackPointer);
        }
        else
        {
            m_cRunTimeStack.m_nStackPointer = nStackPointer;
        }
        m_nInstructPtrLevel = nInstructPtrLevel;
    }
    return nReturn;
}

// PC 0x00A31E70
BOOL CVirtualMachine::RunScript(ECString* psScript, unsigned long oid, BOOL bOidValid, int nEventType)
{
    if (psScript->IsEmpty())
    {
        return FALSE;
    }

    if (m_nRecursionLevel == -1)
    {
        Utilities::BeginProfile(8);
        if (m_nRecursionLevel == -1)
        {
            m_cRunTimeStack.InitializeStack();
            m_cRunTimeStack.m_pVirtualMachine = this;
            m_nInstructionCount = 0;
            m_nInstructPtrLevel = 0;
        }
    }

    if (ReadScriptFile(psScript) != 0)
    {
        return FALSE;
    }

    if (m_nRecursionLevel != -1)
    {
        ECString sEventType;
        if (nEventType >= 0)
        {
            sEventType.Format(L"[EventType: %i]", nEventType);
        }
    }

    m_abValidObjectRunScript[m_nRecursionLevel] = bOidValid;
    m_aoidObjectRunScript[m_nRecursionLevel] = oid;
    if (m_pCmdImplementer != NULL)
    {
        m_pCmdImplementer->RunScriptCallback(psScript);
        m_pCmdImplementer->m_bValidObject = m_abValidObjectRunScript[m_nRecursionLevel];
        m_pCmdImplementer->m_oidObject = m_aoidObjectRunScript[m_nRecursionLevel];
    }

    int nSavedInstructPtrLevel = m_nSavedInstructPtrLevel;
    m_nSavedInstructPtrLevel = m_nInstructPtrLevel;
    int nStackPointer = m_cRunTimeStack.GetStackPointer();
    Utilities::GetTimeStamp();
    int nResult = RunScriptFile(0, false);
    Utilities::GetTimeStamp();
    m_aScripts[m_nRecursionLevel].DeleteScript();
    m_nRecursionLevel--;
    m_nSavedInstructPtrLevel = nSavedInstructPtrLevel;
    if (m_nRecursionLevel != -1 && m_pCmdImplementer != NULL)
    {
        m_pCmdImplementer->m_bValidObject = m_abValidObjectRunScript[m_nRecursionLevel];
        m_pCmdImplementer->m_oidObject = m_aoidObjectRunScript[m_nRecursionLevel];
    }

    if (nResult != 0)
    {
        return FALSE;
    }

    if (m_cRunTimeStack.GetStackPointer() == nStackPointer + 1)
    {
        if (m_cRunTimeStack.m_pTypes[nStackPointer] == VM_STACK_INTEGER)
        {
            m_nReturnType = VM_STACK_INTEGER;
            m_nReturnValue = m_cRunTimeStack.m_pValues[nStackPointer].m_nInteger;
        }
        m_cRunTimeStack.SetStackPointer(nStackPointer);
        if (m_nRecursionLevel == -1)
        {
            m_cRunTimeStack.InitializeStack();
        }
        return TRUE;
    }

    if (m_cRunTimeStack.GetStackPointer() == nStackPointer)
    {
        if (m_nRecursionLevel == -1)
        {
            m_cRunTimeStack.InitializeStack();
        }
        return TRUE;
    }

    m_cRunTimeStack.SetStackPointer(nStackPointer);
    if (m_nRecursionLevel == -1)
    {
        m_cRunTimeStack.InitializeStack();
    }
    return FALSE;
}

// PC 0x00A320B0
BOOL CVirtualMachine::RunScriptSituation(void* pScriptSituation, unsigned long oid, BOOL bOidValid)
{
    CVirtualMachineScript* pScript = (CVirtualMachineScript*)pScriptSituation;

    m_cRunTimeStack.InitializeStack();
    m_cRunTimeStack.m_nStackPointer = pScript->m_pStack->m_nStackPointer;
    m_cRunTimeStack.m_nAllocated = pScript->m_pStack->m_nAllocated;
    m_cRunTimeStack.m_pVirtualMachine = this;
    m_cRunTimeStack.CopyFromStack(pScript->m_pStack, 0, 0);
    if (pScript->m_pStack != NULL)
    {
        delete pScript->m_pStack;
        pScript->m_pStack = NULL;
    }

    m_nInstructPtrLevel = 0;
    m_nInstructionCount = 0;
    if (SetUpScriptSituation(pScript) == 0)
    {
        m_nSavedInstructPtrLevel = m_aScripts[m_nRecursionLevel].m_nSavedInstructPtrLevel;
        m_nInstructPtrLevel = m_aScripts[m_nRecursionLevel].m_nInstructPtrLevel;
        if (m_nInstructPtrLevel < 0)
        {
            m_nInstructPtrLevel = 0;
        }
        if (m_nInstructPtrLevel > VM_MAX_INSTRUCTION_PTR_LEVEL)
        {
            m_nInstructPtrLevel = VM_MAX_INSTRUCTION_PTR_LEVEL;
        }
        for (int nLevel = 0; nLevel < m_nInstructPtrLevel; nLevel++)
        {
            m_anRunTimeInstructPtr[nLevel] = m_aScripts[m_nRecursionLevel].m_anReturnStack[nLevel];
        }

        m_abValidObjectRunScript[m_nRecursionLevel] = bOidValid;
        m_aoidObjectRunScript[m_nRecursionLevel] = oid;
        if (m_pCmdImplementer != NULL)
        {
            m_pCmdImplementer->m_bValidObject = m_abValidObjectRunScript[m_nRecursionLevel];
            m_pCmdImplementer->m_oidObject = m_aoidObjectRunScript[m_nRecursionLevel];
        }

        int nReturn = RunScriptFile(pScript->m_nInstructionPtr, true);
        m_aScripts[m_nRecursionLevel].DeleteScript();
        m_nRecursionLevel--;
        delete pScript;
        return nReturn == 0;
    }

    delete pScript;
    return FALSE;
}
