#include "script.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// PC 0x00697C00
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
    m_pVMachine->m_pCommandImplementer->DebugGUIStop();
}

// PC 0x00697C40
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

// PC 0x00697CB0
BOOL CVirtualMachineDebuggerInstance::ReadStringFromInput(int* pnSize, CExoString* psString)
{
    BOOL bResult = FALSE;
    if (m_pDebugInputMessageBuffer[*pnSize] == 's')
    {
        int nLength = ((m_pDebugInputMessageBuffer[*pnSize + 1] << 24) & 0xff000000) +
                      ((m_pDebugInputMessageBuffer[*pnSize + 2] << 16) & 0x00ff0000) +
                      ((m_pDebugInputMessageBuffer[*pnSize + 3] << 8) & 0x0000ff00) +
                      (m_pDebugInputMessageBuffer[*pnSize + 4] & 0x000000ff);
        *pnSize += 5;
        *psString = CExoString(&m_pDebugInputMessageBuffer[*pnSize], nLength);
        *pnSize += nLength;
        bResult = TRUE;
    }
    return bResult;
}

// PC 0x00697D70
void CVirtualMachineDebuggerInstance::ToggleWatchWindowExpansion(CExoString sLineNumber)
{
    for (int nEntry = 0; nEntry < m_nDebugWatchViewArraySize; nEntry++)
    {
        if (m_pDebugWatchViewEmpty[nEntry] == FALSE && m_pDebugWatchViewLineNumbers[nEntry] == sLineNumber)
        {
            m_pDebugWatchViewExpanded[nEntry] = (m_pDebugWatchViewExpanded[nEntry] == TRUE) ? FALSE : TRUE;
        }
    }
}

unsigned char* CVirtualMachineDebuggerInstance::LoadScriptLine(unsigned char* pResourceData, unsigned int nResourceSize,
                                                               unsigned int nOffsetStart, unsigned int* pnOffsetEnd,
                                                      BOOL bIncludeReturns)
{
    unsigned char* pChar = pResourceData + nOffsetStart;
    unsigned int nOffset = nOffsetStart;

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
    return pChar;
}

// PC 0x00697E10
char* CVirtualMachineDebuggerInstance::LoadDebugInfoLine(char* pResourceData, unsigned long nResourceSize,
                                                         unsigned long nOffsetStart, unsigned long* pnOffsetEnd)
{
    char* pChar;
    unsigned long nOffset = nOffsetStart;
    pChar = pResourceData + nOffset;
    while (nOffset < nResourceSize && !(*pChar == '\n' || *pChar == '\r'))
    {
        pChar++;
        nOffset++;
    }
    while (nOffset < nResourceSize && (*pChar == '\n' || *pChar == '\r'))
    {
        pChar++;
        nOffset++;
    }
    *pnOffsetEnd = nOffset;
    return pChar;
}

// PC 0x00697E60
BOOL CVirtualMachineDebuggerInstance::LoadDebugInfo(CVirtualMachineDebugLoader* pDebugLoader)
{
    char* pData = pDebugLoader->GetDebugInfoData();
    unsigned long nResourceSize = pDebugLoader->GetDebugInfoSize();

    char sString1[0x400];
    char sString2[0x400];
    unsigned long nOffset = 0;
    char* pLine = LoadDebugInfoLine(pData, nResourceSize, 0, &nOffset);

    int nSourceFileNames;
    int nStructureDefines;
    int nFunctionNames;
    int nVariables;
    int nLineNumbers;
    int nHeaderRead = sscanf(pLine, "%d %d %d %d %d", &nSourceFileNames, &nStructureDefines, &nFunctionNames,
                             &nVariables, &nLineNumbers);
    if (nHeaderRead != 5)
    {
        return FALSE;
    }

    delete[] m_pDebugSourceFileNames;
    if (nSourceFileNames > 0)
    {
        m_pDebugSourceFileNames = new CExoString[nSourceFileNames];
    }
    else
    {
        m_pDebugSourceFileNames = NULL;
    }
    int nSourceFile = 0;
    while (nOffset < nResourceSize && nSourceFile < nSourceFileNames)
    {
        pLine = LoadDebugInfoLine(pData, nResourceSize, nOffset, &nOffset);
        char cType1;
        char cType2;
        char cType3;
        if (sscanf(pLine, "%c%c%c %s\n", &cType1, &cType2, &cType3, sString1) != 4)
        {
            return FALSE;
        }
        m_pDebugSourceFileNames[nSourceFile] = sString1;
        nSourceFile++;
    }
    m_nDebugSourceFileNames = nSourceFileNames;

    if (m_nDebugStructureDefines > 0)
    {
        delete[] m_pDebugStructureNames;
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
    if (nStructureDefines > 0)
    {
        m_pDebugStructureNames = new CExoString[nStructureDefines];
        m_pDebugStructureFields = new int[nStructureDefines];
        m_ppDebugStructureFieldNames = new CExoString*[nStructureDefines];
        m_ppDebugStructureTypeNames = new CExoString*[nStructureDefines];
    }
    else
    {
        m_pDebugStructureNames = NULL;
        m_pDebugStructureFields = NULL;
        m_ppDebugStructureFieldNames = NULL;
        m_ppDebugStructureTypeNames = NULL;
    }
    int nStructure = 0;
    while (nOffset < nResourceSize && nStructure < nStructureDefines)
    {
        pLine = LoadDebugInfoLine(pData, nResourceSize, nOffset, &nOffset);
        char cType;
        int nFields;
        if (sscanf(pLine, "%c %d %s\n", &cType, &nFields, sString1) != 3)
        {
            return FALSE;
        }
        m_pDebugStructureNames[nStructure] = sString1;
        m_pDebugStructureFields[nStructure] = nFields;
        m_ppDebugStructureFieldNames[nStructure] = NULL;
        m_ppDebugStructureTypeNames[nStructure] = NULL;
        if (nFields != 0)
        {
            m_ppDebugStructureFieldNames[nStructure] = new CExoString[nFields];
            m_ppDebugStructureTypeNames[nStructure] = new CExoString[nFields];
        }
        int nField = 0;
        while (nOffset < nResourceSize && nField < nFields)
        {
            pLine = LoadDebugInfoLine(pData, nResourceSize, nOffset, &nOffset);
            char cType1;
            char cType2;
            if (sscanf(pLine, "%c%c %s %s\n", &cType1, &cType2, sString1, sString2) != 4)
            {
                return FALSE;
            }
            m_ppDebugStructureTypeNames[nStructure][nField] = sString1;
            m_ppDebugStructureFieldNames[nStructure][nField] = sString2;
            nField++;
        }
        nStructure++;
    }
    m_nDebugStructureDefines = nStructureDefines;

    if (m_nDebugFunctionNames > 0)
    {
        delete[] m_pDebugFunctionNames;
        if (m_pDebugFunctionBinaryStart != NULL)
        {
            delete[] m_pDebugFunctionBinaryStart;
        }
        if (m_pDebugFunctionBinaryEnd != NULL)
        {
            delete[] m_pDebugFunctionBinaryEnd;
        }
        delete[] m_pDebugFunctionReturnTypeNames;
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
    if (nFunctionNames > 0)
    {
        m_pDebugFunctionNames = new CExoString[nFunctionNames];
        m_pDebugFunctionBinaryStart = new int[nFunctionNames];
        m_pDebugFunctionBinaryEnd = new int[nFunctionNames];
        m_pDebugFunctionReturnTypeNames = new CExoString[nFunctionNames];
        m_pDebugFunctionParameters = new int[nFunctionNames];
        m_ppDebugFunctionParamTypeNames = new CExoString*[nFunctionNames];
    }
    else
    {
        m_pDebugFunctionNames = NULL;
        m_pDebugFunctionBinaryStart = NULL;
        m_pDebugFunctionBinaryEnd = NULL;
        m_pDebugFunctionReturnTypeNames = NULL;
        m_pDebugFunctionParameters = NULL;
        m_ppDebugFunctionParamTypeNames = NULL;
    }
    int nFunction = 0;
    while (nOffset < nResourceSize && nFunction < nFunctionNames)
    {
        pLine = LoadDebugInfoLine(pData, nResourceSize, nOffset, &nOffset);
        char cType;
        int nParameters;
        int nBinaryStart;
        int nBinaryEnd;
        if (sscanf(pLine, "%c %x %x %d %s %s\n", &cType, &nBinaryStart, &nBinaryEnd, &nParameters, sString1,
                   sString2) != 6)
        {
            return FALSE;
        }
        m_pDebugFunctionNames[nFunction] = sString2;
        m_pDebugFunctionBinaryStart[nFunction] = nBinaryStart - VM_NCS_CODE_START;
        m_pDebugFunctionBinaryEnd[nFunction] = nBinaryEnd - VM_NCS_CODE_START;
        m_pDebugFunctionParameters[nFunction] = nParameters;
        m_pDebugFunctionReturnTypeNames[nFunction] = sString1;
        m_ppDebugFunctionParamTypeNames[nFunction] = NULL;
        if (nParameters != 0)
        {
            m_ppDebugFunctionParamTypeNames[nFunction] = new CExoString[nParameters];
        }
        int nParameter = 0;
        while (nOffset < nResourceSize && nParameter < nParameters)
        {
            pLine = LoadDebugInfoLine(pData, nResourceSize, nOffset, &nOffset);
            char cType1;
            char cType2;
            if (sscanf(pLine, "%c%c %s\n", &cType1, &cType2, sString1) != 3)
            {
                return FALSE;
            }
            m_ppDebugFunctionParamTypeNames[nFunction][nParameter] = sString1;
            nParameter++;
        }
        nFunction++;
    }
    m_nDebugFunctionNames = nFunctionNames;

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
    delete[] m_pDebugVariableTypeNames;
    delete[] m_pDebugVariableNames;
    if (nVariables > 0)
    {
        m_pDebugVariableBinaryStart = new int[nVariables];
        m_pDebugVariableBinaryEnd = new int[nVariables];
        m_pDebugVariableStackLocation = new int[nVariables];
        m_pDebugVariableTypeNames = new CExoString[nVariables];
        m_pDebugVariableNames = new CExoString[nVariables];
    }
    else
    {
        m_pDebugVariableBinaryStart = NULL;
        m_pDebugVariableBinaryEnd = NULL;
        m_pDebugVariableStackLocation = NULL;
        m_pDebugVariableTypeNames = NULL;
        m_pDebugVariableNames = NULL;
    }
    int nVariable = 0;
    while (nOffset < nResourceSize && nVariable < nVariables)
    {
        pLine = LoadDebugInfoLine(pData, nResourceSize, nOffset, &nOffset);
        char cType;
        int nBinaryStart;
        int nBinaryEnd;
        int nStackLocation;
        if (sscanf(pLine, "%c %x %x %x %s %s\n", &cType, &nBinaryStart, &nBinaryEnd, &nStackLocation, sString1,
                   sString2) != 6)
        {
            return FALSE;
        }
        m_pDebugVariableBinaryStart[nVariable] = nBinaryStart - VM_NCS_CODE_START;
        if (nBinaryEnd == -1)
        {
            m_pDebugVariableBinaryEnd[nVariable] = -1;
        }
        else
        {
            m_pDebugVariableBinaryEnd[nVariable] = nBinaryEnd - VM_NCS_CODE_START;
        }
        m_pDebugVariableStackLocation[nVariable] = nStackLocation;
        m_pDebugVariableTypeNames[nVariable] = sString1;
        m_pDebugVariableNames[nVariable] = sString2;
        nVariable++;
    }
    m_nDebugVariables = nVariables;

    if (m_pDebugLineNumberFileName != NULL)
    {
        delete[] m_pDebugLineNumberFileName;
        m_pDebugLineNumberFileName = NULL;
    }
    if (m_pDebugLineNumberCodeLine != NULL)
    {
        delete[] m_pDebugLineNumberCodeLine;
        m_pDebugLineNumberCodeLine = NULL;
    }
    if (m_pDebugLineNumberBinaryStart != NULL)
    {
        delete[] m_pDebugLineNumberBinaryStart;
        m_pDebugLineNumberBinaryStart = NULL;
    }
    if (m_pDebugLineNumberBinaryEnd != NULL)
    {
        delete[] m_pDebugLineNumberBinaryEnd;
        m_pDebugLineNumberBinaryEnd = NULL;
    }
    if (nLineNumbers > 0)
    {
        m_pDebugLineNumberFileName = new int[nLineNumbers];
        m_pDebugLineNumberCodeLine = new int[nLineNumbers];
        m_pDebugLineNumberBinaryStart = new int[nLineNumbers];
        m_pDebugLineNumberBinaryEnd = new int[nLineNumbers];
    }
    int nLineNumber = 0;
    while (nOffset < nResourceSize && nLineNumber < nLineNumbers)
    {
        pLine = LoadDebugInfoLine(pData, nResourceSize, nOffset, &nOffset);
        char cType;
        int nFileName;
        int nCodeLine;
        int nBinaryStart;
        int nBinaryEnd;
        if (sscanf(pLine, "%c%02d %d %x %x", &cType, &nFileName, &nCodeLine, &nBinaryStart, &nBinaryEnd) != 5)
        {
            return FALSE;
        }
        m_pDebugLineNumberFileName[nLineNumber] = nFileName;
        m_pDebugLineNumberCodeLine[nLineNumber] = nCodeLine;
        m_pDebugLineNumberBinaryStart[nLineNumber] = nBinaryStart - VM_NCS_CODE_START;
        m_pDebugLineNumberBinaryEnd[nLineNumber] = nBinaryEnd - VM_NCS_CODE_START;
        nLineNumber++;
    }
    m_nDebugLineNumbers = nLineNumbers;

    return TRUE;
}

// PC 0x00698CE0
int CVirtualMachineDebuggerInstance::GenerateFunctionIDFromInstructionPointer(int nIP)
{
    for (int nFunction = 0; nFunction < m_nDebugFunctionNames; nFunction++)
    {
        if (nIP >= m_pDebugFunctionBinaryStart[nFunction] && nIP < m_pDebugFunctionBinaryEnd[nFunction])
        {
            return nFunction;
        }
    }
    return -1;
}

// PC 0x00698D10
int CVirtualMachineDebuggerInstance::GenerateLineNumberFromInstructionPointer(int nIP, BOOL bExactCheck)
{
    int nIndex = 0;
    int nStep = m_nDebugLineNumbers >> 1;

    while (nIndex >= 0 && nIndex < m_nDebugLineNumbers)
    {
        BOOL bAboveStart = m_pDebugLineNumberBinaryStart[nIndex] <= nIP;
        BOOL bBelowEnd;
        if (nIndex >= m_nDebugLineNumbers - 1)
        {
            bBelowEnd = TRUE;
        }
        else
        {
            bBelowEnd = m_pDebugLineNumberBinaryStart[nIndex + 1] > nIP;
        }

        if (bAboveStart == TRUE && bBelowEnd == TRUE)
        {
            if (bExactCheck == TRUE)
            {
                if (m_pDebugLineNumberBinaryStart[nIndex] == nIP)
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

// PC 0x00698DD0
int CVirtualMachineDebuggerInstance::GenerateTypeSize(CExoString* pNDBString)
{
    if (pNDBString->GetLength() == 0)
    {
        return 4;
    }

    char cType = pNDBString->CStr()[0];
    if (cType == 'i' || cType == 'f' || cType == 'o' || cType == 's' || cType == 'e')
    {
        return 4;
    }

    if (cType == 't')
    {
        int nStructure = atoi(pNDBString->CStr() + 1);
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

// PC 0x00698E80
CExoString CVirtualMachineDebuggerInstance::GenerateTypeName(CExoString* pNDBString)
{
    if (pNDBString->GetLength() == 0)
    {
        return "";
    }

    char cType = pNDBString->CStr()[0];
    if (cType == 'v')
    {
        return "void";
    }
    if (cType == 'i')
    {
        return "int";
    }
    if (cType == 'f')
    {
        return "float";
    }
    if (cType == 'o')
    {
        return "object";
    }
    if (cType == 's')
    {
        return "string";
    }
    if (cType == 'e')
    {
        char cStructure = pNDBString->CStr()[1];
        return m_pVMachine->m_pCommandImplementer->GetGameDefinedStructureName(cStructure - '0');
    }
    if (cType == 't')
    {
        int nStructure = atoi(pNDBString->CStr() + 1);
        return CExoString("struct ") + m_pDebugStructureNames[nStructure];
    }
    return "";
}

// PC 0x00698FD0
CExoString CVirtualMachineDebuggerInstance::GenerateTypeValueFromStackLocation(int nStackLocation,
                                                                              CExoString* pTypeString)
{
    CExoString sValue = "{}";
    if (pTypeString->GetLength() == 0)
    {
        return sValue;
    }

    char cType = pTypeString->CStr()[0];
    if (cType == 'i')
    {
        CVirtualMachine* pVMachine = m_pVMachine;
        sValue.Format("%d", pVMachine->m_cStack.m_pValues[nStackLocation].m_nInteger);
    }
    else if (cType == 'f')
    {
        CVirtualMachine* pVMachine = m_pVMachine;
        float& fValue = pVMachine->m_cStack.m_pValues[nStackLocation].m_fFloat;
        sValue.Format("%f", fValue);
    }
    else if (cType == 'o')
    {
        CVirtualMachine* pVMachine = m_pVMachine;
        sValue.Format("%08x", pVMachine->m_cStack.m_pValues[nStackLocation].m_oidObject);
    }
    else if (cType == 's')
    {
        CVirtualMachine* pVMachine = m_pVMachine;
        sValue.Format("%c%s%c", '"', pVMachine->m_cStack.m_pValues[nStackLocation].m_pString->CStr(), '"');
    }
    return sValue;
}

// PC 0x00699130
int CVirtualMachineDebuggerInstance::GenerateStackSizeAtInstructionPointer(int nFunctionID, int nIP)
{
    int nVariable;
    int nStackSize = 0;
    for (nVariable = 0; nVariable < m_nDebugVariables; nVariable++)
    {
        if (m_pDebugVariableBinaryEnd[nVariable] != -1)
        {
            if (nIP >= m_pDebugVariableBinaryStart[nVariable] && nIP <= m_pDebugVariableBinaryEnd[nVariable])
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

    if (m_pDebugFunctionNames[nFunctionID].CompareNoCase("#globals") == TRUE)
    {
        for (int nFunction = 0; nFunction < m_nDebugFunctionNames; nFunction++)
        {
            if (m_pDebugFunctionNames[nFunction].CompareNoCase("main") == TRUE)
            {
                if (m_pDebugFunctionReturnTypeNames[nFunction].CompareNoCase("v") == TRUE)
                {
                    break;
                }
            }
        }
        nStackSize += 4;
    }

    return nStackSize;
}

// PC 0x006992E0
int CVirtualMachineDebuggerInstance::GetNextDebugVariable(int nFunctionID, int nIP, int nStackLocationToExceed)
{
    int nNextVariable = -1;
    int nLowestStackLocation = 0x7fffffff;
    for (int nVariable = 0; nVariable < m_nDebugVariables; nVariable++)
    {
        BOOL bInScope = FALSE;
        if (m_pDebugVariableBinaryEnd[nVariable] != -1)
        {
            if (nIP >= m_pDebugVariableBinaryStart[nVariable] && nIP <= m_pDebugVariableBinaryEnd[nVariable])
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

// PC 0x00699370
int CVirtualMachineDebuggerInstance::GenerateDebugVariableLocationForParameter(int nFunctionID, int nParameter)
{
    int nVariablesToSkip = m_pDebugFunctionParameters[nFunctionID] - nParameter;
    if (m_pDebugFunctionReturnTypeNames[nFunctionID] != "v")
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

// PC 0x006993D0
CExoString CVirtualMachineDebuggerInstance::GenerateCallStackParameterView(int nStackLocation,
                                                                          CExoString* sVariableName,
                                                                          CExoString* sTypeName)
{
    CExoString sParameterView;
    sParameterView.Format("%s %s = %s", GenerateTypeName(sTypeName).CStr(), sVariableName->CStr(),
                          GenerateTypeValueFromStackLocation(nStackLocation, sTypeName).CStr());
    return sParameterView;
}

// PC 0x006994C0
CExoString CVirtualMachineDebuggerInstance::GenerateCallStackView(int nFunctionID, int nInstructionPointer,
                                                                 int nStackPointer)
{
    int nLineNumber = GenerateLineNumberFromInstructionPointer(nInstructionPointer);
    int nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, nInstructionPointer);
    CExoString sCallStackView;
    CExoString sParameters;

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
            sParameters = sParameters + ", ";
        }
    }

    if (m_pDebugFunctionNames[nFunctionID].ComparePrefixNoCase("#", 1) == TRUE)
    {
        sCallStackView.Format("%s", m_pDebugFunctionNames[nFunctionID].CStr());
    }
    else
    {
        sCallStackView.Format("%s %s(%s) at line %d",
                              GenerateTypeName(&m_pDebugFunctionReturnTypeNames[nFunctionID]).CStr(),
                              m_pDebugFunctionNames[nFunctionID].CStr(), sParameters.CStr(),
                              m_pDebugLineNumberCodeLine[nLineNumber]);
    }
    return sCallStackView;
}

// PC 0x00699750
void CVirtualMachineDebuggerInstance::SendCallStackWindowUpdateCommands()
{
    int nEntry = 0;
    int nStackPointer = m_pVMachine->m_cStack.m_nStackPointer;
    int nFunctionID = GenerateFunctionIDFromInstructionPointer(*m_pnInstructionPointer);
    int nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, *m_pnInstructionPointer);
    CExoString sCallStackView = GenerateCallStackView(nFunctionID, *m_pnInstructionPointer, nStackPointer);
    nStackPointer -= nStackSize >> 2;

    int nInstructPtrLevel = m_pVMachine->m_nReturnStackPointer - 1;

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
        memcpy(&m_pDebugOutputMessageBuffer[13], sCallStackView.CStr(), nLength);
        m_pDebugOutputMessageBuffer[13 + nLength] = 'e';
        m_nDebugOutputMessageSize = nLength + 14;
        m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                  m_nDebugOutputMessageSize);

        CVirtualMachine* pVMachine = m_pVMachine;
        int nInstructionPointer = pVMachine->m_anReturnStack[nInstructPtrLevel];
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

// PC 0x006999B0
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
    CExoString* pNewWatchViewVariableNames = new CExoString[nNewArraySize];
    CExoString* pNewWatchViewTypeNames = new CExoString[nNewArraySize];
    CExoString* pNewWatchViewLineNumbers = new CExoString[nNewArraySize];
    CExoString* pNewWatchViewVariableValues = new CExoString[nNewArraySize];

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
        pNewWatchViewVariableNames[nEntry] = "";
        pNewWatchViewTypeNames[nEntry] = "";
        pNewWatchViewLineNumbers[nEntry] = "";
        pNewWatchViewVariableValues[nEntry] = "";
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

// PC 0x00699E90
int CVirtualMachineDebuggerInstance::FindWatchViewEntry(CExoString* psVariableName, CExoString* psTypeName,
                                                        int nStackLocation)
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

// PC 0x00699F20
void CVirtualMachineDebuggerInstance::SendWatchWindowEntry(CExoString* psLineNumber, CExoString* psVariableName,
                                                           CExoString* psVariableValue, CExoString* psTypeName,
                                                           int nStackLocation)
{
    int nExpandState = 0;
    int nLength;
    int nCount;
    char cType;
    int nEntry = FindWatchViewEntry(psVariableName, psTypeName, nStackLocation);
    if (psTypeName != NULL && psTypeName->CStr() != NULL)
    {
        cType = psTypeName->CStr()[0];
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
    memcpy(&m_pDebugOutputMessageBuffer[8], psLineNumber->CStr(), nLength);
    nSize += nLength + 5;

    m_pDebugOutputMessageBuffer[nSize] = 'i';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((nExpandState & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((nExpandState >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((nExpandState >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(nExpandState & 0xff);
    nSize += 5;

    nLength = psVariableName->GetLength();
    m_pDebugOutputMessageBuffer[nSize] = 's';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((nLength & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((nLength >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((nLength >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(nLength & 0xff);
    memcpy(m_pDebugOutputMessageBuffer + nSize + 5, psVariableName->CStr(), nLength);
    nSize += nLength + 5;

    m_pDebugOutputMessageBuffer[nSize] = 'i';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((bValueChanged & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((bValueChanged >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((bValueChanged >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(bValueChanged & 0xff);
    nSize += 5;

    nLength = psVariableValue->GetLength();
    if (nLength >= VM_DEBUG_MESSAGE_BUFFER_SIZE - 6 - nSize)
    {
        nLength = VM_DEBUG_MESSAGE_BUFFER_SIZE - 6 - nSize;
    }
    m_pDebugOutputMessageBuffer[nSize] = 's';
    m_pDebugOutputMessageBuffer[nSize + 1] = (char)((nLength & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[nSize + 2] = (char)((nLength >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 3] = (char)((nLength >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[nSize + 4] = (char)(nLength & 0xff);
    memcpy(m_pDebugOutputMessageBuffer + nSize + 5, psVariableValue->CStr(), nLength);
    nSize += nLength + 5;

    m_pDebugOutputMessageBuffer[nSize] = 'e';
    nSize++;
    m_nDebugOutputMessageSize = nSize;
    m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                              m_nDebugOutputMessageSize);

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
        cType = psTypeName->CStr()[0];
        if (cType == 'o' || cType == 'e')
        {
            int nEntries = VM_DEBUG_MAX_WATCH_SUBENTRIES;
            CExoString** ppNames = new CExoString*[VM_DEBUG_MAX_WATCH_SUBENTRIES];
            CExoString** ppValues = new CExoString*[nEntries];

            if (cType == 'o')
            {
                if (m_pDebugWatchViewExpanded[nEntry] == TRUE)
                {
                    if (nStackLocation >= 0)
                    {
                        m_pVMachine->m_pCommandImplementer->GetObjectWatchView(
                            m_pVMachine->m_cStack.m_pValues[nStackLocation].m_oidObject, &nEntries, ppNames, ppValues);
                    }
                    else
                    {
                        unsigned int oidObject = 0;
                        for (unsigned int nDigit = 0; nDigit < 8; nDigit++)
                        {
                            char cDigit = psVariableValue->CStr()[nDigit];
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
                        m_pVMachine->m_pCommandImplementer->GetObjectWatchView(oidObject, &nEntries, ppNames, ppValues);
                    }

                    for (nCount = 0; nCount < nEntries; nCount++)
                    {
                        CExoString sSubLineNumber;
                        sSubLineNumber.Format("%s.%d", psLineNumber->CStr(), nCount + 1);
                        CExoString sTypeName = "s";
                        SendWatchWindowEntry(&sSubLineNumber, ppNames[nCount], ppValues[nCount], &sTypeName, -1);
                        delete ppNames[nCount];
                        delete ppValues[nCount];
                    }
                }
            }
            else if (cType == 'e' && m_pDebugWatchViewExpanded[nEntry] == TRUE)
            {
                char cEngineStructure = psTypeName->CStr()[1];
                m_pVMachine->m_pCommandImplementer->GetEngineStructureWatchView(
                    cEngineStructure - '0', m_pVMachine->m_cStack.m_pValues[nStackLocation].m_pEngineStructure,
                    &nEntries, ppNames, ppValues);

                for (nCount = 0; nCount < nEntries; nCount++)
                {
                    CExoString sSubLineNumber;
                    sSubLineNumber.Format("%s.%d", psLineNumber->CStr(), nCount + 1);
                    CExoString sTypeName = "s";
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

    if (psTypeName != NULL && psTypeName->CStr() != NULL && psTypeName->CStr()[0] == 't')
    {
        m_pDebugWatchViewExpanded[nEntry] = TRUE;
        int nStructure = atoi(psTypeName->CStr() + 1);
        int nFields = m_pDebugStructureFields[nStructure];
        int nOffset = 0;
        for (nCount = 0; nCount < nFields; nCount++)
        {
            CExoString sSubLineNumber;
            sSubLineNumber.Format("%s.%d", psLineNumber->CStr(), nCount);
            int nFieldStackLocation = nStackLocation + (nOffset >> 2);
            CExoString sValue = GenerateTypeValueFromStackLocation(nFieldStackLocation,
                                                                   &m_ppDebugStructureTypeNames[nStructure][nCount]);
            SendWatchWindowEntry(&sSubLineNumber, &m_ppDebugStructureFieldNames[nStructure][nCount], &sValue,
                                 &m_ppDebugStructureTypeNames[nStructure][nCount], nFieldStackLocation);
            nOffset += GenerateTypeSize(&m_ppDebugStructureTypeNames[nStructure][nCount]);
        }
    }
}

// PC 0x0069A740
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
    m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                              m_nDebugOutputMessageSize);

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
        if (nActiveCallStackEntry <= m_pVMachine->m_nReturnStackPointer - 1)
        {
            nInstructionPointer = m_pVMachine->m_anReturnStack[m_pVMachine->m_nReturnStackPointer - nActiveCallStackEntry];
        }
        else
        {
            return;
        }
    }

    int nFunctionID = GenerateFunctionIDFromInstructionPointer(*m_pnInstructionPointer);
    int nStackPointer = m_pVMachine->m_cStack.m_nStackPointer;
    int nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, *m_pnInstructionPointer);

    int nInstructPtrLevel = m_pVMachine->m_nReturnStackPointer;
    int nCallStackEntry = nActiveCallStackEntry;
    while (nCallStackEntry > 0)
    {
        nCallStackEntry--;
        nInstructPtrLevel--;
        nStackPointer -= nStackSize >> 2;
        int nCallInstructionPointer = m_pVMachine->m_anReturnStack[nInstructPtrLevel];
        nFunctionID = GenerateFunctionIDFromInstructionPointer(nCallInstructionPointer);
        nStackSize = GenerateStackSizeAtInstructionPointer(nFunctionID, nCallInstructionPointer);
    }

    int nBaseStackPointer = nStackPointer - (nStackSize >> 2);
    int nLastStackLocation = (GenerateTypeSize(&m_pDebugFunctionReturnTypeNames[nFunctionID]) != 0) ? 0 : -1;
    int nWatchEntry = 1;

    {
        CExoString sLineNumber;
        sLineNumber.Format("%d", nWatchEntry);
        CExoString sVariableName = "OBJECT_SELF";
        CExoString sVariableValue;
        CVirtualMachine* pVMachine = m_pVMachine;
        if (pVMachine->m_pCommandImplementer->m_bValidObjectRunScript == TRUE)
        {
            sVariableValue.Format("%08x", pVMachine->m_pCommandImplementer->m_oidObjectRunScript);
        }
        else
        {
            sVariableValue.Format("%08x", OBJECT_INVALID);
        }
        CExoString sTypeName = "o";
        SendWatchWindowEntry(&sLineNumber, &sVariableName, &sVariableValue, &sTypeName, -1);
    }

    {
        CExoString sTypeName;
        CExoString sValue;

        int nParameters = m_pDebugFunctionParameters[nFunctionID];
        for (int nParameter = 0; nParameter < nParameters; nParameter++)
        {
            int nVariable = GenerateDebugVariableLocationForParameter(nFunctionID, nParameter);
            int nStackLocation = nBaseStackPointer + (m_pDebugVariableStackLocation[nVariable] >> 2);
            if (m_pDebugVariableStackLocation[nVariable] > nLastStackLocation)
            {
                nLastStackLocation = m_pDebugVariableStackLocation[nVariable];
            }
            nWatchEntry++;
            CExoString sVariableValue = GenerateTypeValueFromStackLocation(
                nStackLocation, &m_ppDebugFunctionParamTypeNames[nFunctionID][nParameter]);
            CExoString sLineNumber;
            sLineNumber.Format("%d", nWatchEntry);
            SendWatchWindowEntry(&sLineNumber, &m_pDebugVariableNames[nVariable], &sVariableValue,
                                 &m_ppDebugFunctionParamTypeNames[nFunctionID][nParameter], nStackLocation);
        }

        int nVariable = GetNextDebugVariable(nFunctionID, nInstructionPointer, nLastStackLocation);
        while (nVariable != -1)
        {
            int nVariableStackLocation = m_pDebugVariableStackLocation[nVariable];
            int nStackLocation = nBaseStackPointer + (nVariableStackLocation >> 2);
            nWatchEntry++;
            CExoString sVariableValue =
                GenerateTypeValueFromStackLocation(nStackLocation, &m_pDebugVariableTypeNames[nVariable]);
            CExoString sLineNumber;
            sLineNumber.Format("%d", nWatchEntry);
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
// PC 0x0069AC90
void CVirtualMachineDebuggerInstance::SendLabelsAndKeywords()
{
    for (int nEngineStructure = 0; nEngineStructure < 10; nEngineStructure++)
    {
        CVirtualMachine* pVMachine = m_pVMachine;
        CExoString sStructureName = pVMachine->m_pCommandImplementer->GetGameDefinedStructureName(nEngineStructure);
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
            memcpy(&m_pDebugOutputMessageBuffer[8], sStructureName.CStr(), nLength);
            m_pDebugOutputMessageBuffer[8 + nLength] = 'e';
            m_nDebugOutputMessageSize = 9 + nLength;
            m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                      m_nDebugOutputMessageSize);
        }
    }

    CExoString sLabelName;
    for (int nDebuggerLabel = 0; nDebuggerLabel < 8; nDebuggerLabel++)
    {
        sLabelName = m_pVMachine->m_pCommandImplementer->GetDebuggerLabelName(nDebuggerLabel);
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
        memcpy(&m_pDebugOutputMessageBuffer[8], sLabelName.CStr(), nLength);
        m_pDebugOutputMessageBuffer[8 + nLength] = 'e';
        m_nDebugOutputMessageSize = 9 + nLength;
        m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                  m_nDebugOutputMessageSize);
    }
}
// PC 0x0069AF40
template void CResHelper<CResNDB, 2065>::SetResRef(const CResRef& cResRef, int bRequest);

// PC 0x0069B1D0
BOOL CVirtualMachineDebugLoader::DemandDebugInfo(CExoString* psFileName)
{
    if (m_bLoaded == TRUE)
    {
        return FALSE;
    }

    if (psFileName == NULL)
    {
        SetResRef("", FALSE);
    }
    else
    {
        SetResRef(*psFileName, FALSE);
    }

    if (!m_pRes->Demand())
    {
        return FALSE;
    }

    char* pData = m_pRes->GetNDBDataPtr();
    m_pRes->GetNDBSize();
    if (pData[0] != 'N' || pData[1] != 'D' || pData[2] != 'B' || pData[3] != ' ' || pData[4] != 'V' ||
        pData[6] != '.')
    {
        m_pRes->Release();
        return FALSE;
    }

    int nVersion = 0;
    char cVersion = pData[5];
    if (cVersion >= '1' && cVersion <= '9')
    {
        nVersion = (cVersion - '0') * 10;
    }
    char cRevision = pData[7];
    if (cRevision >= '1' && cRevision <= '9')
    {
        nVersion = nVersion + (cRevision - '0');
    }
    if (nVersion != 10)
    {
        m_pRes->Release();
        return FALSE;
    }

    m_bLoaded = TRUE;
    return TRUE;
}

// PC 0x0069B2D0
BOOL CVirtualMachineDebugLoader::ReleaseDebugInfo()
{
    if (m_bLoaded == FALSE)
    {
        return FALSE;
    }

    m_pRes->Release();
    m_bLoaded = FALSE;
    SetResRef("", FALSE);
    return TRUE;
}

// PC 0x0069B370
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

// PC 0x0069B7F0
void CVirtualMachineDebuggerInstance::SendCodeWindowUpdateCommands(CExoString sDebugFileName, int nCodeLine)
{
    if (m_sCurrentSourceFileName == "")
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
        m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                  m_nDebugOutputMessageSize);

        m_pDebugOutputMessageBuffer[0] = 'G';
        m_pDebugOutputMessageBuffer[1] = '1';
        m_pDebugOutputMessageBuffer[2] = 'N';
        m_pDebugOutputMessageBuffer[3] = 'e';
        m_nDebugOutputMessageSize = 4;
        m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                  m_nDebugOutputMessageSize);

        char* pScriptSource;
        unsigned int nScriptSourceSize;
        m_cCurrentSourceFile.LoadScript(sDebugFileName, &pScriptSource, &nScriptSourceSize);

        int nLine = 0;
        unsigned int nOffset = 0;
        while (nOffset < nScriptSourceSize)
        {
            unsigned int nOffsetEnd;
            LoadScriptLine((unsigned char*)pScriptSource, nScriptSourceSize, nOffset, &nOffsetEnd, FALSE);
            char* pLine = &pScriptSource[nOffset];
            unsigned long nLength = nOffsetEnd - nOffset;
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
            m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                      m_nDebugOutputMessageSize);

            LoadScriptLine((unsigned char*)pScriptSource, nScriptSourceSize, nOffset, &nOffset, TRUE);
        }

        m_cCurrentSourceFile.UnloadScript();
        m_sCurrentSourceFileName = sDebugFileName;

        m_pDebugOutputMessageBuffer[0] = 'G';
        m_pDebugOutputMessageBuffer[1] = '1';
        m_pDebugOutputMessageBuffer[2] = 'U';
        m_pDebugOutputMessageBuffer[3] = 'e';
        m_nDebugOutputMessageSize = 4;
        m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                                  m_nDebugOutputMessageSize);
    }

    m_pDebugOutputMessageBuffer[0] = 'G';
    m_pDebugOutputMessageBuffer[1] = '1';
    m_pDebugOutputMessageBuffer[3] = 'i';
    m_pDebugOutputMessageBuffer[4] = (char)((nCodeLine & 0xff000000) >> 24);
    m_pDebugOutputMessageBuffer[5] = (char)((nCodeLine >> 16) & 0xff);
    m_pDebugOutputMessageBuffer[6] = (char)((nCodeLine >> 8) & 0xff);
    m_pDebugOutputMessageBuffer[7] = (char)(nCodeLine & 0xff);
    m_pDebugOutputMessageBuffer[8] = 'e';
    m_pDebugOutputMessageBuffer[2] = 'D';
    m_nDebugOutputMessageSize = 9;
    m_pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
                                                              m_nDebugOutputMessageSize);
}

// PC 0x0069BAF0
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
        int nInstructPtrLevel = m_pVMachine->m_nReturnStackPointer;
        if (nActiveCallStackEntry <= nInstructPtrLevel - 1)
        {
            nInstructionPointer = m_pVMachine->m_anReturnStack[nInstructPtrLevel - nActiveCallStackEntry];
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
        if (m_pDebugFunctionNames[nFunctionID].ComparePrefixNoCase("#", 1) == TRUE)
        {
            return FALSE;
        }
    }

    int nLineNumber = GenerateLineNumberFromInstructionPointer(nInstructionPointer);
    int nSourceFile = m_pDebugLineNumberFileName[nLineNumber];
    if (nSourceFile < 0 || nSourceFile >= m_nDebugSourceFileNames)
    {
        nSourceFile = 0;
    }
    CExoString sSourceFileName = m_pDebugSourceFileNames[nSourceFile];

    SendCodeWindowUpdateCommands(sSourceFileName, m_pDebugLineNumberCodeLine[nLineNumber]);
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

// PC 0x0069BCB0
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

    m_sCurrentSourceFileName = "";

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

// PC 0x0069BDF0
int CVirtualMachineDebuggerInstance::SpawnDebugger()
{
    m_sCurrentSourceFileName = "";
    m_pDebugInputMessageBuffer = new char[VM_DEBUG_MESSAGE_BUFFER_SIZE];
    m_pDebugOutputMessageBuffer = new char[VM_DEBUG_MESSAGE_BUFFER_SIZE];

    CVirtualMachine* pVMachine = m_pVMachine;
    if (pVMachine->m_pCommandImplementer->DebugGUIStart() == TRUE)
    {
        CExoString sScriptName = m_pVMachine->m_aScripts[m_pVMachine->GetCurrentScript()].m_sName;
        if (m_cDebugLoader.m_bLoaded == TRUE)
        {
            m_cDebugLoader.ReleaseDebugInfo();
        }
        if (m_cDebugLoader.DemandDebugInfo(&sScriptName) == TRUE)
        {
            if (LoadDebugInfo(&m_cDebugLoader) == TRUE)
            {
                m_cDebugLoader.ReleaseDebugInfo();
                DebuggerDisplayCurrentLocation(0);
                return TRUE;
            }
            m_cDebugLoader.ReleaseDebugInfo();
        }
        ShutDownDebugger();
    }
    return FALSE;
}
// PC 0x0069BF10
BOOL CVirtualMachineDebuggerInstance::DebuggerSingleStep(BOOL bStepOver)
{
    BOOL bStepInto = (bStepOver != TRUE);
    CVirtualMachineScript* pScript = &m_pVMachine->m_aScripts[m_pVMachine->m_nCurrentScript];
    CVirtualMachineDebuggingContext* pDebuggingContext = new CVirtualMachineDebuggingContext;
    pDebuggingContext->m_bStepInto = bStepInto;
    pDebuggingContext->m_bStepOver = bStepOver;
    pDebuggingContext->m_pDebuggerInstance = this;
    CVirtualMachine* pVMachine = m_pVMachine;
    int nResult = pVMachine->ExecuteCode(m_pnInstructionPointer, pScript->m_pCode, pScript->m_nCodeSize,
                                         pDebuggingContext);
    delete pDebuggingContext;
    if (nResult < 0)
    {
        return FALSE;
    }
    return DebuggerDisplayCurrentLocation(0, TRUE);
}

// PC 0x0069BFA0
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
                DebuggerDisplayCurrentLocation(nCallStackEntry - 1);
                return TRUE;
            }
        }

        if (m_pDebugInputMessageBuffer[*pnSize + 1] == '3' && m_pDebugInputMessageBuffer[*pnSize + 2] == 'F')
        {
            *pnSize += 3;
            CExoString sLineNumber;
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
                    memcpy(&m_pDebugOutputMessageBuffer[8], sLineNumber.CStr(), nLength);
                    m_pDebugOutputMessageBuffer[8 + nLength] = 'e';
                    m_nDebugOutputMessageSize = 9 + nLength;
                    CVirtualMachine* pVMachine = m_pVMachine;
                    pVMachine->m_pCommandImplementer->DebugGUISendMessageTo(m_pDebugOutputMessageBuffer,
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

// PC 0x0069C230
int CVirtualMachineDebuggerInstance::DebuggerMainLoop()
{
    m_nDebugInputMessageSize = VM_DEBUG_MESSAGE_BUFFER_SIZE;
    if (m_pVMachine->m_pCommandImplementer->DebugGUIGetMessageFrom(&m_pDebugInputMessageBuffer,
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
    m_pVMachine->m_pCommandImplementer->DebugGUIUpdate();
    return TRUE;
}
