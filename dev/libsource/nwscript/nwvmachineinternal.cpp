#include "nwscript.h"
#include "nwvmachineinternal.h"

#include <string.h>

#define NWVMACHINEINTERNAL_DEBUG 0

BOOL bEnableScriptTiming = FALSE;


#define VM_CODE_INTEGER(p) ((((p)[0] << 24) & 0xff000000) + (((p)[1] << 16) & 0x00ff0000) + \
    (((p)[2] << 8) & 0x0000ff00) + ((p)[3] & 0x000000ff))
#define VM_CODE_SHORT(p) ((short)((((p)[0] << 8) & 0xff00) + ((p)[1] & 0x00ff)))

// PC 0x0061D890 GOG 0x0061D860 Xbox 0x0016B430
void CVirtualMachineStack::AssignLocationToLocation(int nSource, int nDestination)
{
    CExoString* pSourceString;
    CExoString* pString;

    if (nSource >= 0 && nDestination >= 0 && m_pVirtualMachine != NULL)
    {
        if (nDestination == m_nStackPointer)
        {
            AddToTopOfStack(m_pTypes[nSource]);
        }

        if (m_pTypes[nSource] == VM_STACK_STRING)
        {
            delete m_pValues[nDestination].m_pString;
            pSourceString = m_pValues[nSource].m_pString;
            pString = new CExoString();
            *pString = *pSourceString;
            m_pValues[nDestination].m_pString = pString;
        }
        else if (m_pTypes[nSource] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                 m_pTypes[nSource] <= VM_STACK_ENGINE_STRUCTURE_LAST)
        {
            if (m_pValues[nDestination].m_pEngineStructure != NULL)
            {
                m_pVirtualMachine->m_pCommandImplementer->DestroyGameDefinedStructure(
                    m_pTypes[nSource] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nDestination].m_pEngineStructure);
            }
            m_pValues[nDestination].m_pEngineStructure =
                m_pVirtualMachine->m_pCommandImplementer->CopyGameDefinedStructure(
                    m_pTypes[nSource] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nSource].m_pEngineStructure);
        }
        else
        {
            m_pValues[nDestination] = m_pValues[nSource];
        }
        m_pTypes[nDestination] = m_pTypes[nSource];
    }
}
// PC 0x0061D9D0 GOG 0x0061D9A0 Xbox 0x0016B560
BOOL CVirtualMachineStack::SaveStack(CResGFF* pGFF, CResStruct* pStruct)
{
    if (NWVMACHINEINTERNAL_DEBUG)
    {
        EXOLOG("CVirtualMachineStack::SaveStack: stack pointer %d\n", GetStackPointer());
    }
    CResList cStackList;
    CResStruct cElement;

    pGFF->WriteFieldINT(pStruct, m_nBasePointer, "BasePointer");
    pGFF->WriteFieldINT(pStruct, m_nStackPointer, "StackPointer");
    pGFF->WriteFieldINT(pStruct, m_nTotalSize, "TotalSize");
    if (m_nTotalSize > 0)
    {
        pGFF->AddList(&cStackList, pStruct, "Stack");
        for (int nLocation = 0; nLocation < m_nStackPointer; nLocation++)
        {
            pGFF->AddListElement(&cElement, &cStackList, nLocation);
            pGFF->WriteFieldCHAR(&cElement, m_pTypes[nLocation], "Type");
            switch (m_pTypes[nLocation])
            {
            case VM_STACK_INTEGER:
                pGFF->WriteFieldINT(&cElement,
                    m_pValues[nLocation].m_nInteger, "Value");
                break;
            case VM_STACK_FLOAT:
                pGFF->WriteFieldFLOAT(&cElement,
                    m_pValues[nLocation].m_fFloat, "Value");
                break;
            case VM_STACK_STRING:
                pGFF->WriteFieldCExoString(&cElement,
                    *m_pValues[nLocation].m_pString, "Value");
                break;
            case VM_STACK_OBJECT:
                pGFF->WriteFieldDWORD(&cElement,
                    m_pValues[nLocation].m_oidObject, "Value");
                break;
            default:
                m_pVirtualMachine->m_pCommandImplementer->SaveGameDefinedStructure(
                    m_pTypes[nLocation] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nLocation].m_pEngineStructure, pGFF, &cElement);
                break;
            }
        }
    }

    return TRUE;
}
// PC 0x0061DB40 GOG 0x0061DB10 Xbox 0x0016B6D0
BOOL CVirtualMachineStack::LoadStack(CResGFF* pGFF, CResStruct* pStruct)
{
    if (NWVMACHINEINTERNAL_DEBUG)
    {
        EXOLOG("CVirtualMachineStack::LoadStack: saved %d\n", SaveStack(pGFF, pStruct));
    }
    CResList cStackList;
    CResStruct cElement;
    BOOL bSuccess;
    CExoString* pString;

    m_nBasePointer = pGFF->ReadFieldINT(pStruct, "BasePointer", bSuccess);
    m_nStackPointer = pGFF->ReadFieldINT(pStruct, "StackPointer", bSuccess);
    m_nTotalSize = pGFF->ReadFieldINT(pStruct, "TotalSize", bSuccess);
    if (m_nTotalSize > 0)
    {
        m_pTypes = new char[m_nTotalSize];
        m_pValues = new CVirtualMachineStackValue[m_nTotalSize];
        pGFF->GetList(&cStackList, pStruct, "Stack");
        for (int nLocation = 0; nLocation < m_nStackPointer; nLocation++)
        {
            pGFF->GetListElement(&cElement, &cStackList, nLocation);
            m_pTypes[nLocation] =
                pGFF->ReadFieldCHAR(&cElement, "Type", bSuccess);
            switch (m_pTypes[nLocation])
            {
            case VM_STACK_INTEGER:
                m_pValues[nLocation].m_nInteger =
                    pGFF->ReadFieldINT(&cElement, "Value", bSuccess);
                break;
            case VM_STACK_FLOAT:
                {
                    float fValue = pGFF->ReadFieldFLOAT(&cElement, "Value",
                                                        bSuccess);
                    memcpy(&m_pValues[nLocation].m_nInteger, &fValue,
                           sizeof(fValue));
                }
                break;
            case VM_STACK_STRING:
                pString = new CExoString();
                *pString = pGFF->ReadFieldCExoString(&cElement, "Value",
                                                     bSuccess);
                m_pValues[nLocation].m_pString = pString;
                break;
            case VM_STACK_OBJECT:
                m_pValues[nLocation].m_oidObject =
                    pGFF->ReadFieldDWORD(&cElement, "Value", bSuccess);
                break;
            default:
                m_pVirtualMachine->m_pCommandImplementer->LoadGameDefinedStructure(
                    m_pTypes[nLocation] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    &m_pValues[nLocation].m_pEngineStructure, pGFF, &cElement);
                break;
            }
        }
    }

    return TRUE;
}
// PC 0x0061DD90 GOG 0x0061DD60 Xbox 0x0016B900
void CVirtualMachineStack::ClearStack()
{
    if (NWVMACHINEINTERNAL_DEBUG)
    {
        EXOLOG("CVirtualMachineStack::ClearStack: base pointer %d\n", GetBasePointer());
    }

    if (m_pTypes != NULL && m_pValues != NULL)
    {
        for (int nLocation = m_nStackPointer - 1; nLocation >= 0; nLocation--)
        {
            if (m_pTypes[nLocation] == VM_STACK_STRING)
            {
                delete m_pValues[nLocation].m_pString;
            }
            else if (m_pTypes[nLocation] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                     m_pTypes[nLocation] <= VM_STACK_ENGINE_STRUCTURE_LAST)
            {
                m_pVirtualMachine->m_pCommandImplementer->DestroyGameDefinedStructure(
                    m_pTypes[nLocation] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nLocation].m_pEngineStructure);
            }

            m_pValues[nLocation].m_pEngineStructure = NULL;
        }
    }

    m_nBasePointer = 0;
    m_nStackPointer = 0;
    m_nTotalSize = 0;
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

// Dead code: not in the PC executable
void CVirtualMachineStack::InitializeStack()
{
    ClearStack();
}
// PC 0x0061D1F0 GOG 0x0061D1C0 Xbox 0x0016AD90
void CVirtualMachineStack::AddToTopOfStack(int nType)
{
    char* pTypes;

    if (m_nStackPointer == m_nTotalSize)
    {
        m_nTotalSize += VM_STACK_ALLOCATION_INCREMENT;
        CVirtualMachineStackValue* pValues = new CVirtualMachineStackValue[m_nTotalSize];
        pTypes = new char[m_nTotalSize];
        if (m_nStackPointer != 0)
        {
            memcpy(pValues, m_pValues,
                   sizeof(CVirtualMachineStackValue) * m_nStackPointer);
            memcpy(pTypes, m_pTypes, m_nStackPointer);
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
        m_pTypes[m_nStackPointer] = (char)nType;
        if (nType == VM_STACK_STRING)
        {
            m_pValues[m_nStackPointer++].m_pString = NULL;
        }
        else if (nType >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                 nType <= VM_STACK_ENGINE_STRUCTURE_LAST)
        {
            if (m_pVirtualMachine != NULL)
            {
                m_pValues[m_nStackPointer++].m_pEngineStructure = NULL;
            }
        }
        else if (nType == VM_STACK_INTEGER)
        {
            m_pValues[m_nStackPointer++].m_nInteger = 0;
        }
        else if (nType == VM_STACK_FLOAT)
        {
            CVirtualMachineStackValue cValue;
            cValue.m_fFloat = 0.0f;
            m_pValues[m_nStackPointer++] = cValue;
        }
        else if (nType == VM_STACK_OBJECT)
        {
            m_pValues[m_nStackPointer++].m_oidObject = OBJECT_INVALID;
        }
    }
}
// PC 0x0061D310 GOG 0x0061D2E0 Xbox 0x0016AEC0
void CVirtualMachineStack::ModifyIntegerAtLocation(int nLocation, int nValue)
{
    if (nLocation >= 0 && m_pVirtualMachine != NULL &&
        m_pTypes[nLocation] == VM_STACK_INTEGER)
    {
        m_pValues[nLocation].m_nInteger += nValue;
    }
}
// PC 0x0061D340 GOG 0x0061D310 Xbox 0x0016AF60
void CVirtualMachineInternal::InitializeScript(CVirtualMachineScript* pScript,
                                               char* pCode, int nCodeSize)
{
    char* pNewCode;

    pScript->m_bLoaded = FALSE;
    pScript->m_pStack = NULL;
    pScript->m_nStackSize = 0;
    pScript->m_nInstructionPtr = VM_NCS_CODE_START;
    pScript->m_nSecondaryPtr = 0;
    pScript->m_nCodeSize = nCodeSize;
#ifdef _XBOX
    pScript->m_pCode = pCode;
#else
    pNewCode = new char[nCodeSize];
    pScript->m_pCode = pNewCode;
    memcpy(pNewCode, pCode, nCodeSize);
    pScript->m_nCRC = 0;
#endif
}
// PC 0x0061D390 GOG 0x0061D360
inline CVirtualMachineScript::CVirtualMachineScript()
{
    m_sName = "";
    m_pStack = NULL;
    m_nStackSize = 0;
    m_nInstructionPtr = 0;
    m_nSecondaryPtr = 0;
    m_pCode = NULL;
    m_nCodeSize = 0;
    m_bLoaded = FALSE;
    m_nCRC = 0;
}
// PC 0x0061D400 GOG 0x0061D3D0 Xbox 0x0016AF90
BOOL CVirtualMachineInternal::PopInstructionPtr(int* pnInstructionPtr)
{
    if (--m_nReturnStackPointer < 0)
    {
        m_nReturnStackPointer = 0;
        return FALSE;
    }

    *pnInstructionPtr = m_anReturnStack[m_nReturnStackPointer];
    return TRUE;
}
// PC 0x0061D440 GOG 0x0061D410 Xbox 0x0016AFD0
BOOL CVirtualMachineInternal::PushInstructionPtr(int nInstructionPtr)
{
    m_anReturnStack[m_nReturnStackPointer] = nInstructionPtr;
    m_nReturnStackPointer++;
    return m_nReturnStackPointer < VM_MAX_INSTRUCTION_PTR_LEVEL;
}
// PC 0x0061D470 GOG 0x0061D440 Xbox 0x0016B000
BOOL CVirtualMachineInternal::GetRunScriptReturnValue(int* pnType,
                                                      void** ppValue)
{
    if (m_nReturnType != VM_STACK_INTEGER)
    {
        return FALSE;
    }

    *pnType = VM_STACK_INTEGER;
    *ppValue = (void*)m_nReturnValue;
    return TRUE;
}
// PC 0x0061D4A0 GOG 0x0061D470 Xbox 0x0016B030
BOOL CVirtualMachineInternal::StackPushInteger(int nValue)
{
    CVirtualMachineStack* pStack;

    pStack = &m_cStack;
    pStack->AddToTopOfStack(VM_STACK_INTEGER);
    m_cStack.m_pValues[m_cStack.m_nStackPointer - 1].m_nInteger = nValue;
    return TRUE;
}
// PC 0x0061D4D0 GOG 0x0061D4A0 Xbox 0x0016B060
BOOL CVirtualMachineInternal::StackPushFloat(float fValue)
{
    CVirtualMachineStack* pStack;
    int nStackPointer;

    pStack = &m_cStack;
    pStack->AddToTopOfStack(VM_STACK_FLOAT);
    nStackPointer = m_cStack.m_nStackPointer - 1;
    memcpy(&m_cStack.m_pValues[nStackPointer].m_nInteger, &fValue,
           sizeof(fValue));
    return TRUE;
}
// PC 0x0061D500 GOG 0x0061D4D0 Xbox 0x0016B090
BOOL CVirtualMachineInternal::StackPushVector(Vector vValue)
{
    float fValue;

    fValue = vValue.m_fX;
    StackPushFloat(fValue);
    fValue = vValue.m_fY;
    StackPushFloat(fValue);
    fValue = vValue.m_fZ;
    StackPushFloat(fValue);
    return TRUE;
}
// PC 0x0061D580 GOG 0x0061D550 Xbox 0x0016B120
BOOL CVirtualMachineInternal::StackPushString(const CExoString& sValue)
{
    CExoString* pString;

    pString = new CExoString(sValue.CStr());
    m_cStack.AddToTopOfStack(VM_STACK_STRING);
    m_cStack.m_pValues[m_cStack.m_nStackPointer - 1].m_pString = pString;
    return TRUE;
}
// PC 0x0061D610 GOG 0x0061D5E0 Xbox 0x0016B180
BOOL CVirtualMachineInternal::StackPushEngineStructure(int nType, void* pValue)
{
    void* pStructure;

    if (m_pCommandImplementer == NULL)
    {
        return FALSE;
    }

    pStructure = m_pCommandImplementer->CopyGameDefinedStructure(nType, pValue);
    m_cStack.AddToTopOfStack(nType + VM_STACK_ENGINE_STRUCTURE_FIRST);
    m_cStack.m_pValues[m_cStack.m_nStackPointer - 1].m_pEngineStructure =
        pStructure;
    return TRUE;
}
// PC 0x0061D660 GOG 0x0061D630 Xbox 0x0016B1E0
BOOL CVirtualMachineInternal::StackPushObject(OBJECT_ID nValue)
{
    CVirtualMachineStack* pStack;

    pStack = &m_cStack;
    pStack->AddToTopOfStack(VM_STACK_OBJECT);
    m_cStack.m_pValues[m_cStack.m_nStackPointer - 1].m_oidObject = nValue;
    return TRUE;
}
// PC 0x0061D690 GOG 0x0061D660 Xbox 0x0016B210
void CVirtualMachineInternal::SetCommandImplementer(
    CVirtualMachineCmdImplementer* pImplementer)
{
    m_pCommandImplementer = pImplementer;
    if (pImplementer != NULL)
    {
        pImplementer->InitializeCommands();
    }
}

// Dead code: not in the PC executable
int CVirtualMachineStack::GetBasePointer()
{
    return m_nBasePointer;
}

// Dead code: not in the PC executable
void CVirtualMachineStack::SetBasePointer(int nBasePointer)  // Xbox 0x00043AB0
{
    m_nBasePointer = nBasePointer;
}

// Dead code: not in the PC executable
int CVirtualMachineStack::GetStackPointer()
{
    return m_nStackPointer;
}
// PC 0x0061DE40 GOG 0x0061DE10 Xbox 0x0016B9B0
void CVirtualMachineStack::SetStackPointer(int nStackPointer)
{
    if (NWVMACHINEINTERNAL_DEBUG)
    {
        ClearStack();
    }

    if (nStackPointer < m_nStackPointer)
    {
        for (int nLocation = m_nStackPointer - 1; nLocation >= nStackPointer;
             nLocation--)
        {
            if (m_pTypes[nLocation] == VM_STACK_STRING)
            {
                if (m_pValues[nLocation].m_pString != NULL)
                {
                    delete m_pValues[nLocation].m_pString;
                }
            }
            else if (m_pTypes[nLocation] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                     m_pTypes[nLocation] <= VM_STACK_ENGINE_STRUCTURE_LAST)
            {
                m_pVirtualMachine->m_pCommandImplementer->DestroyGameDefinedStructure(
                    m_pTypes[nLocation] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nLocation].m_pEngineStructure);
            }
        }

        m_nStackPointer = nStackPointer;
    }
}
#ifndef _XBOX
int CVirtualMachineInternal::ReadScriptFile(CExoString* psScript)  // PC 0x0061DEB0 GOG 0x0061DE80
{
    char* pNCSData;
    unsigned long nNCSSize;
    char cVersion;
    char cRevision;
    int nVersion;

    m_nCurrentScript++;
    if (m_nCurrentScript >= VM_MAX_RECURSION_LEVEL)
    {
        m_nCurrentScript--;
        return VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION;
    }

#ifdef _XBOX
    int nResult = m_aVMFile[m_nCurrentScript].LoadFile(psScript, &pNCSData,
                                                       &nNCSSize);
    if (nResult < 0)
    {
        m_nCurrentScript--;
        return nResult;
    }
#else
    if (psScript == NULL)
    {
        CResRef cResRef("");

        SetResRef(cResRef, FALSE);
    }
    else
    {
        CResRef cResRef(*psScript);

        SetResRef(cResRef, FALSE);
    }
    if (m_pRes->Demand() == 0)
    {
        m_nCurrentScript--;
        return VM_ERROR_FILE_NOT_OPENED;
    }

    pNCSData = m_pRes->GetNCSDataPtr();
    nNCSSize = m_pRes->GetNCSSize();
#endif
    m_aScripts[m_nCurrentScript].m_sName = *psScript;
    if (pNCSData[0] != 'N' || pNCSData[1] != 'C' || pNCSData[2] != 'S' ||
        pNCSData[3] != ' ' || pNCSData[4] != 'V' || pNCSData[6] != '.')
    {
#ifdef _XBOX
        m_aVMFile[m_nCurrentScript].m_pRes->Release();
        m_nCurrentScript--;
#else
        m_nCurrentScript--;
        m_pRes->Release();
#endif
        return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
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

#ifdef _XBOX
    if (nVersion != 10)
    {
        m_aVMFile[m_nCurrentScript].m_pRes->Release();
        m_nCurrentScript--;
        return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
    }

    if (pNCSData[8] == 'B')
#else
    if (nVersion == 10 && pNCSData[8] == 'B')
#endif
    {
        InitializeScript(&m_aScripts[m_nCurrentScript],
                         pNCSData + VM_NCS_CODE_START,
                         nNCSSize - VM_NCS_CODE_START);
#ifndef _XBOX
        m_pRes->Release();
        {
            CResRef cResRef("");

            SetResRef(cResRef, FALSE);
        }
#endif
        return 0;
    }

#ifdef _XBOX
    m_aVMFile[m_nCurrentScript].m_pRes->Release();
    m_nCurrentScript--;
#else
    m_nCurrentScript--;
    m_pRes->Release();
#endif
    return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
}
#endif
int CVirtualMachineInternal::SetUpScriptSituation(  // PC 0x0061E030 GOG 0x0061E000 Xbox 0x0016BB50
    CVirtualMachineScript* pScript)
{
    BOOL bLoaded;
    int nResult;

    bLoaded = pScript->m_bLoaded;
    if (pScript->m_pCode == NULL)
    {
        nResult = ReadScriptFile(&pScript->m_sName);
        if (nResult != 0)
        {
            return nResult;
        }

        bLoaded = FALSE;
    }
    else
    {
        m_nCurrentScript++;
        if (m_nCurrentScript >= VM_MAX_RECURSION_LEVEL)
        {
            m_nCurrentScript--;
            return VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION;
        }
    }

    m_aScripts[m_nCurrentScript].m_bLoaded = bLoaded;
    m_aScripts[m_nCurrentScript].m_sName = pScript->m_sName;
    m_aScripts[m_nCurrentScript].m_pStack = pScript->m_pStack;
    m_aScripts[m_nCurrentScript].m_nStackSize = pScript->m_nStackSize;
    m_aScripts[m_nCurrentScript].m_nInstructionPtr =
        pScript->m_nInstructionPtr;
    m_aScripts[m_nCurrentScript].m_nSecondaryPtr = pScript->m_nSecondaryPtr;
    m_aScripts[m_nCurrentScript].m_nCRC = pScript->m_nCRC;
    if (pScript->m_pCode != NULL)
    {
        m_aScripts[m_nCurrentScript].m_pCode = pScript->m_pCode;
        m_aScripts[m_nCurrentScript].m_nCodeSize = pScript->m_nCodeSize;
    }

    pScript->m_pStack = NULL;
    pScript->m_pCode = NULL;
    return 0;
}
// PC 0x0061E110 GOG 0x0061E0E0 Xbox 0x0016BC50
BOOL CVirtualMachineInternal::StackPopInteger(int* pnValue)
{
    int nStackPointer;

    nStackPointer = m_cStack.m_nStackPointer;
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (m_cStack.m_pTypes[nStackPointer] != VM_STACK_INTEGER)
    {
        return FALSE;
    }

    *pnValue = m_cStack.m_pValues[nStackPointer].m_nInteger;
    m_cStack.SetStackPointer(nStackPointer);
    return TRUE;
}
// PC 0x0061E160 GOG 0x0061E130 Xbox 0x0016BCA0
BOOL CVirtualMachineInternal::StackPopFloat(float* pfValue)
{
    int nStackPointer;

    nStackPointer = m_cStack.m_nStackPointer;
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (m_cStack.m_pTypes[nStackPointer] != VM_STACK_FLOAT)
    {
        return FALSE;
    }

    *pfValue = m_cStack.m_pValues[nStackPointer].m_fFloat;
    m_cStack.SetStackPointer(nStackPointer);
    return TRUE;
}
// PC 0x0061E1B0 GOG 0x0061E180 Xbox 0x0016BCF0
BOOL CVirtualMachineInternal::StackPopVector(Vector* pvValue)
{
    float fValue;
    BOOL bResult;
    int nStackPointer;

    nStackPointer = m_cStack.m_nStackPointer;
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (m_cStack.m_pTypes[nStackPointer] != VM_STACK_FLOAT)
    {
        return FALSE;
    }

    fValue = m_cStack.m_pValues[nStackPointer].m_fFloat;
    m_cStack.SetStackPointer(nStackPointer);
    pvValue->m_fZ = fValue;
    bResult = StackPopFloat(&fValue);
    if (bResult == TRUE)
    {
        pvValue->m_fY = fValue;
        bResult = StackPopFloat(&fValue);
        if (bResult == TRUE)
        {
            pvValue->m_fX = fValue;
        }
    }

    return bResult;
}
// PC 0x0061E230 GOG 0x0061E200 Xbox 0x0016BD80
BOOL CVirtualMachineInternal::StackPopString(CExoString* psValue)
{
    int nStackPointer;

    nStackPointer = m_cStack.m_nStackPointer;
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (m_cStack.m_pTypes[nStackPointer] != VM_STACK_STRING)
    {
        return FALSE;
    }

    *psValue = *m_cStack.m_pValues[nStackPointer].m_pString;
    m_cStack.SetStackPointer(nStackPointer);
    return TRUE;
}
// PC 0x0061E280 GOG 0x0061E250 Xbox 0x0016BDD0
BOOL CVirtualMachineInternal::StackPopEngineStructure(int nType, void** ppValue)
{
    CVirtualMachineStack* pStack;
    void* pStructure;
    int nStackPointer;

    pStack = &m_cStack;
    nStackPointer = pStack->m_nStackPointer;
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (m_cStack.m_pTypes[nStackPointer] !=
        nType + VM_STACK_ENGINE_STRUCTURE_FIRST)
    {
        return FALSE;
    }

    pStructure = m_cStack.m_pValues[nStackPointer].m_pEngineStructure;
    if (m_pCommandImplementer == NULL)
    {
        return FALSE;
    }

    *ppValue = m_pCommandImplementer->CopyGameDefinedStructure(nType, pStructure);
    pStack->SetStackPointer(nStackPointer);
    return TRUE;
}
// PC 0x0061E2F0 GOG 0x0061E2C0 Xbox 0x0016BE40
BOOL CVirtualMachineInternal::StackPopObject(OBJECT_ID* pnValue)
{
    int nStackPointer;

    nStackPointer = m_cStack.m_nStackPointer;
    if (nStackPointer <= 0)
    {
        return FALSE;
    }

    nStackPointer--;
    if (m_cStack.m_pTypes[nStackPointer] != VM_STACK_OBJECT)
    {
        return FALSE;
    }

    *pnValue = m_cStack.m_pValues[nStackPointer].m_nInteger;
    m_cStack.SetStackPointer(nStackPointer);
    return TRUE;
}
#ifndef _XBOX
BOOL CVirtualMachineInternal::LoadScriptSituation(  // PC 0x0061E340 GOG 0x0061E310
    CVirtualMachineScript** ppScript, CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct cStackStruct;

    *ppScript = new CVirtualMachineScript;
    (*ppScript)->m_nCodeSize =
        pGFF->ReadFieldINT(pStruct, "CodeSize", bSuccess);
    if ((*ppScript)->m_nCodeSize != 0)
    {
        (*ppScript)->m_pCode = new char[(*ppScript)->m_nCodeSize];
    }
    else
    {
        (*ppScript)->m_pCode = NULL;
    }

    pGFF->ReadFieldVOID(pStruct, (*ppScript)->m_pCode,
                       (*ppScript)->m_nCodeSize, "Code", bSuccess);
    (*ppScript)->m_nCRC =
        pGFF->ReadFieldDWORD(pStruct, "CRC", bSuccess);
    if (!bSuccess)
    {
        (*ppScript)->m_nCRC = 0;
    }

    (*ppScript)->m_bLoaded = TRUE;
    (*ppScript)->m_nInstructionPtr =
        pGFF->ReadFieldINT(pStruct, "InstructionPtr", bSuccess);
    (*ppScript)->m_nSecondaryPtr =
        pGFF->ReadFieldINT(pStruct, "SecondaryPtr", bSuccess);
    (*ppScript)->m_sName =
        pGFF->ReadFieldCExoString(pStruct, "Name", bSuccess);
    (*ppScript)->m_nStackSize =
        pGFF->ReadFieldINT(pStruct, "StackSize", bSuccess);
    pGFF->GetStructFromStruct(&cStackStruct, pStruct, "Stack");
    (*ppScript)->m_pStack = new CVirtualMachineStack;
    (*ppScript)->m_pStack->m_pVirtualMachine = this;
    (*ppScript)->m_pStack->LoadStack(pGFF, &cStackStruct);
    return TRUE;
}
#endif
inline CVirtualMachineStack::~CVirtualMachineStack()  // PC 0x0061E530 GOG 0x0061E500
{
    ClearStack();
}
// PC 0x0061E540 GOG 0x0061E510 Xbox 0x0016C030
void CVirtualMachineStack::CopyFromStack(CVirtualMachineStack* pStack,
                                        int nStackSize, int nBaseSize)
{
    int nLocation;
    int nSource;
    CExoString* pSourceString;
    CExoString* pStackSourceString;
    CExoString* pString;

    ClearStack();
    delete[] m_pTypes;
    delete[] m_pValues;
    m_pTypes = NULL;
    m_pValues = NULL;
    m_nTotalSize = 0;
    m_nBasePointer = 0;
    m_nStackPointer = 0;

    nStackSize >>= 2;
    nBaseSize >>= 2;
    if (nStackSize == 0 && nBaseSize == 0)
    {
        nStackSize = pStack->m_nStackPointer - pStack->m_nBasePointer;
        nBaseSize = pStack->m_nBasePointer;
    }

    if (nBaseSize > VM_STACK_MAX_COPY_ENTRIES)
        nBaseSize = VM_STACK_MAX_COPY_ENTRIES;
    else if (nBaseSize < 0)
        nBaseSize = 0;
    if (pStack->m_nBasePointer < nBaseSize)
        nBaseSize = pStack->m_nBasePointer;

    if (nStackSize > VM_STACK_MAX_COPY_ENTRIES)
        nStackSize = VM_STACK_MAX_COPY_ENTRIES;
    else if (nStackSize < 0)
        nStackSize = 0;
    if (pStack->m_nBasePointer < nBaseSize)
        nBaseSize = pStack->m_nBasePointer;

    int nAllocated = nStackSize + nBaseSize;
    if (nAllocated != 0)
    {
        nAllocated += VM_STACK_COPY_INCREMENT;
        m_pTypes = new char[nAllocated];
        m_pValues = new CVirtualMachineStackValue[nAllocated];
        m_nStackPointer = nStackSize + nBaseSize;
        m_nTotalSize = nAllocated;
        m_nBasePointer = nBaseSize;
        memcpy(m_pTypes + nBaseSize,
               pStack->m_pTypes + pStack->m_nStackPointer - nStackSize,
               nStackSize);
        memcpy(m_pTypes,
               pStack->m_pTypes + pStack->m_nBasePointer - nBaseSize,
               nBaseSize);

        for (nLocation = 0; nLocation < nBaseSize; nLocation++)
        {
            nSource = pStack->m_nBasePointer - nBaseSize + nLocation;
            if (m_pTypes[nLocation] == VM_STACK_STRING)
            {
                pSourceString = pStack->m_pValues[nSource].m_pString;
                pString = new CExoString();
                *pString = *pSourceString;
                m_pValues[nLocation].m_pString = pString;
            }
            else if (m_pTypes[nLocation] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                     m_pTypes[nLocation] <= VM_STACK_ENGINE_STRUCTURE_LAST)
            {
                m_pValues[nLocation].m_pEngineStructure =
                    m_pVirtualMachine->m_pCommandImplementer->CopyGameDefinedStructure(
                        pStack->m_pTypes[nSource] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                        pStack->m_pValues[nSource].m_pEngineStructure);
            }
            else
            {
                m_pValues[nLocation] = pStack->m_pValues[nSource];
            }
        }

        for (nLocation = 0; nLocation < nStackSize; nLocation++)
        {
            nSource = pStack->m_nStackPointer - nStackSize + nLocation;
            if (m_pTypes[m_nBasePointer + nLocation] == VM_STACK_STRING)
            {
                pStackSourceString = pStack->m_pValues[nSource].m_pString;
                pString = new CExoString();
                *pString = *pStackSourceString;
                m_pValues[m_nBasePointer + nLocation].m_pString = pString;
            }
            else if (m_pTypes[m_nBasePointer + nLocation] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                     m_pTypes[m_nBasePointer + nLocation] <= VM_STACK_ENGINE_STRUCTURE_LAST)
            {
                m_pValues[m_nBasePointer + nLocation].m_pEngineStructure =
                    m_pVirtualMachine->m_pCommandImplementer->CopyGameDefinedStructure(
                        pStack->m_pTypes[nSource] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                        pStack->m_pValues[nSource].m_pEngineStructure);
            }
            else
            {
                m_pValues[m_nBasePointer + nLocation] = pStack->m_pValues[nSource];
            }
        }
    }
}
// PC 0x0061E820 GOG 0x0061E7F0 Xbox 0x0016C2C0
int CVirtualMachineInternal::ExecuteCode(int* pnInstructionPtr, char* pCode,
                                         int nCodeSize)
{
    for (;;)
    {
        if (*pnInstructionPtr == -1)
        {
            break;
        }
        if (*pnInstructionPtr + 1 >= nCodeSize)
        {
            return VM_ERROR_IP_OUT_OF_CODE_SEGMENT;
        }
        if (++m_nInstructionCount >= VM_MAX_EXECUTED_INSTRUCTIONS)
        {
            return VM_ERROR_TOO_MANY_INSTRUCTIONS;
        }
        char* pInstruction = pCode + *pnInstructionPtr;
        unsigned char nOpcode = pInstruction[0];
        unsigned char nType = pInstruction[1];

        switch (nOpcode)
        {
        case VM_CPDOWNSP:
        case VM_CPDOWNBP:
            {
                int nOffset = VM_CODE_INTEGER(pInstruction + 2);
                short nSize = VM_CODE_SHORT(pInstruction + 6);
                int nDestination;
                if (nOpcode == VM_CPDOWNSP)
                {
                    nDestination = m_cStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpcode == VM_CPDOWNBP)
                {
                    nDestination = m_cStack.m_nBasePointer - (-nOffset >> 2);
                }
                nSize >>= 2;
                if (nDestination < 0)
                {
                    return VM_ERROR_STACK_UNDERFLOW;
                }
                for (int i = 0; i < nSize; i++)
                {
                    m_cStack.AssignLocationToLocation(
                        m_cStack.m_nStackPointer + i - nSize, nDestination + i);
                }
                *pnInstructionPtr += 8;
            }
            break;
        case VM_RSADD:
            if (nType == VM_STACK_INTEGER)
            {
                if (!StackPushInteger(0)) return VM_ERROR_STACK_OVERFLOW;
            }
            else if (nType == VM_STACK_FLOAT)
            {
                if (!StackPushFloat(0.0f)) return VM_ERROR_STACK_OVERFLOW;
            }
            else if (nType == VM_STACK_STRING)
            {
                CExoString sValue("");
                if (!StackPushString(sValue)) return VM_ERROR_STACK_OVERFLOW;
            }
            else if (nType == VM_STACK_OBJECT)
            {
                if (!StackPushObject(OBJECT_INVALID)) return VM_ERROR_STACK_OVERFLOW;
            }
            else
            {
                if (nType < VM_STACK_ENGINE_STRUCTURE_FIRST || nType > VM_STACK_ENGINE_STRUCTURE_LAST)
                    return VM_ERROR_INVALID_AUX_CODE;
                if (!StackPushEngineStructure(nType - VM_STACK_ENGINE_STRUCTURE_FIRST, NULL))
                    return VM_ERROR_STACK_OVERFLOW;
            }
            *pnInstructionPtr += 2;
            break;
        case VM_CPTOPSP:
        case VM_CPTOPBP:
            {
                int nOffset = VM_CODE_INTEGER(pInstruction + 2);
                short nSize = VM_CODE_SHORT(pInstruction + 6);
                int nSource;
                if (nOpcode == VM_CPTOPSP)
                {
                    nSource = m_cStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpcode == VM_CPTOPBP)
                {
                    nSource = m_cStack.m_nBasePointer - (-nOffset >> 2);
                }
                nSize >>= 2;
                if (nSource < 0) return VM_ERROR_STACK_UNDERFLOW;
                int nDestination = m_cStack.m_nStackPointer;
                for (int i = 0; i < nSize; i++)
                {
                    m_cStack.AssignLocationToLocation(nSource + i, nDestination + i);
                }
                *pnInstructionPtr += 8;
            }
            break;
        case VM_CONST:
            if (nType == VM_STACK_INTEGER)
            {
                int nValue = VM_CODE_INTEGER(pInstruction + 2);
                if (!StackPushInteger(nValue)) return VM_ERROR_STACK_OVERFLOW;
                *pnInstructionPtr += 6;
            }
            else if (nType == VM_STACK_OBJECT)
            {
                int nObject = VM_CODE_INTEGER(pInstruction + 2);
                OBJECT_ID oidObject = OBJECT_INVALID;
                if (nObject == 1)
                {
                    oidObject = OBJECT_INVALID;
                }
                else if (nObject == 0 &&
                         m_abValidObjectRunScript[m_nCurrentScript] == TRUE)
                {
                    oidObject = m_aoidObjectRunScript[m_nCurrentScript];
                }
                if (!StackPushObject(oidObject)) return VM_ERROR_STACK_OVERFLOW;
                *pnInstructionPtr += 6;
            }
            else if (nType == VM_STACK_FLOAT)
            {
                CVirtualMachineStackValue cValue;
                cValue.m_nInteger = VM_CODE_INTEGER(pInstruction + 2);
                if (!StackPushFloat(cValue.m_fFloat)) return VM_ERROR_STACK_OVERFLOW;
                *pnInstructionPtr += 6;
            }
            else if (nType == VM_STACK_STRING)
            {
                int i = 0;
                CExoString sValue;
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2);
                char* sText = new char[nSize + 1];
                for (i = 0; i < nSize; i++)
                {
                    sText[i] = pCode[*pnInstructionPtr + i + 4];
                }
                sText[nSize] = 0;
                sValue.Format("%s", sText);
                delete[] sText;
                if (!StackPushString(sValue)) return VM_ERROR_STACK_OVERFLOW;
                *pnInstructionPtr += i + 4;
            }
            else
            {
                return VM_ERROR_INVALID_AUX_CODE;
            }
            break;
        case VM_ACTION:
            {
                short nCommand = VM_CODE_SHORT(pInstruction + 2);
                unsigned char nArguments = pInstruction[4];
                if (!m_pCommandImplementer) return VM_ERROR_COMMAND_IMPLEMENTER_NOT_SET;
                int nResult = m_pCommandImplementer->ExecuteCommand(nCommand, nArguments);
                if (nResult < 0) return nResult;
                *pnInstructionPtr += 5;
            }
            break;
        case VM_LOGAND:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nLeft && nRight) StackPushInteger(TRUE);
                else StackPushInteger(FALSE);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_LOGOR:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nLeft || nRight) StackPushInteger(TRUE);
                else StackPushInteger(FALSE);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_INCOR:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(nRight | nLeft);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_EXCOR:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(nRight ^ nLeft);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_BOOLAND:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(nRight & nLeft);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_EQUAL:
        case VM_NEQUAL:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER && nType != VM_OPERAND_FLOAT_FLOAT &&
                    nType != VM_OPERAND_OBJECT_OBJECT && nType != VM_OPERAND_STRING_STRING &&
                    nType != VM_OPERAND_STRUCTURE_STRUCTURE &&
                    (nType < VM_OPERAND_ENGINE_STRUCTURE_FIRST || nType > VM_OPERAND_ENGINE_STRUCTURE_LAST))
                    return VM_ERROR_INVALID_AUX_CODE;
                short nSize = 4;
                if (nType == VM_OPERAND_STRUCTURE_STRUCTURE)
                {
                    nSize = VM_CODE_SHORT(pInstruction + 2);
                }
                int nTop = m_cStack.m_nStackPointer;
                BOOL bEqual = TRUE;
                if (nTop < (nSize >> 1)) return VM_ERROR_STACK_UNDERFLOW;
                nSize >>= 2;
                for (int i = 0; i < nSize; i++)
                {
                    nTop--;
                    int nValueType = m_cStack.m_pTypes[nTop];
                    if (nValueType == VM_STACK_INTEGER || nValueType == VM_STACK_FLOAT ||
                        nValueType == VM_STACK_OBJECT)
                    {
                        if (m_cStack.m_pValues[nTop].m_nInteger !=
                            m_cStack.m_pValues[nTop - nSize].m_nInteger) bEqual = FALSE;
                    }
                    else if (nValueType == VM_STACK_STRING)
                    {
                        CExoString* pRight = m_cStack.m_pValues[nTop].m_pString;
                        CExoString* pLeft = m_cStack.m_pValues[nTop - nSize].m_pString;
                        if (!pRight->CompareNoCase(*pLeft)) bEqual = FALSE;
                    }
                    else
                    {
                        if (nValueType < VM_STACK_ENGINE_STRUCTURE_FIRST || nValueType > VM_STACK_ENGINE_STRUCTURE_LAST)
                            return VM_ERROR_UNKNOWN_TYPE_ON_RUN_TIME_STACK;
                        void* pRight = m_cStack.m_pValues[nTop].m_pEngineStructure;
                        void* pLeft = m_cStack.m_pValues[nTop - nSize].m_pEngineStructure;
                        if (!m_pCommandImplementer) return VM_ERROR_COMMAND_IMPLEMENTER_NOT_SET;
                        if (!m_pCommandImplementer->GetEqualGameDefinedStructure(
                            nValueType - VM_STACK_ENGINE_STRUCTURE_FIRST, pRight, pLeft)) bEqual = FALSE;
                    }
                }
                m_cStack.SetStackPointer(m_cStack.m_nStackPointer - 2 * nSize);
                StackPushInteger(nOpcode == VM_EQUAL ? bEqual : !bEqual);
                if (nType == VM_OPERAND_STRUCTURE_STRUCTURE) *pnInstructionPtr += 4;
                else *pnInstructionPtr += 2;
            }
            break;
        case VM_GEQ:
        case VM_GT:
        case VM_LT:
        case VM_LEQ:
            {
                if (nType == VM_OPERAND_INTEGER_INTEGER)
                {
                    int nRight, nLeft;
                    if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                    if ((nOpcode == VM_GEQ && nLeft >= nRight) ||
                        (nOpcode == VM_LEQ && nLeft <= nRight) ||
                        (nOpcode == VM_GT && nLeft > nRight) ||
                        (nOpcode == VM_LT && nLeft < nRight))
                    {
                        StackPushInteger(TRUE);
                    }
                    else
                    {
                        StackPushInteger(FALSE);
                    }
                }
                else if (nType == VM_OPERAND_FLOAT_FLOAT)
                {
                    float fRight, fLeft;
                    if (!StackPopFloat(&fRight) || !StackPopFloat(&fLeft)) return VM_ERROR_STACK_UNDERFLOW;
                    if ((nOpcode == VM_GEQ && fLeft >= fRight) ||
                        (nOpcode == VM_LEQ && fLeft <= fRight) ||
                        (nOpcode == VM_GT && fLeft > fRight) ||
                        (nOpcode == VM_LT && fLeft < fRight))
                    {
                        StackPushInteger(TRUE);
                    }
                    else
                    {
                        StackPushInteger(FALSE);
                    }
                }
                else return VM_ERROR_INVALID_AUX_CODE;
                *pnInstructionPtr += 2;
            }
            break;
        case VM_SHLEFT:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(nLeft << nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_SHRIGHT:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nLeft < 0)
                    StackPushInteger(-(-nLeft >> nRight));
                else
                    StackPushInteger(nLeft >> nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_USHRIGHT:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(nLeft >> nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_ADD:
        case VM_SUB:
        case VM_MUL:
        case VM_DIV:
            if (nType == VM_OPERAND_INTEGER_INTEGER)
            {
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nOpcode == VM_ADD)
                {
                    StackPushInteger(nRight + nLeft);
                }
                else if (nOpcode == VM_SUB)
                {
                    StackPushInteger(nLeft - nRight);
                }
                else if (nOpcode == VM_MUL)
                {
                    StackPushInteger(nRight * nLeft);
                }
                else
                {
                    if (nRight == 0) return VM_ERROR_DIVIDE_BY_ZERO;
                    StackPushInteger(nLeft / nRight);
                }
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_INTEGER_FLOAT || nType == VM_OPERAND_FLOAT_INTEGER ||
                     nType == VM_OPERAND_FLOAT_FLOAT)
            {
                float fRight, fLeft;
                if (nType == VM_OPERAND_FLOAT_INTEGER)
                {
                    int nRight;
                    if (!StackPopInteger(&nRight)) return VM_ERROR_STACK_UNDERFLOW;
                    fRight = (float)nRight;
                }
                else if (!StackPopFloat(&fRight)) return VM_ERROR_STACK_UNDERFLOW;
                if (nType == VM_OPERAND_INTEGER_FLOAT)
                {
                    int nLeft;
                    if (!StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                    fLeft = (float)nLeft;
                }
                else if (!StackPopFloat(&fLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nOpcode == VM_ADD)
                {
                    StackPushFloat(fLeft + fRight);
                }
                else if (nOpcode == VM_SUB)
                {
                    StackPushFloat(fLeft - fRight);
                }
                else if (nOpcode == VM_MUL)
                {
                    StackPushFloat(fLeft * fRight);
                }
                else
                {
                    if (fRight == 0.0) return VM_ERROR_DIVIDE_BY_ZERO;
                    StackPushFloat(fLeft / fRight);
                }
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_STRING_STRING)
            {
                CExoString sRight;
                if (!StackPopString(&sRight)) return VM_ERROR_STACK_UNDERFLOW;
                CExoString sLeft;
                if (!StackPopString(&sLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nOpcode == VM_ADD) StackPushString(sLeft + sRight);
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_VECTOR_VECTOR)
            {
                Vector vRight;
                if (!StackPopVector(&vRight)) return VM_ERROR_STACK_UNDERFLOW;
                Vector vLeft;
                if (!StackPopVector(&vLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nOpcode == VM_ADD) StackPushVector(vLeft + vRight);
                else if (nOpcode == VM_SUB) StackPushVector(vLeft - vRight);
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_VECTOR_FLOAT || nType == VM_OPERAND_FLOAT_VECTOR)
            {
                Vector vValue;
                float fValue;
                if (nType == VM_OPERAND_VECTOR_FLOAT)
                {
                    if (!StackPopFloat(&fValue) || !StackPopVector(&vValue)) return VM_ERROR_STACK_UNDERFLOW;
                }
                else if (nType == VM_OPERAND_FLOAT_VECTOR)
                {
                    if (!StackPopVector(&vValue) || !StackPopFloat(&fValue)) return VM_ERROR_STACK_UNDERFLOW;
                }
                if (nOpcode == VM_MUL) StackPushVector(vValue * fValue);
                else if (nOpcode == VM_DIV)
                {
                    if (fValue == 0.0) return VM_ERROR_DIVIDE_BY_ZERO;
                    StackPushVector(vValue / fValue);
                }
                *pnInstructionPtr += 2;
            }
            else return VM_ERROR_INVALID_AUX_CODE;
            break;
        case VM_MOD:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_UNDERFLOW;
                if (nRight == 0) return VM_ERROR_DIVIDE_BY_ZERO;
                StackPushInteger(nLeft % nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_NEG:
            if (nType == VM_STACK_INTEGER)
            {
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(-nValue);
            }
            else if (nType == VM_STACK_FLOAT)
            {
                float fValue;
                if (!StackPopFloat(&fValue)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushFloat(-fValue);
            }
            else return VM_ERROR_INVALID_AUX_CODE;
            *pnInstructionPtr += 2;
            break;
        case VM_COMP:
            {
                if (nType != VM_STACK_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(~nValue);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_NOT:
            {
                if (nType != VM_STACK_INTEGER) return VM_ERROR_INVALID_AUX_CODE;
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_UNDERFLOW;
                StackPushInteger(nValue == 0);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_MOVSP:
            {
                int nOffset = VM_CODE_INTEGER(pInstruction + 2);
                m_cStack.SetStackPointer(m_cStack.m_nStackPointer - (-nOffset >> 2));
                *pnInstructionPtr += 6;
            }
            break;
        case VM_STORE_STATEALL:
            m_nSavedInstructionPtr = *pnInstructionPtr + nType;
            m_nSavedStackSize = 0;
            m_nSavedStackPointer = 0;
            *pnInstructionPtr += 2;
            break;
        case VM_STORE_STATE:
            {
                m_nSavedInstructionPtr = *pnInstructionPtr + nType;
                char* pOperands = pCode + *pnInstructionPtr;
                int nLow = 0;
                int nStackPointer = VM_CODE_INTEGER(pOperands + 6);
                int nStackSize = ((pOperands[2] << 24) & 0xff000000) + ((pOperands[3] << 16) & 0x00ff0000) +
                    ((pOperands[4] << 8) & 0x0000ff00);
                nLow = pOperands[5];
                if (nLow < 0) nLow &= 0x000000ff;
                else nLow &= 0x000000ff;
                m_nSavedStackSize = nStackSize + nLow;
                m_nSavedStackPointer = nStackPointer;
                *pnInstructionPtr += 10;
            }
            break;
        case VM_JZ:
            {
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_UNDERFLOW;
                if (nValue == 0)
                {
                    *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                }
                else *pnInstructionPtr += 6;
            }
            break;
        case VM_JNZ:
            {
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_UNDERFLOW;
                if (nValue != 0)
                {
                    *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                }
                else *pnInstructionPtr += 6;
            }
            break;
        case VM_JMP:
            *pnInstructionPtr += VM_CODE_INTEGER(pInstruction + 2);
            break;
        case VM_JSR:
            {
                int nOffset = VM_CODE_INTEGER(pInstruction + 2);
                *pnInstructionPtr += 6;
                if (!PushInstructionPtr(*pnInstructionPtr)) return VM_ERROR_STACK_OVERFLOW;
                *pnInstructionPtr += nOffset - 6;
            }
            break;
        case VM_RETN:
            if (!PopInstructionPtr(pnInstructionPtr)) return VM_ERROR_STACK_UNDERFLOW;
            break;
        case VM_DESTRUCT:
            {
                short nSize = VM_CODE_SHORT(pInstruction + 2) >> 2;
                short nOffset = VM_CODE_SHORT(pInstruction + 4) >> 2;
                short nSavedSize = VM_CODE_SHORT(pInstruction + 6) >> 2;
                int nTop = m_cStack.m_nStackPointer;
                if (nOffset + nSavedSize < nSize)
                {
                    nTop += nOffset - nSize + nSavedSize;
                    m_cStack.SetStackPointer(nTop);
                }
                for (int nLocation = nTop - nOffset - nSavedSize;
                     nLocation < nTop - nOffset; nLocation++)
                {
                    m_cStack.AssignLocationToLocation(nLocation + nOffset, nLocation);
                }
                if (nOffset > 0)
                    m_cStack.SetStackPointer(m_cStack.m_nStackPointer - nOffset);
                *pnInstructionPtr += 8;
            }
            break;
        case VM_DECISP:
        case VM_INCISP:
        case VM_DECIBP:
        case VM_INCIBP:
            if (nType == VM_STACK_INTEGER)
            {
                int nOffset = VM_CODE_INTEGER(pInstruction + 2);
                int nLocation;
                if (nOpcode == VM_INCISP || nOpcode == VM_DECISP)
                {
                    nLocation = m_cStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpcode == VM_INCIBP || nOpcode == VM_DECIBP)
                {
                    nLocation = m_cStack.m_nBasePointer - (-nOffset >> 2);
                }
                if (nLocation < 0) return VM_ERROR_STACK_UNDERFLOW;
                if (nOpcode == VM_INCISP || nOpcode == VM_INCIBP)
                {
                    m_cStack.ModifyIntegerAtLocation(nLocation, 1);
                }
                else
                {
                    m_cStack.ModifyIntegerAtLocation(nLocation, -1);
                }
            }
            *pnInstructionPtr += 6;
            break;
        case VM_SAVEBP:
            {
                int nStackPointer = m_cStack.m_nStackPointer;
                StackPushInteger(m_cStack.m_nBasePointer);
                m_cStack.m_nBasePointer = nStackPointer;
                *pnInstructionPtr += 2;
            }
            break;
        case VM_RESTOREBP:
            {
                int nBasePointer;
                if (!StackPopInteger(&nBasePointer)) return VM_ERROR_STACK_UNDERFLOW;
                m_cStack.m_nBasePointer = nBasePointer;
                *pnInstructionPtr += 2;
            }
            break;
        default:
            return VM_ERROR_INVALID_OP_CODE;
        }
    }
    return 0;
}
// PC 0x0061FEC0 GOG 0x0061FE90 Xbox 0x0016D9A0
int CVirtualMachineInternal::RunScriptFile(int nStartInstructionPtr)
{
    int nStackPointer;
    int nReturnStackPointer;
    int nReturn;

    nStackPointer = m_cStack.m_nStackPointer;
    nReturnStackPointer = m_nReturnStackPointer;
    m_nReturnType = 0;
    m_nReturnValue = 0;
    PushInstructionPtr(-1);

    {
        int nInstructionPtr = nStartInstructionPtr;

        nReturn = ExecuteCode(&nInstructionPtr,
                              m_aScripts[m_nCurrentScript].m_pCode,
                              m_aScripts[m_nCurrentScript].m_nCodeSize);
    }
    if (nReturn < 0 || nReturnStackPointer != m_nReturnStackPointer)
    {
        CExoString sScriptName(m_aScripts[m_nCurrentScript].m_sName.CStr());

        m_pCommandImplementer->ReportError(sScriptName, -nReturn);
        if (m_cStack.m_nStackPointer > nStackPointer)
        {
            m_cStack.SetStackPointer(nStackPointer);
        }
        else
        {
            m_cStack.m_nStackPointer = nStackPointer;
        }
        m_nReturnStackPointer = nReturnStackPointer;
    }

    return nReturn;
}
#ifndef _XBOX
BOOL CVirtualMachineInternal::StackPopCommand(CVirtualMachineScript** ppCommand)  // PC 0x0061FFD0 GOG 0x0061FFA0
{
    *ppCommand = new CVirtualMachineScript();
    if (!m_aScripts[m_nCurrentScript].m_bLoaded)
    {
        (*ppCommand)->m_nCodeSize = 0;
        (*ppCommand)->m_pCode = NULL;
    }
    else
    {
        (*ppCommand)->m_nCodeSize = m_aScripts[m_nCurrentScript].m_nCodeSize;
        (*ppCommand)->m_pCode =
            new char[m_aScripts[m_nCurrentScript].m_nCodeSize];
        memcpy((*ppCommand)->m_pCode, m_aScripts[m_nCurrentScript].m_pCode,
               m_aScripts[m_nCurrentScript].m_nCodeSize);
    }

    (*ppCommand)->m_nCRC = m_aScripts[m_nCurrentScript].m_nCRC;
    (*ppCommand)->m_bLoaded = m_aScripts[m_nCurrentScript].m_bLoaded;
    (*ppCommand)->m_nSecondaryPtr = 0;
    (*ppCommand)->m_nInstructionPtr = m_nSavedInstructionPtr;
    (*ppCommand)->m_nStackSize = m_cStack.m_nStackPointer;
    (*ppCommand)->m_pStack = new CVirtualMachineStack;
    (*ppCommand)->m_pStack->m_pVirtualMachine = this;
    (*ppCommand)->m_pStack->CopyFromStack(&m_cStack, m_nSavedStackPointer,
                                          m_nSavedStackSize);
    (*ppCommand)->m_sName = m_aScripts[m_nCurrentScript].m_sName;
    return TRUE;
}
#endif
BOOL CVirtualMachineInternal::RunScript(CExoString* psScript,  // PC 0x00620220 GOG 0x006201F0 Xbox 0x0016DBF0
                                        OBJECT_ID nObjectId,
                                        BOOL bValidObjectRunScript)
{
    int nStackPointer;
    int nResult;

    if (psScript == NULL || psScript->IsEmpty() == TRUE)
    {
        return FALSE;
    }

    if (m_nCurrentScript == -1)
    {
        m_cStack.ClearStack();
        m_cStack.m_pVirtualMachine = this;
        m_nInstructionCount = 0;
        m_nReturnStackPointer = 0;
    }

    if (ReadScriptFile(psScript) == 0)
    {
#ifdef _XBOX
        m_aScripts[m_nCurrentScript].m_nCRC = ComputeCRC(
            m_aScripts[m_nCurrentScript].m_pCode,
            m_aScripts[m_nCurrentScript].m_nCodeSize);
#else
        m_aScripts[m_nCurrentScript].m_nCRC = 0;
#endif
        m_abValidObjectRunScript[m_nCurrentScript] = bValidObjectRunScript;
        m_aoidObjectRunScript[m_nCurrentScript] = nObjectId;
        if (m_pCommandImplementer != NULL)
        {
            m_pCommandImplementer->RunScriptCallback(*psScript);
            m_pCommandImplementer->m_nCommandContext =
                m_abValidObjectRunScript[m_nCurrentScript];
            m_pCommandImplementer->m_oidObject =
                m_aoidObjectRunScript[m_nCurrentScript];
        }

        nStackPointer = m_cStack.m_nStackPointer;
        nResult = RunScriptFile(0);
        DeleteScript(&m_aScripts[m_nCurrentScript]);
#ifdef _XBOX
        m_aVMFile[m_nCurrentScript].m_pRes->Release();
#endif
        m_nCurrentScript--;
        if (m_nCurrentScript != -1 && m_pCommandImplementer != NULL)
        {
            m_pCommandImplementer->m_nCommandContext =
                m_abValidObjectRunScript[m_nCurrentScript];
            m_pCommandImplementer->m_oidObject =
                m_aoidObjectRunScript[m_nCurrentScript];
        }

        if (nResult == 0)
        {
            if (m_nCurrentScript != -1)
            {
                psScript->CStr();
            }

            if (m_cStack.m_nStackPointer == nStackPointer + 1)
            {
                if (m_cStack.m_pTypes[nStackPointer] == VM_STACK_INTEGER)
                {
                    m_nReturnType = VM_STACK_INTEGER;
                    m_nReturnValue =
                        m_cStack.m_pValues[nStackPointer].m_nInteger;
                }

                m_cStack.SetStackPointer(nStackPointer);
                if (m_nCurrentScript == -1)
                {
                    m_cStack.ClearStack();
                }
                return TRUE;
            }
            else if (m_cStack.m_nStackPointer == nStackPointer)
            {
                if (m_nCurrentScript == -1)
                {
                    m_cStack.ClearStack();
                }
                return TRUE;
            }
            else
            {
                m_cStack.SetStackPointer(nStackPointer);
                if (m_nCurrentScript == -1)
                {
                    m_cStack.ClearStack();
                }
                return FALSE;
            }
        }

        if (m_nCurrentScript != -1)
        {
            psScript->CStr();
        }
        return FALSE;
    }

    if (m_nCurrentScript != -1)
    {
        psScript->CStr();
    }
    return FALSE;
}
#ifndef _XBOX
BOOL CVirtualMachineInternal::SaveScriptSituation(  // PC 0x006203F0 GOG 0x006203C0
    CVirtualMachineScript* pScript, CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct cStack;

    if (pScript->m_pCode != NULL && pScript->m_nCodeSize != 0)
    {
        pGFF->WriteFieldINT(pStruct, pScript->m_nCodeSize, "CodeSize");
        pGFF->WriteFieldVOID(pStruct, pScript->m_pCode,
                             pScript->m_nCodeSize, "Code");
    }
    else
    {
        if (ReadScriptFile(&pScript->m_sName) == 0)
        {
            pGFF->WriteFieldINT(pStruct,
                m_aScripts[m_nCurrentScript].m_nCodeSize, "CodeSize");
            pGFF->WriteFieldVOID(pStruct,
                m_aScripts[m_nCurrentScript].m_pCode,
                m_aScripts[m_nCurrentScript].m_nCodeSize, "Code");
            DeleteScript(&m_aScripts[m_nCurrentScript]);
            m_nCurrentScript--;
        }
        else
        {
            pGFF->WriteFieldINT(pStruct, 0, "CodeSize");
        }
    }

    pScript->m_nCRC = 0;
    pGFF->WriteFieldDWORD(pStruct, 0, "CRC");
    pGFF->WriteFieldINT(pStruct, pScript->m_nInstructionPtr,
                        "InstructionPtr");
    pGFF->WriteFieldINT(pStruct, pScript->m_nSecondaryPtr, "SecondaryPtr");
    pGFF->WriteFieldCExoString(pStruct, pScript->m_sName, "Name");
    pGFF->WriteFieldINT(pStruct, pScript->m_nStackSize, "StackSize");
    pGFF->AddStructToStruct(&cStack, pStruct, "Stack", 0);
    pScript->m_pStack->SaveStack(pGFF, &cStack);
    return TRUE;
}
#endif
BOOL CVirtualMachineInternal::DeleteScript(CVirtualMachineScript* pScript)  // PC 0x00620140 GOG 0x00620110 Xbox 0x0016DBB0
{
    CVirtualMachineStack* pStack;

    pStack = pScript->m_pStack;
    if (pScript->m_pStack != NULL)
    {
        delete pStack;
        pScript->m_pStack = NULL;
    }

#ifndef _XBOX
    if (pScript->m_pCode != NULL)
    {
        delete pScript->m_pCode;
        pScript->m_pCode = NULL;
    }
#endif

    pScript->m_nStackSize = 0;
    pScript->m_nInstructionPtr = VM_NCS_CODE_START;
    pScript->m_nSecondaryPtr = 0;
    pScript->m_nCodeSize = 0;
    pScript->m_nCRC = 0;

    return TRUE;
}
#ifndef _XBOX
BOOL CVirtualMachineInternal::RunScriptSituation(  // PC 0x00620720 GOG 0x006206F0
    CVirtualMachineScript* pScript, OBJECT_ID nObjectId,
    BOOL bOneInstruction)
{
    int nResult;

    m_cStack.ClearStack();
    m_cStack.m_nStackPointer = pScript->m_pStack->m_nStackPointer;
    m_cStack.m_nTotalSize = pScript->m_pStack->m_nTotalSize;
    m_cStack.m_pVirtualMachine = this;
    m_cStack.CopyFromStack(pScript->m_pStack, 0, 0);
    if (pScript->m_pStack != NULL)
    {
        delete pScript->m_pStack;
        pScript->m_pStack = NULL;
    }

    m_nReturnStackPointer = 0;
    m_nInstructionCount = 0;
    if (SetUpScriptSituation(pScript) == 0)
    {
        if (m_aScripts[m_nCurrentScript].m_nCRC == 0)
        {
            m_abValidObjectRunScript[m_nCurrentScript] = bOneInstruction;
            m_aoidObjectRunScript[m_nCurrentScript] = nObjectId;
            if (m_pCommandImplementer != NULL)
            {
                m_pCommandImplementer->m_nCommandContext =
                    m_abValidObjectRunScript[m_nCurrentScript];
                m_pCommandImplementer->m_oidObject =
                    m_aoidObjectRunScript[m_nCurrentScript];
            }

            nResult = RunScriptFile(pScript->m_nInstructionPtr);
            DeleteScript(&m_aScripts[m_nCurrentScript]);
            m_nCurrentScript--;
            delete pScript;
            return nResult == 0;
        }

        DeleteScript(&m_aScripts[m_nCurrentScript]);
        m_nCurrentScript--;
    }

    delete pScript;
    return FALSE;
}
#endif
void CVirtualMachineInternal::DeleteScriptSituation(  // PC 0x00620530 GOG 0x00620500 Xbox 0x0016E1A0
    CVirtualMachineScript* pScript)
{
    delete pScript;
}
// PC 0x00620550 GOG 0x00620520 Xbox 0x0016DFB0
CVirtualMachineInternal::CVirtualMachineInternal()
{
    m_nCurrentScript = -1;
    m_pCommandImplementer = NULL;
    m_cStack.ClearStack();
    m_cStack.m_pVirtualMachine = this;
#ifdef _XBOX
    InitializeCRCTable();
#endif
}
// PC 0x00620600 GOG 0x006205D0 Xbox 0x0016E0A0
CVirtualMachineInternal::~CVirtualMachineInternal()
{
    for (int nScript = 0; nScript < VM_MAX_RECURSION_LEVEL; nScript++)
    {
        DeleteScript(&m_aScripts[nScript]);
    }
}

#ifdef _XBOX

void CVirtualMachineInternal::InitializeCRCTable()  // Xbox 0x0016AEF0
{
    unsigned long nCRC;
    int nBit;

    for (unsigned long nValue = 0; nValue <= 255; nValue++)
    {
        nCRC = nValue;
        for (nBit = 8; nBit != 0; nBit--)
        {
            if (nCRC & 1)
            {
                nCRC = (nCRC >> 1) ^ 0xEDB88320;
            }
            else
            {
                nCRC >>= 1;
            }
        }
        m_aCRCTable[nValue] = nCRC;
    }
}


unsigned long CVirtualMachineInternal::ComputeCRC(char* pData, unsigned long nSize)  // Xbox 0x0016AF30
{
    unsigned long* pWords = (unsigned long*)pData;
    unsigned long nWords = nSize >> 2;
    unsigned long nCRC = 0;
    for (; nWords != 0; nWords--)
    {
        nCRC += *pWords;
        nCRC ^= nCRC >> 8;
        pWords++;
    }
    return nCRC;
}


int CVirtualMachineFile::LoadFile(CExoString* psFileName, char** ppData, unsigned long* pnSize)  // Xbox 0x0016B3B0
{
    if (psFileName == NULL)
    {
        CResRef cResRef("");
        SetResRef(cResRef, FALSE);
    }
    else
    {
        CResRef cResRef(*psFileName);
        SetResRef(cResRef, FALSE);
    }
    if (!m_pRes->Demand())
    {
        return VM_ERROR_FILE_NOT_OPENED;
    }
    *ppData = m_pRes->GetNCSDataPtr();
    *pnSize = m_pRes->GetNCSSize();
    return 0;
}
#endif

#ifdef _XBOX
void AurPostString(char* szString, int nColumn, int nRow, float fDuration);


int CVirtualMachineInternal::ReadScriptFile(CExoString* psScript)  // Xbox 0x0016BA20
{
    char* pNCSData;
    unsigned long nNCSSize;
    char cVersion;
    char cRevision;
    int nVersion;

    m_nCurrentScript++;
    if (m_nCurrentScript >= VM_MAX_RECURSION_LEVEL)
    {
        m_nCurrentScript--;
        return VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION;
    }

    int nResult = m_aVMFile[m_nCurrentScript].LoadFile(psScript, &pNCSData,
                                                       &nNCSSize);
    if (nResult < 0)
    {
        m_nCurrentScript--;
        return nResult;
    }

    m_aScripts[m_nCurrentScript].m_sName = *psScript;
    if (pNCSData[0] == 'N' && pNCSData[1] == 'C' && pNCSData[2] == 'S' &&
        pNCSData[3] == ' ' && pNCSData[4] == 'V' && pNCSData[6] == '.')
    {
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

        if (nVersion != 10)
        {
            m_aVMFile[m_nCurrentScript].m_pRes->Release();
            m_nCurrentScript--;
            return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
        }

        if (pNCSData[8] != 'B')
        {
            m_aVMFile[m_nCurrentScript].m_pRes->Release();
            m_nCurrentScript--;
            return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
        }

        pNCSData += VM_NCS_CODE_START;
        nNCSSize -= VM_NCS_CODE_START;
        InitializeScript(&m_aScripts[m_nCurrentScript], pNCSData, nNCSSize);
        return 0;
    }

    m_aVMFile[m_nCurrentScript].m_pRes->Release();
    m_nCurrentScript--;
    return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
}


BOOL CVirtualMachineInternal::LoadScriptSituation(  // Xbox 0x0016BE90
    CVirtualMachineScript** ppScript, CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct cStackStruct;

    *ppScript = new CVirtualMachineScript;
    (*ppScript)->m_nCodeSize = 0;
    (*ppScript)->m_pCode = NULL;
    (*ppScript)->m_nCRC =
        pGFF->ReadFieldDWORD(pStruct, "CRC", bSuccess);
    (*ppScript)->m_bLoaded = TRUE;
    (*ppScript)->m_nInstructionPtr =
        pGFF->ReadFieldINT(pStruct, "InstructionPtr", bSuccess);
    (*ppScript)->m_nSecondaryPtr =
        pGFF->ReadFieldINT(pStruct, "SecondaryPtr", bSuccess);
    (*ppScript)->m_sName =
        pGFF->ReadFieldCExoString(pStruct, "Name", bSuccess);
    (*ppScript)->m_nStackSize =
        pGFF->ReadFieldINT(pStruct, "StackSize", bSuccess);
    pGFF->GetStructFromStruct(&cStackStruct, pStruct, "Stack");
    (*ppScript)->m_pStack = new CVirtualMachineStack;
    (*ppScript)->m_pStack->m_pVirtualMachine = this;
    (*ppScript)->m_pStack->LoadStack(pGFF, &cStackStruct);
    return TRUE;
}


BOOL CVirtualMachineInternal::StackPopCommand(CVirtualMachineScript** ppCommand)  // Xbox 0x0016DA90
{
    *ppCommand = new CVirtualMachineScript();
    if (!m_aScripts[m_nCurrentScript].m_bLoaded)
    {
        (*ppCommand)->m_nCodeSize = 0;
        (*ppCommand)->m_pCode = NULL;
    }
    else
    {
        (*ppCommand)->m_nCodeSize = 0;
        (*ppCommand)->m_pCode = NULL;
    }

    (*ppCommand)->m_nCRC = m_aScripts[m_nCurrentScript].m_nCRC;
    (*ppCommand)->m_bLoaded = m_aScripts[m_nCurrentScript].m_bLoaded;
    (*ppCommand)->m_nSecondaryPtr = 0;
    (*ppCommand)->m_nInstructionPtr = m_nSavedInstructionPtr;
    (*ppCommand)->m_nStackSize = m_cStack.m_nStackPointer;
    (*ppCommand)->m_pStack = new CVirtualMachineStack;
    (*ppCommand)->m_pStack->m_pVirtualMachine = this;
    (*ppCommand)->m_pStack->CopyFromStack(&m_cStack, m_nSavedStackPointer,
                                          m_nSavedStackSize);
    (*ppCommand)->m_sName = m_aScripts[m_nCurrentScript].m_sName;
    return TRUE;
}


BOOL CVirtualMachineInternal::SaveScriptSituation(  // Xbox 0x0016DE00
    CVirtualMachineScript* pScript, CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct cStack;

    pScript->m_nCodeSize = 0;
    pGFF->WriteFieldINT(pStruct, 0, "CodeSize");
    if (pScript->m_pCode != NULL && pScript->m_nCodeSize != 0)
    {
        pGFF->WriteFieldDWORD(pStruct, pScript->m_nCRC, "CRC");
    }
    else
    {
        if (ReadScriptFile(&pScript->m_sName) == 0)
        {
            m_aScripts[m_nCurrentScript].m_nCRC = ComputeCRC(
                m_aScripts[m_nCurrentScript].m_pCode,
                m_aScripts[m_nCurrentScript].m_nCodeSize);
            pGFF->WriteFieldDWORD(pStruct,
                m_aScripts[m_nCurrentScript].m_nCRC, "CRC");
            DeleteScript(&m_aScripts[m_nCurrentScript]);
            m_aVMFile[m_nCurrentScript].m_pRes->Release();
            m_nCurrentScript--;
        }
        else
        {
            pGFF->WriteFieldDWORD(pStruct,
                m_aScripts[m_nCurrentScript].m_nCRC, "CRC");
        }
    }

    pGFF->WriteFieldINT(pStruct, pScript->m_nInstructionPtr,
                        "InstructionPtr");
    pGFF->WriteFieldINT(pStruct, pScript->m_nSecondaryPtr, "SecondaryPtr");
    pGFF->WriteFieldCExoString(pStruct, pScript->m_sName, "Name");
    pGFF->WriteFieldINT(pStruct, pScript->m_nStackSize, "StackSize");
    pGFF->AddStructToStruct(&cStack, pStruct, "Stack", 0);
    pScript->m_pStack->SaveStack(pGFF, &cStack);
    return TRUE;
}



BOOL CVirtualMachineInternal::RunScriptSituation(  // Xbox 0x0016E1E0
    CVirtualMachineScript* pScript, unsigned long nObjectId,
    BOOL bOneInstruction)
{
    int nResult;

    m_cStack.ClearStack();
    m_cStack.m_nStackPointer = pScript->m_pStack->m_nStackPointer;
    m_cStack.m_nTotalSize = pScript->m_pStack->m_nTotalSize;
    m_cStack.m_pVirtualMachine = this;
    m_cStack.CopyFromStack(pScript->m_pStack, 0, 0);
    if (pScript->m_pStack != NULL)
    {
        delete pScript->m_pStack;
        pScript->m_pStack = NULL;
    }

    m_nReturnStackPointer = 0;
    m_nInstructionCount = 0;
    if (SetUpScriptSituation(pScript) == 0)
    {
        if (m_aScripts[m_nCurrentScript].m_nCRC ==
            ComputeCRC(m_aScripts[m_nCurrentScript].m_pCode,
                       m_aScripts[m_nCurrentScript].m_nCodeSize))
        {
            m_abValidObjectRunScript[m_nCurrentScript] = bOneInstruction;
            m_aoidObjectRunScript[m_nCurrentScript] = nObjectId;
            if (m_pCommandImplementer != NULL)
            {
                m_pCommandImplementer->m_nCommandContext =
                    m_abValidObjectRunScript[m_nCurrentScript];
                m_pCommandImplementer->m_oidObject =
                    m_aoidObjectRunScript[m_nCurrentScript];
            }

            nResult = RunScriptFile(pScript->m_nInstructionPtr);
            DeleteScript(&m_aScripts[m_nCurrentScript]);
            m_aVMFile[m_nCurrentScript].m_pRes->Release();
            m_nCurrentScript--;
            delete pScript;
            return nResult == 0;
        }

        DeleteScript(&m_aScripts[m_nCurrentScript]);
        m_aVMFile[m_nCurrentScript].m_pRes->Release();
        m_nCurrentScript--;
        delete pScript;
        return FALSE;
    }

    delete pScript;
    return FALSE;
}
#endif
