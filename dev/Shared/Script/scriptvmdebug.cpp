#include <windows.h>
#include "scriptvm.h"
#include "../WorldDatabase/WorldDatabase.h"
#include <stdlib.h>
#include <string.h>

using ECBase::ECString;

// PC 0x00A3D200
CVirtualMachineScriptSource::CVirtualMachineScriptSource()
{
}

// PC 0x00A3D210
CVirtualMachineScriptSource::~CVirtualMachineScriptSource()
{
}

// PC 0x00A3D220
void CVirtualMachineDebuggerInstance::ShutDownDebugger()
{
    if (m_pDebugInputMessageBuffer != NULL)
    {
        delete[] m_pDebugInputMessageBuffer;
        m_pDebugInputMessageBuffer = NULL;
    }
    if (m_pDebugOutputMessageBuffer != NULL)
    {
        delete[] m_pDebugOutputMessageBuffer;
        m_pDebugOutputMessageBuffer = NULL;
    }
    GetVMachine()->m_pCmdImplementer->DebugGUIStop();
}

// PC 0x00A3D270
BOOL CVirtualMachineDebuggerInstance::ReadIntegerFromInput(int* pnSize, int* pnInteger)
{
    BOOL bResult = FALSE;
    if (m_pDebugInputMessageBuffer[*pnSize] == 'i')
    {
        *pnInteger = ((m_pDebugInputMessageBuffer[*pnSize + 1] << 24) & 0xff000000) +
                     ((m_pDebugInputMessageBuffer[*pnSize + 2] << 16) & 0x00ff0000) +
                     ((m_pDebugInputMessageBuffer[*pnSize + 3] << 8) & 0x0000ff00) +
                     (m_pDebugInputMessageBuffer[*pnSize + 4] & 0x000000ff);
        *pnSize += 5;
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00A3D2C0
BOOL CVirtualMachineDebuggerInstance::ReadStringFromInput(int* pnSize, ECString* psString)
{
    BOOL bResult = FALSE;
    if (m_pDebugInputMessageBuffer[*pnSize] == 's')
    {
        int nLength = ((m_pDebugInputMessageBuffer[*pnSize + 1] << 24) & 0xff000000) +
                      ((m_pDebugInputMessageBuffer[*pnSize + 2] << 16) & 0x00ff0000) +
                      ((m_pDebugInputMessageBuffer[*pnSize + 3] << 8) & 0x0000ff00) +
                      (m_pDebugInputMessageBuffer[*pnSize + 4] & 0x000000ff);
        *pnSize += 5;
        *psString = ECString(&m_pDebugInputMessageBuffer[*pnSize], nLength);
        *pnSize += nLength;
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00A3D370
void CVirtualMachineDebuggerInstance::ToggleWatchWindowExpansion(ECString sLineNumber)
{
    for (int nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
    {
        if (m_pDebugWatchViewEmpty[nEntry] == FALSE && m_pDebugWatchViewLineNumbers[nEntry] == sLineNumber)
        {
            m_pDebugWatchViewExpanded[nEntry] = (m_pDebugWatchViewExpanded[nEntry] == TRUE) ? FALSE : TRUE;
        }
    }
}

// PC 0x00A3D420
const char* CVirtualMachineDebuggerInstance::LoadScriptLine(const unsigned char* pResourceData, unsigned int nResourceSize,
                                                            unsigned int nOffsetStart, unsigned int* pnOffsetEnd,
                                                            BOOL bIncludeReturns)
{
    const unsigned char* pChar;
    unsigned int nOffset = nOffsetStart;
    pChar = pResourceData + nOffset;
    while (nOffset < nResourceSize && !(*pChar == '\n' || *pChar == '\r'))
    {
        pChar++;
        nOffset++;
    }
    if (bIncludeReturns == TRUE)
    {
        if (nOffset < nResourceSize)
        {
            if (*pChar == '\n')
            {
                pChar++;
                nOffset++;
                if (nOffset < nResourceSize && *pChar == '\r')
                {
                    pChar++;
                    nOffset++;
                }
            }
            else if (*pChar == '\r')
            {
                pChar++;
                nOffset++;
                if (nOffset < nResourceSize && *pChar == '\n')
                {
                    pChar++;
                    nOffset++;
                }
            }
        }
    }
    *pnOffsetEnd = nOffset;
    return (const char*)pChar;
}

// PC 0x00A3D490
int CVirtualMachineDebuggerInstance::GenerateFunctionIDFromInstructionPointer(int nInstructionPointer)
{
    for (int nFunction = 0; nFunction < m_nDebugFunctionNames; nFunction++)
    {
        if (nInstructionPointer >= m_pDebugFunctionBinaryStart[nFunction] &&
            nInstructionPointer < m_pDebugFunctionBinaryEnd[nFunction])
        {
            return nFunction;
        }
    }
    return -1;
}

// PC 0x00A3D4C0
int CVirtualMachineDebuggerInstance::GenerateLineNumberFromInstructionPointer(int nInstructionPointer, BOOL bExactCheck)
{
    int nIndex = 0;
    int nStep = m_nDebugLineNumbers >> 1;

    while (nIndex >= 0 && nIndex < m_nDebugLineNumbers)
    {
        BOOL bAboveStart = m_pDebugLineNumberBinaryStart[nIndex] <= nInstructionPointer;
        BOOL bBelowEnd;
        if (nIndex >= m_nDebugLineNumbers - 1)
        {
            bBelowEnd = TRUE;
        }
        else
        {
            bBelowEnd = m_pDebugLineNumberBinaryStart[nIndex + 1] > nInstructionPointer;
        }

        if (bAboveStart == TRUE && bBelowEnd == TRUE)
        {
            if (bExactCheck == TRUE)
            {
                if (m_pDebugLineNumberBinaryStart[nIndex] == nInstructionPointer)
                {
                    return nIndex;
                }
                return -1;
            }
            return nIndex;
        }

        if (bBelowEnd == FALSE)
        {
            nIndex += nStep;
            nStep >>= 1;
        }
        else if (bAboveStart == FALSE)
        {
            nIndex -= nStep;
            nStep >>= 1;
        }

        if (nStep < 1)
        {
            nStep = 1;
        }
    }

    if (nIndex < 0)
    {
        return 0;
    }
    return m_nDebugLineNumbers - 1;
}

// PC 0x00A3D580
int CVirtualMachineDebuggerInstance::GetNextDebugVariable(int nFunctionID, int nInstructionPointer,
                                                          int nStackLocationToExceed)
{
    int nNextVariable = -1;
    int nLowestStackLocation = 0x7fffffff;
    for (int nVariable = 0; nVariable < m_nDebugVariables; nVariable++)
    {
        BOOL bInScope = FALSE;
        if (m_pDebugVariableBinaryEnd[nVariable] != -1)
        {
            if (nInstructionPointer >= m_pDebugVariableBinaryStart[nVariable] &&
                nInstructionPointer <= m_pDebugVariableBinaryEnd[nVariable])
            {
                bInScope = TRUE;
            }
        }
        else
        {
            if (m_pDebugVariableBinaryStart[nVariable] >= m_pDebugFunctionBinaryStart[nFunctionID] &&
                m_pDebugVariableBinaryStart[nVariable] < m_pDebugFunctionBinaryEnd[nFunctionID])
            {
                bInScope = TRUE;
            }
        }

        if (bInScope == TRUE && m_pDebugVariableStackLocation[nVariable] > nStackLocationToExceed &&
            nLowestStackLocation > m_pDebugVariableStackLocation[nVariable])
        {
            nLowestStackLocation = m_pDebugVariableStackLocation[nVariable];
            nNextVariable = nVariable;
        }
    }
    return nNextVariable;
}

// PC 0x00A3D620
int CVirtualMachineDebuggerInstance::GenerateDebugVariableLocationForParameter(int nFunctionID, int nParameter)
{
    int nVariablesToSkip = m_pDebugFunctionParameters[nFunctionID] - nParameter;
    if (m_pDebugFunctionReturnTypeNames[nFunctionID] != L"v")
    {
        nVariablesToSkip++;
    }

    int nFunctionStart = m_pDebugFunctionBinaryStart[nFunctionID];
    for (int nVariable = 0; nVariable < m_nDebugVariables; nVariable++)
    {
        if (m_pDebugVariableBinaryStart[nVariable] == nFunctionStart)
        {
            nVariablesToSkip--;
            if (nVariablesToSkip == 0)
            {
                return nVariable;
            }
        }
    }
    return -1;
}

// PC 0x00A3D690
int CVirtualMachineDebuggerInstance::FindEmptyWatchViewEntry()
{
    int nEntry;
    for (nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
    {
        if (m_pDebugWatchViewEmpty[nEntry] == TRUE)
        {
            return nEntry;
        }
    }

    int nEmptyEntry = m_nDebugWatchViewArraySize;
    int nNewArraySize = m_nDebugWatchViewArraySize + 32;

    BOOL* pNewWatchViewEmpty = new BOOL[nNewArraySize];
    BOOL* pNewWatchViewTouched = new BOOL[nNewArraySize];
    BOOL* pNewWatchViewExpanded = new BOOL[nNewArraySize];
    int* pNewWatchViewStackLocations = new int[nNewArraySize];
    ECString* pNewWatchViewVariableNames = new ECString[nNewArraySize];
    ECString* pNewWatchViewTypeNames = new ECString[nNewArraySize];
    ECString* pNewWatchViewLineNumbers = new ECString[nNewArraySize];
    ECString* pNewWatchViewVariableValues = new ECString[nNewArraySize];

    for (nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
    {
        pNewWatchViewEmpty[nEntry] = m_pDebugWatchViewEmpty[nEntry];
        pNewWatchViewTouched[nEntry] = m_pDebugWatchViewTouched[nEntry];
        pNewWatchViewExpanded[nEntry] = m_pDebugWatchViewExpanded[nEntry];
        pNewWatchViewStackLocations[nEntry] = m_pDebugWatchViewStackLocations[nEntry];
        pNewWatchViewVariableNames[nEntry] = m_pDebugWatchViewVariableNames[nEntry];
        pNewWatchViewTypeNames[nEntry] = m_pDebugWatchViewTypeNames[nEntry];
        pNewWatchViewLineNumbers[nEntry] = m_pDebugWatchViewLineNumbers[nEntry];
        pNewWatchViewVariableValues[nEntry] = m_pDebugWatchViewVariableValues[nEntry];
    }

    for (nEntry = m_nDebugWatchViewArraySize; nEntry < nNewArraySize; nEntry++)
    {
        pNewWatchViewEmpty[nEntry] = TRUE;
        pNewWatchViewTouched[nEntry] = FALSE;
        pNewWatchViewExpanded[nEntry] = FALSE;
        pNewWatchViewStackLocations[nEntry] = -1;
        pNewWatchViewVariableNames[nEntry] = L"";
        pNewWatchViewTypeNames[nEntry] = L"";
        pNewWatchViewLineNumbers[nEntry] = L"";
        pNewWatchViewVariableValues[nEntry] = L"";
    }

    if (m_pDebugWatchViewEmpty != NULL)
    {
        delete[] m_pDebugWatchViewEmpty;
    }
    if (m_pDebugWatchViewTouched != NULL)
    {
        delete[] m_pDebugWatchViewTouched;
    }
    if (m_pDebugWatchViewExpanded != NULL)
    {
        delete[] m_pDebugWatchViewExpanded;
    }
    if (m_pDebugWatchViewStackLocations != NULL)
    {
        delete[] m_pDebugWatchViewStackLocations;
    }
    if (m_pDebugWatchViewVariableNames != NULL)
    {
        delete[] m_pDebugWatchViewVariableNames;
    }
    if (m_pDebugWatchViewTypeNames != NULL)
    {
        delete[] m_pDebugWatchViewTypeNames;
    }
    if (m_pDebugWatchViewLineNumbers != NULL)
    {
        delete[] m_pDebugWatchViewLineNumbers;
    }
    if (m_pDebugWatchViewVariableValues != NULL)
    {
        delete[] m_pDebugWatchViewVariableValues;
    }

    m_nDebugWatchViewArraySize = nNewArraySize;
    m_pDebugWatchViewEmpty = pNewWatchViewEmpty;
    m_pDebugWatchViewTouched = pNewWatchViewTouched;
    m_pDebugWatchViewExpanded = pNewWatchViewExpanded;
    m_pDebugWatchViewStackLocations = pNewWatchViewStackLocations;
    m_pDebugWatchViewVariableNames = pNewWatchViewVariableNames;
    m_pDebugWatchViewTypeNames = pNewWatchViewTypeNames;
    m_pDebugWatchViewLineNumbers = pNewWatchViewLineNumbers;
    m_pDebugWatchViewVariableValues = pNewWatchViewVariableValues;

    return nEmptyEntry;
}

// PC 0x00A3DC20
int CVirtualMachineDebuggerInstance::FindWatchViewEntry(ECString* psVariableName, ECString* psTypeName, int nStackLocation)
{
    for (int nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
    {
        if (m_pDebugWatchViewEmpty[nEntry] == FALSE && m_pDebugWatchViewVariableNames[nEntry] == *psVariableName &&
            m_pDebugWatchViewTypeNames[nEntry] == *psTypeName &&
            m_pDebugWatchViewStackLocations[nEntry] == nStackLocation)
        {
            return nEntry;
        }
    }
    return -1;
}

// PC 0x00A3DCA0
CVirtualMachineDebuggerInstance::CVirtualMachineDebuggerInstance()
{
    m_pDebugInputMessageBuffer = NULL;
    m_nDebugInputMessageSize = 0;
    m_pDebugOutputMessageBuffer = NULL;
    m_nDebugOutputMessageSize = 0;

    m_nDebugSourceFileNames = 0;
    m_pDebugSourceFileNames = NULL;

    m_nDebugStructureDefines = 0;
    m_pDebugStructureNames = NULL;
    m_pDebugStructureFields = NULL;
    m_ppDebugStructureFieldNames = NULL;
    m_ppDebugStructureTypeNames = NULL;

    m_nDebugFunctionNames = 0;
    m_pDebugFunctionNames = NULL;
    m_pDebugFunctionBinaryStart = NULL;
    m_pDebugFunctionBinaryEnd = NULL;
    m_pDebugFunctionReturnTypeNames = NULL;
    m_pDebugFunctionParameters = NULL;
    m_ppDebugFunctionParamTypeNames = NULL;

    m_nDebugVariables = 0;
    m_pDebugVariableBinaryStart = NULL;
    m_pDebugVariableBinaryEnd = NULL;
    m_pDebugVariableStackLocation = NULL;
    m_pDebugVariableTypeNames = NULL;
    m_pDebugVariableNames = NULL;

    m_nDebugLineNumbers = 0;
    m_pDebugLineNumberFileName = NULL;
    m_pDebugLineNumberCodeLine = NULL;
    m_pDebugLineNumberBinaryStart = NULL;
    m_pDebugLineNumberBinaryEnd = NULL;

    m_sCurrentSourceFileName = L"";

    m_nDebugWatchViewArraySize = 0;
    m_pDebugWatchViewEmpty = NULL;
    m_pDebugWatchViewTouched = NULL;
    m_pDebugWatchViewExpanded = NULL;
    m_pDebugWatchViewStackLocations = NULL;
    m_pDebugWatchViewVariableNames = NULL;
    m_pDebugWatchViewTypeNames = NULL;
    m_pDebugWatchViewLineNumbers = NULL;
    m_pDebugWatchViewVariableValues = NULL;
}

// PC 0x00A3DDA0
CVirtualMachineDebuggerInstance::~CVirtualMachineDebuggerInstance()
{
    if (m_pDebugSourceFileNames != NULL)
    {
        delete[] m_pDebugSourceFileNames;
    }

    if (m_nDebugStructureDefines > 0)
    {
        if (m_pDebugStructureNames != NULL)
        {
            delete[] m_pDebugStructureNames;
        }
        if (m_pDebugStructureFields != NULL)
        {
            delete[] m_pDebugStructureFields;
        }
        if (m_ppDebugStructureFieldNames != NULL)
        {
            for (int nStructure = 0; nStructure < m_nDebugStructureDefines; nStructure++)
            {
                if (m_ppDebugStructureFieldNames[nStructure] != NULL)
                {
                    delete[] m_ppDebugStructureFieldNames[nStructure];
                    m_ppDebugStructureFieldNames[nStructure] = NULL;
                }
            }
            delete[] m_ppDebugStructureFieldNames;
        }
        if (m_ppDebugStructureTypeNames != NULL)
        {
            for (int nStructure = 0; nStructure < m_nDebugStructureDefines; nStructure++)
            {
                if (m_ppDebugStructureTypeNames[nStructure] != NULL)
                {
                    delete[] m_ppDebugStructureTypeNames[nStructure];
                    m_ppDebugStructureTypeNames[nStructure] = NULL;
                }
            }
            delete[] m_ppDebugStructureTypeNames;
        }
        m_nDebugStructureDefines = 0;
    }

    if (m_nDebugFunctionNames > 0)
    {
        if (m_pDebugFunctionNames != NULL)
        {
            delete[] m_pDebugFunctionNames;
        }
        if (m_pDebugFunctionBinaryStart != NULL)
        {
            delete[] m_pDebugFunctionBinaryStart;
        }
        if (m_pDebugFunctionBinaryEnd != NULL)
        {
            delete[] m_pDebugFunctionBinaryEnd;
        }
        if (m_pDebugFunctionReturnTypeNames != NULL)
        {
            delete[] m_pDebugFunctionReturnTypeNames;
        }
        if (m_pDebugFunctionParameters != NULL)
        {
            delete[] m_pDebugFunctionParameters;
        }
        if (m_ppDebugFunctionParamTypeNames != NULL)
        {
            for (int nFunction = 0; nFunction < m_nDebugFunctionNames; nFunction++)
            {
                if (m_ppDebugFunctionParamTypeNames[nFunction] != NULL)
                {
                    delete[] m_ppDebugFunctionParamTypeNames[nFunction];
                    m_ppDebugFunctionParamTypeNames[nFunction] = NULL;
                }
            }
            delete[] m_ppDebugFunctionParamTypeNames;
        }
        m_nDebugFunctionNames = 0;
    }

    if (m_pDebugVariableBinaryStart != NULL)
    {
        delete[] m_pDebugVariableBinaryStart;
    }
    if (m_pDebugVariableBinaryEnd != NULL)
    {
        delete[] m_pDebugVariableBinaryEnd;
    }
    if (m_pDebugVariableStackLocation != NULL)
    {
        delete[] m_pDebugVariableStackLocation;
    }
    if (m_pDebugVariableTypeNames != NULL)
    {
        delete[] m_pDebugVariableTypeNames;
    }
    if (m_pDebugVariableNames != NULL)
    {
        delete[] m_pDebugVariableNames;
    }

    if (m_pDebugLineNumberFileName != NULL)
    {
        delete[] m_pDebugLineNumberFileName;
    }
    if (m_pDebugLineNumberCodeLine != NULL)
    {
        delete[] m_pDebugLineNumberCodeLine;
    }
    if (m_pDebugLineNumberBinaryStart != NULL)
    {
        delete[] m_pDebugLineNumberBinaryStart;
    }
    if (m_pDebugLineNumberBinaryEnd != NULL)
    {
        delete[] m_pDebugLineNumberBinaryEnd;
    }

    if (m_pDebugWatchViewEmpty != NULL)
    {
        delete[] m_pDebugWatchViewEmpty;
    }
    if (m_pDebugWatchViewTouched != NULL)
    {
        delete[] m_pDebugWatchViewTouched;
    }
    if (m_pDebugWatchViewExpanded != NULL)
    {
        delete[] m_pDebugWatchViewExpanded;
    }
    if (m_pDebugWatchViewStackLocations != NULL)
    {
        delete[] m_pDebugWatchViewStackLocations;
    }
    if (m_pDebugWatchViewVariableNames != NULL)
    {
        delete[] m_pDebugWatchViewVariableNames;
    }
    if (m_pDebugWatchViewTypeNames != NULL)
    {
        delete[] m_pDebugWatchViewTypeNames;
    }
    if (m_pDebugWatchViewLineNumbers != NULL)
    {
        delete[] m_pDebugWatchViewLineNumbers;
    }
    if (m_pDebugWatchViewVariableValues != NULL)
    {
        delete[] m_pDebugWatchViewVariableValues;
    }
}

// PC 0x00A3E1B0
int CVirtualMachineScriptSource::LoadScriptSource(const ECString& sFileName, const unsigned char** ppScriptSource,
                                                  unsigned int* pnScriptSourceSize, CVirtualMachine* pVMachine)
{
    ECString sResourceName(sFileName.CStr());
    if (pVMachine != NULL)
    {
        sResourceName += pVMachine->m_sScriptPath;
    }
    ResourceProxy::operator=(WorldDatabase::DemandResource(sResourceName));
    if (m_pResource == NULL)
    {
        return VM_ERROR_SCRIPT_SOURCE_NOT_FOUND;
    }
    *ppScriptSource = (const unsigned char*)GetData();
    *pnScriptSourceSize = GetSize();
    return 0;
}

void CVirtualMachineScriptSource::UnloadScriptSource()
{
    Release();
}

// PC 0x00A3E2C0
int CVirtualMachineDebuggerInstance::GenerateTypeSize(ECString* pNDBString)
{
    if (pNDBString->GetLength() == 0)
    {
        return 4;
    }

    char szType[2];
    WideCharToMultiByte(CP_ACP, 0, pNDBString->CStr(), 2, szType, 2, NULL, NULL);
    char cType = szType[0];
    if (cType == 'i' || cType == 'f' || cType == 'o' || cType == 's' || cType == 'e')
    {
        return 4;
    }

    if (cType == 't')
    {
        int nStructure = _wtol(pNDBString->CStr() + 1);
        int nFields = m_pDebugStructureFields[nStructure];
        int nSize = 0;
        for (int nField = 0; nField < nFields; nField++)
        {
            nSize += GenerateTypeSize(&m_ppDebugStructureTypeNames[nStructure][nField]);
        }
        return nSize;
    }

    if (cType == 'v')
    {
        return 0;
    }

    return 4;
}

// PC 0x00A3E3A0
ECString CVirtualMachineDebuggerInstance::GenerateTypeName(ECString* pNDBString)
{
    if (pNDBString->GetLength() != 0)
    {
        char szType[3];
        WideCharToMultiByte(CP_ACP, 0, pNDBString->CStr(), 3, szType, 3, NULL, NULL);
        char cType = szType[0];
        if (cType == 'v')
        {
            return L"void";
        }
        if (cType == 'i')
        {
            return L"int";
        }
        if (cType == 'f')
        {
            return L"float";
        }
        if (cType == 'o')
        {
            return L"object";
        }
        if (cType == 's')
        {
            return L"string";
        }
        if (cType == 'e')
        {
            return GetVMachine()->m_pCmdImplementer->GetGameDefinedStructureName(szType[1] - '0');
        }
        if (cType == 't')
        {
            int nStructure = _wtol(pNDBString->CStr() + 1);
            return ECString(L"struct ") + m_pDebugStructureNames[nStructure];
        }
    }
    return L"";
}

// PC 0x00A3E500
ECString CVirtualMachineDebuggerInstance::GenerateTypeValueFromStackLocation(int nStackLocation, ECString* pTypeString)
{
    ECString sValue(L"{}");
    if (pTypeString->GetLength() == 0)
    {
        return sValue;
    }

    char szType[2];
    WideCharToMultiByte(CP_ACP, 0, pTypeString->CStr(), 2, szType, 2, NULL, NULL);
    char cType = szType[0];
    if (cType == 'i')
    {
        sValue.Format(L"%d", GetVMachine()->m_cRunTimeStack.m_pValues[nStackLocation].m_nInteger);
    }
    else if (cType == 'f')
    {
        sValue.Format(L"%f", GetVMachine()->m_cRunTimeStack.m_pValues[nStackLocation].m_fFloat);
    }
    else if (cType == 'o')
    {
        sValue.Format(L"%08x", GetVMachine()->m_cRunTimeStack.m_pValues[nStackLocation].m_oidObject);
    }
    else if (cType == 's')
    {
        sValue.Format(L"%c%s%c", L'"', GetVMachine()->m_cRunTimeStack.m_pValues[nStackLocation].m_pString->CStr(), L'"');
    }
    return sValue;
}

// PC 0x00A3E6A0
int CVirtualMachineDebuggerInstance::GenerateStackSizeAtInstructionPointer(int nFunctionID, int nInstructionPointer)
{
    int nVariable;
    int nStackSize = 0;
    for (nVariable = 0; nVariable < m_nDebugVariables; nVariable++)
    {
        if (m_pDebugVariableBinaryEnd[nVariable] != -1)
        {
            if (nInstructionPointer >= m_pDebugVariableBinaryStart[nVariable] &&
                nInstructionPointer <= m_pDebugVariableBinaryEnd[nVariable])
            {
                nStackSize += GenerateTypeSize(&m_pDebugVariableTypeNames[nVariable]);
            }
        }
        else
        {
            if (m_pDebugVariableBinaryStart[nVariable] >= m_pDebugFunctionBinaryStart[nFunctionID] &&
                m_pDebugVariableBinaryStart[nVariable] < m_pDebugFunctionBinaryEnd[nFunctionID])
            {
                nStackSize += GenerateTypeSize(&m_pDebugVariableTypeNames[nVariable]);
            }
        }
    }

    if (m_pDebugFunctionNames[nFunctionID].CompareNoCase(L"#globals") == TRUE)
    {
        for (int nFunction = 0; nFunction < m_nDebugFunctionNames; nFunction++)
        {
            if (m_pDebugFunctionNames[nFunction].CompareNoCase(L"main") == TRUE)
            {
                if (m_pDebugFunctionReturnTypeNames[nFunction].CompareNoCase(L"v") == TRUE)
                {
                    break;
                }
            }
        }
        nStackSize += 4;
    }

    return nStackSize;
}

// PC 0x00A3E790
ECString CVirtualMachineDebuggerInstance::GenerateCallStackParameterView(int nStackLocation, ECString* psVariableName,
                                                                        ECString* psTypeName)
{
    ECString sParameterView;
    sParameterView.Format(L"%s %s = %s", GenerateTypeName(psTypeName).CStr(), psVariableName->CStr(),
                          GenerateTypeValueFromStackLocation(nStackLocation, psTypeName).CStr());
    return sParameterView;
}

// PC 0x00A3E890
ECString CVirtualMachineDebuggerInstance::GenerateCallStackView(int nFunctionID, int nInstructionPointer, int nStackPointer)
{
    int nLineNumber = GenerateLineNumberFromInstructionPointer(nInstructionPointer, FALSE);
    int nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, nInstructionPointer);
    ECString sCallStackView;
    ECString sParameters;

    int nParameters = m_pDebugFunctionParameters[nFunctionID];
    for (int nParameter = 0; nParameter < nParameters; nParameter++)
    {
        int nVariable = GenerateDebugVariableLocationForParameter(nFunctionID, nParameter);
        int nStackLocation = nStackPointer - (nStackSize >> 2);
        nStackLocation += m_pDebugVariableStackLocation[nVariable] >> 2;
        sParameters = sParameters + GenerateCallStackParameterView(nStackLocation, &m_pDebugVariableNames[nVariable],
                                                                   &m_ppDebugFunctionParamTypeNames[nFunctionID][nParameter]);
        if (nParameter < nParameters - 1)
        {
            sParameters = sParameters + L", ";
        }
    }

    if (m_pDebugFunctionNames[nFunctionID].ComparePrefixNoCase(L"#", 1) == TRUE)
    {
        sCallStackView.Format(L"%s", m_pDebugFunctionNames[nFunctionID].CStr());
    }
    else
    {
        sCallStackView.Format(L"%s %s(%s) at line %d", GenerateTypeName(&m_pDebugFunctionReturnTypeNames[nFunctionID]).CStr(),
                              m_pDebugFunctionNames[nFunctionID].CStr(), sParameters.CStr(),
                              m_pDebugLineNumberCodeLine[nLineNumber]);
    }
    return sCallStackView;
}

// PC 0x00A3EB50
void CVirtualMachineDebuggerInstance::SendCallStackWindowUpdateCommands()
{
    int nEntry = 0;
    int nFunctionID = GenerateFunctionIDFromInstructionPointer(*m_pnInstructionPointer);
    int nStackPointer = GetVMachine()->m_cRunTimeStack.m_nStackPointer;
    int nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, *m_pnInstructionPointer);
    ECString sCallStackView = GenerateCallStackView(nFunctionID, *m_pnInstructionPointer, nStackPointer);
    nStackPointer -= nStackSize >> 2;

    int nInstructPtrLevel = GetVMachine()->GetInstructPtrLevel() - 1;

    m_pDebugOutputMessageBuffer[0] = 'G';
    m_pDebugOutputMessageBuffer[1] = '2';
    m_pDebugOutputMessageBuffer[2] = 'C';
    m_pDebugOutputMessageBuffer[3] = 'e';
    m_nDebugOutputMessageSize = 4;

    while (nInstructPtrLevel >= 1)
    {
        int nLength = sCallStackView.GetLength();
        nEntry++;

        m_pDebugOutputMessageBuffer[0] = 'G';
        m_pDebugOutputMessageBuffer[1] = '2';
        m_pDebugOutputMessageBuffer[2] = 'L';
        m_pDebugOutputMessageBuffer[3] = 'i';
        m_pDebugOutputMessageBuffer[4] = (char)((nEntry & 0xff000000) >> 24);
        m_pDebugOutputMessageBuffer[5] = (char)((nEntry >> 16) & 0xff);
        m_pDebugOutputMessageBuffer[6] = (char)((nEntry >> 8) & 0xff);
        m_pDebugOutputMessageBuffer[7] = (char)(nEntry & 0xff);
        m_pDebugOutputMessageBuffer[8] = 's';
        m_pDebugOutputMessageBuffer[9] = (char)((nLength & 0xff000000) >> 24);
        m_pDebugOutputMessageBuffer[10] = (char)((nLength >> 16) & 0xff);
        m_pDebugOutputMessageBuffer[11] = (char)((nLength >> 8) & 0xff);
        m_pDebugOutputMessageBuffer[12] = (char)(nLength & 0xff);
        memcpy(&m_pDebugOutputMessageBuffer[13], sCallStackView.ToAnsi().c_str(), nLength);
        m_pDebugOutputMessageBuffer[13 + nLength] = 'e';
        m_nDebugOutputMessageSize = nLength + 14;
        GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);

        int nInstructionPointer = GetVMachine()->m_anRunTimeInstructPtr[nInstructPtrLevel];
        nFunctionID = GenerateFunctionIDFromInstructionPointer(nInstructionPointer);
        if (nFunctionID == -1 || nInstructionPointer == -1)
        {
            nInstructPtrLevel = 0;
        }
        else
        {
            nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, nInstructionPointer);
            sCallStackView = GenerateCallStackView(nFunctionID, nInstructionPointer, nStackPointer);
            nStackPointer -= nStackSize >> 2;
            nInstructPtrLevel--;
        }
    }
}

// PC 0x00A3EDB0
void CVirtualMachineDebuggerInstance::SendWatchWindowEntry(ECString* psLineNumber, ECString* psVariableName,
                                                           ECString* psVariableValue, ECString* psTypeName,
                                                           int nStackLocation)
{
    int nExpandState = 0;
    int nLength;
    int nCount;
    char cType;
    int nEntry = FindWatchViewEntry(psVariableName, psTypeName, nStackLocation);
    if (psTypeName != NULL && psTypeName->CStr() != NULL)
    {
        char szType[2];
        WideCharToMultiByte(CP_ACP, 0, psTypeName->CStr(), 2, szType, 2, NULL, NULL);
        cType = szType[0];
        if (cType == 'o' || cType == 'e' || cType == 't')
        {
            nExpandState = 1;
            if (nEntry != -1 && m_pDebugWatchViewExpanded[nEntry] == TRUE)
            {
                nExpandState = 2;
            }
        }
    }

    BOOL bValueChanged = FALSE;
    if (nEntry != -1 && m_pDebugWatchViewVariableValues[nEntry] != *psVariableValue)
    {
        bValueChanged = TRUE;
    }

    m_pDebugOutputMessageBuffer[0] = 'G';
    m_pDebugOutputMessageBuffer[1] = '3';
    m_pDebugOutputMessageBuffer[2] = 'L';
    int nSize = 3;
    nLength = psLineNumber->GetLength();
    m_pDebugOutputMessageBuffer[3] = 's';
    m_pDebugOutputMessageBuffer[4] = (char)((nLength & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[5] = (char)((nLength >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[6] = (char)((nLength >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[7] = (char)(nLength & 0xff);
    memcpy(&m_pDebugOutputMessageBuffer[8], psLineNumber->ToAnsi().c_str(), nLength);
    nSize += nLength + 5;

    m_pDebugOutputMessageBuffer[nSize] = 'i';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((nExpandState & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((nExpandState >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((nExpandState >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(nExpandState & 0xff);
    nSize += 5;

    std::string sVariableValue = psVariableValue->ToAnsi();
    nLength = (int)sVariableValue.length();
    m_pDebugOutputMessageBuffer[nSize] = 's';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((nLength & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((nLength >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((nLength >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(nLength & 0xff);
    memcpy(m_pDebugOutputMessageBuffer + nSize + 5, sVariableValue.c_str(), nLength);
    nSize += nLength + 5;

    m_pDebugOutputMessageBuffer[nSize] = 'i';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((bValueChanged & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((bValueChanged >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((bValueChanged >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(bValueChanged & 0xff);
    nSize += 5;

    if (nLength >= VM_DEBUG_MESSAGE_BUFFER_SIZE - 6 - nSize)
    {
        nLength = VM_DEBUG_MESSAGE_BUFFER_SIZE - 6 - nSize;
    }
    m_pDebugOutputMessageBuffer[nSize] = 's';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((nLength & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((nLength >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((nLength >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(nLength & 0xff);
    memcpy(m_pDebugOutputMessageBuffer + nSize + 5, sVariableValue.c_str(), nLength);
    nSize += nLength + 5;

    m_pDebugOutputMessageBuffer[nSize] = 'e';
    nSize++;
    m_nDebugOutputMessageSize = nSize;
    GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);

    if (nEntry == -1)
    {
        nEntry = FindEmptyWatchViewEntry();
        m_pDebugWatchViewEmpty[nEntry] = FALSE;
        m_pDebugWatchViewExpanded[nEntry] = FALSE;
        m_pDebugWatchViewStackLocations[nEntry] = nStackLocation;
        m_pDebugWatchViewVariableNames[nEntry] = *psVariableName;
        m_pDebugWatchViewTypeNames[nEntry] = *psTypeName;
        m_pDebugWatchViewLineNumbers[nEntry] = *psLineNumber;
        m_pDebugWatchViewVariableValues[nEntry] = *psVariableValue;
    }
    else
    {
        m_pDebugWatchViewStackLocations[nEntry] = nStackLocation;
        m_pDebugWatchViewVariableNames[nEntry] = *psVariableName;
        m_pDebugWatchViewTypeNames[nEntry] = *psTypeName;
        m_pDebugWatchViewLineNumbers[nEntry] = *psLineNumber;
        m_pDebugWatchViewVariableValues[nEntry] = *psVariableValue;
    }

    if (psTypeName != NULL && psTypeName->CStr() != NULL)
    {
        char szType[2];
        WideCharToMultiByte(CP_ACP, 0, psTypeName->CStr(), 2, szType, 2, NULL, NULL);
        cType = szType[0];
        if (cType == 'o' || cType == 'e')
        {
            int nEntries = VM_DEBUG_MAX_WATCH_SUBENTRIES;
            ECString** ppNames = new ECString*[nEntries];
            ECString** ppValues = new ECString*[nEntries];

            if (cType == 'o')
            {
                if (m_pDebugWatchViewExpanded[nEntry] == TRUE)
                {
                    if (nStackLocation >= 0)
                    {
                        GetVMachine()->m_pCmdImplementer->GetObjectWatchView(
                            GetVMachine()->m_cRunTimeStack.m_pValues[nStackLocation].m_oidObject, &nEntries, ppNames,
                            ppValues);
                    }
                    else
                    {
                        unsigned long oidObject = 0;
                        for (unsigned int nDigit = 0; nDigit < 8; nDigit++)
                        {
                            char cDigit = (char)psVariableValue->c_str()[nDigit];
                            int nValue = 0;
                            if (cDigit >= '0' && cDigit <= '9')
                            {
                                nValue = cDigit - '0';
                            }
                            else if (cDigit >= 'A' && cDigit <= 'F')
                            {
                                nValue = cDigit - 'A' + 10;
                            }
                            else if (cDigit >= 'a' && cDigit <= 'f')
                            {
                                nValue = cDigit - 'a' + 10;
                            }
                            oidObject = oidObject * 16 + nValue;
                        }
                        GetVMachine()->m_pCmdImplementer->GetObjectWatchView(oidObject, &nEntries, ppNames, ppValues);
                    }

                    for (nCount = 0; nCount < nEntries; nCount++)
                    {
                        ECString sSubLineNumber;
                        sSubLineNumber.Format(L"%s.%d", psLineNumber->c_str(), nCount + 1);
                        ECString sTypeName = L"s";
                        SendWatchWindowEntry(&sSubLineNumber, ppNames[nCount], ppValues[nCount], &sTypeName, -1);
                        delete ppNames[nCount];
                        delete ppValues[nCount];
                    }
                }
            }
            else if (cType == 'e' && m_pDebugWatchViewExpanded[nEntry] == TRUE)
            {
                char szEngineType[3];
                WideCharToMultiByte(CP_ACP, 0, psTypeName->CStr(), 3, szEngineType, 3, NULL, NULL);
                GetVMachine()->m_pCmdImplementer->GetEngineStructureWatchView(
                    szEngineType[1] - '0', GetVMachine()->m_cRunTimeStack.m_pValues[nStackLocation].m_pEngineStructure,
                    &nEntries, ppNames, ppValues);

                for (nCount = 0; nCount < nEntries; nCount++)
                {
                    ECString sSubLineNumber;
                    sSubLineNumber.Format(L"%s.%d", psLineNumber->c_str(), nCount + 1);
                    ECString sTypeName = L"s";
                    SendWatchWindowEntry(&sSubLineNumber, ppNames[nCount], ppValues[nCount], &sTypeName, -1);
                    delete ppNames[nCount];
                    delete ppValues[nCount];
                }
            }

            delete[] ppNames;
            delete[] ppValues;
        }
    }

    m_pDebugWatchViewTouched[nEntry] = TRUE;

    if (psTypeName != NULL && psTypeName->CStr() != NULL)
    {
        char szType[2];
        WideCharToMultiByte(CP_ACP, 0, psTypeName->CStr(), 2, szType, 2, NULL, NULL);
        if (szType[0] == 't')
        {
            m_pDebugWatchViewExpanded[nEntry] = TRUE;
            int nStructure = _wtol(psTypeName->CStr() + 1);
            int nFields = m_pDebugStructureFields[nStructure];
            int nOffset = 0;
            for (nCount = 0; nCount < nFields; nCount++)
            {
                ECString sSubLineNumber;
                sSubLineNumber.Format(L"%s.%d", psLineNumber->c_str(), nCount);
                int nFieldStackLocation = nStackLocation + (nOffset >> 2);
                ECString sValue = GenerateTypeValueFromStackLocation(nFieldStackLocation,
                                                                     &m_ppDebugStructureTypeNames[nStructure][nCount]);
                SendWatchWindowEntry(&sSubLineNumber, &m_ppDebugStructureFieldNames[nStructure][nCount], &sValue,
                                     &m_ppDebugStructureTypeNames[nStructure][nCount], nFieldStackLocation);
                nOffset += GenerateTypeSize(&m_ppDebugStructureTypeNames[nStructure][nCount]);
            }
        }
    }
}

// PC 0x00A3F6F0
void CVirtualMachineDebuggerInstance::SendWatchWindowUpdateCommands(int nActiveCallStackEntry)
{
    for (int nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
    {
        m_pDebugWatchViewTouched[nEntry] = FALSE;
    }

    m_pDebugOutputMessageBuffer[0] = 'G';
    m_pDebugOutputMessageBuffer[1] = '3';
    m_pDebugOutputMessageBuffer[2] = 'C';
    m_pDebugOutputMessageBuffer[3] = 'e';
    m_nDebugOutputMessageSize = 4;
    GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);

    int nInstructionPointer;
    if (nActiveCallStackEntry == 0)
    {
        nInstructionPointer = *m_pnInstructionPointer;
    }
    else
    {
        if (nActiveCallStackEntry < 1)
        {
            return;
        }
        if (nActiveCallStackEntry <= GetVMachine()->GetInstructPtrLevel() - 1)
        {
            nInstructionPointer =
                GetVMachine()->m_anRunTimeInstructPtr[GetVMachine()->GetInstructPtrLevel() - nActiveCallStackEntry];
        }
        else
        {
            return;
        }
    }

    int nFunctionID = GenerateFunctionIDFromInstructionPointer(*m_pnInstructionPointer);
    int nStackPointer = GetVMachine()->m_cRunTimeStack.m_nStackPointer;
    int nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, *m_pnInstructionPointer);

    int nInstructPtrLevel = GetVMachine()->GetInstructPtrLevel();
    int nCallStackEntry = nActiveCallStackEntry;
    while (nCallStackEntry > 0)
    {
        nCallStackEntry--;
        nInstructPtrLevel--;
        nStackPointer -= nStackSize >> 2;
        int nCallInstructionPointer = GetVMachine()->m_anRunTimeInstructPtr[nInstructPtrLevel];
        nFunctionID = GenerateFunctionIDFromInstructionPointer(nCallInstructionPointer);
        nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, nCallInstructionPointer);
    }

    int nBaseStackPointer = nStackPointer - (nStackSize >> 2);
    int nLastStackLocation = (GenerateTypeSize(&m_pDebugFunctionReturnTypeNames[nFunctionID]) != 0) ? 0 : -1;
    int nWatchEntry = 1;

    {
        ECString sLineNumber;
        sLineNumber.Format(L"%d", nWatchEntry);
        ECString sVariableName = L"OBJECT_SELF";
        ECString sVariableValue;
        if (GetVMachine()->m_pCmdImplementer->m_bValidObject == TRUE)
        {
            sVariableValue.Format(L"%08x", GetVMachine()->m_pCmdImplementer->m_oidObject);
        }
        else
        {
            sVariableValue.Format(L"%08x", VM_OBJECT_INVALID);
        }
        ECString sTypeName = L"o";
        SendWatchWindowEntry(&sLineNumber, &sVariableName, &sVariableValue, &sTypeName, -1);
    }

    {
        ECString sTypeName;
        ECString sValue;

        int nParameters = m_pDebugFunctionParameters[nFunctionID];
        for (int nParameter = 0; nParameter < nParameters; nParameter++)
        {
            int nVariable = GenerateDebugVariableLocationForParameter(nFunctionID, nParameter);
            int nStackLocation = nBaseStackPointer + (m_pDebugVariableStackLocation[nVariable] >> 2);
            BOOL bResult = m_pDebugVariableStackLocation[nVariable] > nLastStackLocation;
            if (bResult)
            {
                nLastStackLocation = m_pDebugVariableStackLocation[nVariable];
            }
            nWatchEntry++;
            ECString sVariableValue = GenerateTypeValueFromStackLocation(
                nStackLocation, &m_ppDebugFunctionParamTypeNames[nFunctionID][nParameter]);
            ECString sLineNumber;
            sLineNumber.Format(L"%d", nWatchEntry);
            SendWatchWindowEntry(&sLineNumber, &m_pDebugVariableNames[nVariable], &sVariableValue,
                                 &m_ppDebugFunctionParamTypeNames[nFunctionID][nParameter], nStackLocation);
        }

        int nVariable = GetNextDebugVariable(nFunctionID, nInstructionPointer, nLastStackLocation);
        while (nVariable != -1)
        {
            int nVariableStackLocation = m_pDebugVariableStackLocation[nVariable];
            int nStackLocation = nBaseStackPointer + (nVariableStackLocation >> 2);
            nWatchEntry++;
            ECString sVariableValue =
                GenerateTypeValueFromStackLocation(nStackLocation, &m_pDebugVariableTypeNames[nVariable]);
            ECString sLineNumber;
            sLineNumber.Format(L"%d", nWatchEntry);
            SendWatchWindowEntry(&sLineNumber, &m_pDebugVariableNames[nVariable], &sVariableValue,
                                 &m_pDebugVariableTypeNames[nVariable], nStackLocation);
            nVariable = GetNextDebugVariable(nFunctionID, nInstructionPointer, nVariableStackLocation);
        }
    }
    for (int nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
    {
        if (m_pDebugWatchViewEmpty[nEntry] == FALSE && m_pDebugWatchViewTouched[nEntry] == FALSE)
        {
            m_pDebugWatchViewEmpty[nEntry] = TRUE;
        }
    }
}

// PC 0x00A3FC30
void CVirtualMachineDebuggerInstance::SendLabelsAndKeywords()
{
    for (int nEngineStructure = 0; nEngineStructure < 10; nEngineStructure++)
    {
        ECString sStructureName = GetVMachine()->m_pCmdImplementer->GetGameDefinedStructureName(nEngineStructure);
        int nLength = sStructureName.GetLength();
        if (nLength > 0)
        {
            m_pDebugOutputMessageBuffer[0] = 'G';
            m_pDebugOutputMessageBuffer[1] = '1';
            m_pDebugOutputMessageBuffer[2] = 'K';
            m_pDebugOutputMessageBuffer[3] = 's';
            m_pDebugOutputMessageBuffer[4] = (char)((nLength & 0xff000000) >> 24);
            m_pDebugOutputMessageBuffer[5] = (char)((nLength >> 16) & 0xff);
            m_pDebugOutputMessageBuffer[6] = (char)((nLength >> 8) & 0xff);
            m_pDebugOutputMessageBuffer[7] = (char)(nLength & 0xff);
            memcpy(&m_pDebugOutputMessageBuffer[8], sStructureName.ToAnsi().c_str(), nLength);
            m_pDebugOutputMessageBuffer[8 + nLength] = 'e';
            m_nDebugOutputMessageSize = 9 + nLength;
            GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                  m_nDebugOutputMessageSize);
        }
    }

    ECString sLabelName;
    for (int nDebuggerLabel = 0; nDebuggerLabel < 8; nDebuggerLabel++)
    {
        sLabelName = GetVMachine()->m_pCmdImplementer->GetDebuggerLabelName(nDebuggerLabel);
        int nLength = sLabelName.GetLength();

        m_pDebugOutputMessageBuffer[0] = 'G';
        if (nDebuggerLabel == 0)
        {
            m_pDebugOutputMessageBuffer[1] = '2';
            m_pDebugOutputMessageBuffer[2] = 'T';
        }
        else if (nDebuggerLabel == 1)
        {
            m_pDebugOutputMessageBuffer[1] = '3';
            m_pDebugOutputMessageBuffer[2] = 'T';
        }
        else if (nDebuggerLabel == 2)
        {
            m_pDebugOutputMessageBuffer[1] = '3';
            m_pDebugOutputMessageBuffer[2] = 'O';
        }
        else if (nDebuggerLabel == 3)
        {
            m_pDebugOutputMessageBuffer[1] = '3';
            m_pDebugOutputMessageBuffer[2] = 'V';
        }
        else if (nDebuggerLabel == 4)
        {
            m_pDebugOutputMessageBuffer[1] = '4';
            m_pDebugOutputMessageBuffer[2] = 'E';
        }
        else if (nDebuggerLabel == 5)
        {
            m_pDebugOutputMessageBuffer[1] = '4';
            m_pDebugOutputMessageBuffer[2] = 'O';
        }
        else if (nDebuggerLabel == 6)
        {
            m_pDebugOutputMessageBuffer[1] = '4';
            m_pDebugOutputMessageBuffer[2] = 'I';
        }
        else
        {
            m_pDebugOutputMessageBuffer[1] = '4';
            m_pDebugOutputMessageBuffer[2] = 'G';
        }
        m_pDebugOutputMessageBuffer[3] = 's';
        m_pDebugOutputMessageBuffer[4] = (char)((nLength & 0xff000000) >> 24);
        m_pDebugOutputMessageBuffer[5] = (char)((nLength >> 16) & 0xff);
        m_pDebugOutputMessageBuffer[6] = (char)((nLength >> 8) & 0xff);
        m_pDebugOutputMessageBuffer[7] = (char)(nLength & 0xff);
        memcpy(&m_pDebugOutputMessageBuffer[8], sLabelName.ToAnsi().c_str(), nLength);
        m_pDebugOutputMessageBuffer[8 + nLength] = 'e';
        m_nDebugOutputMessageSize = 9 + nLength;
        GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);
    }
}

// PC 0x00A3FF30
void CVirtualMachineDebuggerInstance::SendCodeWindowUpdateCommands(ECString sDebugFileName, int nCodeLine)
{
    if (m_sCurrentSourceFileName == L"")
    {
        SendLabelsAndKeywords();
    }

    if (sDebugFileName != m_sCurrentSourceFileName)
    {
        m_pDebugOutputMessageBuffer[0] = 'G';
        m_pDebugOutputMessageBuffer[1] = '1';
        m_pDebugOutputMessageBuffer[2] = 'C';
        m_pDebugOutputMessageBuffer[3] = 'e';
        m_nDebugOutputMessageSize = 4;
        GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);

        m_pDebugOutputMessageBuffer[0] = 'G';
        m_pDebugOutputMessageBuffer[1] = '1';
        m_pDebugOutputMessageBuffer[2] = 'N';
        m_pDebugOutputMessageBuffer[3] = 'e';
        m_nDebugOutputMessageSize = 4;
        GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);

        const unsigned char* pScriptSource;
        unsigned int nScriptSourceSize;
        m_cCurrentSourceScriptSource.LoadScriptSource(sDebugFileName, &pScriptSource, &nScriptSourceSize, m_pVMachine);

        int nLine = 0;
        unsigned int nOffset = 0;
        while (nOffset < nScriptSourceSize)
        {
            unsigned int nOffsetEnd;
            LoadScriptLine(pScriptSource, nScriptSourceSize, nOffset, &nOffsetEnd, FALSE);
            const unsigned char* pLine = &pScriptSource[nOffset];
            unsigned int nLength = nOffsetEnd - nOffset;
            if (nLength >= VM_DEBUG_MESSAGE_BUFFER_SIZE - 0x10)
            {
                nLength = VM_DEBUG_MESSAGE_BUFFER_SIZE - 0x10;
            }
            nLine++;

            m_pDebugOutputMessageBuffer[0] = 'G';
            m_pDebugOutputMessageBuffer[1] = '1';
            m_pDebugOutputMessageBuffer[2] = 'L';
            m_pDebugOutputMessageBuffer[3] = 'i';
            m_pDebugOutputMessageBuffer[4] = (char)((nLine & 0xff000000) >> 24);
            m_pDebugOutputMessageBuffer[5] = (char)((nLine >> 16) & 0xff);
            m_pDebugOutputMessageBuffer[6] = (char)((nLine >> 8) & 0xff);
            m_pDebugOutputMessageBuffer[7] = (char)(nLine & 0xff);
            m_pDebugOutputMessageBuffer[8] = 's';
            m_pDebugOutputMessageBuffer[9] = (char)((nLength & 0xff000000) >> 24);
            m_pDebugOutputMessageBuffer[10] = (char)((nLength >> 16) & 0xff);
            m_pDebugOutputMessageBuffer[11] = (char)((nLength >> 8) & 0xff);
            m_pDebugOutputMessageBuffer[12] = (char)(nLength & 0xff);
            memcpy(&m_pDebugOutputMessageBuffer[13], pLine, nLength);
            m_pDebugOutputMessageBuffer[13 + nLength] = 'e';
            m_nDebugOutputMessageSize = nLength + 14;
            GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);

            LoadScriptLine(pScriptSource, nScriptSourceSize, nOffset, &nOffset, TRUE);
        }

        m_cCurrentSourceScriptSource.UnloadScriptSource();
        m_sCurrentSourceFileName = sDebugFileName;

        m_pDebugOutputMessageBuffer[0] = 'G';
        m_pDebugOutputMessageBuffer[1] = '1';
        m_pDebugOutputMessageBuffer[2] = 'U';
        m_pDebugOutputMessageBuffer[3] = 'e';
        m_nDebugOutputMessageSize = 4;
        GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);
    }

    m_pDebugOutputMessageBuffer[0] = 'G';
    m_pDebugOutputMessageBuffer[1] = '1';
    m_pDebugOutputMessageBuffer[2] = 'D';
    m_pDebugOutputMessageBuffer[3] = 'i';
    m_pDebugOutputMessageBuffer[4] = (char)((nCodeLine & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[5] = (char)((nCodeLine >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[6] = (char)((nCodeLine >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[7] = (char)(nCodeLine & 0xff);
    m_pDebugOutputMessageBuffer[8] = 'e';
    m_nDebugOutputMessageSize = 9;
    GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer, m_nDebugOutputMessageSize);
}

// PC 0x00A40210
BOOL CVirtualMachineDebuggerInstance::DebuggerDisplayCurrentLocation(int nActiveCallStackEntry, BOOL bInternalDebug)
{
    int nInstructionPointer;
    if (nActiveCallStackEntry == 0)
    {
        nInstructionPointer = *m_pnInstructionPointer;
    }
    else
    {
        if (nActiveCallStackEntry < 1)
        {
            return FALSE;
        }
        if (nActiveCallStackEntry <= GetVMachine()->GetInstructPtrLevel() - 1)
        {
            nInstructionPointer =
                GetVMachine()->m_anRunTimeInstructPtr[GetVMachine()->GetInstructPtrLevel() - nActiveCallStackEntry];
        }
        else
        {
            return FALSE;
        }
    }

    if (bInternalDebug == TRUE)
    {
        if (*m_pnInstructionPointer == -1 || nInstructionPointer == -1)
        {
            return FALSE;
        }
        int nFunctionID = GenerateFunctionIDFromInstructionPointer(*m_pnInstructionPointer);
        if (nFunctionID == -1)
        {
            return FALSE;
        }
        if (m_pDebugFunctionNames[nFunctionID].ComparePrefixNoCase(L"#", 1) == TRUE)
        {
            return FALSE;
        }
    }

    int nLineNumber = GenerateLineNumberFromInstructionPointer(nInstructionPointer, FALSE);
    int nSourceFile = m_pDebugLineNumberFileName[nLineNumber];
    if (nSourceFile < 0 || nSourceFile >= m_nDebugSourceFileNames)
    {
        nSourceFile = 0;
    }
    ECString sSourceFileName = m_pDebugSourceFileNames[nSourceFile];

    int nCodeLine = m_pDebugLineNumberCodeLine[nLineNumber];
    SendCodeWindowUpdateCommands(sSourceFileName, nCodeLine);
    SendCallStackWindowUpdateCommands();

    if (bInternalDebug == FALSE)
    {
        for (int nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
        {
            m_pDebugWatchViewEmpty[nEntry] = TRUE;
        }
    }
    SendWatchWindowUpdateCommands(nActiveCallStackEntry);
    m_nActiveCallStackEntry = nActiveCallStackEntry;
    return TRUE;
}

// PC 0x00A403B0
BOOL CVirtualMachineDebuggerInstance::DebuggerSingleStep(BOOL bStepOver)
{
    BOOL bStepInto = (bStepOver != TRUE);
    CVirtualMachineScript* pScript = &GetVMachine()->m_aScripts[GetVMachine()->m_nRecursionLevel];
    CVirtualMachineDebuggingContext* pDebuggingContext = new CVirtualMachineDebuggingContext;
    pDebuggingContext->m_bStepInto = bStepInto;
    pDebuggingContext->m_bStepOver = bStepOver;
    pDebuggingContext->m_pDebuggerInstance = this;

    int nResult = GetVMachine()->ExecuteCode(m_pnInstructionPointer, (char*)pScript->m_pCode, pScript->m_nCodeSize,
                                           pDebuggingContext);
    delete pDebuggingContext;
    if (nResult < 0)
    {
        return FALSE;
    }
    return DebuggerDisplayCurrentLocation(0, TRUE);
}

// PC 0x00A40450
BOOL CVirtualMachineDebuggerInstance::ParseAndExecuteMessage(int* pnSize)
{
    if (m_pDebugInputMessageBuffer[*pnSize] == 'D')
    {
        if (m_pDebugInputMessageBuffer[*pnSize + 1] == '0' && m_pDebugInputMessageBuffer[*pnSize + 2] == 'X' &&
            m_pDebugInputMessageBuffer[*pnSize + 3] == 'e')
        {
            *pnSize += 4;
            return FALSE;
        }

        if (m_pDebugInputMessageBuffer[*pnSize + 1] == '2' && m_pDebugInputMessageBuffer[*pnSize + 2] == 'F')
        {
            *pnSize += 3;
            int nCallStackEntry;
            if (ReadIntegerFromInput(pnSize, &nCallStackEntry) == TRUE && m_pDebugInputMessageBuffer[*pnSize] == 'e')
            {
                *pnSize += 1;
                DebuggerDisplayCurrentLocation(nCallStackEntry - 1, FALSE);
                return TRUE;
            }
        }

        if (m_pDebugInputMessageBuffer[*pnSize + 1] == '3' && m_pDebugInputMessageBuffer[*pnSize + 2] == 'F')
        {
            *pnSize += 3;
            ECString sLineNumber;
            if (ReadStringFromInput(pnSize, &sLineNumber) == TRUE && m_pDebugInputMessageBuffer[*pnSize] == 'e')
            {
                *pnSize += 1;
                ToggleWatchWindowExpansion(sLineNumber);
                SendWatchWindowUpdateCommands(m_nActiveCallStackEntry);

                int nLength = sLineNumber.GetLength();
                if (nLength > 0)
                {
                    m_pDebugOutputMessageBuffer[0] = 'G';
                    m_pDebugOutputMessageBuffer[1] = '3';
                    m_pDebugOutputMessageBuffer[2] = 'S';
                    m_pDebugOutputMessageBuffer[3] = 's';
                    m_pDebugOutputMessageBuffer[4] = (char)((nLength & 0xff000000) >> 24);
                    m_pDebugOutputMessageBuffer[5] = (char)((nLength >> 16) & 0xff);
                    m_pDebugOutputMessageBuffer[6] = (char)((nLength >> 8) & 0xff);
                    m_pDebugOutputMessageBuffer[7] = (char)(nLength & 0xff);
                    memcpy(&m_pDebugOutputMessageBuffer[8], sLineNumber.ToAnsi().c_str(), nLength);
                    m_pDebugOutputMessageBuffer[8 + nLength] = 'e';
                    m_nDebugOutputMessageSize = 9 + nLength;
                    GetVMachine()->m_pCmdImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                          m_nDebugOutputMessageSize);
                }
                return TRUE;
            }
        }

        if (m_pDebugInputMessageBuffer[*pnSize + 1] == '4')
        {
            if (m_pDebugInputMessageBuffer[*pnSize + 2] == '1')
            {
                if (m_pDebugInputMessageBuffer[*pnSize + 3] == 'e')
                {
                    *pnSize += 4;
                    return FALSE;
                }
            }
            else if (m_pDebugInputMessageBuffer[*pnSize + 2] == '2')
            {
                if (m_pDebugInputMessageBuffer[*pnSize + 3] == 'e')
                {
                    *pnSize += 4;
                    return DebuggerSingleStep(FALSE);
                }
            }
            else if (m_pDebugInputMessageBuffer[*pnSize + 2] == '3')
            {
                if (m_pDebugInputMessageBuffer[*pnSize + 3] == 'e')
                {
                    *pnSize += 4;
                    return DebuggerSingleStep(TRUE);
                }
            }
        }
    }

    *pnSize = VM_DEBUG_MESSAGE_BUFFER_SIZE;
    return TRUE;
}

// PC 0x00A406D0
BOOL CVirtualMachineDebuggerInstance::DebuggerMainLoop()
{
    m_nDebugInputMessageSize = VM_DEBUG_MESSAGE_BUFFER_SIZE;
    if (GetVMachine()->m_pCmdImplementer->DebugGUIGetMessageFrom(&m_pDebugInputMessageBuffer,
                                                               &m_nDebugInputMessageSize) == TRUE)
    {
        int nSize = 0;
        do
        {
            if (ParseAndExecuteMessage(&nSize) == FALSE)
            {
                return FALSE;
            }
        } while (nSize < m_nDebugInputMessageSize);
        m_nDebugInputMessageSize = VM_DEBUG_MESSAGE_BUFFER_SIZE;
    }
    GetVMachine()->m_pCmdImplementer->DebugGUIUpdate();
    return TRUE;
}
