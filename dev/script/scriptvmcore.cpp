#include "script.h"
#include "scriptinternal.h"
#include <string.h>


#define VM_CODE_INTEGER(p) ((((p)[0] << 24) & 0xff000000) + (((p)[1] << 16) & 0x00ff0000) + \
    (((p)[2] << 8) & 0x0000ff00) + ((p)[3] & 0x000000ff))
#define VM_CODE_SHORT(p) ((short)((((p)[0] << 8) & 0xff00) + ((p)[1] & 0x00ff)))

//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
// PC 0x00693EE0
CVirtualMachineScript::CVirtualMachineScript()
{
    m_sName = "";
    m_pStack = NULL;
    m_nStackSize = 0;
    m_nInstructionPtr = 0;
    m_nSecondaryPtr = 0;
    m_pCode = NULL;
    m_nCodeSize = 0;
    m_bLoaded = FALSE;
}

CVirtualMachineStack::CVirtualMachineStack()
{
    m_nStackPointer = 0;
    m_nBasePointer = 0;
    m_nTotalSize = 0;
    m_pTypes = NULL;
    m_pValues = NULL;
}

// PC 0x00695190
CVirtualMachineStack::~CVirtualMachineStack()
{
    ClearStack();
}

// PC 0x00693F50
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

    if (m_nStackPointer < 0)
    {
        VM_DEBUG_PRINTF("VM_ERROR: Stack Pointer Is Already Less Than Zero On Assignment!\n");
        return;
    }

    m_pTypes[m_nStackPointer] = (char)nType;
    if (nType == VM_STACK_STRING)
    {
        m_pValues[m_nStackPointer++].m_pString = NULL;
    }
    else if (nType >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
             nType <= VM_STACK_ENGINE_STRUCTURE_LAST)
    {
        if (m_pVirtualMachine == NULL)
        {
            VM_DEBUG_PRINTF("VM_ERROR: Undefined Virtual Machine Stack Callback Pointer\n");
            return;
        }
        m_pValues[m_nStackPointer++].m_pEngineStructure = NULL;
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
    else
    {
        VM_DEBUG_PRINTF("VM_ERROR:  Bad Offset On Stack Add Operation\n");
    }
}

// PC 0x006940A0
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

        if (m_pTypes[nDestination] == VM_STACK_STRING)
        {
            delete m_pValues[nDestination].m_pString;
        }
        else if (m_pTypes[nDestination] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                 m_pTypes[nDestination] <= VM_STACK_ENGINE_STRUCTURE_LAST)
        {
            if (m_pValues[nDestination].m_pEngineStructure != NULL)
            {
                m_pVirtualMachine->GetCmdImplementer()->DestroyGameDefinedStructure(
                    m_pTypes[nDestination] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nDestination].m_pEngineStructure);
            }
        }

        m_pTypes[nDestination] = m_pTypes[nSource];
        if (m_pTypes[nSource] == VM_STACK_STRING)
        {
            pSourceString = m_pValues[nSource].m_pString;
            pString = new CExoString();
            *pString = *pSourceString;
            m_pValues[nDestination].m_pString = pString;
        }
        else if (m_pTypes[nSource] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                 m_pTypes[nSource] <= VM_STACK_ENGINE_STRUCTURE_LAST)
        {
            m_pValues[nDestination].m_pEngineStructure =
                m_pVirtualMachine->GetCmdImplementer()->CopyGameDefinedStructure(
                    m_pTypes[nSource] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nSource].m_pEngineStructure);
        }
        else
        {
            m_pValues[nDestination] = m_pValues[nSource];
        }
    }
}

// Dead code: not in the PC executable
int CVirtualMachineStack::GetBasePointer()
{
    return m_nBasePointer;
}
// Dead code: not in the PC executable
void CVirtualMachineStack::SetBasePointer(int nBasePointer)
{
    m_nBasePointer = nBasePointer;
}

// PC 0x00694210
void CVirtualMachineStack::ModifyIntegerAtLocation(int nLocation, int nValue)
{
    if (nLocation >= 0 && m_pVirtualMachine != NULL &&
        m_pTypes[nLocation] == VM_STACK_INTEGER)
    {
        m_pValues[nLocation].m_nInteger += nValue;
    }
}

// PC 0x006951A0
void CVirtualMachineStack::CopyFromStack(CVirtualMachineStack* pStack,
                                        int nStackSize, int nBaseSize)
{
    int nLocation;
    int nSource;
    CExoString* pSourceString;
    CExoString* pStackSourceString;
    CExoString* pString;

    ClearStack();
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

    if (nStackSize + nBaseSize != 0)
    {
        int nAllocated = nStackSize + nBaseSize + VM_STACK_COPY_INCREMENT;
        m_pTypes = new char[nAllocated];
        m_pValues = new CVirtualMachineStackValue[nAllocated];
        m_nTotalSize = nAllocated;
        m_nStackPointer = nStackSize + nBaseSize;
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
                    m_pVirtualMachine->GetCmdImplementer()->CopyGameDefinedStructure(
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
                    m_pVirtualMachine->GetCmdImplementer()->CopyGameDefinedStructure(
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

// PC 0x00694240
BOOL CVirtualMachineStack::SaveStack(CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct cElement;
    CResList cStackList;
    char cType;
    float fValue;

    if (m_nBasePointer != 0)
    {
        pGFF->WriteFieldINT(pStruct, m_nBasePointer, "BasePointer");
    }
    if (m_nStackPointer != 0)
    {
        pGFF->WriteFieldINT(pStruct, m_nStackPointer, "StackPointer");
    }
    if (m_nTotalSize != 0)
    {
        pGFF->WriteFieldINT(pStruct, m_nTotalSize, "TotalSize");
    }
    if (m_nTotalSize > 0)
    {
        pGFF->AddList(&cStackList, pStruct, "Stack");
        for (int nLocation = 0; nLocation < m_nStackPointer; nLocation++)
        {
            pGFF->AddListElement(&cElement, &cStackList, nLocation);
            cType = m_pTypes[nLocation];
            if (cType != 0)
            {
                pGFF->WriteFieldCHAR(&cElement, cType, "Type");
            }
            switch (m_pTypes[nLocation])
            {
            case VM_STACK_INTEGER:
                if (m_pValues[nLocation].m_nInteger != 0)
                {
                    pGFF->WriteFieldINT(&cElement,
                        m_pValues[nLocation].m_nInteger, "Value");
                }
                break;
            case VM_STACK_FLOAT:
                fValue = m_pValues[nLocation].m_fFloat;
                if (fValue != 0.0f)
                {
                    pGFF->WriteFieldFLOAT(&cElement, fValue, "Value");
                }
                break;
            case VM_STACK_STRING:
                {
                    CExoString sDefault("");
                    CExoString* pString = m_pValues[nLocation].m_pString;
                    if (!(*pString == sDefault))
                    {
                        pGFF->WriteFieldCExoString(&cElement, *pString, "Value");
                    }
                }
                break;
            case VM_STACK_OBJECT:
                if (m_pValues[nLocation].m_oidObject != 0)
                {
                    pGFF->WriteFieldDWORD(&cElement,
                        m_pValues[nLocation].m_oidObject, "Value");
                }
                break;
            default:
                m_pVirtualMachine->GetCmdImplementer()->SaveGameDefinedStructure(
                    m_pTypes[nLocation] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    m_pValues[nLocation].m_pEngineStructure, pGFF, &cElement);
                break;
            }
        }
    }

    return TRUE;
}

// PC 0x00694460
BOOL CVirtualMachineStack::LoadStack(CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct cElement;
    CResList cStackList;
    BOOL bSuccess;
    CExoString* pString;

    m_nBasePointer = pGFF->ReadFieldINT(pStruct, "BasePointer", bSuccess, 0);
    m_nStackPointer = pGFF->ReadFieldINT(pStruct, "StackPointer", bSuccess, 0);
    m_nTotalSize = pGFF->ReadFieldINT(pStruct, "TotalSize", bSuccess, 0);
    if (m_nTotalSize > 0)
    {
        m_pTypes = new char[m_nTotalSize];
        m_pValues = new CVirtualMachineStackValue[m_nTotalSize];
        pGFF->GetList(&cStackList, pStruct, "Stack");
        for (int nLocation = 0; nLocation < m_nStackPointer; nLocation++)
        {
            pGFF->GetListElement(&cElement, &cStackList, nLocation);
            m_pTypes[nLocation] =
                pGFF->ReadFieldCHAR(&cElement, "Type", bSuccess, 0);
            switch (m_pTypes[nLocation])
            {
            case VM_STACK_INTEGER:
                m_pValues[nLocation].m_nInteger =
                    pGFF->ReadFieldINT(&cElement, "Value", bSuccess, 0);
                break;
            case VM_STACK_FLOAT:
                {
                    float fValue = pGFF->ReadFieldFLOAT(&cElement, "Value", bSuccess, 0.0f);
                    memcpy(&m_pValues[nLocation].m_nInteger, &fValue,
                           sizeof(fValue));
                }
                break;
            case VM_STACK_STRING:
                pString = new CExoString();
                *pString = pGFF->ReadFieldCExoString(&cElement, "Value", bSuccess, "");
                m_pValues[nLocation].m_pString = pString;
                break;
            case VM_STACK_OBJECT:
                m_pValues[nLocation].m_oidObject =
                    pGFF->ReadFieldDWORD(&cElement, "Value", bSuccess, 0);
                break;
            default:
                m_pVirtualMachine->GetCmdImplementer()->LoadGameDefinedStructure(
                    m_pTypes[nLocation] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                    &m_pValues[nLocation].m_pEngineStructure, pGFF, &cElement);
                break;
            }
        }
    }

    return TRUE;
}

// PC 0x006946C0
void CVirtualMachineStack::ClearStack()
{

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
                m_pVirtualMachine->GetCmdImplementer()->DestroyGameDefinedStructure(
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

// Dead code: not in the PC executable
int CVirtualMachineStack::GetStackPointer()
{
    return m_nStackPointer;
}

// PC 0x00694770
void CVirtualMachineStack::SetStackPointer(int nStackPointer)
{

    if (nStackPointer >= m_nStackPointer)
    {
        VM_DEBUG_PRINTF("Bad Offset On Stack Pointer Move");
        return;
    }

    for (int nLocation = m_nStackPointer - 1; nLocation >= nStackPointer;
         nLocation--)
    {
        if (m_pTypes[nLocation] == VM_STACK_STRING)
        {
            delete m_pValues[nLocation].m_pString;
        }
        else if (m_pTypes[nLocation] >= VM_STACK_ENGINE_STRUCTURE_FIRST &&
                 m_pTypes[nLocation] <= VM_STACK_ENGINE_STRUCTURE_LAST)
        {
            m_pVirtualMachine->GetCmdImplementer()->DestroyGameDefinedStructure(
                m_pTypes[nLocation] - VM_STACK_ENGINE_STRUCTURE_FIRST,
                m_pValues[nLocation].m_pEngineStructure);
        }
    }

    m_nStackPointer = nStackPointer;
}

CVirtualMachineFile::CVirtualMachineFile()
{
}

// PC 0x00695470
CVirtualMachineFile::~CVirtualMachineFile()
{
    if (m_cResRef != "")
    {
        m_pRes->Release();
        SetResRef("", FALSE);
    }
}

// Dead code: not in the PC executable
BOOL CVirtualMachineFile::LoadFile(const CExoString& sFileName)
{
    SetResRef(sFileName, FALSE);
    return m_pRes->Demand() != NULL;
}

// PC 0x00695540
void CVirtualMachineFile::UnloadFile()
{
    m_pRes->Release();
    SetResRef("", FALSE);
}

// Dead code: not in the PC executable
void CVirtualMachineFile::GetData(char** ppData, unsigned long& nSize)
{
    *ppData = m_pRes->GetNCSDataPtr();
    nSize = m_pRes->GetNCSSize();
}

CVirtualMachineCache::~CVirtualMachineCache()
{
    ClearAllFiles();
}

// PC 0x00695570
void CVirtualMachineCache::ClearAllFiles()
{
    while (m_lstFiles.num > 0)
    {
        CVirtualMachineFile* pFile = m_lstFiles[m_lstFiles.num - 1];
        if (pFile != NULL)
        {
            pFile->UnloadFile();
            delete pFile;
        }
        m_lstFiles.DelIndex(m_lstFiles.num - 1);
    }
}

// Dead code: not in the PC executable
void CVirtualMachineCache::PrecacheFile(const CExoString& sFileName)
{
    CVirtualMachineFile* pFile = new CVirtualMachineFile;
    if (pFile->LoadFile(sFileName))
    {
        m_lstFiles.Add(pFile);
    }
    else
    {
        delete pFile;
    }
}

// PC 0x00697620
CVirtualMachine::CVirtualMachine()
{
    m_nCurrentScript = -1;
    m_pCommandImplementer = NULL;
    m_cStack.ClearStack();
    m_cStack.m_pVirtualMachine = this;
    m_bDebugGUIRequired = FALSE;
    m_pCache = new CVirtualMachineCache;
}

// PC 0x00697730
CVirtualMachine::~CVirtualMachine()
{
    for (int nScript = 0; nScript < VM_MAX_SCRIPTS; nScript++)
    {
        DeleteScript(&m_aScripts[nScript]);
    }

    if (m_pCache != NULL)
    {
        delete m_pCache;
        m_pCache = NULL;
    }
}

// PC 0x00694800
void CVirtualMachine::InitializeScript(CVirtualMachineScript* pScript, char* pCode, int nCodeSize)
{
    char* pNewCode;

    pScript->m_bLoaded = FALSE;
    pScript->m_pStack = NULL;
    pScript->m_nStackSize = 0;
    pScript->m_nInstructionPtr = VM_NCS_CODE_START;
    pScript->m_nSecondaryPtr = 0;
    pNewCode = new char[nCodeSize];
    pScript->m_pCode = pNewCode;
    pScript->m_nCodeSize = nCodeSize;
    memcpy(pNewCode, pCode, nCodeSize);
}

// PC 0x00695B20
BOOL CVirtualMachine::DeleteScript(CVirtualMachineScript* pScript)
{
    CVirtualMachineStack* pStack;

    pStack = pScript->m_pStack;
    if (pScript->m_pStack != NULL)
    {
        delete pStack;
        pScript->m_pStack = NULL;
    }

    if (pScript->m_pCode != NULL)
    {
        delete pScript->m_pCode;
        pScript->m_pCode = NULL;
    }

    pScript->m_nStackSize = 0;
    pScript->m_nInstructionPtr = VM_NCS_CODE_START;
    pScript->m_nSecondaryPtr = 0;
    pScript->m_nCodeSize = 0;

    return TRUE;
}

// PC 0x00694850
BOOL CVirtualMachine::PopInstructionPtr(int* pnInstructionPtr)
{
    if (--m_nReturnStackPointer < 0)
    {
        m_nReturnStackPointer = 0;
        return FALSE;
    }

    *pnInstructionPtr = m_anReturnStack[m_nReturnStackPointer];
    return TRUE;
}

// PC 0x00694890
BOOL CVirtualMachine::PushInstructionPtr(int nInstructionPtr)
{
    m_anReturnStack[m_nReturnStackPointer] = nInstructionPtr;
    m_nReturnStackPointer++;
    return m_nReturnStackPointer < VM_MAX_INSTRUCTION_PTR_LEVEL;
}

// PC 0x00695B70
int CVirtualMachine::ExecuteCode(int* pnInstructionPtr, char* pCode, int nCodeSize,
                                 CVirtualMachineDebuggingContext* pDebuggingContext)
{
    int i;
    int nDebugLineNumber = 0;
    int nDebugInstructPtrLevel = 0;
    if (pDebuggingContext != NULL && pDebuggingContext->m_pDebuggerInstance != NULL &&
        (pDebuggingContext->m_bStepInto == TRUE || pDebuggingContext->m_bStepOver == TRUE))
    {
        nDebugLineNumber = pDebuggingContext->m_pDebuggerInstance->GenerateLineNumberFromInstructionPointer(*pnInstructionPtr);
        nDebugInstructPtrLevel = m_nReturnStackPointer;
    }
    BOOL bAlwaysTrue = TRUE;
    while (bAlwaysTrue)
    {
        if (*pnInstructionPtr == -1)
        {
            return 0;
        }
        if (pDebuggingContext != NULL && pDebuggingContext->m_pDebuggerInstance != NULL &&
            (pDebuggingContext->m_bStepInto == TRUE || pDebuggingContext->m_bStepOver == TRUE))
        {
            int nLineNumber = pDebuggingContext->m_pDebuggerInstance->GenerateLineNumberFromInstructionPointer(*pnInstructionPtr, TRUE);
            if (nLineNumber != -1)
            {
                if (nDebugLineNumber != nLineNumber)
                {
                    if (pDebuggingContext->m_bStepInto == TRUE)
                    {
                        return 0;
                    }
                    if (pDebuggingContext->m_bStepOver == TRUE && nDebugInstructPtrLevel >= m_nReturnStackPointer)
                    {
                        return 0;
                    }
                }
            }
        }
        if (*pnInstructionPtr + 1 >= nCodeSize)
        {
            return VM_ERROR_INVALID_CODE;
        }
        if (++m_nInstructionCount >= VM_MAX_EXECUTED_INSTRUCTIONS)
        {
            return VM_ERROR_TOO_MANY_INSTRUCTIONS;
        }
        unsigned char nOpcode = pCode[*pnInstructionPtr];
        unsigned char nType = pCode[*pnInstructionPtr + 1];

        switch (nOpcode)
        {
        case VM_CONST:
            if (nType == VM_STACK_INTEGER)
            {
                int nValue = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                if (!StackPushInteger(nValue)) return VM_ERROR_STACK_PUSH;
                *pnInstructionPtr += 6;
            }
            else if (nType == VM_STACK_OBJECT)
            {
                int nObject = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                unsigned long oidObject = OBJECT_INVALID;
                if (nObject == 1)
                {
                    oidObject = OBJECT_INVALID;
                }
                else if (nObject == 0 &&
                         m_abValidObjectRunScript[m_nCurrentScript] == TRUE)
                {
                    oidObject = m_aoidObjectRunScript[m_nCurrentScript];
                }
                if (!StackPushObject(oidObject)) return VM_ERROR_STACK_PUSH;
                *pnInstructionPtr += 6;
            }
            else if (nType == VM_STACK_FLOAT)
            {
                CVirtualMachineStackValue cValue;
                cValue.m_nInteger = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                if (!StackPushFloat(cValue.m_fFloat)) return VM_ERROR_STACK_PUSH;
                *pnInstructionPtr += 6;
            }
            else if (nType == VM_STACK_STRING)
            {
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
                if (!StackPushString(sValue)) return VM_ERROR_STACK_PUSH;
                *pnInstructionPtr += i + 4;
            }
            else
            {
                return VM_ERROR_INVALID_OPERAND;
            }
            break;
        case VM_MOVSP:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                m_cStack.SetStackPointer(m_cStack.m_nStackPointer - (-nOffset >> 2));
                *pnInstructionPtr += 6;
            }
            break;
        case VM_CPDOWNSP:
        case VM_CPDOWNBP:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6);
                int nDestination = 0;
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
                    return VM_ERROR_STACK_POP;
                }
                for (i = 0; i < nSize; i++)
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
                if (!StackPushInteger(0)) return VM_ERROR_STACK_PUSH;
            }
            else if (nType == VM_STACK_FLOAT)
            {
                if (!StackPushFloat(0.0f)) return VM_ERROR_STACK_PUSH;
            }
            else if (nType == VM_STACK_STRING)
            {
                CExoString sValue("");
                if (!StackPushString(sValue)) return VM_ERROR_STACK_PUSH;
            }
            else if (nType == VM_STACK_OBJECT)
            {
                if (!StackPushObject(OBJECT_INVALID)) return VM_ERROR_STACK_PUSH;
            }
            else
            {
                if (nType < VM_STACK_ENGINE_STRUCTURE_FIRST || nType > VM_STACK_ENGINE_STRUCTURE_LAST)
                    return VM_ERROR_INVALID_OPERAND;
                if (!StackPushEngineStructure(nType - VM_STACK_ENGINE_STRUCTURE_FIRST, NULL))
                    return VM_ERROR_STACK_PUSH;
            }
            *pnInstructionPtr += 2;
            break;
        case VM_CPTOPSP:
        case VM_CPTOPBP:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6);
                int nSource = 0;
                if (nOpcode == VM_CPTOPSP)
                {
                    nSource = m_cStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpcode == VM_CPTOPBP)
                {
                    nSource = m_cStack.m_nBasePointer - (-nOffset >> 2);
                }
                nSize >>= 2;
                if (nSource < 0) return VM_ERROR_STACK_POP;
                int nDestination = m_cStack.m_nStackPointer;
                for (i = 0; i < nSize; i++)
                {
                    m_cStack.AssignLocationToLocation(nSource + i, nDestination + i);
                }
                *pnInstructionPtr += 8;
            }
            break;
        case VM_ACTION:
            {
                short nCommand = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2);
                unsigned char nArguments = pCode[*pnInstructionPtr + 4];
                if (!m_pCommandImplementer) return VM_ERROR_NO_COMMAND_IMPLEMENTER;
                int nResult = m_pCommandImplementer->ExecuteCommand(nCommand, nArguments);
                if (nResult < 0) return nResult;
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
            break;
        case VM_JZ:
            {
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_POP;
                if (nValue == 0)
                {
                    *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                }
                else *pnInstructionPtr += 6;
            }
            break;
        case VM_JMP:
            *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
            break;
        case VM_RETN:
            if (!PopInstructionPtr(pnInstructionPtr)) return VM_ERROR_STACK_POP;
            break;
        case VM_JSR:
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                *pnInstructionPtr += 6;
                if (!PushInstructionPtr(*pnInstructionPtr)) return VM_ERROR_STACK_PUSH;
                *pnInstructionPtr += nOffset - 6;
            }
            break;
        case VM_EQUAL:
        case VM_NEQUAL:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER && nType != VM_OPERAND_FLOAT_FLOAT &&
                    nType != VM_OPERAND_OBJECT_OBJECT && nType != VM_OPERAND_STRING_STRING &&
                    nType != VM_OPERAND_STRUCTURE_STRUCTURE &&
                    (nType < VM_OPERAND_ENGINE_STRUCTURE_FIRST || nType > VM_OPERAND_ENGINE_STRUCTURE_LAST))
                    return VM_ERROR_INVALID_OPERAND;
                short nSize = 4;
                if (nType == VM_OPERAND_STRUCTURE_STRUCTURE)
                {
                    nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2);
                }
                int nTop = m_cStack.m_nStackPointer;
                BOOL bEqual = TRUE;
                if (nTop < (nSize >> 1)) return VM_ERROR_STACK_POP;
                nSize >>= 2;
                for (i = 0; i < nSize; i++)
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
                            return VM_ERROR_INVALID_STACK_TYPE;
                        void* pRight = m_cStack.m_pValues[nTop].m_pEngineStructure;
                        void* pLeft = m_cStack.m_pValues[nTop - nSize].m_pEngineStructure;
                        if (!m_pCommandImplementer) return VM_ERROR_NO_COMMAND_IMPLEMENTER;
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
        case VM_ADD:
            if (nType == VM_OPERAND_INTEGER_INTEGER)
            {
                int nRight;
                if (!StackPopInteger(&nRight)) return VM_ERROR_STACK_POP;
                int nLeft;
                if (!StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                StackPushInteger(nLeft + nRight);
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_STRING_STRING)
            {
                CExoString sRight;
                if (!StackPopString(&sRight)) return VM_ERROR_STACK_POP;
                CExoString sLeft;
                if (!StackPopString(&sLeft)) return VM_ERROR_STACK_POP;
                StackPushString(sLeft + sRight);
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_VECTOR_VECTOR)
            {
                Vector vRight;
                if (!StackPopVector(&vRight)) return VM_ERROR_STACK_POP;
                Vector vLeft;
                if (!StackPopVector(&vLeft)) return VM_ERROR_STACK_POP;
                StackPushVector(vLeft + vRight);
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_INTEGER_FLOAT || nType == VM_OPERAND_FLOAT_INTEGER ||
                     nType == VM_OPERAND_FLOAT_FLOAT)
            {
                float fRight;
                if (nType == VM_OPERAND_FLOAT_INTEGER)
                {
                    int nRight;
                    if (!StackPopInteger(&nRight)) return VM_ERROR_STACK_POP;
                    fRight = (float)nRight;
                }
                else if (!StackPopFloat(&fRight)) return VM_ERROR_STACK_POP;
                float fLeft;
                if (nType == VM_OPERAND_INTEGER_FLOAT)
                {
                    int nLeft;
                    if (!StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                    fLeft = (float)nLeft;
                }
                else if (!StackPopFloat(&fLeft)) return VM_ERROR_STACK_POP;
                StackPushFloat(fLeft + fRight);
                *pnInstructionPtr += 2;
            }
            else return VM_ERROR_INVALID_OPERAND;
            break;
        case VM_LOGAND:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                if (nLeft && nRight) StackPushInteger(TRUE);
                else StackPushInteger(FALSE);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_LOGOR:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                if (nLeft || nRight) StackPushInteger(TRUE);
                else StackPushInteger(FALSE);
                *pnInstructionPtr += 2;
            }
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
                if (!StackPopInteger(&nBasePointer)) return VM_ERROR_STACK_POP;
                m_cStack.m_nBasePointer = nBasePointer;
                *pnInstructionPtr += 2;
            }
            break;
        case VM_INCOR:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                StackPushInteger(nRight | nLeft);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_EXCOR:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                StackPushInteger(nRight ^ nLeft);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_BOOLAND:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                StackPushInteger(nRight & nLeft);
                *pnInstructionPtr += 2;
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
                    if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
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
                    if (!StackPopFloat(&fRight) || !StackPopFloat(&fLeft)) return VM_ERROR_STACK_POP;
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
                else return VM_ERROR_INVALID_OPERAND;
                *pnInstructionPtr += 2;
            }
            break;
        case VM_SHLEFT:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                StackPushInteger(nLeft << nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_SHRIGHT:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                if (nLeft < 0)
                    StackPushInteger(-(-nLeft >> nRight));
                else
                    StackPushInteger(nLeft >> nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_USHRIGHT:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                StackPushInteger(nLeft >> nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_SUB:
        case VM_MUL:
        case VM_DIV:
            if (nType == VM_OPERAND_INTEGER_INTEGER)
            {
                int nRight;
                if (!StackPopInteger(&nRight)) return VM_ERROR_STACK_POP;
                int nLeft;
                if (!StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                if (nOpcode == VM_SUB)
                {
                    StackPushInteger(nLeft - nRight);
                }
                else if (nOpcode == VM_MUL)
                {
                    StackPushInteger(nLeft * nRight);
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
                float fRight;
                if (nType == VM_OPERAND_FLOAT_INTEGER)
                {
                    int nRight;
                    if (!StackPopInteger(&nRight)) return VM_ERROR_STACK_POP;
                    fRight = (float)nRight;
                }
                else if (!StackPopFloat(&fRight)) return VM_ERROR_STACK_POP;
                float fLeft;
                if (nType == VM_OPERAND_INTEGER_FLOAT)
                {
                    int nLeft;
                    if (!StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                    fLeft = (float)nLeft;
                }
                else if (!StackPopFloat(&fLeft)) return VM_ERROR_STACK_POP;
                if (nOpcode == VM_SUB)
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
            else if (nType == VM_OPERAND_VECTOR_VECTOR)
            {
                Vector vRight;
                if (!StackPopVector(&vRight)) return VM_ERROR_STACK_POP;
                Vector vLeft;
                if (!StackPopVector(&vLeft)) return VM_ERROR_STACK_POP;
                if (nOpcode == VM_SUB) StackPushVector(vLeft - vRight);
                *pnInstructionPtr += 2;
            }
            else if (nType == VM_OPERAND_VECTOR_FLOAT || nType == VM_OPERAND_FLOAT_VECTOR)
            {
                float fValue = 0.0f;
                Vector vValue;
                if (nType == VM_OPERAND_VECTOR_FLOAT)
                {
                    if (!StackPopFloat(&fValue) || !StackPopVector(&vValue)) return VM_ERROR_STACK_POP;
                }
                else if (nType == VM_OPERAND_FLOAT_VECTOR)
                {
                    if (!StackPopVector(&vValue) || !StackPopFloat(&fValue)) return VM_ERROR_STACK_POP;
                }
                if (nOpcode == VM_MUL) StackPushVector(vValue * fValue);
                else if (nOpcode == VM_DIV)
                {
                    if (fValue == 0.0f) return VM_ERROR_DIVIDE_BY_ZERO;
                    StackPushVector(vValue / fValue);
                }
                *pnInstructionPtr += 2;
            }
            else return VM_ERROR_INVALID_OPERAND;
            break;
        case VM_MOD:
            {
                if (nType != VM_OPERAND_INTEGER_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nRight, nLeft;
                if (!StackPopInteger(&nRight) || !StackPopInteger(&nLeft)) return VM_ERROR_STACK_POP;
                if (nRight == 0) return VM_ERROR_DIVIDE_BY_ZERO;
                StackPushInteger(nLeft % nRight);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_NEG:
            if (nType == VM_STACK_INTEGER)
            {
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_POP;
                StackPushInteger(-nValue);
            }
            else if (nType == VM_STACK_FLOAT)
            {
                float fValue;
                if (!StackPopFloat(&fValue)) return VM_ERROR_STACK_POP;
                StackPushFloat(-fValue);
            }
            else return VM_ERROR_INVALID_OPERAND;
            *pnInstructionPtr += 2;
            break;
        case VM_COMP:
            {
                if (nType != VM_STACK_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_POP;
                StackPushInteger(~nValue);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_NOT:
            {
                if (nType != VM_STACK_INTEGER) return VM_ERROR_INVALID_OPERAND;
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_POP;
                StackPushInteger(nValue == 0);
                *pnInstructionPtr += 2;
            }
            break;
        case VM_STORE_STATEALL:
            m_nSavedInstructionPtr = *pnInstructionPtr + nType;
            m_nSavedStackSize = 0;
            m_nSavedStackPointer = 0;
            *pnInstructionPtr += 2;
            break;
        case VM_NOP:
            *pnInstructionPtr += 2;
            break;
        case VM_STORE_STATE:
            {
                m_nSavedInstructionPtr = *pnInstructionPtr + nType;
                int nStackSize = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                int nStackPointer = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 6);
                m_nSavedStackSize = nStackSize;
                m_nSavedStackPointer = nStackPointer;
                *pnInstructionPtr += 10;
            }
            break;
        case VM_JNZ:
            {
                int nValue;
                if (!StackPopInteger(&nValue)) return VM_ERROR_STACK_POP;
                if (nValue != 0)
                {
                    *pnInstructionPtr += VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                }
                else *pnInstructionPtr += 6;
            }
            break;
        case VM_DESTRUCT:
            {
                short nSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 2) >> 2;
                short nOffset = VM_CODE_SHORT(pCode + *pnInstructionPtr + 4) >> 2;
                short nSavedSize = VM_CODE_SHORT(pCode + *pnInstructionPtr + 6) >> 2;
                int nTop = m_cStack.m_nStackPointer;
                if (nOffset + nSavedSize < nSize)
                {
                    nTop += nOffset - nSize + nSavedSize;
                    m_cStack.SetStackPointer(nTop);
                }
                if (nOffset > 0)
                {
                    for (int nLocation = nTop - nOffset - nSavedSize;
                         nLocation < nTop - nOffset; nLocation++)
                    {
                        m_cStack.AssignLocationToLocation(nLocation + nOffset, nLocation);
                    }
                    m_cStack.SetStackPointer(m_cStack.m_nStackPointer - nOffset);
                }
                *pnInstructionPtr += 8;
            }
            break;
        case VM_DECISP:
        case VM_INCISP:
        case VM_DECIBP:
        case VM_INCIBP:
            if (nType == VM_STACK_INTEGER)
            {
                int nOffset = VM_CODE_INTEGER(pCode + *pnInstructionPtr + 2);
                int nLocation = 0;
                if (nOpcode == VM_INCISP || nOpcode == VM_DECISP)
                {
                    nLocation = m_cStack.m_nStackPointer - (-nOffset >> 2);
                }
                else if (nOpcode == VM_INCIBP || nOpcode == VM_DECIBP)
                {
                    nLocation = m_cStack.m_nBasePointer - (-nOffset >> 2);
                }
                if (nLocation < 0) return VM_ERROR_STACK_POP;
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
        default:
            return VM_ERROR_INVALID_INSTRUCTION;
        }
    }
    return 0;
}

// PC 0x00695600
int CVirtualMachine::ReadScriptFile(CExoString* psScript)
{
    CExoString sScript;
    char* pNCSData;
    unsigned long nNCSSize;

    m_nCurrentScript++;
    if (m_nCurrentScript >= VM_MAX_SCRIPTS)
    {
        m_nCurrentScript--;
        return VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION;
    }

    if (psScript != NULL)
    {
        sScript = *psScript;
    }
    CVirtualMachineFile* pFile = &m_cVMFile;
    pFile->SetResRef(sScript, FALSE);
    if (pFile->m_pRes->Demand() == NULL)
    {
        m_nCurrentScript--;
        return VM_ERROR_FILE_NOT_OPENED;
    }

    pNCSData = (char*)pFile->m_pRes->GetNCSDataPtr();
    nNCSSize = pFile->m_pRes->GetNCSSize();
    m_aScripts[m_nCurrentScript].m_sName = sScript;
    if (pNCSData[0] == 'N' && pNCSData[1] == 'C' && pNCSData[2] == 'S' &&
        pNCSData[3] == ' ' && pNCSData[4] == 'V' && pNCSData[6] == '.')
    {
        int nVersion = 0;
        char cVersion = pNCSData[5];
        if (cVersion >= '1' && cVersion <= '9')
        {
            nVersion = 10 * (cVersion - '0');
        }

        char cRevision = pNCSData[7];
        if (cRevision >= '1' && cRevision <= '9')
        {
            nVersion += cRevision - '0';
        }
        if (nVersion != 10)
        {
            m_nCurrentScript--;
            pFile->UnloadFile();
            return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
        }
        if (pNCSData[8] != 'B')
        {
            m_nCurrentScript--;
            pFile->UnloadFile();
            return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
        }
        pNCSData += VM_NCS_CODE_START;
        nNCSSize -= VM_NCS_CODE_START;
        InitializeScript(&m_aScripts[m_nCurrentScript], pNCSData, nNCSSize);
        pFile->UnloadFile();
        return 0;
    }
    else
    {
        pFile->m_pRes->Release();
        pFile->SetResRef("", FALSE);
    }
    return VM_ERROR_FILE_NOT_COMPILED_SUCCESSFULLY;
}

// PC 0x00697840
BOOL CVirtualMachine::RunScript(CExoString* psScript, unsigned long nObjectId,
                              BOOL bValidObjectRunScript)
{
    int nStackPointer;
    int nResult;

    if (m_nCurrentScript == -1)
    {
        m_cStack.ClearStack();
        m_cStack.m_pVirtualMachine = this;
        m_nInstructionCount = 0;
        m_nReturnStackPointer = 0;
    }

    if (ReadScriptFile(psScript) == 0)
    {
        m_abValidObjectRunScript[m_nCurrentScript] = bValidObjectRunScript;
        m_aoidObjectRunScript[m_nCurrentScript] = nObjectId;
        if (m_pCommandImplementer != NULL)
        {
            m_pCommandImplementer->RunScriptCallback(*psScript);
            m_pCommandImplementer->m_bValidObjectRunScript =
                m_abValidObjectRunScript[m_nCurrentScript];
            m_pCommandImplementer->m_oidObjectRunScript =
                m_aoidObjectRunScript[m_nCurrentScript];
        }

        nStackPointer = m_cStack.m_nStackPointer;
        nResult = RunScriptFile(0);
        DeleteScript(&m_aScripts[m_nCurrentScript]);
        m_nCurrentScript--;
        if (m_nCurrentScript != -1 && m_pCommandImplementer != NULL)
        {
            m_pCommandImplementer->m_bValidObjectRunScript =
                m_abValidObjectRunScript[m_nCurrentScript];
            m_pCommandImplementer->m_oidObjectRunScript =
                m_aoidObjectRunScript[m_nCurrentScript];
        }

        if (nResult == 0)
        {
            if (m_nCurrentScript != -1)
            {
                VM_DEBUG_PRINTF("[%d] Script %s ran successfully\n",
                                m_nCurrentScript, psScript->CStr());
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
            VM_DEBUG_PRINTF("[%d] Script %s Failed\n", m_nCurrentScript,
                            psScript->CStr());
        }
        return FALSE;
    }

    if (m_nCurrentScript != -1)
    {
        VM_DEBUG_PRINTF("[%d] Script %s Couldn't Load\n", m_nCurrentScript,
                        psScript->CStr());
    }
    return FALSE;
}

// PC 0x00697A60
BOOL CVirtualMachine::RunScriptSituation(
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
        m_abValidObjectRunScript[m_nCurrentScript] = bOneInstruction;
        m_aoidObjectRunScript[m_nCurrentScript] = nObjectId;
        if (m_pCommandImplementer != NULL)
        {
            m_pCommandImplementer->m_bValidObjectRunScript =
                m_abValidObjectRunScript[m_nCurrentScript];
            m_pCommandImplementer->m_oidObjectRunScript =
                m_aoidObjectRunScript[m_nCurrentScript];
        }

        nResult = RunScriptFile(pScript->m_nInstructionPtr);
        DeleteScript(&m_aScripts[m_nCurrentScript]);
        m_nCurrentScript--;
        delete pScript;
        return nResult == 0;
    }

    delete pScript;
    return FALSE;
}

// PC 0x006948C0
BOOL CVirtualMachine::GetRunScriptReturnValue(int* pnType,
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

// PC 0x006948F0
BOOL CVirtualMachine::StackPopInteger(int* pnValue)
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
// PC 0x00694940
BOOL CVirtualMachine::StackPushInteger(int nValue)
{
    CVirtualMachineStack* pStack;

    pStack = &m_cStack;
    pStack->AddToTopOfStack(VM_STACK_INTEGER);
    m_cStack.m_pValues[m_cStack.m_nStackPointer - 1].m_nInteger = nValue;
    return TRUE;
}

// PC 0x00697360
int CVirtualMachine::RunScriptFile(int nStartInstructionPtr)
{
    int nStackPointer;
    int nReturnStackPointer;
    int nReturn;
    int nInstructionPtr;

    nStackPointer = m_cStack.m_nStackPointer;
    nReturnStackPointer = m_nReturnStackPointer;
    m_nReturnType = 0;
    m_nReturnValue = 0;
    PushInstructionPtr(-1);

    nInstructionPtr = nStartInstructionPtr;
    nReturn = ExecuteCode(&nInstructionPtr,
                          m_aScripts[m_nCurrentScript].m_pCode,
                          m_aScripts[m_nCurrentScript].m_nCodeSize, NULL);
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

// PC 0x00695820
int CVirtualMachine::SetUpScriptSituation(
    CVirtualMachineScript* pScript)
{
    int nCRC;
    int nResult;

    nCRC = pScript->m_bLoaded;
    if (pScript->m_pCode == NULL)
    {
        nResult = ReadScriptFile(&pScript->m_sName);
        if (nResult != 0)
        {
            return nResult;
        }

        nCRC = 0;
    }
    else
    {
        m_nCurrentScript++;
        if (m_nCurrentScript >= VM_MAX_SCRIPTS)
        {
            m_nCurrentScript--;
            return VM_ERROR_TOO_MANY_LEVELS_OF_RECURSION;
        }
    }

    m_aScripts[m_nCurrentScript].m_bLoaded = nCRC;
    m_aScripts[m_nCurrentScript].m_sName = pScript->m_sName;
    m_aScripts[m_nCurrentScript].m_pStack = pScript->m_pStack;
    m_aScripts[m_nCurrentScript].m_nStackSize = pScript->m_nStackSize;
    m_aScripts[m_nCurrentScript].m_nInstructionPtr =
        pScript->m_nInstructionPtr;
    m_aScripts[m_nCurrentScript].m_nSecondaryPtr = pScript->m_nSecondaryPtr;
    if (pScript->m_pCode != NULL)
    {
        m_aScripts[m_nCurrentScript].m_pCode = pScript->m_pCode;
        m_aScripts[m_nCurrentScript].m_nCodeSize = pScript->m_nCodeSize;
    }

    pScript->m_pStack = NULL;
    pScript->m_pCode = NULL;
    return 0;
}

// PC 0x00694970
BOOL CVirtualMachine::StackPopFloat(float* pfValue)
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
// PC 0x006949C0
BOOL CVirtualMachine::StackPushFloat(float fValue)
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

// PC 0x006949F0
BOOL CVirtualMachine::StackPopVector(Vector* pvValue)
{
    float fValue;
    int nResult;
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
    nResult = StackPopFloat(&fValue);
    if (nResult == 1)
    {
        pvValue->m_fY = fValue;
        nResult = StackPopFloat(&fValue);
        if (nResult == 1)
        {
            pvValue->m_fX = fValue;
        }
    }

    return nResult;
}

// PC 0x00694A70
BOOL CVirtualMachine::StackPushVector(Vector vValue)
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

// PC 0x00694AF0
BOOL CVirtualMachine::StackPopString(CExoString* psValue)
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
// PC 0x00694B40
BOOL CVirtualMachine::StackPushString(const CExoString& sValue)
{
    CExoString* pString;

    pString = new CExoString(sValue.CStr());
    m_cStack.AddToTopOfStack(VM_STACK_STRING);
    m_cStack.m_pValues[m_cStack.m_nStackPointer - 1].m_pString = pString;
    return TRUE;
}
// PC 0x00694BD0
BOOL CVirtualMachine::StackPopEngineStructure(int nType, void** ppValue)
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
// PC 0x00694C40
BOOL CVirtualMachine::StackPushEngineStructure(int nType, void* pValue)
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
// PC 0x00694CA0
BOOL CVirtualMachine::StackPopObject(unsigned long* pnValue)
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
// PC 0x00694CF0
BOOL CVirtualMachine::StackPushObject(unsigned long nValue)
{
    CVirtualMachineStack* pStack;

    pStack = &m_cStack;
    pStack->AddToTopOfStack(VM_STACK_OBJECT);
    m_cStack.m_pValues[m_cStack.m_nStackPointer - 1].m_oidObject = nValue;
    return TRUE;
}

// PC 0x006958F0
BOOL CVirtualMachine::StackPopCommand_Internal(CVirtualMachineScript** ppCommand)
{
    *ppCommand = new CVirtualMachineScript();
    if (m_aScripts[m_nCurrentScript].m_bLoaded == FALSE)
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

// PC 0x00697470
BOOL CVirtualMachine::SaveScriptSituation_Internal(
    CVirtualMachineScript* pScript, CResGFF* pGFF, CResStruct* pStruct)
{
    CResStruct cStack;
    int nCodeSize;
    char* pCode;

    if (pScript->m_pCode != NULL && pScript->m_nCodeSize != 0)
    {
        pGFF->WriteFieldINT(pStruct, pScript->m_nCodeSize, "CodeSize");
        pGFF->WriteFieldVOID(pStruct, pScript->m_pCode,
                             pScript->m_nCodeSize, "Code");
    }
    else if (ReadScriptFile(&pScript->m_sName) == 0)
    {
        if (m_aScripts[m_nCurrentScript].m_nCodeSize != 0)
        {
            pGFF->WriteFieldINT(pStruct,
                m_aScripts[m_nCurrentScript].m_nCodeSize, "CodeSize");
        }
        nCodeSize = m_aScripts[m_nCurrentScript].m_nCodeSize;
        pCode = m_aScripts[m_nCurrentScript].m_pCode;
        if (nCodeSize != 0 && pCode != NULL)
        {
            pGFF->WriteFieldVOID(pStruct, pCode, nCodeSize, "Code");
        }
        DeleteScript(&m_aScripts[m_nCurrentScript]);
        m_nCurrentScript--;
    }
    else
    {
        EXOASSERTMSG(0, "Failed to save script.  Please tell MarkB if you see this.");
    }

    if (pScript->m_nInstructionPtr != 0)
    {
        pGFF->WriteFieldINT(pStruct, pScript->m_nInstructionPtr,
                            "InstructionPtr");
    }
    if (pScript->m_nSecondaryPtr != 0)
    {
        pGFF->WriteFieldINT(pStruct, pScript->m_nSecondaryPtr, "SecondaryPtr");
    }
    {
        CExoString sDefault("");
        if (!(pScript->m_sName == sDefault))
        {
            pGFF->WriteFieldCExoString(pStruct, pScript->m_sName, "Name");
        }
    }
    if (pScript->m_nStackSize != 0)
    {
        pGFF->WriteFieldINT(pStruct, pScript->m_nStackSize, "StackSize");
    }
    pGFF->AddStructToStruct(&cStack, pStruct, "Stack", 0);
    pScript->m_pStack->SaveStack(pGFF, &cStack);
    return TRUE;
}

// PC 0x00694D20
BOOL CVirtualMachine::LoadScriptSituation_Internal(
    CVirtualMachineScript** ppScript, CResGFF* pGFF, CResStruct* pStruct)
{
    BOOL bSuccess;
    CResStruct cStackStruct;

    *ppScript = new CVirtualMachineScript;
    (*ppScript)->m_nCodeSize =
        pGFF->ReadFieldINT(pStruct, "CodeSize", bSuccess, 0);
    if ((*ppScript)->m_nCodeSize != 0)
    {
        (*ppScript)->m_pCode = new char[(*ppScript)->m_nCodeSize];
    }
    else
    {
        (*ppScript)->m_pCode = NULL;
    }

    pGFF->ReadFieldVOID(pStruct, (*ppScript)->m_pCode,
                       (*ppScript)->m_nCodeSize, "Code", bSuccess, NULL);
    (*ppScript)->m_bLoaded = 1;
    (*ppScript)->m_nInstructionPtr =
        pGFF->ReadFieldINT(pStruct, "InstructionPtr", bSuccess, 0);
    (*ppScript)->m_nSecondaryPtr =
        pGFF->ReadFieldINT(pStruct, "SecondaryPtr", bSuccess, 0);
    (*ppScript)->m_sName =
        pGFF->ReadFieldCExoString(pStruct, "Name", bSuccess, "");
    (*ppScript)->m_nStackSize =
        pGFF->ReadFieldINT(pStruct, "StackSize", bSuccess, 0);
    pGFF->GetStructFromStruct(&cStackStruct, pStruct, "Stack");
    (*ppScript)->m_pStack = new CVirtualMachineStack;
    (*ppScript)->m_pStack->m_pVirtualMachine = this;
    (*ppScript)->m_pStack->LoadStack(pGFF, &cStackStruct);
    return TRUE;
}

// PC 0x00697A40
void CVirtualMachine::DeleteScriptSituation(void* pScript)
{
    delete (CVirtualMachineScript*)pScript;
}

void CVirtualMachine::SetDebugGUIFlag(BOOL bValue)
{
    m_bDebugGUIRequired = bValue;
}

// PC 0x00694EF0
void CVirtualMachine::SetCommandImplementer(
    CVirtualMachineCmdImplementer* pImplementer)
{
    m_pCommandImplementer = pImplementer;
    if (pImplementer != NULL)
    {
        pImplementer->InitializeCommands();
    }
}

BOOL CVirtualMachine::Test_RunAllScriptsInDirectory(CExoString& sDirectory)
{
    CScriptSourceFile* pSourceFile = new CScriptSourceFile;
    CExoString sMessage;
    CExoString sMarker = "<RunScriptTest>";
    BOOL bSuccess = TRUE;
    int nMarkerLength = sMarker.GetLength();
    char* pScript;
    unsigned long nScriptLength;

    VM_DEBUG_PRINTF("\n\n%s\n", sMarker.CStr());
    g_pExoResMan->AddResourceDirectory(sDirectory + ":");

    if (pSourceFile->LoadScript("nw_ut_scripttgt", &pScript, &nScriptLength) == 0)
    {
        CRes* pRes = pSourceFile->m_pRes;
        if (pRes != NULL)
        {
            CExoStringList* pList = g_pExoResMan->GetResOfType(RESTYPE_NSS, pRes);
            int nCount = pList->GetCount();
            for (int nFile = 0; nFile < nCount; ++nFile)
            {
                CExoString* pFileName = pList->GetString(nFile);
                CExoString sScriptFile;
                sScriptFile.Format("%s:%s", sDirectory.CStr(), pFileName->CStr());
                CExoFile* pScriptFile = new CExoFile(sScriptFile, RESTYPE_NCS, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
                if (pScriptFile->FileOpened())
                {
                    int nSize = pScriptFile->GetSize();
                    char* pCode = new char[nSize];
                    pScriptFile->Read(pCode, 1, nSize);

                    m_cStack.ClearStack();
                    m_cStack.m_pVirtualMachine = this;
                    m_nInstructionCount = 0;
                    m_nReturnStackPointer = 0;
                    m_nCurrentScript = 0;
                    InitializeScript(&m_aScripts[m_nCurrentScript], pCode + VM_NCS_CODE_START, nSize - VM_NCS_CODE_START);
                    m_abValidObjectRunScript[m_nCurrentScript] = FALSE;
                    m_aoidObjectRunScript[m_nCurrentScript] = OBJECT_INVALID;
                    if (m_pCommandImplementer != NULL)
                    {
                        m_pCommandImplementer->RunScriptCallback(*pFileName);
                        m_pCommandImplementer->m_bValidObjectRunScript = m_abValidObjectRunScript[m_nCurrentScript];
                        m_pCommandImplementer->m_oidObjectRunScript = m_aoidObjectRunScript[m_nCurrentScript];
                    }

                    int nResult = RunScriptFile(0);
                    DeleteScript(&m_aScripts[m_nCurrentScript]);
                    m_nCurrentScript--;
                    if (nResult < 0)
                    {
                        sMessage.Format("Error Running NCS file: %s\n", pFileName->CStr());
                        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sMessage.CStr());
                        bSuccess = FALSE;
                    }
                    delete[] pCode;
                }
                else
                {
                    sMessage.Format("Can't find target NCS file For: %s\n", pFileName->CStr());
                    g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sMessage.CStr());
                    bSuccess = FALSE;
                }
                delete pScriptFile;
            }
            delete pList;
        }
    }
    else
    {
        sMessage.Format("Can't find run directory nw_ut_scripttgt\n");
        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sMessage.CStr());
        bSuccess = FALSE;
    }

    pSourceFile->UnloadScript();
    g_pExoResMan->RemoveResourceDirectory(sDirectory + ":");
    VM_DEBUG_PRINTF("</RunScriptTest>\n");

    // The scripts write their results into the log file: look for a failed one behind the marker
    CExoFile* pLogFile = new CExoFile("LOGS:nwclientlog1", RESTYPE_TXT, CExoFile::ACCESSMODE_READ, FALSE, FALSE);
    if (pLogFile->FileOpened())
    {
        int nSize = pLogFile->GetSize();
        char* pLog = new char[nSize];
        pLogFile->Read(pLog, 1, nSize);

        char* pText = pLog;
        for (int nIndex = 0; nIndex < nSize; ++nIndex, ++pText)
        {
            if (nSize - nIndex >= nMarkerLength && *pText == '<' && strncmp(pText, sMarker.CStr(), nMarkerLength) == 0)
            {
                pText += nMarkerLength;
                nIndex += nMarkerLength;
                for (; nIndex < nSize - 3; ++nIndex, ++pText)
                {
                    if ((pText[0] == 'f' || pText[0] == 'F') && pText[1] == 'a' && pText[2] == 'i' && pText[3] == 'l')
                    {
                        sMessage.Format("Found a failed test, check log file\n");
                        g_pExoBase->GetExoDebug()->Warning(__LINE__, __FILE__, sMessage.CStr());
                        bSuccess = FALSE;
                    }
                }
            }
        }
        delete[] pLog;
    }
    delete pLogFile;
    return bSuccess;
}

// PC 0x00695A50
void CVirtualMachine::Debugger(int* pnInstructionPtr)
{
    CVirtualMachineDebuggerInstance* pDebugger = new CVirtualMachineDebuggerInstance;
    pDebugger->m_pVMachine = this;
    pDebugger->m_pnInstructionPointer = pnInstructionPtr;
    if (pDebugger->SpawnDebugger() == 1)
    {
        while (pDebugger->DebuggerMainLoop() == 1)
        {
        }
        pDebugger->ShutDownDebugger();
    }
    pDebugger->m_pnInstructionPointer = NULL;
    pDebugger->m_pVMachine = NULL;
    delete pDebugger;
}
