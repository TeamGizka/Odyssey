#include "scriptvm.h"
#include "../Math/Vector.h"
#include "../WorldDatabase/WorldDatabase.h"
#include "../Utilities.h"
#include "../Logging.h"
#include <string.h>

#define VM_CODE_INTEGER(p) ((((p)[0] << 24) & 0xff000000) + (((p)[1] << 16) & 0x00ff0000) + \
                            (((p)[2] << 8) & 0x0000ff00) + ((p)[3] & 0x000000ff))
#define VM_CODE_SHORT(p) ((short)((((p)[0] << 8) & 0xff00) + ((p)[1] & 0x00ff)))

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

// PC 0x00A2D260
CVirtualMachineArray::CVirtualMachineArray(const CVirtualMachineArray* pSource)
{
    if (pSource == NULL)
    {
        m_nType = VM_STACK_INTEGER_ARRAY;
        m_pIntegers = NULL;
        return;
    }

    m_nType = pSource->m_nType;
    switch (m_nType)
    {
    case VM_STACK_INTEGER_ARRAY:
        if (pSource->m_pIntegers != NULL)
        {
            m_pIntegers = new CVirtualMachineArrayReference<CVirtualMachineIntegerArray>(*pSource->m_pIntegers);
        }
        else
        {
            m_pIntegers = NULL;
        }
        break;
    case VM_STACK_FLOAT_ARRAY:
        if (pSource->m_pFloats != NULL)
        {
            m_pFloats = new CVirtualMachineArrayReference<CVirtualMachineFloatArray>(*pSource->m_pFloats);
        }
        else
        {
            m_pFloats = NULL;
        }
        break;
    case VM_STACK_OBJECT_ARRAY:
        if (pSource->m_pObjects != NULL)
        {
            m_pObjects = new CVirtualMachineArrayReference<CVirtualMachineObjectArray>(*pSource->m_pObjects);
        }
        else
        {
            m_pObjects = NULL;
        }
        break;
    case VM_STACK_STRING_ARRAY:
        if (pSource->m_pStrings != NULL)
        {
            m_pStrings = new CVirtualMachineArrayReference<CVirtualMachineStringArray>(*pSource->m_pStrings);
        }
        else
        {
            m_pStrings = NULL;
        }
        break;
    case VM_STACK_RESOURCE_ARRAY:
        if (pSource->m_pResources != NULL)
        {
            m_pResources = new CVirtualMachineArrayReference<CVirtualMachineResourceArray>(*pSource->m_pResources);
        }
        else
        {
            m_pResources = NULL;
        }
        break;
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
        if (pSource->m_pEngineStructures != NULL)
        {
            m_pEngineStructures =
                new CVirtualMachineArrayReference<CVirtualMachineEngineStructureArray>(*pSource->m_pEngineStructures);
        }
        else
        {
            m_pEngineStructures = NULL;
        }
        break;
    }
}

// PC 0x00A2D330
CVirtualMachineIntegerArray* CVirtualMachineArray::GetIntegerArray()
{
    if (m_nType == VM_STACK_INTEGER_ARRAY && m_pIntegers != NULL)
    {
        return m_pIntegers->m_pArray;
    }
    return NULL;
}

// PC 0x00A2D350
CVirtualMachineFloatArray* CVirtualMachineArray::GetFloatArray()
{
    if (m_nType == VM_STACK_FLOAT_ARRAY && m_pFloats != NULL)
    {
        return m_pFloats->m_pArray;
    }
    return NULL;
}

// PC 0x00A2D370
CVirtualMachineStringArray* CVirtualMachineArray::GetStringArray()
{
    if (m_nType == VM_STACK_STRING_ARRAY && m_pStrings != NULL)
    {
        return m_pStrings->m_pArray;
    }
    return NULL;
}

// PC 0x00A2D390
CVirtualMachineResourceArray* CVirtualMachineArray::GetResourceArray()
{
    if (m_nType == VM_STACK_RESOURCE_ARRAY && m_pResources != NULL)
    {
        return m_pResources->m_pArray;
    }
    return NULL;
}

// PC 0x00A2D3B0
CVirtualMachineObjectArray* CVirtualMachineArray::GetObjectArray()
{
    if (m_nType == VM_STACK_OBJECT_ARRAY && m_pObjects != NULL)
    {
        return m_pObjects->m_pArray;
    }
    return NULL;
}

// PC 0x00A2D3D0
CVirtualMachineEngineStructureArray* CVirtualMachineArray::GetEngineStructureArray()
{
    if (m_pEngineStructures != NULL &&
        (m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST || m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 1 ||
         m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 2 || m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 3 ||
         m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 4 || m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 5 ||
         m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 6 || m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 7 ||
         m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST + 8 || m_nType == VM_STACK_ENGINE_STRUCTURE_ARRAY_LAST))
    {
        return m_pEngineStructures->m_pArray;
    }
    return NULL;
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
BOOL CVirtualMachine::StackPushVector(const Math::Vector3f& vValue)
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

// PC 0x00A2D9C0
void CVirtualMachine::Debugger(int* pnCurrentInstructionPointer)
{
    CVirtualMachineDebuggerInstance* pDebugger = new CVirtualMachineDebuggerInstance();
    pDebugger->m_pVMachine = this;
    pDebugger->m_pnInstructionPointer = pnCurrentInstructionPointer;
    if (pDebugger->SpawnDebugger() == TRUE)
    {
        while (pDebugger->DebuggerMainLoop() == TRUE)
        {
        }
        pDebugger->ShutDownDebugger();
    }
    pDebugger->m_pnInstructionPointer = NULL;
    pDebugger->m_pVMachine = NULL;
    delete pDebugger;
}

// PC 0x00A2DB10
void CVirtualMachineStackElement::SetValue(int nType, CVirtualMachineStackValue* pValue, CVirtualMachineStack* pStack)
{
    m_nType = nType;
    m_pStack = pStack;
    pStack->CopyValue(nType, pValue, &m_cValue);
}

// PC 0x00A2DB80
int CVirtualMachineArray::GetSize()
{
    switch (m_nType)
    {
    case VM_STACK_INTEGER_ARRAY:
        return GetIntegerArray()->size();
    case VM_STACK_FLOAT_ARRAY:
        return GetFloatArray()->size();
    case VM_STACK_OBJECT_ARRAY:
        return GetObjectArray()->size();
    case VM_STACK_STRING_ARRAY:
        return GetStringArray()->size();
    case VM_STACK_RESOURCE_ARRAY:
        return GetResourceArray()->size();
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
        return GetEngineStructureArray()->size();
    }
    return 0;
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

// PC 0x00A2E3E0
CVirtualMachineArray::CVirtualMachineArray(const CVirtualMachineIntegerArray& aIntegers)
{
    m_nType = VM_STACK_INTEGER_ARRAY;
    m_pIntegers = new CVirtualMachineArrayReference<CVirtualMachineIntegerArray>(new CVirtualMachineIntegerArray(aIntegers));
}

// PC 0x00A2E490
CVirtualMachineArray::CVirtualMachineArray(const CVirtualMachineObjectArray& aObjects)
{
    m_nType = VM_STACK_OBJECT_ARRAY;
    m_pObjects = new CVirtualMachineArrayReference<CVirtualMachineObjectArray>(new CVirtualMachineObjectArray(aObjects));
}

// PC 0x00A2E5B0
CVirtualMachineArray::CVirtualMachineArray(const CVirtualMachineStringArray& aStrings)
{
    m_nType = VM_STACK_STRING_ARRAY;
    m_pStrings = new CVirtualMachineArrayReference<CVirtualMachineStringArray>(new CVirtualMachineStringArray(aStrings));
}

// PC 0x00A2E660
CVirtualMachineArray::CVirtualMachineArray(int nEngineStructureType,
                                           const CVirtualMachineEngineStructureArray& aEngineStructures)
{
    m_nType = nEngineStructureType + VM_STACK_ENGINE_STRUCTURE_ARRAY_FIRST;
    m_pEngineStructures = new CVirtualMachineArrayReference<CVirtualMachineEngineStructureArray>(
        new CVirtualMachineEngineStructureArray(aEngineStructures));
}

// PC 0x00A2E830
CVirtualMachineArray::~CVirtualMachineArray()
{
    switch (m_nType)
    {
    case VM_STACK_INTEGER_ARRAY:
        delete m_pIntegers;
        break;
    case VM_STACK_FLOAT_ARRAY:
        delete m_pFloats;
        break;
    case VM_STACK_STRING_ARRAY:
        if (m_pStrings != NULL)
        {
            if (*m_pStrings->m_pnReferences == 1)
            {
                m_pStrings->m_pArray->DeleteAllPointers(false);
            }
            delete m_pStrings;
        }
        break;
    case VM_STACK_RESOURCE_ARRAY:
        if (m_pResources != NULL)
        {
            if (*m_pResources->m_pnReferences == 1)
            {
                m_pResources->m_pArray->DeleteAllPointers(false);
            }
            delete m_pResources;
        }
        break;
    case VM_STACK_OBJECT_ARRAY:
        delete m_pObjects;
        break;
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
        delete m_pEngineStructures;
        break;
    default:
        EC_LOG(EC::LogType_FW_Script, L"Unable to delete array!");
        break;
    }
}

// PC 0x00A2E920
CVirtualMachineArray::CVirtualMachineArray(int nType)
{
    m_nType = nType;
    m_pIntegers = NULL;
    switch (nType)
    {
    case VM_STACK_INTEGER_ARRAY:
        m_pIntegers = new CVirtualMachineArrayReference<CVirtualMachineIntegerArray>(new CVirtualMachineIntegerArray());
        break;
    case VM_STACK_FLOAT_ARRAY:
        m_pFloats = new CVirtualMachineArrayReference<CVirtualMachineFloatArray>(new CVirtualMachineFloatArray());
        break;
    case VM_STACK_STRING_ARRAY:
        m_pStrings = new CVirtualMachineArrayReference<CVirtualMachineStringArray>(new CVirtualMachineStringArray());
        break;
    case VM_STACK_OBJECT_ARRAY:
        m_pObjects = new CVirtualMachineArrayReference<CVirtualMachineObjectArray>(new CVirtualMachineObjectArray());
        break;
    case VM_STACK_RESOURCE_ARRAY:
        m_pResources = new CVirtualMachineArrayReference<CVirtualMachineResourceArray>(new CVirtualMachineResourceArray());
        break;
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
        m_pEngineStructures = new CVirtualMachineArrayReference<CVirtualMachineEngineStructureArray>(
            new CVirtualMachineEngineStructureArray());
        break;
    }
}

// PC 0x00A2EC20
BOOL CVirtualMachineStack::AssignLocationToArrayElement(int nSourceLocation, int nArrayLocation, unsigned int nIndex, int nElementSize)
{
    if (nSourceLocation < 0 || nArrayLocation < 0)
    {
        return TRUE;
    }

    CVirtualMachine* pVMachine = m_pVirtualMachine;
    if (pVMachine == NULL || nArrayLocation == m_nStackPointer)
    {
        return TRUE;
    }

    if (nIndex <= VM_MAX_ARRAY_INDEX)
    {
        CVirtualMachineArray* pArray = m_pValues[nArrayLocation].m_pArray;
        int nSourceType = m_pTypes[nSourceLocation];
        int nElementType = GetArrayElementType(m_pTypes[nArrayLocation]);
        if (nSourceType == nElementType)
        {
            switch (nElementType)
            {
            case VM_STACK_INTEGER:
            {
                CVirtualMachineIntegerArray* pIntegers = pArray->GetIntegerArray();
                if (pIntegers != NULL)
                {
                    if (nIndex >= pIntegers->GetCount())
                    {
                        pIntegers->SetSize(nIndex + 1);
                    }
                    (*pIntegers)[nIndex] = m_pValues[nSourceLocation].m_nInteger;
                }
                break;
            }
            case VM_STACK_FLOAT:
            {
                CVirtualMachineFloatArray* pFloats = pArray->GetFloatArray();
                if (pFloats != NULL)
                {
                    if (nIndex >= pFloats->GetCount())
                    {
                        pFloats->SetSize(nIndex + 1);
                    }
                    (*pFloats)[nIndex] = m_pValues[nSourceLocation].m_fFloat;
                }
                break;
            }
            case VM_STACK_OBJECT:
            {
                CVirtualMachineObjectArray* pObjects = pArray->GetObjectArray();
                if (pObjects != NULL)
                {
                    if (nIndex >= pObjects->GetCount())
                    {
                        pObjects->SetSize(nIndex + 1);
                    }
                    (*pObjects)[nIndex] = m_pValues[nSourceLocation].m_oidObject;
                }
                break;
            }
            case VM_STACK_STRING:
            {
                CVirtualMachineStringArray* pStrings = pArray->GetStringArray();
                ECString* pString = NULL;
                if (pStrings != NULL)
                {
                    pString = new ECString(*m_pValues[nSourceLocation].m_pString);
                    if (nIndex >= pStrings->GetCount())
                    {
                        pStrings->SetSize(nIndex + 1);
                    }
                    if ((*pStrings)[nIndex] != NULL)
                    {
                        delete (*pStrings)[nIndex];
                        (*pStrings)[nIndex] = NULL;
                    }
                    (*pStrings)[nIndex] = pString;
                }
                break;
            }
            case VM_STACK_RESOURCE:
            {
                CVirtualMachineResourceArray* pResources = pArray->GetResourceArray();
                if (pResources != NULL)
                {
                    CVirtualMachineResource* pResource = new CVirtualMachineResource(*m_pValues[nSourceLocation].m_pString);
                    if (nIndex >= pResources->GetCount())
                    {
                        pResources->SetSize(nIndex + 1);
                    }
                    if ((*pResources)[nIndex] != NULL)
                    {
                        delete (*pResources)[nIndex];
                        (*pResources)[nIndex] = NULL;
                    }
                    (*pResources)[nIndex] = pResource;
                }
                break;
            }
            case VM_STACK_ENGINE_STRUCTURE_FIRST:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 1:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 2:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 3:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 4:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 5:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 6:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 7:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 8:
            case VM_STACK_ENGINE_STRUCTURE_LAST:
            {
                CVirtualMachineEngineStructureArray* pEngineStructures = pArray->GetEngineStructureArray();
                if (pEngineStructures != NULL)
                {
                    void* pEngineStructure = pVMachine->m_pCmdImplementer->CopyGameDefinedStructure(
                        nElementType - VM_STACK_ENGINE_STRUCTURE_FIRST, m_pValues[nSourceLocation].m_pEngineStructure);
                    if (nIndex >= pEngineStructures->GetCount())
                    {
                        pEngineStructures->SetSize(nIndex + 1);
                    }
                    (*pEngineStructures)[nIndex] = pEngineStructure;
                }
                break;
            }
            }
        }
        return TRUE;
    }
    return FALSE;
}

// PC 0x00A2EFD0
CVirtualMachineCache::CVirtualMachineCache(const ECString& sFileExtension)
{
    m_sFileExtension = sFileExtension;
}

// PC 0x00A2F040
void CVirtualMachineCache::PrecacheFile(const ECString& sFileName)
{
    ECString sFile;
    sFile.Format(L"%ls%ls", sFileName.c_str(), m_sFileExtension.c_str());
    ResourceProxy cResource = WorldDatabase::RequestResource(sFile, WorldDatabase::s_nHighPriority);
    if (cResource.m_pResource != NULL)
    {
        m_aFiles.Add(cResource);
    }
}

// PC 0x00A2F130
void CVirtualMachineCache::ClearAllFiles()
{
    m_aFiles.DeleteAll(false);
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

// PC 0x00A2F1F0
CVirtualMachineCache::~CVirtualMachineCache()
{
    ClearAllFiles();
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
BOOL CVirtualMachine::StackPopVector(Math::Vector3f* pvValue)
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

// PC 0x0041CAF0 (one copy for every identical body)
CVirtualMachineStackElement::CVirtualMachineStackElement()
{
    m_nType = 0;
    m_cValue.m_nInteger = 0;
    m_pStack = NULL;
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

// PC 0x00A2F840
BOOL CVirtualMachineStack::AssignArrayElementToLocation(int nArrayLocation, int nDestinationLocation, unsigned int nIndex, int nElementSize)
{
    if (nArrayLocation < 0 || nDestinationLocation < 0 || m_pVirtualMachine == NULL)
    {
        return TRUE;
    }

    CVirtualMachineArray* pArray = m_pValues[nArrayLocation].m_pArray;
    int nElementType = GetArrayElementType(m_pTypes[nArrayLocation]);
    if (nDestinationLocation == m_nStackPointer)
    {
        AddToTopOfStack(nElementType);
    }
    ClearLocation(nDestinationLocation);
    InitializeLocation(nElementType, nDestinationLocation);
    int nType = m_pTypes[nDestinationLocation];

    if (nIndex <= VM_MAX_ARRAY_INDEX)
    {
        if (nType == nElementType)
        {
            switch (nType)
            {
            case VM_STACK_INTEGER:
            {
                CVirtualMachineIntegerArray* pIntegers = pArray->GetIntegerArray();
                if (pIntegers != NULL && nIndex < pIntegers->GetCount())
                {
                    m_pValues[nDestinationLocation].m_nInteger = (*pIntegers)[nIndex];
                }
                break;
            }
            case VM_STACK_FLOAT:
            {
                CVirtualMachineFloatArray* pFloats = pArray->GetFloatArray();
                if (pFloats != NULL && nIndex < pFloats->GetCount())
                {
                    m_pValues[nDestinationLocation].m_fFloat = (*pFloats)[nIndex];
                }
                break;
            }
            case VM_STACK_OBJECT:
            {
                CVirtualMachineObjectArray* pObjects = pArray->GetObjectArray();
                if (pObjects != NULL && nIndex < pObjects->GetCount())
                {
                    m_pValues[nDestinationLocation].m_oidObject = (*pObjects)[nIndex];
                }
                break;
            }
            case VM_STACK_STRING:
            {
                CVirtualMachineStringArray* pStrings = pArray->GetStringArray();
                if (pStrings != NULL && nIndex < pStrings->GetCount())
                {
                    m_pValues[nDestinationLocation].m_pString = new ECString(*(*pStrings)[nIndex]);
                }
                else
                {
                    m_pValues[nDestinationLocation].m_pString = new ECString("");
                }
                break;
            }
            case VM_STACK_RESOURCE:
            {
                CVirtualMachineResourceArray* pResources = pArray->GetResourceArray();
                if (pResources != NULL && nIndex < pResources->GetCount())
                {
                    m_pValues[nDestinationLocation].m_pString = new CVirtualMachineResource(*(*pResources)[nIndex]);
                }
                else
                {
                    m_pValues[nDestinationLocation].m_pString = new ECString("");
                }
                break;
            }
            case VM_STACK_ENGINE_STRUCTURE_FIRST:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 1:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 2:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 3:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 4:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 5:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 6:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 7:
            case VM_STACK_ENGINE_STRUCTURE_FIRST + 8:
            case VM_STACK_ENGINE_STRUCTURE_LAST:
            {
                CVirtualMachineEngineStructureArray* pEngineStructures = pArray->GetEngineStructureArray();
                if (pEngineStructures != NULL)
                {
                    void* pEngineStructure = NULL;
                    if (nIndex < pEngineStructures->GetCount())
                    {
                        pEngineStructure = m_pVirtualMachine->m_pCmdImplementer->CopyGameDefinedStructure(
                            nType - VM_STACK_ENGINE_STRUCTURE_FIRST, (*pEngineStructures)[nIndex]);
                    }
                    m_pValues[nDestinationLocation].m_pEngineStructure = pEngineStructure;
                }
                break;
            }
            }
        }
        return TRUE;
    }
    return FALSE;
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
    m_bProfileOpCodes = FALSE;
    m_pCache = new CVirtualMachineCache(sLanguageSource);
}

// PC 0x00A300A0
CVirtualMachine::~CVirtualMachine()
{
    for (int nScript = 0; nScript < VM_MAX_RECURSION_LEVEL; nScript++)
    {
        m_aScripts[nScript].DeleteScript();
    }

    if (m_pCache != NULL)
    {
        delete m_pCache;
        m_pCache = NULL;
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

// PC 0x00A301B0
int CVirtualMachine::ExecuteCode(int* pnInstructionPtr, char* pCode, int nCodeSize,
                                 CVirtualMachineDebuggingContext* pDebuggingContext)
{
    int nDebugLineNumber = 0;
    int nDebugInstructPtrLevel = 0;
    if (pDebuggingContext != NULL && pDebuggingContext->m_pDebuggerInstance != NULL &&
        (pDebuggingContext->m_bStepInto == TRUE || pDebuggingContext->m_bStepOver == TRUE))
    {
        nDebugLineNumber =
            pDebuggingContext->m_pDebuggerInstance->GenerateLineNumberFromInstructionPointer(*pnInstructionPtr, FALSE);
        nDebugInstructPtrLevel = m_nInstructPtrLevel;
    }

    for (;;)
    {
        if (*pnInstructionPtr == -1)
        {
            return 0;
        }

        if (pDebuggingContext != NULL &&
            (pDebuggingContext->m_bStepInto == TRUE || pDebuggingContext->m_bStepOver == TRUE))
        {
            int nLineNumber =
                pDebuggingContext->m_pDebuggerInstance->GenerateLineNumberFromInstructionPointer(*pnInstructionPtr, TRUE);
            if (nLineNumber != -1 && nDebugLineNumber != nLineNumber)
            {
                if (pDebuggingContext->m_bStepInto == TRUE)
                {
                    return 0;
                }
                if (pDebuggingContext->m_bStepOver == TRUE && nDebugInstructPtrLevel >= m_nInstructPtrLevel)
                {
                    return 0;
                }
            }
        }

        if (*pnInstructionPtr + 1 >= nCodeSize)
        {
            return VM_ERROR_IP_OUT_OF_CODE_SEGMENT;
        }
        if (++m_nInstructionCount >= VM_MAX_INSTRUCTIONS)
        {
            return VM_ERROR_TOO_MANY_INSTRUCTIONS;
        }

        int nOpCode = pCode[*pnInstructionPtr];
        int nAuxCode = pCode[*pnInstructionPtr + 1];
        if (m_bProfileOpCodes)
        {
            Utilities::GetTimeStamp();
        }

        switch (nOpCode)
        {
        case VM_CONST:
            if (nAuxCode == VM_STACK_INTEGER)
            {
                if (!StackPushInteger(VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2)))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
                *pnInstructionPtr += 6;
            }
            else if (nAuxCode == VM_STACK_OBJECT)
            {
                int nObject = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                unsigned long oidObject = VM_OBJECT_INVALID;
                if (nObject == 1)
                {
                    oidObject = VM_OBJECT_INVALID;
                }
                else if (nObject == 0 && m_abValidObjectRunScript[m_nRecursionLevel] == TRUE)
                {
                    oidObject = m_aoidObjectRunScript[m_nRecursionLevel];
                }
                if (!StackPushObject(oidObject))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
                *pnInstructionPtr += 6;
            }
            else if (nAuxCode == VM_STACK_FLOAT)
            {
                int nValue = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                if (!StackPushFloat(*(float*)&nValue))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
                *pnInstructionPtr += 6;
            }
            else if (nAuxCode == VM_STACK_STRING || nAuxCode == VM_STACK_RESOURCE)
            {
                int nLength = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2);
                m_aStringBuffer.Reserve(nLength + 1);
                if (m_aStringBuffer.GetSize() < (unsigned int)(nLength + 1))
                {
                    m_aStringBuffer.SetSize(nLength + 1);
                }
                int i;
                for (i = 0; i < nLength; i++)
                {
                    m_aStringBuffer[i] = pCode[*pnInstructionPtr + i + 4];
                }
                m_aStringBuffer[nLength] = 0;
                ECString sValue(&m_aStringBuffer[0]);
                BOOL bPushed;
                if (nAuxCode == VM_STACK_STRING)
                {
                    bPushed = StackPushString(sValue);
                }
                else
                {
                    bPushed = StackPushResource(sValue);
                }
                if (!bPushed)
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
                *pnInstructionPtr += i + 4;
            }
            else
            {
                return VM_ERROR_INVALID_AUX_CODE;
            }
            continue;
        case VM_MOVSP:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                m_cRunTimeStack.SetStackPointer(m_cRunTimeStack.m_nStackPointer - (-nOffset >> 2));
            }
            *pnInstructionPtr += 6;
            continue;
        case VM_CPDOWNSP:
        case VM_CPDOWNBP:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6);
                int nDestination = 0;
                if (nOpCode == VM_CPDOWNSP)
                {
                    nDestination = m_cRunTimeStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpCode == VM_CPDOWNBP)
                {
                    nDestination = m_cRunTimeStack.m_nBasePointer - (-nOffset >> 2);
                }
                nSize >>= 2;
                if (nDestination < 0)
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                for (int i = 0; i < nSize; i++)
                {
                    m_cRunTimeStack.AssignLocationToLocation(m_cRunTimeStack.m_nStackPointer - nSize + i,
                                                             nDestination + i);
                }
                *pnInstructionPtr += 8;
            }
            continue;
        case VM_CPDOWNSP_ARRAY:
        case VM_CPDOWNBP_ARRAY:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6);
                int nDestination = 0;
                if (nOpCode == VM_CPDOWNSP_ARRAY)
                {
                    nDestination = m_cRunTimeStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpCode == VM_CPDOWNBP_ARRAY)
                {
                    nDestination = m_cRunTimeStack.m_nBasePointer - (-nOffset >> 2);
                }
                nSize >>= 2;
                int nIndex;
                if (nDestination < 0 ||
                    m_cRunTimeStack.m_pTypes[m_cRunTimeStack.m_nStackPointer - 1] != VM_STACK_INTEGER ||
                    !StackPopInteger(&nIndex))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (!m_cRunTimeStack.AssignLocationToArrayElement(m_cRunTimeStack.m_nStackPointer - nSize, nDestination,
                                                                  nIndex, nSize))
                {
                    return VM_ERROR_ARRAY_ACCESS_OUT_OF_BOUNDS;
                }
                *pnInstructionPtr += 8;
            }
            continue;
        case VM_RSADD:
            if (nAuxCode == VM_STACK_INTEGER)
            {
                if (!StackPushInteger(0))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (nAuxCode == VM_STACK_FLOAT)
            {
                if (!StackPushFloat(0.0f))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (nAuxCode == VM_STACK_STRING)
            {
                ECString sValue(L"");
                if (!StackPushString(sValue))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (nAuxCode == VM_STACK_RESOURCE)
            {
                ECString sValue;
                if (!StackPushResource(sValue))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (nAuxCode == VM_STACK_OBJECT)
            {
                if (!StackPushObject(VM_OBJECT_INVALID))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (nAuxCode >= VM_STACK_ENGINE_STRUCTURE_FIRST && nAuxCode <= VM_STACK_ENGINE_STRUCTURE_LAST)
            {
                if (!StackPushEngineStructure(nAuxCode - VM_STACK_ENGINE_STRUCTURE_FIRST, NULL))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
            }
            else if (VM_IS_ARRAY_TYPE(nAuxCode))
            {
                if (!StackPushNewArray(nAuxCode))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
            }
            else
            {
                return VM_ERROR_INVALID_AUX_CODE;
            }
            *pnInstructionPtr += 2;
            continue;
        case VM_CPTOPSP:
        case VM_CPTOPBP:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6);
                int nSource = 0;
                if (nOpCode == VM_CPTOPSP)
                {
                    nSource = m_cRunTimeStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpCode == VM_CPTOPBP)
                {
                    nSource = m_cRunTimeStack.m_nBasePointer - (-nOffset >> 2);
                }
                nSize >>= 2;
                if (nSource < 0)
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                int nDestination = m_cRunTimeStack.m_nStackPointer;
                for (int i = 0; i < nSize; i++)
                {
                    m_cRunTimeStack.AssignLocationToLocation(nSource + i, nDestination + i);
                }
                *pnInstructionPtr += 8;
            }
            continue;
        case VM_CPTOPSP_ARRAY:
        case VM_CPTOPBP_ARRAY:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6);
                int nSource = 0;
                if (nOpCode == VM_CPTOPSP_ARRAY)
                {
                    nSource = m_cRunTimeStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpCode == VM_CPTOPBP_ARRAY)
                {
                    nSource = m_cRunTimeStack.m_nBasePointer - (-nOffset >> 2);
                }
                if (nSource < 0)
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                int nIndex;
                if (m_cRunTimeStack.m_pTypes[m_cRunTimeStack.m_nStackPointer - 1] != VM_STACK_INTEGER ||
                    !StackPopInteger(&nIndex))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (!m_cRunTimeStack.AssignArrayElementToLocation(nSource, m_cRunTimeStack.m_nStackPointer, nIndex,
                                                                  nSize >> 2))
                {
                    return VM_ERROR_ARRAY_ACCESS_OUT_OF_BOUNDS;
                }
                *pnInstructionPtr += 8;
            }
            continue;
        case VM_ACTION:
            {
                short nCommand = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2);
                unsigned char nArguments = pCode[*pnInstructionPtr + 4];
                if (m_pCmdImplementer == NULL)
                {
                    return VM_ERROR_COMMAND_IMPLEMENTER_NOT_SET;
                }
                int nReturn = m_pCmdImplementer->ExecuteCommand(nCommand, nArguments);
                if (nReturn < 0)
                {
                    return nReturn;
                }
                *pnInstructionPtr += 5;
                if (m_bDebugGUIRequired == TRUE)
                {
                    m_bDebugGUIRequired = FALSE;
                    if (pDebuggingContext != NULL)
                    {
                        return 0;
                    }
                    Debugger(pnInstructionPtr);
                }
            }
            continue;
        case VM_JZ:
            {
                int nValue;
                if (!StackPopInteger(&nValue))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nValue == 0)
                {
                    *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                }
                else
                {
                    *pnInstructionPtr += 6;
                }
            }
            continue;
        case VM_JMP:
            *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
            continue;
        case VM_RETN:
            if (!PopInstructionPtr(pnInstructionPtr))
            {
                return VM_ERROR_STACK_UNDERFLOW;
            }
            continue;
        case VM_JSR:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                *pnInstructionPtr += 6;
                if (!PushInstructionPtr(*pnInstructionPtr))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
                *pnInstructionPtr += nOffset - 6;
            }
            continue;
        case VM_EQUAL:
        case VM_NEQUAL:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER && nAuxCode != VM_OPERAND_FLOAT_FLOAT &&
                    nAuxCode != VM_OPERAND_OBJECT_OBJECT && nAuxCode != VM_OPERAND_STRING_STRING &&
                    nAuxCode != VM_OPERAND_STRUCTURE_STRUCTURE &&
                    !(nAuxCode >= VM_OPERAND_ENGINE_STRUCTURE_FIRST && nAuxCode <= VM_OPERAND_ENGINE_STRUCTURE_LAST))
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                short nSize = 4;
                if (nAuxCode == VM_OPERAND_STRUCTURE_STRUCTURE)
                {
                    nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2);
                }
                bool bEqual = true;
                int nTop = m_cRunTimeStack.GetStackPointer();
                if (nTop < (nSize >> 1))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                nSize >>= 2;
                for (int i = 0; bEqual == true && i < nSize; i++)
                {
                    --nTop;
                    int nType = m_cRunTimeStack.m_pTypes[nTop];
                    if (nType == VM_STACK_INTEGER)
                    {
                        bEqual = m_cRunTimeStack.m_pValues[nTop].m_nInteger ==
                                 m_cRunTimeStack.m_pValues[nTop - nSize].m_nInteger;
                    }
                    else if (nType == VM_STACK_FLOAT)
                    {
                        bEqual = m_cRunTimeStack.m_pValues[nTop].m_fFloat ==
                                 m_cRunTimeStack.m_pValues[nTop - nSize].m_fFloat;
                    }
                    else if (nType == VM_STACK_OBJECT)
                    {
                        bEqual = m_cRunTimeStack.m_pValues[nTop].m_oidObject ==
                                 m_cRunTimeStack.m_pValues[nTop - nSize].m_oidObject;
                    }
                    else if (nType == VM_STACK_STRING || nType == VM_STACK_RESOURCE)
                    {
                        bEqual = m_cRunTimeStack.m_pValues[nTop].m_pString->CompareNoCase(
                            *m_cRunTimeStack.m_pValues[nTop - nSize].m_pString);
                    }
                    else
                    {
                        if (nType < VM_STACK_ENGINE_STRUCTURE_FIRST || nType > VM_STACK_ENGINE_STRUCTURE_LAST)
                        {
                            return VM_ERROR_UNKNOWN_TYPE_ON_RUN_TIME_STACK;
                        }
                        int nStructure = nType - VM_STACK_ENGINE_STRUCTURE_FIRST;
                        void* pStructure = m_cRunTimeStack.m_pValues[nTop].m_pEngineStructure;
                        void* pOther = m_cRunTimeStack.m_pValues[nTop - nSize].m_pEngineStructure;
                        if (m_pCmdImplementer == NULL)
                        {
                            return VM_ERROR_COMMAND_IMPLEMENTER_NOT_SET;
                        }
                        bEqual = m_pCmdImplementer->GetEqualGameDefinedStructure(nStructure, pStructure, pOther) != 0;
                    }
                }
                m_cRunTimeStack.SetStackPointer(m_cRunTimeStack.GetStackPointer() - 2 * nSize);
                StackPushInteger(nOpCode == VM_EQUAL ? bEqual : !bEqual);
                if (nAuxCode == VM_OPERAND_STRUCTURE_STRUCTURE)
                {
                    *pnInstructionPtr += 4;
                }
                else
                {
                    *pnInstructionPtr += 2;
                }
            }
            continue;
        case VM_ADD:
            if (nAuxCode == VM_OPERAND_INTEGER_INTEGER)
            {
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(nRight + nLeft);
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_OPERAND_STRING_STRING)
            {
                ECString* psRight;
                ECString* psLeft;
                if (!StackPeekString(&psRight, 0) || !StackPeekString(&psLeft, 1))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                ECString sValue = *psLeft + *psRight;
                StackPopElements(2);
                StackPushString(sValue);
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_OPERAND_VECTOR_VECTOR)
            {
                Math::Vector3f vRight(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&vRight))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                Math::Vector3f vLeft(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&vLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushVector(vLeft + vRight);
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_OPERAND_INTEGER_FLOAT || nAuxCode == VM_OPERAND_FLOAT_INTEGER ||
                     nAuxCode == VM_OPERAND_FLOAT_FLOAT)
            {
                int nRight;
                float fRight;
                if (nAuxCode == VM_OPERAND_FLOAT_INTEGER)
                {
                    if (!StackPopInteger(&nRight))
                    {
                        return VM_ERROR_STACK_UNDERFLOW;
                    }
                    fRight = (float)nRight;
                }
                else if (!StackPopFloat(&fRight))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                int nLeft;
                float fLeft;
                if (nAuxCode == VM_OPERAND_INTEGER_FLOAT)
                {
                    if (!StackPopInteger(&nLeft))
                    {
                        return VM_ERROR_STACK_UNDERFLOW;
                    }
                    fLeft = (float)nLeft;
                }
                else if (!StackPopFloat(&fLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushFloat(fLeft + fRight);
                *pnInstructionPtr += 2;
            }
            else
            {
                return VM_ERROR_INVALID_AUX_CODE;
            }
            continue;
        case VM_LOGAND:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nLeft && nRight)
                {
                    StackPushInteger(TRUE);
                }
                else
                {
                    StackPushInteger(FALSE);
                }
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_LOGOR:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nLeft || nRight)
                {
                    StackPushInteger(TRUE);
                }
                else
                {
                    StackPushInteger(FALSE);
                }
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_SAVEBP:
            {
                int nBasePointer = m_cRunTimeStack.m_nStackPointer;
                StackPushInteger(m_cRunTimeStack.m_nBasePointer);
                m_cRunTimeStack.m_nBasePointer = nBasePointer;
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_RESTOREBP:
            {
                int nBasePointer;
                if (!StackPopInteger(&nBasePointer))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                m_cRunTimeStack.m_nBasePointer = nBasePointer;
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_INCOR:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(nRight | nLeft);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_EXCOR:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(nRight ^ nLeft);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_BOOLAND:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(nRight & nLeft);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_GEQ:
        case VM_GT:
        case VM_LT:
        case VM_LEQ:
            if (nAuxCode == VM_OPERAND_INTEGER_INTEGER)
            {
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if ((nOpCode == VM_GEQ && nLeft >= nRight) || (nOpCode == VM_LEQ && nLeft <= nRight) ||
                    (nOpCode == VM_GT && nLeft > nRight) || (nOpCode == VM_LT && nLeft < nRight))
                {
                    StackPushInteger(TRUE);
                }
                else
                {
                    StackPushInteger(FALSE);
                }
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_OPERAND_FLOAT_FLOAT)
            {
                float fRight;
                float fLeft;
                if (!StackPopFloat(&fRight) || !StackPopFloat(&fLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if ((nOpCode == VM_GEQ && fLeft >= fRight) || (nOpCode == VM_LEQ && fLeft <= fRight) ||
                    (nOpCode == VM_GT && fLeft > fRight) || (nOpCode == VM_LT && fLeft < fRight))
                {
                    StackPushInteger(TRUE);
                }
                else
                {
                    StackPushInteger(FALSE);
                }
                *pnInstructionPtr += 2;
            }
            else
            {
                return VM_ERROR_INVALID_AUX_CODE;
            }
            continue;
        case VM_SHLEFT:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(nLeft << nRight);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_SHRIGHT:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nLeft < 0)
                {
                    StackPushInteger(-(-nLeft >> nRight));
                }
                else
                {
                    StackPushInteger(nLeft >> nRight);
                }
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_USHRIGHT:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(nLeft >> nRight);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_SUB:
        case VM_MUL:
        case VM_DIV:
            if (nAuxCode == VM_OPERAND_INTEGER_INTEGER)
            {
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nOpCode == VM_SUB)
                {
                    StackPushInteger(nLeft - nRight);
                }
                else if (nOpCode == VM_MUL)
                {
                    StackPushInteger(nRight * nLeft);
                }
                else
                {
                    if (nRight == 0)
                    {
                        return VM_ERROR_DIVIDE_BY_ZERO;
                    }
                    StackPushInteger(nLeft / nRight);
                }
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_OPERAND_INTEGER_FLOAT || nAuxCode == VM_OPERAND_FLOAT_INTEGER ||
                     nAuxCode == VM_OPERAND_FLOAT_FLOAT)
            {
                int nRight;
                float fRight;
                if (nAuxCode == VM_OPERAND_FLOAT_INTEGER)
                {
                    if (!StackPopInteger(&nRight))
                    {
                        return VM_ERROR_STACK_UNDERFLOW;
                    }
                    fRight = (float)nRight;
                }
                else if (!StackPopFloat(&fRight))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                int nLeft;
                float fLeft;
                if (nAuxCode == VM_OPERAND_INTEGER_FLOAT)
                {
                    if (!StackPopInteger(&nLeft))
                    {
                        return VM_ERROR_STACK_UNDERFLOW;
                    }
                    fLeft = (float)nLeft;
                }
                else if (!StackPopFloat(&fLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nOpCode == VM_SUB)
                {
                    StackPushFloat(fLeft - fRight);
                }
                else if (nOpCode == VM_MUL)
                {
                    StackPushFloat(fLeft * fRight);
                }
                else
                {
                    if (fRight == 0.0f)
                    {
                        return VM_ERROR_DIVIDE_BY_ZERO;
                    }
                    StackPushFloat(fLeft / fRight);
                }
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_OPERAND_VECTOR_VECTOR)
            {
                Math::Vector3f vRight(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&vRight))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                Math::Vector3f vLeft(0.0f, 0.0f, 0.0f);
                if (!StackPopVector(&vLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nOpCode == VM_SUB)
                {
                    StackPushVector(vLeft - vRight);
                }
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_OPERAND_VECTOR_FLOAT || nAuxCode == VM_OPERAND_FLOAT_VECTOR)
            {
                float fValue = 0.0f;
                Math::Vector3f vValue(0.0f, 0.0f, 0.0f);
                if (nAuxCode == VM_OPERAND_VECTOR_FLOAT)
                {
                    if (!StackPopFloat(&fValue) || !StackPopVector(&vValue))
                    {
                        return VM_ERROR_STACK_UNDERFLOW;
                    }
                }
                else
                {
                    if (!StackPopVector(&vValue) || !StackPopFloat(&fValue))
                    {
                        return VM_ERROR_STACK_UNDERFLOW;
                    }
                }
                if (nOpCode == VM_MUL)
                {
                    StackPushVector(vValue * fValue);
                }
                else if (nOpCode == VM_DIV)
                {
                    if (fValue == 0.0f)
                    {
                        return VM_ERROR_DIVIDE_BY_ZERO;
                    }
                    StackPushVector(vValue / fValue);
                }
                *pnInstructionPtr += 2;
            }
            else
            {
                return VM_ERROR_INVALID_AUX_CODE;
            }
            continue;
        case VM_MOD:
            {
                if (nAuxCode != VM_OPERAND_INTEGER_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nRight;
                int nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nRight == 0)
                {
                    return VM_ERROR_DIVIDE_BY_ZERO;
                }
                StackPushInteger(nLeft % nRight);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_NEG:
            if (nAuxCode == VM_STACK_INTEGER)
            {
                int nValue;
                if (!StackPopInteger(&nValue))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(-nValue);
                *pnInstructionPtr += 2;
            }
            else if (nAuxCode == VM_STACK_FLOAT)
            {
                float fValue;
                if (!StackPopFloat(&fValue))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushFloat(-fValue);
                *pnInstructionPtr += 2;
            }
            else
            {
                return VM_ERROR_INVALID_AUX_CODE;
            }
            continue;
        case VM_COMP:
            {
                if (nAuxCode != VM_STACK_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nValue;
                if (!StackPopInteger(&nValue))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(~nValue);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_NOT:
            {
                if (nAuxCode != VM_STACK_INTEGER)
                {
                    return VM_ERROR_INVALID_AUX_CODE;
                }
                int nValue;
                if (!StackPopInteger(&nValue))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                StackPushInteger(nValue == 0);
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_STORE_STATEALL:
        case VM_STORE_STATEALL_ARRAY:
            m_nSecondaryInstructionPointer = *pnInstructionPtr + nAuxCode;
            m_nBaseStackSizeToSave = 0;
            m_nStackSizeToSave = 0;
        case VM_NOP:
            *pnInstructionPtr += 2;
            continue;
        case VM_STORE_STATE:
            {
                m_nSecondaryInstructionPointer = *pnInstructionPtr + nAuxCode;
                int nBaseStackSize = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                int nStackSize = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 6);
                m_nBaseStackSizeToSave = nBaseStackSize;
                m_nStackSizeToSave = nStackSize;
                *pnInstructionPtr += 10;
            }
            continue;
        case VM_JNZ:
            {
                int nValue;
                if (!StackPopInteger(&nValue))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nValue != 0)
                {
                    *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                }
                else
                {
                    *pnInstructionPtr += 6;
                }
            }
            continue;
        case VM_DESTRUCT:
            {
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2);
                short nOffset = VM_CODE_SHORT(pCode + *pnInstructionPtr + 4);
                short nSizeSaved = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6);
                nSize >>= 2;
                nOffset >>= 2;
                nSizeSaved >>= 2;
                int nTop = m_cRunTimeStack.GetStackPointer();
                if (nOffset + nSizeSaved < nSize)
                {
                    nTop = nTop - nSize + (nOffset + nSizeSaved);
                    m_cRunTimeStack.SetStackPointer(nTop);
                }
                if (nOffset > 0)
                {
                    for (int nLocation = nTop - nSizeSaved - nOffset; nLocation < nTop - nOffset; nLocation++)
                    {
                        m_cRunTimeStack.AssignLocationToLocation(nLocation + nOffset, nLocation);
                    }
                    m_cRunTimeStack.SetStackPointer(m_cRunTimeStack.GetStackPointer() - nOffset);
                }
                *pnInstructionPtr += 8;
            }
            continue;
        case VM_DECISP:
        case VM_INCISP:
        case VM_DECIBP:
        case VM_INCIBP:
            if (nAuxCode == VM_STACK_INTEGER)
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                int nLocation = 0;
                if (nOpCode == VM_INCISP || nOpCode == VM_DECISP)
                {
                    nLocation = m_cRunTimeStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpCode == VM_INCIBP || nOpCode == VM_DECIBP)
                {
                    nLocation = m_cRunTimeStack.m_nBasePointer - (-nOffset >> 2);
                }
                if (nLocation < 0)
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nOpCode == VM_INCISP || nOpCode == VM_INCIBP)
                {
                    m_cRunTimeStack.ModifyIntegerAtLocation(nLocation, 1);
                }
                else
                {
                    m_cRunTimeStack.ModifyIntegerAtLocation(nLocation, -1);
                }
            }
            *pnInstructionPtr += 6;
            continue;
        case VM_STORE_STATE_DELAYED:
            {
                float fDelay;
                CVirtualMachineScript* pScript;
                if (!StackPopFloat(&fDelay) || !StackPopCommand_Internal(&pScript))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (!m_pCmdImplementer->StoreDelayedCommand(pScript, fDelay))
                {
                    delete pScript;
                }
                else
                {
                    m_bValidateStack = false;
                }
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_STORE_STATE_TIMED:
            {
                int nTime;
                if (!StackPopInteger(&nTime))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                nTime += m_pCmdImplementer->GetCommandTimeSlice();
                if (!StackPushInteger(nTime))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
                CVirtualMachineScript* pScript;
                if (!StackPopCommand_Internal(&pScript))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                if (!m_pCmdImplementer->StoreTimedCommand(pScript, nTime))
                {
                    delete pScript;
                    return 0;
                }
                if (!m_pCmdImplementer->IsCommandTimeSliceUsed())
                {
                    if (!StackPushInteger(FALSE))
                    {
                        return VM_ERROR_STACK_OVERFLOW;
                    }
                    m_bValidateStack = false;
                }
                else
                {
                    delete pScript;
                    if (!StackPushInteger(TRUE))
                    {
                        return VM_ERROR_STACK_OVERFLOW;
                    }
                }
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_STORE_STATE_TIMEOUT:
            {
                int nValue;
                float fTimeout;
                if (!StackPopInteger(&nValue) || !StackPopFloat(&fTimeout))
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                m_pCmdImplementer->SetCommandTimeout((int)(fTimeout * 1000.0f));
                if (!StackPushInteger(nValue))
                {
                    return VM_ERROR_STACK_OVERFLOW;
                }
                *pnInstructionPtr += 2;
            }
            continue;
        case VM_HALT:
            return 0;
        default:
            return VM_ERROR_INVALID_OP_CODE;
        }
    }
    return 0;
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
    m_bProfileOpCodes = FALSE;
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
